#!/bin/bash
# Watch the off-hand shotgun on a bot firing two guns. vr_dm_test 10's normal checks only
# inspect the attack cooldowns, which kept working even when the flash was stuck on frame 1.
set -eo pipefail
agent=${1:?agent}
script="developer 1;sv_random_seed 7;vr_scenario mp_dm_passive;wait65;vr_bot_freeze 0;vr_dm_test_who 1;vr_dm_test 10"
for i in {1..30}; do
    script="$script;vr_mp_avatars;wait5"
done
bash C:/OHWorkspace/qvr-kit/run.sh "$agent" -ExtraArgs "-noudp" -Script "$script;toggleconsole;quit" \
    -Filter "mp_gun: ent=4 side=0|dmtest:|ERROR|CRASH" | awk '
    /dmtest: PASS its AI fires both guns/ { fired = 1 }
    /mp_gun: ent=4 side=0/ { shotgun = /model=progs\/v_shot.mdl/ }
    shotgun && / frame=[0-9]+/ {
        sub(/^.* frame=/, "")
        frame = $1 + 0
        if (frame == nextFrame + 1) nextFrame++
        if (nextFrame == 6 && frame == 0) idle = 1
        shotgun = 0
    }
    /dmtest: FAIL|ERROR|CRASH/ { print; bad = 1 }
    END {
        ok = fired && idle && !bad
        print "bot_shot_test: both fired", fired+0, "last frame", nextFrame, "idle again", idle+0
        print "bot_shot_test:", ok ? "1 passed, 0 failed" : "0 passed, 1 failed"
        exit !ok
    }'
