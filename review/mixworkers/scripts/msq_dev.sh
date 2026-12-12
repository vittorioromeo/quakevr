# mixworkers (sourced by every msq_*.sh): the Quest 3 on USB and no other headset. Its serial goes on every adb
# command ($ADB carries -s), ANDROID_SERIAL covers the kit's tools that call adb themselves (quest_lock.sh,
# quest_data_sync.py); the serial's model is checked first, and anything but a Quest 3 stops the script.
# The adb server is never restarted here.
export ANDROID_SERIAL=2G0YC1ZF7L01NQ
ADB="C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe -s $ANDROID_SERIAL"
msq_model=$($ADB shell getprop ro.product.model 2> /dev/null | tr -d '\r')
if [ "$msq_model" != "Quest 3" ]; then
  echo "STOP: adb device $ANDROID_SERIAL is '$msq_model', not the Quest 3 (nothing done)"
  exit 7
fi
