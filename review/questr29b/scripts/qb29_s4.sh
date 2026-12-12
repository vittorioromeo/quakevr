#!/bin/bash
# questr29b: item 1's A/B, two more rounds (the order rotated again): 5 launches an APK in all. Ends on "QR S4 END".
S=C:/OHWorkspace/qvr-agents/docroll/scratch
export QR_TIMEOUT=400
bash $S/qb29_session.sh S4 - R:texab N:texab B:texab N:texab B:texab R:texab
echo "QR S4 END" >> $S/qb29_session.log
