#include "vr_solo.hpp"
#include "vr_progs.hpp"
#include "vr_svstatus.hpp"
#include "Zancle/Math/Clamp.hpp"
namespace qvr::solo
{
namespace
{
eval_t* field(int seat, Gear gear)
{
    auto* p = progs::loopbackPlayer(seat);
    return p ? GetEdictFieldValueByName(p, gear == Gear::Lamp ? "vr_flashlight_state" : "vr_saw_cord_pulled") : nullptr;
}
bool read(int seat, Gear gear, unsigned& value)
{
    if (!svstatus::local().singlePlayer())
        return false;
    const progs::ServerVm vm;
    const auto*           saved = field(seat, gear);
    if (gear == Gear::Lamp)
    {
        // parm50. Old campaigns with no lamp field start with it switched off.
        value = saved ? static_cast<unsigned>(za::clamp(saved->_float, 0.f, 524287.f)) : 0;
        return true;
    }
    if (!saved)
        return false;
    value = saved->_float != 0.f;
    return true;
}
void write(int seat, Gear gear, unsigned value)
{
    if (!svstatus::local().singlePlayer())
        return;
    const progs::ServerVm vm;
    if (auto* saved = field(seat, gear))
        saved->_float = static_cast<float>(value);
}
} // namespace
void registerHost()
{
    static constexpr Session api{read, write, meter, cards};
    attach(api);
}
} // namespace qvr::solo
