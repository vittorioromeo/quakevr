# Throwing

How Quake VR measures a throw and turns it into flight, for whoever changes it: sections 1 and 3 are the current guide,
section 2 is the research behind it (2026-09-24). The problems of the first version, the proposal with its pseudocode
and the test plan are in [archive/THROWING_LOG.md](archive/THROWING_LOG.md).

Conversions used below: `m2u = vr_world_scale / 0.0381` = 32.8 units/m at the default 1.25. Quake `sv_gravity 800`
is 24.4 m/s² at that scale, about 2.5 g.

---

## 1. How it works

- `Quake/vr/vr_throw.cpp` keeps each hand's recent velocities and works out **one estimate at the moment of release**,
  which stays fixed until the hand grabs again. The game code (`Quake/game/weapons.cpp`) turns it into the thrown
  thing's speed, spin and start; `vr_rigid.cpp` flies it as a rigid body.
- The samples are the controller's own, whatever the hand calibration: the grip's velocity and a lever along a fixed
  frame on the controller (Gun Angle 39.5, Gun Yaw 4). `vr_throw_pitch` tilts the result (archive/ROUND21.md, "Climbing:
  sliding along the wall; throw angle after calibration").
- Not built: a dump of the sample history to a file, and looking up past poses by the runtime's own clock.

What was wrong before, and why the parts are as they are: throws were much weaker than the hand (a weight factor of 0.4
to 1), the look-back could miss the peak, the estimate kept changing after the release, the peak was picked on a value
full of wrist noise, the runtime's yes/no grip released late, the thing started from the follow-through instead of where
it left the hand, and its small box missed monsters.

## 2. What others do (sources opened)

### 2.1 Valve: SteamVR Interaction System and Half-Life: Alyx
- **Throwable.cs** ([source](https://raw.githubusercontent.com/ValveSoftware/steamvr_unity_plugin/master/Assets/SteamVR/InteractionSystem/Core/Scripts/Throwable.cs)).
  The default is `releaseVelocityStyle = GetFromHand`, which takes the runtime velocity at `releaseVelocityTimeOffset = -0.011`
  (one 90 Hz frame back), with `scaleReleaseVelocity = 1.1`. There is an optional speed-dependent gain:
  `scaleFactor = clamp01(curve(|v| / scaleReleaseVelocityThreshold))`, with a default curve `EaseInOut(0, 0.1, 1, 1)`.
  It is disabled by default (`threshold = -1`). Its tooltip says it allows "greater differentiation between a drop, toss, and throw".
  The styles are `NoChange`, `GetFromHand`, `ShortEstimation` and `AdvancedEstimation`.
- **AdvancedEstimation.** `SteamVR_Behaviour_Pose.GetEstimatedPeakVelocities`
  ([source](https://raw.githubusercontent.com/ValveSoftware/steamvr_unity_plugin/master/Assets/SteamVR/Input/SteamVR_Behaviour_Pose.cs))
  runs `historyBuffer.GetTopVelocity(10, 1)` and then `GetAverageVelocities(…, 2, top)`
  ([SteamVR_RingBuffer.cs](https://raw.githubusercontent.com/ValveSoftware/steamvr_unity_plugin/master/Assets/SteamVR/Scripts/SteamVR_RingBuffer.cs)).
  That means: find the top **controller** speed among the last 10 frames, then average 2 frames around it. The history stores runtime velocities, not differenced ones.
- **ShortEstimation.** `VelocityEstimator.cs` differences the object's transform (`velocityAverageFrames = 5`, `angularVelocityAverageFrames = 11`).
- **Half-Life: Alyx developer commentary, "Throwing" (Tony Cox)**
  ([transcript](https://combineoverwiki.net/wiki/Developer_commentary/Half-Life:_Alyx)):
  - *The Lab* differenced positions and averaged "over several frames before and after the object release". It was inconsistent, especially below 90 fps.
  - *Moondust* biased the estimate towards higher velocities and switched to the hardware IMU velocity (computed every 2 ms), so throwing no longer depended on frame rate.
  - *Alyx* "takes ten frames that preceded the release … and averages the three frames bracketing the peak controller velocity". At 90 Hz that is a ~111 ms window and a ~33 ms span.
  - **The current algorithm 2 is essentially this.** The remaining problems are therefore in the inputs, timing and gameplay scaling, not in the core estimator.

### 2.2 Unity XR Interaction Toolkit (XRGrabInteractable)
([source mirror](https://raw.githubusercontent.com/needle-mirror/com.unity.xr.interaction.toolkit/master/Runtime/Interaction/Interactables/XRGrabInteractable.cs),
[API](https://docs.unity3d.com/Packages/com.unity.xr.interaction.toolkit@3.0/api/UnityEngine.XR.Interaction.Toolkit.Interactables.XRGrabInteractable.html))
- It differences the **object's target pose** (so the tangential velocity at the object is included implicitly) into a 20-frame ring buffer.
- It takes a weighted mean over `throwSmoothingDuration = 0.25 s`, weighted by `throwSmoothingCurve` (flat by default).
- Defaults: `throwVelocityScale = 1.5`, `throwAngularVelocityScale = 1.0`. Frames with dt < 1 ms are skipped (a Quest timing quirk).
- A source comment admits the two-handed case is imperfect: frames after the first hand releases should be ignored.

### 2.3 Meta Interaction SDK
- The `StandardVelocityCalculator` ([API](https://developers.meta.com/horizon/reference/interaction/v71/class_oculus_interaction_throw_standard_velocity_calculator),
  [docs](https://developers.meta.com/horizon/documentation/unity/unity-isdk-using-with-physics/)) buffers timed poses with runtime velocities.
  It blends **instant**, **trend** (history), **tangential** (from ω about an estimated axis of rotation, with
  `AxisOfRotationOrigin`) and **external** velocity through `…Influence` weights. It also has `ReferenceOffset` (the point
  whose velocity is estimated) and `StepBackTime` (looks back in time from the release). The formula and default values are not
  in the public docs (*not verified*).
- `RANSACVelocity` ([API](https://developers.meta.com/horizon/reference/interaction/v71/class_oculus_interaction_throw_r_a_n_s_a_c_velocity))
  selects "the best pair of linear and angular velocities from a buffer of recent timed poses" by random-sample consensus.
  Defaults: `samplesCount = 10`, `samplesDeadZone = 2`, `minHighConfidenceSamples = 2`. It also has a
  `MaxSyntheticSpeed` clamp. Both calculators are now superseded by `Grabbable`'s built-in throw.

### 2.4 Developer write-ups
- **Charlie Deck, "Why Throwing in VR Sucks – and How to Make it Better"** (Rescuties)
  ([Game Developer](https://www.gamedeveloper.com/design/why-throwing-in-vr-sucks--and-how-to-make-it-better)):
  - Low-pass averaging feels "underwater".
  - Picking the peak velocity gave directional error from noise, so he fits a **linear regression** ("trendline") through the last few frames (the debug view shows 4).
  - Velocity is measured at the **controller**, where the user feels the mass, not at the virtual object.
  - **Release is triggered when grip pressure eases ~20% below its peak since pickup**, not at 0%.
- **Wilco Schoneveld, web VR throwing game** ([dev.to](https://dev.to/wilcoschoneveld/challenges-of-a-web-vr-throwing-game-1c66)):
  quadratic regression over the last 6 positions (`p = a + b·t + c·t²`, velocity = the `b` term with t centred on release), plus a `ω × r` "centrifuge" term.
- **NormalVR, "Throwing Throw Down"** ([blog](https://www.normalvr.com/blog/throwing-throw-down/)):
  use the runtime's controller velocity and angular velocity and evaluate the velocity at any point rigidly attached to the controller (`GetPointVelocity`, i.e. `v + ω × r`). Custom estimators were less consistent than the runtime's values.
- **Hurricane VR** ([HVRHandGrabber API](https://cloudwalker2020.github.io/HurricaneVR-Docs/api/HurricaneVR.Framework.Core.Grabbers.HVRHandGrabber.html)).
  Tooltips only; the defaults are not public:
  - `ThrowLookback` ("frames to average") and `ThrowLookbackStart` ("frames to skip", i.e. drop the frames just before release)
  - `TakePeakVelocities`
  - `ReleasedVelocityFactor`
  - `ReleasedAngularConversionFactor` ("angular to linear") and `ReleasedAngularThreshold` ("hand angular velocity must exceed this to add linear velocity based on angular velocity")
  - `HVRThrowingCenterOfMass`: a per-controller-model centre-of-mass point used for the angular-to-linear conversion.
- **Godot XR Tools** ([function_pickup.gd](https://raw.githubusercontent.com/GodotVR/godot-xr-tools/master/addons/godot-xr-tools/functions/function_pickup.gd),
  [velocity_averager.gd](https://raw.githubusercontent.com/GodotVR/godot-xr-tools/master/addons/godot-xr-tools/misc/velocity_averager.gd)):
  `velocity_samples = 5`, a time-weighted average of the held object's transform deltas, `impulse_factor = 1.0`.
- **Auto Hand** ([docs](https://earnest-robot.gitbook.io/auto-hand-docs/auto-hand/hand)): a single "Throw Power" multiplier on release (the default is not stated).

### 2.5 Aim assist: Rec Room patent
US10990169B2, "Assisting virtual gestures based on viewing frustum", Rec Room Inc
([Google Patents](https://patents.google.com/patent/US10990169B2/en)):
- The target comes from **gaze** (head or eye direction, or the view frustum), compared with the throw's motion vector.
- The gaze gets high weight when the angle is under an acute threshold ("e.g. 20 degrees or 30 degrees") and is ignored beyond a larger one ("such as 90 degrees").
- The object leaves the hand on its natural trajectory for a short first stage ("on the order of 10 milliseconds or less"). It is then "slightly accelerated" onto a newly computed trajectory that lands on or near the target. This keeps the release looking right.

### 2.6 Research
- **OpenXR spec, Prediction Time Limits**
  ([fundamentals.adoc](https://raw.githubusercontent.com/KhronosGroup/OpenXR-Docs/main/specification/sources/chapters/fundamentals.adoc)):
  "The runtime must retain and return at least 50 milliseconds of historical data … preceding the most recently received pose."
  Locating in the past is supported, so the release time can be looked up exactly (within 50 ms).
  For a longer look-back we must keep our own history, which we already do.
- **Butkus & Ceponis 2019, "Accuracy of throwing distance perception in VR"** ([CEUR](https://ceur-ws.org/Vol-2470/p33.pdf)).
  Vive tracker; n = 6, so it is weak evidence. The throw was released automatically when tracker speed began to drop after rising.
  Participants used "3 to 5 % more power" in VR, were more accurate at longer distances, and tended to under-throw overall.
  So users don't grossly under-throw: large multipliers are a *gameplay* choice, not a perceptual correction.
- **Yamac & O'Sullivan 2022, "FauxThrow"** ([arXiv 2208.02166](https://arxiv.org/pdf/2208.02166)).
  A perceptual study of animated throws with a shifted point of release: late release in overarm throws is noticed more easily than early release.
  It cites Zindulka et al. (CHI 2020) for VR throws being less accurate than real ones, "mainly due to lower accuracy in distance and height dimensions",
  which is consistent with release-timing error. The Zindulka paper itself (ACM) could not be opened: *unverified beyond this citation*.
- Not opened (blocked or unavailable), so not used: Karl Lewis "How to Improve Throwing Physics in VR",
  OpenReview "Towards Better Throwing … Point of Release Mechanics", Meta forum thread on Grabbable smoothing.
  No primary Owlchemy source on throwing was found. The Game Developer article on their Vision Pro port only covers hand-tracking pose extrapolation.

### 2.7 Technique summary with numbers

| Technique | Values seen |
|---|---|
| Velocity source | Runtime IMU velocity (Valve Moondust/Alyx, NormalVR) instead of differenced positions (The Lab, XRI, Godot) |
| Window and peak | Alyx: 10 frames before release (~110 ms), mean of the 3 frames around peak *controller* speed. SteamVR Advanced: 10 frames, 2-frame mean |
| Plain averaging | XRI 0.25 s (weighted); Godot 5 frames; Valve ShortEstimation 5 frames (angular 11) |
| Regression | Deck: linear, ~4 frames; Schoneveld: quadratic, 6 frames |
| Robust fit | Meta RANSAC: 10 samples |
| Look-back / time offset | Valve −11 ms; HVR `ThrowLookbackStart`; Meta `StepBackTime` |
| Release detection | Deck: grip −20% from peak since pickup; Butkus: automatic on deceleration |
| Tangential term | NormalVR / Schoneveld `ω × r`; HVR only above an ω threshold, with a factor; XRI/Godot implicitly (they track the object) |
| Linear gain | Valve 1.1 (+ optional speed curve, 0.1 → 1.0); XRI 1.5; Godot 1.0 |
| Angular gain | XRI 1.0 |
| Aim assist | Rec Room: gaze cone 20–30° full weight, 90° none; natural flight ≤ 10 ms, then steer onto a computed ballistic path |

---

## 3. What was built from it

### 3.1 Engine: history, release, estimate

- **Release** (`vr_throw_release` 1): the grip's analog value has fallen by `vr_throw_release_drop` from its peak since
  the grab, or is under `vr_throw_release_floor`; grabbing again needs `vr_throw_grab_press`. (0: the runtime's own
  yes/no.)
- **Peak**: the fastest moment of the *controller* (no wrist term, as Half-Life: Alyx does) within `vr_throw_window`
  before the release; velocity averaged over `vr_throw_peak_span` around it.
- **Wrist flick**: the turn's speed at the held thing's centre (`vr_throw_lever_arm`) is added only above
  `vr_throw_ang_threshold`, times `vr_throw_ang_factor`.

### 3.2 Game code: gain, weight, start, gravity

- **Gain**: a throw slower than `vr_throw_gain_lo` leaves the hand as it is, so drops and hand-offs stay 1:1; from there
  it eases up to `vr_throw_gain_max` times at `vr_throw_gain_hi`.
- **Weight**: `vr_throw_weight_influence` says how much a weapon's weight slows it; the most any throw may leave the
  hand at (`vr_throw_max_speed`) falls with mass above `vr_throw_mass_light`.
- **Start**: where the thing would be now had it left the hand at the peak, never inside a wall.
- **Gravity**: `vr_throw_gravity`, true scale, bounces included.
- **Hit box**: against monsters a thrown weapon's box is `vr_throw_hitbox` units in half-size; its small box stays for
  walls.
- **Two hands**: the mean of both hands' velocities, times `vr_2h_throw_velocity_mult`.
- **Slow motion** (`vr_throw_slowmo_*`) and **blades settling point first** (`vr_throw_point_*`) came later; their
  comments in `vr_cvars.inc` and `vr_tunables.inc` say what each does.

### 3.3 Aim assist

On by default and gentle: a throw within `vr_throw_assist_cone` degrees of a monster is turned towards the path that
would hit it by `vr_throw_assist_strength`. There is no gaze test (the proposal had one).

### 3.4 Cvars and tunables

Defaults as shipped. Tunables are fixed in a release build.

| Name | Default |
|---|---|
| `vr_throw_window` / `vr_throw_peak_span` | 0.12 / 0.017 s |
| `vr_throw_release` (cvar) / `_release_drop` / `_release_floor` / `vr_throw_grab_press` | 1 / 0.3 / 0.35 / 0.7 |
| `vr_throw_ang_threshold` / `vr_throw_ang_factor` / `vr_throw_lever_arm` | 6 rad/s / 0.7 / 0.1 m |
| `vr_throw_gain_max` / `_gain_lo` / `_gain_hi` | 1.5 / 1.5 / 6 m/s |
| `vr_throw_weight_influence` | 0.25 |
| `vr_throw_max_speed` / `vr_throw_mass_light` / `vr_throw_mass_exp` | 28 m/s / 1.5 kg / 0.9 |
| `vr_throw_hitbox` | 6 units |
| `vr_throw_gravity` | 9.81 m/s² |
| `vr_2h_throw_velocity_mult` (cvar) | 1.3 |
| `vr_throw_assist` / `_cone` / `_strength` / `_full` / `_range` / `_speed` | 1 (on) / 15° / 0.35 / 4 / 1200 / 0.15 |

`vr_debug_throw 1` prints each throw's estimate, 2 its timing too.
