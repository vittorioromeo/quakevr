# Multiplayer invariants and regression coverage

Build the client and server from the same revision. The wire version is `QVR_NET_VERSION` in
[vr_api_core.h](../../Quake/vr/vr_api_core.h). Changes to input, acknowledgements, held pose groups
and skewer attachments require both peers to update. Protocol **84** sends the leg hulls and teammate
appearance reliably. **Protocol 85** adds lossless field deltas for bots and ragdolls.
**Protocol 86** identifies lightning arcs and grouped impacts. The client effect flag in the map
header enables local recurring emitters. Older recordings still contain the individual messages.
**Protocol 87** uses spare values in the five-byte shot message for muzzle smoke. Original hand
codes still play earlier recordings without adding smoke twice. Loose props and non-player guns
keep explicit particle events when there is no corresponding player hand.
Older position records are still readable in demos. Use matching live peers.

| Record | Delivery | Check |
| --- | --- | --- |
| Tracked leg geometry | The client publishes the three hulls when the model or scale changes. Loopback seats publish directly. Both move formats reference the revision. The server keeps the previous revision for moves in flight and skips contact until a matching fit arrives. | `legfit`, `footpress_test.py` |
| Marker appearance | The reliable colour table includes each control scheme. A position update carries only the slot and coordinates. | `schemes`, `vr_playercolour_test` |
| Mixed campaigns | Four flat seats or a headset and desk seat share a listen server with a remote headset and a flat client. Exercises death, reconnect, level changes and level-start autosaves. | `split_campaign`, `mixed_campaign` |

The `stealth_lamps` scenario holds two flashlights on one monster, disconnects the guest, and
reconnects in the same slot. It checks the original observation time so expiry cannot mask a stale
beam. The host keeps their evidence and the new occupant inherits no suspicion.

Run `mp_restraints` for two VR players restraining the same enemy, crossing arms, trading control and disconnecting under 40 ms of simulated delay each way with 9 ms of jitter. The server must see all three hands, preserve the original escape clock and make one recovery decision when the final grip opens. `mp_restraints_timed` checks both players lose their holds on a timed escape with the shove animation disabled.

The suite also runs `ragsync`, `foehold`, `foeshove` and `limbrip`. The last case checks that a guest
can tear off and turn a jointed arm. It waits for the server's elbow to settle over three intervals
before comparing the bend drawn on each client. The original 0.7 unit tolerance still applies.

The numbers below follow the multiplayer review. A scenario in the last column exercises the relevant
code. A check labelled **manual** still needs a focused gameplay test. Passing the harness does not
establish identical behaviour on a physical headset.

| # | Invariant | Check |
| --- | --- | --- |
| 1 | Pending loopback joins reserve server capacity. Excess joins leave cleanly. | `split_lifecycle` |
| 2 | A seat can rejoin only after its old server socket retires. | `split_lifecycle` |
| 3 | Snapshot pacing and rate credit use elapsed real time through a pause. | `split_network` |
| 4 | The primary seat owns capture. Extra seats cannot retransmit its microphone. | `split_network`, manual playback |
| 5 | The first owner death pose has priority over optional records even under a low rate limit. | `death_budget` |
| 6 | `vr_net_snapshots 0` sends unbased snapshots. Toggling deltas preserves the interpolation stream. | `split_network` |
| 7 | Entity tables, classification lists and scores survive a same-world reconnect. Clearing the world invalidates them. | `split_lifecycle` counts hunk tables |
| 8 | The 15-byte player name retains the secondary seat suffix across rejoin. | `split_lifecycle` |
| 9 | After sending B against acknowledged A, a return to A is a new sample. A deferred correction remains pending until transmission and acknowledgement. | `vr_netsnap_selftest` inside `split_lifecycle` |
| 10 | Composed portal turns travel with the reliable view correction. | `portal_turn`, manual loss during two crossings |
| 11 | A supporting mover precedes other candidates, ranked by distance to their bounds. | Manual crowded moving lift |
| 12 | Charge the final unreliable packet including late events, markers and transport header. Rotate partial marker lists. | `bandwidth`, manual crowded marker burst |
| 13 | Flat gameplay reads its own seat's key destination. | Manual menu while another player holds a throw |
| 14 | Unplugging or reassigning a pad emits neutral inputs before closing it. | `split_lifecycle` with mock pads, manual physical unplug |
| 15 | A shared effect can skip a repeat only for the same service and matching bytes. | `split_render` |
| 16 | Joining a remote server releases the other local views. It connects only the primary player. | `split_transition` |
| 17 | Active slots missing from a loaded co-op save get new-player spawn parameters. | `campaign`, `campaign_listen` |
| 18 | Host and guest self-hit checks use the same capsule sizes. The server reconstructs a guest's pose. | `selfshot_listen`, `selfshot_hand`, `selfshot_hand_listen` |
| 19 | A remote flat player's embedded grip uses signed reach from the reconstructed shoulder. | `blades` with a moving crate and limited pull |
| 20 | Discrete held-weapon changes bypass the calibration timer. Reliable updates replace complete groups. | `wpnsync_flat`, manual attachment latency |
| 21 | A remote grip on a skewered object follows its blade-relative transform and grip point. | `blades` with a second player watching |
| 22 | A dropped shotgun's open state follows the world weapon. | Manual opposing reload preferences |
| 23 | The client reports arm strokes in movement input. The server rejects inapplicable states. | `arm_strokes` for authoritative classification, manual monster reactions |
| 24 | Dedicated hosting and player capacity are separate. Procedural crate settings apply in multiplayer. | `single_slot`, manual procedural map |
| 25 | Same-map rejoin restores current inventory. A player absent during changelevel receives the campaign minimums. | `split_lifecycle`, `rejoin`, `rejoin_keep` |

## Running the checks

Run from the repository root with a built executable and the local Quake installation. Substitute the
paths for your build. The harness uses separate processes, a loopback proxy and the mock VR backend.
The split renderer enables game audio at zero volume. Run the tests sequentially because pipeline
compilation and simultaneous game launches can distort timing measurements.

```powershell
$engine = 'build/win-review/ironwail.exe'
$base = 'C:\Program Files (x86)\Steam\steamapps\common\Quake'
foreach ($scenario in 'split_lifecycle','split_render','split_transition','split_network','death_budget',
                       'selfshot_listen','selfshot_hand','selfshot_hand_listen','arm_strokes','blades','legfit','stealth_lamps',
                       'campaign','campaign_listen','split_campaign','mixed_campaign','single_slot','schemes','rejoin','rejoin_keep','moves','loss','portal_turn','bandwidth','prefs','wpnsync_flat') {
    python Misc/quakevr/mp/mp_test.py $scenario --exe $engine --base $base --out scratch/mp-regressions
    if ($LASTEXITCODE) { throw "Failed $scenario" }
}
```

## Performance boundaries

* Each seat owns its collision solve. Changing views leaves the capsules and contacts in place.
  The legacy cvar bridge visits the seat's overrides. Focus loss switches only to seats with held keys.
* Prediction reuses decoded inputs. The server caches world weapon clip sizes for one entity pass.
  Snapshot encoding tracks the last actual change per recipient during its ordered merge.
* Client histories allocate in pages. The shared socket has 512 small packet slots of 1,536 bytes
  each and caches at most eight free large nodes. Larger bursts can allocate. Use `net_stats` to
  check the peak. The reliable backlog advances its read offset and compacts occasionally.
* A sparse mask skips unchanged input groups. A full remote input has 481 integer values, down from 696.
  Acknowledgements use variable-length integers. A held hand sends all 11 groups on initialization
  and only changed groups thereafter.
* The send rate is a soft budget. Mandatory records, reliable signon and bursts can exceed it.
  The server can hold a remote snapshot until the connection has half a tick of credit. At 72 Hz
  it resumes within three ticks even under sustained pressure. It keeps one-shot events and muzzle
  flashes for the next packet.
* Clients derive recurring pickup sparkles from visible items. Each object has one clock for all
  local views, keyed by its entity number and server time. The drop effect uses the player's
  `vr_weapondrop_particles` setting independently of loot beams. Map weapons also sparkle every
  quarter second. A holster burst remains a one-shot event. Each particle event initializes its
  own random stream, so losing a previous event cannot shift the next burst. Visibility, particle
  budgets and local graphics settings still affect what each viewer sees.
  `pickupfx` checks a flat client and a late mock headset through 65 ± 25 ms delay and 3% loss.
  `vr_lootbeams_report` includes the sparkles generated since map load in test builds.
  `vr_particle_jobs_test` compares particle digests across independent bursts and verifies the local
  random stream is unchanged.
* `particle_events_test.py` checks both ends of a Mjolnir arc, the three sparks and strikes of a
  grounded Rogue bolt, two Thunderbolts, and water discharge on a flat screen and in mock VR.
  A damage pulse still sends its own contact position when it can differ from the drawn beam.
  A Rogue shot sends one launch event. Each client samples the moving model at 72 Hz using its
  speed and snapshot time. `plasmafx` checks both trails with 70 ± 25 ms delay and 7% loss for
  the second observer. A missing launch or final update can shorten a trail.
* `smokefx` compares nailgun shot seeds and barrels between a flatscreen shooter and a mock
  headset with 70 ± 25 ms delay and 3% loss. A shot specifies the nailgun firing frame because the
  observer can still be drawing a previous pose. Local muzzle positions follow each view's model.
  `particle_events_test.py` checks both double-barrel puffs, launcher counts and dual wielding,
  including the legacy particle renderer and disabled extra gun effects.
* `weak_link` adds 75 ± 25 ms in each direction and drops 2% of packets. After join it duplicates
  every fifth delivered packet with an extra 35 ms delay. Six armed grunts fight while the guest
  sends 16 presses at 6,000 B/s. The check measures outgoing datagrams before loss and duplication,
  verifies that enemy poses and acknowledgements still arrive, and counts each press on the server
  including after recovery to 80,000 B/s. Three consecutive runs measured 5,986, 5,990 and
  5,996 B/s before loss. The proxy also reports total traffic including reliable messages.
* The snapshot key selects the field layout. The common bot pose shares head and body yaw
  changes and predicts the weapon transform from its hand. Ragdolls send integer component changes
  in their packed rotations, using the full rotation when the omitted axis changes. The server
  verifies each candidate against the entire original record before choosing the shortest encoding.
  Replaying 28,020 snapshots from three minutes on DM3 with 14 bots and two mock clients reduced
  eligible avatar payloads from 3,119,696 to 1,765,343 bytes (43%) and ragdoll payloads from
  883,933 to 644,502 bytes (27%). These figures include fallback records and exclude packet
  headers. Pose frequency and precision are unchanged.
  Run `vr_netsnap_selftest` to exercise each weapon mask, a changed tail, wide child coordinates,
  held limbs, quaternion axis changes and the normal message fallback.
* Bot equipment uses the recipient's skeleton for placement. Empty holsters omit fist models and
  occupied bot slots have a constant body-relative transform. `soak --soak-minutes 15 --soak-change 5,10`
  reports downlink bytes by category and samples live and committed memory on each process. Compare
  the negative minutes in `soak_live*.txt` immediately after reload with the previous minute.
  Measure frame times on target hardware with multiple views and active bodies before drawing
  conclusions about VR latency.

## Windows memory across map changes

The Windows mimalloc build commits pages on demand. Set `MIMALLOC_PAGE_COMMIT_ON_DEMAND=0`
before launching for an eager-commit comparison. Check the effective setting with `vr_heap stats`.
Large, sparsely occupied size classes retained committed memory across map changes even after
the old map's objects had been released.

Two 45-minute runs of the same executable used `soak --soak-minutes 45 --soak-change 5,10,15,20,25,30,35,40`.
These are committed heap sizes in MB after collection, from minute 2 to minute 45.

| Policy | Server | Client A | Client B |
|---|---:|---:|---:|
| Eager | 497.5 → 492.0 | 550.8 → 608.0 | 548.3 → 611.8 |
| On demand | 398.1 → 393.3 | 380.0 → 409.0 | 387.3 → 415.2 |

Both clients exceeded the 48 MB growth limit with eager commitment. The on-demand run passed
all memory and pace checks and missed the initial combat check by one frag (4 in 10 seconds).
The fights vary between runs. Live bytes and committed bytes can move independently.

Four paired unpaced AI runs per map and setting measured frame p99 of 27.85 → 28.33 ms
on `ad_tears` and 2.88 → 3.14 ms on `e4m7`. Mean frame times were 11.30 → 11.30 ms and
1.30 → 1.32 ms respectively. The change trades some page commitment work for less memory.

## Listen-server performance

Use a private installation with registered id1 data, both mission packs and quakevr.
The development build supplies the mock controls, score reports and profiler.
Run one command at a time on an otherwise idle machine. For example, from PowerShell

```powershell
$base = 'C:/qvr-tests/private'
$exe = 'build/win-release/ironwail.exe'
python Misc/quakevr/mp/crowd_bench.py --exe $exe --base $base --out scratch/crowd --hz 90
python Misc/quakevr/mp/crowd_bench.py --exe $exe --base $base --out scratch/crowd --hz 120
python Misc/quakevr/mp/crowd_bench.py --exe $exe --base $base --out scratch/crowd-profiles --cases 16x1 8x4 --profile
```

Each case starts a listen server on dm3 and waits for the scoreboard to fill.
One local player uses a paced 1024-pixel mock headset, two use a headset and a desktop,
and four use a 960 × 540 window split four ways. If there are slots beyond the local
players, one runs a separate flat client through a loopback proxy. FrikBots take the rest.
The benchmark waits four seconds after joining, then records fifteen seconds.
Bot paths, frags, pickups and the number of bodies vary with timing. A one-player run
measures idle cost. Reversing the run order helps distinguish a change from machine load.

`crowd_<hz>.json` records all completed cases. Each directory also contains `bench.json`,
game logs, socket traffic by category and timing. `--profile` adds a five-second CPU
sample and a separate allocation trace after the measured window. Keep matching debug
symbols beside the executable for the allocation report.

The frame interval includes pacing, and the server runs inside CPU busy time.
GPU 3D is the renderer's timestamp interval. It excludes the headset compositor.
The heap count covers main-thread requests. No mock measurement establishes headset
timing, sustained thermals or WAN performance.

### Windows sample on 29 December

The first matrix used a Core i9-13900K and a GeForce RTX 4090, before the idle pouch
change. Cells show p95 / p99 / maximum over the sampled frames. Time is in milliseconds,
allocations are requests per frame, and the final column is average bytes per second
received by the one remote guest. Player count includes local seats.

| Hz | Players | Seats | Frame interval | CPU busy | Server | GPU 3D | Allocations | Guest B/s |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 90 | 1 | 1 | 11.62/11.88/14.14 | 1.62/2.06/3.35 | 0.39/0.42/0.52 | 0.38/0.39/0.40 | 0/0/7 | — |
| 90 | 4 | 1 | 11.92/12.22/14.97 | 2.44/2.85/5.16 | 0.82/1.06/3.01 | 0.41/0.42/0.44 | 12/59/426 | 9945 |
| 90 | 8 | 1 | 12.29/12.57/14.38 | 3.71/3.97/5.78 | 1.18/1.31/3.42 | 0.52/0.53/0.57 | 14/88/220 | 16396 |
| 90 | 16 | 1 | 13.45/14.00/36.65 | 6.63/7.26/30.94 | 2.31/2.71/27.42 | 0.78/0.83/0.86 | 22/112/640 | 26948 |
| 90 | 8 | 2 | 12.44/12.74/14.08 | 4.63/5.04/6.42 | 1.15/1.34/2.51 | 0.98/1.09/1.15 | 10/37/96 | 7345 |
| 90 | 8 | 4 | 15.69/17.43/21.07 | 15.54/17.22/21.03 | 2.13/2.89/3.91 | 0.84/0.86/1.07 | 8/25/107 | 13489 |
| 120 | 1 | 1 | 8.85/9.06/10.78 | 1.57/1.81/3.38 | 0.37/0.42/0.64 | 0.38/0.38/0.40 | 0/0/7 | — |
| 120 | 4 | 1 | 9.19/9.50/10.40 | 2.21/2.45/3.30 | 0.70/0.75/0.91 | 0.40/0.41/0.42 | 2/7/174 | 6964 |
| 120 | 8 | 1 | 9.67/10.05/12.81 | 3.73/4.09/6.59 | 1.18/1.38/3.30 | 0.57/0.72/0.85 | 10/67/230 | 13491 |
| 120 | 16 | 1 | 10.62/11.08/13.12 | 5.38/5.84/7.56 | 2.22/2.55/4.73 | 0.58/0.59/0.67 | 12/25/166 | 23212 |
| 120 | 8 | 2 | 9.76/10.10/12.36 | 4.61/4.90/6.80 | 1.08/1.19/3.42 | 0.98/1.05/1.26 | 10/48/581 | 7881 |
| 120 | 8 | 4 | 13.92/15.45/20.31 | 13.87/15.32/20.27 | 2.03/2.46/3.46 | 0.82/0.84/1.05 | 6/20/136 | 11197 |

The 16-player 90 Hz run had a 27.42 ms server spike. Keep the maxima when comparing runs.
Four flat views exceeded the 11.11 ms budget at 90 Hz. A separate profile put about 5 ms
of CPU time in view preparation. One contributor was idle ammunition. After 18 seconds,
a stationary player's springs retained 233 components smaller than 1e-36, slowing both
integration and collision handling. With per-axis settling and a single transform for
drawing the rounds, the equipment scope for each additional seat fell from 0.35 ms to
0.04 ms in a repeat of the same case. This scope accounts for only part of the frame.
