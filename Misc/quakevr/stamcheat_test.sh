#!/bin/bash
# stamcheat_test.sh <agent> -- the infinite stamina cheat (infstamina, Debug > Cheats and Recording; stamcheat:
# vr_fatigue.cpp's vr_stamcheat_test, host_cmd.c's Host_InfStamina_f). Headless, fast mode, -flatscreenmode, on vrropes,
# three runs side by side, each ending on its verdict line (-QuitOn):
#   on       `infstamina` typed: the cheat on; a parry (one and two hands), a shove, a blow, a punch, a kick, a slide, a
#            wall jump and the grapple's reel spend nothing; none left (vr_stamina_set 0): the full run and the gadget's
#            row full; hanging from the rope two seconds (vr_rope_flat_test walks into it): full, not draining
#   off      not typed: each of those spends, the run slows, the row empties, the hang drains (the pool as before)
#   refused  deathmatch 1: `infstamina` typed and refused (god's rule): the cheat off, the spends as off's
# Prints "stamcheat_test: N passed, M failed".
AGENT=${1:?agent}
QT_NAME=stamcheat_test
source "$(dirname "$0")/qvrtest.sh"
S=$TREE/scratch; mkdir -p "$S"
F="^stamcheat_test|^Infinite stamina|Host_Error|ENGINE CRASH|Assertion"
BASE="wait60; god; notarget"
run() { # <mode> <script>
    bash "$KIT/run.sh" "$AGENT" -ExtraArgs "-flatscreenmode" -Timeout 120 -QuitOn "^stamcheat_test: [0-9]+ passed" \
        -Filter "$F" -Script "$2" > "$S/stamcheat_$1.log" 2>&1
}
run on "map vrropes; $BASE; infstamina; vr_stamcheat_test on; vr_rope_flat_test" &
run off "map vrropes; $BASE; vr_stamcheat_test off; vr_rope_flat_test" &
run refused "deathmatch 1; map vrropes; $BASE; infstamina; vr_stamcheat_test refused" &
wait
for m in on off refused; do
    out=$(cat "$S/stamcheat_$m.log")
    echo "$out" | grep -a "^stamcheat_test: \(FAIL\|the cheat\|none left\|hung\)" | sed "s/^/$m: /" | cut -c1-220
    expect_verdict "$out" "stamcheat_test" "$m: the cheat and every stamina pool"
done
check $(grep -aq "^Infinite stamina ON" "$S/stamcheat_on.log" && echo 1 || echo 0) "on: the command says Infinite stamina ON"
check $(grep -aq "^Infinite stamina" "$S/stamcheat_refused.log" && echo 0 || echo 1) "refused: no answer in deathmatch (god's rule)"
verdict
exit $fail
