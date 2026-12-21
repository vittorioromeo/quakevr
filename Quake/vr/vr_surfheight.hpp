// vr_surfheight.hpp -- the relief of the world's textures on the CPU (bloodrelief): how high the texture stands at a
// point of a face, from a small copy of the heights in its normal map's alpha (VR_KeepHeights, the map
// drawn: an external pack's too). For the blood creeping along the grooves (vr_bloodflow.cpp). Cheap: a walk down the
// map's tree a face, a byte read a point.

#pragma once

#include <glm/vec3.hpp>

struct qmodel_s;

namespace qvr::surfheight
{

struct Face
{
    const unsigned char* heights = nullptr; // 64 x 64, 255 the top
    float                s[4]{}, t[4]{};    // a point's place in them
    float                mean = 1.f;        // their average, 0..1
};

// The face of `world` that `p` lies on, facing `normal`. False: none there (a carved wall, a door), or a flat texture.
[[nodiscard]] bool faceAt(const qmodel_s* world, const glm::vec3& p, const glm::vec3& normal, Face& out);

// How high it stands at `p`, 0..1 (its plane going on past its edges).
[[nodiscard]] float heightAt(const Face& face, const glm::vec3& p);

} // namespace qvr::surfheight
