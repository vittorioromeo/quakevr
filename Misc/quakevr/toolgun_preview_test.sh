#!/bin/bash
# E1M1 grass under two real toolgun previews. The second shot aims at the
# first torch. Compare each preview with the preceding world and its placement.
AGENT=$1
source "$(dirname "$0")/qvrtest.sh"
script='vr_grass 1;map e1m1;wait70;god;notarget;impulse 169;wait30;vr_toolgun_tool 0'
script="$script;setpos 228 1003 -199 27 0 0;wait20;vr_grass_burn_clear;wait20;vr_grass_info"
place='wait30;vr_toolgun_status;vr_grass_info;+attack;wait4;-attack;wait30;vr_grass_info'
script="$script;setpos 228 1003 -199 40 0 0;vr_toolgun_select Wall Torch;$place"
script="$script;setpos 228 1003 -199 24 0 0;vr_toolgun_select Large Flame;$place"
log=$(bash "$KIT/run.sh" "$AGENT" -ExtraArgs -flatscreenmode -Script "$script;echo preview_done" \
    -QuitOn preview_done -Filter '^toolgun: ghost drawn|^vr_grass_info: burn map|preview_done' 2>&1 | tr -d '\r')
check $(grep -q '^toolgun: ghost drawn progs/flame\.mdl' <<<"$log" &&
        grep -q '^toolgun: ghost drawn progs/flame2\.mdl' <<<"$log" && echo 1 || echo 0) "both preview models drawn"
cells=$(sed -nE 's/^vr_grass_info: burn map .* ([0-9]+) cells burnt .*/\1/p' <<<"$log" | paste -sd ' ' -)
check $(awk 'NF == 5 && $1 == $2 && $3 > $2 && $3 == $4 && $5 > $4 {ok=1} END {exit !ok}' <<<"$cells" &&
        echo 1 || echo 0) "only placed fires burn grass ($cells)"
verdict
exit $fail
