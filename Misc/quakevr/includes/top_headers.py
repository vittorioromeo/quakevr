"""top_headers.py <cba_report.txt> [N=10]: the N most expensive headers of a ClangBuildAnalyzer --analyze report, one
line each: total ms, header, times included, average ms."""
import re
import sys

n = int(sys.argv[2]) if len(sys.argv) > 2 else 10
text = open(sys.argv[1], encoding="utf-8", errors="replace").read()
i = text.find("Expensive headers")
rx = re.compile(r"^(\d+) ms: (.+?) \(included (\d+) times, avg (\d+) ms\)", re.M)
for k, m in enumerate(rx.finditer(text, i if i >= 0 else 0)):
    if k >= n:
        break
    name = m.group(2).replace("\\", "/")
    name = re.sub(r"^.*/(Quake|SDL2|include|ucrt|um|shared)/", r"\1/", name)
    print("%8.1f s  %-48s x%-4s avg %s ms" % (int(m.group(1)) / 1000.0, name, m.group(3), m.group(4)))
