#!/bin/bash
# questr29 item 5: the R APK (carvetex's world-shader part reverted locally), then the sources put back as committed.
T=C:/OHWorkspace/qvr-agents/docroll
python $T/scratch/qr29_revert_tex.py apply
bash $T/scratch/qr29_apk.sh R
r=$?
python $T/scratch/qr29_revert_tex.py restore
git -C $T status --short | head -5
echo "QR R BUILD END $r" >> $T/scratch/qr29_apk_R.log
