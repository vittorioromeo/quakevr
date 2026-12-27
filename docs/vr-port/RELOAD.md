# Immersive manual reloading

The author's request (2026-10-07): a third reloading mode, "manual-immersive", next to today's holster reload
("manual-simple") and "off": a pouch on the front of the belt hands out physical ammunition (shells, magazines,
grenades, rockets) for the gun held in the other hand, and that ammunition goes into the gun by hand. Built in four
phases on 2026-10-07/08, the author testing after each (the plan as written, with the state of the
game before it: [archive/RELOAD_PLAN.md](archive/RELOAD_PLAN.md)).

## Architecture

The server's game code owns every rule; the engine supplies what only the client knows (where the hands, the pouch and
the gun's port are, as drawn) and draws.

- **Client (engine).**
  - The front pouch's place (vr_body.cpp `ammoPouchPosition`, like `pouchPosition`: on the front of the belt between
    the hip holsters, carried by the pelvis, `vr_ammo_pouch_x/y/z`) and the hotspot `HS_AMMO_POUCH` (12) when a hand
    is in its zone (`vr_holster_zones`, archive/ROUND22.md "Holster zones": a box sized from `vr_ammo_pouch_thresh`, the zone
    the hand is deepest in; never a hand holding a gun, which goes to a holster).
    Every place that lists hotspots learns it (vr_climb.cpp, vr_flashlight.cpp, vr_selfcollide.cpp; QC
    `VRLetGoDropsAt`, the unholster ignore list, `VR_Carry_AtHolster`).
  - Its drawing (vr_view.cpp `setupAmmoPouch`: `progs/vrpouch_ammo.mdl`, turned by `vr_ammo_pouch_pitch/yaw/roll`,
    scaled by `vr_ammo_pouch_scale`, lit up while a hand is at it; frame 0 with ammo for the other hand's gun, 1 empty).
  - Each gun's **loading port**: a new anchor per weapon slot (`lport_av` + `lport_x/y/z`, vr_weapons.inc; -1: none),
    placed as drawn like the muzzle, sent with each move (`VrMove::loadPort`) to `.loadportpos`/`.offloadportpos`
    (vr_server.cpp). The hand without a port sends its hand position (the game never reads it then).
- **Server (Quake/game/vr_reload.cpp).**
  - `VR_Reload_Mode()`, `VR_Reload_Immersive()`, `VR_Reload_ManualFor(weapon)`: which weapons load by hand (phase 1:
    the shotgun). Holster, button and flick reloads skip those weapons in immersive mode; every other weapon keeps
    the hip-holster reload (mode 2's rule).
  - The pouch: per hand per frame (`VR_Reload_HandFrame`, from W_Frame beside the grenade pouch's): the arrival tap,
    the take on a grip press with an empty hand (what it gives: the ammo of the gun in the *other* hand), the empty
    knock when the reserve has none, nothing at all when the other hand holds no hand-loaded gun.
  - The ammo props (`vr_ammo_shell`, later `vr_ammo_mag`, ...): carried things (`VR_Carry_Setup`, force grabbable,
    Box3D bodies), each with its ammo id (`.vr_ammo_aid`) and count (`.vr_ammo_count`). While one is held, each frame
    it is checked against the other hand's port (`VR_Reload_HeldFrame`, from `VR_Carry_HandFrame`); let go of at the
    pouch it is refunded (`VR_Reload_LetGo`, before the carry's own let-go, as the grenade's).
- **The flat screen.** The same setting (`vr_reload_mode` and each gun's own): any mode but 0 is the hip trip there
  (FLATPLAY.md, "Reloading"). A gun whose own mode is Off while others reload is sent with a clip size of 0
  (`vr_server.cpp` `gunReloadOff`), so no readout shows it a clip, in VR too.
- **Multiplayer and co-op.** Everything above runs per player on the server: the pouch, the props and the counts are
  that player's; other players see the props as entities. The client sends only its hotspot and port points (as it
  does the muzzle). A loose ammo prop is anyone's: picked up, it goes into whoever's gun or pouch it is put in (it is
  ammo). The client draws the pouch by its own `vr_reload_mode` (as it decides today
  whether to show `clip/size`); a client whose setting differs from the server's sees a pouch that does nothing, or
  none: noted, a stat bit can fix it later if it matters. Bots (`!ishuman`) never reload, as today.

## Ammo accounting

- Taking ammo from the pouch removes it from the reserve at once (a shell: 1; a taped pair: 2; a magazine: its
  count, at most what the reserve has). The HUD and ammo screens update (`W_SetCurrentAmmo`).
- Loading it moves its count into the gun's magazine (its record, so it stays with the gun). A pair with one place
  left loads one and leaves a single shell in the hand. A full gun takes nothing (a dull tap).
- Let go of at the pouch: refunded (its count back to the reserve, up to the most carried: `VR_MaxAmmo`; what doesn't
  fit stays in the hand's prop and drops).
- Dropped or thrown: it lies about (a physics prop), can be taken again by hand or force grab, loaded, or put back.
  It is wasted only when it is gone: removed by the loose-ammo cap (`vr_reload_loose_max`, the oldest not held goes)
  or its time (`vr_reload_loose_time`, fading as small gibs do), or left behind at a level change.
- In a hand at a level's end: refunded (as an unarmed hand grenade), so nothing is lost by walking through a
  teleporter with a shell in the hand.
- A partly used magazine (phase 2) keeps its count; put back in the pouch it refunds that count.
- The mode switch never creates or destroys ammo: magazines keep what they hold whatever the mode.
- Two ammo kinds (ammomags, 2026-11-28; archive/ROUND26.md "ammomags"): in the headset a gun with two kinds fires the kind loaded
  in it (no ammo button); the pouch splits, the basic kind on its right half, the other on its left; a launcher's tube
  takes the other kind only once empty (no mixed loads: BACKLOG section 11; the plan is at the end).

## Model work per weapon

All generated by the repo's Python generators (mdlgen / mdlpolish, Quake palette indices, genguard), normal maps by
`bake_normals.py`; anchors checked by polish_weapons.py (points on the surface: anchors.py).

- **Front pouch** `vrpouch_ammo.mdl` (new `make_ammo_pouch.py`, after make_pouch.py; by ammo and count since the author's notes: shells, magazines, cells): a wide belt pouch with an open
  top, shells' brass heads standing in a row in frame 0, flat and empty in frame 1. Later phases add frames (a
  magazine's lip, a grenade's head, a rocket's nose) chosen by the other hand's gun.
- **Shotgun** `v_shot.mdl`: a loading port under the receiver, in front of the trigger guard and behind the pump: a
  dark recessed opening framed by a steel gate (mdlpolish parts appended, the old vertices untouched), with its own
  anchor (`lport_av`: a point on the surface, vr_anchor.hpp).
- **Shells** `vr_shell_live.mdl` (an unfired shell: closed star crimp) and `vr_shell_pair.mdl` (two side by side,
  taped round the middle), made once by a generator (removed) and edited in their .blends since (`vr_shell_live`, `vr_shell_pair`).
- Phase 2: nailgun (a drum magazine under it, from the rotating pickup's look), super nailgun (a box magazine on its
  inner (left) side, raised 22 degrees: the author moved it from the outer side, 2026-10-07), thunderbolt (a cell under
  it); magazine props for each. The nailgun's and super nailgun's magazines (`vr_mag_nail` and the other `vr_mag_*`
  .blends) show the stack's top two nails as models, as the nail pistol's do: lying point forward, staggered, half out
  of the feed lips (the lips' top a dark mouth); the lava nails' red-hot (skin 1). Seated, the nails sit inside the gun,
  past the seat. Their fill shows (archive/ROUND22.md, "Empty magazines hide their top nails"): the three nail
  magazines' models (the props and the seated ones; the `vr_mag_*` .blends keep the frames) have frame 0 with both top
  nails, 1 with the upper one alone (the next to feed), 2 with none (a gone nail's vertices at one point inside the
  lips; frame 0, the bodies and every grip and seat point unchanged). The frame is picked from the rounds in it (2 or
  more: 0, 1: 1, 0: 2) by `VR_Reload_MagNailFrame` in `VR_Reload_SetModel` (a loose, held, dropped or ejected magazine's
  entity frame: sent and saved as any entity's, from its `.vr_ammo_count`) and by vr_view.cpp `magFrame` for the seated
  ones (the hands' and holsters' guns' clip stats; a lying gun's unknown: full) and the pouch's (vr_pouchitems.cpp
  `Item::rounds`: the last one the reserve's rest). The cell has one frame.
- Phase 3: a loading port under the grenade and proximity launchers.
- Phase 4: the rocket launcher's breech at its back end; a rocket prop.

## Menu

A new page, **Reloading** (Weapons hub, beside Immersion Settings' reload row, which stays and gains "Immersive"):

- Mode (Off / Holsters (All) / Holsters (Hips) / Immersive), Ammo Screen hint.
- Phase 1: Shell Pairs (taped pairs from the pouch), Port Leniency (units), Pouch: Show, X, Y, Z, Reach, Pitch, Yaw,
  Roll, Size; Haptics Strength, Sound Volume; Loose Ammo: Most, Time; "Shell Pose: Held Object Offsets" (open the
  props page with a shell in hand).
- Phase 2: Pull Force, Pull Wrist Snap, Bump Force, Eject Button.
- Debug > Tests: Reloading (give shells, take a shell into each hand, load the held shell, drop it, put it back,
  print the counts, the self-test).

## Tests

Headless (mock hands, `vr_fixed_frames 1`), per phase:

- Self-test `vr_reload_test N` steps printing `reload: PASS|FAIL <what>` and the counts: take a shell (reserve -1,
  a `vr_ammo_shell` in the hand), load it (magazine +1, prop gone), load until full (the ninth refused, reserve
  unchanged), put back (reserve +1), drop (reserve unchanged, prop on the floor), force grab it back, a pair (2/1),
  empty reserve (nothing given), level end refund.
- Mock-driven end to end: the hand moved to the pouch (`vr_mock_hand_to main ammopouch`), grip, moved to the other
  hand's port (`vr_mock_hand_to main lport`), the magazine +1; to a lying shell (`nearest vr_ammo_shell`), grip.
- The mode switch: modes 0/1/2 behave as before (the holster reload of the shotgun works in 1 and 2, the pouch gives
  nothing; mode 3 refuses the shotgun's holster reload and the button, and reloads the nailgun at a hip holster).
- Regressions: `eval.sh` (weapons and hands touched), e1m1 smoke, `vr_test_weaponinst` steps, the loaded map guns
  scripts (`Misc/quakevr/loadedmapguns/*.ps1`), `vr_menu_path_check maps/vrcalibration.map`.
- Pictures: the pouch on the body and the shotgun's port close up, before and after, one composed image.

## What was built (the plan's phases)

1. **Mode, pouch, shotgun** (done 2026-10-07: archive/ROUND21.md, "Immersive manual reloading, phase 1"): the mode (default Immersive, `vr_cfg_version` migration of the untouched
   default), the front pouch (drawn, placed, sized, turned), the shotgun's port, the shell props (single, taped pair),
   the pouch take / put back / waste, force grab of loose shells, haptics and sound, the shell's pose (its prop slot),
   loading with a leniency, the Reloading page and the Debug test aids. Other guns as before (the hip holster reload).
2. **Magazines** (done 2026-10-07: archive/ROUND21.md, "Immersive manual reloading, phase 2"): nailgun, super nailgun,
   thunderbolt: magazine models and props, a magazine in the gun (drawn while it is in), the three ejects: B/Y on the gun's controller; the other hand pulling it out with force and a wrist snap
   (thresholds on the page); a bump with a fresh magazine (the "Iraqi reload": the old one knocked out, the new one in).
   A partly used magazine keeps its count.
2b. **The immersive super shotgun** (done 2026-10-07: archive/ROUND21.md, "Immersive reloading: the super shotgun broken
   open"; as planned, plus the two-hand pry and the close options): with immersive reloading
   on, the super shotgun's shells stay in after firing (two spent shells in the barrels); the flick only breaks it open
   and throws the spent shells out, and the model stays visibly broken open (a hinged-open pose or frame) until it is
   closed (a flick back up, or the hand snapping it shut); the pouch always gives a taped pair for it, loaded into the
   open barrels at an adjustable hotspot (its own load point, radius and offsets, as the other guns'); closed with two
   in, it fires again. With immersive reloading off (or the mode not Immersive), the flick keeps ejecting and reloading
   as today. Tests: the flick only opens (no reload), spent shells out, the pair at the barrels loads 2, closing.
2c. **Loose rounds by contact** (done 2026-10-08: archive/ROUND21.md, "Reloading: loose rounds load by contact"): shells and
   magazines lying about, dropped or thrown go into the gun they meet at its load point, lying the right way (the
   engine sends each port's axis and the way its opening faces; Load Loose Rounds, Loose Leniency, Loose Angle);
   tests: contact_test.sh.
3. **Grenade and proximity launchers** (done 2026-10-08 with phase 4, as the author asked instead
   (vrfiringrange_2026-10-07_22-18-57): front loaded at the muzzle, archive/ROUND21.md "Reloading: the launchers loaded at the
   muzzle"): the front pouch gives the launcher's grenade (its other ammo mode's multi-grenade) or a proximity grenade,
   put butt first into the muzzle (a proximity grenade any way round), held or loose; the back pouch stays. Not armed:
   a round, not a hand grenade (lying about, a shot sets it off). Since (archive/ROUND21.md, "One grenade from either pouch"):
   the two pouches' grenades are one thing, armed by the pin or loaded while unarmed, either pouch's (a proximity
   grenade armed and let go of is a mine).
5. **Pouch reloading** (done 2026-10-13: archive/ROUND22.md, "Pouch reloading"; the author: dual-wielded super shotguns
   with manual reloading, no free hand to fetch shells): a gun brought to the pouch by its load point takes its rounds
   from the ones drawn standing in it (`view::ammoPouchRounds`, sent as `VrMove::ammoPouch`; `VR_Reload_PouchFrame`).
   The super shotgun broken open: its breech among the shells at any angle fills its empty chambers. The shotgun: its
   port facing down onto the shells' heads, a shell per touch. The nailgun, super nailgun, thunderbolt: only with the
   well empty, the well along the magazines standing in the pouch, a fresh magazine. Not the launchers (their rounds
   stand nose up; they load butt first). Per-gun toggles and leniencies on the Reloading pages; at a holster the holster
   wins. Tests: pouch_test.
4. **Rockets** (done 2026-10-08, at the muzzle instead of the back end, as the author asked): a rocket prop (the
   multi-rocket in the other ammo mode) loaded butt first at the muzzle, one at a time up to the magazine (4); thrown
   rockets don't light, but a shot (hitscan, a nail, a blast) sets them off, lying about (the launcher grenade's blast).
   The pouch's frames show the rounds since (archive/ROUND21.md, "One grenade from either pouch"): up to 3 rockets, 4 grenades,
   4 proximity grenades, as many as the reserve has.

## Not built: mixed loads in a launcher's tube

The author, 2026-11-28; blocked for now by their decision (BACKLOG section 11). About 1 to 2 days (archive/ROUND26.md "ammomags"). Today the
tube takes the other kind only once empty (`VR_Reload_GunTakesAid`).

- Each round's kind in tube order, as a bitmask on the weapon's record (bit i the i-th round from the muzzle), pushed at
  `VR_Reload_LoadInto`, popped per shot (last in, first out). Saves come free.
- `W_AttackImpl_Fire` picks by the next round's kind; the flag, the model, the HUD's tile and `currentammo` follow it.
- Every refund by kind: `VRTryUnloadWeapon`, holsters and the level's end, the eject, flat play's unload and procedural
  reload, the gun as a prop (`VR_Reload_IntoProp`), `VR_FlatReload_CycleIn`.
- The ammo screen and gadget show "2 + 1" or the next kind; flat play's N chooses what the next reload pushes.
- Tests: load 2 rockets and 1 multi, fire 3, refunds per kind, a save mid-tube.
