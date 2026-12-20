#include "vr_interactive_fixtures.hpp"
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

namespace qvr::interactive
{
namespace
{
seat::LocalSink<Tests> localTests;
}
void attach(const Tests& source)
{
    localTests.attach(source);
}
const Tests& tests()
{
    const Tests* t = localTests.get();
    if (!t)
        Sys_Error("Interactive tests queried before registration");
    return *t;
}
} // namespace qvr::interactive
