// vr_amb_shafts.hpp -- light shafts (ambshafts, his request 2026-12-05: "light shaft effects in general, because we
// don't have those"): visible light in the air, analytic geometry placed at the map's load, no ray marching.
//
// - Sky openings: the sky faces of the world over a room (ceilings) or beside it (windows), joined into openings by
//   their shared edges; an opening no larger than vr_amb_shafts_max_area is pushed out along the map's one sun
//   direction (sunDirection: the worldspawn's _sunlight_mangle / _sun_mangle or a "_sun" light's, else straight down
//   leaning by vr_amb_shafts_slant toward vr_amb_shafts_yaw), so every sky shaft of a map is parallel (ambshafts2: a
//   window's no longer went along its own normal); a window the sun does not shine through has none. Each corner
//   traced to the world (the shaft stops where a floor or wall does), its colour from the floor light it lands on.
// - The map's light entities: glows round torches and flames (their light style's flicker), cones under spot lights
//   ("target"/"mangle"), optionally plain bright lamps; a haze over lava faces.
// - Dynamic lights (High): a glow round each (shots, flashes, explosions).
// Drawn in each eye's translucent pass (VR_DrawSceneTranslucent) with one program: the static ones from one vertex
// buffer made at the load (the shafts near the view drawn, a range each), the dynamic glows from a small upload. The
// look is the fragment shader's: a face seen face-on stands for a long way through the lit air, edge-on for none
// (soft edges), faded along the shaft, near the eye and far off, soft against the scene's distances, with drifting
// 3D value noise for dust and a fine dither. Deterministic per map: the same on every client, no network.
//
// Options > Display and Graphics > Light Shafts (vr_amb_shafts: Off, Low = the sky's, Medium = + torches, spots and
// lava, High = + dynamic lights and farther); tuning: Debug > Tunables > Graphics > Ambient > Light Shafts; tools:
// Debug > Ambient > Light Shafts. The dust motes (vr_amb_motes.cpp) are lit by the same volumes (volumes()).

#pragma once

#include <glm/vec3.hpp>

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Vocabulary/Span.hpp"

namespace qvr::ambshafts
{

// A lit volume of air near the view this frame (the dust motes' sources): a box from `base` along `axis` for
// `length`, `radius` across each way; its shape and falloff by `kind`.
enum class VolumeKind : int
{
    Shaft  = 0, // a column (sky shaft, lava haze): brightest in its middle, faded at both ends
    Cone   = 1, // a cone from `base` (a spot light, your torch): `radius` the cone's at `length`
    Sphere = 2, // round `base` + axis * length / 2 (a glow, a lamp, an explosion's ash)
};
struct Volume
{
    glm::vec3  base{0.f};
    float      length{0.f};
    glm::vec3  axis{0.f, 0.f, -1.f};
    float      radius{0.f};
    glm::vec3  color{0.f}; // the light's, its strength in it (0..~1.5)
    VolumeKind kind{VolumeKind::Shaft};
    float      hot{0.f};  // 0..1: fire near (torches, flames, lava, an explosion's site): some of its motes are ash
    float      rise{0.f}; // units/s its ash rises (negative: falls)
    za::U32    seed{0};   // fixed for a source (its motes stay its own)
    float      fade{1.f}; // 0..1 (an explosion's ash fading)
    // A light that moves (your torch's beam): its motes are fixed in the world (world tiles) and the light sweeps over
    // them, instead of riding in its box (which raced them round with every turn of the hand; ambshafts2).
    bool moving{false};
};

// Registers the console commands (vr_amb_shafts_info, _goto, _rebuild, _probe, vr_amb_shafts_test). Client init.
void init();
// The map's load (VR_NewMap prewarm): the shafts and glows placed, their vertex buffer made.
void prepare();
// Renderer teardown: the buffer and program freed.
void shutdown();
// vr_amb_shafts_test: its steps, once a host frame (VR_Frame).
void testFrame();
// Each eye's translucent pass (VR_DrawSceneTranslucent).
void drawTranslucent();

// This frame's lit volumes near the view, nearest first (made once a frame; empty when both effects are off).
[[nodiscard]] za::Span<const Volume> volumes();

// Debug > Ambient > Light Shafts: its stats lines (0 placed, 1 drawn last frame, 2 memory and cost).
[[nodiscard]] const char* statsLine(int line);

} // namespace qvr::ambshafts
