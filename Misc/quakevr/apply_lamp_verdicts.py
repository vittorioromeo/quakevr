# apply_lamp_verdicts.py -- the review page's verdicts (review/shootlights5/index.html, Export: lamp_verdicts.txt) as
# shootlights' per-texture marks in quakevr/data/geomod_textures.txt (Quake/vr/vr_geomodtex.hpp):
#   wrong   -> lightshoot 0   (not a lamp: never shot out)
#   missed  -> lightshoot 1   (a lamp: shot out; if the detector finds no lamp texels on it, paint them in the Texture
#                              Tweaks window, Destruction > Paint Lamps, or set its Light Threshold)
#   correct -> nothing (auto finds it already)
#   python Misc/quakevr/apply_lamp_verdicts.py lamp_verdicts.txt [geomod_textures.txt] [--dry]
# Other marks of a texture's line are kept; new lines go in sorted, as the game writes them.
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))


def main(args):
    dry = "--dry" in args
    args = [a for a in args if a != "--dry"]
    verdicts = args[0]
    marks = args[1] if len(args) > 1 else os.path.join(HERE, "../../quakevr/data/geomod_textures.txt")
    want = {}
    for line in open(verdicts, encoding="utf-8"):
        body = line.split("#", 1)[0].split()
        if len(body) >= 2 and body[1] in ("wrong", "missed", "correct"):
            name = body[0][2:] if body[0][:1] in "+-" and len(body[0]) > 2 else body[0]
            if body[1] != "correct":
                want[name.lower()] = (name, "0" if body[1] == "wrong" else "1")
    head, lines = [], {}
    for line in open(marks, encoding="utf-8").read().splitlines():
        if line.startswith("//") or not line.strip():
            head.append(line)
        else:
            w = line.split()
            lines[w[0].lower()] = w
    changed = 0
    for low, (name, v) in want.items():
        w = lines.get(low, [name])
        keys = dict(zip(w[1::2], w[2::2]))
        if keys.get("lightshoot") == v:
            continue
        keys["lightshoot"] = v
        lines[low] = [w[0]] + [x for kv in keys.items() for x in kv]
        changed += 1
        print("%s lightshoot %s" % (name, v))
    if dry:
        print("%d lines would change" % changed)
        return
    with open(marks, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(head + [" ".join(lines[k]) for k in sorted(lines)]) + "\n")
    print("%s: %d lines changed" % (marks, changed))


if __name__ == "__main__":
    main(sys.argv[1:])
