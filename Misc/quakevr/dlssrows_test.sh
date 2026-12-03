#!/bin/bash
# dlssrows_test.sh <agent> -- building the menu's rows never starts a backend (leftovers1203): with Upscaling DLSS
# (vr_flat_upscale 4, his config's) in a headset session (the mock), Search's index built (every page, the Graphics >
# Scaling rows' DLSS and Frame Generation help among them: dlss::unavailableReason, dlssfg::unavailableReason; the
# same rows the Save Default warm-up and the menu paths build), then vr_dlss_started says NGX's start was never tried
# (it took ~0.3-3 s).
# Headless, no map. Ends on the verdict line "dlssrows_test: N passed, M failed"; exits 1 on a failure.
AGENT=${1:?worktree name}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
FAIL=0
PASS=0

OUT=$(bash $KIT/run.sh $AGENT -Script "vr_flat_upscale 4;vr_walltime start;vr_menu_search dlss;vr_walltime search;vr_dlss_started;toggleconsole;quit" \
    -Filter "^dlss|^vr_walltime|rror|CRASH" -QuitOn "^dlss_started:" -Timeout 120 2>&1 | grep -v "^$")
echo "$OUT" | grep "^vr_walltime search\|rror\|CRASH"
if echo "$OUT" | grep -q "^dlss_started: 0"; then
    PASS=$((PASS + 1))
else
    echo "dlssrows_test: FAIL the menu's rows started DLSS ($(echo "$OUT" | grep "^dlss_started"))"; FAIL=$((FAIL + 1))
fi
echo "dlssrows_test: $PASS passed, $FAIL failed"
[ $FAIL -eq 0 ]
