#pragma once
#include <glm/vec3.hpp>
namespace qvr::moveguard
{
// The bounds, in metres (times unitsPerMetre: the player's world scale) and seconds.
inline constexpr float  reachMetres    = 3.f;   // a place (hand, muzzle, port, head, lamp...) from the move's origin
inline constexpr float  scaleFloor     = 1.5f;  // ... at a world scale of at least this (vr_world_scale 1.2 by default)
inline constexpr float  legReachMetres = 2.f;   // a drawn leg's joint from the player's origin
inline constexpr float  legWideMetres  = 0.4f;  // a leg's part's corner from its joint, forward or aside
inline constexpr float  legLongMetres  = 0.8f;  // ... and along it
inline constexpr float  boxMetres      = 1.f;   // a magazine's or the ammo pouch's half-axis at most
inline constexpr float  launchMetres   = 1.5f;  // a projectile's start from its muzzle (the AD crossbow's bolt)
inline constexpr float  speedMost      = 40.f;  // m/s: a hand's, a throw's, the head's
inline constexpr float  spinMost       = 150.f; // rad/s: a hand's turn (a throw's spin)
inline constexpr float  walkMost       = 6.f; // m/s: the room-scale walk over time (a walking head's, at 2x Room Scale)
inline constexpr float  walkBurst      = 2.f; // m: ... and at once (a lean recentred, the body swung by a turn)
inline constexpr float  fistReachMetres  = 0.3f; // a fist sphere's centre from the hand's own point
inline constexpr float  fistRadiusMetres = 0.1f; // ... and its radius
inline constexpr double rewindMost = 0.55; // s: how far behind his newest message a client says he drew the others
                                           // (his interpolation buffer's delay, at most 0.25 s, as far again before
                                           // its clock is set -- vr_netsnap.cpp delayMost, snapAfter -- and a few
                                           // frames)

// Quake units per metre for a player at world scale `worldScale` (at least scaleFloor).
[[nodiscard]] float unitsPerMetre(float worldScale);

// `v` with its length at most `most` (not finite: zero); `held` counts one when it changed.
[[nodiscard]] glm::vec3 within(const glm::vec3& v, float most, int& held);
[[nodiscard]] float     within(float v, float most, int& held);

// What the prediction replays (predict::inputOf), bounded as the server bounds the move: place `p` (world) relative to
// the move's origin (a place at the world's origin is none: as sent), a speed (m/s).
[[nodiscard]] glm::vec3 relative(const glm::vec3& p, const glm::vec3& origin, float upm);
[[nodiscard]] glm::vec3 speed(const glm::vec3& v);

// The budget's rule (roomscale's, and his replay's on a copy of the server's, MP_PLAN review B6): `walkLeft` (units
// saved up; -1 full) refilled for `dt`, then `v` cut to what is left and that taken off -> whether it was cut.
bool budget(float& walkLeft, float v[3], double dt, float upm);
} // namespace qvr::moveguard
