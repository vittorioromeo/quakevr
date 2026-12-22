# Mg3: the log

The task list with each task's acceptance test and what was built (2026-10-06 to 2026-10-08).
Moved here unchanged on 2026-12-22 and not updated since.
The live document is [../MG3.md](../MG3.md).

## 5. Tasks (all built, 2026-10-06..08)

Each task: ~1 worker run, own worktree, `bash <kit>/build.sh`, headless mock runs with the owned MG3 data
(`vr_campaign_native mg3`, `-nomapindex -noaddons`), a `vr_mg3_test` request in Debug > Tests where useful,
FGD coverage for every new spawn function, GPL headers kept, notes in the current ROUND file and EXPANSIONS.md.
Melee-touching tasks also run `eval.sh` (archived settings; no melee tuning).

### Phase A: foundation

- **M3-01 MG3 scaffold and entity checker.** `MG3_Campaign()` helper, `QC/vr_mg3_*.qc` files in progs.src, unarchived
  `vr_mg3_test` + Debug > Tests page, `Misc/quakevr/check_mg3_entities.py` (owned PAK read-only: per-map missing
  classes/fields, totals). Gate VR id1 rune/start2 logic and Honey flag meanings off for campaign 5.
  Accept: checker prints 47 missing / 1,397 placements; all 22 BSPs load exit 0 with no Host_Error; stock e1m1/hub smoke.
- **M3-02 Extended state slots.** Engine + QC parm51..56 (or named block), accessors, save/load, changelevel, `map`
  reset. Accept: seeded masks survive changelevel, completed save/load, death restart; new campaign clears; stock,
  Dopa and MG1 hand/holster/magazine carry tests unchanged. Dep: M3-01.
- **M3-03 Capacity helpers.** `VR_MaxAmmo`/`VR_MaxHealth` across items/weapons/client/grenades/backpacks/horde.
  Accept: stock caps identical (100/200/100/100, health 100/250); MG3 health 50 base, shells 50 etc.; Dopa/MG1 Nightmare
  50 rules still pass. Dep: M3-02.
- **M3-04 Upgrade items.** `item_upgrade_*` physical pickups, per-map bit, +10 and replenish, localized messages.
  Accept: one of each on map3 raises caps and refills; revisit map: no second award; map2b bit 14; carry through hub
  and save/load. Dep: M3-03.

### Phase B: world and progression

- **M3-05 Map triggers I.** trigger_always, door_relay, teleport_silent, multitouch, explosion_repeater, music,
  heal. Accept: secret6 31 silent teleports land on targets; secret2 60 repeaters fire; checker shows them resolved.
- **M3-06 Map triggers II and fields.** `health_target`, `aggro_target`, trigger_health_relay, trigger_lore (VR-readable
  text), `fog_sky_factor`. Accept: scripted damage to a health_target monster fires once at the threshold (map3);
  aggro group wakes together; lore text resolves localized. Dep: M3-01.
- **M3-07 Items.** armor shard, lavasuit, draughts (VR teleport comfort path), hell-knight head. Accept: shard adds
  armour at the official rate; draught moves the player to its destination; lavasuit protects in lava; map4 head puzzle opens its door.
- **M3-08 Runes and hub.** MG3 `item_sigil` bits, rune relays/counter, hub exits, inventory through hub (verify
  worldtype 0), boss route. Accept: four rune pickups give flags 1/3/7/15 and light the hub; counter opens the exit only
  at 4; secret2 -> boss; save/load keeps runes.
- **M3-09 Start, skill and Bloody Nightmare state.** start skill brushes, hub `trigger_relay_setskill` 0..4,
  bloodynightmare relays, BN serverflags, DecodeLevelParms BN strip rebuilt for hands/holsters, hub -> boss2 redirect,
  player 80% damage. Accept: skill 4 sets ACTIVE|DISCOVERED; changing skill clears ACTIVE; BN transition keeps only
  axe/shotgun(+Mjolnir/bloody SSG/armour) with consistent holsters. Dep: M3-02, M3-08.
- **M3-10 Endings and credits.** boss -> hub/NG+ map1, boss2 -> credits, map8/start endtexts, campaign 5 in the native
  completion menu. Accept: forced boss-kill test reaches each ending; credits menu shows Dawn of the Machine.

### Phase C: weapons

- **M3-11 Super Axe.** MG3 Mjolnir branch on WID_MJOLNIR: damage/zombie/debounce/gibs, lightning burst (Q2), pickup
  silent teleport, MG3 model offset. Accept: scripted swing damage 40 (zombie rule), burst uses 15 cells, gib on
  finishing hit; eval.sh canary unchanged. Dep: M3-01. **Built 2026-10-07** as a weapon of its own (decision 2:
  `WID_SUPERAXE`, MG3's model read in place from the owned pack in any campaign; archive/ROUND21.md, "Dawn of the Machine
  (MG3): weapons").
- **M3-12 Axe buttons.** `func_axe_button` with per-hand filter (Q1). Accept: map6 button opens on axe/Super Axe hand
  hit, not on a shotgun blast or a non-axe hand; map8 18 buttons all reachable by test. Dep: M3-11. **Built
  2026-10-07** with decision 1 (any melee blow, thrown things too; archive/ROUND21.md).
- **M3-13 Laser cannon (MG3).** behaviour deltas vs Hipnotic, MG3-PAK model resolution, no Hipnotic install needed.
  Accept: map2b laser pickup works with Hipnotic absent; bolts bounce/damage as source. **Built 2026-10-07**: the same
  weapon (`WID_LASER_CANNON`), MG3's 15/20 bolt damage in campaign 5 (archive/ROUND21.md).
- **M3-14 Bloody shotguns.** BN-only pickups, persistent bits (M3-02), model/skin swap, refire (Q4).
  Accept: BN new game collects bloody SG on map1, it survives changelevel/save and BN strip; non-BN game: pickup inert.
  **Built 2026-10-07** (decision 4: refire 0.28 s, 28 pellets; drawn as Quake VR's shotguns, their skins a BACKLOG
  item; the BN strip is M3-09's; archive/ROUND21.md).

### Phase D: monsters (registration per archetype: hit zones, decap head, ragdoll seeds, hulls, parry, knockdown, grapple, gibs, dummy, FGD)

- **M3-15 Infected group.** generic + army/knight/enforcer/hknight infected, transformation, single kill count.
  Accept: killing each infected spawns the right zombie/demon, kills +1 once; map2 counts match the checker. **Built
  2026-10-07**: a full model change (not upstream's modelindex swap), any campaign, the lying death knights (archive/ROUND21.md,
  "Dawn of the Machine (MG3): monsters").
- **M3-16 Rocket ogre.** Accept: spawns on map1, fires rockets, rocket parry, decap/ragdoll sane; frame-order check recorded.
  **Built 2026-10-07**: its own rig and head zone, any campaign with MG3's data, training dummy 19 (archive/ROUND21.md).
- **M3-17 Demodog.** Accept: kamikaze explosion damages player and neighbours; grenades; grab/throw explodes per source.
  **Built 2026-10-07**: its own rig, any campaign with MG3's data, training dummy 20; every death spills its grenades
  (beheaded or cut: a ragdoll, else gibs) (archive/ROUND21.md).
- **M3-18 Ranged knight.** Accept: projectile attack, parry, hit zones on rknight.mdl.
  **Built 2026-10-07**: its own rig and head zone, the death knight's tables, any campaign with MG3's data, training
  dummy 21 (archive/ROUND21.md).
- **M3-19 Orb.** Accept: flies/teleports, projectiles, death; no ragdoll; grapple rules. **M3-19..23 built 2026-10-07**
  (archive/ROUND21.md, "Dawn of the Machine (MG3): monsters II").
- **M3-20 Ghost, sacrifices, slime.** monster_ghost, misc_sacrifice + counter, monster_slime. Accept: map8 sacrifice
  count reaches its target; slime spawns tarbabies; ghost phases.
- **M3-21 MG3 lava man.** campaign-scoped branch of the existing class. Accept: map2b lava men behave per MG3; Rogue r2m* lava man unchanged.
- **M3-22 Super Shambler.** 2000 hp, lightning/plasma, children, health_target. Accept: map2 encounter scripted to
  death; children cleaned up; save/load mid-fight.
- **M3-23 Stock-monster deltas and BN behaviours.** MG3 changes in ogre/tarbaby/enforcer/shalrath/shambler/wizard/
  hknight/zombie (hanging), BN branches. Accept: per-monster BN test attack; stock campaigns unchanged (e1m1, hip1m1, r1m1 smoke).
- **M3-24 Chthon finale I.** boss_final spawn, phases, waves, teleport points, lavasuits. Accept: boss.bsp loads 0
  missing; forced phase changes teleport the boss; waves spawn.
  **Built 2026-10-07** (`QC/vr_mg3_chthon.qc`; archive/ROUND21.md "Dawn of the Machine (MG3): the Chthon finale"): Debug spawner 50,
  training dummy 40, `vr_mg3_ctest`; boss.bsp 0 missing.
- **M3-25 Chthon finale II.** trigger_boss_teleport (player, comfort fade), music, kill -> ending. Accept: scripted
  fight reaches the hub/NG+ route. Dep: M3-24, M3-10.
  **Built 2026-10-07**: the comfort fade (`vr_comfort_teleport_fade`, vr_comfortfade.cpp), the map's Chthon's death ->
  MG3_BossEnding 8 s on (credits, or Bloody Nightmare's map1); `vr_mg3_ctest 3/4` (archive/ROUND21.md).
- **M3-26 Shub finale I.** oldone_new phases and child spawners. Accept: boss2 loads 0 missing; each child type spawns and dies.
  **Built 2026-10-07**: `QC/vr_mg3_shub.qc`, any campaign with MG3's data (Debug spawner 60/62/63, training dummy 50/51),
  `vr_mg3_shubtest` (archive/ROUND21.md, "Dawn of the Machine (MG3): the Shub finale").
- **M3-27 Shub finale II.** shub zombies (36 spawns), 8 func_breakable ceilings, ending -> credits. Accept: ceilings
  lower on phases, never trap the player outside source behaviour; death of Shub reaches credits. Dep: M3-26, M3-10.
  **Built 2026-10-07**: `QC/vr_mg3_shub_zombie.qc`; the 8 "ceilings" are pillars round Shub that any damage sinks 20
  units (upstream), so her attacks bring them down over the fight; boss2 0 missing (archive/ROUND21.md, "the Shub finale").

### Phase E: acceptance and readiness

- **M3-28 Performance pass.** map2/secret2/map1 `vr_profile` with full monster counts and ragdoll caps; fixes or
  documented budgets. Run after the profiling worker; `--exclusive` for timings. **Done 2026-10-08:** bench group `mg3` (tours, whole
  count awake, kill-all at ragdoll caps 8 and 32; `vr_test_monsters`); every scenario holds 90 Hz at the median, the
  worst steady load secret2's 166 monsters awake (CPU 4.1 ms of 11.1), a death 0.15-0.2 ms; fixes with identical
  output (MG frame ticks, water tests, pushers, the caps' walks: secret2's fight SV_Physics -0.19 ms); budgets and
  trade-offs in BENCHMARKS.md "Dawn of the Machine" and PERF_DECISIONS.md 8-11.
- **M3-29 Full-campaign route sweep.** all 22 BSPs 0 missing classes/fields; every normal/secret route; runes;
  hub returns; both endings; carry/save/load/death at each hop; language-gate checks. **Done 2026-10-08:**
  `Misc/quakevr/mg3_route_test.sh` (main 93/0, Bloody Nightmare 29/0, every exit 71/0; results table in EXPANSIONS.md,
  "Dawn of the Machine route sweep"; two bugs fixed: the language gate's missing ending identifiers, the sweep presser).
- **M3-30 Readiness flip and docs.** `nativeReady` true for single-player (Q6), solo guard as Dopa, INSTALL/README/
  CREDITS/EXPANSIONS, Debug menu tests, human VR QA checklist (Super Axe contacts, axe buttons, lore readability,
  teleports/ceilings comfort, new monsters' hit zones). **Done 2026-10-08** (Vittorio: "unlock MG3 both in-game and in
  the installer"): `nativeReady` true, `soloOnly` 5, the installer's table, the docs, in one revertable commit
  (EXPANSIONS.md, "Readiness"); the human VR QA is his, while playing.

Order: A (01-04) -> B (05-10, 05-07 can run in parallel) -> C (11-14, parallel to D) -> D (15-23 parallel by archetype,
24-27 after 10) -> E. About 30 worker runs.

**MG3 is "ready" (ungated)** when: every classname/field is resolved on all 22 BSPs; each archetype has spawn/attack/
death tests and VR registration; upgrades, runes, Bloody Nightmare and bloody weapons survive changelevel, save/load,
death and hub, and reset on new campaign; both endings and credits work; stock/Dopa/MG1 regression and smoke runs
pass; performance on the heaviest maps is within budget; language data is gated; and Vittorio's human VR QA of the
items in M3-30 passes.
