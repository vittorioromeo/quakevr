// vr_geomoddoors.cpp -- doors blown off their hinges (geomoddoors): see vr_geomoddoors.hpp.

#include "q_types.h"
#include <stdlib.h>
#include <string.h>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "world.h"
#include "gl_model.h"
#include "vr_engine_render.hpp"
#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Algorithm/StableSort.hpp"
#include "Zancle/Base/Exchange.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Cbrt.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "tunables/vr_tunables_geomod.hpp"
#include "vr_blastcarve.hpp"
#include "vr_box3d.hpp"
#include "vr_edictindex.hpp"
#include "vr_geom.hpp"
#include "vr_geomod.hpp"
#include "vr_geomoddoors_frac.hpp"
#include "vr_geomodtex.hpp"
#include "vr_blastkinds.hpp"
#include "vr_held.hpp"
#include "vr_physsound.hpp"
#include "vr_random.hpp"
#include "vr_api_progs.h"
#include "vr_progs.hpp"
#include "vr_server.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_server.hpp"
#include "vr_units.hpp"
#include "vr_geomoddoors.hpp"
#include <stdio.h>

namespace qvr::geomoddoors
{

using progs::fieldFloat;
using progs::fieldFloatOr;
using progs::fieldInt;
using progs::FieldOffsets;
using progs::fields;
using progs::fieldVec;
using progs::setFieldVec;

namespace
{

constexpr const char* bodyClass     = "vr_door_body"; // a whole door's body (a game without late precaches: AD's progs)
constexpr const char* bitClass      = "vr_door_bit";  // a broken door's piece (vr_geomoddoors_frac.hpp)
constexpr float       fadeTime      = 1.f;            // a small piece's fade (s), after vr_geomod_door_bit_fade
constexpr float       bitKick       = 0.4f;           // a piece's push out from the blast, a share of the door's throw
constexpr int         rebreakMost   = 3;              // pieces one blast breaks again at most (the hardest hit)
constexpr int         bitsMost      = 128;            // no piece breaks again while this many stand (each is an entity)
constexpr float       warmRange     = 1024.f; // the doors this near a player get their pieces' models made ahead
constexpr double      warmEvery     = 0.5;    // (s) the look for them
constexpr int         warmReserve   = 1536;   // models' slots (modelsFree) warming never takes (the breaks', below)
constexpr int         modelHeadroom = 1024;   // ... no piece takes (the carved world's brushes, the game's late models)
constexpr float       frameNear     = 4.f;    // the frame's points this far beside the door's edges ...
constexpr float       frameFar      = 12.f;   // ... and this far
constexpr float       frameStep     = 8.f;    // ... every this many units along them
constexpr int         frameLeast    = 4;      // a group with fewer points solid as compiled has no frame to lose
constexpr float       fallSpeed     = 60.f;   // a group falling out: pushed off its frame at this speed (units/s) ...
constexpr float       fallSpin      = 1.f;    // ... and tipped over at this many radians a second
constexpr float       boxReach      = 16.f;   // a carved box this near a group's box: its frame is checked
// The light pieces kept (fadeBits, keepOf): the highest ranks stay.
constexpr double keepDropped  = 20.0;   // s: one a hand let go of this lately is never picked to fade
constexpr float  keepNear     = 192.f;  // a player nearer than this counts for a piece ...
constexpr float  keepNearSize = 8.f;    // ... as this many units of its size, beside it (none at keepNear)
constexpr float  keepTouched  = 1000.f; // one a hand has had: before any other, the last held first
constexpr double keepLook     = 0.5;    // s: the next pick when one left too many lying (the ones just let go of)

// The game's functions a door's state is read and left with (looked up once per progs: findFunction scans them all).
struct Funcs
{
    const void* progs{nullptr};
    func_t      subNull{0};
    func_t      secretUse{0}; // id1's func_door_secret (its classname is "door" too)
    func_t      secretTouch{0};
    func_t      bitSetup{0}; // VR_DoorBit_Setup (vr_crates.cpp): a piece made a prop hands take, as a crate or a board
    func_t      carryForget{0}; // VR_Carry_Forget: the hands holding a thing let go of it (it is going)
};

// A piece by how it is handled (kindFor). Solid: as a crate (SOLID_BBOX, vr_rigid 2: carried, dragged, pushed, stood
// on; it breaks again). Light: as a crate's board or a brick (picked up, force grabbed, thrown; never in a player's
// way; the lowest ranked fade once more than vr_geomod_door_bits_light lie about: keepOf). Rubble: seen only (it meets
// the level alone and fades after vr_geomod_door_bit_fade).
enum class BitKind : int
{
    Solid,
    Light,
    Rubble,
};

// The small crate's weight and side (quakevr/data/props.txt: progs/vr_crate1.mdl, mass 40; 32 units): a wooden piece
// of its volume weighs the same.
constexpr float crateMass = 40.f;
constexpr float crateSide = 32.f;

struct Hurt
{
    int   num{0};
    float damage{0.f};
};

struct Pending
{
    int       master{0};
    glm::vec3 from{0.f};
    float     strength{1.f};
    Why       why{Why::Blast};
    int       activator{0};
};

struct WayOut
{
    int       body{0};
    float     made{0.f}; // the server's time
    glm::vec3 lo{0.f}, hi{0.f};
};

// A piece's cell's volume (units^3), by its model's name: worked out once (frac::info makes its region again).
struct Volume
{
    char  name[MAX_QPATH]{};
    float volume{0.f};
};

struct Warm
{
    char name[MAX_QPATH]{};
};

// A light piece a hand has had: when it last did (the server's time). Not saved: after a load none is.
struct Handled
{
    int    num{0};
    double at{0.0};
};

// A light piece that may be picked to fade, and its rank.
struct Pick
{
    int   num{0};
    float score{0.f};
};

// How much of a door's doorway is solid as compiled (doorway), for the box it was worked out for: neither changes
// while the map runs, but a group's box can (a leaf of it gone).
struct Doorway
{
    int       master{0};
    glm::vec3 lo{0.f}, hi{0.f};
    float     top{0.f}, sides{0.f};
};

struct State
{
    const qmodel_t*     world{nullptr}; // the map these are for
    double              time{0.0};      // the server's time last seen (a load goes back: reset)
    za::Vector<Hurt>    hurt;           // each piece's blast damage so far
    za::Vector<Pending> pending;        // groups to come off at the frame's end
    unsigned            version{~0u};   // the carved boxes' version and the craters cut at the last frame check
    int                 carved{-1};
    za::Vector<Group>   scratch;  // groups(): reused
    za::Vector<Doorway> doorways; // groups(): each door's, once asked for
    Stats               stats;
    Funcs               funcs;
    bool                watching{false};  // watch(): the bodies made since, said once all are at rest
    double              stillSince{-1.0}; // when the watched last all became still (-1: moving)
    za::Vector<int>     watched;
    za::Vector<WayOut>  ways;    // the bodies made in the last wayOutTime: their ways out (wayOut)
    za::Vector<int>     bits;    // the pieces standing (their entities; found again after a load: scanned)
    za::Vector<Volume>  volumes; // the pieces' volumes asked for so far (bitMass)
    bool                scanned{false};
    za::Vector<Pending> breaks;           // pieces to break again at the frame's end (master: the piece's entity)
    za::Vector<Warm>    warm;             // the pieces' models to make ahead (warmStep), the last first
    za::Vector<int>     warmedSubs;       // the door leaves (*N) whose first break's models are queued or made
    double              warmNext{0.0};    // the next look for doors near the players (warmDoors)
    bool                spare{false};     // frames without a tick come: the models are made in those (betweenTicks)
    bool                sayReady{false};  // "pieces' models ready" said once the queue empties (watch, warm command)
    za::U32             rng{0x2545f491u}; // the pieces' throws (the server's own: the clients get where they go)
    za::Vector<Handled> handled;          // the light pieces a hand has had (fadeBits)
    za::Vector<Pick>    picks;            // fadeBits: reused
    double              overSince{-1.0};  // since when more light pieces lie about than are kept (-1: no more do)
};
State state; // seat-shared: the server's doors

const Funcs& funcs()
{
    Funcs& f = state.funcs;
    if (f.progs != sv.qcvm.progs)
    {
        f.progs       = sv.qcvm.progs;
        f.subNull     = progs::findFunction("SUB_Null");
        f.secretUse   = progs::findFunction("fd_secret_use");
        f.secretTouch = progs::findFunction("secret_touch");
        f.bitSetup    = progs::findFunction("VR_DoorBit_Setup");
        f.carryForget = progs::findFunction("VR_Carry_Forget");
    }
    return f;
}

// Who carries `e` in a hand (QC .carry_player); null: nobody.
[[nodiscard]] edict_t* carrier(edict_t* e)
{
    const int ofs = fields().carry_player;
    const int p   = ofs >= 0 ? fieldInt(e, ofs) : 0;
    return p ? PROG_TO_EDICT(p) : nullptr;
}

// Game function `fn` run on `e` (self) with one float parameter.
void runOn(func_t fn, edict_t* e, float a)
{
    const int self = pr_global_struct->self, other = pr_global_struct->other;
    pr_global_struct->time  = qcvm->time;
    pr_global_struct->self  = EDICT_TO_PROG(e);
    pr_global_struct->other = EDICT_TO_PROG(qcvm->edicts);
    G_FLOAT(OFS_PARM0)      = a;
    PR_ExecuteProgram(fn);
    pr_global_struct->self  = self;
    pr_global_struct->other = other;
}

// `e` going (broken again, faded): the hands holding it let go first (the game's VR_Carry_Forget), then it is freed.
void forgetHandled(int num)
{
    for (za::SizeT i = 0; i < state.handled.size(); i++)
    {
        if (state.handled[i].num == num)
        {
            state.handled[i] = state.handled.back();
            state.handled.popBack();
            break; // (its number is used again)
        }
    }
}

void freeBit(edict_t* e)
{
    if (carrier(e) && funcs().carryForget)
    {
        const int self         = pr_global_struct->self;
        pr_global_struct->time = qcvm->time;
        pr_global_struct->self = EDICT_TO_PROG(qcvm->edicts);
        G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
        PR_ExecuteProgram(funcs().carryForget);
        pr_global_struct->self = self;
    }
    const int num = NUM_FOR_EDICT(e);
    forgetHandled(num);
    ED_Free(e);
}

// A new map or a loaded game: nothing carried over.
void syncMap()
{
    // (a load jumps the time either way: back, or on past a frame's step)
    if (state.world != sv.worldmodel || qcvm->time < state.time || qcvm->time > state.time + 1.0)
    {
        state.world = sv.worldmodel;
        state.hurt.clear();
        state.pending.clear();
        state.version = ~0u;
        state.carved  = -1;
        state.stats   = Stats{};
        state.ways.clear();
        state.bits.clear();
        state.volumes.clear();
        state.breaks.clear();
        state.scanned = false;
        state.warm.clear();
        state.warmedSubs.clear();
        state.doorways.clear();
        state.warmNext = 0.0;
        state.handled.clear();
        state.overSince = -1.0;
    }
    state.time = qcvm->time;
}

[[nodiscard]] qmodel_t* brushModelOf(const edict_t* e)
{
    const int index = static_cast<int>(e->v.modelindex);
    qmodel_t* m     = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    return m && m->type == mod_brush ? m : nullptr;
}

// A door's piece standing: id1's func_door and func_door_secret (classname "door"), AD's func_door; solid, a brush.
[[nodiscard]] bool isPiece(const edict_t* e)
{
    if (e->free || static_cast<int>(e->v.solid) != SOLID_BSP || !brushModelOf(e))
    {
        return false;
    }
    const char* cn = PR_GetString(e->v.classname);
    return !strcmp(cn, "door") || !strcmp(cn, "func_door");
}

[[nodiscard]] glm::vec3 restOf(edict_t* e)
{
    const int ofs = fields().pos1;
    return ofs >= 0 ? fieldVec(e, ofs) : geom::vec(e->v.origin);
}

[[nodiscard]] bool keyed(edict_t* e)
{
    const FieldOffsets& f = fields();
    return e->v.items != 0.f || fieldFloatOr(e, f.vr_itemId, 0.f) != 0.f || fieldFloatOr(e, f.ad_moditems, 0.f) != 0.f;
}

[[nodiscard]] bool secret(const edict_t* e)
{
    const Funcs& f = funcs();
    return (f.secretUse && e->v.use == f.secretUse) || (f.secretTouch && e->v.touch == f.secretTouch);
}

// The blast damage a piece comes off at: vr_geomod_door_damage for a 64x64 face, times the square root of its face's
// area over that. Keep even the smallest above one rocket (120), the biggest below two, allowing for splash falloff.
[[nodiscard]] float threshold(const edict_t* e)
{
    float d[3] = {e->v.size[0], e->v.size[1], e->v.size[2]};
    // (the two biggest sides: its face)
    const float small = za::min(d[0], za::min(d[1], d[2]));
    const float area  = (d[0] * d[1] * d[2]) / za::max(small, 1.f);
    return static_cast<float>(vr_geomod_door_damage.value) * za::clamp(za::sqrt(area / 4096.f), 0.85f, 1.25f);
}

[[nodiscard]] bool inGroup(const Group& g, const edict_t* e)
{
    const int num = NUM_FOR_EDICT(const_cast<edict_t*>(e));
    for (int i = 0; i < g.count; i++)
    {
        if (g.pieces[i] == num)
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] float& hurtOf(int num)
{
    for (Hurt& h : state.hurt)
    {
        if (h.num == num)
        {
            return h.damage;
        }
    }
    state.hurt.pushBack(Hurt{num, 0.f});
    return state.hurt.back().damage;
}

[[nodiscard]] bool queued(int master)
{
    for (const Pending& p : state.pending)
    {
        if (p.master == master)
        {
            return true;
        }
    }
    return false;
}

void runUse(edict_t* e, edict_t* activator)
{
    const int self = pr_global_struct->self, other = pr_global_struct->other;
    pr_global_struct->time  = qcvm->time;
    pr_global_struct->self  = EDICT_TO_PROG(e);
    pr_global_struct->other = EDICT_TO_PROG(activator);
    (void)progs::setGlobalEnt("activator", activator);
    PR_ExecuteProgram(e->v.use);
    pr_global_struct->self  = self;
    pr_global_struct->other = other;
}

// Every sound of entity `e` stopped (server::stopSounds: reliable, for every client): a door blown off while it moved
// left its movement's loop (id1's doors/hydro1.wav, its noise2 on CHAN_VOICE) playing for ever, nothing to replace it.
void stopSounds(edict_t* e)
{
    server::stopSounds(e);
    state.stats.silenced++;
}

// A piece left inert where it stood: not solid, not drawn, never moving or answering again, silent.
void leaveInert(edict_t* e, func_t subNull)
{
    stopSounds(e);
    e->v.solid      = SOLID_NOT;
    e->v.movetype   = MOVETYPE_NONE;
    e->v.modelindex = 0.f;
    e->v.model      = 0;
    e->v.takedamage = 0.f;
    e->v.nextthink  = -1.f;
    e->v.think = e->v.touch = e->v.use = e->v.blocked = subNull;
    VectorCopy(vec3_origin, e->v.velocity);
    VectorCopy(vec3_origin, e->v.avelocity);
    SV_LinkEdict(e, false);
}

// The touch field a door group's master spawned (id1's trigger_field, AD's ad_trigger_field): left touching nothing.
void quietField(edict_t* master, int ofs, func_t subNull)
{
    if (ofs < 0)
    {
        return;
    }
    const int prog = fieldInt(master, ofs);
    if (prog <= 0)
    {
        return;
    }
    edict_t* t = PROG_TO_EDICT(prog);
    if (t == qcvm->edicts || t->free)
    {
        return;
    }
    t->v.solid = SOLID_NOT;
    t->v.touch = subNull;
    SV_LinkEdict(t, false);
}

// The body of piece `p`: its model on a new prop thrown at `velocity`, turning at `spin` (rad/s).
edict_t* makeBody(edict_t* p, const glm::vec3& velocity, const glm::vec3& spin)
{
    edict_t* b      = ED_Alloc();
    b->v.classname  = PR_SetConstEngineString(bodyClass);
    b->v.model      = p->v.model;
    b->v.modelindex = p->v.modelindex;
    VectorCopy(p->v.origin, b->v.origin);
    VectorCopy(p->v.angles, b->v.angles);
    VectorCopy(p->v.mins, b->v.mins);
    VectorCopy(p->v.maxs, b->v.maxs);
    VectorCopy(p->v.size, b->v.size);
    b->v.movetype = MOVETYPE_BOUNCE;
    b->v.solid    = SOLID_NOT;
    b->v.flags    = 0.f;
    geom::store(velocity, b->v.velocity);
    const FieldOffsets& f = fields();
    if (f.vr_rigid >= 0)
    {
        fieldFloat(b, f.vr_rigid) = 1.f;
        edictindex::fieldStored(b, f.vr_rigid);
    }
    if (f.vr_spin >= 0)
    {
        setFieldVec(b, f.vr_spin, spin);
    }
    SV_LinkEdict(b, false);
    return b;
}

// The models in the server's precache list.
[[nodiscard]] int modelCount()
{
    int n = 1;
    while (n < MAX_MODELS && sv.model_precache[n])
    {
        n++;
    }
    return n;
}

// The models the game can still make on this map: the server's list's free slots or the engine's own table's, the fewer
// (the engine's holds others too: past its end the map stops, a Host_Error).
[[nodiscard]] int modelsFree()
{
    return za::min(MAX_MODELS - modelCount(), Mod_KnownMax() - Mod_KnownUsed());
}

// A piece's model's precache index (made now if new: its file from its name, everywhere); 0 if it can't be (progs
// other than Quake VR's: no late precaches; Arcane Dimensions runs on Quake VR's native game, -game ad -game quakevr).
[[nodiscard]] int bitModel(const char* nm)
{
    for (int i = 1; i < MAX_MODELS && sv.model_precache[i]; i++)
    {
        if (!strcmp(sv.model_precache[i], nm))
        {
            return sv.models[i] ? i : 0;
        }
    }
    if (modelsFree() <= modelHeadroom)
    {
        return 0; // (the pieces' share taken: the door comes off whole, a piece stays whole)
    }
    const int i = VR_LatePrecacheModel(Hunk_Strdup(nm, "doorbit")); // (the list keeps the pointer)
    return i > 0 && sv.models[i] ? i : 0;
}

// The pieces' models made ahead, one a frame (each ~0.6 ms: its skin and mesh), a frame without a tick if there are
// any: a breakable door's first break's once its map runs, a solid piece's next break's once it is made. A break then
// finds its models made (a door's break: well under 2 ms on the main thread, not 12); one before its models are ready
// makes the rest at once.
void warmChildren(const frac::Recipe& r, int lo, int hi)
{
    const int n = frac::countFor(r, lo, hi);
    for (int i = 0; i < n; ++i)
    {
        Warm w;
        if (frac::name(frac::child(r, i, n), w.name))
        {
            state.warm.pushBack(w);
        }
    }
}

// Door piece `e`, whole (sub 0: not a map's brush model).
[[nodiscard]] frac::Recipe leafOfDoor(const edict_t* e)
{
    const char*  model = PR_GetString(e->v.model);
    frac::Recipe whole;
    whole.sub  = model[0] == '*' ? atoi(model + 1) : 0;
    whole.seed = frac::seedFor(sv.name, whole.sub);
    return whole;
}

// Door group `g`'s first break's models queued (each leaf once a map), while warmReserve of the `room` (modelsFree) stay.
void warmGroup(const Group& g, int room)
{
    for (int i = 0; g.stay == Stay::No && i < g.count; i++)
    {
        const frac::Recipe whole = leafOfDoor(EDICT_NUM(g.pieces[i]));
        if (whole.sub <= 0 ||
            za::find(state.warmedSubs.begin(), state.warmedSubs.end(), whole.sub) != state.warmedSubs.end() ||
            room - static_cast<int>(state.warm.size()) <= warmReserve)
        {
            continue;
        }
        state.warmedSubs.pushBack(whole.sub);
        warmChildren(whole, static_cast<int>(vr_geomod_door_bits_min.value), static_cast<int>(vr_geomod_door_bits_max.value));
    }
}

// The doors within warmRange of a player warmed (every warmEvery s): a big map's ~75 doors' ~1200 models never all
// made (ad_sepulcher; the precache list's 4096, the clients' loads), the ones he may blow ready before he does.
void warmDoors()
{
    if (sv.state != ss_active || !vr_geomod_doors.value || !geomod::enabled() || qcvm->time < state.warmNext)
    {
        return;
    }
    state.warmNext        = qcvm->time + warmEvery;
    za::Vector<Group>& gs = state.scratch;
    groups(gs);
    const int room = modelsFree();
    for (const Group& g : gs)
    {
        bool near = false;
        for (int c = 0; c < svs.maxclients && !near && g.stay == Stay::No; c++)
        {
            const edict_t*  p  = svs.clients[c].active ? svs.clients[c].edict : nullptr;
            const glm::vec3 at = p ? geom::vec(p->v.origin) : glm::vec3{0.f};
            near               = p && glm::distance(glm::clamp(at, g.lo, g.hi), at) < warmRange;
        }
        if (near)
        {
            warmGroup(g, room);
        }
    }
}

void warmStep()
{
    if (state.warm.empty())
    {
        // (Nothing left to make: the warm command's "ready" said on the frame after it, where a script's vr_waitprint
        // already listens. Doors near a player are warmed by themselves, warmDoors, so the command often queues
        // nothing; said only as the queue emptied, a test waiting for the line waited its whole 900 frames: doorgrab2.)
        if (state.sayReady)
        {
            Con_Printf("geomoddoors: pieces' models ready\n");
            state.sayReady = false;
        }
        return;
    }
    const Warm w = state.warm.back();
    state.warm.popBack();
    if (modelsFree() > warmReserve) // (a broken piece's children too: what is left is for the breaks)
    {
        (void)bitModel(w.name);
    }
    if (state.warm.empty() && (state.watching || state.sayReady))
    {
        Con_Printf("geomoddoors: pieces' models ready\n"); // (the self-test's)
        state.sayReady = false;
    }
}

// Where a piece's parent lies: its model's origin in the world, its turn (an alias model's angles; a door's: none),
// and the point of the door's model space its origin is (a door: its own origin; a piece: its centroid).
struct Pose
{
    glm::vec3 origin{0.f}, angles{0.f}, centroid{0.f};
};

// Piece `r` of a parent at `parent`: a Box3D prop (its alias model, vr_rigid) thrown at `velocity`, turning at `spin`
// (rad/s); SOLID_BBOX (players, monsters and shots meet it; Box3D keeps its box round it as it turns) unless smaller
// than vr_geomod_door_bit_small: then not solid, meeting only the level (Box3D's filter), fading after
// vr_geomod_door_bit_fade (its .ltime: when it starts to). Null if it can't be made.
edict_t* spawnBit(const frac::Recipe& r, const frac::Info& inf, const Pose& parent, const glm::vec3& velocity, const glm::vec3& spin)
{
    char nm[MAX_QPATH];
    if (!frac::name(r, nm))
    {
        return nullptr;
    }
    const int index = bitModel(nm);
    if (!index)
    {
        return nullptr;
    }
    // (rubble: too small to see in a hand, it goes; light: under the size, or the last break's: it breaks no more; a
    // game without the pieces' set-up: solid as before, the rest rubble)
    const func_t    setup    = funcs().bitSetup;
    const BitKind   kind     = inf.size < static_cast<float>(vr_geomod_door_bit_rubble.value) ? BitKind::Rubble
                               : inf.size < static_cast<float>(vr_geomod_door_bit_small.value) ||
                                       r.depth >= static_cast<int>(vr_geomod_door_levels.value)
                                   ? (setup ? BitKind::Light : BitKind::Rubble)
                                   : BitKind::Solid;
    const bool      cosmetic = kind == BitKind::Rubble;
    const glm::mat3 axes     = held::axesFromAngles(&parent.angles[0], false);
    edict_t*        b        = ED_Alloc();
    forgetHandled(NUM_FOR_EDICT(b)); // A script may have removed the former occupant directly.
    b->v.classname  = PR_SetConstEngineString(bitClass);
    b->v.model      = PR_SetEngineString(sv.model_precache[index]);
    b->v.modelindex = static_cast<float>(index);
    geom::store(parent.origin + axes * (inf.centroid - parent.centroid), b->v.origin);
    geom::store(parent.angles, b->v.angles);
    geom::store(inf.lo - inf.centroid, b->v.mins);
    geom::store(inf.hi - inf.centroid, b->v.maxs);
    VectorSubtract(b->v.maxs, b->v.mins, b->v.size);
    b->v.movetype         = MOVETYPE_BOUNCE;
    b->v.solid            = cosmetic ? SOLID_NOT : SOLID_BBOX;
    b->v.flags            = 0.f;
    b->v.ltime            = cosmetic ? static_cast<float>(qcvm->time + vr_geomod_door_bit_fade.value) : 0.f;
    const FieldOffsets& f = fields();
    if (f.vr_rigid >= 0)
    {
        fieldFloat(b, f.vr_rigid) = cosmetic ? 1.f : 2.f; // (2: a solid prop, as an explosive box)
        edictindex::fieldStored(b, f.vr_rigid);
    }
    if (!cosmetic && setup)
    {
        // A prop hands take: the crate's own set-up (solid), a crate's board's (light).
        runOn(setup, b, kind == BitKind::Solid ? 1.f : 0.f);
    }
    geom::store(velocity, b->v.velocity);
    if (f.vr_spin >= 0)
    {
        setFieldVec(b, f.vr_spin, spin);
    }
    SV_LinkEdict(b, false);
    state.bits.pushBack(NUM_FOR_EDICT(b));
    state.stats.bits++;
    state.stats.cosmetic += cosmetic ? 1 : 0;
    state.stats.light += kind == BitKind::Light ? 1 : 0;
    if (kind == BitKind::Solid)
    {
        warmChildren(r,
                     static_cast<int>(vr_geomod_door_rebreak_min.value),
                     static_cast<int>(vr_geomod_door_rebreak_max.value));
    }
    return b;
}

[[nodiscard]] glm::vec3 randomUnit(za::U32& s)
{
    const glm::vec3 v{vrand::xorshiftRange(s, -1.f, 1.f),
                      vrand::xorshiftRange(s, -1.f, 1.f),
                      vrand::xorshiftRange(s, -1.f, 1.f)};
    return glm::length(v) > 1e-3f ? glm::normalize(v) : glm::vec3{0.f, 0.f, 1.f};
}

// The pieces of `parent` (the door's leaf `e` when `r` is the door's, else a piece) made: each moving at `velocity`
// and pushed out from `from` (the blast) at `kick` units/s, turning about `spin` (+ a little at random). Their count
// and numbers in `made`; the first's entity returned (null: none made).
edict_t* breakInto(const frac::Recipe& r,
                   const Pose&         parent,
                   int                 lo,
                   int                 hi,
                   const glm::vec3&    velocity,
                   const glm::vec3&    spin,
                   const glm::vec3&    from,
                   float               kick,
                   za::Vector<int>&    made)
{
    made.clear();
    const int  n     = frac::countFor(r, lo, hi);
    edict_t*   first = nullptr;
    frac::Info infos[frac::maxCount];
    bool       ok[frac::maxCount]{};
    if (frac::children(r, n, infos, ok) == 0)
    {
        return nullptr;
    }
    for (int i = 0; i < n; ++i)
    {
        const frac::Recipe c   = frac::child(r, i, n);
        const frac::Info&  inf = infos[i];
        if (!ok[i])
        {
            continue;
        }
        const glm::mat3 axes = held::axesFromAngles(&parent.angles[0], false);
        const glm::vec3 at   = parent.origin + axes * (inf.centroid - parent.centroid);
        glm::vec3       out  = at - from;
        out                  = glm::length(out) > 1e-3f ? glm::normalize(out) : randomUnit(state.rng);
        const glm::vec3 v    = velocity + out * kick * vrand::xorshiftRange(state.rng, 0.6f, 1.f) +
                               randomUnit(state.rng) * kick * 0.15f;
        const float     turn = glm::length(spin);
        edict_t*        b    = spawnBit(c, inf, parent, v, spin + randomUnit(state.rng) * (turn * 0.5f + 0.5f));
        if (b)
        {
            made.pushBack(NUM_FOR_EDICT(b));
            first = first ? first : b;
        }
    }
    // (yardmaps) The break heard as what the door is made of (its material's heavy knock; a piece's own break quieter).
    char texture[16];
    if (first && frac::mainTextureOf(r.sub, texture))
    {
        (void)physsound::breakSound(physsound::materialOfTexture(texture), parent.origin, r.depth > 0 ? 0.6f : 1.f);
    }
    return first;
}

// The pieces standing, found again after a load (once a map).
void scanBits()
{
    if (state.scanned)
    {
        return;
    }
    state.scanned = true;
    state.bits.clear();
    progs::forEachEdict(1,
                        [](edict_t* e)
    {
        if (!e->free && isBit(e))
        {
            state.bits.pushBack(NUM_FOR_EDICT(e));
        }
    });
}

[[nodiscard]] bool queuedBreak(int num)
{
    for (const Pending& p : state.breaks)
    {
        if (p.master == num)
        {
            return true;
        }
    }
    return false;
}

// Piece `p.master` broken again (into vr_geomod_door_rebreak_min .. _max), pushed out from the blast; gone itself.
void rebreak(const Pending& p)
{
    edict_t*     e = p.master > 0 && p.master < qcvm->num_edicts ? EDICT_NUM(p.master) : nullptr;
    frac::Recipe r;
    frac::Info   inf;
    if (!e || e->free || !isBit(e) || !frac::parse(PR_GetString(e->v.model), r) || !frac::info(r, inf))
    {
        return;
    }
    const Pose      parent{geom::vec(e->v.origin), geom::vec(e->v.angles), inf.centroid};
    const float     k = za::clamp(p.strength, 0.5f, 2.f);
    za::Vector<int> made;
    (void)breakInto(r,
                    parent,
                    static_cast<int>(vr_geomod_door_rebreak_min.value),
                    static_cast<int>(vr_geomod_door_rebreak_max.value),
                    geom::vec(e->v.velocity),
                    randomUnit(state.rng) * static_cast<float>(vr_geomod_door_spin.value) * k * 0.5f,
                    p.from,
                    static_cast<float>(vr_geomod_door_throw.value) * bitKick * k,
                    made);
    if (made.empty())
    {
        return; // (it stays whole)
    }
    state.stats.rebroken++;
    state.stats.lastRebreak = static_cast<int>(made.size());
    if (state.watching)
    {
        for (const int num : made)
        {
            state.watched.pushBack(num);
        }
    }
    freeBit(e); // (in a hand: let go of first; its pieces fall from where it was held)
}

// The small pieces faded (alpha) over fadeTime once their time is up, then gone; the list kept to the live ones. A
// piece in a hand never fades (one taken as it fades is whole again). The light pieces stay, but once more than
// vr_geomod_door_bits_light have lain about for vr_geomod_door_bit_fade seconds (as long as rubble lies) the lowest
// ranked (keepOf: the smallest no player is near or has had in a hand) go the same way; never one in a hand, nor one
// let go of in the last keepDropped seconds (it counts among those kept).
void fadeBits()
{
    const int    alpha = fields().alpha;
    const double now   = qcvm->time;
    za::SizeT    kept  = 0;
    int          gone = 0, left = 0, light = 0;
    for (const int num : state.bits)
    {
        edict_t* e = num < qcvm->num_edicts ? EDICT_NUM(num) : nullptr;
        if (!e || e->free || !bitLight(e))
        {
            continue;
        }
        if (!carrier(e))
        {
            light += e->v.ltime <= 0.f ? 1 : 0;
            continue;
        }
        Handled* h = nullptr;
        for (Handled& o : state.handled)
        {
            h = o.num == num ? &o : h;
        }
        if (!h)
        {
            state.handled.pushBack(Handled{num, now});
        }
        else
        {
            h->at = now;
        }
    }
    const int over = light - za::max(static_cast<int>(vr_geomod_door_bits_light.value), 0);
    if (over <= 0)
    {
        state.overSince = -1.0;
    }
    else if (state.overSince < 0.0 || state.overSince > now)
    {
        state.overSince = now;
    }
    if (over > 0 && now - state.overSince >= static_cast<double>(vr_geomod_door_bit_fade.value))
    {
        state.picks.clear();
        for (const int num : state.bits)
        {
            edict_t* e = num < qcvm->num_edicts ? EDICT_NUM(num) : nullptr;
            if (e && !e->free && e->v.ltime <= 0.f && bitLight(e) && !carrier(e))
            {
                const Keep k = keepOf(e);
                if (!k.exempt)
                {
                    state.picks.pushBack(Pick{num, k.score});
                }
            }
        }
        za::stableSort(state.picks.begin(), state.picks.end(), [](const Pick& a, const Pick& b) {
            return a.score < b.score;
        });
        int picked = 0;
        for (za::SizeT i = 0; i < state.picks.size() && static_cast<int>(i) < over; i++)
        {
            EDICT_NUM(state.picks[i].num)->v.ltime = static_cast<float>(now);
            picked++;
        }
        if (picked > 0 && state.watching)
        {
            Con_Printf("geomoddoors: light pieces picked to fade: %d of %d lying about\n", picked, light);
        }
        // (too many still: the ones just let go of; looked at again soon)
        state.overSince = now - static_cast<double>(vr_geomod_door_bit_fade.value) + keepLook;
    }
    for (const int num : state.bits)
    {
        edict_t* e = num < qcvm->num_edicts ? EDICT_NUM(num) : nullptr;
        if (!e || e->free || !isBit(e))
        {
            continue;
        }
        if (carrier(e))
        {
            if (e->v.ltime > 0.f)
            {
                e->v.ltime = 0.f;
                if (alpha >= 0)
                {
                    progs::setFieldFloat(e, alpha, 0.f); // (0 is Quake's opaque)
                }
            }
        }
        if (e->v.ltime > 0.f && qcvm->time >= e->v.ltime)
        {
            const float a = 1.f - static_cast<float>(qcvm->time - e->v.ltime) / fadeTime;
            if (a <= 0.f)
            {
                freeBit(e);
                state.stats.faded++;
                gone++;
                continue;
            }
            if (alpha >= 0)
            {
                progs::setFieldFloat(e, alpha, za::max(a, 1e-3f)); // (0 is Quake's opaque)
            }
        }
        left += e->v.ltime > 0.f ? 1 : 0;
        state.bits[kept++] = num;
    }
    state.bits.resize(kept);
    if (gone > 0 && left == 0 && state.watching)
    {
        Con_Printf("geomoddoors: debris gone (%d faded)\n", state.stats.faded);
    }
}

[[nodiscard]] glm::vec3 axis(int i)
{
    glm::vec3 a{0.f};
    a[i] = 1.f;
    return a;
}

// The frame's points of `g` (frameNear and frameFar beside its sides and over its top, every frameStep along them, in
// its middle across): `fn(p, top)`.
template <typename F>
void forFramePoints(const Group& g, F&& fn)
{
    const int   t = g.thin, w = 1 - t;
    const float mid = (g.lo[t] + g.hi[t]) * 0.5f;
    const auto  at  = [&](float along, float z)
    {
        glm::vec3 p{0.f};
        p[t] = mid;
        p[w] = along;
        p.z  = z;
        return p;
    };
    for (const float d : {frameNear, frameFar})
    {
        for (float z = g.lo.z + frameStep * 0.5f; z < g.hi.z; z += frameStep)
        {
            fn(at(g.lo[w] - d, z), false);
            fn(at(g.hi[w] + d, z), false);
        }
        for (float x = g.lo[w] - d; x <= g.hi[w] + d + 0.01f; x += frameStep)
        {
            fn(at(x, g.hi.z + d), true);
        }
    }
}

// The shares of `g`'s top and sides points solid in the world as compiled.
void doorway(const Group& g, float& top, float& sides)
{
    int n[2] = {0, 0}, solid[2] = {0, 0};
    forFramePoints(g,
                   [&](const glm::vec3& p, bool over)
    {
        n[over]++;
        solid[over] += worldtrace::contentsOf(sv.worldmodel, p) == CONTENTS_SOLID ? 1 : 0;
    });
    sides = n[0] ? static_cast<float>(solid[0]) / static_cast<float>(n[0]) : 0.f;
    top   = n[1] ? static_cast<float>(solid[1]) / static_cast<float>(n[1]) : 0.f;
}

// The same, kept from the last look (the doors are looked at every half second and at every blast, ~100 points each).
[[nodiscard]] const Doorway& doorwayOf(const Group& g)
{
    Doorway* kept = nullptr;
    for (Doorway& d : state.doorways)
    {
        kept = d.master == g.master ? &d : kept;
    }
    if (!kept)
    {
        state.doorways.pushBack(Doorway{});
        kept = &state.doorways.back();
    }
    else if (kept->lo == g.lo && kept->hi == g.hi)
    {
        return *kept;
    }
    kept->master = g.master;
    kept->lo     = g.lo;
    kept->hi     = g.hi;
    doorway(g, kept->top, kept->sides);
    return *kept;
}

// The share of `g`'s face, moved `d` units off it towards `side` (+1: past hi, -1: past lo, along its thin axis), in
// the world solid (as it is now: carved): a door stop, a narrower passage, a wall it would be thrown into.
[[nodiscard]] float blocked(const Group& g, float side, float d)
{
    const int t = g.thin, w = 1 - t;
    int       n = 0, solid = 0;
    for (float a = g.lo[w] + 2.f; a <= g.hi[w] - 2.f + 0.01f; a += frameStep)
    {
        for (float z = g.lo.z + 2.f; z <= g.hi.z - 2.f + 0.01f; z += frameStep)
        {
            glm::vec3 p{0.f};
            p[t] = side > 0.f ? g.hi[t] + d : g.lo[t] - d;
            p[w] = a;
            p.z  = z;
            n++;
            solid += worldtrace::contents(p) == CONTENTS_SOLID ? 1 : 0;
        }
    }
    return n ? static_cast<float>(solid) / static_cast<float>(n) : 1.f;
}

void frameCheck()
{
    if (geomod::boxCount() == 0 || vr_geomod_door_frame.value <= 0.f || blastcarve::pending() > 0)
    {
        return;
    }
    const unsigned version = geomod::version();
    const int      carved  = blastcarve::stats().carved;
    if (version == state.version && carved == state.carved)
    {
        return;
    }
    state.version = version;
    state.carved  = carved;
    za::Vector<Group> gs;
    groups(gs);
    for (const Group& g : gs)
    {
        if (g.stay != Stay::No || queued(g.master))
        {
            continue;
        }
        const glm::vec3 lo = g.lo - glm::vec3{boxReach}, hi = g.hi + glm::vec3{boxReach};
        glm::vec3       nearest{0.f};
        float           best = -1.f;
        for (int i = 0; i < geomod::boxCount(); i++)
        {
            glm::vec3 blo, bhi;
            geomod::box(i, blo, bhi);
            if (glm::any(glm::greaterThan(blo, hi)) || glm::any(glm::lessThan(bhi, lo)))
            {
                continue;
            }
            const glm::vec3 c = (blo + bhi) * 0.5f;
            const float     d = glm::distance(c, (g.lo + g.hi) * 0.5f);
            if (best < 0.f || d < best)
            {
                best    = d;
                nearest = c;
            }
        }
        if (best < 0.f)
        {
            continue;
        }
        int         samples       = 0;
        const float gone          = frameGone(g, &samples);
        state.stats.lastFrameGone = gone;
        if (samples >= frameLeast && gone >= vr_geomod_door_frame.value)
        {
            Con_DPrintf("geomoddoors: door %d's frame %.0f%% carved away (%d points): falls out\n",
                        g.master,
                        gone * 100.f,
                        samples);
            state.pending.pushBack(Pending{g.master, nearest, 1.f, Why::Frame, 0});
        }
    }
}

} // namespace

const char* stayName(Stay s)
{
    switch (s)
    {
        case Stay::No:
            return "can come off";
        case Stay::Key:
            return "needs a key";
        case Stay::Secret:
            return "secret door";
        case Stay::Flat:
            return "no upright panel (a lift, a trapdoor, a bridge, a block)";
        case Stay::Small:
            return "too small";
        case Stay::Big:
            return "too big";
        case Stay::Count:
            break;
    }
    return "?";
}

void groups(za::Vector<Group>& out)
{
    out.clear();
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (!isPiece(e))
        {
            return;
        }
        const int num    = NUM_FOR_EDICT(e);
        edict_t*  owner  = PROG_TO_EDICT(e->v.owner);
        const int master = owner != qcvm->edicts && isPiece(owner) ? NUM_FOR_EDICT(owner) : num;
        Group*    g      = nullptr;
        for (Group& h : out)
        {
            g = h.master == master ? &h : g;
        }
        if (!g)
        {
            out.pushBack(Group{});
            g         = &out.back();
            g->master = master;
        }
        if (g->count < maxPieces)
        {
            g->pieces[g->count++] = num;
        }
    });
    for (Group& g : out)
    {
        bool key = false, hidden = false, slab = true, small = false;
        for (int i = 0; i < g.count; i++)
        {
            edict_t*        e   = EDICT_NUM(g.pieces[i]);
            const glm::vec3 at  = restOf(e);
            const glm::vec3 plo = at + geom::vec(e->v.mins), phi = at + geom::vec(e->v.maxs);
            g.lo   = i == 0 ? plo : glm::min(g.lo, plo);
            g.hi   = i == 0 ? phi : glm::max(g.hi, phi);
            key    = key || keyed(e);
            hidden = hidden || secret(e);
            // A door's panel: thin across (x or y), at most 64 units and 0.4 of its face's longer side (e1m1's first
            // doors: 48 by 64 by 128); not a lift, a trapdoor or a block (e1m1's rising pillar is a func_door too).
            const glm::vec3 s    = phi - plo;
            const float     thin = za::min(s.x, s.y), face = za::max(za::max(s.x, s.y), s.z);
            slab  = slab && s.z > thin && thin <= 64.f && thin <= 0.4f * face;
            small = small || za::min(za::max(s.x, s.y), s.z) < 32.f;
        }
        key = key || keyed(EDICT_NUM(g.master));
        if (geomod::extreme()) // (geomodprotect2, vr_geomod 2: "even locked doors"; secret doors too)
        {
            key = hidden = false;
        }
        const glm::vec3 size = g.hi - g.lo;
        g.thin               = size.x < size.y ? 0 : 1;
        g.stay = key      ? Stay::Key
                 : hidden ? Stay::Secret
                 : small  ? Stay::Small
                 : !slab  ? Stay::Flat
                 : za::max(size.x, za::max(size.y, size.z)) > static_cast<float>(vr_geomod_door_size_max.value)
                     ? Stay::Big
                     : Stay::No;
        // ... in a doorway, as compiled: the world solid over most of its top (its lintel), or a thin panel (32 units
        // at most) with the world beside most of its sides (a door into a taller room). e1m1's slime bridge (64 thick)
        // and the lifts have open air over them.
        if (g.stay == Stay::No)
        {
            const Doorway& way  = doorwayOf(g);
            const float    thin = za::min(size.x, size.y);
            g.stay              = way.top >= 0.5f || (thin <= 32.f && way.sides >= 0.5f) ? Stay::No : Stay::Flat;
        }
    }
}

float frameGone(const Group& g, int* samples)
{
    int solid = 0, gone = 0;
    forFramePoints(g,
                   [&](const glm::vec3& p, bool)
    {
        if (worldtrace::contentsOf(sv.worldmodel, p) == CONTENTS_SOLID)
        {
            solid++;
            gone += worldtrace::contents(p) != CONTENTS_SOLID ? 1 : 0; // (the carved world's)
        }
    });
    if (samples)
    {
        *samples = solid;
    }
    return solid > 0 ? static_cast<float>(gone) / static_cast<float>(solid) : 0.f;
}

bool detach(int master, const glm::vec3& from, float strength, Why why, edict_t* activator)
{
    if (!sv.active || master <= 0 || master >= qcvm->num_edicts)
    {
        return false;
    }
    za::Vector<Group>& gs = state.scratch;
    groups(gs);
    const Group* found = nullptr;
    for (const Group& g : gs)
    {
        found = g.master == master ? &g : found;
    }
    if (!found || found->stay != Stay::No)
    {
        return false;
    }
    const Group  g = *found;
    const Funcs& f = funcs();
    edict_t*     m = EDICT_NUM(master);
    // As if opened: a group shut (every piece at rest where it starts) runs its use once (its targets, its message).
    bool shut = true;
    for (int i = 0; i < g.count; i++)
    {
        edict_t* e = EDICT_NUM(g.pieces[i]);
        shut       = shut && glm::distance(geom::vec(e->v.origin), restOf(e)) < 0.5f;
    }
    if (shut && m->v.use && m->v.use != f.subNull)
    {
        runUse(m, activator ? activator : qcvm->edicts);
        state.stats.fired++;
    }
    const glm::vec3 n = axis(g.thin);
    const glm::vec3 up{0.f, 0.f, 1.f};
    int             made = 0;
    // How far each way it may go clear of its doorway: up to its thickness and a half (past the jambs' edges), as long
    // as at most a quarter of its face is in the world there.
    const auto clearRun = [&](float side)
    {
        const float most = za::min((g.hi[g.thin] - g.lo[g.thin]) * 1.5f, 64.f);
        float       run  = 0.f;
        for (float d = frameStep; d <= most + 0.01f && blocked(g, side, d) <= 0.25f; d += frameStep)
        {
            run = d;
        }
        return run;
    };
    const float runs[2] = {clearRun(-1.f), clearRun(1.f)};
    for (int i = 0; i < g.count; i++)
    {
        edict_t* e = EDICT_NUM(g.pieces[i]);
        if (e->free || !brushModelOf(e))
        {
            continue; // (its use removed it: a killtarget)
        }
        const glm::vec3 c    = geom::vec(e->v.origin) + (geom::vec(e->v.mins) + geom::vec(e->v.maxs)) * 0.5f;
        const float     side = c[g.thin] >= from[g.thin] ? 1.f : -1.f;
        const float     run  = runs[side > 0.f ? 1 : 0];
        glm::vec3       away = c - from;
        away.z               = 0.f;
        away                 = glm::length(away) > 1e-3f ? glm::normalize(away) : n * side;
        glm::vec3 dir        = glm::normalize(n * side + away * 0.3f);
        float     speed      = fallSpeed;
        float     turn       = fallSpin;
        if (why != Why::Frame)
        {
            const float k = za::clamp(strength, 0.5f, 2.f);
            speed         = static_cast<float>(vr_geomod_door_throw.value) * k;
            turn          = static_cast<float>(vr_geomod_door_spin.value) * k;
            dir           = glm::normalize(dir + up * 0.25f);
        }
        else
        {
            dir = n * side;
        }
        glm::vec3       flat = glm::vec3{dir.x, dir.y, 0.f};
        const glm::vec3 tip  = glm::length(flat) > 1e-3f ? glm::normalize(glm::cross(up, glm::normalize(flat)))
                                                         : axis(1 - g.thin);
        // Broken in vr_geomod_door_bits_min .. _max pieces (the door's model cut: vr_geomoddoors_frac.hpp), each pushed
        // out from the blast as well; a whole body where no piece can be made (AD's progs: no late precaches).
        const char*  model = PR_GetString(e->v.model);
        frac::Recipe whole;
        whole.sub  = model[0] == '*' ? atoi(model + 1) : 0;
        whole.seed = frac::seedFor(sv.name, whole.sub);
        za::Vector<int> bodies;
        edict_t*        b = nullptr;
        if (whole.sub > 0)
        {
            const Pose door{geom::vec(e->v.origin), glm::vec3{0.f}, glm::vec3{0.f}};
            b = breakInto(whole,
                          door,
                          static_cast<int>(vr_geomod_door_bits_min.value),
                          static_cast<int>(vr_geomod_door_bits_max.value),
                          dir * speed,
                          tip * turn,
                          from,
                          why == Why::Frame ? 0.f : speed * bitKick,
                          bodies);
        }
        if (!b)
        {
            b = makeBody(e, dir * speed, tip * turn);
            bodies.clear();
            bodies.pushBack(NUM_FOR_EDICT(b));
        }
        for (const int num : bodies)
        {
            WayOut way{num,
                       static_cast<float>(qcvm->time),
                       restOf(e) + geom::vec(e->v.mins) - 4.f,
                       restOf(e) + geom::vec(e->v.maxs) + 4.f};
            way.hi.z += 4.f;
            (side > 0.f ? way.hi[g.thin] : way.lo[g.thin]) += side * run;
            state.ways.pushBack(way);
            if (state.watching)
            {
                state.watched.pushBack(num);
            }
        }
        leaveInert(e, f.subNull);
        state.stats.bodies += static_cast<int>(bodies.size());
        state.stats.lastPieces = static_cast<int>(bodies.size());
        state.stats.lastThrow  = dir * speed;
        if (made++ == 0)
        {
            state.stats.lastBody = NUM_FOR_EDICT(b);
        }
    }
    quietField(m, fields().trigger_field, f.subNull);
    quietField(m, fields().ad_trigger_field, f.subNull);
    (why == Why::Frame ? state.stats.fell : state.stats.blown)++;
    state.stats.lastMaster = master;
    Con_DPrintf("geomoddoors: door %d off its hinges (%s): %d bodies\n",
                master,
                why == Why::Frame   ? "its frame carved away"
                : why == Why::Blast ? "a blast"
                                    : "a command",
                made);
    return made > 0;
}

void appendSaveLines(za::String& out)
{
    for (const Hurt& h : state.hurt)
        if (const auto* e = progs::edictAt(h.num); h.damage > 0 && e && isPiece(e))
            out += va("// qvrworld door %d %.9g\n", h.num, h.damage);
}

void restoreDamage(const za::Vector<za::String>& lines)
{
    // A quick reload of the same map need not produce a clock jump.
    // Even an empty snapshot replaces the previous damage completely.
    syncMap();
    state.hurt.clear();
    for (const auto& line : lines)
    {
        Hurt h;
        if (sscanf(line.cStr(), "door %d %f", &h.num, &h.damage) != 2 || !(h.damage > 0 && h.damage < 1e9f))
            continue;
        if (const auto* e = progs::edictAt(h.num); e && isPiece(e))
            hurtOf(h.num) = h.damage;
    }
}

void blast(edict_t* inflictor, const glm::vec3& origin, float damage)
{
    if (!vr_geomod_doors.value || vr_geomod_door_damage.value <= 0.f || !sv.active || !sv.worldmodel || damage <= 0.f)
    {
        return;
    }
    const progs::ServerVm vm;
    syncMap();
    state.stats.lastBlast = origin;
    if (state.watching)
    {
        Con_Printf("geomoddoors: blast at %.0f %.0f %.0f\n", origin.x, origin.y, origin.z); // (the self-test's)
    }
    za::Vector<Group>& gs = state.scratch;
    groups(gs);
    for (const Group& g : gs)
    {
        if (g.stay != Stay::No || queued(g.master))
        {
            continue;
        }
        for (int i = 0; i < g.count; i++)
        {
            edict_t*        e      = EDICT_NUM(g.pieces[i]);
            const glm::vec3 lo     = geom::vec(e->v.origin) + geom::vec(e->v.mins);
            const glm::vec3 hi     = geom::vec(e->v.origin) + geom::vec(e->v.maxs);
            const glm::vec3 at     = glm::clamp(origin, lo, hi);
            const float     points = damage - 0.5f * glm::distance(origin, at);
            if (points <= 0.f)
            {
                continue;
            }
            // Seen from the blast: a line to just inside its nearest point meets it (or nothing), not a wall.
            const glm::vec3 c = (lo + hi) * 0.5f;
            const glm::vec3 inside = at + (glm::distance(c, at) > 1e-3f ? glm::normalize(c - at) * 2.f : glm::vec3{0.f});
            const trace_t tr = worldtrace::serverLine(origin, inside, inflictor);
            if (tr.fraction < 1.f && !(tr.ent && inGroup(g, tr.ent)))
            {
                continue;
            }
            float& sum = hurtOf(g.pieces[i]);
            sum += points;
            const float need = threshold(e);
            if (sum >= need)
            {
                edict_t* by = PROG_TO_EDICT(inflictor->v.owner);
                state.pending.pushBack(
                    Pending{g.master, origin, sum / za::max(need, 1.f), Why::Blast, by != qcvm->edicts ? NUM_FOR_EDICT(by) : 0});
                Con_DPrintf("geomoddoors: door %d took %.0f of %.0f: comes off\n", g.pieces[i], sum, need);
                break;
            }
        }
    }
    // A broken door's pieces hit hard again break again (up to vr_geomod_door_levels breaks in all): Quake's radius
    // damage at the nearest point of its box, seen from the blast, past vr_geomod_door_bit_damage times its size over
    // 24 units (0.5x .. 2x). The small ones (not solid) don't. At most rebreakMost a blast (the hardest hit), none
    // while bitsMost stand (the debris fades: room again).
    scanBits();
    const za::SizeT first = state.breaks.size();
    for (const int num : state.bits)
    {
        if (static_cast<int>(state.bits.size()) >= bitsMost)
        {
            break;
        }
        edict_t*     e = EDICT_NUM(num);
        frac::Recipe r;
        // (a solid one, lying or in a hand: a carried one is SOLID_NOT while held)
        if (e->free || !isBit(e) || !bitSolid(e) || queuedBreak(num) || !frac::parse(PR_GetString(e->v.model), r) ||
            r.depth >= static_cast<int>(vr_geomod_door_levels.value))
        {
            continue;
        }
        const glm::vec3 lo = geom::vec(e->v.absmin), hi = geom::vec(e->v.absmax);
        const glm::vec3 at     = glm::clamp(origin, lo, hi);
        const float     points = damage - 0.5f * glm::distance(origin, at);
        if (points <= 0.f)
        {
            continue;
        }
        const glm::vec3 c      = geom::vec(e->v.origin);
        const glm::vec3 inside = at + (glm::distance(c, at) > 1e-3f ? glm::normalize(c - at) * 2.f : glm::vec3{0.f});
        const trace_t   tr     = worldtrace::serverLine(origin, inside, inflictor);
        if (tr.fraction < 1.f && tr.ent != e)
        {
            continue;
        }
        const glm::vec3 size = hi - lo;
        const float     need = static_cast<float>(vr_geomod_door_bit_damage.value) *
                               za::clamp(za::cbrt(size.x * size.y * size.z) / 24.f, 0.5f, 2.f);
        if (points >= need)
        {
            state.breaks.pushBack(Pending{num, origin, points / za::max(need, 1.f), Why::Blast, 0});
        }
    }
    // (the hardest hit first, the rest left whole)
    za::quickSort(state.breaks.begin() + first, state.breaks.end(), [](const Pending& x, const Pending& y) {
        return x.strength > y.strength;
    });
    if (state.breaks.size() - first > static_cast<za::SizeT>(rebreakMost))
    {
        state.breaks.resize(first + static_cast<za::SizeT>(rebreakMost));
    }
}

void betweenTicks()
{
    if (state.world == sv.worldmodel && state.pending.empty() && state.breaks.empty())
    {
        state.spare = true;
        warmStep();
    }
}

void serverFrame()
{
    const qmodel_t* world = sv.active ? sv.worldmodel : nullptr;
    if (!world)
    {
        state.pending.clear();
        return;
    }
    if (!vr_geomod_doors.value && state.pending.empty() && state.bits.empty() && state.scanned && state.world == world)
    {
        return;
    }
    const progs::ServerVm vm;
    syncMap();
    scanBits();
    if (vr_geomod_doors.value && geomod::enabled())
    {
        frameCheck();
    }
    const double t0     = Sys_DoubleTime();
    const bool   broken = !state.pending.empty() || !state.breaks.empty();
    while (!state.pending.empty())
    {
        const Pending p = state.pending[0];
        state.pending.erase(state.pending.begin());
        edict_t* by = p.activator > 0 && p.activator < qcvm->num_edicts ? EDICT_NUM(p.activator) : nullptr;
        (void)detach(p.master, p.from, p.strength, p.why, by && !by->free ? by : nullptr);
    }
    while (!state.breaks.empty())
    {
        const Pending p = state.breaks[0];
        state.breaks.erase(state.breaks.begin());
        rebreak(p);
    }
    if (!broken)
    {
        warmDoors();
        if (!za::exchange(state.spare, false))
        {
            warmStep(); // (not on a break's frame)
        }
    }
    if (broken)
    {
        state.stats.lastBreakMs  = static_cast<float>((Sys_DoubleTime() - t0) * 1000.0);
        state.stats.worstBreakMs = za::max(state.stats.worstBreakMs, state.stats.lastBreakMs);
        Con_DPrintf("geomoddoors: break %.2f ms\n", static_cast<double>(state.stats.lastBreakMs));
    }
    fadeBits();
    za::SizeT kept = 0;
    for (za::SizeT i = 0; i < state.ways.size(); i++)
    {
        if (static_cast<float>(qcvm->time) - state.ways[i].made <= wayOutTime)
        {
            state.ways[kept++] = state.ways[i];
        }
    }
    state.ways.resize(kept);
    if (!state.watched.empty())
    {
        // (on the ground, or still: a piece lying on another isn't FL_ONGROUND) for half a second
        bool still = true;
        for (const int num : state.watched)
        {
            const edict_t* b      = num < qcvm->num_edicts ? EDICT_NUM(num) : nullptr;
            const bool     ground = b && (static_cast<int>(b->v.flags) & FL_ONGROUND) != 0;
            still                 = still && (!b || b->free || ground || glm::length(geom::vec(b->v.velocity)) < 4.f);
        }
        state.stillSince = !still ? -1.0 : state.stillSince < 0.0 ? qcvm->time : state.stillSince;
        if (still && qcvm->time - state.stillSince >= 0.5)
        {
            state.stillSince = -1.0;
            Con_Printf("geomoddoors: bodies at rest (%d)\n", static_cast<int>(state.watched.size()));
            state.watched.clear();
        }
    }
}

void watch(bool on)
{
    state.watching = on;
    state.watched.clear();
}

bool isBody(const edict_t* ent)
{
    if (!ent)
    {
        return false;
    }
    const char* cn = PR_GetString(ent->v.classname);
    return !strcmp(cn, bodyClass) || !strcmp(cn, bitClass);
}

bool isBit(const edict_t* ent)
{
    return ent && !strcmp(PR_GetString(ent->v.classname), bitClass);
}

bool bitSolid(const edict_t* ent)
{
    // (.carry_rigid 2: the game's mark of a solid carried prop, kept while a hand has it; a game without it: its box)
    const int ofs = fields().carry_rigid;
    return isBit(ent) && (static_cast<int>(ent->v.solid) == SOLID_BBOX ||
                          (ofs >= 0 && fieldFloat(const_cast<edict_t*>(ent), ofs) >= 2.f));
}

bool bitLight(const edict_t* ent)
{
    // (set up for the hands, not a solid prop)
    const int ofs = fields().handtouch;
    return isBit(ent) && !bitSolid(ent) && ofs >= 0 && fieldInt(const_cast<edict_t*>(ent), ofs) != 0;
}

bool bitCosmetic(const edict_t* ent)
{
    return isBit(ent) && !bitSolid(ent) && !bitLight(ent);
}

float hollow()
{
    return za::clamp(static_cast<float>(vr_geomod_door_hollow.value), 0.01f, 4.f);
}

float weight()
{
    return za::clamp(vr_geomod_door_weight.value, 0.05f, 20.f);
}

float bitVolume(const edict_t* ent)
{
    if (!isBit(ent))
    {
        return 0.f;
    }
    const char* nm     = PR_GetString(ent->v.model);
    float       volume = -1.f;
    for (const Volume& v : state.volumes)
    {
        if (!strcmp(v.name, nm))
        {
            volume = v.volume;
            break;
        }
    }
    if (volume < 0.f)
    {
        frac::Recipe r;
        frac::Info   inf;
        Volume       v;
        volume = frac::parse(nm, r) && frac::info(r, inf) ? inf.volume : 0.f;
        q_strlcpy(v.name, nm, sizeof(v.name));
        v.volume = volume;
        state.volumes.pushBack(v);
    }
    return volume;
}

Keep keepOf(const edict_t* ent)
{
    Keep k;
    if (!isBit(ent))
    {
        return k;
    }
    k.size = za::cbrt(za::max(bitVolume(ent), 0.f));
    for (int i = 1; i <= svs.maxclients && i < qcvm->num_edicts; i++)
    {
        const edict_t* p = EDICT_NUM(i);
        if (svs.clients[i - 1].active && !p->free)
        {
            k.player = za::min(k.player, glm::distance(geom::vec(p->v.origin), geom::vec(ent->v.origin)));
        }
    }
    const int num = NUM_FOR_EDICT(const_cast<edict_t*>(ent));
    for (const Handled& h : state.handled)
    {
        k.held = h.num == num ? h.at : k.held;
    }
    k.exempt = carrier(const_cast<edict_t*>(ent)) != nullptr || (k.held >= 0.0 && qcvm->time - k.held < keepDropped);
    k.score  = k.size + keepNearSize * za::clamp(1.f - k.player / keepNear, 0.f, 1.f) +
               (k.held >= 0.0 ? keepTouched + static_cast<float>(k.held) : 0.f);
    return k;
}

float bitMass(const edict_t* ent)
{
    if (!isBit(ent))
    {
        return 0.f;
    }
    const float volume = bitVolume(ent);
    // The rule (doorgrab2): a quarter (vr_geomod_door_hollow: a door is a panel, not a solid block) of a wooden crate
    // of its volume, times its material's, never over vr_geomod_door_bit_kg_max (100 kg), times Door Debris Weight.
    char        tex[16];
    const float kg   = volume / (crateSide * crateSide * crateSide) * crateMass * hollow() *
                       (bodyTexture(ent, tex) ? textureDensity(tex) : unknownDensity);
    const float most = static_cast<float>(vr_geomod_door_bit_kg_max.value);
    return (most > 0.f ? za::min(kg, most) : kg) * weight();
}

float density(const edict_t* ent)
{
    char tex[16];
    return bodyDensity() * (bodyTexture(ent, tex) ? textureDensity(tex) : unknownDensity);
}

bool bodyTexture(const edict_t* ent, char (&out)[16])
{
    out[0] = '\0';
    if (!isBody(ent))
    {
        return false;
    }
    frac::Recipe r;
    const char*  model = PR_GetString(ent->v.model);
    const int    sub   = frac::parse(model, r) ? r.sub : (model[0] == '*' ? atoi(model + 1) : 0);
    return sub > 0 && frac::mainTextureOf(sub, out);
}

int leafOf(const edict_t* ent)
{
    frac::Recipe r;
    if (isBit(ent) && frac::parse(PR_GetString(ent->v.model), r))
    {
        return r.sub;
    }
    return ent ? static_cast<int>(ent->v.modelindex) : 0;
}

bool wayOut(int num, glm::vec3& lo, glm::vec3& hi)
{
    for (const WayOut& w : state.ways)
    {
        if (w.body == num && static_cast<float>(qcvm->time) - w.made <= wayOutTime)
        {
            lo = w.lo;
            hi = w.hi;
            return true;
        }
    }
    return false;
}

float bodyDensity()
{
    const float side = crateSide / units::metresToUnits(); // (m)
    return crateMass / (side * side * side) * hollow() * weight();
}

const Stats& stats()
{
    return state.stats;
}

namespace
{

// vr_geomoddoors [list | blow [master] | warm <model> | fill <n> | frame]: the doors and why each stays; one blown off
// (the one ahead of you, or by its master's number); the frame each has left.
QVR_DEBUG_CMD void doors_f()
{
    if (!sv.active)
    {
        Con_Printf("vr_geomoddoors: a game you host\n");
        return;
    }
    const progs::ServerVm vm;
    syncMap();
    const char*       what = Cmd_Argc() > 1 ? Cmd_Argv(1) : "list";
    za::Vector<Group> gs;
    groups(gs);
    if (!strcmp(what, "warm"))
    {
        // vr_geomoddoors warm <model>: door <model>'s group's first break's models made ahead now (its "ready" said)
        const char* model = Cmd_Argc() > 2 ? Cmd_Argv(2) : "";
        for (const Group& g : gs)
        {
            for (int i = 0; i < g.count; i++)
            {
                if (!strcmp(PR_GetString(EDICT_NUM(g.pieces[i])->v.model), model))
                {
                    warmGroup(g, modelsFree());
                    state.sayReady = true;
                }
            }
        }
        Con_Printf("geomoddoors: warm %s: %d models queued\n", model, static_cast<int>(state.warm.size()));
        state.sayReady = true; // (warmStep says it, at once if nothing was queued)
        return;
    }
    if (!strcmp(what, "fill"))
    {
        // vr_geomoddoors fill <n>: <n> more pieces' models made now, the doors' first breaks', then those pieces' and
        // so on (a long session of broken doors: Misc/quakevr/doormodels_test.sh)
        const int                first = modelCount(), most = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 0;
        za::Vector<frac::Recipe> all;
        for (const Group& g : gs)
        {
            for (int i = 0; g.stay == Stay::No && i < g.count; i++)
            {
                all.pushBack(leafOfDoor(EDICT_NUM(g.pieces[i])));
            }
        }
        bool refused = false;
        for (za::SizeT k = 0; k < all.size() && !refused; k++)
        {
            const frac::Recipe r = all[k];
            const int          n = r.sub <= 0 || r.depth >= frac::maxDepth - 1 ? 0 : frac::maxCount;
            for (int i = 0; i < n && !refused && modelCount() - first < most; i++)
            {
                const frac::Recipe c = frac::child(r, i, n);
                char               nm[MAX_QPATH];
                frac::Info         inf;
                if (frac::name(c, nm) && frac::info(c, inf))
                {
                    refused = bitModel(nm) <= 0;
                    all.pushBack(c);
                }
            }
        }
        Con_Printf("geomoddoors_fill: made=%d refused=%d precached=%d known=%d of %d\n",
                   modelCount() - first,
                   refused ? 1 : 0,
                   modelCount(),
                   Mod_KnownUsed(),
                   Mod_KnownMax());
        return;
    }
    if (!strcmp(what, "blow"))
    {
        edict_t* pl     = progs::placementPlayer(Cmd_LocalSeat());
        int      master = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 0;
        if (!master && pl)
        {
            // the group nearest the point 64 units ahead of the player's eyes
            vec3_t fwd, right, up;
            AngleVectors(pl->v.v_angle, fwd, right, up);
            const glm::vec3 eye  = geom::vec(pl->v.origin) + geom::vec(pl->v.view_ofs);
            const glm::vec3 at   = eye + geom::vec(fwd) * 64.f;
            float           best = 1e9f;
            for (const Group& g : gs)
            {
                const float d = glm::distance(glm::clamp(at, g.lo, g.hi), at);
                if (d < best)
                {
                    best   = d;
                    master = g.master;
                }
            }
        }
        const glm::vec3 from = pl ? geom::vec(pl->v.origin) : glm::vec3{0.f};
        const bool      ok   = detach(master, from, 1.f, Why::Command, pl);
        Con_Printf("geomoddoors: blow %d: %s\n", master, ok ? "off its hinges" : "stays (no such door, or it can't come off)");
        return;
    }
    for (const Group& g : gs)
    {
        int         samples = 0;
        const float gone    = frameGone(g, &samples);
        Con_Printf(
            "geomoddoors: door %d (%d pieces, %s, target \"%s\" name \"%s\") %.0f %.0f %.0f .. %.0f %.0f %.0f thin %c: "
            "%s; frame %d points, %.0f%% gone; blocked past lo %.0f%%, past hi %.0f%% (8 off)\n",
            g.master,
            g.count,
            PR_GetString(EDICT_NUM(g.master)->v.model),
            PR_GetString(EDICT_NUM(g.master)->v.target),
            PR_GetString(EDICT_NUM(g.master)->v.targetname),
            g.lo.x,
            g.lo.y,
            g.lo.z,
            g.hi.x,
            g.hi.y,
            g.hi.z,
            g.thin == 0 ? 'x' : 'y',
            stayName(g.stay),
            samples,
            gone * 100.f,
            blocked(g, -1.f, 8.f) * 100.f,
            blocked(g, 1.f, 8.f) * 100.f);
    }
    const Stats& s = state.stats;
    Con_Printf("geomoddoors: %d groups standing; off: %d blown, %d fell, %d fired, %d bodies\n",
               static_cast<int>(gs.size()),
               s.blown,
               s.fell,
               s.fired,
               s.bodies);
    // doorgrab5: the pieces lying about, and those whose Box3D body is awake (settled, they sleep: what they cost)
    int            bits = 0, awake = 0;
    const edict_t* pl = progs::placementPlayer(Cmd_LocalSeat());
    progs::forEachEdict(svs.maxclients + 1,
                        [&](edict_t* e)
    {
        if (e->free || strcmp(PR_GetString(e->v.classname), bitClass) != 0)
        {
            return;
        }
        bits++;
        if (!box3d::propAwake(NUM_FOR_EDICT(e)))
        {
            return;
        }
        if (awake++ < 8)
        {
            Con_Printf("geomoddoors: piece %d awake: %s, %.1f kg, %.2f units/s, at %.0f %.0f %.0f, %.0f units from the player%s\n",
                       NUM_FOR_EDICT(e),
                       bitSolid(e)   ? "solid"
                       : bitLight(e) ? "light"
                                     : "rubble",
                       static_cast<double>(bitMass(e)),
                       static_cast<double>(glm::length(geom::vec(e->v.velocity))),
                       static_cast<double>(e->v.origin[0]),
                       static_cast<double>(e->v.origin[1]),
                       static_cast<double>(e->v.origin[2]),
                       static_cast<double>(pl ? glm::distance(geom::vec(e->v.origin), geom::vec(pl->v.origin)) : 0.f),
                       (static_cast<int>(e->v.flags) & FL_ONGROUND) != 0 ? ", on the ground" : "");
        }
    });
    Con_Printf("geomoddoors: %d pieces, %d pieces awake\n", bits, awake);
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_geomoddoors", doors_f);
}

} // namespace qvr::geomoddoors
