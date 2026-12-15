#include "vr_flashlight_save.hpp"
#include "vr_progs.hpp"
#include "Zancle/Math/Clamp.hpp"
namespace qvr::flashlight
{
namespace
{
eval_t* lampField(int seat)
{
    edict_t* player = progs::loopbackPlayer(seat);
    return player ? GetEdictFieldValueByName(player, "vr_flashlight_state") : nullptr;
}
} // namespace
void saveLamp(int seat, unsigned packed)
{
    if (!sv.active || svs.maxclients != 1)
        return;
    const progs::ServerVm vm;
    if (auto* field = lampField(seat))
        field->_float = static_cast<float>(packed);
}
bool loadLamp(int seat, unsigned& packed)
{
    if (!sv.active || svs.maxclients != 1)
        return false;
    const progs::ServerVm vm;
    const auto*           field = lampField(seat);
    packed                      = field ? static_cast<unsigned>(za::clamp(field->_float, 0.f, 524287.f)) : 0;
    return true;
}
} // namespace qvr::flashlight
