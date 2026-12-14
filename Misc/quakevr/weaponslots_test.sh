#!/bin/bash
# weaponslots_test.sh <agent> [his config] -- the weapon settings' one rule for reads and writes (weaponslots,
# 2026-12-12; Quake/vr/vr_weapons_test.cpp), headless, no map:
#   check    vr_wofs_check: only looks of one mesh inherit (a weapon with a model of its own has its own full block).
#   edits    vr_wofs_test: every weapon's every setting edited by each path, read back on that weapon, no other moved.
#   his      the config of his session of 2026-12-12 (the drill's grips posed into the chainsaw's slot; default:
#            <kit>/scratch/notes1212/ironwail_after_vr.cfg, skipped if not there) loaded and migrated: the chainsaw's
#            and the drill's every value as shipped (vr_wofs_version 87 drops exactly those stray lines).
#   others   another player's chainsaw changes (a config of version 86: a grip's x, the weapon's pitch) stay the
#            chainsaw's; the pitch the drill took from it then is the drill's own now, the grip's x never was.
# Writes quakevr/cfgtest_src.cfg (git-ignored). Ends on "weaponslots: N passed, M failed"; exits 1 on a failure.
AGENT=${1:?worktree name}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
TREE=C:/OHWorkspace/qvr-agents/$AGENT
HIS=${2:-$KIT/scratch/notes1212/ironwail_after_vr.cfg}
PASS=0; FAIL=0
ok() { if [ "$1" = 1 ]; then PASS=$((PASS + 1)); echo "PASS $2"; else FAIL=$((FAIL + 1)); echo "FAIL $2"; fi; }
run() { bash $KIT/run.sh $AGENT -Script "$1" -Filter "^wofs|rror|CRASH" -Timeout 300 2>&1 | grep -av "^$"; }

OUT=$(run "vr_wofs_check;vr_wofs_test;vr_wofs_dump 20 60;toggleconsole;quit")
echo "$OUT" | grep -a "^wofs_\(check\|test\):" | grep -av " shares slot " | cut -c1-220
echo "$OUT" | grep -aq "^wofs_check: [1-9][0-9]* passed, 0 failed"; ok $((1 - $?)) "check: only looks of one mesh inherit"
echo "$OUT" | grep -aq "^wofs_test: [1-9][0-9]* passed, 0 failed"; ok $((1 - $?)) "edits: every edit lands where its weapon reads it"
CLEAN=$(echo "$OUT" | grep -a "^wofs \(20\|60\) ")
[ "$(echo "$CLEAN" | wc -l)" -gt 400 ]; ok $((1 - $?)) "the chainsaw's and the drill's shipped values dumped"
echo "$CLEAN" | grep -aq "<-"; ok $? "the drill reads every value from its own slot"

if [ -f "$HIS" ]; then
	cp "$HIS" "$TREE/quakevr/cfgtest_src.cfg" || exit 1
	grep -q '^vr_wofs_hs1_x_21 "12.242126"' "$HIS"; ok $((1 - $?)) "his: the config holds his stray chainsaw grip"
	OUT=$(run "exec cfgtest_src.cfg;vr_migrate_config;vr_wofs_dump 20 60;toggleconsole;quit")
	MIG=$(echo "$OUT" | grep -a "^wofs \(20\|60\) ")
	[ "$MIG" = "$CLEAN" ]; ok $((1 - $?)) "his: the chainsaw and the drill as shipped after the migration"
	[ "$MIG" = "$CLEAN" ] || diff <(echo "$CLEAN") <(echo "$MIG") | head -8
else
	echo "his: no $HIS (skipped)"
fi

OUT=$(run "vr_wofs_version 86;vr_wofs_hs1_x_21 11;vr_wofs_pitch_21 5;vr_wofs_hs2_type_21 0;vr_wofs_dump 20 60;toggleconsole;quit")
has() { echo "$OUT" | grep -aq "^wofs $1 $2 \"$3\""; ok $((1 - $?)) "others: slot $1 $2 is $3"; }
has 20 hs1_x 11
has 20 pitch 5
has 20 hs2_type 0
has 60 pitch 5
has 60 hs2_type 0
# The migrated drill keeps its own shipped grip even when its default changes.
GRIP=$(echo "$CLEAN" | awk -F'"' '/^wofs 60 hs1_x / {print $2; exit}')
[ -n "$GRIP" ] && [ "$GRIP" != 11 ] && echo "$OUT" | grep -aFq "wofs 60 hs1_x \"$GRIP\""
ok $((1 - $?)) "others: drill retains its shipped grip ($GRIP)"

# mixed: the fault's own case made again (the drill made to inherit the chainsaw by the page's Inherit From, one value
# its own): the check names it, and still every edit lands where the drill reads it (before, the pages and the posing
# mode wrote the chainsaw's slot for the values the drill read as its own).
OUT=$(run "vr_wofs_inherit_61 21;vr_wofs_x_61 3;vr_wofs_hs1_x_61 12;vr_wofs_check;vr_wofs_test;toggleconsole;quit")
echo "$OUT" | grep -aq "^wofs_check: FAIL slot 60 .*not a look of its mesh"; ok $((1 - $?)) "mixed: the check fails a weapon with its own model that inherits"
echo "$OUT" | grep -aq "^wofs_test: [1-9][0-9]* passed, 0 failed"; ok $((1 - $?)) "mixed: every edit still lands where the drill reads it"
echo "$OUT" | grep -a "^wofs_test: FAIL" | head -4 | cut -c1-200

echo "weaponslots: $PASS passed, $FAIL failed"
[ $FAIL = 0 ]
