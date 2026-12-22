#!/bin/bash
# doom_quit_test.sh <agent> -- Doom on the wrist gadget ends when it is told to (qvr_doom.dll's qvr_doom_shutdown: it saves
# its settings, then leaves): restarted while it runs, then the game quits with it running. The DLL once looped for ever
# there (its glue built without QVR_DOOM_GLUE: its vfprintf called itself), so a quit hung the game. Headless, flat or
# not is the same; ends on "doom_quit_test: N passed, M failed".
AGENT=${1:?agent}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
QT_NAME=doom_quit_test
source "$(dirname "$0")/qvrtest.sh"
OUT=$(bash "$KIT/run.sh" "$AGENT" -Timeout 60 -Filter "^Doom: |exit=|TIMEOUT|DQ_" \
    -Script "map e1m1;wait30;vr_doom;wait200;vr_doom_restart;wait100;vr_doom_info;echo DQ_QUIT;toggleconsole;quit" 2>&1 | tr -d '\r')
echo "$OUT" | grep -v "^$"
# (The console wraps at its width: with a long folder's path "started" is on the next line. The lines read as one.)
check "$(tr '\n' ' ' <<< "$OUT" | grep -qE "Doom: [^)]*\) +started" && echo 1 || echo 0)" "Doom started"
check "$(grep -q "^Doom: running" <<< "$OUT" && grep -q DQ_QUIT <<< "$OUT" && echo 1 || echo 0)" "restarted while it ran, and running again"
check "$(grep -q "^exit=0" <<< "$OUT" && ! grep -q TIMEOUT <<< "$OUT" && echo 1 || echo 0)" "the game quits with Doom running"
verdict
exit $fail
