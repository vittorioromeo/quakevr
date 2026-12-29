#!/bin/bash
# seat_local_test.sh <agent> [seat counts...] -- seatlocal (docs/vr-port/SPLITSCREEN.md section 40; Quake/vr/vr_seatlocal.cpp
# vr_seat_local_test): the seat matrix. Coop e1m1, flatscreen, headless, fast mode, seats 2-4 joined by mock pads; for each
# seat count (default 2 3 4) each seat in turn takes a hand knock (a parry's), a buzz, a hit (damage flash, view kick, its
# own body's wounds, its pad's rumble), a sprint's speed (the speed FOV), its torch key, a pickup flash and (splitfix3) its own
# pad's parry trigger with empty hands (the crossed-arms guard; every other seat's drawn hands still): only that seat's
# effects change. The mix runs on SDL's dummy audio driver (no sound out) so the rumble is judged.
# Prints the PASS/FAIL lines and "seat_local_test: N passed, M failed" per count, then "seat_local_test.sh: N passed, M
# failed" over them; exits 1 on a failure.
AGENT=${1:?agent}
shift
COUNTS=${*:-2 3 4}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
export SDL_AUDIODRIVER=dummy
P=0; F=0
for N in $COUNTS; do
    LOG=$S/seat_local_test_$N.log
    bash $KIT/run.sh $AGENT -Sound -ExtraArgs "-flatscreenmode -noudp" -QuitOn "seat_local_test: [0-9]+ passed" -Timeout 400 -Out "$S/seatlocal_$N.png" \
        -Filter "^seat_local_test|seat_join|audio driver|Host_Error|SV_Error|Sys_Error|ENGINE CRASH" \
        -Script "volume 0.5; bgmvolume 0; deathmatch 0; coop 1; vr_mp_friendly_fire 1; skill 1; maxplayers 4; vr_seat_local_test $N sound; map e1m1" > "$LOG" 2>&1
    echo "== $N seats"
    grep -a "seat_local_test: FAIL\|seat_local_test: [0-9]* passed\|audio driver\|Host_Error\|SV_Error\|Sys_Error\|ENGINE CRASH" "$LOG"
    V=$(grep -a "seat_local_test: [0-9]* passed" "$LOG" | tail -1)
    if [ -z "$V" ]; then F=$((F + 1)); echo "seat_local_test: FAIL $N seats: no verdict (see $LOG)"; continue; fi
    P=$((P + $(echo "$V" | sed 's/.*: \([0-9]*\) passed.*/\1/')))
    F=$((F + $(echo "$V" | sed 's/.* \([0-9]*\) failed.*/\1/')))
done
echo "seat_local_test.sh: $P passed, $F failed"
[ $F -eq 0 ]
