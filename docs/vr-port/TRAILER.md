# Trailer tools: highlight markers, a rough cut, slow motion's sound

Tools to save editing time on gameplay footage:

1. **Highlight markers** (in the game): while you record, the game logs its cool moments with their times, and
   writes markers DaVinci Resolve imports onto the timeline.
2. **Rough cut** (`Misc/quakevr/trailer/`): from the recordings, their logs and a music track, a first cut of the
   trailer (the best moments, trimmed, built up, cut on the beat) as a timeline Resolve imports over the original
   files (nothing re-encoded).
3. **Slow motion's sound** (in the game): the game's sound as at normal speed, in the game's time, for footage
   recorded slowed and sped up in editing; and how to speed the recording's own sound up in Resolve.
4. **Takes and clips** (in the game, through OBS): each recording a numbered take of a scene, rated keep / maybe /
   reject as you go; "clip that" from OBS's replay buffer; in and out marks. A session ends with a small, clean set of
   files.
5. **Feature titles** (`Misc/trailer/titles/`, Resolve): the corner title (title, rule, subtitle) opening each section
   of a feature trailer, animated procedurally in Fusion; the text lives in `titles.txt` and `apply_titles.py` places
   it at the timeline's section markers. See its README.

## 1. Highlight markers

**Graphics > Recording > Highlight Markers > Log Highlights** (or `vr_highlights_start` / `vr_highlights_stop`, or
`vr_highlights 1` / `0`; bindable). Not saved: every session starts with it off.

The order that matters: **start recording first (OBS), then turn Log Highlights on.** Turning it on makes the **sync
mark**: a white flash over the whole desktop window for 0.2 s (`vr_highlights_flash`, seconds; never in the headset)
and a 1 kHz beep (`vr_highlights_beep`, its volume). The log's times count from it, so the flash's frame in the video
is where the log's time 0 is. Started recording late? **Sync Mark Now** (`vr_highlights_sync`) makes another one
(logged as a `sync` row at its time; the scripts' `--nth 2` finds the second flash).

**By itself:** Log With OBS's Recording (`vr_highlights_auto 1`, saved; default 0) starts a log, with its sync mark,
half a second after OBS starts recording and stops it with the recording, one log a recording, whether the recording
was started from the game or in OBS (its WebSocket server on; `vr_obs_status`). A log already running is closed for
the new one. Don't pause a recording: the log's times go on.

Times are **real seconds** (the engine's `realtime`), so they stay right in slow motion and bullet time: they match a
recording made at real speed. Each row also has the game's own clock (`game_time`, slowed in slow motion).

### What is logged

| Kind | When | Score |
|---|---|---|
| `kill` | you kill a monster (or a barrel you blew up does): tagged `headshot`, `melee`, `blast`; the weapon (`thrown Axe`, `rocket`, `Shotgun`, `headbutt`, ...) | 1, +1.5 headshot, +1 melee, +2 headbutt, +3 thrown weapon, +1 ogre/fiend/vore/death knight, +2 shambler |
| `gib` | a kill that gibbed it | the kill's +2 |
| `multikill` | kills no more than `vr_highlights_multikill` (3) game seconds apart, 2 or more: one row spanning them | 2 a kill |
| `corpsegib` | a corpse blown apart | 1.5 |
| `parry` | a blow parried (weapon and hand, or crossed arms) | 3 |
| `shoveparry` | an enemy's shove parried | 4 |
| `counter` | a counter-attack landing after a parry | 4 |
| `bullettime` | bullet time, one row as long as it ran | 4 |
| `explosion` | a blast that killed 2 or more | 2 + 1.5 a kill |
| `barrel` | an explosive box blown up | 2 (3 if it killed) |
| `chain` | a grenade set off by a blast, or a box blown up by another blast | 4 |
| `shotgrenade` | a grenade set off by your shot or blow | 4, 6 in flight |
| `axestick` | a thrown axe stuck in a monster | 3 |
| `grapplepull` | the grappling hook bites a monster and reels it in | 3 |
| `swing` | swinging on the hook (off the floor, over 250 u/s) for 0.6 s or more: one row as long as it lasted | 2 + its seconds (at most 5) |
| `mark` | `vr_highlight_mark [score] [words]` (Mark This Moment): yours | 5 |
| `sync` | the sync mark | 0 |

`vr_debug_highlights 1` (Debug > Logging > Highlights) prints each row as it is logged.

### Files

In `quakevr/highlights/` (the game folder), named by the time the log started:

- `<date>_<time>.csv`: a row a moment, written as it happens (a crash keeps them): `t, game_time, kind, score,
  duration, count, map, subject, detail`. Bullet time, multi-kills and swings are written when they end (with their
  start's `t`), so the rows are not quite in order.
- `<date>_<time>.json`, when the log stops: the same rows, sorted, with the start's wall-clock time and frame rate.
- `<date>_<time>.edl`, when the log stops: Resolve's timeline markers for moments scoring at least
  `vr_highlights_min_score` (2: plain kills left out), at `vr_highlights_fps` (60), the sync mark at the timeline's
  start (01:00:00:00).

### Into Resolve: the markers

The EDL is the one Resolve itself writes for markers (Timelines > Export > Timeline Markers to EDL): each marker a
one-frame event with a `|C:ResolveColor<colour> |M:<name> |D:<frames>` line.

Easiest, the recording whole with its markers (any sync offset, found from the flash):

```
python Misc/quakevr/trailer/markers.py quakevr/highlights/<log>.csv --rec <recording>.mp4 --fcpxml <recording>.fcpxml
```

In Resolve: **File > Import > Timeline...**, pick the `.fcpxml` (leave "Automatically import source clips into media
pool" on): a timeline with the recording and every moment as a marker on the clip.

Or markers onto your own timeline (the recording placed whole at the timeline's start, 01:00:00:00):

1. `python Misc/quakevr/trailer/markers.py <log>.csv --rec <recording>.mp4` (finds the flash; or `--sync <seconds>`
   where you see it) writes `<log>.edl` with the recording's sync offset in the times. (The game's own `.edl` assumes
   the flash at the timeline's start: trim the clip's head to the flash frame and it lines up as it is.)
2. In Resolve's **Media Pool**, right-click the timeline > **Timelines > Import > Timeline Markers from EDL...**, pick
   the `.edl`. The timeline's frame rate must be the EDL's (`--fps`, default the recording's).

## 2. Rough cut

Python 3 with `numpy` and `av` (PyAV 18 is installed here: FFmpeg's libraries in a Python package, so any recording or music format
FFmpeg reads; no ffmpeg on PATH needed). Nothing else (no scipy or librosa: the beat tracker is plain numpy).

```
python Misc/quakevr/trailer/rough_cut.py --rec take1.mp4 --log take1.csv --rec take2.mkv --log take2.csv --sync 14.2
       --music track.mp3 --length 60 --out trailer.fcpxml
```

- `--rec`/`--log`/`--sync` go in pairs, by order; `--sync` is the sync mark's time in that recording (default `auto`:
  `sync_detect.py` finds the flash, exact to the frame, or the beep when there is no flash).
- Moments: the logs' rows scoring at least `--min-score` (2), `--kinds gib,parry,...` or `--exclude kill`; rows less
  than `--merge-gap` (1 s) apart make one moment (scored its best plus half the rest's).
- Clips: `--pre` (2 s) before the moment, `--post` (1.5 s) after it (or after its end), at most `--max-clip` (5 s),
  at least `--min-clip` (1 s).
- Marks (Y) are always in, even when they alone are longer than `--length`; the game's own moments fill the rest. A
  mark is taken as pressed after the action: its clip runs from `--mark-before` (7 s) before the press to `--mark-after`
  (2 s) after it, marks close together make one clip, and no footage is shown twice.
- The best moments that fit `--length` (60 s) are taken, then ordered by `--order`: `hook` (default: the second best
  opens, the rest build up, the best last), `build` (weakest first), `chrono`, `score`.
- With `--music`: the tempo and beats are found (`--bpm` if you know it), and each cut is moved to the nearest beat
  (`--cut-every` 2 beats, or `--bars` for the bars' first beats), a clip growing at most `--max-stretch` (1.5 s) or
  shrinking (from both sides, keeping half a second before its moment) to reach it. The music runs under the clips
  from `--music-start`.
- Out: `--out` (FCPXML 1.8; `--version 1.9`), checked (`fcpxml.py check`): the clips end to end, inside their files,
  on the timeline's frame grid; markers inside their clips.

Into Resolve: **File > Import > Timeline...**, the `.fcpxml` ("Automatically import source clips into media pool"
on). The timeline: the clips on video and audio track 1 (the game's sound), the music on the audio track below,
every moment a marker on its clip. If Resolve asks for the media, point it at the recordings' folder (the FCPXML
refers to them by their full paths: keep them where they were).

### The other scripts

- `sync_detect.py <recording>`: the flashes and beeps found and the sync offset.
- `beats.py <music>`: the tempo, beats and bars found.
- `markers.py`: above.
- `selftest.py <folder>`: makes a test recording (a flash and beep at 3 s), a 126 BPM music track and a log
  (`make_test_media.py`), and checks the sync (to the frame), the tempo and beats (within 25 ms), the EDL's
  timecodes, and a rough cut (valid, every cut on a beat). `--log <a real log.csv>` uses that log's rows.

## 3. Slow-motion footage: the sound

Recorded in slow motion (Graphics > Recording > Slow Motion, `vr_timescale` 0.25 say) and sped up 4x in editing, the
picture is right; the sound needs care.

### Best: the game-time sound file

**Graphics > Recording > Slow Motion > Game-Time Sound File** (`vr_timescale_wav 1`). While Log Highlights runs, the
game mixes its sound a second time, as it sounds at **normal speed**, on the game's clock, and writes it to
`highlights/<log>_gametime.wav` (24-bit, the mix's rate, about 16 MB a minute). What you hear in the headset doesn't
change. It is the whole mix the live one is (HRTF, occlusion, reverb from its own room response, Quake's lowpass,
the underwater filter, the limiter), but no music.

- It starts at the sync mark (its first sound is the sync beep) and ends when the log stops. **Sync Mark Now** starts
  a new file (`_gametime_2.wav`, `_3`...), so each file starts at the sync mark of that number.
- Its time is the **game's**: one second of it is one second of game time, whatever the time scale was. A take
  recorded at one time scale lines up with the recording sped up by exactly 1 / scale (4x for 0.25).
- In Resolve: put the WAV on its own audio track and line up its beep with the recording's own (sped-up) sync beep.
  The beep in the WAV is at its very start; the flash is a few frames earlier in the recording (the sound's latency,
  ~40 ms of real time, shorter by the time scale once sped up). Mute or delete the recording's own audio.
- A take whose scale changed (Ease In and Out, bullet time, `vr_slowmo` during the take): the WAV is still the game's
  time throughout, so it only lines up with footage retimed to the game's time. The log's `game_time` column against
  `t` is that map; or start a new file (Sync Mark Now) after each change and cut the takes there.
- Debug > Tests > Spatial Audio > Record the Game-Time Mix (`vr_snd_capture_game <seconds> [name]`): the same mix for a few
  seconds to `sound_tests/capture_game_<name>.wav`, its levels in the console.

### Otherwise: speed the recording's own sound up as varispeed

The slowed sound in the recording (`vr_timescale_sound 1`: slower and lower) sped up by plain resampling is right in
pitch and speed with no extra step. What breaks it is a **pitch-preserving time stretch** followed by a manual pitch
shift: both add artefacts (a dull, phasey, "padded" sound; the bass smeared).

In DaVinci Resolve:

1. Right-click the clip on the timeline > **Change Clip Speed...**: Speed 400% (1 / the time scale: 200% for 0.5,
   400% for 0.25), and **untick Pitch Correction**. The audio is then resampled with the picture: its pitch comes back
   up by itself. Don't add a pitch shift afterwards.
2. Changed another way (Retime Controls, a speed ramp), the audio may be pitch-corrected or left behind: use Change
   Clip Speed's constant speeds for the audio, or the game-time file.

Even sped up exactly, the slowed sound isn't the game at normal speed: everything after each sound's slowing (the
HRTF, the near field, the reverb, Quake's 5 kHz lowpass for its 11 kHz sounds, the limiter) worked on the slowed
sound, so sped up those effects land at the wrong frequencies and times (archive/ROUND21.md, "Slow motion's sound for
editing": measured). The game-time file has none of that.

## 4. Takes and clips

For acting scenes out: several takes per scene, each started and stopped from the game, rated while you're still in
it, so a session ends with the good takes named and the bad ones out of the way (`Quake/vr/vr_takes.cpp`).

### Setting up OBS (once)

- **WebSocket:** Tools > WebSocket Server Settings > Enable WebSocket server (the game connects as the menus' OBS row
  does: Graphics > Recording, OBS; `vr_obs_password` if authentication is on).
- **Replay buffer** (for Clip That): Settings > Output > Replay Buffer > Enable Replay Buffer. Its **Maximum Replay
  Time** is a clip's length (the game reads it; 20-30 s is a good start). The game starts and stops the buffer itself
  (`vr_takes_replay`).
- **Format:** record to MP4 (or Hybrid MP4 / fragmented MP4 in OBS 30+), which Resolve imports directly; leave
  "Automatically remux to mp4" off (the game renames the file OBS reports, not a remuxed copy made after).

### A take

- **Start / stop:** `vr_take` (F7; VR: the wrist gadget's TAKE / STOP; Graphics > Recording > Start or Stop a Take).
  Any recording OBS makes while `vr_takes` is on is a take, its own hotkey's too.
- **While it runs:** a small blinking red light with the scene and the time, in the headset only (never the mirror or
  the spectator camera, so OBS never records it); flat play: a small top-right line (which OBS does record:
  `vr_takes_light 0` for clean shots). Size and place: `vr_takes_light_size`, `_right`, `_up`, `_dist`.
- **After it:** the rating prompt (`vr_takes_prompt_time` s): **keep** (keypad 1, `vr_take_keep`, gadget KEEP),
  **maybe** (keypad 2), **reject** (keypad 3). A rating goes to the last take or clip; rate again to change it;
  `vr_take_rate <rating> <number>` rates an earlier take of this scene.
- **Names:** in OBS's recording folder, `<date>_<scene>_t<NN>_<rating>.<ext>`: `2026-11-10_e1m1_t03_keep.mp4`. The
  scene is `vr_take_scene` (set it: `vr_take_scene door-breach`), else the map's name; letters, digits and `-`. Numbers
  go on per scene and date, past the files already in the folder (its `rejected/` and `session_*/` too). A take not yet
  rated is `_unrated`. **Reject** moves it to `<folder>/rejected/`: nothing is ever deleted.

### Clip that

`vr_clip` (F8; gadget CLIP; Graphics > Recording > Clip That) saves OBS's replay buffer: the last Maximum Replay Time
seconds, whatever you were doing. It is named as a take with the rating `clip` (`..._t04_clip.mp4`) and rated like one
(keep, maybe, reject). The buffer runs while a take session is open (below); the first `vr_clip` with it off starts it
(that clip holds nothing yet: press again later).

### In and out marks

During a take, `vr_take_in` (Home) and `vr_take_out` (PgUp) keep the moment (seconds from the take's start), and ask
OBS for a chapter there (`CreateRecordChapter`: OBS 30.2+, Hybrid MP4 only; elsewhere OBS refuses and only the take
keeps them). VR: the gadget's IN / OUT, or the chord (`vr_takes_chord`): hold the left grip and press X (in) or Y
(out). Mode 2 uses the right grip with A / B. The shortcut is active only during a take. When your empty hand
is on a blade attached to your other hand's gun, Grip + B/Y removes the blade without marking Out. `vr_take_list`
prints the session's takes with their marks.

### Voice notes

A voice note (off hand at the mouth, hold Y: VOICENOTES.md) during a take keeps its time in the take. Transcribe the
notes before ending the session (`python Misc/quakevr/transcribe_notes.py`): the session's end reads each note's
`<note>.transcript.txt` and puts its text on the timeline's marker and in session.json (the note's name when there is
no transcript yet).

### Scene snapshots and retakes

`vr_take_setup` (gadget SET UP; Graphics > Recording > Set Up Scene) saves this moment as the scene's snapshot: a
savegame `take_<scene>.sav` in the game folder (the map, the toolgun's props and every entity, where you stand).
`vr_take_retake` (gadget RETAKE) stops a running take, loads the snapshot and starts a new take by itself once the game
runs again (`vr_takes_retake_delay` s later, 0.5).

### The session

`vr_takes_session start` (Graphics > Recording > Start Take Session; the first take or clip opens one too) keeps OBS's
connection and its replay buffer on, and shows the take buttons on the wrist gadget's screen in place of the HUD
(`vr_takes_gadget`; touch them as Doom's): TAKE/STOP, CLIP, IN, OUT; KEEP, MAYBE, REJECT; SET UP, RETAKE, END, HIDE.
The gadget is in the spectator camera's view: HIDE brings the HUD back until the next take ends.

`vr_takes_session end` (gadget END) writes `<OBS's folder>/session_<when it opened>/`:

- the **keep** and **maybe** files, moved there (rejected/ and the unrated takes and clips stay where they are);
- **session.json**: every take and clip (rejected ones too), its rating, file, length, in and out, marks and voice
  notes (time, file, transcript);
- **timeline.fcpxml** (FCPXML 1.10): in Resolve, File > Import > Timeline, pick it: the keep takes in the order shot,
  each trimmed to its in and out marks (the whole take without), then the maybe ones; the in marks and voice notes
  inside a clip as markers. Its frame rate and size are OBS's output settings (GetVideoSettings: what OBS records at);
  if OBS never said, 60 fps is assumed and session.json says so (`fps_from_obs`).

`python Misc/quakevr/fcpxml_check.py <timeline.fcpxml> [--files]` checks a timeline against FCPXML 1.9/1.10's rules
for what it uses (nesting and attributes as the DTD has them, ids and refs, times on the frame grid, clips without gaps
and within their files, markers within their clips) and that the files are there.

### Tests

`vr_obs_mock 1` answers every OBS request in the game (no OBS: each request printed, dummy recording files in
`vr_obs_mock_dir`). `vr_takes_test <folder>` (in a map: its retake needs one) runs takes, marks, a voice note,
ratings, a clip, the numbering, the session's folder, session.json, the timeline and a retake against it, and prints
the timeline's path for fcpxml_check.py (`run.sh <tree> -Script "map start;wait60;vr_takes_test <folder>" -QuitOn
"vr_takes_test: \d+ passed"`).

## 5. A flat-screen trailer (trailerflat, 2026-12-21)

Play through levels in flat play (god mode), press a key after a good moment, record with OBS in HDR, then let the
rough cut find the moments. Checked on e1m1, Arcane Dimensions' ad_tears (native) and hip1m1: every automatic row
(kills, headshots, gibs, multi-kills, barrels, blasts, chains, bullet time), the marks and the sync flash work in flat
play (the flash wasn't drawn in flat play before: fixed).

**Keys and commands**

- **Mark This Moment: Y** (`vr_highlight_mark [score] [words]`; set once where Y and the command are unbound,
  `vr_takes_keys` 2; Key Setup > Quake bindings, "Mark this moment"). Nothing shows on screen (the console
  only, with `vr_debug_highlights 1`); with Log Highlights off it says so on the screen. Score 5; `bind y
  "vr_highlight_mark 8"` for a stronger one.
- **Log Highlights:** `vr_highlights_start` / `vr_highlights_stop` (bind them, or Graphics > Recording). Its
  start and end lines go to the console only, not over the recording. Start OBS's recording first.
- **A random look:** `vr_appearance_random` (Player Appearance > Randomize; bindable, e.g. `bind u
  vr_appearance_random` for a new look between clips). It changes: skin tone (deep, brown, tan or light, a quarter each), gloves (none, fingerless, full; colour,
  thickness, worn leather, Quake-style texels, relief), nails and their colour, a feminine or a masculine look, half and
  half (the feminine body, hands and voice, its pitch and formants too; or a lean, athletic or brawny body with the
  masculine hands and voice), bracers, armour plates, pauldrons (style, size), clothes in your colour and the colour (kept in deathmatch: the
  team). Not the head (Detailed Head needs a restart), the vest's shoulders, Motion or VR's ghost hands. Other players
  see it as they see the menu's changes (the avatar calibration is sent again on a change).
- **No HUD:** `viewsize 120; crosshair 0; vr_crosshair 0; vr_flat_visor 0` (the dumps above were made so); third
  person: F10 (`vr_flat_tp_toggle`).
- F7 and F8 are flat play's toolgun and fly camera, which win over the take keys there: bind `vr_take` / `vr_clip`
  elsewhere for takes in flat play.

**HDR** (vr_flathdr.cpp): flat play outputs HDR by itself (`vr_flat_hdr 1`, Auto) when Windows HDR is on for the
game's screen and the card is NVIDIA: the window then presents scRGB (R16G16B16A16_FLOAT, linear Rec.709) through a
D3D12 flip swapchain. On this PC Windows HDR is on (the screen reports a 540-nit peak); `vr_flathdr_info` says what
runs (screen, peak, "presenting scRGB"). Paper white (the scene's 1.0, the HUD and menus) is
`vr_flat_hdr_paperwhite` (200 nits); highlights roll up to `vr_flat_hdr_peak` (0: the screen's own).

**OBS** (31.x; HDR needs OBS 28 or newer, [28.0's notes](https://github.com/obsproject/obs-studio/releases/tag/28.0.0):
"Color Format P010 and Color Space Rec. 2100 PQ"; HDR "can only be encoded with AV1 and HEVC encoders"):

- Settings > Video: Base and Output 2560x1440, 60 fps (the game's window at 2560x1440, or fullscreen at it).
- Settings > Advanced > Video: Color Format **P010**, Color Space **Rec. 2100 (PQ)**, Color Range **Limited**, SDR
  White Level **200** (= `vr_flat_hdr_paperwhite`, so OBS's SDR sources sit with the game's white), HDR Nominal Peak
  Level **540** (the screen's peak, as `vr_flathdr_info` says).
- Source: **Game Capture** ("Capture specific window", the game), which hooks the D3D12 flip swapchain and keeps it HDR.
  Window Capture (method Windows 10 1903 and up) is the fallback. Not tried here (OBS wasn't touched): check one take with
  MediaInfo (Transfer characteristics PQ, BT.2020) before a session. OBS's preview is tone-mapped SDR: it looks dull, the
  file is not.
- Settings > Output (Advanced) > Recording: encoder **NVIDIA NVENC HEVC** (or AV1 on an RTX 40), profile **main10**,
  rate control **CQP 18** (or VBR 80 Mbps, max 120), keyframe interval **1 s**, preset P5, look-ahead off. Not
  x264/H.264: no HDR.
- Format: **Hybrid MP4** (OBS 30.2+: safe on a crash, Resolve reads it, the takes' renames and chapters work), else
  MKV and File > Remux Recordings to MP4.
- Audio: 48 kHz, AAC 320 kbps on track 1 (the game's beep finds the sync if the flash is cropped).
- Replay buffer (F8 clips): Output > Replay Buffer on, 30 s; it uses the recording's encoder, so it is HDR too.

**Resolve** (Studio for HEVC 10-bit encode on NVIDIA): Project Settings > Color Management: Color science **DaVinci YRGB
Color Managed**, Color processing mode **HDR**, Output color space **Rec.2100 ST2084** (HDR mastering 1000 nits, or the
540 of the screen you grade on); the clips come in as Rec.2100 ST2084 (OBS tags them; else Clip Attributes > Input
Color Space). Deliver: H.265 Main10, 10-bit, at 40-60 Mbps for 1440p60, with "Rec.2020 ST2084" tags and HDR10
metadata, or ProRes 422 HQ/DNxHR HQX in MOV. YouTube ([HDR uploads](https://support.google.com/youtube/answer/7126552)):
"HDR metadata in the codec or container", Rec. 2020 with PQ, 10-bit, MP4/MOV/MKV; it suggests about 30 Mbps for
1440p60 HDR ([encoding settings](https://support.google.com/youtube/answer/1722171)): upload more, it re-encodes.

**Rough cut** (Python 3.13 here: `py -3.13`, the one with PyAV; plain `python` is 3.14 without it):

```
cd C:\OHWorkspace\quakevr-iw
py -3.13 Misc\quakevr\trailer\rough_cut.py ^
  --rec "%USERPROFILE%\Videos\2026-12-22 21-10-03.mp4" --log quakevr\highlights\2026-12-22_21-10-05.csv ^
  --rec "%USERPROFILE%\Videos\2026-12-22 21-40-11.mp4" --log quakevr\highlights\2026-12-22_21-40-12.csv ^
  --music "%USERPROFILE%\Music\suno_track.mp3" --length 60 --out "%USERPROFILE%\Videos\trailer.fcpxml"
```

One `--log` a recording (the log started after that recording: its file's time is a few seconds later). The sync is
found by itself in SDR and HDR recordings (an HDR file holds the flash at paper white: found as a frame of one colour).
Then Resolve: File > Import > Timeline, the `.fcpxml`. `--bars` cuts on the bars only; `--kinds mark,multikill` keeps
those alone.

**Without OBS** (tests, the hidden test window): `vr_framedump <seconds> [fps] [name]` (Debug > Logging > Frame Dump)
saves the window's frames as `framedump/<name>/NNNNN.jpg` (frame n drawn n / fps seconds after the command), and
`py -3.13 Misc/quakevr/trailer/frames_to_video.py <that folder> out.mp4` makes a recording of it (silent sound track).
The dry run: three 51 s flat dumps (e1m1, ad_tears, hip1m1, 30 fps, scripted kills, barrels, bullet time and marks),
a 128 BPM test track, a 30 s cut: flash found in each at 1.967 s (the frame the log started), 6 clips, every cut within
half a frame of a beat, every clip holding its moment's marker, the FCPXML valid.

## Notes

- The flash is the game's white, but the window's post-process tints it (156 230 255 at the default settings): the
  detector takes any frame whose mean brightness jumps by 60 to over 170 (of 255).

- The flash is drawn over the window's 2D layer, so a capture of the desktop window shows it in every Window View
  (Left Eye, Smoothed Mirror, Spectator Camera). A capture of the headset's view (e.g. through the runtime) does not:
  use the beep (`sync_detect.py` falls back to it; ~40 ms of sound latency later than the flash).
- Slow sounds (`vr_timescale_sound`) pitch the beep down if a log starts in slow motion: the beep isn't found then
  (the flash still is).
