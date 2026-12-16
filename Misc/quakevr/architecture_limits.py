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
        if symbols:
            # Interactive-only imports are a narrower allowance. They may never return on dedicated.
            key = line.removeprefix("interactive ")
            value = 1 if key != line else 2
        else:
            key, value = line.rsplit(" ", 1)
        if key in result or int(value) <= 0:
            raise ValueError(f"Invalid ceiling for {key}")
        result[key] = int(value)
    return result


def mixed(text):
    return {name for row in text.splitlines() if row.split()[:1] == ["mixed"] for name in row.split()[1:]}


def main(base):
    bad = []
    registry = "Quake/vr/engine_modules.txt"
    previous = subprocess.run(["git", "show", f"{base}:{registry}"], cwd=ROOT, capture_output=True, encoding="utf-8")
    if previous.returncode == 0:
        current = mixed((ROOT / registry).read_text(encoding="utf-8"))
        bad.extend("New mixed C source: " + name for name in sorted(current - mixed(previous.stdout)))
    for name in ("seat_state_legacy.txt", "boundary_symbols.txt", "dedicated_symbols.txt"):
        path = "Misc/quakevr/" + name
        symbols = name.endswith("_symbols.txt")
        new = limits((ROOT / path).read_text(encoding="utf-8"), symbols)
        if name == "dedicated_symbols.txt" and not subprocess.check_output(
                ["git", "ls-tree", "--name-only", base, "--", path], cwd=ROOT):
            continue  # First introduction of this inventory.
        before = subprocess.check_output(["git", "show", f"{base}:{path}"], cwd=ROOT, encoding="utf-8")
        old = limits(before, symbols)
        for key, count in new.items():
            if count > old.get(key, 0):
                bad.append(f"{key}: {old.get(key, 0)} -> {count}")
    if bad:
        raise SystemExit("Expanded legacy state or symbol inventory:\n" + "\n".join(bad))
    print("No legacy state or cross-side symbol ceilings increased")


if __name__ == "__main__":
    main(sys.argv[1])
