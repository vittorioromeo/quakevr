#!/bin/bash
# crouchfps_test.sh <agent> -- flatscreen, crouched in a carved hole in the ground with a gun: the pose's wall search
# stays cheap (ROUND28 "crouchfps"; his note 2026-12-12: "Crouching and walking towards a carved hole or while inside a
# carved hole in the ground makes the FPS drop massively ... from over 250 to below 100. Only seems to happen with a
# weapon equipped").
# The gun in a hole stands in its walls whatever the pose does, so every step of the wall search (flatsight's tilt and
# room: vr_flatsight.cpp tiltNeedFor, roomFor) found it still in the wall -- and traced every one of the weapon's
# points' lines to say so: 1,150 lines a hand a pose where a free gun costs 155, up to three poses a frame walking,
# each line a move through the carved world and the crater's group. A step that only asks "still in the wall?" now
# stops at the first point that is (handpose::gunDepth's stopPast).
# One run on e1m1: a shotgun drawn, a pit carved into the floor at his feet (vr_test_carve_world: a cylinder where the
# crosshair meets the floor looking 75 degrees down), then crouched and walked into it. The profiler's counts (deterministic:
# moves a frame, not times) standing before the carve and crouched in the hole:
# - the carve was made and he stands lower in it than he stood;
# - crouched in the pit the frame's moves stay under MOST (before crouchfps: 1,181 a frame with this one gun;
#   after its first stage: 733; with a search's lines asked once, s2: 641);
# - standing free the frame's moves stay under FREE (s2's line memo: 88; 183 without it).
# Fast mode; the run ends on its own echo (-QuitOn).
AGENT=${1:-quest}
source "$(dirname "$0")/qvrtest.sh"
export QVR_AUTHOR_WAIT_ALWAYS=1
HERE=$(dirname "$0"); mkdir -p "$HERE/scratch"
MOST=${MOST:-900}        # moves a frame crouched in the hole, at most
FREE=${FREE:-120}        # moves a frame standing free with the gun, at most
LOOK=${LOOK:-75}         # looking this far down (degrees) at the floor at his feet
CARVE=${CARVE:-cylinder 26 80} # vr_test_carve_world's shape there: a pit
RUNFLAGS=${RUNFLAGS:-}   # (run.sh's: --lto to count another build's exe)

S="map e1m1; wait15; god; notarget; vr_geomod 1; vr_flat_bob 0; wait30; vr_test_give_wid 4; impulse 149; wait60;"
S="$S vr_profile_hitch 0; vr_profile_interval 0; vr_profile 1; wait120; echo crouchfps standing; viewpos; vr_profile_report 0.3;"
S="$S cl_pitchspeed 72; +lookdown; wait${LOOK}; -lookdown; wait2; vr_test_carve_world ${CARVE}; wait30; centerview; wait10;"
S="$S +flatcrouch; wait60; +forward; wait30; -forward; wait150; echo crouchfps inhole; viewpos; vr_profile_report 0.3;"
S="$S -flatcrouch; wait10; echo crouchfps run done; toggleconsole; quit"
log=$HERE/scratch/crouchfps.log
bash $KIT/run.sh $RUNFLAGS $AGENT -ExtraArgs "-flatscreenmode" -Script "$S" \
  -Filter "^crouchfps|^deform: carved|^Player pos|^counts a frame" -QuitOn "crouchfps run done" -Timeout 300 > "$log" 2>&1
check $(grep -aq "crouchfps run done" "$log" && echo 1 || echo 0) "the run reached its end (not its timeout)"
check $(grep -aq "^deform: carved the world" "$log" && echo 1 || echo 0) "the floor at his feet was carved ($(grep -a "^deform: carved" "$log" | head -1 | cut -c1-90))"
# (each phase's lines follow its echo: the player's place, then the profiler's counts)
z0=$(awk '/^crouchfps standing/ { on = 1 } on && /^Player pos/ { gsub(/[()]/, ""); print $5; exit }' "$log")
z1=$(awk '/^crouchfps inhole/ { on = 1 } on && /^Player pos/ { gsub(/[()]/, ""); print $5; exit }' "$log")
t0=$(awk '/^crouchfps standing/ { on = 1 } on && /^counts a frame/ { split($6, a, "/"); print a[1]; exit }' "$log")
t1=$(awk '/^crouchfps inhole/ { on = 1 } on && /^counts a frame/ { split($6, a, "/"); print a[1]; exit }' "$log")
check $(awk -v a="${z0:-x}" -v b="${z1:-x}" 'BEGIN { print (a != "x" && b != "x" && b + 8 < a) ? 1 : 0 }') "he stands in the hole (his origin's height ${z0:-?} -> ${z1:-?})"
check $(awk -v a="${t0:-0}" -v b="${t1:-0}" 'BEGIN { print (a > 0 && b > a) ? 1 : 0 }') "the gun meets the hole's walls (moves a frame standing ${t0:-?}, crouched in the hole ${t1:-?})"
check $(awk -v b="${t1:-0}" -v m="$MOST" 'BEGIN { print (b > 0 && b <= m) ? 1 : 0 }') "crouched in the hole the frame's moves stay under $MOST (${t1:-?})"
check $(awk -v b="${t0:-0}" -v m="$FREE" 'BEGIN { print (b > 0 && b <= m) ? 1 : 0 }') "standing free the frame's moves stay under $FREE (${t0:-?}: the search asks a line once)"

verdict; exit $fail
