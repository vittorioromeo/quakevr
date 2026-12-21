#!/usr/bin/env bash
# fluidprop_test.sh <agent>: a finite pool's water moves, it is never made anew (vr_geomod_water.cpp's fillBasin;
# vrliquidtest's bays, docs/vr-port/LIQUID_PROPAGATION_HANDOFF.md). His 2026-12-17 saves fluidbug0..3, each a scene:
#   order12/order21 -- bay 5's reservoir breached east then west and west then east: the same water (volume), the west
#                      crater under the reservoir's level wet in both (fluidbug0: the second breach found nothing)
#   emptied         -- bay 3's floating pool drained through its floor, then the room's floor blasted: no waterfall
#                      from the emptied pool (fluidbug1)
#   puddle          -- a little poured water on bay 3's floor is a puddle, not a film over the floor; a crater blasted
#                      in it fills from it and the puddle shrinks, its surface never dropping away (fluidbug2)
#   farhole         -- a crater dug on the floor some way off, then a little water poured: a puddle where it fell, not
#                      run across the floor into the crater (fluidbug2: his puddle vanished into a hole)
#   level           -- bay 1's pool let into the next room, then that room's floor blasted: the level goes down, the
#                      water's volume kept, its surface easing down (never sinking and rising back: fluidbug3)
#   stacked12/21    -- vrgeomodwater's two pools one over the other and a dry basement: the lower let out, then the
#                      upper, and the other way round: both in the basement, none hung at the lower one's old
#                      surface (reviewrest)
#   slab            -- a pour on a slab with an earlier one under it stays on it (it went to the one below, through it)
#   join            -- a puddle joined by a breached pool: no surface eases from over the pool's own height
#   unplug          -- a flooded crater plugged by a brush, the brush undone: flooded again (it stayed dry)
#   undo            -- a brush made, a wall blasted, undo: the brush goes, not a piece of the crater; a brush blasted
#                      away leaves no step that would take the piece that has its id now
#   obsidian        -- water poured by start's lava: no obsidian box made twice
set -u
agent=$1
MAP=vrliquidtest
QT_NAME=fluidprop
source "$(dirname "$0")/qvrtest.sh"
log="$TREE/scratch/fluidprop"
mkdir -p "$log"
T=vr_geomodwater_test
scene() {
    local file=$1 script=$2
    bash "$KIT/run.sh" "$agent" -Script "vr_geomod 1;map $MAP;wait15;god;notarget;$script;wait3;toggleconsole;quit" \
        -Filter "geomodwater|^brush: |: entity .* faces|exit=|TIMEOUT|ERROR" -Timeout 300 > "$log/$file.log" 2>&1
}
verdicts() { # every phase's verdict line in the scene's log passed, and there are at least $2
    local n bad
    n=$(grep -acE "^geomodwater_[a-z]+: [0-9]+ passed, [0-9]+ failed" "$log/$1.log")
    bad=$(grep -acE "^geomodwater_[a-z]+: [0-9]+ passed, [1-9][0-9]* failed" "$log/$1.log")
    grep -aq '^exit=0' "$log/$1.log" && [ "$n" -ge "$2" ] && [ "$bad" -eq 0 ] && echo 1 || echo 0
}
east="$T carve -928 -512 80 1 0 0"
west="$T carve -1072 -512 72 -1 0 0"
after="$T poolcheck volume 6272 64;$T poolcheck wet -1064 -512 8;$T poolcheck wet -1000 -512 8"
scene order12 "$east;$T pools;$west;$T pools;$after"
check "$(verdicts order12 7)" "bay 5 east then west: the water kept and found the west breach"
scene order21 "$west;$T pools;$east;$T pools;$after"
check "$(verdicts order21 7)" "bay 5 west then east: the same"

# (the waterfalls seen while the floods settle: once settled, every one has ended)
scene emptied "$T carve 232 496 128 0 0 -1;$T pools;$T poolcheck cascades 1 12;$T poolcheck volume 7680 80;$T carve 400 600 0 0 0 1;$T pools;$T poolcheck cascades 0 0;$T poolcheck volume 7680 80"
check "$(verdicts emptied 8)" "bay 3: the emptied pool's waterfall not replayed by a blast in the room"

scene puddle "$T inject 480 640 16 water 200;$T pools;$T poolcheck volume 200 8;$T poolcheck cells 100 900;$T poolcheck wet 480 640 1;$T carve 450 640 0 0 0 1;$T watch 480 640 -64 32 300;$T pools;$T poolcheck volume 200 8;$T poolcheck cells 1 799;$T poolcheck wet 450 640 -6"
check "$(verdicts puddle 10)" "a small pour is a puddle that fills a crater in it and shrinks, never vanishing"
# (200 cells reach a film's 801 cells, about 16 cells round: the crater is 36 away)
scene farhole "$T carve 240 480 0 0 0 1;$T pools now;$T inject 480 640 16 water 200;$T pools;$T poolcheck volume 200 8;$T poolcheck wet 480 640 1;$T poolcheck dry 240 480 -6"
check "$(verdicts farhole 6)" "a small pour away from a crater stays a puddle where it fell"

scene level "$T carve -952 512 48 1 0 0;$T pools;$T poolcheck level -1100 512 -64 128 keep;$T carve -840 512 0 0 0 1;$T watch -1100 512 -64 128 300;$T pools;$T poolcheck level -1100 512 -64 128 below;$T poolcheck volume 13920 140"
check "$(verdicts level 7)" "bay 1: the level goes down as a crater is blasted in the flooded room, easing"

scene slab "vr_brush_box 320 480 40 640 800 48;wait20;$T inject 480 640 12 water 20;$T pools;$T inject 480 640 60 water 20;$T pools;$T poolcheck wet 480 640 49;$T poolcheck wet 480 640 1;$T poolcheck volume 40 2"
check "$(verdicts slab 7)" "a pour on a slab stays on it, an earlier one under it"
scene join "$T inject -840 512 16 water 200;$T pools;$T carve -952 512 48 1 0 0;$T pools;$T poolcheck start 128;$T poolcheck volume 14120 140"
check "$(verdicts join 6)" "a puddle and a breached pool joined: the surface eases from the pool's own height"

MAP=vrtesthall
scene unplug "$T carve 212 -256 0 0 0 1;$T pools;$T poolcheck wet 212 -256 -16;vr_brush_box 140 -330 -80 290 -180 0;wait150;$T poolcheck dry 212 -256 -16;vr_brush_undo;wait150;$T poolcheck wet 212 -256 -16"
check "$(verdicts unplug 5)" "a plugged crater unplugged floods again"
scene undo "vr_brush_box 0 0 100 32 32 132;wait5;$T carve 120 -256 0 0 0 1;wait60;vr_brush_undo;wait5;vr_brush_box 110 -266 0 130 -246 12;wait5;$T carve 120 -256 0 0 0 1;wait60;vr_brush_undo"
made=$(grep -aoE "^brush: made [0-9]+" "$log/undo.log" | head -1 | grep -oE "[0-9]+$")
undone=$(grep -aoE "^brush: undone: [0-9]+ made \(removed\)" "$log/undo.log" | head -1 | grep -oE "[0-9]+" | head -1)
check $([ -n "$made" ] && [ "$made" = "$undone" ] && echo 1 || echo 0) "undo after a blast takes the brush made before it (made ${made:-none}, undone ${undone:-none})"
made=$(grep -aoE "^brush: made [0-9]+" "$log/undo.log" | tail -1 | grep -oE "[0-9]+$")
last=$(grep -aE "^brush: (undone|nothing)" "$log/undo.log" | tail -1)
check $(grep -qE "nothing to undo|undone: $made made" <<<"$last" && echo 1 || echo 0) "undo after a brush was blasted takes no piece of the crater (made $made; $last)"

MAP=start
scene obsidian "$T inject 760 997 -90 water 100;wait400;vr_brush_list"
boxes=$(grep -aoE "[0-9]+ faces, .*" "$log/obsidian.log" | grep -vc ladder)
twice=$(grep -aoE "[0-9]+ faces, .*" "$log/obsidian.log" | grep -v ladder | sort | uniq -d | wc -l)
check $([ "$boxes" -ge 1 ] && [ "$twice" -eq 0 ] && echo 1 || echo 0) "obsidian where water meets lava, none made twice ($boxes boxes, $twice twice)"

MAP=vrgeomodwater
lower="$T carve 0 736 -112 0 0 -1"
upper="$T carve 0 736 -16 0 0 -1"
after="$T poolcheck volume 6912 80;$T poolcheck dry 80 800 -40;$T poolcheck dry 80 800 -60;$T poolcheck wet 80 800 -300;$T poolcheck wet 80 800 -228"
scene stacked12 "$lower;$T pools;$upper;$T pools;$after"
check "$(verdicts stacked12 9)" "stacked pools, the lower let out first: the upper falls through it to the basement"
scene stacked21 "$upper;$T pools;$T poolcheck volume 3456 80;$T poolcheck wet 80 800 -40;$lower;$T pools;$after"
check "$(verdicts stacked21 11)" "stacked pools, the upper let into the lower first: both fall to the basement"
verdict
