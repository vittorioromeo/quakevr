# grassblast: the GL sync probes' r_world.c part on the final tree (local only, never committed; the rest is
# review/grassblast/glsync_probes.patch applied without r_world.c and vr_geomod.cpp).
P = "C:/OHWorkspace/qvr-agents/round25/Quake/r_world.c"
raw = open(P, "rb").read()
crlf = b"\r\n" in raw
s = raw.decode("utf-8").replace("\r\n", "\n")
pairs = [
    ("static void R_DrawBrushModels_Real (entity_t **ents, int count, brushpass_t pass, qboolean translucent)\n",
     "void VR_GbSync (const char *what); // GBTMP\n"
     "static void R_DrawBrushModels_Real (entity_t **ents, int count, brushpass_t pass, qboolean translucent)\n"),
    ("\tVR_GeomodBoxesBind (); // QVR: the carved world's boxes (vr/vr_geomod_draw.cpp): their buffer on binding 11, uploaded",
     "\tVR_GbSync (\"brush: state, instances\"); // GBTMP\n"
     "\tVR_GeomodBoxesBind (); VR_GbSync (\"brush: boxes bind\"); // QVR: the carved world's boxes (vr/vr_geomod_draw.cpp): their buffer on binding 11, uploaded"),
    ("\t\tR_ResetBModelCalls (program);\n\t\tVR_GPUZoneEnd ();\n\t}\n",
     "\t\tR_ResetBModelCalls (program);\n\t\tVR_GPUZoneEnd ();\n\t\tVR_GbSync (\"brush: depth prepass\"); // GBTMP\n\t}\n"),
    ("\tVR_TemporalMotionWrites (0); // QVR\n\tif (pass == BP_SOLID && !translucent)\n\t\tR_WorldFragmentsEnd (true); // QVR\n",
     "\tVR_TemporalMotionWrites (0); // QVR\n\tVR_GbSync (\"brush: shading\"); // GBTMP\n"
     "\tif (pass == BP_SOLID && !translucent)\n\t\tR_WorldFragmentsEnd (true); // QVR\n"),
]
for a, b in pairs:
    assert s.count(a) == 1, (a[:60], s.count(a))
    s = s.replace(a, b)
if crlf:
    s = s.replace("\n", "\r\n")
open(P, "wb").write(s.encode("utf-8"))
print("r_world.c probed")
