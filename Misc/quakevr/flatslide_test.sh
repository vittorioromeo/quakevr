#!/bin/bash
# flatslide_test.sh <agent> -- flatscreen play's slide and lean (-flatscreenmode; docs/vr-port/FLATPLAY.md, "Sliding" and
# "Leaning"; Quake/vr/vr_flatmove.cpp), headless. Prints PASS/FAIL lines and a verdict, exits 1 on a failure.
#   slide  vr_flatslide_selftest (the slide's step on made-up floors: flat friction, downhill to the top speed, uphill
#          to a stop), then vr_flatslide_test in vrtesthall: running, the crouch starts a slide (the boost), it lasts
#          what its friction gives, ends in a crouch, the prone key mid-slide doing nothing, its stamina in all its
#          parts; slide again and jump: the speed kept in the air, its first stamina part alone; too tired: no slide.
#          Then vr_flatslide_rough_test: up vrtesthall's stairs and ramp, no step nor ramp ending it; A alone and D
#          alone curve it, the view turned 10 degrees off its way. vr_flatslide_hit_test 0 and 1: a slide into a crate
#          pushes it on and to the side; into a grunt knocks it (the slide's charge). vr_body_slideback_test at 120 fps:
#          slides straight back and diagonally back keep the legs out in front (no flips, no jitter), sideways not.
#   lean   vr_flatlean_test in vrtesthall: a full lean right moves the eye vr_flat_lean_dist and rolls the view; a shot
#          across the leant head out of his box meets him (and not with his box alone); walking leant is
#          vr_flat_lean_speed of upright; leant into a wall at his side the eye stays vr_flat_lean_margin off it; leant
#          away from it, and facing a wall he stands against (either way), the eye goes all of vr_flat_lean_dist out.
#          vr_flatleanmouse_test: leant (right and left, level and pitched) a pure up, down or across mouse move moves
#          the middle of the screen along the rolled screen's axis; upright and with vr_flat_lean_mouse 0, Quake's own.
#   slidepose vr_flatslidepose_test on vrtesthall's floor and e1m1's spiral ramp (a shotgun, two shotguns, two nail
#          pistols; level, 20 down, 20 up): mid-slide and at its end each gun within 1 unit of the crouched one on the
#          screen, drawn too, its roll within 1.5 degrees, firing through the crosshair's point.
#   slidehands vr_flatslidehands_test on vrtesthall's floor (a shotgun, two shotguns, two nail pistols, the super
#          nailgun): straight ahead, the view turned 45, 90 and 100 degrees off the slide and backwards: two
#          guns' hands tilted as the shoulders are (8 degrees) and within 8 units of the run's place on the chest; one gun
#          where the old straight slide had it on the screen (1 unit higher or nearer, 1.5 sideways at most), three
#          quarters of the half view at most off the middle; a free hand on its grip; the shot on the crosshair's point.
#   pose   vr_flatleanpose_test in vrtesthall (a shotgun alone, two shotguns, two nail pistols, two grunt's guns): leant
#          full left and right each gun's pose and drawn hand stay within 1 unit of the upright one moved rigidly with the
#          eye (vr_flat_lean_arms, vr_flat_lean_arms_pivot), fire, the shot on the crosshair's point; leant into and away
#          from a side wall 17 units off, no gun stopped that fires upright there.
#   prone  vr_flatprone_test in vrtesthall, the shotgun: lying down a full lean moves the eye vr_flat_lean_prone_dist
#          and rolls the view and the body vr_flat_lean_prone_angle; the crouch pressed lying down gets up into the
#          crouch (the gun without a jump); looking down lying down the gun lies flush on the floor (no shot, the
#          ironsight waits), looking level the ironsight comes.
#   crouchlean vr_flatcrouchlean_test in vrtesthall, the shotgun: upright and crouched, straight and leant right: crouched
#          the trunk tilts no more than upright and the eye and the roll are the smaller crouched ones (crouchlean).
#   dual   vr_flatpronedual_test, lying down with a gun in each hand (two shotguns, two grunt's guns, two nail pistols),
#          on vrtesthall's floor and on vrslopes' 10-degree slope facing up it: every gun fires (no tilt out of the floor
#          stops it) looking from 45 up to 15 down (vr_flat_dual_prone_*).
#   mantle vr_flatmantle_test in vrmantle (Misc/quakevr/climb/make_vrmantle_map.py): a jump at each block, the jump key
#          held, looking up 35 degrees (vr_flat_mantle_look 30): mantled onto the 48, 64, 80 and 96 high ones, not the 128 and 160 ones; looking up
#          only 20 at the 64 one, no mantle (vr_climb.cpp flatMantle). Each mantle: its empty hands on the ledge (the
#          drawn hands' hold bits, STAT_QVR_CLIMB), the others not (flatMantleHands; mantleanim: the armed ones too, vr_flat_mantle_armed): both hands empty, both; then the
#          64 one alone with a gun in the main hand (the off hand on it), and dual wielding (both).
#   sights e1m1, the shotgun on the ironsight: the sights on the drawn ray upright, leant right, leant right crouched
#          and leant left (vr_flat_sight_check), and the shot along the view (flataim).
#   keys   E and Q lean (vr_mock_key), 3 swaps the hands, R reloads (not a grab: mouse 4 alone force-grabs); an old config's binds on E and 3 do not run
#          while the mode reads those keys (VR_FlatKeyOwned).
AGENT=${1:-selfshot}
QT_NAME=flatslidelean
source "$(dirname "$0")/qvrtest.sh"
# (its runs played as batches: many cases a game, copies in parallel; TESTING.md "Batched test cases")
source "$(dirname "$0")/testbatch/testbatch.sh"
# (the batch at run.sh's own clock: vr_fixed_frames_rate 72, a tick a frame, as each run alone; and the collect
# pass without its awk/grep checks)
export TB_RATE=${TB_RATE-72} TB_COLLECT_STUBS=${TB_COLLECT_STUBS-2}
S=$TREE/scratch; mkdir -p "$S"
F=(-ExtraArgs "-flatscreenmode")
# (the runs that read no drawing undrawn, vr_mock_fast 2: N; the sights and the pose cases stay drawn (their drawn eye
# and ray). The same verdicts drawn and undrawn, testbatch3. TB_NODRAW=0: all drawn)
N=("${F[@]}"); [ "${TB_NODRAW-1}" = 1 ] && N+=(-NoDraw)
H="map vrtesthall; wait60; god; notarget; cl_alwaysrun 1; vr_stamina_speed 0; wait10"

tb_body() {
out=$(tb_run_sh "${N[@]}" -QuitOn "^flatslide: [0-9]+ passed" -Timeout 120 -Filter "^flatslide" \
    -Script "vr_flatslide_selftest; $H; +forward; vr_flatslide_test; wait3000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^flatslide.*\(FAIL\|passed\)"
expect_verdict "$out" "flatslide_selftest" "slide: the step on flat, downhill and uphill floors"
expect_verdict "$out" "flatslide" "slide: started from a run, its length, into a crouch, no prone mid-slide, its stamina, the jump keeps the speed, too tired no slide"

for HIT in 0 1 2; do
    out=$(tb_run_sh "${N[@]}" -QuitOn "^flatslide_hit: [0-9]+ passed" -Timeout 120 -Filter "^flatslide_hit" \
        -Script "$H; vr_flatslide_hit_test $HIT; wait3000; toggleconsole; quit" 2>&1)
    echo "$out" | grep -a "^flatslide_hit.*FAIL"
    expect_verdict "$out" "flatslide_hit" "slide into $([ $HIT = 0 ] && echo "a crate: pushed on and aside" || echo "a grunt: knocked (2: at a lip, launched and spinning)")"
done

out=$(tb_run_sh "${N[@]}" -QuitOn "^flatslide_rough: [0-9]+ passed" -Timeout 120 -Filter "^flatslide_rough" \
    -Script "$H; vr_flatslide_rough_test; wait3000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^flatslide_rough.*FAIL"
expect_verdict "$out" "flatslide_rough" "slide: up stairs and a ramp (no step, no ramp ends it), A alone and D alone curve it"

# Slides away from the view at 120 fps (vr_body_slideback_test, Quake/vr/vr_avatar_lie.cpp; his note 2026-11-10): straight
# back and diagonally back the hips face the view and the legs stay out in front (vr_flat_slide_back_start/_full), the
# view wobbling a few degrees: no flips of the hips from side to side, no jitter of the hips, legs or knees; sideways the
# legs still turn the slide's way.
out=$(tb_run_sh "${N[@]}" -QuitOn "^flatslideback: [0-9]+ passed" -Timeout 180 -Filter "^flatslideback" \
    -Script "vr_fixed_frames_rate 120; vr_flat_holsters 0; $H; vr_flat_slide_stamina 0; impulse 9; wait5; impulse 3; wait30; vr_body_slideback_test; wait30000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^flatslideback: \([a-z-]*: [0-9]\|.*FAIL\)"
expect_verdict "$out" "flatslideback" "slide back and diagonally back: the legs out in front, no flips, no jitter; sideways the legs the slide's way"

out=$(tb_run_sh "${N[@]}" -QuitOn "^flatlean: [0-9]+ passed" -Timeout 120 -Filter "^flatlean" \
    -Script "$H; vr_flatlean_test; wait3000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^flatlean.*FAIL"
expect_verdict "$out" "flatlean" "lean: the eye and the roll, the hit box, the slower walk, the wall's clamp, away from and facing a wall"

out=$(tb_run_sh "${N[@]}" -QuitOn "^flatleanmouse: [0-9]+ passed" -Timeout 120 -Filter "^flatleanmouse" \
    -Script "$H; vr_flatleanmouse_test; wait3000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^flatleanmouse.*FAIL"
expect_verdict "$out" "flatleanmouse" "lean: the mouse moves the view along the rolled screen; upright and vr_flat_lean_mouse 0 Quake's own"

out=$(tb_run_sh "${N[@]}" -QuitOn "^flatprone: [0-9]+ passed" -Timeout 120 -Filter "^flatprone" \
    -Script "$H; impulse 154; wait30; vr_flatprone_test; wait3000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^flatprone.*FAIL"
expect_verdict "$out" "flatprone" "prone: the smaller lean and body roll, the crouch out of it, the gun flush on the floor, the jump key stands up (no jump, held or not)"

out=$(tb_run_sh "${F[@]}" -QuitOn "^flatcrouchlean: [0-9]+ passed" -Timeout 120 -Filter "^flatcrouchlean" \
    -Script "$H; impulse 3; wait30; vr_flatcrouchlean_test; wait3000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^flatcrouchlean.*FAIL"
expect_verdict "$out" "flatcrouchlean" "crouched lean: the trunk tilts no more than upright, the smaller crouched eye move and roll"

out=$(tb_run_sh "${F[@]}" -QuitOn "^flatcrouchgun: [0-9]+ passed" -Timeout 120 -Filter "^flatcrouchgun" \
    -Script "vr_flat_holsters 0; $H; impulse 9; wait5; impulse 3; wait30; vr_flat_crouchgun_test; wait3; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^flatcrouchgun.*FAIL"
expect_verdict "$out" "flatcrouchgun" "crouched gun: vr_flat_crouch_gun_fwd / _up move the held weapon as deep as the crouch, none standing"

out=$(tb_run_sh "${F[@]}" -QuitOn "^flatcrouchads: [0-9]+ passed" -Timeout 120 -Filter "^flatcrouchads" \
    -Script "$H; impulse 154; wait40; vr_flatcrouchads_test; wait3000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^flatcrouchads.*FAIL"
expect_verdict "$out" "flatcrouchads" "crouched sights: both arms' elbows, bends and upper arms natural, as upright's"

out=$(tb_run_sh "${F[@]}" -QuitOn "^flatleanpose: [0-9]+ passed" -Timeout 300 -Filter "^flatleanpose: (FAIL|[0-9]+ passed)" \
    -Script "$H; vr_flatleanpose_test; wait30000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^flatleanpose.*FAIL"
expect_verdict "$out" "flatleanpose" "lean pose: guns move rigidly with the eye and fire on the crosshair, alone and dual; none stopped at a wall"

# The slide's pose (vr_flatslidepose_test, Quake/vr/vr_flatleanpose.cpp): vrtesthall's open floor and e1m1's spiral ramp.
for where in "vrtesthall|-580 -440 24 0" "e1m1|900 2048 -150 0"; do
    out=$(tb_run_sh "${F[@]}" -QuitOn "^flatslidepose: [0-9]+ passed" -Timeout 300 -Filter "^flatslidepose: (FAIL|[0-9]+ passed)" \
        -Script "vr_flat_holsters 0; map ${where%%|*}; wait60; god; notarget; cl_alwaysrun 1; vr_stamina_speed 0; vr_flat_slide_stamina 0; wait10; vr_flatslidepose_test ${where#*|}; wait90000; toggleconsole; quit" 2>&1)
    echo "$out" | grep -a "^flatslidepose.*FAIL"
    expect_verdict "$out" "flatslidepose" "slide pose (${where%%|*}): the guns ride the eye as crouched, the drawn as the pose, on the crosshair"
done

out=$(tb_run_sh "${F[@]}" -QuitOn "^flatslidehands: [0-9]+ passed" -Timeout 300 -Filter "^flatslidehands: (FAIL|worst|[0-9]+ passed)" \
    -Script "vr_flat_holsters 0; map vrtesthall; wait60; god; notarget; cl_alwaysrun 1; vr_stamina_speed 0; vr_flat_slide_stamina 0; wait10; vr_flatslidehands_test -580 -440 24 0; wait90000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^flatslidehands.*FAIL"
expect_verdict "$out" "flatslidehands" "slide hands: tilted with the shoulders, one gun in its place on the screen, the view up to 100 degrees off the slide"

for where in "vrtesthall|" "vrslopes|setpos 208 24 80 0 90 0"; do
    out=$(tb_run_sh "${F[@]}" -QuitOn "^flatpronedual: [0-9]+ passed" -Timeout 300 -Filter "^flatpronedual" \
        -Script "map ${where%%|*}; wait60; god; notarget; ${where#*|}; wait60; vr_flatpronedual_test 4:4 15:15 29:29; wait30000; toggleconsole; quit" 2>&1)
    echo "$out" | grep -a "^flatpronedual.*FAIL"
    expect_verdict "$out" "flatpronedual" "prone, dual wielding (${where%%|*}): both guns fire looking from 45 up to 15 down"
done

out=$(tb_run_sh "${N[@]}" -QuitOn "^flatmantle: [0-9]+ passed" -Timeout 120 -Filter "^flatmantle|^climb: flat" \
    -Script "map vrmantle; wait60; god; notarget; vr_climb_debug 1; vr_flatmantle_test; wait3000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^flatmantle.*FAIL"
expect_verdict "$out" "flatmantle" "mantle: after a jump, looking up 35, onto ledges 48..96 high; not 128 or 160, nor looking up only 20"
check $([ "$(echo "$out" | grep -ac "^flatmantle: PASS lip [0-9]*: hands on the ledge off 1 main 1")" = 4 ] && echo 1 || echo 0) "mantle: both hands empty, both on the ledge at each of the 4 mantles"
# (systests: sysprefs' one flat water rule in game, vr_flatwater_test) vrtesthall's pool: under water at
# vr_flat_ladder_water 1 a rope swum past is not taken, at 2 it is; at the surface one is; at the pool's east wall,
# swimming up looking up, a mantle out onto the hall's floor.
out=$(tb_run_sh "${N[@]}" -QuitOn "^vr_flatwater_test: [0-9]+ passed" -Timeout 120 -Filter "^vr_flatwater_test" \
    -Script "map vrtesthall; wait60; god; notarget; vr_flatwater_test; wait30000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^vr_flatwater_test.*FAIL"
expect_verdict "$out" "vr_flatwater_test" "water: under water at 1 no rope, at 2 the rope; at the surface the rope and the mantle out"
# (mantleholster, his flat note 2026-12-01: the holsters and pouches slid back off the body as the mantle played) In
# third person, the body drawn and leant in over the ledge: the hips' holsters and both pouches stay on the drawn pelvis
# (within 3 units of their standing place in its frame; 18.7 before the fix) at each of the 4 mantles.
out=$(tb_run_sh "${F[@]}" -QuitOn "^flatmantle: [0-9]+ passed" -Timeout 150 -Filter "^flatmantle" \
    -Script "map vrmantle; wait60; god; notarget; vr_flat_tp 1; wait10; vr_flatmantle_test; wait3000; toggleconsole; quit" 2>&1)
echo "$out" | grep -a "^flatmantle.*FAIL"
expect_verdict "$out" "flatmantle" "mantle in third person: as in first person, the gear on the body"
check $([ "$(echo "$out" | grep -ac "^flatmantle: PASS lip [0-9]*: gear on the hips")" = 4 ] && echo 1 || echo 0) "mantle in third person: the holsters and pouches on the drawn hips at each of the 4 mantles"
for lo in "154; wait5; impulse 170|off 1 main 1|a gun in the main hand: both (mantleanim: the armed hand too, vr_flat_mantle_armed)" "152; wait5; impulse 172|off 1 main 1|dual wielding: both (the armed hands too)"; do
    out=$(tb_run_sh "${N[@]}" -QuitOn "^flatmantle: [0-9]+ passed" -Timeout 120 -Filter "^flatmantle" \
        -Script "map vrmantle; wait60; god; notarget; impulse ${lo%%|*}; wait20; vr_flatmantle_test 1; wait3000; toggleconsole; quit" 2>&1)
    rest=${lo#*|}
    check $(echo "$out" | grep -aq "^flatmantle: PASS lip 64: hands on the ledge ${rest%%|*} " && echo 1 || echo 0) "mantle: ${rest#*|} on the ledge (${rest%%|*})"
done

# (flatgreen2: 60 frames after +flatcrouch, not 30: crouched and leant, the sighted arm's reach ("stance arm: ... sight
# 0.69 -> 0.75 of 26.8") eases on after the crouch's 0.25 s; the sights were 0.065 off the ray at 30 frames, 0.003 at 45,
# 0.0001 at 60.)
P="map e1m1; god; notarget; developer 1; r_norefresh 0; setpos 480 -352 88 0 0 0; impulse 154; wait30; vr_flat_aim 1; wait30"
out=$(tb_run_sh "${F[@]}" -Timeout 120 -Filter "^flatsightcheck|^flataim: main" \
    -Script "$P; vr_flat_sight_check; +flatleanright; wait30; vr_flat_sight_check; vr_flatplay_debug 2; wait2; vr_flatplay_debug 0; +flatcrouch; wait60; vr_flat_sight_check; -flatcrouch; -flatleanright; +flatleanleft; wait30; vr_flat_sight_check; -flatleanleft; vr_flat_aim 0; wait2; toggleconsole; quit" 2>&1)
n=$(echo "$out" | grep -ac "^flatsightcheck: .* rear off 0\.00[0-9]* front off 0\.00")
check $([ "$n" = 4 ] && echo 1 || echo 0) "sights: on the drawn ray upright, leant right, leant right crouched, leant left ($n of 4 within 0.01)"
aim=$(echo "$out" | grep -a "^flataim: main" | head -1)
check $(grep -q "off its point 0\.0[0-9]* deg" <<<"$aim" && echo 1 || echo 0) "sights: leant, the shot goes where the crosshair is (${aim:-no line})"

KEY() { echo "vr_mock_key $1 down; wait${2:-3}; vr_mock_key $1 up; wait10"; }
K="$H; impulse 154; wait10; bind e \"echo BOUND_E\"; bind 3 \"echo BOUND_3\"; vr_flatplay_debug 1; vr_flat_reload_debug 1"
out=$(tb_run_sh "${N[@]}" -Timeout 120 -Filter "^flatmove: lean|^BOUND_|^flatplay: [3r][ A-Z_]*:|^flatplay: mouse4[ A-Z_]*:|^flatreload: r[ A-Z_]*:|^KEYS_" \
    -Script "$K; vr_mock_key e down; wait30; vr_flatmove_status; vr_mock_key e up; wait30; vr_mock_key q down; wait30; vr_flatmove_status; vr_mock_key q up; wait30; $(KEY 3); echo KEYS_R; $(KEY r); echo KEYS_M4; $(KEY mouse4); echo OWN_OFF; $(KEY e); $(KEY 3); bind e +moveup; bind 3 \"impulse 3\"; toggleconsole; quit" 2>&1)
check $(echo "$out" | grep -qa "^flatmove: lean 1\.00" && echo 1 || echo 0) "keys: E held leans right"
check $(echo "$out" | grep -qa "^flatmove: lean -1\.00" && echo 1 || echo 0) "keys: Q held leans left"
# (the debug lines name the key cvar's whole value: since padflat (1797edb89a, 2026-11-28) each ends in its gamepad
# button, "3 YBUTTON_ALT", "r XBUTTON", "mouse4 DPAD_RIGHT")
check $(echo "$out" | grep -qa "^flatplay: 3[ A-Z_]*: swap hands" && echo 1 || echo 0) "keys: 3 swaps the hands"
rk=$(echo "$out" | sed -n '/^KEYS_R/,/^KEYS_M4/p'); mk=$(echo "$out" | sed -n '/^KEYS_M4/,/^OWN_OFF/p')
check $(grep -qa "^flatreload: r[ A-Z_]*: reload" <<<"$rk" && ! grep -qa "force grab" <<<"$rk" && echo 1 || echo 0) "keys: R reloads and does not force-grab"
check $(grep -qa "^flatplay: mouse4[ A-Z_]*: force grab" <<<"$mk" && ! grep -qa "reload" <<<"$mk" && echo 1 || echo 0) "keys: mouse 4 force-grabs (the only grab key)"
nb=$(echo "$out" | grep -ac "^BOUND_")
check $([ "$nb" = 0 ] && echo 1 || echo 0) "keys: E's and 3's own binds never ran ($nb lines, 0 wanted)"
verdict
}
tb_main "$AGENT" tb_body
exit $fail
