"""questr29b item 2: the blast frame's `sound` on the Quest. Each `sound` launch's logcat, per block (QR T <label>
.. QR E <label>): the hitch lines' largest `sound` share and its scope path, the longest frame; after the block the
profile report's `sound` row (mean, max over the last 8 s: the block), the frame row's worst, and vr_snd_info's
carved-world line. Then per label: each APK's launches (the hitch's sound ms, or "-" when no hitch line named it; the
report's sound max).
Usage: qb29_sound.py <logcat ...>   (the APK from the file's name: S3_<n>_<apk>_sound.log)"""
import collections
import re
import sys


def med(v):
    v = sorted(v)
    return v[len(v) // 2] if v else float("nan")


def main():
    table = collections.OrderedDict()  # label -> apk -> list of dict
    for path in sys.argv[1:]:
        name = path.replace("\\", "/").split("/")[-1]
        apk = name.split("_")[2]
        cur, after, rep = None, None, False
        row = None
        for r in open(path, encoding="utf-8", errors="replace"):
            if "I/QuakeVR" not in r:
                continue
            i = r.find("): ")
            ln = (r[i + 3:] if i >= 0 else r).rstrip()
            m = re.match(r"QR T (\S+)", ln)
            if m:
                cur = m.group(1)
                row = {"hsound": 0.0, "scope": "", "longest": 0.0, "hitches": 0, "rsound": None, "rmean": None, "worst": None,
                       "carved": "", "last": None}
                table.setdefault(cur, collections.OrderedDict()).setdefault(apk, []).append(row)
                after = None
                continue
            m = re.match(r"QR E (\S+)", ln)
            if m:
                after, cur = row, None
                continue
            if cur is not None:
                m = re.match(r"vr_profile: hitch ([\d.]+) ms \([\d.]+ budgets\), \S+ (.*)", ln)
                if m:
                    ms = float(m.group(1))
                    row["hitches"] += 1
                    row["longest"] = max(row["longest"], ms)
                    s = re.search(r"(?:^|, )sound ([\d.]+)", m.group(2))
                    row["last"] = float(s.group(1)) if s else None
                    if s and float(s.group(1)) > row["hsound"]:
                        row["hsound"] = float(s.group(1))
                        row["scope"] = "?"
                    continue
                m = re.match(r"scopes: (.*)", ln.strip())
                if m and row["last"] is not None and row["last"] == row["hsound"]:
                    s = re.search(r"(sound/[^,]*?) [\d.]+(?:,|$)", m.group(1))
                    row["scope"] = s.group(1) if s else "(not in the top scopes)"
            elif after is not None:
                m = re.search(r"vr_profile_report: .*worst ([\d.]+)\)", ln)
                if m:
                    after["worst"] = float(m.group(1))
                m = re.match(r"\s*sound\s+([\d.]+)\s+([\d.]+)", ln)
                if m and after["rsound"] is None:
                    after["rmean"], after["rsound"] = float(m.group(1)), float(m.group(2))
                if "carved world:" in ln:
                    after["carved"] = ln.strip()[:150]
    print("label | apk | blast block: the largest `sound` in a hitch line, ms (its scope) | the report's sound max (mean) | longest frame | hitch lines")
    for lab, by in table.items():
        for apk, rows in by.items():
            for x in rows:
                print("%s | %s | %s | %s | %.1f | %d" % (
                    lab, apk, ("%.1f (%s)" % (x["hsound"], x["scope"])) if x["hsound"] else "-",
                    "%.2f (%.3f)" % (x["rsound"], x["rmean"]) if x["rsound"] is not None else "?", x["longest"], x["hitches"]))
    print()
    print("label | " + " | ".join("%s: report's sound max, launches (median)" % a for a in ("B", "N")))
    for lab, by in table.items():
        cells = []
        for apk in ("B", "N"):
            v = [x["rsound"] for x in by.get(apk, []) if x["rsound"] is not None]
            cells.append("%s (%.2f)" % (" ".join("%.2f" % q for q in v), med(v)) if v else "-")
        print("%s | %s" % (lab, " | ".join(cells)))


main()
