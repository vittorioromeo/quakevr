// vr_windsound.hpp -- the map's wind heard (vr_weather.hpp: `windsound`; vr_wind.hpp), with rain or without.
//
// - Two loops: a quiet bed (wind_bed) as strong as the map's steady wind, and the gusts (wind_gust), as loud as the gust
//   at your head is strong at that moment: heard to come, swell and die down with what you see bend, however long it is.
// - Each from two halves round you, where the sky is open on them (vr_weathersound.hpp): plain outdoors; under a roof
//   weaker the less is open, and duller, coming in from outside through the walls (the spatial audio).
// - quakevr/sound/vr/weather/<name>.wav; a file that isn't there is not heard. The player's sound volume rules all.
#pragma once

#include <glm/vec3.hpp>

namespace qvr::windsound
{

void prepare();                    // a map's load: the files
void frame(const glm::vec3& head); // once a host frame

// For the test and the studio: the files there are, the voices playing, how loud each is wanted now (0..1, before the
// volume) and how open it is round your head.
struct Now
{
    int   files{0}, voices{0};
    float bed{0.f}, gust{0.f}, open{0.f};
};
[[nodiscard]] const Now& now();

} // namespace qvr::windsound
