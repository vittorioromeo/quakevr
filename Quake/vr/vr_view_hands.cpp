#include "vr_pose_hosts.hpp"
#include "vr_seat_ctx.hpp"
// vr_view_hands.cpp -- the hands' set-up: fingers and grasps, pushing against walls and props, the rigged hand
// (setupRigHand), ground and free spots, limb holds, setupHand and drawHand.
// Split from vr_view.cpp (a pure move); what they share is in vr_view_internal.hpp.

#include "vr_svstatus.hpp"
#include "vr_hand_observations.hpp"
#include "vr_netragdoll.hpp"
#include "vr_seat_observations.hpp"
#include <stdio.h>
#include "q_types.h"
#include "vr_hand.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "q_limits.h"
#include "q_items.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Algorithm/Copy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Fmin.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_backend.hpp"
#include "vr_body.hpp"
#include "vr_box3d.hpp"
#include "vr_carry2h.hpp"
#include "vr_climb.hpp"
#include "vr_climbrope.hpp"
#include "vr_fatigue.hpp"
#include "vr_flashlight.hpp"
#include "vr_lighter.hpp"
#include "vr_lighter_pose.hpp"
#include "vr_foegrab.hpp"
#include "vr_gadget.hpp"
#include "vr_geom_closest.hpp"
#include "vr_grasp.hpp"
#include "vr_grip.hpp"
#include "vr_gripfit.hpp"
#include "vr_gripfit_points.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "vr_handrig.hpp"
#include "vr_handslide.hpp"
#include "vr_hands.hpp"
#include "vr_held.hpp"
#include "vr_lines.hpp"
#include "vr_mem.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_move.hpp"
#include "vr_panel.hpp"
#include "vr_posing.hpp"
#include "vr_profile.hpp"
#include "vr_props.hpp"
#include "vr_protocol.hpp"
#include "vr_ragdoll.hpp"
#include "vr_render.hpp"
#include "vr_revspin.hpp"
#include "vr_trace_client.hpp"
#include "vr_twohand.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weaponfx.hpp"
#include "vr_weapons.hpp"
#include "vr_view_internal.hpp"
#include "vr_tunable_type.hpp"
#include "vr_seat.hpp"
#include "vr_avatar.hpp"
#include "vr_axestick.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatpress.hpp"
#include "vr_flatprocreload.hpp"
#include "vr_flatsight.hpp"
#include "vr_testkit.hpp"
#include "vr_cvars.hpp"
#include "tunables/vr_tunables_embed.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_misc_c.hpp"
#include "tunables/vr_tunables_misc_f.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "tunables/vr_tunables_ragdoll.hpp"
#include "tunables/vr_tunables_revolver.hpp"
#include "tunables/vr_tunables_rope.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_host.h"

namespace view_detail
{
namespace
{
// ----------------------------------------------------------------------------
// Hands

[[nodiscard]] glm::vec3 fingerOffset(int finger, int hand)
{
    glm::vec3 result = fingerRoot(hand);
    result += glm::vec3{vr_fingers_x.value, vr_fingers_y.value, vr_fingers_z.value};

    // On a held weapon, its thumb placement (fgr_thumb_x/y/z; round 21: the fingers wrap the grip on their own).
    const int  slot    = weapons::heldSlot(hand);
    const bool holding = slot >= 0 && slot != weapons::fistSlot() && !twohand::helping(hand);
    // On the held torch, its grip's (vr_flashlight_low_thumb_*, _high_thumb_*).
    flashlight::Fingers torch;
    const bool          torchHeld = !holding && (lighterpose::fingers(hand, torch) || flashlight::fingers(hand, torch));

    switch (finger)
    {
        case FingerThumb:
            return result + glm::vec3{vr_finger_thumb_x.value, vr_finger_thumb_y.value, vr_finger_thumb_z.value} +
                   (holding     ? weapons::vec(slot, Key::FingerThumbX, Key::FingerThumbY, Key::FingerThumbZ)
                    : torchHeld ? torch.thumb
                                : glm::vec3{0.f});
        case FingerIndex:
            return result + glm::vec3{vr_finger_index_x.value, vr_finger_index_y.value, vr_finger_index_z.value};
        case FingerMiddle:
            return result + glm::vec3{vr_finger_middle_x.value, vr_finger_middle_y.value, vr_finger_middle_z.value};
        case FingerRing:
            return result + glm::vec3{vr_finger_ring_x.value, vr_finger_ring_y.value, vr_finger_ring_z.value};
        default:
            return result + glm::vec3{vr_finger_pinky_x.value, vr_finger_pinky_y.value, vr_finger_pinky_z.value};
    }
}
} // namespace

// Health band for body blood effects.
[[nodiscard]] int damageLevel()
{
    if (!vr_body_state.value)
    {
        return 0;
    }
    const int health = cl.stats[STAT_HEALTH];
    return health > 75 ? 0 : health > 50 ? 1 : health > 25 ? 2 : 3;
}

// What `held`'s fingers wrap: its own shape, else its entity's model's pose (`frame`, or its own if < 0).
[[nodiscard]] const grasp::Shape* heldShape(const Held& held, int frame)
{
    return held.shape ? held.shape : grasp::shapeOf(*held.ent, frame);
}

// Where `held`'s shape is drawn: its shape's coordinates to the world.
[[nodiscard]] glm::mat4 heldToWorld(const Held& held)
{
    return held.shape ? held.toWorld : grasp::shapeToWorld(*held.ent, held.mirrored);
}

// The weapon's (Key::FingerManual, FingerCurl*) or a hotspot's fingers set by hand, into `held`.
void setManualFingers(Held& held, bool manual, const float curl[handrig::FingerCount], float thumbAcross)
{
    held.manual = manual;
    for (int f = 0; f < handrig::FingerCount; f++)
    {
        held.manualCurl[f] = CLAMP(0.f, curl[f], 1.f);
    }
    held.manualThumbAcross = CLAMP(0.f, thumbAcross, 1.f);
}

// Weapon slot `slot`'s grip overlap and fingers (Key::GripOverlap, FingerManual, FingerCurl*, FingerThumbAcross), into
// `held` (the gun in the hand, set or drawn).
void weaponFingers(Held& held, int slot)
{
    held.overlap = CLAMP(0.f, weapons::value(slot, Key::GripOverlap), 1.f) * weapons::maxOverlapCm;
    const float curl[handrig::FingerCount] = {weapons::value(slot, Key::FingerCurlThumb),
                                              weapons::value(slot, Key::FingerCurlIndex),
                                              weapons::value(slot, Key::FingerCurlMiddle),
                                              weapons::value(slot, Key::FingerCurlRing),
                                              weapons::value(slot, Key::FingerCurlPinky)};
    setManualFingers(held, weapons::value(slot, Key::FingerManual) >= 0.5f, curl, weapons::value(slot, Key::FingerThumbAcross));
}

namespace
{
// Held reversed, blade down (`flip` of the way: gripFlip): the thumb over the pommel, laid along the top of the fist
// (its Reverse Grip's Thumb; its curl's tweak: fingerBias), past half the flip.
void reverseGripFingers(Held& held, int slot, float flip)
{
    if (flip >= 0.5f && weapons::value(slot, Key::RevThumbTop) >= 0.5f)
    {
        held.thumbTop = true;
    }
}

constexpr int rigFinger[handrig::FingerCount] = {FingerThumb, FingerIndex, FingerMiddle, FingerRing, FingerPinky};
} // namespace

[[nodiscard]] glm::vec3 vec3Of(const float* v)
{
    return {v[0], v[1], v[2]};
}

namespace
{
// A finger offset (fingerOffset's hand units, y to the hand's right) in model space, at the offsets' scale.
[[nodiscard]] glm::vec3 offsetInModel(const glm::vec3& v)
{
    return glm::vec3{v.x, -v.y, v.z} * weapons::offsetScale();
}
} // namespace

// A finger's curl as drawn without a grasp: the controller's (whole frames or between them: the joints turn smoothly),
// with a held weapon's finger tweak.
[[nodiscard]] float rigCurl(int hand, int finger)
{
    return CLAMP(0.f, fingerFrames()[hand][finger] + 5.f * fingerBias()[hand][finger], 5.f);
}
namespace
{
// Whether `g` was solved for `held` where it is in the hand now: turned no more than `degrees`, moved no more than
// `units` (hand units) from it, the fingers where they were. By default, vr_hand_fit_resolve's (cm, and twice as many
// degrees; `rigUnit` world units a hand unit).
[[nodiscard]] bool withinResolve(const glm::mat4& at,
                                 const glm::vec3 (&shift)[handrig::FingerCount],
                                 const glm::mat4&     inRig,
                                 const handrig::Pose& pose,
                                 float                rigUnit)
{
    const float cm      = za::fmax(vr_hand_fit_resolve.value, 0.f);
    const float degrees = 2.f * cm;
    const float units   = rigUnit > 0.f ? cm * 0.01f * units::metresToUnits() / rigUnit : 0.f;
    if (glm::distance(glm::vec3{inRig[3]}, glm::vec3{at[3]}) > units)
    {
        return false;
    }
    const float cosine = za::cos(glm::radians(degrees));
    for (int c = 0; c < 3; c++)
    {
        const glm::vec3 a{inRig[c]}, b{at[c]};
        if (glm::dot(a, b) < cosine * glm::length(a) * glm::length(b))
        {
            return false;
        }
    }
    for (int f = 0; f < handrig::FingerCount; f++)
    {
        if (glm::distance(pose.shift[f], shift[f]) > 0.01f)
        {
            return false;
        }
    }
    return true;
}

[[nodiscard]] bool sameGrasp(const Grasp&         g,
                             const qmodel_t*      model,
                             int                  frame,
                             const glm::mat4&     inRig,
                             const handrig::Pose& pose,
                             float                rigUnit)
{
    return g.valid && g.model == model && g.frame == frame && withinResolve(g.inRig, g.shift, inRig, pose, rigUnit);
}

[[nodiscard]] bool differentSettings(const grasp::Settings& a, const grasp::Settings& b)
{
    return a.palmLimit != b.palmLimit || a.palmTurnLimit != b.palmTurnLimit || a.overlap != b.overlap ||
           a.thenar != b.thenar || a.thumbTop != b.thumbTop || a.thumbOutside != b.thumbOutside ||
           a.thumbSink != b.thumbSink || a.thumbWide != b.thumbWide || a.thumbAround != b.thumbAround ||
           a.thumbAlong != b.thumbAlong || a.thumbHandle != b.thumbHandle || a.searchPlace != b.searchPlace ||
           a.laid != b.laid || a.fixedPalm != b.fixedPalm || a.palmMove != b.palmMove || a.palmTurnMove != b.palmTurnMove;
}

// reloadstudio3: a grip `g` found afresh at rest for a prop held where `inRig` is (Grasp::restGrips), or null.
[[nodiscard]] const Grasp::RestGrip* restGripFor(
    const Grasp&           g,
    const qmodel_t*        model,
    int                    frame,
    const glm::mat4&       inRig,
    const handrig::Pose&   pose,
    const grasp::Settings& settings,
    float                  rigUnit)
{
    for (int i = 0; i < g.restGripsUsed; i++)
    {
        const Grasp::RestGrip& r = g.restGrips[i];
        if (r.model == model && r.frame == frame && !differentSettings(r.settings, settings) &&
            withinResolve(r.inRig, r.shift, inRig, pose, rigUnit))
        {
            return &r;
        }
    }
    return nullptr;
}
} // namespace

// A rig point as drawn, moved and turned by the palm's fit, in the rig's space before them.
[[nodiscard]] glm::vec3 drawnInRig(const RigHand& rh, const glm::vec3& p)
{
    const glm::vec3 c = grasp::palmCentre();
    return c + rh.palm + glm::mat3_cast(rh.turn) * (p - c);
}

namespace
{
// seat-shared: a debug readout (one at a time) (vr_debug_grasp_trace's counts and file)
int graspSolves[2]{}; // solves, per hand (vr_debug_grasp_trace)
// seat-shared: a debug readout (one at a time) (vr_debug_grasp_trace's counts and file)
int brushSolves[2]{}; // brushing the other hand's weapon: solves, per hand

void printGrasp(int hand, const Grasp& g, float rigUnit)
{
    Con_Printf(
        "grasp (%.2f s): %s hand, %s: %d triangles within reach; the palm moved %.2f cm (%.1f %.1f %.1f), the thumb "
        "turned %.0f (choice %d), the palm %.0f; %.1f us%s; held at (%.3f %.3f %.3f) in the hand\n",
        vr_gametime,
        hand == HAND_MAIN ? "main" : "off",
        g.model ? g.model->name : "-",
        g.solution.triangles,
        glm::length(g.solution.palm) * rigUnit / units::metresToUnits() * 100.f,
        g.solution.palm.x,
        g.solution.palm.y,
        g.solution.palm.z,
        glm::degrees(glm::angle(g.solution.thumbTurn)),
        g.solution.thumbChoice,
        glm::degrees(glm::angle(g.solution.palmTurn)),
        g.solution.seconds * 1e6,
        g.rested ? ", afresh at rest" : "",
        g.inRig[3][0],
        g.inRig[3][1],
        g.inRig[3][2]);
    if (vr_debug_grasp.value >= 2.f)
    {
        constexpr const char* names[handrig::FingerCount] = {"thumb", "index", "middle", "ring", "pinky"};
        for (int f = 0; f < handrig::FingerCount; f++)
        {
            const grasp::FingerStop& st = g.solution.finger[f];
            Con_Printf("  %-6s %s stops %.3f %.3f %.3f\n",
                       names[f],
                       st.startsInside ? "inside"
                       : st.fromClosed ? "met (from closed)"
                       : st.met        ? "met"
                                       : "free",
                       st.stop[0],
                       st.stop[1],
                       st.stop[2]);
        }
    }
}
} // namespace

// The solve's settings for what `held` is: the palm's move (vr_hand_fit_palm or _weapon, cm) and turn, the overlap
// (cm), in hand units (`rigUnit` world units each).
[[nodiscard]] grasp::Settings graspSettings(const Held& held, float rigUnit)
{
    const float     toRig = rigUnit > 0.f ? 0.01f * units::metresToUnits() / rigUnit : 0.f;
    grasp::Settings s;
    s.palmLimit = za::fmax(held.weapon ? vr_hand_fit_palm_weapon.value : vr_hand_fit_palm.value, 0.f) * toRig;
    if (held.palmMost >= 0.f)
    {
        s.palmLimit = za::fmin(s.palmLimit, held.palmMost * toRig);
    }
    s.palmTurnLimit = za::fmax(vr_hand_fit_palm_turn.value, 0.f);
    // Round 21, third pass: a hand on a weapon (its own, or a hotspot of the other hand's) has its palm's place
    // searched near where the weapon's placement or the hotspot puts it (within vr_hand_fit_palm_weapon: along the grip
    // and the fingers, flush on it) for where the fingers hold best, never turned. The turn (up to 20 degrees towards
    // the surface the palm's normal met first) took the super nailgun's frame or its handle by a hair's difference in
    // the weapon's place at the grab: two grips, by turns. (Solved afresh once the weapon rests in the hand,
    // updateGrasp: the same grip however it was taken.) A cup keeps the fit it had (flush on the other hand and the
    // weapon, turned towards them): its place in the hand is worked out from the settings now (Held::canonical), so it
    // is the same every time, and a config's cups moved to the new definition look as they did.
    if (held.weapon && !held.cup)
    {
        s.palmTurnLimit = 0.f;
        s.searchPlace   = true;
    }
    s.overlap      = za::fmax(held.overlap >= 0.f ? held.overlap : vr_hand_fit_overlap.value, 0.f) * toRig;
    s.thenar       = !held.weapon;
    s.thumbTop     = held.thumbTop;
    s.thumbAround  = held.thumbAround;
    s.thumbAlong   = held.thumbAlong;
    s.thumbHandle  = held.byHandle;
    s.thumbOutside = held.inPalm && vr_hand_fit_thumb_outside.value > 0.f;
    s.thumbSink    = s.thumbOutside ? vr_hand_fit_thumb_outside.value * toRig : 0.f;
    s.thumbWide    = s.thumbOutside && vr_hand_fit_thumb_wide.value > 0.f;
    return s;
}

namespace
{
// A finger entirely inside a solid can look clear to the unsigned distance
// used for curling. Also check that at least two fingers can actually reach it.
// Check when the pose first settles inside the resolve tolerance and at rest before caching.
void seatFingers(const handrig::Pose&   pose,
                 const grasp::Shape&    shape,
                 const glm::mat4&       inRig,
                 const grasp::Settings& settings,
                 float                  cm,
                 grasp::Solution&       solution)
{
    const auto                 centre = grasp::palmCentre();
    const grasp::DistanceQuery query{shape, inRig};
    const auto                 penalty = [&](const grasp::Solution& s, bool* inside = nullptr)
    {
        auto posed       = pose;
        posed.metacarpal = s.thumbTurn;
        int   contacts   = 0;
        bool  opposed    = false;
        float cost       = 0.f;
        for (int f = handrig::Thumb; f < handrig::FingerCount; ++f)
        {
            glm::vec3 joints[4];
            float     curl[handrig::jointsPerFinger];
            grasp::curls(s.finger[f], 3.f, 1.f, curl);
            grasp::fingerPoints(posed, f, curl, joints);
            float nearest = 5.f;
            for (int j = 0; j < 3; ++j)
            {
                const auto p = centre + s.palm + s.palmTurn * ((joints[j] + joints[j + 1]) * 0.5f - centre);
                glm::vec3  at, n;
                float      d;
                if (query.sample(p, 4.f * cm, d, at, n))
                    nearest = za::min(nearest, d / cm);
            }
            if (f == handrig::Thumb)
                opposed = nearest < 1.65f;
            if (inside && nearest < 0.f && f != handrig::Thumb)
                *inside = true;
            if (nearest < (f == handrig::Thumb ? -0.5f : 0.1f))
                cost += (f == handrig::Thumb ? 1.f : 3.f) * (1.f - nearest);
            if (f != handrig::Thumb && s.finger[f].met && !s.finger[f].startsInside && nearest < 1.65f)
                ++contacts;
        }
        if (!opposed)
        {
            glm::vec3 at, n;
            float     d;
            if (!query.sample(centre + s.palm, 2.5f * cm, d, at, n))
                cost += 4.f;
        }
        return cost + 4.f * za::max(0, (opposed ? 2 : 3) - contacts);
    };
    bool  inside = false;
    float best   = penalty(solution, &inside);
    if (!best)
        return;
    auto retry           = settings;
    retry.fixedPalm      = true;
    const auto  original = solution;
    const float step     = inside ? -2.f : 1.f;
    for (const auto& shift : {glm::vec3{0.f, step, 0.f},
                              glm::vec3{0.f, inside ? -3.5f : 2.5f, 0.f},
                              glm::vec3{0.f, inside ? 1.f : -2.f, 0.f},
                              glm::vec3{2.f, -2.f, 0.f}})
    {
        retry.palmTurnMove = original.palmTurn;
        retry.palmMove     = original.palm + original.palmTurn * (shift * cm);
        retry.palmMove *= za::min(1.f, retry.palmLimit / za::max(1e-5f, glm::length(retry.palmMove)));
        if (glm::distance(retry.palmMove, original.palm) < 0.2f * cm)
            continue;
        grasp::Solution next;
        grasp::solve(pose, shape, inRig, retry, nullptr, next);
        const float cost = penalty(next);
        if (cost < best)
        {
            best     = cost;
            solution = next;
            if (!best)
                break;
        }
    }
}

// The hand's grasp of `held` (vr_grasp.cpp): solved on the spot, in the frame it is needed, when what it holds, its
// place in the hand (beyond vr_hand_fit_resolve) or the settings changed; else the last one stands. Tens of
// microseconds: no thread, the same inputs the same pose.
void updateGrasp(int hand, const Held& held, const glm::mat4& rigMatrix, float rigUnit)
{
    RigHand& rh = rigHands()[hand];
    Grasp&   g  = rh.grasp;
    if (g.rig != handrig::generation()) // the hand was edited (vr_hand_reload): solved afresh
    {
        g.valid         = false;
        g.rig           = handrig::generation();
        g.restGripsUsed = 0;
    }
    if (!held.ent || !held.ent->model || !vr_hand_fit.value)
    {
        g.valid = false;
        return;
    }
    const int           frame = held.frame >= 0 ? held.frame : held.ent->frame;
    const grasp::Shape* shape = heldShape(held, frame);
    if (!shape)
    {
        g.valid = false;
        return;
    }
    // (a jointed limb: the fingers closed on it as it lay, and went on so with its next part swung into them)
    const int       shapeFrame = grasp::shapeFrame(*held.ent, frame);
    const glm::mat4 inRig      = held.canonical ? held.canonicalInRig : glm::inverse(rigMatrix) * heldToWorld(held);
    // Whether two places in the hand are the same, to a hundredth of a hand unit and a tenth of a degree; whether it
    // rests (where it was last frame).
    const auto samePlace = [](const glm::mat4& p, const glm::mat4& q)
    {
        if (glm::distance(glm::vec3{p[3]}, glm::vec3{q[3]}) >= 0.01f)
        {
            return false;
        }
        for (int c = 0; c < 3; c++)
        {
            const glm::vec3 a{p[c]}, b{q[c]};
            if (glm::dot(a, b) < za::cos(glm::radians(0.1f)) * glm::length(a) * glm::length(b))
            {
                return false;
            }
        }
        return true;
    };
    const bool steady = samePlace(inRig, rh.inRig);
    rh.inRig          = inRig;
    rh.solveRig       = rigMatrix;
    rh.rigUnit        = rigUnit;

    // Cupping the other hand (a two-handed pistol grip): that hand is in the way too, as drawn (its fingers move with
    // its trigger and grip: solved again when they, or it, move).
    const RigHand& otherHand = rigHands()[1 - hand];
    const bool     cup       = held.cup && otherHand.drawn;
    float          other[handrig::FingerCount * handrig::jointsPerFinger]{};
    glm::mat4      otherInRig{1.f};
    bool           otherMoved = false;
    if (cup)
    {
        otherInRig   = glm::inverse(rigMatrix) * otherHand.rigToWorld;
        float change = 0.f;
        for (int f = 0; f < handrig::FingerCount; f++)
        {
            for (int j = 0; j < handrig::jointsPerFinger; j++)
            {
                other[f * handrig::jointsPerFinger + j] = otherHand.pose.curl[f][j];
                change += za::fabs(other[f * handrig::jointsPerFinger + j] - g.other[f * handrig::jointsPerFinger + j]);
            }
        }
        otherMoved = change > 0.1f || glm::distance(glm::vec3{otherInRig[3]}, glm::vec3{g.otherInRig[3]}) > 0.1f;
    }

    // The settings changed: solved again.
    grasp::Settings settings = graspSettings(held, rigUnit);
    // A thing laid on the palm as it was taken (the server's: gripfit::seat) stays there: only the fingers close. The
    // palm moved or turned again took it off by a centimetre or more (ROUND29 "gripmodel").
    if (const int ent = held::heldEntity(hand); ent != rh.laidEnt)
    {
        // (a hand that joins the one already on it: the server lays the thing on the first hand's palm only)
        rh.laidEnt    = ent;
        rh.laidJoined = ent > 0 && held::heldEntity(1 - hand) == ent;
    }
    if (!held.weapon && !held.cup && !held.manual && !held.canonical && rigUnit > 0.f && rh.laidEnt > 0 && !rh.laidJoined)
    {
        const qmodel_t* bent = grasp::bentModel(*held.ent); // (a jointed limb: laid as it was taken, however the rest swings)
        const qmodel_t* own = bent ? bent : held.ent->model;
        if (rh.laidModel != own || rh.laidFrame != frame || !samePlace(inRig, rh.laidInRig))
        {
            rh.laidModel = own;
            rh.laidFrame = frame;
            rh.laidInRig = inRig;
            rh.laid      = gripfit::palmLaid(*shape, inRig, 0.01f * units::metresToUnits() / rigUnit);
        }
        if (rh.laid)
        {
            settings.laid          = true;
            settings.palmLimit     = 0.f;
            settings.palmTurnLimit = 0.f;
        }
    }
    if (held.canonical && held.offset)
    {
        // The palm fitted without the tuning offset (solved again when that place or the settings change), kept as the
        // offset moves the hand.
        const bool fitSame = rh.fitValid && rh.fitModel == held.ent->model && rh.fitInRig == held.fitInRig &&
                             rh.fitSettings.palmLimit == settings.palmLimit &&
                             rh.fitSettings.palmTurnLimit == settings.palmTurnLimit &&
                             rh.fitSettings.overlap == settings.overlap &&
                             rh.fitSettings.searchPlace == settings.searchPlace && rh.fitSettings.thenar == settings.thenar &&
                             rh.fitSettings.thumbOutside == settings.thumbOutside &&
                             rh.fitSettings.thumbSink == settings.thumbSink &&
                             rh.fitSettings.thumbWide == settings.thumbWide &&
                             rh.fitSettings.thumbAround == settings.thumbAround &&
                             rh.fitSettings.thumbAlong == settings.thumbAlong &&
                             rh.fitSettings.thumbHandle == settings.thumbHandle;
        if (!fitSame)
        {
            QVR_PROFILE("grasp solve");
            grasp::Solution fit;
            grasp::solve(rh.pose, *shape, held.fitInRig, settings, nullptr, fit);
            rh.fitValid    = true;
            rh.fitModel    = held.ent->model;
            rh.fitInRig    = held.fitInRig;
            rh.fitSettings = settings;
            rh.fitPalm     = fit.palm;
            rh.fitTurn     = fit.palmTurn;
        }
        settings.fixedPalm    = true;
        settings.palmMove     = rh.fitPalm;
        settings.palmTurnMove = rh.fitTurn;
    }
    const bool settingsChanged = differentSettings(settings, g.settings);
    bool       fresh           = false;
    if (!settingsChanged && !otherMoved && sameGrasp(g, held.ent->model, shapeFrame, inRig, rh.pose, rigUnit))
    {
        // Resting in the hand somewhere it wasn't solved afresh at (it moved in the hand, as a hand takes a grip, and
        // the solves then started from the one before): solved once more, afresh (round 21, third pass). A warm solve
        // keeps what it can of the one before, so where it rests after depended on how it came there (a foregrip
        // taken ten times: the palm 1.3 units apart); afresh, it is the same grip however it was taken.
        // Joining a second hand can leave a long tail of sub-millimetre
        // motion. Resolve the contact once as soon as the grip is within
        // tolerance, then again at its final resting place.
        if ((!steady && (g.rested || held.weapon || held.manual || held.canonical || !held::heldEntity(hand))) ||
            (g.rested && samePlace(inRig, g.restInRig)))
        {
            return;
        }
        fresh = true;
    }

    QVR_PROFILE("grasp solve");
    const bool      same = !fresh && g.valid && g.model == held.ent->model && g.frame == shapeFrame;
    grasp::Solution solution;
    if (cup)
    {
        grasp::Shape&                otherShape = scratch.otherHand;
        za::Vector<grasp::Triangle>& tris       = scratch.otherHandTris;
        tris.clear();
        const auto at = [&](const glm::vec3& p)
        { return glm::vec3{otherInRig * glm::vec4{drawnInRig(otherHand, p), 1.f}}; };
        za::Vector<glm::vec3>& posed = scratch.otherHandVerts;
        handrig::vertices(otherHand.posed, posed);
        for (const auto& tri : handrig::rig().triangles)
        {
            tris.pushBack({{at(posed[tri[0]]), at(posed[tri[1]]), at(posed[tri[2]])}});
        }
        grasp::makeShape(tris, otherShape);
        const float toRig = rigUnit > 0.f ? 0.01f * units::metresToUnits() / rigUnit : 0.f;
        grasp::solve(rh.pose,
                     *shape,
                     inRig,
                     settings,
                     same ? &g.solution : nullptr,
                     solution,
                     &otherShape,
                     glm::mat4{1.f},
                     za::fmax(vr_hand_fit_overlap_hands.value, 0.f) * toRig);
    }
    else if (const Grasp::RestGrip* r = fresh && !held.weapon
                                            ? restGripFor(g, held.ent->model, shapeFrame, inRig, rh.pose, settings, rigUnit)
                                            : nullptr)
    {
        solution = r->solution; // (the grip found resting here before: the same grip however it came here)
    }
    else
    {
        grasp::solve(rh.pose, *shape, inRig, settings, same ? &g.solution : nullptr, solution);
        if (!same && (steady || fresh) && !held.weapon && !held.canonical && !held.manual && settings.palmLimit > 0.f &&
            rigUnit > 0.f && held::heldEntity(hand) > 0)
        {
#ifndef QVR_NO_TESTS
            const auto begin = za::Clock::nowNanoseconds();
#endif
            grip::Prop prop;
            prop.slot = props::slotForModel(ragdoll::ownModel(*held.ent));
            if (held::drawnBox(held::heldEntity(hand), prop.lo, prop.hi) && grip::freeGrip(prop))
                seatFingers(rh.pose, *shape, inRig, settings, 0.01f * units::metresToUnits() / rigUnit, solution);
#ifndef QVR_NO_TESTS
            if (vr_debug_grasp.value)
                Con_Printf("grip check %.1f us\n", za::nanosecondsToMicroseconds(za::Clock::nowNanoseconds() - begin));
#endif
        }
        if (fresh && steady && !held.weapon)
        {
            Grasp::RestGrip& r = g.restGrips[g.restGripNext];
            r.model            = held.ent->model;
            r.frame            = shapeFrame;
            r.inRig            = inRig;
            za::copy(rh.pose.shift, rh.pose.shift + handrig::FingerCount, r.shift);
            r.settings      = settings;
            r.solution      = solution;
            g.restGripNext  = (g.restGripNext + 1) % Grasp::restGripCount;
            g.restGripsUsed = za::min(g.restGripsUsed + 1, Grasp::restGripCount);
        }
    }
    za::copy(other, other + handrig::FingerCount * handrig::jointsPerFinger, g.other);
    g.otherInRig = otherInRig;
    g.valid      = true;
    g.rested     = !same && (steady || fresh);
    g.restInRig  = inRig;
    g.model      = held.ent->model;
    g.frame      = shapeFrame;
    g.inRig      = inRig;
    g.settings   = settings;
    for (int f = 0; f < handrig::FingerCount; f++)
    {
        g.shift[f] = rh.pose.shift[f];
    }
    g.solution = solution;
    graspSolves[hand]++;
    if (vr_debug_grasp.value)
    {
        printGrasp(hand, g, rigUnit);
    }
}

// How far past its stop on the weapon the trigger finger curls at a full pull (curl frames per joint: the knuckle
// little, the two distal joints more, a hook round the trigger).
constexpr float triggerPull[handrig::jointsPerFinger] = {0.6f, 1.4f, 1.2f};

// How much a finger grips (0..1) at the controller's curl: from half closed to nearly the full press.
[[nodiscard]] float engagement(float curl)
{
    const float t = za::fmin(za::fmax((curl - 2.5f) / 2.f, 0.f), 1.f);
    return t * t * (3.f - 2.f * t);
}
} // namespace

// The jointed hand's rig to the world for the hand at `pos` turned `handRot` (setupRigHand's placement: the entity
// where the palm model's origin is drawn), placing `ve` there if given.
glm::mat4 rigPlacement(int hand, const glm::vec3& pos, const glm::vec3& handRot, bool mirrored, view::ViewEntity* ve)
{
    qmodel_t* const               model = viewModel(handrig::modelName());
    const weapons::ModelTransform t     = weapons::modelTransform(model);
    const glm::vec3               e     = rigBase(hand, t);
    view::ViewEntity              scratch;
    view::ViewEntity&             v = ve ? *ve : scratch;
    place(v,
          model,
          pos + hands::redirect({e.x, mirrored ? e.y : -e.y, e.z}, handRot),
          {-handRot.x, handRot.y, handRot.z},
          0,
          mirrored);
    float m[16];
    render::entityMatrix(v.ent, mirrored, ENTSCALE_DEFAULT, glm::vec3{0.f}, m);
    return glm::make_mat4(m);
}

namespace
{
// The hand at (`pos`, `handRot`) moved and turned, the least, so that its grip channel (grasp::gripChannel: where a
// handle lies in the curled fingers) is on the line through `on` along `axis`: turned about the channel's middle to
// lie along it (either way), then moved onto it (to its nearest point). A blade, a cupped hand: they are then in the
// fingers' closing reach, not beside them. `legacy`: the hand before "Hands remodelled"'s channel (migrating settings).
// `holdRadius` (units, flatgrip3): how thick the handle on that line is, the channel taken at the curl that wraps it
// (grasp::gripChannelFor); -1 the half-closed fingers' channel.
void alignChannel(int              hand,
                  bool             mirrored,
                  const glm::vec3& on,
                  const glm::vec3& axis,
                  glm::vec3&       pos,
                  glm::vec3&       handRot,
                  bool             legacy     = false,
                  float            halfLength = -1.f,
                  float            holdRadius = -1.f)
{
    glm::vec3 cp, cd;
    float     radius;
    if (!handrig::usable(viewModel(handrig::modelName())))
    {
        return;
    }
    const glm::mat4 m       = rigPlacement(hand, pos, handRot, mirrored, nullptr);
    const float     rigUnit = glm::length(glm::vec3{m[0]});
    if (legacy)
    {
        grasp::legacyGripChannel(rigHands()[hand].pose, cp, cd, radius);
    }
    else if (holdRadius > 0.f && rigUnit > 1e-6f
                 ? !grasp::gripChannelFor(rigHands()[hand].pose, holdRadius / rigUnit, cp, cd, radius)
                 : !grasp::gripChannel(rigHands()[hand].pose, cp, cd, radius))
    {
        return;
    }
    const glm::vec3 c{m * glm::vec4{cp, 1.f}};
    glm::vec3       d = glm::normalize(glm::mat3{m} * cd);
    const glm::vec3 a = glm::normalize(axis);
    if (glm::dot(d, a) < 0.f)
    {
        d = -d;
    }
    // The least turn taking d to a (they are within 90 degrees).
    const glm::vec3 x = glm::cross(d, a);
    const glm::mat3 r = glm::mat3_cast(glm::normalize(glm::quat{1.f + glm::dot(d, a), x.x, x.y, x.z}));
    handRot           = basisAngles(r * anglesBasis(handRot));
    pos               = c + r * (pos - c);
    // (`halfLength`: no further along the line from `on` than that, either way: a magazine's length.)
    const float     along  = glm::dot(c - on, a);
    const glm::vec3 target = on + a * (halfLength >= 0.f ? za::clamp(along, -halfLength, halfLength) : along);
    pos += target - c;
}

// The one shaft grip of a pole weapon (flatembed3, his item 7: "the off-hand should actually hold the shaft"): the hand at
// (`pos`, `handRot`) on the shaft through `on` along `axis` (the pole as drawn: held, flipped, guarding or stuck in a body)
// by `k` of alignChannel's least turn and move, its grip channel round the shaft. `k` 1 and wholly on it: the probe
// (vr_embed_probe_pdist / _pturn: how far and how turned the channel still is from the shaft).
struct PoleProbe
{
    float dist{-1.f}; // cm the most a hand on a pole weapon's shaft had its grip channel off the shaft's line
    float turn{-1.f}; // degrees the most that channel was turned off the shaft
    int   on{0};      // frames a hand was drawn wholly on a pole weapon's shaft
    int   met{-1};    // the fewest of its four fingers closed on the pole (flatgrip3)
    // vrspear: its grip channel's place along the shaft (cm from the shaft's middle as its model has it, towards the
    // tip): the last frame's, and the least and most since the reset (how far it slid along the pole).
    float along{0.f};
    float alongLo{1e9f};
    float alongHi{-1e9f};
};
PoleProbe poleProbe; // seat-shared: a test's probe (vr_embed_probe); (vr_embed_probe "reset" starts it with embedProbe's numbers: embedProbeWrite)

// flatembed3 item 10's numbers (embedSmoothOne): a held stuck blade's jitter in the body and as drawn.
struct EmbedJitter
{
    double raw{0.0};   // summed: the change of velocity (units) and of turn rate (degrees), in the body
    double drawn{0.0}; // ... as drawn
    float  lag{-1.f};  // cm the most the drawn blade trailed the body's
    int    on{0};      // frames summed
};
EmbedJitter embedJitter; // seat-shared: a test's probe (vr_embed_probe); (vr_embed_probe "reset" starts it: embedProbeWrite)

void poleShaftGrip(int              hand,
                   bool             mirrored,
                   const glm::vec3& on,
                   const glm::vec3& axis,
                   float            k,
                   glm::vec3&       pos,
                   glm::vec3&       handRot,
                   float            halfLength  = -1.f,
                   float            shaftRadius = -1.f)
{
    if (k <= 0.f || glm::length(axis) < 1e-3f)
    {
        return;
    }
    glm::vec3 at = pos, onTurn = handRot;
    alignChannel(hand, mirrored, on, axis, at, onTurn, false, halfLength, shaftRadius);
    k       = za::min(k, 1.f);
    pos     = glm::mix(pos, at, k);
    handRot = basisAngles(
        glm::mat3_cast(glm::slerp(glm::quat_cast(anglesBasis(handRot)), glm::quat_cast(anglesBasis(onTurn)), k)));
}

void embedProbeWrite(); // (below)

// The shaft of a pole weapon as drawn (flatgrip3, his item 8: "the shaft of the spear should be held by the off-hand,
// right now it floats next to it"): the line down the middle of its model's shaft -- the vertices of the middle half of
// its length (no head, no butt cap), their mean and principal axis --, kept per shape. flatembed3 took the line from
// the drawn weapon's origin (the main hand's mount, not on the shaft) to its muzzle: at the other hand it ran several
// centimetres beside the shaft, and the hand closed round that line, in the air (its probe measured the hand against
// the same line: 0.00 cm).
struct ShaftMemo
{
    const grasp::Shape* shape{nullptr};
    za::SizeT           tris{0};
    bool                ok{false};
    glm::vec3           on{0.f};
    glm::vec3           axis{1.f, 0.f, 0.f};
    float radius{0.f}; // the shaft's (units, as drawn): its middle half's vertices' mean distance from the line
};
ShaftMemo shaftMemos[4];    // seat-shared: a cache of the models' shafts (model data)
int       shaftMemoNext{0}; // seat-shared: the shaft cache's next slot

// The mean and principal axis (`seed`'s way) of `tris`' vertices taken through `l` (the drawn model's own scale: an
// alias model's raw vertices are scaled by axis) whose place along `along` from `from` is within [lo, hi].
[[nodiscard]] bool vertexAxis(
    const za::Vector<grasp::Triangle>& tris,
    const glm::mat3&                   l,
    const glm::vec3&                   from,
    const glm::vec3&                   along,
    float                              lo,
    float                              hi,
    const glm::vec3&                   seed,
    glm::vec3&                         mean,
    glm::vec3&                         axis)
{
    glm::dvec3 sum{0.0};
    int        count = 0;
    for (const grasp::Triangle& t : tris)
    {
        for (const glm::vec3& v : t.p)
        {
            if (const glm::vec3 p = l * v; glm::dot(p - from, along) >= lo && glm::dot(p - from, along) <= hi)
            {
                sum += glm::dvec3{p};
                count++;
            }
        }
    }
    if (count < 6)
    {
        return false;
    }
    mean = glm::vec3{sum / static_cast<double>(count)};
    glm::mat3 cov{0.f};
    for (const grasp::Triangle& t : tris)
    {
        for (const glm::vec3& v : t.p)
        {
            if (const glm::vec3 p = l * v; glm::dot(p - from, along) >= lo && glm::dot(p - from, along) <= hi)
            {
                cov += glm::outerProduct(p - mean, p - mean);
            }
        }
    }
    glm::vec3 v = seed;
    for (int i = 0; i < 48; i++)
    {
        const glm::vec3 w = cov * v;
        if (glm::length(w) < 1e-9f)
        {
            return false;
        }
        v = glm::normalize(w);
    }
    axis = glm::dot(v, seed) < 0.f ? -v : v;
    return true;
}

// The shaft line of the pole weapon `e` drawn (`mirrored` or not): through `on` along `axis` (world, normalised), its
// way towards `towards`, and the shaft's `radius` (units). False if its model has no shape.
[[nodiscard]] bool poleShaftLine(const entity_t& e, bool mirrored, const glm::vec3& towards, glm::vec3& on, glm::vec3& axis, float& radius)
{
    const grasp::Shape* shape = grasp::shapeOf(e, -1);
    if (!shape || shape->tris.empty())
    {
        return false;
    }
    const glm::mat4 m = grasp::shapeToWorld(e, mirrored);
    const glm::mat3 l{m};
    if (za::fabs(glm::determinant(l)) < 1e-9f)
    {
        return false;
    }
    ShaftMemo* memo = nullptr;
    for (ShaftMemo& sm : shaftMemos)
    {
        memo = sm.shape == shape && sm.tris == shape->tris.size() ? &sm : memo;
    }
    if (!memo)
    {
        memo          = &shaftMemos[shaftMemoNext];
        shaftMemoNext = (shaftMemoNext + 1) % 4;
        *memo         = ShaftMemo{shape, shape->tris.size(), false};
        // As drawn (its scale; the turn of the moment cancels out: kept back in the model's own coordinates): the whole
        // model's long way first (seeded by its bounds' longest side), then the middle half of its length alone.
        glm::vec3 lo{1e9f}, hi{-1e9f};
        for (const grasp::Triangle& t : shape->tris)
        {
            for (const glm::vec3& v : t.p)
            {
                lo = glm::min(lo, l * v);
                hi = glm::max(hi, l * v);
            }
        }
        const glm::vec3 size = hi - lo;
        const glm::vec3 seed = size.x >= size.y && size.x >= size.z ? glm::vec3{1.f, 0.f, 0.f}
                               : size.y >= size.z                   ? glm::vec3{0.f, 1.f, 0.f}
                                                                    : glm::vec3{0.f, 0.f, 1.f};
        glm::vec3       mean, axis1;
        if (vertexAxis(shape->tris, l, glm::vec3{0.f}, seed, -1e9f, 1e9f, seed, mean, axis1))
        {
            float tMin = 1e9f, tMax = -1e9f;
            for (const grasp::Triangle& t : shape->tris)
            {
                for (const glm::vec3& v : t.p)
                {
                    tMin = za::min(tMin, glm::dot(l * v - mean, axis1));
                    tMax = za::max(tMax, glm::dot(l * v - mean, axis1));
                }
            }
            const float quarter = (tMax - tMin) * 0.25f;
            glm::vec3   mid, axis2;
            const bool middle = vertexAxis(shape->tris, l, mean, axis1, tMin + quarter, tMax - quarter, axis1, mid, axis2);
            const glm::mat3 back = glm::inverse(l);
            memo->on             = back * (middle ? mid : mean);
            memo->axis           = back * (middle ? axis2 : axis1);
            memo->ok             = true;
            const glm::vec3 c = middle ? mid : mean, w = middle ? axis2 : axis1;
            double          far   = 0.0;
            int             count = 0;
            for (const grasp::Triangle& t : shape->tris)
            {
                for (const glm::vec3& v : t.p)
                {
                    if (const float along = glm::dot(l * v - mean, axis1); along >= tMin + quarter && along <= tMax - quarter)
                    {
                        far += glm::length((l * v - c) - w * glm::dot(l * v - c, w));
                        count++;
                    }
                }
            }
            memo->radius = count > 0 ? static_cast<float>(far / count) : 0.f;
        }
    }
    if (!memo->ok)
    {
        return false;
    }
    on   = glm::vec3{m * glm::vec4{memo->on, 1.f}};
    axis = glm::mat3{m} * memo->axis;
    if (glm::length(axis) < 1e-6f)
    {
        return false;
    }
    axis   = glm::normalize(axis);
    axis   = glm::dot(axis, towards - on) < 0.f ? -axis : axis;
    radius = memo->radius;
    return true;
}

// The pole a hand was put on this frame (poleProbeNote reads it after the hand is drawn): its shaft line.
struct PoleProbeLine
{
    bool            on{false};
    glm::vec3       at{0.f};
    glm::vec3       axis{0.f};
    const entity_t* pole{nullptr}; // the pole weapon's entity (its drawn shaft line: poleShaftLine), mirrored or not
    bool            mirrored{false};
};
PoleProbeLine poleProbeLine[2]; // seat-shared: set and read in one seat's hand pass (the probe's)
// Whether each hand was put wholly on its other hand's pole's shaft as drawn this frame (heldBy: its fingers close on
// the drawn shaft, not on the grip hotspot's settled place).

// The probe of a hand drawn wholly on a pole's shaft, as drawn (flatgrip3: after the grasp's palm move too, drawnInRig;
// the shaft line as the pole's own model is drawn, poleShaftLine, not the line the hand was put on): how far its drawn
// grip channel is off the shaft's line, how turned, and how many of its four fingers closed on the pole.
void poleProbeNote(int hand, bool mirrored, const glm::vec3& pos, const glm::vec3& handRot)
{
    PoleProbeLine& line   = poleProbeLine[hand];
    const bool     wanted = line.on;
    line.on               = false;
    glm::vec3 cp, cd;
    float     radius;
    glm::vec3 on, a;
    float     shaft = 0.f;
    if (!wanted || !vr_embed_probe.string[0] || !line.pole || !handrig::usable(viewModel(handrig::modelName())) ||
        !poleShaftLine(*line.pole, line.mirrored, line.at + line.axis, on, a, shaft))
    {
        return;
    }
    const RigHand&  rh      = rigHands()[hand];
    const glm::mat4 m       = rigPlacement(hand, pos, handRot, mirrored, nullptr);
    const float     rigUnit = glm::length(glm::vec3{m[0]});
    if (rigUnit < 1e-6f || !grasp::gripChannelFor(rh.pose, shaft / rigUnit, cp, cd, radius))
    {
        return;
    }
    const glm::vec3 c{m * glm::vec4{drawnInRig(rh, cp), 1.f}};
    const glm::vec3 d   = glm::normalize(glm::mat3{m} * (glm::mat3_cast(rh.turn) * cd));
    const glm::vec3 off = (c - on) - a * glm::dot(c - on, a);
    poleProbe.dist      = za::max(poleProbe.dist, glm::length(off) / units::metresToUnits() * 100.f);
    poleProbe.turn      = za::max(poleProbe.turn, glm::degrees(za::acos(za::min(1.f, za::fabs(glm::dot(d, a))))));
    int met             = 0;
    for (int f = handrig::Index; f < handrig::FingerCount; f++)
    {
        met += rh.grasp.valid && rh.grasp.solution.finger[f].met ? 1 : 0;
    }
    poleProbe.met     = poleProbe.met < 0 ? met : za::min(poleProbe.met, met);
    poleProbe.along   = glm::dot(c - on, a) / units::metresToUnits() * 100.f;
    poleProbe.alongLo = za::min(poleProbe.alongLo, poleProbe.along);
    poleProbe.alongHi = za::max(poleProbe.alongHi, poleProbe.along);
    poleProbe.on++;
    embedProbeWrite();
}

// vrspear (his VR note 2026-11-26 20:10: "When a spear is embedded in an enemy, the offhand almost immediately detaches
// or gets into the wrong position"): each hand's last drawn pose on the shaft of the pole weapon it held by VR's pole
// grip, in that model's own frame (grasp::shapeToWorld, its turn without its scale), so that a hand put on the same
// model stuck in a body a moment later (embedPinStep) goes on where it was on it, not onto its nearest grip hotspot
// from its controller.
struct PoleGripLast
{
    double          time{-1.0};
    const qmodel_t* model{nullptr};
    glm::vec3       local{0.f};
    glm::mat3       turn{1.f};
    glm::vec3       ctlLocal{0.f}; // holdpoint: its controller then (the drawn hand may be off it: a free grip's fit)
    glm::mat3       ctlTurn{1.f};
};
[[nodiscard]] PoleGripLast (&poleGrips())[2]; // the seat's (ViewHands::poleGripLast; split17)
constexpr double poleGripFresh = 0.25;        // s a pole grip's last pose is good for

// The turn of a model's frame `l` without its scale (Gram-Schmidt on its columns); false if mirrored or degenerate.
[[nodiscard]] bool frameTurn(const glm::mat3& l, glm::mat3& r)
{
    if (glm::determinant(l) <= 1e-9f)
    {
        return false;
    }
    const glm::vec3 x = glm::normalize(l[0]);
    const glm::vec3 y = glm::normalize(l[1] - x * glm::dot(l[1], x));
    r                 = glm::mat3{x, y, glm::cross(x, y)};
    return true;
}

void poleGripNote(int              hand,
                  const entity_t&  pole,
                  bool             mirrored,
                  const glm::vec3& pos,
                  const glm::vec3& handRot,
                  const glm::vec3& ctlPos,
                  const glm::vec3& ctlRot)
{
    const glm::mat4 m = grasp::shapeToWorld(pole, mirrored);
    glm::mat3       r;
    glm::mat3       l{m};
    if (mirrored)
    {
        l[1] = -l[1]; // (wpnstate: held mirrored, in the off hand: the same point of the model, the turn as near as an
                      // unmirrored one comes: the weapon stuck in a body is drawn unmirrored)
    }
    if (!frameTurn(l, r))
    {
        poleGrips()[hand] = PoleGripLast{};
        return;
    }
    poleGrips()[hand] = {vr_gametime,
                         pole.model,
                         glm::vec3{glm::inverse(m) * glm::vec4{pos, 1.f}},
                         glm::transpose(r) * anglesBasis(handRot),
                         glm::vec3{glm::inverse(m) * glm::vec4{ctlPos, 1.f}},
                         glm::transpose(r) * anglesBasis(ctlRot)};
}

// Where `hand`, on the pole weapon `e` (unmirrored: stuck in a body) a moment ago by its pole grip, was drawn on it.
[[nodiscard]] bool poleGripWas(int             hand,
                               const entity_t& e,
                               glm::vec3&      pos,
                               glm::mat3&      turn,
                               glm::vec3*      ctlPos  = nullptr,
                               glm::mat3*      ctlTurn = nullptr)
{
    const PoleGripLast& g = poleGrips()[hand];
    glm::mat3           r;
    if (g.time < 0.0 || vr_gametime - g.time > poleGripFresh || vr_gametime < g.time || g.model != e.model)
    {
        return false;
    }
    const glm::mat4 m = grasp::shapeToWorld(e, false);
    if (!frameTurn(glm::mat3{m}, r))
    {
        return false;
    }
    pos  = glm::vec3{m * glm::vec4{g.local, 1.f}};
    turn = r * g.turn;
    if (ctlPos && ctlTurn)
    {
        *ctlPos  = glm::vec3{m * glm::vec4{g.ctlLocal, 1.f}};
        *ctlTurn = r * g.ctlTurn;
    }
    return true;
}

// A hand closed round a pole's shaft (poleShaftGrip) turned by `pitch` degrees of its own pitch about the shaft itself
// (flatembed4: the shaft grip otherwise undid vr_flat_pole_off_pitch): the same turn as moveDrawnHand's pitch, its way about
// the shaft taken from its own pitch axis's side, about the shaft's line through `on`, so the grip channel stays on it.
void turnAboutShaft(const glm::vec3& on, const glm::vec3& axis, float pitch, glm::vec3& pos, glm::vec3& handRot)
{
    if (pitch == 0.f || glm::length(axis) < 1e-3f)
    {
        return;
    }
    const glm::mat3 frame = anglesBasis(handRot);
    const glm::quat q     = glm::quat_cast(frame * anglesBasis({-pitch, 0.f, 0.f}) * glm::transpose(frame));
    const glm::vec3 a     = glm::normalize(axis);
    const float     way   = glm::dot(glm::axis(q), a) >= 0.f ? 1.f : -1.f;
    const glm::mat3 r     = glm::mat3_cast(glm::angleAxis(glm::angle(q), a * way));
    handRot               = basisAngles(r * frame);
    const glm::vec3 p0    = on + a * glm::dot(pos - on, a);
    pos                   = p0 + r * (pos - p0);
}

// Whether a finger at `curls` is clear of the world: the lines from its knuckle through its joints to its tip.
[[nodiscard]] bool fingerClear(const RigHand& rh, int finger, const glm::mat4& rigToWorld, const float curls[handrig::jointsPerFinger])
{
    glm::vec3 p[4];
    grasp::fingerPoints(rh.pose, finger, curls, p);
    for (int i = 0; i < 3; i++)
    {
        const glm::vec3 a{rigToWorld * glm::vec4{drawnInRig(rh, p[i]), 1.f}};
        const glm::vec3 b{rigToWorld * glm::vec4{drawnInRig(rh, p[i + 1]), 1.f}};
        if (worldtrace::line(a, b) < 1.f)
        {
            return false;
        }
    }
    return true;
}

// A finger going into the world's geometry curled (its joints alike) as little as keeps it out (six halvings: a
// sixty-fourth of the way to the fist); left as it is if it is in it even closed (its knuckle is: the hand is).
void bendOutOfWalls(const RigHand& rh, int finger, const glm::mat4& rigToWorld, float target[handrig::jointsPerFinger])
{
    QVR_PROFILE("hand walls");
    if (fingerClear(rh, finger, rigToWorld, target))
    {
        return;
    }
    float      lo = 0.f, hi = 4.f;
    float      trial[handrig::jointsPerFinger];
    const auto bent = [&](float by)
    {
        for (int j = 0; j < handrig::jointsPerFinger; j++)
        {
            trial[j] = za::fmin(target[j] + by, 4.f);
        }
    };
    bent(hi);
    if (!fingerClear(rh, finger, rigToWorld, trial))
    {
        return;
    }
    for (int h = 0; h < 6; h++)
    {
        const float mid = 0.5f * (lo + hi);
        bent(mid);
        (fingerClear(rh, finger, rigToWorld, trial) ? hi : lo) = mid;
    }
    bent(hi);
    za::copy(trial, trial + handrig::jointsPerFinger, target);
    if (vr_debug_grasp.value >= 3.f)
    {
        Con_Printf("finger %d bent %.2f out of the world\n", finger, hi);
    }
}

// revspin2: whether a finger at `curls` is clear of the gun spinning in its hand, drawn at `toWorld`: the lines from
// its knuckle through its joints to its tip meet none of the gun's triangles.
[[nodiscard]] bool fingerClearOfGun(
    const RigHand&      rh,
    int                 finger,
    const glm::mat4&    rigToWorld,
    const grasp::Shape& gun,
    const glm::mat4&    toWorld,
    const float         curls[handrig::jointsPerFinger])
{
    glm::vec3 p[4];
    grasp::fingerPoints(rh.pose, finger, curls, p);
    for (int i = 0; i < 3; i++)
    {
        const glm::vec3 a{rigToWorld * glm::vec4{drawnInRig(rh, p[i]), 1.f}};
        const glm::vec3 b{rigToWorld * glm::vec4{drawnInRig(rh, p[i + 1]), 1.f}};
        glm::vec3       at, normal;
        bool            entering = false;
        if (grasp::rayHit(gun, toWorld, a, b, at, normal, entering))
        {
            return false;
        }
    }
    return true;
}

// revspin2 (his note vrtesthall 16-35-09, "the finger IK to react to the spinning ... get the fingers out of the way"):
// the curl nearest `target` (its joints moved alike) at which the finger clears the spinning gun: opened or closed by
// half-curl steps until clear (opening first at each step), then halved four times back towards `target`. `target`
// itself when it is clear, or when no curl is (the knuckle in the gun).
void dodgeSpinningGun(const RigHand&      rh,
                      int                 finger,
                      const glm::mat4&    rigToWorld,
                      const grasp::Shape& gun,
                      const glm::mat4&    toWorld,
                      float               target[handrig::jointsPerFinger])
{
    QVR_PROFILE("spin dodge");
    if (fingerClearOfGun(rh, finger, rigToWorld, gun, toWorld, target))
    {
        return;
    }
    float      trial[handrig::jointsPerFinger];
    const auto moved = [&](float by)
    {
        for (int j = 0; j < handrig::jointsPerFinger; j++)
        {
            trial[j] = za::clamp(target[j] + by, 0.f, 4.f);
        }
    };
    for (int k = 1; k <= 8; k++)
    {
        for (const float way : {-1.f, 1.f})
        {
            const float by = way * 0.5f * static_cast<float>(k);
            moved(by);
            if (!fingerClearOfGun(rh, finger, rigToWorld, gun, toWorld, trial))
            {
                continue;
            }
            float lo = by - way * 0.5f, hi = by; // (lo not clear, hi clear)
            for (int h = 0; h < 4; h++)
            {
                const float mid = 0.5f * (lo + hi);
                moved(mid);
                (fingerClearOfGun(rh, finger, rigToWorld, gun, toWorld, trial) ? hi : lo) = mid;
            }
            moved(hi);
            za::copy(trial, trial + handrig::jointsPerFinger, target);
            return;
        }
    }
}

// Hand units from the palm's middle within which the other hand's weapon makes the fingers react (a finger's reach).
constexpr float brushReach = 24.f;

// The free `hand` (if `free`) against what the other hand holds: its weapon, or the prop it holds alone (vr_hand_collide,
// both the same way: NOTES.md vrfiringrange_2026-10-01_12-12-28, "the hand itself should collide ... with the same
// behavior that it's already there when holding a prop", and 17-15-34, "they could work in the same way"); `most` that
// setting in world units. Its palm's middle and knuckles (and the tips of the fingers stuck in it last frame) stop at
// the thing's own surface, vr_hand_collide_props_margin cm off it. As a prop in this hand and that thing meet (vr_held.cpp
// meetFrame), the hand and the thing are each drawn moved back by half how deep the hand would be, at once (not eased
// in, which let it sink in first), sliding along the surface, at most `most` each; pressed further, the hand sinks in by
// the rest (never let through all at once), held out by the face it went in by however deep, until it is out of it. A
// point in it is held out by the face it went in by (from where it was drawn last frame, in the thing's own frame, to
// where it is now), so a hand deeper than half the thing is not pushed out through the far side; a point just outside,
// off its nearest point. The winding is the model's own (grasp::signedDistance: Quake's models are wound inwards; read
// as outwards, the hand was pushed while still outside and out through the far side). The thing's part: weaponPressed
// (its hand, and a prop with it, moved by the model collision next frame); the hand is tested against the thing where it
// would be without it. A buzz in both hands as they meet. The fingers rest on it (setupRigHand). `part`: a part drawn
// on it as its own model, solid with it (a weapon's seated magazine: vr_reload_mag_collide), moving with it: each point
// held out of whichever of the two it is in (or nearer), its plane kept in the thing's frame all the same. `keepOut` (a
// prop held alone, vr_hand_collide_props_keep_out): the hand never sinks in; past the push it is drawn held out by the
// rest, resting on the surface however deep the real hand is (a point deeper than the search reaches keeps the face it
// went in by), and its grab there takes the prop at the surface (heldOutOf, vr_carry2h.cpp).
void pushAgainst(RigHand&         rh,
                 int              hand,
                 bool             free,
                 const entity_t&  against,
                 bool             againstMirrored,
                 float            most,
                 glm::vec3&       pos,
                 const glm::vec3& handRot,
                 bool             mirrored,
                 float            dt,
                 const entity_t*  part         = nullptr,
                 bool             partMirrored = false,
                 bool             keepOut      = false)
{
    const float         u      = 0.01f * units::metresToUnits();
    const float         margin = za::clamp(vr_hand_collide_props_margin.value, 0.f, 10.f) * u;
    const grasp::Shape* shape  = free && most > 0.f && handrig::usable(viewModel(handrig::modelName()))
                                     ? grasp::shapeOf(against, against.frame)
                                     : nullptr;
    if (rh.propAgainst != &against || !shape)
    {
        for (bool& b : rh.propDrawnValid)
        {
            b = false;
        }
        for (bool& b : rh.propTouching)
        {
            b = false;
        }
        for (bool& b : rh.propPlaneValid)
        {
            b = false;
        }
        rh.propAgainst = shape ? &against : nullptr;
    }
    glm::vec3 target{0.f};
    glm::vec3 press{0.f};    // the thing's part
    float     deepest = 0.f; // how far the real hand is in (its point the furthest past its plane)
    glm::mat4 toWorld{1.f};
    // The points, each in its own place (RigHand::propDrawn): the palm's middle, the knuckles, the stuck tips.
    glm::vec3 points[RigHand::propPoints];
    bool      tested[RigHand::propPoints]{};
    if (shape)
    {
        toWorld = grasp::shapeToWorld(against, againstMirrored);
        toWorld = glm::translate(glm::mat4{1.f}, -weaponPressed()[1 - hand]) * toWorld; // where it is without the press
        const glm::mat4     toShape       = glm::inverse(toWorld);
        const grasp::Shape* partShape     = part ? grasp::shapeOf(*part, part->frame) : nullptr;
        const glm::mat4     partToWorld   = partShape ? glm::translate(glm::mat4{1.f}, -weaponPressed()[1 - hand]) *
                                                            grasp::shapeToWorld(*part, partMirrored)
                                                      : glm::mat4{1.f};
        const glm::mat3     normalToWorld = glm::transpose(glm::inverse(glm::mat3{toWorld}));
        const glm::mat3     normalToShape = glm::transpose(glm::mat3{toWorld});
        const glm::mat4     rig           = rigPlacement(hand, pos, handRot, mirrored, nullptr);
        const float         unit          = glm::length(glm::vec3{rig[0]});
        points[0]                         = glm::vec3{rig * glm::vec4{grasp::palmCentre(), 1.f}};
        tested[0]                         = true;
        for (int f = 0; f < handrig::FingerCount; f++)
        {
            glm::vec3 p[4];
            grasp::fingerPoints(rh.pose, f, rh.pose.curl[f], p);
            points[1 + f]                        = glm::vec3{rig * glm::vec4{p[0], 1.f}};
            tested[1 + f]                        = true;
            points[1 + handrig::FingerCount + f] = glm::vec3{rig * glm::vec4{p[3], 1.f}};
            tested[1 + handrig::FingerCount + f] = rh.brushStuck[f] || rh.propTouching[1 + handrig::FingerCount + f] ||
                                                   !vr_hand_collide_fingers.value;
        }
        // (The hand may be in it deeper than the push, by the rest.)
        const float reach = 6.f * most + margin;
        // Each point's plane (n . x >= rest).
        glm::vec3 normals[RigHand::propPoints];
        float     rests[RigHand::propPoints];
        glm::vec3 planePoints[RigHand::propPoints];
        int       planes = 0;
        bool      planeMade[RigHand::propPoints]{};
        for (bool& b : rh.propTouching)
        {
            b = false;
        }
        for (int i = 0; i < RigHand::propPoints; i++)
        {
            float     d;
            glm::vec3 at, n;
            bool      in = false;
            // In it: it went in by a face from where it was drawn last frame (held out, so outside); else (no way in
            // found: the first frame near it, passing through, or the way in missed between two triangles) by the
            // nearest face's side.
            const auto probe =
                [&](const grasp::Shape& sh, const glm::mat4& shToWorld, float& pd, glm::vec3& pat, glm::vec3& pn, bool& pin)
            {
                const bool within = grasp::signedDistance(sh, shToWorld, points[i], reach, pd, pat, pn);
                // (Kept out: a point gone in further than the search reaches since last frame, from where it was
                // drawn, outside, is in by the face the way in meets.)
                const bool farIn = !within && keepOut && rh.propDrawnValid[i] &&
                                   glm::distance(glm::vec3{toWorld * glm::vec4{rh.propDrawn[i], 1.f}}, points[i]) > reach;
                if (!within && !farIn)
                {
                    return false;
                }
                pin = within && pd < 0.f;
                if (!within)
                {
                    pd = -reach;
                }
                if (rh.propDrawnValid[i])
                {
                    const glm::vec3 from{toWorld * glm::vec4{rh.propDrawn[i], 1.f}};
                    glm::vec3       hit, hn;
                    bool            entering = false;
                    if (glm::distance(from, points[i]) > 1e-4f &&
                        grasp::rayHit(sh, shToWorld, from, points[i], hit, hn, entering) && entering)
                    {
                        pin = true;
                        pat = hit;
                        pn  = hn;
                    }
                }
                return within || pin;
            };
            if (!tested[i])
            {
                continue;
            }
            bool found = probe(*shape, toWorld, d, at, n, in);
            if (partShape)
            {
                // The part: taken where the point is in it and not in the thing, or nearer it (deeper in it).
                float     pd;
                glm::vec3 pat, pn;
                bool      pin = false;
                if (probe(*partShape, partToWorld, pd, pat, pn, pin) && (!found || (pin && !in) || (pin == in && pd < d)))
                {
                    found = true;
                    d     = pd;
                    at    = pat;
                    n     = pn;
                    in    = pin;
                }
            }
            if (!found && keepOut && rh.propPlaneValid[i])
            {
                // Kept out, held out last frame and now deeper than the search reaches: still by that face.
                const glm::vec3 keptAt{toWorld * glm::vec4{rh.propPlaneAt[i], 1.f}};
                const glm::vec3 keptN = glm::normalize(normalToWorld * rh.propPlaneN[i]);
                if (glm::dot(keptN, points[i] - keptAt) < margin)
                {
                    found = true;
                    in    = true;
                    at    = keptAt;
                    n     = keptN;
                    d     = glm::dot(keptN, points[i] - keptAt);
                }
            }
            if (!found)
            {
                continue;
            }
            if (in && rh.propPlaneValid[i])
            {
                // In it and still behind the plane it was held out by last frame: held out by that face however deep
                // (sunk in by the rest), not the nearest (past the middle of a barrel, the far side's) nor one a way in
                // from inside it meets (the model's other parts).
                const glm::vec3 keptAt{toWorld * glm::vec4{rh.propPlaneAt[i], 1.f}};
                const glm::vec3 keptN = glm::normalize(normalToWorld * rh.propPlaneN[i]);
                if (glm::dot(keptN, points[i] - keptAt) < margin)
                {
                    at = keptAt;
                    n  = keptN;
                }
            }
            if (!in)
            {
                const float off = glm::length(points[i] - at);
                if (off >= margin)
                {
                    continue; // clear of it
                }
                if (off > 0.01f)
                {
                    n = (points[i] - at) / off; // just outside: off its nearest point (an edge's, a corner's)
                }
            }
            if (i > handrig::FingerCount && glm::dot(n, points[0] - at) < 0.f)
            {
                continue; // a fingertip past the far side (hooked round it): it bends, the hand is never pulled in
            }
            if (vr_debug_hand_collide.value >= 2.f)
            {
                Con_Printf("  point %d d %.2f n %.2f %.2f %.2f in %.2f%s\n",
                           i,
                           d / u,
                           n.x,
                           n.y,
                           n.z,
                           (glm::dot(n, at) + margin - glm::dot(n, points[i])) / u,
                           in ? " (in)" : "");
            }
            normals[planes]     = n;
            rests[planes]       = glm::dot(n, at) + margin;
            planePoints[planes] = points[i];
            rh.propTouching[i]  = true;
            rh.propPlaneAt[i]   = glm::vec3{toShape * glm::vec4{at, 1.f}};
            rh.propPlaneN[i]    = glm::normalize(normalToShape * n);
            planeMade[i]        = true;
            deepest             = za::fmax(deepest, rests[planes] - glm::dot(n, points[i]));
            planes++;
        }
        // The least move of the real hand that takes every point out past its plane (a few passes: a corner's two faces).
        glm::vec3 move{0.f};
        for (int pass = 0; pass < 4; pass++)
        {
            for (int i = 0; i < planes; i++)
            {
                const float in = rests[i] - glm::dot(normals[i], planePoints[i] + move);
                if (in > 0.f)
                {
                    move += normals[i] * in;
                }
            }
        }
        for (int i = 0; i < RigHand::propPoints; i++)
        {
            rh.propPlaneValid[i] = planeMade[i];
        }
        // Each moved back by half, at most `most`; deeper, the hand in it by the rest. Kept out: the hand alone held
        // out by all of it, the prop not pressed back (a pressed prop moves the hand holding it, vr_modelcollide.cpp,
        // and that hand sprang back as the free hand took hold too, turning the two-handed hold off both grips).
        const float depth = glm::length(move);
        if (depth > 1e-4f)
        {
            const float each = za::fmin(depth * 0.5f, most);
            press            = keepOut ? glm::vec3{0.f} : -move * (each / depth);
            target           = keepOut ? move : -press;
        }
        // Where each point is drawn (held out, or where it is), in the thing's frame: next frame's way in (off the
        // thing as drawn, pressed back, as off it unpressed).
        for (int i = 0; i < RigHand::propPoints; i++)
        {
            rh.propDrawn[i]      = glm::vec3{toShape * glm::vec4{points[i] + target - press, 1.f}};
            rh.propDrawnValid[i] = tested[i];
        }
        // Near it (within a hand's length of the palm's middle): the fingers react.
        glm::vec3 closest;
        bool      in = false;
        if (vr_hand_collide_fingers.value &&
            grasp::surfaceDistance(*shape, toWorld, points[0], brushReach * unit, closest, in) >= 0.f)
        {
            rh.brushEnt      = &against;
            rh.brushMirrored = againstMirrored;
        }
    }
    // Held back at once; let go of (drawn out of it) eased over 0.08 s, and a sudden drop (part of the hand through to
    // the far side) eased too.
    const float ease    = za::fmin(1.f, dt / 0.08f);
    const bool  holding = glm::length(target) > 0.f && !(glm::length(target) < glm::length(rh.pushed) - u);
    rh.pushed           = holding ? target : rh.pushed + (target - rh.pushed) * ease;
    glm::vec3& w        = weaponPressed()[1 - hand];
    w                   = holding ? press : w + (press - w) * ease;
    if (holding && !rh.weaponTouching)
    {
        haptics::meet();
    }
    rh.weaponTouching = glm::length(target) > 0.f;
    if (vr_debug_hand_collide.value && shape)
    {
        // The real hand's and the drawn hand's nearest point to the surface (cm, negative in it): where it touched, and
        // how far the drawn hand is in (its palm and knuckles: the fingertips bend out of it, setupRigHand).
        // (And its part's, the seated magazine's: "mag".)
        const grasp::Shape* partShape   = part ? grasp::shapeOf(*part, part->frame) : nullptr;
        const glm::mat4     partToWorld = partShape ? glm::translate(glm::mat4{1.f}, -weaponPressed()[1 - hand]) *
                                                          grasp::shapeToWorld(*part, partMirrored)
                                                    : glm::mat4{1.f};
        float               real = 1e9f, drawn = 1e9f, partReal = 1e9f, partDrawn = 1e9f;
        for (int i = 0; i <= handrig::FingerCount; i++)
        {
            float     d;
            glm::vec3 at, n;
            if (tested[i] && grasp::signedDistance(*shape, toWorld, points[i], 4.f * most + margin, d, at, n))
            {
                real = za::fmin(real, d);
            }
            const glm::vec3 apart = rh.pushed - weaponPressed()[1 - hand];
            if (tested[i] && grasp::signedDistance(*shape, toWorld, points[i] + apart, 4.f * most + margin, d, at, n))
            {
                drawn = za::fmin(drawn, d);
            }
            if (partShape && tested[i] &&
                grasp::signedDistance(*partShape, partToWorld, points[i], 4.f * most + margin, d, at, n))
            {
                partReal = za::fmin(partReal, d);
            }
            if (partShape && tested[i] &&
                grasp::signedDistance(*partShape, partToWorld, points[i] + apart, 4.f * most + margin, d, at, n))
            {
                partDrawn = za::fmin(partDrawn, d);
            }
        }
        if (real < 1e8f || partReal < 1e8f || glm::length(rh.pushed) > 0.01f)
        {
            Con_Printf("handcollide: hand %d real %.2f drawn %.2f depth %.2f target %.2f pushed %.2f weapon %.2f%s%s\n",
                       hand,
                       real / u,
                       drawn / u,
                       deepest / u,
                       glm::length(target) / u,
                       glm::length(rh.pushed) / u,
                       glm::length(weaponPressed()[1 - hand]) / u,
                       held::heldAlone(1 - hand) ? " (prop)" : "",
                       partShape ? va(" mag real %.2f drawn %.2f", partReal / u, partDrawn / u) : "");
        }
    }
    pos += rh.pushed;
}

// vr_hand_collide: the free `hand` (if `free`) held off the other hand's weapon or the prop it holds alone, the same
// way (pushAgainst). The fingers react to its shape (setupRigHand, the thing noted here while the hand is near it):
// they rest on it, or bend out of it, rather than the whole hand moving.
void pushOut(int hand, bool free, glm::vec3& pos, const glm::vec3& handRot, bool mirrored)
{
    QVR_PROFILE("hand collide");
    RigHand&     rh  = rigHands()[hand];
    const double now = cl.time;
    const float  dt  = rh.pushedTime >= 0.0 ? static_cast<float>(CLAMP(0.0, now - rh.pushedTime, 0.1)) : 0.f;
    rh.pushedTime    = now;
    rh.brushEnt      = nullptr;
    // The other hand's weapon, or the prop it holds alone (as drawn there this frame: held.cpp placed it, moved with
    // that hand by what stops it). A prop held in both hands is theirs; the prop this hand holds is never tested (not
    // free).
    const float             u     = 0.01f * units::metresToUnits();
    const view::ViewEntity& other = entities().weapon[1 - hand];
    const int               slot  = weapons::slotForModel(other.ent.model);
    if (other.visible && slot >= 0 && slot != weapons::fistSlot())
    {
        // (Its seated magazine solid with it: vr_reload_mag_collide.)
        const view::ViewEntity& mag      = entities().mag[1 - hand];
        const bool              magSolid = vr_reload_mag_collide.value && mag.visible && mag.ent.model;
        pushAgainst(rh,
                    hand,
                    free,
                    other.ent,
                    other.mirrored,
                    za::fmax(vr_hand_collide.value, 0.f) * u,
                    pos,
                    handRot,
                    mirrored,
                    dt,
                    magSolid ? &mag.ent : nullptr,
                    mag.mirrored);
        return;
    }
    if (const int prop = held::heldAlone(1 - hand))
    {
        // (Its hand pressed back as a weapon's is: the model collision moves that hand, and the prop with it.)
        pushAgainst(rh,
                    hand,
                    free,
                    cl_entities[prop],
                    false,
                    za::fmax(vr_hand_collide.value, 0.f) * u,
                    pos,
                    handRot,
                    mirrored,
                    dt,
                    nullptr,
                    false,
                    vr_hand_collide_props_keep_out.value != 0.f);
    }
    else
    {
        // (Nothing there: the press let go of, eased.)
        weaponPressed()[1 - hand] -= weaponPressed()[1 - hand] * za::fmin(1.f, dt / 0.08f);
        rh.weaponTouching = false;
        rh.propAgainst    = nullptr;
        rh.pushed -= rh.pushed * za::fmin(1.f, dt / 0.08f); // let go of, eased
        pos += rh.pushed;
    }
}

// `motion`: the held weapon's firing animation, moving the drawn hand after its grasp (solved without it).
// Where the six models are drawn: each at the hand plus its offset (fingerOffset, at offsetScale), scaled by the fist
// slot's Scale about its own scale origin (weapons::modelTransform). The rig is hand_base.mdl's space: the entity goes
// where the palm's origin is drawn, each finger moves from its bind place (the defaults) by what its current offset
// changes: `pose`'s shifts.
void rigShifts(qmodel_t* model, int hand, handrig::Pose& pose)
{
    const weapons::ModelTransform t          = weapons::modelTransform(model);
    const float                   k          = t.active ? t.k : 1.f;
    const glm::vec3               ts         = t.active ? t.scale : glm::vec3{1.f};
    const glm::vec3               baseOrigin = vec3Of(handrig::data::baseScaleOrigin);
    const glm::vec3               mBase      = fingerBaseOffset(hand);
    for (int f = 0; f < handrig::FingerCount; f++)
    {
        const glm::vec3 m      = offsetInModel(fingerOffset(rigFinger[f], hand));
        const glm::vec3 origin = vec3Of(handrig::data::fingerScaleOrigin[f]);
        pose.shift[f]          = ((m - mBase) / k + (glm::vec3{1.f} - ts) * (origin - baseOrigin)) / ts -
                                 vec3Of(handrig::data::fingerBindShift[f]);
    }
}

// emptyHandSpheres' posed spheres, per hand, open and closed (the pose they were posed at, the rig's generation).
struct PosedSpheresMemo
{
    bool                  valid      = false;
    unsigned              generation = 0;
    handrig::Pose         pose;
    za::Vector<glm::vec4> spheres;
};
struct PosedSpheresCache
{
    za::Array<PosedSpheresMemo, 4> memos; // [hand * 2 + fist] (released whole: not valid)
    auto                           members()
    {
        return mem::list(memos);
    }
};
// seat-shared: a cache of the shared models
mem::Cache<PosedSpheresCache> posedSpheresMemo{"view posed spheres", mem::GameDirChange | mem::ModelSlots | mem::ModelReload};

// drawHands' pose (another player's hand: no state kept between hands, only the scratch).
struct RemoteRig
{
    handrig::Pose  pose;
    handrig::Posed posed;
};
// seat-shared: each player's, by player (not a seat's)
RemoteRig remoteRig;
} // namespace
} // namespace view_detail

qmodel_t* view::drawHand(const HandDraw& h, ViewEntity& ve)
{
    qmodel_t* const model = view_detail::viewModel(handrig::modelName());
    if (!handrig::usable(model) || !h.pose || !h.posed || !h.bones)
    {
        ve.visible = false;
        return nullptr;
    }
    view_detail::place(ve, model, h.origin, h.angles, 0, h.mirrored);
    ve.ent.skinnum = h.skin;
    ve.visible     = h.shown;
    handrig::pose(*h.pose, *h.posed);
    handrig::skin(*h.posed, h.bones);
    return model;
}

void view::drawGear(const GearDraw& g, ViewEntity& ve)
{
    view_detail::place(ve, g.model, g.origin, g.angles, g.frame, g.mirrored);
    ve.ent.skinnum = g.skin;
}

void view::drawHands(const HandsDraw& in, const HandsEntities& out)
{
    // A weapon named by the server's model index, as he drew it (nothing: not one the server precached, or not a model).
    const auto gear = [](int model, const glm::vec3& origin, const glm::vec3& angles, int frame, int skin, bool mirrored)
    {
        GearDraw  g;
        qmodel_t* m = model > 0 && model < MAX_MODELS ? cl.model_precache[model] : nullptr;
        if (m && m->type == mod_alias)
        {
            g.model    = m;
            g.origin   = origin;
            g.angles   = angles;
            g.frame    = za::min(frame, m->numframes - 1);
            g.skin     = skin;
            g.mirrored = mirrored;
        }
        return g;
    };
    qmodel_t* const rig = view_detail::viewModel(handrig::modelName());
    for (int side = 0; side < 2; side++)
    {
        const VrDrawnHand& h   = in.hands[side];
        out.hand[side].visible = false;
        if ((h.flags & VrDrawnHand::handBit) && handrig::usable(rig))
        {
            view_detail::RemoteRig& r = view_detail::remoteRig;
            view_detail::rigShifts(rig, side, r.pose);
            for (int f = 0; f < VrDrawnHand::fingers; f++)
            {
                for (int j = 0; j < VrDrawnHand::joints; j++)
                {
                    r.pose.curl[f][j] = h.curl[f][j];
                }
            }
            r.pose.metacarpal = h.thumb;
            HandDraw hd;
            hd.shown    = true;
            hd.origin   = in.origin + h.handOrigin;
            hd.angles   = h.handAngles;
            hd.mirrored = (h.flags & VrDrawnHand::handMirrorBit) != 0;
            hd.pose     = &r.pose;
            hd.posed    = &r.posed;
            hd.bones    = out.bones[side];
            (void)drawHand(hd, out.hand[side]);
        }
        const bool held = (h.flags & VrDrawnHand::weaponBit) != 0;
        drawGear(gear(held ? h.weaponModel : 0,
                      in.origin + h.weaponOrigin,
                      h.weaponAngles,
                      h.weaponFrame,
                      h.weaponSkin,
                      (h.flags & VrDrawnHand::weaponMirrorBit) != 0),
                 out.weapon[side]);
    }
    // His holstered weapons where he drew them (his holsters' places, their seated layout, his Holstered poses: B6b).
    // An empty holster (the fists' model, progs/hand.mdl: a bot's QC holsters name it) draws nothing, as yours
    // (mpbothands: every bot carried four floating fists).
    const VrDrawnHolsters& hs = *in.holsters;
    for (int i = 0; i < VrDrawnHolsters::count; i++)
    {
        const bool kept = hs.valid && (hs.weapons & (1 << i));
        GearDraw   g    = gear(kept ? hs.model[i] : 0,
                               in.origin + hs.origin[i],
                               hs.angles[i],
                               hs.frame[i],
                               hs.skin[i],
                               (hs.mirrored & (1 << i)) != 0);
        g.model         = isHandModel(g.model) ? nullptr : g.model;
        drawGear(g, out.holster[i]);
    }
}

namespace view_detail
{

// The empty hand at the controller's pose (setupHand's: turned by the fist's angle offsets), open (`fist` false) or closed
// as a full press of the grip, trigger and thumb draws it (every finger curled), as the grasp's spheres, in the hand's
// frame: its place and the axes of its angles as the move sends them (held::setFist). False without the jointed hand.
bool emptyHandSpheres(const hands::State& s, int hand, bool fist, za::Vector<glm::vec4>& out)
{
    out.clear();
    qmodel_t* const model = viewModel(handrig::modelName());
    if (!handrig::usable(model))
    {
        return false;
    }
    const bool    mirrored = hand == HAND_OFF;
    handrig::Pose pose;
    rigShifts(model, hand, pose);
    HandInput full;
    full.gripValue = full.triggerValue = 1.f;
    full.grip = full.trigger = full.thumbTouch = full.triggerTouch = true;
    for (int f = 0; f < handrig::FingerCount; f++)
    {
        const float curl = fist ? grasp::pathCurl(CLAMP(0.f, targetCurl(full, rigFinger[f], false) * 5.f, 5.f)) : 0.f;
        for (float& j : pose.curl[f])
        {
            j = curl;
        }
    }
    const glm::vec3 handRot = basisAngles(
        anglesBasis(s.rot[hand]) * anglesBasis(weaponAngleOffsets(weapons::fistSlot(), mirrored)));
    const glm::mat4 rig    = rigPlacement(hand, s.pos[hand], handRot, mirrored, nullptr);
    const float     unit   = glm::length(glm::vec3{rig[0]});
    const glm::mat3 toHand = glm::transpose(held::axesFromAngles(&s.rot[hand][0], true));
    // The posed spheres (rig space) are the pose's and the rig's alone: the open and the closed hand's kept from the
    // last frame while both are the same (the settings unchanged), not posed again four times a frame.
    PosedSpheresMemo& memo = posedSpheresMemo.memos[static_cast<za::SizeT>(hand * 2 + (fist ? 1 : 0))];
    if (!memo.valid || memo.generation != handrig::generation() || ZA_MEMCMP(&memo.pose, &pose, sizeof(pose)) != 0)
    {
        grasp::posedSpheres(pose, memo.spheres);
        memo.valid      = true;
        memo.generation = handrig::generation();
        memo.pose       = pose;
    }
    const za::Vector<glm::vec4>& spheres = memo.spheres;
    for (const glm::vec4& sp : spheres)
    {
        const glm::vec3 w{rig * glm::vec4{glm::vec3{sp}, 1.f}};
        out.pushBack(glm::vec4{toHand * (w - s.pos[hand]), sp.w * unit});
    }
    return true;
}

// Grab reach from the fist (held::setFist): the closed empty hand, every frame; none without the jointed hand model
// (the server's old test).
void updateFist(const hands::State& s, int hand)
{
    za::Vector<glm::vec4>& local = scratch.fistSpheres;
    emptyHandSpheres(s, hand, true, local);
    held::setFist(hand, local);
}

namespace
{
// seat-shared: the console commands, registered once
bool gripFrameCommandRegistered = false; // (vr_grip_frame, vr_gear_status, vr_body_wrist_info: registered on the first call)
void gearStatus_f();

// vr_ghost_recoil_test's: the frames setupGhostHands saw a hand kicked by a shot's recoil since the last start, the
// ghost they would draw at most (its opacity) and the hand's distance from its measure (cm).
struct GhostRecoil
{
    int   frames{0};
    float maxAlpha{0.f};
    float maxApart{0.f};
};
// seat-shared: a test's own (one at a time)
GhostRecoil ghostRecoil;
// seat-shared: a test's own (one at a time)
GhostRecoil ghostRecoilIgnored; // (the "ignored" phase's, kept for the verdict)

// vr_ghost_recoil_test start | ignored | end: a shot's recoil brings no ghost hand out with vr_ghost_hands_ignore_recoil
// 1 (the frames since "start", kept by "ignored": the most opaque ghost under 0.02, drawn none) and does with it 0 (the
// frames since then, at "end": over 0.02, so the shot is strong enough to show one); "end" prints the verdict
// "vr_ghost_recoil_test: N passed, M failed". The script fires between (Misc/quakevr/ghost_recoil_test.sh).
void ghostRecoilTest_f()
{
    const char* step = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!ZA_STRCMP(step, "start"))
    {
        ghostRecoil = GhostRecoil{};
        return;
    }
    if (!ZA_STRCMP(step, "ignored"))
    {
        ghostRecoilIgnored = ghostRecoil;
        ghostRecoil        = GhostRecoil{};
        return;
    }
    testkit::Tally        t;
    constexpr const char* name = "vr_ghost_recoil_test";
    const GhostRecoil&    a    = ghostRecoilIgnored;
    const GhostRecoil&    b    = ghostRecoil;
    Con_Printf(
        "%s: recoil ignored: %d kicked frames, ghost %.3f at most (%.2f cm apart); counted: %d frames, ghost %.3f "
        "(%.2f cm)\n",
        name,
        a.frames,
        a.maxAlpha,
        a.maxApart,
        b.frames,
        b.maxAlpha,
        b.maxApart);
    t.check(a.frames > 0 && b.frames > 0, name, "a kicked hand seen in both phases");
    t.check(a.maxAlpha < 0.02f, name, va("recoil ignored: no ghost (opacity %.3f, want < 0.02)", a.maxAlpha));
    t.check(b.maxAlpha >= 0.02f, name, va("recoil counted: the same kick shows the ghost (opacity %.3f)", b.maxAlpha));
    t.verdict(name);
}

// The frames a hand held a body since vr_ghost_body_test start (or "hidden"): its ghost's opacity as measured (the
// most) and as drawn (the most: 0 while hidden).
struct GhostBody
{
    int   frames{0};
    float maxAlpha{0.f};
    float maxDrawn{0.f};
};
// seat-shared: a test's own (one at a time)
GhostBody ghostBody;
// seat-shared: a test's own (one at a time)
GhostBody ghostBodyHidden; // (the "hidden" phase's, kept for the verdict)
// seat-shared: a test's own (one at a time)
GhostBody ghostClimb; // (the same for climbing: vr_ghost_climb_test)
// seat-shared: a test's own (one at a time)
GhostBody ghostClimbHidden;
// seat-shared: a test's own (one at a time)
GhostBody ghostRec; // (the same while OBS records: vr_obsrec_test)
// seat-shared: a test's own (one at a time)
GhostBody ghostRecHidden;
// seat-shared: a test's own (one at a time)
bool obsRecDefaults{false}; // (vr_obsrec_test's "hidden" step: the options at their defaults)
// seat-shared: a test's own (one at a time)
bool obsRecClean{false}; // (... and Recording Mode on, debug markers hidden, while recording)

// vr_ghost_body_test start | hidden | end: a hand holding an enemy brings no ghost out with
// vr_ghost_hands_ignore_bodies 1 (the frames since "start", kept by "hidden": the hand drawn on the body far enough off
// its controller for a ghost, none drawn) and does with it 0 (the frames since then, at "end"); prints
// "vr_ghost_body_test: N passed, M failed". The script holds a grunt between (Misc/quakevr/ghost_body_test.sh).
void ghostBodyTest_f()
{
    const char* step = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!ZA_STRCMP(step, "start"))
    {
        ghostBody = GhostBody{};
        return;
    }
    if (!ZA_STRCMP(step, "hidden"))
    {
        ghostBodyHidden = ghostBody;
        ghostBody       = GhostBody{};
        return;
    }
    testkit::Tally        t;
    constexpr const char* name = "vr_ghost_body_test";
    const GhostBody&      a    = ghostBodyHidden;
    const GhostBody&      b    = ghostBody;
    Con_Printf("%s: hidden: %d frames holding a body, ghost %.3f measured, %.3f drawn; shown: %d frames, %.3f, %.3f\n",
               name,
               a.frames,
               a.maxAlpha,
               a.maxDrawn,
               b.frames,
               b.maxAlpha,
               b.maxDrawn);
    t.check(a.frames > 0 && b.frames > 0, name, "a hand held a body in both phases");
    t.check(a.maxAlpha >= 0.02f, name, va("held off its controller enough for a ghost (opacity %.3f)", a.maxAlpha));
    t.check(a.maxDrawn < 0.02f, name, va("No Ghost Holding Bodies on: none drawn (%.3f)", a.maxDrawn));
    t.check(b.maxDrawn >= 0.02f, name, va("off: the same hold shows it (%.3f)", b.maxDrawn));
    t.verdict(name);
}

// vr_obsrec_test start | hidden | end: clean recording (his note 2026-11-16): with OBS recording (vr_obsrec_as_if 1)
// and vr_obsrec_ghost_hands at its default (1) no ghost is drawn though one would be (the frames since "start"); with
// it 0, the same frames show it (since "hidden"). Also the other options' defaults and their effects while recording.
// Prints "vr_obsrec_test: N passed, M failed" (Misc/quakevr/obsrec_test.sh).
void obsRecTest_f()
{
    const char* step = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!ZA_STRCMP(step, "start"))
    {
        ghostRec = GhostBody{};
        return;
    }
    testkit::Tally        t;
    constexpr const char* name = "vr_obsrec_test";
    if (!ZA_STRCMP(step, "hidden"))
    {
        ghostRecHidden = ghostRec;
        ghostRec       = GhostBody{};
        // (while recording, every option at its default: checked here, before the script turns ghost hands' off)
        obsRecDefaults = true;
        for (const cvar_t* v : {&vr_obsrec_ghost_hands, &vr_obsrec_debug, &vr_obsrec_messages})
        {
            obsRecDefaults = obsRecDefaults && !ZA_STRCMP(v->default_string, "1") && !ZA_STRCMP(v->string, "1");
        }
        obsRecClean = recordingClean() && obs::hides(obs::Hide::Debug);
        return;
    }
    const GhostBody& a = ghostRecHidden;
    const GhostBody& b = ghostRec;
    Con_Printf("%s: hidden: %d frames recording, ghost %.3f measured, %.3f drawn; option off: %d frames, %.3f, %.3f\n",
               name,
               a.frames,
               a.maxAlpha,
               a.maxDrawn,
               b.frames,
               b.maxAlpha,
               b.maxDrawn);
    t.check(obsRecDefaults, name, "the clean recording options default on (ghost hands, debug markers, Recording Mode)");
    t.check(obsRecClean, name, "while recording: Recording Mode on, debug markers hidden");
    t.check(a.frames > 0 && b.frames > 0, name, "a ghost would show in both phases");
    t.check(a.maxAlpha >= 0.02f, name, va("held off its controller enough for a ghost (opacity %.3f)", a.maxAlpha));
    t.check(a.maxDrawn < 0.02f, name, va("OBS recording: no ghost drawn (%.3f)", a.maxDrawn));
    t.check(b.maxDrawn >= 0.02f, name, va("No Ghost Hands While Recording off: shown (%.3f)", b.maxDrawn));
    Cvar_SetValueQuick(&vr_obsrec_as_if, 0.f); // (the as-if flag off again: nothing hidden)
    t.check(!obs::hides(obs::Hide::GhostHands) && !recordingClean(), name, "not recording: nothing hidden");
    t.verdict(name);
}

// vr_ghost_climb_test start | hidden | end: as vr_ghost_body_test, a hand on a hold with vr_ghost_hands_ignore_climb 1,
// then 0 (Misc/quakevr/ghost_climb_test.sh).
void ghostClimbTest_f()
{
    const char* step = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!ZA_STRCMP(step, "start"))
    {
        ghostClimb = GhostBody{};
        return;
    }
    if (!ZA_STRCMP(step, "hidden"))
    {
        ghostClimbHidden = ghostClimb;
        ghostClimb       = GhostBody{};
        return;
    }
    testkit::Tally        t;
    constexpr const char* name = "vr_ghost_climb_test";
    const GhostBody&      a    = ghostClimbHidden;
    const GhostBody&      b    = ghostClimb;
    Con_Printf("%s: hidden: %d frames climbing, ghost %.3f measured, %.3f drawn; shown: %d frames, %.3f, %.3f\n",
               name,
               a.frames,
               a.maxAlpha,
               a.maxDrawn,
               b.frames,
               b.maxAlpha,
               b.maxDrawn);
    t.check(a.frames > 0 && b.frames > 0, name, "a hand on a hold in both phases");
    t.check(a.maxAlpha >= 0.02f, name, va("held off its controller enough for a ghost (opacity %.3f)", a.maxAlpha));
    t.check(a.maxDrawn < 0.02f, name, va("No Ghost Climbing on: none drawn (%.3f)", a.maxDrawn));
    t.check(b.maxDrawn >= 0.02f, name, va("off: the same hold shows it (%.3f)", b.maxDrawn));
    t.verdict(name);
}

// vr_still_grip_test: every weapon's grip hotspots over every pose of its model (frame by frame, as the firing
// animation plays): the hand on a still grip (the super nailgun's, hs1_still) follows nothing (the identity), the
// barrel's spin frames included; any other grip follows the animation as it did (gripMotion is animationMotion's).
void stillGripTest_f()
{
    testkit::Tally        t;
    constexpr const char* name  = "vr_still_grip_test";
    int                   spots = 0, stillSpots = 0;
    float                 stillWorst = 0.f, stillRaw = 0.f;
    bool                  others = true;
    for (int slot = 0; slot < weapons::numSlots; slot++)
    {
        const cvar_t* const id    = weapons::cvar(slot, Key::ID);
        qmodel_t* const     model = id && id->string && id->string[0] ? viewModel(id->string) : nullptr;
        if (!model || model->type != mod_alias)
        {
            continue;
        }
        const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(model));
        for (int i = 0; i < weapons::maxHotspots; i++)
        {
            const weapons::Hotspot h = weapons::hotspot(slot, i);
            if (h.type != weapons::HotspotType::Grip)
            {
                continue;
            }
            spots++;
            stillSpots += h.still;
            view::ViewEntity ve;
            ve.ent.model = model;
            ve.ent.scale = ENTSCALE_DEFAULT;
            const glm::vec3 at{hotspotFrame(ve.ent, false) * glm::vec4{h.pos, 1.f}};
            for (int f = 0; f < hdr->numframes; f++)
            {
                ve.ent.frame       = f;
                ve.ent.currentpose = ve.ent.previouspose = hdr->frames[f].firstpose;
                const glm::mat4 raw = animationMotion(ve, at), used = gripMotion(ve, h, at);
                const float     rawMoved  = glm::distance(glm::vec3{raw * glm::vec4{at, 1.f}}, at);
                const float     usedMoved = glm::distance(glm::vec3{used * glm::vec4{at, 1.f}}, at);
                if (h.still)
                {
                    stillWorst = za::max(stillWorst, usedMoved);
                    stillRaw   = za::max(stillRaw, rawMoved);
                }
                else if (used != raw)
                {
                    others = false;
                }
            }
        }
    }
    Con_Printf("%s: %d grip hotspots, %d still; a still grip's hand moves %.4f (the animation alone would: %.3f)\n",
               name,
               spots,
               stillSpots,
               stillWorst,
               stillRaw);
    t.check(stillSpots >= 1, name, "the super nailgun's grip is a still one");
    t.check(stillWorst == 0.f, name, va("its hand stays on the grip over every pose (%.4f)", stillWorst));
    t.check(stillRaw > 0.01f,
            name,
            va("the barrel's frames do move the grip's neighbourhood (%.3f), so this tests something", stillRaw));
    t.check(others, name, "every other grip follows the animation as before");
    t.verdict(name);
}

// Held props' grips (grip::setHandFrame): where the empty hand's palm and grip channel are in its frame (the move's
// place and angles), every frame; not measured without the jointed hand (the default hand's are used).
void gripFrame_f();
} // namespace

void updateGripFrame(const hands::State& s, int hand)
{
    if (!gripFrameCommandRegistered) // a test command (no init hook here)
    {
        gripFrameCommandRegistered = true;
        Cmd_AddCommand("vr_grip_frame", gripFrame_f);
        Cmd_AddCommand("vr_gear_status", gearStatus_f);
        Cmd_AddCommand("vr_body_wrist_info", wristInfo_f);
        Cmd_AddCommand("vr_powerup_info", powerupInfo_f);
        Cmd_AddCommand("vr_ghost_recoil_test", ghostRecoilTest_f);
        Cmd_AddCommand("vr_ghost_body_test", ghostBodyTest_f);
        Cmd_AddCommand("vr_ghost_climb_test", ghostClimbTest_f);
        Cmd_AddCommand("vr_obsrec_test", obsRecTest_f);
        Cmd_AddCommand("vr_still_grip_test", stillGripTest_f);
    }
    grip::HandFrame f;
    qmodel_t* const model = viewModel(handrig::modelName());
    glm::vec3       cp, cd;
    float           radius = 0.f;
    handrig::Pose   pose;
    if (s.valid && handrig::usable(model))
    {
        rigShifts(model, hand, pose);
        f.measured = grasp::gripChannel(pose, cp, cd, radius);
    }
    if (!f.measured)
    {
        gripfit::setHandRig(hand, nullptr, pose);
    }
    if (f.measured)
    {
        const bool      mirrored = hand == HAND_OFF;
        const glm::vec3 handRot  = basisAngles(
            anglesBasis(s.rot[hand]) * anglesBasis(weaponAngleOffsets(weapons::fistSlot(), mirrored)));
        const glm::mat4 rig    = rigPlacement(hand, s.pos[hand], handRot, mirrored, nullptr);
        const glm::mat3 toHand = glm::transpose(held::axesFromAngles(&s.rot[hand][0], true));
        const auto      point  = [&](const glm::vec3& p)
        { return toHand * (glm::vec3{rig * glm::vec4{p, 1.f}} - s.pos[hand]); };
        const auto dir = [&](const glm::vec3& d) { return glm::normalize(toHand * glm::vec3{rig * glm::vec4{d, 0.f}}); };
        f.palm          = point(grasp::palmCentre());
        f.palmNormal    = dir({0.f, 1.f, 0.f}); // the rig's palm faces +y (grasp::solve)
        f.channelPoint  = point(cp);
        f.channelDir    = dir(cd);
        f.channelRadius = radius * glm::length(glm::vec3{rig[0]});
        // The rig to the hand's frame, kept for the grip fit at a grab (vr_gripfit.hpp: the drawn hand posed there).
        glm::mat4 fromPos{1.f};
        fromPos[3]                = glm::vec4{-s.pos[hand], 1.f};
        const glm::mat4 rigToHand = glm::mat4{toHand} * fromPos * rig;
        gripfit::setHandRig(hand, &rigToHand, pose);
        // The palm's middle is inside the hand: out along its normal to its skin, where the open hand's spheres (the
        // grasp's) the normal passes through end, so that what rests on it rests on the skin, not in the palm.
        za::Vector<glm::vec4>& open = scratch.openSpheres;
        if (emptyHandSpheres(s, hand, false, open))
        {
            float skin = 0.f;
            for (const glm::vec4& sp : open)
            {
                const glm::vec3 d       = glm::vec3{sp} - f.palm;
                const float     along   = glm::dot(d, f.palmNormal);
                const float     across2 = glm::dot(d, d) - along * along;
                if (across2 < sp.w * sp.w)
                {
                    skin = za::max(skin, along + za::sqrt(sp.w * sp.w - across2));
                }
            }
            f.palm += f.palmNormal * skin;
        }
    }
    grip::setHandFrame(hand, f);
}

namespace
{
// vr_gear_status: what of the gear the view drew last (a test of vr_dead_hide_gear: dead, all hidden but the status
// bar; Debug > Reports > Gear). The worn gear: the holstered guns (with their magazines, wells, open super shotguns'
// parts and buttons), the holster sleeves, the ammo pouch and its grenades, the grenade pouch at the back, the
// flashlight and its cord, the wrist gadget and its straps, the body and its pauldrons.
void gearStatus_f()
{
    int guns = 0, sleeves = 0, gunParts = 0;
    for (int h = 0; h < HolsterCount; h++)
    {
        guns += entities().holster[h].visible ? 1 : 0;
        sleeves += entities().holsterSlot[h].visible ? 1 : 0;
        for (const view::ViewEntity* e :
             {&entities().holsterMag[h],
              &entities().holsterWell[h],
              &entities().holsterSsgFrame[h],
              &entities().holsterSsgBarrels[h],
              &entities().holsterButton[h],
              &entities().holsterFrontButton[h]})
        {
            gunParts += e->visible ? 1 : 0;
        }
    }
    int pouchRounds = 0, straps = 0, pauldrons = 0;
    for (const view::ViewEntity& e : entities().ammoPouchItem)
    {
        pouchRounds += e.visible ? 1 : 0;
    }
    for (int side = 0; side < 2; side++)
    {
        straps += entities().gadgetStrap[side].visible ? 1 : 0;
        pauldrons += (entities().pauldron[side].visible ? 1 : 0) + (entities().pauldronArm[side].visible ? 1 : 0);
    }
    Con_Printf(
        "gear: health %d, hidden for death %d; holstered guns %d (their parts %d), holster sleeves %d, ammo pouch %d "
        "(rounds %d), grenade pouch %d, flashlight %d (cord %d), wrist gadget %d (drawn %d, straps %d), body %d "
        "(pauldrons %d), status bar on a hand %d\n",
        cl.stats[STAT_HEALTH],
        body::gearHiddenForDeath() ? 1 : 0,
        guns,
        gunParts,
        sleeves,
        entities().ammoPouch.visible ? 1 : 0,
        pouchRounds,
        entities().pouch.visible ? 1 : 0,
        entities().flashlight.visible ? 1 : 0,
        flashlight::cordDrawn() ? 1 : 0,
        gadget::active() ? 1 : 0,
        entities().gadget.visible ? 1 : 0,
        straps,
        entities().body.visible ? 1 : 0,
        pauldrons,
        panel::statusBarOnHand() ? 1 : 0);
    // Each pair's guns drawn, of those it holds (vr_holster_weapons_draw_*).
    const auto pair = [](int left, int bodyLeft, char* out, int size)
    {
        const int drawn = (entities().holster[left].visible ? 1 : 0) + (entities().holster[left + 1].visible ? 1 : 0);
        int       held  = 0;
        for (int stat = bodyLeft; stat < bodyLeft + 2; stat++)
        {
            const qmodel_t* model = precachedModel(cl.stats[STAT_QVR_HOLSTERWEAPONMODEL0 + stat]);
            held += model && !isHandModel(model) ? 1 : 0;
        }
        q_snprintf(out, size, "%d of %d", drawn, held);
    };
    char hips[16], chest[16], back[16];
    pair(LeftHip, body::LeftHip, hips, sizeof(hips));
    pair(LeftUpper, body::LeftUpper, chest, sizeof(chest));
    pair(LeftShoulder, body::LeftShoulder, back, sizeof(back));
    Con_Printf(
        "gear: holstered guns drawn: hips %s, chest %s, shoulders %s (vr_holster_weapons_draw_hip %g, _upper %g, "
        "_shoulder %g)\n",
        hips,
        chest,
        back,
        vr_holster_weapons_draw_hip.value,
        vr_holster_weapons_draw_upper.value,
        vr_holster_weapons_draw_shoulder.value);
    // Each holster's gun as the view reads its stats (holsterStat): its model, clip and flags, and what of it is drawn
    // (the gun, its magazine, an open super shotgun's parts).
    constexpr const char* names[HolsterCount] = {"lhip", "rhip", "lupper", "rupper", "lshoulder", "rshoulder"};
    for (int h = 0; h < HolsterCount; h++)
    {
        const qmodel_t* model = precachedModel(holsterStat(h, STAT_QVR_HOLSTERWEAPONMODEL0));
        Con_Printf("gear: holster %s: %s clip %d flags %d; drawn %d, magazine %d, open parts %d\n",
                   names[h],
                   model ? model->name : "-",
                   holsterStat(h, STAT_QVR_HOLSTERWEAPONCLIP0),
                   holsterStat(h, STAT_QVR_HOLSTERWEAPONFLAGS0),
                   entities().holster[h].visible ? 1 : 0,
                   entities().holsterMag[h].visible ? 1 : 0,
                   entities().holsterSsgFrame[h].visible ? 1 : 0);
    }
}

// vr_grip_frame: the hands' grip frames (grip::HandFrame), for the default hand's (vr_grip.cpp defaultFrame).
void gripFrame_f()
{
    for (int hand = 1; hand >= 0; hand--)
    {
        const grip::HandFrame f = grip::handFrame(hand, hand == HAND_OFF, true);
        Con_Printf("grip frame %s%s: palm %.2f %.2f %.2f normal %.2f %.2f %.2f channel %.2f %.2f %.2f dir %.2f %.2f %.2f radius %.2f\n",
                   hand == HAND_MAIN ? "main" : "off",
                   f.measured ? "" : " (not measured: the default)",
                   f.palm.x,
                   f.palm.y,
                   f.palm.z,
                   f.palmNormal.x,
                   f.palmNormal.y,
                   f.palmNormal.z,
                   f.channelPoint.x,
                   f.channelPoint.y,
                   f.channelPoint.z,
                   f.channelDir.x,
                   f.channelDir.y,
                   f.channelDir.z,
                   f.channelRadius);
    }
}

// seat-shared: a debug readout (one at a time) (vr_debug_grasp_trace's counts and file)
FILE* graspTrace = nullptr; // vr_debug_grasp_trace's file (setupRigHand)

void noteIndexTip(int hand, const RigHand& rh)
{
    const hands::State& s = hands::current();
    if (!rh.drawn || !s.valid)
    {
        return;
    }
    glm::vec3 p[4];
    grasp::fingerPoints(rh.pose, handrig::Index, rh.pose.curl[handrig::Index], p);
    const glm::vec3 tip{rh.rigToWorld * glm::vec4{drawnInRig(rh, p[3]), 1.f}};
    glm::vec3       fwd, right, up;
    hands::angleVectors(s.rot[hand], fwd, right, up);
    const glm::vec3 d = tip - s.pos[hand];
    // (vrmenu3: the finger fully extended, its curls 0, for the menus' laser: it never moves with the curl.)
    constexpr float straightCurls[handrig::jointsPerFinger]{};
    grasp::fingerPoints(rh.pose, handrig::Index, straightCurls, p);
    const glm::vec3 e = glm::vec3{rh.rigToWorld * glm::vec4{drawnInRig(rh, p[3]), 1.f}} - s.pos[hand];
    indexTips()[hand] = {{glm::dot(d, fwd), glm::dot(d, right), glm::dot(d, up)},
                         host_framecount,
                         {glm::dot(e, fwd), glm::dot(e, right), glm::dot(e, up)}};
}

// setupRigHand's phases. What the palm's and the fingers' share of a frame read.
struct RigFrame
{
    int                            hand;
    RigHand&                       rh;
    const Held&                    held;
    const glm::mat4&               rigToWorld;
    view::ViewEntity&              ve;
    const weapons::ModelTransform& t;
    glm::vec3                      ts;
    const glm::vec3&               handRot;
    bool                           mirrored;
    bool                           brushing;
    float                          follow;
};

// A free hand brushing the other hand's weapon: its fingers' solve on it.
void solveBrush(int hand, RigHand& rh, bool brushing, const glm::mat4& rigToWorld, float k, const glm::vec3& ts)
{
    if (brushing)
    {
        QVR_PROFILE("hand brush");
        if (const grasp::Shape* shape = grasp::shapeOf(*rh.brushEnt, rh.brushEnt->frame))
        {
            // Solved again only once the hand has moved on it by Refit Threshold (vr_hand_fit_resolve), as a held
            // thing's grasp: steady, and cheap while the hand rests against it.
            const glm::mat4 inRig = glm::inverse(rigToWorld) * grasp::shapeToWorld(*rh.brushEnt, rh.brushMirrored);
            Grasp&          last  = rh.brushSolve;
            if (!rh.brushValid || !sameGrasp(last, rh.brushEnt->model, rh.brushEnt->frame, inRig, rh.pose, k * ts.x))
            {
                grasp::Settings settings;
                grasp::solve(rh.pose, *shape, inRig, settings, rh.brushValid ? &rh.brush : nullptr, last.solution);
                rh.brush      = last.solution;
                rh.brushValid = true;
                last.valid    = true;
                last.model    = rh.brushEnt->model;
                last.frame    = rh.brushEnt->frame;
                last.inRig    = inRig;
                for (int f = 0; f < handrig::FingerCount; f++)
                {
                    last.shift[f] = rh.pose.shift[f];
                }
                brushSolves[hand]++;
            }
            const grasp::Solution& solution = rh.brush;
            if (vr_debug_grasp.value)
            {
                Con_Printf("brush (%.2f s): %s hand on %s: solve %d, %.1f us, %d triangles; fingers",
                           vr_gametime,
                           hand == HAND_MAIN ? "main" : "off",
                           rh.brushEnt->model ? rh.brushEnt->model->name : "-",
                           brushSolves[hand],
                           solution.seconds * 1e6,
                           solution.triangles);
                for (const grasp::FingerStop& st : solution.finger)
                {
                    Con_Printf(" %s%.1f/%.1f/%.1f",
                               st.startsInside ? "in "
                               : st.fromClosed ? "out "
                               : st.met        ? "on "
                                               : "- ",
                               st.stop[0],
                               st.stop[1],
                               st.stop[2]);
                }
                Con_Printf("\n");
            }
        }
        else
        {
            rh.brushValid = false;
        }
    }
    else
    {
        rh.brushValid = false;
    }
}

// The palm eased flush on what it holds.
void placePalm(const RigFrame& rf)
{
    RigHand&                       rh         = rf.rh;
    const glm::mat4&               rigToWorld = rf.rigToWorld;
    view::ViewEntity&              ve         = rf.ve;
    const weapons::ModelTransform& t          = rf.t;
    const glm::vec3&               ts         = rf.ts;
    const glm::vec3&               handRot    = rf.handRot;
    const bool                     mirrored   = rf.mirrored;
    const float                    follow     = rf.follow;
    const glm::vec3                palmTarget = rh.grasp.valid ? rh.grasp.solution.palm : glm::vec3{0.f};
    const glm::quat turnTarget = rh.grasp.valid ? rh.grasp.solution.palmTurn : glm::quat{1.f, 0.f, 0.f, 0.f};
    rh.palm += (palmTarget - rh.palm) * follow;
    rh.turn = glm::normalize(glm::slerp(rh.turn, turnTarget, follow));
    if (glm::length(rh.palm) > 1e-4f || glm::angle(rh.turn) > 1e-4f)
    {
        const glm::mat3 q      = glm::mat3_cast(rh.turn);
        const glm::vec3 c      = grasp::palmCentre();
        const glm::mat3 l      = glm::mat3{rigToWorld} / ts.x; // R * [mirror] * k
        const glm::vec3 offset = t.active ? t.offset : glm::vec3{0.f};
        const glm::vec3 o{ve.ent.origin[0], ve.ent.origin[1], ve.ent.origin[2]};
        const glm::vec3 moved = o + l * offset + l * (ts.x * (c + rh.palm - q * c)) - l * (q * offset);
        glm::vec3       f, r, u;
        hands::angleVectors(handRot, f, r, u);
        const glm::mat3 mirror{1.f, 0.f, 0.f, 0.f, mirrored ? -1.f : 1.f, 0.f, 0.f, 0.f, 1.f};
        const glm::mat3 turned = glm::mat3{f, -r, u} * mirror * q * mirror;
        const glm::vec3 a      = hands::anglesFromVectors(glm::normalize(turned[0]), glm::normalize(turned[2]));
        for (int i = 0; i < 3; i++)
        {
            ve.ent.origin[i] = moved[i];
        }
        ve.ent.angles[0] = -a.x;
        ve.ent.angles[1] = a.y;
        ve.ent.angles[2] = a.z;
    }
}

// A finger's curls: wrapping what the hand holds, set by hand, the controller's, brushing; out of walls; eased.
// (ropes14, his VR note 2026-11-23: "give me some ways to tweak it ... based on the thickness of the pole") How much of
// the gripping thumb's tweaks (vr_rope_thumb_curl, _opposition, _swing, _lift, _shift_*) a hand on a climbable rope or
// pole of `held`'s thickness takes: 0 under vr_rope_thumb_from, 1 from vr_rope_thumb_to, eased between; 0 off a rope.
[[nodiscard]] float ropeThumbShare(const Held& held)
{
    if (held.ropeThick <= 0.f)
    {
        return 0.f;
    }
    const float from = vr_rope_thumb_from.value, to = vr_rope_thumb_to.value;
    if (to <= from)
    {
        return held.ropeThick >= from ? 1.f : 0.f;
    }
    const float x = za::clamp((held.ropeThick - from) / (to - from), 0.f, 1.f);
    return x * x * (3.f - 2.f * x);
}

void poseFinger(const RigFrame& rf, int f)
{
    const int        hand       = rf.hand;
    RigHand&         rh         = rf.rh;
    const Held&      held       = rf.held;
    const glm::mat4& rigToWorld = rf.rigToWorld;
    const bool       brushing   = rf.brushing;
    const float      follow     = rf.follow;
    const float      curl       = fingerFrames()[hand][rigFinger[f]];
    const float      bias       = fingerBias()[hand][rigFinger[f]];
    float            target[handrig::jointsPerFinger];
    // Set by hand: the finger stops at its curl, as a solved finger stops on what it holds.
    grasp::FingerStop manualStop;
    if (held.manual)
    {
        manualStop.met = true;
        for (float& j : manualStop.stop)
        {
            j = 4.f * held.manualCurl[f];
        }
    }
    const grasp::FingerStop* stop = held.manual ? &manualStop : rh.grasp.valid ? &rh.grasp.solution.finger[f] : nullptr;
    if (stop)
    {
        grasp::curls(*stop, curl, engagement(curl), target);
        if (f == handrig::Index && held.trigger)
        {
            // The trigger finger pulls as the trigger is pulled, past where it met the weapon (the trigger
            // gives): from its stop (or the controller's curl, if less) towards a trigger pull's hook.
            const float pull = CLAMP(0.f, curl / 5.f, 1.f);
            for (int j = 0; j < handrig::jointsPerFinger; j++)
            {
                target[j] = za::fmax(target[j], za::fmin(stop->stop[j], curl) + pull * triggerPull[j]);
            }
        }
        // (ropes14) a rope's thumb: its curl tweak by the thickness (ropeThumbShare)
        const float ropeCurl = f == handrig::Thumb ? vr_rope_thumb_curl.value * ropeThumbShare(held) : 0.f;
        for (float& t : target)
        {
            t = CLAMP(0.f, t + 4.f * bias + ropeCurl, 4.f); // the weapon's finger tweak, on top of the wrap
        }
    }
    else
    {
        for (float& t : target)
        {
            t = rigCurl(hand, rigFinger[f]);
        }
        // Brushing the other hand's weapon: a finger closing onto it stops on its surface (it rests there, as far as
        // the controller closes it); one in it open bends out of it, closing to where it is clear; one in it at every
        // curl is left, and pushes the hand out instead (pushOut). Eased in and out as any change of the fingers.
        if (brushing && rh.brushValid)
        {
            const grasp::FingerStop& st = rh.brush.finger[f];
            rh.brushStuck[f]            = st.startsInside;
            if (st.startsInside && rh.brushHeld[f])
            {
                // In it at every curl (the hand gone deeper): kept as it was last (not back to the controller's
                // curl, into the weapon), while the hand is pushed out by its tip.
                for (int j = 0; j < handrig::jointsPerFinger; j++)
                {
                    target[j] = rh.brushHold[f][j];
                }
            }
            else if (!st.startsInside && (st.met || st.fromClosed))
            {
                for (int j = 0; j < handrig::jointsPerFinger; j++)
                {
                    target[j] = st.fromClosed ? st.stop[j] : za::fmin(grasp::pathCurl(target[j]), st.stop[j]);
                }
            }
            if (!st.startsInside)
            {
                za::copy(target, target + handrig::jointsPerFinger, rh.brushHold[f]);
                rh.brushHeld[f] = true;
            }
        }
        else
        {
            rh.brushHeld[f] = false;
        }
    }
    // revfingers (his request 2026-12-05): the heavy revolver spinning round the trigger finger, the grip out of the
    // palm: the other fingers and the thumb ease off it to a relaxed curl (the index stays in the guard, the pivot),
    // and close on it again as it comes home (revspin::handOpen, eased in game time). On top of his grips and poses
    // (not edited); the curls drawn are sent (VrDrawnHand): the other players see the hand open too.
    if (const float open = f == handrig::Index ? 0.f : revspin::handOpen(hand); open > 0.f)
    {
        const float relaxed = za::clamp(vr_revolver_twirl_hand_relaxed.value, 0.f, 4.f);
        for (float& t : target)
        {
            t += (relaxed - t) * open;
        }
    }
    // revspin2 (his note vrtesthall 16-35-09): the index bent a little in the guard while it spins (its own slider),
    // eased in and out with the hand's opening; the other fingers and the thumb moving out of the spinning gun's way
    // (the curl nearest the open pose that clears the gun as drawn), blended over the open pose by the strength.
    if (f == handrig::Index)
    {
        float bend = 0.f;
        if (const float w = revspin::indexBend(hand, bend); w > 0.f)
        {
            for (float& t : target)
            {
                t += (bend - t) * w;
            }
        }
    }
    else if (const float w = revspin::dodgeWeight(hand); w > 0.f && held.weapon && held.ent && revspin::spinning(hand))
    {
        if (const grasp::Shape* gun = heldShape(held, held.frame))
        {
            float dodge[handrig::jointsPerFinger];
            za::copy(target, target + handrig::jointsPerFinger, dodge);
            dodgeSpinningGun(rh, f, rigToWorld, *gun, heldToWorld(held), dodge);
            float pose = 0.f, found = 0.f, drawn = 0.f;
            for (int j = 0; j < handrig::jointsPerFinger; j++)
            {
                pose += target[j];
                found += dodge[j];
                target[j] += (dodge[j] - target[j]) * w;
                drawn += target[j];
            }
            constexpr float n = handrig::jointsPerFinger;
            revspin::noteDodge(hand, f, pose / n, found / n, drawn / n);
        }
    }
    // Into a wall (vr_hand_walls): bent (curled, all its joints alike) as little as keeps it out: the lines from
    // the knuckle through its joints to its tip clear of the world's geometry.
    if (vr_hand_walls.value)
    {
        bendOutOfWalls(rh, f, rigToWorld, target);
    }
    for (int j = 0; j < handrig::jointsPerFinger; j++)
    {
        float& c = rh.joints[f][j];
        c += (target[j] - c) * follow;
        rh.pose.curl[f][j] = c;
    }
}

// vr_debug_grasp_trace's line a frame.
void traceGrasp(int hand, const RigHand& rh, const view::ViewEntity& ve, const glm::mat4& motion)
{
    FILE*& trace = graspTrace;
    if (!vr_debug_grasp_trace.value && trace)
    {
        fclose(trace);
        trace = nullptr;
    }
    if (static_cast<int>(vr_debug_grasp_trace.value) & (hand == HAND_MAIN ? 1 : 2))
    {
        // One line a frame: the time, the solves so far, whether a grasp holds, the 15 joints, the thumb's
        // metacarpal turn (degrees), the palm's move (rig units) and turn (degrees), and where the hand is.
        za::String line = va("gt %d %.4f %d %d", hand, cl.time, graspSolves[hand], rh.grasp.valid ? 1 : 0);
        for (int f = 0; f < handrig::FingerCount; f++)
        {
            for (int j = 0; j < handrig::jointsPerFinger; j++)
            {
                line += va(" %.3f", rh.pose.curl[f][j]);
            }
        }
        line += va(" %.2f %.3f %.3f %.3f %.2f %.2f %.2f %.2f",
                   glm::degrees(glm::angle(rh.pose.metacarpal)),
                   rh.palm.x,
                   rh.palm.y,
                   rh.palm.z,
                   glm::degrees(glm::angle(rh.turn)),
                   ve.ent.origin[0],
                   ve.ent.origin[1],
                   ve.ent.origin[2]);
        // What it holds, relative to the grasp's: turned (degrees; the largest of its axes') and moved (hand units).
        float turned = 0.f, moved = 0.f;
        if (rh.grasp.valid)
        {
            moved = glm::distance(glm::vec3{rh.inRig[3]}, glm::vec3{rh.grasp.inRig[3]});
            for (int c = 0; c < 3; c++)
            {
                const glm::vec3 a = glm::normalize(glm::vec3{rh.inRig[c]}),
                                b = glm::normalize(glm::vec3{rh.grasp.inRig[c]});
                turned            = za::fmax(turned, glm::degrees(za::acos(CLAMP(-1.f, glm::dot(a, b), 1.f))));
            }
        }
        // The firing animation's motion at the hand: moved (world units), turned (degrees).
        const glm::vec3 at{ve.ent.origin[0], ve.ent.origin[1], ve.ent.origin[2]};
        line += va(" %.3f %.4f %d %.3f %.2f %d %.3f\n",
                   turned,
                   moved,
                   twohand::helping(hand) ? 1 : 0,
                   glm::distance(glm::vec3{motion * glm::vec4{at, 1.f}}, at),
                   glm::degrees(glm::angle(glm::quat_cast(glm::mat3{motion}))),
                   entities().weapon[hand].ent.frame,
                   glm::length(rh.pushed));
        if (!trace)
        {
            trace = fopen(va("%s/grasp_trace.txt", com_gamedir), "w");
        }
        if (trace)
        {
            fputs(line.cStr(), trace);
            fflush(trace);
        }
    }
}

// (ropehand, his VR note 2026-12-04: walking or turning with a carried rope, "the hand pose gets out of sync with the
// rope and it gets into a weird, unnatural pose") A carried loose rope is drawn through the fist's grip channel as the
// hand is drawn (climbrope::shownOf); what the fingers wrap is put there too, in the hand's own frame as placed this
// frame. ropeHeld took the rope as drawn at the frame's start, through the fist's last place: a frame's walk (0.8
// units), smooth turn (2.2) or snap turn (19) off the hand, so the fingers were solved afresh every frame round a rope
// that wasn't in them (their curls jumping up to 0.6 a frame). Now the same place in the hand every frame: the grip is
// solved once and kept.
void carriedInFist(const handrig::Pose& pose, const glm::mat4& rigToWorld, Held& held)
{
    glm::vec3 cp, cd;
    float     radius = 0.f;
    if (!grasp::gripChannel(pose, cp, cd, radius))
    {
        return;
    }
    const glm::mat3 m{rigToWorld};
    const glm::vec3 up = m * cd;
    glm::vec3       x  = m * glm::vec3{0.f, 1.f, 0.f}; // (the palm's normal, square to the channel: fixed in the hand)
    x -= up * (glm::dot(x, up) / za::fmax(glm::dot(up, up), 1e-12f));
    if (glm::length(up) < 1e-6f || glm::length(x) < 1e-6f)
    {
        return;
    }
    const glm::vec3 z = glm::normalize(up);
    x                 = glm::normalize(x);
    held.toWorld      = glm::mat4{glm::vec4{x, 0.f},
                                  glm::vec4{glm::cross(z, x), 0.f},
                                  glm::vec4{z, 0.f},
                                  rigToWorld * glm::vec4{cp, 1.f}};
}

void setupRigHand(int hand, const glm::vec3& pos, const glm::vec3& handRot, bool mirrored, bool hide, Held held, const glm::mat4& motion)
{
    QVR_PROFILE("rig hand");
    RigHand& rh           = rigHands()[hand];
    rh.drawn              = false;
    qmodel_t* const model = viewModel(handrig::modelName());
    if (!handrig::usable(model))
    {
        entities().hand[hand].visible = false;
        return;
    }

    const weapons::ModelTransform t  = weapons::modelTransform(model);
    const float                   k  = t.active ? t.k : 1.f;
    const glm::vec3               ts = t.active ? t.scale : glm::vec3{1.f};
    rigShifts(model, hand, rh.pose);
    rh.pose.metacarpal = glm::quat{1.f, 0.f, 0.f, 0.f};
    // (ropes14) A rope's thumb: its base moved by the tweak (before the solve: the thumb closes from there).
    const float ropeThumb = ropeThumbShare(held);
    rh.pose.shift[handrig::Thumb] += glm::vec3{vr_rope_thumb_shift_x.value,
                                               vr_rope_thumb_shift_y.value,
                                               vr_rope_thumb_shift_z.value} *
                                     ropeThumb;

    view::ViewEntity& ve         = entities().hand[hand];
    const glm::mat4   rigToWorld = rigPlacement(hand, pos, handRot, mirrored, &ve);
    if (held.ropeCarried)
    {
        carriedInFist(rh.pose, rigToWorld, held); // (ropehand: the rope where the fist is now)
    }

    // The fingers: the controller's curls (as the six models'), or wrapping what the hand holds, or set by hand (the
    // weapon's or the hotspot's Fingers: Manual: no solve).
    if (held.manual)
    {
        rh.grasp.valid = false;
        rh.inRig       = held.ent ? glm::inverse(rigToWorld) * heldToWorld(held) : glm::mat4{1.f};
    }
    else
    {
        updateGrasp(hand, held, rigToWorld, k * ts.x);
    }
    rh.held       = held;
    rh.rigToWorld = rigToWorld;

    // A free hand brushing the other hand's weapon (pushOut noted it): its fingers closed onto it from open (the
    // grasp's solve, the palm where it is), to rest on it or bend out of it (below).
    const bool brushing = rh.brushEnt && !held.ent && !held.manual;
    solveBrush(hand, rh, brushing, rigToWorld, k, ts);
    for (bool& stuck : rh.brushStuck)
    {
        stuck = false;
    }
    const double now = cl.time;
    const float  dt  = rh.jointsTime >= 0.0 ? static_cast<float>(CLAMP(0.0, now - rh.jointsTime, 0.1)) : 1.f;
    rh.jointsTime    = now;

    // The palm flush on what it holds: the drawn hand eased there (and back) over about a tenth of a second.
    // The palm turned to face the surface it holds (round its middle) and moved flush on it: the rig drawn as
    //   rigToWorld * T(centre + move) * turn * T(-centre),
    // as an entity: its angles R' = R * turn (mirrored as the hand is), its origin to match.
    // Every change of the grasp (a new solve, the controller's curls) is eased in over vr_hand_fit_blend seconds
    // (95% of the way: an exponential approach, a third of it the time constant): no jumps between poses.
    const float    blend  = za::fmax(vr_hand_fit_blend.value, 0.f);
    const float    follow = blend > 0.f ? 1.f - za::exp(-dt * 3.f / blend) : 1.f;
    const RigFrame rf{hand, rh, held, rigToWorld, ve, t, ts, handRot, mirrored, brushing, follow};
    placePalm(rf);
    for (int f = 0; f < handrig::FingerCount; f++)
    {
        poseFinger(rf, f);
    }
    // The thumb turns across the palm (opposition) as the grasp found, as far as it closes.
    const float w = CLAMP(0.f, fingerFrames()[hand][FingerThumb] / 3.f, 1.f);
    // Set by hand: across the palm by its share of 45 degrees (the solver's widest opposition), about the same axis.
    const glm::quat manualThumb = glm::angleAxis(glm::radians(45.f * held.manualThumbAcross), glm::vec3{-1.f, 0.f, 0.f});
    const bool brushThumb = brushing && rh.brushValid && !rh.brush.finger[handrig::Thumb].startsInside &&
                            (rh.brush.finger[handrig::Thumb].met || rh.brush.finger[handrig::Thumb].fromClosed);
    glm::quat thumbTarget = held.manual      ? glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, manualThumb, w)
                            : rh.grasp.valid ? glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, rh.grasp.solution.thumbTurn, w)
                            : brushThumb     ? rh.brush.thumbTurn
                                             : glm::quat{1.f, 0.f, 0.f, 0.f};
    // (pressthumb: flat play's open palm at a wall button, its thumb spread from the index finger: vr_flatpress.cpp.)
    if (const float spread = !otherSubject && !held.manual && !rh.grasp.valid && flatplay::active()
                                 ? flatpress::thumbShare(hand)
                                 : 0.f;
        spread > 0.f)
    {
        thumbTarget = glm::slerp(thumbTarget, flatpress::thumbSpread(), spread);
    }
    rh.thumb           = glm::normalize(glm::slerp(rh.thumb, thumbTarget, follow));
    rh.pose.metacarpal = rh.thumb;
    if (ropeThumb > 0.f)
    {
        // (ropes14) A rope's thumb: its base turned by the tweaks, in the palm's frame (the grasp's turns' axes).
        rh.pose.metacarpal = glm::normalize(
            grasp::thumbTurn(vr_rope_thumb_opposition.value * ropeThumb,
                             vr_rope_thumb_swing.value * ropeThumb,
                             vr_rope_thumb_lift.value * ropeThumb) *
            rh.thumb);
    }

    // The weapon's firing animation moves the hand (and so the arm) with it.
    if (motion != glm::mat4{1.f})
    {
        glm::vec3 o{ve.ent.origin[0], ve.ent.origin[1], ve.ent.origin[2]};
        glm::vec3 a{-ve.ent.angles[0], ve.ent.angles[1], ve.ent.angles[2]};
        movePose(motion, o, a);
        for (int i = 0; i < 3; i++)
        {
            ve.ent.origin[i] = o[i];
        }
        ve.ent.angles[0] = -a.x;
        ve.ent.angles[1] = a.y;
        ve.ent.angles[2] = a.z;
        rh.rigToWorld    = motion * rh.rigToWorld;
    }
    // Posed, skinned and placed as every player's jointed hand is (view::drawHand), where the solve put it.
    view::HandDraw hd;
    hd.shown    = !hide;
    hd.origin   = vec3Of(ve.ent.origin);
    hd.angles   = vec3Of(ve.ent.angles);
    hd.mirrored = mirrored;
    hd.skin     = 0;
    hd.pose     = &rh.pose;
    hd.posed    = &rh.posed;
    hd.bones    = rh.skin.data();
    (void)view::drawHand(hd, ve);
    if (vr_debug_hand_bones.value)
    {
        float m[16];
        render::entityMatrix(ve.ent, mirrored, ENTSCALE_DEFAULT, glm::vec3{0.f}, m);
        rh.drawnToWorld = glm::make_mat4(m);
    }
    traceGrasp(hand, rh, ve, motion);
    ve.zeroBlend = 0.f;
    rh.drawn     = ve.visible;
    // solveHands also draws other players here. Only our own fingertips belong in the controller frame
    // used by the menu laser and the wrist gadget.
    if (!otherSubject)
    {
        noteIndexTip(hand, rh);
    }
}
} // namespace

// The middle of the palm of the jointed hand drawn at (`pos`, `handRot`), before the palm's fit; `pos` if the jointed
// hand isn't there.
[[nodiscard]] glm::vec3 palmAt(int hand, const glm::vec3& pos, const glm::vec3& handRot, bool mirrored)
{
    if (!handrig::usable(viewModel(handrig::modelName())))
    {
        return pos;
    }
    return glm::vec3{rigPlacement(hand, pos, handRot, mirrored, nullptr) * glm::vec4{grasp::palmCentre(), 1.f}};
}

// Round 21, third pass: a drawn hand (at `pos`, `handRot`) moved by `p` and turned by `a` (pitch up, yaw left, roll;
// degrees) in the frame of the angles `frameRot` (x forward, y left, z up), turned about its palm's middle. The values
// are as for the main hand's frame; `mirror`: as the off hand's (y, yaw and roll the other way).
void moveDrawnHand(int              hand,
                   bool             mirrored,
                   const glm::vec3& frameRot,
                   glm::vec3        p,
                   glm::vec3        a,
                   bool             mirror,
                   glm::vec3&       pos,
                   glm::vec3&       handRot)
{
    if (p == glm::vec3{0.f} && a == glm::vec3{0.f})
    {
        return;
    }
    if (mirror)
    {
        p.y = -p.y;
        a.y = -a.y;
        a.z = -a.z;
    }
    const glm::mat3 frame = anglesBasis(frameRot);
    const glm::vec3 pivot = palmAt(hand, pos, handRot, mirrored);
    const glm::mat3 turn  = frame * anglesBasis({-a.x, a.y, a.z}) * glm::transpose(frame);
    handRot               = basisAngles(turn * anglesBasis(handRot));
    pos                   = pivot + turn * (pos - pivot) + frame * p;
}

namespace
{
// Round 21, third pass: where a weapon is in the rig of the hand holding it (`hand`: its own), or of the hand holding it
// by the hotspot `spot` (the other), as the settings put them, worked out with the holding hand at the origin,
// unturned (Held::canonical). The same steps as the drawn hands', at that pose.
[[nodiscard]] glm::mat4 canonicalOwnGrip(int hand, int slot, qmodel_t* model, bool offset = true, float flip = 0.f);
[[nodiscard]] glm::mat4 canonicalHotspotGrip(
    int                     hand,
    int                     otherSlot,
    qmodel_t*               model,
    const weapons::Hotspot& spot,
    bool                    offset = true,
    float                   flip   = 0.f);
} // namespace

// The turn of a helping hand on the weapon in the other hand (`other`), from a hotspot's angles (as for the off hand
// helping): the weapon's fixed-hand angles for a grip; a cup, the holding hand's own turn. Carried rigidly by the
// weapon (attachedTurn).
[[nodiscard]] glm::vec3 helpingTurn(const glm::vec3& holderRot, int holder, int hand, int otherSlot, bool cup, const glm::vec3& spotAngles)
{
    const int  other    = 1 - hand;
    const bool mirrored = hand == HAND_OFF;
    glm::vec3 offsets = cup ? glm::vec3{0.f}
                            : weapons::vec(otherSlot, Key::TwoHFixedHandPitch, Key::TwoHFixedHandYaw, Key::TwoHFixedHandRoll);
    offsets += spotAngles;
    if (!mirrored)
    {
        offsets.y = -offsets.y;
        offsets.z = -offsets.z;
    }
    if (cup)
    {
        offsets += weaponAngleOffsets(weapons::fistSlot(), mirrored); // the hand's own, as the holding hand's
    }
    // (Held reversed: the hand on its hotspot turned with it, the same hold on the turned weapon: the flip grip. Mirrored, flipgrip2:
    // turned as the holding hand, as upright, knuckles out; its place mirrored along the handle, flipSpot.)
    const float flip = holder >= 0 ? drawnFlip(holder) : 0.f;
    return attachedTurn(holderRot, otherSlot, other == HAND_OFF, offsets, holder, flipMirrored(otherSlot, flip) ? 0.f : flip);
}

// The flip grip's two-handed hold, mirrored (flipgrip2; his note 2026-11-15: reversed, the other hand's hotspot was
// below the hand and the hand on it had its knuckles towards him, the wrist bent past a half turn). Upright, the
// holding fist on the handle and the other fist below it (towards the pommel), both thumbs towards the blade, knuckles
// out. Reversed the holding hand stays as it was (only the weapon turns, half round about the fist's own middle:
// reverseTurn), so the blade now leaves the fist on the little finger's side and the pommel is above. The other hand
// holds the same handle the same way the holding hand does (thumb up, now towards the pommel, knuckles out): its turn
// relative to the holding hand is the upright one (h0); turned half round with the weapon (G h0), its thumb pointed
// down and its knuckles in. Its fist keeps its place across the handle (the handle's line is the same line, through
// both fists) and its place along it is mirrored about the holding fist: below by d upright, above by d reversed. The
// fist's middle is its palm's (palmAt), the hand's point (the hotspot) off it; the point moves with the fist: by -2
// ((palm - pivot) . a) a.
bool flipSpot(int hand, int slot, qmodel_t* model, const weapons::Hotspot& h, glm::vec3& qUp, glm::vec3& delta)
{
    glm::vec3 axis, pivot;
    if (!model || slot < 0 || !weapons::isGripType(h.type) || !handleLine(slot, axis, pivot))
    {
        return false;
    }
    const bool       mirrored = hand == HAND_OFF;
    const int        helper   = 1 - hand;
    const glm::vec3  zero{0.f};
    view::ViewEntity weapon;
    const glm::vec3  wt = weaponTurn(zero, slot, mirrored);
    place(weapon, model, zero, {-wt.x, wt.y, wt.z}, 0, mirrored);
    qUp            = glm::vec3{hotspotFrame(weapon.ent, mirrored) * glm::vec4{h.pos, 1.f}};
    const bool cup = h.type == weapons::HotspotType::Cup;
    const glm::vec3 palm = cup ? qUp
                               : palmAt(helper, qUp, helpingTurn(zero, -1, helper, slot, false, h.angles), helper == HAND_OFF);
    if (mirrored)
    {
        axis.y  = -axis.y;
        pivot.y = -pivot.y;
    }
    const glm::vec3 o    = weaponAngleOffsets(slot, mirrored);
    const glm::mat3 turn = anglesBasis(glm::vec3{-o.x, o.y, o.z});
    const glm::vec3 a    = glm::normalize(turn * axis);
    delta                = (-2.f * glm::dot(palm - turn * pivot, a)) * a;
    return true;
}

namespace
{
glm::mat4 canonicalOwnGrip(int hand, int slot, qmodel_t* model, bool offset, float flip)
{
    const bool       mirrored = hand == HAND_OFF;
    const glm::vec3  zero{0.f};
    view::ViewEntity weapon;
    const glm::vec3 wt = weaponTurn(zero, slot, mirrored, flip); // (the reverse grip's turn and move: the weapon's, the hand stays)
    place(weapon, model, reverseShift(slot, mirrored, flip, zero), {-wt.x, wt.y, wt.z}, 0, mirrored);
    glm::vec3 pos{0.f};
    glm::vec3 handRot = attachedTurn(zero, slot, mirrored, weaponAngleOffsets(weapons::fistSlot(), mirrored));
    if (offset)
    {
        moveDrawnHand(hand,
                      mirrored,
                      attachedTurn(zero, slot, mirrored, zero),
                      weapons::vec(slot, Key::HandOnlyX, Key::HandOnlyY, Key::HandOnlyZ),
                      weapons::vec(slot, Key::HandOnlyPitch, Key::HandOnlyYaw, Key::HandOnlyRoll),
                      mirrored,
                      pos,
                      handRot);
    }
    return glm::inverse(rigPlacement(hand, pos, handRot, mirrored, nullptr)) * grasp::shapeToWorld(weapon.ent, mirrored);
}

// `flip`: the other hand holding it that much reversed: the mirrored hold's (flipSpot; vr_revgrip_2h_mirror), else as
// upright (the hand turned with the weapon: the same hold on it).
glm::mat4 canonicalHotspotGrip(int hand, int otherSlot, qmodel_t* model, const weapons::Hotspot& spot, bool offset, float flip)
{
    const int        other    = 1 - hand;
    const bool       mirrored = hand == HAND_OFF, otherMirrored = other == HAND_OFF;
    const glm::vec3  zero{0.f};
    glm::vec3        qUp, delta;
    const bool       flipped = flipMirrored(otherSlot, flip) && flipSpot(other, otherSlot, model, spot, qUp, delta);
    view::ViewEntity weapon;
    const glm::vec3  wt = weaponTurn(zero, otherSlot, otherMirrored, flipped ? flip : 0.f);
    place(weapon, model, flipped ? reverseShift(otherSlot, otherMirrored, flip, zero) : zero, {-wt.x, wt.y, wt.z}, 0, otherMirrored);
    const bool      cup     = spot.type == weapons::HotspotType::Cup;
    glm::vec3       handRot = helpingTurn(zero, -1, hand, otherSlot, cup, spot.angles);
    const glm::vec3 point   = flipped ? qUp + delta * reverseEased(flip) + reverseTweak(otherSlot, otherMirrored, flip)
                                      : glm::vec3{hotspotFrame(weapon.ent, otherMirrored) * glm::vec4{spot.pos, 1.f}};
    glm::vec3       pos     = cup ? point - palmAt(hand, zero, handRot, mirrored) : point;
    if (offset)
    {
        moveDrawnHand(hand,
                      mirrored,
                      attachedTurn(zero, otherSlot, otherMirrored, zero),
                      flipped ? flipVisualPos(otherSlot, flip, spot.visualPos) : spot.visualPos,
                      spot.visualAngles,
                      otherMirrored,
                      pos,
                      handRot);
    }
    return glm::inverse(rigPlacement(hand, pos, handRot, mirrored, nullptr)) *
           grasp::shapeToWorld(weapon.ent, otherMirrored);
}

// ----------------------------------------------------------------------------
// A weapon lying about taken by a hotspot (vr_weapon_grab_hotspots, NOTES.md vrfiringrange_2026-10-01_11-30-28): an
// empty hand gripping a weapon on the floor nearer one of its grip or blade hotspots than its handle (a chainsaw by its
// front handle, a crowbar or a sword by its bar or blade) carries it by that hotspot, as the hand-off leaves a weapon
// (vr_twohand.cpp): hanging from the hand as if the other hand had held its handle and let go, until a hand takes its
// handle. Not a cup (the two-handed pistol grip's: the hand round the other's), and not a force grab's catch (QC: the
// handle, to use it).

constexpr float groundSpotReachCm = 15.f; // how far from the hand a hotspot may be, nearer than the handle, to be taken
// A hotspot this near the handle is the handle (a sword's or a crowbar's second hand on its grip): taken by the handle.
constexpr float groundSpotFromHandleCm = 10.f;
} // namespace

// Where hotspot `h` of a weapon of `slot` lying as `e` is: a grip's point; a blade's zone (from `a` to `b`, shares of
// the way from its handle to its tip; `a` == `b` for a grip). False for none or a cup.
[[nodiscard]] bool groundHotspotZone(const entity_t& e, int slot, const weapons::Hotspot& h, glm::vec3& a, glm::vec3& b)
{
    if (h.type == weapons::HotspotType::Grip)
    {
        a = b = glm::vec3{hotspotFrame(e, false) * glm::vec4{h.pos, 1.f}};
        return true;
    }
    if (h.type != weapons::HotspotType::Blade)
    {
        return false; // none, or a cup (the two-handed pistol grip's)
    }
    const glm::vec3 origin{e.origin[0], e.origin[1], e.origin[2]};
    const glm::vec3 tip = view::anchorPosition(e,
                                               false,
                                               0.f,
                                               weapons::anchor(slot, Key::MuzzleAnchor),
                                               weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
    a = origin + (tip - origin) * weapons::bladeFrom(h);
    b = origin + (tip - origin) * weapons::bladeTo(h);
    return true;
}

namespace
{
// The poses of a weapon of `slot` (lying as `e`) carried by hotspot `h` in `hand`, in the frame of the other hand holding
// its handle at the origin, unturned (as canonicalHotspotGrip): the hand as drawn on the hotspot (`drawnPos`, `drawnRot`).
// A grip's are the helping hand's on it; a blade's, the hand as it lies on the weapon now (`handPos`, `handRot`: drawn),
// turned onto the blade and slid along it into the blade grip's zone, as the half-sword grip takes it.
[[nodiscard]] bool groundSpotPose(
    const entity_t&         e,
    int                     slot,
    const weapons::Hotspot& h,
    int                     hand,
    const glm::vec3&        handPos,
    const glm::vec3&        handRot,
    glm::vec3&              drawnPos,
    glm::vec3&              drawnRot)
{
    const int        other    = 1 - hand;
    const bool       mirrored = hand == HAND_OFF, otherMirrored = other == HAND_OFF;
    const glm::vec3  zero{0.f};
    view::ViewEntity weapon;
    const glm::vec3  wt = weaponTurn(zero, slot, otherMirrored);
    place(weapon, e.model, zero, {-wt.x, wt.y, wt.z}, 0, otherMirrored);
    if (weapons::isGripType(h.type))
    {
        drawnRot = helpingTurn(zero, -1, hand, slot, false, h.angles);
        drawnPos = glm::vec3{hotspotFrame(weapon.ent, otherMirrored) * glm::vec4{h.pos, 1.f}};
        moveDrawnHand(hand,
                      mirrored,
                      attachedTurn(zero, slot, otherMirrored, zero),
                      h.visualPos,
                      h.visualAngles,
                      otherMirrored,
                      drawnPos,
                      drawnRot);
        return true;
    }
    if (h.type != weapons::HotspotType::Blade)
    {
        return false;
    }
    // The hand on the weapon as it lies, in the frame of it held (both the models' frames: mirrored for the off hand's).
    const glm::mat4 toHeld = hotspotFrame(weapon.ent, otherMirrored) * glm::inverse(hotspotFrame(e, false));
    const glm::mat3 turn{toHeld};
    glm::vec3       f, r, u;
    hands::angleVectors(handRot, f, r, u);
    drawnPos = glm::vec3{toHeld * glm::vec4{handPos, 1.f}};
    drawnRot = hands::anglesFromVectors(glm::normalize(turn * f), glm::normalize(turn * u));
    const glm::vec3 tip = view::anchorPosition(weapon,
                                               weapons::anchor(slot, Key::MuzzleAnchor),
                                               weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
    twohand::bladeGripOn(slot, other, tip, zero, zero, weaponAngleOffsets(weapons::fistSlot(), otherMirrored), drawnPos, drawnRot);
    alignChannel(hand, mirrored, zero, tip, drawnPos, drawnRot);
    return true;
}

// seat-shared: a debug readout (one at a time) (vr_debug_2h_grip 2's print timer)
double groundPrintAt = -1.0; // vr_debug_2h_grip 2: the next print of where an empty hand is on a weapon lying about

// Weapons held anywhere (vr_weapon_grab_anywhere): a hand whose closed fist (held::fist: the palm and the curled
// fingers, as a prop is taken) is within vr_carry_grab_bias of a weapon's drawn surface (or in it) is on it; one lying
// about, with vr_weapon_grab_slack more (as the server takes it: a gun lying flat is thinner than the lowest the fist
// gets over it). It was the hand's point within 6 cm: the open hand's fingertips' reach (the author's note
// hip1m1_2026-10-07_22-33-15). Without the jointed hand (no fist known): the point within this (cm), as before.
constexpr float anywhereReachCm = 6.f;
} // namespace

// How far (units) the world point `p` is from the drawn surface of `e` (its model's shape as drawn, mirrored or not):
// 0 inside it; `reach` or more if not within it.
[[nodiscard]] float surfaceDistance(const entity_t& e, bool mirrored, const glm::vec3& p, float reach)
{
    const grasp::Shape* shape = grasp::shapeOf(e, -1);
    float               d     = 0.f;
    glm::vec3           on, normal;
    if (!shape || !grasp::signedDistance(*shape, grasp::shapeToWorld(e, mirrored), p, reach, d, on, normal))
    {
        return reach;
    }
    return za::max(d, 0.f);
}

namespace
{
// The gap (units; negative: sunk in) between `hand`'s closed fist at its tracked pose and the drawn surface of `e`;
// `reach` or more if none of it is within `reach`. Without a fist (no jointed hand model): the hand's point's distance
// less anywhereReachCm (as before: within that is touching).
[[nodiscard]] float fistSurfaceGap(const entity_t& e, bool mirrored, const hands::State& s, int hand, float reach)
{
    const float            pointReach = anywhereReachCm * 0.01f * units::metresToUnits();
    za::Vector<glm::vec4>& spheres    = scratch.anywhereFist;
    held::fistInWorld(hand, s.pos[hand], s.rot[hand], spheres);
    if (spheres.empty())
    {
        return surfaceDistance(e, mirrored, s.pos[hand], reach + pointReach) - pointReach;
    }
    const grasp::Shape* shape = grasp::shapeOf(e, -1);
    if (!shape)
    {
        return reach;
    }
    const glm::mat4 toWorld = grasp::shapeToWorld(e, mirrored);
    float           gap     = reach;
    for (const glm::vec4& sp : spheres)
    {
        float     d = 0.f;
        glm::vec3 on, normal;
        if (grasp::signedDistance(*shape, toWorld, glm::vec3{sp}, reach + sp.w, d, on, normal))
        {
            gap = za::fmin(gap, d - sp.w);
        }
    }
    return gap;
}

// Whether the local player's `hand` takes the weapon `e` only by its resting on or against the hand (the listen
// server's: physics::weaponOnHandOnly). Not hosting: false.
[[nodiscard]] bool onHandOnly(const entity_t& e, int hand)
{
    const int num = static_cast<int>(&e - cl_entities);

    return svstatus::local().active && qvr::localpose::host().hands.resting(CL_SeatIndex(), num, hand);
}
} // namespace

// Each frame, before the weapons are placed: for each empty hand, the weapon lying nearest it, and the hotspot it would
// take it by (twohand::recordGroundSpot), if any.
void updateGroundSpots(const hands::State& s)
{
    const float reach           = groundSpotReachCm * 0.01f * units::metresToUnits();
    const float fromHandle      = groundSpotFromHandleCm * 0.01f * units::metresToUnits();
    const float anywhereMin     = za::max(vr_weapon_grab_anywhere_min.value, 0.f) * 0.01f * units::metresToUnits();
    const float anywhereAllowed = (vr_carry_grab_bias.value + za::max(vr_weapon_grab_slack.value, 0.f)) * 0.01f *
                                  units::metresToUnits();
    const float anywhereReach   = za::fmax(anywhereAllowed, 0.f) + 1.f; // (how far the fist's gap is measured)
    bool        printedGround   = false;                                // (vr_debug_2h_grip 2)
    for (int hand = 0; hand < 2; hand++)
    {
        twohand::clearGroundSpot(hand);
        if (embedPinGroundSpot(s, hand))
        {
            continue;
        }
        if ((!vr_weapon_grab_hotspots.value && !vr_weapon_grab_anywhere.value) || !s.valid || !held::handEmpty(hand) ||
            twohand::helping(hand) || twohand::carrying(hand))
        {
            continue;
        }
        const glm::vec3 at       = s.pos[hand];
        const entity_t* best     = nullptr;
        int             bestSpot = -1;
        float           bestDist = 1e30f;
        for (int i = 0; i < cl_numvisedicts; i++)
        {
            const entity_t* e = cl_visedicts[i];
            if (!e || e < cl_entities || e >= cl_entities + cl_max_edicts || !e->model || e->model->type != mod_alias ||
                view::find(e) || e == &cl_entities[cl.viewentity] ||
                !modelmeta::has(e->model, modelmeta::Trait::ViewWeapon))
            {
                continue;
            }
            const int       slot = weapons::slotForModel(e->model);
            const glm::vec3 origin{e->origin[0], e->origin[1], e->origin[2]};
            float           handle = glm::distance(at, origin);
            // (A sword or dagger: its handle the other way round too, a hand taking it reversed: the flip grip, as the
            // server's vr_physics.cpp weaponHandleDistance.)
            if (glm::vec3 reversed; view::looseReversedHandPoint(*e, reversed))
            {
                handle = za::min(handle, glm::distance(at, reversed));
            }
            if (slot < 0 || slot == weapons::fistSlot() || handle > 64.f)
            {
                continue;
            }
            // Its hotspots as it lies: a grip's point, the nearest point of a blade's zone.
            int   spot        = -1;
            float closest     = handle;
            float nearestSpot = 1e30f; // (unbiased: for anywhere)
            for (int k = 0; k < weapons::maxHotspots; k++)
            {
                const weapons::Hotspot h = weapons::hotspot(slot, k);
                glm::vec3              a, b;
                if (!groundHotspotZone(*e, slot, h, a, b) || glm::distance(a, origin) < fromHandle)
                {
                    continue;
                }
                const float     len2 = glm::dot(b - a, b - a);
                const glm::vec3 p = len2 > 0.f ? a + (b - a) * za::clamp(glm::dot(at - a, b - a) / len2, 0.f, 1.f) : a;
                nearestSpot       = za::min(nearestSpot, glm::distance(at, p));
                const float d     = glm::distance(at, p) - h.bias;
                if (vr_weapon_grab_hotspots.value && d < closest && d < reach)
                {
                    closest = d;
                    spot    = k;
                }
            }
            // Anywhere on it (vr_weapon_grab_anywhere): no hotspot taken, the hand on its drawn shape, away from its
            // handle and its hotspots (vr_weapon_grab_anywhere_min).
            if (spot < 0 && vr_weapon_grab_anywhere.value && handle >= anywhereMin && nearestSpot >= anywhereMin)
            {
                const float surface = fistSurfaceGap(*e, false, s, hand, anywhereReach);
                if (surface <= anywhereAllowed && za::fmax(surface, 0.f) < closest)
                {
                    closest = za::fmax(surface, 0.f);
                    spot    = twohand::anywhereSpot;
                }
            }
            // On or against this hand, out of the fist's reach (a gun on the open palm, over the fist closing under
            // it): the server takes it where it touches the hand (physics::weaponOnHandOnly), so it is carried there,
            // anywhere on it, not by a handle or hotspot the fist doesn't reach.
            if (vr_weapon_grab_anywhere.value && onHandOnly(*e, hand))
            {
                closest = 0.f;
                spot    = twohand::anywhereSpot;
            }
            if (vr_debug_2h_grip.value >= 2.f && vr_gametime >= groundPrintAt)
            {
                Con_Printf(
                    "anywhere: %s hand's fist %.1f units off the lying %s's surface, %.1f from its handle, %.1f from its "
                    "nearest hotspot: %s (it lies at %.1f %.1f %.1f, angles %.1f %.1f %.1f)\n",
                    hand == HAND_MAIN ? "main" : "off",
                    fistSurfaceGap(*e, false, s, hand, anywhereReach),
                    e->model->name,
                    handle,
                    nearestSpot < 1e29f ? nearestSpot : -1.f,
                    spot == twohand::anywhereSpot ? "anywhere"
                    : spot >= 0                   ? "a hotspot"
                                                  : "the handle",
                    e->origin[0],
                    e->origin[1],
                    e->origin[2],
                    e->angles[0],
                    e->angles[1],
                    e->angles[2]);
                printedGround = true;
            }
            const float d = za::min(closest, handle);
            if (d < bestDist)
            {
                bestDist = d;
                best     = e;
                bestSpot = spot;
            }
        }
        if (!best || bestSpot < 0)
        {
            continue;
        }
        const int  slot     = weapons::slotForModel(best->model);
        const bool mirrored = hand == HAND_OFF;
        // The hand as an empty hand is drawn (the fist's angle offsets), and as it would be drawn on the hotspot.
        const glm::mat3 fistTurn = anglesBasis(weaponAngleOffsets(weapons::fistSlot(), mirrored));
        const glm::vec3 handRot  = basisAngles(anglesBasis(s.rot[hand]) * fistTurn);
        if (bestSpot == twohand::anywhereSpot)
        {
            // Carried as it lies, where the hand holds it: from the pose that draws it there (its handle's, unmirrored:
            // setupWeapon's place and weaponTurn undone), the hand drawn where it is.
            // (blades4: weaponTurn undone by its turns, not by the Euler angles less the offsets: right only lying level)
            const glm::vec3 holderRot = handTurnOfWeapon(glm::vec3{-best->angles[0], best->angles[1], best->angles[2]},
                                                         slot,
                                                         false);
            const glm::vec3 holderPos{best->origin[0], best->origin[1], best->origin[2]};
            twohand::recordGroundSpot(hand,
                                      static_cast<int>(best - cl_entities),
                                      bestSpot,
                                      at,
                                      s.rot[hand],
                                      holderPos,
                                      holderRot,
                                      false,
                                      at,
                                      handRot);
            continue;
        }
        glm::vec3 drawnPos, drawnRot;
        if (!groundSpotPose(*best, slot, weapons::hotspot(slot, bestSpot), hand, at, handRot, drawnPos, drawnRot))
        {
            continue;
        }
        // The hand stays where it is tracked, drawn as there (the weapon moves to it): tracked as the drawn hand on the
        // hotspot, less the fist's offsets.
        const glm::vec3 trackedRot = basisAngles(anglesBasis(drawnRot) * glm::transpose(fistTurn));
        twohand::recordGroundSpot(hand,
                                  static_cast<int>(best - cl_entities),
                                  bestSpot,
                                  drawnPos,
                                  trackedRot,
                                  glm::vec3{0.f},
                                  glm::vec3{0.f},
                                  hand == HAND_MAIN,
                                  drawnPos,
                                  drawnRot);
    }
    if (printedGround)
    {
        groundPrintAt = vr_gametime + 0.25;
    }
}

namespace
{
// seat-shared: a debug readout (one at a time) (vr_debug_2h_grip 2's print timer)
double freeSpotPrintAt = -1.0; // vr_debug_2h_grip 2: the next print of where an empty hand is on the other's weapon
} // namespace

// Each frame, after the weapons are placed: whether each empty hand is on the other hand's weapon (held or carried)
// where gripping holds it anywhere (vr_weapon_grab_anywhere; twohand::setFreeCandidate): its fist within
// vr_carry_grab_bias of its drawn surface (fistSurfaceGap), at least vr_weapon_grab_anywhere_min from its handle and
// (held by its handle) from its grip and blade hotspots, which take priority.
void updateFreeSpots(const hands::State& s)
{
    const float minAway = za::max(vr_weapon_grab_anywhere_min.value, 0.f) * 0.01f * units::metresToUnits();
    const float allowed = vr_carry_grab_bias.value * 0.01f * units::metresToUnits();
    const float reach   = za::fmax(allowed, 0.f) + 1.f; // (how far the fist's gap is measured)
    const bool  print   = vr_debug_2h_grip.value >= 2.f && vr_gametime >= freeSpotPrintAt;
    for (int hand = 0; hand < 2; hand++)
    {
        const int               other = 1 - hand;
        const view::ViewEntity& w     = entities().weapon[other];
        const int               slot  = weapons::slotForModel(w.ent.model);
        bool                    on    = false;
        if (vr_weapon_grab_anywhere.value && s.valid && held::handEmpty(hand) && !twohand::carrying(hand) &&
            !lighter::held(hand) && !flashlight::holds(hand) && w.visible && w.ent.model &&
            w.ent.model->type == mod_alias && slot >= 0 && slot != weapons::fistSlot() && !isHandModel(w.ent.model))
        {
            const glm::vec3 at     = s.pos[hand];
            float           handle = glm::distance(at, drawnAs()[other].pos);
            if (glm::vec3 reversed; weaponCarried()[other] && view::carriedReversedHandPoint(other, reversed))
            {
                handle = za::min(handle, glm::distance(at, reversed)); // (taken back reversed there: the flip grip)
            }
            float nearestSpot = 1e30f;
            // (A pole grip's weapon: its hotspots take nothing in VR, twohand::poleGrip.)
            if (!weaponCarried()[other] && !twohand::poleGrip(slot))
            {
                for (int i = 0; i < weapons::maxHotspots; i++)
                {
                    const WorldHotspot& h = worldHotspots()[other][i];
                    if (i == magSpot()[other] && s.magBoxValid[other])
                    {
                        nearestSpot = za::min(nearestSpot, boxDistance(s.magBox[other], at)); // (its attached magazine)
                    }
                    else if (weapons::isGripType(h.type) || h.type == weapons::HotspotType::Blade)
                    {
                        nearestSpot = za::min(nearestSpot, geom::segmentDistance(at, h.pos, h.end, nullptr, 0.f));
                    }
                }
            }
            const float surface = handle < 64.f ? fistSurfaceGap(w.ent, w.mirrored, s, hand, reach) : reach;
            // (A carried weapon's handle: where gripping takes it back, HS_CARRIED_GRIP.)
            const float fromHandle = weaponCarried()[other] ? za::max(minAway, twohand::carriedGripRadius) : minAway;
            // (On its attached magazine: gripping there holds the magazine, hotspot HS_MAGAZINE.)
            on = surface <= allowed && handle >= fromHandle && nearestSpot >= minAway && !s.onMagazine[hand];
            if (print)
            {
                Con_Printf(
                    "anywhere: %s hand's fist %.1f units off the %s weapon's surface, %.1f from its handle, %.1f from its "
                    "nearest hotspot: %s\n",
                    hand == HAND_MAIN ? "main" : "off",
                    surface,
                    weaponCarried()[other] ? "carried" : "held",
                    handle,
                    nearestSpot < 1e29f ? nearestSpot : -1.f,
                    on ? "on it" : "no");
            }
        }
        twohand::setFreeCandidate(hand, on);
    }
    if (print)
    {
        freeSpotPrintAt = vr_gametime + 0.25;
    }
}

namespace
{
// seat-shared: this frame's, set and drawn in the same hands pass
entity_t placedTorch[2]; // (setupHand: the torch as it is placed this frame, per hand)
} // namespace

namespace
{
// In a game this machine's own server runs: its holds are known as they are.
[[nodiscard]] bool hosting()
{
    return svstatus::local().active && cls.state == ca_connected;
}

// The body a guest's hand holds (another machine's server: it says which, no more). 0: none, or not a guest.
[[nodiscard]] int guestBody(int hand)
{
    return !svstatus::local().active && cls.state == ca_connected ? netrag::heldBody(CL_SeatIndex(), hand) : 0;
}
} // namespace

bool holdsBody(int hand)
{
    if (foegrab::holding(hand) || guestBody(hand) != 0)
    {
        return true;
    }
    box3d::RagdollHold h;
    return hosting() && qvr::localpose::host().hands.body(CL_SeatIndex(), hand, h);
}

namespace
{
// flatdrag: entity `e`'s frame placed at `origin`, turned by `angles` (grasp::shapeToWorld's place and turn, before the
// model's own scale and offsets: a brush model's pitch the other way).
[[nodiscard]] glm::mat4 placeFrame(const entity_t& e, const glm::vec3& origin, const glm::vec3& angles)
{
    float  m[16];
    vec3_t o{origin.x, origin.y, origin.z};
    vec3_t a{e.model && e.model->type == mod_brush ? -angles.x : angles.x, angles.y, angles.z};
    R_EntityMatrix(m, o, a, ENTSCALE_DEFAULT);
    return glm::make_mat4(m);
}
} // namespace

namespace
{
// Ragdoll `num`'s part `part` as drawn now: its mesh and where it is drawn, and the hold's place on it (`at`, `turn`,
// in the part's frame). False: not drawn.
[[nodiscard]] bool limbPart(int num, int part, const glm::vec3& at, const glm::quat& turn, LimbHold& out)
{
    glm::quat           rot;
    glm::vec3           pos;
    float               scale = 1.f;
    const ragdoll::Rig* rig   = nullptr;
    if (!ragdoll::drawnPart(num, part, rot, pos, scale, &rig) || !rig)
    {
        return false;
    }
    out.num  = num;
    out.part = part;
    out.pos  = rot * at + pos;
    out.turn = glm::normalize(rot * turn);
    out.toWorld = glm::translate(glm::mat4{1.f}, pos) * glm::mat4_cast(rot) * glm::scale(glm::mat4{1.f}, glm::vec3{scale});
    const int id = -2 - part; // (grasp::keptShape's ids: negative)
    out.shape    = grasp::keptShape(rig->model, id);
    if (!out.shape)
    {
        ragdoll::boneTriangles(*rig, part, scratch.limbPoints);
        za::Vector<grasp::Triangle>& tris = scratch.limbTris;
        tris.clear();
        for (za::SizeT i = 0; i + 2 < scratch.limbPoints.size(); i += 3)
        {
            tris.pushBack({{scratch.limbPoints[i], scratch.limbPoints[i + 1], scratch.limbPoints[i + 2]}});
        }
        out.shape = grasp::keptShape(rig->model, id, &tris);
    }
    return true;
}

// A guest's hand (another machine's server): which body it holds is replicated (netrag::heldBody), not which part nor
// where. Taken: the drawn part nearest its palm, held where the hand is now; kept while it holds that body (limbHold).
void guestGrip(int hand, const glm::vec3& pos, const glm::quat& controller, LimbEase& e)
{
    const int num = guestBody(hand);
    if (num == 0 || (num == e.guestNum && ragdoll::partShown(num, e.guestPart)))
    {
        e.guestNum = num;
        return;
    }
    e.guestNum           = 0;
    const glm::vec3 palm = pos + glm::mat3_cast(controller) * grip::handFrame(hand, hand == HAND_OFF, true).palm;
    float           best = 1e9f;
    for (int part = 0; part < ragdoll::maxBones; part++)
    {
        LimbHold  h;
        float     d = 0.f;
        glm::vec3 at, n;
        if (!ragdoll::partShown(num, part) || !limbPart(num, part, glm::vec3{0.f}, glm::quat{1.f, 0.f, 0.f, 0.f}, h) ||
            !h.shape || !grasp::signedDistance(*h.shape, h.toWorld, palm, units::metresToUnits(), d, at, n) || d >= best)
        {
            continue;
        }
        best        = d;
        e.guestNum  = num;
        e.guestPart = part;
        e.guestAt   = glm::inverse(h.turn) * (pos - h.pos);
        e.guestTurn = glm::normalize(glm::inverse(h.turn) * controller);
    }
}
} // namespace

// The limb the local player's `hand` holds (a listen server's ragdoll: box3d::ragdollHold; a guest's: guestGrip), as
// drawn now; or the big prop it drags by its surface (flat-screen Grab: box3d::propDragHold), drawn on it as on
// a limb. False: none.
[[nodiscard]] bool limbHold(int hand, LimbHold& out)
{
    out = LimbHold{};
    if (!hosting())
    {
        const LimbEase& e = limbEase()[hand];
        return e.guestNum != 0 && limbPart(e.guestNum, e.guestPart, e.guestAt, e.guestTurn, out);
    }
    if (box3d::PropDragHold d; qvr::localpose::host().hands.drag(CL_SeatIndex(), hand, d) && d.num > 0 &&
                               d.num < cl.num_entities && cl_entities[d.num].model)
    {
        const entity_t& ent = cl_entities[d.num];
        out.num             = d.num;
        out.shape           = grasp::shapeOf(ent, ent.frame);
        out.toWorld         = grasp::shapeToWorld(ent, false);
        out.drag            = true;
        // flatdrag (his flat note 2026-11-27: "Hands/arms jitter/shake a lot when dragging a crate with H"): the hold's
        // point is the Box3D body's now, on the server's tick, while the prop is drawn as the client has it (a tick
        // behind, or lerped between ticks): a crate dragged and tipping moved up to 10 cm and 5 degrees a frame between
        // the two, and the hands slid on it by up to 6 cm a frame. So the point and the hand's turn there are taken in
        // the prop's frame as the server has it (its edict, which the step wrote: the same pose) and put in its frame
        // as drawn, as a ragdoll's limb is (ragdoll::drawnPart, below).
        glm::vec3 svOrigin{0.f}, svAngles{0.f};

        const bool found = qvr::localpose::host().hands.transform(d.num, svOrigin, svAngles);
        out.pos          = d.at;
        out.turn         = d.turn;
        if (found)
        {
            const glm::mat4 serverToDrawn = placeFrame(ent,
                                                       glm::vec3{ent.origin[0], ent.origin[1], ent.origin[2]},
                                                       glm::vec3{ent.angles[0], ent.angles[1], ent.angles[2]}) *
                                            glm::inverse(placeFrame(ent, svOrigin, svAngles));
            out.pos                       = glm::vec3{serverToDrawn * glm::vec4{d.at, 1.f}};
            out.turn                      = glm::normalize(glm::quat_cast(glm::mat3{serverToDrawn}) * d.turn);
        }
        return true;
    }
    box3d::RagdollHold h;
    if (!qvr::localpose::host().hands.body(CL_SeatIndex(), hand, h))
    {
        return false;
    }
    out.tug  = h.tug;
    out.kept = h.kept;
    return limbPart(h.num, h.part, h.at, h.turn, out);
}

bool tugGrab(int hand, const LimbHold& limb, TugGrab& out)
{
    out = TugGrab{};
    if (!limb.tug)
    {
        return false;
    }

    glm::vec3 holdAt{}, server{}, angles{};
    const int prop = qvr::localpose::host().hands.tug(CL_SeatIndex(), hand, limb.num, holdAt, server, angles);
    if (prop <= 0 || prop >= cl.num_entities || !cl_entities[prop].model)
        return false;
    entity_t pose{};
    for (int i = 0; i < 3; i++)
        pose.angles[i] = angles[i];
    const auto      local = glm::transpose(entityTurn(pose)) * (holdAt - server);
    const entity_t& ce    = cl_entities[prop];
    out.prop              = prop;
    out.weaponTurn        = entityTurn(ce);
    const glm::vec3 drawn{ce.origin[0], ce.origin[1], ce.origin[2]};
    out.at       = drawn + out.weaponTurn * local;
    out.drawnOff = glm::distance(drawn, server);
    return true;
}

// A hand holding a blade in a body (STAT_QVR_EMBED*: VR_HOLD_EMBED, Quake/game/vr_embedhold.cpp): drawn on it, as it is
// drawn. The first hand on it holds it by its handle, as a weapon in the hand is held (setupWeapon's place and turn
// undone: the same hand on the same weapon); another where it took hold of it.
namespace
{
constexpr float embedPinIn = 0.06f; // s
struct EmbedPin
{
    int  ent{0}; // the blade's edict (0: none)
    bool byHandle{false};
    bool reversed{false}; // held by its handle in the reverse grip (blade down: the server's QVR_WPNFLAG_REVGRIP on it)
    bool rollChosen{false}; // by its handle: the hand's turn about the handle chosen (embedHandleRoll), once a hold
    bool rolled{false};     // ... the hand drawn half round the handle from the grip's own pose (nearer the controller)
    int  spot{-1}; // not by its handle: the weapon's grip hotspot it is drawn on (its two-handed place), -1 none
    float     weight{0.f};
    double    last{-1.0};
    glm::vec3 local{0.f}; // not by its handle, no hotspot: the hand in the blade's axes, as it took hold
    glm::mat3 localTurn{1.f};
    // holdpoint: its controller in the blade's axes as it took hold (local is where the hand is drawn: a hand that held
    // the weapon a moment ago is drawn where it was drawn on it, off its controller): what it is carried by once out
    glm::vec3 ctlLocal{0.f};
    glm::mat3 ctlLocalTurn{1.f};
    bool      wasHeld{false}; // local is the hand's drawn pose on its own weapon a moment ago (poleGripWas)
    // Off it (it came out into the hand, or the hand let go): the drawn hand's offset from its controller as it left,
    // eased away over vr_embed_free_ease (his note 2026-11-05: "a smooth transition of both my hand and the axe"; the
    // weapon is drawn in the hand).
    float     release{0.f};     // 1 as it left .. 0
    float     releaseFrom{1.f}; // its weight then
    glm::vec3 relPos{0.f};
    glm::quat relTurn{1.f, 0.f, 0.f, 0.f};
    // (Flat play, embedhold2/embedholdfix: eased from where it was on it as carried by his body, not by its controller,
    // whose posed place jumps as the hand gets its weapon back: both hand and weapon share the same arm-clamped ease.)
    bool      bodyEase{false};
    glm::vec3 bodyRel{0.f};     // where it left the blade, from the player in his yaw's axes
    glm::mat3 bodyRelTurn{1.f}; // and its orientation there, in his yaw's axes
    float     bodyW{0.f};       // the ease's weight this frame
    glm::vec3 lead{0.f}; // on it: from the drawn (arm-clamped) hand to the unclamped blade grip target (embedPinLead)
    glm::vec3 seen{0.f}; // on it: the blade's origin as drawn this frame (embedPinSeen)
    glm::vec3 lastOnPos{0.f}, lastOnRot{0.f}, lastCtlPos{0.f}, lastCtlRot{0.f}; // the last frame on it
    float     lastOffset{0.f}; // (vr_embed_probe: the drawn hand's offset from its controller last frame, units)
    // This frame (embedPinStep, before the weapons are placed): on it; off it, the ease's pivot, offset and turn,
    // one transform for the drawn hand and the weapon in it (his note 2026-11-06: "both the axe and the hand should
    // smoothly travel together").
    bool      on{false};
    bool      easing{false};
    glm::vec3 easePivot{0.f};
    glm::vec3 easeOff{0.f};
    glm::quat easeTurn{1.f, 0.f, 0.f, 0.f};
    // (vr_embed_probe: the drawn weapon's origin from its controller last frame, the blade's while on it; its pose as
    // placed before the ease this frame.)
    bool      weaponOffValid{false};
    glm::vec3 weaponOff{0.f};
    glm::vec3 weaponPre{0.f}, weaponDrawn{0.f};
    glm::mat3 weaponPreTurn{1.f}, weaponDrawnTurn{1.f};
    bool      weaponPreSet{false};
};

// A hand holding a gib skewered on a blade (QC vr_skewer.qc VR_Skewer_Grip: .vr_skewer_grip): drawn on the gib where it took hold of it,
// as a hand holding a prop stays on the prop's model (his note 2026-11-05), the gib going along the blade with it.
struct SkewerPin
{
    int       ent{0};
    float     weight{0.f};
    double    last{-1.0};
    glm::vec3 local{0.f};
    glm::mat3 localTurn{1.f};
};

// A flatscreen hand's last place on a long gun's hotspot, in the other hand's frame (its way back: setupHand).
struct LookLast
{
    glm::vec3 pos{0.f};
    glm::quat turn{1.f, 0.f, 0.f, 0.f};
};

// A seat's drawn hands' holds: each hand on a weapon's blade in a wall or monster, on a skewered gib, on a long gun's
// hotspot (phase 4b)
// A flatscreen hand's last turns blended onto a blade it holds (steadyOther): the quaternions' sides, kept from frame
// to frame.
struct BladeBlend
{
    glm::quat from{1.f, 0.f, 0.f, 0.f};
    glm::quat to{1.f, 0.f, 0.f, 0.f};
    bool      known{false};
};

struct EmbedSmooth
{
    int             ent{0};
    const qmodel_t* model{nullptr};
    glm::vec3       pos{0.f};
    glm::quat       turn{1.f, 0.f, 0.f, 0.f};
    // (The probe: the last two places and turns, as in the body and as drawn.)
    glm::vec3 rawPos[2]{};
    glm::quat rawTurn[2]{};
    glm::vec3 drawnPos[2]{};
    glm::quat drawnTurn[2]{};
    int       seen{0}; // frames since it began (the probe's differences need two before)
    double    last{-1.0};
};

struct GripSwitch
{
    int       kind{0};    // 0 not drawn on a grip, 1 on a grip, 2 on the blade
    double    last{-1.0}; // when it was last drawn on one (cl.time)
    double    at{-1.0};   // the switch's start, -1 none
    glm::vec3 pos{0.f};   // last drawn, in the holding hand's frame
    glm::quat turn{1.f, 0.f, 0.f, 0.f};
    glm::vec3 fromPos{0.f}; // where the switch began
    glm::quat fromTurn{1.f, 0.f, 0.f, 0.f};
    float     letGoBlend{-1.f}; // the grip's blend as it let go (its blend-out under way), -1 held or none
};

struct ViewHands
{
    EmbedPin   embedPins[2];
    SkewerPin  skewerPins[2];
    LookLast   lookLast[2];
    BladeBlend bladeBlend[2];  // split15
    BladeBlend gripTurn[2];    // (btnhand6) a helping hand's turn onto the grip (steadyOther): the sides kept
    entity_t   ropeGraspEnt{}; // split15: (ropes8a) what a hand on a rope holds: the grasp's key (the world model)
    // split17: next's (2026-11-27 merge)
    bool shaftGripped[2]{false, false}; // each hand put wholly on its other hand's pole's shaft as drawn this frame
    PoleGripLast poleGripLast[2];
    EmbedSmooth  embedSmooths[2];
    GripSwitch   gripSwitch[2];

    handslide::Slide slides[2]; // (gripgap) along a crate its arm is too short for
};

// splitscreen (SPLITSCREEN.md, phase 4b): the current seat's (seat::Part::ViewHands)
[[nodiscard]] ViewHands& vh(seat::Seat& s)
{
    return seat::part<ViewHands>(s, seat::Part::ViewHands);
}
[[nodiscard]] ViewHands& vh()
{
    return vh(seat::current());
}

PoleGripLast (&poleGrips())[2]
{
    return vh().poleGripLast;
}

// vr_embed_test 24's numbers (vr_embed_probe "reset" starts them; written there as "step S spot P ghost G gib B on N").
struct EmbedProbe
{
    float step{0.f}; // cm: the most the drawn hand's offset from its controller changed in a frame, a hand coming off a blade
    float spot{-1.f};   // cm: a helping hand on a blade, drawn from its grip hotspot's point (last frame)
    float ghost{0.f};   // the most ghost opacity drawn for a hand on a blade
    float gib{-1.f};    // cm: a hand holding a skewered gib, drawn from where it took hold of it on the gib (the most)
    float gibCtl{-1.f}; // cm: and its controller from there (the most: how far off the gib it would be drawn without)
    int   on{0};        // frames a hand was drawn on a blade
    float grip{-1.f}; // cm: coming off a blade into the hand, the drawn hand from where it holds the drawn weapon (the most)
    float wstep{0.f}; // cm: and the most the drawn weapon's offset from its controller changed in a frame (the blade's before)
    int eased{0}; // frames a weapon was drawn easing off a blade
    // The drawn hand from the weapon it holds, in the weapon's own frame (embedGripProbe): held in the hand, as last drawn...
    glm::vec3 heldPos[2]{};
    glm::mat3 heldTurn[2]{glm::mat3{1.f}, glm::mat3{1.f}};
    int       heldSlot[2]{-1, -1};
    float     handleOff{-1.f};  // ... and on a blade's handle: cm the most the hand is from that place on it
    float     handleTurn{-1.f}; // ... and degrees the most it is turned from it
    float     handleCtl{
        -1.f}; // degrees the most a hand wholly on a blade's handle is drawn turned from its controller (the flip grip)
};
// seat-shared: a test's own (one at a time)
EmbedProbe embedProbe;

void embedProbeWrite()
{
    if (!vr_embed_probe.string[0])
    {
        return;
    }
    if (!ZA_STRCMP(vr_embed_probe.string, "reset"))
    {
        // (The hand's place on the weapon held is kept: taken before the blade went in.)
        const EmbedProbe was = embedProbe;
        embedProbe           = EmbedProbe{};
        poleProbe            = PoleProbe{};
        embedJitter          = EmbedJitter{};
        for (int h = 0; h < 2; h++)
        {
            embedProbe.heldPos[h]  = was.heldPos[h];
            embedProbe.heldTurn[h] = was.heldTurn[h];
            embedProbe.heldSlot[h] = was.heldSlot[h];
        }
    }
    Cvar_Set("vr_embed_probe", "on");
    Cvar_SetValueQuick(&vr_embed_probe_step, embedProbe.step);
    Cvar_SetValueQuick(&vr_embed_probe_spot, embedProbe.spot);
    Cvar_SetValueQuick(&vr_embed_probe_ghost, embedProbe.ghost);
    Cvar_SetValueQuick(&vr_embed_probe_gib, embedProbe.gib);
    Cvar_SetValueQuick(&vr_embed_probe_gibctl, embedProbe.gibCtl);
    Cvar_SetValueQuick(&vr_embed_probe_on, static_cast<float>(embedProbe.on));
    Cvar_SetValueQuick(&vr_embed_probe_grip, embedProbe.grip);
    Cvar_SetValueQuick(&vr_embed_probe_wstep, embedProbe.wstep);
    Cvar_SetValueQuick(&vr_embed_probe_eased, static_cast<float>(embedProbe.eased));
    Cvar_SetValueQuick(&vr_embed_probe_hoff, embedProbe.handleOff);
    Cvar_SetValueQuick(&vr_embed_probe_hturn, embedProbe.handleTurn);
    Cvar_SetValueQuick(&vr_embed_probe_hctl, embedProbe.handleCtl);
    Cvar_SetValueQuick(&vr_embed_probe_pdist, poleProbe.dist);
    Cvar_SetValueQuick(&vr_embed_probe_pturn, poleProbe.turn);
    Cvar_SetValueQuick(&vr_embed_probe_pon, static_cast<float>(poleProbe.on));
    Cvar_SetValueQuick(&vr_embed_probe_pmet, static_cast<float>(poleProbe.met));
    Cvar_SetValueQuick(&vr_embed_probe_palong, poleProbe.along);
    Cvar_SetValueQuick(&vr_embed_probe_pslide,
                       poleProbe.alongHi >= poleProbe.alongLo ? poleProbe.alongHi - poleProbe.alongLo : -1.f);
}

[[nodiscard]] bool embedPinUsable(const EmbedPin& pin)
{
    return pin.ent > 0 && pin.ent < cl.num_entities && cl_entities[pin.ent].model;
}

// Where a hand holding a weapon of the blade `e` by its handle would be (its controller's pose), as setupWeapon draws
// one; `reversed`: in the reverse grip (reverseTurn, reverseShift undone).
void embedHandleHand(const entity_t& e, bool mirrored, bool reversed, glm::vec3& onPos, glm::vec3& onRot)
{
    const int slot = weapons::slotForModel(e.model);
    reverseLearn(e.model, slot);
    const float flip = reversed && reverseGripAllowed(slot) ? 1.f : 0.f;
    onRot            = handTurnOfWeapon(glm::vec3{-e.angles[0], e.angles[1], e.angles[2]}, slot, mirrored, flip);
    onPos            = glm::vec3{e.origin[0], e.origin[1], e.origin[2]} - reverseShift(slot, mirrored, flip, onRot);
}

// The flip grip (his note 2026-11-14: grabbed the other way round from how it went in, "the hand drawn on the handle of
// the embedded blade will be in a very weird and twisted position, like it has been rotated more than 180 or 360
// degrees"): a sword's or a dagger's handle held either way about its own line (its two edges alike) is the same grip.
// The hand on it drawn half round the handle's line from the grip's pose when that is nearer its controller's turn (a
// palm up or down on it: the grip chose upright or reversed by the blade's way, but the hand's roll about the handle
// was the blade's as it went in, up to half a turn from the real hand's), chosen once as the hold begins. As it comes
// out the weapon is drawn on the controller anyway.
void embedHandleRoll(EmbedPin& pin, const entity_t& e, const glm::vec3& ctlRot, glm::vec3& onPos, glm::vec3& onRot)
{
    const int slot = weapons::slotForModel(e.model);
    glm::vec3 axis, pivot;
    if (!reverseGripAllowed(slot) || !handleLine(slot, axis, pivot))
    {
        return;
    }
    const glm::mat3 turn      = entityTurn(e);
    const glm::vec3 c         = glm::vec3{e.origin[0], e.origin[1], e.origin[2]} + turn * pivot;
    const glm::mat3 half      = glm::mat3_cast(glm::angleAxis(glm::radians(180.f), glm::normalize(turn * axis)));
    const glm::vec3 rolledRot = basisAngles(half * anglesBasis(onRot));
    if (!pin.rollChosen)
    {
        const glm::mat3 ctl      = glm::transpose(anglesBasis(ctlRot));
        const float     straight = za::fabs(glm::normalize(glm::quat_cast(anglesBasis(onRot) * ctl)).w);
        const float     round    = za::fabs(glm::normalize(glm::quat_cast(anglesBasis(rolledRot) * ctl)).w);
        pin.rolled               = round > straight; // (the larger |w|: the smaller turn)
        pin.rollChosen           = true;
    }
    if (pin.rolled)
    {
        onPos = c + half * (onPos - c);
        onRot = rolledRot;
    }
}

// The grip hotspot of the blade `e` nearest `at` (its two-handed place: every bladed weapon has one), -1 none.
[[nodiscard]] int embedNearestSpot(const entity_t& e, const glm::vec3& at)
{
    const int slot  = weapons::slotForModel(e.model);
    int       best  = -1;
    float     bestD = 0.f;
    for (int k = 0; slot >= 0 && k < weapons::maxHotspots; k++)
    {
        const weapons::Hotspot h = weapons::hotspot(slot, k);
        if (h.type != weapons::HotspotType::Grip)
        {
            continue;
        }
        const float d = glm::distance(at, glm::vec3{hotspotFrame(e, false) * glm::vec4{h.pos, 1.f}});
        if (best < 0 || d < bestD)
        {
            best  = k;
            bestD = d;
        }
    }
    return best;
}

// The player as the flat release ease carries a hand by him (EmbedPin::bodyEase): his origin, his yaw's axes.
[[nodiscard]] glm::vec3 embedBodyPos()
{
    const entity_t& p = cl_entities[cl.viewentity];
    return glm::vec3{p.origin[0], p.origin[1], p.origin[2]};
}

[[nodiscard]] glm::mat3 embedBodyTurn()
{
    return anglesBasis(glm::vec3{0.f, cl.viewangles[YAW], 0.f});
}

// Offset from controller pose `pos` to the drawn wrist joint at controller angles `ctlRot` (world units).
[[nodiscard]] glm::vec3 wristOffsetFor(int hand, const glm::vec3& ctlRot)
{
    const bool      mirrored = hand == HAND_OFF;
    const int       fist     = weapons::fistSlot();
    const glm::vec3 handRot  = basisAngles(anglesBasis(ctlRot) * anglesBasis(weaponAngleOffsets(fist, mirrored)));
    if (handrig::usable(viewModel(handrig::modelName())))
    {
        const glm::mat4 m = rigPlacement(hand, glm::vec3{0.f}, handRot, mirrored, nullptr);
        return glm::vec3{m * glm::vec4{vec3Of(handrig::data::wrist), 1.f}};
    }
    glm::vec3 fwd, right, up;
    hands::angleVectors(ctlRot, fwd, right, up);
    return -fwd * 4.f;
}

// Flat play (embedhold2/embedholdfix, his flat note 2026-11-25: "the hand can become detached from the wrist"): `pos`,
// a hand of `hand` drawn on a blade or easing off one at controller angles `ctlRot`, brought back along its way from
// `from` (its own place) so its actual wrist joint (`pos + wristOffsetFor`) stays within the arm's reach from the
// shoulder (avatar::embedReachNow). A headset's hand: only while it is drawn on a body it holds (limbDrawnHand), else
// unchanged. Returns how far (units) the wrist was past the reach before (0: within it, or left alone).
// (ropefix4) How far (units) keepOnArm found each hand drawn on a hold (a rope, a pole, a ledge: climb::drawnHand) past
// its arm's reach, last drawn: pulled back off the hold by that much (view::holdPulled). The last drawn seat's.
struct HoldPull
{
    float past[2]{0.f, 0.f};
};
HoldPull holdPull; // seat-shared: a test aid, the last drawn seat's hands (vr_rope_flat_test runs one seat)

// (ropefix4) The head the drawn body is posed under now (vr_view_body.cpp: the state's, the view's ride on it):
// embedReachNow's shoulders are from it. Not the drawn view's place (r_refdef.vieworg, before): the third-person camera,
// the orbit aid or a screenshot's view put the shoulder off by the camera's way, and hands held on a rope were pulled off it.
// (redmantle) Plus a flat mantle's first-person lean as this frame's view took it (climb::mantleViewShifted, stepped
// before the hands and the body: avatar::pose's reachHead has it too): without it the shoulders lagged the lean a frame,
// the hands on the ledge were let 2 units past the arms' reach (vr_flatmantle_test: wrists 2.0..2.5 off the arms).
[[nodiscard]] glm::vec3 reachHead()
{
    const hands::State& s = hands::current();
    return s.head + flatplay::bodyRide(s) + climb::mantleViewShifted();
}

float keepOnArm(int hand, const glm::vec3& from, glm::vec3& pos, const glm::vec3& ctlRot)
{
    glm::vec3 shoulder{0.f};
    float     most = 0.f;
    if ((!flatplay::active() && !view::onHeldBody(hand)) || !avatar::embedReachNow(hand, reachHead(), shoulder, most))
    {
        return 0.f;
    }
    const glm::vec3 wristOff = wristOffsetFor(hand, ctlRot);
    const float     past     = glm::distance(pos + wristOff, shoulder) - most;
    if (past <= 0.f)
    {
        return 0.f;
    }
    float in = 0.f, out = 1.f;
    for (int i = 0; i < 12; ++i)
    {
        const float t                                                                   = (in + out) * 0.5f;
        (glm::distance(glm::mix(from, pos, t) + wristOff, shoulder) <= most ? in : out) = t;
    }
    if (vr_debug_axestick.value >= 3)
    {
        Con_Printf("embedpin: hand %d past its arm by %.1f units: drawn %.2f of the way from its own place\n", hand, past, in);
    }
    pos = glm::mix(from, pos, in);
    // (Its own place out of reach too: pulled straight in towards the shoulder until the wrist reaches. flathold3: never off it.)
    if (const float d = glm::distance(pos + wristOff, shoulder); d > most && d > 1e-3f)
    {
        pos = shoulder + (pos + wristOff - shoulder) * (most / d) - wristOff;
    }
    return past;
}

constexpr float slidBack = 8.f; // cm: the slid hand's rays start this far off the thing's box
// cm from the palm, to the fingertips and to the side away from the thumb: the palm, its heel and sides, the fingers, the thumb.
constexpr glm::vec2 slidProbes[] =
    {{0.f, 0.f},
     {-3.f, 0.f},
     {0.f, 4.f},
     {0.f, -4.f},
     {8.f, 0.f},
     {8.f, 4.f},
     {8.f, -4.f},
     {14.f, 0.f},
     {12.f, 3.f},
     {12.f, -3.f},
     {2.f, -7.f},
     {6.f, -8.f}};

// (gripgap) A headset's hand drawn on a big thing it holds, which the player's body holds off it (held::drawnHand),
// further from the shoulder than its arm is long: slid along the thing to where it reaches (vr_handslide.hpp). Flat
// play's is brought back to its arm by keepOnArm.
void slideOnHeld(const hands::State& s, int hand, glm::vec3& pos, glm::vec3& angles)
{
    constexpr float bigMetres = 0.4f; // (what is smaller is in the hand, not under it)
    handslide::Box  box;
    handslide::Arm  arm;
    const int       ent = flatplay::active() ? 0 : held::heldBox(hand, box.centre, box.axes, box.half);
    if (ent <= 0 || za::max(box.half.x, za::max(box.half.y, box.half.z)) < 0.5f * bigMetres * units::metresToUnits() ||
        !avatar::embedReachNow(hand, reachHead(), arm.shoulder, arm.most))
    {
        vh().slides[hand].ent = 0;
        return;
    }
    const grip::HandFrame frame = grip::handFrame(hand, hand == HAND_OFF, true);
    const glm::vec3       wrist = wristOffsetFor(hand, angles);
    handslide::Place      at{pos, held::axesFromAngles(&angles[0], true)};
    arm.wrist  = glm::transpose(at.rot) * wrist;
    arm.palm   = frame.palm;
    arm.normal = frame.palmNormal;
    // (its controller out of the arm's reach: the arm is measured wrong, and that is not this one's to mend)
    const bool       beyond = glm::distance(s.pos[hand] + wristOffsetFor(hand, s.rot[hand]), arm.shoulder) > arm.most;
    glm::vec3        into{0.f};
    handslide::Place goal           = beyond ? at : handslide::reach(box, arm, at, into);
    const RigHand&   rh             = rigHands()[hand];
    const grasp::Shape* const shape = into != glm::vec3{0.f} && rh.held.ent && rh.held.ent->model
                                          ? heldShape(rh.held, rh.held.frame >= 0 ? rh.held.frame : rh.held.ent->frame)
                                          : nullptr;
    if (shape)
    {
        // On what is drawn there (a crate's boards lie deep in its frame): the palm and the fingers, whichever meets it first.
        const float     cm    = 0.01f * units::metresToUnits();
        const glm::mat4 world = heldToWorld(rh.held);
        const glm::vec3 palm  = goal.pos + goal.rot * arm.palm;
        const glm::vec3 ahead = goal.rot * (arm.palm - arm.wrist);
        const glm::vec3 along = glm::normalize(ahead - into * glm::dot(ahead, into));
        const glm::vec3 side  = glm::cross(into, along) * (hand == HAND_OFF ? -1.f : 1.f);
        float           least = 1e9f;
        for (const glm::vec2 at2 : slidProbes)
        {
            const glm::vec3 from = palm + (along * at2.x + side * at2.y) * cm - into * (slidBack * cm);
            glm::vec3       hit, n;
            bool            entering = false;
            if (grasp::rayHit(*shape, world, from, from + into * (3.f * slidBack * cm), hit, n, entering))
            {
                least = za::min(least, glm::dot(hit - from, into) - slidBack * cm);
            }
        }
        goal.pos += least < 1e8f ? into * least : glm::vec3{0.f};
        // (still on the arm: back along the side)
        const glm::vec3 d     = goal.pos + goal.rot * arm.wrist - arm.shoulder;
        const float     up    = glm::dot(d, into);
        const float     flat  = glm::length(d - into * up);
        const float     reach = za::sqrt(za::max(0.f, arm.most * arm.most - up * up));
        if (flat > reach)
        {
            goal.pos -= (d - into * up) * (1.f - reach / flat);
        }
    }
    if (handslide::step(vh().slides[hand], ent, box, goal, arm.palm, vr_gametime, at))
    {
        if (vr_debug_carry.value)
        {
            const glm::vec3 on = glm::transpose(box.axes) * (at.pos - box.centre) / (0.01f * units::metresToUnits());
            Con_Printf("handslide: %d %s hand slid %.1f cm, on it at %.2f %.2f %.2f\n",
                       host_framecount,
                       hand == HAND_OFF ? "off" : "main",
                       glm::distance(at.pos, pos) / (0.01f * units::metresToUnits()),
                       on.x,
                       on.y,
                       on.z);
        }
        pos = at.pos;
        carry2h::toAngles(glm::quat_cast(at.rot), &angles[0], true);
    }
}

// `pos`, `rot` (the controller's pose of `hand`) moved onto the blade it holds, as if its controller were there. The
// second hand on it on the weapon's grip hotspot nearest it, as a two-handed hold has it (his notes 2026-11-05: not 20
// cm off, not anywhere), placed from the blade as drawn each frame; with none, where it took hold.
void embedDrawnHand(const hands::State& s, int hand, bool mirrored, glm::vec3& pos, glm::vec3& rot)
{
    EmbedPin& pin = vh().embedPins[hand];
    if (!pin.on)
    {
        return; // (off it, easing: setupWeapon and setupHand move both, embedEase)
    }
    const entity_t& e = cl_entities[pin.ent];
    glm::vec3       onPos, onRot;
    if (pin.byHandle)
    {
        embedHandleHand(e, mirrored, pin.reversed, onPos, onRot);
        embedHandleRoll(pin, e, rot, onPos, onRot);
    }
    else if (glm::vec3 spotPos, spotRot;
             pin.spot >= 0 &&
             groundSpotPose(e,
                            weapons::slotForModel(e.model),
                            weapons::hotspot(weapons::slotForModel(e.model), pin.spot),
                            hand,
                            s.pos[hand],
                            s.rot[hand],
                            spotPos,
                            spotRot))
    {
        // (groundSpotPose: in the frame of the other hand holding it by its handle, at the origin, unturned.)
        glm::vec3 holderPos, holderRot;
        embedHandleHand(e, hand != HAND_OFF, false, holderPos, holderRot);
        const glm::mat3 holder   = anglesBasis(holderRot);
        onPos                    = holderPos + holder * spotPos;
        onRot                    = basisAngles(holder * anglesBasis(spotRot));
        const weapons::Hotspot h = weapons::hotspot(weapons::slotForModel(e.model), pin.spot);
        embedProbe.spot          = glm::distance(onPos, glm::vec3{hotspotFrame(e, false) * glm::vec4{h.pos, 1.f}}) /
                                   units::metresToUnits() * 100.f;
    }
    else
    {
        const glm::mat3 turn = entityTurn(e);
        onPos                = glm::vec3{e.origin[0], e.origin[1], e.origin[2]} + turn * pin.local;
        onRot                = basisAngles(turn * pin.localTurn);
    }
    const float w = pin.weight * pin.weight * (3.f - 2.f * pin.weight);
    if (vr_debug_axestick.value >= 3)
    {
        Con_Printf("embedpin: hand %d on %d (by its handle %d, spot %d), weight %.2f: from %.1f %.1f %.1f rot %.1f %.1f %.1f to %.1f %.1f %.1f rot %.1f %.1f %.1f\n",
                   hand,
                   pin.ent,
                   pin.byHandle ? 1 : 0,
                   pin.spot,
                   pin.weight,
                   pos.x,
                   pos.y,
                   pos.z,
                   rot.x,
                   rot.y,
                   rot.z,
                   onPos.x,
                   onPos.y,
                   onPos.z,
                   onRot.x,
                   onRot.y,
                   onRot.z);
    }
    if (pin.byHandle && pin.weight >= 1.f)
    {
        // (vr_embed_probe: the hand drawn on the handle against its controller: either grip, as the hand holds it.)
        const glm::quat q    = glm::normalize(glm::quat_cast(anglesBasis(onRot) * glm::transpose(anglesBasis(rot))));
        embedProbe.handleCtl = za::max(embedProbe.handleCtl, glm::degrees(2.f * za::acos(za::min(1.f, za::fabs(q.w)))));
    }
    pin.lastCtlPos = pos;
    pin.lastCtlRot = rot;
    pos            = glm::mix(pos, onPos, w);
    rot = basisAngles(glm::mat3_cast(glm::slerp(glm::quat_cast(anglesBasis(rot)), glm::quat_cast(anglesBasis(onRot)), w)));
    pin.seen = glm::vec3{e.origin[0], e.origin[1], e.origin[2]};
    // (Flat play: never drawn past its arm. The blade gone out of the arm's reach, the body going off or his walking away, before the
    // game lets go or pulls it out, QC VR_Embed_FlatArm, a frame or two on: the hand slips off it towards its own place.)
    keepOnArm(hand, pin.lastCtlPos, pos, rot);
    // Computed after keepOnArm so wrist + embedPinLead always measures the true unclamped blade grip target
    // (both during ease-in and while clamped on the arm sphere).
    pin.lead       = onPos - pos;
    pin.lastOnPos  = pos;
    pin.lastOnRot  = rot;
    pin.lastOffset = glm::distance(pos, pin.lastCtlPos);
    if (pin.byHandle)
    {
        // (vr_embed_probe: the blade as drawn, from its controller: where the weapon in the hand starts from.)
        pin.weaponOff      = glm::vec3{e.origin[0], e.origin[1], e.origin[2]} - s.pos[hand];
        pin.weaponOffValid = true;
    }
    embedProbe.on++;
    embedProbeWrite();
}
} // namespace

// flatembed3 (his item 10: "the hand and bladed weapon look very jittery/springy as they are moved around by the
// attached ragdoll"): a held blade stuck in a body drawn smoothed, its place eased and its turn slerped towards where
// the body has it, trailing it by at most vr_embed_ragdoll_smooth_max_pos / _max_deg. Written into the client's entity
// itself, so the blade and every hand drawn on it (embedDrawnHand, entityTurn) share one place: no slip between them.
// One per hand (two blades at most).
namespace
{

[[nodiscard]] float turnDegrees(const glm::quat& a, const glm::quat& b)
{
    return glm::degrees(2.f * za::acos(za::min(1.f, za::fabs(glm::dot(glm::normalize(a), glm::normalize(b))))));
}

void embedJitterWrite()
{
    const float n = static_cast<float>(za::max(embedJitter.on, 1));
    Cvar_SetValueQuick(&vr_embed_probe_jraw, static_cast<float>(embedJitter.raw) / n);
    Cvar_SetValueQuick(&vr_embed_probe_jdrawn, static_cast<float>(embedJitter.drawn) / n);
    Cvar_SetValueQuick(&vr_embed_probe_jlag, embedJitter.lag);
    Cvar_SetValueQuick(&vr_embed_probe_jon, static_cast<float>(embedJitter.on));
}

// The jitter of a place and turn going (a, b, c) over three frames: how much its velocity and turn rate changed.
[[nodiscard]] float jitterOf(const glm::vec3 p[2], const glm::vec3& now, const glm::quat q[2], const glm::quat& qNow)
{
    const float     dv = glm::length(now - 2.f * p[1] + p[0]);
    const glm::quat w1 = glm::normalize(q[1] * glm::inverse(q[0]));
    const glm::quat w2 = glm::normalize(qNow * glm::inverse(q[1]));
    return dv + turnDegrees(w1, w2);
}

void embedSmoothOne(EmbedSmooth& sm, int ent)
{
    entity_t&       e = cl_entities[ent];
    const glm::vec3 rawPos{e.origin[0], e.origin[1], e.origin[2]};
    const glm::quat rawTurn = glm::normalize(glm::quat_cast(entityTurn(e)));
    const float     tau     = za::max(vr_embed_ragdoll_smooth_time.value, 0.f);
    const float     dt      = sm.last >= 0.0 ? static_cast<float>(CLAMP(0.0, vr_gametime - sm.last, 0.1)) : 0.f;
    if (sm.ent != ent || sm.model != e.model || sm.last < 0.0)
    {
        sm       = EmbedSmooth{};
        sm.ent   = ent;
        sm.model = e.model;
        sm.pos   = rawPos;
        sm.turn  = rawTurn;
    }
    else if (dt > 0.f)
    {
        const float k = tau > 0.f ? 1.f - za::exp(-dt / tau) : 1.f;
        sm.pos        = glm::mix(sm.pos, rawPos, k);
        sm.turn       = glm::normalize(glm::slerp(sm.turn, rawTurn, k));
        // (Never trailing the body by more than the most: it stays in its wound however fast the body is flung.)
        const float most = za::max(vr_embed_ragdoll_smooth_max_pos.value, 0.f) * units::metresToUnits() * 0.01f;
        if (const float off = glm::distance(sm.pos, rawPos); off > most)
        {
            sm.pos = rawPos + (sm.pos - rawPos) * (most / off);
        }
        const float mostDeg = za::max(vr_embed_ragdoll_smooth_max_deg.value, 0.f);
        if (const float deg = turnDegrees(sm.turn, rawTurn); deg > mostDeg && deg > 1e-3f)
        {
            sm.turn = glm::normalize(glm::slerp(rawTurn, sm.turn, mostDeg / deg));
        }
    }
    sm.last = vr_gametime;
    if (tau > 0.f)
    {
        e.origin[0]       = sm.pos.x;
        e.origin[1]       = sm.pos.y;
        e.origin[2]       = sm.pos.z;
        const glm::vec3 a = basisAngles(glm::mat3_cast(sm.turn));
        e.angles[0]       = -a.x; // (entityTurn: the model's pitch the other way from a view's)
        e.angles[1]       = a.y;
        e.angles[2]       = a.z;
    }
    const glm::vec3 drawnPos{e.origin[0], e.origin[1], e.origin[2]};
    const glm::quat drawnTurn = glm::normalize(glm::quat_cast(entityTurn(e)));
    if (dt > 0.f && sm.seen >= 2)
    {
        embedJitter.raw += jitterOf(sm.rawPos, rawPos, sm.rawTurn, rawTurn);
        embedJitter.drawn += jitterOf(sm.drawnPos, drawnPos, sm.drawnTurn, drawnTurn);
        embedJitter.lag = za::max(embedJitter.lag, glm::distance(drawnPos, rawPos) / units::metresToUnits() * 100.f);
        embedJitter.on++;
    }
    if (dt > 0.f || sm.seen == 0)
    {
        sm.rawPos[0]    = sm.rawPos[1];
        sm.rawPos[1]    = rawPos;
        sm.rawTurn[0]   = sm.rawTurn[1];
        sm.rawTurn[1]   = rawTurn;
        sm.drawnPos[0]  = sm.drawnPos[1];
        sm.drawnPos[1]  = drawnPos;
        sm.drawnTurn[0] = sm.drawnTurn[1];
        sm.drawnTurn[1] = drawnTurn;
        sm.seen++;
    }
}
} // namespace

void embedSmoothStep()
{
    int ents[2]{0, 0};
    for (int h = 0; h < 2; h++)
    {
        // (Only in a ragdoll: a standing body's blade moves as smoothly as he does, and the flat arm's reach reads the blade as drawn.)
        const int ent = axestick::heldInRagdoll(h) ? axestick::heldEnt(h) : 0;
        ents[h] = ent > 0 && ent < cl.num_entities && cl_entities[ent].model && (h == 0 || ent != ents[0]) ? ent : 0;
    }
    for (int h = 0; h < 2; h++)
    {
        EmbedSmooth& sm = vh().embedSmooths[h];
        if (ents[h] == 0)
        {
            sm = EmbedSmooth{};
            continue;
        }
        embedSmoothOne(sm, ents[h]);
    }
    if (vr_embed_probe.string[0])
    {
        embedJitterWrite();
    }
}

void embedPinsReset(const SeatCtx& ctx)
{
    ViewHands& own = vh(ctx.mutableSeat());
    for (EmbedPin& pin : own.embedPins)
    {
        pin = EmbedPin{};
    }
    for (EmbedSmooth& sm : own.embedSmooths)
    {
        sm = EmbedSmooth{};
    }
}

// Each frame, before the weapons are placed: whether `hand` holds a blade in a body (STAT_QVR_EMBED*), and off it, the
// ease back to its controller (vr_embed_free_ease) that the drawn hand and the weapon in it share (embedEase).
void embedPinStep(const hands::State& s, int hand)
{
    EmbedPin&   pin  = vh().embedPins[hand];
    const float dt   = pin.last >= 0.0 ? static_cast<float>(CLAMP(0.0, vr_gametime - pin.last, 0.1)) : 0.f;
    pin.last         = vr_gametime;
    pin.weaponPreSet = false;
    const int stat   = axestick::heldStat(hand);
    pin.reversed     = stat > 0 && embedStatReversed(stat);
    if (stat > 0 && (embedStatEnt(stat) != pin.ent || pin.weight <= 0.f))
    {
        pin.ent        = embedStatEnt(stat);
        pin.byHandle   = embedStatHandle(stat);
        pin.rollChosen = false;
        pin.spot       = -1;
        pin.release    = 0.f;
        pin.bodyEase   = false;
        pin.lead       = glm::vec3{0.f};
        pin.seen       = glm::vec3{0.f};
        if (embedPinUsable(pin))
        {
            const entity_t& e    = cl_entities[pin.ent];
            const glm::mat3 turn = glm::transpose(entityTurn(e));
            pin.local            = turn * (s.pos[hand] - glm::vec3{e.origin[0], e.origin[1], e.origin[2]});
            pin.localTurn        = turn * anglesBasis(s.rot[hand]);
            pin.ctlLocal         = pin.local;
            pin.ctlLocalTurn     = pin.localTurn;
            pin.wasHeld          = false;
            pin.spot             = pin.byHandle ? -1 : embedNearestSpot(e, s.pos[hand]);
            // holdpoint (his VR note vrtesthall_2026-12-03_01-18-32: gripped on its blade or another part of it, held
            // "from the exact point"): its grip hotspot only when the hand took it there (within a two-handed grip's
            // take, twohand::gripTakeUnits, its bias not counted: a grip's bias pulled a hand ~8 units off onto the
            // pump); elsewhere where the hand is.
            if (pin.spot >= 0)
            {
                const weapons::Hotspot h = weapons::hotspot(weapons::slotForModel(e.model), pin.spot);
                if (glm::distance(s.pos[hand], glm::vec3{hotspotFrame(e, false) * glm::vec4{h.pos, 1.f}}) >
                    twohand::gripTakeUnits)
                {
                    pin.spot = -1;
                }
            }
            // vrspear (his VR note 2026-11-26 20:10: "it should stay, or at least it should try to stay in the same
            // position where it was before the spear got embedded"): a hand that held this pole weapon by its shaft a
            // moment ago (VR's pole grip: poleGripNote) goes on where it was drawn on it, wholly on it at once (no ease
            // from its controller), not onto its nearest grip hotspot; the shaft grip below (setupHand) keeps it round
            // the shaft there, as held.
            glm::vec3 wasPos, wasCtl;
            glm::mat3 wasTurn, wasCtlTurn;
            // wpnstate (his VR note vrtesthall_2026-12-02_17-36-33: "this should work systematically for all weapons,
            // also the melee weapons"): any weapon the hand held a moment ago off its handle (the server's
            // vr_embed_handle leaves a hand that stabbed it in off its grip, vr_hold_offgrip, off the handle bit), as
            // the pole's shaft (the hand's own weapon's pose: setupHand's note).
            if (!pin.byHandle && poleGripWas(hand, e, wasPos, wasTurn, &wasCtl, &wasCtlTurn))
            {
                pin.local        = turn * (wasPos - glm::vec3{e.origin[0], e.origin[1], e.origin[2]});
                pin.localTurn    = turn * wasTurn;
                pin.ctlLocal     = turn * (wasCtl - glm::vec3{e.origin[0], e.origin[1], e.origin[2]});
                pin.ctlLocalTurn = turn * wasCtlTurn;
                pin.spot         = -1;
                pin.weight       = 1.f;
                pin.wasHeld      = true;
                if (vr_debug_axestick.value >= 1)
                {
                    Con_Printf("embedpin: hand %d stays where it held the pole's shaft (%.1f units from its controller)\n",
                               hand,
                               glm::distance(wasPos, s.pos[hand]));
                }
            }
        }
    }
    pin.on = stat > 0 && embedPinUsable(pin);
    if (!pin.on)
    {
        pin.lead = glm::vec3{0.f};
        pin.seen = glm::vec3{0.f};
    }
    if (!pin.on && pin.weight > 0.f)
    {
        // Off it: from where it was drawn on it, eased to its controller.
        pin.releaseFrom = pin.weight * pin.weight * (3.f - 2.f * pin.weight);
        pin.relPos      = pin.lastOnPos - pin.lastCtlPos;
        pin.relTurn     = glm::normalize(
            glm::quat_cast(anglesBasis(pin.lastOnRot)) * glm::inverse(glm::quat_cast(anglesBasis(pin.lastCtlRot))));
        pin.bodyEase            = flatplay::active();
        const glm::mat3 invBody = glm::transpose(embedBodyTurn());
        pin.bodyRel             = invBody * (pin.lastOnPos - embedBodyPos());
        pin.bodyRelTurn         = invBody * anglesBasis(pin.lastOnRot);
        pin.release             = 1.f;
        pin.weight              = 0.f;
    }
    pin.easing = false;
    if (pin.on)
    {
        pin.bodyEase = false;
        pin.weight   = za::fmin(1.f, pin.weight + dt / embedPinIn);
        return;
    }
    if (pin.release <= 0.f)
    {
        pin.bodyEase       = false;
        pin.weaponOffValid = false;
        return;
    }
    pin.release   = za::fmax(0.f, pin.release - dt / za::fmax(vr_embed_free_ease.value, 0.001f));
    const float w = pin.releaseFrom * pin.release * pin.release * (3.f - 2.f * pin.release);
    pin.easing    = true;
    pin.bodyW     = w;
    pin.easePivot = s.pos[hand];
    if (pin.bodyEase)
    {
        // Flat play: one shared arm-clamped ease from where the hand left the blade (carried by the player's body)
        // to the current controller pose, applied identically to both the drawn weapon and the drawn hand.
        const glm::mat3 bodyTurn = embedBodyTurn();
        const glm::mat3 wantTurn = bodyTurn * pin.bodyRelTurn;
        const glm::mat3 ctlBasis = anglesBasis(s.rot[hand]);
        glm::quat       relTurn  = glm::normalize(glm::quat_cast(wantTurn * glm::transpose(ctlBasis)));
        if (relTurn.w < 0.f)
        {
            relTurn = -relTurn;
        }
        pin.easeTurn             = glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, relTurn, w);
        const glm::vec3 easedRot = basisAngles(glm::mat3_cast(pin.easeTurn) * ctlBasis);
        const glm::vec3 from     = embedBodyPos() + bodyTurn * pin.bodyRel;
        glm::vec3       easedPos = glm::mix(pin.easePivot, from, w);
        keepOnArm(hand, pin.easePivot, easedPos, easedRot);
        pin.easeOff = easedPos - pin.easePivot;
    }
    else
    {
        pin.easeOff  = pin.relPos * w;
        pin.easeTurn = glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, pin.relTurn, w);
    }
    const float offset = glm::length(pin.easeOff);
    embedProbe.step = za::fmax(embedProbe.step,
                               za::fmax(offset - pin.lastOffset, pin.lastOffset - offset) / units::metresToUnits() * 100.f);
    pin.lastOffset = offset;
    embedProbeWrite();
}

bool embedPinGroundSpot(const hands::State& s, int hand)
{
    const EmbedPin& pin = vh().embedPins[hand];
    if (!s.valid || !pin.on || pin.byHandle || !embedPinUsable(pin) || !vr_weapon_grab_anywhere.value)
    {
        return false;
    }
    const entity_t& e    = cl_entities[pin.ent];
    const int       slot = e.model->type == mod_alias ? weapons::slotForModel(e.model) : -1;
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return false;
    }
    // The hand where it is drawn on it (its pin's pose in the weapon's axes; on a hotspot, that hotspot's point), the
    // weapon carried as it lies from there (updateGroundSpots' anywhere: its handle's pose, setupWeapon's undone).
    const glm::mat3 turn = entityTurn(e);
    const glm::vec3 origin{e.origin[0], e.origin[1], e.origin[2]};
    glm::vec3       at = origin + turn * pin.local;
    if (pin.spot >= 0)
    {
        at = glm::vec3{hotspotFrame(e, false) * glm::vec4{weapons::hotspot(slot, pin.spot).pos, 1.f}};
    }
    const glm::vec3 ctl      = origin + turn * pin.ctlLocal;
    const glm::vec3 ctlRot   = basisAngles(turn * pin.ctlLocalTurn);
    const glm::mat3 fistTurn = anglesBasis(weaponAngleOffsets(weapons::fistSlot(), hand == HAND_OFF));
    // (drawn: where it is drawn on it; a hand that held the weapon a moment ago, as it was drawn then)
    const glm::vec3 handRot = pin.wasHeld && pin.spot < 0 ? basisAngles(turn * pin.localTurn)
                                                          : basisAngles(anglesBasis(ctlRot) * fistTurn);
    // blades4 (test 45 "sword grab blade"): weaponTurn undone by its turns (handTurnOfWeapon), not by its Euler angles less
    // the offsets, right only for a weapon lying level: a sword stuck pitched in a body, gripped up its blade, came out
    // carried with the hand 14 units off the blade (the hand as far from its handle, the sword turned about it).
    const glm::vec3 holderRot = handTurnOfWeapon(glm::vec3{-e.angles[0], e.angles[1], e.angles[2]}, slot, false);
    twohand::recordGroundSpot(hand, pin.ent, twohand::anywhereSpot, ctl, ctlRot, origin, holderRot, false, at, handRot);
    return true;
}

glm::vec3 embedPinSeenOf(int hand)
{
    return hand == HAND_OFF || hand == HAND_MAIN ? vh().embedPins[hand].seen : glm::vec3{0.f};
}

glm::vec3 embedPinLeadOf(int hand)
{
    return hand == HAND_OFF || hand == HAND_MAIN ? vh().embedPins[hand].lead : glm::vec3{0.f};
}

bool embedPinEasingOf(int hand)
{
    return (hand == HAND_OFF || hand == HAND_MAIN) && (vh().embedPins[hand].easing || vh().embedPins[hand].release > 0.f);
}

bool embedEase(int hand, EmbedEase& out)
{
    const EmbedPin& pin = vh().embedPins[hand];
    if (!pin.easing)
    {
        return false;
    }
    out = {pin.easePivot, pin.easeOff, pin.easeTurn};
    return true;
}

void embedEaseWeapon(int hand, const glm::vec3& pre, const glm::mat3& preTurn, const glm::vec3& drawn, const glm::mat3& drawnTurn)
{
    EmbedPin& pin       = vh().embedPins[hand];
    pin.weaponPre       = pre;
    pin.weaponPreTurn   = preTurn;
    pin.weaponDrawn     = drawn;
    pin.weaponDrawnTurn = drawnTurn;
    pin.weaponPreSet    = true;
}

namespace
{
// vr_embed_probe: a hand easing off a blade with a weapon in it: the drawn hand (`pre` as placed before the ease, `pos`
// as drawn) from where it holds the weapon as drawn (the hand's place on it before the ease, carried by the weapon's
// own move); the weapon's step.
void embedEaseProbe(const hands::State& s, int hand, const glm::vec3& pre, const glm::vec3& pos)
{
    EmbedPin& pin = vh().embedPins[hand];
    if (!vr_embed_probe.string[0] || !pin.weaponPreSet)
    {
        return;
    }
    const float     toCm = 100.f / units::metresToUnits();
    const glm::vec3 grip = pin.weaponDrawn +
                           pin.weaponDrawnTurn * (glm::transpose(pin.weaponPreTurn) * (pre - pin.weaponPre));
    embedProbe.grip      = za::fmax(embedProbe.grip, glm::distance(pos, grip) * toCm);
    const glm::vec3 off  = pin.weaponDrawn - s.pos[hand];
    if (pin.weaponOffValid)
    {
        embedProbe.wstep = za::fmax(embedProbe.wstep, glm::distance(off, pin.weaponOff) * toCm);
    }
    pin.weaponOff      = off;
    pin.weaponOffValid = true;
    embedProbe.eased++;
    embedProbeWrite();
}


void skewerDrawnHand(const hands::State& s, int hand, glm::vec3& pos, glm::vec3& rot)
{
    SkewerPin&  pin   = vh().skewerPins[hand];
    const float dt    = pin.last >= 0.0 ? static_cast<float>(CLAMP(0.0, vr_gametime - pin.last, 0.1)) : 0.f;
    pin.last          = vr_gametime;
    const int  num    = svstatus::local().active ? qvr::localpose::host().hands.skewerGripped(CL_SeatIndex(), hand) : 0;
    const bool usable = num > 0 && num < cl.num_entities && cl_entities[num].model;
    if (usable && (num != pin.ent || pin.weight <= 0.f))
    {
        const entity_t& e    = cl_entities[num];
        const glm::mat3 turn = glm::transpose(entityTurn(e));
        pin.ent              = num;
        pin.local            = turn * (s.pos[hand] - glm::vec3{e.origin[0], e.origin[1], e.origin[2]});
        pin.localTurn        = turn * anglesBasis(s.rot[hand]);
        // On its drawn surface, where the QC's hold has the hand (VR_Skewer_Grip's .vr_skewer_gripd from its middle:
        // the carried props' fit of the fist to the model, held::surfaceFit): the hand snaps onto the gib as it takes
        // hold (his note 2026-11-12 19:52). It was put on a ball of the model's box's size round its middle, 9 cm off a
        // gib1, more off a limb. (vr_embed_probe_gibsnap: cm it snapped.)

        glm::vec3 at{}, origin{}, angles{};
        if (qvr::localpose::host().hands.skewerPoint(num, at, origin, angles))
        {
            entity_t server{};
            for (int i = 0; i < 3; i++)
                server.angles[i] = angles[i];
            const glm::vec3 local = glm::transpose(entityTurn(server)) * (at - origin);
            if (vr_embed_probe.string[0])
            {
                Cvar_SetValueQuick(&vr_embed_probe_gibsnap, glm::distance(local, pin.local) / units::metresToUnits() * 100.f);
            }
            pin.local = local;
        }
    }
    pin.weight = usable ? za::fmin(1.f, pin.weight + dt / embedPinIn) : 0.f;
    if (pin.weight <= 0.f)
    {
        return;
    }
    const entity_t& e     = cl_entities[pin.ent];
    const glm::mat3 turn  = entityTurn(e);
    const glm::vec3 onPos = glm::vec3{e.origin[0], e.origin[1], e.origin[2]} + turn * pin.local;
    const float     w     = pin.weight * pin.weight * (3.f - 2.f * pin.weight);
    pos                   = glm::mix(pos, onPos, w);
    rot = basisAngles(glm::mat3_cast(glm::slerp(glm::quat_cast(anglesBasis(rot)), glm::quat_cast(turn * pin.localTurn), w)));
    if (pin.weight >= 1.f)
    {
        embedProbe.gib = za::fmax(embedProbe.gib, glm::distance(pos, onPos) / units::metresToUnits() * 100.f);
        embedProbe.gibCtl = za::fmax(embedProbe.gibCtl, glm::distance(s.pos[hand], onPos) / units::metresToUnits() * 100.f);
    }
    embedProbeWrite();
}

// The weapon's slot `hand` is drawn holding by its handle, on a blade in a body (-1: not so). Its blade's entity in `out`.
[[nodiscard]] int embedHandleSlot(int hand)
{
    const EmbedPin& pin = vh().embedPins[hand];
    return pin.weight > 0.f && pin.byHandle && embedPinUsable(pin) ? weapons::slotForModel(cl_entities[pin.ent].model) : -1;
}

// vr_embed_probe: the hand of `hand` as drawn (`pos`, `handRot`) from the weapon it holds, in the weapon's own frame.
// `armed`: the weapon in it, kept. Else on a blade's handle (wholly on it): how far that is from the hand's place on
// the same weapon held (cm, degrees; the most): the hand on an embedded handle is the hand that holds that blade (his
// note 2026-11-12).
void embedGripProbe(int hand, bool armed, int slot, const glm::vec3& pos, const glm::vec3& handRot)
{
    if (!vr_embed_probe.string[0])
    {
        return;
    }
    const EmbedPin& pin = vh().embedPins[hand];
    // (flatembed4: nor a hand flat play holds back on its arm, short of the handle (pin.lead): that is the arm's reach,
    // not the hand slipping on the blade as drawn.)
    if (!armed && (!pin.on || !pin.byHandle || pin.weight < 1.f || glm::length(pin.lead) > 0.01f))
    {
        return;
    }
    const entity_t& e       = armed ? entities().weapon[hand].ent : cl_entities[pin.ent];
    const glm::mat3 turn    = glm::transpose(entityTurn(e));
    const glm::vec3 relPos  = turn * (pos - glm::vec3{e.origin[0], e.origin[1], e.origin[2]});
    const glm::mat3 relTurn = turn * anglesBasis(handRot);
    if (armed)
    {
        embedProbe.heldPos[hand]  = relPos;
        embedProbe.heldTurn[hand] = relTurn;
        embedProbe.heldSlot[hand] = slot;
        return;
    }
    if (embedProbe.heldSlot[hand] != slot)
    {
        return;
    }
    const glm::quat q     = glm::normalize(glm::quat_cast(relTurn * glm::transpose(embedProbe.heldTurn[hand])));
    embedProbe.handleOff  = za::max(embedProbe.handleOff,
                                    glm::distance(relPos, embedProbe.heldPos[hand]) / units::metresToUnits() * 100.f);
    embedProbe.handleTurn = za::max(embedProbe.handleTurn, glm::degrees(2.f * za::acos(za::min(1.f, za::fabs(q.w)))));
}
} // namespace

namespace
{
constexpr float ropeGripSkin = 0.15f; // (ropes8a) units the palm stays off a pole's surface (ropeGrip)
constexpr int ropeShapeIds = 4000; // (ropes8a) keptShape ids of the ropes' cylinders (ropeHeld): -(this + quarter units across)
constexpr int   ropeShapeSides = 16;
constexpr float ropeShapeHalf  = 8.f; // units along it either way
// seat-shared: scratch, filled and read in one call (ropes8a: ropeGrip's: the hand as last drawn, its parts)
za::Vector<glm::vec4>      ropeGripVerts;
za::Vector<view::HandPart> ropeGripParts; // seat-shared: likewise

constexpr float limbEaseTime = 0.1f; // s
constexpr float tugDrawnMost = 1.f;  // m: the most a tug's hand is drawn off its controller (it lets go well before)
constexpr float dragRestMost = 20.f; // cm: the least a dragged prop's palm is slid to rest on its surface (limbDrawnHand)

constexpr float layFitMost = 1.f; // cm: the grasp's palm fit at most on a flat hand laid on what it holds (layOnSurface)

// The shortest turn taking the unit direction `from` to the unit direction `to`.
[[nodiscard]] glm::quat turnBetween(const glm::vec3& from, const glm::vec3& to)
{
    const float d = glm::dot(from, to);
    if (d < -0.9999f)
    {
        glm::vec3 axis = glm::cross(glm::vec3{1.f, 0.f, 0.f}, from);
        if (glm::length(axis) < 0.1f)
        {
            axis = glm::cross(glm::vec3{0.f, 1.f, 0.f}, from);
        }
        return glm::angleAxis(glm::pi<float>(), glm::normalize(axis));
    }
    const glm::vec3 c = glm::cross(from, to);
    return glm::normalize(glm::quat{1.f + d, c.x, c.y, c.z});
}

// The world direction of `shape`'s longest extent (its rest triangles' box in its own frame, drawn with `toWorld`): a
// limb's length. False if it has no clear one (no longer by a fifth than across).
[[nodiscard]] bool shapeLength(const grasp::Shape& shape, const glm::mat4& toWorld, glm::vec3& out)
{
    // (Its vertices' principal axis, world: a limb lies at any slant in its rest pose.)
    if (shape.tris.empty())
    {
        return false;
    }
    const glm::mat3 m{toWorld};
    glm::vec3       mid{0.f};
    for (const grasp::Triangle& t : shape.tris)
    {
        mid += m * (t.p[0] + t.p[1] + t.p[2]);
    }
    mid /= static_cast<float>(shape.tris.size() * 3);
    glm::mat3 cov{0.f};
    for (const grasp::Triangle& t : shape.tris)
    {
        for (const glm::vec3& p : t.p)
        {
            const glm::vec3 d = m * p - mid;
            cov += glm::outerProduct(d, d);
        }
    }
    glm::vec3 axis{0.577f, 0.577f, 0.577f};
    for (int i = 0; i < 12; i++)
    {
        const glm::vec3 next = cov * axis;
        if (glm::length(next) < 1e-9f)
        {
            return false;
        }
        axis = glm::normalize(next);
    }
    // (A clear length: its spread along the axis well over the spread across it.)
    const float along = glm::dot(axis, cov * axis);
    const float total = cov[0][0] + cov[1][1] + cov[2][2];
    if (along < (total - along) * 0.75f)
    {
        return false;
    }
    out = axis;
    return true;
}

// The thing's turn from its frame (`toWorld`, the scale taken out).
[[nodiscard]] glm::quat thingTurn(const glm::mat4& toWorld)
{
    glm::mat3 m{toWorld};
    for (int i = 0; i < 3; i++)
    {
        m[i] = glm::length(m[i]) > 1e-6f ? glm::normalize(m[i]) : m[i];
    }
    return glm::normalize(glm::quat_cast(m));
}

// Where a hand reaching from `pos` is laid on what it holds: the surface point `at` nearest the hold (world) and its
// unit normal `n`; false: no surface near the hold. A limb: on its side towards the hand (where the hand reaching from
// its arm, `pos`, through the hold's point meets it first), not the nearest to the hold's point (its far side, maybe:
// the arm at full stretch, keepOnArm, then drew the hand back through it).
[[nodiscard]] bool firstContact(const LimbHold& h, const glm::vec3& pos, glm::vec3& at, glm::vec3& n)
{
    const float cm   = 0.01f * units::metresToUnits();
    float       dist = 0.f;
    if (!h.shape || !grasp::signedDistance(*h.shape, h.toWorld, h.pos, 40.f * cm, dist, at, n) || glm::length(n) < 0.5f)
    {
        return false;
    }
    if (glm::vec3 hit, normal; !h.drag && glm::distance(pos, h.pos) > 1e-3f)
    {
        bool            entering = false;
        const glm::vec3 way      = glm::normalize(h.pos - pos);
        if (grasp::rayHit(*h.shape, h.toWorld, pos, h.pos + way * (30.f * cm), hit, normal, entering) && entering &&
            glm::length(normal) > 0.5f)
        {
            at = hit;
            n  = glm::normalize(normal);
            n  = glm::dot(n, way) > 0.f ? -n : n; // (its outward side: towards the hand)
        }
    }
    n = glm::normalize(n);
    return true;
}

// flatgrabhands (his flat note 2026-11-30: "the hands should sit on the grabbed object's mesh and the fingers should
// adapt to the object. Reuse the VR code path if possible. At the moment, the hands stay in a closed grip pose and
// penetrate the object significantly."): flat play's hand holding a limb or dragging a big prop has no real hand to lay
// on it, as a VR player's is: it held out at the hold pose's turn, a fist's back or knuckles in the crate and fingers
// through the limb. So it is turned so its palm faces the held thing's surface where it holds it (`h.pos`; a limb
// across its length, its grip channel along it, so the fingers wrap it), its palm's middle laid on that surface; the VR
// path then goes on as for any hand on a limb (the palm's rest, the grasp: updateGrasp closes each finger until it
// meets the mesh). The turn eased in the thing's own frame (a corner's two faces, a limb's facets: no snapping). `turn`
// (from the controller's `controller`) and `offset` (from `pos`) set; false: no surface near the hold (left as they
// were).
[[nodiscard]] bool layOnSurface(
    int              hand,
    const LimbHold&  h,
    const glm::quat& controller,
    const glm::vec3& pos,
    float            dt,
    LimbEase&        e,
    glm::quat&       turn,
    glm::vec3&       offset)
{
    const float cm = 0.01f * units::metresToUnits();
    glm::vec3   at, n;
    if (!firstContact(h, pos, at, n))
    {
        e.laid = false;
        return false;
    }
    const grip::HandFrame frame = grip::handFrame(hand, hand == HAND_OFF, true);
    glm::quat             q     = glm::normalize(turn * controller);
    q = glm::normalize(turnBetween(glm::normalize(glm::mat3_cast(q) * frame.palmNormal), -n) * q);
    if (glm::vec3 length; !h.drag && shapeLength(*h.shape, h.toWorld, length))
    {
        glm::vec3 along   = length - n * glm::dot(length, n);
        glm::vec3 channel = glm::mat3_cast(q) * frame.channelDir;
        channel -= n * glm::dot(channel, n);
        if (glm::length(along) > 0.1f && glm::length(channel) > 0.1f)
        {
            along   = glm::normalize(along);
            channel = glm::normalize(channel);
            q       = glm::normalize(turnBetween(channel, glm::dot(channel, along) < 0.f ? -along : along) * q);
        }
    }
    // (Eased in the thing's frame: its turn, the scale taken out.)
    const glm::quat thing = thingTurn(h.toWorld);
    glm::quat       local = glm::normalize(glm::inverse(thing) * q);
    if (e.laid)
    {
        local = glm::normalize(glm::slerp(e.layLocal, local, 1.f - za::exp(-dt / 0.08f)));
    }
    e.layLocal = local;
    e.laid     = true;
    q          = glm::normalize(thing * local);
    turn       = glm::normalize(q * glm::inverse(controller));
    e.layAxis  = -1.f;
    if (glm::vec3 length; !h.drag && shapeLength(*h.shape, h.toWorld, length))
    {
        e.layAxis = glm::degrees(
            za::acos(za::fmin(1.f, za::fabs(glm::dot(glm::normalize(glm::mat3_cast(q) * frame.channelDir), length)))));
    }
    constexpr float skin = 0.3f; // cm: the palm's skin on it
    offset               = at + n * (skin * cm) - glm::mat3_cast(q) * frame.palm - pos;
    return true;
}

// grabrepose (his flat note 2026-11-30: "as I drag or move objects around and they rotate or move as they're being
// grabbed, it feels like my hands also rotate and move a little bit too much with them. So I think they should smoothly
// and periodically find another pose which is the best for that particular object as it's being dragged, and try to
// keep the palms away from the player."): layOnSurface kept the hand where it took hold, turned as the thing turned
// (the hold's turn, h.turn, goes with it), so a crate tipping or a limb rolling took the wrist round with it and the
// palm off it. reposeOnSurface lays it the same way, but turned from the hold pose's own turn (the controller's: the
// least turn putting the palm to the surface), at a contact kept in the thing's frame that is weighed again every
// vr_flat_grab_repose_time, or as soon as the thing turns vr_flat_grab_repose_angle seen from the player, against
// places round the hold (rays at it from about it: layContacts); a better one by layMargin is eased to over
// vr_flat_grab_repose_ease (smoothstep; the point kept on the surface by a ray along the eased normal), the hold's
// point (the server's) unchanged.
constexpr float layReach      = 40.f;  // cm: the farthest a laid hand's contact goes from where the hold has it
constexpr float layTurnSpeed  = 360.f; // degrees a second: the fastest a laid hand turns on what it holds
constexpr float layDrawnSpeed = 1.5f;  // m/s: the fastest a laid hand moves on what it holds
constexpr float layMoveSpeed = 0.5f; // m/s: a move to a new place takes at least its length at this (vr_flat_grab_repose_ease the least)
constexpr float layPalmLeast = -0.2f; // a new place's palm facing away from the eyes at least this (-1 towards .. 1 away)
constexpr float layRayFrom      = 60.f;  // cm: the rays looking for places round the hold start this far out
constexpr float layMargin       = 0.12f; // the cost a new place must save over the present one (no flip-flopping)
constexpr float layWristWeight  = 1.f;   // the costs: per 90 degrees of the hand's turn off its hold pose,
constexpr float layPalmWeight   = 3.f;   // per the palm's facing towards the eyes (0 away .. 1 towards),
constexpr float layMoveWeight   = 0.3f;  // per layReach from the present place,
constexpr float layHandWeight   = 0.2f;  // per layReach from where the hold pose has the hand
constexpr int   layMostContacts = 18;
constexpr float layCrossWeight = 3.f; // per layCrossFull cm its place lies less than layCrossKeep cm on its own side of the other hand
constexpr float layCrossKeep = 5.f, layCrossFull = 15.f; // (both hands on one thing: they don't cross unless they must)
constexpr float layPastWeight = 1.5f; // per layPalmFar cm its arm is too short for the place (keepOnArm would draw it off there)
constexpr float layFromEnd = 8.f; // cm: ... and it is this far in from a limb's end at the least
constexpr float layAlongMost = 40.f; // degrees a headset's hand is turned at most to lie along a limb (it may hold it across)
constexpr float layPalmFar    = 15.f; // cm: its palm going this far to its place costs as much as turning it 90 degrees
constexpr float layRealEvery  = 0.25f; // s: the least between two of its moves to another place
constexpr float layRealLess   = 25.f;  // ... and only for this many degrees less off the real hand
constexpr float layInside     = 3.f;   // cm: the places round it are looked for about this far under the surface
constexpr float layForceMove  = 3.f;   // (vr_flat_grab_repose_probe move) cm: the least a forced move goes,
constexpr float layForceWorse = 0.3f;  // and the most it may cost over the present place

struct LayContact
{
    glm::vec3 at{0.f}, n{0.f}; // a surface point (world) and its outward normal
};

// Degrees of the turn `q` (the shorter way).
[[nodiscard]] float turnDegrees(glm::quat q)
{
    q = glm::normalize(q);
    return glm::degrees(2.f * za::acos(za::fmin(1.f, za::fabs(q.w))));
}

// The way `hand`'s fingers point, in its frame (across the grip channel from the palm; the off hand's frame is mirrored).
[[nodiscard]] glm::vec3 fingersWay(int hand, const grip::HandFrame& frame)
{
    const glm::vec3 f = glm::cross(frame.palmNormal, frame.channelDir);
    return glm::length(f) > 1e-4f ? glm::normalize(f) * (hand == HAND_OFF ? -1.f : 1.f) : glm::vec3{1.f, 0.f, 0.f};
}

// A laid hand's turn on a surface of outward normal `n`: the hold pose's turn `controller` turned the least way to put the
// palm to it, then about the normal so the fingers go on the way the arm reaches (`reach`, from the shoulder, across the
// surface: the wrist least bent; as it reaches more straight into the surface, the hold pose's roll kept); on a limb
// (`length` its length's way, non-zero) the grip channel then turned along it, the way `along` (kept unless the channel is
// well past across it, then the nearer; 0: the nearer) and `along` set to the way taken. At most `alongMost` degrees of
// that turn (a headset's hand: a real one, that may hold a limb across).
[[nodiscard]] glm::quat laidTurn(
    int                    hand,
    const grip::HandFrame& frame,
    const glm::quat&       controller,
    const glm::vec3&       n,
    const glm::vec3&       reach,
    const glm::vec3&       length,
    glm::vec3&             along,
    float                  alongMost = 180.f)
{
    glm::quat q = glm::normalize(turnBetween(glm::normalize(glm::mat3_cast(controller) * frame.palmNormal), -n) * controller);
    {
        // (With half the hold pose's fingers' way: reaching straight into the surface, the reach's way across it is
        // nothing, and wouldn't hold the roll still.)
        const glm::vec3 hold = glm::mat3_cast(controller) * fingersWay(hand, frame);
        glm::vec3       want = reach + hold * 0.5f;
        want -= n * glm::dot(want, n);
        glm::vec3 f = glm::mat3_cast(q) * fingersWay(hand, frame);
        f -= n * glm::dot(f, n);
        const float across = glm::length(want);
        if (across > 0.1f && glm::length(f) > 0.1f)
        {
            const glm::vec3 w = want / across;
            f                 = glm::normalize(f);
            const float by    = za::atan2(glm::dot(glm::cross(f, w), n), glm::dot(f, w));
            const float k     = za::clamp((across - 0.1f) / 0.3f, 0.f, 1.f);
            q                 = glm::normalize(glm::angleAxis(by * k * k * (3.f - 2.f * k), n) * q);
        }
    }
    glm::vec3 a       = length - n * glm::dot(length, n);
    glm::vec3 channel = glm::mat3_cast(q) * frame.channelDir;
    channel -= n * glm::dot(channel, n);
    if (glm::length(a) > 0.1f && glm::length(channel) > 0.1f)
    {
        a       = glm::normalize(a);
        channel = glm::normalize(channel);
        if (glm::length(along) > 0.5f)
        {
            a = glm::dot(a, along) < 0.f ? -a : a;
            a = glm::dot(channel, a) < -0.35f ? -a : a;
        }
        else
        {
            a = glm::dot(channel, a) < 0.f ? -a : a;
        }
        along              = a;
        const glm::quat to = turnBetween(channel, a);
        const float     by = turnDegrees(to);
        q = glm::normalize((by > alongMost ? glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, to, alongMost / by) : to) * q);
    }
    return q;
}

// Where `hand`'s arm reaches from: its shoulder at rest (avatar::restShoulders; flat play stands the hands on these).
[[nodiscard]] glm::vec3 handShoulder(int hand)
{
    glm::vec3 shoulders[2];
    avatar::restShoulders(hands::current(), shoulders, 1.f);
    return shoulders[hand == HAND_OFF ? 0 : 1];
}

// Degrees `hand`'s wrist bends turned `q` (world) with its arm reaching the unit way `reach`: its fingers' way off the
// forearm's (the shoulder's way to the hand standing for it). 0 straight; a palm flat on a wall ahead, fingers up: 90.
[[nodiscard]] float wristBend(int hand, const grip::HandFrame& frame, const glm::quat& q, const glm::vec3& reach)
{
    return glm::degrees(za::acos(za::clamp(glm::dot(glm::mat3_cast(q) * fingersWay(hand, frame), reach), -1.f, 1.f)));
}

// Places on the held thing round where the hold has it (`h.pos`), seen from about it: rays at the hold's point from
// round it (a limb: round its length `length`; else the world's axes and diagonals), from the eyes' side and from the
// hand's (`pos`), each meeting the surface going in, within layReach of the hold. The count put in `out`.
[[nodiscard]] int layContacts(const LimbHold&  h,
                              const glm::vec3& pos,
                              const glm::vec3& eye,
                              const glm::vec3& length,
                              LayContact*      out) // (layMostContacts of them)
{
    const float cm = 0.01f * units::metresToUnits();
    glm::vec3   ways[layMostContacts];
    int         count = 0;
    const auto  add   = [&](const glm::vec3& w)
    {
        if (count < layMostContacts && glm::length(w) > 1e-3f)
        {
            ways[count++] = glm::normalize(w);
        }
    };
    add(eye - h.pos);
    add(pos - h.pos);
    if (glm::length(length) > 0.5f)
    {
        const glm::vec3 side = glm::normalize(
            glm::cross(length, za::fabs(length.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f}));
        const glm::vec3 up = glm::cross(length, side);
        for (int i = 0; i < 8; i++)
        {
            const float a = static_cast<float>(i) * glm::two_pi<float>() / 8.f;
            add(side * za::cos(a) + up * za::sin(a));
        }
    }
    else
    {
        for (int i = 0; i < 3; i++)
        {
            glm::vec3 w{0.f};
            w[i] = 1.f;
            add(w);
            add(-w);
        }
        for (int i = 0; i < 8; i++)
        {
            add(glm::vec3{(i & 1) ? 1.f : -1.f, (i & 2) ? 1.f : -1.f, (i & 4) ? 1.f : -1.f});
        }
    }
    int found = 0;
    for (int i = 0; i < count; i++)
    {
        glm::vec3 at, normal;
        bool      entering = false;
        if (!grasp::rayHit(*h.shape, h.toWorld, h.pos + ways[i] * (layRayFrom * cm), h.pos - ways[i] * (15.f * cm), at, normal, entering) ||
            !entering || glm::length(normal) < 0.5f || glm::distance(at, h.pos) > layReach * cm)
        {
            continue;
        }
        out[found++] = LayContact{at, glm::normalize(normal)};
    }
    return found;
}

// Where a headset's hand is laid on what it holds, its palm at `palm` (the real one as it takes hold, the drawn one's
// place as it moves on): the place round there (the surface nearest it, the one the real palm faces, and those about:
// layContacts) that asks the least of the real hand, by how far the palm goes and how far the hand turns to lie there.
// False: no surface near.
[[nodiscard]] bool palmContact(
    int                    hand,
    const LimbHold&        h,
    const grip::HandFrame& frame,
    const glm::quat&       controller,
    const glm::vec3&       palm,
    const glm::vec3&       eye,
    const glm::vec3&       length,
    glm::vec3&             at,
    glm::vec3&             n)
{
    const float     cm     = 0.01f * units::metresToUnits();
    const glm::vec3 facing = glm::normalize(glm::mat3_cast(controller) * frame.palmNormal);
    LayContact      near;
    float           d = 0.f;
    if (!grasp::signedDistance(*h.shape, h.toWorld, palm, layReach * cm, d, near.at, near.n) || glm::length(near.n) < 0.5f)
    {
        return false;
    }
    near.n            = glm::normalize(near.n);
    const auto costOf = [&](const LayContact& c)
    {
        glm::vec3       along{0.f};
        const glm::quat q = laidTurn(hand, frame, controller, c.n, glm::vec3{0.f}, length, along, layAlongMost);
        return turnDegrees(glm::inverse(controller) * q) / 90.f + glm::distance(c.at, palm) / (layPalmFar * cm);
    };
    LayContact best = near;
    float      cost = costOf(near);
    const auto take = [&](const LayContact& c)
    {
        if (const float k = costOf(c); k < cost)
        {
            best = c;
            cost = k;
        }
    };
    LayContact      ahead;
    bool            entering = false;
    const glm::vec3 from = palm - facing * (layPalmFar * cm), to = palm + facing * (layPalmFar * 2.f * cm);
    if (grasp::rayHit(*h.shape, h.toWorld, from, to, ahead.at, ahead.n, entering) && entering && glm::length(ahead.n) > 0.5f)
    {
        ahead.n = glm::normalize(ahead.n);
        take(ahead);
    }
    LimbHold round = h;
    round.pos      = near.at - near.n * (layInside * cm);
    LayContact found[layMostContacts];
    const int  count = layContacts(round, palm, eye, length, found);
    for (int i = 0; i < count; i++)
    {
        take(found[i]);
    }
    at = best.at;
    n  = best.n;
    return true;
}

// A headset's hand (`own` false: flat play's, that has no real hand behind it) keeps the place it took (palmContact),
// and its own roll about the surface: only what puts its palm there is added to the controller's turn.
[[nodiscard]] bool reposeOnSurface(
    int              hand,
    const LimbHold&  h,
    const glm::quat& controller,
    const glm::vec3& pos,
    float            dt,
    LimbEase&        e,
    glm::quat&       turn,
    glm::vec3&       offset)
{
    const float cm = 0.01f * units::metresToUnits();
    if (!h.shape)
    {
        e.laid = e.layHas = false;
        return false;
    }
    const grip::HandFrame frame   = grip::handFrame(hand, hand == HAND_OFF, true);
    const glm::quat       thing   = thingTurn(h.toWorld);
    const glm::mat4       toLocal = glm::inverse(h.toWorld);
    glm::vec3             length{0.f};
    if (h.drag || !shapeLength(*h.shape, h.toWorld, length))
    {
        length = glm::vec3{0.f};
    }
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const bool      real      = !flatplay::active();
    const float     alongMost = real ? layAlongMost : 180.f;
    const glm::vec3 shoulder  = handShoulder(hand);
    const auto      reachTo   = [&](const glm::vec3& p)
    { return !real && glm::length(p - shoulder) > 1e-3f ? glm::normalize(p - shoulder) : glm::vec3{0.f}; };
    // How far (units) the wrist of flat play's hand lying at `c`, turned `q`, would be past its arm's reach.
    const auto pastArm = [&](const LayContact& c, const glm::quat& q)
    {
        glm::vec3 from{0.f};
        float     most = 0.f;
        if (real || h.drag || !avatar::embedReachNow(hand, reachHead(), from, most))
        {
            return 0.f;
        }
        const glm::vec3 wrist = c.at - glm::mat3_cast(q) * frame.palm +
                                wristOffsetFor(hand, basisAngles(glm::mat3_cast(q)));
        return za::fmax(glm::distance(wrist, from) - most, 0.f);
    };
    const float     viewYaw  = cl.viewangles[YAW];
    const glm::quat thingRel = glm::normalize(
        glm::inverse(glm::angleAxis(glm::radians(viewYaw), glm::vec3{0.f, 0.f, 1.f})) * thing);
    // (Taken: the contact as layOnSurface first finds it, the pose he liked.)
    if (!e.laid || !e.layHas || e.layNum != h.num || e.layPart != h.part)
    {
        glm::vec3       at, n;
        const glm::vec3 palm = pos + glm::mat3_cast(controller) * frame.palm;
        if (!(real ? palmContact(hand, h, frame, controller, palm, eye, length, at, n) : firstContact(h, pos, at, n)))
        {
            e.laid = e.layHas = false;
            return false;
        }
        e.laid  = false;
        e.layAt = e.layFromAt = glm::vec3{toLocal * glm::vec4{at, 1.f}};
        e.layN = e.layFromN = glm::inverse(thing) * n;
        e.layEase           = 1.f;
        e.layCheck.mark();
        e.layThingRel = thingRel;
        e.layAlong    = glm::vec3{0.f};
        e.layNum      = h.num;
        e.layPart     = h.part;
        e.layHas      = true;
        e.layDrawnHas = false;
    }
    // The contact now, eased from the last towards the new one.
    e.layEase               = za::fmin(1.f, e.layEase + dt / za::fmax(e.layEaseTime, 0.01f));
    const float     s       = e.layEase * e.layEase * (3.f - 2.f * e.layEase);
    const glm::vec3 atLocal = glm::mix(e.layFromAt, e.layAt, s);
    glm::vec3       nLocal  = glm::mix(e.layFromN, e.layN, s);
    nLocal                  = glm::length(nLocal) > 1e-3f ? glm::normalize(nLocal) : e.layN;
    glm::vec3       at{h.toWorld * glm::vec4{atLocal, 1.f}};
    const glm::vec3 n = glm::normalize(thing * nLocal);
    if (e.layEase < 1.f)
    {
        // (Kept on the surface along the eased normal: round a corner the straight way cuts through it.)
        glm::vec3 hit, normal;
        bool      entering = false;
        float     dist     = 0.f;
        if (grasp::rayHit(*h.shape, h.toWorld, at + n * (30.f * cm), at - n * (30.f * cm), hit, normal, entering) && entering)
        {
            at = hit;
        }
        else if (grasp::signedDistance(*h.shape, h.toWorld, at, 30.f * cm, dist, hit, normal))
        {
            at = hit; // (a thin limb the ray missed: its nearest point)
        }
    }
    glm::vec3 along = glm::length(e.layAlong) > 0.5f ? glm::normalize(thing * e.layAlong) : glm::vec3{0.f};
    // Weighed again: every vr_flat_grab_repose_time, or the thing turned vr_flat_grab_repose_angle seen from the player.
    const float     every = vr_flat_grab_repose_time.value, angle = vr_flat_grab_repose_angle.value;
    const LimbEase& other  = limbEase()[1 - hand];
    const bool      shared = other.layHas && other.layNum == h.num && other.blend > 0.f;
    if (!real && e.layEase >= 1.f &&
        (e.layForce || (every > 0.f && !e.layCheck.within(every)) ||
         (angle > 0.f && turnDegrees(glm::inverse(e.layThingRel) * thingRel) >= angle)))
    {
        const bool force = e.layForce;
        e.layForce       = false;
        e.layCheck.mark();
        e.layThingRel = thingRel;
        // (The other hand on the same thing: this one's side of it, as seen; without, zero.)
        glm::vec3 mySide{0.f};
        if (shared)
        {
            mySide = anglesBasis(glm::vec3{0.f, viewYaw, 0.f})[1];
            mySide *= glm::dot(shoulder - handShoulder(1 - hand), mySide) < 0.f ? -1.f : 1.f;
        }
        const auto crossed = [&](const glm::vec3& p)
        {
            return glm::length(mySide) < 0.5f
                       ? 0.f
                       : za::clamp((layCrossKeep * cm - glm::dot(p - other.layWorld, mySide)) / (layCrossFull * cm), 0.f, 1.f);
        };
        const auto cost = [&](const LayContact& c)
        {
            glm::vec3       a       = along;
            const glm::quat q       = laidTurn(hand, frame, controller, c.n, reachTo(c.at), length, a);
            const float     wrist   = wristBend(hand, frame, q, reachTo(c.at)) / 90.f;
            const glm::vec3 away    = glm::length(c.at - eye) > 1e-3f ? glm::normalize(c.at - eye) : n;
            const float     towards = (1.f - glm::dot(-c.n, away)) * 0.5f;
            return layWristWeight * wrist + layPalmWeight * towards +
                   layCrossWeight * crossed(c.at - glm::mat3_cast(q) * frame.palm) +
                   layMoveWeight * glm::distance(c.at, at) / (layReach * cm) +
                   layHandWeight * glm::distance(c.at, pos) / (layReach * cm) +
                   layPastWeight * pastArm(c, q) / (layPalmFar * cm);
        };
        LayContact found[layMostContacts + 1];
        int        count = layContacts(h, pos, eye, length, found);
        // (And the place on it nearest the shoulder: a body on the floor is held at its arm's very reach. A limb's: a
        // hand's width in from its end, where the fingers would close past it.)
        if (LayContact near; pastArm(LayContact{at, n}, thing * e.layLocal) > 0.f)
        {
            float d = 0.f;
            if (grasp::signedDistance(*h.shape, h.toWorld, shoulder, 3.f * units::metresToUnits(), d, near.at, near.n) &&
                glm::length(near.n) > 0.5f)
            {
                if (glm::length(length) > 0.5f)
                {
                    glm::vec3 mid{0.f};
                    for (const grasp::Triangle& t : h.shape->tris)
                    {
                        mid += t.p[0] + t.p[1] + t.p[2];
                    }
                    mid = glm::vec3{h.toWorld * glm::vec4{mid / (3.f * static_cast<float>(h.shape->tris.size())), 1.f}};
                    const float     along = glm::dot(mid - near.at, length);
                    const glm::vec3 in    = near.at + length * za::clamp(along, -layFromEnd * cm, layFromEnd * cm) +
                                            glm::normalize(shoulder - near.at) * (layFromEnd * cm);
                    (void)grasp::signedDistance(*h.shape, h.toWorld, in, layReach * cm, d, near.at, near.n);
                }
                near.n         = glm::length(near.n) > 0.5f ? glm::normalize(near.n) : n;
                found[count++] = near;
            }
        }
        const float now  = cost(LayContact{at, n});
        int         best = -1;
        // (A forced move: to the best place at least layForceMove off, if not much worse.)
        float bestCost = force ? now + layForceWorse : now - layMargin;
        for (int i = 0; i < count; i++)
        {
            // (Not a palm turned to the player: his "try to keep the palms away from the player".)
            const glm::vec3 away = glm::length(found[i].at - eye) > 1e-3f ? glm::normalize(found[i].at - eye) : n;
            if (const float c = cost(found[i]);
                c < bestCost && glm::distance(found[i].at, at) > (force ? layForceMove : 1.f) * cm &&
                glm::dot(-found[i].n, away) >= layPalmLeast)
            {
                // A long slide across a rounded limb can cut through it and jump between opposite faces.
                // Choose another contact if the midpoint is further than a centimetre from the skin.
                if (!h.drag)
                {
                    glm::vec3 hit;
                    bool      inside = false;
                    const float gap = grasp::surfaceDistance(*h.shape, h.toWorld, (at + found[i].at) * 0.5f, cm, hit, inside);
                    if (gap < 0.f || gap > cm)
                    {
                        continue;
                    }
                }
                best     = i;
                bestCost = c;
            }
        }
        if (best >= 0)
        {
            e.layFromAt   = atLocal;
            e.layFromN    = nLocal;
            e.layAt       = glm::vec3{toLocal * glm::vec4{found[best].at, 1.f}};
            e.layN        = glm::inverse(thing) * found[best].n;
            e.layEase     = 0.f;
            e.layEaseTime = za::fmax(vr_flat_grab_repose_ease.value,
                                     glm::distance(found[best].at, at) / (layMoveSpeed * units::metresToUnits()));
            e.probeMoves++;
        }
    }
    glm::quat q = laidTurn(hand, frame, controller, n, reachTo(at), length, along, alongMost);
    // A headset's hand, the thing twisted under it (a body falling over, the wrist turned): on to the place its palm
    // would take now, once lying where it is would turn it further off the real hand than vr_ragdoll_hand_turn, and
    // there it would lie layRealLess nearer to it (else a writhing limb would have the hand crawl round it).
    if (real && e.layEase >= 1.f && !e.layCheck.within(layRealEvery) &&
        turnDegrees(glm::inverse(controller) * q) > za::fmax(vr_ragdoll_hand_turn.value, 0.f))
    {
        e.layCheck.mark();
        glm::vec3 nextAt, nextN;
        glm::vec3 nextAlong{0.f};
        if (palmContact(hand, h, frame, controller, at, eye, length, nextAt, nextN) &&
            turnDegrees(glm::inverse(controller) *
                        laidTurn(hand, frame, controller, nextN, glm::vec3{0.f}, length, nextAlong, alongMost)) +
                    layRealLess <
                turnDegrees(glm::inverse(controller) * q))
        {
            e.layFromAt   = atLocal;
            e.layFromN    = nLocal;
            e.layAt       = glm::vec3{toLocal * glm::vec4{nextAt, 1.f}};
            e.layN        = glm::inverse(thing) * nextN;
            e.layEase     = 0.f;
            e.layEaseTime = za::fmax(vr_flat_grab_repose_ease.value,
                                     glm::distance(nextAt, at) / (layMoveSpeed * units::metresToUnits()));
            along         = glm::vec3{0.f};
            e.probeMoves++;
        }
    }
    e.layAlong = glm::length(along) > 0.5f ? glm::inverse(thing) * along : glm::vec3{0.f};
    // (Eased in the thing's frame, as layOnSurface's, and no faster than layTurnSpeed on it: no snap.)
    glm::quat local = glm::normalize(glm::inverse(thing) * q);
    if (e.laid)
    {
        local            = glm::normalize(glm::slerp(e.layLocal, local, 1.f - za::exp(-dt / 0.08f)));
        const float step = turnDegrees(glm::inverse(e.layLocal) * local), most = layTurnSpeed * dt;
        if (step > most)
        {
            local = glm::normalize(glm::slerp(e.layLocal, local, most / step));
        }
    }
    e.layLocal = local;
    e.laid     = true;
    q          = glm::normalize(thing * local);
    turn       = glm::normalize(q * glm::inverse(controller));
    e.layAxis = glm::length(length) > 0.5f
                    ? glm::degrees(za::acos(
                          za::fmin(1.f, za::fabs(glm::dot(glm::normalize(glm::mat3_cast(q) * frame.channelDir), length)))))
                    : -1.f;
    constexpr float skin = 0.3f; // cm: the palm's skin on it
    offset               = at + n * (skin * cm) - glm::mat3_cast(q) * frame.palm - pos;
    // (And no faster than layDrawnSpeed on it: a limb's facets, a hold's part handed over: no pop.)
    // (Headsets and dragged props track the palm's middle, not the wrist, which swings round the palm as a yanked limb
    // spins in the hand: held back, it pushed the palm 4 cm into the limb.)
    e.layWorld              = at - glm::mat3_cast(q) * frame.palm;
    const glm::vec3 drawnAt = real || h.drag ? glm::mat3_cast(q) * frame.palm : glm::vec3{0.f};
    glm::vec3       drawnLocal{toLocal * glm::vec4{pos + offset + drawnAt, 1.f}};
    if (e.layDrawnHas)
    {
        const glm::vec3 was{h.toWorld * glm::vec4{e.layDrawnLocal, 1.f}};
        const glm::vec3 step = pos + offset + drawnAt - was;
        const float     most = layDrawnSpeed * units::metresToUnits() * dt;
        if (glm::length(step) > most)
        {
            offset     = was + step * (most / glm::length(step)) - pos - drawnAt;
            drawnLocal = glm::vec3{toLocal * glm::vec4{pos + offset + drawnAt, 1.f}};
        }
    }
    e.layDrawnLocal = drawnLocal;
    e.layDrawnHas   = true;
    return true;
}

// vr_flat_grab_repose_probe's numbers (LimbEase::probe*): the hand drawn at `pos`, `angles` laid on what `h` holds.
void reposeProbe(int hand, const LimbHold& h, const glm::vec3& pos, const glm::vec3& angles, LimbEase& e)
{
    const float           cm    = 0.01f * units::metresToUnits();
    const grip::HandFrame frame = grip::handFrame(hand, hand == HAND_OFF, true);
    const glm::quat       drawn = glm::normalize(glm::quat_cast(anglesBasis(angles)));
    const glm::quat       thing = thingTurn(h.toWorld);
    const glm::vec3       local{glm::inverse(h.toWorld) * glm::vec4{pos, 1.f}};
    const glm::quat       localTurn = glm::normalize(glm::inverse(thing) * drawn);
    if (e.probeHas && !e.clamped)
    {
        e.probeJump = za::fmax(e.probeJump, glm::distance(glm::vec3{h.toWorld * glm::vec4{e.probeLocal, 1.f}}, pos) / cm);
        e.probeJumpTurn = za::fmax(e.probeJumpTurn, turnDegrees(glm::inverse(e.probeLocalTurn) * localTurn));
    }
    e.probeLocal     = local;
    e.probeLocalTurn = localTurn;
    e.probeHas       = true;
    e.probeFrames++;
    if (const glm::vec3 shoulder = handShoulder(hand); glm::length(pos - shoulder) > 1e-3f)
    {
        e.probeWrist = za::fmax(e.probeWrist, wristBend(hand, frame, drawn, glm::normalize(pos - shoulder)));
    }
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const glm::vec3 palm = pos + glm::mat3_cast(drawn) * frame.palm;
    if (glm::length(palm - eye) > 1e-3f)
    {
        const float away = glm::dot(glm::normalize(glm::mat3_cast(drawn) * frame.palmNormal), glm::normalize(palm - eye));
        e.probePalm = za::fmin(e.probePalm, away);
        e.probePalmSum += away;
    }
    if (e.gapAfter < 900.f)
    {
        e.probeGap = za::fmax(e.probeGap, za::fabs(e.gapAfter) / cm);
    }
}

// `pos`, `angles` (the controller's pose of `hand`) moved onto the limb it holds, as if its controller were there.
void limbDrawnHand(int hand, glm::vec3& pos, glm::vec3& angles)
{
    LimbEase&   e  = limbEase()[hand];
    const float dt = e.time >= 0.0 ? static_cast<float>(CLAMP(0.0, cl.time - e.time, 0.1)) : 0.f;
    e.time         = cl.time;
    guestGrip(hand, pos, glm::normalize(glm::quat_cast(anglesBasis(angles))), e);
    float    stick = za::fmax(vr_ragdoll_hand_stick.value, 0.f) * 0.01f * units::metresToUnits();
    LimbHold h;
    bool     on = limbHold(hand, h);
    // A tug-of-war (an armed monster's weapon in its hand): the hand drawn on the weapon where it took hold of it, as
    // the weapon is drawn (on the ragdoll's drawn hand: it lies off the limb's point the hold has, by as much as 25
    // cm), however far its controller is (it lets go past vr_agrunt_tug_let_go: vr_box3d_ragparts.cpp), its palm rested
    // on the weapon's drawn surface as on a limb's (vr_ragdoll_hand_rest; his note 11-02 00:57: "a little bit detached
    // from the weapon"), not on the arm's mesh.
    TugGrab    tg;
    const bool tug = on && tugGrab(hand, h, tg);
    if (tug)
    {
        const entity_t& weaponEnt = cl_entities[tg.prop];
        h.pos                     = tg.at;
        h.shape                   = grasp::shapeOf(weaponEnt, weaponEnt.frame);
        h.toWorld                 = grasp::shapeToWorld(weaponEnt, false);
        stick                     = tugDrawnMost * units::metresToUnits();
    }
    // A big prop dragged (flat-screen Grab): the hand goes to it wherever it is, down to the floor (it lies too
    // heavy to hoist to where the hold pose has the hand), as far as the hold keeps it (vr_flat_grab_drag_letgo;
    // pushed, kept as far ahead as it was taken, up to the reach further: vr_flat_grab_push). A ragdoll's limb held by
    // Grab and kept so too: as far. (keepOnArm keeps the hand on the wrist either way: flathold3.)
    if (on && (h.drag || h.kept))
    {
        const float kept = vr_flat_grab_push.value != 0.f ? za::fmax(vr_flat_grab_reach.value, 0.f) : 0.f;
        stick = za::fmax(stick, (za::fmax(vr_flat_grab_drag_letgo.value, 0.1f) + kept) * units::metresToUnits());
    }
    on = on && stick > 0.f;
    if (on)
    {
        // Turned with the limb (at most vr_ragdoll_hand_turn), about its grip channel where the limb has it: the
        // fingers stay on the limb as the hand turns less than it.
        const glm::quat controller = glm::normalize(glm::quat_cast(anglesBasis(angles)));
        glm::quat       turn       = glm::normalize(h.turn * glm::inverse(controller));
        if (turn.w < 0.f)
        {
            turn = -turn;
        }
        const float most    = za::fmax(vr_ragdoll_hand_turn.value, 0.f);
        const float degrees = glm::degrees(glm::angle(turn));
        if (degrees > most)
        {
            turn = glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, turn, most / degrees);
        }
        const glm::vec3 channel = grip::handFrame(hand, hand == HAND_OFF, true).channelPoint; // (the hand's frame)
        const glm::vec3 contact = h.pos + glm::mat3_cast(h.turn) * channel;
        glm::vec3       offset  = contact - glm::mat3_cast(turn * controller) * channel - pos;
        // (Laid on the surface, palm to it: layOnSurface; re-found as the thing moves and turns: reposeOnSurface. A
        // headset's hand too, at the place its palm took: it held on where the controller was as it gripped, 10 to 15
        // cm off the limb with the fingers' tips against it, open.)
        if (tug || !(!flatplay::active() || vr_flat_grab_repose.value != 0.f
                         ? reposeOnSurface(hand, h, controller, pos, dt, e, turn, offset)
                         : layOnSurface(hand, h, controller, pos, dt, e, turn, offset)))
        {
            e.laid = false;
        }
        const float length = glm::length(offset);
        e.clamped          = length > stick;
        if (e.clamped)
        {
            offset *= stick / length;
        }
        e.offset    = offset;
        e.turn      = turn;
        e.unclamped = degrees;
        // Its palm rested on the limb's mesh (vr_ragdoll_hand_rest): the hold's point is on the limb's body (its hull,
        // not the drawn skin) and the hold lags and sags, so the palm came off the mesh or sank into it. Slid the
        // shortest way until the palm's middle lies on the mesh's skin, at most that far, eased (the fingers then close
        // round it: the grasp). A tug's weapon is held as a handle is (grip::Mode::Handle: in the fingers' grip
        // channel, not on the palm, which a closed fist holds 8 cm off it): its grip channel's point slid onto the
        // weapon's drawn surface and the channel's radius into it, so the fingers close round it (his note 11-02 00:57:
        // "a little bit detached from the weapon").
        const float cm = 0.01f * units::metresToUnits();
        // (A dragged prop's hard surface: the palm laid on it from further, the hold's point being its hull's corner.)
        const float restMost = za::fmax(vr_ragdoll_hand_rest.value, h.drag ? dragRestMost : 0.f) * cm;
        glm::vec3   restWant{0.f};
        e.gapBefore = e.gapAfter        = 999.f;
        const float           look      = za::fmax(restMost * 4.f, 20.f * cm); // (how far the mesh is looked for)
        const grip::HandFrame frame     = grip::handFrame(hand, hand == HAND_OFF, true);
        const glm::vec3       restPoint = tug ? frame.channelPoint : frame.palm; // (the hand's frame)
        if (h.shape)
        {
            const glm::mat3 R     = glm::mat3_cast(turn * controller);
            const glm::vec3 point = pos + offset + R * restPoint;
            glm::vec3       at;
            bool            in = false;
            const float     d  = grasp::surfaceDistance(*h.shape, h.toWorld, point, look, at, in);
            if (d > 1e-4f && d <= look)
            {
                constexpr float skin = 0.3f;                                               // cm: the palm's skin on it
                const float depth = tug ? za::fmax(frame.channelRadius, 0.f) : -skin * cm; // (how far in it the point rests)
                e.gapBefore    = in ? -d : d;
                const float by = in ? d - depth : d + depth;
                // (Off the palm's side of the hand, behind its back: not slid through the hand. A tug's weapon: where
                // the hand took hold of it, the fingers round it. A dragged prop: the hand is on it wherever it took
                // hold. Laid on it already, flat play's hand: layOnSurface, not slid again.)
                const glm::vec3 n      = R * frame.palmNormal;
                const bool      facing = tug || h.drag || in || glm::dot(at - point, n) > 0.f;
                restWant = restMost > 0.f && facing && !e.laid ? (at - point) / d * za::clamp(by, -restMost, restMost)
                                                               : glm::vec3{0.f};
            }
        }
        e.rest += (restWant - e.rest) * (1.f - za::exp(-dt / 0.06f));
        if (e.gapBefore < 900.f)
        {
            const glm::mat3 R = glm::mat3_cast(turn * controller);
            glm::vec3       at;
            bool            in = false;
            const float d = grasp::surfaceDistance(*h.shape, h.toWorld, pos + offset + e.rest + R * restPoint, look, at, in);
            e.gapAfter = d < 0.f || d > look ? 999.f : (in ? -d : d);
        }
        e.offset += e.rest;
    }
    e.blend = on ? za::fmin(1.f, e.blend + dt / limbEaseTime) : za::fmax(0.f, e.blend - dt / limbEaseTime);
    if (!on && held::heldEntity(hand) != 0)
    {
        e.blend = 0.f; // (the limb came off in it, or the body is carried now: the hand is on that, at its controller)
    }
    if (!on || !e.laid)
    {
        e.laid = e.layHas = e.layDrawnHas = e.probeHas = false;
    }
    if (e.blend <= 0.f)
    {
        e.drawnPos = pos;
        return;
    }
    pos += e.offset * e.blend;
    e.drawnPos           = pos;
    const glm::quat turn = glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, e.turn, e.blend);
    angles               = basisAngles(glm::mat3_cast(turn) * anglesBasis(angles));
    if (e.laid && e.blend >= 1.f)
    {
        reposeProbe(hand, h, pos, angles, e); // (grabrepose: vr_flat_grab_repose_probe)
    }
    else
    {
        e.probeHas = false;
    }
}
// The hold-arm probe's frame (vr_hold_arm_probe): `hand` drawn on a held limb or dragged prop, pulled in `past` units to its arm.
void noteHoldArm(int hand, float past, const glm::vec3& pos)
{
    HoldArmTrack& t = holdArmTrack;
    if (!t.on || limbEase()[hand].blend <= 0.f)
    {
        return;
    }
    t.frames++;
    t.gapHi        = za::max(t.gapHi, avatar::embedArmGapCm(hand));
    const float cm = 100.f / units::metresToUnits();
    if (past > 0.f)
    {
        t.pulled++;
        t.pulledHi = za::max(t.pulledHi, past * cm);
    }
    // flatdrag: how smoothly the hand is drawn, in the world and on the held thing as drawn.
    LimbHold h;
    if (!limbHold(hand, h) || host_framecount == t.lastFrame[hand])
    {
        return;
    }
    const glm::vec3 local{glm::inverse(h.toWorld) * glm::vec4{pos, 1.f}};
    const bool      next = host_framecount == t.lastFrame[hand] + 1;
    t.seen[hand]         = next ? t.seen[hand] + 1 : 1;
    float jit = -1.f, slide = -1.f;
    // (Slid: only while the hand reaches it, this frame and the last: one held back on its arm, short of it, isn't on it.)
    if (t.seen[hand] >= 2 && past <= 0.f && t.lastOn[hand])
    {
        slide = glm::length(glm::mat3{h.toWorld} * (local - t.lastLocal[hand])) * cm; // (world units: toWorld may scale)
        t.slideHi = za::max(t.slideHi, slide);
        t.slideFrames++;
    }
    t.lastOn[hand] = past <= 0.f;
    if (t.seen[hand] >= 3)
    {
        jit     = glm::length(t.last[hand][0] - (pos + t.last[hand][1]) * 0.5f) * cm;
        t.jitHi = za::max(t.jitHi, jit);
        t.jitSum += jit;
        t.jitFrames++;
    }
    if (t.log)
    {
        // (Short lines: the console wraps long ones. holdjit: the held thing as drawn (origin, angles); holdjit2: the hand and the
        // eye; holdjit3: the server's (origin, angles, time); holdjit4: the hold's point, as the hand was drawn on it.)
        const entity_t& ce = cl_entities[h.num];
        Con_Printf("holdjit: %d %d %.4f %.2f %.2f %.2f %.2f %.2f %.2f\n",
                   host_framecount,
                   hand,
                   cl.time,
                   ce.origin[0],
                   ce.origin[1],
                   ce.origin[2],
                   ce.angles[0],
                   ce.angles[1],
                   ce.angles[2]);
        Con_Printf("holdjit2: %d %d %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f\n",
                   host_framecount,
                   hand,
                   pos.x,
                   pos.y,
                   pos.z,
                   r_refdef.vieworg[0],
                   r_refdef.vieworg[1],
                   r_refdef.vieworg[2],
                   jit,
                   slide);
        glm::vec3 server{0.f}, serverAngles{0.f};

        const double svTime = svstatus::local().mapTime;
        qvr::localpose::host().hands.transform(h.num, server, serverAngles);
        Con_Printf("holdjit3: %d %d %.2f %.2f %.2f %.2f %.2f %.2f %.3f\n",
                   host_framecount,
                   hand,
                   server.x,
                   server.y,
                   server.z,
                   serverAngles.x,
                   serverAngles.y,
                   serverAngles.z,
                   svTime);
        Con_Printf("holdjit4: %d %d %.2f %.2f %.2f\n", host_framecount, hand, h.pos.x, h.pos.y, h.pos.z);
    }
    t.last[hand][1]   = t.last[hand][0];
    t.last[hand][0]   = pos;
    t.lastLocal[hand] = local;
    t.lastFrame[hand] = host_framecount;
}

// setupHand's phases: the controller drawn where the hand holds a prop, a limb, the other hand's weapon, a
// hold, an enemy; true: holding the other hand's weapon anywhere on it.
[[nodiscard]] bool placeController(const hands::State& s, int hand, bool mirrored, int fist, glm::vec3& controllerPos, glm::vec3& controllerRot)
{
    // A prop held in both hands (vr_held.cpp): the hand is drawn on its grip on it, as if its controller were there.
    if (held::drawnHand(hand, controllerPos, controllerRot) || vh().slides[hand].ent)
    {
        slideOnHeld(s, hand, controllerPos, controllerRot);
    }
    // A ragdoll's limb: the hand drawn on it, where it holds it (limbDrawnHand).
    limbDrawnHand(hand, controllerPos, controllerRot);
    // Holding the other hand's weapon anywhere on it (vr_twohand.cpp's free grips): drawn where it holds it, as if its
    // controller were there (the weapon drawn from drawnAs: as held by its handle, or carried), its fingers wrapping it.
    const bool freeHelp = twohand::freeHand(hand,
                                            s.pos[hand],
                                            s.rot[hand],
                                            drawnAs()[1 - hand].pos,
                                            drawnAs()[1 - hand].rot,
                                            controllerPos,
                                            controllerRot);
    glm::vec3  lightShift{
        0.f}; // a hand holding a ledge or a rung: drawn on it, facing it (vr_climb.cpp), lit as without the looks' offset
    const float onHold = climb::drawnHand(s, hand, anglesBasis(weaponAngleOffsets(fist, mirrored)), controllerPos, controllerRot, lightShift);
    // A hand holding an enemy: drawn on the spot it holds, as the model moves (vr_foegrab.cpp).
    (void)foegrab::drawnHand(s, hand, controllerPos, controllerRot);
    // A hand holding a blade in a body: drawn on it (Quake/game/vr_embedhold.cpp).
    embedDrawnHand(s, hand, mirrored, controllerPos, controllerRot);
    // A hand holding a gib skewered on a blade: drawn on the gib (QC vr_skewer.qc).
    skewerDrawnHand(s, hand, controllerPos, controllerRot);
    if (onHold > 0.f)
    {
        // Drawn on its hold, it shakes there too (tired arms: vr_fatigue.cpp; the shake is in s's hands).
        glm::vec3 shakePos, shakeAngles;
        fatigue::shake(hand, shakePos, shakeAngles);
        controllerPos += shakePos * onHold;
        controllerRot += shakeAngles * onHold;
    }
    // flathold3 (his flat note 2026-11-26: holding a crate with H, "the hands detach from the wrists when the player is
    // too far or the prop gets too far. This should not happen ever."): whatever the hand is drawn on above (a prop
    // held in both hands, a ragdoll's limb or a dragged prop, the other hand's weapon, a hold, an enemy, a blade, a
    // gib), it goes only as far towards it as its arm reaches from the shoulder, its wrist on the arm (keepOnArm, flat
    // play): past that it stays at full stretch until the hold lets go.
    const float past = keepOnArm(hand, s.pos[hand], controllerPos, controllerRot);
    noteHoldArm(hand, past, controllerPos);
    holdPull.past[hand] = onHold > 0.f ? past : 0.f; // (ropefix4: view::holdPulled, vr_rope_flat_test's check)
    entities().hand[hand].lightShift = lightShift;
    return freeHelp;
}


// Flatscreen play: the free hand going from one grip of the other hand's weapon straight to another while it holds on
// (the two-handed stance's grip below the hand onto the blade as the parry's guard takes it, vr_twohand.cpp, and back
// as it ends): held throughout, the grip's own blend stays at 1, so the drawn hand jumped (163 degrees in a frame;
// promofails). Eased from where it was last drawn, kept against the holding hand, over gripSwitchTime.
static constexpr float gripSwitchTime = 0.25f;

// (judicator: the same for a let-go. Held no more, the grip's blend eases out over vr_twohand's 0.2 s, but the grip's pose
// it eased off was still worked out each frame from a hold that had ended: the guard's blade grip, its thumb's way chosen by
// the free hand's own turn, turned the other way round as that hand went back (81 degrees in a frame), and the flipped
// judicator's handle 108. Let go, the hand eases from where it was last drawn holding on, kept against the holding hand,
// to its own pose, by the blend's share left since the let-go: whatever the grip's pose does after it, nothing jumps.)
void easeLetGo(const hands::State& s,
               int                 hand,
               int                 other,
               float               gripBlend,
               const glm::vec3&    freePos,
               const glm::vec3&    freeRot,
               glm::vec3&          pos,
               glm::vec3&          handRot)
{
    GripSwitch& g = vh().gripSwitch[hand];
    if (g.letGoBlend < 0.f)
    {
        g.letGoBlend = gripBlend; // (the blend-out's first frame: from last frame's held pose)
    }
    const float     k         = za::clamp(gripBlend / za::max(g.letGoBlend, 0.001f), 0.f, 1.f);
    const glm::mat3 fromOther = anglesBasis(s.rot[other]);
    pos                       = glm::mix(freePos, s.pos[other] + fromOther * g.pos, k);
    const glm::quat free      = glm::quat_cast(anglesBasis(freeRot));
    glm::quat       held      = glm::quat_cast(fromOther) * g.turn;
    held                      = glm::dot(free, held) < 0.f ? -held : held;
    handRot                   = basisAngles(glm::mat3_cast(glm::slerp(free, held, k)));
    // (As drawn: where a take during the blend-out eases from, easeGripSwitch.)
    const glm::mat3 toOther = glm::transpose(fromOther);
    g.fromPos               = toOther * (pos - s.pos[other]);
    g.fromTurn              = glm::quat_cast(toOther * anglesBasis(handRot));
}

void easeGripSwitch(const hands::State& s,
                    int                 hand,
                    int                 other,
                    float               gripBlend,
                    bool                look,
                    const glm::vec3&    freePos,
                    const glm::vec3&    freeRot,
                    glm::vec3&          pos,
                    glm::vec3&          handRot)
{
    GripSwitch&  g    = vh().gripSwitch[hand];
    const int    kind = !flatplay::active() || gripBlend <= 0.f ? 0 : twohand::bladeGrip(other) ? 2 : 1;
    const double now  = cl.time;
    if (kind == 0)
    {
        g = GripSwitch{};
        return;
    }
    if (!look && g.last >= 0.0 && now - g.last < 0.1 && (!twohand::helping(hand) || g.letGoBlend >= 0.f))
    {
        // (A real grip let go, or held again during its blend-out: the let-go's way; the switch's below is a held grip's.)
        if (twohand::helping(hand))
        {
            g.letGoBlend = -1.f; // (taken again: from the pose last drawn easing off, fromPos / fromTurn, as a switch)
            g.at         = now;
        }
        else
        {
            g.at = -1.0;
            easeLetGo(s, hand, other, gripBlend, freePos, freeRot, pos, handRot);
            g.kind = kind;
            g.last = now;
            return; // (g.pos / g.turn: the held pose it eases off, kept)
        }
    }
    if (g.kind != 0 && kind != g.kind && g.last >= 0.0 && now - g.last < 0.1 && g.at != now)
    {
        g.fromPos  = g.pos;
        g.fromTurn = g.turn;
        g.at       = now;
    }
    g.kind                    = kind;
    const glm::mat3 fromOther = anglesBasis(s.rot[other]);
    const glm::mat3 toOther   = glm::transpose(fromOther);
    if (g.at >= 0.0)
    {
        const float u = za::clamp(static_cast<float>((now - g.at) / gripSwitchTime), 0.f, 1.f);
        if (u >= 1.f)
        {
            g.at = -1.0;
        }
        else
        {
            const float e        = u * u * (3.f - 2.f * u);
            pos                  = glm::mix(s.pos[other] + fromOther * g.fromPos, pos, e);
            const glm::quat now2 = glm::quat_cast(toOther * anglesBasis(handRot));
            const glm::quat from = glm::dot(g.fromTurn, now2) < 0.f ? -g.fromTurn : g.fromTurn;
            handRot              = basisAngles(fromOther * glm::mat3_cast(glm::slerp(from, now2, e)));
        }
    }
    g.pos  = toOther * (pos - s.pos[other]);
    g.turn = glm::quat_cast(toOther * anglesBasis(handRot));
    g.last = now;
}

// setupHand's phases. What the steadying hand's pose and what its fingers wrap read.
struct HandPose
{
    const hands::State&     s;
    int                     hand;
    bool                    mirrored;
    int                     fist;
    int                     slot;
    int                     other;
    float                   gripBlend;
    int                     otherSlot;
    const WorldHotspot*     heldSpot;
    bool                    freeHelp;
    const view::ViewEntity& weapon;
    bool helps; // it holds that grip, or (a flatscreen long gun's look: flatsight::lookShare) is drawn as if it does
    bool look;  // ... the look
    glm::vec3 gripPoint; // the point of it: s.grip2H, or the look's hotspot
};

// Steadying the other hand's weapon: the hand on its blade, its magazine or its grip, then the hotspot's offset.
// A turn blended from `from` to `to` by `t` (0 .. 1) along the way it went last frame (`last`, `known`: blended then;
// it keeps this frame's ends): each end's quaternion kept on last frame's side and blended without the shortest-way
// choice, so that the way goes on as it began. Where the two are nearly a half turn apart the shortest way flips from
// one side to the other as either turns a little (his note e1m1 15-50-44, btnhand6: a free hand's turn onto the
// shotgun's grip after a button press, 178 degrees apart, flipped the drawn hand ~110 degrees in a frame at a third of
// the blend, and its elbow 3.8 units). First (or the long way round grown to a whole turn): the short way.
[[nodiscard]] glm::quat keptBlend(BladeBlend& last, bool lastKnown, glm::quat from, glm::quat to, float t)
{
    if (lastKnown)
    {
        from = glm::dot(from, last.from) < 0.f ? -from : from;
        to   = glm::dot(to, last.to) < 0.f ? -to : to;
    }
    to   = !lastKnown || glm::dot(from, to) < -0.999f ? (glm::dot(from, to) < 0.f ? -to : to) : to;
    last = {from, to, true};
    return glm::normalize(glm::mix(from, to, za::clamp(t, 0.f, 1.f)));
}

void steadyOther(const HandPose& hp, glm::vec3& pos, glm::vec3& handRot, bool& hide, glm::mat4& motion)
{
    const hands::State&       s         = hp.s;
    const int                 hand      = hp.hand;
    const bool                mirrored  = hp.mirrored;
    const int                 fist      = hp.fist;
    const int                 other     = hp.other;
    const float               gripBlend = hp.gripBlend;
    const int                 otherSlot = hp.otherSlot;
    const WorldHotspot* const heldSpot  = hp.heldSpot;
    glm::vec3                 bladePos = pos, bladeRot = handRot;
    const BladeBlend          lastBlend = vh().bladeBlend[hand];
    vh().bladeBlend[hand].known         = false;
    const BladeBlend lastGrip           = vh().gripTurn[hand];
    if (!otherSubject)
    {
        vh().gripTurn[hand].known = false;
    }
    if (gripBlend > 0.f && twohand::bladeGrip(other) && otherSlot >= 0 &&
        twohand::bladeGripHand(s,
                               hand,
                               glm::vec3{entities().weapon[other].ent.origin[0],
                                         entities().weapon[other].ent.origin[1],
                                         entities().weapon[other].ent.origin[2]},
                               // (the holding hand as drawn: its turn composed with the fist's offsets, not added to its Euler angles)
                               basisAngles(anglesBasis(s.rot[other]) *
                                           anglesBasis(weaponAngleOffsets(fist, other == HAND_OFF))),
                               bladePos,
                               bladeRot))
    {
        // Holding the other hand's sword by its blade (round 18): on the blade where the hand is,
        // turned (the least turn) to close round it; its fingers' channel on the blade (round 21, second pass: the
        // blade lay beside the fingers, the author's "very far away from the blade").
        if (s.muzzleValid[other])
        {
            const glm::vec3 hilt{entities().weapon[other].ent.origin[0],
                                 entities().weapon[other].ent.origin[1],
                                 entities().weapon[other].ent.origin[2]};
            alignChannel(hand, mirrored, hilt, s.muzzle[other] - hilt, bladePos, bladeRot);
        }
        pos = glm::mix(pos, bladePos, gripBlend);
        // (Flatscreen play: turned onto the blade over the grip's blend too, as it is slid there: the guard's blade grip,
        // vr_flat_parry_blade, takes and lets go of it in a fraction of a second, and the turn at once was 73 degrees in a
        // frame. A headset's hand is turned at once, as before.)
        // (The palm-down roll, vr_flat_parry_blade_palm, puts the blade's turn near a half turn from the hand's: the
        // shortest way flipped as the guard's own turn eased out, 148 degrees in a frame. Each end's quaternion kept on
        // last frame's side and blended without the shortest-way choice, the way goes on as it began.)
        if (flatplay::active())
        {
            handRot = basisAngles(glm::mat3_cast(
                keptBlend(vh().bladeBlend[hand],
                          lastBlend.known,
                          glm::quat_cast(anglesBasis(handRot)),
                          glm::quat_cast(anglesBasis(bladeRot)),
                          gripBlend)));
        }
        else
        {
            handRot = bladeRot;
        }
        hide   = false;
        motion = partMotion(animationMotion(entities().weapon[other], bladePos), gripBlend, bladePos);
    }
    else if (gripBlend > 0.f && !hp.look && heldSpot && magSpot()[other] >= 0 &&
             chosenGrip()[other] == magSpot()[other] && s.magBoxValid[other])
    {
        // On the gun's attached magazine (immersive reloading): the hand's grip channel along it where the hand holds it,
        // turned from the tracked hand the least (any way round it), then its offset (vr_reload_hold_<kind>_*, below).
        glm::vec3        at = pos, turn = handRot;
        const glm::vec3& along = s.magBox[other][1];
        alignChannel(hand, mirrored, s.magBox[other][0], along, at, turn, false, za::max(glm::length(along) - magHandMargin, 0.f));
        pos                  = glm::mix(pos, at, gripBlend);
        const glm::quat from = glm::quat_cast(anglesBasis(handRot)), to = glm::quat_cast(anglesBasis(turn));
        handRot = basisAngles(glm::mat3_cast(glm::slerp(from, to, gripBlend)));
        hide    = false;
        motion  = partMotion(animationMotion(entities().weapon[other], at), gripBlend, at);
    }
    else if (gripBlend > 0.f)
    {
        const glm::vec3 basePos = pos;
        pos                     = glm::mix(basePos, hp.gripPoint, gripBlend);
        hide                    = false;
        // (A still grip, weapons::Hotspot::still, ignores the animation: the super nailgun's barrel spins beside it.)
        motion = heldSpot
                     ? partMotion(gripMotion(entities().weapon[other], heldSpot->def, hp.gripPoint), gripBlend, hp.gripPoint)
                     : partMotion(animationMotion(entities().weapon[other], hp.gripPoint), gripBlend, hp.gripPoint);

        if (hp.helps && otherSlot >= 0)
        {
            // A grip: the weapon's fixed-hand angles; a cup: turned as the holding hand is. Then the hotspot's own.
            // (The weapon's and the hotspot's are for the off hand helping: mirrored for the main hand.) Carried
            // rigidly by the weapon (attachedTurn), turned onto it as the hand takes the grip.
            const bool cup = heldSpot && heldSpot->type == weapons::HotspotType::Cup;
            const glm::vec3
                attached = helpingTurn(s.rot[other], other, hand, otherSlot, cup, heldSpot ? heldSpot->angles : glm::vec3{0.f});
            // A cup is where the palm's middle goes (round 21, third pass: it was a point the hand's grip channel was
            // aligned round, often far from where the hand ended up): the hand placed so, as it is turned there.
            // (mantlehandfix: blend from basePos -- already posed on a climb/mantle hold if any -- not raw s.pos[hand],
            // which threw away the ledge pose and dropped the off-hand down to the player's side past arm reach.)
            if (cup)
            {
                const glm::vec3 at = hp.gripPoint - palmAt(hand, glm::vec3{0.f}, attached, mirrored);
                pos                = glm::mix(basePos, at, gripBlend);
            }
            // (Your own hands in flat play: along the way it went last frame, keptBlend; a headset's (its tracked hand
            // turned by the player, the grip fit reads the drawn turn: btnhand7, crate_grip_test's close_fit took
            // another grip with it) and another player's: the short way, as before.)
            const glm::quat from = glm::quat_cast(anglesBasis(handRot)), to = glm::quat_cast(anglesBasis(attached));
            handRot = basisAngles(glm::mat3_cast(
                otherSubject || !flatplay::active()
                    ? glm::slerp(from, to, gripBlend)
                    : keptBlend(vh().gripTurn[hand], lastGrip.known, from, to, gripBlend)));
            // Flatscreen play, a pole weapon held as a spear (lancespear): the hand's grip channel closed round the
            // pole (the line from the holding hand to the tip) where it holds it. (Its own turn there,
            // vr_flat_pole_off_pitch / _yaw / _roll, is the last word on the drawn pose, before drawHand: flatsight's
            // pinned free hand never comes here.)
            if (flatplay::active() && twohand::poleWeapon(otherSlot) && s.muzzleValid[other])
            {
                const glm::vec3 hilt{entities().weapon[other].ent.origin[0],
                                     entities().weapon[other].ent.origin[1],
                                     entities().weapon[other].ent.origin[2]};
                const glm::vec3 along = s.muzzle[other] - hilt;
                if (glm::length(along) > 1.f)
                {
                    glm::vec3 at = pos, turn = handRot;
                    alignChannel(hand, mirrored, hilt, along, at, turn);
                    pos                 = glm::mix(pos, at, gripBlend);
                    const glm::quat was = glm::quat_cast(anglesBasis(handRot)), now = glm::quat_cast(anglesBasis(turn));
                    handRot = basisAngles(glm::mat3_cast(glm::slerp(was, now, gripBlend)));
                }
            }
            // The super shotgun open: the hand on its fore-end turned down with the barrels (the author: it kept the
            // shut gun's turn, as if it held nothing).
            // (reloadfix8: by the grip's share, as the turn onto the grip above: whole, a flat-screen procedural
            // reload's look easing off the open gun's fore-end kept the barrels' turn to its last frame, then dropped
            // it -- 40.7 degrees in a frame from the super shotgun's present key to its reach, the gun already open.)
            if (heldSpot && heldSpot->ssgTurned)
            {
                const glm::quat barrels = glm::quat_cast(ssgWorldTurn(entities().weapon[other], ssgHands()[other].angle));
                const glm::quat share = glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, barrels, za::clamp(gripBlend, 0.f, 1.f));
                handRot = basisAngles(glm::mat3_cast(share) * anglesBasis(handRot));
                if (vr_reload_debug.value >= 2 && developer.value)
                {
                    Con_Printf("ssg: the hand on the open barrels turned %.1f deg with them (pitch %.1f)\n",
                               static_cast<double>(ssgHands()[other].angle),
                               static_cast<double>(handRot.x));
                }
            }
        }
    }
    // Round 21, third pass: the held hotspot's hand offset (vr_wofs_hsN_v*): its drawn pose moved and turned once it
    // holds it, as it takes it (visual only: the grab and the aim are the tracked hand's), in the holding hand's aim
    // frame, about its palm; as for the off hand helping, mirrored for the main hand.
    if (heldSpot && hp.helps)
    {
        const float flip = flipMirrored(otherSlot, drawnFlip(other))
                               ? 0.f
                               : drawnFlip(other); // (mirrored: the holding hand's frame)
        moveDrawnHand(hand,
                      mirrored,
                      attachedTurn(s.rot[other], otherSlot, other == HAND_OFF, glm::vec3{0.f}, other, flip),
                      heldSpot->visualPos * gripBlend,
                      heldSpot->visualAngles * gripBlend,
                      other == HAND_OFF,
                      pos,
                      handRot);
    }
}

// (ropes8a, his note 2026-11-23: the hands went through a pole) A hand on a climbable rope or pole (tutorial: or a thin
// round rung, climb::gripLine), yours in VR or
// flat-screen play: its grip channel (the line the half-closed fingers curl round: grasp::gripChannel) laid along the
// rope's axis as drawn, then out from it by what the rope's radius is over the channel's (a pole thicker than a handle:
// the palm on its surface, not in it), eased in as the hand is drawn onto the hold (climb::gripLine's weight).
void ropeGrip(int hand, bool mirrored, glm::vec3& pos, glm::vec3& handRot)
{
    glm::vec3 at, up;
    float     thick = 0.f, w = 0.f;
    if (!climb::gripLine(hand, at, up, thick, w) || !handrig::usable(viewModel(handrig::modelName())))
    {
        return;
    }
    glm::vec3 p = pos, r = handRot;
    alignChannel(hand, mirrored, at, up, p, r);
    glm::vec3 cp, cd;
    float     radius = 0.f;
    if (grasp::gripChannel(rigHands()[hand].pose, cp, cd, radius))
    {
        // (ropewrist, his note 2026-12-01: "the hands should also point a bit upwards") Laid along the rope, the fist
        // lost its knuckles' pitch (vr_rope_hand_pitch; the hold's turn has it): turned up by it again about the fist's
        // middle on the rope (the rope through it a little slanted, as a real grip's), the wrist less bent.
        if (glm::mat3 pitch; climb::ropePitch(hand, pitch))
        {
            const glm::vec3 c0{rigPlacement(hand, p, r, mirrored, nullptr) * glm::vec4{cp, 1.f}};
            r = basisAngles(pitch * anglesBasis(r));
            p = c0 + pitch * (p - c0);
        }
        // Out along the palm's normal (the rig's y: the grasp's flush move's way), towards the palm's side.
        const glm::mat4 m = rigPlacement(hand, p, r, mirrored, nullptr);
        const glm::vec3 c{m * glm::vec4{cp, 1.f}};
        glm::vec3       out = glm::mat3{m} * glm::vec3{0.f, 1.f, 0.f};
        out                 = glm::dot(out, palmAt(hand, p, r, mirrored) - c) < 0.f ? -out : out;
        out -= up * glm::dot(out, up);
        const float push = thick * 0.5f + ropeGripSkin - radius * glm::length(glm::vec3{m[0]});
        if (glm::length(out) > 1e-3f && push > 0.f)
        {
            p += glm::normalize(out) * push;
        }
        // Then out by what of the palm and the thumb (as last drawn: the fingers wrap it, solved) is still in it there.
        const RigHand& rh = rigHands()[hand];
        if (glm::length(out) > 1e-3f && rh.drawn && view::drawnHandSurface(hand, ropeGripVerts, &ropeGripParts))
        {
            const glm::mat4 toNew   = rigPlacement(hand, p, r, mirrored, nullptr) * glm::inverse(rh.rigToWorld);
            float           deepest = 0.f;
            for (za::SizeT i = 0; i < ropeGripVerts.size() && i < ropeGripParts.size(); i++)
            {
                if (ropeGripParts[i] == view::HandPart::Fingers || ropeGripParts[i] == view::HandPart::Fingertips)
                {
                    continue;
                }
                const glm::vec3 d     = glm::vec3{toNew * glm::vec4{glm::vec3{ropeGripVerts[i]}, 1.f}} - at;
                const float     along = glm::dot(d, up);
                if (za::fabs(along) < ropeShapeHalf)
                {
                    deepest = za::max(deepest, thick * 0.5f + ropeGripSkin - glm::length(d - up * along));
                }
            }
            p += glm::normalize(out) * deepest;
        }
        if (vr_climb_debug.value >= 3.f)
        {
            Con_Printf("ropegrip %s: thick %.2f, channel radius %.2f units (%.2f from the axis), the palm %.2f from it, pushed %.2f\n",
                       hand == HAND_MAIN ? "main" : "off",
                       thick,
                       radius * glm::length(glm::vec3{m[0]}),
                       glm::length((c - at) - up * glm::dot(c - at, up)),
                       glm::length(palmAt(hand, p, r, mirrored) - c),
                       push);
        }
    }
    pos     = glm::mix(pos, p, w);
    handRot = basisAngles(
        glm::mat3_cast(glm::slerp(glm::quat_cast(anglesBasis(handRot)), glm::quat_cast(anglesBasis(r)), w)));
}

// (ropes8a) What a hand on a climbable rope or pole wraps: a length of it as a cylinder of its thickness (a shape kept
// per quarter unit of thickness, made once), along its axis as drawn, so the fingers close round it (the grasp's solve)
// and stop at its surface.
void ropeHeld(int hand, Held& held)
{
    glm::vec3 at, up;
    float     thick = 0.f, w = 0.f;
    // (ropephys2: a loose rope you carry wrapped as a climbed one, drawn through the fist: climbrope::carriedLine)
    const bool climbed = climb::gripLine(hand, at, up, thick, w) && w >= 0.5f;
    if (!cl.worldmodel || (!climbed && !climbrope::carriedLine(hand, at, up, thick)))
    {
        return;
    }
    const int           quarters = za::clamp(static_cast<int>(thick * 4.f + 0.5f), 1, 64);
    const int           id       = -(ropeShapeIds + quarters); // (keptShape's own shapes: negative ids)
    const grasp::Shape* shape    = grasp::keptShape(cl.worldmodel, id);
    if (!shape)
    {
        za::Vector<grasp::Triangle>& tris = scratch.otherHandTris;
        tris.clear();
        const float rr = static_cast<float>(quarters) * 0.125f; // (its radius: half the quarter units)
        for (int k = 0; k < ropeShapeSides; k++)
        {
            const float     a0 = glm::two_pi<float>() * static_cast<float>(k) / ropeShapeSides;
            const float     a1 = glm::two_pi<float>() * static_cast<float>(k + 1) / ropeShapeSides;
            const glm::vec3 p0{za::cos(a0) * rr, za::sin(a0) * rr, -ropeShapeHalf},
                p1{za::cos(a1) * rr, za::sin(a1) * rr, -ropeShapeHalf};
            const glm::vec3 q0 = p0 + glm::vec3{0.f, 0.f, 2.f * ropeShapeHalf},
                            q1 = p1 + glm::vec3{0.f, 0.f, 2.f * ropeShapeHalf};
            tris.pushBack({{p0, p1, q1}});
            tris.pushBack({{p0, q1, q0}});
        }
        shape = grasp::keptShape(cl.worldmodel, id, &tris);
    }
    if (!shape)
    {
        return;
    }
    const glm::vec3 x = glm::normalize(
        glm::abs(up.z) < 0.9f ? glm::cross(up, glm::vec3{0.f, 0.f, 1.f}) : glm::cross(up, glm::vec3{1.f, 0.f, 0.f}));
    vh().ropeGraspEnt.model = cl.worldmodel;
    vh().ropeGraspEnt.frame = quarters; // (the grasp's key: solved again for another thickness)
    held                    = {&vh().ropeGraspEnt, false, -1};
    held.shape              = shape;
    // (ropes12, his ask 2026-11-23: it was along the top, a fist's thumb over the fingers) The thumb wraps it the other
    // way round from the fingers, opposed across the palm, closing until it meets its surface: on a thin rope past the
    // fingertips, over the index; on a thick pole short of them.
    // (ropes13, his flat note 2026-11-23: round a pole "unnatural ... too thick") Only round one this thin or thinner
    // (vr_rope_thumb_wrap: a rope 1.5, a chain 2); round a thicker one (a pole, 3) the thumb rests along its side.
    // (ropes14, his VR note 2026-11-23: along a thick pole it "stays vertical ... go back to a normal grip pose") Round
    // a thicker one as vr_rope_thumb_thick says: the grasp's own wrap (the default), along it (ropes13), or round it
    // (ropes12); vr_rope_thumb_curl ... tweak it by the thickness (ropeThumbShare).
    const float wrapThick  = za::clamp(vr_rope_thumb_wrap.value, 0.f, 64.f);
    const bool  thin       = wrapThick > 0.f && thick <= wrapThick;
    const int   thickStyle = za::clamp(static_cast<int>(vr_rope_thumb_thick.value), 0, 2);
    held.thumbAround       = thin || thickStyle == 2;
    held.thumbAlong        = !thin && thickStyle == 1;
    held.ropeThick         = thick;
    held.ropeCarried       = !climbed;
    held.overlap           = 0.f; // (ropes8e: the fingers stop on its surface, not vr_hand_fit_overlap into it)
    held.toWorld = glm::mat4{glm::vec4{x, 0.f}, glm::vec4{glm::cross(up, x), 0.f}, glm::vec4{up, 0.f}, glm::vec4{at, 1.f}};
}

// A held prop wrapped (a carried thing in the hand; reloadstudio2: the Reload Studio's lock's item too, so both hands take
// the same grip): its fingers and overlap (Held Object Offsets, vr_props.inc; the flashlight's are its own page's).
[[nodiscard]] Held propHeld(const entity_t& e)
{
    Held held{&e, false, -1};
    if (const qmodel_t* model = ragdoll::ownModel(e))
    {
        const int slot = props::slotForModel(model);
        using props::Key;
        held.overlap    = props::value(slot, Key::Overlap);
        const auto mode = static_cast<grip::Mode>(static_cast<int>(props::value(slot, Key::GripMode)));
        held.inPalm     = mode == grip::Mode::Palm;
        held.byHandle   = mode == grip::Mode::Handle;
        // A single stick is narrow enough for the thumb to close across it like a thin climbing bar.
        held.thumbAround = flatplay::active() && held.inPalm && !q_strcasecmp(model->name, "progs/vr_dynamite.mdl");
        const float curl[handrig::FingerCount]{props::value(slot, Key::FingerCurlThumb),
                                               props::value(slot, Key::FingerCurlIndex),
                                               props::value(slot, Key::FingerCurlMiddle),
                                               props::value(slot, Key::FingerCurlRing),
                                               props::value(slot, Key::FingerCurlPinky)};
        setManualFingers(held, props::value(slot, Key::FingerManual) >= 0.5f, curl, props::value(slot, Key::FingerThumbAcross));
    }
    return held;
}

// What the fingers wrap.
[[nodiscard]] Held heldBy(const HandPose& hp)
{
    const hands::State&       s         = hp.s;
    const int                 hand      = hp.hand;
    const bool                mirrored  = hp.mirrored;
    const int                 fist      = hp.fist;
    const int                 slot      = hp.slot;
    const int                 other     = hp.other;
    const float               gripBlend = hp.gripBlend;
    const int                 otherSlot = hp.otherSlot;
    const WorldHotspot* const heldSpot  = hp.heldSpot;
    const bool                freeHelp  = hp.freeHelp;
    const view::ViewEntity&   weapon    = hp.weapon;
    Held                      held;
    if (gripBlend > 0.f && entities().weapon[other].ent.model)
    {
        held = {&entities().weapon[other].ent, other == HAND_OFF, 0, true};
        if (heldSpot && magSpot()[other] >= 0 && heldSpot == &worldHotspots()[other][magSpot()[other]] &&
            entities().mag[other].visible && entities().mag[other].ent.model)
        {
            // Its attached magazine: wrapped round the magazine (or the fingers its page sets).
            held         = {&entities().mag[other].ent, entities().mag[other].mirrored, 0, true};
            held.overlap = CLAMP(0.f, heldSpot->overlap, 1.f) * weapons::maxOverlapCm;
            setManualFingers(held, heldSpot->def.manual, heldSpot->def.curl, heldSpot->def.thumbAcross);
        }
        // Its hotspot's kind, style and overlap.
        else if (heldSpot)
        {
            held.cup      = heldSpot->type == weapons::HotspotType::Cup;
            held.thumbTop = heldSpot->style == weapons::HotspotStyle::ThumbTop;
            held.overlap  = CLAMP(0.f, heldSpot->overlap, 1.f) * weapons::maxOverlapCm;
            setManualFingers(held, heldSpot->def.manual, heldSpot->def.curl, heldSpot->def.thumbAcross);
            // Held fully by a grip or a cup (not while taking it, nor a blade, where the hand slides): its settled place.
            // (flatgrip3: not a hand put on a pole's shaft as drawn, poleShaftGrip -- the hotspot's settled place is beside the
            // drawn shaft, and the fingers closed round that, in the air: the shaft as drawn is what they close on.)
            if (gripBlend >= 1.f && weapons::isGripType(heldSpot->type) && hp.helps && otherSlot >= 0 &&
                !vh().shaftGripped[hand] && handrig::usable(viewModel(handrig::modelName())))
            {
                held.canonical      = true;
                held.canonicalInRig = canonicalHotspotGrip(hand,
                                                           otherSlot,
                                                           entities().weapon[other].ent.model,
                                                           heldSpot->def,
                                                           true,
                                                           drawnFlip(other));
                held.offset = heldSpot->def.visualPos != glm::vec3{0.f} || heldSpot->def.visualAngles != glm::vec3{0.f};
                if (held.offset)
                {
                    held.fitInRig = canonicalHotspotGrip(hand,
                                                         otherSlot,
                                                         entities().weapon[other].ent.model,
                                                         heldSpot->def,
                                                         false,
                                                         drawnFlip(other));
                }
            }
        }
    }
    else if ((freeHelp || (!otherSubject && view::onFlatPole(hand))) && entities().weapon[other].ent.model)
    {
        // The other hand's weapon, held anywhere: wrapped where the hand is on it. (polepose: so is flat play's hand
        // pinned on a pole weapon held as a spear, its shaft, closed round it.)
        held = {&entities().weapon[other].ent, entities().weapon[other].mirrored, 0, true};
        held.overlap = otherSlot >= 0 ? CLAMP(0.f, weapons::value(otherSlot, Key::GripOverlap), 1.f) * weapons::maxOverlapCm
                                      : -1.f;
    }
    else if (slot >= 0 && slot != fist)
    {
        held = {&weapon.ent, mirrored, 0, true, true};
        weaponFingers(held, slot);
        const float flip = weaponCarried()[hand] ? 0.f : gripFlip(hand);
        reverseGripFingers(held, slot, flip);
        if (!weaponCarried()[hand] && handrig::usable(viewModel(handrig::modelName())))
        {
            held.canonical      = true;
            held.canonicalInRig = canonicalOwnGrip(hand, slot, weapon.ent.model, true, flip);
            held.offset = weapons::vec(slot, Key::HandOnlyX, Key::HandOnlyY, Key::HandOnlyZ) != glm::vec3{0.f} ||
                          weapons::vec(slot, Key::HandOnlyPitch, Key::HandOnlyYaw, Key::HandOnlyRoll) != glm::vec3{0.f};
            if (held.offset)
            {
                held.fitInRig = canonicalOwnGrip(hand, slot, weapon.ent.model, false, flip);
            }
        }
    }
    else if (otherSubject)
    {
        // (another's empty hand holds nothing: props, limbs and the torch are the local player's)
    }
    else if (vh().embedPins[hand].weight > 0.f && embedPinUsable(vh().embedPins[hand]))
    {
        // A blade in a body (Quake/game/vr_embedhold.cpp): by its handle, as a weapon in the hand; else wrapped where the hand is on it.
        const EmbedPin& pin = vh().embedPins[hand];
        held                = {&cl_entities[pin.ent], false, -1, true};
        if (const int embedSlot = embedHandleSlot(hand); embedSlot >= 0 && embedSlot != fist)
        {
            weaponFingers(held, embedSlot);
            const float flip = pin.reversed && reverseGripAllowed(embedSlot) ? 1.f : 0.f;
            reverseGripFingers(held, embedSlot, flip);
            if (handrig::usable(viewModel(handrig::modelName())))
            {
                held.canonical      = true;
                held.canonicalInRig = canonicalOwnGrip(hand, embedSlot, cl_entities[pin.ent].model, true, flip);
                held.offset = weapons::vec(embedSlot, Key::HandOnlyX, Key::HandOnlyY, Key::HandOnlyZ) != glm::vec3{0.f} ||
                              weapons::vec(embedSlot, Key::HandOnlyPitch, Key::HandOnlyYaw, Key::HandOnlyRoll) !=
                                  glm::vec3{0.f};
                if (held.offset)
                {
                    held.fitInRig = canonicalOwnGrip(hand, embedSlot, cl_entities[pin.ent].model, false, flip);
                }
            }
        }
        else if (const int poleSlot = weapons::slotForModel(cl_entities[pin.ent].model);
                 poleSlot >= 0 && twohand::poleWeapon(poleSlot))
        {
            // (vrspear: a hand on a stuck pole's shaft wraps it as the pole held anywhere does, its Grip Overlap: the
            // palm where it was on the shaft held, not pressed a few centimetres off it.)
            held.overlap = CLAMP(0.f, weapons::value(poleSlot, Key::GripOverlap), 1.f) * weapons::maxOverlapCm;
        }
    }
    else if (const int ent = held::heldEntity(hand))
    {
        held = propHeld(cl_entities[ent]);
    }
    else if (LimbHold limb; limbHold(hand, limb) && (limb.shape || limb.tug))
    {
        if (TugGrab tg; tugGrab(hand, limb, tg))
        {
            // A tug-of-war's: the fingers round the weapon it holds as drawn, not the monster's arm.
            held = {&cl_entities[tg.prop], false, -1};
        }
        else if (limb.shape)
        {
            // A ragdoll's limb (limbHold): its mesh, as drawn (its part: what keeps its grasp apart from the others').
            held         = {&cl_entities[limb.num], false, limb.part};
            held.shape   = limb.shape;
            held.toWorld = limb.toWorld;
            // (Laid on it, palm first, already, flat play's hand: the fit only settles it, not a search 5 cm round it,
            // which took the palm into a thin limb for more fingers on it.)
            held.palmMost = limbEase()[hand].laid ? layFitMost : -1.f;
        }
    }
    else if ((lighter::held(hand) && entities().lighter.ent.model) ||
             (flashlight::holds(hand) && entities().flashlight.ent.model))
    {
        // The lighter or flashlight as placed this frame (both are set up after the hands).
        entity_t(&torch)[2] = placedTorch;
        torch[hand]         = lighter::held(hand) ? entities().lighter.ent : entities().flashlight.ent;
        if (lighter::held(hand))
            torch[hand].frame = lighter::frame();
        glm::vec3 origin, angles;
        if (lighterpose::heldPlace(s, hand, origin, angles) || flashlight::heldPlace(s, hand, origin, angles))
        {
            for (int i = 0; i < 3; i++)
            {
                torch[hand].origin[i] = origin[i];
                torch[hand].angles[i] = angles[i];
            }
            held = {&torch[hand], false, 0};
            // Its grip's fingers (vr_flashlight_low_* or _high_*: Fingers, the curls, Thumb Across, Overlap).
            if (flashlight::Fingers f; lighterpose::fingers(hand, f) || flashlight::fingers(hand, f))
            {
                held.overlap = f.overlap * weapons::maxOverlapCm;
                setManualFingers(held, f.manual, f.curl, f.thumbAcross);
            }
        }
    }
    if (!held.ent && !otherSubject)
    {
        ropeHeld(hand, held); // (ropes8a: a climbable rope or pole in the hand)
    }
    return held;
}

} // namespace

bool mantleHeld(const hands::State& s, int hand, glm::vec3& pos, glm::vec3& rot)
{
    MantleHeld& m = seatView().mantleHeld[hand];
    m.frame       = -1;
    // (vrfeel2: and a headset's armed hand resting on the top of the ledge it pushed down on, climb's restStep)
    if (otherSubject || !climb::mantleArmedHand(hand))
    {
        return false;
    }
    // (as placeController asks for it: an armed hand's controller is its own there, held nothing else; the same answer)
    const bool mirrored = hand == HAND_OFF;
    glm::vec3  at = s.pos[hand], angles = s.rot[hand], lightShift{0.f};
    if (climb::drawnHand(s, hand, anglesBasis(weaponAngleOffsets(weapons::fistSlot(), mirrored)), at, angles, lightShift) <=
        0.f)
    {
        return false;
    }
    (void)keepOnArm(hand, s.pos[hand], at, angles);
    m.frame = host_framecount;
    m.pos   = at;
    m.rot   = angles;
    // The weapon's pose moved and turned with the controller: its place the hand's, its turn by the hand's.
    const glm::mat3 turn = anglesBasis(angles) * glm::transpose(anglesBasis(s.rot[hand]));
    pos                  = at + turn * (pos - s.pos[hand]);
    rot                  = basisAngles(turn * anglesBasis(rot));
    return true;
}

bool mantleHeldNow(int hand, glm::vec3& pos, glm::vec3& rot)
{
    const MantleHeld& m = seatView().mantleHeld[hand];
    if (m.frame != host_framecount)
    {
        return false;
    }
    pos = m.pos;
    rot = m.rot;
    return true;
}

void setupHand(const hands::State& s, int hand)
{
    QVR_PROFILE("hand");
    const view::ViewEntity& weapon   = entities().weapon[hand];
    const bool              mirrored = hand == HAND_OFF;
    const int               fist     = weapons::fistSlot();
    const int               slot     = weapons::slotForModel(weapon.ent.model);

    if (!weapon.ent.model)
    {
        entities().hand[hand].visible = false;
        rigHands()[hand].drawn        = false;
        rigHands()[hand].held         = Held{};
        return;
    }

    glm::vec3  controllerPos = s.pos[hand], controllerRot = s.rot[hand];
    const bool own      = !otherSubject; // (another player's, a bot's: his hand on his weapon, none of your own holds)
    const bool freeHelp = own && placeController(s, hand, mirrored, fist, controllerPos, controllerRot);
    // (mantle3) An armed hand on a flat mantle's ledge: where its weapon was placed with it (mantleHeld), held as there.
    glm::vec3 armedRot = s.rot[hand];
    if (own && mantleHeldNow(hand, controllerPos, controllerRot))
    {
        armedRot = controllerRot;
    }
    // Flatscreen play, the free hand pinned on the other hand's pole weapon held as a spear (any: twohand::poleWeapon):
    // solved on the pole as drawn this frame, its grip as the view placed it now (chooseGrip, just before), by the
    // pin's share. flatsight pinned it to last frame's grip carried with the holding hand, which trailed or led the
    // pole as he turned; a thrust's slide (flatplay::thrustOffSlide) is in the grip. (lanceoffhand, his flat note
    // 2026-11-24; its turn moves with the holding hand's: vr_view.cpp, the hands' drawn offsets.)
    if (const float pin = own && flatplay::active() ? flatsight::pinShare(hand) : 0.f;
        pin > 0.f && twohand::poleWeapon(weapons::slotForModel(entities().weapon[1 - hand].ent.model)))
    {
        controllerPos = glm::mix(controllerPos, s.grip2H[1 - hand], pin);
    }

    // The hand turned from the controller by the fist's angle offsets, rigidly (round 21, second pass: added as Euler
    // angles, the hand slid round what it held as the wrist turned, and its grasp was solved again and again).
    glm::vec3 handRot = basisAngles(anglesBasis(controllerRot) * anglesBasis(weaponAngleOffsets(fist, mirrored)));

    // The hand is where the controller is, holding a weapon or not (round 21: the weapon is placed in the hand, and the
    // fingers wrap it; it was drawn at an anchor of the weapon, which the settings kept within 0.8 of a
    // centimetre of the controller).
    glm::vec3  pos  = controllerPos;
    bool       hide = false;
    glm::mat4  motion{1.f}; // the weapon's firing animation where the hand holds it (animationMotion)
    const bool armed = slot >= 0 && slot != fist;
    if (armed)
    {
        hide    = weapons::value(slot, Key::HideHand) != 0.f;
        handRot = attachedTurn(armedRot, slot, mirrored, weaponAngleOffsets(fist, mirrored), hand);
        // Round 21, third pass: the Hand Only offset (vr_wofs_hand_only_*): the drawn hand moved and turned on the
        // weapon, in the aim frame, about its palm; the weapon, its muzzle and its aim stay, the fingers wrap it again.
        moveDrawnHand(hand,
                      mirrored,
                      attachedTurn(armedRot, slot, mirrored, glm::vec3{0.f}, hand),
                      weapons::vec(slot, Key::HandOnlyX, Key::HandOnlyY, Key::HandOnlyZ),
                      weapons::vec(slot, Key::HandOnlyPitch, Key::HandOnlyYaw, Key::HandOnlyRoll),
                      mirrored,
                      pos,
                      handRot);
        if (own)
        {
            embedGripProbe(hand, true, slot, pos, handRot);
        }
    }
    else if (const int embedSlot = own ? embedHandleSlot(hand) : -1; embedSlot >= 0 && embedSlot != fist)
    {
        // On a blade in a body, by its handle: as it held it (the branch above's, from where it is drawn on it).
        hide    = weapons::value(embedSlot, Key::HideHand) != 0.f;
        handRot = attachedTurn(controllerRot, embedSlot, mirrored, weaponAngleOffsets(fist, mirrored), hand);
        moveDrawnHand(hand,
                      mirrored,
                      attachedTurn(controllerRot, embedSlot, mirrored, glm::vec3{0.f}, hand),
                      weapons::vec(embedSlot, Key::HandOnlyX, Key::HandOnlyY, Key::HandOnlyZ),
                      weapons::vec(embedSlot, Key::HandOnlyPitch, Key::HandOnlyYaw, Key::HandOnlyRoll),
                      mirrored,
                      pos,
                      handRot);
        embedGripProbe(hand, false, embedSlot, pos, handRot);
    }
    else if (own)
    {
        ropeGrip(hand, mirrored, pos, handRot); // (ropes8a: on a climbable rope or pole, round it)
    }
    // Just off a blade in a body: eased from where it was on it, the weapon in it with it (setupWeapon), one turn about the
    // same pivot and one arm-clamped move for both (his note 2026-11-06: the axe stays in the drawn hand all the way).
    if (EmbedEase ease; own && embedEase(hand, ease))
    {
        const glm::vec3 pre  = pos;
        const glm::mat3 turn = glm::mat3_cast(ease.turn);
        if (armed)
        {
            pos = ease.pivot + ease.offset + turn * (pos - ease.pivot);
        }
        else if (const EmbedPin& pin = vh().embedPins[hand]; pin.bodyEase)
        {
            // Empty hand in flat play (e.g., dropped blade, or off-hand pinned onto a pole): ease directly from its body-carried
            // release point to its current pose, kept on its arm (matches ease.pivot + ease.offset when pos == s.pos[hand]).
            const glm::vec3 from     = embedBodyPos() + embedBodyTurn() * pin.bodyRel;
            const glm::vec3 easedRot = basisAngles(turn * anglesBasis(controllerRot));
            pos                      = glm::mix(pre, from, pin.bodyW);
            keepOnArm(hand, pre, pos, easedRot);
        }
        else
        {
            pos += ease.offset;
        }
        handRot = basisAngles(turn * anglesBasis(handRot));
        if (armed)
        {
            embedEaseProbe(s, hand, pre, pos);
        }
    }
    if (armed)
    {
        motion = animationMotion(weapon, pos);
    }

    // Steadying the other hand's weapon in the "fixed" two-handed display mode: the hand moves
    // onto the weapon's foregrip (blending in and out with the grip), turned like the holding
    // hand plus the weapon's fixed-hand angles (old engine's V_SetupFixedHelpingHandViewEnt).
    const int other = 1 - hand;
    // (Flatscreen play's stance: the free hand drawn on a long gun's own two-handed hotspot, as this pose has a helping
    // hand there, with no grip taken: flatsight::lookShare. 0 in a headset.)
    const float realBlend = s.grip2HValid[other] ? twohand::transition(other) : 0.f;
    const float lookBlend = realBlend <= 0.f && own ? flatsight::lookShare(hand) : 0.f;
    glm::vec3   lookPoint{0.f};
    const int   lookSpot = lookBlend > 0.f ? view::twoHandSpot(s, other, lookPoint) : -1;
    if (lookSpot >= 0)
    {
        // (Down the fore-end towards the other hand where the arm can't take the hotspot itself: flatsight::lookSlide.)
        lookPoint -= anglesBasis(s.visualRot[other])[0] * flatsight::lookSlide(hand);
    }
    // (Off it while the hand is drawn on a hold: a flat mantle's free hand goes from the gun to the ledge and back.)
    const float gripBlend = (lookSpot >= 0 ? lookBlend : realBlend) * (1.f - climb::drawnShare(hand));
    const int   otherSlot = weapons::slotForModel(entities().weapon[other].ent.model);
    // The hotspot it holds the other hand's weapon by (the blade's, for the half-sword grip).
    const WorldHotspot* heldSpot = nullptr;
    if (gripBlend > 0.f && twohand::bladeGrip(other))
    {
        for (const WorldHotspot& w : worldHotspots()[other])
        {
            heldSpot = w.type == weapons::HotspotType::Blade ? &w : heldSpot;
        }
    }
    else if (lookSpot >= 0)
    {
        heldSpot = &worldHotspots()[other][lookSpot];
    }
    else if (gripBlend > 0.f && chosenGrip()[other] >= 0)
    {
        heldSpot = &worldHotspots()[other][chosenGrip()[other]];
    }
    const HandPose hp{s,
                      hand,
                      mirrored,
                      fist,
                      slot,
                      other,
                      gripBlend,
                      otherSlot,
                      heldSpot,
                      freeHelp,
                      weapon,
                      (own && twohand::helping(hand)) || lookSpot >= 0,
                      lookSpot >= 0,
                      lookSpot >= 0 ? lookPoint : s.grip2H[other]};
    if (own)
    {
        const glm::vec3 freePos = pos, freeRot = handRot; // (its own pose: where a let-go eases to)
        steadyOther(hp, pos, handRot, hide, motion);
        easeGripSwitch(s, hand, other, gripBlend, lookSpot >= 0, freePos, freeRot, pos, handRot);
        // (reloadfix7, his words 2026-11-29 item 3: "the end 'return' pose should have the off-hand grip the weapon in
        // the 2H grip hotspot": flat play's grip pin carries the free hand onto the grip (a procedural reload's return
        // in step with its key) but only vr_twohand's hold, taken after (0.2 s), turned it onto it: the grenade
        // launcher's hand 71 degrees off its hold at the return's end. Turned onto the grip with the pin, vr_twohand's
        // turn from there; its place as before.)
        const float pinTurn = lookSpot < 0 && s.grip2HValid[other] && otherSlot >= 0 ? flatsight::pinShare(hand) : 0.f;
        if (pinTurn > realBlend && realBlend < 1.f)
        {
            glm::vec3           pinAt;
            const int           pinSpot = view::twoHandSpot(s, other, pinAt);
            const WorldHotspot* w       = pinSpot >= 0 ? &worldHotspots()[other][pinSpot] : nullptr;
            const glm::vec3     onGrip  = helpingTurn(s.rot[other],
                                                      other,
                                                      hand,
                                                      otherSlot,
                                                      w && w->type == weapons::HotspotType::Cup,
                                                      w ? w->angles : glm::vec3{0.f});
            const glm::quat     from = glm::quat_cast(anglesBasis(handRot)), to = glm::quat_cast(anglesBasis(onGrip));
            // (flatspear: by the pin's lead over vr_twohand's hold, handing over to its turn as that comes on; the lead's
            // share of what was left, (pinTurn - realBlend) / (1 - realBlend), stayed whole up to the hold's last frame and
            // then dropped, the spear's hand snapping 4 units along the shaft as the grip came back off a rope.)
            handRot = basisAngles(glm::mat3_cast(glm::slerp(from, to, pinTurn - realBlend)));
        }
    }
    if (lookSpot >= 0)
    {
        // Kept against the other hand: the gun gone (no hotspot to go by), it eases back off the last place it had.
        const glm::mat3 toOther = glm::transpose(anglesBasis(s.rot[other]));
        vh().lookLast[hand]     = {toOther * (pos - s.pos[other]), glm::quat_cast(toOther * anglesBasis(handRot))};
    }
    else if (const float lastLook = lookBlend * (1.f - climb::drawnShare(hand)); lastLook > 0.f)
    {
        const glm::mat3 fromOther = anglesBasis(s.rot[other]);
        pos                       = glm::mix(pos, s.pos[other] + fromOther * vh().lookLast[hand].pos, lastLook);
        handRot                   = basisAngles(glm::mat3_cast(
            glm::slerp(glm::quat_cast(anglesBasis(handRot)), glm::quat_cast(fromOther) * vh().lookLast[hand].turn, lastLook)));
    }

    // A free hand pushed into the other hand's weapon stops at its surface (drawn only), held back a few centimetres at
    // most: past that it passes into it until it is out again (vr_hand_collide). Not flat-screen play's procedural reload's
    // hand (vr_flatprocreload.cpp): empty at the port after a round went in, it pushed the gun ~0.45 units, eased back (prlfix).
    pushOut(hand,
            own && gripBlend <= 0.f && !freeHelp && (slot < 0 || slot == fist) && !held::heldEntity(hand) &&
                !lighter::held(hand) && !flashlight::holds(hand) && limbEase()[hand].blend <= 0.f &&
                vh().embedPins[hand].weight <= 0.f && !flatprocreload::busy(hand),
            pos,
            handRot,
            mirrored);

    // The hand-off (vr_twohand.cpp): a helping hand's drawn pose is what it carries a gun by, and a
    // hand carrying one is drawn so.
    if (own && twohand::helping(hand))
    {
        twohand::recordHelp(s, hand, pos, handRot, drawnAs()[other].pos, drawnAs()[other].rot, drawnAs()[other].mirrored);
    }
    else if (own && twohand::carryingHand(s, hand, pos, handRot))
    {
        hide = false;
    }

    // wpnstate (his VR note vrtesthall_2026-12-02_17-36-33: "if I was holding ... the shotgun from its pump, and I use
    // it to stab the enemy while holding it only from the pump, then I should still be holding onto the pump when the
    // shotgun has been embedded"; "a sword ... from the blade ... I should still be holding it at the same place"): the
    // hand's drawn pose on the weapon it holds itself, kept as the pole grip's is (poleGripNote), so that a stab that
    // sticks puts the hand on the stuck weapon where it held it (embedPinStep), whatever part it held.
    if (own && !flatplay::active() && !freeHelp && slot >= 0 && slot != fist && entities().weapon[hand].visible &&
        entities().weapon[hand].ent.model)
    {
        if (view::WeaponMount m; view::weaponMount(hand, m))
        {
            poleGripNote(hand, entities().weapon[hand].ent, m.mirrored, pos, handRot, s.pos[hand], s.rot[hand]);
        }
    }

    // Flatscreen play's spear pose (flatmelee3; his item 14, 2026-11-23): each hand's own drawn turn on the pole, the
    // last word on its pose (the grip's turn, the free hand's look share and pinned pose all came before): the hand on
    // the other's pole by vr_flat_pole_off_pitch / _yaw (as it takes it), the holding hand by vr_flat_pole_hand_pitch /
    // _yaw / _roll (the spear itself stays). In the hand's own frame, about its palm's middle; as for the main hand,
    // mirrored for the off hand. Drawn only.
    vh().shaftGripped[hand] = false;
    if (own && flatplay::active())
    {
        glm::vec3 turn{0.f}, move{0.f};
        // (flatspear, his flat note 2026-12-04: "If I climb a rope while holding a spear/lance, the off-hand stays on the
        // spear instead of grabbing the rope": the pin's share, unlike gripBlend, was not eased off by the hand's share on
        // a hold, so the shaft grip below snapped it back onto the pole: off it as the hand is drawn on its hold.)
        const float onPole    = za::max(gripBlend, flatsight::pinShare(hand) * (1.f - climb::drawnShare(hand)));
        const bool  holdsPole = onPole > 0.f && otherSlot >= 0 && twohand::poleWeapon(otherSlot);
        // (polepose, flatmelee4's flipped grips: the pole held reversed is drawn turned half round about the fist
        // (vr_flat_revgrip_pole_*), and the hand pinned on it, carried with that turn and turned by its own pose below, ended
        // off the drawn shaft. By the flip's share its grip channel goes onto the pole as drawn, the least turn and move
        // (alignChannel), so it closes round the shaft.)
        // (flatembed3, his item 7: and in every other state too -- held upright, swung, thrust, guarding -- fully:
        // the pole as drawn this frame, whatever turned it, poleShaftGrip.)
        view::WeaponMount m;
        float             shaftK = 0.f;
        // (The pole's drawn flip: flatparry3's vr_flat_revgrip_pole_off_* turn the hand on it held reversed, by its share.)
        float poleFlip = 0.f;
        if (glm::vec3 wf, wu; holdsPole && view::heldWeaponAxes(other, wf, wu, poleFlip))
        {
            poleFlip = za::clamp(poleFlip, 0.f, 1.f);
        }
        else
        {
            poleFlip = 0.f;
        }
        if (holdsPole && view::weaponMount(other, m) && glm::distance(m.muzzle, m.pos) > 1.f)
        {
            shaftK = za::min(onPole, 1.f);
        }
        float shaftPitch = 0.f;
        if (holdsPole)
        {
            const auto deg = [poleFlip](const Tunable& upright, const Tunable& flipped, float most)
            { return glm::mix(za::clamp(upright.value, -most, most), za::clamp(flipped.value, -most, most), poleFlip); };
            turn = glm::vec3{deg(vr_flat_pole_off_pitch, vr_flat_revgrip_pole_off_pitch, 90.f),
                             deg(vr_flat_pole_off_yaw, vr_flat_revgrip_pole_off_yaw, 90.f),
                             deg(vr_flat_pole_off_roll, vr_flat_revgrip_pole_off_roll, 180.f)} *
                   onPole;
            // (flatembed4: the shaft grip's share of the hand's pitch is turned about the shaft after it, turnAboutShaft, not
            // before: its least turn onto the shaft undid it, vr_flat_pole_off_pitch turning the hand 2 of 30 degrees.)
            shaftPitch = turn.x * shaftK;
            turn.x -= shaftPitch;
        }
        else if (slot >= 0 && slot != fist && twohand::poleWeapon(slot))
        {
            turn = glm::vec3{za::clamp(vr_flat_pole_hand_pitch.value, -90.f, 90.f),
                             za::clamp(vr_flat_pole_hand_yaw.value, -90.f, 90.f),
                             za::clamp(vr_flat_pole_hand_roll.value, -180.f, 180.f)};
            // (lance4, his flat notes 2026-11-24: and moved in its own frame by _hand_fwd / _up / _out: x forward, y
            // left, so out, the main hand's right, is -y; mirrored for the off hand.)
            move = glm::vec3{za::clamp(vr_flat_pole_hand_fwd.value, -10.f, 10.f),
                             -za::clamp(vr_flat_pole_hand_out.value, -10.f, 10.f),
                             za::clamp(vr_flat_pole_hand_up.value, -10.f, 10.f)};
        }
        moveDrawnHand(hand, mirrored, handRot, move, turn, hand == HAND_OFF, pos, handRot);
        if (shaftK > 0.f)
        {
            // (flatgrip3, his item 8: on the shaft as the pole's model is drawn, poleShaftLine; the drawn weapon's
            // origin, the main hand's mount, is off it. That line only for a model without a shape.)
            glm::vec3       on = m.pos, axis = m.muzzle - m.pos;
            float           shaftRadius = -1.f;
            const entity_t& pole        = entities().weapon[other].ent;
            if (!poleShaftLine(pole, m.mirrored, m.muzzle, on, axis, shaftRadius))
            {
                on          = m.pos;
                axis        = m.muzzle - m.pos;
                shaftRadius = -1.f;
            }
            poleShaftGrip(hand, mirrored, on, axis, shaftK, pos, handRot, -1.f, shaftRadius);
            turnAboutShaft(on, axis, shaftPitch, pos, handRot);
            if (shaftK >= 0.999f)
            {
                vh().shaftGripped[hand] = true;
                poleProbeLine[hand]     = {true, on, glm::normalize(axis), &pole, m.mirrored};
            }
        }
        // (flatparry3, his flat note 2026-11-26: the other hand on a flipped pole moved off it by
        // vr_flat_revgrip_pole_off_up / _off_out, by the flip's share: after its shaft grip, which closed it round the
        // shaft again (the upright's vr_flat_pole_off_up / _off_out move its grip point, before it). Up off the pole
        // and out to the hand's own side, level across it; drawn only.)
        if (const float k = poleFlip * za::min(onPole, 1.f);
            k > 0.f && view::weaponMount(other, m) && glm::distance(m.muzzle, m.pos) > 1.f)
        {
            const glm::vec3 way = glm::normalize(m.muzzle - m.pos);
            if (const glm::vec3 across = glm::cross(way, glm::vec3{0.f, 0.f, 1.f}); glm::length(across) > 1e-3f)
            {
                const glm::vec3 right  = glm::normalize(across);
                const glm::vec3 poleUp = glm::cross(right, way);
                const float     out    = za::clamp(vr_flat_revgrip_pole_off_out.value, -10.f, 10.f) *
                                         (hand == HAND_OFF ? -1.f : 1.f);
                pos += (poleUp * za::clamp(vr_flat_revgrip_pole_off_up.value, -10.f, 10.f) + right * out) * k;
            }
        }
    }

    // vrspear (his VR note 2026-11-26 20:07: "it should always sort of like snap to have the shaft held inside the
    // hand"): VR's other hand holding a pole weapon anywhere (vr_twohand.cpp's FREE_POLE grip; drawn where it took
    // hold, slid or kept on the pole: freeHand) closed round the shaft as drawn, flat play's own shaft grip
    // (poleShaftLine, poleShaftGrip) by the grip's blend: the least turn and move, so its place along the shaft stays
    // the grip's. Drawn only: the aim and the grip go by the controller, the drawn hand off it by a few centimetres as
    // on any grip. Its pose on the pole kept for a stab that sticks (poleGripNote).
    // (flatspear: off the shaft as the hand is drawn on a hold, as flat play's.)
    if (const float poleK = own && !flatplay::active() && freeHelp
                                ? twohand::poleHelpShare(hand) * (1.f - climb::drawnShare(hand))
                                : 0.f;
        poleK > 0.f)
    {
        view::WeaponMount m;
        const entity_t&   pole = entities().weapon[other].ent;
        if (pole.model && view::weaponMount(other, m) && glm::distance(m.muzzle, m.pos) > 1.f)
        {
            glm::vec3 on, axis;
            float     shaftRadius = -1.f;
            if (!poleShaftLine(pole, m.mirrored, m.muzzle, on, axis, shaftRadius))
            {
                on          = m.pos;
                axis        = glm::normalize(m.muzzle - m.pos);
                shaftRadius = -1.f;
            }
            poleShaftGrip(hand, mirrored, on, axis, poleK, pos, handRot, -1.f, shaftRadius);
            if (poleK >= 0.999f)
            {
                vh().shaftGripped[hand] = true;
                poleProbeLine[hand]     = {true, on, axis, &pole, m.mirrored};
            }
            poleGripNote(hand, pole, m.mirrored, pos, handRot, s.pos[hand], s.rot[hand]);
        }
    }

    // A hand on a pole weapon stuck in a body by its shaft (a grip hotspot, not its handle: embedDrawnHand), the same
    // shaft grip as held (flatembed3, his item 7: "if the blade is embedded ... the off-hand looks completely
    // detached"): the shaft's line as the blade is drawn (handleLine: the pole's own), by the pin's eased weight.
    if (const EmbedPin& pin = vh().embedPins[hand]; own && pin.on && !pin.byHandle && embedPinUsable(pin))
    {
        const entity_t& e        = cl_entities[pin.ent];
        const int       poleSlot = weapons::slotForModel(e.model);
        glm::vec3       muzzle, butt, second;
        int             secondType = 0;
        if (poleSlot >= 0 && twohand::poleWeapon(poleSlot) &&
            view::weaponLocalGeometry(e.model, muzzle, butt, second, secondType))
        {
            // (Its way the butt-to-tip line's, through the grip hotspot it holds: the hotspot is on the shaft as drawn. The model's
            // butt-to-tip points themselves, so placed, were measured 13 to 21 units off the drawn hand on the spear's grip.)
            const glm::mat4 frame = hotspotFrame(e, false);
            glm::vec3       dir   = glm::mat3{frame} * (muzzle - butt);
            glm::vec3 on = pin.spot >= 0 ? glm::vec3{frame * glm::vec4{weapons::hotspot(poleSlot, pin.spot).pos, 1.f}} : pos;
            // (flatgrip3, his item 8: the shaft's line itself as the model is drawn, poleShaftLine, at the hotspot's
            // place along it: the hotspot, authored by hand, may sit beside the shaft by a little.)
            float shaftRadius = -1.f;
            if (glm::vec3 lineOn, lineAxis; poleShaftLine(e, false, on + dir, lineOn, lineAxis, shaftRadius))
            {
                on  = lineOn + lineAxis * glm::dot(on - lineOn, lineAxis);
                dir = lineAxis * za::max(glm::length(dir), 1.f);
            }
            const float     w   = pin.weight * pin.weight * (3.f - 2.f * pin.weight);
            const glm::vec3 was = pos;
            poleShaftGrip(hand, mirrored, on, dir, w, pos, handRot, pin.spot >= 0 ? 0.f : -1.f, shaftRadius);
            // (Flat play: a grip past the arm's reach, the hand slid down the shaft towards the shoulder until it
            // reaches, on the shaft all the way: keepOnArm between it and the same hand moved along the shaft to its
            // point nearest the shoulder. Before, the hand was drawn back off the hotspot towards its own place, short
            // of the spear, in the air.)
            const glm::vec3 gripped = pos;
            glm::vec3       shoulder{0.f};
            float           most = 0.f;
            if (flatplay::active() && glm::length(dir) > 1e-3f && avatar::embedReachNow(hand, reachHead(), shoulder, most))
            {
                const glm::vec3 n = glm::normalize(dir);
                keepOnArm(hand, pos + n * glm::dot(shoulder - on, n), pos, controllerRot);
                // (No point of the shaft in reach -- the pole far out on the other hand's side --: as near it as the
                // arm reaches, pulled from the shaft's nearest point straight towards the shoulder. flatembed4: before,
                // it went back to where embedDrawnHand kept it on its arm, which out of reach itself was its own place,
                // the spear's stuck shaft 38 cm away.)
                const glm::vec3 wristOff = wristOffsetFor(hand, controllerRot);
                if (const float d = glm::distance(pos + wristOff, shoulder); d > most && d > 1e-3f)
                {
                    pos = shoulder + (pos + wristOff - shoulder) * (most / d) - wristOff;
                }
            }
            // (flatgrip3: the probe skips a hand the arm holds short of the shaft, off its line: not on it, by design.)
            const glm::vec3 slid = pos - gripped;
            const bool offLine   = glm::length(dir) > 1e-3f &&
                                   glm::length(slid - glm::normalize(dir) * glm::dot(slid, glm::normalize(dir))) > 0.1f;
            if (w >= 0.999f && glm::length(dir) > 1e-3f && !offLine)
            {
                poleProbeLine[hand] = {true, on, glm::normalize(dir), &e, false};
            }
            if (vr_debug_axestick.value >= 3)
            {
                Con_Printf("embedpin: hand %d on the shaft of %d: moved %.1f units (spot %d %.1f units from the controller)\n",
                           hand,
                           pin.ent,
                           glm::distance(was, pos),
                           pin.spot,
                           glm::distance(was, on));
            }
        }
    }

    // What the fingers wrap (vr_hand_fit): the gun in the hand, the other hand's gun it helps hold (its foregrip, a
    // sword's blade), a carried box or gib, the flashlight.
    Held held = heldBy(hp);
    // Flat-screen play's procedural reload (prlmove): its free hand bringing the round to the port goes on the gun as
    // drawn (the gun sways off its game pose on the move; the round is aimed at the port in the game's frame).
    if (own)
    {
        flatprocreload::attachDrawn(s, hand, pos, handRot);
        flatprocreload::noteDrawn(s, hand, pos, handRot);
        // (reloadstudio2) The item in its free hand rigid on the hand as drawn now (a real reload's carried round,
        // placed where the server holds it in the hand; the Reload Studio's lock's, as measured there), and wrapped by
        // the same grasp with its prop's fingers: before, the real one rode the hand placed before the attach (off the
        // drawn hand and moving in it, so the grasp re-solved warm every frame and its palm drifted up to the 20 degree
        // limit), and the lock's was drawn after the hands, not wrapped (the fingers closed to a fist through it).
        if (flatprocreload::busy(hand))
        {
            if (placePrlItem(hand, pos, handRot))
            {
                held = propHeld(entities().prlPair.ent);
            }
            else if (held::heldEntity(hand) != 0)
            {
                held::followHand(hand, pos, handRot);
            }
        }
    }
    drawHand(hand, pos, handRot, mirrored, hide, held, motion);
    // (flatgrip3: the probe of a hand put on a pole's shaft above, measured as drawn: after the grasp's palm move.)
    poleProbeNote(hand, mirrored, pos, handRot);
}

// The jointed hand drawn at (`pos`, `handRot`), holding `held`.
void drawHand(int              hand,
              const glm::vec3& pos,
              const glm::vec3& handRot,
              bool             mirrored,
              bool             hide,
              const Held&      held,
              const glm::mat4& motion)
{
    ghostDrawn()[hand] = {pos, handRot, mirrored, host_framecount}; // (Ghost Hands: how far it is drawn from its controller)
    setupRigHand(hand, pos, handRot, mirrored, hide, held, motion);
}

void setupGhostHands(const hands::State& s)
{
    // (Flat play: no real controller for a ghost to show, its hands posed by the game: none drawn. optfix, OPTIONS_AUDIT.md)
    const int   mode = flatplay::active() ? 0 : static_cast<int>(vr_ghost_hands.value);
    const float m2u  = units::metresToUnits();
    for (int hand = 0; hand < 2; hand++)
    {
        view::ViewEntity& ghost       = entities().ghostHand[hand];
        ghost.visible                 = false;
        const view::ViewEntity& base  = entities().hand[hand];
        const GhostDrawn&       drawn = ghostDrawn()[hand];
        if (mode <= 0 || !s.valid || (vr_ghost_hands_which.value >= 1.f && hand != HAND_OFF) ||
            !rigHands()[hand].drawn || !base.visible || !base.ent.model || drawn.frame != host_framecount)
        {
            continue;
        }
        // Where setupHand would draw it with its controller where it really is (before the walls, the two-handed grip
        // and the weight's spring) and nothing holding it elsewhere: on its own weapon as held, or empty.
        const bool mirrored = hand == HAND_OFF;
        const int  fist     = weapons::fistSlot();
        const int  slot     = weapons::slotForModel(entities().weapon[hand].ent.model);
        // The hand placed for controller pose `at`, `turn`: its place (returned) and its angles (`handRot`).
        const auto placeAt = [&](const glm::vec3& at, const glm::vec3& turn, glm::vec3& handRot)
        {
            glm::vec3 p = at + anglesBasis(turn)[1] * (vr_ghost_hands_test_offset.value / 100.f * m2u);
            handRot     = basisAngles(anglesBasis(turn) * anglesBasis(weaponAngleOffsets(fist, mirrored)));
            if (slot >= 0 && slot != fist)
            {
                handRot = attachedTurn(turn, slot, mirrored, weaponAngleOffsets(fist, mirrored), hand);
                moveDrawnHand(hand,
                              mirrored,
                              attachedTurn(turn, slot, mirrored, glm::vec3{0.f}, hand),
                              weapons::vec(slot, Key::HandOnlyX, Key::HandOnlyY, Key::HandOnlyZ),
                              weapons::vec(slot, Key::HandOnlyPitch, Key::HandOnlyYaw, Key::HandOnlyRoll),
                              mirrored,
                              p,
                              handRot);
            }
            return p;
        };
        const glm::vec3 rot = s.unresolvedRot[hand];
        glm::vec3       handRot;
        const glm::vec3 pos = placeAt(s.unresolvedPos[hand], rot, handRot);
        // What it is measured against: the real controller, kicked as a shot's recoil kicks the drawn hand (the view's
        // shakes, vr_view.cpp) unless that should bring no ghost out (vr_ghost_hands_ignore_recoil).
        glm::vec3 recoilPos, recoilAngles;
        weaponfx::recoilOffset(hand, s.unresolvedRot[hand], recoilPos, recoilAngles);
        const bool      kicked      = glm::length(recoilPos) > 0.f || glm::length(recoilAngles) > 0.f;
        glm::vec3       measuredRot = handRot;
        const glm::vec3 measured    = kicked && vr_ghost_hands_ignore_recoil.value != 0.f
                                          ? placeAt(s.unresolvedPos[hand] + recoilPos, rot + recoilAngles, measuredRot)
                                          : pos;
        // Faded in as the drawn hand leaves it: the further apart of its grip and a point 15 cm ahead of it (a heavy
        // weapon's lag turns the hand about its grip).
        const float ahead = 0.15f * m2u;
        const float apart = za::max(glm::distance(measured, drawn.pos),
                                    glm::distance(measured + hands::forward(measuredRot) * ahead,
                                                  drawn.pos + hands::forward(drawn.rot) * ahead)) *
                            100.f / m2u;
        const float from  = za::max(vr_ghost_hands_fade_from.value, 0.f),
                    range = za::max(vr_ghost_hands_fade_range.value, 0.01f);
        const float alpha = za::clamp(vr_ghost_hands_alpha.value, 0.f, 1.f) * za::clamp((apart - from) / range, 0.f, 1.f);
        if (kicked)
        {
            ghostRecoil.frames++;
            ghostRecoil.maxAlpha = za::max(ghostRecoil.maxAlpha, alpha);
            ghostRecoil.maxApart = za::max(ghostRecoil.maxApart, apart);
        }
        // Holding a body (an enemy alive, a ragdoll alive or dead): no ghost unless asked
        // (vr_ghost_hands_ignore_bodies; his note, 2026-11-01 18:24: only in other situations, a weapon in two hands).
        const bool onBody     = holdsBody(hand);
        const bool bodyHidden = onBody && vr_ghost_hands_ignore_bodies.value != 0.f;
        if (onBody)
        {
            ghostBody.frames++;
            ghostBody.maxAlpha = za::max(ghostBody.maxAlpha, alpha);
            ghostBody.maxDrawn = za::max(ghostBody.maxDrawn, bodyHidden ? 0.f : alpha);
        }
        // Climbing (either hand on a hold): none either unless asked (vr_ghost_hands_ignore_climb; his note
        // e1m1_2026-11-02_23-26-45).
        const bool climbing    = climb::holding(HAND_MAIN) || climb::holding(HAND_OFF);
        const bool climbHidden = climbing && vr_ghost_hands_ignore_climb.value != 0.f;
        if (climbing)
        {
            ghostClimb.frames++;
            ghostClimb.maxAlpha = za::max(ghostClimb.maxAlpha, alpha);
            ghostClimb.maxDrawn = za::max(ghostClimb.maxDrawn, climbHidden ? 0.f : alpha);
        }
        // On a blade stuck in a body: none either unless asked (vr_ghost_hands_ignore_embed; his note 2026-11-05).
        const bool onBlade     = vh().embedPins[hand].weight > 0.f || vh().embedPins[hand].release > 0.f;
        const bool bladeHidden = onBlade && vr_ghost_hands_ignore_embed.value != 0.f;
        if (onBlade && !bladeHidden && alpha >= 0.02f)
        {
            embedProbe.ghost = za::fmax(embedProbe.ghost, alpha);
            embedProbeWrite();
        }
        // OBS recording: none unless asked (vr_obsrec_ghost_hands; his note 2026-11-16).
        const bool recHidden = obs::hides(obs::Hide::GhostHands);
        if (vr_obsrec_as_if.value != 0.f || recHidden) // (vr_obsrec_test's measure: recording, as if or for real)
        {
            ghostRec.frames++;
            ghostRec.maxAlpha = za::max(ghostRec.maxAlpha, alpha);
            ghostRec.maxDrawn = za::max(ghostRec.maxDrawn,
                                        recHidden || bodyHidden || climbHidden || bladeHidden ? 0.f : alpha);
        }
        if (alpha < 0.02f || bodyHidden || climbHidden || bladeHidden || recHidden)
        {
            continue;
        }
        // The drawn hand's mesh as posed (its fingers, its bones: handBonePoses), placed there; translucent and tinted.
        ghost = base;
        view::ViewEntity placed;
        (void)rigPlacement(hand, pos, handRot, drawn.mirrored, &placed);
        for (int i = 0; i < 3; i++)
        {
            ghost.ent.origin[i] = placed.ent.origin[i];
            ghost.ent.angles[i] = placed.ent.angles[i];
        }
        ghost.ent.alpha     = static_cast<unsigned char>(ENTALPHA_ENCODE(alpha));
        const float tint    = za::clamp(vr_ghost_hands_tint.value, 0.f, 1.f);
        ghost.lightMultiply = true;
        ghost.lightMod      = za::max(vr_ghost_hands_lightness.value, 0.f) *
                              glm::mix(glm::vec3{1.f}, glm::vec3{0.7f, 1.f, 1.6f}, tint);
        ghost.visible       = true;

        // With forearms: from the drawn elbow to the ghost's wrist (the drawn wrist, carried with the hand).
        glm::vec3            wrist, along;
        avatar::ForearmFrame elbow;
        if (mode >= 2 && avatar::forearm(hand, wrist, along) && avatar::forearmFrame(hand, 0.f, elbow))
        {
            const glm::vec3 inHand = glm::transpose(anglesBasis(drawn.rot)) * (wrist - drawn.pos);
            const glm::vec3 to     = pos + anglesBasis(handRot) * inHand;
            const glm::vec4 colour{glm::mix(glm::vec3{0.9f, 0.75f, 0.65f}, glm::vec3{0.55f, 0.75f, 1.f}, tint), alpha * 0.8f};
            lines::sceneLine(elbow.point, to, 0.07f * m2u, colour, colour);
        }
    }
}

// ----------------------------------------------------------------------------
// Weapon posing mode (vr_posing.cpp): the weapon floating still in front of the player, drawn as the weapon hand holds
// it (by setupWeapon, from a hand put where its settings, whatever they are now, leave the weapon where it floats); the
// posing hand drawn at its controller, passing through it (unsolved; for a moment after a set, wrapping it as play
// will); and what confirming would write (posing::Candidate), worked out from the placement's own steps undone.

// The turn of an entity as drawn (R_EntityMatrix's, without its origin).
[[nodiscard]] glm::mat3 entityTurn(const entity_t& e)
{
    float  m[16];
    vec3_t origin{0.f, 0.f, 0.f}, angles;
    VectorCopy(e.angles, angles);
    R_EntityMatrix(m, origin, angles, ENTSCALE_DEFAULT);
    return glm::mat3{glm::make_mat4(m)};
}

// Where the floating weapon goes at first: level, facing where the head does, its grip (the holding hand's point: the
// weapon's origin) 40 cm ahead of the head and 35 cm below it (the chest); the sticks turn it about the middle of its
// grip and muzzle.
void placeFloating(const hands::State& s, posing::Session& ps)
{
    const float      m2u = units::metresToUnits();
    const glm::vec3  level{0.f, s.headAngles.y, 0.f};
    const glm::vec3  grip     = s.head + hands::forward(level) * (0.4f * m2u) - glm::vec3{0.f, 0.f, 0.35f * m2u};
    const bool       mirrored = ps.weaponHand == HAND_OFF;
    view::ViewEntity ve;
    place(ve, ps.model, grip, level, 0, mirrored);
    ps.turn        = anglesBasis(level);
    ps.modelOrigin = glm::vec3{hotspotFrame(ve.ent, mirrored)[3]};
    const glm::vec3
        muzzle = view::anchorPosition(ve,
                                      weapons::anchor(ps.slot, Key::MuzzleAnchor),
                                      weapons::vec(ps.slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
    ps.pivot       = glm::mix(grip, muzzle, 0.5f);
    ps.tiltAxis    = ps.turn[1]; // across the view (to the left)
    ps.startOrigin = ps.modelOrigin;
    ps.startTurn   = ps.turn;
    ps.placed      = true;
}

// The weapon hand put where its weapon, placed by its settings now, is drawn where it floats: the weapon's turn is the
// hand's turned by its angle offsets (weaponTurn), its model's origin the hand's point plus its offset in its own frame.
void holdFloating(hands::State& s, const posing::Session& ps)
{
    const int        wh       = ps.weaponHand;
    const bool       mirrored = wh == HAND_OFF;
    const glm::vec3  wt       = basisAngles(ps.turn);
    view::ViewEntity ve;
    place(ve, ps.model, glm::vec3{0.f}, {-wt.x, wt.y, wt.z}, 0, mirrored);
    s.pos[wh] = ps.modelOrigin - glm::vec3{hotspotFrame(ve.ent, mirrored)[3]};
    // (weaponTurn undone: its angle offsets are composed in the hand's frame.)
    s.rot[wh] = s.visualRot[wh] = handTurnOfWeapon(wt, ps.slot, mirrored);
    wholeTurn()[wh]             = glm::mat3{1.f};
}
} // namespace view_detail

float view::holdPulled(int hand)
{
    return hand == 0 || hand == 1 ? view_detail::holdPull.past[hand] : 0.f;
}

bool view::embedPinProbe(int hand, bool& on, bool& byHandle, int& spot)
{
    if (hand < 0 || hand > 1)
    {
        return false;
    }
    const auto& pin = view_detail::vh().embedPins[hand];
    on              = pin.on;
    byHandle        = pin.byHandle;
    spot            = pin.spot;
    return true;
}

bool view::heldHandPoint(int hand, glm::vec3& out)
{
    if (hand < 0 || hand > 1)
    {
        return false;
    }
    const view::ViewEntity& w    = entities().weapon[hand];
    const view::ViewEntity& base = entities().hand[hand];
    if (!w.visible || !w.ent.model || !base.ent.model)
    {
        return false;
    }
    if (rigHands()[hand].drawn)
    {
        out = view::ModelSpace{base}.point(grasp::palmCentre());
        return true;
    }
    const avatar::HandPose hp = drawnHand(hands::current(), hand);
    out                       = hp.wrist + hp.forward * 3.f; // (hand_base.mdl's palm: about 3 units on from its wrist)
    return true;
}

namespace view_detail
{
namespace
{
// Another player's own hands' drawing state (view::solveHands), by player entity: what setupWeapon and setupHand keep
// of a hand from frame to frame (its jointed hand's fit and curls eased, its entities) and read of it.
struct SubjectHands
{
    bool             used{false};
    view::ViewEntity weapon[2]{}, hand[2]{};
    RigHand          rig[2]{};
    float            fingers[2][FingerCount]{};
    float            bias[2][FingerCount]{};
    twohand::HeldAs  drawnAs[2]{{glm::vec3{0.f}, glm::vec3{0.f}, true}, {glm::vec3{0.f}, glm::vec3{0.f}, false}};
    bool             carried[2]{};
    GhostDrawn       ghost[2]{};
    glm::mat3        wholeTurn[2]{glm::mat3{1.f}, glm::mat3{1.f}};
};
// seat-shared: each player's, by player (not a seat's)
SubjectHands subjectHands[view::demoHandsKey + 1]; // (and the calibration figure's: vr_caldemo.cpp)

// The local player's state and `o`'s exchanged (the same call puts them back).
void swapSubject(SubjectHands& o)
{
    for (int h = 0; h < 2; h++)
    {
        za::genericSwap(o.weapon[h], entities().weapon[h]);
        za::genericSwap(o.hand[h], entities().hand[h]);
        za::genericSwap(o.rig[h], rigHands()[h]);
        for (int f = 0; f < FingerCount; f++)
        {
            za::genericSwap(o.fingers[h][f], fingerFrames()[h][f]);
            za::genericSwap(o.bias[h][f], fingerBias()[h][f]);
        }
        za::genericSwap(o.drawnAs[h], drawnAs()[h]);
        za::genericSwap(o.carried[h], weaponCarried()[h]);
        za::genericSwap(o.ghost[h], ghostDrawn()[h]);
        za::genericSwap(o.wholeTurn[h], wholeTurn()[h]);
    }
}
} // namespace
} // namespace view_detail

void view::solveHands(int                player,
                      const glm::vec3    pos[2],
                      const glm::vec3    rot[2],
                      const int          model[2],
                      const int          frame[2],
                      VrDrawnHand        out[2],
                      const VrDrawnHand* placed)
{
    out[0] = out[1] = VrDrawnHand{};
    if (player < 1 || player > view::demoHandsKey)
    {
        return;
    }
    SubjectHands& o = subjectHands[player];
    if (!o.used)
    {
        // (his entities set up as yours were: drawn by the same placing from here on)
        for (int h = 0; h < 2; h++)
        {
            o.weapon[h] = entities().weapon[h];
            o.hand[h]   = entities().hand[h];
        }
        o.used = true;
    }
    // His controllers, as a hands::State has yours (no calibration's turn, nothing held but his weapons).
    hands::State s;
    s.valid = true;
    for (int h = 0; h < 2; h++)
    {
        s.pos[h] = s.controllerPos[h] = s.calibratedPos[h] = s.unresolvedPos[h] = s.gripPos[h] = pos[h];
        s.rot[h] = s.visualRot[h] = s.controllerRot[h] = s.calibratedRot[h] = s.unresolvedRot[h] = s.aimRot[h] = s.gripRot[h] = rot[h];
    }
    qmodel_t* models[2];
    for (int h = 0; h < 2; h++)
    {
        qmodel_t* m = model[h] > 0 && model[h] < MAX_MODELS ? cl.model_precache[model[h]] : nullptr;
        models[h]   = m && m->type == mod_alias ? m : viewModel("progs/hand.mdl"); // (an empty hand: as yours)
        // His curls: a hand holding a weapon (or a fist) grips as a flatscreen player's does (the grip pressed, the
        // index on the trigger; the fingers then wrap what it holds); an empty one is open.
        const bool grips = models[h] && !isHandModel(models[h]);
        HandInput  holding;
        holding.gripValue  = 1.f;
        holding.thumbTouch = holding.triggerTouch = true;
        for (int f = 0; f < FingerCount; f++)
        {
            o.fingers[h][f] = grips ? targetCurl(holding, f, false) * 5.f : 0.f;
        }
    }
    swapSubject(o);
    otherSubject = true;
    setupWeapon(nullptr, s, HAND_MAIN, models[HAND_MAIN], frame[HAND_MAIN]);
    setupWeapon(nullptr, s, HAND_OFF, models[HAND_OFF], frame[HAND_OFF]);
    // (bots3) The server's place of each weapon (view::placeHeld on its model and Weapon Offsets: the disarm volume's,
    // the muzzle's), drawn as is, the hand fitted to it there: every client draws it where the server has it, whatever
    // its own weapon settings.
    for (int h = 0; h < 2 && placed; h++)
    {
        view::ViewEntity& ve = entities().weapon[h];
        if ((placed[h].flags & VrDrawnHand::weaponBit) && ve.visible && ve.ent.model)
        {
            place(ve, ve.ent.model, placed[h].weaponOrigin, placed[h].weaponAngles, ve.ent.frame, ve.mirrored);
        }
    }
    setupHand(s, HAND_MAIN);
    setupHand(s, HAND_OFF);
    netHands(out);
    otherSubject = false;
    swapSubject(o);
}
