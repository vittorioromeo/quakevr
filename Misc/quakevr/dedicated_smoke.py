"""Exercise dedicated initialization, command dispatch and shutdown without shipping game data."""
from pathlib import Path
import os
import re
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
        required = (b"vr_cache_info", b"vr_geomod_dump", b"vr_geomodx_dump", b"vr_scenario")
        commands = b"wait\n" + b"".join(b"cmdlist " + name + b"\n" for name in required)
        if "--contacts" in sys.argv:
            commands += b"vr_contact_test\n"
        commands += b"vr_rope_info\necho dedicated_smoke_ok\nquit\n"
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
        if b"climbable ropes: 0 on the server, 0 on the client" not in log or b"rope_info: done" not in log:
            raise SystemExit(f"Rope diagnostics failed without a client view: {log[-900:]!r}")
        if "--contacts" in sys.argv and not re.search(rb"contacts: [1-9]\d* passed, 0 failed", log):
            raise SystemExit(f"Contact regression failed:\n{log[-1800:]!r}")
        listed = {line.strip() for line in log.splitlines()}
        missing = [name.decode() for name in required if name not in listed]
        if missing:
            raise SystemExit(f"Missing dedicated commands: {missing}\n{log[-900:]!r}")
        print("PASS dedicated server registered commands and exited cleanly")


if __name__ == "__main__":
    main(sys.argv[1])
