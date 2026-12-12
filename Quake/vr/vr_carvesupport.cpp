// vr_carvesupport.cpp -- what a map mounts on its walls and stands on its floors goes with the solid a carve takes
// (vr_carvesupport.hpp).

#include "vr_carvesupport.hpp"

#include "q_types.h"
#include "q_limits.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "bspfile.h"
#include "protocol.h"
#include "progs.h"
#include "server.h"
#include "render.h"
#include "q_sound.h"
#include "client.h"
#include "gl_model.h"
#include "vr_audio.hpp"
#include "vr_carvedecor.hpp"
#include "vr_mem.hpp"
#include "vr_particles.hpp"
#include "vr_progs.hpp"
#include "vr_seat.hpp"
#include "vr_worldcells.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

#include <stdio.h>
#include <string.h>

namespace qvr::carvesupport
{
namespace
{

constexpr int   mostPoints = 4;
constexpr float wallReach  = 24.f;   // a wall torch's wall: the nearest solid sideways within this (id's hang 8-12 off)
constexpr int   wallWays   = 16;     // ... looked for this many ways round it
constexpr float footDrop   = 8.f;    // its stick's foot: this far under its origin (its flame's foot)
constexpr float floorReach = 64.f;   // what a flame stands on: the first solid under it within this
constexpr float depths[2]{1.f, 5.f}; // an item's points: this far past the first solid unit, into it
constexpr float sameSpot = 1.f;      // an entity, a sound, a light "at" an item: within this of its origin

struct Item
{
    glm::vec3 origin{0.f};
    bool      wall{false};
    glm::vec3 into{0.f}; // the way into its support
    glm::vec3 points[mostPoints]{};
    int       pointCount{0};
    glm::vec3 lo{0.f}, hi{0.f}; // the points' bounds
    bool      gone{false};
    bool      served{false}; // the server's game told it is gone
    bool      puff{false};   // it went in play (not a load's or a replica's boxes set at once): seat 0's smoke and hiss
    int       soundVolume{-1}; // its ambient sound's volume while silenced (-1: not silenced)
};

struct State
{
    const qmodel_t*  world{nullptr};
    za::U32          grid{0};     // cells::grid().made as the items were found (the same map started again: a new grid)
    bool             fresh{true}; // every item looked at first
    za::Vector<Item> items;
    za::U32          cellsSerial{0}; // cells::serial() at the last look
    za::U32          serial{1};      // counts the refreshes that changed an item
    za::U32          serverSeen{0};
    int              burning{-1}; // the fire spots that still burn, as the game last said (-1: not told yet)
    za::U32          clientSeen[seat::maxSeats]{};
    int              clientStatics[seat::maxSeats]{};
    cells::Taken     taken; // (refresh's scratch)
};
State             state;                                                               // seat-shared: the one world's
cells::Subscriber carveCells{"carve support", cells::KindBox | cells::KindBrush, 8.f}; // seat-shared: the world's

void drop()
{
    state = State{};
}
// (a new world, a client's fresh state: its static entities and sounds are new)
mem::Reset serverWorldReset{"carve support", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &drop}; // seat-shared: a registration
mem::Reset clientStateReset{"carve support", mem::ResetEvent::ClientState, mem::ResetPhase::State, &drop}; // seat-shared: a registration

[[nodiscard]] const qmodel_t* currentWorld()
{
    return sv.active && sv.worldmodel ? sv.worldmodel : cl.worldmodel;
}

[[nodiscard]] bool solidAsCompiled(const qmodel_t& w, const glm::vec3& p)
{
    vec3_t q{p.x, p.y, p.z};
    return Mod_PointInLeaf(q, const_cast<qmodel_t*>(&w))->contents == CONTENTS_SOLID;
}

// How far along `way` from `from` the compiled world's solid begins (whole units, 1..reach); -1: not within reach.
[[nodiscard]] float solidAlong(const qmodel_t& w, const glm::vec3& from, const glm::vec3& way, const float reach)
{
    for (float d = 1.f; d <= reach; d += 1.f)
    {
        if (solidAsCompiled(w, from + way * d))
        {
            return d;
        }
    }
    return -1.f;
}

// The item's points in the solid `way` of `from` (the compiled world's, `reach` off at most), if any.
void addPoints(const qmodel_t& w, Item& it, const glm::vec3& from, const glm::vec3& way, const float reach)
{
    const float d = solidAlong(w, from, way, reach);
    for (const float depth : depths)
    {
        const glm::vec3 p = from + way * (d + depth);
        if (d > 0.f && it.pointCount < mostPoints && solidAsCompiled(w, p))
        {
            it.lo                      = it.pointCount ? glm::min(it.lo, p) : p;
            it.hi                      = it.pointCount ? glm::max(it.hi, p) : p;
            it.points[it.pointCount++] = p;
        }
    }
}

// What the item at it.origin is mounted on, in the compiled world: a wall torch's wall (the nearest solid sideways;
// with none, what is under it), what a flame stands on.
void findSupport(const qmodel_t& w, Item& it)
{
    const glm::vec3 down{0.f, 0.f, -1.f};
    if (solidAsCompiled(w, it.origin))
    {
        return; // (inside the solid itself: nothing to say which way it is mounted)
    }
    if (it.wall)
    {
        float best = -1.f;
        for (int k = 0; k < wallWays; k++)
        {
            const float     a = glm::radians(360.f * static_cast<float>(k) / static_cast<float>(wallWays));
            const glm::vec3 way{glm::cos(a), glm::sin(a), 0.f};
            const float     d = solidAlong(w, it.origin, way, wallReach);
            if (d > 0.f && (best < 0.f || d < best))
            {
                best    = d;
                it.into = way;
            }
        }
        if (best > 0.f)
        {
            addPoints(w, it, it.origin, it.into, wallReach);
            addPoints(w, it, it.origin + down * footDrop, it.into, wallReach);
            return;
        }
    }
    it.wall = false;
    it.into = down;
    addPoints(w, it, it.origin, down, floorReach);
}

// The map's mounted lights with a model (its entity lump's: the same on a server and a remote client).
void findItems(const qmodel_t& w)
{
    const char* data = w.entities;
    while (data && (data = COM_Parse(data)) && com_token[0] == '{')
    {
        char      classname[64] = "", key[64];
        glm::vec3 origin{0.f};
        bool      hasOrigin = false;
        while ((data = COM_Parse(data)) && com_token[0] != '}')
        {
            q_strlcpy(key, com_token, sizeof(key));
            if (!(data = COM_Parse(data)))
            {
                break;
            }
            if (!strcmp(key, "classname"))
            {
                q_strlcpy(classname, com_token, sizeof(classname));
            }
            else if (!strcmp(key, "origin"))
            {
                hasOrigin = sscanf(com_token, "%f %f %f", &origin.x, &origin.y, &origin.z) == 3;
            }
        }
        const bool wall = !strncmp(classname, "light_torch", 11);
        if (hasOrigin && (wall || !strncmp(classname, "light_flame", 11)))
        {
            Item it;
            it.origin = origin;
            it.wall   = wall;
            findSupport(w, it);
            state.items.pushBack(it);
        }
    }
}

// The current world's items found (main thread); false: no world.
bool ensure()
{
    const qmodel_t* w = currentWorld();
    if (!w)
    {
        return false;
    }
    cells::ensureGrid();
    if (w != state.world || cells::grid().made != state.grid)
    {
        state       = State{};
        state.world = w;
        state.grid  = cells::grid().made;
        findItems(*w);
    }
    return true;
}

[[nodiscard]] bool atSpot(const float* a, const glm::vec3& b)
{
    return glm::distance(glm::vec3{a[0], a[1], a[2]}, b) < sameSpot;
}

// The static sounds at the item (a flame's crackle: QC's ambientsound) silenced, or given their volume back.
void quiet(Item& it, const bool on)
{
    if (on == (it.soundVolume >= 0))
    {
        return;
    }
    S_MixJoin();
    int was = -1;
    for (int c = MAX_DYNAMIC_CHANNELS + NUM_AMBIENTS; c < total_channels; c++)
    {
        channel_t& ch = snd_channels[c];
        if (ch.sfx && atSpot(ch.origin, it.origin))
        {
            was           = on ? ch.master_vol : was;
            ch.master_vol = on ? 0 : it.soundVolume;
        }
    }
    it.soundVolume = on ? was : -1;
}

// Seat `s`'s static entities at the items drawn or not as the items are; seat 0: the flames' sounds, and the smoke and
// hiss of each put out in play.
void applyClient(const int s, clientseat_t& net)
{
    for (Item& it : state.items)
    {
        bool flame = false;
        for (int i = 0; i < net.cstate.num_statics; i++)
        {
            entity_t& e = net.static_entities[i];
            if (e.model && atSpot(e.origin, it.origin))
            {
                e.alpha = it.gone ? static_cast<byte>(ENTALPHA_ZERO) : e.baseline.alpha;
                flame   = true;
            }
        }
        if (s != 0)
        {
            continue;
        }
        quiet(it, it.gone);
        if (it.puff && flame)
        {
            const glm::vec3 top = it.origin + glm::vec3{0.f, 0.f, 8.f};
            (void)particles::spawn(top, glm::vec3{0.f, 0.f, 20.f}, particles::Preset::Smoke, 6);
            audio::playAt(S_PrecacheSound("vr/torch_out.wav"), top, 0.8f, 1.f);
        }
        it.puff = false;
    }
}

} // namespace

int itemAt(const glm::dvec3& origin)
{
    if (!ensure())
    {
        return -1;
    }
    for (za::SizeT i = 0; i < state.items.size(); i++)
    {
        if (glm::distance(glm::vec3{origin}, state.items[i].origin) < sameSpot)
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool refresh()
{
    if (!ensure() || (!state.fresh && cells::serial() == state.cellsSerial))
    {
        return false;
    }
    state.cellsSerial = cells::serial();
    (void)cells::take(carveCells, state.taken);
    const bool all = state.fresh || state.taken.all;
    state.fresh    = false;
    bool changed   = false;
    int  looked    = 0;
    for (Item& it : state.items)
    {
        if (it.pointCount == 0 || !(all || state.taken.meets(it.lo, it.hi)))
        {
            continue;
        }
        looked++;
        bool gone = false;
        for (int k = 0; k < it.pointCount && !gone; k++)
        {
            gone = carvedecor::supportGone(it.points[k], it.into, 0.f);
        }
        if (gone != it.gone)
        {
            it.gone   = gone;
            it.served = false;
            it.puff   = gone && !all;
            changed   = true;
        }
    }
    cells::noteRebuilt(carveCells, looked);
    state.serial += changed ? 1 : 0;
    return changed;
}

bool gone(const int item)
{
    return item >= 0 && static_cast<za::SizeT>(item) < state.items.size() && state.items[static_cast<za::SizeT>(item)].gone;
}

void serverFrame()
{
    if (!sv.active || sv.state != ss_active)
    {
        return;
    }
    (void)refresh();
    if (state.serverSeen == state.serial)
    {
        return;
    }
    state.serverSeen = state.serial;
    const progs::ServerVm vm;
    const func_t          fn = progs::bindings().FireSupportGone;
    for (Item& it : state.items)
    {
        if (!it.gone || it.served || !fn)
        {
            continue;
        }
        it.served            = true;
        const int       self = pr_global_struct->self, other = pr_global_struct->other;
        const glm::vec3 away   = it.wall ? -it.into : glm::vec3{0.f};
        pr_global_struct->time = static_cast<float>(qcvm->time);
        pr_global_struct->self = EDICT_TO_PROG(qcvm->edicts);
        for (int k = 0; k < 3; k++)
        {
            G_VECTOR(OFS_PARM0)[k] = it.origin[k];
            G_VECTOR(OFS_PARM1)[k] = away[k];
        }
        PR_ExecuteProgram(fn);
        state.burning           = static_cast<int>(G_FLOAT(OFS_RETURN));
        pr_global_struct->self  = self;
        pr_global_struct->other = other;
    }
}

void clientFrame()
{
    (void)refresh();
    for (int s = 0; s < seat::maxSeats; s++)
    {
        if (!seat::plays(s))
        {
            continue;
        }
        clientseat_t& net = seat::netOf(seat::at(s));
        if (net.cstatic.state != ca_connected || net.cstatic.signon != SIGNONS || net.cstate.worldmodel != state.world ||
            (state.clientSeen[s] == state.serial && state.clientStatics[s] == net.cstate.num_statics))
        {
            continue;
        }
        state.clientSeen[s]    = state.serial;
        state.clientStatics[s] = net.cstate.num_statics;
        applyClient(s, net);
    }
}

int burningSpots()
{
    return state.burning;
}

int count()
{
    return ensure() ? static_cast<int>(state.items.size()) : 0;
}

bool view(const int item, ItemView& out)
{
    if (!ensure() || item < 0 || static_cast<za::SizeT>(item) >= state.items.size())
    {
        return false;
    }
    const Item& it = state.items[static_cast<za::SizeT>(item)];
    out            = ItemView{it.origin, it.into, it.points[0], it.wall, it.pointCount, it.gone};
    return true;
}

namespace
{

// vr_carve_support: the map's wall torches and standing flames, what each is mounted on, which lost it to a carve.
void support_f()
{
    if (!ensure())
    {
        Con_Printf("vr_carve_support: no map\n");
        return;
    }
    (void)refresh();
    int walls = 0, none = 0, out = 0;
    for (const Item& it : state.items)
    {
        walls += it.wall ? 1 : 0;
        none += it.pointCount ? 0 : 1;
        out += it.gone ? 1 : 0;
    }
    Con_Printf("vr_carve_support: %d items (%d on a wall, %d standing, %d with nothing solid near), %d lost their support\n",
               static_cast<int>(state.items.size()),
               walls,
               static_cast<int>(state.items.size()) - walls,
               none,
               out);
    if (const float* spots = progs::bindings().fireSpots; spots && sv.active)
    {
        Con_Printf("  the game's static flames (fire spots): %d, still burning: %d\n",
                   static_cast<int>(*spots),
                   state.burning < 0 ? static_cast<int>(*spots) : state.burning);
    }
    for (const Item& it : state.items)
    {
        if (it.gone || out == 0)
        {
            Con_Printf("  %s at %.0f %.0f %.0f: %d points, the first at %.0f %.0f %.0f%s\n",
                       it.wall ? "wall torch" : "flame",
                       it.origin.x,
                       it.origin.y,
                       it.origin.z,
                       it.pointCount,
                       it.points[0].x,
                       it.points[0].y,
                       it.points[0].z,
                       it.gone ? " -- gone" : "");
        }
    }
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_carve_support", support_f);
    registerTestCommands();
}

} // namespace qvr::carvesupport
