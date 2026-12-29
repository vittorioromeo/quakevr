"""Negative compile tests for both VR move codecs. Windows clang-cl.
Run python Misc/quakevr/compile_db.py first. Inputs go through stdin, no source edits.
"""

import json
from pathlib import Path
import subprocess

ROOT = Path(__file__).resolve().parents[2]
VR = ROOT / "Quake" / "vr"


def source(name):
    return (VR / name).read_text(encoding="utf-8")


def mutate(text, before, after):
    if text.count(before) != 1:
        raise SystemExit(f"Expected exactly one mutation site for {before!r}")
    return text.replace(before, after)


def main():
    db = json.loads((ROOT / "compile_commands.json").read_text(encoding="utf-8"))

    def check(unit, text, expect=""):
        entry = next(row for row in db if Path(row["file"]) == VR / unit)
        # Reuse the standalone TU's definitions and search paths only.
        flags, sep, _ = entry["command"].partition(" /Fo")
        if not sep or "clang-cl" not in flags.lower():
            raise SystemExit("Expected the clang-cl database from Misc/quakevr/compile_db.py")
        result = subprocess.run(flags + f' -I"{VR}" -fsyntax-only /TP -', cwd=entry["directory"],
                                input=text, capture_output=True, encoding="utf-8", errors="replace")
        if (expect and (not result.returncode or expect not in result.stderr)) or (not expect and result.returncode):
            raise SystemExit(f"{unit}: expected {expect or 'successful compile'}\n{result.stderr[:1000]}")
        print(f"PASS {unit}: {expect or 'control compiled'}")

    raw, delta = "vr_move.cpp", "vr_netmove_codec.cpp"
    for unit in (raw, delta):
        check(unit, source(unit))
    for member in ("pressHand{-1};", "size16{16};"):
        header = mutate(source("vr_move.hpp"), member, member + " bool unexpected;")
        check(raw, mutate(source("vr_move_fields.hpp"), '#include "vr_move.hpp"', header), "binds to")
    for unit, omissions, error in (
        (raw, ("word(m.pressHand);", "byteValue(m.armStroke);", "byteValue(l.size16);"), "raw move codec missed"),
        (delta, ("v.integer(r.pressButton);", "v.integer(r.armStroke);", "v.integer(lamp.size16);"), "visitMove missed"),
    ):
        for omission in omissions:
            check(unit, mutate(source(unit), omission, ""), error)


if __name__ == "__main__":
    main()
