#pragma once
#include "vr_ragdoll.hpp"
#include <glm/mat3x3.hpp>

namespace qvr::ragdoll
{
// Where cut-off bone `b` of `p` (its head, archive/ROUND21.md "Decapitation") is drawn: shrunk to nothing (neckShrink) about the
// neck, the cut's pivot on the part it was cut from, turned with that part (its normals stay whole: a zero matrix gave the
// triangles from the neck to the chest no normal, and the lighting's NaN bloomed red over the screen); with `rots`/`poss`
// the parts' places (as drawn, or the latest step's). Its vertex `v` (rest space) goes to at + rot * ((v - pivot) * k).
struct Neck
{
    glm::vec3 at{0.f};
    glm::quat rot{1.f, 0.f, 0.f, 0.f};
    glm::vec3 pivot{0.f};
};
inline constexpr float neckShrink = 1e-3f;
[[nodiscard]] Neck neckOf(const Rig& rig, za::U32 cut, float scale, int bone, const glm::quat* rots, const glm::vec3* poss);
[[nodiscard]] bool skin(const NetPose&         pose,
                        za::Vector<glm::vec3>& out,
                        za::Vector<glm::vec3>* normals,
                        const glm::mat3*       aliasCorrection = nullptr,
                        const za::Vector<int>* only            = nullptr);
} // namespace qvr::ragdoll
