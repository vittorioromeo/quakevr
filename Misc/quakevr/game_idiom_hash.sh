#!/bin/bash
# game_idiom_hash.sh <agent> <label> -- the state hashes of 5 seeded scenes (fixed frames) to the agent's
# scratch/idiom_hash_<label>.txt: the proof that a game_idiom.py batch changed nothing (GAME_CPP_IDIOMS.md step 2;
# diff it against a run on the base). Each scene ends on its vr_bench_statehash line (-QuitOn) after a counted number of
# frames of fight. (ad_sepulcher is not repeatable with the same seed, 2026-11-30: not used.)
KIT=C:/OHWorkspace/qvr-kit
AGENT=$1
OUT=C:/OHWorkspace/qvr-agents/$AGENT/scratch/idiom_hash_$2.txt
: > "$OUT"
H="vr_bench_statehash: [0-9]+ edicts"
P="vr_tips 0;sv_autosave 0;developer 0;skill 2;vr_bench_seed 7"
scene() {
	local name=$1 script=$2
	local line
	line=$(timeout 600 bash $KIT/run.sh $AGENT -Script "$P;$script;vr_bench_statehash;toggleconsole;quit" -Filter "$H|rror|FAIL" -QuitOn "$H" -Timeout 400 2>&1 | grep -E "$H|rror" | head -3 | tr '\n' ' ')
	echo "$name: $line" >> "$OUT"
}
scene e1m1_run "map e1m1;wait120;notarget 0;+forward;wait300;-forward;wait300"
scene hip1m1_fight "map hip1m1;wait120;notarget 0;wait432"
scene beasts_bare "vr_scenario_hint_time 0;vr_scenario bench_beasts_bare;wait240;god 1;notarget 0;wait600"
scene armed_mix16 "vr_scenario_hint_time 0;vr_scenario bench_armed_mix16;wait240;god 1;notarget 0;wait600"
# AD's monsters (40 of 20 kinds on vrtesthall; repeatable with the seed, unlike ad_sepulcher; qcidiom5)
scene crowd_ad "vr_scenario_hint_time 0;vr_scenario bench_crowd_ad;wait240;god 1;notarget 0;wait600"
cat "$OUT"
