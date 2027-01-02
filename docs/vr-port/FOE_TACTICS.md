# Foe tactics

What armed humanoids, fiends and shamblers do beside walking up to you and attacking. Each tactic is a setting under
Combat > Foe Tactics (`vr_foeai_*`); `vr_foeai` is how often they use them (0: none of them, they fight as they used to).
Their numbers are tunables, Tunables > Combat > Foe Tactics.

## The parts

| Part | Where |
| --- | --- |
| The hooks, the stance asked for, the glide, the crouch in the open | `Quake/game/vr_foeai.cpp`, `decls/vr_foeai.h` |
| Off a grenade or a rocket | `vr_foeai_evade.cpp` |
| Cover, and the reload behind it | `vr_foeai_cover.cpp` |
| Blades: the lunge, the weave, the strike in passing, the jump slash | `vr_foeai_melee.cpp` |
| The ogre's charge | `vr_foeai_charge.cpp` |
| Fiends up a wall to you | `vr_foeai_climb.cpp`, `decls/vr_foeai_climb.h` |
| ... and down off a ledge at you | `vr_foeai_climb_down.cpp` |
| The shambler through a wall | `vr_foeai_breach.cpp` |
| The stance's turns, shared by server and client | `Quake/vr/vr_agstance.hpp` |
| The stance's legs | `vr_aglegs.cpp` (`poseStance`), laid on the drawn rig by `legsOnRig` (`vr_rig2_game.cpp`) |

## The stance

A tactic never poses a bone. It asks for a stance and the engine does the rest:

| Field | What |
| --- | --- |
| `vr_fa_crouch` 0..1 | down on one knee, its weapon still on you |
| `vr_fa_lunge` 0..1 | a long split stride, the left foot ahead |
| `vr_fa_tuck` 0..1 | its legs drawn up: a roll; split and kicking in a leap, its chest wound up by its pitch |
| `vr_fa_lean` -1..1 | out to its right (-) or left (+), from the hips and the waist |
| `vr_fa_pitch` degrees | bent forward, or back (-): a charge, a wind-up |
| `vr_fa_roll_at`, `_for`, `_yaw` | a roll begun then, so long, that way (world yaw) |

The server follows each at its own rate (`agStanceSend`, `vr_builtins_agpose.inc`; where each is now: `vr_fa_crouch_n` and
so on), sends it at the end of the arm pose message and moves the held weapons as far as the chest goes, so a shot leaves
the drawn muzzle. The client bends the legs (feet on the traced floor), sways the body and turns the chest. Shots test the
drawn body in single player, so a crouched humanoid is a smaller target by itself. Its eyes come down too (`view_ofs`).

Where nobody on this machine draws it (a dedicated server; a humanoid out of the host's sight), shots test its frames, leant and squashed as
the stance takes its chest (`stanceOnFrames`, `vr_hitmodel.cpp`): one behind its cover is down there too. Test 319 measures its head.

A stance costs nothing while it isn't used: no byte in the message, no work on the client.

## Moving

A monster thinks ten times a second. `VR_FA_Glide (g, way, speed, seconds)` moves it every server frame instead, by
`walkmove`: it stays on the floor, stops at walls and never leaves a ledge. `VR_FA_GlideFrame` says how the frame went.

One manoeuvre at a time (`.vr_fa_act`, `foeai::Act`): `VR_FA_Begin` and `VR_FA_End`. Its file's `..Frame` runs every server
frame, its `..Step` at each step of the run before anything else the armed humanoid would do. `VR_FA_Level` tells whether the
floor goes on to a place with nothing between. While a stance or a manoeuvre is on, no frame of the humanoid is skipped
(`VR_FA_Busy`), and a shot or a reload takes no step of its own (`VR_FA_Planted`). Its enemy dead or gone, a manoeuvre ends; a roll or a step
aside is finished first.

## The crouch in the open

A gun of shells, nails or cells in its hands, you in sight between 190 and 1100 units away: every 2.5 seconds or so it may
go down on one knee (`vr_foeai_crouch_chance`), for `vr_foeai_crouch_for` seconds and up to twice that, 30 percent more
accurate. It gets up when you are within 130 units, when it hasn't seen you for 1.2 seconds, when it loses patience. Never an
ogre.

## The ogre's charge

`vr_foeai_charge.cpp`, test 325 (`ogrecharge`, on `vrtesthall` and on `vrfoeslopes`), scenes `foe_charge`, `foe_charge_elite`,
`foe_charge_through`. An armed ogre with a blade, a club or its saw in either hand, you in sight between 170 and 600 units away. A gun in
front: it takes the blade first (`VR_AG_Swap`). One ogre at a time at the same player. The ogres without `.vr_ag` (id's own) don't.

**When**: by chance as it runs at you, not again for 5 seconds or so (an elite 3); and after every three or four grenades
(`vr_foeai_charge_shots`; a nail counts a fifth: `VR_FA_ChargeShot`) it is due: no dice, no waiting for its next attack, as soon as there is a
way. Two ogres with launchers and you on the move: four to six charges a minute between them, ordinary or elite.

**The way** (`VR_FA_Goes`, the blades' too): level, hills or a slope of up to 25 degrees, no stairs. A charge also crosses the holes its
grenades blow in the floor, if the floor ends no higher than it began. Another ogre, a fiend or a shambler on it: no charge.

**Nothing shot stops it** from its wind-up to the end of its run (`VR_FA_Steadfast`, `vr_foeai_charge_steadfast`): no pain, stagger, disarming,
slowing or push from shots, blasts and thrown things, and no other monster's shot turns it from you; it still flinches, and is hurt. A parry and
its death stop it, and a blow in the hand.

1. **Wind-up** (0.45 s, times the skill's): it stands, leans back, its weapon over its head, and roars. It turns with you till 0.12 s before
   it goes: a step begun in time is a step out of its line.
2. **It goes** at 470 units a second where you were heading, bent forward, turning 10 degrees a second at most and not at all from 110 units
   on. Its run's frames go by the units it runs.
3. **It meets you** (38 units off its line at most): one hit, 1.2 times its weapon's own (`vr_agrunt_saw_dmg_ogre` or
   `VR_AG_WeaponBlowDmg`), dealt by its body; the blow on the move (`VR_FA_BlowBegin`) is only for the look (`.vr_ag_act_hit` 2). You slide 150
   units back and to the side you are on, lifted a little (`VR_EnemyShove_Push`: not with Enemy Shoves off).
4. **Parried** (`VR_Parry`, as any blow): it stops and reels for 1.2 s whatever its poise; you are pushed a quarter as far.
5. **Missed**: 110 units on, then 1.1 s with its weapon down, turning slowly. **A wall**: it runs into it and reels. A ledge: it stops.

Monsters smaller than it in its way (grunts, enforcers, knights, dogs) are run aside 0.17 s before it is there, each to the side with room,
unhurt, stumbling (`RunAside`: a staggering body lets it through; one that can't stagger takes a parry's pain). Props fly (`Clears`: one box
traced every 0.1 s while it runs). Cost otherwise: nothing but its dice, seven times a second; a charge that may begin costs some 30 traces
at most, one search a frame while it runs.

## Blades

An armed humanoid (never an ogre, no chainsaw) with a weapon of the melee class, you in sight, no more than 30 units above or
below it, or as much more as a slope of 24 degrees between you makes. Two or three times a second it thinks of one of these, in this
order; a foe that has just begun one at you (0.7 s on Normal) holds the others back.

| What | From | How it goes |
| --- | --- | --- |
| Strike in passing | 170 to 420 units | runs straight at you; from 220 units (`_tell`) it draws its weapon back and swerves to one side of you, its weapon's with a forehand or the other with a backhand (`_backhand`: how often), as near as your two bodies let it; steers after you till 75 units before; strikes flat across you, runs on 110 units, turns round |
| Jump slash | 120 to 260 | a deep crouch, the weapon over its head (`_windup`), a real jump to where you will be, its legs split and kicking, its chest arched and wound up; both come round with the blow as it lands; down in its stride for `_recover` |
| Lunge | as far as `vr_foeai_lunge_far` gets it to you | a short crouch (`_windup`), one to three driving steps at `_speed` and into the long stride, its foot down and its blade there as it arrives, down in it for `_recover` |

Once a lunge goes off it turns no more, and its length is set: to where you were heading, never more than `vr_foeai_lunge_far`. A step out
of its line and it misses (its blow's arc is 0.7 of a plain one's); backing off fast, it ends short of you. The skill shortens wind-up and
recovery as it does a plain blow's.

**Round you** (`ShareOut`, `RoundStep`). Alone, it weaves: up to `vr_foeai_weave_angle` to one side and the other, once in
`vr_foeai_weave_time`. Several that are after you share the sides of you out, two or three times a second: sorted by where they are round you, each gets
a place in a fan about their middle, `vr_foeai_round_apart` from the next (two of them a third further, many nearer). So nobody crosses another's
way, and they leave your view to both sides where you can see them go. Each runs a curve that gets it to its side about
`vr_foeai_round_ring` units from you, a little faster, then straight in. Until the last one is within 36 degrees of its own, or for
`vr_foeai_round_patience` seconds, none lunges, runs past or leaps; one that is there first goes to and fro before you. Where `walkmove` refuses
a step (a ledge, a wall) it runs its usual path for a second.

**Slopes and stairs** (`Goes`). A look at the floor every 24 units of the way, left and right of it in turn, and a box for every second one.
Slopes up to 25 degrees, hills too, are as the flat; a stair (a rise the slope doesn't tell, 6 units), an edge, a steeper slope, somebody in the
way: not begun. A leap goes up 38 units at most, harder then.

**The blow on the move** is under all three, for any manoeuvre that strikes while its body goes (the ogre's charge):
`VR_FA_BlowBegin`, then `VR_FA_BlowOnTheMove (g, seconds till it arrives)` every server frame. It holds the blow's own clock
(`vr_ag_act_at`) where the arms are drawn back and lets it run again so that the blade lands as the body arrives. The blow is
the usual one in everything else: its arc, its damage, parries and blocks. A parry, pain or a knockdown answers
`Blow::lost`, and the manoeuvre ends there (a flinch too, while the arms are drawn back). A strike in passing keeps to the side whose way it
looked at, and strikes forehand or backhand by the hand that the blow really takes. `runs` moves the run's legs by the distance gone, so the feet keep to the floor.

Traces: none while it weaves or winds up. A thought costs one and a half for each 24 units of its way: about 30 for a strike in
passing from afar (twice that with no room on the first side), 14 for a leap, 12 and the friends' check for a lunge; only when its dice said
yes. Sharing the sides out: one search round you, two or three times a second each. Test 322 (on vrtesthall the moves, on vrfoeslopes the slopes and
stairs); scenes `foe_lunge`, `foe_runby`, `foe_leap`, `foe_weave` (three round you), `foe_slopes`.

## Fiends climb walls

A fiend (`monster_demon1`, id's and AD's) after you with no way on foot, or one longer than `vr_foeai_climb_detour`, looks
for a wall after `vr_foeai_climb_wait` seconds. `VR_FA_ClimbStep`, one line in `VR_NAV_Step`, is asked at each step of its
run; Copper's own walk doesn't go through it. Its states are `.vr_fc_state`:

1. **Looking.** From your feet outwards over your floor, in 16 directions, its own side first, until the floor ends. Past
   that edge it needs room to pull itself up, and behind it the first place its box stands. Then the wall down from the
   edge, 24 units a line, as it is: upright, a slope too steep to walk, rough rock, leaning out up to
   `vr_foeai_climb_overhang` degrees, steps too narrow to stand on. Where it ends over a floor (a balcony's slab), its foot
   is under its lowest part if that is no higher than `vr_foeai_climb_leap`. A way for it to the foot, no other fiend
   climbing within 72 units. It starts looking as soon as it has lost the way, and keeps at it for `vr_foeai_climb_mind`
   seconds after it lost sight of you: right under a balcony it sees nothing of you. At most 9 lines and boxes a step.
2. **To the foot, the leap, the climb.** From the leap on its rig moves it every server frame: an entity of its own
   (`vr_fiendclimb`, `.vr_fc_rig`), by velocity and without its box, which is wider than its body held to a wall: three
   lines a frame find the wall, its slope (smoothed) and whoever is in the way. Body along the wall, frames from its own
   strokes. At every pull a claw mark, a scrape, and the wall's own dust and chips (`Claw`, client
   `drillfx::claw`), heavier at the leap and the edge; `vr_foeai_climb_dust` times as many.
3. **Over the edge.** `vr_foeai_climb_mantle` seconds, in `kKeys`: claws on the edge, hangs, chest up, one hind leg, the
   other, stands. Every key is measured from the edge as it is there and from where it will stand, along the wall's slope.
   Stand in its way and it hangs there and strikes at you, 4 seconds at most; after one it tries a little to your left and
   right and comes up beside you.
4. **Off the wall.** `vr_foeai_climb_knock` damage within half a second, or a shove: it falls as a ragdoll and gets up.
   Anything in its way for 0.9 seconds: it lets go and leaves that foot alone for a while.

A wall that moves (a door, a lift) is never climbed. All of it is in fields, so a save in mid-climb goes on. Test:
`vr_agrunt_test 323`, on e1m2 (five places of its balcony, `scratch4 1`: twenty), on vrfoecliffs (eight walls:
`Misc/quakevr/climb/make_vrfoecliffs_map.py`) and on any other map (you where you stand, a fiend at `scratch1 scratch2
scratch3`). `vr_agrunt_debug 1` and `developer 1` say why no wall would do. Scenes: `foe_climb`, `foe_climb_e1m2`,
`foe_climb_cliffs`.

## Fiends leap down at you

A fiend (id's and AD's; not Copper's, whose walk doesn't go through `VR_NAV_Step`) after you, 42 to `vr_foeai_climb_down_height` units over
you, with no way on foot, one that drops off a ledge, or one longer than `vr_foeai_climb_down_detour`. `VR_FA_ClimbDownStep`, beside
the climb's entry; `.vr_fc_state` 6 to 9, its rig `vr_fiendleap`.

1. **Where from.** After `vr_foeai_climb_down_wait` seconds, half of it up to one and a half times: from where it stands; then along its
   own floor, 16 ways, your side first, to where the floor ends or something low (a railing) stands. Each fiend goes round to its own
   side, and never to another's place. No edge about: as far towards you as its way goes, and again from there.
2. **The leap, worked out.** Gravity, where you will be, 110 to `vr_foeai_climb_down_speed` units a second, ending just short of you. Ten
   boxes at most follow the arc; under its end a dry floor, no `trigger_hurt`, and a way on to you. One of its own beside you: to your
   other side. You too near under the edge, or out of reach: a hop off the edge, and after you on foot.
3. **The leap.** It runs there, crouches 0.28 s, and works it out again as it goes. Two never leave within 0.3 s. The flight is the
   engine's; its rig sets the frames and leans its body along the arc, its feet first at the end. The blow is its own leap's, once. No
   fall hurts it; it goes down into a crouch for 0.2 to 0.35 s, longer from higher up.
4. **A rest.** `vr_foeai_climb_down_rest` seconds between a climb and a leap down, and the other way round.

Its claws no longer strike at you from a ledge they can't reach you from (`CheckDemonMelee`). Cost: nothing for a fiend that isn't above
you; else a look for a way every 0.8 s and the search's traces at its steps. Test: `vr_agrunt_test 323` ends with it (`scratch4 -N`: it
alone, N rounds). Scene: `foe_leap_down`.

## Off a grenade or a rocket

The grenade and the rocket do the looking. A rocket tells the armed humanoids near its way once, as it is fired
(`VR_FA_RocketFlies`; the mission packs' rockets too); a live grenade nobody holds tells those in reach ten times a second (`VR_FA_GrenadeLive`): one that
flies, those it will pass within 90 units; one that rolls, those its blast would reach. A humanoid that has found an enemy and sees
the thing in front of it, or hears a grenade within 150 units, may notice (`vr_foeai_evade_chance`, one luck for each
pair of them). It acts after its reaction time, shorter for a rocket and by skill. One from up close, or from behind, still
gets it.

What it does, by where the thing is by then (`Act`):

| What comes | What it does |
| --- | --- |
| a grenade | a roll of 170 units away from it; no room for one, stairs or a steep slope: a lunge of 95 |
| a grenade on the floor it can run clear of with 0.4 s to spare | runs out of its reach, then waits there, facing you, for the blast |
| a rocket that comes within 64 units of it, 0.2 s off or more | a roll across its way |
| a rocket nearer, or a near miss | a lunge to the side it is on already |
| an ogre, a grenade not its own side's that would take 0.3 of its health | a heavy step of 110 units, half the time, then 8 s none |

Elites notice 1.35 times as often, react in 0.6 of the time, go 1.2 times as fast (so they may leave a rocket's way that much later) and can
again after half the wait (`vr_foeai_evade_elite_*`).

The roll (`agstance::rollShapes`, the client's `rollOver`): a low dive with its arms ahead, hands and shoulder down, over its back in a ball,
and up onto its feet. Its height is its lowest point over the floor under it, so its head stays out of the floor on slopes too.

The way is the best of seven, by how far it ends from every live grenade about; no lava, no slime. A roll takes what the blades take (level,
hills, 25 degrees: `VR_FA_Goes`), a lunge aside stairs as well.
Nothing in reach will do: it stays. Its shot or its reload is broken off, as by pain. It never dodges while knocked down, in a tug of war,
after or taking a weapon, in pain or in the middle of a stroke. Ogres ignore rockets.

Cost: nothing while nothing flies. A grenade: one search ten times a second. To notice: one trace. To dodge: some 60 traces at
worst, once a dodge.

Test 320 (`vr_foeai_evade_test.cpp`, on `vrtesthall` and on `vrfoeslopes`). Scenes: `foe_evade`, `foe_evade_elite`, `foe_evade_ogres`.

## Cover

`vr_foeai_cover.cpp`, test 321, scenes `foe_cover`, `foe_cover_pillar`, `foe_cover_reload`, `foe_cover_back`,
`foe_cover_stairs`, `foe_cover_e1m1`. Only a gun of shells, nails or cells,
never an ogre.

**The search.** Every 2 seconds or so with you in sight, 150 to 1200 units away (`vr_foeai_cover_chance`), two stages at
each step of its run: the nearest solid props in turn (not an explosive one), then what your sight
meets on its way to places beside it and behind it, 40 units apart, turning about you: a pillar, a corner, a low wall. There the shadow's edge,
then the spot close behind. A spot will do when there is a way of at most 3 seconds
to it on the navmesh, room to stand, no line from your eyes to its crouched chest, and one from its gun to you: leaning out
round the edge, or standing up over the top. The nearest wins, a little by luck. At most 7 traces a step (a friend in your
line adds one or two); three stages a step while its gun is empty, at most 17. All that search share 18 stages a server frame: one out of turn
thinks again 1 to 6 frames later (`HasTurn`), so a group that finds you at once doesn't look all in one frame.

A spot that would do but for a step under one of its feet, or an edge its gun just doesn't clear, is tried again a few units over, one try
a stage (`kShifts`). On real maps that is every other good doorway. Measured with every monster of e1m1, e2m1 and e3m1 after you at seven
places, 40 s each, two seeds (2027-01-02): of those with guns that fought you for 5 seconds 65 percent took cover (53 before), of
a group in your sight 32 percent were in cover at a time (22 before), never two at one spot.

**First thing.** The moment it finds you it stands and looks, six stages a step (`vr_foeai_cover_first`), and goes before its first
shot. Later it looks while it fires too, two stages a shot's frame (an elite three), so that a burst never holds its search up.

**On its way** with you in sight and its cover behind it or to its side, within `vr_foeai_cover_back` units: it steps there with its gun
on you and fires, its legs' frames by the way it goes. Further off it runs. An elite runs for the first `vr_foeai_cover_dash` seconds
instead of beginning its next burst; with no cover near it never pauses.

**A group** splits up: each is dealt a part, to cover or at you, and keeps it for `vr_foeai_cover_role` seconds or so, or until nobody is
left in cover. A spot within `vr_foeai_cover_apart` units of a friend's counts as further off, one within 90 is taken.

**Round an edge** it stands as far in along the wall as its gun still clears it leaning out low, and leans out no further than its gun
needs. The edge on its gun's own side shows less of it, so that one counts as 70 units nearer. Your eye sees 0.33 to 0.44 of its body
round a pillar, about half round a doorway or a wall's corner (`VR_FA_Shown`, 16 places on its body), none of it down.

**Never left on one knee.** Pain and the like end in id's own run: `ai_run` gives an armed one back to its own (`VR_FA_GiveBack`). It
kneels only where both its feet have a floor (`VR_FA_KneelsAt`): not across a stair's edge.

**Behind it.** Down on one knee, leaning away from the edge, for `vr_foeai_cover_wait` seconds up to twice that; out, one shot or
two (a nailgun: bursts), down. Round a tall one it may go to the other edge next (`vr_foeai_cover_round`). It leaves when you see
it while it is down for 0.4 seconds (you went round it, the crate broke or was pushed), within `vr_foeai_cover_close` units of you,
when its gun is gone from its hands, when it was out twice without a line to you, and after `vr_foeai_cover_for` seconds or so. Two never share
a spot; of those fighting you only `vr_foeai_cover_share` are in cover at a time (more by skill), never all.

**A live grenade** within 170 units: what the dodging (above) leaves to it, it runs off it until it goes off, and no spot that near
one will do. Against its crate it goes along it, never towards lava or slime (`VR_FA_WalkOff`). You walking from side to side 450 units off: in and out of
cover once or twice in 15 seconds.

**Reloading.** Its gun empty, it looks for cover at once, stepping back, for at most 0.7 seconds; goes there, loads on one knee,
fights on from there. None near: loaded where it stands, on one knee with you more than 320 units away.

`vr_agrunt_debug 1` says what it does, 3 why each spot would not do. Its eyes go out with its lean (`FollowEyes`).

## The shambler through a wall

`vr_foeai_breach`, test 324, scenes `foe_breach` (a simple room), `foe_breach_e3m4`, `foe_breach_e1m3` (a tunnel it is too tall for) and, on
the map `vrfoewalls`, `foe_breach_unaware`, `_short`, `_long`, `_thick` and `_core`. A shambler that hunts you, out of its sight and with no
way to you on foot, looks for a wall to break within a fifth of a second (`vr_foeai_breach_wait`). With a way, it breaks the wall only if
that way is three times as long as the one through it (`_longer`) and 200 units of running longer, its blows' time counted in (`_gain`).

- **No way** is also a way that ends behind the wall you lean on: the mesh's nearest place to you may be on its side of a thin wall.
- **The search**, standing for a few steps, four walls a server frame at most (fewer where they take paths: kWork): from the place nearest to you its body fits (you in a corner), eight ways; the
  straight way; where its own way ends; then along your room's walls and its own. A wall counts when it is 1 to 160 units thick
  (`_thick`), the floors on both sides differ by a step at most, its body fits behind it, it can walk to it and from behind it to you. The
  one it is through soonest wins.
- **A window**, when no wall will do because its body cannot go where you are (E1M3's tunnel: 80 high, its floor above the shambler's): a
  hole on the line from its eyes to yours, at most 130 units over its feet. Once it is open it claws or throws its lightning through it.
- **Never**: what is protected against your own rockets (`vr_geomod_protect`), sky, the map's shell, doors, lifts and other working
  brushes, within 64 units of a secret or an exit; with destruction or the weapons' damage to walls off; a fourth wall for one
  shambler, a seventh on one level; 8 seconds of rest after each.
- **The blows**: a short roar, then its own smash, 2 blows and one more for each 32 units of thickness. Each cuts a wider and deeper hole
  (`blastcarve::wound` with its own facets). The last one fits its body, flush with the floor, each side leaning its own way, with two
  more bites out of the edge (`_ragged`).
- **On your side**, from the first blow: a patch broken off where it will open, larger each time, with cracks round it (`_crack`), pieces of the
  wall on your floor, a thud and the crash of what it is made of (`_crash`), and a shake the weaker the further off (`_shake`,
  `_shake_far`): the view on the flat screen, the hands in VR. Rubble hurts (6) right behind a wall that opens.
- **Unaware of you**, it hears your shots through such a wall at half their reach (`_ears`), or sees you through a hole you made, and comes.
- **You reach each other first**: on its way, or while it roars, it lets go of the wall for its own attacks. A wall it has begun,
  it finishes, and it does not forget you meanwhile.
- **It gives up** when no wall will do (again after 5 seconds, or when you are 96 units elsewhere), when it gets no nearer to
  the wall for 0.4 seconds (that place is not tried again), or when the wall holds. Where a whole step has no room, such as at a
  rock's corner, it takes shorter ones along what is in its way first (`Squeeze`).

The map's compiler fills hull 2 wherever no big monster could come from, such as a closed room. A shambler that wants in therefore
moves by a hull of its size made of the map's brushes (`.vr_fb_hull`, `monsterWidth` in `vr_hull.cpp`; made on the pool, the
search waits for it). The navmesh learns of the hole as of any other.

`vr_agrunt_debug 1` prints each phase, 2 each wall it tried and why not. `vr_foeai_hunt 1` sets every idle monster on you, for
scenes with a wall between. `vr_agcam_ent <number>` films any monster, out of your sight too.

## Tuning it

Each move has its switch in Combat > Foe Tactics, a line on the checklist (section "Armed enemies", "Foe tactics") whose Test opens its scene, and its
numbers in Advanced Settings > Debug > Tunables. They act at once, are kept in `tunables.cfg`, and `tune_reset <name>` puts one back. In the
console: `tune vr_foeai_lunge` lists the lunge's.

| Move | Scene | Tunables > Combat > | Names |
| --- | --- | --- | --- |
| Crouch in the open | `foe_crouch` | Foe Tactics - Crouch; how deep and how fast: - Stance | `vr_foeai_crouch_*` |
| Dodges | `foe_evade`, `foe_evade_elite`, `foe_evade_ogres` | Foe Tactics - Evade | `vr_foeai_evade_*` |
| Cover, and the reload behind it | `foe_cover`, `foe_cover_pillar`, `foe_cover_reload`, `foe_cover_back`, `foe_cover_stairs` | Foe Tactics - Cover | `vr_foeai_cover_*` |
| Weave, and round you | `foe_weave` | Foe Tactics - Blades | `vr_foeai_weave_*`, `vr_foeai_round_*` |
| Lunge | `foe_lunge` | Foe Tactics - Blades | `vr_foeai_lunge_*` |
| Strike in passing | `foe_runby` | Foe Tactics - Blades | `vr_foeai_runby_*` |
| Jump slash | `foe_leap` | Foe Tactics - Blades | `vr_foeai_leap_*` |
| Ogre's charge | `foe_charge`, `foe_charge_elite`, `foe_charge_through` | Foe Tactics - Charge | `vr_foeai_charge_*` |
| Fiend up a wall | `foe_climb_e1m2`, `foe_climb`, `foe_climb_cliffs` | Foe Tactics - Climb | `vr_foeai_climb_*` |
| Fiend down at you | `foe_leap_down` | Foe Tactics - Climb | `vr_foeai_climb_down*` |
| Shambler through a wall | `foe_breach`, `foe_breach_e3m4`, `foe_breach_e1m3`, `foe_breach_unaware`, `_short`, `_long`, `_thick`, `_core` | Foe Tactics - Breach | `vr_foeai_breach_*` |

Most scenes set their move's chance to 1, or its wait short, so that it comes at once: tune a chance or a wait in an ordinary fight.

## What it costs

Measured 2027-01-02 on the PC (ThinLTO build, 90 Hz ticks, `vr_svtickprof` with a `SvProfNamedScope` at each entry point), a tick's average over
20 seconds, everything the tactics call included:

| Fight | The whole tick | The tactics | With `vr_foeai 0` |
| --- | --- | --- | --- |
| 32 armed humanoids (`bench_armed_mix32`) | 1.08 ms | 0.03 ms | 0.001 ms |
| 40 monsters, Quake's and AD's (`bench_crowd_ad`) | 1.59 ms | 0.03 ms | 0.001 ms |

The dearest is the search for cover; the longest single call took 0.18 ms of its own. Sixteen in view all down on one knee (`armour_dknights16`
with `vr_foeai_show 1`) add 0.01 ms to a frame's CPU time, nothing to the GPU's. Whole frames of a fight can't be compared with the tactics on
and off: the fight goes another way.

**A shambler's wall** was the one costly moment: each run's longest frame, a blow's, took 6 to 9 ms. Since 2027-01-02 a blow's work is spread
over the frames after it, and its search for a wall stops for the tick after so many traces (`kWork`). The numbers are in DEFORMATION.md,
"A hole without a long frame at 360 a second". What is left is the first strike at you: about 1 ms, once for each of its attacks'
animations, to read the blow's line. Not measured: the Quest.

## Looking at it

`vr_foeai_show` (Tunables > Combat > Foe Tactics - Stance > Show a Stance) holds every armed humanoid in one stance. Scenes:
`foe_stances`, `foe_stances_ad`, `foe_crouch`, `foe_charge`.

The older tests run with `vr_foeai 0` (`Misc/quakevr/test_baseline.cfg`): they are about what armed humanoids do without
the tactics. A tactic's own test or scene sets it to 1.
