#!/bin/bash
# Run the same view probe as mp_seat_matrix and mp_seat_matrix_listen.
set -eu
agent=${1:?agent}
dir=C:/OHWorkspace/qvr-agents/$agent/scratch
mkdir -p "$dir"
probe() {
    local log="$dir/seat_matrix_$1.log"
    shift
    local expected="$1" script="$2"
    shift 2
    bash C:/OHWorkspace/qvr-kit/run.sh "$agent" "$@" -Script "volume 0;bgmvolume 0;$script" \
        -QuitOn "$expected" -Timeout 120 -Filter "^seat_matrix: |^seat_test: |seat_join|Host_Error|Sys_Error" > "$log" 2>&1 || { tail "$log"; exit 1; }
    grep -aE "^$expected" "$log" || { tail "$log"; exit 1; }
}
probe reset 'seat_test: [0-9]+ passed, 0 failed' 'vr_seat_test'
solo='seat_matrix: ok mask=1 views=1 self=1 local=0 remote=0 net=0'
probe headset "$solo" 'map e1m1;wait120;vr_seat_matrix'
probe desktop "$solo" 'map e1m1;wait120;vr_seat_matrix' -ExtraArgs "-flatscreenmode -noudp"
probe split 'seat_matrix: ok mask=3 views=2 self=2 local=2 remote=0 net=0 noclip=1' \
    'developer 1;deathmatch 0;coop 1;maxplayers 4;map e1m1;wait90;seat_mockpad 0 1;seat_join 0;wait160;noclip 1;wait30;vr_seat_matrix' -ExtraArgs "-flatscreenmode -noudp"
probe four 'seat_matrix: ok mask=15 views=4 self=4 local=12 remote=0 net=0' \
    'developer 1;deathmatch 0;coop 1;maxplayers 4;map e1m1;wait90;seat_mockpad 0 1;seat_mockpad 1 1;seat_mockpad 2 1;seat_join 0;wait100;seat_join 1;wait100;seat_join 2;wait180;vr_seat_matrix' -ExtraArgs "-flatscreenmode -noudp"
for seat in 1 2 3; do
    grep -aF "seat_join_publish: seat=$seat slot=$seat measured=1 selected=$seat" "$dir/seat_matrix_four.log"
done
