// vr_ropeshadow.hpp -- ropeshadow: the climbable ropes, chains and poles cast shadows from the shadowed dynamic lights
// (vr_rope_shadows: Off, your flashlight's, or every shadowed dynamic light's: rockets, explosions, muzzle flashes, the
// taken torches). Each rope near such a light is a plain tube round its drawn curve (a chain's a little thinner than
// its links: light passes through them), made once a shadow pass for every light and drawn depth only into the light's
// tiles of the shadow atlas (vr_lighting.cpp VR_RenderShadowMaps), after its world, doors and models: a draw a run of
// ropes a tile, no lighting. The pass is per light, never per eye (one in VR, multiview or not). The map lights' cached
// shadows are not touched (their moving casters only: monsters, you).
//
// vr_rope_shadow_info: the last pass's lights, tiles, ropes, rings, draws. vr_rope_shadow_test [map] (vrropesdemo):
// Off / Flashlight / All Lights against a test light by a chain and a rope, a light reaching no rope, and your
// flashlight. vr_rope_shadow_bench [frames] [mode]: the frame off then on (a real clock run).

#pragma once

#include <glm/vec3.hpp>

namespace qvr::ropeshadow
{

void init(); // the commands
// In a map's load (VR_NewMap's prewarm): the depth program made, when Rope Shadows is on (no first-use hitch).
void warm();
// The setting (vr_rope_shadows), or the test's or bench's forced mode while one runs: 0 Off, 1 Flashlight, 2 All.
[[nodiscard]] int mode();

// A shadowed dynamic light of the pass (vr_lighting.cpp): `ropes` when its tiles get the ropes.
struct Light
{
    glm::vec3 origin{0.f};
    float     radius{0.f};
    int       key{0};
    bool      spot{false};
    bool      flashlight{false};
    bool      ropes{false};
};
// Once a shadow pass, before its dynamic lights' tiles: the ropes within the reach of any light that gets them made
// into tubes and uploaded (the frame's upload buffer). False: no rope near any.
bool beginPass(const Light* lights, int count);
// A light's tile (`viewProj`, its viewport set, the atlas bound): the ropes reaching the sphere `center`, `reach` and
// in the tile, drawn depth only. `key`: the light's; `flashlight`: your flashlight's (counted: vr_rope_shadow_test).
void drawTile(const float* viewProj, const glm::vec3& center, float reach, int key, bool flashlight);

// Once a host frame, after it is drawn: the test's and bench's steps.
void frame();

} // namespace qvr::ropeshadow
