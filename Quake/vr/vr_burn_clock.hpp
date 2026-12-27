// Timing shared by server ignition and client effects.
#pragma once

namespace qvr::burnfx
{
// burnall (his words 2026-12-13: "The new grass burning effects are awesome, can you make the moss and cobweb also use
// that same effect?"): the one fire's timing, the grass's (vr_grassburn.cpp), the hanging moss's and the cobwebs'. Its
// look uses QvrFireClock and QvrFireLight in shaders/ambient/fire_clock.glsl and shaders/ambient/fire_light.glsl.
// Nothing in it is random: the same flame burns the same way on every machine.
inline constexpr float FRONT_LOBES = 0.22f; // seconds the front is ahead or behind, by lobe (5 cells wide)
inline constexpr float FRONT_CELL  = 0.07f; // ... and by cell
// (a cobweb, thin and dry, and a hand or two across: a thread is gone in a fifth of a blade's time, and the front
// crosses it at under half the grass's speed: at the grass's the fire was across the web before its first thread had
// gone, the whole web orange at once, no front to see)
inline constexpr float WEB_TIME   = 0.2f;  // a cobweb's thread: this share of fireTime()
inline constexpr float WEB_SPEED  = 0.45f; // a cobweb's front: this share of fireSpeed()
inline constexpr float WEB_UNEVEN = 0.11f; // seconds a web's front is uneven by (the web shader's patches and texels)

// Whether a fire is shown at all (Graphics > Ambient > Burning Glow over 0; at 0 what burns is burnt at once).
[[nodiscard]] bool fireShown();

// Units a second the fire's front spreads from where it was lit (vr_grass_burn_spread; 0: everything at once).
[[nodiscard]] float fireSpeed();
// Seconds a piece (a cell of grass, a strand of moss) is alight once the front has reached it (vr_grass_burn_time).
[[nodiscard]] float fireTime();
} // namespace qvr::burnfx
