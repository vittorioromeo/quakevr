"""questfinal: what the perf launch could not show (scratch/qf_burn.cfg): grass is off by default on the Quest (vr_grass
0), so here vr_grass 1: standing in it, walking through it, burning it; and the yard's walls of brick, stone, concrete,
steel, wood and rock blasted (the idle aim on the Quest is 85 down and backwards: 180 -85 turns it along the view)."""
import importlib.util
import os
S = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location("mk", os.path.join(S, "qf_mkcfg.py"))
mk = importlib.util.module_from_spec(spec)
spec.loader.exec_module(mk)
YAWS = (-90, 180, 90)
lap = ";".join("setpos 492 -1247 -127 0 %d 0;wait12;vr_grass_burn_here 2;wait24" % y for y in YAWS) + ";wait108;vr_profile_report 3"
AT = "setpos 492 -1247 -127 0 -90 0"
WALLS = ["560 560 16 0 270 0", "-270 170 16 0 180 0", "190 -580 16 0 0 0", "16 -480 10 0 270 0", "0 -20 16 0 270 0", "-668 -330 10 0 270 0"]
YARD = ("vr_scenario highlight_destruction;wait500;noclip;" + ";".join(
    "setpos %s;wait24;echo QF T wall%d;vr_geomodx_test blastview 180 -85;wait216;vr_profile_report 3" % (p, i) for i, p in enumerate(WALLS)) +
    ";setpos 40 -400 16 0 270 0;wait120;" + mk.win("wallsafter"))
mk.write("burn", ";".join([
    mk.HEAD, "vr_grass 1;map e1m3;wait500;god;notarget;%s;wait120;vr_grass_info" % AT, mk.win("ongrass"),
    "echo QF T grasswalked;%s;%s;vr_profile_report 3;noclip;%s;wait60" % (mk.STEP, mk.STEP, AT),
    "echo QF T grassfire;" + lap, mk.win("grassburnt"), "vr_grass_burn_clear;wait60;echo QF T grassfire;" + lap + ";vr_grass_info;vr_grass 0", YARD]))
