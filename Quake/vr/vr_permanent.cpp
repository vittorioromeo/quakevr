// vr_permanent.cpp -- permanent entities (vr_permanent.hpp; docs/vr-port/TOOLGUN.md, "Permanent entities"): the
// toolgun's spawns kept in a companion file for the map, spawned with it at every load; a save's own copies kept.

#include "vr_permanent.hpp"
#include "q_types.h"
#include <string.h>
#include <stdio.h>

#include "q_stdinc.h"
#include "q_limits.h"
#include "cvar.h"
#include "cmd.h"
#include "common.h"
#include "mathlib.h"
#include "pr_comp.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "draw.h"
#include "vid.h"
#include "render.h"
#include "client.h"
#include "glquake.h"
#include "host.h"
#include "vr_api.h"
#include "cvars/vr_cvars_toolgun.hpp"
#include "vr_engine_server.hpp"
#include "vr_box3d.hpp"
#include "vr_files.hpp"
#include "vr_flatplay.hpp"
#include "vr_hands.hpp"
#include "vr_mem.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_text3d.hpp"
#include "vr_toolgun.hpp"

#include "Zancle/Algorithm/Erase.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Tan.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

extern "C" {
int VR_MapGameFolder(const char* name, char* out, za::SizeT size); // vr_gamedir.cpp
void VR_OnEntitySpawned(edict_t* ent);                               // vr_progs.cpp
}

namespace qvr::permanent
{

namespace
{

// ---------------------------------------------------------------------------------------------------------------------
// The companion file: entity blocks, each a map entity's keys and its "_permanent" number.

struct KeyValue
{
    za::String key;
    za::String value;
};

struct Entry
{
    int id{0};
    za::Vector<KeyValue> keys; // (without "_permanent": written first)
};

// An edict that is a file's entry.
struct Live
{
    int num{0};
    int id{0};
};

// The server's map's companion file and its entities (one server).
struct MapState
{
    bool valid{false};          // a map's file looked for (spawnMap)
    char map[MAX_QPATH]{};
    char game[MAX_QPATH]{};     // the folder the map came from (VR_MapGameFolder: id1, hipnotic, a map package's)
    char path[MAX_OSPATH]{};    // quakevr/<dir>/<game>/<map>.ent
    za::Vector<Entry> entries;
    int next{1};                // the next entry's number (never reused: a save knows them by it)
    za::Vector<Live> live;
    int known{0};               // the highest entry this game has known (saved: a save's load spawns those after it)
};
MapState state; // seat-shared: the server's map's (one server)

// A save's lines, read before its load (readSaveLines), used after it (restoreAfterLoad).
struct Staged
{
    bool valid{false};
    int known{0};
    za::Vector<Live> live;
};
Staged staged; // seat-shared: the server's load (one server)
za::String savedLines; // seat-shared: saveLines' text (valid until its next call)
int labelsQueued = 0;  // seat-shared: a debug readout (the headset's labels queued last frame: vr_toolgun_permanent_list)

// The fields a class's look is held in once spawned (set by the toolgun after its spawn function, as a map's keys would
// be: a rope's top, its length, a pole's style), recorded from the entity over its spawn keys. ':v' a vector.
struct Kept
{
    const char* classname;
    const char* fields; // space-separated
};
constexpr const char* ropeFields = "origin:v rope_length rope_thickness rope_segments rope_mass rope_stiffness rope_damping "
                                   "rope_style rope_pinned rope_slack rope_end:v";
constexpr Kept keptFields[] = {
    {"vr_rope", ropeFields},
    {"vr_chain", ropeFields},
    {"vr_pole", ropeFields},
};

void forgetMap()
{
    state.valid = false;
    state.entries.clear();
    state.live.clear();
    state.next = 1;
    state.known = 0;
    state.map[0] = state.game[0] = state.path[0] = '\0';
}

// Forgotten with the server's world (a map, a changelevel, a load): its edicts are another world's.
// seat-shared: the server's reset hook
mem::Reset serverWorldReset{"permanent", mem::ResetEvent::ServerWorld, mem::ResetPhase::World, &forgetMap};

[[nodiscard]] const char* folder()
{
    const char* dir = vr_toolgun_permanent_dir.string;
    return dir && dir[0] && !ZA_STRSTR(dir, "..") ? dir : "permanent";
}

// The map's game folder and the file's path (false: no map).
bool locate(MapState& m)
{
    if(!sv.worldmodel || !sv.name[0])
    {
        return false;
    }
    q_strlcpy(m.map, sv.name, sizeof(m.map));
    if(!VR_MapGameFolder(va("maps/%s.bsp", sv.name), m.game, sizeof(m.game)) || !m.game[0])
    {
        q_strlcpy(m.game, "id1", sizeof(m.game));
    }
    char root[MAX_OSPATH];
    VR_QuakeVRGameDir(root, sizeof(root));
    q_snprintf(m.path, sizeof(m.path), "%s/%s/%s/%s.ent", root, folder(), m.game, m.map);
    return true;
}

[[nodiscard]] int maxId()
{
    int most = 0;
    for(const Entry& e : state.entries)
    {
        most = za::max(most, e.id);
    }
    return most;
}

// The file read into state.entries (none: no file).
void readFile()
{
    za::String text;
    if(!files::readText(state.path, text))
    {
        return;
    }
    const char* data = text.cStr();
    if(const char* n = ZA_STRSTR(data, "// next "))
    {
        state.next = za::max(1, atoi(n + 8));
    }
    while((data = COM_Parse(data)) != nullptr)
    {
        if(com_token[0] != '{')
        {
            Con_Warning("permanent: %s: \"%s\" where a { was expected: the rest not read\n", state.path, com_token);
            break;
        }
        Entry e;
        bool closed = false;
        while((data = COM_Parse(data)) != nullptr)
        {
            if(com_token[0] == '}')
            {
                closed = true;
                break;
            }
            KeyValue kv;
            kv.key = com_token;
            if((data = COM_Parse(data)) == nullptr || com_token[0] == '}')
            {
                break;
            }
            if(!ZA_STRCMP(kv.key.cStr(), "_permanent"))
            {
                e.id = atoi(com_token);
                continue;
            }
            kv.value = com_token;
            e.keys.pushBack(static_cast<KeyValue&&>(kv));
        }
        if(!closed)
        {
            Con_Warning("permanent: %s: an entity not closed: the rest not read\n", state.path);
            break;
        }
        if(e.id <= 0)
        {
            Con_Warning("permanent: %s: an entity without its \"_permanent\" number: skipped\n", state.path);
            continue;
        }
        state.entries.pushBack(static_cast<Entry&&>(e));
    }
    state.next = za::max(state.next, maxId() + 1);
}

[[nodiscard]] bool writeFile()
{
    za::String out;
    out += va("// Quake VR: permanent entities for %s/%s, spawned with the map (docs/vr-port/TOOLGUN.md, \"Permanent entities\").\n"
              "// Written by the toolgun (its panel's Permanent switch): each block is a map entity's keys, \"_permanent\" its number.\n",
        state.game, state.map);
    out += va("// next %d\n", state.next);
    for(const Entry& e : state.entries)
    {
        out += va("{\n\"_permanent\" \"%d\"\n", e.id);
        for(const KeyValue& kv : e.keys)
        {
            out += va("\"%s\" \"%s\"\n", kv.key.cStr(), kv.value.cStr());
        }
        out += "}\n";
    }
    char dir[MAX_OSPATH];
    q_strlcpy(dir, state.path, sizeof(dir));
    if(char* slash = strrchr(dir, '/'))
    {
        *slash = '\0';
        files::createDirectories(dir);
    }
    if(!files::writeText(state.path, za::StringView{out.cStr(), out.size()}))
    {
        Con_Printf("permanent: %s COULD NOT BE WRITTEN\n", state.path);
        return false;
    }
    return true;
}

[[nodiscard]] const Entry* entryById(int id)
{
    for(const Entry& e : state.entries)
    {
        if(e.id == id)
        {
            return &e;
        }
    }
    return nullptr;
}

[[nodiscard]] Live* liveOf(int num)
{
    for(Live& l : state.live)
    {
        if(l.num == num)
        {
            return &l;
        }
    }
    return nullptr;
}

[[nodiscard]] bool idLive(int id)
{
    for(const Live& l : state.live)
    {
        if(l.id == id && l.num > 0 && l.num < qcvm->num_edicts && !EDICT_NUM(l.num)->free)
        {
            return true;
        }
    }
    return false;
}

// Entry `en` made as a map's entity is (its keys parsed by the map's parser), as a live spawn: an item placed at once, a
// torch kept an entity (box3d::runLiveSpawn). The server's VM current. 0: not made.
int spawnEntry(const Entry& en)
{
    za::String text{"{\n"};
    for(const KeyValue& kv : en.keys)
    {
        text += va("\"%s\" \"%s\"\n", kv.key.cStr(), kv.value.cStr());
    }
    text += "}\n";
    const char* data = COM_Parse(text.cStr()); // ({)
    edict_t* e = ED_Alloc();
    ED_ParseEdict(data, e);
    if(e->free)
    {
        return 0;
    }
    const char* given = PR_GetString(e->v.classname);
    if(!given[0])
    {
        Con_Printf("permanent: entry %d has no classname\n", en.id);
        ED_Free(e);
        return 0;
    }
    const char* classname = given;
    const func_t fn = box3d::liveSpawnFunction(classname);
    if(!fn)
    {
        Con_Printf("permanent: entry %d: no spawn function %s here\n", en.id, given);
        ED_Free(e);
        return 0;
    }
    if(classname != given) // (an explicit ad_/cu_ variant: its plain name)
    {
        char* copy = nullptr;
        e->v.classname = PR_AllocString(static_cast<int>(ZA_STRLEN(classname)) + 1, &copy);
        strcpy(copy, classname);
    }
    if(!box3d::runLiveSpawn(e, fn))
    {
        return 0;
    }
    VR_OnEntitySpawned(e);
    const int num = NUM_FOR_EDICT(e);
    state.live.pushBack(Live{num, en.id});
    return num;
}

[[nodiscard]] za::String formatVec(const float* v)
{
    za::String s;
    s = va("%g %g %g", static_cast<double>(v[0]), static_cast<double>(v[1]), static_cast<double>(v[2]));
    return s;
}

void setKey(Entry& en, const char* key, const char* value)
{
    for(KeyValue& kv : en.keys)
    {
        if(!ZA_STRCMP(kv.key.cStr(), key))
        {
            kv.value = value;
            return;
        }
    }
    KeyValue kv;
    kv.key = key;
    kv.value = value;
    en.keys.pushBack(static_cast<KeyValue&&>(kv));
}

// The kept fields of `e`'s class (keptFields) over its spawn keys.
void keepFields(Entry& en, const edict_t* e, const char* classname)
{
    for(const Kept& k : keptFields)
    {
        if(ZA_STRCMP(k.classname, classname) != 0)
        {
            continue;
        }
        const char* p = k.fields;
        while(*p)
        {
            char name[64];
            za::SizeT n = 0;
            while(*p && *p != ' ' && n + 1 < sizeof(name))
            {
                name[n++] = *p++;
            }
            name[n] = '\0';
            while(*p == ' ')
            {
                p++;
            }
            const bool vec = n > 2 && !ZA_STRCMP(name + n - 2, ":v");
            if(vec)
            {
                name[n - 2] = '\0';
            }
            const int ofs = ED_FindFieldOffset(name);
            if(ofs < 0)
            {
                continue;
            }
            const float* f = reinterpret_cast<const float*>(&e->v) + ofs;
            if(vec)
            {
                if(f[0] != 0.f || f[1] != 0.f || f[2] != 0.f || !ZA_STRCMP(name, "origin"))
                {
                    setKey(en, name, formatVec(f).cStr());
                }
            }
            else if(f[0] != 0.f)
            {
                setKey(en, name, va("%g", static_cast<double>(f[0])));
            }
        }
    }
}

// Where a permanent entity's label goes: over its box; a rope or a pole (no box: its origin its top) half way down it,
// or half way along to its rope_end.
[[nodiscard]] glm::vec3 labelPoint(edict_t* e)
{
    if(e->v.absmax[2] > e->v.absmin[2])
    {
        return glm::vec3{(e->v.absmin[0] + e->v.absmax[0]) * 0.5f, (e->v.absmin[1] + e->v.absmax[1]) * 0.5f, e->v.absmax[2] + 6.f};
    }
    const glm::vec3 top{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
    const progs::FieldOffsets& f = progs::fields();
    const glm::vec3 end = f.rope_end >= 0 ? progs::fieldVec(e, f.rope_end) : glm::vec3{0.f};
    if(end != glm::vec3{0.f})
    {
        return (top + end) * 0.5f;
    }
    return top - glm::vec3{0.f, 0.f, progs::fieldFloatOr(e, f.rope_length, 0.f) * 0.5f};
}

// Each permanent entity's label point and entry, the toolgun in a hand (the listen server's edicts).
template <typename F>
void forEachLabel(F&& f)
{
    if(!sv.active || !state.valid || state.live.empty() || toolgun::heldHand() < 0)
    {
        return;
    }
    const progs::ServerVm vm;
    for(const Live& l : state.live)
    {
        if(l.num <= 0 || l.num >= qcvm->num_edicts)
        {
            continue;
        }
        edict_t* e = EDICT_NUM(l.num);
        if(!e->free)
        {
            f(labelPoint(e), l.id);
        }
    }
}

constexpr glm::vec3 labelTint{1.f, 0.82f, 0.3f};

// ---------------------------------------------------------------------------------------------------------------------
// The test: vr_toolgun_permanent_test (docs/vr-port/TOOLGUN.md, "Permanent entities"): a rope, a prop and an item made
// permanent in the map running, then the map reloaded, a save made and an entry added after it, the save loaded
// (the new entry spawned once, the save's kept), saved and loaded again, an entry removed, a coop server started: each
// entry there exactly once each time, its edict and no copy of its class beside it.

struct Test
{
    bool running{false};
    testkit::Tally tally;
    int waits{0};
};
Test test; // seat-shared: a debug test (one at a time)
constexpr const char* testName = "vr_toolgun_permanent_test";
constexpr int testWaitLimit = 720; // frames for a map's client to come in (10 s of game time)

void testCheck(bool ok, const char* what)
{
    if(test.tally.check(ok, testName, what))
    {
        Con_Printf("%s: ok %s\n", testName, what);
    }
}

// Entry `i` of the spawn list whose class is `classname` (and label `label` when given), -1 none.
[[nodiscard]] int entryNamed(const char* classname, const char* label)
{
    for(int i = 0; i < toolgun::spawnableCount(); i++)
    {
        if(!ZA_STRCMP(toolgun::spawnableClass(i), classname) && (!label || !ZA_STRCMP(toolgun::spawnableName(i), label)))
        {
            return i;
        }
    }
    return -1;
}

// One made `ahead` units in front of the player, `side` across, as the spawn tool makes it with Permanent on; an item
// that fell out of the level there (its box in a wall: e1m1's start is a narrow hall) tried 32 units further on.
void testMake(const char* classname, const char* label, float ahead, float side)
{
    const int i = entryNamed(classname, label);
    edict_t* e = nullptr;
    for(int tries = 0; tries < 6 && i >= 0 && !e; tries++, ahead += 32.f)
    {
        glm::vec3 feet{0.f};
        float yaw = 0.f;
        {
            const progs::ServerVm vm;
            const edict_t* player = progs::playerEdict();
            yaw = player->v.angles[1];
            const float r = glm::radians(yaw);
            feet = glm::vec3{player->v.origin[0], player->v.origin[1], player->v.origin[2] + player->v.mins[2]} +
                   glm::vec3{za::cos(r), za::sin(r), 0.f} * ahead + glm::vec3{-za::sin(r), za::cos(r), 0.f} * side;
        }
        e = toolgun::spawnEntryAt(i, feet, yaw + 180.f, true);
    }
    testCheck(e != nullptr, va("made %s (entry %d)", classname, i));
}

// Every entry of the file once on the map: its edict live, of its class, and no other of its class within 96 units.
void testCount(const char* stage, int expected)
{
    const progs::ServerVm vm;
    testCheck(static_cast<int>(state.entries.size()) == expected,
        va("%s: %d entries in the file (want %d)", stage, static_cast<int>(state.entries.size()), expected));
    for(const Entry& en : state.entries)
    {
        const char* classname = "";
        glm::vec3 at{0.f};
        for(const KeyValue& kv : en.keys)
        {
            if(!ZA_STRCMP(kv.key.cStr(), "classname"))
            {
                classname = kv.value.cStr();
            }
            else if(!ZA_STRCMP(kv.key.cStr(), "origin"))
            {
                sscanf(kv.value.cStr(), "%f %f %f", &at.x, &at.y, &at.z);
            }
        }
        int tracked = 0;
        for(const Live& l : state.live)
        {
            tracked += l.id == en.id && l.num > 0 && l.num < qcvm->num_edicts && !EDICT_NUM(l.num)->free ? 1 : 0;
        }
        int near = 0;
        for(int n = 1; n < qcvm->num_edicts; n++)
        {
            const edict_t* e = EDICT_NUM(n);
            if(e->free || ZA_STRCMP(PR_GetString(e->v.classname), classname) != 0)
            {
                continue;
            }
            const glm::vec3 o{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
            near += glm::length(glm::vec2{o.x - at.x, o.y - at.y}) < 96.f ? 1 : 0;
        }
        testCheck(tracked == 1 && near == 1, va("%s: entry %d %s: %d tracked, %d of its class there", stage, en.id,
                                                 classname, tracked, near));
    }
}

[[nodiscard]] bool testReady()
{
    return sv.active && svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned && cls.signon == SIGNONS;
}

void test_f()
{
    const char* step = Cmd_Argc() > 1 ? Cmd_Argv(1) : "start";
    if(!ZA_STRCMP(step, "start"))
    {
        if(!sv.active)
        {
            Con_Printf("%s: no game running (map e1m1 first)\n", testName);
            return;
        }
        test = Test{};
        test.running = true;
        if(ZA_STRCMP(vr_toolgun_permanent_dir.string, "permanent_test") != 0)
        {
            Cvar_Set("vr_toolgun_permanent_dir", "permanent_test"); // (never the shipped files)
            Cbuf_InsertText(va("map %s\n%s start\n", sv.name, testName));
            return;
        }
        // A clean file (the last run's entries gone) and the map again without them.
        state.entries.clear();
        state.next = 1;
        (void)writeFile();
        const char* map = sv.name;
        Cbuf_AddText(va("map %s\n%s make\n%s check new 3\nmap %s\n", map, testName, testName, map));
        Cbuf_AddText(va("%s check reload 3\nsave permtest_a\n%s add\n%s check added 4\n"
                        "load permtest_a\n%s check load 4\nsave permtest_b\nload permtest_b\n%s check load_again 4\n"
                        "%s remove\nmap %s\n%s check removed 3\ndisconnect\nmaxplayers 2\ncoop 1\nmap %s\n%s check coop 3\n"
                        "disconnect\ncoop 0\nmaxplayers 1\n%s done\n",
            testName, testName, testName, testName, testName, testName, map, testName, map, testName, testName));
        return;
    }
    if(!test.running)
    {
        Con_Printf("%s: not running (%s start)\n", testName, testName);
        return;
    }
    // Every step waits for the map's player to be in (a counted wait: one frame each, up to testWaitLimit).
    if(ZA_STRCMP(step, "done") != 0 && !testReady())
    {
        if(++test.waits > testWaitLimit)
        {
            testCheck(false, va("%s %s: timed out waiting for the map", step, Cmd_Argc() > 2 ? Cmd_Argv(2) : ""));
            test.waits = 0;
            return;
        }
        Cbuf_InsertText(va("wait\n%s %s %s %s\n", testName, step, Cmd_Argv(2), Cmd_Argv(3)));
        return;
    }
    test.waits = 0;
    if(!ZA_STRCMP(step, "make"))
    {
        testMake("vr_rope", nullptr, 112.f, 0.f);
        testMake("vr_crate", "Wooden Crate", 96.f, 64.f);
        testMake("item_armor1", nullptr, 96.f, 0.f);
        return;
    }
    if(!ZA_STRCMP(step, "add"))
    {
        testMake("item_armor2", nullptr, 64.f, 0.f);
        return;
    }
    if(!ZA_STRCMP(step, "remove"))
    {
        // As the toolgun's Remove takes it (removing() first, then QC's VR_Toolgun_Remove).
        const int id = maxId();
        int num = 0;
        for(const Live& l : state.live)
        {
            num = l.id == id ? l.num : num;
        }
        const bool taken = num > 0 && removing(num);
        if(taken)
        {
            const progs::ServerVm vm;
            ED_Free(EDICT_NUM(num));
        }
        testCheck(taken && !entryById(id), va("removed entry %d (edict %d)", id, num));
        return;
    }
    if(!ZA_STRCMP(step, "check"))
    {
        testCount(Cmd_Argv(2), atoi(Cmd_Argv(3)));
        return;
    }
    if(!ZA_STRCMP(step, "done"))
    {
        test.running = false;
        test.tally.verdict(testName);
        return;
    }
    Con_Printf("%s: unknown step %s\n", testName, step);
}

void list_f()
{
    if(!state.valid)
    {
        Con_Printf("permanent: no map\n");
        return;
    }
    const progs::ServerVm vm;
    Con_Printf("permanent: %s: %d entries, next %d, %d live, known %d, %d labels in the headset%s\n", state.path,
        static_cast<int>(state.entries.size()), state.next, static_cast<int>(state.live.size()), state.known, labelsQueued,
        vr_toolgun_permanent_load.value ? "" : " (not loaded: vr_toolgun_permanent_load 0)");
    for(const Entry& en : state.entries)
    {
        int num = 0;
        for(const Live& l : state.live)
        {
            num = l.id == en.id ? l.num : num;
        }
        const char* classname = "?";
        for(const KeyValue& kv : en.keys)
        {
            classname = !ZA_STRCMP(kv.key.cStr(), "classname") ? kv.value.cStr() : classname;
        }
        const edict_t* e = num > 0 && num < qcvm->num_edicts ? EDICT_NUM(num) : nullptr;
        if(e && !e->free)
        {
            Con_Printf("  %d %s: edict %d at %.0f %.0f %.0f, model %s\n", en.id, classname, num, e->v.origin[0], e->v.origin[1],
                e->v.origin[2], PR_GetString(e->v.model));
        }
        else
        {
            Con_Printf("  %d %s: not on the map\n", en.id, classname);
        }
    }
}

} // namespace

// ---------------------------------------------------------------------------------------------------------------------

bool record(edict_t* e, const Spawn& s)
{
    if(!e || e->free || !sv.active)
    {
        return false;
    }
    if(!state.valid && !locate(state))
    {
        Con_Printf("permanent: no map\n");
        return false;
    }
    state.valid = true;
    if(static_cast<int>(e->v.flags) & FL_MONSTER)
    {
        // (a monster's armour, weapons and infection are set after its spawn: not kept yet, docs/vr-port/TOOLGUN.md)
        Con_Printf("permanent: monsters are not kept yet: %s spawned for this game only\n", s.classname);
        return false;
    }
    Entry en;
    en.id = state.next++;
    setKey(en, "classname", s.classname);
    setKey(en, "origin", formatVec(&s.origin.x).cStr());
    if(s.angles != glm::vec3{0.f})
    {
        setKey(en, "angles", formatVec(&s.angles.x).cStr());
    }
    if(s.model && s.model[0])
    {
        setKey(en, "model", s.model);
    }
    if(s.key && s.key[0])
    {
        setKey(en, s.key, va("%g", static_cast<double>(s.value)));
    }
    if(s.key2 && s.key2[0])
    {
        setKey(en, s.key2, va("%g", static_cast<double>(s.value2)));
    }
    if(s.weaponFlags != 0.f)
    {
        setKey(en, "weaponflags", va("%g", static_cast<double>(s.weaponFlags)));
    }
    keepFields(en, e, s.classname);
    const int id = en.id;
    state.entries.pushBack(static_cast<Entry&&>(en));
    if(!writeFile())
    {
        state.entries.popBack();
        return false;
    }
    const int num = NUM_FOR_EDICT(e);
    state.live.pushBack(Live{num, id});
    state.known = za::max(state.known, id);
    Con_Printf("permanent: %d %s kept as entry %d of %s\n", num, s.classname, id, state.path);
    return true;
}

bool removing(int num)
{
    Live* l = liveOf(num);
    if(!l)
    {
        return false;
    }
    const int id = l->id;
    za::vectorEraseIf(state.live, [num](const Live& x) { return x.num == num; });
    if(!entryById(id))
    {
        return false;
    }
    za::vectorEraseIf(state.entries, [id](const Entry& e) { return e.id == id; });
    if(writeFile())
    {
        Con_Printf("permanent: entry %d taken out of %s\n", id, state.path);
    }
    return true;
}

int entryOf(int num)
{
    const Live* l = liveOf(num);
    return l ? l->id : 0;
}

void forget(int num)
{
    za::vectorEraseIf(state.live, [num](const Live& l) { return l.num == num; });
}

void spawnMap()
{
    forgetMap();
    if(!locate(state))
    {
        return;
    }
    state.valid = true;
    readFile();
    state.known = maxId();
    if(state.entries.empty() || vr_toolgun_permanent_load.value == 0.f)
    {
        return;
    }
    int made = 0;
    for(const Entry& en : state.entries)
    {
        made += spawnEntry(en) > 0 ? 1 : 0;
    }
    Con_DPrintf("permanent: %d of %d entities from %s\n", made, static_cast<int>(state.entries.size()), state.path);
}

const char* saveLines()
{
    savedLines.clear();
    if(!state.valid)
    {
        return "";
    }
    savedLines += va("// qvrperm %d\n", state.known);
    for(const Live& l : state.live)
    {
        savedLines += va("// qvrperme %d %d\n", l.num, l.id);
    }
    return savedLines.cStr();
}

void readSaveLines(const char* text)
{
    staged = Staged{};
    staged.valid = true;
    if(const char* l = text ? ZA_STRSTR(text, "\n// qvrperm ") : nullptr)
    {
        staged.known = za::max(0, atoi(l + 12));
    }
    for(const char* l = text ? ZA_STRSTR(text, "\n// qvrperme ") : nullptr; l; l = ZA_STRSTR(l + 1, "\n// qvrperme "))
    {
        Live v;
        if(sscanf(l + 1, "// qvrperme %d %d", &v.num, &v.id) == 2 && v.num > 0 && v.id > 0)
        {
            staged.live.pushBack(v);
        }
    }
}

void restoreAfterLoad()
{
    if(!staged.valid)
    {
        return;
    }
    staged.valid = false;
    if(!state.valid)
    {
        return;
    }
    // The save's edicts are its entries (what spawnMap made for the load's map was replaced by them).
    state.live.clear();
    for(const Live& l : staged.live)
    {
        if(l.num < qcvm->num_edicts && !EDICT_NUM(l.num)->free && entryById(l.id))
        {
            state.live.pushBack(l);
        }
    }
    // The entries the save never knew (added to the file since): made now, once (their models were precached with the
    // load's map). One it knew and has not (taken, broken, removed in that game) stays gone.
    int made = 0;
    if(vr_toolgun_permanent_load.value != 0.f)
    {
        const progs::ServerVm vm;
        for(const Entry& en : state.entries)
        {
            if(en.id > staged.known && !idLive(en.id))
            {
                made += spawnEntry(en) > 0 ? 1 : 0;
            }
        }
    }
    state.known = maxId();
    if(made > 0)
    {
        Con_DPrintf("permanent: %d entities added to the map since the save\n", made);
    }
}

void labels(const hands::State& s)
{
    if(!s.valid || !VR_IsActive() || flatplay::active())
    {
        return;
    }
    labelsQueued = 0;
    forEachLabel([&s](const glm::vec3& p, int id) {
        labelsQueued++;
        const glm::vec3 to = p - s.head;
        const float dist = za::max(glm::length(to), 1.f);
        const glm::vec3 facing{glm::degrees(-za::asin(za::clamp(to.z / dist, -1.f, 1.f))), glm::degrees(za::atan2(to.y, to.x)), 0.f};
        const float scale = za::clamp(dist * 0.0035f, 0.08f, 4.f); // (about the same size in view near or far)
        text3d::queueOverlay(va("permanent %d", id), p, facing, scale, {}, 0.45f, &labelTint);
    });
}

void drawFlat()
{
    if(VR_IsActive() && !flatplay::active())
    {
        return;
    }
    glm::vec3 fwd, right, up;
    const glm::vec3 org{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    hands::angleVectors(glm::vec3{r_refdef.viewangles[0], r_refdef.viewangles[1], r_refdef.viewangles[2]}, fwd, right, up);
    const float tanX = za::tan(glm::radians(za::clamp(r_refdef.fov_x, 1.f, 179.f) * 0.5f));
    const float tanY = za::tan(glm::radians(za::clamp(r_refdef.fov_y, 1.f, 179.f) * 0.5f));
    // The view's rectangle in the canvas (the gui's pixels; r_refdef.vrect is in GL pixels), as the coop markers'.
    const float kx = static_cast<float>(vid.guiwidth) / static_cast<float>(za::max(1, glwidth));
    const float ky = static_cast<float>(vid.guiheight) / static_cast<float>(za::max(1, glheight));
    const float x0 = r_refdef.vrect.x * kx, y0 = r_refdef.vrect.y * ky;
    const float hw = r_refdef.vrect.width * kx * 0.5f, hh = r_refdef.vrect.height * ky * 0.5f;
    const float cs = 8.f * za::max(1.f, za::floor(hh * 4.f / 540.f) * 0.5f);
    bool canvas = false;
    forEachLabel([&](const glm::vec3& p, int id) {
        const glm::vec3 d = p - org;
        const float depth = glm::dot(d, fwd);
        if(depth < 4.f)
        {
            return;
        }
        const glm::vec2 n{glm::dot(d, right) / (depth * tanX), glm::dot(d, up) / (depth * tanY)};
        if(n.x < -1.f || n.x > 1.f || n.y < -1.f || n.y > 1.f)
        {
            return;
        }
        if(!canvas)
        {
            GL_SetCanvas(CANVAS_DEFAULT);
            canvas = true;
        }
        const char* text = va("permanent %d", id);
        const float w = static_cast<float>(ZA_STRLEN(text)) * cs;
        const float x = x0 + hw + n.x * hw - w * 0.5f, y = y0 + hh - n.y * hh - cs;
        const float black[3]{0.f, 0.f, 0.f};
        Draw_FillEx(x - 2.f, y - 2.f, w + 4.f, cs + 4.f, black, 0.4f);
        GL_PushCanvasColor(labelTint.r, labelTint.g, labelTint.b, 1.f);
        Draw_StringEx(x, y, cs, text);
        GL_PopCanvasColor();
    });
}

void registerCommands()
{
    Cmd_AddCommand("vr_toolgun_permanent_list", list_f);
    Cmd_AddCommand(testName, test_f);
}

} // namespace qvr::permanent

// sv_main.c SV_SpawnServer: right after ED_LoadFromFile (the map's own entities), the companion file's.
extern "C" void VR_Permanent_SpawnMap(void)
{
    qvr::permanent::spawnMap();
}

// gl_screen.c, the seat's 2D pass with the coop markers (flat screen): the labels.
extern "C" void VR_PermanentLabelsDraw(void)
{
    qvr::permanent::drawFlat();
}

// SaveData_Fill: the save's "// qvrperm" lines ("" none; valid until the next).
extern "C" const char* VR_SavePermanentLines(void)
{
    return qvr::permanent::saveLines();
}
