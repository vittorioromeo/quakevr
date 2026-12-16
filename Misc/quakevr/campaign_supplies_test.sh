#!/bin/bash
# Fixed-seed E1M1, normal crate damage path after loading. Run only on an isolated kit base.
set -eu
agent=$1
kit=C:/OHWorkspace/qvr-kit
log="C:/OHWorkspace/qvr-agents/$agent/scratch/campaign_supplies.log"
base="developer 1;vr_debug_crates 1;vr_fresh_map_seeds 0;vr_flat_holsters 0;vr_crate_health 1"
script="$base;vr_dynamite_world 1;map e1m1;wait100;god;notarget;vr_crates_goto 13;wait12;impulse 154;wait40"
script="$script;save qvr_supply_test;wait10;load qvr_supply_test;wait60;echo SUPPLY_BEFORE;edicts"
script="$script;+attack;wait15;-attack;wait120;echo SUPPLY_AFTER;edicts;echo SUPPLY_END"
script="$script;vr_dynamite_world 0;map e1m1;wait70;echo SUPPLY_OFF;edicts;toggleconsole;quit"
bash "$kit/run.sh" "$agent" -ExtraArgs "-flatscreenmode" -Script "$script" -Timeout 90 > "$log" 2>&1
grep -q "Loading game from qvr_supply_test.sav" "$log"
grep -q "supplies: stick at 512.0 -144.0" "$log"
grep -q "crate: breaks" "$log"
awk '
/^SUPPLY_BEFORE/ {mode=1}
/^SUPPLY_AFTER/ {mode=2}
/^SUPPLY_END/ {mode=0}
/^SUPPLY_OFF/ {mode=3}
/^classname +vr_dyn(amite|bundle)/ {n[mode]++}
/^contents +vr_dyn(amite|bundle)/ {c[mode]++}
END {
    ok=mode==3 && n[1]>0 && c[1]>0 && n[2]==n[1]+1 && c[2]==c[1]-1 && !n[3] && !c[3]
    print "campaign supplies: loose before " n[1] ", after " n[2] ", disabled " (n[3]+0) " - " (ok?"PASS":"FAIL")
    exit !ok
}' "$log"
