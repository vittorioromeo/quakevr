// h2_rt.h -- Hexen II's statements for the C++ that FTEQCC's -cppout writes from Hexen II's progs (-Th2 -Ffte32;
// Tools/hexen2/qcc_cpp.c), on game_rt.h. h2_merge.py copies it to Quake/game/h2/h2_rt.h, and each merged Hexen II file
// includes it after game_rt.h, its globals view and game_fields.h.
//
// Each macro is one statement of uHexen2's interpreter (engine/h2shared/pr_exec.c in uHexen2 / Hexenwail), with the
// same float steps in the same order, the same memory and the same checks:
//   OP_MULSTORE_F..OP_SUBSTOREP_V (66-79)  compound stores; the pointer forms (e.f op= a) give c the new value
//   OP_FETCH_GBL_F..OP_FETCH_GBL_FNC (80-84) c = a[b], b bound-checked against the count global at a-1
//   OP_CSTATE, OP_CWSTATE (85, 86)        cycle self.frame / self.weaponframe between a and b, think = this function
//   OP_THINKTIME (87)                     a.nextthink = time + b
//   OP_BITSETSTORE_F..OP_BITCLRSTOREP_F (88-91)
//   OP_RAND0..OP_RANDV2 (92-97)           OFS_RETURN = rand() scaled; one rand() a component, x then y then z
//   OP_STATE (60) as Hexen II runs it     nextthink = time + HX_FRAME_TIME (0.05), not Quake's 0.1
//
// No macro names a member of qglobals: a file's globals view (game_gview.py) holds only the globals its code names, so
// self and time come from the engine's pr_global_struct, and the frame fields (frame, weaponframe, think, nextthink)
// from entvars_t, all of which Hexen II shares with Quake by name. The one Hexen II global the cycle states write,
// cycle_wrapped, is the merged code's first argument to QCPP_H2_CSTATE / QCPP_H2_CWSTATE (G->h2_cycle_wrapped), so the
// view has it. A state that sets nextthink tells the edict index (VR_EdictIndex_Thinks), as QCPP_STATE does: without
// that, SV_Physics's awake-edict list would miss the entity.
#pragma once

#include <stdlib.h> // rand, RAND_MAX

#ifndef HX_FRAME_TIME
	#define HX_FRAME_TIME 0.05 // (uHexen2's quakedef.h)
#endif

// The RNG Hexen II's opcodes draw from: uHexen2 calls the C library's rand(). A replay or a state hash that must be
// seeded needs this on the engine's generator; it is the one place to change.
static inline int qcpp_h2_rand ()
{
	return rand ();
}

// a vector at a global offset
static inline glm::vec3 qcpp_h2_v (const float* qg, int o)
{
	return glm::vec3 (qg[o], qg[o + 1], qg[o + 2]);
}
static inline void qcpp_h2_vset (float* qg, int o, const glm::vec3& v)
{
	qg[o] = v.x;
	qg[o + 1] = v.y;
	qg[o + 2] = v.z;
}
#define QCPP_H2_V(o)       qcpp_h2_v (qg, (o))
#define QCPP_H2_VSET(o, v) qcpp_h2_vset (qg, (o), (v))

// ---- the vector stores on globals, by offset: one component after another as pr_exec.c, so an operand that overlaps
// the destination (v *= v_x; v += w with w inside v) reads what the earlier components wrote, as in the VM ----
static inline void qcpp_h2_mulstore_vf (float* qg, int b, int a) // OP_MULSTORE_V: v *= f
{
	qg[b] *= qg[a];
	qg[b + 1] *= qg[a];
	qg[b + 2] *= qg[a];
}
static inline void qcpp_h2_addstore_v (float* qg, int b, int a)
{
	qg[b] += qg[a];
	qg[b + 1] += qg[a + 1];
	qg[b + 2] += qg[a + 2];
}
static inline void qcpp_h2_substore_v (float* qg, int b, int a)
{
	qg[b] -= qg[a];
	qg[b + 1] -= qg[a + 1];
	qg[b + 2] -= qg[a + 2];
}
#define QCPP_H2_MULSTORE_VF(b, a) qcpp_h2_mulstore_vf (qg, (b), (a))
#define QCPP_H2_ADDSTORE_V(b, a)  qcpp_h2_addstore_v (qg, (b), (a))
#define QCPP_H2_SUBSTORE_V(b, a)  qcpp_h2_substore_v (qg, (b), (a))

// ---- the pointer stores: p is OP_ADDRESS's value (a byte offset from the edicts); the edict-index watch as STOREP --
static inline float* qcpp_h2_ptr (qcvm_t* vm, int p)
{
	return (float*)((byte*)vm->edicts + p);
}
static inline void qcpp_h2_stored (qcvm_t* vm, int p)
{
	if (vm->watchpending)
		VR_EdictIndex_Stored (p);
}
#define QCPP_H2_STOREP_F_DEF(name, op)                      \
	static inline float name (qcvm_t* vm, int p, float a) \
	{                                                       \
		float* const d = qcpp_h2_ptr (vm, p);               \
		const float r = (*d op a);                          \
		qcpp_h2_stored (vm, p);                             \
		return r;                                           \
	}
QCPP_H2_STOREP_F_DEF (qcpp_h2_mulstorep_f, *=)
QCPP_H2_STOREP_F_DEF (qcpp_h2_divstorep_f, /=)
QCPP_H2_STOREP_F_DEF (qcpp_h2_addstorep_f, +=)
QCPP_H2_STOREP_F_DEF (qcpp_h2_substorep_f, -=)
#undef QCPP_H2_STOREP_F_DEF
#define QCPP_H2_MULSTOREP_F(p, a) qcpp_h2_mulstorep_f (vm, (p), (a))
#define QCPP_H2_DIVSTOREP_F(p, a) qcpp_h2_divstorep_f (vm, (p), (a))
#define QCPP_H2_ADDSTOREP_F(p, a) qcpp_h2_addstorep_f (vm, (p), (a))
#define QCPP_H2_SUBSTOREP_F(p, a) qcpp_h2_substorep_f (vm, (p), (a))

static inline glm::vec3 qcpp_h2_mulstorep_v (qcvm_t* vm, int p, float a) // OP_MULSTOREP_V: e.v *= f
{
	float* const d = qcpp_h2_ptr (vm, p);
	glm::vec3 r;
	r.x = (d[0] *= a);
	r.y = (d[1] *= a);
	r.z = (d[2] *= a);
	qcpp_h2_stored (vm, p);
	return r;
}
static inline glm::vec3 qcpp_h2_addstorep_v (qcvm_t* vm, int p, const glm::vec3& a)
{
	float* const d = qcpp_h2_ptr (vm, p);
	glm::vec3 r;
	r.x = (d[0] += a.x);
	r.y = (d[1] += a.y);
	r.z = (d[2] += a.z);
	qcpp_h2_stored (vm, p);
	return r;
}
static inline glm::vec3 qcpp_h2_substorep_v (qcvm_t* vm, int p, const glm::vec3& a)
{
	float* const d = qcpp_h2_ptr (vm, p);
	glm::vec3 r;
	r.x = (d[0] -= a.x);
	r.y = (d[1] -= a.y);
	r.z = (d[2] -= a.z);
	qcpp_h2_stored (vm, p);
	return r;
}
#define QCPP_H2_MULSTOREP_V(p, a) qcpp_h2_mulstorep_v (vm, (p), (a))
#define QCPP_H2_ADDSTOREP_V(p, a) qcpp_h2_addstorep_v (vm, (p), (a))
#define QCPP_H2_SUBSTOREP_V(p, a) qcpp_h2_substorep_v (vm, (p), (a))
// the same with c and a globals, by offset (c written a component at a time, as the VM: a c that overlaps a)
static inline void qcpp_h2_mulstorep_vo (qcvm_t* vm, float* qg, int c, int p, int a)
{
	float* const d = qcpp_h2_ptr (vm, p);
	qg[c] = (d[0] *= qg[a]);
	qg[c + 1] = (d[1] *= qg[a]);
	qg[c + 2] = (d[2] *= qg[a]);
	qcpp_h2_stored (vm, p);
}
static inline void qcpp_h2_addstorep_vo (qcvm_t* vm, float* qg, int c, int p, int a)
{
	float* const d = qcpp_h2_ptr (vm, p);
	qg[c] = (d[0] += qg[a]);
	qg[c + 1] = (d[1] += qg[a + 1]);
	qg[c + 2] = (d[2] += qg[a + 2]);
	qcpp_h2_stored (vm, p);
}
static inline void qcpp_h2_substorep_vo (qcvm_t* vm, float* qg, int c, int p, int a)
{
	float* const d = qcpp_h2_ptr (vm, p);
	qg[c] = (d[0] -= qg[a]);
	qg[c + 1] = (d[1] -= qg[a + 1]);
	qg[c + 2] = (d[2] -= qg[a + 2]);
	qcpp_h2_stored (vm, p);
}
#define QCPP_H2_MULSTOREP_VO(c, p, a) qcpp_h2_mulstorep_vo (vm, qg, (c), (p), (a))
#define QCPP_H2_ADDSTOREP_VO(c, p, a) qcpp_h2_addstorep_vo (vm, qg, (c), (p), (a))
#define QCPP_H2_SUBSTOREP_VO(c, p, a) qcpp_h2_substorep_vo (vm, qg, (c), (p), (a))

// OP_BITSETP / OP_BITCLRP: the field only, c untouched
static inline void qcpp_h2_bitsetstorep_f (qcvm_t* vm, int p, float a)
{
	float* const d = qcpp_h2_ptr (vm, p);
	*d = (int)*d | (int)a;
	qcpp_h2_stored (vm, p);
}
static inline void qcpp_h2_bitclrstorep_f (qcvm_t* vm, int p, float a)
{
	float* const d = qcpp_h2_ptr (vm, p);
	*d = (int)*d & ~((int)a);
	qcpp_h2_stored (vm, p);
}
#define QCPP_H2_BITSETSTOREP_F(p, a) qcpp_h2_bitsetstorep_f (vm, (p), (a))
#define QCPP_H2_BITCLRSTOREP_F(p, a) qcpp_h2_bitclrstorep_f (vm, (p), (a))

// ---- OP_FETCH_GBL_*: the element count is the global before the array, which the progs may write at run time ----
[[noreturn]] static inline void qcpp_h2_badindex (qcvm_t* vm, int s, int i)
{
	vm->xstatement = s;
	PR_RunError ("array index out of bounds: %d", i);
}
static inline int qcpp_h2_fetch_i (qcvm_t* vm, int base, float b, int s)
{
	const int* const gi = (const int*)vm->globals;
	const int i = (int)b;
	if (i < 0 || i > gi[base - 1] || i >= (int)vm->progs->numglobals - base)
		qcpp_h2_badindex (vm, s, i);
	return gi[base + i];
}
static inline float qcpp_h2_fetch_f (qcvm_t* vm, int base, float b, int s)
{
	return QF (qcpp_h2_fetch_i (vm, base, b, s));
}
static inline int qcpp_h2_fetch_vi (qcvm_t* vm, int base, float b, int s) // the element's offset
{
	const int* const gi = (const int*)vm->globals;
	const int i = (int)b;
	const int room = (int)vm->progs->numglobals - base; // (at least 1: the base is in the globals)
	if (i < 0 || i > gi[base - 1] || room < 3 || i > (room - 3) / 3)
		qcpp_h2_badindex (vm, s, i);
	return base + i * 3;
}
static inline glm::vec3 qcpp_h2_fetch_v (qcvm_t* vm, int base, float b, int s)
{
	return qcpp_h2_v (vm->globals, qcpp_h2_fetch_vi (vm, base, b, s));
}
static inline void qcpp_h2_fetch_vo (qcvm_t* vm, float* qg, int c, int base, float b, int s) // c a global: as the VM
{
	const int o = qcpp_h2_fetch_vi (vm, base, b, s);
	qg[c] = qg[o];
	qg[c + 1] = qg[o + 1];
	qg[c + 2] = qg[o + 2];
}
#define QCPP_H2_FETCH_GBL_I(base, b, s)     qcpp_h2_fetch_i (vm, (base), (b), (s))
#define QCPP_H2_FETCH_GBL_F(base, b, s)     qcpp_h2_fetch_f (vm, (base), (b), (s))
#define QCPP_H2_FETCH_GBL_V(base, b, s)     qcpp_h2_fetch_v (vm, (base), (b), (s))
#define QCPP_H2_FETCH_GBL_VO(c, base, b, s) qcpp_h2_fetch_vo (vm, qg, (c), (base), (b), (s))

// ---- the states: self and time from the engine's globals, the fields from entvars_t ----
static inline void qcpp_h2_state (float frame, int think)
{
	edict_t* const ed = PROG_TO_EDICT (pr_global_struct->self);
	ed->v.nextthink = pr_global_struct->time + HX_FRAME_TIME;
	ed->v.frame = frame;
	ed->v.think = think;
	VR_EdictIndex_Thinks (ed);
}
#define QCPP_H2_STATE(fr, th) qcpp_h2_state ((fr), qcpp_i (th))

// OP_CSTATE / OP_CWSTATE: the one cycle on frame or weaponframe (pr_exec.c has the two copies)
static inline void qcpp_h2_cycle (float& cycle_wrapped, bool weapon, float a, float b, int fn)
{
	edict_t* const ed = PROG_TO_EDICT (pr_global_struct->self);
	float& frame = weapon ? ed->v.weaponframe : ed->v.frame;
	const int startFrame = (int)a, endFrame = (int)b;
	ed->v.nextthink = pr_global_struct->time + HX_FRAME_TIME;
	ed->v.think = fn;
	VR_EdictIndex_Thinks (ed);
	cycle_wrapped = false;
	if (startFrame <= endFrame)
	{ // increment
		if (frame < startFrame || frame > endFrame)
			frame = startFrame;
		else
		{
			frame++;
			if (frame > endFrame)
			{
				cycle_wrapped = true;
				frame = startFrame;
			}
		}
	}
	else
	{ // decrement
		if (frame > startFrame || frame < endFrame)
			frame = startFrame;
		else
		{
			frame--;
			if (frame < endFrame)
			{
				cycle_wrapped = true;
				frame = startFrame;
			}
		}
	}
}
#define QCPP_H2_CSTATE(cw, a, b, fn)  qcpp_h2_cycle ((cw), false, (a), (b), (fn))
#define QCPP_H2_CWSTATE(cw, a, b, fn) qcpp_h2_cycle ((cw), true, (a), (b), (fn))

// OP_THINKTIME: e.nextthink = time + b, refused on the world while the server runs (as OP_ADDRESS)
static inline void qcpp_h2_thinktime (qcvm_t* vm, int e, float b, int s)
{
	edict_t* const ed = PROG_TO_EDICT (e);
	if (ed == vm->edicts && sv.state == ss_active)
		QCCpp_WorldError (s);
	ed->v.nextthink = pr_global_struct->time + b;
	VR_EdictIndex_Thinks (ed);
}
#define QCPP_H2_THINKTIME(e, b, s) qcpp_h2_thinktime (vm, qcpp_i (e), (b), (s))

// ---- OP_RAND*: the double steps of pr_exec.c, then the float ----
static inline float qcpp_h2_rand0 ()
{
	return (float)(qcpp_h2_rand () * (1.0 / RAND_MAX));
}
static inline float qcpp_h2_rand1 (float a)
{
	return (float)(qcpp_h2_rand () * (1.0 / RAND_MAX) * a);
}
static inline float qcpp_h2_rand2 (float a, float b)
{
	if (a < b)
		return (float)(a + (qcpp_h2_rand () * (1.0 / RAND_MAX) * (b - a)));
	return (float)(b + (qcpp_h2_rand () * (1.0 / RAND_MAX) * (a - b)));
}
static inline glm::vec3 qcpp_h2_randv0 ()
{
	glm::vec3 r;
	r.x = qcpp_h2_rand0 ();
	r.y = qcpp_h2_rand0 ();
	r.z = qcpp_h2_rand0 ();
	return r;
}
static inline glm::vec3 qcpp_h2_randv1 (const glm::vec3& a)
{
	glm::vec3 r;
	r.x = qcpp_h2_rand1 (a.x);
	r.y = qcpp_h2_rand1 (a.y);
	r.z = qcpp_h2_rand1 (a.z);
	return r;
}
static inline glm::vec3 qcpp_h2_randv2 (const glm::vec3& a, const glm::vec3& b)
{
	glm::vec3 r;
	r.x = qcpp_h2_rand2 (a.x, b.x);
	r.y = qcpp_h2_rand2 (a.y, b.y);
	r.z = qcpp_h2_rand2 (a.z, b.z);
	return r;
}
#define QCPP_H2_RAND0()      qcpp_h2_rand0 ()
#define QCPP_H2_RAND1(a)     qcpp_h2_rand1 ((a))
#define QCPP_H2_RAND2(a, b)  qcpp_h2_rand2 ((a), (b))
#define QCPP_H2_RANDV0()     qcpp_h2_randv0 ()
#define QCPP_H2_RANDV1(a)    qcpp_h2_randv1 ((a))
#define QCPP_H2_RANDV2(a, b) qcpp_h2_randv2 ((a), (b))
