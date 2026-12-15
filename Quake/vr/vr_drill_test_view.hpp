#pragma once
#include "vr_testkit.hpp"
#include <glm/vec3.hpp>
namespace qvr::drill::probe
{
bool  viewTest(testkit::Tally& t, const char* name, const char* phase, int& fxCarves);
void  measure(testkit::Tally& t, const char* name, bool sb, const glm::vec3& hand, const glm::vec3& tip);
void  held(testkit::Tally& t, const char* name, float weapon, int flags);
bool  bit(bool axis, glm::vec3& grip, glm::vec3& tip);
float wallOffset();
void  crosshair(glm::vec3& org, glm::vec3& dir);
bool  flat();
bool  pit(float& radius, float& depth, float& spin);
void  bore(const glm::vec3& centre, const glm::vec3& normal);
} // namespace qvr::drill::probe
