# Audio review: mixer, spatial sound, effects, music and voice

31 December 2026 · Ironwail VR · branch `next` · source baseline `0b07866a3c` (the commits since, up to `7b74fd3ee5`, don't touch the audio files)

[Fix first](#what-i-would-fix-first) · [Bugs and regressions](#p1--bugs-and-regressions) · [Performance](#performance) · [For your ear](#for-your-ear) · [Smaller defects](#smaller-defects) · [Simplification](#simplification) · [Questions for you](#questions-for-you) · [Turned down](#looked-at-and-turned-down) · [Measurements](#measurements) · [Not covered](#not-covered) · [Order](#suggested-order)

**Fixed since, the same day:** the first step of the [suggested order](#suggested-order), ten fixes with a commit each. `Misc/quakevr/sound_defects_test.sh` checks them. The text below is the review as it was written.

## What I would fix first

1. **The drill makes every frame wait for the mixer, even with no drill in hand.** The main thread waited in 337 of 750 frames on the PC, where it waited in none before 30 December. The same kind of wait once cost 2.2 ms a frame on a Quest 3. The fix is one deleted line.
2. **Every crater rebuilds the acoustics of the whole map.** In `ad_tears` each later rocket into the same hole costs a worker 582–888 ms instead of 1–5 ms.
3. **Every ray of the room simulation tests every door.** The room's response takes 56–210 ms a run in busy places. With resting doors built as plain meshes it takes 28–63 ms.
4. **The mixer filters more than it has to.** Blocks of 512 samples, one reading filter instead of two, steady equaliser gains and a half-rate filter without its zeros would take 32 moving voices from about 118 to about 72 ms of work per second of sound. I measured each part, not the sum.
5. **Five bugs you can hear.** Other players' voices go silent after a campaign switch. An Ogg track inside a PAK stops at its end. The headset's menu can mute the music for good. New sounds often play their first 23 ms without their category's gain. A sound replaced on its channel ends with a click.
6. **In flat play a smoking gun opens the microphone.**
7. **Then the clean-up.** About 4,800 lines can go for 1,100 new ones without a change you would hear: dead codecs and Makefiles, comparison switches, second and third copies of the same code. Apart from audio, nothing can reach some 13,000 lines of game code.

Findings 1, 2, 4 and 18 and four of the smaller defects came in with `4e1111ed66`, the audio overhaul of 30 December. The rest of that overhaul holds up well.

**P1** is a bug or a regression that a player meets, or a cost on the main thread. The performance findings are ordered by what they save. **Observed** means a run or a benchmark of mine showed it. **Source** means it follows from the code and I haven't seen it happen. Times are from your PC while other programs were running, so trust the ratios more than the absolute numbers. No figure was taken on a headset for this review ([why](#not-covered)). Quest figures come from the project's own notes and say so.

Paths and line numbers are those of the baseline. Nothing in the source was changed.

## P1 · Bugs and regressions

### 1. The drill makes every frame wait for the mixer — observed

[`vr_drillsound.cpp:263`](../../Quake/vr/vr_drillsound.cpp#L263) · [`vr_view.cpp:7451`](../../Quake/vr/vr_view.cpp#L7451) · [`host.c:1364`](../../Quake/host.c#L1364) · [`gl_rmain.c:1912`](../../Quake/gl_rmain.c#L1912) · [`menu.c:7041`](../../Quake/menu.c#L7041)

`drive()` runs for both hands every frame. Since `4e1111ed66` it calls `S_MixJoin()` before its layer loop, whether a drill is held or not. The mix was posted a moment earlier, so the main thread waits for it in the middle of view set-up. The renderer's own kick then finds nothing posted and posts a second, nearly empty mix.

| 750 frames at 90 Hz, 32 loops, PC | Before `4e1111ed66` | Now |
| --- | ---: | ---: |
| Mixes posted | 750 | 1,500 |
| Frames that waited for one | 0 | 337 |
| Mean wait | – | 0.153 ms |
| Worst wait, quiet PC | – | 0.88 ms |
| Worst waits, PC busy with other programs | – | 11 and 40 ms |

On a Quest 3 the same wait, then caused by the weather sounds, cost **2.2 ms a frame** in `ad_tears` on 23 December ([`vr_weather.hpp:133`](../../Quake/vr/vr_weather.hpp#L133), `0ce15d9430`). In November it was the start of a sound and the gadget's chime ([`ROUND26.md:7874`](archive/ROUND26.md#L7874)). So this is the third time that code drawing the view waits for the mix just posted.

A menu adds to it. `M_DrawPanel` ends with `S_ExtraUpdate`, which mixes on the main thread. 857 frames with a menu open made 2,571 paints: two posted and one on the main thread each frame.

**Fix.** Delete line 263. `setLayer` joins by itself when a layer is audible, and `LoopHandle::stop` joins when it has something to stop. In the same change remove the renderer's kick and the menu's `S_ExtraUpdate`, then that function and `S_MixKick`'s parameter, about 20 lines. Without them a frame in the headset's confirm dialog can't leave a mix that nobody joins. Check with `snd_mixstats reset`, ten seconds of play, `snd_mixstats`: one mix a frame, and no join between the kick and the end of the screen update that finding 13 doesn't name. A test that fails on such a join would keep it from coming back.

### 2. Every crater rebuilds the acoustics of the whole map — observed

[`vr_audiocarve.cpp:215–265`](../../Quake/vr/vr_audiocarve.cpp#L215) · [`vr_audiocarve.cpp:543–565,627–655`](../../Quake/vr/vr_audiocarve.cpp#L543) · [`vr_audiocarve_client_test.cpp:145`](../../Quake/vr/vr_audiocarve_client_test.cpp#L145)

`CarvedWorld::make` now marks every base region that owns a triangle in a **touched** cell. The base's geometry depends only on which cells were taken **out** of it, and a second rocket into the same cell takes out nothing. Every map measured, 16 in all, fits in one region, so "the region" is the whole map.

| Later holes in a cell already open | Before `4e1111ed66` | Now |
| --- | ---: | ---: |
| `e1m1`, triangles rebuilt | 219–241 | 13,643–13,665 |
| `e1m1`, worker time | 0.1–0.3 ms | 13.5–15.5 ms |
| `ad_tears`, triangles rebuilt | 1,711–3,676 | 389,604–391,521 |
| `ad_tears`, worker time | 1.4–5.0 ms | 582–888 ms |
| `ad_tears`, putting it in, main thread | 0.02–0.03 ms | up to 2.73 ms |

**Fix.** Rebuild the base only when a cell is taken out for the first time, which is what [`ROUND28.md:2246`](archive/ROUND28.md#L2246) decided. One base part then replaces the region code, about 80 lines out and 8 in. The request needs a flag, set at the first build, for a replaced box list, and wherever a cell's `detached` goes from 0 to 1.

Do three small things in the same change:

- A finished crater sets `lastReflections = -1e9` ([`vr_audiosim.cpp:433`](../../Quake/vr/vr_audiosim.cpp#L433)), which skips the Quest's cap of a quarter of a worker on the room simulation. Quicker builds make that worse. Use a "room changed" flag that lifts only the standing-still rule.
- While a crater is being built no door moves in the acoustic scene ([`vr_audiosim.cpp:1007`](../../Quake/vr/vr_audiosim.cpp#L1007)). That condition isn't needed.
- The list of parts to keep always names every part, about 20 lines.

The client test counts regions, so it can't see any of this. Let it check `PartStats::builtTris` for a second hole at the first one's place. The comment about "Steam Audio's Embree BVH" is wrong too: the scene is Steam Audio's default one.

A crater that opens a new cell still remakes the base, by design. By a count over random rockets that is 6 to 11 of 20. Taking out the neighbouring cells at the same time would lower it to 2 to 5 on big maps. Try it only if `ad_tears` still suffers after this fix.

### 3. Other players' voices go silent after a campaign switch — observed

[`vr_voicechat.cpp:1029–1039`](../../Quake/vr/vr_voicechat.cpp#L1029) · [`host.c:1868`](../../Quake/host.c#L1868) · [`zone.c:378`](../../Quake/zone.c#L378)

Each speaker plays from a ring of samples that lives in the sound cache. `startOutput` makes the ring only while `sp.sfx` is null, and nothing ever clears that. A campaign switch, a mounted map package or `flush` empties the cache. After that the speaker runs on the clock with no sound for the rest of the session, while the speaking icon still shows. I played the built-in tone through Test Microphone, which uses the same code:

| Playback of the 440 Hz tone | Level |
| --- | ---: |
| First time | −14.4 dB |
| Switched off and on again | −14.8 dB |
| After `flush`, off and on again | silence |

The multiplayer tests run with `-nosound`, so they can't notice.

**Fix.** Ask for the ring instead of the pointer: `if (!clockOnly && !ringOf(sp))`, then the same `S_PrecacheSound`. Add the three lines of this table as a test with SDL's dummy device.

### 4. An Ogg track inside a PAK stops at its end — observed

[`iw/snd_vorbis_stb.c:44–66`](../../Quake/vr/iw/snd_vorbis_stb.c#L44) · [`iw/bgmusic_async.c:94–98`](../../Quake/vr/iw/bgmusic_async.c#L94)

`4e1111ed66` made a read of zero frames an error when stb_vorbis has any error set. At the end of a section of a larger file it has one set, so the last read returns −1 instead of 0. The console prints `Stream read error (-1), stopping.` and there is no music until the next map. The same track as a loose file loops, and so does the 29 December build with the PAK. *Arcane Dimensions* ships such a track for `ad_tears`, `track180.ogg` in `pak0.pak`.

**Fix.** Delete the two lines (56–57). Loose files lose nothing by it. Then keep the decoder inside its entry: compile the unmodified `stb_vorbis.c` in a small unit of ours that maps its file calls to the engine's `FS_*` functions, which stop at the entry's end. That is about 15 lines. Without it, two Ogg files in a row in a PAK still run into each other. Add a PAK case to `music_test.sh`.

### 5. The headset's menu can mute the music for the rest of the session — observed

[`vr_main.cpp:1738–1756`](../../Quake/vr/vr_main.cpp#L1738) · [`bgmusic.c:432`](../../Quake/bgmusic.c#L432)

Open the headset's menu, pause the game while it is open, close the menu, then resume the game. The music stays paused, in the next map too. The resume runs only `if (m.music && !cl.paused)`, and `m.music` is cleared whether it ran or not. The headset's reason then stays in the pause mask, and `BGM_Stop` clears only the user's and the disconnect's.

**Fix.** The mask already keeps the reasons apart, so `m.music` isn't needed. Set the headset's reason on pause and always clear it on resume. That is three lines fewer.

### 6. In flat play a smoking gun opens the microphone — observed

[`vr_muzzlewisps.cpp:238`](../../Quake/vr/vr_muzzlewisps.cpp#L238) · [`vr_voicenotes.cpp:1384`](../../Quake/vr/vr_voicenotes.cpp#L1384) · [`vr_lighter_fx.cpp:195`](../../Quake/vr/vr_lighter_fx.cpp#L195)

Blowing the smoke away is a headset gesture, on by default. The game wants the microphone whenever smoke is within 0.75 m of your mouth. `voicenotes::mouth()` promises "false with no head", but asks only whether the hands' state is valid, and in flat play it is.

To see whether smoke comes that close to the posed mouth, I faked the microphone's level, so that no device was opened, and let the breath act over the same 0.75 m. A super shotgun's smoke then went after 1.82 s instead of 4.46 s, and stayed 4.46 s with `vr_smoke_blow 0`. `-nomic` doesn't stop it either: only voice chat reads that option.

**Fix.** Test `vrActive()` in `mouth()`, which covers every caller. Move the `-nomic` test into `micbroker::openCapture`, the one place that opens a microphone. `mp_test.py` waits for the text `Voice chat: no microphone`, so keep printing it.

### 7. New sounds often start without their category's gain — observed

[`snd_dma.c:759–788`](../../Quake/snd_dma.c#L759) · [`vr_soundmix.cpp:659`](../../Quake/vr/vr_soundmix.cpp#L659)

`S_StartChannel` clears the channel, works out its volumes, and only then sets its sound. `VR_SndMixGain` returns 1 for a channel without a sound. `S_Update` corrects that later in the frame, but the mix posted before the screen update has often painted the first 23 ms by then. I played one sound ten times with its category's gain changed:

| Enemy Attacks category | Plays that start wrong | What is heard |
| --- | ---: | --- |
| Muted (−60 dB) | 2 of 10 | a 23 ms tick at full level |
| +12 dB | 3 of 10 | the first 23 ms 12 dB too quiet |

Your guns are at +4.5 dB, explosions and enemy fire at +3. So the crack of some shots is 4.5 dB quieter than that of the others.

**Fix.** Right after `target_chan->sfx = sfx`, set `mixgain` and scale the four volumes by it, about six lines. Don't move the assignment above `SND_Spatialize`: the new sound would then be moved by the state of the slot's previous one. This test, with one attack level expected, makes a good check.

### 8. A sound replaced on its channel ends with a click — observed

[`vr_audio.cpp:465–507`](../../Quake/vr/vr_audio.cpp#L465) · [`vr_audio.cpp:2086`](../../Quake/vr/vr_audio.cpp#L2086)

The overhaul gave a voice that is let go a fade of 128 samples. But Quake usually ends a sound by starting another on the same entity and channel. Then `selectVoices` restarts the voice in place, and `Mixer::start` forgets its last output. I replaced a hum with `misc/null.wav`, as the chainsaw's stop does. The output jumped by 3,556 and by 4,200 in one sample, where the hum's own largest step was 945 and 1,128. Wall torches and burning bodies stop their loops the same way.

**Fix.** Begin `Mixer::start` with `if (voices[index].active) stop(index);`. The game-time render's mixer gets it too. A test: a loop replaced by silence must not step by more than the loop itself does.

## Performance

### 9. Every ray of the room simulation tests every door — observed

[`vr_audiosim.cpp:722–860`](../../Quake/vr/vr_audiosim.cpp#L722) · [`vr_audiosim.cpp:1196–1241`](../../Quake/vr/vr_audiosim.cpp#L1196)

Each brush entity is an instanced object of its own in the acoustic scene. Steam Audio's default scene has no tree over its objects, so each ray is moved into and tested against every one. The cost follows the number of doors, lifts and `func_wall`s in sight, hardly their triangles.

| One run of the room's response, ms | Objects | World alone | Today | A plain mesh each | All in one mesh |
| --- | ---: | ---: | ---: | ---: | ---: |
| `ad_tears`, start | 66 | 42 | **155** | 63 | 44 |
| `ad_azad`, 1274 3928 1992 | 84 | 29 | **210** | 54 | 27 |
| `ad_swampy`, 360 1812 692 | 83 | 24 | **186** | 51 | 28 |
| `e2m1`, 256 608 24 | 20 | 21 | **56** | 28 | 23 |

The occlusion rays of 32 voices gain in the same way, in `ad_tears` from 1.21 to 0.24 ms. In the game I saw 33–326 ms a run in the *Arcane Dimensions* maps and 2–60 ms in id's.

Most brush entities stand where the map put them, 74–100 % of them in 16 maps. For those an instance is only a detour.

**Fix.** Build each submodel a second time as a static mesh of the main scene, in the same background job. Keep it in the scene while its entity stands at origin 0 without a turn. When the entity moves, take the mesh out and put the instance in, as now. The swap costs about 0.001 ms and one commit. Time `ad_tears`, `e2m1` and a Quest before and after, and add a resting door to `vr_snd_test occlusion`.

On the Quest the simulation is capped at a quarter of a worker, so there the gain shows as a response that follows you two or three times sooner, or lets you lower the cap.

One mesh for all resting models is up to twice as fast again in dense places. It has to be rebuilt each time the set in sight changes, 0.6 to 3.4 times a second at a run, so I wouldn't start there. Embree isn't the answer either: each moved object cost 130–190 ms of commit and 126–140 MB, and it has no ARM build.

### 10. After the first head movement every loop is filtered twice, a sample at a time — observed

[`vr_audio.cpp:599–672`](../../Quake/vr/vr_audio.cpp#L599) · [`vr_audio_io.cpp:346–402,496–536`](../../Quake/vr/vr_audio_io.cpp#L346)

`Mixer::read` has a fast path for a rate of exactly 1 on a whole sample. Any Doppler shift leaves it, and a head in a headset never holds still. A loop then never comes back, because its position is no longer whole. The slow path runs a 32-tap filter per output sample on top of the 64-tap one. In the game, 32 loops cost **12.9 ms per second of sound before one head tremor and 35.1 ms after it**, with the head still again. This came with `30d0714f21`, which saved 76 MB and accepted "about 15 ms" for it.

**Fix.** Read the file's samples with one 64-tap filter, taking the nearest of 2,048 phases, eight outputs at a time, with a 32.32 fixed-point position. One table serves every rate.

| Nanoseconds per output sample, blocks of 512 | 11 kHz file | 22 kHz file | Error |
| --- | ---: | ---: | ---: |
| Whole samples, today's fast path | 4.5 | 4.6 | – |
| Today at any other rate | 13.2 | 13.0–13.3 | −71 and −66 dB |
| One pass, 1,024 phases, 256 KB | 6.2 | 6.2–6.5 | −66 dB |
| One pass, 2,048 phases, 512 KB | 6.2–6.9 | 6.3–6.6 | −72 dB |

That is twice as fast with the same error or less. `VR_SndFullBegin`, `VR_SndFullAt`, `fullRead` and the second table go: 100–130 lines out, 60–80 in. Let a loop's position glide back to a whole sample when its rate is 1 again, and treat a Doppler under 0.15 % as none. That alone brings resting loops back to the fast path, and it is a good first commit.

The same reader cures a small defect. Sounds already at 44.1 kHz, 37 of your 375 files, are read by plain linear interpolation at any other rate, and stay so afterwards. That takes 2.4 dB off at 10 kHz and 6.4 dB at 15 kHz.

### 11. Blocks of 256 samples cost much more than blocks of 512 — observed

[`vr_cvars.inc:487`](../../Quake/vr/vr_cvars.inc#L487) · [`vr_menu_rows.inc:3734`](../../Quake/vr/vr_menu_rows.inc#L3734) · [`vr_audio.cpp:1099`](../../Quake/vr/vr_audio.cpp#L1099)

The setting's note says larger blocks make direction changes coarser. They don't: a voice's direction is worked out once per paint, about 1,024 samples, whatever the block.

| Milliseconds per second of sound, 32 voices | 256 | 512 | 1,024 |
| --- | ---: | ---: | ---: |
| Voices' HRTF | 18.1 | 9.5 | 12.3 |
| Voices' direct filter | 2.6 | 2.8 | 2.7 |
| Reverb's convolution at half rate | 6.8 | 2.9 | 1.6 |
| Reverb's decode | 1.8 | 1.4 | 1.4 |
| **Sum** | **29.3** | **16.6** | **18.0** |

In the game, on a busy PC, the sum of all stages went from 118 to 102 ms per second. The HRTF fell from 46.5 to 31.6 and the convolution from 14.0 to 10.7.

**Fix.** Use 512 everywhere and drop the setting and its menu row. 1,024 gains nothing more, doubles the time Steam Audio takes to ease a gain, and needs 24 MB per HRTF copy instead of 14. Two of our easings count blocks, the Doppler's 0.5 and the equaliser's 0.35, so change them to 0.75 and 0.58. Fix the near-field start first (see [Smaller defects](#smaller-defects)), because its error would last twice as long. The golden references change once. Measure it on a Quest 3 before the setting goes: `vr_snd_bench 4` in `ad_tears` with both values needs no code.

### 12. Nine copies of the same HRTF — observed

[`vr_audio.cpp:204–297`](../../Quake/vr/vr_audio.cpp#L204) · [`vr_audio.cpp:1156–1160`](../../Quake/vr/vr_audio.cpp#L1156) · [`vr_audio.hpp:246–252`](../../Quake/vr/vr_audio.hpp#L246)

One copy takes 14.2 MB and 7–11 ms to make. There is one for each of eight lanes and one for the reverb's decode. While the reverb runs, at most four lanes are used. The bilinear look-up writes into the HRTF object, so lanes can't share one: 138 of 20,000 blocks came out different when I tried. The decode doesn't write, so it can share a lane's.

**Fix.** Four copies on the PC and three on the Quest, with the decode reading lane 0's. That is about **71 MB less on the PC**, up to 57 MB less on the Quest, some 50 ms less at the first start, and 30 lines fewer. The recording's own mixer saves the same again while it runs.

### 13. Four effects still wait mid-frame while they sound — observed

[`vr_drillsound.cpp:132`](../../Quake/vr/vr_drillsound.cpp#L132) · [`vr_adweapons.cpp:325`](../../Quake/vr/vr_adweapons.cpp#L325) · [`vr_dynamite_fx.cpp:115`](../../Quake/vr/vr_dynamite_fx.cpp#L115) · [`vr_lancecharge.cpp:308`](../../Quake/vr/vr_lancecharge.cpp#L308)

A sound that starts during the mix is queued. A loop that only changes its volume, pitch or place still waits, because it writes the channel directly. With the Super Nailgun's motor running, 133–147 of 340 frames waited, 0.11–0.19 ms each on the PC. With a boring drill it was 100 of 224. A burning fuse and the Crystal Lance's hum do the same. On the Quest each such frame can lose what finding 1 costs.

**Fix.** Add a third kind of queued call beside start and move in [`iw/snd_dma_defer.c`](../../Quake/vr/iw/snd_dma_defer.c): "drive this loop", keyed by sound, entity and channel, where volume 0 ends it. `LoopHandle` keeps its interface but no longer holds a channel pointer. Convert these four first. The motor has a copy of `LoopHandle`'s code of its own, which goes. About 85 lines out, 45 in.

### 14. The equaliser runs twice while anything moves — observed

[`vr_audio.cpp:722–750`](../../Quake/vr/vr_audio.cpp#L722)

Steam Audio crossfades between two filters whenever its gains differ from the last block's by a single bit. The easing `v.eq += (target − v.eq) × 0.35` makes them differ for dozens of blocks, and the air's share changes with every step you take. Alone, 32 voices cost 3.2 ms per second with steady gains and 7.1 ms with creeping ones. In the game the direct filter costs 9.5–9.9 ms with a still head and 12.4–16.4 ms with a moving one, and 18.4 ms at blocks of 512.

**Fix.** Pass new gains only when one has moved by more than 0.2 % since the last ones passed. That is about twelve lines, and the steps are at most 0.02 dB. It is worth more once the blocks are 512.

### 15. The reverb's second thread mostly waits — source

[`vr_audio.cpp:1004–1011`](../../Quake/vr/vr_audio.cpp#L1004) · [`vr_audio.cpp:1155–1238`](../../Quake/vr/vr_audio.cpp#L1155)

With more than one block in a paint, the reverb's decode is a task of its own that spins until the convolution has finished each block. The project's Quest notes give 0.86–0.90 ms for the convolution, 0.35–0.38 for the decode and 1.03–1.14 for both side by side ([`QUEST_OPTIMISATIONS_LOG.md:3049`](archive/QUEST_OPTIMISATIONS_LOG.md#L3049)). So the split saves 0.1–0.2 ms of the mix's time and burns 0.5–0.6 ms of a worker. The split dates from when the mix still ran on the main thread.

**Fix.** Convolve and decode each block in one task. The result is the same bit for bit, and about 40 lines of ordering rules go. Do it with finding 11. In the same function, turning the room's sound to the head with our own 3 × 3 matrix instead of Steam Audio's rotation saves another 1.5–2 ms per second on the PC.

### 16. Each map load reads every sound file whole to learn whether it loops — observed

[`vr_server.cpp:843–861,4219–4244`](../../Quake/vr/vr_server.cpp#L843) · [`vr_progs.cpp:891`](../../Quake/vr/vr_progs.cpp#L891)

`learnSoundLoops` loads each precached WAV and keeps one flag from it, then forgets the flags at the next map. Loading `e1m1` again with every file in the disk cache spent **33.7 of 282.6 ms** there, the third-largest line of the load. The first load took 224–246 ms on a busy PC.

**Fix.** Keep the flag by name for the session and drop it when the game folder changes, as `mem::AssetCache` does. About 15 lines, and every load but the first gets nearly all of it back. Reading only the chunk headers would help the first load too. Try it, and keep it only if it measures faster: in 30 of your 31 looped files the cue chunk comes after the samples, so the walk has to seek past them.

### 17. The half-rate filter multiplies by zeros — observed

[`vr_audio.cpp:1429–1518`](../../Quake/vr/vr_audio.cpp#L1429)

`HalfBand` has 47 taps, and every second one except the middle is zero by design. Skipping them takes it from **3.2 to 0.3 ms per second of sound**, with outputs equal to within 2.4 × 10⁻⁷. It is a fixed cost of every paint while the reverb runs.

**Fix.** Keep the 11 pairs of side taps and the middle one. In `interpolate`, one phase is then the delayed input itself. Running the convolution at the full rate instead would delete some 250 lines, but at blocks of 512 it costs 5.6 ms per second against 3.2 for half rate with the fixed filter, so I would keep half rate for the Quest's sake. Its switch, `vr_snd_reverb_half`, can go.

### 18. The load builds acoustic meshes for brush models that never reach the scene — source

[`vr_audio.cpp:2529–2542`](../../Quake/vr/vr_audio.cpp#L2529) · [`vr_audiosim.cpp:579–602`](../../Quake/vr/vr_audiosim.cpp#L579)

Since `4e1111ed66` the load makes a sub-scene for every submodel of the map. Triggers are never sent to the client, and `func_illusionary` becomes a static entity, which the acoustics never place. In the hub that is **62,415 of 62,559** submodel triangles, its pines. In `ad_sepulcher` it is 15,070 of 53,515. The hub's share costs a worker about 76 ms and some 8 MB, by scaling from other builds, plus the main thread's walk over those faces.

**Fix.** Read the entity lump once and skip triggers and the `func_illusionary` that are made static. `geomod::staticEntities` already reads it for a similar reason. Do this before or with finding 9, or the pines are built twice.

## For your ear

These change what is heard, so numbers alone can't decide them.

### 19. A storm takes 18 voices — observed

[`vr_rainsound.cpp`](../../Quake/vr/vr_rainsound.cpp) · [`vr_windsound.cpp`](../../Quake/vr/vr_windsound.cpp) · [`vr_thundersound.cpp`](../../Quake/vr/vr_thundersound.cpp)

Rain uses up to 8 voices, wind 4 and thunder 6. In `e1m5`'s own storm 19–22 of the 32 voices were in use, against 7–8 with the rain off. That is 18.7 ms more worker time per second of sound, and on the Quest, with 24 voices, few are left for a fight.

Eight of these are wide beds that come from a side of the sky rather than a point. They could go into the reverb's four-channel bus before its decode instead of each through the HRTF. That saves about 1.8 ms per second and a voice for each on the PC. Two things speak against it: the bus blurs direction, and it runs at half rate, so rain's content above 11 kHz would need its own way in. Try it only if a storm on the Quest measures badly.

### 20. A shorter mix-ahead — observed on the PC only

[`snd_dma.c:125`](../../Quake/snd_dma.c#L125) · [`iw/snd_dma_mixpool.c:12–17`](../../Quake/vr/iw/snd_dma_mixpool.c#L12)

A new sound, and the turn of your own head, waits behind 71–100 ms of sound already mixed, plus 23 ms of device buffer. Studies of head-tracked sound put the just noticeable delay at about 60–70 ms and call under 30 ms hard to detect ([Brungart 2006](https://aes2.org/publications/elibrary-page/?id=13665), [Brungart 2004](https://repository.gatech.edu/entities/publication/89a2958f-fc6d-4021-ba14-e2f2f7b3e6ef), [Wenzel 1999](https://hsi.arc.nasa.gov/publications/Wenzel_1999_system_lantency_virtual_sounds.pdf)).

| `_snd_mixahead`, 32 loops, 90 Hz, PC | Underruns | Least lead |
| --- | ---: | ---: |
| 0.1 (now) | 0 | 75.5 ms |
| 0.08 | 0 | 29.0 ms |
| 0.06 | 0 | 11.6 ms |
| 0.03 | 1 | 5.8 ms |

0.08 is a safe first step on the PC and takes 20 ms off every sound. The Quest needs its own run first. An earlier test there with a 50 ms threshold had one underrun in 1,371 fight frames ([`ROUND26.md:6192`](archive/ROUND26.md#L6192)), and its worst logged mixes took up to 23 ms.

Two things have to go with it. The rule that leaves `S_Update`'s paint to the pool wants 60 % of the mix-ahead painted. With blocks of 512 and 0.08 the lead after a device step is 2,048 samples, just under that, so the rule should count device steps instead. And the played part of the ring has to be cleared, see the next section. `_snd_mixahead` is one of Quake's own settings, which every saved config writes out, so players keep 0.1 unless it gets the same step as `volume` ([`vr_cvars.cpp:1030`](../../Quake/vr/vr_cvars.cpp#L1030)).

### 21. With the HRTF off, spatial sounds are 4 dB too quiet — observed

[`vr_audio.cpp:824–843`](../../Quake/vr/vr_audio.cpp#L824) · [`vr_audio.cpp:2104`](../../Quake/vr/vr_audio.cpp#L2104) · [`vr_tunables.inc:62`](../../Quake/vr/vr_tunables.inc#L62)

`vr_snd_spatial_level` takes 4.1 dB off every voice to undo the HRTF's gain of 2, but that gain is applied only with the HRTF on. With "Sounds Around Your Head (HRTF)" off, the same sound measured 3.7 dB below the HRTF and Quake's own mixer from the front, and 4.0 dB below Quake's from the side.

**Fix.** Fold the two numbers: `vr_snd_hrtf_gain` 2 becomes 1.25 and `vr_snd_reverb` 0.5 becomes 0.31, then `vr_snd_spatial_level` and `vr_snd_flat_hands_level` go, about 23 lines. With the HRTF on nothing changes by more than 0.05 dB. It does change a number you chose, though not its sound: [`ROUND28.md:17702`](archive/ROUND28.md#L17702) keeps your 2 and calls 1.25 "the even level".

## Smaller defects

By reading, unless a row says **observed**. Each was checked a second time by a reader who tried to refute it.

### In every game

| What happens | Where | Fix |
| --- | --- | --- |
| When the game stalls for longer than the sound mixed ahead, the device plays the ring again from 0.37 s earlier until the next mix. One underrun after a 500 ms stall **observed**, the repeat by reading | [`snd_sdl.c:67–108`](../../Quake/snd_sdl.c#L67) | Clear each stretch after it is copied, 5 lines |
| The first block of a sound close to the head has the wrong loudness in each ear: 4 dB too loud in the far one at 40 cm. `v.first` is cleared before the near-field code reads it. The same ramp mixes up the ears when a sound changes sides between two paints, up to 4.3 dB | [`vr_audio.cpp:565`](../../Quake/vr/vr_audio.cpp#L565), [`806`](../../Quake/vr/vr_audio.cpp#L806) | Clear it after line 875 and keep the gains per ear |
| After spatial audio has run once and is switched off (splitscreen, `vr_snd_spatial 0`), every frame and every paint releases all voices and resets the whole reverb, 54–125 µs each time (**observed** in a benchmark) | [`vr_audio.cpp:2495`](../../Quake/vr/vr_audio.cpp#L2495), [`3012`](../../Quake/vr/vr_audio.cpp#L3012) | A flag "already released", 5 lines |
| Since `4e1111ed66` a prop that breaks or is picked up while it slides goes on scraping for up to half a second. The new clean-up forgets the scrape before the code that stops it looks | [`vr_physsound.cpp:654`](../../Quake/vr/vr_physsound.cpp#L654) | Call `stopScrape` there first, 5 lines |
| With Decals off, dripping water and blood never land: no splash, no drip sound, and after 192 drops none falls any more on that map | [`vr_decals.cpp:3070`](../../Quake/vr/vr_decals.cpp#L3070) | Run `gore::frame()` before the test of `vr_decals` |
| A click started while the view is set up waits for the mix, though its start would be queued | [`snd_dma.c:1532`](../../Quake/snd_dma.c#L1532) | Delete the line |
| The first time a sound is heard, the main thread walks all of it to find its peak: 794,000 steps for the 18 s rain loop | [`vr_soundmix.cpp:302`](../../Quake/vr/vr_soundmix.cpp#L302) | Take the peak in `ResampleSfx`, 16 lines fewer |
| The clang of a weapon knocked out of a hand comes 150 ms after the alert that starts with it. The file begins with 150 ms at −54 dB or less (**observed** in the file). By default only players can disarm each other | [`disarm_clang.wav`](../../quakevr/sound/vr/disarm_clang.wav) | Cut the first 3,308 samples, and the same in `make_disarm_sounds.py` |

### Splitscreen and the desk player

| What happens | Where | Fix |
| --- | --- | --- |
| The desk player hears no shot's first 23 ms, the crack, and loops jump for them while the headset player moves. Their copy is read after the voices have moved the channel on | [`snd_mix.c:699–703`](../../Quake/snd_mix.c#L699), [`iw/snd_mix_desk.c:18`](../../Quake/vr/iw/snd_mix_desk.c#L18) | Paint the desk first and give the copy its own read position, about 8 lines |
| With an output of their own they hear 11 kHz sounds with harsh images above 5.5 kHz | [`iw/snd_mix_desk.c:37`](../../Quake/vr/iw/snd_mix_desk.c#L37) | Read them band-limited, 5 lines, same loop |
| Since `4e1111ed66` they also get neither the ready-made room tail of an indoor shot nor any reverb | [`vr_gunsfx.cpp:540`](../../Quake/vr/vr_gunsfx.cpp#L540) | Add `&& snd_deskmode != 2` |
| Their choice of output is compared with the system's default device, not with the one `snd_device` opened. A device that is unplugged stays "open" | [`vr_deskaudio.cpp:50`](../../Quake/vr/vr_deskaudio.cpp#L50), [`142`](../../Quake/vr/vr_deskaudio.cpp#L142) | Keep the opened device's name, look at its status once a frame |
| Gore and drip sounds measure distance from the view being drawn, so one player's sounds are dropped for being far from the other. Flies gather only round bodies that player 1 sees | [`vr_goresound.cpp:282`](../../Quake/vr/vr_goresound.cpp#L282), [`vr_amb_flies.cpp:344`](../../Quake/vr/vr_amb_flies.cpp#L344) | One `seat::viewDistance` to the nearest local player |
| A second player who crawls is heard twice | [`vr_slidesound.cpp:157`](../../Quake/vr/vr_slidesound.cpp#L157) | Skip local players in the timed scuff |

### Microphone and voice chat

| What happens | Where | Fix |
| --- | --- | --- |
| With push-to-talk, Automatic Gain keeps adapting to the open microphone between presses, so your first words after a loud noise can be too quiet. Each press also begins with 20 ms of the last one | [`vr_voicechat.cpp:808`](../../Quake/vr/vr_voicechat.cpp#L808) | Return early when nobody needs the samples, and reset RNNoise there |
| Voice activation keeps the microphone, RNNoise and Opus running when nobody else can hear you | [`vr_voicechat.cpp:852`](../../Quake/vr/vr_voicechat.cpp#L852) | Ask for one listener who isn't on this machine |
| On the Quest the first voice note stops the game until the permission dialog is answered | [`vr_voicenotes.cpp:521`](../../Quake/vr/vr_voicenotes.cpp#L521) | Ask when the feature is switched on |
| A flat player who talks sees TALKING twice. Two lines meant for the test harness are printed on every player's console | [`vr_voicechat.cpp:1689`](../../Quake/vr/vr_voicechat.cpp#L1689), [`719`](../../Quake/vr/vr_voicechat.cpp#L719) | Two conditions |

### Music and the Quest

| What happens | Where | Fix |
| --- | --- | --- |
| Setup copies *Dwell*'s 16 MP3 tracks to the Quest, 106 MB, which can't play them. 12 of its 24 maps are silent there | [`QuestFiles.cs:249`](../../Installer/src/QuakeVR.Installer.Core/Quest/QuestFiles.cs#L249) | Build the vendored mpg123 for Android and time it there. Until then filter mod folders as `id1/music` is filtered |
| The music is decoded on the job pool. On a Quest a blast keeps both workers busy for 100–450 ms, and once the ring is empty the main thread decodes. By a small model, 1–5 times a blast | [`vr_music.cpp:308`](../../Quake/vr/vr_music.cpp#L308) | Post it on the mix's own thread, which is idle then. Count it on a Quest first |

### Recording, tests and tools

| What happens | Where | Fix |
| --- | --- | --- |
| In the game-time sound file a loop that is stopped by clearing its channel drones on: a dropped drill, a pulled wall torch. Sounds without a voice play there at their unpitched rate | [`vr_audio.cpp:3778`](../../Quake/vr/vr_audio.cpp#L3778), [`3932`](../../Quake/vr/vr_audio.cpp#L3932) | 3 and 13 lines |
| With `vr_timescale_wav 1` saved, the room is simulated for two listeners in every session: 25.3 ms a run instead of 16.3, **observed** | [`vr_audio.cpp:2642`](../../Quake/vr/vr_audio.cpp#L2642) | Only while a file is made |
| Starting a capture throws away a finished one that isn't written yet | [`vr_audio_cmds.cpp:230`](../../Quake/vr/vr_audio_cmds.cpp#L230) | Flush first, 17 lines fewer |
| A map change during `vr_soundmix_test` leaves the limiter, the music and in its second half the spatial audio at 0, and saves them | [`vr_soundmix_test.cpp:58`](../../Quake/vr/vr_soundmix_test.cpp#L58) | Restore from state that outlives the map |
| The Sound Mixer's Reset All sets every category to 0 dB. Your own levels have been the defaults for a while, and 12 of the 15 aren't 0, so the button moves them away from the shipped mix and saves that. Development builds only | [`vr_menu_soundmix.inc:76`](../../Quake/vr/vr_menu_soundmix.inc#L76) | `tunableReset` instead of `setDb`, and the help text |
| `QVR_NO_TESTS` is defined for C++ files only, so releases carry the music stream test | [`vr.cmake:305`](../../Quake/vr/vr.cmake#L305) | One line |
| `vr_snd_test bench` reports the hybrid reverb as its headline, which no quality setting uses | [`vr_audiotest_mix.cpp:39`](../../Quake/vr/vr_audiotest_mix.cpp#L39) | Report the convolution, or drop it for `vr_snd_bench` |

## Simplification

What can go without a change you would hear. Lines are out / in, counted by reading, not by doing it. Together they come to about 4,800 out and 1,100 in, and a few rows overlap with the findings above.

### Mixer and spatial audio

| What | Where | Lines |
| --- | --- | ---: |
| The mixer's second "room" output, unused since `4e1111ed66`. Its zeros are still added to every paint | [`vr_audio.cpp:1295–1320`](../../Quake/vr/vr_audio.cpp#L1295) | 48 / 3 |
| The carry between paints and `VR_SndRebase`. A paint is always whole blocks now | [`vr_audio.cpp:3036–3057`](../../Quake/vr/vr_audio.cpp#L3036) | 45 / 2 |
| `vr_snd_hrtf_sofa`: can't be set in a release, used nowhere | [`vr_audio.cpp:203–297`](../../Quake/vr/vr_audio.cpp#L203) | 98 / 0 |
| Eight comparison switches that have long stood at their measured values: `snd_mixasync`, `snd_mixasync_lead`, `snd_deferstarts`, `snd_precachenowait`, `vr_snd_reverb_duty`, `_still`, `_still_time`, `_half` | [`iw/snd_dma_mixstate.c:5`](../../Quake/vr/iw/snd_dma_mixstate.c#L5) | 55 / 8 |
| The 44-byte WAV header, written by hand in eight places | [`vr_audio.cpp:2209`](../../Quake/vr/vr_audio.cpp#L2209) and six other files | 155 / 45 |
| Clamp-and-halve, the limiter's wrapper and the water filter, several copies each | [`vr_audio.cpp:3313–3513`](../../Quake/vr/vr_audio.cpp#L3313), [`snd_mix.c:779`](../../Quake/snd_mix.c#L779) | 110 / 46 |
| Two getters without a caller and the checker's rule that exists for them | [`snd_mix.c:513–556`](../../Quake/snd_mix.c#L513) | 40 / 5 |
| Quake's pan and distance formula, written a second time | [`vr_audio.cpp:2734–2796`](../../Quake/vr/vr_audio.cpp#L2734) | 20 / 3 |
| `vr_snd_play` and `VR_SndHandOf`, without a real user | [`vr_audio_cmds.cpp:316`](../../Quake/vr/vr_audio_cmds.cpp#L316), [`vr_audio.cpp:2670`](../../Quake/vr/vr_audio.cpp#L2670) | 42 / 2 |
| Three copies of each block between buffers in one voice, and the decode's own output buffers, 24 KB | [`vr_audio.cpp:690–894`](../../Quake/vr/vr_audio.cpp#L690) | 37 / 8 |
| The category rules compare the game folder's path for every playing channel | [`vr_soundmix.cpp:117`](../../Quake/vr/vr_soundmix.cpp#L117) | 9 / 4 |
| Dead values in the mix trace, seven small leftovers. The trace itself stays, as you decided on 12 December | [`iw/snd_dma_mixjob.c:5`](../../Quake/vr/iw/snd_dma_mixjob.c#L5) | 42 / 9 |

### Acoustics

| What | Where | Lines |
| --- | --- | ---: |
| The main thread walks all faces of the map twice at each start, once for the scene and once for the craters. A walk of the hub takes 6 ms on the PC and 16–18 ms on the Quest by the project's notes | [`vr_audiocarve.cpp:98–205`](../../Quake/vr/vr_audiocarve.cpp#L98) | 60 / 20 |
| The release of a built scene, written three times, and the mesh settings twice | [`vr_audiosim.cpp:464–680`](../../Quake/vr/vr_audiosim.cpp#L464) | 65 / 10 |
| The second way to make a brush model's sub-scene, used only by tests | [`vr_audiosim.cpp:734–792`](../../Quake/vr/vr_audiosim.cpp#L734) | 40 / 10 |
| Clipping every triangle into every cell at the first crater, though only the carved cells are read, about 18 MB in `ad_tears` | [`vr_audiocarve.cpp:151–205`](../../Quake/vr/vr_audiocarve.cpp#L151) | 20 / 10 |
| The world's first mesh stays allocated after the first crater, 15–53 MB on big maps | [`vr_audiosim.cpp:426`](../../Quake/vr/vr_audiosim.cpp#L426) | 0 / 2 |
| 20–31 % of the triangles are there only because of the compiler's extra points on straight edges | [`vr_audiosim.cpp:122`](../../Quake/vr/vr_audiosim.cpp#L122) | 0 / 13 |
| Air absorption carried through the simulation though it is a function of distance. Accessors and a hybrid field nobody uses | [`vr_audiosim.cpp:874`](../../Quake/vr/vr_audiosim.cpp#L874), [`vr_audiosim.hpp:128`](../../Quake/vr/vr_audiosim.hpp#L128) | 44 / 10 |

### Music and codecs

| What | Where | Lines |
| --- | --- | ---: |
| `Windows/codecs`, `curl` and `zlib`, both Makefiles and their scripts. The Makefiles name files that are gone, and only sound-making scripts still load the DLLs, which ffmpeg can replace. Also 3.5 MB of binaries | [`CMakeLists.txt:257`](../../CMakeLists.txt#L257), [`Makefile:223`](../../Quake/Makefile#L223) | 1,085 / 25 |
| One set of codecs instead of three. Start with the Quest's MP3 (above). Linux can follow | [`codecs.cmake`](../../Quake/vr/codecs.cmake) | 260 / 130 |
| The second, synchronous decode path, two branches that can't run, and the pause kept in three places | [`iw/bgmusic_async.c:4–32,111–168`](../../Quake/vr/iw/bgmusic_async.c#L4) | 54 / 2 |
| The search for a loose track, written twice. Ask the load's file cache first | [`vr_music.cpp:92–199`](../../Quake/vr/vr_music.cpp#L92) | 72 / 58 |

### Effects

| What | Where | Lines |
| --- | --- | ---: |
| Two caches in front of `S_PrecacheSound`, which is already a hash look-up | [`vr_gunsfx.cpp:433`](../../Quake/vr/vr_gunsfx.cpp#L433), [`vr_playersteps.cpp:79`](../../Quake/vr/vr_playersteps.cpp#L79) | 57 / 2 |
| The motor's and the weather's own copies of `LoopHandle`, with finding 13 | [`vr_adweapons.cpp:276`](../../Quake/vr/vr_adweapons.cpp#L276) | 92 / 33 |
| Loading files and finding a free voice, twice, in gore and grass | [`vr_goresound.cpp:224`](../../Quake/vr/vr_goresound.cpp#L224), [`vr_grasssound.cpp:119`](../../Quake/vr/vr_grasssound.cpp#L119) | 80 / 35 |
| "Never the same take twice", by hand in several files. Seven sounds lack it | [`vr_random.hpp:62`](../../Quake/vr/vr_random.hpp#L62) | 40 / 22 |
| Texture to material, looked up four ways. Start with the climbing hand's grab, [an open backlog item](BACKLOG.md#L42): a door marked as wood can sound of metal there | [`vr_surface_audio.cpp:63`](../../Quake/vr/vr_surface_audio.cpp#L63), [`vr_physsound.cpp:391`](../../Quake/vr/vr_physsound.cpp#L391) | 48 / 22 |
| Knocks, blows, wall kicks and stomps: the same call, volume guard and debug print ten times | [`vr_physsound.cpp:969`](../../Quake/vr/vr_physsound.cpp#L969) | 80 / 20 |
| The water's own copy of what the physics sounds do: a set of takes, their numbers, the pick | [`vr_physics_water.cpp:142`](../../Quake/vr/vr_physics_water.cpp#L142) | 55 / 15 |
| Six more places that search the server's sound list name by name, beside the new hash | [`iw/sv_soundhash.c`](../../Quake/vr/iw/sv_soundhash.c) | 75 / 20 |
| Two debug prints for every sound the server starts, the older one with a hook in Ironwail's `pr_cmds.c` | [`vr_impacts_server.cpp:81`](../../Quake/vr/vr_impacts_server.cpp#L81) | 15 / 5 |
| Six indoor gun tails made at every start, 294 KB, and never played while the reverb is on | [`vr_gunsfx.cpp:375`](../../Quake/vr/vr_gunsfx.cpp#L375) | 3 / 12 |

### Voice chat

| What | Where | Lines |
| --- | --- | ---: |
| Opus's error correction, set but never coded at 24 kbit/s since 30 November. Every frame already goes out twice | [`vr_voicechat.cpp:117`](../../Quake/vr/vr_voicechat.cpp#L117) | 53 / 7 |
| A cache and 25 name comparisons before asking whether the player has the feminine voice | [`vr_voice.cpp:1462`](../../Quake/vr/vr_voice.cpp#L1462) | 40 / 8 |
| Three pieces of code that open and close the microphone, two busy checks | [`vr_voicenotes.cpp:76`](../../Quake/vr/vr_voicenotes.cpp#L76) | 40 / 30 |
| Voice chat's own 48 kHz resampler, beside the mixer's | [`vr_voicechat.cpp:229`](../../Quake/vr/vr_voicechat.cpp#L229) | 93 / 45 |
| Test Microphone's copy of `pump()`, the one-time key binding, the list of microphones on the console, two menu rows, eight unused declarations | [`vr_voicechat.cpp:1213`](../../Quake/vr/vr_voicechat.cpp#L1213) | 106 / 32 |
| Comparisons with the sound path of before 30 November in its tests | [`vr_voicechat.cpp:1914`](../../Quake/vr/vr_voicechat.cpp#L1914) | 85 / 60 |

The audio tests also repeat their room set-up and loaders, 150 / 60 lines.

### Game code and sound files

| What | Where | Lines |
| --- | --- | ---: |
| *Arcane Dimensions*' rumble, wind and wood ambients, one function each with the same body | [`ad_sounds.cpp:524`](../../Quake/game/ad/ad_sounds.cpp#L524) | 296 / 110 |
| The sword-swing sound, once for each of nine monsters, and the hammer ogres' twice | [`ad_mon_bossjudicator.cpp:27`](../../Quake/game/ad/ad_mon_bossjudicator.cpp#L27) | 250 / 45 |
| Each monster's list of sounds, written again for the horde and for the infected | [`vr_mg_horde.cpp:231`](../../Quake/game/vr_mg_horde.cpp#L231) | 180 / 35 |
| "One of these files at random" as an if-ladder, in 25 functions of ours. Leave the imported mods' | [`vr_enemyguns.cpp:82`](../../Quake/game/vr_enemyguns.cpp#L82) | 180 / 10 |
| `SightSound`, one `if` for each monster, as a table | [`ai.cpp:445`](../../Quake/game/ai.cpp#L445) | 125 / 35 |
| 27 water sounds that the engine has already precached | [`world.cpp:53`](../../Quake/game/world.cpp#L53) | 28 / 0 |
| Seven drill sounds that nothing has played since 26 December, 0.6 MB in every download. `bladeflesh.wav`, your recording behind the blade sounds, isn't played either: keep it, but beside its script rather than in the shipped folder | [`sound_categories.txt:55`](../../quakevr/data/sound_categories.txt#L55) | 3 / 0 |
| `make_burst_sounds.py`, replaced on 21 December. In the same change keep two other scripts from overwriting three sounds you edited by hand | [`make_adweapon_sounds.py:182`](../../Misc/quakevr/make_adweapon_sounds.py#L182) | 156 / 5 |
| `sounds_ours_check.py` reports no problem, though eight files are in no row of `SOUNDS_OURS.md`: a range there covers whatever sorts between its ends. Make ranges exact and let the build run it | [`sounds_ours_check.py`](../../Misc/quakevr/sounds_ours_check.py) | 4 / 16 |
| Wrong rates, 12 wrong lengths and 82 rows naming `.qc` files in that document, and about a dozen comments that describe the sound path of before 30 December | [`SOUNDS_OURS.md:6`](SOUNDS_OURS.md#L6) | 30 / 25 |

**Beyond audio.** Looking for the callers of these sounds turned up some **13,000 lines of game code that nothing can reach**: 353 functions, most of them *Arcane Dimensions*' and *Copper*'s own player, impulse and weapon code, which yours replaced. Two separate scans agree on 327 of them. The list is `scratch/audio-review-1231/dead_game_code.txt` (not in git). This code costs no frame time, only source, build time and size. [`REVIEW_NEXT_1222.md:218`](archive/REVIEW_NEXT_1222.md#L218) recommended leaving such code because old saves may name it, and [that reason is gone](CODE_STYLE.md#L467) since 25 December. It is a job of its own.

## Questions for you

None of these blocks the rest. They are on your questions page as well, one by one.

1. **"Off (Quake's 11 kHz)" of `vr_snd_fullband`.** It is now the only user of the 257-tap `AntiAlias` filter and of a second path for the voices. If you no longer compare against it, 200 lines go and 20 come. Nothing gets faster at the default.
2. **The choke sounds**, switched off since 21 October. They keep a mute list on the server, a hook in `sv_main.c` and code in three game files. Removing them takes 140 lines out. Until you decide, one line can stop their two files from being loaded.
3. **`vr_voice_export`**, the WAV and spectrogram writer for October's voice decision, 170 lines. And **`+vr_note`**, the second command for voice notes, 8 lines.
4. **Test code in releases.** 99 of the engine's 103 test files, 63,000 lines, are built into every release, the audio ones among them. If they should leave as the game's tests did, one rule in the build is better than guards file by file.
5. **Player rows that may be only comparisons by now:** `vr_snd_hrtf_interp`, `vr_snd_air`, `vr_snd_hands` and `vr_snd_follow`. Do you still want a player to see each of them?
6. **Copper's own versions of id's monsters, items and weapons.** Yours always spawn, so these 41 run only when somebody types a `cu_` name into the toolgun or the console. If you don't compare against them any more, another 6,300 lines can go with the unreachable game code.

## Not settled without a measurement

- **Splitting the voices over the pool.** The mix has its own thread now, so the split may no longer pay. If `split = false` keeps the joins near zero in a fight on a Quest and with 64 voices on a PC, about 110 lines of lanes and job sites go. Try it after findings 1, 11, 12 and 15.
- **Noise suppression and Opus on the main thread.** 0.18 ms a frame on the PC while you talk. Nobody has measured the Quest. Below about 0.2 ms there, leave it.
- **Starved music on the Quest**, see [Music and the Quest](#music-and-the-quest).
- **Ragdolls that scrape.** The contacts of every awake body are read before its speed is tested ([`vr_box3d_step.cpp:1126`](../../Quake/vr/vr_box3d_step.cpp#L1126)). Testing first gives the same result and saves at most 0.05 ms a frame on the PC. Keep it only if the Quest shows it.

## Looked at and turned down

- **Removing the mix's own thread or the queue of deferred starts.** Both were measured on the Quest and earn their place. The thread took the wait from 2–6 ms to 0.01, the queue from 0.41 to 0.06 ms a frame.
- **Painting from SDL's callback.** The voices read channels, hands and entities that the game is changing.
- **Culling quiet voices, a shorter or coarser reverb, replacing Steam Audio's direct filter.** You decided against these in October ([`ROUND21_2026-10-01_03.md:4761`](archive/ROUND21_2026-10-01_03.md#L4761)), and I found nothing that reopens it.
- **The hybrid reverb.** It isn't cheaper, and its tail is 13–20 dB quieter.
- **Embree, and SSE4 instead of AVX2, in Steam Audio.** For Embree see finding 9. A reviewer's bench had SSE4 ahead. In mine AVX2 won: 18.0 against 26.0 ms at 256 samples and 9.4 against 13.0 at 512.
- **One HRTF shared by all lanes.** The bilinear look-up writes into it, and blocks came out different.
- **Nearest-direction HRTF for far voices, or all far voices in one ambisonic field.** The first has audible steps, the second is clearly blurrier. Keep the second in mind if the Quest is still short of time after everything here.
- **A cap on voices that start in one mix.** Measured without gain on 7 December.
- **Keeping the acoustic scene across a reload of the same map.** It needs a key for the map and its craters. Only a measured restart of a big map on the Quest would justify that.
- **Fewer posts of the music job.** They are 43 a second at any frame rate, not one a frame. It would save 0.1 ms per second and leave less music buffered.
- **Removing the 8-bit painter.** Every sound is turned into 16 bits before it is painted, so the 8-bit loop and its 32 KB table could go, 100 lines. But most of it is Ironwail's own code, and quiet 8-bit sounds would come out up to 5.5 dB louder.
- **A cheaper limiter for quiet passages.** The whole limiter costs 0.35–0.5 ms per second.
- **Halving the rate of the weather files, or compressing them.** They are 58 % of the sound folder, but the rain and thunder have content above 11 kHz, and compression saves disk space only.
- **Removing tracker music, the mix trace, `snd_testclock` or the game-time render.** Each has a user, or you chose to keep it.
- **Folding `vr/iw/snd_*.c` back into Ironwail's files.** [`IRONWAIL_ISOLATION.md`](IRONWAIL_ISOLATION.md) rules it out.
- **Sending fewer sounds to remote players.** `vr_net_cullbroadcast` already does it.
- **Tidying the imported mods' sound code further.** [`ARCHITECTURE_GUARDS.md:285`](ARCHITECTURE_GUARDS.md#L285) advises against rewriting it. The 37 simple ambient entities also have to keep their bodies, because the map editor's file is made from them. The two *Arcane Dimensions* rows above are long enough to be exceptions.

## Measurements

An i9-13900K with 64 GB, Windows 11, while other sessions and programs were running. The test game ran hidden and on SDL's dummy sound device. Runs with a moving head used the mock headset paced at 90 Hz. "Before" is a build of the parent of `4e1111ed66`. Library timings call `phonon.dll` 4.8.1 directly, pinned to performance cores, and repeat each case several times.

| Finding | How to repeat it |
| --- | --- |
| 1, 13 | `vr_snd_bench_spawn 32`, `snd_mixstats reset`, ten seconds of play, `snd_mixstats`: joins by file and line |
| 2 | Rockets into one hole, `vr_snd_info` after each: triangles built and worker time. `vr_geomodaudio_test` passes in both builds, 16 of 16 |
| 3 | `-nomic`, `vr_test_mic_level 0`, `vr_voicechat_test_tone 440`, Test Microphone (`vr_voicechat_mic_test 1`), `vr_snd_capture`. Then `flush`, and the same again |
| 4 | The track in a PAK followed by another file, and as a loose file |
| 5 | Mock headset: `vr_debug_runtime_menu 1`, `pause`, `vr_debug_runtime_menu 0`, `pause`, then the next map |
| 6 | Flat, `vr_test_mic_level 0` before anything else so that no device opens, then 0.5: seconds until a super shotgun's smoke is gone, with the blow's effect widened to the 0.75 m in which the microphone is wanted |
| 7, 8 | `vr_snd_capture` around ten starts with the category at −60, 0 and +12 dB, and around a hum replaced by `misc/null.wav` |
| 9 | `vr_snd_info` for the time of a run, and the maps' meshes in a small program against `phonon.dll` |
| 10, 11, 14 | `vr_snd_bench 4` with 32 spawned loops, head still and moving, `vr_snd_frame` 256, 512 and 1024 |
| 16 | `map e1m1` twice with `vr_startup_times` |
| 19 | `vr_snd_bench` in `e1m5` in its storm, then with `vr_rain 0` |
| 20 | `_snd_mixahead` from 0.1 to 0.03, 90 Hz, `snd_mixstats`: least lead and underruns |
| 21 | `vr_snd_play_dir` ahead and to the right, `vr_snd_capture`, with the HRTF on, off, and `vr_snd_spatial 0` |

My estimate for findings 10, 11, 14 and 17 together adds separately measured parts. Measure the sum again once they are in.

## Not covered

- **No headset.** Findings 1, 9, 11, 12, 15 and 20 matter most on the Quest and need a run there. I tried once, silently and without installing anything. The Quest 3 didn't start the game, because a system dialog is open on it, by its window list the USB debugging prompt, and that is yours to answer. Afterwards `python scratch/audio-review-1231/quest_sound.py` (not in git) takes the figures for 10, 11, 14, 15 and 20 in about five minutes. The build installed there is beta 16, from before the overhaul, so finding 1 needs a newer one.
- **No Linux run**, no second sound card, no real microphone, no Bluetooth headset.
- **No listening.** The kit keeps test games silent, so levels, steps and spectra stand in for ears. The items under [For your ear](#for-your-ear) wait for yours.
- SDL's own buffer on Android. It never asks AAudio for its low-latency mode, so there may be more delay than the 23 ms counted here.
- The inside of the vendored decoders, Opus and RNNoise beyond the parts named.

## Suggested order

1. **Done: about ten small fixes, each on its own:** findings 1 (with the renderer's and the menu's mix), 3, 4, 5, 6, 7 and 8, the near-ear start, the repeated ring and the scrape that outlives its prop.
2. **The crater rebuild**, finding 2 with its three companions.
3. **Resting doors as meshes**, findings 9 and 18 together.
4. **One change to the voices' processing:** 512-sample blocks, steady equaliser gains, reverb in one task, half-rate filter, four HRTF copies (findings 11, 12, 14, 15 and 17). The golden references change once.
5. **The one-pass reader**, finding 10. Its Doppler threshold can go in with step 1.
6. **The loop queue**, finding 13.
7. **The deletions**, in any order. They are the easiest to review file by file.

A Quest 3 run before step 4 and one after it would settle most of what this review had to estimate.
