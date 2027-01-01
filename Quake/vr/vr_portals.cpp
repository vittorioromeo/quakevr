// vr_portals.cpp -- see vr_portals.hpp.

#include "vr_trace_hosted.hpp"
#include "vr_seat_observations.hpp"
#include "vr_portals.hpp"
#include "vr_edictindex.hpp"
#include <stdio.h>
#include "q_types.h"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vector_relational.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Vocabulary/Optional.hpp"
#include "vr_engine_server.hpp"
#include "vr_backend.hpp"
#include "vr_files.hpp"
#include "vr_gfx.hpp"
#include "vr_hands.hpp"
#include "vr_held.hpp"
#include "vr_mem_reset.hpp"
#include "vr_mem.hpp"
#include "vr_move.hpp"
#include "vr_progs.hpp"
#include "vr_trace_server.hpp"
#include "vr_protocol.hpp"
#include "vr_server.hpp"
#include "vr_stereo.hpp"
#include "vr_testkit.hpp"
#include "vr_geom.hpp"
#include "vr_portals_internal.hpp"
#include "vr_teleport_aim.hpp"

#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Tan.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_progs.h"
#include "vr_api_content.h"
#include "vr_api_render.h"


extern "C" void SV_AddToFatPVS(vec3_t org, mnode_t* node, qmodel_t* worldmodel); // sv_main.c


namespace qvr::portals
{
using namespace detail;

namespace detail
{

// The whole feature (vr_teleporters). With it off nothing here runs: no gate is ever built, none is looked through, no
// view is drawn through one, nothing is carried or traced through one, and Quake's trigger_teleport is what moves the
// player - exactly as before the feature existed. Every entry point below asks this first; update() forgets the gates
// built so far, so nothing else has anything to act on. Flipping it takes effect at once, no map reload.
[[nodiscard]] bool triggerActive(const edict_t* trig);


mem::Scratch<PortalScratch> scratch{"portal PVS"};

mem::Cache<ServerGates> gateWorld{"portal geometry", mem::Never};

[[nodiscard]] float surfaceArea(const qmodel_t* m, const msurface_t* s)
{
    glm::vec3 first{0.f}, prev{0.f}, sum{0.f};
    for (int k = 0; k < s->numedges; k++)
    {
        const int       e = m->surfedges[s->firstedge + k];
        const glm::vec3 p = vec(m->vertexes[e >= 0 ? m->edges[e].v[0] : m->edges[-e].v[1]].position);
        if (k == 0)
        {
            first = p;
        }
        else if (k >= 2)
        {
            sum += glm::cross(prev - first, p - first);
        }
        prev = p;
    }
    return 0.5f * glm::length(sum);
}

[[nodiscard]] bool solidAt(qmodel_t* m, const glm::vec3& p)
{
    vec3_t q{p.x, p.y, p.z};
    return Mod_PointInLeaf(q, m)->contents == CONTENTS_SOLID;
}

// Where a side leads: the turn and the points carried onto each other (vr_portals.hpp), and the leaf in front of it.
void finish(Side& sd, qmodel_t* m, glm::vec3 dest, float destYaw)
{
    // The destination's point is a player's origin there, 27 units over its marker (info_teleport_destination): one
    // stands on the floor under it (a teleported player falls onto it), so that is where the gate leads.
    {
        vec3_t        start{dest.x, dest.y, dest.z}, end{dest.x, dest.y, dest.z - 96.f};
        vec3_t        mins{-16.f, -16.f, -24.f}, maxs{16.f, 16.f, 32.f};
        const trace_t tr = SV_Move(start, mins, maxs, end, MOVE_NOMONSTERS, nullptr);
        if (!tr.startsolid && tr.fraction < 1.f)
        {
            dest.z = tr.endpos[2];
        }
    }
    sd.dest                 = dest;
    const glm::vec3 c       = (sd.mins + sd.maxs) * 0.5f;
    const glm::vec3 onPlane = c - sd.normal * (glm::dot(sd.normal, c) - sd.dist);
    if (za::fabs(sd.normal.z) < 0.7f)
    {
        // a wall's gate: walking into it is walking along the destination's yaw, its foot plus a standing origin's
        // height the destination's point
        const glm::vec2 into = glm::normalize(-glm::vec2{sd.normal});
        sd.yaw               = destYaw - glm::degrees(za::atan2(into.y, into.x));
        sd.from              = glm::vec3{onPlane.x, onPlane.y, sd.mins.z + kStand};
        sd.to                = dest;
    }
    else
    {
        // a floor's gate: seen from over the destination's point (under its ceiling, at most 96 units); a ceiling's:
        // from its floor
        sd.yaw  = destYaw;
        sd.from = onPlane;
        if (sd.normal.z > 0.f)
        {
            float clear = 8.f;
            while (clear < 96.f && !solidAt(m, dest + glm::vec3{0.f, 0.f, clear + 8.f}))
            {
                clear += 8.f;
            }
            sd.to = dest + glm::vec3{0.f, 0.f, za::max(clear - 8.f, 8.f)};
        }
        else
        {
            sd.to = dest - glm::vec3{0.f, 0.f, kStand - 2.f};
        }
    }
    sd.turn = turnAboutZ(sd.yaw);

    sd.leaf = -1;
    for (const float out : {8.f, 24.f})
    {
        vec3_t         q{c.x + sd.normal.x * out, c.y + sd.normal.y * out, c.z + sd.normal.z * out};
        const mleaf_t* leaf = Mod_PointInLeaf(q, m);
        if (leaf && leaf->contents != CONTENTS_SOLID)
        {
            sd.leaf = static_cast<int>(leaf - m->leafs) - 1;
            break;
        }
    }
}

// A gate whose destination stands in front of another gate of its size, facing the way one walks out (a two-way pair, as
// vrteleporters' and most custom maps' are: the destination marker stands clear of that gate's trigger, 48 units out, for
// Quake's teleport of monsters): the crossing comes out of that gate's face, not out of the open air in front of it. Else
// the player popped out 48 units past the gate he seemed to walk out of, the view through showed the room from there,
// and the exit plane (reverseSide) stood in the middle of the room: a prop or a held object straddling it there was cut
// and drawn again back at the entrance, and Box3D dropped its contacts behind that plane (archive/ROUND21.md, "Teleporters: exits
// on their gates"). `to` is moved so that the carried aperture is that gate's (its middle onto that gate's middle: a
// sill's height too, which the destination marker on the floor left out).
// A side's aperture's two extents in its plane (a wall's: its width along the wall and its height; a floor's: its sides,
// the shorter first), from its box (a slanted wall's face spans its box corner to corner).
[[nodiscard]] glm::vec2 apertureExtents(const Side& sd)
{
    const glm::vec3 size = sd.maxs - sd.mins;
    if (za::fabs(sd.normal.z) < 0.7f)
    {
        const glm::vec3 along = glm::normalize(glm::cross(sd.normal, glm::vec3{0.f, 0.f, 1.f}));
        return {za::fabs(size.x * along.x) + za::fabs(size.y * along.y), size.z};
    }
    return {za::min(size.x, size.y), za::max(size.x, size.y)};
}

void pairExits()
{
    if (vr_teleporter_pair_exits.value <= 0.f)
    {
        return;
    }
    for (za::SizeT i = 0; i < gateWorld.geometry.sides.size(); i++)
    {
        Side&           sd       = gateWorld.geometry.sides[i];
        const Side      exit     = reverseSide(sd);
        const glm::vec3 exitMid  = (exit.mins + exit.maxs) * 0.5f;
        const glm::vec2 exitSize = apertureExtents(sd);
        float           best     = 1e9f;
        glm::vec3       shift{0.f};
        for (za::SizeT j = 0; j < gateWorld.geometry.sides.size(); j++)
        {
            const Side& o = gateWorld.geometry.sides[j];
            if (j == i || glm::dot(o.normal, exit.normal) < 0.999f)
            {
                continue;
            }
            const float     out    = glm::dot(o.normal, exitMid) - o.dist; // how far out of that gate's face it lands
            const glm::vec3 mid    = (o.mins + o.maxs) * 0.5f;
            const glm::vec3 across = (mid - exitMid) + o.normal * out; // the miss along the face
            if (out < -1.f || out > 128.f ||
                glm::any(glm::greaterThan(glm::abs(apertureExtents(o) - exitSize), glm::vec2{4.f})) ||
                glm::length(across) > 64.f || glm::length(across) + 0.01f * out >= best)
            {
                continue;
            }
            best = glm::length(across) + 0.01f * out; // (the gate it lands on the middle of: a row of gates of one size)
            shift   = mid - exitMid;
            sd.pair = static_cast<int>(j);
        }
        sd.paired = best < 1e9f;
        if (sd.paired && glm::length(shift) > 0.01f)
        {
            sd.to += shift;
            Con_DPrintf("VR portals: side %d comes out of its pair's face (moved %.1f %.1f %.1f)\n",
                        static_cast<int>(i),
                        shift.x,
                        shift.y,
                        shift.z);
        }
    }
}

namespace
{
struct Destination
{
    int    num{};
    int    target{};
    int    count{};
    double missedAt{-1.0};
};
struct Destinations
{
    za::Vector<Destination> byTrigger;
};
mem::Cache<Destinations> exits{"teleport destinations", mem::MapChange}; // seat-shared: server VM
} // namespace

// The map's gates: each trigger_teleport's teleport faces, by plane, and its destination (the server's entities).
// Where a trigger_teleport leads: its info_teleport_destination, the way it faces an arrival. Null: no target, or none there.
[[nodiscard]] const edict_t* destinationOf(int triggerNum, float& yaw)
{
    const edict_t* trigger = EDICT_NUM(triggerNum);
    // A hit caches only the edict number. Moving exits need their current transform,
    // and a freed or retargeted destination must be looked up again.
    const char* target = PR_GetString(trigger->v.target);
    if (!target[0])
        return nullptr;
    const auto index = static_cast<za::SizeT>(triggerNum);
    if (index >= exits.byTrigger.size())
        exits.byTrigger.resize(index + 1);
    Destination& entry = exits.byTrigger[index];
    int&         num   = entry.num;
    // Multiple aim samples can share a miss. Retry next tick, and immediately
    // when the trigger changes target or the VM grows its edict range.
    const auto& vm    = *qcvm;
    const int   count = vm.num_edicts;
    if (!num && entry.missedAt == vm.time && entry.target == trigger->v.target && entry.count == count)
        return nullptr;

    const auto matches = [target](int i)
    {
        const edict_t* t = EDICT_NUM(i);
        return !t->free && !ZA_STRCMP(PR_GetString(t->v.targetname), target);
    };
    if (!num || num >= count || !matches(num))
    {
        num = 1;
        while (num < count && !matches(num))
            ++num;
        if (num == count)
        {
            entry = {0, trigger->v.target, count, vm.time};
            return nullptr;
        }
    }
    edict_t*      t      = EDICT_NUM(num);
    const int     field  = ED_FindFieldOffset("mangle");
    const eval_t* mangle = field >= 0 ? GetEdictFieldValue(t, field) : nullptr;
    yaw                  = mangle ? mangle->vector[1] : t->v.angles[1];
    return t;
}

void build()
{
    gateWorld.geometry.sides.clear();
    gateWorld.geometry.exits.clear();
    gateWorld.builtFor        = sv.worldmodel;
    gateWorld.builtGeneration = mem::serverWorldGeneration();
    gateWorld.builtPairExits  = vr_teleporter_pair_exits.value;
    gateWorld.builds          = gateWorld.builds + 1 ? gateWorld.builds + 1 : 1; // (never 0: gatesStamp's "no gates")
    qmodel_t* m               = sv.worldmodel;
    if (!m)
    {
        return;
    }
    progs::ServerVm serverVm;
    for (int i = 0; (i = edictindex::nextClassname(i, "trigger_teleport")) != 0;)
    {
        edict_t*             e       = EDICT_NUM(i);
        float                destYaw = 0.f;
        const edict_t* const d       = destinationOf(i, destYaw);
        // A destination that moves (end's misc_teleporttrain, the spiked ball one rides into Shub-Niggurath to telefrag
        // her) is no gate: its point is the train's at build time (the map's load, or a save's), so the walk carried
        // the player there and the view showed it, and a ball inside Shub left no room to walk out. Quake's teleport
        // takes him, reading where the train is as he touches the trigger.
        if (!d || d->v.movetype != static_cast<float>(MOVETYPE_NONE) || d->v.velocity[0] != 0.f ||
            d->v.velocity[1] != 0.f || d->v.velocity[2] != 0.f)
        {
            continue;
        }
        const glm::vec3 lo = vec(e->v.absmin) - kReach, hi = vec(e->v.absmax) + kReach;

        const za::SizeT first = gateWorld.geometry.sides.size();
        for (int k = 0; k < m->nummodelsurfaces; k++)
        {
            const msurface_t* s = &m->surfaces[m->firstmodelsurface + k];
            const texture_t*  t = s->texinfo ? m->textures[s->texinfo->texnum] : nullptr;
            if (!t || t->type != TEXTYPE_TELE || s->mins[0] > hi.x || s->mins[1] > hi.y || s->mins[2] > hi.z ||
                s->maxs[0] < lo.x || s->maxs[1] < lo.y || s->maxs[2] < lo.z)
            {
                continue;
            }
            const float     sign = (s->flags & SURF_PLANEBACK) ? -1.f : 1.f;
            const glm::vec3 n    = vec(s->plane->normal) * sign;
            const float     dist = s->plane->dist * sign;
            // only the sides the trigger reaches out in front of (a sheet's two sides can lead to two places, each
            // its own trigger's)
            float front = -1e9f;
            for (int c = 0; c < 8; c++)
            {
                const glm::vec3 corner{(c & 1) ? e->v.absmax[0] : e->v.absmin[0],
                                       (c & 2) ? e->v.absmax[1] : e->v.absmin[1],
                                       (c & 4) ? e->v.absmax[2] : e->v.absmin[2]};
                front = za::max(front, glm::dot(n, corner) - dist);
            }
            if (front < 0.5f)
            {
                continue;
            }
            Side* sd = nullptr;
            for (za::SizeT q = first; q < gateWorld.geometry.sides.size() && !sd; q++)
            {
                if (glm::dot(gateWorld.geometry.sides[q].normal, n) > 0.999f &&
                    za::fabs(gateWorld.geometry.sides[q].dist - dist) < 0.5f)
                {
                    sd = &gateWorld.geometry.sides[q];
                }
            }
            if (!sd)
            {
                gateWorld.geometry.sides.pushBack(Side{});
                sd               = &gateWorld.geometry.sides.back();
                sd->normal       = n;
                sd->dist         = dist;
                sd->trigger      = i;
                sd->sourceTarget = e->v.target;
                sd->mins         = vec(s->mins);
                sd->maxs         = vec(s->maxs);
            }
            sd->mins = glm::min(sd->mins, vec(s->mins));
            sd->maxs = glm::max(sd->maxs, vec(s->maxs));
            sd->area += surfaceArea(m, s);
        }
        // A gate's brush is a liquid's: its faces are drawn from inside it too, their fronts in it. Only the faces
        // looking out into the open are sides.
        for (za::SizeT q = first; q < gateWorld.geometry.sides.size();)
        {
            const Side&     sd = gateWorld.geometry.sides[q];
            const glm::vec3 c  = (sd.mins + sd.maxs) * 0.5f + sd.normal * 2.f;
            vec3_t          out{c.x, c.y, c.z};
            if (Mod_PointInLeaf(out, m)->contents != CONTENTS_EMPTY)
            {
                gateWorld.geometry.sides[q] = gateWorld.geometry.sides.back();
                gateWorld.geometry.sides.popBack();
                continue;
            }
            finish(gateWorld.geometry.sides[q], m, vec(d->v.origin), destYaw);
            q++;
        }
    }
    pairExits();
    gateWorld.geometry.exits.reserve(gateWorld.geometry.sides.size());
    for (const Side& sd : gateWorld.geometry.sides)
    {
        gateWorld.geometry.exits.pushBack(reverseSide(sd)); // (each made in full: `exits` still shorter than `sides`)
    }
    Con_DPrintf("VR portals: %d teleporter sides\n", static_cast<int>(gateWorld.geometry.sides.size()));
}

[[nodiscard]] bool current()
{
    if (gateWorld.builtFor != sv.worldmodel || gateWorld.builtGeneration != mem::serverWorldGeneration() ||
        gateWorld.builtPairExits != vr_teleporter_pair_exits.value)
    {
        return false;
    }
    if (vr_campaign.value >= 3.f && vr_campaign.value <= 5.f)
    {
        // Use the server VM directly: current() also runs from the client's render path.
        // Checking only cached gates avoids a full entity scan in every movement/trace call.
        for (const Side& side : gateWorld.geometry.sides)
        {
            if (side.trigger <= 0 || side.trigger >= sv.qcvm.num_edicts)
            {
                return false;
            }
            const auto* trigger = reinterpret_cast<const edict_t*>(
                reinterpret_cast<const byte*>(sv.qcvm.edicts) + side.trigger * sv.qcvm.edict_size);
            if (trigger->free || trigger->v.target != side.sourceTarget)
            {
                return false;
            }
        }
    }
    return true;
}

void forgetGates()
{
    gateWorld.geometry.sides.clear(); // (the feature off: the gates are forgotten, and stay so until it is turned on again)
    gateWorld.geometry.exits.clear();
    gateWorld.builtFor        = nullptr;
    gateWorld.builtGeneration = -1;
}
bool hostedMap(const qmodel_t* world)
{
    return sv.active && sv.state == ss_active && world && world == sv.worldmodel;
}
// The teleporters no gate carries a player through (no faces found, a moving destination, vr_portals_walk 0): a
// teleport's aim into one (vr_teleport_aim.hpp).
void plainTeleporters(za::Vector<teleport::PlainTeleporter>& out)
{
    const progs::ServerVm vm;
    const bool            walks = walkOn();
    if (walks && !current())
    {
        build();
    }
    // build() appends each trigger's sides together in edict order. Walk both
    // lists once, even on maps with several faces per gate.
    const auto& sides = gateWorld.geometry.sides;
    za::SizeT   side  = 0;
    for (int i = 0; (i = edictindex::nextClassname(i, "trigger_teleport")) != 0;)
    {
        if (walks)
        {
            while (side < sides.size() && sides[side].trigger < i)
                ++side;
            if (side < sides.size() && sides[side].trigger == i)
                continue;
        }
        const edict_t* e = EDICT_NUM(i);
        if (!triggerActive(e))
            continue;
        float yaw = 0.f;
        if (const edict_t* d = destinationOf(i, yaw))
            out.pushBack({vec(e->v.absmin), vec(e->v.absmax), vec(d->v.origin), yaw});
    }
}
// One VM scope per root view, independent of model count and recursive draws.
void refreshModelGates()
{
    const progs::ServerVm vm;
    for (Side& side : gateWorld.geometry.sides)
    {
        const auto* e      = progs::edictAt(side.trigger);
        side.openForModels = e && !(static_cast<int>(e->v.spawnflags) & 1) && triggerActive(e);
    }
}
bool prepareView(const qmodel_t* world, bool refresh)
{
    if (!hostedMap(world))
        return false;
    if (!current())
        build();
    if (refresh)
        refreshModelGates();
    return true;
}

bool prepareWalk(bool ensure)
{
    if (!walkOn())
        return false;
    if (!current())
    {
        if (!ensure)
            return false;
        build();
    }
    return true;
}
bool openGate(const Side& side, bool playerOnly)
{
    const auto* e = progs::edictAt(side.trigger);
    if (!e || (playerOnly && (static_cast<int>(e->v.spawnflags) & 1)))
        return false;
    progs::ServerVm vm;
    return triggerActive(e);
}
} // namespace detail
} // namespace qvr::portals
// SV_WriteEntitiesToClient, the client's PVS made: the PVS round the destinations of the gates in it (in front of
// them, near the client) added, so that what is there is sent and seen through them.
using namespace qvr;
extern "C" void VR_PortalAddPVS(byte* pvs, const float org[3])
{
    if (!portals::enabled() || vr_portals.value <= 0.f || !sv.worldmodel || sv.state != ss_active)
    {
        return;
    }
    if (!portals::current())
    {
        portals::build();
    }
    const glm::vec3 o = portals::vec(org);
    // Test only the original source visibility: adding destination rows must not
    // recursively make more entrances eligible. Rendering ranks gates per camera,
    // so a fixed first-eight server budget could omit entities in a rendered gate.
    auto& sourcePvs = portals::scratch.sourcePvs;
    sourcePvs.resize((sv.worldmodel->numleafs + 7) >> 3);
    ZA_MEMCPY(sourcePvs.data(), pvs, sourcePvs.size());
    auto& added = portals::scratch.added;
    added.clear();
    const auto add = [&added = added](const glm::vec3& p)
    {
        for (const glm::vec3& done : added)
        {
            if (done == p)
            {
                return;
            }
        }
        added.pushBack(p);
        vec3_t d{p.x, p.y, p.z};
        SV_AddToFatPVS(d, sv.worldmodel->nodes, sv.worldmodel);
    };
    // Whether `o` is within kStraddle of a side's plane, over its opening.
    const auto straddles = [&o](const portals::Side& sd)
    {
        const float d = glm::dot(sd.normal, o) - sd.dist;
        return za::fabs(d) < portals::kStraddle && portals::onGate(sd, o - sd.normal * d, portals::kStraddle);
    };
    auto& seen = portals::scratch.seen;
    seen.clear();
    for (const portals::Side& sd : portals::gateWorld.geometry.sides)
    {
        // A body straddling a gate: the eye may be drawn from the other room before or after the server carries the
        // body (see kStraddle), so both rooms are sent then.
        if (straddles(sd))
        {
            add(sd.dest);
        }
        else if (glm::dot(sd.normal, o) - sd.dist >= 0.f && portals::inPvs(sourcePvs.data(), sd.leaf) &&
                 glm::distance(portals::nearestPoint(sd, o), o) <= portals::kRange)
        {
            add(sd.dest);
            seen.pushBack(static_cast<int>(&sd - portals::gateWorld.geometry.sides.data()));
        }
        // (Only an exit that is a gate's face: an eye is drawn from the entrance through no other, eyeThrough.)
        if (sd.paired && glm::distance(sd.to, o) < portals::kRange && straddles(portals::reverseSide(sd)))
        {
            const glm::vec3 c = (sd.mins + sd.maxs) * 0.5f;
            add(c - sd.normal * (glm::dot(sd.normal, c) - sd.dist) + sd.normal * 8.f); // just in front of the entry
        }
    }
    // Views within views (vr_portals_recursion): the rooms of the gates seen from a destination sent (in its PVS, in
    // front of them, beyond its exit, near), a gate deeper each round, at most 16 rooms in all.
    auto& next   = portals::scratch.nextSeen;
    auto& hopPvs = portals::scratch.hopPvs;
    for (int hop = 1; hop < portals::maxDepth() && !seen.empty() && added.size() < 16; hop++)
    {
        next.clear();
        for (const int s : seen)
        {
            const portals::Side& from = portals::gateWorld.geometry.sides[static_cast<za::SizeT>(s)];
            const glm::vec3      p    = from.to + from.turn * -from.normal * 8.f;
            vec3_t               q{p.x, p.y, p.z};
            mleaf_t*             leaf = Mod_PointInLeaf(q, sv.worldmodel);
            if (!leaf || leaf->contents == CONTENTS_SOLID)
            {
                continue;
            }
            hopPvs.resize((sv.worldmodel->numleafs + 7) >> 3);
            ZA_MEMCPY(hopPvs.data(), Mod_LeafPVS(leaf, sv.worldmodel), hopPvs.size()); // (SV_AddToFatPVS reuses its row)
            const glm::vec3 n = from.turn * from.normal;
            for (const portals::Side& sd : portals::gateWorld.geometry.sides)
            {
                bool beyond = false;
                for (int c = 0; c < 8 && !beyond; c++)
                {
                    const glm::vec3 corner{(c & 1) ? sd.maxs.x : sd.mins.x,
                                           (c & 2) ? sd.maxs.y : sd.mins.y,
                                           (c & 4) ? sd.maxs.z : sd.mins.z};
                    beyond = glm::dot(n, corner) < glm::dot(n, from.to) - 1.f;
                }
                if (beyond && glm::dot(sd.normal, from.to) - sd.dist >= 0.f && portals::inPvs(hopPvs.data(), sd.leaf) &&
                    glm::distance(portals::nearestPoint(sd, from.to), from.to) <= portals::kRange && added.size() < 16)
                {
                    add(sd.dest);
                    next.pushBack(static_cast<int>(&sd - portals::gateWorld.geometry.sides.data()));
                }
            }
        }
        seen.swap(next);
    }
}

// ----------------------------------------------------------------------------
// Walking and shooting through (vr_portals_walk): the server carries a player through a teleporter as the torso enters
// its plane, and what flies (missiles, grenades, gibs) as its path crosses it, by the side's own mapping: where it is,
// how it moves and where it looks are kept, turned and shifted as the view through the gate shows them, so the view
// does not jump. QuakeC's teleport_touch leaves players to it (portal_handles), including at a frame or sill;
// what the teleport does besides moving him is
// QuakeC's (VR_Portal_Crossed: the trigger's targets, what the hands carry). Monsters too at paired gates
// (vr_portals_monsters: VR_PortalMonsterCross), else Quake's teleport.


namespace qvr::portals
{
}


namespace qvr::portals
{

// vr_portals_info (Debug > Teleporters): the gates built for this map, and where the local player's body is against
// each of them - his box, his torso's middle plane, its distance from the gate's plane, whether it is over the aperture
// and how near his box can bring it. For checking a crossing by hand, and for finding a gate's geometry in a map.
void infoBody()
{
    Con_Printf("VR portals: %d sides (vr_teleporters %g, vr_portals %g, vr_portals_walk %g)\n",
               static_cast<int>(gateWorld.geometry.sides.size()),
               vr_teleporters.value,
               vr_portals.value,
               vr_portals_walk.value);
    for (int i = 0; i < static_cast<int>(gateWorld.geometry.sides.size()); i++)
    {
        const Side&    sd   = gateWorld.geometry.sides[static_cast<za::SizeT>(i)];
        const edict_t* trig = EDICT_NUM(sd.trigger);
        Con_Printf("  side %d: trigger %d plane (%.2f %.2f %.2f) %g\n",
                   i,
                   sd.trigger,
                   sd.normal.x,
                   sd.normal.y,
                   sd.normal.z,
                   sd.dist);
        Con_Printf("      target \"%s\" cached destination (%.0f %.0f %.0f)\n",
                   PR_GetString(trig->v.target),
                   sd.dest.x,
                   sd.dest.y,
                   sd.dest.z);
        Con_Printf(
            "      aperture (%.0f %.0f %.0f)-(%.0f %.0f %.0f) area %.0f  trigger brush (%.0f %.0f %.0f)-(%.0f "
            "%.0f %.0f)\n",
            sd.mins.x,
            sd.mins.y,
            sd.mins.z,
            sd.maxs.x,
            sd.maxs.y,
            sd.maxs.z,
            sd.area,
            trig->v.absmin[0],
            trig->v.absmin[1],
            trig->v.absmin[2],
            trig->v.absmax[0],
            trig->v.absmax[1],
            trig->v.absmax[2]);
        Con_Printf("      from (%.0f %.0f %.0f) to (%.0f %.0f %.0f) yaw %.1f, %s\n",
                   sd.from.x,
                   sd.from.y,
                   sd.from.z,
                   sd.to.x,
                   sd.to.y,
                   sd.to.z,
                   sd.yaw,
                   sd.paired ? "paired (out of another gate's face)" : "unpaired");
    }
    auto* ent = progs::loopbackPlayer(Cmd_LocalSeat());
    if (!ent)
        return;
    const glm::vec3 origin = vec(ent->v.origin), torso = torsoOf(ent), head = headOf(ent);
    Con_Printf("  player at (%.0f %.0f %.0f) box (%.0f %.0f %.0f)-(%.0f %.0f %.0f)\n",
               origin.x,
               origin.y,
               origin.z,
               origin.x + ent->v.mins[0],
               origin.y + ent->v.mins[1],
               origin.z + ent->v.mins[2],
               origin.x + ent->v.maxs[0],
               origin.y + ent->v.maxs[1],
               origin.z + ent->v.maxs[2]);
    Con_Printf("      torso (%.0f %.0f %.0f) head (%.0f %.0f %.0f)\n", torso.x, torso.y, torso.z, head.x, head.y, head.z);
    for (const Side& sd : gateWorld.geometry.sides)
    {
        const float dt = glm::dot(sd.normal, torso) - sd.dist, dh = glm::dot(sd.normal, head) - sd.dist;
        if (za::fabs(dt) > kCross * 4.f)
        {
            continue;
        }
        Con_Printf("      side %d: torso %s %g (head %g), over the aperture %d, his box reaches %g -> %s\n",
                   static_cast<int>(&sd - gateWorld.geometry.sides.data()),
                   dt >= 0.f ? "in front of" : "past",
                   dt,
                   dh,
                   onGate(sd, torso - sd.normal * dt, kAperture) ? 1 : 0,
                   reachOf(ent, sd, origin, dt),
                   engineCarries(sd.trigger) ? "physical crossing only" : "Quake's teleport");
    }
}

void info_f()
{
    if (!sv.worldmodel)
    {
        Con_Printf("VR portals: no server world.\n");
        return;
    }
    if (!enabled())
    {
        Con_Printf(
            "VR portals: off (vr_teleporters 0): no gates built, nothing goes through one, Quake's plain teleporters.\n");
        return;
    }
    if (!current())
    {
        build();
    }
    progs::ServerVm serverVm; // (the console's qcvm is not the server's: the sides name the server's edicts)
    infoBody();
}

void pullTest_f()
{
    if (!sv.active || svs.maxclients < 1)
    {
        return;
    }
    progs::ServerVm serverVm;
    if (!current())
    {
        build();
    }
    edict_t* player = progs::loopbackPlayer(Cmd_LocalSeat());
    if (!player)
        return;
    const glm::vec3 origin  = vec(player->v.origin);
    const Side*     nearest = nullptr;
    float           best    = 1e30f;
    for (const Side& side : gateWorld.geometry.sides)
    {
        const float distance = glm::distance(origin, side.from);
        if (glm::dot(side.normal, origin) > side.dist && distance < best)
        {
            nearest = &side;
            best    = distance;
        }
    }
    if (nearest)
    {
        const glm::vec3 point = carried(*nearest, nearest->from - nearest->normal * 64.f);
        const func_t    fn    = progs::findFunction("VR_Forcegrab_PortalTest");
        if (fn)
        {
            pr_global_struct->self = EDICT_TO_PROG(player);
            pr_global_struct->time = qcvm->time;
            setVec(G_VECTOR(OFS_PARM0), point);
            PR_ExecuteProgram(fn);
        }
    }
}

void stuck_f();
void walkTest_f();
void monsterCheck_f();    // vr_monster_check (vr_portals_gates.cpp)
void monsterStick_f();    // vr_portals_monster_stick (vr_portals_gates.cpp)
void monsterStepTest_f(); // vr_portals_monster_steptest (vr_portals_gates.cpp)
void rebuild_f()
{
    if (sv.active)
    {
        build();
    }
}
void registerCommands()
{
    attachSource(
        {&gateWorld.geometry, prepareView, prepareWalk, forgetGates, openGate, reportReach, hostedPull, plainTeleporters});
    registerSubscriber();
    Cmd_AddCommand("vr_portals_rebuild", rebuild_f);
    Cmd_AddCommand("vr_portals_turned_test", turnedTest_f);
    Cmd_AddCommand("vr_portals_info", info_f);
    Cmd_AddCommand("vr_portals_pulltest", pullTest_f);
    Cmd_AddCommand("vr_portals_stuck", stuck_f);
    Cmd_AddCommand("vr_portals_walktest", walkTest_f);
    Cmd_AddCommand("vr_monster_check", monsterCheck_f);
    Cmd_AddCommand("vr_portals_monster_stick", monsterStick_f);
    Cmd_AddCommand("vr_portals_monster_steptest", monsterStepTest_f);
}

} // namespace qvr::portals

// ----------------------------------------------------------------------------
// Shots through (MOVE_PORTALS traces; vr_portals_walk): a traceline that crosses a side's plane from the front over the
// gate before it hits anything (a gate on a wall: at the wall) goes on from the destination's side, turned and shifted by
// the side's mapping, for the rest of its length (two gates at most). The trace's results are the last part's (the
// fraction of the whole length); QuakeC asks where it went into each gate and came out (portal_entry, portal_exit) and
// turns its directions as the shot was turned (portal_turn): the beams in two pieces, the blood and pushes the right way.

namespace qvr::portals
{
namespace
{

constexpr int kMaxTraceCrossings = 2;
int           traceCrossings     = 0;
bool traceFromImage = false; // the last MOVE_PORTALS traceline began at a player's image (a muzzle held through a gate)
// A player's shot beginning this far from his box (units) began through a gate (his muzzle reached through: reachAlong,
// carried to the far side); no arm and gun reach it.
constexpr float kImageReach = 72.f;
glm::vec3       traceEntry[kMaxTraceCrossings];
glm::vec3       traceExit[kMaxTraceCrossings];
glm::mat3       traceTurn{1.f};

} // namespace

// The crossing itself, one loop for QC's MOVE_PORTALS tracelines (VR_PortalTrace: their crossings kept for portal_entry,
// portal_exit and portal_turn) and the client's aim (shotLine): `result` is the line's SV_Move from s to e, on through the
// gates it crosses; each crossing's entry, exit (kMaxTraceCrossings each) and the turn put into `turn`. The gates crossed.
int crossGates(glm::vec3  s,
               glm::vec3  e,
               int        type,
               edict_t*   passedict,
               trace_t&   result,
               glm::vec3* entry,
               glm::vec3* exit,
               glm::mat3& turn);

} // namespace qvr::portals

extern "C" void VR_PortalTraceBegin(void)
{
    qvr::portals::traceCrossings = 0;
    qvr::portals::traceFromImage = false;
    qvr::portals::traceTurn      = glm::mat3{1.f};
}

extern "C" void VR_PortalTrace(const float start[3], const float end[3], int type, edict_t* passedict, trace_t* trace)
{
    using namespace qvr::portals;
    if (!walkOn())
    {
        return;
    }
    if (!current())
    {
        build();
    }
    const glm::vec3 s = vec(start), e = vec(end);
    if (gateWorld.geometry.sides.empty() || glm::distance(s, e) < 1.f)
    {
        return;
    }
    // A player's shot from a muzzle held through a gate (carried to its far side, far from his body): it meets him too
    // (MOVE_HITPASS), as one come out of a gate does: the gun reached into the loop's gate shoots your back.
    const int passNum = passedict ? NUM_FOR_EDICT(passedict) : 0;
    if (passNum >= 1 && passNum <= svs.maxclients && !(type & MOVE_HITPASS))
    {
        const glm::vec3 nearest = glm::clamp(s, vec(passedict->v.absmin), vec(passedict->v.absmax));
        if (glm::distance(s, nearest) > kImageReach)
        {
            traceFromImage = true;
            type |= MOVE_HITPASS;
            *trace = SV_Move(const_cast<float*>(start), vec3_origin, vec3_origin, const_cast<float*>(end), type, passedict);
        }
    }
    traceCrossings = crossGates(s, e, type, passedict, *trace, traceEntry, traceExit, traceTurn);
}

namespace qvr::portals
{
int crossGates(glm::vec3 s, glm::vec3 e, int type, edict_t* passedict, trace_t& result, glm::vec3* entry, glm::vec3* exit, glm::mat3& turn)
{
    trace_t*    trace     = &result;
    const float total     = glm::distance(s, e);
    int         crossings = 0;
    float       before    = 0.f; // the length gone before the current part
    for (int n = 0; n < kMaxTraceCrossings; n++)
    {
        const float len = glm::distance(s, e);
        if (trace->startsolid || len < 1.f)
        {
            break;
        }
        // The nearest gate the part crosses from its front, not past what it hits (a gate on a wall: at the wall).
        const Side* hit   = nullptr;
        float       bestT = 2.f;
        glm::vec3   at{0.f};
        const int   count = static_cast<int>(gateWorld.geometry.sides.size());
        const int   route = aiRoute(passedict);
        Side        reverse;
        for (int i = -1; i < count; i++)
        {
            if (i < 0 && (route <= count || route > 2 * count || n > 0))
            {
                continue;
            }
            if (i < 0)
            {
                reverse = reverseSide(gateWorld.geometry.sides[route - count - 1]);
            }
            const Side& sd = i < 0 ? reverse : gateWorld.geometry.sides[i];
            const float d0 = glm::dot(sd.normal, s) - sd.dist, d1 = glm::dot(sd.normal, e) - sd.dist;
            if (d0 < 0.f || d1 >= 0.f)
            {
                continue;
            }
            const float t = d0 / (d0 - d1);
            if (t >= bestT || t * len > trace->fraction * len + 1.f)
            {
                continue;
            }
            const glm::vec3 c = s + (e - s) * t;
            if (!onGate(sd, c, 1.f) || !triggerActive(EDICT_NUM(sd.trigger)))
            {
                continue;
            }
            hit   = &sd;
            bestT = t;
            at    = c;
        }
        if (!hit)
        {
            break;
        }
        const glm::vec3 dir  = hit->turn * glm::normalize(e - s);
        const glm::vec3 from = carried(*hit, at) + dir * 0.5f;
        const glm::vec3 to   = carried(*hit, e);
        entry[n]             = at;
        exit[n]              = from;
        turn                 = hit->turn * turn;
        crossings            = n + 1;
        before += bestT * len;
        s = from;
        e = to;
        vec3_t a{s.x, s.y, s.z}, b{e.x, e.y, e.z};
        // Out of the gate it meets the shooter too (MOVE_HITPASS): your shot at your own image hits you.
        *trace = SV_Move(a, vec3_origin, vec3_origin, b, type | MOVE_HITPASS, passedict);
    }
    if (crossings)
    {
        trace->fraction = za::min((before + trace->fraction * glm::distance(s, e)) / total, 1.f);
    }
    return crossings;
}

} // namespace qvr::portals

// Only the listen-server branch uses edict solidity and portal destinations.
za::Optional<qvr::worldtrace::ShotStop> qvr::worldtrace::hostedShotLine(int seat, const glm::vec3& start, const glm::vec3& end, int type)
{
    using namespace qvr::portals;
    edict_t* const player = progs::loopbackPlayer(seat);
    if (!player)
        return za::nullOpt;
    progs::ServerVm serverVm;
    vec3_t          a{start.x, start.y, start.z}, b{end.x, end.y, end.z};
    trace_t         tr = SV_Move(a, vec3_origin, vec3_origin, b, type, player);
    ShotStop        stop;
    if (walkOn())
    {
        if (!current())
        {
            build();
        }
        if (!gateWorld.geometry.sides.empty() && glm::distance(start, end) >= 1.f)
        {
            glm::vec3 entry[kMaxTraceCrossings], exit[kMaxTraceCrossings];
            glm::mat3 turn{1.f};
            stop.gates = crossGates(start, end, type, player, tr, entry, exit, turn);
        }
    }
    stop.at   = endPos(tr);
    stop.seen = stop.gates ? glm::mix(start, end, tr.fraction) : stop.at;
    return za::makeOptional(stop);
}

// QuakeC (portal_from_image): whether the last MOVE_PORTALS traceline began at a player's image, his muzzle held
// through a gate (then what it strikes may be him: LightningDamage's MOVE_HITPASS).
extern "C" float VR_PortalFromImage(void)
{
    return qvr::portals::enabled() && qvr::portals::traceFromImage ? 1.f : 0.f;
}

// SV_MoveRun: a missile carried through a gate (VR_PortalToss) meets its owner, Quake's owner rule off for it.
extern "C" int VR_PortalHitsOwner(edict_t* missile)
{
    using namespace qvr;
    const int ofs = progs::fields().vr_gate_crossed;
    return missile && ofs >= 0 && missile->v.owner && progs::fieldFloat(missile, ofs) > 0.f ? 1 : 0;
}

// QuakeC: the last MOVE_PORTALS traceline's gates (portal_crossings), where it went into the i-th and came out of it
// (portal_entry, portal_exit), a direction turned as it was (portal_turn).
extern "C" float VR_PortalCrossings(void)
{
    return static_cast<float>(qvr::portals::enabled() ? qvr::portals::traceCrossings : 0);
}

extern "C" void VR_PortalEntry(int i, float out[3])
{
    using namespace qvr::portals;
    const glm::vec3 p = enabled() && i >= 0 && i < traceCrossings ? traceEntry[i] : glm::vec3{0.f};
    setVec(out, p);
}

extern "C" void VR_PortalExit(int i, float out[3])
{
    using namespace qvr::portals;
    const glm::vec3 p = enabled() && i >= 0 && i < traceCrossings ? traceExit[i] : glm::vec3{0.f};
    setVec(out, p);
}

extern "C" void VR_PortalTurn(const float v[3], float out[3])
{
    using namespace qvr::portals;
    setVec(out, enabled() ? traceTurn * vec(v) : vec(v));
}

namespace qvr::portals
{
Reach reach(const glm::vec3& root, const glm::vec3& point)
{
    Reach out;
    out.position = point;
    if (!walkOn())
    {
        return out;
    }
    if (!current())
    {
        build();
    }
    float first = 1.f;
    for (int i = 0; i < static_cast<int>(gateWorld.geometry.sides.size()); i++)
    {
        const Side& sd = gateWorld.geometry.sides[i];
        const float a  = glm::dot(sd.normal, root) - sd.dist;
        const float b  = glm::dot(sd.normal, point) - sd.dist;
        if (a < 0.f || b >= 0.f || a - b < 1e-5f)
        {
            continue;
        }
        const float t = a / (a - b);
        if (t >= first || !onGate(sd, glm::mix(root, point, t), 1.f) || !triggerActive(EDICT_NUM(sd.trigger)) ||
            (static_cast<int>(EDICT_NUM(sd.trigger)->v.spawnflags) & 1))
        {
            continue;
        }
        const glm::vec3 on = glm::mix(root, point, t);
        const trace_t   tr = worldtrace::serverLine(root, on);
        if (tr.startsolid || tr.fraction < 0.99f)
        {
            continue;
        }
        first        = t;
        out.position = carried(sd, point);
        out.from     = sd.from;
        out.to       = sd.to;
        out.turn     = sd.turn;
        out.yaw      = sd.yaw;
        out.gate     = i + 1;
    }
    return out;
}
} // namespace qvr::portals

extern "C" void VR_PortalCarry(edict_t* box, edict_t* player, int hand, int begin)
{
    using namespace qvr::portals;
    const int     field = qvr::progs::fields().carry_portal;
    const VrMove* move  = server::clientMove(player);
    if (field < 0 || !move || hand < 0 || hand > 1)
    {
        return;
    }
    eval_t*     saved    = GetEdictFieldValue(box, field);
    const Reach mapped   = reach(vec(player->v.origin), move->hands[hand].pos);
    const int   previous = static_cast<int>(saved->_float);
    saved->_float        = static_cast<float>(mapped.gate);
    if (begin || previous == mapped.gate)
    {
        return;
    }
    const auto carryBox = [&](const Side& sd)
    {
        setVec(box->v.origin, carried(sd, vec(box->v.origin)));
        setVec(box->v.oldorigin, vec(box->v.origin));
        setVec(box->v.velocity, sd.turn * vec(box->v.velocity));
        box->v.angles[YAW] = anglemod(box->v.angles[YAW] + sd.yaw);
    };
    if (previous > 0 && previous <= static_cast<int>(gateWorld.geometry.sides.size()))
    {
        carryBox(reverseSide(gateWorld.geometry.sides[previous - 1]));
    }
    if (mapped.gate > 0)
    {
        carryBox(gateWorld.geometry.sides[mapped.gate - 1]);
    }
    SV_LinkEdict(box, false);
    Con_DPrintf("portal reach: held object %d moved to gate %d\n", NUM_FOR_EDICT(box), mapped.gate);
}

// A reach is kept in tracking coordinates, but each part collides in its room.
extern "C" int VR_PortalReachMove(
    edict_t*     player,
    const float* start,
    const float* mins,
    const float* maxs,
    const float* end,
    int          type,
    trace_t*     result)
{
    using namespace qvr::portals;
    if (!player || !walkOn())
    {
        return 0;
    }
    if (!current())
    {
        build();
    }
    const glm::vec3 root = vec(player->v.origin), a = vec(start), b = vec(end);
    if (glm::distance(root, b) > 192.f)
    {
        return 0;
    }
    const Side* gate    = nullptr;
    float       nearest = 1e9f;
    for (const Side& sd : gateWorld.geometry.sides)
    {
        if (glm::dot(sd.normal, root) < sd.dist || !triggerActive(EDICT_NUM(sd.trigger)) ||
            (static_cast<int>(EDICT_NUM(sd.trigger)->v.spawnflags) & 1))
        {
            continue;
        }
        bool beyond = false, fits = true;
        for (int corner = 0; corner < 8; corner++)
        {
            const glm::vec3 off{(corner & 1) ? maxs[0] : mins[0],
                                (corner & 2) ? maxs[1] : mins[1],
                                (corner & 4) ? maxs[2] : mins[2]};
            const glm::vec3 p = b + off;
            const float     d = glm::dot(sd.normal, p) - sd.dist;
            beyond |= d < 0.f;
            fits &= onGate(sd, p - sd.normal * d, 0.f);
        }
        const float d = za::fabs(glm::dot(sd.normal, b) - sd.dist);
        if (beyond && fits && d < nearest)
        {
            gate    = &sd;
            nearest = d;
        }
    }
    if (!gate)
    {
        return 0;
    }
    const Side& sd   = *gate;
    const Side  exit = reverseSide(sd);
    const float plane[4]{sd.normal.x, sd.normal.y, sd.normal.z, sd.dist};
    vec3_t      sa, slo, shi, sb;
    VectorCopy(start, sa);
    VectorCopy(mins, slo);
    VectorCopy(maxs, shi);
    VectorCopy(end, sb);
    trace_t     here = SV_MovePortalHalf(sa, slo, shi, sb, type, player, plane, PORTAL_BODY_NONE);
    const float destPlane[4]{exit.normal.x, exit.normal.y, exit.normal.z, exit.dist};
    trace_t there = destHalf(sd, carried(sd, a), carried(sd, b), mins, maxs, type, player, destPlane, PORTAL_BODY_NONE);
    const bool destHit = there.startsolid || (!here.startsolid && there.fraction < here.fraction);
    *result            = destHit ? there : here;
    result->startsolid = here.startsolid || there.startsolid;
    result->allsolid   = here.allsolid || there.allsolid;
    if (destHit)
    {
        const glm::vec3 n = glm::transpose(sd.turn) * vec(there.plane.normal);
        setVec(result->plane.normal, n);
        result->plane.dist = there.plane.dist - glm::dot(vec(there.plane.normal), sd.to) + glm::dot(n, sd.from);
    }
    setVec(result->endpos, glm::mix(a, b, result->fraction));
    return 1;
}

namespace qvr::portals
{
namespace
{
// A box across side `sd`'s plane over its aperture (splitBounds, nearGate): each corner over the gate (with `margin`),
// some in front and some behind.
[[nodiscard]] bool straddles(const Side& sd, const glm::vec3& lo, const glm::vec3& hi, float margin)
{
    float low = 1e9f, high = -1e9f;
    for (int c = 0; c < 8; c++)
    {
        const glm::vec3 p{(c & 1) ? hi.x : lo.x, (c & 2) ? hi.y : lo.y, (c & 4) ? hi.z : lo.z};
        const float     d = glm::dot(sd.normal, p) - sd.dist;
        low               = za::min(low, d);
        high              = za::max(high, d);
        if (!onGate(sd, p - sd.normal * d, margin))
        {
            return false;
        }
    }
    return low < 0.f && high > 0.f;
}
} // namespace

bool splitBounds(const glm::vec3& lo, const glm::vec3& hi, LightGate& gate, float margin, const glm::vec3* velocity)
{
    if (!walkOn())
    {
        return false;
    }
    if (!current())
    {
        build();
    }
    // The gates' triggers are the server's edicts: read under its VM, whichever side asks (the client's held objects
    // ask as it reads the server's messages, VR_RelinkHeld > holdClear, with no VM or the client's active).
    progs::ServerVm serverVm;
    float           nearest = 1e9f;
    bool            found   = false;
    const glm::vec3 centre  = (lo + hi) * 0.5f;
    const GateSet&  gates   = gateWorld.geometry; // (built: an exit for each side)
    for (za::SizeT i = 0; i < gates.sides.size(); i++)
    {
        const Side& entry = gates.sides[i];
        for (int back = 0; back < 2; back++)
        {
            const Side& sd = back ? gates.exits[i] : entry;
            if (back && !entry.paired && (!velocity || glm::dot(sd.normal, *velocity) <= 1.f))
            {
                continue;
            }
            const float d = za::fabs(glm::dot(sd.normal, centre) - sd.dist);
            if (d >= nearest || !straddles(sd, lo, hi, margin))
            {
                continue;
            }
            // (The trigger last: its edict is far away in memory, and almost no box is across a gate.)
            const edict_t* trigger = EDICT_NUM(entry.trigger);
            if (!triggerActive(trigger) || (static_cast<int>(trigger->v.spawnflags) & 1))
            {
                break;
            }
            nearest = d;
            found   = true;
            gate    = {sd.from, sd.to, sd.normal, sd.mins, sd.maxs, sd.turn, sd.dist};
        }
    }
    return found;
}

unsigned gatesStamp()
{
    if (!walkOn())
    {
        return 0;
    }
    if (!current())
    {
        build();
    }
    return gateWorld.geometry.sides.empty() ? 0 : gateWorld.builds;
}

bool nearGate(const glm::vec3& lo, const glm::vec3& hi, float margin)
{
    if (!walkOn())
    {
        return false;
    }
    if (!current())
    {
        build();
    }
    const GateSet& gates = gateWorld.geometry; // (built: an exit for each side)
    for (za::SizeT i = 0; i < gates.sides.size(); i++)
    {
        if (straddles(gates.sides[i], lo, hi, margin) || straddles(gates.exits[i], lo, hi, margin))
        {
            return true;
        }
    }
    return false;
}

bool crossedGate(const glm::vec3& from, const glm::vec3& to, LightGate& gate)
{
    if (!walkOn())
    {
        return false;
    }
    if (!current())
    {
        build();
    }
    progs::ServerVm serverVm;
    for (const Side& sd : gateWorld.geometry.sides)
    {
        const float d0 = glm::dot(sd.normal, from) - sd.dist, d1 = glm::dot(sd.normal, to) - sd.dist;
        if (d0 < 0.f || d1 >= 0.f)
        {
            continue;
        }
        const glm::vec3 c    = from + (to - from) * (d0 / (d0 - d1));
        const edict_t*  trig = EDICT_NUM(sd.trigger);
        if (!onGate(sd, c, 2.f) || !triggerActive(trig) || (static_cast<int>(trig->v.spawnflags) & 1))
        {
            continue;
        }
        gate = {sd.from, sd.to, sd.normal, sd.mins, sd.maxs, sd.turn, sd.dist};
        return true;
    }
    return false;
}
} // namespace qvr::portals

namespace qvr::portals
{
Reach reachAlong(const glm::vec3& root, const glm::vec3& hand, const glm::vec3& point)
{
    Reach through = reach(root, hand);
    if (through.gate)
    {
        through.position = through.turn * (point - through.from) + through.to;
        return through;
    }
    through = reach(hand, point);
    return through.gate ? through : reach(root, point);
}

} // namespace qvr::portals

namespace qvr::portals
{
bool reportReach(int seat)
{
    edict_t*      player = progs::loopbackPlayer(seat);
    const VrMove* move   = player ? server::clientMove(player) : nullptr;
    if (move)
    {
        progs::ServerVm serverVm; // (a console command: no progs current; the reach traces the server's world)
        const glm::vec3 raw      = move->hands[1].pos;
        const Reach     mapped   = reach(vec(player->v.origin), raw);
        const int       offset   = qvr::progs::fields().handpos;
        const glm::vec3 physical = offset >= 0 ? vec(GetEdictFieldValue(player, offset)->vector) : glm::vec3{0.f};
        vec3_t          start{player->v.origin[0], player->v.origin[1], player->v.origin[2]}, end{raw.x, raw.y, raw.z};
        vec3_t          lo{-1.f, -1.f, -1.f}, hi{1.f, 1.f, 1.f};
        trace_t         tr{};
        const bool      split = VR_PortalReachMove(player, start, lo, hi, end, MOVE_NOMONSTERS, &tr) != 0;
        Con_Printf("reachtest: gate=%d raw=(%.2f %.2f %.2f) mapped=(%.2f %.2f %.2f) error=%.4f splittrace=%d fraction=%.4f solid=%d\n",
                   mapped.gate,
                   raw.x,
                   raw.y,
                   raw.z,
                   mapped.position.x,
                   mapped.position.y,
                   mapped.position.z,
                   glm::distance(physical, mapped.position),
                   split,
                   split ? tr.fraction : 1.f,
                   split && tr.startsolid);

        return true;
    }
    return false;
}

} // namespace qvr::portals
