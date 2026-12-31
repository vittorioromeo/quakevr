#pragma once
#include "vr_effect_order.hpp"
#if defined(QVR_CLIENT_TU) || defined(QVR_SHARED_TU)
    #error "Server-only header included by client code"
#endif

namespace qvr::server
{
effects::Slots& effectSlots();
void            publishOrdered(const sizebuf_t& msg);

template <int N>
void ordered(auto write)
{
    byte      data[N];
    sizebuf_t msg{};
    msg.data    = data;
    msg.maxsize = N;
    write(msg);
    publishOrdered(msg);
}
} // namespace qvr::server
