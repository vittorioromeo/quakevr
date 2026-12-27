#include "vr_pose_hosts.hpp"
#include "Zancle/Algorithm/AnyOf.hpp"
#include "vr_geom.hpp"
#include "vr_hitmodel_overlay.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_svstatus.hpp"
#include "vr_animsmooth.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/vector_relational.hpp>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#include "protocol.h"
#include "console.h"
#include "cmd.h"
#include "render.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/Memcmp.hpp"
#include "vr_engine_render.hpp"
#include "vr_hitmodel.hpp"
#include "vr_api_core.h"
#include "vr_api_host.h"
#include "vr_api_proto.h"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "tunables/vr_tunables_misc_a.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "vr_lines.hpp"
#include "vr_modelcollide.hpp"
#include "vr_mpavatar.hpp"
#include "Zancle/Math/Abs.hpp"
#include "vr_region_shared.h"
#include "vr_render.hpp"
#include "vr_seat.hpp"
#include "vr_flatplay.hpp"
#include "Zancle/Base/BitCast.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::hitmodel
{
using namespace detail;
bool clientLerp(entity_t* e, DrawnLerp& out)
{
    if (!e || !e->model || e->model->type != mod_alias)
    {
        return false;
    }
    VR_AliasLerpNow(e, &out.pose1, &out.pose2, &out.blend);
    if (out.pose1 == out.pose2)
    {
        out.blend = 0.f; // (as R_AliasTransform)
    }
    render::drawnPlace(*e, out.origin, out.angles);
    out.entity = e;
    out.sample = [](const DrawnLerp& l, const aliashdr_t* hdr, const int* verts, int n, glm::vec3* points)
    {
        return vr_armour_on_drawn.value != 0.f && l.entity->model && Mod_Extradata(l.entity->model) == hdr &&
               animsmooth::drawnPoints(l.entity, l.pose1, l.pose2, l.blend, verts, n, points);
    };
    return true;
}


static bool connectedView()
{
    return cls.state == ca_connected;
}
static bool viewTriangles(int num, const qmodel_s* model, FrameInfo& info, za::Vector<glm::vec3>& drawn)
{
    if (num <= 0 || num >= cl_max_edicts)
        return false;
    const entity_t& e = cl_entities[num];
    if (e.model != model || !modelcollide::drawnTriangles(e, num, drawn))
        return false;
    info = {{e.origin[0], e.origin[1], e.origin[2]},
            e.previouspose,
            e.currentpose,
            e.lerpstart,
            static_cast<int>(e.lerpflags),
            cl.time,
            geom::vec(e.angles),
            geom::vec(e.currentangles),
            geom::vec(e.previousangles),
            geom::vec(e.previousorigin),
            geom::vec(e.currentorigin),
            e.movelerpstart};
    return true;
}
static void watchEntity(int num)
{
    animsmooth::captureDraws(num > 0 && num < cl_max_edicts ? &cl_entities[num] : nullptr);
}
void registerViewChecks()
{
    Cmd_AddCommand("vr_drawnlerp_watch", [] { qvr::localpose::host().hits.watchLerp(watchEntity); });
    Cmd_AddCommand("vr_hitmodel_check", [] { qvr::localpose::host().hits.checkView(connectedView(), viewTriangles); });
    Cmd_AddCommand("vr_hitzones_check", [] { qvr::localpose::host().hits.checkZones(connectedView(), zoneReport()); });
}
void debugDraw()
{
    if (!vr_debug_hits.value)
    {
        return;
    }
    const double now    = vr_gametime;
    const auto&  events = qvr::localpose::host().hits.recentEvents(now);
    // The latest event's model in full (its wireframe), the others' hits only.
    for (za::SizeT i = 0; i < events.size(); i++)
    {
        const Event& e      = events[i];
        const float  fade   = static_cast<float>(1. - (now - e.when) / eventLife);
        const bool   latest = i + 1 == events.size();
        if (latest)
        {
            const glm::vec4 wire{0.2f, 0.8f, 1.f, 0.35f * fade};
            for (za::SizeT k = 0; k + 2 < e.wire.size(); k += 3)
            {
                lines::line(e.wire[k], e.wire[k + 1], 0.12f, wire, wire);
                lines::line(e.wire[k + 1], e.wire[k + 2], 0.12f, wire, wire);
                lines::line(e.wire[k + 2], e.wire[k], 0.12f, wire, wire);
            }
        }
        if (!e.hit)
        {
            const glm::vec4 miss{1.f, 0.5f, 0.1f, 0.9f * fade};
            lines::line(e.a, e.b, 0.25f, miss, miss);
            continue;
        }
        const glm::vec4 ray{1.f, 1.f, 1.f, 0.6f * fade}, tri{0.2f, 1.f, 0.2f, fade}, onModel{1.f, 0.1f, 0.1f, fade},
            grown{1.f, 0.9f, 0.1f, fade};
        lines::line(e.a, e.point, 0.15f, ray, ray);
        lines::line(e.tri[0], e.tri[1], 0.3f, tri, tri);
        lines::line(e.tri[1], e.tri[2], 0.3f, tri, tri);
        lines::line(e.tri[2], e.tri[0], 0.3f, tri, tri);
        lines::point(e.surface, 1.6f, onModel);
        lines::point(e.point, 0.9f, grown);
        lines::line(e.surface, e.surface + e.normal * 6.f, 0.2f, onModel, onModel);
    }
}

// ---- Show Hit Zones (vr_debug_hitzones) ----

// Body green, head red, extremities yellow, legs blue, melee beheading magenta.
const za::Array<glm::vec4, 5> zoneColours{glm::vec4{0.2f, 1.f, 0.3f, 0.7f},
                                          glm::vec4{1.f, 0.15f, 0.15f, 0.9f},
                                          glm::vec4{1.f, 0.9f, 0.1f, 0.7f},
                                          glm::vec4{0.25f, 0.5f, 1.f, 0.7f},
                                          glm::vec4{1.f, 0.2f, 1.f, 0.95f}};

constexpr float flatZoneLineWidth = 0.004f; // flatscreen: a zone's line this wide a unit away (about 2 px at 1080p, 90 degrees)

namespace
{
// Clip in the exact standing-pose coordinates used by restPoint, carrying the same barycentric
// interpolation onto the renderer's animated triangle. No tolerance-expanded melee volumes.

// (bots4) A player's zones on a client, where no server sends them (QC VR_Decap_DebugFrame's for a client: keep in
// step): his standing box (client.qc's setsize; crouching is not sent) and PositionalHead's "player" head.
constexpr glm::vec3 playerMins{-16.f, -16.f, -24.f};
constexpr glm::vec3 playerMaxs{16.f, 16.f, 26.f};
constexpr glm::vec3 playerHead{4.f, 0.f, 23.f};
constexpr float     playerHeadRadius = 7.2f;

// (bots4) Each player's zones as last drawn (the harness's mp_debugviz line): the host frame, how many, the head's centre.
struct PlayerZonesShown
{
    int       frame{-1};
    int       count{0};
    glm::vec3 head{0.f};
};

struct Painter : ZoneReport
{
    za::Array<PlayerZonesShown, MAX_SCOREBOARD + 1> shown{};
    void splitZone(const ZonePolygon& poly, const glm::vec3& normal, float distance, ZonePolygon& inside, ZonePolygon& outside)
    {
        inside.clear();
        outside.clear();
        if (poly.empty())
        {
            return;
        }
        ZoneVertex a  = poly.back();
        float      da = glm::dot(a.rest, normal) - distance;
        for (const ZoneVertex& b : poly)
        {
            const float db = glm::dot(b.rest, normal) - distance;
            if ((da < 0.f) != (db < 0.f))
            {
                const float      t = da / (da - db);
                const ZoneVertex cut{glm::mix(a.rest, b.rest, t), glm::mix(a.drawn, b.drawn, t)};
                inside.pushBack(cut);
                outside.pushBack(cut);
            }
            (db < 0.f ? inside : outside).pushBack(b);
            a  = b;
            da = db;
        }
    }

    // A zone's outline, over the scene (Show Hit Zones' lines are seen through what stands in front). splitfix3 (his item
    // 6, 2026-11-30: "doesn't seem to show anything on players/bots in flatscreen games"): flatscreen play has no UI pass,
    // so lines::line drew nothing there and the players' and bots' zones (outlines only) were never seen; its stand-in is
    // sceneOverLine, at least about two pixels across at its distance on a monitor (0.2 units is under one across a room).
    void zoneLine(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& ca, const glm::vec4& cb)
    {
        if (!flatplay::active())
        {
            lines::line(a, b, width, ca, cb);
            return;
        }
        const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
        lines::sceneOverLine(a, b, za::max(width, glm::distance((a + b) * 0.5f, eye) * flatZoneLineWidth), ca, cb);
    }

    // Paints `poly` (on the model as drawn) in `region`'s colour, `lift` units off the surface (a layer over another:
    // more); `fill` false: only its edges (the melee beheading zone over Both's regions). The melee zone's (4) pieces
    // are not samples for vr_hitzones_check (positional damage's regions).
    void paintZone(const ZonePolygon& poly, int num, int region, float lift = 0.08f, bool fill = true)
    {
        if (poly.size() < 3)
        {
            return;
        }
        const bool xray  = vr_debug_hitzones_xray.value != 0;
        glm::vec4  color = zoneColours[static_cast<za::SizeT>(region)];
        color.a          = xray ? 0.25f : 0.48f;
        for (za::SizeT i = 1; i + 1 < poly.size(); ++i)
        {
            glm::vec3   normal = glm::cross(poly[i].drawn - poly[0].drawn, poly[i + 1].drawn - poly[0].drawn);
            const float len    = glm::length(normal);
            if (len < 1e-6f)
            {
                continue;
            }
            // Keep the overlay just off the opaque surface; both windings receive it without covering walls.
            normal *= lift / len;
            for (float side : {-1.f, 1.f})
            {
                if (fill)
                {
                    lines::triangle(poly[0].drawn + normal * side,
                                    poly[i].drawn + normal * side,
                                    poly[i + 1].drawn + normal * side,
                                    color,
                                    xray);
                }
            }
            ++zonePieces[static_cast<za::SizeT>(region)];
            if (zoneSampling && zoneSamples.size() < 32768)
            {
                zoneSamples.pushBack({num, region, (poly[0].rest + poly[i].rest + poly[i + 1].rest) / 3.f, zonePart});
            }
        }
        color.a = 0.8f;
        for (za::SizeT i = 0; i < poly.size(); ++i)
        {
            const auto& a = poly[i].drawn;
            const auto& b = poly[(i + 1) % poly.size()].drawn;
            if (xray)
            {
                zoneLine(a, b, 0.12f, color, color);
            }
            else
            {
                lines::sceneLine(a, b, 0.12f, color, color);
            }
        }
    }

    // Split the sphere's intersection with this triangle's plane into an inscribed 64-sided circle.
    // The maximum inward error is r * (1 - cos(pi / 64)): under 0.02 units for the game's heads.
    // Outside fragments are retained, so every part of a triangle gets exactly one damage region.
    // `region` (the head's; the melee beheading zone's ends: 4), `lift` and `fill` as paintZone's.
    template <class Outside>
    void headZone(const ZonePolygon& poly,
                  int                num,
                  const glm::vec3&   centre,
                  float              radius,
                  Outside&&          outside,
                  int                region = 1,
                  float              lift   = 0.08f,
                  bool               fill   = true)
    {
        if (poly.size() < 3)
        {
            return;
        }
        glm::vec3 lo{1e30f}, hi{-1e30f};
        bool      allHead = true;
        for (const auto& p : poly)
        {
            lo      = glm::min(lo, p.rest);
            hi      = glm::max(hi, p.rest);
            allHead = allHead && glm::distance(p.rest, centre) < radius;
        }
        if (allHead)
        {
            paintZone(poly, num, region, lift, fill);
            return;
        }
        if (glm::distance(glm::clamp(centre, lo, hi), centre) >= radius)
        {
            outside(poly);
            return;
        }
        glm::vec3 normal{0.f};
        for (za::SizeT i = 1; i + 1 < poly.size() && glm::length(normal) < 1e-6f; ++i)
        {
            normal = glm::cross(poly[i].rest - poly[0].rest, poly[i + 1].rest - poly[0].rest);
        }
        const float len = glm::length(normal);
        if (len < 1e-6f)
        {
            outside(poly);
            return;
        }
        normal /= len;
        const float d = glm::dot(poly[0].rest - centre, normal);
        if (za::fabs(d) >= radius)
        {
            outside(poly);
            return;
        }
        const glm::vec3 circle = centre + normal * d;
        const float     r      = za::sqrt(za::max(0.f, radius * radius - d * d));
        const glm::vec3 axis   = glm::normalize(
            glm::cross(normal, za::fabs(normal.z) < .9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f}));
        const glm::vec3 side      = glm::cross(normal, axis);
        ZonePolygon     remaining = poly, in, out;
        constexpr int   sides     = 64;
        using geom::pi;
        const float apothem = r * za::cos(pi / sides);
        for (int i = 0; i < sides && remaining.size() >= 3; ++i)
        {
            const float     angle = 2.f * pi * (i + 0.5f) / sides;
            const glm::vec3 n     = axis * za::cos(angle) + side * za::sin(angle);
            splitZone(remaining, n, glm::dot(circle, n) + apothem, in, out);
            outside(out);
            remaining.swap(in);
        }
        paintZone(remaining, num, region, lift, fill);
    }

    // The melee's beheading zone (QC VR_Decap_MeleeZone, magenta): an upright capsule from `bottom` to `top`
    // (standing-pose coordinates, as the head's sphere) of `radius`. Above its top, the top's sphere; below its bottom,
    // the bottom's; between, the upright cylinder (a 64-sided prism inside it, as headZone's circle).
    // VR_Decap_OnMeleeHead tests a point on the model as drawn mapped to its standing pose (hitmodel_rest), so this is
    // the part of the model, as it moves, that a slash beheads at.
    template <class Outside>
    void capsuleZone(const ZonePolygon& poly,
                     int                num,
                     const glm::vec3&   bottom,
                     const glm::vec3&   top,
                     float              radius,
                     Outside&&          outside,
                     float              lift,
                     bool               fill)
    {
        ZonePolygon above, rest, below, middle;
        splitZone(poly, {0.f, 0.f, 1.f}, top.z, rest, above);
        splitZone(rest, {0.f, 0.f, -1.f}, -bottom.z, middle, below);
        headZone(above, num, top, radius, outside, 4, lift, fill);
        headZone(below, num, bottom, radius, outside, 4, lift, fill);
        constexpr int sides = 64;
        using geom::pi;
        const float apothem   = radius * za::cos(pi / sides);
        ZonePolygon remaining = middle, in, out;
        for (int i = 0; i < sides && remaining.size() >= 3; ++i)
        {
            const float     angle = 2.f * pi * (i + 0.5f) / sides;
            const glm::vec3 n{za::cos(angle), za::sin(angle), 0.f};
            splitZone(remaining, n, glm::dot(top, n) + apothem, in, out);
            outside(out);
            remaining.swap(in);
        }
        paintZone(remaining, num, 4, lift, fill);
    }

    // Positional damage's regions on a triangle (QC PositionalPointRegion) outside the head sphere's claim: its body
    // part `part` (cornersRegion) when known, an arm's or a leg's whole; else (and for the torso's, under the head
    // sphere with priority off) by place: out at its sides (`lateral`) the arms, below its origin the legs.
    void bodyZones(const ZonePolygon& poly, int num, float lateral, const glm::vec3& head, float radius, bool priority, int part)
    {
        if (part == VR_REGION_ARM || part == VR_REGION_LEG)
        {
            paintZone(poly, num, part);
            return;
        }
        if (part != VR_REGION_NONE)
        {
            if (priority)
            {
                paintZone(poly, num, 0);
            }
            else
            {
                headZone(poly, num, head, radius, [&](const ZonePolygon& p) { paintZone(p, num, 0); });
            }
            return;
        }
        ZonePolygon left, central, right, upper, lower, middle;
        splitZone(poly, {0.f, -1.f, 0.f}, lateral, central, left);
        splitZone(central, {0.f, 1.f, 0.f}, lateral, middle, right);
        paintZone(left, num, 2);
        paintZone(right, num, 2);
        splitZone(middle, {0.f, 0.f, -1.f}, 0.f, upper, lower);
        paintZone(lower, num, 3);
        if (priority)
        {
            paintZone(upper, num, 0);
        }
        else
        {
            headZone(upper, num, head, radius, [&](const ZonePolygon& p) { paintZone(p, num, 0); });
        }
    }

    // Each triangle of entity `num`'s model as drawn (`e`), its corners in its standing pose and as drawn: `each(triangle)`.
    // False: it isn't a precise hits target drawn now (its zones are drawn as boxes and spheres where it stands).
    template <class Each>
    bool drawnZoneTriangles(int num, const entity_t& e, Each&& each)
    {

        za::Vector<glm::vec3> drawn;
        if (e.msgtime != cl.mtime[0] || !modelcollide::drawnTriangles(e, num, drawn))
            return false;
        return qvr::localpose::host().hits.standingTriangles(num,
                                                             e.model,
                                                             drawn,
                                                             [&](const ZonePolygon& triangle, int part)
        {
            for (const auto& vertex : triangle)
                for (int axis = 0; axis < 3; ++axis)
                    zonePoseHash = (zonePoseHash ^ ZA_BIT_CAST(za::U32, vertex.drawn[axis])) * 16777619u;
            each(triangle, part);
        });
    }

    bool animatedZones(const Zone& body, const Zone& head, const entity_t& e)
    {
        const bool priority = vr_hit_head_priority.value != 0;
        zoneSampling        = true;
        const bool drawn    = drawnZoneTriangles(body.num,
                                                 e,
                                                 [&](const ZonePolygon& triangle, int part)
        {
            zonePart           = part;
            const auto outside = [&](const ZonePolygon& p)
            { bodyZones(p, body.num, body.hi.y, head.lo, head.radius, priority, part); };
            if (priority)
            {
                headZone(triangle, body.num, head.lo, head.radius, outside);
            }
            else
            {
                outside(triangle);
            }
        });
        zoneSampling        = false;
        zonePart            = VR_REGION_NONE;
        zoneModels += drawn ? 1 : 0;
        return drawn;
    }

    // The melee beheading zone `decap` (4) painted on the model as drawn: Decapitation (`alone`) fills it, and the head's
    // sphere `head` (if any: shots' and thrown axes') over it; Both outlines it over positional damage's regions.
    bool animatedDecap(const Zone& decap, const Zone* head, const entity_t& e, bool alone)
    {
        const auto none  = [](const ZonePolygon&) {};
        const bool drawn = drawnZoneTriangles(decap.num,
                                              e,
                                              [&](const ZonePolygon& triangle, int)
        {
            capsuleZone(triangle, decap.num, decap.lo, decap.hi, decap.radius, none, alone ? 0.08f : 0.16f, alone);
            if (alone && head)
            {
                headZone(triangle, decap.num, head->lo, head->radius, none, 1, 0.16f, true);
            }
        });
        zoneDecapModels += drawn ? 1 : 0;
        return drawn;
    }
    [[nodiscard]] bool isPlayerNum(int num)
    {
        return num >= 1 && num <= za::min(cl.maxclients, MAX_SCOREBOARD);
    }

    // (bots4) A client's rebuild: each other player drawn here, his zones on his entity as drawn (the box path below
    // turns them with its yaw), as the QC lays them out from his box.
    void playerZones(za::Vector<Zone>& out, const za::Array<bool, MAX_SCOREBOARD + 1>& shaped)
    {
        const float w = playerMaxs.x - playerMins.x, side = w * 0.35f, outer = w * 0.75f;
        for (int e = 1; isPlayerNum(e); e++)
        {
            if (e == cl.viewentity || !mpavatar::drawnNow(e) || shaped[static_cast<za::SizeT>(e)])
            {
                continue;
            }
            out.pushBack(Zone{e, 0, {playerMins.x, -side, 0.f}, {playerMaxs.x, side, playerMaxs.z}, 0.f});
            out.pushBack(Zone{e, 3, {playerMins.x, -side, playerMins.z}, {playerMaxs.x, side, 0.f}, 0.f});
            out.pushBack(Zone{e, 2, {playerMins.x, side, playerMins.z}, {playerMaxs.x, outer, playerMaxs.z}, 0.f});
            out.pushBack(Zone{e, 2, {playerMins.x, -outer, playerMins.z}, {playerMaxs.x, -side, playerMaxs.z}, 0.f});
            out.pushBack(Zone{e, 1, playerHead, playerHead, playerHeadRadius});
        }
    }

    // (hitzones) Each other player's shape (vr_playerhit.cpp) as zones on his entity as drawn: a host the server's
    // shape (at the server's origin), a client its rebuild; the zones in his entity's frame (the drawing below turns
    // them back with his drawn yaw and place). `shaped`: who has one.
    void playerShapeZones(bool client, za::Vector<Zone>& out, za::Array<bool, MAX_SCOREBOARD + 1>& shaped)
    {
        for (int e = 1; isPlayerNum(e) && e < cl.num_entities; e++)
        {
            if (e == cl.viewentity)
            {
                continue;
            }
            playerhit::Shape s;
            glm::vec3        origin{0.f};
            if (client)
            {
                if (!playerhit::clientShape(e, s))
                {
                    continue;
                }
                origin = glm::vec3{cl_entities[e].origin[0], cl_entities[e].origin[1], cl_entities[e].origin[2]};
            }
            else
            {

                if (!qvr::localpose::host().hits.hostedShape(e, s, origin))
                    continue;
            }
            shaped[static_cast<za::SizeT>(e)] = true;
            const float     yaw               = cl_entities[e].angles[1] * (3.14159265f / 180.f);
            const glm::vec3 f{za::cos(yaw), za::sin(yaw), 0.f}, l{-f.y, f.x, 0.f};
            const auto      local = [&](const glm::vec3& p)
            {
                const glm::vec3 d = p - origin;
                return glm::vec3{glm::dot(d, f), glm::dot(d, l), d.z};
            };
            for (int i = 0; i < s.n; i++)
            {
                const playerhit::Capsule& c = s.c[i];
                out.pushBack(Zone{e, c.zone, local(c.a), local(c.b), c.r});
            }
        }
    }
    bool playerZonesDrawn(int ent, int& count, glm::vec3& head)
    {
        if (!isPlayerNum(ent) || shown[static_cast<za::SizeT>(ent)].frame < host_framecount - 1)
        {
            return false;
        }
        count = shown[static_cast<za::SizeT>(ent)].count;
        head  = shown[static_cast<za::SizeT>(ent)].head;
        return true;
    }

    void zonesDraw()
    {
        zoneSamples.clear();
        zoneModels = zoneFallbacks = zoneDecapModels = 0;
        zonePieces                                   = {};
        zonePoseHash                                 = 2166136261u;
        if (!vr_debug_hitzones.value)
        {
            return;
        }
        // (bots4) A client (no server here): the other players' zones rebuilt from their entities as drawn (the
        // monsters' need the server's QC: the host's alone).
        const bool       client = !svstatus::local().active && cls.state == ca_connected && !cls.demoplayback;
        za::Vector<Zone> rebuilt;
        // (hitzones) The players' shapes (vr_playerhit.cpp: what shots meet of them), the host's the server's, a client's
        // its rebuild from the same avatars; a player with none keeps his box's zones (the QC's, a client's playerZones).
        za::Array<bool, MAX_SCOREBOARD + 1> shaped{};
        if (static_cast<int>(vr_debug_hitzones.value) != 2 && cls.state == ca_connected && !cls.demoplayback)
        {
            playerShapeZones(client, rebuilt, shaped);
        }
        if (client && static_cast<int>(vr_debug_hitzones.value) != 2)
        {
            playerZones(rebuilt, shaped);
        }
        // (Stale: the option just turned off, a map change, the QC sending none; a frame's zones last a 0.25 s at most.)
        else if (const auto* current = qvr::localpose::host().hits.recentZones())
        {
            for (const Zone& z : *current)
            {
                if (!isPlayerNum(z.num) || !shaped[static_cast<za::SizeT>(z.num)])
                {
                    rebuilt.pushBack(z);
                }
            }
        }
        if (rebuilt.empty())
        {
            return;
        }
        const za::Vector<Zone>& list      = rebuilt;
        static constexpr int    ringSteps = 24;
        constexpr float         width     = 0.2f;
        // One colored animated surface per entity. The QC supplies its actual head centre/radius and body side threshold.
        // (Not a player's: player.mdl is not what is drawn of him; his zones are outlined on his box, below.)
        za::Vector<int> animated;
        if (static_cast<int>(vr_debug_hitzones.value) != 2)
        {
            for (const Zone& body : list)
            {
                if (body.zone != 0 || body.num <= 0 || body.num >= cl.num_entities || isPlayerNum(body.num))
                {
                    continue;
                }
                const entity_t& e = cl_entities[body.num];
                if (!e.model || e.msgtime != cl.mtime[0])
                {
                    continue;
                }
                for (const Zone& head : list)
                {
                    if (head.num == body.num && head.zone == 1)
                    {
                        if (animatedZones(body, head, e))
                        {
                            animated.pushBack(body.num);
                        }
                        else
                        {
                            ++zoneFallbacks;
                        }
                        break;
                    }
                }
            }
        }
        // The melee's beheading zone (4) on the animated surface too, as the melee tests it (VR_Decap_OnMeleeHead: the
        // point struck mapped to the standing pose); Decapitation alone: with the head's sphere (1) over it.
        const bool      decapAlone = static_cast<int>(vr_debug_hitzones.value) == 2;
        za::Vector<int> decapAnimated;
        for (const Zone& decap : list)
        {
            if (decap.zone != 4 || decap.num <= 0 || decap.num >= cl.num_entities)
            {
                continue;
            }
            const entity_t& e = cl_entities[decap.num];
            if (!e.model || e.msgtime != cl.mtime[0])
            {
                continue;
            }
            const Zone* head = nullptr;
            for (const Zone& h : list)
            {
                head = !head && h.num == decap.num && h.zone == 1 ? &h : head;
            }
            if (animatedDecap(decap, decapAlone ? head : nullptr, e, decapAlone))
            {
                decapAnimated.pushBack(decap.num);
            }
        }
        for (const Zone& z : list)
        {
            const auto in = [&](const za::Vector<int>& nums)
            { return za::anyOf(nums.begin(), nums.end(), [&](int num) { return num == z.num; }); };
            if (z.zone != 4 && in(animated))
            {
                continue;
            }
            if ((z.zone == 4 || (decapAlone && z.zone == 1)) && in(decapAnimated))
            {
                continue;
            }
            if (z.num <= 0 || z.num >= cl.num_entities)
            {
                continue;
            }
            // (bots4) A player (a bot, a human): not the viewer's own; his entity's model may be none (his avatar is drawn).
            const bool      player = isPlayerNum(z.num);
            const entity_t& ent    = cl_entities[z.num];
            if ((!player && !ent.model) || ent.msgtime != cl.mtime[0] || (player && z.num == cl.viewentity))
            {
                continue;
            }
            // On the entity as drawn (the client's lerped place and yaw), as positional damage turns its zones.
            const float     yaw = ent.angles[1] * (3.14159265f / 180.f);
            const glm::vec3 f{za::cos(yaw), za::sin(yaw), 0.f}, l{-f.y, f.x, 0.f}, u{0.f, 0.f, 1.f};
            const glm::vec3 o{ent.origin[0], ent.origin[1], ent.origin[2]};
            const auto      at = [&](const glm::vec3& p) { return o + f * p.x + l * p.y + u * p.z; };
            if (player)
            {
                PlayerZonesShown& s = shown[static_cast<za::SizeT>(z.num)];
                if (s.frame != host_framecount)
                {
                    s = PlayerZonesShown{host_framecount, 0, glm::vec3{0.f}};
                }
                s.count++;
                s.head = z.zone == 1 ? at(z.hi) : s.head;
            }
            const glm::vec4 c = zoneColours[static_cast<za::SizeT>(za::clamp(z.zone, 0, 4))];
            if (z.radius <= 0.f)
            {
                za::Array<glm::vec3, 8> k{};
                for (int i = 0; i < 8; i++)
                {
                    k[static_cast<za::SizeT>(i)] = at(
                        glm::vec3{(i & 1) ? z.hi.x : z.lo.x, (i & 2) ? z.hi.y : z.lo.y, (i & 4) ? z.hi.z : z.lo.z});
                }
                static constexpr za::Array<int, 24> edges{0, 1, 2, 3, 4, 5, 6, 7, 0, 2, 1, 3,
                                                          4, 6, 5, 7, 0, 4, 1, 5, 2, 6, 3, 7};
                for (za::SizeT e = 0; e < edges.size(); e += 2)
                {
                    zoneLine(k[static_cast<za::SizeT>(edges[e])], k[static_cast<za::SizeT>(edges[e + 1])], width, c, c);
                }
                continue;
            }
            // A capsule (lo below, hi above; a sphere when they meet): a ring round each end and its middle's, the
            // upright rings at each end (their halves away from the other end), and the sides between.
            const glm::vec3 top = at(z.hi), bottom = at(z.lo);
            const float     r = z.radius;
            const auto ring = [&](const glm::vec3& centre, const glm::vec3& a, const glm::vec3& b, float from, float to)
            {
                for (int i = 0; i < ringSteps; i++)
                {
                    const float t0 = from + (to - from) * static_cast<float>(i) / ringSteps;
                    const float t1 = from + (to - from) * static_cast<float>(i + 1) / ringSteps;
                    zoneLine(centre + (a * za::cos(t0) + b * za::sin(t0)) * r,
                             centre + (a * za::cos(t1) + b * za::sin(t1)) * r,
                             width,
                             c,
                             c);
                }
            };
            using geom::pi;
            // (hitzones: along its own axis, a limb's slanted; upright: the entity's frame as before)
            glm::vec3 ax = u, s1 = f, s2 = l;
            if (glm::distance(top, bottom) > 0.01f)
            {
                ax = glm::normalize(top - bottom);
                s1 = glm::cross(ax, za::abs(ax.z) < 0.9f ? u : f);
                s1 = glm::normalize(s1);
                s2 = glm::cross(ax, s1);
            }
            ring(top, s1, s2, 0.f, 2.f * pi);
            ring(top, s1, ax, 0.f, pi);
            ring(top, s2, ax, 0.f, pi);
            ring(bottom, s1, s2, 0.f, 2.f * pi);
            ring(bottom, s1, ax, pi, 2.f * pi);
            ring(bottom, s2, ax, pi, 2.f * pi);
            if (glm::distance(top, bottom) > 0.01f)
            {
                ring((top + bottom) * 0.5f, s1, s2, 0.f, 2.f * pi);
                for (const glm::vec3& side : {s1, -s1, s2, -s2})
                {
                    zoneLine(top + side * r, bottom + side * r, width, c, c);
                }
            }
        }
    }
};
seat::PerSeat<Painter, seat::Lifetime::Client, seat::Replication::Local> painters{"hit zones"};
Painter&                                                                 painter()
{
    return painters.get(seat::currentCtx({}));
}
} // namespace
void zonesDraw()
{
    painter().zonesDraw();
}
bool playerZonesDrawn(int ent, int& count, glm::vec3& head)
{
    return painter().playerZonesDrawn(ent, count, head);
}
const ZoneReport& detail::zoneReport()
{
    return painter();
}
} // namespace qvr::hitmodel
extern "C" int VR_DrawnLerpWatching()
{
    return qvr::localpose::host().hits.watchedFrame().num > 0;
}

extern "C" void VR_DrawnLerpSample(const entity_t* e, int pose1, int pose2, float blend, const float* origin, const float* angles)
{
    using namespace qvr::hitmodel;
    const auto& watch = qvr::localpose::host().hits.watchedFrame();
    const int   num   = watch.num;
    if (num <= 0 || num >= cl_max_edicts || e != &cl_entities[num])
        return;
    const double time = cl.time;
    if (time == watch.lastTime)
        return;
    DrawnLerp drawn;
    drawn.pose1  = pose1;
    drawn.pose2  = pose2;
    drawn.blend  = blend;
    drawn.origin = {origin[0], origin[1], origin[2]};
    drawn.angles = {angles[0], angles[1], angles[2]};
    DrawnLerp armour;
    if (clientLerp(const_cast<entity_t*>(e), armour))
        qvr::localpose::host().hits.sampleDraw(num, time, drawn, armour, qvr::animsmooth::capturedPoints);
}
