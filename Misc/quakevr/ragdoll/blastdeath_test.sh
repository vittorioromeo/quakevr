#!/bin/bash
# blastdeath_test.sh <agent> [kills] -- a monster a rocket kills goes limp as it is hit: its ragdoll made in the tick it
# dies, from the pose it was in (not after some frames of its death animation, standing up in the air), told that a blast
# killed it (no dying stagger, no balance on one leg), its torso and head held in no pose as it flies, its arms and legs
# flailing. Real rockets at the floor by a standing monster on vrtesthall. A kill: a monster of vr_test_spawn's numbers
# (0 grunt, 5 knight, 8 enforcer), with an l the blast tears limbs off too; or a class vr_physics_spawn makes (Arcane
# Dimensions' knight, in its campaign); or ad_box, that knight killed by AD's own explosive box, shot with nails. Default:
# a grunt, three knights (either of his deaths), an enforcer, two knights and an enforcer losing limbs, AD's knight, the box.
# One line a kill, a FAIL line for each that isn't so; the last line: "blastdeath_test: N passed, M failed".
AGENT=${1:?worktree name}; shift
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
export TB_NODRAW=${TB_NODRAW-1} # (batched frames not drawn: no check here reads the drawing; testbatch.sh)
tb_body() {
KILLS=${*:-0 5 5 5 8 5l 5l 8l ad_monster_knight ad_box}
passed=0; failed=0
play() { # play <campaign's commands> <kills>
    local pre=$1 S n=0 m dist spawn limbs shot out p f; shift
    # (A rocket launcher in the main hand, aimed at the floor 90 units ahead; no head torn off, no crater.)
    S="sv_random_seed ${SEED:-7};${pre}map vrtesthall;wait60;god;notarget;developer 1;vr_debug_shots 1;vr_debug_ragdoll 1"
    S="$S;vr_stealth_sneak 1;vr_decap 0;vr_decap_chance_scale 0;vr_geomod 0;vr_weapon_grip_mode 1;vr_reload_mode 0"
    S="$S;setpos -150 -250 24 0 90 0;impulse 9;wait5;impulse 160;wait5;give r 50;wait20;vr_mock_hand main 0.05 1.25 -0.35 70 0 0"
    S="$S;vr_mock_hand off -0.3 0.9 -0.1 0 0 0;vr_mock_hand_aim main -150 -160 0;wait20"
    for m in "$@"; do
        n=$((n + 1))
        limbs="vr_limbs 0"
        [[ "$m" == [0-9]*l ]] && limbs="vr_limbs 1;vr_limbs_blast_chance 3"
        dist=175
        [ "${m%l}" = 0 ] && dist=215 # (nearer, a grunt bursts)
        spawn="vr_test_spawn_dist $dist;vr_test_spawn ${m%l};impulse 241"
        [[ "$m" == ad_* ]] && spawn="vr_test_spawn_facing 1;vr_physics_spawn $m $dist"
        [ "$m" = ad_box ] && spawn="vr_test_spawn_facing 1;vr_physics_spawn ad_monster_knight 270;wait5;vr_physics_spawn misc_explobox 120"
        S="$S;vr_scene_clean all;wait5;setpos -150 -250 24 0 90 0;$limbs;$spawn;wait60"
        [ "${m%l}" = 8 ] && S="$S;vr_test_hurt 20;wait30"
        shot="+attack;wait6;-attack;wait12"
        [ "$m" = ad_box ] && shot="vr_physics_fire 1;wait10;vr_physics_fire 1;wait30"
        S="$S;echo BLAST_CASE $n $m;$shot;vr_ragdoll_list;wait150"
    done
    out=$(tb_run_sh -Script "$S;echo BLAST_CASE end;toggleconsole;quit" -QuitOn "BLAST_CASE end" -Timeout 200 \
        -Filter "^BLAST_CASE|by missile .*health -|limp at frame|cut off:|procedural death|airborne dying|strength legs|rror|CRASH|exit=|TIMEOUT" 2>&1 | tr -d '\r')
    out=$(awk -v want="$n" '
        function done() {
            if (name == "") return
            why = !killed ? "not killed by the rocket" : made == "" ? "no ragdoll" : made > 0 ? "made " made "% into its death" \
                : limbs && !cut ? "no limb torn off" : !blast ? "not told of the blast" \
                : torso + head > 0 ? "held in a pose (torso " torso ", head " head ")" : !flails ? "no flailing" : ""
            if (why == "") ok++
            printf "%s %s: %s\n", why == "" ? "PASS" : "FAIL", name, why == "" ? "limp as it was hit, flailing" : why
        }
        /^BLAST_CASE/ { done(); name = $NF == "end" ? "" : "kill " $2 " (" $3 ")"; limbs = $3 ~ /^[0-9]+l$/
                        killed = $3 == "ad_box" # (its damage prints no line)
                        flails = torso = head = cut = blast = 0; made = "" }
        /by missile .*health -/ && /monster_/ { killed = 1 }
        /limp at frame/ && made == "" { made = $0; sub(/.*\(/, "", made); sub(/%.*/, "", made); made += 0 }
        / cut off:/ { cut = 1 }
        /procedural death, a blast blow/ && !/stagger/ { blast = 1 }
        /airborne dying/ { flails = 1 }
        /strength legs/ { torso = $0; sub(/.*torso /, "", torso); head = $0; sub(/.*head /, "", head); torso += 0; head += 0 }
        /rror|CRASH|TIMEOUT/ { print "FAIL " $0; bad++ }
        END { print "COUNT", ok + 0, want - ok + (bad > 0) }' <<< "$out")
    echo "${out%COUNT*}"
    read -r _ p f <<< "${out##*$'\n'}"
    passed=$((passed + ${p:-0})); failed=$((failed + ${f:-1}))
}
OWN=""; AD=""
for k in $KILLS; do
    [[ "$k" == ad_* ]] && AD="$AD $k" || OWN="$OWN $k"
done
[ -n "$OWN" ] && play "" $OWN
[ -n "$AD" ] && play "vr_campaign_native ad;wait30;" $AD
echo "blastdeath_test: $passed passed, $failed failed"
[ "$failed" = 0 ]
}
source "$(dirname "$0")/../testbatch/testbatch.sh"
tb_main "$AGENT" tb_body "$@"
