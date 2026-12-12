#!/bin/bash
# questr29b: each texab launch's last VrApi lines (the vrstart view's): fps, the CPU/GPU levels and clocks, the
# temperature, App GPU ms, GPU%, the foveation level. Usage: qb29_vrapi.sh <logcat ...>
for f in "$@"; do
  pid=$(grep -a -m1 "I/QuakeVR" "$f" | sed 's/.*QuakeVR *( *\([0-9]*\)).*/\1/')
  echo "$(basename $f): $(grep -a "VrApi *( *$pid).*FPS=" "$f" | tail -4 | head -1 | grep -a -o "FPS=[0-9/]*\|Fov=[0-9]*\|CPU4/GPU=[0-9/-]*,[0-9/]*MHz\|Temp=[0-9.]*C\|App=[0-9.]*ms\|GPU%=[0-9.]*\|LD=[0-9]*\|DVFS=[0-9]*" | tr '\n' ' ')"
done
