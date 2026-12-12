#!/bin/bash
# geomodwater_test.sh <agent> [--shots] -- the carved world's floods (geomodwater; vr_geomod_water.cpp, DEFORMATION.md
# "Path 3", floods), headless, one engine run of the self-test's phases (vr_geomodwater_test, vr_geomodwater_test.cpp):
#   e1m1  blast water 2, settle: a wall under the water's surface blasted (a real crater: two blasts, room for him -- the
#         wall is metal, one's crater is 40 across its middle where it was 72); once the flood has risen, the
#         crater's carved points under the surface are water, those over it air, its surface's polygons made;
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
# The multiplayer half (a remote client's flood the host's): mp_test.py geomodwater.
# --shots: e1m2's pool wall before, rising and settled, flatscreen (scratch/geomodwater_shots.png).
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomodwater_test
log=$(bash $KIT/run.sh $AGENT -Script "vr_geomod 1;map e1m1;wait15;god;notarget;$T blast water 2;$T settle;$T meshcheck;$T swim;$T swimcheck;\
save geomodwater_t;wait5;load geomodwater_t;wait15;$T loadcheck;$T meshcheck;$T dry;$T drycheck;\
$T blast slime 2;$T settle;$T swim;$T swimcheck;$T hurt;$T hurtcheck;\
$T blast slime edge;$T settle;$T meshcheck;\
map e2m1;wait15;god;notarget;$T busy;$T blast water floor;$T settle;$T meshcheck;$T floorcheck;\
map vrgeomodwater;wait15;god;notarget;$T blast water sunk;$T settle;$T meshcheck;$T floorcheck;\
$T blast water flush;$T settle;$T meshcheck;$T floorcheck;\
vr_geomod_protect 0;map e1m1;wait15;god;notarget;$T blast water lip;$T lipcheck;toggleconsole;quit" \
	-Filter "^geomodwater" -QuitOn "geomodwater_lipcheck: \d+ passed" -Timeout 300 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodwater: \|FAIL"
for p in busy blast settle meshcheck swim swimcheck loadcheck dry drycheck hurt hurtcheck floorcheck lipcheck; do
	expect_verdict "$log" "geomodwater_$p" "vr_geomodwater_test $p (the last)"
done
# (blast, settle, swim and swimcheck run twice, water then slime; then a lower room breached: every verdict 0 failed)
bad=$(grep -aEc "^geomodwater_[a-z]+: [0-9]+ passed, [1-9][0-9]* failed" <<<"$log")
check $([ "$bad" = "0" ] && echo 1 || echo 0) "every phase's verdict 0 failed ($bad not)"
if [ "$2" = "--shots" ]; then
	bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode -Script "vr_geomod 1;map e1m2;wait15;god;notarget;r_fullbright 1;fov 110;\
$T blast water 0;$T view -60 64;wait20;screenshot;$T blast water 1;$T view -60 64;wait14;screenshot;wait90;$T settle;screenshot;\
toggleconsole;quit" -Out geomodwater_shots.png -Clean -Filter "^geomodwater_settle" -QuitOn "geomodwater_settle: \d+ passed" \
		-Timeout 200 2>&1 | tr -d '\r' | grep -a "composed\|FAIL"
fi
verdict
exit $fail
