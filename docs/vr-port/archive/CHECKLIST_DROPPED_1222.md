# Checklist review, 22 December 2026

The review kept 144 of 219 checks and added five. Six armed ogre checks bring the total to 155. The previous list is in commit 3eec8e4ea5. Under each line: why it goes, or the line that has its check now.

## Passed (13)

- Flat-screen: Your own gunshots, reloads and hand sounds play from the gun in your hand, a little ahead and to the right, in the room's reverb, as in VR; before, they sat dry in the middle of your head. Turn and the shot stays with the gun. {tags:flatscreen,weapons,audio} {test:flat_crouch_guns}
  (ticked: passed)
- Flat-screen or VR: Start the game with a fresh config (or one that still had the old 0.7 volume): Options' Sound Volume shows 100%, and the game is clearly louder than before. A volume you set yourself (say 50%) stays as you set it after the update. {tags:vr,flatscreen,audio} {test:hub_start}
  (ticked: passed)
- Flat-screen or VR: In third person (F10), run vr_appearance_random (or Player Appearance > Randomize) several times: the body shape, skin, gloves, bracers, pauldrons, armour plates, your colour and the voice change, and every look is a tidy one. {tags:flatscreen,vr,body,recording} {test:flat_trailer_tools}
  (ticked: passed)
- Flat-screen or VR: with Infinite Stamina on, hang from vrclimb's walls and holds for a long while: the gadget never shows HANGING draining, the hands never tire, shake or slip off; press Infinite Stamina again ("Infinite stamina OFF") and a hang drains the row as before. {tags:vr,flatscreen} {test:climb_prop_mantle}
  (ticked: passed)
- Flat-screen or VR: Run vr_appearance_random (or Player Appearance > Randomize) several times in third person: about half the looks are feminine, always with the feminine body, hands and voice; the others have a lean, athletic or brawny body with the masculine hands and voice. Skin runs evenly from deep to light. {tags:flatscreen,vr,body,recording} {test:flat_trailer_tools}
  (ticked: passed)
- Flat-screen: With Graphics > Recording > Log With OBS's Recording on and OBS open, start a recording in OBS: a white flash and a beep about half a second in, Y marks moments, and the log is written as the recording stops (quakevr/highlights/, one log a recording). {tags:flatscreen,recording} {test:flat_trailer_tools}
  (ticked: passed)
- Flat-screen: With Recording Mode on and the visor off, type infstamina in the console and close it: no message at the top of the screen. {tags:flatscreen,recording} {test:flat_trailer_tools}
  (ticked: passed)
- Flat-screen: Turn DLSS on and look about quickly: no smearing, flicker or hitches. {tags:flatscreen,graphics} {test:flat_dlss_aa}
  (ticked: passed)
- Flat-screen: With DLSS Frame Generation on, load a map and turn right away: the game is at full speed at once. {tags:flatscreen,graphics} {test:dlssfg}
  (ticked: passed)
- Flat-screen: With DLSS Frame Generation on and the frame rate at your monitor's limit, turn slowly on the spot: motion is even and the mouse feels direct. {tags:flatscreen,graphics} {test:dlssfg}
  (ticked: passed)
- Flat-screen: In the hub's hut, stand back to back with player 2: both walls show their menu panels, each kept up to date. {tags:flatscreen,splitscreen,menus} {test:vrstart_panels}
  (ticked: passed)
- Flat-screen: In co-op in the hub, change the Next Run panel as player 1, then walk into the portal as player 2: the run has player 1's choices, with both of you in it. {tags:flatscreen,splitscreen,menus} {test:vrstart_runpanel}
  (ticked: passed)
- Flat-screen: Watch the other player slide: the chest turns toward that player's view, with the arms on it. {tags:flatscreen,splitscreen,body} {test:split_coop}
  (ticked: passed)

## The same as another line, or its other half (34)

- Flat-screen or VR: At that question, press a key or move the mouse: the countdown stops ("Choose where to play."). Tick Remember My Choice, pick one, restart: nothing is asked; Options > Start Game In changes it back. {tags:vr,flatscreen} {test:hub_start_test}
  (now in: Set Options > Start Game In to Ask Each Time and start ironwail.exe itself, not a shortcut: a page asks ...)
- Flat-screen or VR: Install with Setup: the desktop's two shortcuts show a small headset and a small monitor on the icon, and the Play page's two buttons have the same pictures; an older install updated from the console gets them too. {tags:installer} {test:hub_start_test}
  (now in: Update an older installation with Setup: the desktop and the Start menu have the shortcuts you chose, with no ...)
- Flat-screen: Turn on Graphics > Recording > Log Highlights: the whole window flashes white once with a beep, and no text is left over the picture. {tags:flatscreen,recording} {test:flat_trailer_tools}
  (now in: Turn on Advanced Settings > Body and Display > Recording (Window View) > Log Highlights: the window flashes ...)
- Flat-screen: Options > Keyboard, Mouse and Controller > Key Setup lists "Mark this moment" under Quake bindings, on Y. {tags:flatscreen,menus,recording} {test:flat_trailer_tools}
  (now in: Turn on Advanced Settings > Body and Display > Recording (Window View) > Log Highlights: the window flashes ...)
- Flat-screen or VR: Start a few Survival Arena waves: no hitch as a wave starts, and no grunt stands frozen. {tags:flatscreen,vr,arena,enemies} {test:arena_run}
  (now in: Play three or four Survival Arena waves: the pacing feels right, no hitch as a wave starts, and no grunt ...)
- Flat-screen or VR: Run Advanced Settings > Graphics > Relighting > Relight These Maps on maps you have relit before: they are skipped. {tags:flatscreen,vr,graphics,menus} {test:vrarena_calm}
  (now in: In Advanced Settings > Graphics > Relighting press Relight This Map: the bar moves evenly to its end, and the ...)
- Flat-screen: Tick This Pose Only and edit the off-hand grip: only that pose changes, and its mark is amber. {tags:flatscreen,tools,enemies,weapons} {test:rigstudio_offhand_grip}
  (now in: In the Rig Studio, click the other square on the aimed shotgun (Pose Keys tool, O): it turns green and the ...)
- Flat-screen: Problems: switch Cosmetic on. The small errors appear. {tags:flatscreen,tools,enemies} {test:rigstudio_offhand_far}
  (now in: In the Rig Studio, press Problems > Scan This Humanoid: a bar fills, then each row says in plain words what ...)
- Flat-screen: Problems > Scan This Humanoid, then Stop: the progress shows, and only that kind is updated. {tags:flatscreen,tools,enemies} {test:rigstudio_problems}
  (now in: In the Rig Studio, press Problems > Scan This Humanoid: a bar fills, then each row says in plain words what ...)
- Flat-screen: Press Go on an off-hand grip problem, then see the same pose in play: the hand is in the same place. {tags:flatscreen,tools,enemies} {test:rigstudio_offhand_far}
  (now in: In the Rig Studio, click the other square on the shotgun, then File > Close Studio: the grunt standing in the ...)
- Flat-screen: Fire at the same panel again at once as player 2: the line does not come back for 20 seconds. {tags:flatscreen,splitscreen,menus} {test:vrstart_panels}
  (now in: In splitscreen in the hub, fire at a menu panel as player 2: a short line in player 2's part of the screen ...)
- Flat-screen or VR: As a guest in the hub, look at the Next Run panel left of the portal: it says the host chooses the run, its rows are dimmed, and clicking them does nothing. {tags:flatscreen,vr,multiplayer,menus} {test:vrstart_runpanel}
  (now in: As a guest in the hub, look at the Next Run panel while the host changes it: it says the host chooses the ...)
- Flat-screen or VR: As a guest in the hub, watch the Next Run panel while the host changes it: yours shows the same choices. {tags:flatscreen,vr,multiplayer,menus} {test:vrstart_runpanel}
  (now in: As a guest in the hub, look at the Next Run panel while the host changes it: it says the host chooses the ...)
- Flat-screen or VR: Multiplayer > New Game with UDP port 26000 open: the status says it is open. {tags:flatscreen,vr,multiplayer,menus} {test:hub_start}
  (now in: Host a game and open Multiplayer > New Game: under Room Codes, a line says whether port 26000 is reachable ...)
- Flat-screen or VR: Look at a teammate up close as they lean and turn: the gear moves with the body, with no floating hands or second gun. {tags:flatscreen,vr,multiplayer,body} {test:mp_coop_passive}
  (now in: Watch the other player up close, best a friend in VR, as they walk, lean, slide and aim: legs, head, gun and ...)
- Flat-screen or VR: Watch your friend take Quad, Pentagram, then Ring: each glow or fade covers the body and all the gear. {tags:flatscreen,vr,multiplayer,body,graphics} {test:mp_coop_passive}
  (now in: Shoot the other player, then let them take the Quad, the Pentagram and the Ring in turn: wounds show where ...)
- Flat-screen or VR: Join after the host has made craters: you see the same ones and can walk through them. {tags:flatscreen,vr,multiplayer,physics} {test:mp_geomod}
  (now in: Blast the wall between the start map's water and lava rooms, then let the other player join: you both see the ...)
- Flat-screen or VR: With the Toolgun out, look at the host's placed ladder and permanent prop: both labels show. {tags:flatscreen,vr,multiplayer,tools} {test:mp_coop_passive}
  (now in: As a guest with the Toolgun out, look at the host's permanent crate and ladder: each has a gold label. Move ...)
- Flat-screen: Run Update on an install without DLSS: it offers the download. {tags:flatscreen,installer,graphics} {test:hub_start}
  (now in: On an install without NVIDIA DLSS run Setup and add NVIDIA DLSS (the Update screen offers it): the last page ...)
- Flat-screen: Look at Setup's expansions without Quoth: it says why Quoth is unavailable. {tags:flatscreen,installer,mods,quoth} {test:hub_start}
  (now in: On Setup's Options page with only an old Arcane Dimensions copy in your Quake folder: its row says the copy ...)
- VR: With Force Grab Button on Grip, keep the grip squeezed as the thing arrives, or squeeze again: you catch it. {tags:vr,physics} {test:vrtutorial}
  (now in: With Force Grab Button on Grip, point an empty hand at a far rock, squeeze the grip and flick your hand up: ...)
- VR: Set Force Grab Aim to Palm: only what your open palm faces lights up. {tags:vr,physics,menus} {test:vrtutorial}
  (now in: At the tutorial's Force Grab panel set Force Grab Aim to Palm: only what your open palm faces lights up. Set ...)
- VR: Set Force Grab Leniency to 2.00: far things and ones well off your aim light up too. {tags:vr,physics,menus} {test:vrtutorial}
  (now in: At the tutorial's Force Grab panel set Force Grab Leniency to 0.50 and point round the tables: only near ...)
- VR: In the tutorial's settings room, change a setting on the Force Grab panel and pull a rock from the table: the change is felt at once. {tags:vr,physics,menus} {test:vrtutorial}
  (now in: At the tutorial's Force Grab panel set Force Grab Aim to Palm: only what your open palm faces lights up. Set ...)
- VR: In Multiplayer > VR and Flatscreen choose a skill, visit Desk Player Audio and go back: your choice is kept. {tags:vr,menus,splitscreen} {test:hub_start_test}
  (now in: In Multiplayer > VR and Flatscreen pick a skill, open Desk Player Audio and go back: the skill is still ...)
- VR: Listen with both seats in play: no sound is doubled. {tags:vr,splitscreen,audio} {test:mp_coop_flatseat}
  (now in: Have the desk player walk away and shoot: you hear them more quietly than yourself, and no sound twice. Set ...)
- VR: Watch your friend walk and use a weapon: no jitter in the hands, no jumps. {tags:vr,multiplayer,body} {test:mp_coop_passive}
  (now in: Watch the other player up close, best a friend in VR, as they walk, lean, slide and aim: legs, head, gun and ...)
- VR: As a guest, climb a moving platform: the host sees both your feet find it. {tags:vr,multiplayer,body} {test:mp_coop_props}
  (now in: As a guest, climb the big crate, then the slow lift beside it: your friend sees both your feet find each of ...)
- VR: Let your friend load a shell into your shotgun: the count goes up for both. {tags:vr,multiplayer,weapons} {test:mp_coop_passive}
  (now in: Let your friend swap your nailgun's magazine and push a shell into your shotgun: it feels natural for both, ...)
- VR: Turn off Advanced Settings > Combat > Armed Grunts > Players' Hands on Your Gun: your friend can't touch the gun you hold. {tags:vr,multiplayer,weapons,menus} {test:mp_coop_passive}
  (now in: Let your friend take the gun from your holster and touch the one you hold. Then turn off Players Take from ...)
- VR: Try Align to Target: Right comes close to 0 0. {tags:vr,tools,weapons} {test:posestudio_pages}
  (now in: On the Aim page, set Follow to Off Hand and move that hand: the gun turns to the red box. Then press Align to ...)
- VR: With SpaceWarp on, swing a weapon: its display and the wrist gadget stay attached. {tags:vr,quest,graphics,weapons} {test:quest_gibfight}
  (now in: With SpaceWarp on, strafe and turn near the walls and swing your weapons: no floating black squares, and the ...)
- VR: Shoot a rocket at a wall and look into the hole: it has a dark inside, and no wall is drawn across it. {tags:vr,quest,graphics,physics} {test:geomodx}
  (now in: Fire rockets and grenades into the walls in quick succession and look into the holes: they open at once, dark ...)
- VR: Switch Advanced Settings > Graphics > Models and Effects > Monster Armour: Flat Lights: the armour still looks good with it on. {tags:vr,quest,graphics,enemies} {test:quest_gore_close}
  (now in: On Advanced Settings > Graphics > Models and Effects, turn on Lean Monster Shading, then Monster Armour: Flat ...)

## Proved by a test, nothing left to judge (27)

- Flat-screen or VR: Start the game without -basedir from Setup's folder: no Remastered/Original question; it uses the Quake folder Setup recorded. {tags:installer} {test:hub_start_test}
  (a test proves it: startmode_test.sh case "record" (the folder Setup recorded is used; none, broken or gone: the engine's own search). Nothing to look at)
- Flat-screen or VR: with SteamVR closed, start the game in VR and, while "Starting SteamVR" waits, click the mouse and tap a few keys, then hold one key: when the wait ends (or you press Esc to stop it), nothing you pressed during the wait happens in the game, the held key does nothing until you press it again, and no menu opens by itself. {tags:vr,flatscreen} {test:hub_start_test}
  (a test proves all of it: startmode_wait_test.sh, both endings (found, cancel): clicks, typed keys, a held key and a pad pressed in the wait reach the game in neither half, no menu opens. Nothing left to judge)
- Flat-screen or VR: Host a co-op game on a map without its own weather and let a friend join: you both get the same random weather; his own Weather Effects Off turns it off for him alone. {tags:flatscreen,vr,multiplayer} {test:grass_cut_e1m3}
  (a test proves it: mp_test.py weathermode (a listen host and a guest on e1m3: the same kind and values of random weather; the guest's own Off is his alone). Nothing left to judge)
- Flat-screen or VR: open Debug > Cheats and Recording and press Infinite Stamina (right under God Mode; or type infstamina in the console): it says "Infinite stamina ON" and the page's top line lists Infinite Stamina; parry, shove, kick and strike the grunts as long as you like: the gadget's stamina row stays full, no tired gasp, your weapon is never knocked away and you never run slower. {tags:weapons,enemies} {test:agrunt_parry}
  (a test proves it: stamcheat_test.sh (vr_stamcheat_test: parry, shove, kick, blow and climb spend nothing, the row stays 100%, no slower running, the message and the off state); line 42, the same cheat, is ticked pass)
- Flat-screen: In ad_e1m1, step off the top of a wall ladder and climb down: you keep hold of it all the way. {tags:flatscreen,ad,physics} {test:ad_wall_ladder}
  (a test proves it: modladder_test.sh on ad_e1m1, "AD's ladder, flat: up and over, down from the top, down looking down")
- Flat-screen: Choose a new off-hand hotspot: Left Grip Place and Turn start at zero. {tags:flatscreen,tools,enemies,weapons} {test:rigstudio_offhand_grip}
  (Proved by the test vr_rigstudio_test_grip (vr_rigstudio_aimline.cpp): "the key's own grip offset kept, the second hotspot's starts at zero". Numbers in two fields, nothing to judge.)
- Flat-screen: Edit two off-hand hotspots in turn: each keeps its own edits. {tags:flatscreen,tools,enemies,weapons} {test:rigstudio_offhand_grip}
  (Proved by the test vr_rigstudio_test_grip: "an edit on grip 2 is grip 2's own", and the first grip's values unchanged and back with it.)
- Flat-screen: Stop a scan, close Compare and leave Rig Studio: no extra enemies are left, also after loading a save. {tags:flatscreen,tools,enemies} {test:rigstudio_problems}
  (Proved by the test vr_rigstudio_test_grid (vr_rigstudio_grid_test.inc): none left after a scan ended, a scan cancelled, the Compare window closed, a save loaded, the map changed, the studio closed.)
- Flat-screen: In the hub's hut, player 1 points at a panel while player 2 shoots: the shot is fired, and player 1's panel is not clicked. {tags:flatscreen,splitscreen,menus} {test:vrstart_panels}
  (Proved by worldui_seats_test.sh (vr_worldui_seats_test): "seat 2's fire is his shot", "and no click on seat 1's panel", seat 1's own fire still clicks.)
- Flat-screen or VR: With three or four local players, run changelevel vrstart: all arrive alive, side by side, facing the same way. {tags:flatscreen,vr,splitscreen} {test:split_coop}
  (Proved by spawn_spread_test.sh (vr_spawn_spread_test, 2, 3 and 4 seats and the desk seat): they arrive together by changelevel on the hub, alive, apart, on the floor, in sight of its only start and facing as it does.)
- Flat-screen or VR: Leave a friend's game and start the hub on your own: the Next Run panel has your own choices again, as you left them. {tags:flatscreen,vr,multiplayer,menus} {test:vrstart_runpanel}
  (Proved by mp_test.py guestpanels: "B left: his own panel, his picks, unlocked", and his picks in his config.)
- Flat-screen or VR: Host with vr_net_test_version 1 and join from another PC: the error names the version you need. {tags:flatscreen,vr,multiplayer,menus} {test:hub_start}
  (Proved by mp_test.py version and version_old: a client with vr_net_test_version 1 is refused with the reason, and each side is told which release is older and which one to play.)
- Flat-screen or VR: Join a friend who plays another campaign, then leave: your own campaign and autosaves are as before. {tags:flatscreen,vr,multiplayer,mods} {test:mp_coop_passive}
  (Proved by mp_test.py campfollow: the server's campaign and its autosaves while joined, your own campaign again after leaving (Dissolution, Quake; Quoth with its own folders).)
- Flat-screen or VR: Spin the revolver: the other window shows the spin and the return. {tags:flatscreen,vr,multiplayer,weapons} {test:mp_coop_guns}
  (Proved by mp_test.py wpnsync: "A sees B's revolver spin" and "A sees B's revolver home after its spin", in the turn drawn on the other's screen.)
- Flat-screen or VR: As a guest, look at Explosion Strength and Materials: locked to the host's until you leave. {tags:flatscreen,vr,multiplayer,menus} {test:mp_geomod}
  (Proved by mp_test.py rules: the server's blast and material settings hold for the guest (vr_geomod_explosion_scale, vr_blastkind_rocket, vr_blastmat_metal are in its list), their rows locked and dimmed, his own back after leaving.)
- Flat-screen or VR: Hit a lamp without breaking it: your friend stays in the game. {tags:flatscreen,vr,multiplayer} {test:mp_lamps}
  (Proved by mp_test.py geomod: the guest was thrown out by the lamp's message ("Illegible server message 127", archive/ROUND28.md), 12 passed and 5 failed before the fix, 40 passed after; shootlights checks lamps on the guest too.)
- Flat-screen or VR: Go to the next level online with your flashlight on: it starts switched off, where you wear it. {tags:flatscreen,vr,multiplayer,body} {test:mp_flashlight}
  (Proved by mp_test.py levelkeeps: an online client's lit flashlight is out on the next level, worn where it was.)
- Flat-screen: As a guest, turn off flat mantling, then ropes: only your own controls change. {tags:flatscreen,multiplayer,menus} {test:mp_coop_passive}
  (Proved by mp_test.py prefs: vr_flat_mantle and vr_flat_rope off for one player, the other's still on, as the server reads them.)
- Flat-screen or VR: Spawn, scale, lift, freeze and remove a crate: the host sees each step. {tags:flatscreen,vr,multiplayer,tools,physics} {test:toolsync_mp}
  (Proved by mp_test.py toolsync: a guest spawns, scales, lifts, freezes and removes a crate, and both players see each step.)
- Flat-screen or VR: Disconnect while you hold a crate: it drops. {tags:flatscreen,vr,multiplayer,tools,physics} {test:toolsync_mp}
  (Proved by toolsync_split_test.sh, "leave": player 2 leaves while holding a crate with the physgun, the server lets go of it and it falls (toolgun::clientDropped, the same path for a guest).)
- Flat-screen or VR: Place a rope: it hangs where the preview showed it. {tags:flatscreen,vr,multiplayer,tools,physics} {test:mp_coop_passive}
  (Proved by mp_test.py toolsync: "B's preview matches the server anchor" for a guest's rope.)
- Flat-screen: Install with Snap 45, Left-handed and Medium: the game starts with all three. {tags:flatscreen,installer,menus} {test:hub_start}
  (proven by Misc/quakevr/settings_page_test.py: vr_snap_turn 45, vr_handedness 2 and graphics preset Medium set through qvr-setup settings, the game started on that install and each value read back ('game 1: ...'); nothing left to judge)
- Flat-screen: Change Turning in the game, then only Turn Speed in Setup: your Turning choice stays. {tags:flatscreen,installer,menus} {test:hub_start}
  (proven by the same test's 'game 2': vr_snap_turn changed to 90 in the game, then only vr_turn_speed set in Setup: 90 is kept and the speed applied)
- Flat-screen: Uninstall: the shortcuts are gone. {tags:flatscreen,installer} {test:hub_start}
  (proven by the installer's self-test 'install, verify, update, uninstall: end to end from a zip': every shortcut removed, the Start menu folder gone, a foreign shortcut kept; nothing left to judge)
- VR: Have the desk player open the menu and the console, then quit: your game goes on throughout. {tags:vr,splitscreen,menus} {test:mp_coop_flatseat}
  (proven by Misc/quakevr/seat_mixed_test.sh (vr_seatmixed_test.cpp 1446-1539): the desk player's menu and console open in their view only, the server's time goes on and the headset player walks meanwhile, Quit takes only the desk player out)
- VR: Save a snapshot, change the pose and restore it: the pose is back. {tags:vr,tools} {test:posestudio_pages}
  (Proven: vr_posestudio_test_pages checks Save New, Restore ('Snapshots: Restore, the grips as saved') and Forget; the pose is back or it is not, nothing left to judge.)
- VR: On Motion, change a limit: Save gets a star, and Reload brings the old limit back. {tags:vr,tools} {test:posestudio_pages}
  (Proven: vr_posestudio_test_motion checks the star on Save after a change and 'Reload: the limit as in the file'; nothing left to judge.)

## Gone or only a note of a change (1)

- Flat-screen or VR: Advanced Settings > World > Destructible World cycles Off, Normal, Unrestricted (no "Extreme"), and its help explains Unrestricted. The hub's Next Run panel and Run Setup's Destruction row say Unrestricted too, and typing "extreme" or "unrestricted" in the menu's search finds the row. {tags:vr,flatscreen} {test:hub_start}
  (a rename, nothing to judge: the three choices are Off, Normal, Unrestricted in vr_menu_rows.inc (vr_geomod), the Run Setup and hub panel row has "Unrestricted" (vr_menu_runsetup.inc:273), and the search finds the row by "extreme" and "unrestricted" (vr_menu_search.inc:503-504))
