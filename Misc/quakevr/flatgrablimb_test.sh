#!/bin/bash
# flatgrablimb_test.sh <agent> [extra console commands] -- flat play's Grab (H) takes a dead grunt's ragdoll by the
# limb the crosshair is on: an arm, a leg, the head and the chest, standing and crouched, standing just past his body box
# from it (vr_ragdoll_aim <part> <units> turns the view at the part's middle; the shipped defaults, his reach 0.65 m).
# grabfix (his words 2026-11-29: "I am having trouble grabbing enemy ragdolls from their limbs, even if I crouch near them").
# Prints "flatgrablimb: N passed, M failed".
AGENT=${1:?agent}
EXTRA=${2:-}
QT_NAME=flatgrablimb
source "$(dirname "$0")/qvrtest.sh"
S=$TREE/scratch/flatgrablimb
mkdir -p "$S"
FILTER='^(flatgrablimb:|flat ?grab:|ragdoll aim:|ragdoll: [0-9]+ part [0-9]+ \(|  [ 0-9][0-9] [a-z_]+ )'
HD="vr_mock_key h down"; HU="vr_mock_key h up"
# (Each case: stand `STAND` units level from the part, aim at its middle, press H, then H again lets go; Toggle mode.)
STAND=26
grabcase() { # <tag> <part> <crouch 0|1>
    local c=""; local u=""
    if [ "$3" = "1" ]; then c="+flatcrouch; wait30;"; u="-flatcrouch; wait30;"; fi
    echo "echo flatgrablimb: case $1; $c vr_ragdoll_aim $2 $STAND; wait2; vr_ragdoll_aim $2; wait2; $HD; wait3; $HU; wait20; echo flatgrablimb: end $1; $HD; wait3; $HU; wait30; $u"
}
CASES="$(grabcase arm_stand upperarm_r 0) $(grabcase leg_stand shin_l 0) $(grabcase head_stand head 0) $(grabcase chest_stand chest 0) \
$(grabcase arm_crouch forearm_r 1) $(grabcase leg_crouch thigh_l 1) $(grabcase head_crouch head 1) $(grabcase chest_crouch chest 1)"
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -loopbackonly" -Timeout 240 \
    -Script "sv_random_seed 7; vr_ragdoll_active_seed 7; map vrtesthall; god; notarget; developer 1; vr_debug_ragdoll 1; vr_flat_grab_hold 0; $EXTRA; wait15; \
setpos 0 -200 25 0 90 0; noclip 0; wait5; vr_physics_spawn monster_army 56; wait20; vr_test_kill 1; wait150; vr_ragdoll_list 1; $CASES \
echo flatgrablimb: all done; toggleconsole; quit" \
    -QuitOn "^flatgrablimb: all done" -Filter "$FILTER" > "$S/run.log" 2>&1
L=$S/run.log
check $(grep -aq 'flatgrablimb: all done' "$L" && echo 1 || echo 0) "run completed"
seg() { awk -v a="flatgrablimb: case $1" -v b="flatgrablimb: end $1" 'index($0,a){f=1} index($0,b){exit} f' "$L"; }
for t in arm_stand:upperarm_r leg_stand:shin_l head_stand:head chest_stand:chest arm_crouch:forearm_r leg_crouch:thigh_l head_crouch:head chest_crouch:chest; do
    tag=${t%%:*}; part=${t#*:}
    took=$(seg $tag | grep -ao 'reach-grabbed by hand [01]' | head -1)
    name=$(seg $tag | sed -n 's/.*ragdoll: [0-9]* part [0-9]* (\([a-z_]*\)) reach-grabbed.*/\1/p' | head -1)
    aimed=$(seg $tag | sed -n 's/.*ragdoll aim: [0-9]* part [0-9]* \([a-z_]*\) (.*/\1/p' | tail -1)
    first=$(seg $tag | sed -n 's/.*ragdoll aim: .*(first on the crosshair \([a-z_]*\)).*/\1/p' | tail -1)
    # (What the crosshair meets first is what it takes: another part may lie over the middle of the one aimed at; either
    # passes, his eye at the press a little off the eye aimed from, an edge between two parts.)
    check $([ -n "$took" ] && { [ "$name" = "$first" ] || [ "$name" = "$aimed" ]; } && echo 1 || echo 0) "$tag: H takes the limb on the crosshair (aimed at the middle of ${aimed:-none}, first on the crosshair ${first:-none}, took ${name:-nothing})"
    if [ -n "$took" ] && [ "$name" = "$aimed" ]; then exact=$((exact + 1)); fi
done
# (At least half: the ragdoll lands a little differently each run and parts lie over others; 1 of 8 before grabfix.)
check $([ "${exact:-0}" -ge 4 ] && echo 1 || echo 0) "the part aimed at itself taken in at least 4 of the 8 cases (${exact:-0})"
verdict
exit $fail
