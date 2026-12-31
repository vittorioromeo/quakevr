#pragma once
#include "vr_player_snapshot.hpp"

namespace qvr::testkit
{
struct Tally;
}
namespace qvr::clientworld
{
// Synchronous host lifecycle hooks. These do not own any server or client objects.
struct Hooks
{
    void (*studioFrame)();
    void (*recordFrame)();
    void (*reportReliable)();
    void (*reportLoops)(testkit::Tally&);
    void (*joined)(int localSeat, int slot);
    void (*finishLighting)();
    void (*finishWater)();
    void (*clearClients)();
    void (*beforeSpawn)();
    void (*beforeSave)();
    void (*afterLoad)();
    bool (*capturePlayer)(int seat, PlayerSnapshot& out);
    void (*readVisuals)(const char* text);
    void (*restoreVisuals)();
    void (*saveVisuals)(const char** decals, const char** wet, const char** fx);
    void (*notice)(const char*);
    void (*compareModels)(const char* const* names, int count, bool verbose, const char* summary);
};
[[nodiscard]] const Hooks* local();
void                       loadError(const char* text);
void                       attach(const Hooks& hooks);
void                       attachLocalView();
void                       joined(int localSeat, int slot);
const char*                takeLoadNotice();
} // namespace qvr::clientworld
