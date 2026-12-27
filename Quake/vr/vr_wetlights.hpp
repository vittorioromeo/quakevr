// vr_wetlights.hpp -- the lights mirrored on wet ground (vr_weather.hpp, WetLights in shaders/ambient/rainmap.glsl): which, and how strongly.
//
// - The sun or moon, the map's lights, and the torches: a torch that can be taken off its wall has its reflection where
//   its flame is (on its wall, in a hand, thrown, on the ground), as bright as its fire, and none once it is out.
// - At most QVR_WET_LIGHTS at once, the strongest for the place you stand. One that should go fades out before its place
//   is given to another, and one that comes fades in, so none comes or goes at once; behind your back they change freely.
// - Seen: what you can't see, its reflection doesn't show either. Asked along five lines, from the eye and from a step to
//   each side of it: a post takes a part of it at most, a wall all of it, its corner little by little.
// - The flashlight, muzzle flashes, explosions and rockets are not here: their light's own sheen lies on wet ground
//   already (QVR_WORLD_FS_WET_SHEEN).
#pragma once

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

namespace qvr::wetlights
{

inline constexpr float reach = 1100.f; // units: none from further than this off the place it lies on

struct Lights
{
    int              count{0};
    const glm::vec4* at{nullptr}; // two each: xyz (w 1: where it is, 0: the way to it), then its colour
};
// This frame's (chosen once a frame, for the first eye that asks).
[[nodiscard]] Lights frame();
// The map's lights read now if they are not yet (frame does it too: a hitch where it is first asked).
void prepare();

// For the list (vr_weather lights) and the test.
struct View
{
    glm::vec3 at{0.f};
    int       entity{-1};            // the torch it follows (-1: the map's own)
    bool      taken{false};          // ... off its wall
    float     seen{0.f}, shown{0.f}; // 0..1: how much of it is in sight; how strong it is drawn (its slot's fade too)
    bool      straight{false};       // nothing in the way of the eye's own line to it
    float     worth{0.f};            // what it is chosen by
};
[[nodiscard]] int  count();
[[nodiscard]] View view(int i);
void               print(bool all); // vr_weather, vr_weather lights (each one in reach)
void               forget();        // a map's load

} // namespace qvr::wetlights
