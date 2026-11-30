// vr_mg3_items.cpp -- the game code of QuakeC's vr_mg3_items.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int armortype = 81;
constexpr int armorvalue = 82;
constexpr int solid = 9;
constexpr int model = 29;
constexpr int handtouch = 120;
constexpr int size = 39;
constexpr int distance = 539;
constexpr int netname = 74;
constexpr int health = 48;
constexpr int height = 536;
constexpr int noise = 101;
constexpr int vr_itemId = 119;
constexpr int classname = 28;
constexpr int spawnflags = 89;
constexpr int use = 43;
constexpr int style = 461;
} // namespace fld
namespace qb
{
constexpr int precache_sound = 18;
constexpr int precache_model = 19;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int ambientsound = 50;
constexpr int spawn = 13;
constexpr int bprint = 21;
constexpr int cvar_set = 49;
constexpr int MG3_sprint_args = 1922;
constexpr int makevectors = 2;
} // namespace qb
} // namespace

namespace qc
{

// vr_mg3_items.qc:29
void MG3_armor_shard_touch ()
{
	QCPP_ENTERF(2747, 3);
	float t0;
	int t1 = I(80793); // (read before written on a path: the VM's slot)
	// if(other.health <= 0 || other.classname != "player" || self.model == string_null) return;
	t0 = E(G->other)->health <= 0.0f;
	if (!QI(t0))
	{
		t1 = QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player")));
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(G->self)->model, G->string_null));
	}
	if (t0 || QF(t1))
	{
		QCPP_LEAVE(); return;
	}
	// if(other.armortype < 0.3) other.armortype = 0.3;
	if (E(G->other)->armortype < 0.300000012f)
	{
		QSETF(G->other, fld::armortype, 193034, 0.300000012f);
	}
	// if(other.armorvalue >= 200) return;
	if (E(G->other)->armorvalue >= 200.0f)
	{
		QCPP_LEAVE(); return;
	}
	// item_taken = TRUE; // (itemTouch: its targets fire)
	G->item_taken = G->TRUE_;
	// if(!VR_ItemUtil_EntHasItem(other, IID_ARMOR1) && !VR_ItemUtil_EntHasItem(other, IID_ARMOR2) && !VR_ItemUtil_EntHasItem(other, IID_ARMOR3))
	t0 = !qc::VR_ItemUtil_EntHasItem(G->other, G->TRUE_);
	if (QI(t0))
	{
		t1 = QI(!qc::VR_ItemUtil_EntHasItem(G->other, G->VR_ATT_DAGGER_));
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(!qc::VR_ItemUtil_EntHasItem(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_));
	}
	if (t0 && QF(t1))
	{
		// VR_ItemUtil_EntAddItem(other, IID_ARMOR1);
		qc::VR_ItemUtil_EntAddItem(G->other, G->TRUE_);
	}
	// other.armorvalue = min(200, other.armorvalue + 5);
	F(OFS_RETURN) = qbi::min_(200.0f, E(G->other)->armorvalue + 5.0f);
	QSETF(G->other, fld::armorvalue, 193066, F(OFS_RETURN));
	// if(other.ishuman) sprint(other, "$mg3_qc_armor_shard_touch");
	if (E(G->other)->ishuman != 0.0f)
	{
		qc::sprint(G->other, QSTR(56925, "$mg3_qc_armor_shard_touch"));
	}
	// VRItemPickupHaptic(other);
	qc::VRItemPickupHaptic(G->other);
	// sound(other, CHAN_ITEM, "items/armor1.wav", 1, ATTN_NORM);
	qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(53900, "items/armor1.wav"), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 193085, 0.0f);
	// self.model = string_null;
	QSETI(G->self, fld::model, 193087, G->string_null);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_armor_shard (0 .5 .8) (-16 -16 0) (16 16 56)
5 armour (green when none is worn), up to 200 (Dawn of the Machine; needs its model).
*/
// vr_mg3_items.qc:47
void item_armor_shard ()
{
	QCPP_ENTERF(2748, 2);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has("progs/armorshard.mdl") || VR_Has("owned/mg3/progs/armorshard.mdl"), "Dawn of the Machine")) return;
	t0 = qc::VR_Has(QSTR(56926, "progs/armorshard.mdl"));
	if (!(t0 != 0.0f))
	{
		F(OFS_RETURN) = qc::VR_Has(QSTR(56927, "owned/mg3/progs/armorshard.mdl"));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 || F(OFS_RETURN)), QSTR(56928, "Dawn of the Machine"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// precache_sound("items/armor1.wav");
	QBUILTIN(qb::precache_sound, QSTR(53900, "items/armor1.wav"));
	// if(VR_Has("progs/armorshard.mdl"))
	t0 = qc::VR_Has(QSTR(56926, "progs/armorshard.mdl")) != 0.0f;
	if (QI(t0))
	{
		// precache_model("progs/armorshard.mdl");
		QBUILTIN(qb::precache_model, QSTR(56926, "progs/armorshard.mdl"));
		// setmodel(self, "progs/armorshard.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(56926, "progs/armorshard.mdl"));
		// else
		// precache_model("owned/mg3/progs/armorshard.mdl");
	}
	else
	{
		QBUILTIN(qb::precache_model, QSTR(56927, "owned/mg3/progs/armorshard.mdl"));
		// setmodel(self, "owned/mg3/progs/armorshard.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(56927, "owned/mg3/progs/armorshard.mdl"));
		// self.handtouch = MG3_armor_shard_touch;
	}
	QSETI(G->self, fld::handtouch, 193120, G->MG3_armor_shard_touch);
	// setsize(self, '-16 -16 0', '16 16 56');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 56.0f));
	// StartItem();
	qc::StartItem();
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_ARMOUR); // VR: an object as armour is: worn at the torso, or put in a holster or a pouch (items.qc)
	qc::VR_PickupObj_Mark(G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_items.qc:74
void MG3_ring_touch ()
{
	QCPP_ENTERF(2749, 3);
	float t2 = F(80793); // (read before written on a path: the VM's slot)
	int t1;
	glm::vec3 from, org;
	// if(other.classname != "player" || other.health <= 0 || self.model == string_null) return;
	t1 = QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player")));
	if (!t1)
	{
		t2 = E(G->other)->health <= 0.0f;
	}
	t1 = QI(QF(t1) || t2);
	if (!t1)
	{
		t2 = QCPP_SEQ(E(G->self)->model, G->string_null);
	}
	if (QF(t1) || t2)
	{
		QCPP_LEAVE(); return;
	}
	// if((self.spawnflags & MG3_RING_OVERRIDE_DEST) && self.target != string_null) { teleport_touch(); return; }
	t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_));
	t2 = QF(t1) != 0.0f;
	if (QI(t2))
	{
		t2 = QCPP_SNE(E(G->self)->target, G->string_null);
	}
	if (QF(t1) && t2)
	{
		qc::teleport_touch();
		QCPP_LEAVE(); return;
	}
	// vector from = other.origin;
	from = E(G->other)->origin;
	// vector org = other.origin;
	org = E(G->other)->origin;
	// org_z = other.origin_z + self.height;
	org.z = E(G->other)->origin.z + E(G->self)->height;
	// if(self.height < 0) org_z = org_z + 1;
	if (E(G->self)->height < 0.0f)
	{
		org.z = org.z + 1.0f;
	}
	// setorigin(other, org);
	QBUILTIN(qb::setorigin, G->other, org);
	// spawn_tfog(org);
	qc::spawn_tfog(org);
	// spawn_tdeath(org, other);
	qc::spawn_tdeath(org, G->other);
	// VR_Carry_Teleported(other, from);
	qc::VR_Carry_Teleported(G->other, from);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_items.qc:87
void MG3_draught_fx ()
{
	QCPP_ENTERF(2750, 6);
	int oself;
	// ambientsound(self.origin + '0 0 8', "ambience/hum1.wav", 0.7, ATTN_STATIC);
	QBUILTIN(qb::ambientsound, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 8.0f), QSTR(56864, "ambience/hum1.wav"), 0.699999988f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// entity oself = self;
	oself = G->self;
	// self = spawn();
	G->self = QBUILTINI(qb::spawn);
	// setorigin(self, oself.origin + '0 0 8');
	QBUILTIN(qb::setorigin, G->self, E(oself)->origin + glm::vec3(0.0f, 0.0f, 8.0f));
	// self.size = '24 24 0';
	QSETV3(G->self, fld::size, 193187, glm::vec3(24.0f, 24.0f, 0.0f));
	// self.distance = 48;
	QSETF(G->self, fld::distance, 193189, 48.0f);
	// particle_tele();
	qc::particle_tele();
	// self = oself;
	G->self = oself;
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_items.qc:97
void MG3_DraughtSpawn (int mdl, int name, float defheight)
{
	QCPP_ENTERF(2751, 2);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has(mdl), "Dawn of the Machine")) return;
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has(mdl), QSTR(56928, "Dawn of the Machine"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// precache_sound("ambience/hum1.wav");
	QBUILTIN(qb::precache_sound, QSTR(56864, "ambience/hum1.wav"));
	// precache_model(mdl);
	QBUILTIN(qb::precache_model, mdl);
	// setmodel(self, mdl);
	QBUILTIN(qb::setmodel, G->self, mdl);
	// self.netname = name;
	QSETI(G->self, fld::netname, 193209, name);
	// setsize(self, '-16 -16 -24', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// self.health = 1;
	QSETF(G->self, fld::health, 193215, 1.0f);
	// if(!self.height) self.height = defheight;
	if (!QI(E(G->self)->height))
	{
		QSETF(G->self, fld::height, 193219, defheight);
	}
	// self.handtouch = MG3_ring_touch;
	QSETI(G->self, fld::handtouch, 193221, G->MG3_ring_touch);
	// if(!(self.spawnflags & MG3_ITEM_SPAWNED)) MG3_draught_fx();
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)))
	{
		qc::MG3_draught_fx();
	}
	// StartItem();
	qc::StartItem();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_draught_insight (0 .5 .8) (0 0 0) (32 32 32) OVERRIDE_DEST
A ring that moves the player who touches it by "height" (default -2048: down), or with OVERRIDE_DEST to its target
teleport destination (Dawn of the Machine; needs its model).
*/
// vr_mg3_items.qc:115
void item_draught_insight ()
{
	QCPP_ENTERF(2752, 3);
	// void() item_draught_insight = { MG3_DraughtSpawn(VR_ModelOr("progs/gold_ring.mdl", "owned/mg3/progs/gold_ring.mdl"), "$mg3_qc_ring_of_insight", -2048); };
	I(OFS_PARM0) = QSTR(56932, "progs/gold_ring.mdl");
	I(OFS_PARM1) = QSTR(56933, "owned/mg3/progs/gold_ring.mdl");
	QCPP_CALL(193231, 2, qct::VR_ModelOr);
	F(OFS_PARM0) = F(OFS_RETURN);
	I(OFS_PARM1) = QSTR(56934, "$mg3_qc_ring_of_insight");
	F(OFS_PARM2) = -2048.0f;
	QCPP_CALL(193235, 3, qct::MG3_DraughtSpawn);
	QCPP_LEAVE(); return;
}

/*QUAKED item_draught_stupor (0 .5 .8) (0 0 0) (32 32 32) OVERRIDE_DEST
A ring that moves the player who touches it by "height" (default 2048: up), or with OVERRIDE_DEST to its target
teleport destination (Dawn of the Machine; needs its model).
*/
// vr_mg3_items.qc:120
void item_draught_stupor ()
{
	QCPP_ENTERF(2753, 3);
	// void() item_draught_stupor = { MG3_DraughtSpawn(VR_ModelOr("progs/onyx_ring.mdl", "owned/mg3/progs/onyx_ring.mdl"), "$mg3_qc_ring_of_oblivion", 2048); };
	I(OFS_PARM0) = QSTR(56935, "progs/onyx_ring.mdl");
	I(OFS_PARM1) = QSTR(56936, "owned/mg3/progs/onyx_ring.mdl");
	QCPP_CALL(193239, 2, qct::VR_ModelOr);
	F(OFS_PARM0) = F(OFS_RETURN);
	I(OFS_PARM1) = QSTR(56937, "$mg3_qc_ring_of_oblivion");
	F(OFS_PARM2) = 2048.0f;
	QCPP_CALL(193243, 3, qct::MG3_DraughtSpawn);
	QCPP_LEAVE(); return;
}

/*QUAKED item_artifact_lavasuit (0 .5 .8) (-16 -16 -24) (16 16 32)
The player takes no damage from lava or slime for 30 seconds (Dawn of the Machine; the biosuit's model without its
data).
*/
// vr_mg3_items.qc:129
void item_artifact_lavasuit ()
{
	QCPP_ENTERF(2754, 3);
	int mdl;
	// string mdl = VR_ModelOr("progs/lavasuit.mdl", VR_ModelOr("owned/mg3/progs/lavasuit.mdl", "progs/suit.mdl"));
	I(OFS_RETURN) = qc::VR_ModelOr(QSTR(56939, "owned/mg3/progs/lavasuit.mdl"), QSTR(54006, "progs/suit.mdl"));
	mdl = qc::VR_ModelOr(QSTR(56938, "progs/lavasuit.mdl"), QI(F(OFS_RETURN)));
	// self.handtouch = powerup_touch;
	QSETI(G->self, fld::handtouch, 193252, G->powerup_touch);
	// precache_model(mdl);
	QBUILTIN(qb::precache_model, mdl);
	// precache_sound("items/suit.wav");
	QBUILTIN(qb::precache_sound, QSTR(54007, "items/suit.wav"));
	// precache_sound("items/suit2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54008, "items/suit2.wav"));
	// self.noise = "items/suit.wav";
	QSETI(G->self, fld::noise, 193260, QSTR(54007, "items/suit.wav"));
	// setmodel(self, mdl);
	QBUILTIN(qb::setmodel, G->self, mdl);
	// self.netname = "Lavasuit";
	QSETI(G->self, fld::netname, 193265, QSTR(56940, "Lavasuit"));
	// self.vr_itemId = IID_SUIT;
	QSETF(G->self, fld::vr_itemId, 193267, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// setsize(self, '-16 -16 -24', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// StartItem();
	qc::StartItem();
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER);
	qc::VR_PickupObj_Mark(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_items.qc:149
void MG3_hellknight_head_touch ()
{
	QCPP_ENTERF(2755, 3);
	float t1 = F(80793); // (read before written on a path: the VM's slot)
	int t0;
	// if(other.classname != "player" || other.health <= 0 || self.model == string_null) return;
	t0 = QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player")));
	if (!t0)
	{
		t1 = E(G->other)->health <= 0.0f;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		t1 = QCPP_SEQ(E(G->self)->model, G->string_null);
	}
	if (QF(t0) || t1)
	{
		QCPP_LEAVE(); return;
	}
	// item_taken = TRUE; // (itemTouch: its targets fire)
	G->item_taken = G->TRUE_;
	// bprint("$mg3_selected_bloody_nightmare");
	QBUILTIN(qb::bprint, QSTR(55735, "$mg3_selected_bloody_nightmare"));
	// serverflags = serverflags | MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED;
	G->serverflags = (float)((int)(float)((int)G->serverflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) | (int)G->VR_HANDGUARD_MAIN_);
	// cvar_set("vr_mg3_bn_discovered", "1");
	QBUILTIN(qb::cvar_set, QSTR(52669, "vr_mg3_bn_discovered"), QSTR(54853, "1"));
	// skill = 3;
	G->skill = 3.0f;
	// cvar_set("skill", "3");
	QBUILTIN(qb::cvar_set, QSTR(51107, "skill"), QSTR(54890, "3"));
	// VRItemPickupHaptic(other);
	qc::VRItemPickupHaptic(G->other);
	// sound(other, CHAN_ITEM, "player/tornoff2.wav", 1, ATTN_NORM);
	qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(55763, "player/tornoff2.wav"), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 193312, 0.0f);
	// self.model = string_null;
	QSETI(G->self, fld::model, 193314, G->string_null);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_items.qc:163
void MG3_tette_touch ()
{
	QCPP_ENTERF(2756, 3);
	float t1 = F(80793); // (read before written on a path: the VM's slot)
	int t0;
	// if(other.classname != "player" || other.health <= 0 || self.model == string_null) return;
	t0 = QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player")));
	if (!t0)
	{
		t1 = E(G->other)->health <= 0.0f;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		t1 = QCPP_SEQ(E(G->self)->model, G->string_null);
	}
	if (QF(t0) || t1)
	{
		QCPP_LEAVE(); return;
	}
	// item_taken = TRUE; // (itemTouch: its targets fire)
	G->item_taken = G->TRUE_;
	// if(other.ishuman) MG3_sprint_args(other, "$qc_got_item", self.netname);
	if (E(G->other)->ishuman != 0.0f)
	{
		QBUILTIN(qb::MG3_sprint_args, G->other, QSTR(56941, "$qc_got_item"), QF(E(G->self)->netname));
	}
	// serverflags = serverflags | MG3_SF_TETTE;
	G->serverflags = (float)((int)G->serverflags | (int)G->FL_ONGROUND_);
	// VRItemPickupHaptic(other);
	qc::VRItemPickupHaptic(G->other);
	// sound(other, CHAN_ITEM, "misc/secret.wav", 1, ATTN_NORM);
	qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(56845, "misc/secret.wav"), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 193349, 0.0f);
	// self.model = string_null;
	QSETI(G->self, fld::model, 193351, G->string_null);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_head_hellknight (0 .5 .8) (-16 -16 -16) (16 16 40)
The hell knight's head: taking it starts Bloody Nightmare (skill 3, harder monsters) and makes it selectable for good
(Dawn of the Machine).
*/
// vr_mg3_items.qc:178
void item_head_hellknight ()
{
	QCPP_ENTERF(2757, 3);
	float t0, t1;
	int mdl;
	glm::vec3 v0;
	// if(serverflags & MG3_SF_BN_ACTIVE) {
	if ((float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// if((serverflags & MG3_SF_BN_NEWGAME) && !(serverflags & MG3_SF_TETTE) && VR_Has("progs/g_bunny.mdl")) {
		t0 = (float)((int)G->serverflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = !(float)((int)G->serverflags & (int)G->FL_ONGROUND_);
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_Has(QSTR(56942, "progs/g_bunny.mdl"));
		}
		if (t0 && F(OFS_RETURN))
		{
			// precache_model("progs/g_bunny.mdl");
			QBUILTIN(qb::precache_model, QSTR(56942, "progs/g_bunny.mdl"));
			// setmodel(self, "progs/g_bunny.mdl");
			QBUILTIN(qb::setmodel, G->self, QSTR(56942, "progs/g_bunny.mdl"));
			// self.handtouch = MG3_tette_touch;
			QSETI(G->self, fld::handtouch, 193373, G->MG3_tette_touch);
			// self.netname = "$mg3_qc_newgameplus_item";
			QSETI(G->self, fld::netname, 193375, QSTR(56943, "$mg3_qc_newgameplus_item"));
			// else { // a megahealth instead
			goto s193410;
		}
		// self.classname = "item_health";
		QSETI(G->self, fld::classname, 193378, QSTR(54263, "item_health"));
		// self.spawnflags = H_MEGA;
		QSETF(G->self, fld::spawnflags, 193380, G->VR_ATT_DAGGER_);
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// setorigin(self, self.origin + v_right * 16 + v_forward * -16);
		v0 = E(G->self)->origin + (G->v_right * 16.0f);
		QBUILTIN(qb::setorigin, G->self, v0 + (G->v_forward * -16.0f));
		// item_health();
		qc::item_health();
		// return;
		QCPP_LEAVE(); return;
	}
	// string mdl = VR_ModelOr("progs/item_h_hellkn.mdl", "progs/h_hellkn.mdl");
	mdl = qc::VR_ModelOr(QSTR(56945, "progs/item_h_hellkn.mdl"), QSTR(53710, "progs/h_hellkn.mdl"));
	// precache_model(mdl);
	QBUILTIN(qb::precache_model, mdl);
	// precache_sound("player/tornoff2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55763, "player/tornoff2.wav"));
	// setmodel(self, mdl);
	QBUILTIN(qb::setmodel, G->self, mdl);
	// self.netname = "the Hell Knight's head";
	QSETI(G->self, fld::netname, 193406, QSTR(56946, "the Hell Knight's head"));
	// self.handtouch = MG3_hellknight_head_touch;
	QSETI(G->self, fld::handtouch, 193408, G->MG3_hellknight_head_touch);
	// setsize(self, '-16 -16 -16', '16 16 40');
s193410:
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -16.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// StartItem();
	qc::StartItem();
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER);
	qc::VR_PickupObj_Mark(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_items.qc:211
void MG3_ItemSpawn ()
{
	QCPP_ENTERF(2758, 1);
	// item_spawn();
	QCPP_CALL(193418, 0, qct::item_spawn);
	// sound(self, CHAN_VOICE, "items/itembk2.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(53877, "items/itembk2.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(193424, 5, qct::sound);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_items.qc:215
void MG3_ItemUnspawn ()
{
	QCPP_ENTERF(2759, 2);
	// precache_sound("items/itembk2.wav");
	QBUILTIN(qb::precache_sound, QSTR(53877, "items/itembk2.wav"));
	// item_unspawn();
	qc::item_unspawn();
	// self.use = MG3_ItemSpawn;
	QSETI(G->self, fld::use, 193429, G->MG3_ItemSpawn);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_items.qc:225
void MG3_sigil_touch ()
{
	QCPP_ENTERF(2760, 3);
	float t1 = F(80793); // (read before written on a path: the VM's slot)
	int t0;
	// if(other.classname != "player" || other.health <= 0 || self.model == string_null) return;
	t0 = QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player")));
	if (!t0)
	{
		t1 = E(G->other)->health <= 0.0f;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		t1 = QCPP_SEQ(E(G->self)->model, G->string_null);
	}
	if (QF(t0) || t1)
	{
		QCPP_LEAVE(); return;
	}
	// item_taken = TRUE; // (itemTouch: its targets fire)
	G->item_taken = G->TRUE_;
	// VRItemPickupHaptic(other);
	qc::VRItemPickupHaptic(G->other);
	// MG_PrintAll(self.netname);
	qc::MG_PrintAll(QI(QF(E(G->self)->netname)));
	// sound(other, CHAN_ITEM, self.noise, 1, ATTN_NORM);
	qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 193458, 0.0f);
	// self.model = string_null;
	QSETI(G->self, fld::model, 193460, G->string_null);
	// serverflags = serverflags | self.style;
	G->serverflags = (float)((int)G->serverflags | (int)E(G->self)->style);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_items.qc:236
void MG3_item_sigil ()
{
	QCPP_ENTERF(2761, 5);
	float hidden;
	int mdl;
	// float hidden = self.spawnflags & 128;
	hidden = (float)((int)E(G->self)->spawnflags & (int)128.0f);
	// if(!(self.spawnflags & 15)) self.spawnflags = self.spawnflags | 1;
	if (!QI((float)((int)E(G->self)->spawnflags & (int)15.0f)))
	{
		QSETF(G->self, fld::spawnflags, 193472, (float)((int)E(G->self)->spawnflags | (int)1.0f));
	}
	// precache_sound("misc/runekey.wav");
	QBUILTIN(qb::precache_sound, QSTR(53968, "misc/runekey.wav"));
	// self.noise = "misc/runekey.wav";
	QSETI(G->self, fld::noise, 193476, QSTR(53968, "misc/runekey.wav"));
	// if(self.spawnflags & 1) { self.style = 1; mdl = "progs/end1.mdl"; self.netname = "$mg3_qc_rune1"; }
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		QSETF(G->self, fld::style, 193482, 1.0f);
		mdl = QSTR(53990, "progs/end1.mdl");
		QSETI(G->self, fld::netname, 193485, QSTR(56947, "$mg3_qc_rune1"));
		// else if(self.spawnflags & 2) { self.style = 2; mdl = "progs/end2.mdl"; self.netname = "$mg3_qc_rune2"; }
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		QSETF(G->self, fld::style, 193492, 2.0f);
		mdl = QSTR(53991, "progs/end2.mdl");
		QSETI(G->self, fld::netname, 193495, QSTR(56948, "$mg3_qc_rune2"));
		// else if(self.spawnflags & 4) { self.style = 4; mdl = "progs/end3.mdl"; self.netname = "$mg3_qc_rune3"; }
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)4.0f) != 0.0f)
	{
		QSETF(G->self, fld::style, 193502, 4.0f);
		mdl = QSTR(53992, "progs/end3.mdl");
		QSETI(G->self, fld::netname, 193505, QSTR(56949, "$mg3_qc_rune3"));
		// else { self.style = 8; mdl = "progs/end4.mdl"; self.netname = "$mg3_qc_rune4"; }
	}
	else
	{
		QSETF(G->self, fld::style, 193508, 8.0f);
		mdl = QSTR(53993, "progs/end4.mdl");
		QSETI(G->self, fld::netname, 193511, QSTR(56950, "$mg3_qc_rune4"));
		// self.spawnflags = self.style + hidden;
	}
	QSETF(G->self, fld::spawnflags, 193515, E(G->self)->style + hidden);
	// precache_model(mdl);
	QBUILTIN(qb::precache_model, mdl);
	// setmodel(self, mdl);
	QBUILTIN(qb::setmodel, G->self, mdl);
	// self.handtouch = MG3_sigil_touch;
	QSETI(G->self, fld::handtouch, 193522, G->MG3_sigil_touch);
	// setsize(self, '-16 -16 -24', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// StartItem();
	qc::StartItem();
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER);
	qc::VR_PickupObj_Mark(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_armor_shard_touch ()
{
	float *const qg = qcvm->globals;
	qc::MG3_armor_shard_touch ();
	QCPP_DONEG();
}
void item_armor_shard ()
{
	float *const qg = qcvm->globals;
	qc::item_armor_shard ();
	QCPP_DONEG();
}
void MG3_ring_touch ()
{
	float *const qg = qcvm->globals;
	qc::MG3_ring_touch ();
	QCPP_DONEG();
}
void MG3_draught_fx ()
{
	float *const qg = qcvm->globals;
	qc::MG3_draught_fx ();
	QCPP_DONEG();
}
void MG3_DraughtSpawn ()
{
	float *const qg = qcvm->globals;
	qc::MG3_DraughtSpawn (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void item_draught_insight ()
{
	float *const qg = qcvm->globals;
	qc::item_draught_insight ();
	QCPP_DONEG();
}
void item_draught_stupor ()
{
	float *const qg = qcvm->globals;
	qc::item_draught_stupor ();
	QCPP_DONEG();
}
void item_artifact_lavasuit ()
{
	float *const qg = qcvm->globals;
	qc::item_artifact_lavasuit ();
	QCPP_DONEG();
}
void MG3_hellknight_head_touch ()
{
	float *const qg = qcvm->globals;
	qc::MG3_hellknight_head_touch ();
	QCPP_DONEG();
}
void MG3_tette_touch ()
{
	float *const qg = qcvm->globals;
	qc::MG3_tette_touch ();
	QCPP_DONEG();
}
void item_head_hellknight ()
{
	float *const qg = qcvm->globals;
	qc::item_head_hellknight ();
	QCPP_DONEG();
}
void MG3_ItemSpawn ()
{
	float *const qg = qcvm->globals;
	qc::MG3_ItemSpawn ();
	QCPP_DONEG();
}
void MG3_ItemUnspawn ()
{
	float *const qg = qcvm->globals;
	qc::MG3_ItemUnspawn ();
	QCPP_DONEG();
}
void MG3_sigil_touch ()
{
	float *const qg = qcvm->globals;
	qc::MG3_sigil_touch ();
	QCPP_DONEG();
}
void MG3_item_sigil ()
{
	float *const qg = qcvm->globals;
	qc::MG3_item_sigil ();
	QCPP_DONEG();
}
} // namespace qct
