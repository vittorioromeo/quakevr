#pragma once
#include "vr_ladders.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Container/Vector.hpp"
#include <glm/trigonometric.hpp>
namespace qvr
{
class SeatCtx;
}
namespace qvr::ladders
{
constexpr float standoff     = 7.f;  // units: the rungs' middle off the wall (vrtutorial's: a hand's room behind them)
constexpr float bracketScale = 0.6f; // a wall bracket's thickness: the rail's times this
// A ladder as drawn and as its brushes are made: where its foot is, the way it faces (out of its wall), its settings.
struct Pose
{
    glm::vec3 foot{0.f};
    float     yaw{0.f};
    Params    p;
};
[[nodiscard]] inline glm::vec3 forwardOf(float yaw)
{
    const float r = glm::radians(yaw);
    return glm::vec3{za::cos(r), za::sin(r), 0.f};
}

[[nodiscard]] inline glm::vec3 leftOf(float yaw)
{
    const float r = glm::radians(yaw);
    return glm::vec3{-za::sin(r), za::cos(r), 0.f};
}

// Half the distance between the rails' middles.
[[nodiscard]] inline float railHalf(const Params& p)
{
    return 0.5f * p.width + 0.5f * p.rail;
}

// Rung k's height over the foot (k from 1): the first 0.8 of a spacing up (vrtutorial's: 16, 36, 56 ... at 20), so a
// flat player's window over his feet (vr_climb.cpp findRungs) holds two at its foot.
[[nodiscard]] inline float rungHeight(const Params& p, int k)
{
    return p.spacing * (static_cast<float>(k) - 0.2f);
}


// Shared by the views of one world. Local servers publish the moving/untextured subset
// directly. Remote servers send the poses because their generated brush models are not in the BSP.
za::Vector<Pose>& tubePoses();
constexpr int     pagePoses = 16, poseBytes = 9 * 4 + 1;
void              presentPreview(const SeatCtx& ctx, const Pose& pose);
} // namespace qvr::ladders
