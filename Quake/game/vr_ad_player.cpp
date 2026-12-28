// vr_ad_player.cpp -- the game code of QuakeC's vr_ad_player.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
namespace fld
{
constexpr int classname = 28;
} // namespace fld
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
	qc::ad_ClientDeBuff ();
}

// vr_ad_player.qc:39
float VR_AD_Tint (Ent targ, glm::vec3 colour, float density, float fade)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Tint);
	if (!QI ((float)((int)E (targ)->flags & (int)qk::FL_CLIENT)))
	{
		return 1.0f;
	}
	float r = qbi::rint (qbi::min_ (255.0f, qbi::max_ (0.0f, colour.x)));
	float g_ = qbi::rint (qbi::min_ (255.0f, qbi::max_ (0.0f, colour.y)));
	float b = qbi::rint (qbi::min_ (255.0f, qbi::max_ (0.0f, colour.z)));
	targ.set (&qfields::vr_ad_tint, ((r * 65536.0f) + (g_ * 256.0f)) + b);
	targ.set (&qfields::vr_ad_tintden,
	          qbi::rint (qbi::min_ (255.0f, qbi::max_ (0.0f, density))) + (fade != 0.0f ? 256.0f : 0.0f));
	return 1.0f;
}

// vr_ad_player.qc:55
float VR_AD_BurnDebuff (Ent self, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_BurnDebuff);
	if (!QI ((float)((int)E (targ)->flags & (int)qk::FL_CLIENT)))
	{
		return 0.0f;
	}
	// if(targ.waterlevel >= 3 || (targ.items & (IT_INVULNERABILITY | IT_SUIT)) || targ.health <= 0)
	if (((E (targ)->waterlevel >= 3.0f) || (float)((int)E (targ)->items & (int)3145728.0f)) || E (targ)->health <= 0.0f)
	{
		return 1.0f;
	}
	float left = qc::AD_Burning (targ) != 0.0f ? qbi::max_ (0.0f, E (E (targ)->burn_fire)->burn_end - G->time) : 0.0f;
	if (left >= qk::ad_DEBUFF_BURN_MAX)
	{
		return 1.0f;
	}
	float len = qbi::min_ (qk::ad_DEBUFF_BURN_MAX,
	                       left + qbi::rint (((5.0f * G->ad_skill) + 3.0f) + (2.0f * qbi::random ())));
	float a = qbi::random () * 360.0f;
	glm::vec3 out = glm::vec3 (0.0f, 0.0f, 0.0f);
	out.x = qbi::cos (a * 0.0174532924f);
	out.y = qbi::sin (a * 0.0174532924f);
	glm::vec3 at = E (targ)->origin + (out * 8.0f);
	at.z = (E (targ)->origin.z + (qbi::random () * 16.0f)) - 8.0f;
	G->vr_burn_part = 0.0f;
	G->vr_burn_out = out;
	G->vr_burn_len = len;
	qc::VR_Burn_Ignite (targ, self, at, out * -1.0f, qk::VR_BURN_TOUCH);
	G->vr_burn_len = 0.0f;
	G->vr_burn_part = 0.0f;
	G->vr_burn_out = glm::vec3 (0.0f, 0.0f, 0.0f);
	if (!QI (qc::AD_Burning (targ)))
	{
		return 0.0f;
	}
	if (!QI (E (E (targ)->burn_fire)->vr_ad_burn))
	{
		E (targ)->burn_fire.set (&qfields::vr_ad_burn, 1.0f);
		E (targ)->burn_fire.set (&qfields::vr_ad_burnnext, G->time);
	}
	bi::dprint (bi::sprintf (qstr::burning_ad_s_burning_on_s, E (targ)->classname.bits (), len));
	return 1.0f;
}

// vr_ad_player.qc:99
float AD_BurnHurt (Ent xFire, Ent xVictim)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_BurnHurt);
	if (!QI (E (xFire)->vr_ad_burn))
	{
		return 0.0f;
	}
	if (((G->time >= E (xFire)->vr_ad_burnnext) && E (xVictim)->takedamage) && E (xVictim)->health > 0.0f)
	{
		xFire.set (&qfields::vr_ad_burnnext, G->time + 1.0f);
		float type = E (xVictim)->armortype;
		xVictim.set (&qfields::armortype, 0.0f);
		// (fire: no blood)
		qc::VR_Hit_BeginBloodless (E (E (xFire)->burn_flames)->origin, glm::vec3 (0.0f, 0.0f, -1.0f));
		qc::T_Damage (xVictim, xFire, E (xFire)->owner, qk::ad_DEBUFF_BURN_DMG);
		qc::VR_Hit_End ();
		if (E (xVictim)->armortype == 0.0f)
		{
			xVictim.set (&qfields::armortype, type);
		}
	}
	return 1.0f;
}

// vr_ad_player.qc:132
float AD_AmmoOf (Ent inflictor, Ent, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_AmmoOf);
	if (G->vr_ad_ammo != 0.0f)
	{
		return G->vr_ad_ammo;
	}
	if ((isVRMelee || (G->hit_kind == qk::QVR_HITKIND_MELEE)) || (G->hit_kind == qk::QVR_HITKIND_HEADBUTT) ||
	    (G->hit_kind == qk::QVR_HITKIND_BASH) || (G->hit_kind == qk::QVR_HITKIND_SHOVE) ||
	    (G->hit_kind == qk::QVR_HITKIND_BLEED))
	{
		return 0.0f;
	}
	if (G->discharged || QCPP_SEQ (G->hit_weapon, qstr::mjolnir_s_lightning))
	{
		return qk::AD_AMMO_CELLS;
	}
	if (G->hit_kind == qk::QVR_HITKIND_SHOT)
	{
		// (lightning tags itself: VR_LightningHit)
		return qk::AD_AMMO_SHELLS;
	}
	if (G->hit_kind == qk::QVR_HITKIND_SPLASH)
	{
		return qk::AD_AMMO_ROCKETS;
	}
	int c = E (inflictor)->classname.id ();
	if (QCPP_SEQ (c, qstr::spike) || QCPP_SEQ (c, qstr::lava_spike) || QCPP_SEQ (c, qstr::knightspike) ||
	    QCPP_SEQ (c, qstr::wizspike))
	{
		return qk::AD_AMMO_NAILS;
	}
	if (QCPP_SEQ (c, qstr::missile) || QCPP_SEQ (c, qstr::grenade) || QCPP_SEQ (c, qstr::multigrenade) ||
	    QCPP_SEQ (c, qstr::minigrenade) || QCPP_SEQ (c, qstr::multirocket) || QCPP_SEQ (c, qstr::proximity_grenade) ||
	    QCPP_SEQ (c, qstr::ogre_grenade) || QCPP_SEQ (c, qstr::ogre_missile))
	{
		return qk::AD_AMMO_ROCKETS;
	}
	if (QCPP_SEQ (c, qstr::plasma) || QCPP_SEQ (c, qstr::laser) || QCPP_SEQ (c, qstr::hiplaser) ||
	    QCPP_SEQ (c, qstr::rifle_laser) || QCPP_SEQ (c, qstr::enforcer_laser))
	{
		return qk::AD_AMMO_CELLS;
	}
	return 0.0f;
}

// vr_ad_player.qc:173
float AD_Resists (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Resists);
	if (!QI (qc::VR_AD_FeatureScope (qbi::cvar_hget (G->cvarh_vr_ad_resistance))))
	{
		return 0.0f;
	}
	if ((!E (targ)->ad_resist_shells && !E (targ)->ad_resist_nails && !E (targ)->ad_resist_rockets) &&
	    !E (targ)->ad_resist_cells)
	{
		return 0.0f;
	}
	float t0 = qc::AD_Rules ();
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
	bi::precache_model (Str (G->ad_SBURST_SMOKE));
	bi::precache_model (Str (G->ad_MODEL_PROJ_SMOKE));
	bi::precache_model (Str (G->ad_MODEL_PROJ_FLESH));
	bi::precache_model (Str (G->ad_MODEL_PROJ_FLESHP));
	bi::precache_sound (Str (G->ad_SOUND_RESIST_ROCKET));
}

// vr_ad_player.qc:198
float AD_Resist (Ent targ, Ent inflictor, Ent attacker, float damage, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Resist);
	float ternary;
	float t0 = (G->vr_ad_ourdamage != 0.0f) || !qc::AD_Resists (targ);
	if (G->vr_ad_ourdamage || t0)
	{
		return damage;
	}
	float ammo = qc::AD_AmmoOf (inflictor, attacker, isVRMelee);
	// float r = ammo == AD_AMMO_SHELLS ? targ.ad_resist_shells : ammo == AD_AMMO_NAILS ? targ.ad_resist_nails :
	if (ammo == qk::AD_AMMO_SHELLS)
	{
		ternary = E (targ)->ad_resist_shells;
	}
	else
	{
		ternary = ammo == qk::AD_AMMO_NAILS
		              ? E (targ)->ad_resist_nails
		              : (ammo == qk::AD_AMMO_ROCKETS ? E (targ)->ad_resist_rockets
		                                             : (ammo == qk::AD_AMMO_CELLS ? E (targ)->ad_resist_cells : 0.0f));
	}
	float r = ternary;
	if (r == 0.0f)
	{
		return damage;
	}
	float left = damage * (1.0f - r);
	if (r > 0.0f)
	{
		if (!QI (qc::AD_Rules ()))
		{
			qc::AD_ResistTellsPrecache ();
		}
		glm::vec3 at = qvne (G->hit_pos, glm::vec3 (0.0f, 0.0f, 0.0f))
		                   ? G->hit_pos
		                   : (inflictor != attacker ? E (inflictor)->origin : (E (targ)->absmin + E (targ)->absmax) * 0.5f);
		const SelfScope selfScope (attacker);
		if (ammo == qk::AD_AMMO_SHELLS)
		{
			qc::ad_Resist_Shells (targ, at, G->hit_dir * 300.0f, left);
		}
		else if (ammo == qk::AD_AMMO_NAILS)
		{
			qc::ad_Resist_Nails (targ, at);
		}
		else if (ammo == qk::AD_AMMO_ROCKETS)
		{
			qc::ad_Resist_Rockets (targ, at);
		}
		else
		{
			qc::ad_Resist_Lightning (game::self (), targ, at);
		}
	}
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::ad_resistance_s_takes_g_of, E (targ)->classname.bits (), left, damage, ammo, r));
	}
	return left;
}

// vr_ad_player.qc:241
void VR_AD_LadderSpawned (Ent self)
{
	const FnFrame frame (fnum::VR_AD_LadderSpawned);
	self.set (&qfields::vr_climb_ladder, 1.0f);
}

// vr_ad_player.qc:258
glm::vec3 VR_AD_ViewOfs (Ent e)
{
	const FnFrame frame (fnum::VR_AD_ViewOfs);
	return qc::VR_SightOfs (e);
}

// vr_ad_player.qc:273
float AD_Evil ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Evil);
	return (G->vr_ad_evil_on && G->vr_ad_data) && (G->skill >= 3.0f) && (!G->deathmatch);
}

// vr_ad_player.qc:279
void AD_EvilStart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_EvilStart);
	int ternary;
	G->vr_ad_evil_on = qbi::cvar_hget (G->cvarh_vr_ad_evil) != 0.0f;
	if (G->vr_ad_evil_on != 0.0f)
	{
		ternary = qstr::n1.id ();
	}
	else
	{
		ternary = qstr::n0.id ();
	}
	bi::cvar_set (qstr::scratch4, Str (ternary));
}

// vr_ad_player.qc:286
void AD_EvilHealth ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_EvilHealth);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		Ent (p).set (&qfields::max_health, qc::VR_MaxHealth (Ent (p)));
		if (E (p)->health > E (p)->max_health)
		{
			Ent (p).set (&qfields::health, E (p)->max_health);
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}

// vr_ad_player.qc:300
void AD_LoadedGame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_LoadedGame);
	int ternary, ternary_77500;
	if (G->vr_ad_evil_on != 0.0f)
	{
		ternary = qstr::n1.id ();
	}
	else
	{
		ternary = qstr::n0.id ();
	}
	bi::cvar_set (qstr::vr_ad_evil, Str (ternary));
	if (G->vr_ad_evil_on != 0.0f)
	{
		ternary_77500 = qstr::n1.id ();
	}
	else
	{
		ternary_77500 = qstr::n0.id ();
	}
	bi::cvar_set (qstr::scratch4, Str (ternary_77500));
	int lp = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && lp)
	{
		qc::AD_UpgradesToWeapons (Ent (lp));
		lp = bi::find (Ent (lp), fld::classname, qstr::player).ofs ();
	}
}

// vr_ad_player.qc:311
void AD_EvilFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_EvilFrame);
	int ternary, ternary_77501;
	float chosen = qbi::cvar_hget (G->cvarh_vr_ad_evil) != 0.0f;
	if (chosen != G->vr_ad_evil_on)
	{
		G->vr_ad_evil_on = chosen;
		if (chosen != 0.0f)
		{
			ternary = qstr::n1.id ();
		}
		else
		{
			ternary = qstr::n0.id ();
		}
		bi::cvar_set (qstr::scratch4, Str (ternary));
		qc::AD_EvilHealth ();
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
	if (qc::AD_Evil () != 0.0f)
	{
		G->ad_skill = qk::ad_SKILL_EVIL;
	}
}

// vr_ad_player.qc:329
void VR_AD_SetSkill (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_SetSkill);
	s = qbi::rint (s);
	bi::cvar_set (qstr::skill, Str (QI (bi::ftos (qbi::max_ (0.0f, qbi::min_ (s, 3.0f))).bits ())));
	bi::cvar_set (qstr::vr_ad_evil, Str (s >= qk::ad_SKILL_EVIL ? qstr::n1.id () : qstr::n0.id ()));
	bi::cvar_set (qstr::scratch4, Str (s >= qk::ad_SKILL_EVIL ? qstr::n1.id () : qstr::n0.id ()));
}

// vr_ad_player.qc:340
float VR_AD_LadderManual (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_LadderManual);
	if (qc::VR_FlatPlay (p) != 0.0f)
	{
		// return cvar_hget(cvarh_vr_climb_ladders) && cvar_hget(cvarh_vr_flat_ladder); (climbing always on: tutpanels)
		float t0 = qbi::cvar_hget (G->cvarh_vr_climb_ladders);
		if (QI (t0))
		{
			F (OFS_RETURN) = bi::clientpref (p, G->cvarh_vr_flat_ladder);
		}
		return t0 && F (OFS_RETURN);
	}
	// return VRHandsTracked(p) && cvar_hget(cvarh_vr_climb_ladders);
	return !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)) &&
	       qbi::cvar_hget (G->cvarh_vr_climb_ladders);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
