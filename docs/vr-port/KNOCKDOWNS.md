# Quake VR: shove knockdowns (live ragdolls that get up)

Date: 2026-10-04. A shove (an open hand, or both) can knock a monster down as a ragdoll while it is still alive. It
lies there, can be hit, grabbed, dragged and thrown like a dead one, and after a few seconds it gets up near where it
lies and fights on. Menu: Combat > Knockdowns (`vr_knockdown`, default on). Only monsters with a ragdoll rig, with
Ragdolls on.

Code:

- Game code: `Quake/game/vr_knockdown.cpp` (the rules), with hooks in `combat.cpp` (`Killed`, `T_DamageImpl`,
  `VR_Push`), `vr_melee.cpp` (`VR_Bash_Hit`), and each monster's spawn function (its chance and get-up).
- Engine: `vr_box3d.cpp` "Knockdowns" (`ragdollKnockdown`, `ragdollGetUp`, the recovery blend). Builtins:
  `canragdoll`, `ragdollknockdown`, `ragdollgetup`.

## The chance

A shove that lands (`VR_Bash_Hit`) rolls `VR_Knockdown_Try`. The chance is the product of:

| Factor | Cvar | Default |
|---|---|---|
| The monster's base chance | `vr_knockdown_chance_<monster>` | grunt .45, rottweiler .35, zombie .35, enforcer .3, knight .25, gremlin .25, mummy .2, ogre .15, death knight .12, fiend .1, shambler .03 |
| Everything | `vr_knockdown_chance` | 1 |
| Damage taken: 1 + this x the share of its health lost | `vr_knockdown_damage` | 2 (three times as likely at no health left) |
| One hand / both hands | `vr_knockdown_onehand`, `_twohand` | 1, 1.75 |
| A weapon's bash (on top) | `vr_knockdown_bash` | 0 (only open-hand shoves) |
| Stamina: 1 - this x the share spent (stamina pool on) | `vr_knockdown_stamina` | 1 |

`vr_knockdown_debug 1` (with `developer 1`) prints every roll and every get-up.

Added later (archive/ROUND21.md): `vr_knockdown_ledge` (1: a shove that carries a monster over a ledge always knocks it
down; `_drop` 64 units counts as a ledge, `_reach` 1, `_margin` 16) and `vr_knockdown_wiggle` (1: living knockdowns
struggle physically; `_frequency` 2.2 Hz, `_pause` 0 s).

## Down

- Not solid, touchable (`SOLID_NOT_BUT_TOUCHABLE`), `.vr_knockdown` 1. The engine makes its ragdoll at once from the
  frame it is drawn in, keeping its motion; the shove's push is scaled by `vr_knockdown_push`. Its weapon is welded to
  its hand.
- Down knockdowns don't count against `vr_ragdoll_max` in the engine. The game code makes room first
  (`VR_Knockdown_MakeRoom`): the oldest dead ragdoll is removed; if none is left, the oldest knocked-down monster is
  killed and its body removed.
- Hits land on the ragdoll (the precise hits test the limbs as drawn). It reacts as usual: it gets angry, plays its
  pain sound and bleeds. Its pain frames don't play (`T_DamageImpl` keeps its frame and think). Each hit (a punch, a
  shot, a stomp) keeps it down at least `vr_knockdown_hit_time` (1 s) after it; a hand holding it (dragging, lifting)
  keeps it down while held and `vr_knockdown_keep_time` (1 s) after; never past `vr_knockdown_keep_max` (6.5 s) down
  in all, and its own timer is never cut short (`VR_Knockdown_Keep`). Left alone it gets up on its own time, or a
  second after the last interaction if that has passed.
- Grabbing, pushing and throwing work as on a dead one's ragdoll.

## Killed while down

- `Killed` runs its death code (`th_die`: the scream, the drops) and then plays its death frames' functions at once
  (`VR_Knockdown_FastForwardDeath`). The ragdoll is not remade: it is the same body, now a dead one's. Its welded
  weapon's part is removed, as the game drops the weapon as an item.
- Gibbed: it gibs as usual.
- Beheaded (a blade) or head popped (a shotgun or lightning headshot): the existing ragdoll loses its head
  (`ragdollCutLimb` on a live ragdoll) and stays where it lies.

## Getting up

After `vr_knockdown_time_min` to `_max` seconds (at random), `VR_Knockdown_Think` asks the engine
(`ragdollGetUp`) to get up:

1. **The pose.** The get-up's first frame is fitted to how the body lies: a 2D Procrustes fit of the frame's bone pivots
   onto the ragdoll's, plus the pelvis's turn. That gives the yaw and the place. With two candidate frames (two deaths
   played backwards), the closer fit wins.
2. **Room to stand.** The search starts where the fitted frame stands, then tries rings 8 units apart out to
   `vr_knockdown_search` (default 48), with 8 to 32 directions each. A spot counts only if:
   - its line from the pelvis is clear, so the search never crosses a wall, floor or ceiling;
   - its floor is within 24 units of the floor under the body;
   - the standing box is clear (`SV_Move`, `MOVE_NORMAL`).

   With no room, it stays down and tries again every `vr_knockdown_retry` seconds. This covers a body dragged into a
   tight corner or under something low.
3. **Hands let go.** The ragdoll's parts are destroyed, which drops every grab on it. The hands' server frame sees
   `ragdollheld` 0 and lets go.
4. **The blend.** For `vr_knockdown_blend` seconds the drawn body blends from the ragdoll's last pose into the
   animation: rotations slerped, pivots lerped, frames lerped. There is no frame of the animated model in between.
5. **The animation.** Monsters with their own fall-and-rise play it from its lowest frame, at
   `vr_knockdown_getup_speed`:

   | Monster | Frames |
   |---|---|
   | grunt | painb7 on |
   | enforcer | paind7 on |
   | ogre | paind5 on |
   | zombie, mummy | paine12 on |
   | rottweiler | painb9 on |
   | knight | painb9 on |

   Monsters without one play a death backwards:

   | Monster | Deaths |
   |---|---|
   | death knight | death for an active rise, either death by pose fit for a blended get-up |
   | fiend | death |
   | shambler | death |
   | gremlin | death |

   Then it runs. Pain during the get-up plays its sound and the get-up goes on.

## Active staggers, falls and get-ups (archive/ROUND22.md, "Active ragdolls: stagger, judo, get-up")

With Active Deaths (`vr_ragdoll_active`) and its classes (grunt, enforcer, knight, death knight, ogre, zombie):

- **Stagger, a backpedal** (`vr_ragdoll_active_stagger`): every shove that could knock it down (its chance above 0, not
  over a ledge, not wading) makes it a ragdoll at once (`.vr_kd_stagger` 1, still `.vr_knockdown` 1: touchable, not
  solid), held up by its muscles, its pelvis pinned and carried back about as far as the shove used to slide a standing
  one (`vr_ragdoll_active_stagger_travel` 1.2 x `VR_Shove_Reach`, at most 4 m: a grunt's one-hand shove 107 units), kept
  upright, its feet stepping back after its middle (quick steps, up to `vr_ragdoll_active_stagger_steps` 6), its arms
  thrown out ahead and wheeling. Its **balance** is the knockdown's roll against its chance (`0.5 + 2.5 x (roll -
  chance)`, 0..1). **Beaten** (balance under 0.5: the roll under the chance, the old rule's knockdown) it backpedals 3
  or 4 steps and **gives way**: a fall, a knockdown from then (`VR_Knockdown_Think`: down `vr_knockdown_time_min`..`_max`
  from the fall). **Steady** it takes its steps (and up to 3 more to catch itself, still leaning) and **recovers**:
  handed back standing (`ragdollstaggered` 2: its stand frame fitted where it stands, a 0.2 s blend), its AI on
  (`th_run`). Either goes over anyway leaning past twice `vr_ragdoll_active_stagger_lean` (30 degrees) over its feet (a
  steady one also past it for 0.36 s), or its knees giving. So the rate it goes down is the knockdown's chance again.
- **Falls**: a stagger gone over, a shove's knockdown and a two-hand throw brace their arms for the floor (or a wall)
  the way they go, keep some tone in the torso and head, flinch as they land, then go limp (then they struggle,
  `vr_knockdown_wiggle`). A throw's body is slack where the hands held it (0.6 s) and curls.
- **Get-up** (`vr_ragdoll_active_getup`): `ragdollgetup` (the same fit and room search) starts the body's rise and
  returns -1 while it goes (the game asks every 0.05 s; not asked for 0.35 s, it slumps and tries again later); lying
  the other way up it rolls over first, then it is pulled into the get-up's first frame where it will stand, then risen
  through the get-up (its own frames up to the first standing one, or the death backwards) and handed back standing (3
  or 4: `VR_Knockdown_Afoot`, `th_run`). Not in a liquid, nor `anywhere`: those get up as before.
- **A clean rise** (ogreup): the ogres, the knight and the enforcer (`ActiveClass::rolls`) roll over about the edge of
  their trunk (the ogres about its line as it lies, `RollOver::TrunkLine`: it may be propped up), from 80 degrees round from their get-up's first frame on (`ragactive::rollOverAngle`), and that frame is
  fitted to how they will lie after the roll (`rolledOver` in `fitFrame`). The others roll as before: over the farthest
  part, an outflung arm too, and only from 20 degrees past their side. `vr_knockdown_debug 1` prints a "risecheck" line
  for each rise; `Misc/quakevr/ragdoll/rise_test.sh` holds the ogres to limits.

- **In a liquid** (`vr_ragdoll_active_liquids`): a living knockdown lying in water deep enough paddles at full
  strength, its head held up, pushed by its strokes towards where it can stand (`standSpot`'s liquid search, looked for
  again every second), turning to face it; in lava or slime it flails. Killed meanwhile, its strokes weaken as a death's.
- **Drowning** (`vr_ragdoll_active_drown`, a chance): one standing out of breath under water (vr_liquids.cpp's first
  drowning tick) is knocked down instead of that tick's damage (`VR_Knockdown_Drown`): its living swim, frantic at
  first, takes it to where it can stand, and it gets up there.
- **Ledges** (`vr_ragdoll_active_pullup`, a chance; Grab Ledges on): falling past a lip near a hand (a fall, or a body
  dropped or toppled off it) it grabs it, hangs, then pulls itself up onto the top (its pelvis pinned along the way, its
  muscles holding its weight) and lies there a knockdown; else it drops. Its get-up waits meanwhile.
- **Grabbing others** (`vr_ragdoll_active_grab`, a chance): going down (alive or dying), a hand grabs at another monster
  within reach (standing, or its ragdoll) a moment, slowing the fall; a ragdoll held is dragged along.
- **Guarding the head** (`vr_ragdoll_active_guard`, a chance): a hand of yours swung at its head (melee, never a shot):
  its arms up before its face 0.6 s, standing (a hit reaction's guard) or as a ragdoll (staggering, down, rising).

## Saved games

State 1 (down) remakes its ragdoll on load (the engine's `wantsRagdoll` takes knocked-down monsters). Without a
ragdoll (Ragdolls turned off meanwhile), it gets up where it is when it fits there. A stagger (`.vr_kd_stagger` 1) is
begun again where it stands (`ragdollstaggered` 3: its ragdoll made again without one), no push, from its saved
balance and way (`.vr_kd_balance`, `.vr_kd_dir`): steady it recovers, beaten it gives way. A rise is begun again from
how it lies. A death's drive is not saved (a loaded dying body lies limp).

## Tests (headless, `vr_knockdown_test <mode>`)

`vr_knockdown_test` runs `VR_Knockdown_Test` as the first player. The modes:

| Mode | Does |
|---|---|
| 0 | Knocks the nearest monster down, regardless of the chance |
| 1 | Gets every knocked-down monster up now |
| 2 | Hits the nearest knocked-down monster for 5 |
| 3 | Kills it |
| 4 | Gibs it |
| 5 | Lists the monsters |

Results on the firing range, with grunts spawned by `vr_physics_spawn`:

| Case | Result |
|---|---|
| Knockdown | The ragdoll is made at once and the shove's push throws it (eyeshots) |
| A hit while down | Health 30 to 25; it stays a ragdoll; `vr_kd_until` is extended |
| Get-up | Fit to painb7, 0 units from where it lay. The body blends from lying, through kneeling, to standing over about 0.4 s, then runs (eyeshots every 50 ms) |
| Killed while down | The same ragdoll lies on (its weapon part removed, 12 to 11 parts); its death code ran to its last frame (frame 28); it is watched as a corpse |
| Gibbed while down | Gibbed |
| A sword's slash at the head while down (`vr_decap_test 1`) | Beheaded; the ragdoll stays, headless (10 parts) |
| A shotgun headshot while down (`vr_decap_test 12`) | Head popped; the ragdoll stays, headless |
| `vr_ragdoll_max 2`: a dead ragdoll and one down, then another knockdown | The dead one's body is removed |
| The same with two down and no dead ones | The oldest one down is killed and removed |
| No room (`vr_knockdown_search 0`, a monster standing where it would stand) | It stays down, retrying every 0.5 s (4 tries). With the search at 64 it gets up 16 units away, beside the monster |
