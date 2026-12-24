# SlimeVR legs on PC with Virtual Desktop and VDXR

Experimental Windows PCVR input. Both tracking and physical attacks start off. The game takes the legs from SlimeVR Server's local VMC output. Keep your existing OpenXR runtime and Quest upper-body settings. The headset supplies the eyes, torso and arms as before. There is no SteamVR tracker binding to configure.

## First session

1. Install [SlimeVR Server](https://docs.slimevr.dev/server/initial-setup.html) on the gaming PC. Pair and assign the trackers there. For VMC-only use, set [manual mounting orientations](https://docs.slimevr.dev/quick-setup) to match the physical placement of each tracker. Perform a Full Reset standing straight. Check each knee separately in the server's skeleton preview. If a forward lift moves sideways there, check the assignments, mounting and reset before aligning in-game.
2. Start with **left and right lower leg** assignments for two trackers. For better knee and ankle motion add **left and right upper leg**. Leave the other trackers aside for this first test. The game reads bone rotations so it does not need a full set of virtual body positions. The server may show an incomplete skeleton.
3. In SlimeVR Server's OSC settings enable **VMC**, set the output address to `127.0.0.1` and **output port** to `39539`. Keep the input port different. Disable mirroring. This uses the VMC bone stream, separate from VRChat's OSC tracker output.
4. Connect the Quest through Virtual Desktop and launch the local Windows build in VR. In the **Body** page find **SlimeVR Legs**. Select **Calves** or **Thighs + calves**. Wait for **Select Align Legs**. Stand straight with parallel feet, look forward, choose **Align Legs** and hold still for one second. Align again after a headset recenter, server reset, tracker mode change or new game process.
5. Check each leg slowly with **Physical Kicks** off. Make sure a raised knee and a sideways extension appear on the correct side. Try walking with the stick. The usual walk/run animation should take over.
6. Clear floor space on all sides and stay away from furniture, pets and people. Enable **Physical Kicks** only after checking alignment. Start with small controlled motions. Lower the speed or reach threshold if necessary. Return the foot to neutral and pause briefly between strikes.

## What to expect

- A low sideways kick or arc across the body sweeps the enemy's lower legs. This works standing or crouching. Headset height loss lowers the estimated foot. Keep the foot within about 18 cm of the floor for a sweep. Higher extensions use the normal kick. Return to neutral for at least 0.18 seconds before the next strike.
- Strike direction follows the estimated motion of your foot. A precise hit along the foot path can disarm a weapon, subject to the existing game rules for that enemy. Looking at a weapon alone won't disarm it.
- Drive a lifted foot down near you to stomp on a fallen enemy, corpse or loose object. Kicks and sweeps also push loose objects, dropped weapons and ragdolls. Slower deliberate outward movement can push them gently without a combat attack. This is a short contact test, so feet cannot continuously pin objects to the floor.
- Use small, controlled movements while tuning. Lower the thresholds if necessary. A kick in slow motion can be performed more slowly in real life.
- With calves alone, the game estimates a straight leg or a bent knee from the shin. Raising a thigh with a vertical shin can be invisible. A tucked heel followed by a downward motion is easier to distinguish. Two sensors cannot provide exact foot positions. With thighs and calves, each segment drives its corresponding avatar bone. The game's avatar proportions, floor contact and joint limits still apply. Foot Rotation follows the VMC foot bones. Ankle trackers are assigned to the lower legs, so the feet normally rotate with the shins. Independent ankle movement requires separate foot rotations from the server.
- Your local avatar follows the tracked legs. Other players do not receive continuous knee and ankle poses. Use matching builds for directional hits and VR sweeps. Controller kicks remain available.
- On a missing stream the avatar returns to normal after a short fade. The server can continue sending inferred poses when a physical sensor goes offline. Check individual tracker health in SlimeVR Server.

## Tuning and diagnostics

| Control | Default | Effect |
| --- | --- | --- |
| Standing Tracking | 1 | Blend toward the estimated leg pose while still |
| Foot Rotation | 1 | Blend the VMC foot orientation into the avatar using the same gait fade as the legs |
| Hip + Chest Blend | 0 | With both physical sensors, try 0.5 for equal parts SlimeVR and Quest torso orientation. Zero keeps Quest alone. The head and hands always follow the headset and controllers. |
| Walking Tracking | 0 | Increase to retain more tracking while moving |
| Leg Smoothing | 35 ms | Reduce for faster response or increase for jitter |
| Kick Speed | 1.4 m/s | Estimated speed required for a strike |
| Full Power Speed | 4 m/s | Estimated speed for the maximum effect, set above Kick Speed |
| Kick Reach | 0.27 m | Estimated extension threshold. Stomps use half this for the minimum lift |

Speed and reach use a reference leg length of 86 cm. In-game force is estimated from speed. Below Kick Speed there is no combat strike. Between Kick Speed and Full Power Speed, damage and push scale linearly from 55% to 155% of the standard action, then stop increasing. Existing stamina costs, weapon resistance and monster mass rules still apply. At quarter speed, 1 m/s counts as 4 m/s. Compensation is capped at 20×.

Try the front and side kick first, then a short low arc by a grunt, a gentle push against a crate and a downward stomp. Compare the same motion at normal speed and in slow motion. The VMC estimates can drift and the game approximates contact along the last part of the swing.

- `vr_slime_status` shows the port, accepted frame and rejected packet counts, blend weight, estimated foot offsets, toe directions, alignment, hip and chest yaw, torso blend and readiness. `vr_bodytrack_slime_debug 1` logs attack type, estimated speed, height and power. Use 19 for a kick, 113 for a sweep and 114 for a stomp when reading the log. `vr_slime_align` repeats alignment.
- If waiting for VMC, verify the output address and port and check that another receiver is not using the port. Change `vr_bodytrack_slime_port` and the server's output together if needed. The game listens only on IPv4 loopback.
- The receiver expects [SlimeVR Server's VMC bundle format](https://github.com/SlimeVR/SlimeVR-Server/blob/main/server/core/src/main/java/dev/slimevr/osc/VMCHandler.kt), with Hips and both UpperLeg and LowerLeg transforms in one update. Even in calf mode the server supplies the parent transforms.

For a development checkout, run `python Misc/quakevr/slimelegs_test.py quest90 1` and repeat with `2`, `1 --slow` and `2 --weapon` in the matching kit worktree. The test sends synthetic VMC packets to an isolated local port and exercises the mock headset and server combat paths.
