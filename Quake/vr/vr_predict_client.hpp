#pragma once
#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "Client-only prediction API"
#endif
#include "vr_predict.hpp"
namespace qvr
{
class SeatCtx;
}
namespace qvr::predict
{
// The remote player's exact collision state. No updates to the replay.
void playerSize(const SeatCtx& ctx, float& width, float& height);
bool crouchFits(const SeatCtx& ctx);
// Client.
void parseState();  // QVR_SVC_PREDICT's body
void clientClear(); // a new connection or map
void init();        // vr_mp_predict_report, vr_mp_predict_probe
void report();      // "mp_predict: ..." (vr_mp_status, vr_mp_predict_report)
// (sysprefs, part A Loco 2) A headset's slide as the server last said it in his prediction state (QVR_SVC_PREDICT's
// slide bits): false when none has come (not connected to another server, the first moves).
[[nodiscard]] bool ownSlide(bool& on, bool& airborne);
// The seat's own velocity after the newest move it sent (the replay's, no round trip late as cl.velocity is): false
// when the replay did not run at the last frame drawn (not connected to another server, not predicted).
[[nodiscard]] bool ownVelocity(const SeatCtx& ctx, glm::vec3& out);
// (B13) The corrections of half a unit or more since the game started and the sum of their lengths in units (the net
// HUD's, never reset).
void correctionTotals(za::U64& n, double& sum);

} // namespace qvr::predict
