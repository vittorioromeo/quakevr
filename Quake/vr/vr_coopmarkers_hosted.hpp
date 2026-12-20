#pragma once
#include <glm/vec3.hpp>
namespace qvr::coopmarkers::hosted
{
struct Player
{
    glm::vec3 origin{};
    float     health{};
    int       seat{-1};
    bool      valid{};
    explicit  operator bool() const
    {
        return valid;
    }
};
#ifdef QVR_SERVER_TU
Player playerAt(int slot);
bool   fits(const glm::vec3& p);
float  sightFraction(const glm::vec3& from, const glm::vec3& to);
void   pin(int slot, const glm::vec3& p);
void   setTeamRow(int slot, int row);
#endif
} // namespace qvr::coopmarkers::hosted
