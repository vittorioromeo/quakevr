#!/bin/bash
# geomodsave_test.sh <agent> -- a save during a crater's frames holds it whole (geomodsave, 2026-12-10;
# vr_blastcarve.cpp VR_GeomodBeforeSave; the self-test's save phases: vr_geomodx_test.cpp saveCase), headless on e1m1,
# one engine run, each case on a fresh map:
#   gold        a rocket's blast carved over its frames (and three queued at once): the pieces' hash, count, boxes;
#               then saved and loaded: the hash read back (a face's three points read back can move a number across
#               bakeHash's rounding: the loads compare with this);
#   frame k     the blast, k = 0..6 server frames, a save: nothing left queued, the live pieces the gold's (the same
#               hash); its load: the crater open, the pieces the gold's loaded; k = 2 and 4 again with
#               vr_geomod_blast_ms 0 (a promote over many frames: its pieces hidden when saved);
#   three       three blasts queued, saved 3 frames in (the first under way, two waiting): all three there, the gold's.
#   hidden      a crater's pieces not shown yet are not solid (a force_retouch links every entity: a clip met a
#               SOLID_BSP with no model, a Host_Error);
#   notice      the Quest's crash: a map loaded behind the "Loading..." notice (vr_loading_notice 2: also on the mock),
#               three rockets fired before the player is in (its spawn_tdeath's force_retouch): no Host_Error, all carved.
#   scorch      a rocket's mark survives a quick promotion, cut and save/load on e1m1.
#   complex     vrstart's first wall, saved on impact and reloaded, compared to the ordinary staged path.
#   dense       compare the final pieces on two larger walls with and without intermediate brush construction.
#   flight      a save before impact leaves the wall intact. A changed roughness must discard the prepared crater.
# Prints PASS/FAIL per check; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomodx_test
FRESH="map e1m1;wait15;god;notarget"
SL="save qvr_geomodsave;load qvr_geomodsave;wait15"
# (vr_blastmat 0: every wall 1x, the craters' size and frames as this test's cases were made for -- e1m1's tech walls are
# metal, 0.5x: geomodkinds)
S="vr_geomod 1;vr_geomod_protect 0;vr_blastmat 0;$FRESH;$T find;$T savego 1;$T savegold 1;$SL;$T savegoldload 1;$FRESH;$T savego 3;$T savegold 3;$SL;$T savegoldload 3"
ids=(); whats=()
mid() { # mid <n> <k> <what> [tag]: queued, k frames, saved and loaded
	local w="" id="$1_$2${4:+_$4}"; [ "$2" -gt 0 ] && w="wait$2;"
	S="$S;$FRESH;$T savego $1;${w}$T savemid $1 $2 $4;save qvr_geomodsave;$T savelive $1 $2 $4"
	S="$S;load qvr_geomodsave;wait15;$T saveload $1 $2 $4"
	ids+=("$id"); whats+=("$3")
}
for k in 0 1 2; do mid 1 $k "frame $k"; done
# Keep the later saves mid-carve even on machines that can finish a rocket in a few ticks.
S="$S;vr_geomod_blast_ms 0.2"
for k in 3 4 5 6; do mid 1 $k "frame $k"; done
S="$S;vr_geomod_blast_ms 0"
mid 1 2 "frame 2, a promote over frames" slow; mid 1 4 "frame 4, a promote over frames" slow
mid 3 3 "three queued"
S="$S;$FRESH;$T savego 1;wait2;$T savehidden" # (vr_geomod_blast_ms still 0: a promote over frames)
S="$S;vr_geomod_blast_ms 1;map vrstart;wait15;impulse 9;vr_loading_notice 2;map vrstart;god;notarget;impulse 9"
S="$S;$T perf triple prejoin;$T perfcheck notice 100;vr_loading_notice 1"
S="$S;sv_random_seed 7;vr_particle_seed 7;vr_map_seed 7;vr_blastmat 1;vr_geomod_lights 0"
S="$S;$FRESH;impulse 9;$T find;$T view 0;wait30;$T blastat 0;wait240;$SL;vr_permdecal_info"
# The first wall starts a multi-brush promotion. Compare a staged reference with a save
# at impact and its reload. The hash includes the server's ordered brushes and carved boxes.
WALL="map vrstart;wait45;god;notarget;impulse 9;$T find 12;$T blastat 0"
S="$S;vr_geomod_protect 1;vr_geomod_lights 1;vr_geomod_blast_ms 0.2;$WALL;wait180;vr_geomod_net hash"
S="$S;vr_geomod_blast_ms 1;$WALL;wait5;save qvr_geomodsave;vr_geomod_net hash;load qvr_geomodsave;wait30;vr_geomod_net hash"
for wall in 5 8; do
    for budget in 0.2 1; do
        S="$S;vr_geomod_blast_ms $budget;map vrstart;wait45;god;notarget;impulse 9;$T find 12;$T blastat $wall;wait180;vr_geomod_net hash"
    done
done
FLIGHT="map vrstart;wait45;god;notarget;impulse 9;$T find 12;$T blastat 8"
S="$S;vr_geomod_roughness 0.6;$FLIGHT;wait2;vr_geomod_net hash;save qvr_geomodsave;vr_geomod_net hash"
S="$S;vr_geomod_roughness 0;wait180;vr_geomod_net hash;vr_geomod_blast_ms 0.2;$FLIGHT;wait180;vr_geomod_net hash"
S="$S;vr_geomod_roughness 0.6;vr_geomod_blast_ms 1;echo geomodx: notice done;toggleconsole;quit"
log=$(bash $KIT/run.sh $AGENT -Script "$S" -Filter "^geomodx|^geomodnet_hash:|^deform|^geomod:|^permdecals:|Host_Error" \
	-QuitOn "geomodx: notice done|^Host_Error:" -Timeout 300 2>&1 | tr -d '\r')
echo "$log" | grep -a "^geomodx: save\|FAIL\|^deform\|^geomod:"
expect_verdict "$log" "geomodx_savegold1" "one blast carved over its frames"
expect_verdict "$log" "geomodx_savegold3" "three blasts carved over their frames"
expect_verdict "$log" "geomodx_savegoldload1" "one blast's crater saved and loaded"
expect_verdict "$log" "geomodx_savegoldload3" "three craters saved and loaded"
for i in "${!ids[@]}"; do
	expect_verdict "$log" "geomodx_savemid${ids[$i]}" "${whats[$i]}: under way when saved"
	expect_verdict "$log" "geomodx_savelive${ids[$i]}" "${whats[$i]}: the save carved it, the pieces of its frames"
	expect_verdict "$log" "geomodx_saveload${ids[$i]}" "${whats[$i]}: loaded whole, the same pieces"
done
expect_verdict "$log" "geomodx_savehidden" "a crater's hidden pieces not solid"
expect_verdict "$log" "geomodx_perf_notice" "blasts before the player is in, behind the loading notice: all carved"
expect_verdict "$log" "geomodx_blastat" "rocket into the original wall"
check $(grep -q "^permdecals: 1 stamps kept (0 on brush models)" <<<"$log" && echo 1 || echo 0) "wall scorch restored after the cut"
mapfile -t hashes < <(grep -aE '^geomodnet_hash: side=server pieces=[1-9][0-9]* boxes=1 hash=' <<<"$log" | sed -E 's/.* hash=([^ ]+).*/\1/')
check $([ "${#hashes[@]}" = 9 ] && [ "${hashes[0]}" = "${hashes[1]}" ] && [ "${hashes[1]}" = "${hashes[2]}" ] && echo 1 || echo 0) \
    "vrstart: saving at impact and loading match the staged crater"
check $([ "${#hashes[@]}" = 9 ] && [ "${hashes[3]}" = "${hashes[4]}" ] && [ "${hashes[5]}" = "${hashes[6]}" ] && echo 1 || echo 0) \
    "vrstart: large craters on walls 5 and 8 match the staged path"
check $([ "$(grep -ac '^geomodnet_hash: side=server pieces=0 boxes=0 ' <<<"$log")" = 2 ] && echo 1 || echo 0) \
    "vrstart: no crater before impact, including after saving"
check $([ "${#hashes[@]}" = 9 ] && [ "${hashes[7]}" != "${hashes[6]}" ] && [ "${hashes[7]}" = "${hashes[8]}" ] && echo 1 || echo 0) \
    "vrstart: changing the crater in flight matches the staged path"
check $(grep -q "^Host_Error:" <<<"$log" && echo 0 || echo 1) "no Host_Error"
verdict
exit $fail
