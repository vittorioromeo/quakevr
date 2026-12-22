#!/bin/bash
# visorghost_test.sh <agent> -- the flatscreen visor HUD's panels never keep what the 2D pass drew (Quake/vr/vr_visor.cpp
# draw, checkAtlas; docs/vr-port/archive/ROUND28.md, "visorghost"): with every panel faded (dead, a boot's dark start) the atlas's
# FBO was left bound when a panel was drawn again, and the frame's console or menu went into it, kept for the rest of the
# game. Headless, fixed frames; after each case vr_flat_visor_fx atlas checks the atlas against a fresh build of it
# ("visor: atlas check: ... differing 0"):
#   alive      map e1m1, booted: nothing else in it
#   deadcon    vr_hurt 500 (the panels fade out), the console down and printing a line every few frames
#   deadmenu   still dead: the main menu up a while, then restart (respawned, booted)
#   load       the console down, restart with prints: the new boot's dark start (the atlas built again, nothing shown)
# The screenshot (scratch/visorghost.png): the deadmenu case respawned (restart), booted, before its check.
# Prints PASS/FAIL lines and "visorghost_test: N passed, M failed"; exits 1 on a failure.
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/$AGENT
S=$WT/scratch
mkdir -p "$S"
LOG=$S/visorghost_test.log
E="echo visorghost_test:"
CHECK="vr_flat_visor_fx atlas; wait2"
PRINTS="echo C:/PROGRAM FILES (X86)/STEAM/STEAMAPPS/COMMON/QUAKE/RERELEASE one; wait3; echo two; wait3; echo three; wait3; echo four; wait3; echo five; wait3"
ALIVE="vr_flat_visor_autohide_log 0; map e1m1; wait150; notarget; $E case alive; $CHECK"
DEADCON="vr_hurt 500; wait60; toggleconsole; wait20; $PRINTS; $PRINTS; toggleconsole; wait20; $E case deadcon; $CHECK"
DEADMENU="togglemenu; wait30; $PRINTS; togglemenu; wait10; restart; wait150; screenshot; wait2; $E case deadmenu; $CHECK"
LOAD="toggleconsole; wait10; restart; $PRINTS; $PRINTS; toggleconsole; wait150; $E case load; $CHECK"

SCRIPT="${VG_PRE:-}; $ALIVE; $DEADCON; $DEADMENU; $LOAD; $E end"
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode" -Clean -Out "$S/visorghost.png" -QuitOn "visorghost_test: end" \
    -Timeout 300 -Filter "^visor" -Script "$SCRIPT; quit" > "$LOG" 2>&1
python "$WT/Misc/quakevr/visorghost_check.py" "$LOG"
