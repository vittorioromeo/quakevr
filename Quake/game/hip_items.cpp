// hip_items.cpp -- the game code of QuakeC's hip_items.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_mg3.h"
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
constexpr int mdl = 496;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int solid = 9;
constexpr int model = 29;
constexpr int wetsuit_time = 2740;
constexpr int wetsuit_finished = 2739;
constexpr int empathy_time = 2742;
constexpr int empathy_finished = 2741;
constexpr int handtouch = 120;
constexpr int noise = 101;
constexpr int netname = 74;
constexpr int vr_itemId = 119;
constexpr int frame = 30;
constexpr int enemy = 75;
constexpr int search_time = 472;
constexpr int velocity = 16;
constexpr int touch = 42;
constexpr int takedamage = 59;
constexpr int use = 43;
constexpr int classname = 28;
constexpr int movetype = 8;
constexpr int avelocity = 22;
constexpr int health = 48;
constexpr int th_die = 468;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_melee = 466;
constexpr int th_missile = 465;
constexpr int flags = 76;
constexpr int deathtype = 495;
constexpr int pausetime = 515;
constexpr int movedir = 96;
constexpr int origin = 10;
constexpr int oldorigin = 13;
constexpr int lastvictim = 2748;
constexpr int dmg = 518;
constexpr int delay = 512;
constexpr int cnt = 519;
constexpr int t_length = 500;
constexpr int t_width = 501;
constexpr int targetname = 91;
constexpr int dest = 502;
constexpr int wait = 511;
constexpr int duration = 2769;
constexpr int huntingcharmer = 2765;
constexpr int state = 529;
constexpr int next_ent = 2770;
constexpr int attack_state = 473;
constexpr int struck_by_mjolnir = 2771;
constexpr int distance = 539;
constexpr int owner = 95;
constexpr int attack_finished = 475;
constexpr int ltime = 7;
constexpr int speed = 470;
} // namespace fld
namespace qb
{
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int findradius = 20;
constexpr int WriteVec3 = 273;
constexpr int remove = 14;
constexpr int checkclient = 16;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int spawn = 13;
constexpr int find = 17;
constexpr int bprint = 21;
} // namespace qb
} // namespace

namespace qc
{

// hip_items.qc:21
void HIP_powerup_touch ()
{
	QCPP_ENTERF(6520, 3);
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
	// item_taken = TRUE; // (itemTouch fires its targets: Hipnotic's own call here fired them a second time)
	G->item_taken = G->TRUE_;
	// sprint(other, "You got the ");
	qc::sprint(G->other, QSTR(53930, "You got the "));
	// sprint(other, self.netname);
	qc::sprint(G->other, QI(QF(E(G->self)->netname)));
	// sprint(other,"\n");
	qc::sprint(G->other, QSTR(53510, "\n"));
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// self.mdl = self.model;
		QSETI(G->self, fld::mdl, 367238, E(G->self)->model);
		// self.nextthink = time + 60;
		QSETF(G->self, fld::nextthink, 367241, G->time + 60.0f);
		// self.think = SUB_regen;
		QSETI(G->self, fld::think, 367243, G->SUB_regen);
	}
	// sound(other, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->other, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 367254, 0.0f);
	// VR_ItemUtil_EntAddItem(other, self.vr_itemId);
	qc::VR_ItemUtil_EntAddItem(G->other, E(G->self)->vr_itemId);
	// self.model = string_null;
	QSETI(G->self, fld::model, 367259, G->string_null);
	// if(self.classname == "item_artifact_wetsuit")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(57162, "item_artifact_wetsuit")))
	{
		// other.wetsuit_time = 1;
		QSETF(G->other, fld::wetsuit_time, 367264, 1.0f);
		// other.wetsuit_finished = time + 30;
		QSETF(G->other, fld::wetsuit_finished, 367267, G->time + 30.0f);
	}
	// if(self.classname == "item_artifact_empathy_shields")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(57161, "item_artifact_empathy_shields")))
	{
		// other.empathy_time = 1;
		QSETF(G->other, fld::empathy_time, 367272, 1.0f);
		// other.empathy_finished = time + 30;
		QSETF(G->other, fld::empathy_finished, 367275, G->time + 30.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_artifact_wetsuit (0 .5 .8) (-16 -16 -24) (16 16 32)
Player takes no damage from electrical attacks and swims faster for 30 seconds
*/
// hip_items.qc:69
void item_artifact_wetsuit ()
{
	QCPP_ENTERF(6521, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/wetsuit.mdl", "sound/items/suit2.wav", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(53433, "progs/wetsuit.mdl"), QSTR(62107, "sound/items/suit2.wav"), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.handtouch = HIP_powerup_touch;
	QSETI(G->self, fld::handtouch, 367289, G->HIP_powerup_touch);
	// precache_model("progs/wetsuit.mdl");
	QBUILTIN(qb::precache_model, QSTR(53433, "progs/wetsuit.mdl"));
	// precache_sound("misc/wetsuit.wav");
	QBUILTIN(qb::precache_sound, QSTR(56571, "misc/wetsuit.wav"));
	// precache_sound("misc/weton.wav");
	QBUILTIN(qb::precache_sound, QSTR(62109, "misc/weton.wav"));
	// precache_sound("items/suit2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54008, "items/suit2.wav"));
	// self.noise = "misc/weton.wav";
	QSETI(G->self, fld::noise, 367299, QSTR(62109, "misc/weton.wav"));
	// setmodel(self, "progs/wetsuit.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53433, "progs/wetsuit.mdl"));
	// self.netname = "Wetsuit";
	QSETI(G->self, fld::netname, 367304, QSTR(62110, "Wetsuit"));
	// self.vr_itemId = IID_WETSUIT;
	QSETF(G->self, fld::vr_itemId, 367306, G->IID_WETSUIT_);
	// setsize(self, '-16 -16 -24', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// StartItem();
	qc::StartItem();
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER); // VR: an object, taken at a holster (items.qc)
	qc::VR_PickupObj_Mark(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

// hip_items.qc:97
void horn_touch ()
{
	QCPP_ENTERF(6522, 3);
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// self.mdl = self.model;
		QSETI(G->self, fld::mdl, 367323, E(G->self)->model);
		// self.nextthink = time + 60;
		QSETF(G->self, fld::nextthink, 367326, G->time + 60.0f);
		// self.think = SUB_regen;
		QSETI(G->self, fld::think, 367328, G->SUB_regen);
	}
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 367330, 0.0f);
	// self.model = string_null;
	QSETI(G->self, fld::model, 367332, G->string_null);
	// item_taken = ITEM_TAKEN_FIRED; // (taken; its targets fired here, charmed: itemTouch doesn't fire them again uncharmed)
	G->item_taken = G->VR_ATT_DAGGER_;
	// sprint(other, "You got the Horn of Conjuring\n");
	qc::sprint(G->other, QSTR(62111, "You got the Horn of Conjuring\n"));
	// sound(other, CHAN_VOICE, self.noise, 1, ATTN_NONE);
	qc::sound(G->other, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->cVR_OffHand);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// activator = other;
	G->activator = G->other;
	// horn_active = 1;
	G->horn_active = 1.0f;
	// horn_charmer = other;
	G->horn_charmer = G->other;
	// SUB_UseTargets();                // fire all targets / killtargets
	qc::SUB_UseTargets();
	// horn_active = 0;
	G->horn_active = 0.0f;
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_hornofconjuring (0 .5 .8) (-16 -16 0) (16 16 32)
Horn of Conjuring.
You must make func_spawn entities connected to this entity
to spawn the charmed creature.
*/
// hip_items.qc:129
void item_hornofconjuring ()
{
	QCPP_ENTERF(6523, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/horn.mdl", "sound/hipitems/horn.wav", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(53437, "progs/horn.mdl"), QSTR(53438, "sound/hipitems/horn.wav"), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.handtouch = horn_touch;
	QSETI(G->self, fld::handtouch, 367364, G->horn_touch);
	// precache_model("progs/horn.mdl");
	QBUILTIN(qb::precache_model, QSTR(53437, "progs/horn.mdl"));
	// precache_sound("hipitems/horn.wav");
	QBUILTIN(qb::precache_sound, QSTR(62112, "hipitems/horn.wav"));
	// setmodel(self, "progs/horn.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53437, "progs/horn.mdl"));
	// self.noise = "hipitems/horn.wav";
	QSETI(G->self, fld::noise, 367373, QSTR(62112, "hipitems/horn.wav"));
	// self.netname = "Horn of Conjuring";
	QSETI(G->self, fld::netname, 367375, QSTR(62113, "Horn of Conjuring"));
	// setsize(self, '-16 -16 0', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// StartItem();
	qc::StartItem();
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER); // VR: an object, taken at a holster (items.qc)
	qc::VR_PickupObj_Mark(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_artifact_empathy_shields (0 .5 .8) (-16 -16 0) (16 16 32)
Empathy Shield.
*/
// hip_items.qc:148
void item_artifact_empathy_shields ()
{
	QCPP_ENTERF(6524, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/empathy.mdl", "sound/hipitems/empathy.wav", "sound/hipitems/empathy2.wav", "sound/items/suit2.wav"), "Hipnotic")) { retu
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(53434, "progs/empathy.mdl"), QSTR(53435, "sound/hipitems/empathy.wav"), QSTR(53436, "sound/hipitems/empathy2.wav"), QSTR(62107, "sound/items/suit2.wav")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.handtouch = HIP_powerup_touch;
	QSETI(G->self, fld::handtouch, 367396, G->HIP_powerup_touch);
	// precache_model("progs/empathy.mdl");
	QBUILTIN(qb::precache_model, QSTR(53434, "progs/empathy.mdl"));
	// precache_sound("hipitems/empathy.wav");
	QBUILTIN(qb::precache_sound, QSTR(62114, "hipitems/empathy.wav"));
	// precache_sound("hipitems/empathy2.wav");
	QBUILTIN(qb::precache_sound, QSTR(53770, "hipitems/empathy2.wav"));
	// precache_sound("items/suit2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54008, "items/suit2.wav"));
	// setmodel(self, "progs/empathy.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53434, "progs/empathy.mdl"));
	// self.noise = "hipitems/empathy.wav";
	QSETI(G->self, fld::noise, 367409, QSTR(62114, "hipitems/empathy.wav"));
	// self.netname = "Empathy Shields";
	QSETI(G->self, fld::netname, 367411, QSTR(62115, "Empathy Shields"));
	// self.vr_itemId = IID_EMPATHY_SHIELDS;
	QSETF(G->self, fld::vr_itemId, 367413, G->IID_EMPATHY_SHIELDS_);
	// setsize(self, '-16 -16 0', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// StartItem();
	qc::StartItem();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED weapon_mjolnir (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// hip_items.qc:175
void weapon_mjolnir ()
{
	QCPP_ENTERF(6525, 1);
	bool t0;
	// if(MG3_Campaign())
	t0 = qc::MG3_Campaign() != 0.0f;
	if (t0)
	{
		// weapon_superaxe(); // Dawn of the Machine's weapon_mjolnir is its Super Axe (vr_mg3_weapons.qc)
		qc::weapon_superaxe();
		// return;
		QCPP_LEAVE(); return;
	}
	// impl_weapon_item("progs/g_hammer.mdl", WID_MJOLNIR);
	qc::impl_weapon_item(QSTR(62116, "progs/g_hammer.mdl"), 3.0f);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED weapon_laser_gun (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// hip_items.qc:187
void weapon_laser_gun ()
{
	QCPP_ENTERF(6526, 3);
	// impl_weapon_item("progs/g_laserg.mdl", WID_LASER_CANNON);
	I(OFS_PARM0) = QSTR(62117, "progs/g_laserg.mdl");
	F(OFS_PARM1) = 12.0f;
	QCPP_CALL(367432, 2, qct::impl_weapon_item);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED weapon_proximity_gun (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// hip_items.qc:194
void weapon_proximity_gun ()
{
	QCPP_ENTERF(6527, 3);
	// impl_weapon_item("progs/g_prox.mdl", WID_PROXIMITY_GUN);
	I(OFS_PARM0) = QSTR(62118, "progs/g_prox.mdl");
	F(OFS_PARM1) = 9.0f;
	QCPP_CALL(367436, 2, qct::impl_weapon_item);
	// }
	QCPP_LEAVE(); return;
}

// hip_items.qc:207
void spikemine_Home ()
{
	QCPP_ENTERF(6528, 7);
	float cur_dist, head_dist, t0;
	int head, selected, t1;
	glm::vec3 dir, vtemp, v0;
	// self.frame = self.frame + 1;
	QSETF(G->self, fld::frame, 367440, E(G->self)->frame + 1.0f);
	// if(self.frame==9) self.frame = 0;
	if (E(G->self)->frame == 9.0f)
	{
		QSETF(G->self, fld::frame, 367445, 0.0f);
	}
	// self.nextthink = time + 0.2;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 367448);
	QCPP_STOREP(t1, QI(G->time + 0.200000003f));
	// self.think = spikemine_Home;
	QSETI(G->self, fld::think, 367450, G->spikemine_Home);
	// if(self.search_time < time)
	if (E(G->self)->search_time < G->time)
	{
		// selected = world;
		selected = G->world;
		// cur_dist = 2000;
		cur_dist = 2000.0f;
		// head = findradius(self.origin, 2000);
		head = QBUILTINI(qb::findradius, E(G->self)->origin, 2000.0f);
		// while(head)
		for (;;)
		{
			QCPP_LOOP(1);
			if (!head) break;
			// if(!(head.flags & FL_NOTARGET) && (head.flags & FL_CLIENT))
			t0 = !(float)((int)E(head)->flags & (int)G->VR_HANDGUARD_MAIN_);
			if (QI(t0))
			{
				t1 = QI((float)((int)E(head)->flags & (int)G->FL_CLIENT_));
			}
			if (t0 && QF(t1))
			{
				// if(visible(head) && (head.health > 0))
				t0 = qc::visible(head);
				t1 = QI(t0 != 0.0f);
				if (t1)
				{
					t1 = QI(E(head)->health > 0.0f);
				}
				if (t0 && QF(t1))
				{
					// head_dist = vlen(head.origin-self.origin);
					head_dist = qbi::vlen(E(head)->origin - E(G->self)->origin);
					// if(head_dist < cur_dist)
					if (head_dist < cur_dist)
					{
						// selected = head;
						selected = head;
						// cur_dist = head_dist;
						cur_dist = head_dist;
					}
					// head = head.chain;
				}
			}
			head = E(head)->chain;
		}
		// }
		// if(selected != world)
		if (selected != G->world)
		{
			// sound(self, CHAN_VOICE, "hipitems/spikmine.wav", 1, ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62119, "hipitems/spikmine.wav"), 1.0f, G->TRUE_);
		}
		// self.enemy = selected;
		QSETI(G->self, fld::enemy, 367498, selected);
		// self.search_time = time + 1.3;
		QSETF(G->self, fld::search_time, 367501, G->time + 1.29999995f);
	}
	// if(self.enemy == world)
	if (E(G->self)->enemy == G->world)
	{
		// sound(self, CHAN_VOICE, "misc/null.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(54326, "misc/null.wav"), 1.0f, G->TRUE_);
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 367512, glm::vec3(0.0f, 0.0f, 0.0f));
		// return;
		QCPP_LEAVE(); return;
	}
	// vtemp = self.enemy.origin + '0 0 10';
	vtemp = E(E(G->self)->enemy)->origin + glm::vec3(0.0f, 0.0f, 10.0f);
	// dir = normalize(vtemp - self.origin);
	dir = qbi::normalize(vtemp - E(G->self)->origin);
	// if(infront(self.enemy))
	t0 = qc::infront(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		// self.velocity = dir * ((skill*50) + 50);
		v0 = dir * ((G->skill * 50.0f) + 50.0f);
		QSETV3(G->self, fld::velocity, 367529, v0);
		// };
		QCPP_LEAVE(); return;
	}
	// self.velocity = dir * ((skill*50) + 150);
	v0 = dir * ((G->skill * 50.0f) + 150.0f);
	QSETV3(G->self, fld::velocity, 367535, v0);
	// };
	QCPP_LEAVE(); return;
}

// hip_items.qc:267
void spikemine_Touch ()
{
	QCPP_ENTERF(6529, 3);
	// if(self.health>0)
	if (E(G->self)->health > 0.0f)
	{
		// if(other.classname == "trap_spike_mine")
		if (QCPP_SEQ(E(G->other)->classname, QSTR(62120, "trap_spike_mine")))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(other.classname == "missile")
		if (QCPP_SEQ(E(G->other)->classname, QSTR(55215, "missile")))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(other.classname == "grenade")
		if (QCPP_SEQ(E(G->other)->classname, QSTR(53559, "grenade")))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(other.classname == "hiplaser")
		if (QCPP_SEQ(E(G->other)->classname, QSTR(55221, "hiplaser")))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(other.classname == "proximity_grenade")
		if (QCPP_SEQ(E(G->other)->classname, QSTR(54665, "proximity_grenade")))
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// T_Damage(self,self,self,self.health+10);
		qc::T_Damage(G->self, G->self, G->self, E(G->self)->health + 10.0f);
	}
	// T_RadiusDamage(self, self, 110, world);
	qc::T_RadiusDamage(G->self, G->self, 110.0f, G->world);
	// sound(self, CHAN_WEAPON, "weapons/r_exp3.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(55486, "weapons/r_exp3.wav"), 1.0f, G->TRUE_);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// sound(self, CHAN_VOICE, "misc/null.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(54326, "misc/null.wav"), 1.0f, G->TRUE_);
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 367594, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.touch = SUB_Null;
	QSETI(G->self, fld::touch, 367596, G->SUB_Null);
	// setmodel(self, "progs/s_explod.spr");
	QBUILTIN(qb::setmodel, G->self, QSTR(57005, "progs/s_explod.spr"));
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 367601, 0.0f);
	// s_explode1();
	qc::s_explode1();
	// };
	QCPP_LEAVE(); return;
}

// hip_items.qc:307
void spike_mine_first_think ()
{
	QCPP_ENTERF(6530, 12);
	// self.think = spikemine_Home;
	QSETI(G->self, fld::think, 367605, G->spikemine_Home);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 367608, G->time + 0.100000001f);
	// self.search_time = 0;
	QSETF(G->self, fld::search_time, 367610, 0.0f);
	// self.takedamage = DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 367612, G->VR_ATT_DAGGER_);
	// self.use = monster_use;
	QSETI(G->self, fld::use, 367614, G->monster_use);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trap_spike_mine (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// hip_items.qc:319
void trap_spike_mine ()
{
	QCPP_ENTERF(6531, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/spikmine.mdl", "sound/hipitems/spikmine.wav", "sound/misc/null.wav", "sound/weapons/r_exp3.wav"), "Hipnotic")) { return;
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62121, "progs/spikmine.mdl"), QSTR(62122, "sound/hipitems/spikmine.wav"), QSTR(62123, "sound/misc/null.wav"), QSTR(62124, "sound/weapons/r_exp3.wav")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model("progs/spikmine.mdl");
	QBUILTIN(qb::precache_model, QSTR(62121, "progs/spikmine.mdl"));
	// precache_sound("weapons/r_exp3.wav");
	QBUILTIN(qb::precache_sound, QSTR(55486, "weapons/r_exp3.wav"));
	// precache_sound("hipitems/spikmine.wav");
	QBUILTIN(qb::precache_sound, QSTR(62119, "hipitems/spikmine.wav"));
	// precache_sound("misc/null.wav");
	QBUILTIN(qb::precache_sound, QSTR(54326, "misc/null.wav"));
	// setmodel(self, "progs/spikmine.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(62121, "progs/spikmine.mdl"));
	// setsize(self, self.mins, self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// self.classname = "trap_spike_mine";
	QSETI(G->self, fld::classname, 367648, QSTR(62120, "trap_spike_mine"));
	// self.solid = SOLID_BBOX;
	QSETF(G->self, fld::solid, 367650, G->VR_ATT_DAGGER_);
	// self.movetype = MOVETYPE_FLYMISSILE;
	QSETF(G->self, fld::movetype, 367652, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// self.avelocity = '-50 100 150';
	QSETV3(G->self, fld::avelocity, 367654, glm::vec3(-50.0f, 100.0f, 150.0f));
	// if(cvar_hget(cvarh_skill) <= 1)
	t0 = qbi::cvar_hget(G->cvarh_skill) <= 1.0f;
	if (QI(t0))
	{
		// self.health = 200;
		QSETF(G->self, fld::health, 367660, 200.0f);
		// else
		// self.health = 400;
	}
	else
	{
		QSETF(G->self, fld::health, 367663, 400.0f);
		// self.frame = 0;
	}
	QSETF(G->self, fld::frame, 367665, 0.0f);
	// self.think = spike_mine_first_think;
	QSETI(G->self, fld::think, 367667, G->spike_mine_first_think);
	// self.touch = spikemine_Touch;
	QSETI(G->self, fld::touch, 367669, G->spikemine_Touch);
	// self.th_die = spikemine_Touch;
	QSETI(G->self, fld::th_die, 367671, G->spikemine_Touch);
	// self.th_stand = spikemine_Home;
	QSETI(G->self, fld::th_stand, 367673, G->spikemine_Home);
	// self.th_walk = spikemine_Home;
	QSETI(G->self, fld::th_walk, 367675, G->spikemine_Home);
	// self.th_run = spikemine_Home;
	QSETI(G->self, fld::th_run, 367677, G->spikemine_Home);
	// self.th_melee = spikemine_Home;
	QSETI(G->self, fld::th_melee, 367679, G->spikemine_Home);
	// self.th_missile = spikemine_Home;
	QSETI(G->self, fld::th_missile, 367681, G->spikemine_Home);
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 367684, G->time + 0.200000003f);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.flags = self.flags | FL_MONSTER;
	QSETF(G->self, fld::flags, 367689, (float)((int)E(G->self)->flags | (int)G->FL_MONSTER_));
	// self.deathtype = "was blasted by a spike mine";
	QSETI(G->self, fld::deathtype, 367691, QSTR(62128, "was blasted by a spike mine"));
	// };
	QCPP_LEAVE(); return;
}

// hip_items.qc:364
void SpawnLightningThink ()
{
	QCPP_ENTERF(6532, 3);
	float t0;
	// if(time > self.delay)
	if (G->time > E(G->self)->delay)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.think = SpawnLightningThink;
	QSETI(G->self, fld::think, 367700, G->SpawnLightningThink);
	// if(checkclient())
	t0 = QBUILTINF(qb::checkclient);
	if (QI(t0))
	{
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_LIGHTNING2);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// WriteEntity(MSG_BROADCAST, self);
		qc::WriteEntity(G->cVR_OffHand, G->self);
		// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
		qc::WriteByte(G->cVR_OffHand, 0.0f);
		// WriteVec3(MSG_BROADCAST, self.origin);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
		// WriteVec3(MSG_BROADCAST, self.oldorigin);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->oldorigin);
	}
	// LightningDamage(self.origin, self.oldorigin, self.lastvictim, self.dmg);
	qc::LightningDamage(E(G->self)->origin, E(G->self)->oldorigin, QI(QF(E(G->self)->lastvictim)), E(G->self)->dmg);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 367729, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// hip_items.qc:385
void trap_lightning_use ()
{
	QCPP_ENTERF(6533, 3);
	float dst, remainder, t1;
	int t0;
	glm::vec3 p1, p2, dir;
	// if(time >= self.pausetime)
	if (G->time >= E(G->self)->pausetime)
	{
		// if(self.spawnflags & LIGHTNING_BOOM)
		if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// sound(self, CHAN_AUTO, "weapons/lstart.wav", 1, ATTN_NORM);
			qc::sound(G->self, G->cVR_OffHand, QSTR(57019, "weapons/lstart.wav"), 1.0f, G->TRUE_);
			// else
			// sound(self, CHAN_AUTO, "weapons/lhit.wav", 1, ATTN_NORM);
		}
		else
		{
			qc::sound(G->self, G->cVR_OffHand, QSTR(57012, "weapons/lhit.wav"), 1.0f, G->TRUE_);
			// if(self.classname == "trap_lightning_triggered")
		}
		if (QCPP_SEQ(E(G->self)->classname, QSTR(62129, "trap_lightning_triggered")))
		{
			// self.pausetime = time + 0.1;
			QSETF(G->self, fld::pausetime, 367756, G->time + 0.100000001f);
		}
		// if(self.target != NULLSTR)
	}
	if (QI(QCPP_SNE(E(G->self)->target, I(616))))
	{
		// p1 = self.origin;
		p1 = E(G->self)->origin;
		// p2 = self.enemy.origin;
		p2 = E(E(G->self)->enemy)->origin;
		// else
		// makevectors(self.angles);
	}
	else
	{
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// self.movedir = v_forward;
		QSETV3(G->self, fld::movedir, 367767, G->v_forward);
		// traceline(self.origin, self.origin + self.movedir*600, TRUE, self);
		QBUILTIN(qb::traceline, E(G->self)->origin, E(G->self)->origin + (E(G->self)->movedir * 600.0f), G->TRUE_, G->self);
		// p1 = self.origin;
		p1 = E(G->self)->origin;
		// p2 = trace_endpos;
		p2 = G->trace_endpos;
		// dir = normalize(p2-p1);
	}
	dir = qbi::normalize(p2 - p1);
	// dst = vlen(p2-p1);
	dst = qbi::vlen(p2 - p1);
	// dst = dst / 30.0;
	dst = dst / 30.0f;
	// remainder = dst - floor(dst);
	remainder = dst - qbi::floor(dst);
	// if(remainder > 0)
	if (remainder > 0.0f)
	{
		// remainder = remainder - 1;
		remainder = remainder - 1.0f;
		// remainder = remainder * 15;
		remainder = remainder * 15.0f;
		// p1 = p1 + (remainder*dir);
		p1 = p1 + (remainder * dir);
		// p2 = p2 - (remainder*dir);
		p2 = p2 - (remainder * dir);
	}
	// if(self.duration > 0.1)
	if (E(G->self)->duration > 0.100000001f)
	{
		// temp = self;
		t0 = G->self;
		// self = spawn();
		G->self = QBUILTINI(qb::spawn);
		// self.origin = p1;
		QSETV3(G->self, fld::origin, 367804, p1);
		// self.oldorigin = p2;
		QSETV3(G->self, fld::oldorigin, 367806, p2);
		// self.lastvictim = temp;
		QSETI(G->self, fld::lastvictim, 367808, t0);
		// self.dmg = temp.dmg;
		QSETF(G->self, fld::dmg, 367811, E(t0)->dmg);
		// self.delay = time + temp.duration;
		QSETF(G->self, fld::delay, 367815, G->time + E(t0)->duration);
		// SpawnLightningThink();
		qc::SpawnLightningThink();
		// self = temp;
		G->self = t0;
		// };
		QCPP_LEAVE(); return;
	}
	// else if(checkclient())
	t1 = QBUILTINF(qb::checkclient);
	if (QI(t1))
	{
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_LIGHTNING2);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// WriteEntity(MSG_BROADCAST, self);
		qc::WriteEntity(G->cVR_OffHand, G->self);
		// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
		qc::WriteByte(G->cVR_OffHand, 0.0f);
		// WriteVec3(MSG_BROADCAST, p1);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, p1);
		// WriteVec3(MSG_BROADCAST, p2);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, p2);
		// LightningDamage(p1, p2, self, self.dmg);
		qc::LightningDamage(p1, p2, G->self, E(G->self)->dmg);
		// };
		QCPP_LEAVE(); return;
	}
	// LightningDamage(p1, p2, self, self.dmg);
	qc::LightningDamage(p1, p2, G->self, E(G->self)->dmg);
	// };
	QCPP_LEAVE(); return;
}

// hip_items.qc:456
void lightning_think ()
{
	QCPP_ENTERF(6534, 3);
	float timedelay, t0;
	// if(self.state)
	if (E(G->self)->state != 0.0f)
	{
		// trap_lightning_use();
		qc::trap_lightning_use();
	}
	// if(self.cnt == 0)
	if (E(G->self)->cnt == 0.0f)
	{
		// if(self.spawnflags & LIGHTNING_RANDOM)
		if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// timedelay = self.wait*random();
			t0 = E(G->self)->wait;
			timedelay = t0 * qbi::random();
			// else
			// timedelay = self.wait;
		}
		else
		{
			timedelay = E(G->self)->wait;
			// self.cnt = 1;
		}
		QSETF(G->self, fld::cnt, 367869, 1.0f);
		// self.t_length = time + self.duration - 0.1;
		QSETF(G->self, fld::t_length, 367874, (G->time + E(G->self)->duration) - 0.100000001f);
		// self.pausetime = time + self.duration - 0.1;
		QSETF(G->self, fld::pausetime, 367879, (G->time + E(G->self)->duration) - 0.100000001f);
		// if(self.pausetime  < time + 0.3)
		if (E(G->self)->pausetime < (G->time + 0.300000012f))
		{
			// self.pausetime = time + 0.3;
			QSETF(G->self, fld::pausetime, 367886, G->time + 0.300000012f);
		}
		// if(timedelay < self.duration)
		if (timedelay < E(G->self)->duration)
		{
			// timedelay = self.duration;
			timedelay = E(G->self)->duration;
		}
		// self.t_width = time + timedelay;
		QSETF(G->self, fld::t_width, 367893, G->time + timedelay);
	}
	// if(time >= self.t_length)
	if (G->time >= E(G->self)->t_length)
	{
		// self.cnt = 0;
		QSETF(G->self, fld::cnt, 367898, 0.0f);
		// self.nextthink = self.t_width;
		QSETF(G->self, fld::nextthink, 367901, E(G->self)->t_width);
		// };
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 367905, G->time + 0.200000003f);
	// };
	QCPP_LEAVE(); return;
}

// hip_items.qc:494
void lightning_firstthink ()
{
	QCPP_ENTERF(6535, 3);
	int targ, t0;
	// if(self.target != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->target, I(616))))
	{
		// targ = find(world,targetname,self.target);
		targ = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		// self.dest = targ.origin;
		QSETV3(G->self, fld::dest, 367917, E(targ)->origin);
		// self.enemy = targ;
		QSETI(G->self, fld::enemy, 367919, targ);
	}
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 367921, G->SUB_Null);
	// self.nextthink = 0;
	QSETF(G->self, fld::nextthink, 367923, 0.0f);
	// if(self.classname != "trap_lightning_triggered")
	if (QI(QCPP_SNE(E(G->self)->classname, QSTR(62129, "trap_lightning_triggered"))))
	{
		// self.nextthink = self.huntingcharmer + self.wait + self.ltime;
		t0 = QI(E(G->self)->huntingcharmer + E(G->self)->wait);
		t0 = QI(QF(t0) + E(G->self)->ltime);
		QSETF(G->self, fld::nextthink, 367933, QF(t0));
		// self.think = lightning_think;
		QSETI(G->self, fld::think, 367935, G->lightning_think);
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trap_lightning_triggered (0 .5 .8) (-8 -8 -8) (8 8 8) random boom
When triggered, fires lightning in the direction set in QuakeEd.
"wait" how long to wait between blasts (1.0 default)
       if in random mode wait is multiplied by random
"dmg" how much damage lightning should inflict (30 default)
"duration" how long each lightning attack should last (0.1 default)
*/
// hip_items.qc:520
void trap_lightning_triggered ()
{
	QCPP_ENTERF(6536, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/weapons/lhit.wav", "sound/weapons/lstart.wav", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62130, "sound/weapons/lhit.wav"), QSTR(62131, "sound/weapons/lstart.wav"), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(self.wait == 0)
	if (E(G->self)->wait == 0.0f)
	{
		// self.wait = 1.0;
		QSETF(G->self, fld::wait, 367952, 1.0f);
	}
	// if(self.dmg == 0)
	if (E(G->self)->dmg == 0.0f)
	{
		// self.dmg = 30;
		QSETF(G->self, fld::dmg, 367957, 30.0f);
	}
	// if(self.duration == 0)
	if (E(G->self)->duration == 0.0f)
	{
		// self.duration = 0.1;
		QSETF(G->self, fld::duration, 367962, 0.100000001f);
	}
	// self.cnt = 0;
	QSETF(G->self, fld::cnt, 367964, 0.0f);
	// self.use = trap_lightning_use;
	QSETI(G->self, fld::use, 367966, G->trap_lightning_use);
	// precache_sound("weapons/lhit.wav");
	QBUILTIN(qb::precache_sound, QSTR(57012, "weapons/lhit.wav"));
	// precache_sound("weapons/lstart.wav");
	QBUILTIN(qb::precache_sound, QSTR(57019, "weapons/lstart.wav"));
	// self.huntingcharmer = self.nextthink;
	QSETF(G->self, fld::huntingcharmer, 367973, E(G->self)->nextthink);
	// self.think = lightning_firstthink;
	QSETI(G->self, fld::think, 367975, G->lightning_firstthink);
	// self.nextthink = time + 0.25;
	QSETF(G->self, fld::nextthink, 367978, G->time + 0.25f);
	// self.deathtype = "is electrocuted";
	QSETI(G->self, fld::deathtype, 367980, QSTR(62132, "is electrocuted"));
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trap_lightning (0 .5 .8) (-8 -8 -8) (8 8 8) random boom
Continuously fire lightning.
"wait" how long to wait between blasts (1.0 default)
       if in random mode wait is multiplied by random
"nextthink" delay before firing first lightning, so multiple traps can be stagered.
"dmg" how much damage lightning should inflict (30 default)
"duration" how long each lightning attack should last (0.1 default)
*/
// hip_items.qc:549
void trap_lightning ()
{
	QCPP_ENTERF(6537, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/weapons/lhit.wav", "sound/weapons/lstart.wav", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62130, "sound/weapons/lhit.wav"), QSTR(62131, "sound/weapons/lstart.wav"), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// trap_lightning_triggered();
	qc::trap_lightning_triggered();
	// self.state = 1;
	QSETF(G->self, fld::state, 367995, 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// hip_items.qc:557
void trap_lightning_switched_use ()
{
	QCPP_ENTERF(6538, 7);
	// self.state = 1 - self.state;
	QSETF(G->self, fld::state, 368000, 1.0f - E(G->self)->state);
	// if(self.state == 1)
	if (E(G->self)->state == 1.0f)
	{
		// self.nextthink = self.huntingcharmer;
		QSETF(G->self, fld::nextthink, 368006, E(G->self)->huntingcharmer);
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trap_lightning_switched (0 .5 .8) (-8 -8 -8) (8 8 8) random boom
Continuously fires lightning.
"wait" how long to wait between blasts (1.0 default)
       if in random mode wait is multiplied by random
"nextthink" delay before firing first lightning, so multiple traps can be stagered.
"dmg" how much damage lightning should inflict (30 default)
"duration" how long each lightning attack should last (0.1 default)
"state" 0 (default) initially off, 1 initially on.
*/
// hip_items.qc:572
void trap_lightning_switched ()
{
	QCPP_ENTERF(6539, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/weapons/lhit.wav", "sound/weapons/lstart.wav", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62130, "sound/weapons/lhit.wav"), QSTR(62131, "sound/weapons/lstart.wav"), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// trap_lightning_triggered();
	qc::trap_lightning_triggered();
	// self.use = trap_lightning_switched_use;
	QSETI(G->self, fld::use, 368021, G->trap_lightning_switched_use);
	// };
	QCPP_LEAVE(); return;
}

// hip_items.qc:583
void trap_tesla_scan ()
{
	QCPP_ENTERF(6540, 5);
	float t1 = F(86279); // (read before written on a path: the VM's slot)
	float t0;
	int prev, head;
	// entity prev = world;
	prev = G->world;
	// tesla_numtargets = 0;
	G->tesla_numtargets = 0.0f;
	// entity head = findradius(self.origin, self.distance);
	head = QBUILTINI(qb::findradius, E(G->self)->origin, E(G->self)->distance);
	// while(head)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!head) break;
		// if(!(head.flags & FL_NOTARGET) && (head.flags & self.cnt))
		t0 = !(float)((int)E(head)->flags & (int)G->VR_HANDGUARD_MAIN_);
		if (QI(t0))
		{
			t1 = (float)((int)E(head)->flags & (int)E(G->self)->cnt);
		}
		if (t0 && t1)
		{
			// if(visible(head) && (head.health > 0) &&
			t0 = qc::visible(head);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = E(head)->health > 0.0f;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				// (head.struck_by_mjolnir == 0))
				t1 = E(head)->struck_by_mjolnir == 0.0f;
			}
			if (t0 && t1)
			{
				// if(tesla_numtargets == 0)
				if (G->tesla_numtargets == 0.0f)
				{
					// tesla_target = head;
					G->tesla_target = head;
					// else
					// ASSERT(prev != world);
				}
				else
				{
					if (!(prev != G->world))
					{
						QBUILTIN(qb::bprint, QSTR(62133, "Assertion failure!\n'trap_tesla_scan' at 604\nExpression is fa..."));
					}
					// prev.next_ent = head;
					QSETI(prev, fld::next_ent, 368061, head);
					// tesla_numtargets = tesla_numtargets + 1;
				}
				G->tesla_numtargets = G->tesla_numtargets + 1.0f;
				// prev = head;
				prev = head;
				// if(tesla_numtargets == self.count) return;
				if (G->tesla_numtargets == E(G->self)->count)
				{
					QCPP_LEAVE(); return;
				}
				// head = head.chain;
			}
		}
		head = E(head)->chain;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// hip_items.qc:619
void TeslaLightningThink ()
{
	QCPP_ENTERF(6541, 6);
	int t0, t1;
	// self.owner.attack_state = 2;
	t1 = QCPP_ADDRESS(E(G->self)->owner, fld::attack_state, 368073);
	QCPP_STOREP(t1, I(618));
	// if(time > self.delay)
	if (G->time > E(G->self)->delay)
	{
		// self.enemy.struck_by_mjolnir = 0;
		QSETF(E(G->self)->enemy, fld::struck_by_mjolnir, 368079, 0.0f);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// traceline(self.origin, self.enemy.origin, TRUE, self);
	QBUILTIN(qb::traceline, E(G->self)->origin, E(E(G->self)->enemy)->origin, G->TRUE_, G->self);
	// if(trace_fraction != 1.0 || self.enemy.health<=0 || vlen(self.origin-self.enemy.origin) > (self.distance+10))
	t0 = QI(G->trace_fraction != 1.0f);
	if (!t0)
	{
		t1 = QI(E(E(G->self)->enemy)->health <= 0.0f);
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		t1 = QI(qbi::vlen(E(G->self)->origin - E(E(G->self)->enemy)->origin) > (E(G->self)->distance + 10.0f));
	}
	if (QF(t0) || QF(t1))
	{
		// self.enemy.struck_by_mjolnir = 0;
		QSETF(E(G->self)->enemy, fld::struck_by_mjolnir, 368108, 0.0f);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LIGHTNING2);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// WriteEntity(MSG_BROADCAST, self);
	qc::WriteEntity(G->cVR_OffHand, G->self);
	// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// WriteVec3(MSG_BROADCAST, trace_endpos);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, G->trace_endpos);
	// LightningDamage(self.origin, trace_endpos, self.lastvictim, self.dmg);
	qc::LightningDamage(E(G->self)->origin, G->trace_endpos, QI(QF(E(G->self)->lastvictim)), E(G->self)->dmg);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 368137, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// hip_items.qc:646
void SpawnTeslaLightning (int targ)
{
	QCPP_ENTERF(6542, 1);
	int lgt;
	// lgt = spawn();
	lgt = QBUILTINI(qb::spawn);
	// if(self.duration>0)
	if (E(G->self)->duration > 0.0f)
	{
		// lgt.delay = time + self.duration;
		QSETF(lgt, fld::delay, 368147, G->time + E(G->self)->duration);
		// else
		// lgt.delay = time + 9999;
	}
	else
	{
		QSETF(lgt, fld::delay, 368151, G->time + 9999.0f);
		// lgt.enemy = targ;
	}
	QSETI(lgt, fld::enemy, 368153, targ);
	// targ.struck_by_mjolnir = 1;
	QSETF(targ, fld::struck_by_mjolnir, 368155, 1.0f);
	// lgt.distance = self.distance;
	QSETF(lgt, fld::distance, 368158, E(G->self)->distance);
	// lgt.owner = self;
	QSETI(lgt, fld::owner, 368160, G->self);
	// lgt.lastvictim = self.lastvictim;
	QSETI(lgt, fld::lastvictim, 368163, E(G->self)->lastvictim);
	// lgt.dmg = self.dmg;
	QSETF(lgt, fld::dmg, 368166, E(G->self)->dmg);
	// lgt.origin = self.origin;
	QSETV3(lgt, fld::origin, 368169, E(G->self)->origin);
	// lgt.think = TeslaLightningThink;
	QSETI(lgt, fld::think, 368171, G->TeslaLightningThink);
	// lgt.nextthink = time;
	QSETF(lgt, fld::nextthink, 368173, G->time);
	// lgt.deathtype = self.deathtype;
	QSETI(lgt, fld::deathtype, 368176, E(G->self)->deathtype);
	// };
	QCPP_LEAVE(); return;
}

// hip_items.qc:671
void trap_tesla_think ()
{
	QCPP_ENTERF(6543, 3);
	// if(self.state == 0)
	if (E(G->self)->state == 0.0f)
	{
		// self.nextthink = time + 0.25;
		QSETF(G->self, fld::nextthink, 368183, G->time + 0.25f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.attack_state == 0)
	if (E(G->self)->attack_state == 0.0f)
	{
		// self.think = trap_tesla_think;
		QSETI(G->self, fld::think, 368189, G->trap_tesla_think);
		// trap_tesla_scan();
		qc::trap_tesla_scan();
		// if(tesla_numtargets > 0)
		if (G->tesla_numtargets > 0.0f)
		{
			// if(self.wait > 0)
			if (E(G->self)->wait > 0.0f)
			{
				// sound(self, CHAN_AUTO, "misc/tesla.wav", 1, ATTN_NORM);
				qc::sound(G->self, G->cVR_OffHand, QSTR(62134, "misc/tesla.wav"), 1.0f, G->TRUE_);
			}
			// self.attack_state = 1;
			QSETF(G->self, fld::attack_state, 368203, 1.0f);
			// self.nextthink = time + self.wait;
			QSETF(G->self, fld::nextthink, 368207, G->time + E(G->self)->wait);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.nextthink = time + 0.25;
		QSETF(G->self, fld::nextthink, 368211, G->time + 0.25f);
		// if(self.delay > 0)
		if (!(E(G->self)->delay > 0.0f)) goto s368267;
		// if(time > self.search_time)
		if (!(G->time > E(G->self)->search_time)) goto s368267;
		// self.attack_state = 3;
		QSETF(G->self, fld::attack_state, 368219, 3.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.attack_state == 1)
	if (E(G->self)->attack_state == 1.0f)
	{
		// trap_tesla_scan();
		qc::trap_tesla_scan();
		// while(tesla_numtargets > 0)
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(G->tesla_numtargets > 0.0f)) break;
			// sound(self, CHAN_AUTO, "hipweap/mjolhit.wav", 1, ATTN_NORM);
			qc::sound(G->self, G->cVR_OffHand, QSTR(56968, "hipweap/mjolhit.wav"), 1.0f, G->TRUE_);
			// SpawnTeslaLightning (tesla_target);
			qc::SpawnTeslaLightning(G->tesla_target);
			// tesla_target = tesla_target.next_ent;
			G->tesla_target = E(G->tesla_target)->next_ent;
			// tesla_numtargets = tesla_numtargets - 1;
			G->tesla_numtargets = G->tesla_numtargets - 1.0f;
		}
		// }
		// self.attack_state = 2;
		QSETF(G->self, fld::attack_state, 368239, 2.0f);
		// self.nextthink = time + 1;
		QSETF(G->self, fld::nextthink, 368242, G->time + 1.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.attack_state == 2)
	if (E(G->self)->attack_state == 2.0f)
	{
		// self.attack_state = 3;
		QSETF(G->self, fld::attack_state, 368248, 3.0f);
		// self.nextthink = time + 0.2;
		QSETF(G->self, fld::nextthink, 368251, G->time + 0.200000003f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.attack_state == 3)
	if (E(G->self)->attack_state == 3.0f)
	{
		// self.attack_state = 0;
		QSETF(G->self, fld::attack_state, 368257, 0.0f);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 368260, G->time + 0.100000001f);
		// if(self.classname == "trap_gods_wrath")
		if (QCPP_SEQ(E(G->self)->classname, QSTR(62135, "trap_gods_wrath")))
		{
			// self.nextthink = -1;
			QSETF(G->self, fld::nextthink, 368265, -1.0f);
		}
		// };
	}
s368267:
	QCPP_LEAVE(); return;
}

/*QUAKED trap_tesla_coil (0 .5 .8) (-8 -8 -8) (8 8 8) targetenemies
targets enemies in vicinity and fires at them
"wait" how long build up should be (2 second default)
"dmg" how much damage lightning should inflict (2 + 5*skill default)
"duration" how long each lightning attack should last (continuous default)
"distance" how far the tesla coil should reach (600 default)
"state" on/off for the coil (0 default is off)
"count" number of people to target (2 default)
*/
// hip_items.qc:737
void trap_tesla_coil ()
{
	QCPP_ENTERF(6544, 2);
	float t0;
	// precache_sound("misc/tesla.wav");
	QBUILTIN(qb::precache_sound, QSTR(62134, "misc/tesla.wav"));
	// precache_sound("hipweap/mjolhit.wav");   // lightning sound
	QBUILTIN(qb::precache_sound, QSTR(56968, "hipweap/mjolhit.wav"));
	// if(self.wait == 0)
	if (E(G->self)->wait == 0.0f)
	{
		// self.wait = 2;
		QSETF(G->self, fld::wait, 368275, 2.0f);
	}
	// if(self.dmg == 0)
	if (E(G->self)->dmg == 0.0f)
	{
		// self.dmg = 2 + (5*cvar_hget(cvarh_skill));
		t0 = 5.0f * qbi::cvar_hget(G->cvarh_skill);
		QSETF(G->self, fld::dmg, 368284, 2.0f + t0);
	}
	// if(self.duration == 0)
	if (E(G->self)->duration == 0.0f)
	{
		// self.duration = -1;
		QSETF(G->self, fld::duration, 368289, -1.0f);
	}
	// if(self.distance == 0)
	if (E(G->self)->distance == 0.0f)
	{
		// self.distance = 600;
		QSETF(G->self, fld::distance, 368294, 600.0f);
	}
	// if(self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.cnt = FL_CLIENT | FL_MONSTER;
		QSETF(G->self, fld::cnt, 368300, 40.0f);
		// else
		// self.cnt = FL_CLIENT;
	}
	else
	{
		QSETF(G->self, fld::cnt, 368303, G->FL_CLIENT_);
		// self.use = trap_lightning_switched_use;
	}
	QSETI(G->self, fld::use, 368305, G->trap_lightning_switched_use);
	// if(self.delay == 0)
	if (E(G->self)->delay == 0.0f)
	{
		// self.delay = -1;
		QSETF(G->self, fld::delay, 368310, -1.0f);
	}
	// self.nextthink = time + random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::nextthink, 368314, G->time + F(OFS_RETURN));
	// self.think = trap_tesla_think;
	QSETI(G->self, fld::think, 368316, G->trap_tesla_think);
	// self.lastvictim = world;
	QSETI(G->self, fld::lastvictim, 368318, G->world);
	// tesla_numtargets = 0;
	G->tesla_numtargets = 0.0f;
	// self.attack_state = 0;
	QSETF(G->self, fld::attack_state, 368321, 0.0f);
	// self.deathtype = "is electrocuted";
	QSETI(G->self, fld::deathtype, 368323, QSTR(62132, "is electrocuted"));
	// };
	QCPP_LEAVE(); return;
}

// hip_items.qc:765
void trap_gods_wrath_use ()
{
	QCPP_ENTERF(6545, 3);
	// if(self.attack_state==0)
	if (E(G->self)->attack_state == 0.0f)
	{
		// self.search_time = time + self.delay;
		QSETF(G->self, fld::search_time, 368331, G->time + E(G->self)->delay);
		// self.lastvictim = activator;
		QSETI(G->self, fld::lastvictim, 368333, G->activator);
		// trap_tesla_think();
		qc::trap_tesla_think();
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trap_gods_wrath (0 .5 .8) (-8 -8 -8) (8 8 8) targetenemies
targets enemies in vicinity and fires at them
"dmg" how much damage lightning should inflict (5 default)
"duration" how long each lightning attack should last (continuous default)
"distance" how far god's wrath should reach (600 default)
"delay" how long to wait until god calms down
   this is only needed if no one is targetted (5 seconds default)
"count" number of people to target (2 default)
*/
// hip_items.qc:784
void trap_gods_wrath ()
{
	QCPP_ENTERF(6546, 3);
	// if(self.delay == 0)
	if (E(G->self)->delay == 0.0f)
	{
		// self.delay = 5;
		QSETF(G->self, fld::delay, 368340, 5.0f);
	}
	// trap_tesla_coil();
	qc::trap_tesla_coil();
	// self.wait = 0;
	QSETF(G->self, fld::wait, 368343, 0.0f);
	// self.state = 1;
	QSETF(G->self, fld::state, 368345, 1.0f);
	// self.nextthink = -1;
	QSETF(G->self, fld::nextthink, 368347, -1.0f);
	// self.deathtype = "suffers the wrath of God";
	QSETI(G->self, fld::deathtype, 368349, QSTR(62136, "suffers the wrath of God"));
	// self.use = trap_gods_wrath_use;
	QSETI(G->self, fld::use, 368351, G->trap_gods_wrath_use);
	// };
	QCPP_LEAVE(); return;
}

// hip_items.qc:798
void trap_gravity_touch ()
{
	QCPP_ENTERF(6547, 3);
	// if(self.attack_finished > time)
	if (E(G->self)->attack_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.takedamage)
	if (E(G->other)->takedamage != 0.0f)
	{
		// T_Damage(other, self, self, self.dmg);
		qc::T_Damage(G->other, G->self, G->self, E(G->self)->dmg);
		// self.attack_finished = time + 0.2;
		QSETF(G->self, fld::attack_finished, 368367, G->time + 0.200000003f);
	}
	// };
	QCPP_LEAVE(); return;
}

// hip_items.qc:810
void trap_gravity_think ()
{
	QCPP_ENTERF(6548, 3);
	float t1 = F(86279); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 vel, dir, delta;
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 368370, G->time);
	// trap_tesla_scan();
	qc::trap_tesla_scan();
	// while(tesla_numtargets > 0)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(G->tesla_numtargets > 0.0f)) break;
		// delta = self.origin - tesla_target.origin;
		delta = E(G->self)->origin - E(G->tesla_target)->origin;
		// dir = normalize(delta);
		dir = qbi::normalize(delta);
		// vel = dir * self.speed;
		vel = dir * E(G->self)->speed;
		// if((tesla_target.wetsuit_finished > time) &&
		t0 = QI(E(G->tesla_target)->wetsuit_finished > G->time);
		if (t0)
		{
			// (self.spawnflags & UNDERWATER))
			t1 = (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
		}
		if (QF(t0) && t1)
		{
			// vel = vel * 0.6;
			vel = vel * 0.600000024f;
		}
		// tesla_target.velocity = tesla_target.velocity + vel;
		QSETV3(G->tesla_target, fld::velocity, 368393, E(G->tesla_target)->velocity + vel);
		// tesla_target = tesla_target.next_ent;
		G->tesla_target = E(G->tesla_target)->next_ent;
		// tesla_numtargets = tesla_numtargets - 1;
		G->tesla_numtargets = G->tesla_numtargets - 1.0f;
	}
	// }
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 368399, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trap_gravity_well (.8 .5 0) (-8 -8 -8) (8 8 8) targetenemies UNDERWATER
targets enemies in vicinity and draws them near, gibbing them on contact.

UNDERWATER cuts the pull in half for players wearing the wetsuit

"distance" how far the gravity well should reach (600 default)
"count" number of people to target (2 default)
"speed" is how strong the pull is. (210 default)
"dmg" is how much damage to do each touch. (10000 default)
*/
// hip_items.qc:846
void trap_gravity_well ()
{
	QCPP_ENTERF(6549, 8);
	// self.solid = SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 368402, G->TRUE_);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 368404, 0.0f);
	// setsize(self, '-16 -16 -16','16 16 16');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -16.0f), glm::vec3(16.0f, 16.0f, 16.0f));
	// if(self.dmg == 0)
	if (E(G->self)->dmg == 0.0f)
	{
		// self.dmg = 10000;
		QSETF(G->self, fld::dmg, 368413, 10000.0f);
	}
	// if(self.speed == 0)
	if (E(G->self)->speed == 0.0f)
	{
		// self.speed = 210;
		QSETF(G->self, fld::speed, 368418, 210.0f);
	}
	// if(self.distance == 0)
	if (E(G->self)->distance == 0.0f)
	{
		// self.distance = 600;
		QSETF(G->self, fld::distance, 368423, 600.0f);
	}
	// if(self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.cnt = FL_CLIENT | FL_MONSTER;
		QSETF(G->self, fld::cnt, 368429, 40.0f);
		// else
		// self.cnt = FL_CLIENT;
	}
	else
	{
		QSETF(G->self, fld::cnt, 368432, G->FL_CLIENT_);
		// self.attack_finished = 0;
	}
	QSETF(G->self, fld::attack_finished, 368434, 0.0f);
	// self.think = trap_gravity_think;
	QSETI(G->self, fld::think, 368436, G->trap_gravity_think);
	// self.touch = trap_gravity_touch;
	QSETI(G->self, fld::touch, 368438, G->trap_gravity_touch);
	// self.lastvictim = world;
	QSETI(G->self, fld::lastvictim, 368440, G->world);
	// tesla_numtargets = 0;
	G->tesla_numtargets = 0.0f;
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 368444, G->time + 0.100000001f);
	// self.ltime = time;
	QSETF(G->self, fld::ltime, 368446, G->time);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void HIP_powerup_touch ()
{
	float *const qg = qcvm->globals;
	qc::HIP_powerup_touch ();
	QCPP_DONEG();
}
void item_artifact_wetsuit ()
{
	float *const qg = qcvm->globals;
	qc::item_artifact_wetsuit ();
	QCPP_DONEG();
}
void horn_touch ()
{
	float *const qg = qcvm->globals;
	qc::horn_touch ();
	QCPP_DONEG();
}
void item_hornofconjuring ()
{
	float *const qg = qcvm->globals;
	qc::item_hornofconjuring ();
	QCPP_DONEG();
}
void item_artifact_empathy_shields ()
{
	float *const qg = qcvm->globals;
	qc::item_artifact_empathy_shields ();
	QCPP_DONEG();
}
void weapon_mjolnir ()
{
	float *const qg = qcvm->globals;
	qc::weapon_mjolnir ();
	QCPP_DONEG();
}
void weapon_laser_gun ()
{
	float *const qg = qcvm->globals;
	qc::weapon_laser_gun ();
	QCPP_DONEG();
}
void weapon_proximity_gun ()
{
	float *const qg = qcvm->globals;
	qc::weapon_proximity_gun ();
	QCPP_DONEG();
}
void spikemine_Home ()
{
	float *const qg = qcvm->globals;
	qc::spikemine_Home ();
	QCPP_DONEG();
}
void spikemine_Touch ()
{
	float *const qg = qcvm->globals;
	qc::spikemine_Touch ();
	QCPP_DONEG();
}
void spike_mine_first_think ()
{
	float *const qg = qcvm->globals;
	qc::spike_mine_first_think ();
	QCPP_DONEG();
}
void trap_spike_mine ()
{
	float *const qg = qcvm->globals;
	qc::trap_spike_mine ();
	QCPP_DONEG();
}
void SpawnLightningThink ()
{
	float *const qg = qcvm->globals;
	qc::SpawnLightningThink ();
	QCPP_DONEG();
}
void trap_lightning_use ()
{
	float *const qg = qcvm->globals;
	qc::trap_lightning_use ();
	QCPP_DONEG();
}
void lightning_think ()
{
	float *const qg = qcvm->globals;
	qc::lightning_think ();
	QCPP_DONEG();
}
void lightning_firstthink ()
{
	float *const qg = qcvm->globals;
	qc::lightning_firstthink ();
	QCPP_DONEG();
}
void trap_lightning_triggered ()
{
	float *const qg = qcvm->globals;
	qc::trap_lightning_triggered ();
	QCPP_DONEG();
}
void trap_lightning ()
{
	float *const qg = qcvm->globals;
	qc::trap_lightning ();
	QCPP_DONEG();
}
void trap_lightning_switched_use ()
{
	float *const qg = qcvm->globals;
	qc::trap_lightning_switched_use ();
	QCPP_DONEG();
}
void trap_lightning_switched ()
{
	float *const qg = qcvm->globals;
	qc::trap_lightning_switched ();
	QCPP_DONEG();
}
void trap_tesla_scan ()
{
	float *const qg = qcvm->globals;
	qc::trap_tesla_scan ();
	QCPP_DONEG();
}
void TeslaLightningThink ()
{
	float *const qg = qcvm->globals;
	qc::TeslaLightningThink ();
	QCPP_DONEG();
}
void SpawnTeslaLightning ()
{
	float *const qg = qcvm->globals;
	qc::SpawnTeslaLightning (I(OFS_PARM0));
	QCPP_DONEG();
}
void trap_tesla_think ()
{
	float *const qg = qcvm->globals;
	qc::trap_tesla_think ();
	QCPP_DONEG();
}
void trap_tesla_coil ()
{
	float *const qg = qcvm->globals;
	qc::trap_tesla_coil ();
	QCPP_DONEG();
}
void trap_gods_wrath_use ()
{
	float *const qg = qcvm->globals;
	qc::trap_gods_wrath_use ();
	QCPP_DONEG();
}
void trap_gods_wrath ()
{
	float *const qg = qcvm->globals;
	qc::trap_gods_wrath ();
	QCPP_DONEG();
}
void trap_gravity_touch ()
{
	float *const qg = qcvm->globals;
	qc::trap_gravity_touch ();
	QCPP_DONEG();
}
void trap_gravity_think ()
{
	float *const qg = qcvm->globals;
	qc::trap_gravity_think ();
	QCPP_DONEG();
}
void trap_gravity_well ()
{
	float *const qg = qcvm->globals;
	qc::trap_gravity_well ();
	QCPP_DONEG();
}
} // namespace qct
