#!/bin/bash
# questr29b: the headset runs, one session after the other (each its own prox_close / automation_disable):
#  S1 the data check (N: vrstart and e1m1 loaded once; N's programs made),
#  S2 item 1's A/B: B = origin/next, R = carvetex's world-shader part reverted, N = this branch; the APKs installed
#     over each other between launches, the order rotated (the headset warms up over a session),
#  S3 item 2: vrstart's blast frame, B against N.
# The log (scratch/qb29_session.log) ends on "QR CHAIN DONE".
S=C:/OHWorkspace/qvr-agents/docroll/scratch
export QR_TIMEOUT=400
bash $S/qb29_session.sh S1 N data
bash $S/qb29_session.sh S2 - B:texab R:texab N:texab R:texab N:texab B:texab N:texab B:texab R:texab
bash $S/qb29_session.sh S3 - B:sound N:sound B:sound N:sound B:sound N:sound
echo "QR CHAIN DONE" >> $S/qb29_session.log
