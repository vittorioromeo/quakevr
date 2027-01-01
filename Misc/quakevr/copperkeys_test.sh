#!/bin/bash
# copperkeys_test.sh <agent> [game...] -- what maps built for Copper ask of our monsters, items, keys and weapons, and of
# Copper's Shub-Niggurath and exits (vr_pickup_test 33 and up, vr_copperkeys_test.cpp), each in a map that needs it:
# Dwell's, Underdark Overbright's, Ancient, and e1m1 and e1m7 (not Copper maps: nothing changed there); `waits` and
# `mgwaits`: what waits for a trigger, with Randomized Enemies, the re-release's first campaign too; `mgbodies` and
# `mg3bodies`: its campaigns' bodies and the count of kills. Six games at once.
# Needs Dwell v2.2 in the test base and the two packages copper_custom_setup.py installs. Ends "copperkeys: N passed, M failed".
AGENT=${1:?agent}
shift
source "$(dirname "$0")/qvrtest.sh"
OUT="$TREE/scratch/copperkeys"; mkdir -p "$OUT"
LANE0=${QVR_LANE:-7}
ONLY=" $* "
games=()
one() { # <game> <lane> <campaign or -> <map>:<test>...
    [ "$ONLY" != "  " ] && [[ "$ONLY" != *" $1 "* ]] && return
    local name=$1 lane=$((LANE0 * 10 + $2)) s="developer 0;sv_random_seed 7;skill 1;coop 0;deathmatch 0;maxplayers 1" c i=0
    # (a scene ends with ck_next: the alias of the next one. A script's own wait would hold the scenes' level changes back.
    # quakevr/*.cfg is git-ignored; the engine's wait is one frame, and only run.sh expands a script's waitN)
    local cfg=$TREE/quakevr/copperkeys_$name.cfg
    echo 'alias w10 "wait;wait;wait;wait;wait;wait;wait;wait;wait;wait"' > "$cfg"
    echo 'alias wait60 "w10;w10;w10;w10;w10;w10"' >> "$cfg"
    if [ "$3" != - ]; then
        s="$s;vr_campaign_native $3;wait60;skill 1"
    else
        python -I "$TREE/Misc/quakevr/copper_custom_setup.py" "$KIT/bases/$AGENT/qbase.lane$lane" > "$OUT/$name.setup.log" 2>&1
    fi
    shift 3
    [ ${#games[@]} = 6 ] && wait
    games+=("$name:$#")
    for c in "$@"; do
        # (Underdark Overbright's end by a level change from its udob1: `map end` is id's)
        local map="map ${c%:*}"; [ "${c%:*}" = end ] && map="map udob1;wait60;changelevel end"
        i=$((i + 1))
        echo "alias ck$i \"$map;wait60;echo copperkeys: map ${c%:*};vr_ruleset_info;god;notarget;alias ck_next ck$((i + 1));vr_pickup_test ${c#*:}\"" >> "$cfg"
    done
    echo "alias ck$((i + 1)) \"echo copperkeys: done\"" >> "$cfg"
    QVR_LANE=$lane bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-nomapindex -noaddons" -Timeout 240 -QuitOn "^copperkeys: done|^Host_Error|ENGINE CRASH" \
        -Script "$s;exec copperkeys_$name.cfg;ck1" \
        -Filter "^copperkeys|Ruleset:|ENGINE CRASH|Host_Error|SV_Error|exit=" > "$OUT/$name.log" 2>&1 &
}
one targets 1 - ancient:33 udob2:36 udob6:36 udob3:37 udob6:41
one stock 2 - e1m1:33 end:35 e1m1:41 e1m7:36
one shub 3 dwell d1m9:34 d2m6:34
one exits 4 dwell d2m8:36 d1end:36
one spawners 5 dwell d1m5:39 d2end:39 dwelldm2:39 d1m4:39 d1m7:40 d1m4:42 d2m4:42 d2m6:42 d1m5:43 d1m1:44 d1m5:44
one waits 7 dwell d1m6:45 d1m3:45 d1m1:45 d1m7:45
one mgwaits 8 mg1 mge1m1:45 mge2m1:45
one ownwaits 9 - e1m1:45
one mgbodies 1 mg1 mge2m1:46 mge5m2:46
one mg3bodies 2 mg3 map8:46 map3:46 map2b:46
one keys 6 dwell d1m1:38 d2m4:38 d2m8:38 d1m9:41 d1m3:41 d2m6:41 d1m5:41 d1m2:41 d1m4:41
wait
for g in "${games[@]}"; do
    log=$OUT/${g%:*}.log
    grep -aE "FAIL|ENGINE CRASH|_Error|TIMEOUT" "$log" | grep -v "^exit=quit-on" | sed "s/^/  ${g%:*}: /"
    n=$(grep -ac "^copperkeys: scene over" "$log")
    bad=$(grep -aE "FAIL|ENGINE CRASH|_Error|TIMEOUT" "$log" | grep -vc "^exit=quit-on")
    ok=$(grep -aoE "^copperkeys: [0-9]+ passed" "$log" | awk '{ s += $2 } END { print s + 0 }')
    check $([ "$n" = "${g#*:}" ] && [ "$bad" = 0 ] && echo 1 || echo 0) "${g%:*}: $n of ${g#*:} scenes, $ok checks passed"
done
verdict; exit $fail
