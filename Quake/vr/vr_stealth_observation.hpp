#pragma once
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
struct qmodel_s;
namespace qvr::stealth
{
float hostedLight(const qmodel_s* world, const glm::vec3& point);
struct Ride
{
    bool  valid{}, grounded{};
    int   lift{};
    float origin{}, velocity{}, mins{}, top{}, liftOrigin{}, liftVelocity{}, liftMax{};
};
Ride sampleRide(int num, bool monster);
int  liftDirection(int num);
void meters(const glm::vec3& head);
void drawMeter(const glm::vec3& head, const glm::vec3& top, float dist, const char* text, float meter, const glm::vec4& color);
} // namespace qvr::stealth
