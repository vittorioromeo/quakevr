# Review of next through a915577ef7

`121fcfa4bea6856b00ca71cd6228e8c2dca37f4d..a915577ef710ac746e0a62273527b7afa7edb399` · 216 commits. Scope covered first-party changes and integration of bundled dependencies. Third-party internals did not receive a line-by-line audit.

## Armor above the player

Forced the model table to trim on e1m1 → e1m2. Before the fix the body retained its IK pose and the armor mesh survived, but all 33 attachment slots disappeared. Without bone mappings, the mesh used identity transforms. This explains why a longer session could fail while a fresh start worked. We reproduced the missing transforms in mock VR and flatscreen. The original session's exact trigger and visual offset are unknown.

`7003cfe478` keeps owned shell data across partial trims and invalidates derived meshes on explicit reload. `plates_trim_test.sh` forces eviction, checks plate and joint transforms, then reloads hand models. Both modes passed 5/5. Cross-campaign model and image checks passed 9/9 across three builds. Split seats retained independent matrices.

## Other fixes and checks

- `4387900870` checks tree proximity across local seats, refreshes flame exposure after carving within the existing budget, and reduces copying, allocations and panel scans.
- `c228641fd5` exposes five missing multiplayer scenarios, waits for the remote gun draw and avoids teleporting a held throw-test rock through a wall.
- `6b71f66bae` corrects Windows runtime guidance after checking binary imports.

Windows Release, dedicated server, Android native libraries and installer built. Targeted checks passed for architecture boundaries, throws, slides, climbing, force grabs, water, trees, lightning, wind, split UI, lightmaps, multiplayer replication and installer runtime detection. Tests used mock VR and local network processes. Physical headset performance and internet play remain unmeasured.

## Follow-ups

1. **Split views with disjoint visibility.** The bough simulation now wakes near either player. Body collection in `growth::visitBodies` still depends on the first view. Test a moving prop visible only to seat two. If missed, collect visible bodies across views and deduplicate by entity before stepping once.
2. **First impact on dense trees.** `vr_treeboughs.cpp` builds cell masks lazily. Measure the first explosion in a dense grove on Quest. Spread preparation over frames only if this causes a spike.
3. **First screen break.** `vr_shootlights_client.cpp` still generates image buffers and uploads a texture during drawing. Capture the first simultaneous breaks on low-end GPUs before deciding whether to reuse scratch buffers or precompute images.
4. **SteamVR startup input policy, after the pinned range.** Inspected the startup changes through `00c146c695` separately. `waitForSteamVr` consumes all key and controller down events while waiting, leaving release events queued. Decide whether unrelated presses should be discarded to avoid replay during play. I recommend discarding both halves consistently and testing held buttons across cancellation. This later merge was outside the tested build.
