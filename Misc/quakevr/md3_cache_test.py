"""Load and reload a two-surface MD3 with guarded hunk allocations."""
from contextlib import ExitStack
import os
from pathlib import Path
from struct import pack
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
        face = pack("<3i", 0, 1, 2)
        uv = pack("<6f", 0, 0, 1, 0, 0, 1)
        poses = b"".join(pack("<3h2B", x * 64, y * 64, (z + f) * 64, 0, 0)
                         for f in range(2) for x, y in ((0, 0), (8, 0), (0, 8)))
        surfaces += pack("<4s64s10i", b"IDP3", f"qvr_part{z}".encode(), 0, 2, 0, 3, 1,
                         108, 120, 120, 144, 144 + len(poses)) + face + uv + poses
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
        script = ("volume 0;bgmvolume 0;r_enhancedmodels 1;map vrtesthall;wait45;developer 1;"
                  + show * 2 + "echo MD3DONE;quit")
        output = qvrtest.run_sh(agent, ["-ExtraArgs", "-flatscreenmode -noudp", "-Script", script,
                                       "-Timeout", "150", "-QuitOn", "MD3DONE",
                                       "-Filter", f"{name}.mdl|MD3DONE|Host_Error|Sys_Error"],
                                timeout=180, env=dict(os.environ, QVR_MEMGUARD="1"))
    if ("MD3DONE" not in output or "Host_Error" in output or "Sys_Error" in output
            or output.count(f"{name}.mdl in front") != 2
            or output.count(f"{name}.mdl: MD3 2 surfaces, 2 frames") < 2):
        raise SystemExit("md3_cache_test failed\n" + output)
    print("md3_cache_test: guarded preview and reload passed")


if __name__ == "__main__":
    main(sys.argv[1])
