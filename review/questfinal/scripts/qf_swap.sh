#!/bin/bash
# questfinal: build A or B on the headset: its APK (install -r), its data files (the ones that differ between the two:
# /data/local/tmp/questfinal/data_<X>, copied over) and its shipped cache (moved in). Usage: qf_swap.sh A|B
export MSYS_NO_PATHCONV=1
ADB="C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe -s 2G0YC1ZF7L01NQ"
P=com.vittorioromeo.quakevr
F=/sdcard/Android/data/$P/files
W=F:/QVR-Work/questfinal
Q=/data/local/tmp/questfinal
X=$1
[ "$X" = A ] && O=B || O=A
$ADB shell am force-stop $P
$ADB install -r $W/$X.apk 2>&1 | tail -1
$ADB shell "cat > $Q/swap.sh" <<EOF
cd $Q/data_$X/quakevr || exit 1
n=0; bad=0
find . -type f | while read -r f; do cp "\$f" "$F/quakevr/\$f" && chmod 666 "$F/quakevr/\$f" || echo "copy failed \$f"; done
cd /
now=\$(cat $Q/cache_now 2>/dev/null)
if [ "\$now" != $X ]; then
  mv $F/quakevr/cache_shipped $Q/cache_$O && mv $Q/cache_$X $F/quakevr/cache_shipped && echo $X > $Q/cache_now
fi
echo "now \$(cat $Q/cache_now), index \$(md5sum $F/quakevr/cache_shipped/index.txt | cut -c1-8), weapons.txt \$(md5sum $F/quakevr/data/weapons.txt | cut -c1-8)"
EOF
$ADB shell sh $Q/swap.sh
$ADB shell "md5sum \$(pm path $P | cut -d: -f2)" | cut -c1-32
md5sum $W/$X.apk | cut -c1-32
