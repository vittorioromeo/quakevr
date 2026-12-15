#pragma once
#include "cvar_type.h"
#include "vr_selfcollide.hpp"
struct qmodel_s;
namespace qvr::localeffects
{
glm::vec3               muzzle(qmodel_s* model, int slot, const glm::vec3& origin, const glm::vec3& angles);
glm::vec3               revolver(int seat, int what, int entity, int part);
void                    animation(int seat, const char* event, int hand, const char* detail);
void                    throwAim(int seat, int hand, const glm::vec3& at);
glm::vec3               releaseShift(int seat, int hand);
selfcollide::FlameTouch mapTouch(int seat, const glm::vec3& a, const glm::vec3& b, float radius, unsigned mask);
bool                    connected();
const cvar_t*           dedicatedClientCvar(const char* name);
} // namespace qvr::localeffects
