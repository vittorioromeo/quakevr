// vr_crush.cpp -- the game code of QuakeC's vr_crush.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "gview/vr_crush.h"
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
constexpr int VR_Crush_Ragdoll = 3448;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm crush_s_crushed_whole_by_s {57872}; // "crush: %s crushed whole by %s (alive): gibbed\n"
constexpr game::StrImm crush_s_crushed_whole_by_s_2 {57873}; // "crush: %s crushed whole by %s, but corpses don't gib here\n"
constexpr game::StrImm crush_s_crushed_whole_by_s_3 {57874}; // "crush: %s crushed whole by %s: gibbed\n"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
} // namespace

namespace qc
{

// vr_crush.qc:19
void VR_Crush_Ragdoll (Ent m, Ent mover, float xJoint, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crush_Ragdoll);
	float live, ternary, before, t0, t1;
	glm::vec3 vel;
	// vr_crush_calls++;
	G->vr_crush_calls = G->vr_crush_calls + 1.0f;
	// if(m.vr_gib || !(m.flags & FL_MONSTER) || !isragdoll(m))
	t0 = E (m)->vr_gib;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = !(float)((int)E (m)->flags & (int)G->FL_MONSTER_);
	}
	if ((t0 || t1) || !bi::isragdoll (m))
	{
		// return;
		return;
	}
	// vector vel = xDir * VR_CRUSH_SPEED;
	vel = xDir * G->VR_MELEE_TIPJUMP_;
	// float live = m.health > 0;
	live = E (m)->health > 0.0f;
	// if(xJoint < 0)
	if (xJoint < 0.0f)
	{
		// if(live)
		if (live != 0.0f)
		{
			// dprint(sprintf("crush: %s crushed whole by %s (alive): gibbed\n", m.classname, mover.classname));
			bi::dprint (
			    bi::sprintf (qstr::crush_s_crushed_whole_by_s, E (m)->classname.bits (), E (mover)->classname.bits ()));
			// vr_crush_gibs++;
			G->vr_crush_gibs = G->vr_crush_gibs + 1.0f;
			// T_Damage(m, mover, mover, max(0, m.health) + VR_CRUSH_GIB_DAMAGE);
			qc::T_Damage (m, mover, mover, qbi::max_ (0.0f, E (m)->health) + G->VR_SHOVE_FRICTION_);
			// return;
			return;
		}
		// if(!cvar_hget(cvarh_vr_corpse_gib) || VR_Corpse_NoGib(1) || !VR_Corpse_Parts(m))
		if ((!qbi::cvar_hget (G->cvarh_vr_corpse_gib) || qc::VR_Corpse_NoGib (1.0f)) || !qc::VR_Corpse_Parts (m))
		{
			// dprint(sprintf("crush: %s crushed whole by %s, but corpses don't gib here\n", m.classname, mover.classname));
			bi::dprint (
			    bi::sprintf (qstr::crush_s_crushed_whole_by_s_2, E (m)->classname.bits (), E (mover)->classname.bits ()));
			// return;
			return;
		}
		// dprint(sprintf("crush: %s crushed whole by %s: gibbed\n", m.classname, mover.classname));
		bi::dprint (
		    bi::sprintf (qstr::crush_s_crushed_whole_by_s_3, E (m)->classname.bits (), E (mover)->classname.bits ()));
		// vr_crush_gibs++;
		G->vr_crush_gibs = G->vr_crush_gibs + 1.0f;
		// VR_Corpse_Gib(m, mover, mover, VR_CRUSH_GIB_DAMAGE);
		qc::VR_Corpse_Gib (m, mover, mover, G->VR_SHOVE_FRICTION_);
		// return;
		return;
	}
	// if(xJoint == ragdolllimbs(m, 3))
	t0 = xJoint == bi::ragdolllimbs (m, 3.0f);
	if (QI (t0))
	{
		// if(!VR_Decap_Allowed(m))
		t0 = qc::VR_Decap_Allowed (m);
		if (!QI (t0))
		{
			// return;
			return;
		}
		// if(live)
		if (live != 0.0f)
		{
			// if(VR_Decap_Arm(m, mover, xAt, vel, QVR_DECAP_CRUSH))
			t0 = qc::VR_Decap_Arm (m, mover, xAt, vel, G->IID_HORN_OF_CONJURING_) != 0.0f;
			if (QI (t0))
			{
				// T_Damage(m, mover, mover, m.health + 20);
				qc::T_Damage (m, mover, mover, E (m)->health + 20.0f);
				// vr_crush_heads = vr_crush_heads + (m.vr_headless ? 1 : 0);
				if (E (m)->vr_headless != 0.0f)
				{
					ternary = 1.0f;
				}
				else
				{
					ternary = 0.0f;
				}
				G->vr_crush_heads = G->vr_crush_heads + ternary;
			}
			// return;
			return;
		}
		// if(VR_Decap_Cut(m, mover, vel, QVR_DECAP_CRUSH))
		t0 = qc::VR_Decap_Cut (m, mover, vel, G->IID_HORN_OF_CONJURING_) != 0.0f;
		if (QI (t0))
		{
			// vr_crush_heads++;
			G->vr_crush_heads = G->vr_crush_heads + 1.0f;
		}
		// return;
		return;
	}
	// if(!VR_Limb_Allowed(m))
	t0 = qc::VR_Limb_Allowed (m);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// float before = ragdolllimbs(m, 2);
	before = bi::ragdolllimbs (m, 2.0f);
	// if(live)
	if (live != 0.0f)
	{
		// if(VR_Limb_Arm(m, mover, xAt, vel, QVR_DECAP_CRUSH, xJoint))
		t0 = qc::VR_Limb_Arm (m, mover, xAt, vel, G->IID_HORN_OF_CONJURING_, xJoint) != 0.0f;
		if (QI (t0))
		{
			// T_Damage(m, mover, mover, m.health + 20);
			qc::T_Damage (m, mover, mover, E (m)->health + 20.0f);
		}
		// else
		// VR_Limb_Cut(m, mover, vel, QVR_DECAP_CRUSH, xJoint, FALSE);
	}
	else
	{
		qc::VR_Limb_Cut (m, mover, vel, G->IID_HORN_OF_CONJURING_, xJoint, G->cVR_OffHand);
		// if(ragdolllimbs(m, 2) != before)
	}
	t0 = bi::ragdolllimbs (m, 2.0f) != before;
	if (QI (t0))
	{
		// vr_crush_cuts++;
		G->vr_crush_cuts = G->vr_crush_cuts + 1.0f;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Crush_Ragdoll ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crush_Ragdoll (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), QV (OFS_PARM3), QV (OFS_PARM4));
	QCPP_DONEG ();
}
} // namespace qct
