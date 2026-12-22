#!/bin/bash
# run_batch.sh <agent> <dir> -- plays the batched cases in <dir> (case_<n>.args: run.sh's arguments, NUL-separated)
# in copies of the agent's game, as testbatch.py exec does, while holding the agent's run lock (its runs go one at a
# time, as run.sh's and eval.sh's) and up to TB_JOBS (8) of the kit's run slots (slots.sh acquire_many: as many as are
# free, a reserve left for other agents). Called by testbatch.sh and testbatch.py's Batch; not by suites directly.
# The whole script is one function, read in full before it runs (a script edited while it runs is read from the old
# offset otherwise).
main() {
AGENT="$1"; DIR="$2"
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
HERE=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
local n
n=$(find "$DIR" -maxdepth 1 -name 'case_*.args' -size +0 | wc -l)
[ "$n" -gt 0 ] || return 0
AL="$KIT/agentlocks/${AGENT//\//_}${QVR_LANE:+.lane$QVR_LANE}" # (a lane: its own lock, its copies qbase.lane<k>.<n>; a nested
# tree, x/scratch/y: one flat name, run.sh's; with its slashes the mkdir below failed for ever)
mkdir -p "$KIT/agentlocks"
source "$KIT/slots.sh" "$AGENT" "testbatch $(basename "$DIR") ($n cases)"
# The lock with an owner record, as run.sh's (hangfix, 2026-12-07): a batch whose runner was killed (its job ends this
# bash with no EXIT trap) leaves a lock that sweep_stale frees once its holder is gone, not 30 minutes later.
local i
for i in $(seq 1 9e3); do
    mkdir "$AL" 2>/dev/null && { own "$AL"; break; }
    sweep_stale "$AL"
    [ -d "$AL" ] && [ ! -f "$AL/o" ] && [ $(( $(date +%s) - $(stat -c %Y "$AL") )) -gt 1800 ] && rmdir "$AL" 2>/dev/null
    sleep .2
done
local want=${TB_JOBS:-8}; [ "$want" -gt "$n" ] && want=$n; [ "$want" -lt 1 ] && want=1
# (slots.sh waits up to MANY_WAIT s for 4 copies: worth 2 s a case, 90 at most)
MANY_WAIT=${MANY_WAIT:-$((n * 2 < 90 ? n * 2 : 90))} acquire_many "$want"
trap 'release "$AL"' EXIT
python "$HERE/testbatch.py" exec "$DIR" "$AGENT" "$NHELD"
}
main "$@"
