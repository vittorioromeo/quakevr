#!/bin/bash
# questr29b (questbugs' qb_restore.sh): the headset given back: his APK (md5-checked), his data and cache
# (quest_data_sync restore), my files parked, every save/config the launches rewrote put back from the backup (the
# test's copy parked), new files parked, the md5s checked, automation_disable, the lock released. Nothing deleted.
export MSYS_NO_PATHCONV=1
ADB="C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe"
T=C:/OHWorkspace/qvr-agents/docroll
W=F:/QVR-Work/questr29b
B=$W/backup
P=com.vittorioromeo.quakevr
FILES=/sdcard/Android/data/com.vittorioromeo.quakevr/files
DEV=$FILES/quakevr
PARK=/data/local/tmp/questr29b_parked
bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh acquire questr29b 40 > /dev/null
$ADB shell am force-stop $P
$ADB install -r -d $B/installed_before.apk | tail -1
path=$($ADB shell pm path $P | head -1 | sed 's/^package://' | tr -d '\r')
$ADB pull "$path" $W/installed_after.apk | tail -1
md5sum $W/installed_after.apk $B/installed_before.apk
python C:/OHWorkspace/qvr-kit/scratch/quest_data_sync.py restore --tree $T --backup $W/data_backup --park $PARK 2>&1 | tail -3
python C:/OHWorkspace/qvr-kit/scratch/quest_data_sync.py verify --tree $T --backup $W/data_backup --park $PARK 2>&1 | tail -2
$ADB shell "mkdir -p $PARK/mine $PARK/test_saves"
$ADB shell "cd $DEV && for f in qb29* xplat_*; do [ -e \"\$f\" ] && mv \"\$f\" $PARK/mine/; done; ls $PARK/mine | wc -l"
bash $T/scratch/qb29_backup.sh verify
stamp=$(date +%s)
grep "^>" $B/md5_diff.txt | awk '{print $3}' > $B/differ_now.txt
grep "^<" $B/md5_diff.txt | awk '{print $3}' > $B/differ_before.txt
while read -r f; do
  [ -n "$f" ] || continue
  case "$f" in */logs/*|*qvr_openxr*) continue ;; esac
  rel=${f#$FILES/}
  b=$(basename "$rel")
  if grep -qF " $f" $B/md5_before.txt; then
    src=$B/saves/$rel
    [ -f "$src" ] || { echo "CHANGED, NO BACKUP: $rel"; continue; }
    $ADB push "$src" /data/local/tmp/qb29_restore.tmp < /dev/null > /dev/null
    $ADB shell "mv '$f' '$PARK/test_saves/$b.$stamp' && mv /data/local/tmp/qb29_restore.tmp '$f' && chmod 666 '$f' && echo restored $rel" < /dev/null
  else
    $ADB shell "mv '$f' '$PARK/test_saves/$b.$stamp' && echo 'new file parked: $rel'" < /dev/null
  fi
done < $B/differ_now.txt
# (a file of before that is gone now: back from the backup when I have it)
while read -r f; do
  [ -n "$f" ] || continue
  case "$f" in */logs/*|*qvr_openxr*) continue ;; esac
  grep -qxF "$f" $B/differ_now.txt && continue
  rel=${f#$FILES/}
  src=$B/saves/$rel
  [ -f "$src" ] || { echo "GONE, NO BACKUP: $rel"; continue; }
  $ADB push "$src" /data/local/tmp/qb29_restore.tmp < /dev/null > /dev/null
  $ADB shell "mv /data/local/tmp/qb29_restore.tmp '$f' && chmod 666 '$f' && echo 'put back (was gone): $rel'" < /dev/null
done < $B/differ_before.txt
bash $T/scratch/qb29_backup.sh verify
echo "left differing (not logs): $(grep '^[<>]' $B/md5_diff.txt | grep -v '/logs/\|qvr_openxr' | wc -l)"
echo "saves differing: $(grep '^[<>]' $B/md5_diff.txt | grep -c '\.sav$')"
$ADB shell am broadcast -a com.oculus.vrpowermanager.automation_disable | tail -1
bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh release questr29b
$ADB shell dumpsys activity activities | grep -a -m1 -E "topResumedActivity"
echo "RESTORE DONE"
