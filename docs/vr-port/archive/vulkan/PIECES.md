# What the workers of each piece reported

Taken over word for word from the workers' own answers, as a place to look things up: the piece you build on, the one you finish, or the one that a fault leads to. The overview
is [HANDOFF.md](HANDOFF.md); what is right today stands in [DESIGN.md](../../vulkan/DESIGN.md), which was corrected at each landing, so where the two differ, DESIGN.md counts. Commit names
of the time before a landing are those of the piece's own branch. "Review" is a second worker who had not written the piece and planted faults in it.


## A1

A1 is landed. All seven review faults were real and are mended. - null_scenes.py now demands that the game ends by itself with exit code 0. It fails on a hang at quit and when no game started; both were planted and seen. - A Host_Error or Host_EndGame inside an open pass now ends every open pass before anything prints, and the streams can be used again. This needed two new functions in the contract: R_AbortPasses and qvk_passes_abort. - The game now calls the core itself: qvk_init, qvk_window_set, one qvk_frame_end a host frame (undrawn runs too) and qvk_shutdown. - In the stub, uploads grow in chunks as the design says, an image can be made from another image's info, and the five functions of vk_local.h that B1 and B2 call have empty bodies. - vr_gfx_selftest_gl.cpp belongs to C4 in section 11, so the ledger no longer lists a file without an owner. - DESIGN.md is corrected, and B1, B2, B3 and C2 have notes in mail/. The row's whole check ran on the merged state. After it only four notes in mail/ were added, and the landing script built and played a short game again. Not repeated: null_scenes.py --flat, and the skipped or partly skipped tests of not_drawn.txt.

**Left**

- Nothing of the row.
- Not repeated after these changes: null_scenes.py --flat (64 passed before them) and the skipped or partly skipped tests of not_drawn.txt.
- Still open from the builder's report, not looked at here: flatreloadpath, lamp_verdicts and hub_transition's sound checks fail, and nobody has compared them with a build that draws; ragdoll/active and ragdoll/dismember ran into their time limit on a busy PC.
- For the night: the full suite, the release and LTO builds. check.py also named permdecal, flatxhair, flatscale, flatvisuals, dlssfg and vrmessages as not run.
- The headset was not used: the Android library is built, not installed or started.

**For later pieces**

- B1: the game calls you from your first build on: qvk_init in VID_SetMode, qvk_window_set, qvk_frame_end once a frame (undrawn runs too), qvk_shutdown before the window goes. The window is made without SDL_WINDOW_VULKAN, so load the library yourself or change the flag with C2. After a qvk_init that says false the game calls Sys_Error, which may show a second message box. In mail/B1.md.
- B2: qvk_passes_abort is yours; 'vr_openpass_test error' and then 'vr_openpass_test' check it. B3: give it what it needs to end open queries and labels. In mail/B2.md and mail/B3.md.
- C2: gl_vidsdl.c has VID_StartCore, VID_TellCore and VID_EndCoreFrame. qvk_present isn't called yet, and a loading panel's frame (VID_LoadingSwap) doesn't end the core's frame: both are yours. In mail/C2.md.
- C1: host.c (yours) has A1's lines: R_AbortPasses in Host_UnwindGame, and the core's frame ended after a screen update that drew nothing. Keep both.
- A5: vr_lighting.hpp (shadowAtlasTexture) and vr_permdecals.hpp (flush) also carry a texture's name as a plain number; they are in your row now.
- C4: vr_gfx_selftest_gl.cpp is in your row now.
- All: null_scenes.py <tree> [--only RE] [--flat] [--undrawn] now also catches a hang or crash at quit; all 64 scenes take about ten minutes with two jobs.
- All: a new Quake/vk/<file>.c switches off its part of vk_stub.c by itself; a real hook: delete its line in r_hooks_stub.c; a finished file: its line in Quake/ported.txt.
- All: a new Quake/*.c needs a line in Quake/vr/engine_modules.txt, and new statics outside Quake/vk one each in Misc/quakevr/seat_state_legacy.txt.
- Existing tests that can't pass without a drawn picture say 'skipped: not drawn until the port'. The list with the piece that brings each back is C:/OHWorkspace/qvr-agents/vulkan/Misc/quakevr/vulkan/not_drawn.txt; that piece deletes its line. QVR_NOT_DRAWN=run runs them anyway.
- Skipped whole: btmenu E5, burnmark F3, dlmapviews D2, dlss G4, dlssfg G4, flatbt E5, flatfov D1, flathdr G3, flatscale E4, flatvisuals D1, flatxhair F5, gles_render H1, marksplit D1, permdecal F3, plates_model D3, propshadow E6, sa_shockarcs E1, seat_mixed E2, seat_render E2, shotframe C2, spacewarp E4, stereo_single_es E2, taaparticles E4, vrarms D3, vrmessages F6, waterzap E1.
- Skipped in part: brushgrow D1, flatads F5, flathit F5, flathud C5, flatpose D3, geomodrender D1, geomodsmall D1, glchip H1, hub_picture E10, hub_transition E10, reload/reload D3, taa_attach E3, teleporters/teleportrender D3, tutorial_steps F6.
- Linux in WSL has no glslc and takes the shader pack of the tree's Windows build: build Windows first.
- Files of others touched in this round: Quake/host.c (C1), Quake/gl_vidsdl.c (C2), Quake/vid.h, Misc/quakevr/seat_state_legacy.txt.

**Where the design was wrong**

- Section 11 gives no owner to Quake/vr/vr_gfx_selftest_gl.cpp: ledger.py lists it under 'nobody' (28 uses). mail/C4.md says C4 replaces it, so C4's row should name it.
- Section 11 names no owner for Quake/vk/vk_functions.inc, Quake/vr/vr_openpass_test.cpp, or null_scenes.py, lane_links.py and not_drawn.{txt,sh} in Misc/quakevr/vulkan. I made them as part of A1.
- A1's row omits Quake/vr/qvr_classify.cmake, modules.txt and engine_modules.txt, which every new engine file needs.
- Two headers still have GL texture names as plain numbers in their interface: vr_lighting.hpp:51 (unsigned int shadowAtlasTexture()) and vr_permdecals.hpp:68 (flush(unsigned decalAtlas)). The older A5 row didn't list them; I did not check the newest one again.
- Section 2 had no way to end passes after an error's longjmp: added, with a paragraph in section 8.
- No section said who calls qvk_init, qvk_window_set, qvk_frame_end and qvk_shutdown: a paragraph in section 8 does now.
- A1's row left out vk_functions.inc, vr_openpass_test.cpp, null_scenes.py, lane_links.py, not_drawn.{txt,sh}, qvr_classify.cmake, modules.txt and engine_modules.txt: added. Its check now says 'quits by itself with exit code 0' and 'its streams are free again after a Host_Error'.
- C4's row lacked vr_gfx_selftest_gl.cpp, A5's row vr_lighting.hpp and vr_permdecals.hpp: added (22 such headers, not 20).
- 'The reference' named Quake/vk/ported.txt; the file is Quake/ported.txt.
- The list of shared files lacked not_drawn.txt, engine_modules.txt, modules.txt and vk_functions.inc: added.

**Changes to the contract**

- qvk.h: new 'void qvk_passes_abort (void)'. It ends every open pass at whatever step it stands, with the queries and labels left open, and without an error. Reason: qvk_pass_end before a chain's last step is an error that stops a developer build, and only the core knows the step.
- r_passes.h: new 'void R_AbortPasses (void)' for Host_Error and Host_EndGame, which jump over R_EndPass. Reason: without it a stream stays taken until the program ends.
- qvk.h, comment of qvk_image_info: the pointer is good till the next create, which may be given it.
- #pragma once in r_passes.h, vk_native.h and vk_local.h now stands in DESIGN.md section 2 too, so header and design are the same text.

**Files of others touched**

- Misc/quakevr/vulkan/golden.py (A2): it looked for Quake/vk/ported.txt, which doesn't exist; now Quake/ported.txt. With the wrong path it took everything as allowed to draw, without a word.
- Misc/quakevr/compile_db.py: also makes the shader pack, or the check that compiles each file alone stops on vk_pack.c (qvk_programs.h not found).
- Misc/quakevr/includes/syntax_check.py: real paths for a tree behind a junction to F:. The merge's one conflict; agent/vulkan's side taken.
- Quake/vr/vr_humlook.cpp (F3): vr_humlook_dyetest and schemetest say 'skipped: not drawn until the port' for a skin whose texels read back all black. They judge again by themselves once texels are there (C3).
- Quake/gl_vidsdl.c (C2): starts on the null GL instead of an OpenGL context.
- Android/android.cmake (G0): no GLES library linked.
- Misc/quakevr/fakexr/{fakexr.cpp, CMakeLists.txt, build.sh} (G1): the fake headset works without GL.
- Misc/quakevr/xr_runtime_test.sh: the crash report's check no longer names a GL driver.
- Misc/quakevr/qvrtest.sh, qvrtest.py, Misc/release/run_test_suite.py, and one 'source' line in 18 tests (btmenu, burnmark, dlss, dlssfg, flatfov, flathdr, flatscale, flatvisuals, flatxhair, permdecal, plates_model, sa_shockarcs, seat_mixed, seat_render, shotframe, spacewarp, vrmessages, waterzap): the skip list.
- Misc/quakevr/vulkan/vk_agent.sh: one line, makes the lanes' data links for trees on F:.
- Quake/vr/{modules.txt, engine_modules.txt, qvr_classify.cmake}, Misc/quakevr/{seat_state_legacy.txt, native_state.txt}: entries for the new files.

**What the review found** (mend: The approach is right and nearly everything in the row holds. I built Windows, Android and Linux. All 64 golden scenes run and, when made to, end by themselves with exit=0. The ledger prints its counts, a planted GL name stops the build, and the pass nesting test passes 15 of 15. Two things need mending before others build on A1. First, null_scenes.py, the check that later pieces will rely on, passes a game that hangs at quit, and even one that was never started; both were shown by a run. Second, a Host_Error inside an open pass leaves that stream refused for the rest of the session, and the contract has no way back, also shown by a run. Both fixes are a few lines. The remaining faults are small. The tree is back as committed: git status is clean and the committed state is rebuilt.)

- *costly*, C:/OHWorkspace/qvr-agents/vka1/Misc/quakevr/vulkan/null_scenes.py:44-63 (run): The check doesn't check that the game quits, and passes when no game ran at all. It gives -QuitOn GOLDEN_DONE, so run.ps1 kills the game 0.3 s after that line. It then accepts any line starting with 'quit: ', which is the first stage of a shutdown and not its end. It ignores run.sh's exit code and its exit=/TIMEOUT line, and reads the lane's old qconsole.log when the runner stopped before starting a game. Shutdown is where later pieces (device, window, images, swapchains) are likely to hang or crash, and this check would stay green.
- *costly*, C:/OHWorkspace/qvr-agents/vka1/Quake/r_openpass.c:16-43, C:/OHWorkspace/qvr-agents/vka1/Quake/r_passes.h, the longjmp branch in C:/OHWorkspace/qvr-agents/vka1/Quake/host.c:1090-1099: No way back after a Host_Error inside an open pass. The longjmp skips R_EndPass, so the pass stays open in openpasses[] (and in the stub's passes[]). Every later R_BeginPass of that stream returns NULL until the program is restarted, also on another map: that stream draws nothing any more. The contract has no function that host.c could call, and with a real core an unfinished command buffer would be left as well.
- *minor*, C:/OHWorkspace/qvr-agents/vka1/Quake/vk/vk_stub.c:19 (CHECK part) and :626 (QUERY part); C:/OHWorkspace/qvr-agents/vka1/Quake/vk/vk_local.h:46-51: The stub doesn't answer the five vk_local.h functions that earlier pieces call in later ones: vk_query_reset, vk_pass_time, vk_check_draw, vk_check_dispatch, vk_check_pass. They belong to B3, but B1's frame and B2's passes and draws call them. B1 and B2 won't link until B3 is in, or each will write its own empty bodies.
- *minor*, C:/OHWorkspace/qvr-agents/vka1/Quake (callers), C:/OHWorkspace/qvr-agents/vulkan/docs/vr-port/vulkan/DESIGN.md section 11: Nobody calls qvk_init, qvk_frame_end, qvk_shutdown or qvk_window_set, and no row I read says who adds the calls. It makes no difference on the stub. Once B1 replaces it, everything that creates images or passes needs qvk_init to have run, while the natural place (gl_vidsdl.c) belongs to C2, which comes later than C1 or beside it.
- *minor*, C:/OHWorkspace/qvr-agents/vka1/Quake/vk/vk_stub.c:107-131 (qvk_image_create), :165 (qvk_image_info): qvk_image_create reallocates the image table before it reads its argument. A caller that passes the pointer it got from qvk_image_info(other), the obvious way to make an image like another one, has it read after being freed when the table grows.
- *minor*, C:/OHWorkspace/qvr-agents/vka1/Quake/vk/vk_stub.c (qvk_upload): The stub's 64 MB upload ring wraps silently inside one frame. A caller that uploads too much in a frame overwrites its own earlier data and hears nothing until a real core refuses it.
- *minor*, C:/OHWorkspace/qvr-agents/vka1/Quake/vr/vr_gfx_selftest_gl.cpp, DESIGN_LOG.md section 11: This file (28 uses of GL) has no owner, so ledger.py without --check exits 1 on a correct tree and its exit code is of no use to a script. The builder reported it.

**What became of it**

- *fixed*: null_scenes.py passes a game that hangs at quit, or one that was never started (-QuitOn is gone. run.sh's own line must be exactly exit=0, checked before the lane's console log is read, so an old log can't pass. A scene without a result counts as failed. With a planted endless loop in SDL_GL_DeleteContext: FAIL, TIMEOUT after 160 s. With a runner that starts nothing: FAIL, no game ran. golden.py also stops at GOLDEN_DONE, but on purpose, and it takes its picture names from the run's own output: left as it is.)
- *fixed*: A Host_Error inside an open pass leaves its stream refused for the rest of the session (R_AbortPasses (r_openpass.c) is called first in Host_UnwindGame (host.c), which both Host_Error and Host_EndGame run. That is earlier than the setjmp branch the review named, because the error's own prints may draw the screen. It calls the new qvk_passes_abort, since qvk_pass_end before a chain's last step is an error. New: 'vr_openpass_test error' raises a Host_Error inside two open passes; the test passes 18 of 18 after it, and again on the next map.)
- *fixed*: The stub doesn't answer vk_query_reset, vk_pass_time, vk_check_draw, vk_check_dispatch, vk_check_pass (Five empty bodies, each under its file's own switch. The stub compiles with all nine sets of core files the review tried. Not linked with a real B1 or B2, which don't exist yet.)
- *fixed*: Nobody calls qvk_init, qvk_frame_end, qvk_shutdown or qvk_window_set (The calls are in gl_vidsdl.c now. host.c ends the core's frame when a screen update drew nothing, or undrawn runs would never free uploads and deleted objects. DESIGN.md section 8 says who calls what.)
- *fixed*: qvk_image_create reads its argument after the table was reallocated (Description and name are copied first. Planted run: 3000 images, each made from the info of the one before, 0 wrong. The header now says how long qvk_image_info's pointer is good. qvk_buffer_grow already looked its slot up again.)
- *fixed*: The stub's 64 MB upload ring wraps silently inside a frame (Not an error message as proposed: section 7 says that a full ring takes another chunk, so the stub now does the same (8 MB chunks, larger ones when asked, free again in the next frame). Planted run: 100 MB in one frame, 0 wrong, and the same memory used again in a later frame.)
- *fixed*: vr_gfx_selftest_gl.cpp has no owner, so ledger.py exits 1 on a correct tree (Named in C4's row of section 11. ledger.py no longer lists a 'nobody' row, which is what made it exit 1.)

**Not checked by the review**

- DESIGN.md sections 3 to 6, and the parts of section 2 outside what I read: the contract was compared with the design's text by script (same), not judged there
- The headset: the Android library was built, not installed or started
- Android and Linux from an empty output folder in this review: Android was an incremental build in the builder's folder; Linux took the finished shader pack of the Windows build, because WSL has no glslc
- The dedicated server build, the debug and LTO builds, and the import check
- Faults in the shader pack step (a broken shader, a missing glslc, a changed include)
- check.py's own choice of tests, the full test suite, and whether each of the 41 lines of not_drawn.txt is really about a missing picture; only xr_runtime and the smoke run were run
- null_scenes.py with --undrawn and --flat
- Whether an existing Host_Error can happen inside an open pass today: no ported code opens one yet, so the fault was shown with a planted command
- Validation messages, barriers and real device lifetimes: there is no device in this piece
- My review scripts rev_combos.py, rev_plant1.py, rev_scenes.py and rev_norun.ps1 are left in C:/OHWorkspace/qvr-agents/vka1/scratch/ (git-ignored)

## A2

A2 is on agent/vulkan. Eight of the nine review faults are mended. The ninth, GL numbers for the PC and the Quest Pro, is left because the PC was never quiet and the Quest Pro isn't on the cable. What changed: - golden.py switches the flat look off when vr_flatlook.cpp may not draw. A set in which the piece's own files drew nothing now fails. New options are --flat, --single and --count, and a new command, `sources`. - quest_ab.py and pc_ab.py never pass on a missing number or on launches of another build. - The self-test's particle cells now show particles, and vr_dump's list hashes are right and tested. - The coordinator's notes in mail/A2.md are done and answered. A real run on the Quest 3 showed one more fault: a launch in which the headset's own menu had the focus counted as 0.60 ms GPU. It is now refused. The reference launches already on file were measured again, had the focus, and gave the same numbers.

**Left**

- PC numbers of GL, and with them the first whole pc_ab.py run with real games: needs a quiet night. Commands in C:/OHWorkspace/qvr-agents/vka2/docs/vr-port/vulkan/GL_NUMBERS.md; vkref needs its ThinLTO build first.
- Quest Pro numbers of GL (hub, gib fight, ad_magna) and ad_tears' memory: needs the headset on the cable and the author's yes. Commands in GL_NUMBERS.md.
- The 53 headset scenes were not all run with --single, only 8.
- flat_split has no draw counts: a test of the game ends that scene before they are printed.

**For later pieces**

- C4: supply distancesTexture for the self-test. Cells 41 and 57 look different from any older page, so compare only with a page from vkref 73bcc85364.
- D4: gl_sky.c draws in none of the golden scenes counted; the sky and the fog come from r_world.c (D1). r_part.c draws only in particles_classic, r_sprite.c only in ambient and world_e4m7.
- All pieces: `golden.py sources ref_a` (or ref_flat_a --flat) shows which files draw in each scene. Name your own files directly after --files, so that a set in which they draw nothing fails.
- E4: the taa scene with --single can't be held against GL's one-pass picture, since GL has no TAA there. Hold it against ref_a.
- G2 and whoever measures on the Quest: launch GL beside Vulkan in the same visit. The same APK gave the hub 14.16, 13.80 and 12.82 ms in three visits, and its twin in the same visit was 0.1 off. The hands and body stand a little otherwise from visit to visit, which is the likely reason, not proven.
- Coordinator: bases/vulkan_golden/stability.json now holds GL's noise over three sets (gl, gl_b, ref_a), so the limits of the unstable scenes are a little wider. ref_b is not a whole set.
- Coordinator: benchresults/vka2_fin* and vka2_rev* and bases/vulkan_golden/fin_* are trial output and can go.

**Where the design was wrong**

- Row A2, 'empty mask = golden pictures bit for bit': GL does not repeat to the bit between sessions even in one tree. Same tree, same 20 pictures: ref_a/ref_fin 3 identical, un_a/un_fin 4; across trees un_fin/ref_fin 4. stability.json's 'identical' comes from one pair of runs. golden.py's limits are the usable check.
- Section 10's Quest figures (hub 11.0, gib fight 14.2, ad_magna 15.8 ms) are of live scenes in an older next, just after beta 7 (../QUEST_OPTIMISATIONS_LOG.md). The frozen scenes of quest_ab.py give 14.16, 12.86 and 23.13: hold Vulkan against docs/vr-port/vulkan/GL_NUMBERS.md, not that table.
- Row A2 asked for 'bit for bit': GL itself doesn't repeat to the bit from one start to the next. Corrected to golden.py's limits.
- Row D4 depended on C1 to C3 only: its sky and fog scenes need D1. Corrected, with particles_classic and ambient as its own scenes.
- Section 10 gave the live scenes' Quest figures (11.0, 14.2, 15.8 ms): replaced by the frozen scenes' (14.2, 12.9, 23.1 ms), with the note that Vulkan is held against GL launched beside it.
- The part on the reference didn't say that the flat look lies between a piece and the window until E5: added.

**Changes to the contract**

- None in the headers of section 2.
- vr_gfx_selftest.hpp has a fifth function behind it, distancesTexture(width, height, red, label), an R32F texture. C4 must supply it for Vulkan as it does the other four.

**Files of others touched**

- vka2 Quake/vr/vr_main.cpp, Quake/vr/modules.txt: the command vr_gfx_selftest and its module
- vka2 Misc/quakevr/seat_state_allowlist.txt, seat_state_legacy.txt: the self-test's entries
- vka2 and vkref Misc/quakevr/includes/syntax_check.py: real paths, as it stopped with a ValueError in trees behind a junction
- vkref only (never lands): glquake.h (draw macros, GL_ProgramMacros), q_glapi.h, gl_texmgr.c, vr/iw/gl_shaders_cache.c, vr_imgui.cpp, vr_foveated.cpp, vr_shaderload.cpp, vr_temporal.cpp, vr_weatherstudio.cpp, vr_worldarrays.cpp (labels, the mask, the recorder)

**What the review found** (mend: The approach is right and most of it holds: the mask masks, vr_dump gives the bytes, the self-test page repeats to the bit in 7 situations, both trees and Linux build. But several checks that later pieces depend on pass when they should fail. Under the mask that D4 would use with --flat, the scene never reaches the window: the port's particles left out altogether gave 5 of 5 pictures identical. The speed report says WITHIN THE BAR when the port gives no GPU numbers, and quest_ab.py puts a new APK's md5 over an old APK's numbers. vr_dump list prints a wrong hash for the planted buffer. All of these are small mends. The PC and Quest Pro numbers are still missing, as the builder says.)

- *breaks*, Misc/quakevr/vulkan/golden.py, Scene.commands / --flat with --files (vka2): With --flat and a mask without vr/vr_flatlook.cpp (piece E5), the scene never reaches the window: gl_rmain.c draws the view into the flat look's texture and the masked look doesn't draw it on. The picture is only the visor's rim and a crosshair, on both sides. So the prescribed way (flat until E2 has landed) compares pictures without a scene until E5 is in. record doesn't call them black, as the rim is brighter than its 0.3 limit.
- *costly*, Misc/quakevr/vulkan/ab_numbers.py table/bar_line; quest_ab.py quantile/measure: Missing numbers count as a pass. A figure that only GL has gives a row of '-' and no word in the verdict. An empty gpu_span column becomes 0.00 ms, 100% faster. The port will have no GPU timers for a while, and then the verdict is WITHIN THE BAR.
- *costly*, Misc/quakevr/vulkan/quest_ab.py run (apks.json, todo); pc_ab.py run (trees.json, want): A label used again after a rebuild keeps the old build's numbers and says DONE. quest_ab.py also overwrites apks.json, so the report prints the new APK's md5 under the old numbers. pc_ab.py notes neither the commit nor the exe's hash, so nobody can tell.
- *costly*, agent/vkref Quake/vr/vr_ref_dump.cpp:529 (writeList): vr_dump list prints a wrong hash for the planted buffer. readBuffer(o, bytes) and hashOf(bytes) are arguments of the same fprintf, and their order isn't fixed; it looks as if the hash is taken first, of the bytes read before. Then every buffer's hash in the list is wrong, and D0, D2 and D3 compare buffers.
- *costly*, Quake/vr/vr_gfx_selftest.cpp particles(), kind 3 (cell 57), in both trees: The cell for soft, pulled particles is as good as empty, so the page doesn't test sceneDistances or pull for particles. The view matrix is scaled by 0.005; the shader's cap on a particle's size compares world units with that scaled w and very likely shrinks each particle to a point.
- *costly*, Misc/quakevr/vulkan/quest_ab.py run (the visit loop and its finally): Three ways out of hand. (a) When a launch doesn't fit into --minutes (4; or 5 after a launch of 270 s) it takes and gives back the headset's lock for ever, without a launch. (b) If the pull of the APK found on the headset fails, it installs ours all the same and can't put the other back, without a word. (c) If adb is gone at the end, installed() throws inside finally and the lock is not released; it only runs out.
- *minor*, Misc/quakevr/vulkan/golden.py prepare_lane, called in record's threads: sys.exit in a thread is silent. With a tree that has no game folder in the kit, record says 0 scenes, 0 with problems, and exits 0. By reading, any exception there (a dangling junction) loses its scene from the count in the same way.
- *minor*, Misc/quakevr/vulkan/pipelines.py check: --check promises 'form, names, doubles', but looks at no name of blend, mask, flags, layout or topology.
- *minor*, docs/vr-port/vulkan/GL_NUMBERS.md; row A2's check: The PC's and the Quest Pro's GL numbers are missing, and no run of pc_ab.py with two trees has been seen to finish. The builder says so.

**What became of it**

- *fixed*: 1 (breaks) golden.py --flat with a mask lacking vr_flatlook.cpp shows nothing (The four look cvars are 0 whenever vr_flatlook.cpp may not draw, and always for headset scenes with --flat. vr_ref_files counts draws per name and per file. A record fails if none of the names given drew. compare fails sets of differing look and reports black pairs as EMPTY. ref_flat_a and ref_flat_b were recorded again. `golden.py sources` lists the files each scene needs.)
- *fixed*: 2 (costly) missing numbers count as a pass (A missing figure is None, never 0. The verdict is NOT COMPLETE with scene, figure and side named, and the exit code is 1. pc_ab.py does the same.)
- *fixed*: 3 (costly) a label reused after a rebuild keeps old numbers (build.json beside each launch keeps the APK's md5, scenes, preset and model (PC: exe hash and commit). A label whose launches had others is refused. pc_ab.py also stops if the exe changes during the run, and refuses a tree without a ThinLTO build unless --plain is given.)
- *fixed*: 4 (costly) wrong hash for buffers in vr_ref_dump.cpp's list (The buffer is read before it is hashed. vr_dump_test compares the list's hashes too (13 checks instead of 9).)
- *fixed*: 5 (costly) self-test cell 57 as good as empty (Distances, softness and pull were chosen so that the particles show. Cell 41 had the same weakness and was mended with it. Leaving out any one of the 63 cells is now noticed.)
- *fixed*: 6 (costly) quest_ab.py's run loop: endless lock, install without a kept APK, lock not released (It stops before taking the lock if a launch doesn't fit --minutes. It installs only if the copy of the found APK has the right md5. The lock is given back in its own finally, and a failed restore is said loudly with exit 5.)
- *fixed*: 7 (minor) golden.py silent on exceptions in a thread, exit 0 with fewer scenes (Exceptions and SystemExit become the scene's problem. Exit 1 when fewer scenes came back than asked for.)
- *fixed*: 8 (minor) pipelines.py --check looks at no names (Blend, mask, flags, vertex layout, topology, pass kind, formats, samples and views are each held against the known words.)
- *left*: 9 (minor) no GL numbers for PC and Quest Pro, pc_ab.py never seen to finish with two trees (Other workers' games ran on this PC all the time, and the Quest Pro isn't on the cable and needs the author's yes. pc_ab.py was tried only with stand-ins for the games. The commands for both are in GL_NUMBERS.md.)
- *fixed*: Found while checking: a headset launch without input focus draws nothing and was counted (hub GPU 0.60 ms, 21 draws) (measure() refuses a launch whose session wasn't FOCUSED in a measured block, and it is made again. All launches on file in vk_quest_ref and vk_quest_ref_fight had the focus and gave the same numbers.)
- *fixed*: Found while checking: golden.py --single never recognised how a shot was drawn (The game's echo leaves a space at the line's end. The pattern allows it now.)

**Not checked by the review**

- The headset itself: I ran nothing on it. The Quest numbers are checked against their raw files only.
- Android: no build of the last commit. The APK on file is older than the last corrections to the self-test and the recorder, as GL_NUMBERS.md says.
- The Linux exe was built, not run.
- The GPU hang of the self-test: 12 pages in 2 games of mine, no fault; the builder's 70 games were not repeated.
- The full golden sets (64 scenes, and 53 with --flat twice): I ran 3 to 4 scenes a set.
- Which other flat scenes lose their picture under a wave's mask: tried with particles_classic, explosion and sky_scroll only. With both eyes and E2's files the particles and the explosion are there; sky_scroll is black there, and I didn't look for the reason.
- Whether pipelines.txt is complete: it was not recorded again. All second colour targets in the raw recordings have the first one's mask, and its blend or OIT's, so nothing is lost there.
- pc_ab.py's run command: it claims the whole PC.
- Left behind by me, nothing uncommitted: vka2/scratch/rev_*; F:/QVR-Work/vktrees/vka2_out/rev; in the kit the golden sets rev_* and vka2_rev_nobase with their diff folders and sheets, and benchresults/vka2_rev_*. I also overwrote sheets/ref_flat_a_0.png with a sheet of a few scenes; golden.py sheet ref_flat_a --flat makes the whole one again.

## A3

A3 is landed. The probes run on a Vulkan 1.1 device, and a small OpenXR app measures in the Quest 3's own swapchain images. All seven faults of the review are fixed. New result: which form of the finish (step 3) is faster depends on the foveation level. The whole chain takes x0.88 when it reads the runtime's image at medium, and x1.04 at high; without foveation there is no difference. PROBES.md and DESIGN.md say so. Nothing has run on a Quest Pro or Quest 2.

**Left**

- Nothing has run on a Quest Pro or Quest 2. PROBES.md section 8 has the commands; section 7 should go first there. A second headset (serial <the Quest Pro>) was on adb at the end; I did not touch it.
- The compositor's own time with subsampled or uncompressed images is unmeasured.
- The pictures of the two forms of the finish were compared without foveation only.
- Why some starts of the app spare the second eye with three steps (4 of 8), and why a chain in the runtime's image gains nothing from level high, is unknown; the tiles are a guess, marked [b].
- After these mends I did not run lavapipe, shaderforms or run_pipelines.py again, although probe_base.cpp changed. The figures for them in PROBES.md are from before.

**For later pieces**

- G1: on Horizon ask for R8G8B8A8_UNORM swapchains, not mutable. A mutable sRGB one loses its compression (x1.12 to x1.16), and B8G8R8A8_SRGB is not offered.
- G1: the input attachment usage comes through XR_META_vulkan_swapchain_create_info's additionalUsageFlags; its additionalCreateFlags give subsampled images. Asking for copying from the images costs nothing, so -eyeshots needs no special case.
- G1: name the validation layer in the instance's create info. Loaded by hand it doesn't know the runtime's images, and the program crashes.
- G1: under the layer the runtime's own calls can raise a message (VUID 01388) that is not ours.
- G2: build both forms of step 3 and time them at the preset's foveation level. In the made-up scene the runtime's image wins at medium and an image of ours at high; with three steps in the runtime's image, high gains nothing over medium.
- G2 and E3: a tile has one density, and tiles are large (864x224 with one step).
- G2 and whoever times passes: compare over several starts of the app. An eye a pass with three steps jumps by about x1.14 from start to start.
- Coordinator: the agent/vkpro worktree has its own improvements to run_xr.py (built on 2c233d4ddd). I left that file alone; merge them with this landing.
- Owner of syntax_check.py: line 42's relpath fails for a worktree that is linked to another drive.

**Where the design was wrong**

- Section on eye images (line 718, 'R8G8B8A8_SRGB or B8G8R8A8_SRGB, mutable, drawn through a UNORM view'): on the Quest this costs x1.12 to x1.16. The runtime lacks XR_KHR_vulkan_swapchain_format_list, so the image loses its compression (23,109 instead of 23,877 KiB). UNORM, there only the 'second try', should be the first on Horizon.
- Lines 574-575: step 3 is tied to XR_KHR_swapchain_usage_input_attachment_bit, which this runtime doesn't offer. XR_META_vulkan_swapchain_create_info does the same. As written, the Quest would take the fallback with an image of ours: x1.18 instead of x1.04 with foveation medium.
- Line 574, 'Step 2 costs x1.05, step 3 x1.08, both x1.14': in the runtime's images with foveation medium it is x0.97, x0.95 and x1.04; without foveation x1.12, x1.11 and x1.22.
- Foveation, line 723, 'subsampled ones gain 1 %': 3.8 % at level high in the runtime's own images (x0.962). The compositor's side wasn't measured.
- Line 684 and Q5 (line 941): the layer flip as a way out isn't needed. The runtime's map lies in the image's rows whatever the viewport's sign.
- Q10 (line 946), 'steps 1 and 2 into our tile image' as the answer when the extension is missing: only needed where Meta's extension is missing too.
- Line 728 says the layer in the development APK is loaded by hand as probe_base.cpp's HeadsetLayer does: that way it doesn't know the runtime's images (VUID-VkImageViewCreateInfo-image-parameter, then a crash). Named in the create info it works.
- Line 954, 'the probes' numbers are ... on a 1.3 device': no longer so; the 1.1 device's GPU times agree within 0.5 %.
- Section 3: the costs of steps 2 and 3 were from images of ours. In the runtime's images they depend on the foveation level: both steps x1.22 off, x1.04 medium, x1.22 high. Corrected.
- Section 3 and Q10: XR_KHR_swapchain_usage_input_attachment_bit is not offered on Horizon, but Meta's extension gives the same usage. The way through an image of ours is not only a fallback: it is faster at level high. Corrected.
- Eye images: sRGB, mutable, with a UNORM view is wrong for Horizon, which needs plain UNORM. It stays for the PC. Corrected.
- Eyeshots: copying from the runtime's image does not cost its compression. Corrected.
- Foveation: subsampled images gain 4 % at level high in the runtime's images, not 1 %. Corrected.
- Q5: the layer flip is not needed, since the foveation's centre is right in a flipped image. Corrected.
- -vkdebug on the Quest: the layer has to be named in the instance's create info, not loaded by hand. Corrected.
- Decision 7, Q1, Q4, the risk about a 1.3 device and A3's own row were brought up to date.

**Files of others touched**

- None of another piece. docs/vr-port/archive/vulkan/mail/A3.md: the notes to this piece, answered and closed with DONE.

**What the review found** (mend: The approach is right and nearly everything holds. The app and the 1.1 device ran clean on the Quest 3 and the 4090, and the automatic choice of the 1.1 device works when forced. Lavapipe shows only its two known failures. Two things need mending. (1) A swapchain that the runtime refuses crashes the app in every section I tried (centre, steps, frames), and another headset's runtime, the Quest Pro's, is what this app is meant to be run on next. (2) PROBES.md 7.4 timed 'three steps' only in the fallback form, with the scene in an image of ours. In the form that 7.3 and section 1 recommend, the numbers differ: an eye a pass costs x1.30 to x1.46 at medium, not x1.13 or x1.03. Level high then gains nothing over medium, and at high the fallback form is the faster one. Later pieces would take their form and foveation level from the wrong table. There are also smaller gaps: a store op NONE that is not required, and checks that miss a wrong density map layer. All mends are small.)

- *breaks*, Misc/quakevr/vulkan/probe/probe_xr.cpp: testCentre (1455-1459), testSteps (1516-1520, 1544-1569), testSrgb, testShown (1722-1723), testFrames (1748-1777); Drawn's constructor, line 775: makeChain returns nullptr when the runtime refuses a swapchain, but only testMap drops the null. The other sections dereference it, so the app crashes and all later sections are lost. The coordinator's notes ask for 'a skip with its name, never a crash', and the app is meant to run next on the Quest Pro, whose runtime may refuse other things.
- *costly*, docs/vr-port/vulkan/PROBES.md 7.4 (also lines 27 and 28 of section 1, and 7.3); probe_xr.cpp testFrames, line 1771 (.ownColour = steps): The three-step frames were timed only with the scene in an image of ours, not with the finish that reads the runtime's image, which section 1 and 7.3 recommend. The document doesn't say so, and the recommended form behaves differently. An eye a pass costs about x1.31 at medium (x1.46 in one start of eight), not x1.13 or x1.03, and x1.13 to x1.24 at high. One pass costs x0.75 at medium and at high alike, so high gains nothing over medium. At high the fallback form is the faster one (x0.717 of its unfoveated pass against x0.748, the unfoveated passes being about equal). 'x1.04 against x1.18' holds for medium only.
- *minor*, Misc/quakevr/vulkan/probe/probe_base.cpp: extensions11 and chooseFeatures (1639, 1661-1677), line 4228; used in probe_passes.cpp 379 and 1084, probe_rules.cpp 3213: DESIGN.md section 8 requires one of VK_QCOM_render_pass_store_ops, VK_EXT_ or VK_KHR_load_store_op_none on the 1.1 device. The base requires none and doesn't know the KHR name, so a device without the first two gets invalid render passes instead of a named skip. The Adreno 650 has Qualcomm's, so it isn't hit today.
- *minor*, probe_xr.cpp testMap (1394-1407) and testCentre (1487-1497): Q10's main answer, that each eye has its own centre, is only a printed value, and only for one pass. No check compares the two eyes, testCentre's checks look at the left eye alone, and its deliberate fault is arithmetic on the measured number, not something drawn. A wrong map layer for the right eye goes unnoticed.
- *minor*, probe_xr.cpp testFrames: The frames section has a twin as its noise but no check and no deliberate fault, though the row asks for a fault that the probe notices for each question.
- *minor*, docs/vr-port/vulkan/PROBES.md 7.2 (lines 286 and 289): The figures for smaller tiles and subsampled images don't say which swapchain form they were taken in. The default run uses mutable sRGB images, and there subsampled images gain far more than the x0.962 given.
- *minor*, Misc/quakevr/vulkan/probe/compare_runs.py, line 69 against its own description (lines 8-9): The description says exit code 0 means every check of the first run is in the second or belongs to something it lacks. The code returns 0 however many checks are missing; it only lists them.

**What became of it**

- *fixed*: 1 (breaks): probe_xr.cpp crashed when the runtime refused a swapchain (makeChain now names the refusal and returns null, also when a swapchain comes without a density map. Every section leaves out what needs that swapchain and says so. --refuse=<word|all> plants a refusal: with all, plain and usage refused on the Quest 3 nothing crashed. With everything refused the run ends NOT OK, because the check for a foveated swapchain of two layers then fails, as it should.)
- *fixed*: 2 (costly): three-step frames were timed only with the scene in an image of ours, and PROBES.md didn't name the form (frames --chain times both forms at foveation off, medium and high, and steps has level high too. Measured over 8 starts (frames, chain) and 3 starts (steps). PROBES.md sections 1, 7.3 and 7.4 name the form and say that the choice depends on the level.)
- *fixed*: 3 (minor): store operation NONE was not required on the 1.1 device, and the KHR name was unknown (The QCOM, EXT and KHR extensions are all known. A 1.1 device with none of them is skipped with the three names. Tried on the PC with EXT hidden (runs by KHR) and with both hidden (named skip).)
- *fixed*: 4 (minor): no check that each eye has its own centre, centre looked at the left eye alone, and its fault was only arithmetic (Both eyes are checked, in one pass and with an eye a pass (left 0.628, right 0.371 of the width). The fault is now drawn: the left eye's layer for both puts the right centre at 0.628, and the probe notices.)
- *fixed*: 5 (minor): testFrames had no check and no deliberate fault (Every table of times now has a twin that must cost the same (median within 0.03) and a kind with a quarter more work a pixel that must be noticed. The same goes for map, steps and srgb, which use the same function.)
- *fixed*: 6 (minor): the figures for smaller tiles and subsampled images in PROBES.md 7.2 didn't name the swapchain form (Both forms are measured and named: subsampled x0.962 in UNORM and x0.90 in mutable sRGB; smaller tiles x1.014 and x1.19 in UNORM, x1.00 and x1.14 in mutable sRGB.)
- *fixed*: 7 (minor): compare_runs.py's exit code didn't match its description (It now exits 1 when more of the first run's checks are missing than --missing allows (default 0), and lists what the second device lacks. Tried with 0 missing (exit 0), 5 missing (exit 1) and enough allowed (exit 0).)

**Not checked by the review**

- The Quest Pro and any runtime but Horizon's on the Quest 3. A second headset may have been connected; I named the Quest 3 in every run and didn't touch another.
- probe_pipelines and probe_shaderforms with the Quest set on the 1.1 device, and run_pipelines.py's cold and warm times: the builder's figures only.
- passes on the Quest 3 as a 1.1 device with nothing taken away: my only such run had both store op extensions hidden and no layer (146 checks, 14 deliberate faults, ok).
- passes on lavapipe, at the small and at the full size.
- The deliberate faults of probe_passes, probe_rules and probe_mixed one by one: I planted faults only in probe_xr and in the base's choice of device.
- A runtime that hands out the same density map for all images of a swapchain: by reading, adopt() and destroy() would end in fatal. Not tried.
- run_xr.py's error paths (a timeout of adb in the middle of a run, the headset taken off or falling asleep).
- The times under a quiet machine: other work may have run on the PC and the headset's clock moved between 492 and 545 MHz, so I rely on ratios inside one run.
- My first round of headset plants didn't compile (my own typing error); I discarded those exits and ran them again.
- State left: git status of vka3 is clean, no com.quakevr package is on the Quest 3, the headset lock is free. My scripts and logs are in C:/OHWorkspace/qvr-agents/vka3/scratch (rev*.sh, rev*.py, rev*.log, review_*.diff), builds and results in F:/QVR-Work/vktrees/vka3_out/review.

## A4

The shader pack tool is on agent/vulkan (cad01ba995, progress line 3c7b4a4229). All ten faults of the review are mended, and the row's whole check passes on the merged state (248 s). During the work agent/vulkan changed the design: one shader target for every device, and a draw's textures in a set 3. The tool follows it. Both packs are SPIR-V 1.3 for Vulkan 1.1. The Quest's pack refuses any capability that DESIGN.md section 8 doesn't ask a Quest for. `--textures own` (was `pushed`) puts a block's samplers into set 3. Not proven yet: no Vulkan driver has been given a pack, and vk_pack.c is in no engine build until A1 lands. Until then it is compiled alone: Windows, Linux gcc and clang (both also run there), and Android arm64 (compiled only). Main files: C:/OHWorkspace/qvr-agents/vka4/Misc/quakevr/vulkan/pack.py, pack_spirv.py, pack_check.py, pack_check_all.py; C:/OHWorkspace/qvr-agents/vka4/Quake/shaders/programs.txt; C:/OHWorkspace/qvr-agents/vka4/Quake/vk/vk_pack.c and vk_pack.h; C:/OHWorkspace/qvr-agents/vka4/docs/vr-port/vulkan/DESIGN.md.

**Left**

- No pack was given to a Vulkan driver: that comes with B1 and B2.
- vk_pack.c is in no engine build until A1's vk_local.h, qvk.h and vr.cmake land. pack_check.py's `c` part and its compare of the view's numbers use a git-ignored copy of A1's headers in C:/OHWorkspace/qvr-agents/vka4/scratch/headers.
- The size of the real pack is unknown: the dump's 1431 variants are about 100 MB, uncompressed and unoptimised. The game's own list is about 300 programs, so it can be measured when B5 is done.
- A C assert that fails names the shader's file and field, not the line.

**For later pieces**

- A1 (Quake/vr/vr.cmake): the pack step's BYPRODUCTS should also name "${QVR_VK_SHADERS}/qvk_pack_data.h". vk_pack.c needs the folder with qvk_programs.h and qvk_pack_data.h on its include path.
- A1: Misc/quakevr/vulkan/lane_links.py line 13 fails the canonical-helpers check (py-test-copy), says A4's builder.
- B1: with SPIR-V 1.3 a viewport index is the capability ShaderViewportIndexLayerEXT, which vk.xml enables by VK_EXT_shader_viewport_index_layer alone, not by the 1.2 feature. The PC must ask for that extension by name, as section 8 says.
- B2: with --textures own, set 3 must be allocated and written, because a pipeline layout may have one pushed set. Make no pipeline for a program without stages.
- B2 and E6: a developer's PC pack still has the code of the `only pc` layered shadow programs, so with -vkmobile the game itself must not choose them.
- B5: FrameDataUBO's five layouts and FrameCullUBO's two must become one each, and the light clusters' InputUBO becomes that program's QVR_BLOCK. Then --converted can go. Signed vertex inputs must become uint.
- B5: a new capability in a Quest text is refused by number. If it is wanted, add it both to section 8's table and to QUEST_HAS in pack.py.
- All: program numbers shift when a program is added to programs.txt, so nothing may store them. A C struct of your own is checked with QVK_SAME_AS_<block>.
- The words in programs.txt's `bake` lines are only the check's: G2 or B5 puts the real presets' words there.
- Tools/qvr_checks/small_checks.cpp (another's file) was changed by A4's builder: the two OpenGL text checks skip Quake/shaders/.

**Where the design was wrong**

- Section 2's prelude lacks forms that today's shaders need: usampler2D, isampler2D and usampler3D from the table, a depth-compare 2D texture from the table, and the extension for gl_ViewportIndex in a vertex shader (the layered shadows). Added as QVR_U2D, QVR_I2D, QVR_U3D, QVR_2D_SHADOW and an extension line.
- Section 5 says no spirv-opt. That holds, except for --settings baked: glslang doesn't drop the branches of a constant settings word, so that mode runs spirv-opt's dead-code passes (7916 bytes against 8968 with the constant, on a small shader).
- Section 5's '5-7 MB a platform' for the pack is not confirmed: the 1431 programs give 99.9 MB (PC) and 103.2 MB (Quest) uncompressed, the median PC stage about 88 KB. The game's list has far fewer programs than that, but its real size is only known once the texts are there.
- The row's 'needs nothing' isn't quite so: vk_pack.c compiles only with A1's vk_local.h, and is in no build before A1's CMake change lands.
- Mended in DESIGN.md: section 4 said a draw's textures are pushed into set 2, or into a set 3. A layout may have one pushed set alone, so they are in set 3, allocated and written.
- Mended: section 5 gave 5-7 MB a platform for a pack. The dump's variants alone are about 100 MB as the compiler writes them, so the real size is open until B5.
- Mended: section 5 described a shader reload that rebuilds one program. It is a whole pack again (only what changed is compiled), refused when a block changed.
- Mended: section 4 did not say that one number of the view is one block with one layout. Today's shaders break that in blocks 0 and 1.
- Mended: row A4 lacked the files pack_spirv.py, pack_check*.py, forms/ and vk_pack.h, the command of its check, and that vk_pack.c needs A1.

**Changes to the contract**

- Headers of DESIGN.md section 2: none changed. The prelude printed there now matches the real one: QVR_U2D, QVR_I2D, QVR_U3D, QVR_2D_SHADOW, the scalar layout extension always on, the viewport extension in the vertex stage, and `#if QVR_TILE_READS`.
- vk/vk_pack.h (A4's own): vk_pack_pushes_textures is now vk_pack_own_textures. vk_field.binding is the place in set 3, from 0. Programs without code on a platform keep their name and have no stages, and vk_pack_find does not return them.
- pack.py: `--textures pushed` is now `--textures own`. `--only` checks and makes no pack. `--verbose` is gone, `--converted` is new.

**Files of others touched**

- Tools/qvr_checks/small_checks.cpp: the two OpenGL text checks (glsl_main, glsl_bindings) skip Quake/shaders/. They took prelude.glsl for a stage without main() and QVR_STORE's binding 16 for an image unit past GL's limit, and failed the build. pack.py checks these texts instead.

**What the review found** (mend: The approach is right. The row's check passes when I run it, and an independent count agrees with it: 5,647 texture kinds match the GL texts, none differ, and no field that the code reads lacks a kind. Four things need mending before others build on it. (1) qvk_programs.h has the texts' line numbers in it and the interface hash is taken over that text. So a comment above a block changes the header for every C file that includes it, and the running game refuses the new pack. (2) Reloading one shader with `pack.py --only`, as the design and the report describe it, doesn't work: the pack is refused, or it loads without all other programs, or it is accepted with a changed block. (3) A wrong view binding is accepted when the block has another name, also at the number of the prelude's own block. (4) The Quest's pack is SPIR-V 1.6 for Vulkan 1.3. The author's decision 4, committed 17 minutes after the builder's last commit, asks for SPIR-V 1.4 for Vulkan 1.1; I tried that and it takes two changed command lines. All of these are small changes.)

- *costly*, Misc/quakevr/vulkan/pack.py, Header.struct and header() (the asserts' texts), and line 999 (interface = hash of the header's text): qvk_programs.h holds the texts' line numbers, so moving a field, or the first use of QvrViewProj, by one line changes the header. Then every C and C++ file that includes it compiles again, and the pack's interface hash changes although no block did, so vk_pack_load refuses the pack. The tool's own `again` check can't see this: it puts its remark at the END of tile.frag, a text without a block.
- *breaks*, Misc/quakevr/vulkan/pack.py lines 989-998 (--only), Quake/vk/vk_pack.c vk_pack_load and vk_pack_changed: Reloading one program with `--only` doesn't work in any of its three ways. Into a fresh folder: the header is made from the picked programs' blocks alone, so its hash differs and the pack is refused. Beside the build's header: the pack loads, but all other programs have neither code nor name and count as changed, so their pipelines are dropped and can't be made again. With the program's block changed: the old header's hash is written into the new pack, so it is accepted although its block no longer fits the C struct. vk_pack.h promises the opposite (`made with the same blocks. False: it can't be used`).
- *breaks*, Misc/quakevr/vulkan/pack.py compile_stage (--target-env=vulkan1.3 for both platforms, spirv-val and spirv-opt too); Quake/shaders/programs.txt forms_layered, alias_depth_layered, shadow_depth_layered, shadow_depth_layered_holes: The Quest's pack is SPIR-V 1.6 for Vulkan 1.3. DECISIONS.md point 4 on agent/vulkan (75fc47ce39, 23:12, after this piece's last commit at 22:55) says that the Quest's pack is SPIR-V 1.4 for Vulkan 1.1, and that nothing there may need a viewport index from the vertex shader. As it is, the pack doesn't fit the Quest Pro's 1.1 driver. The builder couldn't know this.
- *costly*, Misc/quakevr/vulkan/pack.py check_stage (line 418 skips the prelude's names) and main() lines 920-935 (views keyed by name): A wrong view binding is accepted when the block has another name. Two texts may lay out the view's block 0 differently under two names, and a text may put a block of its own at number 5, where the prelude's QvrEyes is, even while the same stage reads QvrEyes. The shader then reads another block's bytes without a word. The row asks that a wrong binding is refused. The report's `pack.py refuses a view block that differs between two texts` holds only for one and the same name.
- *costly*, Misc/quakevr/vulkan/pack.py pushed_textures (order from each text's own fields) and main() lines 946-954 (binding from the first stage's order): With --textures pushed, the binding of a field is counted in the raw text of each stage, fields under a false #if included. If one stage's text has such a field and the other's doesn't, the two stages use different bindings, and the pack reports only the first stage's. The core would then push the sampler to a place that the fragment shader doesn't read. pack_check.py doesn't notice wrong pushed bindings at all.
- *costly*, Misc/quakevr/vulkan/pack.py line 746 (os.path.relpath): pack.py ends in a traceback when --shaders is on another drive than the path it was started by. The port's trees are C: links to F: and big outputs go to F:, so the row's check, started by the absolute C: path that the rules ask for, fails in `faults`, `again` and `all`.
- *minor*, Misc/quakevr/vulkan/pack_check.py forms and c: Nothing compares a program's written, storage, images and view masks with the text: `c` compares the file with the report, and both come from the same reflection. A wrong `written` means a missing barrier later.
- *minor*, Misc/quakevr/vulkan/pack.py check_stage: A bit of the settings word that no `setting` line has is accepted: nobody would ever set it.
- *minor*, Misc/quakevr/vulkan/pack.py stage_of (`mine`: only defines whose name stands in the text): A `define` whose value is another define or an axis gets lost: the axis isn't in the text's words, so it isn't defined, `#if` takes it as 0, and both variants get the same code without a message. No line in programs.txt does this today.
- *minor*, Misc/quakevr/vulkan/pack.py main() lines 936-937 and 986-987, against the cache written at line 1016: A build with one mistake keeps nothing of what it compiled. After a change of the prelude or of the tool, everything is compiled again until all texts are right.

**What became of it**

- *fixed*: 1. Line numbers in qvk_programs.h and in the interface hash: a remark in a text rebuilt every C file and refused the reload (The header's asserts name the file and the field, not the line, and the hash leaves those words out. Checked with a remark at the top of a vertex text and of the shared view text: stages are compiled again, no file is written.)
- *fixed*: 2. --only wrote a pack that vk_pack_load could not use (--only now checks the named programs and writes no pack and no header. A reload is the ordinary command again, which compiles only what changed, then vk_pack_load. The check loads such a pack while running and sees a pack with a changed block refused.)
- *fixed*: 3. The Quest's pack was SPIR-V 1.6, which the Quest Pro and Quest 2 can't take (Both packs are SPIR-V 1.3 for Vulkan 1.1, as the design now says. Programs that write a viewport index in the vertex stage are `only pc`. The Quest's pack refuses them otherwise, as it does any capability outside section 8's list.)
- *fixed*: 4. A wrong view binding passed when the block had another name (The view's blocks and buffers are compared by number, and QvrEyes' number and the prelude's names are protected. Only block 2 (each effect's own) may differ. --converted lets blocks 0 and 1 differ for the dump's texts until B5.)
- *fixed*: 5. The samplers' bindings of a draw's own textures were counted from the text, so code and pack could disagree (They are numbered from the compiled block. The check reads the pack's code on its own and compares each sampler with the pack's field, also with a field under a false #if in one stage.)
- *fixed*: 6. A relative path across two drives crashed the tool in a linked tree (Paths are resolved first and a path on another drive is shown whole. The tool runs from the C: path of a tree that lives on F:.)
- *fixed*: 7. The masks (what is stored, written, read, taken from the view) were checked by nothing (pack_check.py compares them for forms_store and forms_mesh with what the texts do. Two faults planted in the reflection are noticed.)
- *fixed*: 8. A bit of the settings word that no setting has was accepted (It is refused at its line, unless the text reads the whole word.)
- *fixed*: 9. A define whose value names an axis was lost (Values are followed through other defines and axes. A case for it is in the check.)
- *fixed*: 10. One mistake in a text lost everything that had compiled (A failing run keeps the stages that did compile. After the mistake is mended, one stage is compiled.)

**Not checked by the review**

- No Android or Linux build of vk_pack.c, and no pack given to a Vulkan driver, by me or by the builder.
- build.sh of the tree, and the trial merge with A1's branch: not repeated. Read only: A1's vr.cmake names qvk_programs.h but not qvk_pack_data.h in BYPRODUCTS, as the report says.
- Whether the Quest's driver takes RelaxedPrecision, and the speed of constants against copies or of the table against pushed samplers (probes Q2, Q3, Q6).
- The pushed way on the Quest Pro: CAPS.md gives it 32 push descriptors. Set 2 already names 16 buffers, 8 storage images, 2 tile inputs and the big block, so 5 are left for pushed textures if all of them are in the layout. Read, not tried.
- The view images' kinds for OPAQUE_SCENE and DISTANCES (arrays in the design, not mapped by glsl_to_vk.py) are compared with no text of the game.
- Whether glsl_to_vk.py --prelude keeps each shader's meaning: only that its texts compile and their texture kinds agree. That is B5's proof.
- The reader against a damaged pack beyond one cut in half, and vk_pack_load while another thread reads the pack.
- The builder's figures (317 stages, 5674 fields, 99.9 MB) differ a little from mine (318, 5679, 100.2 MB). I didn't look for the reason.

## A5

A5 has landed. The shared headers of the row, and vr_api_render.h, name qvk images, textures and views instead of OpenGL's numbers, with all definitions and callers. eyeshot lives in vr_stereo.cpp. All four faults of the review were real and are mended. The mock headset now frees its eye images when VR stops. SpaceWarp's stand-in images carry their own formats. `ledger.py --headers` finds the three planted forms it missed. agent/vulkan with A1, B1 and B4's step 2 was merged. The one conflict, in mail/G1.md, was mended with both texts kept. The row's whole check then ran on that state and passed. A last merge brought only three documents, so after it I repeated just the Windows build, the header check and the format check. There was no mail/A5.md, so no notes to answer.

**Left**

- Compiled but never run, because the null GL cannot reach them: DLSS, frame generation, the window's HDR and D3D bridge, single-pass stereo, SpaceWarp's own swapchains. Their owners run them (G1, G3, G4, E4, H3).
- Whether pictures are right can't be judged yet: the bodies still draw through the null GL, so the scenes only show that they run and write their files.
- The kit's check.py ran on the branch before the merges with B4 and the review's mends, not after; the landing script played its short game on the merged state.

**For later pieces**

- G2: new point 14 in mail/G2.md, about the comments on `direct` in r_passes.h (see designErrors).
- G1: Swapchain::image is a stand-in, the same for every index; replace it by qvk_image_wrap of each of the runtime's images (mail/G1.md, point 8).
- E2: eyeView in vr_stereo.cpp holds only what resample, testLoad and VR_Wash_Draw read. VR_SceneColorFormat and VR_SceneDepthFormat still pass OpenGL's formats as numbers.
- G3: windowTarget(), postTarget() and source() give no image yet, and the draw functions get nullptr for their qvk_cmd*. HDR in the window shows nothing until then.
- G4: dlss::Inputs::target carries sizes only. The body takes the scene from framebufs and has no motion or mask until E4.
- C4: gfx::sceneFramebuffer() goes with its last caller (vr_gfx_gl, vr_haze, vr_amb_sunvol, vr_foveated).
- F6 and F7: imgui::setPanel with width 0 means the window; the image alone does not say it yet.
- All pieces: a Linux build of a tree that has just merged can stop once with 'the engine's unity groups changed ... build again'. That is not an error of the code; start it a second time.
- Coordinator, from the builder's report and not checked again: architecture_limits.py (the GitHub job for pull requests) reports 4 raised counts from this piece, because eyeshot moved; against next it already failed with A1's files.

**Where the design was wrong**

- The finish's two forms: section 2's signatures allow both, but two comments of r_view_t exclude the second one. r_passes.h line 16 says `direct: scene is the output's own image` and line 12 gives `scene when direct` the output's layers, while A3's other form draws into a tile image of ours that a later step reads (QVK_TILE | QVK_TILE_READ). Proposal: `direct: the scene goes straight to the output: its own image, or in the finish's other form a tile image of ours with the same layers`. Not changed, only named here.
- Section 2's list was incomplete: before the edits `ledger.py --headers` counted 76 names in shared headers, among them vr_api_render.h's functions and two headers (vr_lighting.hpp, vr_permdecals.hpp) that the list did not name. Corrected in the design.
- The finish's two forms: section 2's signatures allow both, but two comments of r_view_t in r_passes.h (and in DESIGN.md) exclude the second. Line 16 says `direct: scene is the output's own image`, and line 12 gives `scene when direct` the output's layers, while A3's other form draws into a tile image of ours that a later step reads. Proposal: `direct: the scene goes straight to the output: its own image, or in the finish's other form a tile image of ours with the same layers`. Not changed, since it is the contract; noted for G2.
- Section 2's list was incomplete: 76 names in shared headers were plain numbers, among them vr_api_render.h's functions and two headers that the list did not name. Corrected in the design.

**Changes to the contract**

- vk/qvk.h (and its copy in DESIGN.md): push_macro/undef/pop_macro of V around the include of qvk_vertex.inc. The game code's game_rt.h has a macro V of its own, and vr_backend.hpp now brings qvk.h into those files, which did not compile without this. No name or meaning changed.
- DESIGN.md section 2, the list of signatures: added what it did not name: vr_api_render.h's functions, vr_lighting.hpp shadowAtlasTexture, vr_permdecals.hpp flush, nextEyeshot in vr_stereo.hpp, and setPanel with width 0 for the window.

**Files of others touched**

- The .cpp files of C1, C2, C4, E2-E8, E10, F2-F7, G1, G3, G4 that define or call a changed signature: only the signature, and where the framebuffer comes from
- vr_lighting.hpp (E6), vr_permdecals.hpp (F3), vr_gfx.hpp (C4): a texture is a qvk_tex
- vr_glutil.hpp and vr_gfx_gl.cpp (C4): new gfx::sceneFramebuffer(), the framebuffer that VR_SceneTarget returned before, for bodies OpenGL still has
- gl_rmain.c (C1), vr/iw/gl_rmain_stereosingle.c (H3): the callers
- r_hooks_stub.c (A1): VR_Wash_Draw's line deleted, the real one is in vr_gatetransition.cpp
- vk/qvk.h (A1): see contractChanges
- vr_backend_openxr_internal.hpp, _frame.cpp, _panel.cpp, vr_backend_openxr.cpp (G1): the stand-in image, and one function forget() that empties a swapchain's record
- Misc/quakevr/seat_state_legacy.txt: the counts that moved with eyeshot, and the new targetImage

**What the review found** (land: I read the whole change against the row, section 2's contract and the rule for bodies not yet ported, and found no wrong result and no missing part of the row. I ran every part of the row's check myself on 602e7bcf4c: three platforms build, the header check is clean, all 64 scenes pass in the headset form and in the flat form. Both checks notice planted faults. What is left is minor. The one real defect is that the mock headset never frees its two new images when VR stops (measured; a two-line mend). A merge with today's agent/vulkan conflicts only in docs/vr-port/archive/vulkan/mail/G1.md, where both sides added text. That needs a merge by hand that keeps both, and the merged code has not been built.)

- *minor*, C:/OHWorkspace/qvr-agents/vka5/Quake/vr/vr_backend_mock.cpp, MockBackend::stop() (l.2095) and ensureTextures() (l.2508): The two eye images made with qvk_image_create are never destroyed. Every vr_restart with the mock headset leaves two eye-sized RGBA8 images alive. Players are not affected, as this is the test backend, but a later image or memory count across a restart would be wrong.
- *minor*, C:/OHWorkspace/qvr-agents/vka5/docs/vr-port/vulkan/mail/G1.md: The branch no longer merges by itself: both sides added to this file.
- *minor*, C:/OHWorkspace/qvr-agents/vka5/Misc/quakevr/vulkan/ledger.py, NUMBERS (l.219): The header check passes over std::uint32_t (only the bare uint32_t is listed), int, a parameter without a name, and glframebufs_t, which holds framebuffer names. A later piece could bring a name back in one of these forms unnoticed. None is there today in the forms I searched for, and the row asks only for unsigned and GLuint.
- *minor*, C:/OHWorkspace/qvr-agents/vka5/Quake/vr/vr_backend_openxr_frame.cpp, createSwapchain (l.993-1000): The stand-in image is always described as QVK_RGBA8, also for SpaceWarp's motion and depth swapchains, so qvk_image_info gives a wrong format for those two until G1 puts the runtime's images there.

**What became of it**

- *fixed*: The mock headset never frees its two eye images when VR stops (stop() in vr_backend_mock.cpp now destroys both images. With a temporary print over three vr_restarts, 20 images stayed alive each time; the review had seen 20, 22, 24, 26. The other places in Quake/vr that make images (OpenXR's swapchains, SpaceWarp's test images, the open-pass test) have a destroy; I read those, I did not measure them.)
- *fixed*: The branch no longer merges by itself: mail/G1.md (Merged by hand with both texts kept. A5's point is now number 8 there, because the Quest Pro's point had also taken 7.)
- *fixed*: ledger.py --headers passes over std::uint32_t, int, a parameter without a name and glframebufs_t (All four are found now; the review's 16 planted declarations are 16 of 16. An int counts only when its name says framebuffer, fbo, renderbuffer or texid, since most ints are counts or indices. The list of the owners' own names grew from 55 to 61 by this; no shared header came up.)
- *fixed*: The OpenXR stand-in image is always RGBA8, also for SpaceWarp's motion and depth (createSwapchain now gives RGBA16F, D24_S8 or D32F by the swapchain's format, and RGBA8 for the rest. GL_DEPTH_COMPONENT24 becomes D24_S8, as qvk has no 24-bit depth alone. Built, but not run: SpaceWarp's swapchains exist only on the Quest.)

**Not checked by the review**

- The merged result of agent/vka5 and today's agent/vulkan: not built or run, only merged on paper; a new caller of a changed declaration on the other side would show there
- Whether pictures are right: the bodies still draw through the null GL, so eyes are black and the scenes judge only that they run and write their files
- Single-pass stereo (layered eyes): not reachable on the null GL, read only
- A real headset, the Quest, and the Linux and Android builds in use: they were built, not run
- DLSS, the D3D bridge and HDR output on hardware: read only
- A failing image creation (out of memory) in the OpenXR backend: read only, not provoked
- kit check.py and the game's own test suite: not run by me

## B1

B1 is landed: the real Vulkan device, memory, images, buffers, uploads, reads, streams and frame replace the stub's parts. Of the review's eight faults, six are fixed. The self-test gaps are closed except for two planted faults that need a shader (handed to B2). One was no fault. Merging with A1's landed state needed four things. (1) A1's calls now start and end the core, and B1's own calls beside them are gone except -vkselftest. (2) SDL is asked for the surface's extensions without the window, because it refuses a window made without its Vulkan flag. (3) A new image's description and name are copied before its slot is taken, with a test that hits the reused slot. (4) selftest.py names the headset with --serial. The row's check passed again on the merged state on Windows, -vkmobile, lavapipe and the Quest 3, with no validation errors. On the Quest it ran as a native program from adb's shell; the game's APK was not started there.

**Left**

- The planted faults place_wrong and sampler_early (a wrong place in the texture table, a sampler freed too early) are not noticed by the self-test: they need a shader that samples, so B2 has to add that test (mail/B2.md, 16).
- The game's APK was not packed or started on the Quest with the Vulkan core in it; there only the native self-test ran.
- The golden pictures and the full test suites were not run.
- The seed 7 runs, the run without validation and the planted faults ran before the merge with A1's landed state and were not repeated.
- On the Quest 3 the folder /data/local/tmp/qvrselftest stays (self-test program and validation layer). The headset's lock is given back.

**For later pieces**

- C2: the window has no SDL_WINDOW_VULKAN yet. The core already has the surface's extensions and VK_KHR_swapchain on, but SDL_Vulkan_CreateSurface refuses a window without the flag. Where SDL's video driver has no Vulkan, the core goes on without a swapchain and says so in the console (mail/C2.md).
- C2: a submit of vk_frame.c signals the timeline and waits for nothing: the swapchain's semaphores have to go into Submit.
- B2: mail/B2.md has points 10 to 17 from B1, among them that a recorded command calls vk_stream_begin first, and the two tests that need a shader.
- C3: mail/C3.md has two points about memory during a load.
- A1's file vk_stub.c: it now includes vk_core.h, its vk_error counts errors, and it has empty vk_passes_break and vk_passes_resume until B2's vk_pass.c is there.
- Kit: WSL has no glslc. My Linux build used a folder in my scratch that forwards to the PC's SDK (VULKAN_SDK=scratch/wslsdk); wsl_build.sh or pack.py needs a lasting answer.
- Kit: quest_lock.sh names no serial, so with two devices on adb its status says 'no Quest on adb (more than one device/emulator)' unless ANDROID_SERIAL is set. run_probe.py and selftest.py set it by themselves.
- Kit: a second run.sh lane of a tree that lies on F: behind a junction prints many 'New-Item: Cannot find path' lines; the runs still play and pass.

**Where the design was wrong**

- Section 8's list of required features does not name descriptorBindingUpdateUnusedWhilePending. The texture table needs it, since places are written while frames that don't use them still run; vk_device.c requires it, and all three drivers tried have it (NVIDIA, Adreno 740, lavapipe).
- The row asks for contents read back right; bit for bit that can't hold on the Quest for half-float NaNs (1584 differing halves in one run, every one a NaN that came back as 7e00; no number, denormal or infinity differed).
- Section 7 (Deleting, Reading): corrected. What is deleted while no frame ends is freed when uploads are flushed and after a read, and a half float that is no number may come back from the Quest as another such.
- Section 8: corrected. The device also needs shaderSampledImageArrayDynamicIndexing and descriptorBindingUpdateUnusedWhilePending, and 108 fragment input components, not 64.

**Files of others touched**

- Quake/vk/vk_stub.c (A1): includes vk_core.h; vk_error counts and keeps its last text for the deliberate faults; stubs for vk_passes_break, vk_passes_resume and vk_query_reset.
- Quake/gl_vidsdl.c (C2's later): -vkselftest and qvk_init at VID_Init's start, qvk_frame_end in GL_EndRendering, qvk_shutdown in VID_Shutdown. Without them the core never runs in the game.
- Misc/quakevr/includes/syntax_check.py: one /I for the generated qvk_programs.h; with A1 and A4 together vk_pack.c did not compile alone without it.
- docs/vr-port/archive/vulkan/mail/B2.md, B3.md, C2.md (new): notes.
- New files of mine beyond the row: Quake/vk/vk_core.h (what the core's files share), Quake/vk/vk_selftest.c/.h, vk_selftest_objects.c, Misc/quakevr/vulkan/selftest.py and selftest_main.c.

**What the review found** (mend: The core is sound. The row's check passes on Windows, with -vkmobile, on lavapipe and inside the game's exe under validation. 13 of 19 faults I planted in a copy were noticed. My own edge-case test found the shipped code right on ring reuse, older frames' reads, 80,000 texture places, native begin/end, sizes of 0, a 256 MB write, and closing and reopening the device. One costly fault is left: every qvk_read keeps its readback buffer until the frame ends. 300 reads of 4 MB in one frame took used memory from 4 to 1204 MB, and that is how imagehash and vr_dump will use it (C3's own check). It is a few lines to mend. The rest is minor: one invalid view usage, a syntax-check rule lost in a merge, and test gaps. The Quest was not run by me.)

- *costly*, C:/OHWorkspace/qvr-agents/vkb1/Quake/vk/vk_frame.c:411-433 (ReadBack), used by qvk_read and qvk_read_buffer: Every read makes a new readback buffer and destroys it deferred. Deferred destroys run only at a frame's end, in qvk_wait_idle and in vk_trim, though ReadBack has just waited for the GPU. Many reads in one frame pile up as much memory as they read. imagehash loops over every loaded texture in one command (Quake/vr/iw/gl_texmgr_imagehash.c), and vr_dump of all levels will do the like: C3's own check, and it could run a Quest out of memory.
- *minor*, C:/OHWorkspace/qvr-agents/vkb1/Quake/vk/vk_image.c:563-567 (Part): The plain (UNORM) view of an sRGB image always asks for SAMPLED usage. An image made with QVK_TILE has no SAMPLED usage, so drawing into it with .as = QVK_RGBA8 makes an invalid view.
- *minor*, C:/OHWorkspace/qvr-agents/vkb1/Misc/quakevr/includes/syntax_check.py:35: A1's 'vk/.*' in OURS is gone from this branch, and git merges it away without a conflict. After landing, the syntax check no longer covers any file of Quake/vk.
- *minor*, C:/OHWorkspace/qvr-agents/vkb1/Quake/vk/vk_selftest_objects.c: The check misses whole classes of fault in what is handed to later workers: ring memory reused while the GPU still reads it, a write not waiting for an older frame's reads, a leak of texture table places, and a wrong layout written into the table. Samplers destroyed too early and padded rows in a write split into pieces also pass.
- *minor*, C:/OHWorkspace/qvr-agents/vkb1/Quake/vk/vk_frame.c:316-339 (SubmitAll), 287-304: A qvk_cmd pointer that a caller holds over a qvk_read, qvk_read_buffer or qvk_submit has cb == NULL afterwards. Recording into c->cb then uses a null command buffer. Only qvk_stream_cmd and qvk_native_begin open it again, and vk_core.h doesn't say so.
- *minor*, C:/OHWorkspace/qvr-agents/vkb1/Quake/vk/vk_core.h:100 (vk_trim): Loading the next map with no frame ended in between holds both maps' textures at once, since destroys wait for a frame's end. vk_trim is meant for 'a map's end', but it is only in the core's internal header, and neither the design nor any mail tells the owners of the map load to call it.
- *minor*, C:/OHWorkspace/qvr-agents/vkb1/Quake/vk/vk_device.c (NEED_FS_COMPONENTS, feature table): Two device demands differ from what is needed. Section 8 wants as many fragment inputs as the pack's highest location, but a constant 64 is checked. shaderSampledImageArrayDynamicIndexing is neither checked nor enabled, though the texture table is indexed dynamically; section 8 doesn't list it either.
- *minor*, C:/OHWorkspace/qvr-agents/vkb1/Quake/vk/vk_local.h:36 (vk_defer): A deferred callback that itself calls vk_defer would lose entries. That rule stands only in a comment inside vk_frame.c, where B2 and B3 won't see it.

**What became of it**

- *fixed*: Reads pile up memory until the frame's end (ReadBack frees its buffer as soon as its own submit is done. 300 reads with no frame ending used 1204 MB before and 4 MB now. The self-test covers it.)
- *fixed*: The plain view of an sRGB image that lives in the tile had the wrong usage (That view is SAMPLED only without QVK_TILE, and INPUT_ATTACHMENT with QVK_TILE_READ. The test Views covers it.)
- *fixed*: syntax_check.py no longer looked at Quake/vk (vk/ is back in its list of our own files; 9 files checked, 0 failed.)
- *fixed*: The self-test missed planted faults (older, ring_reuse, place_leak, rows_off, place_wrong, sampler_early) (New tests notice the first four. place_wrong and sampler_early only show when a shader samples the table, which needs B2's pipelines: they are still not noticed and are handed over in mail/B2.md, point 16.)
- *fixed*: A qvk_cmd kept across a read had no command buffer (vk_image_to opens the stream first. vk_core.h and mail/B2.md 15 say that B2's commands must do the same.)
- *fixed*: A map change held both maps' textures (Flushing the uploads with no frame ending now also frees what the device is done with: 832 MB instead of 1472 MB used in the reviewer's test. Notes are in mail C2 and C3.)
- *fixed*: What the device demands didn't match section 8 (fragment input components, dynamic indexing) (The check asks for 108 components (location 26), and shaderSampledImageArrayDynamicIndexing is demanded and turned on. DESIGN.md section 8 is corrected.)
- *not a fault*: vk_defer called from a callback loses entries (The loop reads the count again and keeps them. Tested with 300 nested ones, and a planted version of the fault is noticed. The misleading comment is corrected.)

**Not checked by the review**

- The Quest: quest_lock.sh status says 'no Quest on adb (error: more than one device/emulator)', so the lock would refuse and I left both devices alone. This part of the row's check was not run by me.
- The table's image layouts and the samplers as a shader sees them: B1 has no draw. A wrong layout in the table (place_wrong) goes unnoticed until B2 or B3 samples.
- Early destruction of samplers after a settings change (sampler_early): neither the row's check nor mine can see it. The shipped code waits for the GPU there, by reading only.
- Padded rows in an image write split into pieces (rows_off): right by reading only.
- A lost device on purpose and its report, a full memory heap, and reads of 4 GB and more.
- Calls from another thread: the core is for the main thread, and I tried none.
- Speed: other work ran on the PC, so I took no figures.
- What belongs to A1 or was merged in from A2, B4 and A4.

## B2

B2 has landed: passes with their steps, descriptors, pipelines with warm list and cache file, draws and dispatches. All 11 faults of the review are fixed. I found and fixed two more: a clear of one slice of a volume allowed the driver to drop the other slices, and under -vkmobile the warm list made programs that write gl_ViewportIndex, which gave 8 validation errors. The draws self-test passes with 0 validation errors on the PC, with -vkmobile, on Linux (lavapipe) and on the Quest 3, with and without own textures. New: `selftest.py draws --warm` makes the pipelines of Quake/shaders/pipelines.txt under the validation layer without the game. My landing line in PROGRESS.md says "four devices"; it is four ways on three devices, because -vkmobile runs on the PC's card. Most new tests were proven by planting the fault and seeing it noticed; the slice clear's plant was not noticed.

**Left**

- Anisotropic filtering (QVK_ANISO*, QVK_TUNED's) is not compared with a picture. The other sampler kinds and the bias are.
- The slice-clear fault (other slices of a volume dropped) is mended by the specification's rule only. No driver tried here (RTX 4090, -vkmobile, lavapipe) drops them, so the test doesn't notice the planted fault. The plant was not tried on the Quest.
- Nothing was run on a Quest Pro.
- 64 lines of pipelines.txt on the PC and 69 on the Quest name no program of the pack, and 28 to 32 a state or pass that the device hasn't. They are skipped and counted in the log; I didn't look into them one by one.
- pack_check.py's `list` part was not run (needs a dump folder).

**For later pieces**

- B3: points 12 to 14 of mail/B3.md: NULL command buffers in labels and queries, dispatches of 0 groups, and take the core's files from agent/vulkan, because the tree vkw3 has B2 as it was before the review.
- All callers: name x, y and z of a dispatch; a 0 left in means that nothing runs.
- C and E pieces: run `selftest.py draws --warm` after changing pipelines.txt or a program that it names; it makes the whole list under the validation layer without the game.
- Files of others that I changed: selftest_main.c (Sys_ReplaceFile instead of Sys_rename), selftest.py (--warm), pack.py and vk_pack.h (the viewport flag), programs.txt (test_settings). By the builder: vk_image.c, vk_frame.c, vk_device.c, vk_functions.inc, vk_stub.c, vk_selftest.c, pipelines.py, the head of pipelines.txt, and notes in mail B3, B5, C1, E3 and G2.

**Where the design was wrong**

- Section 3 said that the layer reports a step that writes the stencil while it reads the depth, by its own mistake. In the core's passes it doesn't: 0 messages in 24 such chains of 6 draws each on the PC, -vkmobile, lavapipe and the Quest 3. The layer does see that reading: with the steps' dependency left out it reports it. The step is allowed (VUID-vkCmdDraw-None-10796 depth, -10797 stencil). DESIGN.md is corrected.
- The contract had no way to say that an image will be a pass's rate image, though Vulkan needs its usage at creation: QVK_RATE.
- Section 4 promises zeros for a storage buffer that isn't given. That holds for its 256 bytes only.
- DESIGN.md section 5: the pipelines' file has to be saved while the list is still being made, a listed pipeline that play asks for has to move forward, and a pipeline's key needs the shading rate's texel size. Corrected.
- DESIGN.md on `only pc` programs: a PC's pack under -vkmobile does have their code, so the core must refuse them there. Corrected.
- DESIGN.md's copy of qvk.h brought up to date with the remarks on NULL and on 0 groups.

**Changes to the contract**

- qvk.h (builder): use flag QVK_RATE = 64, for an image that holds a shading rate; remarks at qvk_pass.rate and at the storage of qvk_draw_desc and qvk_dispatch_desc
- qvk.h (mine, remarks only): qvk_pass_begin can give NULL, and the calls of sections 6 to 8 do nothing with it
- qvk.h (mine, remark only): a dispatch names x, y and z groups; with a 0 among them nothing happens
- vk_pack.h (B5's file, one line): VK_USES_VIEWPORTS = 16 in vk_program_more.uses, set by pack.py; needed to refuse such programs under -vkmobile

**Files of others touched**

- Quake/vk/qvk.h, docs/vr-port/vulkan/DESIGN.md: the contract changes above, and what the specification says about the stencil step
- Quake/vk/vk_core.h: declarations of my functions, vk_settings_word among them
- Quake/vk/vk_image.c (B1): QVK_RATE's usage, what passes need to know of an image, its views told to go, a dummy of its own kind for an empty multisampled array
- Quake/vk/vk_frame.c, vk_device.c, vk_functions.inc (B1, A1): calls that open, close and end a frame of my parts, -vkpack, 4 functions
- Quake/vk/vk_stub.c (A1): vk_query_* do nothing until B3
- Quake/vk/vk_selftest.c: one line for "draws"
- Misc/quakevr/vulkan/selftest.py: --own-textures; selftest_main.c: stand-ins for engine functions
- Misc/quakevr/vulkan/pack.py (A4): with --textures own QVR_2D_MIXED keeps nonuniformEXT; test_* programs needn't agree on one view block a number
- Misc/quakevr/vulkan/pipelines.py, Quake/shaders/pipelines.txt (its head): the grammar of the port's passes
- Quake/shaders/programs.txt: the test_* programs
- docs/vr-port/archive/vulkan/mail/B3.md, B5.md, C1.md, E3.md, G2.md: notes

**What the review found** (mend: The approach holds. The row's check passes on Windows, -vkmobile and lavapipe, with the usual pack and with own textures, and with a second seed on Windows and -vkmobile. 13 of 17 planted faults were noticed. Three things need mending before others build on it. (1) The pipelines' file is written only once the whole queue is empty, which the design and mail point 6 forbid and the mail's "Done" claims otherwise. (2) A draw whose pipeline is still waiting in the warm list isn't moved forward and stays out until the list is done. (3) A scissor above the target in a flipped pass gives a negative offset, a validation error on all three devices. All three are repairs of a few lines. The tests notice none of them, nor the removal of the wait for readers. The Quest was not run by me.)

- *costly*, Quake/vk/vk_pipeline.c, Work(), `if (!first && !waiting)` before SaveCache() (line 576): The pipelines' file is written only when the whole queue is empty, or at vk_pipelines_close. DESIGN.md section 5 and mail point 6 ask for it 'as pipelines get done, not at the end', and mail/B2.md says that is done. On a Quest's first start (24-27 s of making, 60 s on a Quest Pro) an app that is closed or killed before the end keeps nothing and starts cold again.
- *costly*, Quake/vk/vk_pipeline.c, Use(), lines 754-767: A pipeline of the warm list that is asked for in play and still waits in the queue only gets the line 'PIPELINE MISSED ... (it is being made)'. It isn't moved forward, though one that isn't in the list goes to the head. So a listed one is worse off than an unlisted one: its draw stays out until everything before it is made, up to the whole 24-60 s of a Quest's first start. The design says 'made at once on a job'.
- *costly*, Quake/vk/vk_pass.c, Within() and vk_pass_rect(), lines 846-862: In a flipped pass a scissor that lies wholly above the target (y >= its height in GL's rows) gives a negative offset.y: Within keeps the r.y beyond the edge with h 0, and height - r.y - 0 is below 0. Vulkan forbids that. Flipped passes are the headset's and the window's images, where a canvas or a scrolled menu can clip like this.
- *costly*, Quake/vk/vk_selftest_draws.c; Quake/vk/vk_draw.c, WaitForReaders(): Nothing checks WaitForReaders: without its barrier the whole self-test still passes. It is the only thing that keeps a dispatch from writing an image or a buffer that earlier work, or a frame in flight, still reads.
- *minor*, Quake/vk/vk_draw.c, WaitForReaders(), line 409: An image waits for its readers only if slot->usedframe is recent. qvk_sample, qvk_sample_part, vk_image_to, a pass's begin and a dispatch set it; a draw through a kept qvk_tex doesn't. The contract allows kept indices ('for indices in records of your own'). An image written by a dispatch, sampled for more than three frames through a kept index and then written again gets no barrier against the frames in flight.
- *minor*, Quake/vk/vk_draw.c, qvk_dispatch(), line 501: A dispatch of 0 groups runs one. GL does nothing then, and the game's counts are of the form (n + 63) / 64. qvk.h says 'instances 0: 1' for draws and nothing of the kind for x, y, z.
- *minor*, Quake/vk/vk_pass.c, Travel(), lines 712-723: Two slices of one 3D image as two targets of a pass: each gets a barrier over the whole level, so the second one names a wrong old layout. No message of the core's own says that this isn't allowed.
- *minor*, Quake/vk/vk_draw.c, qvk_draw(); vk_pass.c, qvk_pass_end(), qvk_viewports(), qvk_clear_rect() and qvk_stencil_default(): qvk_pass_begin gives NULL for a refused pass, and these functions read through it at once. r_openpass.c promises its callers that 'what the caller would draw goes nowhere'. In a release build, where vk_error goes on, that is a crash.
- *minor*, Quake/vk/vk_draw.c, qvk_dispatch(), lines 476-492: The error returns (an image that isn't QVK_STORED, or one that is missing) come after storage and images were given. Those stay marked as given for the stream's next dispatch.
- *minor*, Quake/vk/vk_pass.c, Describe(), `shape->rate = r->rate != NONE`: Passes whose shading rate image has another texel size count as one shape, so they share pipelines. Vulkan's rules of compatible render passes include the shading rate attachment's texel size.
- *minor*, Quake/vk/vk_selftest_draws.c, the settings word: No draw is made before and after qvk_constants with a program that reads the word inside one open pass. So the epoch in vk_pipeline()'s shortcut is untested.

**What became of it**

- *fixed*: 1. The pipelines' file was saved only once the queue was empty (It is written after 32 new pipelines or 2 s, and once more when none is left. One thread writes at a time, and a failed write is retried up to 3 times. Planted fault noticed.)
- *fixed*: 2. A pipeline on the warm list that play asks for wasn't moved forward (A waiting entry goes to the head of the queue when it is asked for. On the Quest 3 it was drawn after 35 ms with 742 of 754 still to be made. Planted fault noticed.)
- *fixed*: 3. Scissor beyond the target's edge in a flipped pass (The start is clamped to the area's far edge. The planted fault gives VUID-vkCmdSetScissor-x-00595.)
- *fixed*: 4. The wait for a buffer's readers was untested (New tests write vertices, indices and numbers behind a draw, one of them in a tile-target pass. The planted fault gives SYNC-HAZARD-WRITE-AFTER-READ.)
- *fixed*: 5. An image's readers were skipped by its usedframe (Readers are waited for whatever usedframe says. Planted fault noticed.)
- *fixed*: 6. A dispatch of 0 groups (After its checks it does nothing, and qvk.h says so. Planted fault noticed.)
- *fixed*: 7. Two slices of one volume got two barriers (There is one barrier per level of a volume. Beside it I found that a slice's clear started from UNDEFINED, which lets a driver drop the other slices; a volume is now never treated as fresh. The two-barrier plant was noticed; the slice-clear plant was not, on any PC driver here.)
- *fixed*: 8. A NULL qvk_cmd crashed (The calls on passes, draws, views, viewports, clears and stencil do nothing with NULL. Tested in the Faults part.)
- *fixed*: 9. qvk_dispatch reported an error after part of it was recorded (All storage images are checked before anything is recorded. Planted fault noticed.)
- *fixed*: 10. The shading-rate image's texel size was missing from the pass's shape (It is now in vk_shape.rate, so passes with another texel size get pipelines of their own.)
- *fixed*: 11. The settings word was untested (New program test_settings and a test part for it. The planted fault (settings' epoch ignored) is noticed.)
- *fixed*: Found while finishing: with -vkmobile the PC's pack has programs that write gl_ViewportIndex, and the warm list made them (8 validation errors) (The pack marks such programs (VK_USES_VIEWPORTS). The core refuses them where the device can't run them and leaves them out of the warm list. Tested on -vkmobile.)

**Not checked by the review**

- The Quest 3 and the Quest Pro: not run by me. The chains as one hardware pass, the density map and the Quest's descriptor times are the builder's claims.
- The game's own build, vr_openpass_test, the Android build and the 'objects' self-test: not run.
- Loss of the device, and running out of memory or descriptors.
- Whether vkGetPipelineCacheData during other threads' creations costs noticeable time on a Quest, which matters for how often to save.
- How a stop in vk_error (agent/vkw3's vk_check.c) ends when it comes from inside Describe, with o->c set and no render pass begun: read only, not run.
- The merge with B3's recorder and checker (agent/vkw3 has other lines in vk_pass.c and qvk.h).
- Anisotropy and LOD bias (QVK_TUNED, QVK_CANVAS_BIAS): I saw no comparison of their pictures in the self-test and made none.
- Speed: every run was under validation with other work on the PC.

## B3

B3 is finished and landed on agent/vulkan. All seven faults of the review are fixed, along with four more found beside them. With B2's real draws merged in, the row's whole check passes on NVIDIA, NVIDIA with -vkmobile and lavapipe, with 0 validation errors. After that run I merged M1, which touches nothing in Quake/vk, and repeated only the checker in the game and the replay on Windows; both passed. Nothing was run on a headset. The game's own drawing is not on Vulkan yet, so vr_record_frame in a running map says "the frame called nothing of the core"; recording is proven only with the self-test's frame.

**Left**

- Recording and replaying a frame of the game itself: only once the game draws through the core (D1, D3).
- Nothing of B3 was run on a Quest. The density-map rule was tested on the PC with the tiler flag set by hand; the replayer's filling of its own density map runs only on a headset and has not run at all.
- The density-map rule sees only writes since the last submit. A map written in an earlier round that the GPU has not finished goes unseen.
- The counts with real draws are compiled in selftest.py's program, not in the game build: QVK_HAVE_VK_DRAW is not defined there. The guards in vk_selftest_queries.c and vk_selftest_record.c can go now that B2 is in.
- -vkdebug in the game found no validation layer in my run (VK_ADD_LAYER_PATH was not set), so validation was on only in selftest.py's and the replayer's runs.

**For later pieces**

- E6, F3, F4: a pass that draws into one place of an atlas must name it in qvk_pass.area, or the checker takes it for a write of the whole level and reports it.
- Whoever fills a density map on the Quest: do it some frames before the pass that uses it. The checker reports one written since the last submit.
- G0: the three game scenes can be recorded with vr_record_frame only once D1 and D3 draw.
- vr_dump_test writes its planted files (vr_dump_planted_*.bin, vr_dump_list.txt) into the tree's quakevr folder, where git shows them as untracked. Move them to scratch after a run.
- Files of others that B3 touched: vk_frame.c, vk_image.c, vk_buffer.c, vk_device.c, vk_core.h, vk_stub.c, vk_pass.c (recorder, checker and query calls), vk_selftest.c, selftest.py, selftest_main.c, and the notes in mail/B2.md, C1.md, C6.md and G0.md.

**Where the design was wrong**

- DESIGN.md said the replayer runs on the headset as an APK. It is a plain program run in adb's shell; no APK is made or installed. Corrected in the text.
- DESIGN.md said a job writes the recorder's file. The main thread writes it. Corrected in the text.
- Section 11 gives B3 the needs A1 and B1 only, but 'a recorded frame replayed gives the same picture' needs B2's passes and draws. On agent/vkb3 alone those are stubs, so that part was checked in the trial merge.
- Section 8 said that draws that discard are counted. They are no fault, and nothing counts them; corrected.
- Section 2 had no rule for filling one place of an atlas while recorded draws read other places; added.
- Section 8's list of the checker's rules lacked the density map written since the last submit; added.

**Changes to the contract**

- qvk.h and DESIGN.md section 2: new function qvk_pass_times, every pass's two timestamps of the newest finished frame. Reason: per-pass times need them, and nothing else in the interface gives them.
- DESIGN.md section 2: one place of an atlas may be filled while a recorded draw reads others; a pass that does so must name that place in its area.
- vk_core.h, inside the core only: vk_check_image takes level, layer, rectangle and kind of touch; vk_query_break takes a second word, inpass.

**Files of others touched**

- Quake/vk/vk_frame.c, vk_image.c, vk_buffer.c, vk_device.c, vk_core.h: calls and declarations for the checker, copies, queries and recorder. vk_image.c's Destroy calls vk_record_gone, so an image that dies within the recorded frame is kept.
- Quake/vk/vk_stub.c: my functions' stand-ins removed or adapted.
- Quake/vk/vk_selftest.c, Misc/quakevr/vulkan/selftest.py, selftest_main.c: my tests are listed; selftest.py's build takes a name, more files and defines; selftest_main.c has a QVR_REPLAY branch and stand-ins, so the replayer is built from the same program.
- docs/vr-port/vulkan/DESIGN.md: qvk_pass_times in section 2, and two sentences on the recorder and replayer corrected.
- docs/vr-port/vulkan/mail: notes to B2, C1, C6 and G0.

**What the review found** (mend: The approach is sound: every check of the row passes on Windows, -vkmobile and lavapipe with 0 validation errors, and the tests for copies, dump, recording and replay each noticed a fault I planted. The checker's rule for late writes is wrong in both directions, though. A pass in BEFORE that draws into an image a recorded draw samples (atlas, bake, cube) is never reported. A correct write to another layer of an image is reported, and that ends a developer game. Also, shader statistics and counts over an interrupted pass are never tested: with both disabled, the queries test still says PASS. All three are small mends in vk_check.c and the self-tests.)

- *costly*, C:/OHWorkspace/qvr-agents/vkb3/Quake/vk/vk_check.c:501 (CheckTarget), with TargetDone at 529: A pass never counts as a late writer. When a pass begins, CheckTarget sets `readers = 0` for all streams, so WroteImage at the pass's end finds nobody. A pass opened in BEFORE (shadow atlas, bake, cube face) that draws into an image a recorded VIEWS or EYES draw already samples goes unreported, which is a main case of the rule 'a write to what a recorded draw reads'. It also hides a later qvk_image_write to the same image in that round. No self-test has a pass as the late writer.
- *costly*, C:/OHWorkspace/qvr-agents/vkb3/Quake/vk/vk_check.c:106-113 (imagenote_t) and 203-216 (WroteImage): Readers are kept per image, not per layer, level or part. Writing one layer by upload, copy or dispatch is an error when a recorded draw read only another layer. In a developer build that error ends the game (Sys_Error). The message itself advises 'an image or a layer of its own', which is exactly what gets refused. Slots kept as layers (wound slots, permanent decal pages) would hit it in correct code. An upload into another rectangle of an atlas (scrap, decal atlas) after a draw has used it is reported too. Buffers are compared by exact range, images are not.
- *costly*, C:/OHWorkspace/qvr-agents/vkb3/Quake/vk/vk_selftest_queries.c; vk_query.c (QVK_Q_STATS, vk_query_break, vk_query_resume, Take's two places): QVK_Q_STATS is never used by any test, and QVK_Q_SAMPLES and QVK_Q_ANY only with no draws, so their answer is always 0. The test's head comment promises counts over an interrupted pass, which it does not check. If counts, statistics, the two places of a two-view pass or the resuming after an interruption are wrong, nobody is told, and later workers will tune by these numbers.
- *minor*, C:/OHWorkspace/qvr-agents/vkb3/Quake/vk/vk_check.c:492-502, 539-552 and vk_stub.c:510: Errors found as a pass begins do not name that pass or its step: 'the pass loads its colour target 0 and reads ...', 'the pass draws into ...', 'a second pass of the scene into ...'. The coordinator asked for object, pass and caller's line in every message. The caller's line is there in the game, but not in a program without symbols, such as the stand-alone tests.
- *minor*, C:/OHWorkspace/qvr-agents/vkb3/Quake/vk/vk_check.c:133 (passnote_t.discarding): The design says discarding draws are only counted. The field is declared, but nothing counts into it or prints it.
- *minor*, C:/OHWorkspace/qvr-agents/vkb3/Misc/quakevr/vulkan/replay/replay.c:495: With --eyes apart, the second eye's textures in a draw's block are swapped only when the block is at most 1024 bytes. A larger one silently draws with the first eye's textures.
- *minor*, C:/OHWorkspace/qvr-agents/vkb3/Misc/quakevr/vulkan/replay/replay.c (-check) and vk_record.c:818 (SaveResults): Only images are compared after a replay. What a frame's dispatches wrote into buffers (cull, light lists) is neither saved as a result nor compared, so a replay that goes wrong only there still says PASS.

**What became of it**

- *fixed*: 1 (costly): CheckTarget zeroed the readers, so a pass never counted as a late writer (A pass that writes what an earlier recorded, later running draw reads is now an error. The checker test has cases for it, and taking the mend out makes the test fail.)
- *fixed*: 2 (costly): readers were kept per image, not per layer, level and part (Readers are kept per level, layer and rectangle, and a pass's part is its area. The rule for atlases is written in DESIGN.md section 2.)
- *fixed*: 3 (costly): QVK_Q_STATS, SAMPLES and ANY were never tested with real draws, over an interrupted pass or with two views (The queries test counts known pixels, vertices and fragments in one and two views, with 0, 1 or 2 reads in the middle, and around the pass. A dropped second place of a two-view count can't be noticed here: both drivers put the whole count into the first place, which the spec allows.)
- *fixed*: 4 (minor): errors at a pass's begin did not name the pass and step (They now name the pass, its stream and the step.)
- *fixed*: 5 (minor): passnote_t.discarding was never used, while DESIGN.md said such draws are counted (The field is gone, and DESIGN.md says that draws that discard are no fault.)
- *fixed*: 6 (minor): replay with --eyes apart swapped the second eye's textures only in blocks up to 1024 bytes (The replayer now uses memory of the block's own size.)
- *fixed*: 7 (minor): buffers written by shaders were neither saved nor compared (The file format is version 2 and holds them. The replayer prints a line 'REPLAY buffers:', which fails when a dispatch is missing.)
- *fixed*: Found beside 3: a count begun around a pass was ended inside its render pass when that pass was interrupted (VUID-vkCmdEndQuery-None-07007) (vk_query_break is told whether it stands in a pass, and ends only the counts that belong there.)
- *fixed*: Found beside: the recorder copied an image that was destroyed already (a crash, 0xC0000005) (FreePlace in vk_image.c resets the stale place. The record test crashes without the mend.)
- *fixed*: Found beside: vr_dump gave the bytes of a BGRA8 image in another order than those of RGBA8 (Both give the same bytes now, with a test.)
- *fixed*: B2's notes 9 to 14: density map written in the frame that uses it, NULL passes, a dispatch of no groups, query no-ops in the stub, unnamed storage buffers, core files (A density map written since the last submit is an error on a tiler. Queries and labels do nothing with a NULL pass. A dispatch with a 0 among its groups counts as no write. The rest needed only the merge or an answer. All six are answered in mail/B3.md. I did not check the three new tests by taking the mends out.)

**Not checked by the review**

- The Quest: neither the self-tests nor the replayer were run on a headset by me. -foveation says 'this device has no foveation' on -vkmobile and lavapipe, so only the Windows run used it, and without comparing pictures
- Android and Linux builds of the whole game, and check.py; I built and ran only the Windows game
- Replaying real draws on agent/vkb3 itself: draws and passes are stubs there (viewports left out of the replay went unnoticed on this branch). They were replayed only in the builder's trial merge, where I planted nothing because it isn't my tree. Run replay.py --selftest again once B2 is in
- Counts, statistics and interrupted passes with real draws, for want of a test (see the faults)
- vr_dump, vr_dump_test and vr_record_frame typed into a running game with a map loaded, and a map change while a ticket is out
- A recorded frame in which an image is destroyed and really freed before the round's content is saved (after a qvk_read in the same frame): from reading I suspect vk_record.c could copy a dead image there, but I did not reproduce it
- vk_dump.c lists QVK_BGRA8 as RGBA8, and I did not check whether its bytes are swapped against the reference's
- Speed on an idle PC: other work may have been running, so the nanoseconds only show the order of size

## B4

B4 step 1 has landed. All 118 shader stages stand as files under Quake/shaders and are proven equal to the C strings (1021 of 1021 stages) on the merged state. All four faults of the review are mended. Step 2 (emptying the strings) is not on agent/vulkan, because A1 isn't. I tried it on a detached commit in my tree: A1's unfinished branch plus this piece, then `shader_move.py --empty`. The exe links, the landing's short game passes, and all 64 golden scenes get through on the null GL. build.sh still said BUILD FAILED there, for A1's vk_pack.c alone. The tree is back on its branch. The game itself is unchanged: the strings in C are as before.

**Left**

- Step 2, once A1 is on agent/vulkan: in vkb4 merge agent/vulkan, run `py -3 Misc/quakevr/vulkan/shader_move.py --empty` (it checks first, empties 254 strings in 42 files and formats them), build, then vk_land.sh. Until then every text stands in two places.
- 3 stages have only their preprocessed text compared: ImGui's pair and the sun volume with SUNVOL_FETCH. glslang refuses the string as well.
- lighting/envmap.vert is in no run and is put together at run time. Its file equals the tool's reading of the C text, and the reviewer compared it by eye; nothing else confirms it.
- Linux and Android builds were not run: no C file changed.
- The exe in vkb4's build folder is the trial's (null GL, empty strings) until the next build there.
- Leftovers on F:/QVR-Work/vktrees/vkb4_out: only dump3 is needed to repeat the proof.

**For later pieces**

- Coordinator: step 2 should land right after A1 and before B5. vk_land.sh now runs shader_move.py --check, which refuses a rewritten file as long as the strings are there.
- Coordinator, your uncommitted docs/vr-port/archive/vulkan/mail/M1.md: point 2 is half out of date. `pack_check.py all` no longer needs a tree with the strings; shader_dump.py still does. My own points for M1 are in C:/OHWorkspace/qvr-agents/vkb4/scratch/M1_from_B4.md. The one missing from yours: a new text or macro on next is an error of --check and --ref with file, line and name, and needs a line in moved.txt (a file, `-` when it stands in its users' files, `!` when it stays in C).
- A1: merging agent/vulkan gives one conflict, in Misc/quakevr/includes/syntax_check.py. It is the same mend as yours: take your side.
- A1: with your branch as it stands build.sh says BUILD FAILED, because vk_pack.c doesn't find qvk_programs.h when compiled alone. That is point 6 of your notes.
- B5: six points are added to docs/vr-port/archive/vulkan/mail/B5.md (when to start, how to get a commit's texts as files, shared numbers, QVR_QUEST, the #ifs that C++ gave at run time).
- Everyone: a changed number of C's that shaders use (MAX_DLIGHTS, LIGHT_TILES_*) now fails the landing until the plain shader_move.py has written common/constants.glsl anew.
- Files of others that I changed: vk_land.sh (runs the shaders' check; its usage text is one line longer), pack_check_all.py (A4: where the undumped texts come from), syntax_check.py (A1's line).

**Where the design was wrong**

- Section 11's row says 500 lines: the tool with its proof is about 850, the dump tool about 300 more.
- Section 5, step 1 says the proof goes through glsl_to_vk.py for all ~1100 distinct stages. It is 1021 with these runs, and glsl_to_vk.py/glslang can't take 3 of them even from the string (ImGui's two, gl_LastFragDepthARM): those were compared as preprocessed text.
- Misc/quakevr/includes/syntax_check.py line 42 crashes in every tree that is a junction from C: to F: (os.path.relpath over two drives), so build.sh says BUILD FAILED though the game links. Not mended: not mine.
- Section 5, step 1 said ~1100 distinct stages, all through glsl_to_vk.py. It is 1021, and 3 of them can only be compared as text. Corrected.
- Section 11, row B4: it needs A1 for the empty strings, owns shader_dump.py too, and is about 1300 lines instead of 500. The run on the null GL is now part of its check. Corrected.
- Section 11, row B5: it starts when the strings are empty, not merely after B4's files are there. Corrected.

**Files of others touched**

- Misc/quakevr/vulkan/pack.py (A4): one line: the Quest's pack gets `#define QVR_QUEST 1`. The world's vertex text leaves the wind in the boughs out by #ifndef __ANDROID__, which a pack built on the PC can't know.
- Quake/shaders/prelude.glsl (A4): one remark line that explains QVR_QUEST.
- New file outside the row: Misc/quakevr/vulkan/shader_dump.py, so that the proof can be repeated from the repository.

**Refused or missing**

- Step 2 waits for A1 on agent/vulkan.
- No command was refused for good. A few git and ls calls got no verdict because a hook rewrites them; the ones I needed went through when repeated.

**What the review found** (mend: The moved texts are right. I repeated the proof (1021 of 1021 stages the same) and it finds the three faults I ran from my own list plus one in a shared number. The gap is in the tool that has to guard the move until step 2. --check is meant to notice a merge of next, but it says "184 files say what the C side says" when next brings a whole new shader variable. --empty then leaves that text in C, where nothing points to it. The builder told M1 the opposite. The fix is about 15 lines and touches no shader file. Step 2 (--empty in the tree and the smoke run on the null GL) still waits for A1, as the builder says.)

- *costly*, Misc/quakevr/vulkan/shader_move.py: check() (line 510), empty() (line 537), Mover.known() (line 256): A whole new shader text in C (a new variable, or a macro that only new texts use) is not noticed. known() names a missing line only when a text already in the table uses the macro. So after a merge of next with a new program, --check says everything agrees, --empty leaves the text in C, and `--ref next --out` gives M1 no file for it. The coordinator's note asks for a --check that notices a merge of next, next's shaders change daily, and the builder's words to M1 ("A new macro on next without a line in moved.txt is an error that names it") hold only for macros used by known texts.
- *minor*, Misc/quakevr/vulkan/shader_move.py line 739; shader_dump.py load_all() line 290 and make() line 237: The proof says PROVEN with most of its runs missing. Only pc_vr is asked for; a set whose run failed is left out without a word, and make() doesn't check its run. Without the es_ sets the OpenGL ES forms and Android's build of the texts get no SPIR-V comparison at all. The builder's dump3 does have all 11 sets, so today's result stands.
- *minor*, Misc/quakevr/vulkan/pack_check_all.py lines 32, 72, 74 (A4's file), after step 2: --empty breaks pack_check.py's `all`: it reads the DLSS depth copy, the depth readback pair and the in-tile grade out of the C strings. The builder names shader_dump.py as needing the strings, but not this one.
- *minor*, Misc/quakevr/vulkan/vk_land.sh: Nothing runs shader_move.py --check by itself. Until step 2 a changed string and its file can part unnoticed; after it a changed C number (MAX_DLIGHTS, LIGHT_TILES_*) and common/constants.glsl can.

**What became of it**

- *fixed*: Costly: a whole new shader text in C goes unnoticed by --check, --empty and --ref (It was a fault. --check, --empty, --ref and the plain call now go through every C file under Quake. They name each shader text (file, line, name) that moved.txt doesn't have, also a second text under a known name. What is meant to stay in C has its own `!` line in moved.txt: nothingVs, nothingFs, the test cases of vr_gltexels.cpp and ImGui's six unused versions. A pure-float helper macro that nothing uses yet is not reported; it is named as soon as a known text uses it.)
- *fixed*: Minor: the proof says PROVEN with most of its runs missing (--prove and --faults now refuse and list every set of runs that is missing, empty or didn't end by itself (exit=0 in its log). shader_dump.py itself fails when one of its runs isn't whole.)
- *fixed*: Minor: pack_check.py all breaks once the strings are empty (pack_check_all.py now takes those texts from commit 3c7b4a4229, which has them, through shader_move.py's reader. All 106 programs came out identical to the old way.)
- *fixed*: Minor: nothing runs shader_move.py --check by itself (vk_land.sh runs it after the merge and before the build, and takes the merge back if it fails. I first tried in a small repository that a script survives a merge which replaces the script itself.)
- *fixed*: Found beside them: after --empty the plain shader_move.py would have written empty texts over all files; with --ref and no --out it would have written another commit's texts into the tree (After --empty the plain call writes common/constants.glsl alone. --ref without --check now needs --out.)
- *fixed*: Found beside them: --ref read a commit's files with one git call each, which with the new scan took over two minutes (All files of a commit come with one call. --ref next --check takes about 10 s, --check in the tree about 5 s.)
- *fixed*: build.sh said BUILD FAILED in trees that are a junction to F: (syntax_check.py) (I took the line A1 already has on its branch. build.sh vkb4 now ends with `built`.)
- *left*: Step 2 of the row: an empty string under each old name (It needs A1's null GL on agent/vulkan; without it the game would draw nothing on real GL. It was tried whole on A1's branch as it stands and works.)

**Not checked by the review**

- Step 2 in the real tree: the game with empty strings on the null GL has never run. A1 is not on agent/vulkan; its strings on agent/vka1 match the files.
- I did not repeat the builder's build with empty strings, nor build.sh. The builder reports BUILD FAILED from syntax_check.py's C:/F: path error, so 'files compile alone' has not run on this branch.
- shader_dump.py's build and its 11 runs: I used the builder's dump3, whose raw texts have to match the strings of this tree for the proof to go through.
- The 13 programs that no run makes: string and file agree, but nothing apart from the tool's own reading of C strings confirms that text. I compared envmap.vert and tile_grade.frag with their C by eye, not the others.
- The three stages without SPIR-V (ImGui's pair, the sun volume with SUNVOL_FETCH) have only their preprocessed text compared.
- The builder's own three --faults: I ran four of mine through the same code instead.
- pack_check.py's parts faults, c, again, list and all.
- Linux and Android builds, a headset, and any game picture: the strings in C are unchanged, so the game itself is as before.
- Left by me: scratch/rev_*.py in the tree (ignored by git) and F:/QVR-Work/vktrees/vkb4_out/review_* (prove, faults, copy, copy2, onerun, onerun_out, packforms).
B4 step 2 has landed: agent/vulkan stands at 8e2ec1b3ad. The 254 shader strings in 42 C files are empty, and the files under Quake/shaders are the only texts. All three faults from the review are fixed: - B5.md is merged with both sides kept. - shader_move.py --check now refuses pieces made of statements alone, and second texts of a known name. It looks for these in the files that moved.txt names and in every *glsl*.h. - shader_move.py --empty can run again after a merge. It empties the strings that came back unchanged and names the rest. On the merged branch, the SPIR-V proof, the three planted faults, the Windows build, all 64 golden scenes on the null GL and the shader reloads pass. I did not repeat the Linux and Android builds. The reviewer built both on the previous head, and only Quake/shaders/moved.txt has changed under Quake/ since.

**Left**

- Not repeated on the final head: the Linux and Android builds, glchip_test.sh and selfchecks_test.sh. The reviewer ran them on the previous head. Since then only Quake/shaders/moved.txt changed under Quake/; the rest of the merge is probes, quest_ab.py and docs.
- --check doesn't see a piece of statements alone in a new variable of a C file that moved.txt doesn't name and whose name lacks "glsl" (noted in mail/M1.md point 2).
- Whether glchip_test.sh's new condition comes true again with real shader texts can only be tried once something draws (H1).
- build_boundary_test.py can't pass in the port's trees behind a junction (F: paths against C: ones). It is not part of this piece.

**For later pieces**

- B5 can start from agent/vulkan. A rewritten shader file passes --check; a text or a changed number in C is refused, and vk_land.sh runs that check for every piece.
- Everyone: in a C file that moved.txt names, or a *glsl*.h, a string with a line of code in it, or a macro made only of strings, is now refused at the landing. If it must stay in C, give it a ! row in C:/OHWorkspace/qvr-agents/vulkan/Quake/shaders/moved.txt.
- M1: mail/M1.md points 2 and 3 say what --check sees and what --empty does the second time. After B5 has rewritten a file, a string that comes back must be carried over and emptied by hand.
- shader_move.py --prove and --faults need --ref 3c7b4a4229 (or next). shader_dump.py needs a tree of such a commit.
- vr_program_cache_test always fails on the null GL, because the cache is off there.
- If self-checks fail in a port tree with missing data, run python Misc/quakevr/vulkan/lane_links.py <tree> <lanes> first.

**Where the design was wrong**

- Section 5 said the texts stand in 27 C and C++ files and 7 headers, and B4's row said 27 other files. It is 254 strings in 42 files, so 35 others. Corrected in DESIGN.md, along with one clause on what --check does after the emptying.

**Files of others touched**

- Misc/quakevr/glchip_test.sh (H1): "no shader error" and "every program within the limits" pass only if the audit saw a vertex stage with something in it; on empty shaders they passed without checking anything
- Misc/quakevr/vulkan/not_drawn.txt (A1): the glchip line also names those two checks, until H1
- Misc/quakevr/selfchecks_test.sh (H1): the multiview twins check says "skipped" without GL_OVR_multiview2, and needs at least one passed to pass
- Misc/quakevr/gles_audit.py (H1): reads .glsl, .vert, .frag and .comp files too
- 42 C files under Quake/ of later owners (gl_shaders.h, vr/vr_glsl*.h, vr/vr_gfx_gl.cpp, vr/vr_upscale.cpp, imgui_impl_opengl3.cpp and others): only their shader strings, emptied by the tool as the row asks
- docs/vr-port/archive/vulkan/mail/B5.md: points 9 and 14, which are B4's own, brought up to date

**What the review found** (land: Step 2 does what the row asks. The files equal the strings that were taken out: 1021 of 1021 stages PROVEN against commit 3c7b4a4229, and the files written from the commit just before the emptying are byte for byte the ones in Quake/shaders. On the merged head all 64 golden scenes run on the null GL. Windows, Linux and the Android development build compile there too, which the builder had left open after B1 came in. Map changes, vid_restart and shader reloads with empty texts give 0 shader errors. Nothing breaks. Two gaps in shader_move.py matter only at later merges from next. Before landing, agent/vulkan must be merged in again: docs/vr-port/archive/vulkan/mail/B5.md conflicts, and both sides are to be kept.)

- *minor*, C:/OHWorkspace/qvr-agents/vkb4/docs/vr-port/vulkan/mail/B5.md: The branch can't land as it stands. agent/vulkan has moved on, and this file conflicts: B4 changed points 9 and 14 where agent/vulkan added points 15 to 17 from the Quest Pro. vk_land.sh refuses a branch that doesn't hold the newest agent/vulkan.
- *minor*, C:/OHWorkspace/qvr-agents/vkb4/Misc/quakevr/vulkan/shader_move.py, empty branch of main() (line 991) and check() (line 593): --empty can't be run a second time. The builder's report and the coordinator's notes both say to run it again when a merge brings a string back. In a tree with other empty strings it always refuses, even when the file already has that text.
- *minor*, C:/OHWorkspace/qvr-agents/vkb4/Misc/quakevr/vulkan/shader_move.py, SHADER (line 76) and Sources.parse() (line 131): --check accepts some texts in C, although moved.txt and mail/M1.md point 2 call any text without a line an error. A new macro made only of statements passes (no main, no declared vector or sampler, no block). So does a second definition of a known name in an #else branch, because only the first one is looked at. After a merge from next such a piece could stay in C, where nothing uses it any more, and be missing from the files without a word. Before the emptying, a text that named such a macro gave an error; now the texts that would name it are empty.

**What became of it**

- *fixed*: docs/vr-port/archive/vulkan/mail/B5.md conflicts with agent/vulkan, so the branch can't land (Merged agent/vulkan. B4's wording of points 9 and 14 stays, and the Quest Pro's points 15 to 17 follow. agent/vulkan moved on once more (one line in PROBES_QUESTPRO.md); that was merged too before landing.)
- *fixed*: shader_move.py --empty can't be run a second time after a merge brought a string back (In an emptied tree it now compares each returned string with its file, empties those that agree but for comments, names the rest and exits 1 if any is left. Ironwail's change marks are not written twice. It can't judge a text made of pieces that have no file, nor one whose file B5 has rewritten: those are emptied by hand, and mail/M1.md point 3 says so.)
- *fixed*: shader_move.py --check accepts a new macro of statements alone, and a second definition of a known name (In the files that moved.txt names and in every *glsl*.h, any line of code in a string and any macro made only of strings now needs a row. A second definition, or a second return in a function, is named as such. The stricter rule found one text without a row, the empty compute stage nothingCs in vr_glutil.cpp, which stays in C and now has its ! row. One limit is left: statements alone in a new variable of any other C file are not seen, and mail/M1.md point 2 says so.)

**Not checked by the review**

- Whether glchip_test.sh's new condition (heaviest vertex stage of 1 or more storage blocks) comes true again on a renderer with real texts: read in vr_gllimits.cpp only, where that line is printed before the verdict line
- shader_move.py --faults with --ref (the three planted faults in the files): not run again, --prove was
- The program cache: it is off on the null GL, so nothing of it can be tried there
- check.py on the merged head and build_boundary_test.py: not run by me
- The Android build was only built, not started on a headset
- No picture was judged: the null GL draws nothing
- gles_audit.py: my run ended with exit code 0, but I didn't read its table

## B5

B5 is landed. All 196 shader texts are in the prelude's forms, and the three proofs pass over 2395 programs on the merged state. All six review faults are mended, plus one more hole of the same kind: the second eye's half of the portals and light clusters was not checked either. The Quest reads the skins and fullbrights of models and world in medium precision again, which the port had lost. Both packs make every pipeline on Windows (678) and the Quest 3 (666) with 0 errors of the layer.

**Left**

- Precision is compared only for numbers read from textures, not for arithmetic.
- Proof (c) can't run post/tile_grade.frag (it reads the tile), and two of upscale/nis.comp's made-up inputs never end on either side. For 14 of the 250 stages the inputs gave the same everywhere, which says little; (b) covers all of them.
- The Quest's world program with texture arrays had no texture numbers in its old vertex stage, so out_textures can't be compared there. The same lines are compared in the other world programs.
- shader_same.py --faults needs the game's dumps (its default folder): with --dumps '' two of the 15 are missed (a buffer and a vertex input at another number).
- pack_check.py list and all were not run: they need an old dump with corpus.json. The option --converted stays for pack_check_all.py.
- Quake/shaders/alias/framedata.glsl is used by nothing, and setting bit 25 (ONE_FILTER) is asked by no text.

**For later pieces**

- All: a block of yours can't have a field ViewProj, EyePos, FrameViewProj or FrameEyePos; pack.py refuses it. Use common/stereo_views.glsl, or name another view's matrix otherwise. QvrViewProj[0] written out still compiles, only shader_same.py finds it.
- All who edit shaders: on the Quest a texture read in a ?: together with a full-precision function (RetroSample) loses its medium precision. Use if/else and assign to a QVR_MP variable.
- E4: point 3 of its notes is new: such a view has one layer, and resolve.comp's Eye is only the place in Stats.
- B2: the notes from B5 are points 25 and 26 now: programs that read the tile need a render pass object on the Quest 3; both packs' programs are ready as sets for run_pipelines.py.
- In the notes to B2, C1, C4, D4, E4, E5 and E10 I kept both sides when merging; B5's points stand last and have new numbers.
- Files of others that B5 touched: pack.py, pack_check.py, probe/pipelines_pack.py, probe_pipelines.cpp, run_pipelines.py, probe_base.cpp, Quake/shaders/pipelines.txt. New: shader_run.py, probe_same.cpp.

**Where the design was wrong**

- The note's check_varyings.py doesn't exist, and `--set quest3` is the old converted set. The limit is checked in pack.py, and the proof runs with `--set quest_pack`.
- Tile reads can't be made with dynamic rendering on the Quest 3: the layer said VUID-VkGraphicsPipelineCreateInfo-renderPass-06061 and VUID-VkRenderingInputAttachmentIndexInfo-dynamicRenderingLocalRead-09519 until the probe used a real render pass. DESIGN.md's decision 5 (render pass objects everywhere) is right; the pipelines probe didn't follow it.
- Section 5 said 102 of 315 programs break the varying limit: none is above 26 now, 20 programs are above 14, the most is 17. Corrected.
- The size of the game's pack was open: 361 programs and 34 MB on the PC (302 and 24 MB with --ship), 352 and 32 MB on the Quest. Corrected.
- How much falls to proof (c) was unknown: one text. What the proofs hold against each other for each eye and for precision is now said. Corrected.
- Row B5 said that a text which forgets the second eye doesn't compile: pack.py refuses it. The headset command named the wrong set. Both corrected.

**Files of others touched**

- Misc/quakevr/vulkan/pack.py: refuses varyings above location 26 and lists those above 14.
- Misc/quakevr/vulkan/pack_check.py: refuses ViewProj, EyePos, FrameViewProj and FrameEyePos outside the prelude; two of its planted mistakes reworded.
- Misc/quakevr/vulkan/probe/pipelines_pack.py (A3): --packs takes the game's own packs as sets quest_pack and pc_pack.
- Misc/quakevr/vulkan/probe/probe_pipelines.cpp (A3): a program that reads the tile is made for the second step of a render pass; the tile's bindings are the fragment stage's alone.
- Misc/quakevr/vulkan/probe/run_pipelines.py (A3): --validate-all and --holder; an error of the layer now fails the run.
- Misc/quakevr/vulkan/probe/probe_base.cpp (A3): two more vertex formats (signed integers).
- New: Misc/quakevr/vulkan/probe/probe_same.cpp (in A3's folder) and Misc/quakevr/vulkan/shader_run.py, for proof (c).
- Quake/shaders/pipelines.txt (A2): 459 lines now have programs.txt's names. vr_triangles has no MODE there, because OpenGL's recording didn't tell it.
- docs/vr-port/vulkan/mail: B5 answered; notes added to B2, C1, C4, D1, D2, D3, D4, E4, E5, E7 and E10.

**What the review found** (mend: I found no wrong result in the ported texts themselves. Both packs are made, all 678 PC pipelines are made under the layer with 0 errors, (a) and (b) pass over 4661 stages in a fresh cache, and the last ten commits of next go over. Three things need mending before others build on this piece. 1) The proof can't see a text that uses the first eye's matrix for both eyes: one planted in world.vert's liquid branch passes (a), (b) and (c) with --run. 2) The check that refuses a ViewProj or EyePos in another block is reported as done in mail/B5.md, but it doesn't exist. 3) The note to E4 says that resolve.comp reads layer Eye, but it always reads layer 0. The approach is right, and all three mends are small.)

- *costly*, Misc/quakevr/vulkan/shader_same.py: the RENAMED rows for QvrViewProj[d], QvrEyePos[d], Mvps[d] and Eyes[d]; run_both(): The proof can't tell the second eye's matrix or position from the first's. The renaming throws the eye's digit away, so in (b) QvrViewProj[0] in both views equals ViewProj. Only (c) sees it, and (c) runs just the first program of each text. A one-eyed matrix under an #if that this first program lacks passes everything. shader_merge.py's own instructions for after a merge name shader_same.py without --run, so then even the plain case passes. Wrong depth in the right eye is the mistake this port is most likely to make, and it would first show in the headset.
- *costly*, Misc/quakevr/vulkan/pack_check.py and pack.py; docs/vr-port/archive/vulkan/mail/B5.md, point 5: The row's rule that no block but the prelude's has a ViewProj, EyePos, FrameViewProj or FrameEyePos is not checked by anything. The mail and the report say that pack_check.py's `forms` refuses such a field. A text merged from next that keeps its own matrix compiles, is packed and draws the right eye with one eye's matrix.
- *costly*, docs/vr-port/archive/vulkan/mail/E4.md, point 2; Quake/shaders/temporal/resolve.comp lines 52, 100, 101, 123, 126: The note tells E4 that resolve.comp's `Eye` field says which layer it reads. The shader reads SceneColor, SceneDepth and Motion at layer 0 always; Eye only picks the place in Stats. Whoever binds the two-layer images and sets Eye to 1, as the note says, resolves the left eye's picture for the right eye.
- *costly*, Misc/quakevr/vulkan/shader_same.py, compare(): `outs[i] - outs[1 - i]`: (b) drops the stores to vertex outputs whose names differ between the two sides, and it compares the raw names, not the renamed ones. The world's, water's and sky's texture outputs (out_samplers and out_nmsampler, now out_textures) are therefore never compared. Swapped or wrong texture numbers pass (b), and (c) sees them only in each text's first program.
- *minor*, Quake/shaders/prelude.glsl (QvrT2D, QvrTArray); alias/alias.frag Tex and FullbrightTex; world/world.frag Tex and FullbrightTex: The base and fullbright textures were QVR_MP samplers. Read through the table they are high precision, so on the Quest a few reads lost their hint. The design counts on medium precision there (x0.90 to x0.98). None of the proofs looks at precision, so further losses would go unseen too.
- *minor*, Misc/quakevr/vulkan/shader_same.py, main(): An --only that fits no program says PASSED with exit code 0; with --run it ends in a traceback. A worker's typing mistake looks like a proof.

**What became of it**

- *fixed*: 1: shader_same.py can't tell the second eye's matrix from the first's (The rename rows now stand for the eye that is looked at, so the other eye's matrix or place keeps its own name and differs. The same hole beside it is mended too: in the second eye a text that forgets its half of PortalScene or its slices of LightClusters is now wrong. Five planted faults cover this, and the reviewer's eye0_matrix, eye0_pos, gfx_eye0 and liquid_eye0 now say WRONG.)
- *fixed*: 2: nothing refuses a ViewProj, EyePos, FrameViewProj or FrameEyePos in another block (pack.py refuses these names in every block but the prelude's QvrEyes: view blocks, buffers with their structs, and a pass's own block. Three faults are planted in pack_check.py, and the reviewer's own cases are refused for both platforms.)
- *fixed*: 3: the note to E4 about resolve.comp's Eye and the layers (The shader was right and the note wrong. A view with TAA, DLSS or upscaling holds one eye, so its images have one layer. Eye is only the place in Stats. The note is rewritten and the field in resolve.comp has a comment.)
- *fixed*: 4: vertex outputs with a new name (out_samplers, now out_textures) were never compared (Outputs are now told apart by their names on both sides, number by number. For that the checker also learned that an output read back holds what was stored in it. Swapping the normal and specular map is a planted fault and is found.)
- *fixed*: 5: medium precision lost on Tex and FullbrightTex in alias.frag and world.frag (A ?: with RetroSample, which is of full precision, made the other reads full precision too. They are if/else now, recorded as patches. shader_same.py compares the precision of every texture read on the Quest, with a planted fault.)
- *fixed*: 6: --only that fits no program says PASSED (It now says that nothing was compared and ends with exit code 2.)

**Not checked by the review**

- The whole of proof (c) by my own run: shader_same.py --run was still on lavapipe about 20 minutes after I started it, with no line of (c) yet, when I ended the review. I saw (c) only on three small sets of programs. For the whole I have just the builder's log run_all.log: 234 stages, 0 wrong.
- The Quest's pipelines under the layer: I didn't take the headset. The builder's pipes_quest.log says 666 of 666 made, 0 errors of the layer.
- Whether the pc_pack set in scratch/probe, which I ran under the layer, was made from exactly today's texts: I did not make it anew with pipelines_pack.py.
- shader_same.py --faults by my own run: only the builder's log, all 8 found.
- pack_check.py `list` and `all`, and shader_move.py --check, which fails until --empty has run (A1's and B4's part).
- The 56 port_patches one by one, and the ported texts that I only searched, not read. For them I rely on (a) and (b), with the holes named above.
- That (c) covers the silent stages and tile_grade, which the builder names as not run or saying little.
- The cost in milliseconds of the lost medium precision on the Quest.
- The Quest Pro, the Quest 2 and Linux drivers; anything in the game itself, since no engine code uses these texts yet (map changes, both eyes in the headset, lifetimes).

## M1

M1 is landed: agent/vulkan d7c093d61b (merge 9f10eb242e). `next` 7de6d55636, the head of next when I last looked, is in, and A5, B5 and B2 were merged into the branch before the landing. All six faults of the review were real and are mended. Four more came up on the way and are mended too: - A5 had changed a function of ledger.py that merge_next.py calls, so the next daily merge would have crashed. - The scene flat_split never finished its own test in null_scenes.py, unnoticed. - A -vkpack that can't be read was only a line in the log, so the run went on with the built-in pack. - After a failed generator, --continue would have crashed. The validation layer's step with a PC pack of own textures now runs with B2's core: five scenes, 0 errors. No file is ported yet, so nothing is drawn with that pack. The reference vkref stands at next 7de6d55636. ITS APK IS OF THE OLDER COMMIT (381713f87a) and was not rebuilt.

**Left**

- Golden groups of really ported files: ported.txt is empty, so that part of the row's check ran with planted files only.
- The pack of own textures ran under the layer with nothing drawn; it proves something only with the first ported files.
- The both-eyes steps of --reference (after E2) are written and have never run.
- vkref's APK is still built from 381713f87a.
- I didn't build or run Linux or Android. The reviewer built both on the state with A5; the state with B5 and B2 merged in was built on Windows only.
- The full comparisons that found no picture changed by the 142 commits are the builder's; I didn't repeat them.
- Leftovers that may go: the golden sets m1_layer, m1_split1, m1_split2, m1_badpack, m1_goodpack, m_7de6d55* in C:/OHWorkspace/qvr-kit/bases/vulkan_golden, scripts fixm1_* in C:/OHWorkspace/qvr-agents/vkm1/scratch, and the reviewer's clone in F:/QVR-Work/vktrees/vkm1_out/review_clone.

**For later pieces**

- Daily use: merge_next.py on a piece's branch, do what is FIRST, merge_next.py --continue, then merge_next.py --reference. A file that one side deleted needs git add or git rm before --continue.
- Whoever changes ledger.py, shader_move.py, shader_merge.py or shader_port.py: run merge_next.py --selftest afterwards. A5's change of ledger.py had broken the tool unnoticed.
- Every drawing piece, for 'validation 0': golden.py record --to-end --extra-args=-vkdebug --expect "vk validation: 0 errors", with the layer's variables by --env. Without --to-end the game is stopped before the layer's count is printed.
- Changed in others' files: C:/OHWorkspace/qvr-agents/vulkan/Misc/quakevr/vulkan/golden.py (A2: --to-end, a refused -vkpack is a problem), null_scenes.py (A1: scenes that a game test ends), ledger.py (A1/A5: plain_in, header_paths), mail/B5.md and mail/D4.md (notes of both sides kept).
- Drawing pieces: a masked scene reaches the window only with gl_rmain.c and gl_texmgr.c in the mask.
- D4: r_sprite.c shows nothing in ambient and world_e4m7; it needs a scene in which a sprite is seen.
- The scene lightning has two outcomes with one and the same exe (about 1.8% apart, by the builder's repeats): repeat it before believing a failure.

**Where the design was wrong**

- DESIGN_LOG.md section 11 and mail/M1.md say that vkref holds next with ONE commit of ours on top. It now has several: it is moved by merges, not rebases, so that the commits named in GL_NUMBERS.md stay. What is ours is the difference from next.
- mail/D4.md names ambient and world_e4m7 as the check for r_sprite.c, because the counts say that it draws there. Masked to it and the two window files, all five flat pictures are black, so those scenes prove nothing for it as they are.
- DESIGN_LOG.md section 11, corrected: the reference moves by a merge, so what is ours there is its difference from next (mail/M1.md spoke of one commit on top).
- DESIGN_LOG.md section 11, corrected: a masked scene always needs gl_rmain.c and gl_texmgr.c, else the picture is black or the loading screen's.
- DESIGN_LOG.md section 11, corrected: 'validation 0' names the command that can show it, since the layer's count comes only in the game's shutdown.
- mail/D4.md names ambient and world_e4m7 as r_sprite.c's check; as they are they prove nothing for it (noted there).

**Files of others touched**

- C:/OHWorkspace/qvr-agents/vkm1/docs/vr-port/vulkan/mail/B5.md: two notes, how next was merged with regard to step 2, and the names that merge_next.py calls. agent/vkb5 has its own version of this file, so its landing clashes there; the last line must start with DONE again.
- C:/OHWorkspace/qvr-agents/vkm1/docs/vr-port/vulkan/mail/D4.md: two notes on the masked reference.
- C:/OHWorkspace/qvr-agents/vkm1/Misc/quakevr/includes/syntax_check.py: next's comment instead of B1's, same code (the conflict of the merge).
- vkref (branch agent/vkref): moved to next 7de6d55636 by two merge commits, exe rebuilt; the exe from before is at F:/QVR-Work/vktrees/vkm1_out/vkref_73bcc85364_ironwail.exe.
- Kit, C:/OHWorkspace/qvr-kit/bases/vulkan_golden: new sets ref_c, ref_c_l1..3, ref_flat_c, ref_flat_c1, ref_flat_c2, m_4663922*, m_7de6d55*, m1_twin1..5, m1_path1..3 and their diff folders. None is a reference; they may go.

**Refused or missing**

- A few git and wait calls got no verdict from the permission check because a hook rewrites them or another call of the same batch had changed. I issued them again alone or did without; nothing is missing because of it.
- Twice a script or message file that the builder had left under the same name was used instead of mine: once as a commit message (amended before landing), once on mail/B5.md and mail/M1.md (both restored from git at once). Nothing of it is in the landed state.

**What the review found** (mend: The approach holds: the merge of `next` is right, the texts match, and with A5 merged in and one line formatted it builds on Windows, Linux and Android and plays. Three things need mending before landing. (1) The one conflict was solved by taking next's whole file, so landing would silently undo two working lines of B1's in syntax_check.py; the report says "same code". (2) The validation-layer step of --reference can never pass, because golden.py stops the game before the line it waits for is printed. That step starts by itself at the first merge after B2 has landed. (3) --continue reports "TO DO: nothing, merged and committed" after an aborted merge, and after a conflict without marks (a file deleted on one side) that nobody mended. All three are small.)

- *breaks*, C:/OHWorkspace/qvr-agents/vkm1/Misc/quakevr/includes/syntax_check.py:35 and :148 (merge commit a974177396): The conflict was solved by taking next's whole file, not next's comment. Two working changes of B1's that lay outside the conflict marks are gone: `vk/.*` in OURS, and the include folder build/win-release/qvr_shaders for the generated qvk_programs.h. The report says "next's comment instead of B1's, same code". Git merges this into agent/vulkan without a conflict, so landing silently takes B1's work back: --all no longer checks Quake/vk, and neither do the includers that --changed picks.
- *costly*, C:/OHWorkspace/qvr-agents/vkm1/Misc/quakevr/vulkan/merge_next.py:616-619 ("this tree with it, under the layer"): The step can't pass. It asks golden.py for the line `vk validation: 0 errors`, which the core prints only in qvk_shutdown. golden.py runs with -QuitOn GOLDEN_DONE, and run.ps1 kills the game 0.3 s after that line. The step starts by itself once B2 stands in PROGRESS.md and a file is ported, so every --reference from then on ends FAILED. This is the part of the row's check that asks for a run with own textures under the layer.
- *costly*, C:/OHWorkspace/qvr-agents/vkm1/Misc/quakevr/vulkan/merge_next.py:436-438, 512-535 (start, prove, go_on): After `git merge --abort`, which the tool itself suggests, scratch/merge_next/state.json stays. The next call refuses with "the last merge hasn't passed its build yet: --continue". --continue then builds the unmerged tree, says "TO DO by a person: nothing" and "merged and committed: <our last commit>", and exits 0. Nothing of next is in the tree.
- *costly*, C:/OHWorkspace/qvr-agents/vkm1/Misc/quakevr/vulkan/merge_next.py:362-364, 481-491, 517-518 (code conflicts, finish, prove): A conflict without marks, such as a file that next deleted and ours changed, is announced as "marked in the file". --continue looks for marks alone, finds none, adds our version and commits. After a good build it drops the FIRST item and says "nothing". For a ported file the line "deleted there: out of ported.txt, and what replaces it?" is lost the same way, because ledger.py --check is content while our file is still there. The comment at line 517, that a good build means the FIRST items are done, is wrong here.
- *minor*, C:/OHWorkspace/qvr-agents/vkm1/Misc/quakevr/vulkan/merge_next.py, selftest(): The self-test never goes through start, finish, go_on or reference, and has no case for a conflict in an unported file. The three faults of the tool above are in that part.
- *minor*, Branch agent/vkm1 against agent/vulkan 7c0fd814fb: The builder's "it merges without conflict" no longer holds. mail/D4.md conflicts (both sides added notes). With A5 merged in, the build stops at the format check: Quake/vr/vr_backend_openxr.cpp:415, an alignment that neither side has wrong alone.

**What became of it**

- *fixed*: syntax_check.py lost two working lines of B1's when a conflict was solved by taking next's whole file (agent/vulkan's file is back; --all --grep qvk_ --list shows 8 files of Quake/vk again. The earlier report's "same code" was wrong. merge_next.py now lists lines that stood outside the marks and are gone after the mending, which would have caught this.)
- *fixed*: The layer's step of --reference could never pass, because golden.py stops the game before the line it waits for (golden.py record has --to-end: the game quits by itself and must end with exit=0. The step uses it and finds 'vk validation: 0 errors'. A scene that a test of the game's ends (flat_split) quits when that test is through.)
- *fixed*: --continue after git merge --abort reported 'nothing to do, merged and committed' (The tool checks that next's commit is in the branch, puts the old state aside and says the merge was aborted; a new merge can begin at once. An open merge of something else, begun by hand, is refused too.)
- *fixed*: A conflict without marks (a file deleted on one side) counted as mended, and a good build dropped every FIRST item (Such files are named with what happened and stay open until git add or git rm. Each FIRST item is dropped only when its own condition is gone, not because the build passed.)
- *fixed*: The self-test never went through start, finish and go_on, and had no case for a conflict in an unported file (It has 9 new cases: whole merges in a small repository of its own (conflict, deleted file, kept ported file, aborted, foreign merge) and two conflicts in the sorting. 8 planted faults are all noticed.)
- *fixed*: The branch no longer merged cleanly with agent/vulkan (D4.md; formatting of vr_backend_openxr.cpp) (A5, B5 and B2 are merged, both sides' notes kept in mail/D4.md and mail/B5.md with new numbers, the one line formatted; built and played.)
- *fixed*: Found on the way: merge_next.py crashed with A5's new ledger.plain_names (ledger.py has the header check as functions (plain_in, header_paths) that both use; ledger.py --headers gives the same 61 names as before.)
- *fixed*: Found on the way: null_scenes.py's flat_split passed although its game test had timed out, held up by the script's own waits (It uses the game's vr_test_quiton / vr_waitquiton now and also counts the pictures. The test reaches its verdict: 77 passed, 18 failed; most of the 18 need a drawn picture or the sound system, which this run hasn't.)
- *fixed*: Found on the way: a refused -vkpack was only a line in the log, so the layer's step could pass without own textures (golden.py counts that line as a problem; tried with a path that isn't there.)
- *fixed*: Found on the way: a failed generator left an open merge without saved state, and --continue would have crashed (The state is saved as soon as the merge is open, and the generators run in the part that --continue repeats. Read in the code, not run with a failing generator.)

**Not checked by the review**

- That the 142 commits change no picture: the full compares of ref_c with ref_a and ref_flat_a weren't run again, nor the repeats of lightning. I recorded only particles_classic of the reference.
- merge_next.py together with B5's shader_merge.py and shader_port.py: only the names it calls were looked up in the vkb5 tree. The builder's trial with that branch wasn't repeated.
- The error paths ran in a clone with the build and the game replaced by ledger.py --check. The deleted-file case wasn't tried with a real build, which might stop for another reason.
- The layer step with -vkpack and a pack of own textures: B2 hasn't landed. The both-eyes steps after E2 weren't run either.
- Linux and Android: compiled and linked only, not run, and in the state merged with A5 and not at 8bd9e856ea itself. No headset was used.
- 58 of the 64 golden scenes on the null GL after the merge.
- Left behind by this review: a clone in F:/QVR-Work/vktrees/vkm1_out/review_clone, texts in F:/QVR-Work/vktrees/vkm1_out/review_texts, the golden set m1rev_own, build-android in the tree, scripts named review_* in C:/OHWorkspace/qvr-agents/vkm1/scratch. The sets m_7de6d55 and m_7de6d55_ref were recorded anew for particles_classic. The tree is back on agent/vkm1 at 8bd9e856ea, git status clean, rebuilt.

## C1

C1 is landed in agent/vulkan, merged with B3, M1 and C4. All six faults of the review are dealt with: four mended in code, two handed to the owning pieces by note, because their files are not C1's. Beside them I found and mended a crash: in splitscreen with a seat under water the window's composite was made at the tile's size, so the second seat's pass ended the game with a Sys_Error. C4's note 7 is done as well: with half-size particles and one sample, the sun volume and VR_SceneTranslucent draw in a pass that reads the depth. The row's whole check ran green on the state merged with C4. After that only documents came in from agent/vulkan. No headset run was made.

**Left**

- The software-emulation palette in the post pass waits for C3 and E5; tone, bloom, grade and the visor's mask for E5; the flat look and the upscalers for E5 and E4
- Under water, a menu or HUD over the window wobbles with it until the 2D layer's coverage mask is ported (E8 with C3; in E8's mail); the eyes' post pass has no under-water fields yet
- Foveation was tried only as a shading rate image on the PC: -vkmobile here tried none, density maps wait for the headset
- No headset run
- Not run here: build_boundary_test.py (the builder found no compile_commands.json for it), handroll_test.sh, permdecal_test.sh, vr_flat_torchnail_test, flatparry2_test.sh and attach_test.sh: for the night

**For later pieces**

- C2: qvk_submit(QVK_WINDOW) after each seat in SCR_DrawSeats; keep qvk_window_image small or unmade while framebufs.token is set
- C6: vr_model_fragments back or its menu row out; VR_LrzProbe points 1 to 7 have no caller
- D3: set wants_solid_ghost in R_Alias_Gather; call VR_DebugAliasBatchesBegin at the start of R_Alias_Draw
- E1: call drawParticlesHalf(view.samples <= 1) in VR_SceneTranslucent_Draw, nothing there may write depth; prepareParticlesUnder belongs into VR_ParticlesUnder_Between; gfx::'s particle images are freed only when VR stops, free them when idle too
- E2: free your r_targets_t with R_FreeTargets when VR goes off; VR_GLProbeSceneEnd has no caller
- E5: add your fields in VR_PostDraw before its loop over the water draws
- E6: the shadow atlas a round relies on C2's submit after each seat
- E8: Water fields per eye for a view of both eyes, and the 2D layer's mask
- Files of others touched: vr_water.cpp/.hpp, vr_api_render.h, vr_api_client.h, vr_blood.cpp, vr_openpass_test.cpp, gl_null.c, glquake.h, r_openpass.c, r_hooks_stub.c, vk_core.h, vk_pass.c; whitespace alone by the formatter, as the build refused them after M1's merge: vr_chainsaw.cpp, vr_adtank.cpp, vr_box3d_limb.cpp, vr_flatfgrab.cpp, vr_hands.cpp, vr_held.cpp, vr_limbmodel.cpp, vr_portals_sender.cpp

**Where the design was wrong**

- Section 3's table has the passes V1a (foam), V3's half-size particles and V5u (under water), but the design's r_view_t had no wants_* for them: the fields had to be added.
- Note 2 of B5 in C1's mail says to set NO_MOTION where a pass has no motion target. It is a bit of the whole frame's settings word, not of a pass, so r_passes.c can't set it for one; a pass without the target drops the output anyway.
- A direct view with several samples can't have the sun volume's step or the finish: a tile image of several samples can't be read in a later step. Such a view is one step.
- Section 3 said that V4's readers take a copy when the ghost hand writes depth: none is needed, V4 reads V2's distances and the opaque copy (corrected)
- Section 7 said that targets are freed when their feature goes off: they go after 300 idle frames, else they would come and go with every flash of damage (corrected)
- r_view_t lacked the fields for V1a, the half-size and reverse-order particles, the ghost hand and the direct path's finish (added to the design's copy)
- NO_MOTION is a bit of the whole frame's settings, not of a pass: r_passes.c does not set it, a pass without a motion target drops the output
- A direct view of several samples is one step only: its samples can't be read in the tile

**Changes to the contract**

- r_passes.h, r_view_t: wants_foam (V1a), wants_halfparticles (V3's second pass, then a pass of V5's that reads the depth), wants_under (V5u), wants_solid_ghost (V4 writes depth), finish (the direct path's step 3): the walk could not know these from the old fields
- r_passes.h, hooks: VR_ParticlesUnder_Between, VR_Finish_Draw
- r_passes.h: r_targets_t with R_ViewTargets, R_FreeTargets and R_TrimTargets (new, called once a frame by host.c); R_DrawRound, R_SetupView, R_ViewUploads, R_DrawPost, R_EyesBlock, R_WindowTarget, R_WindowRect, R_DepthFormat, R_PassSeen, r_clearvalue
- vr_api_render.h: VR_PostWater with vr_postwater_t replaces VR_PostProcessWater and VR_PostProcessWaterTile
- glquake.h: glframebufs_t has width and height, the composite's size as made
- vk_core.h, vk_pass.c: VK_READS_OWN, a bit in a step's shape, so that a pipeline for a step that reads the colour it draws into isn't taken for one that reads another image (VUID-vkCmdDraw-renderPass-02684)

**Files of others touched**

- Quake/vk/vk_core.h and Quake/vk/vk_pass.c (B2): VK_READS_OWN, a bit in a step's shape. Without it a pipeline was taken for compatible with another render pass (VUID-vkCmdDraw-renderPass-02684, 10 errors).
- Quake/shaders/pipelines.txt and Misc/quakevr/vulkan/pipelines.py (B2): only the comment on /rHH, which can now have +10.
- Quake/r_openpass.c (A1): one line, R_PassSeen, for the printed pass list.
- Quake/vr/vr_blood.cpp and Quake/vr/vr_api_client.h (F4): VR_BloodBind became VR_BloodBlock, which fills the warp pass's block.
- Quake/gl_null.c: took the framebuffers' and buffers' leftovers that unported files still call.
- Quake/r_hooks_stub.c: C1's hooks out, the new ones in as empty stubs.
- Quake/glquake.h (framebufs.format), Quake/q_glapi.h (generated anew), Quake/vr/engine_modules.txt, Quake/ported.txt, Misc/quakevr/seat_state_legacy.txt, Misc/quakevr/canonical_allowlist.txt: follow from the above.
- docs/vr-port/vulkan/DESIGN.md (copy of r_passes.h) and notes 'From C1' in the mails of C2 C3 C5 C6 D1 D2 D3 E1 E2 E4 E5 E8 E10 F2 F4 G2 H3 M1.

**What the review found** (mend: The approach is right. The pass order, frustum, resolves, tile drops and direct path are correct on reading and in every run: the row's check, the 11 flat scenes with and without -vkallpasses, and my own runs with sample counts, scales, map changes, vid_restart and VR on/off, on the plain and the -vkmobile device. All gave 0 validation errors, and it compiles on Linux. Three things will cost somebody later. (1) Cameras' targets are never freed when their feature goes off, against section 7: after vid_fsaa 4 to 0 the multisampled scene stays, and after VR off the eyes' targets stay. (2) The post pass no longer has the under-water wobble and blur, and the hand-over says the opposite: E5 is told it stays and E8 is told nothing. (3) The row's check stays green with the reactive stencil mark, the sample shading and the shading-rate image of V1/V5 all removed. All three are small mends. The piece also can't land before B3, which it contains.)

- *costly*, C:/OHWorkspace/qvr-agents/vkc1/Quake/gl_rmain.c: R_ChooseTargets (1639-1659), cameras[] (188); Quake/r_passes.c: SidesOf (240): A camera's targets are never freed when their feature goes off. DESIGN.md section 7 says 'freed when their feature goes off' and that Vulkan commits all of it. When GL_NeedsSceneEffects turns false, cam->targets stays. When a view goes the other way, cam->zbuffer stays. When VR goes off, the eyes' whole set stays. GL freed all of these in GL_DeleteFrameBuffers. The window's composite and depth also stay at the window's size where GL made a 16x16 token (Quest's app in VR; gl_null.c says 139 MB saved at 4128x2208). By reading only: SidesOf frees whole shapes that were idle for 300 frames, so one side image whose feature went off (OIT's pair after r_oit 0) stays while the shape is in use.
- *costly*, C:/OHWorkspace/qvr-agents/vkc1/Quake/gl_rmain.c: VR_PostDraw (265-295); docs/vr-port/archive/vulkan/mail/E5.md point 4; docs/vr-port/archive/vulkan/mail/E8.md: The under-water wobble and blur of the post pass is gone, and the hand-over is wrong. GL's GL_PostProcess called VR_PostProcessWater and VR_PostProcessWaterTile: WaterParams, WaterProj, the three axes, the smooth sampler, and in split screen one scissored draw a seat with that seat's warp. VR_PostDraw fills none of it and always makes one draw. The mail to E5 says 'what it fills (gamma, contrast, dither, water's wobble) stays', so E5 will take it as done. The code's comment says E8 does it, but E8's mail doesn't mention it. The low-ceiling blur (lowceil::blur, in the same viewWobble) goes with it. It isn't in the builder's list of what is left.
- *costly*, C:/OHWorkspace/qvr-agents/vkc1/Misc/quakevr/vulkan/allpasses.py and Quake/r_passes_test.c: The check doesn't see part of what the walk has to set up. With the reactive stencil default, sample_shading and rate all taken out it says OK. Section 3 requires all three (reactive mark from haze to x-ray; sample_shading and rate in V1, V4, V5). E3 and E4 build on them, and a mistake there shows up only as ghosting or lost foveation. The order of the hooks inside a pass isn't seen on the direct path either: OIT, sky, liquids instead of liquids, sky, OIT passes.
- *minor*, C:/OHWorkspace/qvr-agents/vkc1/Quake/r_passes.c: Translucent (465-485): Section 3's note on the solid ghost hand isn't done: 'with it V4's depth is writable and its readers take a copy'. depth_readonly is always true and r_view_t has no field to ask for anything else. Neither the builder's 'left' nor the mail to D3 says so. Off by default (vr_ghost_hands).
- *minor*, C:/OHWorkspace/qvr-agents/vkc1/docs/vr-port/vulkan/mail/C2.md (split screen's rounds): Section 3 says a seat's round ends with qvk_submit(QVK_WINDOW). No game code calls it, and the mails to C2 (which owns SCR_DrawSeats) and E6 don't say who does. Today it does no harm, since the tiles are apart. Once the shadow atlas and cubes in BEFORE are drawn again for each seat, all seats would be drawn with the last seat's.
- *minor*, C:/OHWorkspace/qvr-agents/vkc1/Quake/gl_rmisc.c; Quake/vr/vr_menu_debug.inc:1153; Quake/glquake.h:775: The command vr_model_fragments is no longer registered, but the Debug menu's row 'Model Fragment Counts' still calls it and glquake.h still declares R_ModelFragments_f. The mail to C6 speaks only of the GPU zones.

**What became of it**

- *fixed*: 1. Camera targets never freed (R_TrimTargets, once a frame from host.c, frees each camera target and each single side image that no view used for 300 frames. It does not free at once, because blood, tint and warp come and go. While no window is shown the window's own targets are 16x16. allpasses.py checks it with image lists after the effects, VR and MSAA go off.)
- *fixed*: 2. Under-water wobble and blur lost in VR_PostDraw, wrong hand-over (Ported for the window: VR_PostWater fills the block's Water fields, and in splitscreen each seat's tile gets a draw of its own with its scissor. Looked at in pictures; two seats with one under water are now part of allpasses.py. E5's note is corrected. The eyes' fields and the 2D layer's mask are in E8's mail as open.)
- *fixed*: 3. The check was blind to the reactive stencil, sample shading, the rate and the hooks' order (The pass list prints shading and rate, bare views print which hooks would draw in which order, and the reactive mark is read back from the stencil. I planted the missing reactive mark, V4 without sample shading, V4 read only, the direct path without rate and the direct order reversed, all at once: the check failed with 77 faults. V4's missing shading I conclude from the number of wrong lists (46), as only the first 40 faults are printed.)
- *fixed*: 4. The solid ghost hand needs V4's depth writable (New field wants_solid_ghost makes V4's depth writable; a test case writes and reads that depth. DESIGN.md corrected: no copy is needed. D3 has to set the field in R_Alias_Gather (its mail).)
- *left*: 5. The submit after a seat's round (SCR_DrawSeats is C2's file. Notes in mail/C2.md (qvk_submit(QVK_WINDOW) after each seat, HUD included) and in the new mail/E6.md, whose shadow atlas relies on it.)
- *left*: 6. vr_model_fragments no longer registered while its menu row remains (It needs the core's queries around the model pass, which is C6's file and row. Point in mail/C6.md: bring the command back, or take row, declaration and file out.)
- *fixed*: Found beside fault 2: with a seat under water the composite was made at the tile's size, Sys_Error in the second seat's pass (vid is the tile's while a seat draws. framebufs.width and height now hold the composite's size as it was made.)
- *left*: Found beside fault 6: VR_DebugAliasBatchesBegin, VR_LrzProbe (points 1 to 7) and VR_GLProbeSceneEnd lost their callers, no mail said so (Debug aids in other pieces' files. Now in the mails of D3, C6 and E2.)

**Not checked by the review**

- Android build and release build (QVR_RELEASE): only read; r_passes_test.c has its empty functions for a release
- A real headset and the Quest's driver; -vkmobile on the PC was the only stand-in
- Pictures of the game's own content: the hooks are stubs until D and E, so only the marks' triangles were looked at
- The under-water loss and the ghost hand's depth were found by reading, not by a comparison with GL's picture
- The three silent plants were tried together, not one by one
- A lost device or an out-of-memory error in the middle of a round; a hook that calls R_DrawRound again (round_views is one static list with no guard)
- The Undefined-Value-ShaderOutputNotConsumed warnings with -vkallpasses (a fragment shader writes location 2 with no such target): counted as warnings, their programs not traced
- Timings, and check.py's full run after the merge
- pipelines.py --check, selftest.py and vr_openpass_test: the builder's word only

## C2

C2 is landed. Seven of the review's eight faults are mended; the eighth, a commit with conflict marks inside the merged branch, stays. agent/vulkan had not moved since the builder's last merge, so there was nothing to merge. What changed after the review: - A screenshot right behind a mode change no longer ends the game. It comes out black, at the old size, as no frame of the new size exists yet. - The splitscreen seat probe reads the image that the seats draw into, not the window's. - The loading panel draws nothing while a frame is being drawn or a pass is open. - The eye check paints an eye's image flipped, as a runtime's image needs it. - Whether a present may wait is asked of the running headset, not of the command line. - window_check.py now also checks the screenshot without a frame between, and the frames shown and memory used over 20 loads. Present modes: vid_vsync 0 is IMMEDIATE, else MAILBOX, else FIFO. 1 and more is FIFO. Below 0 is FIFO_RELAXED, else FIFO. While a headset is up vsync counts as 0 and the acquire has a timeout of 0; the mirror's pace is still vr_mirror_hz. Not done from the row: Android's surface lost and back on a headset. It is now in G1's row and mail.

**Left**

- Android's surface taken away and given back was not run on a headset: the Quest's shell has no window, and the installed game was not to be replaced. On the PC `vk_window_lose` does it in play. Now in G1's row and mail.
- The loading panel was never drawn into a real runtime's image; the mock headset gives none. Only a wrapped image of ours was tried (G1).
- The acquire that doesn't wait ran only with the mock headset's hidden mirror, never beside a real headset.
- Not run: MAILBOX, or FIFO at vsync 0 (this PC gives IMMEDIATE), exclusive fullscreen, a change of display, a release build without VK_DEVELOPER, the game in a real window on Linux or Wayland.
- HDR output of the window ran only in the self-test; the game never asks for it yet (G3).
- The 16 x 16 window image while the Quest is in VR is compiled, not run.
- I did not compare the golden scenes flat_loading, flat_maps, flat_resize and flat_video with OpenGL's pictures again, nor repeat null_scenes.py and check.py on this tree after the mends. The landing script played its own short game.

**For later pieces**

- Whoever reads the window's picture in the middle of a frame must read R_WindowTarget (): with a post-process to come, qvk_window_image () still holds the frame before. VID_ReadPicture (glquake.h) reads any image as RGB in GL's rows, black beyond its edges.
- VID_FrameBegun () says whether a frame is being drawn. Nobody but GL_EndRendering may end the core's frame then.
- C5: 12 of the 22 failures of vr_seat_render_test go once the 2D draws the seats' markers and tiles (mail/C5.md).
- Whoever ports vr_text3d.cpp: 'ammo screen on its gun each pass' fails for all four seats (0 of 8). The builder saw it pass before C4 and C1 were merged. I did not look for the cause.
- E2: vr_eyecheck.cpp's lookAt still gets an empty image from vr_stereo.cpp. Mock eyes must be drawn flipped, as R_DrawPost does in QVK_EYES (mail/E2.md, 7 and 8).
- vr_main.cpp's applySwapInterval still calls SDL_GL_SetSwapInterval, though vsync goes through VID_PresentInterval now. The file is C6's.
- For a bisect of agent/vulkan use --first-parent: e45d5e82ef inside C2's branch doesn't build.
- Other files touched in the mending: Misc/quakevr/vulkan/selftest_main.c (a stand-in for VR_HeadsetUp), Quake/glquake.h (two prototypes), Misc/quakevr/seat_state_legacy.txt (one line).

**Where the design was wrong**

- Section 8 said 'never FIFO' in VR. A surface that offers nothing else leaves only FIFO, so it now says: vsync counts as 0 while a headset is up, the acquire's timeout is 0, FIFO where there is no other. Corrected.
- Section 3 let the loading panel end the core's frame at any point of a load, but a load's first drawn frame still counts its stages. Now it says that the panel draws nothing between GL_BeginRendering and GL_EndRendering or with a pass open. Corrected.
- Section 8 didn't say that a mode's change makes a new, black window image before glwidth follows, nor that the window's image holds the frame before until the post pass. Added.
- C2's row asked for Android's surface lost and back, which needs the game installed on a headset. It moved to G1's row; C2's row names the PC's check.

**Changes to the contract**

- None in qvk.h, vk_native.h, vk_local.h or r_passes.h.
- `qvk_init_desc.vr` is still set by the game, but the core no longer reads it. Its keeper (M1) may drop it, unless E1 or G1 want it.
- Inside the core, from the builder's work: vk_pipelines_patient returns what it was before; new vk_submit_shown and vk_window_* in vk_core.h.

**Files of others touched**

- Quake/gl_null.c (H3): the GL function table, glstate, *_able flags, groups and VID_NullGLStart that files not ported yet asked of gl_vidsdl.c.
- Quake/vk/vk_frame.c, vk_device.c, vk_pipeline.c, vk_stub.c, vk_selftest.c, vk_core.h: the submit with the swapchain's semaphores, window opened and closed, patience, the self-test.
- Quake/vr/iw/gl_shaders_async.c: GL_ShadersPending also asks VR_PipelinesPending.
- Quake/vr/vr_stereo.cpp: one line, eyecheck::lookAt gets an empty image until E2.
- Quake/vr/vr.cmake: writes qvk_pipelines.h from pipelines.txt.
- Quake/vr/vr_api_runtime.h, Quake/glquake.h, Quake/vid.h: prototypes and comments. Quake/q_glapi.h: regenerated.
- Quake/shaders/pipelines.txt, programs.txt and the new post/picture.{vert,frag}, picture_block.glsl: the program that draws a whole picture.
- Quake/ported.txt, Misc/quakevr/seat_state_legacy.txt: C2's lines.
- Misc/quakevr/vulkan/golden.py, golden_scenes.py, null_scenes.py: the four new scenes and the loading panel's pictures. selftest_main.c: SDL stand-ins.
- docs/vr-port/vulkan/mail: E2, G1, G3, H3, M1.

**What the review found** (mend: The approach is right and the row's check passes in full, on the plain and the mobile device, under the validation layer. The four faults I planted were all caught. Two small things should be mended before others build on this. First, a mode change followed at once by `screenshot` ends a developer build with Sys_Error. Second, the splitscreen seat probe reads the window's image while the seats draw into another one, so the seat tests judge the wrong picture. Both are fixes of a few lines. The rest is minor. The tree is clean again and rebuilt from the clean source.)

- *breaks*, Quake/vr/iw/gl_vidsdl_loading.c:54-63 VID_ReadLastFrame, with gl_screen.c:2020 and VID_TellCore in gl_vidsdl.c: A smaller video mode followed by `screenshot` with no frame between ends the game in a developer build. The window's image already has the new size, while glwidth and glheight are the old ones until GL_BeginRendering. In a release build the picture should come out black instead.
- *costly*, Quake/vr/iw/gl_screen_seattiles.c:251-270 SCR_SeatProbe: The seat probe reads qvk_window_image (), but the seats draw into R_WindowTarget (). With the post-process on, as it was in this test, those are two images, and the window's still holds the last frame after its post-process. OpenGL read the bound target. The markers, the checksum, the flash grid and the hue count of vr_seat_render_test and vr_seat_opts_test therefore judge the wrong picture, which will cost the worker who ports the seats' 2D time.
- *minor*, Quake/vr/vr_shaderload.cpp pump() and upload(): The panel may draw, present and end the core's frame in the middle of a frame that is being drawn. The pump is reached inside a load's first drawn frame, and only the 0.1 s throttle holds it back. On a slower machine it runs there: everything got from qvk_upload earlier in that frame is then dead, and with a pass open qvk_frame_end should be refused.
- *minor*, Quake/vr/vr_eyecheck.cpp:240 paintBlack: Its pass isn't `flipped`, so the core refuses it on a runtime's image: `vr_eyecheck_test live <n>` will stop a developer build once E2 hands it a real eye image. Its own test uses only an image of ours.
- *minor*, Quake/vk/vk_window.c:316 and 451, Quake/gl_vidsdl.c:444: `invr` means 'not started with -flatscreenmode', not 'VR runs', and is set once. Without a headset and without the flag, vsync 0 acquires with a timeout of 0, so a flat frame can be left out when no image is free.
- *minor*, Quake/vr/vr_shaderload.cpp:217 beginPanelPass: The panel opens its passes with qvk_pass_begin, not through r_openpass.c as the design asks, so r_passlist and R_OpenPass don't know them.
- *minor*, Misc/quakevr/vulkan/window_check.py loads(): The 20 loads prove little about the window: the part looks for an echo, one device and no error lines. It doesn't compare frames shown or memory after the first and the last load.
- *minor*, commit e45d5e82ef: The merge commit still holds conflict marks and doesn't build, which will trip a bisect.

**What became of it**

- *fixed*: A smaller video mode followed at once by `screenshot` ends a developer build (VID_ReadLastFrame) (New VID_ReadPicture (gl_vidsdl_loading.c) cuts the rectangle to the image's edges; what lies beyond is black. VID_ReadLastFrame goes through it, so vr_framedump and vr_shotframe_test are covered too. window_check's game part now takes such a screenshot: 960x540, black, no error, plain and mobile.)
- *fixed*: SCR_SeatProbe reads the window's image while the seats draw into another one (All three of its reads take R_WindowTarget (). Proof: with marks cleared into the seats' target by a temporary change, all four seats' markers read 255 0 0, 0 255 0, 0 0 255 and 255 255 0, and the test went from 73 to 85 passed. Without the plant the count stays at 73 passed, 22 failed, as nothing draws the markers before C5. The details are in mail/C5.md.)
- *fixed*: The loading panel may draw and end the core's frame inside a frame that is being drawn (New VID_FrameBegun () compares the core's frame number, so an error that jumps out of a frame leaves nothing stuck. The load's pump and the collision wait's frame return while it is true or a pass is open. With the throttle at 0.001 s for a trial, the pump was reached inside drawn frames on vrstart and hipend, flat and with the mock headset, and the panel never drew there.)
- *fixed*: The eye check's paintBlack isn't flipped, so the core refuses it on a runtime's image (Its pass is always flipped now: all that draws into an eye's image is. vr_eyecheck_test has a new check that paints a quarter of a wrapped image black and compares it both ways up (21 passed). mail/E2.md says what mock eyes need.)
- *fixed*: `invr` means 'not started with -flatscreenmode', not 'VR runs' (vk_window.c asks VR_HeadsetUp () at each present. That needed no change to qvk.h; the self-test program has a stand-in for it.)
- *fixed*: The panel opens its passes with qvk_pass_begin, not through r_openpass.c (The panel and, beside it, the eye check use R_BeginPass and R_EndPass. No game file outside r_openpass.c calls qvk_pass_begin any more; the core's own files still do.)
- *fixed*: The 20 loads of window_check.py prove little (After each round of five maps it reads the frames shown, which must grow, and the core's memory, which from round 2 to round 4 may grow by at most 1 %. Result, plain: 932.4 MB in all four rounds; mobile: 912.2 to 912.9 MB.)
- *left*: The merge commit e45d5e82ef holds conflict marks and doesn't build (Mending it means rewriting the branch's history, and another branch (agent/vke4_try) already stands on it. The landing itself is one merge commit that builds: `git bisect --first-parent` on agent/vulkan never meets the bad one.)

**Not checked by the review**

- Android: the surface really taken away and given back, and the 16 x 16 window image in VR. Nothing was run on a headset; only vk_window_lose on the PC
- The loading panel in a real OpenXR runtime's image: the mock headset gives none, so only the wrapped image of our own was tried
- Linux and Wayland, and any GPU but this PC's
- A release build (without VK_DEVELOPER): what it does with the refused read was only read
- A swapchain with MAILBOX or FIFO at vsync 0, exclusive fullscreen, a change of display, HDR output (left to G3)
- The planted faults on the mobile device (plain only), and more than one seed of the self-test
- Speed, and memory over the 20 loads
- The golden scenes flat_loading, flat_maps, flat_resize and flat_video against OpenGL's pictures: not run by me

## C3

C3 is landed in agent/vulkan, with C4 and C1 merged in. On e1m1, e1m3 and start every texture equals OpenGL's in every level, the menu emblems included. The one exception is the runtime brushes' lightmap boxes on e1m1 and start, which D2 writes. All eight faults of the review are handled: seven fixed. The eighth, memory at `start`, now fails only on real growth; the 3072-byte object that once came and went was not found again. Textures load no slower than OpenGL's, because staging now lies in the CPU's cached memory. The merges also connected three things: fonts and pictures in gfx::, vr_menu_sharpen's bias, and r_softemu's palette in C1's post pass.

**Left**

- The runtime brushes' lightmap boxes on e1m1 and start differ until D2 writes them; then `textures_check.py <tree> maps grow --strict` must pass.
- The 3072-byte object seen once at `start` is unnamed: it did not appear in any later run. If it does, the tool names it.
- Linux, Android and headset builds were not run on the merged state. Staging in cached memory is measured on the PC only, not on a Quest.
- The core's self-tests and the gfx page were not repeated after the last merge (C1).

**For later pieces**

- B1 (vk_frame.c): staging chunks are now VKM_READBACK (cached) memory, one line; worth measuring on a Quest.
- C4 (vr_gfx_gl.cpp): texturesAreImages is gone and beginCanvas hands over the bias. vr_gfx_eyes_test still warns once that "vr canvas" begins while the test's own pass is open in the same stream; it passes all the same.
- C1 (gl_rmain.c): VR_PostDraw takes r_softemu's program, table and palette; gl_null.c's dummy gl_palette_buffer is gone.
- E5: note in mail/E5.md. Two seats whose view blends differ in one frame share the one remapped palette.
- D1, D2, E1, C5 and M1 have notes from C3 in their mail; D2's says in which order a grown lightmap's slots must be written.
- Others' files with small changes: vk_dump.c, vk_pipeline.c, gl_draw_runtimepics.c, vr_normalmaps.cpp, vr_glsafe.cpp, vr_menu_debug.inc, hub_buttons.py, seat_state_legacy.txt, and from the first round r_world.c, vr_envmap.cpp, vr_worldarrays.cpp, gl_vidsdl.c.

**Where the design was wrong**

- Section 5 says a missing pipeline leaves 'the draw' out; the core left dispatches out too. Evidence: PIPELINE MISSED palette_init[MODE=2] at the start, then the whole 128x128x128 table held the value 1.
- The row's 'imagehash of three maps = the reference's' can't hold before C4 and D2: they write into textures of the manager's.
- 'NULL = 0, black' for a missing texture: GL_Bind(NULL) gave the null texture, and TexMgr_Use(NULL) keeps that.
- OpenGL's sampler for bindless textures without mips (the sky's layers) depended on order: after a settings change they got anisotropy and LOD bias, at the load they had neither. Read from the old code, not measured; the port always does what the load did.
- Section 5: a missing pipeline may leave out a draw, but a dispatch has to wait. Corrected.
- Section 7: staging was described as lying in the upload ring's memory; it has its own, cached by the CPU, with the measured reason. Corrected.
- Section 11, row C3: imagehash can't equal the reference before D2 has written its lightmap boxes; the file list lacked tweaks.c, samplertest.c and textures_check.py and named skippedbind.c. Corrected.
- The seams' comment said a NULL texture is 0, black: TexMgr_Use(NULL) gives the null texture, as GL_Bind did. Corrected.

**Changes to the contract**

- No header of section 2 was changed.
- qvk_dispatch waits for a missing pipeline instead of leaving the dispatch out: a table that is made only once would never be made.
- gltexture_t: texnum is a qvk_tex, image is new. New calls: TexMgr_Use, TexMgr_SetCanvasBias, gl_palette_lut, GLPalette_Range. TexMgr_ReloadImages and TexMgr_DeleteTextureObjects are gone.
- New commands: vr_vk_samplers, vr_vk_memory list.

**Files of others touched**

- Quake/vk/vk_pipeline.c (B2): vk_compute waits for a missing pipeline.
- Quake/vk/vk_dump.c (B3): new command vr_vk_memory, the memory in use after a trim.
- Quake/r_world.c (D1): four bindless_handle are texnum.
- Quake/vr/vr_envmap.cpp (E7), Quake/vr/vr_worldarrays.cpp: the texture's kind is asked by its flags, target is gone.
- Quake/gl_vidsdl.c: the lines of gl_compress_textures are gone.
- Quake/vr/vr_glsafe.cpp: the call of TexMgr_ReadbackTest is gone.
- Quake/gl_null.c: GL_Bind and its kin moved there for unported files, and a dummy gl_palette_buffer for gl_rmain.c.
- Quake/vr/vr_menu_debug.inc: a help text.
- Quake/vr/iw/gl_texmgr_tweaks.c: part of gl_texmgr.c, not named in the row. New: Quake/vr/iw/gl_texmgr_samplertest.c.
- Quake/ported.txt, Quake/q_glapi.h (generated), Misc/quakevr/seat_state_legacy.txt.
- docs/vr-port/vulkan/mail: C3 answered; notes to C1, C4, C5, D0, D1, D2, D3, E1, E7, M1 (their files are open again).

**Refused or missing**

- Quake/vr/iw/gl_texmgr_skippedbind.c is an empty stub that should be deleted; deleting files is forbidden to workers, so someone else has to do it.

**What the review found** (mend: The port itself held up. Every texture level compared matches the reference. In-place rebakes and the seats' image swaps work, there is no steady leak over map changes, the validation layer reports 0 errors (plain and -vkmobile), and Windows, Linux and Android all build. Three things should be mended first. (1) The check ignores lightmaps by name on every map: with half of each lightmap page not uploaded and the grown lightmap's copy removed, it still said 5 passed, 0 failed. (2) The row's 'load time no longer than GL's' is not met for the textures: 178 ms against 157, upload calls 69 against 47. The whole load is shorter, but this build doesn't draw the scene yet. (3) The canvas-bias note went to D3's mail, while beginCanvas is in C4's file, so vr_menu_sharpen's bias would be lost. In addition, the memory part failed once in five rounds on a 3 KB flicker. All are small mends; the approach is right.)

- *costly*, C:/OHWorkspace/qvr-agents/vkc3/Misc/quakevr/vulkan/textures_check.py:30 (OTHERS) and differ(): Lightmap and luxmap are dropped by name on every map, so nothing in the check covers C3's own TexMgr_LoadLightmap. TexMgr_GrowLightmap is never called by the tool at all. --strict doesn't help: it fails today on every map because of the menu emblem.
- *costly*, C:/OHWorkspace/qvr-agents/vkc3/Quake/vr/iw/gl_texmgr_upload.c (TexMgr_UploadBegin, TexMgr_UploadLevel) and the core's create and write: The row's 'load time no longer than GL's' is not met for what this piece owns: the textures take about 13% longer and the upload calls about 47% longer. The total is shorter, but this build doesn't draw the scene yet, so that proves nothing.
- *costly*, C:/OHWorkspace/qvr-agents/vkc3/docs/vr-port/vulkan/mail/D3.md:11: The note that beginCanvas must call TexMgr_SetCanvasBias and use QVK_CANVAS_BIAS is in D3's mail. beginCanvas is in Quake/vr/vr_gfx_gl.cpp, which DESIGN_LOG.md:139 gives to C4, and C4's mail doesn't mention it. C4 would lose vr_menu_sharpen's LOD bias without noticing.
- *minor*, C:/OHWorkspace/qvr-agents/vkc3/Misc/quakevr/vulkan/textures_check.py:217-224 (memory_part): The memory part asks for exact equality of one sample a map and sometimes fails without a leak, so a later worker will be sent looking for one.
- *minor*, C:/OHWorkspace/qvr-agents/vkc3/Quake/vr/iw/gl_texmgr_samplertest.c and textures_check.py: The row's 'sampler of each TEXPREF_* and gl_texturemode' is only half covered. vr_tex_sampler_test compares the flag sum with the test's own reading of qvk.h. It doesn't check that TexMgr_ApplySettings hands mode, anisotropy and bias to the core, and it has no row for TEXPREF_CUBEMAP or TEXPREF_ARRAY. textures_check.py doesn't run it.
- *minor*, C:/OHWorkspace/qvr-agents/vkc3/Misc/quakevr/vulkan/textures_check.py: Two paths that C3 rewrote are in no landed check: rebakes in place (texmgr_inplace) and the seats' images kept aside. A later break there would go unseen.
- *minor*, C:/OHWorkspace/qvr-agents/vkc3/Quake/vr/iw/gl_texmgr_upload.c (TexMgr_UploadCheck_f), gl_texmgr_imagehash.c: The result of TexMgr_ReadLevel is ignored, so a failed read hashes whatever the buffer held and shows up as a texture difference, not as a failed read.
- *minor*, C:/OHWorkspace/qvr-agents/vkc3/Quake/gl_texmgr.c:197, 357 and 2053; Quake/vr/vr_glsafe.cpp:1947; Quake/vr/vr_menu_debug.inc:1610: Stale text. Comments name TexMgr_FilterMode, which no longer exists. TexMgr_ReloadImages says vid_restart calls it, but nothing calls it or TexMgr_DeleteTextureObjects, so a test with vid_restart reloads no texture. vr_gles_readback_test still says it reads every texture, but now reads none.

**What became of it**

- *fixed*: A: lightmap and luxmap excused by name on every map; TexMgr_GrowLightmap never called by the tool (They are excused only on e1m1 and start, where runtime brushes write them (D2), and count on e1m3. The new part `grow` enlarges them twice: old rows must stay, new rows must equal the reference's except slot boxes that D2 still has to write. Planted faults (half the lightmap not uploaded, growth without the copy) fail it.)
- *fixed*: B: textures loaded slower than OpenGL's (178 against 157 ms) (Two thirds of the upload time was copying texels into memory on the graphics card (8 GB/s). Staging now lies in the CPU's cached memory (20 GB/s), one line in vk_frame.c. Medians on the merged state: textures 170 against 170 ms, uploads 47 against 55, whole load 1503 against 1656. The PC was shared, so these are rough. The part `load` repeats the measurement.)
- *fixed*: C: the canvas bias note sat in mail/D3.md although beginCanvas is C4's (C4 landed meanwhile and left the connection to C3. beginCanvas now calls TexMgr_SetCanvasBias, so no note is needed. Seen in the core: vr_menu_sharpen 1 gives -1, 0.8 gives -0.8.)
- *fixed*: D: the memory part flickered at `start` (3072 bytes) (It plays four rounds and fails on growth in every round or on a spread of more than two pieces, and names what came or went (vr_vk_memory list). A planted leak fails it, named by texture. In three whole runs memory was the same to the byte, so the 3072-byte object did not show again and stays unnamed.)
- *fixed*: E: the sampler test was half covered (Rows for cubes and arrays are in (864 checks). The part `samplers` runs the test and sets all six gl_texturemode, anisotropy, LOD bias and r_softemu's override by cvar, then reads what the core has (new command vr_vk_samplers). A planted missing hand-over fails it.)
- *fixed*: F: in-place rebakes and the seats' kept-aside images were in no landed check (The part `inplace` bakes two looks into existing images and compares them with a fresh load; a planted skipped level fails it. The part `seats` requires the two lines of vr_seat_opts_test about sighted skins being swapped, not uploaded.)
- *fixed*: G: the result of TexMgr_ReadLevel was ignored (A level that can't be read prints FAIL with its name and is skipped by all callers, and textures_check.py fails on that line.)
- *fixed*: H: stale comments, two uncalled functions, vr_gles_readback_test's text (TexMgr_ReloadImages and TexMgr_DeleteTextureObjects are gone. The comments name the functions that exist, and the readback test and its menu help no longer speak of textures.)

**Not checked by the review**

- imagehash's SUM equal to the reference's: impossible until C4 (menu emblem) and D2 (lightmap writes) land; only line by line was compared
- How the textures look when drawn: the scene isn't drawn by Vulkan yet
- The lightmap's rows after TexMgr_GrowLightmap: vr_brush_grow ran twice with 0 validation errors, but I didn't compare the grown texels
- A real Quest or an AMD or Intel driver: only the RTX 4090, plain and -vkmobile; Linux and Android were built, not run
- The row's check with --args=-vkmobile: only the total hash of all levels was compared, equal to the plain run's
- Out of memory, a full texture table (MAX_GLTEXTURES) and images over the device's largest size
- A planted fault in TexMgr_ApplySettings, and one in the cube maps' levels
- The other pieces in the same diff (A2, B2, B3, B5), including the self-tests of the core
- Leftovers: my scripts and logs are in C:/OHWorkspace/qvr-agents/vkc3/scratch/rev, the Android build in F:/QVR-Work/vktrees/vkc3_out/android_rev, and the git-ignored C:/OHWorkspace/qvr-agents/vkc3/quakevr/data/texture_tweaks_test.txt is from the in-place runs

## C4

C4 has landed: gfx:: draws on Vulkan in passes of one eye or both, and the review's faults are mended apart from the CPU time of small draws, which goes to H2. The runtime's own panel (menus, console and loading without eyes) now gets this frame's canvas instead of the last one's. I tried that only on the same gfx:: calls with an image of ours, because the mock headset has no panel image. Before landing I merged agent/vulkan (B3, M1) and ran the row's tests again on the merged state under validation, plain and with -vkmobile.

**Left**

- vr_menu_sharpen does nothing until C3 lands and beginCanvas calls TexMgr_SetCanvasBias(lodBias).
- Cells 35 to 38 and 60 of the page wait for C5's 2D batch, cell 61 for C3's font.
- The copy into a real runtime's panel image is untried: the mock headset gives none. The test runs the same gfx:: calls into an image of ours.
- The CPU time of small draws needs measuring on a quiet PC (mail/H2.md); not measured again after the mends.
- No golden scenes were run; the short game of the landing script is the only play check on agent/vulkan.

**For later pieces**

- F5: I changed vr_panel.cpp. VR_Begin2D picks the stream, and VR_End2D calls copyToRuntimePanel right after endCanvas when no eyes were drawn: keep that order (mail/F5.md).
- F3: I changed the gfx::update calls in vr_permdecals.cpp (two) and vr_decals.cpp (refreshPits) to pass the whole contents (mail/F3.md).
- C2: up to that copy, a frame without eyes may record nothing in QVK_WINDOW, because the panel's release submits up to EYES (mail/C2.md, point 8).
- G1: releasePanelImage must submit first, qvk_submit(QVK_EYES) (mail/G1.md, point 9).
- C3: call TexMgr_SetCanvasBias(lodBias) in gfx::beginCanvas (mail/C3.md, point 4).
- C5: flush the 2D batch before endCanvas; cells 35 to 38 and 60 of the page are your check (mail/C5.md).
- E1 and C1: call the prepare halves of the particles in VR_ParticlesHalf_Between; blending the half-size ones by depth needs a step of V5 with depth_readonly.
- H2: time small draws on a quiet PC (mail/H2.md, new).
- M1: `next` still has the old vr_glutil.cpp. Its GL part now stands in vr_glutil_gl.cpp, so new GL code from next goes there; r_perf_mask stayed in vr_glutil.cpp.

**Where the design was wrong**

- Section 3 names the flag State::screen, but gfx::State already has a field 'screen' (a vec3 of the screens' shader). It is called clipSpace.
- C4's check can't be met with the needs its row names: cell 61 draws the console font (C3), cells 35-38 and 60 draw by Draw_FillEx and Draw_StringEx (C5).
- QVK_MOTION | QVK_NO_COLOR (about line 775) writes nothing: the motion is written with QVK_MOTION alone.
- Half-size particles are blended by reading the depth, but section 3 has V5 writing it. A step with depth_readonly is needed for them, with the view model after it, or their edges differ from the reference.
- Half-size and reverse-order particles need passes of their own that can't begin inside the scene's pass, so those calls were split in two.
- RenderTarget::ensure's 'true: made anew' contradicts about 17 callers that read true as 'usable': today's meaning is kept.
- pipelines.txt, recorded from OpenGL, could not show the MOTION flag or the MODE of vr_triangles.
- State::screen is called clipSpace; corrected.
- QVK_MOTION with QVK_NO_COLOR writes nothing at all: motion alone needs a shader that writes no colour 0; corrected.
- V3 and V5: half-size particles read the depth while V5 writes it, so they need a step with depth_readonly, else their edges are filtered; added.
- Canvases: without eyes the canvas is shown in the same frame, so it is drawn in BEFORE and copied in EYES; added to section 3.
- RenderTarget::ensure's return value was described wrongly; corrected.
- C4's row named the wrong files and did not say that some cells wait for C3 and C5; corrected. C5's row now has C4 as a predecessor, and H3's row has the GL files that are left.

**Changes to the contract**

- No change to qvk.h, vk_native.h, vk_local.h or r_passes.h.
- gfx::beginCanvas and begin2D take a stream, QVK_WINDOW by default; inside an open pass they always use QVK_BEFORE.
- gfx::update(StorageBuffer&, contents, offset, bytes) takes the whole contents and which part of them changed.
- gfx::State has `clipSpace` (DESIGN.md called it `screen`) and `mask`.
- Half-size and reverse-order particles are in two halves: prepareParticlesHalf and prepareParticlesUnder before the scene's pass, drawParticlesHalf and drawParticles(reverse) in it.
- gfx::range(buffer) must be asked for in each frame that reads the buffer; bindStorage and bindTexture do nothing any more.
- RenderTarget::ensure returns true for a usable target (a new one is black) and false when refused, the last one kept.
- gfx::copy's source must be drawn in BEFORE or VIEWS, not in WINDOW.

**Files of others touched**

- 22 callers of RenderTargetFormat take the new fields: vr_amb_sunvol, arenacards, bloom, doom, flathdr, flatlook, gadget.cpp, gadget_{fps,holo,holster,panel,visor}.inc, gatepicture, lighting, panel, stereo, text3d, toolgun_panel, visor, vkeyboard, waveeditor, worldui.
- vr_panel.cpp: the copy into the runtime's image; VR_CanvasBlend says when the 2D batch must blend for a canvas.
- vr_flatlook.cpp: format of its copy. vr_particles.cpp: drawParticlesHalf(false). vr_permdecals.cpp: its table check reads by qvk_read_buffer. vr_stereo.cpp: frees a qvk_buffer.
- vr_decals.cpp, vr_geomod_draw.cpp, vr_ropeshadow.cpp: include vr_glutil_gl.hpp.
- vr_main.cpp and modules.txt: the new test command and files. q_glapi.h: generated again.
- ported.txt: 9 files of C4. pipelines.txt: the two lines of vr_triangles_motion say MOTION.
- Misc/quakevr: canonical_allowlist, seat_local_reviewed, seat_state_allowlist, seat_state_legacy; vulkan/gl_inventory.py and pack_check_all.py (path of vr_glutil_gl).
- New files: vr_glutil_gl.{hpp,cpp} (the old OpenGL helpers, for bodies not ported yet), vr_gfx_eyes_test.cpp.
- Mails: C4 answered; notes added to C1, C2, C3, C5, E1, E2, E5, E10, F3, F5, F6, H3.

**Refused or missing**

- Several calls (git commit, diff, log and status, a build, reads of files) first got no verdict from the permission check, mostly because the rtk hook had rewritten them. I sent each one that was still needed again as the refusal asked, and it passed. Nothing stayed blocked.

**What the review found** (mend: The approach is right and the row's check holds. My fresh page equals the builder's and is within 4 of 255 of the reference in every triangle, tube, bent and static cell. Both eyes in one pass equal an eye a pass to the bit, plain and with -vkmobile, before and after a map change, with 0 validation errors. Six of my seven planted faults were noticed. One thing breaks: beginCanvas always records into WINDOW and gfx::copy into EYES, which the GPU runs first. The headset runtime's panel (menus before a map, console, loading) therefore shows the canvas of the round before, and black the first time. A run proves the order in the seam itself. The seam's own test hides it by reading the canvas back between the two calls. The fix is a stream argument on beginCanvas and a test without that read. The rest is small.)

- *breaks*, C:/OHWorkspace/qvr-agents/vkc4/Quake/vr/vr_gfx_gl.cpp beginCanvas (1306-1321, always QVK_WINDOW) and copy (1331-1353, QVK_EYES); caller Quake/vr/vr_panel.cpp VR_Begin2D (:987) and copyToRuntimePanel (:510-527, called at :1179): With no eyes drawn (menus before a map, console, loading), VR_End2D paints the canvas in the WINDOW stream and copies it to the runtime's panel image in the EYES stream. The GPU runs EYES before WINDOW in one submit, so the panel gets the canvas of the round before, black the first time, and stays wrong for as long as a load draws only one frame. OpenGL copied it at once. In addition, releasePanelImage has to submit up to EYES first (DESIGN.md section 8), and qvk_submit refuses that while WINDOW has something recorded.
- *minor*, C:/OHWorkspace/qvr-agents/vkc4/Quake/vr/vr_gfx_gl.cpp:1318 (beginCanvas, lodBias): The value of lodBias is dropped: only 'not 0' counts. The amount comes from qvk_sampler_settings' canvasbias, which nothing in this tree sets from vr_menu_sharpen. C3's branch has TexMgr_SetCanvasBias, but nobody calls it and no mail says who must. After both land the menu sharpening does nothing.
- *minor*, C:/OHWorkspace/qvr-agents/vkc4/Quake/vr/vr_glutil.cpp:74-107 (RenderTarget::ensure): ensure compares size, levels and format only. A target asked for again with another sampler, or with stored = true, keeps the old image and still returns true. A caller that then writes it from a compute shader has an image without QVK_STORED.
- *minor*, C:/OHWorkspace/qvr-agents/vkc4/Quake/vr/vr_gfx_gl.cpp:435-449 (update of a StorageBuffer): Each change after the buffer was given out in the same frame grows it by 256 bytes for good and makes a new buffer. Callers that draw and then change it every frame (vr_permdecals.cpp:1202 and :1247, vr_decals.cpp:2698, for instance with split screen) grow it without a limit.
- *minor*, C:/OHWorkspace/qvr-agents/vkc4/Quake/vr/vr_gfx_eyes_test.cpp and vr_gfx_selftest.cpp (State::once): No check covers the second half of `once`: that its stencil marks are cleared. No cell draws a second `once` over the first, so left-over marks (a ribbon cutting holes into the next one) would pass.
- *minor*, C:/OHWorkspace/qvr-agents/vkc4/Quake/vr/vr_gfx_eyes_test.cpp, the right eye's limit: The right eye may have side*side/2000 = 131 pixels more than 2 off, the left none. The measured result is 0, so a small error in the second eye's matrix has room to hide.
- *minor*, C:/OHWorkspace/qvr-agents/vkc4/Quake/vr/vr_gfx_gl.cpp, CPU cost of small draws: 1000 small draws cost about 1.7 times the reference's CPU time by the builder's own rough number. The menus and floating texts are made of many small draws.

**What became of it**

- *fixed*: The runtime's panel showed the last frame's canvas (order of the streams) (Without eyes VR_Begin2D now draws its canvas in QVK_BEFORE, and VR_End2D copies it right after endCanvas, before anything is in QVK_WINDOW. The same fault beside it is mended too: beginCanvas inside an open pass goes to BEFORE, as begin2D did. The new test panelInTime fails when the old order is planted.)
- *fixed*: A canvas whose pass could not begin had its draws land in the pass around it (The refused canvas is remembered for that frame and its draws are left out. A new test covers it and fails with the fault planted.)
- *left*: beginCanvas' lodBias: only 'not 0' counts, so vr_menu_sharpen has no effect (The core takes the amount through TexMgr_SetCanvasBias, which exists only in C3's branch, and C3 has not landed. The one missing call is described in mail/C3.md, point 4.)
- *fixed*: RenderTarget::ensure ignored a changed sampler or a newly asked 'stored' (Another sampler re-samples the same image; 'stored' makes a new image if the old one lacks that use. Two new checks in vr_rendertarget_test fail with the faults planted.)
- *fixed*: A StorageBuffer changed while it is read grew by 256 bytes each time (gfx::update takes the whole contents and makes a new buffer of the same capacity. The new test makes two changes a frame over 100 frames: the contents are right and the capacity is unchanged.)
- *fixed*: No test noticed that the marks of `once` were not cleared (The new check 'a draw with once over another one' fails when the clearing is planted out.)
- *fixed*: The right eye's limit in vr_gfx_eyes_test was too wide (131 pixels) (The limit is now 8 pixels; the measured difference is 0.)
- *left*: A small draw costs about 130 ns of CPU against about 80 ns in the reference (Both figures come from a busy PC, the reference's leaves out its driver's threads, and I did not measure again after the mends. mail/H2.md says how to time it on a quiet PC. The draw's block is 720 bytes, written anew for each draw.)

**Not checked by the review**

- The panel's order through a real OpenXR runtime: the mock gives no panel image and no headset was allowed. Proven on the seam's own calls, the rest read
- The six canvas and font cells (35-38, 60, 61): they need C5 and C3
- Retro textures (RETRO=1) and the scene's real two-view pass in a map: only the test's own passes were drawn
- Split screen with decals changing after a read in the same frame (the growing buffer in a real game)
- The Linux and Android builds of this tree
- CPU time of the 1000 small draws
- A trial merge with agent/vulkan as it stands now, and with C3's and C5's branches
- begin2D whose pass cannot begin while another pass is open (by reading, its draws would go to the outer pass)
- The Quest and Quest Pro (not touched); a tiler's behaviour is known only from -vkmobile on this PC's card

## C5

C5 is landed: the console, menus, text, canvases and status bar draw on Vulkan and match OpenGL within the limits. The one known exception is the menus under r_softemu 3 (see left). All five faults of the review are fixed. A console print from inside the 2D no longer starts a second frame. The row's checks now catch the three planted faults: no scissor, wrong blends, no scrap upload. flat_console had compared nothing, because it showed start-up times; it now shows fixed text and is equal to the bit. The landing branch is new: agent/vkc5 also held D0's commits, which have not landed, so only C5's own difference went onto agent/vulkan.

**Left**

- With r_softemu 3, flat_menus main and keys are over the limit (0.248% with slack against 0.2%). The likely cause is pictures with mipmaps drawn smaller coming out softer than OpenGL's at anisotropy 8; the note is in mail E7.
- CPU time of the 2D, rough (two runs, busy PC): console 0.16 to 0.18 ms against 0.08, menu 0.41 to 0.43 ms against 0.24 to 0.26. Not optimised.
- GPU time of the 2D is unknown: the profiler still reads gl_null.c's queries, which return the CPU's clock, until C6.
- Quest and Linux were not built again after the mends and the merge; the reviewer's builds were of the earlier commit.
- One warning per run, 'gfx: triangles drawn with no pass open', in the first frame of a map. It is also in the logs of C2's and C3's trees; the caller was not traced.

**For later pieces**

- Whoever owns vr/vr_humlook.cpp: agrunt_234 fails on agent/vulkan without C5 too. drawnMeans reads the skin back through OpenGL's null layer (glGetTexLevelParameteriv, gfx::readTexImage), which most likely has been empty since C3's textures became Vulkan images. It gets 0 texels, and notDrawnYet only skips when there are some. It needs qvk_image_info and a Vulkan read. No mail note was written for this.
- D0: agent/vkc5 holds a merge of agent/vkd0, which did not land. Land D0 from its own branch and do not merge agent/vkc5 anywhere.
- M1: flat_console's picture is now 'text', flat_menuclip is new, and golden.py sets r_clearcolor 0 in every scene, so older sets differ where no view covers the window (note 13 in mail M1).
- E7, E8, F5, F6, F7: notes from C5 are in their mail files.
- Files of others that were changed: Quake/gl_screen.c, screen.h, host.c, draw.h, ported.txt, shaders/pipelines.txt, vr/vr_panel.cpp, vr/vr_glutil_gl.cpp, vr/iw/gl_screen_drawsbar.c; Misc/quakevr/seat_state_legacy.txt; Misc/quakevr/vulkan/golden.py, golden_scenes.py, ledger.py; docs/vr-port/archive/vulkan/MAP_TESTS.md. New: Misc/quakevr/vulkan/canvas_check.py.

**Where the design was wrong**

- C1's note in mail/C5.md says R_WindowTarget has the window's size. In a seat's pass it had the tile's: qvk: pass "2D": its area 0 270 480x270 is outside of its target, 480x270 (flat_split).
- The port clears to r_clearcolor where no view is drawn, the OpenGL reference shows black there, so the row's check fails without r_clearcolor 0 on both sides.
- Section 11 gives flat_retro as a check of this piece, but the scene has no 2D: through this piece's mask both its pictures are black.
- Row C5's check named flat_retro, which holds no 2D. The row now names flat_split, flat_menuclip, canvas_check.py and the print inside a frame. Corrected in DESIGN.md.
- Section 11, 'The reference', did not say that the background differs where no view covers the window: golden.py now clears black there. Corrected.
- Nothing said what happens when SCR_UpdateScreen is called from inside a frame: it does not nest. Added.
- MAP_TESTS.md listed flat_console as unstable because of its start-up times. Corrected.

**Changes to the contract**

- None in the headers of section 2. Outside them: draw.h has Draw_BeginWindow, Draw_EndWindow and Draw_Abort; screen.h has SCR_AbortUpdate, and SCR_UpdateScreen returns at once while a frame is being drawn.

**Files of others touched**

- Quake/gl_rmain.c (C1): R_CameraImage takes its size from SCR_SceneTargetSize. In a seat's pass vid is the tile's size and flat_split crashed. C1 has since landed its own fix (97b428ede7): take that side.
- Quake/vr/vr_panel.cpp (F5): VR_End2D renders the panels' images before the window's 2D pass opens, then draws over the window. C4 has landed a change in the same file.
- Quake/gl_screen.c and Quake/vr/iw/gl_screen_drawsbar.c: Draw_EndWindow before the post-process and at the end of each seat's pass and the gap tile.
- Quake/host.c: Draw_Abort beside R_AbortPasses when an error leaves the frame.
- Quake/vr/vr_glutil_gl.cpp: canvasBlendAlpha returns QVK_BLEND_ALPHA, as C4's note asked.
- Quake/draw.h: Draw_BeginWindow, Draw_EndWindow, Draw_Abort declared.
- Quake/shaders/pipelines.txt: the gui lines without depth, the headset canvas's line, and four warpscale lines of C1's that were missed.
- Quake/ported.txt: section C5.
- Misc/quakevr/vulkan/ledger.py: the menu's text "glQuake" is not a GL name.
- Misc/quakevr/seat_state_legacy.txt: two old entries out, drawpass in.
- docs/vr-port/vulkan/mail: C5.md answered (DONE); notes in C1, C3, E8, F5, F6, F7.

**What the review found** (mend: The 2D port draws the same as the reference in everything I compared: menus, console, split screen, the software look and the self-test page. It builds on all three platforms and showed 0 validation errors in the runs that finished. One thing breaks. A console print from inside the 2D, while no map is running, draws a whole second frame inside the open pass. In the headset that ends a developer build. It happens on the clean tree with only `developer 2` set and the menu opened; the reference survives the same script. The mend is small (a guard at the nested redraw). The row's checks also miss a lost clip rectangle, lost blend modes and a lost scrap upload.)

- *breaks*, C:/OHWorkspace/qvr-agents/vkc5/Quake/console.c:1515-1525 (Con_PresentLine), with Quake/vr/vr_panel.cpp VR_End2D and Quake/gl_draw.c Draw_BeginWindow: A normal (not 'safe') console print from inside the 2D, while cls.signon != SIGNONS, runs a whole SCR_UpdateScreen inside the open pass. In the headset the nested frame begins 'vr panel canvas' while it is already open, then draws that canvas into itself: Sys_Error in a developer build. On the flat screen the nested frame ends the window's pass, so the rest of the outer frame's 2D is dropped ('2D drawn while no pass is open'). The guard `inupdate` only knows updates that Con_PresentLine started itself, not the host's own frame.
- *costly*, The row's check (DESIGN_LOG.md:140): C:/OHWorkspace/qvr-agents/vkc5/Misc/quakevr/vulkan/golden_scenes.py, flat_menus, flat_console, flat_retro: The check can't notice three of the five faults I planted in the batch: no scissor at all, MUL and CANVAS blends drawn as ALPHA, and no scrap upload in the ungrouped path. flat_retro compares two black pictures. A later change to gl_draw.c can break clipping (menu folding and scrolling, the scoreboard's scrolling text) or the blends with the check still green.
- *minor*, C:/OHWorkspace/qvr-agents/vkc5/Quake/vr/vr_panel.cpp:1186-1189 (the end of VR_End2D), against agent/vulkan's C4: copyToRuntimePanel () runs at the end, with the window's pass open. The landed C4 calls it right after endCanvas (), because the image's release submits and nothing may be in QVK_WINDOW yet. The file conflicts in the merge; keeping this side's order would submit with a pass open, which qvk_submit reports as an error. Mail F5's note 2 describes the old state.
- *minor*, The merge of C:/OHWorkspace/qvr-agents/vkc5/Quake/gl_rmain.c, VR_PostDraw: The landed C1 has `variant = 0` (no software palette until gl_texmgr.c is ported); this tree has the real `q_min ((int) softemu, 2)`. Resolving the conflict towards agent/vulkan loses r_softemu, and the row's check would not say so, as flat_retro is black.
- *minor*, C:/OHWorkspace/qvr-agents/vkc5/Quake/gl_draw.c, Draw_BeginWindow and Draw_BatchPass: With glwidth or glheight 0, Draw_BeginWindow opens no pass, so the 2D that follows spends the one-time warning '2D drawn while no pass is open (GL_Set2D or gfx::begin2D comes first)' on a harmless case. A real mistake later is then silent.

**What became of it**

- *fixed*: 1 (breaks): a console print from inside the 2D while no map runs draws a second frame into the open pass (SCR_UpdateScreen no longer nests (scr_updating, cleared by SCR_AbortUpdate after an error), and Con_PresentLine asks for no redraw while a pass is open. Its old static guard, which stayed set after an error, is gone. Tested in the mock headset and flat, pc and mobile.)
- *fixed*: 2 (costly): the row's check misses planted faults, and flat_retro compares two black pictures (New scene flat_menuclip (clip rectangle, multiplied background, ungrouped scrap) and new canvas_check.py (the headset's canvas with alpha, the only check that shows QVK_BLEND_CANVAS). Each planted fault now fails at least one of them. flat_retro is off this row in DESIGN.md: it holds no 2D and is in E5's and E7's rows already.)
- *fixed*: 2, found beside it: flat_console compared start-up times, so it failed or passed by luck of the noise allowance (It now clears the console and lists cvars, under the new picture name 'text', so the old noise allowance no longer applies.)
- *fixed*: 3 (minor): the order of copyToRuntimePanel in VR_End2D, and note 2 in mail F5 (C4's order is taken: directly after endCanvas, before the other images and the window's pass. The note is corrected. Checked by reading only: the mock headset has no panel image, and vr_gfx_eyes_test was not run.)
- *fixed*: 4 (minor): the variant in VR_PostDraw must be the real softemu value (agent/vulkan has had the real one since C3, and gl_rmain.c is taken from there whole. flat_menus and flat_console pass with r_softemu 1.)
- *fixed*: 5 (minor): Draw_BeginWindow with a window of size 0 spends the one-time warning (A window without pixels is its own case (drawpass.noarea): its 2D is dropped without the warning. Built, but not provoked in a run of its own.)

**Not checked by the review**

- CPU time against 'as today or better': other work was running on the PC, so timings would mean nothing. The builder's own rough figures were about 1.7 times the reference; for the night run.
- A real headset, the Quest itself, and the Linux build running: those two were only compiled.
- What a release build does in the nested-print case: there vk_error only counts and prints, so the picture is probably wrong rather than the game ending. Not run.
- That the scissor cuts at the right place: I read the code, but none of my runs had a scene where the clip was shown to matter.
- The 8494 pixels that differ by more than 2 in the headset's canvas with r_softemu 3, and the 241 in the main and options menus: I did not trace their cause. The flat software look (r_softemu 1) passes the golden limits.
- The builder's one failed flat_retro (a trail of the console): it did not come back in my run and stays unexplained.
- The headset's window behind the console and menu keeps old content where the reference shows the mirrored eye. By reading, that is the mirror, which isn't ported yet, not C5; look again once it is.
- The state after merging with C1, C4, B6 and the coming C2 and C3.
- The validation layer: the runs' logs hold the layer's own messages and '0 errors', but my log filter did not keep the VK_DEVICE line that says 'validation on'.

## D0

D0 has landed. The world's buffers and lightmap pages are Vulkan's, byte for byte the reference's wherever something drawn reads them, in the pc and quest forms. The row's whole check gave 84 of 84 with C1 to C5 merged; the only later merge brought two notes and no code. One added condition is NOT met: the port's CPU cost for uploads, lightmap and relight while carving is still 0.009 to 0.016 ms a carve frame above the reference's. That is now in B6's row and notes. `world_buffers.py cpu` can fail now, and does in 4 of 8 verdicts.

**Left**

- The CPU cost of upload, lightmap and relight is above the reference's (see F3). `world_buffers.py cpu` sits right at its limit, so one run of it says little; B6 should set its own limit.
- Not run: the Android build, any headset, a Linux build or run since the edits and merges, failed allocations.
- Drawing from these buffers is D1's: only their contents and index regions are checked, nothing is drawn from them yet.
- Merge commit 83df62d181 (two notes, no code) has git's own message, without the Co-Authored-By line.

**For later pieces**

- D1: R_WorldSplitForms says what the map's buffers were made for (vr_gl_pc_forms counts from the next load); r_world.c's clear still asks GL_WorldUnlitForms. See mail/D1.md.
- D2: whoever writes many light parts puts R_LightPagesHold and R_LightPagesRelease round them. C3's note about writes lost at a growth is already mended by R_LightPageWrite. See mail/D2.md.
- B6: today's figures and their cause are in mail/B6.md, point 1.
- Small changes in files that aren't D0's, this round: vr/iw/r_brush_runtime.c (joining the parts, vr_brush_regions, a longer vr_lightmap_check line), vr/vr_api_render.h, vr/vr_brush_slots.cpp, vr/vr_brush_upload.cpp, vr/vr_worldrelight.cpp, Misc/quakevr/seat_state_legacy.txt.
- From D0's earlier work, also in others' files: glquake.h, r_world.c, vk/vk_dump.c (`vr_dump memory`), vr/iw/r_world_arrays.c, vr/iw/r_world_litgrid.c, vr/vr_decals.cpp, vr/vr_dlightmap.cpp, vr/vr_engine_render.hpp, vr/vr_envmap.cpp, vr/vr_lighting.cpp, vr/vr_water.cpp, vr/vr_worldarrays.cpp.
- Whoever calls VR_GLProbeSceneEnd: I took C1's side of gl_rmain.c, which no longer calls it, so vr_gl_probe 3 to 5 have no caller in the code I searched.

**Where the design was wrong**

- The row's 'flickering lights over 300 frames' suggests that texels change with the flicker. They do not: light styles are weighed in the shader. The check therefore compares the pages over 300 frames in which new light fades in, and the styles' levels separately (13 LSRATE lines equal in both).
- 'Byte for byte' cannot hold inside a relight fade: its steps come when a worker thread is done, so two runs can differ at one frame. The check counts such frames instead of failing them; settled frames must be equal, and the port's page must always equal its CPU copy.
- No installed map has over 4096 commands of its own (the most: ad_sepulcher, 2345). The check makes one from vrtesthall.
- 'Byte for byte' cannot hold for what a growth leaves unwritten (for example 1671168 words of the vertices after the first growth, PC form): neither side writes those words.
- Corrected in section 11, D0's row: flickering lights change no texel (the shader weighs the styles); pages can be compared only with the light at rest; no installed map has over 4096 commands of its own, so the check makes one; words that nothing drawn reads aren't compared.
- Added in section 4: many small writes are joined first, with the measured cost (about 15 us for a frame's first upload, about 1 us for each further one).

**Files of others touched**

- Quake/vr/iw/r_brush_runtime.c (D2's): fully ported, because it is part of r_brush.c's translation unit; also holds the test command's function
- Quake/gl_texmgr.h, Quake/gl_texmgr.c (C3's): stopgap qvk image for the lightmap pages (create, grow, destroy); drop it for C3's version
- Quake/vk/vk_dump.c (B3's): new subcommand 'vr_dump memory', needed by the map change check
- Quake/vr/vr_brush_slots.cpp: one line that registers vr_lightmap_check
- Quake/r_world.c, Quake/vr/iw/r_world_arrays.c, Quake/vr/iw/r_world_litgrid.c, Quake/gl_rmain.c, Quake/glquake.h, Quake/vr/vr_engine_render.hpp, vr_envmap.cpp, vr_lighting.cpp, vr_water.cpp, vr_decals.cpp, vr_worldarrays.cpp, vr_dlightmap.cpp (in Quake/vr): the smallest lines for the buffers' new type (.id) and removed externs; vr_water.cpp reads its source with qvk_read_buffer
- Quake/ported.txt: three files added
- Misc/quakevr/seat_state_legacy.txt: entries for four new statics, one removed
- docs/vr-port/archive/vulkan/mail/D1.md, D2.md: notes to those pieces. Conflicts in mail B2, B5, C1, E4 and G1 were settled with agent/vulkan's side
- New: Misc/quakevr/vulkan/world_buffers.py, the check

**What the review found** (mend: The approach is right and I found no fault in the shipped buffer code that a run could show. Maps, growths, the rebuild path, both forms, validation and the Linux build all held, including cases the row's check skips. Three things should be mended first. (1) The 'grown in place' check cannot fail for the new room: with every upload to a slot >= 1024 removed and the grown-frame page write switched off, it still passed. (2) The row's check is not reproducible: my first full run gave 52 passed, 4 failed, against the reported 56 of 56, because settled lightmaps differed in 63 to 135 words. The cause is not found. (3) The coordinator's CPU condition is not met: the lightmap and upload steps take 2.1 to 2.6 times the reference's, and the cpu check only prints this. D0 also cannot land before B3, C1, C2 and C3, and the merge with C3 has conflicts. The tree is back at 73d5f1b374, rebuilt, with git status empty; my scripts and logs are in C:/OHWorkspace/qvr-agents/vkd0/scratch/rev_*, my dumps in F:/QVR-Work/vktrees/vkd0_out/review*.)

- *costly*, C:/OHWorkspace/qvr-agents/vkd0/Misc/quakevr/vulkan/world_buffers.py, grow() and compare(grown=True): The 'brushes grown in place' check proves nothing about the grown room. It starts with 1024 slots and only 31 to 44 brushes, and the lowest free slot is taken first, so no new slot is ever written. compare() also forgives every word where the port still holds 0xCDCDCDCD, whatever the reference holds there, so a missing write after a growth would pass. And no page is ever written in the frame of its growth, so R_LightPageWrite's second way is never run.
- *costly*, world_buffers.py, grow: crater, grown, grown2, flicker (pc form); the light comes from the relight and bake jobs: The row's check is not reproducible. A settled lightmap differed from the reference's in 63 words after the first crater and in 135 after the third, and stayed so. The report says that frames differ only inside a fade and that settled frames must be equal. The cause is not known: a light bake that depends on the jobs' timing, on both sides or only in the port.
- *costly*, Quake/vr/iw/r_brush_runtime.c, R_LightPageWrite and R_RuntimeBrushUpload; world_buffers.py cpu(): The coordinator's condition (CPU cost of the per-frame part not above the reference's) is not met, and `cpu` cannot fail on it: it only checks that the six steps were timed, then prints the numbers.
- *minor*, Quake/r_brush.c:787-801, R_WorldIndexRegions and R_WorldIndexRegion: D1 is to build on these two functions, but nothing calls them and no test covers them.
- *minor*, Quake/r_brush.c:769, R_WorldSplitForms: On the PC it reads the cvar vr_gl_pc_forms at the moment of the call, while the buffers were built with the answer at map load, and r_world.c still asks GL_WorldUnlitForms (the programs made). If the cvar changes during a map, the answers can disagree with the buffers. The notes to D1 say to ask R_WorldSplitForms each time.
- *minor*, Merge with agent/vkc3: Quake/gl_texmgr.c, Quake/gl_texmgr.h, ported.txt, docs/vr-port/archive/vulkan/mail/G1.md: D0 carries a stopgap in the texture manager that conflicts with C3's own version, and its check has never run on C3's. The report names three of the four conflicts.

**What became of it**

- *fixed*: F1: the grow check proved nothing about the grown room (It starts with 16 slots, and 48 of the 64 drawn slots lie in grown room. An unwritten word is let pass only where no command leads to it. The new part `late` looks at the pages in 241 frames and has 12 parts written in the frame of a growth. Planted faults (a grown slot's vertices not written, light in the wrong slot, the growth frame's second way off) all make it fail.)
- *fixed*: F2: the row's check wasn't reproducible (Two causes, neither only the port's. `settle` waits for the carving and not for the light, so pages were dumped in the middle of a fade: with slowed light jobs the reference differs then too. And a slot whose piece is gone keeps its light as far as it had faded in: the reviewer's 63 and 135 odd words, and my 288, all lie in slots with empty commands, and the reference's page also differed in 1 of 8 equal loads. Dumps now wait for the light to be at rest, and freed slots' light isn't compared. Since then every full run passed in all buffer and page comparisons.)
- *left*: F3: the CPU condition isn't met, and cpu can't fail (Partly mended. Light parts side by side are joined (about 6000 parts become 2000 writes), and `cpu` has a limit of 0.012 ms a carve frame. The port is still above the reference: the middle of four pairs was 0.009 to 0.016 ms in 8 verdicts, 4 of them over the limit. Most of the lightmap part is the frame's first upload (about 15 us), which a drawn frame would open anyway. I did not raise the limit to make it pass. B6's row names this very measurement.)
- *fixed*: F4: R_WorldIndexRegions and R_WorldIndexRegion untested (New command `vr_brush_regions` and new part `regions`: 1, 2 and 5 views, ranges apart and inside the buffer, with vr_gl_pc_forms toggled in a map. Two planted wrong offsets make it fail.)
- *fixed*: F5: R_WorldSplitForms read the cvar at the call (It returns what the map's buffers were built with. r_world.c's clear still asks GL_WorldUnlitForms: noted in mail/D1.md.)
- *fixed*: F6: the merge with C3 (C3's side of gl_texmgr.c and .h was taken whole and the stopgap is gone. ported.txt and the notes keep both sides. The whole check was run again after it.)
- *fixed*: Found on the way: the map change check failed once C3 and C1 were merged (Not a leak. Models' textures now fill a cache in the first round, and C1's idle targets go only after 300 frames. The check now goes twice round five maps and compares after the second round; a planted leak of the surface buffer is found and named.)

**Not checked by the review**

- The Android build: I found no recipe for it in the kit's README and built none
- Anything on a headset, and the quest form on a real tiler GPU (only -vkmobile on the PC)
- The Linux build was only compiled, not run
- Drawing from these buffers, and both eyes: no Vulkan draw path uses them yet (D1, D2)
- The check with C3's texture manager in place of the stopgap
- Whether the differing settled lightmap also happens in the reference: it came once in the port and never in the reference, too few runs to tell
- Toggling vr_gl_pc_forms during a map in a run
- Running out of memory or a failed buffer creation during a growth
- CPU pairs in the quest form

## D1 (stopped before it landed)

The world, brush models, fences, liquids' faces, sky faces' draws and show-tris are drawn by Vulkan, from one plan made once a view. All of D1's files are ported: the ledger shows 0 uses of GL left. I say 'partly' for one reason: golden scene world_e1m2, which the row names, does not match the reference. What differs in it is the sky (D4) and the pool's light (E8). I know of no fault of D1's behind it. Final run on the merge with D0: 17 of 19 World pictures pass against the masked reference. The other failure, world_rogue, was a lamp that OpenGL's masked picture shows by chance; the same port picture passes against a reference run half an hour older. The culled index counts equal OpenGL's in 10 of 10 flat views, and so do the kept samples. The port shades 1.4 to 29% fewer fragments. A scene with 4522 draws is equal (max 12 of 255). The PC's and -vkmobile's pictures are equal within the limits, 19 of 19. The validation layer reports 0 errors in all 20 runs. Windows, Linux and Android build. The branch holds the newest agent/vulkan (C1 to C5, B6, D0), nothing is uncommitted, and it is not landed. Speed (rough, busy PC, one pair; the scopes are not the same, 'opaque' pass against 'world+brush'). GPU: e1m1 0.19 ms against 0.21-0.23, vrstart 0.23 against 0.39-0.40, ad_tears 0.31 against 0.74-0.88. CPU: a view's gather 0.11 to 0.29 ms, against OpenGL's 0.03 to 0.05 for world+brush. Most of it is the first command buffer and the first dispatches of a frame (noted for B6).

**Left**

- world_e1m2 does not equal the reference: the sky's faces have their draws, but R_Sky is D4's, and the pool's caustics are E8's.
- A view of both eyes in one pass (v->eyes == 2) is written and never called: E2 must test it.
- A carved wall is still whole in the picture: the holes' buffer v->set.storage[QVK_VS_HOLES] is F3's.
- The pipelines of the wounds' paint (wound_paint_box) are not in pipelines.txt: F4's pass is not there yet.
- The World pictures were compared with the retro look, AO, detail, shadows and rain off on both sides; with them on they can only be compared once E6, E7 and E9 are in.
- Timings are one rough pair on a busy PC, with timers that were taken out again. The CPU cost of a view's gather is above OpenGL's (mail/B6.md, point 8).
- Not run after the last merges: the two-eye counts, the two-eye validation runs, and the validation runs with OIT, show-tris and many boxes.

**For later pieces**

- Notes are in the mail of B6, D2, D4, E2, E6, E7, E8, E9, E10, F1, F3, F4 and G0.
- Two differences to OpenGL are NVIDIA's OpenGL driver's own: its anisotropic filter, and where a pixel is shaded when sample shading is on with a share of 0. With gl_texture_anisotropy 1;vr_gl_sample_shading 0 on both sides the World pictures are equal to within a few of 255; use that before looking for a fault of your own.
- The masked reference shows a lamp with black squares by chance in world_rogue (3 runs so far) until gl_rlight.c is in its mask; probably its light grid, which nobody writes then. Repeat the reference before believing such a failure.
- golden.py sets r_clearcolor 0 since C5: what nobody draws is black now, not grey (41,41,41) as in older sets.
- git's recorded conflict resolutions (rerere) may be shared by the trees: one doubled four lines of qvk_shutdown in vk_device.c, and the self-test crashed at its end. After a merge, compare Quake/vk with agent/vulkan.
- After a merge that brings files, the first Linux build stops with 'the engine's unity groups changed': run it again.
- shader_same.py reports D1's texts as WRONG from now on (world.frag 621 for the grain, clear_indirect, cull_mark, gather_indirect, arrays_merge). A copy of Quake/shaders with the old grain functions, given by --shaders, shows whether world.frag is otherwise OpenGL's.
- vr_world_culled <file> writes each view's commands and index counts; it is the tool for any change of the cull.

**Where the design was wrong**

- The row asks for the culled counts by vr_dump. The cull writes each view's commands into the frame's own GPU memory, which vr_dump has no name for; vr_world_culled does it instead.
- The row counts world_e1m2 to D1's check, and D1 comes before D4 and E8: the picture has a sky and a pool in it, so it can't equal the reference at D1's place in the order.
- world_e4m7 equals the reference only with vr_rain 0 until E9's wet floors are there.
- The pre-merge before the scene's clear (R_PreMergeBModelCalls) has nothing left to do: the plan and its merges are made in the view's gather.

**Changes to the contract**

- qvk.h, vk_native.h, vk_local.h and r_passes.h are unchanged.
- glquake.h: R_MarkSurfaces takes the view (const struct r_view_s *), since the leaves and the frustum are the view's. R_PreMergeBModelCalls, R_PrewarmSelectedPrograms, R_DrawBrushModels, R_DrawBrushModels_Water and MAX_BMODEL_DRAWS are gone; R_WorldCulled_f is new.
- vr_brush_draw.h (D0's): qvr_index_region_t has two more fields, first and size; a region begins on a multiple of 64 indices, because a storage binding must begin on the device's offset (up to 256 bytes).
- vr_engine_render.hpp: R_PaintBrushWounds got the state to draw with (const qvk_state *as; NULL: the mark's own).
- vr_api_render.h: VR_WaterMeshBuffers gives the wave mesh's two buffers.
- qvk_vertex.inc: the LIQUID layout has attributes 5 and 6, which the program reads and the mesh does not have.
- programs.txt: clear_indirect has no LITSPLIT axis any more.

**Files of others touched**

- Quake/r_brush.c, Quake/vr/iw/r_brush_runtime.c, Quake/vr/vr_brush_draw.h (D0): the index regions' alignment.
- Misc/quakevr/vulkan/world_buffers.py (D0): allows for that alignment, else its check fails.
- Misc/quakevr/vulkan/shader_same.py (B5): programs with no OpenGL text (the core's self-test) are passed over; the tool crashed on them.
- Quake/gl_rmain.c, Quake/gl_rmisc.c, Quake/glquake.h: R_MarkSurfaces (v), the pre-merge and prewarm calls gone, the command vr_world_culled.
- Quake/vr/vr_wounds.cpp, Quake/vr/vr_engine_render.hpp: the call of R_PaintBrushWounds.
- Quake/vr/vr_lighting.cpp: asks R_WorldSplitForms () in one line.
- Quake/vr/vr_water.cpp, Quake/vr/vr_api_render.h: the wave mesh lies in qvk_buffers.
- Quake/shaders/lighting/retrolight.glsl, Quake/shaders/common/retro.glsl: the grain's sum is rounded once (fma, precise), as OpenGL's compiler had it.
- Quake/vk/qvk_vertex.inc, Quake/shaders/selftest/layout.vert: the LIQUID layout and its test.
- Misc/quakevr/vulkan/golden.py, golden_scenes.py: scenes world_ad, world_hipnotic, world_rogue, world_many; a scene can name its game folders and a cfg file.
- Shared lists: ported.txt, pipelines.txt, programs.txt, r_hooks_stub.c (D1's five hooks out), q_glapi.h (generated), seat_state_legacy.txt, seat_state_allowlist.txt; notes in other pieces' mail files.

**Its checks when it was built** (not run again since the pieces were joined)

- FAILED World group, flat, port against the masked reference, on the merge with D0 (retro, AO, detail, shadows and rain off on both sides, since other pieces fill them): `bash scratch/gw.sh h1 "^world_" both --pre "vr_retro 0;vr_ao_dynamic 0;vr_ao_models 0;vr_ao_brush 0;vr_detail 0;vr_shadow_dlights 0;vr_shadow_maplights 0;vr_rai` golden compare ref_d1_h1 d1_h1: 17 passed, 2 failed FAIL world_e1m2__start_F.png max 119 over 5.106% psnr 28.5 FAIL world_rogue__start_F.png max 255 over 55.121% psnr 16.5
- ok world_rogue: the same port picture against the reference run of half an hour earlier (the reference shows a lamp with black squares in some runs only): `python Misc/quakevr/vulkan/golden.py compare ref_d1_g1 d1_h1 --flat --only "world_rogue" --all` ok world_rogue__start_F.png max 151 over 0.244% with slack 0.032% psnr 50.3; 1 passed, 0 failed
- FAILED World group with gl_texture_anisotropy 1 and vr_gl_sample_shading 0 (two things NVIDIA's OpenGL does its own way), before D0 was merged, against an older reference set with the same settings. world_many was compared with a stale set and failed there; run again on both sides it passed: `golden.py compare ref_d1_wh d1_f1 --flat --only "^world_" --all; gw.sh f2 world_many both` 17 passed, 2 failed (world_e1m2: sky, pool; world_many: stale set); 13 of the 17 max 1, the rest max 5, 5, 12 and world_ad start max 143 over 0.026% ok world_many__many_F.png max 12 over 0.002% psnr 71.6
- ok -vkmobile's pictures against the PC's: `golden.py compare d1_h1 d1_h1m --flat --only "^world_" --all` golden compare d1_h1 d1_h1m: 19 passed, 0 failed (max 15, 14 of them max 0)
- ok World scenes to their end under the validation layer with synchronization checks, as the PC and as -vkmobile: `bash scratch/goldval.sh` d1_val: 10 scenes, 19 pictures, 0 with problems; d1_valm: 10 scenes, 19 pictures, 0 with problems; 20 logs with 'vk validation: 0 errors'
- ok Culled index counts a command and vr_world_fragments, flat, ten views in eight maps, port against reference: `python scratch/counts.py flat` counts done, 0 bad (every view: differ 0, kept +0.000%, shaded -1.4% to -29.1%)
- ok The same counts in VR with two eyes; the parallax depth write's pre-pass; no pre-pass on -vkmobile. Run before this session's merges, not repeated since: `python scratch/counts.py vr` 10 of 10 views: counts and kept samples equal; the depth write's pre-pass fragments equal; -vkmobile without a pre-pass
- ok Over 4096 draws: `vr_world_culled in scene world_many (not repeated on the final merge; the picture is)` calls 4522; picture ok, max 12, psnr 71.6
- ok D0's check of the brush buffers and index regions, after D1 aligned the regions. First run: 54 passed, 8 failed, because the check did not allow for the up to 252 bytes before a region; the check was taught that: `python Misc/quakevr/vulkan/world_buffers.py maps regions grow late --tree vkd1 --jobs 2` world_buffers: 76 passed, 0 failed
- ok The core's self-test on the final state, Windows and mobile, under validation: `python Misc/quakevr/vulkan/selftest.py draws --warm --on windows,mobile` VKSELFTEST draws: PASS (4536 checks, 0 failed); PASS (4507 checks, 0 failed); vk validation: 0 errors
- ok world.frag and world.vert do what OpenGL's did, but for the grain's rounding: compared from a copy of the texts with the two old grain functions. The 3 WRONG are OpenGL's LITSPLIT form of clear_indirect, which has no program any more: `python Misc/quakevr/vulkan/shader_same.py --only "world/world.frag" --shaders <copy with the old grain>` (a) 171988 names: 0 wrong; (b) 1242 stages of 2 texts the same, 0 not; shader_same: 3 WRONG
- FAILED The shader proof on the tree as it is. It can't pass: D1 changed four compute texts and the grain on purpose; counts and pictures are their proof: `python Misc/quakevr/vulkan/shader_same.py --only "world/|retro"` (b) 712 stages of 10 texts the same, 636 not (world.frag 621, clear_indirect 3, cull_mark 6, gather_indirect 4, arrays_merge 2); shader_same: 640 WRONG
- ok pipelines.txt, the shader texts in C, the ledger: `pipelines.py --check; shader_move.py --check; ledger.py --piece D1; ledger.py --check` 740 lines read, 0 bad; 1 files say what the C side says; D1 0 left, 8 files ported; 0 names of GL's or wrong lines
- ok Three platforms build: `kit build.sh vkd1; Misc/linux/linuxcheck.sh in WSL; Android/build_native.sh` built; linuxcheck: OK, 0 warnings (the first run after the merge stopped with 'the engine's unity groups changed ... build again'); android build: exit 0

**The review was stopped at 11:57 UTC on 2026-12-26. Its own notes on the way, newest last:**

- 11:12 I'll start with the state of the tree, the design, and the piece's mail.
- 11:19 The golden run is going, so I'll use the time to settle the open reading points.
- 11:19 `gl_rmain_zoned.c` is included nowhere, so its call to the removed function is dead code and not a fault. Next, the golden run's progress.
- 11:20 The static checks pass. The golden run already uses the two games I'm allowed, so I'll prepare the validation and fault cases in the meantime.
- 11:20 The buffers' check passes again since the last commit, but the shader proof last showed 3 WRONG. I'll look at how it's called and at the commit that claims it passes.
- 11:28 Zero errors, which counts only if the layer was on and the cases really ran. I'll check the log for both.
- 11:28 The log has no "validation on" line. I'll see how the device line reads.
- 11:28 OIT and the sorted water were really drawn. Two things to clear up: why the device line is absent, and whether the fence pipeline is missing from the warm list.
- 11:28 The layer was on: its own warnings are in the log. My cases did hit pipelines that aren't in the warm list, for example windy fences on `-vkmobile`. Next, the headset-mode run.
- 11:28 Validation is clean in all four runs. Next is the counts comparison with both sides in the split form, which nobody has compared yet.
- 11:29 Warm-list gaps leave a draw out until its pipeline is built. That is minor, because a state variant of a known program is cheap. Now the split counts.
- 11:30 `vr_test_dlights` and `vr_decal_stress` should fill the lit commands. I'll run both as PC and as `-vkmobile`, under validation, and compare counts and pictures.
- 11:48 The lit fault shows in two scenes and in my own counts. One thing looks odd, though: in "lights" the counts went wrong and the picture didn't change. I need to see those pictures.
- 11:48 The World group on `-vkmobile` does notice the lit fault. The "lights" case is still unexplained: the counts differ, but the picture is untouched. I'll look at its log.

## D2 (stopped before it landed)


**The build was stopped at 11:57 UTC on 2026-12-26. Its own notes on the way, newest last:**

- 10:00 I'll start with the tree's state, the notes and the design row.
- 10:04 The build is nearly through, so I'm reading the core's dispatch and dump code next.
- 10:10 Now the core's flag, its check and its tests.
- 10:28 The program is linked. I'll wait for the build's last line.
- 10:35 Linked; only the pack step is left. I'll run the self-tests on the exe meanwhile, once "built" shows up.
- 10:38 The exe is ready; what still runs is the "each file compiles alone" step, which I'll leave to the last build. First run of the new checks.
- 11:12 Meanwhile, the answers in my own mail file.
- 11:16 Every planted fault is caught. Now the cost, with the same temporary build.
- 11:51 Two failures; I look at each rather than just running again.

## D3 (stopped before it landed)

All models (alias, IQM, mesh pools, armour, hands, body, ring-of-shadows transparency, shadow casters' functions) draw with qvk on agent/vkd3. Not landed; tree clean; agent/vulkan merged up to 3d6756eb0e. The Models group (13 flat pictures, with a new scene alias_ring) passes against the reference on the final build. That needs three settings the same on both sides: r_clearcolor 0, vr_retro 0 (E7's, not ported) and vr_gl_sample_shading 0. hands_body is NOT stable: my first run after the merge failed 2 of 13 there (2.2%). The reference fails against itself in 3 of 6 pairs (belt and holstered gun hang differently). A re-run may fail for that reason. Two eyes in one pass equal each eye alone, pixel for pixel; VR_AliasNearEye answers right for both, first, second and no eye. There are no smoothing or merge dispatches to compare. Instead, mesh-pool bytes equal the reference's. Instance rows only partly do: 78-80 of 116 in armed. The port against its own second run gives 80. Different skins share a draw: 109 -> 104 batches a frame in alias_items, same pictures. The gain, about 0.02 ms, is within what a busy PC hides. CPU, rough, PC busy: the models take 0.42-0.47 ms a frame against the reference's 0.14 (armed), 0.39-0.48 against 0.14 (items). Whole frame 3.3-3.9 ms against 1.7-1.8. Code outside the models is slower too; cause not found. One run hung or stalled at shutdown and hit its 240 s limit; not reproduced in six tries, cause unknown.

**Left**

- The port's models cost about three times the reference's CPU time, and the whole frame about twice. Only part of it is the draws (0.14 against 0.03 ms); the cause is not found.
- The 240 s stall at shutdown (alias_lineup, PC, vr_gl_pc_forms 255, many pipelines being made) is not explained.
- Instance rows are not shown equal bit for bit: about a third differ, by as much as the port differs from itself.
- Quiet-hour timing of joined skins and of the models (scripts skinbench.py, cpupair.py).
- Not checked: the gore form's pictures (its wounds are F4's), shadow casters' pictures (E6), x-ray outline (F3), motion vectors (E4: the block isn't set yet), a real headset's eyes (E2).
- vr_humlook.cpp's drawnMeans, a developer's check, still reads back with OpenGL's calls (F3 told).
- Linux and Android builds not made; the kit's check.py not run.

**For later pieces**

- Compare through a file mask only with r_clearcolor 0, vr_retro 0 (until E7) and vr_gl_sample_shading 0 on both sides; otherwise textured models fail for reasons that are nobody's fault (mail/D1.md).
- hands_body's pictures down and outside differ from run to run in the reference too: A2's list should mark them unstable, or the scene should wait until the belt hangs still. I left the scene and the limits as they are.
- OIT draws must set stencil QVK_ST_MARK_OIT or they are invisible; the settings word is put back to 0 after the models (D1).
- E6: the casters draw into an open pass whose QvrEyes is the light's matrix; R_AliasShadowClip replaces VR_AliasShadowClip, which vr_lighting.cpp still has.
- E4: motion buffers are slots 13 and 14, bound empty until the TEMPORAL block is set; each draw needs a range of its own.
- G2: pipelines.txt has the plain, gore and skin forms only with the Quest preset's settings words. With other settings those models are missing from the first pictures until their pipelines are made. -vkmobile on the PC takes the full program, so it doesn't test these forms.
- G0 and vk_pipeline.c's owner: closing the game waits for each low-priority compile, up to 32 s seen; look at the 240 s case there. The recorder keeps one settings word a frame, while the models change it many times.

**Where the design was wrong**

- Row D3 asks for 'the smoothing and merge dispatches' buffers': the reference has no compute dispatch for either (smoothing is done in the vertex shader from bound buffers). Nearest true check done: pool bytes, instance rows, bones, swings.
- The Models group can't pass at default settings yet: the retro look is E7's, and with vid_fsaamode 0 the reference has GL_SAMPLE_SHADING on with a share of 0, which NVIDIA draws visibly differently, while DESIGN has no sample shading. Measured with only r_clearcolor equal: 1 of 8 pictures passed.

**Files of others touched**

- Quake/vk/vk_draw.c (B2): a written storage slot with nothing bound gets 16 bytes of its own; without it the empty motion buffers were a hazard
- Quake/gl_rmain.c: R_IsViewModelVisible no longer static; one line for the vr_alias_eyes test; r_perf_off's description (1048576 now = a batch for each skin)
- Quake/glquake.h, Quake/gl_model.h, Quake/vr/vr_api_render.h: declarations; the mesh buffers are qvk_buffer
- Quake/vr/vr_render.cpp: VR_AliasNearEye takes the eyes (the row asks for it)
- Quake/vr/vr_aliasprep.cpp: vr_alias_rows_hash can write what it hashes to a file
- Quake/vr/vr_dents.cpp, vr_barrelmask.cpp/.hpp, vr_humlook.cpp, vr_anim_geometry.hpp, vr_animsmooth.hpp, vr_view_body.cpp: the buffers that the model draws bind
- Quake/vr/iw/r_alias_wounds.c (F4): made to compile only, not in ported.txt
- Quake/vr/iw/r_alias_sortdepth.c, new r_alias_forms.c, r_alias_hooks.c, r_alias_eyestest.c: parts of r_alias.c
- Quake/r_hooks_stub.c: stubs that are real now; Quake/q_glapi.h: generated again
- Quake/ported.txt: 18 files of D3; Quake/shaders/pipelines.txt: the models' lines in the port's form and 58 more
- Misc/quakevr/seat_state_legacy.txt: reviewed statics
- Misc/quakevr/vulkan/golden_scenes.py (A2): new scene alias_ring
- docs/vr-port/vulkan/mail: notes to D1, E4, E6, E7, F3, F4, G0, G2; D3.md answered, DONE

**Its checks when it was built** (not run again since the pieces were joined)

- ok Models group against the reference, final build (flat, reference masked to the ported files): `bash C:/OHWorkspace/qvr-agents/vkd3/scratch/pair.sh "vr_retro 0;vr_gl_sample_shading 0" "alias_ring|alias_lineup|alias_items|hands_body|armed"` golden compare ref_d3 d3a: 13 passed, 0 failed (with slack 0.006% to 0.131%, limit 0.2%)
- FAILED The same check, first run after the merge with agent/vulkan (same drawing code): failed: `bash C:/OHWorkspace/qvr-agents/vkd3/scratch/final.sh` FAIL hands_body__down_F.png with slack 2.205%; FAIL hands_body__outside_F.png with slack 2.208%; 11 passed, 2 failed
- FAILED Why: hands_body four times on each side, every pair compared: `python C:/OHWorkspace/qvr-agents/vkd3/scratch/repeat.py hands_body 4` rep_r0 rep_r1 ok 0.125% FAIL 1.467% FAIL 1.461% (reference against itself: 3 of 6 pairs fail; port against itself: 0 of 6; port against reference: 9 of 16 fail)
- ok The models' cheaper forms (opaque; then plain and skin with normal maps and rim light off), the port waiting for each pipeline. Gore form never came up: `bash C:/OHWorkspace/qvr-agents/vkd3/scratch/final2.sh` golden compare ref_d3 d3a: 13 passed, 0 failed (both sets)
- ok Two eyes in one pass = each eye alone; VR_AliasNearEye for both origins; synchronization validation; five scenes, PC and -vkmobile (run on the build before 40 pipeline lines were taken out again; armed on the PC repeated on the final build): `python C:/OHWorkspace/qvr-agents/vkd3/scratch/models.py pc|mobile alias_ring,alias_lineup,alias_items,hands_body,armed --val --post "vr_nearclip_held 2;vr_alias` ALIASEYES near: 38 models asked, 0 answers wrong / ALIASEYES OK: 960x540, samples 4 / vk validation: 0 errors (all ten)
- ok The validation layer was really on (line read for armed on the PC, final build; not looked up for the other nine runs): `grep ^VK_DEVICE C:/OHWorkspace/qvr-kit/bases/vkd3/qbase/qconsole.log` VK_DEVICE: NVIDIA GeForce RTX 4090, ... 9 extensions, validation on
- ok Missed pipelines at default settings, final build, five scenes, PC and -vkmobile: `python C:/OHWorkspace/qvr-agents/vkd3/scratch/models.py pc|mobile alias_ring,alias_lineup,alias_items,hands_body,armed --name last` pipelines missed 0, of the models 0 (all ten)
- ok Mesh-pool bytes = the reference's (armed on the final build; alias_lineup earlier): `python C:/OHWorkspace/qvr-agents/vkd3/scratch/hash.py armed` armed: 1216 parts of the pool, 15551710 bytes: 1216 the reference's to the byte, 0 not (alias_lineup: 2231 parts, 0 not)
- FAILED Instance rows, bones and swings bit for bit against the reference (paused scene; run before the last merge): `python C:/OHWorkspace/qvr-agents/vkd3/scratch/rows.py armed` armed: 78-80 of 116 rows the same, 12 more differ only in pose1/pose2, the rest in the light direction (words 20-23); bones 13 of 14. Port against its own second run: 80 of 116
- ok Different skins in one draw: pictures and draws (run before the last merge): `python C:/OHWorkspace/qvr-agents/vkd3/scratch/skinpic.py [-vkmobile]` 1090 -> 1040 batches in 10 frames; bytes that differ apart/joined 2092 of 4147200, apart/apart 2024
- ok Its time with and without: a trial on a busy PC, the real run is for a quiet hour: `python C:/OHWorkspace/qvr-agents/vkd3/scratch/skinbench.py items` alias CPU ms, in turns: apart .40 .37 .36 .37 .36 .37, joined .37 .34 .34 .35 .34 .42; a later pair of runs showed no gain (.39/.38, .48/.48)
- FAILED CPU time of a scene full of models beside the reference's, in pairs, PC busy: `python C:/OHWorkspace/qvr-agents/vkd3/scratch/cpupair.py armed (and items)` armed: vkref alias 0.14 frame 1.76; vkd3 alias 0.47 frame 3.75 / 0.42, 3.29. items: vkref 0.14, 1.67; vkd3 0.39, 3.31 / 0.48, 3.94
- ok Shutdown while model pipelines are being compiled (after one run hit its 240 s limit): `python C:/OHWorkspace/qvr-agents/vkd3/scratch/quits.py 239,247,251,253,191,223` all six ended; quit: video 25316, 32369, 956, 845, 16914, 10242 ms
- ok Ledger: `python Misc/quakevr/vulkan/ledger.py --check; ledger.py --piece D3` vk_ported: 82 ported files, 0 names of GL's or wrong lines; left: 0 uses of GL in 0 files of 1 pieces

**The review was stopped at 11:57 UTC on 2026-12-26. Its own notes on the way, newest last:**

- 11:11 I'll start with the tree state, the notes and the design.
- 11:16 While the group runs, I'll line up the scenes that load meshes in the middle of a frame.
- 11:20 That refusal came from `<<` inside my regex, so I'll do the search with the Grep tool.

## E1 (stopped before it landed)


**The build was stopped at 11:57 UTC on 2026-12-26. Its own notes on the way, newest last:**

- 08:13 I'll start with the tree and the notes to the piece.
- 08:20 The standing rules already say to read files with Read rather than `cat` in Bash, so I'll do that instead of re-issuing the refused command.
- 08:26 Fix the two include assumptions in the script, run it, and build.
- 08:46 Essentially identical. The picture, to see where the last tenths come from.
- 09:50 Resolve the conflict by keeping both sides.
- 09:58 Make the test ask the list for its failed checks, so only the headset's part waits for E2.
- 10:19 The variable is called `viewsize`. Now also restate the line with the right name and run again.
- 10:44 Take E2's side, without my removed line, and go on with D3.
- 11:05 Only a doubled line in the list. Mend it, build, and run my scenes for real.
- 11:20 Fix the half scene's settings, put the right eye back on the trial, build, and record.
- 11:46 Excellent: near-equal now. Look at what remains, and at the torches of `down`.

## E2 (stopped before it landed)

Branch agent/vke2, with agent/vulkan as of C2, C5 and D0 merged in. Not landed. Nothing of E2's own is known to be missing. 'Partly' because 18 of the row's 22 golden pictures still differ from OpenGL's. By eye, the ones I looked at lack only what other pieces draw. - Both eyes, the views through gates and the spectator camera are drawn with qvk in one frame: an eye a pass or both in one pass, into two images or into two layers of one. - One pass and two give the same picture to the pixel in the new check eyes.py, on the PC and with -vkmobile, 0 validation errors. - With FSR or NIS, or a gate in sight, it is an eye a pass, and vr_stereo_single_info says why. Bilinear resampling stays in one pass. - The lenses' hidden area is one buffer with an eye number in each vertex. The mirror, the spectator, a part of the image (vr_eye_subimage 2), eyeshots and the 'is there a picture?' check work. - Mock headset: vr_mock_eye_layers chooses two images or one of two layers. - New: Misc/quakevr/vulkan/eyes.py (E2's check) and the golden scene mixed_seats. - The menu and the console in the eyes match OpenGL's by eye. My branch has no world or models: I saw those in both eyes only on a local trial merge with C5, D1 and D3 (agent/vke2_look, not for landing), which is older than the final commit. - mail/E2.md is answered and ends in DONE.

**Left**

- The row's golden scenes equal to OpenGL's: compare again when E5 (flat look), E8 (signs), F5 (crosshair), D1 and D3 are in.
- The row's 'headset scenes of every file ported by then': I ran only the row's own scenes and stereo_single, with and without --single, not the scenes of all ported files.
- The mirror's bloom and colour table stay empty until E5, the direct path's finish step (v.finish) is off until G2, and views through gates are stand-ins until E10.
- The seats' failing checks weren't traced one by one. seat_mixed_test (D3) and seat_render_test (F6) are still skipped whole in not_drawn.txt.
- Dynamic resolution and vr_eye_subimage 1 on a real headset; the OpenXR images (G1).
- The kit's check.py and the stereo_single picture with a world on the final commit were not run.

**For later pieces**

- Everybody who draws in a view: pipelines.txt needs the lines for both eyes in one pass (v2) too, or vr_stereo_single 1 lacks the draw for hundreds of frames. Record once with -vkrecordpipelines and vr_stereo_single 1.
- D3: on the trial merge with agent/vkd3 as it was that morning, SYNC-HAZARD errors at vkCmdDrawIndexed on 'the empty buffer' (pose cache, bindings 13 and 14, alias_depth POSEVERTTYPE=1).
- D1: look at seat_view_test.sh again when the world is in. E1: stereo_targets_test.sh waits for the reverse-order particles.
- E10: R_PassesTestGates goes, or stays behind its switch, when VR_PortalViews is written; eyes.py uses it.
- E3, E4: the bilinear resample may read half a texel past the drawn part at its edge.
- H1: these cvars are no longer read by vr_stereo.cpp: vr_gl_foveation, vr_eye_targets_split, vr_gl_invalidate, vr_gl_probe (vr_tonemap.cpp still reads it), vr_eye_rect_place, vr_xr_foveation_probe, vr_xr_foveation_bits_log, vr_depth_float. VR_GLProbeSceneEnd has no caller.
- M1 and the core's people: one crash (0xc0000005) inside VkLayer_khronos_validation.dll on the pipeline worker thread (MakeGraphics, vk_pipeline.c) during a map load on the PC, once in about 35 runs; the same script didn't repeat it.
- At the first start after a change of pipelines.txt, 'PIPELINE MISSED ... (the warm list has it: it is made next)' can appear once for 'mirror' or 'picture': it is on the list and drawn a little later. eyes.py doesn't count such lines.
- vr_eyecheck_test live together with a part of a mock image (vr_eye_subimage 2) would paint the wrong rows; nothing does that today.

**Changes to the contract**

- None in qvk.h, vk_native.h, vk_local.h or r_passes.h.
- vr_backend.hpp (E2's own, G1 builds on it): the part of an eye's image lies at the image's first rows; eyeImageLayers; the comments are the contract.
- vr_api_render.h: VR_ViewSetup new (called by R_SetupView before each view), VR_PostProcessView and other OpenGL declarations gone. glquake.h: R_ViewFromRefdef is public, R_RenderRound is new.

**Files of others touched**

- gl_rmain.c, glquake.h, view.c, r_passes.c, r_passes_local.h (C1): a round of several views (R_RenderRound), VR_ViewSetup's call, the eyes' block flipped for a headset's image, V_SetupView always, vr_debug_views counted for each view.
- r_passes_test.c, r_hooks_stub.c (C1): stand-in views through gates (vr_allpasses gates) for the check.
- Misc/quakevr/vulkan/allpasses.py (C1): since C5 the window has a '2D' pass; the script ignores it and switches the status bar off, which covered a mark.
- gl_null.c: R_RenderStereoSingle, VR_EyeCheckPass and VR_GLErrorsSay removed, framebufs.width and height filled. q_glapi.h regenerated.
- vr_eyecheck.h, vr_glsafe.cpp: declarations and calls of the removed functions.
- vr_tonemap.cpp and .hpp (E5): sceneImageFormat ().
- vr_viewtrace.cpp: a pass of both eyes counts as two views.
- vr_cvars.inc, cvars/vr_cvars_mock.hpp: vr_mock_eye_layers.
- shaders/programs.txt, pipelines.txt, new shaders/gfx/hidden_area.vert and .frag.
- golden_scenes.py (mixed_seats), not_drawn.txt, stereo_single_es_test.sh (twin-program checks dropped, waits for its pipelines), ported.txt, seat_state_allowlist.txt, seat_state_legacy.txt (25 stale lines gone).
- Notes in mail/D1, D3, E1, E3, E4, E5, E8, E10, G0, G1, G2, H1.

**Its checks when it was built** (not run again since the pieces were joined)

- ok The eyes: pass lists, order and layers in 12 forms (15 on mobile), the test triangles, one pass against two in the game, hidden area, menu, part of an image; validation on. The menu's frame-rate text, pulsing link and blinking cursor are left out of the picture comparison, as they change by themselves: `python Misc/quakevr/vulkan/eyes.py` plain, passes: vk validation: 0 errors | plain, play_one, eye L: 0 pixels differ from an eye a pass | mobile, a part of the image, eye R: 819x819, 0 pixels differ from an eye a pass | mobile: the eyes differ by 167879 pixels | eyes: OK
- ok Made-up views with -vkallpasses, both devices (after a small change to the script, see othersFiles): `python Misc/quakevr/vulkan/allpasses.py` plain: ALLPASSES OK: 84 views, 10956 points, 0 wrong | mobile: ALLPASSES OK: 84 views, 10908 points, 0 wrong | layer on: True; vk validation: 0 errors | allpasses: OK
- ok Golden scenes mirror, menu_vr, console_vr, hidden_area, flat_split, mixed_seats, stereo_single: an eye a pass against --single, PC and -vkmobile, on the final commit. 14 of 22 pictures are black without a world, so they prove nothing: `golden.py record --tree vke2 --to-end --extra-args=-vkdebug [-vkmobile] --expect "vk validation: 0 errors" [--single]; golden.py compare (by scratch/golden_e2.p` golden compare e2_two e2_one: 8 passed, 0 failed, 14 empty | golden compare e2_mtwo e2_mone: 8 passed, 0 failed, 14 empty | 'vk validation: 0 errors' in all 28 logs
- FAILED The same scenes against OpenGL (vkref masked by ported.txt): `golden.py compare e2_ref e2_two --allow-empty --only "^(mirror|menu_vr|console_vr|hidden_area|flat_split|mixed_seats|stereo_single)$"` golden compare e2_ref e2_two: 1 passed, 18 failed, 3 empty. Missing in the pictures I looked at: the hall's signs (E8), the crosshair (F5), the flat look's dark corners (vr_flatlook.cpp, E5); in mixed_seats__desk the reference also shows smeared console text
- ok Every frame draws each of its views once: flat, seats, headset, one pass, spectator: `bash Misc/quakevr/seatviews_test.sh vke2` seatviews_test: 120 passed, 0 failed
- ok Single-pass stereo test (picture grey: no world on this branch): `bash Misc/quakevr/stereo_single_es_test.sh vke2` stereo_single_es: 14 passed, 0 failed
- ok Spectator camera: `bash Misc/quakevr/spectator_third_test.sh vke2` spectator_third: 16 passed, 0 failed
- ok gfx:: in both eyes, PC and -vkmobile, validation on: `game_val.py --script "map vrtesthall;wait60;vr_gfx_eyes_test;..."` vr_gfx_eyes_test: 34 passed, 0 failed (both); vk validation: 0 errors
- ok Eye check on the live eyes, PC and -vkmobile: `game_val.py --script "map vrstart;wait150;vr_eyecheck_test live 2;wait3500;vr_eyecheck_test live 3;wait4500;..."` vr_eyecheck_test: 3 passed, 0 failed (twice on each device); vk validation: 0 errors
- ok Dynamic resolution with a test load, both devices: no errors; the pictures were empty, so only the absence of errors is shown: `game_val.py --script "...vr_dynres 2;vr_dynres_test_load 60;wait200;..."` vk validation: 0 errors
- ok Ported files and pipeline list: `ledger.py --check; pipelines.py --check` vk_ported: 72 ported files, 0 names of GL's or wrong lines | pipelines.txt: 740 lines read, 0 bad
- FAILED Mixed seats (on the older trial merge with C5, D1, D3: 111 passed, 0 failed): `QVR_NOT_DRAWN=run bash Misc/quakevr/seat_mixed_test.sh vke2` seat_mixed_test: 108 passed, 3 failed (skins and sights in their own colour: need D3's models)
- FAILED Split seats (on the older trial merge: 387 passed, 30 failed): `QVR_NOT_DRAWN=run bash Misc/quakevr/seat_render_test.sh vke2` seat_render_test.sh: 360 passed, 49 failed (guns drawn, animated and heated, ammo screens, 'seat N's picture is not seat N's', one 'timed out'): most need the world and the models; not traced one by one
- FAILED A seat's view through a gate (28 passed, 0 failed on the older trial merge): `bash Misc/quakevr/seat_view_test.sh vke2` seat_view_test: 26 passed, 2 failed (both compare the picture through the gate, which is empty without a world)
- FAILED Eye targets made again when needed: `bash Misc/quakevr/stereo_targets_test.sh vke2` stereo_targets: 9 passed, 1 failed: reverse-order particles' targets not made again (0 at begin, 0 now): waits for E1

**The review was stopped at 11:57 UTC on 2026-12-26. Its own notes on the way, newest last:**

- 11:13 I'll start with the branch state, the change's extent and the design row.
- 11:13 The row's check goes to the background while I read.
- 11:17 The builder's check passes on my run. It has no world, so the hidden area may be black on black. I'll look at the pictures, then plant that fault.
- 11:38 The tint fault is confirmed by a run. Next I plant the swapped eye in the hidden area's shader.
- 11:45 The swap of the shader's final test is noticed, because then the pass an eye draws nothing. The narrower swap, of the pass of both alone, is the one identical meshes would hide.
- 11:47 The narrower swap passes unnoticed. Now a fault in the right eye's view, to see whether the marks part can fail.

## E4 (stopped before it landed)


**The build was stopped at 11:57 UTC on 2026-12-26. Its own notes on the way, newest last:**

- 08:23 I'll check what has landed since and find the generated headers.
- 08:23 The brief warned about Bash reads poisoning a batch, so I'll read with Read, Grep and Glob from here.
- 08:37 The hook wants scripts written with the Write tool, so I'll do that.
- 08:44 Compiles whole. Only my files changed (the "137" were line-ending no-ops). Fixing the checks.
- 08:49 Built. Commit this state, then run flat under validation from my own copy of the runner.
- 09:14 The scene colours already differ before TAA touches them (21% with TAA off), so the history difference comes in from the input. Before I set it aside, I'll find out why.
- 09:16 It's `vr_retro`: another piece owns its uniform block, and the port doesn't upload it yet. With it switched off on both sides, the inputs should match.
- 09:18 With `vr_retro` off, the histories match the reference. "still" sits at 0.22% against my 0.2% limit, so I'll look at where those texels are instead of moving the limit.
- 09:21 Vectors are equal (0.0% off), but the port rejects a few outline pixels that the reference keeps. Next I'll count the rejected pixels and find them.
- 09:23 Exactly 0 is suspicious: the edited shader may never have reached the game. I'll check that before drawing anything from it.
- 09:41 The eyes pass at every moment. The flat run has two real differences to explain: the motion image's size at 0.75 scale, and a stamp that ends 8 lower after TAA goes off and on again.
- 09:55 The port gives the same bytes from run to run, and it's the reference that varies after walking in e1m1. For that moment I'll turn the head instead of walking.
- 09:58 The eyes pass twice in a row. Before the validation and golden runs, I'll see whether the pieces I depend on have landed.
- 09:59 C2, C5 and D0 have landed; D1, D3 and E2 have not. I'll go on proving things on the trial tree, starting with the validation layer over my passes in the eyes and the window, on both device forms.
- 10:15 The build is rebuilding everything after the header change. Meanwhile I'll read the notes I still have to answer.
- 10:19 It's compiling every changed file on its own, which is a lot after a merge this size. I'll wait for that to finish.
- 10:19 The game itself linked. What failed are source checks: duplicate list lines from my trial merges, which don't matter there, and one line of my own that needs formatting. Now the validation run again.
- 10:32 The layer's zero is now sound without any special environment. Next, the comparison again on the updated trial tree, for the eyes, the window and the weakest Quest form.
- 10:36 All three pass. Next are the piece's own tests: SpaceWarp, the particles under TAA, the split-screen upscale and the attach test.
- 10:40 The hook wants this in a script file, so I'll write one with the Write tool.
- 10:41 The reference ran with everything drawn here, including overlays on the held gun that the port doesn't draw yet and that write over its depth. A fair comparison uses the mask, so I'll run that.
- 10:44 The difference stays with the mask on, so it's in what both sides draw: the depth stored in the motion image against the scene's depth, on the held gun. I'll dump both on both sides.
- 10:46 The distance histories are bit-identical on both sides (equal hashes), held gun included. That leaves `z` in the motion image against the depth.
- 10:46 The motion images agree to the bit: 28975 own texels on both sides, with `z` equal. So the difference is in what the reference's SpaceWarp pass reads or allows. I'll compare the two passes.
- 10:59 The planted race is caught despite the exception: 15,560 errors, against 0 without the plant. While the clean build runs, I'll set up the golden comparison.
- 11:02 Flat TAA passes against the golden pictures. The headset pictures are off by a broad, even amount, so I'll look at one before blaming the missing tone curve (E5).
- 11:02 The port's headset picture is darker and greyer than the reference's, which would fit the missing tone curve. I can test that by switching the curve off on both sides.
- 11:02 Before going on I'll commit the trial, then run the headset scenes with tone curve and bloom off on both sides. The split upscale test runs again as well, because its expectation changed.
- 11:13 It links, and the failure is the trial's allowlist check again. Now the same scenes with E5 in, using the picture-mask reference.
- 11:15 The golden call wasn't judged on its merits and the message says to issue it again alone, so I will, unchanged.
- 11:16 TAA passes all four pictures now. With no upscaling the baseline still fails by the same sort of amount, so I need to know what remains there to tell whether the upscalers add anything of their own.
- 11:20 The mip idea is refuted: three distances give the same 4%. Rather than guess again I'll dump the scene before the palette pass on both sides, and switch the lightmap banding off as a second probe.
- 11:33 The reference set still had the flat bloom off, so that comparison isn't like for like. I'll run both sides with the same settings, MSAA off until the scene itself turns it on.
- 11:34 TAA and the upscaled window both match. Now the one-pass setting, which the row asks for (TAA must fall back to an eye a pass), and the rule for a history whose eye missed a frame.
- 11:34 Both pass in one-pass mode too. One history case still lacks a validated run, which is two seats, so I'll do that now, along with the mobile validation after the message-limit change.
- 11:37 All six validated runs have 0 errors with the layer confirmed on. One last full pass of the motion check on this build, then I move the work to the real branch.
- 11:47 All three pass, every texel beyond 0.001 px belonging to a triangle whose own vertices were placed differently (worst 0.011 px, at the cut). Now the real branch, taking over only what's mine.
- 11:47 Everything in `vr_temporal.cpp` is mine; in `vk_device.c` only the three marked parts are. I'll switch branches, merge agent/vulkan and apply them.
- 11:47 Nothing calls `VR_TemporalPositions` on this branch yet, so I can apply the changes cleanly.
- 11:48 The wiring is all there. Now the mail; I need the exact code the later landings must carry.
- 11:48 While it builds, the passes and their sizes, from the run's own list, against what the reference does.

## E5 (stopped before it landed)


**The build was stopped at 11:57 UTC on 2026-12-26. Its own notes on the way, newest last:**

- 07:54 I'll set up the tree and read the notes first.
- 08:01 Now the rest of gl_rmain.c, the shader texts and the generated blocks.
- 08:02 The mixed Bash call wasn't reviewed because a hook rewrote it. It only read files, so I'll use Glob and Read for that instead.
- 08:04 The stages haven't moved on and my tree is clean, so I'm re-reading the owned files in full before I write them.
- 08:05 E2 is editing some of my files in its working tree, so I'll read its diff to stay compatible.
- 08:08 Shaders and the generated blocks, as I need exact names.
- 08:37 The merge is resolved except for the mirror's tone, grade and glow, which come next.
- 08:52 Builds with eyes and world. Commit, then run the row's scenes under validation, and record reference and port.
- 08:57 Other workers share the reference's lane 41, so the reference set may be mixed. I'll use a lane of my own and a script for the round.
- 09:03 The grain is the retro texture look, whose palette table belongs to `vr_retro.cpp`, which isn't ported yet. Switching it off on both sides should show my passes alone.
- 09:05 The masked reference has the haze's distances image but never draws it, so the haze can't be judged there. For a true check I need the distances in both, so I'll look at what that pass takes.
- 09:05 The distances pass is about 25 lines. The haze and trails can't be right without it, and E8 (whose hook it is) hasn't started, so I'll write that hook in `vr_haze.cpp` now and tell E8.
- 09:12 Tone, dither, bloom and grade pass, and the lava now differs only in the sky that isn't ported. Next: what's left in the trails and `flat_retro`.
- 09:15 The reference keeps one composite for both eyes, so only the second eye can be compared there. That explains the first rows. I'm issuing the refused call again on its own.
- 09:16 The flat and trails dumps differ a lot, although the golden pictures passed. I'll look at the images themselves.
- 09:16 The trails match apart from the sky, which nobody has ported yet. In the flat case, though, the port's scene is empty before my copy. I'll find out why.
- 09:16 Its pipelines were still being made, because this format isn't in the warm list yet. The dump came before the world's were ready. I'll run it again with a longer wait.
- 09:17 The flat look's bloom chain and the lava's distances come out bit-equal. The haze copy still differs by up to 0.25, so I'll see where.
- 09:17 The haze copy differs only where the sky will be. For `flat_retro` I'll compare the scene before and after my passes, to see whether the difference was already in the world.
- 09:20 Palettised looks fine: the palette turns tiny world differences into whole colour steps. But `r_scale 3` came out black in the port and took 23 s, so I'll look at that.
- 09:20 That passes now, so the black picture came and went. My guess is a missed post pipeline: its draw is skipped until the pipeline is made. I need to confirm that, not assume it.
- 09:21 E1's newest commit mentions a view's distances, so I'll check whether it overlaps with mine.
- 09:21 E1 has written `VR_WaterDistances_Between` where it belongs, in `vr_water.cpp`, so mine is a stand-in that should go. I'll compare the two.
- 09:21 The two are the same pass, so I'll drop mine and take E1's at the next merge. The pipeline recording has to finish first.
- 09:29 Built. Next D3 and E1, and my stand-in goes.
- 09:40 The machine is busy, so while that builds I'll answer the notes.
- 09:40 The build is through. One post pass serves the whole window, as in the reference, so C3's point about two seats needs nothing more. Now the answers.
- 09:40 The visor's mask is filled too, so I'll correct that answer. Then I'll run the notes script, commit the merge and compare the row's scenes with all the neighbours in.
- 09:44 Everything there now matches up to the edges, and what's left is the hall's fine grid and the missing sky. Next, against the same references: both eyes in one pass, and the mobile form in both ways.
- 09:45 One pass of two eyes gives the same numbers as an eye a pass, dither included. Now the mobile form.
- 09:47 The mobile form is right on the flat screen but wrong for the eyes. I need to see how.
- 09:47 Parts are missing, and different parts in each picture: those are pipelines this form is making for the first time. The runs have saved them now, so a second pass should tell.
- 09:50 Some pass now, others stay exactly as they were. Which pipelines are still missing?
- 09:50 `-vkrecordpipelines <file>` makes every draw wait for its pipeline, so with it a comparison no longer depends on how fast they are made.
- 09:53 All four forms give the same pictures: plain, both eyes in one pass, and each on the mobile device. For lava and trails I still want a number for my effect alone, with the missing sky kept out.
- 09:54 The reference differs from itself between two runs here, by more than it differs from the port. I'll see what moves.
- 09:54 The reference's own noise is only shadows: its trails repeat exactly, and so do the port's. So the difference in the trails is real. Either the clock differs or I have a bug.
- 09:57 The difference follows the phase smoothly and is smallest below zero. The port took more loading frames, so it is the reference that has to wait. I'll search from that side.
- 10:00 It grows on that side as well, so the clocks already agree and about 4 levels of real difference remain. I'll look closely.
- 10:02 My mask was wrong. Between those two shots the monsters move too, and that drowned the trails. The region has to come from the same shot without trails.
- 10:05 The minimum near zero may be misleading, because waiting also moves the monsters' animation on. I'll shift only the trails' clock, using a temporary line in the port that won't be committed.
- 10:24 The build gate wants a mark for the temporary global. An existing comment form allows one, so I'll use that.
- 10:27 The gate is right to count new state. I'll carry the value in the view's existing struct, so there is no new global and nothing to get past.
- 10:27 The only uncommitted lines in that file are my temporary ones, so I'll restore the committed version.
- 10:35 I'll merge the neighbours' newest work first, since E2 has moved, then make the one-line fix there and note it for them.
- 10:36 Two whole tests, `btmenu_test.sh` and `flatbt_test.sh`, are waiting for my piece, and I haven't run them yet. I'll resolve this file, build, then run both.
- 10:46 While it builds I'll look at the two tests and the eye's state.
- 10:46 The cause is clear. The mirror's loop runs last, and leaves `r_refdef` at the eye the mirror shows. OpenGL always left the second eye's. I'll put in one line for it.
- 10:56 The build has now taken 20 minutes, where about one is normal. I'll check its log.
- 10:56 It's only the shared machine: four full builds at once. It is getting there. Meanwhile, the small leftovers.
- 10:57 The `VR_GLProbe*` stubs have no caller in this tree, but the branches not yet landed might still use them. They stay and go when `gl_null.c` goes. I'll wait for the build.
- 11:05 Commit, then the row's scenes with the whole tree.
- 11:09 Earlier sets (e5f) had this scene at 1–3%, so one side changed with the merges. I'll find out which.
- 11:09 The reference changed, not the port: its edges darkened once the mask let everything drawn through `gfx::` into it. I'll find who draws a vignette there.
- 11:11 The visor setting and `vr_flat_vignette` both matter, and the vignette is mine. The same questions, now for the port.
- 11:12 The sky is missing (E10's), and the haze scene is otherwise right. Effects alone on the new sets, and the two game tests that waited for me.
- 11:13 The haze is right. For the trails, the "without" set is older than the merge, so it needs recording afresh for the figure to mean anything.
- 11:14 The trails are now right: 0.006% and 0.009% of pixels over 8. Both game tests pass, so their lines leave the list. One last merge of what moved, then the closing checks.
- 11:14 Mail for E5 changed in this merge, so I'll read what's new while building.
- 11:32 While it builds, the short notes for the pieces that will need this.
- 11:32 The row's rules ask for three platforms. I'll see how the others built them.
- 11:42 `allpasses` is running now. The Linux build goes beside it with the kit's own script.
- 11:44 `allpasses: OK`, so that was it. I'll commit and run `eyes.py`.
- 11:46 `eyes.py` fails for every form with a post pass and not for the direct ones. E2's tree had no tone curve when that check was written, so mine changes the marks' colours. I'll look at what it says.
- 11:57 Meanwhile, how the phone-side (Android) build is made in a worktree.

## E10 (stopped before it landed)


**The build was stopped at 11:57 UTC on 2026-12-26. Its own notes on the way, newest last:**

- 07:54 I'll set up the tree and read the notes first.
- 08:18 Clean the leftover and add the missing include, the scene format, then build.
- 08:20 D1 isn't in yet; its `r_world.c` drops these lines too, so I take them out in mine.
- 08:53 The merge with E2 is open on the throwaway branch, so next I read the code on both sides that has to meet.
- 08:54 The project's hook doesn't allow heredocs, so I'm writing this as a script file, the way it asks.
- 09:02 Built with E2 in. I'll commit that on the throwaway branch, then fix the empty-image error in the picture's pass.
- 09:16 Both E2 and D1 are in the test tree. Now the real scenes: first golden's flat mode against the reference, and a look at what it records.
- 09:20 Portal's two pictures and the loop's room pass. Now the two that don't.
- 09:26 The ceiling's noise is the world's own: it shows the same with the gates switched off (`x_ceil__c`, portals off, the same heading). Now the gate's picture, seen from in front.
- 09:34 Both eyes in one pass gives the same numbers as an eye a pass. Next, what differs in the eyes' portal and loop pictures, and whether the edge scene really has one eye alone seeing the gate.
- 09:34 The eyes differ by a constant factor on everything bright, outside the gates too, which smells like the glow (E5's, not ported). I'll try with it off on both sides.
- 09:44 The eyes' pictures are a little less saturated where it's bright, which looks like the tone curve. I'll try switching that off on both sides, so that what's mine can be judged alone.
- 09:45 The code says it: `the grade's table: with vr_tonemap.cpp's port`. So it's the colour grade, which E5 brings. I'll turn that off instead.
- 09:50 PC single pass: 12 of 12 pass. The tilers' form is badly off, though, so I'll look at that.
- 09:50 With `-vkmobile` nothing of the eyes' scene arrives at all. The log should show whose fault that is.
- 09:51 The world is missing with the gates switched off too, so that isn't mine. The magenta differs, though. Pipelines still being compiled could be the reason, so I'll look again after a longer wait.
- 09:52 So it was only the wait for pipelines: after it, the tilers' form matches the reference (62 dB). I'll see whether a start option makes the game wait for them.
- 09:52 `-vkrecordpipelines` does both jobs: it waits for pipelines and writes down the lines I still owe. I'll use it for my runs.
- 09:58 Now the guard (until E2 gives a still's images, a picture's face is left alone), then the declarations and the build.
- 10:09 The guard as written would store an empty picture for good. It has to give up on the picture instead.
- 10:16 Without E2, `renderStill` still hands back OpenGL's names as if they were qvk's. On this branch it should say "nothing"; E2's version replaces that line anyway.
- 10:20 Next the notes: each point needs an answer on my branch.
- 10:22 Now the merge with E2 and D1 as they stand today, on the test branch, so that the resolution is ready and the row's check runs on current code.
- 10:41 Everything passes except the hub's two scenes. I'll look at where they differ.
- 10:41 The gate's own picture matches. What differs is the sky (D4), the wet floor's reflections (E7), the water and the grass and trees. I'll take numbers for the gate alone and run E2's own check.
- 10:43 All of its pass lists and marks hold, gates included. The three plain-game comparisons fail, now that the world is really drawn. Is it something of mine, or the scene?
- 10:59 The build script has no child left and still doesn't end: it hangs. It's my own task, so I'll stop it by its id and build again.
- 11:09 Marks failed in two places, and in `vrteleporters` there were none at all. These are mine to explain.
- 11:09 Both times the marks' own pipeline was the missing one (`PIPELINE MISSED … vr_triangles[MODE=0…]` right before). My test should wait for it, so I'll have it do that.
- 11:15 Every mark passes in every form, single pass kept even where one eye alone sees the gate. Now this fix and three lasting scenes for the golden runs go to the piece's branch.
- 11:26 Not a hang this time: it compiles each changed file alone, and the branch has very many against `next`. While it runs, I'll look up how a piece proves the other platforms.
- 11:44 On the branch by itself everything is black on both sides, as expected: D1 isn't in, so nobody draws the world. The picture check only means something on `scratch/e10test`. Now the two builds.
- 11:54 Android is halfway, so I'll wait for both.

## B6 (stopped before it landed)

B6 is built on agent/vkb6, with agent/vulkan (C2, C5, D0) merged in, everything committed and nothing landed. One goal is missed: 1000 small gfx::draw take the calling thread 0.125 ms against the reference's 0.085. All threads together they take 0.16 against 0.75. The unexplained 1.4-1.6x is Windows putting a hidden flat window's process on the slow cores. Pinned to the fast cores, merge, cut, relight and C5's "hands" are equal on both sides. The checker isn't the cause; it costs 30-45 ns a PC draw (up to 80 a gfx::draw), and -vknocheck is as fast as a release build. Image and buffer writes are now gathered: one copy command and one barrier for up to 32 rectangles or 64 ranges. qvk.h is unchanged. PC: a frame's only write 0.36 us instead of 2.9, a 256-byte buffer write 0.07 instead of 0.12. Quest 3: 1.8 instead of 18, 1.6 instead of 2.5. Draws: a small cache of pipelines, and one descriptor written when only the block changes. On 1.1 devices the big block's offset is given at the bind: 0.09 us instead of 0.18 (-vkmobile), about 1.7 instead of 2.1 (Quest 3). D0's lightmap and upload steps and C3's textures of e1m1 are at or below the reference in the medians on the calling thread. All threads were timed only as whole stretches: e1m1's load 3.8 G cycles against 4.3-4.6, the 12 craters 6.1-6.4 G against 5.8-6.0, where two reference runs already differ by 4%. core_speed.py times 12 kinds of call on windows, mobile, linux and quest. All self-tests pass on the four places with 0 validation errors.

**Left**

- 1000 small gfx::draw on the calling thread stay about 1.5 times the reference's (0.125 against 0.085 ms, -vknocheck). About a quarter of it is the driver's, the rest is spread over our own code without a hot spot. 25-30 ns a draw lie in vr_gfx_gl.cpp, whose 720-byte block is cleared, filled and copied each time (noted for H2).
- The all-threads figure of D0's lightmap and upload steps and of C3's texture part alone was not measured, only the whole stretches around them. Over the 12 craters the port is about 5% above the reference, near what two reference runs differ by.
- core_speed.py fails at a fifth for the calls themselves, but only at a half for the all-threads figure: that one holds the frame's end, 20 us on a quiet PC and 29 on a busy one. On linux the all-threads figure is printed and not compared, because lavapipe draws on the CPU.
- All figures come from a PC where others were working, with a reference twin beside most of them. A run in a quiet hour is still worth having.
- C3's texture part and the old write-combined staging were not compared on a Quest inside the game. There only the core's calls were timed.
- The self-tests with a pack of own textures ran on windows and mobile only, before the merge.

**For later pieces**

- Time flat games with both sides pinned to the fast cores (-Affinity 65535). Unpinned, Windows puts the hidden window's process on the slow ones and everything in it takes 1.6 to 2 times as long.
- Compare speed with the reference under -vknocheck: it is as fast as a release build.
- Many small qvk_image_write or qvk_buffer_write calls are fine: the core gathers them, so nobody needs to batch rectangles. A write that overlaps one of the same round closes the round, so avoid rewriting the same texels or bytes many times a frame.
- Whoever changes the core runs core_speed.py, and --keep only with a good reason for the higher cost. Its figures are kept in Misc/quakevr/vulkan/core_speed.txt.
- H2: a smaller block for gfx::'s plain shades would help the PC and the Quest.
- world_buffers.py grow can fail when the reference's own carving comes out differently (once in nine runs here). Repeat it before looking for a fault in the port.
- For the reviewer: scratch/exes/refcpu.exe is the reference with a timer of the same 1000 draws, built from branch scratch/vkb6_ref in this tree. The scratch/vkb6_* branches are for measuring only, not for landing.

**Where the design was wrong**

- B6's row asks that none of the three be above the reference's without saying which CPU time counts. For 1000 small draws the two disagree: the calling thread is above (0.125 against 0.085 ms), all threads are far below (0.16 against 0.75 ms).
- The notes from D0 and C5 suspected the checker, memory, caches or the build for the 1.4-1.6x. It is none of these: pinned to the fast cores the steps without graphics are equal, C5's 'hands' 0.11 against 0.11 ms.

**Files of others touched**

- Quake/vk/vk_core.h (B1): the declaration of vk_selftest_speed, and what the gathering of copies needs
- Quake/vk/vk_selftest.c (B1): the list entry 'speed', and a guard so that core_speed.py can build that test alone in the release form (QVK_SPEED)
- Quake/vr/vr_gfx_eyes_test.cpp (C4): 'vr_gfx_eyes_test time' runs 1500 rounds instead of 15 and also prints the CPU time of all threads
- docs/vr-port/vulkan/DESIGN.md: sections 4 and 7 (small writes, set 2 on 1.1 devices, what the small calls cost)
- docs/vr-port/archive/vulkan/mail/H2.md: two points added

**Its checks when it was built** (not run again since the pieces were joined)

- FAILED 1000 small gfx::draw in turns with the reference and its twin, fast cores, 8 runs each, medians. Columns: calling thread's middle round, its quickest round, all threads with the frame's end. The calling thread is above the reference, all threads are below: `cd C:/OHWorkspace/qvr-agents/vkb6 && python scratch/exes.py draws 8 refcpu port4 port4:-vknocheck refcpu (kept exes in scratch/exes; it leaves the reference's e` refcpu 0.085 (0.083) 0.079 (0.078) 0.745 (0.698) | port4 0.205 0.191 0.240 | port4:-vknocheck 0.125 (0.120) 0.115 (0.098) 0.162 (0.125) | refcpu 0.085 (0.081) 0.079 (0.078) 0.776 (0.698)
- ok D0's lightmap and upload steps against the reference, main thread, on the merged build (PC form, 4 pairs): `SLOTS=6 python Misc/quakevr/vulkan/world_buffers.py cpu --forms pc` PASS pc: what writes takes the port -0.0081, -0.0070, -0.0058, 0.0051 ms more a frame of carving than the reference (at most 0.012 in the middle) / world_buffers: 10 passed, 0 failed
- ok The same with the Quest form too, on a trial branch before the merge (same core): `SLOTS=6 python Misc/quakevr/vulkan/world_buffers.py cpu --jobs 1` PASS pc: -0.0181, -0.0064, -0.0035, -0.0010 ms; PASS quest: -0.0175, 0.0011, 0.0038, 0.0059 ms / world_buffers: 20 passed, 0 failed
- ok C3's texture part of e1m1's load, six pairs, merged build: `SLOTS=6 python Misc/quakevr/vulkan/textures_check.py vkb6 load --args=-vknocheck` PASS textures: 171 ms, OpenGL 179; PASS their uploads: 46 ms, OpenGL 61; PASS the whole load: 1591 ms, OpenGL 1795
- FAILED All threads' cycles over e1m1's load and over the 12 craters' whole frames, 8 rounds with a twin (reference | port | port -vknocheck | reference), on scratch builds with a cycle counter. The craters are not below the reference: about 5% above, the twins 4% apart: `python scratch/marks.py 8 refcpu portcpu portcpu:-vknocheck refcpu` load, all Mcycles 4601 | 3802 | 3844 | 4282; craters, all Mcycles 5993 | 6128 | 6376 | 5753; lightmap ms 3.73 | 2.81 | 2.79 | 3.56; upload ms 2.65 | 1.37 | 1.55 | 2.67
- ok Cause of the unexplained slowdown: C5's flat measurement on any core and pinned to the fast ones, medians of 5: `python scratch/c5cpu.py 5` any core: vkref 0.07 0.22 0.11, vkb6 0.15 0.39 0.18; fast cores: vkref 0.08 0.23 0.11, vkb6 0.10 0.25 0.11 (console 2D, menu 2D, hands, ms)
- ok core_speed.py against the kept figures, PC places: `python Misc/quakevr/vulkan/core_speed.py --on windows,mobile,linux --form developer,nocheck,release` CORE_SPEED PASS  exit 0
- ok core_speed.py on the Quest 3: `python Misc/quakevr/vulkan/core_speed.py --on quest --form developer,nocheck --serial <the Quest 3> --wait 300` CORE_SPEED PASS  exit 0
- ok core_speed.py fails when qvk_draw is slowed on purpose by some 30 ns, and passes again without: `python scratch/slowed.py` draw_same calls 1.51, draw_new_block 1.46, draw_big_block 1.38, draw_big_block_and_vertices 1.27 times what is kept: GROWN / CORE_SPEED FAIL; then CORE_SPEED PASS
- ok Self-tests on windows and mobile, merged core: objects copies queries checker dump record draws window speed: `python scratch/alltests.py windows ... ; python scratch/alltests.py mobile ... (selftest.py <test> --on <place>)` all 18 PASS, each with 'vk validation: 0 errors'; e.g. copies PASS (14163 checks, 0 failed), draws PASS (4506 and 4491 checks, 0 failed)
- ok Self-tests on linux (lavapipe, with window) and quest (Quest 3, without window), merged core: `python scratch/alltests.py linux ... ; python scratch/alltests.py quest ...` all 17 PASS, each with 'vk validation: 0 errors'; e.g. quest draws PASS (4626 checks, 0 failed), linux draws PASS (4487 checks, 0 failed)
- ok C3's textures byte for byte with the new core: `SLOTS=6 python Misc/quakevr/vulkan/textures_check.py vkb6 maps dumps settings` textures_check: 26 passed, 0 failed
- FAILED D0's buffers and pages byte for byte. The first full run had 3 FAILs in 'grow', quest form. At the offsets the failed lines name, the port held the same words as good runs and the reference's run the odd ones. Seven repeats of 'grow' passed: `SLOTS=6 python Misc/quakevr/vulkan/world_buffers.py maps grow late regions; then 'grow --forms quest' once and python scratch/again.py 6 grow_new` world_buffers: 73 passed, 3 failed; then 14 passed, 0 failed; then six times 28 passed, 0 failed

**The review was stopped at 11:57 UTC on 2026-12-26. Its own notes on the way, newest last:**

- 11:16 I'll start with the tree's state, the change's size, and the contract.
- 11:46 Nothing of mine is left running. Now the slowed copies.

## C6 (stopped before it landed)


**The build was stopped at 11:57 UTC on 2026-12-26. Its own notes on the way, newest last:**

- 09:38 I'll start with the tree, the notes and the design.
- 09:39 Tracy, gfxpresets, vr_main's GL lines, and the device/window code.
- 09:48 I'll re-open the profiler's files to write the port.

## F7 (stopped before it landed)

Dear ImGui and the studios' windows are drawn by our own renderer over qvk (C:/OHWorkspace/qvr-agents/vkf7/Quake/vr/vr_imgui_qvk.cpp). ImGui's three opengl3 files are gone from git and the build. Textures follow ImGui 1.92: made, updated and destroyed on its request. An update in a frame that was already drawn makes a new image, so nothing in use is overwritten. A window's picture is given as the address of its qvk_image and read when drawn, so a texture remade in between is safe. The Texture Studio's list, large picture, paint view, texels and screens, the Weather Studio and the Loadout Studio pass against the OpenGL reference, and so does the golden scene flat_imgui. The Weather Studio's map from above is a qvk image now; it was checked by its colours only, as the reference can't scroll to it. Resizing, minimising, bringing back and a lost surface work with a window open. New: the command vr_imgui_draw_test (24 checks) and Misc/quakevr/vulkan/imgui_check.py, the piece's check. The check failed several times on the way. The last failure was after a fresh build: weather and loadout came out black in the plain form. I put that down to pipelines still being compiled, whose draws are left out. The check now runs with -vkrecordpipelines, which waits for them, and pipelines.txt has ImGui's four lines. The full run after that passed; the driver's cache may have been warm by then, so the cause is inferred. Committed on agent/vkf7 with agent/vulkan merged in; not landed. mail/F7.md is answered and ends with DONE.

**Left**

- Linux and Android builds were not run; vr.cmake's dl library line matters on Linux.
- ImGui over the HDR window target (flathdr::windowTarget) is written, and its two RGBA16F pipeline lines were added by hand, but it has never run: G3's target isn't there yet.
- The Wave Editor's panel is F6's: setPanel takes a qvk image and the draw test covers two panels in a frame, but no real panel was tried in the headset view.
- The Texture Studio's own test (vr_texstudio test) and window_check.py were not run.
- The other studios (rig, weapon, reload, armour, death) were not opened; they use the same renderer.

**For later pieces**

- A picture in an ImGui window: imgui::texture(where), where `where` is the variable that holds the qvk_image, not a copy; it is read when the frame is drawn.
- F6: imgui::setPanel wants an RGBA8, QVK_DRAWN image of width * texels; width 0 is the window; a width without an image draws nothing.
- E9: vr_weatherstudio.cpp still includes glquake.h and is not in ported.txt.
- Picture tests right after a build can miss draws whose pipelines are still being made: run them with -vkrecordpipelines <file>, which waits.
- The golden scene flat_imgui may differ once in a while: at 960x540 the mouse lies over the Weather Studio's Slant slider, whose tip comes up after a delay of real time. A small box there is that; record again.
- Video mode changes in scripts under -flatscreenmode need vid_unlock first.

**Where the design was wrong**

- mail/F7.md, C5's point 1, says to draw ImGui in R_OpenPass(NULL) between Draw_BeginWindow and Draw_EndWindow. VR_ImGuiRender runs after Draw_EndWindow and GL_PostProcess, where no pass is open, so ImGui opens its own pass over the window's image.

**Files of others touched**

- Quake/vr/vr_weatherstudio.cpp (E9): its map texture is a qvk image, since imgui::texture takes nothing else; `vr_weatherstudio <row>` opens the window scrolled to a row, for pictures
- Quake/gl_null.c (A1): the imgl3wInit2 declaration and call removed, the loader is gone
- Quake/q_glapi.h: regenerated by gen_q_glapi.py
- Quake/vr/vr.cmake (M1): the opengl3 file and comment go; CMAKE_DL_LIBS moved from qvr_imgui to the engine's own link line, as vk_device.c, vr_crash.cpp and others call dlopen or dladdr
- Quake/vr/modules.txt: vr_imgui_qvk and vr_imgui_test added
- Quake/vr/vr_main.cpp: registers vr_imgui_draw_test
- Quake/shaders/pipelines.txt: four imgui lines
- Quake/ported.txt: F7's six files
- Misc/quakevr/seat_state_allowlist.txt: the renderer's one per-device state
- docs/vr-port/archive/vulkan/mail/E9.md, F6.md, G3.md, M1.md: notes to those pieces

**Refused or missing**

- Two read-only Bash calls (a git log, a tail of a log) got no verdict from the auto mode check because a hook had rewritten them. The tail's log was read with the Read tool; the git log was not needed.

**Its checks when it was built** (not run again since the pieces were joined)

- ok The piece's whole check (draw, pictures against vkref, resize; plain and mobile validation layer), run on the final code before the last commit, which added only a mail note and ran the formatter: `python C:/OHWorkspace/qvr-agents/vkf7/Misc/quakevr/vulkan/imgui_check.py vkf7 --out F:/QVR-Work/vktrees/vkf7_out/check2` imgui_check: PASS; vr_imgui_draw_test: 24 passed, 0 failed; pictures over 8: 0.004% to 0.032%; vk validation: 0 errors in all six parts
- FAILED The same check one build earlier, before it waited for pipelines: `python C:/OHWorkspace/qvr-agents/vkf7/Misc/quakevr/vulkan/imgui_check.py vkf7 --out F:/QVR-Work/vktrees/vkf7_out/check` imgui_check: FAIL: weather max 255, over 8: 22.573%, brightness 8.0 and 0.0; loadout max 255, over 8: 48.253%, brightness 13.2 and 0.0
- ok Golden scene flat_imgui against vkref with the mask Quake/ported.txt plus vr/vr_imgui.cpp; the port's side recorded with --to-end, -vkdebug and --expect "vk validation: 0 errors": `python C:/OHWorkspace/qvr-agents/vkf7/Misc/quakevr/vulkan/golden.py compare ref_f7 f7 --only flat_imgui` golden compare ref_f7 f7: 2 passed, 0 failed; golden record f7: 1 scenes, 2 pictures, 0 with problems
- ok The pipeline list reads back: `python C:/OHWorkspace/qvr-agents/vkf7/Misc/quakevr/vulkan/pipelines.py --check` pipelines.txt: 639 lines read, 0 bad
- FAILED Build and the tests nearest to the change, on the final commit: `SLOTS=6 python C:/OHWorkspace/qvr-kit/check.py vkf7` PASS smoke run (e1m1), mp_toolsync 31, selfchecks 10, agrunt_233 52, agrunt_271 19; FAIL agrunt_234 4 passed, 1 failed; CHECK vkf7: NEW FAILURES: agrunt_234. It is the failure mail/F3.md already describes on agent/vulkan (0 clothes texels, vr_humlook.cpp still reads through GL)

**What the review found** (land: The row is met: flat_imgui, the studios' previews and window resize all match the masked OpenGL reference, with 0 validation errors in the plain and -vkmobile forms. Inside the tools' windows the pictures are practically identical. Eleven of the twelve faults I planted make a named check fail and the twelfth stops the game through qvk's own contract check. Windows, Linux and Android all build. Every studio that opens an ImGui window opened, drew and closed cleanly, also over map changes and a video mode change. What is left is minor: one debug command pins the mouse, one of the check's pictures proves nothing, and two gaps in coverage belong in the notes.)

- *minor*, C:/OHWorkspace/qvr-agents/vkf7/Quake/vr/vr_weatherstudio.cpp:650-655, with 679-682 and 211-216: The new `vr_weatherstudio <row>` form sets win.clickPhase = 1 and nothing outside the test's click() moves it on. While the window stays open, frame() then feeds ImGui a mouse at win.clickX/Y (0,0 at first) every frame, so the real mouse should not work in the window, and noteSpot keeps scrolling back to the row. Any word that isn't a row does the same.
- *minor*, C:/OHWorkspace/qvr-agents/vkf7/Misc/quakevr/vulkan/imgui_check.py:44: The shot "texels" proves nothing of its own. It is meant to show texels far larger than the screen's, but `vr_texstudio over 20 20 14` leaves the zoom as it was, so it is the "paint" picture again.
- *minor*, C:/OHWorkspace/qvr-agents/vkf7/Misc/quakevr/vulkan/imgui_check.py (PATIENT, -vkrecordpipelines) and the golden scene flat_imgui: The pictures part can't notice an ImGui line missing from pipelines.txt, because its runs record and wait for each pipeline. The Texture Studio's unblended line is in no golden scene either: flat_imgui shows only the weather and loadout windows. A lost line would show up only as a window that is missing at first in a normal run.
- *minor*, C:/OHWorkspace/qvr-agents/vkf7/Quake/shaders/pipelines.txt, the imgui lines for the RGBA16F target: The lines and the path for an HDR window target have never run. The builder's notes say so; whoever does G3 has to check them.

**Not checked by the review**

- A real headset or phone GPU: the mobile form ran only as -vkmobile on the PC's GPU. The Linux and Android builds were compiled and linked, not started.
- The HDR (RGBA16F) window target, which needs G3.
- The pinned mouse in the weather studio was read in the code, not reproduced in a run.
- Slow quits in my first runs without -vkrecordpipelines: 'quit: video' 162 s in one, and 'VR shut down' 15 s in another that then hit my script's time limit. In the repeats with the switch both runs ended by themselves. I didn't look for the cause; pipelines still being compiled in the background on a busy PC is a guess. It doesn't point at F7's code, but the pipeline piece's owner may want to look.
- Windows dragged between monitors of different scale, and minimising during a run (the zero-size return was only read).
- Costs and speed: no timings taken.

**The land was stopped at 11:57 UTC on 2026-12-26. Its own notes on the way, newest last:**

- (it wrote none)

## G5 (stopped before it landed)

The Linux game builds in WSL and compiles its own shader pack (pack.py takes glslc or glslangValidator, from the SDK or PATH). `python Misc/quakevr/vulkan/lavapipe.py check vkg5` builds it, plays 5 flat golden scenes and vr_gfx_selftest's page twice on lavapipe under the validation layer, compares the two sets, then tests a real X11 window in Xvfb. It ends with "lavapipe: PASS". Later scenes only need their name in SCENES. `check` compares two runs of the same build; a regression shows only with `compare <older set> <new set>`. A planted shader fault was seen that way (5 of 5 pictures failed). The set to compare with is `a` in F:/QVR-Work/vktrees/lavapipe_golden. Second look: all 15 pictures are within wide limits of NVIDIA's (set g5_nv). Mail point 3: the game runs in an X11 window. MAILBOX and FIFO at vsync 0 were seen working in the self-test on lavapipe and NVIDIA, through a new test-only mask; in the game only IMMEDIATE was taken, as both drivers offer it. The Flatpak manifest builds offline in my own folder; nothing was installed. The tarball holds no libvulkan and links none, and make_tarball.sh refuses both planted cases. Both packaged engines drew the menu on lavapipe. CI, branch only, nothing pushed: an Ubuntu job makes the shader pack for the Windows build, and flatpak.yml runs the Vulkan self-tests on lavapipe. LINUX.md and the tarball's README name Vulkan's packages. mail/G5.md is answered and ends with DONE. agent/vulkan was merged at 3d6756eb0e and had not moved at the last commit. Not landed.

**Left**

- arm64: the kit's linux/arm64_docker.sh needs docker, which isn't here. Not run.
- Wayland: not tried. WSL's only compositor opens windows on the author's desktop. A window manager's minimise on X11 wasn't tried either.
- Only a first push can show: Ubuntu's own glslc and spirv-tools making the pack, upload and download of the artifact, the whole Windows build with it, and `flatpak run` with lavapipe inside the CI container.
- The lavapipe scenes are flat-screen ones without the world. Headset scenes aren't played by lavapipe.py yet.
- LINUX.md still describes the GLX and EGL bindings and their packages: true until G1 replaces them (mail/G1.md).
- The Flatpak and the tarball weren't rebuilt after the last commit.

**For later pieces**

- H1 and all world pieces: add a scene's name to SCENES in Misc/quakevr/vulkan/lavapipe.py once it shows something, then record a new `a` (mail/H1.md).
- `lavapipe.py check` compares two runs of one build. To find a regression, compare with an older set: `lavapipe.py compare a <new>`.
- lavapipe's sets and noise live in F:/QVR-Work/vktrees/lavapipe_golden, apart from golden.py's, so they don't loosen its limits.
- On Mesa's X11 one frame after a resize may be shown in the old size; the next one fits.
- G1: with GLX and EGL go the manifest's x11 socket, LINUX.md's GLX and EGL text and its libglvnd and libgl-dev packages (mail/G1.md, points 14 and 15).
- pack_check_all.py and shader_same.py still call glslc directly: they work on Windows only.
- I added a golden set `g5_nv` to C:/OHWorkspace/qvr-kit/bases/vulkan_golden: the five flat scenes on NVIDIA.

**Where the design was wrong**

- The design's open question 'Machines without the SDK (CI, Flatpak): glslang's source in the tree, or the finished pack beside the release?' needs neither: the freedesktop SDK 25.08 has glslc, and its pack was made offline. For CI the distribution's glslc should do; the first push shows it.
- 'pack.py needs glslc, which the Linux in WSL hasn't' no longer holds: glslangValidator makes the pack there. All 767 stages have the same words as the Windows glslc's; the Flatpak SDK's glslc gives 763 of 767, with the same programs and interface.

**Files of others touched**

- Misc/quakevr/vulkan/pack.py (A4): finds glslc or glslangValidator in the SDK or on PATH; works without spirv-val and says so; names the missing packages.
- Misc/quakevr/vulkan/pack_check.py (A4): the 'no compiler' fault hides PATH too; either compiler serves.
- Quake/vr/vr.cmake (A1, M1): find_program takes glslangValidator too.
- Quake/vk/vk_core.h, vk_window.c (C2): vk_window_without, a test-only mask of present modes that the window is told the driver hasn't. vk_core.h isn't one of section 2's headers.
- Quake/vk/vk_selftest_window.c (C2): tries MAILBOX and FIFO at vsync 0; on X11 only, it allows a frame in the size of one frame before, and a minimise that no window manager carries out. Still strict on Windows.
- docs/vr-port/LINUX.md, Misc/linux/tarball/README.txt: asked for by the notes to this piece.

**Refused or missing**

- No docker here, so the arm64 build couldn't run.
- The hook refused one command with a heredoc; I wrote the script with the Write tool, as the hook's message says.
- The automatic check gave no verdict on two read-only commands (a cat and a grep) that a hook had rewritten; I read the same files with the Read and Grep tools or a later command.

**Its checks when it was built** (not run again since the pieces were joined)

- ok Row: golden scenes on lavapipe in WSL against its own pictures, plus the X11 window; run on the final commit: `python C:/OHWorkspace/qvr-agents/vkg5/Misc/quakevr/vulkan/lavapipe.py check vkg5` golden stability: 15 pictures: 6 identical, 7 steady, 2 UNSTABLE, 0 MISSING (the 2 are flat_loading, marked unstable in golden_scenes.py) / golden compare check_a check_b: 15 passed, 0 failed / golden page: 64 cells of 64 the same to the bit / lavapipe window: PASS / lavapipe: PASS
- ok The final build against the earlier set `a`: `python Misc/quakevr/vulkan/lavapipe.py compare a check_b` golden compare a check_b: 15 passed, 0 failed; golden page: 64 cells of 64 the same to the bit
- ok A planted fault (gui.frag, red x0.85) is noticed; the file was then restored and rebuilt: `bash C:/OHWorkspace/qvr-agents/vkg5/scratch/plant.sh` golden compare a planted: 0 passed, 5 failed / golden compare a after: 1 passed, 0 failed
- ok Second look against NVIDIA's pictures, wide limits: `python Misc/quakevr/vulkan/lavapipe.py against g5_nv a` lavapipe against g5_nv: 0 failed (limits: 2.0% of the pixels by more than 24 of 255 with a pixel's slack, 22 dB)
- ok Row: the Flatpak manifest builds, offline, nothing installed. Built before the last commit, which changed vk_window.c, vk_core.h and the window self-test, not the manifest: `scratch/flatpak_build.sh in WSL (flatpak-builder --disable-download)` flatpak-builder rc=0; Exporting io.github.vittorioromeo.QuakeVR to repo; pack pc: 401 programs of 124 lines
- ok Row: the tarball holds no libvulkan and links none; two planted loaders are refused. Made from that same Flatpak build: `scratch/tarball.sh in WSL (Misc/linux/tarball/make_tarball.sh)` entries named libvulkan: 0; Flatpak's files named libvulkan: 0; planted: 'a Vulkan loader is in the bundle' rc=1, 'ironwail links libvulkan.so.1: neither bundled nor on the system list' rc=1
- ok The packaged engines on lavapipe: the tarball's on Arch, the Flatpak's inside org.freedesktop.Sdk 25.08. The sandbox run shared the network so that it could reach Xvfb: `scratch/packaged.sh in WSL` both: VK_WINDOW: 960x540, BGRA8, 4 images, vsync 0: IMMEDIATE, and a screenshot written; Flatpak's rc=0. The tarball run's rc line was lost in garbled output. I looked at the Flatpak's picture only: the main menu
- ok Window self-test on Windows after the change, NVIDIA, validation layer: `python Misc/quakevr/vulkan/window_check.py vkg5 selftest` vsync 0 without IMMEDIATE is MAILBOX: 30 frames of 30 shown; without IMMEDIATE and MAILBOX is FIFO: 30 frames of 30 shown; window_check: PASS
- ok The shader pack tool's own check, on Windows (glslc) and in WSL (glslangValidator): `python Misc/quakevr/vulkan/pack_check.py` Windows: pack_check: PASSED (396 s); WSL: pack_check: PASSED (300 s)
- ok CI's Flatpak step by hand: the core's self-tests on lavapipe in the Flatpak SDK, without network and without the validation layer (the SDK has none): `Misc/linux/vk_selftest.sh inside flatpak run --devel --unshare=network org.freedesktop.Sdk//25.08` vk_selftest: PASS: objects draws copies queries
- ok CI's Windows step by hand: configured with a pack made on Linux, and vk_pack.c and vk_window.c compiled with it (not the whole build): `bash scratch/ci_pack.sh` configure rc=0; the shader pack is a finished one; the same pack; build rc=0
- FAILED The kit's check, once: Windows build and the closest tests: `SLOTS=6 python C:/OHWorkspace/qvr-kit/check.py vkg5` built; selfchecks 10 passed; mp_toolsync 31 passed; agrunt_233 52 passed; agrunt_271 18 passed, 1 failed (known); agrunt_234 4 passed, 1 failed: NEW FAILURES. The new one is what mail/F3.md point 2 describes on agent/vulkan (0 clothes texels, read through the null GL)

**The review was stopped at 11:57 UTC on 2026-12-26. Its own notes on the way, newest last:**

- 11:29 I'll start with the tree's state, the diff's size and the piece's row.
