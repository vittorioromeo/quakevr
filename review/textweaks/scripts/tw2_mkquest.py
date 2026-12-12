"""textweaks: the headset scripts (scratch/twq_*.sh) from mixworkers' (review/mixworkers/scripts), under this task's own
names, folders and lock; the console files; the looks' files (some: every 8th texture of both maps; all: each one)."""
import os
import struct

T = "C:/OHWorkspace/qvr-agents/fs6base"
S = T + "/scratch/"
SRC = T + "/review/mixworkers/scripts/"
for f in ("apk", "backup", "dev", "final", "restore", "run", "session", "setup"):
    s = open(SRC + "msq_%s.sh" % f, encoding="utf-8").read().replace("\r\n", "\n")
    for a, b in (("qvr-agents/docroll", "qvr-agents/fs6base"), ("mixstall_parked3", "textweaks_parked"), ("data_backup3", "data_backup"),
                 ("backup3", "backup"), ("F:/QVR-Work/mixstall", "F:/QVR-Work/textweaks"), ("mixworkers", "textweaks"),
                 ("mixstall", "textweaks"), ("msq", "twq")):
        s = s.replace(a, b)
    open(S + "twq_%s.sh" % f, "w", newline="\n").write(s)


def names(path):
    b = open(path, "rb").read()
    o, n = struct.unpack_from("<ii", b, 4 + 8 * 2)
    t = b[o : o + n]
    c = struct.unpack_from("<i", t)[0]
    out = []
    for x in struct.unpack_from("<%di" % c, t, 4):
        if x >= 0:
            nm = t[x : x + 16].split(b"\0")[0].decode("latin-1")
            out.append(nm[2:] if nm[:1] in "+-" and len(nm) > 2 else nm)
    return out


every = sorted({n.lower() for p in ("relit/id1/maps/e1m1.bsp", "maps/vrstart.bsp") for n in names(T + "/quakevr/" + p) if n})
LOOK = " brightness 0.90 contrast 1.10 saturation 1.10 relief 1.50\n"
os.makedirs(S + "twq_files", exist_ok=True)
for name, take in (("twq_none", []), ("twq_some", every[::8]), ("twq_all", every)):
    open(S + "twq_files/%s.txt" % name, "w", newline="\n").write("// textweaks: the Quest's cost test\n" + "".join(n + LOOK for n in take))
    print(name, len(take), "textures")


def W(n):
    return "wait\n" * n


def view(m, k):
    s = "echo QR L %s_%d\nmap %s\n" % (m, k, m) + W(150) + "god\nnotarget\n" + W(220)
    s += "echo QR AB %s_%d\n" % (m, k)
    for _ in range(3):  # (3 s windows: 72 and about 45 fps)
        s += W(230 if m == "e1m1" else 150) + "vr_profile_report 3\n"
    return s


for v, f in (("B", None), ("N0", "twq_none"), ("NS", "twq_some"), ("NA", "twq_all")):
    s = "sv_autosave 0\nvr_dynres 0\nvr_render_scale 1\nvr_profile 1\nvr_dynres\nvr_render_scale\n"
    if f:
        s += "vr_textweaks_file %s.txt\nvr_textweaks_reload\n" % f
    for k in (1, 2):
        s += view("e1m1", k) + view("vrstart", k)
    open(S + "twq_%s.cfg" % v, "w", newline="\n").write(s + "echo QR DONE\n")
    print("twq_%s.cfg" % v, s.count("\n"), "lines")
