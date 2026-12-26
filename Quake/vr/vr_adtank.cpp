#include "vr_body_queries.hpp"
#include "vr_hose_geometry.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_svstatus.hpp"
#include "vr_menu_server.hpp"
#include "vr_adtank_hosted.hpp"
#include "vr_modelmetadata.hpp"
// vr_adtank.cpp -- see vr_adtank.hpp.

#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "q_items.h"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "vr_hands.hpp"
#include "vr_random.hpp"
#include "vr_adtank.hpp"

#include "vr_adguns.hpp"
#include "vr_flamewobble.hpp"
#include "vr_avatar.hpp"
#include "vr_body.hpp"
#include "vr_box3d.hpp"
#include "vr_bodyclone.hpp"
#include "vr_coil.hpp"
#include "cvars/vr_cvars_adgun.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "tunables/vr_tunables_adgun.hpp"
#include "vr_flail.hpp"
#include "vr_gfx.hpp"
#include "vr_mem.hpp"
#include "vr_particles.hpp"
#include "vr_profile.hpp"
#include "vr_protocol.hpp"
#include "vr_trace_client.hpp"
#include "vr_units.hpp"
#include "vr_verlet.hpp"
#include "vr_view.hpp"
#include "vr_seat.hpp"
#include "vr_geom.hpp"
#include "vr_entlists.hpp"
#include "vr_drawnpose.hpp"
#include "vr_held.hpp"
#include "vr_rigpose.hpp"
#include <glm/gtc/quaternion.hpp>

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_api_host.h"
#include "vr_api_proto.h"

namespace qvr::adtank
{
namespace
{

constexpr int           nodes      = 26;          // the hose's points (tank .. clip .. gun)
constexpr int           clipNode   = 9;           // the one held at the hip's or shoulder's clip
constexpr float         hoseRadius = hoseRadiusM; // metres
const glm::vec3         keyLight   = glm::normalize(glm::vec3{0.3f, 0.2f, 1.f});
[[nodiscard]] glm::vec3 hoseColour(int variant)
{
    return variant == adguns::Pyro ? glm::vec3{0.16f, 0.10f, 0.09f} : glm::vec3{0.09f, 0.15f, 0.09f};
}

constexpr int worldNodes = hoseNodes; // a world hose's points (the tank's outlet .. the gun's inlet; a flail's chain's: the ring .. the tip)
constexpr int   worldHoseMax = 8;  // the world hoses drawn (the nearest pairs: the tanks' and the flails' lying about)
constexpr int   flailVariant = -2; // a world line that is a flail's chain lying about (vr_flail.cpp's links)
constexpr float flailChainRadius = 0.006f; // metres: its links lying on the floor (vr_flail.cpp's 1.1 cm wide)
constexpr int   carriedCount     = 2 + body::HolsterCount; // the hands, then the holsters

// A hose: a carried gun's (a hand's, from the back tank through a clip; a holster's, straight to it) or a world one's
// (a gun lying about and its tank: QC vr_ad_enemyguns.qc "Fuel tanks").
struct Hose
{
    int                   variant{-1};
    bool                  live{false};
    za::Vector<glm::vec3> p, prev, from;
    za::Vector<char>      touching;
    float                 lastDt{0.f};
    double                time{0.0};
    glm::vec3             lastTank{0.f};  // carried: the back tank's place at the last step (its move carries the hose)
    glm::vec3             outlet{0.f};    // the hose's first end, under the tank
    glm::vec3             clip{0.f};      // a hand's: the clip's
    glm::vec3             inlet{0.f};     // the gun's
    bool                  clipped{false}; // through the clip (a hand's)
    // World hoses: the pair (edict numbers), the hose's length (units), its ends at the last step and the steps they
    // have stayed (a hose lying still is not stepped), the frame it was last found.
    int        gun{0}, tank{0};
    float      length{0.f};
    glm::vec3  lastOutlet{0.f}, lastInlet{0.f};
    int        still{0};
    int        seen{-1};
    bool       networkCurve{false};
    bool       lying{false}; // a world hose between a gun and its tank lying about (a blade cuts it: crossHose)
    coil::Cord cord;
    // The draw's (built once a frame, uploaded once, drawn in both eyes; the mirror image's too).
    gfx::TubeBatch hoseRings, hoseMirror;
    int            sides{0};
    int            builtFrame{-1};
};
// The hose cut's stubs (setupStubs): a cut gun's and tank's short free end of the hose.
constexpr int   stubNodes  = 6;
constexpr float stubLength = 0.15f; // metres (some 3-4 of the world hose's links)

// The one tank on the back (Vittorio, 2026-10-23: several fuelled guns carried, in the hands or the holsters, share
// one, the last held one's; every gun's hose runs to it), while any is carried.
struct BackTank
{
    int         variant{-1};
    bool        live{false};
    glm::vec3   tank{0.f};           // its bottom middle (world)
    glm::vec3   axis{0.f, 0.f, 1.f}; // its up (upright; another way while it flies there: Flight)
    const char* modelName{nullptr};
};

// The pickup's flight (Vittorio, 2026-10-23, vrfiringrange_2026-10-23_21-24-32: the tank shouldn't teleport to the
// back): a gun taken into a hand whose tank lay about (or was on an armed monster's back), the tank flies from where it
// was drawn last to its place on the back over vr_adgun_tank_pickup_time (rising a little on the way, turning upright),
// its hose following; then it is the back tank. The tanks drawn lately are remembered (where, which way up, when last
// drawn) so the one that just went is found: the nearest of the gun's kind to the gun, drawn within the last 0.3 s.
struct SeenTank
{
    int       num{0};
    int       variant{-1};
    glm::vec3 bottom{0.f}, axis{0.f, 0.f, 1.f};
    double    seen{-1.0}; // vr_gametime last drawn (-1: none)
};
constexpr int seenMax = 16;
struct Flight
{
    bool on{false};
    bool own{false}; // it is the back tank (none was on the back): the hoses run to it; else one more tank, drawn alone
    int  variant{-1};
    glm::vec3 from{0.f}, fromAxis{0.f, 0.f, 1.f};
    double    start{0.0};
    glm::vec3 tank{0.f}, axis{0.f, 0.f, 1.f}; // where it is now (drawn alone)
    int       flights{0};                     // flights flown (vr_adgun_hose_info)
    float     firstGap{0.f}; // its first frame: how far from where the tank lay (units: 0 when seamless)
};

// The body's frame this frame (forward, right; up the world's).

// The pyro's pilot light (Vittorio, 2026-10-18: a small subtle continuous stream, not a modelled flame): each hand's
// particles owed (fractions carried over frames), the game time it last ran, and the count made (vr_adgun_hose_info).
struct Pilot
{
    float  owed{0.f};
    double time{-1.0};
    int    made{0};
};
// The drawn body's arms as capsules (Vittorio, 2026-10-18: the hose went through the arms), from the body as last posed
// (avatar::skeleton; sized as vr_selfcollide.cpp's: the upper arm, the forearm's thick half and its bracer), the hose's
// radius added. Each hose segment is kept out of them as the torso keeps its points out (vr_adgun_hose_arms), and how
// deep the hose lies in them is measured either way (vr_adgun_hose_info).
struct ArmCapsule
{
    glm::vec3 a{0.f}, b{0.f};
    float     r{0.f};
};
constexpr int armCapsuleCount = 6;

// Each hose's depth in the arms after its step (units), its segments in them, the steps measured.
struct ArmMetric
{
    float  worst{0.f}; // this step's deepest segment
    int    inside{0};  // ... its segments in an arm
    float  peak{0.f};  // the deepest since vr_adgun_hose_info last printed
    double sum{0.0};   // ... the steps' worst, summed (the mean)
    int    steps{0};
};

// Simulation history and render batches must survive a different seat being drawn.
struct ReplicaLink : Link
{
    int            chest{-1};
    rigpose::Rigid rest;
};

struct TankState
{
    za::Vector<ReplicaLink> links;
    za::Vector<WornThing>   placed; // remote packs only
    Worn                    worn[wornMax];
    int                     wornCount = 0;
    ArmCapsule              armCaps[armCapsuleCount];
    int                     armCapCount = 0;
    ArmMetric               armMetrics[2];
    Hose                    carried[carriedCount];
    Hose                    worldHoses[worldHoseMax];
    Hose                    stubs[stubMax];
    int                     stubsDrawn = 0; // (vr_adgun_hose_info)
    BackTank                back;
    int lastHeld[2]{-1, -1}; // each hand's fuelled gun last frame (-1: none): a gun newly in a hand gives the tank its colour
    int lastWant[carriedCount]{}; // every carried slot's fuelled gun last frame, its variant + 1 (0 none): a draw from a holster
    SeenTank  seenTanks[seenMax];
    Flight    flight;
    glm::vec3 bodyFwd{1.f, 0.f, 0.f}, bodyRight{0.f, -1.f, 0.f};
    Pilot     pilots[2];
    unsigned  pilotSeed  = 0x9E3779B9u;
    double    setupCost  = 0.0;
    double    buildCost  = 0.0; // the rings' (hose, tank, their mirror image's), built once a frame for both eyes
    int       setupHoses = 0;
};

auto& tankSeat()
{
    return seat::current();
}
TankState& tankState()
{
    return seat::part<TankState>(tankSeat(), seat::Part::AdTank);
}

bool visiblePart(int n)
{
    if (n <= 0 || n >= cl.num_entities)
        return false;
    const entity_t& e = cl_entities[n];
    return e.model && e.msgtime == cl.mtime[0];
}
bool cutPart(int n)
{
    if (svstatus::local().active)
        return bodyview::local().hoseCutEdict(n);
    for (const auto& l : tankState().links)
        if (l.tank == n)
            return l.gun == 0;
    return false;
}
constexpr float pilotRate = 34.f; // particles a second: about 3 in 4 small yellow tongues, the rest blue at the tip; a spark

// Visual randomness (no sequence that matters): 0..1.
constexpr float pilotHeight = 3.f;  // units: its flames' height (vr_flamewobble.cpp's reach round them)
constexpr float pilotStir   = 40.f; // units/s its flames drift a unit of a stirring hand's lean
// `ve` (the pyro's gun, held in hand `i`) burning its pilot light this frame: small flames off its pilot pipe's tip,
// drifting forward and up, now and then a spark. None while paused or under water, nor with its fuel gone (Vittorio,
// 2026-10-18: the empty gun's tell; its clip is its fuel).
void pilotFlames(int i, const view::ViewEntity* ve)
{
    auto&      localTank   = tankState();
    const auto pilotRandom = [&]() { return vrand::lcg01(localTank.pilotSeed); };
    Pilot&     p           = localTank.pilots[i];
    glm::vec3  tipModel;
    const int  fuel = cl.stats[i == HAND_MAIN ? protocol::STAT_QVR_WEAPONCLIP : protocol::STAT_QVR_WEAPONCLIP2];
    if (!ve || !ve->ent.model || !adguns::pilotLight(adguns::variantOf(ve->ent.model->name), tipModel) ||
        !cl.worldmodel || fuel <= 0)
    {
        p.time = -1.0;
        return;
    }
    const double now      = vr_gametime;
    const float  dt       = p.time < 0.0 ? 0.f : static_cast<float>(za::clamp(now - p.time, 0.0, 0.1));
    p.time                = now;
    const glm::vec3 tip   = view::modelPoint(*ve, tipModel);
    const glm::vec3 ahead = view::modelPoint(*ve, tipModel + glm::vec3{1.f, 0.f, 0.f}) - tip;
    glm::vec3       probe = tip;
    if (glm::length(ahead) < 1e-6f || worldtrace::compiledLiquid(cl.worldmodel, probe))
    {
        return;
    }
    const glm::vec3 fwd = glm::normalize(ahead);
    // Stirred by the other hand passing it fast (vr_flamewobble.cpp): its flames carried the way the air went.
    const int hand = flamewobble::handOf(tankSeat().index, i);
    const glm::vec2 lean = flamewobble::source(0x30000u + static_cast<unsigned>(hand), tip, pilotHeight, {.hand = hand});
    const glm::vec3 stir = glm::vec3{lean, 0.f} * pilotStir;
    p.owed += dt * pilotRate;
    const glm::vec3 blue{0.42f, 0.62f, 1.f}, yellow{1.f, 0.86f, 0.32f};
    while (p.owed >= 1.f)
    {
        p.owed -= 1.f;
        p.made++;
        const float     r = pilotRandom();
        const glm::vec3 wobble{pilotRandom() - 0.5f, pilotRandom() - 0.5f, pilotRandom() - 0.5f};
        if (r < 0.08f)
        {
            particles::hotTrail(tip, fwd * 30.f + wobble * 30.f + glm::vec3{0.f, 0.f, 12.f} + stir, yellow, 0.8f, 0.3f, true);
        }
        else if (r < 0.32f)
        {
            particles::hotTrail(tip + fwd * 0.2f, fwd * 4.f + wobble * 2.f + stir, blue, 0.45f, 0.12f, false);
        }
        else
        {
            particles::hotTrail(tip + fwd * 0.5f,
                                fwd * 9.f + wobble * 4.f + glm::vec3{0.f, 0.f, 5.f} + stir,
                                yellow,
                                0.5f,
                                0.2f,
                                false);
        }
    }
}

// The cost (vr_adgun_hose_info): the last setup's seconds, smoothed.

struct AdTankScratch
{
    za::Vector<gfx::TubeRing> rings;
    za::Vector<gfx::TubeRing> mirrored;
    za::Vector<char>          pinned;
    za::Vector<float>         rests;
    auto                      members()
    {
        return qvr::mem::list(rings, mirrored, pinned, rests);
    }
};
mem::Scratch<AdTankScratch> adtankScratch{"adtank"};


// A carried gun whose tank burst lying about (QC's QVR_WPNFLAG_TANK_BURST, vr_defs.qc; vr_ad_enemyguns.qc
// VR_FuelTank_Burst): spent, no tank on the back for it, no hose. `i`: 0..1 the hands, 2.. the drawn holsters.
constexpr int weaponFlagTankBurst = 4096;

[[nodiscard]] bool tankBurst(int i)
{
    const int flags = i < 2 ? cl.stats[i == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2]
                            : view::holsterFlags(i - 2);
    return (flags & weaponFlagTankBurst) != 0;
}

// The torso as an upright elliptic cylinder round `axis` (its middle line, world), from `bottom` to `top` (world z): a
// point inside pushed out to its surface (sideways semi-axis `side`, forwards `depth`, metres in units).
// (`fwd`, `right`: the body's frame; yours by default, an armed monster's for its hose.)
void pushOutOfTorso(glm::vec3&       p,
                    const glm::vec3& axis,
                    float            bottom,
                    float            top,
                    float            side,
                    float            depth,
                    const glm::vec3& fwd,
                    const glm::vec3& right)
{
    if (p.z < bottom || p.z > top)
    {
        return;
    }
    const glm::vec3 d{p.x - axis.x, p.y - axis.y, 0.f};
    const float     x = glm::dot(d, right) / side, y = glm::dot(d, fwd) / depth;
    const float     k = x * x + y * y;
    if (k >= 1.f)
    {
        return;
    }
    const float     s   = k > 1e-8f ? 1.f / ZA_MATH_SQRTF(k) : 0.f;
    const glm::vec3 out = k > 1e-8f ? (right * (x * s * side) + fwd * (y * s * depth)) : right * side;
    p.x                 = axis.x + out.x;
    p.y                 = axis.y + out.y;
}

// An armed monster's torso round which its hose goes (pushOutOfTorso's): from its front to its back tank.
struct WornBody
{
    glm::vec3 axis{0.f}, fwd{1.f, 0.f, 0.f}, right{0.f, -1.f, 0.f};
    float     bottom{0.f}, top{0.f}, side{0.f}, depth{0.f};
};

void gatherArms(TankState& localTank)
{
    localTank.armCapCount = 0;
    avatar::Skeleton sk;
    if (!avatar::skeleton(sk))
    {
        return;
    }
    const float k = sk.m2w;
    for (int h = 0; h < 2; h++)
    {
        const glm::vec3 mid                        = glm::mix(sk.elbow[h], sk.wrist[h], 0.45f);
        localTank.armCaps[localTank.armCapCount++] = {sk.shoulder[h], sk.elbow[h], (0.056f + hoseRadius) * k};
        localTank.armCaps[localTank.armCapCount++] = {sk.elbow[h], mid, (0.05f + hoseRadius) * k};
        localTank.armCaps[localTank.armCapCount++] = {mid, sk.wrist[h], (0.036f + hoseRadius) * k};
    }
}

// The closest points of segments p0-p1 and q0-q1: their shares along each (s on p, t on q). Ericson's.


// How deep segment p0-p1 lies in capsule `c` (0: not in it), the way out of it at its deepest and its share there.
[[nodiscard]] float depthIn(const TankState&  localTank,
                            const ArmCapsule& c,
                            const glm::vec3&  p0,
                            const glm::vec3&  p1,
                            glm::vec3&        out,
                            float&            s)
{
    float t;
    closestSegments(p0, p1, c.a, c.b, s, t);
    const glm::vec3 onHose = glm::mix(p0, p1, s), onArm = glm::mix(c.a, c.b, t);
    const glm::vec3 d    = onHose - onArm;
    const float     dist = glm::length(d);
    if (dist >= c.r)
    {
        return 0.f;
    }
    out = dist > 1e-5f ? d / dist : localTank.bodyRight;
    return c.r - dist;
}

// The hose's points (`pinned` held) pushed out of the arms: each segment in an arm moved out along the way out at its
// deepest, split between its free ends by their shares (a segment whose held end is in the arm is left: the gun's own
// hand holds it there).
void pushOutOfArms(const TankState& localTank, glm::vec3* p, const char* pinned, int n)
{
    for (int k = 0; k + 1 < n; k++)
    {
        const bool f0 = !pinned[k], f1 = !pinned[k + 1];
        if (!f0 && !f1)
        {
            continue;
        }
        for (int c = 0; c < localTank.armCapCount; c++)
        {
            glm::vec3   out;
            float       s;
            const float depth = depthIn(localTank, localTank.armCaps[c], p[k], p[k + 1], out, s);
            if (depth <= 0.f)
            {
                continue;
            }
            const float w0 = f0 ? 1.f - s : 0.f, w1 = f1 ? s : 0.f;
            const float inv = w0 * w0 + w1 * w1;
            if (inv < 0.05f)
            {
                continue; // (its held end's the deepest: in the holding hand's arm)
            }
            const float lambda = depth / inv;
            p[k] += out * (lambda * w0);
            p[k + 1] += out * (lambda * w1);
        }
    }
}

// The step's depth of the hose in the arms (its segments with a free end).
void measureArms(TankState& localTank, int hand, const glm::vec3* p, const char* pinned, int n)
{
    ArmMetric& m = localTank.armMetrics[hand];
    m.worst      = 0.f;
    m.inside     = 0;
    if (localTank.armCapCount == 0)
    {
        return;
    }
    for (int k = 0; k + 1 < n; k++)
    {
        if (pinned[k] && pinned[k + 1])
        {
            continue;
        }
        float deepest = 0.f;
        for (int c = 0; c < localTank.armCapCount; c++)
        {
            glm::vec3   out;
            float       s;
            const float d       = depthIn(localTank, localTank.armCaps[c], p[k], p[k + 1], out, s);
            const bool  heldEnd = (pinned[k] && s < 0.2f) || (pinned[k + 1] && s > 0.8f);
            if (!heldEnd)
            {
                deepest = za::max(deepest, d);
            }
        }
        if (deepest > 0.f)
        {
            m.inside++;
            m.worst = za::max(m.worst, deepest);
        }
    }
    m.peak = za::max(m.peak, m.worst);
    m.sum += m.worst;
    m.steps++;
}

void hide(Hose& h)
{
    h.live    = false;
    h.variant = -1;
    h.cord.hide();
    h.p.clear();
    h.prev.clear();
    h.gun = h.tank = 0;
    h.lying        = false;
}

// The rings reflected by the body's mirror image.
void reflect(const za::Vector<gfx::TubeRing>& in, const glm::mat4& mirror, za::Vector<gfx::TubeRing>& out)
{
    out.clear();
    const glm::mat3 turn{mirror};
    for (const gfx::TubeRing& r : in)
    {
        gfx::TubeRing m = r;
        m.mid           = glm::vec4{glm::vec3{mirror * glm::vec4{glm::vec3{r.mid}, 1.f}}, r.mid.w};
        m.across        = glm::vec4{turn * glm::vec3{r.across}, 0.f};
        m.along         = glm::vec4{turn * glm::vec3{r.along}, 0.f};
        m.lampDir       = glm::vec4{turn * glm::vec3{r.lampDir}, 0.f};
        out.pushBack(m);
    }
}

[[nodiscard]] float hoseLength(const Hose& h)
{
    float length = 0.f;
    for (za::SizeT k = 0; k + 1 < h.p.size(); k++)
    {
        length += glm::distance(h.p[k], h.p[k + 1]);
    }
    return length;
}


// vr_adgun_hose_info: the back tank, each carried gun's hose (its gun, its ends, its length and sag, how far into the
// torso its worst point lies), the world's tanks, ropes and hoses, and the cost.
void info_f()
{
    auto& localTank = tankState();
    int   loose = 0, worn = 0, stubs = 0;
    for (const auto& link : localTank.links)
        if (visiblePart(link.tank))
        {
            if (!link.gun)
                ++stubs;
            else if (link.wearer)
                ++worn;
            else if (link.length >= 0.f)
                ++loose;
        }
    int looseRopes = 0, chains = 0;
    for (const auto& hose : localTank.worldHoses)
    {
        looseRopes += hose.live && hose.lying && hose.p.size() > 1;
        chains += hose.live && hose.variant == flailVariant && hose.p.size() > 1;
    }
    Con_Printf("adgun replicas: loose=%d worn=%d stubs=%d attached=%d drawn=%d ropes=%d chains=%d\n",
               loose,
               worn,
               stubs,
               localTank.wornCount,
               localTank.stubsDrawn,
               looseRopes,
               chains);
    Con_Printf(
        "adgun hose: on %g, route %s, tank at %g %g %g, %.3f ms a frame stepping %d hose(s), %.3f ms building their "
        "rings, %.1f units a metre\n",
        vr_adgun_hose.value,
        vr_adgun_hose_route.value != 0.f ? "shoulder" : "hip",
        vr_adgun_tank_x.value,
        vr_adgun_tank_y.value,
        vr_adgun_tank_z.value,
        localTank.setupCost * 1000.0,
        localTank.setupHoses,
        localTank.buildCost * 1000.0,
        units::metresToUnits());
    Con_Printf("adgun pilot light: %d and %d particles made (main, off hand)\n",
               localTank.pilots[HAND_MAIN].made,
               localTank.pilots[1 - HAND_MAIN].made);
    Con_Printf("adgun hose cut: on %g, least speed %g m/s, %d lying hoses to cut, %d stubs drawn\n",
               vr_adgun_hosecut.value,
               vr_adgun_hosecut_speed.value,
               looseRopes,
               localTank.stubsDrawn);
    for (const Hose& h : localTank.stubs)
    {
        if (h.live && h.p.size() > 0)
        {
            Con_Printf(
                "adgun hose stub: entity %d, variant %d, from %.1f %.1f %.1f, its free end %.1f %.1f %.1f (%.1f units "
                "below its start), %s\n",
                h.gun,
                h.variant,
                h.p[0].x,
                h.p[0].y,
                h.p[0].z,
                h.p.back().x,
                h.p.back().y,
                h.p.back().z,
                h.p[0].z - h.p.back().z,
                h.cord.visible() ? "drawn" : "hidden");
        }
    }
    const float u2cm = 100.f / units::metresToUnits();
    Con_Printf("adgun hose arms: %s, %d arm capsules\n",
               vr_adgun_hose_arms.value != 0.f ? "kept out" : "not collided",
               localTank.armCapCount);
    for (int i = 0; i < 2; i++)
    {
        ArmMetric& m = localTank.armMetrics[i];
        Con_Printf("adgun hose arms %s: now %.2f cm deep (%d segments in), deepest %.2f cm, mean %.2f cm over %d steps\n",
                   i == HAND_MAIN ? "main" : "off",
                   m.worst * u2cm,
                   m.inside,
                   m.peak * u2cm,
                   m.steps ? static_cast<float>(m.sum / m.steps) * u2cm : 0.f,
                   m.steps);
        m = ArmMetric{};
    }
    int carriedLive = 0;
    for (const Hose& h : localTank.carried)
    {
        carriedLive += h.live ? 1 : 0;
    }
    Con_Printf(
        "adgun tank flight: %s (%s), variant %d, %.2f s in, at %.1f units from where it lay, %.1f from its place on the "
        "back, its up %.2f; %d flown, the first frame %.2f units from where it lay; worn tanks %d\n",
        localTank.flight.on ? "flying" : "none",
        localTank.flight.own ? "the back tank" : "one more",
        localTank.flight.variant,
        localTank.flight.on ? static_cast<float>(vr_gametime - localTank.flight.start) : 0.f,
        glm::distance(localTank.flight.own ? localTank.back.tank : localTank.flight.tank, localTank.flight.from),
        glm::distance(localTank.flight.own ? localTank.back.tank : localTank.flight.tank,
                      body::chestAnchor(hands::current(),
                                        glm::vec3{vr_adgun_tank_x.value, vr_adgun_tank_y.value, vr_adgun_tank_z.value}) -
                          glm::vec3{0.f, 0.f, adguns::tankHeightM * 0.5f * units::metresToUnits()}),
        (localTank.flight.own ? localTank.back.axis : localTank.flight.axis).z,
        localTank.flight.flights,
        localTank.flight.firstGap,
        localTank.wornCount);
    for (int k = 0; k < localTank.wornCount; k++)
    {
        const entity_t& t     = cl_entities[localTank.worn[k].tank];
        const entity_t& m     = cl_entities[localTank.worn[k].wearer];
        const Hose*     drawn = nullptr;
        for (const Hose& h : localTank.worldHoses)
        {
            drawn = h.live && h.tank == localTank.worn[k].tank ? &h : drawn;
        }
        Con_Printf("adgun worn tank %d on %d (gun %d): %.1f units from its wearer's origin; hose %s, %d rings\n",
                   localTank.worn[k].tank,
                   localTank.worn[k].wearer,
                   localTank.worn[k].gun,
                   glm::distance(geom::vec(t.origin), geom::vec(m.origin)),
                   drawn ? "drawn" : "none",
                   drawn ? static_cast<int>(drawn->hoseRings.count) : 0);
    }
    Con_Printf("adgun back tank: %s, variant %d, %d hose(s) to it, model %s\n",
               localTank.back.live ? "on the back" : "none",
               localTank.back.variant,
               carriedLive,
               localTank.back.live && localTank.back.modelName ? localTank.back.modelName : "none");
    const float m2u = units::metresToUnits();
    for (int i = 0; i < carriedCount; i++)
    {
        const Hose& h = localTank.carried[i];
        char        where[24];
        if (i < 2)
        {
            q_snprintf(where, sizeof(where), "%s", i == HAND_MAIN ? "main" : "off");
        }
        else
        {
            q_snprintf(where, sizeof(where), "holster %d", i - 2);
        }
        if (!h.live || h.p.size() < 2)
        {
            if (i < 2)
            {
                Con_Printf("adgun hose %s: none\n", where);
            }
            continue;
        }
        float lowest = 1e9f;
        for (const glm::vec3& q : h.p)
        {
            lowest = za::min(lowest, q.z);
        }
        Con_Printf(
            "adgun hose %s: variant %d, outlet %.2f, clip %s %.2f, inlet %.2f (units off), length %.2f m, lowest %.2f m "
            "under the inlet, %d rings; drawn %d hose rings, %d in the body's mirror image\n",
            where,
            h.variant,
            glm::distance(h.p[0], h.outlet),
            h.clipped ? "on" : "none",
            h.clipped ? glm::distance(h.p[static_cast<za::SizeT>(clipNode)], h.clip) : 0.f,
            glm::distance(h.p.back(), h.inlet),
            hoseLength(h) / m2u,
            (h.inlet.z - lowest) / m2u,
            h.cord.rings(),
            static_cast<int>(h.hoseRings.count),
            static_cast<int>(h.hoseMirror.count));
    }
    int tanks, guns, paired, orphans, bare;
    bodyview::local().serverCounts(tanks, guns, paired, orphans, bare);
    int ropes = 0, joined = 0;
    bodyview::local().forEachFuelRope([&](int, int, float, bool j)
    {
        ropes++;
        joined += j ? 1 : 0;
    });
    Con_Printf(
        "adgun world tanks: %d tanks, %d fuelled guns lying about, %d paired, %d orphan tanks, %d guns without a tank; "
        "%d ropes (%d joined)\n",
        tanks,
        guns,
        paired,
        orphans,
        bare,
        ropes,
        joined);
    bodyview::local().forEachFuelRope([&](int gun, int tank, float length, bool j)
    {
        const bool seen = gun > 0 && gun < cl.num_entities && tank > 0 && tank < cl.num_entities;
        const float apart = seen ? glm::distance(geom::vec(cl_entities[gun].origin), geom::vec(cl_entities[tank].origin))
                                 : -1.f;
        const Hose* drawn = nullptr;
        for (const Hose& h : localTank.worldHoses)
        {
            if (h.live && h.gun == gun && h.tank == tank)
            {
                drawn = &h;
            }
        }
        int inSolid = 0;
        if (drawn && cl.worldmodel)
        {
            for (glm::vec3 q : drawn->p)
            {
                inSolid += Mod_PointInLeaf(&q.x, cl.worldmodel)->contents == CONTENTS_SOLID ? 1 : 0;
            }
        }
        Con_Printf(
            "adgun world rope: gun %d, tank %d, %s, most %.2f m, apart %.2f m (%s); hose %s: %.2f m of %.2f m, %d points in "
            "the world, %d hose rings\n",
            gun,
            tank,
            j ? "joined" : "not joined",
            length / m2u,
            apart / m2u,
            apart <= length + 0.5f ? "within" : "PAST",
            drawn ? "drawn" : "none",
            drawn ? hoseLength(*drawn) / m2u : 0.f,
            drawn ? drawn->length / m2u : 0.f,
            inSolid,
            drawn ? static_cast<int>(drawn->hoseRings.count) : 0);
    });
    // The flails' chains lying about (the same world lines: vr_flail_info has their ropes).
    for (const Hose& h : localTank.worldHoses)
    {
        if (!h.live || h.variant != flailVariant)
        {
            continue;
        }
        int inSolid = 0;
        for (glm::vec3 q : h.p)
        {
            inSolid += cl.worldmodel && Mod_PointInLeaf(&q.x, cl.worldmodel)->contents == CONTENTS_SOLID ? 1 : 0;
        }
        Con_Printf("adgun world flail chain: handle %d, head %d: %.2f m of %.2f m, %d points in the world, %d links, %s\n",
                   h.gun,
                   h.tank,
                   hoseLength(h) / m2u,
                   h.length / m2u,
                   inSolid,
                   h.cord.links(),
                   h.still > 90 ? "lying still" : "moving");
    }
}

// A carried gun's hose (in hand `i` < 2, or holster i - 2) stepped from the back tank to the gun `ve` (variant
// `variant`): a hand's through its clip, a holster's straight.
void stepCarried(int i, int variant, const view::ViewEntity& ve, const glm::vec3& torso, bool armsCollide)
{
    auto&           localTank = tankState();
    Hose&           h         = localTank.carried[i];
    const float     m2u       = units::metresToUnits();
    const glm::vec3 worldUp{0.f, 0.f, 1.f};
    const bool      hand     = i < 2;
    const float     side     = i == HAND_MAIN ? 1.f : -1.f; // the body's right for the main hand
    const bool      shoulder = vr_adgun_hose_route.value != 0.f;
    // (each hose's outlet a little apart from the others': not one inside another)
    const float spread = (static_cast<float>(i % 4) - 1.5f) * 0.006f * m2u;
    h.outlet  = localTank.back.tank - localTank.back.axis * (adguns::tankNeckM * m2u) + localTank.bodyRight * spread;
    h.clipped = hand;
    h.clip    = shoulder ? torso + localTank.bodyRight * (side * 0.14f * m2u) + worldUp * (0.24f * m2u)
                         : torso + localTank.bodyRight * (side * 0.22f * m2u) - worldUp * (0.3f * m2u);
    glm::vec3 inletModel, inletDirModel;
    (void)adguns::hoseInlet(variant, inletModel, inletDirModel);
    h.inlet                  = view::modelPoint(ve, inletModel);
    const glm::vec3 inletDir = view::modelPoint(ve, inletModel + inletDirModel) - h.inlet;
    // A hand's two pieces' lengths: the tank's to the clip a little slack, the clip's to the gun as far as the gun is
    // (stretching: a hose pays out through its clip) with slack, at least 30 cm. A holster's: one piece, slack.
    const float lenA      = glm::distance(h.outlet, h.clip) * 1.15f + 0.04f * m2u;
    const float lenB      = za::max(glm::distance(h.clip, h.inlet) * 1.15f, 0.3f * m2u);
    const float lenAll    = za::max(glm::distance(h.outlet, h.inlet) * 1.2f + 0.08f * m2u, 0.3f * m2u);
    const auto  pieceRest = [&](int k)
    {
        if (!hand)
        {
            return lenAll / static_cast<float>(nodes - 1);
        }
        return k < clipNode ? lenA / static_cast<float>(clipNode) : lenB / static_cast<float>(nodes - 1 - clipNode);
    };

    const bool fresh = !h.live || h.variant != variant || h.p.size() != static_cast<za::SizeT>(nodes) ||
                       glm::distance(localTank.back.tank, h.lastTank) > 1.f * m2u;
    if (fresh)
    {
        // Laid along the way: the tank to the clip, the clip to the gun (a holster's: the tank to the gun), sagging.
        h.p.clear();
        h.prev.clear();
        for (int k = 0; k < nodes; k++)
        {
            glm::vec3 a = h.outlet, b = h.inlet;
            float     t = static_cast<float>(k) / static_cast<float>(nodes - 1);
            if (hand)
            {
                t = k <= clipNode ? static_cast<float>(k) / static_cast<float>(clipNode)
                                  : static_cast<float>(k - clipNode) / static_cast<float>(nodes - 1 - clipNode);
                a = k <= clipNode ? h.outlet : h.clip;
                b = k <= clipNode ? h.clip : h.inlet;
            }
            const glm::vec3 q = glm::mix(a, b, t) - worldUp * (ZA_MATH_SINF(t * 3.14159265f) * 0.05f * m2u);
            h.p.pushBack(q);
            h.prev.pushBack(q);
        }
        h.lastDt   = 0.f;
        h.time     = vr_gametime;
        h.lastTank = localTank.back.tank;
    }
    h.live         = true;
    h.variant      = variant;
    const float dt = fresh ? 1.f / 90.f : static_cast<float>(za::clamp(vr_gametime - h.time, 1.0 / 500.0, 1.0 / 20.0));
    if (!fresh && vr_gametime == h.time)
    {
        return; // (paused: no step)
    }

    // The body's movement carries the hose along whole (it is all on the body); the gun's own swings it.
    const glm::vec3 carriedBy = localTank.back.tank - h.lastTank;
    for (int k = 1; k < nodes - 1; k++)
    {
        h.p[static_cast<za::SizeT>(k)] += carriedBy;
        h.prev[static_cast<za::SizeT>(k)] += carriedBy;
    }
    za::Vector<char>& pinned = adtankScratch.pinned;
    pinned.clear();
    pinned.resize(static_cast<za::SizeT>(nodes), static_cast<char>(0));
    pinned[0]                                 = 1;
    pinned[static_cast<za::SizeT>(nodes - 1)] = 1;
    h.p[0]                                    = h.outlet;
    if (hand)
    {
        pinned[static_cast<za::SizeT>(clipNode)] = 1;
        h.p[static_cast<za::SizeT>(clipNode)]    = h.clip;
    }
    h.p.back() = h.inlet;
    // Leaving the gun along its inlet's way (a stiff stub at each end).
    h.p[static_cast<za::SizeT>(nodes - 2)] = h.inlet + glm::normalize(inletDir + glm::vec3{1e-6f}) * pieceRest(nodes - 2);
    pinned[static_cast<za::SizeT>(nodes - 2)] = 1;
    h.p[1]                                    = h.outlet - localTank.back.axis * pieceRest(0);
    pinned[1]                                 = 1;
    verlet::fall(h.p.data(), h.prev.data(), pinned.data(), static_cast<za::SizeT>(nodes), dt, h.lastDt, 2.5f, 9.81f * m2u);
    za::Vector<float>& rests = adtankScratch.rests;
    rests.clear();
    for (int k = 0; k + 1 < nodes; k++)
    {
        rests.pushBack(pieceRest(k));
    }
    for (int pass = 0; pass < 3; pass++)
    {
        verlet::holdLengths(h.p.data(), pinned.data(), static_cast<za::SizeT>(nodes), rests.data(), 6, 1.f);
        for (int k = 0; k < nodes; k++)
        {
            if (!pinned[static_cast<za::SizeT>(k)])
            {
                pushOutOfTorso(h.p[static_cast<za::SizeT>(k)],
                               torso,
                               torso.z - 0.55f * m2u,
                               torso.z + 0.22f * m2u,
                               (0.2f + hoseRadius) * m2u,
                               (0.14f + hoseRadius) * m2u,
                               localTank.bodyFwd,
                               localTank.bodyRight);
            }
        }
        if (armsCollide)
        {
            pushOutOfArms(localTank, h.p.data(), pinned.data(), nodes);
        }
    }
    if (hand)
    {
        measureArms(localTank, i, h.p.data(), pinned.data(), nodes);
    }
    h.lastDt   = dt;
    h.time     = vr_gametime;
    h.lastTank = localTank.back.tank;
    coil::Style style;
    style.turns      = 0;
    style.wireRadius = hoseRadius;
    style.albedo     = hoseColour(localTank.back.variant);
    h.cord.shape(h.p.data(), h.p.size(), style);
}

// A client entity as the view draws it (its networked scale and offset), for modelPoint; false if it is not there now.
[[nodiscard]] bool drawnEntity(int num, view::ViewEntity& out)
{
    if (!visiblePart(num))
    {
        return false;
    }
    const entity_t& e = cl_entities[num];
    if (e.model->type != mod_alias)
    {
        return false;
    }
    out           = view::ViewEntity{};
    out.ent       = e;
    out.visible   = true;
    out.netEntity = num;
    return true;
}

// The world hose of the pair (`gun`, `tank`) lying about, its rope `rope` units at most, stepped into `h`: from the
// tank's outlet to the gun's inlet, as long as the rope and its ends' reach from the bodies' middles (never stretched),
// falling, lying on the world (Verlet's collide). Left as it lies once its ends have stayed still a while.
// A world line (a hose, a flail's chain lying about) of `length` units from `outlet` (leaving it along `outletDir`) to
// `inlet` (`inletDir`), `radius` metres thick, stepped into `h` and shaped in `style`.
void stepLine(Hose&              h,
              int                gun,
              int                tank,
              int                variant,
              const glm::vec3&   outlet,
              const glm::vec3&   outletDir,
              const glm::vec3&   inlet,
              const glm::vec3&   inletDir,
              float              length,
              float              radius,
              const coil::Style& style,
              const WornBody*    body = nullptr);

void stepWorld(Hose& h, int gun, int tank, float rope, const view::ViewEntity& g, const view::ViewEntity& t, const WornBody* body = nullptr)
{
    const int variant = adguns::variantOf(g.ent.model->name);
    glm::vec3 inletModel, inletDirModel;
    (void)adguns::hoseInlet(variant, inletModel, inletDirModel);
    const glm::vec3 inlet       = view::modelPoint(g, inletModel);
    const glm::vec3 inletDir    = view::modelPoint(g, inletModel + inletDirModel) - inlet;
    const glm::vec3 outletModel = adguns::tankOutlet();
    const glm::vec3 outlet      = view::modelPoint(t, outletModel);
    const glm::vec3 outletDir   = view::modelPoint(t, outletModel - glm::vec3{0.f, 0.f, 1.f}) - outlet;
    const glm::vec3 gunMid{g.ent.origin[0], g.ent.origin[1], g.ent.origin[2]},
        tankMid{t.ent.origin[0], t.ent.origin[1], t.ent.origin[2]};
    const float length = (rope + glm::distance(gunMid, inlet) + glm::distance(tankMid, outlet)) * 1.02f;
    coil::Style style;
    style.turns      = 0;
    style.wireRadius = hoseRadius;
    style.albedo     = hoseColour(variant);
    stepLine(h, gun, tank, variant, outlet, outletDir, inlet, inletDir, length, hoseRadius, style, body);
}

// A flail lying about's chain (QC vr_ad_melee.qc "The flail lying about"): from the head's ring to the handle's tip, as
// long as its rope (vr_box3d.cpp syncPropRopes: tip to ring), the hands' chain's links (vr_flail.cpp).
void stepFlail(Hose& h, int handle, int head, float rope, const view::ViewEntity& g, const view::ViewEntity& t)
{
    glm::vec3 tip, tipDir, ring, ringDir;
    if (!flail::lyingEnds(g, t, tip, tipDir, ring, ringDir))
    {
        hide(h);
        return;
    }
    stepLine(h, handle, head, flailVariant, ring, ringDir, tip, tipDir, rope * 1.02f, flailChainRadius, flail::chainStyle());
}

void stepLine(Hose&              h,
              int                gun,
              int                tank,
              int                variant,
              const glm::vec3&   outlet,
              const glm::vec3&   outletDir,
              const glm::vec3&   inlet,
              const glm::vec3&   inletDir,
              float              length,
              float              radius,
              const coil::Style& style,
              const WornBody*    body)
{
    const float m2u          = units::metresToUnits();
    const float rest         = length / static_cast<float>(worldNodes - 1);
    const bool  networkCurve = h.lying && (!svstatus::local().active || !menuserver::local().allLocal());
    const bool fresh = h.networkCurve != networkCurve || !h.live || h.gun != gun || h.tank != tank ||
                       h.variant != variant || h.p.size() != static_cast<za::SizeT>(worldNodes) ||
                       glm::distance(outlet, h.lastOutlet) > 2.f * m2u || glm::distance(inlet, h.lastInlet) > 2.f * m2u;
    if (fresh)
    {
        // Laid from the tank to the gun, sagging (the slack's middle hangs, then falls onto the floor).
        h.p.clear();
        h.prev.clear();
        for (int k = 0; k < worldNodes; k++)
        {
            const float     s = static_cast<float>(k) / static_cast<float>(worldNodes - 1);
            const glm::vec3 q = glm::mix(outlet, inlet, s);
            h.p.pushBack(q);
            h.prev.pushBack(q);
        }
        h.touching.clear();
        h.touching.resize(static_cast<za::SizeT>(worldNodes), static_cast<char>(0));
        h.lastDt = 0.f;
        h.time   = vr_gametime;
        h.still  = 0;
    }
    const bool moved = fresh || glm::distance(outlet, h.lastOutlet) > 0.05f ||
                       glm::distance(inlet, h.lastInlet) > 0.05f || h.length != length;
    h.still          = moved ? 0 : h.still + 1;
    h.live           = true;
    h.variant        = variant;
    h.gun            = gun;
    h.tank           = tank;
    h.length         = length;
    h.networkCurve   = networkCurve;
    h.lastOutlet     = outlet;
    h.lastInlet      = inlet;
    const float dt = fresh ? 1.f / 90.f : static_cast<float>(za::clamp(vr_gametime - h.time, 1.0 / 500.0, 1.0 / 20.0));
    if ((!fresh && vr_gametime == h.time) || h.still > 90)
    {
        return; // (paused, or lying still: as it lies)
    }
    if (networkCurve)
    {
        tether(h.p.data(), outlet, inlet, length, radius * m2u, worldtrace::clientLine);
        h.time = vr_gametime;
        h.cord.shape(h.p.data(), h.p.size(), style);
        return;
    }
    za::Vector<char>& pinned = adtankScratch.pinned;
    pinned.clear();
    pinned.resize(static_cast<za::SizeT>(worldNodes), static_cast<char>(0));
    pinned[0] = pinned[1]                          = 1;
    pinned[static_cast<za::SizeT>(worldNodes - 2)] = pinned[static_cast<za::SizeT>(worldNodes - 1)] = 1;
    h.p[0]                                                                                          = outlet;
    h.p[1]                                      = outlet + glm::normalize(outletDir + glm::vec3{1e-6f}) * rest;
    h.p.back()                                  = inlet;
    h.p[static_cast<za::SizeT>(worldNodes - 2)] = inlet + glm::normalize(inletDir + glm::vec3{1e-6f}) * rest;
    h.from.clear();
    for (const glm::vec3& q : h.p)
    {
        h.from.pushBack(q);
    }
    verlet::fall(h.p.data(), h.prev.data(), pinned.data(), static_cast<za::SizeT>(worldNodes), dt, h.lastDt, 2.5f, 9.81f * m2u);
    za::Vector<float>& rests = adtankScratch.rests;
    rests.clear();
    rests.resize(static_cast<za::SizeT>(worldNodes - 1), rest);
    verlet::holdLengths(h.p.data(), pinned.data(), static_cast<za::SizeT>(worldNodes), rests.data(), 30, 1.f);
    for (int pass = 0; body && pass < 3; pass++)
    {
        // (an armed monster's: round its torso, from its back tank to its gun in front)
        for (int k = 0; k < worldNodes; k++)
        {
            if (!pinned[static_cast<za::SizeT>(k)])
            {
                pushOutOfTorso(h.p[static_cast<za::SizeT>(k)],
                               body->axis,
                               body->bottom,
                               body->top,
                               body->side,
                               body->depth,
                               body->fwd,
                               body->right);
            }
        }
        verlet::holdLengths(h.p.data(), pinned.data(), static_cast<za::SizeT>(worldNodes), rests.data(), 8, 1.f);
    }
    verlet::collide(worldtrace::clientLine,
                    h.p.data(),
                    h.prev.data(),
                    h.from.data(),
                    pinned.data(),
                    static_cast<za::SizeT>(worldNodes),
                    radius * m2u,
                    0.2f,
                    nullptr,
                    h.touching.data());
    h.lastDt = dt;
    h.time   = vr_gametime;
    h.cord.shape(h.p.data(), h.p.size(), style);
}

// The world hoses: each rope the server holds (the nearest worldHoseMax within worldReach of the eyes) a hose.
void setupWorld(const hands::State& s)
{
    auto&           localTank = tankState();
    const glm::vec3 eye       = 0.5f * (s.eyeOrigin[0] + s.eyeOrigin[1]);
    struct Pair
    {
        int   gun, tank;
        float rope, dist;
        bool  flail;  // a flail lying about's chain (gun its handle, tank its head)
        int   wearer; // an armed monster's back tank and the gun it holds: the monster (0: lying about)
    };
    Pair       pairs[worldHoseMax];
    int        count    = 0;
    const auto consider = [&](int gun, int tank, float rope, bool flail, int wearer)
    {
        if (tank <= 0 || tank >= cl.num_entities)
        {
            return;
        }
        const float d = glm::distance(eye, geom::vec(cl_entities[tank].origin));
        if (d > worldReach)
        {
            return;
        }
        int at = count < worldHoseMax ? count++ : -1;
        if (at < 0)
        {
            // (full: the farthest given way)
            int farthest = 0;
            for (int k = 1; k < worldHoseMax; k++)
            {
                farthest = pairs[k].dist > pairs[farthest].dist ? k : farthest;
            }
            at = pairs[farthest].dist > d ? farthest : -1;
        }
        if (at >= 0)
        {
            pairs[at] = Pair{gun, tank, rope, d, flail, wearer};
        }
    };
    if (cl.worldmodel && svstatus::local().active && vr_adgun_tank_world.value != 0.f)
    {
        bodyview::local().forEachFuelRope([&](int gun, int tank, float rope, bool)
        { consider(gun, tank, rope, false, 0); });
    }
    if (cl.worldmodel && !svstatus::local().active)
        for (const auto& l : localTank.links)
        {
            const bool chain   = l.length < 0.f;
            const bool enabled = chain ? vr_flail_world.value != 0.f : vr_adgun_tank_world.value != 0.f;
            if (enabled && !l.wearer && l.length != 0.f && visiblePart(l.gun) && visiblePart(l.tank))
                consider(l.gun, l.tank, chain ? -l.length : l.length, chain, 0);
        }
    if (cl.worldmodel && svstatus::local().active && vr_flail_world.value != 0.f)
    {
        bodyview::local().forEachFlailRope([&](int handle, int head, float rope, bool, float)
        { consider(handle, head, rope, true, 0); });
    }
    const float m2u = units::metresToUnits();
    for (int k = 0; k < localTank.wornCount; k++)
    {
        // (its "rope": round the body from the back to the gun in front, as far as they are apart and some)
        const Worn& w = localTank.worn[k];
        if (w.gun > 0 && w.gun < cl.num_entities && w.tank < cl.num_entities)
        {
            const entity_t& g     = cl_entities[w.gun];
            const entity_t& t     = cl_entities[w.tank];
            const float     apart = glm::distance(geom::vec(g.origin), geom::vec(t.origin));
            consider(w.gun, w.tank, apart * 1.15f + 0.12f * m2u, false, w.wearer);
        }
    }
    const int frame = host_framecount;
    for (int k = 0; k < count; k++)
    {
        view::ViewEntity g, t;
        if (!drawnEntity(pairs[k].gun, g) || !drawnEntity(pairs[k].tank, t) ||
            (!pairs[k].flail && !fuelled(adguns::variantOf(g.ent.model->name))))
        {
            continue;
        }
        // Its hose of the last frame, else a free one.
        Hose* h = nullptr;
        for (Hose& x : localTank.worldHoses)
        {
            if (x.live && x.gun == pairs[k].gun && x.tank == pairs[k].tank)
            {
                h = &x;
                break;
            }
        }
        for (int f = 0; !h && f < worldHoseMax; f++)
        {
            h = localTank.worldHoses[f].live || localTank.worldHoses[f].seen == frame ? nullptr : &localTank.worldHoses[f];
        }
        if (!h)
        {
            continue;
        }
        h->seen  = frame;
        h->lying = !pairs[k].flail && pairs[k].wearer <= 0;
        if (pairs[k].flail)
        {
            stepFlail(*h, pairs[k].gun, pairs[k].tank, pairs[k].rope, g, t);
        }
        else if (pairs[k].wearer > 0 && pairs[k].wearer < cl.num_entities)
        {
            // Round its torso: an upright ellipse from its chest's front (8 units ahead of its origin) to its tank's
            // front, as wide as its shoulders, from under the tank's bottom to over its top.
            const entity_t& m = cl_entities[pairs[k].wearer];
            WornBody        b;
            glm::vec3       fwd, right, up;
            hands::angleVectors({0.f, m.angles[1], 0.f}, fwd, right, up);
            b.fwd   = glm::normalize(glm::vec3{fwd.x, fwd.y, 0.f});
            b.right = glm::normalize(glm::vec3{right.x, right.y, 0.f});
            const glm::vec3 o{m.origin[0], m.origin[1], m.origin[2]};
            const glm::vec3 tm{t.ent.origin[0], t.ent.origin[1], t.ent.origin[2]};
            const float     backFace = glm::dot(tm - o, b.fwd) + (adguns::tankRadiusM * m2u + 0.5f);
            const float     front    = 8.f;
            b.depth                  = za::max((front - backFace) * 0.5f, 4.f) + hoseRadius * m2u;
            b.axis                   = o + b.fwd * ((front + backFace) * 0.5f);
            b.side                   = 9.f + hoseRadius * m2u;
            b.bottom                 = tm.z - adguns::tankHeightM * 0.5f * m2u - 4.f;
            b.top                    = tm.z + adguns::tankHeightM * 0.5f * m2u + 6.f;
            stepWorld(*h, pairs[k].gun, pairs[k].tank, pairs[k].rope, g, t, &b);
        }
        else
        {
            stepWorld(*h, pairs[k].gun, pairs[k].tank, pairs[k].rope, g, t);
        }
        localTank.setupHoses++;
    }
    for (Hose& h : localTank.worldHoses)
    {
        if (h.live && h.seen != frame)
        {
            hide(h);
        }
    }
}

// A hose's rings built (once a frame) and drawn.
void drawHose(Hose& h, bool cloned, const glm::mat4& mirror)
{
    auto& localTank = tankState();
    if (!h.live || !h.cord.visible())
    {
        return;
    }
    if (h.builtFrame != host_framecount)
    {
        h.builtFrame = host_framecount;
        QVR_PROFILE("ad hoses build");
        const double        t0 = Sys_DoubleTime();
        const hands::State& s  = hands::current();
        const bool built       = h.cord.build(0.5f * (s.eyeOrigin[0] + s.eyeOrigin[1]), adtankScratch.rings, h.sides);
        if (built && !h.cord.flat() && !adtankScratch.rings.empty())
        {
            // Anchor corrugation at the gun inlet (last ring) so paying out through the clip never slides the ridges.
            const float totalLen = adtankScratch.rings.back().along.w;
            for (gfx::TubeRing& r : adtankScratch.rings)
            {
                r.along.w = totalLen - r.along.w;
            }
        }
        h.hoseRings         = built ? gfx::uploadTube(adtankScratch.rings) : gfx::TubeBatch{};
        h.hoseMirror        = built && cloned ? (reflect(adtankScratch.rings, mirror, adtankScratch.mirrored),
                                                 gfx::uploadTube(adtankScratch.mirrored))
                                              : gfx::TubeBatch{};
        localTank.buildCost = localTank.buildCost * 0.9 + (Sys_DoubleTime() - t0) * 0.1;
    }
    QVR_GPU_PROFILE("ad hoses draw");
    const glm::vec3 albedo = h.cord.albedo();
    const glm::vec3 rust   = h.cord.flat() ? h.cord.rust() : glm::vec3{0.f}; // (a flail's chain: rusted links, faceted)
    const int       pattern = h.cord.flat() ? 0 : 4; // (4: corrugated matte rubber hose; 0: faceted flail chain)
    if (h.hoseRings.count)
    {
        gfx::drawTube(h.hoseRings, h.sides, albedo, keyLight, rust, h.cord.flat(), 1.f, pattern);
    }
    if (h.hoseMirror.count)
    {
        gfx::drawTube(h.hoseMirror, h.sides, albedo, keyLight, rust, h.cord.flat(), 1.f, pattern);
    }
}


// The tanks drawn this frame near the eyes (lying about, on an armed monster's back) remembered: where, which way up.
// (Not one cut free of its gun: no gun taken flies it to the back.)
void updateSeen(const glm::vec3& eye)
{
    auto&        localTank = tankState();
    const float  m2u       = units::metresToUnits();
    const double now       = vr_gametime;
    for (const int n : entlists::here(ENTLIST_TANK))
    {
        const entity_t& e = cl_entities[n];
        if (!e.model || e.model->type != mod_alias || !modelmeta::has(e.model, modelmeta::Trait::FuelTank) ||
            e.msgtime != cl.mtime[0])
        {
            continue;
        }
        const int        variant = adguns::tankVariantOf(e.model->name);
        view::ViewEntity ve;
        if (variant < 0 || !drawnEntity(n, ve) || glm::distance(eye, geom::vec(e.origin)) > 6.f * m2u || cutPart(n))
        {
            continue;
        }
        SeenTank* slot = nullptr;
        for (SeenTank& t : localTank.seenTanks)
        {
            slot = t.num == n ? &t : slot;
        }
        for (SeenTank& t : localTank.seenTanks)
        {
            slot = !slot && t.seen < now - 1.0 ? &t : slot; // (a free one: none drawn within the last second)
        }
        if (!slot)
        {
            continue;
        }
        slot->num           = n;
        slot->variant       = variant;
        slot->bottom        = view::modelPoint(ve, glm::vec3{0.f, 0.f, -adguns::tankHeightM * 0.5f * m2u});
        const glm::vec3 top = view::modelPoint(ve, glm::vec3{0.f, 0.f, adguns::tankHeightM * 0.5f * m2u});
        slot->axis = glm::distance(top, slot->bottom) > 1e-3f ? glm::normalize(top - slot->bottom) : glm::vec3{0.f, 0.f, 1.f};
        slot->seen = now;
    }
}

// Gun `variant` just taken into a hand at `gunAt`: the tank drawn there lately (the nearest of its kind within 1.6 m,
// drawn within the last 0.3 s) flies to the back.
void startFlight(int variant, const glm::vec3& gunAt)
{
    auto&        localTank = tankState();
    const float  m2u       = units::metresToUnits();
    const double now       = vr_gametime;
    SeenTank*    best      = nullptr;
    float        bestD     = 1.6f * m2u;
    for (SeenTank& t : localTank.seenTanks)
    {
        const float d = glm::distance(t.bottom, gunAt);
        if (t.variant == variant && t.seen >= now - 0.3 && d < bestD)
        {
            best  = &t;
            bestD = d;
        }
    }
    if (!best || vr_adgun_tank_pickup_time.value <= 0.f)
    {
        return;
    }
    localTank.flight.on       = true;
    localTank.flight.own      = !localTank.back.live;
    localTank.flight.variant  = variant;
    localTank.flight.from     = best->bottom;
    localTank.flight.fromAxis = best->axis;
    localTank.flight.start    = now;
    localTank.flight.flights++;
    localTank.flight.firstGap = -1.f;
    best->seen                = -1.0; // (taken: not another hand's too)
}

// The flight now, from where the tank was to `target` (the back tank's bottom, upright): its place and its up; false
// once it has arrived.
bool flyNow(const glm::vec3& target, glm::vec3& at, glm::vec3& axis)
{
    auto&       localTank = tankState();
    const float dur       = vr_adgun_tank_pickup_time.value;
    const float t         = dur > 0.f ? static_cast<float>(vr_gametime - localTank.flight.start) / dur : 1.f;
    if (!localTank.flight.on || t >= 1.f || t < 0.f)
    {
        localTank.flight.on = false;
        return false;
    }
    const float     m2u = units::metresToUnits();
    const float     e   = t * t * (3.f - 2.f * t);
    const glm::vec3 up{0.f, 0.f, 1.f};
    at                = glm::mix(localTank.flight.from, target, e) + up * (ZA_MATH_SINF(t * 3.14159265f) * 0.1f * m2u);
    const glm::vec3 a = glm::mix(localTank.flight.fromAxis, up, e);
    axis              = glm::dot(a, a) > 1e-6f ? glm::normalize(a) : up;
    if (localTank.flight.firstGap < 0.f)
    {
        localTank.flight.firstGap = glm::distance(at, localTank.flight.from);
    }
    return true;
}

// The hose cut's stubs (Vittorio, 2026-10-24; QC vr_ad_enemyguns.qc "Cutting the hose"): a gun lying about whose hose a
// blade cut and the tank cut free of it (.vr_hosecut, the time of the cut) each keep a short free end of the hose, at
// the gun's inlet and the tank's outlet, swinging with it (Verlet, as the world hoses: falling, lying on the world).
// The nearest stubMax within worldReach of the eyes (stubs, above).

// Stub `h` of entity `num` (hose `variant`'s colour) from `end`, leaving it along `dir`.
void stepStub(Hose& h, int num, int variant, const glm::vec3& end, const glm::vec3& dir)
{
    const float     m2u   = units::metresToUnits();
    const float     rest  = stubLength * m2u / static_cast<float>(stubNodes - 1);
    const glm::vec3 way   = glm::normalize(dir + glm::vec3{1e-6f});
    const bool      fresh = !h.live || h.gun != num || h.p.size() != static_cast<za::SizeT>(stubNodes) ||
                            glm::distance(end, h.lastOutlet) > 2.f * m2u;
    if (fresh)
    {
        // (laid out the way it leaves the body; then it falls)
        h.p.clear();
        h.prev.clear();
        for (int k = 0; k < stubNodes; k++)
        {
            const glm::vec3 q = end + way * (rest * static_cast<float>(k));
            h.p.pushBack(q);
            h.prev.pushBack(q);
        }
        h.touching.clear();
        h.touching.resize(static_cast<za::SizeT>(stubNodes), static_cast<char>(0));
        h.lastDt = 0.f;
        h.time   = vr_gametime;
        h.still  = 0;
    }
    const bool moved = fresh || glm::distance(end, h.lastOutlet) > 0.05f || glm::distance(way, h.lastInlet) > 0.01f;
    h.still          = moved ? 0 : h.still + 1;
    h.live           = true;
    h.lying          = false;
    h.variant        = variant;
    h.gun            = num;
    h.tank           = 0;
    h.length         = stubLength * m2u;
    h.lastOutlet     = end;
    h.lastInlet      = way; // (a stub's: the way its end leaves the body)
    const float dt = fresh ? 1.f / 90.f : static_cast<float>(za::clamp(vr_gametime - h.time, 1.0 / 500.0, 1.0 / 20.0));
    if ((!fresh && vr_gametime == h.time) || h.still > 90)
    {
        return; // (paused, or lying still: as it lies)
    }
    za::Vector<char>& pinned = adtankScratch.pinned;
    pinned.clear();
    pinned.resize(static_cast<za::SizeT>(stubNodes), static_cast<char>(0));
    pinned[0] = pinned[1] = 1;
    h.p[0]                = end;
    h.p[1]                = end + way * rest;
    h.from.clear();
    for (const glm::vec3& q : h.p)
    {
        h.from.pushBack(q);
    }
    verlet::fall(h.p.data(), h.prev.data(), pinned.data(), static_cast<za::SizeT>(stubNodes), dt, h.lastDt, 2.5f, 9.81f * m2u);
    za::Vector<float>& rests = adtankScratch.rests;
    rests.clear();
    rests.resize(static_cast<za::SizeT>(stubNodes - 1), rest);
    verlet::holdLengths(h.p.data(), pinned.data(), static_cast<za::SizeT>(stubNodes), rests.data(), 20, 1.f);
    verlet::collide(worldtrace::clientLine,
                    h.p.data(),
                    h.prev.data(),
                    h.from.data(),
                    pinned.data(),
                    static_cast<za::SizeT>(stubNodes),
                    hoseRadius * m2u,
                    0.2f,
                    nullptr,
                    h.touching.data());
    h.lastDt = dt;
    h.time   = vr_gametime;
    coil::Style style;
    style.turns      = 0;
    style.wireRadius = hoseRadius;
    style.albedo     = hoseColour(variant);
    h.cord.shape(h.p.data(), h.p.size(), style);
}

int replicaStubs(const glm::vec3& eye, int (&nums)[stubMax])
{
    int   count = 0;
    float dists[stubMax];
    for (const Link& l : tankState().links)
    {
        const int n = l.tank;
        if (l.gun || !visiblePart(n))
            continue;
        const float d = glm::distance(eye, geom::vec(cl_entities[n].origin));
        if (d > worldReach)
        {
            continue;
        }
        int at = count < stubMax ? count++ : -1;
        if (at < 0)
        {
            int farthest = 0;
            for (int k = 1; k < stubMax; k++)
            {
                farthest = dists[k] > dists[farthest] ? k : farthest;
            }
            at = dists[farthest] > d ? farthest : -1;
        }
        if (at >= 0)
        {
            nums[at]  = n;
            dists[at] = d;
        }
    }
    return count;
}
// The cut pieces near the eyes found on the server (a listen server's) and their stubs stepped.
void setupStubs(const glm::vec3& eye)
{
    auto& localTank      = tankState();
    localTank.stubsDrawn = 0;
    int nums[stubMax];

    const int count = cl.worldmodel
                          ? (svstatus::local().active ? bodyview::local().nearestStubs(eye, cl.num_entities, nums)
                                                      : replicaStubs(eye, nums))
                          : 0;
    const int frame = host_framecount;
    for (int k = 0; k < count; k++)
    {
        view::ViewEntity ve;
        if (!drawnEntity(nums[k], ve))
        {
            continue;
        }
        int       variant = adguns::tankVariantOf(ve.ent.model->name);
        glm::vec3 end, dir;
        if (variant >= 0)
        {
            const glm::vec3 om = adguns::tankOutlet();
            end                = view::modelPoint(ve, om);
            dir                = view::modelPoint(ve, om - glm::vec3{0.f, 0.f, 1.f}) - end;
        }
        else
        {
            variant = adguns::variantOf(ve.ent.model->name);
            glm::vec3 im, idm;
            if (!fuelled(variant) || !adguns::hoseInlet(variant, im, idm))
            {
                continue;
            }
            end = view::modelPoint(ve, im);
            dir = view::modelPoint(ve, im + idm) - end;
        }
        Hose* h = nullptr;
        for (Hose& x : localTank.stubs)
        {
            h = !h && x.live && x.gun == nums[k] ? &x : h;
        }
        for (Hose& x : localTank.stubs)
        {
            h = !h && !x.live && x.seen != frame ? &x : h;
        }
        if (!h)
        {
            continue;
        }
        h->seen = frame;
        stepStub(*h, nums[k], variant, end, dir);
        localTank.stubsDrawn++;
    }
    for (Hose& h : localTank.stubs)
    {
        if (h.live && h.seen != frame)
        {
            hide(h);
        }
    }
}

} // namespace

int crossLocalHoseImpl(int seatIndex, int tank, int gun, const glm::vec3& p0, const glm::vec3& p1, float radius, glm::vec3& at, float& share)
{
    int found = -2;
    // Remote moves use the server's tether. Only a loopback player has a local simulation.
    seat::forEachLocalSeat([&](const SeatCtx& ctx)
    {
        if (found == -2 && seatIndex == ctx.index())
        {
            const auto& state = seat::part<TankState>(ctx.mutableSeat(), seat::Part::AdTank);
            for (const Hose& h : state.worldHoses)
                if (h.live && h.lying && h.tank == tank && h.gun == gun && h.p.size() == hoseNodes)
                {
                    found = crossLine(h.p.data(), p0, p1, radius + hoseRadius * units::metresToUnits(), at, share);
                    break;
                }
        }
    });
    return found;
}
void clearLinks(const SeatCtx& ctx)
{
    if (!ctx.seat().parts[static_cast<int>(seat::Part::AdTank)])
        return;
    auto& state = seat::part<TankState>(ctx.mutableSeat(), seat::Part::AdTank);
    state.links.clear();
    state.placed.clear();
    state.wornCount = 0;
    for (auto& h : state.worldHoses)
        h.live = false;
    for (auto& h : state.stubs)
        h.live = false;
}
static void receivePack(int num, const WornThing* place);

void receiveLink(const Link& update, bool present, const WornThing* place)
{
    const bool pack = present && update.gun < 0;
    receivePack(update.tank, pack ? place : nullptr);
    present = present && !pack;
    ReplicaLink link{update};
    if (place && present)
    {
        link.chest = place->chest;
        link.rest  = place->rest;
    }
    auto& links = tankState().links;
    for (auto it = links.begin(); it != links.end(); ++it)
        if (it->tank == link.tank)
        {
            if (present)
                *it = link;
            else
                links.erase(it);
            return;
        }
    if (present)
        links.pushBack(link);
}
static void receivePack(int num, const WornThing* place)
{
    auto& placed = tankState().placed;
    for (auto it = placed.begin(); it != placed.end(); ++it)
    {
        if (it->num == num)
        {
            if (place)
                *it = *place;
            else
                placed.erase(it);
            return;
        }
    }
    if (place)
        placed.pushBack(*place);
}
int replicaAttachments(Attachment (&out)[wornMax])
{
    int n = 0;
    for (const ReplicaLink& link : tankState().links)
    {
        if (!visiblePart(link.wearer) || !visiblePart(link.tank))
            continue;
        const auto& t = cl_entities[link.tank];
        const auto& m = cl_entities[link.wearer];
        out[n++]      = {{link.tank, visiblePart(link.gun) ? link.gun : 0, link.wearer},
                         geom::vec(t.msg_origins[0]) - geom::vec(m.msg_origins[0]),
                         geom::vec(t.msg_angles[0]),
                         m.msg_angles[0][1],
                         link.chest,
                         link.rest};
        if (n == wornMax)
            break;
    }
    return n;
}
// Client entity `num` if this frame's message had it, with its model.
[[nodiscard]] static entity_t* partNow(int num)
{
    entity_t* e = &cl_entities[num];
    return e->model && e->msgtime == cl.mtime[0] ? e : nullptr;
}

// `e`, worn at `rest` on `wearer`'s chest bone (its rest space), where that bone is drawn this frame. False: not drawn.
[[nodiscard]] static bool rideChest(entity_t& e, int wearer, int chest, const rigpose::Rigid& rest)
{
    rigpose::Rigid bone;
    float          scale = 1.f;
    if (drawnpose::bone(wearer, chest, bone, scale) == drawnpose::Source::None)
    {
        return false;
    }
    geom::store(bone.pos + bone.rot * (scale * rest.pos), e.origin);
    held::anglesFromAxes(glm::mat3_cast(bone.rot * rest.rot), e.angles, false);
    return true;
}

void relinkWorn()
{
    auto&      localTank = tankState();
    Attachment attachments[wornMax];
    localTank.wornCount = 0;
    if (!cl.worldmodel)
    {
        return;
    }
    const bool hosted = svstatus::local().active;
    const int  limit  = cl.num_entities;
    // The worn backpacks, and the tanks below, on the chest bones as drawn this frame: the server places them on the
    // bone as it was last drawn, or as its frame has it, behind a body that walks, turns or staggers (agpose: 3 to 7
    // units). A remote server's come with each one's update, the tanks among them (coopsync).
    WornThing        packs[packMax];
    const WornThing* worn = hosted ? packs : localTank.placed.data();
    const int  count = hosted ? bodyview::local().wornPacks(limit, packs) : static_cast<int>(localTank.placed.size());
    const auto rides = [limit](const WornThing& w)
    {
        entity_t* e = w.num < limit && w.wearer < limit ? partNow(w.num) : nullptr;
        return e && partNow(w.wearer) && rideChest(*e, w.wearer, w.chest, w.rest);
    };
    for (int i = 0; i < count; i++)
    {
        (void)rides(worn[i]);
    }
    if (vr_adgun_tank_worn.value != 0.f)
    {
        localTank.wornCount = hosted ? bodyview::local().wornAttachments(limit, attachments)
                                     : replicaAttachments(attachments);
    }
    for (int i = 0; i < localTank.wornCount; ++i)
    {
        const auto& a            = attachments[i];
        localTank.worn[i]        = a.ids;
        entity_t* const       ce = partNow(a.ids.tank);
        const entity_t* const cm = partNow(a.ids.wearer);
        if (!ce || !cm || (a.chest >= 0 && rideChest(*ce, a.ids.wearer, a.chest, a.rest)))
        {
            continue;
        }
        // (its bones not drawn, or another machine's game) Its place on its wearer as the server has it, carried onto
        // the wearer as drawn (its movement smoothed, its turn).
        const float turn = (cm->angles[1] - a.wearerYaw) * (3.14159265f / 180.f);
        const float c = ZA_MATH_COSF(turn), s = ZA_MATH_SINF(turn);
        const float dx = a.offset.x, dy = a.offset.y;
        ce->origin[0] = cm->origin[0] + dx * c - dy * s;
        ce->origin[1] = cm->origin[1] + dx * s + dy * c;
        ce->origin[2] = cm->origin[2] + a.offset.z;
        ce->angles[0] = a.angles[0];
        ce->angles[1] = a.angles[1] + (cm->angles[1] - a.wearerYaw);
        ce->angles[2] = a.angles[2];
    }
}

void init()
{
    Cmd_AddCommand("vr_adgun_hose_info", info_f);
}

void setupView(const hands::State& s, TankPose (&tanks)[2])
{
    auto& localTank = tankState();
    QVR_PROFILE("ad hoses");
    const double t0     = Sys_DoubleTime();
    const bool   living = cl.stats[STAT_HEALTH] > 0 && !cl.intermission && s.valid;
    for (int h = 0; h < 2; h++)
    {
        pilotFlames(h, living ? view::heldWeapon(h) : nullptr);
    }
    localTank.setupHoses = 0;
    if (s.valid)
    {
        setupWorld(s);
        setupStubs(0.5f * (s.eyeOrigin[0] + s.eyeOrigin[1]));
        updateSeen(0.5f * (s.eyeOrigin[0] + s.eyeOrigin[1]));
    }
    // What is carried: the hands' guns, the holsters'.
    const bool              alive     = living && vr_adgun_hose.value != 0.f;
    const bool              holstered = vr_adgun_hose_holstered.value != 0.f;
    int                     want[carriedCount];
    const view::ViewEntity* ve[carriedCount];
    bool                    any = false;
    for (int i = 0; i < carriedCount; i++)
    {
        ve[i]       = !alive ? nullptr : i < 2 ? view::heldWeapon(i) : holstered ? view::holsterGun(i - 2) : nullptr;
        const int v = ve[i] && ve[i]->ent.model ? adguns::variantOf(ve[i]->ent.model->name) : -1;
        want[i]     = fuelled(v) && !tankBurst(i) ? v : -1;
        any         = any || want[i] >= 0;
    }
    // The tank's colour: the gun last taken into a hand (the main hand's, both at once), kept while that kind is carried.
    for (int h = 1; h >= 0; h--)
    {
        const int hand = h == 1 ? 1 - HAND_MAIN : HAND_MAIN; // (the off hand first: the main hand's wins a tie)
        if (want[hand] >= 0 && localTank.lastHeld[hand] != want[hand])
        {
            localTank.back.variant = want[hand];
        }
    }
    // A gun newly in a hand, not from a holster nor the other hand: taken from where it lay (or from an armed monster):
    // its tank flies to the back.
    for (int hand = 0; hand < 2; hand++)
    {
        const int v = want[hand];
        if (v < 0 || localTank.lastHeld[hand] == v)
        {
            continue;
        }
        bool moved = localTank.lastWant[1 - hand] == v + 1 && want[1 - hand] != v;
        for (int i = 2; i < carriedCount; i++)
        {
            moved = moved || (localTank.lastWant[i] == v + 1 && want[i] != v);
        }
        if (!moved)
        {
            startFlight(v, glm::vec3{ve[hand]->ent.origin[0], ve[hand]->ent.origin[1], ve[hand]->ent.origin[2]});
        }
    }
    for (int i = 0; i < carriedCount; i++)
    {
        localTank.lastWant[i] = want[i] + 1;
    }
    localTank.lastHeld[0] = want[0];
    localTank.lastHeld[1] = want[1];
    bool kept             = false;
    int  first            = -1;
    for (int i = 0; i < carriedCount; i++)
    {
        kept  = kept || (want[i] >= 0 && want[i] == localTank.back.variant);
        first = first < 0 ? want[i] : first;
    }
    if (!any)
    {
        for (Hose& h : localTank.carried)
        {
            if (h.live)
            {
                hide(h);
            }
        }
        localTank.back.live    = false;
        localTank.back.variant = -1;
        localTank.flight.on    = false;
        const double cost      = Sys_DoubleTime() - t0;
        localTank.setupCost    = localTank.setupCost * 0.9 + cost * 0.1;
        return;
    }
    localTank.back.variant = kept ? localTank.back.variant : first;
    localTank.back.live    = true;
    const float m2u        = units::metresToUnits();
    glm::vec3   fwd, right, up;
    hands::angleVectors({0.f, s.bodyYaw, 0.f}, fwd, right, up);
    localTank.bodyFwd   = glm::normalize(glm::vec3{fwd.x, fwd.y, 0.f});
    localTank.bodyRight = glm::normalize(glm::vec3{right.x, right.y, 0.f});
    // The tank's middle on the back (carried by the chest), the torso's middle line before it.
    const glm::vec3 centre = body::chestAnchor(s,
                                               glm::vec3{vr_adgun_tank_x.value, vr_adgun_tank_y.value, vr_adgun_tank_z.value});
    const glm::vec3 torso = centre + localTank.bodyFwd * (0.15f * m2u);
    localTank.back.tank   = centre - glm::vec3{0.f, 0.f, adguns::tankHeightM * 0.5f * m2u};
    localTank.back.axis   = glm::vec3{0.f, 0.f, 1.f};
    glm::vec3 flyAt, flyAxis;
    if (flyNow(localTank.back.tank, flyAt, flyAxis))
    {
        // (taken just now: flying there from where it lay; the back tank itself, its hoses following, or one more)
        (localTank.flight.own ? localTank.back.tank : localTank.flight.tank) = flyAt;
        (localTank.flight.own ? localTank.back.axis : localTank.flight.axis) = flyAxis;
    }
    // Use the prop's exact model, including its painted band and valve. The hose tracks the
    // bottom of the bottle while the model origin is halfway up its body.
    const auto pose = [m2u, &localTank](int variant, const glm::vec3& bottom, const glm::vec3& axis)
    {
        const glm::vec3 side    = glm::cross(localTank.bodyFwd, axis);
        const glm::vec3 forward = glm::normalize(
            glm::cross(axis, glm::dot(side, side) > 1e-6f ? side : localTank.bodyRight));
        const glm::vec3 a    = hands::anglesFromVectors(forward, axis);
        const char*     name = variant == adguns::Pyro ? "progs/vr_fueltank.mdl#6" : "progs/vr_fueltank.mdl#7";
        return TankPose{view::viewModel(name), bottom + axis * (adguns::tankHeightM * 0.5f * m2u), {-a.x, a.y, a.z}};
    };
    tanks[0]                 = pose(localTank.back.variant, localTank.back.tank, localTank.back.axis);
    localTank.back.modelName = tanks[0].model ? tanks[0].model->name : nullptr;
    if (localTank.flight.on && !localTank.flight.own)
    {
        tanks[1] = pose(localTank.flight.variant, localTank.flight.tank, localTank.flight.axis);
    }
    gatherArms(localTank);
    const bool armsCollide = vr_adgun_hose_arms.value != 0.f;
    for (int i = 0; i < carriedCount; i++)
    {
        if (want[i] < 0)
        {
            if (localTank.carried[i].live)
            {
                hide(localTank.carried[i]);
            }
            continue;
        }
        localTank.setupHoses++;
        stepCarried(i, want[i], *ve[i], torso, armsCollide);
    }
    const double cost   = Sys_DoubleTime() - t0;
    localTank.setupCost = localTank.setupCost * 0.9 + cost * 0.1;
}

void drawOpaque()
{
    auto&      localTank = tankState();
    glm::mat4  mirror;
    const bool cloned = bodyclone::mirror(mirror);
    for (Hose& h : localTank.carried)
    {
        drawHose(h, cloned, mirror);
    }
    for (Hose& h : localTank.worldHoses)
    {
        drawHose(h, false, mirror);
    }
    for (Hose& h : localTank.stubs)
    {
        drawHose(h, false, mirror);
    }
}

} // namespace qvr::adtank
