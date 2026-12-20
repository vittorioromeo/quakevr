#include "vr_body_queries.hpp"
#include "vr_local_sink.hpp"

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
