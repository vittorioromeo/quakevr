#!/bin/bash
# tutorial_steps_test.sh <agent> [shots] [flat|vr] -- a walk through crouchtut's tutorial tips (vrtutorial_gen.py
# build_crouchtut; ROUND28 "crouchtut", "tuttips"), on a flat screen (-flatscreenmode) and in the mock headset. The player
# is put where the lessons take him, looking where he would look there (not at the tip's spot), and each step waits for
# the tip's own line ("tips: \"<name>\" at", developer 1). Checked too: a player past lesson 1 before the welcome is gone
# still gets the crouch tip; one turned away from what a tip is about keeps its screen in view (vr_tips_test shown); a
# tip cut short by a fired one is not counted as seen and comes back; and the crouch tip's screen is in the picture, not
# only in the log (tutorial_steps_check.py: no flat player ever saw a tip before tuttips, and every line was there).
# With "shots": a picture of each tip too (scratch/tutsteps_<mode>.png). Ends on "tutorial_steps: N passed, M failed".
AGENT=${1:-${AGENT:-mp}}; shift
SHOTS=0; MODES="flat vr"
for a in "$@"; do case "$a" in shots) SHOTS=1 ;; flat | vr) MODES=$a ;; esac; done
source "$(dirname "$0")/qvrtest.sh"
LOW=-120 # (the lower floor -144, the origin 24 over it)
# (tipcut: the rest of the tutorial's tips are OFF in the map; HEADSET ones never come on a flat screen)
TIPS="t1_crouch t2_rifle t2_beam t3_chainsaw t3_kick"
HEADSET="t1_spectator"
# goto <x> <y> <z> <yaw>; tip <name> <most frames>: until its line is printed (then a picture)
goto() { echo "setpos $1 $2 $3 0 $4 0;noclip 0;"; }
tip() { echo "vr_waitprint $2 $1;"; [ $SHOTS = 1 ] && echo "wait50;screenshot;"; }
clear="vr_tips 0;wait2;vr_tips 1;"
walk() { # <flat|vr>: the script
vronly() { [ "$MODE" = vr ] && echo "$1"; }
local MODE=$1
S="developer 1;map vrtutorial;wait30;god;notarget;"
# lesson 1 run through while the welcome is up: the crouch in lesson 2's room; then the view turned from it
# (its screen looked for in the picture: the view with it, then at once without; unread so soon, it comes back)
S+="$(goto 1300 640 24 0)vr_waitprint 2600 t1_crouch;wait40;screenshot;vr_tips 0;wait3;screenshot;vr_tips 1;$(tip t1_crouch 600)"
S+="wait30;$(goto 1300 640 24 150)wait72;echo TURNED;vr_tips_test shown;"
S+="$(goto 1700 704 24 0)$(vronly "$(tip t1_spectator 2600)")"
# lesson 7: the board, round the pillar facing the alcove; the enemy dies; its rifle's tip, cut short by the beam's
# (lesson 9's trigger touched, that tip's own place not reached); back in lesson 7 the rifle's comes again
S+="$clear$(goto 5216 940 $LOW 270)wait30;$(goto 5330 850 $LOW 315)wait300;"
S+="impulse 205;$(goto 5400 700 $LOW 180)$(tip t2_rifle 600)"
S+="echo CUT;$(goto 4470 256 $LOW 180)vr_waitprint 300 makes way;$(goto 5400 700 $LOW 180)vr_waitprint 1200 t2_rifle;"
# lesson 8: at the bench (no tip: its board says it)
S+="$clear$(goto 4930 310 $LOW 90)wait300;"
# lesson 9: the dark course (its tip, fired above, waited for its place)
S+="$clear$(goto 4400 200 $LOW 270)$(tip t2_beam 2400)"
# lesson 12: in by the north door; lesson 13: at its way in
S+="$clear$(goto 1856 -340 $LOW 200)$(tip t3_chainsaw 2600)"
S+="$clear$(goto 2260 -600 $LOW 0)$(tip t3_kick 3600)wait60;echo END;toggleconsole;quit"
S=$(tr -d '\n' <<<"$S")
}
F='^tips: |tips: .* makes way|^TURNED|^CUT|^spawner|^vr_waitprint|^END|ENGINE CRASH|Host_Error|^TIMEOUT'

run() { # <flat|vr>: the walk
    local x=()
    walk "$1"
    [ "$1" = flat ] && x=(-ExtraArgs "-flatscreenmode")
    bash "$KIT/run.sh" "$AGENT" "${x[@]}" -Out "tutsteps_$1.png" -Timeout 400 -QuitOn "^END" -Script "$S" -Filter "$F" 2>&1 | tr -d '\r'
}
for m in $MODES; do
    log=$(run $m)
    grep -aE "$F" <<<"$log" | cut -c1-150
    has() { grep -qaE "$1" <<<"$log" && echo 1 || echo 0; }
    for t in $TIPS; do check "$(has "^tips: \"$t\" (at|by)")" "$m: the tip $t shown"; done
    for t in $HEADSET; do check "$([ "$(has "^tips: \"$t\" (at|by)")" = "$([ $m = vr ] && echo 1 || echo 0)" ] && echo 1 || echo 0)" "$m: the tip $t in the headset alone"; done
    others=$(grep -aoE '^tips: "t[0-9]_[a-z_]+" (at|by)' <<<"$log" | grep -vE "\"($(tr ' ' '|' <<<"$TIPS $HEADSET t2_wrist t2_key t1_menu"))\"" | sort -u | tr '\n' ' ')
    check "$([ -z "$others" ] && echo 1 || echo 0)" "$m: no other tip came up ($others)"
    px=$(python "$(dirname "$0")/tutorial_steps_check.py" "$TREE/scratch/tutsteps_$m.png" 2>&1 | tail -1 | tr -d '\r')
    check "$(grep -q '^ok' <<<"$px" && echo 1 || echo 0)" "$m: the crouch tip's screen drawn in the view ($px)"
    if [ $m = flat ]; then
        # (still in the view, over the crosshair and between the visor's corners)
        read -r x0 x1 y0 y1 < <(sed -n '/^TURNED/,$p' <<<"$log" | sed -nE 's/^tips: "t1_crouch" up, ([0-9]+) to ([0-9]+)% across and ([0-9]+) to ([0-9]+)% down.*/\1 \2 \3 \4/p' | head -1)
        check "$([ "${x0:-0}" -ge 17 ] && [ "${x1:-99}" -le 83 ] && [ "${y0:-0}" -ge 5 ] && [ "${y1:-99}" -le 43 ] && echo 1 || echo 0)" "$m: turned away, the crouch tip's screen in its place, clear of the crosshair (${x0:-none} to ${x1:-none}% across, ${y0:-none} to ${y1:-none}% down)"
    else
        deg=$(sed -n '/^TURNED/,$p' <<<"$log" | grep -aoE '^tips: "t1_crouch" up, [0-9]+' | head -1 | grep -oE '[0-9]+$')
        check "$([ -n "$deg" ] && [ "$deg" -le 30 ] && echo 1 || echo 0)" "$m: turned away, the crouch tip's screen still in view (${deg:-none} degrees off, 30 at most)"
    fi
    cut=$(sed -n '/^CUT/,$p' <<<"$log")
    check "$(grep -qa 'tips: "t2_rifle" makes way' <<<"$cut" && grep -qaE '^tips: "t2_rifle" (at|by)' <<<"$cut" && echo 1 || echo 0)" "$m: t2_rifle cut short by a fired tip comes back"
    check "$(has '^END')" "$m: the walk reached its end"
done
if [[ $MODES == *flat* ]]; then
    words=$(python "$(dirname "$0")/tutorial_steps_check.py" --texts "$TREE" 2>&1 | tr -d '\r')
    check "$(tail -1 <<<"$words" | grep -q '^ok' && echo 1 || echo 0)" "flat: every tip's words are a flat screen's ($words)"
    # The hub: none of its four tips comes by itself (tipcut: OFF); one shown on demand is out of the way of the settings hut's panel.
    H="developer 1;map vrstart;wait700;god;notarget;echo WALK;$([ $SHOTS = 1 ] && echo 'wait50;screenshot;')"
    H+="${clear}wait300;vr_tips_test vs2_welcome;wait20;vr_tips_test shown;setpos -108 -96 152 0 90 0;noclip 0;setpos -198 -90 152 0 90 0;noclip 0;wait30;echo PANEL;vr_tips_test shown;"
    H+="$([ $SHOTS = 1 ] && echo 'screenshot;')setpos -108 -96 152 0 0 0;noclip 0;wait30;echo AWAY;vr_tips_test shown;"
    H+="${clear}echo OFFTIPS;$(goto -1240 -260 152 110)wait200;$(goto 380 -40 100 0)wait200;$(goto 1160 -600 90 270)wait200;echo OFFEND;"
    # A demo played back brings no tip up; a gate's picture taken with a tip up is the one without (paused, byte for byte).
    C="$TREE/scratch/tutsteps_gate"; mkdir -p "$C/with" "$C/without"
    H+="disconnect;wait30;vr_tips_reset;record tutsteps vrstart;wait900;stop;disconnect;wait30;"
    H+="vr_tips_reset;echo PLAY;playdemo tutsteps;wait240;vr_tips_test shown;echo PLAYED;disconnect;wait30;"
    take() { echo "vr_cache_dir $C/$1;wait5;echo TAKE_$1;vr_gate_picture take;vr_waitprint 2400 gate picture: id1/start;wait400;"; }
    H+="vr_tips 0;map start;wait400;god;notarget;vr_tips 1;vr_tips_test walltorch;wait60;pause;wait30;$(take with)echo UP;vr_tips_test shown;"
    H+="vr_tips 0;wait30;$(take without)pause;vr_tips 1;reset vr_cache_dir;echo END;toggleconsole;quit"
    G="^WALK|^OFFTIPS|^OFFEND|^PANEL|^AWAY|^PLAY|^UP|^TAKE|^Playing demo|^gate picture: .* packed"
    log=$(bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Out "tutsteps_hub.png" -Timeout 300 -QuitOn "^END" \
        -Script "$(tr -d '\n' <<<"$H")" -Filter "$F|$G" 2>&1 | tr -d '\r')
    grep -aE "$F|$G" <<<"$log" | cut -c1-150
    check "$({ sed -n '1,/^WALK/p' <<<"$log"; sed -n '/^OFFTIPS/,/^OFFEND/p' <<<"$log"; } | grep -qaE '^tips: "vs2_' && echo 0 || echo 1)" "hub: none of its tips by itself"
    check "$(sed -n '/^PANEL/,/^AWAY/p' <<<"$log" | grep -qa 'out of the way, ' && echo 1 || echo 0)" "hub: a menu panel pointed at, the tip is out of its way"
    check "$(sed -n '/^AWAY/,$p' <<<"$log" | grep -qaE '^tips: "vs2_welcome" up' && echo 1 || echo 0)" "hub: the panel looked away from, the tip is back"
    play=$(sed -n '/^PLAY *$/,/^PLAYED/p' <<<"$log")
    check "$(grep -qa '^Playing demo' <<<"$play" && ! grep -qaE '^tips: "' <<<"$play" && echo 1 || echo 0)" "a demo played back: no tip over it"
    a=$(cat "$C"/with/gatepictures/*/*.gpc | md5sum); b=$(cat "$C"/without/gatepictures/*/*.gpc | md5sum)
    taken=$(sed -n '/^TAKE_with /,$p' <<<"$log" | grep -ca ' packed')
    check "$(sed -n '/^UP/,$p' <<<"$log" | grep -qa '^tips: "walltorch" up' && [ "$taken" = 2 ] && [ "$a" = "$b" ] && echo 1 || echo 0)" "a gate's picture taken with a tip up has none in it ($taken taken)"
fi
verdict; exit $fail
