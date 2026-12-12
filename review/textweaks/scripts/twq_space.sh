#!/bin/bash
# textweaks: read only: the headset's free space, what /data/local/tmp holds, the app's folders, the APK installed now
export MSYS_NO_PATHCONV=1
. C:/OHWorkspace/qvr-agents/fs6base/scratch/twq_dev.sh
$ADB shell df -h /data /sdcard | tr -d '\r'
echo "-- /data/local/tmp"
$ADB shell "du -sm /data/local/tmp/* 2>/dev/null | sort -rn | head -40" | tr -d '\r'
$ADB shell "du -sm /data/local/tmp" | tr -d '\r'
echo "-- the app's files"
$ADB shell "du -sm /sdcard/Android/data/com.vittorioromeo.quakevr/files/* 2>/dev/null | sort -rn | head -12" | tr -d '\r'
echo "-- APK installed now"
p=$($ADB shell pm path com.vittorioromeo.quakevr | head -1 | sed 's/^package://' | tr -d '\r')
$ADB shell md5sum "$p" | cut -c1-34
echo "SPACE DONE"
