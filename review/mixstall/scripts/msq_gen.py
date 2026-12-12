"""mixstall: questr29b's headset scripts under this task's names (scratch/msq_*.sh): questr29b -> mixstall,
qb29 -> msq. The originals: review/questr29b/scripts/qb29_*.sh."""
import io
import os

T = "C:/OHWorkspace/qvr-agents/docroll/"
for name in ("adb", "apk", "backup", "setup", "session", "run", "restore", "final"):
    s = io.open(T + "review/questr29b/scripts/qb29_%s.sh" % name, encoding="utf-8", newline="").read()
    s = s.replace("questr29b", "mixstall").replace("qb29", "msq")
    io.open(T + "scratch/msq_%s.sh" % name, "w", encoding="utf-8", newline="\n").write(s)
    print("wrote msq_%s.sh" % name, s.count("\n"))
os.makedirs("F:/QVR-Work/mixstall", exist_ok=True)
