// vr_weight.cpp -- see vr_weight.hpp.
//
// The spring, per hand, in the body's frame (metres, relative to the floor below the head, the play space's turn taken
// out), in fixed substeps of at most a millisecond (the same motion at any frame rate), the hand's target interpolated
// across the frame:
//   linear:  F = k (target - x) + c (target's velocity - v), |F| <= the arm's force;  a = F / m + sag
//   angular: tau = kA e + C (target's spin - w), |tau| <= the wrist's torque, e the turn to the target; plus the
//            centre of mass's weight and its trailing a moving grip: r x m (g sag - a_grip) (r from the grip to it);
//            alpha = tau / I, per axis of the hand (I about the grip: a long thing is slow to pitch and yaw, quicker to roll;
//            a weapon rolls about the forearm, below its body, by the forearm's twist: a quarter of the wrist's kA and
//            torque, gunLoad; its inertia about the forward axis times Roll Weight, vr_weight_spring_roll and w_roll).
// k = 4000 N/m for everything (times vr_weight_spring_stiffness): a thing of m kg follows at sqrt(k / m) rad/s (a 3 kg
// shotgun 37, an 8 kg rocket launcher 22, a 40 kg explosive box 10), capped at 120 (what weighs nothing follows at
// once); the wrist's kA is 400 N m/rad plus 3 per N m of the weight's pull about the grip. c = 2 zeta sqrt(k m)
// (critically damped at vr_weight_spring_damping 1); the damping is against the target's velocity, so a hand moving
// steadily is followed without lag: the lag is in the starts and stops (the error is the hand's acceleration over the
// frequency squared), and a stop overshoots a little and settles. The arm's 400 N and the wrist's 100 N m (times
// vr_weight_spring_strength), beyond holding it up, cap how fast a heavy thing is swung: a 40 kg box gains 10 m/s^2 at
// most. A two-handed grip multiplies both by vr_weight_spring_2h (4: twice as quick). The sag is
// 0.3 of gravity's pull (times vr_weight_spring_sag), 35% of it with the hand at the shoulder, all of it at arm's length.
// Each of these settings is also times the thing's own (Load::tune: Weapon Weights, Held Object Weights).

#include "vr_seat_observations.hpp"
#include "vr_weight_hosted.hpp"
#include "vr_pose_hosts.hpp"
#include "vr_svstatus.hpp"
#include "vr_hand.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_weight_internal.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "tunables/vr_tunables_weight.hpp"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "gl_model.h"
#include "vr_hands.hpp"
#include "vr_weight.hpp"
#include "vr_fatigue.hpp"
#include "vr_flashlight.hpp"
#include "vr_lighter.hpp"
#include "vr_lighter_pose.hpp"
#include "vr_held.hpp"
#include "vr_main.hpp"
#include "vr_profile.hpp"
#include "vr_props.hpp"
#include "vr_protocol.hpp"
#include "vr_ragdoll.hpp"
#include "vr_twohand.hpp"
#include "vr_units.hpp"
#include "vr_weapons.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_api_core.h"
#include "vr_api_host.h"


#include <stdio.h>

namespace qvr::weight
{
using namespace detail;

namespace
{

constexpr float       jumpSpeed = 20.f; // m/s: a hand's target moving faster jumped (put back in the hand at once)
constexpr const char* flashlightModel = "progs/vrflashlight.mdl";
constexpr const char* emptyHandModel  = "empty hand";
constexpr float       looseMass       = 5.f; // kg, at most: what a hand weighs on its way back from a thing it carried
constexpr float       looseDistance = 1.f, looseAngle = 2.f; // cm, degrees off the controller: back at it


// Wrenched out (vr_weight_drop): each hand's controller turns over the last moments (the grip pose as tracked, the
// play space's turn taken out), on the poses' clock (hands::State::poseTime, the headset's frames' times; the frames'
// dt when unknown). Kept long enough for vr_weight_drop_window's most (0.5 s) at 240 Hz.
struct Wrench
{
    static constexpr int size = 128;
    double               t[size]{};
    glm::quat            q[size]{};
    int                  count{0}, newest{-1};
    double               clock{0.0};
    double               poseTime{-1.0}; // the last frame's hands::State::poseTime
    double until{-1.0}; // vr_gametime: the move says "wrenched out" until then (the server reads it once a frame)
};
constexpr double wrenchLatch = 0.15;        // seconds (as the chainsaw's pull)
constexpr double jumpLatch   = 0.05;        // seconds: put back in the hand (a move or two)
constexpr float  wrenchJump  = 90.f * 72.f; // degrees a second (90 a 72 Hz frame): tracking lost and found, not a hand

// A prop's mass as Box3D has it (a listen server), kept while the same thing of the same setting is held.
struct MassCache
{
    int             ent{0};
    const qmodel_t* model{nullptr};
    glm::vec3       boxSize{};
    unsigned        generation{0}; // props::settingsGeneration: a Size or Mass x changed while held weighs it again
    float           mass{0.f};
};
// split19: each seat's (seat::Part::Weight): the hands' weights' springs, wrenches and held masses.
struct WeightSeat
{
    Body      bodies[2];
    Wrench    wrenches[2];
    MassCache massCache[2];
    double    springPoseTime{-1.0}; // the hands::State::poseTime the springs last advanced to (spring)
};

// The poses' own step since the last frame's (hands::State::poseTime: the tracking's sample times), which the hands'
// moves are measured over; the frame's `dt` when either time is unknown or they are too far apart. 0: the same poses
// again. (A pose may be a frame older than the frame's own clock: a hand's move over a late frame, divided by the short
// frame after it, read as a hand several times as fast.)
[[nodiscard]] double poseStep(double last, double now, float dt)
{
    const double posed = now - last;
    return last >= 0.0 && now >= 0.0 && posed >= 0.0 && posed < 0.25 ? posed : static_cast<double>(dt);
}
[[nodiscard]] WeightSeat& wSeat(seat::Seat& s)
{
    return seat::part<WeightSeat>(s, seat::Part::Weight);
}
[[nodiscard]] WeightSeat& wSeat()
{
    return wSeat(seat::current());
}

// split19: each seat's (seat::Part::WeightEase): the weights' eased share.
struct WeightEaseSeat
{
    double easedAt    = -1.0;
    float  easedShare = 0.f; // staminaShare's, eased
};
[[nodiscard]] WeightEaseSeat& wEase(seat::Seat& s)
{
    return seat::part<WeightEaseSeat>(s, seat::Part::WeightEase);
}
[[nodiscard]] WeightEaseSeat& wEase()
{
    return wEase(seat::current());
}

// The prop's mass: its setting, else Box3D's (a listen server: the server's entity of the same number), else estimated.
[[nodiscard]] float propMass(int hand, int ent, const qmodel_t* model, const glm::vec3& boxSize)
{
    const float setting = props::valueFor(model, props::Key::Mass);
    if (setting > 0.f)
    {
        return setting;
    }
    MassCache&     c          = wSeat().massCache[hand];
    const unsigned generation = props::settingsGeneration();
    if (c.ent == ent && c.model == model && c.boxSize == boxSize && c.generation == generation)
    {
        return c.mass;
    }
    c      = {ent, model, boxSize, generation, 0.f};
    c.mass = svstatus::local().active ? localpose::host().weight.mass(ent, model->name) : 0.f;
    if (c.mass <= 0.f)
    {
        c.mass = props::estimateMass(model, boxSize);
    }
    return c.mass;
}

// The stamina's part of a hand's load (an empty hand's is in its mass).
void withStamina(Load& l)
{
    l.staminaMult = l.empty ? 1.f : staminaMultiplier();
    l.staminaAdd  = l.empty ? 0.f : za::max(vr_weight_stamina_add.value, 0.f) * staminaShare();
}

// Not a hand holding a ledge or a rung (the climb pulls by the controller) nor one steadying the other's weapon (it
// stays on its grip).
[[nodiscard]] bool atItsController(int h)
{
    const bool climbing = (cl.protocolflags & PRFL_QUAKEVR) && (cl.stats[protocol::STAT_QVR_CLIMB] & (1 << h)) != 0;
    return !climbing && !twohand::helping(h);
}

// Tired, an empty hand weighs vr_weight_stamina_empty kg at none (on the stamina's curve): a fist (atItsController).
[[nodiscard]] Load emptyHandLoad(int h)
{
    Load        l;
    const float mass = za::max(vr_weight_stamina_empty.value, 0.f) * staminaShare();
    if (mass <= 0.01f || !atItsController(h))
    {
        return l;
    }
    l.valid = true;
    l.empty = true;
    l.model = emptyHandModel;
    rodLoad(l, mass, 0.04f, 0.12f, 0.04f);
    return l;
}

// What hand `h` holds. With the hands (`s`), a two-handed hold's pivot: between the two grips (a box held by its sides,
// a gun by its handle and foregrip), where the thing turns about, so its weight's pull and its inertia are about there.
[[nodiscard]] Load computeLoad(int h, const hands::State* s)
{
    Load        l;
    const float u2m = 1.f / units::metresToUnits();
    // A carried prop (Held Object Weights), the flashlight, else the weapon (Weapon Weights).
    glm::vec3 origin, other{0.f};
    glm::mat3 axes;
    bool      both = false;
    if (const int ent = held::placeInHand(h, origin, axes, both, other))
    {
        const qmodel_t* model = ragdoll::ownModel(cl_entities[ent]); // (a cut-off limb's, not its skinned copy's: its mass)
        glm::vec3 lo, hi;
        if (held::drawnBox(ent, lo, hi))
        {
            const int       slot  = props::slotForModel(model);
            const glm::vec3 size  = hi - lo;
            const float     mass  = propMass(h, ent, model, size);
            const glm::vec3 com   = (lo + hi) * 0.5f + glm::vec3{props::scaledValue(slot, props::Key::ComX),
                                                                 props::scaledValue(slot, props::Key::ComY),
                                                                 props::scaledValue(slot, props::Key::ComZ)};
            const glm::vec3 pivot = both ? other * (0.5f * u2m) : glm::vec3{0.f};
            const glm::vec3 r     = (origin + axes * com) * u2m - pivot;
            const glm::vec3 d     = size * u2m;
            const float     scale = za::max(props::value(slot, props::Key::Inertia), 0.f);
            const glm::mat3 own{glm::vec3{mass / 12.f * (d.y * d.y + d.z * d.z) * scale, 0.f, 0.f},
                                glm::vec3{0.f, mass / 12.f * (d.x * d.x + d.z * d.z) * scale, 0.f},
                                glm::vec3{0.f, 0.f, mass / 12.f * (d.x * d.x + d.y * d.y) * scale}};
            // About the grip, in the hand's axes (the parallel axes); the diagonal (a box held at a corner turns
            // about the hand's axes near enough).
            const glm::mat3 about = axes * own * glm::transpose(axes) +
                                    mass * (glm::dot(r, r) * glm::mat3{1.f} - glm::outerProduct(r, r));
            l.valid               = mass > 0.01f;
            l.prop                = true;
            l.entity              = ent;
            l.model               = model->name;
            l.mass                = mass;
            l.com                 = r;
            l.inertia             = {about[0][0], about[1][1], about[2][2]};
            l.twoHanded           = both ? 1.f : 0.f;
            l.tune                = propTuning(slot);
        }
        return l;
    }
    if (lighter::held(h))
    {
        l.valid = true;
        l.model = lighterpose::modelName;
        rodLoad(l, 0.08f, 0.02f, 0.08f, 0.015f);
        return l;
    }
    if (flashlight::holds(h))
    {
        const float mass = props::valueFor(flashlightModel, props::Key::Mass);
        if (mass > 0.f)
        {
            l.valid = true;
            l.model = flashlightModel;
            rodLoad(l, mass, 0.05f, 0.25f, 0.025f);
            l.tune = propTuning(props::slotForModel(flashlightModel));
        }
        return l;
    }
    const int slot = weapons::heldSlot(h);
    if (slot < 0 || slot == weapons::fistSlot())
    {
        return emptyHandLoad(h);
    }
    const float mass = weapons::value(slot, weapons::Key::Mass);
    if (mass <= 0.01f)
    {
        return l;
    }
    l.valid = true;
    l.model = weapons::cvar(slot, weapons::Key::ID)->string;
    gunLoad(l,
            mass,
            weapons::value(slot, weapons::Key::Balance) * 0.01f,
            za::max(weapons::value(slot, weapons::Key::Span), 1.f) * 0.01f);
    // Gibs on its blade: the sum of the masses, the balance point moved to them, each one's turn about the grip.
    if (const glm::vec3 gibs = svstatus::local().active ? localpose::host().weight.skeweredGibs(CL_SeatIndex(), h)
                                                        : held::skewerLoad(h);
        gibs.x > 0.f)
    {
        l.com.x = (mass * l.com.x + gibs.y) / (mass + gibs.x);
        l.mass  = mass + gibs.x;
        l.inertia += glm::vec3{gibs.x * gunRollRadius2, gibs.z, gibs.z};
    }
    l.twoHanded = za::clamp(twohand::support(h), 0.f, 1.f); // (a hotspot's grip, or the other hand anywhere on it)
    l.tune      = weaponTuning(slot);
    l.slot      = slot;
    l.heft      = heft(slot);
    if (!s)
    {
        return l;
    }
    // The other hand on it: at a hotspot (its point), or anywhere (its place on it: the same pivot, NOTES.md
    // vrfiringrange_2026-10-01_17-10-50).
    float     onGrip = za::clamp(twohand::transition(h), 0.f, 1.f);
    glm::vec3 gripAt{0.f};
    bool      gripped = onGrip > 0.f && s->grip2HValid[h];
    if (gripped)
    {
        gripAt = s->grip2H[h];
    }
    else if (float t = 0.f; twohand::freeGripPoint(*s, h, gripAt, t) && t > 0.f)
    {
        gripped = true;
        onGrip  = za::clamp(t, 0.f, 1.f);
    }
    const glm::mat3 hand = held::axesFromAngles(&s->rot[h][0], true);
    glm::vec3       axis{1.f, 0.f, 0.f}; // the weapon's, in the hand's axes
    // Carried off its handle (the hand-off, a hotspot, anywhere): its centre of mass is where it is drawn, its Balance
    // ahead of its handle, not ahead of this hand.
    twohand::HeldAs as{glm::vec3{0.f}, glm::vec3{0.f}, false};
    const bool      carried = twohand::carrying(h) && twohand::carriedWeapon(*s, h, as);
    if (carried)
    {
        glm::vec3 f, r, u;
        hands::angleVectors(as.rot, f, r, u);
        axis  = glm::transpose(hand) * f;
        l.com = glm::transpose(hand) * (as.pos - s->pos[h]) * u2m +
                axis * (weapons::value(slot, weapons::Key::Balance) * 0.01f);
    }
    if (gripped)
    {
        // Held by its handle and a foregrip (or both hands on it anywhere): it turns about between them (as far as the
        // grip is taken).
        l.com -= glm::transpose(hand) * (gripAt - s->pos[h]) * (0.5f * u2m * onGrip);
    }
    if (gripped || carried)
    {
        // A rod along `axis` (its own inertia: about its middle; about its length as gunLoad's), about the pivot (the
        // parallel axes).
        const float     length = za::max(weapons::value(slot, weapons::Key::Span), 1.f) * 0.01f;
        const glm::mat3 along  = glm::outerProduct(axis, axis);
        const glm::vec3 r      = l.com;
        const glm::mat3 about  = l.mass * gunRollRadius2 * along +
                                 l.mass * length * length / 12.f * (glm::mat3{1.f} - along) +
                                 l.mass * (glm::dot(r, r) * glm::mat3{1.f} - glm::outerProduct(r, r));
        l.inertia              = {about[0][0], about[1][1], about[2][2]};
    }
    return l;
}

// How far the hand is from its shoulder, 0 (at it) .. 1 (at arm's length), in the body's frame (metres).
[[nodiscard]] float extension(const hands::State& s, int h, const glm::vec3& grip, const glm::vec3& base, float turnYaw)
{
    const float     u2m  = 1.f / units::metresToUnits();
    const glm::vec3 head = hands::rotateYaw(s.head - base, -turnYaw) * u2m;
    glm::vec3       f, r, u;
    hands::angleVectors({0.f, s.headAngles.y - turnYaw, 0.f}, f, r, u);
    const bool      right    = h == HAND_MAIN; // (the right controller)
    const glm::vec3 shoulder = head + glm::vec3{0.f, 0.f, -0.22f} + r * (right ? 0.18f : -0.18f);
    return za::clamp(glm::distance(grip, shoulder) / 0.62f, 0.f, 1.f);
}

// vr_debug_weight: a line a frame per hand holding something: where it is tracked (target, body frame metres) and
// drawn, how far apart (cm, degrees; the drawn turn's pitch, yaw and roll less the target's) and the drawn speed.
FILE* traceFile = nullptr; // vr_debug_weight's weight_trace file (trace)

void trace(int h, const Load& l, const glm::vec3& xt, const glm::quat& qt, const glm::vec3& x, const glm::quat& q, float speed, float droopDeg)
{
    FILE*& file = traceFile;
    if (!vr_debug_weight.value)
    {
        if (file)
        {
            fclose(file);
            file = nullptr;
        }
        return;
    }
    if (!file && !(file = fopen(va("%s/weight_trace.txt", com_gamedir), "w")))
    {
        return;
    }
    const glm::vec3 ta = anglesFromQuat(qt), da = anglesFromQuat(q);
    const auto      wrap = [](float a) { return za::remainder(a, 360.f); };
    const float     off  = glm::distance(x, xt) * 100.f;
    const float     ang  = glm::degrees(glm::length(rotationVector(qt * glm::conjugate(q))));
    fprintf(file,
            "%.4f %s %s mass %.2f mult %.3f 2h %.2f target %.4f %.4f %.4f drawn %.4f %.4f %.4f off_cm %.2f ang_deg %.2f dpitch %.2f dyaw %.2f "
            "droll %.2f speed %.3f model %s tpitch %.2f tyaw %.2f troll %.2f\n",
            vr_gametime,
            h == HAND_MAIN ? "main" : "off",
            l.model,
            l.mass,
            l.staminaMult,
            l.twoHanded,
            xt.x,
            xt.y,
            xt.z,
            x.x,
            x.y,
            x.z,
            off,
            ang,
            wrap(da.x - ta.x),
            wrap(da.y - ta.y),
            wrap(da.z - ta.z),
            speed,
            "spring",
            ta.x,
            ta.y,
            ta.z);
    if (vr_debug_weight.value >= 2)
    {
        // (off its target with the droop; and off the controller itself: the droop taken out of the target)
        const glm::quat hand    = qt * glm::angleAxis(-glm::radians(droopDeg), glm::vec3{0.f, 1.f, 0.f});
        const float     handAng = glm::degrees(glm::length(rotationVector(hand * glm::conjugate(q))));
        Con_Printf("weight: %s pitch %+.2f below the controller\n",
                   h == HAND_MAIN ? "main" : "off",
                   za::remainder(anglesFromQuat(q).x - anglesFromQuat(hand).x, 360.f));
        Con_Printf("weight: %s %s %.1f kg x%.2f off %.2f cm %.2f deg (the controller %.2f, droop %.1f), 2h %.2f, com %.3f %.3f %.3f m, inertia %.4f %.4f %.4f\n",
                   h == HAND_MAIN ? "main" : "off",
                   l.model,
                   l.mass,
                   l.staminaMult,
                   off,
                   ang,
                   handAng,
                   droopDeg,
                   l.twoHanded,
                   l.com.x,
                   l.com.y,
                   l.com.z,
                   l.inertia.x,
                   l.inertia.y,
                   l.inertia.z);
    }
}

// Wrenched out: hand `h`'s controller turned faster than its weapon's limit over the window (the grip pose as tracked,
// the play space's turn taken out: the stick's turning and walking don't count, nor does the spring's lag).
void wrenchFrame(int h, const hands::State& s, float turnYaw, const Load& l, float dt)
{
    Wrench&      w    = wSeat().wrenches[h];
    const double step = poseStep(w.poseTime, s.poseTime, dt);
    w.poseTime        = s.poseTime;
    if (step <= 0.0 && w.count > 0)
    {
        return; // (the same poses again)
    }
    w.clock += step;
    const bool  weapon = l.valid && !l.prop && !l.empty && !lighter::held(h) &&
                         modelmeta::identifyPath(l.model) != modelmeta::Id::Vrflashlight;
    const float limit  = weapon && vrActive() ? dropLimit(l.mass, l.twoHanded) : 0.f;
    if (limit <= 0.f)
    {
        w.count = 0;
        return;
    }
    const glm::quat q = quatFromAngles(s.gripRot[h] - glm::vec3{0.f, turnYaw, 0.f});
    if (w.count > 0 && glm::degrees(glm::length(rotationVector(q * glm::conjugate(w.q[w.newest])))) >
                           wrenchJump * static_cast<float>(step))
    {
        w.count = 0;
    }
    w.newest      = (w.newest + 1) % Wrench::size;
    w.t[w.newest] = w.clock;
    w.q[w.newest] = q;
    w.count       = za::min(w.count + 1, Wrench::size);

    // The newest sample at least the window old (else the oldest kept, once half the window is kept).
    const double window = za::clamp(static_cast<double>(vr_weight_drop_window.value), 0.005, 0.5);
    int          from   = -1;
    for (int i = 1; i < w.count; i++)
    {
        const int k = (w.newest - i + Wrench::size) % Wrench::size;
        from        = k;
        if (w.clock - w.t[k] >= window)
        {
            break;
        }
    }
    const double span = from >= 0 ? w.clock - w.t[from] : 0.0;
    if (from < 0 || span < window * 0.5)
    {
        return;
    }
    const float speed = glm::degrees(glm::length(rotationVector(q * glm::conjugate(w.q[from])))) / static_cast<float>(span);
    if (speed > limit)
    {
        w.until = vr_gametime + wrenchLatch;
        w.count = 0;
        Con_DPrintf("weight drop: %s %s wrenched out: %.0f deg/s over %.3f s, limit %.0f (%.1f kg, two hands %.2f)\n",
                    h == HAND_MAIN ? "main" : "off",
                    l.model,
                    speed,
                    span,
                    limit,
                    l.mass,
                    l.twoHanded);
    }
}

} // namespace

za::U8 dropBits()
{
    za::U8 bits = 0;
    if (vr_gametime < wSeat().wrenches[HAND_OFF].until)
    {
        bits |= 1; // QC VR_HANDDROP_OFF
    }
    if (vr_gametime < wSeat().wrenches[HAND_MAIN].until)
    {
        bits |= 2; // VR_HANDDROP_MAIN
    }
    if (vr_gametime < wSeat().bodies[HAND_OFF].jumpUntil)
    {
        bits |= 4; // VR_HANDJUMP_OFF
    }
    if (vr_gametime < wSeat().bodies[HAND_MAIN].jumpUntil)
    {
        bits |= 8; // VR_HANDJUMP_MAIN
    }
    return bits;
}

static void table_f()
{
    const Load held[2]{load(0), load(1)};
    localpose::host().weight.printWeightTable(held);
}

void registerCommands()
{
    Cmd_AddCommand("vr_weight_table", table_f);
}

float staminaShare()
{
    if (wEase().easedAt == vr_gametime)
    {
        return wEase().easedShare;
    }
    const float target = staminaShareFor(fatigue::staminaLeft());
    const float dt = wEase().easedAt >= 0.0 ? static_cast<float>(za::clamp(vr_gametime - wEase().easedAt, 0.0, 0.25)) : 1.f;
    wEase().easedAt    = vr_gametime;
    wEase().easedShare = target + (wEase().easedShare - target) * za::exp(-dt / 0.25f);
    if (za::fabs(wEase().easedShare - target) < 1e-4f)
    {
        wEase().easedShare = target; // (settled exactly: unchanged at 0)
    }
    return wEase().easedShare;
}

float staminaMultiplier()
{
    return 1.f + (za::max(vr_weight_stamina_max.value, 1.f) - 1.f) * staminaShare();
}

float effectiveMass(const Load& l)
{
    return l.empty ? l.mass : l.mass * l.staminaMult + l.staminaAdd;
}

Load load(int hand)
{
    Load l = hand == 0 || hand == 1 ? computeLoad(hand, nullptr) : Load{};
    withStamina(l);
    return l;
}

Offset offset(int hand)
{
    return hand == 0 || hand == 1 ? wSeat().bodies[hand].off : Offset{};
}

// Heavy handling ------------------------------------------------------------------------------------------------------

namespace
{

// A hand's load's heavy shares now: its one-handed struggle and its recovering kick.
void heavyShares(Load& l, const Body& b)
{
    const float one    = 1.f - za::clamp(l.twoHanded, 0.f, 1.f);
    l.struggle         = l.heft * one * za::clamp(vr_heavy_struggle.value, 0.f, 1.f);
    const double time  = za::max(static_cast<double>(vr_heavy_recoil_time.value), 0.01);
    const double since = vr_gametime - b.kickAt;
    l.kick             = b.kickAt >= 0.0 && since >= 0.0 && since < time
                             ? b.kickShare * one * static_cast<float>(1.0 - since / time)
                             : 0.f;
}

} // namespace

void heavyKick(int hand)
{
    if (hand != 0 && hand != 1)
    {
        return;
    }
    Body&       b     = wSeat().bodies[hand];
    const Load  l     = computeLoad(hand, nullptr);
    const float speed = l.valid && b.active ? kickSpeed(l.slot, l.twoHanded) : 0.f;
    if (speed <= 0.f)
    {
        return;
    }
    // Up about the hand's left axis (a turn about it pitches the barrel down).
    b.w += glm::mat3_cast(b.q) * glm::vec3{0.f, -glm::radians(speed), 0.f};
    b.kickAt    = vr_gametime;
    b.kickShare = l.heft * (1.f - za::clamp(l.twoHanded, 0.f, 1.f));
    if (vr_debug_weight.value)
    {
        Con_Printf("heavy kick: %s %s %.0f deg/s (heft %.2f, two hands %.2f)\n",
                   hand == HAND_MAIN ? "main" : "off",
                   l.model,
                   speed,
                   l.heft,
                   l.twoHanded);
    }
}

namespace
{

// What a hand carried has left it (thrown, let go, burst on what it was swung at) and its weight had the hand behind
// its controller: the hand comes back by the spring, as heavy as before (looseMass at most). Put there at once it went
// 39 cm in a frame in a swing (28 of them its lag): a jump, and the melee lost the swing (VR_Melee_Track: over 30 cm is
// no swing), so that a fist whose limb burst on a grunt went through him.
void looseHand(int h, Load& l, Body& b)
{
    if (l.prop)
    {
        b.carriedMass = effectiveMass(l);
        b.loose       = false;
        return;
    }
    const bool away = b.off.distance > looseDistance || b.off.angle > looseAngle;
    b.loose         = b.active && b.carriedMass > 0.f && (!l.valid || l.empty) && away && atItsController(h);
    if (!b.loose)
    {
        b.carriedMass = 0.f;
        return;
    }
    const float mass = za::max(za::min(b.carriedMass, looseMass), l.mass);
    l                = {};
    l.valid          = true;
    l.empty          = true;
    l.model          = b.model; // (the same thing to the spring: not taken afresh)
    l.entity         = b.entity;
    rodLoad(l, mass, 0.04f, 0.12f, 0.04f);
}

} // namespace

void spring(hands::State& s, float turnYaw, float dt, bool newFrame)
{
    QVR_PROFILE("weight");
    const float     m2u  = units::metresToUnits();
    const glm::vec3 base = s.playerOrigin + s.lean;
    // The springs advance on the poses' own clock, as the wrenches do and as the server's melee measures a blow
    // (VR_Melee_Track over vr_posetime): the hands moved over the poses' step, not the frame's. On the frame's dt, a
    // late frame and a short one after it (a loaded machine, a dropped frame) read a swinging hand as jumped (over
    // jumpSpeed): the weapon put back and marked a jump for jumpLatch, and the server took no speed from the blow
    // crossing its target then (mp_test.py melee/blade: a sword's swing between players dealt nothing, 1 swing in 6).
    // The same poses again: no step (the next poses' step covers the time).
    float posed = dt;
    if (newFrame)
    {
        WeightSeat& seat    = wSeat();
        posed               = static_cast<float>(za::min(poseStep(seat.springPoseTime, s.poseTime, dt), 0.1));
        seat.springPoseTime = s.poseTime;
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        Body&           b  = wSeat().bodies[h];
        const glm::vec3 xt = hands::rotateYaw(s.pos[h] - base, -turnYaw) / m2u;
        glm::quat       qt = quatFromAngles(s.rot[h] - glm::vec3{0.f, turnYaw, 0.f});
        Load            l  = computeLoad(h, &s);
        withStamina(l);
        looseHand(h, l, b);
        if (newFrame && dt > 0.f)
        {
            wrenchFrame(h, s, turnYaw, l, dt);
        }
        // Heavy handling: in one hand, a heavy weapon's struggle and a shot's kick recovering, and its droop (the
        // barrel down about the grip: the target the spring pulls it to; the drawn hand and the aim with it).
        heavyShares(l, b);
        if (const float sag = droop(l.slot, l.twoHanded); sag != 0.f && l.valid)
        {
            qt = qt * glm::angleAxis(glm::radians(sag), glm::vec3{0.f, 1.f, 0.f});
        }
        if (!l.valid)
        {
            b.active      = false;
            b.off         = {};
            b.xt          = xt;
            b.qt          = qt;
            b.targetValid = true;
            continue;
        }
        if (newFrame && posed > 0.f)
        {
            const float snap = za::max(vr_weight_spring_snap.value * l.tune.snap, 1.f);
            // Put back: left too far behind, or the hand jumped (faster than a hand goes: a teleport, the play space
            // re-based, tracking lost and found; as the melee's VR_MELEE_JUMP).
            const bool jumped  = b.targetValid && glm::distance(xt, b.xt) > jumpSpeed * posed;
            const bool snapped = b.active && (jumped || putBack(b, xt, qt, snap));
            bool       flipped = false; // (left half a turn behind part way through the frame: step)
            const bool other   = b.model != l.model || b.entity != l.entity; // (a weapon changed, a prop taken)
            if (b.active && b.targetValid && !snapped && !other)
            {
                const float m   = za::max(effectiveMass(l), 0.01f);
                const float sag = sagShare * za::max(vr_weight_spring_sag.value * l.tune.sag, 0.f) *
                                  (0.35f + 0.65f * za::pow(extension(s, h, b.x, base, turnYaw), 2.f));
                flipped         = step(b, l, m, b.xt, xt, b.qt, qt, posed, sag);
            }
            if (!b.active || !b.targetValid || snapped || flipped || other)
            {
                // Taken (or put back in the hand): where the hand is, at rest (the hand's pose may jump as a weapon
                // comes: its Hand and Weapon Together offset).
                b.active = true;
                b.model  = l.model;
                b.entity = l.entity;
                b.x      = xt;
                b.q      = qt;
                b.v      = glm::vec3{0.f};
                b.w      = glm::vec3{0.f};
                if (snapped || flipped)
                {
                    // The melee takes it for a jump, not a swing. (Once only the half turn: a hand's own jump was
                    // thought one already, but the melee's own test misses one under 30 cm. A target moved at once by
                    // the walls' hold (a weapon slid along the floor, then let go) put a lagging weapon back in the
                    // hand 20-25 cm in a frame: a blow at 3-4 times the hand's speed, a crate broken by one;
                    // archive/ROUND22.md, "Crates: one hit".)
                    b.jumpUntil = vr_gametime + jumpLatch;
                }
                if ((snapped || flipped) && vr_debug_weight.value)
                {
                    Con_Printf("weight: %s put back in the hand (%s; %.1f cm, %.0f deg off; the hand %.2f m/s; snap %.0f cm)\n",
                               h == HAND_MAIN ? "main" : "off",
                               flipped  ? "turned half round"
                               : jumped ? "the hand jumped"
                                        : "too far behind",
                               b.off.distance,
                               b.off.angle,
                               glm::distance(xt, b.xt) / posed,
                               snap);
                }
            }
            b.xt           = xt;
            b.qt           = qt;
            b.targetValid  = true;
            b.off.active   = true;
            b.off.distance = glm::distance(b.x, xt) * 100.f;
            b.off.angle    = glm::degrees(glm::length(rotationVector(qt * glm::conjugate(b.q))));
            trace(h, l, xt, qt, b.x, b.q, glm::length(b.v), droop(l.slot, l.twoHanded));
        }
        if (!b.active)
        {
            continue;
        }
        s.pos[h] = base + hands::rotateYaw(b.x * m2u, turnYaw);
        s.rot[h] = anglesFromQuat(b.q) + glm::vec3{0.f, turnYaw, 0.f};
    }
}

void reset(const SeatCtx& ctx)
{
    wSeat(ctx.mutableSeat()) = WeightSeat{};
    wEase(ctx.mutableSeat()) = WeightEaseSeat{};
}

} // namespace qvr::weight
