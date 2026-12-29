#include "vr_clientstamp.hpp"
#include "vr_pose_hosts.hpp"
#include "vr_local_pose.hpp"
#include <stdio.h>
#include <stdlib.h>
#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/exponential.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vector_relational.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "edict.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "glquake.h"
#include "host.h"
#include "vr_backend.hpp"
#include "vr_geom_closest.hpp"
#include "vr_held.hpp"
#include "vr_limbmodel.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "vr_disarmhull.hpp"
#include "vr_box3d.hpp"
#include "vr_netragdoll.hpp"
#include "vr_netquat.hpp"
#include "vr_climb.hpp"
#include "vr_flatfgrab.hpp"
#include "vr_carry2h.hpp"
#include "vr_clientprefs.hpp"
#include "vr_client.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_embed.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_prop.hpp"
#include "cvars/vr_cvars_reload.hpp"
#include "tunables/vr_tunables_misc_c.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "tunables/vr_tunables_throw.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_fatigue.hpp"
#include "vr_painknock.hpp"
#include "vr_grasp.hpp"
#include "vr_grip.hpp"
#include "vr_handfit.hpp"
#include "vr_hands.hpp"
#include "vr_lines.hpp"
#include "vr_main.hpp"
#include "vr_mdldequant.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_physics.hpp"
#include "vr_props.hpp"
#include "vr_ragdoll.hpp"
#include "vr_netsnap.hpp"
#include "vr_protocol.hpp"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_throw.hpp"
#include "vr_trace_client.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"
#include "vr_attach.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Limits.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Constants.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Tan.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/Pair.hpp"
#include "vr_api_core.h"
#include "vr_api_host.h"
#include "vr_api_proto.h"


using namespace qvr;
#include "vr_held_hosted.hpp"
#include "vr_model_parts.hpp"
#include "vr_svstatus.hpp"
#include "vr_held_transform.hpp"
using qvr::held::DrawnTransform;
using qvr::held::visitDrawnTriangles;

namespace qvr::held
{
float roundPortEase(const hands::State& s, int roundHand)
{
    const int       num = roundHand == 0 || roundHand == 1 ? heldEntity(roundHand) : 0;
    const qmodel_t* m   = num > 0 && num < cl_max_edicts ? cl_entities[num].model : nullptr;
    glm::vec3       ref{0.f};
    if (!m || !modelmeta::isRound(m) || !s.loadPortValid[1 - roundHand] || !view::heldRoundRef(roundHand, ref))
    {
        return 1.f;
    }
    const float within = za::max(vr_reload_collide_leniency.value, 0.f) * 0.01f * units::metresToUnits();
    if (within <= 0.f)
    {
        return 1.f; // (Collision Leniency 0: kept apart even at the port, as asked: reload_test.sh)
    }
    const float near = within * 1.6f + 2.f;
    return geom::smoothstep(near, near * 2.f + 2.f, glm::distance(ref, s.loadPort[1 - roundHand]));
}

bool drawnAs(int num, DrawnAs& out)
{
    const entity_t& e = cl_entities[num];
    out.model         = ragdoll::ownModel(e); // (a skinned copy's bounds are 64 units every way)
    if (!out.model || (out.model->type != mod_alias && out.model->type != mod_brush))
    {
        return false;
    }
    if (const client::EntityVr* net = client::entityVr(num))
    {
        out.scale       = net->scale;
        out.scaleOrigin = net->scaleOrigin;
        out.offset      = net->offset;
    }
    out.size = ENTSCALE_DECODE(e.scale);
    // Only a limb uses frame as its root. Other outlines always use pose zero.
    out.frame = e.frame && ZA_STRSTR(out.model->name, limbmodel::suffix) ? e.frame : 0;
    return true;
}

bool drawnBox(int num, glm::vec3& lo, glm::vec3& hi)
{
    DrawnAs d;
    if (!drawnAs(num, d))
    {
        return false;
    }
    modelBox(d.model, d.scale, d.scaleOrigin, d.offset, lo, hi);
    lo *= d.size;
    hi *= d.size;
    return true;
}

// The box client entity `num` is drawn in now, in the world (its middle its origin if it has none: false); whether it
// bends (a jointed limb: the box is its straight pose's).
static bool placedBox(int num, glm::vec3& centre, glm::mat3& axes, glm::vec3& half, bool& bends)
{
    const entity_t& e = cl_entities[num];
    centre            = geom::vec(e.origin);
    glm::vec3 lo, hi;
    if (!drawnBox(num, lo, hi))
    {
        return false;
    }
    axes = axesFromAngles(e.angles, e.model->type == mod_brush);
    centre += axes * ((lo + hi) * 0.5f);
    half  = (hi - lo) * 0.5f;
    bends = grasp::bentModel(e) != nullptr;
    return true;
}

glm::vec3 drawnCentre(int num)
{
    glm::vec3 centre, half;
    glm::mat3 axes;
    bool      bends = false;
    (void)placedBox(num, centre, axes, half, bends);
    return centre;
}

namespace
{
struct Held
{
    int             ent{0};
    const qmodel_t* model{nullptr};
    double          since{0.0};
    bool            placed{false};
    glm::vec3       pos{0.f}; // in the hand's frame
    glm::mat3       rot{1.f};
    bool            drawn{false}; // drawn in the hand last frame, at:
    glm::vec3       lastPos{0.f};
    glm::mat3       lastRot{1.f};
    unsigned        generation{0}; // props::settingsGeneration() its place is for
    // Held in both hands until now (leaveBoth): drawn eased from where both had it (fromPos, fromRot: world) onto its
    // place in this hand, as the hand eases off its grip onto the controller (handEaseTime, fromTime). Or just taken
    // (holdFrame): from where it was drawn in the world onto its grip's place (vr_carry_grab_ease: a Fixed or In the
    // Palm grip turned it there at once, his note 2026-11-05).
    double    fromSince{-1.0};
    double    fromTime{0.0};
    bool      fromStarted{false};
    glm::vec3 fromPos{0.f};
    glm::quat fromRot{1.f, 0.f, 0.f, 0.f};
    glm::vec3 fromOffset{0.f};
    glm::quat fromTurn{1.f, 0.f, 0.f, 0.f};
    // Flatscreen play (followDrawnHands): the hand it was placed on this frame (the game's, shaken: holdFrame) and
    // where the frame's placing left it (after the meet and the wall), what the view moves onto the hand as drawn.
    glm::vec3 baseHandPos{0.f};
    glm::mat3 baseHandAxes{1.f};
    glm::vec3 basePos{0.f};
    glm::mat3 baseRot{1.f};
    glm::vec3 bodyShift{0.f}; // how far the body held it off its place in the hand
    bool      baseSet{false};
};

struct Easing
{
    int             ent{0};
    const qmodel_t* model{nullptr};
    double          since{0.0};
    bool            started{false};
    glm::vec3       lastPos{0.f};
    glm::mat3       lastRot{1.f};
    glm::vec3       offset{0.f};
    glm::quat       turn{1.f, 0.f, 0.f, 0.f};
};

// Held in both hands (vr_carry2h.hpp): the hold kept when the second hand took it, and this frame's solve.
struct Both
{
    int             ent{0};
    const qmodel_t* model{nullptr};
    int             root{0}; // its .frame (a jointed limb's part that is the entity)
    carry2h::Hold   hold;
    carry2h::Frame  object;                   // drawn this frame
    carry2h::Frame  hands[2];                 // the controllers this frame
    carry2h::Frame  contact[2];               // each drawn wrist relative to the prop, computed once at pickup
    carry2h::Frame  drawn[2];                 // each hand drawn on its grip this frame
    double          joinedAt{};               // start of the visual correction, independent of the physics grips
    double          enterTime[2]{-1.0, -1.0}; // how long it takes each wrist (-1: not known yet)
};

// Let go of by one hand, or both: a hand drawn off its controller (on its grip) eases back onto it.
constexpr double handEaseTime = 0.15;
struct HandEase
{
    double    since{-1.0};
    glm::vec3 offset{0.f};
    glm::quat turn{1.f, 0.f, 0.f, 0.f};
    double    time{handEaseTime}; // how long it takes (carryEaseTime)
};

// When a hand let go of what it held in both (tracking clock), for the other's two-handed throw.
struct BothRelease
{
    int    ent{0};
    double at{-1.0};
};

// Props held one in each hand meet (archive/ROUND21.md, "Held props meet"): their drawn boxes are kept apart, each hand
// and what it holds drawn moved back along the way they meet by half how deep they would be, at most
// vr_held_collide_max (the looks only: the server has them in the hands, the throw is the hands'). Eased in and out, a
// buzz as they meet. So do a prop in one hand and the weapon in the other (the weapon's drawn box; its hand drawn moved
// back by the view: modelcollide::beginView, drawnPush), and a prop and the walls (wallFrame; archive/ROUND21.md, "Held
// props against weapons, monsters and walls").
struct Meet
{
    glm::vec3 offset[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // each hand's, drawn now (units)
    double    last{-1.0};                                // cl.time of the last frame
    bool      touching{false};
    bool      weapon{false};                           // a prop against the other hand's weapon (not two props)
    bool      magazine{false};                         // against its seated magazine (deeper in it than in the gun)
    glm::vec3 wall[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // each hand's prop held out of the walls, drawn now (units)
    bool      wallTouching[2]{false, false};
    glm::vec3 viewPush[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // and out of the monsters (the view's: viewPush)
};

// A held weapon's box: its model's first pose (as its body in Box3D: held::modelVertices), by model and mirrored (the
// off hand's), in its entity's axes; each hand's last.
struct WeaponBox
{
    const qmodel_t* model{nullptr};
    bool            mirrored{false};
    za::String      name;
    bool            valid{false};
    glm::vec3       lo{0.f}, hi{0.f};
};

// A remote server's places of what the local player's hands hold, in its hands (QVR_SVC_HELDPLACE, MP B27: a snapshot
// record, as its last frame left them). Taken from where it had the thing and this frame's controller instead (the
// hand's place the server used was the network's delay older), a round taken up on the move was drawn up to 3 units
// off where the server had it, the whole time it was held: a magazine drawn at the well missed it (mp_disarm).
struct NetPlace
{
    int       ent{0}; // 0: none
    glm::vec3 pos{0.f};
    glm::mat3 rot{1.f};
};

// Gibs, heads and limbs on a blade in the local player's hand (QC vr_skewer.qc; his note 2026-11-08 17:0x, item 5): the
// server places each on the blade from its hand every frame, and drawn where its last message left it one lagged the
// drawn hand and blade (drawn from this frame's controllers, the body's stick turn and move since carried) by that turn
// and move. Drawn as a held prop is: its place in the server's hand (as the server's last frame left both: exact) put
// on the hand drawn this frame, shaken and knocked as it is. With vr_carry_local, as the held props. A gib on a thrown
// or dropped blade, or another player's, is drawn where the server has it.

// A seat's held things: what each hand holds, the eases, the hold in both hands, the meets, the skewered gibs (phase
// 4b)
struct HeldSeat
{
    float carryCheckGaps[2]{999.f, 999.f}, carryCheckHandles[2]{999.f, 999.f};
    // The fists in their hands' frames (setFist).
    za::Vector<glm::vec4> fists[2];
    // Frames in a row the local player has been placed in the world (signed on, its entity linked). The hands are
    // computed before the entities are relinked (the move is sent first), so on the player's first frame they are
    // still round the world's origin: nothing is taken from them (a place in the hand, a two-handed hold) until the
    // second. (A loaded game's box was held 20 metres off the hand, drawn out of sight, until let go.)
    int        playerFrames = 0;
    Held       holding[2]; // [0] off hand, [1] main hand (as hands::State)
    Easing     easing[2];
    Both       both;
    grip::Prop remoteSurface; // reuse the triangle buffer across remote two-hand grabs
    // For the throw (bothHandsThrow): what each hand holds (the carry stats, drawn in the hand or not), and the
    // object's centre from the middle of the hands (metres, world axes), the last frame held in both.
    int         carried[2]{0, 0};
    glm::vec3   bothCentre{0.f};
    HandEase    handEase[2];
    BothRelease bothRelease[2];
    Meet        meet;
    WeaponBox   weaponBoxes[2];
    ClientStamp wallLast[2]; // cl.time of each hand's last wallFrame

    // The hands this frame's held things were drawn from (vr_carry_check: the hands move on before the next frame's check).
    hands::State drawnFrom;
    NetPlace     netPlaces[2];
    glm::vec3    loads[2]{}; // Independent of vr_carry_local (draw interpolation).
    SkewerDrawn  remoteSkewers[skewerDrawnMost];
    int          remoteCount{};
    int          gripEntity[2]{};
    glm::vec3    gripLocal[2]{};
    SkewerDrawn  skewerDrawn[skewerDrawnMost];
    int          skewerDrawnCount = 0;
    // (vr_embed_probe_skewj: last frame's, to see how much a gib's place in the hand moves frame to frame: a jitter)
    SkewerDrawn skewerDrawnBefore[skewerDrawnMost];
    int         skewerDrawnBeforeCount = 0;
    int         traceEnt  = 0; // vr_debug_carry 2's trace follows it while no hand holds anything (traceEntity)
    int         traceRoot = 0; // the .frame of what it traced last
};

// splitscreen (SPLITSCREEN.md, phase 4b): the current seat's (seat::Part::Held)
[[nodiscard]] HeldSeat& hs(seat::Seat& s)
{
    return seat::part<HeldSeat>(s, seat::Part::Held);
}
[[nodiscard]] HeldSeat& hs()
{
    return hs(seat::current());
}

const za::Vector<glm::vec4> noFist; // (fist: a hand that is neither)

} // namespace
void setFist(int hand, const za::Vector<glm::vec4>& spheres)
{
    if (hand >= 0 && hand < 2)
    {
        hs().fists[hand] = spheres;
        if (const int own = clientprefs::ownSlot(); own >= 0)
        {
            clientprefs::localReceiver()
                .fist(own, hand, spheres); // (hosting: into its own player's slot, as a remote player's message does)
        }
    }
}

const za::Vector<glm::vec4>& fistImpl(int hand)
{
    return hand == 0 || hand == 1 ? hs().fists[hand] : noFist;
}

void fistInWorldImpl(int hand, const glm::vec3& pos, const glm::vec3& angles, za::Vector<glm::vec4>& out)
{
    out.clear();
    if (hand < 0 || hand > 1)
    {
        return;
    }
    const glm::mat3 axes = axesFromAngles(&angles[0], true);
    for (const glm::vec4& s : hs().fists[hand])
    {
        out.pushBack(glm::vec4{pos + axes * glm::vec3{s}, s.w});
    }
}

void drawCarryProbes()
{
    if ((!vr_debug_carry.value && !vr_debug_physics_shapes.value) || !svstatus::local().active)
    {
        return;
    }
    for (int iHand = 0; iHand < 2; ++iHand)
    {
        const CarryProbe& p = localpose::host().carry.carryProbe(iHand);
        if (p.time < 0.0 || vr_gametime - p.time > 0.1)
        {
            continue;
        }
        // The fist tested: in reach if its nearest sphere is (its gap may be negative: sunk in); the old point test by
        // its distance.
        const bool      within = !p.fist.empty() ? p.touching >= 0
                                                 : p.reach <= 0.f || (p.distance >= 0.f && p.distance <= p.reach);
        const glm::vec4 colour = within ? glm::vec4{0.2f, 1.f, 0.3f, 1.f} : glm::vec4{1.f, 0.25f, 0.2f, 1.f};
        constexpr int   edges[12][2] =
            {{0, 1}, {2, 3}, {4, 5}, {6, 7}, {0, 2}, {1, 3}, {4, 6}, {5, 7}, {0, 4}, {1, 5}, {2, 6}, {3, 7}};
        for (const auto& e : edges)
        {
            lines::line(p.corners[e[0]], p.corners[e[1]], 0.2f, colour, colour);
        }
        if (!p.fist.empty())
        {
            // The fist's spheres (faint; the touching one bright), the nearest of them to the surface's nearest point.
            for (za::SizeT i = 0; i < p.fist.size(); i++)
            {
                const bool touching = static_cast<int>(i) == p.touching;
                lines::point(glm::vec3{p.fist[i]},
                             2.f * p.fist[i].w,
                             touching ? glm::vec4{0.2f, 1.f, 0.3f, 0.6f} : glm::vec4{0.8f, 0.8f, 0.8f, 0.25f});
            }
            lines::line(p.at, p.nearest, 0.2f, colour, colour);
            lines::point(p.nearest, 0.8f, colour);
            continue;
        }
        if (p.distance >= 0.f)
        {
            lines::line(p.at, p.nearest, 0.2f, colour, colour);
            lines::point(p.nearest, 0.8f, colour);
        }
        lines::point(p.at, 2.f * za::fmax(p.reach, 0.5f), glm::vec4{colour.r, colour.g, colour.b, 0.2f});
    }
}

} // namespace qvr::held

namespace
{

// The held things' types and the seat's part (qvr::held's, where the fists also are: phase 4b).
using qvr::held::Both;
using qvr::held::BothRelease;
using qvr::held::Easing;
using qvr::held::HandEase;
using qvr::held::handEaseTime;
using qvr::held::Held;
using qvr::held::hs;
using qvr::held::Meet;
using qvr::held::NetPlace;
using qvr::held::SkewerDrawn;
using qvr::held::skewerDrawnMost;
using qvr::held::WeaponBox;

// For this long after its place in the hand is first taken, it is still taken from where the server has it (a
// caught object's jump to the hand may come a packet late); then it is kept. Timed from the first place taken, not
// from when the server said it: a loaded game's carry stats come in the signon, before the client's clock jumps
// to the saved time, and the window would be over at its first frame.
constexpr double placeTime = 0.1;

constexpr int handsInWorld = 2;

// Fraction of the old pose still visible. A clock rewind or a zero duration
// completes the transition immediately, just like the single-hand pickup.
[[nodiscard]] float carryEaseRemaining(double elapsed, double duration)
{
    if (elapsed < 0.0 || elapsed >= duration)
        return 0.f;
    const float w = 1.f - static_cast<float>(elapsed / duration);
    return w * w * (3.f - 2.f * w);
}

// How long an ease of `base` seconds takes over `distance` (world units): longer for a long way, so that nothing drawn
// goes over 2 cm a frame at 72 Hz (its fastest is 1.5 times its mean; grip_motion_test.py). Further than any grab, it
// was put elsewhere at once: as long as ever.
[[nodiscard]] double carryEaseTime(float distance, double base)
{
    constexpr float  easeSpeed = 1.f;  // m/s
    constexpr float  grabMost  = 0.4f; // m
    constexpr double most      = 0.3;  // s (28 cm still under those 2 cm a frame)
    const float      metres    = distance / units::metresToUnits();
    return base > 0.0 && metres < grabMost ? za::max(base, za::min(static_cast<double>(1.5f * metres / easeSpeed), most))
                                           : base;
}

// Let go, it eases back to where the server has it over this long.
constexpr double easeTime = 0.2;


constexpr double meetEaseTime = 0.04; // s: the offsets follow the push this fast (and back when apart)

struct Box
{
    glm::vec3 centre;
    glm::mat3 axes; // columns: its unit axes
    glm::vec3 half;
};

// How deep two boxes overlap along the axis they are least deep on (separating axes: each's 3 faces and the 9 edge
// pairs), with that axis from `a` to `b` in `normal`; 0 apart.
[[nodiscard]] float overlap(const Box& a, const Box& b, glm::vec3& normal)
{
    const glm::vec3 d     = b.centre - a.centre;
    float           least = ZA_FLOAT_MAX;
    const auto      test  = [&](glm::vec3 axis)
    {
        const float len = glm::length(axis);
        if (len < 1e-4f)
        {
            return true; // (parallel edges: the faces' axes decide)
        }
        axis /= len;
        float ra = 0.f, rb = 0.f;
        for (int i = 0; i < 3; i++)
        {
            ra += a.half[i] * za::fabs(glm::dot(a.axes[i], axis));
            rb += b.half[i] * za::fabs(glm::dot(b.axes[i], axis));
        }
        const float along = glm::dot(d, axis);
        const float depth = ra + rb - za::fabs(along);
        if (depth <= 0.f)
        {
            return false;
        }
        if (depth < least)
        {
            least  = depth;
            normal = along < 0.f ? -axis : axis;
        }
        return true;
    };
    for (int i = 0; i < 3; i++)
    {
        if (!test(a.axes[i]) || !test(b.axes[i]))
        {
            return 0.f;
        }
    }
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (!test(glm::cross(a.axes[i], b.axes[j])))
            {
                return 0.f;
            }
        }
    }
    return least == ZA_FLOAT_MAX ? 0.f : least;
}

[[nodiscard]] bool valid(int ent, const qmodel_t* model)
{
    return ent > 0 && ent < cl.num_entities && cl_entities[ent].model &&
           (!model || ragdoll::ownModel(cl_entities[ent]) == model) && cl_entities[ent].model->type != mod_sprite;
}

[[nodiscard]] bool netPlace(int ent, int h, glm::vec3& pos, glm::mat3& rot)
{
    const NetPlace& p = hs().netPlaces[h];
    if (!ent || p.ent != ent || cls.state != ca_connected || svstatus::local().active)
    {
        return false;
    }
    pos = p.pos;
    rot = p.rot;
    return true;
}

void reset(held::HeldSeat& own)
{
    for (int h = 0; h < 2; h++)
    {
        own.holding[h]     = Held{};
        own.easing[h]      = Easing{};
        own.handEase[h]    = HandEase{};
        own.bothRelease[h] = BothRelease{};
        own.netPlaces[h]   = NetPlace{};
    }
    own.both = Both{};
    own.meet = Meet{};
}

// The weapon drawn in hand `h` as a box in the world: where it is in the hand as drawn last frame (view::drawnWeapon),
// placed from this frame's hand `s`. False: none (the fist, or not drawn lately).
[[nodiscard]] bool weaponBox(const hands::State& s, int h, Box& out)
{
    const view::DrawnWeapon& d = view::drawnWeapon(h);
    if (!d.model || d.when < 0.0 || vr_gametime - d.when > 0.5 || !s.valid)
    {
        return false;
    }
    WeaponBox& wb = hs().weaponBoxes[h];
    if (wb.model != d.model || wb.mirrored != d.mirrored || wb.name != d.model->name)
    {
        wb.model    = d.model;
        wb.mirrored = d.mirrored;
        wb.name     = d.model->name;
        za::Vector<glm::vec3> vertices;
        wb.valid = held::modelVertices(d.model, d.mirrored, vertices) && !vertices.empty();
        wb.lo    = glm::vec3{1e9f};
        wb.hi    = glm::vec3{-1e9f};
        for (const glm::vec3& v : vertices)
        {
            wb.lo = glm::min(wb.lo, v);
            wb.hi = glm::max(wb.hi, v);
        }
    }
    if (!wb.valid)
    {
        return false;
    }
    glm::mat4 hand{held::axesFromAngles(&s.rot[h][0], true)};
    hand[3]              = glm::vec4{s.pos[h], 1.f};
    const glm::mat4 m    = hand * d.inHand;
    const glm::vec3 half = (wb.hi - wb.lo) * 0.5f;
    out.centre           = glm::vec3{m * glm::vec4{(wb.lo + wb.hi) * 0.5f, 1.f}};
    for (int i = 0; i < 3; i++)
    {
        const glm::vec3 axis{m[i]};
        const float     len = glm::length(axis);
        out.axes[i]         = len > 1e-6f ? axis / len : glm::vec3{0.f};
        out.half[i]         = half[i] * len;
    }
    return true;
}

// The seated magazine of the weapon drawn in hand `h` (vr_reload_mag_collide: solid with the gun), its box in the world
// as weaponBox places the gun's: as drawn last frame in the hand (view::DrawnWeapon::magBox), placed from this frame's
// hand `s`. False: none.
[[nodiscard]] bool magazineBox(const hands::State& s, int h, Box& out)
{
    const view::DrawnWeapon& d = view::drawnWeapon(h);
    if (!d.mag || !d.model || d.when < 0.0 || vr_gametime - d.when > 0.5 || !s.valid || !vr_reload_mag_collide.value)
    {
        return false;
    }
    const glm::mat3 rot = held::axesFromAngles(&s.rot[h][0], true);
    out.centre          = s.pos[h] + rot * d.magBox[0];
    for (int i = 0; i < 3; i++)
    {
        const glm::vec3 axis = rot * d.magBox[i + 1];
        const float     len  = glm::length(axis);
        out.axes[i]          = len > 1e-6f ? axis / len : glm::vec3{0.f};
        out.half[i]          = len;
    }
    return true;
}

// The drawn box of the prop `hd` holds, where the hand has it now.
[[nodiscard]] bool propBox(const Held& hd, Box& out)
{
    glm::vec3 lo, hi;
    if (!held::drawnBox(hd.ent, lo, hi))
    {
        return false;
    }
    out = Box{hd.lastPos + hd.lastRot * ((lo + hi) * 0.5f), hd.lastRot, (hi - lo) * 0.5f};
    return true;
}

[[nodiscard]] carry2h::Frame controller(const hands::State& s, int h)
{
    return {s.pos[h], carry2h::fromAngles(&s.rot[h][0], true)};
}

// Drawn props use the same torso sweep as QC; local hand following must not draw a crate through the body. Only
// while your hand holds it (mainhand_held/offhand_held): a dropped crate easing back to its body is drawn where it is.
// `bodyChecked`: the pose was put through localBodyFrame already this frame (holdFrame, bothFrame): not swept again.
void heldPlace(entity_t& e, const glm::vec3& desired, const glm::mat3& rot, bool bodyChecked = false)
{
    carry2h::Frame to{desired, glm::quat_cast(rot)};
    if (!bodyChecked && svstatus::local().active)
    {
        localpose::host().carry.constrain(CL_SeatIndex(), static_cast<int>(&e - cl_entities), to, nullptr);
    }
    const glm::vec3 pos = to.pos;
    e.origin[0]         = pos.x;
    e.origin[1]         = pos.y;
    e.origin[2]         = pos.z;
    held::anglesFromAxes(rot, e.angles, e.model->type == mod_brush);
}

void holdFrame(int h, const hands::State& s, int bothEnt)
{
    Held&        hd   = hs().holding[h];
    const int    want = cl.stats[h == 1 ? protocol::STAT_QVR_CARRYMAIN : protocol::STAT_QVR_CARRYOFF];
    const double now  = cl.time;
    if (want != hd.ent)
    {
        // (Let go of by both hands at once: eased once.)
        if (hd.ent && hd.drawn && hs().easing[0].ent != hd.ent && hs().easing[1].ent != hd.ent)
        {
            hs().easing[h] = Easing{hd.ent, hd.model, now, false, hd.lastPos, hd.lastRot};
        }
        if (hd.drawn && hd.bodyShift != glm::vec3{0.f})
        {
            // (drawn on it where the body held it: back onto its controller)
            hs().handEase[h]      = {now, hd.bodyShift, glm::quat{1.f, 0.f, 0.f, 0.f}};
            hs().handEase[h].time = carryEaseTime(glm::length(hd.bodyShift), handEaseTime);
        }
        hd     = Held{};
        hd.ent = want;
    }

    hd.drawn = false;
    if (!hd.ent || !s.valid || hs().playerFrames < handsInWorld || !valid(hd.ent, hd.placed ? hd.model : nullptr))
    {
        return;
    }

    if (hd.ent == bothEnt)
    {
        return; // held in both hands: bothFrame places it
    }

    entity_t&       e     = cl_entities[hd.ent];
    const bool      brush = e.model->type == mod_brush;
    const glm::mat3 hand  = held::axesFromAngles(&s.rot[h][0], true);
    if (!hd.placed)
    {
        hd.since = cl.time;
        // Just taken (not from the other hand: leaveBoth set its own): drawn from where it was in the world onto its
        // place in the hand over vr_carry_grab_ease s (its grip may turn and move it there: Fixed, In the Palm).
        if (hd.fromSince < 0.0 && vr_carry_grab_ease.value > 0.f && e.model)
        {
            hd.fromSince   = cl.time;
            hd.fromTime    = vr_carry_grab_ease.value;
            hd.fromStarted = false;
            // (the server put it in the hand at once: its last message before that has where it was)
            hd.fromPos = glm::vec3{e.msg_origins[1][0], e.msg_origins[1][1], e.msg_origins[1][2]};
            hd.fromRot = glm::quat_cast(held::axesFromAngles(e.msg_angles[1], brush));
            // (H's hand took it where it lay: from there; the message before may have it on its way to the hand already)
            (void)flatfgrab::lay(h, hd.ent, hd.fromPos, hd.fromRot);
            float               partScale = 1.f;
            const ragdoll::Rig* partRig   = nullptr;
            glm::quat           partRot;
            glm::vec3           partPos;
            if (ragdoll::drawnPart(hd.ent, e.frame, partRot, partPos, partScale, &partRig) && partRig->piece)
            {
                hd.fromPos = partPos; // (a jointed limb: from where the part taken was, another was the entity's before)
                hd.fromRot = partRot;
            }
        }
    }
    // Kept as the other hand let go of it, still off its place on this one (grip::slacken): both drawn as far off the
    // controller as the server has it, until the hand has moved.
    glm::vec3  slackPos;
    glm::quat  slackTurn;
    const bool slack = svstatus::local().active && localpose::host().carry.slack(hd.ent, slackPos, slackTurn);
    if (slack)
    {
        const glm::quat at    = glm::quat_cast(hand);
        hs().handEase[h]      = {now, hand * slackPos, glm::normalize(at * slackTurn * glm::inverse(at))};
        hs().handEase[h].time = carryEaseTime(glm::length(slackPos), handEaseTime);
        hd.fromSince          = -1.0;
    }
    if (!hd.placed || slack || now - hd.since < placeTime)
    {
        const bool placed = svstatus::local().active
                                ? localpose::host().carry.inHand(CL_SeatIndex(), hd.ent, h, e.model, hd.pos, hd.rot)
                                : netPlace(hd.ent, h, hd.pos, hd.rot);
        if (!placed)
        {
            // A remote server without its place yet: from where it has it, and this frame's controller.
            const glm::vec3 o{e.msg_origins[0][0], e.msg_origins[0][1], e.msg_origins[0][2]};
            hd.pos = glm::transpose(hand) * (o - s.pos[h]);
            hd.rot = glm::transpose(hand) * held::axesFromAngles(e.msg_angles[0], brush);
        }
        hd.model      = ragdoll::ownModel(e);
        hd.placed     = true;
        hd.generation = props::settingsGeneration();
    }
    else if (netPlace(hd.ent, h, hd.pos, hd.rot))
    {
        hd.generation = props::settingsGeneration(); // (a remote server's place as it sends it: its changes too)
    }
    else if (hd.generation != props::settingsGeneration())
    {
        // Its Held Object Offsets changed while it is held (a slider, its Grip mode): placed again at once, where the
        // server places it (a listen server: vr_grip.hpp); a remote server's place is taken again (for placeTime).
        hd.generation = props::settingsGeneration();
        grip::Place p;
        if (svstatus::local().active && localpose::host().carry.reposition(hd.ent, p))
        {
            hd.pos = p.pos;
            hd.rot = p.rot;
            if (developer.value || vr_debug_carry.value)
            {
                Con_Printf("held: %d placed again in the %s hand at %.2f %.2f %.2f (generation %u, frame %d)\n",
                           hd.ent,
                           h == 1 ? "main" : "off",
                           hd.pos.x,
                           hd.pos.y,
                           hd.pos.z,
                           hd.generation,
                           host_framecount);
            }
        }
        else
        {
            hd.since = cl.time;
        }
    }

    // Drawn in the drawn hand: tired arms shake it (looks only: vr_fatigue.cpp) and hits knock it (vr_painknock.cpp),
    // as the hand drawn round it.
    glm::vec3 shakePos, shakeAngles, painPos, painAngles;
    fatigue::shake(h, shakePos, shakeAngles);
    painknock::offset(h, painPos, painAngles);
    shakePos += painPos;
    shakeAngles += painAngles;
    const glm::vec3 shakenRot = s.rot[h] + shakeAngles;
    const glm::mat3 drawnAxes = held::axesFromAngles(&shakenRot[0], true);
    hd.baseHandPos            = s.pos[h] + shakePos;
    hd.baseHandAxes           = drawnAxes;
    hd.lastPos                = s.pos[h] + shakePos + drawnAxes * hd.pos;
    hd.lastRot                = drawnAxes * hd.rot;
    if (hd.fromSince >= 0.0)
    {
        // Just let go of by the other hand: from where both had it onto its place in this one (leaveBoth).
        const double t = cl.time - hd.fromSince;
        if (!hd.fromStarted)
        {
            hd.fromStarted = true;
            hd.fromOffset  = hd.fromPos - hd.lastPos;
            hd.fromTime    = za::max(hd.fromTime, carryEaseTime(glm::length(hd.fromOffset), hd.fromTime));
            hd.fromTurn    = glm::normalize(hd.fromRot * glm::inverse(glm::quat_cast(hd.lastRot)));
            if (hd.fromTurn.w < 0.f)
            {
                hd.fromTurn = -hd.fromTurn; // (the short way round)
            }
            if (developer.value || vr_debug_carry.value)
            {
                Con_Printf("held: %d eased into the %s hand over %.2f s from %.1f units and %.1f degrees off its place\n",
                           hd.ent,
                           h == 1 ? "main" : "off",
                           hd.fromTime,
                           glm::length(hd.fromOffset),
                           glm::degrees(2.f * za::acos(za::min(hd.fromTurn.w, 1.f))));
            }
        }
        if (t < 0.0 || t >= hd.fromTime || glm::length(hd.fromOffset) > 64.f)
        {
            hd.fromSince = -1.0;
        }
        else
        {
            const float w = carryEaseRemaining(t, hd.fromTime);
            hd.lastPos += hd.fromOffset * w;
            hd.lastRot = glm::mat3_cast(glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, hd.fromTurn, w)) * hd.lastRot;
        }
    }
    carry2h::Frame bodyPose{hd.lastPos, glm::quat_cast(hd.lastRot)};
    if (svstatus::local().active)
        localpose::host().carry.constrain(CL_SeatIndex(), hd.ent, bodyPose, nullptr);
    hd.bodyShift = bodyPose.pos - hd.lastPos;
    hd.lastPos   = bodyPose.pos;
    heldPlace(e, hd.lastPos, hd.lastRot, true);
    hd.drawn = true;
}


// vr_embed_probe_skewj: the most the gib's place in the server's hand moved since the frame before (it rides the blade
// rigidly, so 0 but for a slide along it: anything else is the server placing it from a hand other than the one it reports).
void skewerJitterProbe(const SkewerDrawn& d)
{
    if (!vr_embed_probe.string[0])
    {
        return;
    }
    for (int k = 0; k < hs().skewerDrawnBeforeCount; k++)
    {
        const SkewerDrawn& b = hs().skewerDrawnBefore[k];
        if (b.ent == d.ent && b.hand == d.hand)
        {
            const float moved = glm::distance(b.pos, d.pos) / units::metresToUnits() * 100.f;
            Cvar_SetValueQuick(&vr_embed_probe_skewj, za::fmax(vr_embed_probe_skewj.value, moved));
            return;
        }
    }
}

void skewerFrame(const hands::State& s)
{
    hs().skewerDrawnBeforeCount = hs().skewerDrawnCount;
    for (int k = 0; k < hs().skewerDrawnCount; k++)
    {
        hs().skewerDrawnBefore[k] = hs().skewerDrawn[k];
    }
    hs().skewerDrawnCount = 0;

    if (!s.valid || hs().playerFrames < handsInWorld)
        return;
    if (!svstatus::local().active)
    {
        for (int i = 0; i < hs().remoteCount; ++i)
        {
            const auto& d = hs().remoteSkewers[i];
            if (valid(d.ent, nullptr))
                hs().skewerDrawn[hs().skewerDrawnCount++] = d;
        }
    }
    else
        localpose::host().carry.visitSkewers(CL_SeatIndex(),
                                             cl.viewentity,
                                             cl.num_entities,
                                             [](const SkewerDrawn& d, const qmodel_t* model)
        {
            if (valid(d.ent, model))
                hs().skewerDrawn[hs().skewerDrawnCount++] = d;
            return hs().skewerDrawnCount < skewerDrawnMost;
        });
    if (!hs().skewerDrawnCount)
        return;
    glm::mat3 drawnAxes[2];
    glm::vec3 drawnPos[2];
    for (int h = 0; h < 2; h++)
    {
        // (shaken and knocked as the held props and the weapon are: holdFrame)
        glm::vec3 shakePos, shakeAngles, painPos, painAngles;
        fatigue::shake(h, shakePos, shakeAngles);
        painknock::offset(h, painPos, painAngles);
        const glm::vec3 shakenRot = s.rot[h] + shakeAngles + painAngles;
        drawnAxes[h]              = held::axesFromAngles(&shakenRot[0], true);
        drawnPos[h]               = s.pos[h] + shakePos + painPos;
    }

    for (int k = 0; k < hs().skewerDrawnCount; ++k)
    {
        const auto& d = hs().skewerDrawn[k];
        auto&       e = cl_entities[d.ent];
        const int   h = d.hand;
        skewerJitterProbe(d);
        if (vr_carry_local.value)
        {
            heldPlace(e, drawnPos[h] + drawnAxes[h] * d.pos, drawnAxes[h] * d.rot, true);
        }
    }
}

// After both hands' holdFrame: props held one in each hand kept apart, or a prop and the other hand's weapon (Meet).
void meetFrame(const hands::State& s)
{
    const double dt = hs().meet.last < 0.0 ? 0.0 : za::clamp(cl.time - hs().meet.last, 0.0, 0.1);
    hs().meet.last  = cl.time;
    glm::vec3 want[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    float     depth = 0.f;
    Held&     a     = hs().holding[0];
    Held&     b     = hs().holding[1];
    // A prop held in one hand (not in both), against the other hand's prop or its weapon.
    const bool propA = a.drawn && a.ent != hs().both.ent;
    const bool propB = b.drawn && b.ent != hs().both.ent;
    Box        boxA{}, boxB{};
    bool       haveA = false, haveB = false;
    // The weapon's seated magazine (vr_reload_mag_collide), solid with it: the prop kept off whichever it is deeper in.
    Box  magA{}, magB{};
    bool haveMagA = false, haveMagB = false;
    hs().meet.weapon   = !propA || !propB;
    hs().meet.magazine = false;
    if (vr_held_collide.value && (propA || propB) && a.ent != b.ent)
    {
        haveA    = propA ? propBox(a, boxA) : !a.ent && weaponBox(s, 0, boxA);
        haveB    = propB ? propBox(b, boxB) : !b.ent && weaponBox(s, 1, boxB);
        haveMagA = haveA && !propA && magazineBox(s, 0, magA);
        haveMagB = haveB && !propB && magazineBox(s, 1, magB);
    }
    if (haveA && haveB)
    {
        // Where the hands have them: each drawn moved back along the way they are least deep by half of it, at most
        // vr_held_collide_max (deeper, they overlap by the rest).
        glm::vec3 n{0.f};
        depth = overlap(boxA, boxB, n);
        // A round from the ammo pouch (a shell, a magazine: QC vr_reload.qc) against the other hand's gun: it may go
        // vr_reload_collide_leniency cm into the gun's box before the two are kept apart, so that it reaches the port
        // under the receiver or the well (the box is the whole gun's, down to its grip).
        const auto isRound = [](const Held& hd)
        {
            const qmodel_t* m = hd.drawn && hd.ent > 0 ? cl_entities[hd.ent].model : nullptr;
            return m && modelmeta::isRound(m);
        };
        if (hs().meet.weapon && (isRound(a) || isRound(b)))
        {
            depth = za::max(0.f, depth - za::max(vr_reload_collide_leniency.value, 0.f) * units::metresToUnits() / 100.f);
            // And none at all as the round comes to the port (MP B27): pushed apart there, the round was drawn off its
            // place in the hand (where the server has it, and tests it) while the gun's drawn port (the one the server
            // tests it against: the move's) moved away, 0.6-1.3 units each: a magazine drawn at the well did not seat,
            // and one placed by its drawn port missed (mp_disarm).
            depth *= held::roundPortEase(s, isRound(a) ? 0 : 1);
        }
        // Its seated magazine's own box (none of the leniency: its well is taken), where it is deeper.
        if (haveMagA || haveMagB)
        {
            glm::vec3   magN{0.f};
            const float magDepth = haveMagA ? overlap(magA, boxB, magN) : overlap(boxA, magB, magN);
            hs().meet.magazine   = magDepth > depth;
            if (hs().meet.magazine)
            {
                depth = magDepth;
                n     = magN;
            }
        }
        if (depth > 0.f)
        {
            const float most = za::max(vr_held_collide_max.value, 0.f) * units::metresToUnits() / 100.f;
            const float each = za::min(depth * 0.5f, most);
            want[0]          = -n * each;
            want[1]          = n * each;
        }
    }

    // A buzz in both hands as they meet.
    const bool touching = depth > 0.f;
    if (touching && !hs().meet.touching)
    {
        haptics::meet();
    }
    if (touching != hs().meet.touching && vr_debug_carry.value)
    {
        Con_Printf("held: %d and %d %s%s (boxes' half sizes %.1f %.1f %.1f and %.1f %.1f %.1f units; the hands %.1f units apart)\n",
                   a.ent,
                   b.ent,
                   touching ? "meet" : "apart",
                   hs().meet.weapon ? " (a weapon)" : "",
                   boxA.half.x,
                   boxA.half.y,
                   boxA.half.z,
                   boxB.half.x,
                   boxB.half.y,
                   boxB.half.z,
                   glm::distance(s.pos[0], s.pos[1]));
    }
    hs().meet.touching = touching;

    const float w = dt > 0.0 ? static_cast<float>(za::min(1.0, dt / meetEaseTime)) : 1.f;
    for (int h = 0; h < 2; h++)
    {
        Held& hd = hs().holding[h];
        hs().meet.offset[h] += (want[h] - hs().meet.offset[h]) * w;
        if (glm::length(hs().meet.offset[h]) < 0.01f)
        {
            hs().meet.offset[h] = glm::vec3{0.f};
            continue;
        }
        if (!hd.drawn)
        {
            continue; // a weapon: its hand drawn moved by the view (drawnPush)
        }
        hd.lastPos += hs().meet.offset[h];
        heldPlace(cl_entities[hd.ent], hd.lastPos, hd.lastRot);
    }
    if (vr_debug_carry.value && touching)
    {
        Con_Printf("held: %d and %d%s meet %.1f cm deep (%.1f cm apart); drawn moved apart by %.1f and %.1f cm\n",
                   a.ent,
                   b.ent,
                   hs().meet.magazine ? " (a weapon's magazine)"
                   : hs().meet.weapon ? " (a weapon)"
                                      : "",
                   depth / units::metresToUnits() * 100.f,
                   glm::distance(boxA.centre, boxB.centre) / units::metresToUnits() * 100.f,
                   glm::length(hs().meet.offset[0]) / units::metresToUnits() * 100.f,
                   glm::length(hs().meet.offset[1]) / units::metresToUnits() * 100.f);
    }
}

// A prop held in one hand against the walls (and the level's brush entities: doors, lifts), after meetFrame: drawn held
// out of them, the hand with it, as far as vr_held_collide_wall_max (deeper, it goes in by the rest; the server drops
// it when the hand is 32 units past where it stops: VR_Carry_Follow). The test: lines from the hand (out of the walls:
// handpose) to its drawn box's corners and faces' middles; each that meets a wall, a plane there the point must be
// moved back out of; the push the least move out of them all (Gauss-Seidel), tested again from there (three rounds at
// most). Looks only, as meetFrame. Out at once; back in over meetEaseTime; a buzz in the hand as it touches.
void wallFrame(const hands::State& s)
{
    const float     m2u    = units::metresToUnits();
    const float     most   = za::max(vr_held_collide_wall_max.value, 0.f) * m2u / 100.f;
    constexpr float margin = 0.25f; // units off the wall
    for (int h = 0; h < 2; h++)
    {
        Held&     hd = hs().holding[h];
        glm::vec3 want{0.f};
        float     deepest    = 0.f;
        int       deepestEnt = 0; // the client entity met deepest (0: the world)
        Box       box{};
        if (vr_held_collide_walls.value && most > 0.f && hd.drawn && hd.ent != hs().both.ent && s.valid && propBox(hd, box))
        {
            glm::vec3 points[14];
            int       n = 0;
            for (int i = 0; i < 8; i++)
            {
                const glm::vec3 c{(i & 1) ? 1.f : -1.f, (i & 2) ? 1.f : -1.f, (i & 4) ? 1.f : -1.f};
                points[n++] = box.centre + box.axes * (c * box.half);
            }
            for (int i = 0; i < 3; i++)
            {
                points[n++] = box.centre + box.axes[i] * box.half[i];
                points[n++] = box.centre - box.axes[i] * box.half[i];
            }
            const glm::vec3 grip = s.pos[h] + hs().meet.offset[h];
            struct Plane
            {
                glm::vec3 n;
                float     c;
            };
            Plane     planes[3 * 14];
            int       count = 0;
            glm::vec3 p{0.f};
            for (int round = 0; round < 3; round++)
            {
                bool found = false;
                for (const glm::vec3& point : points)
                {
                    const glm::vec3 end    = point + p;
                    int             hitEnt = 0;
                    const trace_t tr = worldtrace::world(grip + p, end, true, true, hs().holding[0].ent, hs().holding[1].ent, &hitEnt);
                    if (tr.startsolid || tr.allsolid || tr.fraction >= 1.f)
                    {
                        continue;
                    }
                    const glm::vec3 wallN = worldtrace::normal(tr);
                    const float     depth = glm::dot(worldtrace::endPos(tr) - end, wallN); // behind the wall
                    if (depth + margin <= 0.f || count >= 3 * 14)
                    {
                        continue;
                    }
                    if (depth >= deepest)
                    {
                        deepestEnt = hitEnt;
                    }
                    deepest         = za::max(deepest, depth);
                    planes[count++] = Plane{wallN, depth + margin + glm::dot(p, wallN)};
                    found           = true;
                }
                if (!found)
                {
                    break;
                }
                for (int sweep = 0; sweep < 16; sweep++)
                {
                    float worst = 0.f;
                    for (int i = 0; i < count; i++)
                    {
                        const float short_ = planes[i].c - glm::dot(p, planes[i].n);
                        if (short_ > 0.f)
                        {
                            p += planes[i].n * short_;
                            worst = za::max(worst, short_);
                        }
                    }
                    if (worst < 0.01f)
                    {
                        break;
                    }
                }
                if (glm::length(p) > 2.f * most)
                {
                    break;
                }
            }
            want = glm::length(p) > most ? p * (most / glm::length(p)) : p;
        }

        // Out at once, back over meetEaseTime.
        glm::vec3& wall = hs().meet.wall[h];
        if (glm::dot(want - wall, want) > 0.f)
        {
            wall = want;
        }
        else
        {
            const float w = static_cast<float>(za::min(1.0, hs().wallLast[h].age() / meetEaseTime));
            wall += (want - wall) * w;
        }
        hs().wallLast[h].mark();
        if (glm::length(wall) < 0.01f || !hd.drawn)
        {
            wall = glm::vec3{0.f};
        }

        const bool touching = want != glm::vec3{0.f};
        if (touching && !hs().meet.wallTouching[h])
        {
            // (sysweap, B Dual 5: the canonical buzz, whose mixed-seat guard keeps a desk seat's wall touch off the
            // headset's controllers; it checks vr_disablehaptics itself)
            haptics::pulse(h, 0.03f, 0.3f, 90.f);
        }
        if (vr_debug_carry.value && (touching || hs().meet.wallTouching[h]))
        {
            // Its drawn box's lowest corner over the surface under it (below: into it; a floor, a table top).
            float lowest = 1e9f;
            if (Box drawnBox{}; propBox(hd, drawnBox))
            {
                for (int i = 0; i < 8; i++)
                {
                    const glm::vec3 c{(i & 1) ? 1.f : -1.f, (i & 2) ? 1.f : -1.f, (i & 4) ? 1.f : -1.f};
                    const glm::vec3 at = drawnBox.centre + drawnBox.axes * (c * drawnBox.half) + wall;
                    const trace_t   tr = worldtrace::world(at + glm::vec3{0.f, 0.f, 32.f},
                                                           at - glm::vec3{0.f, 0.f, 64.f},
                                                           true,
                                                           true,
                                                           hs().holding[0].ent,
                                                           hs().holding[1].ent);
                    if (!tr.allsolid && tr.fraction < 1.f)
                    {
                        lowest = za::min(lowest, at.z - tr.endpos[2]);
                    }
                }
            }
            Con_Printf(
                "held: %d in the %s hand %s a wall: %.1f cm deep; drawn moved back %.1f cm (%.2f %.2f %.2f); lowest "
                "corner %.2f units over the surface below\n",
                hd.ent,
                h == 1 ? "main" : "off",
                touching ? "against" : "off",
                deepest / m2u * 100.f,
                glm::length(wall) / m2u * 100.f,
                wall.x,
                wall.y,
                wall.z,
                lowest);
            if (touching && deepestEnt)
            {
                // A brush entity (a door, a lift, the prop table): its model's box against the box it is drawn in.
                const entity_t& w = cl_entities[deepestEnt];
                glm::vec3       lo{0.f}, hi{0.f};
                qvr::held::drawnBox(deepestEnt, lo, hi);
                Con_Printf(
                    "held: the wall is entity %d (%s) at %.1f %.1f %.1f, angles %.1f %.1f %.1f: its model's box %.1f %.1f %.1f .. "
                    "%.1f %.1f %.1f, drawn in %.1f %.1f %.1f .. %.1f %.1f %.1f\n",
                    deepestEnt,
                    w.model ? w.model->name : "?",
                    w.origin[0],
                    w.origin[1],
                    w.origin[2],
                    w.angles[0],
                    w.angles[1],
                    w.angles[2],
                    w.model ? w.model->mins[0] : 0.f,
                    w.model ? w.model->mins[1] : 0.f,
                    w.model ? w.model->mins[2] : 0.f,
                    w.model ? w.model->maxs[0] : 0.f,
                    w.model ? w.model->maxs[1] : 0.f,
                    w.model ? w.model->maxs[2] : 0.f,
                    lo.x,
                    lo.y,
                    lo.z,
                    hi.x,
                    hi.y,
                    hi.z);
            }
        }
        hs().meet.wallTouching[h] = touching;
        if (wall != glm::vec3{0.f})
        {
            hd.lastPos += wall;
            heldPlace(cl_entities[hd.ent], hd.lastPos, hd.lastRot);
        }
    }
}

// Held in both hands no more (one let go, or both): each hand drawn on its grip eases back onto its controller. The
// hand still holding it holds it where the server now has it, moved onto that hand's grip (carry2h::keep), not where
// both had it: the hand held it as far off as it was off its grip (up to the drift; the drift and the detach pulled
// off), and what hands and shots meet was there, not where it was drawn. Its place is taken again from the server
// (placeTime) and it is drawn eased onto it from where both had it, with the hand.
void leaveBoth()
{
    for (int h = 0; h < 2; h++)
    {
        hs().handEase[h] = {cl.time,
                            hs().both.drawn[h].pos - hs().both.hands[h].pos,
                            glm::normalize(hs().both.drawn[h].rot * glm::inverse(hs().both.hands[h].rot))};
        Held& hd         = hs().holding[h];
        if (hd.ent == hs().both.ent && valid(hd.ent, hs().both.model))
        {
            // (Until the server's place is taken: on its grip in this hand, as carry2h::keep puts it.)
            const glm::mat3 hand = glm::mat3_cast(hs().both.hands[h].rot * hs().both.hold.wrist[h]);
            const auto&     hold = hs().both.hold;
            carry2h::Frame  from = hs().both.object;
            hd.pos               = glm::transpose(hand) * -(from.rot * hold.grip[h]);
            hd.rot               = glm::transpose(hand) * glm::mat3_cast(from.rot);
            glm::quat partRot;
            glm::vec3 partPos;
            if (hold.lead >= 0 && h != hold.lead && ragdoll::piecePart(hd.ent, hs().both.root, hold.part, partRot, partPos))
            {
                // (a jointed limb: its part in this hand is the entity now)
                from   = {from.pos + from.rot * partPos, from.rot * partRot};
                hd.rot = glm::mat3_cast(glm::inverse(hold.partTurn));
                hd.pos = -(hd.rot * hold.partGrip);
            }
            hd.model     = hs().both.model;
            hd.placed    = true;
            hd.since     = cl.time;
            hd.fromSince = cl.time;
            // (the hand and the thing on it together)
            const glm::vec3 to = hs().both.hands[h].pos + glm::mat3_cast(hs().both.hands[h].rot) * hd.pos;
            hs().handEase[h].time = carryEaseTime(za::max(glm::length(hs().handEase[h].offset), glm::distance(from.pos, to)),
                                                  handEaseTime);
            hd.fromTime    = hs().handEase[h].time;
            hd.fromStarted = false;
            hd.fromPos     = from.pos;
            hd.fromRot     = from.rot;
        }
    }
    if (vr_debug_carry.value)
    {
        Con_Printf("carry2h: %d held in both hands no more\n", hs().both.ent);
    }
    hs().both = Both{};
}

// Held in both hands (`ent`, both carry stats): placed by both hands' controllers this frame (vr_carry2h.hpp), and
// each hand drawn on its grip.
void bothFrame(const hands::State& s, int ent, double now)
{
    if (!ent || !s.valid || hs().playerFrames < handsInWorld ||
        !valid(ent, hs().both.ent == ent ? hs().both.model : nullptr))
    {
        if (ent && !valid(ent, nullptr))
        {
            hs().both = Both{};
        }
        return;
    }

    entity_t&            e        = cl_entities[ent];
    const bool           brush    = e.model->type == mod_brush;
    const carry2h::Frame hands[2] = {controller(s, 0), controller(s, 1)};
    carry2h::Frame last = hs().both.object; // (where it was drawn last: kept out of walls from there, carry2h::clear)
    if (hs().both.ent != ent)
    {
        // The second hand took it: from where it is drawn now, in the hand that held it (its place this frame), or
        // where the server has it.
        carry2h::Frame object{geom::vec(e.msg_origins[0]), carry2h::fromAngles(e.msg_angles[0], brush)};
        int            joining = -1;
        for (int h = 0; h < 2; h++)
        {
            const Held& hd = hs().holding[h];
            if (hd.ent == ent && hd.placed && hd.model == ragdoll::ownModel(e))
            {
                const glm::mat3 hand = glm::mat3_cast(hands[h].rot);
                joining              = 1 - h;
                object               = {hands[h].pos + hand * hd.pos, glm::normalize(glm::quat_cast(hand * hd.rot))};
                break;
            }
        }
        hs().both       = Both{};
        hs().both.ent   = ent;
        hs().both.model = ragdoll::ownModel(e);
        hs().both.root  = e.frame;
        // A listen server: the server's own hold (its grips and turns in the hands as it took them when the second
        // hand gripped), so that both place it alike. Recorded here, a frame or more later from hands that moved since,
        // the grips differed from the server's by as much. A remote server: from where it is drawn now.
        const bool local = svstatus::local().active && localpose::host().carry.both(ent, hs().both.hold);
        if (!local)
            hs().both.hold = carry2h::record(object, hands);
        // The server already recorded each fitted wrist. On a remote client
        // fit the joining wrist to the visible surface once at pickup.
        auto& both = hs().both;
        for (int h = 0; h < 2; ++h)
        {
            both.contact[h] = carry2h::onGrip(both.hold, {}, h);
            both.contact[h].rot *= both.hold.wrist[h];
        }
        auto& prop = hs().remoteSurface;
        if (!local && joining >= 0 && held::drawnBox(ent, prop.lo, prop.hi))
        {
            prop.slot  = props::slotForModel(ragdoll::ownModel(e));
            prop.brush = brush;
            if (grip::freeGrip(prop))
            {
                const auto*     net = client::entityVr(ent);
                const glm::vec3 zero{0.f};
                DrawnTransform xf{e.model, net ? net->scale : zero, net ? net->scaleOrigin : zero, net ? net->offset : zero};
                xf.size *= ENTSCALE_DECODE(e.scale);
                prop.vertices.clear();
                visitDrawnTriangles(e.model,
                                    xf,
                                    e.frame,
                                    [&](const glm::vec3& a, const glm::vec3& b, const glm::vec3& c)
                {
                    prop.vertices.pushBack(a);
                    prop.vertices.pushBack(b);
                    prop.vertices.pushBack(c);
                });
                auto&      at    = both.contact[joining];
                const auto rot   = glm::mat3_cast(both.hold.inHand[joining]);
                const auto frame = grip::handFrame(joining, joining == HAND_OFF, true);
                at.pos           = -(at.rot * grip::surfacePlace(prop, frame, {-(rot * at.pos), rot}));
            }
        }
        // Blend from the actual free wrist, which may already be pushed
        // out of the other hand's prop. Consume that push so the view
        // doesn't also ease it off independently. Preserve interrupted releases.
        for (int h = 0; h < 2; ++h)
        {
            auto&       start = hs().handEase[h];
            const float left  = start.since < 0.0 ? 0.f : carryEaseRemaining(now - start.since, start.time);
            // (and the hand that had it alone, drawn on it where the body held it)
            start.offset              = start.offset * left + view::takePropPush(h, e) + hs().holding[h].bodyShift;
            hs().holding[h].bodyShift = glm::vec3{0.f};
            start.turn                = glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, start.turn, left);
            start.since               = -1.0;
        }
        both.joinedAt = now;
        last          = object;
        if (vr_debug_carry.value)
        {
            Con_Printf("carry2h: %d in both hands, grips %.1f units apart\n", ent, hs().both.hold.span);
        }
    }

    else if (carry2h::Hold server; svstatus::local().active && localpose::host().carry.both(ent, server))
    {
        // (a reach the body gave a hand goes as that moves: carry2h::serverPlace)
        hs().both.hold.reach[0] = server.reach[0];
        hs().both.hold.reach[1] = server.reach[1];
    }

    hs().both.hands[0] = hands[0];
    hs().both.hands[1] = hands[1];
    hs().both.object   = carry2h::solve(hs().both.hold, hands);
    if (svstatus::local().active)
        localpose::host().carry.constrain(CL_SeatIndex(), ent, hs().both.object, &last);
    const glm::mat3 rot = glm::mat3_cast(hs().both.object.rot);
    heldPlace(e, hs().both.object.pos, rot, true);
    for (Held& hd : hs().holding)
    {
        hd.drawn   = true;
        hd.model   = ragdoll::ownModel(e);
        hd.lastPos = hs().both.object.pos;
        hd.lastRot = rot;
    }

    // Each hand on its grip as long as both hold it, wherever its controller is (the body or a wall stopping the thing short
    // of the hands, a hand pushed into it): kept within vr_carry_two_hands_drift of the controller, the one on the side the
    // thing was pushed to was drawn deep in it and the other off it. A hand pulled further off lets go (carry2h::detached).
    // Not turned too far off its controller (carry2h::drawnTurn). (vr_carry_two_hands_drift 0: drawn at the controllers.)
    const bool onGrips = vr_carry_two_hands_drift.value > 0.f;
    for (int h = 0; h < 2; h++)
    {
        const auto&    at     = hs().both.contact[h];
        const auto&    object = hs().both.object;
        carry2h::Frame grip{object.pos + object.rot * at.pos, object.rot * at.rot};
        const auto&    hold = hs().both.hold;
        glm::quat      partRot;
        glm::vec3      partPos;
        if (hold.lead >= 0 && h != hold.lead && ragdoll::piecePart(ent, e.frame, hold.part, partRot, partPos))
        {
            grip = {object.pos + object.rot * (partRot * hold.partGrip + partPos), object.rot * partRot * hold.partTurn};
        }
        const glm::vec3 from = carry2h::reached(hs().both.hold, hands[h], h).pos; // (a hand held out of it: from its reach)
        // Blend only the visual wrist correction. Tracking stays live and
        // releasing mid-transition starts from the actual pose drawn here.
        auto& drawn = hs().both.drawn[h];
        drawn       = {onGrips ? grip.pos : from, onGrips ? carry2h::drawnTurn(grip.rot, hands[h].rot) : hands[h].rot};
        const auto& start = hs().handEase[h];
        double&     time  = hs().both.enterTime[h];
        if (time < 0.0)
        {
            time = carryEaseTime(glm::distance(drawn.pos, hands[h].pos + start.offset), vr_carry_grab_ease.value);
        }
        if (const float entering = carryEaseRemaining(now - hs().both.joinedAt, time); entering > 0.f)
        {
            drawn.pos = glm::mix(drawn.pos, hands[h].pos + start.offset, entering);
            drawn.rot = glm::normalize(glm::slerp(drawn.rot, start.turn * hands[h].rot, entering));
        }
    }
}

void easeFrame(Easing& ea)
{
    const double t = cl.time - ea.since;
    if (!ea.ent || hs().holding[0].ent == ea.ent || hs().holding[1].ent == ea.ent || t >= easeTime || t < 0.0 ||
        !valid(ea.ent, ea.model))
    {
        ea = Easing{};
        return;
    }

    entity_t&       e     = cl_entities[ea.ent];
    const bool      brush = e.model->type == mod_brush;
    const glm::vec3 serverPos{e.origin[0], e.origin[1], e.origin[2]};
    const glm::mat3 serverRot = held::axesFromAngles(e.angles, brush);
    if (!ea.started)
    {
        ea.started = true;
        ea.offset  = ea.lastPos - serverPos;
        ea.turn    = glm::quat_cast(ea.lastRot * glm::transpose(serverRot));
        if (glm::length(ea.offset) > 64.f) // gone somewhere else (a teleport): no easing
        {
            ea = Easing{};
            return;
        }
    }

    float w = 1.f - static_cast<float>(t / easeTime);
    w *= w;
    heldPlace(e, serverPos + ea.offset * w, glm::mat3_cast(glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, ea.turn, w)) * serverRot);
}

// vr_debug_carry 2: one line a frame into carry_trace.txt (the game directory): the time; what is held (2 both hands,
// 1 the main hand, 0 the off hand, -1 nothing or easing back) and its entity; its drawn place and turn (x y z, then
// the quaternion w x y z of its axes); each hand's controller and drawn place and turn (main, then off); the place of
// what was its origin the frame before (of a jointed limb another part is the entity once a hand has that one:
// traceRoot), the server's place for it a message ago.
// seat-shared: a debug readout (one at a time) (vr_debug_carry's probe and its trace file)
FILE* carryTrace = nullptr; // carry_trace.txt, open while vr_debug_carry is 2 (trace)

void trace(const hands::State& s)
{
    FILE*& file = carryTrace;
    if (vr_debug_carry.value < 2.f)
    {
        if (file)
        {
            fclose(file);
            file = nullptr;
        }
        return;
    }
    if (!s.valid)
    {
        return;
    }
    const int mode = hs().both.ent ? 2 : hs().holding[1].drawn ? 1 : hs().holding[0].drawn ? 0 : -1;
    int       ent  = hs().both.ent           ? hs().both.ent
                     : hs().holding[1].drawn ? hs().holding[1].ent
                     : hs().holding[0].drawn ? hs().holding[0].ent
                                             : 0;
    for (const Easing& ea : hs().easing)
    {
        ent = ent ? ent : ea.ent;
    }
    ent = ent ? ent : hs().traceEnt;
    if (!ent || !valid(ent, nullptr))
    {
        return;
    }
    if (!file)
    {
        file = fopen(va("%s/carry_trace.txt", com_gamedir), "w");
        if (!file)
        {
            return;
        }
    }
    const entity_t& e    = cl_entities[ent];
    const auto      pose = [](const glm::vec3& p, const glm::quat& q)
    { return za::String{va(" %.4f %.4f %.4f %.7f %.7f %.7f %.7f", p.x, p.y, p.z, q.w, q.x, q.y, q.z)}; };
    za::String line = va("%.4f %d %d", cl.time, mode, ent);
    line += pose(geom::vec(e.origin), carry2h::fromAngles(e.angles, e.model->type == mod_brush));
    for (int h = 1; h >= 0; h--)
    {
        glm::vec3 pos = s.pos[h], angles = s.rot[h];
        line += pose(pos, carry2h::fromAngles(&angles[0], true));
        held::drawnHand(h, pos, angles);
        if (!hs().both.ent && hs().holding[1 - h].drawn)
            pos += view::heldOutOf(h, hs().holding[1 - h].ent);
        line += pose(pos, carry2h::fromAngles(&angles[0], true));
    }
    glm::vec3 was = geom::vec(e.origin);
    glm::quat partRot;
    glm::vec3 partPos;
    if (hs().traceRoot != e.frame && ragdoll::piecePart(ent, e.frame, hs().traceRoot, partRot, partPos))
    {
        was += carry2h::fromAngles(e.angles, false) * partPos;
    }
    hs().traceRoot = e.frame;
    line += va(" %.4f %.4f %.4f %.4f %.4f %.4f\n",
               was.x,
               was.y,
               was.z,
               e.msg_origins[1][0],
               e.msg_origins[1][1],
               e.msg_origins[1][2]);
    fputs(line.cStr(), file);
    fflush(file);
}

} // namespace

namespace qvr::held
{

void traceEntityImpl(int num)
{
    hs().traceEnt = num;
}

void outerPoints(const DrawnAs& d, Outline& out, Outline& held)
{
    glm::vec3 lo, hi;
    out.clear();
    held.clear();
    if (!outerPoints(d.model, d.scale, d.scaleOrigin, d.offset, out))
    {
        modelBox(d.model, d.scale, d.scaleOrigin, d.offset, lo, hi);
        for (int i = 0; i < 8; i++)
        {
            out.pushBack({(i & 1) ? hi.x : lo.x, (i & 2) ? hi.y : lo.y, (i & 4) ? hi.z : lo.z});
        }
    }
    if (!limbPartBox(d.model, d.scale, d.scaleOrigin, d.offset, d.frame, held))
    {
        held = out;
    }
    for (Outline* const of : {&out, &held})
    {
        for (glm::vec3& p : *of)
        {
            p *= d.size;
        }
    }
}

int placeInHand(int hand, glm::vec3& origin, glm::mat3& axes, bool& bothHands, glm::vec3& otherHand)
{
    if (hand < 0 || hand > 1)
    {
        return 0;
    }
    const Held& hd = hs().holding[hand];
    if (!hd.ent || !valid(hd.ent, nullptr))
    {
        return 0;
    }
    bothHands = hs().both.ent && hd.ent == hs().both.ent && hs().both.model;
    if (bothHands)
    {
        const glm::mat3 r = glm::mat3_cast(hs().both.hands[hand].rot);
        origin            = glm::transpose(r) * (hs().both.object.pos - hs().both.hands[hand].pos);
        axes              = glm::transpose(r) * glm::mat3_cast(hs().both.object.rot);
        otherHand         = glm::transpose(r) * (hs().both.hands[1 - hand].pos - hs().both.hands[hand].pos);
        return hd.ent;
    }
    if (!hd.placed || !hd.drawn)
    {
        return 0;
    }
    origin = hd.pos;
    axes   = hd.rot;
    return hd.ent;
}

float skewerDrawnOff(int hand, const glm::mat4& weapon, const glm::mat4& handPose)
{
    // Its place on the blade: its place in the server's hand, carried into the weapon's frame by the weapon's place in
    // the hand as drawn. Against where it is drawn, in the drawn weapon's frame (rigid both: units as in the world).
    const glm::mat4 weaponFromHand  = glm::inverse(glm::inverse(handPose) * weapon);
    const glm::mat4 weaponFromWorld = glm::inverse(weapon);
    float           most            = -1.f;
    for (int k = 0; k < hs().skewerDrawnCount; k++)
    {
        const SkewerDrawn& d = hs().skewerDrawn[k];
        if (d.hand != hand || d.ent <= 0 || d.ent >= cl.num_entities)
        {
            continue;
        }
        const entity_t& e = cl_entities[d.ent];
        const glm::vec3 drawn{weaponFromWorld * glm::vec4{e.origin[0], e.origin[1], e.origin[2], 1.f}};
        const glm::vec3 slot{weaponFromHand * glm::vec4{d.pos, 1.f}};
        most = za::fmax(most, glm::distance(drawn, slot) / units::metresToUnits() * 100.f);
    }
    return most;
}

bool drawnInHands(int num)
{
    if (num <= 0)
    {
        return false;
    }
    return heldEntity(0) == num || heldEntity(1) == num ||
           (hs().both.ent == num && cl.stats[protocol::STAT_QVR_CARRYMAIN] == num &&
            cl.stats[protocol::STAT_QVR_CARRYOFF] == num);
}

int heldEntity(int hand)
{
    const Held& hd = hs().holding[hand];
    return hd.drawn && valid(hd.ent, hd.model) ? hd.ent : 0;
}

int heldBox(int hand, glm::vec3& centre, glm::mat3& axes, glm::vec3& half)
{
    const int num   = heldEntity(hand);
    bool      bends = false;
    return num > 0 && placedBox(num, centre, axes, half, bends) && !bends ? num : 0;
}

bool handEmpty(int hand)
{
    using namespace protocol;
    const bool main = hand == 1;
    return cl.stats[main ? STAT_QVR_WEAPON : STAT_QVR_WEAPON2] == 0 && // QC's WID_FIST
           cl.stats[main ? STAT_QVR_CARRYMAIN : STAT_QVR_CARRYOFF] == 0 &&
           !climb::holding(hand); // (a hand on a ledge holds the ledge)
}

bool drawnHand(int hand, glm::vec3& pos, glm::vec3& angles)
{
    if (hand < 0 || hand > 1)
    {
        return false;
    }
    if (hs().both.ent && hs().holding[hand].ent == hs().both.ent && hs().holding[hand].drawn)
    {
        pos = hs().both.drawn[hand].pos;
        carry2h::toAngles(hs().both.drawn[hand].rot, &angles[0], true);
        return true;
    }
    // Moved back with what it holds, pressed against what the other holds (meetFrame), a wall (wallFrame) or the
    // player's body (holdFrame), on top of its own ease (a thing kept as the other hand let go: its slack).
    glm::vec3 back{0.f};
    if (hs().holding[hand].drawn)
    {
        back = hs().meet.offset[hand] + hs().meet.wall[hand] + hs().holding[hand].bodyShift;
        pos += back;
    }
    const HandEase& he = hs().handEase[hand];
    const float     w  = he.since < 0.0 ? 0.f : carryEaseRemaining(cl.time - he.since, he.time);
    if (w == 0.f)
        return back != glm::vec3{0.f};
    pos += he.offset * w;
    carry2h::toAngles(glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, he.turn, w) * carry2h::fromAngles(&angles[0], true),
                      &angles[0],
                      true);
    return true;
}

int heldAlone(int hand, glm::vec3* drawnOffset)
{
    if (hand < 0 || hand > 1)
    {
        return 0;
    }
    const Held& hd = hs().holding[hand];
    if (!hd.drawn || hd.ent == hs().both.ent || !valid(hd.ent, hd.model))
    {
        return 0;
    }
    if (drawnOffset)
    {
        *drawnOffset = hs().meet.offset[hand] + hs().meet.wall[hand] + hd.bodyShift;
    }
    return hd.ent;
}

glm::vec3 drawnPush(int hand)
{
    return (hand == 0 || hand == 1) && !hs().holding[hand].drawn ? hs().meet.offset[hand] : glm::vec3{0.f};
}

void viewPush(int hand, const glm::vec3& push)
{
    if (hand < 0 || hand > 1)
    {
        return;
    }
    Held& hd = hs().holding[hand];
    if (!hd.drawn || hd.ent == hs().both.ent || !valid(hd.ent, hd.model))
    {
        hs().meet.viewPush[hand] = glm::vec3{0.f};
        return;
    }
    hs().meet.viewPush[hand] = push;
    heldPlace(cl_entities[hd.ent], hd.lastPos + push, hd.lastRot); // (again in a frame drawn twice: the same)
}

void followDrawnHands(const hands::State& drawn)
{
    if (!drawn.valid)
    {
        return;
    }
    for (int h = 0; h < 2; h++)
    {
        Held& hd = hs().holding[h];
        if (!hd.baseSet || !hd.drawn || hd.ent == hs().both.ent || !valid(hd.ent, hd.model))
        {
            continue;
        }
        // The hand it was placed on (the frame's start, the game's) to the hand as drawn now: one rigid move of both.
        const glm::mat3 to   = held::axesFromAngles(&drawn.rot[h][0], true);
        const glm::mat3 turn = to * glm::transpose(hd.baseHandAxes);
        hd.lastPos           = drawn.pos[h] + turn * (hd.basePos - hd.baseHandPos);
        hd.lastRot           = turn * hd.baseRot;
        heldPlace(cl_entities[hd.ent], hd.lastPos, hd.lastRot, true); // (from the base each time: a frame drawn twice, the same)
    }
    // The gibs, heads and limbs on a blade in the hand (skewerFrame), the same way: their place in the server's hand put on
    // the hand as drawn now, on the drawn blade (his note 2026-11-10, item 8: they bobbed, lagged and led the axe).
    if (!vr_carry_local.value)
    {
        return;
    }
    for (int k = 0; k < hs().skewerDrawnCount; k++)
    {
        const SkewerDrawn& d = hs().skewerDrawn[k];
        if (d.ent <= 0 || d.ent >= cl.num_entities || !cl_entities[d.ent].model)
        {
            continue;
        }
        const glm::mat3 axes = held::axesFromAngles(&drawn.rot[d.hand][0], true);
        heldPlace(cl_entities[d.ent], drawn.pos[d.hand] + axes * d.pos, axes * d.rot, true);
    }
}

void followHand(int hand, const glm::vec3& pos, const glm::vec3& rot)
{
    if (hand < 0 || hand > 1)
    {
        return;
    }
    Held& hd = hs().holding[hand];
    if (!hd.baseSet || !hd.drawn || hd.ent == hs().both.ent || !valid(hd.ent, hd.model))
    {
        return;
    }
    // (As followDrawnHands: the hand it was placed on to this one, one rigid move.)
    const glm::mat3 turn = held::axesFromAngles(&rot[0], true) * glm::transpose(hd.baseHandAxes);
    hd.lastPos           = pos + turn * (hd.basePos - hd.baseHandPos);
    hd.lastRot           = turn * hd.baseRot;
    heldPlace(cl_entities[hd.ent], hd.lastPos, hd.lastRot, true);
}

bool bothHandsThrow(int hand, double at, bool release, throwing::Estimate& out)
{
    if (hand < 0 || hand > 1)
    {
        return false;
    }
    const int          ent    = hs().carried[hand];
    const bool         inBoth = ent && hs().carried[1 - hand] == ent;
    const BothRelease& other  = hs().bothRelease[1 - hand];
    const double       window = za::fmax(vr_throw_2h_window.value, 0.f);
    const bool afterOther     = release && ent && other.ent == ent && at - other.at >= -0.02 && at - other.at <= window;
    if (!inBoth && !afterOther)
    {
        return false;
    }
    out = throwing::release(3, at, hs().bothCentre);
    if (release)
    {
        hs().bothRelease[hand] = {ent, at};
        if (vr_debug_throw.value)
        {
            Con_Printf("throw both hands (%s let go%s): %.2f m/s (%.2f %.2f %.2f), spin %.1f rad/s (%.2f %.2f %.2f)\n",
                       hand == 1 ? "main" : "off",
                       afterOther ? va(", %.0f ms after the other", (at - other.at) * 1000.0) : "",
                       glm::length(out.vel),
                       out.vel.x,
                       out.vel.y,
                       out.vel.z,
                       glm::length(out.angVel),
                       out.angVel.x,
                       out.angVel.y,
                       out.angVel.z);
        }
    }
    return true;
}

namespace
{
void resetClientState(const SeatCtx& ctx)
{
    HeldSeat& own         = hs(ctx.mutableSeat());
    own.carryCheckGaps[0] = own.carryCheckGaps[1] = 999.f;
    own.carryCheckHandles[0] = own.carryCheckHandles[1] = 999.f;
    reset(own);
    own.loads[0] = own.loads[1] = glm::vec3{0.f};
    own.remoteCount = own.gripEntity[0] = own.gripEntity[1] = 0;
    own.carried[0] = own.carried[1] = 0;
    own.bothCentre                  = glm::vec3{0.f};
    own.playerFrames                = 0;
}
} // namespace

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): what the hands held (taken from the new map's
// state).
// seat-shared: the reset hook (it resets the current seat's)
mem::Reset heldClientStateReset{"held", mem::ResetEvent::ClientState, mem::ResetPhase::State, &resetClientState};
} // namespace

void carryCheck();

// The last vr_carry_check's drawn fist gaps (cm; 999 nothing held), by hand (0 off, 1 main): lastCarryCheckGap.


float lastCarryCheckGap(int h)
{
    return h == 0 || h == 1 ? hs().carryCheckGaps[h] : 999.f;
}

float lastCarryCheckHandle(int h)
{
    return h == 0 || h == 1 ? hs().carryCheckHandles[h] : 999.f;
}

void carryCheck_f()
{
    if (!svstatus::local().active || cls.state != ca_connected)
    {
        Con_Printf("vr_carry_check: needs a local game\n");
        return;
    }
    carryCheck();
}
void carryCheck()
{
    const hands::State& s           = hs().drawnFrom;
    const float         m2u         = units::metresToUnits();
    const auto          turnBetween = [](const glm::mat3& a, const glm::mat3& b)
    {
        const float c = (glm::dot(a[0], b[0]) + glm::dot(a[1], b[1]) + glm::dot(a[2], b[2]) - 1.f) * 0.5f;
        return glm::degrees(za::acos(glm::clamp(c, -1.f, 1.f)));
    };
    float worstApart = 0.f, worstTurn = 0.f, worstGap = -999.f, worstWorld = 0.f;
    int   count            = 0;
    hs().carryCheckGaps[0] = hs().carryCheckGaps[1] = 999.f;
    hs().carryCheckHandles[0] = hs().carryCheckHandles[1] = 999.f;
    for (int h = 1; h >= 0; h--)
    {
        const int ent = cl.stats[h == 1 ? protocol::STAT_QVR_CARRYMAIN : protocol::STAT_QVR_CARRYOFF];

        Physical state;
        if (!valid(ent, nullptr) || !s.valid)
            continue;
        const entity_t& e     = cl_entities[ent];
        const bool      brush = e.model->type == mod_brush;
        if (!localpose::host().carry.physical(CL_SeatIndex(), ent, h, brush, state))
            continue;
        const glm::vec3 drawnPos{e.origin[0], e.origin[1], e.origin[2]};
        const glm::mat3 drawnRot = axesFromAngles(e.angles, brush);
        const glm::vec3 physPos  = state.origin;
        const glm::mat3 physRot  = state.rot;
        const float     world    = glm::distance(drawnPos, physPos) / m2u * 100.f;

        // Its place in the hand: drawn, from the controller; physical, from the server's hand (the move's). They differ
        // by as much as the two hands do (the server's hand is moved with the body: vr_server.cpp rebaseHands).
        const glm::vec3 svHandPos    = state.handPos;
        const glm::vec3 svHandAngles = state.handAngles;
        const glm::mat3 ctrl         = axesFromAngles(&s.rot[h][0], true);
        const glm::mat3 svHand       = axesFromAngles(&svHandAngles[0], true);
        const float     apart        = glm::distance(glm::transpose(ctrl) * (drawnPos - s.pos[h]),
                                                     glm::transpose(svHand) * (physPos - svHandPos)) /
                                       m2u * 100.f;
        const float     turn         = turnBetween(glm::transpose(ctrl) * drawnRot, glm::transpose(svHand) * physRot);
        {
            // As drawn, in the controller's frame (forward, left, up): the same every time for a grenade from the pouch.
            const glm::mat3 r  = glm::transpose(ctrl) * drawnRot;
            const glm::vec3 at = glm::transpose(ctrl) * (drawnPos - s.pos[h]) / m2u * 100.f;
            Con_Printf(
                "carry check: %s hand: drawn in the hand (forward, left, up) at %.2f %.2f %.2f cm, its x %.3f %.3f %.3f, "
                "its z %.3f %.3f %.3f\n",
                h == 1 ? "main" : "off",
                at.x,
                at.y,
                at.z,
                r[0].x,
                r[0].y,
                r[0].z,
                r[2].x,
                r[2].y,
                r[2].z);
        }
        if (state.hasOffset && vr_debug_carry.value)
        {
            const glm::vec3 o    = state.offset;
            const glm::vec3 want = svHandPos + svHand * glm::vec3{o.x, -o.y, o.z};
            const Held&     hd   = hs().holding[h];
            glm::vec3       p{0.f};
            glm::mat3       r{1.f};
            const bool      listen = localpose::host().carry.inHand(CL_SeatIndex(), ent, h, e.model, p, r);
            Con_Printf(
                "carry check: the physical %.2f cm off its hand's place for it (.carry_offset); drawn at %.2f cm from "
                "it in the hand (listen %d, placed %d, %.3f s ago); the player's speed %.2f; drawn %.2f cm off its place from the controller\n",
                glm::distance(want, physPos) / m2u * 100.f,
                glm::distance(hd.pos, glm::vec3{o.x, -o.y, o.z}) / m2u * 100.f,
                listen ? 1 : 0,
                hd.placed ? 1 : 0,
                cl.time - hd.since,
                state.speed,
                glm::distance(drawnPos, s.pos[h] + ctrl * hd.pos) / m2u * 100.f);
            Con_Printf("carry check: the player at z %.2f, the hand at z %.2f\n", state.height, s.pos[h].z);
        }

        // The drawn fist against the drawn prop: moved with it onto the physical one, measured there.
        glm::vec3 pos = s.pos[h], angles = s.rot[h];
        drawnHand(h, pos, angles);
        za::Vector<glm::vec4> spheres;
        fistInWorld(h, pos, angles, spheres);
        const glm::mat3 toPhys = physRot * glm::transpose(drawnRot);
        for (glm::vec4& sp : spheres)
        {
            sp = glm::vec4{physPos + toPhys * (glm::vec3{sp} - drawnPos), sp.w};
        }
        FistContact drawnGap, physGap;
        const bool  haveDrawn = localpose::host().carry.contact(ent, spheres, 64.f * m2u, drawnGap);
        // The server's hand against the physical prop.
        fistInWorld(h, svHandPos, svHandAngles, spheres);
        const bool  havePhys   = localpose::host().carry.contact(ent, spheres, 64.f * m2u, physGap);
        const float gap        = haveDrawn ? drawnGap.gap / m2u * 100.f : 999.f;
        hs().carryCheckGaps[h] = gap;
        if (glm::vec3 a, b; localpose::host().carry.handle(ent, a, b))
        {
            // bayonet7 (his flat note vrtesthall_2026-12-04_10-37-35: a force-grabbed bayonet held off the hand): the drawn
            // handle against the drawn fist's grip channel point (the hand's frame now, and as the server took it with).
            const glm::mat3       handAxes = axesFromAngles(&angles[0], true);
            const grip::HandFrame now      = grip::handFrame(h, h == 0, true);
            grip::HandFrame       took     = now;
            const bool            kept     = localpose::host().carry.takeFrame(ent, took);
            const glm::vec3       p0 = drawnPos + drawnRot * a, p1 = drawnPos + drawnRot * b;
            const auto            off = [&](const glm::vec3& cpLocal)
            {
                const glm::vec3 cp = pos + handAxes * cpLocal;
                const float t = za::clamp(glm::dot(cp - p0, p1 - p0) / za::max(glm::dot(p1 - p0, p1 - p0), 1e-6f), 0.f, 1.f);
                return glm::distance(cp, p0 + (p1 - p0) * t) / m2u * 100.f;
            };
            const float handle        = off(now.channelPoint);
            hs().carryCheckHandles[h] = handle;
            Con_Printf(
                "carry check: %s hand's handle %.2f cm from the drawn grip channel's point (%.2f from the one taken "
                "with%s; the two %.2f cm apart), along it %.2f\n",
                h == 1 ? "main" : "off",
                handle,
                off(took.channelPoint),
                kept ? "" : ", none kept",
                glm::distance(now.channelPoint, took.channelPoint) / m2u * 100.f,
                glm::dot(glm::normalize(p1 - p0), glm::normalize(handAxes * now.channelDir)));
        }
        Con_Printf(
            "carry check: %s hand holds %d (%s%s): in the hand, drawn %.2f cm %.1f deg off the physical; fist gap drawn "
            "%.2f cm, physical %.2f cm; in the world %.2f cm apart (the controller %.2f cm off the server's hand)\n",
            h == 1 ? "main" : "off",
            ent,
            e.model->name,
            hs().both.ent == ent ? ", both hands" : "",
            apart,
            turn,
            gap,
            havePhys ? physGap.gap / m2u * 100.f : 999.f,
            world,
            glm::distance(s.pos[h], svHandPos) / m2u * 100.f);
        worstApart = za::fmax(worstApart, apart);
        worstTurn  = za::fmax(worstTurn, turn);
        worstGap   = za::fmax(worstGap, gap);
        worstWorld = za::fmax(worstWorld, world);
        count++;
    }
    Con_Printf("carry check: %d held; worst in the hand %.2f cm %.1f deg off the physical, fist gap %.2f cm, world %.2f cm\n",
               count,
               worstApart,
               worstTurn,
               count ? worstGap : 0.f,
               worstWorld);
}

void heldReport_f()
{
    // The view last drawn (an eye's, in VR): a point is in it when ahead of the near plane and inside its field.
    glm::vec3 vf, vr, vu;
    hands::angleVectors(geom::vec(r_refdef.viewangles), vf, vr, vu);
    const glm::vec3 eye = geom::vec(r_refdef.vieworg);
    const float tx = za::tan(glm::radians(r_refdef.fov_x * 0.5f)), ty = za::tan(glm::radians(r_refdef.fov_y * 0.5f));
    const auto  inView = [&](const glm::vec3& p)
    {
        const glm::vec3 d     = p - eye;
        const float     depth = glm::dot(d, vf);
        return depth > 4.f && za::fabs(glm::dot(d, vr)) <= depth * tx && za::fabs(glm::dot(d, vu)) <= depth * ty;
    };
    const hands::State& s = hs().drawnFrom;
    for (int h = 0; h < 2; h++)
    {
        const Held& hd         = hs().holding[h];
        const int   carriedEnt = cl.stats[h == 1 ? protocol::STAT_QVR_CARRYMAIN : protocol::STAT_QVR_CARRYOFF];
        const bool  drawn      = hd.drawn && valid(hd.ent, nullptr);
        glm::vec3   blade{0.f};
        int         corners = 0;
        if (drawn && s.valid)
        {
            const entity_t& e   = cl_entities[hd.ent];
            const glm::mat3 rot = axesFromAngles(e.angles, e.model->type == mod_brush);
            blade = glm::transpose(axesFromAngles(&s.rot[h][0], true)) * rot[0]; // (its +x in the hand: forward, left, up)
            glm::vec3 lo, hi;
            if (drawnBox(hd.ent, lo, hi))
            {
                for (int i = 0; i < 8; i++)
                {
                    const glm::vec3 c{(i & 1) ? hi.x : lo.x, (i & 2) ? hi.y : lo.y, (i & 4) ? hi.z : lo.z};
                    corners += inView(geom::vec(e.origin) + rot * c) ? 1 : 0;
                }
            }
        }
        // (flatbayonet) In the view's axes (forward, left, up): where it is drawn from the eye, where the server has it
        // (its last message), its +x.
        const auto inViewAxes = [&](const glm::vec3& d)
        { return glm::vec3{glm::dot(d, vf), -glm::dot(d, vr), glm::dot(d, vu)}; };
        glm::vec3 at{0.f}, net{0.f}, xView{0.f};
        if (drawn)
        {
            const entity_t& e = cl_entities[hd.ent];
            at                = inViewAxes(geom::vec(e.origin) - eye);
            net               = inViewAxes(geom::vec(e.msg_origins[0]) - eye);
            xView             = inViewAxes(axesFromAngles(e.angles, e.model->type == mod_brush)[0]);
        }
        Con_Printf(
            "held_report: %s carried=%d ent=%d drawn=%d model=%s x_in_hand=%.2f %.2f %.2f inview=%d/8 "
            "at_eye=%.1f %.1f %.1f net_at_eye=%.1f %.1f %.1f x_in_view=%.2f %.2f %.2f\n",
            h == 1 ? "main" : "off",
            carriedEnt,
            hd.ent,
            drawn ? 1 : 0,
            drawn ? cl_entities[hd.ent].model->name : "-",
            blade.x,
            blade.y,
            blade.z,
            corners,
            at.x,
            at.y,
            at.z,
            net.x,
            net.y,
            net.z,
            xView.x,
            xView.y,
            xView.z);
    }
}

} // namespace qvr::held

// End of CL_RelinkEntities: the local player's held objects are drawn in the hands drawn this
// frame (and ease back to the server's position when let go).
extern "C" void VR_RelinkHeld(void)
{
    if (!(cl.protocolflags & PRFL_QUAKEVR) || cls.state != ca_connected || cls.demoplayback)
    {
        reset(hs());
        hs().loads[0] = hs().loads[1] = glm::vec3{0.f};
        hs().carried[0] = hs().carried[1] = 0;
        hs().skewerDrawnCount             = 0;
        return;
    }

    QVR_PROFILE("held");
    const hands::State& s      = hands::current();
    const auto&         client = cl;
    const bool playerPlaced = cls.signon == SIGNONS && client.viewentity > 0 &&
                              client.viewentity < client.num_entities && cl_entities[client.viewentity].msgtime > 0.0;
    hs().playerFrames       = playerPlaced ? za::min(hs().playerFrames + 1, handsInWorld) : 0;
    hs().carried[0]         = client.stats[protocol::STAT_QVR_CARRYOFF];
    hs().carried[1]         = client.stats[protocol::STAT_QVR_CARRYMAIN];
    const int bothEnt       = hs().carried[1] && hs().carried[1] == hs().carried[0] ? hs().carried[1] : 0;
    if (!vr_carry_local.value)
    {
        reset(hs());
    }
    else
    {
        if (hs().both.ent && hs().both.ent != bothEnt)
        {
            leaveBoth();
        }
        for (int h = 0; h < 2; h++)
        {
            holdFrame(h, s, bothEnt);
        }
        meetFrame(s);
        wallFrame(s);
        bothFrame(s, bothEnt, client.time);
        for (Easing& ea : hs().easing)
        {
            easeFrame(ea);
        }
        for (Held& hd : hs().holding)
        {
            hd.baseSet = hd.drawn && hd.ent != hs().both.ent;
            hd.basePos = hd.lastPos;
            hd.baseRot = hd.lastRot;
        }
        trace(s);
        hs().drawnFrom = s;
    }
    skewerFrame(s); // (with vr_carry_local 0 only noted, for vr_embed_probe_skew)

    // Held in both hands: its centre (as drawn: in the hands this frame, or where the server has it) from the middle
    // of the hands, for a two-handed throw.
    if (bothEnt && s.valid && valid(bothEnt, nullptr))
    {
        hs().bothCentre = (held::drawnCentre(bothEnt) - (s.pos[0] + s.pos[1]) * 0.5f) / units::metresToUnits();
    }
}

namespace qvr::held
{

glm::vec3 skewerLoad(int hand)
{
    return hs().loads[hand];
}
int remoteSkewerGrip(int hand, glm::vec3& local)
{
    local = hs().gripLocal[hand];
    return hs().gripEntity[hand];
}

// A guest closing the other hand on a skewered item should not first grab the sword underneath.
// Predict priority against the item's box at the current blade pose. The server still tests the
// actual surface against the fist before granting the hold. Once held, keep priority through motion.
bool remoteSkewerInReach(const hands::State& s, int hand)
{
    const auto& own = hs();
    if (own.gripEntity[hand])
        return true;
    for (int i = 0; i < own.remoteCount; ++i)
    {
        const auto& d = own.remoteSkewers[i];
        glm::vec3   lo, hi;
        if (d.hand == hand || !valid(d.ent, nullptr) || !drawnBox(d.ent, lo, hi))
            continue;
        const auto  blade   = axesFromAngles(&s.rot[d.hand][0], true);
        const auto  inverse = glm::transpose(blade * d.rot);
        const auto  at      = inverse * (s.pos[hand] - s.pos[d.hand] - blade * d.pos);
        const auto  rot     = inverse * axesFromAngles(&s.rot[hand][0], true);
        const auto& spheres = fist(hand);
        if (spheres.empty() && glm::distance(at, glm::clamp(at, lo, hi)) <= 2.f)
            return true;
        const float bias = vr_carry_grab_bias.value * 0.01f * units::metresToUnits();
        for (const auto& sphere : spheres)
        {
            const auto p = at + rot * glm::vec3{sphere};
            if (glm::distance(p, glm::clamp(p, lo, hi)) <= sphere.w + bias)
                return true;
        }
    }
    return false;
}

void parseSkewerLoad()
{
    const int mask = MSG_ReadByte();
    if (mask < 1 || mask > 3)
    {
        msg_badread = true;
        return;
    }
    for (int h = 0; h < 2; ++h)
    {
        if (!(mask & (1 << h)))
            continue;
        glm::vec3 load;
        for (int k = 0; k < 3; ++k)
            load[k] = static_cast<float>(MSG_ReadShort()) / loadScale;
        if (!msg_badread && load.x > 0.f && load.y >= 0.f && load.z >= 0.f)
            hs().loads[h] = load;
    }
    const int count = MSG_ReadByte();
    if (count < 0 || count > skewerDrawnMost - hs().remoteCount)
    {
        msg_badread = true;
        return;
    }
    const auto vector = [](float scale)
    {
        glm::vec3 v;
        for (int i = 0; i < 3; ++i)
            v[i] = static_cast<float>(MSG_ReadShort()) / scale;
        return v;
    };
    for (int i = 0; i < count; ++i)
    {
        SkewerDrawn d;
        d.ent              = MSG_ReadShort() & 65535;
        const int flags    = MSG_ReadByte();
        d.hand             = flags & 1;
        d.pos              = vector(placeScale);
        const auto forward = vector(axisScale);
        const auto left    = vector(axisScale);
        const auto up      = glm::cross(forward, left);
        if (msg_badread || flags < 0 || flags > 5 || !d.ent || d.ent >= cl_max_edicts || glm::length(up) < 0.5f)
        {
            msg_badread = true;
            return;
        }
        d.rot = glm::mat3{glm::normalize(forward), glm::normalize(glm::cross(up, forward)), glm::normalize(up)};
        if (flags >= 2)
        {
            const int grip        = (flags >> 1) - 1;
            hs().gripLocal[grip]  = vector(placeScale);
            hs().gripEntity[grip] = d.ent;
        }
        hs().remoteSkewers[hs().remoteCount++] = d;
    }
}

void parsePlaces(const SeatCtx& ctx)
{
    hs().remoteCount = hs().gripEntity[0] = hs().gripEntity[1] = 0;
    const int mask                                             = MSG_ReadByte();
    for (int h = 0; h < 2; h++)
    {
        NetPlace& p = hs().netPlaces[h];

        hs().loads[h] = glm::vec3{0.f};
        if (mask < 0 || !(mask & (1 << h)))
        {
            p = NetPlace{};
            continue;
        }
        const int ent = MSG_ReadShort();
        glm::vec3 v[3];
        for (glm::vec3& c : v)
        {
            for (int i = 0; i < 3; i++)
            {
                c[i] = static_cast<float>(MSG_ReadShort());
            }
        }
        const glm::vec3 f = v[1] / axisScale;
        const glm::vec3 l = v[2] / axisScale - f * glm::dot(f, v[2] / axisScale) / za::max(glm::dot(f, f), 1e-6f);
        if (msg_badread || ent <= 0 || ent >= cl_max_edicts || glm::length(f) < 0.5f || glm::length(l) < 0.5f)
        {
            p = NetPlace{}; // (a corrupt or hostile one: none, its place taken as before)
            continue;
        }
        const glm::vec3 fn = glm::normalize(f);
        const glm::vec3 ln = glm::normalize(l);
        p.ent              = ent;
        p.pos              = v[0] / placeScale;
        p.rot              = glm::mat3{fn, ln, glm::cross(fn, ln)};
    }
    for (int h = 0; h < 2; ++h)
    {
        if (!(mask & (4 << h)))
            continue;
        box3d::RagdollHold g;
        g.num           = MSG_ReadShort();
        const int flags = MSG_ReadByte();
        g.part          = flags & 31;
        g.kept          = (flags & 32) != 0;
        g.tug           = (flags & 64) != 0;
        for (int i = 0; i < 3; ++i)
            g.at[i] = static_cast<float>(MSG_ReadShort()) / placeScale;
        g.turn = netquat::unpack(static_cast<za::U32>(MSG_ReadLong()));
        if (g.tug)
        {
            g.stretch = static_cast<float>(MSG_ReadShort()) / 1024.f;
            for (int i = 0; i < 3; ++i)
                g.target[i] = static_cast<float>(MSG_ReadLong()) / 8.f;
        }
        if (!msg_badread && g.num > 0 && g.num < cl_max_edicts && g.part < ragdoll::maxBones)
            netrag::setGrip(ctx, h, g);
    }
}

} // namespace qvr::held
