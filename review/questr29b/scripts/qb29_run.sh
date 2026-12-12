#!/bin/bash
# questr29b (questbugs' qb_run.sh + geomodquest3's wake key): one unattended Quest launch running the console file
# <cfg> (pushed as qb29.cfg); ends at "QR DONE" or a crash or <timeout> s; the wake key every 3 s (QR_WAKE=0: none).
# Usage: qb29_run.sh <run> <cfg> [timeout] [extra args]
export MSYS_NO_PATHCONV=1
ADB="C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe"
P=com.vittorioromeo.quakevr
S=C:/OHWorkspace/qvr-agents/docroll/scratch
DEV=/sdcard/Android/data/com.vittorioromeo.quakevr/files/quakevr
run=$1; cfg=$2; to=${3:-600}; extra=$4
mkdir -p $S/qb29_logs
L=$S/qb29_logs/$run.log
top=$($ADB shell dumpsys activity activities | grep -a "ResumedActivity:" | head -1)
case "$top" in
  *com.vittorioromeo.quakevr*|*com.oculus.vrshell*|*QuickActionsMenuActivity*|*com.oculus.systemux*|*com.oculus.shellenv*|*clearactivity*|"") ;;
  *) echo "STOPPED: another app is in front: $top"; exit 3 ;;
esac
$ADB shell input keyevent KEYCODE_WAKEUP
case "$($ADB shell dumpsys activity activities | grep -a -m1 -E "topResumedActivity|ResumedActivity:")" in
  *clearactivity*|*QuickActionsMenuActivity*) $ADB shell input keyevent KEYCODE_HOME ;;
esac
$ADB shell am broadcast -a com.oculus.vrpowermanager.prox_close > /dev/null 2>&1
bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh acquire questr29b 40 > /dev/null || { echo "STOPPED: lock"; exit 4; }
$ADB push $cfg /data/local/tmp/qb29.cfg | tail -1
$ADB shell "mv /data/local/tmp/qb29.cfg $DEV/qb29.cfg && chmod 0666 $DEV/qb29.cfg"
$ADB shell am force-stop $P
$ADB logcat -c
$ADB shell input keyevent KEYCODE_WAKEUP
$ADB shell am start -n $P/.QuakeVRActivity --es args "'-noconfigwrite -unattended $extra +exec qb29.cfg'" > /dev/null
$ADB logcat -v time -s QuakeVR:* DEBUG:* libc:* VrApi:I FenceChecker:W CompositorVR:W VrPowerManagerService:* lowmemorykiller:* lmkd:* ActivityManager:W > $L 2>&1 &
lp=$!
result="TIMEOUT"
while read -r kind line; do
  case "$kind" in
    TICK) [ "${QR_WAKE:-1}" != "0" ] && $ADB shell input keyevent KEYCODE_WAKEUP < /dev/null ;;
    MATCH) result="DONE" ;;
    FAIL) result="CRASH" ;;
  esac
done < <(bash C:/OHWorkspace/qvr-kit/wait_for.sh --log $L --match "QR DONE" --fail "Fatal signal|Abort message|lowmemorykiller|lmkd.*Kill" \
         --tick 3 --timeout $to)
kill $lp
$ADB shell am force-stop $P
echo "launch $run: $result $(date +%T)"
grep -aE "Fatal signal|Abort message|lowmemory|lmkd" $L | head -3 | cut -c1-200
