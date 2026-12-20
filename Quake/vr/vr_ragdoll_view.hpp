#pragma once
namespace qvr::ragdoll
{
struct NetPose;
namespace server
{
// A listen client consumes the same pose immediately, before the next simulation step.
// Only the view uses local hand masks. Remote recipients get their own hands in the snapshot.
struct View
{
    void (*pose)(int num, const NetPose& step, int localHands);
    void (*still)(int num, const NetPose& step, double time);
    void (*remove)(int num);
    void (*clear)();
};
void                      attach(const View& view);
[[nodiscard]] const View* localView();
} // namespace server
} // namespace qvr::ragdoll
