// vr_trace.cpp -- see vr_trace_client.hpp.

#include "q_types.h"
#include "vr_client.hpp"
#include "vr_box3d.hpp"
#include "vr_toolgun_geometry.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_trace_client.hpp"
#include "vr_svstatus.hpp"
#include "vr_playerhit.hpp"
#include "vr_players_iter.hpp"
#include "vr_seat_dispatch.hpp"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/vector_relational.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include "mathlib.h"
#include "protocol.h"
#include "edict.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "vr_profile.h"
#include "vr_hull.hpp"
#include "vr_geom.hpp"
#include "vr_geomod.hpp"
#include "vr_geomod_net.hpp"
#include "vr_brushes.hpp"
#include "vr_entlists.hpp"
#include "vr_api_phys.h"
#include "vr_api_runtime.h" // (VR_OnMainThread)

#include "Zancle/Base/Memset.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/Optional.hpp"
#include "vr_api_content.h"

namespace qvr::worldtrace
{

namespace
{

// A line through a hull placed at `origin` (not rotated).
trace_t hullTrace(hull_t* hull, const glm::vec3& origin, const glm::vec3& start, const glm::vec3& end)
{
    trace_t tr;
    ZA_MEMSET(&tr, 0, sizeof(tr));
    tr.fraction = 1.f;
    tr.allsolid = true;
    vec3_t a{start.x - origin.x, start.y - origin.y, start.z - origin.z};
    vec3_t b{end.x - origin.x, end.y - origin.y, end.z - origin.z};
    VectorCopy(b, tr.endpos);
    ++vr_profcounts.hullchecks;
    SV_RecursiveHullCheck(hull, hull->firstclipnode, 0.f, 1.f, a, b, &tr);
    for (int i = 0; i < 3; i++)
    {
        tr.endpos[i] += origin[i];
    }
    return tr;
}

// A line through one of a BSP model's hulls (0: a point, 1: the player's box), placed at `origin`
// (not rotated).
trace_t hullTrace(qmodel_t* model, const glm::vec3& origin, const glm::vec3& start, const glm::vec3& end, int hullIndex = 0)
{
    return hullTrace(&model->hulls[hullIndex], origin, start, end);
}

// The carved world (geomodcltrace; vr_geomod.hpp: the server's own on the host, a remote client's replica) for a box
// (`mins`..`maxs`; zero: a point) from `start` to `end` into `tr`, as SV_Move meets it: the map less the promoted
// brushes in the carve's boxes, and the pieces. False (tr untouched: the client's map as compiled is right) when it
// reaches no carve; one test without one.
bool carvedWorld(const glm::vec3& start, const glm::vec3& mins, const glm::vec3& maxs, const glm::vec3& end, trace_t& tr)
{
    const float s[3]{start.x, start.y, start.z}, e[3]{end.x, end.y, end.z};
    const float lo[3]{mins.x, mins.y, mins.z}, hi[3]{maxs.x, maxs.y, maxs.z};
    return geomodnet::worldTrace(s, lo, hi, e, tr);
}

// The client's map's hull 0 for a line, through the carved world where it reaches a carve.
trace_t mapLine(const glm::vec3& start, const glm::vec3& end)
{
    trace_t tr;
    if (!carvedWorld(start, glm::vec3{0.f}, glm::vec3{0.f}, end, tr))
    {
        tr = hullTrace(cl.worldmodel, glm::vec3{0.f}, start, end);
    }
    return tr;
}

// The client's entities that may be lifts, doors and platforms (a brush model not the world's, in the last message):
// world() looped over every entity for each line (explosion debris: seven a chunk a step). Only a message's entity
// update makes one of these (CL_ParseUpdate: cl_entityupdates), so the list is made again after one (or a new message,
// a map or more entities); each line still tests every condition on those listed, so the same entities pass as in a
// loop over all of them, in the same order. Main thread (as cl_entities).
struct BrushEntities
{
    za::Vector<int> list;
    za::Vector<int> footholds;
    bool            footholdsReady = false;
    int             seat           = -1;
    unsigned int    updates        = 0;
    double          mtime          = -1.0;
    int             count          = -1;
    const qmodel_t* worldModel     = nullptr;
};
BrushEntities brushList;

const za::Vector<int>& brushEntityList()
{
    BrushEntities& b    = brushList;
    const int      seat = CL_SeatIndex();
    if (b.seat != seat || b.updates != cl_entityupdates || b.mtime != cl.mtime[0] || b.count != cl.num_entities ||
        b.worldModel != cl.worldmodel)
    {
        b.updates    = cl_entityupdates;
        b.mtime      = cl.mtime[0];
        b.count      = cl.num_entities;
        b.worldModel = cl.worldmodel;
        b.list.clear();
        b.seat           = seat;
        b.footholdsReady = false;
        for (const int i : entlists::here(ENTLIST_BRUSH))
        {
            const entity_t& e = cl_entities[i];
            if (e.model && e.model->type == mod_brush && e.model != cl.worldmodel && e.msgtime == cl.mtime[0])
            {
                b.list.pushBack(i);
            }
        }
    }
    return b.list;
}

// One part's trace merged into the whole's, as SV_ClipToLinks merges an entity's into the world's: the nearer stop
// wins; a start inside anything is a start inside.
void merge(trace_t& whole, const trace_t& part)
{
    if (part.allsolid || part.startsolid || part.fraction < whole.fraction)
    {
        const bool wasStartSolid = whole.startsolid;
        whole                    = part;
        whole.startsolid         = whole.startsolid || wasStartSolid;
    }
    else if (part.startsolid)
    {
        whole.startsolid = true;
    }
}

// SV_HullForEntity's choice of a BSP model's hull for a box of `mins`..`maxs` (a point, the player's box, the big one)
// and the offset that puts the box's origin on it, the model at `origin`.
hull_t* sizedHull(qmodel_t* model, const glm::vec3& origin, const glm::vec3& mins, const glm::vec3& maxs, glm::vec3& offset)
{
    const float size = maxs.x - mins.x;
    hull_t*     hull = &model->hulls[size < 3.f ? 0 : size <= 32.f ? 1 : 2];
    offset           = geom::vec(hull->clip_mins) - mins + origin;
    return hull;
}

// worldtrace::move on a remote client (see the header): the client's own map.
trace_t clientMove(const SeatCtx&   ctx,
                   const glm::vec3& start,
                   const glm::vec3& mins,
                   const glm::vec3& maxs,
                   const glm::vec3& end,
                   int              type,
                   int              pass)
{
    glm::vec3 offset{0.f};
    trace_t   tr;
    if (!carvedWorld(start, mins, maxs, end, tr)) // (a carve's hole open to the teleport and the crosshair: SV_Move's)
    {
        tr = hullTrace(sizedHull(cl.worldmodel, glm::vec3{0.f}, mins, maxs, offset), offset, start, end);
    }
    if (tr.allsolid)
    {
        return tr;
    }
    // The lifts, doors and platforms the client has this frame (worldtrace::world's, with the box's hull).
    const glm::vec3 lo = glm::min(start, end) + mins;
    const glm::vec3 hi = glm::max(start, end) + maxs;
    for (const int i : brushEntityList())
    {
        const entity_t& e = ctx.entities()[i];
        if (i == pass || !e.model || e.model->type != mod_brush || e.model == cl.worldmodel || e.msgtime != cl.mtime[0])
        {
            continue;
        }
        const glm::vec3 origin = geom::vec(e.origin);
        if (glm::any(glm::lessThan(origin + geom::vec(e.model->maxs), lo)) ||
            glm::any(glm::greaterThan(origin + geom::vec(e.model->mins), hi)) || !qvr::modelmeta::isSubmodel(e.model))
        {
            continue;
        }
        if (const client::EntityVr* net = client::entityVr(i);
            (e.scale != 0 && e.scale != ENTSCALE_DEFAULT) ||
            (net && (net->noRotate || net->scale != glm::vec3{0.f} || net->offset != glm::vec3{0.f})))
        {
            continue;
        }
        trace_t t = hullTrace(sizedHull(e.model, origin, mins, maxs, offset), offset, start, end);
        t.ent     = nullptr;
        merge(tr, t);
    }
    // (Not monsters or players, whatever `type`: the client has no solidity of its entities, and the hands' sweeps pass
    // what bleeds anyway, vr_handpose.cpp stopAtWall.)
    (void)type;
    tr.ent = nullptr;
    return tr;
}

} // namespace

const za::Vector<int>& brushModelEntities()
{
    return brushEntityList();
}

za::Optional<ShotStop> shotLine(const glm::vec3& start, const glm::vec3& end, int type)
{
    if (svstatus::local().active)
        return host().shotLine(CL_SeatIndex(), start, end, type);
    const auto ctx = seat::currentCtx();
    if (!ctx.client().worldmodel || !ctx.isRemoteClient())
        return za::nullOpt;

    // The remote view has the BSP, moving brushes and other players' drawn shapes.
    // Portal destinations and edict solidity are server-only. Testing every visible alias
    // would also hit pickups, effects and the local player's held props.
    const trace_t tr       = world(start, end, true);
    float         fraction = tr.fraction;
    glm::vec3     at       = endPos(tr);
    if ((type & MOVE_NOMONSTERS) == 0 && !tr.startsolid)
    {
        forEachVisiblePlayer(ctx,
                             [&](const PlayerSample& player)
        {
            if (player.entNum == ctx.viewEntity())
                return;
            playerhit::Shape shape;
            float            hit;
            glm::vec3        point, normal;
            int              zone;
            if (playerhit::clientShape(player.entNum, shape) &&
                playerhit::segment(shape, start, end, 0.f, fraction, hit, point, normal, zone) && hit < fraction)
            {
                fraction = hit;
                at       = point;
            }
        });
    }
    return za::makeOptional(ShotStop{at, at, 0});
}

StandStill::StandStill() : on(svstatus::local().active)
{
    if (on)
        host().standStill(true);
}

StandStill::~StandStill()
{
    if (on)
        host().standStill(false);
}

za::Optional<trace_t> move(const glm::vec3& start, const glm::vec3& mins, const glm::vec3& maxs, const glm::vec3& end, int type, int pass)
{
    if (svstatus::local().active)
        return host().move(CL_SeatIndex(), start, mins, maxs, end, type, pass);
    const auto ctx = seat::currentCtx({});
    if (!ctx.hasWorld() || cls.demoplayback)
        return za::nullOpt;
    return za::makeOptional(clientMove(ctx, start, mins, maxs, end, type & ~MOVE_PORTALS, pass));
}

// Render-only footholds. A remote peer has no Box3D bodies or solidity bits.
// Restrict the approximation to rigid boxes/barrels with known collision
// models. A rigid flag alone would include held weapons and worn backpacks.
bool footholdProp(const glm::vec3& from, const glm::vec3& to, box3d::PropHit& hit, bool& inside)
{
    if (svstatus::local().active)
        return host().propTrace(from, to, hit, inside);

    // Reuse the brush cache key. Collect candidate numbers lazily
    // once per snapshot with a foot search, never per ray or per render frame.
    (void)brushEntityList();
    auto& b                  = brushList;
    inside                   = false;
    hit                      = {};
    const entity_t* entities = cl_entities;
    if (!b.footholdsReady)
    {
        b.footholds.clear();
        for (int i = 1; i < b.count; ++i)
        {
            const entity_t& e = entities[i];
            if (!e.model || e.msgtime != b.mtime || e.alpha == ENTALPHA_ZERO)
                continue;
            const auto* net = client::entityVr(i);
            if (!net || !net->noRotate)
                continue;
            const auto& meta = modelmeta::get(e.model);
            if (meta.is(modelmeta::Id::VrCrate1) || meta.is(modelmeta::Id::VrCrate2) || meta.is(modelmeta::Id::VrBarrel) ||
                meta.has(modelmeta::Trait::ExplosiveBox) || meta.has(modelmeta::Trait::ExplosiveCrate))
                b.footholds.pushBack(i);
        }
        b.footholdsReady = true;
    }
    const auto delta = to - from;
    const auto lo = glm::min(from, to), hi = glm::max(from, to);
    for (const int num : b.footholds)
    {
        const auto& e   = entities[num];
        const auto* net = client::entityVr(num);
        if (!e.model || !net || !net->noRotate || (net->loot >= 0 && (net->loot & 128)))
            continue;
        const auto origin = geom::vec(e.origin);
        // Reject distant unscaled props before building their rotation. The
        // furthest box corner bounds any orientation around the model origin.
        if (net->scale == glm::vec3{0.f})
        {
            const auto corner = glm::max(glm::abs(geom::vec(e.model->mins)), glm::abs(geom::vec(e.model->maxs)));
            const auto gap    = origin - glm::clamp(origin, lo, hi);
            if (glm::dot(gap, gap) > glm::dot(corner, corner))
                continue;
        }
        // Match the toolgun's replica geometry, including the scale pivot.
        toolgun::local::PropBox box;
        toolgun::local::scaledBox({e.model, origin, geom::vec(e.angles), glm::vec3{1.f} + net->scale, net->scaleOrigin}, box);
        const auto inv = glm::transpose(box.axes);
        const auto a   = inv * (from - box.centre);
        float      fraction;
        glm::vec3  normal;
        if (!toolgun::local::rayBox(a, inv * delta, -box.half, box.half, fraction, &normal) || fraction >= hit.fraction)
            continue;
        if (fraction <= 0.f)
        {
            inside = true;
            return true;
        }
        hit = {num, fraction, from + fraction * delta, box.axes * normal};
    }
    return hit.num != 0;
}

trace_t world(const glm::vec3& start, const glm::vec3& end, bool brushEntities, bool ownFiles, int skipA, int skipB, int* hitEntity)
{
    if (hitEntity)
    {
        *hitEntity = 0;
    }
    trace_t tr;
    ZA_MEMSET(&tr, 0, sizeof(tr));
    tr.fraction  = 1.f;
    tr.endpos[0] = end.x;
    tr.endpos[1] = end.y;
    tr.endpos[2] = end.z;
    if (!cl.worldmodel)
    {
        return tr;
    }
    tr = mapLine(start, end);
    if (!brushEntities || tr.startsolid)
    {
        return tr;
    }
    return withBrushEntities(tr, start, end, ownFiles, skipA, skipB, hitEntity);
}

WorldKey worldKey()
{
    return {geomod::version(), brushes::worldPieceSerial(), geomodnet::worldTraceMeetsPieces()};
}

trace_t worldOnly(const glm::vec3& start, const glm::vec3& end)
{
    if (!cl.worldmodel)
    {
        trace_t tr;
        ZA_MEMSET(&tr, 0, sizeof(tr));
        tr.fraction  = 1.f;
        tr.endpos[0] = end.x;
        tr.endpos[1] = end.y;
        tr.endpos[2] = end.z;
        return tr;
    }
    return mapLine(start, end);
}

// An entity of brushEntityList's, the current seat's.
static entity_t& listedEntity(int i)
{
    return cl_entities[i];
}

glm::vec3 brushOrigin(int hitEntity)
{
    return geom::vec(listedEntity(hitEntity).origin);
}

trace_t withBrushEntities(trace_t tr, const glm::vec3& start, const glm::vec3& end, bool ownFiles, int skipA, int skipB, int* hitEntity)
{
    if (hitEntity)
    {
        *hitEntity = 0;
    }
    if (!cl.worldmodel || tr.startsolid)
    {
        return tr;
    }
    // Lifts, doors and platforms the client has this frame, where the line's box meets theirs.
    const glm::vec3 lo = glm::min(start, end);
    const glm::vec3 hi = glm::max(start, end);
    // (questbugs) A group's entity (a cell's world pieces as one model) is the carved world mapLine's trace already
    // met: its merged hull traced again was blob shadows' 2.2 ms a frame on the Quest in a destroyed map.
    const bool skipGroups = geomodnet::worldTraceMeetsPieces();
    for (const int i : brushEntityList())
    {
        entity_t& e = listedEntity(i);
        if (i == skipA || i == skipB || !e.model || e.model->type != mod_brush || e.model == cl.worldmodel ||
            e.msgtime != cl.mtime[0])
        {
            continue;
        }
        // (The line's box first: the cheap test that rejects nearly all of them, before the model's metadata lookup.)
        const glm::vec3 origin{e.origin[0], e.origin[1], e.origin[2]};
        const glm::vec3 mins = origin + geom::vec(e.model->mins);
        const glm::vec3 maxs = origin + geom::vec(e.model->maxs);
        if (glm::any(glm::lessThan(maxs, lo)) || glm::any(glm::greaterThan(mins, hi)) ||
            (!ownFiles && !qvr::modelmeta::isSubmodel(e.model)) || (skipGroups && brushes::isGroup(e.model)))
        {
            continue;
        }
        // Not the things lying round (a rigid body: an ammo or health box, an explosive box), nor a brush model drawn
        // scaled or moved off its origin (the props' Size): its hull is the model's own, unscaled and unturned, so it
        // stood where nothing is drawn (a box of shells, drawn 4.8 units across: a 24-unit cube from its middle up and aside), and a
        // prop held over boxes on the floor was pushed up and about by them (wallFrame). Those are pushed in Box3D.
        if (const client::EntityVr* net = client::entityVr(i);
            (e.scale != 0 && e.scale != ENTSCALE_DEFAULT) ||
            (net && (net->noRotate || net->scale != glm::vec3{0.f} || net->offset != glm::vec3{0.f})))
        {
            continue;
        }
        const trace_t t = hullTrace(e.model, origin, start, end);
        if (t.fraction < tr.fraction && !t.startsolid)
        {
            tr = t;
            if (hitEntity)
            {
                *hitEntity = i;
            }
        }
    }
    return tr;
}

void brushBoxes(za::Vector<BrushBox>& boxes)
{
    boxes.clear();
    for (const int i : brushEntityList()) // (each a brush model of the last message's, not the world's)
    {
        const entity_t& e = listedEntity(i);
        if (!e.model || !qvr::modelmeta::isSubmodel(e.model) ||
            (brushes::isGroup(e.model) && geomodnet::worldTraceMeetsPieces()))
        {
            continue;
        }
        if (const client::EntityVr* net = client::entityVr(i);
            (e.scale != 0 && e.scale != ENTSCALE_DEFAULT) ||
            (net && (net->noRotate || net->scale != glm::vec3{0.f} || net->offset != glm::vec3{0.f})))
        {
            continue;
        }
        const glm::vec3 origin = geom::vec(e.origin);
        boxes.pushBack({origin + geom::vec(e.model->mins), origin + geom::vec(e.model->maxs), origin, e.model});
    }
}

trace_t withBrushBoxes(trace_t tr, const glm::vec3& start, const glm::vec3& end, const za::Vector<BrushBox>& boxes)
{
    if (tr.startsolid)
    {
        return tr;
    }
    const glm::vec3 lo = glm::min(start, end);
    const glm::vec3 hi = glm::max(start, end);
    for (const BrushBox& box : boxes)
    {
        if (glm::any(glm::lessThan(box.maxs, lo)) || glm::any(glm::greaterThan(box.mins, hi)))
        {
            continue;
        }
        const trace_t t = hullTrace(box.model, box.origin, start, end);
        if (t.fraction < tr.fraction && !t.startsolid)
        {
            tr = t;
        }
    }
    return tr;
}

bool playerBoxFits(const glm::vec3& start, const glm::vec3& end)
{
    if (!cl.worldmodel)
    {
        return false;
    }
    // (a carve: its world with hull 1's box, as the server's moves meet it there)
    if (trace_t carved;
        carvedWorld(start, geom::vec(cl.worldmodel->hulls[1].clip_mins), geom::vec(cl.worldmodel->hulls[1].clip_maxs), end, carved))
    {
        return !carved.startsolid && !carved.allsolid && carved.fraction >= 1.f;
    }
    if (const int narrow = hull::playerBoxFits(CL_SeatIndex(), cl.worldmodel, start, end); narrow >= 0)
    {
        return narrow != 0; // the player's narrower box (vr_hull_width)
    }
    const trace_t tr = hullTrace(cl.worldmodel, glm::vec3{0.f}, start, end, 1);
    return !tr.startsolid && !tr.allsolid && tr.fraction >= 1.f;
}

int clientContents(const glm::vec3& p)
{
    qmodel_t* const world = cl.worldmodel;
    if (!world)
    {
        return CONTENTS_EMPTY;
    }
    vec3_t v{p.x, p.y, p.z};
    if (int carved = 0; VR_GeomodPointContents(v, &carved))
    {
        return carved;
    }
    return VR_LiquidContents(world, v, Mod_PointInLeaf(v, world)->contents);
}

float line(const glm::vec3& start, const glm::vec3& end)
{
    const trace_t tr = world(start, end, false);
    return tr.startsolid ? 0.f : tr.fraction;
}

constexpr float sideGap = 0.25f; // units: a side line drawn in stays this far off the wall across from it
constexpr float grazing = 0.5f;  // a side line meeting a surface at under 30 degrees (the sine) grazes it: keepOff's

namespace
{

// Two unit directions square to `dir` and to each other (the first level), the ball's side lines' offsets.
void acrossOf(const glm::vec3& dir, glm::vec3& a, glm::vec3& b)
{
    const glm::vec3 across = glm::cross(dir, glm::vec3{0.f, 0.f, 1.f});
    a                      = glm::length(across) > 1e-3f ? glm::normalize(across) : glm::vec3{1.f, 0.f, 0.f};
    b                      = glm::cross(a, dir);
}

} // namespace

float ballClearAlong(const glm::vec3& from, const glm::vec3& to, const float r)
{
    const glm::vec3 d   = to - from;
    const float     len = glm::length(d);
    if (len < 0.01f)
    {
        return len;
    }
    const glm::vec3 dir = d / len;
    glm::vec3       a{0.f}, b{0.f};
    acrossOf(dir, a, b);
    const glm::vec3 offsets[5] = {glm::vec3{0.f}, a * r, -a * r, b * r, -b * r};
    float           best       = len;
    const float     reach      = len + r; // (the ball's front past the camera)
    const glm::vec3 end        = from + dir * reach;
    for (int i = 0; i < (r > 0.f ? 5 : 1); i++)
    {
        // His note (2026-12-07): flush against a wall (the eye 8 off it with the narrow hull, the probe's 8) a side
        // line started on the wall's face and met it at once, so a leg running along the wall, or turned a little into
        // it, came out 0 clear. A side line is drawn in to what is clear across from the middle one's start (that is
        // where it starts, not a hit), and a surface it only grazes is keepOff's (the camera eased off it), not a stop.
        glm::vec3 off = offsets[i];
        if (i > 0)
        {
            const trace_t room = world(from, from + off);
            if (room.startsolid || room.allsolid)
            {
                continue;
            }
            if (room.fraction < 1.f)
            {
                off *= za::max(0.f, room.fraction - sideGap / r);
            }
        }
        const trace_t tr = world(from + off, end + off);
        if (tr.startsolid || tr.allsolid)
        {
            if (i == 0)
            {
                return 0.f;
            }
            continue;
        }
        if (tr.fraction < 1.f && (i == 0 || -glm::dot(dir, geom::vec(tr.plane.normal)) >= grazing))
        {
            best = za::min(best, tr.fraction * reach - r); // (stopped r short of what it met)
        }
    }
    return za::max(0.f, best);
}

glm::vec3 keepOff(const glm::vec3& eye, const glm::vec3& cam, const float r)
{
    const glm::vec3 d   = cam - eye;
    const float     len = glm::length(d);
    if (r <= 0.f || len < 0.01f)
    {
        return cam;
    }
    glm::vec3 a{0.f}, b{0.f};
    acrossOf(d / len, a, b);
    const glm::vec3 dirs[4] = {a, -a, b, -b};
    glm::vec3       push{0.f};
    for (const glm::vec3& u : dirs)
    {
        const trace_t tr = world(cam, cam + u * r);
        if (tr.startsolid || tr.allsolid || tr.fraction >= 1.f)
        {
            continue;
        }
        const glm::vec3 n   = geom::vec(tr.plane.normal);
        const float     gap = tr.fraction * r * za::abs(glm::dot(u, n)); // (the camera's distance off that surface)
        if (gap < r)
        {
            push += n * (r - gap);
        }
    }
    const float most = glm::length(push);
    if (most < 0.01f)
    {
        return cam;
    }
    const glm::vec3 to = cam + (most > r ? push * (r / most) : push);
    // (never through anything: the eased-off camera still in the open and seen from the eye)
    const trace_t seen = world(eye, to);
    return clientSolid(to) || seen.startsolid || seen.allsolid || seen.fraction < 1.f ? cam : to;
}

glm::vec3 pullOutOfSolid(const glm::vec3& eye, glm::vec3 cam)
{
    for (int i = 0; i < 6 && clientSolid(cam); i++)
    {
        cam = eye + (cam - eye) * 0.5f;
    }
    return clientSolid(cam) ? eye : cam;
}

} // namespace qvr::worldtrace

extern "C" int VR_ClientCarvedLine(const float* start, const float* end, trace_t* trace)
{
    if (!cl.worldmodel || !VR_OnMainThread())
    {
        return 0;
    }
    trace_t         tr;
    const glm::vec3 s{start[0], start[1], start[2]}, e{end[0], end[1], end[2]};
    if (!qvr::worldtrace::carvedWorld(s, glm::vec3{0.f}, glm::vec3{0.f}, e, tr))
    {
        return 0;
    }
    *trace = tr;
    return 1;
}
