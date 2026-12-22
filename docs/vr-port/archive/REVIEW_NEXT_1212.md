# Review of next, 12 December 2026

Range `a2297543a9e87e88c44fa711af119ddd2b3d33bb..7a8bd41912ae8183c8a9b1437c2a337ec7c519a2`.
838 commits, 912 files. File references below use the reviewed revision under Quake/vr unless indicated. The integration merge includes later work through 1bf5d22616. Only overlapping changes received a second review. The review covered selected source paths, generated settings and test tools.
It was not a line-by-line audit of every file. Tests used Windows, mock VR, flat mode, local seats and
loopback processes. Quest comparisons used saved captures. No fresh headset, HDR display or two-machine run.

## Fix first

1. **Large saves can block late joins.** `vr_geomod_net.cpp:692–708,1312,1389` packs every saved box
   into one reliable Begin record. At 1,332 boxes the coordinates alone consume 63,936 bytes, leaving
   no room for headers. The sender retries forever. Split the box list into ordered chunks, version the
   protocol and test joins at 1,331, 1,332 and 4,096 boxes with a subsequent live carve.
   *Verdict (revmp): TRUE, fixed.* At 1,332 boxes a joining client got nothing at all, then or later (`mp_geomodjoin`,
   red before). The boxes go in messages of 25; net version 65.
2. **Teleport aim can leak between seats.** `vr_client.cpp:504,619` calls `teleport::update` for valid
   flat hands too. `vr_teleport.cpp:68–83,796–846` shares aim and release state. Bind the gesture to
   the initiating seat. Test a headset release while a second player turns, then swap seat order.
   **TRUE, fixed (revseat):** player 1's let-go landed on player 2's aim, player 2's let-go teleported player 1.
3. **Remote teleport validation uses the host's personal settings.** Compare `vr_physics.cpp:1560–1576`
   with `vr_teleport.cpp:828` and `vr_cvars.inc:1578`. Agree on the host's range limit and send each
   player's locomotion mode. Check airborne refusal and arrival speed with mode 2 joining mode 0.
   **TRUE, fixed (revseat):** mode 2 joining mode 0 arrived at 200 units a second, mode 1 joining mode 2 was refused in
   a jump. The mode is now each player's own (sent), the range the host's rule.
4. **Drill audio still shares local voices.** `vr_drillsound.cpp:90,301–330` advances the same two
   voices and clock per view. Key loops by player and hand, update once per game frame and test releasing
   one drill while another keeps running. Retire `vr_drill_sound_old` after confirming the recorded set.
   The host and client currently choose their layers independently, risking missing or doubled loops.
   **TRUE, fixed (revseat):** a drill put away or its player gone left loops playing; one voice a player and hand now.
   `vr_drill_sound_old` stays (he has not said the recorded set is good yet) but is the host's rule, so both sides agree.
5. **Destruction settings have no multiplayer owner.** Startup warnings cover `vr_cvars.inc:2542–2600`.
   Classify gameplay settings for explosions, doors and materials as host rules, rubble visuals as local.
   Check the rule payload size, late joins and restoration of personal settings after disconnect.
   *Verdict (revmp): TRUE, fixed.* 31 settings had no kind: 29 are the host's rules now, the rubble's two each player's
   own. The carving itself was already the host's alone; what was wrong was a joined player's menu (his own values,
   changeable, doing nothing).

## Reproduce before changing gameplay

6. **A queued flat reload action may survive a swap.** `vr_flatprocreload.cpp:160,2398–2471` tracks
   the hand. Test a tap followed by a drop or swap during recovery. Cancel the queued action if the
   original item leaves the hand, preserving taps on the same item.
   **TRUE, fixed (revseat):** only the queued shot; after a switch the next gun fired it. The swap and drop keys already
   wait for it.
7. **Predicted climbing may release early.** `vr_climb.cpp:3199` changes a push to a grip on hand
   closure. `vr_pmove.cpp:1673` checks height before replay. Test closing and lifting under latency.
   Share the transition if the server corrects the predicted pose.
   *Verdict (vrmantle): TRUE, fixed.* Only an empty hand's push (Only With Weapons off), closed and then lifted over
   the push's let-go height inside the round trip: the replay let go. With the body back on the floor that moved
   nothing (corrections 0.000 to 0.033 units); with the stick held back his view walked off and snapped back, 13.617
   units (`mp_test.py predictclimb --part pushgrip`, 150 ms each way). The flip is in each move now
   (`pmove::HangGrip::closes`): 0.000, 18/0.
8. **Rig Studio loses pose data for high entity numbers.** `vr_meleetell.cpp:72,249–263` rejects
   indices 256 and above. Record the selected subject directly and test a crowded map.
   *Verdict (revtest): TRUE, fixed: the studio's subject is watched by itself, whatever its number.*

## Performance candidates

9. **Collision scales with all carved boxes.** `vr_hull.cpp:2477` scans up to 4,096 boxes. Try the
   existing spatial index in `vr_geomod.cpp:1279` with conservative bounds. Compare boundary hits,
   saved games and PC/Quest timings against the scan.
   *Verdict (revmp): TRUE, fixed.* The boxes are asked by blocks of 16 near ones: 2,000 ns to 230 at 4,096 boxes, 470 to
   90 at 1,000, 43 to 37 at 45 (as in his saves). Not the spatial index: it is the main thread's, the lights' bake asks
   from the pool. Not timed on the Quest.
10. **Quest uploads unused draw entries.** `iw/r_world_arrays.c:307` uploads the group tail reserved
    in `r_brush.c:1022`. At 1,024 slots and eight commands per slot that is 64 KiB per flush.
    Bound uploads by the highest referenced vertex command and verify both eyes and portal views on Quest.
    *Verdict (revquest): TRUE, fixed. Quest 3, 4 launches a scene, next -> patch: uploads 397 -> 1.7 KB a frame on e1m1,
    395 -> 0.7 on vrstart, 790 -> 66 on a heavily carved e1m1; the world's CPU time 0.04-0.07 ms a frame less in every
    launch (all of the render thread's work 0.08-0.11 less on average). The GPU's time and the frame rate do not change.
    Both eyes, a portal's view, carved walls and a half-open door: no difference beyond the picture's own noise.*
11. **Repeated melee pose evaluation.** `vr_meleetell.cpp:150–187,532` samples a curve 48 times
    per timing calculation. Profile a crowd, then cache the peak by pose revision if material.
    Invalidate on editing the keys, chamber or reach.
    *Verdict (revtest): PARTLY: it is sampled again and again, but 16 swordsmen cost 3 us a frame (7 at most): left.*
12. **Carved audio rebuilds allocate repeatedly.** `vr_audiocarve.cpp:343,440–640` replaces request
    buffers and concatenates all detached meshes. Measure allocations and worker time across a sustained
    sweep. Reuse scratch capacity only after the previous build completes and cap retention on map changes.
    *Verdict (revmp): PARTLY, left alone.* It allocates as said, but keeping the buffers gained nothing on the main
    thread (0.18 ms either way) and 0.7 ms of a 28 ms build on the pool, under that build's own noise.

## Test gaps

13. **Flood suite fails on both builds.** `geomodwater_test.sh` scored 13/14. Check the e1m1 swim
    placement before diagnosing swimming, then isolate the stale slime shore separately
    (`vr_geomodwater_test.cpp:707–742,920`).
    *Verdict (revtest): TRUE, both faults in the test, not in the game; fixed, 14/0.*
14. **Matching hashes can describe incomplete scenarios.** The PC runs agreed on all four dumps.
    Both failed two relight assertions, vrstart wall discovery and the sweep. The archived Quest log
    reports 12 walls against a 34-wall assertion and 16 of 20 spheres. Use a map-specific fixture,
    require the intended sweep count and report scenario success separately from hash equality.
    *Verdict (revtest): TRUE, fixed; the archived Quest log needs a new capture.*
15. **Intermittent checks need isolation.** One floor aim run measured 3.13 units against a 3-unit
    limit. Repeats passed. Co-op and entity tests each saw one shutdown timeout under load. Repeat with
    fixed seeds and log the final pose and shutdown phase before changing tolerances or timeouts.
    *Verdict (revtest): PARTLY: the aim's spread explained and measured at rest, its 3 units kept; the shutdown did not
    come again in 12 runs, and its stage is logged now.*
