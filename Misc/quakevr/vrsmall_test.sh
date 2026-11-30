#!/bin/bash
# vrsmall_test.sh <agent> (vrsmall): the small VR tweaks' checks, each ending on a verdict line; the summary prints them.
#   keyboard  the floating keyboard's default size is 0.4 (half of 0.8): its cvar's default in vr_cvars.inc
#   button    the nail pistol's ammo button (weapons.txt slot 36): same x and y (3.6 1.15), its z raised from 2.3 to 2.9
#   swish     a VR headbutt (vr_debug_headvel forces the lunge, Debug > Headbutt Lunge) plays knight/sword1.wav, once
#   toolgun   vr_toolgun_tworope_test's "the screen asks to close the menu" check (the panel open, a two-point tile)
AGENT=${1:?agent}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
ROOT=C:/OHWorkspace/qvr-agents/$AGENT
pass=0; fail=0
ok() { if [ "$1" = 1 ]; then pass=$((pass + 1)); echo "vrsmall: PASS $2"; else fail=$((fail + 1)); echo "vrsmall: FAIL $2"; fi; }

grep -q 'QVR_CVAR(vr_keyboard_size, "0.4"' "$ROOT/Quake/vr/vr_cvars.inc" && ok 1 "keyboard default 0.4" || ok 0 "keyboard default 0.4"

grep -q 'wpnbtn_av "3.6 1.15 2.9"' "$ROOT/quakevr/data/weapons.txt" && ok 1 "nail pistol button 3.6 1.15 2.9" || ok 0 "nail pistol button"

out=$(bash "$KIT/run.sh" "$AGENT" -Script "map vrtesthall;god;wait20;vr_debug_sound_log 1;vr_debug_headvel 3;wait20;vr_debug_headvel 0;wait5;echo vrsmall_done;toggleconsole;quit" \
    -Filter "sword1|vrsmall_done" -QuitOn "vrsmall_done" -Timeout 150 2>&1)
n=$(echo "$out" | grep -c "knight/sword1.wav")
[ "$n" = 1 ] && ok 1 "headbutt swish played once" || ok 0 "headbutt swish played $n times"

out=$(bash "$KIT/run.sh" "$AGENT" -Script "vr_rope_spawn_slack 0.02;vr_toolgun_permanent_dir permanent_test;map vrropes;vr_toolgun_tworope_test" \
    -Filter "vr_toolgun_tworope_test" -QuitOn "vr_toolgun_tworope_test: [0-9]+ passed" -Timeout 180 2>&1)
echo "$out" | grep -q "PASS the screen asks to close the menu" && ok 1 "toolgun screen hint" || ok 0 "toolgun screen hint"
echo "$out" | grep -q ", 0 failed" && ok 1 "tworope test 0 failed" || ok 0 "tworope test"

echo "vrsmall_test: $pass passed, $fail failed"
