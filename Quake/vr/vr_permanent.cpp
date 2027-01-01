// vr_permanent.cpp -- permanent entities (vr_permanent.hpp; docs/vr-port/TOOLGUN.md, "Permanent entities"): the
// toolgun's spawns kept in a companion file for the map, spawned with it at every load; a save's own copies kept.

#include "vr_geom.hpp"
#include "vr_agaltammo.hpp"
#include "vr_toolact_local.hpp"
#include "vr_connection.hpp"
#include "vr_protocol.hpp"
#include "vr_setup_hosted.hpp"
#include "vr_toolgun_catalog.hpp"
#include "vr_toolgun_server.hpp"
#include "vr_seat_observations.hpp"
#include "vr_permanent_labels.hpp"
#include "vr_permanent.hpp"
#include "vr_permanent_path.hpp"
#include <stdio.h>

#include "q_stdinc.h"
#include "q_limits.h"
#include "cvar.h"
#include "cmd.h"
#include "common.h"
#include "pr_comp.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "host.h"
#include "vr_api_host.h"
#include "vr_api_progs.h"

#include "vr_api_content.h"
#include "mathlib.h"
#include "progs.h"
#include "strl_fn.h"
#include "world.h"
#include "cvars/vr_cvars_toolgun.hpp"
#include "vr_engine_server.hpp"
#include "vr_box3d.hpp"
#include "vr_climbrope.hpp"
#include "vr_files.hpp"
#include "vr_hands.hpp"
#include "vr_ladders.hpp"
#include "vr_mem.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"

#include "Zancle/Algorithm/Erase.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strcpy.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strrchr.hpp"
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

extern "C"
{
    void VR_OnEntitySpawned(edict_t* ent); // vr_progs.cpp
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
    int                  id{0};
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
    bool valid{false}; // a map's file looked for (spawnMap)
    char map[MAX_QPATH]{};
    char game[MAX_QPATH]{};  // the folder the map came from (VR_MapGameFolder: id1, hipnotic, a map package's)
    char path[MAX_OSPATH]{}; // quakevr/<dir>/<game>/<map>.ent
    za::Vector<Entry> entries;
    int               next{1}; // the next entry's number (never reused: a save knows them by it)
    za::Vector<Live>  live;
    int               known{0}; // the highest entry this game has known (saved: a save's load spawns those after it)
};
MapState permanentState; // seat-shared: the server's map's (one server)

// A save's lines, read before its load (readSaveLines), used after it (restoreAfterLoad).
struct Staged
{
    bool             valid{false};
    int              known{0};
    za::Vector<Live> live;
};
Staged     staged;     // seat-shared: the server's load (one server)
za::String savedLines; // seat-shared: saveLines' text (valid until its next call)

// A permanent entity the physgun let go of (moved): its entry rewritten where it comes to rest (a frozen one at once; a
// dropped prop where it lands).
struct Move
{
    int       num{0};
    glm::vec3 last{0.f};
    int       still{0}; // frames it has not moved
    int       frames{0};
};
za::Vector<Move> moves;                  // seat-shared: the server's (one server)
constexpr float  moveStill       = 0.1f; // units a frame: at rest
constexpr int    moveStillFrames = 36;   // frames at rest before its entry is written (half a second)
constexpr int    moveGiveUp      = 720;  // frames at most (10 s: one still sliding written where it is then)

// The fields a class's look is held in once spawned (set by the toolgun after its spawn function, as a map's keys would
// be: a rope's top, its length, a pole's style), recorded from the entity over its spawn keys. ':v' a vector.
struct Kept
{
    const char* classname;
    const char* fields; // space-separated
};
constexpr const char* ropeFields =
    "origin:v rope_length rope_thickness rope_segments rope_mass rope_stiffness rope_damping "
    "rope_style rope_pinned rope_slack rope_end:v";
constexpr Kept keptFields[] = {
    {"vr_rope", ropeFields},
    {"vr_chain", ropeFields},
    {"vr_pole", ropeFields},
};

void forgetMap()
{
    permanentState.valid = false;
    permanentState.entries.clear();
    permanentState.live.clear();
    permanentState.next   = 1;
    permanentState.known  = 0;
    permanentState.map[0] = permanentState.game[0] = permanentState.path[0] = '\0';
    moves.clear();
}

// Forgotten with the server's world (a map, a changelevel, a load): its edicts are another world's.
// seat-shared: the server's reset hook
mem::Reset serverWorldReset{"permanent", mem::ResetEvent::ServerWorld, mem::ResetPhase::World, &forgetMap};

// The map's game folder and the file's path (false: no map).
bool locate(MapState& m)
{
    if (!sv.worldmodel || !sv.name[0])
    {
        return false;
    }
    q_strlcpy(m.map, sv.name, sizeof(m.map));
    companionPath(m.map, m.path, m.game);
    return true;
}

[[nodiscard]] int maxId()
{
    int most = 0;
    for (const Entry& e : permanentState.entries)
    {
        most = za::max(most, e.id);
    }
    return most;
}

// The file read into state.entries (none: no file).
void readFile()
{
    za::String text;
    if (!files::readText(permanentState.path, text))
    {
        return;
    }
    const char* data = text.cStr();
    if (const char* n = ZA_STRSTR(data, "// next "))
    {
        permanentState.next = za::max(1, atoi(n + 8));
    }
    while ((data = COM_Parse(data)) != nullptr)
    {
        if (com_token[0] != '{')
        {
            Con_Warning("permanent: %s: \"%s\" where a { was expected: the rest not read\n", permanentState.path, com_token);
            break;
        }
        Entry e;
        bool  closed = false;
        while ((data = COM_Parse(data)) != nullptr)
        {
            if (com_token[0] == '}')
            {
                closed = true;
                break;
            }
            KeyValue kv;
            kv.key = com_token;
            if ((data = COM_Parse(data)) == nullptr || com_token[0] == '}')
            {
                break;
            }
            if (!ZA_STRCMP(kv.key.cStr(), "_permanent"))
            {
                e.id = atoi(com_token);
                continue;
            }
            kv.value = com_token;
            e.keys.pushBack(static_cast<KeyValue&&>(kv));
        }
        if (!closed)
        {
            Con_Warning("permanent: %s: an entity not closed: the rest not read\n", permanentState.path);
            break;
        }
        if (e.id <= 0)
        {
            Con_Warning("permanent: %s: an entity without its \"_permanent\" number: skipped\n", permanentState.path);
            continue;
        }
        permanentState.entries.pushBack(static_cast<Entry&&>(e));
    }
    permanentState.next = za::max(permanentState.next, maxId() + 1);
}

[[nodiscard]] bool writeFile()
{
    za::String out;
    out += va(
        "// Quake VR: permanent entities for %s/%s, spawned with the map (docs/vr-port/TOOLGUN.md, \"Permanent entities\").\n"
        "// Written by the toolgun (its panel's Permanent switch): each block is a map entity's keys, \"_permanent\" its number.\n",
        permanentState.game,
        permanentState.map);
    out += va("// next %d\n", permanentState.next);
    for (const Entry& e : permanentState.entries)
    {
        out += va("{\n\"_permanent\" \"%d\"\n", e.id);
        for (const KeyValue& kv : e.keys)
        {
            out += va("\"%s\" \"%s\"\n", kv.key.cStr(), kv.value.cStr());
        }
        out += "}\n";
    }
    char dir[MAX_OSPATH];
    q_strlcpy(dir, permanentState.path, sizeof(dir));
    if (char* slash = ZA_STRRCHR(dir, '/'))
    {
        *slash = '\0';
        files::createDirectories(dir);
    }
    if (!files::writeText(permanentState.path, za::StringView{out.cStr(), out.size()}))
    {
        Con_Printf("permanent: %s COULD NOT BE WRITTEN\n", permanentState.path);
        return false;
    }
    return true;
}

[[nodiscard]] const Entry* entryById(int id)
{
    for (const Entry& e : permanentState.entries)
    {
        if (e.id == id)
        {
            return &e;
        }
    }
    return nullptr;
}

[[nodiscard]] Live* liveOf(int num)
{
    for (Live& l : permanentState.live)
    {
        if (l.num == num)
        {
            return &l;
        }
    }
    return nullptr;
}

[[nodiscard]] bool idLive(int id)
{
    for (const Live& l : permanentState.live)
    {
        if (l.id == id && l.num > 0 && l.num < qcvm->num_edicts && !EDICT_NUM(l.num)->free)
        {
            return true;
        }
    }
    return false;
}

// Entry `en` made as a map's entity is (its keys parsed by the map's parser), as a live spawn: an item placed at once,
// a torch kept an entity (box3d::runLiveSpawn). The server's VM current. 0: not made.
int spawnEntry(const Entry& en)
{
    // A ladder (vr_ladders.cpp): no spawn function; made from its keys (its brushes the next frame: in a save's load,
    // the save's edicts replace it before then).
    const auto keyOf = [&en](const char* key) -> const char*
    {
        for (const KeyValue& kv : en.keys)
        {
            if (!ZA_STRCMP(kv.key.cStr(), key))
            {
                return kv.value.cStr();
            }
        }
        return nullptr;
    };
    if (ladders::isClass(keyOf("classname")))
    {
        edict_t* l = ladders::makeFromKeys(keyOf);
        if (!l)
        {
            return 0;
        }
        const int num = NUM_FOR_EDICT(l);
        permanentState.live.pushBack(Live{num, en.id});
        return num;
    }
    za::String text{"{\n"};
    for (const KeyValue& kv : en.keys)
    {
        text += va("\"%s\" \"%s\"\n", kv.key.cStr(), kv.value.cStr());
    }
    text += "}\n";
    const char* data = COM_Parse(text.cStr()); // ({)
    edict_t*    e    = ED_Alloc();
    ED_ParseEdict(data, e);
    if (e->free)
    {
        return 0;
    }
    const char* given = PR_GetString(e->v.classname);
    if (!given[0])
    {
        Con_Printf("permanent: entry %d has no classname\n", en.id);
        ED_Free(e);
        return 0;
    }
    const char*  classname = given;
    const func_t fn        = box3d::liveSpawnFunction(classname);
    if (!fn)
    {
        Con_Printf("permanent: entry %d: no spawn function %s here\n", en.id, given);
        ED_Free(e);
        return 0;
    }
    if (classname != given) // (an explicit ad_/cu_ variant: its plain name)
    {
        char* copy     = nullptr;
        e->v.classname = PR_AllocString(static_cast<int>(ZA_STRLEN(classname)) + 1, &copy);
        // NOLINTNEXTLINE(clang-analyzer-security.insecureAPI.strcpy): copy: allocated strlen + 1
        ZA_STRCPY(copy, classname);
    }
    const char* kit   = keyOf("_kit");
    int         armed = 0, alt = 0, beast = 0, asMap = 0;
    float       armour[6]{};
    const bool  monster = keyOf("_monster") && kit &&
                          sscanf(kit,
                                 "%d %d %d %d %f %f %f %f %f %f",
                                 &armed,
                                 &alt,
                                 &beast,
                                 &asMap,
                                 &armour[0],
                                 &armour[1],
                                 &armour[2],
                                 &armour[3],
                                 &armour[4],
                                 &armour[5]) == 10;
    if (asMap && !armed)
        armour[3] = -1.f; // Keep map rolls when replaying an as-map spawn.
    const auto spawn = [&]
    {
        if (!monster)
            return box3d::runLiveSpawn(e, fn);
        const progs::ToolSpawn plain(!asMap);
        float*                 hold = beast ? progs::bindings().arHoldRoll : nullptr;
        const float            was  = hold ? *hold : 0.f;
        if (hold)
            *hold = 1.f;
        const int before          = agaltammo::toolgunForce();
        agaltammo::toolgunForce() = armed ? (alt ? 1 : 0) : -1;
        const bool ok             = box3d::runLiveSpawn(e, fn);
        agaltammo::toolgunForce() = before;
        if (hold)
            *hold = was;
        if (ok && !e->free && (static_cast<int>(e->v.flags) & FL_MONSTER))
            toolgun::restoreMonster(e, armed != 0, beast != 0, armour);
        return ok && !e->free;
    };
    if (!spawn())
    {
        return 0;
    }
    VR_OnEntitySpawned(e);
    const int num = NUM_FOR_EDICT(e);
    permanentState.live.pushBack(Live{num, en.id});
    return num;
}

[[nodiscard]] za::String formatVec(const float* v)
{
    za::String s;
    // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): v is a vec3 (3 floats)
    s = va("%g %g %g", static_cast<double>(v[0]), static_cast<double>(v[1]), static_cast<double>(v[2]));
    return s;
}

void setKey(Entry& en, const char* key, const char* value)
{
    for (KeyValue& kv : en.keys)
    {
        if (!ZA_STRCMP(kv.key.cStr(), key))
        {
            kv.value = value;
            return;
        }
    }
    KeyValue kv;
    kv.key   = key;
    kv.value = value;
    en.keys.pushBack(static_cast<KeyValue&&>(kv));
}

// The kept fields of `e`'s class (keptFields) over its spawn keys.
void keepFields(Entry& en, const edict_t* e, const char* classname)
{
    for (const Kept& k : keptFields)
    {
        if (ZA_STRCMP(k.classname, classname) != 0)
        {
            continue;
        }
        const char* p = k.fields;
        while (*p)
        {
            char      name[64];
            za::SizeT n = 0;
            while (*p && *p != ' ' && n + 1 < sizeof(name))
            {
                name[n++] = *p++;
            }
            name[n] = '\0';
            while (*p == ' ')
            {
                p++;
            }
            const bool vec = n > 2 && !ZA_STRCMP(name + n - 2, ":v");
            if (vec)
            {
                name[n - 2] = '\0';
            }
            const int ofs = ED_FindFieldOffset(name);
            if (ofs < 0)
            {
                continue;
            }
            const float* f = reinterpret_cast<const float*>(&e->v) + ofs;
            if (vec)
            {
                if (f[0] != 0.f || f[1] != 0.f || f[2] != 0.f || !ZA_STRCMP(name, "origin"))
                {
                    setKey(en, name, formatVec(f).cStr());
                }
            }
            else if (f[0] != 0.f)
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
    if (e->v.absmax[2] > e->v.absmin[2])
    {
        return glm::vec3{(e->v.absmin[0] + e->v.absmax[0]) * 0.5f,
                         (e->v.absmin[1] + e->v.absmax[1]) * 0.5f,
                         e->v.absmax[2] + 6.f};
    }
    const glm::vec3            top{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
    const progs::FieldOffsets& f   = progs::fields();
    const glm::vec3            end = f.rope_end >= 0 ? progs::fieldVec(e, f.rope_end) : glm::vec3{0.f};
    if (end != glm::vec3{0.f})
    {
        return (top + end) * 0.5f;
    }
    return top - glm::vec3{0.f, 0.f, progs::fieldFloatOr(e, f.rope_length, 0.f) * 0.5f};
}


// ---------------------------------------------------------------------------------------------------------------------
// The test: vr_toolgun_permanent_test (docs/vr-port/TOOLGUN.md, "Permanent entities"): a rope, a prop and an item made
// permanent in the map running, then the map reloaded, a save made and an entry added after it, the save loaded
// (the new entry spawned once, the save's kept), saved and loaded again, an entry removed, a coop server started: each
// entry there exactly once each time, its edict and no copy of its class beside it.

struct PermanentTest
{
    int            seat{};
    bool           running{false};
    testkit::Tally tally;
    int            waits{0};
    // (ladders) The crate and the ladder the physgun moved (`move`): their entries and where they went.
    int       movedId[2]{0, 0};
    glm::vec3 movedTo[2]{};
    glm::vec3 movedFrom[2]{};
};
PermanentTest         test; // seat-shared: a debug test (one at a time)
constexpr const char* testName      = "vr_toolgun_permanent_test";
constexpr int         testWaitLimit = 720; // frames for a map's client to come in (10 s of game time)

void testCheck(bool ok, const char* what)
{
    if (test.tally.check(ok, testName, what))
    {
        Con_Printf("%s: ok %s\n", testName, what);
    }
}

// Entry `i` of the spawn list whose class is `classname` (and label `label` when given), -1 none.
[[nodiscard]] int entryNamed(const char* classname, const char* label)
{
    for (int i = 0; i < toolgun::spawnableCount(); i++)
    {
        if (!ZA_STRCMP(toolgun::spawnableClass(i), classname) && (!label || !ZA_STRCMP(toolgun::spawnableName(i), label)))
        {
            return i;
        }
    }
    return -1;
}

// One made `ahead` units in front of the player, `side` across, as the spawn tool makes it with Permanent on; an item
// that fell out of the level there (its box in a wall: e1m1's start is a narrow hall) tried 32 units further on.
// `check` the test's tally.
void testMake(int seat, const char* classname, const char* label, float ahead, float side, void (*check)(bool, const char*) = testCheck)
{
    const int i = entryNamed(classname, label);
    edict_t*  e = nullptr;
    for (int tries = 0; tries < 6 && i >= 0 && !e; tries++, ahead += 32.f)
    {
        auto* player = progs::loopbackPlayer(seat);
        if (!player)
            break;
        glm::vec3 feet{0.f};
        float     yaw = 0.f;
        {
            const progs::ServerVm vm;
            yaw           = player->v.angles[1];
            const float r = glm::radians(yaw);
            feet = glm::vec3{player->v.origin[0], player->v.origin[1], player->v.origin[2] + player->v.mins[2]} +
                   glm::vec3{za::cos(r), za::sin(r), 0.f} * ahead + glm::vec3{-za::sin(r), za::cos(r), 0.f} * side;
        }
        e = toolgun::spawnEntryAt(player, i, feet, yaw + 180.f, true);
    }
    check(e != nullptr, va("made %s (entry %d)", classname, i));
}

// Every entry of the file once on the map: its edict live, of its class, and no other of its class within 96 units.
void testCount(const char* stage, int expected)
{
    const progs::ServerVm vm;
    testCheck(static_cast<int>(permanentState.entries.size()) == expected,
              va("%s: %d entries in the file (want %d)", stage, static_cast<int>(permanentState.entries.size()), expected));
    for (const Entry& en : permanentState.entries)
    {
        const char* classname = "";
        glm::vec3   at{0.f};
        for (const KeyValue& kv : en.keys)
        {
            if (!ZA_STRCMP(kv.key.cStr(), "classname"))
            {
                classname = kv.value.cStr();
            }
            else if (!ZA_STRCMP(kv.key.cStr(), "origin"))
            {
                sscanf(kv.value.cStr(), "%f %f %f", &at.x, &at.y, &at.z);
            }
        }
        int tracked = 0;
        for (const Live& l : permanentState.live)
        {
            tracked += l.id == en.id && l.num > 0 && l.num < qcvm->num_edicts && !EDICT_NUM(l.num)->free ? 1 : 0;
        }
        int near = 0;
        for (int n = 1; n < qcvm->num_edicts; n++)
        {
            const edict_t* e = EDICT_NUM(n);
            if (e->free || ZA_STRCMP(PR_GetString(e->v.classname), classname) != 0)
            {
                continue;
            }
            const glm::vec3 o{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
            near += glm::length(glm::vec2{o.x - at.x, o.y - at.y}) < 96.f ? 1 : 0;
        }
        testCheck(tracked == 1 && near == 1,
                  va("%s: entry %d %s: %d tracked, %d of its class there", stage, en.id, classname, tracked, near));
        if (ladders::isClass(classname))
        {
            // (A ladder: its rails and rungs made once, a save's or the map's: not doubled.)
            int num = 0;
            for (const Live& l : permanentState.live)
            {
                num = l.id == en.id ? l.num : num;
            }
            const int want = num > 0 && !EDICT_NUM(num)->free ? ladders::brushesWanted(ladders::paramsOf(EDICT_NUM(num)))
                                                              : -1;
            testCheck(num > 0 && ladders::brushCount(num) == want,
                      va("%s: entry %d ladder %d: %d brushes (want %d)", stage, en.id, num, ladders::brushCount(num), want));
        }
        for (int k = 0; k < 2; k++)
        {
            if (test.movedId[k] == en.id && !ZA_STRCMP(stage, "moved"))
            {
                // (Moved by the physgun before the reload: at its new place, not its old.)
                int num = 0;
                for (const Live& l : permanentState.live)
                {
                    num = l.id == en.id ? l.num : num;
                }
                const edict_t*  e   = num > 0 ? EDICT_NUM(num) : nullptr;
                const glm::vec2 o   = e ? glm::vec2{e->v.origin[0], e->v.origin[1]} : glm::vec2{1e9f};
                const float     off = glm::length(o - glm::vec2{test.movedTo[k]});
                const float     old = glm::length(o - glm::vec2{test.movedFrom[k]});
                testCheck(e && off < 8.f && old > 40.f,
                          va("moved: entry %d %s at its new place (%.1f off it, %.0f from its old)", en.id, classname, off, old));
            }
        }
    }
}

[[nodiscard]] bool testReady(int seat)
{
    const int slot = seat::serverSlot(seat);
    return slot >= 0 && svs.clients[slot].active && svs.clients[slot].spawned && svs.clients[slot].edict &&
           seatobs::signedOn(seat);
}

// (bugsweep) The tests' folder set and the map loaded from it: the file's path is the map load's (locate), so a map
// loaded before vr_toolgun_permanent_dir was set (the Debug menu's "Test Permanent Entities" sets it, then starts the
// test) still had the shipped file's path, and the clean start wrote over it (e1m1's shipped placements wiped).
[[nodiscard]] bool testFolderLoaded()
{
    return !ZA_STRCMP(vr_toolgun_permanent_dir.string, "permanent_test") &&
           ZA_STRSTR(permanentState.path, "/permanent_test/");
}

void permanentTest_f()
{
    const char* step = Cmd_Argc() > 1 ? Cmd_Argv(1) : "start";
    if (!ZA_STRCMP(step, "start"))
    {
        if (!sv.active)
        {
            Con_Printf("%s: no game running (map e1m1 first)\n", testName);
            return;
        }
        test         = PermanentTest{};
        test.seat    = Cmd_LocalSeat();
        test.running = true;
        if (!testFolderLoaded())
        {
            Cvar_Set("vr_toolgun_permanent_dir", "permanent_test"); // (never the shipped files)
            Cbuf_InsertText(va("map %s\n%s start\n", Cmd_Quote(sv.name), testName));
            return;
        }
        // A clean file (the last run's entries gone) and the map again without them.
        permanentState.entries.clear();
        permanentState.next = 1;
        (void)writeFile();
        const char* map = sv.name;
        Cbuf_AddText(va("map %s\n%s make\nwait\nwait\n%s check new 6\nmap %s\n",
                        Cmd_Quote(map),
                        testName,
                        testName,
                        Cmd_Quote(map))); // (a ladder's brushes: the next frame)
        Cbuf_AddText(
            va("%s check reload 6\nsave permtest_a\n%s add\n%s check added 7\n"
               "load permtest_a\n%s check load 7\nsave permtest_b\nload permtest_b\n%s check load_again 7\n"
               "%s remove\nmap %s\n%s check removed 6\n",
               testName,
               testName,
               testName,
               testName,
               testName,
               testName,
               Cmd_Quote(map),
               testName));
        Cbuf_AddText(
            va("%s move\n%s settled\nmap %s\n%s check moved 6\n"
               "disconnect\nmaxplayers 2\ncoop 1\nmap %s\n%s check coop 6\n"
               "disconnect\ncoop 0\nmaxplayers 1\n%s done\n",
               testName,
               testName,
               Cmd_Quote(map),
               testName,
               Cmd_Quote(map),
               testName,
               testName));
        return;
    }
    if (!test.running)
    {
        Con_Printf("%s: not running (%s start)\n", testName, testName);
        return;
    }
    // Every step waits for the map's player to be in (a counted wait: one frame each, up to testWaitLimit).
    if (ZA_STRCMP(step, "done") != 0 && !testReady(test.seat))
    {
        if (++test.waits > testWaitLimit)
        {
            testCheck(false, va("%s %s: timed out waiting for the map", step, Cmd_Argc() > 2 ? Cmd_Argv(2) : ""));
            test.waits = 0;
            return;
        }
        Cbuf_InsertText(va("wait\n%s %s %s %s\n", testName, step, Cmd_Argv(2), Cmd_Argv(3)));
        return;
    }
    test.waits = 0;
    if (!ZA_STRCMP(step, "make"))
    {
        testMake(test.seat, "monster_army", nullptr, 240.f, 0.f);
        testMake(test.seat, "vr_rope", nullptr, 112.f, 0.f);
        testMake(test.seat, "vr_crate", "Wooden Crate", 96.f, 64.f);
        testMake(test.seat, "item_armor1", nullptr, 96.f, 0.f);
        testMake(test.seat, "vr_ladder", nullptr, 128.f, -64.f); // (ladders: standing, wood)
        // (enfpack2) The Items tab's enforcer pack, with its own model.
        testMake(test.seat, "item_vr_enfpack", nullptr, 160.f, 32.f); // (clear of the coop starts)
        const progs::ServerVm vm;
        int                   packs = 0;
        for (int n = 1; n < qcvm->num_edicts; n++)
        {
            const edict_t* e = EDICT_NUM(n);
            packs += !e->free && !ZA_STRCMP(PR_GetString(e->v.classname), "item_vr_enfpack") &&
                             !ZA_STRCMP(PR_GetString(e->v.model), "progs/vrenfpack.mdl")
                         ? 1
                         : 0;
        }
        testCheck(packs == 1, va("the enforcer's pack made with its own model (%d)", packs));
        return;
    }
    if (!ZA_STRCMP(step, "move"))
    {
        // (ladders) The crate and the ladder moved 48 units towards the player (open floor) and turned by the physgun,
        // let go of frozen (as dragEnd lets go).
        const char* classes[2] = {"vr_crate", "vr_ladder"};
        for (int k = 0; k < 2; k++)
        {
            int num = 0, id = 0;
            for (const Live& l : permanentState.live)
            {
                const progs::ServerVm vm;
                if (l.num > 0 && l.num < qcvm->num_edicts && !EDICT_NUM(l.num)->free &&
                    !ZA_STRCMP(PR_GetString(EDICT_NUM(l.num)->v.classname), classes[k]))
                {
                    num = l.num;
                    id  = l.id;
                }
            }
            glm::vec3 from{0.f}, to{0.f};
            float     yaw = 0.f;
            if (num > 0)
            {
                const progs::ServerVm vm;
                const edict_t*        e = EDICT_NUM(num);
                from                    = glm::vec3{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
                yaw                     = e->v.angles[1] + 30.f;
                // (Away from the player, else across, else towards him: the first way with 80 units clear at 16 up, so
                // the coop server's second player does not shove it off its place.)
                const edict_t* player = progs::loopbackPlayer(test.seat);
                glm::vec3      away{from.x - player->v.origin[0], from.y - player->v.origin[1], 0.f};
                away = glm::length(away) > 1.f ? glm::normalize(away) : glm::vec3{1.f, 0.f, 0.f};
                const glm::vec3 ways[4] = {away, glm::vec3{-away.y, away.x, 0.f}, glm::vec3{away.y, -away.x, 0.f}, -away};
                glm::vec3 way = ways[3];
                for (const glm::vec3& w : ways)
                {
                    vec3_t a{from.x, from.y, from.z + 16.f}, b{from.x + w.x * 80.f, from.y + w.y * 80.f, from.z + 16.f};
                    if (SV_Move(a, vec3_origin, vec3_origin, b, MOVE_NOMONSTERS, EDICT_NUM(num)).fraction >= 1.f)
                    {
                        way = w;
                        break;
                    }
                }
                to = from + way * 48.f + glm::vec3{0.f, 0.f, 8.f};
            }
            test.movedId[k]   = id;
            test.movedFrom[k] = from;
            test.movedTo[k]   = to;
            testCheck(num > 0 && toolgun::physgunMove(progs::loopbackPlayer(test.seat), num, to, yaw),
                      va("the physgun moved the %s (entry %d, edict %d)", classes[k], id, num));
        }
        return;
    }
    if (!ZA_STRCMP(step, "settled"))
    {
        // Its entries rewritten once they are still (a counted wait: one frame a try).
        if (settling())
        {
            if (++test.waits > testWaitLimit)
            {
                testCheck(false, "settled: timed out waiting for the moved ones to come to rest");
                test.waits = 0;
                return;
            }
            Cbuf_InsertText(va("wait\n%s settled\n", testName));
            return;
        }
        test.waits = 0;
        for (int k = 0; k < 2; k++)
        {
            const Entry* en = entryById(test.movedId[k]);
            glm::vec3    at{1e9f};
            for (za::SizeT i = 0; en && i < en->keys.size(); i++)
            {
                const KeyValue& kv = en->keys[i];
                if (!ZA_STRCMP(kv.key.cStr(), "origin"))
                {
                    sscanf(kv.value.cStr(), "%f %f %f", &at.x, &at.y, &at.z);
                }
            }
            testCheck(en && glm::length(glm::vec2{at} - glm::vec2{test.movedTo[k]}) < 8.f,
                      va("settled: entry %d's origin is where it was moved (%.0f %.0f)", test.movedId[k], at.x, at.y));
        }
        return;
    }
    if (!ZA_STRCMP(step, "add"))
    {
        testMake(test.seat, "item_armor2", nullptr, 64.f, 0.f);
        return;
    }
    if (!ZA_STRCMP(step, "remove"))
    {
        // As the toolgun's Remove takes it (removing() first, then QC's VR_Toolgun_Remove).
        const int id  = maxId();
        int       num = 0;
        for (const Live& l : permanentState.live)
        {
            num = l.id == id ? l.num : num;
        }
        const bool taken = num > 0 && removing(num);
        if (taken)
        {
            const progs::ServerVm vm;
            ED_Free(EDICT_NUM(num));
        }
        testCheck(taken && !entryById(id), va("removed entry %d (edict %d)", id, num));
        return;
    }
    if (!ZA_STRCMP(step, "check"))
    {
        testCount(Cmd_Argv(2), atoi(Cmd_Argv(3)));
        return;
    }
    if (!ZA_STRCMP(step, "done"))
    {
        test.running = false;
        test.tally.verdict(testName);
        return;
    }
    Con_Printf("%s: unknown step %s\n", testName, step);
}

// ---------------------------------------------------------------------------------------------------------------------
// The load test: vr_toolgun_permanent_loadtest (docs/vr-port/TOOLGUN.md, "Permanent entities"; his ask 2026-12-01: they
// took a split second to appear after a quickload): a rope, a crate, an armour and a ladder made permanent and a save
// made; then the save loaded, the map started again and a changelevel to it. On the first frame drawn after each
// sign-on every entry is there and drawn at its spot: the entity in the frame's list at its edict's origin, the rope's
// points received, the ladder's rails drawn and its brushes made. A screenshot of the load's first frame.

struct LoadSeen
{
    int num{0};
    int id{0};
    int frame{0}; // the frame after sign-on it was first drawn at its spot (1: the first; 0: not yet)
};

struct LoadTest
{
    int                  seat{};
    bool                 running{false};
    testkit::Tally       tally;
    char                 stage[16]{};    // the load watched ("" none)
    bool                 spawned{false}; // its server has spawned (spawnMap): the next frames after sign-on are its
    int                  waits{0};       // host frames it has been watched (testWaitLimit at most)
    int                  frames{0};      // frames drawn after its sign-on
    int                  early{0};       // frames of its world drawn before its sign-on
    int                  lastFrame{-1};  // the host frame drawCheck last ran (once a frame: it is called in each eye)
    za::Vector<LoadSeen> seen;
};
LoadTest              loadTest; // seat-shared: a debug test (one at a time)
constexpr const char* loadTestName   = "vr_toolgun_permanent_loadtest";
constexpr int         loadTestFrames = 72; // frames after sign-on watched for a late one (a second of game time)

void loadCheck(bool ok, const char* what)
{
    if (loadTest.tally.check(ok, loadTestName, what))
    {
        Con_Printf("%s: ok %s\n", loadTestName, what);
    }
}

// The watched load's verdicts (every entry drawn on frame 1), then the test's next load.
void loadStageEnd()
{
    const char* stage = loadTest.stage;
    Con_Printf("%s: %s: %d frames of its world drawn before its sign-on\n", loadTestName, stage, loadTest.early);
    for (const LoadSeen& s : loadTest.seen)
    {
        const edict_t* e = s.num > 0 && s.num < qcvm->num_edicts ? EDICT_NUM(s.num) : nullptr;
        if (e)
        {
            Con_Printf("%s: %s: entry %d at %.0f %.0f %.0f\n",
                       loadTestName,
                       stage,
                       s.id,
                       static_cast<double>(e->v.origin[0]),
                       static_cast<double>(e->v.origin[1]),
                       static_cast<double>(e->v.origin[2]));
        }
    }
    loadCheck(static_cast<int>(loadTest.seen.size()) == static_cast<int>(permanentState.entries.size()) &&
                  !loadTest.seen.empty(),
              va("%s: %d of %d entries live",
                 stage,
                 static_cast<int>(loadTest.seen.size()),
                 static_cast<int>(permanentState.entries.size())));
    for (const LoadSeen& s : loadTest.seen)
    {
        const char* classname = s.num > 0 && s.num < qcvm->num_edicts ? PR_GetString(EDICT_NUM(s.num)->v.classname) : "?";
        loadCheck(s.frame == 1,
                  va("%s: entry %d %s (edict %d) drawn at its spot on frame %d after sign-on (want 1; 0: not in %d)",
                     stage,
                     s.id,
                     classname,
                     s.num,
                     s.frame,
                     loadTestFrames));
    }
    const char* map = sv.name;
    if (!ZA_STRCMP(stage, "load"))
    {
        Cbuf_AddText(va("screenshot\n%s watch map\nmap %s\n", loadTestName, Cmd_Quote(map)));
    }
    else if (!ZA_STRCMP(stage, "map"))
    {
        Cbuf_AddText(va("%s watch changelevel\nchangelevel %s\n", loadTestName, Cmd_Quote(map)));
    }
    else
    {
        Cbuf_AddText(va("%s done\n", loadTestName));
    }
    loadTest.stage[0] = '\0';
    loadTest.spawned  = false;
}

// The scene's opaque pass (vr_text3d.cpp VR_DrawSceneOpaque), once a frame: each permanent entity drawn this frame?
void loadDrawCheck(int seat)
{
    if (!loadTest.running || !loadTest.stage[0] || !loadTest.spawned || loadTest.lastFrame == host_framecount)
    {
        return;
    }
    if (seat != loadTest.seat)
        return;
    if (!seatobs::signedOn(loadTest.seat) || !sv.active)
    {
        loadTest.lastFrame = host_framecount;
        loadTest.early++; // (the world drawn before its entities came in)
        return;
    }
    loadTest.lastFrame = host_framecount;
    loadTest.frames++;
    const progs::ServerVm vm;
    if (loadTest.frames == 1)
    {
        loadTest.seen.clear();
        for (const Live& l : permanentState.live)
        {
            loadTest.seen.pushBack(LoadSeen{l.num, l.id, 0});
        }
    }
    bool all = true;
    for (LoadSeen& s : loadTest.seen)
    {
        if (s.frame > 0)
        {
            continue;
        }
        const edict_t* e = s.num > 0 && s.num < qcvm->num_edicts ? EDICT_NUM(s.num) : nullptr;
        if (!e || e->free)
        {
            all = false;
            continue;
        }
        const char*     classname = PR_GetString(e->v.classname);
        const glm::vec3 at{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
        bool            drawn = false;
        if (ladders::isClass(classname))
        {
            drawn = ladders::drawnNear(at, 1.f) > 0 &&
                    ladders::brushCount(s.num) == ladders::brushesWanted(ladders::paramsOf(const_cast<edict_t*>(e)));
        }

        else
            drawn = drawnAt(s.num, at, climbrope::isRopeClass(classname));
        if (drawn)
        {
            s.frame = loadTest.frames;
        }
        all = all && drawn;
    }
    if (all || loadTest.frames >= loadTestFrames)
    {
        loadStageEnd();
    }
}

void loadTest_f()
{
    const char* step = Cmd_Argc() > 1 ? Cmd_Argv(1) : "start";
    if (!ZA_STRCMP(step, "start"))
    {
        if (!sv.active)
        {
            Con_Printf("%s: no game running (map e1m1 first)\n", loadTestName);
            return;
        }
        loadTest         = LoadTest{};
        loadTest.seat    = Cmd_LocalSeat();
        loadTest.running = true;
        if (!testFolderLoaded())
        {
            Cvar_Set("vr_toolgun_permanent_dir", "permanent_test"); // (never the shipped files)
            Cbuf_InsertText(va("map %s\n%s start\n", Cmd_Quote(sv.name), loadTestName));
            return;
        }
        // A clean file, the map again without them; the four made, a save (a ladder's brushes: the next frame), loaded.
        permanentState.entries.clear();
        permanentState.next = 1;
        (void)writeFile();
        Cbuf_AddText(va("map %s\n%s make\nwait\nwait\nsave permload\n%s watch load\nload permload\n",
                        Cmd_Quote(sv.name),
                        loadTestName,
                        loadTestName));
        return;
    }
    if (!loadTest.running)
    {
        Con_Printf("%s: not running (%s start)\n", loadTestName, loadTestName);
        return;
    }
    if (!ZA_STRCMP(step, "make"))
    {
        if (!testReady(loadTest.seat))
        {
            if (++loadTest.waits > testWaitLimit)
            {
                loadCheck(false, "make: timed out waiting for the map");
                return;
            }
            Cbuf_InsertText(va("wait\n%s make\n", loadTestName));
            return;
        }
        loadTest.waits = 0;
        testMake(loadTest.seat, "vr_rope", nullptr, 112.f, 0.f, loadCheck);
        testMake(loadTest.seat, "vr_crate", "Wooden Crate", 96.f, 64.f, loadCheck);
        testMake(loadTest.seat, "item_armor1", nullptr, 96.f, 0.f, loadCheck);
        testMake(loadTest.seat, "vr_ladder", nullptr, 128.f, -64.f, loadCheck);
        return;
    }
    if (!ZA_STRCMP(step, "watch"))
    {
        q_strlcpy(loadTest.stage, Cmd_Argv(2), sizeof(loadTest.stage));
        loadTest.spawned = false;
        loadTest.waits   = 0;
        loadTest.frames  = 0;
        loadTest.early   = 0;
        loadTest.seen.clear();
        return;
    }
    if (!ZA_STRCMP(step, "done"))
    {
        loadTest.running = false;
        loadTest.tally.verdict(loadTestName);
        return;
    }
    Con_Printf("%s: unknown step %s\n", loadTestName, step);
}

void list_f()
{
    if (!permanentState.valid)
    {
        Con_Printf("permanent: no map\n");
        return;
    }
    const progs::ServerVm vm;
    Con_Printf("permanent: %s: %d entries, next %d, %d live, known %d, %d labels in the headset%s\n",
               permanentState.path,
               static_cast<int>(permanentState.entries.size()),
               permanentState.next,
               static_cast<int>(permanentState.live.size()),
               permanentState.known,
               labelCount(),
               vr_toolgun_permanent_load.value ? "" : " (not loaded: vr_toolgun_permanent_load 0)");
    for (const Entry& en : permanentState.entries)
    {
        int num = 0;
        for (const Live& l : permanentState.live)
        {
            num = l.id == en.id ? l.num : num;
        }
        const char* classname = "?";
        for (const KeyValue& kv : en.keys)
        {
            classname = !ZA_STRCMP(kv.key.cStr(), "classname") ? kv.value.cStr() : classname;
        }
        const edict_t* e = num > 0 && num < qcvm->num_edicts ? EDICT_NUM(num) : nullptr;
        if (e && !e->free)
        {
            Con_Printf("  %d %s: edict %d at %.0f %.0f %.0f, model %s\n",
                       en.id,
                       classname,
                       num,
                       e->v.origin[0],
                       e->v.origin[1],
                       e->v.origin[2],
                       PR_GetString(e->v.model));
        }
        else
        {
            Con_Printf("  %d %s: not on the map\n", en.id, classname);
        }
    }
}

// Entry `en` of edict `e` written to the file (false: it could not be: not kept).
bool keep(edict_t* e, Entry&& en, const char* classname)
{
    const int id = en.id;
    permanentState.entries.pushBack(static_cast<Entry&&>(en));
    if (!writeFile())
    {
        permanentState.entries.popBack();
        return false;
    }
    const int num = NUM_FOR_EDICT(e);
    permanentState.live.pushBack(Live{num, id});
    permanentState.known = za::max(permanentState.known, id);
    Con_Printf("permanent: %d %s kept as entry %d of %s\n", num, classname, id, permanentState.path);
    return true;
}

// Moved by the physgun (moved()): its entry's origin and angles written once it has come to rest.
void settleFrame()
{
    if (moves.empty() || !sv.active)
    {
        moves.clear();
        return;
    }
    const progs::ServerVm vm;
    for (Move& m : moves)
    {
        if (m.num <= 0 || m.num >= qcvm->num_edicts || EDICT_NUM(m.num)->free || !entryOf(m.num))
        {
            m.num = 0;
            continue;
        }
        edict_t*        e = EDICT_NUM(m.num);
        const glm::vec3 at{e->v.origin[0], e->v.origin[1], e->v.origin[2]};
        m.still = glm::length(at - m.last) < moveStill ? m.still + 1 : 0;
        m.last  = at;
        if (m.still < moveStillFrames && ++m.frames < moveGiveUp)
        {
            continue;
        }
        const int id = entryOf(m.num);
        for (Entry& en : permanentState.entries)
        {
            if (en.id == id)
            {
                setKey(en, "origin", formatVec(e->v.origin).cStr());
                setKey(en, "angles", formatVec(e->v.angles).cStr());
                if (writeFile())
                {
                    Con_Printf("permanent: entry %d moved to %.0f %.0f %.0f (%s)\n",
                               id,
                               e->v.origin[0],
                               e->v.origin[1],
                               e->v.origin[2],
                               permanentState.path);
                }
            }
        }
        m.num = 0;
    }
    za::vectorEraseIf(moves, [](const Move& m) { return m.num == 0; });
}

} // namespace

// Even a killed or wandering monster keeps its marker at its authored spawn.
static void visitMonsters(za::FunctionRef<void(const char*, const glm::vec3&, const glm::vec3&)> draw)
{
    if (!permanentState.valid || !vr_toolgun_permanent_load.value)
        return;
    for (const Entry& en : permanentState.entries)
    {
        const char* model = nullptr;
        glm::vec3   at{0.f}, angles{0.f};
        for (const auto& kv : en.keys)
        {
            if (!ZA_STRCMP(kv.key.cStr(), "_monster"))
                model = kv.value.cStr();
            else if (!ZA_STRCMP(kv.key.cStr(), "origin"))
                sscanf(kv.value.cStr(), "%f %f %f", &at.x, &at.y, &at.z);
            else if (!ZA_STRCMP(kv.key.cStr(), "angles"))
                sscanf(kv.value.cStr(), "%f %f %f", &angles.x, &angles.y, &angles.z);
        }
        if (model && *model)
            draw(model, at, angles);
    }
}

// Each permanent entity's label point and entry, the toolgun in a hand (the listen server's edicts).
static void visitLabels(mapui::Labels f, int start)
{
    if (!sv.active || !permanentState.valid || permanentState.live.empty())
    {
        return;
    }
    const progs::ServerVm vm;
    const int             count = static_cast<int>(permanentState.live.size());
    const int             end   = start < 0 ? count : za::min(start + mapui::page, count);
    for (int k = za::max(start, 0); k < end; k++)
    {
        const auto& l = permanentState.live[k];
        if (l.num <= 0 || l.num >= qcvm->num_edicts)
        {
            continue;
        }
        edict_t* e = EDICT_NUM(l.num);
        if (!e->free)
        {
            f({l.num, l.id, labelPoint(e), geom::vec(e->v.origin)});
        }
    }
}
void drawCheck(int seat)
{
    loadDrawCheck(seat);
}

// ---------------------------------------------------------------------------------------------------------------------

void moved(int num)
{
    if (!entryOf(num))
    {
        return;
    }
    za::vectorEraseIf(moves, [num](const Move& m) { return m.num == num; });
    Move m;
    m.num  = num;
    m.last = glm::vec3{1e30f};
    moves.pushBack(m);
}

bool settling()
{
    return !moves.empty();
}

void frame()
{
    settleFrame();
    // (the load test: a load never drawn after its sign-on given up on, a counted wait)
    if (loadTest.running && loadTest.stage[0] && ++loadTest.waits > testWaitLimit)
    {
        loadCheck(false, va("%s: timed out waiting for its first frame (%d drawn)", loadTest.stage, loadTest.frames));
        loadStageEnd();
    }
}

bool record(edict_t* e, const Spawn& s)
{
    if (!e || e->free || !sv.active)
    {
        return false;
    }
    if (!permanentState.valid && !locate(permanentState))
    {
        Con_Printf("permanent: no map\n");
        return false;
    }
    permanentState.valid = true;
    Entry en;
    en.id = permanentState.next++;
    setKey(en, "classname", s.classname);
    if (ladders::isClass(s.classname))
    {
        // A ladder: where it stands (against a wall: not the ghost's point) and its settings (vr_ladders.cpp keysOf).
        setKey(en, "origin", formatVec(e->v.origin).cStr());
        setKey(en, "angles", formatVec(e->v.angles).cStr());
        ladders::keysOf(e, [&en](const char* key, const char* value) { setKey(en, key, value); });
        return keep(e, static_cast<Entry&&>(en), s.classname);
    }
    setKey(en, "origin", formatVec(&s.origin.x).cStr());
    if (s.angles != glm::vec3{0.f})
    {
        setKey(en, "angles", formatVec(&s.angles.x).cStr());
    }
    if (s.model && s.model[0])
    {
        setKey(en, "model", s.model);
    }
    if (s.key && s.key[0])
    {
        setKey(en, s.key, va("%g", static_cast<double>(s.value)));
    }
    if (s.key2 && s.key2[0])
    {
        setKey(en, s.key2, va("%g", static_cast<double>(s.value2)));
    }
    if (s.weaponFlags != 0.f)
    {
        setKey(en, "weaponflags", va("%g", static_cast<double>(s.weaponFlags)));
    }
    if (static_cast<int>(e->v.flags) & FL_MONSTER)
    {
        // Keep the Toolgun choices, not the live monster's AI, position or damage.
        setKey(en, "_monster", PR_GetString(e->v.model));
        setKey(en,
               "_kit",
               va("%d %d %d %d %g %g %g %g %g %g",
                  int(s.armed),
                  int(s.altAmmo),
                  int(s.beast),
                  int(s.asMap),
                  double(s.armour[0]),
                  double(s.armour[1]),
                  double(s.armour[2]),
                  double(s.armour[3]),
                  double(s.armour[4]),
                  double(s.armour[5])));
    }
    else
        keepFields(en, e, s.classname);
    return keep(e, static_cast<Entry&&>(en), s.classname);
}

bool removing(int num)
{
    Live* l = liveOf(num);
    if (!l)
    {
        return false;
    }
    const int id = l->id;
    za::vectorEraseIf(permanentState.live, [num](const Live& x) { return x.num == num; });
    if (!entryById(id))
    {
        return false;
    }
    za::vectorEraseIf(permanentState.entries, [id](const Entry& e) { return e.id == id; });
    if (writeFile())
    {
        Con_Printf("permanent: entry %d taken out of %s\n", id, permanentState.path);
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
    za::vectorEraseIf(permanentState.live, [num](const Live& l) { return l.num == num; });
}

void spawnMap()
{
    forgetMap();
    loadTest.spawned = loadTest.stage[0] != '\0'; // (the load test: the frames after the next sign-on are this map's)
    if (!locate(permanentState))
    {
        return;
    }
    permanentState.valid = true;
    readFile();
    permanentState.known = maxId();
    if (permanentState.entries.empty() || vr_toolgun_permanent_load.value == 0.f)
    {
        return;
    }
    int made = 0;
    for (const Entry& en : permanentState.entries)
    {
        made += spawnEntry(en) > 0 ? 1 : 0;
    }
    Con_DPrintf("permanent: %d of %d entities from %s\n",
                made,
                static_cast<int>(permanentState.entries.size()),
                permanentState.path);
}

const char* saveLines()
{
    savedLines.clear();
    if (!permanentState.valid)
    {
        return "";
    }
    savedLines += va("// qvrperm %d\n", permanentState.known);
    for (const Live& l : permanentState.live)
    {
        savedLines += va("// qvrperme %d %d\n", l.num, l.id);
    }
    return savedLines.cStr();
}

void readSaveLines(const char* text)
{
    staged       = Staged{};
    staged.valid = true;
    if (const char* l = text ? ZA_STRSTR(text, "\n// qvrperm ") : nullptr)
    {
        staged.known = za::max(0, atoi(l + 12));
    }
    for (const char* l = text ? ZA_STRSTR(text, "\n// qvrperme ") : nullptr; l; l = ZA_STRSTR(l + 1, "\n// qvrperme "))
    {
        Live v;
        if (sscanf(l + 1, "// qvrperme %d %d", &v.num, &v.id) == 2 && v.num > 0 && v.id > 0)
        {
            staged.live.pushBack(v);
        }
    }
}

void restoreAfterLoad()
{
    if (!staged.valid)
    {
        return;
    }
    staged.valid = false;
    if (!permanentState.valid)
    {
        return;
    }
    // The save's edicts are its entries (what spawnMap made for the load's map was replaced by them).
    permanentState.live.clear();
    for (const Live& l : staged.live)
    {
        if (l.num < qcvm->num_edicts && !EDICT_NUM(l.num)->free && entryById(l.id))
        {
            permanentState.live.pushBack(l);
        }
    }
    // The entries the save never knew (added to the file since): made now, once (their models were precached with the
    // load's map). One it knew and has not (taken, broken, removed in that game) stays gone.
    int made = 0;
    if (vr_toolgun_permanent_load.value != 0.f)
    {
        const progs::ServerVm vm;
        for (const Entry& en : permanentState.entries)
        {
            if (en.id > staged.known && !idLive(en.id))
            {
                made += spawnEntry(en) > 0 ? 1 : 0;
            }
        }
    }
    permanentState.known = maxId();
    if (made > 0)
    {
        Con_DPrintf("permanent: %d entities added to the map since the save\n", made);
    }
}

namespace
{
struct Subscription
{
    bool requested{};
    int  button{}, label{}, count{}, known{};
};
seat::PerMapConnection<Subscription, seat::Replication::Authoritative> subscribers{"map label subscribers"};

void subscribe()
{
    if (cmd_source != src_client || !host_client || !host_client->edict)
        return;
    const int slot = progs::clientSlot(host_client->edict);
    if (slot >= 0 && slot < MAX_SCOREBOARD)
        subscribers.get(slot).requested = true;
}
} // namespace
void registerCommands()
{
    mapui::install({mapui::buttons, visitLabels, drawCheck, visitMonsters});
    Cmd_AddCommand_ClientCommand("vr_map_labels", subscribe);
    Cmd_AddCommand("vr_toolgun_permanent_list", list_f);
    Cmd_AddCommand(testName, permanentTest_f);
    Cmd_AddCommand(loadTestName, loadTest_f);
}

} // namespace qvr::permanent

namespace qvr::mapui
{
// At most one page per reliable send. Setup boards are fixed at rest.
// A toolgun holder gets the permanent list only on changes. Entity updates
// already carry the positions needed to follow a moving prop afterwards.
void write(client_t& client, int slot)
{
    using namespace permanent;
    auto& p   = subscribers.get(slot);
    auto& msg = client.message;
    if (!p.requested || msg.cursize + 4 + page * 48 + 512 > msg.maxsize)
        return;
    const auto point = [&](const glm::vec3& v)
    {
        for (int i = 0; i < 3; i++)
            MSG_WriteFloat(&msg, v[i]);
    };
    if (p.button >= 0)
    {
        MSG_WriteByte(&msg, protocol::svc_quakevr);
        MSG_WriteByte(&msg, protocol::QVR_SVC_BOARDS);
        MSG_WriteByte(&msg, p.button == 0);
        const int row = msg.cursize;
        MSG_WriteByte(&msg, 0);
        p.button = buttons(
            [&](const Button& b)
        {
            MSG_WriteString(&msg, b.key);
            point(b.at);
            MSG_WriteFloat(&msg, b.yaw);
            ++msg.data[row];
        },
            p.button);
        return;
    }
    const int  count   = static_cast<int>(permanentState.live.size());
    const bool changed = count != p.count || permanentState.known != p.known;
    if ((!changed && p.label >= count) || !toolact::holdsToolgun(client.edict))
        return;
    if (changed)
    {
        p.label = 0;
        p.count = count;
        p.known = permanentState.known;
    }
    MSG_WriteByte(&msg, protocol::svc_quakevr);
    MSG_WriteByte(&msg, protocol::QVR_SVC_PERMANENT);
    MSG_WriteByte(&msg, p.label == 0);
    const int row = msg.cursize;
    MSG_WriteByte(&msg, 0);
    visitLabels(
        [&](const Label& l)
    {
        MSG_WriteShort(&msg, l.num);
        MSG_WriteLong(&msg, l.id);
        point(l.at);
        point(l.origin);
        ++msg.data[row];
    },
        p.label);
    p.label += page;
}
} // namespace qvr::mapui

// SaveData_Fill: the save's "// qvrperm" lines ("" none; valid until the next).
extern "C" const char* VR_SavePermanentLines(void)
{
    return qvr::permanent::saveLines();
}
