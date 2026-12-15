"""Prevent expansions of the frozen seat and cross-side inventories in review."""
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]


def limits(text, symbols):
    result = {}
    for line in text.splitlines():
        if line.startswith("#") or not line.strip():
            continue
        key, value = (line, 1) if symbols else line.rsplit(" ", 1)
        if key in result or int(value) <= 0:
            raise ValueError(f"Invalid ceiling for {key}")
        result[key] = int(value)
    return result


def main(base):
    bad = []
    for name in ("seat_state_legacy.txt", "boundary_symbols.txt"):
        path = "Misc/quakevr/" + name
        before = subprocess.check_output(["git", "show", f"{base}:{path}"], cwd=ROOT, encoding="utf-8")
        old = limits(before, name.startswith("boundary"))
        new = limits((ROOT / path).read_text(encoding="utf-8"), name.startswith("boundary"))
        for key, count in new.items():
            if count > old.get(key, 0):
                bad.append(f"{key}: {old.get(key, 0)} -> {count}")
    if bad:
        raise SystemExit("Expanded legacy state or symbol inventory:\n" + "\n".join(bad))
    print("No legacy state or cross-side symbol ceilings increased")


if __name__ == "__main__":
    main(sys.argv[1])
