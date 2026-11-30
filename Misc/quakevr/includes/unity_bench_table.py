"""unity_bench_table.py <results.jsonl> [-v] -- medians per case of unity_bench.py's builds (rep 0, the priming builds,
left out); -v also lists every build's wall time."""
import json, statistics, collections, sys
rows = [json.loads(l) for l in open(sys.argv[1]) if l.strip()]
rows = [r for r in rows if r["rep"] > 0]
g = collections.defaultdict(list)
for r in rows:
    g[(r["path"], r["case"], r["cfg"])].append(r)
order = [("kit", "cold"), ("kit", "warm"), ("vs", "full"), ("kit", "eng_cpp"), ("vs", "eng_cpp"), ("kit", "vr_hdr"),
         ("vs", "vr_hdr"), ("kit", "game_cpp"), ("vs", "game_cpp"), ("kit", "game_hdr"), ("vs", "game_hdr")]
med = lambda xs: statistics.median(xs)
print("| case | path | ON wall | OFF wall | ON CPU-s | OFF CPU-s | ON ccache hit/miss | OFF ccache hit/miss | n | load% |")
print("|---|---|---|---|---|---|---|---|---|---|")
for path, case in order:
    on, off = g.get((path, case, "on"), []), g.get((path, case, "off"), [])
    if not on or not off:
        continue
    def hm(rs):
        return "-" if path == "vs" else f"{med([r['hit'] for r in rs]):g}/{med([r['miss'] for r in rs]):g}"
    loads = [r["others_load"] for r in on + off]
    bad = [r["label"] for r in on + off if r["rc"] != 0]
    print(f"| {case} | {path} | {med([r['wall'] for r in on]):.1f} | {med([r['wall'] for r in off]):.1f} | "
          f"{med([r['cpu'] for r in on]):.0f} | {med([r['cpu'] for r in off]):.0f} | {hm(on)} | {hm(off)} | "
          f"{len(on)}/{len(off)} | {min(loads):.0f}-{max(loads):.0f} |" + (f" rc!=0 {bad}" if bad else ""))
if "-v" in sys.argv:
    for k, rs in sorted(g.items()):
        print(k, [r["wall"] for r in rs])
