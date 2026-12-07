#!/bin/bash
# ledgebreak_test.sh <agent> [cases] -- hands knocked off a ledge (archive/ROUND26.md "ledgebreak"; vr_ragdoll_active_ledge_hit):
# a monster at vrtesthall's platform west lip goes over it and hangs, then vr_ledgebreak_test's sequence hits it
# (Quake/vr/vr_box3d_ledgebreak.cpp; the hits as the game's reach a ragdoll: box3d::push as VR_ShotPush's pellet and nail
# and the melee's ragdoll push, the player's feet moved onto the hand, box3d::blast):
#   a  hanging by both hands: a pellet in its body (both hold), a pellet on its left hand (the right holds; the left grabs
#      no lip again within its cooldown), the player's feet on its right hand (none hold, it falls)
#   b  both hands: an axe's blow on its right hand (the left holds), a nail on its left (none hold, it falls)
#   c  both hands: a blast beside its hands (none hold, it falls)
#   d  one hand at least (a dying body seldom gets both onto the lip): a pellet in its body (that hand holds), a pellet
#      on it (it lets go, it falls)
# A case is <kind>_<monster>_<sequence>: kind `living` (knocked over the lip by a gentle push, as climb_test.sh's,
# vr_ragdoll_active_pullup 0.01: it hangs), `pull` (the same, pullup 1: it reaches up again with a free hand, so only the
# cooldown keeps a knocked-off hand off the lip) or `dying` (vr_ragdoll_act ledge: shot dead on the lip); monster by
# vr_test_spawn's numbers (0 grunt, 1 ogre, 5 knight, 8 enforcer: the grunt hangs by one hand there, so the two-hand
# sequences use the enforcer and the ogre). Its hang lengthened (tune vr_ragdoll_active_env_hang 30) so the hits land
# while it hangs. Each run ends on the test's verdict line (-QuitOn); then the totals.
AGENT=${1:?worktree name}; shift
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
CASES=${*:-living_8_a living_8_b living_8_c living_1_a pull_8_a dying_1_d dying_5_d}
SEED=${SEED:-7}
FILTER="vr_ledgebreak_test|ragenv: [0-9]+ (left|right) hand (knocked|on the ledge|lets go)|ragact: |rror|CRASH|exit="
pass=0
fail=0
for c in $CASES; do
    IFS=_ read -r kind mon seq <<< "$c"
    case $kind in
    living) act="vr_knockdown_push 0.15;vr_knockdown_test 0"; pull=0.01; dist=140 ;;
    pull) act="vr_knockdown_push 0.15;vr_knockdown_test 0"; pull=1; dist=140 ;;
    dying) act="vr_ragdoll_act ledge"; pull=1; dist=100 ;;
    *) echo "$c: FAIL unknown kind"; fail=$((fail + 1)); continue ;;
    esac
    out=$(bash "$KIT/run.sh" "$AGENT" -Script "sv_random_seed $SEED;map vrtesthall;wait30;god;notarget;developer 1;vr_debug_ragdoll 1;tune vr_ragdoll_active_env_hang 30;vr_ragdoll_active_pullup $pull;setpos 430 430 216 0 180 0;vr_mock_turn_to 180;wait150;vr_test_spawn_dist $dist;vr_test_spawn $mon;impulse 241;wait40;vr_ledgebreak_test $seq;$act;wait3000;toggleconsole;quit" -Filter "$FILTER" -QuitOn "vr_ledgebreak_test: [0-9]+ passed" -Timeout 300 2>&1 | tr -d '\r')
    echo "$out" | grep -E "vr_ledgebreak_test: (PASS|FAIL|\(|[0-9]+ hangs)|knocked|stepped|rror|CRASH" | sed "s/^/$c: /"
    p=$(echo "$out" | grep -oE "vr_ledgebreak_test: [0-9]+ passed, [0-9]+ failed" | tail -1)
    if [ -z "$p" ]; then
        fail=$((fail + 1))
        echo "$c: FAIL no verdict line"
    else
        pass=$((pass + $(echo "$p" | awk '{print $2}')))
        fail=$((fail + $(echo "$p" | awk '{print $4}')))
    fi
done
echo "ledgebreak_test: $pass passed, $fail failed"
