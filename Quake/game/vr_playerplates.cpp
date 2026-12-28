// vr_playerplates.cpp -- the game code of QuakeC's vr_playerplates.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/vr_agarmor.h"
#include "gview/vr_playerplates.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_PP_Tier = 3493;
constexpr int VR_PP_Count = 3494;
constexpr int VR_PP_Order = 3495;
constexpr int VR_PP_CountOf = 3496;
constexpr int VR_PP_Where = 3497;
constexpr int VR_PP_NextOff = 3498;
constexpr int VR_PP_Pulse = 3499;
constexpr int VR_PP_Shed = 3500;
constexpr int VR_PP_Frame = 3501;
constexpr int VR_PP_Precache = 3502;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm progs_vrbody_mdl {57956}; // "progs/vrbody.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_playerplates.qc:18
float VR_PP_Tier (Ent p)
{
	const FnFrame frame (fnum::VR_PP_Tier);
	float ternary, ternary_77501;
	if (E (p)->armorvalue <= 0.0f)
	{
		return 0.0f;
	}
	if (E (p)->armortype >= 0.75f)
	{
		ternary = 3.0f;
		return ternary;
	}
	if (E (p)->armortype >= 0.550000012f)
	{
		ternary_77501 = 2.0f;
	}
	else
	{
		ternary_77501 = 1.0f;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_playerplates.qc:28
float VR_PP_Count (float tier, float value)
{
	const FnFrame frame (fnum::VR_PP_Count);
	if ((tier <= 0.0f) || (value <= 0.0f))
	{
		return 0.0f;
	}
	// return 1 + floor(min(1, value / (50 + 50 * tier)) * (VR_PP_NUM - 1));
	return 1.0f + qbi::floor (qbi::min_ (1.0f, value / (50.0f + (50.0f * tier))) * 9.0f);
}

// vr_playerplates.qc:38
float VR_PP_Order (float k)
{
	const FnFrame frame (fnum::VR_PP_Order);
	// the cuirass
	if (k == 0.0f)
	{
		return 0.0f;
	}
	// the pauldrons
	if (k == 1.0f)
	{
		return 2.0f;
	}
	if (k == 2.0f)
	{
		return 3.0f;
	}
	// the helmet
	if (k == 3.0f)
	{
		return 1.0f;
	}
	// the thighs
	if (k == 4.0f)
	{
		return 6.0f;
	}
	if (k == 5.0f)
	{
		return 7.0f;
	}
	// the bracers
	if (k == 6.0f)
	{
		return 4.0f;
	}
	if (k == 7.0f)
	{
		return 5.0f;
	}
	// the shins
	if (k == 8.0f)
	{
		return 8.0f;
	}
	return 9.0f;
}

// vr_playerplates.qc:52
float VR_PP_CountOf (float mask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PP_CountOf);
	float ternary;
	float n = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_PP_NUM))
	{
		if ((float)((int)mask & (int)qc::VR_AgArmor_Bit (i)))
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		n = n + ternary;
		i = i + 1.0f;
	}
	return n;
}

// vr_playerplates.qc:63
glm::vec3 VR_PP_Where (Ent p, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PP_Where);
	glm::vec3 ternary, ternary_77510, ternary_77513, ternary_77516, ternary_77519, ternary_77522, ternary_77525,
	    ternary_77528, ternary_77531;
	glm::vec3 at = bi::limbpiece (p, i, 10.0f);
	if (qvne (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return at;
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	if (i == 0.0f)
	{
		ternary = glm::vec3 (0.0f, 0.0f, 12.0f);
	}
	else
	{
		if (i == 1.0f)
		{
			ternary_77510 = glm::vec3 (0.0f, 0.0f, 24.0f);
		}
		else
		{
			if (i == 2.0f)
			{
				ternary_77513 = glm::vec3 (0.0f, 10.0f, 16.0f);
			}
			else
			{
				if (i == 3.0f)
				{
					ternary_77516 = glm::vec3 (0.0f, -10.0f, 16.0f);
				}
				else
				{
					if (i == 4.0f)
					{
						ternary_77519 = glm::vec3 (8.0f, 14.0f, 4.0f);
					}
					else
					{
						if (i == 5.0f)
						{
							ternary_77522 = glm::vec3 (8.0f, -14.0f, 4.0f);
						}
						else
						{
							if (i == 6.0f)
							{
								ternary_77525 = glm::vec3 (0.0f, 5.0f, -8.0f);
							}
							else
							{
								if (i == 7.0f)
								{
									ternary_77528 = glm::vec3 (0.0f, -5.0f, -8.0f);
								}
								else
								{
									if (i == 8.0f)
									{
										ternary_77531 = glm::vec3 (0.0f, 5.0f, -18.0f);
									}
									else
									{
										ternary_77531 = glm::vec3 (0.0f, -5.0f, -18.0f);
									}
									ternary_77528 = ternary_77531;
								}
								ternary_77525 = ternary_77528;
							}
							ternary_77522 = ternary_77525;
						}
						ternary_77519 = ternary_77522;
					}
					ternary_77516 = ternary_77519;
				}
				ternary_77513 = ternary_77516;
			}
			ternary_77510 = ternary_77513;
		}
		ternary = ternary_77510;
	}
	glm::vec3 o = ternary;
	glm::vec3 v0 = E (p)->origin + (G->v_forward * o.x);
	v0 = v0 - (G->v_right * o.y);
	return v0 + (G->v_up * o.z);
}

// vr_playerplates.qc:77
float VR_PP_NextOff (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PP_NextOff);
	float best = -1.0f;
	float bestDist = 999999.0f;
	float hit = ((G->time - E (p)->vr_pp_hit_time) < 0.25f) && (E (p)->vr_pp_hit_time > 0.0f);
	// for(float k = VR_PP_NUM - 1; k >= 1; k--)
	float k = 9.0f;
	while (frame.turn () && (k >= 1.0f))
	{
		float i = qc::VR_PP_Order (k);
		float t0 = E (p)->vr_pp_mask;
		if ((float)((int)t0 & (int)qc::VR_AgArmor_Bit (i)))
		{
			if (!QI (hit))
			{
				return i;
			}
			QSETV (OFS_RETURN, qc::VR_PP_Where (p, i));
			float d = qbi::vlen (QV (OFS_RETURN) - E (p)->vr_pp_hit);
			if (d < bestDist)
			{
				bestDist = d;
				best = i;
			}
		}
		k = k + -1.0f;
	}
	if (best >= 0.0f)
	{
		return best;
	}
	return 0.0f;
}

// vr_playerplates.qc:102
void VR_PP_Pulse (float hand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PP_Pulse);
	bi::haptic (hand, 0.0f, 0.119999997f, 110.0f, 0.600000024f);
	G->vr_pp_pulses = G->vr_pp_pulses + 1.0f;
}

// vr_playerplates.qc:110
void VR_PP_Shed (Ent p, float i, float tier, float crack)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PP_Shed);
	float t0 = E (p)->vr_pp_mask;
	float t1 = E (p)->vr_pp_mask;
	p.set (&qfields::vr_pp_mask, t0 - ((float)((int)t1 & (int)qc::VR_AgArmor_Bit (i))));
	G->vr_pp_pops = G->vr_pp_pops + 1.0f;
	G->vr_pp_last_pop = i;
	if (crack != 0.0f)
	{
		// precache_sound(VR_AR_BREAK_SOUND);
		bi::precache_sound (Str (G->VR_AR_BREAK_SOUND_));
		// sound(p, CHAN_AUTO, VR_AR_BREAK_SOUND, max(0, min(4, cvar_hget(cvarh_vr_agrunt_armor_crack_volume))),
		t0 = qbi::max_ (0.0f, qbi::min_ (4.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_armor_crack_volume)));
		F (OFS_RETURN) = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_armor_crack_attn));
		qc::sound (p, 0.0f, Str (G->VR_AR_BREAK_SOUND_), t0, F (OFS_RETURN));
		G->vr_pp_cracks = G->vr_pp_cracks + 1.0f;
		if (E (p)->ishuman != 0.0f)
		{
			qc::VR_Haptic_Both (game::Fn (fnum::VR_PP_Pulse));
		}
	}
	if ((i != 1.0f) && (!G->deathmatch))
	{
		glm::vec3 at = bi::limbpiece (p, i, 10.0f);
		glm::vec3 out = at - E (p)->origin;
		out.z = 0.0f;
		t0 = qc::VR_AgArmor_ModelOf (qstr::progs_vrbody_mdl, i).bits ();
		bi::limbpiece (p, i, 11.0f);
		qc::VR_AgArmor_DebrisBroken (p,
		                             Str (QI (t0)),
		                             tier,
		                             i,
		                             at,
		                             QV (OFS_RETURN),
		                             (E (p)->velocity + (qbi::normalize (out) * (60.0f + (40.0f * qbi::random ())))) +
		                                 glm::vec3 (0.0f, 0.0f, 90.0f));
	}
}

// vr_playerplates.qc:138
void VR_PP_Frame (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PP_Frame);
	float t1;
	if (!QI (bi::clientpref (p, G->cvarh_vr_player_plates)))
	{
		p.set (&qfields::vr_pp_type, 0.0f);
		p.set (&qfields::vr_pp_mask, 0.0f);
		return;
	}
	float tier = qc::VR_PP_Tier (p);
	float want = qc::VR_PP_Count (tier, E (p)->armorvalue);
	float have = qc::VR_PP_CountOf (E (p)->vr_pp_mask);
	float shedTier = E (p)->vr_pp_type > 0.0f ? E (p)->vr_pp_type : qbi::max_ (tier, 1.0f);
	float crack = 1.0f;
	while (frame.turn () && (have > want))
	{
		qc::VR_PP_Shed (p, qc::VR_PP_NextOff (p), shedTier, crack);
		crack = 0.0f;
		have = have - 1.0f;
	}
	float k = 0.0f;
	while (frame.turn ())
	{
		t1 = have < want;
		if (!((k < qk::VR_PP_NUM) && t1))
			break;
		float b = qc::VR_AgArmor_Bit (qc::VR_PP_Order (k));
		if (!QI ((float)((int)E (p)->vr_pp_mask & (int)b)))
		{
			p.set (&qfields::vr_pp_mask, E (p)->vr_pp_mask + b);
			have = have + 1.0f;
		}
		k = k + 1.0f;
	}
	if ((want > 0.0f) && !(float)((int)E (p)->vr_pp_mask & (int)1.0f))
	{
		float last = qc::VR_PP_NextOff (p);
		float t0 = E (p)->vr_pp_mask;
		t1 = E (p)->vr_pp_mask;
		p.set (&qfields::vr_pp_mask, (t0 - ((float)((int)t1 & (int)qc::VR_AgArmor_Bit (last)))) + 1.0f);
	}
	p.set (&qfields::vr_pp_type, tier);
}

// vr_playerplates.qc:177
void VR_PP_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PP_Precache);
	// Any joining player may opt into plates, even when the host does not.
	// Only non-deathmatch games shed debris.
	if (!G->deathmatch || bi::hostpref (G->cvarh_vr_player_plates))
	{
		qc::VR_AgArmor_PrecacheOf (qstr::progs_vrbody_mdl);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
