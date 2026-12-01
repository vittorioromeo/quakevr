#!/bin/bash
# flatflame_test.sh <agent> -- a held wall torch's flame on the torch's head as drawn (flatfix 2026-12-01, his words item 17:
# the flame "seems to lag behind a little bit too much when moving in flatscreen, it also doesn't seem to respect the
# camera/viewmodel bobbing"; walltorch::followDrawn, vr_walltorch_flame_follow). Headless, -flatscreenmode, fast frames.
# A wall torch spawned ahead and taken in the main hand (vr_test_walltorch_shot 24), running in a circle (the walk's bob, the
# turn's lag): vr_walltorch_flametrace 144 (2 s) with vr_walltorch_flame_follow 0 (as before: where the game put the stick)
# and 1 (the default). flatflame_check.py: the drawn torch moved off the game's place (at least 1 unit: what the flame must
# follow), unfollowed the flame lagged that much, followed it stays within a unit of the head on every frame held.
# Ends on the check's verdict line "flatflame: N passed, M failed"; the game run ends on its own "flatflame: runs done".
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch/flatflame
mkdir -p "$S"
HERE=$(cd "$(dirname "$0")" && pwd -W)
TRACE="vr_walltorch_flametrace 144; wait150"
SCRIPT="map vrtesthall; god; notarget; developer 1; wait5; setpos 0 300 25 0 90 0; noclip 0; wait5; \
vr_physics_spawn light_torch_small_walltorch 48 0; wait20; vr_test_walltorch_shot 24; wait30; +forward; +right; wait40; \
vr_walltorch_flame_follow 0; $TRACE; vr_walltorch_flame_follow 1; $TRACE; -forward; -right; \
echo flatflame: runs done; toggleconsole; quit"
bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode -Script "$SCRIPT" -QuitOn "^flatflame: runs done" -Timeout 120 \
    -Filter "^(walltorch flametrace|walltorch grip result|flatflame)" > "$S/run.log" 2>&1
grep "^walltorch" "$S/run.log"
python "$HERE/flatflame_check.py" "$S/run.log"
