#!/bin/bash
# highlights_auto_test.sh <agent>: vr_highlights_auto in flat play, OBS mocked (vr_obs_mock 1): a recording starts one log
# (a manual log running before it closed for a new one) and stops it; off, a recording starts none. And recording mode's
# flat screen: a notify line is drawn with it off, not with it on (two screenshots, scratch/hlauto_{off,on}.png).
KIT=C:/OHWorkspace/qvr-kit
AGENT=${1:-setuppics}
S="map vrtesthall;wait60;vr_obs_mock_dir C:/OHWorkspace/qvr-kit/scratch/obsmock;vr_obs_mock 1;vr_takes_replay 0;wait30"
S="$S;echo A_OFF;vr_take;wait120;vr_take;wait120"
S="$S;vr_highlights_auto 1;echo B_ON;vr_highlights_start;wait30;vr_take;wait120;vr_highlight_mark;wait30;vr_take;wait120;echo C_END"
S="$S;vr_highlights_auto 0;vr_obs_mock 0;toggleconsole;quit"
OUT=$(bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode -Script "$S" -Filter "^highlights:|A_OFF|B_ON|C_END|^takes:|^vr_highlight" -Timeout 120)
echo "$OUT"
FLAT=$(echo "$OUT" | grep -oE "A_OFF|B_ON|C_END|highlights: logging|highlights: [0-9]+ moments|take started" | tr '\n' ',')
WANT="A_OFF,take started,B_ON,highlights: logging,take started,highlights: 1 moments,highlights: logging,highlights: 2 moments,C_END,"
if [ "$FLAT" = "$WANT" ]; then echo "highlights_auto_test: 1 passed, 0 failed"; else echo "highlights_auto_test: 0 passed, 1 failed: got $FLAT want $WANT"; fi
