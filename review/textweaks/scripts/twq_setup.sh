#!/bin/bash
# textweaks (questbugs' qb_setup.sh): the headset made the tree's: the lock, his backup (twq_backup.sh), the B APK
# installed over his (never an uninstall), the tree's data (quest_data_sync). Stops when Virtual Desktop is awake.
export MSYS_NO_PATHCONV=1
. C:/OHWorkspace/qvr-agents/fs6base/scratch/twq_dev.sh
T=C:/OHWorkspace/qvr-agents/fs6base
W=F:/QVR-Work/textweaks
SYNC="python C:/OHWorkspace/qvr-kit/scratch/quest_data_sync.py --tree $T --backup $W/data_backup --park /data/local/tmp/textweaks_parked"
f=$($ADB shell dumpsys activity activities | grep -a -m1 -E "topResumedActivity|ResumedActivity:" | tr -d '\r')
p=$($ADB shell dumpsys power | grep -a -o -m1 "mWakefulness=[A-Za-z]*" | tr -d '\r')
echo "before: $f / $p"
case "$f" in *VirtualDesktop*) [ "$p" = "mWakefulness=Awake" ] && { echo "STOP: Virtual Desktop awake (his)"; exit 5; } ;; esac
bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh acquire textweaks 40 || exit 4
bash $T/scratch/twq_backup.sh | tee $T/scratch/twq_backup.out
grep -q "BACKUP OK" $T/scratch/twq_backup.out || { echo "STOP: backup failed, nothing installed"; exit 6; }
$ADB install -r $W/${1:-B}.apk | tail -1
$SYNC plan 2>&1 | grep -a "^plan:"
$SYNC push 2>&1 | grep -a "^push:\|^cache:\|FAILED"
$SYNC verify 2>&1 | grep -a "^verify"
echo "SETUP DONE"
