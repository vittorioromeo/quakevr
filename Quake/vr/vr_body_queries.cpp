#include "vr_body_queries.hpp"
#include "vr_local_sink.hpp"
#include "vr_ragdoll_server.hpp"

namespace qvr::bodyview
{
namespace
{
seat::LocalSink<Queries> localQueries;
}
void install(const Queries& queries)
{
    localQueries.attach(queries);
}
const Queries& local()
{
    return *localQueries.get();
}
} // namespace qvr::bodyview

namespace qvr::ragdoll::server
{
namespace
{
seat::LocalSink<View> local;
}
void attach(const View& view)
{
    local.attach(view);
}
const View* listenView()
{
    return local.get();
}
} // namespace qvr::ragdoll::server
