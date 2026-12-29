# Weapon identity: no weapon ever turns into another 

The rule that keeps every weapon itself, and what to do when adding one (current). The author (2026-11-30): "I've
spawned crystal lances, AD plasma guns, and thunderbolts in the same map. Crystal lances and AD plasma guns seem fine
now, but when I tried to pick up a thunderbolt it became a crystal lance in my hand. All these weapons should be
completely separate and work together in the same map. Please find a systematic fix that prevents this from ever
happening again."

## The rule

**A weapon's identity is stored on its record and only an explicit event sets it.** A weapon is its slot's weapon id
(`weapon`, `weapon2`, `holsterweapon0..5`) plus its record's tags *of that kind*:

| Weapon id | Plain | Dwell's variant (`wi_dwvar`) | AD's upgrade (`wi_adup`) |
|---|---|---|---|
| super shotgun (5) | Super Shotgun | Rotary Shotgun (1) | Widowmaker |
| lightning gun (11) | Thunderbolt | Crystal Lance (2) | Plasma Gun |
| axe | Axe | | Shadow Axe |

`WeaponInst_Ident(wid, record)` (vr_weaponinst.cpp) is that identity as one number (`wid * 8 + variant * 2 + upgrade`).
What sets it: a pickup (`DW_VariantGiven` writes the pickup's `vr_dw_var`, a plain gun's 0, for every taker;
`AD_UpgradeGiven` puts AD's upgrade on the weapon in hand, AD's own rule), a prop's record (`func_weapon_grabbable` with
`vr_grab_dwvar` / `vr_grab_adup`: the toolgun's rows), a cheat (impulse 150+ with its variant). Nothing else writes a
record's identity: a held, holstered, drawn, taken, thrown, carried (level change: parm64/parm76), saved or sent record
keeps its own. Clients draw what the server picks from the record (model strings): nothing to send.

**New records** (a weapon key or next/prev weapon, `VRGiveEntWeapon`'s give, a clip set on an empty hand, a holster
`WeaponInst_Ensure` fills, a death drop) have no identity of their own: they get *exactly the one of their kind the player
last had in his hands* (`WeaponInst_OwnedNew`). The player's `vr_owned_vars` remembers it per kind
(`WeaponInst_Remember`, called by every hand/holster path through `WeaponInst_Owned`, by the pickups, and each frame for
the two hands): Rotary 1, Lance 2, AD's upgrades `4 << AD_UpgradeRow` (4, 8, 16), none set = the plain one. Kept by saves
(the field) and level changes (parm76 bits 16-20, after the 8 records' 2 bits each; an older save's bits 16-17 read as
before). The Crystal Lance stuck in an ogre and a weapon key pressed: the Lance (variantowned's case, kept). Without
holsters (flat play, holsters off) the inventory is the items bits (`IT_LIGHTNING` is any lightning gun), so with three
lightning guns picked up the weapon key gives the last one he had; with holsters every one keeps its own slot.

## What was removed

The variant-ownership rule of 2026-11-24 (variantowned): once the player owned the Lance, `WeaponInst_Owned` turned
every lightning gun record he held into it, on every path and again each frame in PlayerPostThink
(`WeaponInst_OwnedSync`), and the same for the Rotary Shotgun over every super shotgun. weaponfix exempted records
carrying an AD upgrade; plain guns were still converted (the author's bug). Also gone: the weapon key's record as a
clone of the hand's old record carrying whatever AD upgrades that record had (a Plasma Gun's upgrade riding a shotgun
back into a lightning gun).

## The guard

`WeaponInst_OwnedSync(p, TRUE)` in PlayerPostThink no longer changes anything: it compares each player's 8 records with
the last frame's (by edict and uid) and prints `weaponident: <who>'s slot N (weapon #uid) turned from weapon A (variant,
upgrade) into weapon B ... with no pickup or swap` on any record whose identity changed without an explicit event
(`WeaponInst_IdentChanged` is the event's call: AD_UpgradeGiven, DW_VariantGiven), counted by `WeaponInst_IdentChanges()`.
Always on (it is cheap); the tests fail on a count above 0 or the printed line.

## Tests

- Run `python Misc/quakevr/expansion_weapons_test.py <kit tree>` for all twelve portable weapons.
  The test spawns each one, fires all seven soldier guns, and checks both hands and the holster with
  the two lightning gun variants. It also forces wound knockdowns during the Shadow Axe test.
  With AD installed, the finishing blow on a staggered zombie must take priority over a random fall.
- For a model check, pass `--base DIR --exe EXE` in place of the kit tree. Use an isolated installation
  with only `id1` and `quakevr` and add `--fallback`. Repeat with the expansions installed and
  `--game ad` or `--game dwellv2p2`. These runs verify the source of the Plasma Gun and Crystal Lance
  meshes. Loading an id1 map alone can still use installed expansion assets.
- `Misc/quakevr/weaponident_test.sh` (vr_ad_test 235, `Quake/game/weaponident_test.cpp`): the weapons sharing a weapon id
  found from the game's tables (every id's `DW_VariantFor` and `AD_UpgradeFor`, kept when the toolgun can lay it here),
  laid as the toolgun lays them; every ordered pair: taken by the two hands, one holstered and drawn back, a weapon key
  away and back (the last one of the kind), 4 frames on (the guard), then every weapon at once in the hands and holsters,
  saved and loaded. The two sets cover the stock game and `-game ad`.
- vr_ad_test 226 (`dwcoexist`), 231-232 (`dwowned`, updated to this rule), `mp_test.py variantowned`.

## Inventory: where a weapon's identity was derived (2026-11-30)

| Place | Before | Now |
|---|---|---|
| `WeaponInst_Owned` (every hand/holster path) | a record of a variant kind made the owned variant | the record kept; remembered |
| `WeaponInst_OwnedSync` (PlayerPostThink, load, level change) | the same, each frame | the guard (counts, never changes) |
| `VRCycleEntWeaponInst` (weapon keys, next/prev, flat and bots) | a clone of the hand's old record (its AD upgrades carried) | a new record: the last of its kind |
| `VRGiveEntWeapon`, `VRSetEntWeaponClip` (empty hand), `WeaponInst_Ensure` (new), `CreateWeaponDrop` | the owned variant | the last of its kind (`WeaponInst_OwnedNew`) |
| `DW_VariantGiven` (pickups) | a player's record got the owned variant | the pickup's own (`vr_dw_var`, 0 for a plain gun) |
| `AD_UpgradeGiven` | the upgrade onto the weapon in hand, the variant disowned | the same (AD's rule), told to the guard |
| Items bits (`IT_SUPER_SHOTGUN`, `IT_LIGHTNING`) shared by a kind's weapons | "has one" | unchanged: which one comes from the memory above |
| MG3's bloody shotguns (`MG3_BloodyBits`) | a player-wide upgrade set at pickup | unchanged: MG3's own rule, explicit at pickup, not a record |
| Rogue's plasma gun (`weaponflags` on the lightning gun) | the slot's flags | unchanged (its own flag, never rewritten) |
| Weapon data slots (weapons.txt) | by model name (52/53 their own records: dwellslots) | unchanged |
| Effects (`vr_gunfx.cpp` `modelIds`) | by the drawn model (which the record picks) | unchanged: keyed on the stored identity's model |
| Reloads (flat reload tables by weapon id; the Rotary as the Widowmaker by `AD_Widowmaker(record)`) | by the record | unchanged |

## Adding a mod weapon safely

1. Prefer its own weapon id when it handles differently everywhere (AD's soldiers' guns 20-27, the Plasma Rifle). A
   variant on a vanilla id is for a gun that shares the vanilla one's handling.
2. A variant is a tag on the record (`wi_dwvar` beside `wi_adup`): give it a value per kind (`DW_VariantFor`), a
   bit in `vr_owned_vars` (`kindVarBit` / `kindAdBit` in vr_weaponinst.cpp; parm76 bits 16-20 carry them: widen there if
   you add more), its pickup's field set at spawn and written by the pickup (`DW_VariantGiven`'s pattern), its prop through
   `func_weapon_grabbable`'s `vr_grab_*` globals.
3. Never write a held record's tags from a rule ("the player owns X, so this gun is X"). An explicit event that changes a
   held weapon in place (an upgrade item) calls `WeaponInst_IdentChanged(p, record)` and `WeaponInst_Remember`.
4. Add the kind to `WeaponInst_Ident` if it is a new kind of tag; `weaponident_test` then picks the new pairs up by itself.
