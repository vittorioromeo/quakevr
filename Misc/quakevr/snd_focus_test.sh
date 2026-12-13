#!/bin/bash
# snd_focus_test.sh <agent> -- Mute Sound When Not Focused (snd_muteonfocusloss, Ironwail PR 609; snd_dma.c S_BlockSound,
# in_sdl.c's focus events): whether the sound is held (vr_debug_window's report, "sound blocked N") as the window loses
# and regains the focus (vr_debug_window focuslost|focusgained: SDL's own events, pushed), on a flat screen and in VR
# (the mock headset), with the setting on (the default), off, and changed while the focus is away; and the setting
# written to a config and read back.
#   flat: on: held while the focus is away, free when it is back. Off: never held. Turned off while held: free at once
#         (never left silent). Turned on while the focus is away: held from the next loss on.
#   VR:   never held, whatever the setting (the player is in the headset, not at the desktop).
# The sound device is SDL's dummy one (SDL_AUDIODRIVER=dummy: the sound system runs, nothing is heard), the volumes 0.
# Ends on the verdict line "snd_focus: N passed, M failed"; exits 1 on a failure. Writes quakevr/cfgtest_sndfocus.cfg
# (git-ignored).
AGENT=${1:?worktree name}
source "$(dirname "$0")/qvrtest.sh"

# (the pushed event is handled by the next frame's IN_SendKeyEvents: two frames, then the report)
lose="vr_debug_window focuslost;wait2"
gain="vr_debug_window focusgained;wait2"
# report <tag>: the tag's line, then vr_debug_window's report
report() { echo "echo sndfocus $1;vr_debug_window"; }

# run <extra args> <script>: OUT = the tags' and the reports' lines
run() {
    OUT=$(SDL_AUDIODRIVER=dummy bash "$KIT/run.sh" "$AGENT" -Sound -ExtraArgs "$1" \
        -Script "volume 0;bgmvolume 0;wait2;$2;echo sndfocus done;toggleconsole;quit" \
        -Filter "^sndfocus |^vr_debug_window: |^vr_menu_row: |snd_muteonfocusloss\"? is|CRASH|Host_Error" -QuitOn "^sndfocus done" -Timeout 180 2>&1 | tr -d '\r')
}

# blocked <tag>: the "sound blocked" number of the report after the tag's line (empty without one)
# (echo ends its line with a space)
blocked() { awk -v tag="sndfocus $1" '{ line = $0; sub(/ +$/, "", line) } line == tag { want = 1; next } want && /^vr_debug_window: / { sub(/.*sound blocked /, ""); print $1 + 0; exit }' <<<"$OUT"; }
# is <tag> <number> <what>
is() { local b; b=$(blocked "$1"); check $([ "$b" = "$2" ] && echo 1 || echo 0) "$3 (sound blocked ${b:-?}, want $2)"; }

run "-flatscreenmode" "snd_muteonfocusloss 1;$(report start);$lose;$(report lost_on);$gain;$(report back_on);\
$lose;snd_muteonfocusloss 0;wait2;$(report off_while_held);$gain;$(report back_off);\
$lose;$(report lost_off);snd_muteonfocusloss 1;wait2;$(report on_while_away);$gain;$lose;$(report lost_again);\
snd_muteonfocusloss 0;snd_muteonfocusloss 1;$gain;$(report back_toggled);\
snd_muteonfocusloss 0;writeconfig cfgtest_sndfocus;snd_muteonfocusloss 1;exec cfgtest_sndfocus.cfg;wait2;snd_muteonfocusloss;vr_menu_row snd_muteonfocusloss"
check $(grep -q "^vr_debug_window: .*VR off" <<<"$OUT" && echo 1 || echo 0) "flat: the reports say VR off"
is start 0 "flat: free at the start"
is lost_on 1 "flat, on: held while the focus is away"
is back_on 0 "flat, on: free when the focus is back"
is off_while_held 0 "flat: turned off while held: free at once"
is back_off 0 "flat, off: free when the focus is back"
is lost_off 0 "flat, off: not held while the focus is away"
is on_while_away 0 "flat: turned on while the focus is away: not held yet"
is lost_again 1 "flat, on again: held from the next loss of the focus"
is back_toggled 0 "flat: off and on while held, the focus back: free"
check $(grep -qE "snd_muteonfocusloss\"? is \"0" <<<"$OUT" && echo 1 || echo 0) "flat: the setting read back from a config"
check $(grep -q "^vr_menu_row: snd_muteonfocusloss on .*\"Mute Sound When Not Focused\" unav 0" <<<"$OUT" && echo 1 || echo 0) "flat: its row on the sound page"

run "" "snd_muteonfocusloss 1;$(report start);$lose;$(report lost_on);$gain;$(report back_on);snd_muteonfocusloss 0;$lose;$(report lost_off);$gain"
check $(grep -q "^vr_debug_window: .*VR on" <<<"$OUT" && echo 1 || echo 0) "VR: the reports say VR on"
is start 0 "VR: free at the start"
is lost_on 0 "VR, on: not held while the focus is away"
is back_on 0 "VR, on: free when the focus is back"
is lost_off 0 "VR, off: not held while the focus is away"
verdict
exit $fail
