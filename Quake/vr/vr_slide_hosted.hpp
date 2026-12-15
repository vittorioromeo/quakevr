#pragma once
#include "vr_slide.hpp"
namespace qvr::slide
{
struct Sample
{
    Slide     slide{};
    glm::vec3 origin{}, velocity{}, mins{};
    bool      ground{}, crouched{}, valid{};
};
bool   hostedFlags(int seat, bool& on, bool& airborne);
Sample hosted(int seat);
} // namespace qvr::slide
