"""One-shot beta 10 announcement set. Reuses the yard's assets and compiler.
Run python Misc/quakevr/make_vrreveal_map.py --compile with the yard WADs installed.
"""
import make_vrdestruct_map as yard
from make_vrdestruct_map import box, ent, board, mw


def build():
    out = mw.world
    out.append(box(-384, -320, -144, 384, 416, 0, yard.top(yard.DIRT, yard.GRASS)))
    out.append(box(-384, -320, 384, 384, 416, 400, yard.SKY))
    for x, y, u, v in ((-400, -320, -384, 416), (384, -320, 400, 416),
                       (-400, -336, 400, -320), (-400, 416, 400, 432)):
        out.append(box(x, y, -144, u, v, 400, yard.SKY))
    yard.RND.seed(34)
    rocks = mw.detail("outcrop")
    for x, y, r, h in ((-244, 146, 104, 120), (-162, 104, 58, 60), (256, 200, 106, 98),
                        (180, 122, 70, 56), (-280, -12, 72, 50), (255, -58, 52, 48)):
        yard.boulder(x, y, r, h, rocks)
    # A thin, real world brush. The shallow raised sill catches props at the bottom of the shot.
    wall = mw.detail("brickwork")
    front = -36
    wall.append(box(-88, front, 0, 88, front + 8, 96, yard.BRICK))
    for x in (-104, 88):
        wall.append(box(x, front - 6, 0, x + 16, front + 16, 100, yard.STONE))
        wall.append(box(x - 2, front - 8, 100, x + 18, front + 18, 106, yard.TRIM))
    wall.append(box(-88, front - 34, 0, 88, front, 24, yard.STONE))
    wall.append(box(-88, front - 36, 24, 88, front, 28, yard.TRIM))
    wall.append(box(-88, front - 36, 28, 88, front - 31, 33, yard.TRIM))
    # A dark backboard keeps small world text readable against the bright sky.
    sign = mw.detail("backboard")
    sign.append(box(-99, 168, 0, 99, 176, 90, yard.MFLOOR))
    for x in (-104, 99):
        sign.append(box(x, 166, 0, x + 5, 178, 92, yard.MTRIM))
    for z in (0, 86):
        sign.append(box(-99, 166, z, 99, 178, z + 4, yard.MTRIM))
    board(["Quake VR: UNLEASHED"], 0, 165, 77, 270, "1.1")
    board(["v1.2.0 beta 10 is out!"], 0, 165, 57, 270, "0.91")
    board(["Send me your feedback!", "Link in description."], 0, 165, 34, 270, "0.9")
    yard.table(21, -178, 45, -150, 32, mw.detail("bench"))
    ent("vr_debris_piece", 30, -158, 33.25, model="progs/vr_dynamite.mdl", angles="0 90 90")
    ent("info_player_start", 0, -180, 36, angle=90)
    yard.light(0, -128, 132, 112, yard.WARM)
    yard.turn()


if __name__ == "__main__":
    yard.main("vrreveal", build, dict(yard.WORLD_KEYS, message="The Reveal", sounds="0", _vr_debris="0"))
