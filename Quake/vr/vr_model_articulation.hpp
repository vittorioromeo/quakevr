#pragma once
#include <glm/vec3.hpp>
#include <glm/trigonometric.hpp>
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
namespace view_detail
{
inline constexpr const char* ssgFrameModel   = "progs/vr_ssg_frame_on_v_shot2.mdl";
inline constexpr const char* ssgBarrelsModel = "progs/vr_ssg_barrels_on_v_shot2.mdl";
inline constexpr glm::vec3   ssgHinge{12.6f, 0.f, 3.2f}; // the hinge pin, under the barrels at the receiver's front
inline constexpr const char* rvFrameModel = "progs/v_revolver_frame.mdl";
inline constexpr const char* rvCraneModel = "progs/v_revolver_crane.mdl";
inline constexpr const char* rvCylModel   = "progs/v_revolver_cyl.mdl";
inline constexpr glm::vec3   rvPivot{8.214f, 0.7f, 2.558f}; // the crane's pivot, in the Body's frame
inline constexpr glm::vec3 rvCylInCrane{-4.45f, -0.7f, 3.05f}; // the cylinder's origin (its back face's middle) in the crane's
inline constexpr float rvSwingOut = 95.f; // degrees the crane swings out (the README's swing: -95 about +x)
// A point (or a direction) turned `deg` degrees about +x (+y towards +z).
[[nodiscard]] inline glm::vec3 rvTurnX(const glm::vec3& p, float deg)
{
    const float a = glm::radians(deg);
    const float c = za::cos(a);
    const float s = za::sin(a);
    return {p.x, p.y * c - p.z * s, p.y * s + p.z * c};
}
// A point (or a direction) of the super shotgun's model turned down `deg` degrees about its hinge, as its barrels are.
[[nodiscard]] inline glm::vec3 ssgTurn(const glm::vec3& p, float deg, bool point = true)
{
    const float     a = glm::radians(deg);
    const float     c = za::cos(a);
    const float     s = za::sin(a);
    const glm::vec3 d = point ? p - ssgHinge : p;
    const glm::vec3 r{d.x * c + d.z * s, d.y, -d.x * s + d.z * c};
    return point ? ssgHinge + r : r;
}
} // namespace view_detail
