// vr_motion.hpp -- the motion recorder (docs/vr-port/MOTIONS.md): takes of the player's motions for
// tuning the melee, recorded in the headset and played back in the mock headset.
//
// Recording (vr_motion.cpp): with the recorder armed (Options > Advanced Settings > Motion
// Recorder, or vr_motion_armed 1), a click of the off hand's stick starts a take of the category chosen
// there (named by the result expected: slash, stab, no hit, bash, parry pose, ...; vr_motion_category,
// with an optional detail, vr_motion_detail) and the next click ends it and saves it as
// quakevr/motions/<label>_<date>_<time>.csv: every host frame, the head's and the hands' tracking as the
// runtime gave it and as the game placed it (world, the player's frame and the dummy's), the buttons,
// the fingers, the weapons and their striking points, the player, the nearest monster (the training
// dummy), and the melee events the game registered. vr_motion_record <label> / vr_motion_stop do the
// same from the console; vr_motion_list counts the takes.
//
// Playback (vr_motion_play.cpp): vr_motion_play <file> drives the mock headset from a take, frame by
// frame at its recorded times, in front of the training dummy (or a monster) as it was recorded;
// vr_motion_eval <folder or pattern> plays many and checks each one's events against
// quakevr/motions/expect.cfg.

#pragma once

#include "vr_backend.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/String/String.hpp"


struct edict_s;

namespace qvr::motion
{

void init();     // commands
void shutdown(); // a take being recorded or written is saved

// VR_BeginFrame, right after the backend's tracking (before the grip filter and the keys): the
// recorder keeps the runtime's tracking; a playback replaces it (the mock backend only).
void afterTracking(TrackingState& tracking, FrameState& frame);

// VR_BeginFrame, after the frame's world texts were cleared: the recorder's indicator.
void frame();

// A button of `hand` pressed or let go (trigger, grip, primary, secondary or stickClick of HandInput): true if the
// recorder takes it (armed, its record button: vr_motion_button), so that its key is left alone. A press it took has
// its release taken too.
[[nodiscard]] bool button(int hand, bool HandInput::* which, bool pressed);

// The record button's instruction, as the HUD shows it ("click the off stick", "hold B, pull the main trigger").
[[nodiscard]] const char* recordButtonText();

// VR_ServerFrameEnd: a server frame's sample, while recording, armed or playing.
void serverFrame();

// The end of a host frame (after the screen): a row.
void hostFrameEnd();

// Playback (vr_motion_play.cpp): the host frame's time (its recorded time while a take plays: the
// same frames at any speed), and whether its server frame runs (-1: as usual; 0: no; 1: yes, for
// `frametime` seconds).
[[nodiscard]] double hostFrameTime(double time);
// vr_display_clock (vr_main.cpp VR_HostFrameTime): whether this frame's time may come from the display's clock (not a
// take's recorded frame, nor a test's exact fixed frame); the display time of a frame the backend predicted `time` for
// (a test run's jittered frames, the jitter being the wall clock's: the even frames underneath); the frame's time on
// the wall clock, for the diagnostics (a note's frame times).
[[nodiscard]] bool   displayClocked();
[[nodiscard]] double displayTimeFor(double time);
[[nodiscard]] double wallFrameTime();
// Once a process, as soon as vr_fixed_frames is found on (host.c asks at the frame's start and after its commands: a
// test's autoexec turns it on in frame 0, whose time came from the wall clock): the fixed frame's length (else 0).
// host.c then starts its clocks from the same values every run (realtime, the server's tick accumulator, the frame's
// time) (qcleak, ROUND26).
[[nodiscard]] double fixedClockStarts();
[[nodiscard]] bool gameClockFixed(); // hostFrameTime ignores the wall clock (vr_fixed_frames, a take's playback not in watch mode)
[[nodiscard]] int         serverFrameOverride(double& frametime);
[[nodiscard]] bool        playing();
[[nodiscard]] const char* playSource(); // the playing take's "source" (the runtime it was recorded on), or ""
[[nodiscard]] bool        evaluating(); // vr_motion_eval runs (its takes' maps loading or playing)

// The QC's builtins (vr_builtins.cpp): an event, a striking point, a value. Kept only while a take is
// recorded or played.
void qcEvent(const char* kind, const char* sub, int hand, float value, const float* at, struct edict_s* targ, const char* detail);
void qcPoint(int hand, const float* at, const char* name);
void qcValue(const char* key, const float* value);

// The instant replay (vr_note_replay; vr_notectx.cpp, docs/vr-port/VOICENOTES.md): while voice notes are on (vr_notes),
// the last vr_note_replay_seconds of host frames are kept as a take's rows (the tracking, the controls, the weapons,
// the player, the nearest monster, the melee events; no QC sample) and the entities near the player 10 times a second.
// saveReplay hands them to the thread pool (the rings start again): a take (label "replay", vr_motion_play plays it) at
// takePath and the entities' CSV at entsPath; `summary` says how much. False: nothing kept.
[[nodiscard]] bool saveReplay(const za::String& takePath, const za::String& entsPath, za::String& summary);
// The rings' memory (bytes, their capacity), rows, entity snapshots and the seconds the rows span.
void replayStats(za::SizeT& bytes, int& rows, int& ents, double& seconds);
void finishReplays(); // waits for the replays being written
// Their mean cost on the main thread (microseconds): a host frame's row, a server frame's sample and entity snapshot
// (when the replay alone wants them: no take armed or played).
void replayCost(double& rowMicros, double& serverMicros);

// For the menu (vr_menu.cpp): the chosen label's takes so far, the button, the last saved file.
[[nodiscard]] const char* labelStatus();
[[nodiscard]] const char* lastSaved();
void                      discardLast();

} // namespace qvr::motion
