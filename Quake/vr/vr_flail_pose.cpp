#include "vr_flail_pose.hpp"
#include "Zancle/Math/Clamp.hpp"
namespace qvr::flail
{
bool History::at(double time, glm::vec3& off, glm::quat& rot) const
{
    // The samples newest first; the two about `time` (none newer: the newest; none older: the oldest).
    const Sample* s[3];
    int           n = 0;
    for (int k = 0; k < 3; k++)
    {
        const Sample& one = samples[(newest + 3 - k) % 3];
        if (one.time < 0.0 || (n > 0 && one.time >= s[n - 1]->time))
        {
            break;
        }
        s[n++] = &one;
    }
    if (n == 0)
    {
        return false;
    }
    const Sample* a = s[0];
    const Sample* b = s[0];
    for (int k = 1; k < n && time < a->time; k++)
    {
        b = a;
        a = s[k];
    }
    const double span = b->time - a->time;
    const float  t    = span > 1e-6 ? static_cast<float>(za::clamp((time - a->time) / span, 0.0, 1.0)) : 1.f;
    off               = glm::mix(a->off, b->off, t);
    rot               = glm::slerp(a->rot, b->rot, t);
    return true;
}
} // namespace qvr::flail
