#!/bin/bash
# achievements_test.sh <agent>: Quake's Steam achievements (Quake/game/vr_achieve.h; vr_achievements_test), and that a
# scripted run never contacts Steam: refused as one nobody plays, before -nosteamapi (always given here) is even looked at.
# Ends on "achievements_test: N passed, M failed", then the client's list with nothing sent.
set -eo pipefail
agent=${1:?agent}
kit=${KIT:-C:/OHWorkspace/qvr-kit}
# (vr_startgame: quake.rc's last command, where a start decides about Steam; the kit's script quits before it)
script="volume 0;bgmvolume 0;vr_startgame;maxplayers 1;deathmatch 0;coop 0;skill 3;map e1m1;wait90"
bash "$kit/run.sh" "$agent" -ExtraArgs "-nosteamapi -nostartmap" -Script "$script;vr_achievements_test;wait30;vr_achievements;quit" \
    -Timeout 120 -QuitOn "ACH_PACIFIST x" -Filter "^achievements|^  ACH_|Steam|Host_Error|Sys_Error" | awk '
    /achievements|ACH_|Steam|rror/ { print }
    /achievements_test: [0-9]+ passed, 0 failed/ { ok=1 }
    /achievements: 2 this session; Steam not connected/ && !/-nosteamapi|not checked yet/ { refused=1 }
    /ACH_FIND_SECRET x1: not sent/ { secret=1 }
    /ACH_PACIFIST x1: not sent/ { pacifist=1 }
    /Steam: connected|sent to Steam/ { contacted=1 }
    END {
        good = ok && refused && secret && pacifist && !contacted
        print good ? "achievements_test.sh: passed" : "achievements_test.sh: FAILED"
        exit !good
    }'
