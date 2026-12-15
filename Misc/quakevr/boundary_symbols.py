"""Check actual Windows object dependencies, including undeclared extern calls.
Run on the non-LTO Ninja dev build. Only objects in the active graph participate.
"""
from pathlib import Path
import argparse
import re
import shutil
import subprocess

ROOT = Path(__file__).resolve().parents[2]


def symbols(build, ninja, side, nm):
    files = re.findall(r"^build (CMakeFiles/qvr_" + side + r"\.dir/[^:\n]+\.obj):", ninja, re.M)
    if not files:
        raise SystemExit(f"No {side} objects in {build}")
    defined, imported = set(), set()
    for i in range(0, len(files), 64):
        out = subprocess.check_output([nm, "--extern-only", "--format=posix", *files[i:i + 64]],
                                      cwd=build, encoding="utf-8", errors="replace")
        for row in out.splitlines():
            cols = row.split()
            if len(cols) >= 2 and cols[1] in ("U", "D", "B", "T", "R"):
                (imported if cols[1] == "U" else defined).add(cols[0])
    if not defined or not imported:
        raise SystemExit(f"Empty {side} symbol table")
    return defined, imported


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build", type=Path, default=ROOT / "build/win-release")
    parser.add_argument("--nm", default=shutil.which("llvm-nm"))
    parser.add_argument("--tighten", action="store_true", help="Remove obsolete entries after a complete development build")
    args = parser.parse_args()
    ninja = (args.build / "build.ninja").read_text(encoding="utf-8").replace("\\", "/")
    nm = args.nm
    if not nm:
        cached = re.search(r"^CMAKE_NM:\w+=(.+)$", (args.build / "CMakeCache.txt").read_text(), re.M)
        if not cached or not Path(cached[1]).is_file():
            parser.error("Pass --nm path/to/llvm-nm")
        nm = Path(cached[1])
    client, _ = symbols(args.build, ninja, "client", nm)
    server, calls = symbols(args.build, ninja, "server", nm)
    shared, shared_calls = symbols(args.build, ninja, "shared", nm)
    # Exclude inline and template definitions available on both sides.
    edges = {"server -> client": (calls & client) - server - shared,
             "shared -> client": (shared_calls & client) - shared - server,
             "shared -> server": (shared_calls & server) - shared - client}
    actual = {f"{edge} {name}" for edge, names in edges.items() for name in names}
    baseline = Path(__file__).with_name("boundary_symbols.txt")
    cache = (args.build / "CMakeCache.txt").read_text(encoding="utf-8")
    dedicated = "QVR_DEDICATED:BOOL=ON" in cache
    rows = baseline.read_text().splitlines() if baseline.exists() else []
    common = {row for row in rows if not row.startswith("interactive ")}
    interactive = {row.removeprefix("interactive ") for row in rows} - common
    allowed = common if dedicated else common | interactive
    for name in sorted(actual - allowed):
        print(name)
    if actual - allowed:
        raise SystemExit(f"{len(actual - allowed)} new dependencies")
    if args.tighten:
        if not dedicated and args.build.resolve() != (ROOT / "build/win-release").resolve():
            raise SystemExit("Tighten against the Windows development or dedicated build")
        if "QVR_NO_TESTS:BOOL=OFF" not in cache or "QVR_LTO:BOOL=OFF" not in cache or not actual:
            raise SystemExit("Tighten only against a complete non-LTO build with tests")
        if dedicated:
            # Preserve the interactive inventory until it is independently rebuilt.
            interactive |= common - actual
        else:
            interactive &= actual
        remaining = actual - interactive
        print(f"Removed {len(allowed - actual)} obsolete dependencies from this configuration")
        kept = sorted(remaining) + ["interactive " + name for name in sorted(interactive)]
        baseline.write_bytes("".join(name + "\n" for name in kept).encode("utf-8"))
    print("PASS", {edge: len(names) for edge, names in edges.items()})


if __name__ == "__main__":
    main()
