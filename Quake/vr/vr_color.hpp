// vr_color.hpp -- colour helpers.

#pragma once

#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Fmod.hpp"

#include <glm/vec3.hpp>


namespace qvr
{

// A colour from hue (degrees), saturation and value (0..1).
[[nodiscard]] inline glm::vec3 hsv(float hueDegrees, float saturation, float value)
{
    const float h = za::fmod(za::fmod(hueDegrees, 360.f) + 360.f, 360.f) / 60.f;
    const float c = value * saturation;
    const float x = c * (1.f - za::fabs(za::fmod(h, 2.f) - 1.f));
    glm::vec3   rgb{0.f};
    if (h < 1.f)
    {
        rgb = {c, x, 0.f};
    }
    else if (h < 2.f)
    {
        rgb = {x, c, 0.f};
    }
    else if (h < 3.f)
    {
        rgb = {0.f, c, x};
    }
    else if (h < 4.f)
    {
        rgb = {0.f, x, c};
    }
    else if (h < 5.f)
    {
        rgb = {x, 0.f, c};
    }
    else
    {
        rgb = {c, 0.f, x};
    }
    return rgb + (value - c);
}

// A colour from hue (degrees), saturation and lightness (0..1): HSL (the gloves' and the nails' colours, vr_view.cpp;
// the menu's colour picker, vr_menu_colour.inc).
[[nodiscard]] inline glm::vec3 hsl(float hueDegrees, float saturation, float lightness)
{
    const float     h   = (hueDegrees - 360.f * za::floor(hueDegrees / 360.f)) / 60.f;
    const float     c   = (1.f - za::fabs(2.f * lightness - 1.f)) * saturation;
    const float     x   = c * (1.f - za::fabs(za::fmod(h, 2.f) - 1.f));
    const float     m   = lightness - 0.5f * c;
    const glm::vec3 rgb = h < 1.f   ? glm::vec3{c, x, 0.f}
                          : h < 2.f ? glm::vec3{x, c, 0.f}
                          : h < 3.f ? glm::vec3{0.f, c, x}
                          : h < 4.f ? glm::vec3{0.f, x, c}
                          : h < 5.f ? glm::vec3{x, 0.f, c}
                                    : glm::vec3{c, 0.f, x};
    return rgb + glm::vec3{m};
}

} // namespace qvr
