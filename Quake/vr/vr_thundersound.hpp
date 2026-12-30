// vr_thundersound.hpp -- the thunder after each strike (vr_lightning.hpp), as late as its way to you is long.
//
// - Near (under NEAR_KM) a hard crack and a heavy low roll, far (over FAR_KM) a long dull rumble, one between; four takes
//   each, never the same twice running, each a little higher or lower than recorded (Misc/quakevr/make_thunder_sounds.py).
//   The player's own ambience/thunder1.wav, where it is there, lies quietly under the nearer ones.
// - Where the sky is open round you (vr_weathersound.hpp's look) it is heard whole, from the strike's side. Under a roof
//   its bright part sinks and the dull rumble carries it, through the openings; as you walk in or out it follows. Under
//   water the mixer muffles it as everything.
// - How loud: vr_thunder_volume times the map's `thunder`. The player's Lightning Flashes setting is nothing to it.
#pragma once

#include <glm/vec3.hpp>

namespace qvr::lightning
{
struct Strike;
}

namespace qvr::thundersound
{

constexpr float NEAR_KM = 0.9f;
constexpr float FAR_KM  = 2.6f;

void prepare(); // a map's load: the files
void after(const lightning::Strike& s);
void frame(const glm::vec3& head, bool signedOn); // once a host frame

struct Now
{
    int   files{0};           // found
    int   waiting{0};         // on their way
    int   voices{0};          // heard
    int   claps{0};           // since the load
    float open{1.f};          // how open it is round you: 0 closed in (dull) .. 1 (whole)
    int   kind{-1}, take{-1}; // the last one's: 0 near, 1 between, 2 far
};
[[nodiscard]] const Now& now();
[[nodiscard]] int        kindOf(float km);
// The take after `was` of four, by a chance 0..1: never the same.
[[nodiscard]] int nextTake(int was, float chance);

} // namespace qvr::thundersound
