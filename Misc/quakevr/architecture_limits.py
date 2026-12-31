"""Prevent expansions of the frozen seat and cross-side inventories in review."""
from pathlib import Path
import re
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


def review_keys(text):
    return {row.split()[0] for row in text.splitlines() if row.strip() and not row.startswith("#")}


def interactive_modules(text):
    return {unit for row in text.splitlines() if row.split()[:2] == ["server", "interactive"]
            for unit in row.split()[2:]}


def main(base):
    bad = []
    # Only existing fixed pools may opt out of the default inline seat budget.
    # Compare literal limits as well as file names, so changing a limit is visible.
    def overrides(revision):
        command = ["git", "grep", "-n", "-w", "seatInlineBytes"]
        if revision:
            command.append(revision)
        command += ["--", "Quake/vr", ":!Quake/vr/vr_seat.hpp"]
        result = subprocess.run(command, cwd=ROOT, capture_output=True, encoding="utf-8")
        if result.returncode not in (0, 1):
            raise SystemExit(result.stderr)
        entries = {}
        for line in result.stdout.splitlines():
            file, _, declaration = line.removeprefix(revision + ":").split(":", 2)
            # A base that slipped in with more than a literal counts as the number it starts with (none: 0), so the
            # commit that mends it can pass and the rest of the sum is never taken as allowed.
            limit = re.search(r"\bseatInlineBytes\s*=\s*(\d+)" + ("" if revision else r"\s*;"), declaration)
            if revision and not limit:
                continue
            if not limit or file in entries:
                raise SystemExit(f"{file}: use a single literal inline limit")
            entries[file] = int(limit[1])
        return entries

    old_inline = overrides(base)
    for file, size in overrides("").items():
        if size > old_inline.get(file, 0):
            bad.append(f"{file}: increased seat inline storage to {size}")
    registry = "Quake/vr/engine_modules.txt"
    previous = subprocess.run(["git", "show", f"{base}:{registry}"], cwd=ROOT, capture_output=True, encoding="utf-8")
    if previous.returncode == 0:
        current = mixed((ROOT / registry).read_text(encoding="utf-8"))
        bad.extend("New mixed C source: " + name for name in sorted(current - mixed(previous.stdout)))
    # Client calls into simulation or the mixed host are a separate inventory.
    # An initial snapshot is necessary when introducing the reverse check.
    for path, keys in (("Misc/quakevr/client_imports.txt", review_keys),
                       ("Misc/quakevr/seat_local_reviewed.txt", review_keys),
                       ("Quake/vr/modules.txt", interactive_modules)):
        if not subprocess.check_output(["git", "ls-tree", "--name-only", base, "--", path], cwd=ROOT):
            continue
        before = subprocess.check_output(["git", "show", f"{base}:{path}"], cwd=ROOT, encoding="utf-8")
        new_keys = keys((ROOT / path).read_text(encoding="utf-8")) - keys(before)
        bad.extend(f"{path}: new exception {name}" for name in sorted(new_keys))
    # Reviewed storage replaces legacy globals as the migration proceeds.
    # Require a matching reduction for growth, with the six existing C ABI
    # definitions newly visible to the scanner counted from their first review.
    path = "Misc/quakevr/seat_state_allowlist.txt"
    previous = subprocess.check_output(["git", "show", f"{base}:{path}"], cwd=ROOT, encoding="utf-8")
    current = (ROOT / path).read_text(encoding="utf-8")
    legacy = "Misc/quakevr/seat_state_legacy.txt"
    old_keys = review_keys(subprocess.check_output(["git", "show", f"{base}:{legacy}"], cwd=ROOT, encoding="utf-8"))
    removed = old_keys - review_keys((ROOT / legacy).read_text(encoding="utf-8"))
    removed = {key for key in removed if "|@" not in key and not key.startswith("reviewed:")}
    additions = review_keys(current) - review_keys(previous)
    if " CLinkage " not in previous:
        additions -= {line.split()[0] for line in current.splitlines() if " CLinkage " in line}
    if len(additions) > len(removed):
        bad.append(f"{path}: {len(additions)} new reviews but only {len(removed)} retired globals")
    for name in ("seat_state_legacy.txt", "native_state.txt", "dedicated_symbols.txt"):
        path = "Misc/quakevr/" + name
        symbols = name.endswith("_symbols.txt")
        new = limits((ROOT / path).read_text(encoding="utf-8"), symbols)
        if name in ("dedicated_symbols.txt", "native_state.txt") and not subprocess.check_output(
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
