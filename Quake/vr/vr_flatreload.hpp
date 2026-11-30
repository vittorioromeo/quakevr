// vr_flatreload.hpp -- flatscreen play's reload as drawn: the gun's hand down to the nearest hip holster and back
// (vr_flatreload.cpp; the game's side is QC vr_flatreload.qc; docs/vr-port/FLATPLAY.md, "Reloading").
#pragma once

#include <glm/vec3.hpp>
#include "vr_hands.hpp"

namespace qvr::flatreload
{

// vr_flatreload_report, vr_flat_reload_pose (Debug > Reports > Flatscreen Play; the tests).
void init();

// Once a frame, from flatplay::frame (`on`: the mode runs and the fly camera isn't flying): R's press (vr_flat_key_reload:
// impulse 55), and each hand's trip stepped from the server's STAT_QVR_FLATRELOAD.
void frame(bool on);

// After flatplay's pose and the ironsight's (flatplay::poseHands): each hand on its trip moved to its hip holster and
// turned muzzle-down by its share of the trip.
void apply(hands::State& s);

// Whether hand `h`'s gun is on its trip (the server's bit, or the drawn hand still coming back): it doesn't fire, the
// ironsight waits, and the free hand lets go of its grip and hangs relaxed (vr_flatsight.cpp, vr_twohand.cpp).
[[nodiscard]] bool busy(int h);

// rsdual (his words 2026-11-30: "for a brief moment when the reload is almost finished the player grabs the remaining gun in
// the 2H stance for a split second just to then grab the other gun from the holster, that should not happen"): a flat dual
// reload's plan is on (the server's STAT_QVR_FLATRELOAD FLATRELOAD_DUALPLAN, its first trip to its last draw): no
// two-handed stance, look, grip pin or vr_twohand hold for either hand until both guns are back in hand (vr_flatsight.cpp,
// vr_twohand.cpp).
[[nodiscard]] bool dualPlan();

// Hand `h`'s share of its open pose (0..1, eased; vr_flat_ssg_open_*, vr_flat_rv_open_*): its gun drawn broken open (the
// super shotgun) or with its cylinder out (the revolver), turned and moved by apply. A drawn pose: the gun can't fire
// open, and its crosshair is held on the centre and dimmed as a reloading gun's (vr_flatxhair.cpp).
[[nodiscard]] float openShare(int h);

// reloadstudio5 (his note 2026-11-29 item 3, the studio as the game): the open pose of hand `h`'s gun of kind `kind` (1 the
// super shotgun broken open, 2 the revolver swung out) at share `amount` (0..1, before its ease): its turn (pitch, yaw, roll)
// and its move in the body's frame (forward, right, up), mirrored for the off hand. A procedural reload that poses the gun
// takes the open pose over as its first key's start (vr_flatprocreload.cpp) and the pose itself is not drawn meanwhile.
void openPoseOf(int h, int kind, float amount, glm::vec3& rot, glm::vec3& move);
// The open pose's kind (0: none) and share (before its ease) for hand `h` now.
[[nodiscard]] int openPoseNow(int h, float& amount);

} // namespace qvr::flatreload
