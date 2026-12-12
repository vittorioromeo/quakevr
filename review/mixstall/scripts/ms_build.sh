#!/bin/bash
# mixstall: format, then build (args passed to build.sh, e.g. --lto); prints the tail
T=C:/OHWorkspace/qvr-agents/docroll
python $T/Misc/quakevr/clang_checks.py format --fix > $T/scratch/ms_format.log 2>&1
tail -2 $T/scratch/ms_format.log
bash C:/OHWorkspace/qvr-kit/build.sh docroll "$@" > $T/scratch/ms_build.log 2>&1
grep -a "error\|warning: unused\|BUILD FAILED\|^built" $T/scratch/ms_build.log | head -30
tail -2 $T/scratch/ms_build.log
