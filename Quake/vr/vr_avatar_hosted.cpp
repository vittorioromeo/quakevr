#include "vr_deathview.hpp"
#include "vr_avatar_hosted.hpp"
#include "vr_progs.hpp"
#include "world.h"
namespace qvr::avatarhost
{
int clearField()
{
    if (!sv.active)
        return 0;
    const progs::ServerVm vm;
    int                   cleared = 0;
    for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
    {
        auto* e = EDICT_NUM(i);
        if (!e->free && (static_cast<int>(e->v.flags) & FL_MONSTER))
        {
            ED_Free(e);
            ++cleared;
        }
    }
    return cleared;
}
void place(int seat, const glm::vec3& origin)
{
    if (auto* pl = progs::loopbackPlayer(seat))
    {
        const progs::ServerVm vm;
        for (int k = 0; k < 3; ++k)
        {
            pl->v.origin[k]   = origin[k];
            pl->v.velocity[k] = 0.f;
        }
        SV_LinkEdict(pl, false);
    }
}
int faceObserver(int seat, int other, float yaw)
{
    auto* me  = progs::loopbackPlayer(seat);
    auto* him = progs::loopbackPlayer(other);
    if (!me || !him || me == him)
        return -1;
    const progs::ServerVm vm;
    vec3_t                angles{0.f, yaw, 0.f}, fwd, right, up;
    AngleVectors(angles, fwd, right, up);
    for (int k = 0; k < 3; ++k)
    {
        him->v.origin[k]   = me->v.origin[k] + (k < 2 ? fwd[k] * 64.f : 0.f);
        him->v.velocity[k] = 0.f;
    }
    him->v.angles[PITCH] = him->v.angles[ROLL] = 0.f;
    him->v.angles[YAW]                         = yaw + 180.f;
    him->v.fixangle                            = 1.f;
    SV_LinkEdict(him, false);
    return progs::clientSlot(him);
}
extern constexpr Host operations{.deathDoll    = deathview::dollOf,
                                 .contact      = playersteps::hosted,
                                 .hull         = avatar::detail::probeHull,
                                 .clearField   = clearField,
                                 .place        = place,
                                 .faceObserver = faceObserver};
} // namespace qvr::avatarhost
