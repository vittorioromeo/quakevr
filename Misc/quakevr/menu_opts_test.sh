#!/bin/bash
# menu_opts_test.sh <agent> -- his flat-screen menu feedback of 2026-12-05, items 1, 2, 4, 5 (menuopts; Quake/vr/
# vr_menu_opts_test.inc, `menu_vr optstest`): Visor Panel Size dimmed unless the HUD is the visor; one Player Markers row
# (Off / Dimmed Markers / Edge Arrow) over vr_coop_markers and vr_coop_markers_hidden, both ways; Menu Mouse, Console
# Alpha, Darken Console and Live Preview on Advanced Settings > HUD and Menus > Menu, not Options; the grass rows under
# Display and Graphics' Ambient header. Headless, no map; the run ends on "menu_opts_test: N passed, M failed".
AGENT=${1:?agent}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
bash $KIT/run.sh $AGENT -Script "menu_vr optstest; toggleconsole; quit" -QuitOn "^menu_opts_test: [0-9]+ passed" \
    -Timeout 120 -Filter "^menu_opts_test|rror|CRASH" 2>&1 | grep -v "^$" | tee /dev/stderr | grep -q "^menu_opts_test: [1-9][0-9]* passed, 0 failed"
