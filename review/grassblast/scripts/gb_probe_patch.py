# grassblast GBTMP: GL sync probes in the world draw (removed after the diagnosis).
T = "C:/OHWorkspace/qvr-agents/round25/"


def patch(path, pairs):
    raw = open(T + path, "rb").read()
    crlf = b"\r\n" in raw
    s = raw.decode("utf-8").replace("\r\n", "\n")
    for a, b in pairs:
        assert s.count(a) == 1, (path, a, s.count(a))
        s = s.replace(a, b)
    if crlf:
        s = s.replace("\n", "\r\n")
    open(T + path, "wb").write(s.encode("utf-8"))


patch("Quake/vr/vr_profile.cpp", [(
    "extern \"C\" int vr_glpass_trace = 0;",
    "extern \"C\" void VR_GbSync(const char* what) // GBTMP\n{\n    qvr::profile::gbSyncAt(what);\n}\n\n"
    "extern \"C\" int vr_glpass_trace = 0;"),
    ("void begin(const char* name, bool gpu)\n{\n    VR_TracyBegin(name, gpu);",
     "void gbSyncAt(const char* what)\n{\n    gbSync(\"at\", what);\n}\n\n"
     "void begin(const char* name, bool gpu)\n{\n    VR_TracyBegin(name, gpu);"),
])
patch("Quake/vr/vr_profile.hpp", [(
    "class Scope\n{",
    "void gbSyncAt(const char* what); // GBTMP\n\nclass Scope\n{"),
])
patch("Quake/r_world.c", [
    ("static void R_DrawBrushModels_Real (entity_t **ents, int count, brushpass_t pass, qboolean translucent)\n",
     "void VR_GbSync (const char *what); // GBTMP\n"
     "static void R_DrawBrushModels_Real (entity_t **ents, int count, brushpass_t pass, qboolean translucent)\n"),
    ("\tVR_TracyBegin (\"brush state and instances upload\", 0);",
     "\tVR_GbSync (\"brush: before state\"); // GBTMP\n\tVR_TracyBegin (\"brush state and instances upload\", 0);"),
    ("\tVR_GeomodBoxesBind (); // QVR: the carved world's boxes (vr/vr_geomod_draw.cpp): their buffer on binding 11, uploaded",
     "\tVR_GbSync (\"brush: state, instances\"); // GBTMP\n"
     "\tVR_GeomodBoxesBind (); VR_GbSync (\"brush: boxes bind\"); // QVR: the carved world's boxes (vr/vr_geomod_draw.cpp): their buffer on binding 11, uploaded"),
    ("\t\tR_ResetBModelCalls (program);\n\t\tVR_GPUZoneEnd ();\n\t}\n",
     "\t\tR_ResetBModelCalls (program);\n\t\tVR_GPUZoneEnd ();\n\t\tVR_GbSync (\"brush: depth prepass\"); // GBTMP\n\t}\n"),
    ("\tVR_TemporalMotionWrites (0); // QVR\n\tif (pass == BP_SOLID && !translucent)\n\t\tR_WorldFragmentsEnd (true); // QVR\n",
     "\tVR_TemporalMotionWrites (0); // QVR\n\tVR_GbSync (\"brush: shading\"); // GBTMP\n"
     "\tif (pass == BP_SOLID && !translucent)\n\t\tR_WorldFragmentsEnd (true); // QVR\n"),
])
print("patched")
