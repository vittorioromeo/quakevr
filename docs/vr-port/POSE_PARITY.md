# Pose Studio parity: the flat Rig Studio's features in VR (posepar, 2026-12-03)

His note (vrragtriggers 2026-12-02 17:20): "The VR pose studio should have feature parity with the flat screen rig
studio ... everything that's available on the IMGUI UI on the flat screen rig studio should also in some way be
available on the VR pose studio so that I can do many of the changes that I need directly in VR."

The flat Rig Studio (`vr_rigstudio`, docs/vr-port/RIGSTUDIO.md) is an ImGui tool; the VR Pose Studio
(`vr_posestudio`, Debug menu, `Quake/vr/vr_posestudio.cpp`) is grab-and-place with a panel of buttons. Both edit the
same data: the grips (`vr_agrunt_grips`, `aggrip`), the pose keys (`vr_agrunt_poses`, `agpose`), the IK stretch
(`vr_agrunt_ik_stretch`), the take's chest bends (`vr_agrunt_take_bend`, `_kneel`); a change in one shows in the other at
once and both print the same code (`vr_agrunt_pose_dump`, `vr_agrunt_grip_dump`).

## The VR panel's pages

The bottom row on every page: **Page** (opens the **Pages** index: every page by name, touch one to open it; there the
button says Back and returns to the page you came from; `vr_posestudio_page <name>`; posepar3), **Print** (the
pose keys and grips as code, the console), **Redo**. Undo (B/Y, the Pose page) and Redo cover every edit below,
Cancel puts all of it back. A run of presses on one value is one undo step.

- **Pose**: the grab-and-place panel as before (Scope, Undo, Reset Grips, Frozen, Cancel, Done, < Pose >, < Key >,
  Play, Reset Pose, Weapon: Pose / Grip, Copy > the other kind, Grab: set, Live and its tape, Make / Remove Override).
- **Grips** (the Pose Studio Data window's Grips tab): Hand (Main, Off (dual), Second), Every Weapon / This Weapon (the
  same scope as the Pose page's), Reset Grip; Place X / Y / Z and Pitch / Yaw / Roll, each `[-] value [+]`; touching a
  value cycles its step (0.05, 0.25, 1, 5 units; 0.25, 1, 5, 15 degrees).
- **Keys** (its Pose Keys tab): < Part > (Right Place, Right Turn, Left Place, Left Turn, the elbow poles, Torso Turn,
  with a single gun Left Grip Place / Turn, on the Dazzle pose its Shield Extra; in Pickup the legs' six parts and Chest
  Bend: X standing, Y kneeling), X / Y / Z `[-] value [+]`, `[-] IK Stretch [+]` (the stretch used now in the hint),
  Off Hand (Auto, On Gun, Free), Reset Part (the shipped value), Key >, < Pose, Make / Remove Override, Pose >. The key
  is the subject's own: its kind, class, the pose shown and (a strike) the key shown.
- **Snapshots** (the Snapshots window): Save New (named by its time), < Newer / Older >, six rows of the name,
  Restore (one undo step), Forget; the same file as the Rig Studio's (`quakevr/rigstudio_snapshots.txt`).
- **Subject** (the menu bar's Subject menu; posepar2, `Quake/vr/vr_posepages.cpp`): < Kind >, < Right > (Fists first),
  < Left > (None first; what pairs with the right), Bayonet (As Spawned, On, Off: kept on its one gun), Armour (None,
  Green, Yellow, Red: live), Respawn (the subject removed with what it owns and made again where it stood, as picked),
  < Piece > and the piece's On / Off, All Pieces, No Pieces, From Subject (the picks read from the subject again). A
  kind or weapon pick makes the subject again at once, as the flat studio's menu does (posepar3). The picks follow the
  subject you walk up to.
- **Aim** (Tools > Aim Target, Align to Target, the Dazzle Shield's Live and Subject Aims): Aim (the subject aims at the
  target in every aimed pose: QC's `.vr_rs_aim`, as the flat studio's subject; on by default as the flat studio's, the
  target put ahead of each subject walked up to), Show (its box), Aim Pose, Put at Off
  Hand, Follow (Nothing, Off Hand, Head: the flat At Camera), Reset (ahead), Align to Target (the flat studio's own
  solver on the Aim key, one undo step; it shows the Aim pose first), Also Move, Dazzle Live (the Dazzle pose rising
  and falling), Right / Left (the barrel's yaw and pitch off the target), Step, and X / Y / Z `[-] value [+]`.
- **Strike** (the Pose Studio Data window's strike keys): < Strike >, < Key > (the act's keys in order, the in-betweens
  too: the other pages edit the key shown), `[-] Place [+]` (the key's place in its act, by 1, 5 or 25% of a phase),
  Default Time, Add Key After (an in-between halfway to the next key, set to the keys' blend there: by places, the
  phases' lengths taken as equal), Remove Key, |< First Key, Last Key >|.
- **Compare** (rigqol's Compare and Ghost, the strike tools' IK ghost and onion skin; posepar3,
  `Quake/vr/vr_posecompare.cpp`): Compare (every other kind that holds the class spawned beside the subject, facing
  as it does, held in the key shown and aimed as it is; never taken as the subject; Their Problems counted), < Source >
  (Shipped, Before Last Edit, Previous Key, Another Kind) and < Ghost Kind >, Capture (the source's key shown a moment,
  its arms kept: a green skeleton), Show, A/B (the subject shows the ghost's key), IK Ghost: Right / Left (each hand's
  set place, a line to it from the solved hand, the gap in units), Onion Skin (a strike's keys taken in turn, settled,
  drawn as skeletons: warm before the key shown, cool after), Each Way (1-3 keys), Refresh (`*` after an edit).
- **Problems** (rigqol's Problems window): Scan All, Scan This Class (the grid of every kind held in each key in turn,
  settled, measured; rows printed at the end), Stop, Auto-Fix This Key (the flat studio's rounds, one undo step),
  Clear, four rows at a time (kind, class, pose and key; the issues; Go: that key shown, the subject made again as
  that kind first when it is another), < Newer / Older >.
- **Motion** (the Range of Motion window; `Quake/vr/vr_posemotion.cpp`): Motion (the subject drawn on its model's
  authored rig, posed by the page; its bones drawn as lines, the joint picked bright), Dual Quaternions, < Joint >
  (the joints that move), Random Pose, Reset All, Sweep, Reset Joint, Show Limits (the joint's range as lines from its
  pivot), the faults (vr_rig2_check's measures), < Value > (the pose's angles, then the limits, Neutral or Axis,
  Pivot, End) with `[-] [+]` and its step, Save (writes quakevr/rigs/<model>.rig2.txt), Reload, Follow Hand (the
  joint aims at your off hand within its limits: the window's limb drag).
- **Helpers** (rigqol's Problems and Undo History): Problems (the subject's key as it stands: the count; touch it for
  the list; Print Problems), the undo steps newest first (what each changed, how long ago; < Newer / Older >), Back to
  Here (undone to before that step; Redo brings them back).
- **View** (the Tools window's Layers): Arms on Weapons, Legs (kneel), Upper Body Held, Smoothing, Hit Reactions (each
  put back as it was when you leave), Frozen.

Test: `vr_scenario posestudio_pages; vr_posestudio_test_pages` (ends on `posestudio pages: N passed, M failed`).
The pages after Snapshots: `vr_scenario posestudio_pages; vr_posestudio_test_pages2` (frame-driven: the respawn, the
aim and Align answered by the game; ends on `posestudio pages2: N passed, M failed`).
Compare and Problems: `vr_scenario posestudio_pages; vr_posestudio_test_pages3` (`shots`: screenshots too; ends on
`posestudio pages3: N passed, M failed`). Motion: `vr_scenario posestudio_pages; vr_posestudio_test_motion` (ends on
`posestudio motion: N passed, M failed`).

## The check: qvr_checks pose_parity

`build/qvr_checks/qvr_checks.exe pose_parity` (in `all`, so in the build) reads every ImGui widget of the flat Rig
Studio (`Quake/vr/vr_rigstudio*.cpp`: windows, menus, tabs, headers, buttons, checkboxes, sliders, drags, combos,
fields; the first string literal of its label, up to `##`) and this table. It fails when:
- a flat widget's label has no row here (a new flat feature: give it a VR counterpart, or a row saying why not);
- a row names no flat widget any more (remove it);
- a **VR** row's first `code` token is not in the VR studio's sources (`Quake/vr/vr_pose*.cpp`);
- an **n/a** row gives no reason;
- the **gap** rows are more than the gap ceiling below (a new gap is a new feature without VR: lower the ceiling as
  gaps close; raising it is a decision for him).

Status: **VR** it has a VR counterpart; **n/a** it has no meaning in VR (the desk camera, ImGui itself); **gap** not in
VR yet. A label several widgets share has one row (Where lists them; the text says which part is a gap).

Gap ceiling: 70

## The table

| Flat feature (its label) | Where (flat) | VR | The VR counterpart, or why not |
|---|---|---|---|
| < | Pose Studio Data (a strike: keys, timeline, ghosts); Timeline | VR | `< Frame` the Live tape's < Frame, < 0.5 s |
| > | Pose Studio Data (a strike: keys, timeline, ghosts); Timeline | VR | `Frame >` the Live tape's Frame >, 0.5 s > |
| >\| | Timeline | VR | `Last Key` the Strike page's Last Key >\| (the act's last key: its end) |
| A/B (J) | Ghost | VR | `A/B: ` the Compare page's A/B (the subject shows the captured ghost's key instead of its own while on) |
| Add at %d | Sequence | gap | sequence authoring (bones keyed over time) |
| Add Key at Playhead | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Add Key After` the Strike page's Add Key After (an in-between halfway to the next key) |
| Aim | Tools | VR | `Aim: On` the Aim page's Aim (the subject aims at the target, QC .vr_rs_aim as the flat subject) |
| Aim Lines | Tools | VR | `aimError` the Aim page's Right / Left readouts (the barrel's yaw and pitch off the target; no lines drawn) |
| Aim Target | Tools | VR | `Put at Off Hand` the Aim page: the target (a red box), Put at Off Hand, Follow, Reset, X / Y / Z [-] [+] |
| Aligning... | Tools > Aim Target (aim lines) | VR | `Aligning...` the Aim page's Align to Target while it runs |
| All Pieces | menu bar | VR | `All Pieces` the Subject page's All Pieces (live on the subject) |
| Also Move | Tools > Aim Target (aim lines) | VR | `Also Move: ` the Aim page's Also Move |
| Angles | Pose Studio Data | VR | `Pitch` the Grips page's Pitch / Yaw / Roll |
| Apply | Tools | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Armour | menu bar | VR | `Armour: ` the Subject page's Armour (None, Green, Yellow, Red: live) and < Piece > with a piece's On / Off |
| Arms | Sequence | gap | sequence authoring (bones keyed over time) |
| Arms on Weapons (agarms IK) | Tools | VR | `Arms on Weapons` the View page |
| Assign to Bone | Tools | gap | weight painting |
| At Camera | Tools | VR | `Follow: Head` the Aim page's Follow: Head (or Off Hand: it follows the hand) |
| Auto Key | Tools | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Auto-Fix This Key | Problems | VR | `Auto-Fix This Key` the Problems page's Auto-Fix This Key (the flat studio's rounds on the shown key, one undo step) |
| Axis | Range of Motion | VR | `Axis X` the Motion page's values: a hinge's Axis X / Y / Z |
| Back | menu bar | n/a | the desk camera: in VR your head and feet are the camera |
| Base Frame | Sequence | gap | sequence authoring (bones keyed over time) |
| Bayonet | menu bar | VR | `Bayonet: ` the Subject page's Bayonet (As Spawned, On, Off: kept on its one gun) |
| Bend | Range of Motion | VR | `"Bend"` the Motion page's values: a hinge's Bend (the pose) |
| Bend min/max | Range of Motion | VR | `Bend min` the Motion page's values: Bend min, Bend max |
| Blend In | Sequence | gap | sequence authoring (bones keyed over time) |
| Blend Out | Sequence | gap | sequence authoring (bones keyed over time) |
| Bones | Tools | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Bottom | menu bar | n/a | the desk camera: in VR your head and feet are the camera |
| Brush | Tools | gap | weight painting |
| By Bone | Tools | gap | weight painting |
| Capture | Ghost | VR | `Capture` the Compare page's Capture (the source's key shown a moment, its arms kept as a skeleton) |
| Chest Bend (standing, kneeling) | Pose Studio Data | VR | `Chest Bend` the Keys page in Pickup: X standing, Y kneeling |
| Class | Pose Studio Data | VR | `walk up to an armed grunt` the subject's class (Debug > Pose Line-up: one humanoid per class) |
| Clear | Problems; Properties | gap | Problems > Clear: the Problems page's Clear; a bone's unkeyed pose cleared (Properties): bone-level authoring, a gap |
| Clear Pose Changes (not keyed) | menu bar | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Close Studio | menu bar | VR | `Done` Done / Cancel (the menu button: Done) |
| Colours | Tools | gap | weight painting |
| Compare | Compare; View menu | VR | `Compare: ` the Compare page (every other kind holding the class beside the subject, in its key, their problems counted) |
| Cone | Properties | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Controls | menu bar | VR | `button: touch it` the hint text over the panel |
| Copy | Tools | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Copy Pose | menu bar | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Count Entities (console) | menu bar | n/a | a console diagnostic (vr_rigstudio_count) |
| Dazzle Shield | Pose Studio Data (Dazzle Shield) | VR | `Shield Extra` the Keys page on the Dazzle pose (its parts, its extra) |
| Default Time | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Default Time` the Strike page's Default Time (a named key on its own place) |
| Display | Tools | gap | the studio mesh's display modes (VR draws the game's model and the parts' boxes) |
| Dual quaternions | Range of Motion | VR | `Dual Quaternions: ` the Motion page's Dual Quaternions (vr_rig2_dq) |
| Duplicate | Sequence | gap | sequence authoring (bones keyed over time) |
| Each Way | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Each Way: ` the Compare page's onion skin: 1-3 keys each way (warm before, cool after) |
| Edit | menu bar | VR | `Undo` Undo (B/Y, the Pose page), Redo (the bottom row) |
| End | Range of Motion; Properties | gap | Range of Motion > End: the Motion page's End X / Y / Z; Properties > End (a studio bone's): bone-level authoring, a gap |
| Events (QC's VR_RigSeq_Event) | Sequence | gap | sequence authoring (bones keyed over time) |
| Every Kind Beside the Subject | Compare | VR | `Compare: On` the Compare page's Compare: On (the grid beside the subject, facing as it does) |
| Every Weapon (the kind's global) | Pose Studio Data | VR | `Every Weapon` the Grips page (and the Pose page's scope) |
| File | menu bar | VR | `Done` Done keeps (and prints, writes quakevr/proposed_defaults/), Cancel puts back |
| Fists | menu bar | VR | `Fists` the Subject page's < Right > (Fists first) |
| Fly Speed | Preferences | n/a | the desk camera: in VR your head and feet are the camera |
| Follow the Subject | Pose Studio Data | VR | `walk up to an armed grunt` always: the pages edit the subject's own kind, class and pose |
| Forget | Snapshots | VR | `Forget` the Snapshots page |
| FPS | Sequence | gap | sequence authoring (bones keyed over time) |
| Frame Selection | menu bar | n/a | the desk camera: in VR your head and feet are the camera |
| Frame the Picked Part | View menu | n/a | the desk camera: in VR your head and feet are the camera |
| Frames | Sequence | gap | sequence authoring (bones keyed over time) |
| Front | menu bar | n/a | the desk camera: in VR your head and feet are the camera |
| Ghost | Ghost; View menu | VR | `Ghost: ` the Compare page's Ghost (Source, Ghost Kind, Capture, Show, A/B; a green skeleton) |
| Go | Problems | VR | `Go` the Problems page's rows' Go (the row's key shown; another kind: the subject made again as it) |
| Grips | Tools; Pose Studio Data | VR | `Grips` the Grips page (the tab), the parts' boxes (the drawing) |
| Grow | Tools | gap | weight painting |
| Hand | Pose Studio Data | VR | `Hand: ` the Grips page (Main, Off (dual), Second) |
| Handle Size | Preferences | n/a | the desk's mouse handles (VR: the boxes you grip) |
| Help | menu bar | VR | `button: touch it` the hint text over the panel |
| Help: Controls | Help | VR | `button: touch it` the hint text over the panel |
| Hinge | Properties | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Hit Reactions | Tools | VR | `Hit Reactions` the View page |
| Hold | Sequence | gap | sequence authoring (bones keyed over time) |
| IK | Tools; Properties | gap | the IK targets' drawing and a bone's IK chain (Properties) |
| IK Ghost: Right | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `IK Ghost: Right` the Compare page's IK Ghost: Right / Left (each hand's set place, a line to it, its gap in units) |
| IK Stretch | Pose Studio Data | VR | `IK Stretch` the Keys page's [-] IK Stretch [+] (the stretch used: the hint) |
| Isolate the Subject | View menu | n/a | the desk camera: in VR your head and feet are the camera |
| Joint (rest pose, limits) | Range of Motion | VR | `Pivot X` the Motion page's values after the pose's: Pivot, End, the limits (Save writes the rig) |
| Joints | Tools | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Key | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Key >` the Pose page's < Key / Key >, the Keys page's Key > (the named keys; in-betweens: a gap) |
| Key (I) | Properties; Timeline | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Key Time | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Place` the Strike page's [-] Place [+] (the key's place in its act: wind-up, strike, hold, recovery %) |
| Kind | Ghost; Pose Studio Data | VR | `walk up to an armed grunt` the subject's kind (walk up to another; the Subject page's < Kind >); Ghost > Kind: the Compare page's Ghost Kind |
| Layers (the game's drawing) | Tools | VR | `Page: ` the View page |
| Left | Pose Studio Data (a strike: keys, timeline, ghosts); menu bar | n/a | the desk camera's Left view; IK Ghost: Left is the Compare page's `IK Ghost: Left` |
| Legs (one-knee pickup) | Tools | VR | `Legs (kneel)` the View page |
| Legs (the kneel) | Pose Studio Data | VR | `Pelvis Place` the Keys page in Pickup (the legs' six parts) and the Pose page's leg boxes |
| Length | Properties | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Let Go | Pose Studio Data (a strike: keys, timeline, ghosts) | gap | a strike's key times and in-between keys, its onion skin and IK ghosts |
| Limits | Tools | VR | `Show Limits: ` the Motion page's Show Limits (the joint's range drawn as lines from its pivot) |
| Live (rise and fall) | Pose Studio Data (Dazzle Shield) | VR | `Dazzle Live: ` the Aim page's Dazzle Live (the Dazzle pose shown rising and falling, 3 s) |
| Loop | Pose Studio Data (a strike: keys, timeline, ghosts); Timeline; Sequence | VR | `Loop: ` the Live tape's Loop (a sequence's Loop: a gap, see Sequence) |
| Loop in the World | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Live: ` Live: its real loops in place |
| Lower | Properties | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Make Override for this class | Pose Studio Data | VR | `Make Override` the Pose page (Pickup) and the Keys page |
| Mesh | Tools | gap | the studio mesh's display modes |
| Mirror | Tools | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Mirror (left/right) | Tools | gap | weight painting |
| Mirror Pose | menu bar | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Name | Snapshots; Sequence | gap | a sequence's name (a gap with Sequence); a snapshot's: VR names it by its time (no typing in VR) |
| Names | Tools | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Neutral dir | Range of Motion | VR | `Neutral X` the Motion page's values: a ball's Neutral X / Y / Z |
| New Sequence | Sequence | gap | sequence authoring (bones keyed over time) |
| New sequences | Timeline | gap | sequence authoring (bones keyed over time) |
| No Pieces | menu bar | VR | `No Pieces` the Subject page's No Pieces |
| None | menu bar; Tools | VR | `None` the Subject page's < Left > (None first); Tools > Weights > None: a gap (weight painting) |
| Normalize | Tools | gap | weight painting |
| Off Hand | Pose Studio Data | VR | `Off Hand: ` the Keys page's Off Hand (Auto, On Gun, Free); its grip: Left Grip Place / Turn |
| Offset | Properties | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Onion | Timeline | VR | `Onion Skin: ` the Compare page's Onion Skin (the strike's keys as skeletons, either side of the key shown) |
| Onion Skin | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Onion Skin: ` the Compare page's Onion Skin (each key taken in turn, settled; Refresh takes them again) |
| Orbit Speed | Preferences | n/a | the desk camera: in VR your head and feet are the camera |
| Ortho | View menu | n/a | the desk camera: in VR your head and feet are the camera |
| Outliner | menu bar; Outliner | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Pan Speed | Preferences | n/a | the desk camera: in VR your head and feet are the camera |
| Paste | Tools | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Paste Pose | menu bar | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Paste Pose on Selected Bones | menu bar | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Pause | Pose Studio Data (a strike: keys, timeline, ghosts); Timeline | VR | `Pause` the Live tape's Pause / Play; the strike: Play |
| Pivot | Range of Motion; Properties | gap | Range of Motion > Pivot: the Motion page's Pivot X / Y / Z; Properties > Pivot: bone-level authoring, a gap |
| Place | Tools; Pose Studio Data | VR | `Place X` the Grips page's Place X/Y/Z (the aim target's Place: a gap, see Aim Target) |
| Pose | Properties; Pose Studio Data | VR | `< Pose` < Pose / Pose > (the Pose and Keys pages); Properties > Pose (a bone's): a gap |
| Pose Keys | Pose Studio Data | VR | `Keys` the Keys page |
| Pose Studio Data | menu bar; Pose Studio Data | VR | `Page: ` the Grips and Keys pages (and the Pose page's grabs) |
| Poses | Tools | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Preferences | menu bar; Preferences | n/a | the desk camera and ImGui |
| Print | Pose Studio Data | VR | `Print` the bottom row (every page) |
| Print as Defaults | menu bar | VR | `Print` the bottom row's Print (every page): the pose keys and grips as code |
| Problems | Problems; View menu | VR | `Problems: ` the Helpers page's Problems (the subject's key as it stands); the scans and rows: the Problems page |
| Properties | menu bar; Properties | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Proxies | Tools | gap | the body proxies' drawing (vr_agbody) |
| Radius | Tools | gap | weight painting |
| Random Pose | Range of Motion | VR | `Random Pose` the Motion page's Random Pose (within every limit) |
| Range of Motion | Range of Motion | VR | `Motion: ` the Motion page (the subject drawn on its authored rig, posed by the page; Follow Hand: the limb drag) |
| Range of Motion (authored rig) | menu bar | VR | `Motion: ` the Motion page (Pages > Motion) |
| Redo | menu bar | VR | `Redo` the bottom row's Redo (every page) |
| Refresh | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Refresh` the Compare page's Refresh (the onion's keys taken again; `*` after an edit) |
| Reload | Range of Motion | VR | `Reload` the Motion page's Reload (the rig read again) |
| Remove Key | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Remove Key` the Strike page's Remove Key (an in-between) |
| Remove Override (use shared) | Pose Studio Data | VR | `Remove Override` the Pose page (Pickup) and the Keys page |
| Reset | Pose Studio Data | VR | `Reset Grip` the Grips page (the Pose page's Reset Grips: both hands) |
| Reset (ahead, level) | Tools | VR | `Reset (ahead)` the Aim page's Reset (ahead) |
| Reset All | Range of Motion | VR | `Reset All` the Motion page's Reset All (the rest pose) |
| Reset Joint | Range of Motion | VR | `Reset Joint` the Motion page's Reset Joint |
| Reset This Pose | Pose Studio Data | VR | `Reset Pose` the Pose page |
| Reset to Computed | Properties | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Respawn | menu bar | VR | `Respawn` the Subject page's Respawn: the subject made again where it stands, as picked (kind, weapons, armour) |
| Rest Pose | Properties | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Restore | Snapshots | VR | `Restore` the Snapshots page (one undo step) |
| Revert to Files | menu bar | n/a | the rig files (bones, sequences) are not edited in VR; Cancel puts the pose data back |
| Right | menu bar | n/a | the desk camera: in VR your head and feet are the camera |
| Right Hand | menu bar | VR | `< Right` the Subject page's < Right > and < Left > (a left gun or blade that pairs), < Kind > |
| S* | Tools | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Save | Snapshots; menu bar | VR | `Done` the edits are kept at once (vr_agrunt_grips, _poses, _ik_stretch, archived); Done. Snapshots > Save: the Snapshots page's Save New |
| Save * | Range of Motion | VR | `Done` the edits are kept at once; Done |
| Save Pose | Tools | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Scan All | Problems | VR | `Scan All` the Problems page's Scan All (every kind, class and key held beside the subject, settled, measured) |
| Scan This Class | Problems | VR | `Scan This Class` the Problems page's Scan This Class |
| Seconds | Sequence | gap | sequence authoring (bones keyed over time) |
| Sel | Tools | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Select | Tools | VR | `Put at Off Hand` the Aim page's Put at Off Hand and Follow: Off Hand (VR: the hand places it, no handle) |
| Select All | Outliner | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Sequence | menu bar; Sequence | gap | sequence authoring (bones keyed over time) |
| Set Weight | Tools | gap | weight painting |
| Show | Ghost; Tools | VR | `Show: On` the Aim page's Show (the target's box); the Compare page's Show (the ghost's skeleton) |
| Show All | Outliner | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Show limits | Range of Motion | VR | `Show Limits: ` the Motion page's Show Limits |
| Shrink | Tools | gap | weight painting |
| Smoothing (r_lerpmodels 3) | Tools | VR | `Smoothing` the View page |
| Snap (Ctrl) | Tools | VR | `placeSteps` the Grips and Keys pages step exact amounts (0.05, 0.25, 1, 5 units; 0.25, 1, 5, 15 degrees) |
| Snapshots | Snapshots; View menu | VR | `Save New` the Snapshots page (the same file: quakevr/rigstudio_snapshots.txt) |
| Source | Ghost | VR | `< Source` the Compare page's < Source > (Shipped, Before Last Edit, Previous Key, Another Kind) |
| Spacing | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Each Way: ` the VR onion is spaced by the act's keys (the flat's Phase Points spacing; by time: the Live tape) |
| Speed | Pose Studio Data (a strike: keys, timeline, ghosts); Timeline | VR | `Speed: ` the Live tape's Speed |
| Step | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Each Way: ` the VR onion is spaced by the act's keys, Each Way of them (no time step: the Live tape steps frames) |
| Stop | Problems | VR | `Stop` the Problems page's Stop (a scan, Auto-Fix) |
| Stop the Loop | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Live: ` Live: Off |
| Strength | Tools | gap | weight painting |
| Subject | menu bar | VR | `walk up to an armed grunt` the subject is the armed humanoid nearest within reach (Debug > Pose Line-up: one per weapon category) |
| Subject Aims | Pose Studio Data (Dazzle Shield) | VR | `Aim: On` the Aim page's Aim (the Dazzle pose aims too) |
| Sweep | Range of Motion | VR | `Sweep` the Motion page's Sweep (the window's own sweep: rigstudio::romSweepAngles) |
| Swing X (fwd) | Range of Motion | VR | `Swing X (fwd)` the Motion page's values: Swing X / Swing Y / Twist (the pose, [-] [+] by a step) |
| Swing X min/max | Range of Motion | VR | `Swing X min` the Motion page's values: Swing X min, Swing X max |
| Swing Y (side) | Range of Motion | VR | `Swing Y (side)` the Motion page's values |
| Swing Y min/max | Range of Motion | VR | `Swing Y min` the Motion page's values: Swing Y min, Swing Y max |
| Test on Subject | Sequence | gap | sequence authoring (bones keyed over time) |
| The model's animations | Timeline | gap | sequence authoring (bones keyed over time) |
| Theme | Preferences | n/a | ImGui's colours |
| Timeline | Pose Studio Data (a strike: keys, timeline, ghosts); menu bar; Timeline | VR | `Live: ` the strike's Play and the Live tape (Pause, < Frame, Frame >, Loop, Speed); the bone timeline: a gap (Sequence) |
| Tools | menu bar; Tools | n/a | a window's toggle: its rows are listed under it |
| Top | menu bar | n/a | the desk camera: in VR your head and feet are the camera |
| Turn | Properties | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Twist | Range of Motion; Properties | gap | Range of Motion > Twist: the Motion page's Twist (the pose); Properties > Twist: bone-level authoring, a gap |
| Twist min/max | Range of Motion | VR | `Twist min` the Motion page's values: Twist min, Twist max |
| Undo | menu bar | VR | `Undo` the Pose page's Undo, B/Y |
| Undo History | Undo History; View menu | VR | `Back to Here` the Helpers page's Undo History (each step, what it changed; Back to Here) |
| Upper | Properties | gap | bone-level authoring (the studio mesh's bones: no VR bone posing yet) |
| Upper Body Held | Tools | VR | `Upper Body Held` the View page |
| View | menu bar | VR | `Page: ` the panel's pages (Pose, Grips, Keys, View) |
| Weights | Tools | gap | weight painting |
| X | Tools; Sequence | gap | a bone pose's or a sequence event's delete |
| Zoom Speed | Preferences | n/a | the desk camera: in VR your head and feet are the camera |
| \|< | Pose Studio Data (a strike: keys, timeline, ghosts); Timeline | VR | `First Key` the Strike page's \|< First Key (the act's first key: its start) |
