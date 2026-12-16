"""Exercise dedicated initialization, command dispatch and shutdown without shipping game data."""
from pathlib import Path
import os
import subprocess
import struct
import sys
import tempfile


def main(executable):
    with tempfile.TemporaryDirectory() as tmp:
        base = Path(tmp)
        assets = base / "id1"
        assets.mkdir()
        # A valid minimal pack with a synthetic palette. No map or game assets.
        palette = bytes(range(256)) * 3
        directory = struct.pack("<56sii", b"gfx/palette.lmp", 12, len(palette))
        commands = b"wait\necho dedicated_smoke_ok\nquit\n"
        directory += struct.pack("<56sii", b"server.cfg", 12 + len(palette), len(commands))
        header = struct.pack("<4sii", b"PACK", 12 + len(palette) + len(commands), len(directory))
        (assets / "pak0.pak").write_bytes(header + palette + commands + directory)
        result = subprocess.run(
            [str(Path(executable).resolve()), "-basedir", tmp, "-dedicated", "4", "-nostartmap",
             "-loopbackonly", "-noaddons", "-noconfigwrite", "-condebug"],
            cwd=base, env=dict(os.environ, QVR_TEST_HIDDEN="1"), capture_output=True, timeout=45)
        log = result.stdout + result.stderr
        for trace in base.rglob("*.log"):
            log += trace.read_bytes()
        if result.returncode or b'dedicated_smoke_ok' not in log:
            raise SystemExit(f"Dedicated smoke failed ({result.returncode}):\n{log[-1800:]!r}")
        print("PASS dedicated server reached the command loop and exited cleanly")


if __name__ == "__main__":
    main(sys.argv[1])
