#!/bin/bash
# vk_agent.sh <name> [base-ref]   a worktree for one piece of the Vulkan port, on branch agent/<name> (default base: agent/vulkan)
# The files lie on F: (C: is short of space); C:/OHWorkspace/qvr-agents/<name> is a junction to them, so every script of the kit
# (build.sh, run.sh, check.py ...) finds the tree by its name as always. Then new_agent.sh of the kit: links, game folders, first build.
# Run again on a tree that exists, it only finishes what is missing.
NAME="$1"; REF="${2:-agent/vulkan}"
[[ $NAME =~ ^[a-z][a-z0-9_]*$ ]] || { echo "usage: vk_agent.sh <name: a-z, 0-9, _> [base-ref]"; exit 2; }
REPO=C:/OHWorkspace/quakevr-iw
LINK=C:/OHWorkspace/qvr-agents/$NAME
REAL=F:/QVR-Work/vktrees/$NAME

if [ ! -e "$LINK" ]; then
    mkdir -p "$REAL" || exit 1
    powershell -NoProfile -Command "New-Item -ItemType Junction -Path '$LINK' -Target '$REAL' | Out-Null" || { echo "no junction"; exit 1; }
fi
if [ ! -e "$LINK/.git" ]; then
    if git -C "$REPO" rev-parse -q --verify "refs/heads/agent/$NAME" > /dev/null; then git -C "$REPO" worktree add -q "$LINK" "agent/$NAME" || exit 1
    else git -C "$REPO" worktree add -q -b "agent/$NAME" "$LINK" "$REF" || exit 1; fi
fi
bash C:/OHWorkspace/qvr-kit/new_agent.sh "$NAME" "$REF" || exit 1
python "$LINK/Misc/quakevr/vulkan/lane_links.py" "$NAME" 1-24 # (the data of its lanes: run.ps1 can't link it for a tree on F:)
git -C "$LINK" log -1 --format="$NAME: branch agent/$NAME at %h %s"
