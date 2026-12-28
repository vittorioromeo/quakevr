// dw_items.cpp -- the game code of QuakeC's dwell/dw_items.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/dwell.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/rogue.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_stealth.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/dwell/dw_items.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace g
{
constexpr int parm0 = 4;
constexpr int parm1 = 7;
constexpr int world = 30;
constexpr int FALSE_ = 616;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int weapon = 50;
constexpr int vr_owned_vars = 718;
constexpr int wi_dwvar = 717;
constexpr int wi_adup = 716;
constexpr int weapon2 = 125;
constexpr int holsterweapon0 = 141;
constexpr int holsterweapon1 = 142;
constexpr int holsterweapon2 = 143;
constexpr int holsterweapon3 = 144;
constexpr int holsterweapon4 = 145;
constexpr int holsterweapon5 = 146;
constexpr int punchangle_x = 25;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int DW_Yaw = 24511;
constexpr int dw_powerup_touch = 24512;
constexpr int dw_powerup = 24513;
constexpr int dw_item_artifact_haste = 24514;
constexpr int dw_item_artifact_berserk = 24515;
constexpr int dw_item_artifact_wetsuit = 24516;
constexpr int dw_powerup_end = 24517;
constexpr int dw_powerup_tint = 24518;
constexpr int DW_PowerupFrame = 24519;
constexpr int dw_weapon = 24520;
constexpr int dw_weapon_quad_shotgun = 24521;
constexpr int dw_weapon_railgun = 24522;
constexpr int DW_WeaponProp = 24523;
constexpr int toolgun_dw_rotary = 24524;
constexpr int toolgun_dw_lance = 24525;
constexpr int DW_PickupOwned = 24526;
constexpr int DW_PickupNewVariant = 24527;
constexpr int DW_VariantGiven = 24528;
constexpr int DW_VariantName = 24529;
constexpr int DW_VRModelOf = 24530;
constexpr int DW_LancePole = 24531;
constexpr int DW_RotaryGauntlet = 24532;
constexpr int DW_LanceFedFromPouch = 24533;
constexpr int DW_LanceHeld = 24534;
constexpr int DW_WeaponModel = 24535;
constexpr int DW_VariantFor = 24536;
constexpr int DW_PackWeaponVariants = 24537;
constexpr int dw_fire_lance = 24539;
constexpr int DW_FireVariant = 24540;
constexpr int DW_LanceInHand = 24541;
constexpr int DW_LanceCharged = 24542;
constexpr int DW_LanceCanPay = 24543;
constexpr int DW_LanceChargeSend = 24544;
constexpr int DW_LanceChargeFrame = 24545;
constexpr int dw_misc_crystal = 24546;
constexpr int dw_fade_think = 24547;
constexpr int dw_fade_use = 24548;
constexpr int dw_func_fade = 24549;
constexpr int dw_storycam_page = 24550;
constexpr int dw_storycam_use = 24551;
constexpr int dw_info_storycamera = 24552;
constexpr int SUB_regen = 792;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm berserk {76160}; // "Berserk"
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm crystal_lance {59970}; // "Crystal Lance"
constexpr game::StrImm dwlance_charged_hand_g_after_3f {76191}; // "dwlance: charged (hand %g) after %.3f s\n"
constexpr game::StrImm dwlance_charging_hand_g_2f_s {76190}; // "dwlance: charging (hand %g, %.2f s)\n"
constexpr game::StrImm dwlance_let_go_at_2f_hand {76193}; // "dwlance: let go at %.2f (hand %g): no shot\n"
constexpr game::StrImm dwlance_let_go_charged_hand_g {76192}; // "dwlance: let go charged (hand %g): the shot\n"
constexpr game::StrImm dwlance_the_beam_through_g_bodies {76186}; // "dwlance: the beam through %g bodies, %.0f long\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm func_weapon_grabbable {58193}; // "func_weapon_grabbable"
constexpr game::StrImm gunclick_wav {54712}; // "gunclick.wav"
constexpr game::StrImm haste {76157}; // "Haste"
constexpr game::StrImm is_wearing_off_nl {76164}; // " is wearing off\n"
constexpr game::StrImm items_axe_powerup_wav {76161}; // "items/axe_powerup.wav"
constexpr game::StrImm items_haste1_wav {76158}; // "items/haste1.wav"
constexpr game::StrImm items_wetsuit_wav {76163}; // "items/wetsuit.wav"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm owned_variant_s_owns_the_s {76177}; // "owned variant: %s owns the %s (its pickup)\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_dw_lance_mdl_vr {58385}; // "progs/dw_lance.mdl#vr"
constexpr game::StrImm progs_dw_rail_mdl_vr {76180}; // "progs/dw_rail.mdl#vr"
constexpr game::StrImm progs_dw_rotary_mdl_vr {76178}; // "progs/dw_rotary.mdl#vr"
constexpr game::StrImm progs_dw_shot3_mdl_vr {76179}; // "progs/dw_shot3.mdl#vr"
constexpr game::StrImm progs_e2_crystals_crystal_chonk1_bsp {76201}; // "progs/e2/crystals/crystal_chonk1.bsp"
constexpr game::StrImm progs_e2_crystals_crystal_med1_bsp {76197}; // "progs/e2/crystals/crystal_med1.bsp"
constexpr game::StrImm progs_e2_crystals_crystal_med2_bsp {76198}; // "progs/e2/crystals/crystal_med2.bsp"
constexpr game::StrImm progs_e2_crystals_crystal_medclust1_bsp {76199}; // "progs/e2/crystals/crystal_medclust1.bsp"
constexpr game::StrImm progs_e2_crystals_crystal_medclust2_bsp {76200}; // "progs/e2/crystals/crystal_medclust2.bsp"
constexpr game::StrImm progs_e2_crystals_crystal_small1_bsp {76194}; // "progs/e2/crystals/crystal_small1.bsp"
constexpr game::StrImm progs_e2_crystals_crystal_small2_bsp {76195}; // "progs/e2/crystals/crystal_small2.bsp"
constexpr game::StrImm progs_e2_crystals_crystal_smallclust1 {76196}; // "progs/e2/crystals/crystal_smallclust1.bsp"
constexpr game::StrImm progs_e2_item_haste_mdl {76156}; // "progs/e2/item_haste.mdl"
constexpr game::StrImm progs_g_rail_mdl {76176}; // "progs/g_rail.mdl"
constexpr game::StrImm progs_g_shot3_mdl {66922}; // "progs/g_shot3.mdl"
constexpr game::StrImm progs_g_shot_mdl {53941}; // "progs/g_shot.mdl"
constexpr game::StrImm progs_item_berserk_mdl {76159}; // "progs/item_berserk.mdl"
constexpr game::StrImm progs_item_diving_mdl {76162}; // "progs/item_diving.mdl"
constexpr game::StrImm rotary_shotgun {76175}; // "Rotary Shotgun"
constexpr game::StrImm sv_maxspeed {51112}; // "sv_maxspeed"
constexpr game::StrImm the_wetsuit {76174}; // "The Wetsuit"
constexpr game::StrImm weapons_lhit_wav {57012}; // "weapons/lhit.wav"
constexpr game::StrImm weapons_shotgn2_wav {56974}; // "weapons/shotgn2.wav"
constexpr game::StrImm wetsuit {62110}; // "Wetsuit"
constexpr game::StrImm you_begin_frothing_with_a_berserker {76155}; // "You begin frothing with a berserker's rage...\n"
constexpr game::StrImm you_got_the {53930}; // "You got the "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// dwell/dw_items.qc:11
glm::vec3 DW_Yaw (float deg)
{
	const FnFrame frame (fnum::DW_Yaw);
	glm::vec3 v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cos (deg * 0.0174532998f);
	glm::vec3 v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::sin (deg * 0.0174532998f);
	return v0 + v1;
}

// dwell/dw_items.qc:24
void dw_powerup_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_powerup_touch);
	if (QCPP_SNE (E (G->other)->classname, qstr::player) || (E (G->other)->health <= 0.0f))
	{
		return;
	}
	// (itemTouch: its targets fire)
	G->item_taken = 1.0f;
	qc::VRItemPickupHaptic (G->other);
	qc::sprint (G->other, qstr::you_got_the);
	qc::sprint (G->other, Str (QI (E (G->self)->netname.bits ())));
	qc::sprint (G->other, qstr::nl);
	qc::sound (G->other, qk::CHAN_VOICE, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, qstr::bf_nl);
	if (E (G->self)->cnt == qk::DW_PW_HASTE)
	{
		G->other.set (&qfields::dw_haste_finished, G->time + 20.0f);
	}
	else if (E (G->self)->cnt == qk::DW_PW_BERSERK)
	{
		G->other.set (&qfields::dw_berserk_finished, G->time + 30.0f);
		qc::sprint (G->other, qstr::you_begin_frothing_with_a_berserker);
	}
	else
	{
		G->other.set (&qfields::dw_wetsuit_finished, G->time + 60.0f);
	}
	G->other.set (&qfields::dw_warned,
	              E (G->other)->dw_warned - (float)((int)E (G->other)->dw_warned & (int)E (G->self)->cnt));
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	game::self ().set (&qfields::model, G->string_null);
	if (G->deathmatch != 0.0f)
	{
		game::self ().set (&qfields::mdl, E (G->self)->model);
		game::self ().set (&qfields::nextthink, G->time + 60.0f);
		game::self ().set (&qfields::think, game::Fn (fnum::SUB_regen));
	}
	G->activator = G->other;
	qc::SUB_UseTargets ();
}

// dwell/dw_items.qc:54
void dw_powerup (Ent self, Str mdl, Str nm, Str snd, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_powerup);
	if (!QI (qc::DW_Data ()))
	{
		bi::remove (self);
		return;
	}
	bi::precache_model (mdl);
	bi::precache_sound (snd);
	self.set (&qfields::noise, snd);
	self.set (&qfields::netname, nm);
	self.set (&qfields::cnt, kind);
	self.set (&qfields::handtouch, game::Fn (fnum::dw_powerup_touch));
	bi::setmodel (self, mdl);
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	qc::StartItem (self);
}

/*dw:QUAKED item_artifact_haste (0 .5 .8) (-16 -16 -24) (16 16 32)
Dwell's Haste: 20 s, weapons refire in 0.6 of their time.
*/
// dwell/dw_items.qc:70
void dw_item_artifact_haste (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_item_artifact_haste);
	qc::dw_powerup (self, qstr::progs_e2_item_haste_mdl, qstr::haste, qstr::items_haste1_wav, qk::DW_PW_HASTE);
}

/*dw:QUAKED item_artifact_berserk (0 .5 .8) (-16 -16 -24) (16 16 32)
Dwell's Berserk: 30 s, melee 11 times as hard, half the damage taken.
*/
// dwell/dw_items.qc:74
void dw_item_artifact_berserk (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_item_artifact_berserk);
	qc::dw_powerup (self, qstr::progs_item_berserk_mdl, qstr::berserk, qstr::items_axe_powerup_wav, qk::DW_PW_BERSERK);
}

// dwell/dw_items.qc:75
void dw_item_artifact_wetsuit (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_item_artifact_wetsuit);
	qc::dw_powerup (self, qstr::progs_item_diving_mdl, qstr::wetsuit, qstr::items_wetsuit_wav, qk::DW_PW_WETSUIT);
}

// dwell/dw_items.qc:79
void dw_powerup_end (Ent self, float f, float bit, Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_powerup_end);
	if (!QI (f))
	{
		return;
	}
	if (((f < (G->time + 3.0f)) && (f > G->time)) && !(float)((int)self->dw_warned & (int)bit))
	{
		self.set (&qfields::dw_warned, (float)((int)self->dw_warned | (int)bit));
		qc::sprint (self, what);
		qc::sprint (self, qstr::is_wearing_off_nl);
	}
}

// dwell/dw_items.qc:91
void dw_powerup_tint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_powerup_tint);
	float h = self->dw_haste_finished > G->time;
	float b = self->dw_berserk_finished > G->time;
	if (h || b)
	{
		// (an AD debuff's own: kept)
		if (self->vr_ad_tintden && !self->vr_dw_tinted)
		{
			return;
		}
		if (h && b)
		{
			qc::VR_AD_Tint (self, glm::vec3 (255.0f, 128.0f, 0.0f), 20.0f, 0.0f);
		}
		else if (b != 0.0f)
		{
			qc::VR_AD_Tint (self, glm::vec3 (255.0f, 0.0f, 0.0f), 20.0f, 0.0f);
		}
		else
		{
			qc::VR_AD_Tint (self, glm::vec3 (255.0f, 255.0f, 0.0f), 10.0f, 0.0f);
		}
		self.set (&qfields::vr_dw_tinted, 1.0f);
		return;
	}
	if (self->vr_dw_tinted != 0.0f)
	{
		qc::VR_AD_Tint (self, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, 0.0f);
		self.set (&qfields::vr_dw_tinted, 0.0f);
	}
}

// dwell/dw_items.qc:109
void DW_PowerupFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PowerupFrame);
	if (!self->dw_haste_finished && !self->dw_berserk_finished && !self->dw_wetsuit_finished)
	{
		self.set (&qfields::vr_dw_hud, 0.0f);
		if (self->vr_dw_tinted != 0.0f)
		{
			qc::dw_powerup_tint (self);
		}
		return;
	}
	qc::dw_powerup_end (self, self->dw_haste_finished, qk::DW_PW_HASTE, qstr::haste);
	qc::dw_powerup_end (self, self->dw_berserk_finished, qk::DW_PW_BERSERK, qstr::berserk);
	qc::dw_powerup_end (self, self->dw_wetsuit_finished, qk::DW_PW_WETSUIT, qstr::the_wetsuit);
	if (self->dw_haste_finished < G->time)
	{
		self.set (&qfields::dw_haste_finished, 0.0f);
	}
	if (self->dw_berserk_finished < G->time)
	{
		self.set (&qfields::dw_berserk_finished, 0.0f);
	}
	if (self->dw_wetsuit_finished < G->time)
	{
		self.set (&qfields::dw_wetsuit_finished, 0.0f);
	}
	qc::dw_powerup_tint (self);
	float ternary = self->dw_haste_finished != 0.0f ? qbi::min_ (255.0f, qbi::ceil (self->dw_haste_finished - G->time)) : 0.0f;
	float t0 = ternary +
	           ((self->dw_berserk_finished != 0.0f ? qbi::min_ (255.0f, qbi::ceil (self->dw_berserk_finished - G->time))
	                                               : 0.0f) *
	            256.0f);
	t0 = t0 +
	     ((self->dw_wetsuit_finished != 0.0f ? qbi::min_ (255.0f, qbi::ceil (self->dw_wetsuit_finished - G->time)) : 0.0f) *
	      65536.0f);
	self.set (&qfields::vr_dw_hud, t0);
	if (self->dw_haste_finished || self->dw_berserk_finished)
	{
		self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_DIMLIGHT));
	}
	else
	{
		if (!(float)((int)self->items & (int)qk::IT_QUAD) && !(float)((int)self->items & (int)qk::IT_INVULNERABILITY))
		{
			self.set (&qfields::effects, self->effects - (float)((int)self->effects & (int)qk::EF_DIMLIGHT));
		}
	}
	if (self->dw_wetsuit_finished && (self->waterlevel >= 3.0f))
	{
		self.set (&qfields::air_finished, G->time + 12.0f);
		// (a gentle push: 1.3 at its cap)
		if (!QI ((float)((int)self->flags & (int)qk::FL_ONGROUND)))
		{
			self.set (&qfields::velocity, self->velocity * 1.02999997f);
		}
		t0 = qbi::vlen (self->velocity);
		float t1 = 1.29999995f * bi::cvar (qstr::sv_maxspeed);
		if (t0 > t1)
		{
			glm::vec3 v0 = qbi::normalize (self->velocity) * 1.29999995f;
			self.set (&qfields::velocity, v0 * bi::cvar (qstr::sv_maxspeed));
		}
	}
}

// dwell/dw_items.qc:144
void dw_weapon (Ent self, Str mdl, float wid, float xVar, Str nm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_weapon);
	if (!QI (qc::DW_Data ()))
	{
		bi::remove (self);
		return;
	}
	if (!QI (qc::VR_Pack_WeaponAvailable (wid)))
	{
		bi::remove (self);
		return;
	}
	qc::impl_weapon_item (self, qstr::progs_g_shot_mdl, wid);
	bi::precache_model (mdl);
	bi::setmodel (self, mdl);
	bi::setsize (self, glm::vec3 (-8.0f, -8.0f, -4.0f), glm::vec3 (8.0f, 8.0f, 38.0f));
	self.set (&qfields::vr_dw_var, xVar);
	self.set (&qfields::netname, nm);
}

/*dw:QUAKED weapon_quad_shotgun (0 .5 .8) (-16 -16 0) (16 16 32)
Dwell's Rotary Shotgun (for now a super shotgun firing Dwell's 20 pellets).
*/
// dwell/dw_items.qc:158
void dw_weapon_quad_shotgun (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_weapon_quad_shotgun);
	qc::dw_weapon (self, qstr::progs_g_shot3_mdl, WID_SUPER_SHOTGUN, qk::DW_VAR_ROTARY, qstr::rotary_shotgun);
}

/*dw:QUAKED weapon_railgun (0 .5 .8) (-16 -16 0) (16 16 32)
Dwell's Crystal Lance (for now a lightning gun firing Dwell's piercing beam: 150 each, 6 cells).
*/
// dwell/dw_items.qc:162
void dw_weapon_railgun (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_weapon_railgun);
	qc::dw_weapon (self, qstr::progs_g_rail_mdl, WID_LIGHTNING, qk::DW_VAR_LANCE, qstr::crystal_lance);
}

// dwell/dw_items.qc:167
void DW_WeaponProp (Ent self, float xWid, float xVar)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponProp);
	if (!qc::DW_Data () || !qc::VR_Pack_WeaponAvailable (xWid))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::classname, qstr::func_weapon_grabbable);
	self.set (&qfields::weapon, xWid);
	G->vr_grab_dwvar = xVar;
	qc::func_weapon_grabbable (self);
	G->vr_grab_dwvar = 0.0f;
}

// dwell/dw_items.qc:177
void toolgun_dw_rotary (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toolgun_dw_rotary);
	qc::DW_WeaponProp (self, WID_SUPER_SHOTGUN, qk::DW_VAR_ROTARY);
}

// dwell/dw_items.qc:178
void toolgun_dw_lance (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toolgun_dw_lance);
	qc::DW_WeaponProp (self, WID_LIGHTNING, qk::DW_VAR_LANCE);
}

// dwell/dw_items.qc:183
void DW_PickupOwned (Ent xPickup, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PickupOwned);
	float v = E (xPickup)->vr_dw_var;
	if (!v || !(float)((int)E (p)->flags & (int)qk::FL_CLIENT))
	{
		return;
	}
	p.set (&qfields::vr_owned_vars, (float)((int)E (p)->vr_owned_vars | (int)(v == 1.0f ? 1.0f : 2.0f)));
	int t90 = qc::DW_VariantName (v).id ();
	bi::dprint (bi::sprintf (qstr::owned_variant_s_owns_the_s, E (p)->netname.bits (), QF (t90)));
}

// dwell/dw_items.qc:192
float DW_PickupNewVariant (Ent xPickup, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PickupNewVariant);
	float t1 = F (87922); // (read before written on a path: the VM's slot)
	float v = E (xPickup)->vr_dw_var;
	float t0 = v != 0.0f;
	if (QI (t0))
	{
		t0 = (float)((int)E (p)->flags & (int)qk::FL_CLIENT);
	}
	t0 = v && t0;
	if (QI (t0))
	{
		t1 = E (p)->vr_owned_vars;
		t1 = !(float)((int)t1 & (int)(v == 1.0f ? 1.0f : 2.0f));
	}
	return t0 && t1;
}

// dwell/dw_items.qc:200
void DW_VariantGiven (Ent xPickup, Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_VariantGiven);
	int inst = qc::VRGetEntWeaponInst (p, xHand).ofs ();
	if (inst == G->world.ofs ())
	{
		return;
	}
	// weaponident (2026-11-30): the pickup's identity, a player's too (a plain gun's 0: never the variant he had before)
	Ent (inst).set (&qfields::wi_dwvar, E (xPickup)->vr_dw_var);
	// WeaponInst_Owned(p, VRGetEntWeapon(p, xHand), inst); (a player's: remembered as the last of its kind)
	qc::WeaponInst_Owned (p,
	                      (E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand)),
	                      Ent (inst));
	qc::WeaponInst_IdentChanged (p.ofs (), inst);
	if (E (inst)->wi_dwvar != 0.0f)
	{
		Ent (inst).set (&qfields::wi_adup, 0.0f);
	}
	if (((E (inst)->wi_dwvar == qk::DW_VAR_ROTARY) && E (p)->ishuman) &&
	    qc::VRIsWeaponReloadingEnabledForInst (p, WID_SUPER_SHOTGUN, Ent (inst)))
	{
		qc::VRSetEntWeaponClip (p, xHand, qc::VR_ClipSizeOf (game::self (), WID_SUPER_SHOTGUN, Ent (inst)));
	}
}

// dwell/dw_items.qc:215
Str DW_VariantName (float xVar)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_VariantName);
	if (xVar == qk::DW_VAR_ROTARY)
	{
		return qstr::rotary_shotgun;
	}
	if (xVar == qk::DW_VAR_LANCE)
	{
		return qstr::crystal_lance;
	}
	return qstr::empty;
}

// dwell/dw_items.qc:227
Str DW_VRModelOf (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_VRModelOf);
	int ternary, ternary_77501;
	if (xWid == WID_SUPER_SHOTGUN)
	{
		if (qc::DW_RotaryGauntlet () != 0.0f)
		{
			ternary = qstr::progs_dw_rotary_mdl_vr.id ();
			return Str (ternary);
		}
		ternary = qstr::progs_dw_shot3_mdl_vr.id ();
		return Str (ternary);
	}
	if (xWid == WID_LIGHTNING)
	{
		if (qc::DW_LancePole () != 0.0f)
		{
			ternary_77501 = qstr::progs_dw_lance_mdl_vr.id ();
			return Str (ternary_77501);
		}
		ternary_77501 = qstr::progs_dw_rail_mdl_vr.id ();
		return Str (ternary_77501);
	}
	return qstr::empty;
}

// dwell/dw_items.qc:236
float DW_LancePole ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LancePole);
	return float (qbi::cvar_hget (G->cvarh_vr_dw_lance_pole) != 0.0f);
}

// dwell/dw_items.qc:241
float DW_RotaryGauntlet ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_RotaryGauntlet);
	return float (qbi::cvar_hget (G->cvarh_vr_dw_rotary_gauntlet) != 0.0f);
}

// dwell/dw_items.qc:250
float DW_LanceFedFromPouch (Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceFedFromPouch);
	return (E (xInst)->wi_dwvar == qk::DW_VAR_LANCE) && qc::DW_LancePole ();
}

// dwell/dw_items.qc:256
float DW_LanceHeld (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceHeld);
	if (!qc::DW_LancePole () ||
	    (((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) != WID_LIGHTNING))
	{
		return 0.0f;
	}
	int inst = qc::VRGetEntWeaponInst (self, xHand).ofs ();
	return (inst != G->world.ofs ()) && (E (inst)->wi_dwvar == qk::DW_VAR_LANCE);
}

// dwell/dw_items.qc:266
Str DW_WeaponModel (float xWid, Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponModel);
	float t1 = F (87930); // (read before written on a path: the VM's slot)
	float t0 = xInst == G->world;
	if (!QI (t0))
	{
		t1 = !E (xInst)->wi_dwvar;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		float t90 = qc::DW_VariantFor (xWid);
		t1 = t90 != E (xInst)->wi_dwvar;
	}
	if ((t0 || t1) || !qc::DW_Data ())
	{
		return qstr::empty;
	}
	int m = qc::DW_VRModelOf (xWid).id ();
	float bit = bi::pow (2.0f, E (xInst)->wi_dwvar - 1.0f);
	// (its own model: either may be drawn this server)
	if (E (xInst)->wi_dwvar == qk::DW_VAR_LANCE && qc::DW_LancePole ())
	{
		bit = 8.0f;
	}
	// (the same)
	if (E (xInst)->wi_dwvar == qk::DW_VAR_ROTARY && qc::DW_RotaryGauntlet ())
	{
		bit = 16.0f;
	}
	if (!QI ((float)((int)G->dw_vrmodels_made & (int)bit)))
	{
		G->dw_vrmodels_made = (float)((int)G->dw_vrmodels_made | (int)bit);
		int e = bi::spawn ().ofs ();
		// (setmodel precaches: a hand's or a holster's model string needs it too)
		bi::setmodel (Ent (e), Str (m));
		bi::remove (Ent (e));
	}
	return Str (m);
}

// dwell/dw_items.qc:284
float DW_VariantFor (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_VariantFor);
	if (xWid == WID_SUPER_SHOTGUN)
	{
		return qk::DW_VAR_ROTARY;
	}
	if (xWid == WID_LIGHTNING)
	{
		return qk::DW_VAR_LANCE;
	}
	return 0.0f;
}

// dwell/dw_items.qc:292
float DW_PackWeaponVariants (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PackWeaponVariants);
	float packed = 0.0f;
	float k = 1.0f;
	float i = 0.0f;
	while (frame.turn () && (i < 8.0f))
	{
		int inst = qc::AD_CarriedInst (p, i).ofs ();
		if (inst != G->world.ofs ())
		{
			packed = packed + ((float)((int)E (inst)->wi_dwvar & (int)3.0f) * k);
		}
		k = k * 4.0f;
		i = i + 1.0f;
	}
	// (the variants he owns, bits 16-17: vr_weaponinst.qc WeaponInst_Owned)
	// weaponident (2026-11-30): bits 16-20, the kinds' last weapons (Rotary 1, Lance 2, AD's upgrades 4/8/16 by AD_UpgradeRow)
	return packed + ((float)((int)E (p)->vr_owned_vars & 31) * k);
}

// dwell/dw_items.qc:305
void DW_UnpackWeaponVariants (Ent p0, float p1)
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	qcpp_parm (qg, OFS_PARM0, p0);
	qcpp_parm (qg, OFS_PARM1, p1);
	QCCpp_EnterFn (vm, 24538);
	constexpr int l_wids = 77501;
	constexpr int l_p = 77499;
	constexpr int l_i = 77509;
	constexpr int l_xPacked = 77500;
	constexpr int l_return = 1;
	constexpr int l_code = 77510;
	constexpr int l_inst = 77511;
	constexpr int l_ternary = 77512;
	I (l_wids) = QCPP_LOAD (I (l_p), fld::weapon);
	I (l_wids + 1) = QCPP_LOAD (I (l_p), fld::weapon2);
	I (l_wids + 2) = QCPP_LOAD (I (l_p), fld::holsterweapon0);
	I (l_wids + 3) = QCPP_LOAD (I (l_p), fld::holsterweapon1);
	I (l_wids + 4) = QCPP_LOAD (I (l_p), fld::holsterweapon2);
	I (l_wids + 5) = QCPP_LOAD (I (l_p), fld::holsterweapon3);
	I (l_wids + 6) = QCPP_LOAD (I (l_p), fld::holsterweapon4);
	I (l_wids + 7) = QCPP_LOAD (I (l_p), fld::holsterweapon5);
	F (l_i) = 0.0f;
	for (;;)
	{
		F (87925) = F (l_i) < 8.0f;
		if (!I (87925))
			break;
		F (g::parm0) = F (l_xPacked) / 4.0f;
		QCPP_BUILTIN (828625, 1, 33); // floor
		F (87925) = F (l_return) * 4.0f;
		F (l_code) = F (l_xPacked) - F (87925);
		F (g::parm0) = F (l_xPacked) / 4.0f;
		QCPP_BUILTIN (828629, 1, 33); // floor
		I (l_xPacked) = I (l_return);
		I (g::parm0) = I (l_p);
		I (g::parm1) = I (l_i);
		QCPP_CALL (828633, 2, game::entry<qc::AD_CarriedInst>);
		I (l_inst) = I (l_return);
		F (87925) = I (l_inst) == I (g::world);
		if (I (87925))
		{
		}
		else
		{
			I (g::parm0) = I (l_i);
			I (OFS_RETURN) = I (l_wids + game::arrayIndex (F (OFS_PARM0), 8));
			I (g::parm0) = I (l_return);
			QCPP_CALL (828641, 1, game::entry<qc::DW_VariantFor>);
			F (87925) = F (l_code) == F (l_return);
			if (I (87925))
			{
				I (l_ternary) = I (l_code);
			}
			else
			{
				F (l_ternary) = 0.0f;
			}
			I (87925) = QCPP_ADDRESS (I (l_inst), fld::wi_dwvar, 828647);
			QCPP_STOREP (I (87925), I (l_ternary));
			I (87925) = QCPP_LOAD (I (l_inst), fld::wi_dwvar);
			F (87925) = F (87925) != 0.0f;
			if (I (87925))
			{
				I (87925) = QCPP_ADDRESS (I (l_inst), fld::wi_adup, 828652);
				QCPP_STOREP (I (87925), I (616));
			}
		}
		F (l_i) = F (l_i) + 1.0f;
	}
	// p.vr_owned_vars = p.vr_owned_vars | (xPacked & 31); (weaponident: the kinds' last weapons, bits 16-20)
	I (87925) = QCPP_LOAD (I (l_p), fld::vr_owned_vars);
	F (87930) = (float)((int)F (l_xPacked) & 31);
	F (87925) = (float)((int)F (87925) | (int)F (87930));
	I (87930) = QCPP_ADDRESS (I (l_p), fld::vr_owned_vars, 828659);
	QCPP_STOREP (I (87930), I (87925));
	I (g::parm0) = I (l_p);
	I (g::parm1) = I (g::FALSE_);
	QCPP_CALL (828663, 2, game::entry<qc::WeaponInst_OwnedSync>);
	QCPP_RETURN (0, 828664);
	return;
}

// dwell/dw_items.qc:335
void dw_fire_lance (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_fire_lance);
	glm::vec3 src = G->dw_lance_aim_test != 0.0f
	                    ? G->dw_lance_aim_src
	                    : (E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                          (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	glm::vec3 dir = G->dw_lance_aim_test != 0.0f ? qbi::normalize (G->dw_lance_aim_dir)
	                                             : qc::VRGetWeaponFireRotFwd (game::self (), xHand);
	// (drawn from its tip)
	glm::vec3 start = src;
	G->dw_lance_last_from = start;
	if (!QI (G->dw_lance_aim_test))
	{
		src = qc::VR_ShotBackPoint (game::self (), xHand, src, dir);
	}
	int ignore = G->self.ofs ();
	// (a player's bolt pushes 30 / 30: the Lance's 150 / 30)
	float push = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dw_lance_push)) * 5.0f;
	float wasDecap = G->vr_decap_weapon;
	// (its heads and limbs pop as a bolt's)
	if ((float)((int)E (G->self)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		G->vr_decap_weapon = qk::QVR_DECAP_LIGHTNING;
	}
	qc::VR_Stealth_Graze (src, src + (dir * 8192.0f), G->self, G->world);
	float lc = bi::lagcompbegin (G->self);
	float n = 0.0f;
	while (frame.turn () && (n < 8.0f))
	{
		// traceline(src, src + dir * 8192, MOVE_HITGIBS | MOVE_HITMODEL, ignore);
		bi::traceline (src, src + (dir * 8192.0f), 768.0f, Ent (ignore));
		int t90 = qc::VR_ShotPush (G->trace_ent, src, G->trace_endpos, dir, qk::QVR_SHOTPUSH_LIGHTNING, push).ofs ();
		if (t90 != G->world.ofs ())
		{
			G->dw_lance_pushes = G->dw_lance_pushes + 1.0f;
		}
		float t2 = G->trace_ent == G->world;
		if ((!E (G->trace_ent)->takedamage) || t2)
		{
			break;
		}
		int hit = G->trace_ent.ofs ();
		glm::vec3 end = G->trace_endpos;
		if (qc::VR_LightningHit (Ent (hit), G->self, 150.0f, dir) != 0.0f)
		{
			qc::VR_HitBloodSplash (Ent (hit), end, 150.0f);
		}
		if ((E (hit)->health <= 0.0f) && !E (hit)->vr_corpse)
		{
			Ent (hit).set (&qfields::velocity, (E (hit)->velocity + (dir * 400.0f)) + glm::vec3 (0.0f, 0.0f, 175.0f));
		}
		bi::particle (end, dir * 30.0f, 148.0f + qbi::rint (qbi::random () * 6.0f), 40.0f);
		bi::particle (end + (dir * 24.0f), dir * 60.0f, 148.0f + qbi::rint (qbi::random () * 6.0f), 24.0f);
		ignore = hit;
		src = end + (dir * 4.0f);
		// (the damage's death code may trace)
		G->trace_endpos = end;
		n = n + 1.0f;
	}
	if (lc != 0.0f)
	{
		bi::lagcompend ();
	}
	G->vr_decap_weapon = wasDecap;
	glm::vec3 stop = G->trace_endpos;
	// (and where it stops)
	bi::particle (stop - (dir * 2.0f), dir * -40.0f, 148.0f + qbi::rint (qbi::random () * 6.0f), 32.0f);
	if (qbi::vlen (stop - start) < 8190.0f)
	{
		G->dw_lance_impacts = G->dw_lance_impacts + 1.0f;
		float sparks = qbi::cvar_hget (G->cvarh_vr_dw_lance_hit_sparks);
		float smoke = qbi::cvar_hget (G->cvarh_vr_dw_lance_hit_smoke);
		if (sparks > 0.0f)
		{
			bi::particle2 (stop - (dir * 2.0f), dir * -1.0f, qk::QVR_PARTICLE_PRESET_SPARKS, qbi::rint (sparks));
		}
		if (smoke > 0.0f)
		{
			bi::particle2 (stop - (dir * 3.0f), dir * -1.0f, qk::QVR_PARTICLE_PRESET_SMOKE, qbi::rint (smoke));
		}
		qc::VR_Lightning_Burn (game::self (), start, stop);
	}
	bi::dprint (bi::sprintf (qstr::dwlance_the_beam_through_g_bodies, n, qbi::vlen (stop - start)));
	G->trace_endpos = stop;
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
	// (a prop's: from it; an armed grunt's gun, as its lightning)
	int ternary_77529 = G->vr_fire_prop ? G->vr_fire_prop.ofs () : G->self.ofs ();
	qc::WriteEntity (to::everyoneLossy (), Ent (ternary_77529));
	// WriteByte(MSG_BROADCAST, vr_fire_prop ? 0 : xHand); /* disambiguator (the beam per hand: without it the client misread the message) ./
	float ternary_77530 = G->vr_fire_prop ? 0.0f : xHand;
	qc::WriteByte (to::everyoneLossy (), ternary_77530);
	qc::WriteVec3 (to::everyoneLossy (), start);
	qc::WriteVec3 (to::everyoneLossy (), G->trace_endpos);
}

// dwell/dw_items.qc:395
float DW_FireVariant (float xHand, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_FireVariant);
	int inst = qc::VRGetEntWeaponInst (G->self, xHand).ofs ();
	float v = inst != G->world.ofs () ? E (inst)->wi_dwvar : 0.0f;
	// (an older save's retired Rifle, 3: a plain shotgun)
	if ((v != qk::DW_VAR_ROTARY) && (v != qk::DW_VAR_LANCE))
	{
		return 0.0f;
	}
	glm::vec3 dir = qc::VRGetWeaponFireRotFwd (game::self (), xHand);
	if (v == qk::DW_VAR_LANCE)
	{
		if (!QI (qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, qk::AID_CELLS, 6.0f)))
		{
			QCPP_STOREP (xOutAttackFinished, QI (G->time + 0.300000012f));
			return 1.0f;
		}
		qc::sound (G->self,
		           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
		           qstr::weapons_lhit_wav,
		           1.0f,
		           qk::ATTN_NORM);
		qc::dw_fire_lance (xHand);
		G->dw_variant_shots = G->dw_variant_shots + 1.0f;
		QSETF (G->self, fld::punchangle_x, 828932, -3.0f);
		// (a prop's: on it, vr_propfire.qc)
		qc::VR_WeaponFired (game::self (), xHand);
		qc::VRGunHaptic (game::self (), xHand, 0.699999988f, 80.0f, 1.0f);
		float t90 = qc::RuneApplyHell (1.39999998f, G->self);
		QCPP_STOREP (xOutAttackFinished, QI (G->time + t90));
		return 1.0f;
	}
	if (!QI (qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, qk::AID_SHELLS, 1.0f)))
	{
		qc::sound (G->self,
		           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
		           qstr::gunclick_wav,
		           1.0f,
		           qk::ATTN_NORM);
		QCPP_STOREP (xOutAttackFinished, QI (G->time + 0.300000012f));
		return 1.0f;
	}
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_shotgn2_wav,
	           1.0f,
	           qk::ATTN_NORM);
	QSETF (G->self, fld::punchangle_x, 828977, -2.0f);
	G->vr_pellet_damage = 2.0f;
	G->vr_decap_weapon = qk::QVR_DECAP_SSG;
	qc::FireBullets (xHand, 20.0f, dir, glm::vec3 (0.100000001f, 0.0199999996f, 0.0f));
	float t91 = qc::RuneApplyHell (0.200000003f, G->self);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + t91));
	G->vr_decap_weapon = 0.0f;
	G->vr_pellet_damage = 0.0f;
	G->dw_variant_shots = G->dw_variant_shots + 1.0f;
	qc::VR_WeaponFired (game::self (), xHand);
	qc::VRGunHaptic (game::self (), xHand, 0.400000006f, 70.0f, 0.800000012f);
	bi::ejectcasings (xHand, qk::QVR_CASING_SHOTGUNSHELL, 1.0f, 0.300000012f, 0.0f);
	return 1.0f;
}

// dwell/dw_items.qc:453
float DW_LanceInHand (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceInHand);
	if ((((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) != WID_LIGHTNING) ||
	    (float)((int)((self->weaponflags * (xHand != qk::cVR_OffHand)) + (self->weaponflags2 * (xHand == qk::cVR_OffHand))) &
	            (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO))
	{
		return 0.0f;
	}
	int inst = qc::VRGetEntWeaponInst (self, xHand).ofs ();
	return (inst != G->world.ofs ()) && (E (inst)->wi_dwvar == qk::DW_VAR_LANCE);
}

// dwell/dw_items.qc:460
float DW_LanceCharged (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceCharged);
	return (qbi::cvar_hget (G->cvarh_vr_dw_lance_charge) > 0.0f) && qc::DW_LanceInHand (self, xHand);
}

// dwell/dw_items.qc:466
float DW_LanceCanPay (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceCanPay);
	float have = qc::VRIsWeaponReloadingEnabledFor (self, self, xHand) != 0.0f
	                 ? qc::VRGetWeaponClip (self, xHand)
	                 : qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, qk::AID_CELLS);
	return have >= 6.0f;
}

// dwell/dw_items.qc:472
void DW_LanceChargeSend (Ent self, float xHand, float xState)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceChargeSend);
	// svc_quakevr
	qc::WriteByte (to::everyone (), 39.0f);
	// QVR_SVC_LANCECHARGE
	qc::WriteByte (to::everyone (), 56.0f);
	qc::WriteEntity (to::everyone (), self);
	qc::WriteByte (to::everyone (), xHand);
	qc::WriteByte (to::everyone (), xState);
	F (OFS_RETURN) = qbi::rint (qbi::min_ (255.0f, qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_dw_lance_charge) * 50.0f)));
	qc::WriteByte (to::everyone (), F (OFS_RETURN));
}

// dwell/dw_items.qc:485
float DW_LanceChargeFrame (Ent self, float xHand, float xPressed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceChargeFrame);
	float off = xHand == qk::cVR_OffHand;
	float charge = off != 0.0f ? self->dw_lc0 : self->dw_lc1;
	float last = off != 0.0f ? self->dw_lc_t0 : self->dw_lc_t1;
	float began = off != 0.0f ? self->dw_lc_s0 : self->dw_lc_s1;
	float dt = G->time - last;
	// (not advanced since: the refire, the weapon away, a load)
	if ((dt > 0.25f) || (dt < 0.0f))
	{
		charge = 0.0f;
	}
	float full = charge >= 1.0f;
	float fire = 0.0f;
	if (xPressed && !qc::DW_LanceCanPay (self, xHand))
	{
		if (charge > 0.0f)
		{
			qc::DW_LanceChargeSend (self, xHand, 0.0f);
			G->dw_lc_cancels = G->dw_lc_cancels + 1.0f;
		}
		charge = 0.0f;
		qc::VRSetAttackFinished (self, xHand, G->time + 0.5f);
	}
	else if (xPressed != 0.0f)
	{
		if (charge <= 0.0f)
		{
			qc::DW_LanceChargeSend (self, xHand, 1.0f);
			G->dw_lc_starts = G->dw_lc_starts + 1.0f;
			began = G->time;
			bi::dprint (
			    bi::sprintf (qstr::dwlance_charging_hand_g_2f_s, xHand, qbi::cvar_hget (G->cvarh_vr_dw_lance_charge)));
		}
		charge = qbi::min_ (1.0f,
		                    qbi::max_ (0.00100000005f,
		                               (G->time - began) /
		                                   qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_dw_lance_charge))));
		if ((charge >= 1.0f) && (!full))
		{
			// (charged: a tick in the hand)
			qc::VRGunHaptic (self, xHand, 0.119999997f, 120.0f, 0.5f);
			bi::dprint (bi::sprintf (qstr::dwlance_charged_hand_g_after_3f, xHand, G->time - began));
		}
	}
	else if (charge > 0.0f)
	{
		if (full != 0.0f)
		{
			qc::DW_LanceChargeSend (self, xHand, 2.0f);
			G->dw_lc_fires = G->dw_lc_fires + 1.0f;
			fire = 1.0f;
			bi::dprint (bi::sprintf (qstr::dwlance_let_go_charged_hand_g, xHand));
		}
		else
		{
			qc::DW_LanceChargeSend (self, xHand, 0.0f);
			G->dw_lc_cancels = G->dw_lc_cancels + 1.0f;
			bi::dprint (bi::sprintf (qstr::dwlance_let_go_at_2f_hand, charge, xHand));
		}
		charge = 0.0f;
	}
	if (off != 0.0f)
	{
		self.set (&qfields::dw_lc0, charge);
		self.set (&qfields::dw_lc_t0, G->time);
		self.set (&qfields::dw_lc_s0, began);
		return fire;
	}
	self.set (&qfields::dw_lc1, charge);
	self.set (&qfields::dw_lc_t1, G->time);
	self.set (&qfields::dw_lc_s1, began);
	return fire;
}

/*dw:QUAKED misc_crystal (0 .5 .8) (-8 -8 -8) (8 8 8)
Dwell: a crystal cluster.
style: 1-8, its shape
mangle: its angles
*/
// dwell/dw_items.qc:552
void dw_misc_crystal (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_misc_crystal);
	if (!QI (qc::DW_Data ()))
	{
		bi::remove (self);
		return;
	}
	int m = qstr::progs_e2_crystals_crystal_small1_bsp.id ();
	switch (qcpp_case (self->style))
	{
		case 2:
			m = qstr::progs_e2_crystals_crystal_small2_bsp.id ();
			break;
		case 3:
			m = qstr::progs_e2_crystals_crystal_smallclust1.id ();
			break;
		case 4:
			m = qstr::progs_e2_crystals_crystal_med1_bsp.id ();
			break;
		case 5:
			m = qstr::progs_e2_crystals_crystal_med2_bsp.id ();
			break;
		case 6:
			m = qstr::progs_e2_crystals_crystal_medclust1_bsp.id ();
			break;
		case 7:
			m = qstr::progs_e2_crystals_crystal_medclust2_bsp.id ();
			break;
		case 8:
			m = qstr::progs_e2_crystals_crystal_chonk1_bsp.id ();
			break;
		case 9:
			m = qstr::progs_e2_crystals_crystal_med1_bsp.id ();
			break;
	}
	if (qvne (self->mangle, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		self.set (&qfields::angles, self->mangle);
	}
	if (qveq (self->angles, glm::vec3 (0.0f, -1.0f, 0.0f)))
	{
		self.set (&qfields::angles, glm::vec3 (-90.0f, 0.0f, 0.0f));
	}
	else if (qveq (self->angles, glm::vec3 (0.0f, -2.0f, 0.0f)))
	{
		self.set (&qfields::angles, glm::vec3 (90.0f, 0.0f, 0.0f));
	}
	bi::precache_model (Str (m));
	bi::setmodel (self, Str (m));
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
}

// dwell/dw_items.qc:573
void dw_fade_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_fade_think);
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	float near_ = 1000000.0f;
	while (frame.turn () && p)
	{
		near_ = qbi::min_ (near_, qbi::vlen (E (p)->origin - self->oldorigin));
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// (1 within 192 units, 0 beyond 384)
	float f = qc::clamp (1.0f - ((near_ - 192.0f) / 192.0f), 0.0f, 1.0f);
	if (self->state != 0.0f)
	{
		f = 0.0f;
	}
	// (its speed: a step a think)
	float t0 = self->dw_dist;
	self.set (&qfields::dw_dist, t0 + qc::clamp (f - self->dw_dist, 0.0f - self->lip, self->lip));
	self.set (&qfields::alpha, self->cu_alpha2 + ((self->dw_f0 - self->cu_alpha2) * self->dw_dist));
	if (self->alpha <= 0.00999999978f)
	{
		self.set (&qfields::alpha, 0.00999999978f);
	}
}

// dwell/dw_items.qc:589
void dw_fade_use (Ent self)
{
	const FnFrame frame (fnum::dw_fade_use);
	self.set (&qfields::state, !self->state);
}

/*dw:QUAKED func_fade (0 .5 .8) ?
Dwell: a brush fading in as a player comes near (192-384 units).
alpha: near
alpha2: far
speed: fade speed
*/
// dwell/dw_items.qc:599
void dw_func_fade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_func_fade);
	if (!QI (qc::DW_Data ()))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	bi::setmodel (self, self->model);
	self.set (&qfields::dw_f0, self->alpha != 0.0f ? self->alpha : 1.0f);
	self.set (&qfields::cu_alpha2, self->cu_alpha2 + 9.99999997e-07f);
	self.set (&qfields::alpha, self->cu_alpha2);
	self.set (&qfields::oldorigin, (self->absmin + self->absmax) * 0.5f);
	self.set (&qfields::lip, self->speed != 0.0f ? qc::clamp (0.0500000007f * self->speed, 0.00999999978f, 1.0f) : 1.0f);
	self.set (&qfields::state, (float)((int)self->spawnflags & (int)2.0f) != 0.0f ? 1.0f : 0.0f);
	self.set (&qfields::use, game::Fn (fnum::dw_fade_use));
	self.set (&qfields::think, game::Fn (fnum::dw_fade_think));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// dwell/dw_items.qc:618
void dw_storycam_page ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_storycam_page);
	const Ent self = game::self ();
	int ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505;
	if (self->cnt == 0.0f)
	{
		ternary = self->message.id ();
	}
	else
	{
		if (self->cnt == 1.0f)
		{
			ternary_77501 = self->noise.id ();
		}
		else
		{
			if (self->cnt == 2.0f)
			{
				ternary_77502 = self->noise1.id ();
			}
			else
			{
				if (self->cnt == 3.0f)
				{
					ternary_77503 = self->noise2.id ();
				}
				else
				{
					if (self->cnt == 4.0f)
					{
						ternary_77504 = self->noise3.id ();
					}
					else
					{
						if (self->cnt == 5.0f)
						{
							ternary_77505 = self->noise4.id ();
						}
						else
						{
							ternary_77505 = qstr::empty.id ();
						}
						ternary_77504 = ternary_77505;
					}
					ternary_77503 = ternary_77504;
				}
				ternary_77502 = ternary_77503;
			}
			ternary_77501 = ternary_77502;
		}
		ternary = ternary_77501;
	}
	int s = ternary;
	if (QCPP_SEQ (s, qstr::empty) || QCPP_ENOT (self->enemy))
	{
		G->activator = self->enemy;
		qc::SUB_UseTargets ();
		return;
	}
	qc::centerprint (self->enemy, Str (s));
	self.set (&qfields::cnt, self->cnt + 1.0f);
	self.set (&qfields::think, game::Fn (fnum::dw_storycam_page));
	self.set (&qfields::nextthink, G->time + 5.0f);
}

// dwell/dw_items.qc:633
void dw_storycam_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_storycam_use);
	const Ent self = game::self ();
	self.set (&qfields::enemy, G->activator);
	self.set (&qfields::cnt, 0.0f);
	qc::dw_storycam_page ();
}

/*dw:QUAKED info_storycamera (0 .5 .8) (-8 -8 -8) (8 8 8)
Dwell: used, shows its pages (message, noise, noise1..noise4), 5 s each, then fires its targets.
*/
// dwell/dw_items.qc:642
void dw_info_storycamera (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_info_storycamera);
	if (!QI (qc::DW_Data ()))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::dw_storycam_use));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
