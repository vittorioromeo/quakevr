// vr_rain.hpp -- the rain's drops and splashes, on the GPU (vr_weather.hpp: how much, on which maps).
//
// - Made as the dust motes are (vr_amb_motes.hpp): instanced quads the vertex shader places from a hash, nothing per drop
//   on the CPU and no state: drop i falls through a tall box round the eye and comes in again at its top somewhere else
//   (its place a hash of i and of how many times it has fallen), so a drop's place is the world's and the clock's alone:
//   turning or moving the head doesn't drag the rain along, and both eyes see the same drops. Two boxes: many drops near,
//   fewer and farther ones behind them.
// - The look: a streak of whole pixels, one to vr_rain_pixels across, as Quake's particles: no blur; lit by the baked
//   light where it is (vr_rainmap.hpp), by the dynamic lights near (your flashlight, shots, fires) and hardly there in
//   the dark. Gone within vr_rain_near units of the eye.
// - Where the map says the column's rain ends, the streak is cut off; a dry column has none. Splashes: a few pixels
//   thrown up on the ground, a ring of pixels on a liquid (no real ripple: those are few, and the swimmers').
// - Drawn per view in the translucent pass, depth-tested: a split screen's seats, a portal's far room (its drops round
//   that view's eye, by that place's shelter) and both eyes right by themselves. Not with the eye in a liquid.
#pragma once

#include <glm/vec3.hpp>

struct qvk_cmd;

namespace qvr
{
class SeatStep;
}

namespace qvr::weather
{
struct Weather;
}

namespace qvr::rain
{

void draw(qvk_cmd* cmd, const weather::Weather& w);
// Once a host frame in the rain: some of the drops near you on a liquid make a real ripple (water::addRipple), the rest
// are the shader's rings.
void ripples(const weather::Weather& w);
// Whether a roof is over the player's own eyes, coming and going over a third of a second: the drops outside plainer.
void roof(const SeatStep& own);
void idle(); // nothing drawn this view: the counts cleared
void release();

// The last view's drops and splashes asked for (those in a dry column are dropped by the shader).
[[nodiscard]] int lastDrops();
[[nodiscard]] int lastSplashes();
// The GPU's ms for a view's rain, a frame or two ago (timed only while asked for: the Weather Studio's line).
[[nodiscard]] double gpuMs();
// The shader's placement on the CPU, for the test: of the view at `eye`, how many drops show, and how many of those
// shown are where no rain falls (must be 0). `lowest`: the least height of a drop's end over its column's floor.
struct Count
{
    int   shown{0}, wrong{0}; // wrong: under a roof by the world itself
    int   edge{0};            // ... but within a cell of its edge
    float lowest{1e9f};
    // the first one wrong: where, how far up the world lets it see, and the fall the map says
    glm::vec3 wrongAt{0.f};
    float     wrongClear{0.f}, wrongTop{0.f}, wrongBottom{0.f};
};
[[nodiscard]] Count count(const glm::vec3& eye);

void registerCommands();

} // namespace qvr::rain
