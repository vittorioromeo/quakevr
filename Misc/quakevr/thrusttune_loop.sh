#!/bin/bash
# thrusttune_loop.sh <agent> -- the Bayonet Thrust Loop (Debug > Tests; the Rig Studio's Bayonet Thrust timeline;
# Quake/game/vr_armedgrunt_bayonet_test.cpp VR_AGBY_LoopFrame), headless, fast mode: vr_agrunt_test 243 (at a dummy, side on) with
# scratch2 3: three thrusts, each seen to draw back, extend past 10 units (its Bayonet Thrust keys, aimed along the way)
# and come back, then it stops itself (its grunt and dummy removed). Ends on "agtest: agbyloop: N passed, M failed";
# exits 1 on a failure.
AGENT=${1:?worktree name}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
OUT=$(bash $KIT/run.sh $AGENT -Timeout 120 -Script "map vrtesthall; god; notarget; developer 1; wait5; setpos 0 300 25 0 0 0; wait5; scratch2 3; vr_agrunt_test 243" \
    -QuitOn "^agtest: agbyloop: [0-9]+ passed" -Filter "(^agtest: agbyloop|rror|CRASH)" 2>&1 | grep -v "^$")
echo "$OUT"
echo "$OUT" | grep -q "^agtest: agbyloop: 3 passed, 0 failed" && echo "thrusttune_loop: 1 passed, 0 failed" && exit 0
echo "thrusttune_loop: 0 passed, 1 failed"
exit 1
