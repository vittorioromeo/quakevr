# SlimeVR legs on PC with Virtual Desktop and VDXR

Experimental Windows PCVR input. Both tracking and physical attacks start off. The game takes the legs from SlimeVR Server's local VMC output. Keep your existing OpenXR runtime and Quest upper-body settings. The headset supplies the eyes, torso and arms as before. There is no SteamVR tracker binding to configure.

## First session

1. Install [SlimeVR Server](https://docs.slimevr.dev/server/initial-setup.html) on the gaming PC. Pair and assign the trackers there. For VMC-only use, set [manual mounting orientations](https://docs.slimevr.dev/quick-setup) to match the physical placement of each tracker. Perform a Full Reset standing straight. Check each knee separately in the server's skeleton preview. If a forward lift moves sideways there, check the assignments, mounting and reset before aligning in-game.
2. Start with **left and right lower leg** assignments for two trackers. For better knee and ankle motion add **left and right upper leg**. Leave the other trackers aside for this first test. The game reads bone rotations so it does not need a full set of virtual body positions. The server may show an incomplete skeleton.
3. In SlimeVR Server's OSC settings enable **VMC**, set the output address to `127.0.0.1` and **output port** to `39539`. Keep the input port different. Disable mirroring. This uses the VMC bone stream, separate from VRChat's OSC tracker output.
4. Connect the Quest through Virtual Desktop and launch the local Windows build in VR. In the **Body** page find **SlimeVR Legs**. Select **Calves** or **Thighs + calves**. Wait for **Select Align Legs**. Stand straight with parallel feet, look forward, choose **Align Legs** and hold still for one second. Align again after a headset recenter, server reset, tracker mode change or new game process.
5. Check each leg slowly with **Physical Kicks** off. Make sure a raised knee and a sideways extension appear on the correct side. Try walking with the stick. The usual walk/run animation should take over.
6. Clear floor space on all sides and stay away from furniture, pets and people. Enable **Physical Kicks** only after checking alignment. Start with small controlled motions. Lower the speed or reach threshold if necessary. Put the foot down for a moment between strikes, anywhere.

## What to expect

- A low arc across the body, or a low kick out to the side, sweeps the enemy's lower legs, standing or crouching. The foot's path decides: straight ahead is a kick at any height, a wide path is a sweep up to Sweep Height (0.5 m, about knee height) over the standing foot and a kick above it. Headset height loss lowers the estimated foot. The sweep meets what stands along the foot's arc, from a little behind the foot to where it gets in the next tenth of a second, as far out as the foot is.
- A foot is ready again once it has rested for 0.07 seconds near the floor, in any stance: feet apart, one ahead, crouched. The normal attack cooldown applies as well.
- Steps are no strikes. Near the floor a strike has to be 3 m/s faster than Kick Speed (and over 3.2 m/s of your own speed in slow motion), and the knee has to open. From 0.35 m up Kick Speed alone counts.
- A stomp is the knee raised by 18 cm or more and the foot driven down. A heel flicked back and let down is none.
- Strike direction follows the estimated motion of your foot. A precise hit along the foot path can disarm a weapon, subject to the existing game rules for that enemy. Looking at a weapon alone won't disarm it.
- A boot presses a button it touches, on a wall or in the floor, as a hand does; so do kicks, sweeps and stomps. The slow touch is part of Foot Contacts. The walk animation's legs press nothing. A button that wants to be shot still does.
- Drive a lifted foot down near you to stomp on a fallen enemy, corpse or loose object. Kicks and sweeps also push loose objects, dropped weapons and ragdolls. With Foot Contacts on, each drawn boot, shin and thigh has a physics body of its own shape, taken from the body model and placed where the leg is drawn: within 1 cm of the mesh in every build and at every Leg IK Stretch, and up to 3 cm off only in the folds of a bent knee or hip. Move slowly against a loose item to roll or slide it without attacking. During a strike the combat path takes over briefly. While the walk or run animation has the legs only the boots push. A leg passes through what it was already inside of. The bodies do not constrain the rendered ankles. **Debug > Physics Shapes** (`vr_debug_physics_shapes 1`) draws them in amber. Visual overlap is still possible, especially with fast movement or immovable objects.
- Use small, controlled movements while tuning. Lower the thresholds if necessary. A kick in slow motion can be performed more slowly in real life.
- With calves alone, the game estimates a straight leg or a bent knee from the shin. Raising a thigh with a vertical shin can be invisible. So kicks and stomps with a raised knee are often missed or taken for a sweep: on the recorded takes 20 of 36 are right with calves alone, 36 of 36 with thighs. Two sensors cannot provide exact foot positions. With thighs and calves, each segment drives its corresponding avatar bone. The game's avatar proportions, floor contact and joint limits still apply. Foot Rotation follows the VMC foot bones. Ankle trackers are assigned to the lower legs, so the feet normally rotate with the shins. Independent ankle movement requires separate foot rotations from the server.
- Your local avatar follows the tracked legs. Other players do not receive continuous knee and ankle poses. Use matching builds for directional hits and VR sweeps. The controller's kick button rests while Physical Kicks is on and the legs are tracked (Disable Kick Button).
- The legs are drawn turned on to the time the headset shows the frame, by how fast each bone turns, at most 40 ms and less as it slows down. SlimeVR sends a pose about every 15 ms and it is about 9 ms old when a frame is drawn, on top of the headset's own lead; in recorded takes a moving ankle would trail by about 4 cm at 30 ms. Kicks are still recognised from the poses as they came. In SlimeVR Server prefer no filtering, or a little smoothing; its own prediction on top of the game's may overshoot.
- On a missing stream the avatar returns to normal after a short fade. The server can continue sending inferred poses when a physical sensor goes offline. Check individual tracker health in SlimeVR Server.

## Record a kick or pose

1. Open **Body > Record Kicks > Melee Recording Room** to load the existing training dummy map. This changes maps. The console equivalent is `map vrmelee-recording`. You can also record in another map with a loose prop or a downed enemy.
2. Check alignment in Body. Enable Physical Kicks for recognition and Foot Contacts for gentle pushes. For a first set, leave speed and reach unchanged.
3. Reopen **Body > Record Kicks**, choose **Select Tracked Feet**, then choose the intended **Detail**. Use Front Kick, Side Kick, Thai / Roundhouse, Shin Sweep, Crouched Sweep, Stomp, Push Object, Pose / No Kick or Step / No Kick. Pick the expected result even if the game keeps missing it. For a movement that must do nothing but gets taken for a strike, choose **Select Tracked Feet: No Strike** instead and, under **Detail**, what it could be mistaken for: Not a Front Kick, Not a Side Kick, Not a Thai / Roundhouse, Not a Shin Sweep, Not a Crouched Sweep or Not a Stomp. Such a take is right only if nothing at all registers in it.
4. Enable **Arm Recorder** and return to the game. Click the off-hand stick once, wait for REC, perform one action, return to neutral, then click again. Check the saved message. Disarm when done to restore the normal stick action. The button can be changed on the same page.
5. Keep misses as well as successes. Start with three takes each of the troublesome motions and a couple of ordinary steps or knee lifts. For a push, touch a movable object. A standing dummy is useful for alignment and strike distance. A damaging stomp needs a target on the ground. A controlled descent is enough for recording.

Takes go to `quakevr/motions/foot_<detail>_<date>_<time>.csv` under the running game (`foot_no_<detail>_...` for the No Strike ones). No video is captured. The files include headset, hand, world and target data from the [motion recorder](MOTIONS.md). For foot takes, `sl_` columns add VMC sequence, timestamp, time since local receipt, tracking state, thresholds, timescale, attack eligibility, chosen action, side and power. `sl_l_` and `sl_r_` vectors use headset yaw coordinates (forward, left, up). Ankle offsets are estimated from neutral in metres, before and after the leg filter. Velocities are in real m/s. The filtered estimate precedes avatar IK. The stretch setting is stored as `sl_stretch`. `sl_ahead` is how far the drawn legs were turned on, in seconds. Sample age does not measure sensor-to-display latency.

From the checkout run `python Misc/quakevr/slimelegs_review.py` or pass a folder or individual take paths. The report compares intent with recognition and prints game events separately. For a No Strike take it says what the movement was wrongly taken for. A match means the detector fired as expected, even if the target was missed. For pushes look for a `sole`, `shin` or `thigh` event showing the side and object. The melee ghost replay does not reinject VMC input.

`python Misc/quakevr/slimelegs_replay.py <tree>` plays every take in `Misc/quakevr/slimelegs/takes.txt` through the game's own strike detector (`vr_legstrike.cpp`) in a second, without a map or trackers: as recorded, mirrored, slower and faster, at 45 and 120 Hz, with noise, in slow motion, with calves alone and one after another. The console command is `vr_slime_replay <file>`. It ends with how many takes are right. `slimelegs_replay.py --cut <csv or folder>` adds new takes, No Strike ones as takes that want nothing. Run it after any change to the detector.

## Tuning and diagnostics

| Control | Default | Effect |
| --- | --- | --- |
| Standing Tracking | 1 | Blend toward the estimated leg pose while still |
| Foot Rotation | 1 | Blend the VMC foot orientation into the avatar using the same gait fade as the legs |
| Hip + Chest Blend | 0 | With both physical sensors, try 0.5 for equal parts SlimeVR and Quest torso orientation. Zero keeps Quest alone. The head and hands always follow the headset and controllers. |
| Walking Tracking | 0 | Increase to retain more tracking while moving |
| Leg Smoothing | 0 ms | Increase only if the legs jitter: it delays them by as much |
| Foot Contacts | On | Push movable objects with either foot, even with Physical Kicks off |
| Physical Kick Stamina | x0.50 | What a tracked kick, sweep or stomp costs, hit or miss, times what the kick button's costs. In multiplayer the host's value counts |
| Disable Kick Button | On | With Physical Kicks on and the legs aligned and live, the kick button (and the stick flicked up) does nothing. It works again as soon as the stream stops |
| Sweep Height | 0.5 m | A sideways or arcing strike up to this height over the standing foot is a sweep, above it a kick |
| Kick Speed | 1.4 m/s | Estimated speed required for a strike. Near the floor 3 m/s more, so that steps are none |
| Full Power Speed | 8 m/s | Estimated speed for the maximum effect, set above Kick Speed |
| Leg IK Stretch | 0.10 | Up to 10% more horizontal reach for fully extended tracked legs. Adjust from 0 to 0.25. It scales the avatar and contacts without increasing measured speed or power. Short steps and neutral poses get no extra length. |
| Kick Reach | 0.27 m | Estimated extension threshold. Stomps have none. The game remembers peak downward speed for up to 0.3 game seconds through landing |

Physical Kicks and Foot Contacts operate independently of each other and the controller/flat kick switch. Turn both off for pose-only testing. The first valid chest sample after alignment sets the chest reference. If that arrives while twisted, face forward and align once more.

Speed and reach thresholds use a reference leg length of 86 cm. Contact placement uses fitted avatar bone lengths and world scale, with a height-scaled fallback before the first avatar pose. In-game force is estimated from speed. Below Kick Speed there is no combat strike. Between Kick Speed and Full Power Speed, damage and push scale linearly from 55% to 155% of the standard action, then stop increasing. Stamina costs (times Physical Kick Stamina), weapon resistance and monster mass rules still apply. At quarter speed, 1 m/s counts as 4 m/s. Compensation is capped at 20×.

Try the front and side kick first, then a short low arc by a grunt, a gentle push against a crate and a downward stomp. Compare the same motion at normal speed and in slow motion. The VMC estimates can drift and the game approximates contact along the last part of the swing.

- `vr_slime_status` shows the port, accepted frame and rejected packet counts, blend weight, estimated foot offsets, toe directions, alignment, hip and chest yaw, torso blend and readiness. `vr_bodytrack_slime_debug 1` logs attack type, estimated speed, height and power. Use 19 for a kick, 113 for a sweep and 114 for a stomp when reading the log. `vr_slime_align` repeats alignment.
- `vr_slime_shape_test` measures the legs' bodies against the drawn legs.
- If waiting for VMC, verify the output address and port and check that another receiver is not using the port. Change `vr_bodytrack_slime_port` and the server's output together if needed. The game listens only on IPv4 loopback.
- The receiver expects [SlimeVR Server's VMC bundle format](https://github.com/SlimeVR/SlimeVR-Server/blob/main/server/core/src/main/java/dev/slimevr/osc/VMCHandler.kt), with Hips and both UpperLeg and LowerLeg transforms in one update. Even in calf mode the server supplies the parent transforms.

For a development checkout, run `python Misc/quakevr/slimelegs_test.py quest90 1` and repeat with `2`, `1 --slow`, `2 --weapon`, `2 --record`, `2 --stretch`, `2 --costs`, `takes 0` and `takes 1` (recorded strikes at a grunt) in the matching kit worktree. The test sends synthetic VMC packets to a free local port and exercises the mock headset and server combat paths.
