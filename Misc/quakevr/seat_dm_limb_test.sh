#!/bin/bash
# Keep the extra local spawn out of mp_dm_limb's axe path. Load with two seats
# already connected, then walk after the bot for the second blow.
set -eu
agent=${1:?agent}
dir=C:/OHWorkspace/qvr-agents/$agent/scratch
mkdir -p "$dir"
log="$dir/seat_dm_limb.log"
script="sv_random_seed 1;developer 1;vr_mock_fast 2;deathmatch 1;maxplayers 4;map vrtesthall;wait100"
script+=";seat_mockpad 0 1;seat_join 0;wait160;vr_scenario mp_dm_limb;wait240"
# The second local player occupies slot 2. BotConnect takes the highest free slot (4).
script+=";+forward;wait18;-forward;wait30;echo LIMB_BEGIN;edict 2;edict 4"
script+=";+attack;wait3;-attack;wait60;edict 2;edict 4"
script+=";+forward;wait38;-forward;wait20;+attack;wait3;-attack;wait240;edict 2;edict 4;echo LIMB_END;quit"
bash C:/OHWorkspace/qvr-kit/run.sh "$agent" -Clean -ExtraArgs "-flatscreenmode -loopbackonly" \
    -Script "$script" -Timeout 120 -Filter '^LIMB_|^health |telefragged|ax-murdered|bot respawned|seat_join_publish|Host_Error|Sys_Error' > "$log" 2>&1
awk '
    /seat_join_publish: seat=1 slot=1/ { joined=1 }
    /telefragged/ { bad=1 }
    /^LIMB_BEGIN/ { active=1 }
    active && /^health / { hp[++n]=$2 }
    active && /was ax-murdered by player/ { kill=1 }
    active && kill && /the bot respawned/ { respawn=1 }
    /^LIMB_END/ { active=0; done=1 }
    END {
        ok=joined && !bad && done && respawn && n==6 &&
            hp[1]==100 && hp[2]==100 && hp[3]==100 && hp[4]>0 && hp[4]<hp[2] &&
            hp[5]==100 && hp[6]==100
        print "seat_dm_limb:", (ok ? "PASS" : "FAIL"), "player 2", hp[1], hp[3], hp[5], "bot", hp[2], hp[4], hp[6]
        exit !ok
    }' "$log" || { tail -40 "$log"; exit 1; }
