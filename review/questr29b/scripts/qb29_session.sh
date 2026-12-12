#!/bin/bash
# questr29b (questbugs' qb_session.sh): one headset session: <apk> installed over (or "-": as it is), prox_close at
# the start, automation_disable on every exit (trap); each item "<scene>" or "<apk tag>:<scene>" (the APK installed
# over before that launch: interleaved A/B) its own launch (qb29_run.sh, scratch/qb29_<scene>.cfg), stopping at once
# when another app is in front or Virtual Desktop is awake (his). The log: scratch/qb29_session.log, each session
# ended by "QR SESSION DONE <tag>". Usage: qb29_session.sh <tag> <apk|-> <item> [<item> ...]
export MSYS_NO_PATHCONV=1
ADB="C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe"
S=C:/OHWorkspace/qvr-agents/docroll/scratch
W=F:/QVR-Work/questr29b
P=com.vittorioromeo.quakevr
OUT=$S/qb29_session.log
tag=$1; apk=$2; shift; shift
trap '$ADB shell am force-stop $P > /dev/null 2>&1; $ADB shell am broadcast -a com.oculus.vrpowermanager.automation_disable > /dev/null 2>&1; echo "proximity: automation_disable sent $(date +%T)" >> $OUT; echo "QR SESSION DONE $tag" >> $OUT' EXIT
fg() { $ADB shell dumpsys activity activities | grep -a -m1 -E "topResumedActivity|ResumedActivity:" | tr -d '\r'; }
pw() { $ADB shell dumpsys power | grep -a -o -m1 "mWakefulness=[A-Za-z]*" | tr -d '\r'; }
f=$(fg); p=$(pw)
echo "== session $tag $(date +%T): before: $f / $p" >> $OUT
case "$f" in *VirtualDesktop*) [ "$p" = "mWakefulness=Awake" ] && { echo "STOP: Virtual Desktop awake (his)" >> $OUT; exit 5; } ;; esac
bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh acquire questr29b 40 >> $OUT || { echo "STOP: lock" >> $OUT; exit 4; }
$ADB shell input keyevent KEYCODE_WAKEUP
case "$(fg)" in *VirtualDesktop*) $ADB shell input keyevent KEYCODE_HOME ;; esac
inst() {
  $ADB shell am force-stop $P
  echo "install $1: $($ADB install -r $W/$1.apk | tail -1)" >> $OUT
}
[ -n "$apk" ] && [ "$apk" != "-" ] && inst $apk
$ADB shell am broadcast -a com.oculus.vrpowermanager.prox_close > /dev/null 2>&1
echo "proximity: prox_close sent $(date +%T)" >> $OUT
n=0
for item in "$@"; do
  n=$((n+1))
  sc=$item; a=""
  case "$item" in *:*) a=${item%%:*}; sc=${item#*:} ;; esac
  [ -n "$a" ] && inst $a
  bash $S/qb29_run.sh ${tag}_${n}_${a:+${a}_}$sc $S/qb29_$sc.cfg ${QR_TIMEOUT:-600} >> $OUT 2>&1
  r=$?
  [ $r -ge 3 ] && { echo "STOP: qb29_run exit $r" >> $OUT; break; }
done
