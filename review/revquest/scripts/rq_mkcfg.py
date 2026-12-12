"""revquest: the Quest launches' console files (scratch/rq_<scene>.cfg; a `wait` is a frame) and the same as run.sh
-Script lines for the PC (scratch/rq_<scene>.pc.txt). A = next (vr_tmp_p10 0), B = the patch (1)."""
import os
import re
import subprocess
import sys

S = os.path.dirname(os.path.abspath(__file__))
T = os.path.dirname(S)


def write(name, script):
    out = []
    for cmd in script.split(";"):
        cmd = cmd.strip()
        m = re.fullmatch(r"wait(\d+)", cmd)
        if m:
            out += ["wait"] * int(m.group(1))
        elif cmd:
            out.append(cmd)
    out.append("echo QR DONE")
    open(os.path.join(S, "rq_%s.cfg" % name), "w", newline="\n").write("\n".join(out) + "\n")
    open(os.path.join(S, "rq_%s.pc.txt" % name), "w", newline="\n").write(script + ";echo QR DONE;toggleconsole;quit")
    print("wrote", name, len(out), "lines")


CARVE = ("map e1m1;wait400;god;notarget;vr_geomodx_test find;wait10;vr_geomodx_test capfill 60;wait900;"
         "vr_geomodx_test capstat 60;vr_geomodx_test view 0;wait60")
VIEWS = {
    "e1m1": "map e1m1;wait400;god;notarget",
    "vrstart": "map vrstart;wait400;god;notarget",
    "carved": CARVE,
}
HEAD = "vr_geomod 1;vr_geomod_protect 0;vr_blastmat 0;vr_dynres 0;vr_render_scale"


def window(label, b):
    return ("vr_tmp_p10 %d;wait36;tmp_p10 skip;echo QR AB %s_%s;wait216;tmp_p10 %s_%s;vr_profile_report 3"
            % (b, label, "AB"[b], label, "AB"[b]))


for name, view in VIEWS.items():
    write("perf_" + name, ";".join([HEAD, "vr_profile 1", view, "wait200"] + [window(name, b) for b in (0, 1, 1, 0, 0, 1, 1, 0)]))

# the pictures: the game's clock all but stopped, the head held, A B A B: A against A is the picture's own noise
FREEZE = "host_timescale 0.0001;vr_tmp_hold 1;wait40"


def shots(label):
    s = FREEZE
    for k in range(2):
        for b in (0, 1):
            s += ";vr_tmp_p10 %d;wait20;echo QR SHOT %s_%s%d;vr_eyeshot 1;wait30;tmp_p10 %s_%s%d" % (b, label, "AB"[b], k, label, "AB"[b], k)
    return s + ";host_timescale 0;vr_tmp_hold 0;wait10"


PIC = HEAD + ";vr_portals_debug_hide_own 1;vr_gadget_light 0;vr_gadget_crt 0;vr_gadget_fps 0;con_notifytime 0;vr_taa 0;r_particles 0;sv_random_seed 7;vr_particle_seed 7"
DOOR = "host_timescale 0.1;setpos 150 576 40 0 0 0;wait%d" % (int(sys.argv[1]) if len(sys.argv) > 1 else 60)
write("pix_e1m1", ";".join([PIC, VIEWS["e1m1"], "wait900", shots("e1m1"), DOOR, shots("door")]))
write("pix_vrstart", ";".join([PIC, VIEWS["vrstart"], "wait900", shots("vrstart")]))
write("pix_carved", ";".join([PIC, VIEWS["carved"], shots("carved"), "vr_geomodx_test view 3", "wait60", shots("carved3")]))
write("pix_portal", ";".join([PIC, "vr_teleporter_surface_opacity 0;map vrteleporters;wait400;god;notarget;setpos -1280 600 24 0 0 0;wait900", shots("portal"),
                              "setpos -1280 600 24 0 180 0;wait60", shots("portal180"), "vr_teleporter_surface_opacity 0.5"]))
subprocess.run([sys.executable, os.path.join(T, "Misc/quakevr/xplat_hash_check.py"), "script", "--quest", "--out",
                os.path.join(S, "rq_xplat.cfg")], check=True)
open(os.path.join(S, "rq_xplat.cfg"), "a", newline="\n").write("echo QR DONE\n")
