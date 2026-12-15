#pragma once
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
struct qmodel_s;
namespace qvr::view
{
// propguns (his VR notes 2026-12-04: an open super shotgun prop's bayonet stayed where the shut gun has it; an open
// revolver prop went through walls by its cylinder): a gun's articulated parts posed as its state has them, in its
// model's space, the one table every form reads (a prop's Box3D shape and its attachment, vr_held.cpp, vr_axestick.cpp;
// the drawing: setupSsgParts, setupRevolverParts). The guns with parts that move: the super shotgun's barrels (broken
// open about the hinge), the heavy revolver's crane and cylinder (swung out about the crane's pivot). (The shotgun's
// pump, the nail pistol's slide and a gun's hammer move only while it is fired or worked in a hand: a prop's rest pose
// is the model's; a magazine gun's magazine is its own body piece, seatedMagazine.)
struct GunPart
{
    const char* model{nullptr}; // its model (made in the gun's model space, or placed by turn and at)
    glm::mat3   turn{1.f};      // a point p of its model is the gun model's turn * p + at
    glm::vec3   at{0.f};
    bool        mount{false}; // it carries the attachment mount (the super shotgun's barrels)
};
inline constexpr int maxGunParts = 3;
// The parts of weapon model `gun` posed `open` degrees (the barrels' break, the crane's swing), in `out`; their count,
// 0 when it has none or it is shut (`open` <= 0: drawn as itself).
[[nodiscard]] int gunParts(const qmodel_s* gun, float open, GunPart (&out)[maxGunParts]);
// The degrees a gun with parts is open when its state says open (the super shotgun's vr_reload_ssg_open_angle, the
// revolver's crane swing); 0: no parts.
[[nodiscard]] float gunOpenAngle(const qmodel_s* gun);
} // namespace qvr::view
