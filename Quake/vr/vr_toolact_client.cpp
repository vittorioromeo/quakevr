#include "vr_toolact_local.hpp"
#include "vr_client.hpp"
#include "vr_seat.hpp"
#include "client.h"
namespace qvr::toolact
{
bool online()
{
    return cls.state == ca_connected;
}

void forwardRequest(const char* text)
{
    client::forwardCommand(text);
}
Result submit(const Action& a)
{
    if (!online())
        return {};
    Action mine          = a;
    mine.seat            = CL_SeatIndex();
    const auto* endpoint = transport();
    return endpoint ? endpoint->submit(mine, false) : Result{};
}
Result submitHost(const Action& a)
{
    Action mine          = a;
    mine.seat            = CL_SeatIndex();
    const auto* endpoint = transport();
    return endpoint ? endpoint->submit(mine, true) : Result{};
}
bool deliver(const Action& a, void (*handler)(const Action&), bool network)
{
    if (a.seat < 0 || a.seat >= seat::maxSeats)
        return false;
    // A received reply belongs to the connection parsing it. Never move a reply to another local player.
    if (network && a.seat != CL_SeatIndex())
        return false;
    const seat::Scope scope(seat::at(a.seat));
    handler(a);
    return true;
}
void attachLocalView(void (*forget)(int))
{
    attach({forwardRequest, deliver, replied::dragStart, replied::pick, forget});
}
} // namespace qvr::toolact
