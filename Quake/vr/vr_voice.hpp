// vr_voice.hpp -- the player's voice: masculine (Quake's recordings) or feminine (vr_voice 1; Player Appearance >
// Voice). No new recordings: as each of the player's own voice sounds loads (S_LoadSound: VR_SndVoice), Quake's is
// raised vr_voice_pitch semitones by TD-PSOLA (pitch-synchronous grains laid closer together; the duration kept) and
// its formants vr_voice_formant percent by the same grains read faster (their spectral envelope stretched up), so it
// sounds like a woman's voice rather than a sped-up man's. Upsampled to the mix's rate first (windowed sinc), written
// back at it (16-bit). A change of the settings frees those sounds, so they load again as they next play.
// archive/ROUND22.md, "Feminine voice".
//

#pragma once

#include "Zancle/Container/Vector.hpp"

// VR_SndVoice (snd_mem.c calls it) is declared in vr_api.h.

namespace qvr::voice
{

void init(); // the settings' callbacks, the commands (vr_voice_test, vr_voice_export, vr_voice_hear, vr_voice_info)

[[nodiscard]] bool isVoice(const char* name); // one of the player's own voice sounds (voiceSounds), "player/pain1.wav"

// (mpsync, his item 11) Each player's sounds in his own voice: Quake's names are his recordings as they are; the
// feminine copy of one is "vr/fem/<its name>" (VR_SndDerived loads Quake's under it, VR_SndVoice transforms it). A
// sound started on player entity N (S_StartSound: VR_SndVoiceOf) is his copy by his vr_voice (mpavatar::voiceOf:
// yours, or his calibration's), so a change of yours is heard by everyone and never changes the others' voices.
// The name under the feminine prefix, or nullptr: not a feminine copy's name.
[[nodiscard]] const char* feminineBase(const char* name);

// `in` (-1..1 at inRate) pitched up `semitones` with its formants raised `formantPercent`, into `out` (at outRate,
// the same duration); `voicing`: YIN's threshold (vr_voice_voicing). Any thread's: no shared state.
void transform(const za::Vector<float>& in,
               int                      inRate,
               int                      outRate,
               float                    semitones,
               float                    formantPercent,
               float                    voicing,
               za::Vector<float>&       out);

// The feminine copies made before their first use (a transform is 1-11 ms on a PC, in the frame of the pain or jump).
void prepare();   // a map's load, vr_voice 1: all made on the job pool and loaded; nothing for those loaded already
void heardSoon(); // another player has that voice (his calibration came in): made by frame()
void frame();     // once a host frame: after heardSoon or a changed setting, one begun and one taken in a frame

} // namespace qvr::voice
