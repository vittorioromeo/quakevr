#include "vr_ragdoll_view.hpp"
#include "vr_local_sink.hpp"

namespace qvr::ragdoll::server
{
namespace
{
seat::LocalSink<View> observer;
}
void attach(const View& view)
{
    observer.attach(view);
}
const View* localView()
{
    return observer.get();
}
} // namespace qvr::ragdoll::server
