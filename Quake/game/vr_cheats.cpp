// vr_cheats.cpp -- the game code of QuakeC's vr_cheats.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// return;
		return;
	}
	// if(self.xFinished > time)
	if (QCPP_LOADF (self, xFinished) > G->time)
	{
		// self.xFinished = time - 0.1;
		QSETF (self, xFinished, 273373, G->time - 0.100000001f);
		// self.xTime = time + 10;
		QSETF (self, xTime, 273376, G->time + 10.0f);
		// sprint(self, xName);
		qc::sprint (self, xName);
		// sprint(self, " OFF\n");
		qc::sprint (self, qstr::off_nl);
		// return;
		return;
	}
	// self.xTime = 1;
	QSETF (self, xTime, 273385, 1.0f);
	// self.xFinished = time + 3600;
	QSETF (self, xFinished, 273388, G->time + 3600.0f);
	// VR_ItemUtil_EntAddItem(self, xIid);
	qc::VR_ItemUtil_EntAddItem (self, xIid);
	// sprint(self, xName);
	qc::sprint (self, xName);
	// sprint(self, " ON\n");
	qc::sprint (self, qstr::on_nl);
	// };
}

// vr_cheats.qc:31
void VR_Cheat_HealthArmor (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Cheat_HealthArmor);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// return;
		return;
	}
	// self.health = max(self.health, 100);
	self.set (&qfields::health, qbi::max_ (self->health, 100.0f));
	// self.armortype = 0.8;
	self.set (&qfields::armortype, 0.800000012f);
	// self.armorvalue = 200;
	self.set (&qfields::armorvalue, 200.0f);
	// VR_ItemUtil_EntDelItem(self, IID_ARMOR1);
	qc::VR_ItemUtil_EntDelItem (self, G->TRUE_);
	// VR_ItemUtil_EntDelItem(self, IID_ARMOR2);
	qc::VR_ItemUtil_EntDelItem (self, G->VR_ATT_DAGGER_);
	// VR_ItemUtil_EntAddItem(self, IID_ARMOR3);
	qc::VR_ItemUtil_EntAddItem (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// sprint(self, "Full health and red armour\n");
	qc::sprint (self, qstr::full_health_and_red_armour_nl);
	// };
}

// vr_cheats.qc:50
void VR_Cheat_Die (float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Cheat_Die);
	float ternary, t0;
	int blow;
	// if(deathmatch || self.health <= 0)
	t0 = G->deathmatch != 0.0f;
	if (!QI (t0))
	{
		t0 = E (G->self)->health <= 0.0f;
	}
	if (G->deathmatch || t0)
	{
		// return;
		return;
	}
	// self.armorvalue = 0;
	game::self ().set (&qfields::armorvalue, 0.0f);
	// self.invincible_finished = 0;
	game::self ().set (&qfields::invincible_finished, 0.0f);
	// self.flags = self.flags - (self.flags & FL_GODMODE);
	t0 = E (G->self)->flags - (float)((int)E (G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	game::self ().set (&qfields::flags, t0);
	// if(xHow == 1)
	if (xHow == 1.0f)
	{
		// makevectors('0 1 0' * self.v_angle_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_angle.y);
		// entity blow = spawn();
		blow = bi::spawn ().ofs ();
		// setorigin(blow, self.origin + v_forward * 48);
		bi::setorigin (Ent (blow), E (G->self)->origin + (G->v_forward * 48.0f));
		// setsize(blow, '0 0 0', '0 0 0');
		bi::setsize (Ent (blow), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		// T_Damage(self, blow, blow, self.health + 5);
		qc::T_Damage (G->self, Ent (blow), Ent (blow), E (G->self)->health + 5.0f);
		// remove(blow);
		bi::remove (Ent (blow));
		// return;
		return;
	}
	// T_Damage(self, world, world, self.health + (xHow == 2 ? 60 : 5));
	t0 = E (G->self)->health;
	if (xHow == 2.0f)
	{
		ternary = 60.0f;
	}
	else
	{
		ternary = 5.0f;
	}
	qc::T_Damage (G->self, G->world, G->world, t0 + ternary);
	// };
}

// vr_cheats.qc:75
void VR_Cheat_FillClip (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Cheat_FillClip);
	float size;
	// if(!VRIsWeaponReloadingEnabledFor(self, xHand) || VRIsAmmolessWeapon(xHand))
	if (!qc::VRIsWeaponReloadingEnabledFor (self, self, xHand) || qc::VRIsAmmolessWeapon (self, xHand))
	{
		// return;
		return;
	}
	// float size = VR_ClipSizeIn(self, xHand); // (AD support: the Widowmaker's tube)
	size = qc::VR_ClipSizeIn (self, xHand);
	// if(size > 0 && VRGetWeaponClip(xHand) < size)
	if (size > 0.0f && qc::VRGetWeaponClip (self, xHand) < size)
	{
		// VRSetWeaponClip(xHand, size);
		qc::VRSetWeaponClip (self, xHand, size);
	}
	// };
}

// vr_cheats.qc:88
void VR_Cheat_AmmoFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Cheat_AmmoFrame);
	float before, t0;
	// if(deathmatch || !cvar_hget(cvarh_vr_cheat_ammo))
	t0 = G->deathmatch != 0.0f;
	if (!QI (t0))
	{
		t0 = !qbi::cvar_hget (G->cvarh_vr_cheat_ammo);
	}
	if (G->deathmatch || t0)
	{
		// return;
		return;
	}
	// float before = self.ammo_shells + self.ammo_nails + self.ammo_rockets + self.ammo_cells;
	t0 = self->ammo_shells + self->ammo_nails;
	t0 = t0 + self->ammo_rockets;
	before = t0 + self->ammo_cells;
	// self.ammo_shells = max(self.ammo_shells, 100);
	self.set (&qfields::ammo_shells, qbi::max_ (self->ammo_shells, 100.0f));
	// self.ammo_nails = max(self.ammo_nails, 200);
	self.set (&qfields::ammo_nails, qbi::max_ (self->ammo_nails, 200.0f));
	// self.ammo_rockets = max(self.ammo_rockets, 100);
	self.set (&qfields::ammo_rockets, qbi::max_ (self->ammo_rockets, 100.0f));
	// self.ammo_cells = max(self.ammo_cells, 200);
	self.set (&qfields::ammo_cells, qbi::max_ (self->ammo_cells, 200.0f));
	// if(VR_Pack_AmmoAvailable(AID_LAVA_NAILS)) { self.ammo_lava_nails = max(self.ammo_lava_nails, 200); }
	t0 = qc::VR_Pack_AmmoAvailable (G->AID_LAVA_NAILS_) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ammo_lava_nails, qbi::max_ (self->ammo_lava_nails, 200.0f));
	}
	// self.ammo_multi_rockets = max(self.ammo_multi_rockets, 100);
	self.set (&qfields::ammo_multi_rockets, qbi::max_ (self->ammo_multi_rockets, 100.0f));
	// if(VR_Pack_AmmoAvailable(AID_PLASMA)) { self.ammo_plasma = max(self.ammo_plasma, 100); }
	t0 = qc::VR_Pack_AmmoAvailable (G->AID_PLASMA_) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ammo_plasma, qbi::max_ (self->ammo_plasma, 100.0f));
	}
	// VR_Cheat_FillClip(cVR_MainHand);
	qc::VR_Cheat_FillClip (self, G->TRUE_);
	// VR_Cheat_FillClip(cVR_OffHand);
	qc::VR_Cheat_FillClip (self, G->cVR_OffHand);
	// if(self.ammo_shells + self.ammo_nails + self.ammo_rockets + self.ammo_cells != before)
	t0 = self->ammo_shells + self->ammo_nails;
	t0 = t0 + self->ammo_rockets;
	if ((t0 + self->ammo_cells) != before)
	{
		// updateAmmoCounters();
		qc::updateAmmoCounters (self);
	}
	// };
}

// vr_cheats.qc:125
float VR_Scene_IsRuntimeProp (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Scene_IsRuntimeProp);
	int t1 = I (83987); // (read before written on a path: the VM's slot)
	int t0;
	// if((e.classname == "vr_rope" || e.classname == "vr_chain") && e.vr_born > VR_SCENE_LOADED)
	t0 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_rope));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_chain));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (t0)
	{
		t1 = QI (E (e)->vr_born > G->VR_MELEE_GUN_LAND_);
	}
	if (QF (t0) && QF (t1))
	{
		// return TRUE; // (a climbable rope the toolgun made: no model, drawn by the engine; vr_ropes.qc)
		return G->TRUE_;
	}
	// if(e.vr_born <= VR_SCENE_LOADED || !e.model)
	t0 = QI (E (e)->vr_born <= G->VR_MELEE_GUN_LAND_);
	if (!t0)
	{
		t1 = QI (QCPP_SNOT (E (e)->model));
	}
	if (QF (t0) || QF (t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// if((e.flags & (FL_MONSTER | FL_CLIENT)) || e.solid == SOLID_BSP)
	t0 = QI ((float)((int)E (e)->flags & (int)40.0f));
	t1 = QI (QF (t0) != 0.0f);
	if (!t1)
	{
		t1 = QI (E (e)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (QF (t0) || QF (t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(e.movetype == MOVETYPE_FLYMISSILE || e.movetype == MOVETYPE_PUSH || e.movetype == MOVETYPE_NOCLIP)
	t0 = QI (E (e)->movetype == G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	if (!t0)
	{
		t1 = QI (E (e)->movetype == G->AID_PLASMA_);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (e)->movetype == G->FL_CLIENT_);
	}
	if (QF (t0) || QF (t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(e.classname == "vr_wornpack" && e.vr_wp_state != VR_WP_STATE_OFF)
	t0 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_wornpack));
	if (t0)
	{
		t1 = QI (E (e)->vr_wp_state != 3.0f);
	}
	if (QF (t0) && QF (t1))
	{
		// return FALSE; // (a pack on a wearer's back, living or dead: part of it, gone with it)
		return 0.0f;
	}
	// if(e.vr_rigid || e.classname == "thrown_weapon" || e.classname == "vr_crate_piece" || e.model == "progs/backpack.mdl")
	t0 = QI (E (e)->vr_rigid);
	t1 = QI (QF (t0) != 0.0f);
	if (!t1)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::thrown_weapon));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_crate_piece));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (e)->model, qstr::progs_backpack_mdl));
	}
	if (QF (t0) || QF (t1))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return e.movetype == MOVETYPE_TOSS || e.movetype == MOVETYPE_BOUNCE;
	t0 = QI (E (e)->movetype == G->QVR_HS_RIGHT_HIP_HOLSTER_);
	if (!t0)
	{
		t1 = QI (E (e)->movetype == G->MOVETYPE_BOUNCE_);
	}
	return QF (t0) || QF (t1);
}

// vr_cheats.qc:155
float VR_Scene_Kind (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Scene_Kind);
	float t0;
	int t1 = I (83987); // (read before written on a path: the VM's slot)
	// if(e.flags & FL_CLIENT)
	if ((float)((int)E (e)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// if(e.classname == "vr_burn")
	if (QCPP_SEQ (E (e)->classname, qstr::vr_burn))
	{
		// return VR_SCENE_FIRES;
		return G->FL_CLIENT_;
	}
	// if(e.classname == "vr_limb_fountain" || e.classname == "vr_decap_fountain")
	t0 = QCPP_SEQ (E (e)->classname, qstr::vr_limb_fountain);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_decap_fountain));
	}
	if (t0 || QF (t1))
	{
		// if((e.owner.flags & FL_MONSTER) && e.owner.health <= 0)
		t0 = (float)((int)E (E (e)->owner)->flags & (int)G->FL_MONSTER_);
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (E (E (e)->owner)->health <= 0.0f);
		}
		if (t0 && QF (t1))
		{
			// return VR_SCENE_GIBS | VR_SCENE_CORPSES;
			return 3.0f;
		}
		// return VR_SCENE_GIBS;
		return G->TRUE_;
	}
	// if(e.vr_gib || e.classname == "vr_smallgib" || e.classname == "vr_limb")
	t0 = E (e)->vr_gib;
	t1 = QI (t0 != 0.0f);
	if (!t1)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_smallgib));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_limb));
	}
	if (t0 || QF (t1))
	{
		// return VR_SCENE_GIBS;
		return G->TRUE_;
	}
	// if((e.flags & FL_MONSTER) && e.health <= 0)
	t0 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
	t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI (E (e)->health <= 0.0f);
	}
	if (t0 && QF (t1))
	{
		// return VR_SCENE_CORPSES;
		return G->VR_ATT_DAGGER_;
	}
	// if(e.classname == "bodyque" && e.modelindex)
	if (QCPP_SEQ (E (e)->classname, qstr::bodyque) && E (e)->modelindex)
	{
		// return VR_SCENE_CORPSES;
		return G->VR_ATT_DAGGER_;
	}
	// if(VR_Scene_IsRuntimeProp(e))
	t0 = qc::VR_Scene_IsRuntimeProp (e) != 0.0f;
	if (QI (t0))
	{
		// return VR_SCENE_PROPS;
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// return 0;
	return 0.0f;
}

// vr_cheats.qc:195
void VR_Scene_Remove (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Scene_Remove);
	// if(e.classname == "vr_burn")
	if (QCPP_SEQ (E (e)->classname, qstr::vr_burn))
	{
		// VR_Burn_Out(e, "cleared");
		qc::VR_Burn_Out (e, qstr::cleared);
		// return;
		return;
	}
	// if(e.burn_fire)
	if (E (e)->burn_fire)
	{
		// VR_Burn_Out(e.burn_fire, "cleared");
		qc::VR_Burn_Out (E (e)->burn_fire, qstr::cleared);
	}
	// VR_Head_StopFlies(e);
	qc::VR_Head_StopFlies (e);
	// if(e.classname == "vr_smallgib")
	if (QCPP_SEQ (E (e)->classname, qstr::vr_smallgib))
	{
		// VR_SmallGib_Remove(e);
		qc::VR_SmallGib_Remove (e);
		// return;
		return;
	}
	// if(e.classname == "bodyque")
	if (QCPP_SEQ (E (e)->classname, qstr::bodyque))
	{
		// e.model = string_null;
		e.set (&qfields::model, G->string_null);
		// e.modelindex = 0;
		e.set (&qfields::modelindex, 0.0f);
		// e.frame = 0;
		e.set (&qfields::frame, 0.0f);
		// return;
		return;
	}
	// VR_AD_RemoveAttachments(e);
	qc::VR_AD_RemoveAttachments (e);
	// VR_AG_RemoveWith(e); // (an armed one's worn pack, weapons and back tanks with it: vr_wornpack.qc)
	qc::VR_AG_RemoveWith (e);
	// e.nextthink2 = 0;
	e.set (&qfields::nextthink2, 0.0f);
	// remove(e);
	bi::remove (e);
	// };
}

// vr_cheats.qc:227
void VR_Scene_Clean (Ent self, float xWhat, float xCountOnly)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Scene_Clean);
	float gibs, heads, limbs, sgibs, brains, fountains, corpses, props, fires, held, removed, kind, t0, t1;
	int e, ternary, ternary_77515;
	// float gibs = 0, heads = 0, limbs = 0, sgibs = 0, brains = 0, fountains = 0, corpses = 0, props = 0;
	gibs = 0.0f;
	heads = 0.0f;
	limbs = 0.0f;
	sgibs = 0.0f;
	brains = 0.0f;
	fountains = 0.0f;
	corpses = 0.0f;
	props = 0.0f;
	// float fires = 0, held = 0, removed = 0;
	fires = 0.0f;
	held = 0.0f;
	removed = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// float kind = VR_Scene_Kind(e);
		kind = qc::VR_Scene_Kind (Ent (e));
		// if(kind)
		if (kind != 0.0f)
		{
			// if(kind & VR_SCENE_FIRES)        { fires++; }
			if ((float)((int)kind & (int)G->FL_CLIENT_) != 0.0f)
			{
				fires = fires + 1.0f;
				// else if((kind & VR_SCENE_CORPSES) && !(kind & VR_SCENE_GIBS)) { corpses++; }
			}
			else
			{
				t0 = (float)((int)kind & (int)G->VR_ATT_DAGGER_);
				t1 = t0 != 0.0f;
				if (QI (t1))
				{
					t1 = !(float)((int)kind & (int)G->TRUE_);
				}
				if (t0 && t1)
				{
					corpses = corpses + 1.0f;
					// else if(e.classname == "vr_smallgib") { sgibs++; if(e.vr_sgib_brain) { brains++; } }
				}
				else if (QCPP_SEQ (E (e)->classname, qstr::vr_smallgib))
				{
					sgibs = sgibs + 1.0f;
					if (E (e)->vr_sgib_brain != 0.0f)
					{
						brains = brains + 1.0f;
					}
					// else if(e.classname == "vr_limb") { limbs++; }
				}
				else if (QCPP_SEQ (E (e)->classname, qstr::vr_limb))
				{
					limbs = limbs + 1.0f;
					// else if((kind & VR_SCENE_GIBS) && e.classname != "vr_limb_fountain" && e.classname != "vr_decap_fountain")
				}
				else
				{
					t0 = (float)((int)kind & (int)G->TRUE_);
					t1 = t0 != 0.0f;
					if (QI (t1))
					{
						t1 = QCPP_SNE (E (e)->classname, qstr::vr_limb_fountain);
					}
					t0 = t0 && t1;
					if (QI (t0))
					{
						t1 = QCPP_SNE (E (e)->classname, qstr::vr_decap_fountain);
					}
					if (t0 && t1)
					{
						// gibs++;
						gibs = gibs + 1.0f;
						// if(e.vr_was_monster || e.vr_flies) { heads++; }
						t0 = E (e)->vr_was_monster;
						if (t0 || E (e)->vr_flies)
						{
							heads = heads + 1.0f;
						}
						// else if(kind & VR_SCENE_GIBS) { fountains++; }
					}
					else if ((float)((int)kind & (int)G->TRUE_) != 0.0f)
					{
						fountains = fountains + 1.0f;
						// else                             { props++; }
					}
					else
					{
						props = props + 1.0f;
						// if(!xCountOnly && (kind & xWhat))
					}
				}
			}
			if ((!xCountOnly) && (float)((int)kind & (int)xWhat))
			{
				// if(e.carry_player != world)
				if (E (e)->carry_player != G->world)
				{
					// held++;
					held = held + 1.0f;
					// else
					// VR_Scene_Remove(e);
				}
				else
				{
					qc::VR_Scene_Remove (Ent (e));
					// removed++;
					removed = removed + 1.0f;
					// e = nextent(e); // (after the removal: it may free other entities; nextent skips them)
				}
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// sprint(self, sprintf("scene%s: gibs %g (heads %g), limbs %g, small gibs %g (brains %g), ", xCountOnly ? "" : " before",
	if (xCountOnly != 0.0f)
	{
		ternary = qstr::empty.id ();
	}
	else
	{
		ternary = qstr::before.id ();
		// gibs, heads, limbs, sgibs, brains));
	}
	bi::sprintf (qstr::scene_s_gibs_g_heads_g, ternary, gibs, heads, limbs, sgibs, brains);
	qc::sprint (self, game::Str (QI (F (OFS_RETURN))));
	// props, fires));
	bi::sprintf (qstr::fountains_g_corpses_g_props_made, fountains, corpses, props, fires);
	qc::sprint (self, game::Str (QI (F (OFS_RETURN))));
	// if(!xCountOnly)
	if (!QI (xCountOnly))
	{
		// sprint(self, sprintf("scene: %g removed%s\n", removed, held ? sprintf(", %g held in a hand kept", held) : ""));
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
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Cheat_TogglePowerup ()
{
	float* const qg = qcvm->globals;
	qc::VR_Cheat_TogglePowerup (game::self (), I (OFS_PARM0), I (OFS_PARM1), F (OFS_PARM2), game::Str (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_Cheat_HealthArmor ()
{
	float* const qg = qcvm->globals;
	qc::VR_Cheat_HealthArmor (game::self ());
	QCPP_DONEG ();
}
void VR_Cheat_Die ()
{
	float* const qg = qcvm->globals;
	qc::VR_Cheat_Die (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Cheat_FillClip ()
{
	float* const qg = qcvm->globals;
	qc::VR_Cheat_FillClip (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Cheat_AmmoFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Cheat_AmmoFrame (game::self ());
	QCPP_DONEG ();
}
void VR_Scene_IsRuntimeProp ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Scene_IsRuntimeProp (Ent (I (OFS_PARM0)));
}
void VR_Scene_Kind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Scene_Kind (Ent (I (OFS_PARM0)));
}
void VR_Scene_Remove ()
{
	float* const qg = qcvm->globals;
	qc::VR_Scene_Remove (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Scene_Clean ()
{
	float* const qg = qcvm->globals;
	qc::VR_Scene_Clean (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
} // namespace qct
