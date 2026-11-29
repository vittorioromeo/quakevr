# dualreload_strip.sh <agent> -- the dual reload's frame strip for his review (dualreload, 2026-11-28): a shotgun in each
# hand fired empty, R, looking down 35 degrees; shots at fixed frames of its fixed-step run (72 a second, so each lands on
# the same moment every run): 1 the off hand taking its gun down to the left hip, 2 the free off hand at the pouch, 3 the
# pair at the main gun's port, 4 both hands at their hips (the main gun put away, the off gun drawn), 5 the free main hand
# at the pouch, 6 the pair at the off gun's port, 7 the main hand drawing its gun back at the right hip, 8 both guns back.
# Composed 2 a row into <worktree>/scratch/dualreload_strip.png; ends on the dual reload's end line.
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
BASE="map vrtesthall; god; notarget; developer 1; vr_flat_autoreload 0; vr_flat_proc_reload 1; vr_flat_holsters 1; vr_flat_dual_reload 1; crosshair 0; wait5; setpos 0 300 25 0 90 0; wait5; impulse 148; wait2"
GIVE="impulse 174; wait5; impulse 154; wait5; give s 100; wait10; +attack; +offhandattack; wait300; -attack; -offhandattack; wait20; setpos 0 300 25 35 90 0; wait10"
R="vr_mock_key r down; wait2; vr_mock_key r up"
# (frames after R: put 0-18, first reload 18-157, pause 157-179, swap 179-197, second reload 197-336, pause 336-358, draw
# 358-376, back in its pose by 394: the default times, his promoted keys)
SHOTS="wait10; screenshot; wait28; screenshot; wait10; screenshot; wait142; screenshot; wait21; screenshot; wait18; screenshot; wait143; screenshot; wait26; screenshot"
bash $KIT/run.sh $AGENT -Clean -ExtraArgs -flatscreenmode -Script "$BASE; $GIVE; $R; $SHOTS; wait20; echo fdrl_strip: done; toggleconsole; quit" \
    -QuitOn "^fdrl_strip: done" -Timeout 180 -Filter "^(flat dual reload|fdrl_strip)" -Out dualreload_strip.png
