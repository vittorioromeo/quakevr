#!/bin/bash
# flatreloadpath_test.sh <agent> [guns] [strip] -- flatfix4 (his words 2026-11-28 item 8: "after the shells/magazine is put into
# place ... it first goes back down to the side of the player's body and then grabs the gun again"): one real procedural
# reload per gun in flat-screen play (R, partly fired, as he plays: holsters on), the free hand's path traced every frame
# (vr_flat_prl_path) from the trip's start until it holds the gun's 2H grip again (or a second after the trip: a gun drawn
# with the stance's look, or none). flatreloadpath_check.py: from the reload's end (the last round in) the drawn hand goes
# straight to where it settles on the gun, never down by the body's side first; one-handed guns are noted. Each run ends on
# its "fprl_path: done" line (-QuitOn). Guns: sg ssg ng sng lg np gl px rl rv (default all). "strip" as the third argument:
# also a screenshot every 4th frame from the reload's end (vr_flat_prl_path 2) laid out into
# <worktree>/scratch/flatfix4_<gun>.png (flatreloadpath_strip.py), looking 15 degrees down.
# Prints "flatreloadpath_test: N passed, M failed".
AGENT=${1:?agent}
GUNS=${2:-sg ssg ng sng lg np gl px rl rv}
STRIP=${3:-}
QT_NAME=flatreloadpath_test
source "$(dirname "$0")/qvrtest.sh"
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch/flatreloadpath
mkdir -p "$S"
HERE=$(dirname "$0")
PATHV=1
PITCH=0
OUTARG=""
if [ "$STRIP" = strip ]; then PATHV=2; PITCH=15; fi
BASE="map vrtesthall; god; notarget; developer 1; vr_flat_autoreload 0; vr_flat_proc_reload 1; vr_flat_proc_reload_debug 1; wait5; setpos 0 300 25 $PITCH 90 0; wait5"
PART="+attack; wait30; -attack; wait10"
SHOT="+attack; wait5; -attack; wait90"
R="vr_flat_prl_path $PATHV; vr_mock_key r down; wait2; vr_mock_key r up"
for GUN in $GUNS; do
    case $GUN in
        sg) GIVE="impulse 154; wait20; $PART" ;;
        ssg) GIVE="impulse 155; give s 50; wait20; +attack; wait3; -attack; wait150; +attack; wait3; -attack; wait30" ;;
        ng) GIVE="impulse 156; give n 100; wait20; $PART" ;;
        sng) GIVE="impulse 157; give n 100; wait20; $PART" ;;
        lg) GIVE="impulse 161; give c 60; wait20; $PART" ;;
        np) GIVE="vr_test_give_wid 29; impulse 149; give n 100; wait20; $PART" ;;
        gl) GIVE="impulse 158; give r 50; wait20; +attack; wait300; -attack; wait20" ;;
        px) GIVE="impulse 159; give r 50; wait20; +attack; wait300; -attack; wait20" ;;
        rl) GIVE="impulse 160; give r 50; wait20; +attack; wait400; -attack; wait20" ;;
        rv) GIVE="vr_test_give_wid 31; impulse 149; give s 50; wait80; $SHOT; $SHOT" ;;
        *) echo "flatreloadpath_test: unknown gun $GUN"; continue ;;
    esac
    [ "$STRIP" = strip ] && OUTARG="-Clean -Out $S/${GUN}_raw.png"
    # (wait900: a safety net only; the run ends on the trace's own last line.)
    bash $KIT/run.sh $AGENT $OUTARG -ExtraArgs -flatscreenmode -Script "$BASE; $GIVE; crosshair 0; $R; wait900; echo fprl_path: timed out; toggleconsole; quit" \
        -QuitOn "^fprl_path: (done|timed out)" -Timeout 200 -Filter '^fprl_path|^flatprocreload: .*(->|cancel)' > "$S/$GUN.log" 2>&1
    while read -r verdict msg; do
        check $([ "$verdict" = ok ] && echo 1 || echo 0) "$msg"
    done < <(python "$HERE/flatreloadpath_check.py" "$S/$GUN.log" "$GUN")
    if [ "$STRIP" = strip ]; then
        DIR=$(grep -a -o "full size in .*" "$S/$GUN.log" | sed 's/^full size in //' | tr -d '\r')
        python "$HERE/flatreloadpath_strip.py" "$S/$GUN.log" "$DIR" "C:/OHWorkspace/qvr-agents/$AGENT/scratch/flatfix4_$GUN.png" "$GUN"
    fi
done
verdict
exit $fail
