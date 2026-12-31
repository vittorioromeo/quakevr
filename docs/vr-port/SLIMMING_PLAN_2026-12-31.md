# Slimming plan: why the project has four million lines, and how to make it smaller

31 December 2026 · Quake VR UNLEASHED · branch `next` · counted at `e4bce65fe4`

[In short](#in-short) · [Where the lines are](#1--where-the-lines-are) · [Why](#2--why-there-are-so-many) · [What the plan gives](#3--what-the-plan-gives) · [The work](#4--the-work-in-waves) · [Your call](#5--your-call) · [Other sessions](#6--what-other-sessions-are-already-doing) · [Not worth it](#7--looked-at-and-not-worth-doing) · [Keeping it small](#8--keeping-it-small) · [Faults found](#9--faults-found-on-the-way) · [What this rests on](#10--what-this-rests-on)

## In short

**The repository holds 3,988,482 lines of text.** A quarter is libraries by other people, another quarter is data, documents and scripts. The game itself, with its tests, is a little over two million.

**There is no single cause and no large pile of copied code.** The project grew fast, and little was taken away. Since September 656 commits were clean-ups and took out 134,000 lines; the 11,575 others added 2.03 million. (A few very large mechanical commits are left out of both.) The largest needless parts are libraries copied whole, game code that still has the shape of the machine that converted it from QuakeC, tests written as numbered steps, and finished tools that stayed.

**The plan takes out 607,000 to 652,000 lines** and leaves what players have, the checks and the speed as they are. The few things that would go for good stand in section 5, each with its own question. The repository would then hold 3.34 to 3.38 million lines. Of what goes:

- **454,000 to 475,000 lines need no decision from you.**
- **153,000 to 177,000 lines wait for one of the answers in [section 5](#5--your-call).** I recommend yes to nearly all of them.
- A further 177,000 to 387,000 lines would only make the number smaller, not the code simpler. I list them apart and leave them out of every total.

**Two limits.** First, 57 to 61 % of what goes is libraries and data that nobody reads, so the count falls faster than the effort of working here. What changes daily work is waves 2 to 4: 194,000 to 228,000 fewer lines in the game, the VR module and the tests. Second, no script can shorten the VR module's own logic. 28 random stretches, rewritten by hand, came out a fifth to a quarter shorter, but only after reading every caller. That pays when a file is open anyway, not as a sweep.

**It comes back unless something stops it.** In December the VR module grew by 15,000 to 18,000 lines a day. The rule against regrowth ([section 8](#8--keeping-it-small)) matters as much as the cutting.

**What I would do first:** wave 0, before 1.2.0. It changes nothing in the running game, and one of its steps closes a leak: **the packages contain two recordings of your body movement with your height and arm lengths.** Every beta tag since beta 9 contains them.

Nothing was built, run or changed for this plan. Every step was counted on a copy and checked by a second reader; [section 10](#10--what-this-rests-on) says how, and what that can't show.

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
| Everything else | 118 | 191 | 337 | 475 | 572 | 671 |

## 2 · Why there are so many

1. **Speed without taking away.** Finished switches kept their old side, one-time tools stayed after their one time, and an investigation's prints stayed after its answer. No rule asked for the opposite.
2. **The conversion from QuakeC.** 408,000 lines of QuakeC became 1.52 million lines of C++. Your sweeps in December brought that to 608,000. What is left still has the converter's shape: a temporary for every step, an `if` and an `else` for a value that has a default. Our own functions are 54 % longer than the QuakeC they came from.
3. **Libraries copied whole.** 141,000 lines are the numbers of one neural network, the voice filter's. Another 105,000 are headers and sources that no build reads.
4. **Generated and recorded data in git as text.** 26 map sources, eight body models, a 67,000-line manifest.
5. **Tests as hand-numbered steps.** Tests are about 490,000 lines, one in five of our own. Most wait by hand: a step number in a global, a frame counter, a chain of `if (step == 7)`. A quarter of them stand inside production files; in 116 files they are a third of what you scroll through.
6. **The layout.** 266,000 lines of the VR module hold nothing but a brace, 23 % of it. One formatter run on 1 December added 59,000 lines. That is your style and the plan doesn't touch it, but it means a smaller count is not always simpler code.
7. **Things written several times by design.** A setting stands in three places, a console command in four, every game function has a declaration beside its definition, and the armed humanoids' pose exists twice and has drifted apart.
8. **History in comments.** Dates, who asked, which round. The commit already says it.

**What is not a reason:** copy and paste. Only 3 % of the code stands in repeated stretches of any length worth folding. There is no second renderer left and no large hidden pile of functions that nothing calls. Most of the lines are real features: 746 separate groups of files, of which the largest, the menus, is 6 %.

## 3 · What the plan gives

| Kind of step | Lines fewer | What it means |
| --- | ---: | --- |
| Simplifies code | 132,000 to 161,000 | Less to read for the same behaviour |
| Deletes finished or unreached things | 225,000 to 240,000 | Nobody lands in it by mistake any more |
| Written by the build instead of by hand | 27,500 to 28,000 | One place to edit instead of two |
| Packed as binary | 208,000 | The count falls and searches get quieter; nothing gets simpler |
| Layout only | 14,400 to 14,500 | One table with one row a line |
| Makes mistakes rarer | costs 200 to 360 | Costs a few lines |
| **Together** | **607,000 to 652,000 lines** | |

By part of the project:

| Part | Today | After | |
| --- | ---: | ---: | ---: |
| Libraries | 981,000 | 714,000 to 715,000 | −27 % |
| Data kept as text | 518,000 | 410,000 to 416,000 | −20 % |
| VR module without tests | 935,000 | 881,000 to 890,000 | −5 % |
| Tests, in their own files and inside the VR module's | 494,000 | 427,000 to 443,000 | −12 % |
| Tools, scripts, Setup, build | 282,000 | 257,000 to 260,000 | −8 % |
| Mods' and id's game code | 220,000 | 157,000 to 160,000 | −28 % |
| Our own game code | 186,000 | 135,000 to 138,000 | −27 % |
| Ironwail, Vulkan renderer, shaders | 146,000 | 129,000 to 134,000 | −10 % |
| Documents | 225,000 | 225,000 |  |

**What makes the code easier to read, whatever the count:**

- **Quieter searches** (0.1). Four small `.ignore` files take a third of all lines, 1.35 million, out of every search: libraries, map sources, closed round notes.
- **Tests out of the production files** (3.2). A third less to scroll past in 116 files.
- **Tests that read from top to bottom** (3.1 to 3.4). "Fire, wait until it lands, check" instead of twelve numbered steps.
- **One pose for the armed humanoids** (4.8). Today every change has to be made twice; 35 of 67 pairs of functions no longer agree.
- **Plain typed calls** between engine and game (4.6), so that a search for a function finds its callers.
- **One place for a setting, a command, a hook, a test** (4.11, 4.7, 4.9, 3.6).
- **The converter's shapes gone** (2.1), so that a game function shows what it does.

## 4 · The work, in waves

Every step has a **work order** in [scratch/slimming/orders/](../../scratch/slimming/orders/): what to do, what the first attempt got wrong, who else reads the thing, and how to prove that nothing changed. "Q" names the question in section 5 that a step waits for.

### Wave 0 · Before 1.2.0: nothing in the running game changes

| | Step | Lines fewer | How | Q |
| --- | --- | ---: | --- | :-: |
| 0.1 | [Hide libraries, maps and the closed round notes from searches](../../scratch/slimming/orders/0_1-ignore-files.md) | none | hand, 3 small files |  |
| 0.2 | [One list of game files that don't ship, instead of three](../../scratch/slimming/orders/0_2-not-shipped-list.md) | costs 40 to 50 | hand, 1 new file, about 6 edited |  |
| 0.3 | [A check that keeps large, generated and stray files out, and dates and requests out of new comments](../../scratch/slimming/orders/0_3-growth-check.md) | costs 110 to 150 | hand, 1 check and 1 list |  |
| 0.4 | [Correct what agents read as rules; closed papers to the archive](../../scratch/slimming/orders/0_4-guides-true.md) | costs 20 | script for the moves, hand for the texts |  |

### Wave 1 · Take out what nothing uses

Mostly scripts and deletions, in any order. Together 413,000 to 424,000 lines.

| | Step | Lines fewer | How | Q |
| --- | --- | ---: | --- | :-: |
| 1.1 | [The voice filter's weights as one binary file](../../scratch/slimming/orders/1_1-voice-weights.md) | 141,000 | script for the file, about 8 files by hand |  |
| 1.2 | [Library files that no build reads](../../scratch/slimming/orders/1_2-library-files-unread.md) | 105,000 | script, 135 files; about 15 by hand |  |
| 1.3 | [Library code that is built and never called: parts of curl, opus, Doom and the music codecs](../../scratch/slimming/orders/1_3-library-code-uncalled.md) | 19,700 to 20,600 | script, 41 to 48 files; 3 READMEs and 2 CMake lines by hand |  |
| 1.4 | [The relief generator's 67,000-line manifest packed](../../scratch/slimming/orders/1_4-relief-manifest.md) | 67,300 to 67,400 | script and hand, about 7 files |  |
| 1.5 | [Model generators whose models now live in Blender](../../scratch/slimming/orders/1_5-model-generators.md) | 9,000 to 9,700 | script for 18 files, about 14 by hand |  |
| 1.6 | [Finished one-time tools: QuakeC rewriters, include sweeps, converters](../../scratch/slimming/orders/1_6-one-time-tools.md) | 5,500 to 6,050 | script for about 30 deletions, 3 files by hand |  |
| 1.7 | [Test output, recordings and doubled rigs in the game's data; the Tunables rows of menu_paths.txt](../../scratch/slimming/orders/1_7-game-data-leftovers.md) | 13,400 to 17,400 | script and hand, about 32 files |  |
| 1.8 | [The interpreter's leftovers: loading foreign progs](../../scratch/slimming/orders/1_8-foreign-progs.md) | 1,050 to 1,400 | hand, from the prototype, 13 to 17 files |  |
| 1.9 | [Old sides of settled switches, uncalled functions and never-released save formats in the VR module](../../scratch/slimming/orders/1_9-own-dead-code.md) | 950 to 970 | hand, from the prototypes |  |
| 1.10 | [Setup and build scripts: one list of mods, one test table, dead helpers](../../scratch/slimming/orders/1_10-installer-build.md) | 1,420 | hand, from the prototype |  |
| 1.11 | [Includes that name nothing the file uses](../../scratch/slimming/orders/1_11-unused-includes.md) | 1,060 to 1,560 | the project's own script, about 580 files |  |
| 1.12 | [Menu rows on one line each, like settings already are](../../scratch/slimming/orders/1_12-menu-rows-layout.md) | 14,400 to 14,500 | script, 1 file |  |
| 1.13 | [What upstream Ironwail left dead: IPX, packed map texts, unused headers and functions](../../scratch/slimming/orders/1_13-upstream-dead.md) | 19,300 to 20,300 | script for the functions, about 40 files | C |
| 1.14 | [Small things that need a yes: trace prints, the animation recorder, scenes without a checklist line, the old rig base, six model makers, six Setup items](../../scratch/slimming/orders/1_14-small-yes-no.md) | 13,900 to 16,600 | hand and script | F |

### Wave 2 · The game code, in one campaign

Two scripts do steps 2.1 to 2.6. They are written, and I ran both on the newest `next` today. Each function they change is run in its old and its new form, in a small interpreter, on the same random values. The new form is only taken when both make the same calls and stores. All files are changed at once, so this needs a moment when no other branch touches `Quake/game`; the scripts can simply be run again on whatever `next` is by then. Together 127,000 to 134,000 lines.

| | Step | Lines fewer | How | Q |
| --- | --- | ---: | --- | :-: |
| 2.1 | [Converter shapes to plain C++: defaults, temporaries, if/else pairs, think pairs, tables, hands, prints](../../scratch/slimming/orders/2_1-game-sweeps.md) | 51,900 to 58,700 | two scripts, already written |  |
| 2.2 | [The `// file.qc:N` lines and quoted QuakeC that repeats the code](../../scratch/slimming/orders/2_2-quakec-comments.md) | 17,100 | the same scripts | D |
| 2.3 | [Animation frames as runs; ten bites and thirteen Honey starts once](../../scratch/slimming/orders/2_3-frame-runs.md) | 7,850 | the same scripts | H |
| 2.4 | [The two opening lines of every game function moved to the dispatcher](../../scratch/slimming/orders/2_4-openings.md) | 13,600 | the same scripts | E |
| 2.5 | [A game file's includes, declarations and builtin wrappers written by the build](../../scratch/slimming/orders/2_5-heads-by-build.md) | 26,400 | the same scripts, about 12 tools by hand | B |
| 2.6 | [Copper's and Arcane Dimensions' own versions of monsters, items and weapons that ours replace](../../scratch/slimming/orders/2_6-mods-own-versions.md) | 8,000 to 8,300 | script with a name list; 14 files go | G |
| 2.7 | [What the scripts leave: long if ladders, the bot menu, five functions still written over registers, arrays](../../scratch/slimming/orders/2_7-game-by-hand.md) | 1,980 to 2,230 | hand |  |

### Wave 3 · Tests that read like scripts

One small kit first, with four words: wait so many frames, wait until, do within, wait so many seconds. Then file by file, smallest first. No check is lost, and each test runs once in its old and once in its new form with a planted fault that both must catch. This is slow, careful work: in the trials, every one of three converted files had a mistake that compiled cleanly. Together 31,600 to 46,800 lines.

| | Step | Lines fewer | How | Q |
| --- | --- | ---: | --- | :-: |
| 3.1 | [One kit for tests that wait, and the first 37 test files on it](../../scratch/slimming/orders/3_1-test-kit.md) | 1,700 to 2,600 | hand, 3 new files, then a file a commit | A |
| 3.2 | [Tests inside production files: into parts of their own, then onto the kit](../../scratch/slimming/orders/3_2-tests-out.md) | 7,650 to 12,800 | script for the cut, hand for the rest, 116 files | A |
| 3.3 | [41 more step machines](../../scratch/slimming/orders/3_3-tests-missed.md) | 1,550 to 2,400 | hand | A |
| 3.4 | [236 step machines in the game's tests](../../scratch/slimming/orders/3_4-game-tests.md) | 10,900 to 14,900 | hand, 129 files, each checked by a script | A |
| 3.5 | [Tests still written over registers, and tests three times as long as their QuakeC](../../scratch/slimming/orders/3_5-long-tests.md) | 5,500 to 7,400 | hand, about 80 functions | A |
| 3.6 | [Numbered tests called, and put in the menus, from the one list that names them](../../scratch/slimming/orders/3_6-test-registry.md) | 1,130 to 1,680 | script, 32 files | B |
| 3.7 | [The network test's scenarios named once](../../scratch/slimming/orders/3_7-network-test.md) | 850 to 930 | script and hand, 2 files |  |
| 3.8 | [64 shell tests and their private Python checkers as one file each](../../scratch/slimming/orders/3_8-shell-tests.md) | 2,500 to 4,150 | hand | F |
| 3.9 | [Two rules that keep new tests in the short form](../../scratch/slimming/orders/3_9-test-rules.md) | costs 30 to 140 | hand, 2 files |  |

### Wave 4 · One of each in the VR module and the engine

Independent steps; each can land alone. Together 35,300 to 47,600 lines.

| | Step | Lines fewer | How | Q |
| --- | --- | ---: | --- | :-: |
| 4.1 | [One way to print a vector](../../scratch/slimming/orders/4_1-print-vectors.md) | 2,830 to 4,850 | script, 369 files, about 60 places by hand |  |
| 4.2 | [Search loops and vector copies in the words the project already has](../../scratch/slimming/orders/4_2-known-words.md) | 2,300 to 2,980 | script |  |
| 4.3 | [One reader and one writer for models made in memory](../../scratch/slimming/orders/4_3-model-kit.md) | 1,470 to 1,660 | hand, from the prototypes, about 22 files |  |
| 4.4 | [Repeats in the physics and gore files](../../scratch/slimming/orders/4_4-physics-kits.md) | 2,020 to 3,200 | hand, a file a commit |  |
| 4.5 | [One reader for a map's keys](../../scratch/slimming/orders/4_5-map-keys.md) | 410 to 560 | hand, 18 to 27 files |  |
| 4.6 | [Plain typed calls between the engine and the game](../../scratch/slimming/orders/4_6-typed-calls.md) | 2,090 to 2,600 | hand helped by scripts, about 215 files |  |
| 4.7 | [Console commands register themselves beside their code](../../scratch/slimming/orders/4_7-commands-register.md) | 1,850 to 1,990 | script, 821 files |  |
| 4.8 | [The armed humanoids' pose once instead of twice](../../scratch/slimming/orders/4_8-one-armed-pose.md) | 1,500 to 1,850 | hand, 4 files and 1 test | J |
| 4.9 | [Each hook from server to client view written once instead of four times](../../scratch/slimming/orders/4_9-view-hooks.md) | 1,230 to 1,300 | script, 3 files |  |
| 4.10 | [Menu pages and studio windows from one list and one kit; pose rows that name their pose](../../scratch/slimming/orders/4_10-menu-lists.md) | 1,480 to 1,860 | prototypes and hand |  |
| 4.11 | [A setting written once; the last 48 options of Quake's own menu as ordinary rows; pages from groups](../../scratch/slimming/orders/4_11-settings-once.md) | 5,600 to 6,500 | script and hand | I |
| 4.12 | [Ironwail's files: comment frames and marks; one network driver; one map loader for three formats](../../scratch/slimming/orders/4_12-upstream-frames.md) | 7,850 to 12,100 | script, 365 files, about 90 places by hand; the driver by hand | C |
| 4.13 | [Shared modules for the map and gun makers; the source checks as one table](../../scratch/slimming/orders/4_13-makers-and-checks.md) | 1,490 to 2,250 | hand, from the prototypes |  |
| 4.14 | [The rest of the code that reads settings and saves from before 1.2](../../scratch/slimming/orders/4_14-old-settings.md) | 2,480 to 2,940 | hand, about 25 files |  |
| 4.15 | [The painters of blood and burn marks replaced by two picture files](../../scratch/slimming/orders/4_15-marks-as-pictures.md) | 690 to 930 | hand, about 8 files | F |

### Wave 5 · By hand, whenever a file is open anyway

No number is promised here. Two agents each rewrote 14 random stretches of the VR module by hand, 8,400 lines in all, without meaning to change what they do. The stretches came out 27 % and 20 % shorter in lines, 14 to 23 % shorter in text. Over the whole module that would be very roughly 120,000 to 165,000 lines beyond everything above. But no script finds it, every stretch needs its callers read, and both agents made small slips that the compiler didn't notice. So: whoever changes a file for another reason also shortens the functions they had to understand, with that feature's test. Text, buffers and matrix code give most (25 to 43 %), algorithms least (10 to 15 %).

Ready ideas for that, none large alone: blocks that differ only in a name (400 to 640), text buffers filled once (400 to 700), a box type for points (240 to 350), small geometry helpers (330 to 430), one writer for WAV headers (100), the compiler's vector types instead of two hand-written layers (540 to 860), shared code of the three mirror editors (180 to 300).

### Wave 6 · Only for the number

Not counted anywhere above. Do them if the count itself matters to you, or if you want a smaller download.

| | Step | Lines fewer | How | Q |
| --- | --- | ---: | --- | :-: |
| 6.1 | [Map sources that their generator writes byte for byte](../../scratch/slimming/orders/6_1-maps-made.md) | 109,000 to 319,000 | script; 14 maps now, the other 11 later | K |
| 6.2 | [Vulkan probes to a git tag](../../scratch/slimming/orders/6_2-vulkan-probes.md) | 25,000 | script, 66 files | K |
| 6.3 | [The body models' triangles stored once](../../scratch/slimming/orders/6_3-body-triangles.md) | 36,900 | script and hand, about 20 files | K |
| 6.4 | [TrenchBroom's entity list made by the installer script](../../scratch/slimming/orders/6_4-fgd-made.md) | 6,050 to 6,100 | hand, about 6 files | K |

## 5 · Your call

The letters are the "Q" in the tables. Lines are what waits for the answer.

| | Question | Lines | I recommend |
| --- | --- | ---: | --- |
| **A** | **May tests be written as C++20 coroutines**, with one kit of about 570 lines? A test can then wait in the middle of a function. No other code in the project uses them. | 27,300 to 40,100 | Yes. A list of timed steps would save about half and read worse. |
| **B** | **May the build write the includes and declarations of a game file**, as it already does for the globals? And the calls of numbered tests, from the list that names them? `CODE_STYLE.md` forbids umbrella headers, so this is an exception for `Quake/game`. | 27,500 to 28,000 | Yes. A signature then stands once. The price: a file no longer shows which areas it uses. |
| **C** | **Is the small difference to Ironwail given up?** Its comment frames and our marks go, its dead files go, and upstream fixes are taken one at a time. In October you kept these for cleaner merges; there has been none since the fork on 11 August. | 27,100 to 32,400 | Yes. A trial merge had ten conflicts before and ten after. |
| **D** | **May the `// file.qc:N` line above each converted function go?** The way back to the old QuakeC is then git only. | 17,100 | Yes. The files those numbers point into are gone. |
| **E** | **May the two opening lines of every game function move into the dispatcher?** This reverses a decision of 28/29 December. | 13,600 | As a trial, last, and only if it measures no slower on PC and Quest. |
| **F** | **The short list below**, one yes or no each. | 17,100 to 21,700 | Yes to all but one |
| **G** | **May Copper's and Arcane Dimensions' own versions of monsters, items and weapons go**, where ours always spawn instead? Copper's are on your page as `copper-own-versions`, which says 6,300 lines; it is about 11,200 on today's code, less after wave 2. Arcane Dimensions' 41 classes are not on the page yet. | 8,000 to 8,300 | Yes to both. What is lost: typing a `cu_` or `ad_` name into the toolgun. |
| **H** | **May animation frames stand as runs** ("frames 1 to 12, then stop") instead of one row each, and ten near-equal bites as one? | 7,850 | Yes. The compiler checks that the same rows come out. |
| **I** | **May a player setting become one record** (default, range, label, help) instead of two, the last 48 options of Quake's own menu look like all other pages, and pages name groups instead of rows? | 5,600 to 6,500 | Yes. |
| **J** | **May the armed humanoids' pose exist once?** Players would see one change: an elite's strike would be 1.35 times quicker, as its setting says. Today half of that takes effect. | 1,500 to 1,850 | Yes, after one measurement on the Quest. |
| **K** | **Wave 6.** Generated map sources, the Vulkan probes, body triangles, TrenchBroom's list. | 177,000 to 387,000 | Only the 14 maps and the list. The rest serves the count alone. |

**The short list (F)**

| May this go? | Lines | |
| --- | ---: | --- |
| Trace prints that no script, menu, test or note reads | 700 to 980 | yes |
| The animation recorder. It was meant for flat-screen melee; nothing has been recorded with it in eight weeks | 2,700 to 2,800 | yes, if that plan is given up |
| 357 test scenes whose checklist line is gone, keeping one for each map that nothing else loads | 3,400 to 3,800 | yes |
| The old rig base behind `vr_agpose_rigbase`, off since 4 December. You kept it by name on 5 December | 520 | yes |
| Four measuring commands without a verdict | 310 | yes |
| The old sides of `vr_body_gait`, `vr_permdecal_table_ring` and `vr_hitmodel_skin_keep`. Three sliders on the Body page that do nothing go with them | 150 | yes |
| Six scripts that build guns from numbers: their models would be edited in Blender like all others | 3,800 to 5,700 | yes |
| `reloads.txt` and `loadouts.txt` only once somebody saves a change | 1,560 | yes |
| Setup: Install and Update as one body (after 1.2.0), the `--extras` window, the reduce-motion switch that does nothing, the hand-written `-DryRun` text, `PUBLISH.txt`, the Gradle files that never built anything | 740 | yes |
| 64 shell tests and their private Python checkers as one file each | 2,500 to 4,150 | yes |
| The painters of blood and burn marks, replaced by two pictures. Marks could then no longer be tuned by numbers | 690 to 930 | yes, once the gore's look is settled |
| New comments with a date or a request refused by a check | 0 | yes |
| The Linux packages as release builds, like Windows and Quest | 0 | yes |
| GLM cut to the headers we use | 31,454, not counted | no: every update would need the cut again |

## 6 · What other sessions are already doing

You answered fourteen questions of three other reviews today, and those sessions have branches open. Their work is **not counted in this plan**, and I ask nothing twice.

| What | Lines, by their own count | Where |
| --- | ---: | --- |
| Unreachable code of the mods. Done and merged: 14,150 lines | | on `next` |
| OpenGL comparison tools, settled renderer switches, unused functions, Makefiles | about 13,000 | `agent/vkclean*` |
| Ragdoll sliders, old physics test commands, rope switches, `poses_from`, settings older than 1.1.0 | about 4,600 | the Box3D session |
| Sound: choke, 11 kHz, voice leftovers and other rows of the audio review | about 2,500 | `agent/audiocuts` |

The physics review names some 3,700 to 4,200 more lines that belong with its own fixes.

## 7 · Looked at, and not worth doing

- **Merging the mods with each other.** 500 to 900 lines; they differ on purpose.
- **One state machine for all guns, or flat-screen and VR code merged.** They share 257 of 53,714 lines.
- **One kit for all effects, one widget kit, one big Python library.** Each costs more than it folds.
- **Merging small files, removing getters.** Moves text around.
- **Libraries as submodules, downloads or prebuilt.** A fresh checkout must build.
- **Forcing Zancle's headers into every file.** 5,600 lines, but against "include what you use", your rule.
- **The closed round notes out of git.** 167,000 lines, but 2,589 places point into them. An `.ignore` gives the same quiet.
- **Trimming comments by script.** In a sample, 10 of 24 cuts would have lost a reason.
- **Macros that hide an `if`, lists that hide call arguments.** They only hide lines.
- **Tracy out of the tree.** 28,000 lines, but profiling is used every week.
- **Changing the formatter.** One argument a line and braces on their own line cost about 340,000 lines. Packing call arguments alone would save 62,600. That is taste, not simplicity, so I only name the price.

## 8 · Keeping it small

1. **One check on new files** (0.3): a data file over 2,000 lines or any file over 20,000 needs a listed reason. It would have stopped 743,000 of today's lines. The list starts with 37 rows and ends with about 20.
2. **Net lines by part of the project in the landing log**, one line for each landing. Growth is then seen the same day.
3. **One sentence in the workers' brief:** *a finished feature takes its old side, its one-time tools and its trace prints with it.*
4. **Two rules for tests** (3.9), once the short form exists: no step counters in globals, no private check functions.
5. **A comment says why, never when or for whom.** Checked on added lines only, so nobody trips over old ones.

Points 2 and 3 are in the kit, not in the repository. I have not touched either.

## 9 · Faults found on the way

All by reading, except where a script could count. None was reproduced in the game. The full list, about 150 with some named twice, is in [scratch/slimming/faults.md](../../scratch/slimming/faults.md).

**Before 1.2.0**

- **The packages ship things that should stay at home:** `quakevr/poserec/` (two recordings with standing height, arm lengths, head and hand movement), `pbr-manifest.json` with 88 folder names of this PC, 22 MB of map sources, a test's output. `Windows/package-quakevr.ps1:64` leaves out only two patterns. Step 0.2 mends the packages. The recordings are also on GitHub, in `origin/next`; taking them out of the history as well would need a force-push, so that is yours to decide. The Linux package, the other way round, lacks three taunt files.
- **`PATCH_NOTES_1.2.md:22` promises that settings from 1.0.x carry over.** The config of 1.0.0 is already reset, and your answer "Cut at 1.1.0" resets 1.0.1 too.
- **The Linux packages are development builds:** nothing sets `QVR_RELEASE` for them.

**Players can notice**

- **Arcane Dimensions' sky fog triggers never work.** The function that sets them up was only called from dead code, and went with it on 31 December (`ad_fade_skyfog` is still called). The old text is in `7b74fd3ee5`. `ad_tears` has five of these triggers, and its opening camera ride never plays.
- **Copper's player count is always 0,** so co-op counters act as for one player and lifts don't wait.
- **A co-op player can get stuck in Copper's teleport limbo:** nothing calls `cu_teleport_limbo_think` (`cu_t_tele.cpp:129`).
- **Dwell's texts at the end of an episode are never shown.**
- **An elite's quicker strike takes half effect** (question J).
- **Another player's worn gear is drawn at model size,** whatever its scale setting (`vr_mpavatar.cpp:1545`).
- **Rogue's capture-the-flag messages show broken characters** in 38 lines.
- **Continue may offer the save that relighting a map makes for itself** (`vr_continue.cpp:469`).
- **A monster killed while knocked down can get a stiff shoulder** on rigs made by hand (`vr_box3d_ragdoll.cpp:3575`).
- **Settings that do nothing:** Float Depth, and Step Rate, Running Cadence and Stride on the Body page. Two sliders end short of their own default.
- **Setup:** Cancel during one mod's download also ends the later ones, and "Nothing was changed" can appear after files were installed.

**Tests and tools**

- **Tests that can't fail or say nothing:** `vr_openpass_test` has not been registered since 26 December, `vr_geomodphys_test` ends silently without a player, six shell tests always report success, and two source checks look for shader text that has moved.
- **Tests that change your saved settings:** `vr_knockdown`, `vr_embed` and five of the Rig Studio's.
- **`tests_for.py` doesn't know about 1,330 functions,** so it can pick too few tests for a change.
- **`pose_defaults.py:63` knows six kinds of humanoid, the game seven.** A certain ogre pose stops the whole promotion.

## 10 · What this rests on

**How it was done.** Agents did the reading, in three rounds. Nine each took one part of the project. Nine others tried to refute what they found, with counting scripts of their own and random samples. Eight more applied the two halves of the game campaign as a whole, looked for what everybody had missed, and rewrote the 28 random stretches. I read their reports, settled where they disagreed, and took off the lines that two steps would both have claimed. Then I counted `next` again and ran both campaign scripts on it.

**What is solid:** the counts; that the converted game files pass the compiler's syntax check; that the campaign's functions behave the same on random values. The prover found 246 of 250 planted mistakes, so it is strong but not perfect.

**What isn't shown:** nothing was linked, built or run, on any platform. No speed was measured. Linux and Quest compilers were not used. Savings of hand work are rates from a few conversions, applied to the rest; wave 3 rests on about 20 converted tests. The counts of the three other reviews are theirs.

**Overlaps.** Where two steps want the same lines, the lines are counted once, in the step that comes first. The work orders say where.

**Slips you should know of**

- One of my scripts read compiled `.obj` files, which your settings exclude from reading. I stopped using it.
- An agent started `zancle_vendor.py --help` in your checkout. That script takes any word as a path; it copied 0 files.
- Drive C: ran full while the first round worked. Part of that was ours.
- Two test files named `.ignore` lay in the shared copy for 40 seconds while others searched it. I found no effect.

**Left on this machine.** `scratch/slimming/` (about 45 MB, ignored by git) holds the work orders and the scripts, lists and prototypes they name. My temporary folder `C:\Users\vittorio\AppData\Local\Temp\claude\s\349873660225\scratchpad` (about 3 GB: two text copies of the repository and the converted trees) can go; I am not allowed to delete folders, so I leave that to you.
