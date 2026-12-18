#!/bin/bash
# oneusecues_test.sh <agent> [burst|enforcer|ad|flare|saw|drill|lying ...] -- the one-use weapons' spent tell (ROUND28
# "oneusecues"; QC-side VR_OneUse_Spent in Quake/game/vr_enemyguns.cpp, the dry cord in Quake/vr/vr_chainsaw.cpp).
# Headless (the mock headset, e1m1, vr_debug_shots: the game's "spent gun:" lines are the counts):
#   burst    the burst rifle (main hand) fired empty: its cue (emptied, arcs in the hand); a dry trigger pull after its
#            crackle: the cue again (arcs again); dropped while it crackles: arcs lying; its cues over, arcs sent 3 times.
#   enforcer the enforcer's laser rifle (off hand) fired empty, then a dry pull: the cue both times.
#   ad       an AD soldier's gun (the rocket launcher, given with vr_test_give_ad) fired empty, then a dry pull.
#   flare    the flare gun (vr_flare_test 2): both flares out (the cue), then a dry pull (the cue again).
#   saw      the chainsaw run dry (its chain held): stalled, the cue; a dry trigger pull: the cue again; its cord hangs
#            out at its full length straight under its hole (vr_chainsaw_cord_info); the off hand's fist put there
#            (where vr_chainsaw_fit says it hangs) takes it; pulled 10 cm past: a dry pull (the server's "no fuel", the
#            cue again), not started; 40 cm past: the hand lets go and it hangs again at its length.
#   drill    the drill run dry: stalled, the cue named "drill"; its cord hangs out at its length.
#   lying    the chainsaw dropped running, its last fuel burnt lying: the cue (arcs lying).
# Prints PASS/FAIL per check and the verdict line; exits 1 on a failure.
AGENT=$1; shift
source "$(dirname "$0")/qvrtest.sh"
PARTS=${*:-burst enforcer ad flare saw drill lying}
F="^spent gun|^chainsaw|^vr_chainsaw_fit|^empty click|^flaregun: dry"
BASE="map e1m1;wait60;god;notarget;developer 1;vr_debug_shots 1"
END="toggleconsole;quit"
game() { bash $KIT/run.sh $AGENT -Script "$1;$END" -Filter "$F" 2>&1; }
has() { grep -qE "$2" <<<"$1" && echo 1 || echo 0; }
count() { grep -cE "$2" <<<"$1"; }
arcs() { grep -E "^spent gun: its cues over" <<<"$1" | tail -1 | sed -E 's/.*arcs sent ([0-9]+).*/\1/'; }
FIRE="+attack;wait3;-attack"
# The chainsaw (or the drill) in the main hand, fuel 5, started, its chain held till it stalls (5.5 a second).
SAW="vr_debug_chainsaw 1;vr_weapon_grip_mode 1;vr_mock_hand main 0.2 1.1 -0.3 75 0 0;vr_mock_hand off -0.25 1.1 -0.3 50 0 0;wait20"
DRY="impulse 227;wait5;impulse 230;wait20;+attack;wait150;-attack"
for part in $PARTS; do
	case $part in
	burst)
		log=$(game "$BASE;vr_weapon_grip_mode 0;vr_mock_hand main 0.25 1.1 -0.3 50 0 0;wait5;+grabright;vr_mock_button main grip 1;impulse 165;wait5;impulse 214;wait5;$FIRE;wait90;$FIRE;wait10;-grabright;vr_mock_button main grip 0;wait400")
		check $(has "$log" "^spent gun: Burst Rifle \(hand 1\) empty") "burst rifle fired empty: its cue"
		check $([ $(count "$log" "^spent gun: in the main hand") -ge 2 ] && echo 1 || echo 0) "burst rifle: arcs in the hand when it empties and on the dry pull"
		check $(has "$log" "^spent gun: Burst Rifle \(hand 1\) dry pull") "burst rifle: a dry trigger pull plays the cue again"
		check $(has "$log" "^spent gun: lying about") "burst rifle dropped while it crackles: arcs lying"
		check $([ "$(arcs "$log")" = 3 ] && echo 1 || echo 0) "burst rifle: arcs sent 3 times ($(arcs "$log"))"
		;;
	enforcer)
		log=$(game "$BASE;vr_weapon_grip_mode 1;impulse 186;wait3;vr_mock_hand off -0.15 1.25 -0.40 50 0 0;vr_mock_hand main 0.25 1.1 -0.3 50 0 0;wait10;impulse 214;wait3;+offhandattack;wait3;-offhandattack;wait90;+offhandattack;wait3;-offhandattack;wait400")
		check $(has "$log" "^spent gun: enforcer's rifle \(hand 0\) empty") "enforcer's rifle (off hand) fired empty: its cue"
		check $(has "$log" "^spent gun: enforcer's rifle \(hand 0\) dry pull") "enforcer's rifle: a dry pull plays it again"
		check $([ $(count "$log" "^spent gun: in the off hand") -ge 2 ] && echo 1 || echo 0) "enforcer's rifle: arcs in the off hand both times"
		;;
	ad)
		log=$(game "$BASE;vr_weapon_grip_mode 1;vr_mock_hand main 0.25 1.1 -0.3 50 0 0;wait5;vr_test_give_ad 1;vr_test_give_wid 20;vr_test_give_flags 0;impulse 149;wait5;impulse 214;wait5;$FIRE;wait90;$FIRE;wait400")
		check $(has "$log" "^spent gun: .* \(hand 1\) empty") "AD soldier's rocket launcher fired empty: its cue ($(grep -m1 -oE '^spent gun: [^(]*' <<<"$log"))"
		check $(has "$log" "^spent gun: .* \(hand 1\) dry pull") "AD gun: a dry pull plays it again"
		;;
	flare)
		log=$(game "$BASE;vr_weapon_grip_mode 1;vr_mock_hand main 0.25 1.1 -0.3 50 0 0;wait5;vr_flare_test 2;wait10;$FIRE;wait60;$FIRE;wait90;$FIRE;wait400")
		check $(has "$log" "^spent gun: flare gun \(hand 1\) empty") "flare gun: both flares out, its cue"
		check $(has "$log" "^spent gun: flare gun \(hand 1\) dry pull") "flare gun: a dry pull plays it again"
		check $([ $(count "$log" "^spent gun: in the main hand") -ge 2 ] && echo 1 || echo 0) "flare gun: arcs in the hand both times"
		;;
	saw)
		S="$BASE;$SAW;impulse 164;wait15;$DRY;wait90;$FIRE;wait400"
		log=$(game "$S;vr_chainsaw_cord_info;vr_chainsaw_fit")
		check $(has "$log" "^spent gun: chainsaw \(hand 1\) empty") "chainsaw run dry: stalled, its cue"
		check $(has "$log" "^spent gun: chainsaw \(hand 1\) dry pull") "chainsaw: a dry trigger pull plays it again"
		h=$(grep -m1 "^chainsaw dry cord: hangs" <<<"$log")
		check $(awk -v l="$h" 'BEGIN { split(l, w, " "); d = w[10]; n = w[17]; u = w[19]; print (d > 20 && d >= n - 0.5 && u >= n - 0.5) ? 1 : 0 }') "chainsaw: its cord hangs out at its full length, straight down ($h)"
		fit=$(grep -m1 "the cord's handle from the off hand's fist" <<<"$log")
		r=$(sed -E 's/.*right ([-0-9.]+).*/\1/' <<<"$fit"); u=$(sed -E 's/.* up ([-0-9.]+).*/\1/' <<<"$fit"); b=$(sed -E 's/.*back ([-0-9.]+).*/\1/' <<<"$fit")
		at=$(awk -v r="$r" -v u="$u" -v b="$b" 'BEGIN { printf "%.3f %.3f %.3f", -0.25 + r, 1.1 + u, -0.3 + b }')
		set -- $at; X=$1; Y=$2; Z=$3
		TUG=$(awk -v y="$Y" 'BEGIN { printf "%.3f", y - 0.1 }'); AWAY=$(awk -v y="$Y" 'BEGIN { printf "%.3f", y - 0.4 }')
		log=$(game "$S;vr_mock_hand off $X $Y $Z 50 0 0;wait10;vr_mock_button off grip 1;wait10;vr_mock_hand off $X $TUG $Z 50 0 0;wait20;impulse 228;wait5;vr_mock_hand off $X $AWAY $Z 50 0 0;wait120;vr_chainsaw_cord_info")
		check $(has "$log" "^chainsaw cord \(off hand\): taken where it hangs \(dry\)") "the off hand's fist takes the dry cord's handle where it hangs"
		check $(has "$log" "^chainsaw cord \(off hand\): tugged dry") "pulled past its length: a dry pull"
		check $(has "$log" "^chainsaw: main hand's cord pulled: no fuel") "the server: a pull with no fuel"
		check $([ $(count "$log" "^spent gun: chainsaw \(hand 1\) dry pull") -ge 2 ] && echo 1 || echo 0) "the dry cord pull plays the cue again"
		check $(has "$log" "^chainsaw: main hand: fuel 0, running 0") "not started"
		check $(has "$log" "^chainsaw cord \(off hand\): out past its length: let go") "pulled further: the hand lets go"
		h=$(grep "^chainsaw dry cord:" <<<"$log" | tail -1)
		check $(grep -q "hangs on the main hand's chainsaw" <<<"$h" && ! grep -q "(held)" <<<"$h" && echo 1 || echo 0) "let go: it hangs again ($h)"
		;;
	drill)
		log=$(game "$BASE;$SAW;vr_test_give_wid 14;vr_test_give_flags 1;impulse 149;wait15;$DRY;wait400;vr_chainsaw_cord_info")
		check $(has "$log" "^spent gun: drill \(hand 1\) empty") "drill run dry: stalled, its cue"
		h=$(grep -m1 "^chainsaw dry cord: hangs" <<<"$log")
		check $(awk -v l="$h" 'BEGIN { split(l, w, " "); d = w[10]; n = w[17]; print (d > 20 && d >= n - 0.5) ? 1 : 0 }') "drill: its cord hangs out at its full length ($h)"
		;;
	lying)
		log=$(game "$BASE;$SAW;impulse 164;wait15;impulse 227;wait5;impulse 230;wait20;+attack;wait50;-attack;wait5;impulse 220;wait600")
		check $(has "$log" "^spent gun: chainsaw \(hand 0\) empty") "chainsaw dropped running: its last fuel burnt lying, its cue"
		check $(has "$log" "^spent gun: lying about") "the lying chainsaw: arcs lying"
		;;
	esac
done
verdict
exit $fail
