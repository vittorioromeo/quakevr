#if defined(__cplusplus) && (defined(QVR_SHARED_TU)) // QVR BEGIN: compilation boundary
    #error "Unavailable in this module"
#endif // QVR END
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
    bool               changelevelIssued; // the game itself asked for the next level (PF_changelevel), not loaded yet
};
[[nodiscard]] Status local();
[[nodiscard]] int    freeSlots();
[[nodiscard]] int    arenaWave();
// The server's entities: in use, and of kinds that pile up in play.
struct EdictCounts
{
    int inUse{-1}, highest{-1}, monsters{0}, corpses{0}, heads{0}, gibs{0}, missiles{0}, thrown{0};
};

[[nodiscard]] EdictCounts countEdicts();
} // namespace qvr::svstatus
