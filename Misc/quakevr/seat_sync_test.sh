#!/bin/bash
# seat_sync_test.sh <agent> [parts...] -- splitsync (docs/vr-port/SPLITSCREEN.md section 39; Quake/vr/vr_seatsync.cpp
# vr_seat_sync_test): the other players' state as every seat sees it, headless, fast mode, flatscreen, seat 2 joined by a
# mock pad, maxplayers 4. Parts (default all):
#   wounds  coop e1m1: the two players hurt each other (seat 1 aims at seat 2's chest) and a grunt: every seat draws every
#           player's wounds and the grunt's
#   armour  coop e1m1: armoured grunts gibbed alive, killed and gibbed as corpses: no seat draws their plates after
#   rope    coop vrropes: seat 1 climbs a rope while seat 2 watches: seat 2's copy of him rises as his own body does
#   armfloat  coop e1m1: armoured grunts killed by a leg popped, knocked down then killed or gibbed, beheaded: no seat draws
#           their plates on bones other than the ragdoll they are drawn as, for 18 s (armfloat: his "armour floating")
#   armblast  coop e1m1: seat 1's own rockets and grenades (W_FireRocket, W_FireGrenade) into four armoured grunts until all
#           are dead (direct hits, splash, knockdowns, partial and whole gibs): no seat draws plates the server dropped or
#           off a ragdoll, for 18 s
#   armseat  coop e1m1 (armfloat2: the cause): seat 1 faces two green-suited grunts, seat 2 looks away; one killed by a
#           leg popped, one gibbed: each seat's pass draws only the plates its own relink made (agarmor::strayDraws;
#           before the fix seat 1 drew seat 2's, and past seat 2's count unposed: the suit standing where it died)
#   armdebris  coop e1m1: green suits gibbed alive, killed then gibbed, a leg popped, beheaded: every shed plate (a
#           vr_ar_debris prop) falls from where it was worn, and every seat draws it where the server has it
#   woundmatch  coop e1m1 (splitfix3): the wounds part's hits, then each seat's drawing of each player and the grunt compared
#           on a 64x64 grid over the skin: the same wounded cells (90%) in both seats
#   zones   coop e1m1 (splitfix3): a bot joins, Show Hit Zones on: each seat draws the other player's and the bot's zones
#   flatlegs  coop e1m1 (flatanimsync): seat 2 kicks, stomps and sweeps facing seat 1: seat 1's copy of seat 2 moves the
#           leg as far and to where seat 2's own body does (his "not seen from the other player")
#   flatslide  coop vrtesthall (slidehands): seat 2 slides 45 degrees off his view with two shotguns: his hands tilt with
#           his shoulders, in his own body and in seat 1's copy, each wrist in the same place in both; seat 1's stay
#   seatfire  coop e1m1: seat 1, then seat 2, hold +attack with the rocket launcher (flat, auto reload on): a rocket
# Prints the PASS/FAIL lines and "seat_sync_test: N passed, M failed" per part, then "seat_sync_test.sh: N passed, M
# failed" over them; exits 1 on a failure.
AGENT=${1:?agent}
shift
PARTS=${*:-wounds woundmatch zones armour rope armfloat armblast armseat armdebris seatfire flatlegs flatslide}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
P=0; F=0
for PART in $PARTS; do
    MAP=e1m1
    if [ "$PART" = rope ]; then MAP=vrropes; fi
    SET=""
    if [ "$PART" = wounds ] || [ "$PART" = woundmatch ]; then SET="vr_mp_friendly_fire 1;"; fi
    if [ "$PART" = flatslide ]; then MAP=vrtesthall; SET="vr_flat_holsters 0; cl_alwaysrun 1; vr_stamina_speed 0; vr_flat_slide_stamina 0; $SEAT_SLIDE_SET"; fi
    LOG=$S/seat_sync_test_$PART.log
    bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode -noudp" -QuitOn "seat_sync_test: [0-9]+ passed" -Timeout 300 -Out "$S/splitsync_$PART.png" \
        -Filter "^seat_sync_test|seat_join|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
        -Script "volume 0; bgmvolume 0; deathmatch 0; coop 1; skill 1; maxplayers 4; $SET vr_seat_sync_test $PART; map $MAP" > "$LOG" 2>&1
    echo "== $PART"
    grep -a "seat_sync_test\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
    V=$(grep -a "seat_sync_test: [0-9]* passed" "$LOG" | tail -1)
    if [ -z "$V" ]; then F=$((F + 1)); echo "seat_sync_test: FAIL $PART: no verdict (see $LOG)"; continue; fi
    P=$((P + $(echo "$V" | sed 's/.*: \([0-9]*\) passed.*/\1/')))
    F=$((F + $(echo "$V" | sed 's/.* \([0-9]*\) failed.*/\1/')))
done
echo "seat_sync_test.sh: $P passed, $F failed"
[ $F -eq 0 ]
