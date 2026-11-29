// vr_qccpp.cpp -- runs the game code (Quake/game: the C++ converted from our QuakeC at the source switch,
// docs/vr-port/QC_TO_CPP.md). The server's progs for Quake VR's game is the built-in image (game_image.cpp: progs.dat's
// tables, without the interpreter's statements: no progs.dat is read or shipped), and every server QuakeC call runs
// its function's C++ through the function table (game_table.cpp). The game code works on the VM's memory (globals,
// edicts, strings), so saves, MP and the engine's own reads of fields and globals are as they were.
//
// A different progs (a -game mod's own progs.dat above the quakevr folder, a map package allowed one) still loads from
// its file and runs in the interpreter, VR gameplay off, until the interpreter's removal (QC_TO_CPP.md section 9): the
// game code runs only for the image it was converted with, checked at each progs load by its tables.

#include "vr_progs.hpp" // (first: glm before quakedef.h's macros)

#include "../game/game_rt.h"

extern const QCppProgs qcpp_progs;		  // game_table.cpp
extern const char qcpp_image_flavour[];   // game_image.cpp: "qvr-qc-flavour:tests", or ":release" (QVR_NO_TESTS: the
										  // tests not built in; Android/check_apk.sh and package-quakevr.ps1 check it),
extern const unsigned qcpp_image_crc;	  // progs.dat's CRC at the switch (the save header's, the welcome line's),
extern const int qcpp_image_stripped;	  // 1: without the interpreter's statements (qcvm->nobytecode),
extern const unsigned qcpp_image_size;	  // its bytes
extern const unsigned qcpp_image_words[]; // (as words: 4-aligned, as the hunk's copy)

namespace
{

struct
{
	const QCppProgs *progs; // the game code's table when the loaded progs is the built-in image, else nullptr
	bool checked;			// the match was checked since the last progs load
	bool builtinLoaded;		// the last server progs came from the built-in image
} qccpp; // seat-shared: the QC VM's game code (one VM)

void bindBuiltins (const qcvm_t *vm); // (below)

// The game code's table when the server's loaded progs is the built-in image (checked once per load: its tables, as
// a foreign progs.dat would differ in them), else nullptr. (Its string reads are the server VM's: boundProgs makes it
// the current one.)
const QCppProgs *boundProgsCheck ()
{
	if (qccpp.checked)
		return qccpp.progs;
	qccpp.checked = true;
	qccpp.progs = nullptr;
	const QCppProgs &p = qcpp_progs;
	qcvm_t *const vm = &sv.qcvm;
	if (!vm->progs || !qccpp.builtinLoaded)
		return nullptr;
	const char *why = nullptr;
	char sizes[160];
	if (vm->progs->numfunctions != p.numfunctions || (unsigned)vm->progs->numglobals != p.numglobals ||
		vm->progs->numfielddefs < p.numfields) // (the engine's own fields are added after the progs' ones:
											   // PR_MergeEngineFieldDefs)
	{
		q_snprintf (sizes, sizeof (sizes), "the sizes differ: progs %d/%d/%d, game code %d/%u/%d functions/globals/fields",
					vm->progs->numfunctions, vm->progs->numglobals, vm->progs->numfielddefs, p.numfunctions,
					p.numglobals, p.numfields);
		why = sizes;
	}
	for (int i = 0; !why && i < p.numfields; i++)
		if (vm->fielddefs[i].ofs != p.fields[i].ofs || strcmp (PR_GetString (vm->fielddefs[i].s_name), p.fields[i].name))
			why = "the fields differ";
	// (a release's test functions: no C++, their names blanked at the load, VR_QCCpp_BuiltinProgs)
	for (int i = 1; !why && i < p.numfunctions; i++)
		if (p.functions[i].fn && strcmp (PR_GetString (vm->functions[i].s_name), p.functions[i].name))
			why = "the function names differ";
	if (!why && p.numfunctions > QCPP_MAXFUNCS)
		why = "more functions than QCPP_MAXFUNCS";
	if (why)
	{
		Con_Printf ("The built-in game code is not this progs' (%s): the interpreter runs it\n", why);
		return nullptr;
	}
	bindBuiltins (vm);
	qccpp.progs = &p;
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
// game code's function, or (a foreign progs) the interpreter.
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
	PR_ExecuteProgram (fnum); // (a release's test function: QCExec_Run's error naming it)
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

// The builtins the game code calls straight (game_rt.h's qcpp_builtin), by progs function number: each one's engine
// function, set when the game code is bound to the loaded image; nullptr for a builtin the interpreter's call checks
// (an extension's: PR_CheckBuiltinExtension) or has no function for. Sized for our progs (the table's numfunctions;
// boundProgsCheck refuses a bigger one).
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

// A release (QVR_NO_TESTS): the image's test functions have no C++ (game_table.cpp's QVR_TEST_FN); their names are
// blanked in the hunk's copy, so the engine's name lookups and spawn by classname miss them as the release flavour's
// progs.dat (which had no such function) did. The function table is read before PR_LoadProgs swaps it (little-endian
// targets only, as the image itself).
void blankTestFunctions (byte *image)
{
	const dprograms_t *const h = (const dprograms_t *)image;
	dfunction_t *const f = (dfunction_t *)(image + h->ofs_functions);
	for (int i = 1; i < h->numfunctions && i < qcpp_progs.numfunctions; i++)
		if (f[i].first_statement > 0 && !qcpp_progs.functions[i].fn)
			f[i].s_name = 0;
}
} // namespace

extern "C" {

// QCExec_Run's hook (vr_qcexec.c): true when the game code ran the outermost call fnum (the server's VM on the
// built-in image). The statement count starts again for it, as the interpreter's does for each outermost or nested
// run, and is added to instr_total at the end.
qboolean VR_QCCpp_Run (func_t fnum)
{
	if (qcvm != &sv.qcvm)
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

// PR_LoadProgs's source: the server's progs.dat for Quake VR's game is the built-in image, copied to the hunk as
// COM_LoadHunkFile would (PR_LoadProgs swaps and points into it), *size its bytes, *crc progs.dat's CRC at the switch
// (the save header's, the welcome line's); nullptr: the file as before (CSQC's VM, csprogs.dat, a mod's own progs.dat
// above quakevr). The tables are progs.dat's own, so saves, MP and the name lookups match; the stripped image keeps
// only the statements vr_mdldequant reads (qc_image.py), qcvm->nobytecode.
byte *VR_QCCpp_BuiltinProgs (const char *filename, qfileofs_t *size, int *crc)
{
	if (qcvm == &sv.qcvm)
		qccpp.builtinLoaded = false;
	// the client's CSQC probe of progs.dat (host.c: a progs merging CSQC into it) while the game is Quake VR's: ours has
	// no CSQC, so none is loaded; *crc -2: refused
	if (qcvm != &sv.qcvm && !q_strcasecmp (filename, "progs.dat") && progsIsQuakeVrs ())
	{
		*crc = -2;
		return nullptr;
	}
	if (qcvm != &sv.qcvm || q_strcasecmp (filename, "progs.dat") || !progsIsQuakeVrs ())
		return nullptr;
	byte *const p = (byte *)Hunk_AllocName ((int)qcpp_image_size + 1, "progs");
	memcpy (p, qcpp_image_words, qcpp_image_size);
	p[qcpp_image_size] = 0;
	blankTestFunctions (p);
	*size = qcpp_image_size;
	*crc = (int)qcpp_image_crc;
	qcvm->nobytecode = qcpp_image_stripped != 0;
	qccpp.builtinLoaded = true;
	return p;
}

qboolean VR_QCCpp_BuiltinLoaded (void)
{
	return qccpp.builtinLoaded;
}

static void QCCpp_Info_f (void)
{
	const QCppProgs *const p = sv.active ? boundProgs () : nullptr;
	Con_Printf ("Game code: built into the engine (%d functions, %s, image CRC %04x, %u bytes): %s\n",
				qcpp_progs.numfunctions, qcpp_image_flavour, qcpp_image_crc, qcpp_image_size,
				!sv.active					 ? "no server"
				: p							 ? "running"
				: qccpp.builtinLoaded		 ? "does not match the loaded image"
											 : "a mod's own progs.dat is loaded: the interpreter runs it");
}

void VR_QCCpp_Init (void)
{
	Cmd_AddCommand ("vr_qc_cpp_info", QCCpp_Info_f);
}

} // extern "C"
