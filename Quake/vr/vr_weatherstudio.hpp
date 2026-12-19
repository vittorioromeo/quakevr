// vr_weatherstudio.hpp -- the Weather Studio (vr_weatherstudio; flat screen): a small ImGui window over play that sets
// this map's rain, wind and their sounds live (vr_weather.hpp), shows where it is sheltered, and saves it for the map
// or its whole campaign. Nothing is written without Save.
#pragma once

namespace qvr::weatherstudio
{

void               init();     // vr_weatherstudio [open|close|toggle]
void               frame();    // once a host frame, before the other ImGui tools' (it closes when one opens)
void               shutdown(); // the window closed, the input given back
[[nodiscard]] bool open();

// The test's: the window opened or shut; the mouse put on the widget of this name and pressed (several frames: false
// until it is done; a name that isn't there is done at once, `found` false).
void               show(bool on);
[[nodiscard]] bool click(const char* name, bool& found);
// The rain map from above was drawn: its sheltered and rained-on texels.
void mapCounts(int& sheltered, int& rained);

} // namespace qvr::weatherstudio
