# Multiplayer invariants and regression coverage

Build the client and server from the same revision. The wire version is `QVR_NET_VERSION` in
[vr_api_core.h](../../Quake/vr/vr_api_core.h). Changes to input, acknowledgements, held pose groups
and skewer attachments require both peers to update. Protocol **84** sends the leg hulls and teammate
appearance reliably. Older position records are still readable in demos. Use matching live peers.

| Record | Delivery | Check |
| --- | --- | --- |
| Tracked leg geometry | The client publishes the three hulls when the model or scale changes. Loopback seats publish directly. Both move formats reference the revision. The server keeps the previous revision for moves in flight and skips contact until a matching fit arrives. | `legfit`, `footpress_test.py` |
| Marker appearance | The reliable colour table includes each control scheme. A position update carries only the slot and coordinates. | `schemes`, `vr_playercolour_test` |
| Mixed campaigns | Four flat seats or a headset and desk seat share a listen server with a remote headset and a flat client. Exercises death, reconnect, level changes and level-start autosaves. | `split_campaign`, `mixed_campaign` |

The `stealth_lamps` scenario holds two flashlights on one monster, disconnects the guest, and
reconnects in the same slot. It checks the original observation time so expiry cannot mask a stale
beam. The host keeps their evidence and the new occupant inherits no suspicion.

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
  flashes for the next packet. Below two ticks of credit, the visibility filter omits individual
  ambient pickup sparkles. Pickup bursts and combat effects retain their usual priority.
* `weak_link` adds 75 ± 25 ms in each direction and drops 2% of packets. After join it duplicates
  every fifth delivered packet with an extra 35 ms delay. Six armed grunts fight while the guest
  sends 16 presses at 6,000 B/s. The check measures outgoing datagrams before loss and duplication,
  verifies that enemy poses and acknowledgements still arrive, and counts each press on the server
  including after recovery to 80,000 B/s. Three consecutive runs measured 5,986, 5,990 and
  5,996 B/s before loss. The proxy also reports total traffic including reliable messages.
* Bot equipment uses the recipient's skeleton for placement. Empty holsters omit fist models and
  occupied bot slots have a constant body-relative transform. `soak --soak-minutes 15 --soak-change 5,10`
  reports downlink bytes by category and samples live and committed memory on each process. Compare
  the negative minutes in `soak_live*.txt` immediately after reload with the previous minute.
  Measure frame times on target hardware with multiple views and active bodies before drawing
  conclusions about VR latency.
