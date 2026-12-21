#!/bin/bash
# highlights_keep_test.sh <agent>: one highlight log takes the mark key's marks through a death, a save loaded, a map
# change, a restart and a map of another campaign (flat play), with OBS (mocked) recording and vr_highlights_auto on.
KIT=C:/OHWorkspace/qvr-kit
AGENT=${1:-setuppics}
MARK="vr_mock_key y;wait10"
S="vr_obs_mock_dir $KIT/scratch/obsmock;vr_obs_mock 1;vr_takes_replay 0;vr_highlights_auto 1;bind y vr_highlight_mark"
S="$S;map e1m1;wait60;vr_take;wait100;$MARK;save hlkeep;wait20;kill;wait60;$MARK;load hlkeep;wait80;$MARK"
S="$S;changelevel e1m2;wait80;$MARK;restart;wait80;$MARK;map hip1m1;wait150;$MARK;vr_take;wait120;quit"
OUT=$(bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode -Script "$S" -Filter "^highlights:|^takes:" -Timeout 110)
echo "$OUT"
MARKS=$(echo "$OUT" | grep -c "highlights: mark at")
LOGS=$(echo "$OUT" | grep -c "highlights: logging")
if [ "$MARKS" = 6 ] && [ "$LOGS" = 1 ]; then echo "highlights_keep_test: 1 passed, 0 failed"; else echo "highlights_keep_test: 0 passed, 1 failed: $MARKS marks of 6, $LOGS logs of 1"; fi
