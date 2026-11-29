# dualreload_test.sh <agent> [all|matrix|cuts|<case>] -- flat-screen play's dual reload (dualreload, 2026-11-28; QC
# vr_flatdualreload.qc, vr_flatreload.cpp's holster trips): R with a gun in each hand puts one in a free holster, the free hand
# reloads the other by the procedural reload, they trade places, the second is reloaded, each gun ends in the hand it started
# in. matrix: pairs (shotguns, nailguns, nail pistols, a shotgun and a nailgun; one gun full) standing, running, crouched;
# cuts: every interruption (a shot in the put trip and in the first reload, the test cut at each later step, a hand swap, a
# pick-up into the free hand, the holster menu, a menu, a level change, death, a save and load), no free holster, the
# setting off. Each run ends on its own line (-QuitOn); dualreload_check.py reads the logs and prints
# "dualreload: N passed, M failed".
AGENT=${1:?agent}
MODE=${2:-all}
source "$(dirname "$0")/qvrtest.sh"
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch/dualreload
mkdir -p "$S"
HERE=$(cd "$(dirname "$0")" && pwd -W)
FILTER="^(flat ?(dual |proc )?reload|flat holsters|flatholster pickup|holster give|fdrl_test)"
run() { local tag=$1 quit=$2 script=$3
        case "$MODE" in all|matrix|cuts|"$tag") ;; *) return ;; esac
        bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode -Script "$script; wait900; echo fdrl_test: $tag timed out; toggleconsole; quit" \
            -QuitOn "$quit|^fdrl_test: $tag timed out" -Timeout 180 -Filter "$FILTER" > "$S/$tag.log" 2>&1; }
# Holsters on, every holster emptied (impulse 148), the guns given loaded (150 + id main, 170 + id off) and fired empty.
BASE="map vrtesthall; god; notarget; developer 1; vr_flat_reload_debug 1; vr_flat_autoreload 0; vr_flat_proc_reload 1; vr_flat_holsters 1; vr_flat_dual_reload 1; wait5; setpos 0 300 25 0 90 0; wait5; impulse 148; wait2"
R="vr_mock_key r down; wait2; vr_mock_key r up"
FIRE2="+attack; +offhandattack; wait300; -attack; -offhandattack; wait20"
SG2="impulse 174; wait5; impulse 154; wait5; give s 100; wait10; $FIRE2"
NG2="impulse 176; wait5; impulse 156; wait5; give n 100; wait10; +attack; +offhandattack; wait40; -attack; -offhandattack; wait20"
# The nail pistol (id 29: impulse 149 alone gives it, to the main hand): given, swapped to the off hand, given again.
NP2="vr_test_give_wid 29; impulse 149; wait5; impulse 48; wait60; impulse 149; give n 100; wait10; +attack; +offhandattack; wait40; -attack; -offhandattack; wait20"
SGNG="impulse 176; wait5; impulse 154; wait5; give s 100; give n 100; wait10; $FIRE2"
SGFULL="impulse 174; wait5; impulse 154; wait5; give s 100; wait10; +attack; wait300; -attack; wait20" # the off hand's shotgun full
OFFONLY="impulse 174; wait5; impulse 154; wait5; give s 100; wait10; +offhandattack; wait300; -offhandattack; wait20" # the main one full
END="^flat dual reload: (end|dropped)"
RUNM="+forward; +right"
CROUCH="+flatcrouch; +moveleft; +right"

case "$MODE" in cuts) ;; *)
for P in sg ng np sgng; do
    case $P in sg) G="$SG2" ;; ng) G="$NG2" ;; np) G="$NP2" ;; sgng) G="$SGNG" ;; esac
    run "m_${P}_stand" "$END" "$BASE; $G; $R"
    run "m_${P}_run" "$END" "$BASE; $G; $RUNM; $R"
    run "m_${P}_crouch" "$END" "$BASE; $G; $CROUCH; $R"
done
run m_mainonly "$END" "$BASE; $SGFULL; $R"
run m_offonly "$END" "$BASE; $OFFONLY; $R"
;; esac

case "$MODE" in matrix) ;; *)
# A shot in the put trip (the gun on its way doesn't fire; the press ends it, nothing to draw back).
run c_fireput "$END" "$BASE; $SG2; $R; wait3; +attack; wait2; -attack"
# A dry click while the first pair is carried: the reload cancelled, the holstered gun drawn back.
run c_fireload "$END" "$BASE; $SG2; $R; wait40; +attack; wait2; -attack"
# The test's cut at each later step (3 pause, 4 swap, 5 second reload, 6 pause, 7 the last draw).
for N in 3 4 5 6 7; do
    run "c_cut$N" "$END" "$BASE; $SG2; vr_flat_dual_reload_test_cut $N; $R"
done
# (wait165: the pause after the first reload, frames 157-179 of its fixed-step run, the off hand empty: while a hand holds a
# round the swap, the holster menu and a pick-up leave it alone, "the hand carries something".)
# The hands swapped: the first gun now in the off hand, the other stays holstered.
run c_swap "$END" "$BASE; $SG2; $R; wait165; impulse 48"
# A super shotgun walked onto: into the free hand; the holstered gun stays there (a 2 s pause: the walk takes its time).
run c_pickup "$END" "$BASE; vr_flat_dual_reload_pause 2; $SG2; $R; wait165; impulse 80"
# The holster menu draws the holstered gun back into the free hand (holster 2, the left hip, with the left hand: 66).
run c_holstermenu "$END" "$BASE; $SG2; $R; wait165; impulse 66"
# The holster menu in the first reload while the hand holds a pair: refused ("carries something"), on to the end.
run c_holstermenu_busy "$END" "$BASE; $SG2; $R; wait40; impulse 66"
# The holster menu drops the holstered gun (67) in the first reload: the player's own drop, the plan ends.
run c_holsterdrop "$END" "$BASE; $SG2; $R; wait40; impulse 67"
# The main menu opened and closed in the first reload: paused, then on to the end.
run c_menu "$END" "$BASE; $SG2; $R; wait40; togglemenu; wait30; togglemenu"
# A level change in the first reload: the holstered gun back in its hand before the parms.
run c_level "$END" "$BASE; $SG2; $R; wait40; changelevel vrtesthall"
# Death in the first reload: dropped.
run c_death "$END" "$BASE; $SG2; $R; wait40; god; kill"
# Saved and loaded in the first reload: it goes on (or its failsafe ends it), every gun in a hand or a holster.
run c_save "$END" "$BASE; $SG2; $R; wait40; save fdrl_test; wait5; load fdrl_test"
# No free holster (all six filled with shotguns): refused, nothing moves.
run c_nofree "^flat dual reload: refused" "$BASE; impulse 90; wait3; impulse 91; wait3; impulse 92; wait3; impulse 93; wait3; impulse 94; wait3; impulse 95; wait3; wait2; $SG2; $R"
# The setting off: both guns' timed trips as before.
run c_off "^flat reload: main hand done" "$BASE; vr_flat_dual_reload 0; $SG2; $R"
;; esac

python "$HERE/dualreload_check.py" "$S" "$MODE"
exit $?
