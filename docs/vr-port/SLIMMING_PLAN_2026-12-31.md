# Slimming plan: why the project has four million lines, and how to make it smaller

31 December 2026 · Quake VR UNLEASHED · branch `next` · counted at `e4bce65fe4` (what landed since then is not in the numbers)

[In short](#in-short) · [Before 1.2.0](#before-120-three-things-to-settle) · [Where the lines are](#1--where-the-lines-are) · [Why](#2--why-there-are-so-many) · [What the plan gives](#3--what-the-plan-gives) · [The work](#4--the-work-in-waves) · [Your call](#5--your-call) · [Other sessions](#6--what-other-sessions-are-already-doing) · [Not worth it](#7--looked-at-and-not-worth-doing) · [Keeping it small](#8--keeping-it-small) · [Faults found](#9--faults-found-on-the-way) · [What this rests on](#10--what-this-rests-on)

## In short

**The repository holds 3,988,482 lines of text.** A quarter is libraries by other people, another quarter is data, documents and scripts. The game itself, with its tests, is just under two million.

**There is no single cause and no large pile of copied code.** The project grew fast, and little was taken away. Since September 551 commits were clean-ups and took out 260,000 lines net; the 9,743 others added 1.68 million. (51 very large mechanical commits are left out of both.) The largest needless parts are libraries copied whole, game code that still has the shape of the machine that converted it from QuakeC, tests written as numbered steps, and finished tools that stayed.

**The plan takes out 592,000 to 633,000 lines.** The repository would then hold 3.36 to 3.40 million lines. The aim is that players, tests and speed notice nothing. That is an aim and not yet a result: nothing has been built, run or measured. Four things do change:

1. What [section 5](#5--your-call) asks you about.
2. Settings from before 1.2 are reset once (4.14, after 1.2.0, as you decided).
3. Both sides of a network game need the new build (4.6).
4. An old save made in a Copper or Arcane Dimensions map may load with an entity that does nothing (2.6).

Of what goes:

- **444,000 to 463,000 lines need no decision from you.**
- **148,000 to 170,000 lines wait for one of your answers.** I recommend yes to nearly all of them.
- A further 188,000 to 399,000 lines would only make the number smaller, not the code simpler. I list them apart and leave them out of every total.

**Two limits.** First, 56 to 59 % of what goes is libraries and data that nobody reads, so the count falls faster than the effort of working here. What changes daily work is waves 2 to 4: 179,000 to 211,000 fewer lines in the game, the VR module and the tests. Second, no script can shorten the VR module's own logic. 28 random stretches, rewritten by hand, came out a fifth to a quarter shorter, but only after reading every caller. That pays when a file is open anyway, not as a sweep.

**It comes back unless something stops it.** From 4 to 16 December the VR module grew by 16,000 to 18,000 lines a day. In the last week it shrank by 26,000, because you had things taken out. The rule against regrowth ([section 8](#8--keeping-it-small)) matters as much as the cutting.

**When.** Nothing goes into `next` until you say merge. Before 1.2.0: only wave 0. Everything else comes after the 1.2.0 tag, on the way to 1.3: wave 2 rewrites almost every game file, 4.6 changes the network version and 4.14 resets old settings, and a 1.2.x patch may do none of that. After the tag: wave 1, then wave 2, then 3.1 alone as a trial, then the rest.

**Wave 0 is done**, on the branch `agent/slimwave0`, all but the check on comments (0.3's second half), which waits for question F. It lands when you say merge. The letters A to K can wait until 1.2.0 is out.

Most steps were counted on a copy and then checked by a second agent. [Section 10](#10--what-this-rests-on) says how, which ones were not, and what that can't show.

## Before 1.2.0: three things to settle

- **The packages contained files that belong at home:** a tool's record with 88 folder names of this PC, recordings, 22 MB of map sources and some test output, 77 files and 39 MB in all. From the next package on step 0.2 leaves them out. Whether they should also leave the published downloads and the history is yours to decide; the work order has the details.
- **Both release texts promised that settings from 1.0.x carry over.** Those of 1.0.0 are reset already. Step 0.5 changed it to "from 1.0.1, 1.1 and the 1.2 betas". When the cut at 1.1.0 that you chose today is built, "1.0.1" goes from both lines; the Box3D session will ask you when.
- **The Linux packages were development builds.** With step 0.6 they are release builds that name their version and commit. No Linux package has been built with it yet: the first automatic build after the push shows whether it works.

The Linux package, the other way round, lacked three taunt files. Step 0.2 added them.

## 1 · Where the lines are

| What | Lines | Share |
| --- | ---: | ---: |
| VR module: movement, hands and weapons 441,000; physics and gore 224,300; menus and studios 213,100; effects 161,000; split-off engine parts 19,900 | 1,059,464 | 27 % |
| Libraries by other people | 981,398 | 25 % |
| Data kept as text: maps 321,100, body models, manifests, lists | 518,029 | 13 % |
| Test files (another 124,000 lines of tests stand inside the VR module's files) | 369,683 | 9 % |
| Tools, scripts, Setup, build files | 282,090 | 7 % |
| Documents, 167,342 of them the closed round notes | 225,429 | 6 % |
| Game code of id, the mission packs, Arcane Dimensions, Copper, the bots | 219,764 | 6 % |
| Our own game code | 186,439 | 5 % |
| Ironwail's files, the Vulkan renderer, the shaders | 146,186 | 4 % |
| **Together, 8,889 files** | **3,988,482** | |

Your own counter leaves out documents, data and libraries; it says about 2.2 million.

In thousands, code and Markdown only:

| | 11 Aug | 1 Oct | 2 Nov | 30 Nov | 24 Dec | 31 Dec |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| VR module with its tests | 0 | 143 | 442 | 744 | 1,182 | 1,156 |
| Game code (QuakeC, from 30 November C++) | 0 | 80 | 308 | 1,520 | 1,570 | 608 |
| Libraries | 82 | 289 | 496 | 745 | 940 | 957 |
| Everything else | 118 | 191 | 336 | 476 | 572 | 671 |

The last column is `next` at midday. The mods' unreachable code went that afternoon, and the game code is 595,000 lines now.

The VR module appears with three sizes: 1,059,000 is all its files except the test files; 935,000 is the same without the 124,000 lines of tests inside those files; 1,156,000 is with all its tests.

## 2 · Why there are so many

1. **Speed without taking away.** Finished switches kept their old side, one-time tools stayed after their one time, and an investigation's prints stayed after its answer. No rule asked for the opposite.
2. **The conversion from QuakeC.** 408,000 lines of QuakeC became 1.52 million lines of C++. Your sweeps in December brought that to 595,000. What is left still has the converter's shape: a temporary for every step, an `if` and an `else` for a value that has a default. Our own functions are 54 % longer than the QuakeC they came from.
3. **Libraries copied whole.** 141,000 lines are the numbers of one neural network, the voice filter's. Another 105,000 are headers and sources that no build reads.
4. **Generated and recorded data in git as text.** 26 map sources, eight body models, a 67,000-line manifest.
5. **Tests as hand-numbered steps.** Tests are about 490,000 lines, a quarter of what we wrote ourselves. Most wait by hand: a step number in a global, a frame counter, a chain of `if (step == 7)`. A quarter of them stand inside production files; in 116 files they are a third of what you scroll through.
6. **The layout.** 266,000 lines of the VR module with its tests hold nothing but a brace, 23 % of it. One formatter run on 1 December added 59,000 lines. That is your style and the plan doesn't touch it, but it means a smaller count is not always simpler code.
7. **Things written several times by design.** A setting stands in three places, a console command in four, every game function has a declaration beside its definition, and the armed humanoids' pose exists twice and has drifted apart.
8. **History in comments.** Dates, who asked, which round. The commit already says it.

**What is not a reason:** copy and paste. Only 3 % of the code stands in repeated stretches of any length worth folding. There is no second renderer left and no large hidden pile of functions that nothing calls. Most of the lines are real features: 746 separate groups of files, of which the largest, the menus, is 6 %.

## 3 · What the plan gives

| Kind of step | Lines fewer | What it means |
| --- | ---: | --- |
| Simplifies code | 116,000 to 143,000 | Less to read for the same behaviour |
| Deletes finished or unreached things | 226,000 to 235,000 | Nobody lands in it by mistake any more |
| Written by the build instead of by hand | 27,800 to 28,300 | One place to edit instead of two |
| Packed as binary | 208,000 | The count falls and searches get quieter; nothing gets simpler |
| Layout only | 14,400 to 18,500 | One table with one row a line; some comment frames in Ironwail's files on one line |
| Makes mistakes rarer | costs 200 to 360 | Costs a few lines |
| **Together** | **592,000 to 633,000 lines** | |

By part of the project:

| Part | Today | After | |
| --- | ---: | ---: | ---: |
| Libraries | 981,000 | 714,000 to 715,000 | −27 % |
| Data kept as text | 518,000 | 432,000 to 433,000 | −17 % |
| VR module without tests | 935,000 | 885,000 to 891,000 | −5 % |
| Tests, in their own files and inside the VR module's | 494,000 | 425,000 to 446,000 | −12 % |
| Tools, scripts, Setup, build | 282,000 | 236,000 to 243,000 | −15 % |
| Mods' and id's game code | 220,000 | 166,000 | −25 % |
| Our own game code | 186,000 | 142,000 | −24 % |
| Ironwail, Vulkan renderer, shaders | 146,000 | 129,000 to 134,000 | −10 % |
| Documents | 225,000 | 225,000 |  |

What you asked for, one by one:

| You asked for | What the plan does | What to watch |
| --- | --- | --- |
| The same features | It removes only what nothing uses, or what you say yes to | The four changes listed at the top |
| Easier to understand, for agents and people | Searches without libraries and closed notes (0.1). Tests out of the production files, a third less to scroll past in 116 files (3.2). Tests that read from top to bottom: "fire, wait until it lands, check" instead of twelve numbered steps (3.1 to 3.4). Game functions that show what they do (2.1). Plain typed calls between engine and game, so that a search finds the callers (4.6) | Three steps make the code shorter but put part of it out of sight: 2.5, 3.6 and 4.9. Their orders say how to keep it findable |
| Less repetition, fewer mistakes | One pose for the armed humanoids; today every change is made twice, and 35 of 67 pairs of functions no longer agree (4.8). One place for a setting, a command, a call to the player's view, a numbered test (4.11, 4.7, 4.9, 3.6) | Rewriting by hand makes mistakes that compile. Every order says how to prove a step |
| The same speed | Nothing: this is not a speed plan, and no speed was measured | Measure on the Quest before and after 4.4, 4.8 and 4.15 |

**The cheapest gain of all** is 0.1: three small `.ignore` files take nearly a third of all lines, 1.24 million, out of ordinary searches. A search that names one of those folders still finds everything in it.

## 4 · The work, in waves

Every step has a **work order** in [scratch/slimming/orders/](../../scratch/slimming/orders/): what to do, what the first attempt got wrong, who else reads the thing, and how to prove that nothing changed. "Q" names the question in section 5 that a step waits for. Every step goes on a branch of its own.

### Wave 0 · Before 1.2.0: nothing in the running game changes

Done on `agent/slimwave0`, but for 0.3's second half.

| | Step | Lines fewer | How | Q |
| --- | --- | ---: | --- | :-: |
| 0.1 | [Hide libraries, maps and the closed round notes from searches](../../scratch/slimming/orders/0_1-ignore-files.md) | none | hand, 3 small files |  |
| 0.2 | [One list of game files that don't ship, instead of three](../../scratch/slimming/orders/0_2-not-shipped-list.md) | costs 40 to 50 | hand, 1 new file, about 6 edited |  |
| 0.3 | [A check that keeps large, generated and stray files out; a second one that keeps dates and requests out of new comments](../../scratch/slimming/orders/0_3-growth-check.md) | costs 110 to 150 | hand, 1 check and 1 list | F, second half |
| 0.4 | [Correct what agents read as rules; closed papers to the archive](../../scratch/slimming/orders/0_4-guides-true.md) | costs 20 | script for the moves, hand for the texts |  |
| 0.5 | [The promise about old settings, corrected in both release texts](../../scratch/slimming/orders/0_5-settings-promise.md) | none | hand, 2 lines |  |
| 0.6 | [The Linux packages as release builds](../../scratch/slimming/orders/0_6-linux-release.md) | none | hand, 5 files |  |

### Wave 1 · Take out what nothing uses

Mostly scripts and deletions. Together 413,000 to 422,000 lines.

| | Step | Lines fewer | How | Q |
| --- | --- | ---: | --- | :-: |
| 1.1 | [The voice filter's weights as one binary file](../../scratch/slimming/orders/1_1-voice-weights.md) | 141,000 | script for the file, about 8 files by hand |  |
| 1.2 | [Library files that no build reads](../../scratch/slimming/orders/1_2-library-files-unread.md) | 105,000 | script, 135 files; about 15 by hand |  |
| 1.3 | [Library code that is built and never called: parts of curl, opus, Doom and the music codecs](../../scratch/slimming/orders/1_3-library-code-uncalled.md) | 19,700 to 20,600 | script, 41 to 48 files; 3 READMEs and 2 CMake lines by hand |  |
| 1.4 | [The relief generator's 67,000-line manifest packed](../../scratch/slimming/orders/1_4-relief-manifest.md) | 67,300 to 67,400 | script and hand, about 7 files |  |
| 1.5 | [Model generators whose models now live in Blender](../../scratch/slimming/orders/1_5-model-generators.md) | 9,000 to 9,700 | script for 18 files, about 14 by hand |  |
| 1.6 | [Finished one-time tools: QuakeC rewriters, include sweeps, converters](../../scratch/slimming/orders/1_6-one-time-tools.md) | 5,500 to 6,050 | script for 24 deletions, 3 files by hand |  |
| 1.7 | [Test output and rig files kept twice in the game's data; the Tunables rows of menu_paths.txt](../../scratch/slimming/orders/1_7-game-data-leftovers.md) | 7,150 to 11,100 | script and hand, about 32 files |  |
| 1.8 | [The interpreter's leftovers: code for loading other mods' progs.dat, which the game already refuses](../../scratch/slimming/orders/1_8-foreign-progs.md) | 1,050 to 1,400 | hand, from the prototype, 13 to 17 files |  |
| 1.9 | [Uncalled functions, built-in reload values that the data file replaced, and save formats that no release wrote, in the VR module](../../scratch/slimming/orders/1_9-own-dead-code.md) | 650 to 660 | hand, from the prototypes, about 15 files |  |
| 1.10 | [Setup and build scripts: one list of mods, one test table, dead helpers](../../scratch/slimming/orders/1_10-installer-build.md) | 1,420 | hand, from the prototype |  |
| 1.11 | [Includes that name nothing the file uses](../../scratch/slimming/orders/1_11-unused-includes.md) | 1,060 to 1,560 | the project's own script, about 580 files |  |
| 1.12 | [Menu rows on one line each, like settings already are](../../scratch/slimming/orders/1_12-menu-rows-layout.md) | 14,400 to 14,500 | script, 1 file |  |
| 1.13 | [What upstream Ironwail left dead: IPX, packed map texts, unused headers and functions](../../scratch/slimming/orders/1_13-upstream-dead.md) | 19,300 to 20,300 | script for the functions, about 40 files | C |
| 1.14 | [Small things that need a yes: trace prints, the animation recorder, scenes without a checklist line, the old rig base, six scripts that build guns, six Setup items](../../scratch/slimming/orders/1_14-small-yes-no.md) | 13,800 to 14,700 | hand and script | F |
| 1.15 | [The two recordings in quakevr/poserec out of the repository](../../scratch/slimming/orders/1_15-body-recordings.md) | 6,300 | hand, 2 files and two comments | F |

### Wave 2 · The game code, in one campaign

Two scripts do steps 2.1 to 2.6: one for the mods, one for our own game and its tests. Both are written, and both ran today on `e4bce65fe4`, each alone; every converted file passes the compiler's syntax check. **They have not been joined yet.** They write animation runs in two different ways, about 12 tools and the shared headers need work by hand, and nothing was linked. The order lists what is missing.

Nearly every changed function was run in its old and its new form, in a small interpreter, on the same random values, and only taken when both made the same calls and stores. The exceptions are named in the orders; 2.4 is the largest, its neighbours were read by hand. In a trial this check caught 246 of 250 mistakes put in on purpose, so about one in sixty would slip through. The first real test is a build and one night of all game tests.

All files change at once, so this needs a moment when no other branch touches `Quake/game`; the scripts can simply be run again on whatever `next` is by then. Together 114,000 to 119,000 lines.

| | Step | Lines fewer | How | Q |
| --- | --- | ---: | --- | :-: |
| 2.1 | [What the converter left, written as plain C++: values set twice, needless temporaries, an if and an else for a default, printed texts, tables](../../scratch/slimming/orders/2_1-game-sweeps.md) | 48,500 to 54,200 | two scripts, already written |  |
| 2.2 | [The `// file.qc:N` lines, and quoted QuakeC that only repeats the code](../../scratch/slimming/orders/2_2-quakec-comments.md) | 17,100 | the same scripts | D |
| 2.3 | [Animation frames as runs; ten bites and thirteen Honey starts written once](../../scratch/slimming/orders/2_3-frame-runs.md) | 8,100 | the same scripts | H |
| 2.4 | [Another 3,048 lines of the mods' code that nothing calls](../../scratch/slimming/orders/2_4-mods-unreached.md) | 3,050 | the mods' script, its first step | F |
| 2.5 | [A game file's includes, declarations and builtin wrappers written by the build](../../scratch/slimming/orders/2_5-heads-by-build.md) | 26,600 | the same scripts, about 12 tools by hand | B |
| 2.6 | [Copper's and Arcane Dimensions' own versions of monsters, items and weapons that ours replace](../../scratch/slimming/orders/2_6-mods-own-versions.md) | 8,200 | script with a name list; 14 files go | G |
| 2.7 | [What the scripts leave: long if ladders, the bot menu, five functions that still pass values through numbered slots as the QuakeC interpreter did, arrays](../../scratch/slimming/orders/2_7-game-by-hand.md) | 1,980 to 2,230 | hand |  |

`ARCHITECTURE_GUARDS.md:285` (22 December) says that rewriting the imported mods' code isn't worth it. That was about work by hand; a script that proves each function changes the sum. If you agree, step 0.4 corrects that line.

### Wave 3 · Tests that read like scripts

One small kit first, with four words: wait so many frames, wait until, do within, wait so many seconds. Then file by file, smallest first. No check may be lost. To make sure, each test runs once in its old and once in its new form, with a mistake put in on purpose that both must catch. This is slow, careful work: in the trials, all three converted files had a mistake that compiled cleanly, and one of those would not have shown in the printed lines. So 3.1 comes first and alone, and the rest only when its 37 files have run for a while. Together 31,600 to 46,800 lines.

| | Step | Lines fewer | How | Q |
| --- | --- | ---: | --- | :-: |
| 3.1 | [One kit for tests that wait, and the first 37 test files on it](../../scratch/slimming/orders/3_1-test-kit.md) | 1,700 to 2,600 | hand, 3 new files, then a file a commit | A |
| 3.2 | [Tests inside production files: into parts of their own, then onto the kit](../../scratch/slimming/orders/3_2-tests-out.md) | 7,650 to 12,800 | script for the cut, hand for the rest, 116 files | A |
| 3.3 | [41 more tests that count their steps by hand](../../scratch/slimming/orders/3_3-tests-missed.md) | 1,550 to 2,400 | hand | A |
| 3.4 | [236 tests in the game code that count their steps by hand](../../scratch/slimming/orders/3_4-game-tests.md) | 10,900 to 14,900 | hand, 129 files, each checked by a script | A |
| 3.5 | [Tests that still pass values through numbered slots, and tests three times as long as their QuakeC](../../scratch/slimming/orders/3_5-long-tests.md) | 5,500 to 7,400 | hand, about 80 functions | A |
| 3.6 | [Numbered tests called, and put in the menus, from the one list that names them](../../scratch/slimming/orders/3_6-test-registry.md) | 1,130 to 1,680 | script, 32 files | B |
| 3.7 | [The network test's scenarios named once](../../scratch/slimming/orders/3_7-network-test.md) | 850 to 930 | script and hand, 2 files |  |
| 3.8 | [64 shell tests and their private Python checkers as one file each](../../scratch/slimming/orders/3_8-shell-tests.md) | 2,500 to 4,150 | hand | F |
| 3.9 | [Two rules that keep new tests in the short form](../../scratch/slimming/orders/3_9-test-rules.md) | costs 30 to 140 | hand, 2 files |  |

### Wave 4 · One of each in the VR module and the engine

Each step can land on its own, with these exceptions: 4.2 directly after 4.1, 4.8 after wave 2, 4.11 after 1.12, 4.14 after 1.2.0, 4.17 together with 4.12. Steps 4.1, 4.6, 4.7 and 4.12, and 1.11 above, change 215 to 821 files each. Like wave 2 they need a moment when the open branches are merged. Together 34,100 to 45,300 lines.

| | Step | Lines fewer | How | Q |
| --- | --- | ---: | --- | :-: |
| 4.1 | [One way to print a vector](../../scratch/slimming/orders/4_1-print-vectors.md) | 2,830 to 3,600 | script, 369 files, about 60 places by hand |  |
| 4.2 | [Search loops and vector copies in the words the project already has](../../scratch/slimming/orders/4_2-known-words.md) | 2,300 to 2,980 | script, about 250 files, 120 places by hand |  |
| 4.3 | [One reader and one writer for models made in memory](../../scratch/slimming/orders/4_3-model-kit.md) | 1,470 to 1,660 | hand, from the prototypes, about 22 files |  |
| 4.4 | [Repeats in the physics and gore files](../../scratch/slimming/orders/4_4-physics-kits.md) | 2,020 to 3,050 | hand, a file a commit |  |
| 4.5 | [One reader for a map's keys](../../scratch/slimming/orders/4_5-map-keys.md) | 410 to 560 | hand, 18 to 27 files |  |
| 4.6 | [Plain typed calls between the engine and the game (a network game then needs the new build on both sides)](../../scratch/slimming/orders/4_6-typed-calls.md) | 2,090 to 2,600 | hand helped by scripts, about 215 files |  |
| 4.7 | [Console commands register themselves beside their code](../../scratch/slimming/orders/4_7-commands-register.md) | 1,850 to 1,990 | script, 821 files |  |
| 4.8 | [The armed humanoids' pose once instead of twice](../../scratch/slimming/orders/4_8-one-armed-pose.md) | 1,500 to 1,850 | hand, 4 files and 1 test | J |
| 4.9 | [Each call from the server's code to the player's view declared once instead of four times](../../scratch/slimming/orders/4_9-view-hooks.md) | 1,230 to 1,300 | script, 5 files |  |
| 4.10 | [Menu pages and studio windows from one list and one kit; pose rows that name their pose](../../scratch/slimming/orders/4_10-menu-lists.md) | 1,480 to 1,860 | prototypes and hand |  |
| 4.11 | [A setting written once; the last 48 options of Quake's own menu as ordinary rows](../../scratch/slimming/orders/4_11-settings-once.md) | 4,350 to 5,200 | script and hand | I |
| 4.12 | [Ironwail's files: comment frames and the marks at our changes](../../scratch/slimming/orders/4_12-upstream-frames.md) | 6,250 to 10,400 | script, 365 files, about 90 places by hand | C |
| 4.13 | [Shared modules for the map and gun makers; the source checks as one table](../../scratch/slimming/orders/4_13-makers-and-checks.md) | 1,870 to 2,640 | hand, from the prototypes |  |
| 4.14 | [After 1.2.0 is out: the rest of the code that reads settings and saves from before 1.2](../../scratch/slimming/orders/4_14-old-settings.md) | 2,140 to 2,940 | hand, about 25 files |  |
| 4.15 | [The painters of blood and burn marks replaced by two picture files](../../scratch/slimming/orders/4_15-marks-as-pictures.md) | 690 to 930 | hand, about 8 files | F |
| 4.16 | [One network driver for Windows, Linux and Quest](../../scratch/slimming/orders/4_16-network-driver.md) | 1,110 to 1,220 | hand, 11 files, 4 removed | E |
| 4.17 | [One map loader for the three map formats](../../scratch/slimming/orders/4_17-map-loader.md) | 490 to 530 | hand for gl_model.c, script for the names | C |

### Wave 5 · By hand, whenever a file is open anyway

No number is promised here. Two agents each rewrote 14 random stretches of the VR module by hand, 8,400 lines in all, without meaning to change what they do. The stretches came out 27 % and 20 % shorter in lines (one stretch of nine near-equal menu pages left out), 14 to 23 % shorter in text. Over the whole module that would be very roughly 120,000 to 165,000 lines beyond everything above. But no script finds it, every stretch needs its callers read, and both agents made small slips that the compiler didn't notice. So: whoever changes a file for another reason also shortens the functions they had to understand, with that feature's test. Text, buffers and matrix code give most (25 to 43 %), algorithms least (10 to 15 %).

Ready ideas for that, none large alone: blocks that differ only in a name (400 to 640 lines), text buffers filled once (400 to 700), a box type for points (240 to 350), small helpers written again by hand (230 to 330), one writer for WAV headers (100; also in the audio review), the compiler's vector types instead of two hand-written layers (540 to 860), shared code of the three mirror editors (180 to 300).

### Wave 6 · Only for the number

Not counted anywhere above. Question K says which of these I would still do.

| | Step | Lines fewer | How | Q |
| --- | --- | ---: | --- | :-: |
| 6.1 | [Map sources that their generator writes byte for byte](../../scratch/slimming/orders/6_1-maps-made.md) | 109,000 to 319,000 | script; 14 maps now, the other 11 later | K |
| 6.2 | [Vulkan probes to a git tag](../../scratch/slimming/orders/6_2-vulkan-probes.md) | 23,400 | script, 63 files | K |
| 6.3 | [The body models' triangles stored once](../../scratch/slimming/orders/6_3-body-triangles.md) | 36,900 | script and hand, about 20 files | K |
| 6.4 | [TrenchBroom's entity list made by the installer script](../../scratch/slimming/orders/6_4-fgd-made.md) | 6,050 to 6,100 | hand, about 6 files | K |
| 6.5 | [The opening line of every game function, done by the engine before the call](../../scratch/slimming/orders/6_5-openings.md) | 13,300 | the game campaign's scripts (`--openings last`) | K |

## 5 · Your call

The letters are the "Q" in the tables. Lines are what waits for the answer.

| | Question | Lines | I recommend |
| --- | --- | ---: | --- |
| **A** | **May tests be written as C++20 coroutines**, with one kit of about 570 lines? A test can then wait in the middle of a function. No other code in the project uses them. They need the standard header `<coroutine>`, because Zancle has nothing like it; `CODE_STYLE.md` allows that with a remark. | 27,300 to 40,100 | Yes to the kit and its first 37 files (3.1). Decide on the rest (3.2 to 3.5) when those have run for a while. The danger is a rewritten test that still passes but checks less. |
| **B** | **May the build write the includes and declarations of a game file**, as it already does for the globals? And the calls of numbered tests, from the list that names them? `CODE_STYLE.md` forbids umbrella headers, so this is an exception for `Quake/game`. | 27,800 to 28,300 | Yes. A signature then stands once. The price: a file no longer shows which areas it uses, and functions that exist today must keep their order in the file, because their numbers come from it. New ones go at the end. |
| **C** | **Is the small difference to Ironwail given up?** Its comment frames and the marks at our changes go, its dead files go, its three map loaders become one, and upstream fixes are taken one at a time. In October the dead files were kept for a small difference, and since 1 December a check asks for a mark at every change of ours. There has been no merge since the fork on 11 August. | 26,000 to 31,200 | Yes. For the comments a trial merge had ten conflicts before and ten after. The deleted files and the map loader would need hand work in a later merge. |
| **D** | **May the `// file.qc:N` line above each converted function go (13,500 lines), and the quoted QuakeC that only repeats the code (3,600)?** They stayed on 28 December because two tools read them, `fgdgen.py` and `tests_for.py`; both learn another way first. | 17,100 | Yes. The files those numbers point into are gone. The way back to the old QuakeC is then git only. |
| **E** | **May Windows, Linux and Quest share one network driver?** Today there are two, and two fixes never reached the Linux and Quest one. Linux and Quest would no longer complete a partly typed address. | 1,110 to 1,220 | Yes, after 1.2.0, and only when a Quest has joined a PC, a PC has joined a Quest and a Linux server has been tried by hand. |
| **F** | **The short list below**, one yes or no each. | 26,400 to 29,100 | Yes to all but one |
| **G** | **May Copper's and Arcane Dimensions' own versions of monsters, items and weapons go**, where ours always spawn instead? Copper's (6,890 lines) are on your page as `copper-maps-first`; answer that one there. It replaces `copper-own-versions`. That code did not run once in the 33 maps the audio session played, but ours lack things that some Copper maps ask for, so the page asks whether those maps should be mended first. Only Arcane Dimensions' 41 classes are new here, 1,310 lines. | 8,200 | Copper: mend the maps first, then yes. Arcane Dimensions: yes, once some of its maps have been played with an alarm in that code. Copper's Shub-Niggurath and chaos mode's code stay. What is lost: typing a `cu_` or `ad_` name into the toolgun. An old save may load with an entity that does nothing. |
| **H** | **May animation frames stand as runs** ("frames 1 to 12, then stop") instead of one row each, and ten near-equal bites as one? | 8,100 | Yes. All 11,556 rows were compared, none differs. The price: an exception inside a run is named by its place ("the 3rd and the 7th frame"), so whoever changes a run has to count. |
| **I** | **May a player setting become one record** (default, range, label, help) instead of two, and may the last 48 options of Quake's own menu look like all other pages? | 4,350 to 5,200 | Yes. The price: changing a help text may rebuild 35 files instead of 9. |
| **J** | **May the armed humanoids' pose exist once?** And, apart from that: should an elite's strike be 1.35 times quicker, as its setting says? Today half of that takes effect (section 9). On 12 December you asked that the difficulty change the wind-up, the pause and the recovery, "not the strike velocity". | 1,500 to 1,850 | One pose: yes, after one measurement on the Quest. The engine's copy was made for speed, and nobody has compared it with today's game code. If the game's is slower, the engine's becomes the only one (1,400 to 1,500 lines). The strike: keep its speed, as you asked, and give the elite its recovery back. |
| **K** | **Wave 6, one by one.** | 188,000 to 399,000 | Only the 14 maps (109,000 lines) and TrenchBroom's list (6,000): a script writes both anyway, so today a change is made in the script and committed again as text. No to the Vulkan probes and the body triangles, which serve the count alone. **No to the opening lines** (6.5): it saves one near-identical line a function, and an error report from a Linux or Quest player would name only the first game function and show the rest as addresses. |

**The short list (F)**

| May this go? | Lines | |
| --- | ---: | --- |
| Another 3,048 lines of the mods' code that nothing calls (2.4). You said yes to the first 14,150 today; these names were not on that list | 3,048 | yes, after a look at the list |
| The two recordings in `quakevr/poserec` out of the repository (1.15). A copy stays on this PC, outside git | 6,275 | yes |
| Trace prints that no script, menu, test or note reads | 700 to 980 | yes |
| The animation recorder. It was meant for flat-screen melee; nothing has been recorded with it in eight weeks | 2,700 to 2,800 | yes, if that plan is given up |
| 357 test scenes whose checklist line is gone, and the `retired` folder, keeping one scene for each map that nothing else loads. Runs through such scenes have found three real faults so far, one of them a crash | 3,400 to 3,800 | yes; the kept ones still load every map |
| The old rig base behind `vr_agpose_rigbase`, off since 4 December. It stayed when other settings were retired on 5 December, waiting for you to look at it in the Rig Studio | 520 | yes |
| Four measuring commands without a verdict | 310 | yes |
| The old sides of `vr_body_gait` and `vr_hitmodel_skin_keep`. Three sliders on the Body page that do nothing go with them | 95 | yes |
| Six scripts that build guns from numbers: their models would be edited in Blender like all others. Four more (1,870 lines) only when one of their guns is changed next | 3,800 | yes |
| `reloads.txt` and `loadouts.txt` only once somebody saves a change. Your reload edits become the shipped defaults through this file today; the kit's script changes in the same step | 1,560 | yes |
| Setup: Install and Update as one body (after 1.2.0), the `--extras` window, the reduce-motion switch that does nothing, the hand-written `-DryRun` text, `PUBLISH.txt`, the Gradle files that never built anything | 740 | yes |
| 64 shell tests and their private Python checkers as one file each | 2,500 to 4,150 | yes |
| The painters of blood and burn marks, replaced by two pictures. Since 21 December a painter has drawn the blood instead of a picture; this goes back, and marks could no longer be tuned by numbers | 690 to 930 | yes, once the gore's look is settled |
| New comments with a date or a request refused by a check (0.3, second half) | 0 | yes |
| The Linux packages as release builds, like Windows and Quest (0.6) | 0 | you said yes: done in wave 0 |
| GLM cut to the headers we use | 31,454, not counted | no: every update would need the cut again |

## 6 · What other sessions are already doing

You answered questions of three other reviews today, and those sessions are carrying the answers out. Their work is **not counted in this plan**, and I ask nothing twice.

| What | Lines | Where |
| --- | ---: | --- |
| Unreachable code of the mods | 14,150 | done, on `next` |
| OpenGL comparison tools, settled renderer switches, unused functions, Makefiles | 14,150 | done, on `next` since `873ec6e925` |
| Sound: 11 kHz, choke, voice leftovers, four rows of the sound page | 870 | done, on `next` since `fbd38b3ee7` |
| Ragdoll sliders, old physics test commands, rope switches, `poses_from`, the old side of `vr_raggoals` | about 2,600 | the Box3D session: done, on `next` since `1b9bb29369` |
| Settings older than 1.1.0 | about 2,000 | on hold. You said "keep it until 1.2 is out" on 26 December and "Cut at 1.1.0" today; that session will ask you when |

The physics review names some 3,700 to 4,200 more lines that belong with its own fixes.

**What waits for what.** `agent/vkclean`, `agent/audiocuts` and `agent/physclean`, which many steps waited for, have landed. Only 1.5 still waits, for `agent/holsterstrap`. Wave 2 waits for every branch that touches `Quake/game`: of the branches named here, that one too.

## 7 · Looked at, and not worth doing

- **Merging the mods with each other.** 500 to 900 lines; they differ on purpose.
- **One state machine for all guns, or flat-screen and VR code merged.** They share 257 of 53,714 lines.
- **One kit for all effects, one widget kit, one big Python library.** Each costs more than it folds.
- **Menu pages that name groups instead of rows.** 1,250 to 1,300 lines, but a page would then have to be read in two files.
- **Merging small files, removing getters.** Moves text around.
- **Libraries as submodules, downloads or prebuilt.** A fresh checkout must build.
- **Forcing Zancle's headers into every file.** 5,600 lines, but against "include what you use", your rule.
- **The closed round notes out of git.** 167,000 lines, but 2,589 places point into them. An `.ignore` gives the same quiet.
- **Trimming comments by script.** In a sample, 10 of 24 cuts would have lost a reason.
- **Macros that hide an `if`, lists that hide call arguments.** They only hide lines.
- **Tracy out of the tree.** 28,000 lines, but profiling is used every week.
- **Changing the formatter.** One argument a line and braces on their own line cost about 340,000 lines. Packing call arguments alone would save 62,600. That is taste, not simplicity, so I only name the price.

## 8 · Keeping it small

1. **One check on new files** (0.3): a data file over 2,000 lines or any file over 20,000 needs a listed reason. It would have stopped 743,000 of today's lines. The list starts with 36 rows and ends with about 25 if you follow what I recommend.
2. **Net lines by part of the project in the landing log**, one line for each landing. Growth is then seen the same day.
3. **One sentence in the workers' brief:** *a finished feature takes its old side, its one-time tools and its trace prints with it.*
4. **Two rules for tests** (3.9), once the short form exists: no step counters in globals, no private check functions.
5. **A comment says why, never when or for whom.** Checked on added lines only, so nobody trips over old ones.

Points 2 and 3 belong in `C:/OHWorkspace/qvr-kit`, not in the repository. I have not touched either.

## 9 · Faults found on the way

All by reading, except where a script could count or a line says otherwise. Only the first one below was seen in the game. A second agent looked these up again on today's `next`. The full list, about 150 with some named twice, is in [scratch/slimming/faults.md](../../scratch/slimming/faults.md). The three that belong before the release stand [near the top](#before-120-three-things-to-settle).

**Players can notice.** Except for the three sliders and the pose, no step mends these. Say which ones you want mended before 1.2.0.

- **Dwell's secret level `d1m9` can't be finished,** as far as the audio session could tell by playing it. Four doors have to kill Shub-Niggurath there, and her death opens the way to the only exit. Ours doesn't react to them; Copper's does. In 17 of 35 Copper and Dwell maps, keys, monsters or items should also set off more than they do. Both are in `copper-maps-first` on your questions page.
- **Setup:** pressing Skip while it prepares the game also cancels everything after that: Arcane Dimensions, Dwell, Quoth, DLSS and the reliefs. Cancel during one mod's download ends the later ones the same way. "Nothing was changed" can appear after files were installed. (`MainViewModel.cs:775` takes the cancel token once for the whole run.)
- **Arcane Dimensions' sky fog triggers never work.** The function that sets them up was only called from dead code, and went with it today. The old text is in `7b74fd3ee5`. `ad_tears` has five of these triggers, and its opening camera ride never plays.
- **An elite's quicker strike takes half effect:** it swings at the ordinary pace but has no recovery, and its parry window shuts up to 0.05 s before the blow (measured in round 28; question J).
- **Another player's worn gear is drawn at model size,** whatever its scale setting (`vr_mpavatar.cpp:1545`).
- **A co-op player can get stuck in Copper's teleport limbo:** nothing calls `cu_teleport_limbo_think` (`cu_t_tele.cpp:129`).
- **Copper's player count is always 0.** Lifts don't wait for the others in co-op, and a count "per player" becomes 0, for monster spawners in single player too. No campaign on this PC uses such a count; it matters for custom Copper maps. In those a `target_changelevel` may also never leave the end screen (`cu_t_level.cpp:223`).
- **Dwell's texts at the end of an episode don't get their page.** At most they flash as you touch the exit. The exit trigger is ours, so the mending belongs in our `client.cpp`.
- **The LAN page on Windows shows "INADDR_ANY" as your address** until you first host or search (`net_wins.c`, `menu.c:5927`).
- **Rogue's capture-the-flag messages show broken characters** in 38 lines.
- **Settings that do nothing:** Float Depth, and Step Rate, Running Cadence and Stride on the Body page. Tank Out on the Enforcers page of Worn Backpacks ends short of its own default, so a touch loses it.
- **A monster killed while knocked down gets an extra contact at the shoulder** on rigs made by hand (`vr_box3d_ragdoll.cpp:3575`). Whether it shows is not known.

**Tests and tools**

- **Tests that can't fail or say nothing:** `vr_openpass_test` has not been registered since 26 December, `vr_geomodphys_test` ends silently without a player, and two source checks look for shader text that has moved. About two dozen shell tests end with exit status 0 even when a check failed; their FAIL lines still show, and the suite runner reads those.
- **Tests that change your saved settings:** `vr_knockdown`, `vr_embed` and five of the Rig Studio's.
- **`tests_for.py` doesn't know about 1,330 functions,** so it can pick too few tests for a change.
- **`pose_defaults.py:63` knows six kinds of humanoid, the game seven.** A certain ogre pose stops the whole promotion.

## 10 · What this rests on

**How it was done.** Agents did the reading, in four rounds. Nine each took one part of the project. Nine others tried to refute what they found, with counting scripts of their own and random samples. Eight more applied the two halves of the game campaign as a whole, looked for what everybody had missed, and rewrote the 28 random stretches. Six then attacked the draft of this plan: they recounted its sums, looked its faults up, carried out eleven of its orders on copies and compared it with your earlier decisions. I read their reports, settled where they disagreed, and took off the lines that two steps would both have claimed. Both campaign scripts ran again after the last corrections.

**What is solid:** the counts; that the converted game files pass the compiler's syntax check, each half with its own headers; that the changed functions behave the same on random values.

**What isn't shown:** nothing was linked, built or run, on any platform. No speed was measured. Linux and Quest compilers were not used.

**Which figures are softer.** Only one agent counted 1.10, 4.7, 4.9, 6.3, 6.4 and parts of 1.3 and 1.14; two of those (4.7 and 4.9) were tried again. Savings of hand work are rates from a few conversions, applied to the rest; wave 3 rests on about 20 converted tests. What the other sessions take out is their own count or their branch's.

**Overlaps.** Where two steps want the same lines, the lines are counted once. The work orders say where.

**Slips you should know of**

- One of my scripts read compiled `.obj` files, which your settings exclude from reading. I stopped using it.
- An agent started `zancle_vendor.py --help` in your checkout. That script takes any word as a path; it copied 0 files.
- Drive C: ran full while the first round worked. Part of that was ours.
- Two test files named `.ignore` lay in the shared copy for 40 seconds while others searched it. I found no effect.

**Left on this machine.** `scratch/slimming/` (about 45 MB, ignored by git) holds the work orders and the scripts, lists and prototypes they name; start with its README. My temporary folder (about 3 GB: two text copies of the repository and the converted trees; that README names it) can go. I am not allowed to delete folders, so I leave that to you.
