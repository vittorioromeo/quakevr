#!/bin/bash
# revquest (questr29's qr29_apk.sh): the tree's release APK as F:/QVR-Work/revquest/<tag>.apk; the log ends on
# "RQ APK DONE" or "RQ APK FAILED". Usage: rq_apk.sh <tag> [1: the tests in]
T=C:/OHWorkspace/qvr-agents/round25
W=F:/QVR-Work/revquest
mkdir -p $W
LOG=$T/scratch/rq_apk_$1.log
export CMAKE_BUILD_PARALLEL_LEVEL=8
export QVR_ANDROID_TESTS=${2:-0}
git -C $T log --oneline -1 > $LOG
bash $T/Android/release_apk.sh build $T/build-android-$1 >> $LOG 2>&1 || { echo "RQ APK FAILED" >> $LOG; exit 1; }
cp $T/build-android-$1/apk/QuakeVR.apk $W/$1.apk
md5sum $W/$1.apk >> $LOG
echo "RQ APK DONE" >> $LOG
