// vr_crush.cpp -- the game code of QuakeC's vr_crush.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "gview/vr_crush.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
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
	float ternary;
	G->vr_crush_calls = G->vr_crush_calls + 1.0f;
	if ((E (m)->vr_gib || !(float)((int)E (m)->flags & (int)qk::FL_MONSTER)) || !bi::isragdoll (m))
	{
		return;
	}
	glm::vec3 vel = xDir * qk::VR_CRUSH_SPEED;
	float live = E (m)->health > 0.0f;
	if (xJoint < 0.0f)
	{
		if (live != 0.0f)
		{
			bi::dprint (
			    bi::sprintf (qstr::crush_s_crushed_whole_by_s, E (m)->classname.bits (), E (mover)->classname.bits ()));
			G->vr_crush_gibs = G->vr_crush_gibs + 1.0f;
			qc::T_Damage (m, mover, mover, qbi::max_ (0.0f, E (m)->health) + qk::VR_CRUSH_GIB_DAMAGE);
			return;
		}
		if ((!qbi::cvar_hget (G->cvarh_vr_corpse_gib) || qc::VR_Corpse_NoGib (1.0f)) || !qc::VR_Corpse_Parts (m))
		{
			bi::dprint (
			    bi::sprintf (qstr::crush_s_crushed_whole_by_s_2, E (m)->classname.bits (), E (mover)->classname.bits ()));
			return;
		}
		bi::dprint (
		    bi::sprintf (qstr::crush_s_crushed_whole_by_s_3, E (m)->classname.bits (), E (mover)->classname.bits ()));
		G->vr_crush_gibs = G->vr_crush_gibs + 1.0f;
		qc::VR_Corpse_Gib (m, mover, mover, qk::VR_CRUSH_GIB_DAMAGE);
		return;
	}
	if (xJoint == bi::ragdolllimbs (m, 3.0f))
	{
		if (!QI (qc::VR_Decap_Allowed (m)))
		{
			return;
		}
		if (live != 0.0f)
		{
			if (qc::VR_Decap_Arm (m, mover, xAt, vel, qk::QVR_DECAP_CRUSH) != 0.0f)
			{
				qc::T_Damage (m, mover, mover, E (m)->health + 20.0f);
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
			return;
		}
		if (qc::VR_Decap_Cut (m, mover, vel, qk::QVR_DECAP_CRUSH) != 0.0f)
		{
			G->vr_crush_heads = G->vr_crush_heads + 1.0f;
		}
		return;
	}
	if (!QI (qc::VR_Limb_Allowed (m)))
	{
		return;
	}
	float before = bi::ragdolllimbs (m, 2.0f);
	if (live != 0.0f)
	{
		if (qc::VR_Limb_Arm (m, mover, xAt, vel, qk::QVR_DECAP_CRUSH, xJoint) != 0.0f)
		{
			qc::T_Damage (m, mover, mover, E (m)->health + 20.0f);
		}
	}
	else
	{
		qc::VR_Limb_Cut (m, mover, vel, qk::QVR_DECAP_CRUSH, xJoint, 0.0f);
	}
	if (bi::ragdolllimbs (m, 2.0f) != before)
	{
		G->vr_crush_cuts = G->vr_crush_cuts + 1.0f;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
