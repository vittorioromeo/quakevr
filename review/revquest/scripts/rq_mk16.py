"""revquest: pix_f<scene>.cfg from rq_mkcfg's scenes: the wrist gadget and its log out of the picture, 16 shots a view in a
non-periodic order (Thue-Morse: 8 of next, 8 of the patch), so something animated cannot line up with the arms."""
import re
S = "C:/OHWorkspace/qvr-agents/round25/scratch/"
ORDER = "ABBABAABBAABABBA"
SMALL = ["vr_gadget_scale 0.001", "vr_gear_lights 0", "vr_gear_lights_dim 0", "vr_notify_wrist 0", "scr_centertime 0"]
for sc in ("e1m1", "vrstart", "carved", "portal"):
    lines = open(S + "rq_pix_%s.cfg" % sc, newline="").read().split("\n")
    out, i = [], 0
    while i < len(lines):
        if lines[i].startswith("vr_tmp_p10"):
            lab = None
            while i < len(lines) and not lines[i].startswith("host_timescale 0") or lines[i].startswith("host_timescale 0.0"):
                m = re.match(r"echo QR SHOT (\S+)_A0", lines[i])
                lab = m.group(1) if m else lab
                i += 1
            n = {"A": 0, "B": 0}
            for a in ORDER:
                out += ["vr_tmp_p10 %d" % (a == "B")] + ["wait"] * 20 + ["echo QR SHOT %s_%s%d" % (lab, a, n[a]), "vr_eyeshot 1"] + ["wait"] * 30
                n[a] += 1
            continue
        if lines[i].startswith(("map ",)) and SMALL[0] not in out:
            out += SMALL
        out.append(lines[i])
        i += 1
    open(S + "rq_pix_f%s.cfg" % sc, "w", newline="").write("\n".join(out))
    print(sc, len(out), "lines", sum(l.startswith("vr_eyeshot 1") for l in out), "shots", "QR DONE" in "\n".join(out))
