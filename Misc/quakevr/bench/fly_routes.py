"""Fly-through routes for the benchmark's `fly` group (BENCHMARKS.md, "Fly-throughs").

    python Misc/quakevr/bench/fly_routes.py <basedir> <map[@game]>... [--out fly_routes.json] [--length 24000]

A route is a list of waypoints (x y z) through a map's open air, from its spawn on: the places of its entities (pickups,
monsters, lights, path corners, spawn points) that have room round them, joined where the straight line between two
stays in the open (the BSP's hull 0, sampled every 8 units with a 12-unit margin), and visited greedily (the nearest
place not yet seen, by the graph's shortest path) until the route's length; when the rest of the map can't be reached
in the open from there, a jump (a waypoint [x, y, z, 1]: the flight teleports there) to the nearest place left. The lines keep clear of the triggers that
would end or move a flight (trigger_changelevel, trigger_teleport, by their models' boxes with a margin).
Deterministic (the entities' order in the file); the result is written once into fly_routes.json, so a run never
depends on parsing the maps. Reads BSP29, BSP2 and 2PSB, loose or from a game folder's PAKs (pak0, pak1, ...).
"""
import argparse
import heapq
import json
import math
import os
import re
import struct
import sys

CONTENTS_SOLID, CONTENTS_SKY = -2, -6
MARGIN = 12.0  # free space round a sampled point (each axis)
STEP = 8.0     # a line's samples
MAX_EDGE = 900.0
MAX_POINTS = 350
TRIGGER_MARGIN = 24.0


def read_pak_file(gamedir, name):
    loose = os.path.join(gamedir, name)
    if os.path.isfile(loose):
        with open(loose, "rb") as f:
            return f.read()
    paks = sorted((p for p in os.listdir(gamedir) if re.fullmatch(r"pak\d+\.pak", p.lower())),
                  key=lambda p: int(re.findall(r"\d+", p)[0]), reverse=True)  # later paks override
    for p in paks:
        with open(os.path.join(gamedir, p), "rb") as f:
            magic, dirofs, dirlen = struct.unpack("<4sii", f.read(12))
            if magic != b"PACK":
                continue
            f.seek(dirofs)
            d = f.read(dirlen)
            for i in range(dirlen // 64):
                fname, ofs, ln = struct.unpack_from("<56sii", d, i * 64)
                if fname.split(b"\0")[0].decode("latin-1").lower() == name.lower():
                    f.seek(ofs)
                    return f.read(ln)
    return None


class Bsp:
    def __init__(self, data):
        self.data = data
        ver = data[:4]
        if ver == b"BSP2":
            self.kind = "bsp2"
        elif ver == b"2PSB":
            self.kind = "2psb"
        else:
            self.kind = "bsp29"
        self.lumps = [struct.unpack_from("<ii", data, 4 + 8 * i) for i in range(15)]
        po, pl = self.lumps[1]
        self.planes = [struct.unpack_from("<ffffi", data, po + 20 * i)[:4] for i in range(pl // 20)]
        no, nl = self.lumps[5]
        lo, ll = self.lumps[10]
        if self.kind == "bsp29":
            nsz, lsz = 24, 28
            self.nodes = [struct.unpack_from("<ihh", data, no + nsz * i) for i in range(nl // nsz)]
        elif self.kind == "2psb":
            nsz, lsz = 32, 32
            self.nodes = [struct.unpack_from("<iii", data, no + nsz * i) for i in range(nl // nsz)]
        else:
            nsz, lsz = 44, 44
            self.nodes = [struct.unpack_from("<iii", data, no + nsz * i) for i in range(nl // nsz)]
        self.leafcontents = [struct.unpack_from("<i", data, lo + lsz * i)[0] for i in range(ll // lsz)]
        mo, ml = self.lumps[14]
        self.models = []
        for i in range(ml // 64):
            v = struct.unpack_from("<9f4i3i", data, mo + 64 * i)
            self.models.append((v[0:3], v[3:6], v[9]))
        eo, el = self.lumps[0]
        text = data[eo:eo + el].decode("latin-1")
        self.entities = [dict(re.findall(r'"([^"]*)"\s*"([^"]*)"', b)) for b in re.findall(r"\{([^{}]*)\}", text)]

    def contents(self, p):
        n = self.models[0][2]
        while n >= 0:
            planenum, c0, c1 = self.nodes[n]
            nx, ny, nz, dist = self.planes[planenum]
            n = c0 if nx * p[0] + ny * p[1] + nz * p[2] - dist >= 0 else c1
        return self.leafcontents[-1 - n]

    def open_at(self, p):
        for dx in (-MARGIN, MARGIN):
            for dy in (-MARGIN, MARGIN):
                for dz in (-MARGIN, MARGIN):
                    c = self.contents((p[0] + dx, p[1] + dy, p[2] + dz))
                    if c == CONTENTS_SOLID or c == CONTENTS_SKY:
                        return False
        c = self.contents(p)
        return c != CONTENTS_SOLID and c != CONTENTS_SKY


def seg_box_hit(a, b, lo, hi):
    """The segment a-b crosses the box (slab test)."""
    t0, t1 = 0.0, 1.0
    for i in range(3):
        d = b[i] - a[i]
        if abs(d) < 1e-9:
            if a[i] < lo[i] or a[i] > hi[i]:
                return False
            continue
        u, v = (lo[i] - a[i]) / d, (hi[i] - a[i]) / d
        if u > v:
            u, v = v, u
        t0, t1 = max(t0, u), min(t1, v)
        if t0 > t1:
            return False
    return True


def route(bsp, length):
    ents = bsp.entities
    boxes = []
    for e in ents:
        if e.get("classname") in ("trigger_changelevel", "trigger_teleport") and e.get("model", "").startswith("*"):
            mi = int(e["model"][1:])
            if mi < len(bsp.models):
                lo, hi, _ = bsp.models[mi]
                boxes.append(([x - TRIGGER_MARGIN for x in lo], [x + TRIGGER_MARGIN for x in hi]))
    pts = []
    spawn = next((e for e in ents if e.get("classname") == "info_player_start"), None) or \
        next((e for e in ents if e.get("classname", "").startswith("info_player")), None)
    order = ([spawn] if spawn else []) + [e for e in ents if e is not spawn]
    for e in order:
        cn = e.get("classname", "")
        model = e.get("model", "")
        if model.startswith("*") and cn not in ("trigger_changelevel", "trigger_teleport") and \
                int(model[1:]) < len(bsp.models):
            # a brush entity's centre (doors, triggers, platforms: often in the corridors between the rooms)
            lo, hi, _ = bsp.models[int(model[1:])]
            p = tuple((lo[c] + hi[c]) / 2 for c in range(3))
        elif "origin" in e and re.match(r"(item_|weapon_|monster_|light|path_corner|info_player|info_intermission|"
                                        r"info_teleport_destination|ammo_)", cn):
            try:
                x, y, z = (float(v) for v in e["origin"].split()[:3])
            except ValueError:
                continue
            if cn.startswith(("item_", "weapon_", "ammo_", "info_player")):
                z += 24
            p = (x, y, z)
        else:
            continue
        if not bsp.open_at(p) or any(lo[0] <= p[0] <= hi[0] and lo[1] <= p[1] <= hi[1] and lo[2] <= p[2] <= hi[2]
                                     for lo, hi in boxes):
            continue
        pts.append(p)
    # thinned (the first of each cluster kept) until at most MAX_POINTS: the pair tests grow with their square
    for spacing in (48, 96, 160, 256, 400):
        kept = []
        for p in pts:
            if all(math.dist(p, q) >= spacing for q in kept):
                kept.append(p)
        if len(kept) <= MAX_POINTS:
            break
    pts = kept
    if not pts:
        return []
    n = len(pts)
    adj = [[] for _ in range(n)]
    for i in range(n):
        for j in range(i + 1, n):
            d = math.dist(pts[i], pts[j])
            if d > MAX_EDGE:
                continue
            a, b = pts[i], pts[j]
            if any(seg_box_hit(a, b, lo, hi) for lo, hi in boxes):
                continue
            k = max(1, int(d / STEP))
            if all(bsp.open_at(tuple(a[c] + (b[c] - a[c]) * t / k for c in range(3))) for t in range(1, k)):
                adj[i].append((j, d))
                adj[j].append((i, d))
    seen, jumps = {0}, set()
    cur, path, total = 0, [0], 0.0
    while total < length:
        dist, prev, heap = {cur: 0.0}, {}, [(0.0, cur)]
        best = None
        while heap:
            d, u = heapq.heappop(heap)
            if d > dist.get(u, 1e30):
                continue
            if u not in seen:
                best = u
                break
            for v, w in adj[u]:
                if d + w < dist.get(v, 1e30):
                    dist[v], prev[v] = d + w, u
                    heapq.heappush(heap, (d + w, v))
        if best is None:
            # nothing more in this part of the graph: a jump (a teleport, as setpos) to the nearest place not seen
            rest = [u for u in range(n) if u not in seen]
            if not rest:
                break
            best = min(rest, key=lambda u: math.dist(pts[cur], pts[u]))
            jumps.add(len(path))
            path.append(best)
            seen.add(best)
            cur = best
            continue
        step = []
        u = best
        while u != cur:
            step.append(u)
            u = prev[u]
        for u in reversed(step):
            total += math.dist(pts[path[-1]], pts[u])
            path.append(u)
            seen.add(u)
        cur = best
    return [[round(c) for c in pts[i]] + ([1] if k in jumps else []) for k, i in enumerate(path)]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("basedir")
    ap.add_argument("maps", nargs="+", help="map or map@gamedir (id1 by default; quakevr's maps are loose)")
    ap.add_argument("--out", default=os.path.join(os.path.dirname(__file__), "fly_routes.json"))
    ap.add_argument("--length", type=float, default=24000.0)
    a = ap.parse_args()
    table = {}
    if os.path.isfile(a.out):
        with open(a.out) as f:
            table = json.load(f)
    for spec in a.maps:
        m, _, game = spec.partition("@")
        data = read_pak_file(os.path.join(a.basedir, game or "id1"), f"maps/{m}.bsp")
        if data is None:
            print(f"{m}: not found", file=sys.stderr)
            continue
        r = route(Bsp(data), a.length)
        table[m] = r
        ln = sum(math.dist(r[i][:3], r[i + 1][:3]) for i in range(len(r) - 1) if len(r[i + 1]) == 3)
        print(f"{m}: {len(r)} waypoints, {ln:.0f} units", flush=True)
        with open(a.out, "w") as f:  # (after each map: a long run keeps what it made)
            f.write("{\n" + ",\n".join(f'  "{k}": {json.dumps(v, separators=(",", ":"))}' for k, v in table.items())
                    + "\n}\n")


if __name__ == "__main__":
    main()
