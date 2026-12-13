#!/usr/bin/env bash
# highlights_test.sh [agent] -- the main menu's "Update highlights" panel (vr_updatepanel.cpp; ROUND28.md, "highlights"):
#  - the panel closed, then from the hub (a first map sets the player's colour: in the config before too) each card's
#    scene started, the config written in each, and the game quit inside the last one: the configs are the one written
#    before any scene (a scene's vr_geomod, hint time... never saved);
#  - the destruction yard from its card, his settings set apart from the scene's: vr_geomod on before the map loads (never
#    switched on in play); the yard's own START OVER and EXTREME buttons pressed; his settings back after leaving it, and
#    after quitting inside it;
#  - a new start of the game shows the panel again, and vr_menu_highlights_test: on a flat screen, then in the headset
#    (the mock); under the cards the "also" list and FULL PATCH NOTES: its fixed address asked for (printed: a test run
#    never opens a browser), the box with the address without one; with less room the list, then the button left out.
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
# same <config> <config>: what differs (not the window's size: -width's, saved when its resize event comes, at the quit too).
same() { diff <(tr -d '\r' < "$1" | grep -v '^vid_\(width\|height\) ') <(tr -d '\r' < "$2" | grep -v '^vid_\(width\|height\) ') | grep '^[<>]'; }
n=0
for f in "$LANE"/cfgtest_hl_[0-9].cfg "$LANE/ironwail.cfg"; do
  [ "$f" -nt "$LANE/cfgtest_hl_before.cfg" ] || continue # (an older run's)
  n=$((n + 1))
  changed=$(same "$LANE/cfgtest_hl_before.cfg" "$f")
  check $([ -z "$changed" ] && echo 1 || echo 0) "$(basename "$f") is the config from before the scenes ${changed:+($changed)}"
done
check $([ $n = $((cards + 1)) ] && echo 1 || echo 0) "a config written in each of $cards scenes and by the quit ($n)"

# The destruction yard: his settings (none the scene's), then in by the card, START OVER, EXTREME, out; in again, EXTREME, quit.
# The buttons are pressed by flat play's own hand (vr_flatpress.cpp): the player set down before each, looking at it
# (make_vrdestruct_map.py's stand, as compiled: their faces at y 436, z 42; setpos flies, noclip lands), then a step
# forward. vr_waitquiton holds the script aside until the scene stands: a button's command runs after what is queued.
over="setpos -108 466 28 0 270 0;noclip;wait60;vr_test_quiton SCNPLACED;+forward;vr_waitquiton 300;-forward;wait60"
extreme="setpos -156 466 28 0 270 0;noclip;wait60;vr_test_quiton SCNPLACED;+forward;vr_waitquiton 300;-forward;wait60"
log=$HERE/scratch/highlights_yard.log
his="vr_geomod 0;vr_geomod_explosions 0;vr_geomod_doors 0;vr_geomod_protect 0;vr_geomod_insides 0"
show="vr_geomod;vr_geomod_explosions;vr_geomod_doors;vr_geomod_protect;vr_geomod_insides"
in="map vrstart;wait15;menu_main;wait10;vr_menu_highlights_test yard;wait60"
bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode \
  -Script "$his;map vrstart;wait15;writeconfig cfgtest_hl_yard0;$in;echo hl in the yard;$show;$over;echo hl started over;$show;$extreme;echo hl extreme;$show;writeconfig cfgtest_hl_yard1;map vrstart;wait30;echo hl left;$show;writeconfig cfgtest_hl_yard2;$in;$extreme;vr_menu_highlights_test yardquit" \
  -Filter '^highlights|^vr_scenario|^"vr_geomod|^hl ' -Timeout 240 > "$log" 2>&1
section() { tr -d '\r' < "$log" | sed -n "/^hl $1/,/^hl /p" | grep -o '^"vr_geomod[a-z_]*" is "[^"]*"' | sed 's/.* is "\(.*\)"/\1/' | head -5 | tr '\n' ' '; }
check $([ "$(grep -c "highlights_yard: 3 passed, 0 failed" "$log")" = 2 ] && echo 1 || echo 0) "yard: vr_geomod on before the map loads, not in play (both times)"
check $([ "$(section "in the yard")" = "1 1 1 1 1 " ] && echo 1 || echo 0) "yard: the scene's settings in it ($(section "in the yard"))"
check $([ "$(section "started over")" = "1 1 1 1 1 " ] && echo 1 || echo 0) "yard: after START OVER ($(section "started over"))"
check $([ "$(section extreme)" = "2 1 1 0 1 " ] && echo 1 || echo 0) "yard: after EXTREME ($(section extreme))"
check $([ "$(grep -c "^vr_scenario: highlight_destruction: loading" "$log") $(grep -c "^vr_scenario: highlight_destruction_extreme: loading" "$log")" = "3 2" ] && echo 1 || echo 0) "yard: its buttons started the scenes"
check $([ "$(section left)" = "0 0 0 0 0 " ] && echo 1 || echo 0) "yard: his settings back after leaving it ($(section left))"
check $(grep -q "quitting in vrdestruct, scene highlight_destruction_extreme, vr_geomod 2" "$log" && grep -q "^exit=0" "$log" && echo 1 || echo 0) "yard: the game quit inside it, after EXTREME"
check $(grep -q "^vr_geomod_doors \"0\"" <(tr -d '\r"' < "$LANE/cfgtest_hl_yard0.cfg" | sed 's/^\(vr_[a-z_]*\) \(.*\)/\1 "\2"/') && echo 1 || echo 0) "yard: his settings are in the config from before"
for f in cfgtest_hl_yard1.cfg cfgtest_hl_yard2.cfg ironwail.cfg; do
  changed=$(same "$LANE/cfgtest_hl_yard0.cfg" "$LANE/$f")
  check $([ -z "$changed" ] && echo 1 || echo 0) "yard: $f is the config from before it ${changed:+($changed)}"
done

for mode in flat vr; do
  log=$HERE/scratch/highlights_$mode.log
  args=$([ $mode = flat ] && echo "-ExtraArgs -flatscreenmode" || echo "")
  bash $KIT/run.sh $AGENT $args -Script "wait5;vr_menu_highlights_test" -Filter '^highlights|^arena preset|^menu link' \
    -QuitOn '^highlights: [0-9]+ passed' -Timeout 300 > "$log" 2>&1
  grep -a "^highlights: FAIL" "$log" | sed "s/^/  $mode: /"
  expect_verdict "$(cat "$log")" highlights "$mode: vr_menu_highlights_test"
  # Under the cards: the list and the patch notes' button; its page asked for by its fixed address, no browser opened.
  check $(grep -qa "holds the cards, the list and the patch notes' button" "$log" && echo 1 || echo 0) "$mode: the list and the patch notes' button under the cards"
  asked=$(grep -ac "^menu link: opening https://github.com/vittorioromeo/quakevr/blob/next/docs/vr-port/PATCH_NOTES_[0-9.]*\.md " "$log")
  real=$(grep -a "^menu link: opening" "$log" | grep -vc "(dry run")
  check $([ "$asked" = 4 ] && [ "$real" = 0 ] && echo 1 || echo 0) "$mode: FULL PATCH NOTES asks for the patch notes' page ($asked times), never a real browser ($real)"
  check $(grep -qa "PASS less room under it: the list left out first" "$log" && echo 1 || echo 0) "$mode: with less room the list goes first, then the button, then the panel"
  check $(grep -qa "PASS shown on the main menu by itself" "$log" && echo 1 || echo 0) "$mode: closed in the run before, shown again"
  check $(grep -qa "$cards of [0-9]* cards" "$log" && echo 1 || echo 0) "$mode: $cards cards (those whose scene is installed)"
  check $(grep -qa "arena preset: .* 0 entries skipped\|arena preset: [0-9]* waves, [0-9]* foes$" "$log" && ! grep -qa "unknown" "$log" && echo 1 || echo 0) "$mode: the melee waves' foes all known ($(grep -a "arena preset: [0-9]* waves" "$log" | tail -1 | tr -d '\r'))"
done
verdict; exit $fail
