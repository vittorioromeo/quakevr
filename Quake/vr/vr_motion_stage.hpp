#pragma once
#include "Zancle/String/String.hpp"
#include <glm/vec3.hpp>
namespace qvr::motion::stage
{
struct Subject
{
    glm::vec3  here{}, origin{};
    float      yaw{};
    int        ent{};
    za::String targetClass, targetName;
};
struct Stage
{
    bool (&ready)(int seat);
    void (&resetRandom)();
    void (&retypeDummies)();
    Subject (&subject)(int seat, bool fixed, const za::String& wanted, const za::String& recorded);
    void (&place)(int              seat,
                  glm::vec3&       placeOrigin,
                  int              targetEnt,
                  const glm::vec3* fixed,
                  za::String&      warnings,
                  const glm::vec3* velocity);
    void (&equip)(int seat, const int* wid, const int* flags, int overrideId);
    bool (&strike)(int targetEnt, float what, float value);
};
#ifdef QVR_SERVER_TU
bool    ready(int seat);
void    resetRandom();
void    retypeDummies();
Subject subject(int seat, bool fixed, const za::String& wanted, const za::String& recorded);
void place(int seat, glm::vec3& placeOrigin, int targetEnt, const glm::vec3* fixed, za::String& warnings, const glm::vec3* velocity);
void equip(int seat, const int* wid, const int* flags, int overrideId);
bool strike(int targetEnt, float what, float value);
#endif
} // namespace qvr::motion::stage
