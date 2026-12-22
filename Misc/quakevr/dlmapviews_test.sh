#!/bin/bash
# dlmapviews_test.sh <agent> -- the world's dynamic lights in a texture (vr_gl_world_dlmap, the Quest's; on the PC through
# vr_gl_pc_forms 4) hold what each view needs (Quake/vr/vr_dlightmap.cpp; archive/ROUND28.md "astralights"):
#  - swap: a red light replaced by a blue one in its place: the texture has the blue one the very next frame, also with the
#    light held at 36 Hz; a small change of brightness, a torch's flicker, still waits a frame (quest90's gain);
#  - eyes: turned all round by a door, the Quest 3's field of view (each eye sees past the other's inner edge): no door a
#    light reaches drawn by the second eye without it, but on the one frame it comes into that eye alone;
#  - seats: two splitscreen seats in two rooms, a light before each: the picture is the lights' loop's (the light texture
#    holds one seat's). The Standalone preset: with map lights in the view the world takes the loop anyway.
# Three games at once. Ends on "dlmapviews: N passed, M failed".
AGENT=${1:?agent}
source "$(dirname "$0")/qvrtest.sh"
S=C:/OHWorkspace/qvr-agents/$AGENT/scratch
mkdir -p "$S"
F="^dlmap_probe|texture's|^[0-9. -]+$|== |dlmap views|composed|Host_Error|Sys_Error|ENGINE CRASH|exit="

L="vr_gl_world_dlmap_testlight 4390 60 -100 250"
D="vr_gl_world_dlmap_probe 4390 16 -124"
one() { echo "$L 1 0.1 0.1; wait10; echo == steady$1; $D; $L 0.1 0.1 1; wait; echo == swapped$1; $D; wait10; $L 1 0.1 0.1; wait10; $L 0.9 0.1 0.1; wait; echo == flicker$1; $D; wait10"; }
QVR_LANE=1 bash $KIT/run.sh $AGENT -Timeout 200 -QuitOn "DLV_DONE" -Filter "$F" -Script "vr_gl_pc_forms 4; vr_gl_world_dlmap 1; map vrtutorial; wait60; god; notarget; setpos 4390 330 -100 12 270 0; wait30; vr_gl_world_dlmap_rate 0; $(one 0); vr_gl_world_dlmap_rate 36; $(one 36); echo DLV_DONE; toggleconsole; quit" > "$S/dlmapviews_swap.log" 2>&1 &

TURN=""
for Y in $(seq 0 2 358); do TURN="$TURN; setpos 330 575 30 0 $Y 0; wait3"; done
QVR_LANE=2 bash $KIT/run.sh $AGENT -Timeout 200 -QuitOn "DLV_DONE" -Filter "$F" -Script "vr_mock_fov quest3; vr_gl_pc_forms 4; vr_gl_world_dlmap 1; map e1m1; wait60; god; notarget; setpos 330 575 30 0 180 0; vr_gl_world_dlmap_testlight 310 575 60 200 1 1 1; wait10; vr_gl_world_dlmap_views 1$TURN; vr_gl_world_dlmap_info; echo DLV_DONE; toggleconsole; quit" > "$S/dlmapviews_eyes.log" 2>&1 &

QVR_LANE=3 bash $KIT/run.sh $AGENT -Clean -Out "$S/dlmapviews_seats.png" -ExtraArgs "-flatscreenmode -noudp" -Timeout 250 -QuitOn "DLV_DONE" -Filter "$F" -Script "volume 0; bgmvolume 0; vr_gl_pc_forms 4; vr_standalone_preset 0; vr_gl_quake_dlights 0; vr_gl_world_dlmap 0; deathmatch 0; coop 1; maxplayers 2; map e1m1; wait120; seat_fill 2; wait400; seat 1 god; seat 2 god; seat 1 notarget; seat 2 notarget; seat 1 setpos 330 575 30 0 180 0; seat 2 setpos -272 2928 -40 0 0 0; wait200; screenshot; wait5; seat 1 vr_gl_world_dlmap_testlight 230 575 60 300 2 1 0.5; seat 2 vr_gl_world_dlmap_testlight -172 2928 0 300 2 1 0.5; wait30; screenshot; wait5; vr_gl_world_dlmap 1; wait30; screenshot; wait5; echo DLV_DONE; toggleconsole; quit" > "$S/dlmapviews_seats.log" 2>&1 &
wait

# The last probe after "== <name>": the texture's red, green, blue (the console wraps long lines).
drawn() { tr -d '\r' < "$S/dlmapviews_swap.log" | tr '\n' ' ' | sed "s/.*== $1 //; s/ == .*//; s/.*the texture's *//" | awk '{print $1, $2, $3}'; }
is() { drawn "$1" | awk -v c="$2" '{ print (NF == 3 && ((c == "red" && $1 > 3 * $3) || (c == "blue" && $3 > 3 * $1))) ? 1 : 0 }'; }
for R in 0 36; do
    check "$(is steady$R red)" "rate $R: the red light in the texture ($(drawn steady$R))"
    check "$(is swapped$R blue)" "rate $R: the blue light in its place a frame later ($(drawn swapped$R))"
done
A=$(drawn steady0 | awk '{print $1}'); C=$(drawn flicker0 | awk '{print $1}')
check "$([ -n "$A" ] && [ "$A" = "$C" ] && echo 1 || echo 0)" "a flicker still waits a frame ($A then $C)"
V=$(tr -d '\r' < "$S/dlmapviews_eyes.log" | grep -a "dlmap views" | tail -1)
N=$(echo "$V" | sed 's/.* \([0-9]*\) later views.*/\1/'); M=$(echo "$V" | sed 's/.*, \([0-9]*\) doors.*/\1/')
check "$([ "${N:-0}" -ge 500 ] && [ "${M:-99}" -le 2 ] && echo 1 || echo 0)" "the second eye's doors lit (${M:-none} unlit in ${N:-0} views; at most the one frame each side they come in)"
SHOTS=$(tr -d '\r' < "$S/dlmapviews_seats.log" | sed -n 's/.*full size in //p')
R=$(python "$(dirname "$0")/dlmapviews_check.py" "$SHOTS" 2>&1)
echo "$R"
for N in 1 2; do
    check "$(echo "$R" | grep -c "seat $N: ok")" "seat $N's light on its walls, as the lights' loop draws it"
done
grep -ahE "Host_Error|Sys_Error|ENGINE CRASH" "$S"/dlmapviews_{swap,eyes,seats}.log
verdict; exit $fail
