// Process-wide information for local tools and UI. No player or mutable VM state.
// A remote client's connection is independent of the server hosted here.
#pragma once
namespace qvr::svstatus
{
struct Status
{
    bool               active;
    bool               paused;
    int                capacity;
    [[nodiscard]] bool supports(int seats) const
    {
        return active && capacity >= seats;
    }
    [[nodiscard]] bool singlePlayer() const
    {
        return active && capacity == 1;
    }
    [[nodiscard]] const char* mapOr(const char* fallback) const
    {
        return mapName[0] ? mapName : fallback;
    }
    [[nodiscard]] bool onMap(const char* name) const;
    double             mapTime;
    const char*        mapName; // borrowed until the next map change
    int                edictCount;
};
[[nodiscard]] Status local();
[[nodiscard]] int    freeSlots();
[[nodiscard]] int    arenaWave();
} // namespace qvr::svstatus
