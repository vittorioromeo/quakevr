// vr_qccpp.cpp -- runs our QuakeC as C++ (docs/vr-port/QC_TO_CPP.md): the C++ that FTEQCC's -cppout writes from the
// same compile as progs.dat (Tools/fteqcc/qcc_cpp.c), linked in when the engine is built with it (QVR_QC_CPP: the
// Visual Studio build's QvrQcCpp, 1 by default; /p:QvrQcCpp=0 or QVR_QC_CPP=0: the interpreter build). vr_qc_cpp 1
// (the C++ build's default) runs every server QuakeC call through it instead of the interpreter; 0 the interpreter.
// Both work on the same memory, so saves, MP and the engine's own reads of fields and globals don't change. The C++
// build also loads the server's progs from the built-in image (vr_qc_builtin_progs 1, its default: no progs.dat read),
// stripped of the interpreter's statements: vr_qc_cpp 0 then takes progs.dat from the next map load.
//
// The C++ is used only for the progs it was generated from: at each progs load the statements and every function's
// first statement are hashed and compared with the generated table's hash (and the function and field tables), so
// a QuakeC edit without regenerating, or another progs (a -game mod), runs in the interpreter.

#include "vr_progs.hpp" // (first: glm before quakedef.h's macros)

#include "qccpp/qccpp_rt.h"

#include "Zancle/Base/SizeT.hpp"

#ifdef QVR_QC_CPP
extern const QCppProgs qcpp_progs;
extern const char qcpp_image_flavour[];   // qc_image.cpp (Misc/quakevr/qc_convert/qc_image.py): "qvr-qc-flavour:tests"
										   // or ":release" (-DQVR_NO_TESTS: Android/check_apk.sh release checks it),
extern const unsigned qcpp_image_crc;	   // progs.dat's CRC,
extern const int qcpp_image_stripped;	   // 1: without the interpreter's statements (qcvm->nobytecode),
extern const unsigned qcpp_image_size;	   // its bytes
extern const unsigned qcpp_image_words[]; // (as words: 4-aligned, as the hunk's copy)
#define QVR_QC_CPP_DEFAULT "1" // (the C++ build: the C++ QuakeC from the built-in image, no progs.dat read)
#else
#define QVR_QC_CPP_DEFAULT "0"
#endif

extern "C" {
cvar_t vr_qc_cpp = {"vr_qc_cpp", QVR_QC_CPP_DEFAULT, CVAR_NONE};
// QC_TO_CPP.md section 6, step 2: 1 the server's progs.dat from the engine itself (the built-in image), not the file
cvar_t vr_qc_builtin_progs = {"vr_qc_builtin_progs", QVR_QC_CPP_DEFAULT, CVAR_NONE};
}

namespace
{

struct
{
	const QCppProgs *progs; // the generated progs when it matches the loaded one, else nullptr
	bool checked;			// the match was checked since the last progs load
	bool builtinLoaded;		// the last server progs came from the built-in image (vr_qc_builtin_progs)
} qccpp; // seat-shared: the QC VM's generated progs (one VM)

#ifdef QVR_QC_CPP
void bindBuiltins (const qcvm_t *vm); // (below)

unsigned fnv (unsigned h, const void *p, za::SizeT n)
{
	const unsigned char *c = static_cast<const unsigned char *> (p);
	for (za::SizeT i = 0; i < n; i++)
		h = (h ^ c[i]) * 16777619u;
	return h;
}
#endif

// The generated progs when the server's loaded progs is the one it came from (checked once per load), else nullptr.
// (Its string reads are the server VM's: boundProgs makes it the current one.)
const QCppProgs *boundProgsCheck ()
{
	if (qccpp.checked)
		return qccpp.progs;
	qccpp.checked = true;
	qccpp.progs = nullptr;
#ifdef QVR_QC_CPP
	const QCppProgs &p = qcpp_progs;
	qcvm_t *const vm = &sv.qcvm;
	if (!vm->progs)
		return nullptr;
	const char *why = nullptr;
	char sizes[160];
	// the built-in image is the same compile's (the same build wrote both): its statements are stripped, so only the
	// tables are compared
	const bool image = qccpp.builtinLoaded;
	if ((!image && vm->progs->numstatements != p.numstatements) || vm->progs->numfunctions != p.numfunctions ||
		(unsigned)vm->progs->numglobals != p.numglobals || vm->progs->numfielddefs < p.numfields) // (the engine's own
		// fields are added after the progs' ones: PR_MergeEngineFieldDefs)
	{
		q_snprintf (sizes, sizeof (sizes), "the sizes differ: progs.dat %d/%d/%d/%d, C++ %d/%d/%u/%d statements/functions/globals/fields",
					vm->progs->numstatements, vm->progs->numfunctions, vm->progs->numglobals, vm->progs->numfielddefs,
					p.numstatements, p.numfunctions, p.numglobals, p.numfields);
		why = sizes;
	}
	else
	{
		if (!image)
		{
			unsigned h = 2166136261u;
			for (int i = 0; i < p.numstatements; i++)
				h = fnv (h, &vm->statements[i], sizeof (dstatement_t));
			for (int i = 0; i < p.numfunctions; i++)
			{
				// (a builtin's number counts as 0: PR_LoadProgs renumbers builtins by name, vr_builtins.cpp too)
				const int fs = vm->functions[i].first_statement > 0 ? vm->functions[i].first_statement : 0;
				h = fnv (h, &fs, sizeof (int));
			}
			if (h != p.hash)
				why = "the code differs";
		}
		for (int i = 0; !why && i < p.numfields; i++)
			if (vm->fielddefs[i].ofs != p.fields[i].ofs || strcmp (PR_GetString (vm->fielddefs[i].s_name), p.fields[i].name))
				why = "the fields differ";
		for (int i = 1; !why && i < p.numfunctions; i++)
			if (strcmp (PR_GetString (vm->functions[i].s_name), p.functions[i].name))
				why = "the function names differ";
	}
	if (!why && p.numfunctions > QCPP_MAXFUNCS)
		why = "more functions than QCPP_MAXFUNCS";
	if (why)
	{
		Con_Printf ("vr_qc_cpp: the built-in C++ QuakeC is not this progs.dat's (%s): the interpreter runs it\n", why);
		return nullptr;
	}
	bindBuiltins (vm);
	qccpp.progs = &p;
#endif
	return qccpp.progs;
}

// boundProgsCheck with the server's VM current: the first check can come from a console command (vr_qc_cpp_info,
// with no VM current: PR_GetString crashed, qc2cpp3 on the Quest) as well as from QuakeC's first call.
const QCppProgs *boundProgs ()
{
	if (qccpp.checked)
		return qccpp.progs;
	const qvr::progs::ServerVm vm;
	return boundProgsCheck ();
}

} // namespace

// A call through a function value (self.think (), a function variable): the VM's checks, then the builtin, the
// generated function, or (a function the table lacks) the interpreter.
void QCCpp_CallDynamic (qcvm_t *vm, int fnum)
{
	if (!fnum)
		PR_RunError ("NULL function");
	dfunction_t *const f = vm->functions + fnum;
	if (f->first_statement < 0)
	{
		QCCpp_BuiltinFn (f);
		return;
	}
	const QCppProgs *const p = qccpp.progs;
	if (p && fnum < p->numfunctions && p->functions[fnum].fn)
	{
		p->functions[fnum].fn ();
		return;
	}
	PR_ExecuteProgram (fnum); // (never with a matching progs: every QuakeC function has its C++)
}

void QCCpp_Runaway (int s)
{
	if (s)
		qcvm->xstatement = s;
	PR_RunError ("runaway loop error");
}

void QCCpp_WorldError (int s)
{
	qcvm->xstatement = s;
	PR_RunError ("assignment to world entity");
}

void QCCpp_StackOverflow ()
{
	PR_RunError ("stack overflow");
}

// The builtins the C++ calls straight (qccpp_rt.h's qcpp_builtin), by progs function number: each one's engine
// function, set when the generated progs is bound to the loaded one; nullptr for a builtin the interpreter's call
// checks (an extension's: PR_CheckBuiltinExtension) or has no function for. Sized for our progs (the generated
// table's numfunctions; boundProgsCheck refuses a bigger one).
#ifdef QVR_QC_CPP
builtin_t qcpp_builtins[QCPP_MAXFUNCS]; // seat-shared: the server VM's builtins (one VM)

namespace
{
void bindBuiltins (const qcvm_t *vm)
{
	memset (qcpp_builtins, 0, sizeof (qcpp_builtins));
	for (int i = 1; i < vm->progs->numfunctions && i < QCPP_MAXFUNCS; i++)
	{
		const int b = -vm->functions[i].first_statement;
		if (b > 0 && b < vm->numbuiltins && !vm->builtin_ext[b])
			qcpp_builtins[i] = vm->builtins[b];
	}
}
} // namespace
#endif

extern "C" {

// QCExec_Run's hook (vr_qcexec.c): true when the C++ ran the outermost call fnum (the server's VM, vr_qc_cpp 1,
// the generated progs matching the loaded one). The statement count starts again for it, as the interpreter's does
// for each outermost or nested run, and is added to instr_total at the end.
qboolean VR_QCCpp_Run (func_t fnum)
{
	if ((vr_qc_cpp.value < 1.f && !qcvm->nobytecode) || qcvm != &sv.qcvm) // (no bytecode: the C++ whatever vr_qc_cpp)
		return false;
	const QCppProgs *const p = boundProgs ();
	if (!p || fnum <= 0 || fnum >= p->numfunctions || !p->functions[fnum].fn)
		return false;
	qcvm_t *const vm = qcvm;
	const int prof = vm->depth ? vm->qcpp_prof : 0;
	if (!vm->depth) // (latched per outermost call, as the profiler's own state: an entry and its exit take one path)
		vm->qcpp_slow = QCCpp_SlowPath ();
	vm->qcpp_prof = 0;
	vm->trace = false;
	p->functions[fnum].fn ();
	vm->instr_total += vm->qcpp_prof;
	vm->qcpp_prof = prof;
	return true;
}

// PR_LoadProgs: check the match again before the next call.
void VR_QCCpp_ProgsLoaded (void)
{
	qccpp.checked = false;
	qccpp.progs = nullptr;
}

#ifdef QVR_QC_CPP
// Where the server's progs.dat would come from is Quake VR's: no progs.dat above the quakevr folder in the search path
// (a mod over Quake VR with its own, "-game quakevr -game <mod>", or a map package allowed one: that one runs, in the
// interpreter, as before). Below quakevr (id1's or a mission pack's pak) or none: Quake VR's game, so the image. False
// without quakevr mounted (a broken install, a test's own folders): the file as before.
bool progsIsQuakeVrs ()
{
	unsigned int vrId = 0;
	for (const searchpath_t *s = com_searchpaths; s; s = s->next)
		if (!s->pack && !q_strcasecmp (COM_SkipPath (s->filename), "quakevr"))
		{
			vrId = s->path_id;
			break;
		}
	if (!vrId)
		return false;
	unsigned int fileId = 0;
	return !COM_FileExists ("progs.dat", &fileId) || fileId <= vrId;
}
#endif

// PR_LoadProgs's source (step 2): with vr_qc_builtin_progs 1 (the C++ build's default), the server's progs.dat for
// Quake VR's game is the built-in image, copied to the hunk as COM_LoadHunkFile would (PR_LoadProgs swaps and points
// into it), *size its bytes, *crc progs.dat's CRC (the save header's, the welcome line's); nullptr: the file as before
// (vr_qc_builtin_progs 0, CSQC's VM, csprogs.dat, a mod's own progs.dat above quakevr, an engine built without the C++
// QuakeC; and the stripped image while vr_qc_cpp is 0: the interpreter needs progs.dat's statements, the comparisons'
// runs). The tables are progs.dat's own, so saves, MP and the name lookups match; the stripped image keeps only the
// statements vr_mdldequant reads (qc_image.py), qcvm->nobytecode.
byte *VR_QCCpp_BuiltinProgs (const char *filename, qfileofs_t *size, int *crc)
{
	if (qcvm == &sv.qcvm)
		qccpp.builtinLoaded = false;
#ifdef QVR_QC_CPP
	// the client's CSQC probe of progs.dat (host.c: a progs merging CSQC into it) while the game is Quake VR's: ours has
	// no CSQC, so none is loaded (it read the whole 16.6 MB file, or id's from a pak where none ships); *crc -2: refused
	if (vr_qc_builtin_progs.value >= 1.f && qcvm != &sv.qcvm && !q_strcasecmp (filename, "progs.dat") && progsIsQuakeVrs ())
	{
		*crc = -2;
		return nullptr;
	}
	if (vr_qc_builtin_progs.value < 1.f || qcvm != &sv.qcvm || q_strcasecmp (filename, "progs.dat") ||
		(qcpp_image_stripped && vr_qc_cpp.value < 1.f) || !progsIsQuakeVrs ())
		return nullptr;
	byte *const p = (byte *)Hunk_AllocName ((int)qcpp_image_size + 1, "progs");
	memcpy (p, qcpp_image_words, qcpp_image_size);
	p[qcpp_image_size] = 0;
	*size = qcpp_image_size;
	*crc = (int)qcpp_image_crc;
	qcvm->nobytecode = qcpp_image_stripped != 0;
	qccpp.builtinLoaded = true;
	return p;
#else
	(void)filename;
	(void)size;
	(void)crc;
	return nullptr;
#endif
}

qboolean VR_QCCpp_BuiltinLoaded (void)
{
	return qccpp.builtinLoaded;
}

static void QCCpp_Info_f (void)
{
#ifdef QVR_QC_CPP
	const QCppProgs *const p = sv.active ? boundProgs () : nullptr;
	Con_Printf ("vr_qc_cpp %d: built-in C++ QuakeC %08x (%d functions, %d statements): %s\n", (int)vr_qc_cpp.value,
				qcpp_progs.hash, qcpp_progs.numfunctions, qcpp_progs.numstatements,
				!sv.active ? "no server" : p ? "matches the loaded progs" : "does not match the loaded progs");
	Con_Printf ("vr_qc_builtin_progs %d: the server's progs %s (CRC %04x, %u bytes built in, %s%s)\n",
				(int)vr_qc_builtin_progs.value,
				qccpp.builtinLoaded ? "from the built-in image (no progs.dat read)" : "from progs.dat",
				sv.active ? (unsigned)sv.qcvm.crc : qcpp_image_crc, qcpp_image_size, qcpp_image_flavour,
				qcpp_image_stripped ? ", without the interpreter's statements: the C++ runs it whatever vr_qc_cpp" : "");
#else
	Con_Printf ("vr_qc_cpp: this engine was built without the C++ QuakeC (QVR_QC_CPP)\n");
#endif
}

void VR_QCCpp_Init (void)
{
	Cvar_RegisterVariable (&vr_qc_cpp);
	Cmd_AddCommand ("vr_qc_cpp_info", QCCpp_Info_f);
	// QVR_QC_CPP_RUN=<0|1> in the environment: vr_qc_cpp's starting value (a whole test suite run in C++: every test
	// launcher passes its environment on to the game)
	if (const char *const env = getenv ("QVR_QC_CPP_RUN"))
		Cvar_SetQuick (&vr_qc_cpp, env);
	Cvar_RegisterVariable (&vr_qc_builtin_progs);
	// QVR_QC_BUILTIN_PROGS=1: the same for vr_qc_builtin_progs (a suite on the built-in image)
	if (const char *const env = getenv ("QVR_QC_BUILTIN_PROGS"))
		Cvar_SetQuick (&vr_qc_builtin_progs, env);
}

} // extern "C"
