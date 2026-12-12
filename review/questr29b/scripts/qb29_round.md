
## questr29b: carvetex's look off the world's fragments; the first blast's sound hitch; the data sync's missing folders (branch agent/questr29b, 2026-12-12)

Follow-up of questr29 on the Quest 3 (his release-signed APKs installed over the top, `-unattended -noconfigwrite`,
dynres off, 72 Hz). Scripts, tables and shots: `review/questr29b/`.

- **0, the kit's data sync** (`qvr-kit/scratch/quest_data_sync.py`, a kit file: `.bak` beside it). It skipped every
  file whose folder the headset lacked. Now `plan` lists them (kind `newdir`), `push` makes the folders (`mkdir -p`,
  each new level `chmod 777`) and pushes the files, `restore` moves each made folder whole to the park folder, and
  `verify` after a push checks every tracked file's md5, not only the pushed ones. On the headset: "plan: 4789
  tracked, 3569 on the headset, 44 changed, 1220 missing (44 of them in 9 folders the headset lacks)"; "push: 1264
  pushed, 0 failed; 9 folders made" (anims/vrdcrossbow, permanent/quakevr, poserec, scenarios/retired, sound/vr/amb,
  sound/vr/ambient, sound/vr/drill, sound/vr/grass, xr_layers); "verify: all 4789 tracked files present on the headset
  and equal to the tree's". A launch after it (vrstart, e1m1): 0 "Couldn't load sound/..." lines (the only two
  "Couldn't load" are `localization/loc_english.txt`, not a tracked file), 72/72 fps. After the restore the made
  folders are gone from the app's data again (parked).
- **1, carvetex's look** (85c493fea5). The look was a vec4 in every world call's data, passed to every world fragment
  as a flat varying and compared against (1, 1, 0). Now the call's flags carry it: bits 8-11 (`QVR_CF_LOOK`) = 1 + the
  built-in inside's index, 0 for every map surface and every plain look; the numbers are a table of 8 rows in the
  frame data (`CarveLook[8]`: saturation, colour scale, colour offset, uv scale), filled once a frame from the same
  tunables (`VR_GeomodLooksFrame`, vr_geomod_rock.cpp), so they stay live. The fragment shader tests flag bits it
  already has; no varying, no vector compare; the call data is back to its old size. `VR_GeomodCallLook` returns the
  flag bits (and still writes the relief into the call's material).
  - Same look: old against new, the crater of vrstart (rules and a forced brick inside; PC GL and the ES profile),
    960x540: 0 pixels differ in all four. Still live: brick brightness 0.3 and scale 1 change the crater (mean colour
    34 19 13 -> 25 15 10). Shots: `review/questr29b/shots/`.
  - Quest A/B, B = origin/next, R = the world shader's carvetex part reverted, N = this branch; 5 launches each,
    interleaved (B R N R N B N B R R N B N B R), 31 -> 40 C, GPU level 5-7 at 690 MHz throughout, three 3 s windows
    a view. GPU timer's frame average, ms, each launch's mean:

    | view | B | R | N | medians B / R / N | N - R | B - R |
    |---|---|---|---|---|---|---|
    | e1m1 start | 9.27 8.33 8.91 8.34 8.42 | 8.58 8.59 8.29 7.73 8.33 | 8.14 8.48 8.61 7.69 7.80 | 8.42 / 8.33 / 8.14 | -0.19 | +0.09 |
    | e1m1 crater | 11.01 10.97 10.89 10.96 11.00 | 11.00 10.71 10.69 10.66 10.52 | 10.87 10.75 10.76 10.76 10.66 | 10.97 / 10.69 / 10.76 | +0.06 | +0.27 |
    | vrstart start | 21.89 20.70 20.68 21.58 21.57 | 19.99 20.81 20.74 20.58 19.63 | 20.94 20.85 20.86 20.69 20.63 | 21.57 / 20.58 / 20.85 | +0.27 | +0.99 |

    VrApi's App GPU ms says the same (N - R: -0.16, +0.05, +0.18; B - R: -0.02, +0.35, +0.83). vrstart's fps (it is
    GPU-bound there): B 45.6, R 47.7, N 46.7.
  - Reading: on e1m1 N is at R (the start view's launches spread 0.9 ms, more than any difference; this time even
    B - R is only +0.09 there, questr29 had +0.63). On vrstart N took back 0.72 of B's 0.99 ms; the +0.27 left is
    inside R's own launches (19.63-20.81) but the medians do not show zero: a residual of up to ~0.3 ms (1.3%) on
    vrstart is not excluded. What N still has that R has not: the flag test in the fragment shader (bits of a flat
    input it already reads) and one in the vertex shader.
  - PC: geomodrender 31 passed 0 failed; gles_render 16 passed 5 failed (the known 5; 0 shader errors).
- **2, the blast frame's `sound`** (642bacc03e). Cause: the carved world's acoustics (`CarvedWorld`, vr_audiocarve)
  copied the map's faces on the first carve, in that frame: vrstart's 147456 triangles, 6.1 ms on the PC, 16-18 ms on
  the Quest (profile path `sound/spatial audio/audio carved world/audio carve world copy`; the scopes are new:
  "audio carved world", "audio brush models", "audio sim update", "audio parts apply", "audio instances apply"). Now
  `CarvedWorld::prepare` copies them where the listener builds the map's scene (the map's start, with the 321 ms
  scene build), when vr_geomod is on; a map change, a changed units-per-metre or carving turned on later still copy
  on demand (`copyOnce`).
  - Quest, B against N interleaved (B N B N B N), the blast block's `sound` max, ms:

    | block | B | N |
    |---|---|---|
    | vrstart, first rocket | 16.05 17.84 16.19 (hitch lines: `sound/spatial audio` 16.0-17.8) | 2.23 2.38 3.56 (no hitch line names sound) |
    | vrstart, second rocket | no hitch line names sound | the same |
    | vrstart again, first grenade | 15.62 19.75 12.92 | 4.13 6.88 19.29 |
    | e1m1, first rocket | 4.95 5.42 3.54 | 4.40 2.34 1.57 |

    PC (vrstart, `-Sound`): the blast window's `sound` max 6.11-6.19 -> 0.73 ms.
  - **Not fixed: the grenade's second cause.** The grenade block has one mix job of 21-23 ms on the pool and the
    frame's join waiting for it (snd_mixstats: "the worst: a mix 23.248 ms, a join's wait 19.163 ms", joined at
    bgmusic.c:507; B the same: 21.2 / 19.7 ms); the hitch lines name `sound` alone (the join) or
    `sound/spatial audio mix` (4-13 ms). N had it in 1 of 3 launches at 19.3 ms, B in 3 of 3 at 12.9-19.8. It is the
    mix's length, not the copy; why that one mix is 20 ms (many spatial voices starting at once, or the catch-up
    after the blast's long frames) was not measured. Its fix is the mix's (the join not waiting, or the mix cut in
    pieces): for a sound task.
  - Tests (PC, `-Sound`): geomodaudio_test 16 passed 0 failed; also with carving turned on after the map's start,
    after a carve on another map, and with spatial audio turned off and on: 16/0 each.
- Relcheck passed. Seen on the way, not touched: the PC's first blast frame on vrstart also spends 12.2 ms in
  `grass stream/grass carved` (eye L).
- **Headset, given back.** His APK (1.2.0-beta9) pulled first and reinstalled over the top: md5
  4c7d22cdc30ea23212a224ea8b3c7a74 before and after. His data files put back (44 changed ones restored, 1220 new ones
  parked) and his shader cache (index 7b5c28b1). **His 39 saves: pulled again and compared byte for byte with the
  backup, 0 differ** (the launches had rewritten his three e1m1 autosaves; put back from the backup). Of the 1097
  listed save/config/text files the only ones that differ are the app's own: its log rotation and
  `qvr_openxr.txt`, `qvr_openxr_loader.txt` (written at every launch). prox_close at each session's start,
  automation_disable at each session's end and once more at the end; the lock released; the headset asleep in Home;
  the boundary setting untouched. Parked: `/data/local/tmp/questr29b_parked` (`mine`, `test_saves`,
  `data_20261212_071121` with the 9 made folders, the tree's cache); PC: `F:/QVR-Work/questr29b` (the APKs, the backup).
