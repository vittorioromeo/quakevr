# Devlog picks for 1.2 (draft, 2026-11-28)

His question: what to showcase in a devlog post for 1.2, what the most important features and QoL gains from 1.1 are.
Sources: PATCH_NOTES_1.2.md (this folder), ROUND26.md, quakevr/checklist.txt, agent/split's SPLITSCREEN.md. Scenes below
are quakevr/scenarios/<id>.txt (the checklist Test buttons, `vr_scenario <id>` in the console); maps are Quake's unless
named. The QuakeC to C++ switch is decided but not done: it appears only as "coming" at the end of the outline.

## The ten best picks, ranked

1. **Splitscreen, four players on one PC.** Lands because it turns a VR-first port into a couch game and nobody expects
   physical hands, ragdolls and reloads in a four-way screen. Film: flat screen, four pads, Multiplayer > Splitscreen join
   screen (A on each pad), then Start Game on e1m1 coop, Grid layout; show tiles with different guns, one player
   reloading while another shoves a grunt. A second clip: Side by side deathmatch on a dm map. Needs agent/split merged.
   Caption: "Four pads, four players, one PC: every tile has its own hands, guns and reloads."
2. **Multiplayer for VR with room codes and voice.** The headline of the betas: two real bodies in a level, voice from
   the talker's head, a six-letter code instead of port forwarding. Film: VR (or flat plus VR), host on e1m1 coop, join by
   code from a second PC; show the other player's hands, held shotgun, flashlight and his body's wounds; one clip of the
   wrist scoreboard. Scenes: mp_coop_beasts for armour shown on a joined screen. Caption: "Host, type six letters, and
   your friend is in the room with real hands."
3. **Quake VR on a Quest, no PC.** Players want it and it is a platform change. Film: the headset's view (Quest 3, screen
   capture) from Library > Unknown Sources, the hub, then e1m1 and a gib fight; lay Setup's Quest page over it. Scenes:
   quest_gibfight, quest_foveation (Standalone preset, Foveation High). Caption: "Untethered Quake VR: install from Setup,
   play on the headset at 72 frames."
4. **Armoured beasts: shoot the plates off.** Visually the most striking new art: ogre helmets, scrag tail segments, fiend
   back plates that crack and fall off piece by piece. Film: flat or VR in vrtesthall with the scenes armour_beasts and
   ogre_hall; break one shin plate, then a helmet, close up with slow motion (time scale). Scene toolgun_beasts shows dressing
   them with the toolgun. Caption: "Ogres wear plate now. Every piece breaks on its own."
5. **Reloads you actually perform (flat screen) and Reload Studio.** Shows a hand taking a shell from the pouch and seating
   it, the dual-wield swap. Film: flat screen, close view of the free hand: shotgun, super shotgun, revolver cylinder,
   then dual shotguns. Scenes: flat_proc_reload, flat_reload, flat_dual_reload, revolver_reload. Add 10 seconds of the Reload
   Studio's gizmo and keyframe strip. Caption: "R now means hands: take, carry, seat, pump, and the guns change hands in a dual
   reload."
6. **Elites and the gold marker.** An easy story for a post: "same grunt, now much worse, and you can see it from across the
   room". Film: scene elite_marker (an elite beside two ordinary grunts, armoured), then run_allelites (the mutator); show
   the gold rim glow in a dark room. Caption: "Elites: quicker, tougher, gold-edged. Add them from the toolgun or a mutator."
7. **Flashlight dazzle and fire from the floor.** Two small AI beats that read instantly on video. Film: VR, flashlight into
   a grunt's face (dazzlestudio shows the poses), then knock a grunt on its back and film it lifting its torso and firing.
   Scenes: dazzlestudio, agrunt_ragfire. Caption: "Shine your torch in its eyes and it covers up; knock it flat and it still
   shoots."
8. **Bayonets on guns, stuck and firing.** A gun that stabs, sticks and keeps firing is clip material. Film: scene
   attach_bayonet: bayonet on the shotgun, stab an ogre and hold fire; throw the shotgun point first; the dagger as bayonet
   on a nailgun. Caption: "Put a blade on any barrel; stab, stick, fire."
9. **Ropes, chains, poles and monkey bars.** Physical, touchable and shareable in co-op. Film: VR in vrropes (the `vrropes`
   map) and the tutorial's rope pit (scene tutorial_ropepit): swing across a pit, climb a pole, the monkey traverse; a
   second player climbing the same pole. Scene ropes. Caption: "Grab a rope with either hand and swing."
10. **Dwell and the Crystal Lance (plus Quoth).** Gives the post a "new content" slot beyond the engine: a campaign you can
    pick, and VR weapons made from its models. Film: Select Campaign > Dwell, d1m1 and a Brute; scene dwell_lance for
    the charged shot; Quoth's kellbase1 energy field. Caption: "Dwell and Quoth play, and its Lance is a real two-handed
    pole."

Runners-up: the Controller Bindings screen (a clean visual), the flat TAB holster menu with your own body, the Standalone
Quest's loading panel, the flat visor boot-up (a 5 second clip), and the nail pistol's lava nails (scene nplava).

## Quality-of-life list (a short "also" section)

- Loading: a progress panel, and the hub's first load from 17.4 s to about 6 s on PC, 17 s on a Quest.
- Relighting about twice as fast; maps relit once, kept.
- Controller Bindings screen with your pad's picture; gamepad defaults and a stick cursor in flat menus.
- Flat keys in Options > Controls, two keys per action; new defaults.
- Sliding on by default; sprint by stick click; mantle options; left-handed Swap Face Buttons.
- Weapon wheel (hold B or Y) with FLIP GRIP and a grenade BACK POUCH; flat TAB holster menu.
- Flat crosshair shows where throws and melee blows land; empty-hand jabs; grab and push with H.
- Room code hosting with a reachable-port check; Server Browser; cleaner version mismatch message.
- Discord status; `-window` and `-windowpos`; no attract demos; centre messages smaller.
- Linux tarball beside the Flatpak; installer's Quest page; Make reliefs only.
- Your own gun's shot no longer muffled; gear lights dim with 9.

## Draft outline of the post

1. **Opening** (one screen): "1.2 is the update where Quake VR stops being a solo game": three clips in a row (four-tile
   splitscreen, a joined friend with real hands, the headset on a Quest).
2. **Together**: multiplayer by room code, voice chat, bots with hands; splitscreen; what works shared (reloads, ropes,
   ragdolls).
3. **On your head, no PC**: the Quest build, the Standalone preset, what to expect (72 Hz, experimental, Quest 3).
4. **Enemies fight smarter and look it**: armoured beasts, elites, dazzle, fire from the floor, the alarm, ragdolls that
   knock things down only when it convinces.
5. **Hands on everything**: bayonets, spear, reloads (flat and VR), lava nails, weapon wheel, ropes and poles.
6. **Flat screen is a first-class citizen**: holster menu, jabs and guard, throwing crosshair, gamepad bindings, visor boot.
7. **More to play**: Dwell, Quoth, Arcane Dimensions knights, Run Setup mutators (All Elites).
8. **Faster**: loading, relighting, lighter crowds, perf numbers.
9. **Quality of life** (the list above), then the install / update line and where to report bugs (Create Bug Report).
10. **Coming**: the QuakeC to C++ move (the game's scripting built into the engine, proven identical so far), the next
    Quest steps. Do not promise a date.

## Left out of the notes (default off, experimental behind an option, or internal)

Default off or opt-in: SpaceWarp (`vr_xr_spacewarp`, mentioned as an option in the notes), Weapon Wheel in VR, You Can Be
Disarmed, `vr_bot_navmesh`, double-tap speed, Thinner Blood Nearer, Elites in Hard and Nightmare, the QuakeC as C++ build
(`qc2cpp`, off by default), Application SpaceWarp.
Internal or tooling: the kit and test harness, scenario runner fixes, flaky-test sweeps, baseline fixes, ROUND/BACKLOG
cleanup, the Takes recorder (OBS), the perf recorder, loadprof, qcjit/qcvm/qcnative/qcbuiltins research (the QuakeC VM's
speed work, player-visible only as "less CPU"), ship tooling, Tracy.
Tried and reverted or measured without gain (hullcull, hullspeed's exact axial choice, hub geometry simplifications that
gained nothing safe, the QuakeC JIT: research only). Quake 64: unsupported, ignored.

## Verify (lines I was not sure were player-visible or on by default)

1. **Splitscreen** is described from agent/split's doc; confirm it has merged into next and which controllers and maps
   work before the post (flat screen only; keyboard and mouse is seat 1).
2. **Elites in the Survival Arena** (from wave 4, chance 0.2) and the All Elites mutator: ROUND26 says the arena rule is
   on; confirm it is player-visible on a normal arena run and that the All Elites row is in Run Setup by default.
3. **Armoured Beasts** (`vr_agarmor_beasts` 1): on by default; confirm they appear in normal campaign maps at the stock
   skill chance, not only in scenes.
4. **Procedural reload on the flat screen**: confirm it is the default for R (not an option) and which guns still use the
   old reload; Reload Studio is a Debug tool, in the notes only under "Mod and tool support".
5. **Immersive reloading in VR** (magazine seated sets the ammo, lava magazine): confirm the default for Weapons >
   Reloading is immersive, or the line is conditional on the player's setting (it is written as "with immersive reloading").
6. **Dazzle** and **Fire While Down** are on by default (the latter ROUND26 says so; dazzle assumed on).
7. **Quest numbers**: "0 to 4 of 216 missed frames" is from questperf's unworn profile; hip1m1 ~4% missed (questframe);
   **hub 17 s on a Quest** is questb6 / beta 6. Re-measure on the release APK if the post quotes them.
8. The visor boot-up and **Discord status** (on by default per the 1.1.1 notes) were taken from the docs
   without a fresh check; the visor boot-up is flat-screen only.
9. **Armour skins muted and grittier**: a look change from armourstyle: confirm it is a visible change and not only
   tuning on the 1.1 skins.
10. **Controller Bindings screen**: described from ROUND26 ctrlbind (phase 1 and 2); confirm the VR path (VR Settings >
    Controls) and the Steam Frame / PlayStation glyphs work as listed.
11. **Network version 50**: confirm it is still 50 at the final build (splitscreen or later net changes may bump it).
12. **Mutators**: the 1.1 mutator list plus All Elites; confirm nothing else was added or removed.
