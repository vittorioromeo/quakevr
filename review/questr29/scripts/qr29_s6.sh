#!/bin/bash
# questr29 session 6: the sound folders the kit's sync skipped pushed (qr29_newdirs.py), then the drill's smoke again
# on the B APK with the bit in the floor. The log ends on "QR S6 DONE".
S=C:/OHWorkspace/qvr-agents/docroll/scratch
bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh acquire questr29 40 > /dev/null
python $S/qr29_newdirs.py push | tail -2 > $S/qr29_newdirs.out 2>&1
export QR_TIMEOUT=300
bash $S/qr29_session.sh S6 - B:smoke_drill2
echo "QR S6 DONE" >> $S/qr29_session.log
