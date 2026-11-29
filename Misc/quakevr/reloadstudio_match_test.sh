# reloadstudio_match_test.sh <agent> [guns] [reloads file] -- reloadstudio4 (his note 2026-11-29 item 3: "the wrist/hand bends
# at more extreme angles than what I set in the reload animation studio"). For each gun (sg ssg ng sng lg np gl px rl rv widow
# plasma rotary; or
# the ones named), in flat-screen play: a real reload at its own speed, unheld, sampled as drawn on each key's first pass
# midway and at its end; then the studio's lock on each sampled key at the very share sampled; `vr_reloadstudio matchtest`
# compares them (the free hand off the gun hand, both hands' turns in the body's frame: 0.3 units at a key's end, 0.5 midway, 2 degrees) and ends on
# "reloadstudio_match: N passed, M failed". Prints "reloadstudio_match_test: N passed, M failed" over the guns.
# The third argument: a reloads file under quakevr/ (vr_reload_file; default the shipped data/reloads.txt).
# reloadnew: widow and plasma (AD's Widowmaker and Plasma Gun) run with AD mounted (-game ad); rotary (Dwell's Rotary
# Shotgun) needs Dwell v2.2 in the base dir, as dwell_rotary_test.sh. Each given by impulse 149's vr_test_give_variant.
AGENT=${1:?agent}
GUNS=${2:-sg ssg ng sng lg np gl px rl rv widow plasma rotary}
FILE=${3:-data/reloads.txt}
QT_NAME=reloadstudio_match_test
source "$(dirname "$0")/qvrtest.sh"
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch/reloadstudio_match
mkdir -p "$S"
BASE="vr_flat_holsters 0; vr_reload_file $FILE; vr_reloadsys_reload; map vrtesthall; god; notarget; developer 1; vr_flat_autoreload 0; vr_flat_proc_reload 1; vr_flat_prl_giveup 6; wait5; setpos 0 300 25 0 90 0; wait5"
SHOT="+attack; wait5; -attack; wait90"
for GUN in $GUNS; do
    GAMES=""
    case $GUN in
        sg) GIVE="impulse 154; wait20; +attack; wait300; -attack; wait10" ;;
        ssg) GIVE="impulse 155; give s 50; wait20; +attack; wait3; -attack; wait150; +attack; wait3; -attack; wait30" ;;
        ng) GIVE="impulse 156; give n 100; wait20; +attack; wait30; -attack; wait10" ;;
        sng) GIVE="impulse 157; give n 100; wait20; +attack; wait30; -attack; wait10" ;;
        lg) GIVE="impulse 161; give c 60; wait20; +attack; wait30; -attack; wait10" ;;
        np) GIVE="vr_test_give_wid 29; impulse 149; give n 100; wait20; +attack; wait30; -attack; wait10" ;;
        gl) GIVE="impulse 158; give r 50; wait20; +attack; wait300; -attack; wait20" ;;
        px) GIVE="impulse 159; give r 50; wait20; +attack; wait300; -attack; wait20" ;;
        rl) GIVE="impulse 160; give r 50; wait20; +attack; wait400; -attack; wait20" ;;
        rv) GIVE="vr_test_give_wid 31; impulse 149; give s 50; wait80; $SHOT; $SHOT; $SHOT; $SHOT; $SHOT; $SHOT" ;; # (all six spent: the lock shows a full cylinder emptied)
        # (reloadnew: the Widowmaker's and the Rotary's barrels spin up before their first shot: held 150 frames, a few shells
        # out; the Plasma Gun's cell partly fired.)
        widow) GAMES="-game ad -game quakevr"
            GIVE="vr_test_give_wid 5; vr_test_give_variant 1; impulse 149; wait; vr_test_give_variant 0; give s 50; wait20; +attack; wait150; -attack; wait30" ;;
        plasma) GAMES="-game ad -game quakevr"
            GIVE="vr_test_give_wid 11; vr_test_give_variant 1; impulse 149; wait; vr_test_give_variant 0; give c 60; wait20; +attack; wait150; -attack; wait30" ;;
        rotary) GIVE="vr_dw_rotary_gauntlet ${QT_GAUNTLET:-1}; vr_test_give_wid 5; vr_test_give_variant 2; impulse 149; wait; vr_test_give_variant 0; give s 50; wait20; +attack; wait150; -attack; wait30" ;;
    esac
    if [ -n "$GAMES" ]; then
        bash $KIT/run.sh $AGENT -Games "$GAMES" -ExtraArgs "-flatscreenmode -nomapindex -noaddons" -Script "$BASE; $GIVE; vr_reloadstudio matchtest" \
            -QuitOn "^reloadstudio_match: [0-9]+ passed" -Timeout 150 -Filter "^reloadstudio_match" > "$S/$GUN.log" 2>&1
    else
        bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode -Script "$BASE; $GIVE; vr_reloadstudio matchtest" \
            -QuitOn "^reloadstudio_match: [0-9]+ passed" -Timeout 150 -Filter "^reloadstudio_match" > "$S/$GUN.log" 2>&1
    fi
    OUT=$(cat "$S/$GUN.log")
    grep -a -E "reloadstudio_match: .* (worst|FAIL)" "$S/$GUN.log"
    expect_verdict "$OUT" reloadstudio_match "$GUN: the studio's lock as the real reload, midway and at each key's end"
done
verdict
