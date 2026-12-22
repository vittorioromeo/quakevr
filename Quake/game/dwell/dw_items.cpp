// dw_items.cpp -- the game code of QuakeC's dwell/dw_items.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace qb
{
} // namespace qb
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
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm berserk {76160}; // "Berserk"
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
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

// dwell/dw_items.qc:306
void ArrayGet_wids_25210 (float __indexg)
{
	QCPP_ENTERF (25210);
	constexpr int l_wids = 77501;
	// float wids[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (l_wids);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (l_wids + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (l_wids + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (l_wids + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (l_wids + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (l_wids + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (l_wids + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (l_wids + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (l_wids + 7);
	return;
}


// dwell/dw_items.qc:11
glm::vec3 DW_Yaw (float deg)
{
	const FnFrame frame (fnum::DW_Yaw);
	glm::vec3 v0, v1;
	// return '1 0 0' * cos(deg * 0.0174533) + '0 1 0' * sin(deg * 0.0174533);
	v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cos (deg * 0.0174532998f);
	v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::sin (deg * 0.0174532998f);
	return v0 + v1;
}

// dwell/dw_items.qc:24
void dw_powerup_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_powerup_touch);
	float t1 = F (87922); // (read before written on a path: the VM's slot)
	int t0;
	// if(other.classname != "player" || other.health <= 0) { return; }
	t0 = QI (QCPP_SNE (E (G->other)->classname, qstr::player));
	if (!t0)
	{
		t1 = E (G->other)->health <= 0.0f;
	}
	if (QF (t0) || t1)
	{
		return;
	}
	// item_taken = TRUE; // (itemTouch: its targets fire)
	G->item_taken = G->TRUE_;
	// VRItemPickupHaptic(other);
	qc::VRItemPickupHaptic (G->other);
	// sprint(other, "You got the ");
	qc::sprint (G->other, qstr::you_got_the);
	// sprint(other, self.netname);
	qc::sprint (G->other, Str (QI (E (G->self)->netname.bits ())));
	// sprint(other, "\n");
	qc::sprint (G->other, qstr::nl);
	// sound(other, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound (G->other, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->noise.bits ())), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd (G->other, qstr::bf_nl);
	// if(self.cnt == DW_PW_HASTE) { other.dw_haste_finished = time + 20; }
	if (E (G->self)->cnt == G->TRUE_)
	{
		G->other.set (&qfields::dw_haste_finished, G->time + 20.0f);
		// else if(self.cnt == DW_PW_BERSERK)
	}
	else if (E (G->self)->cnt == G->VR_ATT_DAGGER_)
	{
		// other.dw_berserk_finished = time + 30;
		G->other.set (&qfields::dw_berserk_finished, G->time + 30.0f);
		// sprint(other, "You begin frothing with a berserker's rage...\n");
		qc::sprint (G->other, qstr::you_begin_frothing_with_a_berserker);
		// else { other.dw_wetsuit_finished = time + 60; }
	}
	else
	{
		G->other.set (&qfields::dw_wetsuit_finished, G->time + 60.0f);
		// other.dw_warned = other.dw_warned - (other.dw_warned & self.cnt);
	}
	t0 = QI (E (G->other)->dw_warned - (float)((int)E (G->other)->dw_warned & (int)E (G->self)->cnt));
	G->other.set (&qfields::dw_warned, QF (t0));
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.model = string_null;
	game::self ().set (&qfields::model, G->string_null);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// self.mdl = self.model;
		game::self ().set (&qfields::mdl, E (G->self)->model);
		// self.nextthink = time + 60;
		game::self ().set (&qfields::nextthink, G->time + 60.0f);
		// self.think = SUB_regen;
		game::self ().set (&qfields::think, G->SUB_regen);
	}
	// activator = other;
	G->activator = G->other;
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// };
}

// dwell/dw_items.qc:54
void dw_powerup (Ent self, Str mdl, Str nm, Str snd, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_powerup);
	float t0;
	// if(!DW_Data()) { remove(self); return; }
	t0 = qc::DW_Data ();
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// precache_model(mdl);
	bi::precache_model (mdl);
	// precache_sound(snd);
	bi::precache_sound (snd);
	// self.noise = snd;
	self.set (&qfields::noise, snd);
	// self.netname = nm;
	self.set (&qfields::netname, nm);
	// self.cnt = kind;
	self.set (&qfields::cnt, kind);
	// self.handtouch = dw_powerup_touch;
	self.set (&qfields::handtouch, G->dw_powerup_touch);
	// setmodel(self, mdl);
	bi::setmodel (self, mdl);
	// setsize(self, '-16 -16 -24', '16 16 32');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	// StartItem();
	qc::StartItem (self);
	// };
}

/*dw:QUAKED item_artifact_haste (0 .5 .8) (-16 -16 -24) (16 16 32)
Dwell's Haste: 20 s, weapons refire in 0.6 of their time.
*/
// dwell/dw_items.qc:70
void dw_item_artifact_haste (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_item_artifact_haste);
	// void() dw_item_artifact_haste = { dw_powerup("progs/e2/item_haste.mdl", "Haste", "items/haste1.wav", DW_PW_HASTE); };
	qc::dw_powerup (self, qstr::progs_e2_item_haste_mdl, qstr::haste, qstr::items_haste1_wav, G->TRUE_);
}

/*dw:QUAKED item_artifact_berserk (0 .5 .8) (-16 -16 -24) (16 16 32)
Dwell's Berserk: 30 s, melee 11 times as hard, half the damage taken.
*/
// dwell/dw_items.qc:74
void dw_item_artifact_berserk (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_item_artifact_berserk);
	// void() dw_item_artifact_berserk = { dw_powerup("progs/item_berserk.mdl", "Berserk", "items/axe_powerup.wav", DW_PW_BERSERK); };
	qc::dw_powerup (self, qstr::progs_item_berserk_mdl, qstr::berserk, qstr::items_axe_powerup_wav, G->VR_ATT_DAGGER_);
}

// dwell/dw_items.qc:75
void dw_item_artifact_wetsuit (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_item_artifact_wetsuit);
	// void() dw_item_artifact_wetsuit = { dw_powerup("progs/item_diving.mdl", "Wetsuit", "items/wetsuit.wav", DW_PW_WETSUIT); };
	qc::dw_powerup (self, qstr::progs_item_diving_mdl, qstr::wetsuit, qstr::items_wetsuit_wav, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
}

// dwell/dw_items.qc:79
void dw_powerup_end (Ent self, float f, float bit, Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_powerup_end);
	float t1;
	// if(!f) { return; }
	if (!QI (f))
	{
		return;
	}
	// if(f < time + 3 && f > time && !(self.dw_warned & bit))
	t1 = f > G->time;
	if (((f < (G->time + 3.0f)) && t1) && !(float)((int)self->dw_warned & (int)bit))
	{
		// self.dw_warned = self.dw_warned | bit;
		self.set (&qfields::dw_warned, (float)((int)self->dw_warned | (int)bit));
		// sprint(self, what);
		qc::sprint (self, what);
		// sprint(self, " is wearing off\n");
		qc::sprint (self, qstr::is_wearing_off_nl);
	}
	// };
}

// dwell/dw_items.qc:91
void dw_powerup_tint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_powerup_tint);
	float h, b, t0, t1;
	// float h = self.dw_haste_finished > time, b = self.dw_berserk_finished > time;
	h = self->dw_haste_finished > G->time;
	b = self->dw_berserk_finished > G->time;
	// if(h || b)
	if (h || b)
	{
		// if(self.vr_ad_tintden && !self.vr_dw_tinted) { return; } // (an AD debuff's own: kept)
		t0 = self->vr_ad_tintden;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = !self->vr_dw_tinted;
		}
		if (t0 && t1)
		{
			return;
		}
		// if(h && b)  { VR_AD_Tint(self, '255 128 0', 20, FALSE); }
		if (h && b)
		{
			qc::VR_AD_Tint (self, glm::vec3 (255.0f, 128.0f, 0.0f), 20.0f, G->cVR_OffHand);
			// else if(b)  { VR_AD_Tint(self, '255 0 0', 20, FALSE); }
		}
		else if (b != 0.0f)
		{
			qc::VR_AD_Tint (self, glm::vec3 (255.0f, 0.0f, 0.0f), 20.0f, G->cVR_OffHand);
			// else        { VR_AD_Tint(self, '255 255 0', 10, FALSE); }
		}
		else
		{
			qc::VR_AD_Tint (self, glm::vec3 (255.0f, 255.0f, 0.0f), 10.0f, G->cVR_OffHand);
			// self.vr_dw_tinted = TRUE;
		}
		self.set (&qfields::vr_dw_tinted, G->TRUE_);
		// };
		return;
	}
	// else if(self.vr_dw_tinted)
	if (self->vr_dw_tinted != 0.0f)
	{
		// VR_AD_Tint(self, '0 0 0', 0, FALSE);
		qc::VR_AD_Tint (self, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, G->cVR_OffHand);
		// self.vr_dw_tinted = FALSE;
		self.set (&qfields::vr_dw_tinted, 0.0f);
	}
	// };
}

// dwell/dw_items.qc:109
void DW_PowerupFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PowerupFrame);
	float t1 = F (87922); // (read before written on a path: the VM's slot)
	float ternary, ternary_77500, ternary_77501, t0;
	glm::vec3 v0;
	// if(!self.dw_haste_finished && !self.dw_berserk_finished && !self.dw_wetsuit_finished)
	t0 = !self->dw_haste_finished;
	if (QI (t0))
	{
		t1 = !self->dw_berserk_finished;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !self->dw_wetsuit_finished;
	}
	if (t0 && t1)
	{
		// self.vr_dw_hud = 0;
		self.set (&qfields::vr_dw_hud, 0.0f);
		// if(self.vr_dw_tinted) { dw_powerup_tint(); }
		if (self->vr_dw_tinted != 0.0f)
		{
			qc::dw_powerup_tint (self);
		}
		// return;
		return;
	}
	// dw_powerup_end(self.dw_haste_finished, DW_PW_HASTE, "Haste");
	qc::dw_powerup_end (self, self->dw_haste_finished, G->TRUE_, qstr::haste);
	// dw_powerup_end(self.dw_berserk_finished, DW_PW_BERSERK, "Berserk");
	qc::dw_powerup_end (self, self->dw_berserk_finished, G->VR_ATT_DAGGER_, qstr::berserk);
	// dw_powerup_end(self.dw_wetsuit_finished, DW_PW_WETSUIT, "The Wetsuit");
	qc::dw_powerup_end (self, self->dw_wetsuit_finished, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::the_wetsuit);
	// if(self.dw_haste_finished < time) { self.dw_haste_finished = 0; }
	if (self->dw_haste_finished < G->time)
	{
		self.set (&qfields::dw_haste_finished, 0.0f);
	}
	// if(self.dw_berserk_finished < time) { self.dw_berserk_finished = 0; }
	if (self->dw_berserk_finished < G->time)
	{
		self.set (&qfields::dw_berserk_finished, 0.0f);
	}
	// if(self.dw_wetsuit_finished < time) { self.dw_wetsuit_finished = 0; }
	if (self->dw_wetsuit_finished < G->time)
	{
		self.set (&qfields::dw_wetsuit_finished, 0.0f);
	}
	// dw_powerup_tint();
	qc::dw_powerup_tint (self);
	// self.vr_dw_hud = (self.dw_haste_finished ? min(255, ceil(self.dw_haste_finished - time)) : 0) +
	if (self->dw_haste_finished != 0.0f)
	{
		t0 = qbi::min_ (255.0f, qbi::ceil (self->dw_haste_finished - G->time));
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
		// (self.dw_berserk_finished ? min(255, ceil(self.dw_berserk_finished - time)) : 0) * 256 +
	}
	if (self->dw_berserk_finished != 0.0f)
	{
		t0 = qbi::min_ (255.0f, qbi::ceil (self->dw_berserk_finished - G->time));
		ternary_77500 = t0;
	}
	else
	{
		ternary_77500 = 0.0f;
	}
	t0 = ternary + (ternary_77500 * 256.0f);
	// (self.dw_wetsuit_finished ? min(255, ceil(self.dw_wetsuit_finished - time)) : 0) * 65536;
	if (self->dw_wetsuit_finished != 0.0f)
	{
		t1 = qbi::min_ (255.0f, qbi::ceil (self->dw_wetsuit_finished - G->time));
		ternary_77501 = t1;
	}
	else
	{
		ternary_77501 = 0.0f;
	}
	t0 = t0 + (ternary_77501 * 65536.0f);
	self.set (&qfields::vr_dw_hud, t0);
	// if(self.dw_haste_finished || self.dw_berserk_finished) { self.effects = self.effects | EF_DIMLIGHT; }
	t0 = self->dw_haste_finished;
	t1 = self->dw_berserk_finished;
	if (t0 || t1)
	{
		self.set (&qfields::effects, (float)((int)self->effects | (int)G->FL_CLIENT_));
		// else if(!(self.items & IT_QUAD) && !(self.items & IT_INVULNERABILITY)) { self.effects = self.effects - (self.effects & EF_DIMLIGHT); }
	}
	else
	{
		t0 = !(float)((int)self->items & (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_);
		if (QI (t0))
		{
			t1 = !(float)((int)self->items & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_);
		}
		if (t0 && t1)
		{
			t0 = self->effects - (float)((int)self->effects & (int)G->FL_CLIENT_);
			self.set (&qfields::effects, t0);
		}
		// if(self.dw_wetsuit_finished && self.waterlevel >= 3)
	}
	t0 = self->dw_wetsuit_finished;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->waterlevel >= 3.0f;
	}
	if (t0 && t1)
	{
		// self.air_finished = time + 12;
		self.set (&qfields::air_finished, G->time + 12.0f);
		// if(!(self.flags & FL_ONGROUND)) { self.velocity = self.velocity * 1.03; } // (a gentle push: 1.3 at its cap)
		if (!QI ((float)((int)self->flags & (int)G->FL_ONGROUND_)))
		{
			self.set (&qfields::velocity, self->velocity * 1.02999997f);
		}
		// if(vlen(self.velocity) > 1.3 * cvar("sv_maxspeed")) { self.velocity = normalize(self.velocity) * 1.3 * cvar("sv_maxspeed"); }
		t0 = qbi::vlen (self->velocity);
		t1 = 1.29999995f * bi::cvar (qstr::sv_maxspeed);
		if (t0 > t1)
		{
			v0 = qbi::normalize (self->velocity) * 1.29999995f;
			v0 = v0 * bi::cvar (qstr::sv_maxspeed);
			self.set (&qfields::velocity, v0);
		}
		// };
	}
}

// dwell/dw_items.qc:144
void dw_weapon (Ent self, Str mdl, float wid, float xVar, Str nm)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_weapon);
	float t0;
	// if(!DW_Data()) { remove(self); return; }
	t0 = qc::DW_Data ();
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// if(!VR_Pack_WeaponAvailable(wid)) { remove(self); return; }
	t0 = qc::VR_Pack_WeaponAvailable (wid);
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// impl_weapon_item("progs/g_shot.mdl", wid);
	qc::impl_weapon_item (self, qstr::progs_g_shot_mdl, wid);
	// precache_model(mdl);
	bi::precache_model (mdl);
	// setmodel(self, mdl);
	bi::setmodel (self, mdl);
	// setsize(self, '-8 -8 -4', '8 8 38');
	bi::setsize (self, glm::vec3 (-8.0f, -8.0f, -4.0f), glm::vec3 (8.0f, 8.0f, 38.0f));
	// self.vr_dw_var = xVar;
	self.set (&qfields::vr_dw_var, xVar);
	// self.netname = nm;
	self.set (&qfields::netname, nm);
	// };
}

/*dw:QUAKED weapon_quad_shotgun (0 .5 .8) (-16 -16 0) (16 16 32)
Dwell's Rotary Shotgun (for now a super shotgun firing Dwell's 20 pellets).
*/
// dwell/dw_items.qc:158
void dw_weapon_quad_shotgun (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_weapon_quad_shotgun);
	// void() dw_weapon_quad_shotgun = { dw_weapon("progs/g_shot3.mdl", WID_SUPER_SHOTGUN, DW_VAR_ROTARY, "Rotary Shotgun"); };
	qc::dw_weapon (self, qstr::progs_g_shot3_mdl, 5.0f, G->TRUE_, qstr::rotary_shotgun);
}

/*dw:QUAKED weapon_railgun (0 .5 .8) (-16 -16 0) (16 16 32)
Dwell's Crystal Lance (for now a lightning gun firing Dwell's piercing beam: 150 each, 6 cells).
*/
// dwell/dw_items.qc:162
void dw_weapon_railgun (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_weapon_railgun);
	// void() dw_weapon_railgun = { dw_weapon("progs/g_rail.mdl", WID_LIGHTNING, DW_VAR_LANCE, "Crystal Lance"); };
	qc::dw_weapon (self, qstr::progs_g_rail_mdl, 11.0f, G->VR_ATT_DAGGER_, qstr::crystal_lance);
}

// dwell/dw_items.qc:167
void DW_WeaponProp (Ent self, float xWid, float xVar)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponProp);
	// if(!DW_Data() || !VR_Pack_WeaponAvailable(xWid)) { remove(self); return; }
	if (!qc::DW_Data () || !qc::VR_Pack_WeaponAvailable (xWid))
	{
		bi::remove (self);
		return;
	}
	// self.classname = "func_weapon_grabbable";
	self.set (&qfields::classname, qstr::func_weapon_grabbable);
	// self.weapon = xWid;
	self.set (&qfields::weapon, xWid);
	// vr_grab_dwvar = xVar;
	G->vr_grab_dwvar = xVar;
	// func_weapon_grabbable();
	qc::func_weapon_grabbable (self);
	// vr_grab_dwvar = 0;
	G->vr_grab_dwvar = 0.0f;
	// };
}

// dwell/dw_items.qc:177
void toolgun_dw_rotary (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toolgun_dw_rotary);
	// void() toolgun_dw_rotary = { DW_WeaponProp(WID_SUPER_SHOTGUN, DW_VAR_ROTARY); };
	qc::DW_WeaponProp (self, 5.0f, G->TRUE_);
}

// dwell/dw_items.qc:178
void toolgun_dw_lance (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::toolgun_dw_lance);
	// void() toolgun_dw_lance = { DW_WeaponProp(WID_LIGHTNING, DW_VAR_LANCE); };
	qc::DW_WeaponProp (self, 11.0f, G->VR_ATT_DAGGER_);
}

// dwell/dw_items.qc:183
void DW_PickupOwned (Ent xPickup, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PickupOwned);
	float v, ternary, t0;
	// float v = xPickup.vr_dw_var;
	v = E (xPickup)->vr_dw_var;
	// if(!v || !(p.flags & FL_CLIENT)) { return; }
	if (!v || !(float)((int)E (p)->flags & (int)G->FL_CLIENT_))
	{
		return;
	}
	// p.vr_owned_vars = p.vr_owned_vars | (v == 1 ? 1 : 2);
	t0 = E (p)->vr_owned_vars;
	if (v == 1.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 2.0f;
	}
	p.set (&qfields::vr_owned_vars, (float)((int)t0 | (int)ternary));
	// dprint(sprintf("owned variant: %s owns the %s (its pickup)\n", p.netname, DW_VariantName(v)));
	I (OFS_RETURN) = qc::DW_VariantName (v).id ();
	bi::dprint (bi::sprintf (qstr::owned_variant_s_owns_the_s, E (p)->netname.bits (), F (OFS_RETURN)));
	// };
}

// dwell/dw_items.qc:192
float DW_PickupNewVariant (Ent xPickup, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PickupNewVariant);
	float t1 = F (87922); // (read before written on a path: the VM's slot)
	float v, ternary, t0;
	// float v = xPickup.vr_dw_var;
	v = E (xPickup)->vr_dw_var;
	// return v && (p.flags & FL_CLIENT) && !(p.vr_owned_vars & (v == 1 ? 1 : 2));
	t0 = v != 0.0f;
	if (QI (t0))
	{
		t0 = (float)((int)E (p)->flags & (int)G->FL_CLIENT_);
	}
	t0 = v && t0;
	if (QI (t0))
	{
		t1 = E (p)->vr_owned_vars;
		if (v == 1.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 2.0f;
		}
		t1 = !(float)((int)t1 & (int)ternary);
	}
	return t0 && t1;
}

// dwell/dw_items.qc:200
void DW_VariantGiven (Ent xPickup, Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_VariantGiven);
	int inst;
	// entity inst = VRGetEntWeaponInst(p, xHand);
	inst = qc::VRGetEntWeaponInst (p, xHand).ofs ();
	// if(inst == world) { return; }
	if (inst == G->world.ofs ())
	{
		return;
	}
	// weaponident (2026-11-30): the pickup's identity, a player's too (a plain gun's 0: never the variant he had before)
	Ent (inst).set (&qfields::wi_dwvar, E (xPickup)->vr_dw_var);
	// WeaponInst_Owned(p, VRGetEntWeapon(p, xHand), inst); (a player's: remembered as the last of its kind)
	qc::WeaponInst_Owned (p,
	                      (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand)),
	                      Ent (inst));
	qc::WeaponInst_IdentChanged (p.ofs (), inst);
	// if(inst.wi_dwvar) { inst.wi_adup = 0; }
	if (E (inst)->wi_dwvar != 0.0f)
	{
		Ent (inst).set (&qfields::wi_adup, 0.0f);
	}
	// if(inst.wi_dwvar == DW_VAR_ROTARY && p.ishuman && VRIsWeaponReloadingEnabledForInst(p, WID_SUPER_SHOTGUN, inst))
	if (((E (inst)->wi_dwvar == G->TRUE_) && E (p)->ishuman) && qc::VRIsWeaponReloadingEnabledForInst (p, 5.0f, Ent (inst)))
	{
		// VRSetEntWeaponClip(p, xHand, VR_ClipSizeOf(WID_SUPER_SHOTGUN, inst));
		qc::VRSetEntWeaponClip (p, xHand, qc::VR_ClipSizeOf (game::self (), 5.0f, Ent (inst)));
	}
	// };
}

// dwell/dw_items.qc:215
Str DW_VariantName (float xVar)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_VariantName);
	// if(xVar == DW_VAR_ROTARY) { return "Rotary Shotgun"; }
	if (xVar == G->TRUE_)
	{
		return qstr::rotary_shotgun;
	}
	// if(xVar == DW_VAR_LANCE) { return "Crystal Lance"; }
	if (xVar == G->VR_ATT_DAGGER_)
	{
		return qstr::crystal_lance;
	}
	// return "";
	return qstr::empty;
}

// dwell/dw_items.qc:227
Str DW_VRModelOf (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_VRModelOf);
	int ternary, ternary_77501;
	bool t0;
	// if(xWid == WID_SUPER_SHOTGUN) { return DW_RotaryGauntlet() ? "progs/dw_rotary.mdl#vr" : "progs/dw_shot3.mdl#vr"; }
	if (xWid == 5.0f)
	{
		t0 = qc::DW_RotaryGauntlet () != 0.0f;
		if (t0)
		{
			ternary = qstr::progs_dw_rotary_mdl_vr.id ();
			return Str (ternary);
		}
		ternary = qstr::progs_dw_shot3_mdl_vr.id ();
		return Str (ternary);
	}
	// if(xWid == WID_LIGHTNING) { return DW_LancePole() ? "progs/dw_lance.mdl#vr" : "progs/dw_rail.mdl#vr"; }
	if (xWid == 11.0f)
	{
		t0 = qc::DW_LancePole () != 0.0f;
		if (t0)
		{
			ternary_77501 = qstr::progs_dw_lance_mdl_vr.id ();
			return Str (ternary_77501);
		}
		ternary_77501 = qstr::progs_dw_rail_mdl_vr.id ();
		return Str (ternary_77501);
	}
	// return "";
	return qstr::empty;
}

// dwell/dw_items.qc:236
float DW_LancePole ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LancePole);
	float t0;
	// float() DW_LancePole = { return cvar_hget(cvarh_vr_dw_lance_pole) != 0; };
	t0 = qbi::cvar_hget (G->cvarh_vr_dw_lance_pole) != 0.0f;
	return t0;
}

// dwell/dw_items.qc:241
float DW_RotaryGauntlet ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_RotaryGauntlet);
	float t0;
	// float() DW_RotaryGauntlet = { return cvar_hget(cvarh_vr_dw_rotary_gauntlet) != 0; };
	t0 = qbi::cvar_hget (G->cvarh_vr_dw_rotary_gauntlet) != 0.0f;
	return t0;
}

// dwell/dw_items.qc:250
float DW_LanceFedFromPouch (Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceFedFromPouch);
	float t0;
	// return xInst.wi_dwvar == DW_VAR_LANCE && DW_LancePole();
	t0 = E (xInst)->wi_dwvar == G->VR_ATT_DAGGER_;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::DW_LancePole ();
	}
	return t0 && F (OFS_RETURN);
}

// dwell/dw_items.qc:256
float DW_LanceHeld (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceHeld);
	float t5 = F (87930); // (read before written on a path: the VM's slot)
	float t4;
	int inst;
	// if(!DW_LancePole() || VRGetEntWeapon(self, xHand) != WID_LIGHTNING) { return FALSE; }
	t4 = !qc::DW_LancePole ();
	if (!QI (t4))
	{
		t5 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) != 11.0f;
	}
	if (t4 || t5)
	{
		return 0.0f;
	}
	// entity inst = VRGetEntWeaponInst(self, xHand);
	inst = qc::VRGetEntWeaponInst (self, xHand).ofs ();
	// return inst != world && inst.wi_dwvar == DW_VAR_LANCE;
	t4 = inst != G->world.ofs ();
	if (QI (t4))
	{
		t5 = E (inst)->wi_dwvar == G->VR_ATT_DAGGER_;
	}
	return t4 && t5;
}

// dwell/dw_items.qc:266
Str DW_WeaponModel (float xWid, Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponModel);
	float t1 = F (87930); // (read before written on a path: the VM's slot)
	float bit, t0;
	int m, e;
	// if(xInst == world || !xInst.wi_dwvar || DW_VariantFor(xWid) != xInst.wi_dwvar || !DW_Data()) { return ""; }
	t0 = xInst == G->world;
	if (!QI (t0))
	{
		t1 = !E (xInst)->wi_dwvar;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::DW_VariantFor (xWid);
		t1 = F (OFS_RETURN) != E (xInst)->wi_dwvar;
	}
	if ((t0 || t1) || !qc::DW_Data ())
	{
		return qstr::empty;
	}
	// string m = DW_VRModelOf(xWid);
	m = qc::DW_VRModelOf (xWid).id ();
	// float bit = pow(2, xInst.wi_dwvar - 1);
	bit = bi::pow (2.0f, E (xInst)->wi_dwvar - 1.0f);
	// if(xInst.wi_dwvar == DW_VAR_LANCE && DW_LancePole()) { bit = 8; } // (its own model: either may be drawn this server)
	if (E (xInst)->wi_dwvar == G->VR_ATT_DAGGER_ && qc::DW_LancePole ())
	{
		bit = 8.0f;
	}
	// if(xInst.wi_dwvar == DW_VAR_ROTARY && DW_RotaryGauntlet()) { bit = 16; } // (the same)
	if (E (xInst)->wi_dwvar == G->TRUE_ && qc::DW_RotaryGauntlet ())
	{
		bit = 16.0f;
	}
	// if(!(dw_vrmodels_made & bit))
	if (!QI ((float)((int)G->dw_vrmodels_made & (int)bit)))
	{
		// dw_vrmodels_made = dw_vrmodels_made | bit;
		G->dw_vrmodels_made = (float)((int)G->dw_vrmodels_made | (int)bit);
		// entity e = spawn();
		e = bi::spawn ().ofs ();
		// setmodel(e, m); // (setmodel precaches: a hand's or a holster's model string needs it too)
		bi::setmodel (Ent (e), Str (m));
		// remove(e);
		bi::remove (Ent (e));
	}
	// return m;
	return Str (m);
}

// dwell/dw_items.qc:284
float DW_VariantFor (float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_VariantFor);
	// if(xWid == WID_SUPER_SHOTGUN) { return DW_VAR_ROTARY; }
	if (xWid == 5.0f)
	{
		return G->TRUE_;
	}
	// if(xWid == WID_LIGHTNING) { return DW_VAR_LANCE; }
	if (xWid == 11.0f)
	{
		return G->VR_ATT_DAGGER_;
	}
	// return 0;
	return 0.0f;
}

// dwell/dw_items.qc:292
float DW_PackWeaponVariants (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PackWeaponVariants);
	float packed, k, i;
	int inst;
	// float packed = 0, k = 1;
	packed = 0.0f;
	k = 1.0f;
	// for(float i = 0; i < 8; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 8.0f))
			break;
		// entity inst = AD_CarriedInst(p, i);
		inst = qc::AD_CarriedInst (p, i).ofs ();
		// if(inst != world) { packed = packed + (inst.wi_dwvar & 3) * k; }
		if (inst != G->world.ofs ())
		{
			packed = packed + ((float)((int)E (inst)->wi_dwvar & (int)3.0f) * k);
		}
		// k = k * 4;
		k = k * 4.0f;
		// }
		i = i + 1.0f;
	}
	// return packed + (p.vr_owned_vars & 3) * k; // (the variants he owns, bits 16-17: vr_weaponinst.qc WeaponInst_Owned)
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
	// wids[0] = p.weapon; wids[1] = p.weapon2; wids[2] = p.holsterweapon0; wids[3] = p.holsterweapon1;
	I (l_wids) = QCPP_LOAD (I (l_p), fld::weapon);
	I (l_wids + 1) = QCPP_LOAD (I (l_p), fld::weapon2);
	I (l_wids + 2) = QCPP_LOAD (I (l_p), fld::holsterweapon0);
	I (l_wids + 3) = QCPP_LOAD (I (l_p), fld::holsterweapon1);
	// wids[4] = p.holsterweapon2; wids[5] = p.holsterweapon3; wids[6] = p.holsterweapon4; wids[7] = p.holsterweapon5;
	I (l_wids + 4) = QCPP_LOAD (I (l_p), fld::holsterweapon2);
	I (l_wids + 5) = QCPP_LOAD (I (l_p), fld::holsterweapon3);
	I (l_wids + 6) = QCPP_LOAD (I (l_p), fld::holsterweapon4);
	I (l_wids + 7) = QCPP_LOAD (I (l_p), fld::holsterweapon5);
	// for(float i = 0; i < 8; i++)
	F (l_i) = 0.0f;
	for (;;)
	{
		F (87925) = F (l_i) < 8.0f;
		if (!I (87925))
			break;
		// float code = xPacked - floor(xPacked / 4) * 4;
		F (g::parm0) = F (l_xPacked) / 4.0f;
		QCPP_BUILTIN (828625, 1, 33); // floor
		F (87925) = F (l_return) * 4.0f;
		F (l_code) = F (l_xPacked) - F (87925);
		// xPacked = floor(xPacked / 4);
		F (g::parm0) = F (l_xPacked) / 4.0f;
		QCPP_BUILTIN (828629, 1, 33); // floor
		I (l_xPacked) = I (l_return);
		// entity inst = AD_CarriedInst(p, i);
		I (g::parm0) = I (l_p);
		I (g::parm1) = I (l_i);
		QCPP_CALL (828633, 2, qct::AD_CarriedInst);
		I (l_inst) = I (l_return);
		// if(inst == world) { continue; }
		F (87925) = I (l_inst) == I (g::world);
		if (I (87925))
		{
			// inst.wi_dwvar = code == DW_VariantFor(wids[i]) ? code : 0;
		}
		else
		{
			I (g::parm0) = I (l_i);
			QCPP_CALL (828639, 1, qct::ArrayGet_wids_25210);
			I (g::parm0) = I (l_return);
			QCPP_CALL (828641, 1, qct::DW_VariantFor);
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
			// if(inst.wi_dwvar) { inst.wi_adup = 0; }
			I (87925) = QCPP_LOAD (I (l_inst), fld::wi_dwvar);
			F (87925) = F (87925) != 0.0f;
			if (I (87925))
			{
				I (87925) = QCPP_ADDRESS (I (l_inst), fld::wi_adup, 828652);
				QCPP_STOREP (I (87925), I (616));
			}
			// }
		}
		F (l_i) = F (l_i) + 1.0f;
	}
	// p.vr_owned_vars = p.vr_owned_vars | (xPacked & 31); (weaponident: the kinds' last weapons, bits 16-20)
	I (87925) = QCPP_LOAD (I (l_p), fld::vr_owned_vars);
	F (87930) = (float)((int)F (l_xPacked) & 31);
	F (87925) = (float)((int)F (87925) | (int)F (87930));
	I (87930) = QCPP_ADDRESS (I (l_p), fld::vr_owned_vars, 828659);
	QCPP_STOREP (I (87930), I (87925));
	// WeaponInst_OwnedSync(p, FALSE);
	I (g::parm0) = I (l_p);
	I (g::parm1) = I (g::FALSE_);
	QCPP_CALL (828663, 2, qct::WeaponInst_OwnedSync);
	// };
	QCPP_RETURN (0, 828664);
	return;
}

// dwell/dw_items.qc:335
void dw_fire_lance (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_fire_lance);
	float push, wasDecap, lc, n, sparks, smoke, ternary_77530, t1, t2;
	int ignore, hit, ternary_77529;
	glm::vec3 src, ternary, dir, ternary_77509, start, end, stop, v3, v4;
	// vector src = dw_lance_aim_test ? dw_lance_aim_src : VRGetMuzzlePos(xHand);
	if (G->dw_lance_aim_test != 0.0f)
	{
		ternary = G->dw_lance_aim_src;
	}
	else
	{
		ternary = (E (G->self)->muzzlepos * float (xHand != G->cVR_OffHand)) +
		          (E (G->self)->offmuzzlepos * float (xHand == G->cVR_OffHand));
	}
	src = ternary;
	// vector dir = dw_lance_aim_test ? normalize(dw_lance_aim_dir) : VRGetWeaponFireRotFwd(xHand);
	if (G->dw_lance_aim_test != 0.0f)
	{
		v3 = qbi::normalize (G->dw_lance_aim_dir);
		ternary_77509 = v3;
	}
	else
	{
		ternary_77509 = qc::VRGetWeaponFireRotFwd (game::self (), xHand);
	}
	dir = ternary_77509;
	// vector start = src; // (drawn from its tip)
	start = src;
	// dw_lance_last_from = start;
	G->dw_lance_last_from = start;
	// if(!dw_lance_aim_test)
	if (!QI (G->dw_lance_aim_test))
	{
		// src = VR_ShotBackPoint(xHand, src, dir);
		src = qc::VR_ShotBackPoint (game::self (), xHand, src, dir);
	}
	// entity ignore = self;
	ignore = G->self.ofs ();
	// float push = max(0, cvar_hget(cvarh_vr_dw_lance_push)) * 5; // (a player's bolt pushes 30 / 30: the Lance's 150 / 30)
	push = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_dw_lance_push)) * 5.0f;
	// float wasDecap = vr_decap_weapon;
	wasDecap = G->vr_decap_weapon;
	// if(self.flags & FL_CLIENT) { vr_decap_weapon = QVR_DECAP_LIGHTNING; } // (its heads and limbs pop as a bolt's)
	if ((float)((int)E (G->self)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		G->vr_decap_weapon = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	// VR_Stealth_Graze(src, src + dir * 8192, self, world);
	qc::VR_Stealth_Graze (src, src + (dir * 8192.0f), G->self, G->world);
	// float lc = lagcompbegin(self);
	lc = bi::lagcompbegin (G->self);
	// for(n = 0; n < 8; n++)
	n = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(n < 8.0f))
			break;
		// traceline(src, src + dir * 8192, MOVE_HITGIBS | MOVE_HITMODEL, ignore);
		bi::traceline (src, src + (dir * 8192.0f), 768.0f, Ent (ignore));
		// if(VR_ShotPush(trace_ent, src, trace_endpos, dir, QVR_SHOTPUSH_LIGHTNING, push) != world) { dw_lance_pushes++; }
		I (OFS_RETURN) = qc::VR_ShotPush (G->trace_ent, src, G->trace_endpos, dir, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, push)
		                     .ofs ();
		if (I (OFS_RETURN) != G->world.ofs ())
		{
			G->dw_lance_pushes = G->dw_lance_pushes + 1.0f;
		}
		// if(!trace_ent.takedamage || trace_ent == world) { break; }
		t2 = G->trace_ent == G->world;
		if ((!E (G->trace_ent)->takedamage) || t2)
		{
			break;
		}
		// entity hit = trace_ent;
		hit = G->trace_ent.ofs ();
		// vector end = trace_endpos;
		end = G->trace_endpos;
		// if(VR_LightningHit(hit, self, 150, dir)) { VR_HitBloodSplash(hit, end, 150); }
		t1 = qc::VR_LightningHit (Ent (hit), G->self, 150.0f, dir) != 0.0f;
		if (QI (t1))
		{
			qc::VR_HitBloodSplash (Ent (hit), end, 150.0f);
		}
		// if(hit.health <= 0 && !hit.vr_corpse) { hit.velocity = hit.velocity + dir * 400 + '0 0 175'; }
		t1 = E (hit)->health <= 0.0f;
		if (QI (t1))
		{
			t2 = !E (hit)->vr_corpse;
		}
		if (t1 && t2)
		{
			Ent (hit).set (&qfields::velocity, (E (hit)->velocity + (dir * 400.0f)) + glm::vec3 (0.0f, 0.0f, 175.0f));
		}
		// particle(end, dir * 30, 148 + rint(random() * 6), 40);
		v3 = dir * 30.0f;
		t1 = 148.0f + qbi::rint (qbi::random () * 6.0f);
		bi::particle (end, v3, t1, 40.0f);
		// particle(end + dir * 24, dir * 60, 148 + rint(random() * 6), 24);
		v3 = end + (dir * 24.0f);
		v4 = dir * 60.0f;
		t1 = 148.0f + qbi::rint (qbi::random () * 6.0f);
		bi::particle (v3, v4, t1, 24.0f);
		// ignore = hit;
		ignore = hit;
		// src = end + dir * 4;
		src = end + (dir * 4.0f);
		// trace_endpos = end; // (the damage's death code may trace)
		G->trace_endpos = end;
		// }
		n = n + 1.0f;
	}
	// if(lc) { lagcompend(); }
	if (lc != 0.0f)
	{
		bi::lagcompend ();
	}
	// vr_decap_weapon = wasDecap;
	G->vr_decap_weapon = wasDecap;
	// vector stop = trace_endpos;
	stop = G->trace_endpos;
	// particle(stop - dir * 2, dir * -40, 148 + rint(random() * 6), 32); // (and where it stops)
	v3 = stop - (dir * 2.0f);
	v4 = dir * -40.0f;
	t1 = 148.0f + qbi::rint (qbi::random () * 6.0f);
	bi::particle (v3, v4, t1, 32.0f);
	// if(vlen(stop - start) < 8190)
	t1 = qbi::vlen (stop - start) < 8190.0f;
	if (QI (t1))
	{
		// dw_lance_impacts++;
		G->dw_lance_impacts = G->dw_lance_impacts + 1.0f;
		// float sparks = cvar_hget(cvarh_vr_dw_lance_hit_sparks), smoke = cvar_hget(cvarh_vr_dw_lance_hit_smoke);
		sparks = qbi::cvar_hget (G->cvarh_vr_dw_lance_hit_sparks);
		smoke = qbi::cvar_hget (G->cvarh_vr_dw_lance_hit_smoke);
		// if(sparks > 0) { particle2(stop - dir * 2, dir * -1, QVR_PARTICLE_PRESET_SPARKS, rint(sparks)); }
		if (sparks > 0.0f)
		{
			v3 = stop - (dir * 2.0f);
			v4 = dir * -1.0f;
			bi::particle2 (v3, v4, G->AID_LAVA_NAILS_, qbi::rint (sparks));
		}
		// if(smoke > 0) { particle2(stop - dir * 3, dir * -1, QVR_PARTICLE_PRESET_SMOKE, rint(smoke)); }
		if (smoke > 0.0f)
		{
			v3 = stop - (dir * 3.0f);
			v4 = dir * -1.0f;
			bi::particle2 (v3, v4, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qbi::rint (smoke));
		}
		// VR_Lightning_Burn(start, stop);
		qc::VR_Lightning_Burn (game::self (), start, stop);
	}
	// dprint(sprintf("dwlance: the beam through %g bodies, %.0f long\n", n, vlen(stop - start)));
	bi::dprint (bi::sprintf (qstr::dwlance_the_beam_through_g_bodies, n, qbi::vlen (stop - start)));
	// trace_endpos = stop;
	G->trace_endpos = stop;
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LIGHTNING2);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// WriteEntity(MSG_BROADCAST, vr_fire_prop ? vr_fire_prop : self); // (a prop's: from it; an armed grunt's gun, as its lightning)
	if (G->vr_fire_prop)
	{
		ternary_77529 = G->vr_fire_prop.ofs ();
	}
	else
	{
		ternary_77529 = G->self.ofs ();
	}
	qc::WriteEntity (to::everyoneLossy (), Ent (ternary_77529));
	// WriteByte(MSG_BROADCAST, vr_fire_prop ? 0 : xHand); /* disambiguator (the beam per hand: without it the client misread the message) ./
	if (G->vr_fire_prop)
	{
		ternary_77530 = 0.0f;
	}
	else
	{
		ternary_77530 = xHand;
	}
	qc::WriteByte (to::everyoneLossy (), ternary_77530);
	// WriteVec3(MSG_BROADCAST, start);
	qc::WriteVec3 (to::everyoneLossy (), start);
	// WriteVec3(MSG_BROADCAST, trace_endpos);
	qc::WriteVec3 (to::everyoneLossy (), G->trace_endpos);
	// };
}

// dwell/dw_items.qc:395
float DW_FireVariant (float xHand, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_FireVariant);
	float v, ternary, t0, t2;
	int inst;
	glm::vec3 dir;
	// entity inst = VRGetEntWeaponInst(self, xHand);
	inst = qc::VRGetEntWeaponInst (G->self, xHand).ofs ();
	// float v = inst != world ? inst.wi_dwvar : 0;
	if (inst != G->world.ofs ())
	{
		ternary = E (inst)->wi_dwvar;
	}
	else
	{
		ternary = 0.0f;
	}
	v = ternary;
	// if(v != DW_VAR_ROTARY && v != DW_VAR_LANCE) { return FALSE; } // (an older save's retired Rifle, 3: a plain shotgun)
	if ((v != G->TRUE_) && (v != G->VR_ATT_DAGGER_))
	{
		return 0.0f;
	}
	// vector dir = VRGetWeaponFireRotFwd(xHand);
	dir = qc::VRGetWeaponFireRotFwd (game::self (), xHand);
	// if(v == DW_VAR_LANCE)
	if (v == G->VR_ATT_DAGGER_)
	{
		// if(!delAmmoOrClipAndUpdateCounter(xHand, AID_CELLS, 6))
		t0 = qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 6.0f);
		if (!QI (t0))
		{
			// *xOutAttackFinished = time + 0.3;
			QCPP_STOREP (xOutAttackFinished, QI (G->time + 0.300000012f));
			// return TRUE;
			return G->TRUE_;
		}
		// sound(self, VRGetGunChannel(xHand), "weapons/lhit.wav", 1, ATTN_NORM);
		qc::sound (G->self,
		           (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
		           qstr::weapons_lhit_wav,
		           1.0f,
		           G->TRUE_);
		// dw_fire_lance(xHand);
		qc::dw_fire_lance (xHand);
		// dw_variant_shots++;
		G->dw_variant_shots = G->dw_variant_shots + 1.0f;
		// self.punchangle_x = -3;
		QSETF (G->self, fld::punchangle_x, 828932, -3.0f);
		// VR_WeaponFired(xHand); // (a prop's: on it, vr_propfire.qc)
		qc::VR_WeaponFired (game::self (), xHand);
		// VRGunHaptic(xHand, 0.7, 80, 1.0);
		qc::VRGunHaptic (game::self (), xHand, 0.699999988f, 80.0f, 1.0f);
		// *xOutAttackFinished = time + RuneApplyHell(1.4, self);
		F (OFS_RETURN) = qc::RuneApplyHell (1.39999998f, G->self);
		QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
		// return TRUE;
		return G->TRUE_;
	}
	// if(!delAmmoOrClipAndUpdateCounter(xHand, AID_SHELLS, 1))
	t2 = qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, G->TRUE_, 1.0f);
	if (!QI (t2))
	{
		// sound(self, VRGetHandChannel(xHand), "gunclick.wav", 1, ATTN_NORM);
		qc::sound (G->self,
		           (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
		               (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
		           qstr::gunclick_wav,
		           1.0f,
		           G->TRUE_);
		// *xOutAttackFinished = time + 0.3;
		QCPP_STOREP (xOutAttackFinished, QI (G->time + 0.300000012f));
		// return TRUE;
		return G->TRUE_;
	}
	// sound(self, VRGetGunChannel(xHand), "weapons/shotgn2.wav", 1, ATTN_NORM);
	qc::sound (G->self,
	           (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
	           qstr::weapons_shotgn2_wav,
	           1.0f,
	           G->TRUE_);
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 828977, -2.0f);
	// vr_pellet_damage = 2;
	G->vr_pellet_damage = 2.0f;
	// vr_decap_weapon = QVR_DECAP_SSG;
	G->vr_decap_weapon = G->AID_LAVA_NAILS_;
	// FireBullets(xHand, 20, dir, '0.1 0.02 0');
	qc::FireBullets (xHand, 20.0f, dir, glm::vec3 (0.100000001f, 0.0199999996f, 0.0f));
	// *xOutAttackFinished = time + RuneApplyHell(0.2, self);
	F (OFS_RETURN) = qc::RuneApplyHell (0.200000003f, G->self);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
	// vr_decap_weapon = 0;
	G->vr_decap_weapon = 0.0f;
	// vr_pellet_damage = 0;
	G->vr_pellet_damage = 0.0f;
	// dw_variant_shots++;
	G->dw_variant_shots = G->dw_variant_shots + 1.0f;
	// VR_WeaponFired(xHand);
	qc::VR_WeaponFired (game::self (), xHand);
	// VRGunHaptic(xHand, 0.4, 70, 0.8);
	qc::VRGunHaptic (game::self (), xHand, 0.400000006f, 70.0f, 0.800000012f);
	// ejectcasings(xHand, QVR_CASING_SHOTGUNSHELL, 1, 0.3, 0);
	bi::ejectcasings (xHand, G->cVR_OffHand, 1.0f, 0.300000012f, 0.0f);
	// return TRUE;
	return G->TRUE_;
}

// dwell/dw_items.qc:453
float DW_LanceInHand (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceInHand);
	float t9 = F (87952); // (read before written on a path: the VM's slot)
	float t8;
	int inst;
	// if(VRGetWeapon(xHand) != WID_LIGHTNING || (VRGetWeaponFlags(xHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO)) { return FALSE; }
	t8 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) != 11.0f;
	if (!QI (t8))
	{
		t9 = (float)((int)((self->weaponflags * (xHand != G->cVR_OffHand)) +
		                   (self->weaponflags2 * (xHand == G->cVR_OffHand))) &
		             (int)G->TRUE_);
	}
	if (t8 || t9)
	{
		return 0.0f;
	}
	// entity inst = VRGetEntWeaponInst(self, xHand);
	inst = qc::VRGetEntWeaponInst (self, xHand).ofs ();
	// return inst != world && inst.wi_dwvar == DW_VAR_LANCE;
	t8 = inst != G->world.ofs ();
	if (QI (t8))
	{
		t9 = E (inst)->wi_dwvar == G->VR_ATT_DAGGER_;
	}
	return t8 && t9;
}

// dwell/dw_items.qc:460
float DW_LanceCharged (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceCharged);
	float t0;
	// return cvar_hget(cvarh_vr_dw_lance_charge) > 0 && DW_LanceInHand(xHand);
	t0 = qbi::cvar_hget (G->cvarh_vr_dw_lance_charge) > 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::DW_LanceInHand (self, xHand);
	}
	return t0 && F (OFS_RETURN);
}

// dwell/dw_items.qc:466
float DW_LanceCanPay (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceCanPay);
	float have, ternary, t0;
	// float have = VRIsWeaponReloadingEnabledFor(self, xHand) ? VRGetWeaponClip(xHand) : VR_AmmoUtil_GetAmmoCountByAmmoId(self, AID_CELLS);
	t0 = qc::VRIsWeaponReloadingEnabledFor (self, self, xHand) != 0.0f;
	if (QI (t0))
	{
		t0 = qc::VRGetWeaponClip (self, xHand);
		ternary = t0;
	}
	else
	{
		ternary = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	have = ternary;
	// return have >= 6;
	return have >= 6.0f;
}

// dwell/dw_items.qc:472
void DW_LanceChargeSend (Ent self, float xHand, float xState)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceChargeSend);
	float t0;
	// WriteByte(MSG_ALL, 39); // svc_quakevr
	qc::WriteByte (to::everyone (), 39.0f);
	// WriteByte(MSG_ALL, 56); // QVR_SVC_LANCECHARGE
	qc::WriteByte (to::everyone (), 56.0f);
	// WriteEntity(MSG_ALL, self);
	qc::WriteEntity (to::everyone (), self);
	// WriteByte(MSG_ALL, xHand);
	qc::WriteByte (to::everyone (), xHand);
	// WriteByte(MSG_ALL, xState);
	qc::WriteByte (to::everyone (), xState);
	// WriteByte(MSG_ALL, rint(min(255, max(1, cvar_hget(cvarh_vr_dw_lance_charge) * 50))));
	t0 = qbi::cvar_hget (G->cvarh_vr_dw_lance_charge) * 50.0f;
	F (OFS_RETURN) = qbi::max_ (1.0f, t0);
	F (OFS_RETURN) = qbi::rint (qbi::min_ (255.0f, F (OFS_RETURN)));
	qc::WriteByte (to::everyone (), F (OFS_RETURN));
	// };
}

// dwell/dw_items.qc:485
float DW_LanceChargeFrame (Ent self, float xHand, float xPressed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceChargeFrame);
	float off, charge, ternary, last, ternary_77505, began, ternary_77507, dt, full, fire, t0;
	// float off = xHand == cVR_OffHand;
	off = xHand == G->cVR_OffHand;
	// float charge = off ? self.dw_lc0 : self.dw_lc1;
	if (off != 0.0f)
	{
		ternary = self->dw_lc0;
	}
	else
	{
		ternary = self->dw_lc1;
	}
	charge = ternary;
	// float last = off ? self.dw_lc_t0 : self.dw_lc_t1;
	if (off != 0.0f)
	{
		ternary_77505 = self->dw_lc_t0;
	}
	else
	{
		ternary_77505 = self->dw_lc_t1;
	}
	last = ternary_77505;
	// float began = off ? self.dw_lc_s0 : self.dw_lc_s1;
	if (off != 0.0f)
	{
		ternary_77507 = self->dw_lc_s0;
	}
	else
	{
		ternary_77507 = self->dw_lc_s1;
	}
	began = ternary_77507;
	// float dt = time - last;
	dt = G->time - last;
	// if(dt > 0.25 || dt < 0) { charge = 0; } // (not advanced since: the refire, the weapon away, a load)
	if ((dt > 0.25f) || (dt < 0.0f))
	{
		charge = 0.0f;
	}
	// float full = charge >= 1;
	full = charge >= 1.0f;
	// float fire = FALSE;
	fire = 0.0f;
	// if(xPressed && !DW_LanceCanPay(xHand))
	t0 = xPressed != 0.0f;
	if (QI (t0))
	{
		t0 = !qc::DW_LanceCanPay (self, xHand);
	}
	if (xPressed && t0)
	{
		// if(charge > 0) { DW_LanceChargeSend(xHand, 0); dw_lc_cancels++; }
		if (charge > 0.0f)
		{
			qc::DW_LanceChargeSend (self, xHand, 0.0f);
			G->dw_lc_cancels = G->dw_lc_cancels + 1.0f;
		}
		// charge = 0;
		charge = 0.0f;
		// VRSetAttackFinished(xHand, time + 0.5);
		qc::VRSetAttackFinished (self, xHand, G->time + 0.5f);
		// else if(xPressed)
	}
	else if (xPressed != 0.0f)
	{
		// if(charge <= 0)
		if (charge <= 0.0f)
		{
			// DW_LanceChargeSend(xHand, 1);
			qc::DW_LanceChargeSend (self, xHand, 1.0f);
			// dw_lc_starts++;
			G->dw_lc_starts = G->dw_lc_starts + 1.0f;
			// began = time;
			began = G->time;
			// dprint(sprintf("dwlance: charging (hand %g, %.2f s)\n", xHand, cvar_hget(cvarh_vr_dw_lance_charge)));
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dw_lance_charge);
			bi::dprint (bi::sprintf (qstr::dwlance_charging_hand_g_2f_s, xHand, F (OFS_RETURN)));
		}
		// charge = min(1, max(0.001, (time - began) / max(0.05, cvar_hget(cvarh_vr_dw_lance_charge))));
		t0 = G->time - began;
		t0 = t0 / qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_dw_lance_charge));
		charge = qbi::min_ (1.0f, qbi::max_ (0.00100000005f, t0));
		// if(charge >= 1 && !full)
		if ((charge >= 1.0f) && (!full))
		{
			// VRGunHaptic(xHand, 0.12, 120, 0.5); // (charged: a tick in the hand)
			qc::VRGunHaptic (self, xHand, 0.119999997f, 120.0f, 0.5f);
			// dprint(sprintf("dwlance: charged (hand %g) after %.3f s\n", xHand, time - began));
			bi::dprint (bi::sprintf (qstr::dwlance_charged_hand_g_after_3f, xHand, G->time - began));
		}
		// else if(charge > 0)
	}
	else if (charge > 0.0f)
	{
		// if(full)
		if (full != 0.0f)
		{
			// DW_LanceChargeSend(xHand, 2);
			qc::DW_LanceChargeSend (self, xHand, 2.0f);
			// dw_lc_fires++;
			G->dw_lc_fires = G->dw_lc_fires + 1.0f;
			// fire = TRUE;
			fire = G->TRUE_;
			// dprint(sprintf("dwlance: let go charged (hand %g): the shot\n", xHand));
			bi::dprint (bi::sprintf (qstr::dwlance_let_go_charged_hand_g, xHand));
			// else
			// DW_LanceChargeSend(xHand, 0);
		}
		else
		{
			qc::DW_LanceChargeSend (self, xHand, 0.0f);
			// dw_lc_cancels++;
			G->dw_lc_cancels = G->dw_lc_cancels + 1.0f;
			// dprint(sprintf("dwlance: let go at %.2f (hand %g): no shot\n", charge, xHand));
			bi::dprint (bi::sprintf (qstr::dwlance_let_go_at_2f_hand, charge, xHand));
			// charge = 0;
		}
		charge = 0.0f;
	}
	// if(off) { self.dw_lc0 = charge; self.dw_lc_t0 = time; self.dw_lc_s0 = began; }
	if (off != 0.0f)
	{
		self.set (&qfields::dw_lc0, charge);
		self.set (&qfields::dw_lc_t0, G->time);
		self.set (&qfields::dw_lc_s0, began);
		// return fire;
		return fire;
	}
	// else    { self.dw_lc1 = charge; self.dw_lc_t1 = time; self.dw_lc_s1 = began; }
	self.set (&qfields::dw_lc1, charge);
	self.set (&qfields::dw_lc_t1, G->time);
	self.set (&qfields::dw_lc_s1, began);
	// return fire;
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
	float t0;
	int m;
	// if(!DW_Data()) { remove(self); return; }
	t0 = qc::DW_Data ();
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// string m = "progs/e2/crystals/crystal_small1.bsp";
	m = qstr::progs_e2_crystals_crystal_small1_bsp.id ();
	// if(self.style == 2) { m = "progs/e2/crystals/crystal_small2.bsp"; }
	switch (qcpp_case (self->style))
	{
		case 2:
			m = qstr::progs_e2_crystals_crystal_small2_bsp.id ();
			// else if(self.style == 3) { m = "progs/e2/crystals/crystal_smallclust1.bsp"; }
			break;
		case 3:
			m = qstr::progs_e2_crystals_crystal_smallclust1.id ();
			// else if(self.style == 4) { m = "progs/e2/crystals/crystal_med1.bsp"; }
			break;
		case 4:
			m = qstr::progs_e2_crystals_crystal_med1_bsp.id ();
			// else if(self.style == 5) { m = "progs/e2/crystals/crystal_med2.bsp"; }
			break;
		case 5:
			m = qstr::progs_e2_crystals_crystal_med2_bsp.id ();
			// else if(self.style == 6) { m = "progs/e2/crystals/crystal_medclust1.bsp"; }
			break;
		case 6:
			m = qstr::progs_e2_crystals_crystal_medclust1_bsp.id ();
			// else if(self.style == 7) { m = "progs/e2/crystals/crystal_medclust2.bsp"; }
			break;
		case 7:
			m = qstr::progs_e2_crystals_crystal_medclust2_bsp.id ();
			// else if(self.style == 8) { m = "progs/e2/crystals/crystal_chonk1.bsp"; }
			break;
		case 8:
			m = qstr::progs_e2_crystals_crystal_chonk1_bsp.id ();
			// else if(self.style == 9) { m = "progs/e2/crystals/crystal_med1.bsp"; }
			break;
		case 9:
			m = qstr::progs_e2_crystals_crystal_med1_bsp.id ();
			break;
	}
	// if(self.mangle != '0 0 0') { self.angles = self.mangle; }
	if (qvne (self->mangle, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		self.set (&qfields::angles, self->mangle);
	}
	// if(self.angles == '0 -1 0') { self.angles = '-90 0 0'; }
	if (qveq (self->angles, glm::vec3 (0.0f, -1.0f, 0.0f)))
	{
		self.set (&qfields::angles, glm::vec3 (-90.0f, 0.0f, 0.0f));
		// else if(self.angles == '0 -2 0') { self.angles = '90 0 0'; }
	}
	else if (qveq (self->angles, glm::vec3 (0.0f, -2.0f, 0.0f)))
	{
		self.set (&qfields::angles, glm::vec3 (90.0f, 0.0f, 0.0f));
	}
	// precache_model(m);
	bi::precache_model (Str (m));
	// setmodel(self, m);
	bi::setmodel (self, Str (m));
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// };
}

// dwell/dw_items.qc:573
void dw_fade_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_fade_think);
	float near_, f, t0;
	int p, t1;
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// entity p = find(world, classname, "player");
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// float near = 1000000;
	near_ = 1000000.0f;
	// while(p)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// near = min(near, vlen(p.origin - self.oldorigin));
		near_ = qbi::min_ (near_, qbi::vlen (E (p)->origin - self->oldorigin));
		// p = find(p, classname, "player");
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// float f = clamp(1 - (near - 192) / 192, 0, 1); // (1 within 192 units, 0 beyond 384)
	f = qc::clamp (1.0f - ((near_ - 192.0f) / 192.0f), 0.0f, 1.0f);
	// if(self.state) { f = 0; }
	if (self->state != 0.0f)
	{
		f = 0.0f;
	}
	// self.dw_dist = self.dw_dist + clamp(f - self.dw_dist, -self.lip, self.lip); // (its speed: a step a think)
	t0 = self->dw_dist;
	t0 = t0 + qc::clamp (f - self->dw_dist, 0.0f - self->lip, self->lip);
	self.set (&qfields::dw_dist, t0);
	// self.alpha = self.cu_alpha2 + (self.dw_f0 - self.cu_alpha2) * self.dw_dist;
	t1 = QI (self->dw_f0 - self->cu_alpha2);
	t0 = self->cu_alpha2 + (QF (t1) * self->dw_dist);
	self.set (&qfields::alpha, t0);
	// if(self.alpha <= 0.01) { self.alpha = 0.01; }
	if (self->alpha <= 0.00999999978f)
	{
		self.set (&qfields::alpha, 0.00999999978f);
	}
	// };
}

// dwell/dw_items.qc:589
void dw_fade_use (Ent self)
{
	const FnFrame frame (fnum::dw_fade_use);
	// self.state = !self.state;
	self.set (&qfields::state, !self->state);
	// };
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
	float ternary, ternary_77500, ternary_77501, t0;
	// if(!DW_Data()) { remove(self); return; }
	t0 = qc::DW_Data ();
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NOCLIP;
	self.set (&qfields::movetype, G->FL_CLIENT_);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// self.dw_f0 = self.alpha ? self.alpha : 1;
	if (self->alpha != 0.0f)
	{
		ternary = self->alpha;
	}
	else
	{
		ternary = 1.0f;
	}
	self.set (&qfields::dw_f0, ternary);
	// self.cu_alpha2 = self.cu_alpha2 + 0.000001;
	self.set (&qfields::cu_alpha2, self->cu_alpha2 + 9.99999997e-07f);
	// self.alpha = self.cu_alpha2;
	self.set (&qfields::alpha, self->cu_alpha2);
	// self.oldorigin = (self.absmin + self.absmax) * 0.5;
	self.set (&qfields::oldorigin, (self->absmin + self->absmax) * 0.5f);
	// self.lip = self.speed ? clamp(0.05 * self.speed, 0.01, 1) : 1;
	if (self->speed != 0.0f)
	{
		t0 = qc::clamp (0.0500000007f * self->speed, 0.00999999978f, 1.0f);
		ternary_77500 = t0;
	}
	else
	{
		ternary_77500 = 1.0f;
	}
	self.set (&qfields::lip, ternary_77500);
	// self.state = self.spawnflags & 2 ? TRUE : FALSE;
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		ternary_77501 = G->TRUE_;
	}
	else
	{
		ternary_77501 = G->cVR_OffHand;
	}
	self.set (&qfields::state, ternary_77501);
	// self.use = dw_fade_use;
	self.set (&qfields::use, G->dw_fade_use);
	// self.think = dw_fade_think;
	self.set (&qfields::think, G->dw_fade_think);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// dwell/dw_items.qc:618
void dw_storycam_page ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_storycam_page);
	const Ent self = game::self ();
	float t0;
	int t1 = I (87952); // (read before written on a path: the VM's slot)
	int s, ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505;
	// string s = self.cnt == 0 ? self.message : self.cnt == 1 ? self.noise : self.cnt == 2 ? self.noise1 :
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
				// self.cnt == 3 ? self.noise2 : self.cnt == 4 ? self.noise3 : self.cnt == 5 ? self.noise4 : "";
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
	s = ternary;
	// if(s == "" || !self.enemy)
	t0 = QCPP_SEQ (s, qstr::empty);
	if (!QI (t0))
	{
		t1 = QI (QCPP_ENOT (self->enemy));
	}
	if (t0 || QF (t1))
	{
		// activator = self.enemy;
		G->activator = self->enemy;
		// SUB_UseTargets();
		qc::SUB_UseTargets ();
		// return;
		return;
	}
	// centerprint(self.enemy, s);
	qc::centerprint (self->enemy, Str (s));
	// self.cnt = self.cnt + 1;
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// self.think = dw_storycam_page;
	self.set (&qfields::think, G->dw_storycam_page);
	// self.nextthink = time + 5;
	self.set (&qfields::nextthink, G->time + 5.0f);
	// };
}

// dwell/dw_items.qc:633
void dw_storycam_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_storycam_use);
	const Ent self = game::self ();
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// self.cnt = 0;
	self.set (&qfields::cnt, 0.0f);
	// dw_storycam_page();
	qc::dw_storycam_page ();
	// };
}

/*dw:QUAKED info_storycamera (0 .5 .8) (-8 -8 -8) (8 8 8)
Dwell: used, shows its pages (message, noise, noise1..noise4), 5 s each, then fires its targets.
*/
// dwell/dw_items.qc:642
void dw_info_storycamera (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_info_storycamera);
	float t0;
	// if(!DW_Data()) { remove(self); return; }
	t0 = qc::DW_Data ();
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// self.use = dw_storycam_use;
	self.set (&qfields::use, G->dw_storycam_use);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_wids_25210 ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_wids_25210 (F (OFS_PARM0));
}
void DW_Yaw ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::DW_Yaw (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void dw_powerup_touch ()
{
	float* const qg = qcvm->globals;
	qc::dw_powerup_touch ();
	QCPP_DONEG ();
}
void dw_powerup ()
{
	float* const qg = qcvm->globals;
	qc::dw_powerup (game::self (), Str (I (OFS_PARM0)), Str (I (OFS_PARM1)), Str (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void dw_item_artifact_haste ()
{
	float* const qg = qcvm->globals;
	qc::dw_item_artifact_haste (game::self ());
	QCPP_DONEG ();
}
void dw_item_artifact_berserk ()
{
	float* const qg = qcvm->globals;
	qc::dw_item_artifact_berserk (game::self ());
	QCPP_DONEG ();
}
void dw_item_artifact_wetsuit ()
{
	float* const qg = qcvm->globals;
	qc::dw_item_artifact_wetsuit (game::self ());
	QCPP_DONEG ();
}
void dw_powerup_end ()
{
	float* const qg = qcvm->globals;
	qc::dw_powerup_end (game::self (), F (OFS_PARM0), F (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void dw_powerup_tint ()
{
	float* const qg = qcvm->globals;
	qc::dw_powerup_tint (game::self ());
	QCPP_DONEG ();
}
void DW_PowerupFrame ()
{
	float* const qg = qcvm->globals;
	qc::DW_PowerupFrame (game::self ());
	QCPP_DONEG ();
}
void dw_weapon ()
{
	float* const qg = qcvm->globals;
	qc::dw_weapon (game::self (), Str (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), Str (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void dw_weapon_quad_shotgun ()
{
	float* const qg = qcvm->globals;
	qc::dw_weapon_quad_shotgun (game::self ());
	QCPP_DONEG ();
}
void dw_weapon_railgun ()
{
	float* const qg = qcvm->globals;
	qc::dw_weapon_railgun (game::self ());
	QCPP_DONEG ();
}
void DW_WeaponProp ()
{
	float* const qg = qcvm->globals;
	qc::DW_WeaponProp (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void toolgun_dw_rotary ()
{
	float* const qg = qcvm->globals;
	qc::toolgun_dw_rotary (game::self ());
	QCPP_DONEG ();
}
void toolgun_dw_lance ()
{
	float* const qg = qcvm->globals;
	qc::toolgun_dw_lance (game::self ());
	QCPP_DONEG ();
}
void DW_PickupOwned ()
{
	float* const qg = qcvm->globals;
	qc::DW_PickupOwned (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void DW_PickupNewVariant ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_PickupNewVariant (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void DW_VariantGiven ()
{
	float* const qg = qcvm->globals;
	qc::DW_VariantGiven (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void DW_VariantName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::DW_VariantName (F (OFS_PARM0)).id ();
}
void DW_VRModelOf ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::DW_VRModelOf (F (OFS_PARM0)).id ();
}
void DW_LancePole ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_LancePole ();
}
void DW_RotaryGauntlet ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_RotaryGauntlet ();
}
void DW_LanceFedFromPouch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_LanceFedFromPouch (Ent (I (OFS_PARM0)));
}
void DW_LanceHeld ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_LanceHeld (game::self (), F (OFS_PARM0));
}
void DW_WeaponModel ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::DW_WeaponModel (F (OFS_PARM0), Ent (I (OFS_PARM1))).id ();
}
void DW_VariantFor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_VariantFor (F (OFS_PARM0));
}
void DW_PackWeaponVariants ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_PackWeaponVariants (Ent (I (OFS_PARM0)));
}
void DW_UnpackWeaponVariants ()
{
	float* const qg = qcvm->globals;
	qc::DW_UnpackWeaponVariants (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void dw_fire_lance ()
{
	float* const qg = qcvm->globals;
	qc::dw_fire_lance (F (OFS_PARM0));
	QCPP_DONEG ();
}
void DW_FireVariant ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_FireVariant (F (OFS_PARM0), I (OFS_PARM1));
}
void DW_LanceInHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_LanceInHand (game::self (), F (OFS_PARM0));
}
void DW_LanceCharged ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_LanceCharged (game::self (), F (OFS_PARM0));
}
void DW_LanceCanPay ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_LanceCanPay (game::self (), F (OFS_PARM0));
}
void DW_LanceChargeSend ()
{
	float* const qg = qcvm->globals;
	qc::DW_LanceChargeSend (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void DW_LanceChargeFrame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_LanceChargeFrame (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void dw_misc_crystal ()
{
	float* const qg = qcvm->globals;
	qc::dw_misc_crystal (game::self ());
	QCPP_DONEG ();
}
void dw_fade_think ()
{
	float* const qg = qcvm->globals;
	qc::dw_fade_think (game::self ());
	QCPP_DONEG ();
}
void dw_fade_use ()
{
	float* const qg = qcvm->globals;
	qc::dw_fade_use (game::self ());
	QCPP_DONEG ();
}
void dw_func_fade ()
{
	float* const qg = qcvm->globals;
	qc::dw_func_fade (game::self ());
	QCPP_DONEG ();
}
void dw_storycam_page ()
{
	float* const qg = qcvm->globals;
	qc::dw_storycam_page ();
	QCPP_DONEG ();
}
void dw_storycam_use ()
{
	float* const qg = qcvm->globals;
	qc::dw_storycam_use ();
	QCPP_DONEG ();
}
void dw_info_storycamera ()
{
	float* const qg = qcvm->globals;
	qc::dw_info_storycamera (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
