# SlimeVR review of local next through 0e8237dc72

Numbers follow the supplied review. Paths are relative to Quake/vr except where indicated.

## 1. Correctness

1. **Socket lifetime.** The old reset closed its socket first, so that path did not double-close it. The owning Session now forbids copying and moving. Reset replaces only tracking data. The 16 KiB receive buffer remains per session and stays out of the temporary.
2. **Sweep direction.** Confirmed. Both radial and arcing windups now retain the signed lateral component with the peak velocity. The direction bit uses that saved sign.
3. **Chest recovery.** Confirmed for a missing alignment sample and later gaps. The first valid chest pose sets its reference. Temporary loss suspends the blend without discarding calibration.
4. **Calibration.** Confirmed for contacts. vr_slimelegs.cpp now uses fitted thigh and shin lengths from the avatar solver, falling back to calibrated height and units::metresToUnits(). The classifier keeps an 86 cm reference for comparable thresholds. Changing visual scale alone must not create velocity. The hip, sole and toe offsets remain approximations.
5. **Twist.** Confirmed at the producer. vr_bodytrack.cpp already wraps the difference before weighting it. The external sample now also wraps its twist.
6. **Switches.** Confirmed. Foot Contacts works without Physical Kicks. Tracked attacks work with vr_flat_kick off. The controller and flat actions retain their original switch. Tracking, alignment and gameplay state still gate interaction.

## 2. Settings and recording

1. **Archived controls.** The 15 settings included one diagnostic switch. Debug is now session-only. The other 14 remain persistent settings for the user's hardware, calibration and play preferences.
2. **Recorder access.** The shortcut and broader page visibility were intentional. Kept the headset workflow. Developer-only visibility would hide the Body shortcut at normal detail levels.
3. **Recorder memory.** Confirmed. Motion rows now have an empty vector until a foot sample is needed. A foot take owns its sample for asynchronous writing. Other categories do not capture leg data. The selected foot category also captures the armed lead-in.

## 3. Performance

1. **Column names.** Repeated string construction was real. The stated heap allocation count was not measured and depends on string storage. Foot scalar and vector column names now use literals, including axis suffixes.
2. **Sole physics.** Contact queries now run only for debugging or when the recorder requests events for its local player. Kept the two obstruction traces. SV_Move can hit moving doors and lifts even with stationary feet. Caching solely by player position would give stale collision results.
3. **Network cost.** The raw clc_move path has two extra three-float vectors when posed. The remote QVR_CLC_MOVES path in vr_netmove_client.cpp and vr_netmove_codec.cpp quantizes these fields and writes deltas. There is no fixed 24-byte cost per online update. Kept the compatible format.
4. **Seat lookup.** Multiple calls exist. withLocalSeat samples a current view and retrieves a seat-owned part. Kept the scoped lookup to respect seat lifetimes. No profiling established a bottleneck. Removed unnecessary captures for unrelated recordings.
5. **Bone names.** The receiver now filters candidates by first character before full comparison. The 128-packet drain limit is a ceiling. No percentage speedup was measured.

## 4. Architecture

1. **Wire semantics.** Confirmed ambiguous classification. VrKick::kind distinguishes soles, tracked strikes, ordinary poses, empty and invalid tags without changing the protocol. Soles no longer satisfy tracked(). Invalid tags fail remote validation.
2. **Dispatch.** The old console command queued a local impulse. It was never a separate reliable network message. CL_SendMove now pairs the pending foot action with its pose directly. The remaining 140 ms timer only suppresses passive contact during impact. Server MoveImpulses stores the validated strike pose and facing with the command through merging, overflow and delivery.

## 5. Play modes

1. **Mixed seats.** The reported torso leak was not supported by the code. vr_main.cpp defines vrActive() to exclude currentIsDesk(), and the leg path also checks the flat pose. Added a defensive desk-seat check at the SlimeVR session boundary.
2. **Online timing.** Network delay alone does not split a move. An impulse could wait locally or on the server while later poses replaced its metadata. See section 4. Tests cover a queued sweep followed by a sole update and the remote delta round trip. This does not guarantee delivery after total packet loss.
3. **Remote bodies.** Continuous tracked lower-body replication is still outside this implementation. Other players receive gameplay effects without a full tracked skeleton.
4. **Recording owner.** Confirmed. Sole events now resolve the player to the headset's local seat through progs::loopbackSeat instead of assuming edict 1.
5. **Platform.** The receiver remains Windows-only and loopback-only for the requested PCVR setup. Linux and LAN input would require separate platform and network testing.

## Verification

- 335 checks passed across move validation (33), network moves (13), seats (101), kicks (38), hits (32), sweeps (27), stomps (31) and disarms (60).
- Synthetic VMC runs exercised calves, thighs with calves, a slow push with attacks disabled followed by slow motion, a disarm, a recorded roundhouse and stretch at three settings. The input withheld the chest at alignment and later interrupted tracking of the chest again. The controller kick switch remained off throughout.
- An intermittent front-kick miss exposed a timing error. The first qualifying sample used to count the preceding interval toward the extension window. Timing now starts at that sample. The original 35-unit target was hit in three consecutive runs of the thigh-and-calf scenario after the change. Simulated stomp recognition was consistent. Damage depended on whether the fallen enemy was under the foot.
- This is mock-headset and local test coverage. Actual headset latency, a live mixed-seat session, a remote peer under packet loss and a performance profile were not measured.

During extra runs with the main game and other tests running, the low-priority mock missed a stomp and later missed a stomp and a side strike. Both legs lost readiness together in the latter trace. A sampling gap can reset the detector, but the log does not establish a unique cause. Both modes subsequently passed under load. The test now waits for the VMC receiver before transmission, holds the sweep target stationary after spawn and checks the capped power curve per strike. The safety reset on stale or discontinuous tracking remains enabled.
