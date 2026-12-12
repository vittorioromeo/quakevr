#!/bin/bash
# grassblast: the tree's ThinLTO exe kept as A or B (scratch/gbA, scratch/gbB), or put back for a run.
# Usage: gb_keep_exe.sh keep A|B   |   gb_keep_exe.sh use A|B
T=C:/OHWorkspace/qvr-agents/round25
BX=$T/build/win-release-lto/ironwail.exe
D=$T/scratch/gb$2
if [ "$1" = "keep" ]; then
  mkdir -p $D
  cp $BX $D/ironwail.exe && ls -la $D/ironwail.exe
else
  cp $D/ironwail.exe $BX && echo "using $2"
fi
