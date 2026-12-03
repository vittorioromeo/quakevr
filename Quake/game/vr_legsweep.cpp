// vr_legsweep.cpp -- the game code of QuakeC's vr_legsweep.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_util.h"
#include "gview/vr_legsweep.h"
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
constexpr int VR_LegSweep_Down = 9418;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm legsweep_s_knocked_down_to_fall {63934}; // "legsweep: %s knocked down, to fall towards yaw %.0f, %.0f..."
constexpr game::StrImm legsweep_s_swept_while_staggering_2f {63933}; // "legsweep: %s swept while staggering (%.2f s in)\n"
constexpr game::StrImm swept {63932}; // "swept"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_legsweep.qc:10
float VR_LegSweep_Down (Ent m, float xYaw, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LegSweep_Down);
	float staggering, t0, t1;
	glm::vec3 was;
	// sweepdummy (his words 2026-12-01: "Leg sweep (crouch+kick) doesn't seem to work on the training dummy"): the
	// training dummy goes down like any target (VR_Knockdown_Start; it gets up into its training pose, as after a shove)
	// unless anchored (vr_dummy_anchored: never knocked down, for recording takes), when it stands on its spot, "swept",
	// and takes the sweep's kick to its shins (its flinch, its board, its hit sound). (Before: always only "swept".)
	// if(VR_IsDummy(m) && cvar_hget(cvarh_vr_dummy_anchored))
	t0 = qc::VR_IsDummy (m) != 0.0f && qbi::cvar_hget (G->cvarh_vr_dummy_anchored) != 0.0f;
	if (QI (t0))
	{
		// floattext(m.origin + '0 0 1' * (m.maxs_z + 8), "swept", '0.4 1 0.4', 0.6);
		bi::floattext (E (m)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (m)->maxs.z + 8.0f)),
		               qstr::swept,
		               glm::vec3 (0.400000006f, 1.0f, 0.400000006f),
		               0.600000024f);
		// if(xDamage > 0) T_Damage(m, self, self, xDamage);
		if (xDamage > 0.0f)
		{
			// (kicks, his words 2026-12-03: the leg sweep "should be considered like blunt hits that don't cause bleeding")
			qc::VR_Hit_BeginBloodless (E (m)->origin, qc::VRForwardOf (glm::vec3 (0.0f, xYaw, 0.0f)));
			qc::T_Damage (m, G->self, G->self, xDamage);
			qc::VR_Hit_End ();
		}
		// return 2;
		return 2.0f;
	}
	// float staggering = m.vr_knockdown == 1 && m.vr_kd_stagger && isragdoll(m);
	t0 = (E (m)->vr_knockdown == 1.0f) && E (m)->vr_kd_stagger;
	if (QI (t0))
	{
		bi::isragdoll (m);
	}
	staggering = t0 && F (OFS_RETURN);
	// if(staggering)
	if (staggering != 0.0f)
	{
		// if(cvar_hget(cvarh_vr_knockdown_debug))
		t0 = qbi::cvar_hget (G->cvarh_vr_knockdown_debug) != 0.0f;
		if (QI (t0))
		{
			// dprint(sprintf("legsweep: %s swept while staggering (%.2f s in)\n", m.classname, time - m.vr_kd_since));
			bi::dprint (bi::sprintf (qstr::legsweep_s_swept_while_staggering_2f,
			                         E (m)->classname.bits (),
			                         G->time - E (m)->vr_kd_since));
		}
		// else if((m.flags & (FL_FLY | FL_SWIM)) || m.vr_knockdown || !m.vr_kd_chance_h || !canragdoll(m) || !VR_Knockdown_MakeRoom(m))
	}
	else
	{
		t0 = (float)((int)E (m)->flags & (int)3.0f);
		t1 = E (m)->vr_knockdown;
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = !E (m)->vr_kd_chance_h;
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = !bi::canragdoll (m);
		}
		if ((t0 || t1) || !qc::VR_Knockdown_MakeRoom (m))
		{
			// return -2;
			return -2.0f;
		}
		// vector was = m.velocity;
		was = E (m)->velocity;
		// m.velocity = '0 0 0'; // (the engine's topple launches it: its feet along the sweep, its top over the other way)
		m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// if(!VR_Knockdown_Start(m))
		t0 = qc::VR_Knockdown_Start (m);
		if (!QI (t0))
		{
			// m.velocity = was;
			m.set (&qfields::velocity, was);
			// return -2;
			return -2.0f;
		}
		// m.vr_rag_letgo = self;
	}
	m.set (&qfields::vr_rag_letgo, G->self);
	// m.vr_rag_letgo_hand = 0;
	m.set (&qfields::vr_rag_letgo_hand, 0.0f);
	// m.vr_rag_letgo_time = time;
	m.set (&qfields::vr_rag_letgo_time, G->time);
	// dprint(sprintf("legsweep: %s knocked down, to fall towards yaw %.0f, %.0f damage\n", m.classname, xYaw, xDamage));
	bi::dprint (bi::sprintf (qstr::legsweep_s_knocked_down_to_fall, E (m)->classname.bits (), xYaw, xDamage));
	// if(xDamage > 0)
	if (xDamage > 0.0f)
	{
		// T_Damage(m, self, self, xDamage);
		// (kicks: a blunt hit, bloodless: no wound, no blood)
		qc::VR_Hit_BeginBloodless (E (m)->origin, qc::VRForwardOf (glm::vec3 (0.0f, xYaw, 0.0f)));
		qc::T_Damage (m, G->self, G->self, xDamage);
		qc::VR_Hit_End ();
	}
	// return 1;
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_LegSweep_Down ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_LegSweep_Down (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
} // namespace qct
