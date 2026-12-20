// Both sides run in the same process for the mock and split-screen tests.
// Bind once at host startup. No player or map data is retained here.
#include "vr_seat_observations.hpp"
#include "vr_local_sink.hpp"
#include "sys.h"

namespace qvr::seatobs
{
namespace
{
seat::LocalSink<const Fixture*> localHost;
}
void attach(const Fixture& host)
{
    localHost.attach(&host);
}
const Fixture& fixture()
{
    const auto* host = localHost.get();
    if (!host)
        Sys_Error("Seat test requires a local host");
    return **host;
}
} // namespace qvr::seatobs
