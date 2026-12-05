#!/bin/bash
# flatadscrouch_test.sh <agent> -- flatscreen, the sights held steady through a crouch (ROUND26 "adscrouch"; his note
# 2026-12-05: "at the end of the crouch, there is a bit of a jolt that happens to the weapon model that makes it [...]
# obscure my camera for a split second"). Each long gun on its sights (vr_flat_aim 1), looking level and 10 degrees
# up, crouches 40 frames and stands (vr_flat_crouch_trace 100: the drawn gun's place and turn in the drawn view's frame,
# a line a frame), then the same with a jump in the crouch; on e1m1 and vrstart. Each trace's `flatcrouchsight:` line
# must say "sighted throughout" and PASS: the drawn gun never moved more than 0.15 units or 1 degree a frame in the view.
# Before the fix the body's own collision (vr_body_collide) blocked the sighted hand on the crouched torso, pushed it
# out over five frames and let it go: the shotgun stepped 0.86 units across the view in one frame.
# Fast mode; each map's run ends on its own echo (-QuitOn).
AGENT=${1:-quest}
source "$(dirname "$0")/qvrtest.sh"
export QVR_AUTHOR_WAIT_ALWAYS=1
HERE=$(dirname "$0"); mkdir -p "$HERE/scratch"
MAPS=${MAPS:-"e1m1 vrstart"}
GUNS=${GUNS:-"4 5"}   # the ironsight long guns: shotgun, super shotgun (vr_weapon_ids.h)
# The zoom-only guns (weapons.txt fsight_mode 1: nailgun, rocket launcher) stay in their pose aimed: their traces are
# printed ("not judged"), not checked (the crouched pose's eased offsets carry them up to ~1.2 units a frame).
ZOOM=${ZOOM:-"6 10"}

# One case: the gun drawn and sighted, the look set (frames of +lookup at 72 degrees a second: 1 degree a frame), one
# traced crouch (its 100 frames: 40 held, 60 standing back up and settled), the sights let go.
case_crouch() { # <wid> <up degrees> <jump: 0/1>
  local look="centerview; wait2;"
  [ "$2" != "0" ] && look="$look cl_pitchspeed 72; +lookup; wait$2; -lookup; wait2;"
  local hold="+flatcrouch; wait40; -flatcrouch; wait64;"
  [ "$3" = "1" ] && hold="+flatcrouch; wait30; +jump; wait2; -jump; wait8; -flatcrouch; wait64;"
  echo "vr_test_give_wid $1; impulse 149; wait60; $look vr_flat_aim 1; wait60; echo flatadscrouch case $1 $2 $3; vr_flat_crouch_trace 100; $hold vr_flat_aim 0; wait30;"
}

for map in $MAPS; do
  S="map $map; god; notarget; developer 1; r_norefresh 0; vr_flat_bob 0; wait30;"
  for w in $GUNS $ZOOM; do
    S="$S $(case_crouch $w 0 0) $(case_crouch $w 10 0)"
  done
  S="$S $(case_crouch 4 10 1) $(case_crouch 5 0 1) echo flatadscrouch run done; toggleconsole; quit"
  log=$HERE/scratch/flatadscrouch_$map.log
  bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode" -Script "$S" -Filter "^flatadscrouch|^flatcrouchsight|^flatcrouch: trace" -QuitOn "flatadscrouch run done" -Timeout 400 > "$log" 2>&1
  check $(grep -aq "flatadscrouch run done" "$log" && echo 1 || echo 0) "$map: the run reached its end (not its timeout)"
  # Each case's name line, then its trace's sight verdict.
  while read -r line; do
    case "$line" in
      flatadscrouch\ case*) name=$(awk '{ printf "gun %s up %s jump %s", $3, $4, $5 }' <<<"$line"); wid=$(awk '{ print $3 }' <<<"$line") ;;
      flatcrouchsight:*) if [[ " $ZOOM " == *" $wid "* ]]; then echo "  $map $name (zoom-only, not judged): ${line#flatcrouchsight: }"; continue; fi
        check $(grep -q "sighted throughout, .*: PASS" <<<"$line" && grep -vq "not sighted" <<<"$line" && echo 1 || echo 0) "$map $name: the sights stay steady (${line#flatcrouchsight: })" ;;
    esac
  done < <(grep -a "^flatadscrouch case\|^flatcrouchsight" "$log")
  n=$(grep -ac "^flatcrouchsight" "$log")
  want=$(( ($(wc -w <<<"$GUNS") + $(wc -w <<<"$ZOOM")) * 2 + 2 ))
  check $([ "$n" = "$want" ] && echo 1 || echo 0) "$map: every case traced ($n of $want)"
done

verdict; exit $fail
