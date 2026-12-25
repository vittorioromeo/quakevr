// Process-wide information for local tools and UI. No player or mutable VM state.
// A remote client's connection is independent of the server hosted here.
#pragma once

#include "Zancle/Base/SizeT.hpp"
namespace za
{
class String;
}
namespace qvr::limits
{
struct ServerUsage;
}
namespace qvr::svstatus
{
struct Status
{
    bool active;
    bool paused;
    bool stands; // the world did not run in the server's last frame (paused, or single player's menu, console)
    int  capacity;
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
    bool               noMonsters;
    bool               changelevelIssued; // the game itself asked for the next level (PF_changelevel), not loaded yet
};
// The server's entities: in use, and of kinds that pile up in play.
struct EdictCounts
{
    int       inUse{-1}, highest{-1}, monsters{0}, corpses{0}, heads{0}, gibs{0}, missiles{0}, thrown{0};
    za::SizeT bytes{0}; // what those in use hold
};
// What the server's systems hold outside the registered sets (vr_memstats).
struct HeldBytes
{
    za::SizeT nav{0}, meshes{0}, save{0}, edicts{0};
};

// These queries can walk server entities or slots, so only pay for the requested detail.
struct Queries
{
    EdictCounts (*countEdicts)();
    HeldBytes (*heldBytes)();
    int (*freeSlots)();
    int (*arenaWave)();
    bool (*arenaRuns)(); // the map runs a Survival Arena (vrarena, or any map under vr_arena or with waves of its own)
    limits::ServerUsage (*usage)();
    void (*describe)(za::String&, int seat);
    void (*benchCounts)(int& edicts, int& monsters);
    void (*multiplayer)();
    void (*lockstep)();
    void (*logBodies)(int seat, double seconds, float radius);
};
} // namespace qvr::svstatus
