#!/bin/bash
# physbugs_tools_test.sh <agent> -- vr_physbugs_tools_test (Quake/vr/vr_physbugs_tools_test.cpp) on e1m1, headless: cut limbs'
#   skins have their edge texels filled, a limb cut at both ends has a cap at each, and every behaviour of the Ragdoll Tool
#   runs commands and actions that exist.
# Prints the engine's FAIL lines and one verdict line; exits 1 on a failure.
AGENT=$1
QT_NAME=physbugs_tools
source "$(dirname "$0")/qvrtest.sh"
mkdir -p "$TREE/scratch"
log="$TREE/scratch/physbugs_tools_test.log"
bash "$KIT/run.sh" "$AGENT" -Script "map e1m1;wait30;vr_physbugs_tools_test" \
    -Filter "^physbugstools: |ENGINE|TIMEOUT|exit=" -QuitOn "^physbugstools: [0-9]+ passed" -Timeout 200 > "$log" 2>&1
out=$(cat "$log")
grep -a "^physbugstools: FAIL" "$log"
expect_verdict "$out" "physbugstools" "vr_physbugs_tools_test"
check $(grep -aq "ENGINE\|TIMEOUT" "$log" && echo 0 || echo 1) "no engine error, crash or timeout"
verdict
exit $fail
