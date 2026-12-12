#!/bin/bash
# questr29b: the last headset step, after qb29_restore.sh: the md5s checked once more (every .sav line of before
# against now), every save pulled again and compared byte for byte with the backup, what still differs named by
# folder, the folders the sync made gone from the app's data, automation_disable, the lock released.
export MSYS_NO_PATHCONV=1
ADB="C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe"
S=C:/OHWorkspace/qvr-agents/docroll/scratch
W=F:/QVR-Work/questr29b
B=$W/backup
FILES=/sdcard/Android/data/com.vittorioromeo.quakevr/files
bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh acquire questr29b 10 | cut -c1-80
$ADB shell am force-stop com.vittorioromeo.quakevr
bash $S/qb29_backup.sh verify | head -3
grep '\.sav$' $B/md5_before.txt > $B/sav_before.txt
grep '\.sav$' $B/md5_now.txt > $B/sav_now.txt
echo "saves: $(wc -l < $B/sav_before.txt) before, $(wc -l < $B/sav_now.txt) now"
cmp $B/sav_before.txt $B/sav_now.txt && echo "SAVES MD5-IDENTICAL"
bash $S/qb29_backup.sh bytes | tail -3
grep -v "/logs/" $B/md5_before.txt > $B/nolog_before.txt
grep -v "/logs/" $B/md5_now.txt > $B/nolog_now.txt
cmp -s $B/nolog_before.txt $B/nolog_now.txt && echo "ALL NON-LOG FILES MD5-IDENTICAL ($(wc -l < $B/nolog_now.txt) files)"
echo "differing lines by folder:"; grep '^[<>]' $B/md5_diff.txt | awk '{print $1, $3}' | sed 's#/[^/]*$##' | sort | uniq -c | sed 's#/sdcard/Android/data/com.vittorioromeo.quakevr/files/##' | head -12
echo "folders the sync made, now: $($ADB shell "ls -d $FILES/quakevr/sound/vr/drill $FILES/quakevr/xr_layers $FILES/quakevr/poserec 2>&1" | tr -d '\r' | grep -c 'No such')/3 gone"
path=$($ADB shell pm path com.vittorioromeo.quakevr | head -1 | sed 's/^package://' | tr -d '\r')
$ADB pull "$path" $W/installed_final.apk | tail -1 | cut -c1-60
md5sum $W/installed_final.apk $B/installed_before.apk | cut -c1-34
$ADB shell "ls /data/local/tmp/questr29b_parked/" | tr -d '\r' | tr '\n' ' ' | cut -c1-400; echo
$ADB shell am broadcast -a com.oculus.vrpowermanager.automation_disable | tail -1
bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh release questr29b | cut -c1-60
$ADB shell dumpsys activity activities | grep -a -m1 -E "topResumedActivity" | cut -c1-120
$ADB shell dumpsys power | grep -a -o -m1 "mWakefulness=[A-Za-z]*"
$ADB shell dumpsys package com.vittorioromeo.quakevr | grep -aE "versionName" | head -1
echo "QB FINAL DONE"
