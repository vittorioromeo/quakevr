#!/bin/bash
# questr29 session 8: the P APK (the branch + the look's two shader probes), the probe scene twice. Ends on "QR S8 DONE".
S=C:/OHWorkspace/qvr-agents/docroll/scratch
export QR_TIMEOUT=400
bash $S/qr29_session.sh S8 - P:probe probe
echo "QR S8 DONE" >> $S/qr29_session.log
