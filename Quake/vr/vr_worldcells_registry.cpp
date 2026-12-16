// Registrations persist across map changes. The registry must be ready before
// subscribers in other translation units run their static constructors.
#include "vr_worldcells.hpp"
#include "vr_process.hpp"
namespace qvr::cells
{
namespace
{
struct Subscribers
{
    Subscriber* head{};
};
constinit mem::Process<Subscribers> registry;
} // namespace
Subscriber::Subscriber(const char* n, const za::U32 k, const float m) :
    name{n},
    kinds{k},
    margin{m},
    next{registry.head}
{
    registry.head = this;
}

Subscriber* subscribersHead()
{
    return registry.head;
}
} // namespace qvr::cells
