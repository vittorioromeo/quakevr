// vr_ad_player.cpp -- the game code of QuakeC's vr_ad_player.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "gview/vr_ad_player.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int AD_DebuffsTick = 19514;
constexpr int VR_AD_Tint = 19515;
constexpr int VR_AD_BurnDebuff = 19516;
constexpr int AD_BurnHurt = 19517;
constexpr int AD_AmmoOf = 19518;
constexpr int AD_Resists = 19519;
constexpr int AD_ResistTellsPrecache = 19520;
constexpr int AD_Resist = 19521;
constexpr int VR_AD_LadderSpawned = 19522;
constexpr int VR_AD_ViewOfs = 19523;
constexpr int AD_Evil = 19524;
constexpr int AD_EvilStart = 19525;
constexpr int AD_EvilHealth = 19526;
constexpr int AD_LoadedGame = 19527;
constexpr int AD_EvilFrame = 19528;
constexpr int VR_AD_SetSkill = 19529;
constexpr int VR_AD_LadderManual = 19530;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ad_resistance_s_takes_g_of {70415}; // "AD resistance: %s takes %g of %g (ammo %g, resists %g)\n"
constexpr game::StrImm burning_ad_s_burning_on_s {70414}; // "burning: AD's burning on %s: our fire for %g s (AD's dama..."
constexpr game::StrImm enforcer_laser {61957}; // "enforcer_laser"
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm hiplaser {55221}; // "hiplaser"
constexpr game::StrImm knightspike {55222}; // "knightspike"
constexpr game::StrImm laser {55220}; // "laser"
constexpr game::StrImm lava_spike {55219}; // "lava_spike"
constexpr game::StrImm minigrenade {55217}; // "MiniGrenade"
constexpr game::StrImm missile {55215}; // "missile"
constexpr game::StrImm mjolnir_s_lightning {56966}; // "Mjolnir's lightning"
constexpr game::StrImm multigrenade {54666}; // "MultiGrenade"
constexpr game::StrImm multirocket {55216}; // "MultiRocket"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm ogre_grenade {56879}; // "ogre_grenade"
constexpr game::StrImm ogre_missile {63000}; // "ogre_missile"
constexpr game::StrImm on {58909}; // "on"
constexpr game::StrImm plasma {53560}; // "plasma"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm proximity_grenade {54665}; // "proximity_grenade"
constexpr game::StrImm rifle_laser {58107}; // "rifle_laser"
constexpr game::StrImm scratch4 {51106}; // "scratch4"
constexpr game::StrImm skill {51107}; // "skill"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm vr_ad_evil {51126}; // "vr_ad_evil"
constexpr game::StrImm vr_arcane_dimensions_evil_skill_s {70416}; // "VR: Arcane Dimensions' Evil skill %s (skill %g)\n"
constexpr game::StrImm wizspike {55223}; // "wizspike"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_ad_player.qc:22
void AD_DebuffsTick ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_DebuffsTick);
	// ad_ClientDeBuff();
	qc::ad_ClientDeBuff ();
	// };
}

// vr_ad_player.qc:39
float VR_AD_Tint (Ent targ, glm::vec3 colour, float density, float fade)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Tint);
	float r, g_, b, ternary, t0, t1;
	// if(!(targ.flags & FL_CLIENT))
	if (!QI ((float)((int)E (targ)->flags & (int)G->FL_CLIENT_)))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// float r = rint(min(255, max(0, colour_x))), g = rint(min(255, max(0, colour_y))), b = rint(min(255, max(0, colour_z)));
	r = qbi::rint (qbi::min_ (255.0f, qbi::max_ (0.0f, colour.x)));
	g_ = qbi::rint (qbi::min_ (255.0f, qbi::max_ (0.0f, colour.y)));
	b = qbi::rint (qbi::min_ (255.0f, qbi::max_ (0.0f, colour.z)));
	// targ.vr_ad_tint = r * 65536 + g * 256 + b;
	t0 = ((r * 65536.0f) + (g_ * 256.0f)) + b;
	targ.set (&qfields::vr_ad_tint, t0);
	// targ.vr_ad_tintden = rint(min(255, max(0, density))) + (fade ? 256 : 0);
	t1 = qbi::rint (qbi::min_ (255.0f, qbi::max_ (0.0f, density)));
	if (fade != 0.0f)
	{
		ternary = 256.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	t0 = t1 + ternary;
	targ.set (&qfields::vr_ad_tintden, t0);
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_player.qc:55
float VR_AD_BurnDebuff (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_BurnDebuff);
	float t4 = F (86613); // (read before written on a path: the VM's slot)
	float left, ternary, len, a, t3;
	glm::vec3 out, at;
	// if(!(targ.flags & FL_CLIENT))
	if (!QI ((float)((int)E (targ)->flags & (int)G->FL_CLIENT_)))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(targ.waterlevel >= 3 || (targ.items & (IT_INVULNERABILITY | IT_SUIT)) || targ.health <= 0)
	t3 = E (targ)->waterlevel >= 3.0f;
	if (!QI (t3))
	{
		t4 = (float)((int)E (targ)->items & (int)3145728.0f);
	}
	if ((t3 || t4) || E (targ)->health <= 0.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// float left = AD_Burning(targ) ? max(0, targ.burn_fire.burn_end - time) : 0;
	t3 = qc::AD_Burning (targ) != 0.0f;
	if (QI (t3))
	{
		t3 = qbi::max_ (0.0f, E (E (targ)->burn_fire)->burn_end - G->time);
		ternary = t3;
	}
	else
	{
		ternary = 0.0f;
	}
	left = ternary;
	// if(left >= ad_DEBUFF_BURN_MAX)
	if (left >= G->MOVETYPE_BOUNCE_)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// float len = min(ad_DEBUFF_BURN_MAX, left + rint(5 * ad_skill + 3 + 2 * random()));
	t3 = (5.0f * G->ad_skill) + 3.0f;
	t4 = 2.0f * qbi::random ();
	t3 = left + qbi::rint (t3 + t4);
	len = qbi::min_ (G->MOVETYPE_BOUNCE_, t3);
	// float a = random() * 360;
	a = qbi::random () * 360.0f;
	// vector out = '0 0 0';
	out = glm::vec3 (0.0f, 0.0f, 0.0f);
	// out_x = cos(a * (3.14159265 / 180));
	out.x = qbi::cos (a * 0.0174532924f);
	// out_y = sin(a * (3.14159265 / 180));
	out.y = qbi::sin (a * 0.0174532924f);
	// vector at = targ.origin + out * 8;
	at = E (targ)->origin + (out * 8.0f);
	// at_z = targ.origin_z + random() * 16 - 8;
	t3 = E (targ)->origin.z;
	t4 = qbi::random () * 16.0f;
	at.z = (t3 + t4) - 8.0f;
	// vr_burn_part = 0;
	G->vr_burn_part = 0.0f;
	// vr_burn_out = out;
	G->vr_burn_out = out;
	// vr_burn_len = len;
	G->vr_burn_len = len;
	// VR_Burn_Ignite(targ, self, at, out * -1, VR_BURN_TOUCH);
	qc::VR_Burn_Ignite (targ, self, at, out * -1.0f, G->TRUE_);
	// vr_burn_len = 0;
	G->vr_burn_len = 0.0f;
	// vr_burn_part = 0;
	G->vr_burn_part = 0.0f;
	// vr_burn_out = '0 0 0';
	G->vr_burn_out = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(!AD_Burning(targ))
	t3 = qc::AD_Burning (targ);
	if (!QI (t3))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!targ.burn_fire.vr_ad_burn)
	if (!QI (E (E (targ)->burn_fire)->vr_ad_burn))
	{
		// targ.burn_fire.vr_ad_burn = TRUE;
		E (targ)->burn_fire.set (&qfields::vr_ad_burn, G->TRUE_);
		// targ.burn_fire.vr_ad_burnnext = time;
		E (targ)->burn_fire.set (&qfields::vr_ad_burnnext, G->time);
	}
	// dprint(sprintf("burning: AD's burning on %s: our fire for %g s (AD's damage)\n", targ.classname, len));
	bi::dprint (bi::sprintf (qstr::burning_ad_s_burning_on_s, E (targ)->classname.bits (), len));
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_player.qc:99
float AD_BurnHurt (Ent xFire, Ent xVictim)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_BurnHurt);
	float type, t1;
	// if(!xFire.vr_ad_burn)
	if (!QI (E (xFire)->vr_ad_burn))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(time >= xFire.vr_ad_burnnext && xVictim.takedamage && xVictim.health > 0)
	t1 = E (xVictim)->takedamage;
	if (((G->time >= E (xFire)->vr_ad_burnnext) && t1) && E (xVictim)->health > 0.0f)
	{
		// xFire.vr_ad_burnnext = time + 1;
		xFire.set (&qfields::vr_ad_burnnext, G->time + 1.0f);
		// float type = xVictim.armortype;
		type = E (xVictim)->armortype;
		// xVictim.armortype = 0;
		xVictim.set (&qfields::armortype, 0.0f);
		// VR_Hit_BeginBloodless(xFire.burn_flames.origin, '0 0 -1'); // (fire: no blood)
		qc::VR_Hit_BeginBloodless (E (E (xFire)->burn_flames)->origin, glm::vec3 (0.0f, 0.0f, -1.0f));
		// T_Damage(xVictim, xFire, xFire.owner, ad_DEBUFF_BURN_DMG);
		qc::T_Damage (xVictim, xFire, E (xFire)->owner, G->TRUE_);
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// if(xVictim.armortype == 0)
		if (E (xVictim)->armortype == 0.0f)
		{
			// xVictim.armortype = type;
			xVictim.set (&qfields::armortype, type);
		}
		// return TRUE;
	}
	return G->TRUE_;
}

// vr_ad_player.qc:132
float AD_AmmoOf (Ent inflictor, Ent, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_AmmoOf);
	int c;
	bool t0;
	// if(vr_ad_ammo)
	if (G->vr_ad_ammo != 0.0f)
	{
		// return vr_ad_ammo;
		return G->vr_ad_ammo;
	}
	// if(isVRMelee || hit_kind == QVR_HITKIND_MELEE || hit_kind == QVR_HITKIND_HEADBUTT || hit_kind == QVR_HITKIND_BASH ||
	t0 = (isVRMelee || (G->hit_kind == G->TRUE_)) || (G->hit_kind == G->VR_ATT_DAGGER_);
	t0 = t0 || (G->hit_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// hit_kind == QVR_HITKIND_SHOVE || hit_kind == QVR_HITKIND_BLEED)
	t0 = t0 || (G->hit_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	if (t0 || (G->hit_kind == G->AID_PLASMA_))
	{
		// return 0;
		return 0.0f;
	}
	// if(discharged || hit_weapon == "Mjolnir's lightning")
	if (G->discharged || QCPP_SEQ (G->hit_weapon, qstr::mjolnir_s_lightning))
	{
		// return AD_AMMO_CELLS;
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(hit_kind == QVR_HITKIND_SHOT)
	if (G->hit_kind == G->AID_LAVA_NAILS_)
	{
		// return AD_AMMO_SHELLS; // (lightning tags itself: VR_LightningHit)
		return G->TRUE_;
	}
	// if(hit_kind == QVR_HITKIND_SPLASH)
	if (G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// return AD_AMMO_ROCKETS;
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// string c = inflictor.classname;
	c = E (inflictor)->classname.id ();
	// if(c == "spike" || c == "lava_spike" || c == "knightspike" || c == "wizspike")
	t0 = QCPP_SEQ (c, qstr::spike) || QCPP_SEQ (c, qstr::lava_spike);
	t0 = t0 || QCPP_SEQ (c, qstr::knightspike);
	if (t0 || QCPP_SEQ (c, qstr::wizspike))
	{
		// return AD_AMMO_NAILS;
		return G->VR_ATT_DAGGER_;
	}
	// if(c == "missile" || c == "grenade" || c == "MultiGrenade" || c == "MiniGrenade" || c == "MultiRocket" ||
	t0 = QCPP_SEQ (c, qstr::missile) || QCPP_SEQ (c, qstr::grenade);
	t0 = t0 || QCPP_SEQ (c, qstr::multigrenade);
	t0 = t0 || QCPP_SEQ (c, qstr::minigrenade);
	t0 = t0 || QCPP_SEQ (c, qstr::multirocket);
	// c == "proximity_grenade" || c == "ogre_grenade" || c == "ogre_missile")
	t0 = t0 || QCPP_SEQ (c, qstr::proximity_grenade);
	t0 = t0 || QCPP_SEQ (c, qstr::ogre_grenade);
	if (t0 || QCPP_SEQ (c, qstr::ogre_missile))
	{
		// return AD_AMMO_ROCKETS;
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(c == "plasma" || c == "laser" || c == "hiplaser" || c == "rifle_laser" || c == "enforcer_laser")
	t0 = QCPP_SEQ (c, qstr::plasma) || QCPP_SEQ (c, qstr::laser);
	t0 = t0 || QCPP_SEQ (c, qstr::hiplaser);
	t0 = t0 || QCPP_SEQ (c, qstr::rifle_laser);
	if (t0 || QCPP_SEQ (c, qstr::enforcer_laser))
	{
		// return AD_AMMO_CELLS;
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// return 0;
	return 0.0f;
}

// vr_ad_player.qc:173
float AD_Resists (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Resists);
	float t1 = F (86613); // (read before written on a path: the VM's slot)
	float t0;
	// if(!VR_AD_FeatureScope(cvar_hget(cvarh_vr_ad_resistance))) return FALSE;
	t0 = qc::VR_AD_FeatureScope (qbi::cvar_hget (G->cvarh_vr_ad_resistance));
	if (!QI (t0))
	{
		return 0.0f;
	}
	// if(!targ.ad_resist_shells && !targ.ad_resist_nails && !targ.ad_resist_rockets && !targ.ad_resist_cells)
	t0 = !E (targ)->ad_resist_shells;
	if (QI (t0))
	{
		t1 = !E (targ)->ad_resist_nails;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !E (targ)->ad_resist_rockets;
	}
	if ((t0 && t1) && !E (targ)->ad_resist_cells)
	{
		// return FALSE;
		return 0.0f;
	}
	// return AD_Rules() || AD_Run(targ);
	t0 = qc::AD_Rules ();
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::AD_Run (targ);
	}
	return t0 || F (OFS_RETURN);
}

// vr_ad_player.qc:186
void AD_ResistTellsPrecache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ResistTellsPrecache);
	// precache_model(ad_SBURST_SMOKE);
	bi::precache_model (Str (G->ad_SBURST_SMOKE));
	// precache_model(ad_MODEL_PROJ_SMOKE);
	bi::precache_model (Str (G->ad_MODEL_PROJ_SMOKE));
	// precache_model(ad_MODEL_PROJ_FLESH);
	bi::precache_model (Str (G->ad_MODEL_PROJ_FLESH));
	// precache_model(ad_MODEL_PROJ_FLESHP);
	bi::precache_model (Str (G->ad_MODEL_PROJ_FLESHP));
	// precache_sound(ad_SOUND_RESIST_ROCKET);
	bi::precache_sound (Str (G->ad_SOUND_RESIST_ROCKET));
	// };
}

// vr_ad_player.qc:198
float AD_Resist (Ent targ, Ent inflictor, Ent attacker, float damage, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Resist);
	float ammo, r, ternary, ternary_77507, ternary_77508, ternary_77509, left, t0;
	glm::vec3 at, ternary_77514, ternary_77517;
	// if(vr_ad_ourdamage || !AD_Resists(targ))
	t0 = G->vr_ad_ourdamage != 0.0f;
	if (!QI (t0))
	{
		t0 = !qc::AD_Resists (targ);
	}
	if (G->vr_ad_ourdamage || t0)
	{
		// return damage;
		return damage;
	}
	// float ammo = AD_AmmoOf(inflictor, attacker, isVRMelee);
	ammo = qc::AD_AmmoOf (inflictor, attacker, isVRMelee);
	// float r = ammo == AD_AMMO_SHELLS ? targ.ad_resist_shells : ammo == AD_AMMO_NAILS ? targ.ad_resist_nails :
	if (ammo == G->TRUE_)
	{
		ternary = E (targ)->ad_resist_shells;
	}
	else
	{
		if (ammo == G->VR_ATT_DAGGER_)
		{
			ternary_77507 = E (targ)->ad_resist_nails;
			// ammo == AD_AMMO_ROCKETS ? targ.ad_resist_rockets : ammo == AD_AMMO_CELLS ? targ.ad_resist_cells : 0;
		}
		else
		{
			if (ammo == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				ternary_77508 = E (targ)->ad_resist_rockets;
			}
			else
			{
				if (ammo == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
				{
					ternary_77509 = E (targ)->ad_resist_cells;
				}
				else
				{
					ternary_77509 = 0.0f;
				}
				ternary_77508 = ternary_77509;
			}
			ternary_77507 = ternary_77508;
		}
		ternary = ternary_77507;
	}
	r = ternary;
	// if(r == 0)
	if (r == 0.0f)
	{
		// return damage;
		return damage;
	}
	// float left = damage * (1 - r);
	left = damage * (1.0f - r);
	// if(r > 0)
	if (r > 0.0f)
	{
		// if(!AD_Rules())
		t0 = qc::AD_Rules ();
		if (!QI (t0))
		{
			// AD_ResistTellsPrecache();
			qc::AD_ResistTellsPrecache ();
		}
		// vector at = hit_pos != '0 0 0' ? hit_pos : inflictor != attacker ? inflictor.origin : (targ.absmin + targ.absmax) * 0.5;
		if (qvne (G->hit_pos, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			ternary_77514 = G->hit_pos;
		}
		else
		{
			if (inflictor != attacker)
			{
				ternary_77517 = E (inflictor)->origin;
			}
			else
			{
				ternary_77517 = (E (targ)->absmin + E (targ)->absmax) * 0.5f;
			}
			ternary_77514 = ternary_77517;
		}
		at = ternary_77514;
		// entity oself = self;
		// self = attacker;
		const SelfScope selfScope (attacker);
		// if(ammo == AD_AMMO_SHELLS) ad_Resist_Shells(targ, at, hit_dir * 300, left);
		if (ammo == G->TRUE_)
		{
			qc::ad_Resist_Shells (targ, at, G->hit_dir * 300.0f, left);
			// else if(ammo == AD_AMMO_NAILS) ad_Resist_Nails(targ, at);
		}
		else if (ammo == G->VR_ATT_DAGGER_)
		{
			qc::ad_Resist_Nails (targ, at);
			// else if(ammo == AD_AMMO_ROCKETS) ad_Resist_Rockets(targ, at);
		}
		else if (ammo == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			qc::ad_Resist_Rockets (targ, at);
			// else ad_Resist_Lightning(targ, at);
		}
		else
		{
			qc::ad_Resist_Lightning (game::self (), targ, at);
			// self = oself;
		}
	}
	// if(cvar_hget(cvarh_developer))
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		// dprint(sprintf("AD resistance: %s takes %g of %g (ammo %g, resists %g)\n", targ.classname, left, damage, ammo, r));
		bi::dprint (bi::sprintf (qstr::ad_resistance_s_takes_g_of, E (targ)->classname.bits (), left, damage, ammo, r));
	}
	// return left;
	return left;
}

// vr_ad_player.qc:241
void VR_AD_LadderSpawned (Ent self)
{
	const FnFrame frame (fnum::VR_AD_LadderSpawned);
	// self.vr_climb_ladder = 1;
	self.set (&qfields::vr_climb_ladder, 1.0f);
	// };
}

// vr_ad_player.qc:258
glm::vec3 VR_AD_ViewOfs (Ent e)
{
	const FnFrame frame (fnum::VR_AD_ViewOfs);
	// return VR_SightOfs(e);
	return qc::VR_SightOfs (e);
}

// vr_ad_player.qc:273
float AD_Evil ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Evil);
	float t0;
	// return vr_ad_evil_on && vr_ad_data && skill >= 3 && !deathmatch;
	t0 = (G->vr_ad_evil_on && G->vr_ad_data) && (G->skill >= 3.0f);
	return t0 && (!G->deathmatch);
}

// vr_ad_player.qc:279
void AD_EvilStart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_EvilStart);
	int ternary;
	// vr_ad_evil_on = cvar_hget(cvarh_vr_ad_evil) != 0;
	G->vr_ad_evil_on = qbi::cvar_hget (G->cvarh_vr_ad_evil) != 0.0f;
	// cvar_set("scratch4", vr_ad_evil_on ? "1" : "0");
	if (G->vr_ad_evil_on != 0.0f)
	{
		ternary = qstr::n1.id ();
	}
	else
	{
		ternary = qstr::n0.id ();
	}
	bi::cvar_set (qstr::scratch4, Str (ternary));
	// };
}

// vr_ad_player.qc:286
void AD_EvilHealth ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_EvilHealth);
	int p;
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// p.max_health = VR_MaxHealth(p);
		Ent (p).set (&qfields::max_health, qc::VR_MaxHealth (Ent (p)));
		// if(p.health > p.max_health)
		if (E (p)->health > E (p)->max_health)
		{
			// p.health = p.max_health;
			Ent (p).set (&qfields::health, E (p)->max_health);
		}
		// }
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// };
}

// vr_ad_player.qc:300
void AD_LoadedGame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_LoadedGame);
	int ternary, ternary_77500, lp;
	// cvar_set("vr_ad_evil", vr_ad_evil_on ? "1" : "0");
	if (G->vr_ad_evil_on != 0.0f)
	{
		ternary = qstr::n1.id ();
	}
	else
	{
		ternary = qstr::n0.id ();
	}
	bi::cvar_set (qstr::vr_ad_evil, Str (ternary));
	// cvar_set("scratch4", vr_ad_evil_on ? "1" : "0");
	if (G->vr_ad_evil_on != 0.0f)
	{
		ternary_77500 = qstr::n1.id ();
	}
	else
	{
		ternary_77500 = qstr::n0.id ();
	}
	bi::cvar_set (qstr::scratch4, Str (ternary_77500));
	// for(entity lp = VR_Player(); lp; lp = VR_NextPlayer(lp))
	lp = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!lp)
			break;
		// AD_UpgradesToWeapons(lp);
		qc::AD_UpgradesToWeapons (Ent (lp));
		// }
		lp = bi::find (Ent (lp), fld::classname, qstr::player).ofs ();
	}
	// };
}

// vr_ad_player.qc:311
void AD_EvilFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_EvilFrame);
	float chosen;
	int ternary, ternary_77501;
	bool t0;
	// float chosen = cvar_hget(cvarh_vr_ad_evil) != 0;
	chosen = qbi::cvar_hget (G->cvarh_vr_ad_evil) != 0.0f;
	// if(chosen != vr_ad_evil_on)
	if (chosen != G->vr_ad_evil_on)
	{
		// vr_ad_evil_on = chosen;
		G->vr_ad_evil_on = chosen;
		// cvar_set("scratch4", chosen ? "1" : "0");
		if (chosen != 0.0f)
		{
			ternary = qstr::n1.id ();
		}
		else
		{
			ternary = qstr::n0.id ();
		}
		bi::cvar_set (qstr::scratch4, Str (ternary));
		// AD_EvilHealth();
		qc::AD_EvilHealth ();
		// dprint(sprintf("VR: Arcane Dimensions' Evil skill %s (skill %g)\n", chosen ? "on" : "off", skill));
		if (chosen != 0.0f)
		{
			ternary_77501 = qstr::on.id ();
		}
		else
		{
			ternary_77501 = qstr::off.id ();
		}
		bi::dprint (bi::sprintf (qstr::vr_arcane_dimensions_evil_skill_s, ternary_77501, G->skill));
	}
	// if(AD_Evil())
	t0 = qc::AD_Evil () != 0.0f;
	if (t0)
	{
		// ad_skill = ad_SKILL_EVIL;
		G->ad_skill = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// };
}

// vr_ad_player.qc:329
void VR_AD_SetSkill (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_SetSkill);
	int ternary, ternary_77501;
	// s = rint(s);
	s = qbi::rint (s);
	// cvar_set("skill", ftos(max(0, min(s, 3))));
	F (OFS_RETURN) = qbi::min_ (s, 3.0f);
	bi::cvar_set (qstr::skill, Str (QI (bi::ftos (qbi::max_ (0.0f, F (OFS_RETURN))).bits ())));
	// cvar_set("vr_ad_evil", s >= ad_SKILL_EVIL ? "1" : "0");
	if (s >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		ternary = qstr::n1.id ();
	}
	else
	{
		ternary = qstr::n0.id ();
	}
	bi::cvar_set (qstr::vr_ad_evil, Str (ternary));
	// cvar_set("scratch4", s >= ad_SKILL_EVIL ? "1" : "0");
	if (s >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		ternary_77501 = qstr::n1.id ();
	}
	else
	{
		ternary_77501 = qstr::n0.id ();
	}
	bi::cvar_set (qstr::scratch4, Str (ternary_77501));
	// };
}

// vr_ad_player.qc:340
float VR_AD_LadderManual (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_LadderManual);
	float t0, t3;
	// if(VR_FlatPlay(p))
	t0 = qc::VR_FlatPlay (p) != 0.0f;
	if (QI (t0))
	{
		// return cvar_hget(cvarh_vr_climb_ladders) && cvar_hget(cvarh_vr_flat_ladder); (climbing always on: tutpanels)
		t0 = qbi::cvar_hget (G->cvarh_vr_climb_ladders);
		if (QI (t0))
		{
			F (OFS_RETURN) = bi::clientpref (p, G->cvarh_vr_flat_ladder);
		}
		return t0 && F (OFS_RETURN);
	}
	// return VRHandsTracked(p) && cvar_hget(cvarh_vr_climb_ladders);
	t3 = !(!(float)((int)E (p)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_));
	if (QI (t3))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_climb_ladders);
	}
	return t3 && F (OFS_RETURN);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void AD_DebuffsTick ()
{
	float* const qg = qcvm->globals;
	qc::AD_DebuffsTick ();
	QCPP_DONEG ();
}
void VR_AD_Tint ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_Tint (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_AD_BurnDebuff ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_BurnDebuff (game::self (), Ent (I (OFS_PARM0)));
}
void AD_BurnHurt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_BurnHurt (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void AD_AmmoOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_AmmoOf (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void AD_Resists ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_Resists (Ent (I (OFS_PARM0)));
}
void AD_ResistTellsPrecache ()
{
	float* const qg = qcvm->globals;
	qc::AD_ResistTellsPrecache ();
	QCPP_DONEG ();
}
void AD_Resist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_Resist (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4));
}
void VR_AD_LadderSpawned ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_LadderSpawned (game::self ());
	QCPP_DONEG ();
}
void VR_AD_ViewOfs ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AD_ViewOfs (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void AD_Evil ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_Evil ();
}
void AD_EvilStart ()
{
	float* const qg = qcvm->globals;
	qc::AD_EvilStart ();
	QCPP_DONEG ();
}
void AD_EvilHealth ()
{
	float* const qg = qcvm->globals;
	qc::AD_EvilHealth ();
	QCPP_DONEG ();
}
void AD_LoadedGame ()
{
	float* const qg = qcvm->globals;
	qc::AD_LoadedGame ();
	QCPP_DONEG ();
}
void AD_EvilFrame ()
{
	float* const qg = qcvm->globals;
	qc::AD_EvilFrame ();
	QCPP_DONEG ();
}
void VR_AD_SetSkill ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_SetSkill (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AD_LadderManual ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_LadderManual (Ent (I (OFS_PARM0)));
}
} // namespace qct
