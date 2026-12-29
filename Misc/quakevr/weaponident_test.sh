#!/bin/bash
# weaponident_test.sh <agent> -- no weapon ever turns into another (weaponident, his words 2026-11-30: "when I tried to pick
# up a thunderbolt it became a crystal lance in my hand. All these weapons should be completely separate").
# vr_ad_test 235 (Quake/game/weaponident_test.cpp): the weapons sharing a weapon id found from the game's tables (Dwell's
# variants and AD's upgrades), laid as the toolgun lays them, every pair taken in both orders,
# holstered and drawn, a weapon key away and back, 4 frames on (PlayerPostThink's guard), then all at once saved and
# loaded (a scratch save weaponident_test.sav in quakevr/). The stock game and AD both support all eight variants.
# Check all fourteen ordered pairs, the verdict and the guard. Exits 1 on a failure.
AGENT=$1
source "$(dirname "$0")/qvrtest.sh"
for set in stock ad; do
    games=""
    [ "$set" = ad ] && games="-game ad -game quakevr"
    log=$(bash $KIT/run.sh $AGENT ${games:+-Games "$games"} -ExtraArgs "-nomapindex -noaddons" \
        -Script "map e1m1;wait10;god;notarget;vr_mock_button main grip 1;vr_mock_button off grip 1;wait2;vr_ad_test 235" -QuitOn "weaponident: [0-9]+ passed" -Timeout 400 \
        -Filter "weaponident|rror|exit=" 2>&1 | tr -d '\r')
    echo "$log" | grep -E "FAIL|weaponident: [0-9]+ weapons|not here|with no pickup" | head -12
    check $(grep -q 'weaponident: 8 weapons sharing a weapon id, 14 ordered pairs' <<<"$log" && echo 1 || echo 0) "$set: all weapon pairs were exercised"
    expect_verdict "$log" weaponident "$set: every weapon sharing an id stays itself"
    check $(grep -q "with no pickup or swap$" <<<"$log" && echo 0 || echo 1) "$set: the guard saw no weapon change by itself"
    check $(grep -q "exit=quit-on" <<<"$log" && echo 1 || echo 0) "$set: the run ended on the verdict"
done
verdict
exit $fail
