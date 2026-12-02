#!/bin/bash
# worldparts_test.sh <agent> -- the parts of the guns lying about (their magazine, ammo screen and button: vr_view.cpp
# setupWorldWeapons, setupMagazines; the author's note vrfiringrange_2026-10-09_12-35-45: they popped in and out a few
# metres off), headless, in vrfiringrange (its tables' 30-odd guns, six of them magazine guns): from the spawn and from
# 1500 units over the tables (noclip, setpos), how many show their screen and their magazine and the farthest that does
# (vr_reload_debug's once-a-second prints): at the defaults (vr_weapon_world_attach_range 2500, _max 32) all of them;
# at 300 units and 6 guns (short of the old 320: the spear lies 322-336 units from the spawn, so 320 caught it in some runs) none from either place; with the range at 1000, none past it.
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
export TB_COLLECT_STUBS=${TB_COLLECT_STUBS-1} # (the collect pass without its log-reading tools: testbatch.sh)
export TB_NODRAW=${TB_NODRAW-1} # (batched frames not drawn: no check here reads the drawing; testbatch.sh)
# (The body: tb_main plays its runs as batches, testbatch.sh; TB_SLOW=1: each alone by run.sh, as before.)
tb_body() {
fail=0
source "$(dirname "$0")/../qvrtest.sh"
# "<screens> <magazines> <farthest>" in the last second, from `$1` (a setpos, or none), with the settings `$2`.
count() {
    local at=""
    [ -n "$1" ] && at="noclip;setpos $1;"
    local log=$(tb_run_sh -Script "map vrfiringrange;wait90;developer 1;vr_reload_debug 1;$2;${at}wait90;echo MARK;wait80;toggleconsole;quit" -Filter "^MARK|^world gun|^reload: a lying" 2>&1 | sed -n '/^MARK/,$p' | sort -u)
    local far=$(echo "$log" | grep "^world gun" | sed -n 's/.* \([0-9][0-9]*\) units off$/\1/p' | sort -n | tail -1)
    echo "$(echo "$log" | grep -c "^world gun") $(echo "$log" | grep -c "^reload: a lying") ${far:-0}"
}
for row in "spawn|" "above|0 -940 1500"; do
    name=${row%%|*}; at=${row#*|}
    set -- $(count "$at" "echo defaults"); s=$1; m=$2; f=$3
    set -- $(count "$at" "vr_weapon_world_attach_range 300;vr_weapon_world_attach_max 6"); os=$1; om=$2
    check $([ $s -ge 30 ] && [ $m -ge 6 ] && echo 1 || echo 0) "from the $name: $s screens and $m magazines (all the guns: 30 and 6 or more), the farthest $f units off"
    check $([ $os = 0 ] && [ $om = 0 ] && echo 1 || echo 0) "from the $name at 300 units (the old 320, less the spear's margin) and 6 guns: $os screens, $om magazines"
done
set -- $(count "0 -940 1500" "vr_weapon_world_attach_range 1000"); s=$1; f=$3
check $([ $s = 0 ] && echo 1 || echo 0) "the range at 1000, 1500 units over the tables: $s screens"
set -- $(count "" "vr_weapon_world_attach_range 400"); s=$1; f=$3
check $([ $f -le 400 ] && echo 1 || echo 0) "the range at 400, from the spawn: $s screens, the farthest $f units off"
verdict
exit $fail
}
source "$(dirname "$0")/../testbatch/testbatch.sh"
tb_main "$AGENT" tb_body "$@"
