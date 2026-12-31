// vr_carry2h.cpp -- see vr_carry2h.hpp.

#include "vr_seat_observations.hpp"
#include "vr_carry2h.hpp"
#include "vr_hull.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vector_relational.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "vr_entclass.hpp"
#include "server.h"
#include "console.h"
#include "render.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "vr_api_phys.h"
#include "vr_testkit.hpp"
#include "vr_box3d.hpp"
#include "cvars/vr_cvars_box3d.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "tunables/vr_tunables_misc_c.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "vr_foegrab.hpp"
#include "vr_grip.hpp"
#include "vr_gripfit.hpp"
#include "vr_held.hpp"
#include "vr_heldpose.hpp"
#include "vr_profile.hpp"
#include "vr_progs.hpp"
#include "vr_units.hpp"
#include "vr_portals.hpp"
#include "vr_server.hpp"
#include "vr_move.hpp"
#include "vr_geom.hpp"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/MinMax.hpp"


namespace qvr::carry2h
{
namespace
{

// A hand pulled off a prop held in both hands still holds it while its fist is within this (metres) of its surface.
constexpr float detachTouch = 0.02f;

// A prop held in both hands stopped by a wall (vr_carry_two_hands_solid): for this long (s) after, the hands may be
// this much further (metres) off it before they let go (they go on into the wall as they push it).
constexpr double wallTime  = 0.3;
constexpr float  wallSlack = 0.3f;


// Both hands pulled off a prop held in both: the one that moved less than half as far as the other, less this (metres),
// keeps it (one hand pulled away from the other held still).
constexpr float keepMoved = 0.03f;

} // namespace

// ----------------------------------------------------------------------------
// Server side

namespace
{

// Server side: where each hand was, from the player's origin, when it was last on its grip (detached).
struct Watch
{
    glm::vec3 onGrip[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    bool      valid[2]{false, false};
    // Where the body was when the thing was last placed from the hands (serverPlace): the hands (moved with the body
    // before the carry's frame) are compared with it moved as far, so the body's own motion (walking, running, sliding
    // out of a teleporter) never pulls a hand off it (round 21, "Hands: both work").
    glm::vec3 placedBody{0.f};
    bool      placed{false};
    double blocked{-1e9}; // when it was last stopped by the level (clear): the hands pushing it in may go wallSlack further
    bool byBody{false}; // ... or by the player's own body, this frame (bodyPlace)
};
// Grip and detachment history always have the same lifetime. Find both with one lookup.
struct ActiveHold
{
    Hold  pose;
    Watch watch;
    // The first hand took part in it with the body holding it off that hand (serverPlace): its reach goes as it moves.
    int       eased{-1};      // that hand,
    glm::vec3 easedFrom{0.f}; // its whole reach
    glm::vec3 easedAt{0.f};   // and where the hand was last, from the player's origin
};
ankerl::unordered_dense::map<int, ActiveHold> holds;

// Where each hand held a thing (in the thing's own frame, its grip) when that hand let go of it held in both (keep):
// the hand gripping it again there takes it (reaches), however far its fist test is off the thing's drawn surface. A
// prop sits where it was fitted to the drawn fist, not to its test: a small one (the heads at Size 0.7, props v57)
// about 2.6 cm off it, past Two-Handed Grab Reach, so the hand that let go of it could not grip it again where it was.
struct LetGo
{
    glm::vec3 grip[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    bool      valid[2]{false, false};
    float     moved{0.f}; // how far the thing then went, onto the other hand (world units)
};
ankerl::unordered_dense::map<int, LetGo> letGo;

// vr_carry2h_grip_test: how far each hand has been off its grip, and the prop off its place, since "sample".
struct GripSample
{
    bool      on{false};
    int       frames{0};
    float     most[2]{0.f, 0.f}; // each hand off its grip (world units)
    float     moved{0.f};        // the prop off its first place (world units)
    float     turned{0.f};       // ... and first turn (degrees)
    float     handsMoved{0.f}; // the controllers off their first places (world units): what the prop's own move follows
    Frame     first{};
    glm::vec3 firstHands[2]{glm::vec3{0.f}, glm::vec3{0.f}};
};
GripSample     gripSample;
testkit::Tally gripTally;

void sampleGrips(const Hold& hold, const Frame& object, const Frame hands[2])
{
    if (!gripSample.on)
    {
        return;
    }
    if (gripSample.frames++ == 0)
    {
        gripSample.first         = object;
        gripSample.firstHands[0] = hands[0].pos;
        gripSample.firstHands[1] = hands[1].pos;
    }
    for (int h = 0; h < 2; h++)
    {
        const float off       = glm::distance(reached(hold, hands[h], h).pos, onGrip(hold, object, h).pos);
        gripSample.most[h]    = za::fmax(gripSample.most[h], off);
        gripSample.handsMoved = za::fmax(gripSample.handsMoved, glm::distance(hands[h].pos, gripSample.firstHands[h]));
    }
    gripSample.moved  = za::fmax(gripSample.moved, glm::distance(object.pos, gripSample.first.pos));
    const float dot   = za::fabs(glm::dot(object.rot, gripSample.first.rot));
    gripSample.turned = za::fmax(gripSample.turned, glm::degrees(2.f * ZA_MATH_ACOSF(za::min(dot, 1.f))));
}

[[nodiscard]] bool brushModel(edict_t* ent)
{
    const int       index = static_cast<int>(ent->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    return model && model->type == mod_brush;
}

// Whether point `at` is inside `ent`'s own box (a brush model's, else its entity's) where `object` has it, grown by
// `grow` units (with vr_carry_two_hands_solid: a hand pushing it against a wall passes into it, or slides along its side).
[[nodiscard]] bool inside(edict_t* ent, const Frame& object, const glm::vec3& at, float grow)
{
    if (!vr_carry_two_hands_solid.value)
    {
        return false;
    }
    const int       index = static_cast<int>(ent->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    const bool      brush = model && model->type == mod_brush;
    const glm::vec3 lo    = brush ? geom::vec(model->mins) : geom::vec(ent->v.mins);
    const glm::vec3 hi    = brush ? geom::vec(model->maxs) : geom::vec(ent->v.maxs);
    const glm::vec3 local = glm::inverse(object.rot) * (at - object.pos);
    return glm::all(glm::greaterThanEqual(local, lo - glm::vec3{grow})) &&
           glm::all(glm::lessThanEqual(local, hi + glm::vec3{grow}));
}

} // namespace

// Solve both grips in the object's room even when the hands straddle the aperture.
static Frame foldedHand(edict_t* player, int hand)
{
    using namespace progs;
    if (const auto* move = server::clientMove(player))
    {
        const glm::vec3 root{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
        const auto      gate   = portals::reach(root, move->hands[1].pos);
        glm::vec3       angles = move->hands[hand].rot;
        angles.y               = anglemod(angles.y + gate.yaw);
        return {gate.turn * (move->hands[hand].pos - gate.from) + gate.to, fromAngles(&angles[0], true)};
    }
    const auto angles = fieldVec(player, progs::handFields(hand).rot);
    return {fieldVec(player, progs::handFields(hand).pos), fromAngles(&angles[0], true)};
}

// Use the same hand for the reach check and the grip record. Start at the drawn hand's
// keep-out point (a controller may already be inside the prop), then close any gap.
static bool secondGrip(edict_t*     ent,
                       edict_t*     player,
                       int          hand,
                       const Frame& at,
                       glm::vec3&   out,
                       float*       fitLimit = nullptr,
                       glm::quat*   wrist    = nullptr)
{
    const heldpose::Hand* r = heldpose::slotHand(player, hand);
    out                     = r && r->outOfEnt == NUM_FOR_EDICT(ent) ? r->outOf : glm::vec3{0.f};
    const glm::quat   inv   = glm::inverse(at.rot);
    const grip::Place current{inv * (geom::vec(ent->v.origin) - at.pos - out),
                              glm::mat3_cast(inv * fromAngles(ent->v.angles, brushModel(ent)))};
    glm::vec3         shift;
    float             limit = -1.f;
    glm::mat3         turn{1.f};
    if (!grip::palmShift(ent, player, hand, current, shift, fitLimit ? &limit : nullptr, wrist ? &turn : nullptr))
        return true;
    const float cm    = 0.01f * units::metresToUnits();
    const float drift = za::fmax(vr_carry_two_hands_drift.value, 0.f) * cm;
    const float fit   = za::fmax(vr_hand_fit_palm.value, 0.f) * cm;
    const float need  = glm::length(shift);
    // (laid on it as it takes it: as much further as that may move it)
    const float most = drift + fit + za::fmax(vr_grip_seat_reach.value, 0.f) * cm;
    if (wrist && vr_debug_carry.value)
    {
        Con_Printf("carry2h: %s hand laid on it: %.1f cm away (%.1f allowed), %.1f cm held out before, turned %.0f degrees\n",
                   hand ? "main" : "off",
                   need / cm,
                   most / cm,
                   glm::length(out) / cm,
                   glm::degrees(glm::angle(glm::normalize(glm::quat_cast(turn)))));
    }
    if (need > most)
    {
        // (laid on it, too far: only onto its surface, as `reaches` found it)
        return wrist && secondGrip(ent, player, hand, at, out, fitLimit);
    }

    if (fitLimit)
        *fitLimit = limit;
    if (wrist)
        *wrist = glm::normalize(glm::quat_cast(turn));
    out += at.rot * shift;
    return true;
}

// The grip fit (vr_gripfit.hpp) of the hand that has just taken hold of what the other holds (the other's was fitted as
// it took it, or is its grip's own place): its grip on it moved out of it if the hand sinks in too deep (the drawn hand
// is held on its grip), the line between the grips with it. The hand then holds it from there (its reach, as a hand
// held out of it does): a grip moved with the hand left behind put the hands' line off the grips' (a phantom turn, the
// shorter the line the more) and the grips' middle off the hands' (each hand off its grip by half the move), so the
// hand that already held it was pulled along.
static void fitGrip(edict_t* ent, edict_t* player, Hold& hold, const Frame& object, const Frame hands[2], glm::vec3 reach[2], float fitLimit)
{
    if (fitLimit == 0.f)
        return;
    const int       num   = NUM_FOR_EDICT(ent);
    const int       first = grip::serverHand(num);
    const int       who   = NUM_FOR_EDICT(player); // (his own hand's rig: gripfit::fit, B3f)
    const glm::vec3 lo{ent->v.mins[0], ent->v.mins[1], ent->v.mins[2]};
    const glm::vec3 hi{ent->v.maxs[0], ent->v.maxs[1], ent->v.maxs[2]};
    const glm::quat toObject = glm::inverse(object.rot);
    bool            moved    = false;
    for (int i = 0; i < 2; i++)
    {
        if (i == first)
        {
            continue;
        }
        glm::vec3 move{0.f};
        if (gripfit::fit(num,
                         i,
                         who,
                         true,
                         glm::mat3_cast(toObject * hands[i].rot),
                         toObject * (hands[i].pos - object.pos),
                         lo,
                         hi,
                         nullptr,
                         move))
        {
            if (fitLimit > 0.f)
                move *= za::min(1.f, fitLimit / za::max(1e-5f, glm::length(move)));
            hold.grip[i] += move;
            reach[i] += glm::inverse(hands[i].rot) * (object.rot * move);
            moved = true;
        }
    }
    if (moved)
    {
        const glm::vec3 d = hold.grip[1] - hold.grip[0];
        hold.span         = glm::length(d);
        hold.axis         = hold.span > 1e-4f ? d / hold.span : glm::vec3{1.f, 0.f, 0.f};
    }
}

// How far the player's body holds `ent`, in the hand at `hand` alone, off its place in it (0: it doesn't).
[[nodiscard]] static glm::vec3 heldOffByBody(edict_t* ent, edict_t* player, const Frame& hand)
{
    const auto& f = progs::fields();
    if (f.carry_offset < 0)
    {
        return glm::vec3{0.f};
    }
    const glm::vec3 o = progs::fieldVec(ent, f.carry_offset); // (forward, right, up)
    const Frame     from{geom::vec(ent->v.origin), fromAngles(ent->v.angles, brushModel(ent))};
    const Frame     place{hand.pos + hand.rot * glm::vec3{o.x, -o.y, o.z}, from.rot};
    Frame           to = place;
    return bodyClear(ent, player, from, to) ? from.pos - place.pos : glm::vec3{0.f};
}

// The reach the body gave the first hand (ActiveHold::eased) goes as that hand moves with the thing off the body: all
// of it over twice its length.
static void easeReach(ActiveHold& active, edict_t* player, const Frame hands[2])
{
    if (active.eased < 0)
    {
        return;
    }
    glm::vec3&      reach = active.pose.reach[active.eased];
    const glm::vec3 at    = hands[active.eased].pos - geom::vec(player->v.origin);
    const float     went  = glm::distance(at, active.easedAt);
    active.easedAt        = at;
    if (active.watch.byBody)
    {
        return;
    }
    const float left = glm::length(reach) - went * 0.5f;
    reach            = left > 0.f ? glm::normalize(active.easedFrom) * left : glm::vec3{0.f};
    active.eased     = left > 0.f ? active.eased : -1;
}

glm::vec3 serverPlace(edict_t* ent, edict_t* player, bool grab)
{
    QVR_PROFILE("carry2h");
    using namespace progs;
    const FieldOffsets& f     = fields();
    const bool          brush = brushModel(ent);
    const glm::vec3     origin{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    if (f.handpos < 0 || f.handrot < 0 || f.offhandpos < 0 || f.offhandrot < 0)
    {
        return origin;
    }
    Frame hands[2];
    for (int h = 0; h < 2; h++)
    {
        hands[h] = foldedHand(player, h);
    }

    const int  num = NUM_FOR_EDICT(ent);
    const auto it  = holds.find(num);
    if (grab || it == holds.end())
    {
        // The hand taking hold of what the other holds alone, drawn held out of it at its surface
        // (vr_hand_collide_props_keep_out; a listen server's own player, or another as his client drew it last:
        // vr_heldpose.hpp): it takes it there, not where the real hand is in it, and holds it from there (Hold::reach).
        glm::vec3 reach[2]{glm::vec3{0.f}, glm::vec3{0.f}};
        glm::quat wrist[2]{glm::quat{1.f, 0.f, 0.f, 0.f}, glm::quat{1.f, 0.f, 0.f, 0.f}};
        float     fitLimit = -1.f;
        int       eased    = -1;
        if (grab)
        {
            const int first = grip::serverHand(num);
            for (int h = 0; h < 2; h++)
            {
                if (h == first)
                {
                    // (off its controller still, as it kept it: slacken)
                    if (grip::handSlack(num, reach[h], wrist[h]))
                    {
                        hands[h].pos += hands[h].rot * reach[h];
                    }
                    else if (const glm::vec3 off = heldOffByBody(ent, player, hands[h]); off != glm::vec3{0.f})
                    {
                        // (drawn on it there: recorded where the controller was, that was deep in it)
                        reach[h] = glm::inverse(hands[h].rot) * off;
                        hands[h].pos += off;
                        eased = h;
                    }
                    continue;
                }
                glm::vec3 out;
                (void)secondGrip(ent, player, h, hands[h], out, &fitLimit, &wrist[h]);
                if (out == glm::vec3{0.f})
                {
                    continue;
                }
                if (vr_debug_carry.value || developer.value)
                {
                    Con_Printf("carry2h: %s hand takes it at its surface, %.1f cm off the controller\n",
                               h ? "main" : "off",
                               static_cast<double>(glm::length(out) / units::metresToUnits() * 100.f));
                }
                hands[h].pos += out;
                reach[h] = glm::inverse(hands[h].rot) * out;
            }
        }
        auto& active = holds[num];
        Hold& hold   = active.pose;
        hold         = record({origin, fromAngles(ent->v.angles, brush)}, hands);
        if (grab)
        {
            fitGrip(ent, player, hold, {origin, fromAngles(ent->v.angles, brush)}, hands, reach, fitLimit);
        }
        hold.reach[0] = reach[0];
        hold.reach[1] = reach[1];
        hold.wrist[0] = wrist[0];
        hold.wrist[1] = wrist[1];
        if (const int first = grip::serverHand(num); first >= 0)
        {
            const int part = box3d::limbPartAt(ent, grip::fistPoint(player, 1 - first));
            glm::quat rot;
            glm::vec3 pos;
            if (part >= 0 && part != static_cast<int>(ent->v.frame) && box3d::limbPartPose(ent, part, rot, pos))
            {
                const Frame at = onGrip(hold, {}, 1 - first); // (the second hand, in the object's space)
                hold.lead      = first;
                hold.part      = part;
                hold.partGrip  = glm::inverse(rot) * (at.pos - pos);
                hold.partTurn  = glm::normalize(glm::inverse(rot) * at.rot * wrist[1 - first]);
            }
            if (vr_debug_carry.value && part >= 0)
            {
                Con_Printf("carry2h: a jointed limb: the %s hand has its part %d, the other its part %d\n",
                           first ? "main" : "off",
                           static_cast<int>(ent->v.frame),
                           part);
            }
        }
        active.watch = {};
        active.eased = eased;
        if (eased >= 0)
        {
            active.easedFrom = reach[eased];
            active.easedAt   = hands[eased].pos - hands[eased].rot * reach[eased] - geom::vec(player->v.origin);
        }
        letGo.erase(num); // (in both hands again)
        return origin;
    }
    easeReach(it->second, player, hands);
    Frame      object  = solve(it->second.pose, hands);
    const bool blocked = clear(num, {origin, fromAngles(ent->v.angles, brush)}, object);
    sampleGrips(it->second.pose, object, hands);
    toAngles(object.rot, ent->v.angles, brush);
    if (const Hold& pose = it->second.pose; pose.lead >= 0)
    {
        box3d::limbPull(ent, pose.part, pose.partGrip, reached(pose, hands[1 - pose.lead], 1 - pose.lead).pos);
    }
    Watch& w = it->second.watch;
    if (blocked)
    {
        w.blocked = qcvm->time;
    }
    w.placedBody = geom::vec(player->v.origin);
    w.placed     = true;
    return object.pos;
}

bool clear(int num, const Frame& from, Frame& to)
{
    // Pushed as hard as the hands like, it stops at the wall (and slides along it), turned as it was if its new turn
    // would put it in (the author's note, vrfiringrange 2026-09-30 02:49: held in both hands, it went through walls).
    if (vr_carry_two_hands_solid.value)
    {
        return box3d::holdClear(num, from.pos, from.rot, to.pos, to.rot);
    }
    return false;
}


namespace
{
// Separation of the turned prop's drawn box from the torso box (the physics body's width, in world units).
// All 15 separating axes are tested: a sideways or tilted crate cannot hide a corner in the body.
[[nodiscard]] glm::vec3 separation(const glm::vec3& lo,
                                   const glm::vec3& hi,
                                   const Frame&     object,
                                   const glm::vec3& bodyLo,
                                   const glm::vec3& bodyHi)
{
    const glm::mat3 axes = glm::mat3_cast(object.rot);
    const glm::vec3 half = (hi - lo) * 0.5f, bodyHalf = (bodyHi - bodyLo) * 0.5f;
    const glm::vec3 d     = object.pos + axes * ((lo + hi) * 0.5f) - (bodyLo + bodyHi) * 0.5f;
    float           least = 1e30f;
    glm::vec3       push{0.f};
    const auto      test = [&](glm::vec3 axis)
    {
        const float length = glm::length(axis);
        if (length < 1e-4f)
        {
            return true;
        }
        axis /= length;
        const float reach = glm::dot(glm::abs(axis), bodyHalf) + za::abs(glm::dot(axis, axes[0])) * half.x +
                            za::abs(glm::dot(axis, axes[1])) * half.y + za::abs(glm::dot(axis, axes[2])) * half.z;
        const float along = glm::dot(d, axis), depth = reach - za::abs(along);
        if (depth <= 0.f)
        {
            return false;
        }
        if (depth < least)
        {
            least = depth;
            push  = axis * (along < 0.f ? -depth : depth);
        }
        return true;
    };
    for (int i = 0; i < 3; i++)
    {
        const glm::vec3 axis = glm::vec3{glm::mat3{1.f}[i]};
        if (!test(axis) || !test(axes[i]))
        {
            return glm::vec3{0.f};
        }
        for (int j = 0; j < 3; j++)
        {
            if (!test(glm::cross(axis, axes[j])))
            {
                return glm::vec3{0.f};
            }
        }
    }
    return push;
}

bool constrain(const glm::vec3& lo, const glm::vec3& hi, const Frame& from, Frame& to, const glm::vec3& bodyLo, const glm::vec3& bodyHi)
{
    Frame     safe{from.pos, to.rot};
    glm::vec3 push    = separation(lo, hi, safe, bodyLo, bodyHi);
    bool      blocked = glm::length(push) > 1e-4f;
    if (blocked)
    {
        // The player may have walked into the previous pose, or the hand rotated a corner into him.
        // Free it on its present side first; the subsequent sweep cannot pull it across his torso.
        safe.pos += push + glm::normalize(push) * 0.05f;
    }
    const glm::mat3 axes = glm::mat3_cast(to.rot);
    const glm::vec3 half = (hi - lo) * 0.5f, bodyHalf = (bodyHi - bodyLo) * 0.5f;
    const glm::vec3 delta = to.pos - safe.pos;
    const glm::vec3 d     = safe.pos + axes * ((lo + hi) * 0.5f) - (bodyLo + bodyHi) * 0.5f;
    float           enter = 0.f, leave = 1.f;
    // Continuous SAT translation sweep: intersect the time intervals of all separating axes. This catches an
    // arbitrarily fast hand move right across the torso even when both endpoints are clear.
    const auto interval = [&](glm::vec3 axis)
    {
        if (glm::length(axis) < 1e-4f)
        {
            return true;
        }
        axis              = glm::normalize(axis);
        const float reach = glm::dot(glm::abs(axis), bodyHalf) + za::abs(glm::dot(axis, axes[0])) * half.x +
                            za::abs(glm::dot(axis, axes[1])) * half.y + za::abs(glm::dot(axis, axes[2])) * half.z;
        const float along = glm::dot(d, axis), motion = glm::dot(delta, axis);
        if (za::abs(motion) < 1e-6f)
        {
            return za::abs(along) < reach;
        }
        const float a = (-reach - along) / motion, b = (reach - along) / motion;
        enter = za::max(enter, za::min(a, b));
        leave = za::min(leave, za::max(a, b));
        return enter < leave;
    };
    bool hit = true;
    for (int i = 0; i < 3 && hit; i++)
    {
        const glm::vec3 axis = glm::mat3{1.f}[i];
        hit                  = interval(axis) && interval(axes[i]);
        for (int j = 0; j < 3 && hit; j++)
        {
            hit = interval(glm::cross(axis, axes[j]));
        }
    }
    if (hit)
    {
        safe.pos += delta * za::max(0.f, enter - 1e-4f);
        blocked = true;
    }
    else
    {
        safe.pos = to.pos;
    }
    to.pos = safe.pos;
    return blocked;
}

[[nodiscard]] float loadScale(float mass, float size)
{
    const float byMass = vr_carry_move_mass.value > 0.f ? mass / vr_carry_move_mass.value : 0.f;
    const float bySize = vr_carry_move_size.value > 0.f ? za::max(0.f, size / vr_carry_move_size.value - 1.f) : 0.f;
    return za::max(za::clamp(vr_carry_move_min.value, 0.05f, 1.f), 1.f / (1.f + za::max(byMass, bySize)));
}

[[nodiscard]] bool solidCarry(edict_t* ent)
{
    return ent && !ent->free && progs::fieldFloatOr(ent, progs::fields().carry_rigid, 0.f) == 2.f;
}

// Its drawn box, in its own frame. False: no model.
[[nodiscard]] bool drawnBox(edict_t* ent, glm::vec3& lo, glm::vec3& hi)
{
    const int index = static_cast<int>(ent->v.modelindex);
    if (index <= 0 || index >= MAX_MODELS || !sv.models[index])
    {
        return false;
    }
    const auto& f = progs::fields();
    held::modelBox(sv.models[index],
                   progs::fieldVec(ent, f.model_scale),
                   progs::fieldVec(ent, f.model_scale_origin),
                   progs::fieldVec(ent, f.model_offset),
                   lo,
                   hi);
    return true;
}

testkit::Tally dragTally; // vr_carry_drag_test's
} // namespace

bool bodyClear(edict_t* ent, edict_t* player, const Frame& from, Frame& to)
{
    if (!vr_carry_body_collision.value || !solidCarry(ent) || !player ||
        progs::fieldFloatOr(ent, progs::fields().carry_portal, 0.f) > 0.f ||
        qcvm->time < progs::fieldFloatOr(player, progs::fields().carry_teleported, 0.f))
    {
        return false;
    }
    glm::vec3 lo, hi;
    if (!drawnBox(ent, lo, hi))
    {
        return false;
    }
    const float     radius = za::max(vr_box3d_player_radius.value, 1.f) * 0.01f * units::metresToUnits();
    const glm::vec3 origin{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    const bool      blocked = constrain(lo,
                                        hi,
                                        from,
                                        to,
                                        origin + glm::vec3{-radius, -radius, player->v.mins[2]},
                                        origin + glm::vec3{radius, radius, player->v.maxs[2]});
    if (blocked)
    {
        // Separating from a torso after the player walked into the old pose must not push the crate into a wall.
        box3d::holdClear(NUM_FOR_EDICT(ent), from.pos, from.rot, to.pos, to.rot);
    }
    return blocked;
}

bool bodyFits(edict_t* ent, edict_t* player, const Frame& at)
{
    if (!vr_carry_body_collision.value || !solidCarry(ent) || !player ||
        progs::fieldFloatOr(ent, progs::fields().carry_portal, 0.f) > 0.f ||
        qcvm->time < progs::fieldFloatOr(player, progs::fields().carry_teleported, 0.f))
    {
        return true;
    }
    glm::vec3 lo, hi;
    if (!drawnBox(ent, lo, hi))
    {
        return true;
    }
    const float     radius = za::max(vr_box3d_player_radius.value, 1.f) * 0.01f * units::metresToUnits();
    const glm::vec3 origin{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    return glm::length(separation(lo,
                                  hi,
                                  at,
                                  origin + glm::vec3{-radius, -radius, player->v.mins[2]},
                                  origin + glm::vec3{radius, radius, player->v.maxs[2]})) < 1e-3f;
}

glm::vec3 bodyPlace(edict_t* ent, edict_t* player, const glm::vec3& target)
{
    const glm::quat rot = fromAngles(ent->v.angles, brushModel(ent));
    Frame           to{target, rot};
    const Frame     from{geom::vec(ent->v.origin), rot};
    const bool      byBody = bodyClear(ent, player, from, to);
    if (const auto it = holds.find(NUM_FOR_EDICT(ent)); it != holds.end())
    {
        it->second.watch.byBody = byBody;
    }
    return to.pos;
}

bool pulledOff(edict_t* ent, edict_t* player, const glm::vec3& wanted, const glm::vec3& at)
{
    constexpr float bodyReach = 32.f; // units
    if (glm::distance(wanted, at) <= bodyReach)
    {
        return false;
    }
    glm::vec3 lo, hi;
    if (!drawnBox(ent, lo, hi))
    {
        return true;
    }
    const auto&     f    = progs::fields();
    const glm::quat back = glm::inverse(fromAngles(ent->v.angles, brushModel(ent)));
    for (int h = 0; h < 2; h++)
    {
        if ((h == 0 ? f.offhand_held : f.mainhand_held) < 0 ||
            progs::fieldInt(player, h == 0 ? f.offhand_held : f.mainhand_held) != EDICT_TO_PROG(ent))
        {
            continue;
        }
        const glm::vec3 local = back * (grip::fistPoint(player, h) - at);
        if (glm::distance(local, glm::clamp(local, lo, hi)) <= bodyReach)
        {
            return false;
        }
    }
    return true;
}

DragLoad dragLoad(edict_t* player)
{
    DragLoad d;
    if (!player || static_cast<int>(player->v.movetype) != MOVETYPE_WALK || player->v.health <= 0.f)
    {
        return d;
    }
    const int self = NUM_FOR_EDICT(player);
    int       nums[2]{0, 0};
    for (int h = 0; h < 2; h++)
    {
        box3d::RagdollHold  hold;
        box3d::PropDragHold prop;
        bool                isProp = false;
        if (box3d::ragdollHold(self, h, hold))
        {
            nums[h] = hold.num;
        }
        else if (box3d::propDragHold(self, h, prop))
        {
            nums[h] = prop.num;
            isProp  = true;
        }
        if (nums[h] <= 0 || nums[h] >= qcvm->num_edicts || (h && nums[h] == nums[0]))
        {
            continue; // (both hands on one body or prop: it counts once, half each)
        }
        edict_t* const body = EDICT_NUM(nums[h]);
        if (body->free)
        {
            continue;
        }
        // Guard against a stale hold after a ragdoll came off without the player pressing release: his QC hand must
        // still hold it. Only a ragdoll's own hold: a tug, a living enemy held (foegrab) and a prop dragged on a flat
        // screen keep the hand busy, never in its held field (VR_Hand_Busy).
        if (hold.num == nums[h] && !hold.tug)
        {
            const int heldOfs = progs::handFields(h).held;
            if (heldOfs >= 0 && progs::fieldInt(player, heldOfs) != EDICT_TO_PROG(body))
            {
                nums[h] = 0; // (the other hand's hold of it still counts)
                continue;
            }
        }
        float kg = 0.f;
        if (isProp)
        {
            kg = box3d::propMass(body);
        }
        else
        {
            const float rag = box3d::ragdollBodyMass(nums[h]);
            kg              = rag > 0.f ? rag : foegrab::monsterMass(player, body);
        }
        d.bodies++;
        d.mass += kg;
        d.cut += za::max(vr_carry_drag.value, 0.f) * kg / dragGruntKg;
    }
    d.cut = za::clamp(d.cut, 0.f, za::clamp(vr_carry_drag_max.value, 0.f, 0.95f));
    return d;
}

float moveScale(edict_t* player)
{
    if (!player || static_cast<int>(player->v.movetype) != MOVETYPE_WALK || player->v.health <= 0.f)
    {
        return 1.f;
    }
    const auto& f = progs::fields();
    const int   nums[2]{f.offhand_held >= 0 ? progs::fieldInt(player, f.offhand_held) : 0,
                        f.mainhand_held >= 0 ? progs::fieldInt(player, f.mainhand_held) : 0};
    float       mass = 0.f, size = 0.f;
    for (int h = 0; h < 2; h++)
    {
        if (nums[h] <= 0 || (h && nums[h] == nums[0]))
        {
            continue;
        }
        edict_t* ent = PROG_TO_EDICT(nums[h]);
        if (!solidCarry(ent))
        {
            continue;
        }
        // If a heavy prop detached from the player (carry_player cleared or left far behind without an active drag),
        // don't keep applying carry/flat drag slowdown.
        if (f.carry_player >= 0 && progs::fieldInt(ent, f.carry_player) != EDICT_TO_PROG(player))
        {
            continue;
        }
        mass += box3d::propMass(ent);
        glm::vec3 lo, hi;
        const int index = static_cast<int>(ent->v.modelindex);
        if (index > 0 && index < MAX_MODELS && sv.models[index])
        {
            held::modelBox(sv.models[index],
                           progs::fieldVec(ent, f.model_scale),
                           progs::fieldVec(ent, f.model_scale_origin),
                           progs::fieldVec(ent, f.model_offset),
                           lo,
                           hi);
            const glm::vec3 extent = hi - lo;
            size += za::max(extent.x, za::max(extent.y, extent.z)) / units::metresToUnits();
        }
    }
    return loadScale(mass, size);
}

void loadTest_f()
{
    const glm::vec3 lo{-20.f}, hi{20.f}, bodyLo{-5.f, -5.f, -24.f}, bodyHi{5.f, 5.f, 32.f};
    Frame           front{glm::vec3{0.f, 50.f, 24.f}}, across{glm::vec3{0.f, -50.f, 24.f}};
    const bool      stopped = constrain(lo, hi, front, across, bodyLo, bodyHi);
    Frame           overlapped{glm::vec3{0.f, 15.f, 24.f}}, freed = overlapped;
    constrain(lo, hi, overlapped, freed, bodyLo, bodyHi);
    Frame      overhead{glm::vec3{0.f, -50.f, 70.f}}, above{glm::vec3{0.f, 50.f, 70.f}};
    const bool blockedAbove = constrain(lo, hi, overhead, above, bodyLo, bodyHi);
    Frame      rotated{glm::vec3{50.f, 50.f, 24.f}, glm::angleAxis(glm::radians(45.f), glm::vec3{0.f, 0.f, 1.f})};
    Frame      diagonal{glm::vec3{-5000.f, -5000.f, 24.f}, rotated.rot};
    const bool stoppedDiagonal = constrain(lo, hi, rotated, diagonal, bodyLo, bodyHi);
    const bool ok = stopped && across.pos.y >= 24.99f && freed.pos.y >= 24.99f && !blockedAbove && stoppedDiagonal &&
                    diagonal.pos.x > 0.f && diagonal.pos.y > 0.f &&
                    glm::length(separation(lo, hi, diagonal, bodyLo, bodyHi)) < 1e-4f;
    Con_Printf("carryloadtest: torso %s cross %.3f overlap %.3f overhead %s; scales empty %.3f 5kg %.3f 65kg/1.5m %.3f 160kg %.3f bulk2m %.3f\n",
               ok ? "PASS" : "FAIL",
               across.pos.y,
               freed.pos.y,
               blockedAbove ? "blocked" : "clear",
               loadScale(0.f, 0.f),
               loadScale(5.f, 0.5f),
               loadScale(65.f, 1.5f),
               loadScale(160.f, 1.f),
               loadScale(5.f, 2.f));
    if (edict_t* player = progs::placementPlayer(Cmd_LocalSeat()))
    {
        progs::ServerVm serverVm;
        Con_Printf("carryloadtest: current speed scale %.3f, horizontal speed %.3f\n",
                   moveScale(player),
                   glm::length(glm::vec2{player->v.velocity[0], player->v.velocity[1]}));
        const auto&     f        = progs::fields();
        int             count    = 0;
        float           physical = 0.f, drawn = 0.f;
        const int       refs[2]{f.offhand_held >= 0 ? progs::fieldInt(player, f.offhand_held) : 0,
                                f.mainhand_held >= 0 ? progs::fieldInt(player, f.mainhand_held) : 0};
        const float     radius = za::max(vr_box3d_player_radius.value, 1.f) * 0.01f * units::metresToUnits();
        const glm::vec3 origin{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
        const glm::vec3 bodyLo = origin + glm::vec3{-radius, -radius, player->v.mins[2]};
        const glm::vec3 bodyHi = origin + glm::vec3{radius, radius, player->v.maxs[2]};
        for (int h = 0; h < 2; h++)
        {
            if (refs[h] <= 0 || (h && refs[h] == refs[0]))
            {
                continue;
            }
            edict_t* ent = PROG_TO_EDICT(refs[h]);
            if (!solidCarry(ent))
            {
                continue;
            }
            count++;
            glm::vec3 boxLo, boxHi;
            const int index = static_cast<int>(ent->v.modelindex), num = NUM_FOR_EDICT(ent);
            if (index <= 0 || index >= MAX_MODELS || !sv.models[index])
            {
                continue;
            }
            held::modelBox(sv.models[index],
                           progs::fieldVec(ent, f.model_scale),
                           progs::fieldVec(ent, f.model_scale_origin),
                           progs::fieldVec(ent, f.model_offset),
                           boxLo,
                           boxHi);
            const Frame object{geom::vec(ent->v.origin), fromAngles(ent->v.angles, brushModel(ent))};
            physical = za::max(physical, glm::length(separation(boxLo, boxHi, object, bodyLo, bodyHi)));
            vec3_t pos, angles;
            if (seatobs::drawnPose(Cmd_LocalSeat(), num, sv.models[index], pos, angles))
            {
                const Frame local{geom::vec(pos), fromAngles(angles, brushModel(ent))};
                drawn = za::max(drawn, glm::length(separation(boxLo, boxHi, local, bodyLo, bodyHi)));
            }
        }
        float bothScale = moveScale(player);
        if (f.offhand_held >= 0 && refs[1])
        {
            progs::fieldInt(player, f.offhand_held) = refs[1];
            bothScale                               = moveScale(player);
            progs::fieldInt(player, f.offhand_held) = refs[0];
        }
        Con_Printf("carryloadtest: %d solid props, torso overlap physical %.4f drawn %.4f units, same prop in both hands scale %.3f\n",
                   count,
                   physical,
                   drawn,
                   bothScale);
    }
}

// vr_carry2h_grip_test start | sample | check <label> <most cm> <least frames> | end (Misc/quakevr/crate_grip_test.sh):
// "sample" starts measuring, every server frame of what is held in both hands, how far each hand (from its reach) is off
// its grip; "check" says so and fails past <most cm>, or on fewer frames than asked. "end" prints
// "vr_carry2h_grip_test: N passed, M failed".
void gripTest_f()
{
    constexpr const char* name = "vr_carry2h_grip_test";
    const char*           step = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!ZA_STRCMP(step, "start"))
    {
        gripTally.reset();
        gripSample = GripSample{};
    }
    else if (!ZA_STRCMP(step, "hand") && Cmd_Argc() > 5)
    {
        // hand <main|off> <x> <y> <z>: that hand put at a point in the frame of the crate nearest the main hand.
        edict_t* const player = sv.active ? progs::placementPlayer(Cmd_LocalSeat()) : nullptr;
        if (!player)
        {
            return;
        }
        const progs::ServerVm vm;
        const glm::vec3       from  = foldedHand(player, 1).pos;
        edict_t*              crate = nullptr;
        float                 best  = 1e9f;
        for (int i = 1; i < qcvm->num_edicts; i++)
        {
            edict_t*    e = EDICT_NUM(i);
            const float d = e->free || !entclass::is(e, entclass::Kind::VrCrate)
                                ? 1e9f
                                : glm::distance(geom::vec(e->v.origin), from);
            if (d < best)
            {
                best  = d;
                crate = e;
            }
        }
        if (!crate)
        {
            gripTally.check(false, name, "no crate");
            return;
        }
        const Frame     object{geom::vec(crate->v.origin), fromAngles(crate->v.angles, false)};
        const glm::vec3 local{Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4)), Q_atof(Cmd_Argv(5))};
        const glm::vec3 at   = object.pos + object.rot * local;
        const glm::vec3 main = glm::inverse(object.rot) * (from - object.pos);
        Con_Printf("%s: main hand at %.1f %.1f %.1f in the crate (half %.1f %.1f %.1f)\n",
                   name,
                   static_cast<double>(main.x),
                   static_cast<double>(main.y),
                   static_cast<double>(main.z),
                   static_cast<double>(crate->v.maxs[0]),
                   static_cast<double>(crate->v.maxs[1]),
                   static_cast<double>(crate->v.maxs[2]));
        Cbuf_InsertText(va("vr_mock_hand_to %s %f %f %f\n",
                           Cmd_Argv(2),
                           static_cast<double>(at.x),
                           static_cast<double>(at.y),
                           static_cast<double>(at.z)));
    }
    else if (!ZA_STRCMP(step, "sample"))
    {
        gripSample    = GripSample{};
        gripSample.on = true;
    }
    else if (!ZA_STRCMP(step, "check") && Cmd_Argc() > 4)
    {
        const float m2u = units::metresToUnits();
        const float cm[3]{gripSample.most[0] / m2u * 100.f, gripSample.most[1] / m2u * 100.f, gripSample.moved / m2u * 100.f};
        float span = 0.f;
        for (const auto& kv : holds)
        {
            span = kv.second.pose.span;
        }
        const float limit  = Q_atof(Cmd_Argv(3));
        const int   frames = Q_atoi(Cmd_Argv(4));
        Con_Printf("%s: %s: grips %.1f cm apart, off hand %.2f cm, main hand %.2f cm off its grip, prop moved %.2f cm, turned %.2f deg (the hands moved %.2f cm), %d frames\n",
                   name,
                   Cmd_Argv(2),
                   static_cast<double>(span / m2u * 100.f),
                   static_cast<double>(cm[0]),
                   static_cast<double>(cm[1]),
                   static_cast<double>(cm[2]),
                   static_cast<double>(gripSample.turned),
                   static_cast<double>(gripSample.handsMoved / m2u * 100.f),
                   gripSample.frames);
        gripTally.check(gripSample.frames >= frames,
                        name,
                        va("%s: %d frames, want %d", Cmd_Argv(2), gripSample.frames, frames));
        gripTally.check(cm[0] <= limit && cm[1] <= limit,
                        name,
                        va("%s: a hand off its grip past %.1f cm", Cmd_Argv(2), static_cast<double>(limit)));
        gripSample.on = false;
    }
    else if (!ZA_STRCMP(step, "end"))
    {
        gripTally.verdict(name);
    }
}

// vr_carry_drag_test start | held | none | end: "held" a hand holds one grunt's
// body (living or dead): one body of a grunt's mass (60..100 kg), the walk cut by Drag
// Slowdown times its mass over 80 kg and VR_CarryMoveScale that much under the props' load; "none": nothing held, no
// cut. "end" prints "vr_carry_drag_test: N passed, M failed".
void dragTest_f()
{
    constexpr const char* name  = "vr_carry_drag_test";
    const char*           step  = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    const char*           label = Cmd_Argc() > 2 ? Cmd_Argv(2) : step;
    if (!ZA_STRCMP(step, "start"))
    {
        dragTally.reset();
        return;
    }
    if (!ZA_STRCMP(step, "end"))
    {
        dragTally.verdict(name);
        return;
    }
    edict_t* const player = sv.active ? progs::placementPlayer(Cmd_LocalSeat()) : nullptr;
    if (!player)
    {
        dragTally.check(false, name, "no player");
        return;
    }
    const progs::ServerVm vm;
    const DragLoad        d    = dragLoad(player);
    const float           load = moveScale(player), scale = VR_CarryMoveScale(player);
    Con_Printf("%s: %s: %d bodies, %.1f kg, cut %.3f, move scale %.3f (props' %.3f)\n",
               name,
               label,
               d.bodies,
               d.mass,
               d.cut,
               scale,
               load);
    if (!ZA_STRCMP(step, "held"))
    {
        const float want = za::clamp(vr_carry_drag.value * d.mass / dragGruntKg, 0.f, vr_carry_drag_max.value);
        dragTally.check(d.bodies == 1 && d.mass >= 60.f && d.mass <= 100.f,
                        name,
                        va("%s: one grunt's body (%.1f kg)", label, d.mass));
        dragTally.check(za::abs(d.cut - want) < 0.005f && d.cut > 0.15f && d.cut < 0.35f,
                        name,
                        va("%s: cut by its mass (%.3f, want %.3f)", label, d.cut, want));
        dragTally.check(za::abs(scale - load * (1.f - d.cut)) < 0.005f,
                        name,
                        va("%s: the walk slowed by it (%.3f)", label, scale));
        return;
    }
    dragTally.check(d.bodies == 0 && d.cut == 0.f && scale == load, name, va("%s: nothing held, not slowed", label));
}

bool reachesSkewered(int seatIndex, int hand)
{
    const int      on     = progs::fields().vr_skewer_p;
    const int      grip   = progs::fields().vr_skewer_grip;
    edict_t* const player = progs::loopbackPlayer(seatIndex);
    if (on < 0 || !player)
    {
        return false;
    }
    const progs::ServerVm vm;
    const int             mine = EDICT_TO_PROG(player);
    for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
    {
        edict_t* const e = EDICT_NUM(i);
        if (!e->free && progs::fieldInt(e, on) == mine &&
            (progs::fieldFloatOr(e, grip, 0.f) == static_cast<float>(hand + 1) || reaches(e, player, hand)))
        {
            return true;
        }
    }
    return false;
}

bool reaches(edict_t* ent, edict_t* player, int hand)
{
    // What the other hand holds: a little farther than a thing lying about (vr_carry_two_hands_reach), so that the hand
    // that let go of it grips it again where it is (it was fitted to the fist's drawn shape, about 1 cm off the fist's
    // test). Not what no hand has held (a gib on a blade): that is taken as what lies about is, by a fist that touches
    // it; the hand is laid on it from there (held::surfaceFit), the more visibly the farther off it took hold.
    const bool  carried = grip::serverHand(NUM_FOR_EDICT(ent)) >= 0;
    const float reach = carried ? za::fmax(vr_carry_two_hands_reach.value, 0.f) * 0.01f * units::metresToUnits() : 0.f;
    if (hand < 0 || hand > 1)
        return false;
    if (held::grabTouch(ent, player, hand, reach))
    {
        glm::vec3 out;
        return secondGrip(ent, player, hand, foldedHand(player, hand), out);
    }
    // Or it is within that reach of where it held the thing when it let go of it (LetGo).
    const auto it = letGo.find(NUM_FOR_EDICT(ent));
    if (it == letGo.end() || !it->second.valid[hand])
    {
        return false;
    }
    const Frame object{geom::vec(ent->v.origin), fromAngles(ent->v.angles, brushModel(ent))};
    const float off = glm::distance(foldedHand(player, hand).pos, object.pos + object.rot * it->second.grip[hand]);
    if (vr_debug_carry.value >= 2.f)
    {
        Con_Printf("carry2h: %s hand %.2f cm from where it let go of it (reach %.2f cm)\n",
                   hand == 0 ? "off" : "main",
                   off / units::metresToUnits() * 100.f,
                   reach / units::metresToUnits() * 100.f);
    }
    glm::vec3 out;
    // (the hand still where it let go of it: the thing went from it, not the hand)
    return off <= reach + it->second.moved && secondGrip(ent, player, hand, foldedHand(player, hand), out);
}

int detached(edict_t* ent, edict_t* player)
{
    using namespace progs;
    const FieldOffsets& f   = fields();
    const int           num = NUM_FOR_EDICT(ent);
    const auto          it  = holds.find(num);
    if (it == holds.end() || f.handpos < 0 || f.handrot < 0 || f.offhandpos < 0 || f.offhandrot < 0)
    {
        return 0;
    }
    const float     m2u   = units::metresToUnits();
    const float     drift = za::fmax(vr_carry_two_hands_drift.value, 0.f) * 0.01f * m2u;
    const float     most  = drift + za::fmax(vr_carry_two_hands_detach.value, 0.f) * 0.01f * m2u;
    const bool      brush = brushModel(ent);
    const glm::vec3 body{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    Watch&          w = it->second.watch;
    // Stopped by the level (clear) or the player's body a moment ago: the hands pushing it into a wall pass into it and
    // the wall, as far again as wallSlack, before they let go.
    const float limit = w.byBody || qcvm->time - w.blocked < wallTime ? most + wallSlack * m2u : most;
    // (Moved with the body since it was placed: see Watch.)
    const glm::vec3 carried = w.placed ? body - w.placedBody : glm::vec3{0.f};
    const Frame     object{geom::vec(ent->v.origin) + carried, fromAngles(ent->v.angles, brush)};
    glm::vec3       hand[2];
    bool            left[2];
    float           moved[2];
    for (int h = 0; h < 2; h++)
    {
        hand[h]            = reached(it->second.pose, foldedHand(player, h), h).pos; // (where it holds it from)
        const Hold& pose   = it->second.pose;
        glm::vec3   gripAt = onGrip(pose, object, h).pos;
        glm::quat   rot;
        glm::vec3   pos;
        if (pose.lead >= 0 && h != pose.lead && box3d::limbPartPose(ent, pose.part, rot, pos))
        {
            gripAt = object.pos + object.rot * (rot * pose.partGrip + pos); // (its part, where that hangs now)
        }
        const float distance = glm::distance(hand[h], gripAt);
        // Where the hand was (from the body: walking doesn't count) when it was last on its grip.
        if (distance <= drift || !w.valid[h])
        {
            w.onGrip[h] = hand[h] - body;
            w.valid[h]  = true;
        }
        moved[h] = glm::distance(hand[h] - body, w.onGrip[h]);
        // (A hand in it, or no further off it than it may be off its grip, is pushing it into a wall that stops it
        // (clear), or along it: not pulled off.)
        left[h] = distance > limit && !held::grabTouch(ent, player, h, detachTouch * m2u) &&
                  !inside(ent, object, hand[h], limit);
        if (vr_debug_carry.value >= 2.f)
        {
            Con_Printf("carry2h: %s hand %.1f cm from its grip (most %.1f), moved %.1f cm since on it%s\n",
                       h == 0 ? "off" : "main",
                       distance / m2u * 100.f,
                       most / m2u * 100.f,
                       moved[h] / m2u * 100.f,
                       left[h]           ? ", pulled off"
                       : distance > most ? ", still touching it"
                                         : "");
            if (left[h])
            {
                const glm::vec3 local = glm::inverse(object.rot) * (hand[h] - object.pos);
                Con_Printf("carry2h: that hand at %.1f %.1f %.1f in it\n", local.x, local.y, local.z);
            }
        }
    }
    // Both off it: pulled apart together, or one pulled away from the other held still (the prop, centred between them,
    // leaves both grips alike)? The one that moved much less keeps it.
    if (left[0] && left[1])
    {
        const float still = keepMoved * m2u;
        for (int h = 0; h < 2; h++)
        {
            if (moved[h] > 2.f * moved[1 - h] + still)
            {
                left[1 - h] = false;
            }
        }
    }
    const int off = (left[0] ? 1 : 0) | (left[1] ? 2 : 0);
    if (off == 1 || off == 2)
    {
        keep(ent, player, off == 1 ? 1 : 0);
    }
    else if (off)
    {
        holds.erase(num);
    }
    return off;
}

void keep(edict_t* ent, edict_t* player, int hand)
{
    using namespace progs;
    const FieldOffsets& f   = fields();
    const int           num = NUM_FOR_EDICT(ent);
    const auto          it  = holds.find(num);
    const int           pos = hand == 0 ? f.offhandpos : f.handpos;
    if (it != holds.end() && pos >= 0 && (hand == 0 || hand == 1))
    {
        // The other hand let go of it: where it held it, for gripping it again there (LetGo, reaches).
        LetGo& g          = letGo[num];
        g.grip[1 - hand]  = it->second.pose.grip[1 - hand];
        g.valid[1 - hand] = true;
        g.valid[hand]     = false;
        // Moved onto its grip in that hand (else it would stay as far off it as the hand was off its grip: up to the
        // drift, and the drift plus the detach pulled off). Refit procedural grips here. The client takes it there (vr_held.cpp).
        const auto      angles = fieldVec(player, progs::handFields(hand).rot);
        const glm::mat3 axes   = held::axesFromAngles(&angles[0], true);
        auto            object = held::axesFromAngles(ent->v.angles, brushModel(ent));
        const Hold&     pose   = it->second.pose;
        const auto      wrist  = glm::mat3_cast(glm::inverse(pose.wrist[hand]));
        // This machine's own player: it stays where it is and comes onto the hand as that moves, the drawn hand with it.
        const bool  stays = progs::loopbackSeat(player) >= 0 && !hull::isFlat(player);
        const float drift = za::fmax(vr_carry_two_hands_drift.value, 0.f) * 0.01f * units::metresToUnits();
        auto        rot   = wrist * glm::transpose(axes) * object;
        if (stays && drift > 0.f)
        {
            // As it lies in the hand as both had it drawn: laid by the controller's turn instead, the palm that lay
            // flat on it swung off it as the other hand let go (ROUND30 "handhold").
            const glm::quat now = glm::quat_cast(object);
            const glm::quat on  = glm::normalize(now * glm::inverse(pose.inHand[hand]) * pose.wrist[hand]);
            rot                 = glm::mat3_cast(glm::inverse(drawnTurn(on, glm::quat_cast(axes))) * now);
        }
        grip::Place p{-(rot * pose.grip[hand]), rot};
        const bool  part   = pose.lead >= 0 && hand != pose.lead;
        glm::vec3   gripAt = pose.grip[hand];
        if (part)
        {
            // A jointed limb: this hand's part is the entity now (the other's was), as it lies on the drawn wrist.
            const int was = static_cast<int>(ent->v.frame);
            box3d::limbRoot(ent, pose.part);
            glm::quat r;
            glm::vec3 at;
            if (box3d::limbPartPose(ent, was, r, at))
            {
                g.grip[1 - hand] = r * g.grip[1 - hand] + at;
            }
            rot = glm::mat3_cast(glm::inverse(pose.partTurn));
            p   = {-(rot * pose.partGrip), rot};
            // (and from here on what stays where it is: that part, held at its own grip)
            object = held::axesFromAngles(ent->v.angles, brushModel(ent));
            gripAt = pose.partGrip;
        }
        glm::vec3  to    = fieldVec(player, pos) + axes * p.pos;
        const bool refit = grip::handOff(num, player, hand, p, part ? rot : wrist * glm::mat3_cast(pose.inHand[hand]));
        if (vr_debug_carry.value)
        {
            const auto degrees = [](const glm::mat3& turn)
            { return glm::degrees(2.f * za::acos(za::min(za::fabs(glm::quat_cast(turn).w), 1.f))); };
            Con_Printf("carry2h: %d kept by the %s hand, its wrist %.0f degrees off its controller, %.0f off its grip%s%s\n",
                       num,
                       hand ? "main" : "off",
                       degrees(glm::transpose(axes) * object * glm::transpose(rot)),
                       degrees(rot * glm::transpose(wrist * glm::mat3_cast(pose.inHand[hand]))),
                       refit ? ", fitted again" : "",
                       it->second.watch.byBody ? ", held off by the body" : "");
        }
        if (stays)
        {
            // (no further off its grip than the hands are drawn on it: held off both by a wall or the body, it goes to it)
            const glm::mat3 back   = glm::transpose(axes);
            const glm::vec3 grip   = back * (geom::vec(ent->v.origin) - fieldVec(player, pos)) + back * object * gripAt;
            const glm::vec3 off    = grip - pose.reach[hand];
            const float     far    = za::max(0.f, glm::length(off) - drift);
            const glm::vec3 nearer = far > 0.f ? axes * (glm::normalize(off) * -far) : glm::vec3{0.f};
            to                     = geom::vec(ent->v.origin) + nearer;
            grip::slacken(num, player, {back * (to - fieldVec(player, pos)), back * object}, p);
            if (it->second.watch.byBody)
            {
                to = geom::vec(ent->v.origin); // (the body holds it there: not into it)
            }
        }
        else if (part || refit || it->second.pose.wrist[hand].w < 0.99999f)
        {
            held::anglesFromAxes(axes * p.rot, ent->v.angles, brushModel(ent));
            to = fieldVec(player, pos) + axes * p.pos;
        }
        g.moved = glm::distance(to, geom::vec(ent->v.origin));
        for (int i = 0; i < 3; i++)
        {
            ent->v.origin[i] = to[i];
        }
        SV_LinkEdict(ent, false);
    }
    holds.erase(num);
}

bool serverHold(int num, Hold& out)
{
    const auto it = holds.find(num);
    if (it == holds.end())
    {
        return false;
    }
    out = it->second.pose;
    return true;
}

void resetServer()
{
    holds.clear();
    letGo.clear();
}

void forgetEntity(int num)
{
    holds.erase(num);
    letGo.erase(num);
}

} // namespace qvr::carry2h

extern "C" float VR_CarryMoveScale(edict_t* player)
{
    const qvr::carry2h::DragLoad drag  = qvr::carry2h::dragLoad(player);
    const float                  speed = qvr::carry2h::moveScale(player) * (1.f - drag.cut);
    if (!player || !qvr::hull::isFlat(player))
        return speed;
    // Keyboard movement goes straight to full speed. Give heavy drags and loads time to follow the grab.
    const float extra = za::clamp(qvr::vr_flat_drag_slowdown.value, 0.f, 0.90f);
    if (extra <= 0.f)
        return speed;
    if (drag.bodies > 0)
    {
        // Two springs can keep a live foe with the player at a quicker
        // pace. Keep its mass penalty and halve the extra keyboard brake.
        const int  off  = qvr::foegrab::heldBy(player, 0);
        const bool pair = off && off == qvr::foegrab::heldBy(player, 1);
        return speed * (1.f - (pair ? 0.5f : 1.f) * extra);
    }
    if (speed >= 0.75f)
        return speed;
    return speed * (1.f - extra * za::clamp((0.75f - speed) / 0.45f, 0.f, 1.f));
}
