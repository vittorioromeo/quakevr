# .mdl vertex dequantisation

How a .mdl's vertices are steadied at load, and why: the format rounds every vertex to a byte an axis in each frame, so
models rippled and wobbled. A current guide for who works on the alias models. Code: `Quake/vr/vr_mdldequant.cpp` (its
header comment is the design) and, for the rigged monsters, `vr_animsmooth.cpp`.

- The steadied vertices are always on (the switch `vr_mdl_dequant` and its row Steady Model Vertices retired on
  2026-11-02). `vr_mdl_dequant_check [model ...]` (Advanced Settings > Debug > Reports > Steady Vertices Check) prints
  the numbers below; one model: its runs too. The results are kept on disk ([CACHES.md](CACHES.md), `dequant`).
- The author's first look (2026-10-15): "Much better!", but an itch at the loop point (grunt, knight idle) and some
  pulsating left. The game code's loops and the normals (below) answer both.
- Not confirmed in the headset in writing: that the loop point's itch and the shading's flicker are gone, and that
  Rebuild From Skeleton on against off gives less wobble and the same shape (an idle grunt and knight).
- The first version's numbers and the proof that the switch at 0 drew the old look:
  [archive/MDL_DEQUANT_LOG.md](archive/MDL_DEQUANT_LOG.md).

## How

- Per vertex and axis, along each animation run, the path with the least squared second differences that stays within
  +/- half a byte step of every stored value (projected accelerated gradient, FISTA with adaptive restart; stops when no
  value moves 0.001 step). Still vertices are skipped.
- Some models have no usable frame names. Misc/quakevr/game_frames.py derives their candidate
  animation loops from the game's frame tables. Each function naming a model and a loop counts once.
  A candidate needs more than half the votes of that loop's most frequently named model and
  at least three consecutive frames in cyclic order. The loader checks the actual single poses
  and frame names, then accepts non-overlapping matches in descending vote order. This works
  before starting a server, on remote clients, and on dedicated servers.
- Other runs: a frame group is a loop; single frames run on while their names' stems (name less trailing digits) match
  and their poses follow; split where a step between two frames is over 3x the median of the four steps round it. A run
  whose last pose is within 1.5x its median step of its first loops.
- Storage: 3 snorm8 per pose and vertex (1/254 step) and the normal, in the model's data (`aliashdr_t::dequant`,
  computed on the first VBO upload: `dequantready`) and in the VBO after the poses. The shader adds them (SSBO 11,
  `PoseFrac`).
- Normals: a pose's normal is one of 162 table directions (14.5 degrees apart at the closest, up to 10.7 from the true
  one), so a near-still vertex flips between neighbours from frame to frame and its shading flickers: the pulsating.
  Along the same runs, each component takes the smoothest path within 0.1 of the stored direction's (the same solver,
  tolerance 1e-3), made unit again: at most 10.2 degrees from the stored one. Kept after the offsets (`dequant`:
  offsets, then normals packed as the VBO holds them) and written into the VBO's poses instead of the table's
  (gl_mesh.c).
- CPU readers: anchors (`vr_anchor.cpp`, your weapons' flashes/mounts/shells on vertices) follow the drawn positions
  (`mdldequant::poseVertex`; their vertex binding stays on the stored rest pose). Rig fits (r_lerpmodels 3 adds its
  swings to the dequantised poses on the GPU), hit zones, collisions, AO bakes keep the stored bytes: half a step is far
  inside their tolerances.
- Per-frame cost: none on the CPU; on the GPU one more uint read per pose read and one extra SSBO bind per alias batch.

## Numbers 2: loop seams and normals (e1m1, `vr_mdl_dequant_check`)

Second differences (steps, rms) on the game code's loops' near-still axes (3 steps or less over the loop), at the seam
(the last pose and the first, played after it) and inside: the stored bytes, the runs found without the game code's
loops (the first version) and now. Normals' turn: degrees rms from pose to pose on near-still vertices, stored -> now.

| model | runs/loops (the game code's) | loop seam: stored, before -> now | loop inside: stored, before -> now | near-still wobble | normals' turn (deg) |
|---|---|---|---|---|---|
| soldier | 9/4 (3) | 1.095, 1.871 -> 0.399 | 0.879, 0.681 -> 0.270 | 1.165 -> 0.495 | 2.09 -> 0.68 |
| knight | 7/3 (3) | 0.907, 1.246 -> 0.370 | 0.855, 0.405 -> 0.212 | 0.863 -> 0.254 | 7.47 -> 2.16 |
| ogre | 19/10 (3) | 1.394, 0.850 -> 0.498 | 1.151, 0.406 -> 0.416 | 1.668 -> 0.789 | 11.11 -> 4.67 |
| shambler | 5/3 (3) | 1.368, 1.680 -> 0.489 | 0.808, 0.399 -> 0.253 | 0.902 -> 0.295 | 7.34 -> 6.49 |
| player | 11/2 (1) | 1.168, 1.546 -> 0.189 | 0.924, 0.841 -> 0.157 | 1.778 -> 0.885 | 4.85 -> 1.07 |
| dog | 7/4 (3) | 1.032, 1.790 -> 0.315 | 0.839, 0.619 -> 0.242 | 0.981 -> 0.353 | 2.74 -> 0.80 |
| demon | 9/5 (4) | 1.657, 1.312 -> 0.731 | 1.275, 0.518 -> 0.540 | 1.534 -> 0.713 | 9.80 -> 4.39 |
| zombie | 13/9 (4) | 1.340, 0.570 -> 0.570 | 1.100, 0.424 -> 0.424 | 1.068 -> 0.408 | 6.09 -> 1.81 |

The idle loops the author named (`vr_mdl_dequant_check progs/knight.mdl`: each loop's own line):

| loop | seam: stored, before -> now (max) | inside: stored, before -> now (max) |
|---|---|---|
| knight stand (poses 0..8) | 0.632, 1.256 -> **0.222** (3.67 -> 1.00) | 0.794, 0.440 -> 0.173 (max 1.00) |
| soldier stand (poses 0..7) | 0.896, 1.848 -> **0.225** (4.67 -> 1.00) | 0.736, 0.685 -> 0.127 (max 0.81) |

The seam is now as smooth as the inside (its largest kink equals the inside's largest); its rms stays a little above
the inside's because the idle's turnaround is at its first frame. Where an artist's loop itself jumps at its seam
(knight walk: stored seam 2.18 against 0.72 inside) the half-step box leaves part of it (1.05). Zombie and ogre have
frame names: their loops were found before, as now.

What the pulsating was not (measured): a third-difference objective gives the idle loops the same second differences
(prototype: knight seam 0.240 against 0.222, inside 0.172 against 0.173); linear blending between smoothed poses departs
from a smooth curve by about d2/8 = 0.02 steps (0.007 units on the knight). The normals were (above).

Load (`--exclusive`, game start + e1m1 + the check's models): 139 models in 202 ms (was 114: the normals add about as
many solves as the positions, 27 sweeps each); the game code's loops 3-5 ms. Memory: 8 bytes per pose and vertex in the
model data (7.6 MB for those 139).

## Item (2): rigged monsters rebuilt from the skeleton (vr_anim_smooth_rebuild)

The author's words after the loops fix: "there still is a bit of wobble. Ideally this should be implemented in an
efficient way and be toggleable." `vr_anim_smooth_rebuild` (default 1; Advanced Settings > Graphics > Models and
Effects > Rebuild From Skeleton; Debug > Tunables: Rebuild Fit Limit, `vr_anim_smooth_rebuild_error` 0.5 units). Code:
`vr_animsmooth.cpp` (its header, "C").

- Every frame, with any Model Animation, at the poses too: a rigged monster's vertex is its bone's motion applied to
  one fixed place on the bone, so nothing of the per-frame rounding is left; only the fit error.
- Per model, once (rigData): the stored bone fits follow the rounding (a fit's turn noise times the limb's length), and
  rebuilding on them was worse than the dequantised poses (grunt: vertex most 0.093 against 0.059). So each bone is
  refitted to every pose as drawn (dequantised), two rounds of: places (each vertex's mean, over the poses its bone
  fits, of its place taken back by the fit), then fits (Gauss-Newton on the turn, vertices weighted by their share). A
  vertex's share is 1 within 0.5 units rms of its places, 0 at twice that (it keeps the frames' place: round the
  joints); a model with under half its vertices fully rebuilt isn't rebuilt (the shambler). Normals: the mean normal on
  the bone, turned. Made again when the error cvar changes or the model's offsets become ready.
- Per instance: the refitted keys along the spline (r_lerpmodels 3) or turned linearly (Quake's blend; Stepped), 9 rows
  a bone, memoised as before; a bone fitted badly in a pose fades out towards it across the lerps (no pop).
- The shader (RigRebuild) mixes the spline's/blend's place (with B's swing) and the bone's by both shares.
- Loop seams: the poses' own, dequantised and smoothed round the loop (above); the refitted keys come from them.

Numbers (`vr_anim_smooth_trace`, idle grunt and knight, second difference
of each drawn vertex, units): at the poses' rate (10 Hz) the worst vertex's p95 0.456 -> 0.314 (grunt; 0.272 with
Smooth), 1.071 -> 0.865 (knight); at 90 Hz the grunt's worst vertex 0.059 -> 0.032 (Quake's blend), 0.034 -> 0.020
(Smooth). The vertices' mean is the motion itself and doesn't change. CPU, 60 idle grunts: +0.07 ms a frame (about
1.1 us a monster); GPU: 9 rows a bone uploaded instead of 3.
