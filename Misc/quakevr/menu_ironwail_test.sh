#!/bin/bash
# menu_ironwail_test.sh <agent> -- Ironwail's own options on the VR menu's pages as our own rows (Quake/vr/
# vr_menu_instances.inc ironwailTest_f, `vr_menu_ironwail_test`; archive/ROUND26.md, "ironwailrows"): Mouse Speed, Field Of View,
# Always Run, View Bob and Animations changed -> the row marked (*) and on Changed Settings -> Reset This Page (pressed
# twice) puts every setting of it back; Search finds each by its label and its cvar's name and opens its row; the page's
# filter panel keeps it. Headless, fast mode, no map; the run ends on the test's verdict line.
# With "shot" as the second argument: Mouse Speed changed on its page, a screenshot for review (scratch/menu_ironwail.png).
AGENT=${1:?agent}
KIT=C:/OHWorkspace/qvr-kit
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch/menu_ironwail
mkdir -p "$S"
if [ "$2" = "shot" ]; then
    SCRIPT="wait5;menu_vr;wait5;vr_menu_ironwail_test show;wait10;screenshot;wait5;vr_menu_ironwail_test restore;echo menu_ironwail: shot done"
    bash $KIT/run.sh $AGENT -Script "$SCRIPT" -QuitOn "^menu_ironwail: shot done" -Timeout 120 -Out "$S/shot.png" \
        -Filter "^menu_ironwail" > "$S/shot.log" 2>&1
    grep -E "^menu_ironwail" "$S/shot.log" | tail -5
    exit 0
fi
SCRIPT="wait5;vr_menu_ironwail_test"
bash $KIT/run.sh $AGENT -Script "$SCRIPT" -QuitOn "^menu_ironwail: [0-9]+ passed" -Timeout 120 \
    -Filter "^menu_ironwail" > "$S/run.log" 2>&1
grep -E "^menu_ironwail" "$S/run.log" | grep -v ": PASS " | tail -20
