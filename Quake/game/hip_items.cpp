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
#include "gview/hip_items.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
constexpr int targetname = 91;
constexpr int attack_state = 473;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int HIP_powerup_touch = 6520;
constexpr int item_artifact_wetsuit = 6521;
constexpr int horn_touch = 6522;
constexpr int item_hornofconjuring = 6523;
constexpr int item_artifact_empathy_shields = 6524;
constexpr int weapon_mjolnir = 6525;
constexpr int weapon_laser_gun = 6526;
constexpr int weapon_proximity_gun = 6527;
constexpr int spikemine_Home = 6528;
constexpr int spikemine_Touch = 6529;
constexpr int spike_mine_first_think = 6530;
constexpr int trap_spike_mine = 6531;
constexpr int SpawnLightningThink = 6532;
constexpr int trap_lightning_use = 6533;
constexpr int lightning_think = 6534;
constexpr int lightning_firstthink = 6535;
constexpr int trap_lightning_triggered = 6536;
constexpr int trap_lightning = 6537;
constexpr int trap_lightning_switched_use = 6538;
constexpr int trap_lightning_switched = 6539;
constexpr int trap_tesla_scan = 6540;
constexpr int TeslaLightningThink = 6541;
constexpr int SpawnTeslaLightning = 6542;
constexpr int trap_tesla_think = 6543;
constexpr int trap_tesla_coil = 6544;
constexpr int trap_gods_wrath_use = 6545;
constexpr int trap_gods_wrath = 6546;
constexpr int trap_gravity_touch = 6547;
constexpr int trap_gravity_think = 6548;
constexpr int trap_gravity_well = 6549;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// hip_items.qc:21
void HIP_powerup_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_powerup_touch, 3);
	const Ent self = game::self ();
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		return;
	}
	// if(other.health <= 0)
	if (E(G->other)->health <= 0.0f)
	{
		// return;
		return;
	}
	// item_taken = TRUE; // (itemTouch fires its targets: Hipnotic's own call here fired them a second time)
	G->item_taken = G->TRUE_;
	// sprint(other, "You got the ");
	qc::sprint(G->other.ofs (), QSTR(53930, "You got the "));
	// sprint(other, self.netname);
	qc::sprint(G->other.ofs (), QI(self->netname.bits ()));
	// sprint(other,"\n");
	qc::sprint(G->other.ofs (), QSTR(53510, "\n"));
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// self.mdl = self.model;
		self.set (&qfields::mdl, self->model);
		// self.nextthink = time + 60;
		self.set (&qfields::nextthink, G->time + 60.0f);
		// self.think = SUB_regen;
		self.set (&qfields::think, G->SUB_regen);
	}
	// sound(other, CHAN_VOICE, self.noise, 1, ATTN_NORM);
	qc::sound(G->other.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// VR_ItemUtil_EntAddItem(other, self.vr_itemId);
	qc::VR_ItemUtil_EntAddItem(G->other.ofs (), self->vr_itemId);
	// self.model = string_null;
	self.set (&qfields::model, G->string_null);
	// if(self.classname == "item_artifact_wetsuit")
	if (QCPP_SEQ(self->classname, QSTR(57162, "item_artifact_wetsuit")))
	{
		// other.wetsuit_time = 1;
		Ent (G->other).set (&qfields::wetsuit_time, 1.0f);
		// other.wetsuit_finished = time + 30;
		Ent (G->other).set (&qfields::wetsuit_finished, G->time + 30.0f);
	}
	// if(self.classname == "item_artifact_empathy_shields")
	if (QCPP_SEQ(self->classname, QSTR(57161, "item_artifact_empathy_shields")))
	{
		// other.empathy_time = 1;
		Ent (G->other).set (&qfields::empathy_time, 1.0f);
		// other.empathy_finished = time + 30;
		Ent (G->other).set (&qfields::empathy_finished, G->time + 30.0f);
	}
	// };
}

/*QUAKED item_artifact_wetsuit (0 .5 .8) (-16 -16 -24) (16 16 32)
Player takes no damage from electrical attacks and swims faster for 30 seconds
*/
// hip_items.qc:69
void item_artifact_wetsuit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_artifact_wetsuit, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/wetsuit.mdl", "sound/items/suit2.wav", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(53433, "progs/wetsuit.mdl"), QSTR(62107, "sound/items/suit2.wav"), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		return;
	}
	// self.handtouch = HIP_powerup_touch;
	self.set (&qfields::handtouch, G->HIP_powerup_touch);
	// precache_model("progs/wetsuit.mdl");
	QBUILTIN(qb::precache_model, QSTR(53433, "progs/wetsuit.mdl"));
	// precache_sound("misc/wetsuit.wav");
	QBUILTIN(qb::precache_sound, QSTR(56571, "misc/wetsuit.wav"));
	// precache_sound("misc/weton.wav");
	QBUILTIN(qb::precache_sound, QSTR(62109, "misc/weton.wav"));
	// precache_sound("items/suit2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54008, "items/suit2.wav"));
	// self.noise = "misc/weton.wav";
	self.set (&qfields::noise, game::Str (QSTR(62109, "misc/weton.wav")));
	// setmodel(self, "progs/wetsuit.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53433, "progs/wetsuit.mdl"));
	// self.netname = "Wetsuit";
	self.set (&qfields::netname, game::Str (QSTR(62110, "Wetsuit")));
	// self.vr_itemId = IID_WETSUIT;
	self.set (&qfields::vr_itemId, G->IID_WETSUIT_);
	// setsize(self, '-16 -16 -24', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// StartItem();
	qc::StartItem();
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER); // VR: an object, taken at a holster (items.qc)
	qc::VR_PickupObj_Mark(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

// hip_items.qc:97
void horn_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::horn_touch, 3);
	const Ent self = game::self ();
	// if(other.classname != "player")
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// self.mdl = self.model;
		self.set (&qfields::mdl, self->model);
		// self.nextthink = time + 60;
		self.set (&qfields::nextthink, G->time + 60.0f);
		// self.think = SUB_regen;
		self.set (&qfields::think, G->SUB_regen);
	}
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.model = string_null;
	self.set (&qfields::model, G->string_null);
	// item_taken = ITEM_TAKEN_FIRED; // (taken; its targets fired here, charmed: itemTouch doesn't fire them again uncharmed)
	G->item_taken = G->VR_ATT_DAGGER_;
	// sprint(other, "You got the Horn of Conjuring\n");
	qc::sprint(G->other.ofs (), QSTR(62111, "You got the Horn of Conjuring\n"));
	// sound(other, CHAN_VOICE, self.noise, 1, ATTN_NONE);
	qc::sound(G->other.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->cVR_OffHand);
	// stuffcmd(other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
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
}

/*QUAKED item_hornofconjuring (0 .5 .8) (-16 -16 0) (16 16 32)
Horn of Conjuring.
You must make func_spawn entities connected to this entity
to spawn the charmed creature.
*/
// hip_items.qc:129
void item_hornofconjuring ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_hornofconjuring, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/horn.mdl", "sound/hipitems/horn.wav", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(53437, "progs/horn.mdl"), QSTR(53438, "sound/hipitems/horn.wav"), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		return;
	}
	// self.handtouch = horn_touch;
	self.set (&qfields::handtouch, G->horn_touch);
	// precache_model("progs/horn.mdl");
	QBUILTIN(qb::precache_model, QSTR(53437, "progs/horn.mdl"));
	// precache_sound("hipitems/horn.wav");
	QBUILTIN(qb::precache_sound, QSTR(62112, "hipitems/horn.wav"));
	// setmodel(self, "progs/horn.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53437, "progs/horn.mdl"));
	// self.noise = "hipitems/horn.wav";
	self.set (&qfields::noise, game::Str (QSTR(62112, "hipitems/horn.wav")));
	// self.netname = "Horn of Conjuring";
	self.set (&qfields::netname, game::Str (QSTR(62113, "Horn of Conjuring")));
	// setsize(self, '-16 -16 0', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// StartItem();
	qc::StartItem();
	// VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER); // VR: an object, taken at a holster (items.qc)
	qc::VR_PickupObj_Mark(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

/*QUAKED item_artifact_empathy_shields (0 .5 .8) (-16 -16 0) (16 16 32)
Empathy Shield.
*/
// hip_items.qc:148
void item_artifact_empathy_shields ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_artifact_empathy_shields, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/empathy.mdl", "sound/hipitems/empathy.wav", "sound/hipitems/empathy2.wav", "sound/items/suit2.wav"), "Hipnotic")) { retu
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(53434, "progs/empathy.mdl"), QSTR(53435, "sound/hipitems/empathy.wav"), QSTR(53436, "sound/hipitems/empathy2.wav"), QSTR(62107, "sound/items/suit2.wav")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		return;
	}
	// self.handtouch = HIP_powerup_touch;
	self.set (&qfields::handtouch, G->HIP_powerup_touch);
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
	self.set (&qfields::noise, game::Str (QSTR(62114, "hipitems/empathy.wav")));
	// self.netname = "Empathy Shields";
	self.set (&qfields::netname, game::Str (QSTR(62115, "Empathy Shields")));
	// self.vr_itemId = IID_EMPATHY_SHIELDS;
	self.set (&qfields::vr_itemId, G->IID_EMPATHY_SHIELDS_);
	// setsize(self, '-16 -16 0', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// StartItem();
	qc::StartItem();
	// };
}

/*QUAKED weapon_mjolnir (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// hip_items.qc:175
void weapon_mjolnir ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_mjolnir, 1);
	bool t0;
	// if(MG3_Campaign())
	t0 = qc::MG3_Campaign() != 0.0f;
	if (t0)
	{
		// weapon_superaxe(); // Dawn of the Machine's weapon_mjolnir is its Super Axe (vr_mg3_weapons.qc)
		qc::weapon_superaxe();
		// return;
		return;
	}
	// impl_weapon_item("progs/g_hammer.mdl", WID_MJOLNIR);
	qc::impl_weapon_item(QSTR(62116, "progs/g_hammer.mdl"), 3.0f);
	// }
}

/*QUAKED weapon_laser_gun (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// hip_items.qc:187
void weapon_laser_gun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_laser_gun, 3);
	// impl_weapon_item("progs/g_laserg.mdl", WID_LASER_CANNON);
	I(OFS_PARM0) = QSTR(62117, "progs/g_laserg.mdl");
	F(OFS_PARM1) = 12.0f;
	QCPP_CALL(367432, 2, qct::impl_weapon_item);
	// }
}

/*QUAKED weapon_proximity_gun (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// hip_items.qc:194
void weapon_proximity_gun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_proximity_gun, 3);
	// impl_weapon_item("progs/g_prox.mdl", WID_PROXIMITY_GUN);
	I(OFS_PARM0) = QSTR(62118, "progs/g_prox.mdl");
	F(OFS_PARM1) = 9.0f;
	QCPP_CALL(367436, 2, qct::impl_weapon_item);
	// }
}

// hip_items.qc:207
void spikemine_Home ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::spikemine_Home, 7);
	const Ent self = game::self ();
	float cur_dist, head_dist, t0;
	int head, selected, t1;
	glm::vec3 dir, vtemp, v0;
	// self.frame = self.frame + 1;
	self.set (&qfields::frame, self->frame + 1.0f);
	// if(self.frame==9) self.frame = 0;
	if (self->frame == 9.0f)
	{
		self.set (&qfields::frame, 0.0f);
	}
	// self.nextthink = time + 0.2;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 367448);
	QCPP_STOREP(t1, QI(G->time + 0.200000003f));
	// self.think = spikemine_Home;
	self.set (&qfields::think, G->spikemine_Home);
	// if(self.search_time < time)
	if (self->search_time < G->time)
	{
		// selected = world;
		selected = G->world.ofs ();
		// cur_dist = 2000;
		cur_dist = 2000.0f;
		// head = findradius(self.origin, 2000);
		head = QBUILTINI(qb::findradius, self->origin, 2000.0f);
		// while(head)
		for (;;)
		{
			frame.loop (1);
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
					head_dist = qbi::vlen(E(head)->origin - self->origin);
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
			head = E(head)->chain.ofs ();
		}
		// }
		// if(selected != world)
		if (selected != G->world.ofs ())
		{
			// sound(self, CHAN_VOICE, "hipitems/spikmine.wav", 1, ATTN_NORM);
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62119, "hipitems/spikmine.wav"), 1.0f, G->TRUE_);
		}
		// self.enemy = selected;
		self.set (&qfields::enemy, Ent (selected));
		// self.search_time = time + 1.3;
		self.set (&qfields::search_time, G->time + 1.29999995f);
	}
	// if(self.enemy == world)
	if (self->enemy == G->world)
	{
		// sound(self, CHAN_VOICE, "misc/null.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(54326, "misc/null.wav"), 1.0f, G->TRUE_);
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// return;
		return;
	}
	// vtemp = self.enemy.origin + '0 0 10';
	vtemp = E(self->enemy)->origin + glm::vec3(0.0f, 0.0f, 10.0f);
	// dir = normalize(vtemp - self.origin);
	dir = qbi::normalize(vtemp - self->origin);
	// if(infront(self.enemy))
	t0 = qc::infront(QI(self->enemy.bits ())) != 0.0f;
	if (QI(t0))
	{
		// self.velocity = dir * ((skill*50) + 50);
		v0 = dir * ((G->skill * 50.0f) + 50.0f);
		self.set (&qfields::velocity, v0);
		// };
		return;
	}
	// self.velocity = dir * ((skill*50) + 150);
	v0 = dir * ((G->skill * 50.0f) + 150.0f);
	self.set (&qfields::velocity, v0);
	// };
}

// hip_items.qc:267
void spikemine_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::spikemine_Touch, 3);
	// if(self.health>0)
	if (E(G->self)->health > 0.0f)
	{
		// if(other.classname == "trap_spike_mine")
		if (QCPP_SEQ(E(G->other)->classname, QSTR(62120, "trap_spike_mine")))
		{
			// return;
			return;
		}
		// if(other.classname == "missile")
		if (QCPP_SEQ(E(G->other)->classname, QSTR(55215, "missile")))
		{
			// return;
			return;
		}
		// if(other.classname == "grenade")
		if (QCPP_SEQ(E(G->other)->classname, QSTR(53559, "grenade")))
		{
			// return;
			return;
		}
		// if(other.classname == "hiplaser")
		if (QCPP_SEQ(E(G->other)->classname, QSTR(55221, "hiplaser")))
		{
			// return;
			return;
		}
		// if(other.classname == "proximity_grenade")
		if (QCPP_SEQ(E(G->other)->classname, QSTR(54665, "proximity_grenade")))
		{
			// return;
			return;
		}
		// T_Damage(self,self,self,self.health+10);
		qc::T_Damage(G->self.ofs (), G->self.ofs (), G->self.ofs (), E(G->self)->health + 10.0f);
	}
	// T_RadiusDamage(self, self, 110, world);
	qc::T_RadiusDamage(G->self.ofs (), G->self.ofs (), 110.0f, G->world.ofs ());
	// sound(self, CHAN_WEAPON, "weapons/r_exp3.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55486, "weapons/r_exp3.wav"), 1.0f, G->TRUE_);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// sound(self, CHAN_VOICE, "misc/null.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(54326, "misc/null.wav"), 1.0f, G->TRUE_);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.touch = SUB_Null;
	game::self ().set (&qfields::touch, G->SUB_Null);
	// setmodel(self, "progs/s_explod.spr");
	QBUILTIN(qb::setmodel, G->self, QSTR(57005, "progs/s_explod.spr"));
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// s_explode1();
	qc::s_explode1();
	// };
}

// hip_items.qc:307
void spike_mine_first_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::spike_mine_first_think, 12);
	const Ent self = game::self ();
	// self.think = spikemine_Home;
	self.set (&qfields::think, G->spikemine_Home);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.search_time = 0;
	self.set (&qfields::search_time, 0.0f);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.use = monster_use;
	self.set (&qfields::use, G->monster_use);
	// };
}

/*QUAKED trap_spike_mine (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// hip_items.qc:319
void trap_spike_mine ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_spike_mine, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/spikmine.mdl", "sound/hipitems/spikmine.wav", "sound/misc/null.wav", "sound/weapons/r_exp3.wav"), "Hipnotic")) { return;
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62121, "progs/spikmine.mdl"), QSTR(62122, "sound/hipitems/spikmine.wav"), QSTR(62123, "sound/misc/null.wav"), QSTR(62124, "sound/weapons/r_exp3.wav")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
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
	QBUILTIN(qb::setsize, G->self, self->mins, self->maxs);
	// self.classname = "trap_spike_mine";
	self.set (&qfields::classname, game::Str (QSTR(62120, "trap_spike_mine")));
	// self.solid = SOLID_BBOX;
	self.set (&qfields::solid, G->VR_ATT_DAGGER_);
	// self.movetype = MOVETYPE_FLYMISSILE;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// self.avelocity = '-50 100 150';
	self.set (&qfields::avelocity, glm::vec3(-50.0f, 100.0f, 150.0f));
	// if(cvar_hget(cvarh_skill) <= 1)
	t0 = qbi::cvar_hget(G->cvarh_skill) <= 1.0f;
	if (QI(t0))
	{
		// self.health = 200;
		self.set (&qfields::health, 200.0f);
		// else
		// self.health = 400;
	}
	else
	{
		self.set (&qfields::health, 400.0f);
		// self.frame = 0;
	}
	self.set (&qfields::frame, 0.0f);
	// self.think = spike_mine_first_think;
	self.set (&qfields::think, G->spike_mine_first_think);
	// self.touch = spikemine_Touch;
	self.set (&qfields::touch, G->spikemine_Touch);
	// self.th_die = spikemine_Touch;
	self.set (&qfields::th_die, G->spikemine_Touch);
	// self.th_stand = spikemine_Home;
	self.set (&qfields::th_stand, G->spikemine_Home);
	// self.th_walk = spikemine_Home;
	self.set (&qfields::th_walk, G->spikemine_Home);
	// self.th_run = spikemine_Home;
	self.set (&qfields::th_run, G->spikemine_Home);
	// self.th_melee = spikemine_Home;
	self.set (&qfields::th_melee, G->spikemine_Home);
	// self.th_missile = spikemine_Home;
	self.set (&qfields::th_missile, G->spikemine_Home);
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.flags = self.flags | FL_MONSTER;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_MONSTER_));
	// self.deathtype = "was blasted by a spike mine";
	self.set (&qfields::deathtype, game::Str (QSTR(62128, "was blasted by a spike mine")));
	// };
}

// hip_items.qc:364
void SpawnLightningThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnLightningThink, 3);
	float t0;
	// if(time > self.delay)
	if (G->time > E(G->self)->delay)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// self.think = SpawnLightningThink;
	game::self ().set (&qfields::think, G->SpawnLightningThink);
	// if(checkclient())
	t0 = QBUILTINF(qb::checkclient);
	if (QI(t0))
	{
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_LIGHTNING2);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// WriteEntity(MSG_BROADCAST, self);
		qc::WriteEntity(G->cVR_OffHand, G->self.ofs ());
		// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
		qc::WriteByte(G->cVR_OffHand, 0.0f);
		// WriteVec3(MSG_BROADCAST, self.origin);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
		// WriteVec3(MSG_BROADCAST, self.oldorigin);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->oldorigin);
	}
	// LightningDamage(self.origin, self.oldorigin, self.lastvictim, self.dmg);
	qc::LightningDamage(E(G->self)->origin, E(G->self)->oldorigin, QI(E(G->self)->lastvictim.bits ()), E(G->self)->dmg);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// hip_items.qc:385
void trap_lightning_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_lightning_use, 3);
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
			qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(57019, "weapons/lstart.wav"), 1.0f, G->TRUE_);
			// else
			// sound(self, CHAN_AUTO, "weapons/lhit.wav", 1, ATTN_NORM);
		}
		else
		{
			qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(57012, "weapons/lhit.wav"), 1.0f, G->TRUE_);
			// if(self.classname == "trap_lightning_triggered")
		}
		if (QCPP_SEQ(E(G->self)->classname, QSTR(62129, "trap_lightning_triggered")))
		{
			// self.pausetime = time + 0.1;
			game::self ().set (&qfields::pausetime, G->time + 0.100000001f);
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
		game::self ().set (&qfields::movedir, G->v_forward);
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
		t0 = G->self.ofs ();
		// self = spawn();
		G->self = Ent (QBUILTINI(qb::spawn));
		// self.origin = p1;
		game::self ().set (&qfields::origin, p1);
		// self.oldorigin = p2;
		game::self ().set (&qfields::oldorigin, p2);
		// self.lastvictim = temp;
		game::self ().set (&qfields::lastvictim, Ent (t0));
		// self.dmg = temp.dmg;
		game::self ().set (&qfields::dmg, E(t0)->dmg);
		// self.delay = time + temp.duration;
		game::self ().set (&qfields::delay, G->time + E(t0)->duration);
		// SpawnLightningThink();
		qc::SpawnLightningThink();
		// self = temp;
		G->self = Ent (t0);
		// };
		return;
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
		qc::WriteEntity(G->cVR_OffHand, G->self.ofs ());
		// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
		qc::WriteByte(G->cVR_OffHand, 0.0f);
		// WriteVec3(MSG_BROADCAST, p1);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, p1);
		// WriteVec3(MSG_BROADCAST, p2);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, p2);
		// LightningDamage(p1, p2, self, self.dmg);
		qc::LightningDamage(p1, p2, G->self.ofs (), E(G->self)->dmg);
		// };
		return;
	}
	// LightningDamage(p1, p2, self, self.dmg);
	qc::LightningDamage(p1, p2, G->self.ofs (), E(G->self)->dmg);
	// };
}

// hip_items.qc:456
void lightning_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lightning_think, 3);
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
		game::self ().set (&qfields::cnt, 1.0f);
		// self.t_length = time + self.duration - 0.1;
		game::self ().set (&qfields::t_length, (G->time + E(G->self)->duration) - 0.100000001f);
		// self.pausetime = time + self.duration - 0.1;
		game::self ().set (&qfields::pausetime, (G->time + E(G->self)->duration) - 0.100000001f);
		// if(self.pausetime  < time + 0.3)
		if (E(G->self)->pausetime < (G->time + 0.300000012f))
		{
			// self.pausetime = time + 0.3;
			game::self ().set (&qfields::pausetime, G->time + 0.300000012f);
		}
		// if(timedelay < self.duration)
		if (timedelay < E(G->self)->duration)
		{
			// timedelay = self.duration;
			timedelay = E(G->self)->duration;
		}
		// self.t_width = time + timedelay;
		game::self ().set (&qfields::t_width, G->time + timedelay);
	}
	// if(time >= self.t_length)
	if (G->time >= E(G->self)->t_length)
	{
		// self.cnt = 0;
		game::self ().set (&qfields::cnt, 0.0f);
		// self.nextthink = self.t_width;
		game::self ().set (&qfields::nextthink, E(G->self)->t_width);
		// };
		return;
	}
	// self.nextthink = time + 0.2;
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
	// };
}

// hip_items.qc:494
void lightning_firstthink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::lightning_firstthink, 3);
	const Ent self = game::self ();
	int targ, t0;
	// if(self.target != NULLSTR)
	if (QI(QCPP_SNE(self->target, I(616))))
	{
		// targ = find(world,targetname,self.target);
		targ = QBUILTINI(qb::find, G->world, fld::targetname, self->target.bits ());
		// self.dest = targ.origin;
		self.set (&qfields::dest, E(targ)->origin);
		// self.enemy = targ;
		self.set (&qfields::enemy, Ent (targ));
	}
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// self.nextthink = 0;
	self.set (&qfields::nextthink, 0.0f);
	// if(self.classname != "trap_lightning_triggered")
	if (QI(QCPP_SNE(self->classname, QSTR(62129, "trap_lightning_triggered"))))
	{
		// self.nextthink = self.huntingcharmer + self.wait + self.ltime;
		t0 = QI(self->huntingcharmer + self->wait);
		t0 = QI(QF(t0) + self->ltime);
		self.set (&qfields::nextthink, QF(t0));
		// self.think = lightning_think;
		self.set (&qfields::think, G->lightning_think);
	}
	// };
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
	QCPP_VM ();
	const FnFrame frame (fnum::trap_lightning_triggered, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/weapons/lhit.wav", "sound/weapons/lstart.wav", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62130, "sound/weapons/lhit.wav"), QSTR(62131, "sound/weapons/lstart.wav"), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		return;
	}
	// if(self.wait == 0)
	if (self->wait == 0.0f)
	{
		// self.wait = 1.0;
		self.set (&qfields::wait, 1.0f);
	}
	// if(self.dmg == 0)
	if (self->dmg == 0.0f)
	{
		// self.dmg = 30;
		self.set (&qfields::dmg, 30.0f);
	}
	// if(self.duration == 0)
	if (self->duration == 0.0f)
	{
		// self.duration = 0.1;
		self.set (&qfields::duration, 0.100000001f);
	}
	// self.cnt = 0;
	self.set (&qfields::cnt, 0.0f);
	// self.use = trap_lightning_use;
	self.set (&qfields::use, G->trap_lightning_use);
	// precache_sound("weapons/lhit.wav");
	QBUILTIN(qb::precache_sound, QSTR(57012, "weapons/lhit.wav"));
	// precache_sound("weapons/lstart.wav");
	QBUILTIN(qb::precache_sound, QSTR(57019, "weapons/lstart.wav"));
	// self.huntingcharmer = self.nextthink;
	self.set (&qfields::huntingcharmer, self->nextthink);
	// self.think = lightning_firstthink;
	self.set (&qfields::think, G->lightning_firstthink);
	// self.nextthink = time + 0.25;
	self.set (&qfields::nextthink, G->time + 0.25f);
	// self.deathtype = "is electrocuted";
	self.set (&qfields::deathtype, game::Str (QSTR(62132, "is electrocuted")));
	// };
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
	QCPP_VM ();
	const FnFrame frame (fnum::trap_lightning, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/weapons/lhit.wav", "sound/weapons/lstart.wav", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62130, "sound/weapons/lhit.wav"), QSTR(62131, "sound/weapons/lstart.wav"), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		return;
	}
	// trap_lightning_triggered();
	qc::trap_lightning_triggered();
	// self.state = 1;
	self.set (&qfields::state, 1.0f);
	// };
}

// hip_items.qc:557
void trap_lightning_switched_use ()
{
	const FnFrame frame (fnum::trap_lightning_switched_use, 7);
	const Ent self = game::self ();
	// self.state = 1 - self.state;
	self.set (&qfields::state, 1.0f - self->state);
	// if(self.state == 1)
	if (self->state == 1.0f)
	{
		// self.nextthink = self.huntingcharmer;
		self.set (&qfields::nextthink, self->huntingcharmer);
	}
	// };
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
	QCPP_VM ();
	const FnFrame frame (fnum::trap_lightning_switched, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("sound/weapons/lhit.wav", "sound/weapons/lstart.wav", "", ""), "Hipnotic")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(62130, "sound/weapons/lhit.wav"), QSTR(62131, "sound/weapons/lstart.wav"), QSTR(53425, ""), QSTR(53425, "")), QSTR(62108, "Hipnotic"));
	if (!QI(t0))
	{
		return;
	}
	// trap_lightning_triggered();
	qc::trap_lightning_triggered();
	// self.use = trap_lightning_switched_use;
	self.set (&qfields::use, G->trap_lightning_switched_use);
	// };
}

// hip_items.qc:583
void trap_tesla_scan ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_tesla_scan, 5);
	const Ent self = game::self ();
	float t1 = F(86279); // (read before written on a path: the VM's slot)
	float t0;
	int prev, head;
	// entity prev = world;
	prev = G->world.ofs ();
	// tesla_numtargets = 0;
	G->tesla_numtargets = 0.0f;
	// entity head = findradius(self.origin, self.distance);
	head = QBUILTINI(qb::findradius, self->origin, self->distance);
	// while(head)
	for (;;)
	{
		frame.loop (1);
		if (!head) break;
		// if(!(head.flags & FL_NOTARGET) && (head.flags & self.cnt))
		t0 = !(float)((int)E(head)->flags & (int)G->VR_HANDGUARD_MAIN_);
		if (QI(t0))
		{
			t1 = (float)((int)E(head)->flags & (int)self->cnt);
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
					G->tesla_target = Ent (head);
					// else
					// ASSERT(prev != world);
				}
				else
				{
					if (!(prev != G->world.ofs ()))
					{
						QBUILTIN(qb::bprint, QSTR(62133, "Assertion failure!\n'trap_tesla_scan' at 604\nExpression is fa..."));
					}
					// prev.next_ent = head;
					Ent (prev).set (&qfields::next_ent, Ent (head));
					// tesla_numtargets = tesla_numtargets + 1;
				}
				G->tesla_numtargets = G->tesla_numtargets + 1.0f;
				// prev = head;
				prev = head;
				// if(tesla_numtargets == self.count) return;
				if (G->tesla_numtargets == self->count)
				{
					return;
				}
				// head = head.chain;
			}
		}
		head = E(head)->chain.ofs ();
	}
	// }
	// };
}

// hip_items.qc:619
void TeslaLightningThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeslaLightningThink, 6);
	int t0, t1;
	// self.owner.attack_state = 2;
	t1 = QCPP_ADDRESS(E(G->self)->owner, fld::attack_state, 368073);
	QCPP_STOREP(t1, I(618));
	// if(time > self.delay)
	if (G->time > E(G->self)->delay)
	{
		// self.enemy.struck_by_mjolnir = 0;
		Ent (E(G->self)->enemy).set (&qfields::struck_by_mjolnir, 0.0f);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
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
		Ent (E(G->self)->enemy).set (&qfields::struck_by_mjolnir, 0.0f);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LIGHTNING2);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// WriteEntity(MSG_BROADCAST, self);
	qc::WriteEntity(G->cVR_OffHand, G->self.ofs ());
	// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// WriteVec3(MSG_BROADCAST, trace_endpos);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, G->trace_endpos);
	// LightningDamage(self.origin, trace_endpos, self.lastvictim, self.dmg);
	qc::LightningDamage(E(G->self)->origin, G->trace_endpos, QI(E(G->self)->lastvictim.bits ()), E(G->self)->dmg);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// hip_items.qc:646
void SpawnTeslaLightning (int targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnTeslaLightning, 1);
	const Ent self = game::self ();
	int lgt;
	// lgt = spawn();
	lgt = QBUILTINI(qb::spawn);
	// if(self.duration>0)
	if (self->duration > 0.0f)
	{
		// lgt.delay = time + self.duration;
		Ent (lgt).set (&qfields::delay, G->time + self->duration);
		// else
		// lgt.delay = time + 9999;
	}
	else
	{
		Ent (lgt).set (&qfields::delay, G->time + 9999.0f);
		// lgt.enemy = targ;
	}
	Ent (lgt).set (&qfields::enemy, Ent (targ));
	// targ.struck_by_mjolnir = 1;
	Ent (targ).set (&qfields::struck_by_mjolnir, 1.0f);
	// lgt.distance = self.distance;
	Ent (lgt).set (&qfields::distance, self->distance);
	// lgt.owner = self;
	Ent (lgt).set (&qfields::owner, G->self);
	// lgt.lastvictim = self.lastvictim;
	Ent (lgt).set (&qfields::lastvictim, self->lastvictim);
	// lgt.dmg = self.dmg;
	Ent (lgt).set (&qfields::dmg, self->dmg);
	// lgt.origin = self.origin;
	Ent (lgt).set (&qfields::origin, self->origin);
	// lgt.think = TeslaLightningThink;
	Ent (lgt).set (&qfields::think, G->TeslaLightningThink);
	// lgt.nextthink = time;
	Ent (lgt).set (&qfields::nextthink, G->time);
	// lgt.deathtype = self.deathtype;
	Ent (lgt).set (&qfields::deathtype, self->deathtype);
	// };
}

// hip_items.qc:671
void trap_tesla_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_tesla_think, 3);
	const Ent self = game::self ();
	// if(self.state == 0)
	if (self->state == 0.0f)
	{
		// self.nextthink = time + 0.25;
		self.set (&qfields::nextthink, G->time + 0.25f);
		// return;
		return;
	}
	// if(self.attack_state == 0)
	if (self->attack_state == 0.0f)
	{
		// self.think = trap_tesla_think;
		self.set (&qfields::think, G->trap_tesla_think);
		// trap_tesla_scan();
		qc::trap_tesla_scan();
		// if(tesla_numtargets > 0)
		if (G->tesla_numtargets > 0.0f)
		{
			// if(self.wait > 0)
			if (self->wait > 0.0f)
			{
				// sound(self, CHAN_AUTO, "misc/tesla.wav", 1, ATTN_NORM);
				qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(62134, "misc/tesla.wav"), 1.0f, G->TRUE_);
			}
			// self.attack_state = 1;
			self.set (&qfields::attack_state, 1.0f);
			// self.nextthink = time + self.wait;
			self.set (&qfields::nextthink, G->time + self->wait);
			// return;
			return;
		}
		// self.nextthink = time + 0.25;
		self.set (&qfields::nextthink, G->time + 0.25f);
		// if(self.delay > 0)
		if (!(self->delay > 0.0f)) goto s368267;
		// if(time > self.search_time)
		if (!(G->time > self->search_time)) goto s368267;
		// self.attack_state = 3;
		self.set (&qfields::attack_state, 3.0f);
		// };
		return;
	}
	// else if(self.attack_state == 1)
	if (self->attack_state == 1.0f)
	{
		// trap_tesla_scan();
		qc::trap_tesla_scan();
		// while(tesla_numtargets > 0)
		for (;;)
		{
			frame.loop (2);
			if (!(G->tesla_numtargets > 0.0f)) break;
			// sound(self, CHAN_AUTO, "hipweap/mjolhit.wav", 1, ATTN_NORM);
			qc::sound(G->self.ofs (), G->cVR_OffHand, QSTR(56968, "hipweap/mjolhit.wav"), 1.0f, G->TRUE_);
			// SpawnTeslaLightning (tesla_target);
			qc::SpawnTeslaLightning(G->tesla_target.ofs ());
			// tesla_target = tesla_target.next_ent;
			G->tesla_target = E(G->tesla_target)->next_ent;
			// tesla_numtargets = tesla_numtargets - 1;
			G->tesla_numtargets = G->tesla_numtargets - 1.0f;
		}
		// }
		// self.attack_state = 2;
		self.set (&qfields::attack_state, 2.0f);
		// self.nextthink = time + 1;
		self.set (&qfields::nextthink, G->time + 1.0f);
		// };
		return;
	}
	// else if(self.attack_state == 2)
	if (self->attack_state == 2.0f)
	{
		// self.attack_state = 3;
		self.set (&qfields::attack_state, 3.0f);
		// self.nextthink = time + 0.2;
		self.set (&qfields::nextthink, G->time + 0.200000003f);
		// };
		return;
	}
	// else if(self.attack_state == 3)
	if (self->attack_state == 3.0f)
	{
		// self.attack_state = 0;
		self.set (&qfields::attack_state, 0.0f);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// if(self.classname == "trap_gods_wrath")
		if (QCPP_SEQ(self->classname, QSTR(62135, "trap_gods_wrath")))
		{
			// self.nextthink = -1;
			self.set (&qfields::nextthink, -1.0f);
		}
		// };
	}
s368267:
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
	QCPP_VM ();
	const FnFrame frame (fnum::trap_tesla_coil, 2);
	const Ent self = game::self ();
	float t0;
	// precache_sound("misc/tesla.wav");
	QBUILTIN(qb::precache_sound, QSTR(62134, "misc/tesla.wav"));
	// precache_sound("hipweap/mjolhit.wav");   // lightning sound
	QBUILTIN(qb::precache_sound, QSTR(56968, "hipweap/mjolhit.wav"));
	// if(self.wait == 0)
	if (self->wait == 0.0f)
	{
		// self.wait = 2;
		self.set (&qfields::wait, 2.0f);
	}
	// if(self.dmg == 0)
	if (self->dmg == 0.0f)
	{
		// self.dmg = 2 + (5*cvar_hget(cvarh_skill));
		t0 = 5.0f * qbi::cvar_hget(G->cvarh_skill);
		self.set (&qfields::dmg, 2.0f + t0);
	}
	// if(self.duration == 0)
	if (self->duration == 0.0f)
	{
		// self.duration = -1;
		self.set (&qfields::duration, -1.0f);
	}
	// if(self.distance == 0)
	if (self->distance == 0.0f)
	{
		// self.distance = 600;
		self.set (&qfields::distance, 600.0f);
	}
	// if(self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.cnt = FL_CLIENT | FL_MONSTER;
		self.set (&qfields::cnt, 40.0f);
		// else
		// self.cnt = FL_CLIENT;
	}
	else
	{
		self.set (&qfields::cnt, G->FL_CLIENT_);
		// self.use = trap_lightning_switched_use;
	}
	self.set (&qfields::use, G->trap_lightning_switched_use);
	// if(self.delay == 0)
	if (self->delay == 0.0f)
	{
		// self.delay = -1;
		self.set (&qfields::delay, -1.0f);
	}
	// self.nextthink = time + random();
	F(OFS_RETURN) = qbi::random();
	self.set (&qfields::nextthink, G->time + F(OFS_RETURN));
	// self.think = trap_tesla_think;
	self.set (&qfields::think, G->trap_tesla_think);
	// self.lastvictim = world;
	self.set (&qfields::lastvictim, G->world);
	// tesla_numtargets = 0;
	G->tesla_numtargets = 0.0f;
	// self.attack_state = 0;
	self.set (&qfields::attack_state, 0.0f);
	// self.deathtype = "is electrocuted";
	self.set (&qfields::deathtype, game::Str (QSTR(62132, "is electrocuted")));
	// };
}

// hip_items.qc:765
void trap_gods_wrath_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_gods_wrath_use, 3);
	const Ent self = game::self ();
	// if(self.attack_state==0)
	if (self->attack_state == 0.0f)
	{
		// self.search_time = time + self.delay;
		self.set (&qfields::search_time, G->time + self->delay);
		// self.lastvictim = activator;
		self.set (&qfields::lastvictim, G->activator);
		// trap_tesla_think();
		qc::trap_tesla_think();
	}
	// };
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
	QCPP_VM ();
	const FnFrame frame (fnum::trap_gods_wrath, 3);
	const Ent self = game::self ();
	// if(self.delay == 0)
	if (self->delay == 0.0f)
	{
		// self.delay = 5;
		self.set (&qfields::delay, 5.0f);
	}
	// trap_tesla_coil();
	qc::trap_tesla_coil();
	// self.wait = 0;
	self.set (&qfields::wait, 0.0f);
	// self.state = 1;
	self.set (&qfields::state, 1.0f);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// self.deathtype = "suffers the wrath of God";
	self.set (&qfields::deathtype, game::Str (QSTR(62136, "suffers the wrath of God")));
	// self.use = trap_gods_wrath_use;
	self.set (&qfields::use, G->trap_gods_wrath_use);
	// };
}

// hip_items.qc:798
void trap_gravity_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_gravity_touch, 3);
	// if(self.attack_finished > time)
	if (E(G->self)->attack_finished > G->time)
	{
		// return;
		return;
	}
	// if(other.takedamage)
	if (E(G->other)->takedamage != 0.0f)
	{
		// T_Damage(other, self, self, self.dmg);
		qc::T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), E(G->self)->dmg);
		// self.attack_finished = time + 0.2;
		game::self ().set (&qfields::attack_finished, G->time + 0.200000003f);
	}
	// };
}

// hip_items.qc:810
void trap_gravity_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trap_gravity_think, 3);
	const Ent self = game::self ();
	float t1 = F(86279); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 vel, dir, delta;
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// trap_tesla_scan();
	qc::trap_tesla_scan();
	// while(tesla_numtargets > 0)
	for (;;)
	{
		frame.loop (2);
		if (!(G->tesla_numtargets > 0.0f)) break;
		// delta = self.origin - tesla_target.origin;
		delta = self->origin - E(G->tesla_target)->origin;
		// dir = normalize(delta);
		dir = qbi::normalize(delta);
		// vel = dir * self.speed;
		vel = dir * self->speed;
		// if((tesla_target.wetsuit_finished > time) &&
		t0 = QI(E(G->tesla_target)->wetsuit_finished > G->time);
		if (t0)
		{
			// (self.spawnflags & UNDERWATER))
			t1 = (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
		}
		if (QF(t0) && t1)
		{
			// vel = vel * 0.6;
			vel = vel * 0.600000024f;
		}
		// tesla_target.velocity = tesla_target.velocity + vel;
		Ent (G->tesla_target).set (&qfields::velocity, E(G->tesla_target)->velocity + vel);
		// tesla_target = tesla_target.next_ent;
		G->tesla_target = E(G->tesla_target)->next_ent;
		// tesla_numtargets = tesla_numtargets - 1;
		G->tesla_numtargets = G->tesla_numtargets - 1.0f;
	}
	// }
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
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
	QCPP_VM ();
	const FnFrame frame (fnum::trap_gravity_well, 8);
	const Ent self = game::self ();
	// self.solid = SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setsize(self, '-16 -16 -16','16 16 16');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -16.0f), glm::vec3(16.0f, 16.0f, 16.0f));
	// if(self.dmg == 0)
	if (self->dmg == 0.0f)
	{
		// self.dmg = 10000;
		self.set (&qfields::dmg, 10000.0f);
	}
	// if(self.speed == 0)
	if (self->speed == 0.0f)
	{
		// self.speed = 210;
		self.set (&qfields::speed, 210.0f);
	}
	// if(self.distance == 0)
	if (self->distance == 0.0f)
	{
		// self.distance = 600;
		self.set (&qfields::distance, 600.0f);
	}
	// if(self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.cnt = FL_CLIENT | FL_MONSTER;
		self.set (&qfields::cnt, 40.0f);
		// else
		// self.cnt = FL_CLIENT;
	}
	else
	{
		self.set (&qfields::cnt, G->FL_CLIENT_);
		// self.attack_finished = 0;
	}
	self.set (&qfields::attack_finished, 0.0f);
	// self.think = trap_gravity_think;
	self.set (&qfields::think, G->trap_gravity_think);
	// self.touch = trap_gravity_touch;
	self.set (&qfields::touch, G->trap_gravity_touch);
	// self.lastvictim = world;
	self.set (&qfields::lastvictim, G->world);
	// tesla_numtargets = 0;
	G->tesla_numtargets = 0.0f;
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.ltime = time;
	self.set (&qfields::ltime, G->time);
	// };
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
