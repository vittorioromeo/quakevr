// The client keeps each rope's last points and draws them as a coil::Cord (a plain cable for a rope, the magnetic
// holsters' chain of links for a chain), through a Catmull-Rom curve over the points.

#include "vr_seat_observations.hpp"
#include "vr_svstatus.hpp"

#include "vr_climbrope.hpp"
#include "vr_climbrope_wire.hpp"
#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vector_relational.hpp>
#include <glm/ext/scalar_constants.hpp>
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "edict.h"
#include "console.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "glquake.h"
#include "host.h"
#include "net.h"
#include "sys.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memset.hpp"
#include "vr_hands.hpp"

#include "vr_avatar.hpp"
#include "vr_body.hpp"
#include "vr_box3d.hpp"
#include "vr_climb.hpp"
#include "vr_coil.hpp"
#include "cvars/vr_cvars_box3d.hpp"
#include "cvars/vr_cvars_climb.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_rope.hpp"
#include "vr_fatigue.hpp"
#include "vr_flatmove.hpp"
#include "vr_flatplay.hpp"
#include "vr_flattp.hpp"
#include "vr_geom_closest.hpp"
#include "vr_handrig.hpp"
#include "vr_hull.hpp"
#include "vr_deform.hpp"
#include "vr_geomod.hpp"
#include "vr_gfx.hpp"
#include "vr_mem.hpp"
#include "vr_move.hpp"
#include "vr_nav.hpp"
#include "vr_physsound.hpp"
#include "vr_profile.hpp"
#include "vr_protocol.hpp"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_client.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_body.hpp"
#include "tunables/vr_tunables_rope.hpp"
#include "vr_random.hpp"
#include "vr_units.hpp"
#include "vr_verlet.hpp"
#include "vr_view.hpp"
#include "vr_worldcells.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_api_proto.h"
#include "vr_api_phys.h"
#include "vr_attach.hpp"
#include "vr_axestick.hpp"
#include "vr_blade.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_weapons.hpp"
#include <box3d/collision.h>

using namespace qvr;

#include "vr_climbrope_observations.hpp"
#include "vr_climbrope_shape.hpp"
using namespace qvr::climbrope::shape;
namespace qvr::climbrope::observation
{
glm::vec3 eye();


struct ViewScratch
{
    za::Vector<glm::vec3>     smooth; // the client's curve through a rope's points
    za::Vector<float>         braid;  // (ropephys) the braid's place along it at each of them (braidNodes)
    za::Vector<gfx::TubeRing> rings;

    auto members()
    {
        return mem::list(smooth, braid, rings);
    }
};
// seat-shared: transient curve and GPU upload buffers
mem::Scratch<ViewScratch> scratch{"climbrope.view"};
struct ClientRope : Replica
{
    za::Vector<glm::vec3> prev;  // the message's before (P3: drawn between the two, as the entities are: shownOf)
    za::Vector<glm::vec3> shown; // the points as drawn this frame
    double                msgTime{-1.0};   // the server's time of the message that last sent it (cl.mtime[0] then)
    double                shownTime{-1.0}; // the client time it was made for (-1: to make again)
    // (ropephys) each piece's longest length seen while it had this many points: the braid's and links' place along it
    // (braidNodes) only when the server sent no rest lengths (chainbunch3: a chain's piece does stretch past its rest,
    // and this then kept its links squeezed in for good)
    za::Vector<float> pieceMost;
    // (chainbunch3) Its pieces' rest lengths as the server sent them (QVR_SVC_ROPEREST) for `restPoints` points: used
    // in place of pieceMost while it has that many (pieceMost only for a demo or server without them).
    za::Vector<float> rest;
    za::SizeT         restPoints{0};
    bool              pole{false}, metal{false}; // (ropes7) a climbing pole, of metal or wood
    bool           monkey{false}; // (ropes7) traversed hanging under it: the legs hang (vr_avatar_climb.cpp ropeFoot)
    coil::Cord     cord;
    gfx::TubeBatch batch;
    int            sides{0};
    // (ropefray) Its cut ends' faces (the server's Rope::face: [0] its first point's, [1] its last's; zero: not cut),
    // and each cut end's loose fibres' sway: where the end was drawn last, its speed smoothed, and when (cl.time).
    glm::vec3 endWas[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 sway[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    double    swayTime{-1.0};
    // (ropephys2) A loose rope carried (QVR_SVC_ROPECARRY): the carrier's client slot (-1: none), hand, point
    int carrySlot{-1}, carryHand{0}, carryPoint{0};
    // (ropevr2) Your own carried piece: its points between the messages (shown before throughFist), the drawn fist they
    // were last put through (made again whenever the fist moved: the hands are placed after the frame's first ask), and
    // its points as last built for drawing (vr_rope_touch_test's walk and turns).
    za::Vector<glm::vec3> lerped;
    glm::vec3             fistAt{0.f}, fistDir{0.f};
    bool                  fistSet{false};
    float                 fistWay{0.f}; // (ropecut) its run's way along the drawn channel, kept (0: not taken)
    int                   fistWayPoint{-1};
};

DrawStats drawStats; // seat-shared: the client's
// (idlecost) A rope further than this many times its thickness is not drawn: under a third of a pixel across at a
// headset's 20-25 pixels a degree (a 1.5 thick rope past 6000 units, a 3 thick pole past 12000).
constexpr float drawFarPerThickness = 4000.f;
// seat-shared: the ropes drawn, from the server: the client world's effects (phase 7)
ankerl::unordered_dense::map<int, ClientRope> clientRopes;
// seat-shared: with clientRopes
int builtFrame = -1;
bool boxHullReady = false; // seat-shared: the world's box hull, made once // (ropes8d) world.c's box hull made on a remote client (clientSolidTrace)
// (toolpreview) The client's ghost rope: the toolgun's preview of the rope it would make (ghostPlaced, ghostStrung),
// drawn see-through as the real one is (drawOpaque) while it is set each frame.
constexpr float ghostAlpha = 0.45f; // (as the ladders' ghost, vr_ladders.cpp)
struct GhostRope
{
    ClientRope rope;
    int        frame{-1}; // host_framecount it was set
    int        built{-1}; // host_framecount its rings were built
};
// split15: each seat's (seat::Part::ClimbRope): cl.time a hand was last drawn on a rope (ropes14; clientSolidTrace:
// the let-go's pass)
struct SeatRope
{
    GhostRope preview;
    double    clientHeldAt = -1.0;
};
seat::Seat& ropeSeat()
{
    return seat::current();
}
[[nodiscard]] SeatRope& seatRope()
{
    return seat::part<SeatRope>(ropeSeat(), seat::Part::ClimbRope);
}
const glm::vec3 keyLight = glm::normalize(glm::vec3{0.3f, 0.2f, 1.f}); // (the magnetic holsters' chains')

mem::Reset handReset{"rope hand",
                     mem::ResetEvent::ClientState,
                     mem::ResetPhase::State,
                     [](const SeatCtx& ctx)
{ ctx.mutableSeat().parts[static_cast<int>(seat::Part::ClimbRope)] = {}; }}; // seat-shared: registration

void clientReset()
{
    clientRopes.clear();
}

// seat-shared: a reset hook
mem::Reset clientStateReset{"climbrope", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &clientReset};

// (ropephys2, his VR note 2026-12-04: a loose piece "should [...] use the same pose as when you're climbing it [...]
// The part of the rope that you grabbed should sit straight in the middle of the hand") A loose rope your own hand
// carries, as drawn: its carried point in the drawn fist's middle and the points either side along its grip channel
// (the server lays them so off the hand it has, a tick old: drawn on the hand as drawn, not a tick behind it), the next
// ones eased half way to their line.
// (ropevr2, his VR note 2026-12-04: "if I move with the thumbstick or rotate with the thumbstick, it lags behind the
// right hand") The server lays the piece off his hand as it was a tick or so off the drawn one (behind it turning,
// ahead of it walking in the mock): the piece was drawn that tick's move off the fist. Each point is moved on by its
// own last move (the last two messages') for as long as the carried point takes to reach the drawn fist at its own (its
// share of a tick, either way, at most two): a part hanging from the hand goes with it, a part swinging swings on, a
// part lying still on the floor stays; then put through the fist as before.
bool ownCarried(const ClientRope& c)
{
    const za::SizeT n = c.lerped.size();
    const int       k = c.carryPoint;
    if (c.carrySlot < 0 || c.carrySlot != cl.viewentity - 1 || n < 2 || k < 0 || static_cast<za::SizeT>(k) >= n)
    {
        return false;
    }
    glm::vec3 climbAt, climbUp;
    float     climbThick = 0.f, climbWeight = 0.f;
    return !(climb::ropeLine(c.carryHand, climbAt, climbUp, climbThick, climbWeight) && climbWeight > 0.f);
}

void throughFist(ClientRope& c, const glm::vec3& centre, const glm::vec3& dir, bool moved)
{
    const za::SizeT n = c.shown.size();
    const za::SizeT j = static_cast<za::SizeT>(c.carryPoint);
    if (n < 2 || j >= n)
    {
        return;
    }
    // The ticks the carried point is off the drawn fist at its last move, each point moved on by its own for them
    const bool      moves = moved && c.prev.size() == n && c.p.size() == n;
    const glm::vec3 vk    = moves ? c.p[j] - c.prev[j] : glm::vec3{0.f};
    const float     vk2   = glm::dot(vk, vk);
    const float     ticks = vk2 > 1e-6f ? za::clamp(glm::dot(centre - c.shown[j], vk) / vk2, -2.f, 2.f) : 0.f;
    const float most = 1.5f * za::sqrt(vk2) * za::fabs(ticks); // (a point never led past half again the fist's lead:
                                                               // a fold flipping on the floor isn't run on)
    for (za::SizeT i = 0; ticks != 0.f && i < n; i++)
    {
        const glm::vec3 on  = (c.p[i] - c.prev[i]) * ticks;
        const float     len = glm::length(on);
        c.shown[i] += len > most ? on * (most / len) : on;
    }
    if (c.fistWay == 0.f || c.fistWayPoint != c.carryPoint) // (ropecut: taken once, kept: as the server's carryWay)
    {
        const glm::vec3 next = j + 1 < n ? c.shown[j + 1] - c.shown[j] : c.shown[j] - c.shown[j - 1];
        c.fistWay            = glm::dot(next, dir) >= 0.f ? 1.f : -1.f;
        c.fistWayPoint       = c.carryPoint;
    }
    const float     sign = c.fistWay;
    const glm::vec3 was  = c.shown[j];
    c.shown[j]           = centre;
    for (int side = -1; side <= 1; side += 2)
    {
        const za::SizeT a = side < 0 ? j - 1 : j + 1; // (j - 1 wraps past n at 0)
        if (a >= n)
        {
            continue;
        }
        // (ropecut: no longer laid rigid along the channel) As the server has it about the carried point, moved with it
        // to the fist and kept within carryBendMost of the drawn channel; the next one moved half as far.
        const glm::vec3 from  = c.shown[a];
        const glm::vec3 moved = centre + (from - was);
        c.shown[a]            = coneLimit(centre,
                                          moved,
                                          dir * (sign * static_cast<float>(side)),
                                          seatobs::fixture().rope.rigid ? 0.f : carryBendMost);
        const za::SizeT b     = side < 0 ? a - 1 : a + 1;
        if (b < n)
        {
            c.shown[b] += (c.shown[a] - from) * 0.5f;
        }
    }
}

// The client's rope as drawn this frame (and held, the climbers' feet round it): between the last two messages' points
// as the entities are drawn (CL_LerpPoint's fraction: the server's time between them), so a player hanging on it, drawn
// there too, stays on it as it swings (P3, ROPES.md "Multiplayer"); a rope the latest message didn't move stands as
// sent. Made again whenever the client's time moved (ropes5: it was kept a host frame, and the frame's first ask can
// come before its time moves on (the server's tick), so a client drawing faster than the server drew it a tick at a
// time: the hands on it shook).
const za::Vector<glm::vec3>& shownOf(ClientRope& c)
{
    const double span = cl.mtime[0] - cl.mtime[1];
    const bool   lerp = c.msgTime == cl.mtime[0] && c.prev.size() == c.p.size() && span > 1e-4 && span < 0.25;
    if (c.shownTime != cl.time)
    {
        c.shownTime   = cl.time;
        const float f = lerp ? static_cast<float>(za::clamp((cl.time - cl.mtime[1]) / span, 0.0, 1.0)) : 1.f;
        c.lerped.resize(c.p.size());
        for (za::SizeT i = 0; i < c.p.size(); i++)
        {
            c.lerped[i] = lerp ? glm::mix(c.prev[i], c.p[i], f) : c.p[i];
        }
        c.shown   = c.lerped;
        c.fistSet = false;
    }
    // (ropevr2) Your own carried piece through the fist as drawn now: again once the hands were placed this frame
    glm::vec3 centre, dir;
    if (ownCarried(c) && view::drawnGripChannel(c.carryHand, centre, dir) &&
        (!c.fistSet || centre != c.fistAt || dir != c.fistDir))
    {
        c.shown   = c.lerped;
        c.fistAt  = centre;
        c.fistDir = dir;
        c.fistSet = true;
        throughFist(c, centre, dir, lerp);
    }
    return c.shown;
}

// The client's curve through the points: each piece cut in four along a Catmull-Rom spline.
void smoothInto(const za::Vector<glm::vec3>& p, za::Vector<glm::vec3>& out)
{
    out.clear();
    const za::SizeT n    = p.size();
    constexpr int   cuts = 4;
    for (za::SizeT j = 0; j + 1 < n; j++)
    {
        const glm::vec3  p0 = j > 0 ? p[j - 1] : 2.f * p[j] - p[j + 1];
        const glm::vec3& p1 = p[j];
        const glm::vec3& p2 = p[j + 1];
        const glm::vec3  p3 = j + 2 < n ? p[j + 2] : 2.f * p[j + 1] - p[j];
        for (int c = 0; c < cuts; c++)
        {
            const float t = static_cast<float>(c) / cuts, t2 = t * t, t3 = t2 * t;
            out.pushBack(0.5f * ((2.f * p1) + (-p0 + p2) * t + (2.f * p0 - 5.f * p1 + 4.f * p2 - p3) * t2 +
                                 (-p0 + 3.f * p1 - 3.f * p2 + p3) * t3));
        }
    }
    if (n)
    {
        out.pushBack(p[n - 1]);
    }
}

// (ropecut, his VR note 2026-12-05: "The only part that should be straight is the part that it's in the hand") Your
// own carried piece's curve (`out`, smoothInto's through `p`) on the pieces either side of its carried point (drawn in
// the fist, throughFist): a Hermite curve leaving the fist along its channel, then bending to its neighbours' (the
// spline's own turn at the fist was set by its neighbours alone, which now hang off the channel).
void fistCurve(const ClientRope& c, const za::Vector<glm::vec3>& p, za::Vector<glm::vec3>& out)
{
    constexpr int   cuts = 4; // (smoothInto's)
    const za::SizeT n    = p.size();
    const za::SizeT j    = static_cast<za::SizeT>(c.carryPoint);
    if (!c.fistSet || n < 2 || j >= n || out.size() != (n - 1) * cuts + 1)
    {
        return;
    }
    const glm::vec3 next    = j + 1 < n ? p[j + 1] - p[j] : p[j] - p[j - 1];
    const float     sign    = c.fistWay != 0.f ? c.fistWay : (glm::dot(next, c.fistDir) >= 0.f ? 1.f : -1.f);
    const glm::vec3 way     = c.fistDir * sign;
    const auto      tangent = [&](za::SizeT i) // (smoothInto's at point i: its ends' phantom points)
    {
        const glm::vec3 d = p[i + 1 < n ? i + 1 : i] - p[i > 0 ? i - 1 : i];
        return i > 0 && i + 1 < n ? d * 0.5f : d;
    };
    for (int side = -1; side <= 1; side += 2)
    {
        const za::SizeT a = side < 0 ? j - 1 : j + 1; // (j - 1 wraps past n at 0)
        if (a >= n)
        {
            continue;
        }
        // The cut next to the fist straight along its channel (a quarter piece: the fist's width or so), then a Hermite
        // curve from there to the neighbour, leaving along the channel and meeting the neighbour's own turn.
        const za::SizeT lo     = za::min(a, j);
        const float     len    = glm::distance(p[lo], p[lo + 1]);
        const float     rest   = static_cast<float>(cuts - 1) / cuts; // (of the piece past the straight cut)
        const glm::vec3 inFist = p[j] + way * (static_cast<float>(side) * len / cuts);
        const glm::vec3 a0 = lo == j ? inFist : p[lo], a1 = lo == j ? p[lo + 1] : inFist;
        const glm::vec3 m0                        = (lo == j ? way * len : tangent(lo)) * rest;
        const glm::vec3 m1                        = (lo == j ? tangent(lo + 1) : way * len) * rest;
        out[lo * cuts + (lo == j ? 1 : cuts - 1)] = inFist;
        for (int k = 1; k < cuts - 1; k++)
        {
            const float t = static_cast<float>(k) / (cuts - 1), t2 = t * t, t3 = t2 * t;
            out[lo * cuts + static_cast<za::SizeT>(lo == j ? k + 1 : k)] = (2.f * t3 - 3.f * t2 + 1.f) * a0 +
                                                                           (t3 - 2.f * t2 + t) * m0 +
                                                                           (-2.f * t3 + 3.f * t2) * a1 + (t3 - t2) * m1;
        }
    }
}

// (ropephys, his VR note 2026-12-04: "The braiding should be consistent, and the [length] should be consistent") The
// braid's place along `c` (drawn through `p`, its points as shown) at each of smoothInto's points: each piece's rest
// (the server's, QVR_SVC_ROPEREST; else its longest seen: ClientRope::pieceMost), cut in four, so the strands stay on
// the rope's material as it bends or bunches (not slid along by the curve's length changing).
void braidNodes(ClientRope& c, const za::Vector<glm::vec3>& p, za::Vector<float>& out)
{
    out.clear();
    const za::SizeT n = p.size();
    if (n < 2)
    {
        return;
    }
    if (c.pieceMost.size() != n - 1)
    {
        c.pieceMost.assign(n - 1, 0.f);
    }
    constexpr int cuts = 4; // (smoothInto's)
    float         s    = 0.f;
    // (chainbunch3) the server's rest lengths when it sent them for this many points: a piece once stretched is not
    // drawn with its links (or braid) squeezed in for good, as its longest seen did
    const bool haveRest = c.restPoints == n && c.rest.size() == n - 1;
    for (za::SizeT j = 0; j + 1 < n; j++)
    {
        c.pieceMost[j]    = za::max(c.pieceMost[j], glm::distance(p[j], p[j + 1]));
        const float piece = haveRest ? c.rest[j] : c.pieceMost[j];
        for (int k = 0; k < cuts; k++)
        {
            out.pushBack(s + piece * static_cast<float>(k) / cuts);
        }
        s += piece;
    }
    out.pushBack(s);
}

// (ropevr2, his VR note 2026-12-04: the metal pole "needs to be a little bit less blue [...] I like the blue tint, but
// it's a bit overdone, so tone it down") Its blue-steel albedo (0.16 0.23 0.33) eased towards a grey that its shader's
// own bluish steel tint (metalPoleShade's steelTint, about 0.75 0.9 1.15 on average) brings out as grey of the same
// brightness, by vr_rope_pole_blue's share kept: 0.5 halves the blue the pole is drawn with.
[[nodiscard]] glm::vec3 metalPoleAlbedo()
{
    constexpr glm::vec3 blueSteel{0.16f, 0.23f, 0.33f};
    constexpr glm::vec3 shaderTint{0.75f, 0.9f, 1.15f};
    const glm::vec3     drawn = blueSteel * shaderTint;
    const float         grey  = glm::dot(drawn, glm::vec3{0.2126f, 0.7152f, 0.0722f});
    return glm::mix(glm::vec3{grey} / shaderTint, blueSteel, za::clamp(vr_rope_pole_blue.value, 0.f, 1.f));
}

[[nodiscard]] coil::Style styleOf(const ClientRope& c)
{
    coil::Style s;
    const float m = c.thickness / units::metresToUnits(); // across, metres
    if (c.chain)
    {
        s.chain       = true;
        s.anchorFirst = true;
        s.rigid       = true;
        s.wireRadius  = m * 0.16f;
        s.linkLength  = m * 1.3f;
        s.linkWidth   = m * 0.55f;
        s.albedo      = glm::vec3{0.3f, 0.3f, 0.32f};
    }
    else
    {
        s.wireRadius = m * 0.5f;
        // (ropes7, polechainmat) A pole: dark varnished wood, or dark weathered Quake blue-steel iron.
        s.albedo = !c.pole ? glm::vec3{0.42f, 0.32f, 0.2f} : c.metal ? metalPoleAlbedo() : glm::vec3{0.33f, 0.2f, 0.1f};
        s.braid  = !c.pole && vr_rope_braid.value > 0.f; // (ropetex: a rope's strands)
    }
    return s;
}

// (chainlinkanchor) Inspects drawn chain links (9 TubeRings per link: cap, 6 loop rings j=0..5, close, cap) to verify
// top-anchored placement D = (k + 0.5) * pitch, constant link identity (seed/rust/grime), and steady frame without flips.
void wallTestSampleLinks(Links& t, int num, bool baseline)
{
    const auto it = clientRopes.find(num);
    if (it == clientRopes.end() || !it->second.chain || it->second.p.size() < 2)
    {
        return;
    }
    ClientRope&                  c = it->second;
    const za::Vector<glm::vec3>& q = shownOf(c);
    za::Vector<glm::vec3>        sm;
    za::Vector<float>            br;
    za::Vector<gfx::TubeRing>    rings;
    smoothInto(q, sm);
    braidNodes(c, q, br);
    const coil::Style st = styleOf(c);
    coil::Cord        cord;
    cord.shape(sm.data(), sm.size(), st);
    cord.alongNodes(br.data(), br.size());
    int sides = 0;
    if (!cord.build(observation::eye(), rings, sides))
    {
        return;
    }
    constexpr int ringsPerLink = 9;
    const int     nLinks       = cord.links();
    if (nLinks <= 0 || rings.size() != static_cast<za::SizeT>(nLinks * ringsPerLink))
    {
        return;
    }
    const float pitch = st.linkLength * units::metresToUnits();
    if (baseline)
    {
        t.linkPitch = pitch;
        t.linkSeed0.resize(static_cast<za::SizeT>(nLinks));
        t.linkRust0.resize(static_cast<za::SizeT>(nLinks));
        t.linkGrime0.resize(static_cast<za::SizeT>(nLinks));
        for (int k = 0; k < nLinks; k++)
        {
            const gfx::TubeRing& g                  = rings[static_cast<za::SizeT>(k * ringsPerLink + 1)];
            t.linkSeed0[static_cast<za::SizeT>(k)]  = g.along.w;
            t.linkRust0[static_cast<za::SizeT>(k)]  = g.ambient.w;
            t.linkGrime0[static_cast<za::SizeT>(k)] = g.lamp.w;
        }
        return;
    }
    if (t.linkSeed0.empty())
    {
        return;
    }
    t.linkFrames++;
    const int shared = za::min(nLinks, static_cast<int>(t.linkSeed0.size()));
    for (int k = 0; k < shared; k++)
    {
        const gfx::TubeRing& g = rings[static_cast<za::SizeT>(k * ringsPerLink + 1)];
        if (g.along.w != t.linkSeed0[static_cast<za::SizeT>(k)] ||
            g.ambient.w != t.linkRust0[static_cast<za::SizeT>(k)] || g.lamp.w != t.linkGrime0[static_cast<za::SizeT>(k)])
        {
            t.linkIdFlips++;
        }
    }
    // Link 0's midpoint sits at 0.5 * pitch from the top anchor q[0].
    const glm::vec3 mid0 = 0.5f * (glm::vec3{rings[2].mid} + glm::vec3{rings[5].mid});
    const float     d0   = glm::distance(mid0, q[0]);
    t.linkTopDriftMost   = za::max(t.linkTopDriftMost, za::fabs(d0 - 0.5f * t.linkPitch));
}

void wallTestChainLinks(Links& t)
{
    constexpr int ringsPerLink = 9;
    ClientRope    dummy;
    dummy.chain             = true;
    dummy.thickness         = 2.5f;
    const coil::Style st    = styleOf(dummy);
    const float       pitch = st.linkLength * units::metresToUnits();
    const glm::vec3   top{0.f, 0.f, 500.f};
    const glm::vec3   eye{100.f, 0.f, 300.f};
    constexpr int     segs = 25;
    constexpr float   segL = 16.f;

    za::Vector<glm::vec3> pRest(segs + 1);
    za::Vector<float>     restAlong;
    for (int i = 0; i <= segs; i++)
    {
        pRest[static_cast<za::SizeT>(i)] = top - glm::vec3{0.f, 0.f, static_cast<float>(i) * segL};
    }
    za::Vector<glm::vec3> smRest;
    smoothInto(pRest, smRest);
    braidNodes(dummy, pRest, restAlong);

    coil::Cord                cordRest;
    za::Vector<gfx::TubeRing> rRest;
    int                       sides = 0;
    cordRest.shape(smRest.data(), smRest.size(), st);
    cordRest.alongNodes(restAlong.data(), restAlong.size());
    const bool builtRest = cordRest.build(eye, rRest, sides);
    const int  nRest     = cordRest.links();

    auto linkMid = [](const za::Vector<gfx::TubeRing>& r, int k)
    {
        const za::SizeT base = static_cast<za::SizeT>(k * ringsPerLink);
        return 0.5f * (glm::vec3{r[base + 2].mid} + glm::vec3{r[base + 5].mid});
    };
    auto linkSide = [](const za::Vector<gfx::TubeRing>& r, int k)
    {
        const za::SizeT base = static_cast<za::SizeT>(k * ringsPerLink);
        const glm::vec3 d    = glm::vec3{r[base + 3].mid} - glm::vec3{r[base + 1].mid};
        return glm::length(d) > 1e-5f ? glm::normalize(d) : glm::vec3{0.f};
    };

    float restDrift = 0.f;
    float altDotMax = 0.f;
    for (int k = 0; k < nRest && builtRest; k++)
    {
        const float d = (static_cast<float>(k) + 0.5f) * pitch;
        restDrift     = za::max(restDrift, za::fabs(glm::distance(linkMid(rRest, k), top) - d));
        if (k > 0)
        {
            altDotMax = za::max(altDotMax, za::fabs(glm::dot(linkSide(rRest, k), linkSide(rRest, k - 1))));
        }
    }

    // Disturbance 1: bottom 7 segments compressed to 50% length & bent 60 deg (total curve shrinks by 56 units).
    za::Vector<glm::vec3> pComp(segs + 1);
    for (int i = 0; i <= 18; i++)
    {
        pComp[static_cast<za::SizeT>(i)] = pRest[static_cast<za::SizeT>(i)];
    }
    const glm::vec3 bendDir = glm::normalize(glm::vec3{0.f, 0.8660254f, -0.5f});
    for (int i = 19; i <= segs; i++)
    {
        pComp[static_cast<za::SizeT>(i)] = pComp[static_cast<za::SizeT>(i - 1)] + bendDir * (segL * 0.5f);
    }
    za::Vector<glm::vec3> smComp;
    smoothInto(pComp, smComp);
    coil::Cord                cordComp;
    za::Vector<gfx::TubeRing> rComp;
    cordComp.shape(smComp.data(), smComp.size(), st);
    cordComp.alongNodes(restAlong.data(), restAlong.size());
    const bool builtComp = cordComp.build(eye, rComp, sides);
    const int  nComp     = cordComp.links();
    float      compDrift = 0.f;
    int        compFlips = 0;
    for (int k = 0; k < za::min(nRest, nComp) && builtRest && builtComp; k++)
    {
        const za::SizeT base = static_cast<za::SizeT>(k * ringsPerLink + 1);
        if (rComp[base].along.w != rRest[base].along.w || rComp[base].ambient.w != rRest[base].ambient.w ||
            rComp[base].lamp.w != rRest[base].lamp.w)
        {
            compFlips++;
        }
        const float d = (static_cast<float>(k) + 0.5f) * pitch;
        if (d <= 17.f * segL) // undisturbed upper span above the bend
        {
            compDrift = za::max(compDrift, za::fabs(glm::distance(linkMid(rComp, k), top) - d));
        }
    }

    // Disturbance 2: swung 45 deg from vertical (past 26 deg anyPerpendicular flip threshold) and 40 units shorter.
    za::Vector<glm::vec3> pSwing(segs + 1);
    const glm::vec3       swingDir = glm::normalize(glm::vec3{0.f, 0.70710678f, -0.70710678f});
    const float           shortL   = (segs * segL - 40.f) / static_cast<float>(segs);
    for (int i = 0; i <= segs; i++)
    {
        pSwing[static_cast<za::SizeT>(i)] = top + swingDir * (static_cast<float>(i) * shortL);
    }
    za::Vector<glm::vec3> smSwing;
    smoothInto(pSwing, smSwing);
    coil::Cord                cordSwing;
    za::Vector<gfx::TubeRing> rSwing;
    cordSwing.shape(smSwing.data(), smSwing.size(), st);
    const bool builtSwing = cordSwing.build(eye, rSwing, sides);
    const int  nSwing     = cordSwing.links();
    float      swingDrift = 0.f;
    int        swingFlips = 0;
    for (int k = 0; k < za::min(nRest, nSwing) && builtRest && builtSwing; k++)
    {
        const za::SizeT base = static_cast<za::SizeT>(k * ringsPerLink + 1);
        if (rSwing[base].along.w != rRest[base].along.w || rSwing[base].ambient.w != rRest[base].ambient.w ||
            rSwing[base].lamp.w != rRest[base].lamp.w)
        {
            swingFlips++;
        }
        const float d = (static_cast<float>(k) + 0.5f) * pitch;
        swingDrift    = za::max(swingDrift, za::fabs(glm::distance(linkMid(rSwing, k), top) - d));
    }
    const float frameDot = builtRest && builtSwing && nRest > 0 && nSwing > 0
                               ? glm::dot(linkSide(rRest, 0), linkSide(rSwing, 0))
                               : 0.f;

    const bool  synthOk = builtRest && builtComp && builtSwing && nRest > 100 && nComp == nRest && restDrift < 0.05f &&
                          compDrift < 0.05f && swingDrift < 0.05f && altDotMax < 0.05f && compFlips == 0 &&
                          swingFlips == 0 && frameDot > 0.7f;
    const char* synthWhat = va(
        "chain links anchored at D=(k+0.5)*pitch: rest %d (drift %.3f, alt %.3f), compressed %d (drift %.3f, flips "
        "%d), swung-short %d (drift %.3f, flips %d, frameDot %.2f)",
        nRest,
        restDrift,
        altDotMax,
        nComp,
        compDrift,
        compFlips,
        nSwing,
        swingDrift,
        swingFlips,
        frameDot);
    t.tally.check(synthOk, wallTestName, synthWhat);
    if (synthOk)
    {
        Con_Printf("%s: PASS %s\n", wallTestName, synthWhat);
    }

    const bool liveOk = t.linkFrames > 0 && t.linkIdFlips == 0 && t.linkTopDriftMost < 0.25f;
    const char* liveWhat = va("live Beat 1 chain links consistent over %d sampled frames: %d identity flips, top link drift %.3f units",
                              t.linkFrames,
                              t.linkIdFlips,
                              t.linkTopDriftMost);
    t.tally.check(liveOk, wallTestName, liveWhat);
    if (liveOk)
    {
        Con_Printf("%s: PASS %s\n", wallTestName, liveWhat);
    }
}

// (ropetex) A braided rope's look (gfx::drawTube's pattern 3), from the vr_rope_braid_* tunables.
[[nodiscard]] gfx::TubeBraid braidLook()
{
    gfx::TubeBraid b;
    b.strands  = za::clamp(static_cast<int>(vr_rope_braid_strands.value + 0.5f), 2, 8);
    b.lay      = vr_rope_braid_lay.value;
    b.relief   = vr_rope_braid_relief.value;
    b.colour   = vr_rope_braid_colour.value;
    b.parallax = vr_rope_braid_parallax.value > 0.f;
    return b;
}

// (ropes8b, his flat note 2026-11-23: under a level rope the arms reached up off the shoulders, the hands twisted) The
// drawn hands under a monkey traverse's rope: each drawn fully on it, the fist's front (the knuckles) up (`up`: the
// least of their front's height, of 1), the palm's middle under the rope's axis (`under`: the least, units), and the
// body's arms reaching them (`gap`: the most cm a wrist was past the drawn arm's reach, avatar::embedArmGapCm).
// Returns the hands measured.
int monkeyHands(float& up, float& under, float& gap)
{
    int on = 0;
    up     = 1.f;
    under  = 1e9f;
    gap    = 0.f;
    for (int h = 0; h < 2; h++)
    {
        glm::vec3 back{0.f}, front{0.f}, palm{0.f}, at{0.f}, way{0.f};
        float     thick = 0.f, w = 0.f;
        if (climb::drawnShare(h) < 0.99f || !climb::drawnBack(h, back, &front) || !climb::drawnPalm(h, palm) ||
            !climb::ropeLine(h, at, way, thick, w))
        {
            continue;
        }
        on++;
        up    = za::min(up, front.z);
        under = za::min(under, at.z - palm.z);
        gap   = za::max(gap, avatar::embedArmGapCm(h));
    }
    return on;
}

// (ropes8b, his flat note 2026-11-23: climbing a rope the holsters floated off the hips) How far each hip holster (as
// placed this frame: body::holsterPositions, where it is drawn and found) stays on the hips: how far it is from
// its hip joint as posed (`off`, cm of the body, the worse of the two) and how far the gun's way up on it (its plate's
// up) is turned off the trunk's (the pelvis to the head bone: `tilt`, degrees, the worse). False: no body with legs.
[[nodiscard]] bool holstersOnHips(float& off, float& tilt)
{
    avatar::Skeleton k;
    if (!avatar::skeleton(k) || !k.legs || k.m2w <= 0.f)
    {
        return false;
    }
    body::HolsterPlates          plates;
    const body::HolsterPositions h     = body::holsterPositions(hands::current(), &plates);
    const glm::vec3              trunk = glm::normalize(k.headJoint - k.pelvis + glm::vec3{0.f, 0.f, 1e-4f});
    off = tilt = 0.f;
    for (int side = 0; side < 2; side++)
    {
        const int which = side == 0 ? body::LeftHip : body::RightHip;
        off             = za::max(off, glm::distance(h[which], k.hip[side]) / k.m2w * 100.f);
        if (glm::length(plates[which].up) > 0.5f)
        {
            tilt = za::max(tilt,
                           glm::degrees(za::acos(za::clamp(glm::dot(glm::normalize(plates[which].up), trunk), -1.f, 1.f))));
        }
    }
    return true;
}

// (ropes10, his flat notes 2026-11-23 4 and 5) The drawn arms on an upright rope or pole: how far each hand drawn fully
// on it has its fist's front (the knuckles' way) pitched up (`knuckles`: the least, degrees; vr_rope_hand_pitch), and
// how far each elbow is bowed out of its arm's straight line (`elbowOut`: the least, cm of the body, along the view's
// right for the right arm and its left for the left; < 0 bowed in, towards the view). Returns the hands measured.
int ropeArms(float& knuckles, float& elbowOut, float* elbowSide)
{
    int on   = 0;
    knuckles = 90.f;
    elbowOut = 1e9f;
    if (elbowSide)
    {
        *elbowSide = 1e9f;
    }
    for (int h = 0; h < 2; h++)
    {
        glm::vec3 back{0.f}, front{0.f};
        if (climb::drawnShare(h) >= 0.99f && climb::drawnBack(h, back, &front) && glm::length(front) > 0.5f)
        {
            on++;
            knuckles = za::min(knuckles, 90.f - glm::degrees(za::acos(za::clamp(glm::normalize(front).z, -1.f, 1.f))));
        }
    }
    avatar::Skeleton k;
    if (avatar::skeleton(k) && k.m2w > 0.f)
    {
        const float     yaw = glm::radians(cl.viewangles[YAW]);
        const glm::vec3 right{za::sin(yaw), -za::cos(yaw), 0.f};
        for (int side = 0; side < 2; side++)
        {
            const glm::vec3 out = side == 0 ? -right : right;
            // (Off the arm's straight line, shoulder to wrist: a straight arm reaching in to the pole has its elbow inside
            // the shoulder's line; bowed out of that line it stays out of the view, bowed in it crosses in front of it.)
            const glm::vec3 sw = k.wrist[side] - k.shoulder[side];
            const float f = za::clamp(glm::dot(k.elbow[side] - k.shoulder[side], sw) / za::max(glm::dot(sw, sw), 1e-4f),
                                      0.f,
                                      1.f);
            elbowOut = za::min(elbowOut, glm::dot(k.elbow[side] - (k.shoulder[side] + sw * f), out) / k.m2w * 100.f);
            // (climbfix) and the elbow's side of its shoulder (out of it: + cm)
            if (elbowSide)
            {
                *elbowSide = za::min(*elbowSide, glm::dot(k.elbow[side] - k.shoulder[side], out) / k.m2w * 100.f);
            }
        }
    }
    return on;
}

// seat-shared: scratch, filled and read in one call
za::Vector<glm::vec4>      sinkVerts; // (ropes8a: handsSink's drawn hand vertices, their parts)
za::Vector<view::HandPart> sinkParts; // seat-shared: likewise

// (ropes8a) How deep the drawn hands on ropes are in them: each hand drawn fully on one, its mesh's vertices as drawn
// within a hand's length of its hold along the rope, the deepest's depth under the rope's surface (units; 0 none in
// it). `held`: hands measured; `part`: the deepest vertex's part of the hand (view::handPartName).
[[nodiscard]] float handsSink(int& held, const char*& part, float& gap)
{
    held                              = 0;
    part                              = "-";
    gap                               = 1e9f;
    float                       worst = 0.f;
    za::Vector<glm::vec4>&      verts = sinkVerts;
    za::Vector<view::HandPart>& parts = sinkParts;
    for (int h = 0; h < 2; h++)
    {
        glm::vec3 at, up;
        float     thick = 0.f, w = 0.f;
        if (!climb::ropeLine(h, at, up, thick, w) || w < 0.99f || !view::drawnHandSurface(h, verts, &parts))
        {
            continue;
        }
        held++;
        for (za::SizeT i = 0; i < verts.size(); i++)
        {
            const glm::vec3 d     = glm::vec3{verts[i]} - at;
            const float     along = glm::dot(d, up);
            const float     in    = thick * 0.5f - glm::length(d - up * along);
            gap = za::abs(along) < 6.f ? za::min(gap, -in) : gap; // (its nearest to the surface, out of it)
            if (za::abs(along) < 6.f && in > worst)
            {
                worst = in;
                part  = i < parts.size() ? view::handPartName(parts[i]) : "-";
            }
        }
    }
    return worst;
}

// (ropes12) How the drawn hands on ropes wrap them, round the rope's axis seen along it from the palm's middle: each
// finger's joints in turn (its angle followed from joint to joint, so a wrap past half way counts on), the fingers
// (the middle one: the grip closes it, VR's index is the trigger's) one way, the thumb the other. Per hand drawn fully
// on one: `thumb` the least of the thumbs' wraps (degrees), `fingers` the middle finger's; `meet` the most of 360 less
// the two (0: the thumb's tip meets the fingertips, below 0 past them: overlapping), `tipOff` the thumb tip's end's distance
// off the surface (units, the most). Hands measured. (ropes13) `along` the least of the thumbs' base-to-tip ways' share
// along the axis (0 across .. 1 along it), `thick` the thickest rope held (a pole thicker than vr_rope_thumb_wrap: the thumb rests along it).
[[nodiscard]] int ropeWraps(RopeWrap& out)
{
    out      = RopeWrap{};
    int held = 0;
    for (int h = 0; h < 2; h++)
    {
        glm::vec3  at, up, thumbPts[4], indexPts[4], palm;
        float      thick = 0.f, w = 0.f;
        const bool climbed = climb::ropeLine(h, at, up, thick, w) && w >= 0.99f;
        if ((!climbed && !climbrope::carriedLine(h, at, up, thick)) || // (ropephys2: or a loose piece carried)
            !view::drawnFingerPoints(h, handrig::Thumb, thumbPts, palm) ||
            !view::drawnFingerPoints(h, handrig::Middle, indexPts, palm))
        {
            continue;
        }
        const auto flat = [&](const glm::vec3& p)
        {
            const glm::vec3 d = p - at;
            return d - up * glm::dot(d, up);
        };
        const glm::vec3 ref = flat(palm);
        if (glm::length(ref) < 1e-3f)
        {
            continue;
        }
        const glm::vec3 x = glm::normalize(ref), y = glm::cross(up, x);
        const auto      angle = [&](const glm::vec3& p)
        {
            const glm::vec3 d = flat(p);
            return glm::degrees(za::atan2(glm::dot(d, y), glm::dot(d, x)));
        };
        // Followed along the finger: each joint's angle from the one before, within half a turn of it.
        const auto followed = [&](const glm::vec3(&pts)[4])
        {
            float a = angle(pts[0]);
            for (int i = 1; i < 4; i++)
            {
                a += geom::wrap180(angle(pts[i]) - angle(pts[i - 1]));
            }
            return a;
        };
        const float index = followed(indexPts), thumb = followed(thumbPts);
        const float sense = index >= 0.f ? 1.f : -1.f; // (the fingers' way round)
        if (vr_climb_debug.value >= 3.f)
        {
            for (int i = 0; i < 4; i++)
            {
                Con_Printf("ropewrap %s: joint %d: the thumb at %.0f degrees, %.2f off the axis, %.2f along; the index %.0f, %.2f, %.2f\n",
                           h == 1 ? "main" : "off",
                           i,
                           angle(thumbPts[i]) * sense,
                           glm::length(flat(thumbPts[i])),
                           glm::dot(thumbPts[i] - at, up),
                           angle(indexPts[i]) * sense,
                           glm::length(flat(indexPts[i])),
                           glm::dot(indexPts[i] - at, up));
            }
        }
        held++;
        out.fingers         = za::min(out.fingers, index * sense);
        out.thumb           = za::min(out.thumb, -thumb * sense);
        out.meet            = za::max(out.meet, 360.f - index * sense + thumb * sense);
        out.tipOff          = za::max(out.tipOff, za::abs(glm::length(flat(thumbPts[3])) - thick * 0.5f));
        const glm::vec3 way = thumbPts[3] - thumbPts[0];
        out.along = za::min(out.along, glm::length(way) > 1e-3f ? za::abs(glm::dot(way, up)) / glm::length(way) : 0.f);
        out.thick = za::max(out.thick, thick);
        for (int i = 1; i < 4; i++)
        {
            out.sunk = za::max(out.sunk, thick * 0.5f - glm::length(flat(thumbPts[i])));
        }
    }
    return held;
}
// passing) Rope `ent` as the client draws it this frame (drawOpaque's build: shownOf, smoothInto, braidNodes,
// Cord::build): the drawn links' middles one to the next over the link pitch (a chain only) and each piece's drawn
// length over the rest coordinate the drawing gives it (its links or braid squeezed: under 1). False: not drawn.
bool slamSampleDrawn(Slam& t, int ent)
{
    const auto it = clientRopes.find(ent);
    if (it == clientRopes.end() || it->second.p.size() < 2 || it->second.modelled)
    {
        return false;
    }
    ClientRope&                  c = it->second;
    const za::Vector<glm::vec3>& q = shownOf(c);
    za::Vector<glm::vec3>        sm;
    za::Vector<float>            along;
    za::Vector<gfx::TubeRing>    rings;
    smoothInto(q, sm);
    braidNodes(c, q, along);
    constexpr int cuts = 4; // (smoothInto's)
    for (za::SizeT j = 0; j + 1 < q.size() && (j + 1) * cuts < along.size(); j++)
    {
        const float mat   = along[(j + 1) * cuts] - along[j * cuts];
        const float share = glm::distance(q[j], q[j + 1]) / za::max(mat, 1e-3f);
        t.drawnShareLo    = za::min(t.drawnShareLo, share);
        t.drawnShareHi    = za::max(t.drawnShareHi, share);
    }
    if (c.chain)
    {
        const coil::Style st = styleOf(c);
        coil::Cord        cord;
        cord.shape(sm.data(), sm.size(), st);
        cord.alongNodes(along.data(), along.size());
        int sides = 0;
        if (!cord.build(observation::eye(), rings, sides))
        {
            return false;
        }
        constexpr int ringsPerLink = 9; // (wallTestSampleLinks')
        const int     nLinks       = cord.links();
        const float   pitch        = st.linkLength * units::metresToUnits();
        if (nLinks < 2 || rings.size() != static_cast<za::SizeT>(nLinks * ringsPerLink) || pitch <= 0.f)
        {
            return false;
        }
        const auto mid = [&rings](int k)
        {
            const za::SizeT b = static_cast<za::SizeT>(k * ringsPerLink);
            return 0.5f * (glm::vec3{rings[b + 2].mid} + glm::vec3{rings[b + 5].mid});
        };
        // (the links over the rope's drawn length only: the last ones may hang past its end, extrapolated)
        float arc = 0.f;
        for (za::SizeT j = 0; j + 1 < q.size(); j++)
        {
            arc += glm::distance(q[j], q[j + 1]);
        }
        for (int k = 0; k + 1 < nLinks && (static_cast<float>(k) + 1.5f) * pitch < arc; k++)
        {
            const float gap = glm::distance(mid(k), mid(k + 1)) / pitch;
            t.drawnLinkLo   = za::min(t.drawnLinkLo, gap);
            t.drawnLinkHi   = za::max(t.drawnLinkHi, gap);
        }
    }
    t.drawnFrames++;
    return true;
}

// The loose piece's braid length as the client draws it (braidNodes' last place); -1: not on the client.
[[nodiscard]] float touchTestBraid(int num)
{
    auto it = clientRopes.find(num);
    if (it == clientRopes.end() || it->second.p.size() < 2)
    {
        return -1.f;
    }
    braidNodes(it->second, it->second.p, scratch.braid);
    return scratch.braid.empty() ? -1.f : scratch.braid.back();
}


void printReplicas()
{
    const auto& g = seatRope().preview;
    if (g.frame >= 0 && host_framecount - g.frame <= 1 && g.rope.p.size() >= 2)
    {
        const auto& top = g.rope.p.front();
        Con_Printf("rope_preview: thick=%.2f top=%.1f,%.1f,%.1f\n", g.rope.thickness, top.x, top.y, top.z);
    }
    for (const auto& kv : clientRopes)
    {
        const ClientRope& c = kv.second;
        if (!c.p.empty())
        {
            Con_Printf("rope_cl: ent=%d n=%d chain=%d last=%.1f,%.1f,%.1f thick=%.2f\n",
                       kv.first,
                       static_cast<int>(c.p.size()),
                       c.chain ? 1 : 0,
                       c.p.back().x,
                       c.p.back().y,
                       c.p.back().z,
                       c.thickness);
        }
    }
}
void appendShown(za::Vector<glm::vec3>& out)
{
    for (auto& kv : clientRopes)
    {
        for (const glm::vec3& p : shownOf(kv.second))
        {
            out.pushBack(p);
        }
    }
}
float palmGap(const glm::vec3& palm)
{
    float thick = 1.5f;
    float best  = 1e9f;
    for (auto& kv : clientRopes)
    {
        const za::Vector<glm::vec3>& q = shownOf(kv.second);
        for (za::SizeT j = 0; j + 1 < q.size(); j++)
        {
            float ta = 0.f, tb = 0.f;
            if (const float d = geom::segmentsDistance(palm, palm, q[j], q[j + 1], ta, tb); d < best)
            {
                best  = d;
                thick = kv.second.thickness;
            }
        }
    }

    return best - 0.5f * thick;
}
const Replica* replica(int num)
{
    const auto it = clientRopes.find(num);
    return it == clientRopes.end() ? nullptr : &it->second;
}
int batchCount(int num)
{
    const auto it = clientRopes.find(num);
    return it == clientRopes.end() ? 0 : static_cast<int>(it->second.batch.count);
}
int replicaCount()
{
    return static_cast<int>(clientRopes.size());
}
const DrawStats& frameStats()
{
    return drawStats;
}
bool signedOn()
{
    return cls.state == ca_connected && cls.signon == SIGNONS;
}
int testSeat()
{
    return CL_SeatIndex();
}
glm::vec3 bodyOrigin()
{
    return cl.viewentity > 0 && cl.viewentity < cl.num_entities ? vecOf(cl_entities[cl.viewentity].origin) : glm::vec3{0.f};
}
float yaw()
{
    return cl.viewangles[YAW];
}
double viewTime()
{
    return cl.time;
}
int climbBits()
{
    return cl.stats[protocol::STAT_QVR_CLIMB];
}
glm::vec3 eye()
{
    return vecOf(r_refdef.vieworg);
}
glm::vec3 angles()
{
    return vecOf(r_refdef.viewangles);
}
void steer(float pitch, float y)
{
    cl.viewangles[PITCH] = pitch;
    cl.viewangles[YAW]   = y;
}
void steerYaw(float y)
{
    cl.viewangles[YAW] = y;
}
void levelRoll()
{
    cl.viewangles[ROLL] = 0.f;
}
float pulled(int h)
{
    return view::holdPulled(h);
}
bool channel(int hand, glm::vec3& centre, glm::vec3& dir)
{
    return view::drawnGripChannel(hand, centre, dir);
}
bool grip(int h, DrawnGrip& out)
{
    view::DrawnGrip g;
    if (!view::drawnGrip(h, g))
        return false;
    for (int f = 0; f < 5; f++)
        for (int j = 0; j < 3; j++)
            out.curl[f][j] = g.curl[f][j];
    out.thumb  = g.thumb;
    out.held   = g.held;
    out.heldAt = g.heldAt;
    out.heldUp = g.heldUp;
    return true;
}
static float orbitYaw()
{
    return flatplay::orbit.dist > 0.f ? flatplay::orbit.yaw : -1.f;
}
const RopeView& bindRopes()
{
    static constexpr RopeView
        probes{.replica             = replica,
               .batchCount          = batchCount,
               .replicaCount        = replicaCount,
               .printReplicas       = printReplicas,
               .appendShown         = appendShown,
               .palmGap             = palmGap,
               .frameStats          = frameStats,
               .wallTestSampleLinks = wallTestSampleLinks,
               .wallTestChainLinks  = wallTestChainLinks,
               .slamSampleDrawn     = slamSampleDrawn,
               .touchTestBraid      = touchTestBraid,
               .monkeyHands         = monkeyHands,
               .holstersOnHips      = holstersOnHips,
               .ropeArms            = ropeArms,
               .handsSink           = handsSink,
               .ropeWraps           = ropeWraps,
               .pulled              = pulled,
               .channel             = channel,
               .grip                = grip,
               .signedOn            = signedOn,
               .testSeat            = testSeat,
               .bodyOrigin          = bodyOrigin,
               .yaw                 = yaw,
               .viewTime            = viewTime,
               .climbBits           = climbBits,
               .eye                 = eye,
               .angles              = angles,
               .steer               = steer,
               .steerYaw            = steerYaw,
               .levelRoll           = levelRoll,
               .armWristGap         = avatar::armWristGap,
               .away                = flattp::away,
               .carriedLine         = climbrope::carriedLine,
               .clientRopeDistance  = climbrope::clientRopeDistance,
               .drawnAlong          = climb::drawnAlong,
               .drawnBack           = climb::drawnBack,
               .drawnPalm           = climb::drawnPalm,
               .drawnShare          = climb::drawnShare,
               .forearmFrame        = avatar::forearmFrame,
               .gripLine            = climb::gripLine,
               .mantleTestRunning   = flatmove::mantleTestRunning,
               .orbitYaw            = orbitYaw,
               .ropeHandPitch       = climb::ropeHandPitch,
               .ropeLine            = climb::ropeLine,
               .shake               = fatigue::shake,
               .shoulder            = avatar::shoulder,
               .skeleton            = avatar::skeleton};
    return probes;
}
} // namespace qvr::climbrope::observation
namespace qvr::climbrope
{
using namespace observation;

GhostShape presentPreview(seat::Seat& owner, const Preview& request)
{
    auto&      ghost = seat::part<SeatRope>(owner, seat::Part::ClimbRope).preview;
    auto&      c     = ghost.rope;
    const auto trace = [](const glm::vec3& a, const glm::vec3& b, edict_t*) -> placement::Hit
    {
        const auto tr = worldtrace::move(a, glm::vec3{}, glm::vec3{}, b, MOVE_NOMONSTERS);
        if (!tr)
            return {b, 1.f};
        return {vecOf(tr->endpos), tr->fraction};
    };
    const auto shape = placement::preview(request, trace, c.p);
    c.thickness      = shape.thickness;
    c.chain          = shape.chain;
    c.pole           = shape.pole;
    c.metal          = shape.metal;
    c.pieceMost.clear(); // A new span must not inherit the previous preview's longest links.
    ghost.frame = host_framecount;
    return shape;
}

int clientPoints(int num, glm::vec3& top)
{
    const auto it = clientRopes.find(num);
    if (it == clientRopes.end() || it->second.p.empty())
    {
        return 0;
    }
    top = it->second.p[0];
    return static_cast<int>(it->second.p.size());
}

bool clientChain(int num)
{
    const auto it = clientRopes.find(num);
    return it != clientRopes.end() && it->second.chain;
}

void parse()
{
    const int num   = MSG_ReadShort();
    const int flags = MSG_ReadByte();
    const int thick = MSG_ReadByte();
    const int n     = MSG_ReadByte();
    if (n < 0 || thick < 0 || flags < 0) // (a message cut short)
    {
        return;
    }
    if (flags & flagGone)
    {
        clientRopes.erase(num);
        return;
    }
    ClientRope& c = clientRopes[num];
    c.chain       = (flags & flagChain) != 0;
    c.pole        = (flags & flagPole) != 0;
    c.metal       = (flags & flagMetal) != 0;
    c.monkey      = (flags & flagMonkey) != 0;
    c.modelled    = (flags & flagModelled) != 0;
    c.thickness   = static_cast<float>(thick) / 16.f;
    // (The last message's points kept to draw between: only when it came in the message just before this one.)
    const bool again   = c.msgTime == cl.mtime[0]; // (sent twice in one message: the first's prev kept)
    const bool follows = again || (c.msgTime == cl.mtime[1] && c.p.size() == static_cast<za::SizeT>(n));
    if (!again)
    {
        c.prev = c.p;
    }
    c.msgTime   = cl.mtime[0];
    c.shownTime = -1.0;
    c.p.resize(static_cast<za::SizeT>(n));
    glm::vec3 at{0.f};
    for (int i = 0; i < n; i++)
    {
        for (int k = 0; k < 3; k++)
        {
            at[k] = i == 0 ? MSG_ReadCoord(cl.protocolflags) : at[k] + static_cast<float>(MSG_ReadShort()) / 8.f;
        }
        c.p[static_cast<za::SizeT>(i)] = at;
    }
    for (int e = 0; e < 2; e++)
    {
        c.face[e] = glm::vec3{0.f};
        for (int k = 0; k < 3 && (flags & (e ? flagCutLast : flagCutFirst)); k++)
        {
            c.face[e][k] = static_cast<float>(MSG_ReadShort()) / 32000.f;
        }
    }
    if (!follows)
    {
        c.prev = c.p; // (a rope at rest until now, or a new one: no lerp from a stale place)
    }
    else if (const za::SizeT m = c.p.size();
             !again && m >= 2 && c.prev.size() == m && glm::distance(c.p[0], c.prev[m - 1]) < 4.f &&
             glm::distance(c.p[m - 1], c.prev[0]) < 4.f && glm::distance(c.p[0], c.p[m - 1]) > 16.f)
    {
        // (geomodropes) Turned round (its top's anchor blasted: it hangs from its far end now): the last message's
        // points turned round too, so it is drawn between the two as the same rope, not folded through its middle.
        for (za::SizeT k = 0; k < m / 2; k++)
        {
            za::genericSwap(c.prev[k], c.prev[m - 1 - k]);
        }
        for (za::SizeT k = 0; k < c.pieceMost.size() / 2; k++)
        {
            za::genericSwap(c.pieceMost[k], c.pieceMost[c.pieceMost.size() - 1 - k]);
        }
        za::genericSwap(c.endWas[0], c.endWas[1]);
        za::genericSwap(c.sway[0], c.sway[1]);
    }
}

void parseCarry()
{
    const int  num   = MSG_ReadShort();
    const int  slot  = MSG_ReadByte();
    const int  hand  = MSG_ReadByte();
    const int  point = MSG_ReadByte();
    const auto it    = clientRopes.find(num);
    if (point < 0 || it == clientRopes.end()) // (a message cut short; a rope not sent)
    {
        return;
    }
    ClientRope& c = it->second;
    c.carrySlot   = slot > 0 && (hand == 0 || hand == 1) ? slot - 1 : -1;
    c.fistWay     = c.carrySlot < 0 ? 0.f : c.fistWay; // (ropecut: let go: taken afresh at the next grip)
    c.carryHand   = hand;
    c.carryPoint  = point;
    c.shownTime   = -1.0;
}

void parseRest()
{
    const int   num = MSG_ReadShort();
    const auto  it  = clientRopes.find(num);
    ClientRope* c   = it != clientRopes.end() ? &it->second : nullptr;
    if (!readRest(c ? &c->rest : nullptr, c ? c->p.size() : 0) || !c)
        return;
    c->restPoints = c->p.size();
    c->shownTime  = -1.0;
}

bool carriedLine(int hand, glm::vec3& at, glm::vec3& up, float& thickness)
{
    glm::vec3 climbAt, climbUp;
    float     climbThick = 0.f, climbWeight = 0.f;
    if (climb::ropeLine(hand, climbAt, climbUp, climbThick, climbWeight) && climbWeight > 0.f)
    {
        return false;
    }
    for (auto& kv : clientRopes)
    {
        ClientRope& c = kv.second;
        if (c.carrySlot < 0 || c.carrySlot != cl.viewentity - 1 || c.carryHand != hand)
        {
            continue;
        }
        const za::Vector<glm::vec3>& q = shownOf(c);
        const za::SizeT              j = static_cast<za::SizeT>(c.carryPoint);
        if (q.size() < 2 || j >= q.size())
        {
            continue;
        }
        const glm::vec3 d = q[j + 1 < q.size() ? j + 1 : j] - q[j > 0 ? j - 1 : j];
        if (glm::length(d) < 1e-3f)
        {
            continue;
        }
        at        = q[j];
        up        = glm::normalize(d);
        thickness = c.thickness;
        return true;
    }
    return false;
}

float clientRopeDistance(const glm::vec3& p)
{
    float best = 1e9f;
    for (auto& kv : clientRopes)
    {
        const za::Vector<glm::vec3>& q = shownOf(kv.second);
        for (za::SizeT j = 0; j + 1 < q.size(); j++)
        {
            float ta = 0.f, tb = 0.f;
            best = za::min(best, geom::segmentsDistance(p, p, q[j], q[j + 1], ta, tb));
        }
    }
    return best;
}

bool clientSolidTrace(const float* start, const float* mins, const float* maxs, const float* end, trace_t& best)
{
    if (svstatus::local().active || clientRopes.empty())
    {
        return false; // (a server here: its own player isn't predicted)
    }
    if (!boxHullReady)
    {
        SV_InitBoxHull(); // (a remote client never cleared a server's world: SV_ClearWorld makes it)
        boxHullReady = true;
    }
    bool holding = false;
    for (int hand = 0; hand < 2 && !holding; hand++)
    {
        glm::vec3 at, up;
        float     thick = 0.f, w = 0.f;
        holding = climb::ropeLine(hand, at, up, thick, w) && w > 0.f;
    }
    // (ropes14) A moment after letting go (vr_rope_letgo_pass), as the server's climb::ropeLetGoPass: a pole by him
    // still passed (the one let go of: the nearest are taken for it).
    if (holding)
    {
        seatRope().clientHeldAt = cl.time;
    }
    holding           = holding || (seatRope().clientHeldAt >= 0.0 && cl.time >= seatRope().clientHeldAt &&
                                    cl.time - seatRope().clientHeldAt < za::clamp(vr_rope_letgo_pass.value, 0.f, 3.f));
    const glm::vec3 s = vecOf(start), slo = s + vecOf(mins), shi = s + vecOf(maxs);
    const auto      overlaps = [&](const glm::vec3& lo, const glm::vec3& hi, float by)
    {
        for (int c = 0; c < 3; c++)
        {
            if (slo[c] > hi[c] - by || shi[c] < lo[c] + by)
            {
                return false;
            }
        }
        return true;
    };
    bool met = false;
    for (const auto& kv : clientRopes)
    {
        const ClientRope& c = kv.second;
        if (!c.pole || c.p.size() < 2)
        {
            continue;
        }
        const glm::vec3 a = c.p.front(), d = c.p.back() - a;
        const glm::vec3 grow{c.thickness * 0.5f + solidNear};
        if (holding && overlaps(glm::min(a, c.p.back()) - grow, glm::max(a, c.p.back()) + grow, 0.f))
        {
            continue; // (passSolids: he holds a rope by it)
        }
        const int n      = solidCount(d, c.thickness);
        bool      inside = false;
        for (int k = 0; k < n && !inside; k++)
        {
            glm::vec3 lo, hi;
            solidBounds(a, d, c.thickness, k, n, lo, hi);
            inside = overlaps(lo, hi, solidInside);
        }
        if (inside)
        {
            continue; // (... or he is in one of its boxes)
        }
        for (int k = 0; k < n; k++)
        {
            glm::vec3 lo, hi;
            solidBounds(a, d, c.thickness, k, n, lo, hi);
            vec3_t hullMins, hullMaxs;
            for (int i = 0; i < 3; i++)
            {
                hullMins[i] = lo[i] - maxs[i];
                hullMaxs[i] = hi[i] - mins[i];
            }
            hull_t* h = SV_HullForBox(hullMins, hullMaxs);
            trace_t tr;
            ZA_MEMSET(&tr, 0, sizeof(tr));
            tr.fraction = 1.f;
            tr.allsolid = true;
            VectorCopy(end, tr.endpos);
            SV_RecursiveHullCheck(h, h->firstclipnode, 0.f, 1.f, const_cast<float*>(start), const_cast<float*>(end), &tr);
            if (tr.fraction < 1.f && !tr.allsolid && !tr.startsolid && solidLedge(d, k, n, tr.plane.normal[2]))
            {
                continue; // (ropes11: a steep pole's ledge, passed as the server's: VR_PoleSolidLedge)
            }
            if (tr.allsolid || tr.startsolid || tr.fraction < best.fraction) // (SV_ClipToLinks' choice)
            {
                const bool wasStuck = best.startsolid;
                best                = tr;
                best.startsolid     = best.startsolid || wasStuck;
                best.ent            = nullptr;
                met                 = true;
            }
        }
    }
    return met;
}

bool clientRopeMonkey(const glm::vec3& near, float within)
{
    const ClientRope* best     = nullptr;
    float             bestDist = within;
    for (auto& kv : clientRopes)
    {
        const za::Vector<glm::vec3>& q = shownOf(kv.second);
        for (za::SizeT j = 0; j + 1 < q.size(); j++)
        {
            float ta = 0.f, tb = 0.f;
            if (const float d = geom::segmentsDistance(near, near, q[j], q[j + 1], ta, tb); d < bestDist)
            {
                bestDist = d;
                best     = &kv.second;
            }
        }
    }
    return best && best->monkey;
}

bool clientRopeAt(const glm::vec3& near, float within, float z, glm::vec3& at, float* bottom)
{
    const za::Vector<glm::vec3>* best     = nullptr;
    float                        bestDist = within;
    for (auto& kv : clientRopes)
    {
        const za::Vector<glm::vec3>& q = shownOf(kv.second);
        for (za::SizeT j = 0; j + 1 < q.size(); j++)
        {
            float ta = 0.f, tb = 0.f;
            if (const float d = geom::segmentsDistance(near, near, q[j], q[j + 1], ta, tb); d < bestDist)
            {
                bestDist = d;
                best     = &q;
            }
        }
    }
    if (!best)
    {
        return false;
    }
    // Down the rope from its top to where it crosses `z` (or its bottom).
    at = best->back();
    if (bottom)
    {
        *bottom = at.z; // (its lowest point: a free end flung up still reaches that low)
        for (const glm::vec3& q : *best)
        {
            *bottom = za::min(*bottom, q.z);
        }
    }
    for (za::SizeT j = 0; j + 1 < best->size(); j++)
    {
        const glm::vec3 a = (*best)[j], b = (*best)[j + 1];
        if ((a.z - z) * (b.z - z) <= 0.f && za::abs(a.z - b.z) > 1e-3f)
        {
            at = glm::mix(a, b, (a.z - z) / (a.z - b.z));
            break;
        }
    }
    return true;
}

bool clientRopeNearest(const glm::vec3& near, float within, glm::vec3& at, glm::vec3& up, float& thickness)
{
    ClientRope* best     = nullptr;
    float       bestDist = within;
    for (auto& kv : clientRopes)
    {
        const za::Vector<glm::vec3>& q = shownOf(kv.second);
        for (za::SizeT j = 0; j + 1 < q.size(); j++)
        {
            float ta = 0.f, tb = 0.f;
            if (const float d = geom::segmentsDistance(near, near, q[j], q[j + 1], ta, tb); d < bestDist)
            {
                bestDist = d;
                best     = &kv.second;
            }
        }
    }
    if (!best)
    {
        return false;
    }
    // On its curve as drawn (drawOpaque's: through the points as shown this frame), as far straight from its top as
    // `near` is: a hold keeps that while it hangs (on the rider's line, straight from the top), so the point found moves
    // as smoothly as the drawn rope does (the nearest point slid along a bent curve as `near`, a tick ahead, moved).
    smoothInto(shownOf(*best), scratch.smooth);
    const za::Vector<glm::vec3>& q = scratch.smooth;
    if (q.size() < 2)
    {
        return false;
    }
    const float want = glm::distance(near, q[0]);
    za::SizeT   j    = 0;
    while (j + 2 < q.size() && glm::distance(q[j + 1], q[0]) < want)
    {
        j++;
    }
    const float da = glm::distance(q[j], q[0]), db = glm::distance(q[j + 1], q[0]);
    at = glm::mix(q[j], q[j + 1], db - da > 1e-4f ? za::clamp((want - da) / (db - da), 0.f, 1.f) : 1.f);
    const glm::vec3 piece = q[j] - q[j + 1]; // (the points go from its top down)
    up                    = glm::length(piece) > 1e-4f ? glm::normalize(piece) : glm::vec3{0.f, 0.f, 1.f};
    thickness             = best->thickness;
    return true;
}

namespace
{
// (ropefray, his words 2026-12-03: "the cut end of a rope should look slightly frayed and should look like ... it was
// cut by a blade") A cut end drawn: its last ring slanted to the cut face (the blade's plane), the face closed by a disc
// of the rope's inner fibres (lighter, their ends speckled, the strands' seams), and a few loose fibres splaying out a
// little past it, swaying with the end's motion and a little on their own. All rings of the rope's own tube (drawTube:
// lampDir.w the kind, across.w the slant), after its own: islands joined by rings of no radius (no pixels between).
struct FrayStrand
{
    float round;  // where round the face (radians from the ring's across)
    float out;    // how far out from its middle (of the radius)
    float length; // radii
    float splay;  // out from the rope's line (its outward share)
    float phase;  // its own sway's
};
constexpr FrayStrand frayStrands[] = {
    {0.3f, 0.55f, 1.4f, 0.25f, 0.f},
    {1.4f, 0.8f, 2.f, 0.4f, 1.7f},
    {2.5f, 0.35f, 1.1f, 0.15f, 3.1f},
    {3.6f, 0.7f, 1.7f, 0.35f, 4.4f},
    {4.6f, 0.6f, 2.3f, 0.5f, 2.2f},
    {5.6f, 0.85f, 1.2f, 0.3f, 5.3f},
};
constexpr float frayThick     = 0.16f;  // a fibre's radius at its root (of the rope's), tapering to its tip
constexpr float fraySwayGain  = 0.004f; // its tip blown back this share of its length per unit/s its end moves
constexpr float fraySwayMost  = 0.6f;   // ... at most
constexpr float fraySwayEase  = 6.f;    // the end's speed smoothed (per second)
constexpr float frayWobble    = 0.1f;   // its own sway (share of its length)
constexpr float frayCapKind   = 10.f;   // drawTube's lampDir.w for a face's rings: +-(this + its radius); a fibre's 2
constexpr float frayFibreKind = 2.f;

// A ring with `like`'s light at `mid`, `radius` across, going `along` (unit), its across axis from `ref`; kind `kind`.
[[nodiscard]] gfx::TubeRing frayRing(
    const gfx::TubeRing& like,
    const glm::vec3&     mid,
    float                radius,
    const glm::vec3&     along,
    const glm::vec3&     ref,
    float                kind)
{
    gfx::TubeRing g = like;
    glm::vec3     a = ref - along * glm::dot(ref, along);
    if (glm::length(a) < 1e-4f)
    {
        a = glm::cross(along, za::fabs(along.x) < 0.9f ? glm::vec3{1.f, 0.f, 0.f} : glm::vec3{0.f, 1.f, 0.f});
    }
    g.mid       = glm::vec4{mid, radius};
    g.across    = glm::vec4{glm::normalize(a), 0.f};
    g.along     = glm::vec4{along, like.along.w};
    g.lampDir.w = kind;
    return g;
}

// Ring `g` (an end's, going `out` from the rope) slanted to cut face `face`: its slope round it (along its along per
// radius, by its across and other axes) into across.w (1 + 512 x + y, each in 128ths from -2), and `slope`. The face
// leans 60 degrees at most from straight across (the server's is 55: the client's end may turn a little from it).
void fraySlant(gfx::TubeRing& g, glm::vec3 face, const glm::vec3& out, glm::vec2& slope)
{
    const glm::vec3 along{g.along}, across{g.across};
    const glm::vec3 other = glm::cross(along, across);
    const float     c     = glm::dot(face, out);
    if (c < 0.5f)
    {
        const glm::vec3 side = face - out * c;
        face                 = glm::length(side) > 1e-4f ? out * 0.5f + glm::normalize(side) * 0.8660254f : out;
    }
    const float fl = glm::dot(face, along); // (+-: at least a half)
    slope          = glm::vec2{-glm::dot(face, across) / fl, -glm::dot(face, other) / fl};
    const int ix   = za::clamp(static_cast<int>(za::lround((slope.x + 2.f) * 128.f)), 0, 511);
    const int iy   = za::clamp(static_cast<int>(za::lround((slope.y + 2.f) * 128.f)), 0, 511);
    g.across.w     = static_cast<float>(1 + 512 * ix + iy);
}

// Rope `c`'s cut ends onto its rings (cord.build's, one a frame: the sway's step). No allocation: the scratch's.
void appendCutEnds(ClientRope& c, za::Vector<gfx::TubeRing>& rings)
{
    const bool cut[2] = {c.face[0] != glm::vec3{0.f}, c.face[1] != glm::vec3{0.f}};
    if ((!cut[0] && !cut[1]) || rings.size() < 2 || c.chain || c.pole)
    {
        return;
    }
    const float dt       = c.swayTime < 0.0 ? 0.f : za::clamp(static_cast<float>(cl.time - c.swayTime), 0.f, 0.1f);
    c.swayTime           = cl.time;
    const za::SizeT last = rings.size() - 1;
    glm::vec2       slope[2]{glm::vec2{0.f}, glm::vec2{0.f}};
    for (int e = 0; e < 2; e++)
    {
        if (!cut[e])
        {
            continue;
        }
        gfx::TubeRing&  g = rings[e ? last : 0];
        const glm::vec3 along{g.along};
        fraySlant(g, c.face[e], e ? along : -along, slope[e]);
        const glm::vec3 at{g.mid};
        const glm::vec3 v = dt > 0.f && glm::distance(at, c.endWas[e]) < 64.f ? (at - c.endWas[e]) / dt : glm::vec3{0.f};
        c.sway[e] += (v - c.sway[e]) * za::min(dt * fraySwayEase, 1.f);
        c.endWas[e] = at;
    }
    const gfx::TubeRing ends[2] = {rings[0], rings[last]}; // (copies: the pushes may move the rings)
    const auto          push    = [&](const gfx::TubeRing& like, float radius, float kind)
    {
        gfx::TubeRing g = like;
        g.mid.w         = radius;
        g.lampDir.w     = kind;
        rings.pushBack(g);
    };
    // Its last end closed, so that what follows starts from nothing: by its face, or (not cut) rounded off a little.
    const float r1 = ends[1].mid.w, r0 = ends[0].mid.w;
    if (cut[1])
    {
        push(ends[1], r1, frayCapKind + r1);
        push(ends[1], 0.f, frayCapKind + r1);
    }
    else
    {
        gfx::TubeRing tip = ends[1];
        tip.mid           = glm::vec4{glm::vec3{tip.mid} + glm::vec3{tip.along} * (0.3f * r1), 0.f};
        tip.along.w += 0.3f * r1;
        rings.pushBack(tip);
    }
    if (cut[0])
    {
        push(ends[0], 0.f, -(frayCapKind + r0));
        push(ends[0], r0, -(frayCapKind + r0));
        push(ends[0], 0.f, -(frayCapKind + r0));
    }
    const float tm = static_cast<float>(cl.time);
    for (int e = 0; e < 2; e++)
    {
        if (!cut[e])
        {
            continue;
        }
        const gfx::TubeRing& g = ends[e];
        const glm::vec3      mid{g.mid}, along{g.along}, across{g.across};
        const glm::vec3      other = glm::cross(along, across);
        const glm::vec3      out   = e ? along : -along;
        const float          r     = g.mid.w;
        glm::vec3            blow  = -c.sway[e] * fraySwayGain;
        if (glm::length(blow) > fraySwayMost)
        {
            blow *= fraySwayMost / glm::length(blow);
        }
        for (const FrayStrand& s : frayStrands)
        {
            const float     th   = s.round + 0.9f * static_cast<float>(e);
            const glm::vec3 u    = za::cos(th) * across + za::sin(th) * other;
            const float     lift = r * s.out * (slope[e].x * za::cos(th) + slope[e].y * za::sin(th));
            const glm::vec3 root = mid + u * (r * s.out) + along * lift - out * (0.2f * r);
            const float     len  = r * s.length;
            const glm::vec3 dir  = glm::normalize(out + u * s.splay);
            glm::vec3 bend = blow + (across * za::sin(tm * 2.1f + s.phase) + other * za::cos(tm * 1.7f + s.phase * 1.3f)) *
                                        frayWobble;
            bend -= dir * glm::dot(bend, dir);
            const glm::vec3 half = root + glm::normalize(dir + bend * 0.4f) * (len * 0.5f);
            const glm::vec3 tip  = root + glm::normalize(dir + bend) * len;
            rings.pushBack(frayRing(g, root, 0.f, dir, across, frayFibreKind));
            rings.pushBack(frayRing(g, root, r * frayThick, dir, across, frayFibreKind));
            rings.pushBack(frayRing(g, half, r * frayThick * 0.6f, glm::normalize(tip - root), across, frayFibreKind));
            rings.pushBack(frayRing(g, tip, 0.f, glm::normalize(tip - half), across, frayFibreKind));
        }
    }
}

// (toolpreview) The toolgun's ghost rope, see-through, while it is set (this frame or the last: ghostPlaced).
void drawGhost()
{
    GhostRope&  g = seatRope().preview;
    ClientRope& c = g.rope;
    if (host_framecount - g.frame > 1 || c.p.size() < 2)
    {
        return;
    }
    if (g.built != host_framecount)
    {
        g.built = host_framecount;
        smoothInto(c.p, scratch.smooth);
        c.cord.shape(scratch.smooth.data(), scratch.smooth.size(), styleOf(c));
        braidNodes(c, c.p, scratch.braid);
        c.cord.alongNodes(scratch.braid.data(), scratch.braid.size());
        const bool built = c.cord.build(observation::eye(), scratch.rings, c.sides);
        c.batch          = built ? gfx::uploadTube(scratch.rings) : gfx::TubeBatch{};
    }
    if (c.batch.count)
    {
        const bool           braided = !c.pole && !c.chain && vr_rope_braid.value > 0.f;
        const gfx::TubeBraid braid   = braidLook();
        gfx::drawTube(c.batch,
                      c.sides,
                      c.cord.albedo(),
                      keyLight,
                      c.cord.rust(),
                      c.cord.flat(),
                      ghostAlpha,
                      c.pole    ? (c.metal ? 2 : 1)
                      : braided ? 3
                                : 0,
                      braided ? &braid : nullptr);
    }
}

// Rope `c`'s tube built this frame through `q` (its points as shown), seen from `eye`: its rings (and cut ends) uploaded.
void buildRope(ClientRope& c, const za::Vector<glm::vec3>& q, const glm::vec3& eye)
{
    QVR_PROFILE("climbable ropes build");
    c.builtFrame = host_framecount;
    if (c.carrySlot >= 0)
    {
        c.builtCarried = q; // (ropevr2: as drawn, for vr_rope_touch_test)
        c.builtTime    = cl.time;
    }
    smoothInto(q, scratch.smooth);
    if (c.carrySlot >= 0 && ownCarried(c))
    {
        fistCurve(c, q, scratch.smooth); // (ropecut: straight in the fist, bending past it)
        c.builtSmooth = scratch.smooth;
    }
    c.cord.shape(scratch.smooth.data(), scratch.smooth.size(), styleOf(c));
    braidNodes(c, q, scratch.braid);
    c.cord.alongNodes(scratch.braid.data(), scratch.braid.size());
    const bool built = c.cord.build(eye, scratch.rings, c.sides);
    if (built)
    {
        appendCutEnds(c, scratch.rings); // (ropefray)
    }
    c.batch = built ? gfx::uploadTube(scratch.rings) : gfx::TubeBatch{};
    drawStats.built++;
}
} // namespace

void drawOpaque()
{
    drawGhost();
    if (clientRopes.empty())
    {
        return;
    }
    const double started = Sys_DoubleTime();
    const bool   build   = builtFrame != host_framecount;
    builtFrame           = host_framecount;
    if (drawStats.frame != host_framecount)
    {
        drawStats       = DrawStats{};
        drawStats.frame = host_framecount;
    }
    const bool      cull = vr_rope_sleep.value != 0.f;
    const glm::vec3 eye  = observation::eye();
    for (auto& kv : clientRopes)
    {
        ClientRope& c = kv.second;
        if (c.p.size() < 2 || c.modelled)
        {
            continue; // (sysprefs2: a modelled one is its entity's model's to draw)
        }
        if (cull)
        {
            // (idlecost) Only the ropes in this view's frustum and near enough are built (once a frame, in the first
            // view that has them) and drawn: one behind him or past sight costs nothing.
            const za::Vector<glm::vec3>& q = shownOf(c);
            glm::vec3                    lo{1e9f}, hi{-1e9f};
            for (const glm::vec3& v : q)
            {
                lo = glm::min(lo, v);
                hi = glm::max(hi, v);
            }
            const float     half = za::max(c.thickness, 1.f); // (a chain's links are wider than its thickness)
            vec3_t          mins{lo.x - half, lo.y - half, lo.z - half}, maxs{hi.x + half, hi.y + half, hi.z + half};
            const glm::vec3 nearest = glm::clamp(eye, geom::vec(mins), geom::vec(maxs));
            if (R_CullBox(mins, maxs) || glm::distance(eye, nearest) > c.thickness * drawFarPerThickness)
            {
                drawStats.culled++;
                continue;
            }
            if (c.builtFrame != host_framecount)
            {
                buildRope(c, q, eye);
            }
        }
        else if (build)
        {
            buildRope(c, shownOf(c), eye);
        }
        if (c.batch.count && c.builtFrame == host_framecount)
        {
            drawStats.drawn++;
            QVR_GPU_PROFILE("climbable ropes draw");
            const bool           braided = !c.pole && !c.chain && vr_rope_braid.value > 0.f;
            const gfx::TubeBraid braid   = braidLook();
            // (ropes8a: a pole's wood or metal surface; ropetex: a rope's strands)
            gfx::drawTube(c.batch,
                          c.sides,
                          c.cord.albedo(),
                          keyLight,
                          c.cord.rust(),
                          c.cord.flat(),
                          1.f,
                          c.pole    ? (c.metal ? 2 : 1)
                          : braided ? 3
                                    : 0,
                          braided ? &braid : nullptr);
        }
    }
    drawStats.ms += (Sys_DoubleTime() - started) * 1000.0;
}

void shadowRopes(za::Vector<ShadowRope>& out)
{
    out.clear();
    for (auto& kv : clientRopes)
    {
        ClientRope& c = kv.second;
        if (c.p.size() < 2 || c.modelled)
        {
            continue;
        }
        out.pushBack({&shownOf(c), c.thickness, c.chain});
    }
}

void smoothCurve(const za::Vector<glm::vec3>& points, za::Vector<glm::vec3>& out)
{
    smoothInto(points, out);
}

} // namespace qvr::climbrope
