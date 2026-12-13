#!/bin/bash
# swingcost_abba.sh <agent> [order] [frames]: what the straight swings cost the server with 16 swinging, ABBA inside ONE run of the
# ThinLTO exe (--exclusive: alone on the machine), so that one claim of the machine covers every window: scene
# swingcost_16 (28 standing swingers), then a window of `frames` server frames per letter: O the old blend
# (vr_swingpath_old 1), N the straight way (the game: the two ends made every frame). Each window prints its
# `swingcost:` lines (the frames with exactly 16 inside a swing apart). Output: stdout, ends "sw3_cost done".
K=C:/OHWorkspace/qvr-kit
AGENT=${1:?agent}
ORDER=${2:-ONNOONNO}
FRAMES=${3:-1440}
LOCK=$K/scratch/pcprof.lock
if [ -f $LOCK ]; then echo "pcprof.lock held: $(cat $LOCK)"; echo "sw3_cost done (not run)"; exit 1; fi
echo "swingcost_abba ($AGENT): the swing path's cost, 16 swinging, ABBA" > $LOCK
S="sv_random_seed 1; vr_scenario swingcost_16; wait300"
for c in $(echo "$ORDER" | grep -o .); do
    case $c in
        O) PRE="vr_swingpath_old 1" ;;
        *) PRE="vr_swingpath_old 0" ;;
    esac
    S="$S; $PRE; echo sw3_window $c; vr_swingpath_cost $FRAMES 16; wait$((FRAMES + 40))"
done
S="$S; echo sw3_cost_end"
bash $K/run.sh --exclusive $AGENT -Timeout 900 -Script "$S" -QuitOn "^sw3_cost_end" -Filter "^swingcost: old|^sw3_window" 2>&1 \
    | tr -d '\r\n' | sed "s/sw3_window/\nwindow/g; s/swingcost: old/\n  old/g" | grep -a "window\|old"
mv $LOCK $K/scratch/old_pcprof_swingcost_$(date +%H%M%S).lock
echo "sw3_cost done"
