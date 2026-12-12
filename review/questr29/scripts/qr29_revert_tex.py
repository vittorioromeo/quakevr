"""questr29 item 5: carvetex's world-shader part reverted locally for the R APK (never committed): the look varying
(vertex write, declarations) and the fragment's branch out, the uv scale out. `apply` keeps the originals in
scratch/qr29_orig_*; `restore` copies them back. Usage: qr29_revert_tex.py apply|restore"""
import os
import shutil
import sys

T = "C:/OHWorkspace/qvr-agents/docroll"
FILES = ["Quake/gl_shaders.h", "Quake/vr/vr_glsl_world.h"]


def orig(rel):
    return os.path.join(T, "scratch", "qr29_orig_" + os.path.basename(rel))


def apply():
    for rel in FILES:
        p = os.path.join(T, rel)
        if not os.path.exists(orig(rel)):
            shutil.copyfile(p, orig(rel))
        lines = open(orig(rel), encoding="utf-8", newline="").read().split("\n")
        out, dropped, changed = [], 0, 0
        for ln in lines:
            if "out_uv = in_uv.xy * call.look.w;" in ln:
                out.append('"\tout_uv = in_uv.xy;\\n"' + ("\r" if ln.endswith("\r") else ""))
                changed += 1
            elif "out_look" in ln or "in_look" in ln:
                dropped += 1
            else:
                out.append(ln)
        open(p, "w", encoding="utf-8", newline="").write("\n".join(out))
        print("%s: %d lines dropped, %d changed" % (rel, dropped, changed))


def restore():
    for rel in FILES:
        shutil.copyfile(orig(rel), os.path.join(T, rel))
        print("restored", rel)


apply() if sys.argv[1] == "apply" else restore()
