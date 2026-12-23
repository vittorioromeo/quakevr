#pragma once

// vr_hull_internal.hpp -- what vr_hull.cpp (see vr_hull.hpp) shares with its diagnostics, vr_hull_diag.cpp.
// Internal: included by those two alone. What was the file's anonymous namespace and both use is namespace
// hull::detail: its types and variables here (each variable one object: inline), its functions declared here
// and defined in the file that owns them.

#include "cvar_type.h"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include "q_defs.h"
#include "edict.h"
#include "gl_model.h"
#include "world.h"
#include "vr_monstervalues.hpp"
#include "vr_jobs.hpp"
#include "vr_hull_query.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"

#include "Zancle/Concurrency/Atomic.hpp"

namespace qvr::hull::detail
{

// A table's planes by planeKey(dist), each key's in the order they were added: the table's first ones packed
// (packIndex: 4 bytes a plane, found by bisection), those added since in a map.
struct PlaneIndex
{
    za::Vector<int> packed; // the planes 0 .. packed.size() - 1, by key then number
    ankerl::unordered_dense::map<long long, za::Vector<int>> added;
    auto                                                     members()
    {
        return qvr::mem::list(packed, added);
    }
};
inline constexpr float minWidth = 8.f, maxWidth = 32.f;
// The lowest box the player ever has (the lying-down box's least, vr_prone_height): the recovered clip brushes' faces
// that move with a box's height (recoverClips) have their bounds grown for it. Quake's box is 56 tall (half 28).
inline constexpr float lowestBoxHeight = 12.f;

struct Tree
{
    za::Vector<mclipnode_t> nodes;
    za::Vector<mplane_t>    planes;
    za::Vector<int>         heads; // [sub]: its tree's root in nodes; -1 not built yet
    // Its planes' index (TreeBuilder), kept from one model's build to the next: the first `indexed` planes are in it.
    // Made again for each model's build it was most of a big map's allocations (ad_grendel: 5.2 million of 8.5, its 440
    // brush models times two trees, each indexing all the tree's planes again); a model built in play needs it too.
    PlaneIndex index;
    za::SizeT  indexed = 0;
    // What a load of the same map gets back (keepForReload): the tree as the load left it (its world's tree, and the
    // models prepared with the map: checkpoint), the models' builds after it let go.
    za::SizeT          keptNodes = 0, keptPlanes = 0;
    int                keptSolid = 0, keptEmpty = 0;
    za::Vector<int>    keptHeads;              // (empty: nothing to keep)
    const mclipnode_t* forClipnodes = nullptr; // the Brushes it was built from (their world's hull 0)
    glm::vec3          ext{0.f};               // the half size of the box it was built for
    int                redone = 0;             // pieces of its builds on the pool done again on one thread (buildTree)
    double             ms     = 0.0;           // the builds so far
    // (developer 1) the world's build on the pool: its brushes grown, its units built, merged; its units' count and the
    // slowest's build and pieces (the critical path: buildTree)
    double    growMs = 0.0, unitsMs = 0.0, mergeMs = 0.0, slowestMs = 0.0;
    za::SizeT slowestPieces = 0, units = 0;
    int       folded      = 0; // (developer 1) its builds' nodes folded (both sides the same leaf: TreeBuilder::fold)
    int       solidLeaves = 0, emptyLeaves = 0;
    bool      fromDisk = false; // the world's tree read from the disk cache (vr_hull_cache)
    int       cutBack  = 0;     // the world's compile (or file): its pieces cut back (reported by settle)
    auto      members()
    {
        return qvr::mem::list(nodes,
                              planes,
                              heads,
                              index,
                              indexed,
                              keptNodes,
                              keptPlanes,
                              keptSolid,
                              keptEmpty,
                              keptHeads,
                              forClipnodes,
                              ext,
                              ms,
                              solidLeaves,
                              emptyLeaves,
                              redone,
                              fromDisk,
                              cutBack,
                              growMs,
                              unitsMs,
                              mergeMs,
                              slowestMs,
                              slowestPieces,
                              units,
                              folded);
    }
};

extern mem::Cache<Tree> tree;

// A brush model's tree for one box, made in play on the pool (startModelTree): arrays of its own, so the box's other
// trees are traced meanwhile.
struct ModelTree
{
    za::SizeT sub = 0;
    Tree      tree;
    auto      members()
    {
        return qvr::mem::list(sub, tree);
    }
};

inline constexpr za::SizeT maxModelTrees = 128; // past these a model is swept each time

// Monsters' trees (vr_mhull): one per box size their widths ask for (a few: the widths come from the classes'
// settings); the player's size shares the player's tree. And the trees of single brush models, for any box.
struct MonsterTrees
{
    za::Vector<Tree>      trees;
    za::Vector<ModelTree> models; // (room for maxModelTrees from the first: a job holds its tree by pointer)
    auto                  members()
    {
        return qvr::mem::list(trees, models);
    }
};

extern mem::Cache<MonsterTrees> monsterTrees;

inline constexpr za::SizeT maxMonsterTrees = 128; // reserved before asynchronous builds: their Tree pointers remain stable

struct HullAudit
{
    za::U64 slots = 0, clears = 0, runtimeBuilds = 0, swept = 0;
};

inline HullAudit hullAudit;

struct KeptMap
{
    za::U64          key = 0;
    Brushes          brushes;
    Tree             player; // (its heads empty: none)
    za::Vector<Tree> monsters;
};

struct KeptMaps
{
    za::Vector<KeptMap> maps;                 // the most recent last
    za::U64             hits = 0, misses = 0; // loads that got theirs back, loads that built them
    auto                members()
    {
        return qvr::mem::list(maps, hits, misses);
    }
};

// Kept across game folder changes too (a map package mounted and let go): the key is the map's content, and nothing
// in them points anywhere while kept. Only counted (vr_memstats); vr_hull_keep bounds it.
extern mem::Cache<KeptMaps> kept;

struct MonsterClass
{
    const char* classname;
    const char* name;
    cvar_t*     width;
};

inline constexpr MonsterClass monsterClasses[] = {
    {"monster_army", "Grunt", &vr_mhull_army},
    {"monster_dog", "Rottweiler", &vr_mhull_dog},
    {"monster_ogre", "Ogre", &vr_mhull_ogre},
    {"monster_knight", "Knight", &vr_mhull_knight},
    {"monster_hell_knight", "Death Knight", &vr_mhull_hknight},
    {"monster_ranged_knight", "Ranged Knight", &vr_mhull_hknight}, // (Dawn of the Machine's: the death knight's width)
    {"monster_zombie", "Zombie", &vr_mhull_zombie},
    {"monster_wizard", "Scrag", &vr_mhull_wizard},
    {"monster_demon1", "Fiend", &vr_mhull_demon},
    {"monster_shambler", "Shambler", &vr_mhull_shambler},
    {"monster_super_shambler", "Super Shambler", &vr_mhull_shambler}, // (Dawn of the Machine's: the shambler's width)
    {"monster_shalrath", "Vore", &vr_mhull_shalrath},
    {"monster_enforcer", "Enforcer", &vr_mhull_enforcer},
    {"monster_fish", "Rotfish", &vr_mhull_fish},
    {"monster_tarbaby", "Spawn", &vr_mhull_tarbaby},
};

inline constexpr int monsterClassCount = static_cast<int>(sizeof(monsterClasses) / sizeof(monsterClasses[0]));

// The map load's builds on the pool (beforeLoad, spawned): the map as brushes, then the player's and the monsters'
// trees, made while the server spawns the map; settle() waits for them (every use of the brushes or the trees first).
// While they run, the main thread touches neither `built` nor the trees being made.
struct Pending
{
    jobs::Future<void>             brushes; // build(): the map as brushes
    za::Vector<Tree*>              trees;   // being compiled, each by its job below (after the brushes)
    za::Vector<jobs::Future<void>> run;
    glm::vec3                      playerExt{0.f}; // the player's tree's box, if it is one of them
    double                         posted = 0.0;   // when the builds were handed out (the load's report)
    double brushesBegan = 0.0;   // when build() started on its worker (its wait in the queue: the load's report)
    double brushesEnded = 0.0;   // and ended, the holes included
    bool   kept         = false; // the brushes (and the trees found) the last load's of the same map
    // vr_hull_defer (loadprof2, hullwait): from beforeLoad to afterLoad, only the player's boxes' trees (standing,
    // crouched, lying) are made with the load; the monsters' are compiled after it, on the pool ("Trees compiled in
    // play"), and a monster moves with Quake's hull meanwhile.
    bool                  deferring = false;
    za::Vector<glm::vec3> later; // the boxes the spawned map asked for (spawned: monsters by class, as the load's own)
};

inline Pending pending;

// The disk cache's counts this session (vr_hull_stats), added to by the trees' jobs.
struct DiskCounts
{
    za::Atomic<int>       read{0}, written{0}, missed{0}, rejected{0}, same{0}, differed{0};
    za::Atomic<long long> readUs{0};
};

inline DiskCounts diskCounts;

inline za::SizeT heldBytes(const Tree& t)
{
    return mem::heldBytes(t.nodes) + mem::heldBytes(t.planes) + mem::heldBytes(t.heads) + mem::heldBytes(t.index) +
           mem::heldBytes(t.keptHeads);
}

inline za::SizeT heldBytes(const KeptMap& k)
{
    return heldBytes(k.brushes) + heldBytes(k.player) + mem::heldBytes(k.monsters);
}

float          widthSetting();
void           settle();
const Brushes* worldBrushes(qmodel_t* world);
bool           wanted();
void           quakeHull(float size, float& width, float& height);
int            monsterClassOf(const edict_t* ent);
za::U64        keyOf(const qmodel_t* world);
za::SizeT      keepLimit();
float          hitWidthSetting();
void           collidingSubs(za::Vector<za::SizeT>& subs);
float          classWidth(int klass, float size, float quake);
int         buildTree(Tree& t, const Brushes& b, za::SizeT sub, const glm::dvec3* watch = nullptr, bool report = true);
const Tree& treeFor(const Brushes& b, za::SizeT sub, const glm::vec3& ext, const char* target = nullptr);
trace_t     treeTrace(const Tree& t, int head, const glm::vec3& start, const glm::vec3& end);
// A box (mins..maxs about the point) through a model (sub; hull0 its hull 0) as the box's tree answers, without the tree.
[[nodiscard]] trace_t sweepModel(
    const Brushes&   b,
    const hull_t&    hull0,
    za::SizeT        sub,
    const glm::vec3& start,
    const glm::vec3& mins,
    const glm::vec3& maxs,
    const glm::vec3& end);
// A move's box (lo..hi) from s to e through a model of `built` at `origin`: its tree, or a sweep while it has none.
[[nodiscard]] trace_t traceModel(
    const qmodel_t&  model,
    za::SizeT        sub,
    const glm::vec3& s,
    const glm::vec3& lo,
    const glm::vec3& hi,
    const glm::vec3& e,
    const glm::vec3& origin);
void build(Brushes& b, qmodel_t* world, za::U64 key);
// Hole blockers (vr_hull_holes.cpp, vr_hull_holes): after build's brushes, the boxes that close the gaps narrower than
// Quake's 32 box (grates, bars, pillar rows, a lift's edge) for every narrower box; holesKey: what they depend on
// beyond the world's geometry (the setting, the entities), mixed into keyOf.
void    addHoles(Brushes& b, const qmodel_t* world);
void    latchHoleSettings(); // the holes' settings read as addHoles does (the brushes read from the disk instead)
za::U64 holesKey(const qmodel_t* world);
void    registerHoleCommands(); // vr_hull_holes_census, _test, _near
// A brush model's blockers between it and another solid (a door's shut box with its frame, a lift built from a
// func_door with the walls at its stop): the last crossHoles of its holes. They hold only while it stands where they
// were found (its origin 0): never in its trees (which go wherever it goes: Dwell start's elevator, a func_door going
// down 824 units, carried a wall of them from its top to the bottom, in front of the way out; his VR note
// start_2026-11-30_17-30-24), met as boxes by clipBSP while it is there (vr_hull.cpp gatedClip).
[[nodiscard]] inline za::U32 treeHoles(const SubModel& sm, za::SizeT sub)
{
    return sub == 0 ? sm.numHoles : sm.numHoles - sm.crossHoles;
}

// A model's brushes as its trees are compiled from them: its own, then its hole blockers (a brush model's gated ones
// left out: treeHoles).
template <class F>
void eachTreeBrush(const Brushes& b, za::SizeT sub, F&& f)
{
    const SubModel& sm = b.subs[sub];
    for (za::U32 i = 0; i < sm.numBrushes; ++i)
    {
        f(b.brushes[sm.firstBrush + i]);
    }
    for (za::U32 i = 0, n = treeHoles(sm, sub); i < n; ++i)
    {
        f(b.brushes[sm.firstHole + i]);
    }
}
void  cutBack(Brushes& b);
void  cutBack(Tree& t);
Tree* findSlot(const mclipnode_t* clipnodes, const glm::vec3& ext);
// The faces a brush's planes make in the centre space of a box of half size ext (each moved by support): their points'
// bounds; false if they make none. (vr_hull_strays; recoverClips bounds a clip brush whose faces reach past its box.)
bool  brushReach(const Plane* planes, za::U32 count, const glm::dvec3& ext, glm::dvec3& lo, glm::dvec3& hi);
int   clientNum(const edict_t* ent);
float entWidthSetting();
// The trees compiled in play on the pool (vr_hull_async) finished first: before anything changes `built`'s layout or
// the trees' slots, or reads every tree (vr_hull.cpp, "Trees compiled in play"). The main thread's.
void joinBackground();
void joinBackgroundTree(const Tree* t); // ... that tree's alone, if it is one
int  backgroundStarted();               // this session's: posted, and how many are still running
int  backgroundRunning();

} // namespace qvr::hull::detail
