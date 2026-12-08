// vr_voicenotes.hpp -- voice notes for playtesting (vr_notes): talk into the headset's microphone
// while playing, and each note is kept with where and what you were doing.
//
// Raise the off hand to your mouth, like a radio, and hold its upper face button (Y on Quest
// controllers) to talk; let go to save. With the hand elsewhere the button does what it is bound to.
// "+vr_note" does the same from a bound key (the flat screen, a keyboard). "+voicenote" is the keyboard's
// hold-to-record key (M by default, bound once where unbound: defaultKey; Key Bindings, Misc): with Voice Notes on, in
// a headset or on the flat screen (-flatscreenmode), the menu open or closed (Quake/keys.c Key_IsVoiceNote); the flat
// screen shows "REC" at its top middle (after the note's screenshot) and "Voice note saved" after. Each note's
// .txt begins with "mode: VR" or "mode: flat-screen". vr_note_test checks it all on a test tone (vr_test_note_tone).
//
// Each note is <game dir>/notes/<map>_<date>_<time>.wav (the microphone, 16-bit mono), a .txt
// beside it with the moment's context (map, position, view, health, armour, ammo, what each hand
// holds, the graphics preset, skill), and a screenshot taken as the note starts (Ironwail's own,
// in screenshots/, named by map and time). Misc/quakevr/transcribe_notes.py turns the notes into
// text with Whisper and collects them into notes/NOTES.md.
//
// The microphone is SDL's default capture device, or the first whose name contains vr_note_device
// (e.g. "Virtual Desktop"); "vr_note_devices" lists them. While recording, "REC" and the note's
// length float above the off hand, and the hand buzzes as a note starts and ends.

#pragma once

#include <glm/vec3.hpp>

namespace qvr::voicenotes
{

void init(); // commands

// The keyboard's voice note key (M: +voicenote), once, where unbound and no key has it (vr_note_keys; checkBindings_f).
void defaultKey();

// Once a frame (VR_BeginFrame): takes the microphone's samples, draws the indicator.
void frame();

// The off hand's upper face button, as input sees it: true if it starts or ends a note (the
// button's own key then stays untouched).
[[nodiscard]] bool offhandButton(bool pressed);

// The microphone's level for whoever listens (blowing on smoke): the same device as the notes', opened on its own while
// wanted. Call wantMicLevel() each frame it is needed: it opens on the first and closes some seconds after the last; no
// microphone: nothing said, the level stays 0. micLevel(): its RMS (0..1), smoothed over a fraction of a second
// (vr_test_mic_level: a fake one, none opened).
void                wantMicLevel();
[[nodiscard]] float micLevel();

// The capture device vr_note_device names (a part of its name), or null for the default (voice chat's too).
[[nodiscard]] const char* microphone(bool quiet);
// The meter's device being opened or closed on a worker (voice chat waits: SDL opens one device at a time).
[[nodiscard]] bool deviceBusy();

// Your mouth and the way you face, in the world: false with no head (not in VR).
[[nodiscard]] bool mouth(glm::vec3& at, glm::vec3& facing);

void shutdown();
// Waits for the files still being saved on the pool (notes' sounds, screenshots) and reports them (VR_Shutdown).
void finishWrites();

// A menu note: the note icon on each row at developer level (vr_menu.cpp) records one, tagged with that screen and
// entry. startMenuNote(title, lines) starts like +vr_note -- title is the note's one-line "page > entry" (the menu's
// status line shows it), lines its "menu:" context lines for the .txt -- but the menu's Enter, click or trigger stops
// it (VR_Menu_Key), not the off hand's release; with Voice Notes off (vr_notes 0) it says so and records nothing.
// recordingNow(): a note is up; menuNoteTarget(): a menu note's title while one records (null: no menu note).
void                      startMenuNote(const char* title, const char* lines);
void                      stopMenuNote();
[[nodiscard]] bool        recordingNow();
[[nodiscard]] const char* menuNoteTarget();

// The last note's base name (notes/<map>_<date>_<time>, no extension; empty before the first note), and how many of a
// note's files are still being written on the pool -- vr_menu_note_test waits on the latter.
[[nodiscard]] const char* lastNoteBase();
[[nodiscard]] int         noteFilesPending();

// The seconds the note recording now has gathered (0: none) -- vr_menu_note_test holds the menu note's start until it
// passes the shortest note, whatever the frame rate.
[[nodiscard]] double noteRecordedSeconds();

} // namespace qvr::voicenotes
