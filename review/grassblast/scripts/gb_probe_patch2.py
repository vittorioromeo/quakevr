# grassblast GBTMP: a program's first use named in the GL sync probes (removed after the diagnosis).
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


patch("Quake/vr/vr_profile.cpp", [
    ("    const za::I64 t0 = za::Clock::nowNanoseconds();\n    glGetError();\n",
     "    const za::I64 t0 = za::Clock::nowNanoseconds();\n    glGetError();\n"
     "    const za::String firsts = gbFirsts;\n    gbFirsts.clear();\n"),
    ("        Con_Printf(\"GBSYNC frame %d %s %s: %.3f ms\\n\", r_framecount, what, name, ms);",
     "        Con_Printf(\"GBSYNC frame %d %s %s: %.3f ms; first uses:%s\\n\", r_framecount, what, name, ms, firsts.cStr());"),
    ("za::Vector<const char*> gbNames;\n",
     "za::Vector<const char*> gbNames;\nza::String gbFirsts;\nza::Vector<bool> gbSeen;\n"),
    ("extern \"C\" void VR_GbSync(const char* what) // GBTMP\n",
     "extern \"C\" void VR_GbProgram(unsigned program, const char* name) // GBTMP\n{\n"
     "    qvr::profile::gbProgram(program, name);\n}\n\n"
     "extern \"C\" void VR_GbSync(const char* what) // GBTMP\n"),
    ("void gbSyncAt(const char* what)\n{\n",
     "void gbProgram(unsigned program, const char* name)\n{\n"
     "    if (gbSyncOn != 1 || !VR_OnMainThread())\n    {\n        return;\n    }\n"
     "    if (gbSeen.size() <= program)\n    {\n        gbSeen.resize(program + 64, false);\n    }\n"
     "    if (!gbSeen[program])\n    {\n        gbSeen[program] = true;\n"
     "        gbSync(\"before the first use of\", name ? name : \"?\");\n"
     "        gbFirsts += \" [\";\n        gbFirsts += name ? name : \"?\";\n        gbFirsts += \"]\";\n    }\n}\n\n"
     "void gbSyncAt(const char* what)\n{\n"),
])
patch("Quake/vr/vr_profile.hpp", [(
    "void gbSyncAt(const char* what); // GBTMP\n",
    "void gbSyncAt(const char* what); // GBTMP\nvoid gbProgram(unsigned program, const char* name);\n"),
])
patch("Quake/gl_shaders.c", [
    ("\tgl_current_program = program;\n\tGL_UseProgramFunc (program);\n",
     "\tgl_current_program = program;\n\t{ extern void VR_GbProgram (unsigned program, const char *name); VR_GbProgram (program, GL_ProgramName (program)); } // GBTMP\n"
     "\tGL_UseProgramFunc (program);\n"),
])
print("patched")
