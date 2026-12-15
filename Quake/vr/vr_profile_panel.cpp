// Position the most recent report on the local headset.
#include "q_types.h"
#include "vr_profile.hpp"
#include "vr_profile_panel.hpp"
#include "vr_cvars.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "vr_hands.hpp"
#include "vr_text3d.hpp"
#include "vr_units.hpp"
#include "host.h"
#include "Zancle/Algorithm/Count.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Constants.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Hypot.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Sin.hpp"
namespace qvr::profile
{
void overlay(PanelAnchor& anchor)
{
    const auto& panel = systems::latestPanel();
    if (anchor.generation != panel.generation)
    {
        anchor.generation = panel.generation;
        anchor.placed     = false;
    }
    const int mode = vr_profile_overlay.value != 0.f ? static_cast<int>(vr_profile_overlay.value)
                                                     : (vr_profile.value >= 2.f ? 1 : 0);
    if (!vr_profile_on || mode == 0 || panel.text.empty() || obs::hides(obs::Hide::Debug)) // (OBS recording: vr_obsrec_debug)
    {
        anchor.placed = false;
        return;
    }
    const hands::State& s = hands::current();
    if (!s.valid)
    {
        return;
    }
    const float m2u       = units::metresToUnits();
    const auto  lineCount = static_cast<float>(za::count(panel.text.begin(), panel.text.end(), '\n'));
    if (mode == 1)
    {
        // Over the wrist gadget's hand, facing the head: 4.5 mm characters (at 45 cm, about the gadget's).
        const float charSize = 0.0045f * m2u;
        const glm::vec3 at = s.pos[hands::gadgetHand()] + glm::vec3{0.f, 0.f, 0.06f * m2u + 0.5f * lineCount * charSize};
        const glm::vec3 d     = at - s.head;
        const float     yaw   = za::atan2(d.y, d.x) * 180.f / static_cast<float>(za::piDouble);
        const float     pitch = -za::atan2(d.z, za::hypot(d.x, d.y)) * 180.f / static_cast<float>(za::piDouble);
        text3d::queueOverlay(panel.text, at, glm::vec3{pitch, yaw, 0.f}, charSize / 8.f, panel.bars, 0.8f);
        return;
    }
    // In front: 0.9 m ahead and a little below the eyes, turning after the head once it looks 30 degrees away.
    const float headYaw = s.headAngles.y;
    if (!anchor.placed)
    {
        anchor.yaw    = headYaw;
        anchor.placed = true;
    }
    float off = za::remainder(headYaw - anchor.yaw, 360.f);
    if (za::fabs(off) > 30.f)
    {
        const float step = za::min(za::fabs(off) - 30.f, za::max(1.f, 120.f * static_cast<float>(host_frametime)));
        anchor.yaw += off > 0.f ? step : -step;
    }
    const float     yawRad = anchor.yaw * static_cast<float>(za::piDouble) / 180.f;
    const glm::vec3 dir{za::cos(yawRad), za::sin(yawRad), 0.f};
    const glm::vec3 at       = s.head + dir * (0.9f * m2u) - glm::vec3{0.f, 0.f, 0.12f * m2u};
    const glm::vec3 d        = at - s.head;
    const float     pitch    = -za::atan2(d.z, za::hypot(d.x, d.y)) * 180.f / static_cast<float>(za::piDouble);
    const float     charSize = 0.0095f * m2u; // 9.5 mm at 0.9 m: about the menu's text
    text3d::queueOverlay(panel.text, at, glm::vec3{pitch, anchor.yaw, 0.f}, charSize / 8.f, panel.bars, 0.8f);
}
} // namespace qvr::profile
