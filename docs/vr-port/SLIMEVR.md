# SlimeVR legs on PC with Virtual Desktop and VDXR

Experimental Windows PCVR input. Both tracking and physical attacks start off. The game takes the legs from SlimeVR Server's local VMC output. Keep your existing OpenXR runtime and Quest upper-body settings. The headset supplies the eyes, torso and arms as before. There is no SteamVR tracker binding to configure.

## First session

1. Install [SlimeVR Server](https://docs.slimevr.dev/server/initial-setup.html) on the gaming PC. Pair and assign the trackers there. Follow its mounting and reset instructions. Check the left and right bones in the server's skeleton preview.
2. Start with **left and right lower leg** assignments for two trackers. For better knee and ankle motion add **left and right upper leg**. Leave the other trackers aside for this first test. The game reads bone rotations so it does not need a full set of virtual body positions. The server may show an incomplete skeleton.
3. In SlimeVR Server's OSC settings enable **VMC**, set the output address to `127.0.0.1` and **output port** to `39539`. Keep the input port different. Disable mirroring. This uses the VMC bone stream, separate from VRChat's OSC tracker output.
4. Connect the Quest through Virtual Desktop and launch the local Windows build in VR. In the **Body** page find **SlimeVR Legs**. Select **Calves** or **Thighs + calves**. Wait for **Select Align Legs**. Stand straight with parallel feet, look forward, choose **Align Legs** and hold still for one second. Align again after a headset recenter, server reset, tracker mode change or new game process.
5. Check each leg slowly with **Physical Kicks** off. Make sure a raised knee and a sideways extension appear on the correct side. Try walking with the stick. The usual walk/run animation should take over.
6. Clear floor space on all sides and stay away from furniture, pets and people. Enable **Physical Kicks** only after checking alignment. Start with small controlled motions. Lower the speed or reach threshold if necessary. Return the foot to neutral and pause briefly between strikes.

## What to expect

- Front and side extensions use the normal kick damage, reach and stamina rules. Aim follows the extension in 15-degree steps relative to your head. A fast low arc across your front starts a sweep. A lifted foot driven downward near you triggers the normal stomp against low targets.
- With calves alone, the game estimates a straight leg or a bent knee from the shin. Raising a thigh with a vertical shin can be invisible. A tucked heel followed by a downward motion is easier to distinguish. Two sensors cannot provide exact foot positions. With thighs and calves, each segment drives its corresponding avatar bone. The game's avatar proportions, floor contact and joint limits still apply. The game does not read ankle rotation separately.
- Your local avatar follows the tracked legs. Other players do not receive continuous knee and ankle poses. Use matching builds for directional hits and VR sweeps. Controller kicks remain available.
- On a missing stream the avatar returns to normal after a short fade. The server can continue sending inferred poses when a physical sensor goes offline. Check individual tracker health in SlimeVR Server.

## Tuning and diagnostics

| Control | Default | Effect |
| --- | --- | --- |
| Standing Tracking | 1 | Blend toward the estimated leg pose while still |
| Walking Tracking | 0 | Increase to retain more tracking while moving |
| Leg Smoothing | 35 ms | Reduce for faster response or increase for jitter |
| Kick Speed | 1.4 m/s | Estimated speed required for a strike |
| Kick Reach | 0.27 m | Estimated extension threshold. Stomps use half this for the minimum lift |

Speed and reach use a reference leg length of 86 cm. They determine intent, not the damage or melee range.

- `vr_slime_status` shows the port, accepted frame and rejected packet counts, blend weight, estimated foot offsets and readiness. `vr_bodytrack_slime_debug 1` logs attacks. `vr_slime_align` repeats alignment.
- If waiting for VMC, verify the output address and port and check that another receiver is not using the port. Change `vr_bodytrack_slime_port` and the server's output together if needed. The game listens only on IPv4 loopback.
- The receiver expects [SlimeVR Server's VMC bundle format](https://github.com/SlimeVR/SlimeVR-Server/blob/main/server/core/src/main/java/dev/slimevr/osc/VMCHandler.kt), with Hips and both UpperLeg and LowerLeg transforms in one update. Even in calf mode the server supplies the parent transforms.

For a development checkout, run `python Misc/quakevr/slimelegs_test.py quest90 1` and repeat with `2` in the matching kit worktree. The test sends synthetic VMC packets to an isolated local port and exercises the mock headset and server combat paths.
