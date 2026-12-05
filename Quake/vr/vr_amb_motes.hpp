// vr_amb_motes.hpp -- dust motes and ash (ambshafts, his request 2026-12-05): tiny specks drifting in the light, made
// on the GPU. Each lit volume near you this frame (ambshafts::volumes(): sky shafts, spot cones, torches' and lamps'
// glows, lava's haze, your torch's beam, an explosion's site) gets a number of motes for its size, one instanced draw
// of camera-facing quads; the vertex shader places mote i from a hash of (i, the volume's seed) in the volume's box,
// drifts it with the grass's wind (Grass Wind) and a slow wander, wraps it back into the box, and lights it by the
// volume's falloff there: motes outside the light are dropped, so they show only in the light. Near fire some are ash:
// larger grey flakes rising with the heat (an explosion's falling slowly, fading over vr_amb_motes_ash_life). Nothing
// per mote on the CPU, no state: a mote's place is a function of the clock, the same on every client.
//
// Options > Display and Graphics > Dust Motes (vr_amb_motes: Off, Low 600, Medium 1600, High 4000 motes at most);
// tuning: Debug > Tunables > Graphics > Ambient > Dust Motes.

#pragma once

#include "Zancle/Vocabulary/Span.hpp"

#include "vr_amb_shafts.hpp"

namespace qvr::ambshafts::motes
{

void init();
void shutdown();
// Both effects off: the counts cleared.
void idle();
// Each eye's translucent pass, after the shafts: the motes of `volumes` (nearest first).
void draw(za::Span<const Volume> volumes);

// The last view's motes drawn, its draw calls, its ash flakes (about: the hot volumes' share).
[[nodiscard]] int lastDrawn();
[[nodiscard]] int lastDraws();
[[nodiscard]] int lastAsh();
// Debug > Ambient > Dust Motes: a stats line.
[[nodiscard]] const char* statsLine();

} // namespace qvr::ambshafts::motes
