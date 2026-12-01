#!/bin/bash
# dlss_nr_test.sh <agent> -- DLSS 5 through a player's own injector (Quake/vr/vr_dlssnr.cpp; TEMPORAL.md 9c.4 (a), 9c.8),
# any machine, nothing downloaded, the game's own folder never touched:
#  1. vr_dlss_nr_test in a fresh test folder (<worktree>/scratch/dlss_nr/<time>): no injector (the row dimmed with the
#     reason pointing at TEMPORAL's instructions, On refused, nothing written), mainline OptiScaler (no [DlssNr]), a fake
#     OptiScaler_DLSSNR (an empty OptiScaler.dll, a sample OptiScaler.ini, an empty nvngx_dlssnr.dll): found, the row Off
#     as its ini, On/Off writing only [DlssNr]'s Enabled value (byte for byte), a backup made once, the ini read back,
#     the key added when missing, NVIDIA's RTX 50 rule on cards' names;
#  2. the row's mode, flat-screen play and with the (mock) headset: flat only (hidden in VR under Hide, greyed under
#     Grey; never dimmed as the other mode on the flat screen).
# Each run ends on its verdict line; the script prints "dlss_nr_test.sh: N passed, M failed".
AGENT=${1:?agent}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
TREE=C:/OHWorkspace/qvr-agents/$AGENT
DIR=$TREE/scratch/dlss_nr/$(date +%s)
fails=0
F='^dlss_nr|^MMODE\|[0-9]+\|DLSS 5|CRASH|^Error'
# (menu_vr; wait5: the menu up and the mode settled before its rows are listed, as menu_mode_check.sh does)
M='vr_menu_level 2; menu_vr; wait5; menu_vr modes; echo dlss_nr_modes: done'
bash $KIT/run.sh $AGENT -ExtraArgs "-flatscreenmode" -Script "vr_dlss_nr_test $DIR; vr_dlss_nr_status; $M" \
    -QuitOn "^dlss_nr_modes: done" -Timeout 120 -Filter "$F" 2>&1 | grep -v "^$" > $TREE/scratch/dlss_nr_flat.txt
cat $TREE/scratch/dlss_nr_flat.txt
grep -q "^dlss_nr_test: [1-9][0-9]* passed, 0 failed" $TREE/scratch/dlss_nr_flat.txt || fails=$((fails + 1))
grep -q "^MMODE|[0-9]*|DLSS 5 Neural Rendering|flat|0" $TREE/scratch/dlss_nr_flat.txt || { echo "flat: the row not flat-only and live"; fails=$((fails + 1)); }
bash $KIT/run.sh $AGENT -Script "$M" -QuitOn "^dlss_nr_modes: done" -Timeout 120 -Filter "$F" 2>&1 | grep -v "^$" > $TREE/scratch/dlss_nr_vr.txt
cat $TREE/scratch/dlss_nr_vr.txt
grep -q "^MMODE|[0-9]*|DLSS 5 Neural Rendering|flat|1" $TREE/scratch/dlss_nr_vr.txt || { echo "VR: the row not the other mode's"; fails=$((fails + 1)); }
echo "dlss_nr_test.sh: $((3 - fails)) passed, $fails failed"
[ $fails -eq 0 ]
