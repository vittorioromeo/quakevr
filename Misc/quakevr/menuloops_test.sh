#!/usr/bin/env bash
# menuloops_test.sh <agent> [flat] [vr]: a weapon's looping sound is silent while the world stands still (single player's
# menu, console, pause) and comes back after (vr_soundmix.cpp VR_SndHold). The mixer's channels with a volume at the ear or
# a voice with a gain (vr_snd_loops heardcheck), beside all that play (clientcheck: a held one keeps its channel), sound on:
#   saw      your chainsaw idling, its trigger held: heard; the menu, the console, the pause: not; each closed: heard again
#   drill    your drill's motor (the client's own loops)
#   ogre     an armed ogre's drill (scenario ogre_armed_drill)
#   level    the level changed with the menu open, the saw running: silent, and heard once the menu is closed; its rain
#            (an ambience) heard in both
#   mp       a two-player coop game (no pause): the menu leaves them
# Prints PASS/FAIL; exits 1 on a failure.
set -u
AGENT=$1
WHAT=${2:-flat vr}
QT_NAME=menuloops
source "$(dirname "$0")/qvrtest.sh"
L=vr_snd_loops
fresh="map e1m1;wait15;god;notarget"
give() { echo "vr_weapon_grip_mode 1;vr_mock_hand main 0.2 1.1 -0.3 75 0 0;wait20;vr_test_give_wid 14;vr_test_give_flags $1;impulse 149;wait15;impulse 230;wait60"; }
silent() { echo "$L heardcheck $1 0;$L clientcheck $1_kept 4 1"; }
round() { # <label>: heard, then the menu, the console and the pause each open and shut
    local s="$L heardcheck $1_before 4 1"
    s="$s;menu_main;wait30;$(silent $1_menu);togglemenu;wait30;$L heardcheck $1_menu_shut 4 1"
    s="$s;toggleconsole;wait30;$(silent $1_console);toggleconsole;wait30;$L heardcheck $1_console_shut 4 1"
    echo "$s;pause;wait30;$(silent $1_pause);pause;wait30;$L heardcheck $1_pause_shut 4 1"
}
for mode in $WHAT; do
    S="$fresh;$(give 0);$(round saw_idle);+attack;wait40;$(round saw_run);-attack"
    S="$S;$fresh;$(give 1);+attack;wait40;$(round drill_run);-attack"
    S="$S;$fresh;$(give 0);menu_main;wait10;changelevel e1m2;wait120;menu_main;wait30;$L heardcheck level_menu 0 0 saw;$L heardcheck level_menu_rain 9 1 weather;togglemenu;wait90"
    # (in a headset a saw is let go on another level, menu or not: its engine stops)
    [ "$mode" = flat ] && S="$S;$L heardcheck level_shut 4 1 saw"
    S="$S;disconnect;vr_scenario ogre_armed_drill;wait90;$L heardcheck ogre_before 4 1 drill;menu_main;wait30;$L heardcheck ogre_menu 0 0 drill;togglemenu;wait30;$L heardcheck ogre_shut 4 1 drill"
    S="$S;disconnect;wait10;deathmatch 0;coop 1;maxplayers 2;map e1m1;wait60;god;$(give 0);$L clientcheck mp_before 4 1;menu_main;wait30;$L heardcheck mp_menu 4 1;togglemenu"
    S="$S;$L end menuloops_$mode;quit"
    X=""
    [ "$mode" = flat ] && X="-flatscreenmode"
    log=$(bash "$KIT/run.sh" "$AGENT" -Sound -ExtraArgs "$X" -Script "$S" -QuitOn "menuloops_$mode: \d+ passed" -Timeout 300 \
        -Filter "^sndloops|^menuloops|TIMEOUT|exit=|Host_Error" 2>&1 | tr -d '\r')
    grep -a "^sndloops\|TIMEOUT\|Host_Error" <<<"$log" | cut -c1-260
    expect_verdict "$log" "menuloops_$mode" "$mode: the saw's and the drill's loops held while the world stands"
done
verdict
exit $fail
