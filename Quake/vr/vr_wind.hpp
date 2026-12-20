// vr_wind.hpp -- the map's gusts of wind (vr_weather.hpp: how often, how strong, how long): one wind for all that reads
// it, the grass, the moss, the trees' boughs, the dust, the rain's slant and the sound, so that they bend together.
//
// - Now and then a gust: each its own time, strength (`share` of the map's), length and way (`turn` off the map's), rising
//   in a third of its length and dying down slower. Two are known at a time, the last and the next: never more at work.
// - It comes over the field as a front, along its own way, at vr_wind_front units a second: a place hears of it earlier
//   or later than the map's middle by up to LATE_MOST seconds. Beyond that the field bends at once.
// - Run by the game's clock (cl.time, taken once a host frame): still in a pause, slower in slow motion, the same for
//   both eyes, every seat and every portal. The shaders read it from the frame data (Wind, QVR_WIND_GLSL), the same curve
//   as at() here. The steady wind is each reader's own, as before (vr_grass_wind, the map's `wind`).
// - A map without `gust` has none: every number 0.
#pragma once

#include <glm/ext/vector_double2.hpp>
#include <glm/vec2.hpp>

namespace qvr::gusts
{

struct Gust
{
    double start{0.0};  // cl.time, at the map's middle
    float  length{1.f}; // seconds
    float  share{0.f};  // of the map's strength: SHARE_LEAST..1
    float  turn{0.f};   // degrees off the map's way
};
constexpr float SHARE_LEAST  = 0.6f;
constexpr float LENGTH_LEAST = 0.6f; // a gust's length, times the map's: from this
constexpr float LENGTH_MOST  = 1.4f; // ... to this
constexpr float LATE_MOST    = 1.2f;

void reset();                      // a map's load
void frame(const glm::vec2& head); // once a host frame, before the views; `head`: the first seat's

// Whether this map has gusts.
[[nodiscard]] bool gusty();
// The gust at `p` now: the way it blows, as long as it is strong (0: calm; 1 the strongest a map can have).
[[nodiscard]] glm::vec2 at(const glm::vec2& p);
// How far the gusts have carried the air past `p` since the map's load, at 1 unit a second for a strength of 1 (what is
// carried along: the rain, the dust; taken into its box by whoever reads it).
[[nodiscard]] glm::dvec2 carried(const glm::vec2& p);

// The gust at the head this host frame, and what the gusts there have carried since the load: for what is drawn round
// each eye (the rain), so that both eyes, every seat and every portal put it in one place though each stands elsewhere
// in the front.
struct Air
{
    glm::vec2  gust{0.f};
    glm::dvec2 carried{0.0};
};
[[nodiscard]] const Air& air();

[[nodiscard]] double clock(); // the gusts' clock: the game's, as taken this host frame

// The gust at work or the last (0) and the next (1).
[[nodiscard]] const Gust& gust(int i);
[[nodiscard]] int         count();     // gusts begun since the load
[[nodiscard]] float       strongNow(); // the gust at the map's middle
[[nodiscard]] double      nextIn();    // seconds to the next one's start there (below 0: begun)
void                      blowNow();   // the next one at once (the studio's button)
[[nodiscard]] Gust        sample();    // one as the next would be drawn, `start` the pause before it (the test's)

// The curve of a gust over its length, 0..1, and its sum from its start (1 at the curve's top for its whole length
// would be 1): the shader's QvrGustShape.
[[nodiscard]] float  shape(float u);
[[nodiscard]] double shapeSum(double u);

void registerCommands();

} // namespace qvr::gusts
