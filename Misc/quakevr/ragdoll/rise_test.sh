#!/bin/bash
# rise_test.sh <agent> [monsters] -- how cleanly knocked-down monsters get up (ogreup; KNOCKDOWNS.md, "A clean rise"), on
# vrfiringrange. Each is shoved over with both hands facing the player, away, and each side to him (so it falls on its
# back, front and sides), lies its usual time and gets up on its own; the engine's "risecheck" line (vr_knockdown_debug 1)
# measures the rise. PASS a case: every rise begun ends standing, none lost; no flip (its pelvis upside down); its pelvis
# at most 4 units over its standing height; both feet off the floor under 0.1 s with its pelvis up; its middle rising at
# most 60 units/s (rise_verdict.py LIMITS).
#   monsters  classname:distance:left[:right hand's weapon:left hand's]; default: the ogres of each weapon sort
#             ALL=1: the grunt, knight, enforcer and hell knight too (LIMITED: the cases with limits)
#   SEEDS     "1 2 3"
#   PRE       console commands before each case ("tune vr_raggoals_roll 2.5")
AGENT=${1:?worktree name}; shift
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
export TB_NODRAW=${TB_NODRAW-1} # (nothing here reads the drawing)
export LIMITED=${LIMITED:-'ogre|grunt|army|knight|enforcer'}
tb_body() {
TREE=C:/OHWorkspace/qvr-agents/$AGENT
# (a saw and a launcher, a drill and a shotgun, a two-handed gun, two axes, bare hands; the plain ogre)
OGRES="monster_vr_ogre:70:0:14:8 monster_vr_ogre:70:0:107:6 monster_vr_ogre:70:0:5:0 monster_vr_ogre:70:0:2:2 monster_vr_ogre:70:0:-1:0 monster_ogre:70"
OTHERS="monster_army:70 monster_vr_grunt:70:0:5:0 monster_knight:70 monster_enforcer:70 monster_vr_enforcer:70:0:5:0 monster_hell_knight:70"
MONS=${*:-$OGRES${ALL:+ $OTHERS}}
OUT="$TREE/scratch/rise_test_out${QVR_LANE:+.lane$QVR_LANE}.txt"
mkdir -p "$TREE/scratch"
: > "$OUT"
for m in $MONS; do
    for seed in ${SEEDS:-1 2 3}; do
        S="sv_random_seed $seed;map vrfiringrange;wait30;god;notarget;developer 1;vr_knockdown_debug 1;vr_knockdown_surprise 0;vr_knockdown_chance 100${PRE:+;$PRE}"
        for f in 1 2 4 5; do # (vr_test_spawn_facing: him, away, its left side to him, its right)
            S="$S;setpos 316 -556 56 0 180 0;vr_test_spawn_facing $f;vr_physics_spawn ${m//:/ };wait40;vr_knockdown_test 22;wait700;vr_knockdown_test 20;wait5"
        done
        echo "== $m seed $seed" >> "$OUT"
        tb_run_sh -Script "$S;vr_test_spawn_facing 0;toggleconsole;quit" -Filter "risecheck|rises through|lost its|rror|CRASH" -Timeout 300 2>&1 \
            | tr -d '\r' >> "$OUT"
    done
done
python "$TREE/Misc/quakevr/ragdoll/rise_verdict.py" "$OUT"
}
source "$(dirname "$0")/../testbatch/testbatch.sh"
tb_main "$AGENT" tb_body "$@"
