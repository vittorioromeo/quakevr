#!/bin/bash
# msgto_test.sh <agent>: a message to one player reaches that player alone (Quake/game/vr_to.h; vr_msgto_test), with two
# players and two free slots on a split screen. Ends on "msgto_test: N passed, M failed".
set -eo pipefail
agent=${1:?agent}
kit=${KIT:-C:/OHWorkspace/qvr-kit}
script="volume 0;bgmvolume 0;deathmatch 0;coop 1;maxplayers 4;map e1m1;wait90;seat_mockpad 0 1;seat_join 0;wait160"
bash "$kit/run.sh" "$agent" -ExtraArgs "-flatscreenmode -noudp" -Script "$script;vr_msgto_test;quit" -Timeout 120 \
    -QuitOn "^msgto_test: [0-9]+ passed" -Filter "^msgto_test|Host_Error|Sys_Error" | awk '
    /^msgto_test|rror/ { print }
    /^msgto_test: 2 players, 2 slots/ { players=1 }
    /^msgto_test: [0-9]+ passed, 0 failed/ { ok=players }
    END { if (!ok) print "msgto_test: not passed with 2 players and 2 free slots"; exit !ok }'
