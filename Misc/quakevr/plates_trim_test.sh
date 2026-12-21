#!/bin/bash
# Keep the armour mesh during model slot cleanup. Both it and the joint covers must still have IK matrices.
set -eo pipefail
agent=${1:?agent}
kit=${KIT:-C:/OHWorkspace/qvr-kit}
check="give a 100;wait30;vr_player_plates_model_check;vr_player_plates_model_check buffers"
script="vr_player_plates 1;vr_player_plates_morph_time 0;map e1m1;wait60;$check;vr_model_slots keep trim"
script="$script;map e1m2;wait60;$check;vr_model_slots keep 0;vr_hand_reload;wait15;vr_player_plates_model_check buffers;vr_player_plates_model_check end;echo PLATESDONE;quit"
for mode in "-noudp" "-flatscreenmode -noudp"; do
    bash "$kit/run.sh" "$agent" -Clean -ExtraArgs "$mode" -Script "$script" -Timeout 180 -QuitOn PLATESDONE \
        -Filter "ppmodel|model slots:|Error|PLATESDONE" | awk '
        { print }
        /^model slots: .*; [1-9][0-9]* emptied by [1-9]/ { trimmed=1 }
        /^ppmodel: 5 passed, 0 failed/ { posed=1 }
        END { exit !(trimmed && posed) }'
done
echo "plates_trim: 2 passed, 0 failed"
