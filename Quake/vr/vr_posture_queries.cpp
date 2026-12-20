#include "vr_posture_queries.hpp"
#include "vr_local_sink.hpp"
#include "sys.h"

namespace qvr::hull
{
namespace
{
seat::LocalSink<BodyQueries> bodyProvider;
}
void attachBodyQueries(const BodyQueries& q)
{
    bodyProvider.attach(q);
}
const BodyQueries& bodyQueries()
{
    const auto* q = bodyProvider.get();
    if (!q)
        Sys_Error("Movement queries used before map services were initialized");
    return *q;
}
} // namespace qvr::hull
