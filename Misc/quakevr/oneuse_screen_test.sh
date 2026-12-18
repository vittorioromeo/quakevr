#!/usr/bin/env bash
# oneuse_screen_test.sh <agent> [shots] [guns...] -- the One-Use ammo screens (ROUND28 "oneusescreen"; vr_oneuse_screen_test,
# Quake/vr/vr_oneusescreen.cpp): flat play (-flatscreenmode), e1m1; each one-use gun given into the main hand, its screen
# checked full (every tick lit, amber), low (fewer ticks: the enemy guns left one shot by impulse 214, the flare gun after
# its first flare, the fuel tools nearly empty by impulse 227) and empty (fired or run dry: red, the big X, no ticks).
# Guns (all by default): grunt (the burst rifle), enf (the enforcers' laser rifle), flare, saw (the chainsaw's fuel), drill,
# ad20 (AD's soldier's rocket launcher), ad26 (AD's flamethrower: fuel). `shots`: a close shot of each state (the fly camera
# square to the glass, CAM font pixels off: 110), composed into <worktree>/scratch/oneuse_screens.png.
# Ends on "oneuse_screen: N passed, M failed" (the phases' verdicts added up).
AGENT=${1:?agent}
shift
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
SHOTS=0
if [ "${1:-}" = shots ]; then
	SHOTS=1
	shift
fi
GUNS=("$@")
[ ${#GUNS[@]} -eq 0 ] && GUNS=(grunt enf flare saw drill ad20 ad26)
shot() {
	[ $SHOTS = 1 ] && echo ";vr_debug_screen_cam ${CAM:-110};wait3;screenshot;wait2;vr_flat_flycam_toggle;wait2"
}
S="map e1m1;wait15;god;notarget;wait5"
for g in "${GUNS[@]}"; do
	FIRE="+attack;wait30;-attack;wait90"
	case $g in
	grunt) GIVE="vr_test_give_wid 15;vr_test_give_flags 0" LOW="impulse 214;wait5" ;;
	enf) GIVE="vr_test_give_wid 16;vr_test_give_flags 0" LOW="impulse 214;wait5" ;;
	ad*) GIVE="vr_test_give_wid ${g#ad};vr_test_give_flags 0" LOW="impulse 214;wait5" ;;
	flare) GIVE="vr_test_give_wid 30;vr_test_give_flags 0" LOW="+attack;wait5;-attack;wait60" FIRE="+attack;wait5;-attack;wait60" ;;
	saw | drill)
		GIVE="vr_test_give_wid 14;vr_test_give_flags $([ $g = drill ] && echo 1 || echo 0)"
		LOW="impulse 227;wait5" FIRE="impulse 230;wait20;+attack;wait200;-attack;wait30"
		;;
	*) echo "oneuse_screen_test: unknown gun $g"; exit 2 ;;
	esac
	S="$S;$GIVE;impulse 149;wait30;vr_oneuse_screen_test ${g}_full full$(shot);$LOW;vr_oneuse_screen_test ${g}_low low$(shot)"
	S="$S;$FIRE;vr_oneuse_screen_test ${g}_empty empty$(shot)"
done
S="$S;echo oneuse: done;toggleconsole;quit"
OUT=()
[ $SHOTS = 1 ] && OUT=(-Out oneuse_screens.png)
LOG=$(mktemp)
bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Clean -Script "$S" -Filter "oneuse|rror" -QuitOn "oneuse: done" \
	-Timeout 400 "${OUT[@]}" >"$LOG" 2>&1
cat "$LOG"
P=0 F=0
while read -r _ p _ f _; do
	P=$((P + p)) F=$((F + f))
done < <(grep -E "^oneuse_[a-z0-9_]+: [0-9]+ passed, [0-9]+ failed" "$LOG" | sed 's/^[^:]*: //' | sed 's/^/x /')
N=$(grep -cE "^oneuse_[a-z0-9_]+: [0-9]+ passed" "$LOG")
[ "$N" -ne $((3 * ${#GUNS[@]})) ] && F=$((F + 1)) && echo "oneuse_screen: FAIL $N of $((3 * ${#GUNS[@]})) phases' verdicts"
grep -q "oneuse: done" "$LOG" || F=$((F + 1))
echo "oneuse_screen: $P passed, $F failed"
