#!/bin/bash
# mantledrawn_take.sh <agent> <take.csv> <drawn mode> [extra console commands]: one of his voice notes' instant replays
# (quakevr/notes/vrmantle_*_replay.csv) played on map vrmantle with vr_climb_debug_drawn <mode> (1: the hands as they
# are, 3: as before vrfeel2), as ROUND28 "vrfeel s1" replays a note's take: the player put at the take's first place,
# his world scale, height and floor, the mock's head at his, then vr_motion_play ... noplace. Prints the climb's lines
# and the "climbdrawn:" lines (mantledrawn_test.sh's take cases sum them up).
AGENT=${1:?agent}
TAKE=${2:?take}
MODE=${3:-1}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
hdr() { grep -a -m1 "^# $1:" "$TAKE" | sed 's/^[^:]*: *//' | tr -d '\r'; }
first=$(grep -a -v "^#" "$TAKE" | sed -n 2p)
col() { # col <name>: the first frame's value of a column
  grep -a -v "^#" "$TAKE" | head -1 | tr ',' '\n' | grep -n -x "$1" | cut -d: -f1 | head -1
}
val() { echo "$first" | cut -d, -f"$(col "$1")"; }
# (the take's frames are the headset's, 90 a second; the game's waits are 72 a second: its length and the setup's)
WAIT=$(($(grep -a -v "^#" "$TAKE" | grep -c "") * 8 / 10 + 250))
X=$(val sv_org_w_x) Y=$(val sv_org_w_y) Z=$(val sv_org_w_z) YAW=$(val yaw) HEAD=$(val head_z_m)
# (DX, DY: the start moved by as much. The replay walks by the take's stick at this build's speeds, not his: a run-up
# ends a few dozen units off, and the take's hands must come down on the same block.)
X=$(awk -v a="$X" -v d="${DX:-0}" 'BEGIN { print a + d }') Y=$(awk -v a="$Y" -v d="${DY:-0}" 'BEGIN { print a + d }')
[ -n "$SHOW" ] && echo "at $X $Y $Z yaw $YAW head $HEAD wait $WAIT"
bash "$KIT/run.sh" "$AGENT" -Script "map vrmantle; wait15; god; notarget; vr_climb_debug 1; vr_climb_debug_drawn $MODE; $4; setpos $X $Y $Z 0 $YAW 0; noclip; vr_world_scale $(hdr vr_world_scale); vr_height_calibration $(hdr vr_height_calibration); vr_floor_offset $(hdr vr_floor_offset); vr_mock_hand head 0 $HEAD 0; wait110; vr_motion_play $TAKE map vrmantle noplace; wait$WAIT; echo VM_DONE" \
  -QuitOn "VM_DONE" -Timeout 400 -Filter "climb:|climbdrawn|vr_motion_play:|VM_DONE" 2>&1 |
  grep -a "climb:\|climbdrawn\|vr_motion_play:" | grep -v "grunt\|hold search\|eases onto\|no hold\|climbstamina" | tr -d '\r'
