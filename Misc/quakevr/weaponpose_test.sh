#!/bin/bash
# weaponpose_test.sh <agent> [drill|plain|skin ...] -- the posing mode end to end with the mock's hands (weaponslots,
# 2026-12-12; his note: the drill's posed grip and offsets "did not match the position I chose"). For each weapon:
#   drill  the drill (a model of its own; it inherited the chainsaw's slot and its poses went there)
#   plain  an ordinary two-handed weapon (the super shotgun)
#   skin   a look of another's mesh (the lava nailgun: it shares the nailgun's settings)
# held in the main hand in vrstart: Pose This Weapon (vr_pose weapon: the main hand put at a known place by the floating
# weapon, confirmed), then Pose This Hotspot (vr_pose 1: the other hand at a known place, confirmed). After each, out of
# the mode and holding it (the other hand on the hotspot), vr_pose_check: the hand is where it was posed, relative to
# the drawn weapon (and, for the weapon, in the world). Then: the hotspot moved from where it shipped; another weapon
# taken and this one again: the hotspot drawn where it was; the chainsaw's every value as before the poses (the skin:
# its parent holds the pose, shared); the config written, the game started again with it: the hotspot drawn there
# still. Only vr_pose_check and vr_wofs_dump decide the first checks, so the script also runs on a build from before
# the fix (origin/next 1bcdf0b0a0: the drill's fail).
# Writes quakevr/cfgtest_wpose_<case>.cfg (git-ignored). Ends on "weaponpose: N passed, M failed"; exits 1 on a failure.
AGENT=${1:?worktree name}; shift
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
PASS=0; FAIL=0
ok() { if [ "$1" = 1 ]; then PASS=$((PASS + 1)); echo "PASS $2"; else FAIL=$((FAIL + 1)); echo "FAIL $2"; fi; }
TOL=${TOL:-0.25} # world units (0.8 cm) between the hand posed and the hand holding it after
DEG=${DEG:-3}
near() { awk -v a="$1" -v t="$2" 'BEGIN { exit !(a != "" && a + 0 <= t + 0) }'; }
# The numbers of a "wofs_spot:" line; two of them within 0.05 units of each other.
spot() { echo "$1" | grep -a "^wofs_spot:" | sed -n "$2p" | sed 's/.* at \([-0-9. ]*\) from the hand.*/\1/'; }
same() { awk -v a="$1" -v b="$2" 'BEGIN { n = split(a, x, " "); split(b, y, " "); if (n != 3) exit 1; for (i = 1; i <= 3; i++) { d = x[i] - y[i]; if (d < -0.05 || d > 0.05) exit 1 } }'; }

HOLD="vr_mock_hand main 0.2 1.1 -0.3 75 0 0;vr_mock_hand off -0.2 1.1 -0.3 75 0 0;wait30"
GRAB="vr_mock_hand_to off heldspot 0;wait10;+graboff;vr_mock_button off grip 1;wait40"
DROP="-graboff;vr_mock_button off grip 0;wait10"
for which in ${@:-drill plain skin}; do
	case $which in
	drill) GIVE="vr_test_give_wid 14;vr_test_give_flags 1;impulse 149;wait15;impulse 230;wait20"; SLOT=60; MODEL=v_drill.mdl; OTHER=20
		HANDTO="0.02 1.47 -0.72 60 10 80" ;;
	plain) GIVE="vr_test_give_wid 5;vr_test_give_flags 0;impulse 149;wait30"; SLOT=2; MODEL=v_shot2.mdl; OTHER=20
		HANDTO="-0.03 1.36 -0.62 40 5 20" ;;
	skin) GIVE="vr_test_give_wid 6;vr_test_give_flags 1;impulse 149;wait30"; SLOT=11; MODEL=v_lava.mdl; OTHER=20
		HANDTO="-0.03 1.37 -0.58 40 5 20" ;;
	*) echo "unknown case $which"; exit 2 ;;
	esac
	AWAY="vr_test_give_wid 7;vr_test_give_flags 0;impulse 149;wait30" # (another weapon: the super nailgun)
	CFG=cfgtest_wpose_$which
	S="map vrstart;wait15;god;notarget;vr_weapon_grip_mode 1;$HOLD;$GIVE;echo wpose_mark clean;vr_wofs_dump $OTHER;echo wpose_mark before;vr_wofs_test spot 1"
	# Pose This Weapon: the main hand by the floating weapon's grip (the recipe's place), confirmed.
	S="$S;vr_mock_look 30 0;vr_mock_hand main 0.0 1.33 -0.38 40 0 0;vr_mock_fingers main 1 1 1;vr_pose weapon;wait90;vr_pose_confirm;wait10;vr_pose stop;wait120;echo wpose_mark weapon;vr_pose_check"
	# Pose This Hotspot: the other hand at a known place on the floating weapon, confirmed; then holding it there.
	S="$S;vr_pose 1;wait60;vr_mock_hand off $HANDTO;vr_mock_fingers off 1 1 1;wait60;vr_pose_confirm;wait10;vr_pose stop;wait60"
	S="$S;$HOLD;$GRAB;echo wpose_mark hotspot;vr_pose_check;vr_wofs_test spot 1;$DROP"
	# Another weapon, then this one again.
	S="$S;$AWAY;$GIVE;$HOLD;$GRAB;echo wpose_mark switched;vr_pose_check;vr_wofs_test spot 1;$DROP"
	S="$S;echo wpose_mark dump;vr_wofs_dump $OTHER;echo wpose_mark own;vr_wofs_dump $SLOT;writeconfig $CFG;toggleconsole;quit"
	OUT=$(bash $KIT/run.sh $AGENT -Script "$S" -Filter "^wofs|^wpose_mark|^pose check|^  in the world|^posing:|vr_pose_check:|rror|CRASH" -Timeout 300 2>&1 | grep -av "^$")
	echo "$OUT" > "$(dirname "$0")/../../scratch/weaponpose_$which.log"
	part() { echo "$OUT" | sed -n "/^wpose_mark $1/,/^wpose_mark/p"; }
	echo "$OUT" | grep -a "^pose check\|^  in the world\|^wofs_spot\|vr_pose_check:\|^posing: set" | cut -c1-190

	echo "$OUT" | grep -aq "^wofs_spot: slot $SLOT .*$MODEL"; ok $((1 - $?)) "$which: $MODEL (slot $SLOT) held in the main hand"
	W=$(part weapon | grep -a "^pose check (the weapon")
	near "$(echo "$W" | sed 's/.*hand \([0-9.]*\) units.*/\1/')" $TOL; ok $((1 - $?)) "$which: Pose This Weapon: the hand holds it where it was posed (on the weapon)"
	near "$(part weapon | grep -a "^  in the world" | sed 's/.*world: \([0-9.]*\) units.*/\1/')" 1.0; ok $((1 - $?)) "$which: ... and in the world, within 1 unit of where it was drawn while posing"
	for phase in hotspot switched; do
		H=$(part $phase | grep -a "^pose check (a hotspot")
		echo "$H" | grep -aq "NOT holding"; ok $? "$which: $phase: the other hand holds the weapon by hotspot 1"
		near "$(echo "$H" | sed 's/.*hand \([0-9.]*\) units.*/\1/')" $TOL; ok $((1 - $?)) "$which: $phase: the hand on the hotspot is where it was posed (on the drawn weapon)"
		near "$(echo "$H" | sed 's/.*units \([0-9.]*\) deg.*/\1/')" $DEG; ok $((1 - $?)) "$which: $phase: ... and turned as posed"
	done
	[ "$(part clean | grep -a "^wofs $OTHER ")" = "$(part dump | grep -a "^wofs $OTHER ")" ] && [ -n "$(part dump | grep -a "^wofs $OTHER ")" ]
	ok $((1 - $?)) "$which: the chainsaw's every value as before the poses"

	# (From here: the fixed build's own command.)
	B=$(spot "$OUT" 1); P=$(spot "$OUT" 2); Q=$(spot "$OUT" 3)
	same "$B" "$P"; ok $? "$which: the pose moved the hotspot from where it shipped"
	same "$P" "$Q"; ok $((1 - $?)) "$which: the hotspot drawn at the same place after another weapon was taken and this one again"
	if [ $which = skin ]; then
		part own | grep -aq "^wofs $SLOT hs1_x .* <-3 "; ok $((1 - $?)) "skin: its posed grip is the nailgun's too (shared, as its page says)"
	else
		part own | grep -a "^wofs $SLOT \(hs1_\|x \|y \|z \|pitch \|yaw \|roll \)" | grep -aq "<-"; ok $? "$which: its posed values are in its own slot"
	fi

	# The game started again with the config written: the hotspot is drawn there still.
	S="exec $CFG.cfg;map vrstart;wait15;god;notarget;vr_weapon_grip_mode 1;$HOLD;$GIVE;$HOLD;$GRAB;vr_wofs_test spot 1;toggleconsole;quit"
	OUT2=$(bash $KIT/run.sh $AGENT -Script "$S" -Filter "^wofs_spot|rror|CRASH" -Timeout 300 2>&1 | grep -av "^$")
	R=$(spot "$OUT2" 1)
	same "$P" "$R"; ok $((1 - $?)) "$which: after a restart with the saved config the hotspot is drawn at the posed place ($R)"
done
echo "weaponpose: $PASS passed, $FAIL failed"
[ $FAIL = 0 ]
