#!/bin/bash
# stereo_single_es_test.sh <agent> -- Vulkan multiview with the Quest profile
# and desktop preset. Draw four grunts, loot beams and the limb test in e1m1.
# Hold the game still, verify the number of views actually submitted at each
# capture, then compare the eyes. Also exercise the models' depth prepass.
# Second scene (questopt6f): the hub (vrstart) at its start with the Quest 3's eyes (vr_mock_fov quest3: each eye sees
# more on its own side), where only the left eye sees the cliff and the pier's post at its left edge: three two-pass
# shots 150 frames apart, then single-pass; each eye identical to two-pass where the three agree (the hub's water moves
# while paused), and the left eye's own part non-empty. (The pass once drew from the right eye's merged cull of the
# frame before: what only the left eye saw was missing, black where the sky is drawn later.)
# Prints PASS/FAIL lines and `stereo_single_es: N passed, M failed`; exits 1 on a failure.
AGENT=${1:-quest}
source "$(dirname "$0")/qvrtest.sh"
S=$TREE/scratch/stereo_single_es; mkdir -p "$S"
GAME=$KIT/bases/$AGENT/qbase${QVR_LANE:+.lane$QVR_LANE}/quakevr
SHOT="vr_eyeshot 1; wait3"
GRUNTS="vr_physics_spawn monster_army 56 -30;vr_physics_spawn monster_army 56 30;vr_physics_spawn monster_army 64 0;vr_physics_spawn monster_army 80 -55"
# Allow the effects to settle before the first capture. The Vulkan programs
# already support both views. Even with the game paused, a few combat pixels
# alternate every frame in each mode. Match frame parity between captures
# (the mode switch waits one extra frame for vr_stereo_single_ran).
SCRIPT="vr_standalone_preset 0; vr_stereo_single 0; vr_dynres 0; sv_random_seed 7; vr_particle_seed 7; map e1m1; wait120; god 1; notarget"
SCRIPT="$SCRIPT; setpos 1312 1150 -240 0 270 0; wait60; $GRUNTS; wait30; vr_limb_test 10; wait150; pause"
SCRIPT="$SCRIPT; wait600; vr_stereo_single_info; $SHOT; vr_stereo_single_info; vr_stereo_single 1; vr_waituntil vr_stereo_single_ran == 1 20000; wait6; vr_stereo_single_info; $SHOT; vr_stereo_single_info"
SCRIPT="$SCRIPT; vr_multiview_check; toggleconsole; quit"
# shots <dir> <started>: the eye shots taken since <started> copied as shot1.L.png, shot1.R.png, ...; prints their count
shots() {
    local n=0 f
    for f in $(ls -tr "$GAME"/eyeshots/*_L.png 2>/dev/null); do
        if [ "$f" -nt "$2" ]; then n=$((n + 1)); cp "$f" "$1/shot$n.L.png"; cp "${f%_L.png}_R.png" "$1/shot$n.R.png"; fi
    done
    echo $n
}
started="$S/started"
touch "$started"
# Compare Auto on a tiler (direct shading) with a forced depth pass for the entire local rig.
MOBILE="${SCRIPT/vr_multiview_check;/vr_alias_prepass_body 1; wait5; $SHOT; vr_blob_shadows 1; vr_entity_shadows 1; wait5; $SHOT; r_perf_off 1; wait5; $SHOT; vr_multiview_check;}"
bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-vkmobile" -Timeout 600 \
    -Filter "vr_stereo_single [01]|PIPELINE MISSED|vr_multiview_check|rror" \
    -QuitOn "^vr_multiview_check: [0-9]+ passed" -Script "$MOBILE" > "$S/run.log" 2>&1
n=$(shots "$S" "$started")
# (the info line after the shot: the frames since the one before it, the shot's among them)
two_pass() {
    check $(grep -qaE 'vr_stereo_single 0: multiview available; 0 of 3 frames single-pass' "$1" && echo 1 || echo 0) "$2: the reference shot used separate eyes"
    check $(grep -qa 'PIPELINE MISSED' "$1" && echo 0 || echo 1) "$2: no missing pipelines"
}
two_pass "$S/run.log" mobile
info=$(grep -a -A1 "vr_stereo_single 1:" "$S/run.log" | tr '\n' ' ')
check $(grep -qE "multiview available; 3 of 3 frames single-pass" <<<"$info" && echo 1 || echo 0) "the shot frames single-pass"
# Compare the pixels in two eye images. Return -1 if their sizes differ.
pcdiff() {
    python -c "import sys; sys.path.insert(0, sys.argv[1]); from pixdiff_ab import read_png; a, b = read_png(sys.argv[2])[2], read_png(sys.argv[3])[2]; print(-1 if len(a) != len(b) else sum(a[i:i + 3] != b[i:i + 3] for i in range(0, len(a), 3)))" \
        "$TREE/Misc/quakevr" "$1" "$2" 2>/dev/null
}
for eye in L R; do
    d=""; e=""
    if [ "$n" -ge 2 ]; then
        d=$(pcdiff "$S/shot1.$eye.png" "$S/shot2.$eye.png")
    fi
    if [ "$n" -ge 3 ]; then
        e=$(pcdiff "$S/shot2.$eye.png" "$S/shot3.$eye.png")
    fi
    check $([ "$n" -ge 2 ] && [ "$d" = "0" ] && echo 1 || echo 0) "eye $eye single-pass identical to two-pass (${d:-no shots}: pixels differing)"
    shadow=""
    if [ "$n" -ge 5 ]; then
        shadow=$(pcdiff "$S/shot4.$eye.png" "$S/shot5.$eye.png")
    fi
    check $([ "$shadow" = "0" ] && echo 1 || echo 0) "eye $eye blob shadows identical with every floor trace and disc drawn"
    check $([ "$n" -ge 3 ] && [ "$e" = "0" ] && echo 1 || echo 0) "eye $eye identical with local depth pre-pass (${e:-no shots} pixels differ)"
done
expect_verdict "$(cat "$S/run.log")" "vr_multiview_check" "the device draws both eyes in one pass"

# The same scene under the PC's desktop profile with the world's models' depth pre-pass (vr_alias_prepass_world 1, the
# PC's default; the Quest presets turn it off) (mvalias): the pass draws it through the alias depth program's twin (it
# once skipped it there: each covered pixel of a model shaded about twice, 2.3x the two-pass models' GPU in combat_48).
# A third shot single-pass with the pre-pass off: the pass's image the same with it. The left eye identical to two-pass;
# the right eye's ~7,400 pixels on the desktop (your hands at its bottom edge, a few model pixels; not the pre-pass:
# the same with it off) as a bound (<= 10,000 of 1,048,576), not 0.
P=$S/pc; mkdir -p "$P"
SCRIPT_PC="${SCRIPT/vr_standalone_preset 0; /vr_alias_prepass_world 1; }"
SCRIPT_PC="${SCRIPT_PC/vr_multiview_check;/vr_alias_prepass_world 0; wait5; $SHOT; vr_gl_alias_opaque 0; wait5; $SHOT; vr_multiview_check;}"
touch "$P/started"
bash $KIT/run.sh $AGENT -Timeout 600 -Filter "vr_stereo_single [01]|PIPELINE MISSED|vr_multiview_check|rror" \
    -QuitOn "^vr_multiview_check: [0-9]+ passed" -Script "$SCRIPT_PC" > "$P/run.log" 2>&1
n=$(shots "$P" "$P/started")
two_pass "$P/run.log" desktop
info=$(grep -a -A1 "vr_stereo_single 1:" "$P/run.log" | tr '\n' ' ')
check $(grep -qE "multiview available; 3 of 3 frames single-pass" <<<"$info" && echo 1 || echo 0) "PC: the shot frames single-pass"
for eye in L R; do
    d=""; e=""
    if [ "$n" -ge 3 ]; then
        d=$(pcdiff "$P/shot1.$eye.png" "$P/shot2.$eye.png")
        e=$(pcdiff "$P/shot2.$eye.png" "$P/shot3.$eye.png")
    fi
    check $([ "$n" -ge 3 ] && [ "$e" = "0" ] && echo 1 || echo 0) "PC: eye $eye single-pass the same with the models' depth pre-pass as without (${e:-no shots}: pixels differing)"
    # The general shader keeps the discard paths for gates and morphs.
    opaque=""
    if [ "$n" -ge 4 ]; then
        opaque=$(pcdiff "$P/shot3.$eye.png" "$P/shot4.$eye.png")
    fi
    check $([ "$opaque" = "0" ] && echo 1 || echo 0) "PC eye $eye matches with both opaque and general model shaders (${opaque:-no shots} pixels differ)"
    if [ $eye = L ]; then
        check $([ "$n" -ge 3 ] && [ "$d" = "0" ] && echo 1 || echo 0) "PC: eye L single-pass identical to two-pass (${d:-no shots}: pixels differing)"
    else
        check $([ "$n" -ge 3 ] && [ "${d:--1}" -ge 0 ] && [ "$d" -le 10000 ] && echo 1 || echo 0) "PC: eye R single-pass as two-pass but the known desktop edge (${d:-no shots}: pixels differing; <= 10000)"
    fi
done
expect_verdict "$(cat "$P/run.log")" "vr_multiview_check" "PC: the device draws both eyes in one pass"

# The hub, the Quest 3's eyes: what only the left eye sees.
H=$S/hub; mkdir -p "$H"
SCRIPT="vr_standalone_preset 0; vr_stereo_single 0; vr_dynres 0; vr_mock_fov quest3; sv_random_seed 7; vr_particle_seed 7; map vrstart; wait120; god 1"
SCRIPT="$SCRIPT; notarget; wait60; pause; wait300; vr_stereo_single_info; $SHOT; vr_stereo_single_info; wait150; $SHOT; wait150; $SHOT; vr_stereo_single 1"
SCRIPT="$SCRIPT; vr_waituntil vr_stereo_single_ran == 1 20000; wait5; vr_stereo_single_info; $SHOT; vr_stereo_single_info; echo stereo_single_es hub: shots done"
SCRIPT="$SCRIPT; toggleconsole; quit"
touch "$H/started"
bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-vkmobile" -Timeout 600 \
    -Filter "vr_stereo_single [01]|PIPELINE MISSED|shots done|rror" \
    -QuitOn "^stereo_single_es hub: shots done" -Script "$SCRIPT" > "$H/run.log" 2>&1
n=$(shots "$H" "$H/started")
two_pass "$H/run.log" hub
info=$(grep -a -A1 "vr_stereo_single 1:" "$H/run.log" | tr '\n' ' ')
check $(grep -qE "multiview available; 3 of 3 frames single-pass" <<<"$info" && echo 1 || echo 0) "the hub's shot frames single-pass"
for eye in L R; do
    r=""
    if [ "$n" -ge 4 ]; then
        r=$(python "$TREE/Misc/quakevr/stereo_single_still.py" "$H/shot1.$eye.png" "$H/shot2.$eye.png" "$H/shot3.$eye.png" "$H/shot4.$eye.png" 2>/dev/null)
    fi
    # (up to 200 of ~850,000: the moving water's pixels that matched by chance in the three two-pass shots; the bug
    # this guards against differed in ~90,000 in the left fifth alone)
    check $([ -n "$r" ] && [ "${r%% *}" -ge 0 ] && [ "${r%% *}" -le 200 ] && echo 1 || echo 0) "hub eye $eye single-pass as two-pass where it is still (${r:-no shots}: differing, of still; <= 200)"
done
# (the left eye's own part: its left fifth, where the right eye does not reach at the cliff's and the post's distance)
check $([ "$n" -ge 4 ] && python "$TREE/Misc/quakevr/stereo_single_still.py" --left 0.2 "$H/shot1.L.png" "$H/shot2.L.png" "$H/shot3.L.png" "$H/shot4.L.png" 2>/dev/null | grep -qE "^0 of [0-9]{4,}" && echo 1 || echo 0) \
    "hub: the left eye's own part (its left fifth) still and identical"
verdict
exit $fail
