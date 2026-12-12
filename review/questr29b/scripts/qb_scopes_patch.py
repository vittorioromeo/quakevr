"""questr29b item 2: the listener's update (the profile's "spatial audio") in named parts, to see which is the blast
frame's 9-20 ms on the Quest: the carved world's change, the brush models, the sources, the simulations' update (and
in it the carved parts' and the instances' commits). One-off, exact unique matches."""
import sys

T = "C:/OHWorkspace/qvr-agents/docroll/"


def patch(rel, edits):
    p = T + rel
    src = open(p, encoding="utf-8", newline="").read()
    for old, new in edits:
        n = src.count(old)
        if n != 1:
            print("NO UNIQUE MATCH (%d) in %s: %r" % (n, rel, old[:80]))
            sys.exit(1)
        src = src.replace(old, new)
    open(p, "w", encoding="utf-8", newline="").write(src)
    print("patched", rel, len(edits))


patch("Quake/vr/vr_audio.cpp", [
    ("        if (need)\n"
     "        {\n"
     "            L.carved.frame(L.sim, cl.worldmodel, f.unitsPerMetre); // (geomodaudio: a carve's cells made again)\n"
     "        }\n"
     "        if (f.occlusion > 0.f || f.reverb > 0.f)\n"
     "        {\n"
     "            const bench::Timed timed{bench::Brush};\n",
     "        if (need)\n"
     "        {\n"
     "            QVR_PROFILE(\"audio carved world\");\n"
     "            L.carved.frame(L.sim, cl.worldmodel, f.unitsPerMetre); // (geomodaudio: a carve's cells made again)\n"
     "        }\n"
     "        if (f.occlusion > 0.f || f.reverb > 0.f)\n"
     "        {\n"
     "            QVR_PROFILE(\"audio brush models\");\n"
     "            const bench::Timed timed{bench::Brush};\n"),
    ("        const bench::Timed timed{bench::SimUpdate};\n"
     "        L.sim.update(",
     "        QVR_PROFILE(\"audio sim update\");\n"
     "        const bench::Timed timed{bench::SimUpdate};\n"
     "        L.sim.update("),
])
patch("Quake/vr/vr_audiosim.cpp", [
    ("        if (partsBuilding.valid() && partsBuilding.ready())\n"
     "        {\n"
     "            applyParts(partsBuilding.get()); // (geomodaudio: the carved world's parts)\n"
     "        }\n"
     "        applyInstances();\n",
     "        if (partsBuilding.valid() && partsBuilding.ready())\n"
     "        {\n"
     "            QVR_PROFILE(\"audio parts apply\");\n"
     "            applyParts(partsBuilding.get()); // (geomodaudio: the carved world's parts)\n"
     "        }\n"
     "        QVR_PROFILE(\"audio instances apply\");\n"
     "        applyInstances();\n"),
    ('#include "vr_modelmetadata.hpp"\n', '#include "vr_modelmetadata.hpp"\n#include "vr_profile.hpp"\n'),
])
patch("Quake/vr/vr_audiocarve.cpp", [
    ("    if (!started)\n"
     "    {\n"
     "        started = true;\n"
     "        copyWorld(model);\n",
     "    if (!started)\n"
     "    {\n"
     "        QVR_PROFILE(\"audio carve world copy\");\n"
     "        started = true;\n"
     "        copyWorld(model);\n"),
    ('#include "vr_polyclip.hpp"\n', '#include "vr_polyclip.hpp"\n#include "vr_profile.hpp"\n'),
])
