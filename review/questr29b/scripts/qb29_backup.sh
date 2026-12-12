#!/bin/bash
# questr29b (questbugs' qb_backup.sh, wider): before any headset change: his APK, EVERY save (*.sav under files/) and
# the top folders' configs pulled to the PC, and every save/config file's md5 (md5_before.txt), read-only on the
# device. "verify": the md5s now vs before (md5_diff.txt).
export MSYS_NO_PATHCONV=1
ADB="C:/Users/vittorio/AppData/Local/QuakeVR-Installer/downloads/platform-tools/adb.exe"
P=com.vittorioromeo.quakevr
B=F:/QVR-Work/questr29b/backup
FILES=/sdcard/Android/data/com.vittorioromeo.quakevr/files
LIST="find $FILES -type f \\( -name '*.sav' -o -name '*.cfg' -o -name '*.addon' -o -name '*.txt' \\) -not -path '*/cache*' -not -path '*/profile/*' -not -name 'qb29*' -not -name 'xplat_*' -exec md5sum {} + | sort -k2"
if [ "$1" = "verify" ]; then
  $ADB shell "$LIST" | tr -d '\r' > $B/md5_now.txt
  echo "before $(wc -l < $B/md5_before.txt) files, now $(wc -l < $B/md5_now.txt)"
  diff $B/md5_before.txt $B/md5_now.txt > $B/md5_diff.txt && echo "MD5 EQUAL" || { echo "MD5 DIFFER: $(grep -c '^[<>]' $B/md5_diff.txt) lines"; grep '^[<>]' $B/md5_diff.txt | grep -v "/logs/\|qvr_openxr" | head -20; }
  exit 0
fi
if [ "$1" = "bytes" ]; then
  mkdir -p $B/saves_after
  n=0; differ=0
  while read -r f; do
    [ -n "$f" ] || continue
    case "$f" in *.sav) ;; *) continue ;; esac
    rel=${f#$FILES/}
    mkdir -p "$B/saves_after/$(dirname "$rel")"
    $ADB pull "$f" "$B/saves_after/$rel" < /dev/null > /dev/null 2>&1
    cmp -s "$B/saves/$rel" "$B/saves_after/$rel" || { differ=$((differ+1)); echo "BYTES DIFFER: $rel"; }
    n=$((n+1))
  done < $B/saves/list.txt
  now=$($ADB shell "find $FILES -type f -name '*.sav' -not -path '*/cache*' -not -name 'qb29*'" | tr -d '\r' | grep -c .)
  echo "saves: $n of before pulled again, $differ differ byte for byte; .sav files on the headset now: $now"
  [ $differ -eq 0 ] && [ "$now" = "$n" ] && echo "SAVES BYTE-IDENTICAL"
  exit 0
fi
mkdir -p $B/saves
$ADB shell am force-stop $P
path=$($ADB shell pm path $P | head -1 | sed 's/^package://' | tr -d '\r')
[ -f $B/installed_before.apk ] || $ADB pull "$path" $B/installed_before.apk | tail -1
md5sum $B/installed_before.apk
if [ ! -f $B/saves/done ]; then
  $ADB shell "$LIST" | tr -d '\r' > $B/md5_before.txt
  $ADB shell "find $FILES -type f \\( -name '*.sav' -o -name 'ironwail.cfg' -o -name 'config.cfg' -o -name 'autoexec.cfg' \\) -not -path '*/cache*'" | tr -d '\r' > $B/saves/list.txt
  n=0; bad=0
  while read -r f; do
    [ -n "$f" ] || continue
    rel=${f#$FILES/}
    mkdir -p "$B/saves/$(dirname "$rel")"
    $ADB pull "$f" "$B/saves/$rel" < /dev/null > /dev/null 2>&1 || bad=$((bad+1))
    n=$((n+1))
  done < $B/saves/list.txt
  echo "pulled $n files, $bad failed"
  # (each pulled file's md5 against the device's list)
  miss=0
  while read -r f; do
    [ -n "$f" ] || continue
    rel=${f#$FILES/}
    want=$(grep -F " $f" $B/md5_before.txt | head -1 | cut -d' ' -f1)
    got=$(md5sum "$B/saves/$rel" 2>/dev/null | cut -d' ' -f1)
    [ "$want" = "$got" ] || { miss=$((miss+1)); echo "BACKUP MISMATCH $rel"; }
  done < $B/saves/list.txt
  echo "backup md5 check: $miss mismatches"
  [ $bad -eq 0 ] && [ $miss -eq 0 ] && touch $B/saves/done
fi
echo "md5 list: $(wc -l < $B/md5_before.txt) files; saves+configs backed up: $(wc -l < $B/saves/list.txt) ($(grep -c '\.sav$' $B/saves/list.txt) .sav)"
$ADB shell dumpsys package $P | grep -aE "versionName|lastUpdateTime" | head -2
$ADB shell "ls $FILES/" | tr -d '\r' | tr '\n' ' '; echo
$ADB shell "ls $FILES/quakevr/ | grep -E '^(qb29|xplat_)'" | tr -d '\r' | tr '\n' ' '; echo "(my names already there: above)"
[ -f $B/saves/done ] && echo "BACKUP OK" || echo "BACKUP FAILED"
