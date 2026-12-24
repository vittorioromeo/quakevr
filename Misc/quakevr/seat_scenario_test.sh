#!/bin/bash
# Keep all four seats when changing maps and bot counts, including the arena
# where the old start put every co-op player inside the raised pad.
set -eu
agent=${1:?agent}
dir=C:/OHWorkspace/qvr-agents/$agent/scratch
mkdir -p "$dir"
log="$dir/seat_scenario.log"
script="sv_random_seed 1;developer 1;vr_mock_fast 2;deathmatch 1;maxplayers 4;map vrtesthall;wait100"
for pad in 0 1 2; do
    script+=";seat_mockpad $pad 1;seat_join $pad;wait120"
done
for scene in mp_dm_clothes mp_dm_laydown mp_net_foundry arena_fallen_flat; do
    script+=";vr_scenario $scene;wait100;seat_status;edict 1;edict 2;edict 3;edict 4"
    if [ "$scene" = mp_dm_laydown ]; then script+=";edict 5"; fi
done
bash C:/OHWorkspace/qvr-kit/run.sh "$agent" -Clean -ExtraArgs "-flatscreenmode -loopbackonly" \
    -Script "$script;quit" -Timeout 180 -Filter '^SCN|^seat |^origin |telefragged|Host_Error|Sys_Error' > "$log" 2>&1
awk -F'|' '
    BEGIN {
        bots["mp_dm_clothes"]=3
        bots["mp_dm_laydown"]=1
        bots["mp_net_foundry"]=0
        bots["arena_fallen_flat"]=2
    }
    /telefragged|Host_Error|Sys_Error/ { bad=1 }
    /^SCNMP/ {
        if (scene) finish()
        scene=$2
        if (!(scene in bots) || seen[scene]++ || $4 != (4+bots[scene]) " slots" ||
            index($6, bots[scene] " of " bots[scene] " bots ") != 1) bad=1
    }
    /^seat [1-4]: plays .*connected, signon 4, slot [0-3] / { seats++ }
    /^origin / {
        gsub(/[^0-9. -]/, "", $0)
        split($0, xyz, " ")
        for (i=1; i<=n; ++i)
            if (abs(x[i]-xyz[1])<32 && abs(y[i]-xyz[2])<32 && abs(z[i]-xyz[3])<56) bad=1
        x[++n]=xyz[1]; y[n]=xyz[2]; z[n]=xyz[3]
    }
    function finish() {
        if (!scene || seats!=4 || n!=(scene=="mp_dm_laydown" ? 5 : 4)) bad=1
        scene=""; n=seats=0; done++
    }
    function abs(a) { return a<0 ? -a : a }
    END {
        finish()
        print "seat_scenario:", (!bad && done==4 ? "PASS" : "FAIL"), done, "maps with four local players"
        exit (bad || done!=4)
    }' "$log" || { tail -100 "$log"; exit 1; }
