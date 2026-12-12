#!/bin/bash
# textweaks (questbugs' qb_apk_one.sh): the tree's release APK as F:/QVR-Work/textweaks/<tag>.apk; the log ends on
# "QR APK DONE" or "QR APK FAILED". Usage: twq_apk.sh <tag>
T=C:/OHWorkspace/qvr-agents/fs6base
W=F:/QVR-Work/textweaks
mkdir -p $W
LOG=$T/scratch/twq_apk_$1.log
export CMAKE_BUILD_PARALLEL_LEVEL=6
git -C $T log --oneline -1 > $LOG
git -C $T status --short | head -5 >> $LOG
bash $T/Android/release_apk.sh build >> $LOG 2>&1 || { echo "QR APK FAILED" >> $LOG; exit 1; }
cp $T/build-android-release/apk/QuakeVR.apk $W/$1.apk
md5sum $W/$1.apk >> $LOG
echo "QR APK DONE" >> $LOG
