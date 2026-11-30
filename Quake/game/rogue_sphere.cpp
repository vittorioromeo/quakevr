// rogue_sphere.cpp -- the game code of QuakeC's rogue_sphere.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/vr.h"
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
constexpr int origin = 10;
constexpr int classname = 28;
constexpr int solid = 9;
constexpr int touch = 42;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int shieldSoundTime = 2819;
constexpr int enemy = 75;
constexpr int movetype = 8;
constexpr int owner = 95;
constexpr int weapon = 50;
constexpr int delay = 512;
constexpr int avelocity = 22;
constexpr int noise = 101;
constexpr int netname = 74;
constexpr int handtouch = 120;
} // namespace fld
namespace qb
{
constexpr int WriteVec3 = 273;
constexpr int find = 17;
constexpr int bprint = 21;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// rogue_sphere.qc:7
void sphere_impact ()
{
	QCPP_ENTERF(8142, 3);
	glm::vec3 v0, v1;
	// if(other.health)
	if (E(G->other)->health != 0.0f)
	{
		// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
		// T_Damage(other, self, self, 1000);
		qc::T_Damage(G->other, G->self, G->self, 1000.0f);
	}
	// T_RadiusDamage(self, self, 300, other);
	qc::T_RadiusDamage(G->self, G->self, 300.0f, G->other);
	// self.origin = self.origin - 8*normalize(self.velocity);
	v0 = E(G->self)->origin;
	v1 = 8.0f * qbi::normalize(E(G->self)->velocity);
	QSETV3(G->self, fld::origin, 390696, v0 - v1);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// BecomeExplosion ();
	qc::BecomeExplosion();
	// };
	QCPP_LEAVE(); return;
}

// rogue_sphere.qc:29
void sphere_remove (int)
{
	QCPP_ENTERF(8143, 4);
	int theSphere;
	// theSphere = find(world, classname, "Vengeance");
	theSphere = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53700, "Vengeance"));
	// while(theSphere != world)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(theSphere != G->world)) break;
		// if(theSphere.owner == self)
		if (E(theSphere)->owner == G->self)
		{
			// bprint(theSphere.owner.netname);
			QBUILTIN(qb::bprint, QF(E(E(theSphere)->owner)->netname));
			// bprint(" is denied Vengeance.\n");
			QBUILTIN(qb::bprint, QSTR(62670, " is denied Vengeance.\n"));
			// remove(theSphere);
			QBUILTIN(qb::remove, theSphere);
			// theSphere = find(world, classname, "Vengeance");
			theSphere = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53700, "Vengeance"));
			// else
			continue;
		}
		// theSphere = find(theSphere, classname, "Vengeance");
		theSphere = QBUILTINI(qb::find, theSphere, fld::classname, QSTR(53700, "Vengeance"));
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// rogue_sphere.qc:51
void sphere_attack ()
{
	QCPP_ENTERF(8144, 8);
	// self.solid = SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 390739, G->TRUE_);
	// self.touch = sphere_impact;
	QSETI(G->self, fld::touch, 390741, G->sphere_impact);
	// if(self.enemy.health < 1)
	if (E(E(G->self)->enemy)->health < 1.0f)
	{
		// sprint(self.owner, "You are denied Vengeance");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(62671, "You are denied Vengeance"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// ai_track(self.enemy, 650);
	qc::ai_track(QI(QF(E(G->self)->enemy)), 650.0f);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 390757, G->time + 0.100000001f);
	// self.think = sphere_attack;
	QSETI(G->self, fld::think, 390759, G->sphere_attack);
	// };
	QCPP_LEAVE(); return;
}

// rogue_sphere.qc:71
void sphere_think ()
{
	QCPP_ENTERF(8145, 3);
	// if(self.shieldSoundTime < time)
	if (E(G->self)->shieldSoundTime < G->time)
	{
		// sound(self, CHAN_VOICE, "sphere/sphere.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62672, "sphere/sphere.wav"), 1.0f, G->TRUE_);
		// self.shieldSoundTime = time + 4;
		QSETF(G->self, fld::shieldSoundTime, 390772, G->time + 4.0f);
	}
	// if(time > self.delay)
	if (G->time > E(G->self)->delay)
	{
		// VR_ItemUtil_EntDelItem(self.owner, IID_V_SPHERE);
		qc::VR_ItemUtil_EntDelItem(QI(QF(E(G->self)->owner)), G->IID_V_SPHERE_);
		// sprint(self.owner, "Vengeance Sphere Lost\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(62673, "Vengeance Sphere Lost\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.owner.health < 1)
	if (E(E(G->self)->owner)->health < 1.0f)
	{
		// VR_ItemUtil_EntDelItem(self.owner, IID_V_SPHERE);
		qc::VR_ItemUtil_EntDelItem(QI(QF(E(G->self)->owner)), G->IID_V_SPHERE_);
		// if(self.owner.enemy.classname == "player")
		if (QCPP_SEQ(E(E(E(G->self)->owner)->enemy)->classname, QSTR(53483, "player")))
		{
			// self.enemy = self.owner.enemy;
			QSETI(G->self, fld::enemy, 390800, E(E(G->self)->owner)->enemy);
			// sphere_attack();
			qc::sphere_attack();
			// return;
			QCPP_LEAVE(); return;
		}
		// if(self.owner.enemy.owner.classname == "player")
		if (QCPP_SEQ(E(E(E(E(G->self)->owner)->enemy)->owner)->classname, QSTR(53483, "player")))
		{
			// self.enemy = self.owner.enemy.owner;
			QSETI(G->self, fld::enemy, 390813, E(E(E(G->self)->owner)->enemy)->owner);
			// sphere_attack();
			qc::sphere_attack();
			// return;
			QCPP_LEAVE(); return;
		}
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// ai_orbit(self.owner, 16, '0 0 48');
	qc::ai_orbit(QI(QF(E(G->self)->owner)), 16.0f, glm::vec3(0.0f, 0.0f, 48.0f));
	// self.think = sphere_think;
	QSETI(G->self, fld::think, 390824, G->sphere_think);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 390827, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_sphere.qc:117
void sphere_spawn ()
{
	QCPP_ENTERF(8146, 1);
	int missile;
	// missile = spawn();
	missile = QBUILTINI(qb::spawn);
	// missile.movetype = MOVETYPE_FLYMISSILE;
	QSETF(missile, fld::movetype, 390832, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// missile.solid = SOLID_NOT;
	QSETF(missile, fld::solid, 390834, 0.0f);
	// missile.classname = "Vengeance";
	QSETI(missile, fld::classname, 390836, QSTR(53700, "Vengeance"));
	// missile.owner = other;
	QSETI(missile, fld::owner, 390838, G->other);
	// missile.weapon = 0;
	QSETF(missile, fld::weapon, 390840, 0.0f);
	// missile.delay = time + 30;
	QSETF(missile, fld::delay, 390843, G->time + 30.0f);
	// setmodel(missile, "progs/sphere.mdl");
	QBUILTIN(qb::setmodel, missile, QSTR(53448, "progs/sphere.mdl"));
	// setsize(missile, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(missile, self.origin);
	QBUILTIN(qb::setorigin, missile, E(G->self)->origin);
	// missile.avelocity = '40 40 40';
	QSETV3(missile, fld::avelocity, 390855, glm::vec3(40.0f, 40.0f, 40.0f));
	// missile.think = sphere_think;
	QSETI(missile, fld::think, 390857, G->sphere_think);
	// missile.nextthink = time + 0.1;
	QSETF(missile, fld::nextthink, 390860, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED item_sphere (0 0 1) (-8 -8 -8) (8 8 8) ?
The Vengeance Sphere. DEATHMATCH ONLY.
*/
// rogue_sphere.qc:140
void item_sphere ()
{
	QCPP_ENTERF(8147, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/sphere.mdl", "sound/sphere/sphere.wav", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(53448, "progs/sphere.mdl"), QSTR(53449, "sound/sphere/sphere.wav"), QSTR(53425, ""), QSTR(53425, "")), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(!deathmatch && !vr_spawn_live) // VR: a map's in deathmatch only; the toolgun's anywhere
	if ((!G->deathmatch) && (!G->vr_spawn_live))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model("progs/sphere.mdl");
	QBUILTIN(qb::precache_model, QSTR(53448, "progs/sphere.mdl"));
	// precache_sound("sphere/sphere.wav");
	QBUILTIN(qb::precache_sound, QSTR(62672, "sphere/sphere.wav"));
	// self.noise = "sphere/sphere.wav";
	QSETI(G->self, fld::noise, 390885, QSTR(62672, "sphere/sphere.wav"));
	// self.netname = "Vengeance Sphere";
	QSETI(G->self, fld::netname, 390887, QSTR(62674, "Vengeance Sphere"));
	// self.classname = "item_sphere";
	QSETI(G->self, fld::classname, 390889, QSTR(62437, "item_sphere"));
	// self.handtouch = newitems_touch;
	QSETI(G->self, fld::handtouch, 390891, G->newitems_touch);
	// setmodel(self, "progs/sphere.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53448, "progs/sphere.mdl"));
	// setsize(self, '-8 -8 -8', '8 8 8');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-8.0f, -8.0f, -8.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// self.avelocity = '40 40 40';
	QSETV3(G->self, fld::avelocity, 390900, glm::vec3(40.0f, 40.0f, 40.0f));
	// StartItem();
	qc::StartItem();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void sphere_impact ()
{
	float *const qg = qcvm->globals;
	qc::sphere_impact ();
	QCPP_DONEG();
}
void sphere_remove ()
{
	float *const qg = qcvm->globals;
	qc::sphere_remove (I(OFS_PARM0));
	QCPP_DONEG();
}
void sphere_attack ()
{
	float *const qg = qcvm->globals;
	qc::sphere_attack ();
	QCPP_DONEG();
}
void sphere_think ()
{
	float *const qg = qcvm->globals;
	qc::sphere_think ();
	QCPP_DONEG();
}
void sphere_spawn ()
{
	float *const qg = qcvm->globals;
	qc::sphere_spawn ();
	QCPP_DONEG();
}
void item_sphere ()
{
	float *const qg = qcvm->globals;
	qc::item_sphere ();
	QCPP_DONEG();
}
} // namespace qct
