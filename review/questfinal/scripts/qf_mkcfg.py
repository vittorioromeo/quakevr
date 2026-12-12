"""questfinal: the Quest launches' console files (scratch/qf_<name>.cfg; a `wait` is a frame in a release build), each
ending on "echo QF DONE". perf: every timed scene in one launch, his settings as they are (dynres as shipped); each
window is "echo QF T <scene>" ... "vr_profile_report <s>"."""
import os
import re
import sys

S = os.path.dirname(os.path.abspath(__file__))


def write(name, script):
    out = []
    for cmd in script.split(";"):
        cmd = cmd.strip()
        m = re.fullmatch(r"wait(\d+)", cmd)
        if m:
            out += ["wait"] * int(m.group(1))
        elif cmd:
            out.append(cmd)
    out.append("echo QF DONE")
    open(os.path.join(S, "qf_%s.cfg" % name), "w", newline="\n").write("\n".join(out) + "\n")
    print("wrote", name, len(out), "lines")


def win(label, frames=216, secs=3):
    return "echo QF T %s;wait%d;vr_profile_report %d" % (label, frames, secs)


def blast(n, pos):
    return "setpos %s;wait24;echo QF T blast%d;vr_geomodx_test blastview;wait216;vr_profile_report 3" % (pos, n)


HEAD = ("echo QF CVARS;vr_dynres;vr_dynres_min;vr_dynres_min_fight;vr_dynres_min_hub;vr_dynres_target;vr_render_scale;"
        "vr_profile 1;vr_profile_hitch 1.5;vr_dynres_log 2;sv_random_seed 7")
VRSTART = "map vrstart;wait600;god;notarget;vr_dynres_rules;wait30;" + ";".join(win("vrstart") for _ in range(3))
E1M1 = ("map e1m1;wait500;god;notarget;wait30;" + win("e1m1") + ";" + win("e1m1") +
        ";echo QF T e1m1walk;+forward;wait180;-forward;vr_profile_report 2.5")
CROWD = "vr_scenario qf_crowd;wait500;" + ";".join(win("crowd") for _ in range(4))
SPOTS = ["560 560 38 0 270 0", "-270 170 38 0 180 0", "190 -580 38 0 0 0", "16 -480 28 0 270 0", "0 -20 38 18 270 0",
         "150 380 48 60 270 0"]
DESTRUCT = ("vr_scenario highlight_destruction;wait500;noclip;" + win("yard") + ";" +
            ";".join(blast(i + 1, p) for i, p in enumerate(SPOTS)) + ";setpos 150 380 48 10 270 0;wait120;" + win("yardafter"))
STEP = "+forward;wait50;-forward;wait4;+back;wait50;-back;wait4"
GRASS = ("map e1m3;wait400;god;notarget;setpos 492 -1247 -127 35 -90 0;wait120;" + win("grass") + ";echo QF T grasswalk;" +
         ";".join([STEP] * 2) + ";vr_profile_report 3;setpos 492 -1247 -127 35 -90 0;wait60;" +
         "echo QF T grassburn;vr_grass_burn_here 1.5;wait36;vr_grass_burn_here 2;wait36;vr_grass_burn_here 3;wait144;vr_profile_report 3")
MOSS = ("map e2m3;wait400;god;notarget;vr_moss;vr_moss_goto 0;wait120;" + win("moss") +
        ";echo QF T mossburn;vr_moss_burn_here 0.5;wait36;vr_moss_burn_here 1;wait36;vr_moss_burn_here 2;wait144;vr_profile_report 3")
write("msg", "map vrstart;wait400;echo QF T msg;wait60")
write("perf", ";".join([HEAD, VRSTART, E1M1, CROWD, DESTRUCT, GRASS, MOSS]))

open(os.path.join(S, "qf_crowd.txt"), "w", newline="\n").write(
    "# questfinal: a melee crowd round you (a test's own scene; places only)\n"
    "title questfinal: ten melee foes round you\nmap vrtesthall\ngod\n"
    'spawn "Armed Grunt: Sword" 200 -120 0 180\nspawn "Armed Grunt: Axe" 200 120 0 180\n'
    'spawn "Armed Grunt: Sword" 260 -40 0 180\nspawn "Armed Grunt: Chainsaw" 260 40 0 180\n'
    'spawn "Armed Grunt: Hunter Ogre\'s Hammer" 320 -140 0 180\nspawn "Armed Grunt: Axe" 320 140 0 180\n'
    "spawn monster_knight 220 0 0 180\nspawn monster_knight 340 -60 0 180\nspawn monster_knight 340 60 0 180\n"
    "spawn monster_hell_knight 400 0 0 180\n")
