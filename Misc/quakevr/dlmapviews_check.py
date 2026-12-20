"""dlmapviews_test.sh: two seats' tiles (one over the other) in a folder's three shots, by name: no lights, the lights by the
loop, the lights with vr_gl_world_dlmap 1. Each seat's tile must change with the lights and be the loop's with the texture."""
from pathlib import Path
import sys

from PIL import Image, ImageChops, ImageStat

shots = [Image.open(f).convert("RGB") for f in sorted(Path(sys.argv[1]).glob("*.png"))]
assert len(shots) == 3, f"{len(shots)} shots"
w, h = shots[0].size


def tile(shot, seat):
    # (the middle of the tile: not the visor's corners)
    top = seat * h // 2
    return shots[shot].crop((w // 6, top + h // 16, w * 5 // 6, top + h * 7 // 16))


def apart(a, b):
    return sum(ImageStat.Stat(ImageChops.difference(a, b)).mean) / 3


for seat in range(2):
    none, loop, texture = (tile(shot, seat) for shot in range(3))
    lit, off = apart(none, loop), apart(loop, texture)
    print(f"seat {seat + 1}: {'ok' if lit > 10 and off < lit / 5 else 'WRONG'} (the light changes the picture by {lit:.1f}, "
          f"the texture's differs from the loop's by {off:.1f}, of 255)")
