# adhead (2026-12-04): the armed Death Guard and Crossbow Knight beheaded before the player (vr_ad_test 237, 238): their
# heads AD's own (h_dguard, h_dcrossbow), not the knight's. Prints "adheadpair: N passed, M failed", then a screenshot of
# the two bodies and their heads ($1 the image, adhead.png).
set -u
K=C:/OHWorkspace/qvr-kit
W=$(cd "$(dirname "$0")/../.." && pwd)
NAME=$(basename "$W")
OUT=${1:-adhead.png}
S="sv_random_seed 7;vr_campaign_native ad;wait30;map vrtesthall;wait60;god;notarget;vr_agrunt_parry 0;vr_ad_test 237;wait20;vr_ad_test 238"
S="$S;wait6;screenshot;wait40;screenshot;vr_agrunt_parry 1;echo adhead_shots: done;toggleconsole;quit"
bash "$K/run.sh" "$NAME" -Clean -Script "$S" -Filter "adheadpair|decaptest|adhead_shots|Host_Error|SV_Error|PR_|precache" -QuitOn "adhead_shots: done" -Out "$OUT" -Timeout 240
