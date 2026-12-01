"""make_compile_commands.py [tree]: writes <tree>/compile_commands.json (git-ignored) for the Windows build, so that
clang tools (clang-include-cleaner, clangd) see the real clang-cl flags of every ironwail file.

Now Misc/quakevr/compile_db.py (CMake's own export, the preset compdb: one file a compile, no precompiled header);
kept as a name include_check.py and the docs give. Nothing is built but the build's header (qvr_buildver.h)."""
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
tree = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.abspath(os.path.join(HERE, "..", "..", ".."))
sys.exit(subprocess.run([sys.executable, os.path.join(tree, "Misc", "quakevr", "compile_db.py"),
                         "--out", os.path.join(tree, "compile_commands.json")]).returncode)
