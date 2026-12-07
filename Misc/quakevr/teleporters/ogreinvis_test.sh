#!/bin/bash
# ogreinvis_test.sh <agent> [save]: a monster never left stuck in a see-through teleporter (his 2026-12-05 e3m2 report:
# an ogre seen in part on the exit pad and unhittable; docs/vr-port/archive/ROUND26.md, "ogreinvis"). In e3m2 (its gate side 0:
# the trigger 20 units in front of the gate's plane):
#  1. vr_portals_monster_steptest: the first ogre stepped into every gate 4-32 units at a time from 1-20 units in front,
#     3 lanes: never stuck in the gate after a step (before the fix its 22-unit run step went past the trigger
#     uncarried); and put stuck in each gate as his save had it (18 behind, fresh state): got out at its next look.
#  2. A save/load round trip: the ogre put stuck in gate 0 (vr_portals_monster_stick) and saved there, the save loaded:
#     vr_monster_check must find every live monster drawn and hittable 3 ticks after the safety net's console line
#     (developer 1: "unstuck monster"; 300 ticks at most, then checked anyway).
# [save] (optional): a save name in the game dir to load instead of the round trip's own (his quicksave copy).
# Ends on the last verdict line (ogreinvis_load: N passed, M failed).
AGENT=${1:?agent}
SAVE=${2:-}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
F='ogreinvis_|pmst\||monchk\||unstuck monster|vr_waitprint|ENGINE CRASH|Host_Error'
S='map e3m2;vr_waitprint 1200 loading panel:;wait3;god;notarget;vr_portals_monster_steptest ogreinvis_step monster_ogre'
if [ -z "$SAVE" ]; then
    S="$S;vr_portals_monster_stick monster_ogre 0 18;vr_monster_check;save ogi_roundtrip;wait2"
    SAVE=ogi_roundtrip
fi
S="$S;developer 1;load $SAVE;vr_waitprint 300 unstuck monster;wait3;vr_monster_check ogreinvis_load;toggleconsole;quit"
bash "$KIT/run.sh" "$AGENT" -Timeout 300 -QuitOn 'ogreinvis_load: [0-9]+ passed' -Script "$S" -Filter "$F"
