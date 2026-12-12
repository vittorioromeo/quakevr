"""questr29: the Quest launches' console files (scratch/qr29_<scene>.cfg). The release build has no waitN: a `wait`
is a frame. Every scene ends on "echo QR DONE"."""
import os
import re
import subprocess
import sys

S = os.path.dirname(os.path.abspath(__file__))
T = os.path.dirname(S)


def W(n):
    return "wait\n" * n


def write(name, body):
    open(os.path.join(S, "qr29_%s.cfg" % name), "w", newline="\n").write(body)
    print("wrote", name, body.count("\n"), "lines")


def conv(script):
    """A run.sh -Script line (a;b;waitN) as a cfg."""
    out = []
    for cmd in script.split(";"):
        cmd = cmd.strip()
        m = re.fullmatch(r"wait(\d+)", cmd)
        if m:
            out += ["wait"] * int(m.group(1))
        elif cmd:
            out.append(cmd)
    return "\n".join(out) + "\n"


HEAD = "vr_profile 1\nvr_profile_hitch 1.5\nvr_dynres\nvr_render_scale\n"
LOAD = W(150) + "god\nnotarget\nimpulse 9\n" + W(72) + "echo QR BASE\nvr_profile_report 1\n"

# 1) the xplat script (xplat_hash_check.py's own), ended my way
subprocess.run([sys.executable, os.path.join(T, "Misc/quakevr/xplat_hash_check.py"), "script", "--quest", "--out",
                os.path.join(S, "qr29_xplat.cfg")], check=True)
open(os.path.join(S, "qr29_xplat.cfg"), "a", newline="\n").write("echo QR DONE\n")
print("wrote xplat")


# 2) carve perf: each kind on the map loaded fresh (geomodquest3's gq3_run.sh), + the carve's own sum (p99, worst)
def perf(mp, kinds):
    s = "vr_geomod 1\n" + HEAD
    for kind in kinds:
        lab = "%s_%s" % (mp, kind)
        s += ("map %s\n" % mp + LOAD + "vr_geomodx_test find\n" + W(10) + "vr_geomod_perf reset\necho QR T %s\n" % lab
              + "vr_geomodx_test perf %s\nvr_geomodx_test perfcheck %s 100\nvr_geomod_perf sum %s\n" % (kind, lab, lab)
              + "vr_profile_report 2\n")
    return s + "echo QR DONE\n"


write("perf_vrstart", perf("vrstart", ["rocket", "grenade", "triple"]))
write("perf_e1m1", perf("e1m1", ["rocket", "grenade", "triple"]))


# the drill's sweep (carvefast's prof.sh: 40 spheres over wall 0, protect and materials off as its PC numbers), then
# a rocket into the wall the sweep left in slivers (item 3: the hole's delay there)
def sweep(mp):
    lab = "%s_sweep" % mp
    lab2 = "%s_sliverrocket" % mp
    return ("vr_geomod 1\nvr_geomod_protect 0\nvr_blastmat 0\n" + HEAD + "map %s\n" % mp + LOAD + "vr_geomodx_test find\n"
            + W(30) + "vr_geomod_perf reset\nvr_geomodx_test perf none\necho QR T %s\n" % lab
            + "vr_geomodx_test sweep 0 40 6\nvr_geomodx_test perfcheck %s 100\nvr_geomod_perf sum %s\n" % (lab, lab)
            + "vr_profile_report 2\n" + W(30) + "vr_geomod_perf reset\necho QR T %s\n" % lab2
            + "vr_geomodx_test perf rocket\nvr_geomodx_test perfcheck %s 100\nvr_geomod_perf sum %s\n" % (lab2, lab2)
            + "vr_geomod_net hash\nvr_geomod_protect 1\nvr_blastmat 1\necho QR DONE\n")


write("sweep_e1m1", sweep("e1m1"))
write("sweep_vrstart", sweep("vrstart"))

# 4) smoke: the drill in VR (drill_test.sh's vr case without the mock's hand: the controllers lie where they lie)
D = "vr_drill_test"
GIVE = "god;notarget;vr_weapon_grip_mode 1;wait20;vr_test_give_wid 14;vr_test_give_flags 1;impulse 149;wait15;impulse 230;wait20"
HOLD = "".join(";wait3;%s foe" % D for _ in range(60))
PRESS = "".join(";wait6;%s press" % D for _ in range(8))
FXHOLD = "".join(";wait18;%s press -6" % D for _ in range(8))
FX = ("vr_drill_fx_force 0;vr_geomod 0;+attack;wait20;%s approach;wait10;%s fxreset%s;%s fx;-attack;wait108;%s fxcool;"
      "vr_drill_fx_force -1;vr_geomod 1" % (D, D, FXHOLD, D, D))
drill = ("vr_geomod 1;vr_geomod_protect 0;vr_profile 1;map vrstart;wait200;%s;%s held;%s measure" % (GIVE, D, D)
         + ";vr_test_spawn 0;impulse 241;wait10;%s foe;+attack%s;-attack;wait5;%s grind" % (D, HOLD, D)
         + ";echo QR T drill_e1m1;map e1m1;wait200;%s;%s face;wait30;%s" % (GIVE, D, FX)
         + ";%s approach;wait10;vr_geomod_net hash;%s fxreset;+attack;wait45;%s sound spin%s;%s press -4;wait10;-attack"
         % (D, D, D, PRESS, D)
         + ";wait30;%s bore;%s sound bore;%s fx carved;vr_geomod_net hash;vr_profile_report 3;vr_geomod_protect 1" % (D, D, D))
write("smoke_drill", conv(drill) + "echo QR DONE\n")

# the drill again, the headset's way: the controllers lie on the desk, so the bit points at the floor (the first
# launch: the tip 8 units over e1m1's start floor). The player lowered 14 units (noclip): the running bit 6 units in
# the floor grinds and bores it; the fx, heat, sound and bore counters said (their checks are the mock's: the numbers).
drill2 = ("vr_geomod 1;vr_geomod_protect 0;vr_profile 1;map e1m1;wait200;%s;%s held;noclip;setpos 480 -352 74;wait20" % (GIVE, D)
          + ";%s approach;%s fxreset;+attack;wait45;%s sound spin;wait100;%s fx;%s sound bore;%s bore" % (D, D, D, D, D, D)
          + "".join(";wait6;%s press" % D for _ in range(6))
          + ";wait60;%s fx carved;%s bore;vr_geomod_net hash;-attack;wait108;%s fxcool;vr_profile_report 4;vr_geomod_protect 1"
          % (D, D, D))
write("smoke_drill2", conv(drill2) + "echo QR DONE\n")

# a melee fight (meleetell_test.sh's scene: a knight on the player, the audit's log on 12 s), the frames beside it
melee = ("vr_profile 1;vr_scenario meleeaudit_knight;wait200;echo QR T melee;vr_meleeaudit_log 1;wait864;"
         "vr_meleeaudit_log 0;vr_profile_report 10;wait5")
write("smoke_melee", conv(melee) + "echo QR DONE\n")

# a map's load, a carve, a save, another map, the load, a save of the loaded game and its load: the same carved world
save = ("vr_geomod 1;vr_profile 1;map e1m1;wait200;god;notarget;impulse 9;wait72;vr_geomodx_test perf rocket;"
        "vr_geomodx_test perfcheck save_rocket 100;echo QR T saved;vr_geomod_net hash;save qr29_smoke;wait30;"
        "map e1m2;wait200;echo QR T e1m2;vr_geomod_net hash;load qr29_smoke;wait200;echo QR T loaded;vr_geomod_net hash;"
        "save qr29_smoke2;wait30;load qr29_smoke2;wait200;echo QR T loaded2;vr_geomod_net hash;vr_profile_report 2")
write("smoke_save", conv(save) + "echo QR DONE\n")

# 5) carvetex's GPU cost: the same views on both APKs, the resolution fixed (no dynres), 3 s windows
REP = (W(216) + "vr_profile_report 3\n") * 3
texab = ("vr_geomod 1\nvr_dynres 0\nvr_profile 1\nvr_render_scale\nmap e1m1\n" + W(400) + "god\nnotarget\nimpulse 9\n" + W(100)
         + "echo QR AB e1m1_start\n" + REP
         + "vr_geomodx_test perf rocket\nvr_geomodx_test perfcheck ab_rocket 100\nvr_geomodx_test view 0\n" + W(150)
         + "echo QR AB e1m1_crater\n" + REP
         + "map vrstart\n" + W(400) + "god\nnotarget\n" + W(100) + "echo QR AB vrstart_start\n" + REP + "echo QR DONE\n")
write("texab", texab)

# the same question inside one launch (no reinstall between): vr_gles_define's probes, the shaders made again each
# time: as shipped / the look's sum with no branch / the look left out, twice round, on both maps
PROBES = [("base", '""'), ("math", "QVR_PROBE_LOOKMATH"), ("nolook", "QVR_PROBE_NOLOOK")]


def probe_view(mp):
    s = ""
    for _ in range(2):
        for nm, d in PROBES:
            s += "vr_gles_define %s\n" % d + W(150) + "echo QR AB %s_%s\n" % (mp, nm) + (W(216) + "vr_profile_report 3\n") * 2
    return s


probe = ("vr_geomod 1\nvr_dynres 0\nvr_profile 1\nmap e1m1\n" + W(400) + "god\nnotarget\n" + W(100) + probe_view("e1m1")
         + "map vrstart\n" + W(400) + "god\nnotarget\n" + W(100) + probe_view("vrstart") + 'vr_gles_define ""\necho QR DONE\n')
write("probe", probe)
