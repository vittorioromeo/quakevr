#!/bin/bash
# flatvronly_test.sh <agent> -- vr_setup_option's VR-only settings in flatscreen play (his ask 2026-11-25; archive/ROUND26.md
# "flatmisc1125"): a headset-only one (Option::vrOnly: turning, sticks, teleport, grip, gadget, flashlight side, position,
# world scale, HUD) changes nothing in flatscreen play. Turning (VR only) and Default Speed (both modes) stepped, flat then
# with the headset; each run ends with its own script. (A map button's greyed screen: mp_test.py maplabels.)
AGENT=${1:-pickup}
source "$(dirname "$0")/qvrtest.sh"
HERE=$(dirname "$0"); mkdir -p "$HERE/scratch"
S="map vrtesthall; wait30; vr_snap_turn 45; cl_alwaysrun 1; wait2; vr_setup_option turning; vr_setup_option run; wait2; vr_snap_turn; cl_alwaysrun; toggleconsole; quit"
F='"vr_snap_turn" is|"cl_alwaysrun" is|VR only, no effect|^Turning:|^Default Speed:'
val() { grep -a "\"$2\" is" "$1" | head -1 | sed 's/^[^"]*"[^"]*" is "\([^"]*\)".*/\1/'; }
for mode in flat vr; do
  log=$HERE/scratch/flatvronly_$mode.log
  args=$([ $mode = flat ] && echo "-ExtraArgs -flatscreenmode" || echo "")
  bash $KIT/run.sh $AGENT $args -Script "$S" -Filter "$F" -Timeout 90 > "$log" 2>&1
  snap=$(val "$log" vr_snap_turn); run=$(val "$log" cl_alwaysrun)
  echo "  $mode: vr_snap_turn 45 -> $snap, cl_alwaysrun 1 -> $run"
  if [ $mode = flat ]; then
    check $([ "$snap" = "45" ] && grep -aq "Turning: VR only, no effect" "$log" && echo 1 || echo 0) "flat: Turning (VR only) changes nothing ($snap)"
    check $([ "$run" = "0" ] && echo 1 || echo 0) "flat: Default Speed (both modes) still steps ($run)"
  else
    check $([ "$snap" = "90" ] && [ "$run" = "0" ] && echo 1 || echo 0) "headset: both step (turning $snap, run $run)"
  fi
done
verdict; exit $fail
