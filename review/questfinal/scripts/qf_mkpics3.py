"""questfinal: the two pictures the first launch missed on the Quest (scratch/qf_pics3.cfg): a cobweb of the Quest's own
(Low) burnt, and burnt grass in front of the view."""
import importlib.util
import os
import sys
S = os.path.dirname(os.path.abspath(__file__))
sys.argv = ["qf_mkpics.py", "1630 1526 468 0 90 0"]
spec = importlib.util.spec_from_file_location("pk", os.path.join(S, "qf_mkpics.py"))
pk = importlib.util.module_from_spec(spec)
spec.loader.exec_module(pk)
shot, mk, UP = pk.shot, pk.mk, "180 -85"
burn = ";".join("setpos 492 %d -127 0 %d 0;wait12;vr_grass_burn_here 2;wait12" % (y, yaw) for y in (-1247, -1300, -1340) for yaw in (90, 0, 180, -90))
mk.write("pics3", ";".join([
    pk.HEAD, "map e1m2;wait400;god;notarget;vr_amb_webs_goto;wait150;" + shot("web_before") +
    ";vr_geomodx_test blastview %s;wait20;" % UP + shot("web_30", 1, 12) + ";" + shot("web_42", 1, 12) + ";" + shot("web_54", 1, 12) +
    ";wait200;" + shot("web_after"),
    "vr_grass 1;map e1m3;wait400;god;notarget;noclip;setpos 492 -1247 -127 0 -90 0;wait120;" + shot("grass_before") +
    ";" + burn + ";setpos 492 -1247 -127 0 -90 0;wait24;" + shot("grass_burning") + ";wait220;" + shot("grass_after") + ";vr_grass_info;vr_grass 0"]))
