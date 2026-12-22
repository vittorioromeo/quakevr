#!/bin/bash
# swimpouch_test.sh <agent> -- swimpouch (the player's note 2026-12-11, archive/MELEE_AUDIT_1211.md point 3: the ammo pouch out
# of reach while swimming): with vr_gear_swim_upright the holsters and pouches stay on the real upright belt and chest
# while the drawn body swims tilted (vr_body_swim_tilt). Headset mock, fixed frames.
#   test   vr_gear_swim_test on land: the tilt probed on, off (== the old placement), half, Headset anchor, the ease
#   pool   vrtesthall's pool (x 224..544, y -416..-96, water -128..-8), on and off: land, level (sinking off the bottom),
#          diving (+movedown), the bottom, surfacing (+jump off the bottom, a report every 6 frames to the surface),
#          the surface; each a "gear_swim:" line (each piece of gear's distance from Equipment Anchor Headset's place,
#          the real belt) and a "body_pitch:" line (the tilt, waterlevel, ground)
# Prints "swimpouch_test: N passed, M failed" (the test's checks, and in the pool: on, the ammo pouch within 1.5 units
# of its land distance in every report; off, at least 6 units past it in some, so the measure sees the problem).
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch/swimpouch
mkdir -p "$S"
FILTER="^(gear_swim|body_pitch|vr_gear_swim_test|swimpouch_test)|Host_Error|ENGINE CRASH"
PASS=0
FAIL=0
ok() { if [ "$1" = 1 ]; then PASS=$((PASS + 1)); echo "swimpouch_test: PASS $2"; else FAIL=$((FAIL + 1)); echo "swimpouch_test: FAIL $2"; fi; }

bash $KIT/run.sh $AGENT -QuitOn "vr_gear_swim_test: [0-9]+ passed" -Timeout 200 -Filter "$FILTER" \
    -Script "map vrtesthall; god; notarget; wait90; vr_gear_swim_test" > "$S/test.log" 2>&1
grep -a "FAIL\|Host_Error\|ENGINE CRASH" "$S/test.log"
V=$(grep -a "vr_gear_swim_test: [0-9]* passed" "$S/test.log" | tail -1)
echo "${V:-vr_gear_swim_test: no verdict}"
echo "$V" | grep -q " 0 failed"
ok $((1 - $?)) "vr_gear_swim_test: ${V:-no verdict}"

rep() { echo "vr_body_pitch; vr_gear_swim_report $1"; }
at() { echo "setpos $1; noclip"; }
SURF=""
for i in 1 2 3 4 5 6 7 8 9 10 11 12 13 14; do SURF="$SURF; wait6; $(rep surfacing$i)"; done
POOL="$(rep land); \
$(at '384 -256 -40 0 90 0'); wait60; $(rep level); \
+movedown; wait20; $(rep diving); -movedown; \
$(at '384 -256 -100 0 90 0'); wait150; $(rep bottom); \
+jump$SURF; wait60; $(rep surface); -jump"
for U in 1 0; do
    bash $KIT/run.sh $AGENT -QuitOn "^swimpouch_test: pool$U done" -Timeout 300 -Filter "$FILTER" \
        -Script "map vrtesthall; god; notarget; wait90; vr_gear_swim_upright $U; $POOL; echo swimpouch_test: pool$U done" \
        > "$S/pool$U.log" 2>&1
    grep -a "Host_Error\|ENGINE CRASH" "$S/pool$U.log"
    # (body_pitch: $11 waterlevel, $13 ground. gear_swim: 2 tag, 4 u, 6 a, 8 x, 10 h, then am gr lh rh lu ru ls rs.)
    grep -a "^gear_swim:\|^body_pitch:" "$S/pool$U.log" | awk -v u="$U" '
        $1 == "body_pitch:" { wl = $11; gr = $13 }
        $1 == "gear_swim:" { printf "  %s %-12s wl %s ground %s pitch %5s ignored %5s | ammo %6s grenade %6s lhip %6s rhip %6s lupper %6s rupper %6s\n", u, $2, wl, gr, $6, $8, $12, $14, $16, $18, $20, $22 }'
done
grade() {
    grep -a "^gear_swim:" "$S/pool$1.log" | awk '
        $2 == "land" { land = $12 }
        $2 != "land" { d = $12 - land; if (d > most) most = d; if (-d > most) most = -d; n++ }
        END { printf "%d %.2f %.2f\n", n, land, most }'
}
read -r N1 L1 M1 <<< "$(grade 1)"
read -r N0 L0 M0 <<< "$(grade 0)"
ok "$(awk -v n="$N1" -v m="$M1" 'BEGIN { print (n >= 18 && m <= 1.5) ? 1 : 0 }')" \
    "on: the ammo pouch within 1.5 units of its land distance from the real belt in all $N1 pool reports (most off $M1; land $L1)"
ok "$(awk -v n="$N0" -v m="$M0" 'BEGIN { print (n >= 18 && m >= 6) ? 1 : 0 }')" \
    "off: the old placement, up to $M0 units past its land distance (>= 6: the measure sees the problem)"
echo "swimpouch_test: $PASS passed, $FAIL failed"
[ "$FAIL" = 0 ]
