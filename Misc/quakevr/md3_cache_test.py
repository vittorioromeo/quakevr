"""Load and reload a two-surface MD3 with guarded hunk allocations."""
from contextlib import ExitStack
import os
from pathlib import Path
from struct import pack, unpack
import sys
import tempfile

import qvrtest


def mdl():
    # The companion MDL is usable on its own if enhanced models are disabled.
    header = pack("<4si10f8if", b"IDPO", 6, 1, 1, 1, 0, 0, 0, 12, 0, 0, 0,
                  1, 8, 8, 3, 1, 1, 0, 0, 1)
    skin = pack("<i", 0) + bytes([4] * 64)
    uv = pack("<9i", 0, 0, 0, 0, 7, 0, 0, 0, 7)
    face = pack("<4i", 1, 0, 1, 2)
    frame = pack("<i8B16s12B", 0, 0, 0, 0, 0, 8, 8, 0, 0, b"idle",
                 0, 0, 0, 0, 8, 0, 0, 0, 0, 8, 0, 0)
    return header + skin + uv + face + frame


def md3():
    surfaces = bytearray()
    for z in (0, 4):
        # Skip an interior vertex on the first surface. The next surface starts at packed index 3.
        face = pack("<3i", 0, 2, 3) if z == 0 else pack("<3i", 0, 1, 2)
        points = [(0, 0), (8, 0), (0, 8)]
        if z == 0:
            points.insert(1, (8, 8))
        uv = b"".join(pack("<2f", x / 8, y / 8) for x, y in points)
        poses = b"".join(pack("<3h2B", x * 64, y * 64, (z + f) * 64, 0, 0)
                         for f in range(2) for x, y in points)
        pose_start = 120 + len(uv)
        surfaces += pack("<4s64s10i", b"IDP3", f"qvr_part{z}".encode(), 0, 2, 0, len(points), 1,
                         108, 120, 120, pose_start, pose_start + len(poses)) + face + uv + poses
    frames = pack("<10f16s", 0, 0, 0, 8, 8, 5, 0, 0, 0, 14, b"idle") * 2
    ofs = 108 + len(frames)
    return pack("<4si64s9i", b"IDP3", 15, b"cache", 0, 2, 0, 2, 0, 108, ofs, ofs,
                ofs + len(surfaces)) + frames + surfaces


def main(agent):
    folder = Path(__file__).resolve().parents[2] / "quakevr" / "progs"
    with tempfile.NamedTemporaryFile(dir=folder, prefix="cache_", suffix=".mdl", delete=False) as base:
        path = Path(base.name)
        name = path.stem
    with ExitStack() as cleanup:
        cleanup.callback(path.unlink)
        path.write_bytes(mdl())
        with path.with_suffix(".md3").open("xb") as mesh:
            cleanup.callback(path.with_suffix('.md3').unlink)
            mesh.write(md3())
        show = f"vr_model_show {name};wait30;vr_model_show;wait5;"
        indices = Path(cleanup.enter_context(tempfile.TemporaryDirectory())) / "indices.bin"
        dump = f'vr_dump buffer "progs/{name}.mdl indices" 0 "{indices.as_posix()}";'
        script = ("volume 0;bgmvolume 0;r_enhancedmodels 1;r_alias_pool 0;map vrtesthall;wait45;developer 1;"
                  + show + dump + show + "echo MD3DONE;quit")
        output = qvrtest.run_sh(agent, ["-Draw", "-ExtraArgs", "-flatscreenmode -noudp", "-Script", script,
                                       "-Timeout", "150", "-QuitOn", "MD3DONE",
                                       "-Filter", f"{name}|MD3DONE|Host_Error|Sys_Error|vr_dump: FAIL"],
                                timeout=180, env=dict(os.environ, QVR_MEMGUARD="1"))
        if not indices.is_file():
            raise SystemExit("MD3 index buffer was not captured\n" + output)
        actual = unpack("<6H", indices.read_bytes())
        if actual != tuple(range(6)):
            raise SystemExit(f"MD3 compacted surface indices {actual}, expected 0 to 5")
    if ("MD3DONE" not in output or "Host_Error" in output or "Sys_Error" in output
            or output.count(f"{name}.mdl in front") != 2
            or output.count(f"{name}.mdl: MD3 2 surfaces, 2 frames") < 2):
        raise SystemExit("md3_cache_test failed\n" + output)
    print("md3_cache_test: compacted surface indices, guarded preview and reload passed")


if __name__ == "__main__":
    main(sys.argv[1])
