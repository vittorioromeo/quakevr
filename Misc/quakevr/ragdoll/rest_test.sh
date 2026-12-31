#!/bin/bash
# rest_test.sh <agent> [monsters] -- dead monsters come to rest: 12 s after the killing blow, or after the last cut,
# nothing drives a body any more (vr_ragdoll_list's "drive: none"): it lies loose, asleep once still. One it still drives
# never sleeps, and stiffens in the player's hands.
# On vrtesthall, each monster (vr_test_spawn's numbers: 0 grunt, 8 enforcer, 5 knight, 1 ogre; default all four):
#   blows  killed by each kind of blow (vr_ragdoll_act)
#   cuts   his head, an arm, a leg or a shin cut off by the killing blow (vr_test_cut 1 3 6 7 8), or 0.2 .. 2 s after a
#          shot in the body (vr_test_kill 1, then vr_test_cut 11 13 17 18); a leg or an arm by the killing blow, then his
#          head
# One line for each monster and part, a FAIL line for each body still driven (its joints' strengths: legs torso arms head),
# or not there, or not cut; the last line: "rest_test: N passed, M failed". The same each time (SEED, 7).
AGENT=${1:?worktree name}; shift
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
export TB_NODRAW=${TB_NODRAW-1} # (batched frames not drawn: no check here reads the drawing; testbatch.sh)
BLOWS="death_body death_arm death_leg wound death_nail death_shotgun death_ssg death_melee death_rocket death_grenade
    death_fall death_burn death_poison death_head crawl stumble cut_arm cut_forearm"
AFTER="15 36 72 144" # (frames of 1/72 s from the shot to the cut)
tb_body() {
MONS=${*:-0 8 5 1}
name() { case $1 in 0) echo grunt;; 1) echo ogre;; 5) echo knight;; 6) echo hknight;; 8) echo enforcer;; *) echo m$1;; esac; }
PRE="sv_random_seed ${SEED:-7};map vrtesthall;wait30;god;notarget;vr_debug_ragdoll 1;vr_ragdoll_active_seed ${SEED:-7}"
FILTER="REST_CASE|^ragdoll [0-9]+ |missing|headless|^  drive:|: (driven|limp) [0-9.]+ s, strength|rror|CRASH|exit=|TIMEOUT"
passed=0; failed=0
one() { # one <monster> <case> <what happens to him>
    S="$S;vr_knockdown_test 20;wait2;vr_scene_clean all;wait5;setpos -150 -250 24 0 90 0;vr_test_spawn_dist 260;wait5"
    S="$S;vr_test_spawn $1;impulse 241;wait40;echo REST_CASE $2;$3;wait900;vr_ragdoll_list"
    cases=$((cases + 1))
}
play() { # play <what>
    local out p f
    out=$(tb_run_sh -Script "$S;echo REST_CASE end;toggleconsole;quit" -Filter "$FILTER" -QuitOn "REST_CASE end" -Timeout 400 2>&1 | tr -d '\r')
    out=$(awk -v what="$1" -v want="$cases" '
        function done() {
            if (name == "") return
            n++
            if (drive == "none" && t >= 12 && (name !~ /^cut/ || cut)) ok++
            else printf "FAIL %s %s: %s\n", what, name, drive == "" ? "no body" : drive != "none" ? "still driven, " drive " (" str ")" : t < 12 ? "looked at too early" : "nothing cut"
        }
        /^REST_CASE/ { done(); name = $NF == "end" ? "" : $NF; drive = str = ""; cut = t = 0 }
        /^ragdoll [0-9]/ { t = $4 + 0 }
        /missing|headless/ { cut = 1 } # (its line may wrap there)
        /^  drive:/ { drive = $2 }
        / strength legs / { sub(/.*strength /, ""); sub(/ \(base.*/, ""); str = $0 }
        /rror|CRASH|TIMEOUT/ { print "FAIL " what ": " $0; bad++ }
        END { if (n != want) printf "FAIL %s: %d of %d cases played\n", what, n, want
              printf "%s: %d of %d bodies at rest\n", what, ok, want; print "COUNT", ok + 0, want - ok + (bad > 0) }' <<< "$out")
    echo "${out%COUNT*}"
    read -r _ p f <<< "${out##*$'\n'}"
    passed=$((passed + ${p:-0})); failed=$((failed + ${f:-1}))
}
for m in $MONS; do
    S=$PRE; cases=0
    for b in $BLOWS; do one $m $b "vr_ragdoll_act $b"; done
    play "$(name $m) blows"
    S=$PRE; cases=0
    for c in arm:1 leg:3 forearm:6 shin:7 head:8; do one $m cut_${c%:*}_killing "vr_test_cut ${c#*:}"; done
    for c in arm:11 leg:13 shin:17 head:18; do
        for w in $AFTER; do one $m cut_${c%:*}_${w}_frames_on "vr_test_kill 1;wait$w;vr_test_cut ${c#*:}"; done
    done
    one $m cut_leg_then_head "vr_test_cut 3;wait40;vr_test_cut 18" # (on one leg, keeping his balance)
    one $m cut_arm_then_head "vr_test_cut 1;wait140;vr_test_cut 18" # (writhing)
    play "$(name $m) cuts"
done
echo "rest_test: $passed passed, $failed failed"
[ "$failed" = 0 ]
}
source "$(dirname "$0")/../testbatch/testbatch.sh"
tb_main "$AGENT" tb_body "$@"
