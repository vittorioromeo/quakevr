#!/bin/bash
# A slow frame while starting Dwell d1m7 filled the local queue before a reliable send.
# Reproduce it on a bundled map, with both local sockets active and no add-on required.
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
for mode in split mixed; do
    args="-loopbackonly"
    join="vr_coop_flatseat 1"
    if [ "$mode" = split ]; then
        args+=" -flatscreenmode"
        join="seat_mockpad 0 1;seat_join 0"
    fi
    script="coop 1;deathmatch 0;maxplayers 4;map vrdestruct;wait55;$join;wait100;status"
    # Six earlier ticks and a reliable update before the same client read.
    for bytes in 8001 8002 8003 8004 8005 8006; do
        script+=";vr_net_reliable_test 1 $bytes datagram"
    done
    script+=";vr_net_reliable_test 1 24000;wait5"
    # Nearly full in both directions of the queue, on both seats, followed by a fresh signon.
    script+=";vr_net_reliable_test 1 63777 datagram;vr_net_reliable_test 2 63778 datagram"
    script+=";vr_net_reliable_test 1 63779;vr_net_reliable_test 2 63780;wait10"
    script+=";changelevel e1m1;wait120;status;vr_net_reliable_test 1 500;vr_net_reliable_test 2 501;wait10;echo loop_done"
    log=$(bash "$KIT/run.sh" "$AGENT" -ExtraArgs "$args" -Script "$script" -Timeout 90 -QuitOn '^loop_done' \
        -Filter '^mp_reliable:|^players:|^map:|^loop_done|Host_Error|Sys_Error|SV_Error|overflow' 2>&1 | tr -d '\r')
    order=$(awk '/^mp_reliable:/ {printf "%s ", $2}' <<<"$log")
    check $([[ "$order" == "8001 8002 8003 8004 8005 8006 24000 63777 63779 63778 63780 500 501 " ]] && echo 1 || echo 0) \
        "$mode both clients receive the full bursts in order and can send again"
    check $([[ $(grep -c '^players: *2 active' <<<"$log") == 2 ]] && grep -q '^map: *e1m1' <<<"$log" &&
        grep -q '^loop_done' <<<"$log" && ! grep -Eq 'Host_Error|Sys_Error|SV_Error|overflow' <<<"$log" && echo 1 || echo 0) \
        "$mode both seats make the level change without an overflow"
    if [ "$fail" != 0 ]; then echo "$log"; fi
done
verdict
exit "$fail"
