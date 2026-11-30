// vr_debris.cpp -- the game code of QuakeC's vr_debris.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_wpnholster.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int vr_debris_sound = 1911;
constexpr int classname = 28;
constexpr int vr_debris = 1910;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int flags = 76;
constexpr int touch = 42;
constexpr int handtouch = 120;
constexpr int throwhit = 612;
constexpr int owner = 95;
constexpr int vr_impact = 417;
constexpr int model = 29;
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
} // namespace

namespace qc
{

// vr_debris.qc:16
void VR_Debris_Precache ()
{
	QCPP_ENTERF(1531, 3);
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
	QCPP_LEAVE(); return;
}

// vr_debris.qc:38
int VR_Debris_Sound (int e)
{
	QCPP_ENTERF(1532, 1);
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
			return QRET(ternary);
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
		return QRET(ternary);
	}
	// return k < 1 ? "vr/rock1.wav" : (k < 2 ? "vr/rock2.wav" : "vr/rock3.wav");
	if (k < 1.0f)
	{
		ternary_77503 = QSTR(55063, "vr/rock1.wav");
		return QRET(ternary_77503);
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
	return QRET(ternary_77503);
}

// vr_debris.qc:49
float VR_Debris_Is (int e)
{
	QCPP_ENTERF(1533, 3);
	// return e.vr_debris > 0;
	return QRET(E(e)->vr_debris > 0.0f);
}

// vr_debris.qc:57
void VR_Debris_Impact (float xSpeed)
{
	QCPP_ENTERF(1534, 2);
	float t0;
	// if(xSpeed < 1.5 || time < self.vr_debris_sound + 0.1)
	if (xSpeed < 1.5f || G->time < (E(G->self)->vr_debris_sound + 0.100000001f))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.vr_debris_sound = time;
	QSETF(G->self, fld::vr_debris_sound, 139244, G->time);
	// if(cvar_hget(cvarh_developer)) dprint(sprintf("debris: %s knocks at %.1f m/s\n", self.classname, xSpeed));
	t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55069, "debris: %s knocks at %.1f m/s\n"), QF(E(G->self)->classname), xSpeed));
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_debris.qc:69
void VR_Debris_Touch ()
{
	QCPP_ENTERF(1535, 1);
	// forcegrabbable_touch();
	QCPP_CALL(139257, 0, qct::forcegrabbable_touch);
	// };
	QCPP_LEAVE(); return;
}

// vr_debris.qc:74
void VR_Debris_Setup (int e, float kind)
{
	QCPP_ENTERF(1536, 2);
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
	QSETI(e, fld::classname, 139264, ternary);
	// e.vr_debris = kind;
	QSETF(e, fld::vr_debris, 139266, kind);
	// e.movetype = MOVETYPE_TOSS;
	QSETF(e, fld::movetype, 139268, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// e.solid = SOLID_NOT_BUT_TOUCHABLE;
	QSETF(e, fld::solid, 139270, G->AID_LAVA_NAILS_);
	// e.flags = e.flags | FL_FORCEGRABBABLE | FL_EASYHANDTOUCH;
	QSETF(e, fld::flags, 139275, (float)((int)(float)((int)E(e)->flags | (int)G->FL_FORCEGRABBABLE_) | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// e.touch = VR_Debris_Touch;
	QSETI(e, fld::touch, 139277, G->VR_Debris_Touch);
	// e.handtouch = SUB_Null; // nothing to take (VR_Carry_Setup keeps it as carry_use)
	QSETI(e, fld::handtouch, 139279, G->SUB_Null);
	// e.throwhit = QVR_THROWHIT_HIT;
	QSETF(e, fld::throwhit, 139281, G->TRUE_);
	// e.owner = world;
	QSETI(e, fld::owner, 139283, G->world);
	// SetThrownWeaponDealDamage(e, FALSE);
	qc::SetThrownWeaponDealDamage(e, G->cVR_OffHand);
	// SetThrownWeaponDisappearOnHit(e, FALSE);
	qc::SetThrownWeaponDisappearOnHit(e, G->cVR_OffHand);
	// VR_Carry_Setup(e); // carried, nudged, thrown; a rigid body (vr_rigid 1)
	qc::VR_Carry_Setup(e);
	// e.vr_impact = VR_Debris_Impact;
	QSETI(e, fld::vr_impact, 139293, G->VR_Debris_Impact);
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(1537, 3);
	float kind;
	// if(self.model == "")
	if (QCPP_SEQ(E(G->self)->model, QSTR(53425, "")))
	{
		// self.model = "progs/vr_rock1.mdl";
		QSETI(G->self, fld::model, 139299, QSTR(53712, "progs/vr_rock1.mdl"));
	}
	// setmodel(self, self.model); // (precached: VR_Debris_Precache)
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// traceline(self.origin + '0 0 1', self.origin - '0 0 128', TRUE, self);
	QBUILTIN(qb::traceline, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 1.0f), E(G->self)->origin - glm::vec3(0.0f, 0.0f, 128.0f), G->TRUE_, G->self);
	// setorigin(self, trace_endpos);
	QBUILTIN(qb::setorigin, G->self, G->trace_endpos);
	// float kind = debrisplace(self);
	kind = QBUILTINF(qb::debrisplace, G->self);
	// if(!kind)
	if (!QI(kind))
	{
		// dprint(sprintf("vr_debris_piece at %v: %s is not a rock or a brick\n", self.origin, self.model));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55075, "vr_debris_piece at %v: %s is not a rock or a brick\n"), E(G->self)->origin, QF(E(G->self)->model)));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_Debris_Setup(self, kind);
	qc::VR_Debris_Setup(G->self, kind);
	// };
	QCPP_LEAVE(); return;
}

// vr_debris.qc:118
void VR_Debris_Frame ()
{
	QCPP_ENTERF(1538, 2);
	float n, i, kind;
	int e;
	// if(vr_debris_done)
	if (G->vr_debris_done != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_debris_done = TRUE;
	G->vr_debris_done = G->TRUE_;
	// if(spawnServerFromSaveFile)
	if (G->spawnServerFromSaveFile != 0.0f)
	{
		// return; // a saved game: its entities replace these
		QCPP_LEAVE(); return;
	}
	// float n = debrisplan();
	n = QBUILTINF(qb::debrisplan);
	// for(float i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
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
	QCPP_LEAVE(); return;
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
