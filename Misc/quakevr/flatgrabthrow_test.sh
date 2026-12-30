#!/bin/bash
# flatgrabthrow_test.sh <agent> -- end-to-end automated tests for flatscreen unified Throw / Drop on B
# (vr_flat_key_throw, tap < vr_flat_throw_tap_time drops / releases stuck blade, hold throws) and Grab on H
# (vr_flat_key_pull, uses every available empty hand to grab crates, active/shoved ragdolls and gibs; Toggle default
# vr_flat_grab_hold 0 and Hold mode vr_flat_grab_hold 1). flathold2: big props (crates, explosive boxes; vr_flat_grab_drag_mass)
# dragged by their surface with the hands drawn on it, small ones (a health box, a rock, a gib) in the hand as a force grab's,
# nothing beyond vr_flat_grab_reach (1.25 m). flathold3: the drawn hands stay on the wrists, held far (vr_hold_arm_probe).
# Prints "flatgrabthrow: N passed, M failed".
AGENT=${1:?agent}
QT_NAME=flatgrabthrow
source "$(dirname "$0")/qvrtest.sh"
S=$TREE/scratch/flatgrabthrow
mkdir -p "$S"
FILTER='^(flatgrabthrow:|holdarm:|flat ?(grab|throw|drop)|propdrag:|ragdoll hand|flatkeys:|ragdoll:|vr_physics_spawn:|force grab:|flatplay:|handslot:|crate: breaks)'

run() {
    local tag=$1 script=$2
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -loopbackonly" -Timeout 180 \
        -Script "$script; echo flatgrabthrow: $tag done; toggleconsole; quit" \
        -QuitOn "^flatgrabthrow: $tag done" -Filter "$FILTER" > "$S/$tag.log" 2>&1
}

# (vr_flat_grab_reach and vr_flat_grab_hold_down pinned at flathold2's 1.25 m and 0.18: his promoted 0.65 m reaches none of the
# props placed 28 units ahead, and with Hold Down 0 a crate backed away from lags just past Let Go (38 > 37.8 units).
# vr_flat_drag_slowdown pinned at 0 (Heavy Drag Slowdown, 0.55 by default since 188261adf0, 2026-12-17: he walks slower with
# a heavy prop or a body in the hands): the distances below are walked at full speed; the "slow" run has it at its default.)
BASE="map vrtesthall; god; notarget; developer 1; vr_flat_grenade_debug 1; vr_debug_ragdoll 1; vr_flat_grab_reach 1.25; vr_flat_grab_hold_down 0.18; vr_flat_drag_slowdown 0; wait15"
BD="vr_mock_key b down"; BU="vr_mock_key b up"
HD="vr_mock_key h down"; HU="vr_mock_key h up"

# 1. Tap B weapon drop vs Hold B weapon throw.
run weapon "$BASE; setpos 0 -200 25 0 90 0; wait5; impulse 152; wait20; echo flatgrabthrow: tap_start; $BD; wait3; $BU; wait60; vr_flatkeys_test 4; wait5; echo flatgrabthrow: hold_start; impulse 152; wait20; $BD; wait85; $BU; wait120; vr_flatkeys_test 4; wait5"
L=$S/weapon.log
check $(grep -aq 'flatgrabthrow: weapon done' "$L" && echo 1 || echo 0) "weapon: run completed"
DROP_V=$(tr '\r\n' ' ' < "$L" | sed -n 's/.*flat drop: thrown_weapon dropped[^,]*, it leaves at \([0-9]*\) *u\/s.*/\1/p')
THROW_V=$(tr '\r\n' ' ' < "$L" | sed -n 's/.*flat throw: thrown_weapon thrown[^,]*, it leaves at \([0-9]*\) *u\/s.*/\1/p')
check $([ -n "$DROP_V" ] && [ "$DROP_V" -lt 120 ] && echo 1 || echo 0) "weapon tap B: drops axe gently (${DROP_V:-none} u/s)"
check $(grep -aq 'flatkeys: held main - .* wpn 0 0' "$L" && echo 1 || echo 0) "weapon tap B: hand is empty after tap drop"
check $([ -n "$THROW_V" ] && [ "$THROW_V" -gt 300 ] && echo 1 || echo 0) "weapon hold B: throws axe at full speed (${THROW_V:-none} u/s)"

# (Crates 28 units ahead are looked at 28 degrees down: since deskcam's flat eye at the body's eye height (12-01: 24.9 units
# over the origin, was 19.9) a 20-degree crosshair grazed the crate's far top corner, 1.65 m away, past the 1.25 m reach:
# "nothing grabbable in reach". At 28 it meets the top 1.13 m away, as the old eye did at 20 (the drags hold alike). testdebt4.)
# 2. H drags a crate by its surface with 2 empty hands, moves/pulls it while walking, releases in Toggle mode, re-grabs & throws with Hold B;
#    then grabs with 1 empty hand while main hand holds an axe; then Hold mode (vr_flat_grab_hold 1) grab & release.
run crate "$BASE; vr_flat_grab_hold 0; setpos 0 -200 25 28 90 0; noclip 0; wait5; vr_physics_spawn vr_crate 28; wait20; \
    echo flatgrabthrow: t2h_grab; $HD; wait3; $HU; wait20; vr_flatkeys_test 4; vr_flatgrenade_report; vr_ragdoll_hand_probe; wait5; \
    echo flatgrabthrow: t2h_walk; +back; wait35; -back; wait10; vr_flatkeys_test 4; wait5; \
    echo flatgrabthrow: t2h_rel; $HD; wait3; $HU; wait15; vr_flatkeys_test 4; vr_flatgrenade_report; wait5; \
    echo flatgrabthrow: t2h_throw; setpos 0 -80 25 28 90 0; noclip 0; wait5; vr_physics_spawn vr_crate 28; wait20; $HD; wait3; $HU; wait20; setpos 0 -80 25 -6 90 0; noclip 0; wait5; $BD; wait85; $BU; wait60; vr_flatkeys_test 4; wait5; \
    echo flatgrabthrow: onehand; setpos 160 -200 25 28 90 0; noclip 0; wait5; impulse 152; wait15; vr_physics_spawn vr_crate 28; wait20; $HD; wait3; $HU; wait25; vr_flatkeys_test 4; wait5; $HD; wait3; $HU; wait15; vr_flatkeys_test 4; wait5; impulse 47; wait10; \
    echo flatgrabthrow: holdmode; vr_flat_grab_hold 1; setpos -160 -200 25 28 90 0; noclip 0; wait5; vr_physics_spawn vr_crate 28; wait20; $HD; wait25; vr_flatkeys_test 4; vr_flatgrenade_report; wait5; $HU; wait20; vr_flatkeys_test 4; vr_flatgrenade_report; wait5; vr_flat_grab_hold 0"
L=$S/crate.log
check $(grep -aq 'flatgrabthrow: crate done' "$L" && echo 1 || echo 0) "crate: run completed"
check $(grep -aq 'flat grab: drags vr_crate (40 kg) by its surface with both hands' "$L" && echo 1 || echo 0) "crate 2H: H drags the crate by its surface with both empty hands"
check $(awk '/flatgrabthrow: t2h_grab/{a=1} /flatgrabthrow: t2h_walk/{exit} a && /ragdoll hand .* rest: the palm .* cm from the limb.s mesh as held, -?[0-4]\.[0-9] cm rested on it/{n++} END{exit !(n >= 2)}' "$L" && echo 1 || echo 0) "crate 2H: both hands drawn on its surface (palms within 5 cm of its mesh: vr_ragdoll_hand_probe)"
check $(awk '/flatgrabthrow: t2h_grab/{a=1} /flatgrabthrow: t2h_walk/{exit} a && /flatgrab: mode toggle, held off 1 main 1 \(holdPose 1\)/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "crate 2H: client reports both hands holding with hold pose"
Y0=$(awk '/flatgrabthrow: t2h_grab/{a=1} /flatgrabthrow: t2h_walk/{exit} a && /flatkeys: held main vr_crate/{print $6; exit}' "$L")
Y1=$(awk '/flatgrabthrow: t2h_walk/{a=1} /flatgrabthrow: t2h_rel/{exit} a && /flatkeys: held main vr_crate/{print $6; exit}' "$L")
check $(awk -v a="$Y0" -v b="$Y1" 'BEGIN{exit !(a != "" && b != "" && (a - b) > 30)}' && echo 1 || echo 0) "crate 2H: backing away drags the crate along (y: ${Y0:-?} -> ${Y1:-?})"
check $(awk '/flatgrabthrow: t2h_rel/{a=1} /flatgrabthrow: t2h_throw/{exit} a && /flatkeys: held main - .* off - .* grab 0/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "crate Toggle: pressing H again releases crate cleanly"
check $(awk '/flatgrabthrow: t2h_throw/{a=1} /flatgrabthrow: onehand/{exit} a && /flat throw: vr_crate thrown/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "crate Hold B: throws H-grabbed crate"
check $(awk '/flatgrabthrow: onehand/{a=1} /flatgrabthrow: holdmode/{exit} a && /flat grab: drags vr_crate .* by its surface with off hand/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "crate 1H: with weapon in main hand, H drags crate with empty off hand"
check $(awk '/flatgrabthrow: onehand/{a=1} /flatgrabthrow: holdmode/{exit} a && /flatkeys: held main - .* off vr_crate .* wpn 2 0/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "crate 1H: main hand keeps axe while off hand holds crate"
check $(awk '/flatgrabthrow: holdmode/{a=1} a && /flatgrab: mode hold, held off 1 main 1/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "crate Hold mode: holding H grabs and holds crate"
check $(awk '/flatgrabthrow: holdmode/{a=1} a && /flatgrab: mode hold, held off 0 main 0/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "crate Hold mode: releasing H drops crate cleanly"

# Breaking a dragged crate releases both drag springs before the hand-slot checker sees the missing model.
run broken "$BASE; vr_flat_grab_hold 0; impulse 150; impulse 170; setpos 0 -200 25 28 90 0; noclip 0; wait5; vr_physics_spawn vr_crate 28; wait20; $HD; wait4; $HU; wait25; vr_flatgrenade_report; wait5; vr_physics_blast 0 -170 30 300; wait30; vr_flatkeys_test 4; vr_flatgrenade_report; wait5"
L=$S/broken.log
check $(grep -aq 'kinds 12 12' "$L" && grep -aq 'crate: breaks' "$L" && grep -aq 'kinds 0 0' "$L" && grep -aq 'flatkeys: .* grab 0 ' "$L" && ! grep -aq 'handslot: stale' "$L" && echo 1 || echo 0) "crate breaks during drag: both hands free without stale slots"

# 3. Shove a grunt -> active ragdoll -> H grabs with both hands -> walk/pull -> Hold B throws it!
# (H pressed from y -145, not -175, here and in `frag`: since 435c0dc186, 2026-12-16, the shove lands 0.08 s sooner and
# pushes 1.1 times harder, the grunt 62 units from -175 by then, the reach 41.)
run ragdoll "$BASE; vr_flat_grab_hold 0; setpos 0 -200 25 0 90 0; wait5; vr_physics_spawn monster_army 48; wait20; \
    echo flatgrabthrow: shove; vr_mock_key mouse5 down; wait4; vr_mock_key mouse5 up; wait20; \
    echo flatgrabthrow: rag_grab; setpos 0 -145 25 22 90 0; wait5; $HD; wait3; $HU; wait25; vr_flatkeys_test 4; vr_flatgrenade_report; wait5; \
    echo flatgrabthrow: rag_throw; setpos 0 -145 25 -8 90 0; wait10; $BD; wait85; $BU; wait60; vr_flatkeys_test 4; wait5"
L=$S/ragdoll.log
check $(grep -aq 'flatgrabthrow: ragdoll done' "$L" && echo 1 || echo 0) "ragdoll: run completed"
check $(grep -aq 'flat grab: took ragdoll monster_army (active) with both hands' "$L" && echo 1 || echo 0) "ragdoll: after shove, H grabs active ragdoll with both hands"
check $(awk '/flatgrabthrow: rag_grab/{a=1} /flatgrabthrow: rag_throw/{exit} a && /flatkeys: held main monster_army .* off monster_army .* grab 3/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "ragdoll: both hands hold active ragdoll"
RAG_V=$(tr '\r\n' ' ' < "$L" | sed -n 's/.*ragdoll: [0-9]* whole-body thrown by player 1 at \([0-9]*\) u\/s.*/\1/p')
check $([ -n "$RAG_V" ] && [ "$RAG_V" -gt 180 ] && echo 1 || echo 0) "ragdoll Hold B: throws active ragdoll (${RAG_V:-none} u/s)"
check $(awk '/flatgrabthrow: rag_throw/{a=1} a && /flatkeys: held main - .* off - .* grab 0/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "ragdoll Hold B: hands empty after throw"

# 4. Gib on the ground (non-force-grabbable with default vr_grab_gibs 1): force grab fails, H grabs it, Hold B throws it!
run gib "$BASE; vr_flat_grab_hold 0; vr_grab_gibs 1; setpos 0 -200 25 22 90 0; wait5; vr_flatkeys_test 3; wait35; setpos 0 -174 25 45 90 0; wait5; \
    echo flatgrabthrow: fg_try; impulse 46; wait20; vr_flatkeys_test 4; wait5; \
    echo flatgrabthrow: gib_grab; $HD; wait3; $HU; wait45; vr_flatkeys_test 4; wait5; \
    echo flatgrabthrow: gib_throw; setpos 0 -174 25 -5 90 0; wait5; $BD; wait75; $BU; wait40; vr_flatkeys_test 4; wait5"
L=$S/gib.log
check $(grep -aq 'flatgrabthrow: gib done' "$L" && echo 1 || echo 0) "gib: run completed"
check $(awk '/flatgrabthrow: fg_try/{a=1} /flatgrabthrow: gib_grab/{exit} a && /flatkeys: held main - .* off -/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "gib: default vr_grab_gibs 1 is NOT force-grabbable (control)"
check $(awk '/flatgrabthrow: gib_grab/{a=1} /flatgrabthrow: gib_throw/{exit} a && /flat grab: took vr_test_gib/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "gib: H grabs non-force-grabbable gib off the ground"
check $(awk '/flatgrabthrow: gib_throw/{a=1} a && /flat throw: vr_test_gib thrown/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "gib Hold B: throws H-grabbed gib"

# 5. flathold2: an explosive box dragged by its surface (and along as you back away), a health box and a rock in the hand as a
#    force grab's (no hold pose), a crate beyond the reach not grabbed.
run kinds "$BASE; vr_flat_grab_hold 0; \
    echo flatgrabthrow: explo; setpos -200 -200 25 20 90 0; noclip 0; wait5; vr_physics_spawn misc_explobox 28; wait25; $HD; wait3; $HU; wait30; vr_flatkeys_test 4; vr_flatgrenade_report; vr_ragdoll_hand_probe; wait5; \
    echo flatgrabthrow: explo_back; +back; wait25; -back; wait15; vr_flatkeys_test 4; vr_flatgrenade_report; wait5; $HD; wait3; $HU; wait15; vr_flatkeys_test 4; wait5; \
    echo flatgrabthrow: health; setpos 200 -200 25 50 90 0; noclip 0; wait5; vr_physics_spawn item_health 10; wait40; $HD; wait3; $HU; wait45; vr_flatkeys_test 4; vr_flatgrenade_report; wait5; $BD; wait3; $BU; wait20; \
    echo flatgrabthrow: rock; setpos 100 -200 25 50 90 0; noclip 0; wait5; vr_physics_spawn vr_debris_piece 14; wait40; $HD; wait3; $HU; wait45; vr_flatkeys_test 4; vr_flatgrenade_report; wait5; $BD; wait3; $BU; wait20; \
    echo flatgrabthrow: far; setpos -300 -200 25 10 90 0; noclip 0; wait5; vr_physics_spawn vr_crate 64; wait30; $HD; wait3; $HU; wait20; vr_flatkeys_test 4; wait5"
L=$S/kinds.log
check $(grep -aq 'flatgrabthrow: kinds done' "$L" && echo 1 || echo 0) "kinds: run completed"
check $(awk '/flatgrabthrow: explo$|flatgrabthrow: explo /{a=1} /flatgrabthrow: explo_back/{exit} a && /flat grab: drags misc_explobox .* by its surface with both hands/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "explosive box: H drags it by its surface with both hands"
check $(awk '/flatgrabthrow: explo$|flatgrabthrow: explo /{a=1} /flatgrabthrow: explo_back/{exit} a && /ragdoll hand .* rest: the palm .* cm from the limb.s mesh as held, -?[0-4]\.[0-9] cm rested on it/{n++} END{exit !(n >= 2)}' "$L" && echo 1 || echo 0) "explosive box: both hands drawn on its surface (palms within 5 cm of its mesh)"
E0=$(awk '/flatgrabthrow: explo$|flatgrabthrow: explo /{a=1} /flatgrabthrow: explo_back/{exit} a && /flatkeys: held main misc_explobox/{print $6; exit}' "$L")
E1=$(awk '/flatgrabthrow: explo_back/{a=1} /flatgrabthrow: health/{exit} a && /flatkeys: held main misc_explobox/{print $6; exit}' "$L")
# (Its origin is its bottom corner and it tips up as it is pulled by its upper half, so that corner goes less far than the
# box: what is held went along, the held points' way = yours less the most they trail the hands, before and after.)
M0=$(awk '/flatgrabthrow: explo$|flatgrabthrow: explo /{a=1} /flatgrabthrow: explo_back/{exit} a && /flatkeys: held main misc_explobox/{print $20; exit}' "$L")
M1=$(awk '/flatgrabthrow: explo_back/{a=1} /flatgrabthrow: health/{exit} a && /flatkeys: held main misc_explobox/{print $20; exit}' "$L")
# (the most a held point is off its hand, of both hands: "flatgrab: drags off 67 (1.5 u off the hand) main 67 (1.2 u ...")
gap() { awk -v from="$1" -v to="$2" 'index($0, "flatgrabthrow: " to){exit} index($0, "flatgrabthrow: " from){a=1} a && /flatgrab: drags off [0-9]+ \(.* main [0-9]+ \(/{gsub(/\(/, ""); g=$5 > $12 ? $5 : $12; print g; exit}' "$L"; }
G0=$(gap explo explo_back); G1=$(gap explo_back health)
check $(awk -v a="$M0" -v b="$M1" -v g="$G0" -v h="$G1" 'BEGIN{exit !(a != "" && b != "" && g != "" && h != "" && (a - b) - g - h > 30)}' && echo 1 || echo 0) "explosive box: dragged along backing away (you ${M0:-?} -> ${M1:-?}, the held points off the hands by ${G0:-?}, then ${G1:-?}; its corner ${E0:-?} -> ${E1:-?})"
check $(awk '/flatgrabthrow: explo_back/{a=1} /flatgrabthrow: health/{exit} a && /flat grab: let go of dragged misc_explobox/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "explosive box: H again lets go of it"
check $(awk '/flatgrabthrow: health/{a=1} /flatgrabthrow: rock/{exit} a && /flat grab: took item_health with main hand/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "health box: in the hand as a force grab's catch"
check $(awk '/flatgrabthrow: health/{a=1} /flatgrabthrow: rock/{exit} a && /flatgrab: mode toggle, held off 0 main 1 \(holdPose 0\)/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "health box: no hold-out pose (held in the hand)"
check $(awk '/flatgrabthrow: rock/{a=1} /flatgrabthrow: far/{exit} a && /flat grab: took vr_rock with main hand/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "rock: in the hand as a force grab's catch"
check $(awk '/flatgrabthrow: far/{a=1} a && /flat grab: nothing grabbable in reach/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "reach: a crate 64 units ahead is beyond the reach"
check $(awk '/flatgrabthrow: far/{a=1} a && /flatkeys: held main - .* off - .* grab 0/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "reach: nothing taken"

# 6. flatpush: a dragged crate kept at its grab-time distance ahead of the body (vr_flat_grab_push): walking forward pushes it
#    through the hands, backing away drags it; an explosive box (80 kg) pushed fast is too heavy for that pace and let go of;
#    turning sharply away from a held crate lets go (too steep). (flatkeys 4: $6 the held prop's y, $14 the grab bits, $20 my y.)
K="vr_flatkeys_test 4; wait1"
run push "$BASE; vr_flat_grab_hold 0; \
    echo flatgrabthrow: pgrab; setpos 0 -200 25 28 90 0; noclip 0; wait5; vr_physics_spawn vr_crate 28; wait25; $HD; wait3; $HU; wait30; $K; \
    echo flatgrabthrow: pfwd; +forward; wait21; $K; wait7; $K; -forward; wait10; \
    echo flatgrabthrow: pback; +back; wait35; -back; wait10; $K; $HD; wait3; $HU; wait5; \
    echo flatgrabthrow: pturn; setpos 120 -200 25 28 90 0; noclip 0; wait5; vr_physics_spawn vr_crate 28; wait25; $HD; wait3; $HU; wait30; $K; setpos 120 -200 25 20 190 0; noclip 0; wait5; $K; \
    echo flatgrabthrow: pheavy; setpos -100 -200 25 20 90 0; noclip 0; wait5; vr_physics_spawn misc_explobox 28; wait25; $HD; wait3; $HU; wait30; $K; +speed; +forward; wait20; -forward; -speed; wait5; $K"
L=$S/push.log
seg() { awk -v a="flatgrabthrow: $1" -v b="flatgrabthrow: $2" 'index($0, a) == 1 {f=1; next} b != "flatgrabthrow: " && index($0, b) == 1 {exit} f' "$L"; }
check $(grep -aq 'flatgrabthrow: push done' "$L" && echo 1 || echo 0) "push: run completed"
check $(seg pgrab pfwd | grep -aq 'flat grab: drags vr_crate (40 kg) by its surface with both hands' && echo 1 || echo 0) "push: H drags the crate with both hands"
G=$(seg pgrab pfwd | awk '/flatkeys: held main vr_crate/{print $6 - $20; exit}')
P0=$(seg pgrab pfwd | awk '/flatkeys: held main vr_crate/{print $6; exit}')
W=$(seg pfwd pback | awk '/flatkeys: held main vr_crate/{n++; if(n == 2) {print $6, $6 - $20, $14; exit}}')
set -- $W
# (Over 45: walked for real he goes 68 units in the 28 frames from a stand, the crate 59, lagging his hands' spring by up to
# 0.2 m as he sets off; flown in setpos's noclip it was 68. Before realpush his hull met the crate and it went nowhere.)
check $(awk -v a="$P0" -v b="$1" 'BEGIN{exit !(a != "" && b != "" && (b - a) > 45)}' && echo 1 || echo 0) "push: walking forward pushes the crate ahead (y ${P0:-?} -> ${1:-?})"
check $(awk -v g="$G" -v d="$2" 'BEGIN{exit !(g != "" && d != "" && (g - d) > -14 && (g - d) < 14)}' && echo 1 || echo 0) "push: it stays about its grab distance ahead while walking (${G:-?} -> ${2:-?} units)"
check $([ "$3" = "3" ] && echo 1 || echo 0) "push: both hands stay on it while pushing (grab ${3:-?})"
check $(seg pfwd pback | grep -aq 'lets go\|loses its hold' && echo 0 || echo 1) "push: no hand lets go while pushing"
B1=$(seg pback pturn | awk '/flatkeys: held main vr_crate/{print $6; exit}')
check $(awk -v a="$1" -v b="$B1" 'BEGIN{exit !(a != "" && b != "" && (a - b) > 30)}' && echo 1 || echo 0) "push: backing away still drags it (y ${1:-?} -> ${B1:-?})"
check $(seg pturn pheavy | grep -aq 'propdrag: prop [0-9]*: hand [01] lets go, too steep' && echo 1 || echo 0) "push: turning sharply away lets go (too steep)"
check $(seg pturn pheavy | awk '/flatkeys: held/{n++; if(n == 2 && /grab 0/) f=1} END{exit !f}' && echo 1 || echo 0) "push: no hand holds it after the turn"
check $(seg pheavy | grep -aq 'flat grab: drags misc_explobox (80 kg) by its surface with both hands' && echo 1 || echo 0) "push: H drags the explosive box (80 kg)"
check $(seg pheavy | grep -aq 'propdrag: prop [0-9]*: hand [01] lets go, too heavy for that pace' && echo 1 || echo 0) "push: pushed fast it is too heavy for that pace and let go of"
check $(seg pheavy | awk '/flatkeys: held/{n++; if(n == 2 && /grab 0/) f=1} END{exit !f}' && echo 1 || echo 0) "push: no hand holds the explosive box after"

# 7. flathold3: the drawn hands never leave the wrists. A crate too heavy to follow (Drag Strength 100 N) backed away from until
#    the hold lets go, and a ragdoll held while backing away then left behind: the hold-arm probe (vr_hold_arm_probe) has
#    every frame a hand is drawn on it, the wrist past its arm's reach (0) and the hand pulled in to it at full stretch.
run far "$BASE; vr_flat_grab_hold 0; \
    echo flatgrabthrow: fcrate; setpos 0 -200 25 28 90 0; noclip 0; wait5; vr_physics_spawn vr_crate 28; wait25; $HD; wait3; $HU; wait30; \
    vr_hold_arm_probe 1; vr_flat_grab_drag_force 100; +back; wait90; -back; wait10; vr_hold_arm_probe report; vr_flat_grab_drag_force 4000; \
    echo flatgrabthrow: frag; setpos 200 -200 25 0 90 0; noclip 0; wait5; vr_physics_spawn monster_army 48; wait20; vr_mock_key mouse5 down; wait4; vr_mock_key mouse5 up; wait20; \
    setpos 200 -145 25 22 90 0; noclip 0; wait5; $HD; wait3; $HU; wait25; vr_hold_arm_probe 1; +back; wait60; -back; wait5; setpos 200 -300 25 22 90 0; noclip 0; wait10; vr_hold_arm_probe report"
L=$S/far.log
check $(grep -aq 'flatgrabthrow: far done' "$L" && echo 1 || echo 0) "far: run completed"
check $(seg fcrate frag | grep -aq 'flat grab: drags vr_crate (40 kg) by its surface with both hands' && echo 1 || echo 0) "far: H drags the crate with both hands"
check $(seg fcrate frag | grep -aq 'propdrag: prop [0-9]*: hand [01] lets go' && echo 1 || echo 0) "far: backing away from a crate too heavy to follow lets go"
set -- $(seg fcrate frag | sed -n 's/^holdarm: report \([0-9]*\) frames held, wrist past its arm at most \([0-9.]*\) cm, pulled in to its arm on \([0-9]*\) frames.*/\1 \2 \3/p' | head -1)
check $(awk -v n="$1" -v g="$2" 'BEGIN{exit !(n != "" && n > 10 && g < 0.5)}' && echo 1 || echo 0) "far: crate: the wrists stay on the arms every frame till the let-go (${1:-?} frames, past by at most ${2:-?} cm)"
check $(awk -v p="$3" 'BEGIN{exit !(p != "" && p > 0)}' && echo 1 || echo 0) "far: crate: the hands held at full stretch as it falls behind (pulled in on ${3:-?} frames)"
check $(seg frag | grep -aq 'flat grab: took ragdoll monster_army (active) with both hands' && echo 1 || echo 0) "far: H takes the ragdoll with both hands"
set -- $(seg frag | sed -n 's/^holdarm: report \([0-9]*\) frames held, wrist past its arm at most \([0-9.]*\) cm.*/\1 \2/p' | head -1)
# (Under 1.5 cm, here and in ragpush: since ragpush the limb stays kept where it was taken, past the arm's reach, so the hands are at full stretch on
# every frame (pulled in on all 150), the arm's eased solve up to 0.6-0.8 cm off keepOnArm's reach on one of them.)
check $(awk -v n="$1" -v g="$2" 'BEGIN{exit !(n != "" && n > 10 && g < 1.5)}' && echo 1 || echo 0) "far: ragdoll: the wrists stay on the arms backing away and left behind (${1:-?} frames, past by at most ${2:-?} cm)"

# 8. ragpush: a ragdoll held with H is pushed and dragged as a big prop is (vr_flat_grab_push): a dead grunt (80 kg) walked into
#    stays about as far ahead as it was taken, backing away drags it, the wrists on the arms throughout (vr_hold_arm_probe); a
#    dead ogre (200 kg) run into is too heavy for that pace and let go of (its heft, vr_flat_grab_push_mass: walked for real,
#    slowed to 120 u/s by Drag Slowdown, 60 kg a hand at a walk's pace, let go of ~19 frames in: run 40 frames). (The view pitched down to take hold, level to walk.
#    Every walking run's setpos is followed by `noclip 0`: setpos turns noclip on, and a view walked in noclip flies along
#    its pitch, down through the floor: flatsink, ROUND26.)
#    The ogre dies with the dying stagger off (vr_ragdoll_active_proc_stagger 0): its steps took him 39 to 42 units away
#    before he fell, at some seeds out of H's 1.25 m ("nothing grabbable in reach").
#    Aim above the dropped backpack to grab the body. Keep the landing square to the direction of travel. A sideways fall measures only the component
#    toward the ogre, which can stay below the limit for the entire run. First drag it backwards at speed.
run ragpush "sv_random_seed 5; $BASE; vr_flat_grab_hold 0; \
    echo flatgrabthrow: rgrab; setpos 0 -200 25 0 90 0; noclip 0; wait5; vr_physics_spawn monster_army 56; wait20; vr_test_kill 1; wait150; \
    setpos 0 -104 25 40 90 0; noclip 0; wait5; $HD; wait3; $HU; wait30; setpos 0 -104 25 0 90 0; noclip 0; wait10; $K; vr_hold_arm_probe 1; \
    echo flatgrabthrow: rfwd; +forward; wait28; $K; -forward; wait10; \
    echo flatgrabthrow: rback; +back; wait35; -back; wait10; $K; vr_hold_arm_probe report; $HD; wait3; $HU; wait5; \
    echo flatgrabthrow: rogre; vr_ragdoll_active_proc_stagger 0; setpos -250 -200 25 0 90 0; noclip 0; wait5; vr_physics_spawn monster_ogre 64; wait20; vr_test_kill 1; wait150; \
    setpos -250 -143 25 16 90 0; noclip 0; wait5; $HD; wait3; $HU; wait30; setpos -250 -143 25 0 90 0; noclip 0; wait10; $K; \
    echo flatgrabthrow: roback; +speed; +back; wait32; -back; -speed; wait15; $K; \
    echo flatgrabthrow: rofast; +speed; +forward; wait40; -forward; -speed; wait5; $K"
L=$S/ragpush.log
check $(grep -aq 'flatgrabthrow: ragpush done' "$L" && echo 1 || echo 0) "ragpush: run completed"
check $(seg rgrab rfwd | grep -aq 'flat grab: took ragdoll monster_army (dead) with both hands' && echo 1 || echo 0) "ragpush: H takes the dead grunt with both hands"
G=$(seg rgrab rfwd | awk '/flatkeys: held main monster_army/{print $6 - $20; exit}')
P0=$(seg rgrab rfwd | awk '/flatkeys: held main monster_army/{print $6; exit}')
set -- $(seg rfwd rback | awk '/flatkeys: held main monster_army/{print $6, $6 - $20, $14; exit}')
# (Over 40: walked, not flown in setpos's noclip, he goes 47 units in the 28 frames from a stand; it was 77 in noclip.)
check $(awk -v a="$P0" -v b="$1" 'BEGIN{exit !(a != "" && b != "" && (b - a) > 40)}' && echo 1 || echo 0) "ragpush: walking forward pushes the grunt ahead (y ${P0:-?} -> ${1:-?})"
check $(awk -v g="$G" -v d="$2" 'BEGIN{exit !(g != "" && d != "" && (g - d) > -14 && (g - d) < 14)}' && echo 1 || echo 0) "ragpush: it stays about its grab distance ahead while walking (${G:-?} -> ${2:-?} units)"
check $([ "$3" = "3" ] && echo 1 || echo 0) "ragpush: both hands stay on it while pushing (grab ${3:-?})"
check $(seg rgrab rogre | grep -aq 'lets go\|limb lost\|left behind' && echo 0 || echo 1) "ragpush: no hand lets go pushing or dragging it"
B1=$(seg rback rogre | awk '/flatkeys: held main monster_army/{print $6; exit}')
check $(awk -v a="$1" -v b="$B1" 'BEGIN{exit !(a != "" && b != "" && (a - b) > 30)}' && echo 1 || echo 0) "ragpush: backing away drags it (y ${1:-?} -> ${B1:-?})"
set -- $(seg rback rogre | sed -n 's/^holdarm: report \([0-9]*\) frames held, wrist past its arm at most \([0-9.]*\) cm.*/\1 \2/p' | head -1)
# (Under 2.5 cm here: where H takes the grunt varies run to run, and one run in two or three it takes a limb 50-60 cm past
# the arm's reach; then the arm's eased solve lands up to 2.1 cm past keepOnArm's reach, standing still as much as walking:
# realpush measured 2.03 cm in the 20 frames before the walk. Otherwise under 0.1.)
check $(awk -v n="$1" -v g="$2" 'BEGIN{exit !(n != "" && n > 60 && g < 2.5)}' && echo 1 || echo 0) "ragpush: the wrists stay on the arms pushing and dragging it (${1:-?} frames, past by at most ${2:-?} cm)"
check $(seg rogre roback | grep -aq 'flat grab: took ragdoll monster_ogre (dead) with both hands' && echo 1 || echo 0) "ragpush: H takes the dead ogre with both hands"
ogre_start=$(seg rogre roback | awk '/flatkeys: held main monster_ogre/{print $6; exit}')
check $(seg roback rofast | awk -v y="$ogre_start" '/flatkeys: held main monster_ogre/{if(y != "" && y - $6 > 30 && $14 == 3) ok=1} END{exit !ok}' && echo 1 || echo 0) "ragpush: backing away drags the heavy ogre with both hands"
check $(seg rofast | grep -aq 'ragdoll: [0-9]* part [0-9]*: hand [01] lets go, too heavy for that pace' && echo 1 || echo 0) "ragpush: the ogre run into is too heavy for that pace and let go of"
check $(seg rofast | awk '/flatkeys: held/{if(/grab 0/) f=1} END{exit !f}' && echo 1 || echo 0) "ragpush: no hand holds the ogre after"

# 9. Heavy Drag Slowdown at its default 0.55 (188261adf0): the "push" run's walk again. He walks slower with the crate in his
#    hands, so it goes ahead with him, less far than at full speed, both hands on it.
run slow "$BASE; vr_flat_grab_hold 0; vr_flat_drag_slowdown 0.55; \
    echo flatgrabthrow: sgrab; setpos 0 -200 25 28 90 0; noclip 0; wait5; vr_physics_spawn vr_crate 28; wait25; $HD; wait3; $HU; wait30; $K; \
    echo flatgrabthrow: sfwd; +forward; wait28; $K; -forward; wait5"
L=$S/slow.log
check $(grep -aq 'flatgrabthrow: slow done' "$L" && echo 1 || echo 0) "slow: run completed"
S0=$(seg sgrab sfwd | awk '/flatkeys: held main vr_crate/{print $20; exit}')
set -- $(seg sfwd | awk '/flatkeys: held main vr_crate/{print $20, $14; exit}')
M0=$(L=$S/push.log; seg pgrab pfwd | awk '/flatkeys: held main vr_crate/{print $20; exit}')
M1=$(L=$S/push.log; seg pfwd pback | awk '/flatkeys: held main vr_crate/{n++; if(n == 2) {print $20; exit}}')
check $(awk -v a="$S0" -v b="$1" -v c="$M0" -v d="$M1" 'BEGIN{exit !(a != "" && b != "" && c != "" && d != "" && (b - a) > 10 && (b - a) < 0.6 * (d - c))}' && echo 1 || echo 0) "slow: Heavy Drag Slowdown 0.55 walks him slower with the crate (y ${S0:-?} -> ${1:-?}; without it ${M0:-?} -> ${M1:-?})"
check $([ "$2" = "3" ] && echo 1 || echo 0) "slow: both hands stay on the crate (grab ${2:-?})"

verdict
exit $fail
