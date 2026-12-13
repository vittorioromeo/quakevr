#!/bin/bash
# floodtime: the Quest 3's steps (2G0YC1ZF7L01NQ; brief_questhead.md; a dev device: no backups of his APK or saves).
#   floodtime_q.sh apk <label>            Android/release_apk.sh build of the tree as it is -> scratch/floodtime_q/<label>.apk
#   floodtime_q.sh install <label>        adb install -r that APK (never uninstall), its md5 on the headset
#   floodtime_q.sh run <run> <cfg name> [timeout]   one unattended launch of scratch/ft_<cfg name>.cfg -> scratch/floodtime_q/<run>.log
#   floodtime_q.sh session <cfgs...>      the lock, prox_close, a launch a cfg (run = its name), automation_disable, the lock released
#   floodtime_q.sh shots                  the newest eyeshots pulled to scratch/floodtime_q/
# Nothing of ours stays in /data/local/tmp: the cfg goes there and is moved (mv) into the app's folder at once.
export MSYS_NO_PATHCONV=1
ADB="C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe -s 2G0YC1ZF7L01NQ"
P=com.vittorioromeo.quakevr
WT=C:/OHWorkspace/qvr-agents/mp
S=$WT/scratch
Q=$S/floodtime_q
DEV=/sdcard/Android/data/$P/files/quakevr
LOCK="bash C:/OHWorkspace/qvr-kit/scratch/quest_lock.sh"
mkdir -p $Q
what=$1; shift
case "$what" in
apk)
	cd $WT || exit 1
	echo "apk $1 at $(git rev-parse --short HEAD) $(date +%T)"
	# (MSYS_NO_PATHCONV is adb's: with it check_apk's apksigner cannot read the APK's path)
	env -u MSYS_NO_PATHCONV bash Android/release_apk.sh build >$Q/apk_$1.log 2>&1
	rc=$?
	tail -2 $Q/apk_$1.log | cut -c1-200
	if [ $rc -ne 0 ]; then echo "APK $1 FAILED ($rc)"; exit 1; fi
	cp build-android-release/apk/QuakeVR.apk $Q/$1.apk
	echo "APK $1 DONE $(md5sum $Q/$1.apk | cut -c1-32) $(date +%T)"
	;;
check)
	# an APK already built and packaged (its check failed for the path conversion): checked again, kept as <label>.apk
	cd $WT || exit 1
	env -u MSYS_NO_PATHCONV bash Android/release_apk.sh check build-android-release/apk/QuakeVR.apk >$Q/apk_$1_check.log 2>&1
	rc=$?
	grep -a "check_apk: FAIL\|check_apk: [0-9]* passed" $Q/apk_$1_check.log | cut -c1-160
	if [ $rc -ne 0 ]; then echo "APK $1 CHECK FAILED ($rc)"; exit 1; fi
	cp build-android-release/apk/QuakeVR.apk $Q/$1.apk
	echo "APK $1 DONE $(md5sum $Q/$1.apk | cut -c1-32)"
	;;
install)
	$ADB install -r $Q/$1.apk 2>&1 | tail -1
	ap=$($ADB shell pm path $P | tr -d '\r' | sed 's/^package://')
	echo "installed: $($ADB shell md5sum $ap | cut -c1-32) (the file's $(md5sum $Q/$1.apk | cut -c1-32))"
	$ADB shell dumpsys package $P | grep -aE "versionName|lastUpdateTime" | tr -d '\r'
	;;
run)
	run=$1; cfg=$S/ft_$2.cfg; to=${3:-600}
	L=$Q/$run.log
	top=$($ADB shell dumpsys activity activities | grep -a "ResumedActivity:" | head -1)
	case "$top" in
	*com.vittorioromeo.quakevr* | *com.oculus.vrshell* | *QuickActionsMenuActivity* | *com.oculus.systemux* | *com.oculus.shellenv* | *clearactivity* | "") ;;
	*) echo "STOPPED: another app is in front: $top"; exit 3 ;;
	esac
	$ADB shell input keyevent KEYCODE_WAKEUP
	case "$($ADB shell dumpsys activity activities | grep -a -m1 -E "topResumedActivity|ResumedActivity:")" in
	*clearactivity* | *QuickActionsMenuActivity*) $ADB shell input keyevent KEYCODE_HOME ;;
	esac
	$LOCK acquire floodtime 40 >/dev/null || { echo "STOPPED: lock"; exit 4; }
	$ADB push $cfg /data/local/tmp/ft.cfg >/dev/null
	$ADB shell "mv /data/local/tmp/ft.cfg $DEV/ft.cfg && chmod 0666 $DEV/ft.cfg"
	$ADB shell am force-stop $P
	$ADB logcat -c
	$ADB shell input keyevent KEYCODE_WAKEUP
	$ADB shell am start -n $P/.QuakeVRActivity --es args "'-noconfigwrite -unattended +exec ft.cfg'" >/dev/null
	$ADB logcat -v time -s QuakeVR:* DEBUG:* libc:* >$L 2>&1 &
	lp=$!
	result="TIMEOUT"
	while read -r kind line; do
		case "$kind" in
		TICK) $ADB shell input keyevent KEYCODE_WAKEUP </dev/null ;;
		MATCH) result="DONE" ;;
		FAIL) result="CRASH" ;;
		esac
	done < <(bash C:/OHWorkspace/qvr-kit/wait_for.sh --log $L --match "FT DONE" --fail "Fatal signal|Abort message" --tick 3 --timeout $to)
	kill $lp
	$ADB shell am force-stop $P
	echo "launch $run: $result $(date +%T), $(grep -a -c "FT T " $L) marks, $(grep -a -c "geomodwater_cost: carve" $L) cost lines"
	grep -aE "Fatal signal|Abort message" $L | head -3 | cut -c1-200
	;;
session)
	$LOCK acquire floodtime 40 || { echo "STOPPED: lock"; exit 4; }
	trap '$ADB shell am broadcast -a com.oculus.vrpowermanager.automation_disable >/dev/null 2>&1; echo "proximity: automation_disable sent"; $LOCK release floodtime' EXIT
	$ADB shell am broadcast -a com.oculus.vrpowermanager.prox_close >/dev/null 2>&1
	echo "proximity: prox_close sent"
	for c in "$@"; do
		bash $S/floodtime_q.sh run $c $c || break
	done
	;;
pure)
	# the newest pure origin/next built (the tree detached on it for the build, then put back) and installed
	cd $WT || exit 1
	if [ -n "$(git status --porcelain --untracked-files=no)" ]; then echo "tree not clean"; exit 1; fi
	back=$(git branch --show-current)
	git fetch -q origin
	git checkout -q --detach origin/next || exit 1
	echo "pure next: $(git rev-parse --short HEAD)"
	bash $S/floodtime_q.sh apk next
	git checkout -q $back || echo "CHECKOUT BACK FAILED"
	echo "tree back on $(git branch --show-current) $(git rev-parse --short HEAD)"
	if [ -f $Q/next.apk ] && grep -q "APK next DONE" $Q/apk_next.out 2>/dev/null; then :; fi
	$LOCK acquire floodtime 40 >/dev/null || { echo "STOPPED: lock"; exit 4; }
	bash $S/floodtime_q.sh install next
	$LOCK release floodtime
	;;
shots)
	$ADB shell "ls -t $DEV/eyeshots | head -4" | tr -d '\r'
	for f in $($ADB shell "ls -t $DEV/eyeshots | head -2" | tr -d '\r'); do
		$ADB pull $DEV/eyeshots/$f $Q/$f >/dev/null && echo "pulled $f"
	done
	;;
esac
