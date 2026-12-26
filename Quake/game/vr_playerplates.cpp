// vr_playerplates.cpp -- the game code of QuakeC's vr_playerplates.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/vr_agarmor.h"
#include "gview/vr_playerplates.h"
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
	// if(p.armorvalue <= 0)
	if (E (p)->armorvalue <= 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// return p.armortype >= 0.75 ? 3 : p.armortype >= 0.55 ? 2 : 1;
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
	float t0;
	// if(tier <= 0 || value <= 0)
	if ((tier <= 0.0f) || (value <= 0.0f))
	{
		// return 0;
		return 0.0f;
	}
	// return 1 + floor(min(1, value / (50 + 50 * tier)) * (VR_PP_NUM - 1));
	t0 = 1.0f + qbi::floor (qbi::min_ (1.0f, value / (50.0f + (50.0f * tier))) * 9.0f);
	return t0;
}

// vr_playerplates.qc:38
float VR_PP_Order (float k)
{
	const FnFrame frame (fnum::VR_PP_Order);
	// if(k == 0) return 0; // the cuirass
	if (k == 0.0f)
	{
		return 0.0f;
	}
	// if(k == 1) return 2; // the pauldrons
	if (k == 1.0f)
	{
		return 2.0f;
	}
	// if(k == 2) return 3;
	if (k == 2.0f)
	{
		return 3.0f;
	}
	// if(k == 3) return 1; // the helmet
	if (k == 3.0f)
	{
		return 1.0f;
	}
	// if(k == 4) return 6; // the thighs
	if (k == 4.0f)
	{
		return 6.0f;
	}
	// if(k == 5) return 7;
	if (k == 5.0f)
	{
		return 7.0f;
	}
	// if(k == 6) return 4; // the bracers
	if (k == 6.0f)
	{
		return 4.0f;
	}
	// if(k == 7) return 5;
	if (k == 7.0f)
	{
		return 5.0f;
	}
	// if(k == 8) return 8; // the shins
	if (k == 8.0f)
	{
		return 8.0f;
	}
	// return 9;
	return 9.0f;
}

// vr_playerplates.qc:52
float VR_PP_CountOf (float mask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PP_CountOf);
	float n, i, ternary, t0;
	// float n = 0;
	n = 0.0f;
	// for(float i = 0; i < VR_PP_NUM; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->MOVETYPE_BOUNCE_))
			break;
		// n = n + ((mask & VR_AgArmor_Bit(i)) ? 1 : 0);
		t0 = (float)((int)mask & (int)qc::VR_AgArmor_Bit (i));
		if (t0 != 0.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		n = n + ternary;
		// }
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_playerplates.qc:63
glm::vec3 VR_PP_Where (Ent p, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PP_Where);
	glm::vec3 at, o, ternary, ternary_77510, ternary_77513, ternary_77516, ternary_77519, ternary_77522, ternary_77525,
	    ternary_77528, ternary_77531, v0;
	// vector at = limbpiece(p, i, 10);
	at = bi::limbpiece (p, i, 10.0f);
	// if(at != '0 0 0')
	if (qvne (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return at;
		return at;
	}
	// makevectors([0, p.angles_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// vector o = i == 0 ? '0 0 12' : i == 1 ? '0 0 24' : i == 2 ? '0 10 16' : i == 3 ? '0 -10 16' : i == 4 ? '8 14 4' :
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
						// i == 5 ? '8 -14 4' : i == 6 ? '0 5 -8' : i == 7 ? '0 -5 -8' : i == 8 ? '0 5 -18' : '0 -5 -18';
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
	o = ternary;
	// return p.origin + v_forward * o_x - v_right * o_y + v_up * o_z;
	v0 = E (p)->origin + (G->v_forward * o.x);
	v0 = v0 - (G->v_right * o.y);
	return v0 + (G->v_up * o.z);
}

// vr_playerplates.qc:77
float VR_PP_NextOff (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PP_NextOff);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float best, bestDist, hit, k, i, d, ternary, t0;
	// float best = -1;
	best = -1.0f;
	// float bestDist = 999999;
	bestDist = 999999.0f;
	// float hit = time - p.vr_pp_hit_time < 0.25 && p.vr_pp_hit_time > 0;
	t0 = (G->time - E (p)->vr_pp_hit_time) < 0.25f;
	if (QI (t0))
	{
		t1 = E (p)->vr_pp_hit_time > 0.0f;
	}
	hit = t0 && t1;
	// for(float k = VR_PP_NUM - 1; k >= 1; k--)
	k = 9.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k >= 1.0f))
			break;
		// float i = VR_PP_Order(k);
		i = qc::VR_PP_Order (k);
		// if(p.vr_pp_mask & VR_AgArmor_Bit(i))
		t0 = E (p)->vr_pp_mask;
		t0 = (float)((int)t0 & (int)qc::VR_AgArmor_Bit (i));
		if (t0 != 0.0f)
		{
			// if(!hit)
			if (!QI (hit))
			{
				// return i;
				return i;
			}
			// float d = vlen(VR_PP_Where(p, i) - p.vr_pp_hit);
			QSETV (OFS_RETURN, qc::VR_PP_Where (p, i));
			d = qbi::vlen (QV (OFS_RETURN) - E (p)->vr_pp_hit);
			// if(d < bestDist)
			if (d < bestDist)
			{
				// bestDist = d;
				bestDist = d;
				// best = i;
				best = i;
			}
			// }
		}
		k = k + -1.0f;
	}
	// return best >= 0 ? best : 0;
	if (best >= 0.0f)
	{
		ternary = best;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_playerplates.qc:102
void VR_PP_Pulse (float hand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PP_Pulse);
	// haptic(hand, 0, 0.12, 110, 0.6);
	bi::haptic (hand, 0.0f, 0.119999997f, 110.0f, 0.600000024f);
	// vr_pp_pulses = vr_pp_pulses + 1;
	G->vr_pp_pulses = G->vr_pp_pulses + 1.0f;
	// };
}

// vr_playerplates.qc:110
void VR_PP_Shed (Ent p, float i, float tier, float crack)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PP_Shed);
	float t0, t1;
	glm::vec3 at, out, v0, v1, v2;
	// p.vr_pp_mask = p.vr_pp_mask - (p.vr_pp_mask & VR_AgArmor_Bit(i));
	t0 = E (p)->vr_pp_mask;
	t1 = E (p)->vr_pp_mask;
	t1 = (float)((int)t1 & (int)qc::VR_AgArmor_Bit (i));
	t0 = t0 - t1;
	p.set (&qfields::vr_pp_mask, t0);
	// vr_pp_pops = vr_pp_pops + 1;
	G->vr_pp_pops = G->vr_pp_pops + 1.0f;
	// vr_pp_last_pop = i;
	G->vr_pp_last_pop = i;
	// if(crack)
	if (crack != 0.0f)
	{
		// precache_sound(VR_AR_BREAK_SOUND);
		bi::precache_sound (Str (G->VR_AR_BREAK_SOUND_));
		// sound(p, CHAN_AUTO, VR_AR_BREAK_SOUND, max(0, min(4, cvar_hget(cvarh_vr_agrunt_armor_crack_volume))),
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_armor_crack_volume);
		F (OFS_RETURN) = qbi::min_ (4.0f, F (OFS_RETURN));
		F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
		// max(0, cvar_hget(cvarh_vr_agrunt_armor_crack_attn)));
		t0 = F (OFS_RETURN);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_armor_crack_attn);
		F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
		qc::sound (p, G->cVR_OffHand, Str (G->VR_AR_BREAK_SOUND_), t0, F (OFS_RETURN));
		// vr_pp_cracks = vr_pp_cracks + 1;
		G->vr_pp_cracks = G->vr_pp_cracks + 1.0f;
		// if(p.ishuman)
		if (E (p)->ishuman != 0.0f)
		{
			// VR_Haptic_Both(VR_PP_Pulse);
			qc::VR_Haptic_Both (G->VR_PP_Pulse);
		}
		// if(i != 1 && !deathmatch)
	}
	if ((i != 1.0f) && (!G->deathmatch))
	{
		// vector at = limbpiece(p, i, 10);
		at = bi::limbpiece (p, i, 10.0f);
		// vector out = at - p.origin;
		out = at - E (p)->origin;
		// out_z = 0;
		out.z = 0.0f;
		// VR_AgArmor_DebrisBroken(p, VR_AgArmor_ModelOf("progs/vrbody.mdl", i), tier, i, at, limbpiece(p, i, 11),
		t0 = qc::VR_AgArmor_ModelOf (qstr::progs_vrbody_mdl, i).bits ();
		bi::limbpiece (p, i, 11.0f);
		// p.velocity + normalize(out) * (60 + 40 * random()) + '0 0 90');
		v0 = E (p)->velocity;
		v1 = QV (OFS_RETURN);
		v2 = qbi::normalize (out);
		t1 = 40.0f * qbi::random ();
		qc::VR_AgArmor_DebrisBroken (p, Str (QI (t0)), tier, i, at, v1, (v0 + (v2 * (60.0f + t1))) + glm::vec3 (0.0f, 0.0f, 90.0f));
	}
	// };
}

// vr_playerplates.qc:138
void VR_PP_Frame (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PP_Frame);
	float tier, want, have, shedTier, ternary, crack, k, b, last, t0, t1;
	// if(!cvar_hget(cvarh_vr_player_plates))
	t0 = bi::clientpref (p, G->cvarh_vr_player_plates);
	if (!QI (t0))
	{
		// p.vr_pp_type = 0;
		p.set (&qfields::vr_pp_type, 0.0f);
		// p.vr_pp_mask = 0;
		p.set (&qfields::vr_pp_mask, 0.0f);
		// return;
		return;
	}
	// float tier = VR_PP_Tier(p);
	tier = qc::VR_PP_Tier (p);
	// float want = VR_PP_Count(tier, p.armorvalue);
	want = qc::VR_PP_Count (tier, E (p)->armorvalue);
	// float have = VR_PP_CountOf(p.vr_pp_mask);
	have = qc::VR_PP_CountOf (E (p)->vr_pp_mask);
	// float shedTier = p.vr_pp_type > 0 ? p.vr_pp_type : max(tier, 1);
	if (E (p)->vr_pp_type > 0.0f)
	{
		ternary = E (p)->vr_pp_type;
	}
	else
	{
		ternary = qbi::max_ (tier, 1.0f);
	}
	shedTier = ternary;
	// float crack = TRUE;
	crack = G->TRUE_;
	// while(have > want)
	for (;;)
	{
		frame.loop ();
		if (!(have > want))
			break;
		// VR_PP_Shed(p, VR_PP_NextOff(p), shedTier, crack);
		qc::VR_PP_Shed (p, qc::VR_PP_NextOff (p), shedTier, crack);
		// crack = FALSE;
		crack = G->cVR_OffHand;
		// have = have - 1;
		have = have - 1.0f;
	}
	// }
	// for(float k = 0; k < VR_PP_NUM && have < want; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		t1 = have < want;
		if (!((k < G->MOVETYPE_BOUNCE_) && t1))
			break;
		// float b = VR_AgArmor_Bit(VR_PP_Order(k));
		b = qc::VR_AgArmor_Bit (qc::VR_PP_Order (k));
		// if(!(p.vr_pp_mask & b))
		if (!QI ((float)((int)E (p)->vr_pp_mask & (int)b)))
		{
			// p.vr_pp_mask = p.vr_pp_mask + b;
			p.set (&qfields::vr_pp_mask, E (p)->vr_pp_mask + b);
			// have = have + 1;
			have = have + 1.0f;
		}
		// }
		k = k + 1.0f;
	}
	// if(want > 0 && !(p.vr_pp_mask & 1))
	t0 = want > 0.0f;
	if (QI (t0))
	{
		t1 = !(float)((int)E (p)->vr_pp_mask & (int)1.0f);
	}
	if (t0 && t1)
	{
		// float last = VR_PP_NextOff(p);
		last = qc::VR_PP_NextOff (p);
		// p.vr_pp_mask = p.vr_pp_mask - (p.vr_pp_mask & VR_AgArmor_Bit(last)) + 1;
		t0 = E (p)->vr_pp_mask;
		t1 = E (p)->vr_pp_mask;
		t1 = (float)((int)t1 & (int)qc::VR_AgArmor_Bit (last));
		t0 = (t0 - t1) + 1.0f;
		p.set (&qfields::vr_pp_mask, t0);
	}
	// p.vr_pp_type = tier;
	p.set (&qfields::vr_pp_type, tier);
	// };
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
		// VR_AgArmor_PrecacheOf("progs/vrbody.mdl");
		qc::VR_AgArmor_PrecacheOf (qstr::progs_vrbody_mdl);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_PP_Tier ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PP_Tier (Ent (I (OFS_PARM0)));
}
void VR_PP_Count ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PP_Count (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_PP_Order ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PP_Order (F (OFS_PARM0));
}
void VR_PP_CountOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PP_CountOf (F (OFS_PARM0));
}
void VR_PP_Where ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_PP_Where (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_PP_NextOff ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PP_NextOff (Ent (I (OFS_PARM0)));
}
void VR_PP_Pulse ()
{
	float* const qg = qcvm->globals;
	qc::VR_PP_Pulse (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_PP_Shed ()
{
	float* const qg = qcvm->globals;
	qc::VR_PP_Shed (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_PP_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_PP_Frame (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PP_Precache ()
{
	float* const qg = qcvm->globals;
	qc::VR_PP_Precache ();
	QCPP_DONEG ();
}
} // namespace qct
