#!/bin/bash
# toolgun_spawnall_test.sh <agent> -- the toolgun's spawn list made honest (archive/ROUND26.md, "tgspawn"): every entry the panel
# shows as available is made by the spawn tool's path, alone, and checked (vr_toolgun_spawn_test every: "spawnsweep: ok"
# or "spawnsweep: FAIL ..."), in three games: id1's e1m1, Scourge of Armagon's hip1m1, Dissolution of Eternity's r1m1
# (AD's data mounted beside them, as the kit's runs have it). Before e1m1's sweep, AD's four Fire entries (the short and
# tall braziers, the pyre, the long wall torch) made by the toolgun's trigger as a player would, in a non-AD game: each
# spawned, with its torch light (vr_torch_lights_list "entity N") and its crackle (snd_show 2: fire1.wav on it, from
# its first second), and the sweep's lines for them say "particles" (AD's emitter).
# PASS: each sweep's verdict "spawnsweep: N passed, 0 failed", the AD fires' lines, no Host_Error/SV_Error/"rror" line;
# the summary at the end says PASS.
AGENT=${1:-tgspawn}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
W=C:/OHWorkspace/qvr-agents/$AGENT
mkdir -p $W/scratch
TRIG="vr_mock_button main trigger 1;wait3;vr_mock_button main trigger 0;wait10"
FILTER="STEP|fireparticles:|spawnsweep: (FAIL|ok|[0-9]+ (passed|unavail))|toolgun: spawned|torch light: entity|fire1|Host_Error|SV_Error|rror"
# 1. id1's e1m1: AD's fires by the trigger, then the sweep.
P="map e1m1;wait60;god;notarget;impulse 169;vr_weapon_grip_mode 1;wait10;vr_toolgun_tool 0"
N=0
for e in Short_Brazier Tall_Brazier Flame_Pyre Long_Wall_Torch; do
  Y=$(( 60 + N * 20 )); N=$(( N + 1 ))
  P="$P;setpos 480 -352 90 0 $Y 0;vr_mock_hand main 0.15 1.4 -0.3 25 0 0;wait20;vr_toolgun_select AD ${e//_/ };wait3;echo STEP $e;$TRIG"
done
P="$P;wait60;echo STEP lights;vr_torch_lights_list;vr_fire_particles_stats;snd_show 2;wait1;snd_show 0;impulse 1;setpos 480 -352 90 0 90 0;wait5;vr_toolgun_spawn_test every"
bash $KIT/run.sh $AGENT -Sound -Script "$P" -Filter "$FILTER" -QuitOn "spawnsweep: [0-9]+ passed" -Timeout 700 > $W/scratch/spawnall_id1.log 2>&1
# 2. Scourge of Armagon, 3. Dissolution of Eternity: the sweep.
for m in ${MAPS:-hip1m1 r1m1}; do
  bash $KIT/run.sh $AGENT -Script "map $m;wait60;god;notarget;vr_toolgun_spawn_test every" -Filter "$FILTER" \
    -QuitOn "spawnsweep: [0-9]+ passed" -Timeout 700 > $W/scratch/spawnall_$m.log 2>&1
done
python "$(dirname "$0")/toolgun_spawnall_check.py" $W/scratch/spawnall_id1.log $W/scratch/spawnall_hip1m1.log $W/scratch/spawnall_r1m1.log
