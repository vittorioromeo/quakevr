// Authoritative bot hand poses use the default avatar rig, never the host's calibration or live input.
#include "vr_bot_pose.hpp"
#include "vr_flat_motion.hpp"
#include "vr_hand_angles.hpp"
#include "vr_hand.hpp"
#include "vr_geom.hpp"
#include "vr_weapons.hpp"
#include "vr_units.hpp"
#include "vr_arm_dimensions.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include <glm/geometric.hpp>
namespace qvr::flatplay
{
// (botliearms) Where a lying body's shoulders are drawn, from the drawn eyes (units at the default player's size, in
// the body's level frame: ahead, out at the arm's own side, up; the right one mirrored): measured on the drawn lying
// bot (vr_hitpose_test's lying case prints them), the trunk laid back from the head along the floor.
constexpr glm::vec3 lyingShoulderFromEye{-4.8f, 5.7f, -2.3f};

void poseBot(const BotPoseIn& in, BotPoseOut& out)
{
    const SwingTimes w = swingTimes(weaponSwing, in.windup);
    const double     t = in.now - in.swingAt;
    out.swingPhase     = t < 0.0 || t > w.wind + w.top + w.strike + w.dwell + w.back ? 0 : t < w.wind ? 1 : 2;
    // As poseHands places a flat player's hands with vr_flat_body_pose 0: off the old anchor, in the view's frame held
    // to vr_flat_pose_pitch.
    const float reach     = za::clamp(vr_flat_reach.value, 0.25f, 3.f);
    const float posePitch = za::clamp(vr_flat_pose_pitch.value, 0.f, 90.f);
    glm::vec3   fwd, right, up;
    hands::angleVectors({za::clamp(in.aim.x, -posePitch, posePitch), in.aim.y, 0.f}, fwd, right, up);
    const bool      mainHolds = in.slot[HAND_MAIN] >= 0;
    const bool      offHolds  = in.slot[HAND_OFF] >= 0;
    const glm::vec3 at = in.hasTarget
                             ? in.target
                             : in.eye + hands::forward(in.aim) * za::clamp(vr_flat_punch_aim_dist.value, 8.f, 96.f);
    // (botliearms) Lying down: the hands off its lying body's shoulders, at the lying gun pose (targetOffset's prone
    // numbers, proneShare: the bot's share), as a flat-screen player's lying hands are -- not off the standing anchor,
    // whose arms reached up from the lying body to a standing one's hands. Blended by its share as it lies down.
    const float lie = za::clamp(in.lying, 0.f, 1.f);
    glm::vec3   levelFwd, levelRight, levelUp;
    hands::angleVectors({0.f, in.aim.y, 0.f}, levelFwd, levelRight, levelUp);
    const float size = in.eyeHeight / units::modelEyeHeight;
    // The default body allows 1.5x extension and 8 cm of shoulder travel.
    const float span = za::max(4.f, ((avatar::upperArmM + avatar::forearmM) * 1.5f + 0.08f) * units::metresToUnits() * size);
    const glm::vec3 base = gunBase(in.aim.x, 0.f, lie);
    for (int h = 0; h < HAND_COUNT; h++)
    {
        const float     sideOf = h == HAND_OFF ? -1.f : 1.f;
        const bool      other  = h == HAND_OFF ? mainHolds : offHolds;
        const glm::vec3 dual   = other && lie > 0.f ? dualProneMove(h) * lie : glm::vec3{0.f};
        const glm::vec3 rest   = in.slot[h] < 0 ? emptyOffset(sideOf, reach, other, 0.f)
                                                : glm::vec3{(base.x + dual.x) * reach,
                                                            sideOf * (base.y + dual.y) * reach,
                                                            -(base.z - dual.z) * reach};
        const glm::vec3 fromAnchor{anchorFromShoulder.x, anchorFromShoulder.y * sideOf, anchorFromShoulder.z};
        const glm::vec3 still = rest - fromAnchor;
        glm::vec3 root = in.origin + glm::vec3{0.f, 0.f, 2.f} + levelRight * (sideOf * vr_shoulder_offset_y.value) +
                         levelFwd * vr_shoulder_offset_x.value + levelUp * in.eyeHeight * vr_shoulder_offset_z.value;
        out.pos[h]     = root + fwd * still.x + right * still.y + up * still.z;
        if (lie > 0.f)
        {
            const glm::vec3 lyingRoot = in.drawnEye + (levelFwd * lyingShoulderFromEye.x +
                                                       levelRight * (lyingShoulderFromEye.y * sideOf) +
                                                       levelUp * lyingShoulderFromEye.z) *
                                                          size;
            const glm::vec3 lyingPos  = lyingRoot + fwd * rest.x + right * rest.y + up * rest.z;
            out.pos[h] += (lyingPos - out.pos[h]) * lie;
            root += (lyingRoot - root) * lie;
        }
        // Each weapon turned so its shot goes at what the bot aims at, from its own hand (a flat player's go along the
        // crosshair's ray, which meets what it is on): two guns converge on it.
        glm::vec3 aim = in.aim;
        if (const glm::vec3 d = at - out.pos[h]; glm::length(d) > 1.f)
        {
            const glm::vec3 f = glm::normalize(d);
            const glm::vec3 r = glm::cross(f, glm::vec3{0.f, 0.f, 1.f});
            if (glm::length(r) > 1e-3f)
            {
                aim = hands::anglesFromVectors(f, glm::cross(glm::normalize(r), f));
            }
        }
        out.rot[h]       = aimForSlot(aim, h, in.slot[h]);
        const bool melee = weapons::hands(in.slot[h]).melee;
        if (melee)
        {
            out.rot[h] = turnedHand(out.rot[h],
                                    {0.f,
                                     za::clamp(vr_flat_melee_hold_yaw.value, -90.f, 90.f),
                                     za::clamp(vr_flat_melee_hold_roll.value, -90.f, 90.f)},
                                    sideOf);
        }
        if (h != HAND_MAIN)
            continue;
        const HandFrame hand{h, span, root, in.eye, fwd, right, up};
        if (in.parry > 0.f)
        {
            const glm::vec3 tip{0.f, 0.f, 1.f};
            hand.guard(out.pos[h], out.rot[h], geom::smooth01(in.parry), 0.f, &tip, in.aim.y);
        }
        if (out.swingPhase)
        {
            glm::vec3 turn{0.f};
            out.pos[h] = hand.swing({weaponSwing, w, t, melee}, out.pos[h], at, turn);
            out.rot[h] = turnedHand(out.rot[h], turn, sideOf);
        }
    }
}
} // namespace qvr::flatplay
