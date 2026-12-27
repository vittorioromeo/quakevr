#!/usr/bin/env python3
"""qvr_paths.py -- where the Windows builds are and how to make them: the one place every tool asks (CMake + Ninja,
CMakePresets.json; docs/vr-port/BUILD_SPEED.md, "Building with CMake on Windows"), the only build system on Windows.

    python Misc/quakevr/qvr_paths.py bindir [preset]          the preset's build folder (default: release)
    python Misc/quakevr/qvr_paths.py exe [preset]             its ironwail.exe
    python Misc/quakevr/qvr_paths.py presets                  the Windows presets, one a line
    python Misc/quakevr/qvr_paths.py cmake                    the CMake used (QVR_CMAKE, else Visual Studio's, else PATH's)
    python Misc/quakevr/qvr_paths.py build [preset] [--fresh] [--clean-first] [-D VAR=VALUE ...]
                                                              configure when needed, then build (exit code: the build's)
    python Misc/quakevr/qvr_paths.py checks [--build]         Tools/qvr_checks' exe (build/qvr_checks/qvr_checks.exe),
                                                              built first (only what changed) with --build

The presets' build folders are build/win-<preset> (CMakePresets.json's binaryDir; the exe and its DLLs at its top).
Release builds: release (development, no ThinLTO), release-lto (ThinLTO: timings), release-dist (the release package:
release-lto with QVR_RELEASE and QVR_NO_TESTS; Misc/release/make_release.ps1, Windows/package-quakevr.ps1),
release-check (the ship's release compile check: release-dist's code without ThinLTO, one game file a compile),
release-tracy / release-tracyfull (Tracy), debug, compdb (configure only: compile_commands.json, Misc/quakevr/compile_db.py).

As a module: `from qvr_paths import bin_dir, exe_path, build, checks_exe` (sys.path: Misc/quakevr).
"""
import json
import os
import shutil
import subprocess
import sys

REPO = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
DEFAULT_PRESET = "release"
CHECKS_DIR = ("build", "qvr_checks")  # Tools/qvr_checks' own CMake build (not a preset: its own project)
TOOLCHAIN = ("Windows", "cmake", "clangcl-toolchain.cmake")


def _presets(root):
    with open(os.path.join(root, "CMakePresets.json"), encoding="utf-8") as f:
        return {p["name"]: p for p in json.load(f)["configurePresets"]}


def presets(root=REPO):
    """The Windows presets (those whose build folder is build/win-<name>), in CMakePresets.json's order."""
    ps = _presets(root)
    return [n for n in ps if _field(ps, n, "toolchainFile") is not None]


def _field(ps, name, key):
    p = ps[name]
    if key in p:
        return p[key]
    inh = p.get("inherits")
    for parent in ([inh] if isinstance(inh, str) else (inh or [])):
        v = _field(ps, parent, key)
        if v is not None:
            return v
    return None


def bin_dir(preset=DEFAULT_PRESET, root=REPO):
    """The preset's build folder: its binaryDir (inherited), ${sourceDir} and ${presetName} expanded."""
    ps = _presets(root)
    if preset not in ps:
        raise SystemExit("qvr_paths: no preset '%s' (CMakePresets.json has: %s)" % (preset, ", ".join(ps)))
    d = _field(ps, preset, "binaryDir")
    if not d:
        raise SystemExit("qvr_paths: preset '%s' has no binaryDir" % preset)
    d = d.replace("${sourceDir}", root).replace("${presetName}", preset)
    return os.path.normpath(d)


def exe_path(preset=DEFAULT_PRESET, root=REPO):
    return os.path.join(bin_dir(preset, root), "ironwail.exe")


def checks_dir(root=REPO):
    return os.path.join(root, *CHECKS_DIR)


def checks_exe(root=REPO):
    return os.path.join(checks_dir(root), "qvr_checks.exe")


def find_cmake():
    """QVR_CMAKE, else Visual Studio's own (vswhere: the install with the C++ Clang tools), else the PATH's."""
    env = os.environ.get("QVR_CMAKE")
    if env and os.path.isfile(env):
        return env
    vswhere = os.path.join(os.environ.get("ProgramFiles(x86)", r"C:\Program Files (x86)"),
                           "Microsoft Visual Studio", "Installer", "vswhere.exe")
    if os.path.isfile(vswhere):
        try:
            out = subprocess.run([vswhere, "-latest", "-prerelease", "-products", "*", "-requires",
                                  "Microsoft.VisualStudio.Component.VC.Llvm.Clang", "-property", "installationPath"],
                                 capture_output=True, text=True).stdout
        except OSError:
            out = ""
        for vs in out.splitlines():
            c = os.path.join(vs.strip(), "Common7", "IDE", "CommonExtensions", "Microsoft", "CMake", "CMake", "bin",
                             "cmake.exe")
            if vs.strip() and os.path.isfile(c):
                return c
    c = shutil.which("cmake")
    if c:
        return c
    raise SystemExit("qvr_paths: no CMake (Visual Studio's C++ CMake tools and C++ Clang tools components, or "
                     "QVR_CMAKE=<cmake.exe>)")


# Portable SDK used by the local Windows test kit when no compiler is installed.
KIT_VULKAN_SDK = "F:/QVR-Work/gpulight/VulkanSDK"


def find_llvm():
    """The LLVM tools' folder (clang-format, clang-tidy, clang-cl), as Windows/cmake/clangcl-toolchain.cmake finds it:
    QVR_LLVM_DIR, else Visual Studio's VC/Tools/Llvm/x64/bin (VSINSTALLDIR, else vswhere's newest install with the C++
    Clang tools)."""
    env = os.environ.get("QVR_LLVM_DIR")
    if env and os.path.isfile(os.path.join(env, "clang-cl.exe")):
        return env
    roots = [os.environ.get("VSINSTALLDIR", "")]
    vswhere = os.path.join(os.environ.get("ProgramFiles(x86)", r"C:\Program Files (x86)"),
                           "Microsoft Visual Studio", "Installer", "vswhere.exe")
    if os.path.isfile(vswhere):
        try:
            roots += subprocess.run([vswhere, "-latest", "-prerelease", "-products", "*", "-requires",
                                     "Microsoft.VisualStudio.Component.VC.Llvm.Clang", "-property", "installationPath"],
                                    capture_output=True, text=True).stdout.splitlines()
        except OSError:
            pass
    for vs in roots:
        d = os.path.join(vs.strip(), "VC", "Tools", "Llvm", "x64", "bin")
        if vs.strip() and os.path.isfile(os.path.join(d, "clang-cl.exe")):
            return d
    raise SystemExit("qvr_paths: no LLVM tools (Visual Studio's C++ Clang tools component, or QVR_LLVM_DIR=<folder>)")


def _run(cmd, cwd, quiet):
    if quiet:
        p = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, errors="replace")
        if p.returncode != 0:
            sys.stdout.write(p.stdout[-6000:])
            sys.stdout.write(p.stderr[-3000:])
        return p.returncode
    return subprocess.run(cmd, cwd=cwd).returncode


def needs_configure(preset=DEFAULT_PRESET, root=REPO):
    """No cache yet, or CMakePresets.json / the toolchain file newer than it (Ninja itself reconfigures on a
    CMakeLists or .cmake change)."""
    cache = os.path.join(bin_dir(preset, root), "CMakeCache.txt")
    if not os.path.isfile(cache):
        return True
    t = os.path.getmtime(cache)
    return any(os.path.getmtime(os.path.join(root, *f)) > t for f in (("CMakePresets.json",), TOOLCHAIN))


def configure(preset=DEFAULT_PRESET, root=REPO, fresh=False, defines=(), quiet=False):
    cmd = [find_cmake(), "--preset", preset] + (["--fresh"] if fresh else []) + ["-D" + d for d in defines]
    return _run(cmd, root, quiet)


def build(preset=DEFAULT_PRESET, root=REPO, fresh=False, clean_first=False, defines=(), targets=(), quiet=False):
    """Configure when needed (or asked: fresh, defines), then build. A "QVR-GAMEUNITY" stop (the game code's unity
    groups changed: CMake configures anew) is built again once. Returns the exit code."""
    if fresh or defines or needs_configure(preset, root):
        rc = configure(preset, root, fresh, defines, quiet)
        if rc:
            return rc
    cmd = [find_cmake(), "--build", bin_dir(preset, root)] + (["--clean-first"] if clean_first else [])
    for t in targets:
        cmd += ["--target", t]
    p = subprocess.run(cmd, cwd=root, capture_output=True, text=True, errors="replace")
    if p.returncode and "QVR-GAMEUNITY" in p.stdout + p.stderr:
        p = subprocess.run(cmd, cwd=root, capture_output=True, text=True, errors="replace")
    if p.returncode:  # (Ninja's failing steps are at its output's end)
        sys.stdout.write(p.stdout[-12000:])
        sys.stdout.write(p.stderr[-4000:])
    elif not quiet:
        sys.stdout.write("".join(p.stdout.splitlines(True)[-2:]))
    return p.returncode


def build_checks(root=REPO, quiet=True):
    """Tools/qvr_checks (its own CMake project, Release, clang-cl + Ninja) into build/qvr_checks; only what changed."""
    d = checks_dir(root)
    cm = find_cmake()
    if not os.path.isfile(os.path.join(d, "CMakeCache.txt")):
        rc = _run([cm, "-S", os.path.join(root, "Tools", "qvr_checks"), "-B", d, "-G", "Ninja",
                   "-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_TOOLCHAIN_FILE=" + os.path.join(root, *TOOLCHAIN)],
                  root, quiet)
        if rc:
            return rc
    return _run([cm, "--build", d], root, quiet)


def main(argv):
    if not argv or argv[0] in ("-h", "--help", "help"):
        print(__doc__)
        return 0
    cmd, rest = argv[0], argv[1:]
    opts = [a for a in rest if a.startswith("-")]
    args = [a for a in rest if not a.startswith("-")]
    if cmd == "bindir":
        print(bin_dir(args[0] if args else DEFAULT_PRESET))
    elif cmd == "exe":
        print(exe_path(args[0] if args else DEFAULT_PRESET))
    elif cmd == "presets":
        print("\n".join(presets()))
    elif cmd == "cmake":
        print(find_cmake())
    elif cmd == "checks":
        if "--build" in opts:
            rc = build_checks()
            if rc:
                print("qvr_paths: qvr_checks build failed")
                return rc
        print(checks_exe())
    elif cmd == "build":
        defines, preset = [], DEFAULT_PRESET
        i = 0
        while i < len(rest):
            a = rest[i]
            if a == "-D" and i + 1 < len(rest):
                defines.append(rest[i + 1])
                i += 1
            elif a.startswith("-D") and len(a) > 2:
                defines.append(a[2:])
            elif not a.startswith("-"):
                preset = a
            i += 1
        rc = build(preset, fresh="--fresh" in opts, clean_first="--clean-first" in opts, defines=defines)
        print("built %s" % exe_path(preset) if rc == 0 else "BUILD FAILED (%s)" % preset)
        return rc
    else:
        print(__doc__)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
