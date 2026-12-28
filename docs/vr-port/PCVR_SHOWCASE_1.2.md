# The Spillway · Quake VR UNLEASHED 1.2.0

Run **`vr_scenario spillway`** for the PCVR recording tour. It starts you empty-handed with empty weapon holsters and sets up rain, movement, destruction, immersive reloads, combat and invulnerability. Use **`vr_scenario stop`** when finished. Loading `map vrspillway` directly uses your usual rules.

## Working a take

- Follow the brass arrows. At the ends of the long galleries, turn through the side arch. The first turn is right, the next left, the last right.
- **Look left** at each stop. The panel and small stand sit beside the numbered sign. Each tablet has a permanent list for that spot, even if you move it. Read it on the stand, grip it or force-grab it. Aim the other hand at a row and press the trigger to tick or untick. Leave the tablet behind. There are no pages to turn.
- **Restock** delivers the named equipment again. Clear the bench before ordering. Opponent buttons replace the local cast. Let go of the old target first. Dropped gear and debris can remain.
- **Retake (reload map)** rebuilds the *entire level* and places you back at that stop. You lose held gear and previous destruction. Checkmarks survive the reload for the session. Use `vr_spillpad clear` for a fresh checklist. Each retake is solo only.
- **Jump to a take** with `vr_spill 21 reset` for the flood lock or `vr_spill 22 reset` for the foundry. Substitute any number from 1 to 32. The tour works in one continuous pass. You can also record individual rooms this way.
- For a shorter cut, skip an encounter by walking through without calling the opponent. Leave quiet beats for the dry click, cylinder, thunder, drill, rush of water and final slipgate.

## 01–08 · From the pines to the pumps

| Stop | Action and framing |
| --- | --- |
| 01 Wall run | Approach the left wall at an angle. Jump, then jump again next to the wall to kick onto the raised landing. A spectator insert makes the bounce easy to see. |
| 02 Low beams | Show the 40-unit gap at eye level, then physically duck under. Rise in the sunlight. |
| 03 Crawlspace | Get low enough for the 20-unit duct. Pull yourself forward with your hands. The right edge of each outdoor obstacle is a walking bypass. |
| 04 Blackout | Pick up both super nailguns at the entrance. Sweep the ceiling lights, then rake the banks of CRTs at eye level. Let the barrels coast to a stop. |
| 05 Cloudburst | Show the dry stone inside the inlay. Pick up the rocket launcher and shoot the thin roof over the tile. Follow the rain down to the wet relief. **Cue lightning** is optional and respects the flash setting. |
| 06 Pilot light | Frame the lighter against dark iron. Flick it, blow it out with the microphone, then relight it. |
| 07 Dazzle | Call the grunt and shine the flashlight at his face. Pull him down by the arm, step sideways to show him aiming from the floor, then steal his shotgun. |
| 08 Last rounds | Order the three-round nail pistols. Leave one near the empty-handed grunt and keep the spare away. Call the pair, wait for the click and discard, offer the empty gun back, then reload it and offer it again. Keep the witness in view. |

## 09–16 · Intake and workshop

| Stop | Action and framing |
| --- | --- |
| 09 Intake cage | Call the wall zombie. Throw a wooden crate at it. Let it get up. |
| 10 Joint test | Grab a fresh zombie at the torso and forearm. Pull apart, then flex the severed elbow. Call an axe grunt and try swinging the arm. |
| 11 Overdrive | Try the same pull on a grunt, order Quad and repeat. The tour uses the zombie or power-up rule. |
| 12 Stamp mill | Put a ragdoll limb across the low die. Step back to the panel and cycle the press. The side button can also be shot. |
| 13 Specimen | Order a gun and call a carrier. On death the infected grunt drops its gun and a dog rises. Let the audience see it before explaining the toolgun setting. |
| 14 Bayonet vise | The rack delivers a shotgun, socket bayonet, dagger and super shotgun. Try both attachments. Fire while lodged, then break open and reload the super shotgun in place. |
| 15 Six shooter | Spin the heavy revolver, flick the cylinder open, eject and load two at a time. Repeat on the bench. |
| 16 Hot nails | Try a torch at the muzzle. With Rogue installed, request the lava nails and nail pistol, switch under the slide and reload to reveal the magazine. |

## 17–24 · Destruction and the waterworks

| Stop | Action and framing |
| --- | --- |
| 17 Firebreak | Brush the grass, cut it, then use the lighter near the low branches. Keep the wind and the tips of the trees in frame. |
| 18 Store door | Fire into the wooden double door from the loading mark before approaching. Drag a large section and throw a small one. Go through the gap. |
| 19 Bore site | Hold the drill with both hands. Bore through timber. Pause on the glowing bit and the edges of the cut. |
| 20 Reservoir | Climb the steps on the right. Throw lit dynamite at the thin marked wall. Watch the upper pool drop and the receiving trough rise. Restock the crate and barrel to show buoyancy. |
| 21 Flood lock | Take a launcher and stop just short of the gap. Aim up between the two brass strips, into the **underside** of the blue tank. Let the cascade fill the pit. Swim right to walk up the submerged stair or stay central and mantle out. Near-left steps give another attempt if you fall early. |
| 22 Foundry | Order a fresh pair and frame both enemies through the bars. Fire above the rail into the underside of the red tank. Keep the muzzle out of frame as the lava falls. Go around the outside. **Retake** before spawning a second pair into a dry cell. |
| 23 Cold plunge | Heat a nailgun, dunk the muzzle and listen for the hiss. Call the ledge grunt and dislodge one hand. Demonstrate a shotgun mantle from the water. |
| 24 Chain ferry | Swing over the channel. Try the horizontal traverse on the right. Cut the low exit rope with an axe. |

## 25–32 · Turbine floor and return

| Stop | Action and framing |
| --- | --- |
| 25 Plate range | Call the armoured scrag and aim for one tail segment. Compare the adjacent plates. A fiend is available for a second take. |
| 26 Gold guard | Call the two super-shotgun grunts. Identify the gold elite and compare their reloads. |
| 27 Riposte | Request a sword and parry the enforcer. Switch to the hammer grunt and watch the wind-up. |
| 28 Footwork | Call a grunt. Front kick, duck and sweep, then look down and stomp. A side-on spectator insert works well for tracked feet. |
| 29 Heavyweights | Try shoving a grunt and an ogre. Swap the saw and launcher for the drill and nailgun. |
| 30 Quench tank | Drill low through the divider between water and lava. Wait for the steam to clear. Blast out the obsidian plug. |
| 31 Breach | Open a person-sized hole in the thin wall. Step through and turn to show the thickness. |
| 32 Home signal | Aim the teleport arc through the violet gate. Hold on the landing ghost, walk through and finish back at the pines. |

## Build and verification

Generate the local texture WAD with `python Misc/trenchbroom/make_id_wad.py` and the hub pine, hub ground and destruction WADs with their generators if missing. Run `python Misc/quakevr/make_vrspillway_map.py --compile --check 5000`. This also generates the tablet model and the hall's two CRT faces. Keep the glass boundaries in [screens.txt](../../quakevr/data/screens.txt) aligned with the artwork if editing either display. The [station manifest](../../Quake/vr/vr_spill_stations.inc) supplies both the map signs and the game's menus and tablet text. Rebuild the map and game together when changing it.

Use [spillway_test.py](../../Misc/quakevr/spillway_test.py) with a disposable mock base and the expansion content. Add `--retakes` to both generation and checking for the full loop. The mock tests use controlled cuts for repeatable pool checks. Rehearse aim, comfort, sound and the microphone in the actual headset.

## Rehearse with the existing scenes

Start with **Update highlights > TRY IT OUT** on the main menu for destruction, melee or ropes. For a specific test, run `vr_scenario highlight_destruction` in the console, replacing the last word with an ID below. Use `vr_scenario reset` to repeat and `vr_scenario stop` to end the test. These scenes can change maps, grant invulnerability, suppress enemy targeting or force odds. Use them to practise the shot and check normal gameplay separately.

**First rehearsal, about two minutes.** In the Destruction Yard, pick up a stick of dynamite from the bench behind spawn. Try the lighter under cover, then walk to the LIGHTS OUT board. Break the lamps and open the roof with the rocket launcher. Check the recording for a visible change on the floor, clear commentary and a distinct sound when each lamp goes out. START OVER restores the yard. If microphone noise suppression swallows the breath, cover the flame with your free hand for a second instead.

| Shot | Scenario IDs from [quakevr/scenarios](../../quakevr/scenarios) |
| --- | --- |
| Roof, water and obsidian | `highlight_destruction`, `geoflood`, `start_obsidian` |
| Force grab, weapon close-ups | `fg_grip`, `attach_bayonet`, `nplava`, `revolver_spin` |
| Shield, fall, disarm | `agrunt_flashblind`, `agrunt_ragfire`, `fall_disarm` (after beta 15 only, forces knockdowns and disables targeting) |
| Traversal | `highlight_ropes`, `telecarve_arc` |
| Duel and ogre | `highlight_melee`, `ogre_armed`, `ogre_armed_drill`, `armour_beasts` |
| Shared weapons and solo fallback | `mp_net_guns`, `mp_net_ssg` (host first, then join), `mp_coop_bot` |
| Optional pickups | `hub_arch`, `dwell_lance` (requires Dwell), `limbrip_zombie` (enables tearing for the test) |

## Other shots worth filming

Use these as swaps or short pickups. The first six fit the route without a new room. Each code in the last column goes after `vr_scenario` in the console. The scenes rehearse the individual mechanics. Use these separate scenes for mechanics that require a particular encounter or ruleset.

The scenes `pack_pull`, `grunt_dryfire`, `limb_blade_axe` and `grip_limbs` were added after beta 15. The beta 15 version of `ogre_armed_fists` places a two-handed rocket launcher beside the shotgun. Use a grenade launcher instead for the dual-wield take.

| Where | What to try | Commentary cue | Rehearsal IDs |
| --- | --- | --- | --- |
| Workshop | Fit your own dagger as a bayonet. Hold the fitted blade in a wall torch until the blade alone glows. Stab an ogre to ignite it. Remove the dagger and use it again. The pocket lighter can't heat metal. | “Which part do you think gets hot?” | `attach_dagger`, `blades` |
| Reservoir | Leave a dry, two-anchor rope above the basin. Blast the masonry under one anchor. Climb the resulting hanging rope, then take out the other anchor from solid ground. Keep the chain as a backup route. | “Can I turn that crossing into a climbing rope?” | `geomodropes` |
| Spillway lip | Push a plain enforcer over the edge. Let it catch the lip, then hit one hand. Pause while it swings from the other. The new interaction is breaking each grip. Ledge catches existed in 1.1. | “Watch the left hand.” | `ledge_hand_hit` lengthens the hang for practice |
| Plate range | Release an empty-handed ogre with a shotgun and grenade launcher on the floor. Let it kneel to pick up both. Repeat after taking both guns yourself and watch it box. Keep the guns close together. This rehearsal layout is **after beta 15**. | “I’ve made a terrible mistake leaving those there.” | `ogre_armed_fists` |
| Workshop to water | Fire a nailgun until the barrel glows. Dip the muzzle in the channel, listen for the hiss, then fire under water to show bubbles and no heat buildup. | “We’ve got water now. Let’s use it.” | `barrel_quench` |
| Last rounds | Leave a nearly spent nail pistol beside an unarmed grunt. Let it use the last rounds and discard it. Reload that same gun and drop it again. | “Does he remember this one’s empty?” | `agrunt_emptydrop`, `grunt_dryfire` for the post-beta-15 click |
| Joint test | Pull on a healthy fiend and let it shake you off. Hurt it, then repeat. Alternatively, lift a grunt by its backpack. | “Same grip. Same pull. Different result.” | `raggrab_fiend`, `pack_pull` |
| Joint test | Cut a limb with the axe. Let it hang from the edge and bend, then flick it loose. Try taking it off with the other hand. **After beta 15** for articulated limbs. | “I’m still holding the axe.” | `limb_blade_axe`, `grip_limbs` |
| Bench | Put an open revolver down. Spin the exposed cylinder, press the ejector and push it shut while the gun rests on the bench. | “I’m not even holding it.” | `prop_guns` |
| Store door | Blow the door apart. Drag a large piece with both hands, then throw a smaller one. Give the door its own view so the audience recognises the pieces. | “That used to be the door.” | `doorgrab` |
| Catwalk | Throw an axe through a rope. For a second take, hold a sword still during an in-game drop onto a target. Save the rocket jump past two ogres for a wide, third-person bonus shot. | “Watch my wrist. I’m not swinging.” | `ropecut_throw`, `fall_stab`, `sword_rocketjump` |
| Catwalk exit | Wall-jump off a large crate and show it move. Repeat against an ogre. Cut to third person so the point of contact reads. | “What counts as a wall?” | `walljump_ents` |
| Plate range | Show a calm armoured scrag and knock off individual tail plates. Compare an elite and a standard grunt reloading identical super shotguns. | “Pick a plate.” | `armour_beasts`, `elite_reload` |
| Gatehouse | For a separate test with Arcane Dimensions installed, drop a flamethrower and cut its loose hose across the middle. Have the guest confirm where it parted. Show both views if available. | “Did it break in the same place for you?” | `mp_net_hose` (AD test scene, verify before scheduling) |
| Outtake | Use the toolgun's **Infected With** option to put a dog in an armed grunt. Kill the grunt and watch the dog get up as the gun falls. Identify this as a configured toolgun encounter. | “I can explain the dog.” | `agrunt_infectdog` |

**Keep the camera rolling after a takedown.** A mortally wounded gunner can fire a few wild shots before letting go. A falling monster may also grab a neighbour for support. The second behaviour predates 1.2 and now works later in the fall. These make good reactions if they happen naturally. The practice scenes `agrunt_deathgun` and `raggrab_dying` increase the odds.

**For a shorter cut**, keep the joint test, heat the bayonet during the existing gun demo and replace the second melee exchange with the ledge encounter. Save the other experiments for a longer cut or individual clips.

## Pickups if the pace allows

- **First choice with trackers.** After [SlimeVR alignment](SLIMEVR.md), nudge a loose tool with a foot, then sweep the grunt. Use a brief third-person spectator shot so the leg motion reads. Without trackers, use a stick kick and identify the input.
- **Without trackers.** Click the right stick on the default layout. Aim at the weapon for a disarm. Duck or use the crouch toggle and click again for a low sweep. Stand and look well down to stomp, or click in midair for a jump kick. Practise in `vr_scenario vr_kick`. The headset kick input and aimed stomp are new in 1.2. Landing on an enemy was already possible in 1.1.
- **If you have time for one more close-up**, let the grenade launcher ogre see you approach, shove you away and back up until it can fire. Hold the camera steady long enough to show the change of tactics.
- **Outside the route.** Give Dwell's Crystal Lance and Rotary Shotgun their own short insert if installed. Mention Quoth, standalone Quest, four-way flat splitscreen and Vulkan over the exit or in the description. Keep desktop frame generation and standalone refresh targets separate from PCVR performance.

## Last check before a take

In **Advanced Settings > Body and Display > Recording (Window View)**, try **Window View > Spectator Camera** at 60 fps. Record ten seconds of looking down, loading and turning. Check the actual capture for clipped hands, horizon motion, readable panel labels and headset smoothness. If the extra view is too costly, try a smoothed eye view. Check Recording Mode against any wrist messages you want to show. Record voice and game sound separately where possible. Test a normal spoken sentence near the lighter, a deliberate breath, then a loud shot. Leave room in the mix for the saw, shell latch and first rush of water.
