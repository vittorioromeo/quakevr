#!/bin/bash
# geomodwater_test.sh <agent> [--shots] -- the carved world's floods (geomodwater; vr_geomod_water.cpp, DEFORMATION.md
# "Path 3", floods), headless, one engine run of the self-test's phases (vr_geomodwater_test, vr_geomodwater_test.cpp):
#   e1m1  blast water 2, settle: a wall under the water's surface blasted (a real crater: two blasts, room for him -- the
#         wall is metal, one's crater is 40 across its middle where it was 72); once the flood has risen, the
#         crater's carved points under the surface are water, those over it air, its surface's polygons made;
#         volume (on before the blast): the caustics' volume, filled only where the rising surface passed, holds at
#         each of its updates what all of it filled anew holds;
#         swim, swimcheck: the player in the crater under the surface swims (waterlevel 2+, watertype water);
#         a save and its load: loadcheck: the same flood (its hash), settled, a point under the surface still water;
#         dry, drycheck: a wall with no liquid near blasted: the floods as they were;
#         blast slime 2, settle, swim, swimcheck, hurt, hurtcheck: a slime pool's wall (two blasts: room for him),
#         flooded with slime, he swims in it and (god mode off) it hurts him;
#         blast slime edge, settle, meshcheck: a slime pool's edge hit from above through the floor (his 2026-12-10
#         shot); meshcheck (after the water's settle and its load too): the liquids' wave mesh holds the flood's
#         surface as the pool's own (texture coordinates its template's, no shore left at the gone wall, a shore at
#         the crater's, the flood's models left out), a surface over all the crater's liquid, no carved point dry.
#         (protection on, the default; the water wall is in no zone since geomodprotect2)
#   e2m1  busy (questbugs: every worker of the pool kept busy, as the Quest's after a blast on ad_tears: the flood comes
#         anyway), blast water floor, settle, meshcheck, floorcheck (geomodwater3, his 2026-12-11 note): the walkway over the
#         pool shot from where he stood (it sinks 8 into the water: the water under it ends at its underside); the
#         crater fills to the pool's own surface, drawn as the pool's, over all of the hole.
#   vrgeomodwater (make_vrgeomodwater_map.py) blast water sunk (the same, on a slab sunk 8 into its pool) and blast
#         water flush (a slab whose underside is the water's top: nothing to fill, the water's surface drawn in the hole).
#   e1m1  blast water lip, lipcheck (vr_geomod_protect 0: a tunnel through to the lower room, which a zone's core never
#         lets open): the flood held at the lip.
#   lightcheck (geoflood m2): the floods' light the pool's beside them, no step between two floods, the pool's own rim
#         where the wall went no darker (water::floodLightCheck) -- the hall's many craters (below), vrgeomodwater's
#         trough (40 wide) and its pool lit from one end, e1m1's slime (no lightmap: `lightcheck unlit`).
# The multiplayer half (a remote client's flood the host's): mp_test.py geomodwater.
# e1m2: the breach's cell centres lie on a seam between original brushes. Water reaches the whole crater.
# --shots: the same pool wall before, rising and settled, flatscreen (scratch/geomodwater_shots.png).
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomodwater_test
# (lightcheck's craters on vrgeomodwater: the trough's east rim and north end, the lit pool's east rim and both ends)
G=""
for P in "-412 0 0" "-412 40 0" "-444 140 0" "492 -100 0" "492 -40 0" "492 30 0" "492 100 0" "424 -140 0" "356 60 0"; do
	G="$G$T carve $P 0 0 1;$T wet;"
done
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomodwater_test diagnostics 1;vr_geomod 1;map e1m1;wait15;god;notarget;$T volume on;$T blast water 2;$T settle;$T volume;$T volume off;$T meshcheck;$T swim;$T swimcheck;\
save geomodwater_t;wait5;load geomodwater_t;wait15;$T loadcheck;$T meshcheck;$T dry;$T drycheck;\
$T blast slime 2;$T settle;$T swim;$T swimcheck;$T hurt;$T hurtcheck;\
$T blast slime edge;$T settle;$T meshcheck;$T edgemore 44 0;$T wet;$T edgemore 30 -44;$T wet;$T lightcheck unlit;\
map e2m1;wait15;god;notarget;$T busy;$T blast water floor;$T settle;$T meshcheck;$T floorcheck;\
map e1m2;wait15;god;notarget;$T blast water 0;$T blast water 1;$T settle;$T wet;\
map vrgeomodwater;wait15;god;notarget;$T blast water sunk;$T settle;$T meshcheck;$T floorcheck;\
$T blast water flush;$T settle;$T meshcheck;$T floorcheck;\
map vrgeomodwater;wait15;god;notarget;$G$T lightcheck;\
vr_geomod_protect 0;map e1m1;wait15;god;notarget;$T blast water lip;$T lipcheck;toggleconsole;quit" \
	-Filter "^geomodwater" -QuitOn "geomodwater_lipcheck: \d+ passed" -Timeout 300 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodwater: \|FAIL"
for p in busy blast settle volume meshcheck swim swimcheck loadcheck dry drycheck hurt hurtcheck floorcheck lipcheck edgemore wet lightcheck; do
	expect_verdict "$log" "geomodwater_$p" "vr_geomodwater_test $p (the last)"
done
# geoflood (his 2026-12-13 picture: the test hall's pool, the first crater at the rim filled, those cut on beyond it
# dry): many craters, in three orders -- rockets on the floor at the rim, outward from it, along it, down into the
# first, and a drill's tunnel off it (r1..r8, d1..d3; `wet` after every one: each carved point joined to the pool
# under its surface is water; `any`: a crater away from the pool, nothing joined yet). The first order's save loaded:
# the same floods.
C="$T carve"; W="$T wet"
r1="$C 212 -256 0 0 0 1;$W"; r2="$C 180 -256 0 0 0 1;$W"; r3="$C 150 -256 0 0 0 1;$W"; r4="$C 212 -216 0 0 0 1;$W"
r5="$C 212 -176 0 0 0 1;$W"; r6="$C 196 -256 -30 0 0 1;$W"; r7="$C 120 -256 0 0 0 1;$W"; r8="$C 160 -216 0 0 0 1;$W"
d1="$T bore 212 -300 -30 0 1 0 14;$W"; d2="$T bore 212 -320 -30 0 1 0 14;$W"; d3="$T bore 212 -340 -30 0 1 0 14;$W"
many() { # <name> <wet verdicts expected> <steps>
	local mlog bad n
	mlog=$(bash $KIT/run.sh $AGENT -Script "vr_geomodwater_test diagnostics 1;vr_geomod 1;map vrtesthall;wait15;god;notarget;$3;echo geoflood: many done;toggleconsole;quit" \
		-Filter "^geomodwater|^geoflood" -QuitOn "geoflood: many done" -Timeout 300 2>&1 | tr -d '\r')
	echo "$mlog" | grep -a "FAIL" | cut -c1-200
	echo "$mlog" | grep -a "^geomodwater: wet carve" | tail -1 | cut -c1-200
	echo "$mlog" | grep -a "^geomodwater: light" | cut -c1-330
	lit=$((lit + $(grep -aEc "^geomodwater_lightcheck: [0-9]+ passed, 0 failed" <<<"$mlog")))
	n=$(grep -aEc "^geomodwater_wet: [0-9]+ passed, 0 failed" <<<"$mlog")
	bad=$(grep -aEc "^geomodwater_[a-z]+: [0-9]+ passed, [1-9][0-9]* failed" <<<"$mlog")
	check $([ "$n" = "$2" ] && [ "$bad" = "0" ] && echo 1 || echo 0) "many craters, $1: wet after every carve ($n of $2, $bad verdicts failed)"
}
lit=0
many "from the rim outward, a tunnel, its save loaded" 12 "$r1;$r2;$r3;$r4;$r5;$r6;$r7;$r8;$T lightcheck;$d1;$d2;$d3;save geoflood_t;wait5;load geoflood_t;wait15;$W loaded;$T lightcheck"
check $([ "$lit" = "2" ] && echo 1 || echo 0) "many craters: the floods lit as the pool, before the save and loaded ($lit of 2 lightchecks passed)"
many "toward the rim (dry until joined)" 11 "$r7 any;$r3 any;$r2 any;$r1;$r6;$r8;$r5;$r4;$d3;$d2;$d1"
many "two rim craters joined later" 11 "$r5;$r1;$r8;$r4;$d2;$d1;$d3;$r3;$r7;$r2;$r6"
# fluidreact (his fluidbug4, 2026-12-17): start's wall between the water and the lava rooms shot from where he stood
# (look: a rocket's blast along his view): obsidian plugs the hole, each liquid kept in its own room at its own level
# (no flood cell of one where the map had the other; kindat), one capped steam burst a reaction (react); the plug
# blasted from the lava's side (carve): sealed again at the new frontier with a fresh burst.
K="$T kindat 680 997 -140 water;$T kindat 760 997 -116 lava"
E="$T look 29.394 129.161 818 857 -10;$T react;$K;$T carve 704 997 -126 1 0 0;$T react;$K"
rlog=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;map start;wait15;god;notarget;$E;echo fluidreact: done;toggleconsole;quit" \
	-Filter "^geomodwater|^fluidreact" -QuitOn "fluidreact: done" -Timeout 300 2>&1 | tr -d '\r')
echo "$rlog" | grep -a "^geomodwater: \(look\|react\)\|FAIL" | cut -c1-240
n=$(grep -aEc "^geomodwater_(look|react|kindat|carve): [0-9]+ passed, 0 failed" <<<"$rlog")
check $([ "$n" = "8" ] && echo 1 || echo 0) "water meets lava (start): obsidian seals them, each kept, the steam capped ($n of 8 verdicts passed)"
# (blast, settle, swim and swimcheck run twice, water then slime; then a lower room breached: every verdict 0 failed)
bad=$(grep -aEc "^geomodwater_[a-z]+: [0-9]+ passed, [1-9][0-9]* failed" <<<"$log")
check $([ "$bad" = "0" ] && echo 1 || echo 0) "every phase's verdict 0 failed ($bad not)"
if [ "$2" = "--shots" ]; then
	bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode -Script "vr_geomodwater_test diagnostics 1;vr_geomod 1;map e1m2;wait15;god;notarget;r_fullbright 1;fov 110;\
$T blast water 0;$T view -60 64;wait20;screenshot;$T blast water 1;$T view -60 64;wait14;screenshot;wait90;$T settle;screenshot;\
toggleconsole;quit" -Out geomodwater_shots.png -Clean -Filter "^geomodwater_settle" -QuitOn "geomodwater_settle: \d+ passed" \
		-Timeout 200 2>&1 | tr -d '\r' | grep -a "composed\|FAIL"
fi
verdict
exit $fail
