// vr_ad_items.cpp -- the game code of QuakeC's vr_ad_items.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_ad.h"
#include "decls/ad_client.h"
#include "decls/ad_func.h"
#include "decls/ad_items.h"
#include "decls/ad_triggers.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_ad_items.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int velocity_z = 18;
constexpr int ad_lavashield_finished = 3629;
constexpr int ad_lavashield_time = 3630;
constexpr int ad_airtank_sound = 3635;
constexpr int ad_airtank_level = 3637;
constexpr int ad_airtank_finished = 3633;
constexpr int ad_airtank_time = 3634;
constexpr int ad_blastbelt_finished = 3641;
constexpr int ad_blastbelt_time = 3642;
constexpr int ad_jumpboots_finished = 3645;
constexpr int ad_jumpboots_time = 3646;
constexpr int ad_sharpshoot_finished = 3654;
constexpr int ad_sharpshoot_time = 3655;
constexpr int ad_nailpiercer_finished = 3657;
constexpr int ad_nailpiercer_time = 3658;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int AD_WorldDefaults = 19490;
constexpr int VR_AD_WorldOnDemand = 19491;
constexpr int item_healthvial = 19492;
constexpr int item_healthgem = 19493;
constexpr int VR_AD_ArtifactItems = 19494;
constexpr int AD_SharpSpread = 19495;
constexpr int AD_NailPierce = 19496;
constexpr int AD_ArtifactDamage = 19497;
constexpr int AD_LavaShieldOn = 19498;
constexpr int AD_LavaShield = 19499;
constexpr int AD_JumpBoots = 19500;
constexpr int AD_ArtifactFade = 19501;
constexpr int AD_HudSeconds = 19502;
constexpr int AD_Burning = 19503;
constexpr int AD_HudSoonest = 19504;
constexpr int AD_HudUpdate = 19505;
constexpr int AD_ArtifactsTick = 19506;
constexpr int VR_AD_ButtonEnabled = 19507;
constexpr int VR_AD_ButtonFire = 19508;
constexpr int VR_AD_ButtonTouch = 19509;
constexpr int VR_AD_ButtonSpawned = 19510;
constexpr int VR_AD_BackpackSetup = 19511;
constexpr int VR_AD_BackpackRestore = 19512;
constexpr int AD_SpawnLive_Finish = 19513;
constexpr int health_touch = 809;
constexpr int AfterPlacementHealthBox = 853;
constexpr int backpack_think = 876;
constexpr int SUB_Remove = 881;
constexpr int button_handtouch = 2254;
constexpr int button_wpntouch = 2255;
constexpr int button_touch_any = 2265;
constexpr int forcegrabbable_touch = 3016;
constexpr int ad_item_touch = 10506;
constexpr int ad_BackpackTouch = 10578;
constexpr int ad_item_backpack_setup = 10580;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm aegis_is_falling_apart_nl {67780}; // "Aegis is falling apart!\n"
constexpr game::StrImm air_supply_in_tanks_is_expiring {67781}; // "Air supply in Tanks is expiring\n"
constexpr game::StrImm arcane_dimensions {70411}; // "Arcane Dimensions"
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm blast_belt_is_failing_nl {67782}; // "Blast belt is failing\n"
constexpr game::StrImm items_r_item1_wav {53884}; // "items/r_item1.wav"
constexpr game::StrImm jump_boots_are_wearing_off_nl {67783}; // "Jump Boots are wearing off\n"
constexpr game::StrImm nail_piercer_is_wearing_off_nl {67785}; // "Nail Piercer is wearing off\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_backpack_mdl {54033}; // "progs/backpack.mdl"
constexpr game::StrImm sharpshooter_has_almost_gone_nl {67784}; // "Sharpshooter has almost gone\n"
constexpr game::StrImm sound_items_health0_wav {70412}; // "sound/items/health0.wav"
constexpr game::StrImm vr_arcane_dimensions_entities_in_this {70410}; // "VR: Arcane Dimensions' entities in this map: AD's reduced..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_ad_items.qc:31
void AD_WorldDefaults ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WorldDefaults);
	G->ad_skill = G->skill;
	F (OFS_PARM0) = G->cvarh_developer;
	QCPP_BUILTIN (619591, 1, 241); // cvar_hget
	G->ad_developer = F (OFS_RETURN);
	G->ad_engine = qk::ad_ENG_FITZ;
	// (the jump speed the boots start from; the fall rules stay Quake VR's here)
	qc::ad_player_fallspeed_reset ();
	G->ad_map_bleedingdmg = qk::ad_DAMAGE_BLEEDING;
	G->ad_map_hazarddmg_x = qk::ad_WATER_DAMAGE;
	G->ad_map_hazarddmg_y = qk::ad_SLIME_DAMAGE;
	G->ad_map_hazarddmg_z = qk::ad_LAVA_DAMAGE;
	F (OFS_PARM0) = G->cvarh_sv_gravity;
	QCPP_BUILTIN (619600, 1, 241); // cvar_hget
	G->ad_map_gravity = F (OFS_RETURN);
	// (AD's sprite particles off: its emitters, bursts and respawn rings)
	G->ad_configflag = 0.0f;
}

// vr_ad_items.qc:47
void VR_AD_WorldOnDemand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_WorldOnDemand);
	qc::AD_WorldDefaults ();
	bi::precache_sound (Str (G->ad_SOUND_HEARTBEAT));
	bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS3A));
	bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS3B));
	bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS3C));
	bi::dprint (qstr::vr_arcane_dimensions_entities_in_this);
}

/*QUAKED item_healthvial (0.3 0.3 1) (-8 -8 0) (8 8 32)
2-5 health (Arcane Dimensions; needs its data).
*/
// vr_ad_items.qc:68
void item_healthvial (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_healthvial);
	if (!qc::AD_Rules () && qbi::cvar_hget (G->cvarh_vr_ad_everywhere) == 0.0f)
	{
		bi::remove (self);
		return;
	}
	if (!QI (qc::VR_Pack_RequireSpawn (self, qc::VR_Has (Str (G->ad_MODEL_HEAL5)), qstr::arcane_dimensions)))
	{
		return;
	}
	// (AD's own sound)
	self.set (&qfields::noise,
	          game::Str (qc::VR_Has (qstr::sound_items_health0_wav) != 0.0f ? G->ad_SOUND_HEAL05
	                                                                        : qstr::items_r_item1_wav.id ()));
	bi::precache_model (Str (G->ad_MODEL_HEAL5));
	bi::precache_sound (self->noise);
	bi::setmodel (self, Str (G->ad_MODEL_HEAL5));
	if (self->healamount < 1.0f)
	{
		self.set (&qfields::healamount, qbi::rint (2.0f + (qbi::random () * 3.0f)));
	}
	// (not a megahealth: up to the maximum)
	self.set (&qfields::healtype, 0.0f);
	self.set (&qfields::handtouch, game::Fn (fnum::health_touch));
	self.set (&qfields::vr_pickup_scale, qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_ad_healthvial_scale)));
	QSETV (OFS_RETURN, qc::VR_ScaleUtil_GetUniformScaleVector (self->vr_pickup_scale));
	qc::VR_ScaleUtil_SetScale (self, QV (OFS_RETURN));
	bi::setsize (self, glm::vec3 (-8.0f, -8.0f, 0.0f), glm::vec3 (8.0f, 8.0f, 32.0f));
	qc::StartItem (self);
	self.set (&qfields::think2, game::Fn (fnum::AfterPlacementHealthBox));
	self.set (&qfields::nextthink2, G->time + 0.75f);
}

/*QUAKED item_healthgem (0.3 0.3 1) (-8 -8 0) (8 8 32)
The health vial's old name (Arcane Dimensions).
*/
// vr_ad_items.qc:94
void item_healthgem (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_healthgem);
	qc::item_healthvial (self);
}

// vr_ad_items.qc:102
float VR_AD_ArtifactItems (Ent xItem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_ArtifactItems);
	if (E (xItem)->ad_classtype == qk::ad_CT_ARTSHARP || E (xItem)->ad_classtype == qk::ad_CT_ARTPIERCE)
	{
		return E (xItem)->items - (float)((int)E (xItem)->items & (int)qk::IT_QUAD);
	}
	return E (xItem)->items;
}

// vr_ad_items.qc:113
glm::vec3 AD_SharpSpread (Ent self, glm::vec3 spread)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_SharpSpread);
	if (!QI ((float)((int)self->ad_moditems & (int)qk::ad_IT_ARTSHARP)))
	{
		return spread;
	}
	if (spread.x >= 0.100000001f)
	{
		spread.x = spread.x * 0.285714269f;
		spread.y = spread.y * 0.5f;
		return spread;
	}
	return spread * 0.25f;
}

// vr_ad_items.qc:133
void AD_NailPierce (Ent xBody)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_NailPierce);
	int p = E (G->self)->owner.ofs ();
	// if(!(p.flags & FL_CLIENT) || !(p.ad_moditems & ad_IT_ARTPIERCE) || !(xBody.flags & (FL_MONSTER | FL_CLIENT)) ||
	float t0 = (!(float)((int)E (p)->flags & (int)qk::FL_CLIENT) ||
	            !(float)((int)E (p)->ad_moditems & (int)qk::ad_IT_ARTPIERCE)) ||
	           !(float)((int)E (xBody)->flags & (int)40.0f);
	float t1 = xBody.ofs () == p;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (xBody)->solid == qk::SOLID_BSP;
	}
	if (t0 || t1)
	{
		return;
	}
	t0 = E (xBody)->ad_resist_nails > 0.0f;
	if (QI (t0))
	{
		t1 = qc::AD_Rules ();
		if (!(t1 != 0.0f))
		{
			F (OFS_RETURN) = qc::AD_Run (xBody);
		}
		t1 = t1 || F (OFS_RETURN);
	}
	if (t0 && t1)
	{
		// (a body that resists nails stops them, as AD's)
		return;
	}
	glm::vec3 dir = qbi::normalize (E (G->self)->velocity);
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return;
	}
	glm::vec3 at = E (G->self)->origin;
	float steps = 0.0f;
	while (frame.turn () && (steps < 8.0f))
	{
		bi::traceline (at, at + (dir * 512.0f), 0.0f, G->self);
		if (G->trace_ent != xBody)
		{
			break;
		}
		at = at + (dir * 16.0f);
		steps = steps + 1.0f;
	}
	if ((steps >= 8.0f) || (bi::pointcontents (at) != qk::CONTENT_EMPTY))
	{
		return;
	}
	int nail = G->self.ofs ();
	G->self = Ent (p);
	int n = qc::launch_spike (at, dir).ofs ();
	G->self = Ent (nail);
	Ent (n).set (&qfields::classname, E (nail)->classname);
	Ent (n).set (&qfields::touch, E (nail)->touch);
	bi::setmodel (Ent (n), E (nail)->model);
	bi::setsize (Ent (n), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	Ent (n).set (&qfields::skin, E (nail)->skin);
	Ent (n).set (&qfields::effects, E (nail)->effects);
	Ent (n).set (&qfields::velocity, E (nail)->velocity);
	Ent (n).set (&qfields::angles, E (nail)->angles);
	Ent (n).set (&qfields::nextthink, E (nail)->nextthink);
	Ent (n).set (&qfields::vr_ad_pierced, E (nail)->vr_ad_pierced + 1.0f);
	if (qbi::random () < 0.200000003f)
	{
		qc::SpawnMeatSpray (game::self (), E (nail)->origin, dir * 100.0f);
	}
}

// vr_ad_items.qc:189
float AD_ArtifactDamage (Ent targ, Ent inflictor, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ArtifactDamage);
	if (!(float)((int)E (targ)->flags & (int)qk::FL_CLIENT) ||
	    !(float)((int)E (targ)->ad_moditems & (int)qk::ad_IT_ARTBLASTBELT))
	{
		return damage;
	}
	if (G->hit_kind == qk::QVR_HITKIND_SPLASH)
	{
		if (inflictor != G->world && E (targ)->movetype == qk::MOVETYPE_WALK)
		{
			glm::vec3 dir = qbi::normalize (E (targ)->origin - ((E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f));
			targ.set (&qfields::velocity, E (targ)->velocity + ((dir * damage) * 8.0f));
		}
		qc::ad_PlayBlastBeltSound (targ);
		return -1.0f;
	}
	if (E (targ)->super_damage_finished > G->time)
	{
		return qbi::ceil (damage * 0.5f);
	}
	return damage;
}

// vr_ad_items.qc:213
float AD_LavaShieldOn (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_LavaShieldOn);
	return (float)((int)E (p)->ad_moditems & (int)qk::ad_IT_ARTLAVASHIELD) != 0.0f;
}

// vr_ad_items.qc:219
float AD_LavaShield (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_LavaShield);
	if (!QI (qc::AD_LavaShieldOn (p)))
	{
		return 0.0f;
	}
	qc::ad_PlayLavaShieldSound (p);
	return 1.0f;
}

// vr_ad_items.qc:233
float AD_JumpBoots (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_JumpBoots);
	if (!QI ((float)((int)self->ad_moditems & (int)qk::ad_IT_ARTJUMPBOOTS)))
	{
		return 0.0f;
	}
	if (!QI ((float)((int)self->flags & (int)qk::FL_JUMPRELEASED)))
	{
		// (a press a jump)
		return 1.0f;
	}
	if ((float)((int)self->flags & (int)qk::FL_ONGROUND) != 0.0f)
	{
		self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_JUMPRELEASED));
		self.set (&qfields::flags, self->flags - qk::FL_ONGROUND);
		self.set (&qfields::button2, 0.0f);
		self.set (&qfields::ad_jumpboots_sound, 0.0f);
		self.set (&qfields::ad_jumpboots_onground, 0.0f);
		self.set (&qfields::ad_jumpboots_airlvl, self->ad_jumpboots_airmax);
		qc::sound (self, qk::CHAN_BODY, Str (G->ad_SOUND_ARTJUMPBOOTS3A), 1.0f, qk::ATTN_NORM);
		QSETF (self, fld::velocity_z, 619926, self->velocity.z + (G->ad_map_jumpheight > 0.0f ? G->ad_map_jumpheight : 270.0f));
	}
	else
	{
		if (self->ad_jumpboots_airmax == -1.0f || self->ad_jumpboots_airlvl >= 1.0f || self->ad_jumpboots_onground)
		{
			self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_JUMPRELEASED));
			self.set (&qfields::button2, 0.0f);
			self.set (&qfields::ad_jumpboots_sound, G->time + 0.400000006f);
			if (self->ad_jumpboots_onground != 0.0f)
			{
				self.set (&qfields::ad_jumpboots_airlvl, self->ad_jumpboots_airmax);
			}
			self.set (&qfields::ad_jumpboots_onground, 0.0f);
			self.set (&qfields::ad_jumpboots_airlvl, self->ad_jumpboots_airlvl - 1.0f);
			qc::sound (self, qk::CHAN_BODY, Str (G->ad_SOUND_ARTJUMPBOOTS3B), 1.0f, qk::ATTN_NORM);
			QSETF (self,
			       fld::velocity_z,
			       619973,
			       self->ad_jumpboots_height > 0.0f ? self->ad_jumpboots_height : qk::ad_ART_JUMPHEIGHT);
		}
		else
		{
			if (self->ad_jumpboots_sound < G->time)
			{
				self.set (&qfields::ad_jumpboots_sound, G->time + 0.200000003f);
				qc::sound (self, qk::CHAN_BODY, Str (G->ad_SOUND_ARTJUMPBOOTS3C), 1.0f, qk::ATTN_NORM);
			}
			return 1.0f;
		}
	}
	if (self->ad_jumpboots_forward > 0.0f)
	{
		glm::vec3 flat = self->velocity;
		flat.z = 0.0f;
		float speed = qbi::vlen (flat);
		if (speed < self->ad_jumpboots_forward)
		{
			bi::makevectors (self->v_angle);
			self.set (&qfields::velocity,
			          self->velocity + (qbi::normalize (G->v_forward) * (self->ad_jumpboots_forward - speed)));
		}
	}
	return 1.0f;
}

// vr_ad_items.qc:296
float AD_ArtifactFade (Ent p, int xFinished, int xTime, Str xFade, Str xMessage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ArtifactFade);
	if (QCPP_LOADF (p, xFinished) <= 0.0f)
	{
		return 0.0f;
	}
	if (QCPP_LOADF (p, xFinished) < (G->time + qk::ad_PWR_FADING))
	{
		if (QCPP_LOADF (p, xTime) == 1.0f)
		{
			qc::sprint (p, xMessage);
			qc::stuffcmd (p, qstr::bf_nl);
			qc::sound (p, qk::CHAN_AUTO, xFade, 1.0f, qk::ATTN_NORM);
			QSETF (p, xTime, 620036, G->time + 1.0f);
		}
		if (QCPP_LOADF (p, xTime) < G->time)
		{
			QSETF (p, xTime, 620042, G->time + 1.0f);
			qc::stuffcmd (p, qstr::bf_nl);
		}
	}
	return QCPP_LOADF (p, xFinished) < G->time;
}

// vr_ad_items.qc:332
float AD_HudSeconds (float xFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_HudSeconds);
	if (xFinished == -1.0f)
	{
		return 255.0f;
	}
	if (xFinished > G->time)
	{
		return qbi::min_ (254.0f, qbi::ceil (xFinished - G->time));
	}
	return 0.0f;
}

// vr_ad_items.qc:342
float AD_Burning (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Burning);
	return (E (p)->burn_fire != G->world) && (E (E (p)->burn_fire)->enemy == p) &&
	       (E (E (p)->burn_fire)->burn_end > G->time);
}

// vr_ad_items.qc:350
void AD_HudSoonest (float xFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_HudSoonest);
	if (xFinished > G->time && ((G->vr_ad_soonest == 0.0f) || (xFinished < G->vr_ad_soonest)))
	{
		G->vr_ad_soonest = xFinished;
	}
}

// vr_ad_items.qc:359
void AD_HudUpdate (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_HudUpdate);
	float m = E (p)->ad_moditems;
	float bits = 0.0f;
	if ((float)((int)m & (int)qk::ad_IT_ARTLAVASHIELD) != 0.0f)
	{
		bits = (float)((int)bits | (int)1.0f);
	}
	if ((float)((int)m & (int)qk::ad_IT_ARTAIRTANK) != 0.0f)
	{
		bits = (float)((int)bits | (int)2.0f);
	}
	if ((float)((int)m & (int)qk::ad_IT_ARTBLASTBELT) != 0.0f)
	{
		bits = (float)((int)bits | (int)4.0f);
	}
	if ((float)((int)m & (int)qk::ad_IT_ARTJUMPBOOTS) != 0.0f)
	{
		bits = (float)((int)bits | (int)8.0f);
	}
	if ((float)((int)m & (int)qk::ad_IT_ARTSHARP) != 0.0f)
	{
		bits = (float)((int)bits | (int)16.0f);
	}
	if ((float)((int)m & (int)qk::ad_IT_ARTPIERCE) != 0.0f)
	{
		bits = (float)((int)bits | (int)32.0f);
	}
	if (qc::AD_Burning (p) != 0.0f)
	{
		bits = (float)((int)bits | (int)64.0f);
	}
	if (E (p)->ad_poisoned != 0.0f)
	{
		bits = (float)((int)bits | (int)128.0f);
	}
	if (E (p)->ad_bleeding != 0.0f)
	{
		bits = (float)((int)bits | (int)256.0f);
	}
	float keys = 0.0f;
	if ((float)((int)m & (int)qk::ad_IT_CKEY1) != 0.0f)
	{
		bits = (float)((int)bits | (int)512.0f);
		keys = keys + (float)((int)E (p)->ad_ckeyskin1 & (int)15.0f);
	}
	if ((float)((int)m & (int)qk::ad_IT_CKEY2) != 0.0f)
	{
		bits = (float)((int)bits | (int)1024.0f);
		keys = keys + ((float)((int)E (p)->ad_ckeyskin2 & (int)15.0f) * 16.0f);
	}
	if ((float)((int)m & (int)qk::ad_IT_CKEY3) != 0.0f)
	{
		bits = (float)((int)bits | (int)2048.0f);
		keys = keys + ((float)((int)E (p)->ad_ckeyskin3 & (int)15.0f) * 256.0f);
	}
	if ((float)((int)m & (int)qk::ad_IT_CKEY4) != 0.0f)
	{
		bits = (float)((int)bits | (int)4096.0f);
		keys = keys + ((float)((int)E (p)->ad_ckeyskin4 & (int)15.0f) * 4096.0f);
	}
	p.set (&qfields::vr_ad_hud, bits);
	p.set (&qfields::vr_ad_hudkeys, keys);
	p.set (&qfields::vr_ad_hudtime, G->vr_ad_soonest > G->time ? qbi::ceil (G->vr_ad_soonest - G->time) : 0.0f);
	float ternary_77504 = (float)((int)bits & (int)1.0f) != 0.0f ? qc::AD_HudSeconds (E (p)->ad_lavashield_finished) : 0.0f;
	float t0 = ternary_77504 +
	           (((float)((int)bits & (int)2.0f) != 0.0f ? qc::AD_HudSeconds (E (p)->ad_airtank_finished) : 0.0f) * 256.0f);
	p.set (&qfields::vr_ad_hudart1,
	       t0 + (((float)((int)bits & (int)4.0f) != 0.0f ? qc::AD_HudSeconds (E (p)->ad_blastbelt_finished) : 0.0f) *
	             65536.0f));
	float ternary_77507 = (float)((int)bits & (int)8.0f) != 0.0f ? qc::AD_HudSeconds (E (p)->ad_jumpboots_finished) : 0.0f;
	t0 = ternary_77507 +
	     (((float)((int)bits & (int)16.0f) != 0.0f ? qc::AD_HudSeconds (E (p)->ad_sharpshoot_finished) : 0.0f) * 256.0f);
	p.set (&qfields::vr_ad_hudart2,
	       t0 + (((float)((int)bits & (int)32.0f) != 0.0f ? qc::AD_HudSeconds (E (p)->ad_nailpiercer_finished) : 0.0f) *
	             65536.0f));
	float burn = qc::AD_Burning (p) != 0.0f ? qbi::min_ (255.0f, qbi::ceil (E (E (p)->burn_fire)->burn_end - G->time)) : 0.0f;
	float ternary_77512 = E (p)->ad_poisoned != 0.0f
	                          ? qbi::min_ (255.0f, qbi::max_ (1.0f, qbi::ceil (E (p)->ad_poisoned_qty)))
	                          : 0.0f;
	t0 = (ternary_77512 +
	      ((E (p)->ad_bleeding != 0.0f ? qbi::min_ (255.0f, qbi::max_ (1.0f, qbi::ceil (E (p)->ad_bleeding_qty))) : 0.0f) *
	       256.0f)) +
	     (burn * 65536.0f);
	p.set (&qfields::vr_ad_huddebuff, t0);
	p.set (&qfields::vr_ad_hudup,
	       qc::VR_AD_FeatureScope (qc::AD_UpgradeScope ()) != 0.0f ? qc::AD_PackWeaponUpgrades (p) : 0.0f);
}

// vr_ad_items.qc:396
void AD_ArtifactsTick (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ArtifactsTick);
	G->vr_ad_soonest = 0.0f;
	if ((self->health > 0.0f) && (!G->intermission_running) && (G->ad_cinematic_running <= 0.0f))
	{
		if (qc::AD_ArtifactFade (self,
		                         fld::ad_lavashield_finished,
		                         fld::ad_lavashield_time,
		                         Str (G->ad_SOUND_ARTLSHIELD2),
		                         qstr::aegis_is_falling_apart_nl) != 0.0f)
		{
			qc::ad_ResetPowerLavaShield (self, 0.0f);
		}
		if ((self->ad_airtank_finished > 0.0f) || (self->ad_airtank_finished == -1.0f))
		{
			// (no drowning)
			float t90 = qc::VR_AirSupply ();
			self.set (&qfields::air_finished, G->time + t90);
			if (self->ad_airtank_level != self->waterlevel)
			{
				if ((self->ad_airtank_level > 2.0f) != (self->waterlevel > 2.0f))
				{
					self.set (&qfields::ad_airtank_sound, 0.0f);
				}
				QSETF (self, fld::ad_airtank_level, 620347, self->waterlevel);
			}
			if ((self->ad_airtank_sound < G->time) && !self->ad_airtank_silent && (self->ad_airtank_volume > 0.0f))
			{
				if (self->waterlevel == 3.0f)
				{
					qc::sound (self,
					           qk::CHAN_ITEM,
					           Str (G->ad_SOUND_ARTAIRTANK3),
					           qbi::min_ (1.0f, (0.5f + (qbi::random () * 0.5f)) * self->ad_airtank_volume),
					           qk::ATTN_IDLE);
					QSETF (self, fld::ad_airtank_sound, 620378, G->time + 4.0f);
				}
				else if (!QI (self->ad_airtank_outwater))
				{
					qc::sound (self,
					           qk::CHAN_ITEM,
					           Str (G->ad_SOUND_ARTAIRTANK3B),
					           qbi::min_ (1.0f, (0.300000012f + (qbi::random () * 0.300000012f)) * self->ad_airtank_volume),
					           qk::ATTN_IDLE);
					QSETF (self, fld::ad_airtank_sound, 620400, (G->time + 3.0f) + qbi::random ());
				}
			}
			if (self->ad_airtank_finished > 0.0f && self->ad_airtank_finished < (G->time + qk::ad_PWR_FADING))
			{
				self.set (&qfields::ad_airtank_sound, G->time + 4.0f);
				self.set (&qfields::ad_airtank_silent, 0.0f);
			}
			if (qc::AD_ArtifactFade (self,
			                         fld::ad_airtank_finished,
			                         fld::ad_airtank_time,
			                         Str (G->ad_SOUND_ARTAIRTANK2),
			                         qstr::air_supply_in_tanks_is_expiring) != 0.0f)
			{
				qc::ad_ResetPowerAirTank (self, 0.0f);
			}
		}
		if (qc::AD_ArtifactFade (self,
		                         fld::ad_blastbelt_finished,
		                         fld::ad_blastbelt_time,
		                         Str (G->ad_SOUND_ARTBLASTBELT2),
		                         qstr::blast_belt_is_failing_nl) != 0.0f)
		{
			qc::ad_ResetPowerBlastbelt (self, 0.0f);
		}
		if (qc::AD_ArtifactFade (self,
		                         fld::ad_jumpboots_finished,
		                         fld::ad_jumpboots_time,
		                         Str (G->ad_SOUND_ARTJUMPBOOTS2),
		                         qstr::jump_boots_are_wearing_off_nl) != 0.0f)
		{
			qc::ad_ResetPowerJumpBoots (self, 0.0f);
		}
		if (qc::AD_ArtifactFade (self,
		                         fld::ad_sharpshoot_finished,
		                         fld::ad_sharpshoot_time,
		                         Str (G->ad_SOUND_ARTSHARP2),
		                         qstr::sharpshooter_has_almost_gone_nl) != 0.0f)
		{
			qc::ad_ResetPowerSharp (self, 0.0f);
		}
		if (qc::AD_ArtifactFade (self,
		                         fld::ad_nailpiercer_finished,
		                         fld::ad_nailpiercer_time,
		                         Str (G->ad_SOUND_ARTNAILP2),
		                         qstr::nail_piercer_is_wearing_off_nl) != 0.0f)
		{
			qc::ad_ResetPowerPiercer (self, 0.0f);
		}
		float t0 = (float)((int)self->ad_moditems & (int)qk::ad_IT_ARTJUMPBOOTS);
		float t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)self->flags & (int)qk::FL_ONGROUND);
		}
		if (t0 && t1)
		{
			self.set (&qfields::ad_jumpboots_onground, 1.0f);
		}
	}
	qc::AD_HudSoonest (self->ad_lavashield_finished);
	qc::AD_HudSoonest (self->ad_airtank_finished);
	qc::AD_HudSoonest (self->ad_blastbelt_finished);
	qc::AD_HudSoonest (self->ad_jumpboots_finished);
	qc::AD_HudSoonest (self->ad_sharpshoot_finished);
	qc::AD_HudSoonest (self->ad_nailpiercer_finished);
	qc::AD_HudUpdate (self);
}

// vr_ad_items.qc:456
float VR_AD_ButtonEnabled (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_ButtonEnabled);
	return (E (b)->ad_classtype != qk::ad_CT_FUNCBUTTON) || !(float)((int)E (b)->ad_estate & (int)qk::ad_ESTATE_BLOCK);
}

// vr_ad_items.qc:460
float VR_AD_ButtonFire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_ButtonFire);
	if (self->ad_classtype != qk::ad_CT_FUNCBUTTON)
	{
		return 0.0f;
	}
	qc::ad_func_button_fire (self);
	G->vr_button_how = game::Str (QI (0.0f));
	return 1.0f;
}

// vr_ad_items.qc:467
float VR_AD_ButtonTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_ButtonTouch);
	const Ent self = game::self ();
	if (self->ad_classtype != qk::ad_CT_FUNCBUTTON)
	{
		return 0.0f;
	}
	if ((QCPP_SNE (E (G->other)->classname, qstr::player) || !qc::VR_AD_ButtonEnabled (G->self) ||
	     (self->state == qk::STATE_UP)) ||
	    self->state == qk::STATE_TOP)
	{
		return 1.0f;
	}
	qc::VRButtonPressHaptic (G->other);
	self.set (&qfields::enemy, G->other);
	qc::VR_AD_ButtonFire (self);
	return 1.0f;
}

// vr_ad_items.qc:476
void VR_AD_ButtonSpawned (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_ButtonSpawned);
	self.set (&qfields::handtouch, game::Fn (fnum::button_handtouch));
	self.set (&qfields::vr_wpntouch, game::Fn (fnum::button_wpntouch));
	self.set (&qfields::touch, game::Fn (fnum::button_touch_any));
}

// vr_ad_items.qc:484
void VR_AD_BackpackSetup (Ent bag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_BackpackSetup);
	glm::vec3 scale;
	const SelfScope selfScope (bag);
	glm::vec3 lo = bi::modelbounds (bag, 0.0f);
	glm::vec3 hi = bi::modelbounds (bag, 1.0f);
	int ref = bi::spawn ().ofs ();
	bi::setmodel (Ent (ref), qstr::progs_backpack_mdl);
	glm::vec3 v0 = bi::modelbounds (Ent (ref), 1.0f);
	v0 = v0 - bi::modelbounds (Ent (ref), 0.0f);
	glm::vec3 target = v0 * 0.75f;
	bi::remove (Ent (ref));
	glm::vec3 size = hi - lo;
	scale.x = target.x / qbi::max_ (1.0f, size.x);
	scale.y = target.y / qbi::max_ (1.0f, size.y);
	scale.z = target.z / qbi::max_ (1.0f, size.z);
	qc::VR_ScaleUtil_SetScale (bag, scale);
	bag.set (&qfields::model_scale_origin, glm::vec3 (0.0f, 0.0f, 0.0f));
	bag.set (&qfields::model_offset, (glm::vec3 (0.0f, 0.0f, 0.0f) - (hi + lo)) * 0.5f);
	bi::setsize (bag, (glm::vec3 (0.0f, 0.0f, 0.0f) - target) * 0.5f, target * 0.5f);
	bag.set (&qfields::handtouch, game::Fn (fnum::ad_item_touch));
	qc::MakeGrabbable (bag);
	bag.set (&qfields::flags, (float)((int)E (bag)->flags | (int)qk::FL_FORCEGRABBABLE));
	bag.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	bag.set (&qfields::touch, game::Fn (fnum::forcegrabbable_touch));
	bag.set (&qfields::owner, G->world);
	bag.set (&qfields::vr_pickup_obj, qk::QVR_PICKUPOBJ_HOLSTER);
	qc::SetThrownWeaponDealDamage (bag, 0.0f);
	qc::SetThrownWeaponDisappearOnHit (bag, 0.0f);
	qc::VR_Carry_Setup (bag);
	bag.set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	// physics owns movement; AD's broad floor checks must not teleport a held bag
	bag.set (&qfields::ad_item_flrcheck, 0.0f);
	bag.set (&qfields::think, game::Fn (fnum::backpack_think));
	bag.set (&qfields::nextthink, G->time + 0.0199999996f);
	if (E (bag)->ad_item_expired > 0.0f)
	{
		bag.set (&qfields::think2, game::Fn (fnum::SUB_Remove));
		bag.set (&qfields::nextthink2, E (bag)->ad_item_expired);
	}
}

// vr_ad_items.qc:527
float VR_AD_BackpackRestore ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_BackpackRestore);
	const Ent self = game::self ();
	if (self->ad_touch2 != game::Fn (fnum::ad_BackpackTouch))
	{
		if ((float)((int)self->flags & (int)qk::FL_ITEM) && (self->ad_classgroup != qk::ad_CG_WEAPON) &&
		    self->ad_touch2.bits ())
		{
			self.set (&qfields::handtouch, game::Fn (fnum::ad_item_touch));
			// sysitems2 (sysaudit A Items 2): AD's artifacts (the Tome too), custom keys and item_custom (AD's key group)
			// and AD's armour are hand pickups like ours (VR_PickupObj_Mark: held, holstered, handed over, armour worn at
			// the chest), ad_item_touch (AD's checks, then ad_touch2) their carry_use (VR_Carry_Setup, at the placing).
			// Every restore (a respawn too) marks it again: AD's restore sets its own touch and think first.
			constexpr float cgArmor = 275.0f, cgArtifact = 300.0f, cgKey = 350.0f; // ad_CG_ARMOR, _ARTIFACT, _KEY
			constexpr float pickupArmour = 1.0f, pickupHolster = 3.0f; // QVR_PICKUPOBJ_ARMOUR, _HOLSTER
			const float group = self->ad_classgroup;
			if (group == cgArtifact || group == cgKey)
			{
				qc::VR_PickupObj_Mark (self, pickupHolster);
			}
			else if (group == cgArmor)
			{
				qc::VR_PickupObj_Mark (self, pickupArmour);
			}
		}
		return 0.0f;
	}
	qc::VR_AD_BackpackSetup (G->self);
	return 1.0f;
}

// vr_ad_items.qc:544
void AD_SpawnLive_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_SpawnLive_Finish);
	// (a scripted boss, the judicator's or the ice golem's: named and woken, vr_ad_monsters.qc)
	qc::VR_AD_LiveBossStart ();
	float n = 0.0f;
	// (a removed one: its think is cleared)
	while (frame.turn () && (n < 3.0f))
	{
		if (E (G->self)->think == game::Fn (fnum::ad_item_backpack_setup))
		{
			qc::ad_item_backpack_setup ();
		}
		else
		{
			if (((float)((int)E (G->self)->flags & (int)qk::FL_ITEM)) && E (G->self)->ad_estate_use.bits () &&
			    (E (G->self)->think == E (G->self)->ad_estate_use))
			{
				QCALLD (E (G->self)->think);
			}
			else
			{
				return;
			}
		}
		n = n + 1.0f;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
