#!/bin/bash
# Match frame and worn pieces deliberately. Each player's pose must survive the other player's pass.
set -eo pipefail
agent=${1:?agent}
kit=${KIT:-C:/OHWorkspace/qvr-kit}
script="volume 0;bgmvolume 0;deathmatch 0;coop 1;maxplayers 4;vr_player_plates 1;vr_player_plates_morph_time 0"
script="$script;map e1m1;wait45;seat_mockpad 0 1;seat_join 0;wait150;seat 1 give a 100;seat 2 give a 100;wait30"
readback="seat 1 vr_player_plates_model_check buffers;seat 2 vr_player_plates_model_check buffers"
bash "$kit/run.sh" "$agent" -Clean -ExtraArgs "-flatscreenmode -noudp" \
    -Script "$script;seat 2 impulse 2;wait60;$readback;$readback;vr_player_plates_model_check end;echo PLATESDONE;quit" \
    -Timeout 120 -QuitOn "PLATESDONE" -Filter "ppmodel|seat 2 joins|PLATESDONE|Error" | awk '
    BEGIN { n=0 }
    /seat 2 joins/ { joined=1 }
    /^ppmodel buffers/ {
        frame[n]=$3; pieces[n]=$4; plate[n]="p"$5; joint[n]="j"$6; n++
    }
    /^ppmodel: 4 passed, 0 failed/ { poses=1 }
    /PLATESDONE/ { done=1 }
    END {
        plateOK=plate[0]!=plate[1] && plate[0]==plate[2] && plate[1]==plate[3]
        jointOK=joint[0]!=joint[1] && joint[0]==joint[2] && joint[1]==joint[3]
        ok=joined && done && poses && n==4 && frame[0]==frame[3] && pieces[0]==pieces[1] && plateOK && jointOK
        print "plates_seats: samples", n, "poses", poses+0, "plates isolated", plateOK, "joints isolated", jointOK
        print "plates_seats:", ok ? "1 passed, 0 failed" : "0 passed, 1 failed"
        exit !ok
    }'
