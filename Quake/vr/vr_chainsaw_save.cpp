#include "vr_chainsaw_save.hpp"
#include "vr_progs.hpp"
namespace qvr::chainsaw
{
namespace
{
eval_t* fieldFor(int seat)
{
    edict_t* p = progs::loopbackPlayer(seat);
    return p ? GetEdictFieldValueByName(p, "vr_saw_cord_pulled") : nullptr;
}
} // namespace
bool readPull(int seat, bool fallback)
{
    if (!sv.active || svs.maxclients != 1)
        return fallback;
    const progs::ServerVm vm;
    const auto*           field = fieldFor(seat);
    return field ? field->_float != 0.f : fallback;
}
void savePull(int seat, bool pulled)
{
    if (!sv.active || svs.maxclients != 1)
        return;
    const progs::ServerVm vm;
    if (auto* field = fieldFor(seat))
        field->_float = pulled ? 1.f : 0.f;
}
} // namespace qvr::chainsaw
