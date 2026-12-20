// Shared prediction and simulation rules. No input, rendered pose or server VM access.
#include "vr_flatkick_pose.hpp"
#include "vr_geom.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Tan.hpp"
#include <glm/trigonometric.hpp>

namespace qvr::flatkick
{
namespace pose
{
Times timing(float speed, bool stomp)
{
    const float k = 1.f / (za::clamp(vr_flat_kick_anim_speed.value, 0.25f, 4.f) * za::clamp(speed, 0.1f, 1.f));
    if (stomp)
    {
        return {za::clamp(vr_flat_kick_stomp_raise_time.value, 0.02f, 1.f) * k,
                za::clamp(vr_flat_kick_stomp_time.value, 0.02f, 1.f) * k,
                za::clamp(vr_flat_kick_stomp_settle.value, 0.f, 1.f) * k,
                0.f,
                za::clamp(vr_flat_kick_stomp_recover_time.value, 0.02f, 1.f) * k,
                0.f,
                za::clamp(vr_flat_kick_stomp_hold_time.value, 0.f, 1.f) * k};
    }
    return {za::clamp(vr_flat_kick_chamber_time.value, 0.02f, 1.f) * k,
            za::clamp(vr_flat_kick_extend_time.value, 0.02f, 1.f) * k,
            za::clamp(vr_flat_kick_hold_time.value, 0.f, 1.f) * k,
            za::clamp(vr_flat_kick_retract_time.value, 0.02f, 1.f) * k,
            za::clamp(vr_flat_kick_recover_time.value, 0.02f, 1.f) * k,
            za::clamp(vr_flat_kick_handoff.value, 0.f, 0.8f)};
}

glm::vec3 levelFwdOf(float yawDeg)
{
    const float y = glm::radians(yawDeg);
    return {za::cos(y), za::sin(y), 0.f};
}
int stageAt(const Kick& k, double now)
{
    if (!k.running || !k.stomp)
    {
        return 0;
    }
    const Times w = timing(k.speed, k.stomp);
    const float t = static_cast<float>(now - k.at);
    return t < w.chamber ? 1 : t < w.extendStart() ? 2 : t < w.impact() ? 3 : t < w.recoverStart() ? 4 : 5;
}

float shotTime(const Kick& k, int i)
{
    const Times w             = timing(k.speed, k.stomp);
    const float at[shotCount] = {w.chamber * 0.5f,
                                 w.extendStart(),
                                 w.extendStart() + w.extend * 0.5f,
                                 w.impact(),
                                 w.retractStart() + w.retract * 0.5f,
                                 w.recoverStart() + w.recover * 0.5f};
    return at[za::clamp(i, 0, shotCount - 1)];
}

bool legPose(const Kick& k, Posed& out)
{
    if (!k.running || !k.posedSeen)
    {
        return false;
    }
    out = k.posedLeg;
    return true;
}

} // namespace pose

using namespace pose;
bool stompWanted(float pitch)
{
    return za::clamp(vr_flat_kick_stomp_pitch.value, 0.f, 90.f) < 90.f &&
           geom::yawDelta(pitch, 0.f) >= za::clamp(vr_flat_kick_stomp_pitch.value, 0.f, 90.f);
}

Tilt aimTilt(float frontYaw, float camYaw, float camPitch)
{
    const float share = za::clamp(vr_flat_kick_tilt_share.value, 0.f, 1.f);
    const float down  = za::clamp(vr_flat_kick_tilt_down.value, 0.f, 60.f);
    const float up    = za::clamp(vr_flat_kick_tilt_up.value, 0.f, 60.f);
    const float side  = za::clamp(vr_flat_kick_tilt_yaw.value, 0.f, 60.f);
    // (mpgame: looking up, its own share: 1 follows the camera, the height capped by Aim: Highest, tiltedZ.)
    const float pitch   = geom::yawDelta(camPitch, 0.f);
    const float upShare = za::clamp(vr_flat_kick_tilt_up_share.value, 0.f, 1.f);
    Tilt        t;
    t.pitch = za::clamp((pitch < 0.f ? upShare : share) * pitch, -up, down);
    t.yaw   = za::clamp(share * geom::yawDelta(camYaw, frontYaw), -side, side);
    return t;
}

float aimMax()
{
    return za::clamp(vr_flat_kick_aim_max.value, aimLowest, 80.f);
}

float tiltedZ(float levelZ, float originZ, float bottom, float tiltPitch)
{
    if (tiltPitch == 0.f)
    {
        return levelZ;
    }
    // (The foot's line from the hip, pathReach long, to the level aim plus vr_flat_kick_aim_up, turned by the tilt.)
    const float hip    = originZ - pathHipUnder;
    const float up     = za::clamp(vr_flat_kick_aim_up.value, -24.f, 32.f);
    const float dz     = za::clamp(levelZ + up - hip, -0.6f * pathReach, 0.9f * pathReach);
    const float turned = pathReach * za::sin(za::asin(dz / pathReach) - glm::radians(tiltPitch));
    return za::clamp(hip + za::clamp(turned, -0.6f * pathReach, 0.9f * pathReach) - up, bottom + aimFloor, bottom + aimMax());
}

float stompFromEye(float eye, float pitch)
{
    const float base  = za::clamp(vr_flat_kick_stomp_ahead.value, -16.f, 48.f);
    const float share = za::clamp(vr_flat_kick_stomp_aim_share.value, 0.f, 1.f);
    const float down  = geom::yawDelta(pitch, 0.f); // (degrees down +; 0..360 read as -180..180)
    if (eye <= 0.f || share <= 0.f || down < 5.f)
    {
        return base; // (looking nearly level the crosshair meets no floor near)
    }
    const float cross = za::max(0.f, eye) / za::tan(glm::radians(za::min(down, 89.f)));
    return za::clamp(base + share * (cross - base), -16.f, 48.f);
}

float ownAim(float originZ, float pitch)
{
    // (His standing box, -24..26 (client.cpp PutClientInServer), as the server links it: a unit grown each way.)
    const float bottom = originZ - 25.f;
    const float top    = originZ + 27.f;
    const float level  = za::clamp(bottom + (top - bottom) * za::clamp(vr_flat_kick_aim_own.value, 0.f, 1.f),
                                   bottom + aimLowest,
                                   bottom + aimMax());
    return tiltedZ(level, originZ, bottom, aimTilt(0.f, 0.f, pitch).pitch);
}


} // namespace qvr::flatkick
