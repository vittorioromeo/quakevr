// vr_grasssound.hpp -- the grass's sounds (grasssound; his words 2026-12-05: "subtle sounds when crushing grass and moving
// through it"; docs/vr-port/archive/ROUND26.md, "grasssound"): a quiet rustle for whatever moves through grass (your feet and
// body walking or running, your hands brushing through the blades, monsters, other players, props, gibs and bodies
// dragged or sliding), and a soft crush for whatever comes down on it (a body, a crate, a gib, you landing) or you lying
// down on it. Synthesised (quakevr/sound/vr/grass/, Misc/quakevr/make_grass_sounds.py).
//
// - How much grass: grass::densityAt under the thing (0: a bare floor, grass Off, under water, or the thing high over the
//   floor: silent), times the volume.
// - Rustles: one each vr_grass_sound_stride units moved through grass (a hand's: vr_grass_sound_hand_stride), at most one
//   each vr_grass_sound_gap s per thing, louder with its speed (walk_vol at walk_speed up to run_vol at run_speed), never
//   slower than vr_grass_sound_min_speed: standing still is silent. A random take, a pitch jitter, from where it is.
// - Crushes: a fall faster than vr_grass_sound_crush_speed stopping on grass (its weight by its size), or your eyes going
//   under vr_grass_sound_lie_height over your feet on grass.
// - Client side: each client hears what it sees (the grass is the client's own and the same for everyone: no network
//   traffic). Things are the client's entities (their networked moves), you and your hands the client's own.
// - vr_grass_sound 0: none; the tuning: Debug > Tunables > Sound > Grass; vr_grass_sound_debug 1 prints each one.
#pragma once
#include <glm/vec3.hpp>

namespace qvr
{
class WorldStep;
}

namespace qvr::grasssound
{

// Once a frame (vr_view.cpp, the view's effects), the hands posed: the rustles and crushes, and vr_grass_sound_test.
void frame(const WorldStep& step);

// One moving bend contact per hand (player 0 for the nearest loose prop).
void brush(int player, int hand, const glm::vec3& at, float speed, double now, float dt);

// A tree's boughs brushed at `at` by something moving at `speed` (vr_treeboughs.cpp): the grass's rustle by a hand, at
// most one each vr_grass_sound_gap after `last`, which it moves.
void leaves(const glm::vec3& at, float speed, double& last, double now);

// Rustles played so far this map by your hands (`hands`) or your feet (vr_grass_hand_test).
[[nodiscard]] int rustles(bool hands);

// vr_grass_sound_test (once at client init).
void registerCommands();

// VR_NewMap's prewarm: the takes loaded, on a map with grass or trees (the first rustle's frame loaded nine of them:
// 3-6 ms on the Quest 3, astraquest).
void prepare();

} // namespace qvr::grasssound
