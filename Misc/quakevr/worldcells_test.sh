#!/bin/bash
# worldcells_test.sh <agent> -- the world's cells (vr_worldcells.cpp; DEFORMATION.md "World cells"), headless on e1m1 and vrstart
# with vr_geomod 1 (vr_cells_test's phases, vr_worldcells_test.cpp):
#   index   the dynamic and static indexes against a walk of every item: each query finds exactly the items it meets;
#   settle  the subscribers' changed cells taken; a carve ahead (vr_test_carve_world, the same frame);
#   carve   the box-only subscriber (map light shadows) holds exactly the box's cells, the decor's the box's and none
#           past the box and their margin, none marked everywhere;
#   took    some frames later each module that ran took the carve's cells (not every cell), at least one did;
#   hull    a second, overlapping carve kept the collision's carved brushes' parts (hull::makeCarved incremental),
#           and its pieces hash the same as made all again from nothing.
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_cells_test
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;map e1m1;wait15;god;notarget;$T index;wait;$T settle;\
vr_test_carve_world;$T carve;wait;wait;wait;wait;$T took;vr_test_carve_world cylinder 40 80;$T hull;vr_cells_dump;\
toggleconsole;quit" \
	-Filter "^cells|^vr_cells|^  |FAIL|^deform" -QuitOn "cells_hull: \d+ passed" -Timeout 240 2>&1 | tr -d '\r')
echo "$log" | grep -a "^cells\|FAIL\|^vr_cells_dump\|^  "
for p in index carve took hull; do
	expect_verdict "$log" "cells_$p" "vr_cells_test $p"
done
# Large enough to activate solid indexing. Exercise both local and map-wide queries.
log=$(bash "$KIT/run.sh" "$AGENT" -Script "vr_geomod 1;map vrstart;wait60;$T solids;quit" \
    -Filter "^cells|^vr_cells|FAIL" -QuitOn "cells_solids: [0-9]+ passed" -Timeout 240 2>&1 | tr -d '\r')
echo "$log" | grep -aE "^cells|FAIL"
expect_verdict "$log" "cells_solids" "vrstart solid selection"
verdict
exit $fail
