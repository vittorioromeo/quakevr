// Flat hand placement and motion. No seat, renderer or server VM access.
#include "vr_flat_motion.hpp"
#include "vr_hand_angles.hpp"
#include "vr_hand.hpp"
#include "vr_geom.hpp"
#include "vr_weapons.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include <glm/geometric.hpp>
#include <glm/mat3x3.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/trigonometric.hpp>
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::flatplay
{
const SwingSet           weaponSwing{vr_flat_swing_wind,
                                     vr_flat_swing_top,
                                     vr_flat_swing_strike,
                                     vr_flat_swing_dwell,
                                     vr_flat_swing_back,
                                     vr_flat_swing_raise_up,
                                     vr_flat_swing_raise_fwd,
                                     vr_flat_swing_raise_out,
                                     vr_flat_swing_raise_pitch,
                                     vr_flat_swing_raise_yaw,
                                     vr_flat_swing_raise_roll,
                                     vr_flat_swing_end_pitch,
                                     vr_flat_swing_end_down,
                                     vr_flat_swing_end_fwd,
                                     vr_flat_swing_end_out,
                                     vr_flat_swing_end_yaw,
                                     vr_flat_swing_end_roll};
[[nodiscard]] SwingTimes swingTimes(const SwingSet& set, float extraTop)
{
    return {za::clamp(set.wind.value, 0.05f, 1.f),
            za::clamp(set.top.value, 0.f, 0.5f) + extraTop,
            za::clamp(set.strike.value, 0.05f, 0.5f),
            za::clamp(set.dwell.value, 0.f, 0.5f),
            za::clamp(set.back.value, 0.05f, 1.f)};
}

[[nodiscard]] float motionSlide(double t, double start, float len)
{
    if (t <= start)
    {
        return 0.f;
    }
    const float u = za::clamp(static_cast<float>((t - start) / len), 0.f, 1.f);
    return u * u * (3.f - 2.f * u);
}

float poseNum(const Tunable& c)
{
    return za::clamp(c.value, -30.f, 30.f);
}

float ease(float k, float dt)
{
    return dt > 0.f ? 1.f - za::exp(-k * dt) : 1.f;
}

[[nodiscard]] static float proneAt(const Tunable& level, const Tunable& down, const Tunable& up, float pitch)
{
    const float l = poseNum(level);
    const float w = geom::smooth01(za::clamp(glm::abs(pitch) / lookMost, 0.f, 1.f));
    return l + (poseNum(pitch >= 0.f ? down : up) - l) * w;
}
[[nodiscard]] glm::vec3 dualProneMove(int h)
{
    return h == HAND_OFF
               ? glm::vec3{poseNum(vr_flat_dual_prone_off_fwd),
                           poseNum(vr_flat_dual_prone_off_out),
                           poseNum(vr_flat_dual_prone_off_up)}
               : glm::vec3{poseNum(vr_flat_dual_prone_main_fwd),
                           poseNum(vr_flat_dual_prone_main_out),
                           poseNum(vr_flat_dual_prone_main_up)};
}

[[nodiscard]] float gunOutAt(float pitch, float crouched, float prone)
{
    const float level = poseNum(vr_flat_gun_out) + (poseNum(vr_flat_gun_out_crouch) - poseNum(vr_flat_gun_out)) * crouched;
    const float end     = poseNum(pitch >= 0.f ? vr_flat_gun_out_down : vr_flat_gun_out_up);
    const float w       = geom::smooth01(za::clamp(glm::abs(pitch) / lookMost, 0.f, 1.f));
    const float upright = level + (end - level) * w;
    // (Lying down, its own: vr_flat_gun_out_prone, going to _prone_down / _prone_up the same way, by how far down he is.)
    return upright +
           (proneAt(vr_flat_gun_out_prone, vr_flat_gun_out_prone_down, vr_flat_gun_out_prone_up, pitch) - upright) * prone;
}

glm::vec3 gunBase(float pitch, float deep, float prone)
{
    const float aheadUp = poseNum(vr_flat_gun_ahead) + (poseNum(vr_flat_gun_ahead_crouch) - poseNum(vr_flat_gun_ahead)) * deep;
    const float belowUp = poseNum(vr_flat_gun_down) + (poseNum(vr_flat_gun_down_crouch) - poseNum(vr_flat_gun_down)) * deep;
    // (Lying down, Gun Forward / Down Prone take over by how far down he is, each going to its own looking straight
    // down or up: vr_flat_gun_ahead_prone(_down, _up), vr_flat_gun_down_prone(_down, _up).)
    const float ahead = aheadUp +
                        (proneAt(vr_flat_gun_ahead_prone, vr_flat_gun_ahead_prone_down, vr_flat_gun_ahead_prone_up, pitch) -
                         aheadUp) *
                            prone;
    const float below = belowUp +
                        (proneAt(vr_flat_gun_down_prone, vr_flat_gun_down_prone_down, vr_flat_gun_down_prone_up, pitch) -
                         belowUp) *
                            prone;
    return {ahead, gunOutAt(pitch, deep, prone), below};
}

glm::vec3 emptyOffset(float side, float reach, bool otherHolds, float letGo)
{
    const glm::vec3 empty{poseNum(vr_flat_empty_fwd) * reach,
                          side * poseNum(vr_flat_empty_out) * reach,
                          -poseNum(vr_flat_empty_down) * reach};
    if (otherHolds)
    {
        // (At a wall the free hand lets go of the other's gun, to an empty hand's place: flatsight::wallLetGo.)
        const glm::vec3 support{poseNum(vr_flat_support_fwd) * reach,
                                side * poseNum(vr_flat_support_out) * reach,
                                -poseNum(vr_flat_support_down) * reach};
        return support + (empty - support) * letGo;
    }
    return empty;
}

glm::vec3 HandFrame::swing(const Swing& action, const glm::vec3& rest, const glm::vec3& at, glm::vec3& turn) const
{
    const auto& [set, w, t, follow, lunge, twoFist, chop] = action;
    const float side                                      = h == HAND_OFF ? -1.f : 1.f;
    const auto  inReach                                   = [this](const glm::vec3& p, float most)
    {
        const glm::vec3 d   = p - root;
        const float     len = glm::length(d);
        return len > most && len > 0.001f ? root + d * (most / len) : p;
    };
    const auto offset = [](const Tunable& t) { return za::clamp(t.value, -24.f, 24.f); };
    const auto angle  = [](const Tunable& t, float most) { return za::clamp(t.value, -most, most); };
    // (Both fists at once, vr_flat_overhand_both: each its own side's mirror, moved by vr_flat_overhand_2h_raise_out
    // and _end_out so they rise together and land side by side, not in one another.)
    const float raiseOut = offset(set.raiseOut) +
                           (twoFist ? za::clamp(vr_flat_overhand_2h_raise_out.value, -12.f, 12.f) : 0.f);
    const float endOut = offset(set.endOut) + (twoFist ? za::clamp(vr_flat_overhand_2h_end_out.value, -12.f, 12.f) : 0.f);
    // (ropes3) Hanging on a rope, at that rope: a side chop across it (ropeSwingAim), its own top and end.
    // (bayonet4: leaning on past the arm's reach to what the crosshair is on, only as far as the aim point itself went
    // past it: meleeAimPoint's lean, swingLunge; a nearer blow ends within the arm as before. bayonet5: the whole swing
    // goes with the lean, its top and its arc round a shoulder moved that far towards it, eased in over the wind-up,
    // so the blade comes down onto him as a swing within reach does; only its end stretched out, the blade came down
    // short of his body 16 units past his box, and struck nothing.)
    const float lean   = chop ? 0.f : za::clamp(glm::length(at - root) - span, 0.f, lunge);
    glm::vec3   toward = at - root;
    toward -= up * glm::dot(toward, up);
    const glm::vec3 shift = glm::length(toward) > 0.001f ? toward * (lean / glm::length(toward)) : glm::vec3{0.f};
    const glm::vec3 pivot = root + shift;
    const glm::vec3 top   = shift + inReach(chop ? chop->top
                                                 : eye + up * offset(set.raiseUp) + fwd * offset(set.raiseFwd) +
                                                       right * (side * raiseOut),
                                            span * 0.98f);
    const glm::vec3 toAim = chop ? chop->end - root
                                 : at - up * offset(set.endDown) + fwd * offset(set.endFwd) + right * (side * endOut) - pivot;
    const float     aimLen = glm::length(toAim);
    const glm::vec3 end    = pivot + (aimLen > 0.001f ? toAim / aimLen : fwd) * za::min(span, aimLen);
    const glm::vec3 upTurn{za::clamp(set.raisePitch.value, 0.f, 150.f), angle(set.raiseYaw, 90.f), angle(set.raiseRoll, 90.f)};
    // The strike turns the wrist to vr_flat_swing_end_pitch, whatever the hand holds: that is the blow. A melee
    // weapon's haft stands up the hand, not along the aim as a gun's barrel does, so at that angle its head is still
    // over the hand (seen 2026-11-10); it follows through to vr_flat_swing_end_pitch_melee over the hold after the
    // strike, turned on by _end_yaw_melee and rolled by _end_roll_melee. (Turned that far within the strike itself, the
    // axe missed a knight 24 ahead at every angle past 50: the blow is the strike's, the follow-through only a look.)
    const float     downPitch = za::clamp(set.endPitch.value, -30.f, 90.f);
    const glm::vec3 downTurn{-downPitch, angle(set.endYaw, 90.f), angle(set.endRoll, 90.f)};
    const glm::vec3 followTurn = follow ? glm::vec3{-za::max(downPitch,
                                                             za::clamp(vr_flat_swing_end_pitch_melee.value, -30.f, 150.f)),
                                                    downTurn.y + angle(vr_flat_swing_end_yaw_melee, 90.f),
                                                    downTurn.z + angle(vr_flat_swing_end_roll_melee, 90.f)}
                                        : downTurn;
    double k = t;
    if (k < w.wind)
    {
        const float u = motionSlide(k, 0.0, w.wind);
        turn          = upTurn * u;
        return rest + (top - rest) * u;
    }
    k -= w.wind;
    if (k < w.top)
    {
        turn = upTurn;
        return top;
    }
    k -= w.top;
    if (k < w.strike)
    {
        const float u = motionSlide(k, 0.0, w.strike);
        turn          = upTurn + (downTurn - upTurn) * u;
        // Round the shoulder: the way out of it turned from the top's to the end's, its length eased between.
        // (bayonet5: round the shoulder as moved with the lean, `pivot`)
        const glm::vec3 a = top - pivot, b = end - pivot;
        const float     la = glm::length(a), lb = glm::length(b);
        const float ang = la > 0.001f && lb > 0.001f ? za::acos(za::clamp(glm::dot(a / la, b / lb), -1.f, 1.f)) : 0.f;
        if (ang < 1e-3f || ang > 3.f)
        {
            return top + (end - top) * u;
        }
        const glm::vec3 dir = (a / la * za::sin((1.f - u) * ang) + b / lb * za::sin(u * ang)) / za::sin(ang);
        return pivot + dir * (la + (lb - la) * u);
    }
    k -= w.strike;
    if (k < w.dwell)
    {
        turn = downTurn + (followTurn - downTurn) * motionSlide(k, 0.0, w.dwell);
        return end;
    }
    k -= w.dwell;
    const float u = motionSlide(k, 0.0, w.back);
    turn          = followTurn * (1.f - u);
    return end + (rest - end) * u;
}

[[nodiscard]] glm::vec3 turnedHand(const glm::vec3& rot, const glm::vec3& turn, float side)
{
    if (turn == glm::vec3{0.f})
    {
        return rot;
    }
    glm::vec3 f, r, u;
    hands::angleVectors(rot, f, r, u);
    const float     p = glm::radians(turn.x), y = glm::radians(turn.y * side), z = glm::radians(turn.z * side);
    const glm::vec3 f1 = f * za::cos(p) + u * za::sin(p), u1 = u * za::cos(p) - f * za::sin(p);
    const glm::vec3 f2 = f1 * za::cos(y) + r * za::sin(y), r2 = r * za::cos(y) - f1 * za::sin(y);
    return hands::anglesFromVectors(f2, u1 * za::cos(z) + r2 * za::sin(z));
}

[[nodiscard]] static glm::quat quatOfAngles(const glm::vec3& angles)
{
    glm::vec3 f, r, u;
    hands::angleVectors(angles, f, r, u);
    return glm::quat_cast(glm::mat3{f, -r, u});
}
[[nodiscard]] glm::vec3 blendAngles(const glm::vec3& a, const glm::vec3& b, float k)
{
    if (k <= 0.f)
    {
        return a;
    }
    if (k >= 1.f)
    {
        return b;
    }
    const glm::mat3 m = glm::mat3_cast(glm::slerp(quatOfAngles(a), quatOfAngles(b), k));
    return hands::anglesFromVectors(m[0], m[2]);
}

namespace
{
struct GuardSet
{
    const Tunable &fwd, &up, &out, &pitch, &yaw, &roll;
    float          firstRoll;
};
const GuardSet guardUpright{vr_flat_parry_fwd,
                            vr_flat_parry_up,
                            vr_flat_parry_out,
                            vr_flat_parry_pitch,
                            vr_flat_parry_yaw,
                            vr_flat_parry_roll,
                            -90.f};
const GuardSet guardFlipped{vr_flat_parry_rev_fwd,
                            vr_flat_parry_rev_up,
                            vr_flat_parry_rev_out,
                            vr_flat_parry_rev_pitch,
                            vr_flat_parry_rev_yaw,
                            vr_flat_parry_rev_roll,
                            90.f};

void guardOf(const HandFrame& hand,
             const glm::vec3* pivot,
             const GuardSet&  g,
             const glm::vec3& hold,
             float            yaw,
             glm::vec3&       at,
             glm::vec3&       guard)
{
    const auto& [h, armSpan, root, eye, fwd, right, up] = hand;
    const float side                                    = h == HAND_OFF ? -1.f : 1.f;
    const auto  offset   = [](const Tunable& t) { return za::clamp(t.value, -40.f, 40.f); };
    at                   = eye + fwd * offset(g.fwd) + up * offset(g.up) + right * (side * offset(g.out));
    const glm::vec3 d    = at - root;
    const float     most = za::max(4.f, armSpan) * 0.98f, len = glm::length(d);
    if (len > most)
    {
        at = root + d * (most / len);
    }

    // The line asked for: across, level (the view's yaw alone: a look up or down keeps it level), towards the other side.
    glm::vec3 levelFwd, levelRight, levelUp;
    hands::angleVectors({0.f, yaw, 0.f}, levelFwd, levelRight, levelUp);
    const float     y       = glm::radians(za::clamp(g.yaw.value, -89.f, 89.f));
    const float     p       = glm::radians(za::clamp(g.pitch.value, -89.f, 89.f));
    const glm::vec3 flatWay = -side * levelRight * za::cos(y) + levelFwd * za::sin(y);
    const glm::vec3 way     = flatWay * za::cos(p) + levelUp * za::sin(p);
    guard                   = turnedHand(hold, {0.f, 0.f, g.firstRoll}, side);
    // (A bot's weapon is not drawn here: a melee weapon's head stands up the hand, as a sword's blade and an axe's haft do.)

    if (pivot)
    {
        const auto& tip = *pivot;
        glm::vec3   f, r, u;
        hands::angleVectors(guard, f, r, u);
        const glm::vec3 now  = glm::normalize(f * tip.x + r * tip.y + u * tip.z);
        const float     c    = za::clamp(glm::dot(now, way), -1.f, 1.f);
        const glm::vec3 axis = glm::cross(now, way);
        const glm::quat lay  = glm::length(axis) > 1e-5f ? glm::angleAxis(za::acos(c), glm::normalize(axis))
                                                         : glm::quat{1.f, 0.f, 0.f, 0.f};
        const glm::quat roll = glm::angleAxis(glm::radians(za::clamp(g.roll.value, -180.f, 180.f)) * side, way);
        guard                = hands::anglesFromVectors(roll * (lay * f), roll * (lay * u));
    }
}

} // namespace
void HandFrame::guard(glm::vec3& pos, glm::vec3& rot, float share, float rev, const glm::vec3* tip, float yaw) const
{
    glm::vec3 at{0.f}, angles{0.f};
    if (rev < 1.f)
    {
        guardOf(*this, tip, guardUpright, rot, yaw, at, angles);
    }
    if (rev > 0.f)
    {
        glm::vec3 revAt, revGuard;
        guardOf(*this, tip, guardFlipped, rot, yaw, revAt, revGuard);
        at     = rev >= 1.f ? revAt : glm::mix(at, revAt, rev);
        angles = rev >= 1.f ? revGuard : blendAngles(angles, revGuard, rev);
    }
    pos += (at - pos) * share;
    rot = blendAngles(rot, angles, share);
}

[[nodiscard]] glm::vec3 aimForSlot(const glm::vec3& aim, int h, int slot)
{
    if (slot < 0)
    {
        return aim;
    }
    const glm::vec3 want = hands::forward(aim);
    glm::vec3       rot  = aim;
    for (int i = 0; i < 3; i++)
    {
        glm::vec3 f, r, u;
        hands::angleVectors(weapons::shotAngles(rot, slot, h == HAND_OFF), f, r, u);
        const glm::vec3 axis = glm::cross(f, want);
        const float     ang  = glm::length(axis);
        if (ang < 1e-4f)
        {
            break;
        }
        // The hand turned by what its shot is off. Its own frame: the shot's is the hand's with Shot Pitch and Yaw on
        // it, and turning that one instead left every shot off by them.
        const glm::quat turn = glm::angleAxis(za::asin(za::min(ang, 1.f)), glm::normalize(axis));
        hands::angleVectors(rot, f, r, u);
        rot = hands::anglesFromVectors(glm::normalize(turn * f), glm::normalize(turn * u));
    }
    return rot;
}

} // namespace qvr::flatplay
