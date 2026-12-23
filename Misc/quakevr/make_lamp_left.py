# make_lamp_left.py -- the lamp review's page of what has no answer yet: an earlier page's cards (the one of 2026-12-18,
# kit scratch/lamp_review_left) without those answered since, in the lamp reviews (lamp_verdicts_*.txt), the screens'
# (screen_verdicts_1220.txt), or by hand in the game (screens.txt, lamp_paint.txt, a lightshoot mark). A card's answer
# covers every name on it, so one answered name settles it. The same look and keys as before, a fourth answer "a
# computer screen", and an Export that apply_lamp_verdicts.py reads.
#   python Misc/quakevr/make_lamp_left.py <the earlier page> <out.html>
# Never ship the page: it holds the games' textures.
import base64, glob, json, os, struct, sys

import apply_lamp_verdicts as lamps
import apply_screen_verdicts as screens

HERE = os.path.dirname(os.path.abspath(__file__))
DATA = os.path.join(HERE, "..", "..", "quakevr", "data")


def answered():
    """The names with an answer, lower case, as marks are kept (no +0)."""
    out = set()
    for p in glob.glob(HERE + "/lamp_verdicts_*.txt"):
        if not p.endswith("_masks.txt"):
            out |= {lamps.base(n).lower() for n, v, _ in lamps.read_rows(p) if v != "note"}
    out |= {k[0] for k, (v, _) in screens.read_verdicts().items() if v in ("yes", "no")}
    out |= {k[0] for k in screens.read_screens()[1]}
    for name, mark in (("lamp_paint.txt", ""), ("geomod_textures.txt", " lightshoot ")):
        for line in open(os.path.join(DATA, name), encoding="utf-8"):
            if line.strip() and not line.startswith("//") and mark in line:
                out.add(line.split()[0].lower())
    return out


def sizes(card):
    """{name: its pictures' sizes on the card, "64x64"}: a screen's line in screens.txt is of a size"""
    out = {n: set() for n in card["n"]}
    for texture, _, name in card["p"]:
        w, h = struct.unpack(">II", base64.b64decode(texture.split(",")[1])[16:24])
        out.get(name, set()).add("%dx%d" % (w, h))
    return {n: sorted(s) or ["%dx%d" % tuple(card["s"])] for n, s in out.items()}


def main(old, out):
    line = next(x for x in open(old, encoding="utf-8") if x.startswith("const CARDS = "))
    cards = json.loads(line[len("const CARDS = "):].rstrip().rstrip(";"))
    done = answered()
    left = [c for c in cards if not any(lamps.base(n).lower() in done for n in c["n"])]
    for c in left:
        c["z"] = sizes(c)
    count = lambda cs, u: sum(1 for c in cs if bool(c["u"]) == u)
    html = PAGE.replace("__MAIN__", str(count(left, False))).replace("__UNLIKELY__", str(count(left, True)))
    html = html.replace("__DATA__", json.dumps(left, separators=(",", ":")))
    os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        f.write(html)
    print("%s: %d of %d cards left, %d of %d unlikely ones" % (
        out, count(left, False), count(cards, False), count(left, True), count(cards, True)))


PAGE = r"""<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width"><title>Shootable lights: the rest</title>
<style>
body{font:14px system-ui,sans-serif;background:#16181c;color:#ddd;margin:0}
header{position:sticky;top:0;background:#202329;padding:8px 12px;z-index:2;border-bottom:1px solid #333;line-height:1.7}
button,select,input{font:inherit;background:#333842;color:#eee;border:1px solid #555;border-radius:4px;padding:3px 8px}
#grid{display:flex;flex-wrap:wrap;gap:10px;padding:12px}
.card{width:300px;background:#22252b;border:2px solid #333;border-radius:6px;padding:8px}
.card:hover{background:#2b2f37}
.card.correct{border-color:#3a8}.card.wrong{border-color:#c44}.card.repaint{border-color:#d93}.card.screen{border-color:#4ad}
.pair{display:flex;gap:6px;margin-bottom:4px}.pic{position:relative;width:146px;height:146px;background:#000}
.small .pic{width:70px;height:70px}.small{display:flex;flex-wrap:wrap;gap:4px}.small .pair{gap:2px;margin:0}
.pic img{position:absolute;left:0;top:0;width:100%;height:100%;object-fit:contain;image-rendering:pixelated}
.name{font-weight:600;margin:4px 0 2px;overflow-wrap:anywhere}.meta{color:#aaa;font-size:12px}
.btns button{margin:4px 4px 0 0}.btns button.on{outline:2px solid #fff}
.card input{width:100%;box-sizing:border-box;margin-top:6px}
</style></head><body>
<header>
<b>Shootable lights, the rest</b>: the __MAIN__ cards without an answer yet, then __UNLIKELY__ unlikely ones (nothing found on them: plain walls, cobwebs, crates) you can skip. Left: the texture. Right: what would break, in green.
One answer covers every name on the card. Unmarked cards keep the automatic result.<br>
Point at a card and press <b>1</b> light, green is right; <b>2</b> not a light; <b>3</b> light, but green is wrong; <b>4</b> a computer screen (it cracks as a whole; its glass is set in the game afterwards). Press again to undo.<br>
Show <select id="show"><option value="todo">not marked yet</option><option value="unlikely">unlikely ones</option><option value="all">all</option><option value="lamp">found as lights</option><option value="near">not found as lights</option></select>
<input id="find" placeholder="search name or map">
Mark all shown, unmarked: <button data-all="correct">light</button> <button data-all="wrong">not a light</button>
<button id="undo">Undo mark all</button>
<button id="export">Export</button> <span id="tally"></span>
</header>
<div id="grid"></div>
<script>
const CARDS = __DATA__;
const KEY = "lamp_verdicts_left2";
// (nothing marked here yet: marks left on the page of 2026-12-18 and not exported come along)
let v = JSON.parse(localStorage.getItem(KEY) || localStorage.getItem("lamp_verdicts_rest") || "{}"), last = null, hover = null;
const $ = (i) => document.getElementById(i);
const WORD = {correct: "light, green right", wrong: "not a light", repaint: "light, green wrong", screen: "a computer screen"};
function save() {
  localStorage.setItem(KEY, JSON.stringify(v));
  const m = CARDS.filter((c) => !c.u);
  $("tally").textContent = `${m.filter((c) => (v[c.id] || {}).v).length} of ${m.length} marked`;
}
function paint(c) {
  const e = v[c.id] || {};
  c.el.className = "card " + (e.v || "");
  for (const b of c.el.querySelectorAll("button")) b.classList.toggle("on", b.dataset.v === e.v);
}
function mark(c, x) { if (c.e && x === "correct") x = "repaint"; const e = v[c.id] || {}; e.v = e.v === x ? "" : x; v[c.id] = e; save(); paint(c); }
const pair = (p) => `<div class="pair" title="${p[2]}"><div class="pic"><img src="${p[0]}"></div><div class="pic"><img src="${p[0]}"><img src="${p[1]}"></div></div>`;
for (const c of CARDS) {
  const d = c.el = document.createElement("div");
  d.innerHTML = pair(c.p[0]) + (c.p.length > 1 ? `<div class="small">${c.p.slice(1).map(pair).join("")}</div>` : "") +
    `<div class="name">${c.n.join(", ")}</div><div class="meta">${c.k === "lamp" ? "found as a light" : "not found as a light" + (c.w ? ": " + c.w : "")}</div>
    <div class="meta">${c.m.join(", ")}</div><div class="btns">${Object.keys(WORD).filter((k) => !(c.e && k === "correct")).map((k) => `<button data-v="${k}">${c.e && k === "repaint" ? "light, needs painting" : WORD[k]}</button>`).join("")}</div>
    <input placeholder="note">`;
  for (const b of d.querySelectorAll("button")) b.onclick = () => mark(c, b.dataset.v);
  const t = d.querySelector("input");
  t.value = (v[c.id] || {}).note || "";
  t.oninput = () => { v[c.id] = v[c.id] || {}; v[c.id].note = t.value; save(); };
  d.onmouseenter = () => { hover = c; };
  d.onmouseleave = () => { hover = null; };
  paint(c);
}
let shown = [];
function draw() {
  const show = $("show").value, f = $("find").value.toLowerCase();
  shown = CARDS.filter((c) => !(show === "todo" && (c.u || (v[c.id] || {}).v) || show === "unlikely" && !c.u || (show === "lamp" || show === "near") && c.k !== show) &&
    (!f || (c.n.join(" ") + " " + c.m.join(" ")).toLowerCase().includes(f)));
  $("grid").replaceChildren(...shown.map((c) => c.el));
}
document.onkeydown = (ev) => {
  if (/INPUT|SELECT/.test(ev.target.tagName) || ev.ctrlKey || !hover) return;
  const x = {1: "correct", 2: "wrong", 3: "repaint", 4: "screen"}[ev.key];
  if (x) mark(hover, x);
};
for (const b of document.querySelectorAll("[data-all]")) b.onclick = () => {
  last = shown.filter((c) => !(v[c.id] || {}).v);
  for (const c of last) mark(c, b.dataset.all);
};
$("undo").onclick = () => { for (const c of last || []) { v[c.id].v = ""; paint(c); } last = null; save(); };
$("show").onchange = draw;
$("find").oninput = draw;
$("export").onclick = () => {
  let out = "# lamp verdicts 3: <texture> <correct|wrong|repaint> [# note], or <texture> screen <size> [# note]\n# python Misc/quakevr/apply_lamp_verdicts.py <this file>: each answer where it belongs\n";
  for (const c of CARDS) {
    const e = v[c.id];
    if (!e || !e.v && !e.note) continue;
    for (const n of c.n) for (const s of e.v === "screen" ? c.z[n] : [""]) out += `${n} ${e.v || "note"}${s && " " + s}${e.note ? " # " + e.note : ""}\n`;
  }
  const a = document.createElement("a");
  a.href = URL.createObjectURL(new Blob([out], {type: "text/plain"}));
  a.download = "lamp_verdicts_left2.txt"; a.click();
};
save(); draw();
</script></body></html>
"""

if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("make_lamp_left.py <the earlier page> <out.html>")
    main(*sys.argv[1:])
