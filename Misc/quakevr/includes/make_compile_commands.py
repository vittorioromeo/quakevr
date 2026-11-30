"""make_compile_commands.py [tree]: writes <tree>/compile_commands.json (git-ignored) for the Windows build, so that
clang tools (clang-include-cleaner, clangd) see the real clang-cl flags of every ironwail file.

The command lines come from MSBuild itself (the Visual Studio C++ targets' GetClCommandLines, what the IDE's IntelliSense
asks for), for Release|x64 with one file a compile (QvrGameUnity=0: the game files, not their unity groups) and no
precompiled header (QvrNoPch=1: each file stands alone, as under the kit's ccache). GetClCommandLines leaves out the
items' AdditionalOptions, so the C++ standard is added back (/clang:-std=c++23, quakevr.props); its pseudo-options
(/ClangMode, /ClangMSCompilerVersion) are dropped or translated. Nothing is built."""
import json
import os
import shlex
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
tree = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.abspath(os.path.join(HERE, "..", "..", ".."))
MSBUILD = "F:/VS2026/MSBuild/Current/Bin/MSBuild.exe"
CLANG_CL = "F:/VS2026/VC/Tools/Llvm/x64/bin/clang-cl.exe"
proj = os.path.join(tree, "Windows", "VisualStudio", "ironwail.vcxproj")
res = subprocess.run(
    [MSBUILD, proj, "-t:GetClCommandLines", "-p:Configuration=Release", "-p:Platform=x64", "-p:QvrGameUnity=0",
     "-p:QvrNoPch=1", "-p:DesignTimeBuild=true", "-getTargetResult:GetClCommandLines", "-nologo"],
    capture_output=True, text=True, check=False)
out = res.stdout
if res.returncode != 0 or "{" not in out:
    sys.stderr.write(out[-2000:] + res.stderr[-2000:])
    sys.exit("make_compile_commands: MSBuild failed")
data = json.loads(out[out.index("{"):])
entries = []
for item in data["TargetResults"]["GetClCommandLines"]["Items"]:
    args = []
    for a in shlex.split(item["Identity"].replace("\\", "/"), posix=True):
        if a == "/ClangMode" or a.startswith("/ClangMSCompilerVersion") or a.startswith("/Fo") or a.startswith("/Fp") \
                or a.startswith("/Yc") or a.startswith("/Yu"):
            continue
        args.append(a)
    if "/TP" in args:
        args.append("/clang:-std=c++23")
    wd = item["WorkingDirectory"]
    for f in item["Files"].split(";"):
        if not f:
            continue
        entries.append({"directory": wd, "file": f, "arguments": [CLANG_CL] + args + [f]})
dst = os.path.join(tree, "compile_commands.json")
with open(dst, "w", encoding="utf-8") as fh:
    json.dump(entries, fh, indent=1)
print("compile_commands.json: %d files" % len(entries))
