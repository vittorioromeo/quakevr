// vr_body.cpp -- see vr_body.hpp. Holster positions and hotspots from the old engine
// (VR_Get*HolsterPos, VR_In*HolsterDistance and VR_Move's computeHotSpot).

#include "vr_body.hpp"
#include "vr_proneroll.hpp"
#include <stdio.h>
#include "cvar_type.h"
#include "vr_hand.hpp"
#include "vr_bodyclone.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_items.h"
#include "common.h"
#include "console.h"
#include "client.h"
#include "vr_hands.hpp"
#include "vr_avatar.hpp"
#include "cvars/vr_cvars_ammo.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_holster.hpp"
#include "cvars/vr_cvars_menu.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_u.hpp"
#include "vr_deathview.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatprocreload.hpp"
#include "vr_flycam.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_misc_a.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "tunables/vr_tunables_misc_u.hpp"
#include "tunables/vr_tunables_misc_v.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "vr_geom.hpp"
#include "vr_holsterzones.hpp"
#include "vr_lines.hpp"
#include "vr_torso.hpp"
#include "vr_testkit.hpp"
#include "cmd.h"
#include "vr_menu.hpp"
#include "vr_protocol.hpp"
#include "vr_seated.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_api_host.h"


namespace qvr::body
{

int mode()
{
    return flatplay::active() ? 3 : static_cast<int>(vr_body_mode.value);
}

namespace
{

[[nodiscard]] glm::vec3 negateY(glm::vec3 v)
{
    v.y = -v.y;
    return v;
}

// Holster Setup's own move of one holster (vr_holster_trim_<holster>_x/y/z; vr_holstersetup.cpp): on top of its pair's
// offsets, as they are (forward, outwards, up), before they are placed.
[[nodiscard]] glm::vec3 holsterTrim(int holster)
{
    switch (holster)
    {
        case LeftShoulder:
            return {vr_holster_trim_lshoulder_x.value, vr_holster_trim_lshoulder_y.value, vr_holster_trim_lshoulder_z.value};
        case RightShoulder:
            return {vr_holster_trim_rshoulder_x.value, vr_holster_trim_rshoulder_y.value, vr_holster_trim_rshoulder_z.value};
        case LeftHip:
            return {vr_holster_trim_lhip_x.value, vr_holster_trim_lhip_y.value, vr_holster_trim_lhip_z.value};
        case RightHip:
            return {vr_holster_trim_rhip_x.value, vr_holster_trim_rhip_y.value, vr_holster_trim_rhip_z.value};
        case LeftUpper:
            return {vr_holster_trim_lupper_x.value, vr_holster_trim_lupper_y.value, vr_holster_trim_lupper_z.value};
        case RightUpper:
            return {vr_holster_trim_rupper_x.value, vr_holster_trim_rupper_y.value, vr_holster_trim_rupper_z.value};
        default:
            return glm::vec3{0.f};
    }
}

// Holsters move forward as the player crouches.
[[nodiscard]] glm::vec3 crouchAdjustment(const hands::State& s, float mult)
{
    const float heightRatio = CLAMP(0.f, s.crouchRatio - 0.2f, 0.6f);
    return hands::forward({0.f, s.bodyYaw, 0.f}) * (heightRatio * mult);
}

// A holster's (or the ammo pouch's, `holster` -1) move `v`: units forward, outwards (the left ones mirrored; the pouch:
// to the right) and up, in the body's facing.
[[nodiscard]] glm::vec3 inBodyFacing(const hands::State& s, int holster, glm::vec3 v)
{
    if (holster == LeftHip || holster == LeftUpper || holster == LeftShoulder)
    {
        v.y = -v.y;
    }
    glm::vec3 fwd, right, up;
    hands::angleVectors({0.f, s.bodyYaw, 0.f}, fwd, right, up);
    return fwd * v.x + right * v.y + up * v.z;
}

// The seated layout's move of a holster (vr_*_holster_seated_x/y/z) or the ammo pouch (vr_ammo_pouch_seated_*,
// `holster` -1): all of it while seated (vr_seated.hpp), none standing.
[[nodiscard]] glm::vec3 seatedShift(const hands::State& s, int holster)
{
    if (!seated::active())
    {
        return glm::vec3{0.f};
    }
    glm::vec3 v;
    switch (holster)
    {
        case LeftHip:
        case RightHip:
            v = {vr_hip_holster_seated_x.value, vr_hip_holster_seated_y.value, vr_hip_holster_seated_z.value};
            break;
        case LeftUpper:
        case RightUpper:
            v = {vr_upper_holster_seated_x.value, vr_upper_holster_seated_y.value, vr_upper_holster_seated_z.value};
            break;
        case LeftShoulder:
        case RightShoulder:
            v = {vr_shoulder_holster_seated_x.value, vr_shoulder_holster_seated_y.value, vr_shoulder_holster_seated_z.value};
            break;
        default:
            v = {vr_ammo_pouch_seated_x.value, vr_ammo_pouch_seated_y.value, vr_ammo_pouch_seated_z.value};
            break;
    }
    return inBodyFacing(s, holster, v);
}

// The crouched pose's adjustment of a holster (vr_*_holster_crouch_x/y/z) or the ammo pouch (vr_ammo_pouch_crouch_*,
// `holster` -1), at the share `w` of it (avatar::crouchPoseWeight), as inBodyFacing; and seated, the seated layout's
// (seatedShift) on top.
[[nodiscard]] glm::vec3 crouchShift(const hands::State& s, int holster, float w)
{
    glm::vec3 baseMove = seatedShift(s, holster);
    if ((holster == LeftUpper || holster == RightUpper) && flatplay::active())
    {
        baseMove += inBodyFacing(s,
                                 holster,
                                 {vr_flat_chest_holster_x.value, vr_flat_chest_holster_y.value, vr_flat_chest_holster_z.value});
    }
    if (w == 0.f)
    {
        return baseMove;
    }
    glm::vec3 v;
    switch (holster)
    {
        case LeftHip:
        case RightHip:
            v = {vr_hip_holster_crouch_x.value, vr_hip_holster_crouch_y.value, vr_hip_holster_crouch_z.value};
            break;
        case LeftUpper:
        case RightUpper:
            v = {vr_upper_holster_crouch_x.value, vr_upper_holster_crouch_y.value, vr_upper_holster_crouch_z.value};
            break;
        case LeftShoulder:
        case RightShoulder:
            v = {vr_shoulder_holster_crouch_x.value, vr_shoulder_holster_crouch_y.value, vr_shoulder_holster_crouch_z.value};
            break;
        default:
            v = {vr_ammo_pouch_crouch_x.value, vr_ammo_pouch_crouch_y.value, vr_ammo_pouch_crouch_z.value};
            break;
    }
    return inBodyFacing(s, holster, v) * w + baseMove;
}

[[nodiscard]] float threshold(Holster holster)
{
    switch (holster)
    {
        case LeftShoulder:
        case RightShoulder:
            return vr_shoulder_holster_thresh.value;
        case LeftHip:
        case RightHip:
            return vr_hip_holster_thresh.value;
        default:
            return vr_upper_holster_thresh.value;
    }
}

// The old engine's placement, relative to the player origin, the body's yaw and crouch.
[[nodiscard]] glm::vec3 legacyHolsterPosition(const hands::State& s, Holster holster)
{
    const glm::vec3 shoulder{vr_shoulder_offset_x.value, vr_shoulder_offset_y.value, vr_shoulder_offset_z.value};
    const glm::vec3 shoulderHolster{vr_shoulder_holster_offset_x.value,
                                    vr_shoulder_holster_offset_y.value,
                                    vr_shoulder_holster_offset_z.value};
    const glm::vec3 hip{vr_hip_offset_x.value, vr_hip_offset_y.value, vr_hip_offset_z.value};
    const glm::vec3 upper{vr_upper_holster_offset_x.value, vr_upper_holster_offset_y.value, vr_upper_holster_offset_z.value};

    const glm::vec3 trim = holsterTrim(holster);
    switch (holster)
    {
        case LeftShoulder:
            return hands::bodyAnchor(s, negateY(shoulder + shoulderHolster + trim)) + crouchAdjustment(s, 1.5f);
        case RightShoulder:
            return hands::bodyAnchor(s, shoulder + shoulderHolster + trim) + crouchAdjustment(s, 1.5f);
        case LeftHip:
            return hands::bodyAnchor(s, negateY(hip + trim)) + crouchAdjustment(s, -9.5f);
        case RightHip:
            return hands::bodyAnchor(s, hip + trim) + crouchAdjustment(s, -9.5f);
        case LeftUpper:
            return hands::bodyAnchor(s, negateY(upper + trim)) + crouchAdjustment(s, -1.5f);
        default:
            return hands::bodyAnchor(s, upper + trim) + crouchAdjustment(s, -1.5f);
    }
}

// With the body drawn (vr_body_mode), the old placement (made for no body: a hand's width behind
// the eyes) is inside the torso, whose chest hid the hips and upper holsters from the eyes. At their
// default X (vr_hip_offset_x, vr_upper_holster_offset_x) they sit on the front of the body (the
// belly, the chest), further forward as needed to be seen past the chest when looking down, by at
// most a little (with the torso right under the eyes, vr_body_torso_back 0, the chest still hides
// part of the hips): frontOfTheBody. X moves them from there, forward or back; behind the front,
// they go round the body's side to its back rather than into it (outOfTheTorso). Until round 21 an
// X behind the front was stopped there (the author's "they stop at some point"); configs keep their
// look (migrateHolsters). In the standing body, which the Follower carries.
// Whether the body is drawn or not (vr_body_mode 0, Only Hands, too: his note vrtesthall_2026-11-22_15-35-12, "they
// should match the same holster positions and orientations as when the full body is enabled"; before, mode 0 kept the
// old placement, its holsters far from the full body's and facing the old way).
[[nodiscard]] bool isOnTheBody(Holster holster)
{
    return holster != LeftShoulder && holster != RightShoulder;
}

// make_vrbody.py: the spine hangs from the top of the neck (vr_body_eye_forward and
// vr_body_eye_up from the eyes, then vr_body_torso_back), its rings centred 0.01 m behind it;
// the belly (the pelvis ring) is 0.115 m deep and 0.17 m to the side, the chest 0.12-0.13 and
// 0.19 times the build's torso scale, widest 0.22 m below the neck (1.35 m, the neck at 1.57); the feminine build's
// chest by its own width (avatar::buildShape); its wider hips keep the holsters where they are for the others
// (still 3.7 cm clear of them), so his hip zones fit every build.
struct TorsoShape
{
    float m2w{};
    float torsoScale{};
    float axis{}; // the rings' centre, forward from the eyes
    float chestWide{1.f};
};

[[nodiscard]] TorsoShape torsoShape()
{
    const float               m2w = units::metresToUnits() * units::bodyScale();
    const avatar::BuildShape& b   = avatar::buildShape(avatar::bodyBuild());
    return {m2w, b.torso, -(vr_body_eye_forward.value + vr_body_torso_back.value + 0.01f) * m2w, b.chestWide};
}

// The X each holster's default is (vr_cvars.inc): at it, a holster on the body sits on its front.
constexpr float HIP_X_DEFAULT     = -3.5f;
constexpr float UPPER_X_DEFAULT   = -4.25f;
constexpr float SURFACE_CLEARANCE = 1.5f; // units the holster (a hand's reach target) stands out of the body

// The torso's ring round the spine where a holster is (hips: the belly's; upper: the chest's), as
// far out as the holster stands: its depth (forward) and half width, world units.
[[nodiscard]] glm::vec2 torsoRing(const TorsoShape& t, bool hip)
{
    return glm::vec2{hip ? 0.115f : 0.12f * t.torsoScale, hip ? 0.17f : 0.19f * t.torsoScale * t.chestWide} * t.m2w +
           SURFACE_CLEARANCE;
}

// Where the old placement's holster at `pos` goes on the front of the body, forward from the eyes.
[[nodiscard]] float frontOfTheBody(const hands::State& standing, Holster holster, const glm::vec3& pos)
{
    const TorsoShape t          = torsoShape();
    const float      chestFront = t.axis + 0.13f * t.torsoScale * t.m2w;
    const float      chestDrop  = (vr_body_eye_up.value + 0.22f) * t.m2w;
    const float onFront = t.axis + torsoRing(t, holster == LeftHip || holster == RightHip).x; // clear of the surface

    // In front of the line from the eyes over the front of the chest.
    const float drop = standing.head.z - pos.z;
    const float seen = drop > chestDrop + 1.f ? chestFront * drop / chestDrop + 1.f : onFront;
    return onFront + CLAMP(0.f, seen - onFront, 2.5f);
}

// A point in the torso goes out to its ring, straight out from the spine: behind the front, a holster
// goes round the side (the hips, the ribs) and on to the back as X goes back, never into the body.
[[nodiscard]] glm::vec3 outOfTheTorso(const hands::State& standing, bool hip, const glm::vec3& pos)
{
    const TorsoShape t    = torsoShape();
    const glm::vec2  ring = torsoRing(t, hip);
    glm::vec3        fwd, right, up;
    hands::angleVectors({0.f, standing.bodyYaw, 0.f}, fwd, right, up);
    const float x = glm::dot(pos - standing.head, fwd) - t.axis;
    const float y = glm::dot(pos - standing.head, right);
    const float e = za::sqrt((x / ring.x) * (x / ring.x) + (y / ring.y) * (y / ring.y));
    if (e >= 1.f)
    {
        return pos;
    }
    if (e < 1e-3f)
    {
        return pos + fwd * (ring.x - x); // on the spine: out in front
    }
    return pos + fwd * (x / e - x) + right * (y / e - y);
}

[[nodiscard]] glm::vec3 onTheBody(const hands::State& standing, Holster holster, const glm::vec3& pos)
{
    if (!isOnTheBody(holster))
    {
        return pos;
    }

    glm::vec3 fwd, right, up;
    hands::angleVectors({0.f, standing.bodyYaw, 0.f}, fwd, right, up);
    const float now = glm::dot(pos - standing.head, fwd);
    const bool  hip = holster == LeftHip || holster == RightHip;
    const float x   = (hip ? vr_hip_offset_x.value : vr_upper_holster_offset_x.value) + holsterTrim(holster).x;
    const float at  = frontOfTheBody(standing, holster, pos) + (x - (hip ? HIP_X_DEFAULT : UPPER_X_DEFAULT));
    return outOfTheTorso(standing, hip, pos + fwd * (at - now));
}

[[nodiscard]] HolsterPlate ringPlate(
    const glm::vec3& fwd,
    const glm::vec3& right,
    const glm::vec3& up,
    float            x,
    float            y,
    float            depth,
    float            width,
    float            slope);

// The body's surface under a holster on it (onTheBody), in the standing body. The torso's ring
// there is an ellipse round the spine, whose normal the holster's plate faces: the belly's at the
// hips, the chest's at the upper holsters, which sit above its widest, by the collarbones, where
// it slopes back towards the neck.
[[nodiscard]] HolsterPlate plateOnTheRing(const hands::State& standing, bool hip, const glm::vec3& pos)
{
    const auto [m2w, torsoScale, axis, chestWide] = torsoShape();
    const float depth                             = (hip ? 0.115f : 0.13f * torsoScale) * m2w;
    const float width                             = (hip ? 0.17f : 0.19f * torsoScale * chestWide) * m2w;
    const float slope                             = glm::radians(hip ? 0.f : 20.f);

    glm::vec3 fwd, right, up;
    hands::angleVectors({0.f, standing.bodyYaw, 0.f}, fwd, right, up);
    const float x = glm::dot(pos - standing.head, fwd) - axis; // (behind the spine: the plate faces back)
    const float y = glm::dot(pos - standing.head, right);
    return ringPlate(fwd, right, up, x, y, depth, width, slope);
}

// The plate on a ring `depth` deep and `width` to the side round the spine (fwd, right, up: the body's), at x forward
// of it and y to its right, sloped back `slope` radians (plateOnTheRing).
[[nodiscard]] HolsterPlate ringPlate(
    const glm::vec3& fwd,
    const glm::vec3& right,
    const glm::vec3& up,
    float            x,
    float            y,
    float            depth,
    float            width,
    float            slope)
{
    const glm::vec3 flat = za::abs(x) + za::abs(y) > 1e-3f
                               ? glm::normalize(fwd * (x / (depth * depth)) + right * (y / (width * width)))
                               : fwd;

    HolsterPlate p;
    p.out         = flat * za::cos(slope) + up * za::sin(slope);
    p.up          = up * za::cos(slope) - flat * za::sin(slope);
    const float e = za::sqrt((x / depth) * (x / depth) + (y / width) * (y / width));
    p.clearance   = za::sqrt(x * x + y * y) * (1.f - 1.f / e); // along the ring's radius
    return p;
}

[[nodiscard]] HolsterPlate plateOnTheBody(const hands::State& standing, Holster holster, const glm::vec3& pos)
{
    return plateOnTheRing(standing, holster == LeftHip || holster == RightHip, pos);
}

// The grenade pouch (pouchPosition): the old placement's, as the hips' (moving back as you crouch), vr_grenade_pouch_x
// behind the box's middle by default.
constexpr float POUCH_X_DEFAULT = -7.f; // vr_cvars.inc: at it, the pouch on the body sits on the back

// Its X, Y and Z (vr_grenade_pouch_x/y/z), seated with the seated layout's on top (vr_grenade_pouch_seated_*: X round
// the hips as its own).
[[nodiscard]] glm::vec3 pouchOffsets()
{
    const glm::vec3 v{vr_grenade_pouch_x.value, vr_grenade_pouch_y.value, vr_grenade_pouch_z.value};
    return seated::active()
               ? v + glm::vec3{vr_grenade_pouch_seated_x.value,
                               vr_grenade_pouch_seated_y.value,
                               vr_grenade_pouch_seated_z.value}
               : v;
}

[[nodiscard]] glm::vec3 legacyPouchPosition(const hands::State& s)
{
    return hands::bodyAnchor(s, pouchOffsets()) + crouchAdjustment(s, -9.5f);
}

// On the drawn body: the default X on the back of the hips' ring (the belt at the small of the back), X moving it on
// from there, round the hips (outOfTheTorso) rather than into them; in the standing body.
[[nodiscard]] glm::vec3 pouchOnTheBody(const hands::State& standing, const glm::vec3& pos)
{
    const TorsoShape t = torsoShape();
    glm::vec3        fwd, right, up;
    hands::angleVectors({0.f, standing.bodyYaw, 0.f}, fwd, right, up);
    const float now = glm::dot(pos - standing.head, fwd);
    const float at  = t.axis - torsoRing(t, true).x + (pouchOffsets().x - POUCH_X_DEFAULT);
    return outOfTheTorso(standing, true, pos + fwd * (at - now));
}

// The ammo pouch (ammoPouchPosition): the old placement at the hips' height and X, between them (vr_ammo_pouch_x/y/z
// from there), put on the belly's ring as a hip holster at its default X is (frontOfTheBody), X moving it on from there
// (round the hips going back); the body drawn or not (vr_body_mode 0: the player's own belly is there).
[[nodiscard]] glm::vec3 legacyAmmoPouchPosition(const hands::State& s)
{
    return hands::bodyAnchor(s, {HIP_X_DEFAULT + vr_ammo_pouch_x.value, vr_ammo_pouch_y.value, vr_ammo_pouch_z.value}) +
           crouchAdjustment(s, -9.5f);
}

[[nodiscard]] glm::vec3 ammoPouchOnTheBody(const hands::State& standing, const glm::vec3& pos)
{
    glm::vec3 fwd, right, up;
    hands::angleVectors({0.f, standing.bodyYaw, 0.f}, fwd, right, up);
    const float now = glm::dot(pos - standing.head, fwd);
    const float at  = frontOfTheBody(standing, LeftHip, pos - fwd * vr_ammo_pouch_x.value) + vr_ammo_pouch_x.value;
    return outOfTheTorso(standing, true, pos + fwd * (at - now));
}

// The gear fitted to the body (vr_body_gear_fit, vr_body_belt_up; archive/ROUND22.md, "Body and Equipment"): the old
// placement puts the holsters and pouches in Quake's units from the player's origin (the box's middle; up from 2 units
// over it, the Z offsets times the Height), while the body is scaled to the Height and the world's scale and stands on
// the floor vr_floor_offset puts under it. So the higher the Height or the world's scale (or the floor), the lower the
// belt sat on the body: the hip holsters 21 cm under the pelvis with eyes at 1.70 m, 13 cm at the 1.55 m they were
// placed for (players: "the ammo belt sits too low"). Fitted, a point of the old placement (made for the standing body)
// is moved as it would be on a body of GEAR_EYES and GEAR_WORLD standing on a floor GEAR_FLOOR under the origin, scaled
// about the floor under the box's middle to this body's size; the belt's gear (`belt`) then up by vr_body_belt_up
// (metres of the body). On the body it is put onto (onTheBody...) afterwards, as before.
constexpr float GEAR_EYES  = 1.55f; // metres: the eye height the holsters' and pouches' defaults were placed for
constexpr float GEAR_WORLD = 1.2f;  // vr_world_scale's default
constexpr float GEAR_FLOOR = -22.f; // vr_floor_offset's default

[[nodiscard]] glm::vec3 fitToBody(const hands::State& standing, const glm::vec3& pos, bool belt)
{
    const float m2w = units::metresToUnits() * units::bodyScale();
    glm::vec3   out = pos;
    if (vr_body_gear_fit.value)
    {
        const float k      = m2w / (units::perMetre * GEAR_WORLD * GEAR_EYES / units::modelEyeHeight);
        const float floorZ = standing.head.z - standing.headHeight * units::metresToUnits();
        // Over the floor as on the reference body: the part over the anchor's 2 units, which the Z offsets times the
        // Height made (hands::bodyAnchor; standing, upright), as at its height.
        const float overAnchor = pos.z - (standing.playerOrigin.z + 2.f);
        glm::vec3   rel        = pos - standing.playerOrigin;
        rel.z                  = 2.f - GEAR_FLOOR + overAnchor * GEAR_EYES / units::eyeHeight();
        out                    = glm::vec3{standing.playerOrigin.x, standing.playerOrigin.y, floorZ} + rel * k;
    }
    if (belt)
    {
        out.z += vr_body_belt_up.value * m2w;
    }
    return out;
}

// With the full body's legs (vr_body_mode 3), the hip holsters ride the thighs, by
// vr_holster_leg_follow (0 fixed on the body, 1 all the way): they go with the legs' animation
// (walking, stepping round, tucking up in the air, kicking in the water), from where they are with
// the legs standing still. A holster moves as the point of the thigh it is strapped to: under it,
// but at least THIGH_STRAP down the thigh (the hips' holsters are at the top of the thighs, by the
// hip joint, where the thigh barely moves), and turns with the thigh. Where it is drawn is where the
// hands find it (updateHotspots).
constexpr float THIGH_STRAP = 0.2f; // metres of the body

// vr_flat_holster_bob_report: true while it works out where the hip holsters and the ammo pouch would be without the
// legs' move (onTheThigh, onBothThighs add nothing), to print the move they add.
bool legsMoveOff = false; // seat-shared: set and cleared within one vr_flat_holster_bob_report call

// Flat-screen play only (his words 2026-11-28, item 2): the share of the legs' move of the hip holsters and the ammo
// pouch kept, across (vr_flat_holster_bob_h) and up and down (vr_flat_holster_bob_v) apart; 1 each: all of it, as
// before. With a headset, all of it.
[[nodiscard]] glm::vec3 flatLegMove(const glm::vec3& move)
{
    if (!flatplay::active())
    {
        return move;
    }
    const float h = CLAMP(0.f, vr_flat_holster_bob_h.value, 1.f);
    const float v = CLAMP(0.f, vr_flat_holster_bob_v.value, 1.f);
    return {move.x * h, move.y * h, move.z * v};
}

// The share of the thigh's turn a hip holster's plate takes in flat-screen play: the larger of the two (both 0: none).
[[nodiscard]] float flatLegTurn()
{
    return flatplay::active() ? CLAMP(0.f, za::max(vr_flat_holster_bob_h.value, vr_flat_holster_bob_v.value), 1.f) : 1.f;
}

// The eyes' swing about the neck as the head pitches and rolls (as vr_climb.cpp's eyeToNeck*): metres along the head's
// forward and up from the neck's pivot to the eyes.
constexpr float EYES_FROM_NECK_FWD = 0.08f;
constexpr float EYES_FROM_NECK_UP  = 0.08f;
// Equipment Anchor Headset: the gear never lower than this over the floor (metres; lying down, a deep crouch).
constexpr float GEAR_OVER_FLOOR = 0.1f;

// (holsteranchor, GitHub #85 item 1) Equipment Anchor (vr_gear_anchor): what carries the holsters and pouches from their
// places on the standing body (avatar::standing) to where they are now; the one placement the zones the hands reach for
// and the drawn gear both take (holsterPositions, pouchPosition, ammoPouchPosition). Body: the avatar's Follower (the
// drawn body's lean and crouch), the hips' gear riding the legs (onTheThigh, onBothThighs) and the crouched shift
// (crouchShift). Headset (hands::State::gearOnHead, VR): each keeps its offset from the head as the standing body has it,
// turned from the body's yaw to the gear's (State::gearYaw: the head's past a deadzone, torso::gearYaw), from the head's
// place with its pitch and roll taken out (looking down at a holster the eyes swing forward about the neck: the upright
// eyes' place instead), so its height is the head's less the calibrated standing body's drop (crouching takes them down
// with you), never under the floor; leaning, the hips' turn and walking move nothing from the head.
class Carrier
{
public:
    // (swimpouch) Body: swimming, the trunk carries the gear upright by avatar::gearSwimUntilt (vr_gear_swim_upright).
    explicit Carrier(const hands::State& s) :
        follow(s, s.gearOnHead ? 0.f : avatar::gearSwimUntilt(), s.gearOnHead ? 0.f : avatar::gearSwimLegsOff()),
        onHead(s.gearOnHead)
    {
        if (!onHead)
        {
            return;
        }
        const float m2u     = units::metresToUnits();
        standingHead        = avatar::standing(s).head;
        const float turnRad = glm::radians(s.gearYaw - s.bodyYaw);
        const float c = za::cos(turnRad), sn = za::sin(turnRad);
        turn = glm::mat3{glm::vec3{c, sn, 0.f}, glm::vec3{-sn, c, 0.f}, glm::vec3{0.f, 0.f, 1.f}};
        glm::vec3 f, r, u, fy, ry, uy;
        hands::angleVectors(s.headAngles, f, r, u);
        hands::angleVectors({0.f, s.headAngles.y, 0.f}, fy, ry, uy);
        head  = s.head - ((f - fy) * EYES_FROM_NECK_FWD + (u - uy) * EYES_FROM_NECK_UP) * m2u;
        floor = s.head.z - (s.headHeight - GEAR_OVER_FLOOR) * m2u;
    }

    // Where a point given for the standing body is now (`part`: what carries it on the body).
    [[nodiscard]] glm::vec3 operator()(avatar::Part part, const glm::vec3& standingPoint) const
    {
        if (!onHead)
        {
            return follow(part, standingPoint);
        }
        glm::vec3 at = head + turn * (standingPoint - standingHead);
        at.z         = za::max(at.z, floor);
        return at;
    }

    // The crouched pose's shift of a holster (`holster`; -1 the ammo pouch), by `share` of it (flat-screen play's hip
    // holsters on the thigh: what onTheThigh left): none from the head. Turned with the walk's trunk motion (beltgear:
    // flat-screen play's crouched walk; Follower::walkTurn), by the part that carries it.
    [[nodiscard]] glm::vec3 crouched(const hands::State& s, int holster, float share = 1.f) const
    {
        if (onHead)
        {
            return glm::vec3{0.f};
        }
        const bool chest = holster == LeftUpper || holster == RightUpper || holster == LeftShoulder ||
                           holster == RightShoulder;
        return follow.walkTurn(chest ? avatar::Part::Chest : avatar::Part::Pelvis) *
               crouchShift(s, holster, follow.crouchPose() * share);
    }

    avatar::Follower follow;
    bool             onHead{false};

private:
    glm::vec3 standingHead{0.f};
    glm::vec3 head{0.f};
    glm::mat3 turn{1.f};
    float     floor{0.f};
};

// (flatholsterleg, his words 2026-12-07: crouching in flat-screen play "the hip holsters float away from the
// legs/thighs and do not follow the rotation of those limbs") Flat-screen play: by flatHolsterOnThigh's share, a hip
// holster is fixed on its thigh as posed instead: carried rigidly about the hip joint by the thigh's turn from the
// standing body's (ThighMotion::fromStanding: the crouch's fold, the walk's and the run's swing), its plate turned with
// it, so its offset from the thigh's surface is the standing body's; the crouched shift and turn
// (vr_hip_holster_crouch_*) and the bob sliders give way by as much (Carrier::crouched, drawnHolsterRide, vr_view.cpp).
// Returns the share taken (0: none: no legs posed, a headset, or another holster).
float onTheThigh(const avatar::Follower& follow, Holster holster, glm::vec3& pos, HolsterPlate* plate)
{
    const float         amount = CLAMP(0.f, vr_holster_leg_follow.value, 1.f);
    const float         on     = flatHolsterOnThigh();
    avatar::ThighMotion m;
    if ((holster != LeftHip && holster != RightHip) || (amount <= 0.f && on <= 0.f) || mode() < 3 || legsMoveOff ||
        !follow.thigh(holster == LeftHip ? 0 : 1, m))
    {
        return 0.f;
    }

    const float     strap     = THIGH_STRAP * units::metresToUnits() * units::bodyScale();
    const glm::vec3 anchor    = pos + m.down * za::max(0.f, strap - glm::dot(pos - m.joint, m.down));
    const glm::vec3 legsMoved = pos + flatLegMove((m.joint + m.turn * (anchor - m.joint) - anchor) * amount);
    glm::quat turn = glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, glm::normalize(glm::quat_cast(m.turn)), amount * flatLegTurn());
    if (on > 0.f) // (with a headset never: its placement to the bit as before)
    {
        pos  = glm::mix(legsMoved, m.joint + m.fromStanding * (pos - m.joint), on);
        turn = glm::slerp(turn, glm::normalize(glm::quat_cast(m.fromStanding)), on);
    }
    else
    {
        pos = legsMoved;
    }
    if (plate)
    {
        plate->out = turn * plate->out;
        plate->up  = turn * plate->up;
    }
    return on;
}

// The ammo pouch on the belt between the legs (vr_ammo_pouch_leg_follow, as vr_holster_leg_follow for the hips'
// holsters): moved as the belt is by both thighs' animation (walking, stepping round), half each (as a point of each
// thigh, as onTheThigh moves a hip holster), by that much. Where it is drawn is where the hands find it.
void onBothThighs(const avatar::Follower& follow, glm::vec3& pos)
{
    const float amount = CLAMP(0.f, vr_ammo_pouch_leg_follow.value, 1.f);
    if (amount <= 0.f || mode() < 3 || legsMoveOff)
    {
        return;
    }
    const float strap = THIGH_STRAP * units::metresToUnits() * units::bodyScale();
    glm::vec3   moved{0.f};
    int         legs = 0;
    for (int leg = 0; leg < 2; leg++)
    {
        avatar::ThighMotion m;
        if (follow.thigh(leg, m))
        {
            const glm::vec3 anchor = pos + m.down * za::max(0.f, strap - glm::dot(pos - m.joint, m.down));
            moved += (m.joint + m.turn * (anchor - m.joint) - anchor) * (1.f - m.sliding); // (sliding: on the belt)
            legs++;
        }
    }
    if (legs > 0)
    {
        pos += flatLegMove(moved * (amount / static_cast<float>(legs)));
    }
}

// With vr_body_anchors (or Equipment Anchor Headset): where the holster is for the standing body, carried by the pelvis
// (hips) or the chest (or the head: Carrier), and (`plate`) the body's surface there; the hips' on the thighs
// (onTheThigh; not from the head), the crouched shift on top.
[[nodiscard]] glm::vec3 followingHolsterPosition(
    const Carrier&      carry,
    const hands::State& s,
    const hands::State& standing,
    Holster             holster,
    HolsterPlate*       plate = nullptr)
{
    const avatar::Part part = holster == LeftHip || holster == RightHip ? avatar::Part::Pelvis : avatar::Part::Chest;
    const bool         hip  = holster == LeftHip || holster == RightHip;
    const glm::vec3 pos = onTheBody(standing, holster, fitToBody(standing, legacyHolsterPosition(standing, holster), hip));
    glm::vec3  now    = carry(part, pos);
    const bool onBody = plate && isOnTheBody(holster);
    if (onBody)
    {
        // The carrier moves points rigidly: directions follow as the difference of two.
        const HolsterPlate p = plateOnTheBody(standing, holster, pos);
        plate->out           = carry(part, pos + p.out) - now;
        plate->up            = carry(part, pos + p.up) - now;
        plate->clearance     = p.clearance;
    }
    float onThigh = 0.f;
    if (!carry.onHead)
    {
        onThigh = onTheThigh(carry.follow, holster, now, onBody ? plate : nullptr);
    }
    return now + carry.crouched(s, holster, 1.f - onThigh);
}

// The grenade pouch and the ammo pouch, carried so (pouchPosition, ammoPouchPosition).
[[nodiscard]] glm::vec3 pouchOn(const Carrier& carry, const hands::State& standing, HolsterPlate* plate)
{
    // On the body drawn or not (vr_body_mode 0 too): the old placement's point is in the player's own torso, which a real
    // hand can't reach (his note 2026-11-21, "with vr_body_mode 0 I was not able to interact with the ammo pouch").
    const glm::vec3 pos = pouchOnTheBody(standing, fitToBody(standing, legacyPouchPosition(standing), true));
    const glm::vec3 now = carry(avatar::Part::Pelvis, pos);
    if (plate)
    {
        // The carrier moves points rigidly: directions follow as the difference of two.
        const HolsterPlate p = plateOnTheRing(standing, true, pos);
        plate->out           = carry(avatar::Part::Pelvis, pos + p.out) - now;
        plate->up            = carry(avatar::Part::Pelvis, pos + p.up) - now;
        plate->clearance     = p.clearance;
    }
    return now;
}

[[nodiscard]] glm::vec3 ammoPouchOn(const Carrier& carry, const hands::State& s, const hands::State& standing, HolsterPlate* plate)
{
    const glm::vec3 crouched = carry.crouched(s, -1);
    // On the body drawn or not, as the grenade pouch (pouchOn): without it, the old placement was in the belly.
    glm::vec3 pos = ammoPouchOnTheBody(standing, fitToBody(standing, legacyAmmoPouchPosition(standing), true));
    if (view::playerArmourShown())
    {
        glm::vec3 fwd, right, up;
        hands::angleVectors({0.f, standing.bodyYaw, 0.f}, fwd, right, up);
        pos += fwd * vr_ammo_pouch_armor_x.value; // (off the plates: the pouch stands forward of them)
    }
    // Flat-screen play's own nudge (0 otherwise) on the standing belt, carried with it (beltgear: added after, in the
    // body's facing, the walk's hip turn moved the pouch 0.15 units across the drawn belt).
    const glm::vec3 nudge = flatprocreload::pouchOffset(standing.bodyYaw);
    glm::vec3       now   = carry(avatar::Part::Pelvis, pos + nudge);
    if (plate)
    {
        const HolsterPlate p = plateOnTheRing(standing, true, pos);
        plate->out           = carry(avatar::Part::Pelvis, pos + nudge + p.out) - now;
        plate->up            = carry(avatar::Part::Pelvis, pos + nudge + p.up) - now;
        plate->clearance     = p.clearance;
    }
    if (!carry.onHead)
    {
        onBothThighs(carry.follow, now);
    }
    return now + crouched;
}

[[nodiscard]] Hotspot hotspot(const hands::State&     s,
                              int                     hand,
                              const HolsterPositions& holsters,
                              const glm::vec3*        pouch,
                              const glm::vec3*        ammoPouch)
{
    const glm::vec3& pos = s.pos[hand];

    // The zones (vr_holsterzones.hpp): boxes where the holsters and pouches are drawn, a gun's grip and body tested, a gun
    // never at a pouch. Picked either way (the wireframes and the report show both); used unless vr_holster_zones 0.
    const int zone = zones::pick(s, hand, holsters, pouch, ammoPouch);
    if (zones::enabled() && zone >= 0)
    {
        return zone < HolsterCount            ? holsterHotspot(static_cast<Holster>(zone))
               : zone == zones::ZoneAmmoPouch ? HS_AMMO_POUCH
                                              : HS_GRENADE_POUCH;
    }

    // The holster the hand is most within (its distance over the holster's reach), not the first in the list: the
    // shoulders' reach (vr_shoulder_holster_thresh, 7.8) comes down over the top of the upper holsters' (on the chest,
    // a few units below), and a gun let go at the top of a chest holster went into the shoulder holster over it
    // (round 20: "invisible until I pick it up and put it back").
    int   best      = -1;
    float bestRatio = 1.f;
    for (int h = 0; h < HolsterCount && !zones::enabled(); h++)
    {
        const auto  holster = static_cast<Holster>(h);
        const float reach   = threshold(holster);
        const float ratio   = reach > 0.f ? glm::distance(pos, holsters[h]) / reach : 2.f;
        if (ratio < bestRatio)
        {
            bestRatio = ratio;
            best      = h;
        }
    }
    // The grenade pouch (vr_handgrenade) and the ammo pouch (vr_reload_mode 3), the same way: the one the hand is most
    // within, holsters and pouches alike (the ammo pouch sits between the hip holsters).
    const bool  old          = !zones::enabled();
    const float grenadeRatio = old && pouch && pouchReach() > 0.f ? glm::distance(pos, *pouch) / pouchReach() : 2.f;
    const float ammoRatio    = old && ammoPouch && ammoPouchReach() > 0.f
                                   ? glm::distance(pos, *ammoPouch) / ammoPouchReach()
                                   : 2.f;
    if (ammoRatio < bestRatio && ammoRatio <= grenadeRatio)
    {
        return HS_AMMO_POUCH;
    }
    if (grenadeRatio < bestRatio)
    {
        return HS_GRENADE_POUCH;
    }
    if (best >= 0)
    {
        return holsterHotspot(static_cast<Holster>(best));
    }

    // Close enough to the other hand to steady its weapon (the "dynamic" 2H distance), or to
    // take the weapon from it.
    const float handDist = glm::distance(s.pos[HAND_OFF], s.pos[HAND_MAIN]);
    if (handDist > 5.f && handDist < 25.f)
    {
        return hand == HAND_OFF ? HS_OFFHAND_2H_GRAB : HS_MAINHAND_2H_GRAB;
    }

    if (handDist < 5.f)
    {
        return HS_HAND_SWITCH;
    }

    return HS_NONE;
}

} // namespace

float holsterReach(Holster holster)
{
    return threshold(holster);
}

glm::vec3 holsterPosition(const hands::State& s, Holster holster)
{
    if (!vr_body_anchors.value && !s.gearOnHead)
    {
        return legacyHolsterPosition(s, holster) + crouchShift(s, holster, avatar::crouchPoseShare(s));
    }

    const Carrier carry{s};
    return followingHolsterPosition(carry, s, avatar::standing(s), holster);
}

HolsterPositions holsterPositions(const hands::State& s, HolsterPlates* plates)
{
    HolsterPositions out;
    if (plates)
    {
        *plates = HolsterPlates{};
    }
    if (!vr_body_anchors.value && !s.gearOnHead)
    {
        const float w = avatar::crouchPoseShare(s);
        for (int h = 0; h < HolsterCount; h++)
        {
            out[h] = legacyHolsterPosition(s, static_cast<Holster>(h)) + crouchShift(s, h, w);
        }
        return out;
    }

    const Carrier      carry{s};
    const hands::State standing = avatar::standing(s);
    for (int h = 0; h < HolsterCount; h++)
    {
        out[h] = followingHolsterPosition(carry, s, standing, static_cast<Holster>(h), plates ? &(*plates)[h] : nullptr);
    }
    return out;
}

bool pouchEnabled()
{
    return vr_handgrenade.value != 0.f;
}

float pouchReach()
{
    return vr_grenade_pouch_thresh.value;
}

glm::vec3 pouchPosition(const hands::State& s, HolsterPlate* plate)
{
    if (plate)
    {
        *plate = HolsterPlate{};
    }
    if (!vr_body_anchors.value && !s.gearOnHead)
    {
        return legacyPouchPosition(s);
    }
    return pouchOn(Carrier{s}, avatar::standing(s), plate);
}

bool gearHiddenForDeath()
{
    return (vr_dead_hide_gear.value != 0.f || deathview::lookingOn()) && cls.state == ca_connected &&
           cls.signon == SIGNONS && !cl.intermission && cl.stats[STAT_HEALTH] <= 0;
}

bool ammoPouchEnabled()
{
    // The server's mode as it applies (STAT_QVR_RELOADMODE: Immersive), not this client's
    // own setting: in multiplayer the server's rules are the ones that hold. Flat-screen play shows it for its
    // procedural reload while the server says it is on (vr_flatprocreload.cpp).
    return cl.stats[protocol::STAT_QVR_RELOADMODE] == 3 || flatprocreload::pouchShown();
}

float ammoPouchReach()
{
    return vr_ammo_pouch_thresh.value;
}

glm::vec3 ammoPouchPosition(const hands::State& s, HolsterPlate* plate)
{
    if (plate)
    {
        *plate = HolsterPlate{};
    }
    if (!vr_body_anchors.value && !s.gearOnHead)
    {
        return legacyAmmoPouchPosition(s) + crouchShift(s, -1, avatar::crouchPoseShare(s)) +
               flatprocreload::pouchOffset(s.bodyYaw);
    }
    return ammoPouchOn(Carrier{s}, s, avatar::standing(s), plate);
}

GearPositions gearPositions(const hands::State& s, bool withPouch, bool withAmmo)
{
    GearPositions out;
    if (!vr_body_anchors.value && !s.gearOnHead)
    {
        out.holsters  = holsterPositions(s);
        out.pouch     = withPouch ? pouchPosition(s) : glm::vec3{0.f};
        out.ammoPouch = withAmmo ? ammoPouchPosition(s) : glm::vec3{0.f};
        return out;
    }
    const Carrier      carry{s};
    const hands::State standing = avatar::standing(s);
    for (int h = 0; h < HolsterCount; h++)
    {
        out.holsters[h] = followingHolsterPosition(carry, s, standing, static_cast<Holster>(h));
    }
    out.pouch     = withPouch ? pouchOn(carry, standing, nullptr) : glm::vec3{0.f};
    out.ammoPouch = withAmmo ? ammoPouchOn(carry, s, standing, nullptr) : glm::vec3{0.f};
    return out;
}

PouchPlaces pouchPlaces(const hands::State& s, bool withPouch, bool withAmmo)
{
    PouchPlaces out;
    if ((!vr_body_anchors.value && !s.gearOnHead) || !withPouch || !withAmmo) // (one solve or none as it is)
    {
        out.pouch     = withPouch ? pouchPosition(s, &out.pouchPlate) : glm::vec3{0.f};
        out.ammoPouch = withAmmo ? ammoPouchPosition(s, &out.ammoPlate) : glm::vec3{0.f};
        return out;
    }
    const Carrier      carry{s};
    const hands::State standing = avatar::standing(s);
    out.pouch                   = pouchOn(carry, standing, &out.pouchPlate);
    out.ammoPouch               = ammoPouchOn(carry, s, standing, &out.ammoPlate);
    return out;
}

glm::vec3 drawnGearRide(const hands::State& s, GearBob gear)
{
    if (!flatplay::active())
    {
        return glm::vec3{0.f};
    }
    const bool      chest = gear == GearBob::Chest;
    const glm::vec3 ride  = flatplay::bodyRide(s);
    const float     h     = 1.f - CLAMP(0.f, (chest ? vr_flat_chest_bob_h : vr_flat_holster_bob_h).value, 1.f);
    const float     v     = 1.f - CLAMP(0.f, (chest ? vr_flat_chest_bob_v : vr_flat_holster_bob_v).value, 1.f);
    return {ride.x * h, ride.y * h, ride.z * v};
}

float flatHolsterOnThigh()
{
    // (Only where onTheThigh carries them: the body's anchors on, not vr_flat_holster_bob_report's legless pass.)
    return flatplay::active() && mode() >= 3 && vr_body_anchors.value && !legsMoveOff
               ? CLAMP(0.f, vr_flat_holster_on_thigh.value, 1.f)
               : 0.f;
}

glm::vec3 drawnHolsterRide(const hands::State& s, Holster h)
{
    // (flatholsterleg) On the thigh, the hips' ride the drawn body's ride whole, as the thighs do.
    return h == LeftHip || h == RightHip
               ? glm::mix(drawnGearRide(s, GearBob::Belt),
                          flatplay::active() ? flatplay::bodyRide(s) : glm::vec3{0.f},
                          flatHolsterOnThigh())
           : h == LeftUpper || h == RightUpper ? drawnGearRide(s, GearBob::Chest)
                                               : glm::vec3{0.f};
}

glm::vec3 chestAnchor(const hands::State& s, const glm::vec3& offsets)
{
    if (!vr_body_anchors.value)
    {
        return hands::bodyAnchor(s, offsets);
    }

    return avatar::Follower{s}(avatar::Part::Chest, hands::bodyAnchor(avatar::standing(s), offsets));
}

Hotspot holsterHotspot(Holster holster)
{
    constexpr Hotspot hotspots[HolsterCount] = {HS_LEFT_SHOULDER_HOLSTER,
                                                HS_RIGHT_SHOULDER_HOLSTER,
                                                HS_LEFT_HIP_HOLSTER,
                                                HS_RIGHT_HIP_HOLSTER,
                                                HS_LEFT_UPPER_HOLSTER,
                                                HS_RIGHT_UPPER_HOLSTER};
    return hotspots[holster];
}

namespace
{

// Debug > Views > Log Body Heights (vr_debug_body_heights): when it prints next (vr_gametime).
double heightsLogAt = -1.0;

// Twice a second: metres above the body's floor (the room's metres, the head's), each leg's straightness (hip to ankle
// over the leg's length: 1 straight), the belt's gear from the pelvis.
void logHeights(const hands::State& s)
{
    if (!vr_debug_body_heights.value)
    {
        heightsLogAt = -1.0;
        return;
    }
    if (vr_gametime < heightsLogAt)
    {
        return;
    }
    heightsLogAt               = vr_gametime + 0.5;
    const float         m2u    = units::metresToUnits();
    const float         floorZ = s.head.z - s.headHeight * m2u;
    const auto          h      = [&](const glm::vec3& p) { return (p.z - floorZ) / m2u; };
    const avatar::Torso t      = avatar::torso(s);
    const float         pelvis = h(t.pelvis.pos);
    float               knee[2]{}, ankle[2]{}, straight[2]{};
    avatar::Skeleton    sk;
    const bool          legs = avatar::skeleton(sk) && sk.legs;
    for (int side = 0; legs && side < 2; side++)
    {
        knee[side]      = h(sk.knee[side]);
        ankle[side]     = h(sk.ankle[side]);
        const float len = glm::distance(sk.hip[side], sk.knee[side]) + glm::distance(sk.knee[side], sk.ankle[side]);
        straight[side]  = len > 0.f ? glm::distance(sk.hip[side], sk.ankle[side]) / len : 0.f;
    }
    const HolsterPositions hp    = holsterPositions(s);
    const float            pouch = h(ammoPouchPosition(s)), hip = h(hp[RightHip]);
    Con_Printf(
        "body heights: t %.1f eye %.3f cal %.3f learnt %.3f crouch %.2f pelvis %.3f knees %.3f %.3f ankles %.3f %.3f "
        "straight %.3f %.3f pouch %.3f (%+.3f) hip %.3f (%+.3f) grenade %.3f chest %.3f (%+.3f)\n",
        vr_gametime,
        s.headHeight,
        units::eyeHeight(),
        s.standingHeight,
        s.crouchRatio,
        pelvis,
        knee[0],
        knee[1],
        ankle[0],
        ankle[1],
        straight[0],
        straight[1],
        pouch,
        pouch - pelvis,
        hip,
        hip - pelvis,
        h(pouchPosition(s)),
        h(hp[RightUpper]),
        h(hp[RightUpper]) - h(t.chest.pos));
}

} // namespace

void queueDebug(const hands::State& s)
{
    if (!s.valid)
    {
        return;
    }
    logHeights(s);
    zones::queueDebug(s); // (vr_holster_zones_show)

    // Each zone also on the body's mirror image while a menu page tweaks the body (vr_bodyclone.cpp), at the same place
    // on it.
    glm::mat4  mirror;
    const bool cloned = bodyclone::mirror(mirror);
    const auto mark   = [&](const glm::vec3& p, float size, const glm::vec4& color)
    {
        lines::point(p, size, color);
        if (cloned)
        {
            lines::point(glm::vec3{mirror * glm::vec4{p, 1.f}}, size, color);
        }
    };

    const cvar_t* shown[HolsterCount] = {&vr_show_shoulder_holsters,
                                         &vr_show_shoulder_holsters,
                                         &vr_show_hip_holsters,
                                         &vr_show_hip_holsters,
                                         &vr_show_upper_holsters,
                                         &vr_show_upper_holsters};
    // Options > Holster Calibration: the pair whose slider is chosen, shown while it is.
    const cvar_t* chosen     = menu::selectedSetting();
    const auto    pairChosen = [chosen](const cvar_t& x, const cvar_t& y, const cvar_t& z)
    { return chosen && (chosen == &x || chosen == &y || chosen == &z); };
    const bool back  = pairChosen(vr_menu_holster_back_x, vr_menu_holster_back_y, vr_menu_holster_back_z);
    const bool hip   = pairChosen(vr_menu_holster_hip_x, vr_menu_holster_hip_y, vr_menu_holster_hip_z);
    const bool chest = pairChosen(vr_menu_holster_chest_x, vr_menu_holster_chest_y, vr_menu_holster_chest_z);
    const bool calibrating[HolsterCount] = {back, back, hip, hip, chest, chest};

    for (int h = 0; h < HolsterCount; h++)
    {
        if (!shown[h]->value && !calibrating[h])
        {
            continue;
        }

        const auto      holster = static_cast<Holster>(h);
        const int       hs      = holsterHotspot(holster);
        const bool      hovered = s.hotspot[HAND_OFF] == hs || s.hotspot[HAND_MAIN] == hs;
        const glm::vec4 color   = hovered ? glm::vec4{0.2f, 1.f, 0.2f, 0.35f} : glm::vec4{1.f, 0.9f, 0.2f, 0.25f};
        mark(holsterPosition(s, holster), threshold(holster) * 2.f, color);
    }

    if (vr_show_grenade_pouch.value && pouchEnabled())
    {
        const bool      hovered = s.hotspot[HAND_OFF] == HS_GRENADE_POUCH || s.hotspot[HAND_MAIN] == HS_GRENADE_POUCH;
        const glm::vec4 color   = hovered ? glm::vec4{0.2f, 1.f, 0.2f, 0.35f} : glm::vec4{1.f, 0.9f, 0.2f, 0.25f};
        mark(pouchPosition(s), pouchReach() * 2.f, color);
    }
    // (Holster Calibration's Ammo Pouch rows show it while one is chosen, as the holsters' rows do theirs.)
    if ((vr_show_grenade_pouch.value ||
         pairChosen(vr_menu_holster_pouch_x, vr_menu_holster_pouch_y, vr_menu_holster_pouch_z)) &&
        ammoPouchEnabled())
    {
        const bool      hovered = s.hotspot[HAND_OFF] == HS_AMMO_POUCH || s.hotspot[HAND_MAIN] == HS_AMMO_POUCH;
        const glm::vec4 color   = hovered ? glm::vec4{0.2f, 1.f, 0.2f, 0.35f} : glm::vec4{1.f, 0.9f, 0.2f, 0.25f};
        mark(ammoPouchPosition(s), ammoPouchReach() * 2.f, color);
    }

    if (vr_show_virtual_stock.value)
    {
        glm::vec3 shoulder{vr_shoulder_offset_x.value, vr_shoulder_offset_y.value, vr_shoulder_offset_z.value};
        for (int side = 0; side < 2; side++)
        {
            const glm::vec3 pos = chestAnchor(s, shoulder);
            mark(pos, vr_virtual_stock_thresh.value * 2.f, {0.3f, 0.6f, 1.f, 0.25f});
            shoulder.y = -shoulder.y;
        }
    }
}

void flatHolsterBobReport_f()
{
    const hands::State& s = hands::current();
    if (!s.valid)
    {
        Con_Printf("holsterbob: no hands yet\n");
        return;
    }
    const HolsterPositions moved      = holsterPositions(s);
    const glm::vec3        movedPouch = ammoPouchPosition(s);
    legsMoveOff                       = true;
    const HolsterPositions still      = holsterPositions(s);
    const glm::vec3        stillPouch = ammoPouchPosition(s);
    legsMoveOff                       = false;
    // Across (horizontal) and up and down: the legs' move of each (flatLegMove's split), world units.
    const auto split  = [](const glm::vec3& d) { return glm::vec2{glm::length(glm::vec2{d.x, d.y}), za::abs(d.z)}; };
    const glm::vec2 l = split(moved[LeftHip] - still[LeftHip]), r = split(moved[RightHip] - still[RightHip]);
    const glm::vec2 p = split(movedPouch - stillPouch);
    Con_Printf(
        "holsterbob: lhip h %.3f v %.3f rhip h %.3f v %.3f pouch h %.3f v %.3f (flat %d, bob_h %g bob_v %g, "
        "speed %.0f)\n",
        l.x,
        l.y,
        r.x,
        r.y,
        p.x,
        p.y,
        flatplay::active() ? 1 : 0,
        vr_flat_holster_bob_h.value,
        vr_flat_holster_bob_v.value,
        glm::length(glm::vec2{cl.velocity[0], cl.velocity[1]}));
    // The pouch as drawn off the drawn eye (flatfix4, his words 2026-11-28 item 1: what he sees move on the screen), in
    // the body's facing: forward, right, up (world units). A test takes each one's range over a walk.
    glm::vec3 fwd, right, up;
    hands::angleVectors({0.f, s.bodyYaw, 0.f}, fwd, right, up);
    const glm::vec3 d = movedPouch + drawnGearRide(s) - flycam::eyeOrg();
    Con_Printf("holsterbob: pouchcam %.3f %.3f %.3f\n", glm::dot(d, fwd), glm::dot(d, right), glm::dot(d, up));
    // (flatfix5) The right chest holster the same way, by the chest's sliders (vr_flat_chest_bob_h / _v).
    const glm::vec3 c = moved[RightUpper] + drawnHolsterRide(s, RightUpper) - flycam::eyeOrg();
    Con_Printf("holsterbob: chestcam %.3f %.3f %.3f (chest_h %g chest_v %g)\n",
               glm::dot(c, fwd),
               glm::dot(c, right),
               glm::dot(c, up),
               vr_flat_chest_bob_h.value,
               vr_flat_chest_bob_v.value);
    // (beltgear, his decision 2026-12-07: in flat-screen play they stay on the belt and follow its motions) The pouch
    // off the drawn pelvis bone and the right chest holster off the drawn chest bone, in that bone's own axes (along
    // it, side, forward): still while they ride the drawn belt and chest (walk sway, stride, crouch). The body as last
    // posed, moved to under this state's drawn head (skeletonUnder leaves the trunk's frames where they were posed).
    avatar::Skeleton sk;
    if (flatplay::onBody() && avatar::skeleton(sk))
    {
        const glm::vec3 move = s.head + flatplay::bodyRide(s) - sk.head;
        const glm::vec3 b = glm::transpose(sk.pelvisFrame.rot) * (movedPouch + drawnGearRide(s) - sk.pelvisFrame.pos - move);
        const glm::vec3 k = glm::transpose(sk.chestFrame.rot) * (c + flycam::eyeOrg() - sk.chestFrame.pos - move);
        Con_Printf("holsterbob: pouchbelt %.3f %.3f %.3f chestbody %.3f %.3f %.3f\n", b.x, b.y, b.z, k.x, k.y, k.z);
    }
}

void crouchReport_f()
{
    const hands::State& s = hands::current();
    if (!s.valid)
    {
        Con_Printf("vr_body_crouch_report: no hands yet\n");
        return;
    }
    glm::vec3 fwd, right, up;
    hands::angleVectors({0.f, s.bodyYaw, 0.f}, fwd, right, up);
    // Units from the eyes in the body's facing: forward, right, up.
    const auto rel = [&](const glm::vec3& p)
    {
        const glm::vec3 d = p - s.head;
        return glm::vec3{glm::dot(d, fwd), glm::dot(d, right), glm::dot(d, up)};
    };
    const avatar::Torso t      = avatar::torso(s);
    const glm::vec3     pelvis = rel(t.pelvis.pos), chest = rel(t.chest.pos);
    const glm::vec3     spine = t.chest.rot[0];
    Con_Printf("crouch pose: share %.3f (crouchRatio %.2f, head %.3f m; preview %g strength %g curve %g)\n",
               t.crouchPose,
               s.crouchRatio,
               s.headHeight,
               vr_body_crouch_preview.value,
               vr_body_crouch_pose_strength.value,
               vr_body_crouch_pose_curve.value);
    Con_Printf("crouch torso: pelvis %.2f %.2f %.2f chest %.2f %.2f %.2f chest lean %.1f deg\n",
               pelvis.x,
               pelvis.y,
               pelvis.z,
               chest.x,
               chest.y,
               chest.z,
               glm::degrees(za::atan2(glm::dot(spine, fwd), glm::dot(spine, up))));
    if (avatar::Skeleton sk; avatar::skeleton(sk))
    {
        const glm::vec3 l = rel(sk.shoulder[HAND_OFF]), r = rel(sk.shoulder[HAND_MAIN]);
        const glm::vec3 le = rel(sk.elbow[HAND_OFF]), re = rel(sk.elbow[HAND_MAIN]);
        Con_Printf("crouch arms: shoulders %.2f %.2f %.2f / %.2f %.2f %.2f elbows %.2f %.2f %.2f / %.2f %.2f %.2f\n",
                   l.x,
                   l.y,
                   l.z,
                   r.x,
                   r.y,
                   r.z,
                   le.x,
                   le.y,
                   le.z,
                   re.x,
                   re.y,
                   re.z);
    }
    const HolsterPositions       h                   = holsterPositions(s);
    static constexpr const char* names[HolsterCount] = {"lshoulder", "rshoulder", "lhip", "rhip", "lupper", "rupper"};
    for (int i = 0; i < HolsterCount; i++)
    {
        const glm::vec3 v = rel(h[i]);
        Con_Printf("crouch holster %s %.2f %.2f %.2f\n", names[i], v.x, v.y, v.z);
    }
    const glm::vec3 a = rel(ammoPouchPosition(s));
    Con_Printf("crouch holster pouch %.2f %.2f %.2f\n", a.x, a.y, a.z);
    // How far out of the player's torso each piece of gear the hands reach for is, drawn body or not (the torso's ring
    // there, as outOfTheTorso: 1 on its surface, under 1 inside the player, where a real hand can't go).
    const hands::State st   = avatar::standing(s);
    const auto         ring = [&](bool hipRing, const glm::vec3& p)
    {
        const glm::vec2 r = torsoRing(torsoShape(), hipRing);
        const float     x = glm::dot(p - st.head, fwd) - torsoShape().axis, y = glm::dot(p - st.head, right);
        return za::sqrt((x / r.x) * (x / r.x) + (y / r.y) * (y / r.y));
    };
    Con_Printf("gear ring: body %d lhip %.2f rhip %.2f lupper %.2f rupper %.2f ammo %.2f grenade %.2f\n",
               mode(),
               ring(true, h[LeftHip]),
               ring(true, h[RightHip]),
               ring(false, h[LeftUpper]),
               ring(false, h[RightUpper]),
               ring(true, ammoPouchPosition(s)),
               ring(true, pouchPosition(s)));
}

void updateHotspots(hands::State& s)
{
    const bool withPouch = pouchEnabled();
    // (proneroll: lying belly down in a headset the pouch is under the belly: out of reach, no reloading from it.)
    const bool          withAmmo = ammoPouchEnabled() && !proneroll::pouchBlocked();
    const GearPositions gear     = gearPositions(s, withPouch, withAmmo);
    for (int hand = 0; hand < HAND_COUNT; hand++)
    {
        s.hotspot[hand] = hotspot(s, hand, gear.holsters, withPouch ? &gear.pouch : nullptr, withAmmo ? &gear.ammoPouch : nullptr);
        // (reloadstudio6: a procedural reload's take key at the pouch, played to its end, is at the pouch whatever its
        // zone says: the keys put it there, flatprocreload::takesAtPouch.)
        if (withAmmo && flatprocreload::takesAtPouch(hand))
        {
            s.hotspot[hand] = HS_AMMO_POUCH;
        }
    }
}

bool standingHolsters(const hands::State& s, StandingHolsters& out)
{
    out = StandingHolsters{};
    if (!s.valid)
    {
        return false;
    }
    // (followingHolsterPosition's standing place and plate, without the Follower: in the standing parts' frames instead)
    const hands::State  standing = avatar::standing(s);
    const avatar::Torso ref      = avatar::torso(standing, false);
    const float         m2w      = za::max(torsoShape().m2w, 1e-3f);
    for (int h = 0; h < HolsterCount; h++)
    {
        const auto holster = static_cast<Holster>(h);
        const bool hip     = holster == LeftHip || holster == RightHip;
        const glm::vec3 pos = onTheBody(standing, holster, fitToBody(standing, legacyHolsterPosition(standing, holster), hip));
        const avatar::Frame& f      = hip ? ref.pelvis : ref.chest;
        const glm::mat3      toPart = glm::transpose(f.rot);
        // Match followingHolsterPosition's standing shift (flat chest or seated layout). It moves
        // the pivot, leaving the surface normal and clearance at the original plate.
        out.at[h] = toPart * (pos + crouchShift(standing, holster, 0.f) - f.pos) / m2w;
        if (isOnTheBody(holster))
        {
            const HolsterPlate p = plateOnTheBody(standing, holster, pos);
            out.plate[h]         = {toPart * p.out, toPart * p.up, p.clearance / m2w};
        }
    }
    return true;
}

float gearYaw(const hands::State& s)
{
    return s.gearOnHead ? s.gearYaw : s.bodyYaw;
}

namespace
{

testkit::Tally gearAnchorTest; // seat-shared: vr_gear_anchor_test's tally (one test at a time)

void gearCheck(bool ok, const char* what, float value, float limit)
{
    gearAnchorTest.check(ok);
    Con_Printf("vr_gear_anchor_test: %s %s (%.2f, limit %.2f)\n", ok ? "PASS" : "FAIL", what, value, limit);
}

constexpr int GEAR_COUNT = HolsterCount + 2; // the holsters, the grenade pouch, the ammo pouch

// Every holster and pouch for `s`: in the world, or (`fromHead`) off the head in the gear's yaw (forward, right, up).
[[nodiscard]] za::Array<glm::vec3, GEAR_COUNT> gearPlaces(const hands::State& s, bool fromHead)
{
    za::Array<glm::vec3, GEAR_COUNT> out{};
    const HolsterPositions           hp = holsterPositions(s);
    for (int h = 0; h < HolsterCount; h++)
    {
        out[static_cast<za::SizeT>(h)] = hp[static_cast<za::SizeT>(h)];
    }
    out[HolsterCount]     = pouchPosition(s);
    out[HolsterCount + 1] = ammoPouchPosition(s);
    if (fromHead)
    {
        glm::vec3 fwd, right, up;
        hands::angleVectors({0.f, gearYaw(s), 0.f}, fwd, right, up);
        for (glm::vec3& p : out)
        {
            const glm::vec3 d = p - s.head;
            p                 = {glm::dot(d, fwd), glm::dot(d, right), d.z};
        }
    }
    return out;
}

[[nodiscard]] float gearMostOff(const za::Array<glm::vec3, GEAR_COUNT>& a, const za::Array<glm::vec3, GEAR_COUNT>& b)
{
    float most = 0.f;
    for (za::SizeT i = 0; i < a.size(); i++)
    {
        most = za::max(most, glm::distance(a[i], b[i]));
    }
    return most;
}

void gearStill(const hands::State& live)
{
    hands::State s                              = live;
    s.gearOnHead                                = true;
    const float                            m2u  = units::metresToUnits();
    const za::Array<glm::vec3, GEAR_COUNT> base = gearPlaces(s, true);
    glm::vec3                              fwd, right, up;
    hands::angleVectors({0.f, s.bodyYaw, 0.f}, fwd, right, up);

    // Leant 30 degrees forward from the hips (0.6 m of trunk), the head level; the hips turned 45; walked 100 units.
    const float trunk = 0.6f * m2u;
    const auto  lean  = [&](hands::State& t)
    {
        const glm::vec3 ahead = fwd * (za::sin(glm::radians(30.f)) * trunk);
        const float     drop  = (1.f - za::cos(glm::radians(30.f))) * trunk;
        t.head += ahead - glm::vec3{0.f, 0.f, drop};
        t.lean += ahead;
        t.headHeight -= drop / m2u;
        t.leanHold = 1.f;
    };
    const auto twist = [](hands::State& t) { t.bodyYaw += 45.f; };
    const auto walk  = [&](hands::State& t)
    {
        const glm::vec3 d = fwd * 80.f + right * 60.f;
        t.head += d;
        t.playerOrigin += d;
        t.spaceOrigin += d;
        t.pos[0] += d;
        t.pos[1] += d;
    };
    const float limit   = 1.f;
    const auto  offHead = [&](const hands::State& t, const char* what)
    {
        const float off = gearMostOff(base, gearPlaces(t, true));
        gearCheck(off <= limit, what, off, limit);
    };
    hands::State t = s;
    lean(t);
    offHead(t, "leant 30 deg: each as far off the head as before");
    t = s;
    twist(t);
    offHead(t, "hips turned 45 deg");
    t = s;
    walk(t);
    offHead(t, "walked 100 units");
    t = s;
    lean(t);
    twist(t);
    walk(t);
    offHead(t, "all three");

    // The head pitched 40 degrees down and rolled 15 about the neck (the eyes swing forward and down): nothing moves.
    t = s;
    glm::vec3 f0, r0, u0, f1, r1, u1;
    hands::angleVectors({0.f, s.headAngles.y, 0.f}, f0, r0, u0);
    t.headAngles = {40.f, s.headAngles.y, 15.f};
    hands::angleVectors(t.headAngles, f1, r1, u1);
    const glm::vec3 swing = ((f1 - f0) * EYES_FROM_NECK_FWD + (u1 - u0) * EYES_FROM_NECK_UP) * m2u;
    t.head += swing;
    t.lean += glm::vec3{swing.x, swing.y, 0.f}; // (the lean: the head's offset from the box, as the hands update has it)
    t.headHeight += swing.z / m2u;
    const float pitched = gearMostOff(gearPlaces(s, false), gearPlaces(t, false));
    gearCheck(pitched <= limit, "head pitched 40 and rolled 15: none moved (world)", pitched, limit);

    // Body mode for contrast: the hips' turn carries them (else the test above proves nothing).
    s.gearOnHead = false;
    t            = s;
    twist(t);
    const float bodyTurn = gearMostOff(gearPlaces(s, false), gearPlaces(t, false));
    gearCheck(bodyTurn > 4.f, "Body mode: the hips' turn moves them", bodyTurn, 4.f);
}

// (swimpouch) Your real belt and chest: the gear as Equipment Anchor Headset places it, facing the body's yaw (its
// offset from the headset as the standing body has it), against which the body's gear is measured.
[[nodiscard]] hands::State realBelt(const hands::State& s)
{
    hands::State h = s;
    h.gearOnHead   = true;
    h.gearYaw      = s.bodyYaw;
    return h;
}

constexpr const char* GEAR_NAMES[GEAR_COUNT] = {"lshoulder", "rshoulder", "lhip", "rhip", "lupper", "rupper", "grenade", "ammo"};

} // namespace

void gearSwimReport_f()
{
    const hands::State& cur = hands::current();
    if (!cur.valid)
    {
        Con_Printf("gear_swim: no hands yet\n");
        return;
    }
    hands::State s                                = cur;
    s.gearOnHead                                  = false;
    const za::Array<glm::vec3, GEAR_COUNT> body   = gearPlaces(s, false);
    const za::Array<glm::vec3, GEAR_COUNT> real   = gearPlaces(realBelt(s), false);
    const float                            angle  = avatar::ownPitchAngle();
    const float                            untilt = avatar::gearSwimUntilt();
    // Short lines (the console wraps long ones; the tests grep them): u the setting, a the pitch, x the degrees of it
    // the gear ignores, h the head's height (m); then units from the real belt: am the ammo pouch, gr the grenade
    // pouch, lh rh the hips, lu ru the chest, ls rs the shoulders.
    const auto off = [&](int i)
    { return glm::distance(body[static_cast<za::SizeT>(i)], real[static_cast<za::SizeT>(i)]); };
    const char* tag = Cmd_Argc() >= 2 ? Cmd_Argv(1) : "-";
    Con_Printf("gear_swim: %s u %g a %.1f x %.1f h %.2f am %.2f gr %.2f lh %.2f rh %.2f lu %.2f ru %.2f ls %.2f rs %.2f\n",
               tag,
               vr_gear_swim_upright.value,
               angle,
               untilt,
               s.headHeight,
               off(HolsterCount + 1),
               off(HolsterCount),
               off(LeftHip),
               off(RightHip),
               off(LeftUpper),
               off(RightUpper),
               off(LeftShoulder),
               off(RightShoulder));
    glm::vec3 fwd, right, up;
    hands::angleVectors({0.f, s.bodyYaw, 0.f}, fwd, right, up);
    const glm::vec3 d = body[HolsterCount + 1] - s.head;
    Con_Printf("gear_swim_eye: %s ammo from the eye fwd %.2f up %.2f\n", tag, glm::dot(d, fwd), d.z);
}

// vr_gear_swim_test (swimpouch): your body's pitch set as swimming's (avatar::SwimTiltProbe) where you stand: with
// vr_gear_swim_upright on, every holster and pouch stays where the upright body has it (your real belt and chest); off,
// exactly as with no upright share (the old placement), the ammo pouch well off; half the share about half the move;
// Equipment Anchor Headset the same either way; the share's ease in and out. Prints "vr_gear_swim_test: N passed, M failed".
void gearSwimTest_f()
{
    constexpr const char* NAME = "vr_gear_swim_test";
    testkit::Tally        t;
    char                  what[256];
    const auto            check = [&](bool ok, const char* fmt, auto... args)
    {
        snprintf(what, sizeof(what), fmt, args...);
        if (t.check(ok, NAME, what))
        {
            Con_Printf("%s: PASS %s\n", NAME, what);
        }
    };
    const hands::State& cur = hands::current();
    if (!cur.valid || flatplay::active() || cur.headHeight < 0.5f)
    {
        check(false, "%s", "a headset's hands, standing (VR only)");
        t.verdict(NAME);
        return;
    }
    hands::State s    = cur;
    s.gearOnHead      = false;
    const float wasOn = vr_gear_swim_upright.value;
    const auto  at    = [&](float angle, float upright, bool on, const hands::State& st)
    {
        Cvar_SetValueQuick(&vr_gear_swim_upright, on ? 1.f : 0.f);
        const avatar::SwimTiltProbe probe(angle, upright);
        return gearPlaces(st, false);
    };
    constexpr float ANGLE    = 45.f;
    const auto      upright0 = at(0.f, 1.f, true, s);
    const auto      on       = at(ANGLE, 1.f, true, s);
    const auto      off      = at(ANGLE, 1.f, false, s);
    const auto      share0   = at(ANGLE, 0.f, true, s);
    const auto      half     = at(ANGLE, 0.5f, true, s);
    const auto      real     = gearPlaces(realBelt(s), false);
    constexpr int   AMMO     = HolsterCount + 1;

    for (int i = 0; i < GEAR_COUNT; i++)
    {
        const auto  k = static_cast<za::SizeT>(i);
        const float d = glm::distance(on[k], upright0[k]);
        check(d <= 0.5f, "on, tilted %.0f: %s %.2f units from the upright body's (<= 0.5)", ANGLE, GEAR_NAMES[i], d);
    }
    const float onReal = glm::distance(on[AMMO], real[AMMO]), uprightReal = glm::distance(upright0[AMMO], real[AMMO]);
    check(onReal <= uprightReal + 0.5f, "on: the ammo pouch %.2f units from the real belt (upright %.2f)", onReal, uprightReal);
    const float offMove = glm::distance(off[AMMO], upright0[AMMO]);
    check(offMove >= 6.f, "off: the ammo pouch rides the tilt, %.2f units off the upright place (>= 6)", offMove);
    check(gearMostOff(off, share0) == 0.f,
          "off: exactly the old placement (no upright share), most off %g",
          gearMostOff(off, share0));
    const float halfMove = glm::distance(half[AMMO], upright0[AMMO]);
    check(halfMove >= 0.35f * offMove && halfMove <= 0.65f * offMove,
          "upright share 0.5: the pouch %.2f units off (about half of %.2f)",
          halfMove,
          offMove);

    // Equipment Anchor Headset: the same on, off and upright.
    const hands::State head    = realBelt(s);
    const float        headOn  = gearMostOff(at(ANGLE, 1.f, true, head), at(0.f, 1.f, true, head));
    const float        headOff = gearMostOff(at(ANGLE, 1.f, false, head), at(0.f, 1.f, true, head));
    check(headOn == 0.f && headOff == 0.f, "Equipment Anchor Headset: untouched (most off %g on, %g off)", headOn, headOff);
    Cvar_SetValueQuick(&vr_gear_swim_upright, wasOn);

    // The share's ease, at 72 frames a second: in over vr_gear_swim_upright_in, out over _out, smooth, within 0 .. 1.
    constexpr float DT   = 1.f / 72.f;
    const auto      ease = [&](bool in, float seconds, float& share, float& rate, float& first, bool& within)
    {
        const int frames = static_cast<int>(seconds * 72.f + 0.5f);
        for (int f = 0; f < frames; f++)
        {
            const float before = share;
            avatar::gearUprightEase(share, rate, in, DT);
            within = within && share >= 0.f && share <= 1.f && (in ? share >= before : share <= before);
            if (f == 0)
            {
                first = za::abs(share - before);
            }
        }
    };
    float share = 0.f, rate = 0.f, first = 0.f;
    bool  within = true;
    ease(true, vr_gear_swim_upright_in.value, share, rate, first, within);
    check(share >= 0.94f && within,
          "in: after %.2f s the share %.3f (>= 0.94, never past 1, never back)",
          vr_gear_swim_upright_in.value,
          share);
    check(vr_gear_swim_upright_in.value <= 0.f || first < 0.1f, "in: the first frame %.3f (a smooth start, < 0.1)", first);
    ease(true, 1.f, share, rate, first, within);
    check(share == 1.f, "in: settled at %g (1)", share);
    ease(false, vr_gear_swim_upright_out.value, share, rate, first, within);
    check(share <= 0.06f && within, "out: after %.2f s the share %.3f (<= 0.06)", vr_gear_swim_upright_out.value, share);
    ease(false, 1.f, share, rate, first, within);
    check(share == 0.f, "out: settled at %g (0)", share);
    t.verdict(NAME);
}

void gearAnchorTest_f()
{
    const char*         part = Cmd_Argc() >= 2 ? Cmd_Argv(1) : "";
    const hands::State& s    = hands::current();
    if (!q_strcasecmp(part, "verdict"))
    {
        gearAnchorTest.verdict("vr_gear_anchor_test");
        gearAnchorTest.reset();
        return;
    }
    if (!s.valid)
    {
        gearCheck(false, "no hands yet", 0.f, 0.f);
        return;
    }
    if (!q_strcasecmp(part, "still"))
    {
        gearCheck(s.gearOnHead, "vr_gear_anchor 1 puts your gear on the head", s.gearOnHead ? 1.f : 0.f, 1.f);
        gearStill(s);
    }
    else if (!q_strcasecmp(part, "mark"))
    {
        torso::gearMark();
        Con_Printf("vr_gear_anchor_test: marked at %.1f\n", torso::gearYawInSpace());
    }
    else if (!q_strcasecmp(part, "flick"))
    {
        const float most = Cmd_Argc() >= 3 ? Q_atof(Cmd_Argv(2)) : vr_gear_anchor_deadzone.value;
        gearCheck(torso::gearSwing() < most, "a glance round: the gear turned less than the deadzone", torso::gearSwing(), most);
    }
    else if (!q_strcasecmp(part, "follow"))
    {
        const float tol = Cmd_Argc() >= 3 ? Q_atof(Cmd_Argv(2)) : 2.f;
        const float off = za::abs(geom::yawDelta(s.gearYaw, s.headAngles.y));
        gearCheck(off <= tol, "facing a way: the gear turned after the head", off, tol);
    }
    else
    {
        Con_Printf("usage: vr_gear_anchor_test still|mark|flick [<max>]|follow [<tol>]|verdict\n");
    }
}

} // namespace qvr::body
