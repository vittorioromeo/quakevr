#include "vr_rigstudio_hosted.hpp"
#include "vr_progs.hpp"
#include "vr_geom.hpp"
namespace qvr::rigstudio
{
bool readStrikeTiming(int subject, float (&times)[4])
{
    auto* e = progs::edictAt(subject);
    if (!e)
        return false;
    const auto  tm  = progs::fieldVec(e, progs::fields().vr_rs_times);
    const float rec = progs::fieldFloatOr(e, progs::fields().vr_rs_trec, 0.f);
    if (tm.x + tm.y + tm.z + rec <= 0.f)
        return false;
    times[0] = tm.x;
    times[1] = tm.y;
    times[2] = tm.z;
    times[3] = rec;
    return true;
}
void readSubjectPlacement(int subject, glm::vec3& origin, float& yaw)
{
    if (const auto* e = progs::edictAt(subject))
    {
        origin = geom::vec(e->v.origin);
        yaw    = e->v.angles[1] * 3.14159265f / 180.f;
    }
}
} // namespace qvr::rigstudio
