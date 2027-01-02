#!/bin/bash
# breach_test.sh <agent> -- the same strikes, collision and props in flat and mock VR.
# Uses the shipped maps. Distances are actual point or player traces.
AGENT=$1
source "$(dirname "$0")/qvrtest.sh"
B=vr_breach_test
R=vr_rubble_test
W="-132 480 22 0 -1 0"
P="$B probe -132 480 22 -132 372 22"
S="sv_random_seed 7;vr_geomod 1;vr_geomod_protect 0;vr_geomod_impacts 1;vr_geomod_loose 1"
S="$S;vr_geomod_rubble_max 32;vr_geomod_rubble_keep 1;vr_geomod_rubble_life 0.5;vr_geomod_aftermath 1"
S="$S;map vrdestruct;wait50;god;notarget;impulse 9;wait10;$B fractures;$R clear"
# The stand is 12 units thick. Six pellets by themselves leave the collision plane in place.
# Reload the latent damage, then chop until the last real collision trace clears the stand.
S="$S;$P 51 53;$B strike pellet 5 6 $W;wait12;$B check 6 0 0 0 0;$P 51 53"
S="$S;save qvr_breach;load qvr_breach;wait30;$B strike axe 20 1 $W;wait36;$B check 1 1 0 0 0;$P 54 56"
# Keep the original pit while capacity is exhausted. Promote it without another hit when space returns.
S="$S;vr_geomod_blast_reserve 99999;$B strike axe 20 1 $W;wait25;$B check 2 1 0 0 0;$P 54 56"
S="$S;vr_geomod_blast_reserve 160;wait48;$B check 2 2 0 0 0;$P 59 61"
S="$S;$B strike axe 20 1 $W;wait36;$B check 3 2 0 0 0;$B strike axe 20 1 $W;wait36;$B check 4 3 1 0 0;$P 108 108;$B loose 1"
# Steel container. A real super spike, a beam and a powered nail, with damage measured on the far side.
S="$S;$B target 50 -630 66;$B fire super 18 1 50 -480 66 0 -1 0;wait62;$B hurt 1 17;$B check 5 4 2 1 0"
S="$S;$B probe 50 -480 66 50 -644 66 164 164;$B target 15 -630 42;$B strike bolt 30 1 15 -480 42 0 -1 0;wait62;$B hurt 1 29;$B check 6 5 3 2 0;$R check"
S="$S;$B target -20 -630 66;$B strike nail 9 1 -20 -480 66 0 -1 0 quad;wait62;$B hurt 1 8;$B check 7 6 4 3 0"
# A second wall and a thick slab each stop a shot. The residual nail cannot bore again.
S="$S;$B target -55 -712 42;$B strike super 18 1 -55 -480 42 0 -1 0;wait62;$B hurt 0 0;$B check 9 7 5 4 0"
S="$S;$B target 369 -496 76;$B strike bolt 30 1 236 -496 76 1 0 0;wait48;$B hurt 0 0;$B probe 236 -496 76 369 -496 76 83 88"
# Volley frames overlap. No credit lost during async promotion and no penetration from ordinary pellets.
A="600 36 80 0 1 0"
S="$S;$B strike pellet 5 8 $A;wait;$B strike pellet 5 10 $A;wait;$B strike pellet 5 28 $A;wait90"
S="$S;$B probe 600 36 80 600 165 80 129 129;$B check 56 10 6 4 0;$B loose 2"
S="$S;save qvr_breach;load qvr_breach;wait50;$B loose 2;$B target 600 -42 80;$B toss 1 600 32 80 0 -780 0;wait25;$B hurt 1 199"
# A dense pile on the bridge rolls, settles, wakes to another blast and falls if the bridge is cut.
S="$S;vr_geomod_loose 0;$R clear;$R pile city2_1 -3 -181 16 24;wait164;$R check 24 24 0 1 1"
S="$S;$R blast 0 -180 24;wait4;$R check 1 24 24 1 1 1;$R clear"
# A second cut exposes raw material. Its pieces and the original facing must both survive a reload.
S="$S;$R pile qvrinwood -3 -181 16 12;$R pile city2_1 -3 -181 16 12;wait164"
S="$S;save qvr_breach;load qvr_breach;wait60;$R check 24 24 0"
S="$S;$B strike axe 100 1 0 -181 80 0 0 -1;wait100;$R check 1 32 32 0 0 0 1"
S="$S;$R clear;$R pile city2_1 500 40 14 48;wait168;$R check 32 32 0"
S="$S;setpos 500 -16 24 0 90 0;noclip;wait30;+forward;wait25;-forward;wait10;$R check 32 32 0 1 1 0 0 1"
S="$S;vr_geomod_rubble_max 6;wait70;$R check 6 6 0"
S="$S;vr_geomod_rubble_keep 0;wait5;$R check 0 0"
# A weak point never stops a shot that can pierce an intact wall. An offset beam gets credit
# for a real exit even in the same volley as another pellet. Save with the first cut pending.
S="$S;$B strike pellet 5 16 -55 -480 72 0 -1 0;save qvr_breach;load qvr_breach;wait35"
S="$S;$B probe -55 -480 72 -55 -630 72 106 108;$B target -52 -630 72;$B strike bolt 30 1 -52 -480 72 0 -1 0"
S="$S;$B strike pellet 5 1 -56 -480 72 0 -1 0;wait60;$B hurt 1 29;$B check 2 1 1 1 0"
# Behind the store, a crosspiece braces a row of planks. Monster pellets take more
# work than the player's. Breaking the planks alone still leaves the brace in the way.
H="$B probe 580 329 27 700 329 27"
T="580 329 31 1 0 0"
S="$S;$H 40 56 player;$B strike pellet 5 10 $T monster;wait32;$B probe 580 329 31 700 329 31 61 63"
S="$S;$B strike pellet 5 2 $T monster;wait32;$B probe 580 329 31 700 329 31 64 66"
S="$S;$B strike axe 100 1 $T;wait60;$H 40 56 player;$B strike axe 100 1 580 329 40 1 0 0;wait60;$H 120 120 player"
# A break does not give the Thunderbolt a second beam's worth of range.
S="$S;$B target 62 -630 28;$B strike bolt 30 1 62 -16 28 0 -1 0;wait46;$B hurt 0 0"
S="$S;$B probe 62 -16 28 62 -640 28 624 624;$B target -10 -630 25;$B strike bolt 30 1 -10 -72 25 0 -1 0;wait46;$B hurt 1 29"
# Scripted map effects share weapon code but must not excavate the world on their own.
S="$S;$B strike bolt 80 6 38 -480 29 0 -1 0 trap;wait32;$B probe 38 -480 29 38 -644 29 103 105"
# Disabled rules. The beam by itself is below steel's first threshold with penetration off.
S="$S;vr_geomod_penetration 0;$B target 38 -630 29;$B strike bolt 30 1 38 -480 29 0 -1 0;wait42;$B hurt 0 0"
S="$S;vr_geomod_impacts 0;$B strike pellet 15 24 38 -480 29 0 -1 0;wait25;$B probe 38 -480 29 38 -644 29 103 105"
# A weak continuous beam keeps probing the same blind pit every frame.
# A second player's independent chop must open the stand before the beam stops.
beam="$B strike bolt 1 1 236 -496 76 1 0 0"
S="$S;vr_geomod_impacts 1;vr_geomod_penetration 1;map vrdestruct;wait45;god;notarget;$beam;wait25;$B strike axe 100 1 $W"
for i in {1..24}; do S="$S;$beam;wait"; done
S="$S;$B check 26 2 1 0 0;$P 108 108"
# Shoot along the short brick ruin, then into the newly exposed inner surface.
# Deepening that pit must remove exactly the same solid with and without a reload.
I="410 14 46 -1 0 0"
S="$S;vr_geomod_loose 0;vr_brush_bake 0;map vrdestruct;wait45;god;notarget;$B strike pellet 5 54 $I;wait48"
S="$S;$B strike pellet 5 12 $I;wait48;$B check 66 2 0 0 0;save qvr_breach"
S="$S;$B strike pellet 5 14 $I;wait48;$B check 80 3 0 0 0;vr_geomod_net hash"
# The disabled bake cannot consume requests. Read the actual initial texels twice.
S="$S;vr_brush_rebake check;wait;vr_brush_rebake check;vr_brush_bake 1"
S="$S;load qvr_breach;wait45;$B strike pellet 5 14 $I;wait48;$B check 14 1 0 0 0;vr_geomod_net hash;vr_geomod_loose 1"
# A recorded overhand swing. Its second impact is on the long split's angled
# rim, outside the nominal chip radius. It should deepen the first cut.
S="$S;map vrdestruct;wait45;god;notarget;$B strike axe 24 1 -138.0862 480 58.28683 0 -1 0;wait36"
S="$S;save qvr_breach;load qvr_breach;wait35"
for i in {1..3}; do S="$S;$B strike axe 24 1 -138.77325 480 46.80129 0 -1 0;wait36"; done
S="$S;$B check 3 2 1 0 0;$B probe -132 480 42 -132 372 42 108 108"
# The thin boards in the store give way on the second chop. Only the breakthrough drops a plank.
S="$S;vr_geomod_protect 1;map vrdestruct;wait64;god;notarget;setpos 607 267 26 -18 0 0;wait20"
S="$S;$B strike axe 24 1 607 267 67 1 0 0;wait48;$B check 1 1 0 0 0;$B loose 0"
S="$S;$B strike axe 24 1 607 267 67 1 0 0;wait70;$B check 2 2 1 0 0;$B loose 1;vr_geomod_protect 0"
# A weak hit on an abutting board must neither soften steel nor harden wood.
S="$S;map vrdestruct;wait45;god;notarget;vr_brush_box 95 180 0 165 196 128 qvrinwood"
S="$S;vr_brush_box 165 180 0 235 196 128 wizmet1_3;wait20"
S="$S;$B strike pellet 4 1 162 100 50 0 1 0;$B strike bolt 30 1 168 100 50 0 1 0;wait36;$B check 2 1 0 0 0"
S="$S;$B strike pellet 4 1 168 100 92 0 1 0;$B strike bolt 30 1 162 100 92 0 1 0;wait36;$B check 4 2 1 1 0"
# Secret door frame in E1M1. A direct hit against exposed reinforcement must not
# count as another hit against the breakable rim whose bounds overlap the hole.
C="700 575 136 1 0 0"
S="$S;vr_geomod_impacts 1;vr_geomod_penetration 1;vr_geomod_protect 1;vr_geomod_explosions 0;nomonsters 1;map e1m1;wait50"
S="$S;god;notarget;$B strike pellet 5 80 $C;wait60;$B probe 700 575 136 830 575 136 47 49"
S="$S;$B strike bolt 80 1 $C;$B strike pellet 5 80 $C;wait60;$B check 80 1 0 0 0;$B probe 700 575 136 830 575 136 47 49"
S="$S;vr_geomod_protect 0;vr_geomod_explosions 1"
# Use actual input. At chopping distance a loose plank may have to leave by the back.
P="$B probe -132 480 42 -132 372 42"
S="$S;vr_geomod_impacts 1;vr_geomod_loose 1;vr_geomod_penetration 1;nomonsters 1;map vrdestruct;wait45"
S="$S;god;notarget;vr_weapon_grip_mode 1;impulse 9;wait5;impulse 152;wait35;$P 51 53;echo breach_axe"
for mode in flat vr; do
    extra=()
    if [ "$mode" = flat ]; then
        extra=(-ExtraArgs "-flatscreenmode")
        swing="setpos -132 463 24 0 270 0;wait20"
        for i in {1..5}; do swing="$swing;vr_flat_punch main;wait70"; done
    else
        # A non-integral number of frames per swing samples the full arc.
        # Move forward into the growing pit as it gets deeper.
        swing="vr_mock_swing 0.406"
        for y in 453 451 447 445; do swing="$swing;setpos -132 $y 24 0 270 0;wait210"; done
        swing="$swing;vr_mock_swing 0"
    fi
    end="$B check;$B loose 1;$P 108 108"
    # A blast beside a torch mount reaches the protruding metal too. The struck
    # brickwork determines the prop and the sparks. Level the mock hand's 70° pitch.
    pitch=0
    if [ "$mode" = vr ]; then pitch=-70; fi
    end="$end;sv_random_seed 4;vr_geomod_rubble_keep 1;map vrdestruct;wait64;god;notarget;noclip;impulse 9;wait20"
    end="$end;setpos 249 397 50 0 0 0;wait30;$R clear;echo breach_seam;vr_geomodx_test blastview 0 $pitch;wait100;$B loose 2;$R check"
    if [ "$mode" = vr ]; then
        # A grunt fires at a crouched player through the same low cover as crouch_test.
        # All volleys up to and including the break are stopped. Only the next one hits.
        end="$end;nomonsters 0;vr_geomod_protect 1;sv_random_seed 4;map vrteleporters;wait60;notarget"
        end="$end;vr_mock_hand head 0 1.0 0;wait5;setpos 760 120 24 0 0 0;wait15"
        for i in {1..11}; do end="$end;vr_crouch_test 12;wait26"; done
        end="$end;$B check 132 3 1 0 0;vr_crouch_test 12;wait26;$B check 132 3 1 0 0"
        # Just one prop slot. Save flushes the next fracture at the apex of a throw
        # (36 ticks at 72 Hz). The brick stays until it lands, then a plank can replace it.
        end="$end;disconnect;wait5;vr_debris 0;vr_debris_mp_max 1;maxplayers 4;coop 1;deathmatch 0;sv_random_seed 7;vr_geomod_protect 0"
        end="$end;map vrdestruct;wait64;god;notarget;echo breach_arc;$B strike pellet 5 54 410 14 46 -1 0 0;wait186;$B loose 1"
        end="$end;vr_throw_gravity 0;vr_throw_self_grace 0.1;$B toss 0 0 -181 35 0 0 400;wait36"
        end="$end;$B strike axe 100 1 $W;save qvr_breach;$B loose 1;wait148;$B loose 1"
        end="$end;$B strike axe 100 1 $T;wait74;$B loose 1;$B check 56 3 2 0 0"
    else
        # A single ordinary nail stops at the steel. Repeat with a real Quad powerup.
        # The 4x damage bonus applies once to the weaker nail that exits.
        for quad in 0 1; do
            end="$end;sv_random_seed 4;map vrdestruct;wait60;god;notarget;noclip;impulse 9;wait15"
            end="$end;setpos 15 -441 24 0 270 0;impulse 156;wait45"
            if [ "$quad" = 1 ]; then end="$end;impulse 255;wait12"; fi
            end="$end;$B target 15 -630 46;+attack;wait3;-attack;wait60;$B check 1 $quad $quad $quad 0"
            if [ "$quad" = 1 ]; then end="$end;$B hurt 12 14"; else end="$end;$B hurt 0 0"; fi
        done
        # The paired gates at y=640 and 928 carry the beam across the gap.
        # Move the player 144 closer. Both shots pierce, only the closer one can reach the target.
        end="$end;vr_teleporters 1;vr_portals 1;vr_portals_walk 1;vr_geomod_loose 0;sv_random_seed 4"
        for y in 296 440; do
            end="$end;map vrteleporters;wait60;god;notarget;noclip;impulse 9;wait15;setpos -256 $y 24 0 90 0;impulse 161;wait45"
            end="$end;vr_brush_box -300 1080 0 -214 1088 96;wait40;$B target -260 1270 48"
            end="$end;+attack;wait5;-attack;wait64;$B check 1 1 1 1 0"
            if [ "$y" = 296 ]; then end="$end;$B hurt 0 0"; else end="$end;$B hurt 1 29"; fi
        done
        # A single Quad pulse through the container hits a real explosive box.
        # Both boxes detonate while the first cut is finishing. Save during the
        # shot, then check all three edits survived without a second blast on load.
        end="$end;nomonsters 0;vr_geomod_protect 1;vr_geomod_loose 1;map vrdestruct;wait64;god;notarget;noclip;impulse 9;wait22"
        end="$end;setpos 76 -425 24 2 270 0;impulse 161;wait45;impulse 255;wait12;echo breach_chain"
        end="$end;+attack;wait4;-attack;save qvr_breach;wait120;$B check 1 1 1 1 0;vr_geomod_net hash"
        end="$end;load qvr_breach;wait100;$B check 0 0 0 0 0;vr_geomod_net hash;$R check"
    fi
    end="$end;echo breach_done;toggleconsole;quit"
    log=$(bash "$KIT/run.sh" "$AGENT" -Draw "${extra[@]}" -Script "$S;$swing;$end" -Timeout 320 -QuitOn "breach_done" \
        -Filter '^breach|^vr_breach|^rubble|^aftermath|^crouchtest:|^brush_rebake_check:|^geomodnet_hash|Host_Error|SV_Error' 2>&1 | tr -d '\r')
    grep -aE '^breach:|^rubble:|^aftermath:|FAIL|TIMEOUT|ERROR' <<<"$log"
    for phase in fractures strike check probe fire hurt toss loose; do
        expect_verdict "$log" "breach_$phase" "$mode $phase"
    done
    expect_verdict "$log" "rubble_test" "$mode rubble"
    check $(awk '/^breach_seam/ {seam=1} seam && /^breach: prop 0 vr_brick / {brick=1}
        seam && /^aftermath:/ {ok=(brick && /, 0 glows,/); seam=0} END {print ok ? 1 : 0}' <<<"$log") \
        "$mode rocket beside metal trim ejects a brick without glowing metal"
    if [ "$mode" = vr ]; then
        check $(awk '/^crouchtest: crouched 1 / { ++n; if (n <= 11 && $9 != 0) early++; last=$9 }
            END {print (n==12 && !early && last>0) ? 1 : 0}' <<<"$log") "grunt hits through cover only after opening it"
        check $(awk '/^breach_arc/ {arc=1} arc && /^breach: prop / {
                ++n; if (n==1) id=$6
                if (n<=3 && $6==id && $4=="vr_brick") brick++
                if (n==4 && $4=="vr_crate_piece") plank++
            } END {print (n==4 && brick==3 && plank==1) ? 1 : 0}' <<<"$log") "recycle a brick only after it lands"
    else
        check $(awk '/^breach_chain/ {chain=1}
            chain && /^geomodnet_hash:/ && $4=="boxes=3" { if (++n==1) first=$5; last=$5 }
            chain && /^aftermath: 0 mouths,/ {quiet=1}
            END {print (quiet && n==2 && first~/^hash=./ && first==last) ? 1 : 0}' <<<"$log") \
            "Quad through steel detonates both boxes and preserves all three cuts on reload"
    fi
    check $(awk '/^breach_chain/ {exit} /^geomodnet_hash:/ { if (++n==1) first=$5; last=$5; if ($4=="boxes=1") reuse++ }
        END {print (n==2 && reuse==2 && first~/^hash=./ && first==last) ? 1 : 0}' <<<"$log") \
        "$mode three cuts share one region and match after reload"
    check $(awk '/^brush_rebake_check: 0 bakes landed, 0 changed/ { if (++n == 1) first=$12; last=$12 }
        END {print (n==2 && first~/^[0-9a-f]+,$/ && first==last) ? 1 : 0}' <<<"$log") \
        "$mode initial lighting is stable with baking off"
    check $(sed -n '/^breach_axe/,$p' <<<"$log" | grep -q 'breach: 1 loose props' && echo 1 || echo 0) "$mode axe through timber leaves one throwable plank"
    check $(grep -qE '^aftermath: 8 mouths, .* [1-9][0-9]* flakes, [1-9][0-9]* glows, .* [1-9][0-9]* scorches' <<<"$log" && echo 1 || echo 0) "$mode two-sided effects, heat, scorch and crumbling"
    check $(grep -q '^breach_done' <<<"$log" && ! grep -qaE 'FAIL|[1-9][0-9]* failed|Host_Error|SV_Error|TIMEOUT' <<<"$log" && echo 1 || echo 0) "$mode completed every check"
done
# Both views share one edit and one pair of bursts. Put the players on opposite
# sides of the container, then have the second seat use its own weapon controls.
for mode in split mixed; do
    extra=()
    join="vr_coop_flatseat 1"
    if [ "$mode" = split ]; then
        extra=(-ExtraArgs "-flatscreenmode")
        join="seat_join 0"
    fi
    seats="vr_geomod 1;vr_geomod_protect 0;vr_geomod_impacts 1;maxplayers 4;coop 1;deathmatch 0;map vrdestruct;wait45"
    seats="$seats;god;notarget;setpos 15 -646 34 0 90 0;wait15;$join;wait60;seat 2 god;seat 2 notarget"
    seats="$seats;seat 2 setpos 15 -495 34 0 270 0;seat 2 vr_weapon_grip_mode 1;seat 2 impulse 9;wait30;seat 2 impulse 157;wait40"
    seats="$seats;$R clear;seat 2 $B strike bolt 30 1 15 -515 57 0 -1 0;wait32;$R check;$B check 1 1 1 1 0"
    seats="$seats;seat 2 setpos -30 -485 34 0 270 0;wait15;seat 2 +attack;wait45;seat 2 -attack;wait80;$B check;$R check;echo seats_done;quit"
    log=$(bash "$KIT/run.sh" "$AGENT" -Draw "${extra[@]}" -Script "$seats" -Timeout 180 -QuitOn seats_done \
        -Filter '^seat |^breach|^aftermath|^seats_done' 2>&1 | tr -d '\r')
    grep -aE '^seat 2|^breach:|^aftermath:|FAIL|TIMEOUT' <<<"$log"
    check $(grep -q '^seat 2 joins' <<<"$log" && grep -q '^aftermath: 2 mouths,' <<<"$log" &&
            grep -q '^seats_done' <<<"$log" && ! grep -qaE 'FAIL|[1-9][0-9]* failed|TIMEOUT' <<<"$log" && echo 1 || echo 0) \
        "$mode one pair of bursts"
    check $(grep -qE '^breach: .* ([2-9]|[1-9][0-9]+) continued, 0 refused' <<<"$log" && echo 1 || echo 0) "$mode second player's trigger"
done
# Sample both counters every frame across one rocket with rubble disabled.
edge="developer 1;vr_scenario breach_brick;wait140;vr_geomod_rubble 0;+offhandattack"
for ((frame=0; frame<32; frame++)); do
    edge="$edge;wait;vr_geomod_net hash;vr_decal_count"
    if [ "$frame" = 10 ]; then edge="$edge;-offhandattack"; fi
done
log=$(bash "$KIT/run.sh" "$AGENT" -Draw -ExtraArgs "-flatscreenmode" -Script "$edge;echo edge_done;quit" \
    -Timeout 180 -QuitOn edge_done -Filter '^geomodnet_hash:|breach rim|^edge_done' 2>&1 | tr -d '\r')
check $(awk '/^breach rim: [1-9]/ {if ($(NF-2)==-1) front=1; if ($(NF-2)==1) back=1; if ($NF==1 || $(NF-1)!=0) adjacent=1}
    /^geomodnet_hash:/ {cut=($4!="boxes=0")}
    /breach rim strips/ {if (cut != ($1>0)) lag=1; if (cut) seen=1}
    /^edge_done/ {done=1}
    END {print (done && seen && !lag && front && back && adjacent) ? 1 : 0}' <<<"$log") "front, back and adjacent planes on the first frame of the opening"

# Shallow stage one on the steel wall and a separate drill cut. Keep the
# transient effects off and leave only one slot per ordinary decal bucket.
edge="developer 1;sv_random_seed 4;vr_geomod 1;vr_geomod_protect 0;vr_geomod_impacts 1;vr_geomod_rubble 0"
edge="$edge;vr_geomod_aftermath 0;vr_decal_bucket_max 1;map vrdestruct;wait64;god;notarget;noclip;impulse 9;wait20"
edge="$edge;setpos 15 -515 24 0 270 0;wait20;$B strike pellet 5 16 15 -480 46 0 -1 0;wait65;vr_decal_count"
edge="$edge;setpos -55 -515 24 0 270 0;wait25;vr_decal_carve_test pit 0.9;wait10;vr_drill_test pit hole;wait55"
edge="$edge;vr_drill_test pit end;wait10;vr_decal_count verify_rims;echo drill_edge_done;quit"
log=$(bash "$KIT/run.sh" "$AGENT" -Draw -ExtraArgs "-flatscreenmode" -Script "$edge" \
    -Timeout 180 -QuitOn drill_edge_done -Filter 'breach rim|drill_edge_done' 2>&1 | tr -d '\r')
check $(awk '/^breach rim tiles:/ {if (++n==1) first=($4==6 && $7>0); else drill=($4>=14 && $7>0)}
    /^breach rim verification: matched full bake/ {matched=1}
    /^drill_edge_done/ {done=1}
    END {print done && matched && first && drill ? 1 : 0}' <<<"$log") "baked pellet perimeter and drill cut with aftermath off"
# The second cut beside the first replaces some older edges. Force eviction
# after that, and compare the GPU's reachable words with the CPU and full bake.
edge="developer 1;sv_random_seed 4;vr_geomod 1;vr_geomod_protect 0;vr_geomod_impacts 1;vr_geomod_rubble 0"
edge="$edge;vr_geomod_aftermath 0;vr_decal_max 512;vr_drill_bore_radius 24;map vrdestruct;wait100;god;notarget"
for pose in "673 262 24 0 180 0" "300 406 24 0 0 0" "300 330 24 0 0 0" "-68 -515 24 0 270 0" "0 -515 24 0 270 0"; do
    edge="$edge;setpos $pose;wait9;vr_decal_carve_test pit 0.9;wait4;vr_drill_test pit hole;wait55"
    edge="$edge;vr_drill_test pit end;wait15;vr_decal_count verify_rims"
    if [ "$pose" = "300 330 24 0 0 0" ]; then edge="$edge;vr_decal_max 60"; fi
done
log=$(bash "$KIT/run.sh" "$AGENT" -Draw -ExtraArgs "-flatscreenmode" -Script "$edge;echo rims_done;quit" \
    -Timeout 180 -QuitOn rims_done -Filter 'breach rim|rims_done' 2>&1 | tr -d '\r')
check $(awk '/^breach rim tiles:/ {if (++n==3) large=($4>60); if (n>3 && $4>0 && $4<=60) capped++}
    /^breach rim verification: matched full bake/ {matched++}
    /^rims_done/ {done=1}
    END {print (done && large && capped==2 && matched==5) ? 1 : 0}' <<<"$log") \
    "GPU rim tiles match a fresh bake after nearby cuts and eviction"
# Running saw at the end of the boards. The 18-unit cut overlaps the brick return at y=432.
# Probe both surfaces, then hold each tool at the very same spot on a steel wall.
tool="vr_test_give_wid 14;vr_test_give_flags 0;impulse 149;wait20;impulse 230;wait40"
seam="vr_brush_trace 673 424 51 611 424 51;vr_brush_trace 650 418 51 650 462 51"
steel="vr_brush_trace 15 -515 46 15 -640 46"
saw="developer 1;sv_random_seed 4;vr_scenario breach_wood;wait140;setpos 673 414 26 0 158 0;wait25;vr_debug_chainsaw 2"
saw="$saw;$tool;$seam;+attack;wait160;-attack;wait25;$seam;setpos 15 -559 24 0 270 0;wait45;$steel"
saw="$saw;+attack;wait160;-attack;wait30;$steel;vr_test_give_flags 1;impulse 149;wait20;impulse 230;wait40"
saw="$saw;+attack;wait250;-attack;wait30;$steel;echo saw_done;quit"
log=$(bash "$KIT/run.sh" "$AGENT" -Draw -ExtraArgs "-flatscreenmode" -Script "$saw" \
    -Timeout 180 -QuitOn saw_done -Filter '^brush trace:|^saw:|^drill:|^drill_why:.*no cuttable wood|^saw_done' 2>&1 | tr -d '\r')
check $(awk '/^brush trace:/ {n++; f[n]=$4}
    /^saw: .*queued/ {cuts++}
    END {print (cuts==1 && f[1]=="0.403," && f[3]=="1.000," && f[2]=="0.317," && f[4]==f[2]) ? 1 : 0}' <<<"$log") \
    "chainsaw opens wood and leaves the brick inside its cutting radius intact"
check $(awk '/^brush trace:/ {n++; f[n]=$4}
    /^drill_why:.*no cuttable wood/ && n==5 {blocked=1}
    /^drill: .*queued/ {cut=1}
    /^saw_done/ {done=1}
    END {print (done && blocked && cut && n==7 && f[5]=="0.552," && f[5]==f[6] && f[7]=="1.000,") ? 1 : 0}' <<<"$log") \
    "saw contacts steel without cutting it, drill still bores through"
# The hub groups several crowns into one brush model. A nick leaves the tree
# standing. Severing it only detaches one crown and removes its upper trunk.
pine="developer 1;vr_scenario breach_pine;wait155;vr_test_carve_world sphere 5 64 2 -772 -570 137;wait22;echo pine_nick"
pine="$pine;+offhandattack;wait15;-offhandattack;wait200;vr_geomod_net hash;echo pine_cut"
pine="$pine;save qvr_breach;wait20;load qvr_breach;wait70;vr_geomod_net hash;echo pine_done;quit"
log=$(bash "$KIT/run.sh" "$AGENT" -Draw -ExtraArgs "-flatscreenmode" -Script "$pine" \
    -Timeout 180 -QuitOn pine_done -Filter '^pine|^geomodnet_hash:' 2>&1 | tr -d '\r')
check $(awk '/^pine_nick/ {nick=1} /^pine_cut/ {exit}
    /^pine: crown falling .* [1-9][0-9]* faces/ {if (!nick) early=1; ++trees}
    /^pine: severed .* [1-9][0-9]* upper pieces removed/ {++trunks}
    END {print (!early && trees==1 && trunks==1) ? 1 : 0}' <<<"$log") "only the severed pine falls"
check $(awk '/^geomodnet_hash:/ {if (++n==1) first=$5; last=$5} /^pine_done/ {done=1}
    END {print (done && n==2 && first~/^hash=./ && first==last) ? 1 : 0}' <<<"$log") "felled pine survives reload"
verdict
exit $fail
