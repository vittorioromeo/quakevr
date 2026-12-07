#!/bin/bash
# flatinterrupt_test.sh <agent> [case...] -- every action pressed during flatscreen play's procedural reload (flatfix
# 2026-12-01, his words item 19: the right mouse button mid-reload "causes both the hand to punch and enter ADS at the same
# time. The punch should not happen, we should just enter ADS and interrupt the reload. Please also review all other edge cases
# regarding actions that can interrupt reloads and ensure everything works intuitively"). Headless, -flatscreenmode, fast
# frames. The shotgun in the main hand (its two-handed stance), fired empty, R: 20 frames into the trip (the first pair in the
# free hand) the action is pressed, then 90 frames on the state is reported (vr_flat_route_probe, vr_flatprocreload_report).
# The matrix (docs/vr-port/archive/ROUND26.md, flatfix): an action of the hands interrupts the reload and then happens (fire, the
# ironsight, punch, shove, kick, swap, the quick grenade, throw/drop, the holster keys, the weapon wheel, the toolgun, the force
# grab, attach); the legs and the world don't (sprint, jump, crouch, use): the reload goes on to full.
# flatinterrupt_check.py checks each case's log against its expected line and prints "flatinterrupt: N passed, M failed".
AGENT=${1:?agent}
shift
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch/flatinterrupt
mkdir -p "$S"
HERE=$(cd "$(dirname "$0")" && pwd -W)
BASE="vr_flat_holsters 0; map vrtesthall; god; notarget; developer 1; vr_flatplay_debug 1; vr_flat_reload_debug 1; vr_flat_proc_reload_debug 1; \
vr_flat_swap_debug 1; vr_flat_grenade_debug 1; vr_flat_attach_debug 1; vr_flat_autoreload 0; vr_flat_proc_reload 1; wait5; setpos 0 300 25 0 90 0; noclip 0; wait5; \
impulse 154; wait20; +attack; wait300; -attack; wait10"
R="vr_mock_key r down; wait2; vr_mock_key r up"
k() { echo "vr_mock_key $1 down; wait${2:-5}; vr_mock_key $1 up"; }
FILTER="^(flat ?(proc ?)?reload|flatprocreload: (cancelled|trips)|flatplay: .*(punch|force grab|holster)|flatsight: ironsight|flatswap|flatgren|flatthrow|flatgrab|flatroute|flatkick|fint)"
# (The hands' own keys held 10 frames, a short tap: the reload's cancel takes 2-4 before the press goes through, holdsBack.)
declare -A ACT
ACT[fire]="+attack; wait5; -attack"
ACT[ads]="+offhandattack; wait30; -offhandattack"
ACT[adstoggle]="vr_flat_aim_mode 1; +offhandattack; wait5; -offhandattack"
ACT[punch]=$(k v)
ACT[kick]=$(k mouse3)
ACT[shove]=$(k mouse5)
ACT[swap]=$(k 3 10)
ACT[grenade]=$(k g 40)
ACT[throw]=$(k b 10)
ACT[holster]="vr_flat_holsters 1; $(k 5 10)"
ACT[wheel]=$(k 1 30)
ACT[toolgun]=$(k F7 3)
ACT[grab]=$(k mouse4 10)
ACT[attach]=$(k j 10)
ACT[sprint]="+speed; +forward; wait60; -forward; -speed"
ACT[jump]="+jump; wait3; -jump"
ACT[crouch]="+flatcrouch; wait30; -flatcrouch"
ACT[use]=$(k e 3)
CASES=${*:-fire ads adstoggle punch kick shove swap grenade throw holster wheel toolgun grab attach sprint jump crouch use}
for tag in $CASES; do
    bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode \
        -Script "$BASE; $R; wait20; echo fint: $tag action; ${ACT[$tag]}; wait90; vr_flat_route_probe; vr_flatprocreload_report; echo fint: $tag end; toggleconsole; quit" \
        -QuitOn "^fint: $tag end" -Timeout 120 -Filter "$FILTER" > "$S/$tag.log" 2>&1
done
python "$HERE/flatinterrupt_check.py" "$S" $CASES
