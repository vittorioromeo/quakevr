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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm debris_s_knocks_at_1f_m {55069}; // "debris: %s knocks at %.1f m/s\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm progs_vr_brick1_mdl {55058}; // "progs/vr_brick1.mdl"
constexpr game::StrImm progs_vr_brick2_mdl {55059}; // "progs/vr_brick2.mdl"
constexpr game::StrImm progs_vr_brick3_mdl {55060}; // "progs/vr_brick3.mdl"
constexpr game::StrImm progs_vr_brick4_mdl {55061}; // "progs/vr_brick4.mdl"
constexpr game::StrImm progs_vr_explosion_debris_mdl {55062}; // "progs/vr_explosion_debris.mdl"
constexpr game::StrImm progs_vr_rock1_mdl {53712}; // "progs/vr_rock1.mdl"
constexpr game::StrImm progs_vr_rock2_mdl {53713}; // "progs/vr_rock2.mdl"
constexpr game::StrImm progs_vr_rock3_mdl {53714}; // "progs/vr_rock3.mdl"
constexpr game::StrImm progs_vr_rock4_mdl {55056}; // "progs/vr_rock4.mdl"
constexpr game::StrImm progs_vr_rock5_mdl {55057}; // "progs/vr_rock5.mdl"
constexpr game::StrImm vr_brick {55070}; // "vr_brick"
constexpr game::StrImm vr_brick1_wav {55066}; // "vr/brick1.wav"
constexpr game::StrImm vr_brick2_wav {55067}; // "vr/brick2.wav"
constexpr game::StrImm vr_brick3_wav {55068}; // "vr/brick3.wav"
constexpr game::StrImm vr_debris_piece_at_v_s {55075}; // "vr_debris_piece at %v: %s is not a rock or a brick\n"
constexpr game::StrImm vr_rock {55071}; // "vr_rock"
constexpr game::StrImm vr_rock1_wav {55063}; // "vr/rock1.wav"
constexpr game::StrImm vr_rock2_wav {55064}; // "vr/rock2.wav"
constexpr game::StrImm vr_rock3_wav {55065}; // "vr/rock3.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_debris.qc:16
void VR_Debris_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Debris_Precache);
	// vr_debris_done = FALSE;
	G->vr_debris_done = G->cVR_OffHand;
	// precache_model("progs/vr_rock1.mdl");
	bi::precache_model (qstr::progs_vr_rock1_mdl);
	// precache_model("progs/vr_rock2.mdl");
	bi::precache_model (qstr::progs_vr_rock2_mdl);
	// precache_model("progs/vr_rock3.mdl");
	bi::precache_model (qstr::progs_vr_rock3_mdl);
	// precache_model("progs/vr_rock4.mdl");
	bi::precache_model (qstr::progs_vr_rock4_mdl);
	// precache_model("progs/vr_rock5.mdl");
	bi::precache_model (qstr::progs_vr_rock5_mdl);
	// precache_model("progs/vr_brick1.mdl");
	bi::precache_model (qstr::progs_vr_brick1_mdl);
	// precache_model("progs/vr_brick2.mdl");
	bi::precache_model (qstr::progs_vr_brick2_mdl);
	// precache_model("progs/vr_brick3.mdl");
	bi::precache_model (qstr::progs_vr_brick3_mdl);
	// precache_model("progs/vr_brick4.mdl");
	bi::precache_model (qstr::progs_vr_brick4_mdl);
	// precache_model("progs/vr_explosion_debris.mdl"); // an explosion's chunks (the engine's: vr_explosiondebris.cpp)
	bi::precache_model (qstr::progs_vr_explosion_debris_mdl);
	// precache_sound("vr/rock1.wav"); // a stone's thud (Misc/quakevr/make_sounds.py)
	bi::precache_sound (qstr::vr_rock1_wav);
	// precache_sound("vr/rock2.wav");
	bi::precache_sound (qstr::vr_rock2_wav);
	// precache_sound("vr/rock3.wav");
	bi::precache_sound (qstr::vr_rock3_wav);
	// precache_sound("vr/brick1.wav"); // a brick's clack
	bi::precache_sound (qstr::vr_brick1_wav);
	// precache_sound("vr/brick2.wav");
	bi::precache_sound (qstr::vr_brick2_wav);
	// precache_sound("vr/brick3.wav");
	bi::precache_sound (qstr::vr_brick3_wav);
	// };
}

// vr_debris.qc:38
Str VR_Debris_Sound (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Debris_Sound);
	float k;
	int ternary, ternary_77502, ternary_77503, ternary_77504;
	// float k = floor(random() * 3);
	k = qbi::floor (qbi::random () * 3.0f);
	// if(e.vr_debris == 2)
	if (E (e)->vr_debris == 2.0f)
	{
		// return k < 1 ? "vr/brick1.wav" : (k < 2 ? "vr/brick2.wav" : "vr/brick3.wav");
		if (k < 1.0f)
		{
			ternary = qstr::vr_brick1_wav.id ();
			return Str (ternary);
		}
		if (k < 2.0f)
		{
			ternary_77502 = qstr::vr_brick2_wav.id ();
		}
		else
		{
			ternary_77502 = qstr::vr_brick3_wav.id ();
		}
		ternary = ternary_77502;
		return Str (ternary);
	}
	// return k < 1 ? "vr/rock1.wav" : (k < 2 ? "vr/rock2.wav" : "vr/rock3.wav");
	if (k < 1.0f)
	{
		ternary_77503 = qstr::vr_rock1_wav.id ();
		return Str (ternary_77503);
	}
	if (k < 2.0f)
	{
		ternary_77504 = qstr::vr_rock2_wav.id ();
	}
	else
	{
		ternary_77504 = qstr::vr_rock3_wav.id ();
	}
	ternary_77503 = ternary_77504;
	return Str (ternary_77503);
}

// vr_debris.qc:49
float VR_Debris_Is (Ent e)
{
	const FnFrame frame (fnum::VR_Debris_Is);
	// return e.vr_debris > 0;
	return E (e)->vr_debris > 0.0f;
}

// vr_debris.qc:57
void VR_Debris_Impact (Ent self, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Debris_Impact);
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
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		bi::dprint (bi::sprintf (qstr::debris_s_knocks_at_1f_m, self->classname.bits (), xSpeed));
	}
	// };
}

// vr_debris.qc:69
void VR_Debris_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Debris_Touch);
	// forcegrabbable_touch();
	qc::forcegrabbable_touch ();
	// };
}

// vr_debris.qc:74
void VR_Debris_Setup (Ent e, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Debris_Setup);
	int ternary;
	// e.classname = kind == 2 ? "vr_brick" : "vr_rock";
	if (kind == 2.0f)
	{
		ternary = qstr::vr_brick.id ();
	}
	else
	{
		ternary = qstr::vr_rock.id ();
	}
	e.set (&qfields::classname, game::Str (ternary));
	// e.vr_debris = kind;
	e.set (&qfields::vr_debris, kind);
	// e.movetype = MOVETYPE_TOSS;
	e.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// e.solid = SOLID_NOT_BUT_TOUCHABLE;
	e.set (&qfields::solid, G->AID_LAVA_NAILS_);
	// e.flags = e.flags | FL_FORCEGRABBABLE | FL_EASYHANDTOUCH;
	e.set (&qfields::flags,
	       (float)((int)(float)((int)E (e)->flags | (int)G->FL_FORCEGRABBABLE_) |
	               (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// e.touch = VR_Debris_Touch;
	e.set (&qfields::touch, G->VR_Debris_Touch);
	// e.handtouch = SUB_Null; // nothing to take (VR_Carry_Setup keeps it as carry_use)
	e.set (&qfields::handtouch, G->SUB_Null);
	// e.throwhit = QVR_THROWHIT_HIT;
	e.set (&qfields::throwhit, G->TRUE_);
	// e.owner = world;
	e.set (&qfields::owner, G->world);
	// SetThrownWeaponDealDamage(e, FALSE);
	qc::SetThrownWeaponDealDamage (e, G->cVR_OffHand);
	// SetThrownWeaponDisappearOnHit(e, FALSE);
	qc::SetThrownWeaponDisappearOnHit (e, G->cVR_OffHand);
	// VR_Carry_Setup(e); // carried, nudged, thrown; a rigid body (vr_rigid 1)
	qc::VR_Carry_Setup (e);
	// e.vr_impact = VR_Debris_Impact;
	e.set (&qfields::vr_impact, G->VR_Debris_Impact);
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
void vr_debris_piece (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_debris_piece);
	float kind;
	// if(self.model == "")
	if (QCPP_SEQ (self->model, qstr::empty))
	{
		// self.model = "progs/vr_rock1.mdl";
		self.set (&qfields::model, qstr::progs_vr_rock1_mdl);
	}
	// setmodel(self, self.model); // (precached: VR_Debris_Precache)
	bi::setmodel (self, self->model);
	// traceline(self.origin + '0 0 1', self.origin - '0 0 128', TRUE, self);
	bi::traceline (self->origin + glm::vec3 (0.0f, 0.0f, 1.0f), self->origin - glm::vec3 (0.0f, 0.0f, 128.0f), G->TRUE_, self);
	// setorigin(self, trace_endpos);
	bi::setorigin (self, G->trace_endpos);
	// float kind = debrisplace(self);
	kind = bi::debrisplace (self);
	// if(!kind)
	if (!QI (kind))
	{
		// dprint(sprintf("vr_debris_piece at %v: %s is not a rock or a brick\n", self.origin, self.model));
		bi::dprint (bi::sprintf (qstr::vr_debris_piece_at_v_s, self->origin, self->model.bits ()));
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// VR_Debris_Setup(self, kind);
	qc::VR_Debris_Setup (self, kind);
	// };
}

// vr_debris.qc:118
void VR_Debris_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Debris_Frame);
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
	n = bi::debrisplan ();
	// for(float i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// entity e = spawn();
		e = bi::spawn ().ofs ();
		// setmodel(e, debrismodel(i));
		bi::debrismodel (i);
		bi::setmodel (Ent (e), Str (QI (F (OFS_RETURN))));
		// float kind = debrisput(e, i); // its skin, size, turn, place and box
		kind = bi::debrisput (Ent (e), i);
		// if(!kind)
		if (!QI (kind))
		{
			// remove(e);
			bi::remove (Ent (e));
			// continue;
			// VR_Debris_Setup(e, kind);
		}
		else
		{
			qc::VR_Debris_Setup (Ent (e), kind);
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
	float* const qg = qcvm->globals;
	qc::VR_Debris_Precache ();
	QCPP_DONEG ();
}
void VR_Debris_Sound ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Debris_Sound (Ent (I (OFS_PARM0))).id ();
}
void VR_Debris_Is ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Debris_Is (Ent (I (OFS_PARM0)));
}
void VR_Debris_Impact ()
{
	float* const qg = qcvm->globals;
	qc::VR_Debris_Impact (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Debris_Touch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Debris_Touch ();
	QCPP_DONEG ();
}
void VR_Debris_Setup ()
{
	float* const qg = qcvm->globals;
	qc::VR_Debris_Setup (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void vr_debris_piece ()
{
	float* const qg = qcvm->globals;
	qc::vr_debris_piece (game::self ());
	QCPP_DONEG ();
}
void VR_Debris_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Debris_Frame ();
	QCPP_DONEG ();
}
} // namespace qct
