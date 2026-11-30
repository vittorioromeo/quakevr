// items.cpp -- the game code of QuakeC's items.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/items.h"
#include "decls/dwell.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/rogue.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_arena.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "decls/vr_run.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int model = 29;
constexpr int solid = 9;
constexpr int vr_ammobox_rolls = 1084;
constexpr int classname = 28;
constexpr int origin_z = 12;
constexpr int movetype = 8;
constexpr int mdl = 496;
constexpr int flags = 76;
constexpr int velocity = 16;
constexpr int message = 99;
constexpr int th_die = 468;
constexpr int handtouch = 120;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int think2 = 122;
constexpr int nextthink2 = 123;
constexpr int health = 48;
constexpr int noise = 101;
constexpr int healamount = 1085;
constexpr int healtype = 1086;
constexpr int wait = 511;
constexpr int owner = 95;
constexpr int armortype = 81;
constexpr int armorvalue = 82;
constexpr int carry_player = 1096;
constexpr int carry_2h = 1102;
constexpr int angles = 19;
constexpr int avelocity = 22;
constexpr int vr_spin = 351;
constexpr int throwhit = 612;
constexpr int vr_rigid = 348;
constexpr int rad_time = 487;
constexpr int vr_wear_hover = 1089;
constexpr int angles_y = 20;
constexpr int vr_pickup_obj = 1087;
constexpr int model_scale_origin = 113;
constexpr int model_offset = 116;
constexpr int vr_wear_floats = 1090;
constexpr int oldorigin = 13;
constexpr int mangle = 497;
constexpr int touch = 42;
constexpr int vr_wearable = 1088;
constexpr int skin = 31;
constexpr int ammo_shells = 54;
constexpr int ammo_nails = 55;
constexpr int ammo_rockets = 56;
constexpr int ammo_cells = 57;
constexpr int ammo_lava_nails = 2787;
constexpr int ammo_multi_rockets = 2788;
constexpr int ammo_plasma = 2789;
constexpr int vr_pickup_spin = 354;
constexpr int vr_pickup_mid = 1092;
constexpr int weapon = 50;
constexpr int vr_itemId = 119;
constexpr int netname = 74;
constexpr int vr_pickup_sparkle = 1091;
constexpr int aflag = 517;
constexpr int radsuit_finished = 480;
constexpr int lavasuit_time = 706;
constexpr int lavasuit_finished = 705;
constexpr int invincible_time = 481;
constexpr int invincible_finished = 477;
constexpr int invisible_time = 483;
constexpr int invisible_finished = 478;
constexpr int super_time = 485;
constexpr int super_damage_finished = 479;
constexpr int origin = 10;
constexpr int vr_monster_drop = 1152;
constexpr int velocity_z = 18;
constexpr int velocity_y = 17;
constexpr int angles_z = 21;
constexpr int vr_hum_look = 981;
constexpr int vr_spin_y = 352;
constexpr int vr_spin_z = 353;
} // namespace fld
namespace qb
{
constexpr int setorigin = 3;
constexpr int find = 17;
constexpr int modelbounds = 201;
constexpr int setsize = 5;
constexpr int droptofloor = 30;
constexpr int dprint = 22;
constexpr int vtos = 24;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
constexpr int ftos = 23;
constexpr int bprint = 21;
constexpr int makevectors = 2;
constexpr int anglemod = 283;
constexpr int modeloffsetto = 203;
constexpr int drawnbounds = 202;
constexpr int objerror = 10;
constexpr int particle2 = 67;
constexpr int fileexists = 301;
constexpr int sprintf = 65;
constexpr int precache_sound2 = 52;
constexpr int precache_model2 = 51;
constexpr int spawn = 13;
} // namespace qb
} // namespace

namespace qc
{

// items.qc:5
void VRItemPickupHaptic (int entPlayer)
{
	QCPP_ENTERF(791, 2);
	float t0;
	// if(!entPlayer.ishuman)
	if (!QI(E(entPlayer)->ishuman))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(VRIsTouchingHandFake(entPlayer))
	t0 = qc::VRIsTouchingHandFake(entPlayer) != 0.0f;
	if (QI(t0))
	{
		// VR_Haptic_Both(VR_Haptic_Pickup);
		qc::VR_Haptic_Both(G->VR_Haptic_Pickup);
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_Haptic_Pickup(VRGetTouchingHand(entPlayer));
	qc::VR_Haptic_Pickup(qc::VRGetTouchingHand(entPlayer));
	// }
	QCPP_LEAVE(); return;
}

// items.qc:21
void SUB_regen ()
{
	QCPP_ENTERF(792, 11);
	// self.model = self.mdl;        // restore original model
	QSETI(G->self, fld::model, 97548, E(G->self)->mdl);
	// self.solid = SOLID_TRIGGER;    // allow it to be touched again
	QSETF(G->self, fld::solid, 97550, G->TRUE_);
	// sound(self, CHAN_VOICE, "items/itembk2.wav", 1, ATTN_NORM);    // play respawn sound
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53877, "items/itembk2.wav"), 1.0f, G->TRUE_);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED noclass (0 0 0) (-8 -8 -8) (8 8 8)
prints a warning message when spawned
*/
// items.qc:34
void noclass ()
{
	QCPP_ENTERF(793, 2);
	// dprint("noclass spawned at");
	I(OFS_PARM0) = QSTR(53878, "noclass spawned at");
	QCPP_BUILTIN(97563, 1, 22); // dprint
	// dprint(vtos(self.origin));
	QSETV(OFS_PARM0, E(G->self)->origin);
	QCPP_BUILTIN(97565, 1, 24); // vtos
	F(OFS_PARM0) = F(OFS_RETURN);
	QCPP_BUILTIN(97567, 1, 22); // dprint
	// dprint("\n");
	I(OFS_PARM0) = QSTR(53510, "\n");
	QCPP_BUILTIN(97569, 1, 22); // dprint
	// remove(self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(97571, 1, 14); // remove
	// };
	QCPP_LEAVE(); return;
}

// items.qc:42
float IsAmmoBox (int ent)
{
	QCPP_ENTERF(794, 3);
	int t1 = I(78200); // (read before written on a path: the VM's slot)
	int t0;
	// return ent.classname == ITEM_NAME_SHELLS ||
	t0 = QI(QCPP_SEQ(E(ent)->classname, G->ITEM_NAME_SHELLS_));
	if (!t0)
	{
		// ent.classname == ITEM_NAME_SPIKES ||
		t1 = QI(QCPP_SEQ(E(ent)->classname, G->ITEM_NAME_SPIKES_));
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		// ent.classname == ITEM_NAME_ROCKETS ||
		t1 = QI(QCPP_SEQ(E(ent)->classname, G->ITEM_NAME_ROCKETS_));
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		// ent.classname == ITEM_NAME_CELLS ||
		t1 = QI(QCPP_SEQ(E(ent)->classname, G->ITEM_NAME_CELLS_));
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		// ent.classname == ITEM_NAME_LAVA_SPIKES || // (Rogue's: SpawnAmmoBoxWeaponsImpl has their rows)
		t1 = QI(QCPP_SEQ(E(ent)->classname, G->ITEM_NAME_LAVA_SPIKES_));
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		// ent.classname == ITEM_NAME_MULTI_ROCKETS ||
		t1 = QI(QCPP_SEQ(E(ent)->classname, G->ITEM_NAME_MULTI_ROCKETS_));
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		// ent.classname == ITEM_NAME_PLASMA;
		t1 = QI(QCPP_SEQ(E(ent)->classname, G->ITEM_NAME_PLASMA_));
	}
	return QRET(QF(t0) || QF(t1));
}

// items.qc:53
float ShouldDropImpl (float xFactor, float xMult)
{
	QCPP_ENTERF(795, 4);
	float chance, t0;
	// chance = (1.0 - xFactor) / xMult;
	chance = (1.0f - xFactor) / xMult;
	// if(chance < 0.0)
	if (chance < 0.0f)
	{
		// chance = 0.0;
		chance = 0.0f;
	}
	// if(chance > 1.0)
	if (chance > 1.0f)
	{
		// chance = 1.0;
		chance = 1.0f;
	}
	// return random() > chance;
	t0 = qbi::random() > chance;
	return QRET(t0);
}

// items.qc:71
float ShouldDropEnemyWpn (float xFactor)
{
	QCPP_ENTERF(796, 2);
	// return ShouldDropImpl(xFactor, cvar_hget(cvarh_vr_enemy_drops_chance_mult));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_enemy_drops_chance_mult);
	return QRET(qc::ShouldDropImpl(xFactor, F(OFS_RETURN)));
}

// items.qc:76
float ShouldDropAmmoBox (float xFactor)
{
	QCPP_ENTERF(797, 2);
	// return ShouldDropImpl(xFactor, cvar_hget(cvarh_vr_ammobox_drops_chance_mult));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_ammobox_drops_chance_mult);
	return QRET(qc::ShouldDropImpl(xFactor, F(OFS_RETURN)));
}

// items.qc:81
void SpawnAmmoBoxWeaponsImpl (int ent, int entPlayer)
{
	QCPP_ENTERF(798, 2);
	float t0;
	int t1 = I(78200); // (read before written on a path: the VM's slot)
	// if(!ShouldDropAmmoBox(0.45))
	t0 = qc::ShouldDropAmmoBox(0.449999988f);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(ent.classname == ITEM_NAME_SHELLS)
	if (QCPP_SEQ(E(ent)->classname, G->ITEM_NAME_SHELLS_))
	{
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_AXE, 0.2))
		t0 = qc::TryAmmoBoxDrop(ent, entPlayer, 2.0f, 0.200000003f);
		if (QI(t0)) goto s97769;
		// if(!TryAmmoBoxDropRule(ent, entPlayer, WID_REVOLVER, 0.10, AMMOBOX_RULE_SSG_OR_SELF)) // (later in the game: the super shotgun first)
		t0 = qc::TryAmmoBoxDropRule(ent, entPlayer, 31.0f, 0.100000001f, 2.0f);
		if (QI(t0)) goto s97769;
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_SHOTGUN, 0.5))
		t0 = qc::TryAmmoBoxDrop(ent, entPlayer, 4.0f, 0.5f);
		if (QI(t0)) goto s97769;
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_SUPER_SHOTGUN, 0.7))
		t0 = qc::TryAmmoBoxDrop(ent, entPlayer, 5.0f, 0.699999988f);
		if (QI(t0)) goto s97769;
		// }
		QCPP_LEAVE(); return;
	}
	// else if(ent.classname == ITEM_NAME_SPIKES || ent.classname == ITEM_NAME_LAVA_SPIKES)
	t0 = QCPP_SEQ(E(ent)->classname, G->ITEM_NAME_SPIKES_);
	if (!QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(ent)->classname, G->ITEM_NAME_LAVA_SPIKES_));
	}
	if (t0 || QF(t1))
	{
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_NAILGUN, 0.4))
		t0 = qc::TryAmmoBoxDrop(ent, entPlayer, 6.0f, 0.400000006f);
		if (QI(t0)) goto s97769;
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_SUPER_NAILGUN, 0.5))
		t0 = qc::TryAmmoBoxDrop(ent, entPlayer, 7.0f, 0.5f);
		if (QI(t0)) goto s97769;
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_AXE, 0.2))
		t0 = qc::TryAmmoBoxDrop(ent, entPlayer, 2.0f, 0.200000003f);
		if (QI(t0)) goto s97769;
		// if(!TryAmmoBoxDropRule(ent, entPlayer, WID_NAILPISTOL, 0.15, AMMOBOX_RULE_ANYONE)) // (weak: any map)
		t0 = qc::TryAmmoBoxDropRule(ent, entPlayer, 29.0f, 0.150000006f, 1.0f);
		if (QI(t0)) goto s97769;
		// }
		QCPP_LEAVE(); return;
	}
	// else if(ent.classname == ITEM_NAME_ROCKETS || ent.classname == ITEM_NAME_MULTI_ROCKETS)
	t0 = QCPP_SEQ(E(ent)->classname, G->ITEM_NAME_ROCKETS_);
	if (!QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(ent)->classname, G->ITEM_NAME_MULTI_ROCKETS_));
	}
	if (t0 || QF(t1))
	{
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_GRENADE_LAUNCHER, 0.3))
		t0 = qc::TryAmmoBoxDrop(ent, entPlayer, 8.0f, 0.300000012f);
		if (QI(t0)) goto s97769;
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_PROXIMITY_GUN, 0.4))
		t0 = qc::TryAmmoBoxDrop(ent, entPlayer, 9.0f, 0.400000006f);
		if (QI(t0)) goto s97769;
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_ROCKET_LAUNCHER, 0.5))
		t0 = qc::TryAmmoBoxDrop(ent, entPlayer, 10.0f, 0.5f);
		if (QI(t0)) goto s97769;
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_AXE, 0.2))
		t0 = qc::TryAmmoBoxDrop(ent, entPlayer, 2.0f, 0.200000003f);
		if (QI(t0)) goto s97769;
		// }
		QCPP_LEAVE(); return;
	}
	// else if(ent.classname == ITEM_NAME_CELLS || ent.classname == ITEM_NAME_PLASMA)
	t0 = QCPP_SEQ(E(ent)->classname, G->ITEM_NAME_CELLS_);
	if (!QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(ent)->classname, G->ITEM_NAME_PLASMA_));
	}
	if (t0 || QF(t1))
	{
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_LIGHTNING, 0.3))
		t0 = qc::TryAmmoBoxDrop(ent, entPlayer, 11.0f, 0.300000012f);
		if (!QI(t0))
		{
			// if(!TryAmmoBoxDrop(ent, entPlayer, WID_LASER_CANNON, 0.4))
			t0 = qc::TryAmmoBoxDrop(ent, entPlayer, 12.0f, 0.400000006f);
			if (!QI(t0))
			{
				// if(!TryAmmoBoxDrop(ent, entPlayer, WID_MJOLNIR, 0.4))
				t0 = qc::TryAmmoBoxDrop(ent, entPlayer, 3.0f, 0.400000006f);
				if (!QI(t0))
				{
					// if(!TryAmmoBoxDrop(ent, entPlayer, WID_AXE, 0.2))
					t0 = qc::TryAmmoBoxDrop(ent, entPlayer, 2.0f, 0.200000003f);
					if (!QI(t0))
					{
					}
					// }
				}
			}
		}
	}
s97769:
	QCPP_LEAVE(); return;
}

// items.qc:130
void VR_AmmoBox_Roll (int ent, int entPlayer)
{
	QCPP_ENTERF(799, 8);
	// ent.vr_ammobox_rolls = ent.vr_ammobox_rolls + 1;
	QSETF(ent, fld::vr_ammobox_rolls, 97772, E(ent)->vr_ammobox_rolls + 1.0f);
	// vr_ammobox_roller = entPlayer;
	G->vr_ammobox_roller = entPlayer;
	// SpawnAmmoBoxWeaponsImpl(ent, entPlayer);
	qc::SpawnAmmoBoxWeaponsImpl(ent, entPlayer);
	// };
	QCPP_LEAVE(); return;
}

// items.qc:138
void SpawnAmmoBoxWeapons (int ent)
{
	QCPP_ENTERF(800, 2);
	int entPlayer;
	bool t0;
	// if(!IsAmmoBox(ent) || ent.vr_ammobox_rolls || !vr_ammobox_rolled_map)
	t0 = !qc::IsAmmoBox(ent);
	t0 = t0 || E(ent)->vr_ammobox_rolls;
	if (t0 || (!G->vr_ammobox_rolled_map))
	{
		// return; // (not a box, rolled, or the map's roll at the first PutClientInServer takes it)
		QCPP_LEAVE(); return;
	}
	// entity entPlayer = VR_Player();
	entPlayer = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(entPlayer == world)
	if (entPlayer == G->world)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_AmmoBox_Roll(ent, entPlayer);
	qc::VR_AmmoBox_Roll(ent, entPlayer);
	// }
	QCPP_LEAVE(); return;
}

// items.qc:166
void VRScalePickup ()
{
	QCPP_ENTERF(801, 2);
	float s, r, t0, t1;
	glm::vec3 lo, hi;
	// float s = cvar_hget(cvarh_vr_pickup_scale);
	s = qbi::cvar_hget(G->cvarh_vr_pickup_scale);
	// if(s <= 0 || s == 1 || self.vr_pickup_spin) // (a weapon drawn as its prop: at its size, as dropped)
	t0 = (s <= 0.0f) || (s == 1.0f);
	t1 = E(G->self)->vr_pickup_spin;
	if (t0 || t1)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.think2 == AfterPlacementAmmoBox || self.think2 == AfterPlacementHealthBox || self.vr_pickup_obj)
	t0 = E(G->self)->think2 == G->AfterPlacementAmmoBox || E(G->self)->think2 == G->AfterPlacementHealthBox;
	if (t0 || E(G->self)->vr_pickup_obj)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_ScaleUtil_SetScale(self, VR_ScaleUtil_GetUniformScaleVector(s));
	QSETV(OFS_RETURN, qc::VR_ScaleUtil_GetUniformScaleVector(s));
	qc::VR_ScaleUtil_SetScale(G->self, QV(OFS_RETURN));
	// vector lo = modelbounds(self, 0) * s;
	lo = QBUILTINV(qb::modelbounds, G->self, 0.0f) * s;
	// vector hi = modelbounds(self, 1) * s;
	hi = QBUILTINV(qb::modelbounds, G->self, 1.0f) * s;
	// float r = max(max(fabs(lo_x), fabs(hi_x)), max(fabs(lo_y), fabs(hi_y)));
	t0 = qbi::fabs(lo.x);
	F(OFS_RETURN) = qbi::fabs(hi.x);
	t0 = qbi::max_(t0, F(OFS_RETURN));
	t1 = qbi::fabs(lo.y);
	F(OFS_RETURN) = qbi::fabs(hi.y);
	r = qbi::max_(t0, qbi::max_(t1, F(OFS_RETURN)));
	// lo_x = -r;
	lo.x = 0.0f - r;
	// lo_y = -r;
	lo.y = 0.0f - r;
	// hi_x = r;
	hi.x = r;
	// hi_y = r;
	hi.y = r;
	// setsize(self, lo, hi);
	QBUILTIN(qb::setsize, G->self, lo, hi);
	// if(self.movetype != MOVETYPE_NONE)
	if (E(G->self)->movetype != G->cVR_OffHand)
	{
		// self.origin_z = self.origin_z + 2;
		QSETF(G->self, fld::origin_z, 97867, E(G->self)->origin.z + 2.0f);
		// droptofloor();
		QBUILTIN(qb::droptofloor);
	}
	// }
	QCPP_LEAVE(); return;
}

// items.qc:201
void VRFloatPickup ()
{
	QCPP_ENTERF(802, 2);
	float t1 = F(78200); // (read before written on a path: the VM's slot)
	float h, t0;
	// float h = cvar_hget(cvarh_vr_item_float_height);
	h = qbi::cvar_hget(G->cvarh_vr_item_float_height);
	// if(h <= 0 || self.movetype == MOVETYPE_NONE || (self.flags & FL_FORCEGRABBABLE) ||
	t0 = h <= 0.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->movetype == G->cVR_OffHand;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = (float)((int)E(G->self)->flags & (int)G->FL_FORCEGRABBABLE_);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// self.think2 == AfterPlacementAmmoBox || self.think2 == AfterPlacementHealthBox || self.vr_pickup_obj)
		t1 = E(G->self)->think2 == G->AfterPlacementAmmoBox;
	}
	t0 = (t0 || t1) || E(G->self)->think2 == G->AfterPlacementHealthBox;
	if (t0 || E(G->self)->vr_pickup_obj)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 97895, 0.0f);
	// setsize(self, self.mins - '0 0 1' * h, self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins - (glm::vec3(0.0f, 0.0f, 1.0f) * h), E(G->self)->maxs);
	// setorigin(self, self.origin + '0 0 1' * h);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * h));
	// };
	QCPP_LEAVE(); return;
}

// items.qc:215
void PlaceItem ()
{
	QCPP_ENTERF(803, 12);
	[[maybe_unused]] float oldz;
	float t2 = F(78201); // (read before written on a path: the VM's slot)
	float enableHoneyExtensions;
	int t0, t1;
	// self.mdl = self.model;       // so it can be restored on respawn
	t1 = QCPP_ADDRESS(G->self, fld::mdl, 97912);
	QCPP_STOREP(t1, E(G->self)->model);
	// self.flags = FL_ITEM;        // make extra wide
	QSETF(G->self, fld::flags, 97914, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// self.solid = SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 97916, G->TRUE_);
	// self.movetype = MOVETYPE_TOSS;
	QSETF(G->self, fld::movetype, 97918, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 97920, glm::vec3(0.0f, 0.0f, 0.0f));
	// float enableHoneyExtensions = VR_GameUtil_EnableHoneyExtensions();
	enableHoneyExtensions = qc::VR_GameUtil_EnableHoneyExtensions();
	// if(enableHoneyExtensions &&
	t0 = QI(enableHoneyExtensions != 0.0f);
	if (t0)
	{
		// (self.spawnflags & HONEY_SPAWNFLAG_ITEM_FLOATING))
		t0 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	}
	if (enableHoneyExtensions && QF(t0))
	{
		// self.movetype = MOVETYPE_NONE;
		QSETF(G->self, fld::movetype, 97930, 0.0f);
		// setorigin(self, self.origin);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
		// else
		// self.origin_z += 6;
	}
	else
	{
		QSETF(G->self, fld::origin_z, 97938, E(G->self)->origin.z + 6.0f);
		// oldz = self.origin_z;
		oldz = E(G->self)->origin.z;
		// if(!droptofloor())
		t0 = QI(QBUILTINF(qb::droptofloor));
		if (!t0)
		{
			// dprint("Bonus item fell out of level!\n");
			QBUILTIN(qb::dprint, QSTR(53879, "Bonus item fell out of level!\n"));
			// dprint(self.classname);
			QBUILTIN(qb::dprint, QF(E(G->self)->classname));
			// dprint(" at ");
			QBUILTIN(qb::dprint, QSTR(53810, " at "));
			// dprint(vtos(self.origin));
			QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
			// dprint("\n");
			QBUILTIN(qb::dprint, QSTR(53510, "\n"));
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(MG3_Campaign() && (self.spawnflags & 65536))
		t0 = QI(qc::MG3_Campaign());
		t1 = QI(QF(t0) != 0.0f);
		if (t1)
		{
			t1 = QI((float)((int)E(G->self)->spawnflags & (int)65536.0f));
		}
		if (QF(t0) && QF(t1))
		{
			// self.movetype = MOVETYPE_NONE; // Dawn of the Machine's DROPTOFLOOR_DISABLE: placed, then it stays put
			QSETF(G->self, fld::movetype, 97967, 0.0f);
		}
		// if(enableHoneyExtensions &&
	}
	t0 = QI(enableHoneyExtensions != 0.0f);
	if (t0)
	{
		// (self.spawnflags & HONEY_SPAWNFLAG_ITEM_SECRET))
		t0 = QI((float)((int)E(G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_));
	}
	if (enableHoneyExtensions && QF(t0))
	{
		// total_secrets += 1;
		G->total_secrets = G->total_secrets + 1.0f;
		// if(!self.message)
		if (QCPP_SNOT(E(G->self)->message))
		{
			// self.message = "You found a secret item!";
			QSETI(G->self, fld::message, 97979, QSTR(53880, "You found a secret item!"));
		}
		// if(skill == 0 || world.model == "maps/start.bsp")
		t0 = QI(G->skill == 0.0f);
		if (!t0)
		{
			t1 = QI(QCPP_SEQ(E(G->world)->model, QSTR(53881, "maps/start.bsp")));
		}
		if (QF(t0) || QF(t1))
		{
			// ambient_secret_think();
			qc::ambient_secret_think();
		}
		// self.th_die = self.handtouch; // Overriding self.touch and saving it to support items flagged as secret
	}
	QSETI(G->self, fld::th_die, 97989, E(G->self)->handtouch);
	// self.handtouch = itemTouch;
	QSETI(G->self, fld::handtouch, 97991, G->itemTouch);
	// if(vr_spawn_live != 2) // (not the toolgun's ghost's probe: box3d::spawnClass)
	if (G->vr_spawn_live != 2.0f)
	{
		// SpawnAmmoBoxWeapons(self);
		qc::SpawnAmmoBoxWeapons(G->self);
	}
	// VRScalePickup();
	qc::VRScalePickup();
	// VRFloatPickup();
	qc::VRFloatPickup();
	// self.nextthink = time + 0.2;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 98000);
	QCPP_STOREP(t1, QI(G->time + 0.200000003f));
	// self.think = PlacedItem;
	QSETI(G->self, fld::think, 98002, G->PlacedItem);
	// VRBoxObjectNow();
	qc::VRBoxObjectNow();
	// if(!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN))
	t0 = QI(!qc::VR_OtherFlags());
	if (t0)
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_));
	}
	if (QF(t0) && QF(t1))
	{
		// item_unspawn();
		qc::item_unspawn();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(MG3_Campaign() && ((self.classname != "item_sigil" && (self.spawnflags & MG3_ITEM_SPAWNED))
	t0 = QI(qc::MG3_Campaign());
	t1 = QI(QF(t0) != 0.0f);
	if (t1)
	{
		t1 = QI(QCPP_SNE(E(G->self)->classname, QSTR(53882, "item_sigil")));
		if (t1)
		{
			t2 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		t1 = QI(QF(t1) && t2);
		// || (self.classname == "item_sigil" && (self.spawnflags & 128))))
		if (!t1)
		{
			t2 = QCPP_SEQ(E(G->self)->classname, QSTR(53882, "item_sigil")) && (float)((int)E(G->self)->spawnflags & (int)128.0f);
		}
		t1 = QI(QF(t1) || t2);
	}
	if (QF(t0) && QF(t1))
	{
		// MG3_ItemUnspawn(); // Dawn of the Machine: one a trigger brings (upstream SPAWNED; vr_mg3_items.qc)
		qc::MG3_ItemUnspawn();
	}
	// };
	QCPP_LEAVE(); return;
}

// items.qc:307
void VRBoxObjectNow ()
{
	QCPP_ENTERF(804, 3);
	int t1 = I(78200); // (read before written on a path: the VM's slot)
	int t0;
	// if(self.think2 != AfterPlacementAmmoBox && self.think2 != AfterPlacementHealthBox)
	t0 = QI(E(G->self)->think2 != G->AfterPlacementAmmoBox);
	if (t0)
	{
		t1 = QI(E(G->self)->think2 != G->AfterPlacementHealthBox);
	}
	if (QF(t0) && QF(t1))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.think2 == AfterPlacementAmmoBox)
	if (E(G->self)->think2 == G->AfterPlacementAmmoBox)
	{
		// AfterPlacementAmmoBox();
		qc::AfterPlacementAmmoBox();
		// else
		// AfterPlacementHealthBox();
	}
	else
	{
		qc::AfterPlacementHealthBox();
		// self.think2 = SUB_Null;
	}
	QSETI(G->self, fld::think2, 98050, G->SUB_Null);
	// self.nextthink2 = 0;
	QSETF(G->self, fld::nextthink2, 98052, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// items.qc:328
float VRPlaceItemNow ()
{
	QCPP_ENTERF(805, 3);
	// if(self.think != PlaceItem)
	if (E(G->self)->think != G->PlaceItem)
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// PlaceItem();
	qc::PlaceItem();
	// return self.nextthink >= 0;
	return QRET(E(G->self)->nextthink >= 0.0f);
}

// items.qc:345
void StartItem ()
{
	QCPP_ENTERF(806, 1);
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(AD_ItemStartOff()) return; // AD support: an AD map's STARTOFF item waits for its trigger (vr_ad_bridge.qc)
	t0 = qc::AD_ItemStartOff() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// VR_Run_ItemSpawned(); // the run's mutators' item hook (vr_run.qc)
	qc::VR_Run_ItemSpawned();
	// self.nextthink = time + 0.2;    // items start after other solids
	QSETF(G->self, fld::nextthink, 98073, G->time + 0.200000003f);
	// self.think = PlaceItem;
	QSETI(G->self, fld::think, 98075, G->PlaceItem);
	// };
	QCPP_LEAVE(); return;
}

// items.qc:365
float T_Heal (int e, float healamount, float ignore)
{
	QCPP_ENTERF(807, 3);
	float t1 = F(78200); // (read before written on a path: the VM's slot)
	float t0;
	// if(e.health <= 0)
	if (E(e)->health <= 0.0f)
	{
		// return 0;
		return QRET(0.0f);
	}
	// if((!ignore) && (e.health >= other.max_health))
	if (!ignore && E(e)->health >= E(G->other)->max_health)
	{
		// return 0;
		return QRET(0.0f);
	}
	// healamount = ceil(healamount);
	healamount = qbi::ceil(healamount);
	// MGH_ResetHunger(e);
	qc::MGH_ResetHunger(e);
	// e.health = e.health + healamount;
	t1 = QF(QCPP_ADDRESS(e, fld::health, 98097));
	QCPP_STOREP(QI(t1), QI(E(e)->health + healamount));
	// if((!ignore) && (e.health >= other.max_health))
	if (!ignore && E(e)->health >= E(G->other)->max_health)
	{
		// e.health = other.max_health;
		QSETF(e, fld::health, 98107, E(G->other)->max_health);
	}
	// if(e.health > VR_MegaHealthCap(e))
	t0 = E(e)->health;
	t0 = t0 > qc::VR_MegaHealthCap(e);
	if (QI(t0))
	{
		// e.health = VR_MegaHealthCap(e);
		F(OFS_RETURN) = qc::VR_MegaHealthCap(e);
		QSETF(e, fld::health, 98116, F(OFS_RETURN));
	}
	// return 1;
	return QRET(1.0f);
}

/*QUAKED item_health (.3 .3 1) (0 0 0) (32 32 32) rotten megahealth
Health box. Normally gives 25 points.
Rotten box heals 5-10 points,
megahealth will add 100 health, then
rot you down to your maximum health limit,
one point per second.
*/
// items.qc:399
void item_health ()
{
	QCPP_ENTERF(808, 6);
	// self.handtouch = health_touch;
	QSETI(G->self, fld::handtouch, 98119, G->health_touch);
	// if(self.spawnflags & H_ROTTEN)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// precache_model("maps/b_bh10.bsp");
		QBUILTIN(qb::precache_model, QSTR(53883, "maps/b_bh10.bsp"));
		// precache_sound("items/r_item1.wav");
		QBUILTIN(qb::precache_sound, QSTR(53884, "items/r_item1.wav"));
		// setmodel(self, "maps/b_bh10.bsp");
		QBUILTIN(qb::setmodel, G->self, QSTR(53883, "maps/b_bh10.bsp"));
		// self.noise = "items/r_item1.wav";
		QSETI(G->self, fld::noise, 98132, QSTR(53884, "items/r_item1.wav"));
		// self.healamount = 15;
		QSETF(G->self, fld::healamount, 98134, 15.0f);
		// self.healtype = 0;
		QSETF(G->self, fld::healtype, 98136, 0.0f);
		// setsize(self, '0 0 0', '32 32 16');
		QBUILTIN(qb::setsize, G->self, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(32.0f, 32.0f, 16.0f));
		// if(deathmatch) { self.wait = 20; }
		if (G->deathmatch != 0.0f)
		{
			QSETF(G->self, fld::wait, 98144, 20.0f);
		}
		// else if(self.spawnflags & H_MEGA)
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// precache_model("maps/b_bh100.bsp");
		QBUILTIN(qb::precache_model, QSTR(53888, "maps/b_bh100.bsp"));
		// precache_sound("items/r_item2.wav");
		QBUILTIN(qb::precache_sound, QSTR(53889, "items/r_item2.wav"));
		// setmodel(self, "maps/b_bh100.bsp");
		QBUILTIN(qb::setmodel, G->self, QSTR(53888, "maps/b_bh100.bsp"));
		// self.noise = "items/r_item2.wav";
		QSETI(G->self, fld::noise, 98158, QSTR(53889, "items/r_item2.wav"));
		// self.healamount = 100;
		QSETF(G->self, fld::healamount, 98160, 100.0f);
		// self.healtype = 2;
		QSETF(G->self, fld::healtype, 98162, 2.0f);
		// setsize(self, '0 0 0', '32 32 32');
		QBUILTIN(qb::setsize, G->self, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(32.0f, 32.0f, 32.0f));
		// if(deathmatch) { self.wait = 35; }
		if (G->deathmatch != 0.0f)
		{
			QSETF(G->self, fld::wait, 98170, 35.0f);
		}
		// else
		// precache_model("maps/b_bh25.bsp");
	}
	else
	{
		QBUILTIN(qb::precache_model, QSTR(53893, "maps/b_bh25.bsp"));
		// precache_sound("items/health1.wav");
		QBUILTIN(qb::precache_sound, QSTR(53894, "items/health1.wav"));
		// setmodel(self, "maps/b_bh25.bsp");
		QBUILTIN(qb::setmodel, G->self, QSTR(53893, "maps/b_bh25.bsp"));
		// self.noise = "items/health1.wav";
		QSETI(G->self, fld::noise, 98180, QSTR(53894, "items/health1.wav"));
		// self.healamount = 25;
		QSETF(G->self, fld::healamount, 98182, 25.0f);
		// self.healtype = 1;
		QSETF(G->self, fld::healtype, 98184, 1.0f);
		// setsize(self, '0 0 0', '32 32 16');
		QBUILTIN(qb::setsize, G->self, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(32.0f, 32.0f, 16.0f));
		// if(deathmatch) { self.wait = 20; }
		if (G->deathmatch != 0.0f)
		{
			QSETF(G->self, fld::wait, 98192, 20.0f);
		}
		// StartItem();
	}
	qc::StartItem();
	// self.think2 = AfterPlacementHealthBox;
	QSETI(G->self, fld::think2, 98195, G->AfterPlacementHealthBox);
	// self.nextthink2 = time + 0.75;
	QSETF(G->self, fld::nextthink2, 98198, G->time + 0.75f);
	// };
	QCPP_LEAVE(); return;
}

// items.qc:445
void health_touch ()
{
	QCPP_ENTERF(809, 3);
	float t1 = F(78200); // (read before written on a path: the VM's slot)
	float t0;
	int s;
	// if(self.healtype == 2) // Megahealth?  Ignore max_health...
	if (E(G->self)->healtype == 2.0f)
	{
		// if(other.health >= VR_MegaHealthCap(other))
		t0 = E(G->other)->health;
		t0 = t0 >= qc::VR_MegaHealthCap(G->other);
		if (QI(t0))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(!T_Heal(other, self.healamount, 1))
		t0 = qc::T_Heal(G->other, E(G->self)->healamount, 1.0f);
		if (QI(t0)) goto s98225;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!T_Heal(other, self.healamount, 0))
	t0 = qc::T_Heal(G->other, E(G->self)->healamount, 0.0f);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// item_taken = TRUE; // (itemTouch: its targets fire)
s98225:
	G->item_taken = G->TRUE_;
	// VRItemPickupHaptic(other);
	qc::VRItemPickupHaptic(G->other);
	// sprint(other, "You receive ");
	qc::sprint(G->other, QSTR(53895, "You receive "));
	// s = ftos(self.healamount);
	s = QBUILTINI(qb::ftos, E(G->self)->healamount);
	// sprint(other, s);
	qc::sprint(G->other, s);
	// sprint(other, " health\n");
	qc::sprint(G->other, QSTR(53896, " health\n"));
	// sound(other, CHAN_ITEM, self.noise, 1, ATTN_NORM);
	qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// self.model = string_null;
	QSETI(G->self, fld::model, 98249, G->string_null);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 98251, 0.0f);
	// if(self.healtype == 2 && !RuneHasElder(other) && AD_MegaRot(other))
	t0 = E(G->self)->healtype == 2.0f;
	if (QI(t0))
	{
		t1 = !qc::RuneHasElder(G->other);
	}
	if ((t0 && t1) && qc::AD_MegaRot(G->other))
	{
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.healtype == 2 && !RuneHasElder(other) && VR_RN_MegaRot(other))
	t0 = E(G->self)->healtype == 2.0f;
	if (QI(t0))
	{
		t1 = !qc::RuneHasElder(G->other);
	}
	if ((t0 && t1) && qc::VR_RN_MegaRot(G->other))
	{
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.healtype == 2 && !RuneHasElder(other))
	if (E(G->self)->healtype == 2.0f && !qc::RuneHasElder(G->other))
	{
		// VR_ItemUtil_EntAddItem(other, IID_SUPERHEALTH);
		qc::VR_ItemUtil_EntAddItem(G->other, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.nextthink = time + 5;
		QSETF(G->self, fld::nextthink, 98291, G->time + 5.0f);
		// self.think = item_megahealth_rot;
		QSETI(G->self, fld::think, 98293, G->item_megahealth_rot);
		// self.owner = other;
		QSETI(G->self, fld::owner, 98295, G->other);
	}
	// };
	QCPP_LEAVE(); return;
}

// items.qc:497
void item_megahealth_rot ()
{
	QCPP_ENTERF(810, 5);
	// other = self.owner;
	G->other = E(G->self)->owner;
	// if(other.health > other.max_health)
	if (E(G->other)->health > E(G->other)->max_health)
	{
		// other.health = other.health - 1;
		QSETF(G->other, fld::health, 98305, E(G->other)->health - 1.0f);
		// self.nextthink = time + 1;
		QSETF(G->self, fld::nextthink, 98308, G->time + 1.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_ItemUtil_EntDelItem(other, IID_SUPERHEALTH);
	qc::VR_ItemUtil_EntDelItem(G->other, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

// items.qc:525
float VR_Armor_Tier (int xArmor)
{
	QCPP_ENTERF(811, 3);
	float ternary, ternary_77501;
	// return xArmor.classname == ITEM_NAME_ARMOR1 ? 0 : xArmor.classname == ITEM_NAME_ARMOR2 ? 1 : 2;
	if (QCPP_SEQ(E(xArmor)->classname, G->ITEM_NAME_ARMOR1_))
	{
		ternary = 0.0f;
		return QRET(ternary);
	}
	if (QCPP_SEQ(E(xArmor)->classname, G->ITEM_NAME_ARMOR2_))
	{
		ternary_77501 = 1.0f;
	}
	else
	{
		ternary_77501 = 2.0f;
	}
	ternary = ternary_77501;
	return QRET(ternary);
}

// items.qc:530
void armor_touch ()
{
	QCPP_ENTERF(812, 3);
	float type, value, itemId, tier, ternary, ternary_77504;
	int t1 = I(78200); // (read before written on a path: the VM's slot)
	int t0;
	// self.classname == ITEM_NAME_ARMORINV);
	t0 = QI(QCPP_SEQ(E(G->self)->classname, G->ITEM_NAME_ARMOR1_));
	if (!t0)
	{
		t1 = QI(QCPP_SEQ(E(G->self)->classname, G->ITEM_NAME_ARMOR2_));
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		// float tier = VR_Armor_Tier(self);
		t1 = QI(QCPP_SEQ(E(G->self)->classname, G->ITEM_NAME_ARMORINV_));
	}
	if (!(QF(t0) || QF(t1)))
	{
		// type = VR_RN_ArmorType(tier); // (the ruleset's: vr_rules_numbers.qc)
		QBUILTIN(qb::bprint, QSTR(53898, "Assertion failure!\n'armor_touch' at 534\nExpression is false:..."));
	}
	// float tier = VR_Armor_Tier(self);
	tier = qc::VR_Armor_Tier(G->self);
	// type = VR_RN_ArmorType(tier); // (the ruleset's: vr_rules_numbers.qc)
	type = qc::VR_RN_ArmorType(tier);
	// value = 100 + 50 * tier;
	value = 100.0f + (50.0f * tier);
	// itemId = tier == 2 ? IID_ARMOR3 : tier == 1 ? IID_ARMOR2 : IID_ARMOR1;
	if (tier == 2.0f)
	{
		ternary = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	else
	{
		if (tier == 1.0f)
		{
			ternary_77504 = G->VR_ATT_DAGGER_;
		}
		else
		{
			ternary_77504 = G->TRUE_;
		}
		ternary = ternary_77504;
	}
	itemId = ternary;
	// value = VR_RN_ArmorTake(other, type, value); // (only a better one, by the ruleset's rule)
	value = qc::VR_RN_ArmorTake(G->other, type, value);
	// if(!value)
	if (!QI(value))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// item_taken = TRUE; // (itemTouch: its targets fire)
	G->item_taken = G->TRUE_;
	// other.armortype = type;
	QSETF(G->other, fld::armortype, 98368, type);
	// other.armorvalue = value;
	QSETF(G->other, fld::armorvalue, 98370, value);
	// VR_ARK_ArmorBonus(other, value); // QVR: Survival Arena's Iron Skin (vr_arena_perks.qc)
	qc::VR_ARK_ArmorBonus(G->other, value);
	// VR_ItemUtil_EntDelItem(other, IID_ARMOR1);
	qc::VR_ItemUtil_EntDelItem(G->other, G->TRUE_);
	// VR_ItemUtil_EntDelItem(other, IID_ARMOR2);
	qc::VR_ItemUtil_EntDelItem(G->other, G->VR_ATT_DAGGER_);
	// VR_ItemUtil_EntDelItem(other, IID_ARMOR3);
	qc::VR_ItemUtil_EntDelItem(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// VR_ItemUtil_EntAddItem(other, itemId);
	qc::VR_ItemUtil_EntAddItem(G->other, itemId);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 98387, 0.0f);
	// self.model = string_null;
	QSETI(G->self, fld::model, 98389, G->string_null);
	// VRItemPickupHaptic(other);
	qc::VRItemPickupHaptic(G->other);
	// sprint(other, "You got armor\n");
	qc::sprint(G->other, QSTR(53899, "You got armor\n"));
	// sound(other, CHAN_ITEM, "items/armor1.wav", 1, ATTN_NORM);
	qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(53900, "items/armor1.wav"), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// };
	QCPP_LEAVE(); return;
}

// items.qc:569
void impl_equipment_item (int xModelName, float xWait)
{
	QCPP_ENTERF(813, 2);
	// precache_model(xModelName);
	QBUILTIN(qb::precache_model, xModelName);
	// setmodel(self, xModelName);
	QBUILTIN(qb::setmodel, G->self, xModelName);
	// if(deathmatch) { self.wait = xWait; }
	if (G->deathmatch != 0.0f)
	{
		QSETF(G->self, fld::wait, 98413, xWait);
	}
	// }
	QCPP_LEAVE(); return;
}

// items.qc:607
float VR_PickupObj_Enabled (int xItem)
{
	QCPP_ENTERF(814, 2);
	float t0;
	// if(!cvar_hget(cvarh_vr_carry))
	t0 = qbi::cvar_hget(G->cvarh_vr_carry);
	if (!QI(t0))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(xItem.vr_pickup_obj == QVR_PICKUPOBJ_ARMOUR)
	if (E(xItem)->vr_pickup_obj == G->TRUE_)
	{
		// return cvar_hget(cvarh_vr_armor_wear) != 0;
		t0 = qbi::cvar_hget(G->cvarh_vr_armor_wear) != 0.0f;
		return QRET(t0);
	}
	// return cvar_hget(cvarh_vr_item_objects) != 0;
	t0 = qbi::cvar_hget(G->cvarh_vr_item_objects) != 0.0f;
	return QRET(t0);
}

// items.qc:623
float VR_Armor_IsShard (int xArmor)
{
	QCPP_ENTERF(815, 3);
	// return xArmor.classname == "item_armor_shard";
	return QRET(QCPP_SEQ(E(xArmor)->classname, QSTR(53901, "item_armor_shard")));
}

// items.qc:629
float VR_Armor_IsBetter (int xPlayer, int xArmor)
{
	QCPP_ENTERF(816, 2);
	float tier, t0;
	// if(VR_Armor_IsShard(xArmor))
	t0 = qc::VR_Armor_IsShard(xArmor) != 0.0f;
	if (QI(t0))
	{
		// return xPlayer.armorvalue < 200;
		return QRET(E(xPlayer)->armorvalue < 200.0f);
	}
	// float tier = VR_Armor_Tier(xArmor);
	tier = qc::VR_Armor_Tier(xArmor);
	// return VR_RN_ArmorTake(xPlayer, VR_RN_ArmorType(tier), 100 + 50 * tier) > 0;
	F(OFS_RETURN) = qc::VR_RN_ArmorType(tier);
	t0 = qc::VR_RN_ArmorTake(xPlayer, F(OFS_RETURN), 100.0f + (50.0f * tier)) > 0.0f;
	return QRET(t0);
}

// items.qc:642
float VR_Armor_PointAtTorso (int xPlayer, glm::vec3 xPos)
{
	QCPP_ENTERF(817, 1);
	float t2 = F(78200); // (read before written on a path: the VM's slot)
	float m2u, ternary, drop, t0;
	glm::vec3 head, d;
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits();
	// vector head = VRGetHeadPos(xPlayer);
	head = qc::VRGetHeadPos(xPlayer);
	// makevectors('0 1 0' * (xPlayer.headpos != '0 0 0' ? xPlayer.v_viewangle_y : xPlayer.v_angle_y));
	if (qvne(E(xPlayer)->headpos, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		ternary = E(xPlayer)->v_viewangle.y;
	}
	else
	{
		ternary = E(xPlayer)->v_angle.y;
	}
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * ternary);
	// vector d = xPos - (head + v_forward * (0.06 * m2u));
	d = xPos - (head + (G->v_forward * (0.0599999987f * m2u)));
	// float drop = -d_z;
	drop = 0.0f - d.z;
	// d_z = 0;
	d.z = 0.0f;
	// return drop >= 0.1 * m2u && drop <= 0.7 * m2u && vlen(d) <= 0.3 * m2u && d * v_forward >= -0.15 * m2u;
	t0 = drop >= (0.100000001f * m2u);
	if (QI(t0))
	{
		t2 = drop <= (0.699999988f * m2u);
	}
	t0 = t0 && t2;
	if (QI(t0))
	{
		t2 = qbi::vlen(d) <= (0.300000012f * m2u);
	}
	t0 = t0 && t2;
	if (QI(t0))
	{
		t2 = qdot(d, G->v_forward) >= (-0.150000006f * m2u);
	}
	return QRET(t0 && t2);
}

// items.qc:655
float VR_Armor_AtTorso (int xPlayer, float xHand, int xArmor)
{
	QCPP_ENTERF(818, 2);
	float t0, t1;
	// if(VR_Armor_IsShard(xArmor) && xPlayer == self && VR_Carry_AtHolster(xHand))
	t0 = qc::VR_Armor_IsShard(xArmor);
	if ((t0 && (xPlayer == G->self)) && qc::VR_Carry_AtHolster(xHand))
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// return VR_Armor_PointAtTorso(xPlayer, VRGetEntHandPos(xPlayer, xHand)) ||
	t1 = qc::VR_Armor_PointAtTorso(xPlayer, (E(xPlayer)->handpos * float(xHand != G->cVR_OffHand)) + (E(xPlayer)->offhandpos * float(xHand == G->cVR_OffHand)));
	if (!(t1 != 0.0f))
	{
		// VR_Armor_PointAtTorso(xPlayer, (xArmor.absmin + xArmor.absmax) * 0.5);
		F(OFS_RETURN) = qc::VR_Armor_PointAtTorso(xPlayer, (E(xArmor)->absmin + E(xArmor)->absmax) * 0.5f);
	}
	return QRET(t1 || F(OFS_RETURN));
}

// items.qc:667
void VR_PickupObj_Return (int xItem)
{
	QCPP_ENTERF(819, 22);
	float ternary;
	int t0;
	// xItem.carry_player = world;
	QSETI(xItem, fld::carry_player, 98526, G->world);
	// xItem.carry_2h = FALSE;
	QSETF(xItem, fld::carry_2h, 98528, 0.0f);
	// xItem.solid = SOLID_NOT_BUT_TOUCHABLE;
	QSETF(xItem, fld::solid, 98530, G->AID_LAVA_NAILS_);
	// xItem.angles = xItem.mangle;
	QSETV3(xItem, fld::angles, 98533, E(xItem)->mangle);
	// xItem.velocity = '0 0 0';
	QSETV3(xItem, fld::velocity, 98535, glm::vec3(0.0f, 0.0f, 0.0f));
	// xItem.avelocity = '0 0 0';
	QSETV3(xItem, fld::avelocity, 98537, glm::vec3(0.0f, 0.0f, 0.0f));
	// xItem.vr_spin = '0 0 0';
	QSETV3(xItem, fld::vr_spin, 98539, glm::vec3(0.0f, 0.0f, 0.0f));
	// xItem.throwhit = QVR_THROWHIT_HIT;
	QSETF(xItem, fld::throwhit, 98541, G->TRUE_);
	// xItem.owner = world;
	QSETI(xItem, fld::owner, 98543, G->world);
	// xItem.movetype = xItem.vr_wear_floats ? MOVETYPE_NONE : MOVETYPE_TOSS;
	if (E(xItem)->vr_wear_floats != 0.0f)
	{
		ternary = G->cVR_OffHand;
	}
	else
	{
		ternary = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	QSETF(xItem, fld::movetype, 98551, ternary);
	// xItem.vr_rigid = !xItem.vr_wear_floats;
	QSETF(xItem, fld::vr_rigid, 98555, !E(xItem)->vr_wear_floats);
	// xItem.flags = xItem.flags - (xItem.flags & FL_ONGROUND);
	t0 = QI(E(xItem)->flags - (float)((int)E(xItem)->flags & (int)G->FL_ONGROUND_));
	QSETF(xItem, fld::flags, 98561, QF(t0));
	// xItem.rad_time = -999;
	QSETF(xItem, fld::rad_time, 98563, -999.0f);
	// setorigin(xItem, xItem.oldorigin);
	QBUILTIN(qb::setorigin, xItem, E(xItem)->oldorigin);
	// dprint("pickup: "); dprint(xItem.classname); dprint(" back at "); dprint(vtos(xItem.origin)); dprint("\n");
	QBUILTIN(qb::dprint, QSTR(53904, "pickup: "));
	QBUILTIN(qb::dprint, QF(E(xItem)->classname));
	QBUILTIN(qb::dprint, QSTR(53905, " back at "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(xItem)->origin));
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// };
	QCPP_LEAVE(); return;
}

// items.qc:688
void VR_PickupObj_Regen ()
{
	QCPP_ENTERF(820, 1);
	// SUB_regen();
	qc::SUB_regen();
	// VR_PickupObj_Return(self);
	qc::VR_PickupObj_Return(G->self);
	// self.think = forcegrabbable_item_think;
	QSETI(G->self, fld::think, 98584, G->forcegrabbable_item_think);
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 98587, G->time + 0.0199999996f);
	// };
	QCPP_LEAVE(); return;
}

// items.qc:698
void VR_PickupObj_Taken (int xItem)
{
	QCPP_ENTERF(821, 2);
	// AD_ItemTaken(xItem); // AD support: AD's item respawn in an AD map (vr_ad_bridge.qc)
	qc::AD_ItemTaken(xItem);
	// if(xItem.model != string_null)
	if (QI(QCPP_SNE(E(xItem)->model, G->string_null)))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xItem.think2 == SUB_regen)
	if (E(xItem)->think2 == G->SUB_regen)
	{
		// xItem.think2 = VR_PickupObj_Regen;
		QSETI(xItem, fld::think2, 98599, G->VR_PickupObj_Regen);
	}
	// if(xItem.think == SUB_regen) // (a powerup's own respawn: the biosuit's, the wetsuit's, the horn's)
	if (E(xItem)->think == G->SUB_regen)
	{
		// xItem.think = VR_PickupObj_Regen;
		QSETI(xItem, fld::think, 98604, G->VR_PickupObj_Regen);
	}
	// };
	QCPP_LEAVE(); return;
}

// items.qc:719
float VR_Armor_LetGo (float xHand, int xArmor)
{
	QCPP_ENTERF(822, 2);
	float t0;
	int ternary;
	// if(!cvar_hget(cvarh_vr_armor_wear) || !VR_Armor_AtTorso(self, xHand, xArmor))
	if (!qbi::cvar_hget(G->cvarh_vr_armor_wear) || !qc::VR_Armor_AtTorso(G->self, xHand, xArmor))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// VR_Carry_Take(xHand, xArmor);
	qc::VR_Carry_Take(xHand, xArmor);
	// if(xArmor.model == string_null)
	if (QCPP_SEQ(E(xArmor)->model, G->string_null))
	{
		// dprint("armour: worn ("); dprint(xArmor.classname); dprint("), armour ");
		QBUILTIN(qb::dprint, QSTR(53906, "armour: worn ("));
		QBUILTIN(qb::dprint, QF(E(xArmor)->classname));
		QBUILTIN(qb::dprint, QSTR(53907, "), armour "));
		// dprint(ftos(self.armorvalue)); dprint(" type "); dprint(ftos(self.armortype)); dprint("\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->armorvalue));
		QBUILTIN(qb::dprint, QSTR(53908, " type "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->armortype));
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// VR_PickupObj_Taken(xArmor);
		qc::VR_PickupObj_Taken(xArmor);
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// dprint("armour: not worn, yours is as good\n");
	QBUILTIN(qb::dprint, QSTR(53909, "armour: not worn, yours is as good\n"));
	// sprint(self, VR_Armor_IsShard(xArmor) ? "Your armour is full\n" : "Your armour is better\n");
	t0 = qc::VR_Armor_IsShard(xArmor) != 0.0f;
	if (QI(t0))
	{
		ternary = QSTR(53910, "Your armour is full\n");
	}
	else
	{
		ternary = QSTR(53911, "Your armour is better\n");
	}
	qc::sprint(G->self, ternary);
	// sound(self, CHAN_ITEM, "player/land.wav", 0.6, ATTN_NORM);
	qc::sound(G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(53912, "player/land.wav"), 0.600000024f, G->TRUE_);
	// if(self.ishuman)
	if (E(G->self)->ishuman != 0.0f)
	{
		// VR_Haptic_Refuse(xHand);
		qc::VR_Haptic_Refuse(xHand);
	}
	// return FALSE;
	return QRET(0.0f);
}

// items.qc:749
void VR_PickupObj_Holster (float xHand, int xItem)
{
	QCPP_ENTERF(823, 4);
	float had;
	// float had = FALSE;
	had = 0.0f;
	// if(xItem.vr_itemId)
	if (E(xItem)->vr_itemId != 0.0f)
	{
		// had = VR_ItemUtil_EntHasItem(self, xItem.vr_itemId);
		had = qc::VR_ItemUtil_EntHasItem(G->self, E(xItem)->vr_itemId);
	}
	// VR_Carry_Take(xHand, xItem);
	qc::VR_Carry_Take(xHand, xItem);
	// if(xItem.model == string_null)
	if (QCPP_SEQ(E(xItem)->model, G->string_null))
	{
		// dprint("pickup: "); dprint(xItem.netname); dprint(" taken at a holster\n");
		QBUILTIN(qb::dprint, QSTR(53904, "pickup: "));
		QBUILTIN(qb::dprint, QF(E(xItem)->netname));
		QBUILTIN(qb::dprint, QSTR(53913, " taken at a holster\n"));
		// VR_PickupObj_Taken(xItem);
		qc::VR_PickupObj_Taken(xItem);
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_Hand_Release(self, xHand, "pickup");
	qc::VR_Hand_Release(G->self, xHand, QSTR(53914, "pickup"));
	// if(!had && xItem.vr_itemId && VR_ItemUtil_EntHasItem(self, xItem.vr_itemId))
	if (((!had) && E(xItem)->vr_itemId) && qc::VR_ItemUtil_EntHasItem(G->self, E(xItem)->vr_itemId))
	{
		// dprint("pickup: "); dprint(xItem.netname); dprint(" taken at a holster, left for the others\n");
		QBUILTIN(qb::dprint, QSTR(53904, "pickup: "));
		QBUILTIN(qb::dprint, QF(E(xItem)->netname));
		QBUILTIN(qb::dprint, QSTR(53915, " taken at a holster, left for the others\n"));
		// VR_PickupObj_Return(xItem);
		qc::VR_PickupObj_Return(xItem);
		// return;
		QCPP_LEAVE(); return;
	}
	// dprint("pickup: "); dprint(xItem.netname); dprint(" not taken (you have it)\n");
	QBUILTIN(qb::dprint, QSTR(53904, "pickup: "));
	QBUILTIN(qb::dprint, QF(E(xItem)->netname));
	QBUILTIN(qb::dprint, QSTR(53916, " not taken (you have it)\n"));
	// sound(self, CHAN_ITEM, "player/land.wav", 0.6, ATTN_NORM);
	qc::sound(G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(53912, "player/land.wav"), 0.600000024f, G->TRUE_);
	// if(self.ishuman)
	if (E(G->self)->ishuman != 0.0f)
	{
		// VR_Haptic_Refuse(xHand);
		qc::VR_Haptic_Refuse(xHand);
	}
	// VR_Carry_Loose(xItem);
	qc::VR_Carry_Loose(xItem);
	// xItem.velocity = '0 0 0';
	QSETV3(xItem, fld::velocity, 98734, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
	QCPP_LEAVE(); return;
}

// items.qc:784
void VR_Armor_HeldFrame (float xHand, int xArmor)
{
	QCPP_ENTERF(824, 2);
	float at, t0;
	// float at = cvar_hget(cvarh_vr_armor_wear) && VR_Armor_AtTorso(self, xHand, xArmor);
	t0 = qbi::cvar_hget(G->cvarh_vr_armor_wear);
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Armor_AtTorso(G->self, xHand, xArmor);
	}
	at = t0 && F(OFS_RETURN);
	// if(at && !xArmor.vr_wear_hover && self.ishuman)
	t0 = at != 0.0f;
	if (QI(t0))
	{
		t0 = !E(xArmor)->vr_wear_hover;
	}
	if ((at && t0) && E(G->self)->ishuman)
	{
		// dprint("armour: over the torso\n");
		QBUILTIN(qb::dprint, QSTR(53917, "armour: over the torso\n"));
		// if(VR_Armor_IsBetter(self, xArmor))
		t0 = qc::VR_Armor_IsBetter(G->self, xArmor) != 0.0f;
		if (QI(t0))
		{
			// VR_Haptic_HolsterHover(xHand);
			qc::VR_Haptic_HolsterHover(xHand);
			// else
			// VR_Haptic_FaintTap(xHand);
		}
		else
		{
			qc::VR_Haptic_FaintTap(xHand);
			// xArmor.vr_wear_hover = at;
		}
	}
	QSETF(xArmor, fld::vr_wear_hover, 98767, at);
	// };
	QCPP_LEAVE(); return;
}

// items.qc:805
void VR_PickupObj_WeaponTouch ()
{
	QCPP_ENTERF(825, 2);
	float hand, ternary, t0;
	// float hand = VRGetTouchingHand(other);
	hand = qc::VRGetTouchingHand(G->other);
	// if((forcegrabCatching || VR_Carry_GripPressed(other, hand) || VR_Carry_FloatGraceGrip(other, hand, self)) &&
	if (!(G->forcegrabCatching != 0.0f))
	{
		F(OFS_RETURN) = qc::VR_Carry_GripPressed(G->other, hand);
	}
	t0 = (G->forcegrabCatching || F(OFS_RETURN)) || qc::VR_Carry_FloatGraceGrip(G->other, hand, G->self);
	if (QI(t0))
	{
		// VR_Hand_Free(other, hand, forcegrabCatching ? VR_HANDFREE_LOCKED : 0))
		if (G->forcegrabCatching != 0.0f)
		{
			ternary = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		else
		{
			ternary = 0.0f;
		}
		F(OFS_RETURN) = qc::VR_Hand_Free(G->other, hand, ternary);
	}
	if (t0 && F(OFS_RETURN))
	{
		// self.solid = SOLID_NOT_BUT_TOUCHABLE;
		QSETF(G->self, fld::solid, 98797, G->AID_LAVA_NAILS_);
		// self.carry_use();
		QCALLD(E(G->self)->carry_use);
		// VR_PickupObj_Taken(self);
		qc::VR_PickupObj_Taken(G->self);
		// if(self.model != string_null)
		if (QI(QCPP_SNE(E(G->self)->model, G->string_null)))
		{
			// dprint("pickup: "); dprint(self.netname); dprint(" not taken away\n");
			QBUILTIN(qb::dprint, QSTR(53904, "pickup: "));
			QBUILTIN(qb::dprint, QF(E(G->self)->netname));
			QBUILTIN(qb::dprint, QSTR(53918, " not taken away\n"));
			// if(forcegrabCatching)
			if (!(G->forcegrabCatching != 0.0f)) goto s98823;
			// VR_PickupObj_Return(self);
			qc::VR_PickupObj_Return(G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// dprint("pickup: "); dprint(self.netname); dprint(" taken as a weapon\n");
		QBUILTIN(qb::dprint, QSTR(53904, "pickup: "));
		QBUILTIN(qb::dprint, QF(E(G->self)->netname));
		QBUILTIN(qb::dprint, QSTR(53919, " taken as a weapon\n"));
		// return;
s98823:
		QCPP_LEAVE(); return;
	}
	// VR_Carry_Nudge(other, hand, self);
	qc::VR_Carry_Nudge(G->other, hand, G->self);
	// };
	QCPP_LEAVE(); return;
}

// items.qc:836
void VR_PickupObj_Handtouch ()
{
	QCPP_ENTERF(826, 1);
	float t4 = F(78225); // (read before written on a path: the VM's slot)
	float t0, t1;
	// if(MG1_Campaign() && self.MG1_rune_locked) return;
	t0 = qc::MG1_Campaign();
	t1 = E(G->self)->MG1_rune_locked;
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// if(!VR_PickupObj_Enabled(self))
	t0 = qc::VR_PickupObj_Enabled(G->self);
	if (!QI(t0))
	{
		// self.carry_use(); // touching takes it
		QCALLD(E(G->self)->carry_use);
		// VR_PickupObj_Taken(self);
		qc::VR_PickupObj_Taken(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!self.vr_rigid && self.carry_player == world)
	if (!E(G->self)->vr_rigid && E(G->self)->carry_player == G->world)
	{
		// self.angles_y = anglemod(100 * time);
		QBUILTIN(qb::anglemod, 100.0f * G->time);
		QSETF(G->self, fld::angles_y, 98854, F(OFS_RETURN));
	}
	// if(VR_Run_RefusesEnt(self))
	t0 = qc::VR_Run_RefusesEnt(G->self) != 0.0f;
	if (QI(t0))
	{
		// if(other.classname == "player" && !VRIsTouchingHandFake(other))
		if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")) && !qc::VRIsTouchingHandFake(G->other))
		{
			// VR_Carry_Nudge(other, VRGetTouchingHand(other), self);
			F(OFS_RETURN) = qc::VRGetTouchingHand(G->other);
			qc::VR_Carry_Nudge(G->other, F(OFS_RETURN), G->self);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.classname == "player" && VRIsTouchingHandFake(other))
	t0 = QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player"));
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VRIsTouchingHandFake(G->other);
	}
	if (t0 && F(OFS_RETURN))
	{
		// if(other.ishuman && VRHandsTracked(other) && !VR_FlatPlay(other) && self.vr_pickup_obj != QVR_PICKUPOBJ_WEAPON)
		t0 = E(G->other)->ishuman;
		if (t0 != 0.0f)
		{
			t4 = !(!(float)((int)E(G->other)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_));
		}
		t0 = t0 && t4;
		if (QI(t0))
		{
			t4 = !qc::VR_FlatPlay(G->other);
		}
		if ((t0 && t4) && E(G->self)->vr_pickup_obj != G->VR_ATT_DAGGER_)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// self.carry_use();
		QCALLD(E(G->self)->carry_use);
		// VR_PickupObj_Taken(self);
		qc::VR_PickupObj_Taken(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.vr_pickup_obj == QVR_PICKUPOBJ_WEAPON && other.classname == "player")
	if (E(G->self)->vr_pickup_obj == G->VR_ATT_DAGGER_ && QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
	{
		// VR_PickupObj_WeaponTouch();
		qc::VR_PickupObj_WeaponTouch();
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_Carry_Handtouch();
	qc::VR_Carry_Handtouch();
	// VR_PickupObj_Taken(self);
	qc::VR_PickupObj_Taken(G->self);
	// if(self.carry_player != world)
	if (E(G->self)->carry_player != G->world)
	{
		// self.vr_rigid = 1; // held, it no longer spins as a pickup
		QSETF(G->self, fld::vr_rigid, 98921, 1.0f);
		// self.vr_wear_hover = TRUE; // no buzz for where it was taken
		QSETF(G->self, fld::vr_wear_hover, 98923, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// items.qc:894
void VR_PickupObj_Mark (float xKind)
{
	QCPP_ENTERF(827, 2);
	int ternary;
	// if(xKind == QVR_PICKUPOBJ_ARMOUR ? !cvar_hget(cvarh_vr_armor_wear) : !cvar_hget(cvarh_vr_item_objects))
	if (xKind == G->TRUE_)
	{
		ternary = QI(!qbi::cvar_hget(G->cvarh_vr_armor_wear));
	}
	else
	{
		ternary = QI(!qbi::cvar_hget(G->cvarh_vr_item_objects));
	}
	if (ternary)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.vr_pickup_obj = xKind;
	QSETF(G->self, fld::vr_pickup_obj, 98937, xKind);
	// self.think2 = VR_PickupObj_Place;
	QSETI(G->self, fld::think2, 98939, G->VR_PickupObj_Place);
	// self.nextthink2 = time + 0.3; // just after PlaceItem
	QSETF(G->self, fld::nextthink2, 98942, G->time + 0.300000012f);
	// };
	QCPP_LEAVE(); return;
}

// items.qc:909
void VR_PickupObj_Place ()
{
	QCPP_ENTERF(828, 3);
	float s, ternary, floorZ, h, ternary_77512;
	int t4 = I(78225); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 lo, hi, o;
	// if(self.model == string_null)
	if (QCPP_SEQ(E(G->self)->model, G->string_null))
	{
		// self.nextthink2 = time + 0.5; // not spawned yet (a trigger spawns it)
		QSETF(G->self, fld::nextthink2, 98949, G->time + 0.5f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.think == PlaceItem)
	if (E(G->self)->think == G->PlaceItem)
	{
		// self.nextthink2 = time + 0.05;
		QSETF(G->self, fld::nextthink2, 98956, G->time + 0.0500000007f);
		// return;
		QCPP_LEAVE(); return;
	}
	// float s = cvar_hget((self.vr_pickup_obj == QVR_PICKUPOBJ_ARMOUR && !VR_Armor_IsShard(self)) ? cvarh_vr_armor_scale
	t0 = QI(E(G->self)->vr_pickup_obj == G->TRUE_);
	if (t0)
	{
		t4 = QI(!qc::VR_Armor_IsShard(G->self));
	}
	if (QF(t0) && QF(t4))
	{
		ternary = G->cvarh_vr_armor_scale;
		// : cvarh_vr_pickup_scale);
	}
	else
	{
		ternary = G->cvarh_vr_pickup_scale;
	}
	s = qbi::cvar_hget(ternary);
	// if(s <= 0 || self.vr_pickup_spin) // (a weapon drawn as its prop: at its size, as the weapon dropped is)
	if ((s <= 0.0f) || E(G->self)->vr_pickup_spin)
	{
		// s = 1;
		s = 1.0f;
	}
	// float floorZ = self.origin_z + self.mins_z; // PlaceItem dropped its box onto the floor
	floorZ = E(G->self)->origin.z + E(G->self)->mins.z;
	// VR_ScaleUtil_SetScale(self, VR_ScaleUtil_GetUniformScaleVector(s));
	QSETV(OFS_RETURN, qc::VR_ScaleUtil_GetUniformScaleVector(s));
	qc::VR_ScaleUtil_SetScale(G->self, QV(OFS_RETURN));
	// self.model_scale_origin = '0 0 0';
	QSETV3(G->self, fld::model_scale_origin, 98986, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.model_offset = '0 0 0';
	QSETV3(G->self, fld::model_offset, 98988, glm::vec3(0.0f, 0.0f, 0.0f));
	// vector lo = modelbounds(self, 0) * s;
	lo = QBUILTINV(qb::modelbounds, G->self, 0.0f) * s;
	// vector hi = modelbounds(self, 1) * s;
	hi = QBUILTINV(qb::modelbounds, G->self, 1.0f) * s;
	// if(self.vr_pickup_spin)
	if (E(G->self)->vr_pickup_spin != 0.0f)
	{
		// self.model_offset = modeloffsetto(self, '0 0 0');
		QBUILTIN(qb::modeloffsetto, G->self, glm::vec3(0.0f, 0.0f, 0.0f));
		QSETV3(G->self, fld::model_offset, 99004, QV(OFS_RETURN));
		// lo = drawnbounds(self, 0);
		lo = QBUILTINV(qb::drawnbounds, G->self, 0.0f);
		// hi = drawnbounds(self, 1);
		hi = QBUILTINV(qb::drawnbounds, G->self, 1.0f);
	}
	// setsize(self, lo, hi);
	QBUILTIN(qb::setsize, G->self, lo, hi);
	// float h = cvar_hget(cvarh_vr_item_float_height);
	h = qbi::cvar_hget(G->cvarh_vr_item_float_height);
	// self.vr_wear_floats = FALSE;
	QSETF(G->self, fld::vr_wear_floats, 99021, 0.0f);
	// if(self.movetype == MOVETYPE_NONE || h > 0)
	if ((E(G->self)->movetype == G->cVR_OffHand) || (h > 0.0f))
	{
		// self.vr_wear_floats = TRUE;
		QSETF(G->self, fld::vr_wear_floats, 99028, G->TRUE_);
	}
	// if(self.movetype != MOVETYPE_NONE)
	if (E(G->self)->movetype != G->cVR_OffHand)
	{
		// vector o = self.origin;
		o = E(G->self)->origin;
		// o_z = h > 0 ? floorZ + h - (lo_z + hi_z) * 0.5 : floorZ - lo_z + 0.25;
		if (h > 0.0f)
		{
			ternary_77512 = (floorZ + h) - ((lo.z + hi.z) * 0.5f);
		}
		else
		{
			ternary_77512 = (floorZ - lo.z) + 0.25f;
		}
		o.z = ternary_77512;
		// setorigin(self, o);
		QBUILTIN(qb::setorigin, G->self, o);
	}
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 99048, E(G->self)->origin);
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 99051, E(G->self)->angles);
	// self.rad_time = -999;
	QSETF(G->self, fld::rad_time, 99053, -999.0f);
	// MakeGrabbable(self);
	qc::MakeGrabbable(G->self);
	// self.flags |= FL_FORCEGRABBABLE;
	QSETF(G->self, fld::flags, 99059, (float)((int)E(G->self)->flags | (int)G->FL_FORCEGRABBABLE_));
	// self.solid = SOLID_NOT_BUT_TOUCHABLE;
	QSETF(G->self, fld::solid, 99061, G->AID_LAVA_NAILS_);
	// self.throwhit = QVR_THROWHIT_HIT;
	QSETF(G->self, fld::throwhit, 99063, G->TRUE_);
	// SetThrownWeaponDealDamage(self, FALSE);
	qc::SetThrownWeaponDealDamage(G->self, G->cVR_OffHand);
	// SetThrownWeaponDisappearOnHit(self, FALSE);
	qc::SetThrownWeaponDisappearOnHit(G->self, G->cVR_OffHand);
	// self.think = forcegrabbable_item_think;
	QSETI(G->self, fld::think, 99071, G->forcegrabbable_item_think);
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 99074, G->time + 0.0199999996f);
	// self.touch = forcegrabbable_touch;
	QSETI(G->self, fld::touch, 99076, G->forcegrabbable_touch);
	// self.owner = world;
	QSETI(G->self, fld::owner, 99078, G->world);
	// VR_Carry_Setup(self);
	qc::VR_Carry_Setup(G->self);
	// self.handtouch = VR_PickupObj_Handtouch;
	QSETI(G->self, fld::handtouch, 99082, G->VR_PickupObj_Handtouch);
	// self.vr_wearable = self.vr_pickup_obj == QVR_PICKUPOBJ_ARMOUR;
	QSETF(G->self, fld::vr_wearable, 99086, E(G->self)->vr_pickup_obj == G->TRUE_);
	// if(self.vr_wear_floats)
	if (E(G->self)->vr_wear_floats != 0.0f)
	{
		// self.movetype = MOVETYPE_NONE; // until a hand takes it or knocks it (VR_Carry_Loose)
		QSETF(G->self, fld::movetype, 99091, 0.0f);
		// self.vr_rigid = 0;             // spins as a pickup meanwhile
		QSETF(G->self, fld::vr_rigid, 99093, 0.0f);
	}
	// dprint("pickup: "); dprint(self.classname); dprint(" an object at "); dprint(vtos(self.origin));
	QBUILTIN(qb::dprint, QSTR(53904, "pickup: "));
	QBUILTIN(qb::dprint, QF(E(G->self)->classname));
	QBUILTIN(qb::dprint, QSTR(53920, " an object at "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
	// dprint(", box "); dprint(vtos(self.mins)); dprint(" "); dprint(vtos(self.maxs)); dprint("\n");
	QBUILTIN(qb::dprint, QSTR(53921, ", box "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->mins));
	QBUILTIN(qb::dprint, QSTR(53739, " "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->maxs));
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// };
	QCPP_LEAVE(); return;
}

// items.qc:994
void impl_equipment_armor (float xSkin)
{
	QCPP_ENTERF(829, 3);
	// impl_equipment_item("progs/armor.mdl", 20);
	qc::impl_equipment_item(QSTR(53922, "progs/armor.mdl"), 20.0f);
	// self.handtouch = armor_touch;
	QSETI(G->self, fld::handtouch, 99123, G->armor_touch);
	// self.skin = xSkin;
	QSETF(G->self, fld::skin, 99125, xSkin);
	// setsize(self, '-11 -11 0', '11 11 31');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-11.0f, -11.0f, 0.0f), glm::vec3(11.0f, 11.0f, 31.0f));
	// StartItem();
	qc::StartItem();
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_ARMOUR);
	qc::VR_PickupObj_Mark(G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED item_armor1 (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1007
void item_armor1 ()
{
	QCPP_ENTERF(830, 2);
	// impl_equipment_armor(0);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(99136, 1, qct::impl_equipment_armor);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED item_armor2 (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1014
void item_armor2 ()
{
	QCPP_ENTERF(831, 2);
	// impl_equipment_armor(1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(99139, 1, qct::impl_equipment_armor);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED item_armorInv (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1021
void item_armorInv ()
{
	QCPP_ENTERF(832, 2);
	// impl_equipment_armor(2);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(99142, 1, qct::impl_equipment_armor);
	// }
	QCPP_LEAVE(); return;
}

// items.qc:1026
void item_armorinv ()
{
	QCPP_ENTERF(833, 1);
	// item_armorInv();
	QCPP_CALL(99144, 0, qct::item_armorInv);
	// }
	QCPP_LEAVE(); return;
}

// items.qc:1039
void bound_other_ammo ()
{
	QCPP_ENTERF(834, 3);
	// other.ammo_shells = min(other.ammo_shells, VR_MaxAmmo(other, AID_SHELLS));
	F(OFS_RETURN) = qc::VR_MaxAmmo(G->other, G->TRUE_);
	F(OFS_RETURN) = qbi::min_(E(G->other)->ammo_shells, F(OFS_RETURN));
	QSETF(G->other, fld::ammo_shells, 99152, F(OFS_RETURN));
	// other.ammo_nails = min(other.ammo_nails, VR_MaxAmmo(other, AID_NAILS));
	F(OFS_RETURN) = qc::VR_MaxAmmo(G->other, G->VR_ATT_DAGGER_);
	F(OFS_RETURN) = qbi::min_(E(G->other)->ammo_nails, F(OFS_RETURN));
	QSETF(G->other, fld::ammo_nails, 99160, F(OFS_RETURN));
	// other.ammo_rockets = min(other.ammo_rockets, VR_MaxAmmo(other, AID_ROCKETS));
	F(OFS_RETURN) = qc::VR_MaxAmmo(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	F(OFS_RETURN) = qbi::min_(E(G->other)->ammo_rockets, F(OFS_RETURN));
	QSETF(G->other, fld::ammo_rockets, 99168, F(OFS_RETURN));
	// other.ammo_cells = min(other.ammo_cells, VR_MaxAmmo(other, AID_CELLS));
	F(OFS_RETURN) = qc::VR_MaxAmmo(G->other, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	F(OFS_RETURN) = qbi::min_(E(G->other)->ammo_cells, F(OFS_RETURN));
	QSETF(G->other, fld::ammo_cells, 99176, F(OFS_RETURN));
	// other.ammo_lava_nails = min(other.ammo_lava_nails, VR_MaxAmmo(other, AID_LAVA_NAILS));
	F(OFS_RETURN) = qc::VR_MaxAmmo(G->other, G->AID_LAVA_NAILS_);
	F(OFS_RETURN) = qbi::min_(E(G->other)->ammo_lava_nails, F(OFS_RETURN));
	QSETF(G->other, fld::ammo_lava_nails, 99184, F(OFS_RETURN));
	// other.ammo_multi_rockets = min(other.ammo_multi_rockets, VR_MaxAmmo(other, AID_MULTI_ROCKETS));
	F(OFS_RETURN) = qc::VR_MaxAmmo(G->other, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	F(OFS_RETURN) = qbi::min_(E(G->other)->ammo_multi_rockets, F(OFS_RETURN));
	QSETF(G->other, fld::ammo_multi_rockets, 99192, F(OFS_RETURN));
	// other.ammo_plasma = min(other.ammo_plasma, VR_MaxAmmo(other, AID_PLASMA));
	F(OFS_RETURN) = qc::VR_MaxAmmo(G->other, G->AID_PLASMA_);
	F(OFS_RETURN) = qbi::min_(E(G->other)->ammo_plasma, F(OFS_RETURN));
	QSETF(G->other, fld::ammo_plasma, 99200, F(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// items.qc:1060
void weapon_touch ()
{
	QCPP_ENTERF(835, 2);
	float hadammo, leave, touchinghandIsBody, weaponId, ternary, ammoId, clip, touchinghand, t0, t1, t2, t4;
	int stemp;
	// touchinghandIsBody = VRIsTouchingHandFake(other);
	touchinghandIsBody = qc::VRIsTouchingHandFake(G->other);
	// if(other.ishuman && !touchinghandIsBody)
	t0 = E(G->other)->ishuman;
	if (t0 && (!touchinghandIsBody))
	{
		// if(!VR_HandGrabUtil_IsHandGrabbing(other, VRGetTouchingHand(other)) ||
		t0 = qc::VRGetTouchingHand(G->other);
		t1 = E(G->other)->vrbits0;
		t0 = !(((!(!(float)((int)t1 & (int)G->FL_CLIENT_))) * (t0 != G->cVR_OffHand)) + ((!(!(float)((int)E(G->other)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (t0 == G->cVR_OffHand)));
		if (!QI(t0))
		{
			// !VR_Hand_Free(other, VRGetTouchingHand(other), VR_HANDFREE_LOCKED))
			F(OFS_RETURN) = qc::VRGetTouchingHand(G->other);
			t1 = !qc::VR_Hand_Free(G->other, F(OFS_RETURN), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		if (t0 || t1)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(other.ishuman && touchinghandIsBody &&
	}
	t0 = E(G->other)->ishuman;
	t1 = t0 != 0.0f;
	t0 = t0 && touchinghandIsBody;
	if (QI(t0))
	{
		// !VR_Hand_Free(other, cVR_MainHand, VR_HANDFREE_LOCKED) &&
		t1 = !qc::VR_Hand_Free(G->other, G->TRUE_, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// !VR_Hand_Free(other, cVR_OffHand, VR_HANDFREE_LOCKED))
		t1 = !qc::VR_Hand_Free(G->other, G->cVR_OffHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (t0 && t1)
	{
		// return; // (a hand must be free: what the body touches isn't put in a holster or dropped for it)
		QCPP_LEAVE(); return;
	}
	// if(deathmatch == 2 || coop)
	if ((G->deathmatch == 2.0f) || G->coop)
	{
		// leave = 1;
		leave = 1.0f;
		// else
		// leave = 0;
	}
	else
	{
		leave = 0.0f;
		// weaponId = (self.weapon > WID_FIST && self.weapon <= WID_LAST) ? self.weapon : WeaponClassNameToWeaponId(self.classname);
	}
	t0 = E(G->self)->weapon > 0.0f;
	if (QI(t0))
	{
		t1 = E(G->self)->weapon <= 31.0f;
	}
	if (t0 && t1)
	{
		ternary = E(G->self)->weapon;
	}
	else
	{
		ternary = qc::WeaponClassNameToWeaponId(QI(QF(E(G->self)->classname)));
	}
	weaponId = ternary;
	// if(weaponId == WID_FIST)
	if (weaponId == 0.0f)
	{
		// objerror("weapon_touch: unknown classname");
		QBUILTIN(qb::objerror, QSTR(53929, "weapon_touch: unknown classname"));
	}
	// if(VR_Run_RefusesPickup(weaponId)) return; // the run's mutators: Melee Only leaves guns (vr_run.qc)
	t0 = qc::VR_Run_RefusesPickup(weaponId) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(leave && VR_WeaponUtil_EntHasWeapon(other, weaponId) && !DW_PickupNewVariant(self, other))
	if (leave != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_WeaponUtil_EntHasWeapon(G->other, weaponId);
	}
	t0 = leave && F(OFS_RETURN);
	if (QI(t0))
	{
		t1 = !qc::DW_PickupNewVariant(G->self, G->other);
	}
	if (t0 && t1)
	{
		// return; // (a variant he doesn't own yet, as Dwell's Crystal Lance with a lightning gun: taken)
		QCPP_LEAVE(); return;
	}
	// ammoId = WeaponIdToAmmoId(weaponId, 0 /* weaponflags ./);
	ammoId = qc::WeaponIdToAmmoId(weaponId, 0.0f);
	// if(ammoId != AID_NONE) // AD support: the Shadow Axe's pickup (weapon_upgrade_axe) is an axe: no ammo
	if (ammoId != G->cVR_OffHand)
	{
		// hadammo = VR_AmmoUtil_GetAmmoCountByAmmoId(other, ammoId);
		hadammo = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->other, ammoId);
		// hadammo + WeaponIdToInitialAmmoCount(weaponId));
		t0 = hadammo + qc::WeaponIdToInitialAmmoCount(weaponId);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId(G->other, ammoId, t0);
	}
	// item_taken = TRUE; // (itemTouch: its targets fire; in coop and deathmatch 2 it stays, taken by this player)
	G->item_taken = G->TRUE_;
	// VRItemPickupHaptic(other);
	qc::VRItemPickupHaptic(G->other);
	// sprint(other, "You got the ");
	qc::sprint(G->other, QSTR(53930, "You got the "));
	// sprint(other, self.netname);
	qc::sprint(G->other, QI(QF(E(G->self)->netname)));
	// sprint(other, "\n");
	qc::sprint(G->other, QSTR(53510, "\n"));
	// VR_SoundVaried(other, CHAN_ITEM, "weapons/pkup.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(53931, "weapons/pkup.wav"), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// bound_other_ammo();
	qc::bound_other_ammo();
	// float clip = 0;
	clip = 0.0f;
	// if(other.ishuman && VRIsWeaponReloadingEnabledForWeapon(other, weaponId))
	t0 = E(G->other)->ishuman;
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VRIsWeaponReloadingEnabledForWeapon(G->other, weaponId);
	}
	if (t0 && F(OFS_RETURN))
	{
		// clip = max(0, min(WeaponIdToBaseClipSize(weaponId), VR_AmmoUtil_GetAmmoCountByAmmoId(other, ammoId)));
		F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(weaponId);
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(G->other, ammoId);
		clip = qbi::max_(0.0f, qbi::min_(t0, F(OFS_RETURN)));
		// VR_AmmoUtil_DelAmmoCountByAmmoId(other, ammoId, clip);
		qc::VR_AmmoUtil_DelAmmoCountByAmmoId(G->other, ammoId, clip);
	}
	// VR_WeaponUtil_EntAddWeapon(other, weaponId);
	qc::VR_WeaponUtil_EntAddWeapon(G->other, weaponId);
	// DW_PickupOwned(self, other); // a mod weapon's variant his from now on, with or without a hand for it (a bot's too)
	qc::DW_PickupOwned(G->self, G->other);
	// stemp = self;
	stemp = G->self;
	// self = other;
	G->self = G->other;
	// if(touchinghandIsBody)
	if (touchinghandIsBody != 0.0f)
	{
		// if(other.ishuman)
		if (E(G->other)->ishuman != 0.0f)
		{
			// if(VR_Hand_Free(other, cVR_MainHand, VR_HANDFREE_LOCKED))
			t0 = qc::VR_Hand_Free(G->other, G->TRUE_, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f;
			if (QI(t0))
			{
				// VRGiveEntWeapon(other, cVR_MainHand, weaponId, 0, clip);
				qc::VRGiveEntWeapon(G->other, G->TRUE_, weaponId, 0.0f, clip);
				// AD_UpgradeGiven(stemp, other, cVR_MainHand); // AD support: an upgrade's on the weapon it gives
				qc::AD_UpgradeGiven(stemp, G->other, G->TRUE_);
				// DW_VariantGiven(stemp, other, cVR_MainHand); // Dwell's weapons: their variant
				qc::DW_VariantGiven(stemp, G->other, G->TRUE_);
				// W_SetCurrentAmmoFor(cVR_MainHand);
				qc::W_SetCurrentAmmoFor(G->TRUE_);
				// else if(VR_Hand_Free(other, cVR_OffHand, VR_HANDFREE_LOCKED))
			}
			else
			{
				t0 = qc::VR_Hand_Free(G->other, G->cVR_OffHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f;
				if (QI(t0))
				{
					// VRGiveEntWeapon(other, cVR_OffHand, weaponId, 0, clip);
					qc::VRGiveEntWeapon(G->other, G->cVR_OffHand, weaponId, 0.0f, clip);
					// AD_UpgradeGiven(stemp, other, cVR_OffHand); // AD support
					qc::AD_UpgradeGiven(stemp, G->other, G->cVR_OffHand);
					// DW_VariantGiven(stemp, other, cVR_OffHand); // Dwell's weapons
					qc::DW_VariantGiven(stemp, G->other, G->cVR_OffHand);
					// W_SetCurrentAmmoFor(cVR_OffHand);
					qc::W_SetCurrentAmmoFor(G->cVR_OffHand);
					// else
					// bprint("BUG: Attempting to pick weapon with no hands free.");
				}
				else
				{
					QBUILTIN(qb::bprint, QSTR(53932, "BUG: Attempting to pick weapon with no hands free."));
					// else
					// VRGetEntWeapon(other, cVR_MainHand),
				}
			}
		}
		else
		{
			t0 = E(G->other)->weapon;
			t4 = t0 + (E(G->other)->weapon2 * 0.0f);
			// VRGetEntWeaponFlags(other, cVR_MainHand));
			t2 = E(G->other)->weaponflags;
			qc::DropWeaponInHand(G->other, G->TRUE_, t4, t2 + (E(G->other)->weaponflags2 * 0.0f));
			// else
			// touchinghand = VRGetTouchingHand(other);
		}
	}
	else
	{
		touchinghand = qc::VRGetTouchingHand(G->other);
		// if(!VRIsHandEmpty(other, touchinghand))
		t4 = qc::VRIsHandEmpty(G->other, touchinghand);
		if (!QI(t4))
		{
			// bprint("BUG: Attempting to pick weapon with full hand.");
			QBUILTIN(qb::bprint, QSTR(53933, "BUG: Attempting to pick weapon with full hand."));
		}
		// VRGiveEntWeapon(other, touchinghand, weaponId, 0, clip);
		qc::VRGiveEntWeapon(G->other, touchinghand, weaponId, 0.0f, clip);
		// AD_UpgradeGiven(stemp, other, touchinghand); // AD support: an upgrade's on the weapon it gives
		qc::AD_UpgradeGiven(stemp, G->other, touchinghand);
		// DW_VariantGiven(stemp, other, touchinghand); // Dwell's weapons: their variant
		qc::DW_VariantGiven(stemp, G->other, touchinghand);
		// W_SetCurrentAmmoFor(touchinghand);
		qc::W_SetCurrentAmmoFor(touchinghand);
		// self = stemp;
	}
	G->self = stemp;
	// if(leave)
	if (leave != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.model = string_null;
	QSETI(G->self, fld::model, 99473, G->string_null);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 99475, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// items.qc:1215
void VR_WeaponPickup_Centre ()
{
	QCPP_ENTERF(836, 5);
	glm::vec3 lo;
	// self.model_offset = modeloffsetto(self, '0 0 1' * self.vr_pickup_mid);
	QBUILTIN(qb::modeloffsetto, G->self, glm::vec3(0.0f, 0.0f, 1.0f) * E(G->self)->vr_pickup_mid);
	QSETV3(G->self, fld::model_offset, 99483, QV(OFS_RETURN));
	// vector lo = drawnbounds(self, 0);
	lo = QBUILTINV(qb::drawnbounds, G->self, 0.0f);
	// if(lo_z < -3)
	if (lo.z < -3.0f)
	{
		// self.model_offset = modeloffsetto(self, '0 0 1' * (self.vr_pickup_mid - 3 - lo_z));
		QBUILTIN(qb::modeloffsetto, G->self, glm::vec3(0.0f, 0.0f, 1.0f) * ((E(G->self)->vr_pickup_mid - 3.0f) - lo.z));
		QSETV3(G->self, fld::model_offset, 99498, QV(OFS_RETURN));
	}
	// }
	QCPP_LEAVE(); return;
}

// items.qc:1225
void weapon_item_think ()
{
	QCPP_ENTERF(837, 3);
	// if(self.vr_pickup_spin == 1 && !self.vr_pickup_obj)
	if (E(G->self)->vr_pickup_spin == 1.0f && !E(G->self)->vr_pickup_obj)
	{
		// VR_WeaponPickup_Centre();
		qc::VR_WeaponPickup_Centre();
		// self.vr_pickup_spin = 2; // (centred with the weapon models' scale)
		QSETF(G->self, fld::vr_pickup_spin, 99509, 2.0f);
	}
	// if(self.model != string_null)
	if (QI(QCPP_SNE(E(G->self)->model, G->string_null)))
	{
		// particle2(self.origin, '0 0 0', QVR_PARTICLE_PRESET_GUNPICKUP, 1);
		QBUILTIN(qb::particle2, E(G->self)->origin, glm::vec3(0.0f, 0.0f, 0.0f), G->FL_CLIENT_, 1.0f);
		// self.nextthink2 = time + 0.25;
		QSETF(G->self, fld::nextthink2, 99520, G->time + 0.25f);
	}
	// }
	QCPP_LEAVE(); return;
}

// items.qc:1246
void VR_WeaponPickup_SetModel (int xClassic, float xWeaponId)
{
	QCPP_ENTERF(838, 3);
	float t3 = F(78229); // (read before written on a path: the VM's slot)
	float hasProp, hasClassic, cs, ternary;
	int prop, ternary_77512, t0;
	glm::vec3 clo, chi;
	// string prop = WeaponIdToModel(xWeaponId, 0);
	prop = qc::WeaponIdToModel(xWeaponId, 0.0f);
	// float hasProp = fileexists(prop);
	hasProp = QBUILTINF(qb::fileexists, prop);
	// float hasClassic = fileexists(xClassic);
	hasClassic = QBUILTINF(qb::fileexists, xClassic);
	// self.vr_pickup_mid = 8;
	QSETF(G->self, fld::vr_pickup_mid, 99533, 8.0f);
	// if(hasClassic)
	if (hasClassic != 0.0f)
	{
		// precache_model(xClassic);
		QBUILTIN(qb::precache_model, xClassic);
		// setmodel(self, xClassic);
		QBUILTIN(qb::setmodel, G->self, xClassic);
		// vector clo = modelbounds(self, 0);
		clo = QBUILTINV(qb::modelbounds, G->self, 0.0f);
		// vector chi = modelbounds(self, 1);
		chi = QBUILTINV(qb::modelbounds, G->self, 1.0f);
		// float cs = cvar_hget(cvarh_vr_pickup_scale); // (the classic model drawn at it: VRScalePickup)
		cs = qbi::cvar_hget(G->cvarh_vr_pickup_scale);
		// self.vr_pickup_mid = (clo_z + chi_z) * 0.5 * (cs > 0 ? cs : 1);
		t0 = QI((clo.z + chi.z) * 0.5f);
		if (cs > 0.0f)
		{
			ternary = cs;
		}
		else
		{
			ternary = 1.0f;
		}
		t3 = QF(QCPP_ADDRESS(G->self, fld::vr_pickup_mid, 99561));
		QCPP_STOREP(QI(t3), QI(QF(t0) * ternary));
	}
	// if(hasProp)
	if (hasProp != 0.0f)
	{
		// precache_model(prop);
		QBUILTIN(qb::precache_model, prop);
	}
	// self.vr_pickup_spin = 0;
	QSETF(G->self, fld::vr_pickup_spin, 99567, 0.0f);
	// self.model_offset = '0 0 0';
	QSETV3(G->self, fld::model_offset, 99569, glm::vec3(0.0f, 0.0f, 0.0f));
	// if(!hasProp || (hasClassic && !cvar_hget(cvarh_vr_pickup_prop_models)))
	t0 = QI(!hasProp);
	if (!t0)
	{
		t3 = hasClassic != 0.0f;
		if (QI(t3))
		{
			t3 = !qbi::cvar_hget(G->cvarh_vr_pickup_prop_models);
		}
		t3 = hasClassic && t3;
	}
	if (QF(t0) || t3)
	{
		// setmodel(self, hasClassic ? xClassic : prop);
		if (hasClassic != 0.0f)
		{
			ternary_77512 = xClassic;
		}
		else
		{
			ternary_77512 = prop;
		}
		QBUILTIN(qb::setmodel, G->self, ternary_77512);
		// return;
		QCPP_LEAVE(); return;
	}
	// setmodel(self, prop);
	QBUILTIN(qb::setmodel, G->self, prop);
	// self.vr_pickup_spin = 1;
	QSETF(G->self, fld::vr_pickup_spin, 99593, 1.0f);
	// VR_WeaponPickup_Centre();
	qc::VR_WeaponPickup_Centre();
	// }
	QCPP_LEAVE(); return;
}

// items.qc:1279
void impl_weapon_item (int xModelName, float xWeaponId)
{
	QCPP_ENTERF(839, 2);
	float t0;
	// if(!VR_Pack_WeaponAvailable(xWeaponId)) { remove(self); return; }
	t0 = qc::VR_Pack_WeaponAvailable(xWeaponId);
	if (!QI(t0))
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// VR_WeaponPickup_SetModel(xModelName, xWeaponId);
	qc::VR_WeaponPickup_SetModel(xModelName, xWeaponId);
	// self.weapon = xWeaponId;
	QSETF(G->self, fld::weapon, 99607, xWeaponId);
	// self.vr_itemId = WeaponIdToItemId(self.weapon);
	F(OFS_RETURN) = qc::WeaponIdToItemId(E(G->self)->weapon);
	QSETF(G->self, fld::vr_itemId, 99611, F(OFS_RETURN));
	// self.netname = WeaponIdToWeaponName(self.weapon);
	I(OFS_RETURN) = qc::WeaponIdToWeaponName(E(G->self)->weapon);
	QSETI(G->self, fld::netname, 99615, I(OFS_RETURN));
	// self.handtouch = weapon_touch;
	QSETI(G->self, fld::handtouch, 99617, G->weapon_touch);
	// self.think2 = weapon_item_think;
	QSETI(G->self, fld::think2, 99619, G->weapon_item_think);
	// self.nextthink2 = time + 0.05;
	QSETF(G->self, fld::nextthink2, 99622, G->time + 0.0500000007f);
	// setsize(self, '-8 -8 -4', '8 8 38');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -8.0f, -4.0f), glm::vec3(8.0f, 8.0f, 38.0f));
	// if(deathmatch) { self.wait = 30; }
	if (G->deathmatch != 0.0f)
	{
		QSETF(G->self, fld::wait, 99630, 30.0f);
	}
	// StartItem();
	qc::StartItem();
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_WEAPON);
	qc::VR_PickupObj_Mark(G->VR_ATT_DAGGER_);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED weapon_shotgun (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1298
void weapon_shotgun ()
{
	QCPP_ENTERF(840, 3);
	// impl_weapon_item("progs/g_shot0.mdl", WID_SHOTGUN);
	I(OFS_PARM0) = QSTR(53940, "progs/g_shot0.mdl");
	F(OFS_PARM1) = 4.0f;
	QCPP_CALL(99638, 2, qct::impl_weapon_item);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED weapon_supershotgun (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1306
void weapon_supershotgun ()
{
	QCPP_ENTERF(841, 3);
	// impl_weapon_item("progs/g_shot.mdl", WID_SUPER_SHOTGUN);
	I(OFS_PARM0) = QSTR(53941, "progs/g_shot.mdl");
	F(OFS_PARM1) = 5.0f;
	QCPP_CALL(99642, 2, qct::impl_weapon_item);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED weapon_nailgun (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1313
void weapon_nailgun ()
{
	QCPP_ENTERF(842, 3);
	// impl_weapon_item("progs/g_nail.mdl", WID_NAILGUN);
	I(OFS_PARM0) = QSTR(53942, "progs/g_nail.mdl");
	F(OFS_PARM1) = 6.0f;
	QCPP_CALL(99646, 2, qct::impl_weapon_item);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED weapon_supernailgun (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1320
void weapon_supernailgun ()
{
	QCPP_ENTERF(843, 3);
	// impl_weapon_item("progs/g_nail2.mdl", WID_SUPER_NAILGUN);
	I(OFS_PARM0) = QSTR(53943, "progs/g_nail2.mdl");
	F(OFS_PARM1) = 7.0f;
	QCPP_CALL(99650, 2, qct::impl_weapon_item);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED weapon_grenadelauncher (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1327
void weapon_grenadelauncher ()
{
	QCPP_ENTERF(844, 3);
	// impl_weapon_item("progs/g_rock.mdl", WID_GRENADE_LAUNCHER);
	I(OFS_PARM0) = QSTR(53944, "progs/g_rock.mdl");
	F(OFS_PARM1) = 8.0f;
	QCPP_CALL(99654, 2, qct::impl_weapon_item);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED weapon_rocketlauncher (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1334
void weapon_rocketlauncher ()
{
	QCPP_ENTERF(845, 3);
	// impl_weapon_item("progs/g_rock2.mdl", WID_ROCKET_LAUNCHER);
	I(OFS_PARM0) = QSTR(53945, "progs/g_rock2.mdl");
	F(OFS_PARM1) = 10.0f;
	QCPP_CALL(99658, 2, qct::impl_weapon_item);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED weapon_lightning (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1341
void weapon_lightning ()
{
	QCPP_ENTERF(846, 3);
	// impl_weapon_item("progs/g_light.mdl", WID_LIGHTNING);
	I(OFS_PARM0) = QSTR(53946, "progs/g_light.mdl");
	F(OFS_PARM1) = 11.0f;
	QCPP_CALL(99662, 2, qct::impl_weapon_item);
	// }
	QCPP_LEAVE(); return;
}

// items.qc:1355
void ammo_touch ()
{
	QCPP_ENTERF(847, 3);
	float t1 = F(78229); // (read before written on a path: the VM's slot)
	int stemp, t0;
	// if (self.model == string_null || self.solid == SOLID_NOT)
	t0 = QI(QCPP_SEQ(E(G->self)->model, G->string_null));
	if (!t0)
	{
		t1 = E(G->self)->solid == G->cVR_OffHand;
	}
	if (QF(t0) || t1)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(VR_Run_RefusesEnt(self)) return; // Melee Only: no rounds for a gun you can't hold (vr_run_meleeonly.qc)
	t0 = QI(qc::VR_Run_RefusesEnt(G->self) != 0.0f);
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// if(self.weapon == AID_SHELLS)
	if (E(G->self)->weapon == G->TRUE_)
	{
		// if(other.ammo_shells >= VR_MaxAmmo(other, AID_SHELLS)) { return; }
		t0 = QI(E(G->other)->ammo_shells);
		t0 = QI(QF(t0) >= qc::VR_MaxAmmo(G->other, G->TRUE_));
		if (t0)
		{
			QCPP_LEAVE(); return;
		}
		// other.ammo_shells = other.ammo_shells + self.aflag;
		t0 = QI(E(G->other)->ammo_shells + E(G->self)->aflag);
		QSETF(G->other, fld::ammo_shells, 99690, QF(t0));
		// else if(self.weapon == AID_NAILS)
	}
	else if (E(G->self)->weapon == G->VR_ATT_DAGGER_)
	{
		// if(other.ammo_nails >= VR_MaxAmmo(other, AID_NAILS)) { return; }
		t0 = QI(E(G->other)->ammo_nails);
		t0 = QI(QF(t0) >= qc::VR_MaxAmmo(G->other, G->VR_ATT_DAGGER_));
		if (t0)
		{
			QCPP_LEAVE(); return;
		}
		// other.ammo_nails = other.ammo_nails + self.aflag;
		t0 = QI(E(G->other)->ammo_nails + E(G->self)->aflag);
		QSETF(G->other, fld::ammo_nails, 99706, QF(t0));
		// else if(self.weapon == AID_ROCKETS)
	}
	else if (E(G->self)->weapon == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if(other.ammo_rockets >= VR_MaxAmmo(other, AID_ROCKETS)) { return; }
		t0 = QI(E(G->other)->ammo_rockets);
		t0 = QI(QF(t0) >= qc::VR_MaxAmmo(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_));
		if (t0)
		{
			QCPP_LEAVE(); return;
		}
		// other.ammo_rockets = other.ammo_rockets + self.aflag;
		t0 = QI(E(G->other)->ammo_rockets + E(G->self)->aflag);
		QSETF(G->other, fld::ammo_rockets, 99722, QF(t0));
		// else if(self.weapon == AID_CELLS)
	}
	else if (E(G->self)->weapon == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if(other.ammo_cells >= VR_MaxAmmo(other, AID_CELLS)) { return; }
		t0 = QI(E(G->other)->ammo_cells);
		t0 = QI(QF(t0) >= qc::VR_MaxAmmo(G->other, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		if (t0)
		{
			QCPP_LEAVE(); return;
		}
		// other.ammo_cells = other.ammo_cells + self.aflag;
		t0 = QI(E(G->other)->ammo_cells + E(G->self)->aflag);
		QSETF(G->other, fld::ammo_cells, 99738, QF(t0));
		// else if(self.weapon == AID_LAVA_NAILS)
	}
	else if (E(G->self)->weapon == G->AID_LAVA_NAILS_)
	{
		// if(other.ammo_lava_nails >= VR_MaxAmmo(other, AID_LAVA_NAILS)) { return; }
		t0 = QI(E(G->other)->ammo_lava_nails);
		t0 = QI(QF(t0) >= qc::VR_MaxAmmo(G->other, G->AID_LAVA_NAILS_));
		if (t0)
		{
			QCPP_LEAVE(); return;
		}
		// other.ammo_lava_nails = other.ammo_lava_nails + self.aflag;
		t0 = QI(E(G->other)->ammo_lava_nails + E(G->self)->aflag);
		QSETF(G->other, fld::ammo_lava_nails, 99754, QF(t0));
		// else if(self.weapon == AID_MULTI_ROCKETS)
	}
	else if (E(G->self)->weapon == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// if(other.ammo_multi_rockets >= VR_MaxAmmo(other, AID_MULTI_ROCKETS)) { return; }
		t0 = QI(E(G->other)->ammo_multi_rockets);
		t0 = QI(QF(t0) >= qc::VR_MaxAmmo(G->other, G->QVR_HS_RIGHT_HIP_HOLSTER_));
		if (t0)
		{
			QCPP_LEAVE(); return;
		}
		// other.ammo_multi_rockets = other.ammo_multi_rockets + self.aflag;
		t0 = QI(E(G->other)->ammo_multi_rockets + E(G->self)->aflag);
		QSETF(G->other, fld::ammo_multi_rockets, 99770, QF(t0));
		// else if(self.weapon == AID_PLASMA)
	}
	else if (E(G->self)->weapon == G->AID_PLASMA_)
	{
		// if(other.ammo_plasma >= VR_MaxAmmo(other, AID_PLASMA)) { return; }
		t0 = QI(E(G->other)->ammo_plasma);
		t0 = QI(QF(t0) >= qc::VR_MaxAmmo(G->other, G->AID_PLASMA_));
		if (t0)
		{
			QCPP_LEAVE(); return;
		}
		// other.ammo_plasma = other.ammo_plasma + self.aflag;
		t0 = QI(E(G->other)->ammo_plasma + E(G->self)->aflag);
		QSETF(G->other, fld::ammo_plasma, 99786, QF(t0));
	}
	// bound_other_ammo();
	qc::bound_other_ammo();
	// item_taken = TRUE; // (itemTouch: its targets fire)
	G->item_taken = G->TRUE_;
	// VRItemPickupHaptic(other);
	qc::VRItemPickupHaptic(G->other);
	// sprint(other, "You got the ");
	qc::sprint(G->other, QSTR(53930, "You got the "));
	// sprint(other, self.netname);
	qc::sprint(G->other, QI(QF(E(G->self)->netname)));
	// sprint(other, "\n");
	qc::sprint(G->other, QSTR(53510, "\n"));
	// sound(other, CHAN_ITEM, "weapons/lock4.wav", 1, ATTN_NORM);
	qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(53947, "weapons/lock4.wav"), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// stemp = self;
	stemp = G->self;
	// self = other;
	G->self = G->other;
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo();
	// self = stemp;
	G->self = stemp;
	// self.model = string_null;
	QSETI(G->self, fld::model, 99814, G->string_null);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 99816, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// items.qc:1431
void PlacedItem ()
{
	QCPP_ENTERF(848, 1);
	// }
	QCPP_LEAVE(); return;
}

// items.qc:1435
void forcegrabbable_item_reposition (float xTime)
{
	QCPP_ENTERF(849, 6);
	float origDiff;
	glm::vec3 o0, o1;
	// vector o0 = self.origin;
	o0 = E(G->self)->origin;
	// o0.z = 0;
	o0.z = 0.0f;
	// vector o1 = self.oldorigin;
	o1 = E(G->self)->oldorigin;
	// o1.z = 0;
	o1.z = 0.0f;
	// float origDiff = vlen(o1 - o0);
	origDiff = qbi::vlen(o1 - o0);
	// if(origDiff > 1 || (time < self.nextthink2))
	if (origDiff > 1.0f || G->time < E(G->self)->nextthink2)
	{
		// if(self.rad_time == -999)
		if (E(G->self)->rad_time == -999.0f)
		{
			// self.rad_time = time + xTime;
			QSETF(G->self, fld::rad_time, 99837, G->time + xTime);
			// }
			QCPP_LEAVE(); return;
		}
		// else if(time >= self.rad_time || self.solid == SOLID_NOT)
		if (G->time >= E(G->self)->rad_time || E(G->self)->solid == G->cVR_OffHand)
		{
			// setorigin(self, self.oldorigin);
			QBUILTIN(qb::setorigin, G->self, E(G->self)->oldorigin);
			// self.rad_time = -999;
			QSETF(G->self, fld::rad_time, 99850, -999.0f);
			// if(self.solid != SOLID_NOT)
			if (E(G->self)->solid != G->cVR_OffHand)
			{
				// sound(self, CHAN_AUTO, "misc/r_tele4.wav", 0.25, ATTN_NORM);
				qc::sound(G->self, G->cVR_OffHand, QSTR(53948, "misc/r_tele4.wav"), 0.25f, G->TRUE_);
			}
			// }
		}
	}
	QCPP_LEAVE(); return;
}

// items.qc:1464
void forcegrabbable_item_think ()
{
	QCPP_ENTERF(850, 3);
	int t0, t1;
	glm::vec3 wasAt;
	// if(self.carry_player != world)
	if (E(G->self)->carry_player != G->world)
	{
		// self.nextthink = time + 0.02;
		QSETF(G->self, fld::nextthink, 99866, G->time + 0.0199999996f);
		// return;
		QCPP_LEAVE(); return;
	}
	// vector wasAt = self.origin;
	wasAt = E(G->self)->origin;
	// if(vr_forcegrabbable_return > 0) // (vr_cvars.qc, once a frame)
	if (G->vr_forcegrabbable_return > 0.0f)
	{
		// forcegrabbable_item_reposition(vr_forcegrabbable_return);
		qc::forcegrabbable_item_reposition(G->vr_forcegrabbable_return);
	}
	// if(self.vr_pickup_obj)
	if (E(G->self)->vr_pickup_obj != 0.0f)
	{
		// if(self.vr_wear_floats && self.origin != wasAt && self.origin == self.oldorigin)
		t0 = QI(E(G->self)->vr_wear_floats);
		t1 = QI(QF(t0) != 0.0f);
		if (t1)
		{
			t1 = QI(qvne(E(G->self)->origin, wasAt));
		}
		t0 = QI(QF(t0) && QF(t1));
		if (t0)
		{
			t1 = QI(qveq(E(G->self)->origin, E(G->self)->oldorigin));
		}
		if (QF(t0) && QF(t1))
		{
			// self.movetype = MOVETYPE_NONE;
			QSETF(G->self, fld::movetype, 99889, 0.0f);
			// self.velocity = '0 0 0';
			QSETV3(G->self, fld::velocity, 99891, glm::vec3(0.0f, 0.0f, 0.0f));
			// self.vr_spin = '0 0 0';
			QSETV3(G->self, fld::vr_spin, 99893, glm::vec3(0.0f, 0.0f, 0.0f));
			// self.angles = self.mangle;
			QSETV3(G->self, fld::angles, 99896, E(G->self)->mangle);
			// self.vr_rigid = 0;
			QSETF(G->self, fld::vr_rigid, 99898, 0.0f);
			// else if(!self.vr_rigid && self.movetype != MOVETYPE_NONE)
		}
		else
		{
			t0 = QI(!E(G->self)->vr_rigid);
			if (t0)
			{
				t1 = QI(E(G->self)->movetype != G->cVR_OffHand);
			}
			if (QF(t0) && QF(t1))
			{
				// self.vr_rigid = 1;
				QSETF(G->self, fld::vr_rigid, 99908, 1.0f);
			}
			// if(!self.vr_rigid && self.movetype == MOVETYPE_NONE)
		}
		t0 = QI(!E(G->self)->vr_rigid);
		if (t0)
		{
			t1 = QI(E(G->self)->movetype == G->cVR_OffHand);
		}
		if (QF(t0) && QF(t1))
		{
			// self.angles_y = anglemod(100 * time);
			QBUILTIN(qb::anglemod, 100.0f * G->time);
			QSETF(G->self, fld::angles_y, 99919, F(OFS_RETURN));
			// VR_Carry_FloatGraceFrame(self); // (vr_carry.qc: a hand gone from it reaches it anew)
			qc::VR_Carry_FloatGraceFrame(G->self);
		}
		// if(self.vr_pickup_obj == QVR_PICKUPOBJ_WEAPON && time >= self.vr_pickup_sparkle && self.model != string_null)
		t0 = QI(E(G->self)->vr_pickup_obj == G->VR_ATT_DAGGER_);
		if (t0)
		{
			t1 = QI(G->time >= E(G->self)->vr_pickup_sparkle);
		}
		t0 = QI(QF(t0) && QF(t1));
		if (t0)
		{
			t1 = QI(QCPP_SNE(E(G->self)->model, G->string_null));
		}
		if (QF(t0) && QF(t1))
		{
			// particle2(self.origin, '0 0 0', QVR_PARTICLE_PRESET_GUNPICKUP, 1);
			QBUILTIN(qb::particle2, E(G->self)->origin, glm::vec3(0.0f, 0.0f, 0.0f), G->FL_CLIENT_, 1.0f);
			// self.vr_pickup_sparkle = time + 0.25;
			QSETF(G->self, fld::vr_pickup_sparkle, 99940, G->time + 0.25f);
		}
		// forcegrabbable_think_impl();
	}
	qc::forcegrabbable_think_impl();
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 99944, G->time + 0.0199999996f);
	// }
	QCPP_LEAVE(); return;
}

// items.qc:1518
void MakeItemGrabbable ()
{
	QCPP_ENTERF(851, 2);
	float scaleFactor;
	glm::vec3 lo, hi, centre, half, o;
	// float scaleFactor = cvar_hget(cvarh_vr_forcegrabbable_box_scale);
	scaleFactor = qbi::cvar_hget(G->cvarh_vr_forcegrabbable_box_scale);
	// if(scaleFactor <= 0)
	if (scaleFactor <= 0.0f)
	{
		// scaleFactor = 1;
		scaleFactor = 1.0f;
	}
	// if(self.vr_pickup_scale > 0)
	if (E(G->self)->vr_pickup_scale > 0.0f)
	{
		// scaleFactor = scaleFactor * self.vr_pickup_scale;
		scaleFactor = scaleFactor * E(G->self)->vr_pickup_scale;
	}
	// vector lo = modelbounds(self, 0);
	lo = QBUILTINV(qb::modelbounds, G->self, 0.0f);
	// vector hi = modelbounds(self, 1);
	hi = QBUILTINV(qb::modelbounds, G->self, 1.0f);
	// vector centre = (lo + hi) * 0.5;
	centre = (lo + hi) * 0.5f;
	// vector half = (hi - lo) * (0.5 * scaleFactor);
	half = (hi - lo) * (0.5f * scaleFactor);
	// VR_ScaleUtil_SetScale(self, VR_ScaleUtil_GetUniformScaleVector(scaleFactor));
	QSETV(OFS_RETURN, qc::VR_ScaleUtil_GetUniformScaleVector(scaleFactor));
	qc::VR_ScaleUtil_SetScale(G->self, QV(OFS_RETURN));
	// self.model_scale_origin = '0 0 0';
	QSETV3(G->self, fld::model_scale_origin, 99976, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.model_offset = -centre; // model units, before the scale
	QSETV3(G->self, fld::model_offset, 99979, glm::vec3(0.0f, 0.0f, 0.0f) - centre);
	// vector o = self.origin + centre;
	o = E(G->self)->origin + centre;
	// o_z = self.origin_z + lo_z + half_z + 0.25;
	o.z = ((E(G->self)->origin.z + lo.z) + half.z) + 0.25f;
	// setsize(self, -half, half);
	QBUILTIN(qb::setsize, G->self, glm::vec3(0.0f, 0.0f, 0.0f) - half, half);
	// setorigin(self, o);
	QBUILTIN(qb::setorigin, G->self, o);
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 99996, E(G->self)->origin);
	// self.rad_time = -999;
	QSETF(G->self, fld::rad_time, 99998, -999.0f);
	// MakeGrabbable(self);
	qc::MakeGrabbable(G->self);
	// self.flags |= FL_FORCEGRABBABLE;
	QSETF(G->self, fld::flags, 100004, (float)((int)E(G->self)->flags | (int)G->FL_FORCEGRABBABLE_));
	// self.solid = SOLID_NOT_BUT_TOUCHABLE;
	QSETF(G->self, fld::solid, 100006, G->AID_LAVA_NAILS_);
	// SetThrownWeaponDealDamage(self, FALSE);
	qc::SetThrownWeaponDealDamage(G->self, G->cVR_OffHand);
	// SetThrownWeaponDisappearOnHit(self, FALSE);
	qc::SetThrownWeaponDisappearOnHit(G->self, G->cVR_OffHand);
	// self.think = forcegrabbable_item_think;
	QSETI(G->self, fld::think, 100014, G->forcegrabbable_item_think);
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 100017, G->time + 0.0199999996f);
	// self.touch = forcegrabbable_touch;
	QSETI(G->self, fld::touch, 100019, G->forcegrabbable_touch);
	// self.owner = world;
	QSETI(G->self, fld::owner, 100021, G->world);
	// VR_Carry_Setup(self);
	qc::VR_Carry_Setup(G->self);
	// }
	QCPP_LEAVE(); return;
}

// items.qc:1563
void AfterPlacementAmmoBox ()
{
	QCPP_ENTERF(852, 2);
	bool t0;
	// if(cvar_hget(cvarh_vr_forcegrabbable_ammo_boxes))
	t0 = qbi::cvar_hget(G->cvarh_vr_forcegrabbable_ammo_boxes) != 0.0f;
	if (t0)
	{
		// MakeItemGrabbable();
		qc::MakeItemGrabbable();
	}
	// }
	QCPP_LEAVE(); return;
}

// items.qc:1571
void AfterPlacementHealthBox ()
{
	QCPP_ENTERF(853, 2);
	bool t0;
	// if(cvar_hget(cvarh_vr_forcegrabbable_health_boxes))
	t0 = qbi::cvar_hget(G->cvarh_vr_forcegrabbable_health_boxes) != 0.0f;
	if (t0)
	{
		// MakeItemGrabbable();
		qc::MakeItemGrabbable();
	}
	// }
	QCPP_LEAVE(); return;
}

// items.qc:1582
void impl_item_ammo_pickup (int xModelNameSmall, int xModelNameBig, float xAmmoCountSmall, float xAmmoCountBig, float xAmmoId, glm::vec3 xSize)
{
	QCPP_ENTERF(854, 4);
	float t1 = F(78229); // (read before written on a path: the VM's slot)
	float t0;
	// xModelNameSmall = AD_AmmoModel(xAmmoId, FALSE, xModelNameSmall); // AD support: appearance only, VR pickup remains owner
	xModelNameSmall = qc::AD_AmmoModel(xAmmoId, G->cVR_OffHand, xModelNameSmall);
	// xModelNameBig = AD_AmmoModel(xAmmoId, TRUE, xModelNameBig); // AD support
	xModelNameBig = qc::AD_AmmoModel(xAmmoId, G->TRUE_, xModelNameBig);
	// if(!VR_Pack_AmmoAvailable(xAmmoId) || !fileexists(xModelNameSmall) || !fileexists(xModelNameBig))
	t0 = !qc::VR_Pack_AmmoAvailable(xAmmoId);
	if (!QI(t0))
	{
		t1 = !QBUILTINF(qb::fileexists, xModelNameSmall);
	}
	if ((t0 || t1) || !QBUILTINF(qb::fileexists, xModelNameBig))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.handtouch = ammo_touch;
	QSETI(G->self, fld::handtouch, 100065, G->ammo_touch);
	// if(self.spawnflags & WEAPON_BIG2)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// precache_model(xModelNameBig);
		QBUILTIN(qb::precache_model, xModelNameBig);
		// setmodel(self, xModelNameBig);
		QBUILTIN(qb::setmodel, G->self, xModelNameBig);
		// self.aflag = xAmmoCountBig;
		QSETF(G->self, fld::aflag, 100076, xAmmoCountBig);
		// else
		// precache_model(xModelNameSmall);
	}
	else
	{
		QBUILTIN(qb::precache_model, xModelNameSmall);
		// setmodel(self, xModelNameSmall);
		QBUILTIN(qb::setmodel, G->self, xModelNameSmall);
		// self.aflag = xAmmoCountSmall;
		QSETF(G->self, fld::aflag, 100084, xAmmoCountSmall);
		// self.weapon = xAmmoId;
	}
	QSETF(G->self, fld::weapon, 100086, xAmmoId);
	// self.netname = VR_AmmoUtil_AmmoIdToNetname(xAmmoId);
	I(OFS_RETURN) = qc::VR_AmmoUtil_AmmoIdToNetname(xAmmoId);
	QSETI(G->self, fld::netname, 100090, I(OFS_RETURN));
	// self.classname = VR_AmmoUtil_AmmoIdToItemName(xAmmoId);
	I(OFS_RETURN) = qc::VR_AmmoUtil_AmmoIdToItemName(xAmmoId);
	QSETI(G->self, fld::classname, 100094, I(OFS_RETURN));
	// setsize(self, '0 0 0', xSize);
	QBUILTIN(qb::setsize, G->self, glm::vec3(0.0f, 0.0f, 0.0f), xSize);
	// AD_AmmoBoxFit(xSize); // AD support: an AD ammo model's bounds and frame (vr_ad_bridge.qc)
	qc::AD_AmmoBoxFit(xSize);
	// if(deathmatch) { self.wait = 30; }
	if (G->deathmatch != 0.0f)
	{
		QSETF(G->self, fld::wait, 100104, 30.0f);
	}
	// StartItem();
	qc::StartItem();
	// self.think2 = AfterPlacementAmmoBox;
	QSETI(G->self, fld::think2, 100107, G->AfterPlacementAmmoBox);
	// self.nextthink2 = time + 0.75;
	QSETF(G->self, fld::nextthink2, 100110, G->time + 0.75f);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED item_shells (0 .5 .8) (0 0 0) (32 32 32) big
Small box is 20, Big box is 40.
*/
// items.qc:1624
void item_shells ()
{
	QCPP_ENTERF(855, 7);
	// AID_SHELLS, '24 24 24');
	I(OFS_PARM0) = QSTR(53949, "maps/b_shell0.bsp");
	I(OFS_PARM1) = QSTR(53950, "maps/b_shell1.bsp");
	F(OFS_PARM2) = 20.0f;
	F(OFS_PARM3) = 40.0f;
	F(OFS_PARM4) = G->TRUE_;
	QSETV(OFS_PARM5, glm::vec3(24.0f, 24.0f, 24.0f));
	QCPP_CALL(100119, 6, qct::impl_item_ammo_pickup);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_spikes (0 .5 .8) (0 0 0) (32 32 32) big
Small box is 25, Big box is 50.
*/
// items.qc:1637
void item_spikes ()
{
	QCPP_ENTERF(856, 7);
	// AID_NAILS, '24 24 24');
	I(OFS_PARM0) = QSTR(53954, "maps/b_nail0.bsp");
	I(OFS_PARM1) = QSTR(53955, "maps/b_nail1.bsp");
	F(OFS_PARM2) = 25.0f;
	F(OFS_PARM3) = 50.0f;
	F(OFS_PARM4) = G->VR_ATT_DAGGER_;
	QSETV(OFS_PARM5, glm::vec3(24.0f, 24.0f, 24.0f));
	QCPP_CALL(100127, 6, qct::impl_item_ammo_pickup);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_lava_spikes (0 .5 .8) (0 0 0) (32 32 32) big
Small box is 25, Big box is 50.
*/
// items.qc:1649
void item_lava_spikes ()
{
	QCPP_ENTERF(857, 7);
	// AID_LAVA_NAILS, '24 24 24');
	I(OFS_PARM0) = QSTR(53956, "maps/b_lnail0.bsp");
	I(OFS_PARM1) = QSTR(53957, "maps/b_lnail1.bsp");
	F(OFS_PARM2) = 25.0f;
	F(OFS_PARM3) = 50.0f;
	F(OFS_PARM4) = G->AID_LAVA_NAILS_;
	QSETV(OFS_PARM5, glm::vec3(24.0f, 24.0f, 24.0f));
	QCPP_CALL(100135, 6, qct::impl_item_ammo_pickup);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_rockets (0 .5 .8) (0 0 0) (32 32 32) big
Small box is 5, Big box is 10.
*/
// items.qc:1662
void item_rockets ()
{
	QCPP_ENTERF(858, 7);
	// AID_ROCKETS, '16 16 32');
	I(OFS_PARM0) = QSTR(53958, "maps/b_rock0.bsp");
	I(OFS_PARM1) = QSTR(53959, "maps/b_rock1.bsp");
	F(OFS_PARM2) = 5.0f;
	F(OFS_PARM3) = 10.0f;
	F(OFS_PARM4) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	QSETV(OFS_PARM5, glm::vec3(16.0f, 16.0f, 32.0f));
	QCPP_CALL(100143, 6, qct::impl_item_ammo_pickup);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_multi_rockets (0 .5 .8) (0 0 0) (32 32 32) big
Small box is 5, Big box is 10.
*/
// items.qc:1674
void item_multi_rockets ()
{
	QCPP_ENTERF(859, 7);
	// AID_MULTI_ROCKETS, '24 24 24');
	I(OFS_PARM0) = QSTR(53960, "maps/b_mrock1.bsp");
	I(OFS_PARM1) = QSTR(53961, "maps/b_mrock0.bsp");
	F(OFS_PARM2) = 5.0f;
	F(OFS_PARM3) = 10.0f;
	F(OFS_PARM4) = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	QSETV(OFS_PARM5, glm::vec3(24.0f, 24.0f, 24.0f));
	QCPP_CALL(100151, 6, qct::impl_item_ammo_pickup);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_cells (0 .5 .8) (0 0 0) (32 32 32) big
Small box is 6, Big box is 12.
*/
// items.qc:1686
void item_cells ()
{
	QCPP_ENTERF(860, 7);
	// AID_CELLS, '24 24 24');
	I(OFS_PARM0) = QSTR(53962, "maps/b_batt1.bsp");
	I(OFS_PARM1) = QSTR(53963, "maps/b_batt0.bsp");
	F(OFS_PARM2) = 6.0f;
	F(OFS_PARM3) = 12.0f;
	F(OFS_PARM4) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	QSETV(OFS_PARM5, glm::vec3(24.0f, 24.0f, 24.0f));
	QCPP_CALL(100159, 6, qct::impl_item_ammo_pickup);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_plasma (0 .5 .8) (0 0 0) (32 32 32) big
Small box is 6, Big box is 12.
*/
// items.qc:1697
void item_plasma ()
{
	QCPP_ENTERF(861, 7);
	// AID_PLASMA, '24 24 24');
	I(OFS_PARM0) = QSTR(53964, "maps/b_plas1.bsp");
	I(OFS_PARM1) = QSTR(53965, "maps/b_plas0.bsp");
	F(OFS_PARM2) = 6.0f;
	F(OFS_PARM3) = 12.0f;
	F(OFS_PARM4) = G->AID_PLASMA_;
	QSETV(OFS_PARM5, glm::vec3(24.0f, 24.0f, 24.0f));
	QCPP_CALL(100167, 6, qct::impl_item_ammo_pickup);
	// };
	QCPP_LEAVE(); return;
}

// items.qc:1713
void key_touch ()
{
	QCPP_ENTERF(862, 3);
	float had, t0;
	// float had = VR_ItemUtil_EntHasItem(other, self.vr_itemId);
	had = qc::VR_ItemUtil_EntHasItem(G->other, E(G->self)->vr_itemId);
	// if(!VR_RN_KeyTake(other, self.vr_itemId, had)) // (one of a colour, or the ruleset's stack: vr_rules_numbers.qc)
	t0 = qc::VR_RN_KeyTake(G->other, E(G->self)->vr_itemId, had);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// item_taken = TRUE; // (itemTouch: its targets fire; in coop the key stays for the others)
	G->item_taken = G->TRUE_;
	// VRItemPickupHaptic(other);
	qc::VRItemPickupHaptic(G->other);
	// if(had)
	if (had != 0.0f)
	{
		// sprint(other, sprintf("You have %g of the %s\n", VR_RN_KeyCount(other, self.vr_itemId, TRUE), self.netname));
		F(OFS_RETURN) = qc::VR_RN_KeyCount(G->other, E(G->self)->vr_itemId, G->TRUE_);
		QBUILTIN(qb::sprintf, QSTR(53966, "You have %g of the %s\n"), F(OFS_RETURN), QF(E(G->self)->netname));
		qc::sprint(G->other, QI(F(OFS_RETURN)));
		// else
		// sprint(other, "You got the ");
	}
	else
	{
		qc::sprint(G->other, QSTR(53930, "You got the "));
		// sprint(other, self.netname);
		qc::sprint(G->other, QI(QF(E(G->self)->netname)));
		// sprint(other,"\n");
		qc::sprint(G->other, QSTR(53510, "\n"));
		// sound(other, CHAN_ITEM, self.noise, 1, ATTN_NORM);
	}
	qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// VR_ItemUtil_EntAddItem(other, self.vr_itemId);
	qc::VR_ItemUtil_EntAddItem(G->other, E(G->self)->vr_itemId);
	// if(!coop)
	if (!QI(G->coop))
	{
		// self.solid = SOLID_NOT;
		QSETF(G->self, fld::solid, 100219, 0.0f);
		// self.model = string_null;
		QSETI(G->self, fld::model, 100221, G->string_null);
	}
	// };
	QCPP_LEAVE(); return;
}

// items.qc:1748
float VR_KeyStyle ()
{
	QCPP_ENTERF(863, 3);
	// if(self.worldtype == 3)
	if (E(G->self)->worldtype == 3.0f)
	{
		// return 0;
		return QRET(0.0f);
	}
	// if(self.worldtype == 1 || self.worldtype == 2)
	if (E(G->self)->worldtype == 1.0f || E(G->self)->worldtype == 2.0f)
	{
		// return self.worldtype;
		return QRET(E(G->self)->worldtype);
	}
	// return world.worldtype;
	return QRET(E(G->world)->worldtype);
}

// items.qc:1761
void key_setsounds ()
{
	QCPP_ENTERF(864, 1);
	float t0;
	// if(VR_KeyStyle() == 0)
	t0 = qc::VR_KeyStyle() == 0.0f;
	if (QI(t0))
	{
		// precache_sound("misc/medkey.wav");
		QBUILTIN(qb::precache_sound, QSTR(53967, "misc/medkey.wav"));
		// self.noise = "misc/medkey.wav";
		QSETI(G->self, fld::noise, 100244, QSTR(53967, "misc/medkey.wav"));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(VR_KeyStyle() == 1)
	t0 = qc::VR_KeyStyle() == 1.0f;
	if (QI(t0))
	{
		// precache_sound("misc/runekey.wav");
		QBUILTIN(qb::precache_sound, QSTR(53968, "misc/runekey.wav"));
		// self.noise = "misc/runekey.wav";
		QSETI(G->self, fld::noise, 100252, QSTR(53968, "misc/runekey.wav"));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(VR_KeyStyle() == 2)
	t0 = qc::VR_KeyStyle() == 2.0f;
	if (QI(t0))
	{
		// precache_sound2("misc/basekey.wav");
		QBUILTIN(qb::precache_sound2, QSTR(53969, "misc/basekey.wav"));
		// self.noise = "misc/basekey.wav";
		QSETI(G->self, fld::noise, 100260, QSTR(53969, "misc/basekey.wav"));
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_key1 (0 .5 .8) (-16 -16 -24) (16 16 32)
SILVER key
In order for keys to work
you MUST set your maps
worldtype to one of the
following:
0: medieval
1: metal
2: base
*/
// items.qc:1791
void item_key1 ()
{
	QCPP_ENTERF(865, 1);
	float t0;
	// if(VR_KeyStyle() == 0)
	t0 = qc::VR_KeyStyle() == 0.0f;
	if (QI(t0))
	{
		// precache_model("progs/w_s_key.mdl");
		QBUILTIN(qb::precache_model, QSTR(53970, "progs/w_s_key.mdl"));
		// setmodel(self, "progs/w_s_key.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53970, "progs/w_s_key.mdl"));
		// self.netname = "silver key";
		QSETI(G->self, fld::netname, 100271, QSTR(53971, "silver key"));
		// else if(VR_KeyStyle() == 1)
	}
	else
	{
		t0 = qc::VR_KeyStyle() == 1.0f;
		if (QI(t0))
		{
			// precache_model("progs/m_s_key.mdl");
			QBUILTIN(qb::precache_model, QSTR(53972, "progs/m_s_key.mdl"));
			// setmodel(self, "progs/m_s_key.mdl");
			QBUILTIN(qb::setmodel, G->self, QSTR(53972, "progs/m_s_key.mdl"));
			// self.netname = "silver runekey";
			QSETI(G->self, fld::netname, 100282, QSTR(53973, "silver runekey"));
			// else if(VR_KeyStyle() == 2)
		}
		else
		{
			t0 = qc::VR_KeyStyle() == 2.0f;
			if (QI(t0))
			{
				// precache_model2("progs/b_s_key.mdl");
				QBUILTIN(qb::precache_model2, QSTR(53974, "progs/b_s_key.mdl"));
				// setmodel(self, "progs/b_s_key.mdl");
				QBUILTIN(qb::setmodel, G->self, QSTR(53974, "progs/b_s_key.mdl"));
				// self.netname = "silver keycard";
				QSETI(G->self, fld::netname, 100293, QSTR(53975, "silver keycard"));
			}
			// key_setsounds();
		}
	}
	qc::key_setsounds();
	// self.handtouch = key_touch;
	QSETI(G->self, fld::handtouch, 100296, G->key_touch);
	// self.vr_itemId = IID_KEY1;
	QSETF(G->self, fld::vr_itemId, 100298, G->AID_LAVA_NAILS_);
	// setsize(self, '-8 -8 -24', '8 8 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -8.0f, -24.0f), glm::vec3(8.0f, 8.0f, 32.0f));
	// StartItem();
	qc::StartItem();
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER);
	qc::VR_PickupObj_Mark(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_key2 (0 .5 .8) (-16 -16 -24) (16 16 32)
GOLD key
In order for keys to work
you MUST set your maps
worldtype to one of the
following:
0: medieval
1: metal
2: base
*/
// items.qc:1833
void item_key2 ()
{
	QCPP_ENTERF(866, 1);
	float t0;
	// if(VR_KeyStyle() == 0)
	t0 = qc::VR_KeyStyle() == 0.0f;
	if (QI(t0))
	{
		// precache_model("progs/w_g_key.mdl");
		QBUILTIN(qb::precache_model, QSTR(53982, "progs/w_g_key.mdl"));
		// setmodel(self, "progs/w_g_key.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53982, "progs/w_g_key.mdl"));
		// self.netname = "gold key";
		QSETI(G->self, fld::netname, 100316, QSTR(53983, "gold key"));
		// else if(VR_KeyStyle() == 1)
	}
	else
	{
		t0 = qc::VR_KeyStyle() == 1.0f;
		if (QI(t0))
		{
			// precache_model("progs/m_g_key.mdl");
			QBUILTIN(qb::precache_model, QSTR(53984, "progs/m_g_key.mdl"));
			// setmodel(self, "progs/m_g_key.mdl");
			QBUILTIN(qb::setmodel, G->self, QSTR(53984, "progs/m_g_key.mdl"));
			// self.netname = "gold runekey";
			QSETI(G->self, fld::netname, 100327, QSTR(53985, "gold runekey"));
			// else if(VR_KeyStyle() == 2)
		}
		else
		{
			t0 = qc::VR_KeyStyle() == 2.0f;
			if (QI(t0))
			{
				// precache_model2("progs/b_g_key.mdl");
				QBUILTIN(qb::precache_model2, QSTR(53986, "progs/b_g_key.mdl"));
				// setmodel(self, "progs/b_g_key.mdl");
				QBUILTIN(qb::setmodel, G->self, QSTR(53986, "progs/b_g_key.mdl"));
				// self.netname = "gold keycard";
				QSETI(G->self, fld::netname, 100338, QSTR(53987, "gold keycard"));
			}
			// key_setsounds();
		}
	}
	qc::key_setsounds();
	// self.handtouch = key_touch;
	QSETI(G->self, fld::handtouch, 100341, G->key_touch);
	// self.vr_itemId = IID_KEY2;
	QSETF(G->self, fld::vr_itemId, 100343, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setsize(self, '-8 -8 -24', '8 8 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -8.0f, -24.0f), glm::vec3(8.0f, 8.0f, 32.0f));
	// StartItem();
	qc::StartItem();
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER);
	qc::VR_PickupObj_Mark(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

// items.qc:1874
void sigil_touch ()
{
	QCPP_ENTERF(867, 4);
	// item_taken = TRUE; // (itemTouch: its targets fire)
	G->item_taken = G->TRUE_;
	// centerprint(other, "You got the rune!");
	qc::centerprint(G->other, QSTR(53988, "You got the rune!"));
	// sound(other, CHAN_ITEM, self.noise, 1, ATTN_NORM);
	qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 100366, 0.0f);
	// self.model = string_null;
	QSETI(G->self, fld::model, 100368, G->string_null);
	// serverflags = serverflags | (self.spawnflags & 15);
	G->serverflags = (float)((int)G->serverflags | (int)(float)((int)E(G->self)->spawnflags & (int)15.0f));
	// self.classname = "";        // so rune doors won't find it
	QSETI(G->self, fld::classname, 100373, QSTR(53425, ""));
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_sigil (0 .5 .8) (-16 -16 -24) (16 16 32) E1 E2 E3 E4 E5 E6
End of level sigil, pick up to end episode and return to jrstart.
*/
// items.qc:1892
void item_sigil ()
{
	QCPP_ENTERF(868, 1);
	float t0;
	// if(MG1_Campaign()) { MG1_item_sigil(); return; }
	t0 = qc::MG1_Campaign() != 0.0f;
	if (QI(t0))
	{
		qc::MG1_item_sigil();
		QCPP_LEAVE(); return;
	}
	// if(MG3_Campaign()) { MG3_item_sigil(); return; } // vr_mg3_items.qc
	t0 = qc::MG3_Campaign() != 0.0f;
	if (QI(t0))
	{
		qc::MG3_item_sigil();
		QCPP_LEAVE(); return;
	}
	// if(!self.spawnflags)
	if (!QI(E(G->self)->spawnflags))
	{
		// objerror ("no spawnflags");
		QBUILTIN(qb::objerror, QSTR(53989, "no spawnflags"));
	}
	// precache_sound("misc/runekey.wav");
	QBUILTIN(qb::precache_sound, QSTR(53968, "misc/runekey.wav"));
	// self.noise = "misc/runekey.wav";
	QSETI(G->self, fld::noise, 100392, QSTR(53968, "misc/runekey.wav"));
	// if(self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// precache_model("progs/end1.mdl");
		QBUILTIN(qb::precache_model, QSTR(53990, "progs/end1.mdl"));
		// setmodel(self, "progs/end1.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53990, "progs/end1.mdl"));
	}
	// if(self.spawnflags & 2)
	if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// precache_model2("progs/end2.mdl");
		QBUILTIN(qb::precache_model2, QSTR(53991, "progs/end2.mdl"));
		// setmodel(self, "progs/end2.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53991, "progs/end2.mdl"));
	}
	// if(self.spawnflags & 4)
	if ((float)((int)E(G->self)->spawnflags & (int)4.0f) != 0.0f)
	{
		// precache_model2("progs/end3.mdl");
		QBUILTIN(qb::precache_model2, QSTR(53992, "progs/end3.mdl"));
		// setmodel(self, "progs/end3.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53992, "progs/end3.mdl"));
	}
	// if(self.spawnflags & 8)
	if ((float)((int)E(G->self)->spawnflags & (int)8.0f) != 0.0f)
	{
		// precache_model2("progs/end4.mdl");
		QBUILTIN(qb::precache_model2, QSTR(53993, "progs/end4.mdl"));
		// setmodel(self, "progs/end4.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(53993, "progs/end4.mdl"));
	}
	// self.handtouch = sigil_touch;
	QSETI(G->self, fld::handtouch, 100430, G->sigil_touch);
	// self.netname = "rune";
	QSETI(G->self, fld::netname, 100432, QSTR(53994, "rune"));
	// setsize(self, '-16 -16 -24', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// StartItem();
	qc::StartItem();
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER);
	qc::VR_PickupObj_Mark(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

// items.qc:1942
void powerup_touch ()
{
	QCPP_ENTERF(869, 3);
	float t0;
	int ternary, t1;
	// item_taken = TRUE; // (itemTouch: its targets fire)
	G->item_taken = G->TRUE_;
	// VRItemPickupHaptic(other);
	qc::VRItemPickupHaptic(G->other);
	// sprint(other, self.MGH_powerup_expire ? "You got " : "You got the ");
	if (E(G->self)->MGH_powerup_expire != 0.0f)
	{
		ternary = QSTR(53995, "You got ");
	}
	else
	{
		ternary = QSTR(53930, "You got the ");
	}
	qc::sprint(G->other, ternary);
	// sprint(other, self.netname);
	qc::sprint(G->other, QI(QF(E(G->self)->netname)));
	// sprint(other,"\n");
	qc::sprint(G->other, QSTR(53510, "\n"));
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// self.mdl = self.model;
		t1 = QCPP_ADDRESS(G->self, fld::mdl, 100463);
		QCPP_STOREP(t1, E(G->self)->model);
		// if(self.classname == "item_random_powerup")
		if (QCPP_SEQ(E(G->self)->classname, QSTR(53996, "item_random_powerup")))
		{
			// self.nextthink = time + 30;
			QSETF(G->self, fld::nextthink, 100469, G->time + 30.0f);
			// self.think = random_regen;
			QSETI(G->self, fld::think, 100471, G->random_regen);
			// else
			// if((self.classname == "item_artifact_invulnerability") ||
		}
		else
		{
			t0 = QCPP_SEQ(E(G->self)->classname, QSTR(53997, "item_artifact_invulnerability"));
			if (!QI(t0))
			{
				// (self.classname == "item_artifact_invisibility"))
				t1 = QI(QCPP_SEQ(E(G->self)->classname, QSTR(53998, "item_artifact_invisibility")));
			}
			if (t0 || QF(t1))
			{
				// self.nextthink = time + 60*5;
				QSETF(G->self, fld::nextthink, 100482, G->time + 300.0f);
				// else
				// self.nextthink = time + 60;
			}
			else
			{
				QSETF(G->self, fld::nextthink, 100486, G->time + 60.0f);
				// self.think = SUB_regen;
			}
			QSETI(G->self, fld::think, 100488, G->SUB_regen);
			// sound(other, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		}
	}
	qc::sound(G->other, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 100499, 0.0f);
	// VR_ItemUtil_EntAddItem(other, self.vr_itemId);
	qc::VR_ItemUtil_EntAddItem(G->other, E(G->self)->vr_itemId);
	// self.model = string_null;
	QSETI(G->self, fld::model, 100504, G->string_null);
	// if(self.classname == "item_artifact_envirosuit")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53999, "item_artifact_envirosuit")))
	{
		// other.rad_time = 1;
		QSETF(G->other, fld::rad_time, 100509, 1.0f);
		// other.radsuit_finished = time + 30;
		QSETF(G->other, fld::radsuit_finished, 100512, G->time + 30.0f);
	}
	// if(self.classname == "item_artifact_lavasuit") // Dawn of the Machine (vr_mg3_items.qc)
	if (QCPP_SEQ(E(G->self)->classname, QSTR(54000, "item_artifact_lavasuit")))
	{
		// other.lavasuit_time = 1;
		QSETF(G->other, fld::lavasuit_time, 100517, 1.0f);
		// other.lavasuit_finished = time + 30;
		QSETF(G->other, fld::lavasuit_finished, 100520, G->time + 30.0f);
	}
	// if(self.classname == "item_artifact_invulnerability")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53997, "item_artifact_invulnerability")))
	{
		// other.invincible_time = 1;
		QSETF(G->other, fld::invincible_time, 100525, 1.0f);
		// other.invincible_finished = time + 30;
		QSETF(G->other, fld::invincible_finished, 100528, G->time + 30.0f);
	}
	// if(self.classname == "item_artifact_invisibility")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53998, "item_artifact_invisibility")))
	{
		// other.invisible_time = 1;
		QSETF(G->other, fld::invisible_time, 100533, 1.0f);
		// other.invisible_finished = time + 30;
		QSETF(G->other, fld::invisible_finished, 100536, G->time + 30.0f);
	}
	// if(self.classname == "item_artifact_super_damage")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(54001, "item_artifact_super_damage")))
	{
		// other.super_time = 1;
		QSETF(G->other, fld::super_time, 100541, 1.0f);
		// other.super_damage_finished = time + 30;
		QSETF(G->other, fld::super_damage_finished, 100544, G->time + 30.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_artifact_invulnerability (0 .5 .8) (-16 -16 -24) (16 16 32)
Player is invulnerable for 30 seconds
*/
// items.qc:2015
void item_artifact_invulnerability ()
{
	QCPP_ENTERF(870, 4);
	// self.handtouch = powerup_touch;
	QSETI(G->self, fld::handtouch, 100547, G->powerup_touch);
	// precache_model("progs/invulner.mdl");
	QBUILTIN(qb::precache_model, QSTR(54002, "progs/invulner.mdl"));
	// precache_sound("items/protect.wav");
	QBUILTIN(qb::precache_sound, QSTR(54003, "items/protect.wav"));
	// precache_sound("items/protect2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54004, "items/protect2.wav"));
	// precache_sound("items/protect3.wav");
	QBUILTIN(qb::precache_sound, QSTR(53769, "items/protect3.wav"));
	// self.noise = "items/protect.wav";
	QSETI(G->self, fld::noise, 100557, QSTR(54003, "items/protect.wav"));
	// setmodel(self, "progs/invulner.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(54002, "progs/invulner.mdl"));
	// self.classname = "item_artifact_invulnerability";
	QSETI(G->self, fld::classname, 100562, QSTR(53997, "item_artifact_invulnerability"));
	// self.netname = "Pentagram of Protection";
	QSETI(G->self, fld::netname, 100564, QSTR(54005, "Pentagram of Protection"));
	// self.vr_itemId = IID_INVULNERABILITY;
	QSETF(G->self, fld::vr_itemId, 100566, G->FL_CLIENT_);
	// setsize(self, '-8 -8 -24', '8 8 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -8.0f, -24.0f), glm::vec3(8.0f, 8.0f, 32.0f));
	// if(deathmatch) { self.wait = 60*5; }
	if (G->deathmatch != 0.0f)
	{
		QSETF(G->self, fld::wait, 100574, 300.0f);
	}
	// StartItem();
	qc::StartItem();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_artifact_envirosuit (0 .5 .8) (-16 -16 -24) (16 16 32)
Player takes no damage from water or slime for 30 seconds
*/
// items.qc:2037
void item_artifact_envirosuit ()
{
	QCPP_ENTERF(871, 4);
	// self.handtouch = powerup_touch;
	QSETI(G->self, fld::handtouch, 100578, G->powerup_touch);
	// precache_model("progs/suit.mdl");
	QBUILTIN(qb::precache_model, QSTR(54006, "progs/suit.mdl"));
	// precache_sound("items/suit.wav");
	QBUILTIN(qb::precache_sound, QSTR(54007, "items/suit.wav"));
	// precache_sound("items/suit2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54008, "items/suit2.wav"));
	// self.noise = "items/suit.wav";
	QSETI(G->self, fld::noise, 100586, QSTR(54007, "items/suit.wav"));
	// setmodel(self, "progs/suit.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(54006, "progs/suit.mdl"));
	// self.classname = "item_artifact_envirosuit";
	QSETI(G->self, fld::classname, 100591, QSTR(53999, "item_artifact_envirosuit"));
	// self.netname = "Biosuit";
	QSETI(G->self, fld::netname, 100593, QSTR(54009, "Biosuit"));
	// self.vr_itemId = IID_SUIT;
	QSETF(G->self, fld::vr_itemId, 100595, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// setsize(self, '-8 -8 -24', '8 8 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -8.0f, -24.0f), glm::vec3(8.0f, 8.0f, 32.0f));
	// if(deathmatch) { self.wait = 60; }
	if (G->deathmatch != 0.0f)
	{
		QSETF(G->self, fld::wait, 100603, 60.0f);
	}
	// StartItem();
	qc::StartItem();
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER);
	qc::VR_PickupObj_Mark(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_artifact_invisibility (0 .5 .8) (-16 -16 -24) (16 16 32)
Player is invisible for 30 seconds
*/
// items.qc:2059
void item_artifact_invisibility ()
{
	QCPP_ENTERF(872, 4);
	// self.handtouch = powerup_touch;
	QSETI(G->self, fld::handtouch, 100609, G->powerup_touch);
	// precache_model("progs/invisibl.mdl");
	QBUILTIN(qb::precache_model, QSTR(54010, "progs/invisibl.mdl"));
	// precache_sound("items/inv1.wav");
	QBUILTIN(qb::precache_sound, QSTR(54011, "items/inv1.wav"));
	// precache_sound("items/inv2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54012, "items/inv2.wav"));
	// precache_sound("items/inv3.wav");
	QBUILTIN(qb::precache_sound, QSTR(54013, "items/inv3.wav"));
	// self.noise = "items/inv1.wav";
	QSETI(G->self, fld::noise, 100619, QSTR(54011, "items/inv1.wav"));
	// setmodel(self, "progs/invisibl.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(54010, "progs/invisibl.mdl"));
	// self.classname = "item_artifact_invisibility";
	QSETI(G->self, fld::classname, 100624, QSTR(53998, "item_artifact_invisibility"));
	// self.netname = "Ring of Shadows";
	QSETI(G->self, fld::netname, 100626, QSTR(54014, "Ring of Shadows"));
	// self.vr_itemId = IID_INVISIBILITY;
	QSETF(G->self, fld::vr_itemId, 100628, G->AID_PLASMA_);
	// setsize(self, '-8 -8 -24', '8 8 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -8.0f, -24.0f), glm::vec3(8.0f, 8.0f, 32.0f));
	// if(deathmatch) { self.wait = 60*5; }
	if (G->deathmatch != 0.0f)
	{
		QSETF(G->self, fld::wait, 100636, 300.0f);
	}
	// StartItem();
	qc::StartItem();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_artifact_super_damage (0 .5 .8) (-16 -16 -24) (16 16 32)
The next attack from the player will do 4x damage
*/
// items.qc:2081
void item_artifact_super_damage ()
{
	QCPP_ENTERF(873, 4);
	// self.handtouch = powerup_touch;
	QSETI(G->self, fld::handtouch, 100640, G->powerup_touch);
	// precache_model("progs/quaddama.mdl");
	QBUILTIN(qb::precache_model, QSTR(54015, "progs/quaddama.mdl"));
	// precache_sound("items/damage.wav");
	QBUILTIN(qb::precache_sound, QSTR(54016, "items/damage.wav"));
	// precache_sound("items/damage2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54017, "items/damage2.wav"));
	// precache_sound("items/damage3.wav");
	QBUILTIN(qb::precache_sound, QSTR(53834, "items/damage3.wav"));
	// self.noise = "items/damage.wav";
	QSETI(G->self, fld::noise, 100650, QSTR(54016, "items/damage.wav"));
	// setmodel(self, "progs/quaddama.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(54015, "progs/quaddama.mdl"));
	// self.classname = "item_artifact_super_damage";
	QSETI(G->self, fld::classname, 100655, QSTR(54001, "item_artifact_super_damage"));
	// self.netname = "Quad Damage";
	QSETI(G->self, fld::netname, 100657, QSTR(54018, "Quad Damage"));
	// self.vr_itemId = IID_QUAD;
	QSETF(G->self, fld::vr_itemId, 100659, G->MOVETYPE_BOUNCE_);
	// setsize(self, '-8 -8 -24', '8 8 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -8.0f, -24.0f), glm::vec3(8.0f, 8.0f, 32.0f));
	// if(deathmatch) { self.wait = 60; }
	if (G->deathmatch != 0.0f)
	{
		QSETF(G->self, fld::wait, 100667, 60.0f);
	}
	// StartItem();
	qc::StartItem();
	// };
	QCPP_LEAVE(); return;
}

// items.qc:2110
float Backpack_HasAmmo (int e)
{
	QCPP_ENTERF(874, 3);
	float t1 = F(78229); // (read before written on a path: the VM's slot)
	float t0;
	// return e.ammo_shells > 0 || e.ammo_nails > 0 || e.ammo_rockets > 0 || e.ammo_cells > 0 || e.ammo_lava_nails > 0 ||
	t0 = E(e)->ammo_shells > 0.0f;
	if (!QI(t0))
	{
		t1 = E(e)->ammo_nails > 0.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(e)->ammo_rockets > 0.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(e)->ammo_cells > 0.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(e)->ammo_lava_nails > 0.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// e.ammo_multi_rockets > 0 || e.ammo_plasma > 0;
		t1 = E(e)->ammo_multi_rockets > 0.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(e)->ammo_plasma > 0.0f;
	}
	return QRET(t0 || t1);
}

// items.qc:2119
void BackpackTouch ()
{
	QCPP_ENTERF(875, 3);
	float acount;
	int s, t0;
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.health <= 0)
	if (E(G->other)->health <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_backpack_last_empty = 0;
	G->vr_backpack_last_empty = 0.0f;
	// if(VR_Run_RefusesEnt(self)) return; // Melee Only: its rounds left in it (vr_run_meleeonly.qc)
	t0 = QI(qc::VR_Run_RefusesEnt(G->self) != 0.0f);
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// if(!Backpack_HasAmmo(self))
	t0 = QI(qc::Backpack_HasAmmo(G->self));
	if (!t0)
	{
		// self.classname, self.vr_wp_state, self.vr_monster_drop > 0, self.origin));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54019, "backpack: an empty one taken silently (%s, worn pack state %..."), QF(E(G->self)->classname), E(G->self)->vr_wp_state, float(E(G->self)->vr_monster_drop > 0.0f), E(G->self)->origin));
		// vr_backpack_empties = vr_backpack_empties + 1;
		G->vr_backpack_empties = G->vr_backpack_empties + 1.0f;
		// vr_backpack_last_empty = 1;
		G->vr_backpack_last_empty = 1.0f;
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// self = other;
		G->self = G->other;
		// return;
		QCPP_LEAVE(); return;
	}
	// self.ammo_shells = max(0, self.ammo_shells);
	F(OFS_RETURN) = qbi::max_(0.0f, E(G->self)->ammo_shells);
	QSETF(G->self, fld::ammo_shells, 100735, F(OFS_RETURN));
	// self.ammo_nails = max(0, self.ammo_nails);
	F(OFS_RETURN) = qbi::max_(0.0f, E(G->self)->ammo_nails);
	QSETF(G->self, fld::ammo_nails, 100740, F(OFS_RETURN));
	// self.ammo_rockets = max(0, self.ammo_rockets);
	F(OFS_RETURN) = qbi::max_(0.0f, E(G->self)->ammo_rockets);
	QSETF(G->self, fld::ammo_rockets, 100745, F(OFS_RETURN));
	// self.ammo_cells = max(0, self.ammo_cells);
	F(OFS_RETURN) = qbi::max_(0.0f, E(G->self)->ammo_cells);
	QSETF(G->self, fld::ammo_cells, 100750, F(OFS_RETURN));
	// self.ammo_lava_nails = max(0, self.ammo_lava_nails);
	F(OFS_RETURN) = qbi::max_(0.0f, E(G->self)->ammo_lava_nails);
	QSETF(G->self, fld::ammo_lava_nails, 100755, F(OFS_RETURN));
	// self.ammo_multi_rockets = max(0, self.ammo_multi_rockets);
	F(OFS_RETURN) = qbi::max_(0.0f, E(G->self)->ammo_multi_rockets);
	QSETF(G->self, fld::ammo_multi_rockets, 100760, F(OFS_RETURN));
	// self.ammo_plasma = max(0, self.ammo_plasma);
	F(OFS_RETURN) = qbi::max_(0.0f, E(G->self)->ammo_plasma);
	QSETF(G->self, fld::ammo_plasma, 100765, F(OFS_RETURN));
	// VRItemPickupHaptic(other);
	qc::VRItemPickupHaptic(G->other);
	// acount = 0;
	acount = 0.0f;
	// sprint(other, "You get ");
	qc::sprint(G->other, QSTR(54020, "You get "));
	// other.ammo_shells += self.ammo_shells;
	t0 = QI(E(G->other)->ammo_shells + E(G->self)->ammo_shells);
	QSETF(G->other, fld::ammo_shells, 100776, QF(t0));
	// other.ammo_nails += self.ammo_nails;
	t0 = QI(E(G->other)->ammo_nails + E(G->self)->ammo_nails);
	QSETF(G->other, fld::ammo_nails, 100781, QF(t0));
	// other.ammo_rockets += self.ammo_rockets;
	t0 = QI(E(G->other)->ammo_rockets + E(G->self)->ammo_rockets);
	QSETF(G->other, fld::ammo_rockets, 100786, QF(t0));
	// other.ammo_cells += self.ammo_cells;
	t0 = QI(E(G->other)->ammo_cells + E(G->self)->ammo_cells);
	QSETF(G->other, fld::ammo_cells, 100791, QF(t0));
	// other.ammo_lava_nails += self.ammo_lava_nails;
	t0 = QI(E(G->other)->ammo_lava_nails + E(G->self)->ammo_lava_nails);
	QSETF(G->other, fld::ammo_lava_nails, 100796, QF(t0));
	// other.ammo_multi_rockets += self.ammo_multi_rockets;
	t0 = QI(E(G->other)->ammo_multi_rockets + E(G->self)->ammo_multi_rockets);
	QSETF(G->other, fld::ammo_multi_rockets, 100801, QF(t0));
	// other.ammo_plasma += self.ammo_plasma;
	t0 = QI(E(G->other)->ammo_plasma + E(G->self)->ammo_plasma);
	QSETF(G->other, fld::ammo_plasma, 100806, QF(t0));
	// bound_other_ammo();
	qc::bound_other_ammo();
	// if(self.ammo_shells)
	if (E(G->self)->ammo_shells != 0.0f)
	{
		// if(acount)
		if (acount != 0.0f)
		{
			// sprint(other, ", ");
			qc::sprint(G->other, QSTR(54021, ", "));
		}
		// acount = 1;
		acount = 1.0f;
		// s = ftos(self.ammo_shells);
		s = QBUILTINI(qb::ftos, E(G->self)->ammo_shells);
		// sprint(other, s);
		qc::sprint(G->other, s);
		// sprint(other, " shells");
		qc::sprint(G->other, QSTR(54022, " shells"));
	}
	// if(self.ammo_nails)
	if (E(G->self)->ammo_nails != 0.0f)
	{
		// if(acount)
		if (acount != 0.0f)
		{
			// sprint(other, ", ");
			qc::sprint(G->other, QSTR(54021, ", "));
		}
		// acount = 1;
		acount = 1.0f;
		// s = ftos(self.ammo_nails);
		s = QBUILTINI(qb::ftos, E(G->self)->ammo_nails);
		// sprint(other, s);
		qc::sprint(G->other, s);
		// sprint(other, " nails");
		qc::sprint(G->other, QSTR(54023, " nails"));
	}
	// if(self.ammo_rockets)
	if (E(G->self)->ammo_rockets != 0.0f)
	{
		// if(acount)
		if (acount != 0.0f)
		{
			// sprint(other, ", ");
			qc::sprint(G->other, QSTR(54021, ", "));
		}
		// acount = 1;
		acount = 1.0f;
		// s = ftos(self.ammo_rockets);
		s = QBUILTINI(qb::ftos, E(G->self)->ammo_rockets);
		// sprint(other, s);
		qc::sprint(G->other, s);
		// sprint(other, " rockets");
		qc::sprint(G->other, QSTR(54024, " rockets"));
	}
	// if(self.ammo_cells)
	if (E(G->self)->ammo_cells != 0.0f)
	{
		// if(acount)
		if (acount != 0.0f)
		{
			// sprint(other, ", ");
			qc::sprint(G->other, QSTR(54021, ", "));
		}
		// acount = 1;
		acount = 1.0f;
		// s = ftos(self.ammo_cells);
		s = QBUILTINI(qb::ftos, E(G->self)->ammo_cells);
		// sprint(other, s);
		qc::sprint(G->other, s);
		// sprint(other, " cells");
		qc::sprint(G->other, QSTR(54025, " cells"));
	}
	// if(self.ammo_lava_nails)
	if (E(G->self)->ammo_lava_nails != 0.0f)
	{
		// if(acount)
		if (acount != 0.0f)
		{
			// sprint(other, ", ");
			qc::sprint(G->other, QSTR(54021, ", "));
		}
		// acount = 1;
		acount = 1.0f;
		// s = ftos(self.ammo_lava_nails);
		s = QBUILTINI(qb::ftos, E(G->self)->ammo_lava_nails);
		// sprint(other, s);
		qc::sprint(G->other, s);
		// sprint(other, " lava nails");
		qc::sprint(G->other, QSTR(54026, " lava nails"));
	}
	// if(self.ammo_multi_rockets)
	if (E(G->self)->ammo_multi_rockets != 0.0f)
	{
		// if(acount)
		if (acount != 0.0f)
		{
			// sprint(other, ", ");
			qc::sprint(G->other, QSTR(54021, ", "));
		}
		// acount = 1;
		acount = 1.0f;
		// s = ftos(self.ammo_multi_rockets);
		s = QBUILTINI(qb::ftos, E(G->self)->ammo_multi_rockets);
		// sprint(other, s);
		qc::sprint(G->other, s);
		// sprint(other, " multi rockets");
		qc::sprint(G->other, QSTR(54027, " multi rockets"));
	}
	// if(self.ammo_plasma)
	if (E(G->self)->ammo_plasma != 0.0f)
	{
		// if(acount)
		if (acount != 0.0f)
		{
			// sprint(other, ", ");
			qc::sprint(G->other, QSTR(54021, ", "));
		}
		// acount = 1;
		acount = 1.0f;
		// s = ftos(self.ammo_plasma);
		s = QBUILTINI(qb::ftos, E(G->self)->ammo_plasma);
		// sprint(other, s);
		qc::sprint(G->other, s);
		// sprint(other, " plasma balls");
		qc::sprint(G->other, QSTR(54028, " plasma balls"));
	}
	// sprint(other, "\n");
	qc::sprint(G->other, QSTR(53510, "\n"));
	// sound(other, CHAN_ITEM, "weapons/lock4.wav", 1, ATTN_NORM);
	qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(53947, "weapons/lock4.wav"), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// self = other;
	G->self = G->other;
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo();
	// };
	QCPP_LEAVE(); return;
}

// items.qc:2258
void backpack_think ()
{
	QCPP_ENTERF(876, 6);
	// self.nextthink = time + 0.02;
	QSETF(G->self, fld::nextthink, 100953, G->time + 0.0199999996f);
	// if(self.carry_player != world)
	if (E(G->self)->carry_player != G->world)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// forcegrabbable_think_impl();
	qc::forcegrabbable_think_impl();
	// }
	QCPP_LEAVE(); return;
}

// items.qc:2275
void DropBackpack ()
{
	QCPP_ENTERF(877, 2);
	float t0;
	int item;
	// if(MG3_NoBackpack(self))
	t0 = qc::MG3_NoBackpack(G->self) != 0.0f;
	if (QI(t0))
	{
		// return; // QVR: Dawn of the Machine's monsters drop none (vr_mg3_bn.qc)
		QCPP_LEAVE(); return;
	}
	// if(self.vr_dummy_dead)
	if (E(G->self)->vr_dummy_dead != 0.0f)
	{
		// return; // VR: the firing range's training dummy killed as its enemy (vr_dummy.qc): no loot
		QCPP_LEAVE(); return;
	}
	// if(!Backpack_HasAmmo(self))
	t0 = qc::Backpack_HasAmmo(G->self);
	if (!QI(t0))
	{
		// return;    // nothing in it (QVR: more than none of something: a sum of a negative and a positive was "something")
		QCPP_LEAVE(); return;
	}
	// entity item = spawn();
	item = QBUILTINI(qb::spawn);
	// item.origin = self.origin - '0 0 24';
	QSETV3(item, fld::origin, 100979, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 24.0f));
	// if((self.flags & FL_MONSTER) || self.vr_was_monster) // (a gibbed one's head: SoldierDrop after ThrowHead)
	t0 = (float)((int)E(G->self)->flags & (int)G->FL_MONSTER_);
	if (t0 || E(G->self)->vr_was_monster)
	{
		// item.vr_monster_drop = time; // it can't hurt players just yet (vr_prop_drop_grace: vr_carry.qc VR_Prop_Flung)
		QSETF(item, fld::vr_monster_drop, 100987, G->time);
	}
	// item.ammo_shells = self.ammo_shells;
	QSETF(item, fld::ammo_shells, 100990, E(G->self)->ammo_shells);
	// item.ammo_nails = self.ammo_nails;
	QSETF(item, fld::ammo_nails, 100993, E(G->self)->ammo_nails);
	// item.ammo_rockets = self.ammo_rockets;
	QSETF(item, fld::ammo_rockets, 100996, E(G->self)->ammo_rockets);
	// item.ammo_cells = self.ammo_cells;
	QSETF(item, fld::ammo_cells, 100999, E(G->self)->ammo_cells);
	// item.ammo_lava_nails = self.ammo_lava_nails; // QVR: Rogue's too (BackpackTouch takes them; the check above counts them)
	QSETF(item, fld::ammo_lava_nails, 101002, E(G->self)->ammo_lava_nails);
	// item.ammo_multi_rockets = self.ammo_multi_rockets;
	QSETF(item, fld::ammo_multi_rockets, 101005, E(G->self)->ammo_multi_rockets);
	// item.ammo_plasma = self.ammo_plasma;
	QSETF(item, fld::ammo_plasma, 101008, E(G->self)->ammo_plasma);
	// item.velocity_z = 300;
	QSETF(item, fld::velocity_z, 101010, 300.0f);
	// item.velocity_x = -100 + (random() * 200);
	t0 = qbi::random() * 200.0f;
	QSETF(item, fld::velocity, 101015, -100.0f + t0);
	// item.velocity_y = -100 + (random() * 200);
	t0 = qbi::random() * 200.0f;
	QSETF(item, fld::velocity_y, 101020, -100.0f + t0);
	// item.angles_z = 90;
	QSETF(item, fld::angles_z, 101022, 90.0f);
	// item.angles_y = random() * 360;
	t0 = qbi::random() * 360.0f;
	QSETF(item, fld::angles_y, 101026, t0);
	// Backpack_Setup(item, 0.75);
	qc::Backpack_Setup(item, 0.75f);
	// if(self.vr_hum_look > 0)
	if (E(G->self)->vr_hum_look > 0.0f)
	{
		// item.vr_hum_look = (self.vr_hum_look & 4095) + 4096;
		QSETF(item, fld::vr_hum_look, 101037, (float)((int)E(G->self)->vr_hum_look & (int)4095.0f) + 4096.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// items.qc:2321
void Backpack_Setup (int item, float scaleFactor)
{
	QCPP_ENTERF(878, 9);
	int t0;
	glm::vec3 factorVector;
	// item.flags = FL_ITEM;
	QSETF(item, fld::flags, 101040, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// item.solid = SOLID_NOT_BUT_TOUCHABLE;
	QSETF(item, fld::solid, 101042, G->AID_LAVA_NAILS_);
	// item.movetype = MOVETYPE_TOSS;
	QSETF(item, fld::movetype, 101044, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setmodel(item, "progs/backpack.mdl");
	QBUILTIN(qb::setmodel, item, QSTR(54033, "progs/backpack.mdl"));
	// vector factorVector = VR_ScaleUtil_GetUniformScaleVector(scaleFactor);
	factorVector = qc::VR_ScaleUtil_GetUniformScaleVector(scaleFactor);
	// VR_ScaleUtil_SetScale(item, factorVector);
	qc::VR_ScaleUtil_SetScale(item, factorVector);
	// setsize(item, '-10 -10 0' * scaleFactor, '10 10 18' * scaleFactor);
	QBUILTIN(qb::setsize, item, glm::vec3(-10.0f, -10.0f, 0.0f) * scaleFactor, glm::vec3(10.0f, 10.0f, 18.0f) * scaleFactor);
	// item.model_offset = '0 120 0';
	QSETV3(item, fld::model_offset, 101061, glm::vec3(0.0f, 120.0f, 0.0f));
	// item.handtouch = BackpackTouch;
	QSETI(item, fld::handtouch, 101063, G->BackpackTouch);
	// MakeGrabbable(item);
	qc::MakeGrabbable(item);
	// item.solid = SOLID_NOT_BUT_TOUCHABLE;
	QSETF(item, fld::solid, 101067, G->AID_LAVA_NAILS_);
	// item.flags |= FL_FORCEGRABBABLE;
	QSETF(item, fld::flags, 101071, (float)((int)E(item)->flags | (int)G->FL_FORCEGRABBABLE_));
	// SetThrownWeaponDealDamage(item, FALSE);
	qc::SetThrownWeaponDealDamage(item, G->cVR_OffHand);
	// SetThrownWeaponDisappearOnHit(item, FALSE);
	qc::SetThrownWeaponDisappearOnHit(item, G->cVR_OffHand);
	// item.think = backpack_think; // no deathmatch return: it has no place of its own
	QSETI(item, fld::think, 101079, G->backpack_think);
	// item.nextthink = time + 0.02;
	QSETF(item, fld::nextthink, 101082, G->time + 0.0199999996f);
	// item.touch = forcegrabbable_touch;
	QSETI(item, fld::touch, 101084, G->forcegrabbable_touch);
	// item.owner = world;
	QSETI(item, fld::owner, 101086, G->world);
	// item.throwhit = QVR_THROWHIT_HIT;
	QSETF(item, fld::throwhit, 101088, G->TRUE_);
	// item.vr_rigid = 1;
	QSETF(item, fld::vr_rigid, 101090, 1.0f);
	// item.vr_spin_x = crandom() * 2;
	t0 = QI(qc::crandom() * 2.0f);
	QSETF(item, fld::vr_spin, 101094, QF(t0));
	// item.vr_spin_y = crandom() * 2;
	t0 = QI(qc::crandom() * 2.0f);
	QSETF(item, fld::vr_spin_y, 101098, QF(t0));
	// item.vr_spin_z = crandom() * 4;
	t0 = QI(qc::crandom() * 4.0f);
	QSETF(item, fld::vr_spin_z, 101102, QF(t0));
	// item.nextthink2 = time + 120;    // remove after 2 minutes
	QSETF(item, fld::nextthink2, 101105, G->time + 120.0f);
	// item.think2 = SUB_Remove;
	QSETI(item, fld::think2, 101107, G->SUB_Remove);
	// VR_Carry_Setup(item);
	qc::VR_Carry_Setup(item);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VRItemPickupHaptic ()
{
	float *const qg = qcvm->globals;
	qc::VRItemPickupHaptic (I(OFS_PARM0));
	QCPP_DONEG();
}
void SUB_regen ()
{
	float *const qg = qcvm->globals;
	qc::SUB_regen ();
	QCPP_DONEG();
}
void noclass ()
{
	float *const qg = qcvm->globals;
	qc::noclass ();
	QCPP_DONEG();
}
void IsAmmoBox ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::IsAmmoBox (I(OFS_PARM0));
}
void ShouldDropImpl ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ShouldDropImpl (F(OFS_PARM0), F(OFS_PARM1));
}
void ShouldDropEnemyWpn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ShouldDropEnemyWpn (F(OFS_PARM0));
}
void ShouldDropAmmoBox ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ShouldDropAmmoBox (F(OFS_PARM0));
}
void SpawnAmmoBoxWeaponsImpl ()
{
	float *const qg = qcvm->globals;
	qc::SpawnAmmoBoxWeaponsImpl (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AmmoBox_Roll ()
{
	float *const qg = qcvm->globals;
	qc::VR_AmmoBox_Roll (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void SpawnAmmoBoxWeapons ()
{
	float *const qg = qcvm->globals;
	qc::SpawnAmmoBoxWeapons (I(OFS_PARM0));
	QCPP_DONEG();
}
void VRScalePickup ()
{
	float *const qg = qcvm->globals;
	qc::VRScalePickup ();
	QCPP_DONEG();
}
void VRFloatPickup ()
{
	float *const qg = qcvm->globals;
	qc::VRFloatPickup ();
	QCPP_DONEG();
}
void PlaceItem ()
{
	float *const qg = qcvm->globals;
	qc::PlaceItem ();
	QCPP_DONEG();
}
void VRBoxObjectNow ()
{
	float *const qg = qcvm->globals;
	qc::VRBoxObjectNow ();
	QCPP_DONEG();
}
void VRPlaceItemNow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VRPlaceItemNow ();
}
void StartItem ()
{
	float *const qg = qcvm->globals;
	qc::StartItem ();
	QCPP_DONEG();
}
void T_Heal ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::T_Heal (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void item_health ()
{
	float *const qg = qcvm->globals;
	qc::item_health ();
	QCPP_DONEG();
}
void health_touch ()
{
	float *const qg = qcvm->globals;
	qc::health_touch ();
	QCPP_DONEG();
}
void item_megahealth_rot ()
{
	float *const qg = qcvm->globals;
	qc::item_megahealth_rot ();
	QCPP_DONEG();
}
void VR_Armor_Tier ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Armor_Tier (I(OFS_PARM0));
}
void armor_touch ()
{
	float *const qg = qcvm->globals;
	qc::armor_touch ();
	QCPP_DONEG();
}
void impl_equipment_item ()
{
	float *const qg = qcvm->globals;
	qc::impl_equipment_item (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_PickupObj_Enabled ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PickupObj_Enabled (I(OFS_PARM0));
}
void VR_Armor_IsShard ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Armor_IsShard (I(OFS_PARM0));
}
void VR_Armor_IsBetter ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Armor_IsBetter (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Armor_PointAtTorso ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Armor_PointAtTorso (I(OFS_PARM0), QV(OFS_PARM1));
}
void VR_Armor_AtTorso ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Armor_AtTorso (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
}
void VR_PickupObj_Return ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupObj_Return (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PickupObj_Regen ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupObj_Regen ();
	QCPP_DONEG();
}
void VR_PickupObj_Taken ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupObj_Taken (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Armor_LetGo ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Armor_LetGo (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_PickupObj_Holster ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupObj_Holster (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Armor_HeldFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Armor_HeldFrame (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_PickupObj_WeaponTouch ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupObj_WeaponTouch ();
	QCPP_DONEG();
}
void VR_PickupObj_Handtouch ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupObj_Handtouch ();
	QCPP_DONEG();
}
void VR_PickupObj_Mark ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupObj_Mark (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PickupObj_Place ()
{
	float *const qg = qcvm->globals;
	qc::VR_PickupObj_Place ();
	QCPP_DONEG();
}
void impl_equipment_armor ()
{
	float *const qg = qcvm->globals;
	qc::impl_equipment_armor (F(OFS_PARM0));
	QCPP_DONEG();
}
void item_armor1 ()
{
	float *const qg = qcvm->globals;
	qc::item_armor1 ();
	QCPP_DONEG();
}
void item_armor2 ()
{
	float *const qg = qcvm->globals;
	qc::item_armor2 ();
	QCPP_DONEG();
}
void item_armorInv ()
{
	float *const qg = qcvm->globals;
	qc::item_armorInv ();
	QCPP_DONEG();
}
void item_armorinv ()
{
	float *const qg = qcvm->globals;
	qc::item_armorinv ();
	QCPP_DONEG();
}
void bound_other_ammo ()
{
	float *const qg = qcvm->globals;
	qc::bound_other_ammo ();
	QCPP_DONEG();
}
void weapon_touch ()
{
	float *const qg = qcvm->globals;
	qc::weapon_touch ();
	QCPP_DONEG();
}
void VR_WeaponPickup_Centre ()
{
	float *const qg = qcvm->globals;
	qc::VR_WeaponPickup_Centre ();
	QCPP_DONEG();
}
void weapon_item_think ()
{
	float *const qg = qcvm->globals;
	qc::weapon_item_think ();
	QCPP_DONEG();
}
void VR_WeaponPickup_SetModel ()
{
	float *const qg = qcvm->globals;
	qc::VR_WeaponPickup_SetModel (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void impl_weapon_item ()
{
	float *const qg = qcvm->globals;
	qc::impl_weapon_item (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void weapon_shotgun ()
{
	float *const qg = qcvm->globals;
	qc::weapon_shotgun ();
	QCPP_DONEG();
}
void weapon_supershotgun ()
{
	float *const qg = qcvm->globals;
	qc::weapon_supershotgun ();
	QCPP_DONEG();
}
void weapon_nailgun ()
{
	float *const qg = qcvm->globals;
	qc::weapon_nailgun ();
	QCPP_DONEG();
}
void weapon_supernailgun ()
{
	float *const qg = qcvm->globals;
	qc::weapon_supernailgun ();
	QCPP_DONEG();
}
void weapon_grenadelauncher ()
{
	float *const qg = qcvm->globals;
	qc::weapon_grenadelauncher ();
	QCPP_DONEG();
}
void weapon_rocketlauncher ()
{
	float *const qg = qcvm->globals;
	qc::weapon_rocketlauncher ();
	QCPP_DONEG();
}
void weapon_lightning ()
{
	float *const qg = qcvm->globals;
	qc::weapon_lightning ();
	QCPP_DONEG();
}
void ammo_touch ()
{
	float *const qg = qcvm->globals;
	qc::ammo_touch ();
	QCPP_DONEG();
}
void PlacedItem ()
{
	float *const qg = qcvm->globals;
	qc::PlacedItem ();
	QCPP_DONEG();
}
void forcegrabbable_item_reposition ()
{
	float *const qg = qcvm->globals;
	qc::forcegrabbable_item_reposition (F(OFS_PARM0));
	QCPP_DONEG();
}
void forcegrabbable_item_think ()
{
	float *const qg = qcvm->globals;
	qc::forcegrabbable_item_think ();
	QCPP_DONEG();
}
void MakeItemGrabbable ()
{
	float *const qg = qcvm->globals;
	qc::MakeItemGrabbable ();
	QCPP_DONEG();
}
void AfterPlacementAmmoBox ()
{
	float *const qg = qcvm->globals;
	qc::AfterPlacementAmmoBox ();
	QCPP_DONEG();
}
void AfterPlacementHealthBox ()
{
	float *const qg = qcvm->globals;
	qc::AfterPlacementHealthBox ();
	QCPP_DONEG();
}
void impl_item_ammo_pickup ()
{
	float *const qg = qcvm->globals;
	qc::impl_item_ammo_pickup (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), QV(OFS_PARM5));
	QCPP_DONEG();
}
void item_shells ()
{
	float *const qg = qcvm->globals;
	qc::item_shells ();
	QCPP_DONEG();
}
void item_spikes ()
{
	float *const qg = qcvm->globals;
	qc::item_spikes ();
	QCPP_DONEG();
}
void item_lava_spikes ()
{
	float *const qg = qcvm->globals;
	qc::item_lava_spikes ();
	QCPP_DONEG();
}
void item_rockets ()
{
	float *const qg = qcvm->globals;
	qc::item_rockets ();
	QCPP_DONEG();
}
void item_multi_rockets ()
{
	float *const qg = qcvm->globals;
	qc::item_multi_rockets ();
	QCPP_DONEG();
}
void item_cells ()
{
	float *const qg = qcvm->globals;
	qc::item_cells ();
	QCPP_DONEG();
}
void item_plasma ()
{
	float *const qg = qcvm->globals;
	qc::item_plasma ();
	QCPP_DONEG();
}
void key_touch ()
{
	float *const qg = qcvm->globals;
	qc::key_touch ();
	QCPP_DONEG();
}
void VR_KeyStyle ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_KeyStyle ();
}
void key_setsounds ()
{
	float *const qg = qcvm->globals;
	qc::key_setsounds ();
	QCPP_DONEG();
}
void item_key1 ()
{
	float *const qg = qcvm->globals;
	qc::item_key1 ();
	QCPP_DONEG();
}
void item_key2 ()
{
	float *const qg = qcvm->globals;
	qc::item_key2 ();
	QCPP_DONEG();
}
void sigil_touch ()
{
	float *const qg = qcvm->globals;
	qc::sigil_touch ();
	QCPP_DONEG();
}
void item_sigil ()
{
	float *const qg = qcvm->globals;
	qc::item_sigil ();
	QCPP_DONEG();
}
void powerup_touch ()
{
	float *const qg = qcvm->globals;
	qc::powerup_touch ();
	QCPP_DONEG();
}
void item_artifact_invulnerability ()
{
	float *const qg = qcvm->globals;
	qc::item_artifact_invulnerability ();
	QCPP_DONEG();
}
void item_artifact_envirosuit ()
{
	float *const qg = qcvm->globals;
	qc::item_artifact_envirosuit ();
	QCPP_DONEG();
}
void item_artifact_invisibility ()
{
	float *const qg = qcvm->globals;
	qc::item_artifact_invisibility ();
	QCPP_DONEG();
}
void item_artifact_super_damage ()
{
	float *const qg = qcvm->globals;
	qc::item_artifact_super_damage ();
	QCPP_DONEG();
}
void Backpack_HasAmmo ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::Backpack_HasAmmo (I(OFS_PARM0));
}
void BackpackTouch ()
{
	float *const qg = qcvm->globals;
	qc::BackpackTouch ();
	QCPP_DONEG();
}
void backpack_think ()
{
	float *const qg = qcvm->globals;
	qc::backpack_think ();
	QCPP_DONEG();
}
void DropBackpack ()
{
	float *const qg = qcvm->globals;
	qc::DropBackpack ();
	QCPP_DONEG();
}
void Backpack_Setup ()
{
	float *const qg = qcvm->globals;
	qc::Backpack_Setup (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct
