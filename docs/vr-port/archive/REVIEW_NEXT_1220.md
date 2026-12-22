# Review of next through 121fcfa4be

Reviewed `5abe7aaf165de0b7368f1eec3d6dc8843f17abb2..121fcfa4bea6856b00ca71cd6228e8c2dca37f4d` (98 commits, 101 files). Local corrections are in `fbdbdce0e5` and `cb67e0e92e`. The first two findings reproduced on the unmodified head using the same Windows test lane. The remaining items are risks from source review that need targeted testing or a design choice.

## Follow-ups in priority order

1. **Water can miss its 0.5 ms main-thread budget.** In `geomodwater_test.sh`, the original build peaked at 0.679 ms in the failing wet checks. The final run had a 3.619 ms outlier on carve 11 toward the rim. A single spike cannot establish a regression. All 26 volume checks matched a full rebuild. The timer in the failing test measures gather and apply in `vr_geomod_water.cpp`, separate from texture uploads. Repeat in interleaved ThinLTO runs and time the old-cell lookup loop, rise matching and brush hashing separately before moving any work off-thread.
2. **The keyboard reminder is too dense.** Both builds draw 22 rows at 7.53 menu units against a 7.75 minimum. The updated test passes 40 of 41 checks. Expand the available width in `vr_menuui.cpp` for the two-column layout and verify the corner buttons and OBS row remain clear. Keep the legibility check.
3. **Splitscreen world panels follow seat one.** `vr_main.cpp` updates world panels once. `vr_worldui.cpp` uses that view for visibility and both pointers. A panel facing only another player can be culled or stale. Test two players looking opposite ways in the hut. Use the union of active views to decide which panels to draw, and decide whether each player should be able to change shared settings.
4. **Dynamic lighting can reuse the wrong inputs.** `vr_dlightmap.cpp` builds once per host frame from one view's lights and visible brushes. Its flicker test checks count, positions and cones, so a nearby replacement light can also be deferred. Compare opposing views with separate flashlights, doors and muzzle flashes. Share the static atlas, gather visible brushes across seats and restrict deferred updates to identified flickering lights if the captures diverge.
5. **Panel textures have no overall memory budget.** Each panel in `vr_worldui.cpp` can retain six previous sizes plus its current mipmapped face. Measure peak texture memory while scrolling and switching settings on Quest. If material, evict the oldest unused sizes against a shared byte budget.
6. **Framebuffer validation can miss allocation failures.** `vr_glutil.cpp::targetComplete` trusts a previous success for the format and depth flag. A larger allocation can still fail within the advertised limit. Exercise allocation failure and resize under memory pressure. Check new targets at a safe synchronization point and preserve the previous usable image on failure.
7. **D3D12 failure handling remains incomplete.** Recorder reuse now checks its fence, but `markReady`, `flush` and `flushQueue` in `vr_d3dbridge.cpp` still assume successful signals or completed waits. Inject a failed signal and a delayed fence before changing teardown. Route failures through the GL fallback without queuing an unreachable wait or releasing in-flight resources.

## Corrections and evidence

- Restore retries recheck the destination. Both the held-file regression and backup/restore test passed.
- Relighting reuses merge storage, consumes nearest faces without shifting the remaining queue, and avoids copying each face's deltas. All 21 relighting checks passed. A separate 10,000-case ordering comparison preserved stable ties.
- Batched water uploads, skipped redundant rain passes and reused dynamic-light scratch storage. Weather passed 76 mock VR and 84 flat checks. Both flashlight probes passed and all 4096 × 1024 GPU lightmap texels matched the CPU copy.
- Panel redraw failures retry, carving invalidates cached occlusion, and map changes cancel the panel comparison safely. Panel comparisons passed 11 mock VR and 10 flat checks, hub layout 41 and 47, tutorial interaction 33 and idle 6.
- Guarded brush-model indexing, GPU timing and allocator reuse. Removed two unused presentation queries. HDR passed 5 cases, frame generation 9, forced fallback 10 and split upscaling 152.
- The hub's 113 framed faces passed. Five WAD textures matched, both lighting companions fit and regenerated presentation shaders matched. A truncated mip was rejected without changing the map. A one-byte replacement round-tripped exactly.
- Windows client, dedicated server and Android ARM64 native builds passed, along with architecture checks, multiplayer smoke, water, lights, dedicated and listen-seat matrices. The version test passed 18 checks including both connection directions with the packaged beta 12 executable.

Tests used a mock headset and local multiplayer processes. Physical headset frame times, a remote network and actual device loss remain unverified. No FPS gain is inferred from these checks.
