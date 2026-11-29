#!/bin/bash
# throw_spin_test.sh <agent> [out dir] -- a thrown axe spins about the axis of the flick that threw it (archive/ROUND21.md, "A
# thrown axe's spin: the runtime's angular velocity frame"). The axe held upright in the main hand, flicked down in the
# vertical plane ahead (the wrist from 10 degrees past upright to 30 up, the arm 12 cm down and forward), let go at 55%
# of the flick, facing the play space's front (yaw 0) and turned 90 and 180 degrees in it. Each run prints the "thrown
# spin:" line (developer 1): how far its spin's axis is off end over end, its tip going down (about the hand's left
# axis: 0; about the handle or a cartwheel: 90; backwards: 180). vr_mock_angvel_local 1 reports the angular velocity in
# the controller's frame, as VirtualDesktopXR 1.0.10 does: with vr_throw_spin_from_pose 0 and vr_angvel_frame 0 (before
# both fixes) a flick turned 90 degrees in the play space spun the axe as a cartwheel, turned 180 backwards; with
# either fix (vr_throw_spin_from_pose 1, the default; vr_angvel_frame -1 auto, the default, or 2) every case is within a
# few degrees.
# Prints "PASS" when every case but the old one (local, from_pose 0, angvel_frame 0) is under 10 degrees off.
AGENT=$1; OUT=${2:-$(mktemp -d)}
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
mkdir -p "$OUT"; OUT=$(cd "$OUT" && pwd -W 2>/dev/null || pwd)
python - "$OUT" <<'PY'
import sys, math
GA, RATE = 70.0, 90.0  # vr_gunangle 70: the controller pitched up 70 degrees from the hand
def mj(s): return s * s * s * (10 - 15 * s + 6 * s * s)
for yaw in (0, 90, 180):
    c, s_ = math.cos(math.radians(yaw)), math.sin(math.radians(yaw))
    def at(x, z): return x * c + z * s_, -x * s_ + z * c  # turned left by yaw about the vertical (tracking: -z ahead)
    def key(t, y, x, z, p):
        X, Z = at(x, z)
        return f"{t:.4f} main {X:.4f} {y:.4f} {Z:.4f} {p + GA:.2f} {yaw} 0"
    hx, hz = at(0, 0)
    L = [f"0.000 head {hx:.3f} 1.6 {hz:.3f} 0 {yaw} 0", key(0, 1.50, 0.2, -0.30, 100)]
    dur, n = 0.25, int(0.25 * RATE)
    for i in range(n + 1):
        u = mj(i / n)
        L.append(key(0.3 + i / n * dur, 1.50 - 0.12 * u, 0.2, -0.30 - 0.12 * u, 100 - 70 * u))
    rel = 0.3 + 0.55 * dur
    L += [f"{rel:.4f} cmd -grabright", f"{rel:.4f} button main grip 0"]
    open(f"{sys.argv[1]}/spin_yaw{yaw}.txt", "w", newline="\n").write("\n".join(L) + "\n")
PY
# (The 18 runs: tb_main plays them as batches, in parallel copies of the game, undrawn; testbatch.sh. TB_SLOW=1: each
# alone by run.sh, as before 2026-11-22.)
export TB_NODRAW=${TB_NODRAW-1}
# (Shell builtins between the runs: a process started a case cost seconds on a loaded machine, both passes.)
declare -A HEADPOSE STARTPOSE
for yaw in 0 90 180; do
    { read -r _ _ h; read -r _ _ s; } < "$OUT/spin_yaw$yaw.txt"
    HEADPOSE[$yaw]=$h; STARTPOSE[$yaw]=$s
done
tb_body() {
fails=0; checked=0
for cfg in "0 0 -1" "0 1 -1" "1 0 0" "1 0 -1" "1 1 -1" "1 0 2"; do
    read local frompose frame <<< "$cfg"
    for yaw in 0 90 180; do
        play="$OUT/spin_yaw$yaw.txt"
        out=$(tb_run_sh -Script "map vrfiringrange;wait60;god;notarget;developer 1;vr_gunangle 70;vr_gunyaw 0;vr_weapon_grip_mode 0;vr_mock_grip_velocity 1;vr_mock_angvel_local $local;vr_throw_spin_from_pose $frompose;vr_angvel_frame $frame;vr_mock_hand head ${HEADPOSE[$yaw]};vr_mock_hand main ${STARTPOSE[$yaw]};wait10;impulse 9;wait5;+grabright;vr_mock_button main grip 1;impulse 152;wait40;vr_mock_play $play;wait100;toggleconsole;quit" -Filter "^thrown spin:" 2>&1)
        [ "$TB_PASS" = collect ] && continue
        line=""; off=""
        while IFS= read -r l; do [[ $l == "thrown spin:"* ]] && { line=${l%$'\r'}; break; }; done <<< "$out"
        [[ $line =~ rad/s,\ ([0-9]+)(\.[0-9]*)?\ deg\ off ]] && off=${BASH_REMATCH[1]}
        echo "local $local from_pose $frompose angvel_frame $frame yaw $yaw: $line"
        if [ "$frompose" = 1 ] || [ "$frame" != 0 ]; then
            checked=$((checked + 1))
            [ -n "$off" ] && [ "$off" -lt 10 ] || fails=$((fails + 1))
        fi
    done
done
[ $fails = 0 ] && echo PASS || echo "FAIL ($fails)"
echo "throw_spin: $((checked - fails)) passed, $fails failed"
[ $fails = 0 ]
}
source "$(dirname "$0")/testbatch/testbatch.sh"
tb_main "$AGENT" tb_body "$@"
