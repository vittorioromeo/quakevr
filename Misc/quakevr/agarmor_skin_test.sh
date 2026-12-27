#!/bin/bash
# agarmor_skin_test.sh <agent>: vr_agarmor_skin_check (vr_agarmor_check.cpp): the player's four builds, bare and with
# bracers, elbows and knees at 0, 40, 90 and 140 degrees, the hands rolled both ways: no skin out past the limbs' plates,
# no slit between two plates' feet (elbowbend: a row of skin-coloured dots along the upper arm's seam). About 10 s.
bash C:/OHWorkspace/qvr-kit/run.sh "${1:?agent}" -Timeout 150 -QuitOn 'agarmor skin: [0-9]+ passed' \
    -Filter 'agskin: FAIL|agarmor skin: |ENGINE CRASH|Host_Error' -Script 'map start;wait20;vr_agarmor_skin_check;toggleconsole;quit'
