"""cba_report.py <run-dir> [--wall S] [--args TEXT] [--top N=10]: writes <run-dir>/report.md and summary.json from the
run's cpu.txt (cpu_sum.py output) and analyze.txt (ClangBuildAnalyzer --analyze), and compares the headline numbers with
the newest earlier run next to it (a sibling folder holding a summary.json). Shared by cba_report.ps1 and profile_build.sh;
the "Expensive headers" reading is top_headers.expensive_headers (reused, not copied)."""
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import top_headers  # noqa: E402


def section(text, title):
    i = text.find("**** " + title)
    if i < 0:
        return []
    j = text.find("\n**** ", i + 5)
    return text[i:j if j >= 0 else len(text)].splitlines()[1:]


def short(path):
    p = path.replace("\\", "/")
    m = re.search(r"/obj/(.*)\.json$", p)
    if m:
        return m.group(1)
    # cpu_sum.py's copies are flat: build-<project>__x64__release__obj__<path with __>.json
    m = re.search(r"build-(\w+?)__x64__\w+?__obj__(.*)\.json$", p)
    return (m.group(1) + ":" + m.group(2).replace("__", "/")) if m else p.rsplit("/", 1)[-1]


def table(text, title, top, quote):
    rows = []
    for ln in section(text, title)[:top]:
        m = re.match(r"\s*(\d+) ms: (.+)", ln)
        if m:
            what = short(m.group(2)) if not quote else "`%s`" % m.group(2)[:110].replace("|", "\\|")
            rows.append("| %s | %s |" % (m.group(1), what))
    return rows


def main():
    args = sys.argv[1:]
    run = args.pop(0)
    opt = {"--wall": None, "--args": "", "--top": "10"}
    while args:
        k = args.pop(0)
        opt[k] = args.pop(0)
    top = int(opt["--top"])
    text = open(os.path.join(run, "analyze.txt"), encoding="utf-8", errors="replace").read()
    cpu_lines = open(os.path.join(run, "cpu.txt"), encoding="utf-8").read().splitlines()
    head = dict(re.findall(r"(\w+)=([\d.]+)", cpu_lines[0]))
    s = {
        "run": os.path.basename(run.rstrip("/\\")),
        "wall": float(opt["--wall"]) if opt["--wall"] else None,
        "cpu": float(head["cpu"]), "frontend": float(head["fe"]), "backend": float(head["be"]), "tus": int(head["tus"]),
        "args": opt["--args"],
    }
    hdrs = top_headers.expensive_headers(text, top)
    s["top_header_s"] = hdrs[0][0] if hdrs else 0.0
    prev = None
    parent = os.path.dirname(os.path.abspath(run))
    for d in sorted(os.listdir(parent), reverse=True):
        p = os.path.join(parent, d, "summary.json")
        if d < s["run"] and os.path.isfile(p):
            with open(p, encoding="utf-8") as fh:
                prev = json.load(fh)
            break
    out = ["# Build report %s" % s["run"], ""]
    if s["args"]:
        out += ["Configuration and MSBuild arguments: `%s`" % s["args"], ""]
    out += ["## Headline", "", "| | this run | previous (%s) | delta |" % (prev["run"] if prev else "none"),
            "|---|---|---|---|"]
    for key, label in (("wall", "wall time (s)"), ("cpu", "compile CPU-s"), ("frontend", "frontend (parsing) s"),
                       ("backend", "backend (codegen) s"), ("tus", "translation units"),
                       ("top_header_s", "costliest header (s)")):
        a = s[key]
        b = prev.get(key) if prev else None
        if a is None:
            continue
        d = "" if b is None else "%+.1f (%+.0f%%)" % (a - b, (a - b) * 100.0 / b if b else 0)
        out.append("| %s | %s | %s | %s |" % (label, a, "" if b is None else b, d))
    out += ["", "## CPU by part", "", "```"] + cpu_lines[1:] + ["```", ""]
    out += ["## Top files by frontend (parse)", "", "| ms | file |", "|---|---|"]
    out += table(text, "Files that took longest to parse", top, False)
    out += ["", "## Top files by backend (codegen)", "", "| ms | file |", "|---|---|"]
    out += table(text, "Files that took longest to codegen", top, False)
    out += ["", "## Top headers by include cost", "", "| total s | header | included | avg ms |", "|---|---|---|---|"]
    for sec, name, n, avg in hdrs:
        out.append("| %.1f | %s | %s | %s |" % (sec, name, n, avg))
    out += ["", "## Top templates to instantiate", "", "| ms | template |", "|---|---|"]
    out += table(text, "Templates that took longest", top, True)
    out += ["", "## Top functions to compile", "", "| ms | function |", "|---|---|"]
    out += table(text, "Functions that took longest", top, True)
    out += ["", "The full ClangBuildAnalyzer text is analyze.txt beside this file; the raw capture is trace.cba.", ""]
    with open(os.path.join(run, "report.md"), "w", encoding="utf-8") as fh:
        fh.write("\n".join(out))
    with open(os.path.join(run, "summary.json"), "w", encoding="utf-8") as fh:
        json.dump(s, fh)
    print("report: %s/report.md" % run)
    for sec, name, n, avg in hdrs[:5]:
        print("%8.1f s  %-48s x%-4s avg %s ms" % (sec, name, n, avg))


main()
