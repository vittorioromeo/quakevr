// vr_weather_test.hpp -- the weather's own test (vr_weather_test): its file, the shelter, a roof blown open, the
// toggle, the Weather Studio. On any map with sky and a roof (vrstart, e1m1), in a file of its own.
#pragma once

#include <glm/vec3.hpp>

namespace qvr::weathertest
{

void registerCommands();
void frame(); // once a host frame

// A place to stand in the open, well away from anything, and one under a roof with no rain for a good way round (the
// rain map ready); false: none on this map.
[[nodiscard]] bool openPlace(glm::vec3& at);
[[nodiscard]] bool dryPlace(glm::vec3& at);

} // namespace qvr::weathertest
