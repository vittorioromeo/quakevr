#!/usr/bin/env bash
# posepromote_test.sh <tree> [cfg] (posepromote, 2026-11-29): his Rig Studio pose keys are the shipped defaults.
# 1. A fresh config (quakevr/posepromote_test.cfg: vr_agrunt_poses "", then vr_agrunt_pose_dump all): every key of his
#    vr_agrunt_poses (cfg; default his checkout's ironwail.cfg, read only) is the key in effect, part for part.
# 2. pose_defaults.py --poses-only (the ship's pose_promote) dry on the cfg: 0 to promote; on a copy with two keys
#    changed: 2; on a copy with a key left out: 0 (a default he didn't touch is never removed).
# Right after a promotion (the ship's, or pose_promote.py) it passes; between ships a failure means keys to promote.
# Ends on "posepromote: N passed, M failed".
tree=${1:-posebake}
cfg=${2:-C:/OHWorkspace/quakevr-iw/quakevr/ironwail.cfg}
T=C:/OHWorkspace/qvr-agents/$tree
mkdir -p "$T/scratch"
bash C:/OHWorkspace/qvr-kit/run.sh "$tree" -Script "exec posepromote_test.cfg;toggleconsole;quit" -Filter "posekey |pose_dump all" -QuitOn "vr_agrunt_pose_dump all: [0-9]+ keys" -Timeout 180 > "$T/scratch/posepromote_dump.txt"
py -3 "$T/Misc/quakevr/posepromote_test.py" "$T" "$cfg" "$T/scratch/posepromote_dump.txt"
