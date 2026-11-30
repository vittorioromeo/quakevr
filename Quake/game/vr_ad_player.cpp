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
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int cvar_set = 49;
constexpr int find = 17;
constexpr int ftos = 23;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_ad_player.qc:22
void AD_DebuffsTick ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_DebuffsTick, 1);
	// ad_ClientDeBuff();
	QCPP_CALL(620689, 0, qct::ad_ClientDeBuff);
	// };
}

// vr_ad_player.qc:39
float VR_AD_Tint (int targ, glm::vec3 colour, float density, float fade)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Tint, 3);
	float r, g_, b, ternary, t0, t1;
	// if(!(targ.flags & FL_CLIENT))
	if (!QI((float)((int)E(targ)->flags & (int)G->FL_CLIENT_)))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// float r = rint(min(255, max(0, colour_x))), g = rint(min(255, max(0, colour_y))), b = rint(min(255, max(0, colour_z)));
	r = qbi::rint(qbi::min_(255.0f, qbi::max_(0.0f, colour.x)));
	g_ = qbi::rint(qbi::min_(255.0f, qbi::max_(0.0f, colour.y)));
	b = qbi::rint(qbi::min_(255.0f, qbi::max_(0.0f, colour.z)));
	// targ.vr_ad_tint = r * 65536 + g * 256 + b;
	t0 = ((r * 65536.0f) + (g_ * 256.0f)) + b;
	Ent (targ).set (&qfields::vr_ad_tint, t0);
	// targ.vr_ad_tintden = rint(min(255, max(0, density))) + (fade ? 256 : 0);
	F(OFS_RETURN) = qbi::max_(0.0f, density);
	t1 = qbi::rint(qbi::min_(255.0f, F(OFS_RETURN)));
	if (fade != 0.0f)
	{
		ternary = 256.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	t0 = t1 + ternary;
	Ent (targ).set (&qfields::vr_ad_tintden, t0);
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_player.qc:55
float VR_AD_BurnDebuff (int targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_BurnDebuff, 3);
	float t4 = F(86613); // (read before written on a path: the VM's slot)
	float left, ternary, len, a, t3;
	glm::vec3 out, at;
	// if(!(targ.flags & FL_CLIENT))
	if (!QI((float)((int)E(targ)->flags & (int)G->FL_CLIENT_)))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(targ.waterlevel >= 3 || (targ.items & (IT_INVULNERABILITY | IT_SUIT)) || targ.health <= 0)
	t3 = E(targ)->waterlevel >= 3.0f;
	if (!QI(t3))
	{
		t4 = (float)((int)E(targ)->items & (int)3145728.0f);
	}
	if ((t3 || t4) || E(targ)->health <= 0.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// float left = AD_Burning(targ) ? max(0, targ.burn_fire.burn_end - time) : 0;
	t3 = qc::AD_Burning(targ) != 0.0f;
	if (QI(t3))
	{
		t3 = qbi::max_(0.0f, E(E(targ)->burn_fire)->burn_end - G->time);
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
	t4 = 2.0f * qbi::random();
	t3 = left + qbi::rint(t3 + t4);
	len = qbi::min_(G->MOVETYPE_BOUNCE_, t3);
	// float a = random() * 360;
	a = qbi::random() * 360.0f;
	// vector out = '0 0 0';
	out = glm::vec3(0.0f, 0.0f, 0.0f);
	// out_x = cos(a * (3.14159265 / 180));
	out.x = qbi::cos(a * 0.0174532924f);
	// out_y = sin(a * (3.14159265 / 180));
	out.y = qbi::sin(a * 0.0174532924f);
	// vector at = targ.origin + out * 8;
	at = E(targ)->origin + (out * 8.0f);
	// at_z = targ.origin_z + random() * 16 - 8;
	t3 = E(targ)->origin.z;
	t4 = qbi::random() * 16.0f;
	at.z = (t3 + t4) - 8.0f;
	// vr_burn_part = 0;
	G->vr_burn_part = 0.0f;
	// vr_burn_out = out;
	G->vr_burn_out = out;
	// vr_burn_len = len;
	G->vr_burn_len = len;
	// VR_Burn_Ignite(targ, self, at, out * -1, VR_BURN_TOUCH);
	qc::VR_Burn_Ignite(targ, G->self.ofs (), at, out * -1.0f, G->TRUE_);
	// vr_burn_len = 0;
	G->vr_burn_len = 0.0f;
	// vr_burn_part = 0;
	G->vr_burn_part = 0.0f;
	// vr_burn_out = '0 0 0';
	G->vr_burn_out = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(!AD_Burning(targ))
	t3 = qc::AD_Burning(targ);
	if (!QI(t3))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!targ.burn_fire.vr_ad_burn)
	if (!QI(E(E(targ)->burn_fire)->vr_ad_burn))
	{
		// targ.burn_fire.vr_ad_burn = TRUE;
		Ent (E(targ)->burn_fire).set (&qfields::vr_ad_burn, G->TRUE_);
		// targ.burn_fire.vr_ad_burnnext = time;
		Ent (E(targ)->burn_fire).set (&qfields::vr_ad_burnnext, G->time);
	}
	// dprint(sprintf("burning: AD's burning on %s: our fire for %g s (AD's damage)\n", targ.classname, len));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(70414, "burning: AD's burning on %s: our fire for %g s (AD's damage)..."), E(targ)->classname.bits (), len));
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_player.qc:99
float AD_BurnHurt (int xFire, int xVictim)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_BurnHurt, 2);
	float type, t1;
	// if(!xFire.vr_ad_burn)
	if (!QI(E(xFire)->vr_ad_burn))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(time >= xFire.vr_ad_burnnext && xVictim.takedamage && xVictim.health > 0)
	t1 = E(xVictim)->takedamage;
	if (((G->time >= E(xFire)->vr_ad_burnnext) && t1) && E(xVictim)->health > 0.0f)
	{
		// xFire.vr_ad_burnnext = time + 1;
		Ent (xFire).set (&qfields::vr_ad_burnnext, G->time + 1.0f);
		// float type = xVictim.armortype;
		type = E(xVictim)->armortype;
		// xVictim.armortype = 0;
		Ent (xVictim).set (&qfields::armortype, 0.0f);
		// VR_Hit_BeginBloodless(xFire.burn_flames.origin, '0 0 -1'); // (fire: no blood)
		qc::VR_Hit_BeginBloodless(E(E(xFire)->burn_flames)->origin, glm::vec3(0.0f, 0.0f, -1.0f));
		// T_Damage(xVictim, xFire, xFire.owner, ad_DEBUFF_BURN_DMG);
		qc::T_Damage(xVictim, xFire, QI(E(xFire)->owner.bits ()), G->TRUE_);
		// VR_Hit_End();
		qc::VR_Hit_End();
		// if(xVictim.armortype == 0)
		if (E(xVictim)->armortype == 0.0f)
		{
			// xVictim.armortype = type;
			Ent (xVictim).set (&qfields::armortype, type);
		}
		// return TRUE;
	}
	return G->TRUE_;
}

// vr_ad_player.qc:132
float AD_AmmoOf (int inflictor, int, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_AmmoOf, 2);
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
	if (G->discharged || QCPP_SEQ(G->hit_weapon, QSTR(56966, "Mjolnir's lightning")))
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
	c = E(inflictor)->classname.id ();
	// if(c == "spike" || c == "lava_spike" || c == "knightspike" || c == "wizspike")
	t0 = QCPP_SEQ(c, QSTR(55218, "spike")) || QCPP_SEQ(c, QSTR(55219, "lava_spike"));
	t0 = t0 || QCPP_SEQ(c, QSTR(55222, "knightspike"));
	if (t0 || QCPP_SEQ(c, QSTR(55223, "wizspike")))
	{
		// return AD_AMMO_NAILS;
		return G->VR_ATT_DAGGER_;
	}
	// if(c == "missile" || c == "grenade" || c == "MultiGrenade" || c == "MiniGrenade" || c == "MultiRocket" ||
	t0 = QCPP_SEQ(c, QSTR(55215, "missile")) || QCPP_SEQ(c, QSTR(53559, "grenade"));
	t0 = t0 || QCPP_SEQ(c, QSTR(54666, "MultiGrenade"));
	t0 = t0 || QCPP_SEQ(c, QSTR(55217, "MiniGrenade"));
	t0 = t0 || QCPP_SEQ(c, QSTR(55216, "MultiRocket"));
	// c == "proximity_grenade" || c == "ogre_grenade" || c == "ogre_missile")
	t0 = t0 || QCPP_SEQ(c, QSTR(54665, "proximity_grenade"));
	t0 = t0 || QCPP_SEQ(c, QSTR(56879, "ogre_grenade"));
	if (t0 || QCPP_SEQ(c, QSTR(63000, "ogre_missile")))
	{
		// return AD_AMMO_ROCKETS;
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(c == "plasma" || c == "laser" || c == "hiplaser" || c == "rifle_laser" || c == "enforcer_laser")
	t0 = QCPP_SEQ(c, QSTR(53560, "plasma")) || QCPP_SEQ(c, QSTR(55220, "laser"));
	t0 = t0 || QCPP_SEQ(c, QSTR(55221, "hiplaser"));
	t0 = t0 || QCPP_SEQ(c, QSTR(58107, "rifle_laser"));
	if (t0 || QCPP_SEQ(c, QSTR(61957, "enforcer_laser")))
	{
		// return AD_AMMO_CELLS;
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// return 0;
	return 0.0f;
}

// vr_ad_player.qc:173
float AD_Resists (int targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Resists, 2);
	float t1 = F(86613); // (read before written on a path: the VM's slot)
	float t0;
	// if(!VR_AD_FeatureScope(cvar_hget(cvarh_vr_ad_resistance))) return FALSE;
	t0 = qc::VR_AD_FeatureScope(qbi::cvar_hget(G->cvarh_vr_ad_resistance));
	if (!QI(t0))
	{
		return 0.0f;
	}
	// if(!targ.ad_resist_shells && !targ.ad_resist_nails && !targ.ad_resist_rockets && !targ.ad_resist_cells)
	t0 = !E(targ)->ad_resist_shells;
	if (QI(t0))
	{
		t1 = !E(targ)->ad_resist_nails;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !E(targ)->ad_resist_rockets;
	}
	if ((t0 && t1) && !E(targ)->ad_resist_cells)
	{
		// return FALSE;
		return 0.0f;
	}
	// return AD_Rules() || AD_Run(targ);
	t0 = qc::AD_Rules();
	if (!(t0 != 0.0f))
	{
		F(OFS_RETURN) = qc::AD_Run(targ);
	}
	return t0 || F(OFS_RETURN);
}

// vr_ad_player.qc:186
void AD_ResistTellsPrecache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ResistTellsPrecache, 2);
	// precache_model(ad_SBURST_SMOKE);
	I(OFS_PARM0) = G->ad_SBURST_SMOKE;
	QCPP_BUILTIN(620974, 1, 19); // precache_model
	// precache_model(ad_MODEL_PROJ_SMOKE);
	I(OFS_PARM0) = G->ad_MODEL_PROJ_SMOKE;
	QCPP_BUILTIN(620976, 1, 19); // precache_model
	// precache_model(ad_MODEL_PROJ_FLESH);
	I(OFS_PARM0) = G->ad_MODEL_PROJ_FLESH;
	QCPP_BUILTIN(620978, 1, 19); // precache_model
	// precache_model(ad_MODEL_PROJ_FLESHP);
	I(OFS_PARM0) = G->ad_MODEL_PROJ_FLESHP;
	QCPP_BUILTIN(620980, 1, 19); // precache_model
	// precache_sound(ad_SOUND_RESIST_ROCKET);
	I(OFS_PARM0) = G->ad_SOUND_RESIST_ROCKET;
	QCPP_BUILTIN(620982, 1, 18); // precache_sound
	// };
}

// vr_ad_player.qc:198
float AD_Resist (int targ, int inflictor, int attacker, float damage, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Resist, 2);
	float ammo, r, ternary, ternary_77507, ternary_77508, ternary_77509, left, t0;
	int oself;
	glm::vec3 at, ternary_77514, ternary_77517;
	// if(vr_ad_ourdamage || !AD_Resists(targ))
	t0 = G->vr_ad_ourdamage != 0.0f;
	if (!QI(t0))
	{
		t0 = !qc::AD_Resists(targ);
	}
	if (G->vr_ad_ourdamage || t0)
	{
		// return damage;
		return damage;
	}
	// float ammo = AD_AmmoOf(inflictor, attacker, isVRMelee);
	ammo = qc::AD_AmmoOf(inflictor, attacker, isVRMelee);
	// float r = ammo == AD_AMMO_SHELLS ? targ.ad_resist_shells : ammo == AD_AMMO_NAILS ? targ.ad_resist_nails :
	if (ammo == G->TRUE_)
	{
		ternary = E(targ)->ad_resist_shells;
	}
	else
	{
		if (ammo == G->VR_ATT_DAGGER_)
		{
			ternary_77507 = E(targ)->ad_resist_nails;
			// ammo == AD_AMMO_ROCKETS ? targ.ad_resist_rockets : ammo == AD_AMMO_CELLS ? targ.ad_resist_cells : 0;
		}
		else
		{
			if (ammo == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				ternary_77508 = E(targ)->ad_resist_rockets;
			}
			else
			{
				if (ammo == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
				{
					ternary_77509 = E(targ)->ad_resist_cells;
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
		t0 = qc::AD_Rules();
		if (!QI(t0))
		{
			// AD_ResistTellsPrecache();
			qc::AD_ResistTellsPrecache();
		}
		// vector at = hit_pos != '0 0 0' ? hit_pos : inflictor != attacker ? inflictor.origin : (targ.absmin + targ.absmax) * 0.5;
		if (qvne(G->hit_pos, glm::vec3(0.0f, 0.0f, 0.0f)))
		{
			ternary_77514 = G->hit_pos;
		}
		else
		{
			if (inflictor != attacker)
			{
				ternary_77517 = E(inflictor)->origin;
			}
			else
			{
				ternary_77517 = (E(targ)->absmin + E(targ)->absmax) * 0.5f;
			}
			ternary_77514 = ternary_77517;
		}
		at = ternary_77514;
		// entity oself = self;
		oself = G->self.ofs ();
		// self = attacker;
		G->self = Ent (attacker);
		// if(ammo == AD_AMMO_SHELLS) ad_Resist_Shells(targ, at, hit_dir * 300, left);
		if (ammo == G->TRUE_)
		{
			qc::ad_Resist_Shells(targ, at, G->hit_dir * 300.0f, left);
			// else if(ammo == AD_AMMO_NAILS) ad_Resist_Nails(targ, at);
		}
		else if (ammo == G->VR_ATT_DAGGER_)
		{
			qc::ad_Resist_Nails(targ, at);
			// else if(ammo == AD_AMMO_ROCKETS) ad_Resist_Rockets(targ, at);
		}
		else if (ammo == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			qc::ad_Resist_Rockets(targ, at);
			// else ad_Resist_Lightning(targ, at);
		}
		else
		{
			qc::ad_Resist_Lightning(targ, at);
			// self = oself;
		}
		G->self = Ent (oself);
	}
	// if(cvar_hget(cvarh_developer))
	t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
	if (QI(t0))
	{
		// dprint(sprintf("AD resistance: %s takes %g of %g (ammo %g, resists %g)\n", targ.classname, left, damage, ammo, r));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(70415, "AD resistance: %s takes %g of %g (ammo %g, resists %g)\n"), E(targ)->classname.bits (), left, damage, ammo, r));
	}
	// return left;
	return left;
}

// vr_ad_player.qc:241
void VR_AD_LadderSpawned ()
{
	const FnFrame frame (fnum::VR_AD_LadderSpawned, 3);
	const Ent self = game::self ();
	// self.vr_climb_ladder = 1;
	self.set (&qfields::vr_climb_ladder, 1.0f);
	// };
}

// vr_ad_player.qc:258
glm::vec3 VR_AD_ViewOfs (int e)
{
	const FnFrame frame (fnum::VR_AD_ViewOfs, 2);
	// return VR_SightOfs(e);
	return qc::VR_SightOfs(e);
}

// vr_ad_player.qc:273
float AD_Evil ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Evil, 7);
	float t0;
	// return vr_ad_evil_on && vr_ad_data && skill >= 3 && !deathmatch;
	t0 = (G->vr_ad_evil_on && G->vr_ad_data) && (G->skill >= 3.0f);
	return t0 && (!G->deathmatch);
}

// vr_ad_player.qc:279
void AD_EvilStart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_EvilStart, 2);
	int ternary;
	// vr_ad_evil_on = cvar_hget(cvarh_vr_ad_evil) != 0;
	G->vr_ad_evil_on = qbi::cvar_hget(G->cvarh_vr_ad_evil) != 0.0f;
	// cvar_set("scratch4", vr_ad_evil_on ? "1" : "0");
	if (G->vr_ad_evil_on != 0.0f)
	{
		ternary = QSTR(54853, "1");
	}
	else
	{
		ternary = QSTR(53525, "0");
	}
	QBUILTIN(qb::cvar_set, QSTR(51106, "scratch4"), ternary);
	// };
}

// vr_ad_player.qc:286
void AD_EvilHealth ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_EvilHealth, 4);
	int p;
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	for (;;)
	{
		frame.loop (1);
		if (!p) break;
		// p.max_health = VR_MaxHealth(p);
		F(OFS_RETURN) = qc::VR_MaxHealth(p);
		Ent (p).set (&qfields::max_health, F(OFS_RETURN));
		// if(p.health > p.max_health)
		if (E(p)->health > E(p)->max_health)
		{
			// p.health = p.max_health;
			Ent (p).set (&qfields::health, E(p)->max_health);
		}
		// }
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// };
}

// vr_ad_player.qc:300
void AD_LoadedGame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_LoadedGame, 2);
	int ternary, ternary_77500, lp;
	// cvar_set("vr_ad_evil", vr_ad_evil_on ? "1" : "0");
	if (G->vr_ad_evil_on != 0.0f)
	{
		ternary = QSTR(54853, "1");
	}
	else
	{
		ternary = QSTR(53525, "0");
	}
	QBUILTIN(qb::cvar_set, QSTR(51126, "vr_ad_evil"), ternary);
	// cvar_set("scratch4", vr_ad_evil_on ? "1" : "0");
	if (G->vr_ad_evil_on != 0.0f)
	{
		ternary_77500 = QSTR(54853, "1");
	}
	else
	{
		ternary_77500 = QSTR(53525, "0");
	}
	QBUILTIN(qb::cvar_set, QSTR(51106, "scratch4"), ternary_77500);
	// for(entity lp = VR_Player(); lp; lp = VR_NextPlayer(lp))
	lp = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	for (;;)
	{
		frame.loop (1);
		if (!lp) break;
		// AD_UpgradesToWeapons(lp);
		qc::AD_UpgradesToWeapons(lp);
		// }
		lp = QBUILTINI(qb::find, lp, fld::classname, QSTR(53483, "player"));
	}
	// };
}

// vr_ad_player.qc:311
void AD_EvilFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_EvilFrame, 2);
	float chosen;
	int ternary, ternary_77501;
	bool t0;
	// float chosen = cvar_hget(cvarh_vr_ad_evil) != 0;
	chosen = qbi::cvar_hget(G->cvarh_vr_ad_evil) != 0.0f;
	// if(chosen != vr_ad_evil_on)
	if (chosen != G->vr_ad_evil_on)
	{
		// vr_ad_evil_on = chosen;
		G->vr_ad_evil_on = chosen;
		// cvar_set("scratch4", chosen ? "1" : "0");
		if (chosen != 0.0f)
		{
			ternary = QSTR(54853, "1");
		}
		else
		{
			ternary = QSTR(53525, "0");
		}
		QBUILTIN(qb::cvar_set, QSTR(51106, "scratch4"), ternary);
		// AD_EvilHealth();
		qc::AD_EvilHealth();
		// dprint(sprintf("VR: Arcane Dimensions' Evil skill %s (skill %g)\n", chosen ? "on" : "off", skill));
		if (chosen != 0.0f)
		{
			ternary_77501 = QSTR(58909, "on");
		}
		else
		{
			ternary_77501 = QSTR(53501, "off");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(70416, "VR: Arcane Dimensions' Evil skill %s (skill %g)\n"), ternary_77501, G->skill));
	}
	// if(AD_Evil())
	t0 = qc::AD_Evil() != 0.0f;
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
	const FnFrame frame (fnum::VR_AD_SetSkill, 2);
	int ternary, ternary_77501;
	// s = rint(s);
	s = qbi::rint(s);
	// cvar_set("skill", ftos(max(0, min(s, 3))));
	F(OFS_RETURN) = qbi::min_(s, 3.0f);
	QBUILTIN(qb::ftos, qbi::max_(0.0f, F(OFS_RETURN)));
	QBUILTIN(qb::cvar_set, QSTR(51107, "skill"), F(OFS_RETURN));
	// cvar_set("vr_ad_evil", s >= ad_SKILL_EVIL ? "1" : "0");
	if (s >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		ternary = QSTR(54853, "1");
	}
	else
	{
		ternary = QSTR(53525, "0");
	}
	QBUILTIN(qb::cvar_set, QSTR(51126, "vr_ad_evil"), ternary);
	// cvar_set("scratch4", s >= ad_SKILL_EVIL ? "1" : "0");
	if (s >= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		ternary_77501 = QSTR(54853, "1");
	}
	else
	{
		ternary_77501 = QSTR(53525, "0");
	}
	QBUILTIN(qb::cvar_set, QSTR(51106, "scratch4"), ternary_77501);
	// };
}

// vr_ad_player.qc:340
float VR_AD_LadderManual (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_LadderManual, 2);
	float t0, t3;
	// if(VR_FlatPlay(p))
	t0 = qc::VR_FlatPlay(p) != 0.0f;
	if (QI(t0))
	{
		// return cvar_hget(cvarh_vr_climb) && cvar_hget(cvarh_vr_climb_ladders) && cvar_hget(cvarh_vr_flat_ladder);
		t0 = qbi::cvar_hget(G->cvarh_vr_climb);
		if (t0 != 0.0f)
		{
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_climb_ladders);
		}
		t0 = t0 && F(OFS_RETURN);
		if (QI(t0))
		{
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_flat_ladder);
		}
		return t0 && F(OFS_RETURN);
	}
	// return VRHandsTracked(p) && cvar_hget(cvarh_vr_climb) && cvar_hget(cvarh_vr_climb_ladders);
	t3 = !(!(float)((int)E(p)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_));
	if (t3 != 0.0f)
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_climb);
	}
	t3 = t3 && F(OFS_RETURN);
	if (QI(t3))
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_climb_ladders);
	}
	return t3 && F(OFS_RETURN);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void AD_DebuffsTick ()
{
	float *const qg = qcvm->globals;
	qc::AD_DebuffsTick ();
	QCPP_DONEG();
}
void VR_AD_Tint ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AD_Tint (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void VR_AD_BurnDebuff ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AD_BurnDebuff (I(OFS_PARM0));
}
void AD_BurnHurt ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::AD_BurnHurt (I(OFS_PARM0), I(OFS_PARM1));
}
void AD_AmmoOf ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::AD_AmmoOf (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void AD_Resists ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::AD_Resists (I(OFS_PARM0));
}
void AD_ResistTellsPrecache ()
{
	float *const qg = qcvm->globals;
	qc::AD_ResistTellsPrecache ();
	QCPP_DONEG();
}
void AD_Resist ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::AD_Resist (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void VR_AD_LadderSpawned ()
{
	float *const qg = qcvm->globals;
	qc::VR_AD_LadderSpawned ();
	QCPP_DONEG();
}
void VR_AD_ViewOfs ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AD_ViewOfs (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void AD_Evil ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::AD_Evil ();
}
void AD_EvilStart ()
{
	float *const qg = qcvm->globals;
	qc::AD_EvilStart ();
	QCPP_DONEG();
}
void AD_EvilHealth ()
{
	float *const qg = qcvm->globals;
	qc::AD_EvilHealth ();
	QCPP_DONEG();
}
void AD_LoadedGame ()
{
	float *const qg = qcvm->globals;
	qc::AD_LoadedGame ();
	QCPP_DONEG();
}
void AD_EvilFrame ()
{
	float *const qg = qcvm->globals;
	qc::AD_EvilFrame ();
	QCPP_DONEG();
}
void VR_AD_SetSkill ()
{
	float *const qg = qcvm->globals;
	qc::VR_AD_SetSkill (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AD_LadderManual ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AD_LadderManual (I(OFS_PARM0));
}
} // namespace qct
