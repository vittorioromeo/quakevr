#!/bin/bash
# flatxhair_test.sh <agent> -- flatscreen play's visor crosshair (vr_flat_xhair; Quake/vr/vr_flatxhair.cpp; docs/vr-port/FLATPLAY.md,
# "The visor crosshair"), headless, in fast mode, one run of e1m1. Reads vr_flat_xhair_probe (each gun's shot's hit, its place
# on the view, snapped or not, where it is drawn; and where the pellets fired since the last probe landed, from the server's own
# tracer lines) at:
#   open     the shotgun, open space ahead: snapped on the centre; its pellets land on the drawn crosshair
#   wall     48 units from a wall with vr_flat_aim_point 0 (the gun shoots along the crosshair's way from its own muzzle, not at
#            the point): off the centre, past the snap, drawn on the real hit; its pellets land on it, not on the centre
#   dual     a shotgun in each hand there: two crosshairs, one each side, each on its own gun's pellets
#   merged   both guns aiming at the point again (vr_flat_aim_point 1): one crosshair, on the centre
#   menu     the menu up: not drawn
#   visor    vr_flat_visor 0: still drawn
#   styles   vr_flat_xhair_style 0..7, then vr_flat_xhair 0: each style draws at the centre (pixels against the last, plain)
#   turn1/2  at 144 frames a second (two a server tick), vr_flat_xhair_turntest turning the view 360 degrees a second back and
#            forth, one gun then two: the crosshair stays on the centre (no jitter: before the fix its hit swung 22 px rms)
#   flush    the shotgun flush against a wall, its muzzle turned up out of it by at most 4 degrees (vr_flat_wall_tilt 4: under
#            the 5 past which it does not fire, flatsight::wallBlocksFire; the push back towards the shoulder kept short,
#            vr_flat_wall_arm_keep / _fold 20, so the tilt has to do the rest: with the defaults the shotgun's push back
#            alone now clears the wall 18 units ahead and nothing tilts, promofails 2026-11-26):
#            the shot goes the way the drawn barrel points (vr_flat_wall_shot), the crosshair is on the barrel's hit, off
#            the centre, and the pellets land on it
#   flushold the same with vr_flat_wall_shot 0: the pellets on the centre, as before
#   static   (vr_flat_xhair_static 1, his words 2026-12-01) flush against the wall (blocked, off the centre without it), at the wall
#            with the aim point off, and winding up a throw: always on the centre, never dimmed as blocked
#   panel    (his words 2026-12-01) a world panel's arrow cursor up (vr_worldui_point), static on and off: no crosshair
#            drawn (probe "on 0"); the cursor gone: back (panelaway)
#   reload   vr_flat_reload 1, a shot and R: the gun away on its trip, its crosshair held on the centre and dimmed
#            (vr_flat_xhair_reload_alpha)
# Prints PASS/FAIL lines and "flatxhair_test: N passed, M failed"; exits 1 on a failure. Screenshots (scratch/flatxhair_strip.png):
# open, wall, dual, then the eight styles and none, then flush.
source "$(dirname "$0")/vulkan/not_drawn.sh"
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
WT=C:/OHWorkspace/qvr-agents/$AGENT
S=$WT/scratch
mkdir -p "$S"
LOG=$S/flatxhair_test.log
X="vr_flat_xhair_probe"
FIRE="+attack; wait3; -attack; wait20"
FIRE2="+attack; +offhandattack; wait3; -attack; -offhandattack; wait20"
STY="vr_flat_xhair_style 0; wait3; screenshot; vr_flat_xhair_style 1; wait3; screenshot; vr_flat_xhair_style 2; wait3; screenshot; vr_flat_xhair_style 3; wait3; screenshot; vr_flat_xhair_style 4; wait3; screenshot; vr_flat_xhair_style 5; wait3; screenshot; vr_flat_xhair_style 6; wait3; screenshot; vr_flat_xhair_style 7; wait3; screenshot; vr_flat_xhair 0; wait3; screenshot; vr_flat_xhair 1; vr_flat_xhair_style 2"
# (vr_bench_seed 1: the same pellets and effects every run; vr_flat_xhair_smooth 0.03: the placement checks count frames for the glide to settle, at the old default's pace)
SCRIPT="vr_bench_seed 1; map e1m1; god; notarget; developer 1; r_norefresh 0; vr_flat_reload 0; vr_flat_xhair_smooth 0.03; setpos 480 -352 88; impulse 154; wait60; \
echo flatxhair_test: open; $X; $FIRE; $X; screenshot; \
tune vr_flat_aim_point 0; setpos 480 720 88; wait40; echo flatxhair_test: wall; $X; $FIRE; $X; screenshot; \
impulse 174; wait40; echo flatxhair_test: dual; $X; $FIRE2; $X; screenshot; \
tune vr_flat_aim_point 1; wait40; echo flatxhair_test: merged; $X; \
togglemenu; wait3; echo flatxhair_test: menu; $X; togglemenu; wait3; \
vr_flat_visor 0; wait3; echo flatxhair_test: visor; $X; vr_flat_visor 1; \
impulse 170; setpos 480 -352 88; wait40; echo flatxhair_test: styles; $X; $STY; \
vr_fixed_frames_rate 144; wait4; echo flatxhair_test: turn1; vr_flat_xhair_turntest 360 144 36; wait146; \
impulse 174; wait40; echo flatxhair_test: turn2; vr_flat_xhair_turntest 360 144 36; wait146; impulse 170; vr_fixed_frames_rate 72; \
vr_flat_wall_tilt 4; tune vr_flat_wall_arm_keep 20; tune vr_flat_wall_fold 20; setpos 480 750 88; wait200; echo flatxhair_test: flush; $X; $FIRE; $X; screenshot; \
vr_flat_wall_shot 0; wait20; echo flatxhair_test: flushold; $X; $FIRE; $X; vr_flat_wall_shot 1; vr_flat_xhair_static 1; wait20; echo flatxhair_test: staticflush; $X; vr_flat_wall_tilt 85; \
tune vr_flat_aim_point 0; setpos 480 720 88; wait40; echo flatxhair_test: staticwall; $X; tune vr_flat_aim_point 1; \
vr_flat_xhair_static 0; \
setpos 480 -352 88; vr_flat_reload 1; vr_flat_proc_reload 0; wait40; $FIRE; impulse 55; wait12; echo flatxhair_test: reload; $X; \
vr_flat_xhair_static 1; vr_flat_reload 0; wait40; vr_mock_key b down; wait30; echo flatxhair_test: staticthrow; $X; vr_mock_key b up; wait30; vr_flat_xhair_static 0; \
vr_worldui_add; wait20; vr_worldui_point 0 0.5 0.5; wait6; echo flatxhair_test: panel; $X; vr_flat_xhair_static 1; wait6; echo flatxhair_test: panelstatic; $X; vr_flat_xhair_static 0; vr_worldui_point off; setpos 480 -352 88 0 180 0; wait10; echo flatxhair_test: panelaway; $X; \
tune_reset; echo flatxhair_test: end"
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode" -Clean -Out "$S/flatxhair_strip.png" -QuitOn "flatxhair_test: end" -Timeout 180 \
    -Filter "^flatxhair" -Script "$SCRIPT; toggleconsole; quit" > "$LOG" 2>&1
python "$WT/Misc/quakevr/flatxhair_check.py" "$LOG" "$KIT/bases/$AGENT/qbase${QVR_LANE:+.lane$QVR_LANE}/quakevr/screenshots"
