// vr_amb_shafts.hpp -- light shafts (ambshafts, his request 2026-12-05: "light shaft effects in general, because we
// don't have those"): visible light in the air.
//
// - The sky's light: the baked sun volume (vr_amb_sunvol.hpp, shafts3), ray-marched per pixel, along the map's one sun
//   way (sunDirection: the worldspawn's _sunlight_mangle / _sun_mangle or a "_sun" light's, else straight down leaning
//   by vr_amb_shafts_slant toward vr_amb_shafts_yaw, or the way round that shines through the most sky openings). The
//   old sky prisms (each opening's outline pushed along the sun, shaded by facing) were removed (shaftsold).
// - The map's light entities: glows round torches and flames (their light style's flicker), cones under spot lights
//   ("target"/"mangle"), optionally plain bright lamps; a haze over lava faces.
// - Dynamic lights (High): a glow round each (shots, flashes, explosions).
// Drawn in each eye's translucent pass (VR_DrawSceneTranslucent): the sun volume's march, then the glows, cones and
// lava with one program: the static ones from one vertex buffer made at the load (those near the view drawn, a range
// each), the dynamic glows from a small upload. Their look is the fragment shader's: a face seen face-on stands for a
// long way through the lit air, edge-on for none (soft edges), faded near the eye and far off, soft against the
// scene's distances, with drifting 3D value noise for dust and a fine dither. Deterministic per map: the same on every
// client, no network.
//
// Options > Display and Graphics > Light Shafts (vr_amb_shafts: Off, Low = the sky's, Medium = + torches, spots and
// lava, High = + dynamic lights and farther); tuning: Debug > Tunables > Graphics > Ambient > Light Shafts; tools:
// Debug > Ambient > Light Shafts. The dust motes (vr_amb_motes.cpp) are lit by the same volumes (volumes()): in the
// sky's light, the sun volume's lit cubes (VolumeKind::Sun).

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
    Shaft  = 0, // a column (lava haze): brightest in its middle, faded at both ends
    Cone   = 1, // a cone from `base` (a spot light, your torch): `radius` the cone's at `length`
    Sphere = 2, // round `base` + axis * length / 2 (a glow, a lamp, an explosion's ash)
    Sun = 3, // a cube of the sun volume's lit air: `base` its low corner, `axis` * `length` its diagonal; moving (world
             // tiles), its motes lit by the baked light where they are (vr_amb_sunvol.hpp; shaftsold)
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

// Whether light shafts may be drawn here (questdefaults, his call 2026-12-07: "Disable light shaft on quest"): false on
// Android (and the PC's fake-Android mode, -fakeandroid), whatever vr_amb_shafts holds (a config from a PC, a preset):
// the level is 0 there and its menu row greyed. Motes can still use the sun volume.
[[nodiscard]] bool allowed();

} // namespace qvr::ambshafts
