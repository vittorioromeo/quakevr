#!/bin/bash
# questfinal: the timed launches, A B B A A B B A (4 each), the build swapped when it changes. Log qf_abba2.log, ended by
# "QF BURN DONE". automation_disable on every exit. Usage: qf_abba.sh [first run number] [order]
export MSYS_NO_PATHCONV=1
ADB="C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe -s 2G0YC1ZF7L01NQ"
S=C:/OHWorkspace/qvr-agents/round25/scratch
OUT=$S/qf_abba2.log
n=${1:-1}
order=${2:-A B B A A B B A}
now=$($ADB shell cat /data/local/tmp/questfinal/cache_now | tr -d '\r\n')
trap '$ADB shell am force-stop com.vittorioromeo.quakevr > /dev/null 2>&1; $ADB shell am broadcast -a com.oculus.vrpowermanager.automation_disable > /dev/null 2>&1; echo "QF BURN DONE $(date +%T)" >> $OUT' EXIT
echo "== start $(date +%T), on the headset: $now, order $order" >> $OUT
for X in $order; do
  bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh acquire questfinal 40 > /dev/null || { echo "STOP: lock" >> $OUT; exit 4; }
  if [ "$X" != "$now" ] || [ -n "$QF_FORCE" ]; then bash $S/qf_swap.sh $X >> $OUT 2>&1; now=$X; QF_FORCE=; fi
  bash $S/qf_run.sh b_${n}_$X burn 480 >> $OUT 2>&1
  [ $? -ge 3 ] && { echo "STOP: qf_run" >> $OUT; exit 5; }
  n=$((n + 1))
done
