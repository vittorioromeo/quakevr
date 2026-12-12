#!/bin/bash
# questr29: the rest of the headset runs, one session after the other (each its own prox_close / automation_disable):
# S3 the carve scenes again, S4 the smoke scenes, S5 carvetex's A/B (B = the branch, R = its world-shader part
# reverted), the APKs interleaved. The log ends on "QR CHAIN DONE".
S=C:/OHWorkspace/qvr-agents/docroll/scratch
export QR_TIMEOUT=400
bash $S/qr29_session.sh S3 - perf_vrstart perf_e1m1 sweep_e1m1 sweep_vrstart perf_vrstart sweep_e1m1
bash $S/qr29_session.sh S4 - smoke_drill smoke_melee smoke_save
bash $S/qr29_session.sh S5 - B:texab R:texab B:texab R:texab B:texab R:texab
echo "QR CHAIN DONE" >> $S/qr29_session.log
