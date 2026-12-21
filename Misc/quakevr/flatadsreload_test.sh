#!/bin/bash
# flatadsreload_test.sh <agent>: the aim button pressed during a reload (flat play, vr_flat_block_ads_reload 1): held on,
# the ironsight comes on right after the reload's end and not before; let go before the end, it stays off. The shotgun,
# partly fired, by the procedural reload.
KIT=C:/OHWorkspace/qvr-kit
AGENT=${1:-setuppics}
P="vr_flat_holsters 0; map vrtesthall; god; notarget; developer 1; vr_flat_reload_debug 1; vr_flat_proc_reload_debug 1; vr_flat_autoreload 0; vr_flat_proc_reload 1; vr_flatplay_debug 1; wait5; setpos 0 300 25 0 90 0; wait5"
G="impulse 154; wait20; +attack; wait100; -attack; wait30; vr_mock_key r down; wait2; vr_mock_key r up; wait24"
F="^flat proc reload: main hand (done|cancelled)|^flatsight: ironsight|^ADSR"
run() { QVR_LANE=$1 bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode -Script "$P; $G; echo ADSR_PRESS; +offhandattack; $2; echo ADSR_END; -offhandattack; wait5; toggleconsole; quit" -Filter "$F" -Timeout 60 | grep -E "$F"; }
run 1 "wait500" > scratch/adsr_held.txt &
run 2 "wait10; -offhandattack; wait490" > scratch/adsr_tap.txt &
wait
HELD=$(grep -oE "ADSR_[A-Z]+|hand (done|cancelled)|ironsight o[nf]+" scratch/adsr_held.txt | tr '\n' ',')
TAP=$(grep -oE "ADSR_[A-Z]+|hand (done|cancelled)|ironsight o[nf]+" scratch/adsr_tap.txt | tr '\n' ',')
echo "  held: $HELD"; echo "  let go: $TAP"
pass=0; fail=0
[ "$HELD" = "ADSR_PRESS,hand done,ironsight on,ADSR_END,ironsight off," ] && pass=$((pass + 1)) || fail=$((fail + 1))
[ "$TAP" = "ADSR_PRESS,hand done,ADSR_END," ] && pass=$((pass + 1)) || fail=$((fail + 1))
echo "flatadsreload_test: $pass passed, $fail failed"
