#!/bin/bash
# questr29: the Quest's xplat dumps pulled (scratch/xplat_q29_*), its log kept as scratch/xplat_q29_quest.log, then
# xplat_hash_check.py compare against the PC's run (scratch/xplat_pc29*). Usage: qr29_xplat_cmp.sh <quest logcat>
export MSYS_NO_PATHCONV=1
ADB="C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe"
T=C:/OHWorkspace/qvr-agents/docroll
S=$T/scratch
DEV=/sdcard/Android/data/com.vittorioromeo.quakevr/files/quakevr
cp "$1" $S/xplat_q29_quest.log
for m in e1m1 e1m1_loaded e1m6 vrstart; do
  $ADB pull $DEV/xplat_$m.txt $S/xplat_q29_xplat_$m.txt | tail -1 | cut -c1-80
done
python $T/Misc/quakevr/xplat_hash_check.py compare $S/xplat_pc29.log $S/xplat_q29_quest.log --dumps \
  $S/xplat_pc29_xplat_e1m1.txt,$S/xplat_q29_xplat_e1m1.txt \
  $S/xplat_pc29_xplat_e1m1_loaded.txt,$S/xplat_q29_xplat_e1m1_loaded.txt \
  $S/xplat_pc29_xplat_e1m6.txt,$S/xplat_q29_xplat_e1m6.txt \
  $S/xplat_pc29_xplat_vrstart.txt,$S/xplat_q29_xplat_vrstart.txt 2>&1 | cut -c1-260 | tee $S/qr29_xplat_cmp.out | grep -a "xplat_hash_check\|DIFFERENT"
