#!/bin/bash
# Keep firing as the decal ring wraps and moving shadow casters are collected, drawn and drawn again.
# The grass reference and shadow atlas readbacks check that scratch reuse preserved the rendered data.
AGENT=$1
source "$(dirname "$0")/qvrtest.sh"
S="vr_decal_max 4;map e1m1;wait80;god;notarget;vr_weapon_grip_mode 1;vr_reload_mode 0;impulse 9;wait4;impulse 154;wait105"
S="$S;vr_grass_bend_verify 45;+forward;+attack;vr_mock_button main trigger 1;wait16;vr_shadow_layered_check 2"
S="$S;wait25;vr_shadow_layered_check 2 cache;wait25;vr_shadow_layered_check 2 casters;wait60;-forward;+moveright;wait70"
S="$S;-moveright;-attack;vr_mock_button main trigger 0;vr_decal_count;wait10;echo RENDER_SCRATCH_DONE"
log=$(bash "$KIT/run.sh" "$AGENT" -Script "$S;toggleconsole;quit" \
    -Filter "vr_grass_bend_verify|vr_shadow_layered_check|atlas [0-9]+x|decals:|RENDER_SCRATCH_DONE" \
    -QuitOn "RENDER_SCRATCH_DONE" -Timeout 240 2>&1 | tr -d '\r')
echo "$log"
check "$(grep -aq '^vr_grass_bend_verify: 45 frames, .* 0 differ .*: PASS' <<<"$log" && echo 1)" "banded grass matches the reference"
check "$(grep -aq '^4 decals: .*4 chips,' <<<"$log" && echo 1)" "shots fill the four-slot decal ring"
check "$(grep -aEq '^vr_shadow_layered_check .* [1-9][0-9]* map lights' <<<"$log" && echo 1)" "map lights have casters"
check "$([ "$(grep -aEc 'atlas [0-9]+x[0-9]+: 0 texels differ' <<<"$log")" = 6 ] && echo 1)" "both shadow atlases agree in all three modes"
verdict
exit $fail
