# imgui_idsweep.sh <agent> -- every flat-screen ImGui tool opened in turn (the Reload, Dazzle, Weapon and Armour studios, the
# Arena Wave Editor, the Rig Studio with its hidden windows and Range of Motion) with vr_imgui_idcheck 2: every item of every
# frame checked for two with one ID (ImGui's "conflicting ID!" error, which needs the mouse on one), every closed header and
# tree node opened so what is under them is checked too (rsdual, 2026-11-30; vr_imgui.cpp). A tool passes when it opened and
# no clash was named while it was open. Ends on "imgui_idsweep: N passed, M failed".
# (Not reached: a tab not selected by default, the Rig Studio's Grips; rows shown only for some keys or tools.)
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
LOG="$S/imgui_idsweep.log"
# (the waits: frames for each window to draw, then for the opened headers to draw their items)
P="map vrtesthall; god; notarget; wait5; impulse 154; wait5; vr_imgui_idcheck 2"
P="$P; echo idsweep: reload; vr_reloadstudio open; wait20; vr_reloadstudio close; wait3"
P="$P; echo idsweep: dazzle; vr_dazzlestudio open; wait20; vr_dazzlestudio close; wait3"
P="$P; echo idsweep: weapon; vr_weaponstudio_open; wait20; vr_weaponstudio_close; wait3"
P="$P; echo idsweep: wave; vr_waveeditor; wait20; vr_waveeditor_close; wait3"
P="$P; echo idsweep: armour; vr_armourstudio_window open; wait20; vr_armourstudio_window close; wait3"
P="$P; echo idsweep: rig; vr_rigstudio; wait30; vr_rigstudio_panel posedata 1; vr_rigstudio_panel help 1; vr_rigstudio_panel prefs 1"
P="$P; vr_rigstudio_rom on; wait30; vr_rigstudio_close; wait3"
P="$P; vr_imgui_idcheck 0; echo idsweep: done; toggleconsole; quit"
bash $KIT/run.sh $AGENT -ExtraArgs -flatscreenmode -Script "$P" -QuitOn "^idsweep: done" -Timeout 240 \
    -Filter "^(idsweep|imgui|reloadstudio|dazzlestudio|rigstudio|weaponstudio|waveeditor|armourstudio)" > "$LOG" 2>&1
awk '
    /^idsweep: / { tool = $2; if (tool != "done") { order[++n] = tool } next }
    /^imgui: ID conflict/ { bad[tool]++; print "  " tool ": " $0; next }
    /^(reloadstudio: window open|dazzlestudio: window open|weaponstudio: open|waveeditor: open|armourstudio: window open|rigstudio: open)/ { opened[tool] = 1 }
    END {
        p = 0; f = 0
        for (i = 1; i <= n; i++) {
            t = order[i]
            ok = opened[t] && !bad[t]
            if (ok) p++; else f++
            printf "  %s %s%s\n", ok ? "PASS" : "FAIL", t, opened[t] ? (bad[t] ? " (" bad[t] " clashes)" : "") : " (did not open)"
        }
        if (n == 0) f++
        printf "imgui_idsweep: %d passed, %d failed\n", p, f
    }' "$LOG"
