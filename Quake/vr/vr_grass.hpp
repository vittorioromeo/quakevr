// vr_grass.hpp -- procedural 3D Quake-style grass on mossy/grassy floor surfaces (and aquatic kelp underwater).
//
// Automatically detects grassy/mossy/earthy floor brushes at map load (VR_NewMap / prepare), rejects vertical walls
// and steep slopes (normal.z < 0.70), samples underlying floor texels and baked lightmaps (including .lit RGB),
// classifies submerged blades via Mod_PointInLeaf (skipping lava/slime/solid, marking CONTENTS_WATER as undulating
// aquatic kelp), and packs compact per-instance attributes into 256x256 world buckets.
// Each has a buffer of blades shared by the multiview and shadow draws.
//
// Interactive bending reacts in real time to wind / underwater currents, players, enemies, projectiles, Box3D physics
// props and ragdoll limbs, a decaying elastic wake trail, and radial combat shockwaves (explosions / gunfire).

#pragma once

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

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

// What grows on `texture` on this map, in words (the Texture Tweaks window's): 0 its kind now and why, 1 its blades and
// mask.
[[nodiscard]] const char* statusLine(const char* texture, int line);

// How much grass grows under `p` (vr_grasssound.cpp): 0 none (a bare floor, grass Off, under water, `p` more than `above`
// units over the grassy floor or under it, grout weeds), 1 a plain grassy floor, less on a sparse or banded one.
[[nodiscard]] float densityAt(const glm::vec3& p, float above, bool cover = true);

// vr_grass_sound_test's bare-floor sweep (grassshade2): every up-facing world floor that is not turf, sampled each 16
// units (8 in from its edges) at `above`: the points checked, those over a turf face within reach (silenced by the
// cover check: vrfiringrange's walkways over its terrain) and those densityAt still finds grass at (the first's spot).
struct BareFloorSweep
{
    int       checked      = 0;
    int       overTurf     = 0;
    int       grassy       = 0;
    int       turfChecked  = 0; // (the turf faces' own points too: those the cover check silences, a brush over them)
    int       turfSilenced = 0;
    int       turfGrownSilenced = 0; // (of those, where the blades still grow: their roots' leaf is open)
    glm::vec3 firstAt{0.f};
    char      firstTex[16]{};
};
[[nodiscard]] BareFloorSweep sweepBareFloors(float above);

// The height of the grassy floor under `p` (vr_grasshands.cpp: a hand in the blades), the highest within `above` units
// under it (or 6 over it); false: no grass face there (grass Off, a bare floor).
[[nodiscard]] bool turfBelow(const glm::vec3& p, float above, float& floorZ, bool* sparse = nullptr);

// On grout and height-masked turf, choose a real blade in the cut cell on this floor.
// xyz is its root, w its standing height. False for an empty cell or a swing above its tips.
[[nodiscard]] bool cutBlade(const glm::vec3& p, float floorZ, float height, glm::vec4& blade);

// Whether a cut at p can reach that turf without crossing a floor or static brush.
[[nodiscard]] bool cutReachesTurf(const glm::vec3& p, float floorZ);

// Regression fixture: a bare tile and a weed on the same live grout face.
[[nodiscard]] bool groutCutPair(glm::vec3& bare, glm::vec3& weed);

// Whether the grass chunk under `p` is grown now (vr_grass_cut_test: streamed away and back).
[[nodiscard]] bool chunkLive(const glm::vec3& p);
// geomodphys (vr_carvedecor.hpp): the blades rMin..rMax from `p` of the kept chunks a carved box meets: `all` grown,
// `shown` drawn (their floor still there); and the blades left out since the start (all chunks, each time checked).
void                             carvedBlades(const glm::vec3& p, float rMin, float rMax, int& all, int& shown);
[[nodiscard]] unsigned long long carvedDroppedBlades();
// grassblast: the blades shown again since the start (their floor back: the brush tool's undo after a blast).
[[nodiscard]] unsigned long long carvedBackBlades();
// grassblast (vr_grass_carve_check, the geomodphys test): the kept chunks' blades (`chunks`, `blades`), those left
// out of their buffers (`gone`), and how many differ from a plain check of every blade's floor (`differ`: 0).
void carveCheck(int& chunks, int& blades, int& gone, int& differ);
// The middle of the map's widest flat grassy floor (vr_grass_sound_test); false: none.
bool landSpot(glm::vec3& out);

// A blade's lean from upright (degrees) as the shader draws it now at `root` (16 tall, no lean of its own): the bend
// map's texel there through the frame's uniforms (vr_grass_hand_test: what is seen, not only what the map holds).
[[nodiscard]] float bladeLean(const glm::vec3& root);
// vr_grass_bend_info's lines for `at` (the bend map against it, its texel, the last frame's shapes over it).
// The bend map's centre as the frame's uniforms have it (vr_grass_hand_test: it stays with you).
[[nodiscard]] glm::vec3 bendCentre(); // (z 0)
void                    bendInfoAt(const char* who, const glm::vec3& at);

// Spawns a radial blast/impact shockwave that whips nearby grass outward and springs back.
void addImpulse(const glm::vec3& pos, float radius, float strength);
// Pellets landing together (including the impact message for a tracer) disturb one patch.
void shotImpact(const glm::vec3& pos);

// For vr_grass_burn_test (vr_grassburn.cpp): the grass built for this map with blades kept, a land blade's root (the
// whole map grown once), the next `draws` grass draws counted on the GPU and their samples kept once done.
[[nodiscard]] bool ready();
[[nodiscard]] bool landSample(glm::vec3& out);
// For vr_textweaks_reach_test: the blades kept to be read from the next build on; the builds so far; and the mean
// ground colour the blades on `texture` took, and how many they are.
void               keepBlades(bool keep);
[[nodiscard]] int  builds();
[[nodiscard]] int  bladeColour(const char* texture, glm::vec3& mean);
void               probeStart(int draws);
[[nodiscard]] bool probeResult(unsigned long long& samples);

// grassshade (vr_grass_shadows, a trial): the blades within vr_grass_shadow_radius of `reach` (you) drawn depth only
// with `viewProj` (a light's shadow tile's: its pass open, its viewport set, vr_lighting.cpp) round the sphere
// `center`, `radius` (the light's reach). Returns the blades drawn (0: off, no grass there).
unsigned drawShadow(const float* viewProj, const glm::vec3& reach, const glm::vec3& center, float radius);
// Whether drawShadow would draw now (the trial on, grass built).
[[nodiscard]] bool shadowsOn();
// grassshade2: which lights' tiles get the grass now: 0 none (off, or no grass), 1 the flashlight's, 2 every shadowed
// dynamic light's (vr_grass_shadows; vr_grass_shadow_bench's forced mode while it runs).
[[nodiscard]] int shadowMode();
// All lights: the most lights besides the flashlight a frame (vr_grass_shadow_lights), the nearest you.
[[nodiscard]] int shadowLightCap();
// A light's grass tiles begin. The first tile drawn updates the seat's windows at this eye.
void shadowLightBegin(const glm::vec3& eye);

} // namespace qvr::grass
