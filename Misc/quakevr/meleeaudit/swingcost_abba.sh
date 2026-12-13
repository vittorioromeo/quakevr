#!/bin/bash
# sw3_cost2.sh [order] [frames]: what the straight swings cost the server with 16 swinging, ABBA inside ONE run of the
# ThinLTO exe (--exclusive: alone on the machine), so that one claim of the machine covers every window: scene
# swingcost_16 (28 standing swingers), then a window of `frames` server frames per letter: O the old blend
# (vr_swingpath_old 1), N the straight way, the two ends made every frame (the game), P the same with the copies as at
# 43a81dec2a (vr_swingpath_cache 3), K the trial with the ends kept (vr_swingpath_cache 1). Each window prints its
# `swingcost:` lines (the frames with exactly 16 inside a swing apart). Output: stdout, ends "sw3_cost done".
K=C:/OHWorkspace/qvr-kit
ORDER=${1:-ONPKKPNOONPKKPNO}
FRAMES=${2:-1440}
LOCK=$K/scratch/pcprof.lock
if [ -f $LOCK ] && ! grep -q "^swings3" $LOCK; then echo "pcprof.lock held: $(cat $LOCK)"; echo "sw3_cost done (not run)"; exit 1; fi
echo "swings3 (fs6base): the swing path's cost, 16 swinging, ABBA" > $LOCK
S="sv_random_seed 1; vr_scenario swingcost_16; wait300"
for c in $(echo "$ORDER" | grep -o .); do
    case $c in
        O) PRE="vr_swingpath_cache 0; vr_swingpath_old 1" ;;
        N) PRE="vr_swingpath_old 0; vr_swingpath_cache 0" ;;
        P) PRE="vr_swingpath_old 0; vr_swingpath_cache 3" ;;
        K) PRE="vr_swingpath_old 0; vr_swingpath_cache 1" ;;
    esac
    S="$S; $PRE; echo sw3_window $c; vr_swingpath_cost $FRAMES 16; wait$((FRAMES + 40))"
done
S="$S; echo sw3_cost_end"
bash $K/run.sh --exclusive fs6base -Timeout 900 -Script "$S" -QuitOn "^sw3_cost_end" -Filter "^swingcost: old|^sw3_window" 2>&1 \
    | tr -d '\r\n' | sed "s/sw3_window/\nwindow/g; s/swingcost: old/\n  old/g" | grep -a "window\|old"
mv $LOCK $K/scratch/old_pcprof_swings3_$(date +%H%M%S).lock
echo "sw3_cost done"
