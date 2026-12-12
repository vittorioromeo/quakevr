#!/bin/bash
# questr29 session 9: the P APK's shader probes given at the launch (+vr_gles_define: a console file's own set is
# never taken while it runs -- GL_WorldLiteCheck waits for the command buffer), the texab scene each time:
# base, math (QVR_PROBE_LOOKMATH), nolook (QVR_PROBE_NOLOOK), then the other way round. Ends on "QR S9 DONE".
export MSYS_NO_PATHCONV=1
ADB="C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe"
S=C:/OHWorkspace/qvr-agents/docroll/scratch
OUT=$S/qr29_session.log
trap '$ADB shell am force-stop com.vittorioromeo.quakevr > /dev/null 2>&1; $ADB shell am broadcast -a com.oculus.vrpowermanager.automation_disable > /dev/null 2>&1; echo "proximity: automation_disable sent $(date +%T)" >> $OUT; echo "QR S9 DONE" >> $OUT' EXIT
echo "== session S9 $(date +%T) (P APK, probes at the launch)" >> $OUT
bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh acquire questr29 40 >> $OUT || exit 4
$ADB shell am broadcast -a com.oculus.vrpowermanager.prox_close > /dev/null 2>&1
echo "proximity: prox_close sent $(date +%T)" >> $OUT
n=0
for v in base math nolook nolook math base; do
  n=$((n+1))
  case $v in base) x="" ;; math) x="+vr_gles_define QVR_PROBE_LOOKMATH" ;; nolook) x="+vr_gles_define QVR_PROBE_NOLOOK" ;; esac
  bash $S/qr29_run.sh S9_${n}_${v}_texab $S/qr29_texab.cfg 400 "$x" >> $OUT 2>&1
  [ $? -ge 3 ] && break
done
