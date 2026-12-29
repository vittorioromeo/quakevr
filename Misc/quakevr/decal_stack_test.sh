#!/usr/bin/env bash
# decal_stack_test.sh <agent> [kit] - pools piled on top of each other and next to each other never leave holes in
# the older ones (1.0.1: gibs' pools piled up left square, grid-cell holes in those under them).
#
# vrfiringrange's start, looking at the floor 96 units ahead: 3 pools stacked on one spot (vr_decal_stress 3 112
# stack), shot once spread (and again, as a control); then pools and splatters clustered round the spot
# (vr_decal_stress 64 24 cluster, 6 times), shot half a second later. The splatters bake almost
# immediately. Keep enough pools live to cross 64 marks, within the current 128 limit. Once the pools bake, the
# same again on the layer: a shot, its control, 6 more bursts, a shot once those are baked too (baked against baked: a
# baked pool's rim is a little coarser than a live one's, 92 pixels lighter by itself). The marks multiply the texture,
# so more marks only darken a pixel: decal_stack_check.py fails on pixels lighter after the new marks (an older mark
# gone under them). Exit 0 pass, 1 holes, 2 the run failed. Before the fix (the newest 64 of each grid bucket listed):
# about 10200 pixels lighter, in cell-edged patches; after: under 20 (the wet blood's glints, a few pixels each).
#
# Nothing else may move in the shots (2026-12-22: 19 to 655 pixels lighter, on and off: the map's grunt idling at the
# left edge, its shadow and the wrist gadget's screen, each only partly masked by the one control shot; "nomonsters" is
# AD's and Copper's, id1's monsters don't read it): the entities undrawn, the status bar in the gadget's place.
set -u
agent="${1:?usage: decal_stack_test.sh <agent> [kit]}"
kit="${2:-C:/OHWorkspace/qvr-kit}"
here="$(dirname "$0")"
shots="$kit/bases/$agent/qbase${QVR_LANE:+.lane$QVR_LANE}/quakevr/screenshots"
shot() { echo "cl_screenshotname screenshots/stack_$1;screenshot;wait5"; }
bursts="$(for i in {1..6}; do printf 'vr_decal_stress 64 24 cluster;wait2;'; done)"
script="map vrfiringrange;wait60;r_drawentities 0;vr_hud_mode 0;vr_mock_look 35 0;wait30;vr_decal_stress 3 112 stack;wait490"
script="$script;$(shot before);$(shot control);${bursts}wait30;vr_decal_count;$(shot live);wait900"
script="$script;$(shot bbefore);$(shot bcontrol);${bursts}wait900;$(shot baked)"
script="$script;r_drawentities 1;vr_hud_mode 1;toggleconsole;quit"
log="$(bash "$kit/run.sh" "$agent" -Clean -Script "$script" -Filter "decals:|world decal grid|longest list" -Out decal_stack.png)" || exit 2
echo "$log"
code=0
# Require a stack beyond the grid's old limit even when splatters bake immediately.
most="$(echo "$log" | tr '\r\n' '  ' | sed -n 's/.*[^0-9]\([0-9][0-9]*\) *the *most *in *one.*/\1/p')"
if [ "${most:-0}" -gt 64 ] && [[ "$log" == *"0 marks left out whole"* ]]; then echo "PASS: $most live marks in one cell"
else echo "FAIL: ${most:-no} live marks in one cell, need over 64 and no marks left out"; code=1; fi
echo "live:"
python "$here/decal_stack_check.py" "$shots/stack_before0000.png" "$shots/stack_live0000.png" "$shots/stack_control0000.png" || code=1
echo "baked:"
python "$here/decal_stack_check.py" "$shots/stack_bbefore0000.png" "$shots/stack_baked0000.png" "$shots/stack_bcontrol0000.png" || code=1
exit $code
