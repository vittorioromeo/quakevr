#!/usr/bin/env python3
"""gen_vcxproj_items.py [--check] -- writes the explicit file lists of the Visual Studio projects.

Visual Studio doesn't support wildcards in C++ project items ("Wildcards in project items are not supported in VC
projects", and Solution Explorer doesn't follow them), so every item that used one is now an explicit list written by
this script. An item to fill carries its wildcards in its Label (Windows/VisualStudio/quakevr.props and the library
projects):

    <ClCompile Label="qvr-items: ..\\..\\Quake\\vr\\*.cpp => VR" Include="...written here...">
      <QvrListed>true</QvrListed>      (an Include item: lets the build's check find a listed file that is gone)
    <ClCompile Label="qvr-items: ..\\..\\Quake\\vr\\vr_menu_pages_*.cpp" Update="...written here...">

Wildcards are relative to the project's folder, `;`-separated; `**` recurses. `=> <folder>`: the files' folder in
Solution Explorer (ironwail.vcxproj.filters, ironwail's items only). The script also writes, in each project file, a
target (QvrItemsCheck, before ClCompile; no process unless something changed) that finds a file added or removed on
disk, then runs this script and stops the build with "QVR-ITEMS: ... build again"; and it drops a plain item for a
listed file that Visual Studio's "Add > New Item" put in ironwail.vcxproj (the list has it, with its options).

--check: exit 1 (and print what) when a file would change; nothing is written.
"""
import glob
import os
import re
import sys
import uuid

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
VS = os.path.join(ROOT, "Windows", "VisualStudio")
FILES = ["quakevr.props", "mimalloc.vcxproj", "opus.vcxproj", "recast.vcxproj", "rnnoise.vcxproj", "zancle.vcxproj"]
FILTERS = "ironwail.vcxproj.filters"
IRONWAIL = "ironwail.vcxproj"
ITEM_RE = re.compile(r'<(ClCompile|ClInclude)(\s+)Label="qvr-items:\s*([^"]*)"(\s+)(Include|Update)="([^"]*)"')
CHECK_BEGIN = "  <!-- qvr-items check: written by Misc/quakevr/gen_vcxproj_items.py (don't edit) -->\n"
CHECK_END = "  <!-- /qvr-items check -->\n"
FILT_BEGIN = "  <!-- qvr-items folders: written by Misc/quakevr/gen_vcxproj_items.py (don't edit) -->\n"
FILT_END = "  <!-- /qvr-items folders -->\n"
INDENT = "      "


def parse_label(label):
    globs, _, folder = label.partition("=>")
    return [g.strip() for g in globs.split(";") if g.strip()], folder.strip()


def expand(globs):
    """The files the wildcards match, as the project spells them (backslashes, the wildcard's own prefix), sorted."""
    out = set()
    for g in globs:
        pat = os.path.join(VS, g.replace("\\", os.sep))
        for f in glob.glob(pat, recursive="**" in g):
            if os.path.isfile(f):
                rel = os.path.relpath(f, VS).replace(os.sep, "\\")
                out.add(rel)
    return sorted(out, key=lambda s: s.lower())


def fmt_list(files):
    if not files:
        return ""
    return "\n" + "".join(INDENT + f + ";\n" for f in files) + "    "


def read(path):
    raw = open(path, "rb").read()
    bom = raw.startswith(b"\xef\xbb\xbf")
    return raw[3:].decode("utf-8") if bom else raw.decode("utf-8"), bom


def write(path, text, bom, check, changed):
    old, _ = read(path)
    if old == text:
        return
    changed.append(os.path.relpath(path, ROOT))
    if not check:
        data = text.encode("utf-8")
        open(path, "wb").write((b"\xef\xbb\xbf" if bom else b"") + data)


def check_target(groups):
    """The project's QvrItemsCheck target: the Include lists' wildcards against the evaluated items (new files), the
    listed items against the disk (gone), the Update lists' wildcards against their counts."""
    inc = sorted({g for kind, verb, globs, files in groups if verb == "Include" for g in globs}, key=str.lower)
    lines = [CHECK_BEGIN,
             '  <Target Name="QvrItemsCheck" BeforeTargets="ClCompile" Condition="\'$(QvrItemsCheck)\'!=\'0\'">\n',
             "    <ItemGroup>\n",
             '      <_QvrItemsDisk Include="%s" />\n' % ";".join(inc),
             '      <_QvrItemsNew Include="@(_QvrItemsDisk)" Exclude="@(ClCompile);@(ClInclude)" />\n',
             '      <_QvrItemsGone Include="@(ClCompile)" Condition="\'%(ClCompile.QvrListed)\'==\'true\' and '
             '!Exists(\'%(ClCompile.FullPath)\')" />\n',
             '      <_QvrItemsGone Include="@(ClInclude)" Condition="\'%(ClInclude.QvrListed)\'==\'true\' and '
             '!Exists(\'%(ClInclude.FullPath)\')" />\n']
    counts = []
    n = 0
    for kind, verb, globs, files in groups:
        if verb != "Update":
            continue
        n += 1
        lines.append('      <_QvrItemsU%d Include="%s" />\n' % (n, ";".join(globs)))
        counts.append("'@(_QvrItemsU%d->Count())'!='%d'" % (n, len(files)))
    lines.append("    </ItemGroup>\n")
    cond = "'@(_QvrItemsNew)@(_QvrItemsGone)'!=''" + "".join(" or " + c for c in counts)
    lines += ["    <PropertyGroup>\n",
              '      <_QvrItemsStale Condition="%s">true</_QvrItemsStale>\n' % cond,
              "    </PropertyGroup>\n",
              '    <Exec Condition="\'$(_QvrItemsStale)\'==\'true\'" Command="python &quot;'
              '$(MSBuildThisFileDirectory)..\\..\\Misc\\quakevr\\gen_vcxproj_items.py&quot;" />\n',
              '    <Error Condition="\'$(_QvrItemsStale)\'==\'true\'" Text="QVR-ITEMS: $(MSBuildThisFile)\'s file lists '
              'were out of date (new: @(_QvrItemsNew); gone: @(_QvrItemsGone)); Misc/quakevr/gen_vcxproj_items.py has '
              'rewritten them: build again (Visual Studio reloads the project first)" />\n',
              "  </Target>\n", CHECK_END]
    return "".join(lines)


def put_block(text, begin, end, block, before):
    if begin in text:
        a = text.index(begin)
        b = text.index(end, a) + len(end)
        return text[:a] + block + text[b:]
    i = text.rindex(before)
    return text[:i] + block + text[i:]


def main():
    check = "--check" in sys.argv[1:]
    changed = []
    listed = set()      # every file an Include list has (ironwail's plain duplicates of them are dropped)
    folders = {}        # file -> (kind, Solution Explorer folder), ironwail's items
    for name in FILES:
        path = os.path.join(VS, name)
        text, bom = read(path)
        groups = []

        def fill(m):
            kind, sp1, label, sp2, verb = m.group(1), m.group(2), m.group(3), m.group(4), m.group(5)
            globs, folder = parse_label(label)
            files = expand(globs)
            groups.append((kind, verb, globs, files))
            if verb == "Include":
                listed.update(f.lower() for f in files)
                if name == "quakevr.props" and folder:
                    for f in files:
                        folders[f] = (kind, folder)
            return '<%s%sLabel="qvr-items: %s"%s%s="%s"' % (kind, sp1, label, sp2, verb, fmt_list(files))

        text = ITEM_RE.sub(fill, text)
        if groups:
            text = put_block(text, CHECK_BEGIN, CHECK_END, check_target(groups), "</Project>")
        write(path, text, bom, check, changed)

    # ironwail.vcxproj: a plain item for a listed file (Visual Studio's Add > New Item) is a duplicate: dropped
    path = os.path.join(VS, IRONWAIL)
    text, bom = read(path)
    dup_re = re.compile(r'[ \t]*<(ClCompile|ClInclude) Include="([^"*]*)"\s*(/>|>\s*</\1>)[ \t]*\r?\n')
    text = dup_re.sub(lambda m: "" if m.group(2).lower() in listed else m.group(0), text)
    write(path, text, bom, check, changed)

    # ironwail.vcxproj.filters: the listed files' folders (and the folders themselves)
    path = os.path.join(VS, FILTERS)
    text, bom = read(path)
    if FILT_BEGIN in text:      # (taken out, the rest cleaned, put back in the same place)
        a = text.index(FILT_BEGIN)
        b = text.index(FILT_END, a) + len(FILT_END)
        text = text[:a] + FILT_BEGIN + FILT_END + text[b:]
    filt_dup_re = re.compile(r'[ \t]*<(ClCompile|ClInclude) Include="([^"*]*)">\s*<Filter>[^<]*</Filter>\s*</\1>[ \t]*\r?\n')
    text = dup_re.sub(lambda m: "" if m.group(2).lower() in listed else m.group(0), text)
    text = filt_dup_re.sub(lambda m: "" if m.group(2).lower() in listed else m.group(0), text)
    names = set()
    for kind, folder in folders.values():
        parts = folder.split("\\")
        names.update("\\".join(parts[:i + 1]) for i in range(len(parts)))
    out = [FILT_BEGIN, "  <ItemGroup>\n"]
    for n in sorted(names, key=str.lower):
        if '<Filter Include="%s">' % n in text:     # (a folder of the same name made by hand)
            continue
        guid = uuid.uuid5(uuid.NAMESPACE_URL, "quakevr-filter:" + n)
        out.append('    <Filter Include="%s">\n      <UniqueIdentifier>{%s}</UniqueIdentifier>\n    </Filter>\n'
                   % (n, str(guid).upper()))
    for f in sorted(folders, key=str.lower):
        kind, folder = folders[f]
        out.append('    <%s Include="%s">\n      <Filter>%s</Filter>\n    </%s>\n' % (kind, f, folder, kind))
    out += ["  </ItemGroup>\n", FILT_END]
    text = put_block(text, FILT_BEGIN, FILT_END, "".join(out), "</Project>")
    write(path, text, bom, check, changed)

    if check:
        if changed:
            print("gen_vcxproj_items: out of date: %s (run python Misc/quakevr/gen_vcxproj_items.py)" % ", ".join(changed))
            return 1
        print("gen_vcxproj_items: project file lists up to date")
        return 0
    print("gen_vcxproj_items: %s" % ("rewrote " + ", ".join(changed) if changed else "nothing to change"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
