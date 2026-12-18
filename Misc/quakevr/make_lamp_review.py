# make_lamp_review.py -- review/shootlights5/index.html: every map texture of the local games that shootlights' lamp
# detector (Quake/vr/vr_shootlights.cpp findRegions, autoShootable; shootlights5's rules, ported here in numpy) marks as
# a lamp, and the near misses, each with its lamps overlaid; the same three buttons on both -- light, green right
# (correct), not a light (wrong), light, green wrong (repaint) --, a note, and an Export of the verdicts
# (Misc/quakevr/apply_lamp_verdicts.py turns them into geomod_textures.txt marks). The marks and painted lamps already
# there are not read: the page shows the automatic result.
#   python Misc/quakevr/make_lamp_review.py [out.html]
# Reads the rerelease's paks (Steam: id1, hipnotic, rogue, dopa, mg1, mg3) and the kit's qbase ad and quoth paks when
# there; the images are inlined (data URIs) so the page is one file. Never ship the page: it holds id's textures.
import base64, hashlib, io, json, os, struct, sys
import numpy as np
from PIL import Image

RR = "C:/Program Files (x86)/Steam/steamapps/common/Quake/rerelease"
KIT = "C:/OHWorkspace/qvr-kit/qbase"
SOURCES = [
    ("id1", [RR + "/id1/pak0.pak"]),
    ("hipnotic", [RR + "/hipnotic/pak0.pak"]),
    ("rogue", [RR + "/rogue/pak0.pak"]),
    ("dopa", [RR + "/dopa/pak0.pak"]),
    ("mg1", [RR + "/mg1/pak0.pak"]),
    ("mg3", [RR + "/mg3/pak0.pak"]),
    ("ad", [KIT + "/ad/pak%d.pak" % i for i in range(3)]),
    ("quoth", [KIT + "/quoth/pak%d.pak" % i for i in range(3)]),
]
NOREGION = 255
MIN_TEXELS, AUTO_CUT, PANEL_LIFT, PANEL_MOST, MOST_GLOW = 8, 200, 2.2, 0.30, 0.75
NOT_LAMPS = ("lava", "magma", "fire", "flame")


def pak_entries(path):
    with open(path, "rb") as f:
        data = f.read()
    if data[:4] != b"PACK":
        return
    off, ln = struct.unpack_from("<ii", data, 4)
    for i in range(ln // 64):
        name, o, l = struct.unpack_from("<56sii", data, off + i * 64)
        yield name.split(b"\0")[0].decode("latin-1"), data[o:o + l]


def bsp_textures(b):
    if b[:4] not in (b"BSP2", b"2PSB", b"\x1d\0\0\0"):
        return []
    to, tl = struct.unpack_from("<ii", b, 4 + 2 * 8)
    if tl <= 0:
        return []
    out = []
    for i in range(struct.unpack_from("<i", b, to)[0]):
        o = struct.unpack_from("<i", b, to + 4 + i * 4)[0]
        if o < 0:
            continue
        name, w, h, o0 = struct.unpack_from("<16sIIi", b, to + o)
        if w == 0 or h == 0 or w > 4096 or h > 4096 or o0 <= 0:
            continue
        out.append((name.split(b"\0")[0].decode("latin-1"),
                    np.frombuffer(b, np.uint8, w * h, to + o + o0).reshape(h, w).copy()))
    return out


def never_lamp(n):
    """vr_shootlights.cpp neverLamp: a liquid, the sky, a map editor's."""
    n = n.lower()
    return n[:1] == "*" or n.startswith(("sky", "skip", "clip", "hint", "trigger", "notexture")) or (len(n) > 4 and n.endswith("skip"))


def light_name(n):
    n = n.lower()
    return n[0] != "*" and not n.startswith("sky") and ("light" in n or "lite" in n)


def roll8(m):
    for dy in (-1, 0, 1):
        for dx in (-1, 0, 1):
            yield np.roll(np.roll(m, dy, 0), dx, 1)


def label8(mask):
    H, W = mask.shape
    big = H * W + 1
    lab = np.where(mask, np.arange(H * W).reshape(H, W), big)
    while True:
        nb = lab.copy()
        for r in roll8(lab):
            nb = np.minimum(nb, r)
        nb = np.where(mask, nb, big)
        if (nb == lab).all():
            return np.where(mask, lab, -1)
        lab = nb


def detect(name, px, bright):
    """findRegions + autoShootable (shootlights5): (label or None, lamps, glow share, cut, shootable, why)."""
    H, W = px.shape
    n = H * W
    if not name or never_lamp(name) or W > 1024 or H > 1024:
        return None, 0, 0.0, 0, False, "liquid, sky or a map editor's"
    b = bright[px].astype(int)
    see = (px == 255) if name[0] == "{" else np.zeros_like(px, bool)
    lit = (px >= 224) & ~see
    least = max(4, min(MIN_TEXELS, n // 64))
    cut = 0
    if lit.sum() < least:
        if light_name(name):
            cut = AUTO_CUT
        else:
            hot = b >= AUTO_CUT
            if hot.sum() >= least and hot.sum() <= PANEL_MOST * n and b[hot].mean() >= PANEL_LIFT * max(np.median(b), 1):
                cut = AUTO_CUT
    glow = lit | ((b >= cut) & ~see if cut else False)
    if glow.sum() < least:
        return None, 0, 0.0, cut, False, "%d glowing texels" % int(glow.sum())
    dil = np.zeros_like(glow)
    for r in roll8(glow):
        dil |= r
    allv = np.ones_like(glow)
    for r in roll8(dil):
        allv &= r
    comp = label8(glow | allv)
    label = np.full((H, W), NOREGION, np.int32)
    k = 0
    ids, counts = np.unique(comp[comp >= 0], return_counts=True)
    for cid, cnt in zip(ids, counts):
        if cnt >= least and k < NOREGION:
            label[comp == cid] = k
            k += 1
    for _ in range(2):
        lo = np.full((H, W), 1 << 20)
        hi = np.full((H, W), -1)
        for r in roll8(label):
            has = r != NOREGION
            lo = np.where(has, np.minimum(lo, r), lo)
            hi = np.where(has, np.maximum(hi, r), hi)
        label = np.where((label == NOREGION) & (hi >= 0) & (lo == hi), hi, label)
    share = float(glow.sum()) / n
    why = ""
    shoot = k > 0
    if name[0] in "+-" and not light_name(name[2:]):
        shoot, why = False, "animated, not a light's"
    elif any(w in name.lower() for w in NOT_LAMPS) and not light_name(name):
        shoot, why = False, "lava or fire by name"
    elif share > MOST_GLOW:
        shoot, why = False, "glowing over %d%% of it" % round(share * 100)
    return label, k, share, cut, shoot, why


def png(img):
    buf = io.BytesIO()
    img.save(buf, "PNG", optimize=True)
    return "data:image/png;base64," + base64.b64encode(buf.getvalue()).decode()


def collect():
    tex = {}
    for game, paks in SOURCES:
        for p in paks:
            if not os.path.exists(p):
                continue
            for name, d in pak_entries(p):
                low = name.lower()
                if not (low.startswith("maps/") and low.endswith(".bsp")) or os.path.basename(low).startswith("b_"):
                    continue
                m = game + "/" + os.path.basename(name)[:-4]
                for tn, px in bsp_textures(d):
                    key = (tn.lower(), hashlib.md5(px.tobytes()).hexdigest()[:12])
                    e = tex.setdefault(key, {"name": tn, "px": px, "maps": []})
                    if m not in e["maps"]:
                        e["maps"].append(m)
    return tex


def palette():
    for p in (KIT + "/id1/pak0.pak", RR + "/id1/pak0.pak"):
        if os.path.exists(p):
            for name, d in pak_entries(p):
                if name == "gfx/palette.lmp":
                    return np.frombuffer(d, np.uint8).reshape(256, 3).copy()


def main(out):
    pal = palette()
    bright = pal.max(axis=1)
    cards = []
    for (low, h), t in sorted(collect().items()):
        name, px = t["name"], t["px"]
        if not name or never_lamp(name):
            continue
        label, lamps, share, cut, shoot, why = detect(name, px, bright)
        b = bright[px]
        fb = int(((px >= 224) & ~((px == 255) if name[0] == "{" else np.zeros_like(px, bool))).sum())
        if shoot:
            kind = "lamp"
        elif lamps or (light_name(name) and name[0] not in "*") or fb >= 4 or (b >= AUTO_CUT).sum() >= 8 and (b >= AUTO_CUT).mean() < 0.3:
            kind = "near"
            why = why or ("no lamp found: %s" % ("too small" if fb else "no fullbrights, not bright enough over the rest"))
        else:
            continue
        rgb = Image.fromarray(pal[px])
        mask = np.zeros(px.shape + (4,), np.uint8)
        if label is not None:
            m = label != NOREGION
            mask[m] = (40, 255, 90, 150)
        cards.append({"n": name, "id": "%s#%s" % (name, h), "k": kind, "l": lamps, "c": cut, "g": round(share, 3),
                      "w": why, "m": t["maps"][:6], "mc": len(t["maps"]), "s": [int(px.shape[1]), int(px.shape[0])],
                      "t": png(rgb), "o": png(Image.fromarray(mask, "RGBA"))})
    lamps = sum(c["k"] == "lamp" for c in cards)
    html = PAGE.replace("__DATA__", json.dumps(cards, separators=(",", ":"))).replace("__COUNTS__", "%d found as lights, %d not" % (lamps, len(cards) - lamps))
    os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        f.write(html)
    print("%s: %d cards (%s)" % (out, len(cards), "%d lamps" % lamps))


PAGE = r"""<!DOCTYPE html>
<html><head><meta charset="utf-8"><title>Shootable lights: lamp textures</title>
<style>
body{font:13px system-ui,sans-serif;background:#16181c;color:#ddd;margin:0}
header{position:sticky;top:0;background:#202329;padding:8px 12px;z-index:2;border-bottom:1px solid #333}
header button,header select,header input{margin-right:6px}
#grid{display:flex;flex-wrap:wrap;gap:10px;padding:12px}
.card{width:290px;background:#22252b;border:1px solid #333;border-radius:6px;padding:8px}
.card.correct{border-color:#3a8}.card.wrong{border-color:#c44}.card.repaint{border-color:#d93}
.pics{display:flex;gap:6px}.pic{position:relative;width:136px;height:136px;background:#000}
.pic img{position:absolute;left:0;top:0;width:100%;height:100%;object-fit:contain;image-rendering:pixelated}
.name{font-weight:600;margin:4px 0 2px}.meta{color:#999;font-size:12px}
.near .name:after{content:" (not found as a light)";color:#d93;font-weight:400}
.btns button{margin:4px 4px 0 0}.btns button.on{outline:2px solid #fff}
textarea{width:100%;box-sizing:border-box;margin-top:4px;background:#111;color:#ddd;border:1px solid #444}
</style></head><body>
<header>
<b>Shootable lights</b> (__COUNTS__): each texture with its lamps in green, as found (the right picture).
Say what each texture <i>is</i>, whatever the game does with it now: <b>light, green right</b> (the green is what breaks),
<b>not a light</b> (never shot out), <b>light, green wrong</b> (the green is wrong or missing: paint it in Texture
Tweaks). Not marked: it stays as it is now. Verdicts are kept in this browser.
<br>Show <select id="show"><option value="all">all</option><option value="lamp">found as lights</option><option value="near">not found as lights</option><option value="todo">not marked</option></select>
<input id="find" placeholder="search name or map">
<button id="export">Export</button> <span id="tally"></span>
</header>
<div id="grid"></div>
<script>
const CARDS = __DATA__;
const KEY = "shootlights5_verdicts";
let v = JSON.parse(localStorage.getItem(KEY) || "{}");
for (const k in v) if (v[k].v === "missed") v[k].v = "correct"; // (the first page's third button: a light it did not shoot)
const save = () => { localStorage.setItem(KEY, JSON.stringify(v)); tally(); };
function tally() {
  const n = {correct: 0, wrong: 0, repaint: 0};
  for (const k in v) if (v[k].v) n[v[k].v]++;
  document.getElementById("tally").textContent = `${n.correct} lights, ${n.wrong} not lights, ${n.repaint} lights to paint`;
}
function card(c) {
  const d = document.createElement("div");
  const e = v[c.id] || {};
  d.className = "card " + c.k + (e.v ? " " + e.v : "");
  d.innerHTML = `<div class="pics"><div class="pic"><img src="${c.t}"></div><div class="pic"><img src="${c.t}"><img src="${c.o}"></div></div>
  <div class="name">${c.n}</div>
  <div class="meta">${c.s[0]}x${c.s[1]}, ${c.l} lamp${c.l == 1 ? "" : "s"} a tile${c.c ? ", by brightness " + c.c : ""}, glow ${Math.round(c.g * 100)}%${c.w ? ", " + c.w : ""}</div>
  <div class="meta">${c.m.join(", ")}${c.mc > c.m.length ? " +" + (c.mc - c.m.length) : ""}</div>
  <div class="btns">${c.l ? '<button data-v="correct">light, green right</button>' : ""}<button data-v="wrong">not a light</button><button data-v="repaint">light, green wrong</button></div>
  <textarea rows="1" placeholder="note">${e.note || ""}</textarea>`;
  for (const b of d.querySelectorAll("button")) {
    if (b.dataset.v === e.v) b.classList.add("on");
    b.onclick = () => {
      const now = v[c.id] || {};
      now.v = now.v === b.dataset.v ? "" : b.dataset.v; now.name = c.n; v[c.id] = now; save();
      d.className = "card " + c.k + (now.v ? " " + now.v : "");
      for (const o of d.querySelectorAll("button")) o.classList.toggle("on", o.dataset.v === now.v);
    };
  }
  d.querySelector("textarea").oninput = (ev) => { const now = v[c.id] || {}; now.note = ev.target.value; now.name = c.n; v[c.id] = now; save(); };
  return d;
}
function draw() {
  const show = document.getElementById("show").value, f = document.getElementById("find").value.toLowerCase();
  const g = document.getElementById("grid"); g.innerHTML = "";
  for (const c of CARDS) {
    if (show === "lamp" && c.k !== "lamp" || show === "near" && c.k !== "near" || show === "todo" && (v[c.id] || {}).v) continue;
    if (f && !c.n.toLowerCase().includes(f) && !c.m.join(" ").toLowerCase().includes(f)) continue;
    g.appendChild(card(c));
  }
}
document.getElementById("show").onchange = draw;
document.getElementById("find").oninput = draw;
document.getElementById("export").onclick = () => {
  let out = "# lamp verdicts 2: <texture> <correct|wrong|repaint> [# note]\n" +
            "# python Misc/quakevr/apply_lamp_verdicts.py <this file> (correct: a light with the lamps shown; wrong: not a light; repaint: a light, its lamps to be painted)\n";
  for (const c of CARDS) {
    const e = v[c.id]; if (!e || !e.v && !e.note) continue;
    out += `${c.n} ${e.v || "note"}${e.note ? " # " + e.note.replace(/\n/g, " ") : ""}\n`;
  }
  const a = document.createElement("a");
  a.href = URL.createObjectURL(new Blob([out], {type: "text/plain"}));
  a.download = "lamp_verdicts.txt"; a.click();
};
tally(); draw();
</script></body></html>
"""

if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), "../../review/shootlights5/index.html"))
