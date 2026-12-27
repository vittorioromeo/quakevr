#!/bin/bash
# onereload_test.sh <agent> -- vr_reload_mode, the one reloading setting (vr_flat_reload is gone: Quake/vr/vr_cvars.cpp,
# configVersion 235). Headless, fast mode, one run ending on its own "onereload: done":
#   off      a config from before (vr_cfg_version 234), the headset's mode at its default, flat reloading off: Off for both
#   chosen   the same with a headset mode the player chose (2): it stays
#   on       the same with flat reloading on: the default stays
#   current  a config of this version with the old line left in it: ignored
#   last     the last mode but Off is kept, for the flat screen's Reloading: On
# Prints "onereload: N passed, M failed".
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
QT_NAME=onereload
S=$TREE/scratch/onereload; mkdir -p "$S"
OLD="vr_cfg_version 234"
# (wait: the start's own timing lines, printed over the first frames, can cut into an echo)
SCR="wait30; $OLD; vr_reload_mode 3; vr_flat_reload 0; vr_migrate_config; echo onereload: off; vr_reload_mode"
SCR="$SCR; $OLD; vr_reload_mode 2; vr_flat_reload 0; vr_migrate_config; echo onereload: chosen; vr_reload_mode"
SCR="$SCR; $OLD; vr_reload_mode 3; vr_flat_reload 1; vr_migrate_config; echo onereload: on; vr_reload_mode"
SCR="$SCR; vr_reload_mode 3; vr_flat_reload 0; vr_migrate_config; echo onereload: current; vr_reload_mode"
SCR="$SCR; vr_reload_mode 2; vr_reload_mode 0; echo onereload: last; vr_reload_mode_last; echo onereload: done; toggleconsole; quit"
bash $KIT/run.sh $AGENT -Clean -Script "$SCR" -QuitOn "^onereload: done" -Timeout 120 -Filter '^(onereload|"vr_reload|Unknown)' > "$S/run.log" 2>&1
L=$S/run.log
part() { awk -v p="onereload: $1" '$0 ~ "^onereload: "{a=(index($0, p)==1); next} a' "$L" | tr -d '\r'; }
is() { check $(grep -q "\" is \"$2\"" <<<"$(part $1)" && echo 1 || echo 0) "$1: $3 ($(part $1 | head -1))"; }
is off 0 "flat reloading off, the headset's mode at its default: Off"
is chosen 2 "the headset's own mode stays"
is on 3 "flat reloading on: the default stays"
is current 3 "this version's config: the old line changes nothing"
is last 2 "the last mode but Off kept"
check $(grep -q "^Unknown" "$L" && echo 0 || echo 1) "the old line is no unknown command"
verdict; exit $fail
