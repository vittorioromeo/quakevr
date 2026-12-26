#!/usr/bin/env python3
"""Every shader text the game gives the OpenGL driver, before and after its OpenGL ES rewrite: what shader_move.py --prove compares.

The tree's release engine with one unit swapped: vr_glsafe.cpp also writes the texts it is given (<seq>.raw), the ones the driver gets
(<seq>.<ext>) and which programs they are linked into (index.tsv); or it gives texts from a folder their OpenGL ES form (convert()).
The engine must still have the strings: a tree from before shader_move.py --empty, or `next`.

  shader_dump.py --out <folder>          build it into <folder>/bin and make every set of runs (some 15 minutes, two games at a time)
  shader_dump.py --out <folder> --build  only build it
"""
import argparse, collections, concurrent.futures, os, re, shutil, subprocess, sys

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.normpath(os.path.join(HERE, "..", "..", "..")).replace("\\", "/")
sys.path.insert(0, os.path.dirname(HERE))
from qvrtest import KIT, find_bash
UNIT = r"CMakeFiles\qvr_client.dir\Unity\unity_qvr_cxx_vr_glsafe_cxx.cxx"
ES = "-glescompat -glesclipcontrol -shadersasync 0"
E1M1 = "map e1m1;wait60;vr_multiview_check;wait5;toggleconsole;quit"
QUEST = "vr_standalone_preset {};vr_dynres 0;vr_stereo_single 1;map e1m1;wait90;vr_multiview_check;wait5;toggleconsole;quit"
SETS = {  # name: (script, arguments)
    "pc_vr": (E1M1, ""),
    "pc_nobindless": (E1M1, "-nobindless"),
    "pc_flat": ("vr_flat_hdr_force 1;map e1m1;wait60;vr_flat_taa 1;wait30;toggleconsole;quit", "-flatscreenmode"),
    "pc_features": ("vr_stereo_single 1;r_oit 1;vr_gl_pc_forms 15;vr_spacewarp_test 1;vr_debug_particle_waste 1;map e1m1;wait90;vr_taa 1;wait20;vr_taa 0;vr_gl_probe 2;wait5;"
                    "vr_gl_probe 5;wait5;vr_models_lean 1;wait20;vr_debug_armour 128;wait20;vr_multiview_check;wait5;toggleconsole;quit", ""),
    "pc_hub": ("map start;wait90;map e1m3;wait90;map vrstart;wait120;toggleconsole;quit", ""),
    "pc_misc": ("vr_spacewarp_test 1;vr_debug_particle_waste 1;map e1m1;wait60;vr_taa 1;wait20;vr_taa 0;vr_debug_armour 128;wait20;vr_gl_probe 2;wait10;vr_gl_probe 5;wait10;"
                "toggleconsole;quit", ""),
    "pc_lean": ("vr_gl_pc_forms 1;vr_models_lean 1;map e1m1;wait60;toggleconsole;quit", ""),
    "pc_single": ("vr_stereo_single 1;map e1m1;wait120;toggleconsole;quit", ""),
    "es_vr": (E1M1, ES),
    "es_quest3": (QUEST.format(0), ES + " -glesdebug keep:views"),
    "es_quest2": (QUEST.format(2), ES + " -glesdebug keep:views -gllimits 24 4 4 24"),
}
DUMP = r"""
namespace
{
struct ShaderDump
{
    bool  looked = false;
    FILE* index  = nullptr;
    char  dir[512]{};
    int   seq = 0;
    bool  used[8192]{};
};
ShaderDump shaderDump;
decltype(GL_AttachShaderFunc) dumpRealAttach = nullptr;
decltype(GL_LinkProgramFunc)  dumpRealLink   = nullptr;
decltype(GL_UseProgramFunc)   dumpRealUse    = nullptr;
const char* dumpStep()
{
    return glsafe.total > 0 ? glsafe.steps[(glsafe.total - 1) % stepCount].text : "";
}
void APIENTRY dumpAttach(GLuint program, GLuint shader)
{
    fprintf(shaderDump.index, "A\t%u\t%u\n", program, shader);
    dumpRealAttach(program, shader);
}
void APIENTRY dumpLink(GLuint program)
{
    fprintf(shaderDump.index, "L\t%u\t%s\n", program, dumpStep());
    if (program < 8192)
    {
        shaderDump.used[program] = false;
    }
    dumpRealLink(program);
}
void APIENTRY dumpUse(GLuint program)
{
    if (program && program < 8192 && !shaderDump.used[program])
    {
        shaderDump.used[program] = true;
        fprintf(shaderDump.index, "U\t%u\t%d\n", program, glsafe.framesSinceMap);
        fflush(shaderDump.index);
    }
    dumpRealUse(program);
}
void dumpShader(unsigned shader, int count, const char* const* strings, int rawCount, const char* const* raw)
{
    if (!shaderDump.looked)
    {
        shaderDump.looked = true;
        const char* dir   = getenv("QVR_SHADER_DUMP");
        if (dir && *dir)
        {
            q_strlcpy(shaderDump.dir, dir, sizeof(shaderDump.dir));
            char path[640];
            q_snprintf(path, sizeof(path), "%s/index.tsv", dir);
            shaderDump.index = fopen(path, "wb");
        }
        if (shaderDump.index)
        {
            dumpRealAttach        = GL_AttachShaderFunc;
            dumpRealLink          = GL_LinkProgramFunc;
            dumpRealUse           = (GL_UseProgramFunc);
            GL_AttachShaderFunc   = dumpAttach;
            GL_LinkProgramFunc    = dumpLink;
            (GL_UseProgramFunc)   = dumpUse;
        }
    }
    if (!shaderDump.index)
    {
        return;
    }
    GLint type = 0;
    GL_GetShaderivFunc(shader, GL_SHADER_TYPE, &type);
    const char* ext = type == GL_VERTEX_SHADER ? "vert" : type == GL_FRAGMENT_SHADER ? "frag" : "comp";
    const int   seq = shaderDump.seq++;
    char        path[640];
    q_snprintf(path, sizeof(path), "%s/%04d.%s", shaderDump.dir, seq, ext);
    if (FILE* f = fopen(path, "wb"))
    {
        for (int k = 0; k < count; k++)
        {
            fputs(strings[k], f);
        }
        fclose(f);
    }
    q_snprintf(path, sizeof(path), "%s/%04d.raw", shaderDump.dir, seq);
    if (FILE* f = fopen(path, "wb"))
    {
        for (int k = 0; k < rawCount; k++)
        {
            fputs(raw[k], f);
        }
        fclose(f);
    }
    fprintf(shaderDump.index, "S\t%d\t%s\t%u\t%s\n", seq, ext, shader, dumpStep());
    fflush(shaderDump.index);
}
void convertAll()
{
    static bool done = false;
    const char* dir  = getenv("QVR_SHADER_CONVERT");
    if (done || !dir || !*dir)
    {
        return;
    }
    done = true;
    int n = 0;
    for (;; n++)
    {
        char path[640];
        q_snprintf(path, sizeof(path), "%s/%05d.in", dir, n);
        FILE* f = fopen(path, "rb");
        if (!f)
        {
            break;
        }
        fseek(f, 0, SEEK_END);
        const long size = ftell(f);
        fseek(f, 0, SEEK_SET);
        char*        text = static_cast<char*>(malloc(static_cast<size_t>(size) + 1));
        const size_t got  = fread(text, 1, static_cast<size_t>(size), f);
        text[got]         = 0;
        fclose(f);
        const char*      strings[1] = {text};
        const za::String es         = esShaderText(1, strings);
        q_snprintf(path, sizeof(path), "%s/%05d.out", dir, n);
        if (FILE* o = fopen(path, "wb"))
        {
            fputs(es.cStr(), o);
            fclose(o);
        }
        free(text);
    }
    Con_Printf("shader convert: %d texts\n", n);
}
} // namespace

"""


def once(text, a, b):
    if text.count(a) != 1:
        raise SystemExit(f"shader_dump.py: {text.count(a)} times in the source, not once: {a!r}")
    return text.replace(a, b)


def build(out):
    """The release engine of this tree (built before) with the dumping unit."""
    out, made = os.path.abspath(out).replace("\\", "/"), TREE + "/build/win-release"
    for d in ("src", "obj", "bin"):
        os.makedirs(f"{out}/{d}", exist_ok=True)
    with open(TREE + "/Quake/vr/vr_glsafe.cpp", encoding="utf-8") as f:
        src = f.read()
    head = 'extern "C" void VR_GLShaderSource(unsigned int shader, int count, const char* const* strings)\n{\n'
    src = once(src, head, DUMP + head + "    convertAll();\n")
    pc, es = "        GL_ShaderSourceFunc(shader, count, strings, nullptr);\n", "    GL_ShaderSourceFunc(shader, 1, &text, nullptr);\n"
    src = once(src, pc, "        dumpShader(shader, count, strings, count, strings);\n" + pc)
    src = once(src, es, "    dumpShader(shader, 1, &text, count, strings);\n" + es)
    start = "    glsafe.started = true;\n    char dir[1024];\n"  # no program binaries: every text is given again
    src = once(src, start, start.replace("\n", "\n    VR_ProgCacheFormats(0);\n", 1))
    with open(out + "/src/vr_glsafe_dump.cpp", "w", encoding="utf-8", newline="\n") as f:
        f.write(src)
    with open(made + "/CMakeCache.txt", encoding="utf-8") as f:
        cache = dict(re.findall(r"^(CMAKE_MAKE_PROGRAM|CMAKE_CXX_COMPILER_AR):\w+=(.*)$", f.read(), re.M))
    obj, exe = (out + "/obj/vr_glsafe_dump.obj").replace("/", "\\"), (out + "/bin/ironwail.exe").replace("/", "\\")
    cc = subprocess.run([cache["CMAKE_MAKE_PROGRAM"], "-C", made, "-t", "commands", "-s", UNIT.replace("\\", "/") + ".obj"], capture_output=True, text=True).stdout.strip().splitlines()[-1]
    cc = re.sub(r"\S*ccache\.exe ", "", cc).replace(" /showIncludes", "").replace(" /WX", "").replace("/Fo" + UNIT + ".obj", "/Fo" + obj)
    cc = re.sub(r"\S*unity_qvr_cxx_vr_glsafe_cxx\.cxx(?!\.)", lambda m: (out + "/src/vr_glsafe_dump.cpp").replace("/", "\\"), re.sub(r"/Fd\S+", "", cc))
    r = subprocess.run(cc.replace(" -TP ", " ").replace(" -c -- ", " -c -TP -- "), cwd=made, capture_output=True, text=True)
    if r.returncode:
        raise SystemExit("shader_dump.py: compiling: " + (r.stdout + r.stderr)[-3000:])
    with open(made + "/build.ninja", encoding="utf-8") as f:
        block = re.search(r"^build [^\n]*ironwail\.exe[^\n]*:[^\n]*\n(?:  [^\n]*\n)+", f.read(), re.M)[0]
    plain = lambda s: s.replace("$:", ":").replace("$ ", " ").replace("$$", "$")
    var = dict(re.findall(r"^  (\w+) = (.*)$", block, re.M))
    objs = [plain(i) for i in block.splitlines()[0].split(": ", 1)[1].split(" | ")[0].split(" || ")[0].split(" ")[1:]]
    objs[objs.index(UNIT + ".obj")] = obj
    with open(out + "/obj/link.rsp", "w") as f:
        f.write("\n".join(objs + [plain(var.get("LINK_PATH", "")), plain(var.get("LINK_LIBRARIES", ""))]) + "\n")
    r = subprocess.run([os.path.dirname(cache["CMAKE_CXX_COMPILER_AR"]) + "/lld-link.exe", "/nologo", "@" + out + "/obj/link.rsp", "/out:" + exe, "/implib:" + exe[:-4] + ".lib",
                        "/version:0.0", "/machine:x64", "/OPT:REF", "/OPT:NOICF", "/subsystem:windows", "/manifest:embed", "/manifestinput:" + TREE + "/Windows/QuakeVR.manifest"],
                       cwd=made, capture_output=True, text=True)
    if r.returncode:
        raise SystemExit("shader_dump.py: linking: " + (r.stdout + r.stderr)[-3000:])
    for f in os.listdir(made):
        if f.endswith((".dll", ".pak")):
            shutil.copy2(f"{made}/{f}", f"{out}/bin/{f}")
    with open(KIT + "/run.ps1", encoding="utf-8-sig", newline="") as f:
        run = once(once(f.read(), "$kit = $PSScriptRoot", f'$kit = "{KIT}"'), '$exe = Join-Path $tree "build\\win-$preset\\ironwail.exe"', f'$exe = "{exe}"')
    with open(out + "/run_dump.ps1", "w", encoding="utf-8-sig", newline="") as f:
        f.write(run)


def game(out, lane, script, extra, **env):
    out = os.path.abspath(out).replace("\\", "/")
    env = dict(os.environ, SLOTS="6", QVR_LANE=str(lane), QVR_RUN_PS1=out + "/run_dump.ps1", **env)
    r = subprocess.run([find_bash(), KIT + "/run.sh", os.path.basename(TREE), "-Draw", "-Script", script, "-Full", "-Timeout", "170", "-ExtraArgs", extra],
                       env=env, capture_output=True, text=True, errors="replace")
    return r.stdout + r.stderr


def make(out, name, lane):
    folder = os.path.abspath(f"{out}/{name}").replace("\\", "/")
    os.makedirs(folder, exist_ok=True)
    log = game(out, lane, *SETS[name], QVR_SHADER_DUMP=folder)
    with open(folder + ".log", "w", encoding="utf-8") as f:
        f.write(log)
    why = lacks(out, name)
    print(f"{name}: " + (why or f"{len(load(out, name))} programs"), flush=True)
    return f"{name}: {why}" if why else None


def convert(out, name, texts, folder):
    """{text: its OpenGL ES form} as the game makes it in that set's run."""
    folder = os.path.abspath(f"{folder}/{name}").replace("\\", "/")
    os.makedirs(folder, exist_ok=True)
    for n, text in enumerate(texts):
        with open(f"{folder}/{n:05d}.in", "w", encoding="utf-8", newline="\n") as f:
            f.write(text)
    log = game(out, 43, "toggleconsole;quit", SETS[name][1], QVR_SHADER_CONVERT=folder)
    if f"shader convert: {len(texts)} texts" not in log:
        raise SystemExit(f"shader_dump.py: {name}: the game didn't convert the {len(texts)} texts (a new --out folder?): {log[-1500:]}")
    forms = {}
    for n, text in enumerate(texts):
        with open(f"{folder}/{n:05d}.out", encoding="utf-8", newline="") as f:
            forms[text] = f.read()
    return forms


Program = collections.namedtuple("Program", "name stages")  # stages: {ext: (the text given, the text the driver got)}


def load(out, name):
    shaders, attached, programs, cache = {}, collections.defaultdict(list), [], {}

    def read(path):
        with open(path, encoding="utf-8", errors="replace", newline="") as f:
            text = f.read()
        return cache.setdefault(text, text)
    with open(f"{out}/{name}/index.tsv", encoding="utf-8", errors="replace") as index:
        for line in index:
            f = line.rstrip("\n").split("\t")
            if f[0] == "S":
                m = re.match(r"compile (.*) (vertex|fragment|compute) shader$", f[4] if len(f) > 4 else "")
                at = f"{out}/{name}/{int(f[1]):04d}."
                shaders[int(f[3])] = (f[2], (read(at + "raw"), read(at + f[2])), m[1] if m else "?")
            elif f[0] == "A":
                attached[int(f[1])].append(shaders[int(f[2])])
            elif f[0] == "L":
                st = attached.pop(int(f[1]), [])
                said = f[2][5:] if len(f) > 2 and f[2].startswith("link ") else "?"
                programs.append(Program(st[0][2] if st and st[0][2] != "?" else said, {s[0]: s[1] for s in st}))
    return programs


def lacks(out, name):
    """What is wrong with a set's run, or None."""
    try:
        with open(f"{out}/{name}.log", encoding="utf-8", errors="replace") as f:
            ended = re.search(r"^(?:exit=|TIMEOUT|run\.ps1:|ENGINE )[^\n]*", f.read(), re.M)
        if not ended or ended[0].strip() != "exit=0":
            return "the game didn't end by itself: " + (ended[0] if ended else "no exit line") + f" ({name}.log)"
        return None if load(out, name) else "no program in its index.tsv"
    except OSError as e:
        return f"{os.path.basename(e.filename)} isn't there"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", required=True)
    ap.add_argument("--build", action="store_true")
    args = ap.parse_args()
    import shader_move
    with open(f"{TREE}/{shader_move.TABLE}", encoding="utf-8") as f:
        if shader_move.is_emptied(shader_move.Mover(shader_move.Sources(TREE), shader_move.read_table(f.read()))):
            raise SystemExit("shader_dump.py: this tree's strings are empty (shader_move.py --empty): run it in a tree of a commit that has them")
    build(args.out)
    if not args.build:
        with concurrent.futures.ThreadPoolExecutor(2) as pool:
            lanes = [list(SETS)[k::2] for k in range(2)]
            jobs = [pool.submit(lambda names, lane: [make(args.out, n, lane) for n in names], names, 41 + k) for k, names in enumerate(lanes)]
            wrong = [x for job in jobs for x in job.result() if x]
        if wrong:
            raise SystemExit("shader_dump.py: not every run is whole:\n  " + "\n  ".join(wrong))
    print("done")


if __name__ == "__main__":
    main()
