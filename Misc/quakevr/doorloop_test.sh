#!/bin/bash
# doorloop_test.sh <agent> -- a door broken while it moves leaves no sound playing (doorloop; his note of 2026-12-13:
# "destroying the wooden door in the destruction showcase map while it is opening makes the whirring motor noise keep
# playing indefinitely"). The destruction yard's wooden double door (*3), the sound on (-Sound: what this client's
# channels play is counted, not the server's belief alone), vr_geomoddoors_test's loop phases (vr_geomoddoors_test.cpp):
#   each case: the yard loaded afresh, the player walks up (loopuse: the door opens by its touch field, as for him);
#     closing cases: he steps back once it is open, and it shuts after its wait; then, <ticks> server ticks after the
#     movement's sound started (doors/hydro1.wav, a loop), loopbreak breaks it: a real rocket flown into leaf <leaf>,
#     a blast before it (a grenade's, T_RadiusDamage's), or the command. Before the break the test itself checks that
#     every leaf moves that way and that this client plays the loop on each. 40 ticks later, and 150 after that
#     (loopcheck): the door is off, this client plays no loop and no other sound on its leaves, and the server counts
#     no loop (vr_snd_loops check);
#   the moments: the opening's and the closing's start, middle and last ticks (its travel is 38), each leaf;
#   loopchannels: a loop started on every dynamic channel of the client, each stopped as svc_stopsound stops it: none
#     plays on (the root: S_StopSound never looked at the last four channels).
# Prints PASS/FAIL; exits 1 on a failure.
AGENT=$1; KIT=${KIT:-C:/OHWorkspace/qvr-kit}
source "$(dirname "$0")/qvrtest.sh"
T=vr_geomoddoors_test
# <how> <ticks into the movement> <leaf> <opening|closing>
CASES="rocket 0 0 opening
blast 2 1 opening
command 9 0 opening
rocket 18 1 opening
blast 27 0 opening
rocket 33 1 opening
blast 0 0 closing
rocket 3 1 closing
blast 12 0 closing
rocket 22 1 closing
command 30 0 closing
blast 34 1 closing"
S="vr_geomod 0;vr_debug_sound_log 1"
n=0
while read -r how ticks leaf dir; do
	n=$((n + 1))
	# (the yard's door opens once by itself as the map starts: shut again after its two stops' sounds, a leaf each)
	S="$S;vr_scenario highlight_destruction;vr_waitprint 700x4 doors/hydro2.wav;wait5;echo doorloop: case $how $ticks $leaf $dir"
	S="$S;$T loopuse *3;vr_waitprint 60 doors/hydro1.wav"
	if [ "$dir" = closing ]; then
		S="$S;vr_waitprint 60x2 doors/hydro2.wav;$T loopuse *3 150;vr_waitprint 400 doors/hydro1.wav"
	fi
	[ "$ticks" != 0 ] && S="$S;wait$ticks"
	S="$S;$T loopbreak $how $leaf $dir;wait40;$T loopcheck;vr_snd_loops check ${how}_${ticks}_$dir 0;wait150;$T loopcheck"
done <<<"$CASES"
S="$S;$T loopchannels;vr_snd_loops end doorloop_server;toggleconsole;quit"
log=$(bash $KIT/run.sh $AGENT -Sound -ExtraArgs "-flatscreenmode" -Script "$S" -QuitOn "doorloop_server: \d+ passed" -Timeout 600 \
	-Filter "^geomoddoors|^sndloops|^doorloop|timed out|TIMEOUT|exit=" 2>&1 | tr -d '\r')
grep -a "^doorloop: case\|FAIL\|^geomoddoors: .*\(leaves\|loops\)\|^doorloop_server\|TIMEOUT" <<<"$log"
count() { grep -acE "$1" <<<"$log"; }
check $([ "$(count '^doorloop: case')" = "$n" ] && echo 1 || echo 0) "all $n cases ran"
check $([ "$(count '^geomoddoors_loopbreak: [0-9]+ passed, 0 failed')" = "$n" ] && echo 1 || echo 0) \
	"each door moved as asked, its loop playing on this client, and was broken ($(count '^geomoddoors_loopbreak: [0-9]+ passed, 0 failed') of $n)"
check $([ "$(count '^geomoddoors_loopcheck: 3 passed, 0 failed')" = "$((2 * n))" ] && echo 1 || echo 0) \
	"after each break, at once and later: the door off, no loop and no sound of its leaves on this client ($(count '^geomoddoors_loopcheck: 3 passed, 0 failed') of $((2 * n)))"
check $([ "$(count '^geomoddoors_loop[a-z]*: FAIL')" = 0 ] && echo 1 || echo 0) "no check of the loop phases failed"
expect_verdict "$log" "doorloop_server" "the server counts no loop after any break"
check $([ "$(count "^doorloop_server: $n passed")" = 1 ] && echo 1 || echo 0) "... once a case"
expect_verdict "$log" "geomoddoors_loopchannels" "a loop on any dynamic channel stops with svc_stopsound"
verdict
exit $fail
