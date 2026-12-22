# A weapon's state: one copy, the record's

Where a weapon's state is kept and the rules for touching it (current). The author's request (2026-12-02): "the state of
the weapon should be defined in a single place and it should be shared regardless of where or whether I'm using the
weapon in my hand or holding it from any arbitrary part of it or if it's a prop or if it's embedded so that there is no
possibility of the state being inconsistent between all these states".

## The model

- **The record** (`.weaponinst`, Quake/game/vr_weaponinst.cpp; fields `wi_*`) is the weapon. Its clip (`wi_clip`), its
  attachment (`wi_attach`), the heavy revolver's chambers, cylinder and turn (`wi_rv`, `wi_rv_open`, `wi_rv_at`,
  `wi_rv_ofs`, `wi_rv_spin`) live there and nowhere else. Every mode points to the same record:
  - in the hand: the player's `weaponinst` / `weaponinst2` (by its grip, or carried anywhere: `QVR_WPNFLAG_FOREGRIP_CARRIED`);
  - holstered: `holsterweaponinst0..5`;
  - a prop lying about, thrown, in flight, stuck in a body: the `thrown_weapon` entity's own `weaponinst`.
- **The entity's flags and frame** (`weaponflags`, `frame`) are the other half: a super shotgun broken open
  (`QVR_WPNFLAG_SSG_OPEN`), a magazine out (`QVR_WPNFLAG_NOMAG`). They move with the weapon (CreateThrownWeapon copies
  them off the hand once; the pickup copies them back) and are never kept per hand. The hand-only bits
  (`FOREGRIP_CARRIED`, the saw's state) stay off a prop.
- **Interactions act on the weapon wherever it is.** A gun stuck in a body by its bayonet and held by its handle has its
  frame run on the empty hand that holds it (Quake/game/vr_propfire.cpp: `VR_PropFire_Begin` puts the gun's weapon, flags,
  record and frame on the hand, `End` takes them back): fire, eject, the revolver's cylinder, the super shotgun's break,
  and (wpnstate) a round brought to it by the other hand (`VR_Reload_HeldFrame`) and the pouch's kind for it
  (`VR_Reload_PouchKind`). The view gives that hand the stuck gun's loading port (vr_view.cpp `embeddedLoadPorts`).
- **What the hand holds it by is part of the hold, not the gun.** A hand that stabbed a weapon in holding it off its grip
  is marked on the stuck weapon (`vr_hold_offgrip`); the server's `vr_embed_handle` leaves it off the handle bit, the view
  keeps the hand where it held the weapon a moment before (vr_view_hands.cpp: setupHand's note, `embedPinStep`), and
  pulled out it comes back carried there (`VR_Embed_Free`: `vr_grab_by_handle` only for a hand on the grip).
- **Drawn from the record, wherever it is.** The hands draw their revolver from `STAT_QVR_REVOLVER*` (the record's, via
  `.vr_rv_hud`); a revolver not in a hand whose record has its cylinder out is sent as `U_QVR_SSGOPEN`'s byte
  (vr_server.cpp `revolverOpenByte`) and drawn swung out (vr_view.cpp `setupWorldRevolvers`); a super shotgun lying open
  likewise (`setupWorldSsgs`).

## Rules

- Never reset or change a record's state because it left a hand, a holster or a mode. (The bug this replaced:
  `VR_Revolver_HandFrame` closed the record its hand had last when the hand's weapon changed: letting go of a stuck
  revolver swung its cylinder home.)
- A new per-hand field that mirrors a record's state for drawing is a derived value, written each frame from the record
  the hand holds; it never decides the record's state.
- The check `weapon_state` (Tools/qvr_checks, Misc/quakevr/weapon_state_check.py) fails on a record written through
  another entity's remembered record (`E (h)->rvh_inst.set (&qfields::wi_...)`), and on a new file (or more writes) writing
  records' state fields past the reviewed baseline (Misc/quakevr/weapon_state_writers.txt; `--accept` once reviewed).

## Tests

- `vr_systems_test 41` (Quake/game/vr_wpnstate_test.cpp; Debug > Systems Tests > Weapon State Everywhere): guns and a
  sword by the grip or taken off the floor by a point along them, stabbed into a grunt: the stuck weapon is the hand's
  record, the hand drawn where it held it; the stuck revolver opens, empties, takes a shell at its port, and let go stays
  open, drawn open. Also `vr_systems_test 22` (embedghost) and `23` (propbayonet).

## Open

- (wpnstate3, done) A holstered revolver is drawn from its record: its cylinder out (and its shells) as the record has
  it (`STAT_QVR_HOLSTERRV0`, vr_server.cpp `revolverRecordByte`; vr_view.cpp `setupHolsterRevolvers`). A holstered super
  shotgun's break and a magazine gun's missing magazine were already drawn from the holster's flags.
- Another player's holsters (vr_mpavatar.cpp) still draw a revolver shut.
- (wpnstate3) A gun with a bayonet let go of from a still hand, hanging muzzle down, falls point first and sticks in the
  floor (QC AXESTICK_LEVEL, ~3.5 m/s against vr_embed_sword_speed's 2.5): the "~19 units up" of wpnstate2, not the
  player's colliders (his capsule, hands; no holster colliders) holding it. (bayostick, his answer: "Same behavior as
  any other pointy blade such as a dagger or sword": kept; a dagger or a sword dropped point down sticks the same, by the
  one point rule `stickByPoint`; dropped level, none sticks. `vr_systems_test 42`.)
- (wpnstate2, done) A pointed blade held nearer its point strikes with the end that leads the blow
  (`VR_Melee_ThrustsPointFirst` in `VR_Melee_FreeLine`): a thrust along it point first stabs; any other swing, the pommel.
  The test rig's take by the blade lands mid-blade (hs ~0.4), so test 41 checks the rule directly, not a blade-held stab.
- (wpnstate2, done) A stuck magazine gun held by its handle: the eject button takes its magazine out
  (vr_reload.cpp `VR_Reload_HandFrame`, in the PropFire bracket).
- (wpnstate2, done) A weapon dropped not at a release (a pickup's swap, a disarm, a scripted drop) falls from the hand
  with its motion, not thrown with the last release's estimate (`VR_Throw_Stale`).
