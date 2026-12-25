# The Sound Mixer: every sound in a category, a loudness per category

How the mixer works, for whoever adds a sound or a category (current). The author (2026-12-20): "Categorize every sound
and provide a category-based mixer I can use to tweak the loudness of each". Code: `Quake/vr/vr_soundmix.cpp` (+
`.hpp`), the page `Quake/vr/vr_menu_soundmix.inc`, the test `Quake/vr/vr_soundmix_test.cpp`, the rules
`quakevr/data/sound_categories.txt`, the list `Misc/quakevr/sound_list.py`.

## The categories

| id | Label | What |
|---|---|---|
| guns | Your Guns | your own shots and their extra layers (thump, tail, mechanism) |
| enemyfire | Enemy Attacks | monsters' and grunts' shots, spells and swings (the same gun files when anything else fires them) |
| explosions | Explosions | rockets, grenades, barrels, monsters blowing up |
| impacts | Impacts and Gore | hits, gibs, gore, bullet and nail impacts, breakage, glass |
| monsters | Monster Voices | monsters' sight, pain, death and idle sounds, their steps and wings |
| body | Your Body | your footsteps, jumps, landing, pain, breathing, swimming, climbing, the rope |
| handling | Weapon Handling | reloads, cocking, holsters, grabbing, throwing, swings, casings |
| items | Items and Pickups | pickups, powerups, keys |
| world | World Mechanics | doors, plats, buttons, teleporters, triggers, traps (and any sound no rule names) |
| ambient | Ambient | a map's ambients: water, lava, wind, fire, hums, drips |
| weather | Weather | rain, thunder and the weather's wind |
| physics | Physics Props | props knocking, scraping and being grabbed |
| interface | Interface | menu, notices, secrets, the gadget |
| voice | Voice Chat | the other players' voices |
| doom | Wrist Doom | Doom on the wrist |

## How a sound gets one

- **The rules** (`quakevr/data/sound_categories.txt`): `<glob> <category> [<own category>]`, `#` comments, the path
  under `sound/` (a leading `sound/` is dropped), case ignored, `*` any run (slashes too), the **first match wins**. Order:
  engine-made names, ours (`vr/...`), id's weapons, player, items, interface, explosions and impacts, world, ambient, the
  monsters' attack names (`*/*attack*`: the `*/` keeps folder names out), then each monster folder.
- **Who plays it** (code side): a rule with a second category (`weapons/* enemyfire guns`) gives the second when the
  sound's entity is yours (the listener's entity, a splitscreen seat's, the desk player's: `S_ChannelOwn` in
  `snd_dma.c`). The same `weapons/guncock.wav` is "guns" from your gun and "enemyfire" from a grunt's.
- Each sound's category is looked up once (cached on the `sfx_t`, redone by `vr_soundmix_reload`); a sound no rule
  names is "world".

## Where the gain is applied

Once a frame per channel, before spatialisation and reverb, so the dry sound and its tail move together:

- `SND_Spatialize` (snd_dma.c): the seats' spatialisation, then `leftvol`/`rightvol` × the gain (`VR_SndMixGain`), kept
  in `channel_t::mixgain`; ambients (`S_UpdateAmbientSounds`) the same; the desk player (`S_SpatializeDesk`) × it.
- Steam Audio (`vr_audio.cpp`): the voice's input gain and its priority × `mixgain`; the 8-bit painters' cap
  (`S_CHAN8CAP`) scales with it (an 8-bit sound at full volume could not go louder otherwise).
- At 0 dB (gain exactly 1) every path returns before touching a value: nothing changes. Client side only (no protocol
  change; QVR_NET_VERSION unchanged); flat, VR, splitscreen and MP alike.

## The mixer

- **Debug > Sound Mixer** (development builds; not in a release): one row a category: **M** (mute), **S** (solo: only
  the soloed categories heard), **P** (play an example), a meter (the category's own loudest sound at your ear over the
  last second, -48..0 dB), its name, its dB slider (-24..+12; a typed value -60..+24). Enter / A on a row plays it.
  Reset All at the top. An "on" toggle is boxed.
- The dB values are tunables (`vr_soundmix_<id>`, tunables.cfg; the Tunables page's Sound > Sound Mixer too). Mute and
  Solo are not kept (cleared with the map).
- Console: `vr_soundmix_list`, `vr_soundmix_set <category> <dB>`, `vr_soundmix_mute|solo <category|all> [0|1]`,
  `vr_soundmix_play <category>`, `vr_soundmix_which <sound>` (its category and the rule), `vr_soundmix_reload`.

## Loops held while the world stands

`VR_SndHold` (vr_soundmix.cpp): while single player's world stands still (menu, console, pause: `sv.stands`, or the client's pause),
every looping sound on an entity's channel fades out in 0.08 s and back in 0.15 s: saws, drills, flames, engines, anyone's. The
channel is kept. Not held: Ambient, Weather, Interface and Voice, one-shot sounds, music, any game with more than one player.
Test: `Misc/quakevr/menuloops_test.sh`.

## Adding a sound or a category

- A new sound: nothing if a rule already covers its folder; else a line in `sound_categories.txt` above the rules it
  must win against. Then `python Misc/quakevr/sound_list.py --out <file>` and `vr_soundmix_check <file>` (below).
- A new category: the enum and `infos[]` in vr_soundmix.cpp (id, label, help, tunable, example), a
  `QVR_TUNABLE(vr_soundmix_<id>, "0")` and its slider row, `py -3 Misc/quakevr/includes/gen_tunable_areas.py`, and the
  short name in `vr_menu_soundmix.inc`.

## Tests

- `vr_soundmix_check [file]` (`soundmix_check: N passed, M failed`): every sound of `sound_list.py`'s list (the .pak
  files of id1, hipnotic, rogue, quoth, ad; `quakevr/sound`; the names in code) and every loaded sound has a category.
  2366 passed, 0 failed (2026-12-21).
- `vr_soundmix_test` (`soundmix_test: N passed, M failed`, on a map): the rules' choices for a few sounds, then the
  monster voice example soloed (music off, limiter off) at 0, -6, 0 dB and muted, summed from the final mix, wet (the
  spatial voice) then dry (`vr_snd_spatial 0`): -6 dB measured 6.02 dB quieter dry, about 6.0 wet; 0 dB again identical
  dry (0.000) and within 0.2 dB wet (the voice's own variation); muted silent. Run: `map e1m1;wait15;vr_soundmix_test`,
  VR mock and `-flatscreenmode`.

## A smaller set for players (not built)

A player-facing set of four would be worth adding later as cvars on the Sound page: **Guns** (guns + handling),
**Enemies** (enemyfire + monsters + explosions + impacts), **World** (world + ambient + weather + physics + items +
body), **Interface** (interface). Each would multiply the studio's gains (the studio stays the tuning tool).
