#pragma once
namespace qvr::crash
{
// The renderer publishes a static table before opening the window. Reports may run on any thread.
struct Graphics
{
    const char* (*describe)();
    void (*markCrash)();
    int (*recent)(char*, int, int);
};
void attachGraphics(const Graphics& graphics);
} // namespace qvr::crash
