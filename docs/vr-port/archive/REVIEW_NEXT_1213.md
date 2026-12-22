# Review of next through ed5882971d

The range starts after the last review's cutoff, 7a8bd41912, and includes the changes merged while that review shipped. It covers 556 commits and 840 files. This was a targeted source review with automated checks. The findings below need confirmation or a design decision. File locations refer to the reviewed head under Quake/.

## Follow-up results

1. **Sound loops.** The new pressure test filled the reliable buffer during a replacement and a free. Both now retain the owed stop. The next frame retries it unless a newer successful write has already replaced it. The test checks cancellation on entity reuse.
2. **Remote drills.** Each seat can supply the remote hand pose. The first valid drill per player and hand wins for that frame. Shared effects finish after the last seat. The combined two-seat plus remote visibility case still needs a dedicated run.
3. **Skylights.** Runtime brushes now rebake inside vacated bounds as well as current bounds, both immediately and after the world lighting finishes. The previous radius is included whenever the new sphere fails to contain it.
4. **Grabs.** Four slots could evict active hands. Motion history now belongs to each live grab. Only two arm timestamps remain on the body for the release grace period. A synchronized six-hand session remains untested.
5. **Carving.** Rebuilds now reuse map-local vectors and label the sorted columns in place. This removes the full column copy and repeated scratch allocation after capacity stabilizes. No measured p99 improvement is claimed.
6. **Jobs.** Worker threads release their diagnostic slots on exit. The restart test now verifies the running job's source site. The limit remains 64 simultaneous diagnostic sites.
7. **Edge cases.** Compile-time tests cover missing ground, a solid probe, the slope cutoff, and short, expired and backwards time gaps. Server and effects share the contact rule. A full map fixture and a hidden-bit replay remain open.

## Original findings in priority order

1. **Remote sound loops may survive a full reliable buffer.** In sv_main.c around lines 438 and 456, tracking changes before the sound write can fail. In vr/vr_server.cpp around line 903, silence can skip a stop and still clear its mask. The ordinary load test passed. Fill the reliable buffer, release or free the source, then reuse the entity. Commit state only on successful writes and retry missed stops before reuse so a delayed stop cannot silence a new sound.

2. **Player two may miss remote drill effects.** vr/vr_drill.cpp around line 638 gives the first seat responsibility for shared effects. The avatar lookup in vr/vr_mpavatar.cpp around line 3051 sees only the current seat. Test a remote player visible to just one seat in each order, then to both. Emit once per frame per player and hand from the first seat that sees the player, following vr/vr_drillsound.cpp around line 349.

3. **Moving or shrinking a skylight may leave a brush lit.** vr/vr_worldrelight.cpp around lines 329 and 735 handles vacated bounds for world surfaces, while runtime brushes use the new bounds. Place a brush inside only the old radius and compare the incremental result with a full rebake. If they differ, invalidate brushes touching either bound.

4. **Five or more hands may evict active grab history.** vr/vr_ragactive.hpp around line 84 stores four histories. vr/vr_box3d_ragparts.cpp around line 618 distinguishes each hand. Test three players grabbing the same body with both hands and log replacements in vr/vr_box3d_knockdown.cpp around line 1646. Keep one history per accepted grab or enforce a documented limit at grab time.

5. **Skylight rebuilds allocate during repeated carving.** vr/vr_skyholes.cpp around lines 143 and 243 creates temporary vectors and copies known columns when holes are rebuilt. Unchanged frames can skip this work. Measure allocation counts and p99 frame time on a long continuous cut. If material, reuse map-owned scratch buffers and preserve the current traversal order.

6. **Job diagnostics lose detail after repeated restarts.** vr/vr_jobs.cpp around lines 62 and 647 assigns 64 diagnostic slots across thread lifetimes. Pool safety now uses an independent pending count, but later workers can disappear from the busy-site listing. Recycle slots on thread exit and test more than 64 cumulative workers with the audio lane still running.

7. **Two fixes need dedicated regression fixtures.** Add a blocked co-op start beside a steep slope and a drop beyond the 256-unit probe in game/vr_spawnplace.cpp. For vr/vr_drillfx.cpp, hide the bit briefly and compare effect timing against the server on return. Existing spawn and hold tests passed without isolating these cases.

## Verification

See [ROUND28](../ROUND28.md) under rev1213 for the fixes and test results. Coverage included mock VR, desktop, local split-screen and loopback multiplayer. Physical headset behavior, two-machine play, and frame-time impact remain unverified.
