#include "q_types.h"
// vr_modelkeep.cpp -- a campaign switch keeps the alias models whose files are the same in its game folders.
//
// A switch of campaign (id1 to Scourge of Armagon and back: COM_ReloadVRGame) changes the game folders, and Ironwail then
// forgets every model (Mod_ResetAll), so the next map loads them all again: hip1m1 and back, 600 ms of alias models
// each way, though most are id1's own files both times.
//
// An alias model's load records every file it looks for, found or not (COM_FindFile while it loads, from its .mdl to
// its replacement models, external skins and authored normal maps; VR_FileLookupNoted): the file found (a pak, where its
// entry starts and its length, or a file of its own, its size), and its write time. At a campaign switch, once the new
// folders are in (VR_ModelsKeepDecide), each model's lookups are made again: a model kept is one each of whose lookups
// finds the same file again, the ones found nowhere still found nowhere (a mod's own model, skin or normal map of the
// same name, now first in the search path, is found instead: reloaded). The palette's and colormap's files likewise, for
// every model (their skins are made with them): either changed, nothing is kept. A kept model stays in its slot
// (Mod_ResetAll), its cache entry (Cache_FlushExcept), its textures (TexMgr_NewGame) and buffers
// (GLMesh_DeleteVertexBuffers); the VR caches that hold models still empty themselves (VR_OnGameDirChanged) and are
// made again for it. Only a campaign switch keeps models: the `game` command runs the new game's configuration, whose
// settings may load them otherwise. vr_campaign_keep_models 0: none kept.

#include "vr_modelkeep.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_k.hpp"
#include "sys.h"
#include "common.h"
#include "zone.h"
#include "cmd.h"
#include "console.h"
#include "gl_model.h"
#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "vr_files.hpp"
#include "vr_mem.hpp"

#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Concurrency/Thread.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "vr_api_runtime.h"
#include "vr_api_proto.h"
#include "render.h"
#include "vr_scenario.hpp"
#include "vr_testkit.hpp"
#include "cvars/vr_cvars_body.hpp"

extern "C" void VR_FileCacheEnable(int on); // vr_fscache.cpp
extern "C" int  VR_FileCacheEnabled();

namespace
{

// A lookup's result: the file found (none: found false), as COM_FindFile left it.
struct FileId
{
    bool               found{false};
    za::String         source;    // the pak, or the file's own path
    za::I64            offset{0}; // where its entry starts in the pak (a file of its own: 0)
    za::I64            size{-1};
    za::I64            writeTime{0}; // the pak's or the file's
    [[nodiscard]] bool operator==(const FileId&) const = default;
};

struct Lookup
{
    za::String name;
    FileId     file;
};

[[nodiscard]] za::SizeT heldBytes(const Lookup& l)
{
    return qvr::mem::heldBytes(l.name) + qvr::mem::heldBytes(l.file.source);
}

// A pak's path, looked up by a view of the caller's string (a transparent hash): no za::String made for a lookup.
struct PathHash
{
    using is_transparent = void;
    [[nodiscard]] za::U64 operator()(za::StringView s) const
    {
        return ankerl::unordered_dense::hash<za::StringView>{}(s);
    }
};
struct PathEqual
{
    using is_transparent = void;
    [[nodiscard]] bool operator()(za::StringView a, za::StringView b) const
    {
        return a == b;
    }
};

struct KeepState
{
    ankerl::unordered_dense::map<const qmodel_t*, za::Vector<Lookup>> sources; // an alias model's lookups (its load's)
    za::Vector<const qmodel_t*> recording; // the loads under way (a model's load may load another)
    // A pak's write time (read once: open, it is not rewritten).
    ankerl::unordered_dense::map<za::String, za::I64, PathHash, PathEqual> pakTimes;
    za::Vector<Lookup> before; // the palette's and colormap's, before the switch's new folders
    ankerl::unordered_dense::set<const qmodel_t*>     kept; // the switch's (VR_ModelsKeepDecide to VR_ModelsKeepEnd)
    ankerl::unordered_dense::set<const cache_user_t*> keptCaches;
    za::Vector<qmodel_t*> boxes; // the item boxes kept across maps (VR_MapModelsLoad), in their hunk layer
    auto                  members()
    {
        return qvr::mem::list(sources, recording, pakTimes, before, kept, keptCaches, boxes);
    }
};
qvr::mem::Cache<KeepState> modelkeepState{"campaign switch: models' files", qvr::mem::Never};

za::ThreadId owner;            // the main thread (the loads' recorder: other threads' lookups are not theirs)
bool         campaign = false; // the switch under way is a campaign's
// The last switch (vr_model_keep_info)
int         lastKept = 0, lastLoaded = 0, lastChecks = 0;
double      lastMs  = 0.0;
const char* lastWhy = "no campaign switch yet";

constexpr const char* globalFiles[] = {"gfx/palette.lmp", "gfx/colormap.lmp"};

// The item boxes every map precaches (QC VR_Toolgun_Precache: the toolgun's health, ammo and explosive boxes; the
// expansions' where their pak is): small brush models, the same files every map, whose load was ~70 ms of each (their
// textures made and uploaded again: a brush model lives on the hunk, Mod_ClearAll frees its textures). Loaded once
// before the map's own models, under host_hunklevel (Host_KeepMapModels), they stay with their textures, as alias
// models do, until the game's files change: each map's Host_ClearMemory compares the search paths (every game folder
// and pak, in order) and the files the boxes, the palette and the colormap are found in with those of their load (a
// load looks for ~420 files a box, mostly replacement images that aren't there: not looked for again); any other, or
// vr_keep_item_boxes 0, and they are freed and loaded again (or not). A campaign switch (Mod_ResetAll) empties them.
constexpr const char* itemBoxes[] =
    {"maps/b_bh10.bsp",
     "maps/b_bh25.bsp",
     "maps/b_bh100.bsp",
     "maps/b_shell0.bsp",
     "maps/b_shell1.bsp",
     "maps/b_nail0.bsp",
     "maps/b_nail1.bsp",
     "maps/b_rock0.bsp",
     "maps/b_rock1.bsp",
     "maps/b_batt0.bsp",
     "maps/b_batt1.bsp",
     "maps/b_explob.bsp",
     "maps/b_exbox2.bsp",
     "maps/b_lnail0.bsp",
     "maps/b_lnail1.bsp",
     "maps/b_mrock0.bsp",
     "maps/b_mrock1.bsp",
     "maps/b_plas0.bsp",
     "maps/b_plas1.bsp"};
za::U64 boxesFiles = 0; // the boxes' load's filesNow()
// The last load and check (vr_model_keep_info)
int         boxLoads = 0, boxKeeps = 0;
double      boxCheckMs = 0.0, boxLoadMs = 0.0;
const char* boxWhy = "";

[[nodiscard]] za::I64 pakTime(const char* pak)
{
    const auto it = modelkeepState.pakTimes.find(za::StringView{pak});
    if (it != modelkeepState.pakTimes.end())
    {
        return it->second;
    }
    const za::I64 t = qvr::files::lastWriteTime(pak);
    modelkeepState.pakTimes.emplace(za::String{pak}, t);
    return t;
}

// The file the lookup of `name` just made found (COM_FindFile's globals).
[[nodiscard]] FileId lastFound(const char* name, bool found)
{
    FileId f;
    f.found = found;
    if (!found)
    {
        return f;
    }
    if (file_from_pak)
    {
        f.source    = com_filesource;
        f.offset    = com_fileoffset;
        f.size      = com_filesize;
        f.writeTime = pakTime(com_filesource);
    }
    else
    {
        f.source    = za::String{com_filesource} + "/" + name;
        f.size      = static_cast<za::I64>(qvr::files::fileSize(f.source.cStr()));
        f.writeTime = qvr::files::lastWriteTime(f.source.cStr());
    }
    return f;
}

// The file a lookup of `name` finds now.
[[nodiscard]] FileId findNow(const char* name)
{
    const int noted   = com_lookups_noted;
    com_lookups_noted = 0; // (not a load's)
    const bool found  = COM_FileExists(name, nullptr);
    com_lookups_noted = noted;
    return lastFound(name, found);
}

// The item boxes' files as the game finds them now (a hash): the search paths in order, and the file each box, the
// palette and the colormap is found in.
[[nodiscard]] za::U64 filesNow()
{
    za::U64    h   = 14695981039346656037ull; // FNV-1a
    const auto mix = [&h](const void* p, za::SizeT n)
    {
        for (za::SizeT i = 0; i < n; ++i)
        {
            h = (h ^ static_cast<const unsigned char*>(p)[i]) * 1099511628211ull;
        }
    };
    const auto mixString = [&mix](const char* s) { mix(s, ZA_STRLEN(s) + 1); };
    for (const searchpath_t* s = com_searchpaths; s; s = s->next)
    {
        mixString(s->pack ? s->pack->filename : s->filename);
        mix(&s->path_id, sizeof(s->path_id));
    }
    const auto mixFile = [&](const char* name)
    {
        const FileId f = findNow(name);
        mixString(name);
        mix(&f.found, sizeof(f.found));
        mixString(f.source.cStr());
        mix(&f.offset, sizeof(f.offset));
        mix(&f.size, sizeof(f.size));
        mix(&f.writeTime, sizeof(f.writeTime));
    };
    for (const char* name : globalFiles)
    {
        mixFile(name);
    }
    for (const char* name : itemBoxes)
    {
        mixFile(name);
    }
    return h;
}

[[nodiscard]] int slotSkipped(); // the slot guard's count (below)
void              slotTest_f();  // vr_model_slot_test (below)

void info_f()
{
    if (Cmd_Argc() > 1) // a model's recorded lookups
    {
        for (const auto& [mod, lookups] : modelkeepState.sources)
        {
            if (q_strcasecmp(mod->name, Cmd_Argv(1)) != 0)
            {
                continue;
            }
            for (const Lookup& l : lookups)
            {
                Con_Printf("  %s: %s\n", l.name.cStr(), l.file.found ? l.file.source.cStr() : "(none)");
            }
            Con_Printf("vr_model_keep_info: %s, %d files looked for\n", mod->name, static_cast<int>(lookups.size()));
        }
        return;
    }
    Con_Printf(
        "vr_model_keep: the last campaign switch kept %d of %d alias models (%d files looked for again, %.1f ms)%s%s; "
        "%d models' files recorded (vr_campaign_keep_models %s)\n",
        lastKept,
        lastLoaded,
        lastChecks,
        lastMs,
        lastWhy[0] ? ": " : "",
        lastWhy,
        static_cast<int>(modelkeepState.sources.size()),
        qvr::vr_campaign_keep_models.string);
    Con_Printf(
        "vr_model_keep: %d item boxes kept across maps (vr_keep_item_boxes %s); %d loads of them (the last %.1f ms), "
        "%d kept by the last check (%.2f ms)%s%s\n",
        static_cast<int>(modelkeepState.boxes.size()),
        qvr::vr_keep_item_boxes.string,
        boxLoads,
        boxLoadMs,
        boxKeeps,
        boxCheckMs,
        boxWhy[0] ? ": " : "",
        boxWhy);
    Con_Printf("vr_model_keep: %d entities not drawn: their model slot empty (questcrash)\n", slotSkipped());
}

} // namespace

namespace qvr::modelkeep
{

void init()
{
    Cmd_AddCommand("vr_model_keep_info", info_f);
    Cmd_AddCommand("vr_model_slot_test", slotTest_f);
}

} // namespace qvr::modelkeep

extern "C" void VR_ModelSourcesBegin(qmodel_t* mod, const char* file)
{
    if (owner == za::ThreadId{})
    {
        owner = za::ThisThread::getId();
    }
    if (za::ThisThread::getId() != owner)
    {
        return;
    }
    za::Vector<Lookup>& lookups = modelkeepState.sources[mod];
    lookups.clear();
    lookups.pushBack(Lookup{za::String{file}, lastFound(file, true)}); // (its own file: the lookup just made)
    modelkeepState.recording.pushBack(mod);
    com_lookups_noted = 1;
}

extern "C" void VR_ModelSourcesEnd(qmodel_t* mod)
{
    if (za::ThisThread::getId() != owner)
    {
        return;
    }
    za::Vector<const qmodel_t*>& r = modelkeepState.recording;
    for (za::SizeT i = r.size(); i-- > 0;)
    {
        if (r[i] == mod)
        {
            r.erase(r.begin() + static_cast<za::PtrDiffT>(i));
            break;
        }
    }
    com_lookups_noted = r.empty() ? 0 : 1;
}

extern "C" void VR_ModelSourcesForget(const qmodel_t* mod)
{
    const auto it = modelkeepState.sources.find(mod);
    if (it != modelkeepState.sources.end())
    {
        modelkeepState.sources.erase(it);
    }
    za::Vector<const qmodel_t*>& r = modelkeepState.recording; // (a load that never ended: an error's longjmp)
    for (za::SizeT i = r.size(); i-- > 0;)
    {
        if (r[i] == mod)
        {
            r.erase(r.begin() + static_cast<za::PtrDiffT>(i));
        }
    }
    com_lookups_noted = r.empty() ? 0 : 1;
}

extern "C" void VR_FileLookupNoted(const char* name, int found)
{
    if (modelkeepState.recording.empty() || za::ThisThread::getId() != owner)
    {
        return;
    }
    za::Vector<Lookup>& lookups = modelkeepState.sources[modelkeepState.recording.back()];
    for (const Lookup& l : lookups)
    {
        if (l.name == name)
        {
            return; // (looked for again: the same answer)
        }
    }
    lookups.pushBack(Lookup{za::String{name}, lastFound(name, found != 0)});
}

extern "C" void VR_ModelsKeepBefore(int campaignSwitch)
{
    modelkeepState.kept.clear();
    modelkeepState.keptCaches.clear();
    modelkeepState.before.clear();
    campaign = campaignSwitch != 0;
    if (!campaign)
    {
        return;
    }
    for (const char* name : globalFiles)
    {
        modelkeepState.before.pushBack(Lookup{za::String{name}, findNow(name)});
    }
}

extern "C" void VR_ModelsKeepDecide()
{
    const double t0 = Sys_DoubleTime();
    lastKept = lastLoaded = lastChecks = 0;
    modelkeepState.pakTimes.clear(); // (the new folders' paks: their times read again, once)
    int loaded = 0;
    for (const auto& [mod, lookups] : modelkeepState.sources)
    {
        if (mod->type == mod_alias && !mod->needload && mod->cache.data)
        {
            ++loaded;
        }
    }
    lastLoaded = loaded;
    if (!campaign)
    {
        lastWhy = "not a campaign switch (the game command: none kept)";
        return;
    }
    if (qvr::vr_campaign_keep_models.value == 0.f)
    {
        lastWhy = "vr_campaign_keep_models 0";
        return;
    }
    for (const Lookup& l : modelkeepState.before)
    {
        ++lastChecks;
        if (!(findNow(l.name.cStr()) == l.file))
        {
            lastWhy = "the palette or the colormap is another file: every model made again";
            return;
        }
    }
    const int listed = VR_FileCacheEnabled();
    VR_FileCacheEnable(1); // (each folder listed once for the lookups below, as in a map's load)
    for (const auto& [mod, lookups] : modelkeepState.sources)
    {
        if (mod->type != mod_alias || mod->needload || !mod->cache.data || lookups.empty())
        {
            continue;
        }
        bool same = true;
        for (const Lookup& l : lookups)
        {
            ++lastChecks;
            if (!(findNow(l.name.cStr()) == l.file))
            {
                same = false;
                break;
            }
        }
        if (same)
        {
            modelkeepState.kept.insert(mod);
            modelkeepState.keptCaches.insert(&mod->cache);
        }
    }
    VR_FileCacheEnable(listed);
    lastKept = static_cast<int>(modelkeepState.kept.size());
    lastMs   = (Sys_DoubleTime() - t0) * 1000.0;
    lastWhy  = "";
    Con_DPrintf("vr_model_keep: %d of %d alias models kept (their files the same; %d looked for again, %.1f ms)\n",
                lastKept,
                lastLoaded,
                lastChecks,
                lastMs);
}

extern "C" int VR_ModelKept(const qmodel_t* mod)
{
    return !modelkeepState.kept.empty() && modelkeepState.kept.find(mod) != modelkeepState.kept.end();
}

extern "C" qboolean VR_ModelCacheKept(cache_user_t* c)
{
    return !modelkeepState.keptCaches.empty() && modelkeepState.keptCaches.find(c) != modelkeepState.keptCaches.end()
               ? true
               : false;
}

extern "C" void VR_ModelsKeepEnd()
{
    modelkeepState.kept.clear();
    modelkeepState.keptCaches.clear();
    modelkeepState.before.clear();
    campaign = false;
}

extern "C" int VR_MapModelKept(const qmodel_t* mod)
{
    return za::find(modelkeepState.boxes.begin(), modelkeepState.boxes.end(), mod) != modelkeepState.boxes.end() ? 1 : 0;
}

extern "C" int VR_MapModelsCheck()
{
    if (modelkeepState.boxes.empty())
    {
        return 0;
    }
    const double t0   = Sys_DoubleTime();
    const bool   on   = qvr::vr_keep_item_boxes.value != 0.f;
    bool         same = on && filesNow() == boxesFiles;
    for (za::SizeT i = 0; same && i < modelkeepState.boxes.size(); ++i)
    {
        same = !modelkeepState.boxes[i]->needload &&
               modelkeepState.boxes[i]->type == mod_brush; // (Mod_ResetAll empties their slots)
    }
    boxCheckMs = (Sys_DoubleTime() - t0) * 1000.0;
    boxKeeps   = same ? static_cast<int>(modelkeepState.boxes.size()) : 0;
    if (!same)
    {
        boxWhy = on ? "a file of theirs is found elsewhere now: loaded again" : "vr_keep_item_boxes 0";
        Con_DPrintf("vr_model_keep: the item boxes freed (%s)\n", boxWhy);
        modelkeepState.boxes.clear(); // (Mod_ClearAll frees them as any brush model)
        return 0;
    }
    boxWhy = "";
    return 1;
}

extern "C" int VR_MapModelsLoad()
{
    if (!modelkeepState.boxes.empty() || qvr::vr_keep_item_boxes.value == 0.f)
    {
        return 0;
    }
    const double t0 = Sys_DoubleTime();
    boxesFiles      = filesNow();
    for (const char* name : itemBoxes)
    {
        if (!COM_FileExists(name, nullptr))
        {
            continue;
        }
        qmodel_t* mod = Mod_ForName(name, false);
        if (mod && mod->type == mod_brush)
        {
            modelkeepState.boxes.pushBack(mod);
        }
    }
    boxLoadMs = (Sys_DoubleTime() - t0) * 1000.0;
    ++boxLoads;
    return modelkeepState.boxes.empty() ? 0 : 1;
}

// ---------------------------------------------------------------------------------------------------------------------
// questcrash: an entity drawn with a model slot that holds no model (Mod_ResetAll empties a slot at a campaign switch:
// no name, needload; Mod_ClearAll frees a brush model's data with its map) is not drawn: one that kept the pointer
// drew whatever the slot held next, and a brush model's freed textures crashed R_TextureAnimation (the Quest, after
// ~435 scene loads: the shoulder joins' cache, vr_shoulderjoin.cpp). vr_model_slot_test: scenes across a campaign
// switch and back, every drawn entity's model and its brush textures' chains checked.

namespace
{

struct SlotGuard
{
    int             skipped{0};     // entities not drawn (vr_model_keep_info)
    const qmodel_t* noted{nullptr}; // the last slot reported (once each)
    // vr_model_slot_test
    bool testing{false};
    int  step{0};       // the scene under way (scenes[step])
    bool placed{false}; // its things placed (scenario::active)
    int  frames{0};     // frames since, or since its start while loading (the give-up)
    int  entities{0}, stale{0}, badChains{0}, shoulders{0}; // this scene's, from the views' entity lists
    int  passed{0}, failed{0};
};
SlotGuard slotGuard; // seat-shared: the guard's counts and the test

int slotSkipped()
{
    return slotGuard.skipped;
}

// A scene, a campaign switch to the mission pack (its first map) and back: the switch empties the made models' slots
// (vr_shoulderjoin.cpp's joins: the crash), the next scene's new models take them.
constexpr const char* slotScenes[]   = {"sword_multi", "campaign_music", "sword_multi"};
constexpr int         SLOT_FRAMES    = 72;      // frames of each scene looked at, once placed (one second of play)
constexpr int         SLOT_GIVE_UP   = 72 * 90; // frames to wait for a scene's map and things (a safety net)
constexpr const char* SLOT_TEST_NAME = "vr_model_slot_test";

[[nodiscard]] bool within(const texture_t* t, const qmodel_t* m)
{
    for (int i = 0; i < m->numtextures; i++)
    {
        if (m->textures[i] == t)
        {
            return true;
        }
    }
    return false;
}

// A brush model's textures as drawn: each used one there, its animation's and alternates' chains inside the model's own.
[[nodiscard]] bool chainsOk(const qmodel_t* m)
{
    if (m->numtextures < 0 || (m->numtextures > 0 && !m->textures))
    {
        return false;
    }
    for (int j = 0; j < m->texofs[TEXTYPE_COUNT]; j++)
    {
        const int u = m->usedtextures[j];
        if (u < 0 || u >= m->numtextures || !m->textures[u])
        {
            return false;
        }
    }
    for (int i = 0; i < m->numtextures; i++)
    {
        const texture_t* t = m->textures[i];
        if (!t)
        {
            continue;
        }
        if (t->alternate_anims && !within(t->alternate_anims, m))
        {
            return false;
        }
        int n = 0;
        for (const texture_t* a = t->anim_next; a && a != t && n <= 100; a = a->anim_next, n++)
        {
            if (!within(a, m))
            {
                return false;
            }
        }
        if (n > 100)
        {
            return false;
        }
    }
    return true;
}

void slotCheck(bool ok, const char* what)
{
    if (ok)
    {
        slotGuard.passed++;
        return;
    }
    slotGuard.failed++;
    Con_Printf("%s: FAIL %s (scene %d %s)\n", SLOT_TEST_NAME, what, slotGuard.step + 1, slotScenes[slotGuard.step]);
}

void slotStartScene()
{
    slotGuard.placed   = false;
    slotGuard.frames   = 0;
    slotGuard.entities = slotGuard.stale = slotGuard.badChains = slotGuard.shoulders = 0;
    if (!qvr::scenario::start(slotScenes[slotGuard.step]))
    {
        slotCheck(false, "the scene did not start");
        slotGuard.frames = SLOT_GIVE_UP; // (the next frame moves on)
    }
}

void slotTest_f()
{
    const int skipped = slotGuard.skipped;
    slotGuard         = SlotGuard{};
    slotGuard.skipped = skipped;
    slotGuard.testing = true;
    Con_Printf("%s: %d scenes (a campaign switch and back), each drawn entity's model checked\n",
               SLOT_TEST_NAME,
               static_cast<int>(sizeof(slotScenes) / sizeof(slotScenes[0])));
    slotStartScene();
}

} // namespace

namespace qvr::modelkeep
{

void testFrame()
{
    SlotGuard& g = slotGuard;
    if (!g.testing)
    {
        return;
    }
    g.frames++;
    if (!g.placed && scenario::active())
    {
        g.placed   = true;
        g.frames   = 0;
        g.entities = g.stale = g.badChains = g.shoulders = 0;
        return;
    }
    const bool gaveUp = !g.placed && g.frames >= SLOT_GIVE_UP;
    if (!gaveUp && !(g.placed && g.frames >= SLOT_FRAMES))
    {
        return;
    }
    if (gaveUp)
    {
        slotCheck(false, "timed out waiting for the scene");
    }
    else
    {
        Con_Printf(
            "%s: scene %d %s: %d entities drawn, %d with an empty slot, %d brush models with broken texture "
            "chains, %d shoulder joins\n",
            SLOT_TEST_NAME,
            g.step + 1,
            slotScenes[g.step],
            g.entities,
            g.stale,
            g.badChains,
            g.shoulders);
        slotCheck(g.entities > 0, "no entity drawn");
        slotCheck(g.stale == 0, "an entity drawn with an emptied or freed model slot");
        slotCheck(g.badChains == 0, "a brush model's textures or their chains outside the model");
        slotCheck(qvr::vr_body_shoulders.value == 0.f || g.shoulders > 0, "the shoulder joins not drawn with their model");
    }
    if (++g.step < static_cast<int>(sizeof(slotScenes) / sizeof(slotScenes[0])))
    {
        slotStartScene();
        return;
    }
    g.testing = false;
    scenario::stop();
    testkit::verdict(SLOT_TEST_NAME, g.passed, g.failed);
}

} // namespace qvr::modelkeep

extern "C" int VR_EntityModelStale(const entity_t* e)
{
    const qmodel_t* m     = e->model;
    const bool      stale = !m->name[0] || (m->type == mod_brush && m->needload);
    SlotGuard&      g     = slotGuard;
    if (stale)
    {
        g.skipped++;
        if (g.noted != m)
        {
            g.noted = m;
            Con_DPrintf("vr_model_keep: an entity's model slot is empty (%s): not drawn\n",
                        m->name[0] ? m->name : "no name");
        }
    }
    if (g.testing && g.placed)
    {
        g.entities++;
        if (stale)
        {
            g.stale++;
        }
        else if (m->type == mod_brush && !chainsOk(m))
        {
            g.badChains++;
        }
        const za::SizeT n = ZA_STRLEN(m->name);
        g.shoulders += n > 9 && !q_strcasecmp(m->name + n - 9, "#shoulder") ? 1 : 0;
    }
    return stale ? 1 : 0;
}
