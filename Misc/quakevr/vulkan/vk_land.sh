#!/bin/bash
# vk_land.sh <tree> <piece id> "<what, one line>"   merges a piece's branch into agent/vulkan (tree `vulkan`), about 2 minutes
#   1. the piece's branch must be committed, must hold the newest agent/vulkan already (its owner merges and mends conflicts) and must have
#      answered its notes in docs/vr-port/vulkan/mail/
#   2. merge, compare the shaders' texts in C with their files (shader_move.py --check), build, a short game on e1m1; if any of it fails the merge is taken back and agent/vulkan stands where it stood
#   3. a line in docs/vr-port/vulkan/PROGRESS.md
# One at a time; a second one waits up to 9 minutes. Pushes nothing.
# Exit: 0 landed; 1 refused (said why); 2 build failed, or the shaders' check; 3 the game failed; 64 usage.
TREE="$1"; ID="$2"; WHAT="$3"
[ -n "$TREE" ] && [ -n "$ID" ] && [ -n "$WHAT" ] || { sed -n 2,8p "$0"; exit 64; }
A=C:/OHWorkspace/qvr-agents
K=C:/OHWorkspace/qvr-kit
T=$A/vulkan
CO="Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>"
export SLOTS=6 # (six games at once on this PC, all sessions together)

LOCK=$K/scratch/.vk_landing
waited=0
until mkdir "$LOCK" 2> /dev/null; do
    pid=""; [ -f "$LOCK/pid" ] && read -r pid < "$LOCK/pid"
    if [ $waited -ge 10 ] && { [ -z "$pid" ] || ! kill -0 "$pid" 2> /dev/null; }; then rm -f "$LOCK/pid"; rmdir "$LOCK" 2> /dev/null; continue; fi
    [ $waited -eq 0 ] && echo "waiting: another piece lands"
    [ $waited -ge 540 ] && { echo "REFUSED: another landing (process $pid) still runs after 9 minutes: try again later"; exit 1; }
    sleep 5; waited=$((waited + 5))
done
echo $$ > "$LOCK/pid"
trap 'rm -f "$LOCK/pid"; rmdir "$LOCK"' EXIT

[ "$(git -C "$T" rev-parse --abbrev-ref HEAD)" = agent/vulkan ] || { echo "REFUSED: $T is not on agent/vulkan"; exit 1; }
[ -z "$(git -C "$T" status --porcelain --untracked-files=no)" ] || { echo "REFUSED: $T has uncommitted changes"; exit 1; }
B=$(git -C "$A/$TREE" rev-parse --abbrev-ref HEAD) || exit 1
[ -z "$(git -C "$A/$TREE" status --porcelain --untracked-files=no)" ] || { echo "REFUSED: $TREE has uncommitted changes"; exit 1; }
git -C "$T" merge-base --is-ancestor agent/vulkan "$B" || { echo "REFUSED: agent/vulkan moved on: merge it into $B, run the piece's check again, then land"; exit 1; }
MAIL=docs/vr-port/vulkan/mail/$ID.md # (notes to the piece: answered when its last line starts with DONE)
if git -C "$T" cat-file -e "$B:$MAIL" 2> /dev/null && ! git -C "$T" show "$B:$MAIL" | tail -n 1 | grep -q '^DONE'; then
    echo "REFUSED: $MAIL has notes for $ID: do what they ask, write below each what was done or why not, end the file with a line DONE, commit, land again"; exit 1
fi
START=$(git -C "$T" rev-parse HEAD)
[ "$START" != "$(git -C "$T" rev-parse "$B")" ] || { echo "REFUSED: $B has nothing new"; exit 1; }

back() { git -C "$T" reset -q --keep "$START"; echo "NOT LANDED: $1; agent/vulkan is back at $(git -C "$T" log -1 --format=%h)"; }

git -C "$T" merge -q --no-ff -m "Vulkan $ID: $WHAT" -m "$CO" "$B" > "$T/scratch/vk_land_merge.log" 2>&1 || { git -C "$T" merge --abort 2> /dev/null; back "the merge failed (scratch/vk_land_merge.log)"; exit 1; }
if ! python "$T/Misc/quakevr/vulkan/shader_move.py" --check > "$T/scratch/vk_land_shaders.log" 2>&1; then
    head -10 "$T/scratch/vk_land_shaders.log"
    back "a shader's text or number in C and its file in Quake/shaders differ (scratch/vk_land_shaders.log)"; exit 2
fi
if ! bash "$K/build.sh" vulkan > "$T/scratch/vk_land_build.log" 2>&1; then
    grep -E "error|FAIL" "$T/scratch/vk_land_build.log" | head -10
    back "the build failed (scratch/vk_land_build.log)"; exit 2
fi
if ! python "$K/check.py" vulkan --no-build --only '^$' > "$T/scratch/vk_land_play.log" 2>&1; then
    grep -E "^CHECK|FAIL" "$T/scratch/vk_land_play.log" | head -10
    back "the game failed (scratch/vk_land_play.log)"; exit 3
fi
printf '| %s | %s | %s | %s |\n' "$(date +'%m-%d %H:%M')" "$ID" "$(git -C "$T" log -1 --format=%h)" "$WHAT" >> "$T/docs/vr-port/vulkan/PROGRESS.md"
git -C "$T" commit -q -m "Vulkan progress: $ID landed" -m "$CO" -- docs/vr-port/vulkan/PROGRESS.md
echo "LANDED $ID: agent/vulkan $(git -C "$T" log -1 --format=%h)"
