#!/bin/bash
# physbugs_climb_test.sh <agent> [cases] -- the grappling hook and climbing on physics objects, headless, each case its own
#   short run, side by side (default: all of them):
#   downed   a grunt and a knight knocked down with the hook in them: the reel brings the lying body, and they get up
#   pickup   a hooked quad and pentagram let go of in the air: they fall, and float where they land as they were placed
#   rope     the drawn rope stands still while the game is paused, and two splitscreen seats see it swing at its own speed
#   holster  a holstered grappling gun's rope comes out of it, not out of another grappling gun lying at your feet
#   crate    standing on a crate with both hands on a higher one's edge costs no stamina; hanging off it beside it does
#   bank     pushed up out of water onto a bank that is a brush entity, as easily as onto the world's own
#   sound    a hand taking hold of a wooden crate, or of a wooden door's edge, sounds of wood; of a metal block, of metal
#   when     Mantle When (Let Go, Jump) mantles where the automatic mantle does, the body flush against the wall
# Prints each check's PASS/FAIL and one verdict line; exits 1 on a failure. Logs: scratch/physbugs_climb_<run>.log.
AGENT=$1
QT_NAME=physbugs_climb
source "$(dirname "$0")/qvrtest.sh"
CASES=${2:-downed pickup rope holster crate bank sound when}
S=$TREE/scratch
mkdir -p "$S"

# play <run> <filter> <script>: one run of the game in the background, its log scratch/physbugs_climb_<run>.log.
play() {
    bash "$KIT/run.sh" "$AGENT" -Script "$3;wait5;echo PBC_END;toggleconsole;quit" -Filter "$2|ENGINE|TIMEOUT|^PBC_" \
        -QuitOn "^PBC_END" -Timeout 150 $EXTRA > "$S/physbugs_climb_$1.log" 2>&1 &
    sleep 0.5 # (each run takes a folder of its own as it starts)
    LOGS="$LOGS $S/physbugs_climb_$1.log"
    playing=$((playing + 1))
    [ $((playing % 4)) = 0 ] && wait # (four games at a time)
}
log() { tr -d '\r' < "$S/physbugs_climb_$1.log"; }
wants() { [[ " $CASES " == *" $1 "* ]]; }
# within <a> <b> <most>: 1 when both are numbers at most <most> apart.
within() { awk -v a="$1" -v b="$2" -v m="$3" 'BEGIN { d = a - b; print (a != "" && b != "" && d <= m && d >= -m) ? 1 : 0 }'; }

# A grappling gun in the main hand, aimed level.
GUN="developer 1;vr_weapon_grip_mode 1;map vrtesthall;wait60;god;notarget;vr_knockdown_test 20;wait5;impulse 151;wait10;vr_mock_hand main 0.2 1.3 -0.3 70 0 0"

# --- downed: hit, knocked down half a second later, the reel held for 12 s.
downed() { # <kind>
    local st="vr_knockdown_test 5;wait36" many="" i
    for i in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30; do many="$many$st;"; done
    play "downed$1" "^grapple: hook .* bit |^knockdown: .*(: state|rises|gets up)" \
        "vr_agrunt_repl 0;vr_agknight 0;vr_knockdown_debug 1;$GUN;vr_test_spawn $1;vr_test_spawn_dist 200;impulse 241;wait30;vr_grapple_debug 1;+attack;wait30;-attack;wait5;vr_knockdown_test 0;wait36;vr_knockdown_test 5;echo PBC_REEL;vr_mock_button main secondary 1;$many"
}
downedChecks() { # <kind> <classname's end> <name>
    local l away last
    l=$(log "downed$1")
    check $(grep -aq "bit monster_$2" <<<"$l" && grep -aq "monster_$2: state 1" <<<"$l" && echo 1 || echo 0) "downed: the hook is in a $3, knocked down"
    # (you at 0 -288, the monster hooked some 240 units ahead: where its body is, the last time it is seen lying)
    away=$(grep -a "monster_$2: state 1" <<<"$l" | tail -1 | awk '{ x = $(NF - 2); y = $(NF - 1) + 288; printf "%.0f", sqrt(x * x + y * y) }')
    check $(within "${away:-999}" 0 100) "downed: the reel brings the lying $3 to you (it lies ${away:-?} units away)"
    last=$(grep -a "monster_$2: state" <<<"$l" | tail -1)
    check $(grep -q "state 0" <<<"$last" && echo 1 || echo 0) "downed: the $3 gets up by itself within 12 s (at the end: ${last#knockdown: })"
}

# --- pickup: hooked from 160 units above it, let go of in the air.
pickup() { # <run> <classname> <impulse: 43 the detach button, 45 the reel-in button>
    play "pickup_$1" "^grapple: hook .* bit |^EDICT|^(origin|movetype) " \
        "$GUN;vr_physics_spawn $2 200;wait30;echo PBC_PLACED;edict 49;noclip;setpos 0 -288 200 0 90 0;wait5;vr_grapple_debug 1;+attack;wait4;vr_grapple_test_aim 0 -88 46;wait30;-attack;wait5;vr_mock_button main secondary 1;wait35;impulse $3;wait2;echo PBC_LETGO;edict 49;vr_mock_button main secondary 0;wait200;echo PBC_LATER;edict 49"
}
heightAt() { sed -n "/PBC_$2/,\$p" <<<"$1" | grep -a "^origin" | head -1 | tr -d "'" | awk '{ print $4 }'; } # <log> <mark>
pickupChecks() { # <run> <classname> <what>
    local l placed letgo later
    l=$(log "pickup_$1")
    placed=$(heightAt "$l" PLACED) letgo=$(heightAt "$l" LETGO) later=$(heightAt "$l" LATER)
    check $(grep -aq "bit $2" <<<"$l" && awk -v a="$placed" -v b="$letgo" 'BEGIN { print (a != "" && b - a > 25) ? 1 : 0 }' || echo 0) "pickup: $3 reeled up (z ${placed:-?} to ${letgo:-?})"
    check $(within "$later" "$placed" 2) "pickup: $3 let go of falls, and floats above the floor as it was placed (z ${later:-?}, placed at ${placed:-?})"
}

# --- rope: the hook let go of high up, its rope falling (drawn: only a drawn rope swings).
DUMP="vr_grapple_rope_draw_dump"
rope() {
    EXTRA="-Draw" play rope_paused "^rope drawn" \
        "$GUN;vr_mock_hand main 0.2 1.3 -0.3 100 0 0;+attack;wait90;-attack;wait5;impulse 43;wait12;pause;wait5;$DUMP;wait60;$DUMP;pause;wait15;$DUMP"
    EXTRA="-Draw -ExtraArgs -flatscreenmode" play rope_seats "^rope drawn|^seat_fill" \
        "volume 0;bgmvolume 0;developer 1;deathmatch 0;coop 1;maxplayers 2;map vrtesthall;wait120;seat_fill 2;wait300;seat 1 god;seat 2 god;seat 1 impulse 151;wait20;+attack;wait90;-attack;wait5;impulse 43;wait12;$DUMP;wait3;$DUMP;wait3;$DUMP"
}
unwrapped() { log "$1" | tr '\n' ' ' | tr -s ' ' | sed 's/rope drawn/\n&/g'; } # (the console's lines broken at its width)
moved() { awk -v a="$1" -v b="$2" 'BEGIN { n = split(a, p, " "); m = split(b, q, " "); print (n == 3 && m == 3) ? sqrt((p[1]-q[1])^2 + (p[2]-q[2])^2 + (p[3]-q[3])^2) : "" }'; }
ropeChecks() {
    local m a b c still on ms
    m=$(unwrapped rope_paused | grep -a "^rope drawn" | sed 's/.*its middle at *\([-0-9.]* *[-0-9.]* *[-0-9.]*\).*/\1/')
    a=$(sed -n 1p <<<"$m") b=$(sed -n 2p <<<"$m") c=$(sed -n 3p <<<"$m")
    still=$(moved "$a" "$b") on=$(moved "$b" "$c")
    check $(within "$still" 0 0.01) "rope: paused, it stands still (its middle moved ${still:-?} units in 60 paused frames)"
    check $(awk -v m="$on" 'BEGIN { print (m != "" && m > 0.5) ? 1 : 0 }') "rope: it was falling, and falls on after the pause (${on:-?} units in 15 frames)"
    ms=$(unwrapped rope_seats | grep -a "^rope drawn" | sed 's/.* units in *\([0-9.]*\) ms.*/\1/' | sort -n | head -1)
    check $(log rope_seats | grep -aq "seat_fill: 2 players" && awk -v m="$ms" 'BEGIN { print (m != "" && m > 5) ? 1 : 0 }' || echo 0) "rope: with two seats it moves once a frame, by the frame's own time (its last step ${ms:-?} ms, never an extra one of 2 ms)"
}

# --- holster: a grappling gun dropped at your feet; another's hook in the far wall, and it goes into the right chest holster.
holster() {
    local take="+grabright;vr_mock_button main grip 1;impulse 151;wait20" drop="-grabright;vr_mock_button main grip 0;wait60"
    EXTRA="-Draw" play holster "^rope drawn|^grapple report|^ *[0-9]+ progs/.*grpple" \
        "developer 1;vr_weapon_grip_mode 0;map vrtesthall;wait60;god;notarget;vr_knockdown_test 20;wait5;vr_mock_hand main 0.2 1.3 -0.3 70 0 0;$take;$drop;$take;vr_grapple_debug 1;+attack;wait90;-attack;wait5;vr_mock_hand main 0.12 1.3 -0.15;wait40;$drop;impulse 239;wait3;$DUMP;vr_dumpview"
}
holsterChecks() {
    local l from gun d
    l=$(unwrapped holster)
    from=$(grep -a "^rope drawn" <<<"$l" | head -1 | sed 's/.*degrees off; *from *\([-0-9.]* *[-0-9.]* *[-0-9.]*\),.*/\1/')
    gun=$(log holster | grep -a "grpple" | sed 's/.*org (\([^)]*\)).*/\1/' | head -1)
    d=$(moved "$from" "$gun")
    check $(grep -aq "gun holster" <<<"$l" && echo 1 || echo 0) "holster: the gun is holstered, its hook in the wall"
    check $(within "${d:-999}" 0 12) "holster: its rope comes out of it (from ${from:-?}, ${d:-?} units from the holstered gun at ${gun:-?})"
}

# --- the climbs: mock-hand plays (climb/physbugs_climb_plays.py).
P=$S/climb
Z() { log "$1" | grep -a "Player pos" | tail -1 | sed 's/.*(\([^)]*\)).*/\1/' | awk '{ print $3 }'; } # where you end, its height

# A crate (48 high) under your feet, two stacked ones (96) ahead.
crate() { # <play>
    play "crate_$1" "^climb: .*(holds|lets go)|^climbstamina|Player pos" \
        "map vrclimb;wait30;god;notarget;developer 1;setpos -300 -58 24 0 90 0;noclip;wait20;vr_test_spawn_dist 48;vr_test_spawn 121;impulse 241;wait60;setpos -300 -100 24 0 90 0;noclip;wait20;vr_test_spawn_dist 40;vr_test_spawn 120;impulse 241;wait90;setpos -300 -54 76 0 90 0;noclip;wait60;vr_climb_debug 2;vr_mock_play $P/pbc_$1.txt;wait360;viewpos"
}
crateChecks() {
    local n
    n=$(log crate_stand | grep -ac "^climbstamina")
    check $(log crate_stand | grep -aq "main hand holds" && [ "$n" = 0 ] && within "$(Z crate_stand)" 72 1 || echo 0) "crate: standing on a crate, both hands on a ledge for 3 s: no stamina spent ($n frames spent some)"
    n=$(log crate_hang | grep -ac "^climbstamina")
    check $(log crate_hang | grep -aq "main hand holds" && [ "$n" -gt 100 ] && within "$(Z crate_hang)" 77.5 2.5 || echo 0) "crate: pulled up off it, hanging over it: it tires ($n frames spent some)"
}

# vrmantle's pool 1 (its edge 16 over the water), a brush box against its bank: the bank 32 further out, as high.
bank() {
    play bank "^climb: .*(holds|pushes|mantle)|pushing down|^brush: made|Player pos" \
        "map vrmantle;wait15;god;notarget;vr_brush_box 192 -560 -112 320 -528 0;wait60;vr_climb_debug 1;vr_weapon_grip_mode 0;vr_water_jump 0;+grabmain;wait2;vr_test_give_wid 5;impulse 149;wait10;setpos 256 -580 -26 0 90 0;noclip;wait20;vr_mock_play $P/pbc_bank.txt;wait520;viewpos"
}
bankChecks() {
    check $(log bank | grep -aq "pushing down on it, on entity" && echo 1 || echo 0) "bank: in the water, the armed hand pushed down on a brush entity's bank holds it"
    check $(within "$(Z bank)" 24 2) "bank: a short push, and you are out on it, as on the world's own (you end at z $(Z bank), the bank's 24)"
}

# A block 48 over your feet, 16 ahead of you: the crate (vrclimb), or before e1m2's start a brush box with the picture of its
# wooden doors (marked wood in data/geomod_textures.txt) or a metal one.
sound() { # <run> <map, your place, the command that makes it>
    play "sound_$1" "^climb: .*holds|^physsound: .* grabs|^brush: made" \
        "map $2;wait90;vr_climb_debug 1;vr_debug_physsound 1;vr_mock_play $P/pbc_stand.txt;wait260"
}
soundChecks() { # <run> <what> <the sound>
    local said
    said=$(log "sound_$1" | grep -a -m1 "^physsound: .* grabs" | sed 's/.*grabs a hold on/on/')
    check $(echo "$said" | grep -q "): $3," && echo 1 || echo 0) "sound: a hand takes hold of $2: it sounds of $3 ($said)"
}

# e1m1's ledge as climb/flush_mantle_test.sh has it (its top z 64), the head some 13 over it.
when() { # <run> <Mantle When> <play>
    play "when_$1" "^climb: .*(holds|lets go|mantle|falls)|Player pos" \
        "map e1m1;wait30;god;notarget;vr_climb_debug 1;vr_climb_mantle_trigger $2;setpos 433 695.5 24 0 90 0;noclip;wait40;vr_mock_play $P/pbc_$3.txt;wait390;viewpos"
}
whenChecks() {
    check $(within "$(Z when_auto)" 88 2) "when: the automatic mantle takes you up here (you end at z $(Z when_auto), the ledge's 88)"
    check $(within "$(Z when_letgo)" 88 2) "when: Let Go: so does letting go at the same height (z $(Z when_letgo))"
    check $(within "$(Z when_jump)" 88 2) "when: Jump: so does a jump (z $(Z when_jump))"
    check $(within "$(Z when_low)" 24 2) "when: Let Go lower: you fall (z $(Z when_low))"
}

python "$TREE/Misc/quakevr/climb/physbugs_climb_plays.py" "$P"
playing=0
wants downed && { downed 0; downed 5; }
wants pickup && { pickup detach item_artifact_super_damage 43; pickup back item_artifact_invulnerability 45; }
wants rope && rope
wants holster && holster
wants crate && { crate stand; crate hang; }
wants bank && bank
box="e1m2;wait30;god;notarget;wait20;vr_brush_box 1472 1600 248 1520 1648 312"
wants sound && { sound crate "vrclimb;wait30;god;notarget;setpos -300 -100 24 0 90 0;noclip;wait20;vr_test_spawn_dist 40;vr_test_spawn 120;impulse 241"; sound door "$box adoor09_2"; sound metal "$box qvrladder_metal"; }
wants when && { when auto 0 flush; when letgo 1 flush; when jump 2 jump; when low 1 low; }
wait
wants downed && { downedChecks 0 army grunt; downedChecks 5 knight knight; }
wants pickup && { pickupChecks detach item_artifact_super_damage "a quad (the detach button)"; pickupChecks back item_artifact_invulnerability "a pentagram (the reel-in button)"; }
wants rope && ropeChecks
wants holster && holsterChecks
wants crate && crateChecks
wants bank && bankChecks
wants sound && { soundChecks crate "a wooden crate" wood; soundChecks door "a wooden door's edge" wood; soundChecks metal "a metal block" metal; }
wants when && whenChecks
check $(grep -aqE "ENGINE|TIMEOUT" $LOGS && echo 0 || echo 1) "no engine error, crash or timeout"
verdict
exit $fail
