#!/usr/bin/env bash
# highlights_test.sh [agent] -- the main menu's "Update highlights" panel (vr_updatepanel.cpp; ROUND28.md, "highlights"):
#  - the panel closed, then from the hub (a first map sets the player's colour: in the config before too) each card's
#    scene started, the config written in each, and the game quit inside the last one: the configs are the one written
#    before any scene (a scene's vr_geomod, hint time... never saved);
#  - a new start of the game shows the panel again, and vr_menu_highlights_test: on a flat screen, then in the headset
#    (the mock).
# The quit's own config is read from a lane's game folder (QVR_LANE=1: run.ps1 leaves it as the game wrote it).
# Prints "highlights: N passed, M failed".
AGENT=${1:-questi}
source "$(dirname "$0")/qvrtest.sh"
HERE=$(dirname "$0"); mkdir -p "$HERE/scratch"
export QVR_LANE=1
LANE=$KIT/bases/$AGENT/${QVR_BASE:-qbase}.lane1/quakevr
[ -f "$TREE/quakevr/scenarios/highlight_destruction.txt" ] && cards=3 || cards=2

log=$HERE/scratch/highlights_config.log
bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode \
  -Script "map vrstart;wait15;menu_main;wait5;vr_update_highlights close;wait5;vr_menu_highlights_test config" \
  -Filter '^highlights|^vr_scenario' -Timeout 180 > "$log" 2>&1
expect_verdict "$(cat "$log")" highlights_config "every card's scene runs"
check $(grep -q "^exit=0" "$log" && echo 1 || echo 0) "the game quit inside the last scene"
check $([ -s "$LANE/cfgtest_hl_before.cfg" ] && echo 1 || echo 0) "the config from before any scene written"
n=0
for f in "$LANE"/cfgtest_hl_[0-9].cfg "$LANE/ironwail.cfg"; do
  [ "$f" -nt "$LANE/cfgtest_hl_before.cfg" ] || continue # (an older run's)
  n=$((n + 1))
  changed=$(diff <(tr -d '\r' < "$LANE/cfgtest_hl_before.cfg") <(tr -d '\r' < "$f") | grep '^[<>]')
  check $([ -z "$changed" ] && echo 1 || echo 0) "$(basename "$f") is the config from before the scenes ${changed:+($changed)}"
done
check $([ $n = $((cards + 1)) ] && echo 1 || echo 0) "a config written in each of $cards scenes and by the quit ($n)"

for mode in flat vr; do
  log=$HERE/scratch/highlights_$mode.log
  args=$([ $mode = flat ] && echo "-ExtraArgs -flatscreenmode" || echo "")
  bash $KIT/run.sh $AGENT $args -Script "wait5;vr_menu_highlights_test" -Filter '^highlights|^arena preset' \
    -QuitOn '^highlights: [0-9]+ passed' -Timeout 300 > "$log" 2>&1
  grep -a "^highlights: FAIL" "$log" | sed "s/^/  $mode: /"
  expect_verdict "$(cat "$log")" highlights "$mode: vr_menu_highlights_test"
  check $(grep -qa "PASS shown on the main menu by itself" "$log" && echo 1 || echo 0) "$mode: closed in the run before, shown again"
  check $(grep -qa "$cards of [0-9]* cards" "$log" && echo 1 || echo 0) "$mode: $cards cards (those whose scene is installed)"
  check $(grep -qa "arena preset: .* 0 entries skipped\|arena preset: [0-9]* waves, [0-9]* foes$" "$log" && ! grep -qa "unknown" "$log" && echo 1 || echo 0) "$mode: the melee waves' foes all known ($(grep -a "arena preset: [0-9]* waves" "$log" | tail -1 | tr -d '\r'))"
done
verdict; exit $fail
