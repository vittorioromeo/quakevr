#pragma once
#include "Zancle/String/String.hpp"
#include <glm/vec3.hpp>
namespace qvr
{
namespace meleeaudit
{
struct ArmsDrawn;
}
namespace agpose
{
struct SwingFit;
}
namespace humlook
{
struct HostedLook;
}
namespace meleeroom
{
struct Report;
}
namespace actor
{
struct Tools
{
    void (&dumpText)(za::String& out);
    bool (&swingOld)();
    void (&fitKey)(int subject, int code, float at);
    const agpose::SwingFit& (&fitStatus)();
    void (&watch)(int num);
    bool (&noted)(int num, int& wc, glm::vec3& scale, glm::vec3& shift, float& dz, glm::vec3& hand);
    bool (&blade)(int num, glm::vec3& hilt, glm::vec3& tip, glm::vec3* hand);
    void (&auditFrame)(int seat, bool connected);
    bool (&propPose)(meleeaudit::ArmsDrawn& pose, glm::vec3& origin, glm::vec3& angles);
    void (&closeup)(int seat, int pairs, const glm::vec3& point, float heading);
    bool (&look)(int seat, int requested, humlook::HostedLook& out);
    float (&hurtToDeath)(int num, float damage, int after);
    meleeroom::Report (&roomReport)();
};
} // namespace actor
} // namespace qvr
