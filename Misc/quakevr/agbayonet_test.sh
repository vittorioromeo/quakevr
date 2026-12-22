#!/bin/bash
# agbayonet_test.sh <agent> -- armed humanoids with bayonets (agbayonet; archive/ROUND26.md "agbayonet"): vr_agrunt_test 240
# (Quake/game/vr_armedgrunt_bayonet_test.cpp), headless, fast mode: bayonets fitted at spawn by the chance, the thrust up close
# (its stab's damage, never stuck in you), parried by your guard, the dropped gun keeps it, taken up, the Attach key takes
# it off and puts it on a nailgun. Ends `agbayonet: N passed, M failed`.
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
out=$(bash $KIT/run.sh $AGENT -Timeout 240 -Script "map vrtesthall; god; developer 1; wait5; setpos 0 300 25 0 0 0; wait5; vr_agrunt_test 240" \
    -QuitOn "^agtest: test 240 over" -Filter "(^agtest)")
echo "$out"
check $(grep -aq "^agtest: test 240 over: [0-9]* passed, 0 failed" <<<"$out" && echo 1 || echo 0) "the bayonet grunts' QC checks (vr_agrunt_test 240)"
verdict
exit $fail
