#!/bin/bash
# zfix_static_test.sh <agent> [pictures folder] [prefix] -- gl_zfix on static brush entities (func_illusionary; Ironwail's
# fix for its issue 584, Quake/r_world.c R_AddBModelPassCalls: pushed back like the other brush entities, but for their
# alpha-tested surfaces, the decals), on vrzfix (Misc/quakevr/make_vrzfix_map.py): five static entities on a wall 1400
# units away, on a flat screen and in VR (the mock headset). Three frames of the same view: the bare wall
# (r_drawentities 0), gl_zfix 0 and gl_zfix 1, measured by zfix_static_shots.py (each entity's pixels that differ from the
# bare wall, and between the two gl_zfix frames):
#   proud (an opaque slab 1 unit proud of the wall): seen with gl_zfix 1;
#   decal (alpha-tested, an eighth of a unit proud): seen, and the same pixels with gl_zfix 0 and 1 (never pushed);
#   thin (opaque, a quarter of a unit proud): seen with gl_zfix 0, behind the wall with gl_zfix 1: it gets the push, as a
#     func_wall there does (a third of a unit at 1400; before the fix a static entity got none);
#   glass, flush (a translucent and an opaque one in the wall's own plane): never in front of the wall (three found).
# Pictures (the wall's band of the three frames, enlarged): <pictures folder>/<prefix>_flat.png and _vr.png (default:
# scratch, zfix_static). Ends on the verdict line "zfix_static: N passed, M failed"; exits 1 on a failure.
AGENT=${1:?worktree name}
source "$(dirname "$0")/qvrtest.sh"
WT=C:/OHWorkspace/qvr-agents/$AGENT
PICS=${2:-$WT/scratch}
PREFIX=${3:-zfix_static}
SHOTS=$WT/quakevr/screenshots

# number <rows> <name> <field>: a measure's number (empty without the row)
number() { awk -v n="$2:" -v f="$3" '$2 == n { for (i = 3; i < NF; i += 2) if ($i == f) print $(i + 1) }' <<<"$1"; }
# holds <what> <awk condition>
holds() { check $(awk "BEGIN { print ($2) ? 1 : 0 }" 2>/dev/null || echo 0) "$1 ($2)"; }

# measure <label> <extra args>: three frames, then ROWS = zfix_static_shots.py's lines
measure() {
    bash "$KIT/run.sh" "$AGENT" -ExtraArgs "$2" \
        -Script "r_drawviewmodel 0;crosshair 0;map vrzfix;wait15;god;wait30;r_drawentities 0;wait5;screenshot;wait2;r_drawentities 1;gl_zfix 0;wait5;screenshot;wait2;gl_zfix 1;wait5;screenshot;wait2;echo zfix_static shots done;toggleconsole;quit" \
        -Filter "^zfix_static |CRASH|Host_Error" -QuitOn "^zfix_static shots done" -Timeout 180 > "$WT/scratch/zfix_static_$1.log" 2>&1
    ROWS=$(python "$TREE/Misc/quakevr/zfix_static_shots.py" "$SHOTS" "$1" "$PICS/${PREFIX}_$1.png")
    echo "$ROWS"
}

# checks <label>
checks() {
    local l=$1 n
    n=$(awk '$2 == "found" { print $3 }' <<<"$ROWS")
    holds "$l: three static entities found on the wall (none of the two in its plane)" "${n:-0} == 3"
    [ "${n:-0}" = "3" ] || return
    holds "$l proud: seen with gl_zfix 1" "$(number "$ROWS" proud seen1) >= 0.8 * $(number "$ROWS" proud seen0) && $(number "$ROWS" proud seen0) > 0"
    holds "$l decal: seen with gl_zfix 1" "$(number "$ROWS" decal seen1) > 0 && $(number "$ROWS" decal seen1) == $(number "$ROWS" decal seen0)"
    holds "$l decal: not pushed (the same pixels with gl_zfix 0 and 1)" "$(number "$ROWS" decal moved) == 0"
    holds "$l thin: pushed behind the wall with gl_zfix 1, like a func_wall there" "$(number "$ROWS" thin seen0) > 0 && $(number "$ROWS" thin seen1) == 0"
}

measure flat "-flatscreenmode"
checks flat
measure vr ""
checks vr
verdict
exit $fail
