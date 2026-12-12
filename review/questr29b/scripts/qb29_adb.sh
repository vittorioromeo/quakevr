#!/bin/bash
# questr29b: one read-only adb shell command on the headset. Usage: qb29_adb.sh "<shell command>"
export MSYS_NO_PATHCONV=1
"C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe" shell "$1" | tr -d '\r' | cut -c1-200 | head -${2:-40}
