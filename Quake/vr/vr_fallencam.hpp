// vr_fallencam.hpp -- what a co-op arena's fallen player sees until the wave is cleared (Quake/game/vr_arena_coop.cpp).
//
// The server decides: the game's VR_ARENA_FallenThink leaves their body where it fell and flies the player's own entity
// (sent to nobody else, not solid, MOVETYPE_NOCLIP), so what is sent to them is what their camera sees, and a stick or the keys
// move it as noclip does (a headset's comfort settings with it). STAT_QVR_FALLEN says how they look on:
// - freeCamera: the entity is the camera. A headset has only this one: never tied to another player.
// - freeCamera + a teammate's entity number (flat screen): behind that teammate, turned by their own mouse or stick. The
//   server keeps the entity on the teammate (what is sent: the teammate's surroundings); the camera is placed here, off
//   the teammate as drawn, so it turns at once and is as smooth as they are.
#pragma once

#include <glm/vec3.hpp>

struct edict_s;

namespace qvr
{
class SeatCtx;
}

namespace qvr::fallencam
{

// .vr_fallen's and STAT_QVR_FALLEN's values: the camera, and with it whether there is another teammate up to watch
// (what the line at the bottom offers).
constexpr int freeCamera  = 1;
constexpr int moreToWatch = 1024;

// The camera watching a teammate (units): over their origin, behind it, and its room off walls. The game puts a camera
// let go to fly there too.
constexpr float watchAbove  = 34.f;
constexpr float watchBehind = 110.f;
constexpr float watchRoom   = 8.f;

// The server's side: this player's entity is such a camera now, touching nothing (vr_deathview_server.cpp).
[[nodiscard]] bool isCamera(edict_s* player);

// This seat's player looks on so now (the death view asks for its seat: deathview::lookingOn).
[[nodiscard]] bool active(const SeatCtx& ctx);

// Once a frame, each seat's view set up (before comfortfade::frame): the view's jumps into the camera and out of it.
void frame(const SeatCtx& ctx);

// The seat's 2D pass, flat screen: whose view it is and what the keys do, at the bottom (VR_FallenCamDraw).
void draw(const SeatCtx& ctx);

// A line of numbers for the tests (vr_fallencam_status, Debug > Tests).
void printStatus(const SeatCtx& ctx);

// V_CalcRefdef (deathview::flatView): the flat view put at the camera; left as it is while there is none.
void flatView(const SeatCtx& ctx, glm::vec3& origin, glm::vec3& angles);

} // namespace qvr::fallencam
