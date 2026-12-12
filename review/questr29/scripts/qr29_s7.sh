#!/bin/bash
# questr29 session 7: the pushed sound folders made readable by the game (mkdir by adb's shell left them 770), then
# the drill's smoke again (B is installed). The log ends on "QR S7 DONE".
export MSYS_NO_PATHCONV=1
ADB="C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe"
S=C:/OHWorkspace/qvr-agents/docroll/scratch
D=/sdcard/Android/data/com.vittorioromeo.quakevr/files/quakevr/sound/vr
bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh acquire questr29 40 > /dev/null
$ADB shell "chmod 777 $D/amb $D/ambient $D/drill $D/grass; ls -ld $D/drill"
export QR_TIMEOUT=300
bash $S/qr29_session.sh S7 - smoke_drill2
echo "QR S7 DONE" >> $S/qr29_session.log
