// vr_ad_items.cpp -- the game code of QuakeC's vr_ad_items.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
	// ad_skill = skill;
	G->ad_skill = G->skill;
	// ad_developer = cvar_hget(cvarh_developer);
	F (OFS_PARM0) = G->cvarh_developer;
	QCPP_BUILTIN (619591, 1, 241); // cvar_hget
	G->ad_developer = F (OFS_RETURN);
	// ad_engine = ad_ENG_FITZ;
	G->ad_engine = G->TRUE_;
	// ad_player_fallspeed_reset(); // (the jump speed the boots start from; the fall rules stay Quake VR's here)
	qc::ad_player_fallspeed_reset ();
	// ad_map_bleedingdmg = ad_DAMAGE_BLEEDING;
	G->ad_map_bleedingdmg = G->ad_DAMAGE_BLEEDING;
	// ad_map_hazarddmg_x = ad_WATER_DAMAGE;
	G->ad_map_hazarddmg_x = G->VR_ATT_DAGGER_;
	// ad_map_hazarddmg_y = ad_SLIME_DAMAGE;
	G->ad_map_hazarddmg_y = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	// ad_map_hazarddmg_z = ad_LAVA_DAMAGE;
	G->ad_map_hazarddmg_z = G->MOVETYPE_BOUNCE_;
	// ad_map_gravity = cvar_hget(cvarh_sv_gravity);
	F (OFS_PARM0) = G->cvarh_sv_gravity;
	QCPP_BUILTIN (619600, 1, 241); // cvar_hget
	G->ad_map_gravity = F (OFS_RETURN);
	// ad_configflag = 0; // (AD's sprite particles off: its emitters, bursts and respawn rings)
	G->ad_configflag = 0.0f;
	// };
}

// vr_ad_items.qc:47
void VR_AD_WorldOnDemand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_WorldOnDemand);
	// AD_WorldDefaults();
	qc::AD_WorldDefaults ();
	// precache_sound(ad_SOUND_HEARTBEAT);
	bi::precache_sound (Str (G->ad_SOUND_HEARTBEAT));
	// precache_sound(ad_SOUND_ARTJUMPBOOTS3A);
	bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS3A));
	// precache_sound(ad_SOUND_ARTJUMPBOOTS3B);
	bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS3B));
	// precache_sound(ad_SOUND_ARTJUMPBOOTS3C);
	bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS3C));
	// dprint("VR: Arcane Dimensions' entities in this map: AD's reduced world setup\n");
	bi::dprint (qstr::vr_arcane_dimensions_entities_in_this);
	// };
}

/*QUAKED item_healthvial (0.3 0.3 1) (-8 -8 0) (8 8 32)
2-5 health (Arcane Dimensions; needs its data).
*/
// vr_ad_items.qc:68
void item_healthvial (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_healthvial);
	float t0;
	int ternary;
	// if(!AD_Rules() && cvar_hget(cvarh_vr_ad_everywhere) == 0)
	if (!qc::AD_Rules () && qbi::cvar_hget (G->cvarh_vr_ad_everywhere) == 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if(!VR_Pack_RequireSpawn(VR_Has(ad_MODEL_HEAL5), "Arcane Dimensions")) return;
	t0 = qc::VR_Pack_RequireSpawn (self, qc::VR_Has (Str (G->ad_MODEL_HEAL5)), qstr::arcane_dimensions);
	if (!QI (t0))
	{
		return;
	}
	// self.noise = VR_Has("sound/items/health0.wav") ? ad_SOUND_HEAL05 : "items/r_item1.wav"; // (AD's own sound)
	t0 = qc::VR_Has (qstr::sound_items_health0_wav) != 0.0f;
	if (QI (t0))
	{
		ternary = G->ad_SOUND_HEAL05;
	}
	else
	{
		ternary = qstr::items_r_item1_wav.id ();
	}
	self.set (&qfields::noise, game::Str (ternary));
	// precache_model(ad_MODEL_HEAL5);
	bi::precache_model (Str (G->ad_MODEL_HEAL5));
	// precache_sound(self.noise);
	bi::precache_sound (self->noise);
	// setmodel(self, ad_MODEL_HEAL5);
	bi::setmodel (self, Str (G->ad_MODEL_HEAL5));
	// if(self.healamount < 1) self.healamount = rint(2 + random() * 3);
	if (self->healamount < 1.0f)
	{
		t0 = qbi::random () * 3.0f;
		self.set (&qfields::healamount, qbi::rint (2.0f + t0));
	}
	// self.healtype = 0; // (not a megahealth: up to the maximum)
	self.set (&qfields::healtype, 0.0f);
	// self.handtouch = health_touch;
	self.set (&qfields::handtouch, G->health_touch);
	// self.vr_pickup_scale = max(0.1, cvar_hget(cvarh_vr_ad_healthvial_scale));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_ad_healthvial_scale);
	F (OFS_RETURN) = qbi::max_ (0.100000001f, F (OFS_RETURN));
	self.set (&qfields::vr_pickup_scale, F (OFS_RETURN));
	// VR_ScaleUtil_SetScale(self, VR_ScaleUtil_GetUniformScaleVector(self.vr_pickup_scale));
	QSETV (OFS_RETURN, qc::VR_ScaleUtil_GetUniformScaleVector (self->vr_pickup_scale));
	qc::VR_ScaleUtil_SetScale (self, QV (OFS_RETURN));
	// setsize(self, '-8 -8 0', '8 8 32');
	bi::setsize (self, glm::vec3 (-8.0f, -8.0f, 0.0f), glm::vec3 (8.0f, 8.0f, 32.0f));
	// StartItem();
	qc::StartItem (self);
	// self.think2 = AfterPlacementHealthBox;
	self.set (&qfields::think2, G->AfterPlacementHealthBox);
	// self.nextthink2 = time + 0.75;
	self.set (&qfields::nextthink2, G->time + 0.75f);
	// };
}

/*QUAKED item_healthgem (0.3 0.3 1) (-8 -8 0) (8 8 32)
The health vial's old name (Arcane Dimensions).
*/
// vr_ad_items.qc:94
void item_healthgem (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_healthgem);
	// void() item_healthgem = { item_healthvial(); };
	qc::item_healthvial (self);
}

// vr_ad_items.qc:102
float VR_AD_ArtifactItems (Ent xItem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_ArtifactItems);
	// if(xItem.ad_classtype == ad_CT_ARTSHARP || xItem.ad_classtype == ad_CT_ARTPIERCE)
	if (E (xItem)->ad_classtype == G->ad_CT_ARTSHARP || E (xItem)->ad_classtype == G->ad_CT_ARTPIERCE)
	{
		// return xItem.items - (xItem.items & IT_QUAD);
		return E (xItem)->items - (float)((int)E (xItem)->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	}
	// return xItem.items;
	return E (xItem)->items;
}

// vr_ad_items.qc:113
glm::vec3 AD_SharpSpread (Ent self, glm::vec3 spread)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_SharpSpread);
	// if(!(self.ad_moditems & ad_IT_ARTSHARP))
	if (!QI ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_)))
	{
		// return spread;
		return spread;
	}
	// if(spread_x >= 0.1)
	if (spread.x >= 0.100000001f)
	{
		// spread_x = spread_x * (ad_SPREAD_SSG2_x / ad_SPREAD_SSG_x);
		spread.x = spread.x * 0.285714269f;
		// spread_y = spread_y * (ad_SPREAD_SSG2_y / ad_SPREAD_SSG_y);
		spread.y = spread.y * 0.5f;
		// return spread;
		return spread;
	}
	// return spread * (ad_SPREAD_SG2_x / ad_SPREAD_SG_x);
	return spread * 0.25f;
}

// vr_ad_items.qc:133
void AD_NailPierce (Ent xBody)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_NailPierce);
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float steps, t0;
	int p, nail, n;
	glm::vec3 dir, at;
	// entity p = self.owner;
	p = E (G->self)->owner.ofs ();
	// if(!(p.flags & FL_CLIENT) || !(p.ad_moditems & ad_IT_ARTPIERCE) || !(xBody.flags & (FL_MONSTER | FL_CLIENT)) ||
	t0 = !(float)((int)E (p)->flags & (int)G->FL_CLIENT_);
	if (!QI (t0))
	{
		t1 = !(float)((int)E (p)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_);
	}
	t0 = (t0 || t1) || !(float)((int)E (xBody)->flags & (int)40.0f);
	// xBody == p || xBody.solid == SOLID_BSP)
	t1 = xBody.ofs () == p;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (xBody)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(xBody.ad_resist_nails > 0 && (AD_Rules() || AD_Run(xBody)))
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
		// return; // (a body that resists nails stops them, as AD's)
		return;
	}
	// vector dir = normalize(self.velocity);
	dir = qbi::normalize (E (G->self)->velocity);
	// if(dir == '0 0 0')
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return;
		return;
	}
	// vector at = self.origin;
	at = E (G->self)->origin;
	// float steps = 0;
	steps = 0.0f;
	// while(steps < 8)
	for (;;)
	{
		frame.loop ();
		if (!(steps < 8.0f))
			break;
		// traceline(at, at + dir * 512, FALSE, self);
		bi::traceline (at, at + (dir * 512.0f), G->cVR_OffHand, G->self);
		// if(trace_ent != xBody)
		if (G->trace_ent != xBody)
		{
			// break;
			break;
		}
		// at = at + dir * 16;
		at = at + (dir * 16.0f);
		// steps = steps + 1;
		steps = steps + 1.0f;
	}
	// }
	// if(steps >= 8 || pointcontents(at) != CONTENT_EMPTY)
	t0 = steps >= 8.0f;
	if (!QI (t0))
	{
		t1 = bi::pointcontents (at) != G->MGH_HORDE_SQUAD_CAT_ERROR_;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// entity nail = self;
	nail = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// entity n = launch_spike(at, dir);
	n = qc::launch_spike (at, dir).ofs ();
	// self = nail;
	G->self = Ent (nail);
	// n.classname = nail.classname;
	Ent (n).set (&qfields::classname, E (nail)->classname);
	// n.touch = nail.touch;
	Ent (n).set (&qfields::touch, E (nail)->touch);
	// setmodel(n, nail.model);
	bi::setmodel (Ent (n), E (nail)->model);
	// setsize(n, VEC_ORIGIN, VEC_ORIGIN);
	bi::setsize (Ent (n), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// n.skin = nail.skin;
	Ent (n).set (&qfields::skin, E (nail)->skin);
	// n.effects = nail.effects;
	Ent (n).set (&qfields::effects, E (nail)->effects);
	// n.velocity = nail.velocity;
	Ent (n).set (&qfields::velocity, E (nail)->velocity);
	// n.angles = nail.angles;
	Ent (n).set (&qfields::angles, E (nail)->angles);
	// n.nextthink = nail.nextthink;
	Ent (n).set (&qfields::nextthink, E (nail)->nextthink);
	// n.vr_ad_pierced = nail.vr_ad_pierced + 1;
	Ent (n).set (&qfields::vr_ad_pierced, E (nail)->vr_ad_pierced + 1.0f);
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (QI (t0))
	{
		// SpawnMeatSpray(nail.origin, dir * 100);
		qc::SpawnMeatSpray (game::self (), E (nail)->origin, dir * 100.0f);
	}
	// };
}

// vr_ad_items.qc:189
float AD_ArtifactDamage (Ent targ, Ent inflictor, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ArtifactDamage);
	float t1 = F (86613); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 dir;
	// if(!(targ.flags & FL_CLIENT) || !(targ.ad_moditems & ad_IT_ARTBLASTBELT))
	t0 = !(float)((int)E (targ)->flags & (int)G->FL_CLIENT_);
	if (!QI (t0))
	{
		t1 = !(float)((int)E (targ)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	}
	if (t0 || t1)
	{
		// return damage;
		return damage;
	}
	// if(hit_kind == QVR_HITKIND_SPLASH)
	if (G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// if(inflictor != world && targ.movetype == MOVETYPE_WALK)
		if (inflictor != G->world && E (targ)->movetype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// vector dir = normalize(targ.origin - (inflictor.absmin + inflictor.absmax) * 0.5);
			dir = qbi::normalize (E (targ)->origin - ((E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f));
			// targ.velocity = targ.velocity + dir * damage * 8;
			targ.set (&qfields::velocity, E (targ)->velocity + ((dir * damage) * 8.0f));
		}
		// ad_PlayBlastBeltSound(targ);
		qc::ad_PlayBlastBeltSound (targ);
		// return -1;
		return -1.0f;
	}
	// if(targ.super_damage_finished > time)
	if (E (targ)->super_damage_finished > G->time)
	{
		// return ceil(damage * 0.5);
		return qbi::ceil (damage * 0.5f);
	}
	// return damage;
	return damage;
}

// vr_ad_items.qc:213
float AD_LavaShieldOn (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_LavaShieldOn);
	// return (p.ad_moditems & ad_IT_ARTLAVASHIELD) != 0;
	return (float)((int)E (p)->ad_moditems & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f;
}

// vr_ad_items.qc:219
float AD_LavaShield (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_LavaShield);
	float t0;
	// if(!AD_LavaShieldOn(p))
	t0 = qc::AD_LavaShieldOn (p);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// ad_PlayLavaShieldSound(p);
	qc::ad_PlayLavaShieldSound (p);
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_items.qc:233
float AD_JumpBoots (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_JumpBoots);
	float ternary, ternary_77500, speed, t1;
	glm::vec3 flat, v0;
	// if(!(self.ad_moditems & ad_IT_ARTJUMPBOOTS))
	if (!QI ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_)))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!(self.flags & FL_JUMPRELEASED))
	if (!QI ((float)((int)self->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)))
	{
		// return TRUE; // (a press a jump)
		return G->TRUE_;
	}
	// if(self.flags & FL_ONGROUND)
	if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// self.flags = self.flags - (self.flags & FL_JUMPRELEASED);
		t1 = self->flags - (float)((int)self->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		self.set (&qfields::flags, t1);
		// self.flags = self.flags - FL_ONGROUND;
		self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
		// self.button2 = 0;
		self.set (&qfields::button2, 0.0f);
		// self.ad_jumpboots_sound = FALSE;
		self.set (&qfields::ad_jumpboots_sound, 0.0f);
		// self.ad_jumpboots_onground = FALSE;
		self.set (&qfields::ad_jumpboots_onground, 0.0f);
		// self.ad_jumpboots_airlvl = self.ad_jumpboots_airmax;
		self.set (&qfields::ad_jumpboots_airlvl, self->ad_jumpboots_airmax);
		// sound(self, CHAN_BODY, ad_SOUND_ARTJUMPBOOTS3A, 1, ATTN_NORM);
		qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, Str (G->ad_SOUND_ARTJUMPBOOTS3A), 1.0f, G->TRUE_);
		// self.velocity_z = self.velocity_z + (ad_map_jumpheight > 0 ? ad_map_jumpheight : 270);
		t1 = self->velocity.z;
		if (G->ad_map_jumpheight > 0.0f)
		{
			ternary = G->ad_map_jumpheight;
		}
		else
		{
			ternary = 270.0f;
		}
		QSETF (self, fld::velocity_z, 619926, t1 + ternary);
		// else if(self.ad_jumpboots_airmax == -1 || self.ad_jumpboots_airlvl >= 1 || self.ad_jumpboots_onground)
	}
	else
	{
		t1 = self->ad_jumpboots_airmax == -1.0f || self->ad_jumpboots_airlvl >= 1.0f;
		if (t1 || self->ad_jumpboots_onground)
		{
			// self.flags = self.flags - (self.flags & FL_JUMPRELEASED);
			t1 = self->flags - (float)((int)self->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			self.set (&qfields::flags, t1);
			// self.button2 = 0;
			self.set (&qfields::button2, 0.0f);
			// self.ad_jumpboots_sound = time + 0.4;
			self.set (&qfields::ad_jumpboots_sound, G->time + 0.400000006f);
			// if(self.ad_jumpboots_onground)
			if (self->ad_jumpboots_onground != 0.0f)
			{
				// self.ad_jumpboots_airlvl = self.ad_jumpboots_airmax;
				self.set (&qfields::ad_jumpboots_airlvl, self->ad_jumpboots_airmax);
			}
			// self.ad_jumpboots_onground = FALSE;
			self.set (&qfields::ad_jumpboots_onground, 0.0f);
			// self.ad_jumpboots_airlvl = self.ad_jumpboots_airlvl - 1;
			self.set (&qfields::ad_jumpboots_airlvl, self->ad_jumpboots_airlvl - 1.0f);
			// sound(self, CHAN_BODY, ad_SOUND_ARTJUMPBOOTS3B, 1, ATTN_NORM);
			qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, Str (G->ad_SOUND_ARTJUMPBOOTS3B), 1.0f, G->TRUE_);
			// self.velocity_z = self.ad_jumpboots_height > 0 ? self.ad_jumpboots_height : ad_ART_JUMPHEIGHT;
			if (self->ad_jumpboots_height > 0.0f)
			{
				ternary_77500 = self->ad_jumpboots_height;
			}
			else
			{
				ternary_77500 = G->ad_ART_JUMPHEIGHT;
			}
			QSETF (self, fld::velocity_z, 619973, ternary_77500);
			// else
			// if(self.ad_jumpboots_sound < time)
		}
		else
		{
			if (self->ad_jumpboots_sound < G->time)
			{
				// self.ad_jumpboots_sound = time + 0.2;
				self.set (&qfields::ad_jumpboots_sound, G->time + 0.200000003f);
				// sound(self, CHAN_BODY, ad_SOUND_ARTJUMPBOOTS3C, 1, ATTN_NORM);
				qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, Str (G->ad_SOUND_ARTJUMPBOOTS3C), 1.0f, G->TRUE_);
			}
			// return TRUE;
			return G->TRUE_;
			// if(self.ad_jumpboots_forward > 0)
		}
	}
	if (self->ad_jumpboots_forward > 0.0f)
	{
		// vector flat = self.velocity;
		flat = self->velocity;
		// flat_z = 0;
		flat.z = 0.0f;
		// float speed = vlen(flat);
		speed = qbi::vlen (flat);
		// if(speed < self.ad_jumpboots_forward)
		if (speed < self->ad_jumpboots_forward)
		{
			// makevectors(self.v_angle);
			bi::makevectors (self->v_angle);
			// self.velocity = self.velocity + normalize(v_forward) * (self.ad_jumpboots_forward - speed);
			v0 = self->velocity;
			v0 = v0 + (qbi::normalize (G->v_forward) * (self->ad_jumpboots_forward - speed));
			self.set (&qfields::velocity, v0);
		}
		// return TRUE;
	}
	return G->TRUE_;
}

// vr_ad_items.qc:296
float AD_ArtifactFade (Ent p, int xFinished, int xTime, Str xFade, Str xMessage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ArtifactFade);
	// if(p.xFinished <= 0)
	if (QCPP_LOADF (p, xFinished) <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(p.xFinished < time + ad_PWR_FADING)
	if (QCPP_LOADF (p, xFinished) < (G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
	{
		// if(p.xTime == 1)
		if (QCPP_LOADF (p, xTime) == 1.0f)
		{
			// sprint(p, xMessage);
			qc::sprint (p, xMessage);
			// stuffcmd(p, "bf\n");
			qc::stuffcmd (p, qstr::bf_nl);
			// sound(p, CHAN_AUTO, xFade, 1, ATTN_NORM);
			qc::sound (p, G->cVR_OffHand, xFade, 1.0f, G->TRUE_);
			// p.xTime = time + 1;
			QSETF (p, xTime, 620036, G->time + 1.0f);
		}
		// if(p.xTime < time)
		if (QCPP_LOADF (p, xTime) < G->time)
		{
			// p.xTime = time + 1;
			QSETF (p, xTime, 620042, G->time + 1.0f);
			// stuffcmd(p, "bf\n");
			qc::stuffcmd (p, qstr::bf_nl);
		}
		// return p.xFinished < time;
	}
	return QCPP_LOADF (p, xFinished) < G->time;
}

// vr_ad_items.qc:332
float AD_HudSeconds (float xFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_HudSeconds);
	float ternary, t0;
	// if(xFinished == -1)
	if (xFinished == -1.0f)
	{
		// return 255;
		return 255.0f;
	}
	// return xFinished > time ? min(254, ceil(xFinished - time)) : 0;
	if (xFinished > G->time)
	{
		t0 = qbi::min_ (254.0f, qbi::ceil (xFinished - G->time));
		ternary = t0;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_ad_items.qc:342
float AD_Burning (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_Burning);
	int t1 = I (86613); // (read before written on a path: the VM's slot)
	int t0;
	// return p.burn_fire != world && p.burn_fire.enemy == p && p.burn_fire.burn_end > time;
	t0 = QI (E (p)->burn_fire != G->world);
	if (t0)
	{
		t1 = QI (E (E (p)->burn_fire)->enemy == p);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (E (E (p)->burn_fire)->burn_end > G->time);
	}
	return QF (t0) && QF (t1);
}

// vr_ad_items.qc:350
void AD_HudSoonest (float xFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_HudSoonest);
	// if(xFinished > time && (vr_ad_soonest == 0 || xFinished < vr_ad_soonest))
	if (xFinished > G->time && ((G->vr_ad_soonest == 0.0f) || (xFinished < G->vr_ad_soonest)))
	{
		// vr_ad_soonest = xFinished;
		G->vr_ad_soonest = xFinished;
	}
	// };
}

// vr_ad_items.qc:359
void AD_HudUpdate (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_HudUpdate);
	float m, bits, keys, ternary, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508,
	    ternary_77509, burn, ternary_77511, ternary_77512, ternary_77513, ternary_77514, t0, t1;
	// float m = p.ad_moditems;
	m = E (p)->ad_moditems;
	// float bits = 0;
	bits = 0.0f;
	// if(m & ad_IT_ARTLAVASHIELD) bits = bits | 1;
	if ((float)((int)m & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
	{
		bits = (float)((int)bits | (int)1.0f);
	}
	// if(m & ad_IT_ARTAIRTANK) bits = bits | 2;
	if ((float)((int)m & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
	{
		bits = (float)((int)bits | (int)2.0f);
	}
	// if(m & ad_IT_ARTBLASTBELT) bits = bits | 4;
	if ((float)((int)m & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		bits = (float)((int)bits | (int)4.0f);
	}
	// if(m & ad_IT_ARTJUMPBOOTS) bits = bits | 8;
	if ((float)((int)m & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f)
	{
		bits = (float)((int)bits | (int)8.0f);
	}
	// if(m & ad_IT_ARTSHARP) bits = bits | 16;
	if ((float)((int)m & (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f)
	{
		bits = (float)((int)bits | (int)16.0f);
	}
	// if(m & ad_IT_ARTPIERCE) bits = bits | 32;
	if ((float)((int)m & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f)
	{
		bits = (float)((int)bits | (int)32.0f);
	}
	// if(AD_Burning(p)) bits = bits | 64;
	t0 = qc::AD_Burning (p) != 0.0f;
	if (QI (t0))
	{
		bits = (float)((int)bits | (int)64.0f);
	}
	// if(p.ad_poisoned) bits = bits | 128;
	if (E (p)->ad_poisoned != 0.0f)
	{
		bits = (float)((int)bits | (int)128.0f);
	}
	// if(p.ad_bleeding) bits = bits | 256;
	if (E (p)->ad_bleeding != 0.0f)
	{
		bits = (float)((int)bits | (int)256.0f);
	}
	// float keys = 0;
	keys = 0.0f;
	// if(m & ad_IT_CKEY1) { bits = bits | 512; keys = keys + (p.ad_ckeyskin1 & 15); }
	if ((float)((int)m & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		bits = (float)((int)bits | (int)512.0f);
		keys = keys + (float)((int)E (p)->ad_ckeyskin1 & (int)15.0f);
	}
	// if(m & ad_IT_CKEY2) { bits = bits | 1024; keys = keys + (p.ad_ckeyskin2 & 15) * 16; }
	if ((float)((int)m & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
	{
		bits = (float)((int)bits | (int)1024.0f);
		keys = keys + ((float)((int)E (p)->ad_ckeyskin2 & (int)15.0f) * 16.0f);
	}
	// if(m & ad_IT_CKEY3) { bits = bits | 2048; keys = keys + (p.ad_ckeyskin3 & 15) * 256; }
	if ((float)((int)m & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
	{
		bits = (float)((int)bits | (int)2048.0f);
		keys = keys + ((float)((int)E (p)->ad_ckeyskin3 & (int)15.0f) * 256.0f);
	}
	// if(m & ad_IT_CKEY4) { bits = bits | 4096; keys = keys + (p.ad_ckeyskin4 & 15) * 4096; }
	if ((float)((int)m & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_) != 0.0f)
	{
		bits = (float)((int)bits | (int)4096.0f);
		keys = keys + ((float)((int)E (p)->ad_ckeyskin4 & (int)15.0f) * 4096.0f);
	}
	// p.vr_ad_hud = bits;
	p.set (&qfields::vr_ad_hud, bits);
	// p.vr_ad_hudkeys = keys;
	p.set (&qfields::vr_ad_hudkeys, keys);
	// p.vr_ad_hudtime = vr_ad_soonest > time ? ceil(vr_ad_soonest - time) : 0;
	if (G->vr_ad_soonest > G->time)
	{
		t0 = qbi::ceil (G->vr_ad_soonest - G->time);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	p.set (&qfields::vr_ad_hudtime, ternary);
	// p.vr_ad_hudart1 = ((bits & 1) ? AD_HudSeconds(p.ad_lavashield_finished) : 0) +
	if ((float)((int)bits & (int)1.0f) != 0.0f)
	{
		t0 = qc::AD_HudSeconds (E (p)->ad_lavashield_finished);
		ternary_77504 = t0;
	}
	else
	{
		ternary_77504 = 0.0f;
		// ((bits & 2) ? AD_HudSeconds(p.ad_airtank_finished) : 0) * 256 +
	}
	if ((float)((int)bits & (int)2.0f) != 0.0f)
	{
		t0 = qc::AD_HudSeconds (E (p)->ad_airtank_finished);
		ternary_77505 = t0;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	t0 = ternary_77504 + (ternary_77505 * 256.0f);
	// ((bits & 4) ? AD_HudSeconds(p.ad_blastbelt_finished) : 0) * 65536;
	if ((float)((int)bits & (int)4.0f) != 0.0f)
	{
		t1 = qc::AD_HudSeconds (E (p)->ad_blastbelt_finished);
		ternary_77506 = t1;
	}
	else
	{
		ternary_77506 = 0.0f;
	}
	t0 = t0 + (ternary_77506 * 65536.0f);
	p.set (&qfields::vr_ad_hudart1, t0);
	// p.vr_ad_hudart2 = ((bits & 8) ? AD_HudSeconds(p.ad_jumpboots_finished) : 0) +
	if ((float)((int)bits & (int)8.0f) != 0.0f)
	{
		t0 = qc::AD_HudSeconds (E (p)->ad_jumpboots_finished);
		ternary_77507 = t0;
	}
	else
	{
		ternary_77507 = 0.0f;
		// ((bits & 16) ? AD_HudSeconds(p.ad_sharpshoot_finished) : 0) * 256 +
	}
	if ((float)((int)bits & (int)16.0f) != 0.0f)
	{
		t0 = qc::AD_HudSeconds (E (p)->ad_sharpshoot_finished);
		ternary_77508 = t0;
	}
	else
	{
		ternary_77508 = 0.0f;
	}
	t0 = ternary_77507 + (ternary_77508 * 256.0f);
	// ((bits & 32) ? AD_HudSeconds(p.ad_nailpiercer_finished) : 0) * 65536;
	if ((float)((int)bits & (int)32.0f) != 0.0f)
	{
		t1 = qc::AD_HudSeconds (E (p)->ad_nailpiercer_finished);
		ternary_77509 = t1;
	}
	else
	{
		ternary_77509 = 0.0f;
	}
	t0 = t0 + (ternary_77509 * 65536.0f);
	p.set (&qfields::vr_ad_hudart2, t0);
	// float burn = AD_Burning(p) ? min(255, ceil(p.burn_fire.burn_end - time)) : 0;
	t0 = qc::AD_Burning (p) != 0.0f;
	if (QI (t0))
	{
		t0 = qbi::min_ (255.0f, qbi::ceil (E (E (p)->burn_fire)->burn_end - G->time));
		ternary_77511 = t0;
	}
	else
	{
		ternary_77511 = 0.0f;
	}
	burn = ternary_77511;
	// p.vr_ad_huddebuff = (p.ad_poisoned ? min(255, max(1, ceil(p.ad_poisoned_qty))) : 0) +
	if (E (p)->ad_poisoned != 0.0f)
	{
		t0 = qbi::min_ (255.0f, qbi::max_ (1.0f, qbi::ceil (E (p)->ad_poisoned_qty)));
		ternary_77512 = t0;
	}
	else
	{
		ternary_77512 = 0.0f;
		// (p.ad_bleeding ? min(255, max(1, ceil(p.ad_bleeding_qty))) : 0) * 256 + burn * 65536;
	}
	if (E (p)->ad_bleeding != 0.0f)
	{
		t0 = qbi::min_ (255.0f, qbi::max_ (1.0f, qbi::ceil (E (p)->ad_bleeding_qty)));
		ternary_77513 = t0;
	}
	else
	{
		ternary_77513 = 0.0f;
	}
	t0 = (ternary_77512 + (ternary_77513 * 256.0f)) + (burn * 65536.0f);
	p.set (&qfields::vr_ad_huddebuff, t0);
	// p.vr_ad_hudup = VR_AD_FeatureScope(AD_UpgradeScope()) ? AD_PackWeaponUpgrades(p) : 0;
	t0 = qc::VR_AD_FeatureScope (qc::AD_UpgradeScope ()) != 0.0f;
	if (QI (t0))
	{
		t0 = qc::AD_PackWeaponUpgrades (p);
		ternary_77514 = t0;
	}
	else
	{
		ternary_77514 = 0.0f;
	}
	p.set (&qfields::vr_ad_hudup, ternary_77514);
	// };
}

// vr_ad_items.qc:396
void AD_ArtifactsTick (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ArtifactsTick);
	float t0, t1;
	// vr_ad_soonest = 0;
	G->vr_ad_soonest = 0.0f;
	// if(self.health > 0 && !intermission_running && ad_cinematic_running <= 0)
	t0 = (self->health > 0.0f) && (!G->intermission_running);
	t1 = G->ad_cinematic_running <= 0.0f;
	if (t0 && t1)
	{
		// if(AD_ArtifactFade(self, ad_lavashield_finished, ad_lavashield_time, ad_SOUND_ARTLSHIELD2, "Aegis is falling apart!\n"))
		t0 = qc::AD_ArtifactFade (self,
		                          fld::ad_lavashield_finished,
		                          fld::ad_lavashield_time,
		                          Str (G->ad_SOUND_ARTLSHIELD2),
		                          qstr::aegis_is_falling_apart_nl) != 0.0f;
		if (QI (t0))
		{
			// ad_ResetPowerLavaShield(self, 0);
			qc::ad_ResetPowerLavaShield (self, 0.0f);
		}
		// if(self.ad_airtank_finished > 0 || self.ad_airtank_finished == -1)
		t0 = self->ad_airtank_finished > 0.0f;
		if (!QI (t0))
		{
			t1 = self->ad_airtank_finished == -1.0f;
		}
		if (t0 || t1)
		{
			// self.air_finished = time + VR_AirSupply(); // (no drowning)
			F (OFS_RETURN) = qc::VR_AirSupply ();
			self.set (&qfields::air_finished, G->time + F (OFS_RETURN));
			// if(self.ad_airtank_level != self.waterlevel)
			t1 = self->waterlevel;
			if (self->ad_airtank_level != t1)
			{
				// if((self.ad_airtank_level > 2) != (self.waterlevel > 2)) self.ad_airtank_sound = 0;
				if ((self->ad_airtank_level > 2.0f) != (self->waterlevel > 2.0f))
				{
					self.set (&qfields::ad_airtank_sound, 0.0f);
				}
				// self.ad_airtank_level = self.waterlevel;
				t1 = QF (QCPP_ADDRESS (self, fld::ad_airtank_level, 620347));
				QCPP_STOREP (QI (t1), QI (self->waterlevel));
			}
			// if(self.ad_airtank_sound < time && !self.ad_airtank_silent && self.ad_airtank_volume > 0)
			t0 = self->ad_airtank_sound < G->time;
			if (QI (t0))
			{
				t1 = !self->ad_airtank_silent;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = self->ad_airtank_volume > 0.0f;
			}
			if (t0 && t1)
			{
				// if(self.waterlevel == 3)
				if (self->waterlevel == 3.0f)
				{
					// sound(self, CHAN_ITEM, ad_SOUND_ARTAIRTANK3, min(1, (0.5 + random() * 0.5) * self.ad_airtank_volume), ATTN_IDLE);
					t0 = qbi::random () * 0.5f;
					qc::sound (self,
					           G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
					           Str (G->ad_SOUND_ARTAIRTANK3),
					           qbi::min_ (1.0f, (0.5f + t0) * self->ad_airtank_volume),
					           G->VR_ATT_DAGGER_);
					// self.ad_airtank_sound = time + 4;
					t1 = QF (QCPP_ADDRESS (self, fld::ad_airtank_sound, 620378));
					QCPP_STOREP (QI (t1), QI (G->time + 4.0f));
					// else if(!self.ad_airtank_outwater)
				}
				else if (!QI (self->ad_airtank_outwater))
				{
					// sound(self, CHAN_ITEM, ad_SOUND_ARTAIRTANK3B, min(1, (0.3 + random() * 0.3) * self.ad_airtank_volume), ATTN_IDLE);
					t0 = qbi::random () * 0.300000012f;
					qc::sound (self,
					           G->QVR_HS_LEFT_SHOULDER_HOLSTER_,
					           Str (G->ad_SOUND_ARTAIRTANK3B),
					           qbi::min_ (1.0f, (0.300000012f + t0) * self->ad_airtank_volume),
					           G->VR_ATT_DAGGER_);
					// self.ad_airtank_sound = time + 3 + random();
					t0 = G->time + 3.0f;
					t0 = t0 + qbi::random ();
					t1 = QF (QCPP_ADDRESS (self, fld::ad_airtank_sound, 620400));
					QCPP_STOREP (QI (t1), QI (t0));
				}
				// if(self.ad_airtank_finished > 0 && self.ad_airtank_finished < time + ad_PWR_FADING)
			}
			if (self->ad_airtank_finished > 0.0f && self->ad_airtank_finished < (G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
			{
				// self.ad_airtank_sound = time + 4;
				self.set (&qfields::ad_airtank_sound, G->time + 4.0f);
				// self.ad_airtank_silent = FALSE;
				self.set (&qfields::ad_airtank_silent, 0.0f);
			}
			// if(AD_ArtifactFade(self, ad_airtank_finished, ad_airtank_time, ad_SOUND_ARTAIRTANK2, "Air supply in Tanks is expiring\n"))
			t0 = qc::AD_ArtifactFade (self,
			                          fld::ad_airtank_finished,
			                          fld::ad_airtank_time,
			                          Str (G->ad_SOUND_ARTAIRTANK2),
			                          qstr::air_supply_in_tanks_is_expiring) != 0.0f;
			if (QI (t0))
			{
				// ad_ResetPowerAirTank(self, 0);
				qc::ad_ResetPowerAirTank (self, 0.0f);
			}
			// if(AD_ArtifactFade(self, ad_blastbelt_finished, ad_blastbelt_time, ad_SOUND_ARTBLASTBELT2, "Blast belt is failing\n"))
		}
		t0 = qc::AD_ArtifactFade (self,
		                          fld::ad_blastbelt_finished,
		                          fld::ad_blastbelt_time,
		                          Str (G->ad_SOUND_ARTBLASTBELT2),
		                          qstr::blast_belt_is_failing_nl) != 0.0f;
		if (QI (t0))
		{
			// ad_ResetPowerBlastbelt(self, 0);
			qc::ad_ResetPowerBlastbelt (self, 0.0f);
		}
		// if(AD_ArtifactFade(self, ad_jumpboots_finished, ad_jumpboots_time, ad_SOUND_ARTJUMPBOOTS2, "Jump Boots are wearing off\n"))
		t0 = qc::AD_ArtifactFade (self,
		                          fld::ad_jumpboots_finished,
		                          fld::ad_jumpboots_time,
		                          Str (G->ad_SOUND_ARTJUMPBOOTS2),
		                          qstr::jump_boots_are_wearing_off_nl) != 0.0f;
		if (QI (t0))
		{
			// ad_ResetPowerJumpBoots(self, 0);
			qc::ad_ResetPowerJumpBoots (self, 0.0f);
		}
		// if(AD_ArtifactFade(self, ad_sharpshoot_finished, ad_sharpshoot_time, ad_SOUND_ARTSHARP2, "Sharpshooter has almost gone\n"))
		t0 = qc::AD_ArtifactFade (self,
		                          fld::ad_sharpshoot_finished,
		                          fld::ad_sharpshoot_time,
		                          Str (G->ad_SOUND_ARTSHARP2),
		                          qstr::sharpshooter_has_almost_gone_nl) != 0.0f;
		if (QI (t0))
		{
			// ad_ResetPowerSharp(self, 0);
			qc::ad_ResetPowerSharp (self, 0.0f);
		}
		// if(AD_ArtifactFade(self, ad_nailpiercer_finished, ad_nailpiercer_time, ad_SOUND_ARTNAILP2, "Nail Piercer is wearing off\n"))
		t0 = qc::AD_ArtifactFade (self,
		                          fld::ad_nailpiercer_finished,
		                          fld::ad_nailpiercer_time,
		                          Str (G->ad_SOUND_ARTNAILP2),
		                          qstr::nail_piercer_is_wearing_off_nl) != 0.0f;
		if (QI (t0))
		{
			// ad_ResetPowerPiercer(self, 0);
			qc::ad_ResetPowerPiercer (self, 0.0f);
		}
		// if((self.ad_moditems & ad_IT_ARTJUMPBOOTS) && (self.flags & FL_ONGROUND))
		t0 = (float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)self->flags & (int)G->FL_ONGROUND_);
		}
		if (t0 && t1)
		{
			// self.ad_jumpboots_onground = TRUE;
			self.set (&qfields::ad_jumpboots_onground, G->TRUE_);
		}
		// AD_HudSoonest(self.ad_lavashield_finished);
	}
	qc::AD_HudSoonest (self->ad_lavashield_finished);
	// AD_HudSoonest(self.ad_airtank_finished);
	qc::AD_HudSoonest (self->ad_airtank_finished);
	// AD_HudSoonest(self.ad_blastbelt_finished);
	qc::AD_HudSoonest (self->ad_blastbelt_finished);
	// AD_HudSoonest(self.ad_jumpboots_finished);
	qc::AD_HudSoonest (self->ad_jumpboots_finished);
	// AD_HudSoonest(self.ad_sharpshoot_finished);
	qc::AD_HudSoonest (self->ad_sharpshoot_finished);
	// AD_HudSoonest(self.ad_nailpiercer_finished);
	qc::AD_HudSoonest (self->ad_nailpiercer_finished);
	// AD_HudUpdate(self);
	qc::AD_HudUpdate (self);
	// };
}

// vr_ad_items.qc:456
float VR_AD_ButtonEnabled (Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_ButtonEnabled);
	float t1 = F (86613); // (read before written on a path: the VM's slot)
	float t0;
	// return b.ad_classtype != ad_CT_FUNCBUTTON || !(b.ad_estate & ad_ESTATE_BLOCK);
	t0 = E (b)->ad_classtype != G->ad_CT_FUNCBUTTON;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (b)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_);
	}
	return t0 || t1;
}

// vr_ad_items.qc:460
float VR_AD_ButtonFire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_ButtonFire);
	// if(self.ad_classtype != ad_CT_FUNCBUTTON) return FALSE;
	if (self->ad_classtype != G->ad_CT_FUNCBUTTON)
	{
		return 0.0f;
	}
	// ad_func_button_fire();
	qc::ad_func_button_fire (self);
	// vr_button_how = NULLSTR;
	G->vr_button_how = game::Str (QI (0.0f));
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_items.qc:467
float VR_AD_ButtonTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_ButtonTouch);
	const Ent self = game::self ();
	float t1 = F (86613); // (read before written on a path: the VM's slot)
	float t0;
	// if(self.ad_classtype != ad_CT_FUNCBUTTON) return FALSE;
	if (self->ad_classtype != G->ad_CT_FUNCBUTTON)
	{
		return 0.0f;
	}
	// if(other.classname != "player" || !VR_AD_ButtonEnabled(self) || self.state == STATE_UP || self.state == STATE_TOP) return TRUE;
	t0 = QCPP_SNE (E (G->other)->classname, qstr::player);
	if (!QI (t0))
	{
		t1 = !qc::VR_AD_ButtonEnabled (G->self);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = self->state == G->VR_ATT_DAGGER_;
	}
	if ((t0 || t1) || self->state == G->cVR_OffHand)
	{
		return G->TRUE_;
	}
	// VRButtonPressHaptic(other);
	qc::VRButtonPressHaptic (G->other);
	// self.enemy = other;
	self.set (&qfields::enemy, G->other);
	// VR_AD_ButtonFire();
	qc::VR_AD_ButtonFire (self);
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_items.qc:476
void VR_AD_ButtonSpawned (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_ButtonSpawned);
	// self.handtouch = button_handtouch;
	self.set (&qfields::handtouch, G->button_handtouch);
	// self.vr_wpntouch = button_wpntouch;
	self.set (&qfields::vr_wpntouch, G->button_wpntouch);
	// self.touch = button_touch_any;
	self.set (&qfields::touch, G->button_touch_any);
	// };
}

// vr_ad_items.qc:484
void VR_AD_BackpackSetup (Ent bag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_BackpackSetup);
	int ref;
	glm::vec3 lo, hi, target, size, scale, v0;
	// entity os = self;
	// self = bag;
	const SelfScope selfScope (bag);
	// vector lo = modelbounds(bag, 0), hi = modelbounds(bag, 1);
	lo = bi::modelbounds (bag, 0.0f);
	hi = bi::modelbounds (bag, 1.0f);
	// entity ref = spawn();
	ref = bi::spawn ().ofs ();
	// setmodel(ref, "progs/backpack.mdl");
	bi::setmodel (Ent (ref), qstr::progs_backpack_mdl);
	// vector target = (modelbounds(ref, 1) - modelbounds(ref, 0)) * 0.75;
	v0 = bi::modelbounds (Ent (ref), 1.0f);
	v0 = v0 - bi::modelbounds (Ent (ref), 0.0f);
	target = v0 * 0.75f;
	// remove(ref);
	bi::remove (Ent (ref));
	// vector size = hi - lo;
	size = hi - lo;
	// scale_x = target_x / max(1, size_x);
	scale.x = target.x / qbi::max_ (1.0f, size.x);
	// scale_y = target_y / max(1, size_y);
	scale.y = target.y / qbi::max_ (1.0f, size.y);
	// scale_z = target_z / max(1, size_z);
	scale.z = target.z / qbi::max_ (1.0f, size.z);
	// VR_ScaleUtil_SetScale(bag, scale);
	qc::VR_ScaleUtil_SetScale (bag, scale);
	// bag.model_scale_origin = '0 0 0';
	bag.set (&qfields::model_scale_origin, glm::vec3 (0.0f, 0.0f, 0.0f));
	// bag.model_offset = -(hi + lo) * 0.5;
	bag.set (&qfields::model_offset, (glm::vec3 (0.0f, 0.0f, 0.0f) - (hi + lo)) * 0.5f);
	// setsize(bag, -target * 0.5, target * 0.5);
	bi::setsize (bag, (glm::vec3 (0.0f, 0.0f, 0.0f) - target) * 0.5f, target * 0.5f);
	// bag.handtouch = ad_item_touch;
	bag.set (&qfields::handtouch, G->ad_item_touch);
	// MakeGrabbable(bag);
	qc::MakeGrabbable (bag);
	// bag.flags |= FL_FORCEGRABBABLE;
	bag.set (&qfields::flags, (float)((int)E (bag)->flags | (int)G->FL_FORCEGRABBABLE_));
	// bag.solid = SOLID_NOT_BUT_TOUCHABLE;
	bag.set (&qfields::solid, G->AID_LAVA_NAILS_);
	// bag.touch = forcegrabbable_touch;
	bag.set (&qfields::touch, G->forcegrabbable_touch);
	// bag.owner = world;
	bag.set (&qfields::owner, G->world);
	// bag.vr_pickup_obj = QVR_PICKUPOBJ_HOLSTER;
	bag.set (&qfields::vr_pickup_obj, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// SetThrownWeaponDealDamage(bag, FALSE);
	qc::SetThrownWeaponDealDamage (bag, G->cVR_OffHand);
	// SetThrownWeaponDisappearOnHit(bag, FALSE);
	qc::SetThrownWeaponDisappearOnHit (bag, G->cVR_OffHand);
	// VR_Carry_Setup(bag);
	qc::VR_Carry_Setup (bag);
	// bag.throwhit = QVR_THROWHIT_HIT;
	bag.set (&qfields::throwhit, G->TRUE_);
	// bag.ad_item_flrcheck = 0; // physics owns movement; AD's broad floor checks must not teleport a held bag
	bag.set (&qfields::ad_item_flrcheck, 0.0f);
	// bag.think = backpack_think;
	bag.set (&qfields::think, G->backpack_think);
	// bag.nextthink = time + 0.02;
	bag.set (&qfields::nextthink, G->time + 0.0199999996f);
	// if(bag.ad_item_expired > 0)
	if (E (bag)->ad_item_expired > 0.0f)
	{
		// bag.think2 = SUB_Remove;
		bag.set (&qfields::think2, G->SUB_Remove);
		// bag.nextthink2 = bag.ad_item_expired;
		bag.set (&qfields::nextthink2, E (bag)->ad_item_expired);
	}
	// self = os;
	// };
}

// vr_ad_items.qc:527
float VR_AD_BackpackRestore ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_BackpackRestore);
	const Ent self = game::self ();
	float t1;
	int t0;
	// if(self.ad_touch2 != ad_BackpackTouch)
	if (self->ad_touch2 != G->ad_BackpackTouch)
	{
		// if((self.flags & ad_FL_ITEM) && self.ad_classgroup != ad_CG_WEAPON && self.ad_touch2)
		t0 = QI ((float)((int)self->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
		t1 = QF (t0) != 0.0f;
		if (QI (t1))
		{
			t1 = self->ad_classgroup != G->VR_THROW_MISSILE_SPEED_;
		}
		t0 = QI (QF (t0) && t1);
		if (QF (t0) && self->ad_touch2.bits ())
		{
			// self.handtouch = ad_item_touch;
			self.set (&qfields::handtouch, G->ad_item_touch);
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
		// return FALSE;
		return 0.0f;
	}
	// VR_AD_BackpackSetup(self);
	qc::VR_AD_BackpackSetup (G->self);
	// return TRUE;
	return G->TRUE_;
}

// vr_ad_items.qc:544
void AD_SpawnLive_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_SpawnLive_Finish);
	float n, t0, t1;
	// VR_AD_LiveBossStart(); // (a scripted boss, the judicator's or the ice golem's: named and woken, vr_ad_monsters.qc)
	qc::VR_AD_LiveBossStart ();
	// float n = 0;
	n = 0.0f;
	// while(n < 3) // (a removed one: its think is cleared)
	for (;;)
	{
		frame.loop ();
		if (!(n < 3.0f))
			break;
		// if(self.think == ad_item_backpack_setup) { ad_item_backpack_setup(); }
		if (E (G->self)->think == G->ad_item_backpack_setup)
		{
			qc::ad_item_backpack_setup ();
			// else if((self.flags & ad_FL_ITEM) && self.ad_estate_use && self.think == self.ad_estate_use) { self.think(); }
		}
		else
		{
			t0 = (float)((int)E (G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
			t1 = E (G->self)->ad_estate_use.bits ();
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (G->self)->think == E (G->self)->ad_estate_use;
			}
			if (t0 && t1)
			{
				QCALLD (E (G->self)->think);
				// else { return; }
			}
			else
			{
				return;
				// n = n + 1;
			}
		}
		n = n + 1.0f;
	}
	// }
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void AD_WorldDefaults ()
{
	float* const qg = qcvm->globals;
	qc::AD_WorldDefaults ();
	QCPP_DONEG ();
}
void VR_AD_WorldOnDemand ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_WorldOnDemand ();
	QCPP_DONEG ();
}
void item_healthvial ()
{
	float* const qg = qcvm->globals;
	qc::item_healthvial (game::self ());
	QCPP_DONEG ();
}
void item_healthgem ()
{
	float* const qg = qcvm->globals;
	qc::item_healthgem (game::self ());
	QCPP_DONEG ();
}
void VR_AD_ArtifactItems ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_ArtifactItems (Ent (I (OFS_PARM0)));
}
void AD_SharpSpread ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::AD_SharpSpread (game::self (), QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void AD_NailPierce ()
{
	float* const qg = qcvm->globals;
	qc::AD_NailPierce (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void AD_ArtifactDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_ArtifactDamage (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void AD_LavaShieldOn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_LavaShieldOn (Ent (I (OFS_PARM0)));
}
void AD_LavaShield ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_LavaShield (Ent (I (OFS_PARM0)));
}
void AD_JumpBoots ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_JumpBoots (game::self ());
}
void AD_ArtifactFade ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_ArtifactFade (Ent (I (OFS_PARM0)),
	                                      I (OFS_PARM1),
	                                      I (OFS_PARM2),
	                                      Str (I (OFS_PARM3)),
	                                      Str (I (OFS_PARM4)));
}
void AD_HudSeconds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_HudSeconds (F (OFS_PARM0));
}
void AD_Burning ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AD_Burning (Ent (I (OFS_PARM0)));
}
void AD_HudSoonest ()
{
	float* const qg = qcvm->globals;
	qc::AD_HudSoonest (F (OFS_PARM0));
	QCPP_DONEG ();
}
void AD_HudUpdate ()
{
	float* const qg = qcvm->globals;
	qc::AD_HudUpdate (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void AD_ArtifactsTick ()
{
	float* const qg = qcvm->globals;
	qc::AD_ArtifactsTick (game::self ());
	QCPP_DONEG ();
}
void VR_AD_ButtonEnabled ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_ButtonEnabled (Ent (I (OFS_PARM0)));
}
void VR_AD_ButtonFire ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_ButtonFire (game::self ());
}
void VR_AD_ButtonTouch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_ButtonTouch ();
}
void VR_AD_ButtonSpawned ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_ButtonSpawned (game::self ());
	QCPP_DONEG ();
}
void VR_AD_BackpackSetup ()
{
	float* const qg = qcvm->globals;
	qc::VR_AD_BackpackSetup (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AD_BackpackRestore ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_BackpackRestore ();
}
void AD_SpawnLive_Finish ()
{
	float* const qg = qcvm->globals;
	qc::AD_SpawnLive_Finish ();
	QCPP_DONEG ();
}
} // namespace qct
