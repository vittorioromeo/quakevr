#!/bin/bash
# revquest: one headset session (each item its own launch), prox_close at the start, automation_disable on every exit.
# Usage: rq_session.sh <tag> <scene> [<scene> ...]; log scratch/rq_session.log, ended by "RQ SESSION DONE <tag>"
export MSYS_NO_PATHCONV=1
ADB="C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe -s 2G0YC1ZF7L01NQ"
S=C:/OHWorkspace/qvr-agents/round25/scratch
OUT=$S/rq_session.log
tag=$1; shift
trap '$ADB shell am force-stop com.vittorioromeo.quakevr > /dev/null 2>&1; $ADB shell am broadcast -a com.oculus.vrpowermanager.automation_disable > /dev/null 2>&1; echo "automation_disable sent $(date +%T)" >> $OUT; echo "RQ SESSION DONE $tag" >> $OUT' EXIT
f=$($ADB shell dumpsys activity activities | grep -a -m1 -E "topResumedActivity|ResumedActivity:" | tr -d '\r')
p=$($ADB shell dumpsys power | grep -a -o -m1 "mWakefulness=[A-Za-z]*" | tr -d '\r')
echo "== session $tag $(date +%T): before: $f / $p" >> $OUT
case "$f" in *VirtualDesktop*) [ "$p" = "mWakefulness=Awake" ] && { echo "STOP: Virtual Desktop awake (his)" >> $OUT; exit 5; } ;; esac
bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh acquire revquest 40 >> $OUT || { echo "STOP: lock" >> $OUT; exit 4; }
n=0
for sc in "$@"; do
  n=$((n+1))
  bash $S/rq_run.sh ${tag}_${n}_$sc $sc ${RQ_TIMEOUT:-240} >> $OUT 2>&1
  r=$?; case "$sc" in pix_*|xplat) python $S/rq_pull.py ${tag}_${n}_$sc >> $OUT 2>&1 ;; esac
  [ $r -ge 3 ] && { echo "STOP: rq_run exit $r" >> $OUT; break; }
done
