# Backlog items closed in the clean-up of 2026-12-25

What left [BACKLOG.md](../BACKLOG.md) that day: the item, then what closed it or where it is now. Section numbers are the old file's.
The full old text: `git show 15be544906:docs/vr-port/BACKLOG.md`.

## Shipped

- 1, A map's first crater waits about 2 s. Classified as the map loads (1b82366f93; ROUND29 "December 23 replies"); its cost on ad_tears
  is not measured.
- 1, The wall jump's sound 10 dB too quiet. Sent 8 units off the face since 1b82366f93. Other sounds sent from a wall's face stay open.
- 1, `twohand_regrip_test.sh`: the others move over a unit when one lets go. 0.00 now (ROUND29 "gripmodel"). Pick 0 is in NEXT_FAILS.md.
- 1, The armed ogre: a worn pack fit of its own. 73388a1945 (ROUND29 "ogresaw").
- 1, Big fights: ad_tears not profiled. Profiled, and all three maps cost less (ROUND29 "questperf2"); what is left stays in "Quest".
- 6, Ogre as an armed humanoid (the author, 2026-12-19: "can hold either chainsaw or drill in one hand, and any arbitrary weapon in the off
  hand"). ROUND29 "ogrearmed", "ogresaw", "ogrespecial".
- 7, Zombie arms torn off by a hard yank (2026-12-12, "sounds fun"). 3180475a4f, Tear Limbs Off (`vr_foegrab_rip`, off by default).
- 10, Discord Rich Presence. Shipped, on by default; the logo, Linux and the join button stay.
- 17, Leg trackers. SlimeVR legs on PC VR with a one-second alignment (5f584996dd and after; SLIMEVR.md); Body Calibration itself stays.

## Decided or overtaken

- 6, Player disarm on by default in PvE. The author: "Keep it off by default" (question player-disarm). `vr_player_disarm` stays 0.
- 11, Scenes `agrunt_dual_guns` and `armour_beasts` are in no checklist line. Several hundred scenes are in none, on purpose:
  `checklist_tests_check.py` lists them and passes.

## Moved

- 1, `mp_bodysync`, `mp_predictclimb`, `mp_ragsync`, `mp_debugviz_listen`, `flatthrow` "move", `flatslide` "end" on e1m1, `geomod_test.sh` 12/2,
  `vr_wornpack_test` 33: rows of the kit's NEXT_FAILS.md.
- 3, The trailer "taking the headset off", its three shots: MAPPING.md, "Not built: taking the headset off".
- 6, Enemy behaviour ideas: ARMED_MONSTERS.md, the end.
- 11, Mixed ammo loads in launchers, the plan: RELOAD.md, the end.

## Empty sections, cited nowhere

- 12 (review through 7a8bd41912), 13 (review through ed5882971d), 14 (destruction yard), 15 (Quest PCVR enemies) and 16 (vegetation): each only
  said that nothing is open or that its items are in section 1.
