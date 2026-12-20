#!/bin/bash
# savecfg_test.sh <agent> -- the menu's Save Default (vr_propose_defaults) saves the config and tunables.cfg to disk
# right away, as quit does (Host_WriteConfiguration), headless, no map: a setting and a tuning constant changed,
# vr_propose_defaults, then the files on disk read back in the same run (vr_config_test hasline): ironwail.cfg and
# tunables.cfg hold both. leftovers1203: the disk work runs on a job (vr_config_test savepending: still under way right
# after the command; hasline waits for it, as any reader of the files), and the console's review file follows once the
# menu pages are built a little each frame: it names the changed setting's menu row (the savelag shadowed list wrote
# every row "not in the menus"). The run is killed on the review file's line, never quits (as a crash would). (run.sh
# puts the config back; tunables.cfg is left empty at the end. One run: QVR_KEEP_TUNABLES not set, it starts empty.)
# Ends on the verdict line "savecfg_test: N passed, M failed"; exits 1 on a failure.
AGENT=${1:?worktree name}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
FAIL=0
PASS=0
GAIN=2.$((RANDOM % 900 + 100)) # a new value each run: the files hold this run's save, not an older one's
WIDTH=$((RANDOM % 8 + 17))
SLOTS=$((RANDOM % 5 + 4))      # a menu row's setting (Autosave Slots; default 3)

OUT=$(QVR_KEEP_TUNABLES= QVR_TEST_WRITE_TUNABLES=1 bash $KIT/run.sh $AGENT -Script "developer 1;vr_hull_width $WIDTH;vr_autosave_slots $SLOTS;tune vr_throw_gain_lo $GAIN;vr_propose_defaults;vr_config_test savepending;vr_config_test hasline ironwail.cfg vr_hull_width $WIDTH;vr_config_test hasline tunables.cfg tune vr_throw_gain_lo $GAIN;vr_config_test done" \
    -Filter "^Saved|settings were not saved|^Wrote|^config_test|^vr_propose_defaults:|rror|CRASH" -QuitOn "^Saved [0-9]+ settings? for review" -Timeout 120 2>&1 | grep -v "^$")
echo "$OUT" | grep -v "PASS"
if echo "$OUT" | grep -q "^Saved your settings to disk: ironwail.cfg and tunables.cfg"; then
    PASS=$((PASS + 1))
else
    echo "savecfg_test: FAIL no confirmation naming both files"; FAIL=$((FAIL + 1))
fi
if echo "$OUT" | grep -q "^config_test: 5 passed, 0 failed"; then # (on its job; each file read, each line found)
    PASS=$((PASS + 1))
else
    echo "savecfg_test: FAIL the write was not on its job, or the files on disk do not hold the changes before quit"; FAIL=$((FAIL + 1))
fi
# The review file: the newest in the game folder's proposed_defaults, the changed menu setting with its row's path.
DIR="$KIT/bases/$AGENT/qbase${QVR_LANE:+.lane$QVR_LANE}/quakevr/proposed_defaults"
NEWEST=$(ls -t "$DIR" 2>/dev/null | head -1)
if echo "$OUT" | grep -q "^Saved [0-9]* settings* for review" && [ -n "$NEWEST" ] &&
    grep -q "^vr_autosave_slots \"$SLOTS\" // default \"3\", [^,]* > " "$DIR/$NEWEST"; then
    PASS=$((PASS + 1))
else
    echo "savecfg_test: FAIL the review file ($NEWEST) has no menu path for vr_autosave_slots \"$SLOTS\""
    grep "^vr_autosave_slots" "$DIR/$NEWEST" 2>/dev/null
    FAIL=$((FAIL + 1))
fi
: > "C:/OHWorkspace/qvr-agents/$AGENT/quakevr/tunables.cfg" # left empty (the killed run left its tune line)
echo "savecfg_test: $PASS passed, $FAIL failed"
[ $FAIL -eq 0 ]
