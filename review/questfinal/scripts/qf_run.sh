#!/bin/bash
# questfinal: one unattended Quest launch of scratch/qf_<scene>.cfg; ends at "QF DONE", a crash or <timeout> s; the wake
# key every 3 s. Log scratch/qf_logs/<run>.log. Usage: qf_run.sh <run> <scene> [timeout]
export MSYS_NO_PATHCONV=1
ADB="C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe -s 2G0YC1ZF7L01NQ"
P=com.vittorioromeo.quakevr
S=C:/OHWorkspace/qvr-agents/round25/scratch
DEV=/sdcard/Android/data/$P/files/quakevr
run=$1; cfg=$S/qf_$2.cfg; to=${3:-420}
mkdir -p $S/qf_logs
L=$S/qf_logs/$run.log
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
bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh acquire questfinal 40 > /dev/null || { echo "STOPPED: lock"; exit 4; }
$ADB push $cfg /data/local/tmp/qf.cfg > /dev/null
$ADB shell "mv /data/local/tmp/qf.cfg $DEV/qf.cfg && chmod 0666 $DEV/qf.cfg"
$ADB shell am force-stop $P
$ADB logcat -c
$ADB shell input keyevent KEYCODE_WAKEUP
$ADB shell am start -n $P/.QuakeVRActivity --es args "'-noconfigwrite -unattended +exec qf.cfg'" > /dev/null
$ADB logcat -v time -s QuakeVR:* DEBUG:* libc:* VrApi:I VrPowerManagerService:* lowmemorykiller:* lmkd:* ActivityManager:W > $L 2>&1 &
lp=$!
result="TIMEOUT"
tick=0
while read -r kind line; do
  case "$kind" in
    TICK) $ADB shell input keyevent KEYCODE_WAKEUP < /dev/null
          tick=$((tick + 1))
          if [ -n "$QF_MEM" ] && [ $((tick % 10)) = 1 ]; then
            echo "$(date +%T) $($ADB shell dumpsys meminfo $P < /dev/null | grep -aE "TOTAL PSS|Native Heap:|Graphics:|Private Other:|Unknown" | tr -s ' \r\n' ' ')" >> $S/qf_logs/$run.mem
          fi ;;
    MATCH) result="DONE" ;;
    FAIL) result="CRASH" ;;
  esac
done < <(bash C:/OHWorkspace/qvr-kit/wait_for.sh --log $L --match "QF DONE" --fail "Fatal signal|Abort message|lowmemorykiller|lmkd.*Kill" \
         --tick 3 --timeout $to)
kill $lp
$ADB shell am force-stop $P
echo "launch $run: $result $(date +%T)"
grep -aE "Fatal signal|Abort message|lowmemory|lmkd" $L | head -3 | cut -c1-200
