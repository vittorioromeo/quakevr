// vr_grass.hpp -- procedural 3D Quake-style grass on mossy/grassy floor surfaces (and aquatic kelp underwater).
//
// Automatically detects grassy/mossy/earthy floor brushes at map load (VR_NewMap / prepare), rejects vertical walls
// and steep slopes (normal.z < 0.70), samples underlying floor texels and baked lightmaps (including .lit RGB),
// classifies submerged blades via Mod_PointInLeaf (skipping lava/slime/solid, marking CONTENTS_WATER as undulating
// aquatic kelp), and packs compact per-instance attributes into spatially chunked 256x256 world buckets in one GPU
// VBO rendered via glDrawArraysInstanced with glprogs.grass (multiview-ready).
//
// Interactive bending reacts in real time to wind / underwater currents, players, enemies, projectiles, Box3D physics
// props and ragdoll limbs, a decaying elastic wake trail, and radial combat shockwaves (explosions / gunfire).

#pragma once

#include <glm/vec3.hpp>

namespace qvr::grass
{

// Registers console commands (vr_grass_info, vr_grass_test). Called once at client init.
void init();

// Rebuilds grass chunks and GPU VBO for cl.worldmodel (called from VR_NewMap prewarm).
void prepare();

// Releases GPU buffers (called on video shutdown / renderer teardown).
void shutdown();

// vr_grass_test / vr_grass_scan: their steps, once a host frame (VR_Frame).
void testFrame();

// Draws visible grass chunks in the opaque scene pass (VR_DrawSceneOpaque).
void draw();

// Debug > Grass > Texture Marks (grassmarks): its status lines (0 the texture aimed at, 1 its kind now and why, 2 its
// blades and mask, 3 the marks file). Showing them starts the aim's picking (each frame with the menu closed).
[[nodiscard]] const char* marksPageLine(int line);

// How much grass grows under `p` (vr_grasssound.cpp): 0 none (a bare floor, grass Off, under water, `p` more than `above`
// units over the grassy floor or under it, grout weeds), 1 a plain grassy floor, less on a sparse or banded one.
[[nodiscard]] float densityAt(const glm::vec3& p, float above);

// The height of the grassy floor under `p` (vr_grasshands.cpp: a hand in the blades), the highest within `above` units
// under it (or 6 over it); false: no grass face there (grass Off, a bare floor).
[[nodiscard]] bool turfBelow(const glm::vec3& p, float above, float& floorZ);

// The middle of the map's widest flat grassy floor (vr_grass_sound_test); false: none.
bool landSpot(glm::vec3& out);

// Spawns a radial blast/impact shockwave that whips nearby grass outward and springs back.
void addImpulse(const glm::vec3& pos, float radius, float strength);

// For vr_grass_burn_test (vr_grassburn.cpp): the grass built for this map with blades kept, a land blade's root (the
// whole map grown once), the next `draws` grass draws counted on the GPU and their samples kept once done.
[[nodiscard]] bool ready();
[[nodiscard]] bool landSample(glm::vec3& out);
void               probeStart(int draws);
[[nodiscard]] bool probeResult(unsigned long long& samples);

// grassshade (vr_grass_shadows, a trial): the blades within vr_grass_shadow_radius of `reach` (you) drawn depth only
// with `viewProj` (a light's shadow tile's: its framebuffer and viewport bound, vr_lighting.cpp) round the sphere
// `center`, `radius` (the light's reach). Returns the blades drawn (0: off, no grass there).
unsigned drawShadow(const float* viewProj, const glm::vec3& reach, const glm::vec3& center, float radius);
// Whether drawShadow would draw now (the trial on, grass built).
[[nodiscard]] bool shadowsOn();

} // namespace qvr::grass
