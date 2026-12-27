// vr_lightning.hpp -- the map's storm (vr_weather.hpp: `lightning` and its keys): when it strikes, its flash and its bolt.
// The thunder after it: vr_thundersound.hpp.
//
// - A strike: some seconds after the last one (flashmin..flashmax), so many km off (strikenear..strikefar), some way round
//   you; 2 to 4 uneven flickers; with a bolt in the sky for a share of them (`bolts`). Far off: it meets nobody.
// - Who sees it: each strike is drawn from its number by a hash, its time by the game's clock. In a game with others (and
//   its demo) the hash starts from the map's name, so everyone there sees the same ones with nothing on the network
//   (with the same weather.txt); alone each load has other ones. The studio's Strike Now is one's own.
// - The light: the sky's shaders brighten the sky round the strike and draw the bolt (QvrSkyFlash in shaders/sky/flash.glsl), so it lies behind
//   everything and at no depth of its own. The ground, the walls, the grass and the liquids take the flash where the
//   rain's map (vr_rainmap.hpp) says the sky reaches, models where they stand: none of it under a roof. The Quest has no
//   rain map in its world's shader (QVR_WET in shaders/world/world.frag): there the sky, the rain and the models flash, the ground doesn't.
// - Comfort: never more than 3 flashes in any second, the light's top held (vr_glsl_flash.h), and the player's own
//   vr_storm_flashes: 2 Full, 1 Soft (one slow swell, much dimmer, no flicker), 0 Off (no flash, no bolt; the thunder stays).
// - A map without `lightning`: no strikes, every number 0, no shader takes the branch.
#pragma once

#include <glm/vec3.hpp>

#include "Zancle/Base/IntTypes.hpp"

namespace qvr::lightning
{

constexpr int    PULSES_MOST = 4;
constexpr double APART = 2.4; // seconds at the least between two strikes' starts: no second has both their flickers
constexpr float  SOUND_KM_S = 0.34f; // the thunder's way to you

struct Strike
{
    double  at{0.0};  // cl.time
    float   km{1.f};  // how far off
    float   way{0.f}; // radians: where, 0 +X
    za::U32 seed{0};  // its bolt's shape
    bool    bolt{false};
    int     pulses{0};                                                     // 0: none yet
    float   start[PULSES_MOST]{}, top[PULSES_MOST]{}, fall[PULSES_MOST]{}; // each flicker: seconds, 0..1, seconds
};

void reset(); // a map's load
// Once a host frame, before the views: the game's clock, the map's name, whether others play in it.
void                 frame(double time, const char* map, bool others);
[[nodiscard]] double time(); // the clock it was told

// Whether this map has a storm.
[[nodiscard]] bool stormy();
// Whether a flash may light the ground here (the rain's map wanted for it).
[[nodiscard]] bool wantsMap();
// Whether one is alight this frame, as the player has it.
[[nodiscard]] bool lit();
// The flash on what lies open now (lightmap units: 0.5 is Quake's full light).
[[nodiscard]] const glm::vec3& light();
// How much of it reaches p: 0 under a roof .. 1 in the open.
[[nodiscard]] float openAt(const glm::vec3& p);

[[nodiscard]] const Strike& last();
[[nodiscard]] int           count();  // strikes since the load
[[nodiscard]] double        nextIn(); // seconds
void                        strikeNow();

// A strike's light `t` seconds after its start, 0..1; soft: as vr_storm_flashes 1 has it (times SOFT).
constexpr float     SOFT = 0.35f;
[[nodiscard]] float shape(const Strike& s, float t, bool soft);
// Its bolt's, 0..1: there with each flicker, gone between two and 0.2 s after the last; soft: one that fades, at SOFT.
[[nodiscard]] float boltShape(const Strike& s, float t, bool soft);
// Strike number k of `seed`'s row, the one before it at `from` (the test's, too).
[[nodiscard]] Strike drawn(za::U32 seed, za::U32 k, double from);
// The first one of `seed`'s row after `time`: what one who joins then sees next.
[[nodiscard]] Strike after(za::U32 seed, double time, za::U32* number = nullptr);

void registerCommands();

} // namespace qvr::lightning
