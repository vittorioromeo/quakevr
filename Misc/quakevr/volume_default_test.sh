#!/bin/bash
# volume_default_test.sh <agent> -- the menu's Sound Volume (Quake's `volume`, Quake/snd_dma.c) defaults to 1.0 (volname,
# his answer 2026-12-21: "Yes, default 1.0"; 0.7 before). Headless, fast mode, one run ending on its own "volname: done":
#   fresh    a first start (-Clean, no saved config): volume 1, the config's version this build's
#   old      a config from before (vr_cfg_version 231) still at the old default 0.7: 1 after the migration
#            (vr_migrate_config, Quake/vr/vr_cvars.cpp configVersion 232)
#   chosen   the same config with the player's own 0.5: stays 0.5
#   current  a config of this version at 0.7: the player's choice now, stays 0.7
# Prints "volume_default: N passed, M failed".
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
QT_NAME=volume_default
S=$TREE/scratch/volume_default; mkdir -p "$S"
SCR="echo volname: fresh; volume; vr_cfg_version 231; volume 0.7; vr_migrate_config; echo volname: old; volume; vr_cfg_version 231; volume 0.5; vr_migrate_config; echo volname: chosen; volume; volume 0.7; vr_migrate_config; echo volname: current; volume; echo volname: done; toggleconsole; quit"
bash $KIT/run.sh $AGENT -Clean -Script "$SCR" -QuitOn "^volname: done" -Timeout 120 -Filter '^(volname|"volume")' > "$S/run.log" 2>&1
L=$S/run.log
part() { awk -v p="volname: $1" '$0 ~ "^volname: "{a=(index($0, p)==1); next} a' "$L" | tr -d '\r'; }
check $(grep -q '"volume" is "1"' <<<"$(part fresh)" && echo 1 || echo 0) "fresh: a first start's volume is 1 ($(part fresh | head -1))"
check $(grep -q '"volume" is "1"' <<<"$(part old)" && echo 1 || echo 0) "old: a 231 config's 0.7 becomes 1 ($(part old | head -1))"
check $(grep -q '"volume" is "0.5"' <<<"$(part chosen)" && echo 1 || echo 0) "chosen: a 231 config's own 0.5 stays ($(part chosen | head -1))"
check $(grep -q '"volume" is "0.7"' <<<"$(part current)" && echo 1 || echo 0) "current: a 232 config's 0.7 stays ($(part current | head -1))"
verdict; exit $fail
