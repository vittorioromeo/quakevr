"""questr29b item 2: the map's faces are copied for the carved world's acoustics at the map's start (when the world
can be carved), not in the first carve's frame (CarvedWorld::prepare; the copy kept over a scene's rebuild).
One-off, exact unique matches."""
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


patch("Quake/vr/vr_audiocarve.hpp", [
    ("    // A new map or units, or the scene dropped: the pending build waited for, everything forgotten.\n"
     "    void reset(Simulation& sim);\n",
     "    // A new map or units, or the scene dropped: the pending build waited for, everything forgotten.\n"
     "    void reset(Simulation& sim);\n"
     "    // At a map's start, when its world can be carved (vr_geomod on): the map's faces copied for the cells' split\n"
     "    // (after reset). In the first carve's frame the copy was that frame's hitch (questr29b: vrstart's 147456\n"
     "    // triangles, 6 ms on a PC, 9-20 ms on a Quest 3 in every first rocket or grenade). Not called (carving turned on\n"
     "    // later, a saved game's boxes): the first carve's frame copies, as before.\n"
     "    void prepare(const qmodel_t* world);\n"),
    ("    bool            started{false}; // the map's first carve seen (the world copied, the grid set)\n"
     "\n"
     "    // The map's faces (Quake's units), copied at its first carve; cut into the cells by the first build.\n",
     "    bool            started{false}; // the map's first carve seen (the cells' state set, the split asked for)\n"
     "    const qmodel_t* copied{nullptr}; // the map whose faces and grid are below (prepare)\n"
     "\n"
     "    // The map's faces (Quake's units), copied at its start (prepare); cut into the cells by the first build.\n"),
    ("    void                 copyWorld(const qmodel_t* world);\n",
     "    void                 copyWorld(const qmodel_t* world);\n"
     "    void                 copyOnce(const qmodel_t* world);\n"
     "    void                 restart(Simulation& sim); // (reset, the map's copied faces kept)\n"),
])
patch("Quake/vr/vr_audiocarve.cpp", [
    ("void CarvedWorld::reset(Simulation& sim)\n"
     "{\n"
     "    sim.waitParts();\n"
     "    world      = nullptr;\n"
     "    upm        = 0.f;\n"
     "    geoVersion = 0;\n"
     "    editSerial = 0;\n"
     "    started    = false;\n"
     "    facePoints.clear();\n"
     "    faces.clear();\n"
     "    cellTris.clear();\n",
     "void CarvedWorld::reset(Simulation& sim)\n"
     "{\n"
     "    restart(sim);\n"
     "    copied = nullptr;\n"
     "    facePoints.clear();\n"
     "    faces.clear();\n"
     "}\n"
     "\n"
     "void CarvedWorld::prepare(const qmodel_t* model)\n"
     "{\n"
     "    if (geomod::enabled())\n"
     "    {\n"
     "        copyOnce(model);\n"
     "    }\n"
     "}\n"
     "\n"
     "void CarvedWorld::copyOnce(const qmodel_t* model)\n"
     "{\n"
     "    if (!model || model->type != mod_brush || copied == model)\n"
     "    {\n"
     "        return;\n"
     "    }\n"
     "    QVR_PROFILE(\"audio carve world copy\");\n"
     "    copyWorld(model); // (no build reads the faces now: reset waited for it, and none starts before a carve)\n"
     "    copied = model;\n"
     "}\n"
     "\n"
     "void CarvedWorld::restart(Simulation& sim)\n"
     "{\n"
     "    sim.waitParts();\n"
     "    world      = nullptr;\n"
     "    upm        = 0.f;\n"
     "    geoVersion = 0;\n"
     "    editSerial = 0;\n"
     "    started    = false;\n"
     "    cellTris.clear();\n"),
    ("        reset(sim); // (another map, units, or scene: the map's own world in it again)\n",
     "        restart(sim); // (another map, units, or scene: the map's own world in it again; a new map's reset, the\n"
     "                      // listener's, has dropped the last one's faces)\n"),
    ("    if (!started)\n"
     "    {\n"
     "        QVR_PROFILE(\"audio carve world copy\");\n"
     "        started = true;\n"
     "        copyWorld(model);\n",
     "    if (!started)\n"
     "    {\n"
     "        started = true;\n"
     "        copyOnce(model); // (copied at the map's start when carving was on then: nothing)\n"),
])
patch("Quake/vr/vr_audio.cpp", [
    ("                appendBrushModel(cl.worldmodel, mesh, f.unitsPerMetre);\n"
     "                L.sim.buildScene(ZA_MOVE(mesh));\n",
     "                appendBrushModel(cl.worldmodel, mesh, f.unitsPerMetre);\n"
     "                L.sim.buildScene(ZA_MOVE(mesh));\n"
     "                L.carved.prepare(cl.worldmodel); // (questr29b: the map's faces copied now, not in the first carve's frame)\n"),
])
