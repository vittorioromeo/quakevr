# Testing

How to test a change quickly, without a headset. Playtesting in the headset: [PLAYTEST.md](PLAYTEST.md). "The kit" is the
author's toolkit outside the repository, `C:/OHWorkspace/qvr-kit`; `<name>` is a worktree's name.

The long form (every mock command, every scene directive, how to retest one feature) is in
[archive/TESTING_RECIPES.md](archive/TESTING_RECIPES.md): grep it, don't read it. A comment that cites a section not found
here (`TESTING.md, "Climbing"`) means a section there.

## The rules

1. **While developing, run only the tests of the feature you changed**, and one smoke run. Once each.
2. **Overnight only:** the full suites, repeats over seeds, timings and benchmarks. A release runs its own suite
   ([RELEASING.md](RELEASING.md)).
3. **Every test ends by itself** on its verdict line. A time limit stops it if that line never comes, and that is a
   failure to look into, not a pass.
4. **Run independent tests side by side,** in the background, and go on working.
5. **Old saves, old configs and old network versions need no test** and no code to keep them working, unless the author
   asks ([CODE_STYLE.md](CODE_STYLE.md), "No compatibility with older builds").

## Running one thing

```
bash <kit>/run.sh <name> -Script "map e1m1;wait60;...;toggleconsole;quit" -Filter "regex" -QuitOn "regex"
```

- The run is headless: the mock headset, a hidden window, no sound, frames of exactly 1/72 s played as fast as they come.
- `-QuitOn` ends the run at the first console line that matches. Give it the test's verdict line.
- `-Timeout <seconds>` is the limit (120 by default). The output then says `TIMEOUT after N s`.
- `-Filter` picks the console lines to print. `exit=<code>`, `ENGINE ERROR` and `ENGINE CRASH` show how the game ended.
- End a script with `toggleconsole;quit`. `waitN` waits N server frames.
- **Nothing is drawn** in a run you type yourself, unless it asks for a picture or a timing (two to three times faster).
  A check that reads what is drawn needs `-Draw`. `-Out x.png` saves the run's screenshots.
- `-Sound` turns the sound on: a bug in the sound code never shows without it. `-RealTime` keeps the wall clock's pace.
- One worktree's runs go one at a time. Its test scripts run side by side through `run_baseline.py` (below), which gives
  each its own game folder (a lane, `QVR_LANE=k`).

A test script: `bash Misc/quakevr/<x>_test.sh <name>` or `python Misc/quakevr/<x>_test.py <name>`; its header says what it
checks. Multiplayer: `python Misc/quakevr/mp/mp_test.py suite --only mp_x,mp_y`; `mp_test.py smoke` takes about 50 s.

## Which tests to run

```
python Misc/quakevr/tests_for.py [files...]                                        # what covers this change
python <kit>/scratch/refactor/run_baseline.py <name> --groups suite,agrunt,console,scripts --targeted   # run it
```

- `tests_for.py` lists the closest tests to the changed files (no files given: the branch against origin/next and
  uncommitted edits), at most 15, each with its command. Add what you know it misses. `--why` shows how it chose. For a
  core file, take the ones your change can affect: the overnight run has the rest.
- `run_baseline.py --targeted` runs them side by side. A test that passed with the same inputs is not run again. `--dry`
  lists. What it can't run (`mp_test.py` scenarios) it prints: start those beside it.
- Test as you go with the one or two checks of what you are changing. When it is finished and merged with next, run the
  targeted list once. After a fix, only what failed.
- **A failure:** look for the test in the kit's `NEXT_FAILS.md`. Listed with the same lines: known, go on. Not listed: run
  it once on next. Known flaky tests: `Misc/quakevr/test_flaky.txt`.

Overnight, on the merged tree: `bash <kit>/scratch/refactor/run_baseline.sh <name>` (every suite, then the benchmarks;
`--slow` adds the longest cases) and `mp_test.py suite --profile all`. One full suite runs at a time.

### The spawn census

For a change that must not alter what maps spawn: `bash Misc/quakevr/spawn_census.sh <label> [coop]` loads all 168 maps
(about 3 minutes) on the old build and on the new, then `python Misc/quakevr/spawn_census.py compare scratch/census_<old>
scratch/census_<new>` must say 0 different and 0 only in one.

## Writing a test: one verdict grammar, one library

- One line a check: `<name>: PASS <what>` or `<name>: FAIL <what>`. The last line: `<name>: N passed, M failed`.
- **The end is definite:** `-QuitOn "<name>: [0-9]+ passed"`. A test without a verdict line fails the build
  (`qvr_checks test_verdicts`; one that only shows something gets a row, with why, in
  `Misc/quakevr/test_verdicts_allowlist.txt`).
- **Every test has a time limit** as the fallback: `-Timeout`, or `timeout=` in `qvrtest.run_sh`. Set it to a few times what
  the test takes. Never wrap a runner in the shell's `timeout`: the runners stop their games themselves.
- **Wait for conditions, not for a number of frames:** `vr_waituntil <cvar> <op> <value> <frames>`, `vr_waitprint <frames>
  <text>`. Both go on at once when it holds, and print `timed out` when the frames run out. A fixed `waitN` is only for
  what is measured over that time.
- **Use the libraries.** Game code: `VR_Test_Begin` / `Check` / `Verdict` (`Quake/game/vr_testutil.cpp`). Engine:
  `testkit::Tally` (`vr_testkit.hpp`). Python: `qvrtest.Tally` (`Misc/quakevr/qvrtest.py`). Shell: `check` / `verdict`
  (`source Misc/quakevr/qvrtest.sh`). The build refuses a hand-made tally.
- **Make it run beside others:** paths through `qvrtest.game_dir()` or `qbase${QVR_LANE:+.lane$QVR_LANE}`, no fixed port, no
  change to a file other games read. A script that breaks this holds everyone else up (lane keys, below).
- **The same every run:** `sv_random_seed 7` before `map`, `vr_particle_seed 7` for pictures. One seed is enough.
- **Timing sections** inside a verdict test run only with `QVR_TEST_TIMINGS=1`: an exclusive run waits for every other game.
- **setpos turns noclip on.** Before walking: `setpos ...; noclip 0`. The build refuses a script that forgets it
  (`setpos_walk`); a line that means it says `setpos-noclip-walk`.
- `map` first, then `wait15`, then `god`. One test command at a time: the verdict line is the last command's.

### Test numbers

`vr_agrunt_test N` and the other numbered tests have one registry, `Quake/game/test_numbers.txt` (its header has the
format). Claim the number there in the commit that adds the test; the build fails on a number claimed twice or not at
all. A new numbered cvar gets a `dispatch` line. `vr_agrunt_test` ends on `agtest: test N over: P passed, F failed`.

## The mock headset

`vr_backend mock; vr_enabled 1` (the kit sets both). The commands used most:

| Command | Does |
|---|---|
| `vr_mock_hand <main\|off\|head> <x> <y> <z> [<pitch> <yaw> <roll>]` | places a hand or the head; pitch 70 aims a gun level |
| `vr_mock_hand_to <main\|off> <x> <y> <z>` | a hand at a point of the world; also `weapon`, `spot`, `carried`, `held`, `heldspot` |
| `vr_mock_look <pitch> <yaw>` | turns the head |
| `vr_mock_button <main\|off> <trigger\|grip\|primary\|secondary\|stickclick\|menu> <0\|1>` | a button |
| `vr_mock_stick <main\|off> <x> <y>`, `vr_mock_fingers <main\|off> <trigger> <grip> [<thumb>]` | the stick, the finger sensors |
| `vr_mock_play <file>`, `vr_mock_swing <period>` | a scripted motion, a swinging hand |
| `vr_mock_camera <x> <y> <z> <pitch> <yaw>` | draws the eyes from elsewhere, to see your own body |
| `screenshot`, `vr_eyeshot 1` | the window's view, the eyes' view |
| `imagehash`, `vr_bench_statehash` | sums to compare two runs' textures or game state |

`+grabmain` and `+graboff` grab; the mock's grip button alone does not. The rest (head shake, frame rates and jitter, tick
statistics, start-up times): the recipes, "Harness: the mock headset".

## Batched test cases

Many cases in one game, up to 8 games at once (`Misc/quakevr/testbatch/`): for a script with more than a dozen short runs.

```
source "$(dirname "$0")/testbatch/testbatch.sh"      # after qvrtest.sh
tb_body() {
    log=$(tb_run_sh -Script "map e1m1;...;toggleconsole;quit" -Filter "^reload:" 2>&1)     # was: bash $KIT/run.sh $AGENT ...
    check ...
}
tb_main "$AGENT" tb_body; exit $fail
```

- `tb_main` runs the body twice: once to collect the runs, then with their output. So the body must have no other effect,
  and few processes of its own (skip checks with `[ "$TB_PASS" = collect ] && continue`).
- Between cases `vr_test_reset` puts back the cvars, the keys and the mock headset. It doesn't undo aliases, the campaign, or
  what menus and saves leave behind.
- `-QuitOn` and `-Timeout` work a case. Runs with `-Out`, `-Clean`, `-RealTime`, `-Visible` or a screenshot are played alone.
- New suites: `export TB_RATE=${TB_RATE-72}` (what a lone run plays), and `export TB_NODRAW=${TB_NODRAW-1}` if no check
  reads the picture. Prove a converted suite once against `TB_SLOW=1`, the old way.
- `TB_STATS=1` shows the times, `TB_ISOLATE=1` gives each case its own game. Python: `testbatch.two_pass` or
  `testbatch.Batch`. A change to the batching itself: `bash Misc/quakevr/testbatch/selftest.sh <name>`.

## The release suite: lanes and profiles

`Misc/release/run_test_suite.py` (**release only**; overnight it runs as part of `run_baseline.sh`) plays its tests in lanes,
each with its own game folder and lock. `--list` prints them, `--profile beta` is the short set, `--jobs N` the lanes.
`qvrtest.lane_keys` reads from each script what may run beside it:

| Key | Which scripts | Runs |
|---|---|---|
| `lane0` | use the worktree's own game folder, its `quakevr/`, or a fixed port | in lane 0 only |
| `alone` | take timings, or change a file every game reads | with nothing beside it |
| `batch` | batched suites | a few at once |
| `tele` | build or play `maps/vrteleporters.bsp` | one at a time |

## The test baseline config

Every run starts from `Misc/quakevr/test_baseline.cfg`: the shipped defaults and nothing personal. A test that needs another
setting sets it in its own script. Edit that file, never the copy `quakevr/ironwail.cfg.baseline`.

## Checklist scenarios: how to write one

A checklist line is something a person must judge in the game. What a test can prove gets no line, and what is tried
outside the game goes on the kit's questions page. The format is at the top of `quakevr/checklist.txt`: `<Flat-screen: | VR: |
Flat-screen or VR:> <what to do>: <what you should see> {tags:a,b} {test:<id>}`.

`{test:<id>}` names `quakevr/scenarios/<id>.txt`. Its Test button loads the map, puts everything in place and floats the
line's text. **Every line has a scene** that shows the thing about ten seconds after Test: the player on the spot and facing
it, the weapon in hand, the setting on, only the monsters needed. Use an existing scene if one fits (`vr_scenario list`).

```
title Armed grunts with each melee weapon
map vrtesthall                         # required, loaded fresh each time
start 0 -400 25 -90                    # origin and yaw (default: the map's start); `vr_scenario where` prints yours
god                                    # and/or: notarget, health 50
give "Crowbar" main                    # a weapon into a hand (main|off)
spawn "Armed Grunt: Axe" 240 -80       # units ahead of you, to your left, [up], [yaw]
spawnarmed monster_vr_grunt 2 2 200 40 # by weapon codes, right and left hand (vr_toolgun_armed_list), then as spawn
cvar vr_debug_melee_blades 1           # put back afterwards
cmd impulse 9                          # a console command, after everything is placed
campaign quoth                         # only when the map is in several campaigns
hint Swing at them                     # replaces the line's text: leave it out of a shared scene
mp coop                                # a local multiplayer game (coop|dm), before any bot
bot passive 128 0 "Knight's Sword"     # a bot (passive|active): ahead, left, its weapon [main|off]
```

- Names for `give` and `spawn` are the toolgun's labels, exactly (`vr_toolgun_spawnlist`).
- Good spots: `vrtesthall` at `start 0 -288 25 90` (640 units free ahead); `dm3` at `start 632 -648 88 0` for deathmatch.
- Flat or VR is chosen when the game starts, not by the scene. Headless flat: `-ExtraArgs "-flatscreenmode"`.
- A scene that needs an add-on's data is skipped where that is missing, which is not a failure.
- **Check:** `python Misc/quakevr/checklist_tests_check.py`, then in a run `vr_scenario validate` and `vr_scenario runall quit
  <id>` (`SCNRUN|<id>|OK`). Only the scenes you touched: all of them are the overnight run's.
- Every directive, bots, armour and add-on scenes: the recipes, "Harness: checklist scenes".

## Debug build

`bash <kit>/build.sh <name> --debug`, then `run.sh <name> -Debug ...`: SDL's and Zancle's assertions on. `exit=42` is a failed
assertion. Filter on `ENGINE|exit=|TIMEOUT|GL api (error|undefined)|GL error caller`. Never start a Debug build without the
kit or `SDL_ASSERT=abort`: it opens a dialog and waits. More: the recipes, "Harness: the Debug build's assertions".

## Scripts removed

A test script that only an old note names: `git log --diff-filter=D -- Misc/quakevr/<name>` finds the commit that removed it,
`git show <commit>^:<path>` prints it.
