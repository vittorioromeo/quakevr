"""questr29b item 1, second part: the rows' count (QVR_GEOMOD_LOOKS in vr_api_render.h, asserted against the
frame data's array and the built-ins' count), r_world.c's call data without `look`. One-off, exact unique matches."""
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


patch("Quake/vr/vr_glsl.h", [
    ('"\tvec4\tCarveLook[" QS_STRINGIFY(QVR_GEOMOD_LOOKS) "]; // QVR: carvetex,',
     '"\tvec4\tCarveLook[8]; // QVR: carvetex (8: QVR_GEOMOD_LOOKS),'),
])
patch("Quake/glquake.h", [
    ("\tfloat\tcarvelook[QVR_GEOMOD_LOOKS][4];\t// QVR: carvetex,",
     "\tfloat\tcarvelook[8][4];\t// QVR: carvetex (8: QVR_GEOMOD_LOOKS, asserted in R_SetupView),"),
])
patch("Quake/gl_rmain.c", [
    ("\tVR_GeomodLooksFrame (r_framedata.carvelook); // QVR: carvetex, the carved insides' tuned looks\n",
     "\tCOMPILE_TIME_ASSERT (carvelook_rows, Q_COUNTOF (r_framedata.carvelook) == QVR_GEOMOD_LOOKS);\n"
     "\tVR_GeomodLooksFrame (r_framedata.carvelook); // QVR: carvetex, the carved insides' tuned looks\n"),
])
patch("Quake/vr/vr_api_render.h", [
    ("    unsigned VR_GeomodCallLook(const struct texture_s* t, float extmat[4]);\n",
     "#define QVR_GEOMOD_LOOKS 8 // CarveLook's rows: one a built-in (vr_geomod.hpp builtinTextureMax)\n"
     "    unsigned VR_GeomodCallLook(const struct texture_s* t, float extmat[4]);\n"),
])
patch("Quake/r_world.c", [
    ("\tGLfloat\t\tretro[4];\t// QVR: retro textures (VR_RetroCall): the texture's Quake size, its set\n"
     "\tGLfloat\t\tlook[4];\t// QVR: carvetex (VR_GeomodCallLook): saturation, colour scale, colour offset, uv scale\n",
     "\tGLfloat\t\tretro[4];\t// QVR: retro textures (VR_RetroCall): the texture's Quake size, its set\n"),
    ("\tGLfloat\t\tretro[4];\t// QVR: retro textures (VR_RetroCall)\n"
     "\tGLfloat\t\tlook[4];\t// QVR: carvetex (VR_GeomodCallLook): saturation, colour scale, colour offset, uv scale\n",
     "\tGLfloat\t\tretro[4];\t// QVR: retro textures (VR_RetroCall)\n"),
    ("\tfloat\t\t\tlook[4]; // carvetex: VR_GeomodCallLook's (a carved inside's tuned look; 1 1 0 1 otherwise)\n", ""),
    ("\t\tVR_GeomodCallLook (c->tx ? t : NULL, c->look, c->extmat); // carvetex\n",
     "\t\tc->extflags |= VR_GeomodCallLook (c->tx ? t : NULL, c->extmat); // carvetex: a carved inside's tuned look (QVR_CF_LOOK), its relief\n"),
    ("\t\tmemcpy (call->extmat, extmat, sizeof (call->extmat)); // QVR\n"
     "\t\tmemcpy (call->look, cc->look, sizeof (call->look)); // QVR: carvetex\n"
     "\t\tR_BModelCallRetro (cc, ent, tx ? t : NULL, call->retro); // QVR\n"
     "\t\t// QVR END\n"
     "\t}\n"
     "\telse\n",
     "\t\tmemcpy (call->extmat, extmat, sizeof (call->extmat)); // QVR\n"
     "\t\tR_BModelCallRetro (cc, ent, tx ? t : NULL, call->retro); // QVR\n"
     "\t\t// QVR END\n"
     "\t}\n"
     "\telse\n"),
    ("\t\tmemcpy (call->extmat, extmat, sizeof (call->extmat)); // QVR\n"
     "\t\tmemcpy (call->look, cc->look, sizeof (call->look)); // QVR: carvetex\n",
     "\t\tmemcpy (call->extmat, extmat, sizeof (call->extmat)); // QVR\n"),
])
