#!/bin/bash
# teleportrender_test.sh <agent> [flat|vr|both] -- the player's own models near start's back-to-back gates
# (teleportrender, ROUND28; his notes 2026-12-11): the skill gates (y 1384, facing the start) stand 64 units in front of
# the hub's gate (y 1448, facing the hub). Scene teleportrender (a rocket launcher in each hand), at his spots:
#   A 544 1377 (7 units in front of a skill gate, facing it) and C 543 1464 (16 in front of the hub's gate, facing it):
#     the guns were carried off through the other gate (its plane nearer their middle), invisible, the bayonet mounts left;
#   B 544 1507 (in the hub, the skill gates behind): the body's shoulders, their box reaching back past a skill gate's
#     plane, were drawn where it leads: two shapes floating ahead.
# Each spot: vr_portals_debug_split's cuts (every own model cut by a gate whose front the body stands on, 8 units' slack;
# none at B), and flat, a shot with and without the own models (vr_portals_debug_hide_own) for teleportrender_check.py's
# pixels (the guns drawn at A and C as at B; nothing of the body ahead at B). Flat (-flatscreenmode) and the mock
# headset (its cuts). Ends on its verdict line.
AGENT=${1:?agent}; WHICH=${2:-both}
source "$(dirname "$0")/../qvrtest.sh"
HERE=$(dirname "$0"); mkdir -p "$TREE/scratch"
H=vr_portals_debug_hide_own
spot() { # <name> <setpos args> <look>: the cuts, then (flat) the shots
	local s="setpos $2$LOOK$3;wait15;echo teleportrender: spot $1;vr_portals_debug_split 1;wait3;vr_portals_debug_split 0"
	[ "$SHOTS_ON" = 1 ] && s="$s;wait3;screenshot;$H 1;wait3;screenshot;$H 0"
	echo "$s"
}
for mode in flat vr; do
	[ "$WHICH" = both ] || [ "$WHICH" = $mode ] || continue
	EXTRA=(); LOOK=""; SHOTS_ON=0; OUT=()
	[ $mode = flat ] && { EXTRA=(-ExtraArgs "-flatscreenmode"); SHOTS_ON=1; OUT=(-Clean -Out "teleportrender_$mode.png"); }
	[ $mode = vr ] && LOOK=";vr_mock_look "
	vlook() { [ $mode = vr ] && echo "$1"; }
	S="vr_scenario_hint_time 0;vr_scenario teleportrender;vr_waitprint 1200 SCNPLACED"
	S="$S;$(spot A "544 1377 24 5 91 0" "$(vlook '5 91')")"
	S="$S;$(spot C "543 1464 56 1 270 0" "$(vlook '1 270')")"
	S="$S;$(spot B "544 1507 28 8 91 0" "$(vlook '8 91')")"
	S="$S;echo teleportrender: shots done;toggleconsole;quit"
	LOG="$TREE/scratch/teleportrender_$mode.log"
	bash "$KIT/run.sh" "$AGENT" "${EXTRA[@]}" "${OUT[@]}" -Script "$S" -QuitOn "teleportrender: shots done" \
		-Filter "SCNPLACED|teleportrender|portal split: own|ENGINE|TIMEOUT|timed out|composed|exit=" -Timeout 300 \
		>"$LOG" 2>&1
	log=$(tr -d '\r' <"$LOG")
	grep -a -E "ENGINE|TIMEOUT|timed out" <<<"$log" | cut -c1-160
	check $(grep -q "SCNPLACED|teleportrender|.*0 problems|hands: main 10, off 10" <<<"$log" && echo 1 || echo 0) \
		"$mode: the scene placed, a rocket launcher in each hand"
	check $(grep -q "teleportrender: shots done" <<<"$log" && echo 1 || echo 0) "$mode: the run reached its end"
	# The cuts at each spot: "own body R middle M ..."; R under -8: carried through a gate the body is behind.
	cuts=$(awk '/teleportrender: spot/ {s=$NF} /portal split: own body/ {print s, $0}' <<<"$log")
	for sp in A C; do
		n=$(grep -c "^$sp " <<<"$cuts"); bad=$(grep "^$sp " <<<"$cuts" | sed 's/.*own body \([-0-9.]*\) .*/\1/' | awk '$1 < -8' | wc -l)
		check $([ "$bad" = 0 ] && echo 1 || echo 0) \
			"$mode: spot $sp: no own model carried through a gate the body stands behind ($n cuts, $bad behind)"
	done
	# B: a cut there leaves the model's middle in front, drawn here (the mock body's shoulder box reaches 60 units
	# back to the hub's gate: cut, nothing of it past the plane); none carried off (its middle past the plane).
	nb=$(grep -c "^B " <<<"$cuts"); bad=$(grep "^B " <<<"$cuts" | sed 's/.*own body \([-0-9.]*\) middle \([-0-9.]*\) .*/\1 \2/' | awk '$1 < -8 || $2 < 0' | wc -l)
	check $([ "$bad" = 0 ] && echo 1 || echo 0) "$mode: spot B (the gates behind): no own model carried off ($nb cuts, $bad carried)"
	[ $mode = flat ] || continue
	SHOTDIR=$(grep -a -h 'full size in' <<<"$log" | sed 's/.*full size in //' | tail -1)
	res=$(python "$HERE/teleportrender_check.py" "$SHOTDIR" "$mode")
	while IFS= read -r line; do
		check $(grep -q ": PASS " <<<"$line" && echo 1 || echo 0) "$mode: ${line#*: [PF][AI][SI][SL] }"
	done < <(grep -a ": PASS \|: FAIL " <<<"$res")
done
verdict
exit $fail
