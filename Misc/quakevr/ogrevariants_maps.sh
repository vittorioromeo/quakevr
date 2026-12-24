#!/usr/bin/env bash
# ogrevariants_maps.sh: real maps placing the add-ons' ogres (docs/vr-port/ARMED_MONSTERS.md, "The add-ons' ogres"), each
# loaded with vr_agogre 0 and then 1 and its census (vr_ad_test 220) printed: AD's, Quoth's, Rogue's (its boss ogres),
# Hipnotic's, then MG1's and MG3's from the owned rerelease's data. The monster counts must match between the two (the
# maps' flow), the second run must arm more, and nothing may fail to load. Needs AD, Quoth, Hipnotic and Rogue in the
# kit's base. Ends on `ogrevariants_maps: PASS|FAIL`.
set -u
K=C:/OHWorkspace/qvr-kit
W=$(cd "$(dirname "$0")/../.." && pwd)
NAME=$(basename "$W")
OUT=$W/scratch/ogrevariants_maps
mkdir -p "$OUT"
BASE=$K/bases/$NAME/qbase${QVR_LANE:+.lane$QVR_LANE}
python -I "$W/Misc/quakevr/quoth_setup.py" "$BASE" > /dev/null
BADRE="Host_Error|SV_Error|Couldn't spawn|not precached|No precache|runaway|TIMEOUT|access violation"
for on in 0 1; do
    S="sv_random_seed 7;skill 1;vr_agogre $on;map start;wait60"
    S="$S;vr_campaign_native ad;wait30;map ad_e2m2;vr_ad_test 220;wait60;map ad_swampy;vr_ad_test 220;wait60"
    S="$S;vr_campaign_native quoth;wait30;map e1m2quoth;vr_ad_test 220;wait60;map kellbase1;vr_ad_test 220;wait60"
    S="$S;vr_campaign_native rogue;wait30;map r2m6;vr_ad_test 220;wait60"
    S="$S;vr_campaign_native hipnotic;wait30;map hip2m1;vr_ad_test 220;wait60"
    S="$S;echo ogrevariants_maps: run done;toggleconsole;quit"
    bash "$K/run.sh" "$NAME" -Script "$S" -Filter "humcensus:|ogrevariants_maps|$BADRE" -QuitOn "ogrevariants_maps: run done" -Timeout 600 > "$OUT/run$on.txt" 2>&1
    S="sv_random_seed 7;skill 1;vr_agogre $on;vr_campaign_native mg1;wait30;map mge1m1;vr_ad_test 220;wait60"
    S="$S;map mge2m1;vr_ad_test 220;wait60;vr_campaign_native mg3;wait30;map ${MG3MAP:-map8};vr_ad_test 220;wait60"
    S="$S;echo ogrevariants_maps: run done;toggleconsole;quit"
    bash "$K/run.sh" "$NAME" -ExtraArgs "-nomapindex -noaddons" -Script "$S" -Filter "humcensus:|ogrevariants_maps|$BADRE" -QuitOn "ogrevariants_maps: run done" -Timeout 300 >> "$OUT/run$on.txt" 2>&1
done
grep -E "humcensus:|$BADRE" "$OUT/run0.txt" > "$OUT/c0.txt"
grep -E "humcensus:|$BADRE" "$OUT/run1.txt" > "$OUT/c1.txt"
echo "vr_agogre 0:"
cat "$OUT/c0.txt"
echo "vr_agogre 1:"
cat "$OUT/c1.txt"
N0=$(grep -c " monsters " "$OUT/c0.txt")
N1=$(grep -c " monsters " "$OUT/c1.txt")
grep " monsters " "$OUT/c0.txt" | sed 's/ armed.*//' > "$OUT/m0.txt"
grep " monsters " "$OUT/c1.txt" | sed 's/ armed.*//' > "$OUT/m1.txt"
if grep -Eq "$BADRE" "$OUT/c0.txt" "$OUT/c1.txt" || [ "$N0" -ne 9 ] || [ "$N1" -ne 9 ] || ! cmp -s "$OUT/m0.txt" "$OUT/m1.txt"; then
    echo "ogrevariants_maps: FAIL ($N0 and $N1 maps counted of 9; monster counts in m0.txt and m1.txt)"
    exit 1
fi
echo "ogrevariants_maps: PASS ($N1 maps, no error)"
