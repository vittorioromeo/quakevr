"""Run the 1.1.0 build (scratch/v110) headless with the mock headset.
usage: python upg_run11.py "<script; separated>" <timeout s> "<quit-on regex>" "<filter regex>"
"""
import os, re, subprocess, sys, time

B = "C:/OHWorkspace/qvr-agents/qtune/scratch/v110"
EXE = B + "/Windows/VisualStudio/Build-ironwail/bin/x64/Release/ironwail.exe"
script, timeout, quiton, filt = sys.argv[1], int(sys.argv[2]), sys.argv[3], sys.argv[4]
lines = ["vr_backend mock", "sv_autosave 0", "vr_mock_fast 1", "vr_fixed_frames 1", "vr_log_flush_frames 1"]
for cmd in script.split(";"):
    cmd = cmd.strip()
    m = re.match(r"^wait(\d+)$", cmd)
    if m:
        lines += ["wait"] * int(m.group(1))
    elif cmd == "quit":
        lines += ["disconnect"] + ["wait"] * 5 + ["quit"]
    elif cmd:
        lines.append(cmd)
open(B + "/id1/autoexec.cfg", "w").write("\n".join(lines) + "\n")
log = B + "/qconsole.log"
if os.path.exists(log):
    open(log, "w").close()
env = dict(os.environ, QVR_NO_ERROR_DIALOG="1", QVR_TEST_BACKGROUND="1", QVR_TEST_HIDDEN="1", SDL_ASSERT="abort")
args = [EXE, "-basedir", B, "-game", "hipnotic", "-game", "rogue", "-game", "ad", "-game", "quakevr", "-condebug", "-foreignconfigs", "-window",
        "-width", "960", "-height", "540", "-nosound", "-noaddons"]
p = subprocess.Popen(args, cwd=B, env=env)
start = time.time()
qre = re.compile(quiton, re.I) if quiton else None
hit = False
while p.poll() is None:
    if time.time() - start > timeout:
        print("upg_run11: TIMEOUT")
        p.terminate()
        break
    if qre and os.path.exists(log):
        if qre.search(open(log, errors="replace").read()):
            hit = True
            time.sleep(1.0)
            if p.poll() is None:
                p.terminate()
            break
    time.sleep(0.3)
p.wait()
fre = re.compile(filt, re.I)
for l in open(log, errors="replace").read().splitlines():
    if fre.search(l):
        print(l[:220])
print("upg_run11: exit=%s quiton=%s %.0fs" % (p.returncode, hit, time.time() - start))
