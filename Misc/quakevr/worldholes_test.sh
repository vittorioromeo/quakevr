#!/bin/bash
# worldholes_test.sh <agent> -- passable spherical holes in world collision (HM1; vr_worldholes.cpp), headless:
#   1. the blast -> registry chain on e1m1: vr_physics_blast's explosion runs T_RadiusDamage, which records the
#      sphere at the blast point with vr_deform_explosion_radius (vr_worldholes_dump: count, centre, radius);
#   2. the gates: vr_worldholes 0 records nothing; a fresh map empties the registry;
#   3. the cap: vr_worldholes_max 1 keeps the first sphere, drops the newer blasts'; at 128 both spheres stay;
#   4. the engine's own collision self-test (vr_worldholes_test): the registry's recording and queries, the
#      footprint selection (the P2 fix), and the crater walk through SV_Move itself -- the player's hull and the
#      bullets' point traces: pierce, determinism, lateral offsets, shallow dents, buried boxes released by At and
#      by Near, genuinely stuck boxes staying stuck.
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
run() { bash $KIT/run.sh $AGENT -Script "$1;toggleconsole;quit" -Filter "^worldholes" 2>&1 | tr -d '\r'; }
# The dump's count values, in order; the n-th dump's sphere-0 fields ("x y z r=").
cnts() { echo "$1" | grep -a "^worldholes dump:" | grep -o "count=[0-9]*" | cut -d= -f2 | tr '\n' ' '; }
sph0() { echo "$1" | grep -a "^worldholes dump: sphere 0 =" | sed -n "${2}p" | sed 's/^worldholes dump: sphere 0 = //'; }
SET="vr_worldholes 1;vr_deform_explosion_radius 96"
B="vr_physics_blast 500 -255 50 1;wait5"

# 1-3. The chain, the gates and the cap (one engine run: each segment reloads e1m1, whose map change empties the
# registry -- the generation guard).
log=$(run "$SET;map e1m1;wait30;vr_worldholes_dump;$B;vr_worldholes_dump;\
vr_worldholes 0;map e1m1;wait30;$B;vr_worldholes_dump;\
vr_worldholes 1;vr_worldholes_max 1;map e1m1;wait30;$B;vr_physics_blast 512 -255 50 1;wait5;vr_physics_blast 524 -255 50 1;wait5;vr_worldholes_dump;\
vr_worldholes_max 128;map e1m1;wait30;$B;vr_physics_blast 512 -255 50 1;wait5;vr_worldholes_dump")
read c1 c2 c3 c4 c5 <<< "$(cnts "$log")"
echo "  counts: fresh $c1, one blast $c2, gated $c3, capped $c4, both $c5"
check "$([ "$c1" = 0 ] && [ "$c2" = 1 ] && echo 1)" "vr_physics_blast's explosion records its sphere (a fresh map: 0, one blast: 1)"
read x y z r <<< "$(sph0 "$log" 1)"; echo "  sphere 0: $x $y $z $r"
check "$(awk -v x="$x" -v y="$y" -v z="$z" -v r="$r" 'BEGIN { print (x == 500 && y == -255 && z == 50 && substr(r, 3) == 96) ? 1 : 0 }')" \
	"the sphere is the blast's point and vr_deform_explosion_radius (500 -255 50 r=96)"
check "$([ "$c3" = 0 ] && echo 1)" "vr_worldholes 0 records nothing (a gated blast on a fresh map: 0)"
read x y z r <<< "$(sph0 "$log" 2)"
check "$([ "$c4" = 1 ] && [ "$x" = 500 ] && [ "$y" = -255 ] && [ "$z" = 50 ] && echo 1)" \
	"vr_worldholes_max 1 caps the registry: the first sphere stays, the newer blasts' are dropped ($c4 of 3)"
check "$([ "$c5" = 2 ] && echo 1)" "at the cap's room both blasts' spheres stay (2)"

# 4. The engine's collision self-test (e1m1, where the player stands).
log=$(run "map e1m1;wait30;vr_worldholes_test;wait5")
echo "$log" | grep -a "no wall found\|wall at" | head -3
expect_verdict "$log" worldholes "the collision self-test (registry, selection, the walk through SV_Move)"
verdict
exit $fail