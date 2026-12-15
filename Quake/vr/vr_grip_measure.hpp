#pragma once
#include "vr_hand_part.hpp"
#include "vr_gripfit.hpp"
#include <glm/vec4.hpp>
namespace qvr::gripfit
{
bool measureOverlap(int num, const za::Vector<glm::vec4>& points, const za::Vector<view::HandPart>& parts, DrawnOverlap& out);
}
namespace qvr::held
{
void countFistGrab(int slot);
}
