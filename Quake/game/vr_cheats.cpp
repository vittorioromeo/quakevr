// vr_cheats.cpp -- the game code of QuakeC's vr_cheats.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_smallgibs.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_cheats.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Cheat_TogglePowerup = 4033;
constexpr int VR_Cheat_HealthArmor = 4034;
constexpr int VR_Cheat_Die = 4035;
constexpr int VR_Cheat_FillClip = 4036;
constexpr int VR_Cheat_AmmoFrame = 4037;
constexpr int VR_Scene_IsRuntimeProp = 4038;
constexpr int VR_Scene_Kind = 4039;
constexpr int VR_Scene_Remove = 4040;
constexpr int VR_Scene_Clean = 4041;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm before {58775}; // " before"
constexpr game::StrImm bodyque {57280}; // "bodyque"
constexpr game::StrImm cleared {58773}; // "cleared"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fountains_g_corpses_g_props_made {58776}; // "fountains %g, corpses %g, props made since the map loaded..."
constexpr game::StrImm full_health_and_red_armour_nl {58771}; // "Full health and red armour\n"
constexpr game::StrImm g_held_in_a_hand_kept {58778}; // ", %g held in a hand kept"
constexpr game::StrImm off_nl {58768}; // " OFF\n"
constexpr game::StrImm on_nl {58770}; // " ON\n"
constexpr game::StrImm progs_backpack_mdl {54033}; // "progs/backpack.mdl"
constexpr game::StrImm scene_g_removed_s_nl {58777}; // "scene: %g removed%s\n"
constexpr game::StrImm scene_s_gibs_g_heads_g {58774}; // "scene%s: gibs %g (heads %g), limbs %g, small gibs %g (bra..."
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_burn {55234}; // "vr_burn"
constexpr game::StrImm vr_chain {53485}; // "vr_chain"
constexpr game::StrImm vr_crate_piece {55119}; // "vr_crate_piece"
constexpr game::StrImm vr_decap_fountain {51828}; // "vr_decap_fountain"
constexpr game::StrImm vr_limb {57281}; // "vr_limb"
constexpr game::StrImm vr_limb_fountain {57848}; // "vr_limb_fountain"
constexpr game::StrImm vr_rope {53486}; // "vr_rope"
constexpr game::StrImm vr_smallgib {55205}; // "vr_smallgib"
constexpr game::StrImm vr_wornpack {58772}; // "vr_wornpack"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_cheats.qc:9
void VR_Cheat_TogglePowerup (Ent self, int xFinished, int xTime, float xIid, game::Str xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Cheat_TogglePowerup);
	if (G->deathmatch != 0.0f)
	{
		return;
	}
	if (QCPP_LOADF (self, xFinished) > G->time)
	{
		QSETF (self, xFinished, 273373, G->time - 0.100000001f);
		QSETF (self, xTime, 273376, G->time + 10.0f);
		qc::sprint (self, xName);
		qc::sprint (self, qstr::off_nl);
		return;
	}
	QSETF (self, xTime, 273385, 1.0f);
	QSETF (self, xFinished, 273388, G->time + 3600.0f);
	qc::VR_ItemUtil_EntAddItem (self, xIid);
	qc::sprint (self, xName);
	qc::sprint (self, qstr::on_nl);
}

// vr_cheats.qc:31
void VR_Cheat_HealthArmor (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Cheat_HealthArmor);
	if (G->deathmatch != 0.0f)
	{
		return;
	}
	self.set (&qfields::health, qbi::max_ (self->health, 100.0f));
	self.set (&qfields::armortype, 0.800000012f);
	self.set (&qfields::armorvalue, 200.0f);
	qc::VR_ItemUtil_EntDelItem (self, qk::IID_ARMOR1);
	qc::VR_ItemUtil_EntDelItem (self, qk::IID_ARMOR2);
	qc::VR_ItemUtil_EntAddItem (self, qk::IID_ARMOR3);
	qc::sprint (self, qstr::full_health_and_red_armour_nl);
}

// vr_cheats.qc:50
void VR_Cheat_Die (float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Cheat_Die);
	if (G->deathmatch || (G->deathmatch != 0.0f) || (E (G->self)->health <= 0.0f))
	{
		return;
	}
	game::self ().set (&qfields::armorvalue, 0.0f);
	game::self ().set (&qfields::invincible_finished, 0.0f);
	game::self ().set (&qfields::flags, E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_GODMODE));
	if (xHow == 1.0f)
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_angle.y);
		int blow = bi::spawn ().ofs ();
		bi::setorigin (Ent (blow), E (G->self)->origin + (G->v_forward * 48.0f));
		bi::setsize (Ent (blow), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::T_Damage (G->self, Ent (blow), Ent (blow), E (G->self)->health + 5.0f);
		bi::remove (Ent (blow));
		return;
	}
	qc::T_Damage (G->self, G->world, G->world, E (G->self)->health + (xHow == 2.0f ? 60.0f : 5.0f));
}

// vr_cheats.qc:75
void VR_Cheat_FillClip (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Cheat_FillClip);
	if (!qc::VRIsWeaponReloadingEnabledFor (self, self, xHand) || qc::VRIsAmmolessWeapon (self, xHand))
	{
		return;
	}
	// (AD support: the Widowmaker's tube)
	float size = qc::VR_ClipSizeIn (self, xHand);
	if (size > 0.0f && qc::VRGetWeaponClip (self, xHand) < size)
	{
		qc::VRSetWeaponClip (self, xHand, size);
	}
}

// vr_cheats.qc:88
void VR_Cheat_AmmoFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Cheat_AmmoFrame);
	if (G->deathmatch || (G->deathmatch != 0.0f) || !qbi::cvar_hget (G->cvarh_vr_cheat_ammo))
	{
		return;
	}
	float before = ((self->ammo_shells + self->ammo_nails) + self->ammo_rockets) + self->ammo_cells;
	self.set (&qfields::ammo_shells, qbi::max_ (self->ammo_shells, 100.0f));
	self.set (&qfields::ammo_nails, qbi::max_ (self->ammo_nails, 200.0f));
	self.set (&qfields::ammo_rockets, qbi::max_ (self->ammo_rockets, 100.0f));
	self.set (&qfields::ammo_cells, qbi::max_ (self->ammo_cells, 200.0f));
	if (qc::VR_Pack_AmmoAvailable (qk::AID_LAVA_NAILS) != 0.0f)
	{
		self.set (&qfields::ammo_lava_nails, qbi::max_ (self->ammo_lava_nails, 200.0f));
	}
	self.set (&qfields::ammo_multi_rockets, qbi::max_ (self->ammo_multi_rockets, 100.0f));
	if (qc::VR_Pack_AmmoAvailable (qk::AID_PLASMA) != 0.0f)
	{
		self.set (&qfields::ammo_plasma, qbi::max_ (self->ammo_plasma, 100.0f));
	}
	qc::VR_Cheat_FillClip (self, qk::cVR_MainHand);
	qc::VR_Cheat_FillClip (self, qk::cVR_OffHand);
	if ((((self->ammo_shells + self->ammo_nails) + self->ammo_rockets) + self->ammo_cells) != before)
	{
		qc::updateAmmoCounters (self);
	}
}

// vr_cheats.qc:125
float VR_Scene_IsRuntimeProp (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Scene_IsRuntimeProp);
	if ((QCPP_SEQ (E (e)->classname, qstr::vr_rope) || QCPP_SEQ (E (e)->classname, qstr::vr_chain)) &&
	    (E (e)->vr_born > qk::VR_SCENE_LOADED))
	{
		// (a climbable rope the toolgun made: no model, drawn by the engine; vr_ropes.qc)
		return 1.0f;
	}
	if ((E (e)->vr_born <= qk::VR_SCENE_LOADED) || QCPP_SNOT (E (e)->model))
	{
		return 0.0f;
	}
	// if((e.flags & (FL_MONSTER | FL_CLIENT)) || e.solid == SOLID_BSP)
	int t0 = QI ((float)((int)E (e)->flags & (int)40.0f));
	if (QF (t0) || (QF (t0) != 0.0f) || (E (e)->solid == qk::SOLID_BSP))
	{
		return 0.0f;
	}
	if ((E (e)->movetype == qk::MOVETYPE_FLYMISSILE) || (E (e)->movetype == qk::MOVETYPE_PUSH) ||
	    (E (e)->movetype == qk::MOVETYPE_NOCLIP))
	{
		return 0.0f;
	}
	// if(e.classname == "vr_wornpack" && e.vr_wp_state != VR_WP_STATE_OFF)
	if (QCPP_SEQ (E (e)->classname, qstr::vr_wornpack) && (E (e)->vr_wp_state != 3.0f))
	{
		// (a pack on a wearer's back, living or dead: part of it, gone with it)
		return 0.0f;
	}
	t0 = QI (E (e)->vr_rigid);
	int t1 = QI ((QF (t0) != 0.0f) || QCPP_SEQ (E (e)->classname, qstr::thrown_weapon));
	if (QF (t0) || QF (t1) || QCPP_SEQ (E (e)->classname, qstr::vr_crate_piece) ||
	    QCPP_SEQ (E (e)->model, qstr::progs_backpack_mdl))
	{
		return 1.0f;
	}
	return (E (e)->movetype == qk::MOVETYPE_TOSS) || (E (e)->movetype == qk::MOVETYPE_BOUNCE);
}

// vr_cheats.qc:155
float VR_Scene_Kind (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Scene_Kind);
	if ((float)((int)E (e)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		return 0.0f;
	}
	if (QCPP_SEQ (E (e)->classname, qstr::vr_burn))
	{
		return qk::VR_SCENE_FIRES;
	}
	if (QCPP_SEQ (E (e)->classname, qstr::vr_limb_fountain) || QCPP_SEQ (E (e)->classname, qstr::vr_decap_fountain))
	{
		if ((float)((int)E (E (e)->owner)->flags & (int)qk::FL_MONSTER) && (E (E (e)->owner)->health <= 0.0f))
		{
			// return VR_SCENE_GIBS | VR_SCENE_CORPSES;
			return 3.0f;
		}
		return qk::VR_SCENE_GIBS;
	}
	float t0 = E (e)->vr_gib;
	if (t0 || (t0 != 0.0f) || QCPP_SEQ (E (e)->classname, qstr::vr_smallgib) || QCPP_SEQ (E (e)->classname, qstr::vr_limb))
	{
		return qk::VR_SCENE_GIBS;
	}
	if ((float)((int)E (e)->flags & (int)qk::FL_MONSTER) && (E (e)->health <= 0.0f))
	{
		return qk::VR_SCENE_CORPSES;
	}
	if (QCPP_SEQ (E (e)->classname, qstr::bodyque) && E (e)->modelindex)
	{
		return qk::VR_SCENE_CORPSES;
	}
	if (qc::VR_Scene_IsRuntimeProp (e) != 0.0f)
	{
		return qk::VR_SCENE_PROPS;
	}
	return 0.0f;
}

// vr_cheats.qc:195
void VR_Scene_Remove (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Scene_Remove);
	if (QCPP_SEQ (E (e)->classname, qstr::vr_burn))
	{
		qc::VR_Burn_Out (e, qstr::cleared);
		return;
	}
	if (E (e)->burn_fire)
	{
		qc::VR_Burn_Out (E (e)->burn_fire, qstr::cleared);
	}
	qc::VR_Head_StopFlies (e);
	if (QCPP_SEQ (E (e)->classname, qstr::vr_smallgib))
	{
		qc::VR_SmallGib_Remove (e);
		return;
	}
	if (QCPP_SEQ (E (e)->classname, qstr::bodyque))
	{
		e.set (&qfields::model, G->string_null);
		e.set (&qfields::modelindex, 0.0f);
		e.set (&qfields::frame, 0.0f);
		return;
	}
	qc::VR_AD_RemoveAttachments (e);
	// (an armed one's worn pack, weapons and back tanks with it: vr_wornpack.qc)
	qc::VR_AG_RemoveWith (e);
	e.set (&qfields::nextthink2, 0.0f);
	bi::remove (e);
}

// vr_cheats.qc:227
void VR_Scene_Clean (Ent self, float xWhat, float xCountOnly)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Scene_Clean);
	float t0;
	int ternary_77515;
	float gibs = 0.0f;
	float heads = 0.0f;
	float limbs = 0.0f;
	float sgibs = 0.0f;
	float brains = 0.0f;
	float fountains = 0.0f;
	float corpses = 0.0f;
	float props = 0.0f;
	float fires = 0.0f;
	float held = 0.0f;
	float removed = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		float kind = qc::VR_Scene_Kind (Ent (e));
		if (kind != 0.0f)
		{
			if ((float)((int)kind & (int)qk::VR_SCENE_FIRES) != 0.0f)
			{
				fires = fires + 1.0f;
				// else if((kind & VR_SCENE_CORPSES) && !(kind & VR_SCENE_GIBS)) { corpses++; }
			}
			else
			{
				if ((float)((int)kind & (int)qk::VR_SCENE_CORPSES) && !(float)((int)kind & 1))
				{
					corpses = corpses + 1.0f;
				}
				else if (QCPP_SEQ (E (e)->classname, qstr::vr_smallgib))
				{
					sgibs = sgibs + 1.0f;
					if (E (e)->vr_sgib_brain != 0.0f)
					{
						brains = brains + 1.0f;
					}
				}
				else if (QCPP_SEQ (E (e)->classname, qstr::vr_limb))
				{
					limbs = limbs + 1.0f;
				}
				else
				{
					t0 = (float)((int)kind & (int)qk::VR_SCENE_GIBS);
					float t1 = t0 != 0.0f;
					if (QI (t1))
					{
						t1 = QCPP_SNE (E (e)->classname, qstr::vr_limb_fountain);
					}
					if (t0 && t1 && QCPP_SNE (E (e)->classname, qstr::vr_decap_fountain))
					{
						gibs = gibs + 1.0f;
						if (E (e)->vr_was_monster || E (e)->vr_flies)
						{
							heads = heads + 1.0f;
						}
						// else if(kind & VR_SCENE_GIBS) { fountains++; }
					}
					else if ((float)((int)kind & 1) != 0.0f)
					{
						fountains = fountains + 1.0f;
					}
					else
					{
						props = props + 1.0f;
					}
				}
			}
			if ((!xCountOnly) && (float)((int)kind & (int)xWhat))
			{
				if (E (e)->carry_player != G->world)
				{
					held = held + 1.0f;
				}
				else
				{
					qc::VR_Scene_Remove (Ent (e));
					removed = removed + 1.0f;
					// (after the removal: it may free other entities; nextent skips them)
				}
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	bi::sprintf (qstr::scene_s_gibs_g_heads_g,
	             xCountOnly != 0.0f ? qstr::empty.id () : qstr::before.id (),
	             gibs,
	             heads,
	             limbs,
	             sgibs,
	             brains);
	qc::sprint (self, game::Str (QI (F (OFS_RETURN))));
	bi::sprintf (qstr::fountains_g_corpses_g_props_made, fountains, corpses, props, fires);
	qc::sprint (self, game::Str (QI (F (OFS_RETURN))));
	if (!QI (xCountOnly))
	{
		if (held != 0.0f)
		{
			t0 = bi::sprintf (qstr::g_held_in_a_hand_kept, held).bits ();
			ternary_77515 = QI (t0);
		}
		else
		{
			ternary_77515 = qstr::empty.id ();
		}
		bi::sprintf (qstr::scene_g_removed_s_nl, removed, ternary_77515);
		qc::sprint (self, game::Str (QI (F (OFS_RETURN))));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
