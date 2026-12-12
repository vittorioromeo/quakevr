"""textweaks: session D's files: twq_new (a look never loaded on the headset), twq_col (all 95, colours only); console files:
LN (vrstart's load with twq_new, then again with another never seen), E0/EA/EC (e1m1 alone, six 3 s windows)."""
S = "C:/OHWorkspace/qvr-agents/fs6base/scratch/"
every = [ln.split()[0] for ln in open(S + "twq_files/twq_all.txt") if not ln.startswith("//")]
for f, look in (("twq_new", " brightness 0.80 contrast 1.20 saturation 0.40 relief 1.20\n"),
                ("twq_new2", " brightness 0.85 contrast 1.05 saturation 1.60 relief 1.00\n"),
                ("twq_col", " brightness 0.90 contrast 1.10 saturation 1.10\n")):
    open(S + "twq_files/%s.txt" % f, "w", newline="\n").write("// textweaks: the Quest's cost test\n" + "".join(n + look for n in every))
HEAD = "sv_autosave 0\nvr_dynres 0\nvr_render_scale 1\nvr_profile 1\n"
W = lambda n: "wait\n" * n
use = lambda f: "vr_textweaks_file %s.txt\nvr_textweaks_reload\n" % f
s = HEAD
for k, f in ((1, "twq_new"), (2, "twq_new2")):
    s += use(f) + "echo QR L vrstart_%d\nmap vrstart\n" % k + W(250) + "echo QR L e1m1_%d\nmap e1m1\n" % k + W(200)
open(S + "twq_LN.cfg", "w", newline="\n").write(s + "echo QR DONE\n")
for v, f in (("E0", "twq_none"), ("EA", "twq_all"), ("EC", "twq_col")):
    s = HEAD + use(f) + "echo QR L e1m1_1\nmap e1m1\n" + W(150) + "god\nnotarget\n" + W(300) + "echo QR AB e1m1_1\n"
    s += (W(230) + "vr_profile_report 3\n") * 6
    open(S + "twq_%s.cfg" % v, "w", newline="\n").write(s + "echo QR DONE\n")
p = S + "twq_files.sh"
t = open(p, encoding="utf-8").read().replace("for n in twq_none twq_some twq_all; do", "for n in twq_none twq_some twq_all twq_new twq_new2 twq_col; do")
open(p, "w", encoding="utf-8", newline="\n").write(t)
p = S + "twq_table.py"
t = open(p, encoding="utf-8").read()
t = t.replace('VARS = ["X", "N0", "NS", "NA"]', 'VARS = ["E0", "EA", "EC", "LN"] if "/D_" in sys.argv[1].replace("\\\\", "/") else ["X", "N0", "NS", "NA"]')
t = t.replace('"NA": "branch, all 95"}', '"NA": "branch, all 95", "E0": "none", "EA": "all 95", "EC": "all 95, colours", "LN": "new looks"}')
t = t.replace('data["X"]', "data[VARS[0]]")
open(p, "w", encoding="utf-8", newline="\n").write(t)
