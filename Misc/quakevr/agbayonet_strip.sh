#!/bin/bash
# agbayonet_strip.sh <agent> [kinds] -- the bayonet thrust's frame strips for his review (agbayonet): vr_agrunt_test 242
# for each armed humanoid kind in `kinds` (vr_agrunt_test_kind; default "0 1": the grunt and the enforcer), side on (its
# target a stand-in on its right as you see it) and at you (your view): eight shots over the thrust (its aim, the draw
# back, drawn back, the drive, the blow, held out, coming back), composed two a row into
# <worktree>/scratch/agbayonet_k<kind>_side.png and _view.png.
AGENT=${1:?agent}
KINDS=${2:-0 1}
source "$(dirname "$0")/qvrtest.sh"
for k in $KINDS; do
    for v in 0 1; do
        name=side; [ "$v" = 1 ] && name=view
        bash $KIT/run.sh $AGENT -Clean -Timeout 180 -Script "map vrtesthall; god; notarget; developer 1; crosshair 0; wait5; setpos 0 300 25 0 0 0; wait5; vr_agrunt_test_kind $k; scratch1 $v; vr_agrunt_test 242" \
            -QuitOn "^agtest: agbystrip: done" -Filter "(^agtest: agbystrip|agbayonet)" -Out agbayonet_k${k}_${name}.png
    done
done
