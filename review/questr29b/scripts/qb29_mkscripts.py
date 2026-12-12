"""questr29b: questr29's headset scripts (review/questr29/scripts/qr29_*) taken over under this task's names
(scratch/qb29_*: the lock questr29b, F:/QVR-Work/questr29b, /data/local/tmp/questr29b_parked, the files qb29*), with
the setup's data step ending on quest_data_sync's verify (item 0: every tracked file on the headset)."""
import os
import re

T = "C:/OHWorkspace/qvr-agents/docroll"
SRC = T + "/review/questr29/scripts"
DST = T + "/scratch"

for name in ("adb.sh", "apk.sh", "backup.sh", "setup.sh", "run.sh", "session.sh", "restore.sh", "texab.py", "hitch_tally.py"):
    s = open("%s/qr29_%s" % (SRC, name), encoding="utf-8", newline="").read()
    s = s.replace("questr29", "questr29b").replace("qr29", "qb29")
    if name == "setup.sh":
        old = '$SYNC push 2>&1 | grep -a "^push:\\|^cache:\\|FAILED"\n'
        assert old in s
        s = s.replace(old, old + '$SYNC verify 2>&1 | grep -a "^verify"\n')
    if name == "backup.sh":
        # (the saves pulled again at the end and compared byte for byte: `bytes`)
        old = 'mkdir -p $B/saves\n'
        assert old in s
        s = s.replace(old, '''if [ "$1" = "bytes" ]; then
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
  now=$($ADB shell "find $FILES -type f -name '*.sav' -not -path '*/cache*' -not -name 'qb29*'" | tr -d '\\r' | grep -c .)
  echo "saves: $n of before pulled again, $differ differ byte for byte; .sav files on the headset now: $now"
  [ $differ -eq 0 ] && [ "$now" = "$n" ] && echo "SAVES BYTE-IDENTICAL"
  exit 0
fi
''' + old)
    open("%s/qb29_%s" % (DST, name), "w", encoding="utf-8", newline="\n").write(s)
    print("wrote qb29_" + name, len(re.findall("questr29b", s)), "task names")
