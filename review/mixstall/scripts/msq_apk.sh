#!/bin/bash
# mixstall (questbugs' qb_apk_one.sh): the tree's release APK as F:/QVR-Work/mixstall/<tag>.apk; the log ends on
# "QR APK DONE" or "QR APK FAILED". Usage: msq_apk.sh <tag>
T=C:/OHWorkspace/qvr-agents/docroll
W=F:/QVR-Work/mixstall
mkdir -p $W
LOG=$T/scratch/msq_apk_$1.log
export CMAKE_BUILD_PARALLEL_LEVEL=6
git -C $T log --oneline -1 > $LOG
git -C $T status --short | head -5 >> $LOG
bash $T/Android/release_apk.sh build >> $LOG 2>&1 || { echo "QR APK FAILED" >> $LOG; exit 1; }
cp $T/build-android-release/apk/QuakeVR.apk $W/$1.apk
md5sum $W/$1.apk >> $LOG
echo "QR APK DONE" >> $LOG
