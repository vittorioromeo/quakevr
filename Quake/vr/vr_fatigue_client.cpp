// vr_fatigue_client.cpp -- see vr_fatigue.hpp.

#include "vr_fatigue.hpp"
#include "cvar_type.h"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "tunables/vr_tunables_misc_f.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/constants.hpp>
#include "common.h"
#include "client.h"
#include "console.h"
#include "vr_meleehud.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_protocol.hpp"
#include "vr_units.hpp"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_api_core.h"
#include "vr_api_host.h"


namespace qvr::fatigue
{
namespace
{
constexpr float easeTime = 0.3f; // s the shake takes to come and go (a hold taken or let go, the stamina's whole percent)
constexpr float growth = 1.5f;   // the shake's curve from the threshold to none: gentle at first

struct ShakeState
{
    float  level     = 0.f;
    double levelAt   = -1.0;
    double printedAt = -1.0;
};
seat::PerSeat<ShakeState, seat::Lifetime::Client, seat::Replication::Local> shakes{"stamina tremor"};
ShakeState&                                                                 forView()
{
    return shakes.get(seat::currentCtx({}));
}
[[nodiscard]] bool climbing()
{
    return (cl.protocolflags & PRFL_QUAKEVR) && cls.state == ca_connected && (cl.stats[protocol::STAT_QVR_CLIMB] & 3) != 0;
}

// Smooth noise, -1..1: three sines of a tremor's quickness (5 to 13 Hz), each axis and hand its own.
[[nodiscard]] float tremor(float t, int hand, int axis)
{
    constexpr float freq[3]{5.3f, 8.7f, 12.9f};
    constexpr float share[3]{0.55f, 0.3f, 0.15f};
    float           n = 0.f;
    for (int k = 0; k < 3; k++)
    {
        const float f     = freq[k] * (1.f + 0.061f * static_cast<float>(axis) + 0.113f * static_cast<float>(hand));
        const float phase = 2.1f * static_cast<float>(hand) + 1.37f * static_cast<float>(axis) +
                            0.71f * static_cast<float>(k);
        n += share[k] * za::sin(glm::two_pi<float>() * f * t + phase);
    }
    return n;
}

} // namespace
float staminaLeft()
{
    const meleehud::State st = meleehud::state();
    return st.stamina ? st.left : 1.f;
}

static float shakeLevel(ShakeState& state)
{
    auto& level   = state.level;
    auto& levelAt = state.levelAt;
    if (levelAt == vr_gametime)
    {
        return level;
    }
    float      target = 0.f;
    const bool on     = vr_fatigue_shake.value > 0.f || vr_fatigue_shake_angle.value > 0.f;
    if (on && (vr_fatigue_shake_always.value || climbing()))
    {
        const float from = za::clamp(vr_fatigue_shake_from.value, 0.01f, 1.f);
        const float left = staminaLeft();
        if (left < from)
        {
            target = za::pow(za::clamp((from - left) / from, 0.f, 1.f), growth);
        }
    }
    const float dt = levelAt >= 0.0 ? static_cast<float>(za::clamp(vr_gametime - levelAt, 0.0, 0.25)) : 1.f;
    levelAt        = vr_gametime;
    level          = target + (level - target) * za::exp(-dt / easeTime);
    if (za::fabs(level - target) < 1e-4f)
    {
        level = target;
    }
    return level;
}

float shakeLevel()
{
    return shakeLevel(forView());
}
void shake(int hand, glm::vec3& pos, glm::vec3& angles)
{
    pos               = glm::vec3{0.f};
    angles            = glm::vec3{0.f};
    auto&       state = forView();
    const float lv    = shakeLevel(state);
    if (lv <= 0.f || (hand != 0 && hand != 1))
    {
        return;
    }
    const float t = static_cast<float>(za::fmod(vr_gametime, 1000.0)) * za::max(vr_fatigue_shake_speed.value, 0.f);
    // Now stronger, now weaker (a tired arm's tremor comes in bouts).
    const float bout = lv * (0.75f + 0.25f * za::sin(glm::two_pi<float>() * 0.37f * t + 1.9f * static_cast<float>(hand)));
    const float cm  = za::max(vr_fatigue_shake.value, 0.f) * 0.01f * units::metresToUnits() * bout;
    const float deg = za::max(vr_fatigue_shake_angle.value, 0.f) * bout;
    pos             = glm::vec3{tremor(t, hand, 0), tremor(t, hand, 1), tremor(t, hand, 2)} * cm;
    angles          = glm::vec3{tremor(t, hand, 3), tremor(t, hand, 4), tremor(t, hand, 5)} * deg;
    auto& printedAt = state.printedAt;
    if (vr_debug_fatigue.value && hand == 1 && vr_gametime - printedAt >= 0.25)
    {
        printedAt = vr_gametime;
        Con_Printf("fatigue: stamina %.2f shake %.3f (bout %.3f) main off %.3f cm %.3f deg%s\n",
                   staminaLeft(),
                   lv,
                   bout,
                   glm::length(pos) / units::metresToUnits() * 100.f,
                   glm::length(angles),
                   climbing() ? " climbing" : "");
    }
}

} // namespace qvr::fatigue
