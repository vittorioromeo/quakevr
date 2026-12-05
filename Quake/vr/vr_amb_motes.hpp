// vr_amb_motes.hpp -- dust motes and ash (ambshafts, his request 2026-12-05): tiny specks drifting in the light, made
// on the GPU. Each lit volume near you this frame (ambshafts::volumes(): spot cones, torches' and lamps'
// glows, lava's haze, your torch's beam, an explosion's site) gets a number of motes for its size, one instanced draw
// of camera-facing quads; the vertex shader places mote i from a hash of (i, the volume's seed) in the volume's box,
// drifts it with the grass's wind (Grass Wind) and a slow wander, wraps it back into the box, and lights it by the
// volume's falloff there: motes outside the light are dropped, so they show only in the light. Near fire some are ash:
// larger grey flakes rising with the heat (an explosion's falling slowly, fading over vr_amb_motes_ash_life). Nothing
// per mote on the CPU, no state: a mote's place is a function of the clock, the same on every client.
// ambshafts2 (his words: "too big/smooth/circular", "flicker and move very rapidly ... when the flashlight is on"):
// a mote is a solid square of whole pixels like Quake's particles, its size from its distance, at most
// vr_amb_motes_pixels across. A moving light's (your torch's beam) motes are fixed in the world (world tiles of 64
// units, a few each): the beam sweeps over them. They used to ride in the beam's box, scaled by its traced length, so
// every turn of the hand or change of the beam's reach moved them all (hundreds of units a second); and the beam took
// the view's budget first, so the other lights' motes popped as its size changed. Now it has its own budget.
// shaftsold: the sky's motes sit in the sun volume's lit air: its lit 128-unit cubes near you (VolumeKind::Sun) get
// world tiles' motes like the beam's, each lit by the baked light where it is (the vertex shader samples the volume's
// 3D texture), so only motes in a shaft's light show; their own budget (twice the level's).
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
// The last view's motes in a moving light (your torch's beam).
[[nodiscard]] int lastMoving();
// The last view's motes in the sun volume's lit cubes (drawn: lit and unlit).
[[nodiscard]] int lastSun();
// Of the sun cubes' motes in `volumes` now, how many are lit (the shader's placement mirrored; `light` their least
// baked sun light seen, 1 when none): the test's proof they sit in the lit air.
[[nodiscard]] int litSunMotes(za::Span<const Volume> volumes, float& least);
// A moving light's world tiles (0: over the most a moving light may cover, so not drawn).
[[nodiscard]] int movingTiles(const Volume& v);
// The speed probe (once a host frame, only while asked: these calls, its command, for 0.5 s): how fast lit motes moved
// in the world since the last frame, units/s: [0,1] your torch's beam's (mean, most), [2,3] the beam's the old way
// (riding in its box), [4,5] the nearest still light's (or the sun volume's nearest lit cube); lit[] how many were
// measured of each.
void lastSpeeds(float out[6], int lit[3]);
// Debug > Ambient > Dust Motes: a stats line.
[[nodiscard]] const char* statsLine();
// and the speed probe's line (vr_amb_motes_speed_info).
[[nodiscard]] const char* speedLine();

} // namespace qvr::ambshafts::motes
