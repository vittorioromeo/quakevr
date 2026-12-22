"""agcam_strip.py <tree name> <scene> <out.png> [--yaws 0,-90] [--from 120] [--n 10] [--every 7] [--pre "<commands>"]
        [--ent 0 | --ent=-1,-2] [--dist 110] [--height 14] [--look 8] [--crop 330x400] [--cols 0] [--arm "<command>"] [--scale 1]

Strips of an armed humanoid's motion from any side (ogrearmed): runs the scene (quakevr/scenarios/<scene>.txt) hidden in
the kit's runner (run.sh, flat-screen, 72 fixed frames a second), waits --from frames, runs --pre, then takes --n
pictures every --every frames with vr_agcam's camera round the humanoid, from each of --yaws (0 its front, 90 its left,
-90 its right) in turn, and lays them out: a row a side, time left to right. --arm: a command run right before the
first picture (an attack begun). --trim 18: of the --n moments taken, 18 from where something moves. Prints the log's
errors.
"""
import argparse
import os
import re
import subprocess
import sys

from PIL import Image, ImageChops, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.normpath(os.path.join(HERE, '..', '..'))
KIT = 'C:/OHWorkspace/qvr-kit'
BASH = 'C:/Program Files/Git/bin/bash.exe'


def moving(names, per, keep):
    """The pictures (`per` a moment) of the `keep` moments from the last one like the first, and how many moments."""
    small = [Image.open(os.path.join(TREE, 'quakevr', 'screenshots', n)).convert('L').resize((96, 54))
             for n in names[per - 1::per]]
    first = next((i for i, m in enumerate(small)
                  if sum(1 for v in ImageChops.difference(m, small[0]).tobytes() if v > 40) > 150), 1)
    first = max(0, min(first - 1, len(small) - keep))
    return names[first * per:(first + keep) * per], min(keep, len(small))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('name')
    ap.add_argument('scene')
    ap.add_argument('out')
    ap.add_argument('--yaws', default='0,-90')
    ap.add_argument('--from', dest='start', type=int, default=120)
    ap.add_argument('--n', type=int, default=10)
    ap.add_argument('--every', type=int, default=7)
    ap.add_argument('--pre', default='')
    ap.add_argument('--arm', default='')
    ap.add_argument('--ent', default='0')  # (several: each a sheet's rows)
    ap.add_argument('--dist', type=float, default=110)
    ap.add_argument('--height', type=float, default=14)
    ap.add_argument('--look', type=float, default=8)
    ap.add_argument('--crop', default='330x400')
    ap.add_argument('--cols', type=int, default=0)
    ap.add_argument('--filter', default='')
    ap.add_argument('--trim', type=int, default=0)  # (of the --n taken, this many from the first that moves on)
    ap.add_argument('--scale', type=float, default=1)
    a = ap.parse_args()
    yaws = [float(y) for y in a.yaws.split(',')]
    # (viewsize 120, not 130: at 130 a screenshot is drawn again after the frame, armed humanoids by their .mdl's arms)
    cmds = ['vr_scenario_hint_time 0', 'crosshair 0', 'vr_scenario ' + a.scene, 'wait%d' % a.start, 'viewsize 120', 'vr_agcam 1',
            'vr_agcam_dist %g' % a.dist, 'vr_agcam_height %g' % a.height, 'vr_agcam_look %g' % a.look,
            'cl_drawviewmodel 0', 'r_drawviewmodel 0', 'scr_showfps 0']
    if a.pre:
        cmds.append(a.pre)
    ents = a.ent.split(',')
    cmds.append('vr_agcam_yaw %g' % yaws[0])
    cmds.append('wait2')
    if a.arm:
        cmds.append(a.arm)
    views = [(e, y) for e in ents for y in yaws]
    left = a.every - len(views)
    for _ in range(a.n):
        for e, y in views:
            cmds += ['vr_agcam_ent ' + e, 'vr_agcam_yaw %g' % y, 'wait1', 'screenshot']
        if left > 0:
            cmds.append('wait%d' % left)
    cmds.append('quit')
    pat = 'Wrote screenshots|rror|SCN|WARNING' + ('|' + a.filter if a.filter else '')
    r = subprocess.run([BASH, KIT + '/run.sh', a.name, '-Clean', '-ExtraArgs', '-flatscreenmode', '-Timeout', '150', '-Script',
                        ';'.join(cmds), '-Filter', pat], capture_output=True, text=True, errors='replace', stdin=subprocess.DEVNULL)
    names = re.findall(r'Wrote screenshots/(\S+?\.(?:png|tga|jpg))', r.stdout)
    for line in r.stdout.splitlines():
        if 'Wrote screenshots' not in line and line.strip():
            print(line[:220])
    if not names:
        print('no pictures', r.stderr[-600:])
        sys.exit(1)
    cw, ch = (int(v) for v in a.crop.split('x'))
    if a.trim:
        names, a.n = moving(names, len(views), a.trim)
    cols = a.cols or a.n
    blocks = (a.n + cols - 1) // cols
    # (one moment of several humanoids: a column each, its sides under one another)
    still = a.n == 1 and len(ents) > 1
    size = (len(ents), len(yaws)) if still else (cols, blocks * len(views))
    sheet = Image.new('RGB', (size[0] * cw, size[1] * ch), (30, 30, 30))
    d = ImageDraw.Draw(sheet)
    for i, n in enumerate(names):
        img = Image.open(os.path.join(TREE, 'quakevr', 'screenshots', n)).convert('RGB')
        s = 540 / img.height
        if abs(s - 1) > 0.01:
            img = img.resize((round(img.width * s), 540))
        x0, y0 = (img.width - cw) // 2, (img.height - ch) // 2
        k, row = divmod(i, len(views))
        cell = divmod(i, len(yaws)) if still else (k % cols, k // cols * len(views) + row)
        at = (cell[0] * cw, cell[1] * ch)
        sheet.paste(img.crop((x0, y0, x0 + cw, y0 + ch)), at)
        if row == 0 and not still:
            d.text((at[0] + 4, at[1] + 3), '%.2f s' % (k * a.every / 72), fill=(255, 255, 80))
    if a.scale != 1:
        sheet = sheet.resize((round(sheet.width * a.scale), round(sheet.height * a.scale)), Image.LANCZOS)
    os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
    sheet.save(a.out)
    print('wrote', a.out, sheet.size)


main()
