#!/bin/bash
# Campaign respawn, shared keys for late joiners, and the ammo left on an automatic Ogre's gun.
set -eu
agent=${1:?agent}
scratch=C:/OHWorkspace/qvr-agents/$agent/scratch
mkdir -p "$scratch"
log=$scratch/coop_rules.log
script="developer 1; deathmatch 0; coop 1; maxplayers 4; vr_mp_keep_weapons 1; vr_mp_keep_ammo 1;
vr_mp_min_ammo 1; vr_mp_spawn_health 85; vr_mp_share_keys 1; vr_agogre_ammo 5;
map vrtesthall; wait60; notarget; setpos 0 -200 25 0 90 0; impulse 158; wait25;
give r 1; give n 45; give s 32; give h 15; wait15; kill; wait170;
echo rules_respawn; edict 1; echo rules_after; god; vr_agrunt_test 295; wait2050;
vr_item_objects 0; vr_carry 0; map e1m2; wait60; notarget; god; setpos 880 -300 488 0 90 0;
wait60; echo rules_first; edict 1; seat_fill 2; wait90; echo rules_second; edict 2; wait5; echo rules_done"
bash C:/OHWorkspace/qvr-kit/run.sh "$agent" -ExtraArgs "-flatscreenmode -noudp" -Timeout 300 \
    -QuitOn "rules_done" -Script "${script//$'\n'/ }" \
    -Filter "rules_|^agtest:|^health |^weapon |^ammo_|^items |Host_Error|SV_Error|Sys_Error|ENGINE CRASH" > "$log" 2>&1
awk '
    match($0, /rules_(respawn|after|first|second|done)/) {phase = substr($0, RSTART, RLENGTH)}
    phase == "rules_respawn" {
        if ($1 == "health" && $2 == 85) health = 1
        if ($1 == "weapon" && $2 == 8) gun = 1
        if ($1 == "ammo_nails" && $2 == 45) kept = 1
        if ($1 == "ammo_rockets" && $2 == 4) floor_ok = 1
    }
    /^agtest: test 295 over: [0-9]+ passed, 0 failed/ {ogre = 1}
    $1 == "items" && int($2 / 131072) % 2 {key[phase] = 1}
    END {
        if (phase != "rules_done" || !health || !gun || !kept || !floor_ok || !ogre || !key["rules_first"] || !key["rules_second"]) {
            print "coop_rules: FAIL, see " FILENAME
            exit 1
        }
        print "coop_rules: PASS respawn, ogre loadouts and late-join key"
    }
' "$log"
