#!/bin/bash
# sndloops_test.sh <agent> [weapons|saw|ogre] -- no looping sound outlives what plays it (doorloop: every loop's start is
# reliable, as its end; ROUND28 "doorloop"). The sound on (-Sound): the loops this client's channels really play are
# counted (vr_snd_loops clientcheck) beside the server's account (vr_snd_loops check).
# weapons (flat, e1m1, a fresh map a part):
#   saw      the chainsaw given and started (its engine's loop, the server's: vr/saw_idle.wav), the trigger held
#            (vr/saw_run.wav) and let go (idle again); dropped (impulse 47): none once its engine has run down;
#   drill    the drill (its loops are the client's own, vr/drill/*.wav on its own channels, only while its trigger is held: the
#            server counts none): silent when started, a loop while held, none once let go, none dropped;
#   death    the chainsaw running, its trigger held, the player dies: none;
#   level    the drill running, the level changes: at most its engine's on the new level, none once dropped there;
#   load     the reliable bytes of 16 players each tapping a looping weapon's trigger once, and 4 times, in one server
#            frame (vr_snd_loops load): they fit the frame's reliable buffer and a client's message.
# saw      the armed grunts' chainsaws (vr_v1116_test 1, vrtesthall): disarmed, killed, gibbed, shoved then killed,
#   removed: none once its engine has run down (watercrash: the test's player can't die, and each check waits for
#   the engines to stop instead of a fixed time: ROUND28 "watercrash")
#   (the flames' loops, Arcane Dimensions' traps/flame_loop.wav and a burning tank's, are entities' loops as these:
#   stopped by what replaces them or by ED_Free, the removed case).
# ogre     a calm ogre's chainsaw is off, including on load. After acquiring a target check the loop near and far, back
#   after hundreds of sounds, chasing from out of sight (placecheck), after a stroke and saving near it and far away.
#   In a mixed group the drill also stays silent through a load until the ogre sees the player.
# Prints PASS/FAIL; exits 1 on a failure.
AGENT=$1; WHAT=${2:-weapons saw ogre}; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
L=vr_snd_loops
fresh="map e1m1;wait15;god;notarget"
give() { echo "vr_weapon_grip_mode 1;vr_mock_hand main 0.2 1.1 -0.3 75 0 0;wait20;vr_test_give_wid 14;vr_test_give_flags $1;impulse 149;wait15;impulse 230;wait60"; }
if [[ " $WHAT " == *" weapons "* ]]; then
	# (vr_chainsaw_drop_run: how long a dropped one's engine runs on: a second here, the waits after a drop past it)
	# (no weather: the rain's bed is a loop of this client's too, on the level changed to)
	# The drill being checked is the player's. E1M2's replacement ogres can carry drills of their own.
	S="sv_random_seed 37;vr_agogre 0;vr_rain 0;vr_chainsaw_drop_run 1;$fresh;$(give 0);$L clientcheck saw_started 2 1;$L check saw_started_sv 2 1;+attack;wait40;$L clientcheck saw_held 2 1"
	S="$S;$L pressure;$L load probe_held 1 1;$L check saw_still_held 2 1"
	S="$S;-attack;wait40;$L clientcheck saw_letgo 2 1;impulse 47;wait220;$L clientcheck saw_dropped 0;$L check saw_dropped_sv 0"
	S="$S;$fresh;$(give 1);$L clientcheck drill_started 0;+attack;wait40;$L clientcheck drill_held 2 1"
	S="$S;-attack;wait40;$L clientcheck drill_letgo 0;impulse 47;wait220;$L clientcheck drill_dropped 0;$L check drill_dropped_sv 0"
	S="$S;$fresh;god;$(give 0);+attack;wait20;$L clientcheck saw_before_death 2 1;kill;wait10;-attack;wait220;$L clientcheck saw_dead 0;$L check saw_dead_sv 0"
	S="$S;$fresh;$(give 1);+attack;wait20;$L clientcheck drill_before_level 2 1;-attack;changelevel e1m2;wait120"
	S="$S;$L clientcheck drill_newlevel 1;$L check drill_newlevel_sv 1;impulse 47;wait220;$L clientcheck drill_newlevel_dropped 0;$L check drill_newlevel_dropped_sv 0"
	S="$S;$L load taps_16x1 16 1;$L load taps_16x4 16 4;$L end sndloops_weapons;toggleconsole;quit"
	log=$(bash $KIT/run.sh $AGENT -Sound -ExtraArgs "-flatscreenmode" -Script "$S" -QuitOn "sndloops_weapons: \d+ passed" -Timeout 300 \
		-Filter "^sndloops|TIMEOUT|exit=|Host_Error" 2>&1 | tr -d '\r')
	grep -a "^sndloops\|TIMEOUT\|Host_Error" <<<"$log" | cut -c1-330
	expect_verdict "$log" "sndloops_weapons" "the chainsaw's and the drill's loops: started, held, dropped, died, level changed; the taps' bytes"
fi
if [[ " $WHAT " == *" saw "* ]]; then
	log=$(bash $KIT/run.sh $AGENT -Sound -Script "map vrtesthall;wait15;vr_v1116_test 1" -QuitOn "sawloops: \d+ passed" -Timeout 420 \
		-Filter "^sawloops|^sndloops|TIMEOUT|exit=|Host_Error" 2>&1 | tr -d '\r')
	grep -a "^sawloops\|^sndloops\|TIMEOUT\|Host_Error" <<<"$log" | cut -c1-200
	expect_verdict "$log" "sawloops" "the armed grunts' chainsaws (vr_v1116_test 1)"
fi
if [[ " $WHAT " == *" ogre "* ]]; then
	near="setpos 0 60 25 0 90 0" far="setpos 0 -3000 25 0 90 0" start="setpos 0 -288 25 0 90 0"
	scene="vr_scenario ogre_saw_idle;wait150" H="$L heardcheck" others=""
	for i in $(seq 1 40); do
		others="$others;play misc/menu1.wav misc/menu2.wav weapons/pkup.wav weapons/lock4.wav items/armor1.wav items/health1.wav misc/r_tele1.wav misc/r_tele2.wav;wait6"
	done
	S="$scene;$L clientcheck calm 0 0 saw_;save sndcalm;wait5;load sndcalm;wait150;$L clientcheck calm_loaded 0 0 saw_"
	S="$S;$scene;notarget;wait40;$far;wait8;$start;wait150;$L placecheck ogre_chasing 1 1 saw_;notarget;wait300;$H ogre_after_stroke 1 1 saw_idle"
	S="$S;$H ogre_near 1 1 saw_idle;$far;wait30;$H ogre_far 0 0 saw_$others;$near;wait30;$H ogre_back 1 1 saw_idle"
	S="$S;save sndloops1;wait5;load sndloops1;wait150;$H ogre_loaded 1 1 saw_idle"
	S="$S;$far;wait30;save sndloops2;wait5;load sndloops2;wait150;$near;wait30;$H ogre_loaded_far 1 1 saw_idle"
	S="$S;vr_agogre 1;map e1m2;wait15;notarget;wait135;$L clientcheck map_ogres 0 0 saw_"
	S="$S;vr_scenario ogre_armed_calm;wait150;$L clientcheck calm_drill 0 0 vr/drill/;save snddrillcalm;wait5;load snddrillcalm;wait150"
	S="$S;$L clientcheck calm_drill_loaded 0 0 vr/drill/;notarget;wait150;$H alert_drill 1 1 vr/drill/;$L end sndloops_ogre;toggleconsole;quit"
	log=$(bash $KIT/run.sh $AGENT -Sound -ExtraArgs "-flatscreenmode" -Script "$S" -QuitOn "sndloops_ogre: \d+ passed" -Timeout 300 \
		-Filter "^sndloops|TIMEOUT|exit=|Host_Error" 2>&1 | tr -d '\r')
	grep -a "^sndloops\|TIMEOUT\|Host_Error" <<<"$log" | cut -c1-200
	expect_verdict "$log" "sndloops_ogre" "ogre chainsaw and drill loops across alert and load"
fi
verdict
exit $fail
