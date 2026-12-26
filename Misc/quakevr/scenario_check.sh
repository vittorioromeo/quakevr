#!/bin/bash
# scenario_check.sh <agent> -- every checklist Test scene (quakevr/scenarios/*.txt) read and started headless, in
# Arcane Dimensions' game folders (its ad_ maps found), with a toolgun entry selected as in his game:
#   vr_scenario validate   each file's map, entries, settings and commands (SCNOK/SCNERR), each toolgun entry found
#                          while selected (SCNSEL), every checklist tag's file (SCNSUM)
#                          from a running game (map vrtesthall first), where the Test button starts them: every
#                          spawn line's classname known there too (SCNLIVE)
#   vr_scenario runall     each scene started and held 3 s of game time: none "not started", everything placed
#                          (SCNPLACED), still there (SCNKEPT), the given weapons still in hand (SCNHANDS), SCNRUN OK;
#                          SCNRUN SKIP (not a failure) when a scene names an add-on's entry this base lacks (Dwell, AD);
#                          an mp scene's local game and bots (SCNMP; SCNBOT: each still in, a passive one unmoved, its
#                          weapon held). The game runs -loopbackonly (an mp scene opens no socket anyway).
# Ends on runall's SCNRUNSUM line (the game quits itself); prints PASS or FAIL and exits 1 on any failure.
# (archive/ROUND22.md, "Checklist Tests that didn't start": the toolgun's selected entry broke every scene naming it.)
# scenario_check.sh <agent> <i>/<n>: shard i of n (the kit's run_baseline.py plays the shards in parallel lanes). The
# scenes in vr_scenario's order (the file names, C sort) are cut into K runs ("chunks") in a row, K the smallest count
# >= n whose even cut puts every chunk's ids on one console line: at most MAXCHARS characters and MAXIDS ids (kept
# well inside Cbuf's line and Cmd's arguments); shard i plays chunks i, i+n, i+2n... (one game each, in a row), so a
# growing scene list adds runs instead of failing (ROUND26 "blfix1206": 463 scenes overflowed 6 fixed shards).
# Shard 1's first run also validates (SCNSUM, SCNSEL: checked there only).
AGENT=${1:?worktree name}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
SEL=${SCENARIO_CHECK_SELECT:-Nailgun}
SHARD=${2:-}
# Keep AI decisions reproducible across lane schedules. In particular pd_jolts
# can legitimately lose its held item before the three-second pickup assertion.
# Use SCENARIO_CHECK_SEED=0 to exercise clock-seeded AI outside the release gate.
SEED=${SCENARIO_CHECK_SEED:-7}
[[ "$SEED" =~ ^[0-9]+$ ]] || { echo "scenario_check: FAIL invalid seed"; exit 1; }
MAXCHARS=1000
MAXIDS=75
VALIDATE="map vrtesthall;wait60;vr_scenario validate;"
RUNS=()   # each: one game's ids (" id1 id2 ..."); "" = every scene (no shard)
LOGTAG=""
if [ -n "$SHARD" ]; then
    SI=${SHARD%/*}; SN=${SHARD#*/}
    mapfile -t ALL < <(cd "C:/OHWorkspace/qvr-agents/$AGENT/quakevr/scenarios" && ls *.txt | LC_ALL=C sort)
    TOTAL=${#ALL[@]}
    K=$SN
    while :; do
        per=$(( (TOTAL + K - 1) / K ))
        fits=1
        CHUNKS=()
        for (( c = 0; c < K; c++ )); do
            ids=""
            for id in "${ALL[@]:$(( c * per )):$per}"; do ids="$ids ${id%.txt}"; done
            CHUNKS+=("$ids")
            if [ ${#ids} -gt $MAXCHARS ] || [ $per -gt $MAXIDS ]; then fits=0; fi
        done
        [ $fits = 1 ] && break
        K=$(( K + 1 ))
        if [ $K -gt $(( TOTAL + 1 )) ]; then
            echo "scenario_check: FAIL (shard $SHARD: no cut of $TOTAL scenes fits one console line a run)"
            exit 1
        fi
    done
    for (( c = SI - 1; c < K; c += SN )); do
        [ -n "${CHUNKS[$c]}" ] && RUNS+=("${CHUNKS[$c]}")
    done
    [ "$SI" = 1 ] || VALIDATE=""
    LOGTAG="_${SI}of${SN}"
    if [ ${#RUNS[@]} = 0 ]; then
        echo "scenario_check: FAIL (shard $SHARD: no scenes (of $TOTAL in $K runs))"
        exit 1
    fi
    echo "scenario_check: shard $SHARD: $TOTAL scenes in $K runs of up to $per, this shard plays ${#RUNS[@]}"
else
    RUNS=("")
fi
OUT=""
VALIDATE_DONE=$VALIDATE
for IDS in "${RUNS[@]}"; do
    RUNOUT=$(bash $KIT/run.sh $AGENT -ExtraArgs "-loopbackonly" -Games "-game hipnotic -game rogue -game ad -game quakevr" \
        -Script "sv_random_seed $SEED;vr_toolgun_select $SEL;${VALIDATE}vr_scenario runall quit$IDS" -QuitOn "^SCNRUNSUM" -Timeout 900 \
        -Filter "^SCN|not started|vr_scenario: |rror|CRASH|TIMEOUT|exit=" 2>&1 | grep -v "^$")
    # every run must end on its own SCNRUNSUM with 0 failed
    if ! echo "$RUNOUT" | grep -q "^SCNRUNSUM|.*|0 failed"; then RUNOUT="$RUNOUT
SCNRUNFAIL| a run of$IDS: no SCNRUNSUM with 0 failed"; fi
    # A truncated command line can otherwise look like a smaller passing suite.
    # SKIP is a verdict too. Compare the exact multiset, including duplicates.
    if [ -n "$IDS" ]; then
        expected=$(printf '%s\n' $IDS | LC_ALL=C sort)
        actual=$(printf '%s\n' "$RUNOUT" | awk -F'|' '/^SCNRUN\|/ {print $2}' | LC_ALL=C sort)
        if [ "$expected" != "$actual" ]; then RUNOUT="$RUNOUT
SCNRUNFAIL| shard $SHARD did not report every requested scene exactly once"; fi
    fi
    OUT="$OUT$RUNOUT
"
    if [ -n "$VALIDATE" ]; then VOUT=$RUNOUT; fi
    VALIDATE=""
done
OUT=$(echo "$OUT" | grep -v "^$")
LOG=C:/OHWorkspace/qvr-agents/$AGENT/scratch/scenario_check$LOGTAG.log
echo "$OUT" > $LOG # (every line: SCNPLACED, SCNKEPT, SCNHANDS per scene)
# A scene whose campaign (`campaign quoth`) or Map Library package (`package` line) isn't installed here is skipped by
# the engine, not failed: validate says SCNSKIP (counted in SCNSUM's "not installed"), runall SCNRUN SKIP (ROUND26
# "basefix1"; it never downloads). A real error in such a scene still fails it.
echo "$OUT" | grep -v "^SCNOK|\|^SCNRUN|.*|OK|\|^SCNHANDS|.*|HELD|\|^SCNPLACED|\|^SCNKEPT|\|^SCNMP|\|^SCNBOT|\|loading\|put back\|^The crucial error\|^exit=0"
fail=0
if echo "$OUT" | grep -q "^SCNERR|\|not started\|^SCNRUN|.*|FAIL|\|^SCNHANDS|.*|LOST|\|ENGINE\|TIMEOUT\|^SCNRUNFAIL|"; then fail=1; fi
if [ -n "$VALIDATE_DONE" ]; then
    if ! echo "$VOUT" | grep -q "^SCNSUM|.*|0 with errors|.*|0 missing"; then fail=1; fi
    if ! echo "$VOUT" | grep -q "^SCNSEL|.*|0 not"; then fail=1; fi
    if ! echo "$VOUT" | grep -q "^SCNLIVE|.*|0 with"; then fail=1; fi
fi
echo "$OUT" | grep "^SCNSUM\|^SCNSEL\|^SCNLIVE\|^SCNRUNSUM"
if [ $fail = 0 ]; then echo "scenario_check: PASS"; else echo "scenario_check: FAIL"; fi
exit $fail
