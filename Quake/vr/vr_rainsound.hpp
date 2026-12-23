// vr_rainsound.hpp -- the rain heard (vr_weather.hpp): placed sounds through the spatial audio, so that walls muffle them
// and rooms ring with them as any other.
//
// - The bed: the open rain (rain_light_bed), from four sides of you. Each side plays as loud as the sky is open that way
//   (the rain map round your head, vr_rain_open_radius units), from where it is open: under a roof it comes in through
//   the door, and it swells and sinks as you walk, never in a jump.
// - The roof: under one, the patter of the rain on it (rain_roof_wood, rain_roof_stone) from above, fainter the thicker.
// - Near: up to three places in the rain round you, each with what it falls on there (rain_on_water, rain_on_stone,
//   rain_on_foliage, rain_roof_wood for planks), moved as you walk (faded out first).
// - Single drops (drop1 to drop4) now and then, close by.
// - quakevr/sound/vr/weather/<name>.wav; a file that isn't there is simply not heard. Looked at ten times a second, and
//   traces only to find a new place: no work a frame to speak of. Off (the toggle, a map without rain): silent.
#pragma once

#include <glm/vec3.hpp>

namespace qvr::rainsound
{

void prepare();                    // a map's load: the files there are
void frame(const glm::vec3& head); // once a host frame

// For the test and the studio: how open it is round your head (0..1), the voices playing, and how loud the bed, the
// roof and the near ones are wanted now (0..1 each, before the volume).
struct Now
{
    float open{0.f}, bed{0.f}, roof{0.f}, nearby{0.f};
    int   voices{0}, files{0};
    bool  woodRoof{false};
};
[[nodiscard]] const Now& now();

} // namespace qvr::rainsound
