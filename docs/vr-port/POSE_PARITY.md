# Pose Studio parity: the flat Rig Studio's features in VR

What each page of the VR Pose Studio does, and the table that the build checks against the flat Rig Studio (current).
The author's request (2026-12-02): "The VR pose studio should have feature parity with the flat screen rig
studio ... everything that's available on the IMGUI UI on the flat screen rig studio should also in some way be
available on the VR pose studio so that I can do many of the changes that I need directly in VR."

The flat Rig Studio (`vr_rigstudio`, docs/vr-port/RIGSTUDIO.md) is an ImGui tool; the VR Pose Studio
(`vr_posestudio`, Debug menu, `Quake/vr/vr_posestudio.cpp`) is grab-and-place with a panel of buttons. Both edit the
same data: the grips (`vr_agrunt_grips`, `aggrip`), the pose keys (`vr_agrunt_poses`, `agpose`), the IK stretch
(`vr_agrunt_ik_stretch`), the take's chest bends (`vr_agrunt_take_bend`, `_kneel`); a change in one shows in the other at
once and both print the same code (`vr_agrunt_pose_dump`, `vr_agrunt_grip_dump`).

## The VR panel's pages

The bottom row on every page: **Page** (opens the **Pages** index: every page by name, touch one to open it; there the
button says Back and returns to the page you came from; `vr_posestudio_page <name>`), **Print** (the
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
- **Subject** (the menu bar's Subject menu; `Quake/vr/vr_posepages.cpp`): < Kind >, < Right > (Fists first),
  < Left > (None first; what pairs with the right), Bayonet (As Spawned, On, Off: kept on its one gun), Armour (None,
  Green, Yellow, Red: live), Respawn (the subject removed with what it owns and made again where it stood, as picked),
  < Piece > and the piece's On / Off, All Pieces, No Pieces, From Subject (the picks read from the subject again). A
  kind or weapon pick makes the subject again at once, as the flat studio's menu does. The picks follow the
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
- **Compare** (rigqol's Compare and Ghost, the strike tools' IK ghost and onion skin;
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
- **The bone pages** (`Quake/vr/vr_posebones.cpp`): the flat studio's own document (its model's rig data,
  sequences, override tracks, named poses, weights; `rigstudio::vrBind`) bound to the subject while one of them is
  shown, so every edit is the flat studio's code and writes the same files. The subject is drawn in the document's pose
  (the game's own pose again on leaving them). On every bone page: point at a bone and pull the trigger to select it
  (the hand near a bone: that one), grip a bone to turn it with the hand (Grip: Move moves it); the studio's Undo and
  Redo take these edits back in its own order (its undo steps keep the document's depth; Cancel drops them too).
  - **Timeline**: < Source > (the rest pose, the model's animations, the new sequences), |< Play/Pause >|, < Frame >,
    Loop, Speed, Scrub Bar (a bar over the subject: grip it and slide; the selected bones' keys yellow, the events
    orange, the playhead white), < Key / Key (I) / Key >, Key Earlier / Delete Key / Key Later (the selected bones'
    keys at the frame retimed: the playhead stays on them), Interp, Rest Pose, Sequence >.
  - **Sequence**: New Sequence (named in turn), Name (the next name), Duplicate, length in frames or 0.25 s steps,
    FPS, Loop, Arms, Hold, Blend In / Out, Test on Subject, < Base / Base Frame (the next animation) / Base >, Add at
    <frame>, Events (the next event name), X (the event at the frame).
  - **Bones** (the Outliner): the bones as a tree list (touch one; Add to Selection), < Up / Down >, Select All /
    None, Hide / Show, S (solo), Show All, Properties >, Grip: Turn / Move.
  - **Bone** (Properties): < Bone >, < Value > (Turn X/Y/Z, Offset X/Y/Z; a derived rig's Pivot, End, Length, Cone,
    Twist or Lower, Upper, Hinge) with `[-] [+]` and its step, Key (I), Clear, Reset to Computed, IK (its chain), Rest
    Pose, Clear Pose Changes, Copy Pose, Paste Pose, Paste Pose on Selected Bones, Mirror Pose.
  - **Display** (the Tools window): Mesh (Game, Shaded, Wire, X-Ray: the studio mesh drawn on the subject), Colours,
    Bones (Octahedral, Stick, Off), Joints, Names, Proxies, IK, Auto Key; < Pose / Poses / Pose >, Save Pose, Apply,
    Sel, X, Mirror, Copy, Paste; Save Files, Reload Files.
  - **Weights** (a derived rig's; an authored rig's are its rig2.txt's, dim as in flat): Weights View, By Bone, Grow,
    Shrink, None, Assign to Bone, Normalize, Set Weight with Weight - / +, Brush, Radius, Strength, Mirror (left/right),
    Trigger: Paint / Select (held: the brush round the hand, or the vertices there selected).
- **Strike** also has Let Go (the subject not held in the strike: the game's own until a pose or key is picked).

Test: `vr_scenario posestudio_pages; vr_posestudio_test_pages` (ends on `posestudio pages: N passed, M failed`).
The pages after Snapshots: `vr_scenario posestudio_pages; vr_posestudio_test_pages2` (frame-driven: the respawn, the
aim and Align answered by the game; ends on `posestudio pages2: N passed, M failed`).
Compare and Problems: `vr_scenario posestudio_pages; vr_posestudio_test_pages3` (`shots`: screenshots too; ends on
`posestudio pages3: N passed, M failed`). Motion: `vr_scenario posestudio_pages; vr_posestudio_test_motion` (ends on
`posestudio motion: N passed, M failed`). The bone pages and Let Go: `vr_scenario posestudio_pages;
vr_posestudio_test_bones` (`shots`: the Display page's wire mesh and the Motion page; ends on `posestudio bones: N passed,
M failed`).

## The check: qvr_checks pose_parity

`build/qvr_checks/qvr_checks.exe pose_parity` (in `all`, so in the build) reads every ImGui widget of the flat Rig
Studio (`Quake/vr/vr_rigstudio*.cpp`: windows, menus, tabs, headers, buttons, checkboxes, sliders, drags, combos,
fields; the first string literal of its label, up to `##`) and this table. It fails when:
- a flat widget's label has no row here (a new flat feature: give it a VR counterpart, or a row saying why not);
- a row names no flat widget any more (remove it);
- a **VR** row's first `code` token is not in the VR studio's sources (`Quake/vr/vr_pose*.cpp`);
- an **n/a** row gives no reason;
- the **gap** rows are more than the gap ceiling below (a new gap is a new feature without VR: lower the ceiling as
  gaps close; raising it is the author's decision).

Status: **VR** it has a VR counterpart; **n/a** it has no meaning in VR (the desk camera, ImGui itself); **gap** not in
VR yet. A label several widgets share has one row (Where lists them; the text says which part is a gap).

Gap ceiling: 0

## The table

| Flat feature (its label) | Where (flat) | VR | The VR counterpart, or why not |
|---|---|---|---|
| < | Pose Studio Data (a strike: keys, timeline, ghosts); Timeline | VR | `< Frame` the Live tape's < Frame, < 0.5 s |
| > | Pose Studio Data (a strike: keys, timeline, ghosts); Timeline | VR | `Frame >` the Live tape's Frame >, 0.5 s > |
| >\| | Timeline | VR | `Last Key` the Strike page's Last Key >\| (the act's last key: its end) |
| A/B (J) | Ghost | VR | `A/B: ` the Compare page's A/B (the subject shows the captured ghost's key instead of its own while on) |
| Add at %d | Sequence | VR | `Add at %d` the Sequence page's Add at <frame>: <name> (the event's name: touch Events for the next) |
| Add Key at Playhead | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Add Key After` the Strike page's Add Key After (an in-between halfway to the next key) |
| Aim | Tools | VR | `Aim: On` the Aim page's Aim (the subject aims at the target, QC .vr_rs_aim as the flat subject) |
| Aim Lines | Tools | VR | `aimError` the Aim page's Right / Left readouts (the barrel's yaw and pitch off the target; no lines drawn) |
| Aim Target | Tools | VR | `Put at Off Hand` the Aim page: the target (a red box), Put at Off Hand, Follow, Reset, X / Y / Z [-] [+] |
| Aligning... | Tools > Aim Target (aim lines) | VR | `Aligning...` the Aim page's Align to Target while it runs |
| All Pieces | menu bar | VR | `All Pieces` the Subject page's All Pieces (live on the subject) |
| Also Move | Tools > Aim Target (aim lines) | VR | `Also Move: ` the Aim page's Also Move |
| Angles | Pose Studio Data | VR | `Pitch` the Grips page's Pitch / Yaw / Roll |
| Apply | Tools | VR | `Apply` the Display page's (Tools) Apply (the named pose picked by < Pose >) |
| Armour | menu bar | VR | `Armour: ` the Subject page's Armour (None, Green, Yellow, Red: live) and < Piece > with a piece's On / Off |
| Arms | Sequence | VR | `Arms: On` the Sequence page's Arms: On / Off |
| Arms on Weapons (agarms IK) | Tools | VR | `Arms on Weapons` the View page |
| Assign to Bone | Tools | VR | `Assign to Bone` the Weights page's Assign to Bone |
| At Camera | Tools | VR | `Follow: Head` the Aim page's Follow: Head (or Off Hand: it follows the hand) |
| Auto Key | Tools | VR | `Auto Key: On` the Display page's (Tools) Auto Key (a grip's turn keyed on letting go) |
| Auto-Fix This Key | Problems | VR | `Auto-Fix This Key` the Problems page's Auto-Fix This Key (the flat studio's rounds on the shown key, one undo step) |
| Axis | Range of Motion | VR | `Axis X` the Motion page's values: a hinge's Axis X / Y / Z |
| Back | menu bar | n/a | the desk camera: in VR your head and feet are the camera |
| Base Frame | Sequence | VR | `Base Frame: %s` the Sequence page's < Base / Base Frame (the next animation) / Base > |
| Bayonet | menu bar | VR | `Bayonet: ` the Subject page's Bayonet (As Spawned, On, Off: kept on its one gun) |
| Bend | Range of Motion | VR | `"Bend"` the Motion page's values: a hinge's Bend (the pose) |
| Bend min/max | Range of Motion | VR | `Bend min` the Motion page's values: Bend min, Bend max |
| Blend In | Sequence | VR | `Blend In %.2f s` the Sequence page's Blend In (touch: 0, 0.1, 0.2, 0.5, 1 s) |
| Blend Out | Sequence | VR | `Blend Out %.2f s` the Sequence page's Blend Out (touch: 0, 0.1, 0.2, 0.5, 1 s) |
| Bones | Tools | VR | `Bones: %s` the Display page's (Tools) Bones: Octahedral / Stick / Off (the bones drawn on the subject) |
| Bottom | menu bar | n/a | the desk camera: in VR your head and feet are the camera |
| Brush | Tools | VR | `Brush: %s` the Weights page's Brush: Add / Subtract / Smooth (the trigger paints round the hand) |
| By Bone | Tools | VR | `By Bone` the Weights page's By Bone |
| Capture | Ghost | VR | `Capture` the Compare page's Capture (the source's key shown a moment, its arms kept as a skeleton) |
| Chest Bend (standing, kneeling) | Pose Studio Data | VR | `Chest Bend` the Keys page in Pickup: X standing, Y kneeling |
| Class | Pose Studio Data | VR | `walk up to an armed grunt` the subject's class (Debug > Pose Line-up: one humanoid per class) |
| Clear | Problems; Properties | VR | `Clear` the Problems page's Clear; the Bone page's (Properties) Clear (the bone's unkeyed pose) |
| Clear Pose Changes (not keyed) | menu bar | VR | `Clear Pose Changes` the Bone page's (Properties) Clear Pose Changes |
| Close Studio | menu bar | VR | `Done` Done / Cancel (the menu button: Done) |
| Colours | Tools | VR | `Colours: %s` the Display page's (Tools) Colours: None / By Bone / Weights (Heat); the Weights page's Weights View |
| Compare | Compare; View menu | VR | `Compare: ` the Compare page (every other kind holding the class beside the subject, in its key, their problems counted) |
| Cone | Properties | VR | `"Cone"` the Bone page's (Properties) < Value > Cone (a derived rig's ball joint) with - + |
| Controls | menu bar | VR | `button: touch it` the hint text over the panel |
| Copy | Tools | VR | `Copy` the Display page's (Tools) Copy (the pose clipboard) |
| Copy Pose | menu bar (Window); Copy Pose | n/a | flat only (rigcopy): the Copy Pose window (Window > Copy Pose; Pose Studio Data > Copy Pose...): a kinds x classes grid of tick boxes and a row of previewed humanoids, read and ticked at a desk; the VR Pose Studio keeps its one-button Copy to the other kind; a VR page for it is open work |
| Cosmetic | Problems | n/a | the flat Problems window's triage (rigauto2): a long sorted list read and filtered at a desk; the VR Problems page keeps its own key's rows, Scan and Auto-Fix This Key (the same miss-vector fix) |
| Count Entities (console) | menu bar | n/a | a console diagnostic (vr_rigstudio_count) |
| Dazzle Shield | Pose Studio Data (Dazzle Shield) | VR | `Shield Extra` the Keys page on the Dazzle pose (its parts, its extra) |
| Default Time | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Default Time` the Strike page's Default Time (a named key on its own place) |
| Discard | Problems | n/a | the batch Auto-Fix preview's Discard (Fix All Big in View): the flat Problems window's triage (rigauto2): a long sorted list read and filtered at a desk; the VR Problems page keeps its own key's rows, Scan and Auto-Fix This Key (the same miss-vector fix) |
| Display | Tools | VR | `Display (Tools)` the Display page (Mesh, Colours, Bones, Joints, Names, Proxies, IK) |
| Dual quaternions | Range of Motion | VR | `Dual Quaternions: ` the Motion page's Dual Quaternions (vr_rig2_dq) |
| Duplicate | Sequence | VR | `Duplicate` the Sequence page's Duplicate |
| Each Way | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Each Way: ` the Compare page's onion skin: 1-3 keys each way (warm before, cool after) |
| Edit | menu bar | VR | `Undo` Undo (B/Y, the Pose page), Redo (the bottom row) |
| End | Range of Motion; Properties | VR | `End X` the Motion page's End X / Y / Z; the Bone page's (Properties) End X / Y / Z (a derived rig's rest) |
| Events (QC's VR_RigSeq_Event) | Sequence | VR | `Events (QC's VR_RigSeq_Event)` the Sequence page's Events (the next name), Add at, X (the event at the frame) |
| Every Kind Beside the Subject | Compare | VR | `Compare: On` the Compare page's Compare: On (the grid beside the subject, facing as it does) |
| Every Weapon (the kind's global) | Pose Studio Data | VR | `Every Weapon` the Grips page (and the Pose page's scope) |
| File | menu bar | VR | `Done` Done keeps (and prints, writes quakevr/proposed_defaults/), Cancel puts back |
| Fists | menu bar | VR | `Fists` the Subject page's < Right > (Fists first) |
| Fix | Problems | n/a | a row's Auto-Fix (one key, one undo step): in VR the Problems page's Auto-Fix This Key on the shown key does the same |
| Fix All Big in View | Problems | n/a | the batch Auto-Fix with its preview and Apply: the flat Problems window's triage (rigauto2): a long sorted list read and filtered at a desk; the VR Problems page keeps its own key's rows, Scan and Auto-Fix This Key (the same miss-vector fix) |
| Fly Speed | Preferences | n/a | the desk camera: in VR your head and feet are the camera |
| Follow the Subject | Pose Studio Data | VR | `walk up to an armed grunt` always: the pages edit the subject's own kind, class and pose |
| Forget | Snapshots | VR | `Forget` the Snapshots page |
| FPS | Sequence | VR | `FPS %.1f` the Sequence page's FPS - / FPS / FPS + |
| Frame Selection | menu bar | n/a | the desk camera: in VR your head and feet are the camera |
| Frame the Picked Part | View menu | n/a | the desk camera: in VR your head and feet are the camera |
| Frames | Sequence | VR | `Frames %d` the Sequence page's - / Frames, Seconds / + (touch the middle: frames or 0.25 s steps) |
| Front | menu bar | n/a | the desk camera: in VR your head and feet are the camera |
| Ghost | Ghost; View menu | VR | `Ghost: ` the Compare page's Ghost (Source, Ghost Kind, Capture, Show, A/B; a green skeleton) |
| Go | Problems | VR | `Go` the Problems page's rows' Go (the row's key shown; another kind: the subject made again as it) |
| Grips | Tools; Pose Studio Data | VR | `Grips` the Grips page (the tab), the parts' boxes (the drawing) |
| Grow | Tools | VR | `Grow` the Weights page's Grow |
| Hand | Pose Studio Data | VR | `Hand: ` the Grips page (Main, Off (dual), Second) |
| Handle Size | Preferences | n/a | the desk's mouse handles (VR: the boxes you grip) |
| Help | menu bar | VR | `button: touch it` the hint text over the panel |
| Help: Controls | Help | VR | `button: touch it` the hint text over the panel |
| Hinge | Properties | VR | `Hinge X` the Bone page's (Properties) Hinge X / Y / Z (a derived rig's hinge) |
| Hit Reactions | Tools | VR | `Hit Reactions` the View page |
| Hold | Sequence | VR | `Hold: On` the Sequence page's Hold: On / Off |
| IK | Tools; Properties | VR | `IK: On` the Display page's (Tools) IK (the arms' targets, elbows, shoulders drawn); the Bone page's (Properties) IK: its two-bone chain |
| IK Ghost: Right | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `IK Ghost: Right` the Compare page's IK Ghost: Right / Left (each hand's set place, a line to it, its gap in units) |
| IK Stretch | Pose Studio Data | VR | `IK Stretch` the Keys page's [-] IK Stretch [+] (the stretch used: the hint) |
| Isolate the Subject | View menu | n/a | the desk camera: in VR your head and feet are the camera |
| Joint (rest pose, limits) | Range of Motion | VR | `Pivot X` the Motion page's values after the pose's: Pivot, End, the limits (Save writes the rig) |
| Joints | Tools | VR | `Joints: On` the Display page's (Tools) Joints |
| Key | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Key >` the Pose page's < Key / Key >, the Keys page's Key > (the named keys; in-betweens: a gap) |
| Key (I) | Properties; Timeline | VR | `Key (I)` the Timeline page's and the Bone page's (Properties) Key (I) (the selected bones keyed at the frame) |
| Key Time | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Place` the Strike page's [-] Place [+] (the key's place in its act: wind-up, strike, hold, recovery %) |
| Kind | Ghost; Pose Studio Data | VR | `walk up to an armed grunt` the subject's kind (walk up to another; the Subject page's < Kind >); Ghost > Kind: the Compare page's Ghost Kind |
| Layers (the game's drawing) | Tools | VR | `Page: ` the View page |
| Left | Pose Studio Data (a strike: keys, timeline, ghosts); menu bar | n/a | the desk camera's Left view; IK Ghost: Left is the Compare page's `IK Ghost: Left` |
| Legs (one-knee pickup) | Tools | VR | `Legs (kneel)` the View page |
| Legs (the kneel) | Pose Studio Data | VR | `Pelvis Place` the Keys page in Pickup (the legs' six parts) and the Pose page's leg boxes |
| Length | Properties | VR | `"Length"` the Bone page's (Properties) < Value > Length (a derived rig's bone) |
| Let Go | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Let Go` the Strike page's Let Go (the subject not held in the strike until a pose or key is picked) |
| Limits | Tools | VR | `Show Limits: ` the Motion page's Show Limits (the joint's range drawn as lines from its pivot) |
| Live (rise and fall) | Pose Studio Data (Dazzle Shield) | VR | `Dazzle Live: ` the Aim page's Dazzle Live (the Dazzle pose shown rising and falling, 3 s) |
| Loop | Pose Studio Data (a strike: keys, timeline, ghosts); Timeline; Sequence | VR | `Loop: ` the Live tape's Loop (a sequence's Loop: a gap, see Sequence) |
| Loop in the World | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Live: ` Live: its real loops in place |
| Lower | Properties | VR | `"Lower"` the Bone page's (Properties) Lower (a derived rig's hinge limit) |
| Make Override for this class | Pose Studio Data | VR | `Make Override` the Pose page (Pickup) and the Keys page |
| Mesh | Tools | VR | `Mesh: %s` the Display page's (Tools) Mesh: Game / Shaded / Wire / X-Ray (the studio mesh drawn on the subject) |
| Mirror | Tools | VR | `Mirror` the Display page's (Tools) Mirror (the pose mirrored left / right) |
| Mirror (left/right) | Tools | VR | `Mirror (left/right)` the Weights page's Mirror (left/right) (the brush on both sides) |
| Mirror Pose | menu bar | VR | `Mirror Pose` the Bone page's (Properties) Mirror Pose |
| Name | Snapshots; Sequence | VR | `Name: %s` the Sequence page's Name (touch: the next name; no typing in VR); a snapshot's: named by its time |
| Names | Tools | VR | `Names: On` the Display page's (Tools) Names (the bones' names on the subject) |
| Neutral dir | Range of Motion | VR | `Neutral X` the Motion page's values: a ball's Neutral X / Y / Z |
| New Sequence | Sequence | VR | `New Sequence` the Sequence page's New Sequence (named in turn: taunt, wave, salute ...) |
| New sequences | Timeline | VR | `Sequence: %s` the Timeline page's < Source > (the new sequences after the animations) |
| No Pieces | menu bar | VR | `No Pieces` the Subject page's No Pieces |
| None | menu bar; Tools | VR | `None` the Subject page's < Left > (None first); Tools > Weights > None: a gap (weight painting) |
| Normalize | Tools | VR | `Normalize` the Weights page's Normalize |
| Off-Hand Grip | Pose Studio Data | n/a | flat only (riggrip): which of a weapon's two-handed hotspots the off hand holds, picked on the desk's Data window or by a click on the gun; the VR Pose Studio draws the picked one (the game does) and its Print lists the picks, but has no row to change it; a VR row is open work |
| This pose only | Pose Studio Data | n/a | flat only (riggrip): which of a weapon's two-handed hotspots the off hand holds, picked on the desk's Data window or by a click on the gun; the VR Pose Studio draws the picked one (the game does) and its Print lists the picks, but has no row to change it; a VR row is open work |
| Off-hand grip | Copy Pose | n/a | flat only (rigcopy): the Copy Pose window (Window > Copy Pose; Pose Studio Data > Copy Pose...): its tick box for the off-hand grip pick (riggrip) |
| Off Hand | Pose Studio Data | VR | `Off Hand: ` the Keys page's Off Hand (Auto, On Gun, Free); its grip: Left Grip Place / Turn |
| Offset | Properties | VR | `Offset X` the Bone page's (Properties) Offset X / Y / Z (the bone's pose) with - +; Grip: Move (the Bones page) |
| Onion | Timeline | VR | `Onion Skin: ` the Compare page's Onion Skin (the strike's keys as skeletons, either side of the key shown) |
| Onion Skin | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Onion Skin: ` the Compare page's Onion Skin (each key taken in turn, settled; Refresh takes them again) |
| Orbit Speed | Preferences | n/a | the desk camera: in VR your head and feet are the camera |
| Ortho | View menu | n/a | the desk camera: in VR your head and feet are the camera |
| Outliner | menu bar; Outliner | VR | `Outliner %d-%d of %d` the Bones page: the bones as a list (touch one; < Up / Down >), or point and pull the trigger |
| Pan Speed | Preferences | n/a | the desk camera: in VR your head and feet are the camera |
| Paste | Tools | VR | `Paste` the Display page's (Tools) Paste (on the selected bones, or all) |
| Paste Bones' Pose | menu bar | VR | `Paste Pose` the Bone page's (Properties) Paste Pose |
| Paste Bones' Pose on Selected Bones | menu bar | VR | `Paste Pose on Selected Bones` the Bone page's (Properties) Paste Pose on Selected Bones |
| Pause | Pose Studio Data (a strike: keys, timeline, ghosts); Timeline | VR | `Pause` the Live tape's Pause / Play; the strike: Play |
| Pivot | Range of Motion; Properties | VR | `Pivot X` the Motion page's Pivot X / Y / Z; the Bone page's (Properties) Pivot X / Y / Z (a derived rig's rest) |
| Place | Tools; Pose Studio Data | VR | `Place X` the Grips page's Place X/Y/Z (the aim target's Place: a gap, see Aim Target) |
| Pose | Properties; Pose Studio Data | VR | `< Pose` < Pose / Pose > (the Pose and Keys pages); Properties > Pose (a bone's): a gap |
| Pose Keys | Pose Studio Data | VR | `Keys` the Keys page |
| Pose Studio Data | menu bar; Pose Studio Data | VR | `Page: ` the Grips and Keys pages (and the Pose page's grabs) |
| Poses | Tools | VR | `Poses: %s` the Display page's (Tools) < Pose / Poses / Pose > (the named poses) |
| Preferences | menu bar; Preferences | n/a | the desk camera and ImGui |
| Print | Pose Studio Data | VR | `Print` the bottom row (every page) |
| Print as Defaults | menu bar | VR | `Print` the bottom row's Print (every page): the pose keys and grips as code |
| Problems | Problems; View menu | VR | `Problems: ` the Helpers page's Problems (the subject's key as it stands); the scans and rows: the Problems page |
| Properties | menu bar; Properties | VR | `Properties >` the Bone page (the Bones page's Properties >) |
| Proxies | Tools | VR | `Proxies: On` the Display page's (Tools) Proxies (the body proxies' capsules) |
| Radius | Tools | VR | `Radius %.0f u` the Weights page's Radius (units round the hand) |
| Random Pose | Range of Motion | VR | `Random Pose` the Motion page's Random Pose (within every limit) |
| Range of Motion | Range of Motion | VR | `Motion: ` the Motion page (the subject drawn on its authored rig, posed by the page; Follow Hand: the limb drag) |
| Range of Motion (authored rig) | menu bar | VR | `Motion: ` the Motion page (Pages > Motion) |
| Redo | menu bar | VR | `Redo` the bottom row's Redo (every page) |
| Refresh | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Refresh` the Compare page's Refresh (the onion's keys taken again; `*` after an edit) |
| Reload | Range of Motion | VR | `Reload` the Motion page's Reload (the rig read again) |
| Remove Key | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Remove Key` the Strike page's Remove Key (an in-between) |
| Remove Override (use shared) | Pose Studio Data | VR | `Remove Override` the Pose page (Pickup) and the Keys page |
| Reset | Pose Studio Data | VR | `Reset Grip` the Grips page (the Pose page's Reset Grips: both hands) |
| Seed from Hotspot | Pose Studio Data | n/a | flat only (rigauto4): a one-off start for a new kind's grip (the carried grip a kind with no row draws), tuned after in either studio with the Grips page's Place and Angles; Undo takes it back |
| Reset (ahead, level) | Tools | VR | `Reset (ahead)` the Aim page's Reset (ahead) |
| Reset All | Range of Motion | VR | `Reset All` the Motion page's Reset All (the rest pose) |
| Reset Joint | Range of Motion | VR | `Reset Joint` the Motion page's Reset Joint |
| Reset This Pose | Pose Studio Data | VR | `Reset Pose` the Pose page |
| Reset to Computed | Properties | VR | `Reset to Computed` the Bone page's (Properties) Reset to Computed |
| Respawn | menu bar | VR | `Respawn` the Subject page's Respawn: the subject made again where it stands, as picked (kind, weapons, armour) |
| Rest Pose | Properties | VR | `Rest Pose: overridden` the Bone page's (Properties) Rest Pose: computed / overridden (touch: its first value); the Timeline page's Rest Pose |
| Restore | Snapshots | VR | `Restore` the Snapshots page (one undo step) |
| Revert to Files | menu bar | n/a | the rig files (bones, sequences) are not edited in VR; Cancel puts the pose data back |
| Right | menu bar | n/a | the desk camera: in VR your head and feet are the camera |
| Right Hand | menu bar | VR | `< Right` the Subject page's < Right > and < Left > (a left gun or blade that pairs), < Kind > |
| S* | Tools | VR | `S* (solo)` the Bones page's (the Outliner) S (solo) / S* |
| Save | Snapshots; menu bar | VR | `Done` the edits are kept at once (vr_agrunt_grips, _poses, _ik_stretch, archived); Done. Snapshots > Save: the Snapshots page's Save New |
| Save * | Range of Motion | VR | `Done` the edits are kept at once; Done |
| Save Pose | Tools | VR | `Save Pose` the Display page's (Tools) Save Pose (named pose1, pose2 ...) |
| Scan All | Problems | VR | `Scan All` the Problems page's Scan All (every kind, class and key held beside the subject, settled, measured) |
| Scan This Class | Problems | VR | `Scan This Class` the Problems page's Scan This Class |
| Scan This Humanoid | Problems | VR | `Scan This Humanoid` (rigsolve) the subject's kind alone, every class and key; in VR the third slot of the Problems page (Stop moved to the fifth, the scan's progress and the rows' count to the middle of the pager) |
| Use grip %d | Problems | n/a | flat only (rigsolve): a row whose off hand is slid back, off its grip or out of reach while another two-handed hotspot of its weapon is within the arm's reach: goes to the key and picks that hotspot (Off-Hand Grip, one undo step); the VR page has no row to pick a hotspot (see Off-Hand Grip), its row text names the far-off offset all the same |
| Seconds | Sequence | VR | `Seconds %.2f` the Sequence page's Frames, Seconds (touch: - / + step 0.25 s) |
| Sel | Tools | VR | `Sel (selected bones)` the Display page's (Tools) Sel (the named pose on the selected bones) |
| Select | Tools | VR | `Put at Off Hand` the Aim page's Put at Off Hand and Follow: Off Hand (VR: the hand places it, no handle) |
| Select All | Outliner | VR | `Select All` the Bones page's (the Outliner) Select All |
| Sequence | menu bar; Sequence | VR | `Sequence >` the Sequence page (the Timeline page's Sequence >) |
| Set Weight | Tools | VR | `Set Weight %.2f` the Weights page's Set Weight, Weight - / + |
| Show | Ghost; Tools | VR | `Show: On` the Aim page's Show (the target's box); the Compare page's Show (the ghost's skeleton) |
| Show All | Outliner | VR | `Show All` the Bones page's (the Outliner) Show All |
| Show limits | Range of Motion | VR | `Show Limits: ` the Motion page's Show Limits |
| Shrink | Tools | VR | `Shrink` the Weights page's Shrink |
| Small | Problems | n/a | the flat Problems window's triage (rigauto2): a long sorted list read and filtered at a desk; the VR Problems page keeps its own key's rows, Scan and Auto-Fix This Key (the same miss-vector fix) |
| Smoothing (r_lerpmodels 3) | Tools | VR | `Smoothing` the View page |
| Snap (Ctrl) | Tools | VR | `placeSteps` the Grips and Keys pages step exact amounts (0.05, 0.25, 1, 5 units; 0.25, 1, 5, 15 degrees) |
| Snapshots | Snapshots; View menu | VR | `Save New` the Snapshots page (the same file: quakevr/rigstudio_snapshots.txt) |
| Source | Ghost | VR | `< Source` the Compare page's < Source > (Shipped, Before Last Edit, Previous Key, Another Kind) |
| Spacing | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Each Way: ` the VR onion is spaced by the act's keys (the flat's Phase Points spacing; by time: the Live tape) |
| Speed | Pose Studio Data (a strike: keys, timeline, ghosts); Timeline | VR | `Speed: ` the Live tape's Speed |
| Step | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Each Way: ` the VR onion is spaced by the act's keys, Each Way of them (no time step: the Live tape steps frames) |
| Stop | Problems | VR | `Stop` the Problems page's Stop (a scan, Auto-Fix) |
| Stop the Loop | Pose Studio Data (a strike: keys, timeline, ghosts) | VR | `Live: ` Live: Off |
| Strength | Tools | VR | `Strength %.2f` the Weights page's Strength (touch: 0.1 .. 1) |
| Subject | menu bar | VR | `walk up to an armed grunt` the subject is the armed humanoid nearest within reach (Debug > Pose Line-up: one per weapon category) |
| Subject Aims | Pose Studio Data (Dazzle Shield) | VR | `Aim: On` the Aim page's Aim (the Dazzle pose aims too) |
| Sweep | Range of Motion | VR | `Sweep` the Motion page's Sweep (the window's own sweep: rigstudio::romSweepAngles) |
| Swing X (fwd) | Range of Motion | VR | `Swing X (fwd)` the Motion page's values: Swing X / Swing Y / Twist (the pose, [-] [+] by a step) |
| Swing X min/max | Range of Motion | VR | `Swing X min` the Motion page's values: Swing X min, Swing X max |
| Swing Y (side) | Range of Motion | VR | `Swing Y (side)` the Motion page's values |
| Swing Y min/max | Range of Motion | VR | `Swing Y min` the Motion page's values: Swing Y min, Swing Y max |
| Test on Subject | Sequence | VR | `Test on Subject` the Sequence page's Test on Subject (saves, plays it as QC would) |
| The model's animations | Timeline | VR | `Animation: %s` the Timeline page's < Source > (the model's animations after the rest pose) |
| Theme | Preferences | n/a | ImGui's colours |
| This Class Only | Problems | n/a | Auto-Fix editing the class's own key: the flat Problems window's triage (rigauto2): a long sorted list read and filtered at a desk; the VR Problems page keeps its own key's rows, Scan and Auto-Fix This Key (the same miss-vector fix); in VR the Pose Keys page's Make Override does it by hand |
| Timeline | Pose Studio Data (a strike: keys, timeline, ghosts); menu bar; Timeline | VR | `Live: ` the strike's Play and the Live tape (Pause, < Frame, Frame >, Loop, Speed); the bone timeline: a gap (Sequence) |
| Tools | menu bar; Tools | n/a | a window's toggle: its rows are listed under it |
| Top | menu bar | n/a | the desk camera: in VR your head and feet are the camera |
| Turn | Properties | VR | `Turn X` the Bone page's (Properties) Turn X / Y / Z with - +; a grip on a bone turns it with the hand |
| Twist | Range of Motion; Properties | VR | `Twist` the Motion page's Twist (the pose); the Bone page's (Properties) Twist (a derived rig's ball joint) |
| Twist min/max | Range of Motion | VR | `Twist min` the Motion page's values: Twist min, Twist max |
| Undo | menu bar | VR | `Undo` the Pose page's Undo, B/Y |
| Undo History | Undo History; View menu | VR | `Back to Here` the Helpers page's Undo History (each step, what it changed; Back to Here) |
| Upper | Properties | VR | `"Upper"` the Bone page's (Properties) Upper (a derived rig's hinge limit) |
| Upper Body Held | Tools | VR | `Upper Body Held` the View page |
| View | menu bar | VR | `Page: ` the panel's pages (Pose, Grips, Keys, View) |
| Weights | Tools | VR | `Weights View: On` the Weights page (Weights View: the selected bone's weights on the mesh) |
| X | Tools; Sequence | VR | `X (delete pose)` the Display page's (Tools) X (delete pose); the Sequence page's X (the event at the frame) |
| Zoom Speed | Preferences | n/a | the desk camera: in VR your head and feet are the camera |
| \|< | Pose Studio Data (a strike: keys, timeline, ghosts); Timeline | VR | `First Key` the Strike page's \|< First Key (the act's first key: its start) |
| Swing Keys (readable swing) | Pose Studio Data (a sword's, axe's or hammer's swing: Swing Keys) | n/a | flat only (swingstudio): the readable swing's keys (quakevr/data/meleetell_keys.txt) are posed at the desk on the Rig Studio's subject; in VR the subject swings with them, a VR page for them is open work |
| Play | Pose Studio Data (a sword's, axe's or hammer's swing: Swing Keys) | n/a | flat only (swingstudio): the readable swing's keys (quakevr/data/meleetell_keys.txt) are posed at the desk on the Rig Studio's subject; in VR the subject swings with them, a VR page for them is open work |
| 1x | Pose Studio Data (a sword's, axe's or hammer's swing: Swing Keys) | n/a | flat only (swingstudio): the readable swing's keys (quakevr/data/meleetell_keys.txt) are posed at the desk on the Rig Studio's subject; in VR the subject swings with them, a VR page for them is open work |
| Tip Trail | Pose Studio Data (a sword's, axe's or hammer's swing: Swing Keys) | n/a | flat only (swingstudio): the readable swing's keys (quakevr/data/meleetell_keys.txt) are posed at the desk on the Rig Studio's subject; in VR the subject swings with them, a VR page for them is open work |
| Dots | Pose Studio Data (a sword's, axe's or hammer's swing: Swing Keys) | n/a | flat only (swingstudio): the readable swing's keys (quakevr/data/meleetell_keys.txt) are posed at the desk on the Rig Studio's subject; in VR the subject swings with them, a VR page for them is open work |
| Blade | Pose Studio Data (a sword's, axe's or hammer's swing: Swing Keys) | n/a | flat only (swingstudio): the readable swing's keys (quakevr/data/meleetell_keys.txt) are posed at the desk on the Rig Studio's subject; in VR the subject swings with them, a VR page for them is open work |
| Reset Key | Pose Studio Data (a sword's, axe's or hammer's swing: Swing Keys) | n/a | flat only (swingstudio): the readable swing's keys (quakevr/data/meleetell_keys.txt) are posed at the desk on the Rig Studio's subject; in VR the subject swings with them, a VR page for them is open work |
| Save Swing Keys | Pose Studio Data (a sword's, axe's or hammer's swing: Swing Keys) | n/a | flat only (swingstudio): the readable swing's keys (quakevr/data/meleetell_keys.txt) are posed at the desk on the Rig Studio's subject; in VR the subject swings with them, a VR page for them is open work |
| Revert | Pose Studio Data (a sword's, axe's or hammer's swing: Swing Keys) | n/a | flat only (swingstudio): the readable swing's keys (quakevr/data/meleetell_keys.txt) are posed at the desk on the Rig Studio's subject; in VR the subject swings with them, a VR page for them is open work |
| Copy to Other Classes | Pose Studio Data (a sword's, axe's or hammer's swing: Swing Keys) | n/a | flat only (swingstudio): the readable swing's keys (quakevr/data/meleetell_keys.txt) are posed at the desk on the Rig Studio's subject; in VR the subject swings with them, a VR page for them is open work |
| Copy Bones' Pose | menu bar | VR | `Copy Pose` the Bone page's (Properties) Copy Pose (the bones' pose; the menu's name tells it from the Copy Pose window) |
| Copy Pose... | Pose Studio Data | n/a | flat only (rigcopy): the Copy Pose window (Window > Copy Pose; Pose Studio Data > Copy Pose...): a kinds x classes grid of tick boxes and a row of previewed humanoids, read and ticked at a desk; the VR Pose Studio keeps its one-button Copy to the other kind; a VR page for it is open work |
| From what is on screen | Copy Pose | n/a | flat only (rigcopy): the Copy Pose window (Window > Copy Pose; Pose Studio Data > Copy Pose...): a kinds x classes grid of tick boxes and a row of previewed humanoids, read and ticked at a desk; the VR Pose Studio keeps its one-button Copy to the other kind; a VR page for it is open work |
| This pose | Copy Pose | n/a | flat only (rigcopy): the Copy Pose window (Window > Copy Pose; Pose Studio Data > Copy Pose...): a kinds x classes grid of tick boxes and a row of previewed humanoids, read and ticked at a desk; the VR Pose Studio keeps its one-button Copy to the other kind; a VR page for it is open work |
| This key only | Copy Pose | n/a | flat only (rigcopy): the Copy Pose window (Window > Copy Pose; Pose Studio Data > Copy Pose...): a kinds x classes grid of tick boxes and a row of previewed humanoids, read and ticked at a desk; the VR Pose Studio keeps its one-button Copy to the other kind; a VR page for it is open work |
| Every pose of the class | Copy Pose | n/a | flat only (rigcopy): the Copy Pose window (Window > Copy Pose; Pose Studio Data > Copy Pose...): a kinds x classes grid of tick boxes and a row of previewed humanoids, read and ticked at a desk; the VR Pose Studio keeps its one-button Copy to the other kind; a VR page for it is open work |
| Mirrored (left and right swapped) | Copy Pose | n/a | flat only (rigcopy): the Copy Pose window (Window > Copy Pose; Pose Studio Data > Copy Pose...): a kinds x classes grid of tick boxes and a row of previewed humanoids, read and ticked at a desk; the VR Pose Studio keeps its one-button Copy to the other kind; a VR page for it is open work |
| To | Copy Pose | n/a | flat only (rigcopy): the Copy Pose window (Window > Copy Pose; Pose Studio Data > Copy Pose...): a kinds x classes grid of tick boxes and a row of previewed humanoids, read and ticked at a desk; the VR Pose Studio keeps its one-button Copy to the other kind; a VR page for it is open work |
| All one-handed melee | Copy Pose | n/a | flat only (rigcopy): the Copy Pose window (Window > Copy Pose; Pose Studio Data > Copy Pose...): a kinds x classes grid of tick boxes and a row of previewed humanoids, read and ticked at a desk; the VR Pose Studio keeps its one-button Copy to the other kind; a VR page for it is open work |
| This class on every humanoid | Copy Pose | n/a | flat only (rigcopy): the Copy Pose window (Window > Copy Pose; Pose Studio Data > Copy Pose...): a kinds x classes grid of tick boxes and a row of previewed humanoids, read and ticked at a desk; the VR Pose Studio keeps its one-button Copy to the other kind; a VR page for it is open work |
| Replace the keys I tuned (%d of %d) | Copy Pose | n/a | flat only (rigcopy): the Copy Pose window (Window > Copy Pose; Pose Studio Data > Copy Pose...): a kinds x classes grid of tick boxes and a row of previewed humanoids, read and ticked at a desk; the VR Pose Studio keeps its one-button Copy to the other kind; a VR page for it is open work |
| Fitted by eye | Copy Pose | n/a | flat only (rigcopy): the Copy Pose window (Window > Copy Pose; Pose Studio Data > Copy Pose...): a kinds x classes grid of tick boxes and a row of previewed humanoids, read and ticked at a desk; the VR Pose Studio keeps its one-button Copy to the other kind; a VR page for it is open work |
| Same numbers | Copy Pose | n/a | flat only (rigcopy): the Copy Pose window (Window > Copy Pose; Pose Studio Data > Copy Pose...): a kinds x classes grid of tick boxes and a row of previewed humanoids, read and ticked at a desk; the VR Pose Studio keeps its one-button Copy to the other kind; a VR page for it is open work |
| Preview Again | Copy Pose | n/a | flat only (rigcopy): the Copy Pose window (Window > Copy Pose; Pose Studio Data > Copy Pose...): a kinds x classes grid of tick boxes and a row of previewed humanoids, read and ticked at a desk; the VR Pose Studio keeps its one-button Copy to the other kind; a VR page for it is open work |
| Next humanoids | Copy Pose | n/a | flat only (rigcopy): the Copy Pose window (Window > Copy Pose; Pose Studio Data > Copy Pose...): a kinds x classes grid of tick boxes and a row of previewed humanoids, read and ticked at a desk; the VR Pose Studio keeps its one-button Copy to the other kind; a VR page for it is open work |
