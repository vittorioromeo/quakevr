# reloadstudio_return_test.sh <agent> [guns] [reloads file] -- reloadfix7 (his words 2026-11-29: item 3 "the end 'return'
# pose should have the off-hand grip the weapon in the 2H grip hotspot"; item 2 the super nailgun's "abrupt jump right after
# ejection"; item 4 the grenade launcher's "little abrupt jump towards the end" of its reach). For each gun (sg ssg ng sng lg
# np gl px rl rv; or the ones named), in flat-screen play: the free hand's hold at rest, a real reload at its own speed,
# unheld, recorded every frame; `vr_reloadstudio returntest` checks no snap on the way (a hand's change of velocity past its
# neighbours' by 1.5 units a frame, its turn in a frame by 10 degrees), and for a gun held two-handed at rest the reload's
# end and the studio's lock on its return key's end on that hold (0.5 units, 3 degrees); ends on
# "reloadstudio_return: N passed, M failed". Prints "reloadstudio_return_test: N passed, M failed" over the guns.
# The third argument: a reloads file under quakevr/ (vr_reload_file; default the shipped data/reloads.txt).
AGENT=${1:?agent}
GUNS=${2:-sg ssg ng sng lg np gl px rl rv}
FILE=${3:-data/reloads.txt}
QT_NAME=reloadstudio_return_test
source "$(dirname "$0")/qvrtest.sh"
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch/reloadstudio_return
mkdir -p "$S"
BASE="vr_flat_holsters 0; vr_reload_file $FILE; vr_reloadsys_reload; map vrtesthall; god; notarget; developer 1; vr_flat_autoreload 0; vr_flat_proc_reload 1; vr_flat_prl_giveup 6; wait5; setpos 0 300 25 0 90 0; wait5"
SHOT="+attack; wait5; -attack; wait90"
for GUN in $GUNS; do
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
    esac
    bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode -Script "$BASE; $GIVE; vr_reloadstudio returntest" \
        -QuitOn "^reloadstudio_return: [0-9]+ passed" -Timeout 150 -Filter "^reloadstudio_return" > "$S/$GUN.log" 2>&1
    OUT=$(cat "$S/$GUN.log")
    grep -a -E "reloadstudio_return: .* (worst|FAIL)" "$S/$GUN.log"
    expect_verdict "$OUT" reloadstudio_return "$GUN: no snap; the return on the 2H grip, game and studio"
done
verdict
