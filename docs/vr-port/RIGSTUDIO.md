# The Rig Studio (`vr_rigstudio`)

A flat-screen editor, in the game, for the rigged humanoids' skeletons, skin weights, poses and animations: explore
and change the armed grunt's (or the enforcer's, or any rigged monster's) bones, which vertices each bone carries, pose
it, fix its animations with keyed override tracks, and author new keyed sequences that the AI can play. Built with
Dear ImGui and driven with Blender's mouse.

Code: `Quake/vr/vr_rigstudio.cpp` (the mode, the scene, the edits, undo, saving, the commands),
`vr_rigstudio_view.cpp` (the viewport: camera, drawing, picks, handles, the weight brush), `vr_rigstudio_ui.cpp` (the
windows), `vr_rigdata.cpp` (the data and its files), `vr_rigseq.cpp` (the game's side: QC's sequences, the drawing
layer), `vr_imgui.cpp` (ImGui in the game); `Quake/thirdparty/imgui` (Dear ImGui v1.92.8, MIT); QC
`vr_rigseq.qc`, the taunt in `vr_armedgrunt.qc`, the test `vr_rigseq_test.qc`.

## Opening it

    ironwail.exe -flatscreenmode        then, in the console: vr_rigstudio

or **Debug > Tools > Rig Studio (Flat Screen)**. It is flat-screen only: with a headset session up it refuses
("the Rig Studio is flat-screen only"). It loads `vr_rigstudio_map` (vrtesthall), makes you a god-mode, notarget
onlooker and stands a frozen armed grunt with a shotgun in the middle of the free floor ahead (160 units ahead of the
start; where a map's world text (a banner) would show over it from the default camera, the nearest place clear of every
one, with room round it and the camera: in vrtesthall 96 forward and 48 left, past the welcome boards; the console says
where, `developer 1` why each nearer place was not taken). `vr_rigstudio here`
keeps the map you are in. `vr_rigstudio <spawn class> [weapon] [weapon2]` picks the subject (the armed list's codes:
`vr_toolgun_armed_list`; 4 the shotgun, the default), as does the **Subject** menu (every armed humanoid kind, its right
and left hand's weapon, dual included, and a few unarmed rigged monsters). There is only ever one subject: a change (its
kind, its weapon, its left weapon, a rigged monster), Respawn, opening the studio again and closing it remove the old one
with everything it owns (its held weapons and their records, a worn tank: QC `VR_RigStudio_Remove`); a map loaded while
open stages it again in the new map. Your edits are the model's, not the entity's: they stay. Subject > Count Entities
(`vr_rigstudio_count`) prints the entities in use, the monsters, the held weapons, their records and the worn tanks, and
what the subject owns. `vr_rigstudio_close` (or File > Close Studio) gives the game back.

## Where the subject aims: the aim target

An armed subject aims at the **aim target** (an orange cross in the view) as the game aims at an enemy standing there
(QC `VR_AGK_Hold`, the Pose Studio's Aim stance: its target at that point, its gun's aim the way from its gun to it):
in every animation and in Game display. Before it, the frozen subject had no enemy and carried its weapon along its
animation's rifle line: in the shoot animation, the gun pointed at the floor (48 degrees off level). Its default is
straight ahead of the subject, 200 units away, at its chest's height (its origin + 12: level). Click it in the view to
select it and drag the move handle's arrows, planes or centre (Ctrl: whole units); undoable; not saved (the studio's
session state), kept across subject changes. **Tools > Aim Target**: Aim (off: it carries its weapon, as before),
Show, At Camera (it follows the studio's camera: the subject aims at you), its place (world), Reset (ahead, level),
Select. The engine writes the subject's `.vr_rs_aim` and `.vr_rs_aimon` (QC `vr_rigseq.qc`); every other entity's are
0, so the game's grunts aim as before. Its body keeps facing the stage: a target more than 30 degrees to a side is
aimed at as far as its arms turn (`VR_AGP_ArmsGun`'s limit; in the game its body would turn).

### Aim lines and Align to Target (`vr_rigstudio_aimline.cpp`)

**Tools > Display > Aim Lines** (on; drawn while the aim target is on): for each weapon the subject holds (both of two
guns), read from the weapon **as drawn this frame** (the renderer's own model matrix, kept by `VR_AliasPostTransform`
through `rigstudio::drawnMatrix`: every layer, lerp, the Pose Keys tool's pose, a mirrored left gun and either rig
included): its **barrel line** (cyan: the drawn model's forward from its muzzle anchor, thin along the barrel itself,
thick on to the target's distance, a ring labelled "R barrel" / "L barrel" at its end), the **shot line** where it is
another (dashed magenta to a magenta diamond labelled "shot": QC `VR_AG_SetHand`'s: from the muzzle to the target, so
the diamond sits on the target), and a thin orange line from the muzzle to the target. The aim target's own
orange cross and "aim target" label are drawn over all of them (it alone is picked and dragged). At the view's foot:
"aim error: yaw x, pitch y (total z)" per weapon (degrees; yaw + left, pitch + up), the shot line's source, the key's
note ("this key also aims: ..."), Align's status. (Before 2026-10-27's fix the barrel was the butt-to-muzzle line of
the note's placed frame: a stock's heel sits below the barrel, so it ran 5-10 degrees off the drawn gun; the aim test
now reads this line too.)

**Align to Target** (Tools > Aim Target, and the Pose Studio Data window under the key when it is the subject's;
`vr_rigstudio_align [move 0|1]`): the **current pose key** (the subject's Aim key for its kind and gun class; with the
Pose Keys tool, the window's key when it is the subject's) has its weapon turn changed so the drawn barrel points
exactly at the target: Right Turn, and Left Turn for the left of two guns. It solves through the game's chain: the key
is previewed (`agpose::setPreview`: QC reads it the next frame), the arms solve, the drawn barrel is read once it has
settled, and the barrel's rotation onto the target is laid on the key's turn in its body's space (QC turns the
procedural gun by the key in the body's yaw frame: key' = Y^-1 C Y key); a step that made it worse goes back to the best
key and halves the next steps. Under 0.05 degrees the key is kept (`agpose::set`, its turns rounded to 0.1 as every
key's): 2-5 steps, 0.02-0.07 degrees drawn. One undo step (Ctrl+Z puts the key back exactly). The place (Right/Left
Place) is left alone unless **Also Move**: then, once aligned, place steps try to put the muzzle back where it was (the
gun turned about its muzzle), each kept only if the muzzle came nearer after re-aiming. On a shouldered gun they do not
help (the grunt's shotgun: 3.5 units of place turn it 12.8 degrees about its stock and move its muzzle 0.45), so the
key stays the turn-only one; the muzzle is never left further than the turn alone leaves it.

The key is shared: every weapon of the kind's pose category (Weapon Holds' Pose Category) takes it; the note lists them.
A weapon's own grip is no tool for its aim (the weapon is drawn on the pose's line; its grip only sets the hand on it),
so there is no per-weapon align: to aim one weapon apart, give it its own Pose Category.

## Pose Keys: the Pose Studio's data by handles

The **Pose Keys** tool (O, or Tools) drags the key picked in the Pose Studio Data window on the subject, by handles, with
the VR Pose Studio's own mapping from a part's place to the key's values (`posestudio::deskBegin`, `deskDrag`,
`deskEnd`): a dot on each part the key moves (the right weapon or fist, the left weapon or free hand, each elbow (its
pole drawn as a line from it), the torso (at its waist); in Pickup the pelvis, both feet and both knees). Click a dot:
its handle, in the key's space's axes (the subject's facing: x forward, y left, z up): arrows, planes and centre to move
it, rings (outside the arrows) to turn it (the weapons, the torso, the pelvis). The subject is held in that key's pose (a
strike at the phase picked; the game's frame drawn, not the timeline's, and none of the studio's own pose), the game's
IK result drawn each frame, the arms staying on their weapons; the window's numbers follow the drag. Ctrl snaps (1 unit,
15 degrees), Esc cancels, Ctrl+Z undoes; Save and Print as the window's. With **Follow the Subject** on (the default)
the window's kind and class are the subject's and the pose, as the tool is picked, the one it is in (Aim with the aim
target on, else Carry).

**The off hand with a single gun** (any gun category: Rifle, Pistol, Launcher, Sprayer, Laser Cannon, Widowmaker;
archive/ROUND22.md, "Off hand: grip offset and Free"):
- On the gun (its second grip held, or cupping the right hand), a **left hand: grip offset** dot: its arrows and rings are
  the gun's own axes (x forward along the barrel, y left, z up), and drag the key's **Left Grip Place / Left Grip Turn**
  (`agpose::GripPos`, `GripTurn`): the off hand's grip target on the gun moved and turned about its grip point, in the
  gun's frame, so it follows the gun. Zero by default (no change). A second grip moved past the arm's reach still slides
  back along the gun (`vr_agarms_second`).
- Off it, hanging free, a **left hand (free)** dot: moved and turned (model space), it drags the key's Left Place / Left
  Turn, laid on the hanging hand (zero: relaxed at its side).
- The Pose Studio Data window's **Off Hand** combo beside the key: **Auto (the Weapon Holds)** (the default: its second
  grip, a cup, or free for a one-handed hold), **On the Gun** (on it even when the hold is one-handed; held as a
  two-handed hold is; a pistol carried low cupped too, which Auto never does; a second grip out of reach cupping the
  right hand instead: archive/ROUND23.md 9b), **Free** (off the gun). Which pose's setting counts:
  Pickup's while taking a weapon up (if set), else Aim's while aimed, else Run's while running (if set), else Carry's; so
  Run Free with Aim Auto: free running, on the gun aimed. Between the hand eases round the shoulder over a quarter second
  (`vr_agarms`' second-grip ease). `vr_rigstudio_posekey offhand <0|1|2>` sets it from the console.
- The Pose Studio Data window's **IK Stretch** slider under the Class (per kind and class, every pose of it: 1..1.5,
  default 1): how far the arms may lengthen to reach their goals, as the player's Arm Stretch; under it **stretch
  used: 1.07 (R) 1.00 (L)**, the subject's arms as solved now (when it holds that kind and class). Live, one undo step
  per drag, saved in `vr_agrunt_ik_stretch`; Print adds `shippedStretch` rows; Copy to the other kind takes it as it is.
  Also Combat > Armed Grunts > IK Stretch (a row per kind and class, each pick +0.05).

Undo, Save, Print / `vr_agrunt_pose_dump` (a row carries 30 numbers when any off-hand part is set, else the 21 of
before; `vr_agrunt_pose_dump all` prints every key and stretch in effect, archived or shipped alike, and
`vr_agrunt_grip_dump effective` every grip: the check that a promotion to the shipped tables changed nothing), Copy to the other kind (the grip offset as it is: the gun's frame; the free hand's place scaled by the fit) all
cover them. Not in the VR Pose Studio yet (its hands take the left hand on a second grip as the Grip Editor's Second grip).

ImGui is made the first time the studio opens; until then nothing of it exists, and while the studio is closed none of
it runs (the input loop and the swap test one flag each). While it is open the keyboard and mouse are the studio's
(the game's own keys are held back) except the console's key; SDL's text input is on meanwhile (`VR_ImGuiTextMode`:
without it the fields get no typed characters); the windows' places are kept in `quakevr/imgui.ini`.

## Controls

| Input | What it does |
|---|---|
| Middle mouse | orbit round the focus |
| Shift + middle mouse | pan |
| Wheel | zoom |
| Alt + left mouse | orbit (laptops); Alt + Shift + left: pan |
| Right mouse drag | look about (the camera stays where it is) |
| W A S D, Q / E | fly: forward / back along the view, left / right; down / up (Shift: 3x; Preferences > Fly Speed, `vr_rigstudio_fly_speed` 120 units a second); the orbit's focus moves with the camera. Not while typing in a field, nor with Ctrl or Alt held |
| F | frame the selection (bones or vertices; else the model) |
| 1 / 3 / 7 (numpad too) | front / right side / top; Ctrl: back / left / bottom |
| Left click | select a bone (Shift adds or toggles); on a handle: drag it |
| B R G K T V P O | tools: Select, Rotate, Move, IK, Rest Pose, Weights, Paint, Pose Keys (2026-11-02: Select was Q, IK E, Weights W: those keys fly the camera now) |
| Left click on the aim target | select it: its move handle (where the subject aims) |
| Pose Keys: left click on a dot | pick that part: its arrows and rings drag the key |
| Ctrl while dragging | snap: 15 degrees, 1 unit (Tools > Snap: always) |
| I | key the selected bones at the frame |
| Space, Left, Right | play / pause, a frame back, a frame on (the subject held in an act: the strike timeline's, a step 1/72 s) |
| H, Alt+H | hide the selected bones, show them all |
| Ctrl+Z, Ctrl+Y (Ctrl+Shift+Z) | undo, redo (every edit) |
| Ctrl+S | save |
| Esc while dragging | cancel the drag |
| F1 | the Help window (these controls) |

The handles are drawn with ImGui's lists (no ImGuizmo): the rotate tool's three rings in the bone's own axes and a view
ring, the move tool's arrows, plane squares and its centre (the view's plane); their size is Preferences > Handle Size.

## The windows

- **Tools**: the tool; Snap, Auto Key. *Aim Target*: Aim, Show, At Camera, its place, Reset (ahead, level), Select
  (above). *Display*: the mesh (Game: the game's own drawing, every procedural layer on;
  Shaded: the studio's skinned mesh, lit flat, its weights shown live; Wire: the game's drawing with the studio mesh's
  edges; X-Ray: the studio mesh see-through, every edge), colours (none, each vertex its bone's, the selected bone's
  weights as a heat map: blue 0, green 0.5, red 1), bones (octahedral, stick, off), joints, names on hover, the joints'
  limits (a ball joint's cone, a hinge's arc), the body proxies (vr_agbody's), the IK targets and the weapon grips as
  the game solved them. *Layers*: the game's procedural layers on the drawn model, each on or off to see what it adds
  (the arms on their weapons, vr_agrunt_ik; the legs, vr_aglegs; the upper body held, vr_agrunt_upper; smoothing,
  r_lerpmodels 3; hit reactions, vr_hit_react), put back on closing. *Weights* (the Weights and Paint tools): select by
  bone, grow, shrink, none; Assign to Bone, Set Weight, Normalize; the brush (add, subtract, smooth; radius, strength;
  mirror left/right). *Poses*: save the pose by name, apply one (all bones, or the selected only), delete, mirror,
  copy, paste.
- **Outliner**: the bones' tree; a click selects (Shift or Ctrl adds), the box hides or shows, S solos; the search
  box filters by name; a `*` marks a bone whose rest pose is overridden.
- **Properties** (the active bone): its joint and parent, how many vertices it owns; *Rest Pose*: its pivot and end
  (model units), length, the limits (a ball's cone and twist, a hinge's lower, upper and axis), Reset to Computed;
  *IK*: its two-bone chain if any and the elbow's pole; *Pose*: its turn and offset now (Rest: its local; an animation
  or a sequence: the change not keyed yet), Key, Clear.
- **Timeline**: the source (the rest pose; one of the model's own animations, by its frames' names: stand, run, shoot,
  load, painb...; a new sequence), play, pause, step, loop, speed (0.1x to 2x), the frame; the ruler scrubs (Shift: in
  between frames); the dope sheet: a row per bone with keys (and the selected bones), diamonds coloured by their
  interpolation (white smooth, green linear, blue step); click or Shift-click keys, drag them (whole frames), drag a
  box, right click for the interpolation, Delete or X deletes, Ctrl+C and Ctrl+V copy and paste at the frame; the
  sequence's events above the rows. Onion: the active bone's previous and next keys ghosted (all the bones, as
  sticks).
- **Sequence**: New Sequence (10 frames at 10 fps), its name, frames or seconds, fps, Loop, Arms, Hold, blend in and
  out, the base frame, its events (a name at a frame: Add at the frame, the frame dragged, deleted), Duplicate, Test on
  Subject (saved, then played on the subject as QC would: `vr_rigseq_play`).
- **Pose Studio Data**: the armed humanoids' pose keys (kind, weapon class, pose, phase: the seven parts the Pose
  Studio drags; a single gun's class is its pose category, Rifle / Pistol / Shoulder Launcher / Sprayer / Laser Cannon /
  Widowmaker, per weapon and kind in Combat > Armed Grunts > Weapon Holds; one not tuned yet starts as the Rifle's keys) and grips (a kind's every-weapon grip, or the subject's weapon's own, per hand), the Pose Studio's own
  data (vr_agrunt_poses, vr_agrunt_grips), drawn by the game at once; Print writes them as code (vr_agrunt_pose_dump,
  vr_agrunt_grip_dump). Undo covers them. Follow the Subject (the Pose Keys tool's key the subject's); in Pickup the
  legs' key too (the pelvis's place and turn, the feet, the knees' poles). The Pose Keys tool drags the same key.
  **Pickup is one pose per kind every class shares** (the fists' too), named "Pickup (shared)"; a class may have its own
  instead, "Pickup (override)" (agent/sharedpickup). Editing a class's Pickup, here or with the Pose Keys tool, edits
  the shared key unless that class has an override. **Make Override for this class** gives it its own (starting as the
  shared one); **Remove Override (use shared)** puts it back on the shared one (a shipped override is set aside by a
  "no override" mark). Reset This Pose resets the key its edits keep (the override, or the shared key). Chest Bend
  (standing, kneeling) sets `vr_agrunt_take_bend` (28) and `vr_agrunt_take_bend_kneel` (45): the chest's bend at the
  take's lowest. Print lists the shared key (class 7) and the overrides; `vr_agrunt_pose_dump pickup` prints each
  class's Pickup in effect and whose; `vr_agrunt_pose_override <kind> <class> [1|0]` makes or removes an override. The
  VR Pose Studio's panel has the same toggle in Pickup (its bottom row: Make Override / Remove Override). A fists
  subject shows no take (no weapon to take up): its Pickup edits the shared key all the same.
- **Help**, **Preferences** (orbit, pan, zoom and fly speeds, handle size, theme: dark, light, classic).

The File menu: Save, Revert to Files, Print as Defaults, Close Studio. Edit: undo, redo, copy, paste (all bones or the
selected), mirror the pose, clear the changes not keyed. View: the windows, frame, the six views.

## The strike timeline and the ghosts (`vr_rigstudio_strike.cpp`; agent/rigtools, 2026-11-02)

Tools for polishing the armed humanoids' phase-based acts: the strikes (the punches, the swings, the saw's thrust, the
dual scissor, the **Shove**) and the death knight's **Cast**.

- **The timeline** (Pose Studio Data, under Phase, when the pose picked is a strike or the Cast; it replaces Swing / Swing
  Speed / Stop Swing): **Play** / **Pause** (Space), **|<** the start, **<** **>** a frame (1/72 s; the Left and Right
  keys), **Key** back on the picked phase's key, **Loop** (on), **Speed** 0.05x..2x (logarithmic; 0.25x at first), **Let
  Go** (the subject no longer held in the act outside the Pose Keys tool). The bar under them: the act's phases in colour
  and named (wind-up / strike / hold / recover; the shove's wind-up / push / recover / back; the Cast's raise / hold /
  lower), its keys as diamonds (the picked phase's yellow; hover: its name and time), the onion's times as ticks, the time
  as a white line; drag on it to scrub. Under it: the time, the length and "on the key". The times are the game's own:
  while the studio holds the subject in an act it tells QC its time into it each frame (`VR_AGK_Hold`:
  `weapondrawnpose(g, -1, 19)`: x a count-play's speed, y the time, z 1 while the timeline drives it), and QC tells it the
  act's phases' lengths (`VR_AGK_TellTimes`: `.vr_rs_times`, `.vr_rs_trec`); the keys' times are the engine's
  (`agpose::keyTime`, also QC's `VR_AGK_KeyTime` for the count-play's hold: see "Strike keys" below). Paused, the act
  sits on the picked phase's key (as the Pose Keys tool held it before) until scrubbed or stepped elsewhere; picking a
  phase or starting a Pose Keys drag puts it back on that key (the handles map a whole key). Played without Loop it stops
  back on the key, as Swing did. Slowed playback is the act's own time slowed (the arms' eases run in real time, as
  before with Swing). The VR Pose Studio's play by count is unchanged.
- **Strike keys: their times and in-betweens** (agent/posekeys, 2026-11-02; replaces the Phase slider): **Key** (a
  combo, **<** **>** the one before / after): the strike's keys in its act's order, the wind-up's, the blow's and the
  follow-through's (the shove's push and recover) always there, plus up to seven **in-betweens** (phases 3..9 of the key
  code; blue diamonds). **Key Time** (s into the act at 1x; or drag the key's diamond on the bar): when the key is whole,
  kept between its neighbours (0.01 of a phase apart); beside it the phase it is in and how far (`strike 53%`); a named
  key moved gets **Default Time** (back on its own place). **Add Key at Playhead**: an in-between where the playhead is,
  set to the pose the game blends there (nothing changes until it is edited; the Pose Keys tool and the fields edit it as
  any key). **Remove Key**: the picked in-between (the named three never). Each is undoable (Ctrl+Z). Console:
  `vr_rigstudio_strike addkey | delkey | keytime <s> | keyreset` (the picked key), `vr_rigstudio_posekey phase 3..9`.
  - Stored in the key's new **Time** part (`agpose::Time`, after the off hand's): x its place in the act (0 the start, 1
    the wind-up's end, 2 the strike's, 3 the hold's, 4 the end; the fraction that share of the phase), y 1 when set.
    Older text (21 or 30 numbers) reads as before (the phases' own places); a key with Time set writes 33.
  - The game (`agpose::actBlend`, QC `VR_AGK_Blend` through the `agstrikeblend` builtin) blends the two keys either side
    of the act's time (the stance before the first and after the last) along the act's own progress, `actProgress`: QC's
    old shares (`VR_AGK_Phases`, gone) as one number, -1 the stance, 0 / 1 / 2 the named keys whole, 3 the stance again.
    With the three keys on their own places it is exactly the old blend. A key's place is in the act's phases, so a
    slowed or heavy swing keeps it at the same point of its phase.
  - **What the keys never move**: the act's phases' lengths (QC `VR_AGP_Times`) and the moment of the blow (its hit at
    the strike's 0.55, a punch's 0.8; the shove's push's end): all QC's, by time. **What they do move**: where the weapon
    is at that moment. The blow's line starts from the pose as blended then (`VR_AGP_Strike` adds the keys' place and
    turn, as any key edit always did), and whatever reads the blade as drawn follows it, so retiming a key across the
    blow, or an in-between near it, can change where a blow goes though not when.
- **Onion Skin** (under the timeline; `vr_rigstudio_onion` 0): ghosts of the act before (orange) and after (blue) the
  time, fading with distance: **Each Way** 1..6 (`vr_rigstudio_onion_count` 2), **Spacing**: Every Step
  (`vr_rigstudio_onion_step` 0.06 s of the act) or Phase Points (its phases' bounds and its keys:
  `vr_rigstudio_onion_mode` 1). Each ghost is the subject as the game solved it at that time: its arms (shoulder, elbow,
  hand), its chest line, its weapons as translucent meshes (relinkSkinned's note, kept by its time in 1/144 s bins as the
  act plays: `ghostNote`). When the act's keys, its stretch or the aim target change (or another act is held) they are
  dropped, and once the data have settled 0.3 s with the timeline paused the act plays once at 1x to take them again
  (**Refresh** does it at once); it then goes back to where it was. Not the body's mesh: the arms, chest and weapons.
- **IK Ghost** (Tools > Display; `vr_rigstudio_ikghost` 0: 1 right, 2 left, 3 both): for each hand with a goal, where
  its set values put it before the arms' IK and their limits: its weapon there (translucent, the right blue, the left
  pink), a hollow diamond at the hand as set, a dashed line to it from the hand as solved, the arm drawn straight from its
  shoulder to it, the elbow's pole as set (a short line from the solved elbow), and a label: how far off it was held
  (units, degrees) and the solve's own numbers (reach, body, wrist, elbow off its pole). The off hand on the right gun
  (its second grip, a cup) rides on the right weapon's ghost; a fist's goal is a point.
- **The fly camera**: W A S D, Q E, Shift (the Controls). The tools' keys that were on them moved: Select Q -> B, IK E ->
  K, Weights W -> V.

`vr_rigstudio_strike [play | pause | park | t <s> | step <frames> | speed <x> | loop 0|1 | refresh]...` works it from the
console and prints its state.

## What it edits (the data model)

A Quake model has no skeleton: the rig is derived from the .mdl's frames when first needed (`vr_ragdoll.cpp`: its
vertices clustered by how they move, the clusters put on the seed table's bones; each bone's rigid fit to every frame).
Each vertex is on one bone (`Rig::vertBone`); the armed humanoids' arms are skinned on top by `vr_agarms.cpp` (a blend
between the upper arm, forearm and hand by the vertex's place along the arm), their legs by `vr_aglegs.cpp`. The QC
picks a frame; the client draws it with every procedural layer on top: the smoothing between frames (r_lerpmodels 3),
the hit reactions, the arms on their weapons (IK), the legs, the upper body held.

The studio's pose model: each bone's place is its parent's carried by a local motion in the pivot form,
`p' = R (p - c) + c + o` (c the bone's rest pivot, R a rotation, o an offset), so a bone's world motion is
`F_b = F_parent L_b`; every L the identity is the rest pose (the model's first frame). A frame of the model gives each
bone's rest-to-frame fit P_b, its locals `L_b = P_parent^-1 P_b`. What is drawn: each vertex moved by its bones'
`F_b P_b^-1` from where the frame has it, weighted.

- **Bone overrides** (the rest pose): a bone's pivot, end, its ball joint's cone and twist, its hinge's lower and upper
  limits and axis. In the game: the rig as derived, with them laid on.
- **Weights**: up to four bones a vertex. The studio draws them blended (linear). In the game: the bone with the most
  weight owns the vertex (`vertBone`; the bones whose vertices changed are fitted again to the frames, and their hulls
  and the triangles' bones made again), which every rigged system then uses: ragdolls, the smoothing, the hit
  reactions, the limb cuts, the arms' skin.
- **Poses**: named, each bone's local (absolute, from the rest pose).
- **Override tracks**: keyed deltas `D_b` laid after one of the model's own animations' frames' locals
  (`F_b = F_parent L_b D_b`), by its frames (from 0), for every monster drawn with that model.
- **Sequences**: new animations, each bone's keyed local (absolute; the bones without a track keep the frame drawn under
  it), with a length, an fps, a loop, blends in and out, events, a base frame (held while it plays: Hold), and Arms.

Keys are interpolated smooth (Catmull-Rom through them, eased at a track's ends; a loop wraps), linear or step.

### How it reaches the drawn model

`kickInstance` (`vr_animsmooth.cpp`) turns each rigged instance's bones by a rigid motion on top of its animation (the
hit reactions' path); the studio's layer (`rigseq::layer`) is laid there under the other turns:
`drawn = kick (F posed^-1) posed`, with F the sequence's or the override tracks' bones over the frame drawn. An armed
humanoid's arms are not its bones' but its arm skin's, solved each frame by the arms' IK from where its weapons are: a
sequence with **Arms** on (or an override track on an arm bone, or the studio posing the arms) gives the IK each hand's
place from its forearm bone (`agarms::Targets::fk`, the weapons drawn on the hands), the elbows' poles from the
bones'; otherwise the arms stay on the weapons as the game poses them, the shoulders carried by the chest as drawn.
With no files, no studio and no sequence started, nothing of this runs (the layer's check fails at once) and every
model is drawn as before. On the authored rig (the grunt's and the enforcer's) its live drawing lays the same layer on
its authored bones: "Animating the authored rig" below.

## The files

Both are text, one record a line, numbers written with `%.6g` and read back with `strtof`: a file read and written
again comes out byte for byte the same. Bones are named as the rig names them (`vr_rigdata_info <model>` lists them);
turns are rotation vectors in degrees (the axis times the angle, the model's axes: x forward, y left, z up), offsets
model units. `<model>` is the model's file name without its folder and extension (progs/vrgrunt.mdl: vrgrunt). The
folder is the game's (`quakevr/`), or `vr_rigdata_dir` under it (the tests use `rigstudio_test`).

`quakevr/rigs/<model>.rig.txt`:

    qvrrig 1
    model progs/vrgrunt.mdl
    bone head pivot 8.5 -0.3 32.5 end 10.4 -0.5 37.7 cone 50 twist 50 lower 0 upper 0 hinge 0 1 0
    weight 300 thigh_l 0.5 chest 0.5
    pose twist30
      key chest 0 0 30 0 0 0
    end
    override load
      track forearm_r
        key 3 smooth 0 -25 0 0 0 0
        key 7 linear 0 -10 0 0 0 0
      end
    end

`bone`: a rest override (pivot, end, cone, twist, lower, upper in degrees, hinge axis). `weight <vertex> <bone> <w>
...`: a vertex's weights. `pose <name>`: `key <bone> <turn xyz> <offset xyz>` lines. `override <animation>`: tracks of
`key <frame> <smooth|linear|step> <turn xyz> <offset xyz>` (the interpolation from that key to the next).

`quakevr/anims/<model>/<name>.anim.txt`:

    qvranim 1
    model progs/vrgrunt.mdl
    name taunt
    fps 10
    length 16
    loop 0
    blend 0.2 0.3
    arms 0
    hold 1
    base stand1
    event 6 shout
    track chest
      key 0 smooth 0 0 0 0 0 0
      key 6 smooth 0 20 -6 0 0 0
    end

They are read at a map load (each model's when it is first drawn or asked for); the studio's edits go to the game at
once (published as they are made), and to the files on Save. The rig's bone overrides and weights are laid on the rig
when it is derived (`rigdata::applyToRig`, from `ragdoll::rigFor` and `warmRigs`): once a session (the rigs are kept),
so a changed rig file takes effect at the next start of the game (the studio shows it at once). Unsaved changes are
marked (`*` in the menu bar, the outliner, the timeline's list); Revert reads the files again (undoable).

**Print as Defaults** (File menu, `vr_rigstudio_print`) writes the bone overrides as rows for the model's seed table
(`vr_ragdoll.cpp` / `vr_ad_rigs.inc`), the weights and the poses as commented tables, to the console and
`quakevr/proposed_defaults/rig_<model>_<date>.txt`, as the Pose Studio prints its grips.

## In the game: QC's API

No builtin (the builtin numbers are full): fields the engine reads and writes at each server frame's end, and a QC
function it calls (`QC/vr_rigseq.qc`):

    .string vr_rigseq;       // a request: the sequence's name ("-": stop); taken by the engine (cleared)
    .float vr_rigseq_t0;     // when it was asked for (VR_RigSeq_Play sets it: the start's time)
    .float vr_rigseq_len;    // the engine: its length in seconds once taken (-1: no such sequence for its model)
    .float vr_rigseq_frame;  // the engine: its frame now, each frame it plays (-1: none)
    .void(string seq, string ev, float frame) vr_rigseq_on; // the monster's own handler of its events

    void(entity m, string seq) VR_RigSeq_Play;
    void(entity m) VR_RigSeq_Stop;
    void(string seq, string ev, float frame) VR_RigSeq_Event; // called by the engine, self the monster

Each event reaches `VR_RigSeq_Event` (and so the monster's `vr_rigseq_on`) at the server frame its frame is reached
(within 1/72 s at the fixed frame rate), then `"end"` at its end (frame = its length) or `"stopped"` when cut short
(stopped, or with Hold on, the monster's own frame changed: a pain, a death). With Hold on the engine sets its base
frame when it starts. Every client is told (`QVR_SVC_RIGSEQ`, reliable) and draws it from that time, blended in and
out. `vr_rigseq_play <name> [entity|nearest]` and `vr_rigseq_stop` do the same from the console; `vr_rigseq_status`
lists what plays; `vr_rigseq_debug 1` prints each start, stop and event; `vr_rigseq 0` turns the layer off.

### The proof: the armed grunt's taunt (`vr_agrunt_taunt`, off by default)

An armed grunt seeing a player for the first time (its `th_run`, `vr_ag_hunt`) stands and plays its model's `taunt`
(`quakevr/anims/vrgrunt/taunt.anim2.txt`: 1.6 s, the chest thrown back then forward into a shout, the head nodding, a
dip; its `shout` event its sight sound), facing him, its weapon still in its hands, then comes for him. A model with no
taunt (the enforcer's, for now) goes on at once; a pain cuts it short (its frame changes: `stopped`); 4 seconds at most.

## Tests

- `vr_agrunt_test 80` (`QC/vr_rigseq_test.qc`): a studio sequence played by QC on a frozen armed grunt: its length, its
  two events at their frames' times, its end, its frame field. Needs the sequence `rstest` (10 frames at 10 fps, events
  `fire` at 3, `footstep` at 7) where the files are read: the studio's commands make it (below).
- The studio's commands (each what a window or a handle does; for scripts and headless tests): `vr_rigstudio_select
  <bone> [add]`, `_rotate <x> <y> <z> [world]`, `_move <x> <y> <z>`, `_key`, `_frame <f>`, `_source rest|anim
  <name>|seq <name>`, `_seq_new <name> [frames] [fps] [loop]`, `_seq_event <frame> <name>`, `_seq_set <field> <value>`,
  `_save`, `_revert`, `_undo`, `_redo`, `_weight <vertex> <bone> <w>`, `_vertex <v | first <bone>>` (its weights,
  rest and posed places), `_rest <bone> pivot|end <xyz> | cone|twist|lower|upper <deg> | reset`, `_selverts`,
  `_assign <bone>`, `_pose save|load|mirror`, `_panel <window> 0|1`, `_view mesh|colors|bones|tool|snap|frame|onion|
  proxies ...` (`_view tool posekeys`), `_play [0|1]`, `_respawn`, `_print`, `_status`, `_count`, `_aim [on|show|camera
  0|1 | reset | at <xyz> | rel <forward left up> | select]` (no arguments: where it is and how far off it the weapon
  points), `_posekey [kind|class|pose|phase|follow|part <n>]...` (the window's key, printed); `vr_rigdata_info [model]`,
  `vr_rigdata_reload`.
- `vr_rigstudio_test_subjects` (open the studio first: `-flatscreenmode`; ends on `rigstudio subjects: N passed, M
  failed`): 14 steps: the subject changed through its weapon, two weapons, a flamethrower (its tank), the enforcer, a
  rigged monster, fists, the ogre, the map loaded again, the studio closed and opened here twice: each time exactly one
  subject, its own weapons, records and tank, and the other entities as many as at the first.
- `vr_rigstudio_test_aim [animation] [frame]` (default shoot 1; ends on `rigstudio aim: N passed, M failed`): the shotgun
  grunt aiming off, then at a target level ahead, high left and low right: its barrel's line against the way from its
  muzzle to the target (within 8 degrees), a screenshot of each.
- `vr_rigstudio_test_align [first case] [count]` (ends on `rigstudio align: N passed, M failed`): the grunt and the
  enforcer with the shotgun (Rifle), the nail pistol (Pistol) and the rocket launcher (Launcher) (two of them under
  the Pose Keys tool, one in Shaded display), the grunt with two nail pistols, and the shotgun again with Also Move:
  the barrel line checked on the drawn model (its forward and muzzle through `R_EntityMatrix` of the weapon entity:
  under 0.5 degrees and 0.5 units), the current key's turn(s) turned 10 degrees left and 5 up, Align to Target (drawn
  error under 0.2 degrees; the place untouched, or with Also Move the muzzle no further than turning alone leaves it),
  the line checked again, undone (the key exactly as misaligned), put back; then the line checked every frame for 72
  frames with the shoot animation playing (the grunt's shotgun, the enforcer's two nail pistols), and the aim target
  clicked (selected), dragged 20 up by its handle and undone. Screenshots misaligned and aligned per case, and close
  side and top views of the aligned gun for three. `vr_rigstudio_aimline [0|1]` prints the readout.
- `vr_rigstudio_test_posekeys` (ends on `rigstudio posekeys: N passed, M failed`): the studio's mock mouse drags the
  Pose Keys handles (the off hand's grip offset 2 forward and rolled 15 degrees round the gun's x, the right weapon 4
  forward and 20 degrees round z, the right elbow 4 down, the torso 15 degrees, in Pickup the pelvis 3 down): the key
  changed by that in its space, the drawn part with it (the off hand measured in the gun's frame); undone, the key
  exactly as it was. Screenshots before and after the grip offset's and the weapon's moves. (The torso step times out
  on origin/next too: a known one.)
- `vr_rigstudio_test_offhand [mode]` (open the studio with a gun; ends on `rigstudio offhand: N passed, M failed`): the
  subject's Run key's Off Hand set to `mode` (default 2 Free), held in Run, Aim, Run: free in Run (not held, no cup, 4
  units at least off its grip), on the gun in Aim; each change's off hand followed every frame in its chest's space (how
  long it moves, its largest step a frame: an ease, not a snap); the key put back exactly. Screenshots in each.
- `vr_rigstudio_test_offmodes` (open the studio with a gun: `vr_rigstudio monster_vr_grunt 4` or `29`; ends on
  `rigstudio offmodes: N passed, M failed`): Carry, Aim, Run, Pickup and the Shove's push, each key's Off Hand Auto, On
  the Gun, Free in turn, each settled: On the Gun on it (held or cupping), Free 4+ units off the grip and off where On
  the Gun held it; then the keys' text saved with Carry Free, then On the Gun, taken away and read back (the mode, the
  hand off or on again); every key and the text put back exactly.
- `vr_rigstudio_test_stretch [factor] [push]` (open the studio with a gun, the shotgun grunt: `vr_rigstudio
  monster_vr_grunt 4`; ends on `rigstudio stretch: N passed, M failed`, then `rigstudio stretch: done` after its last
  screenshot): the IK stretch of the subject's kind and class (Pose Studio Data > IK Stretch; default 1.15), the subject
  held in Aim at 1, then at the factor (each settled): the off hand on the fore-end (no slide back), the stretch used
  within the factor, the change eased (no step over a third of the way); with `push`, its Aim key's weapon pushed that
  far forward meanwhile (an arm stretched to its goal); the slider's undo, the setting and the key put back exactly.
- `vr_rigstudio_test_strike` (open the studio with a gun: `vr_rigstudio monster_vr_grunt 4`; ends on `rigstudio strike: N
  passed, M failed`): the shove held by Play: its length from QC (0.56 s) and its keys in order, back on the key after
  one play, each key parked (the hand moving between them), scrubbed between two keys (the hand off both), 0.5x playback
  (the act's time half the game's), the onion's four ghosts taken by Auto Refresh (their hands apart; back on the key),
  the push key's right weapon pushed 30 units out (the IK ghost's gap over 5 units; undone exactly), the fly camera's
  step. Three screenshots: scrubbed, the onion skin, the IK ghost.
- `vr_rigstudio_test_strikekeys` (open the studio with a melee weapon: `vr_rigstudio monster_vr_grunt 13`; ends on
  `rigstudio strikekeys: N passed, M failed`): the Horizontal strike: an in-between added halfway between the wind-up's
  and the blow's keys (the blend at five times and the hand drawn there unchanged), edited (the weapon's goal before the
  IK moves by the edit: QC plays it; the hand may be held by the arm's reach), retimed 0.02 s, set past the blow (kept
  before it; undone), the blow's key retimed and put back (Default Time); by the mock mouse: its diamond dragged (picked,
  retimed, one undo step), Add Key and Remove Key clicked; the text emptied and set again (the key exactly), the dump's row
  named, the act's times unchanged; removed (the blend back exactly), a named key refused, the removal undone, the text put
  back. One screenshot.
- `vr_rigstudio_test_typing` (ends on `rigstudio typing: N passed, M failed`): SDL key, text and mouse events pushed
  through the game's input loop into the fields: a sequence's FPS typed (Ctrl+click, "12.5r", Enter: 12.5, no tool
  change), Ctrl+Z, a typed value cancelled by Escape, the Outliner's search typed (Backspace; the game's keys untouched),
  the console's key opening and closing the console.

## Range of Motion: the authored rig (stage 1 of the grunt rig rebuild)

**View > Range of Motion (authored rig)**, `vr_rigstudio_rom on`, or **Debug > Tools > Rig Studio: Range of Motion
(Authored Rig)**. The grunt's and the enforcer's rig (`vr_rig2.cpp`, `quakevr/rigs/<model>.rig2.txt`, made by
`Misc/quakevr/make_rig2.py`; archive/ROUND22.md, "Grunt rig rebuild, stage 1" .. "The authored rig the only one"): 20 bones
(pelvis, spine, chest, neck, head, clavicles, upper arms, forearms, hands, thighs, shins, feet, the gun), each joint with
its limits (a ball's elliptical swing cone and twist, a hinge's bend from straight) and blended skin weights (up to 4
bones a vertex). Their only rig: the game draws them on it and the Timeline animates it (below: "Animating the authored
rig"). The other monsters keep the rig derived from their frames.

- **The mesh** is drawn on the authored rig (its blended weights; Game display the engine's skinned model, Shaded the
  studio's). *Dual quaternions* (`vr_rig2_dq`) instead of the linear blend. The line under it: the pose's faults as
  `vr_rig2_check` measures them (see-through, flipped, collapsed, sharp folds, stretch), live.
- **The joints**: the list (indented by parent), or a click on a bone in the view; a second click on the picked bone
  drags its limb by its end (held within its limits). The picked joint's limits are drawn: where its bone's end can go
  (magenta: a ball's swing ellipse, a hinge's arc) and its twist's two ends (cyan ticks).
- **Sliders**: Swing X (toward the joint's forward), Swing Y (toward its side), Twist; a hinge's Bend. Each is held
  within the limits (a swing onto its ellipse). **Sweep** plays the joint through each axis and once round its swing's
  edge; **Reset Joint**, **Reset All**, **Random Pose** (every joint within its limits, as a ragdoll's).
- **Joint (rest pose, limits)**: its pivot, end, the limits (and a ball's neutral direction, a hinge's axis), edited
  live; undoable (Ctrl+Z, with every other edit); **Save** writes the rig file (`vr_rigdata_dir` respected), **Reload**
  reads it again.
- Heat colours (Display > colours: the selected bone's weights) show the picked joint's blended weights.
- On the authored rig the held weapons ride its hands: the right on its `weapon` bone, the left on `weapon_l` (or
  `hand_l`), each hand's grip frame as the rest pose's at the weapon's grip offset (the Grip Editor's).
- Commands: `vr_rigstudio_rom [on|off] | joint <j> | set <j> <x> [y] [z] | reset | random [seed] |
  sweep <j> | limit <j> swingx|swingy|twist|range <min> <max> | pivot <j> <x y z> | save | camera <j> [yaw] [pitch]
  [dist] | status | test [weapon]`. `vr_rigstudio_rom test` ends on `rigstudio rom test: N passed, M failed`
  (its save goes to `vr_rigdata_dir`, `rigstudio_test` when unset: never the shipped rig);
  `test weapon` (the weapons on the authored rig's hands, six poses, a screenshot each; a dual-wielding subject tests
  the left hand too) on `rigstudio rom weapon: N passed, M failed`. Both wait for the subject: run them as it opens.
- `vr_rig2_check [model] [detail lines] [joint|random|envelope]` (ends on `rig2 check: N passed, M failed`): every
  joint swept, joint pairs, 1000 random poses; `envelope` prints how far each joint
  turns cleanly from rest, each way alone, beside its limit. `vr_rig2_info`, `vr_rig2_reload`.

## Animating the authored rig

The grunt and the enforcer are drawn on the authored rig, and so is the studio's subject: the Timeline is the authored
rig's. Everything works as on another monster's derived rig; what differs:

- **The bones**: the dope sheet and the outliner list the authored bones (pelvis, spine, chest, neck, head, clavicles,
  upper arms, forearms, hands, thighs, shins, feet, the weapon). Rotate, Move, the IK tool, named poses (load, mirror),
  Auto Key, interpolation, onion skin, copy and paste, Mirror Pose and undo all work on them.
- **Limits**: a key is held within its joint's limits (Range of Motion's: a ball's swing ellipse and twist, a hinge's
  bend), an override's laid on its frame's own turn there; the console says `<bone>: keyed within its joint's limits`
  when it held one. A jointed bone turns about its pivot only: Move keys only the pelvis (the root). Between keys the
  drawn turn is held too (the game does the same).
- **No Rest Pose, Weights or Paint tools** (nor the Properties' Rest Pose, `vr_rigstudio_weight`, `_rest`, `_assign`):
  the authored rig's rest, limits and weights are its `rig2.txt`'s, edited by Range of Motion.
- **Its own files**: `quakevr/rigs/<model>.rig2anim.txt` (header `qvrrig2anim 1`: poses
  and override tracks, no bone overrides or weights: the authored rig's rest and weights are its `rig2.txt`, edited by
  Range of Motion) and `quakevr/anims/<model>/<name>.anim2.txt` (header `qvranim2 1`, otherwise the sequences' format).
  Each key's turn and offset are written **in its bone's own frame**, to 0.001: a ball joint's `x` is Swing X, `y`
  Swing Y, `z` Twist (degrees, as Range of Motion's sliders; exact for one axis alone, a rotation vector when mixed); a
  hinge's `x` is its bend (`y`, `z` across and along it); the pelvis's and the weapon's are the model's axes. Hand-edit
  them as the derived rigs' files (`vr_rigdata_reload`, or the studio's Revert, reads them again).

      qvrrig2anim 1
      model progs/vrgrunt.mdl
      override load
        track chest
          key 3 smooth 15 0 0 0 0 0      # bent 15 degrees forward over load's frame 3
          key 7 smooth 0 -10 3 0 0 0
        end
      end

- **In the game** the authored live drawing (`vr_rig2_game.cpp`) plays them on the frames' authored bone poses, under the
  hit reactions, as the derived rigs' path does: a model's override tracks by its animation group, QC's sequences (`vr_rigseq`
  requests: the taunt, blends in and out, events, Hold, Arms). An armed one: the upper body's hold (`vr_agrunt_upper`)
  keeps the keys' turn of the chest on the hips; an arm keyed (a sequence's Arms, an override track on a
  clavicle, upper arm, forearm or hand) hands its arms to the keys (the arm bones as keyed, its hand targets from the hand
  bones, the weapons on its hands: the right on the weapon bone), else the arms' IK as before. A ragdoll starts from the
  pose drawn. The enforcer gets the same (all of it is per model).

**How to animate the authored rig, step by step**: load a map; Debug > Tools > Rig Studio
(flat screen); the Timeline: pick an animation (an override of the grunt's own: `load`, `shoot`...) or a sequence (New:
its length, fps, loop; events, Hold, Arms in its properties); pick a bone, Rotate (R) or Move (G) it: Auto Key keys it
at the frame (I by hand); scrub, play, onion skin; File > Save writes `rig2anim.txt` / `anim2.txt`. The
game draws the edits at once (no save needed to see them on grunts in the map). QC plays a sequence with
`VR_RigSeq_Play(monster, "name")` or `vr_rigseq_play <name> nearest`.

Tests: `vr_rigstudio_test_rig2anim` (open the studio first; ends on `rigstudio rig2anim: N passed, M failed`: the
dope sheet's bones the authored rig's, `load`'s chest and right upper arm keyed at frames 3 and 7, a forearm bent past its
hinge held and undone, Mirror Pose and undo, saved and read back; it writes the subject's files: use `vr_rigdata_dir
rigstudio_test`), then `vr_agrunt_test 82` (`vrtesthall`; those keys measured on a live armed grunt held at
load's frames 3 and 7: each keyed bone drawn against its key, `vr_rig2anim_check`; ends on `rig2anim check: N passed, M
failed`). `vr_agrunt_test 81` checks the taunt's shout event (0.6 s) and end (1.6 s).

### Shared poses (`poses_from`; agent/adrigshare, 2026-11-27)

Two authored rigs with the same bones can share one set of the studio's data: named poses, override tracks and
sequences. A `poses_from <model>` line in a rig's `rig2.txt` (after the header comments; `make_rig2.py`'s config key
`poses_from` writes it) makes that model's files its own: `rigdata::filesBase` gives the named model's base for every
read and write (`rigs/<that>.rig2anim.txt`, `anims/<that>/`). It is used only while both rigs have the same bones (count,
names, parents, joint types: `rig2::sameBones`; their pivots, limits and weights may differ); otherwise the console says
`poses_from ...: not the same bones ...: its own poses` and the model keeps its own files. One level: the named model's
own `poses_from` is not followed. The keys are written in each bone's own frame (a ball's Swing X / Swing Y / Twist, a
hinge's bend), so the same numbers turn the same joints on either rig, each about its own pivots and axes.

- **Today**: no rig uses it. AD's crossbow knight said `poses_from progs/vrdguard.mdl` until unsharead (2026-12-03, his
  words: "completely make the two humanoid rigs/poses separate"): his files are his own now (`vrdcrossbow.rig2anim.txt`,
  `anims/vrdcrossbow/`, copied from the death guard's as they were), as are his pose keys, grips and IK stretch (the
  Pose Studio Data's kinds AD Death Guard and AD Crossbow Knight). `vr_rigdata_share_test` checks the two stay apart.
- **In the studio** the menu bar says `poses shared with <the others> (files: <base>)` beside the subject (on the death
  guard: "vrdcrossbow"; on the crossbow knight: "vrdguard"). Save on either writes the shared files (their `model`
  line the master's). An edit is published to the other models on those files at once (`rigdata::publish`: written on
  the subject's rig, read on theirs), unsaved too; a model first drawn later takes the data a sharer has; Revert reads
  the files again for all of them.
- The armed humanoids' pose keys and grips (the Pose Studio Data window) are another matter: per kind, and both these
  rows take the knight's kind already (`poseKind` 2, ROUND26 adknights).
- Test: `vr_rigdata_share_test [keep]` (needs AD mounted: `vr_campaign_native ad;map e1m1;vr_rigdata_share_test`; ends
  on `rigdata share: N passed, M failed`; its own folder `rigstudio_test_share`, put back after): which files each uses
  and who shares them, the bones' guard (a joint changed: not shared), an edit on the crossbow knight on the death guard
  at once, saved to the death guard's file and read again by both, an edit on the death guard on the crossbow knight.
  `keep` then leaves a pose on both (each animation of the death guard's: the head turned 40, the chest bent 20)
  for a look; `vr_rigdata_reload` clears it.

## Limits and rough edges

- In the game a vertex is drawn by one bone (its heaviest), except an armed humanoid's arm skin, whose blend is its
  own: the studio's blended weights show only in the studio's mesh (Shaded, X-Ray).
- The rig's bone overrides and weights take effect when the rig is derived: the next start of the game.
- A bone's parent is shown, not edited (the rig's tree is the seed table's).
- The IK tool solves two-bone chains (a hinge on a ball joint: the arms, the legs) in the plane the elbow is in; the
  joints' limits are shown, not enforced while posing. The game's arm IK (vr_agarms) keeps its own shoulder limits
  (`vr_agarms_limits`): with an armed humanoid's upper arm selected and Limits on, its clavicle (yellow, from its pivot
  near the neck to the joint) and the cone its upper arm keeps within (magenta, `vr_agarms_shoulder_cone`; dimmed when
  off) are drawn besides the ragdoll's cone.
- The studio's mesh is drawn with ImGui's lists (sorted by depth, no depth buffer): a few crossing triangles may show
  through at the X-Ray's edges.

## Posing helpers (rigqol, 2026-11-30)

vr_rigstudio_qol.cpp; his words: "Anything that could speed up the process would be greatly appreciated".
- **Overlays follow the pose**: with the Pose Keys tool the bones, picks, IK chains and proxies are drawn from the skeleton
  the game drew (an authored rig's bones as vr_rig2_game.cpp drew them; else vr_animsmooth's rows with the arms' solved
  bones), not the studio's rest or animation pose (`drawnSkeleton`).
- **Class and Kind pickers** (Pose Studio Data): choosing a class gives the subject that class's most common weapon (Rifle
  the shotgun, Pistol the nail pistol, Shoulder Launcher the rocket launcher, Sword the sword, Axe the axe, Hammer
  Mjolnir (where the kind's Weapon Hold for it is one hand), Two-Handed Melee the super
  axe, Saw the chainsaw, Two Guns two nail pistols, Two Melee two axes, Fists none; the next one the kind holds when it
  holds no such weapon); choosing a kind respawns the subject as that kind, its class kept. The Subject menu follows.
- **Shortcuts** (the 3D view): `[` / `]` class, Shift+`[` / `]` kind, `,` / `.` key (pose and a strike's phases); Pose
  Keys with a part picked: Alt+arrows nudge left/right/up/down, Alt+Page Up/Down forward/back (0.5 units; Shift 2.5,
  Ctrl 0.1); the window's fields take typed values (Ctrl+click or double-click).
- **Modal G / R** (Pose Keys, a part picked; else G and R pick the tools as before): the part follows the mouse (G: in the
  view's plane; R: round its centre); X, Y, Z lock the world's axis, the same key again the key space's (local), a third
  time free; typed numbers (units or degrees, `-` the sign, Backspace) set it exactly along the axis; Ctrl snaps (1 unit,
  15 degrees); left click or Enter keeps it (one undo step), Esc or right click puts it back.
- **Views**: numpad 5 ortho (fov 10 from far off; the room hidden meanwhile), numpad . frames the picked part (F too), numpad
  / isolates the subject (the room hidden); View menu.
- **Window > Problems**: every kind x class x key with an issue (a hand out of reach, a hand in the body, a wrist at its
  limit, the off hand off its second grip, the aim off target, the barrel through the head), Go on each (the subject made
  that kind and class, the key picked); the subject's key and the Compare grid's refresh live; Scan All / Scan This Class
  hold every key on every kind (the grid) and list them (`rigqol row:` lines on the console). The elbow's pole is not a
  fault (45-140 degrees off it on every shipped key), so it is not listed. Triage (rigauto2): **one row per key you would
  edit** (`agpose::sourceCode`: a shared Pickup or Cast, a shared Dazzle Shield, a gun category on its rifle's key listed
  once, with the classes measured on it); the Cast only on the death knight; an off hand that lets go of its second grip
  (out of reach: the hold's own way) listed apart under **Let Go**, not as a problem; each row **big / small / cosmetic**
  (Debug > Tunables `vr_rigqol_small_u` 1, `vr_rigqol_big_u` 2 units; `vr_rigqol_small_deg` 8, `vr_rigqol_big_deg` 15;
  `vr_rigqol_big_grip` 4), only big shown unless **Small** / **Cosmetic** are ticked; sorted stances (Carry, Aim, Run),
  then strikes, then rare poses (Bayonet, Shove, Pickup, Cast, Dazzle); filters by kind, class, issue, pose group; a
  summary line ("N big problems: a in stances, b in strikes, c in rare poses; ...").
  **Auto-Fix** (rigauto2) moves each hand by its own miss as solved: a held weapon to where the solve drew it (its
  reach, the body's push and, at a wrist's limit, its turn: Right/Left Place and Turn), a 0.3-unit margin further; the
  off hand on a second grip by its Grip Place (back along the gun by its slide, in by its reach; never the main gun); a
  fist or bare hand by its reach and push. Rounds of 24 settled frames until its issues are gone, no better, or 6
  rounds; a move past `vr_rigqol_fix_most_u` 24 units or `vr_rigqol_fix_most_deg` 40 degrees puts the key back ("needs
  hand work"). It edits the row's key (the shared or fallback one) unless **This Class Only** (a shared pose's override,
  a gun category's own key). **Fix** on a row and **Auto-Fix This Key**: kept, one undo step. **Fix All Big in View**:
  every big row shown, a preview (each key put back when done, a before/after table), **Apply** (one undo step) or
  **Discard**. A gun category with no key of its own now takes its rifle's key as it is (an archived edit too, as the
  ship's promotion would lay it on). Console: `vr_rigstudio_qol fixbig [apply] | apply | discard | summary | measure
  | filter <what> <n> | problems 0|1 | afterscan <a,b,c>`; `measure` scans, fixes every big key (kept), scans again and
  prints `rigqol summary before/after:` then `rigqol measure: done`. Test: `vr_rigstudio_test_autofix` (Debug > Tests >
  Rig Studio: Problems Triage and Auto-Fix Test; ends on `rigstudio_autofix: N passed, M failed`).
- **Window > Compare**: every other armed kind in a row beside the subject, each with the class's weapon, held in the same
  key, labelled with its kind and issues.
- **Scans and their humanoids** (rigposes, 2026-12-12): **Scan This Humanoid** scans the subject's kind alone (every
  class it holds, every pose and phase; one humanoid of its kind beside it), the other kinds' rows kept; a scan shows a
  progress bar and **Stop** (what it measured stays listed). The humanoids a scan or the Compare window stands beside
  the subject go when the scan ends or is stopped, the Compare window closes, the studio closes, the map changes or a
  save is loaded; a save never holds them (they go before it is written and stand again after), and a studio's
  stand-in found in a map (a save's subject, one left by an earlier studio) is removed when the studio stages its
  subject or a save is loaded (`sweepStrays`: a monster never hurt with the studio's aim fields set). A scan's verdict
  and the subject's live one are given by one rule (`judgeFeed`): the measure once it stands still for 6 frames, else
  the worst over 62 frames (the run's bob); each grid humanoid aims at its own target (the aim target moved as far as
  it stands from the subject); **Go** pauses a strike's timeline on the row's key, and the subject's row is not
  refreshed while its timeline plays or is scrubbed off the key. The aim off target is measured on the subject alone
  (never a scan's). Console: `vr_rigstudio_qol scankind | scancancel | gocheck | standins`; `gocheck` opens every
  listed row as Go does and prints `rigqol gocheck: N rows, S same, V vanished, C changed, U never held`. Test:
  `vr_rigstudio_test_grid` (Debug > Tests > Rig Studio: Scan and Compare Humanoids Gone Test; ends on
  `rigstudio_grid: N passed, M failed`).
- **Window > Ghost**: Capture shows the source's key for a moment and keeps its arms as a faint skeleton over the subject
  (Shipped Default, Before Last Edit, Previous Key, Another Kind); J (or A/B) shows the ghost's key on the subject instead.
- **Window > Undo History** (click an entry: undone or redone to there) and **Snapshots** (every key, grip and IK stretch
  under a name, quakevr/rigstudio_snapshots.txt; Restore is one undo step).
- Console: `vr_rigstudio_qol scan|autofix|ghost|ab|grid|ortho|isolate|step|class|nudge|snapshot`. Test:
  `vr_rigstudio_test_qol` (Debug > Tests > Rig Studio: Posing Helpers Test; open the studio on the shotgun grunt, flat
  screen; ends on `rigstudio_qol: N passed, M failed`).
- **Sword, Axe, Hammer** (rigsplit, 2026-12-13; ROUND28.md "rigsplit"): one-handed melee is three classes, by the weapon's
  readable-swing class (`meleetell::weaponClass`; `agpose::Sword` 23, `Axe` 24, `Hammer` 25). Sword: the swords, the
  crowbar, the daggers (every blade that is not heavy). Axe: the axe, AD's shadow axe, and the heavy blades held in one
  hand (the super axe, the phantom's sword). Hammer: Mjolnir, AD's hammer and mace. Each class reads the old One-Handed
  Melee keys (class 2: shipped rows, archived keys, snapshots, the IK stretch, a Pickup override) wherever it has no
  key of its own (`agpose::meleeOf`), so nothing moved; an edit makes that one key the class's own. Their **Ready** key
  is the whole pose: its Right Hand Place and Turn hold the class's guard (the Swing Keys' Guard: `agpose::guardFold`),
  measured from one plain ready place all three share, so a Ready copied from one class to another is the same drawn
  hand and blade. The game still adds the key to the guard it lays itself (`agpose::engineKey` takes the guard off:
  the swings' arcs, tells and parries are where they were). The Guard sliders are gone (they were 1). Test:
  `vr_agrunt_pose_split_test` (Debug > Tests > Armed Humanoids: Sword, Axe, Hammer Keys Test). Two-Handed Melee and Two
  Melee Weapons still stand on the guard of the weapon held (one class, weapons of three guards): their Ready key is
  added to it as before.
- The Class picker (and `vr_rigstudio_qol class <n>`, the [ ] steps, Jump to, the Compare grid) gives the subject a weapon
  of the class by QC's own rule (VR_AGK_Class: a melee weapon is a pole weapon when its model's slot has Other Hand
  Anywhere 3, the spear by default): each class's preferred list first (Pole Weapon: the spear), then any weapon of the
  catalogue the kind holds in that class. Test: `vr_rigstudio_test_classes [kind]` (Debug > Tests > Rig Studio: Class
  Picker Test): every kind's every class entry posed in it or said to hold none; ends on `rigstudio_classes: N passed, M
  failed` (rigspear).

## Copy Pose (rigcopy, 2026-12-13)

`vr_rigstudio_copy.cpp`; ROUND28.md "rigcopy". **Window > Copy Pose**, or **Copy Pose...** beside Reset This Pose in
Pose Studio Data: an armed humanoid's pose keys copied to other weapon classes and other humanoids.
- **From**: the pose on screen (From what is on screen: the Pose Studio Data's kind, class, pose and key), or picked in
  the window.
- **What**: This pose (a strike: its three keys, and with Strike times its in-between keys and every key's place in the
  act), This key only, Every pose of the class (the poses the target class has too; a key shared by more than the
  class, the shared Pickup or a Dazzle Shield of classes held alike, is left alone; with IK stretch the class's stretch).
  **Parts**: Right arm (Right Place and Turn, the right elbow's pole), Left arm, off hand (Left Place and Turn, the left
  elbow's pole, the grip offset, Off Hand), Torso, Strike times. **Mirrored** (Fists, Two Guns, Two Melee Weapons: left
  and right swapped, `agpose::mirrored`; ticking the From cell itself mirrors the pose in place).
- **To**: a grid, a row per humanoid and a column per weapon class (built from `agpose::classOrder`: a new class is a new
  column). A cell is empty where the humanoid holds no weapon of the class, `-` where the class has no such pose. **All
  one-handed melee** ticks Sword, Axe and Hammer of the From humanoid, **This class on every humanoid** the From class's
  column. A cell in **amber** holds keys you tuned (`agpose::tuned`: a key changed in your config and not shipped yet):
  they are **kept** unless **Replace the keys I tuned** is ticked (the box counts them). A small **dot** in a cell's
  corner: the target has a shipped pose of its own (`agpose::shippedOwn`: a row of that very code, not one read from
  another kind's rows, a rifle's or the old One-Handed Melee's); a copy **replaces** it, and Undo brings it back.
  Beside Apply the window says what it will do before it does it: "Changes 14 keys, keeps 2 you tuned".
- **On the same humanoid** the numbers are copied as they are (Sword, Axe and Hammer's Ready is the whole drawn pose,
  rigsplit, so it is the same hand and blade). **Between humanoids** the copy is **Fitted by eye** (or Same numbers): the
  source and the targets stand beside the subject (`qolStandIns`, the Compare grid's row), each key is held on them,
  settled, and the target's key is corrected from what is drawn, up to four rounds: the weapon turned as the source's
  (model space, so an aim stays on its line), the hand at the source's place from its shoulders, carried to the target's
  body (`copyCarried`: between the shoulders by the shoulders' width, past them and forward, up and down by the arm's
  length), the elbows' poles and the torso's turn as they are. A hand the target's body holds off that place (out of
  reach, pushed out of its chest) is not chased: the key ends where the hand is drawn (as Auto-Fix moves it), so the copy
  leaves no hand "in the body". An off hand on the gun follows the gun (its grip offset is copied as numbers). Pickup and
  the Dazzle Shield are copied as numbers (their places are the floor's and the shield's, not the shoulders').
- **Preview**: the copy is laid on and the source ("from:") and up to seven targets stand side by side, held in the key
  copied (arrows: the other keys; Next humanoids: more than seven); a table lists per target the keys copied, kept, and
  how far the drawn weapon (degrees) and hand (units) are off the source's. While they stand the view shows the whole
  row from the front, in the part of the screen the window and the side panels leave free (`copyFrameRow`; framed
  once per row, again if the window is moved and you have not looked about since); your view is put back when they
  go (Apply, Discard). The window opens at the left, 640 wide: every class column and the preview's rows in sight on
  a 1080 lines screen. **Apply** keeps it as **one undo step**
  (keys and IK stretch); **Discard**, closing the window or the studio, a map change put everything back. Apply without
  a preview runs the copy and keeps it.
- **Ctrl+C / Ctrl+V** with the Pose Keys tool: the key on screen copied; pasted on the key on screen (one undo step):
  on the same humanoid its numbers as copied, on another humanoid the same pose by eye (from the source as it is now),
  another pose of another humanoid by its numbers, fitted. The Edit menu's bone clipboard is now named Copy / Paste
  Bones' Pose.
- Console: `vr_rigstudio_copy show | from <kind> <class> <pose> [phase] | screen | what <0 key|1 pose|2 class> | parts
  <1 right + 2 left + 4 torso + 8 times + 16 stretch> | mirror | replace | how <0 eye|1 numbers|2 old fit> | to <kind>
  <class> [0|1] | to none|onehanded|everykind | preview | apply | discard | copy | paste | debug | measure [classes]`;
  a copy prints `rigcopy cell:` lines and `rigcopy done:`. `measure` copies every pose of the classes given (the rifle,
  the pistol, the sword, two-handed melee and the fists by default) from every humanoid to every other, by eye and by
  the old fit (Copy to the other kind's `fitKey`), holds each result and prints `rigcopy measure:` lines (the weapon's
  angle and the hand's place off the source's, mean and most), nothing kept.
- Test: `vr_rigstudio_test_copy` (Debug > Tests > Rig Studio: Copy Pose Test; the studio open on a shotgun grunt, flat
  screen; ends on `rigstudio_copy: N passed, M failed`; your keys are put back). Scene: `rigstudio_copy_pose`.
- Not in the VR Pose Studio (POSE_PARITY.md: n/a rows; it keeps Copy to the other kind).

## Off-Hand Grip (riggrip, 2026-12-13)

`vr_agoffgrip.hpp`; ROUND28.md "riggrip". Which of a weapon's two-handed hotspots (Weapon Offsets: each Grip with a zone
and each Cup, in their order) an armed humanoid's off hand holds. Auto is the first.

- **Pose Studio Data > Off Hand > Off-Hand Grip** (shown when the subject's weapon has more than one): Auto (1), 1, 2 ...
  The pick is the humanoid kind's for that weapon, in every pose. **This pose only**: the pose on screen gets its own
  (Carry, Ready / Aim, Pickup, Cast; Run follows Carry's, a strike the Ready's), said in amber.
- **Pose Keys tool**: the hotspots are squares on the gun, the held one filled green; click another to hold it.
- **Left Grip Place / Turn** belong to the hotspot held: on another than the first they start at zero and are kept
  apart (per key, weapon and hotspot); the first one's values are never touched meanwhile.
- A pick the weapon no longer has: Auto, and the window says so.
- Saved in `vr_agrunt_offgrips`; undo, Snapshots, Print and Copy Pose (Off-hand grip) take it. The game, other
  players and the VR Pose Studio draw the same (the server tells the hotspot with each pose).
- Console: `vr_rigstudio_grip [<n, 0 Auto> | pose <n, -1 none> | aim | list]`; `vr_agrunt_offgrip` (the entries).
- Test: `vr_rigstudio_test_grip` (ends on `rigstudio_grip: N passed, M failed`). Scene: `rigstudio_offhand_grip`.
- Not in the VR Pose Studio yet (POSE_PARITY.md: n/a rows).
