# MODEL_METADATA: the log (archived 2026-12-22)

The section Validation of the shared model metadata's document: how its introduction was checked in 2026-10.
The live document is [MODEL_METADATA.md](../MODEL_METADATA.md).


The exact task patch was built from a clean `70e369c3` source snapshot with separate intermediate files
and output. Concurrent allocator edits in the shared checkout were excluded from that snapshot and
from this task's commit. The clean executable SHA-256 is recorded in the validation artifacts.

- Release x64 build passed with warnings treated as errors.
- `modelmetadata_test.py` (removed 2026-10-09 with the perf_suite scripts it built on; git history): five fixtures, 17 sweeps, 1,002,084 metadata checks, 27,291 prop transform
  cases and 1,632 exact ordered force-grab comparisons. Fixtures cover mixed props, portals,
  hand transfers, active ragdolls, vanilla models, map transitions and explicit model reload.
- The engine's new `vr_modelmetadata_test` also checks null/unknown paths, custom prefixes,
  case sensitivity, synthetic suffixes, live type/flag changes, 512-entry cache growth and erasure,
  duplicate bone names, the first 48 packed bone slots, and per-model mask/bone invalidation.
- Fourteen stereo particle fixtures passed their existing reference/repeat-control comparisons,
  covering fire-related smoke, explosions, blood, sparks, dense particles and retro settings.
- All seven hand-transfer outcomes matched the pre-refactor executable, including their movement tolerances.
- The new metadata files pass `qvr_checks statics`. The whole-tree scan still reports the pre-existing
  `vr_decals.cpp` test command's local `serial`; it was present in the baseline.

Timings are regression samples, not a speedup claim. CPU/GPU timings varied substantially during
concurrent work; initial mixed-checkout runs were excluded from the final clean-build results.
Private configs were used throughout, with `-noconfigwrite`; this task did not install an executable
or modify the player's config or `progs.dat`.

Compact results were in `benchmarks/modelmetadata_20261005/` (removed 2026-10-06; git history). Raw build logs, configs, screenshots and
CSV captures remain under `build-cmake/modelmetadata-20261005/`.
