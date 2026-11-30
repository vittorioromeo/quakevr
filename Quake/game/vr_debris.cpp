// vr_debris.cpp -- the game code of QuakeC's vr_debris.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_debris.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int setmodel = 4;
constexpr int traceline = 15;
constexpr int setorigin = 3;
constexpr int debrisplace = 137;
constexpr int remove = 14;
constexpr int debrisplan = 134;
constexpr int spawn = 13;
constexpr int debrismodel = 135;
constexpr int debrisput = 136;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Debris_Precache = 1531;
constexpr int VR_Debris_Sound = 1532;
constexpr int VR_Debris_Is = 1533;
constexpr int VR_Debris_Impact = 1534;
constexpr int VR_Debris_Touch = 1535;
constexpr int VR_Debris_Setup = 1536;
constexpr int vr_debris_piece = 1537;
constexpr int VR_Debris_Frame = 1538;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_debris.qc:16
void VR_Debris_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Debris_Precache, 3);
	// vr_debris_done = FALSE;
	G->vr_debris_done = G->cVR_OffHand;
	// precache_model("progs/vr_rock1.mdl");
	I(OFS_PARM0) = QSTR(53712, "progs/vr_rock1.mdl");
	QCPP_BUILTIN(139172, 1, 19); // precache_model
	// precache_model("progs/vr_rock2.mdl");
	I(OFS_PARM0) = QSTR(53713, "progs/vr_rock2.mdl");
	QCPP_BUILTIN(139174, 1, 19); // precache_model
	// precache_model("progs/vr_rock3.mdl");
	I(OFS_PARM0) = QSTR(53714, "progs/vr_rock3.mdl");
	QCPP_BUILTIN(139176, 1, 19); // precache_model
	// precache_model("progs/vr_rock4.mdl");
	I(OFS_PARM0) = QSTR(55056, "progs/vr_rock4.mdl");
	QCPP_BUILTIN(139178, 1, 19); // precache_model
	// precache_model("progs/vr_rock5.mdl");
	I(OFS_PARM0) = QSTR(55057, "progs/vr_rock5.mdl");
	QCPP_BUILTIN(139180, 1, 19); // precache_model
	// precache_model("progs/vr_brick1.mdl");
	I(OFS_PARM0) = QSTR(55058, "progs/vr_brick1.mdl");
	QCPP_BUILTIN(139182, 1, 19); // precache_model
	// precache_model("progs/vr_brick2.mdl");
	I(OFS_PARM0) = QSTR(55059, "progs/vr_brick2.mdl");
	QCPP_BUILTIN(139184, 1, 19); // precache_model
	// precache_model("progs/vr_brick3.mdl");
	I(OFS_PARM0) = QSTR(55060, "progs/vr_brick3.mdl");
	QCPP_BUILTIN(139186, 1, 19); // precache_model
	// precache_model("progs/vr_brick4.mdl");
	I(OFS_PARM0) = QSTR(55061, "progs/vr_brick4.mdl");
	QCPP_BUILTIN(139188, 1, 19); // precache_model
	// precache_model("progs/vr_explosion_debris.mdl"); // an explosion's chunks (the engine's: vr_explosiondebris.cpp)
	I(OFS_PARM0) = QSTR(55062, "progs/vr_explosion_debris.mdl");
	QCPP_BUILTIN(139190, 1, 19); // precache_model
	// precache_sound("vr/rock1.wav"); // a stone's thud (Misc/quakevr/make_sounds.py)
	I(OFS_PARM0) = QSTR(55063, "vr/rock1.wav");
	QCPP_BUILTIN(139192, 1, 18); // precache_sound
	// precache_sound("vr/rock2.wav");
	I(OFS_PARM0) = QSTR(55064, "vr/rock2.wav");
	QCPP_BUILTIN(139194, 1, 18); // precache_sound
	// precache_sound("vr/rock3.wav");
	I(OFS_PARM0) = QSTR(55065, "vr/rock3.wav");
	QCPP_BUILTIN(139196, 1, 18); // precache_sound
	// precache_sound("vr/brick1.wav"); // a brick's clack
	I(OFS_PARM0) = QSTR(55066, "vr/brick1.wav");
	QCPP_BUILTIN(139198, 1, 18); // precache_sound
	// precache_sound("vr/brick2.wav");
	I(OFS_PARM0) = QSTR(55067, "vr/brick2.wav");
	QCPP_BUILTIN(139200, 1, 18); // precache_sound
	// precache_sound("vr/brick3.wav");
	I(OFS_PARM0) = QSTR(55068, "vr/brick3.wav");
	QCPP_BUILTIN(139202, 1, 18); // precache_sound
	// };
}

// vr_debris.qc:38
int VR_Debris_Sound (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Debris_Sound, 1);
	float k;
	int ternary, ternary_77502, ternary_77503, ternary_77504;
	// float k = floor(random() * 3);
	k = qbi::floor(qbi::random() * 3.0f);
	// if(e.vr_debris == 2)
	if (E(e)->vr_debris == 2.0f)
	{
		// return k < 1 ? "vr/brick1.wav" : (k < 2 ? "vr/brick2.wav" : "vr/brick3.wav");
		if (k < 1.0f)
		{
			ternary = QSTR(55066, "vr/brick1.wav");
			return ternary;
		}
		if (k < 2.0f)
		{
			ternary_77502 = QSTR(55067, "vr/brick2.wav");
		}
		else
		{
			ternary_77502 = QSTR(55068, "vr/brick3.wav");
		}
		ternary = ternary_77502;
		return ternary;
	}
	// return k < 1 ? "vr/rock1.wav" : (k < 2 ? "vr/rock2.wav" : "vr/rock3.wav");
	if (k < 1.0f)
	{
		ternary_77503 = QSTR(55063, "vr/rock1.wav");
		return ternary_77503;
	}
	if (k < 2.0f)
	{
		ternary_77504 = QSTR(55064, "vr/rock2.wav");
	}
	else
	{
		ternary_77504 = QSTR(55065, "vr/rock3.wav");
	}
	ternary_77503 = ternary_77504;
	return ternary_77503;
}

// vr_debris.qc:49
float VR_Debris_Is (int e)
{
	const FnFrame frame (fnum::VR_Debris_Is, 3);
	// return e.vr_debris > 0;
	return E(e)->vr_debris > 0.0f;
}

// vr_debris.qc:57
void VR_Debris_Impact (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Debris_Impact, 2);
	const Ent self = game::self ();
	float t0;
	// if(xSpeed < 1.5 || time < self.vr_debris_sound + 0.1)
	if (xSpeed < 1.5f || G->time < (self->vr_debris_sound + 0.100000001f))
	{
		// return;
		return;
	}
	// self.vr_debris_sound = time;
	self.set (&qfields::vr_debris_sound, G->time);
	// if(cvar_hget(cvarh_developer)) dprint(sprintf("debris: %s knocks at %.1f m/s\n", self.classname, xSpeed));
	t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55069, "debris: %s knocks at %.1f m/s\n"), self->classname.bits (), xSpeed));
	}
	// };
}

// vr_debris.qc:69
void VR_Debris_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Debris_Touch, 1);
	// forcegrabbable_touch();
	QCPP_CALL(139257, 0, qct::forcegrabbable_touch);
	// };
}

// vr_debris.qc:74
void VR_Debris_Setup (int e, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Debris_Setup, 2);
	int ternary;
	// e.classname = kind == 2 ? "vr_brick" : "vr_rock";
	if (kind == 2.0f)
	{
		ternary = QSTR(55070, "vr_brick");
	}
	else
	{
		ternary = QSTR(55071, "vr_rock");
	}
	Ent (e).set (&qfields::classname, game::Str (ternary));
	// e.vr_debris = kind;
	Ent (e).set (&qfields::vr_debris, kind);
	// e.movetype = MOVETYPE_TOSS;
	Ent (e).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// e.solid = SOLID_NOT_BUT_TOUCHABLE;
	Ent (e).set (&qfields::solid, G->AID_LAVA_NAILS_);
	// e.flags = e.flags | FL_FORCEGRABBABLE | FL_EASYHANDTOUCH;
	Ent (e).set (&qfields::flags, (float)((int)(float)((int)E(e)->flags | (int)G->FL_FORCEGRABBABLE_) | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// e.touch = VR_Debris_Touch;
	Ent (e).set (&qfields::touch, G->VR_Debris_Touch);
	// e.handtouch = SUB_Null; // nothing to take (VR_Carry_Setup keeps it as carry_use)
	Ent (e).set (&qfields::handtouch, G->SUB_Null);
	// e.throwhit = QVR_THROWHIT_HIT;
	Ent (e).set (&qfields::throwhit, G->TRUE_);
	// e.owner = world;
	Ent (e).set (&qfields::owner, G->world);
	// SetThrownWeaponDealDamage(e, FALSE);
	qc::SetThrownWeaponDealDamage(e, G->cVR_OffHand);
	// SetThrownWeaponDisappearOnHit(e, FALSE);
	qc::SetThrownWeaponDisappearOnHit(e, G->cVR_OffHand);
	// VR_Carry_Setup(e); // carried, nudged, thrown; a rigid body (vr_rigid 1)
	qc::VR_Carry_Setup(e);
	// e.vr_impact = VR_Debris_Impact;
	Ent (e).set (&qfields::vr_impact, G->VR_Debris_Impact);
	// };
}

/*QUAKED vr_debris_piece (0.6 0.5 0.4) (-6 -6 0) (6 6 8)
Quake VR: one of the rocks or bricks that lie about the maps, placed by hand (the firing range's prop table): taken,
thrown and swung as they are, and tuned in Held Object Offsets. "model": progs/vr_rock1.mdl to vr_rock5.mdl, or
progs/vr_brick1.mdl (whole), vr_brick2.mdl (chipped), vr_brick3.mdl (a half), vr_brick4.mdl (a broken piece); the
first rock if not given. "angle": its yaw; "skin": which of its skins. Its size is the pieces' (vr_world_scale); it
rests on whatever is below its origin (within 128 units). Placed whatever Rocks and Bricks' options are.
*/
// vr_debris.qc:98
void vr_debris_piece ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_debris_piece, 3);
	const Ent self = game::self ();
	float kind;
	// if(self.model == "")
	if (QCPP_SEQ(self->model, QSTR(53425, "")))
	{
		// self.model = "progs/vr_rock1.mdl";
		self.set (&qfields::model, game::Str (QSTR(53712, "progs/vr_rock1.mdl")));
	}
	// setmodel(self, self.model); // (precached: VR_Debris_Precache)
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// traceline(self.origin + '0 0 1', self.origin - '0 0 128', TRUE, self);
	QBUILTIN(qb::traceline, self->origin + glm::vec3(0.0f, 0.0f, 1.0f), self->origin - glm::vec3(0.0f, 0.0f, 128.0f), G->TRUE_, G->self);
	// setorigin(self, trace_endpos);
	QBUILTIN(qb::setorigin, G->self, G->trace_endpos);
	// float kind = debrisplace(self);
	kind = QBUILTINF(qb::debrisplace, G->self);
	// if(!kind)
	if (!QI(kind))
	{
		// dprint(sprintf("vr_debris_piece at %v: %s is not a rock or a brick\n", self.origin, self.model));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55075, "vr_debris_piece at %v: %s is not a rock or a brick\n"), self->origin, self->model.bits ()));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// VR_Debris_Setup(self, kind);
	qc::VR_Debris_Setup(G->self.ofs (), kind);
	// };
}

// vr_debris.qc:118
void VR_Debris_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Debris_Frame, 2);
	float n, i, kind;
	int e;
	// if(vr_debris_done)
	if (G->vr_debris_done != 0.0f)
	{
		// return;
		return;
	}
	// vr_debris_done = TRUE;
	G->vr_debris_done = G->TRUE_;
	// if(spawnServerFromSaveFile)
	if (G->spawnServerFromSaveFile != 0.0f)
	{
		// return; // a saved game: its entities replace these
		return;
	}
	// float n = debrisplan();
	n = QBUILTINF(qb::debrisplan);
	// for(float i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < n)) break;
		// entity e = spawn();
		e = QBUILTINI(qb::spawn);
		// setmodel(e, debrismodel(i));
		QBUILTIN(qb::debrismodel, i);
		QBUILTIN(qb::setmodel, e, F(OFS_RETURN));
		// float kind = debrisput(e, i); // its skin, size, turn, place and box
		kind = QBUILTINF(qb::debrisput, e, i);
		// if(!kind)
		if (!QI(kind))
		{
			// remove(e);
			QBUILTIN(qb::remove, e);
			// continue;
			// VR_Debris_Setup(e, kind);
		}
		else
		{
			qc::VR_Debris_Setup(e, kind);
			// }
		}
		i = i + 1.0f;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Debris_Precache ()
{
	float *const qg = qcvm->globals;
	qc::VR_Debris_Precache ();
	QCPP_DONEG();
}
void VR_Debris_Sound ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Debris_Sound (I(OFS_PARM0));
}
void VR_Debris_Is ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Debris_Is (I(OFS_PARM0));
}
void VR_Debris_Impact ()
{
	float *const qg = qcvm->globals;
	qc::VR_Debris_Impact (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Debris_Touch ()
{
	float *const qg = qcvm->globals;
	qc::VR_Debris_Touch ();
	QCPP_DONEG();
}
void VR_Debris_Setup ()
{
	float *const qg = qcvm->globals;
	qc::VR_Debris_Setup (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void vr_debris_piece ()
{
	float *const qg = qcvm->globals;
	qc::vr_debris_piece ();
	QCPP_DONEG();
}
void VR_Debris_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Debris_Frame ();
	QCPP_DONEG();
}
} // namespace qct
