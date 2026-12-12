"""questfinal: a cobweb of the Quest's own (Low) burnt: the idle hand points nearly straight down, so its yaw is not known;
a rocket each way round, photographed twice after each (scratch/qf_pics4.cfg)."""
import importlib.util
import os
import sys
S = os.path.dirname(os.path.abspath(__file__))
sys.argv = ["qf_mkpics.py", "1630 1526 468 0 90 0"]
spec = importlib.util.spec_from_file_location("pk", os.path.join(S, "qf_mkpics.py"))
pk = importlib.util.module_from_spec(spec)
spec.loader.exec_module(pk)
shot, mk = pk.shot, pk.mk
fire = ";".join("vr_geomodx_test blastview %d -95;wait16;%s;%s;wait60" % (y, shot("web_%da" % y, 1, 12), shot("web_%db" % y, 1, 12))
                for y in (0, 90, 180, 270))
mk.write("pics4", ";".join([pk.HEAD, "map e1m2;wait400;god;notarget;vr_amb_webs_goto;wait150;" + shot("web_before") + ";" + fire +
                            ";wait200;" + shot("web_after")]))
