#pragma once
#include <glm/vec3.hpp>
namespace qvr::debris
{
[[nodiscard]] inline glm::vec3 paletteRgb(const unsigned char* palette, unsigned char index)
{
    const auto* rgb = palette + 3 * index;
    return {rgb[0], rgb[1], rgb[2]};
}

[[nodiscard]] glm::vec3 okLab(const glm::vec3& rgb);
} // namespace qvr::debris
