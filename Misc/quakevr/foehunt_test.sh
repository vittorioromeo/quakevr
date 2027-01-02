#!/bin/bash
# Live spawn in DM1 after the hunt's three-second stationary fallback kicks in.
# vr_physics_spawn runs the toolgun's spawn path. DM1 has no other monsters,
# so vr_test_hurt can only select this grunt. Probe before loading any save.
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
S="developer 1;skill 0;vr_foeai 1;vr_test_spawn_facing 1"
for hunt in 1 0; do
    for brush in 0 1; do
        S="$S;tune vr_foeai_hunt $hunt;map dm1;wait60;god;setpos 434 1234 -120 0 -115 0"
        if [ "$brush" = 1 ]; then
            S="$S;vr_brush_box 132 992 -144 196 1344 -16"
        fi
        S="$S;wait220;vr_physics_spawn monster_vr_grunt 190 0 29;wait100;vr_test_hurt 12;wait10"
    done
done
F='^test hurt:|^brush [0-9]+: slot|^vr_physics_spawn:|^foehunt done'
log=$(bash "$KIT/run.sh" "$AGENT" -NoDraw -ExtraArgs "-flatscreenmode" -Timeout 180 \
      -Script "$S;echo foehunt done;quit" -Filter "$F" 2>&1)
echo "$log"
check "$(grep -acE '^brush [0-9]+: slot' <<<"$log" | grep -qx 2 && echo 1 || echo 0)" "both walls placed"
n=0
for hunt in 1 0; do
    for brush in 0 1; do
        n=$((n + 1))
        line=$(grep -a '^test hurt:' <<<"$log" | sed -n "${n}p")
        check "$(grep -q 'monster_army 12 damage, health 30 -> 18,' <<<"$line" && echo 1 || echo 0)" \
              "hunt $hunt, brush $brush, spawned grunt takes damage"
    done
done
verdict
exit "$fail"
