#pragma once
#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "Client-only snapshot API"
#endif
#include "vr_netsnap.hpp"
#include <glm/fwd.hpp>
namespace qvr
{
class SeatCtx;
}
namespace qvr::netsnap
{
// Entity transforms and avatar poses must both cover the full interpolation delay.
inline constexpr int entityHistoryLen = 40;
void                 initClient();
// Client. ack: the newest snapshot read (QVR_CLC_MOVES), 0 none. parse: QVR_SVC_SNAPSHOT's body (its records parsed).
[[nodiscard]] za::U32 clientAck();
void                  parse(const SeatCtx& ctx);
void                  clientClear();
// A demo begun mid-game (VR_WriteDemoState): none acknowledged until a whole snapshot comes, so the demo has one to
// start from (the deltas before it are kept as they are read).
void clientWantWhole();
struct ClientCounts
{
    int       decoded{0}, undecodable{0}, bad{0}, records{0};
    long long bytes{0};
};
[[nodiscard]] ClientCounts clientCounts();

// What this client read from its server, by kind (B12's byte table: `vr_net_bytes`, vr_mp_status's "mp_netbytes:").
// noteMessage: CL_ReadFromServer read a message (CL_GetMessage's 1 reliable, 2 unreliable); noteCommand:
// CL_ParseServerMessage's next command begins at `at` (the message's size: it ended).
void noteMessage(int kind);
void noteCommand(int at);
void bytesReport();
void bytesReset();

// The interpolation buffer. active: a remote server's snapshots read, vr_net_interp on (not a demo). frame: once a
// frame before the entities are placed (its clock). entity: entity `num`'s place and angles a delay behind; false: as
// before. time: the server time the others are drawn at (active only). delayMs, holds: vr_mp_status.
struct DrawClock
{
    double time;
    bool   interpolated;
};
// The clock used by entities and remote ragdoll parts for this seat.
[[nodiscard]] DrawClock drawClock(const SeatCtx& ctx);
[[nodiscard]] bool      interpActive();
void                    interpFrame();
// Velocity in the interval used by interpEntity, or the two latest updates in a local game.
[[nodiscard]] glm::vec3 entityVelocity(int num, float maxStep);
[[nodiscard]] bool      interpEntity(int num, float origin[3], float angles[3]);
[[nodiscard]] double    interpTime();
[[nodiscard]] double    interpDelayMs();
[[nodiscard]] int       interpHolds();
[[nodiscard]] double    interpNewest(); // the newest message's server time (vr_mp_trace)
// Entity `num`'s sample `back` messages before its newest (0: the newest): its server time and place (vr_mp_trace).
[[nodiscard]] bool interpSample(int num, int back, double& t, float origin[3]);
// (mpopen) Entity `num`'s interpolation as last drawn: `way` 0 between two messages, 1 held at its oldest (the clock before
// it), 2 held at its newest (past it), 3 a teleport's cut, 4 not interpolated; its messages kept; how often its history
// started again and why the last time (1 its record missing from the snapshot before, 2 a whole snapshot, 3 its model).
[[nodiscard]] bool interpWay(const SeatCtx& ctx, int num, int& way, int& samples, int& restarts, int& why);


} // namespace qvr::netsnap
