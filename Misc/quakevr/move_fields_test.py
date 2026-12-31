"""Positive and negative compile tests for both VR move codecs on Windows clang-cl.
Run python Misc/quakevr/compile_db.py first. Only temporary copies are modified.
"""

import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[2]
VR = ROOT / "Quake" / "vr"


def source(name):
    return (VR / name).read_text(encoding="utf-8")


def mutate(text, before, after):
    if text.count(before) != 1:
        raise SystemExit(f"Expected exactly one mutation site for {before!r}")
    return text.replace(before, after)


def run(directory):
    db = json.loads((ROOT / "compile_commands.json").read_text(encoding="utf-8"))
    # Both codecs must include the same mutated vr_move.hpp, even through
    # another header. Leave all unrelated includes on the normal search path.
    (directory / "vr_move_fields.hpp").write_text(source("vr_move_fields.hpp"), encoding="utf-8")

    def check(unit, label, fallback, expect="", code=None, move=None, wire=None):
        entry = next(row for row in db if Path(row["file"]) == VR / unit)
        flags, sep, _ = entry["command"].partition(" /Fo")
        if not sep or "clang-cl" not in flags.lower():
            raise SystemExit("Expected the clang-cl database from Misc/quakevr/compile_db.py")
        (directory / "vr_move.hpp").write_text(move or source("vr_move.hpp"), encoding="utf-8")
        (directory / "vr_netmove.hpp").write_text(wire or source("vr_netmove.hpp"), encoding="utf-8")
        (directory / unit).write_text(code or source(unit), encoding="utf-8")
        if fallback:
            flags += " /DZA_PRIV_RFL_FORCE_FALLBACK"
        result = subprocess.run(flags + f' -I"{VR}" -fsyntax-only /TP "{directory / unit}"', cwd=entry["directory"],
                                capture_output=True, encoding="utf-8", errors="replace")
        case = f"{unit} {'fallback' if fallback else 'native'} {label}"
        if (expect and (not result.returncode or expect not in result.stderr)) or (not expect and result.returncode):
            raise SystemExit(f"{case}: expected {expect or 'successful compile'}\n{result.stderr[:1200]}")
        print(f"PASS {case}")

    for unit, omissions, skip, error in (
        ("vr_move.cpp", ("word(m.pressHand);", "byteValue(m.armStroke);", "byteValue(l.size16);"),
         ("for (auto& x : m.ammoPouch)", "for (auto& x : m.ammoPouch) if (&x != &m.ammoPouch[2])"),
         "raw move codec missed"),
        ("vr_netmove_codec.cpp", ("v.integer(r.pressButton);", "v.integer(r.armStroke);", "v.integer(lamp.size16);"),
         ("v.abs(box[i], posScale);", "if (i != 2) v.abs(box[i], posScale);"),
         "visitMove missed"),
    ):
        for fallback in (False, True):
            check(unit, "control", fallback)
            for member in ("pressHand{-1};", "size16{16};"):
                header = mutate(source("vr_move.hpp"), member, member + " bool unexpected{};")
                check(unit, "extra field after " + member, fallback, error, move=header)
            if unit == "vr_netmove_codec.cpp":
                header = mutate(source("vr_netmove.hpp"), "VrMove    vr;", "VrMove vr; bool unexpected{};")
                check(unit, "extra WireMove field", fallback, error, wire=header)
            for omission in omissions:
                check(unit, "missing " + omission, fallback, error, code=mutate(source(unit), omission, ""))
            check(unit, "skipped array element", fallback, error, code=mutate(source(unit), *skip))


if __name__ == "__main__":
    with TemporaryDirectory() as tmp:
        run(Path(tmp))
