#!/bin/bash
# f10bind_test.sh <agent> -- F10 is bound to vr_flat_tp_toggle by default (his words 2026-12-01: "F10 wasn't bound, it should be
# bound in the defaults"). Headless, fast mode, one run ending on its own "f10bind: done" line (-QuitOn):
#   default  `unbindall; exec default.cfg` (the shipped defaults, also what Options > Reset to defaults runs): bind F10 prints
#            vr_flat_tp_toggle
#   migrate  an older saved config's F10 "quit" (the old default) becomes vr_flat_tp_toggle at vr_checkbindings
#   own      a player's own F10 bind stays
# Prints "f10bind: N passed, M failed".
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
S=$TREE/scratch/f10bind; mkdir -p "$S"
SCR="unbindall; exec default.cfg; echo f10bind: default; bind F10; bind F10 quit; vr_checkbindings; echo f10bind: migrate; bind F10; bind F10 \"echo mine\"; vr_checkbindings; echo f10bind: own; bind F10; echo f10bind: done; toggleconsole; quit"
bash $KIT/run.sh $AGENT -Low -ExtraArgs "-flatscreenmode" -Script "$SCR" -QuitOn "^f10bind: done" -Timeout 120 -Filter '^(f10bind|"F10")' > "$S/run.log" 2>&1
L=$S/run.log
check $(awk '/f10bind: default/{a=1; next} /f10bind: migrate/{exit} a && /"F10" = "vr_flat_tp_toggle"/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "default: default.cfg binds F10 to vr_flat_tp_toggle"
check $(awk '/f10bind: migrate/{a=1; next} /f10bind: own/{exit} a && /"F10" = "vr_flat_tp_toggle"/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "migrate: an old F10 quit becomes vr_flat_tp_toggle"
check $(awk '/f10bind: own/{a=1; next} a && /"F10" = "echo mine"/{f=1} END{exit !f}' "$L" && echo 1 || echo 0) "own: a player's own F10 bind stays"
verdict; exit $fail
