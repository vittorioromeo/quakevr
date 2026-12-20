#pragma once
#include <glm/vec3.hpp>
#include "Zancle/Container/Vector.hpp"
namespace qvr::grass::slidetest::fixture
{
struct Body
{
    int       num{};
    glm::vec3 origin{}, velocity{}, bottom{};
    float     yaw{};
    explicit  operator bool() const
    {
        return num > 0;
    }
};
struct Actors
{
    Body (&body)(int num);
    Body (&nearest)(const char*, const glm::vec3&, bool alive, int except);
    void (&damage)(int num, float amount);
    int (&placeOther)(int player, glm::vec3 at);
    void (&gibs)(glm::vec3, za::Vector<glm::vec3>&);
};
#ifdef QVR_SERVER_TU
Body body(int num);
Body nearest(const char* classname, const glm::vec3& to, bool alive, int except = 0);
void damage(int num, float amount);
int  placeOther(int player, glm::vec3 at);
void gibs(glm::vec3 nearPoint, za::Vector<glm::vec3>& points);
#endif
} // namespace qvr::grass::slidetest::fixture
