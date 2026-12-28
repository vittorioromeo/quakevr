// vr_qccpp.cpp -- runs the game code (Quake/game: the C++ converted from our QuakeC at the source switch,
// docs/vr-port/QC_TO_CPP.md). The server's progs for Quake VR's game is built from the game's tables at each load
// (VR_QCCpp_BuiltinProgs: game_table.cpp's functions and fields, game_defs.cpp's global definitions and initial values;
// no progs.dat, no fixed image since vmimage, section 12), and every server QuakeC call runs its function's C++ through
// the function table. The game code works on the VM's memory (globals, edicts, strings), so saves, MP and the engine's
// own reads of fields and globals are as they were.
//
// There is no QuakeC interpreter (vmremove, 2026-11-29): no progs file is ever read or run. A -game mod with its own
// progs.dat above the quakevr folder is refused with the reason (VR_QCCpp_BuiltinProgs); the campaigns Quake VR plays
// (id1, the mission packs, Arcane Dimensions, Dwell...) run through the game code, their own progs.dat hidden
// (vr_gamedir.cpp). CSQC (csprogs.dat) is not supported.

#include "q_types.h"
#include "crc.h"
#include "progdefs.h"
#include "q_defs.h"
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "progs_private.h"
#include "server.h"
#include "console.h"
#include "host.h"
#include "vr_tracy.h"      // (VR_TracyQC: the engine's entry into a game function)
#include "vr_svtickprof.h" // (the tick profiler's part: the same entry)
#include "vr_progs.hpp"    // (first: glm before quakedef.h's macros)

#include "../game/game_rt.h"

#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strrchr.hpp"

extern const QCppProgs qcpp_progs;           // game_table.cpp
extern const QCppDefs  qcpp_defs;            // game_defs.cpp
extern const char      qcpp_image_flavour[]; // game_table.cpp: "qvr-qc-flavour:tests", or ":release" (QVR_NO_TESTS: the
                                        // tests not built in; Android/check_apk.sh and package-quakevr.ps1 check it)
extern "C" int VR_SkipSearchPath(const char* filename, const char* path); // (vr_gamedir.cpp; vr_api.h)

namespace
{

struct
{
    const QCppProgs* progs;   // the game code's table when the loaded progs is the one built from it, else nullptr
    bool             checked; // bound since the last progs load
    bool             builtinLoaded; // the last server progs was built from the tables
    unsigned         crc;  // the built progs' CRC (the save header's, the welcome line's; the same at every build)
    unsigned         size; // its bytes
} qccpp;                   // seat-shared: the QC VM's game code (one VM)

void bindBuiltins(const qcvm_t* vm); // (below)

// The game code's table when the server's loaded progs was built from it (bound once per load: the builtins), else
// nullptr. (Its string reads are the server VM's: boundProgs makes it the current one.)
const QCppProgs* boundProgsCheck()
{
    if (qccpp.checked)
        return qccpp.progs;
    qccpp.checked    = true;
    qccpp.progs      = nullptr;
    qcvm_t* const vm = &sv.qcvm;
    if (!vm->progs || !qccpp.builtinLoaded)
        return nullptr;
    if (qcpp_progs.numfunctions > QCPP_MAXFUNCS)
    {
        Con_Printf("The game code has more functions than QCPP_MAXFUNCS (%d): it cannot run\n", QCPP_MAXFUNCS);
        return nullptr;
    }
    bindBuiltins(vm);
    qccpp.progs = &qcpp_progs;
    return qccpp.progs;
}

// boundProgsCheck with the server's VM current: the first check can come from a console command (vr_qc_cpp_info,
// with no VM current: PR_GetString crashed, qc2cpp3 on the Quest) as well as from QuakeC's first call.
const QCppProgs* boundProgs()
{
    if (qccpp.checked)
        return qccpp.progs;
    const qvr::progs::ServerVm vm;
    return boundProgsCheck();
}

} // namespace

// The C++ of the table's function fnum; a frame function's row plays its frame (game_ent.h's Frame).
static void runFunction(const QCppProgs& p, int fnum)
{
    const QCppFn fn = p.functions[fnum].fn;
    if (fn == &qct::frameStep)
        QCCpp_PlayFrame(fnum);
    else
        fn();
}

// A call through a function value (self.think (), a function variable): the VM's checks, then the builtin or the
// game code's function.
void QCCpp_CallDynamic(qcvm_t* vm, int fnum)
{
    if (!fnum)
        PR_RunError("NULL function");
    dfunction_t* const f = vm->functions + fnum;
    if (f->first_statement < 0)
    {
        QCCpp_BuiltinFn(f);
        return;
    }
    const QCppProgs* const p = qccpp.progs;
    if (p && fnum < p->numfunctions && p->functions[fnum].fn)
    {
        runFunction(*p, fnum);
        return;
    }
    PR_RunError("%s: no C++ for it (a test function in a release build)", PR_GetString(f->s_name));
}

void QCCpp_Runaway(int s)
{
    if (s)
        qcvm->xstatement = s;
    PR_RunError("runaway loop error");
}

void QCCpp_WorldError(int s)
{
    qcvm->xstatement = s;
    PR_RunError("assignment to world entity");
}

void QCCpp_ArrayError(float index, int size)
{
    PR_RunError("bounds check failed (0 <= %g < %d)", index, size);
}

void QCCpp_StackOverflow()
{
    PR_RunError("stack overflow");
}

// The texts the game code names (game_types.h's QS ("text")) stand behind the tables' names in the string table, each
// put there at its first use after a load: a fixed offset for as long as the progs is loaded, one for equal texts (the
// QuakeC's string immediates were so too). A text past the room is an engine string (a literal: it lives as long).
namespace
{
constexpr int textRoom  = 1 << 20;
constexpr int textSlots = 1 << 15;
struct
{
    char* strings;          // the loaded progs' string table
    int   next, end;        // its free room, as offsets
    int   count;            // the texts put
    int   slots[textSlots]; // by the text's hash: its offset, 0 for none
} texts;                    // seat-shared: the server VM's texts (one VM)
} // namespace
unsigned qcpp_textload = 0; // seat-shared: the server progs' loads so far (one VM)

int QCCpp_Text(const char* text)
{
    if (!*text)
        return 1; // (an immediate's empty text: buildProgs)
    unsigned hash = 2166136261u;
    int      size = 1;
    for (const char* c = text; *c; ++c, ++size)
        hash = (hash ^ static_cast<unsigned char>(*c)) * 16777619u;
    char* const strings = texts.strings;
    int         slot    = static_cast<int>((hash ^ (hash >> 15)) % textSlots);
    for (; texts.slots[slot]; slot = (slot + 1) % textSlots)
        if (!ZA_STRCMP(strings + texts.slots[slot], text))
            return texts.slots[slot];
    if (size > texts.end - texts.next || texts.count >= textSlots * 3 / 4)
        return PR_SetEngineString(text);
    const int at = texts.next;
    ZA_MEMCPY(strings + at, text, size);
    texts.next += size;
    texts.count++;
    texts.slots[slot] = at;
    return at;
}

// The builtins the game code calls straight (game_rt.h's qcpp_builtin), by progs function number: each one's engine
// function, set when the game code is bound to the loaded image; nullptr for a builtin the interpreter's call checks
// (an extension's: PR_CheckBuiltinExtension) or has no function for. Sized for our progs (the table's numfunctions;
// boundProgsCheck refuses a bigger one).
builtin_t qcpp_builtins[QCPP_MAXFUNCS]; // seat-shared: the server VM's builtins (one VM)

namespace
{
void bindBuiltins(const qcvm_t* vm)
{
    ZA_MEMSET(qcpp_builtins, 0, sizeof(qcpp_builtins));
    for (int i = 1; i < vm->progs->numfunctions && i < QCPP_MAXFUNCS; i++)
    {
        const int b = -vm->functions[i].first_statement;
        if (b > 0 && b < vm->numbuiltins && !QCVM_PRIVATE(vm)->builtin_ext[b])
            qcpp_builtins[i] = vm->builtins[b];
    }
}

// A mod's own progs.dat: the game folder of a progs.dat above the quakevr folder in the search path (a mod over Quake
// VR, "-game quakevr -game <mod>": its folder or one of its paks), into out; false when every progs.dat is Quake VR's
// game (below quakevr: id1's or a mission pack's pak, whose game the built-in code is; a campaign's own, hidden by
// VR_SkipSearchPath: AD's, Dwell's) or quakevr is not mounted (a broken install, a test's own folders: the built-in
// game code still runs). Each path is looked at itself (not COM_FileExists: the first match may be quakevr's own stale
// progs.dat of an older install).
bool modProgs(char* out, size_t outsize)
{
    bool vrMounted = false;
    for (const searchpath_t* s = com_searchpaths; s; s = s->next)
        if (!s->pack && !q_strcasecmp(COM_SkipPath(s->filename), "quakevr"))
            vrMounted = true;
    if (!vrMounted)
        return false;
    for (const searchpath_t* s = com_searchpaths; s; s = s->next)
    {
        const char* const path = s->pack ? s->pack->filename : s->filename;
        if (!s->pack && !q_strcasecmp(COM_SkipPath(s->filename), "quakevr"))
            return false; // (quakevr reached: below it is the stock game's)
        if (VR_SkipSearchPath("progs.dat", path))
            continue;
        bool has = false;
        if (s->pack)
        {
            for (int i = 0; i < s->pack->numfiles && !has; i++)
                has = !q_strcasecmp(s->pack->files[i].name, "progs.dat");
        }
        else
            has = Sys_FileType(va("%s/progs.dat", s->filename)) == FS_ENT_FILE;
        if (!has)
            continue;
        char dir[MAX_OSPATH];
        q_strlcpy(dir, path, sizeof(dir));
        if (s->pack) // (the pak's folder)
            if (char* const slash = ZA_STRRCHR(dir, '/'))
                *slash = 0;
        q_strlcpy(out, COM_SkipPath(dir), outsize);
        return true;
    }
    return false;
}

// The server's progs, built from the game's tables into the hunk in progs.dat's layout (FTE's 32-bit kind, as
// PR_LoadProgs reads it): the functions (a release's test functions, without C++, nameless: the engine's name lookups
// and spawn by classname miss them as the release flavour's progs did), the field and global definitions, the string
// table (offset 0 "", 1 an empty text's, then each name and string value in table order: the globals' string values
// point into it; then room for the code's texts, QCCpp_Text), the globals with their initial values, and one statement
// (statement 0: the game code has none). *size its bytes.
byte* buildProgs(int* size)
{
    const QCppProgs& P        = qcpp_progs;
    const QCppDefs&  D        = qcpp_defs;
    const auto       named    = [&](int i) { return P.functions[i].first.n <= 0 || P.functions[i].fn; };
    size_t           strbytes = 2;
    const auto       count    = [&](const char* s)
    {
        if (s && *s)
            strbytes += ZA_STRLEN(s) + 1;
    };
    for (int i = 0; i < P.numfunctions; i++)
        if (named(i))
            count(P.functions[i].name);
    for (int i = 0; i < P.numfields; i++)
        count(P.fields[i].name);
    for (int i = 0; i < D.numglobaldefs; i++)
        count(D.globaldefs[i].name);
    for (int i = 0; i < D.numstrings; i++)
        for (const char* s : D.strings[i].v)
            count(s);
    texts      = {};
    texts.next = static_cast<int>(strbytes);
    strbytes += textRoom;
    texts.end = static_cast<int>(strbytes) - 1;
    qcpp_textload++;

    dprograms_t h{};
    int         ofs  = (int)(sizeof(dprograms_t) + sizeof(dprograms_ext_t));
    h.ofs_statements = ofs;
    h.numstatements  = 1;
    ofs += (int)sizeof(dstatement_t);
    h.ofs_globaldefs = ofs;
    h.numglobaldefs  = D.numglobaldefs;
    ofs += D.numglobaldefs * (int)sizeof(ddef_t);
    h.ofs_fielddefs = ofs;
    h.numfielddefs  = P.numfields;
    ofs += P.numfields * (int)sizeof(ddef_t);
    h.ofs_functions = ofs;
    h.numfunctions  = P.numfunctions;
    ofs += P.numfunctions * (int)sizeof(dfunction_t);
    h.ofs_strings = ofs;
    h.numstrings  = (int)strbytes;
    ofs += (int)((strbytes + 3) & ~(size_t)3);
    h.ofs_globals = ofs;
    h.numglobals  = (int)D.numglobals;
    ofs += (int)D.numglobals * 4;
    h.version      = PROG_EXTENDEDVERSION;
    h.crc          = PROGHEADER_CRC;
    h.entityfields = (int)P.entityfields;

    byte* const p = (byte*)Hunk_AllocName(ofs + 1, "progs"); // (zeroed)
    ZA_MEMCPY(p, &h, sizeof(h));
    dprograms_ext_t ext{};
    ext.secondaryversion = PROG_SECONDARYVERSION32;
    ZA_MEMCPY(p + sizeof(h), &ext, sizeof(ext));

    char* const strings = (char*)p + h.ofs_strings;
    texts.strings       = strings;
    int        sp       = 2;
    const auto put      = [&](const char* s) -> int
    {
        if (!s || !*s)
            return 0;
        const int    o = sp;
        const size_t n = ZA_STRLEN(s) + 1;
        ZA_MEMCPY(strings + sp, s, n);
        sp += (int)n;
        return o;
    };
    dfunction_t* const fns = (dfunction_t*)(p + h.ofs_functions);
    for (int i = 0; i < P.numfunctions; i++)
    {
        const QCppFunction& f  = P.functions[i];
        fns[i].first_statement = i ? f.first.n : 0;
        fns[i].parm_start      = f.parm_start;
        fns[i].locals          = f.locals;
        fns[i].s_name          = named(i) ? put(f.name) : 0;
        fns[i].numparms        = f.numparms;
        ZA_MEMCPY(fns[i].parm_size, f.parm_size, sizeof(fns[i].parm_size));
    }
    ddef_t* const fields = (ddef_t*)(p + h.ofs_fielddefs);
    for (int i = 0; i < P.numfields; i++)
    {
        if (P.fields[i].ofs >= P.entityfields)
            Sys_Error("game_table.cpp: field %s at %u, past qfields (%u ints)", P.fields[i].name, P.fields[i].ofs, P.entityfields);
        fields[i] = ddef_t{P.fields[i].type, P.fields[i].ofs, put(P.fields[i].name)};
    }
    ddef_t* const globaldefs = (ddef_t*)(p + h.ofs_globaldefs);
    for (int i = 0; i < D.numglobaldefs; i++)
    {
        const QCppDef& d = D.globaldefs[i];
        if (d.ofs + ((d.type & ~DEF_SAVEGLOBAL) == ev_vector ? 3u : 1u) > D.numglobals)
            Sys_Error("game_defs.cpp: global %s at %u, past qglobals (%u ints)", d.name, d.ofs, D.numglobals);
        globaldefs[i] = ddef_t{d.type, d.ofs, put(d.name)};
    }
    int* const globals = (int*)(p + h.ofs_globals);
    const auto at      = [&](unsigned o) -> int&
    {
        if (o >= D.numglobals)
            Sys_Error("game_defs.cpp: an initial value at %u, past qglobals (%u ints)", o, D.numglobals);
        return globals[o];
    };
    const auto fill = [&](const auto* rows, int n, const auto& value) // (a slot's 0 stands for none)
    {
        for (int i = 0; i < n; i++)
            for (unsigned k = 0; k < 16; k++)
                if (const int v = value(rows[i].v[k]))
                    at(rows[i].ofs + k) = v;
    };
    fill(D.floats, D.numfloats, [](float v) { return __builtin_bit_cast(int, v); });
    fill(D.ints, D.numints, [](int v) { return v; });
    fill(D.strings, D.numstrings, [&](const char* s) { return !s ? 0 : *s ? put(s) : 1; });
    *size = ofs;
    return p;
}
} // namespace

extern "C"
{

    // PR_ExecuteProgramRun's hook (pr_exec_run.c): true when the game code ran the outermost call fnum (the server's VM on the
    // built-in image). The loop iteration count (the runaway check) starts again for it, as the interpreter's statement
    // count did for each outermost or nested run. Tracy: a zone named by the function (the engine's entry into the
    // game: a think, touch, use, spawn function, client hook), from the per-function locations VR_TracyQCProgs built.
    qboolean VR_QCCpp_Run(func_t fnum)
    {
        if (qcvm != &sv.qcvm)
            return false;
        const QCppProgs* const p = boundProgs();
        if (!p || fnum <= 0 || fnum >= p->numfunctions || !p->functions[fnum].fn)
            return false;
        qcvm_t* const vm    = qcvm;
        const int     iters = vm->qcpp_iters;
        vm->qcpp_iters      = 0;
        vm->trace           = false;
        VR_TracyQC(vm, vm->functions, fnum);
        {
            const SvProfScope prof(SVP_COUNT + fnum);
            runFunction(*p, fnum);
        }
        VR_TracyQCEnd();
        vm->qcpp_iters = iters;
        return true;
    }

    // PR_LoadProgs: check the match again before the next call.
    void VR_QCCpp_ProgsLoaded(void)
    {
        qccpp.checked = false;
        qccpp.progs   = nullptr;
    }

    // PR_LoadProgs's source: the server's progs.dat is built from the game's tables into the hunk (buildProgs:
    // PR_LoadProgs swaps and points into it), *size its bytes, *crc its CRC (the save header's, the welcome line's).
    // Its names are the tables', so saves (by name), MP and the engine's name lookups match. nullptr for anything else:
    // CSQC (csprogs.dat, or a progs.dat merging it: not supported), and a mod's own progs.dat, refused with the reason
    // (fatal: the server's, Host_Error).
    byte* VR_QCCpp_BuiltinProgs(const char* filename, qfileofs_t* size, int* crc, qboolean fatal)
    {
        if (qcvm == &sv.qcvm)
            qccpp.builtinLoaded = false;
        if (qcvm != &sv.qcvm || q_strcasecmp(filename, "progs.dat"))
            return nullptr;
        char mod[MAX_QPATH];
        if (modProgs(mod, sizeof(mod)))
        {
            Con_Printf(
                "\n%s has its own game code (progs.dat). Quake VR cannot run it: there is no QuakeC interpreter, its "
                "game (with the VR gameplay) is built into the engine. It plays Quake, the mission packs (Scourge of "
                "Armagon, Dissolution of Eternity), the campaigns of its Campaigns menu (Arcane Dimensions, Dwell "
                "v2.2...) and maps that need no progs.dat of their own (docs/vr-port/QC_TO_CPP.md).\n\n",
                mod);
            if (fatal)
                Host_Error("%s's progs.dat is not supported: Quake VR has no QuakeC interpreter (see the console)", mod);
            return nullptr;
        }
        int         bytes = 0;
        byte* const p     = buildProgs(&bytes);
        if (!qccpp.crc) // (the tables are the exe's: the same bytes at every build)
            qccpp.crc = CRC_Block(p, bytes) | 0x10000u;
        qccpp.size          = (unsigned)bytes;
        *size               = bytes;
        *crc                = (int)(qccpp.crc & 0xffff);
        qccpp.builtinLoaded = true;
        return p;
    }

    static void QCCpp_Info_f(void)
    {
        const QCppProgs* const p = sv.active ? boundProgs() : nullptr;
        Con_Printf("Game code: built into the engine (%d functions, %u globals, %d fields, %s, progs CRC %04x, %u bytes): %s\n",
                   qcpp_progs.numfunctions,
                   qcpp_defs.numglobals,
                   qcpp_progs.numfields,
                   qcpp_image_flavour,
                   qccpp.crc & 0xffff,
                   qccpp.size,
                   !sv.active ? "no server"
                   : p        ? "running"
                              : "not bound to the loaded progs");
    }

    void VR_QCCpp_Init(void)
    {
        Cmd_AddCommand("vr_qc_cpp_info", QCCpp_Info_f);
    }

} // extern "C"
