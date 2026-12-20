// vr_flame_wind_test.hpp -- vr_flame_wind_test: the wind on the flames (vr_flamewobble.hpp): those under the open sky
// bend with a gust, those under a roof stand, one carried from the one to the other eases upright; none of it without a
// wind. On a map with flames of both kinds (vrstart). Nothing written: the map's weather is as before at its end.
#pragma once

namespace qvr::flamewindtest
{

void registerCommands();
void frame(); // once a host frame on a map, after the gusts' (vr_weather.cpp)

} // namespace qvr::flamewindtest
