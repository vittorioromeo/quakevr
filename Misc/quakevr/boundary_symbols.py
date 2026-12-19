"""Check actual Windows object dependencies, including undeclared extern calls.
Run on non-LTO Ninja builds. Dedicated checks also cover native engine and game objects.
"""
from pathlib import Path
import argparse
import re
import shutil
import subprocess

ROOT = Path(__file__).resolve().parents[2]


def symbols(build, ninja, side, nm):
    files = re.findall(r"^build (CMakeFiles/" + re.escape(side) + r"\.dir/[^:\n]+\.obj):", ninja, re.M)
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


def native_imports(objects):
    """Client-only definitions needed outside the existing VR-to-VR check."""
    client = objects["qvr_client"][0]
    client_defs = client | objects["qvr_engine_client"][0]
    owners = ("qvr_server", "qvr_shared", "qvr_engine_server", "qvr_engine_shared", "ironwail")
    # Inline and template symbols can also be emitted by a non-client object.
    only_client = client_defs.difference(*(objects[key][0] for key in owners))
    return {f"{key} -> client {name}" for key in owners
            for name in objects[key][1] & only_client
            if key not in ("qvr_server", "qvr_shared") or name not in client}


def client_imports(objects):
    """Client imports owned by simulation or by the mixed host/game target."""
    clients = ("qvr_client", "qvr_engine_client")
    providers = ("qvr_server", "qvr_engine_server", "ironwail")
    neutral = ("qvr_shared", "qvr_engine_shared")
    needs = set().union(*(objects[k][1] for k in clients))
    supplied = set().union(*(objects[k][0] for k in providers))
    return (needs & supplied).difference(*(objects[k][0] for k in clients + neutral))


def check_dedicated_inputs(ninja):
    # Check the objects and link inputs even if a stale archive would satisfy the link.
    for forbidden in ("qvr_client", "qvr_engine_client"):
        if re.search(r"^(?:build | +LINK_LIBRARIES = ).*?\b" + forbidden + r"\.(?:dir/|lib\b)", ninja, re.M | re.I):
            raise SystemExit(f"Dedicated build must not compile or link {forbidden}")


def check_dedicated_imports(exe, nm):
    if not exe.is_file():
        raise SystemExit(f"Missing dedicated executable: {exe}")
    readobj = Path(nm).with_name("llvm-readobj.exe")
    if not readobj.is_file():
        readobj = shutil.which("llvm-readobj")
        if not readobj:
            raise SystemExit("Install llvm-readobj to verify dedicated DLL imports")
    imports = subprocess.check_output([readobj, "--coff-imports", str(exe)], encoding="utf-8", errors="replace")
    names = set(re.findall(r"^\s*name:\s+(\S+\.dll)\s*$", imports.lower(), re.M))
    if not names:
        raise SystemExit("No dedicated DLL imports found")
    for dll in ("opengl32.dll", "openxr_loader.dll", "phonon.dll"):
        if dll in names:
            raise SystemExit(f"Dedicated executable must not import {dll}")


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
    cache = (args.build / "CMakeCache.txt").read_text(encoding="utf-8")
    dedicated = "QVR_DEDICATED:BOOL=ON" in cache
    if dedicated:
        check_dedicated_inputs(ninja)
        check_dedicated_imports(args.build / "qvr-dedicated.exe", nm)
        objects = {key: symbols(args.build, ninja, key, nm)
                   for key in ("qvr_server", "qvr_shared", "qvr_engine_server", "qvr_engine_shared", "ironwail")}
        server, _ = objects["qvr_server"]
        shared, shared_calls = objects["qvr_shared"]
        shared_to_server = (shared_calls & server) - shared
        if shared_to_server:
            for name in sorted(shared_to_server):
                print("shared -> server", name)
            raise SystemExit(f"{len(shared_to_server)} shared -> server dependencies on dedicated")
        print("PASS dedicated client-free build {'shared -> server': 0, 'client objects': 0}")
        return
    objects = {key: symbols(args.build, ninja, key, nm)
               for key in ("qvr_client", "qvr_server", "qvr_shared")}
    client, _ = objects["qvr_client"]
    server, calls = objects["qvr_server"]
    shared, shared_calls = objects["qvr_shared"]
    # Exclude inline and template definitions available on both sides.
    edges = {"server -> client": (calls & client) - server - shared,
             "shared -> client": (shared_calls & client) - shared - server,
             "shared -> server": (shared_calls & server) - shared - client}
    actual = {f"{edge} {name}" for edge, names in edges.items() for name in names}
    baseline = Path(__file__).with_name("boundary_symbols.txt")
    rows = baseline.read_text().splitlines() if baseline.exists() else []
    common = {row for row in rows if not row.startswith("interactive ")}
    interactive = {row.removeprefix("interactive ") for row in rows} - common
    allowed = common | interactive
    extra = actual - allowed
    for key in ("qvr_engine_client", "qvr_engine_server", "qvr_engine_shared", "ironwail"):
        objects[key] = symbols(args.build, ninja, key, nm)
    reverse = client_imports(objects)
    reverse_file = baseline.with_name("client_imports.txt")
    allowed_reverse = set(reverse_file.read_text(encoding="utf-8").splitlines())
    extra |= {"client -> server/host " + name for name in reverse - allowed_reverse}
    print(f"Client imports from server and mixed host: {len(reverse)}")
    if extra:
        for name in sorted(extra):
            print(name)
        raise SystemExit(f"{len(extra)} new dependencies")
    if args.tighten:
        if args.build.resolve() != (ROOT / "build/win-release").resolve():
            raise SystemExit("Tighten against the Windows development build")
        if "QVR_NO_TESTS:BOOL=OFF" not in cache or "QVR_LTO:BOOL=OFF" not in cache:
            raise SystemExit("Tighten only against a complete non-LTO build with tests")
        interactive &= actual
        remaining = actual - interactive
        print(f"Removed {len(allowed - actual)} obsolete dependencies from this configuration")
        kept = sorted(remaining) + ["interactive " + name for name in sorted(interactive)]
        baseline.write_bytes("".join(name + "\n" for name in kept).encode("utf-8"))
    print("PASS", {edge: len(names) for edge, names in edges.items()})


if __name__ == "__main__":
    main()
