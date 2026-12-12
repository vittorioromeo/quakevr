#!/bin/bash
# revquest (questr29's qr29_run.sh): one unattended Quest launch running the console file rq_<scene>.cfg; ends at
# "QR DONE" or a crash or <timeout> s; the wake key every 3 s. Usage: rq_run.sh <run> <scene> [timeout]
export MSYS_NO_PATHCONV=1
ADB="C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe -s 2G0YC1ZF7L01NQ"
P=com.vittorioromeo.quakevr
S=C:/OHWorkspace/qvr-agents/round25/scratch
DEV=/sdcard/Android/data/com.vittorioromeo.quakevr/files/quakevr
run=$1; cfg=$S/rq_$2.cfg; to=${3:-240}
mkdir -p $S/rq_logs
L=$S/rq_logs/$run.log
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
bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh acquire revquest 40 > /dev/null || { echo "STOPPED: lock"; exit 4; }
$ADB push $cfg /data/local/tmp/rq.cfg > /dev/null
$ADB shell "mv /data/local/tmp/rq.cfg $DEV/rq.cfg && chmod 0666 $DEV/rq.cfg"
$ADB shell am force-stop $P
$ADB logcat -c
$ADB shell input keyevent KEYCODE_WAKEUP
$ADB shell am start -n $P/.QuakeVRActivity --es args "'-noconfigwrite -unattended +exec rq.cfg'" > /dev/null
$ADB logcat -v time -s QuakeVR:* DEBUG:* libc:* VrApi:I VrPowerManagerService:* lowmemorykiller:* lmkd:* ActivityManager:W > $L 2>&1 &
lp=$!
result="TIMEOUT"
while read -r kind line; do
  case "$kind" in
    TICK) $ADB shell input keyevent KEYCODE_WAKEUP < /dev/null ;;
    MATCH) result="DONE" ;;
    FAIL) result="CRASH" ;;
  esac
done < <(bash C:/OHWorkspace/qvr-kit/wait_for.sh --log $L --match "QR DONE" --fail "Fatal signal|Abort message|lowmemorykiller|lmkd.*Kill" \
         --tick 3 --timeout $to)
kill $lp
$ADB shell am force-stop $P
echo "launch $run: $result $(date +%T)"
grep -aE "Fatal signal|Abort message|lowmemory|lmkd" $L | head -3 | cut -c1-200
