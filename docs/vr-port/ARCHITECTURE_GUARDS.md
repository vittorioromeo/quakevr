# Guards: making the review's mistakes hard to write

The review of December 2026 fixed 115 things. This is what kinds of mistakes they were, why nothing stopped them, and
the smallest changes that would. The table of every bug is the review's `report_arch.md`; sizes are counted in the tree
at `bf820a33fe`, tests left out.

## 1. What went wrong

Of the 115 commits 37 fixed no bug (13 dead code, 20 speed, 4 notes and tidying). The other 78, by the mistake behind them:

| | The mistake | Bugs | Examples |
|---|---|---|---|
| A | Moved, fed or drawn for one local player only: a wrong "once a frame" test | 11 | wall torches without flames in seats 2-4's tiles; the second player's weapon wheel never appeared; other seats' lights never faded |
| B | A choice made by the first player's eye for everyone | 3 | rain, lamps on wet ground, torch lights |
| C | One variable holding one player's (or hand's) state; one player's reset clearing all | 9 | a flick of player 1's shotgun opened player 2's; two cell cords were one; a chainsaw and a drill shared a handle |
| D | "The current player" read deep down, where the subject was someone else | 5 | your lean rolled another player's lying body; a crate looked at the first player's weapons only |
| E | A global overwritten by a nested call | 4 | three blasts that lost their victims behind an explosive box; limbs flung from the wrong blast |
| F | An entity, slot or index kept after it was freed, reused or moved | 5 | a dead monster's path steered the next one in its slot |
| G | State that outlived its map, life or connection | 6 | the grapple's button dead for ten minutes after a map change |
| H | A cache whose key or clearing forgot something | 3 | the navmesh kept after a map's liquid changed |
| I | Outside data used without a check | 5 | a hostile server's index; a map's name run as a command |
| J | Text that doesn't come back as the same value | 4 | weapon variants rounded in a coop save |
| K | A way out of a function that skipped the clean-up | 3 | a loading plaque left up |
| L | Plain logic | 20 | a sign, a missing case, a bound |

Kinds A to D, "for which player?", are 28 of the 58 that aren't plain logic. Two kinds the author named hardly show in the
115, because they were looked for afterwards: server messages and settings that reach the wrong player, and VR and flat
play each with its own version of a rule (shove, kick, force grab). They show in the later fixes (a guest's holsters by
the host's setting, fog sent to the first player only) and in the open decisions 2, 10, 11 and 12.

## 2. Why today's guards let them through

Splitscreen has guards already: per-seat storage (`PerSeat`, `Part`, `ClientScene`), a view of one seat that is handed on
(`SeatCtx`), and a check that refuses new file-scope state.

**Finish the move, or change the design? Both, and for different kinds.**

- **Kind C is the unfinished move.** 6 of its 9 bugs were in plain variables on the check's old list, 3 in state already
  moved (a reset that cleared every seat, a guard moved without its state, a value per seat but not per hand). Where the
  state had moved whole, no two players shared it. The list still has 5,758 lines, and the review did not shorten it: its
  fixes made `x` into `x[maxSeats]`, which the check counts the same, indexed by "the current seat".
- **Kind A is a hole in the design.** 5 of its 11 bugs were in state already moved, in whole or in part. The storage was
  right; the function was called for one seat only. `SeatCtx` says who, never how often. Moving more state won't stop
  this. There are 286 hand-written tests of the frame's number in 125 files, and each is a chance to make the mistake.

Three more holes:

- **The checks on game code read a folder that is gone.** 10 of the "canonical helpers" rules look at `QC/*.qc`. The game
  code became C++ on 29 November, so since then they pass on nothing, without a word.
- **The old "first player" rule taught the mistake**: it sent people to `VR_Player()`, which is the first player.
- **A reset is one function for all seats** unless its writer remembers otherwise.

## 3. The design

Rules for all of it: an API that can be misused is removed, not joined by a better one. No virtual calls, no allocation
and no cost a frame. Each guard is a compile error where it can be, else an error of the source check, else a debug
assert.

### 3.1 A search owns what it found (done: the pilot)

QuakeC's `findradius` linked what it found through one field an entity, `.chain`. A victim that blew up searched too, and
the first blast's list was gone.

```cpp
e = bi::findradius (org, 160.0f).ofs ();          RadiusList inRange (org, 160.0f);
for (;;) {                                        for (int e = inRange.next (); e; e = inRange.next ())
    if (!e) break;                                    T_Damage (Ent (e), ...); // may search again
    T_Damage (Ent (e), ...); // may search again
    e = E (e)->chain.ofs (); // whose list now?
}
```

The old call no longer exists. The list can't be copied or kept, and `.chain` in game code fails the source check outside
the few files where a mod links things of its own. *Catches* the three blasts. *Doesn't catch* the fourth of kind E (3.6).

### 3.2 Whose turn, and how often: `WorldStep` (kinds A and B; done: `vr_framestep.hpp`)

Two things can happen in a drawn frame: what everyone shares moves on once, and each seat draws. Today both sit in one
function, behind a test its author writes. Instead a view's set-up (`VR_SetupViewEntities`, which every drawn seat goes
through: a headset, a flat screen, a tile), and nothing else, makes a `seat::FramePass`, and only that gives a step:

```cpp
// before: one function, a bool, and hope           // after: two, and neither can do the other's work
void rubble::frame (bool runs)                      void rubble::step (const WorldStep&);
{                                                   void rubble::draw ();
    if (runs) { ...move... }
    ...draw...                                      if (const WorldStep* world = pass.worldStep ())
}                                                       rubble::step (*world);
                                                    rubble::draw (); // into every seat's scene
```

- `WorldStep`: `now ()`, `seconds (most)` since the last one (0 paused, in a map's first frame, when the clock went back).
  No eye and no player: what matters to someone is asked of every local player (`seat::forEachLocalSeat`), never of the
  first (kind B). One pass of a frame has it, the first that asks; in the others `worldStep ()` is null.
- `SeatStep`: the same with its `ctx ()`. Every drawn seat's pass has one; null when the view is only set up again in the
  same frame (a dialog's redraws): drawn, not moved on.
- Neither can be made, copied or kept elsewhere, so nothing needs a frame number of its own, and a player's own thing
  can't be stepped for the first player alone.
- `qvr_checks canonical`, `frame-test`: `host_framecount` compared (`==`, `!=`), counted by file, and the number may only
  fall. Not counted: "a frame ago" (`== host_framecount - 1`), a random seed.

*Moved so far:* everything `VR_SetupViewEntities` steps: rubble, floods, blood streams, stump jets, strands, casings,
clippings, boughs, fire, flames stirred, embers and drips, wounds, player gore, bubbles, weather and its roof, grass
sounds, the lamp, the lighter, the saw, shocks, smoke, flashes, debris, barrel smoke, beams over loot, belt chains, ammo
counters. *Left (229 tests, 114 files), on purpose:* "drawn in this frame" (a pose, a lit lens), what is worked out when
first asked for (light grids, the gadget's hologram, the visor's clock, cobwebs and moss with their draw), tests,
profiling. *Not moved, would be better:* `goresound` and `drips` (a `sharedOnce` bool on another branch: pass the steps).

*Catches* all 14 of kinds A and B. *Doesn't catch* a step that forgets to exist, or one that asks only the first seat for
what it needs by hand (`cl.`, `r_refdef` in a step: `seat_state`'s ceilings).

*Proving a move:* `QVR_RANDOM_SEED=7` in the environment starts the effects' random streams the same in each run, and
`vr_debug_scene_digest 1` prints a hash of each view's entities, lines, lights, particles and blood marks. One seat: the
same digests before and after, to the last frame. Four tiles: two runs of one build part after some 1,100 views, so equal
up to there.

### 3.3 One player's state (kind C)

The storage types stay. Three gaps close:

- The check counts `[maxSeats]` arrays and `[CL_SeatIndex()]` as unmoved state (49 and 51 places), so that a fix is a move.
- A `ClientState` reset is handed the `SeatCtx` it is for (41 resets), and `forEachStored`, which reaches every seat, is
  not allowed in one.
- `PerHand<T>`, indexed only by a `Hand`, for what each hand has: the same mistake one level down.

*Catches* the 9, once the file has moved. *Doesn't catch* two things in one value that aren't seats or hands.

### 3.4 Say who (kind D)

`seat::current()` (207 uses in 95 files) stays for the engine's own entry points, commands and menus. Code about *a* body
or *a* player takes them as a parameter. The source check holds a ceiling for each file, zero for the files that draw
bodies. In game code, taking the first player outside a loop over the players is an error (137 places to look at; most are
solo-only or loops). In a debug build, reading the current seat off the main thread asserts.

*Catches* 4 of 5 in the check, the sound mix's by the assert. *Doesn't catch* a wrong player passed on properly.

### 3.5 Time that belongs to a map: `ClientStamp` (kind G)

Four of the six were the same: `last = cl.time` kept over a map change, where the clock starts again.

```cpp
float last;                                         ClientStamp last;
if (cl.time - last < 0.25f) return;                 if (last.within (0.25)) return;
last = cl.time;                                     last.mark ();
```

A stamp remembers which run of the clock it is from, and one from another run is simply "long ago": no reset to forget.
There are 687 such uses in 114 files; the ones that matter are kept in file-scope state. *Catches* the four. The fifth
(an enemy held by a player who left) is `PerConnection`, which exists. The sixth needs a test.

### 3.6 One "what a blow does" (kind E's fourth, and VR against flat)

`Blow { who, with, at, from, speed, kind }` is made by the hand, the flat key or the monster, and *one* function says what
it does. Whether it came from a headset is not in it, so the rule can't differ by it. The blast's centre travels in it
too, and is no global a chained blast can overwrite. The shove (decision 12) is first, then the kick, then the force
grab's leniency.

### 3.7 Entities that may be gone (kind F)

`EntRef` holds an entity's number and its life's count. `get()` gives the entity or nothing, and has to be asked again
after game code ran. `PerEdict<T>` starts afresh when a new entity takes the number. The world is never "null" in one
place and "entity 0" in another. *Catches* 4 of 5 where used. Only for what is *kept*: a local pointer stays a pointer.

### 3.8 Who is told, whose setting

Few places, so small types: a message is written through `to::one (player)`, `to::everyone ()` or `to::near (org)`, and
the bare `msg_entity` is gone (14 places set it by hand; 92 writes). Settings are marked in their list as the server's or
the player's. The server reads a player's setting only as `pref (player).x`. `QVR_PREF` is half of this already.

### 3.9 Outside data and text (kinds I and J)

`MSG_ReadIndex (limit)` in place of a byte used as an index. Command text with a name in it only through one quoting
function. Numbers that are read back written by one function that keeps them exact. *Catches* 7 of the 9.

## 4. What it would have caught

| | Bugs | Share of the 58 that aren't plain logic |
|---|---|---|
| Doesn't compile | 36 | 62% |
| Source check | 9 | 16% |
| Debug assert | 3 | 5% |
| Nothing here: a test or a review | 10 | 17% |

And none of the 20 of plain logic. These are the numbers with everything moved. A file not yet moved is as open as today.

## 5. The plan

Best value for its risk first. Each step ships alone. "With" names the group of WAVE4 that has the same files open now.

1. **Wake the dead checks.** Point the 10 `qc-*` rules at `Quake/game`, write today's counts into the allowlist, and make
   a rule whose folder is empty an error. Add "the first player outside a loop". *Size:* one check, one list. *Risk:*
   none. *Proof:* the check fails on a planted copy. *With:* nobody.
2. **A search owns what it found.** Done (section 6).
3. **`WorldStep` and `SeatStep`.** Done (22 December 2026): the types, `VR_SetupViewEntities` and what it steps, the
   falling count. What is left and why: 3.2. Next to be worth it: `goresound` and `drips` when their branch is in.
4. **`ClientStamp`** for kept state. About 40 files, mechanical. *Risk:* low. *Proof:* a map change at 600 s, then every
   button. *Then:* `cl.time` stored in a file-scope float is a check error. *Can run beside 1, 3 and 5.*
5. **Recipients of messages.** 43 files, mechanical. *Risk:* low. *Proof:* the message log of a coop run equal. *Then:*
   `msg_entity` doesn't compile. *With:* I (mod files).
6. **One blow.** The shove first; G is doing it now, so take what they make as the pattern. Then the kick and the
   leniency. *Risk:* middle, the feel. *Proof:* the shove, kick and force-grab tests in both modes from one table. *With:* G.
7. **Finish the seat move, by worth and not by the list's order.** The gaps of 3.3 first (one check, 41 resets). Then only
   files whose state is a player's: the 18 with `[maxSeats]`, then hands, weapons and wrist. *Risk:* low a file. *Proof:*
   `seat_state_test.py`, the split tests. *With:* H, G. *Not at the same time as 3 in the same file.*
8. **Say who.** Ceilings on `seat::current()` and `sv_player` (190 uses in 4 files, most of them right), zero for the
   files that draw bodies. *Risk:* low. *With:* nobody.
9. **Settings by owner.** Mark the list first, generated; then the server's reads. *Risk:* middle: it can change what a
   guest gets, which is the point. *Proof:* a two-client run with different settings. *With:* E, F, G.
10. **Outside data and text.** `cl_parse.c`, the menus that start maps, the savers. *Risk:* low. *With:* E, which has the
    add-on list and the packages' `.cfg` now: after it.
11. **`EntRef` and `PerEdict`** for state kept between frames. Navigation first, then grabs. *Risk:* middle. *With:* F, G.

1, 4, 5 and 8 can run side by side. 3 and 7 touch the same files and go one after the other.

### Not worth doing

- **Emptying the old list of 5,758 names.** Most are tables, caches and the server's own. Only a player's state matters.
- **A seat parameter on everything.** `SeatCtx` through code that is the same for everyone hides the calls that matter.
- **`EntRef` for every entity variable.** Thousands of places, for 5 bugs, all of them in kept state.
- **A type for cache keys, or one for early returns.** 3 bugs each, all different. A review finds them.
- **An event system or a component framework.** It would move the question "for whom?", not answer it.
- **Rewriting the imported mods' code** beyond what a removed API needs.

## 6. The pilot: `findradius`

- **Gone:** `findradius`, `findradiusmoving`, `findportalcone` and `findcone` (which nothing called) as functions that
  return a chain, in the engine and in the game code.
- **In their place:** `RadiusList` (`Quake/game/vr_radiuslist.h`), with `RadiusList::moving` and `RadiusList::portalCone`.
  Every loop over a search uses it, tests and imported mods included.
- **Cost:** none added. The lists lie on one stack, so a search allocates nothing (the first `RadiusList`, for blasts
  only, did). The entities come in the same order.
- **Guards:** the old calls don't compile, a list can't be copied, stored or made with `new`, and the rule `game-chain`
  refuses `.chain` in game code outside 6 named files.
- **Changed on purpose:** a loop whose body set off another search could lose the rest of its finds or walk the other
  search's. Now it can't. One removed while the list is read is passed over.
- **Kept on purpose:** four blasts of imported mods hurt while walking the shared chain, and so do the original mods: AD's
  ring blast and boil, Copper's Shub-Niggurath gibs and gibbed zombies. They use `SharedChain`, which behaves as QuakeC
  did and says so at each use. Each becomes a normal blast by changing that one word.
- **Also better:** a search no longer writes over links a mod keeps in `.chain` (Copper's faders).
- **Proof:** two fights whose runs repeat exactly (fuel tanks blown up beside boxes, rockets at 16 armed grunts), recorded
  before and after: all 1,305 ticks the same in all 4,428 fields that aren't text or `.chain`, with up to 68 searches a
  frame. The four imported blasts were not played.
