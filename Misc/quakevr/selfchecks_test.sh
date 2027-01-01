#!/bin/bash
# selfchecks_test.sh <agent> -- the engine's own PASS/FAIL self-checks, headless on e1m1 (fresh map):
#   vr_modelmetadata_test  full model IDs and pack-relative traits, including owned expansions
#   vr_rope_wire_test      identical lengths, per-piece lengths, absent and truncated payloads
#   vr_hull_cachetest     the monster hull cache past its old 12-size limit: every compiled tree revisited, the same
#                         (vr_hull.cpp)
#   vr_physics_mtbench    Box3D's step with 1..N workers: the same world hash with every worker count (vr_box3d.cpp)
#   vr_motion_header_check  the weapon anchors through a motion take's header and back, an old take's vertex index to the
#                         default (vr_motion_play.cpp)
#   vr_mp_holster_check   the bots' baked default holsters (defaultHolsterCal, vr_mpavatar.cpp) against the shipped holster/body
#                         defaults (holsterbake): a changed default makes it fail, naming the fields and how to re-bake
#   vr_multiview_check    every graphics program's multiview twin builds (single-pass stereo; STEREO.md, "Multiview-ready:
#                         the check"): a failure not on its allow-list fails (vr_stereo_single.cpp). It runs last: the
#                         run ends on its verdict line.
# Prints a PASS or FAIL line for each; exits 1 on a failure. (Debug-menu-only aids until 2026-10-09:
# archive/TECHDEBT_2026-10-09.md, 5.)
AGENT=${1:?worktree name}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
OUT=$(bash $KIT/run.sh $AGENT -Script "map e1m1;wait30;vr_modelmetadata_test;vr_rope_wire_test;vr_net_reliable_test cleanup;vr_effect_order_test;vr_drips_cleanup_test;vr_rigdata_reload_test;vr_hull_cachetest;vr_physics_mtbench 200 300;vr_motion_header_check;vr_mp_holster_check;vr_multiview_check;toggleconsole;quit" \
    -Filter "^modelmetadata:|^vr_rope_wire_test:|^weapon_cleanup:|^vr_effect_order_test:|^vr_drips_cleanup_test:|^vr_rigdata_reload_test:|^vr_hull_cachetest:|^vr_motion_header_check:|^vr_physics_mtbench: [a-zA-Z]|^vr_mp_holster_check:|^vr_multiview_check:|rror|CRASH" \
    -QuitOn "^vr_multiview_check: [0-9]+ passed" -Timeout 600 2>&1 | grep -v "^$" | grep -v "^exit=0" | grep -v "^exit=quit-on")
echo "$OUT"
fail=0
if echo "$OUT" | grep -Eq "^modelmetadata: PASS checks=[1-9][0-9]* loaded=[1-9]"; then echo "PASS model metadata"; else
    echo "FAIL model metadata"; fail=1; fi
for test in weapon_cleanup vr_effect_order_test vr_drips_cleanup_test vr_rigdata_reload_test; do
    if grep -Eq "^$test: [1-9][0-9]* passed, 0 failed" <<<"$OUT"; then
        echo "PASS $test"
    else
        echo "FAIL $test"
        fail=1
    fi
done
if echo "$OUT" | grep -Eq "^vr_rope_wire_test: [1-9][0-9]* passed, 0 failed"; then echo "PASS rope lengths"; else
    echo "FAIL rope lengths"; fail=1; fi
if echo "$OUT" | grep -q "^vr_hull_cachetest: PASS"; then echo "PASS hull cache"; else echo "FAIL hull cache"; fail=1; fi
if echo "$OUT" | grep -q "^vr_physics_mtbench: the same with every worker count"; then echo "PASS physics workers"; else
    echo "FAIL physics workers"; fail=1; fi
if echo "$OUT" | grep -q "^vr_motion_header_check: .*(PASS)"; then echo "PASS motion take header anchors"; else
    echo "FAIL motion take header anchors"; fail=1; fi
if echo "$OUT" | grep -q "^vr_mp_holster_check: PASS"; then echo "PASS bot default holsters"; else
    echo "FAIL bot default holsters (defaultHolsterCal is stale: see the vr_mp_holster_check line)"; fail=1; fi
if echo "$OUT" | grep -q "^vr_multiview_check: SKIP"; then echo "skipped: multiview twins (no GL_OVR_multiview2)"
elif echo "$OUT" | grep -q "^vr_multiview_check: [1-9][0-9]* passed, 0 failed"; then echo "PASS multiview twins"; else
    echo "FAIL multiview twins"; fail=1; fi
exit $fail
