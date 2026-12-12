#!/bin/bash
# questr29: the last headset step: the sound folders pushed by hand parked again, the md5s checked once more (every
# .sav line of before against now), what still differs named by folder, automation_disable, the lock released.
export MSYS_NO_PATHCONV=1
ADB="C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe"
S=C:/OHWorkspace/qvr-agents/docroll/scratch
B=F:/QVR-Work/questr29/backup
bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh acquire questr29 10 | cut -c1-80
python $S/qr29_newdirs.py park
$ADB shell "ls -d /sdcard/Android/data/com.vittorioromeo.quakevr/files/quakevr/sound/vr/drill 2>&1 | tail -1"
bash $S/qr29_backup.sh verify | head -3
grep '\.sav$' $B/md5_before.txt > $B/sav_before.txt
grep '\.sav$' $B/md5_now.txt > $B/sav_now.txt
echo "saves: $(wc -l < $B/sav_before.txt) before, $(wc -l < $B/sav_now.txt) now"
cmp $B/sav_before.txt $B/sav_now.txt && echo "SAVES MD5-IDENTICAL"
grep -v "/logs/" $B/md5_before.txt > $B/nolog_before.txt
grep -v "/logs/" $B/md5_now.txt > $B/nolog_now.txt
cmp $B/nolog_before.txt $B/nolog_now.txt && echo "ALL NON-LOG FILES MD5-IDENTICAL ($(wc -l < $B/nolog_now.txt) files)"
echo "differing lines by folder:"; grep '^[<>]' $B/md5_diff.txt | awk '{print $1, $3}' | sed 's#/[^/]*$##' | sort | uniq -c | sed 's#/sdcard/Android/data/com.vittorioromeo.quakevr/files/##' | head -12
$ADB shell "ls /data/local/tmp/questr29_parked/ /data/local/tmp/questr29_parked/mine /data/local/tmp/questr29_parked/test_saves" | tr -d '\r' | tr '\n' ' ' | cut -c1-700; echo
$ADB shell am force-stop com.vittorioromeo.quakevr
$ADB shell am broadcast -a com.oculus.vrpowermanager.automation_disable | tail -1
bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh release questr29 | cut -c1-60
$ADB shell dumpsys activity activities | grep -a -m1 -E "topResumedActivity" | cut -c1-120
$ADB shell dumpsys power | grep -a -o -m1 "mWakefulness=[A-Za-z]*"
$ADB shell dumpsys package com.vittorioromeo.quakevr | grep -aE "versionName" | head -1
