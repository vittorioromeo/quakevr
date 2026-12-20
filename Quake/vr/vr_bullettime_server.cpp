#include "vr_solo.hpp"
#include "vr_progs.hpp"
#include "vr_box3d.hpp"
namespace qvr::bullettime
{
namespace
{
edict_t* meterPlayer()
{
    return svs.maxclients == 1 ? progs::playerBySlot(0) : nullptr;
}
float* meterField(int offset)
{
    auto* player = meterPlayer();
    return player && offset >= 0 ? progs::fieldPtr(player, offset) : nullptr;
}
float* spentField()
{
    return meterField(progs::fields().vr_bullettime_spent);
}
} // namespace
bool readSpent(float& spent)
{
    const auto* field = spentField();
    if (!field)
        return false;
    spent = *field;
    return true;
}
bool writeSpent(float spent)
{
    auto* field = spentField();
    if (!field)
        return false;
    *field = spent;
    return true;
}
float takeEarned()
{
    auto* field = meterField(progs::fields().vr_bullettime_earned);
    if (!field)
        return 0.f;
    float amount = *field;
    *field       = 0.f;
    return amount;
}
bool gesture(float& time, bool (&held)[2], bool includeBodies)
{
    auto* player = meterPlayer();
    if (!player)
        return false;
    time = progs::fieldFloatOr(player, progs::fields().vr_blow_time, 0.f);
    if (includeBodies && (!held[0] || !held[1]) && sv.qcvm.edicts)
    {
        const progs::ServerVm vm;
        for (int h = 0; h < 2; ++h)
            held[h] = held[h] || box3d::ragdollHeld(player, h) > 0;
    }
    return true;
}
} // namespace qvr::bullettime
namespace qvr::solo
{
extern constexpr Meter meter{bullettime::readSpent, bullettime::writeSpent, bullettime::takeEarned, bullettime::gesture};
}
