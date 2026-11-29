#!/bin/bash
# scenario_check.sh <agent> -- every checklist Test scene (quakevr/scenarios/*.txt) read and started headless, in
# Arcane Dimensions' game folders (its ad_ maps found), with a toolgun entry selected as in his game:
#   vr_scenario validate   each file's map, entries, settings and commands (SCNOK/SCNERR), each toolgun entry found
#                          while selected (SCNSEL), every checklist tag's file (SCNSUM)
#   vr_scenario runall     each scene started and held 3 s of game time: none "not started", everything placed
#                          (SCNPLACED), still there (SCNKEPT), the given weapons still in hand (SCNHANDS), SCNRUN OK;
#                          SCNRUN SKIP (not a failure) when a scene names an add-on's entry this base lacks (Dwell, AD);
#                          an mp scene's local game and bots (SCNMP; SCNBOT: each still in, a passive one unmoved, its
#                          weapon held). The game runs -loopbackonly (an mp scene opens no socket anyway).
# Ends on runall's SCNRUNSUM line (the game quits itself); prints PASS or FAIL and exits 1 on any failure.
# (archive/ROUND22.md, "Checklist Tests that didn't start": the toolgun's selected entry broke every scene naming it.)
# scenario_check.sh <agent> <i>/<n>: shard i of n (the kit's run_baseline.py plays the shards in parallel lanes): the
# scenes in vr_scenario's order (the file names, C sort) cut into n runs in a row, this game running the i-th; shard 1
# also validates (SCNSUM, SCNSEL: checked there only). A shard's ids go on one console line: under 1000 characters and
# 75 ids (Cbuf's line, Cmd's arguments), or it says so and fails.
AGENT=${1:?worktree name}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
SEL=${SCENARIO_CHECK_SELECT:-Nailgun}
SHARD=${2:-}
VALIDATE="vr_scenario validate;"
IDS=""
LOGTAG=""
if [ -n "$SHARD" ]; then
    SI=${SHARD%/*}; SN=${SHARD#*/}
    mapfile -t ALL < <(cd "C:/OHWorkspace/qvr-agents/$AGENT/quakevr/scenarios" && ls *.txt | LC_ALL=C sort)
    per=$(( (${#ALL[@]} + SN - 1) / SN ))
    for id in "${ALL[@]:$(( (SI - 1) * per )):$per}"; do IDS="$IDS ${id%.txt}"; done
    [ "$SI" = 1 ] || VALIDATE=""
    LOGTAG="_${SI}of${SN}"
    if [ -z "$IDS" ] || [ ${#IDS} -gt 1000 ] || [ $per -gt 75 ]; then
        echo "scenario_check: FAIL (shard $SHARD: $per ids, ${#IDS} characters: empty or too long for one console line)"
        exit 1
    fi
fi
OUT=$(bash $KIT/run.sh $AGENT -ExtraArgs "-loopbackonly" -Games "-game hipnotic -game rogue -game ad -game quakevr" \
    -Script "vr_toolgun_select $SEL;${VALIDATE}vr_scenario runall quit$IDS" -QuitOn "^SCNRUNSUM" -Timeout 900 \
    -Filter "^SCN|not started|vr_scenario: |rror|CRASH|TIMEOUT|exit=" 2>&1 | grep -v "^$")
LOG=C:/OHWorkspace/qvr-agents/$AGENT/scratch/scenario_check$LOGTAG.log
echo "$OUT" > $LOG # (every line: SCNPLACED, SCNKEPT, SCNHANDS per scene)
# A scene whose campaign (`campaign quoth`) or Map Library package (`package` line) isn't installed here is skipped by
# the engine, not failed: validate says SCNSKIP (counted in SCNSUM's "not installed"), runall SCNRUN SKIP (ROUND26
# "basefix1"; it never downloads). A real error in such a scene still fails it.
echo "$OUT" | grep -v "^SCNOK|\|^SCNRUN|.*|OK|\|^SCNHANDS|.*|HELD|\|^SCNPLACED|\|^SCNKEPT|\|^SCNMP|\|^SCNBOT|\|loading\|put back\|^The crucial error\|^exit=0"
fail=0
if echo "$OUT" | grep -q "^SCNERR|\|not started\|^SCNRUN|.*|FAIL|\|^SCNHANDS|.*|LOST|\|ENGINE\|TIMEOUT"; then fail=1; fi
if [ -n "$VALIDATE" ]; then
    if ! echo "$OUT" | grep -q "^SCNSUM|.*|0 with errors|.*|0 missing"; then fail=1; fi
    if ! echo "$OUT" | grep -q "^SCNSEL|.*|0 not"; then fail=1; fi
fi
if ! echo "$OUT" | grep -q "^SCNRUNSUM|.*|0 failed"; then fail=1; fi
echo "$OUT" | grep "^SCNSUM\|^SCNSEL\|^SCNRUNSUM"
if [ $fail = 0 ]; then echo "scenario_check: PASS"; else echo "scenario_check: FAIL"; fi
exit $fail
