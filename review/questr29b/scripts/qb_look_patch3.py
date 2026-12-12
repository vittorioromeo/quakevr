"""questr29b item 1: the Ironwail-isolation markers round the three blocks the look patch made 4+ lines long."""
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


patch("Quake/gl_rmain.c", [
    ("\tr_framedata.lightmapscale[0] = 1.f; // QVR (brushgrow): the world vertices' lightmap v to the texture's height now\n",
     "\t// QVR BEGIN: the frame data's lightmap scale (brushgrow) and the carved insides' looks (carvetex)\n"
     "\tr_framedata.lightmapscale[0] = 1.f; // QVR (brushgrow): the world vertices' lightmap v to the texture's height now\n"),
    ("\tVR_GeomodLooksFrame (r_framedata.carvelook); // QVR: carvetex, the carved insides' tuned looks\n",
     "\tVR_GeomodLooksFrame (r_framedata.carvelook); // QVR: carvetex, the carved insides' tuned looks\n"
     "\t// QVR END\n"),
])
patch("Quake/gl_shaders.h", [
    ('"\tCF_NOLIGHTMAP = 4u,\\n"\\\n',
     '/* QVR BEGIN: the calls\' Quake VR flags (the world\'s own faces, a specular map, a carved inside\'s look) */ \\\n'
     '"\tCF_NOLIGHTMAP = 4u,\\n"\\\n'),
    ('"\tQVR_CF_LOOK = 0xF00u // QVR: carvetex, a carved inside\'s tuned look: 1 + its row in CarveLook, from bit 8 (0: any other texture)\\n"\\\n',
     '"\tQVR_CF_LOOK = 0xF00u // QVR: carvetex, a carved inside\'s tuned look: 1 + its row in CarveLook, from bit 8 (0: any other texture)\\n"\\\n'
     '/* QVR END */ \\\n'),
    ("// QVR: was the polygon offset here (CF_USE_POLYGON_OFFSET; gl_zfix's push back instead, above)\n"
     '"\tout_uv = in_uv.xy;\\n"\n',
     "// QVR BEGIN: was the polygon offset here (CF_USE_POLYGON_OFFSET; gl_zfix's push back instead, above); a carved\n"
     "// inside's size on the faces (carvetex); the lightmap's scale (brushgrow); the permanent decals' layer\n"
     '"\tout_uv = in_uv.xy;\\n"\n'),
    ('"\tout_grimepages = in_grime.zw; // QVR\\n"\n',
     '"\tout_grimepages = in_grime.zw; // QVR\\n"\n'
     "// QVR END\n"),
])
