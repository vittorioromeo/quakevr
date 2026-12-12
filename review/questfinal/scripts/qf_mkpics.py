"""questfinal: the picture launch (scratch/qf_pics.cfg; the same for the PC in quakevr/qf_pics.cfg by qf_pcpics.sh) and
the soak (scratch/qf_soak.cfg). A shot is "echo QF SHOT <name>" then an eyeshot of both eyes.
Usage: qf_mkpics.py ["<web: x y z yaw>"]"""
import importlib.util
import os
import sys

S = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location("mk", os.path.join(S, "qf_mkcfg.py"))
mk = importlib.util.module_from_spec(spec)
spec.loader.exec_module(mk)
web = sys.argv[1] if len(sys.argv) > 1 else ""
UP = sys.argv[2] if len(sys.argv) > 2 else "180 -85"


def shot(name, kind=1, after=20):
    return "echo QF SHOT %s;vr_eyeshot %d;wait%d" % (name, kind, after)


HEAD = "vr_gadget_fps 0;con_notifytime 0;vr_portals_debug_hide_own 1;sv_random_seed 7;vr_particle_seed 7;host_timescale 1"
parts = [HEAD]
parts.append("map vrstart;wait400;menu_main;wait90;" + shot("panel", 3, 40) + ";menu_main;togglemenu;wait20")
parts.append("vr_scenario highlight_destruction;wait400;noclip;setpos 112 592 20 0 0 0;wait90;" + shot("drill") +
             ";setpos 60 -480 16 0 270 0;wait90;" + shot("hole_before") +
             ";vr_geomodx_test blastview %s;vr_geomodx_test settle;wait216;" % UP + shot("hole_after") +
             ";r_lightmap 1;wait20;" + shot("hole_lightmap") + ";r_lightmap 0")
blasts = "".join(";setpos %d -480 %d 0 270 0;wait20;vr_geomodx_test blastview %s;vr_geomodx_test settle;wait40" % (p + (UP,))
                 for p in ((-40, 6), (0, 20), (30, 4), (90, 16), (110, 4)))
parts.append(blasts[1:] + ";wait216;setpos 40 -420 20 0 270 0;wait60;" + shot("container") +
             ";setpos 190 -580 16 0 0 0;wait20;vr_geomodx_test blastview %s;vr_geomodx_test settle;wait216;" % UP + shot("bunker"))
parts.append("map e1m1;wait400;god;notarget;wait60;" + shot("tweak_before") +
             ";vr_textweaks_file scratch_qf_tweaks.txt;vr_textweak TECH08_1 brightness 1.8 saturation 0;"
             "vr_textweak TECH08_2 brightness 1.8 saturation 0;vr_textweak TECH01_1 brightness 2 saturation 2;"
             "vr_textweak TECH14_1 brightness 1.8 saturation 0;vr_textweak TECH14_2 brightness 1.8 saturation 0;"
             "vr_textweak METAL5_2 brightness 1.8 saturation 2;vr_textweak METAL5_4 brightness 1.8 saturation 2;wait120;" +
             shot("tweak_after") + ";vr_textweaks_file data/texture_tweaks.txt;vr_textweaks_reload;wait60")
parts.append("map vrtutorial;wait500;god;noclip;setpos 2240 704 24 0 0 0;wait90;" + shot("fence") +
             ";setpos 2330 720 24 0 300 0;wait90;" + shot("mantlepanel"))
parts.append("map e2m3;wait400;god;notarget;vr_moss_goto 0;wait150;" + shot("moss_before") +
             ";vr_moss_burn_here 0.6;wait40;" + shot("moss_burning") + ";wait220;" + shot("moss_after"))
if web:
    parts.append("map e1m2;wait400;god;notarget;noclip;setpos %s;wait120;" % web + shot("web_before") +
                 ";vr_geomodx_test blastview %s;wait30;" % UP + shot("web_30", 1, 12) + ";" + shot("web_42", 1, 12) + ";" +
                 shot("web_54", 1, 12) + ";wait200;" + shot("web_after"))
parts.append("vr_grass 1;map e1m3;wait400;god;notarget;noclip;r_fullbright 1;setpos 492 -1247 -127 0 -90 0;wait120;" + shot("grass_before") +
             ";vr_grass_burn_here 1.5;r_fullbright 1;wait40;" + shot("grass_burning") + ";wait220;" + shot("grass_after"))
mk.write("pics", ";".join(parts))

# the soak: 15 minutes and more of maps, blasts, fights and fires, the memory's log a row a minute
MAPS = [
    "map vrstart;wait900;vr_grass_burn_here 2;wait300",
    "vr_scenario highlight_destruction;wait400;noclip;" + ";".join(
        "setpos %s;wait24;vr_geomodx_test blastview 180 -85;wait200" % p for p in mk.SPOTS),
    "vr_scenario qf_crowd;wait2200",
    "map e1m1;wait300;god;+forward;wait200;-forward;vr_geomodx_test find;vr_geomodx_test perf rocket;wait900",
    "vr_grass 1;map e1m3;wait300;god;notarget;setpos 492 -1247 -127 35 -90 0;wait120;vr_grass_burn_here 2;wait700",
    "map vrtutorial;wait900",
    "map e2m3;wait300;god;vr_moss_goto 0;wait120;vr_moss_burn_here 1;wait500",
    "vr_scenario highlight_melee;wait1800",
]
soak = "vr_memstats_log 30;vr_profile 1;vr_profile_hitch 1.5;vr_dynres_log 0"
for lap in range(5):
    for i, m in enumerate(MAPS):
        soak += ";echo QF T lap%d_%d;%s;vr_memstats" % (lap, i, m)
mk.write("soak", soak)
