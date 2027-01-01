// Secondary effects run on the client after the cut has been published, once for all views.
#pragma once
struct client_state_s;

namespace qvr::carveview
{
struct Burst;
}

namespace qvr::aftermath
{
struct Activity
{
    int mouths{}, wakes{}, flakes{}, glows{}, sounds{}, cracks{}, scorches{};
};
[[nodiscard]] Activity activity();
void                   begin(const carveview::Burst& hit, const client_state_s& client);
void                   step(double now);
void                   clear();
} // namespace qvr::aftermath
