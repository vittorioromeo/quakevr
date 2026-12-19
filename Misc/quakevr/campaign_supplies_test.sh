#!/bin/bash
# campaign_supplies_test.sh <agent> -- dynamite in the campaigns (vr_dynamite_world, vr_dynamite_chance; vr_crates.cpp's
# supplies). Fixed seeds, flat play; run only on an isolated kit base. One game:
#   1. E1M1: no stick by the player's start (his 2026-12-18: the one on the ramp gone); a crate with a stick, saved and
#      loaded, broken by a shot: its stick comes out; a barrel with one broken: the same (dyn8: one crate or barrel in
#      eight holds some; crate 9 and barrel 3 in this layout: `supplies: barrel 3 holds a stick`);
#   2. vr_dynamite_world 0: none;
#   3. vr_dynamite_chance 0, 1 and 4 on E1M1, E1M2 and E1M3: none, the usual, more.
# Verdict: `campaign_supplies: N passed, M failed`.
AGENT=${1:-phases}
source "$(dirname "$0")/qvrtest.sh"
log="C:/OHWorkspace/qvr-agents/$AGENT/scratch/campaign_supplies.log"
S="developer 1;vr_debug_crates 1;vr_fresh_map_seeds 0;vr_flat_holsters 0;vr_crate_health 1;vr_dynamite_world 1;vr_dynamite_chance 1"
S="$S;echo SUPPLY_E1M1;map e1m1;wait100;god;notarget;vr_crates_goto 9;wait12;impulse 154;wait40"
S="$S;save qvr_supply_test;wait10;load qvr_supply_test;wait60;echo SUPPLY_BEFORE;edicts"
S="$S;+attack;wait15;-attack;wait120;echo SUPPLY_AFTER;edicts"
S="$S;map e1m1;wait100;god;notarget;vr_crates_goto 3;wait12;impulse 154;wait40;echo SUPPLY_BARREL;edicts"
S="$S;+attack;wait15;-attack;wait120;echo SUPPLY_BROKEN;edicts"
S="$S;vr_dynamite_world 0;map e1m1;wait70;echo SUPPLY_OFF;edicts;echo SUPPLY_MAPS;vr_dynamite_world 1"
for c in 0 1 4; do
  S="$S;vr_dynamite_chance $c;echo SUPPLY_X$c;map e1m1;wait60;map e1m2;wait60;map e1m3;wait60"
done
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode" -Script "$S;echo SUPPLY_END;toggleconsole;quit" -QuitOn "^SUPPLY_END" -Timeout 240 > "$log" 2>&1
check $(grep -q "Loading game from qvr_supply_test.sav" "$log" && grep -q "crate: breaks" "$log" && echo 1 || echo 0) "E1M1 saved and loaded, the crate broken"
# The start: 480 -352 88, facing north up the ramp.
near=$(awk '/^SUPPLY_/ {m=$1} m=="SUPPLY_E1M1" && /^supplies: (stick|bundle) at/ {x=$4-480; y=$5+352; if (x*x+y*y < 700*700) n++} END {print n+0}' "$log")
check $([ "$near" = "0" ] && echo 1 || echo 0) "E1M1: no dynamite within 700 units of the start ($near)"
eval "$(awk '
/^SUPPLY_/ {m=$1}
/^classname +vr_dyn(amite|bundle)/ {n[m]++}
/^contents +vr_dyn(amite|bundle)/ {c[m]++}
/^campaign supplies: / {t[m]+=$3+$5}
END {
  printf "lb=%d la=%d cb=%d ca=%d lo=%d co=%d ", n["SUPPLY_BEFORE"], n["SUPPLY_AFTER"], c["SUPPLY_BEFORE"], c["SUPPLY_AFTER"], n["SUPPLY_OFF"], c["SUPPLY_OFF"]
  printf "bb=%d ba=%d hb=%d ha=%d ", n["SUPPLY_BARREL"], n["SUPPLY_BROKEN"], c["SUPPLY_BARREL"], c["SUPPLY_BROKEN"]
  printf "x0=%d x1=%d x4=%d\n", t["SUPPLY_X0"], t["SUPPLY_X1"], t["SUPPLY_X4"]
}' "$log")"
check $([ $cb -gt 0 ] && [ $la = $((lb + 1)) ] && [ $ca = $((cb - 1)) ] && echo 1 || echo 0) "the broken crate's stick comes out (loose $lb -> $la, in crates $cb -> $ca)"
check $(grep -q "^supplies: barrel 3 holds a stick" "$log" && [ $hb -gt 0 ] && [ $ba = $((bb + 1)) ] && [ $ha = $((hb - 1)) ] && echo 1 || echo 0) "the broken barrel's stick comes out (loose $bb -> $ba, inside $hb -> $ha)"
check $([ $lo = 0 ] && [ $co = 0 ] && echo 1 || echo 0) "Dynamite in Campaigns off: none ($lo loose, $co in crates)"
check $([ $x0 = 0 ] && echo 1 || echo 0) "Dynamite Amount 0: none on three maps ($x0)"
check $([ $x1 -gt 0 ] && echo 1 || echo 0) "Dynamite Amount 1: some on three maps ($x1)"
check $([ $x4 -gt $((x1 * 2)) ] && echo 1 || echo 0) "Dynamite Amount 4: over twice as many ($x4)"
verdict
exit $fail
