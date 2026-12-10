#!/bin/bash
# geomodvoid_test.sh <agent> [--shot] -- digging never reaches the void (geomodvoid, 2026-12-10; vr_geomod.cpp mapBox,
# outsidePieces: a carve region's part outside the map's box is bedrock; the self-test's dig and edge phases,
# vr_geomodx_test.cpp digCase), headless, vr_geomod 1, each case on a fresh map:
#   e1m1 dig px nx py ny up down  blasts one after another at the bottom of the same hole, straight along the axis,
#               from the wall (floor, ceiling) facing that way nearest the map's edge, until it stops deepening: no
#               line down it leaves the map, nor a player's box; it ends on drawn bedrock (the rock texture);
#   e1m1 edge   a region promoted across the map's +x edge: every point past the edge solid, every piece past it
#               bedrock; blasts at the edge cut nothing past it, a line through them stops at the edge;
#   vrstart edge, dig down loose, dig px loose  the same on the hub (its sealing box the bounds; a dig there breaks
#               into the open air or uses the map's room for brushes first: the containment checks alone);
#   --shot      the deepest e1m1 dig (nx) seen from 128 short of its end, fullbright (the tunnel is dark; the
#               blasts' smoke gone): scratch/geomodvoid_dig.png -- its end the rock texture.
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomodx_test
FRESH="wait15;god;notarget;vr_geomod 1;vr_geomod_protect 0" # (geomodprotect off: the dig ends on bedrock, not a core)
S=""
ids=()
for d in px nx py ny up down; do S="${S}map e1m1;$FRESH;$T dig $d;"; ids+=("dig_$d"); done
S="${S}map e1m1;$FRESH;$T edge;"
S="${S}map vrstart;$FRESH;$T edge;map vrstart;$FRESH;$T dig down loose;map vrstart;$FRESH;$T dig px loose;"
OUT=()
QUITON=(-QuitOn "geomodx_dig_px_loose: \d+ passed")
if [ "$2" = "--shot" ]; then
	S="${S}map e1m1;$FRESH;$T dig nx;$T digview;r_fullbright 1;wait400;screenshot;r_fullbright 0;"
	OUT=(-Out geomodvoid_dig.png -Clean)
	QUITON=() # (the script quits after the screenshot)
fi
log=$(bash $KIT/run.sh $AGENT -Script "${S}wait5;toggleconsole;quit" "${OUT[@]}" \
	-Filter "^geomodx|^geomod:" "${QUITON[@]}" -Timeout 600 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodx: \|FAIL\|^geomod:"
for id in "${ids[@]}"; do
	expect_verdict "$log" "geomodx_$id" "e1m1 $id"
done
v=$(grep -aE "geomodx_edge: [0-9]+ passed" <<<"$log")
check $([ "$(grep -c ", 0 failed" <<<"$v")" = 2 ] && echo 1 || echo 0) "e1m1 and vrstart edge ($(tr '\n' ' ' <<<"$v"))"
for id in dig_down_loose dig_px_loose; do
	expect_verdict "$log" "geomodx_$id" "vrstart $id"
done
verdict
exit $fail
