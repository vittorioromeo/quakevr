#!/bin/bash
# decap_test.sh <agent> [case ...] -- decapitation's mock tests (archive/ROUND21.md, "Decapitation"; QC vr_decap.qc vr_decap_test).
# Cases: live (a sword's slash kills a grunt), axe (an axe's slash), refuse (a stab, a pommel strike, a slow slash: none
# behead), corpse (a slash at a ragdoll's head), saw (the chainsaw's bar), zombie (a slash at a zombie at full health),
# thrown (an axe thrown edge first at a grunt's head), gib (a headless corpse gibbed: no head thrown), save (beheaded,
# saved, loaded: headless again, then gibbed), mummy (Rogue's, a zombie to both rules: a slash at full health takes its
# head and ends it; Zombies off: its head stays on), monsters (a slash on each rigged monster), sweep (the melee's head zone swept on
# each monster, vr_decap_test 19, at each Head Zone Size:Neck in ZONES); head pops (shots at the head:
# "Head pops"): pop (vr_decap_test 12-18), popoff (each weapon's option off: 12-15 not popped), popzombie (a zombie's
# head shot at its 60: popped, dead for good; Zombies off: not). MON (0): the monster (Dawn of the Machine's, its data
# there: 34 the rocket ogre).
# Ends on decap_verdict.py's "decaptest: N passed, M failed" (what each case is to do is there).
AGENT=${1:?worktree name}; shift
KIT=${KIT:-C:/OHWorkspace/qvr-kit}
# (The body: tb_main plays its runs as batches, testbatch.sh; TB_SLOW=1: each alone by run.sh, as before.)
tb_body() {
CASES=${*:-live axe refuse corpse saw zombie mummy thrown gib save monsters pop popoff popzombie}
MON=${MON:-0}
PRE="wait30;god;notarget;developer 1;vr_debug_ragdoll 1;vr_test_spawn_dist 80"
SPAWN() { echo "vr_test_spawn ${1:-$MON};impulse 241;wait20"; }
FILTER="${FILTER:-^decap|beheaded|rror|^ragdoll [0-9]|cut off|gibbed|axestick: |^loaded}"
run() { tb_run_sh -Script "$1;wait5;toggleconsole;quit" -Filter "$FILTER" -Timeout 240 2>&1 | grep -v "^$\|^exit=0"; }
for c in $CASES; do
    echo "== $c"
    case $c in
    live) run "map e1m1;$PRE;$(SPAWN);vr_decap_test 1;wait90;vr_ragdoll_list 1" ;;
    axe) run "map e1m1;$PRE;$(SPAWN);vr_decap_test 9" ;;
    refuse) run "map e1m1;$PRE;$(SPAWN);vr_decap_test 2;wait5;$(SPAWN);vr_decap_test 3;wait5;$(SPAWN);vr_decap_test 4" ;;
    corpse) # The corpse test checks what the player is holding. Grip the sword for the slash.
        run "map e1m1;$PRE;vr_test_spawn $MON;vr_test_spawn_dead 1;impulse 241;wait3;vr_test_spawn_dead 0;wait200;+grabmain;vr_mock_button main grip 1;wait3;impulse 163;wait5;vr_decap_test 5;wait30;-grabmain;vr_mock_button main grip 0;vr_ragdoll_list 1" ;;
    saw) run "map e1m1;$PRE;$(SPAWN);vr_decap_test 6;wait5;$(SPAWN);vr_test_spawn_dead 1;impulse 241;wait3;vr_test_spawn_dead 0;wait200;vr_decap_test 10" ;;
    zombie) run "map vrfiringrange;$PRE;$(SPAWN 2);vr_decap_test 7;wait120;vr_ragdoll_list 1;wait200;vr_decap_test 8" ;;
    mummy) run "map vrfiringrange;$PRE;$(SPAWN 14);vr_decap_test 7;wait120;vr_decap_zombies 0;$(SPAWN 14);vr_decap_test 1;wait20;vr_decap_zombies 1" ;;
    thrown) run "map e1m1;$PRE;$(SPAWN);vr_decap_test 11;wait2;vr_debug_axestick 1;vr_test_axe_up 15;vr_test_axe_at 1;vr_test_axe_dist 70;vr_test_axe_speed 9;vr_test_axe 0;impulse 209;wait120;vr_ragdoll_list 1" ;;
    gib) run "map e1m1;$PRE;$(SPAWN);vr_decap_test 1;wait200;vr_decap_test 8;wait5;vr_ragdoll_list" ;;
    save) run "map e1m1;$PRE;$(SPAWN);vr_decap_test 1;wait200;save decaptest;wait5;load decaptest;wait60;echo loaded;vr_ragdoll_list 1;vr_decap_test 8" ;;
    pop|popoff) # A single target per shot, clear of earlier bodies, dropped guns and flying heads.
        # The shot at the centre of the grunt's face hits its original mesh through a seam in the grown one.
        tests="12 13 14 15"
        if [ "$c" = pop ]; then
            tests="$tests 16 17 18"
            settings="vr_decap_pop_always_range 4"
        else
            settings="vr_decap_shotgun 0;vr_decap_super_shotgun 0;vr_decap_lightning 0"
        fi
        for n in $tests; do
            run "map vrfiringrange;$PRE;$settings;$(SPAWN);vr_decap_test $n;wait5;vr_decap_shotgun 1;vr_decap_super_shotgun 1;vr_decap_lightning 1"
        done ;;
    popzombie)
        for n in 17 15; do run "map vrfiringrange;$PRE;$(SPAWN 2);vr_decap_test $n;wait5"; done
        run "map vrfiringrange;$PRE;vr_decap_zombies 0;$(SPAWN 2);vr_decap_test 17;wait5;vr_decap_zombies 1" ;;
    chest) # his note 2026-11-10: an axe's chop into the upper chest kills without beheading (29), its slash through the
        # neck beheads (61); on a grunt, then on the motion recorder's dummy (judged as a grunt: its "would (not) behead")
        # (The zone's settings given: the kit's baseline config may still hold the old 1.15 and 3. ZONE_OLD=1: the old zone.)
        Z="vr_decap_head_size 1;vr_decap_neck 0"
        [ "${ZONE_OLD:-0}" = 1 ] && Z="vr_decap_head_size 1.15;vr_decap_neck 3"
        run "map e1m1;$PRE;$Z;$(SPAWN 0);vr_decap_test 61;wait30;$(SPAWN 0);vr_decap_test 29"
        FILTER="^decaptest: (29|61) [a-z]|Dummy: .*melee|rror" run "map vrmelee-recording;$PRE;$Z;vr_decap_test 29;wait90;vr_decap_test 61" ;;
    sweep) # the melee's head zone swept (vr_decap_test 19 level, 28 chops) on each monster at each Head Zone Size:Neck in ZONES
        for m in ${MONS:-0 5 1 8 6 7}; do
            sw=""; for z in ${ZONES:-1:0 1.25:0 1:8 1.25:8}; do sw="$sw;vr_decap_head_size ${z%%:*};vr_decap_neck ${z##*:};vr_decap_test 19;wait2;vr_decap_test 28;wait2"; done
            FILTER="^decapsweep|rror" run "map vrfiringrange;$PRE;$(SPAWN $m)$sw;vr_decap_head_size 1;vr_decap_neck 0"
        done ;;
    monsters) for m in ${MONS:-0 5 1 8 6 7 4 9 3 12 14 10 13}; do run "map vrfiringrange;$PRE;$(SPAWN $m);vr_decap_test 1;wait60;vr_ragdoll_list 1"; done ;;
    esac
done
}
source "$(dirname "$0")/../testbatch/testbatch.sh"
OUT="C:/OHWorkspace/qvr-agents/$AGENT/scratch/decap_test.txt"
tb_main "$AGENT" tb_body "$@" | tee "$OUT"
python "$(dirname "$0")/decap_verdict.py" "$OUT"
