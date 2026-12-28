// vr_wounds.cpp -- the game code of QuakeC's vr_wounds.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg3_supershambler.h"
#include "gview/vr_wounds.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_dmgflags.h"
#include "vr_gibblast.h"

namespace
{
namespace fld
{
constexpr int flags = 76;
constexpr int vr_wound_liquid_next = 2596;
constexpr int modelindex = 0;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Wound_Level = 3865;
constexpr int VR_Wound_Takes = 3866;
constexpr int VR_Wound_TakesHit = 3867;
constexpr int VR_Wound_CleanFlag = 3868;
constexpr int VR_Wound_Pellet = 3870;
constexpr int VR_Wound_Hit = 3871;
constexpr int VR_Wound_Slam = 3872;
constexpr int VR_Wounds_Frame = 3873;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm buzzsaw {53699}; // "buzzsaw"
constexpr game::StrImm wound_s_bled_first_g_damage {58491}; // "wound: %s bled first: %g damage from %s (%s), hit kind %g..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_wounds.qc:35
float VR_Wound_Level (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wound_Level);
	if ((float)((int)E (e)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		G->vr_wound_liquid = E (e)->watertype;
		return E (e)->waterlevel;
	}
	float level = qc::VR_Liquid_Level (e);
	G->vr_wound_liquid = G->vr_liquid_type;
	return level;
}

// vr_wounds.qc:47
float VR_Wound_Takes (Ent e)
{
	const FnFrame frame (fnum::VR_Wound_Takes);
	// return (e.flags & (FL_MONSTER | FL_CLIENT)) && !VR_Dummy_Clean(e);
	return (float)((int)E (e)->flags & (int)40.0f) && !qc::VR_Dummy_Clean (e);
}

// vr_wounds.qc:56
float VR_Wound_TakesHit (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wound_TakesHit);
	float t0 = qc::VR_Hit_TargetBleeds (e);
	float t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = qc::VR_Dummy_Clean (e);
		float t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = qbi::cvar_hget (G->cvarh_vr_dummy_dents);
			if (!(t2 != 0.0f))
			{
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dummy_streams);
			}
			t2 = t2 || F (OFS_RETURN);
		}
		t1 = t1 && t2;
	}
	return t0 || t1;
}

// vr_wounds.qc:61
float VR_Wound_CleanFlag (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wound_CleanFlag);
	float ternary;
	if (qc::VR_Dummy_Clean (e) != 0.0f)
	{
		ternary = qk::QVR_WOUND_CLEAN;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_wounds.qc:67
float VR_Wound_LiquidTop (Ent e)
{
	QCPP_ENTERF (3869);
	glm::vec3 top = E (e)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (e)->maxs.z + 1.0f));
	glm::vec3 at = bi::liquidentry (top, E (e)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (e)->mins.z + 1.0f)));
	if (qveq (at, top))
	{
		// under it (or no crossing found: the whole of it)
		return QRET (top.z + 64.0f);
	}
	I (OFS_RETURN + 0) = QI (at.z);
	QCPP_LEAVE ();
	return F (OFS_RETURN);
}

// vr_wounds.qc:79
void VR_Wound_Pellet (Ent e, glm::vec3 at, glm::vec3 dir, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wound_Pellet);
	if (!qc::VR_Wound_TakesHit (e) || !E (e)->takedamage)
	{
		return;
	}
	G->vr_wound_sent = G->vr_wound_sent + 1.0f;
	float precise = qc::VR_SelfShot_Live (e) && (qbi::vlen (at - G->vr_ss_at) < 0.5f) ? qk::QVR_WOUND_PRECISE : 0.0f;
	glm::vec3 v0 = qbi::normalize (dir);
	bi::woundevent (e, at, v0, (qk::QVR_WOUND_SHOT + qc::VR_Wound_CleanFlag (e)) + precise, damage, 1.0f);
}

// vr_wounds.qc:97
void VR_Wound_Hit (Ent targ, Ent inflictor, Ent attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wound_Hit);
	float t2;
	if (take > 0.0f && qc::VR_Hit_Bleeds (inflictor, attacker))
	{
		targ.set (&qfields::vr_bled_at, G->time);
	}
	if ((take > 0.0f) && !E (targ)->vr_bloodied && qc::VR_Hit_Bleeds (inflictor, attacker))
	{
		targ.set (&qfields::vr_bloodied, 1.0f);
		if (qbi::cvar_hget (G->cvarh_vr_knockdown_debug) != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::wound_s_bled_first_g_damage,
			                         E (targ)->classname.bits (),
			                         take,
			                         E (inflictor)->classname.bits (),
			                         E (attacker)->classname.bits (),
			                         G->hit_kind,
			                         E (targ)->health));
		}
	}
	float t0 = (take <= 0.0f) || !qc::VR_Wound_TakesHit (targ);
	if (!QI (t0))
	{
		t2 = (qc::VR_Hit_InflictorFlags (inflictor) & dmgf::dot) != 0; // (sysdmg: damage over time: a burn's ticks)
	}
	if (t0 || t2 || qc::VR_Hit_Bloodless ())
	{
		return;
	}
	glm::vec3 mid = (E (targ)->absmin + E (targ)->absmax) * 0.5f;
	if (inflictor == G->world)
	{
		if (qc::VR_Dummy_Clean (targ) != 0.0f)
		{
			// (no dent nor stream from a liquid)
			return;
		}
		float level = qc::VR_Wound_Level (targ);
		if ((level > 0.0f) && ((G->vr_wound_liquid == qk::CONTENT_LAVA) || (G->vr_wound_liquid == qk::CONTENT_SLIME)))
		{
			glm::vec3 surf = mid;
			surf.z = qc::VR_Wound_LiquidTop (targ);
			bi::woundevent (targ,
			                surf,
			                glm::vec3 (0.0f, 0.0f, -1.0f),
			                G->vr_wound_liquid == qk::CONTENT_LAVA ? qk::QVR_WOUND_LAVA : qk::QVR_WOUND_SLIME,
			                qbi::min_ (255.0f, take),
			                level);
		}
		return;
	}
	if (qc::VR_Hit_Pellets () > 0.0f)
	{
		return;
	}
	glm::vec3 org = mid;
	glm::vec3 dir = G->hit_dir;
	float kind = qk::QVR_WOUND_NAIL;
	float extra = 0.0f;
	// string m = inflictor.model; (sysdmg: what burns is VR_Hit_InflictorFlags', below)
	float c = qc::VR_Hit_Class (inflictor, attacker);
	if (qc::VR_Hit_Discharge (inflictor, attacker) != 0.0f)
	{
		// the discharge: a shock
		kind = qk::QVR_WOUND_ZAP;
	}
	else
	{
		if (gibblast::direct (targ) || qc::VR_Hit_Blast (inflictor, attacker) != 0.0f)
		{
			kind = qk::QVR_WOUND_BLAST;
			extra = gibblast::direct (targ) ? 1.0f : 0.0f; // (a direct hit's: a deeper, wider crater, vr_gore_direct_dents)
		}
		else if (G->hit_kind == qk::QVR_HITKIND_BLEED)
		{
			// a stuck blade's bleeding: a blade's wound (his call 2026-11-01)
			kind = qk::QVR_WOUND_MELEE;
			// else if(hit_kind == QVR_HITKIND_MELEE || hit_kind == QVR_HITKIND_HEADBUTT || hit_kind == QVR_HITKIND_BASH ||
		}
		else
		{
			if ((G->hit_kind == qk::QVR_HITKIND_MELEE) || (G->hit_kind == qk::QVR_HITKIND_HEADBUTT) ||
			    (G->hit_kind == qk::QVR_HITKIND_BASH) || (G->hit_kind == qk::QVR_HITKIND_SHOVE))
			{
				kind = qk::QVR_WOUND_MELEE;
				// a punch, a pommel, a gun, a brick in the fist
				extra = c == qk::QVR_HITCLASS_BLUNT;
				if ((G->hit_kind == qk::QVR_HITKIND_MELEE) && (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT))
				{
					// your hand's blow: its blood stream's chance
					extra = extra + (extra != 0.0f ? qk::QVR_WOUND_MELEE_BLUNT : qk::QVR_WOUND_MELEE_BLADE);
				}
				// else if((c == QVR_HITCLASS_BLUNT && !(inflictor.vr_deflect_time > 0)) ||
			}
			else
			{
				if (((c == qk::QVR_HITCLASS_BLUNT) && !(E (inflictor)->vr_deflect_time > 0.0f)) ||
				    (c == qk::QVR_HITCLASS_BLADE && QCPP_SNE (E (inflictor)->classname, qstr::buzzsaw)))
				{
					kind = qk::QVR_WOUND_MELEE;
					extra = c == qk::QVR_HITCLASS_BLUNT;
					if ((c == qk::QVR_HITCLASS_BLADE) && (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT))
					{
						// a blade you threw: its blood stream's chance
						extra = extra + qk::QVR_WOUND_MELEE_THROWN;
					}
				}
				else
				{
					if (qc::VR_Hit_Hitscan () != 0.0f)
					{
						// a hitscan shot that is not pellets: lightning (a projectile's hit: its own kind, below)
						kind = qk::QVR_WOUND_ZAP;
					}
					else
					{
						// (sysdmg, A Damage 5: what burns by its flags: the laser, the lava ball, a lava nail, a flame)
						if ((qc::VR_Hit_InflictorFlags (inflictor) & dmgf::fire) != 0)
						{
							kind = qk::QVR_WOUND_BURN;
							// else if(inflictor.flags & (FL_MONSTER | FL_CLIENT))
						}
						else if ((float)((int)E (inflictor)->flags & (int)40.0f) != 0.0f)
						{
							// a monster's claw, bite or blade (the shambler's lightning: from afar)
							kind = qk::QVR_WOUND_MELEE;
							if (qc::VR_IsShambler (inflictor) &&
							    (qbi::vlen (E (inflictor)->origin - E (targ)->origin) > 120.0f))
							{
								kind = qk::QVR_WOUND_ZAP;
							}
						}
					}
				}
			}
		}
	}
	qc::VR_Hit_Where (targ, inflictor, attacker, dir);
	org = G->hit_where;
	dir = G->hit_whereway;
	float precise = 0.0f;
	// your own shot or missile: where it struck (vr_selfshot.qc; a blast scorches round it)
	if (qc::VR_SelfShot_Live (targ) != 0.0f)
	{
		org = G->vr_ss_at;
		dir = G->vr_ss_dir;
		precise = kind != qk::QVR_WOUND_BLAST ? qk::QVR_WOUND_PRECISE : 0.0f;
	}
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		dir = glm::vec3 (0.0f, 0.0f, -1.0f);
	}
	G->vr_wound_sent = G->vr_wound_sent + 1.0f;
	// (the dents' tests: vr_dents_test.qc)
	G->vr_wound_lastkind = kind + ((float)((int)extra & (int)1.0f) * 0.5f);
	glm::vec3 v0 = qbi::normalize (dir);
	t0 = kind + qc::VR_Wound_CleanFlag (targ);
	bi::woundevent (targ, org, v0, t0 + precise, qbi::min_ (255.0f, take), extra);
}

// vr_wounds.qc:226
void VR_Wound_Slam (Ent targ, glm::vec3 xAt, glm::vec3 xDir, float xTake, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wound_Slam);
	if (xTake <= 0.0f || !qc::VR_Wound_TakesHit (targ))
	{
		return;
	}
	if (qveq (xDir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		xDir = ((E (targ)->absmin + E (targ)->absmax) * 0.5f) - xAt;
	}
	G->vr_wound_sent = G->vr_wound_sent + 1.0f;
	// vr_wound_lastkind = QVR_WOUND_MELEE + 0.5;
	G->vr_wound_lastkind = 3.5f;
	// woundevent(targ, xAt, normalize(xDir), QVR_WOUND_MELEE + VR_Wound_CleanFlag(targ), min(255, xTake),
	glm::vec3 v0 = qbi::normalize (xDir);
	float t90 = qc::VR_Wound_CleanFlag (targ);
	bi::woundevent (targ,
	                xAt,
	                v0,
	                qk::QVR_WOUND_MELEE + t90,
	                qbi::min_ (255.0f, xTake),
	                1.0f + (xHand != 0.0f ? qk::QVR_WOUND_MELEE_BLUNT : 0.0f));
}

// vr_wounds.qc:245
void VR_Wounds_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wounds_Frame);
	float ternary, ternary_77505;
	// entity e = findflagsdue(world, flags, FL_MONSTER | FL_CLIENT, vr_wound_liquid_next, time, modelindex);
	int e = bi::findflagsdue (G->world, fld::flags, 40.0f, fld::vr_wound_liquid_next, G->time, fld::modelindex).ofs ();
	while (frame.turn () && e)
	{
		Ent (e).set (&qfields::vr_wound_liquid_next, G->time + 0.25f);
		if (!QI (qc::VR_Dummy_Clean (Ent (e))))
		{
			float level = qc::VR_Wound_Level (Ent (e));
			if (level > 0.0f)
			{
				glm::vec3 at = (E (e)->absmin + E (e)->absmax) * 0.5f;
				at.z = qc::VR_Wound_LiquidTop (Ent (e));
				if (G->vr_wound_liquid == qk::CONTENT_WATER)
				{
					ternary = 0.0f;
				}
				else
				{
					if (G->vr_wound_liquid == qk::CONTENT_SLIME)
					{
						ternary_77505 = 1.0f;
					}
					else
					{
						ternary_77505 = 2.0f;
					}
					ternary = ternary_77505;
				}
				bi::woundevent (Ent (e), at, glm::vec3 (0.0f, 0.0f, -1.0f), qk::QVR_WOUND_WATER, 0.0f, ternary);
			}
			// e = findflagsdue(e, flags, FL_MONSTER | FL_CLIENT, vr_wound_liquid_next, time, modelindex);
		}
		e = bi::findflagsdue (Ent (e), fld::flags, 40.0f, fld::vr_wound_liquid_next, G->time, fld::modelindex).ofs ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
