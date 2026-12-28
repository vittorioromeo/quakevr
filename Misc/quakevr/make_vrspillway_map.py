"""The Spillway. Run with --compile --check 5000 after make_id_wad.py."""
import csv
import math
import random
import re
from pathlib import Path
import struct
import make_vrdestruct_map as d
import vrstart_gen as hub
from make_vrdestruct_map import (box, beam, cylinder, hull, Tex, ent, board, mw, light,
                                 BRICK, STONE, TILE, TRIM, CONC, MTRIM, PANEL, CORR, MFLOOR, PLANK, TIMBER)

BLUE = "0.21 0.65 1"
GOLD = "1 0.48 0.17"


def pad():
    """Two-sided magnesium tablet. One flat palette swatch per family of parts."""
    verts, tris, st = [], [], []

    def part(x, y, z, w, h, depth, ink):
        i = len(verts)
        for k in range(8):
            verts.append(tuple(round((v + a * ((k >> j) & 1) - o) * 16)
                               for j, (v, a, o) in enumerate(zip((x, y, z), (w, h, depth), (-8, -8, -1)))))
            st.append((0, ink * 8 + 4, 8))
        for a, b, c, e in [(0, 1, 3, 2), (4, 6, 7, 5), (0, 2, 6, 4), (1, 5, 7, 3),
                           (0, 4, 5, 1), (2, 3, 7, 6)]:
            tris.extend([(1, i+a, i+b, i+c), (1, i+a, i+c, i+e)])

    part(-7, -5, -.375, 14, 10, .75, 0)
    for s in (-1, 1):
        part(-6.5, 4.65*s-.25, -.5, 13, .5, 1, 1)
        part(6.75*s-.25, -5, -.5, .5, 10, 1, 2)
        for t in (-1, 1):
            part(6.65*s-.5, 4.55*t-.5, -.5625, 1, 1, 1.125, 3)
        part(6.75*s-.125, -1, -.5625, .25, 2, 1.125, 4)
    with (Path(d.ROOT) / "quakevr/progs/vr_spillpad.mdl").open("wb") as f:
        f.write(struct.pack("<4si3f3ff3f8if", b"IDPO", 6, *([1/16]*3), -8, -8, -1, 10,
                            0, 0, 0, 32, 64, 16, len(verts), len(tris), 1, 0, 0, 1))
        # One identical skin per station. The engine networks the skin with a carried pad.
        for _ in range(32):
            f.write(bytes(4) + b"".join(bytes([c])*8 for c in (1, 6, 5, 108, 224, 0, 0, 0))*16)
        for v in st:
            f.write(struct.pack("<3i", *v))
        for face in tris:
            f.write(struct.pack("<4i", *face))
        f.write(struct.pack("<i8B16s", 0, 0, 0, 0, 0, 244, 212, 26, 0, b"station"))
        for v in verts:
            f.write(bytes((*v, 5)))


def arch(out, x, y, r=104, z=108, depth=40, swap=False):
    """Cut stone voussoirs, recessed iron archivolt and projecting central key."""
    def point(dx, dy, h):
        return (x+dy, y+dx, h) if swap else (x+dx, y+dy, h)

    for i in range(13):
        key = i == 6
        for a, b, t, tex in [(r-8, r, depth-6, MTRIM), (r, r+(40 if key else 28),
                              depth+(10 if key else 0), TRIM if key else (BRICK if i % 2 else STONE))]:
            out.append(hull([point(round(rad*math.cos(j*math.pi/13)), side*t/2,
                                   z+round(rad*math.sin(j*math.pi/13)))
                             for j in (i, i+1) for side in (-1, 1) for rad in (a, b)], Tex(tex)))
    for s in (-1, 1):
        for lo, hi, w, t, tex in [(0, 14, 28, depth+8, TRIM), (14, z-12, 21, depth, STONE),
                                  (z-12, z, 27, depth+6, TRIM)]:
            out.append(box(*point(s*(r+12)-w, -t/2, lo), *point(s*(r+12)+w, t/2, hi), tex))


def wheel(out, x, y, z, s, r):
    # A pump wheel recessed between two vertical pipes, backlit through the spokes.
    for i in range(16):
        def p(j, rad):
            a = j * math.pi / 8
            return (x, y+round(rad*math.sin(a)), z+round(rad*math.cos(a)))
        out.append(beam(p(i, r), p(i+1, r), 12, 10, TRIM, up=(1, 0, 0)))
        if not i % 2:
            out.append(beam(p(i, 0), p(i+1, r), 12, 8, MTRIM, up=(1, 0, 0)))
    for a, b, radius, tex in [(-24, 9, 24, CORR), (9, 16, 16, TRIM), (16, 21, 9, MFLOOR)]:
        out.append(cylinder((x+s*a, y, z), (x+s*b, y, z), radius, 12, tex))
    light(x-14*s, y, z+42, 270, BLUE)


def kiosk(out, n, x, y, s, title, cue, bench):
    """y is the retake mark. Controls on the left, demonstration dead ahead."""
    px, py = x-158*s, y+62*s
    yaw = 0 if s == 1 else 180
    ent("func_vr_worldui", px, py, 53, angle=yaw, page=f"{n}  {title}", clip="fit", width=98, reach=164)
    for dy in (-53, 53):
        out.append(box(px-4, py+dy-3, 0, px+4, py+dy+3, 88, MTRIM))
    bx = px-9*s
    out.append(box(bx-3, py-54, 13, bx+3, py+54, 88, PANEL))
    out.append(box(bx-12, py-57, 88, bx+12, py+57, 93, TRIM))
    d.table(px-15, y-13*s-15, px+15, y-13*s+15, 32, out)
    ent("vr_debris_piece", px, y-13*s, 35, angle=90, skin=n-1, model="progs/vr_spillpad.mdl")
    board(["TAKE LIST"], px+16*s, y-13*s, 23, yaw, "0.21")
    light(px+24*s, y+30*s, 65, 138, GOLD)
    tx, ty = x-110*s, y+146*s
    if bench:
        d.table(tx-78, ty-20, tx+78, ty+20, 32, out)
        for dx in (-54, 0, 54):
            out.append(box(tx+dx-21, ty-15, 32, tx+dx+21, ty+15, 33, MFLOOR))
    by = y+166*s
    for side in (-1, 1):
        pole = tx+side*76
        out.append(box(pole-3, by-3, 0, pole+3, by+3, 114, CORR))
        out.append(beam((pole, by, 90), (pole-24*side, by, 114), 4, 4, MTRIM))
    out.append(box(tx-81, by-5, 113, tx+81, by+5, 121, TRIM))
    out.append(box(tx-74, by-4, 70, tx+74, by+4, 113, MTRIM))
    board([f"{n:02}  /  {title.upper()}"], tx, by-6*s, 99, 270 if s==1 else 90, "0.58")
    board([cue], tx, by-6*s, 81, 270 if s==1 else 90, "0.43")
    light(tx, by-34*s, 68, 208, d.WARM)
    if bench:
        for side in (-1, 1):
            light(tx+side*54, ty-12*s, 56, 120, "1 0.81 0.61")


def location(n):
    lane, slot = divmod(n-1, 8)
    s = (-1)**lane
    return -1056+704*lane, (-2384+624*slot)*s, s


def route():
    source = (Path(d.ROOT)/"Quake/vr/vr_spill_stations.inc").read_text()
    for i, line in enumerate(re.findall(r"^SPILL\((.*?),$", source, re.M), 1):
        n, title, *items = next(csv.reader([line], skipinitialspace=True))
        assert i == int(n) and len(items) == 4 and 2 <= sum(bool(t) for t in items) <= 4
        yield i, title, items


def grove(out, x, y, seed):
    rng = random.Random(375+seed)
    for side in (-1, 1):
        for i in range(3):
            xx = x+side*rng.randint(218, 288)
            yy = y-192+196*i+rng.randint(-48, 48)
            leaves = []
            hub.old_pine(out, leaves, xx, yy, 0, rng.randint(155, 286), rng, "cards", ground_height=lambda *_: 0)
            mw.add({"classname":"func_illusionary"}, leaves)
            d.boulder(xx-26*side, yy+42, rng.randint(22, 38), rng.randint(26, 48), out)


def arrows(out, x, y, dx, dy):
    for k in (-12, 12):
        for side in (-24, 24):
            out.append(beam((x+dx*(k-16)+dy*side, y+dy*(k-16)-dx*side, 1),
                            (x+dx*k, y+dy*k, 1), 6, 2, TRIM))


def instrument_wad():
    """Draw the hall's two CRT faces in Quake palette indices. Glass matches data/screens.txt."""
    def face(meter):
        rng = random.Random(12)
        p = bytearray(4 + rng.randrange(3) for _ in range(64*64))

        def rect(x, y, w, h, color):
            for row in range(y, y+h):
                start = 64*row + x
                p[start:start+w] = bytes([color])*w

        def glass(x, y, w, h):
            rect(x-1, y-1, w+2, h+2, 9)
            rect(x-1, y-1, w+1, h+1, 0)
            rect(x, y, w, h, 33)
            for j in range(y+1, y+h-1, 2):
                rect(x+1, j, w-2, 1, 35)

        if meter:
            for y, peak in [(2, 10), (23, 7), (45, 12)]:
                glass(2, y, 60, 18 if y < 45 else 17)
                for i in range(13):
                    x = 6+i*4
                    rect(x, y+3, 1, 2, 12)
                    rect(x, y+7, 3, 6, (238 if i < 8 else 232) if i < peak else 69)
                rect(7+4*peak, y+6, 1, 8, 251)
        else:
            glass(3, 3, 58, 39)
            for x in range(8, 60, 8):
                rect(x, 6, 1, 33, 39)
            for y in range(10, 39, 8):
                rect(6, y, 52, 1, 39)
            for x in range(6, 58):
                y = round(22 + 10*math.sin(x/4) + 2*math.cos(x/2))
                rect(x, y-2, 1, 5, 244)
                rect(x, y-1, 1, 2, 246)
            for x in range(6, 34, 3):
                rect(x, 47, 2, 11, 1)
            for x, ink in [(38, 232), (46, 238), (54, 152)]:
                rect(x-1, 47, 7, 11, 1)
                rect(x, 48, 5, 4, ink)
                rect(x, 53, 5, 3, 8)
        return p

    wad = bytearray(struct.pack("<4sii", b"WAD2", 2, 0))
    directory = bytearray()
    for name in (b"qsp_scope", b"qsp_meter"):
        start = len(wad)
        pixels = face(name == b"qsp_meter")
        wad += struct.pack("<16s6I", name, 64, 64, 40, 4136, 5160, 5416)
        for step in (1, 2, 4, 8):
            for y in range(0, 64, step):
                wad += pixels[y*64:(y+1)*64:step]
        size = len(wad)-start
        directory += struct.pack("<iiibbh16s", start, size, size, 0x44, 0, 0, name)
    struct.pack_into("<i", wad, 8, len(wad))
    (Path(d.ROOT)/"quakevr/wads/qvr_spillway.wad").write_bytes(wad+directory)


def hall(out, x, y):
    # The first 215 units are the loading apron. Banks of monitors start beyond the bench.
    for side in (-1, 1):
        a = x+side*132
        out.append(box(a-9, y+178, 0, a+9, y+512, 152, "tech01_1"))
        for j in range(5):
            cy = y+215+j*64
            for z, tex in [(24, "qsp_scope"), (88, "qsp_meter")]:
                lo, hi = (a-17, cy-31, z), (a+17, cy+31, z+60)
                out.append(box(*lo, *hi, d.fitted(tex, (64,64), lo, hi, flip=side<0)))
            if j%2==0:
                t = a-side*22
                lo, hi = (t-4, cy-6, 16), (t+4, cy+6, 120)
                out.append(box(*lo, *hi, d.fitted(d.LIGHTSTRIP, (64,16), lo, hi)))
                light(t-side*14, cy, 69, 150, BLUE)
            out.append(box(a-21, cy-32, 0, a+21, cy-28, 152, MTRIM))
        out.append(box(a-26, y+178, 0, a+26, y+512, 14, "tech01_1"))
        for j in range(4):
            d.lamp(x+side*53, y+210+84*j, 152, out, 195, 19)
    for j in range(5):
        out.append(box(x-123, y+169+84*j, 141, x+123, y+177+84*j, 152, PANEL))
    for j in range(4):
        cy = y+210+84*j
        def display(n, c, cy=cy):
            return ("qsp_scope", (1,0,0), (0,-1,0), 32-x, 32+cy, 1, 1)
        out.append(box(x-32,cy-32,145,x+32,cy+32,152,PANEL,
                       lambda n,c: display if n[2] < -0.9 else None))
    out.append(box(x-326, y-112, 152, x+326, y+512, 172, "tech01_1"))
    for i in (-1, 1):
        ent("func_weapon_grabbable", x-110+i*54, y+146, 44, weapon=7, spawnflags=3, angles="0 90 0")
    ent("item_spikes", x-126, y+130, 36, spawnflags=d.ITEM_RESTS|1)
    ent("ambient_drone", x, y+406, 85)


def pool(out, x, y, s, lava):
    # A finite header tank. There is air above it and just sixteen units of concrete beneath.
    w = mw.world
    width, length = (120, 84) if lava else (192, 132)
    z = 144
    out.append(box(x-width-16, y-length-16, z, x+width+16, y+length+16, z+16, CONC))
    for side in (-1, 1):
        a = x+side*(width+8)
        out.append(box(a-8, y-length-16, z+16, a+8, y+length+16, z+158, PANEL))
        b = y+side*(length+8)
        out.append(box(x-width, b-8, z+16, x+width, b+8, z+158, CONC))
        for end in (-1,1):
            out.append(box(a-9, y+end*length-10, 0, a+9, y+end*length+10, z, CORR))
    w.append(box(x-width, y-length, z+16, x+width, y+length, z+(48 if lava else 144),
                 "*lava1" if lava else d.WATER))
    tint = "1 0.24 0.05" if lava else BLUE
    for a in (-47,47):
        out.append(box(x+a-3, y-50, z-3, x+a+3, y+50, z, TRIM))
    light(x, y, z-28, 236, tint)
    board(["BREACH ABOVE"], x, y-s*(length+18), z+32, 270 if s==1 else 90, "0.46")
    if lava:
        # A low blast wall with narrow vision slots. Leave the top open to fire at the underside.
        for a in (-128,128):
            out.append(box(x+a-8, y-104, -24, x+a+8, y+104, z, BRICK))
        for a in (-96,96):
            out.append(box(x-120, y+a-8, -24, x+120, y+a+8, 10, STONE))
            for u in range(-112,113,28):
                out.append(box(x+u-2, y+a-3, 10, x+u+2, y+a+3, 62, MTRIM))
            out.append(box(x-120, y+a-6, 60, x+120, y+a+6, 64, TRIM))
        light(x, y, 14, 180, tint)
    else:
        for a in (-1,1):
            u=x+a*204
            out.append(box(u, y-96, 0, x+a*328, y+94, 238, STONE))
            light(x+a*144, y, 42, 248, BLUE)
            out.append(box(u-8, y-146, -144, u+8, y+146, 184, BRICK))
        # Service steps at the near end let a missed shot be retried from dry ground.
        for j in range(8):
            b=y-s*(116-16*j)
            out.append(box(x-190, b-8, -144, x-146, b+8, -16*(j+1), MFLOOR))
        # A shallow stair at the far right starts well above the dry bed. Keep the centre for a mantle.
        for j in range(5):
            b=y+s*(51+18*j)
            out.append(box(x+32, b-9, -144, x+154, b+9, -75+15*j, MFLOOR))
        arrows(out, x+91, y+151*s, 0, s)
        light(x+90, y+156*s, 48, 158, GOLD)


def build():
    pad()
    instrument_wad()
    w = mw.world
    out = mw.detail("machinery")
    for a in (-1432,1432):
        w.append(box(a-24,-2544,-208,a+24,2544,570,d.SKY))
    for b in (-2520,2520):
        w.append(box(-1408,b-24,-208,1408,b+24,570,d.SKY))
    w.append(box(-1456,-2544,570,1456,2544,608,d.SKY))
    for i in range(5):
        a=-1408+i*704
        l=-2496 if i in (0,1,3,4) else -2280
        r=2496 if i in (0,2,4) else 2280
        w.append(box(a-24,l,0,a+24,r,358,BRICK))
        for h in (30,156,334):
            out.append(box(a-28,l,h,a+28,r,h+9,STONE if h==156 else TRIM))
        if i in (1,2,3):
            t=1 if i!=2 else -1
            arch(out,a,t*2388,83,104,48,True)
            arrows(out,a,t*2388,1,0)
            light(a,t*2388,118,260,BLUE)
            board(["NEXT  >>>"],a-40,t*2388,166,180,"0.55")
    for a in (-2484,2484):
        w.append(box(-1408,a-12,0,1408,a+12,272,BRICK))
    route_list=list(route())
    assert len(route_list)==32
    for n,title,items in route_list:
        x,y,s=location(n)
        cy=y+200*s
        # Station coordinates are local to the presenter, including on the two return walks.
        def block(l,a,z,r,b,h,tex, dest=out):
            dest.append(box(x+s*l,y+s*a,z,x+s*r,y+s*b,h,tex))
        def sign(t,u,v,z,scale="0.43"):
            board([t], x+s*u, y+s*v, z, 270 if s==1 else 90, scale)
        outside = n in (1,2,3,17)
        holes = {20:[(-214,212,-38,430,-96),(-22,212,90,430,-32)],
                 21:[(-196,178,196,442,-144)],22:[(-120,222,120,398,-24)],
                 23:[(-178,206,178,414,-96)],24:[(-180,200,180,422,-80)]}.get(n,[])
        bands = [(-352,-87),(-87,-80),(-80,80),(80,87),(87,352)]
        base = "tech01_1" if n==4 else "rock1_2" if n==5 else TILE
        for (l,r),tex in zip(bands,[("ground1_6" if outside else STONE),MTRIM,base,MTRIM,("ground1_6" if outside else STONE)]):
            for a,b,c,e in d.minus((l,-112,r,512),[h[:4] for h in holes]):
                block(a,b,-208,c,e,0,d.top(STONE,tex),w)
        for l,a,r,b,z in holes:
            block(l,a,-208,r,b,z,STONE,w)
        if outside:
            grove(out,x,cy,n)
        else:
            for a in (-1,1):
                for v in (80,410):
                    block(a*300-17,v-17,0,a*300+17,v+17,338,STONE)
                    for z in (0,135,308):
                        block(a*300-22,v-22,z,a*300+22,v+22,z+17,TRIM)
                for z in (188,222):
                    out.append(cylinder((x+a*289,cy-312,z),(x+a*289,cy+312,z),12,8,CORR))
        # Narrow thresholds keep the next action out of the current shot.
        if n%8:
            if n not in (1,2):
                for l,r in [(-328,-92),(92,328)]:
                    block(l,496,0,r,512,294,BRICK,w)
                block(-92,496,126,92,512,294,STONE,w)
                if n in (3,4,5,6):
                    for a in (-96,96):
                        block(a-8,482,0,a+8,496,139,PANEL)
                    block(-106,482,126,106,496,140,MFLOOR)
                else:
                    arch(out,x,y+504*s,92,82,38)
                light(x,y+457*s,87,135,BLUE)
            arrows(out,x,y+s*474,0,s)
        elif n!=32:
            sign(">>>  NEXT  >>>" if s==1 else "<<<  NEXT  <<<",0,485,101,"0.64")
            arrows(out,x+112,y+s*400,1,0)
            light(x,y+s*444,108,238,BLUE)
        kiosk(out,n,x,y,s,title,items[0],n in (4,5,8,13,14,15,16,17,18,19,20,21,22,23,24,25,27,30,31))
        if n==1:
            block(-168,465,143,168,477,190,MFLOOR)
            for a in (-155,155):
                block(a-5,465,0,a+5,477,143,CORR)
            sign("THE SPILLWAY   /   1.2",0,461,166,"0.82")
            # A kick off the left wing gains the extra height for the landing.
            block(-109,206,0,-84,402,156,BRICK)
            block(-109,199,0,-84,206,155,TRIM)
            block(-113,196,155,-80,406,164,STONE)
            light(x-41,y+233,72,206,GOLD)
            for v in (222,286,350):
                block(-84,v,20,-82,v+36,138,TRIM)
            block(-84,333,0,112,413,58,STONE)
            block(-84,333,51,112,413,58,TRIM)
            for j in range(3):
                block(-84,413+j*19,0,112,432+j*19,43-j*14,STONE)
            sign("JUMP  /  KICK",0,330,31)
            sign("BYPASS  >",163,334,47,"0.31")
            light(x+10,y+285,108,214,GOLD)
        elif n in (2,3):
            h = 40 if n==2 else 20
            length = 60 if n==2 else 148
            for a in (-92,92):
                block(a-14,236,0,a+14,236+length,119,STONE)
                block(a-10,230,0,a+10,236,119,CORR)
                light(x+a,y+212,14,109,BLUE)
            block(-82,236,h,82,236+length,119,MFLOOR if n==3 else TIMBER)
            for b in (234,234+length):
                block(-113,b,h,113,b+8,h+10,TRIM)
                block(-113,b,112,113,b+8,124,MTRIM)
            sign("DUCK" if n==2 else "CRAWL",0,232,81,"0.78")
            sign("BYPASS  >",156,236,60,"0.34")
            light(x,y+224,51,131,GOLD)
            for b in range(250,236+length,42):
                light(x-60,y+b,10,87,BLUE)
            arrows(out,x,y+388,0,1)
        elif n==4:
            hall(out,x,y)
        elif n==5:
            block(-328,-112,152,328,496,160,CONC)
            for side in (-1,1):
                block(side*230-12,-112,0,side*230+12,496,152,"tech01_1")
                for b in (200,414):
                    block(side*208-10,b,0,side*208+10,b+21,152,CORR)
                    light(x+side*184,y+b,32,86,BLUE)
            block(-126,185,0,126,409,2,d.top(CONC,"wiz1_4"))
            for v in (197,398):
                for a in (-1,1):
                    light(x+a*143,y+v,21,126,"0.18 0.42 0.78")
            for a in (-1,1):
                block(a*147-5,177,142,a*147+5,427,152,CORR)
            for a in (-129,129):
                block(a-3,182,0,a+3,412,3,TRIM)
            for b in (182,412):
                block(-132,b-3,0,132,b+3,3,TRIM)
            sign("LOOK UP",0,448,61)
            ent("func_weapon_grabbable", x-154, y+146, 44, weapon=10, spawnflags=3, angles="0 90 0")
            ent("item_rockets",x-81,y+130,36,spawnflags=d.ITEM_RESTS)
        elif n==6:
            block(-328,-112,157,328,496,173,PANEL)
            for a in (-1,1):
                block(a*161-11,204,0,a*161+11,404,157,CORR)
                light(x+a*124,y+315,58,88,"1 0.26 0.08")
            sign("QUIET   /   MIC ON",0,454,76)
        elif n in (7,8,25,26):
            wheel(out,x-270,cy,122,1,86)
            for a in (-1,1):
                for b in (192,372):
                    out.append(cylinder((x+220*a,y+s*b,0),(x+220*a,y+s*b,208),19,10,CORR))
                    light(x+183*a,y+s*b,97,148,GOLD if n==26 else BLUE)
            block(-257,186,202,257,386,215,PANEL)
            for a in (-1,1):
                for v in range(190,380,29):
                    block(a*220-12,v,215,a*220+12,v+3,253,CORR)
                block(a*220-13,186,251,a*220+13,386,257,TRIM)
            if n in (25,26):
                for j in range(12):
                    angle = j*math.pi/6
                    cx, by = round(138*math.cos(angle)), round(138*math.sin(angle))
                    block(cx-10,288+by,0,cx+10,298+by,2,TRIM)
                light(x,y-254,69,215,GOLD if n==26 else BLUE)
            if n==8:
                for a in (-60,60):
                    block(a-29,240,0,a+29,289,2,MFLOOR)
                    light(x+a,y-267,85,174,GOLD)
        elif n in (9,10,11,13):
            for a in range(-120,121,16):
                block(a-3,370,0,a+3,382,150,CORR)
            for z in (0,144):
                block(-137,354,z,137,391,z+10,MTRIM)
            for a in (-129,129):
                block(a-9,356,0,a+9,388,148,STONE)
                d.torch(x+s*a,y+s*354,90,0,-s,out,sconce=True)
            if n in (10,11):
                for a in (-1,1):
                    block(a*181-20,210,0,a*181+20,389,12,STONE)
                    block(a*181-16,218,12,a*181+16,381,18,TRIM)
            if n==11:
                light(x,y-226,44,214,"0.38 0.11 1")
            if n==13:
                block(-195,143,169,195,394,184,MFLOOR)
                for a in (-180,180):
                    block(a-12,144,0,a+12,168,173,BRICK)
            if n==9:
                block(-60,365,0,60,370,144,PLANK)
            light(x,y+s*316,96,226,"1 0.15 0.04" if n==13 else BLUE)
        elif n==12:
            for a in (-87,87):
                block(a-10,278,0,a+10,366,191,CORR)
            block(-100,272,169,100,372,206,MFLOOR)
            block(-78,270,0,78,374,24,TRIM)
            mw.add({"classname":"func_door","targetname":"spillpress","angle":"-2","dmg":"100",
                    "speed":"230","wait":"1","lip":"2","sounds":"2"},
                   [box(x-74,y-368,92,x+74,y-276,162,PANEL)])
            # Side button can be shot to operate the named door as well.
            mw.add({"classname":"func_button","target":"spillpress","health":"1","angle":"270","wait":"3"},
                   [box(x-112,y-264,40,x-85,y-257,68,"tech01_1")])
            light(x,y-248,86,208,"1 0.25 0.1")
        elif n in (14,15,16,19):
            for a in (-1,1):
                for b in (80,410):
                    block(a*235-10,b,0,a*235+10,b+16,197,TIMBER)
                    out.append(beam((x+a*235,y+s*b,142),(x+a*172,y+s*b,194),11,11,TIMBER))
                block(a*235-11,64,186,a*235+11,432,202,TIMBER)
            for b in range(68,422,34):
                block(-246,b,202,246,b+25,210,PLANK)
            d.torch(x+s*222,y+s*88,64,-s,0,out,sconce=True)
            if n==16:
                block(112,192,0,248,344,28,BRICK)
                block(112,192,28,248,344,38,TRIM)
                block(197,192,38,248,344,328,BRICK)
                d.torch(x+s*197,y+s*268,68,1,0,out,sconce=True)
                light(x+s*172,y+s*268,72,232,GOLD)
            if n==15:
                for a in (-58,0,58):
                    block(a-21,362,0,a+21,378,84,PLANK)
                    block(a-16,358,37,a+16,362,69,MTRIM)
                    block(a-8,356,45,a+8,358,61,TRIM)
                light(x,y-311,81,238,GOLD)
            if n==19:
                block(-126,302,0,126,318,128,PLANK)
                for a in (-126,126):
                    block(a-9,298,0,a+9,322,134,TIMBER)
                block(-135,296,125,135,324,139,TIMBER)
                sign("DRILL",0,296,91)
                light(x,y+350,74,229,BLUE)
        elif n==18:
            for a in (-1,1):
                block(64*a,286,0,252*a,318,183,BRICK)
                lo=(x+min(a*64,0),y+294,1)
                hi=(x+max(a*64,0),y+306,129)
                mw.add({"classname":"func_door","angle":"0" if a==1 else "180","lip":"4","sounds":"2"},
                       [box(*lo,*hi,d.fitted(d.WOODDOOR,(64,128),lo,hi,a==1))])
                d.torch(x+a*98,y+283,94,0,-1,out,sconce=True)
            block(-74,280,129,74,324,183,STONE)
            sign("ORDNANCE",0,276,156)
        elif n==20:
            for b in [(-230,196,-214,446),(-214,196,-22,212),(-214,430,-22,446),(-38,212,-22,430)]:
                block(*b[:2],0,*b[2:],98,CONC)
            block(-214,212,-96,-38,430,84,d.WATER,w)
            for a in (204,438):
                block(-22,a-8,0,90,a+8,45,CONC)
            block(90,194,0,106,446,59,CONC)
            for j in range(6):
                block(112+j*20,224,0,132+j*20,412,90-j*15,MFLOOR)
            for h in range(12,86,12):
                block(-22,222,h,-19,236,h+3,TRIM)
            board(["BREACH"],x-19,y+320,72,0,"0.32")
            light(x-118,y+308,114,252,BLUE)
            light(x+25,y+270,86,215,BLUE)
            sign("OVERLOOK  >>>",166,306,117)
            light(x+186,y+248,123,220,GOLD)
        elif n in (21,22):
            pool(out,x,y+310,1,n==22)
        elif n in (23,24):
            block(-178,206,-96 if n==23 else -80,178,414,-32,d.WATER,w)
            for j in range(5):
                block(86+j*18,310,-80,104+j*18,412,-64+16*j if j<4 else -2,STONE)
            light(x,y+315,87,206,BLUE)
            if n==24:
                block(-248,226,228,248,250,247,MTRIM)
                for a in (-236,236):
                    block(a-8,226,0,a+8,250,228,CORR)
                ent("vr_chain",x,y+238,228,rope_length=208,rope_thickness=2.5,rope_mass=24)
                ent("vr_rope",x+115,y+165,65,target="high",rope_slack=0.01,rope_thickness=2)
                ent("info_notnull",x+115,y+448,65,targetname="high")
                for b in (165,448):
                    block(108,b-6,0,122,b+6,76,TIMBER)
                ent("vr_rope",x-88,y+448,58,target="cut",rope_slack=0.01,rope_thickness=2)
                ent("info_notnull",x+88,y+448,58,targetname="cut")
                for a in (-88,88):
                    block(a-6,442,0,a+6,454,74,TIMBER)
        elif n in (27,28,29):
            for j in range(24):
                def rim(k):
                    a=k*math.pi/12
                    return (x+round(145*math.cos(a)),cy-90+round(145*math.sin(a)),1)
                out.append(beam(rim(j),rim(j+1),12,2,MTRIM))
            for a in (-1,1):
                d.torch(x+a*273,cy,96,-a,0,out,sconce=True)
            wheel(out,x+270,cy-125,124,-1,88)
        elif n==30:
            for b in [(-64,200,-48,392),(48,200,64,392),(-48,200,48,216),(-48,376,48,392),(-48,288,48,304)]:
                block(*b[:2],0,*b[2:],56,CONC)
            block(-48,304,0,48,376,32,"*lava1",w)
            block(-48,216,0,48,288,48,d.WATER,w)
            for b,col in [(340,"1 0.22 0.06"),(252,BLUE)]:
                light(x,y-b,86,185,col)
            for j in range(3):
                block(64+j*20,243,0,84+j*20,352,36-12*j,MFLOOR)
        elif n==31:
            block(-216,273,0,216,286,184,CONC)
            for a in (-1,1):
                block(a*211-11,264,0,a*211+11,294,194,STONE)
            sign("BREACH",0,269,114)
            light(x,y-322,96,331,"0.6 0.15 1")
        elif n==32:
            arch(out,x,y-360,76,80,38)
            for u in (-48,0,48):
                light(x+u,y-336,76,216,"0.58 0.18 1")
            for a in (-190,190):
                out.append(cylinder((x+a,y-384,0),(x+a,y-384,224),32,12,STONE))
                for z in (0,145,219):
                    out.append(cylinder((x+a,y-384,z),(x+a,y-384,z+14),39,12,TRIM))
                light(x+a,y-342,110,245,"0.51 0.12 1")
            block(-70,371,0,70,380,124,"*teleport")
            mw.add({"classname":"trigger_teleport","target":"loop"},
                   [box(x-60,y-365,0,x+60,y-344,116,"trigger")])
            sign("THE SPILLWAY  /  1.2",0,325,192,"0.61")
    ent("info_teleport_destination",-1056,-2384,26,angle=90,targetname="loop")
    ent("info_player_start",-1056,-2384,26,angle=90)
    for x in (-1130,-991,-934):
        ent("info_player_coop",x,-2384,26,angle=90)


if __name__ == "__main__":
    d.main("vrspillway",build,dict(d.WORLD_KEYS,message="The Spillway",_vr_debris="0",light="16",
                                  wad=";".join(d.WADS+["quakevr/wads/qvr_hubpine.wad","quakevr/wads/qvr_hubground.wad",
                                                       "quakevr/wads/qvr_spillway.wad"]),
                                  _sunlight="205",_sunlight2="207",_sunlight_mangle="306 -58 0",
                                  _vr_skyhole_gain="2.45"))
