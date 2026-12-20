#pragma once
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>

struct sizebuf_s;
namespace qvr
{
class SeatCtx;
namespace flail
{
// The offset and orientation are in play space, relative to the handle's tip.
// A local view reads the last steps directly. A remote view records the
// authoritative samples at svc_time, then runs the very same interpolation.
struct Sample
{
    double    time{-1.};
    glm::vec3 off{0.f};
    glm::quat rot{1.f, 0.f, 0.f, 0.f};
};
struct History
{
    Sample samples[3];
    int    newest{};
    void   record(const Sample& step)
    {
        newest          = (newest + 1) % 3;
        samples[newest] = step;
    }
    const Sample& latest() const
    {
        return samples[newest];
    }
    bool at(double time, glm::vec3& off, glm::quat& rot) const;
};
#ifdef QVR_SERVER_TU
void  subscribe();
void  writeHead(sizebuf_s* msg, int slot);
float ropeLength(int handle, int end);
#endif
#ifdef QVR_CLIENT_TU
void parseHead(const SeatCtx&);
#endif
} // namespace flail
} // namespace qvr
