#!/usr/bin/env bash
# pourfalls_test.sh <agent>: a poured liquid's stream shows where it is poured, and only while it is (vr_geomod_water.cpp
# apply: a fall by the pour it comes from). vrtesthall's floor, water, slime and lava each:
#   far    -- pour A, let it end, pour B 250 units off (the two puddles one): B's stream, not A's again
#   near   -- then pour C 48 units from A: C's stream, not A's again (it was added to A's pour, and fell from there)
#   again  -- A poured again: its stream again
#   load   -- pour A, save, load, pour B: B's stream, not A's
#   sweep  -- 40 pours of 100 cells 24 units apart (more than are kept apart): none refused, all their water there (not lava: the hall has water it sets in)
#   blast  -- pour A, then the floor under its puddle blasted: A's stream not shown again
# Prints PASS/FAIL; exits 1 on a failure.
set -u
agent=$1
MAP=vrtesthall
QT_NAME=pourfalls
source "$(dirname "$0")/qvrtest.sh"
log="$TREE/scratch/pourfalls"
mkdir -p "$log"
T=vr_geomodwater_test
A="-400 -500"
B="-150 -500"
C="-352 -500"
pour() { echo "$T inject $1 180 $2 ${3:-1200};$T pools;wait200"; }
at() { echo "$T poolcheck fallat $1 $2"; }
start="map $MAP;wait15;god;notarget"
scene() { # <file> <script> <verdicts wanted>
    bash "$KIT/run.sh" "$agent" -Script "vr_geomod 1;$2;wait3;toggleconsole;quit" \
        -Filter "geomodwater|exit=|TIMEOUT|ERROR" -Timeout 300 > "$log/$1.log" 2>&1
    local n bad
    n=$(grep -acE "^geomodwater_[a-z]+: [0-9]+ passed, [0-9]+ failed" "$log/$1.log")
    bad=$(grep -acE "^geomodwater_[a-z]+: [0-9]+ passed, [1-9][0-9]* failed" "$log/$1.log")
    grep -a "waterfalls seen" "$log/$1.log" | cut -c1-150
    check "$(grep -aq '^exit=0' "$log/$1.log" && [ "$n" -ge "$3" ] && [ "$bad" -eq 0 ] && echo 1 || echo 0)" "$1 ($n checks, $bad failed)"
}
for kind in water slime lava; do
    S="$start;$(pour "$A" $kind);$(at "$A" yes)"
    S="$S;$(pour "$B" $kind);$(at "$B" yes);$(at "$A" no)"
    S="$S;$(pour "$C" $kind);$(at "$C" yes);$(at "$A" no);$(at "$B" no)"
    S="$S;$(pour "$A" $kind);$(at "$A" yes);$(at "$B" no)"
    scene "far_near_$kind" "$S" 16
done
scene load "$start;$(pour "$A" lava);save pourfalls;wait10;load pourfalls;wait60;$(pour "$B" lava);$(at "$B" yes);$(at "$A" no)" 6
sweep="$start"
for ((i = 0; i < 40; i++)); do sweep="$sweep;$T inject $((-600 + 24 * i)) -500 100 water 100;wait2"; done
scene sweep "$sweep;$T pools;$T poolcheck volume 4000 40;$(at "336 -500" yes)" 43
scene blast "$start;$(pour "$A" water);$(at "$A" yes);$T carve -400 -500 0 0 0 1;$T pools;$(at "$A" no)" 6
verdict
