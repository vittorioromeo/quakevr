#include "q_types.h"
#include "keys_seat.h"
#include "vr_framestep.hpp"
#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_items.h"
#include "sys.h"
#include "common.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "progs.h"
#include "console.h"
#include "vid.h"
#include "render.h"
#include "q_sound.h"
#include "client.h"
#include "host.h"
#include "vr_lighter_pose.hpp"
#include "vr_lighter.hpp"
#include "vr_magholster.hpp"
#include "vr_avatar.hpp"
#include "vr_coil.hpp"
#include "vr_flatplay.hpp"
#include "vr_gfx.hpp"
#include "vr_grip.hpp"
#include "vr_seat.hpp"
#include "vr_units.hpp"
#include "cvars/vr_cvars_flashlight.hpp"
#include "cvars/vr_cvars_lighter.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Fabs.hpp"

namespace qvr::lighterpose
{
namespace
{
constexpr glm::vec3 bottom{0.f, 0.f, -1.3f};
struct Chain
{
    coil::Cord                cord;
    za::Vector<gfx::TubeRing> rings;
    gfx::TubeBatch            batch;
    int                       sides{};
    int                       updated{-1};
    int                       built{-1};
};

Chain& chain()
{
    return seat::part<Chain>(seat::current(), seat::Part::LighterPose);
}

float sideSign()
{
    const bool right = vr_lighter_side.value < 0.f ? vr_flashlight_side.value == 0.f : vr_lighter_side.value != 0.f;
    return right ? -1.f : 1.f;
}

glm::mat3 beltFrame(const avatar::Torso& torso)
{
    const glm::vec3 up = torso.pelvis.rot[0], fwd = torso.pelvis.rot[2];
    return {fwd, glm::cross(up, fwd), up};
}

// Align the clip with the torch's belt line and mirror its side unless explicitly overridden.
// The clip sits at the bottom of the case. Its broad face points away from the torso.
void mount(const hands::State& s, glm::vec3& origin, glm::quat& rot)
{
    const avatar::Torso torso = avatar::drawnTorso(s);
    const glm::mat3     axes  = beltFrame(torso);
    const float         side  = sideSign();
    const float         depth = avatar::buildShape(avatar::bodyBuild()).belt;
    const float         m2w   = units::metresToUnits() * units::bodyScale();
    const glm::vec3     offset{0.11f * depth + 0.0025f + vr_lighter_forward.value +
                                   (view::playerArmourShown() ? vr_lighter_armor_forward.value : 0.f),
                               side * (0.09f + vr_lighter_out.value),
                               0.1f + vr_lighter_up.value + vr_body_belt_up.value};
    const glm::vec3     clip = torso.pelvis.pos + axes * offset * m2w + axes[0] * (0.34f * lighter::scale());
    rot                      = glm::normalize(
        glm::quat_cast(axes) * glm::angleAxis(glm::radians(vr_lighter_yaw.value * side), glm::vec3{0.f, 0.f, 1.f}) *
        glm::angleAxis(glm::radians(-za::clamp(vr_lighter_tilt.value, -90.f, 90.f)), glm::vec3{0.f, 1.f, 0.f}) *
        glm::angleAxis(glm::radians(vr_lighter_roll.value * side), glm::vec3{1.f, 0.f, 0.f}));
    origin = clip - rot * bottom * lighter::scale();
}

void inHand(const hands::State& s, int hand, glm::vec3& origin, glm::quat& rot)
{
    glm::vec3 fwd, right, up;
    hands::angleVectors(s.rot[hand], fwd, right, up);
    const float           mirror = hand == HAND_OFF ? -1.f : 1.f;
    const glm::mat3       axes{fwd, -right, up};
    const grip::HandFrame gripFrame = grip::handFrame(hand, hand == HAND_OFF, true);
    // The flat wrist faces forward. Turn the case within the palm so its
    // open lid clears the player's view of the wick.
    const glm::vec3 z    = glm::normalize(axes * gripFrame.channelDir);
    const glm::vec3 y    = glm::normalize(glm::cross(z, -right));
    const glm::quat base = glm::quat_cast(glm::mat3{glm::cross(y, z), y, z});
    rot                  = glm::normalize(
        glm::angleAxis(glm::radians((vr_lighter_hand_yaw.value - (flatplay::active() ? 37.f : 0.f)) * mirror), up) *
        glm::angleAxis(glm::radians(vr_lighter_hand_pitch.value), right) *
        glm::angleAxis(glm::radians(vr_lighter_hand_roll.value * mirror), fwd) * base);
    const glm::vec3 cm{vr_lighter_hand_x.value, mirror * vr_lighter_hand_y.value, vr_lighter_hand_z.value};
    origin = s.pos[hand] + axes * (gripFrame.channelPoint + cm * (0.01f * units::metresToUnits())) +
             rot * glm::vec3{0.f, 0.f, 0.65f * lighter::scale()};
}

glm::vec3 modelAngles(const glm::quat& rot)
{
    const glm::mat3 m = glm::mat3_cast(rot);
    const glm::vec3 a = hands::anglesFromVectors(m[0], m[2]);
    return {-a.x, a.y, a.z};
}
} // namespace

bool pose(const hands::State& s, glm::vec3& origin, glm::quat& rot)
{
    if (!lighter::enabled() || !s.valid || cl.stats[STAT_HEALTH] <= 0 || cl.intermission)
        return false;
    if (lighter::loosePose(origin, rot))
        return true;
    if (const int h = lighter::heldHand(); h >= 0)
        inHand(s, h, origin, rot);
    else
        mount(s, origin, rot);
    return true;
}

glm::vec3 atClip(const hands::State& s, int hand)
{
    glm::vec3 clip;
    glm::quat turn;
    mount(s, clip, turn);
    return clip + turn * glm::vec3{1.1f, 0.f, 0.7f} * lighter::scale() -
           turn * grip::handFrame(hand, hand == HAND_OFF, true).channelPoint;
}

glm::vec3 flameInHand(const hands::State& s, int hand)
{
    glm::vec3 at;
    glm::quat turn;
    inHand(s, hand, at, turn);
    return at + (turn * wickOffset + glm::vec3{0.f, 0.f, 0.45f}) * lighter::scale();
}

bool heldPlace(const hands::State& s, int hand, glm::vec3& origin, glm::vec3& angles)
{
    glm::quat q;
    if (!lighter::held(hand) || !pose(s, origin, q))
        return false;
    angles = modelAngles(q);
    return true;
}

bool fingers(int hand, flashlight::Fingers& out)
{
    if (!lighter::held(hand))
        return false;
    out.manual      = vr_lighter_fingers.value >= 0.5f;
    out.overlap     = za::clamp(vr_lighter_overlap.value, 0.f, 1.f);
    out.thumbAcross = vr_lighter_thumb_across.value;
    out.thumb       = {vr_lighter_thumb_x.value, vr_lighter_thumb_y.value, vr_lighter_thumb_z.value};
    out.curl[0]     = vr_lighter_curl_thumb.value;
    out.curl[1]     = vr_lighter_curl_index.value;
    out.curl[2]     = vr_lighter_curl_middle.value;
    out.curl[3]     = vr_lighter_curl_ring.value;
    out.curl[4]     = vr_lighter_curl_pinky.value;
    out.bias[0]     = vr_lighter_bias_thumb.value;
    out.bias[1]     = vr_lighter_bias_index.value;
    out.bias[2]     = vr_lighter_bias_middle.value;
    out.bias[3]     = vr_lighter_bias_ring.value;
    out.bias[4]     = vr_lighter_bias_pinky.value;
    return true;
}

bool beltSlot(const hands::State& s, flashlight::BeltSlot& out)
{
    if (!lighter::enabled() || !s.valid || flatplay::active())
        return false;
    mount(s, out.middle, out.rot);
    out.tail  = out.middle + out.rot * bottom * lighter::scale();
    out.lens  = out.middle - out.rot * bottom * lighter::scale();
    out.reach = 0.07f * units::metresToUnits() * za::clamp(vr_lighter_grab_range.value, 0.25f, 4.f);
    return true;
}

void setBeltTurn(const hands::State& s, const glm::quat& rot)
{
    if (!s.valid)
        return;
    const glm::mat3 m   = glm::transpose(beltFrame(avatar::drawnTorso(s))) * glm::mat3_cast(rot);
    const auto      set = [](cvar_t& var, float angle)
    {
        const float degrees = ZA_MATH_ROUNDF(glm::degrees(angle) * 2.f) * 0.5f;
        if (za::fabs(var.value - degrees) > 1e-4f)
            Cvar_SetValueQuick(&var, degrees);
    };
    set(vr_lighter_tilt, za::asin(za::clamp(m[0][2], -1.f, 1.f)));
    set(vr_lighter_yaw, sideSign() * za::atan2(m[0][1], m[0][0]));
    set(vr_lighter_roll, sideSign() * za::atan2(m[1][2], m[2][2]));
}

void drawOther(const glm::vec3& origin, const glm::quat& rot, int frame, view::ViewEntity& ve, float scale)
{
    entity_t& e  = ve.ent;
    e.model      = view::viewModel(modelName);
    ve.lastModel = e.model;
    e.lerpflags |= LERP_RESETANIM; // The articulated lid's pose is sampled by the lighter animation.
    e.frame                = za::clamp(frame, 0, 8);
    e.skinnum              = 0;
    e.colormap             = vid.colormap;
    e.alpha                = ENTALPHA_DEFAULT;
    e.scale                = static_cast<byte>(ENTSCALE_ENCODE(scale));
    const glm::vec3 angles = modelAngles(rot);
    for (int i = 0; i < 3; i++)
    {
        e.origin[i] = origin[i];
        e.angles[i] = angles[i];
    }
    ve.mirrored      = false;
    ve.zeroBlend     = 0.f;
    ve.visible       = e.model != nullptr;
    ve.lightMultiply = false;
    ve.lightMod      = glm::vec3{1.f};
}

void setupView(const SeatStep& own, const hands::State& s, view::ViewEntity& ve)
{
    Chain& c  = chain();
    c.updated = host_framecount;
    glm::vec3 p;
    glm::quat q;
    ve.visible = false;
    if (pose(s, p, q))
    {
        drawOther(p, q, lighter::frame(), ve, lighter::scale());
        magholster::highlight(ve, lighter::hovered());
    }
    glm::vec3 belt;
    glm::quat turn;
    mount(s, belt, turn);
    const glm::vec3 anchor = belt + turn * bottom * lighter::scale();
    if (ve.visible)
        magholster::gearMount(magholster::Gear::Lighter,
                              anchor,
                              turn * glm::vec3{1, 0, 0},
                              turn * glm::vec3{0, 0, 1},
                              lighter::scale());
    if (!ve.visible || (lighter::heldHand() < 0 && !lighter::loose()) || vr_lighter_cord.value == 0.f)
    {
        c.cord.hide();
        magholster::gearCord(magholster::Gear::Lighter).hide();
        return;
    }
    const glm::vec3 tail = p + q * bottom * lighter::scale();
    if (vr_lighter_cord.value != 2.f)
    {
        c.cord.hide();
        magholster::gearChain(own, magholster::Gear::Lighter, s, anchor, tail, lighter::loose());
        return;
    }
    magholster::gearCord(magholster::Gear::Lighter).hide();
    const glm::vec3 down{0.f, 0.f, -1.f};
    c.cord.update(anchor, turn * down, tail, q * down, coil::coiled());
}

void drawOpaque()
{
    Chain& c = chain();
    if (c.updated != host_framecount || !c.cord.visible() || !lighter::enabled())
        return;
    if (c.built != host_framecount)
    {
        c.built               = host_framecount;
        const hands::State& s = hands::current();
        c.batch               = c.cord.build(0.5f * (s.eyeOrigin[0] + s.eyeOrigin[1]), c.rings, c.sides)
                                    ? gfx::uploadTube(c.rings)
                                    : gfx::TubeBatch{};
    }
    gfx::drawTube(c.batch, c.sides, c.cord.albedo(), glm::normalize(glm::vec3{0.3f, 0.2f, 1.f}), c.cord.rust(), c.cord.flat());
}
} // namespace qvr::lighterpose
