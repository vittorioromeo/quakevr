"""build_sync_check.py -- the CMake and Visual Studio builds of Windows compile the same files (cmakeninja).

    python build_sync_check.py <qvr_sources.txt>     check (CMake's configure runs it: Quake/vr/vr.cmake, QVR_SYNC_CHECK)
    python build_sync_check.py --selftest            the checker's own test (no files read)

<qvr_sources.txt>: what a Windows CMake configure writes into its build folder, one compiled source a line,
"<target>\\t<absolute path>" (the game code's unity members as themselves). The Visual Studio side is read from
Windows/VisualStudio: each project's ClCompile and ResourceCompile items (ironwail.vcxproj with quakevr.props, the
libraries' projects, qvr_dlss.vcxproj, qvr_doom.vcxproj), less those excluded from the x64 Release build and those of
the optional Tracy configurations. Compared per binary: ironwail.exe (the engine, the game, and the static libraries
linked into it), qvr_dlss.dll, qvr_doom.dll. Prints "build_sync_check: OK (...)" or "build_sync_check: FAIL ..." with
the files only one build compiles; exit 0/1. A file new on disk is usually missing from the projects' generated lists:
`python Misc/quakevr/gen_vcxproj_items.py`; the engine's C files (ironwail.vcxproj) and the libraries' projects are
listed by hand.
"""
import glob
import os
import sys
import xml.etree.ElementTree as ET

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
VSDIR = os.path.join(ROOT, "Windows", "VisualStudio")
# binary -> (its Visual Studio project files, its CMake targets)
BINARIES = {
    "ironwail.exe": (["ironwail.vcxproj", "quakevr.props", "zancle.vcxproj", "recast.vcxproj", "opus.vcxproj",
                      "rnnoise.vcxproj", "mimalloc.vcxproj"],
                     ["ironwail", "qvr_imgui", "qvr_box3d", "qvr_recast", "qvr_opus", "qvr_rnnoise", "qvr_stb_vorbis",
                      "qvr_zancle", "qvr_mimalloc"]),
    "qvr_dlss.dll": (["qvr_dlss.vcxproj"], ["qvr_dlss"]),
    "qvr_doom.dll": (["qvr_doom.vcxproj"], ["qvr_doom"]),
}
OPTIONAL = ("QvrTracy",)  # item groups of the optional configurations (Release-Tracy: TracyClient.cpp)
KINDS = ("ClCompile", "ResourceCompile")


def norm(p):
    return os.path.normcase(os.path.normpath(p))


def local(tag):
    return tag.rsplit("}", 1)[-1]


def excluded(item):
    """An item excluded from the x64 Release build (or from every build)."""
    for ch in item:
        if local(ch.tag) == "ExcludedFromBuild" and (ch.text or "").strip().lower() == "true":
            cond = ch.get("Condition", "")
            if not cond or "Release|x64" in cond:
                return True
    return False


def project_items(text, projdir):
    """The compiled files of one project or props file's text (absolute, normalised)."""
    out = set()
    root = ET.fromstring(text)
    for group in root:  # (the project's own item groups; a target's are computed at build time: the unity groups)
        if local(group.tag) != "ItemGroup" or any(o in group.get("Condition", "") for o in OPTIONAL):
            continue
        for item in group:
            if local(item.tag) not in KINDS or item.get("Include") is None or excluded(item):
                continue
            for spec in item.get("Include").split(";"):
                spec = spec.strip()
                if not spec:
                    continue
                path = os.path.join(projdir, spec.replace("\\", os.sep))
                hits = glob.glob(path, recursive=True) if any(c in spec for c in "*?") else [path]
                out |= {norm(h) for h in hits}
    return out


def cmake_items(text):
    """target -> compiled files, from qvr_sources.txt's text."""
    out = {}
    for line in text.splitlines():
        if "\t" in line:
            target, path = line.split("\t", 1)
            out.setdefault(target, set()).add(norm(path))
    return out


def compare(vs, cm, rel=ROOT):
    """(ok, report): vs and cm map binary -> set of files."""
    problems, counts = [], []
    for b in BINARIES:
        only_cm, only_vs = sorted(cm.get(b, set()) - vs.get(b, set())), sorted(vs.get(b, set()) - cm.get(b, set()))
        show = lambda fs: ", ".join(os.path.relpath(f, rel).replace("\\", "/") for f in fs[:12]) + (
            " (+%d more)" % (len(fs) - 12) if len(fs) > 12 else "")
        if only_cm:
            problems.append("%s: only CMake compiles %s" % (b, show(only_cm)))
        if only_vs:
            problems.append("%s: only the Visual Studio projects compile %s" % (b, show(only_vs)))
        counts.append("%s %d" % (b, len(cm.get(b, set()))))
    if problems:
        return False, ("build_sync_check: FAIL: the CMake and Visual Studio builds differ:\n  " + "\n  ".join(problems)
                       + "\n  (a file new on disk: python Misc/quakevr/gen_vcxproj_items.py writes the projects' generated"
                       " lists; ironwail.vcxproj's engine files, the libraries' projects and vr.cmake are by hand)")
    return True, "build_sync_check: OK (the same files: %s)" % ", ".join(counts)


def check(sources_txt):
    vs = {}
    for b, (projects, _) in BINARIES.items():
        vs[b] = set()
        for p in projects:
            vs[b] |= project_items(open(os.path.join(VSDIR, p), encoding="utf-8-sig").read(), VSDIR)
    targets = cmake_items(open(sources_txt, encoding="utf-8").read())
    cm = {b: set().union(*[targets.get(t, set()) for t in ts]) for b, (_, ts) in BINARIES.items()}
    ok, report = compare(vs, cm)
    print(report)
    return 0 if ok else 1


def selftest():
    ns = 'xmlns="http://schemas.microsoft.com/developer/msbuild/2003"'
    proj = ('<Project %s><ItemGroup><ClCompile Include="..\\a.c" /><ClCompile Include="..\\x.c"><ExcludedFromBuild '
            'Condition="\'$(Configuration)|$(Platform)\'==\'Release|x64\'">true</ExcludedFromBuild></ClCompile>'
            '<ClCompile Include="..\\y.c"><ExcludedFromBuild Condition="\'$(Configuration)|$(Platform)\'==\'Debug|x64\'">'
            'true</ExcludedFromBuild></ClCompile><ClInclude Include="..\\a.h" /><ResourceCompile Include="..\\r.rc" />'
            '<ClCompile Label="qvr-items" Include="\n  ..\\b.cpp;\n  ..\\c.cpp;\n"><QvrListed>true</QvrListed></ClCompile>'
            '<ClCompile Update="..\\a.c" /></ItemGroup><ItemGroup Condition="\'$(QvrTracy)\'==\'true\'">'
            '<ClCompile Include="..\\tracy.cpp" /></ItemGroup></Project>' % ns)
    pdir = os.path.join(os.sep + "t", "proj")
    got = project_items(proj, pdir)
    want = {norm(os.path.join(os.sep + "t", f)) for f in ("a.c", "y.c", "r.rc", "b.cpp", "c.cpp")}
    fails = []
    if got != want:
        fails.append("project items: got %s" % sorted(got))
    cm_text = "".join("ironwail\t%s\n" % f for f in sorted(want)) + "qvr_dlss\t%s\n" % norm("/t/d.cpp")
    cm = cmake_items(cm_text)
    full = lambda t: {b: set().union(*[t.get(x, set()) for x in ts]) for b, (_, ts) in BINARIES.items()}
    vs = {"ironwail.exe": set(want), "qvr_dlss.dll": {norm("/t/d.cpp")}, "qvr_doom.dll": set()}
    if not compare(vs, full(cm), os.sep)[0]:
        fails.append("the same files reported as different")
    vs_more = dict(vs, **{"ironwail.exe": want | {norm("/t/new.cpp")}})
    ok, rep = compare(vs_more, full(cm), os.sep)
    if ok or "only the Visual Studio projects compile" not in rep or "new.cpp" not in rep:
        fails.append("a file only the projects compile not reported: " + rep)
    cm_more = cmake_items(cm_text + "qvr_doom\t%s\n" % norm("/t/doom.c"))
    ok, rep = compare(vs, full(cm_more), os.sep)
    if ok or "qvr_doom.dll: only CMake compiles" not in rep:
        fails.append("a file only CMake compiles not reported: " + rep)
    moved = cmake_items(cm_text.replace("qvr_dlss\t", "qvr_doom\t"))
    if compare(vs, full(moved), os.sep)[0]:
        fails.append("a file in another binary not reported")
    print("build_sync_check --selftest: %s" % ("OK (5 cases)" if not fails else "FAIL: " + "; ".join(fails)))
    return 1 if fails else 0


if __name__ == "__main__":
    if sys.argv[1:2] == ["--selftest"]:
        sys.exit(selftest())
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    sys.exit(check(sys.argv[1]))
