// vr_mg3_ogre.cpp -- the game code of QuakeC's vr_mg3_ogre.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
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
constexpr int effects = 32;
constexpr int owner = 95;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int classname = 28;
constexpr int velocity = 16;
constexpr int angles = 19;
constexpr int touch = 42;
constexpr int vr_mg3_close_until = 2893;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int vr_mg3_volley = 2892;
constexpr int vr_mg3_mon = 1026;
constexpr int spawnflags = 89;
constexpr int wad = 456;
} // namespace fld
namespace qb
{
constexpr int pointcontents = 36;
constexpr int remove = 14;
constexpr int WriteVec3 = 273;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int vectoangles = 44;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
} // namespace qb
} // namespace

namespace qc
{

// vr_mg3_ogre.qc:52
float MG3_RocketOgre_Available ()
{
	QCPP_ENTERF(8518, 2);
	// float() MG3_RocketOgre_Available = { return fileexists(MG3_OGRE_ROCKET_MDL); };
	I(OFS_PARM0) = G->MG3_OGRE_ROCKET_MDL_;
	QCPP_BUILTIN(401205, 1, 301); // fileexists
	return QRET(F(OFS_RETURN));
}

// vr_mg3_ogre.qc:55
void MG3_RocketOgre_Precache ()
{
	QCPP_ENTERF(8519, 2);
	// precache_model(MG3_OGRE_ROCKET_MDL);
	I(OFS_PARM0) = G->MG3_OGRE_ROCKET_MDL_;
	QCPP_BUILTIN(401208, 1, 19); // precache_model
	// precache_model("progs/missile.mdl");
	I(OFS_PARM0) = QSTR(56739, "progs/missile.mdl");
	QCPP_BUILTIN(401210, 1, 19); // precache_model
	// precache_sound("weapons/sgun1.wav");
	I(OFS_PARM0) = QSTR(56737, "weapons/sgun1.wav");
	QCPP_BUILTIN(401212, 1, 18); // precache_sound
	// precache_sound("owned/mg3/armagon/idle1.wav");
	I(OFS_PARM0) = QSTR(62993, "owned/mg3/armagon/idle1.wav");
	QCPP_BUILTIN(401214, 1, 18); // precache_sound
	// precache_sound("owned/mg3/armagon/idle2.wav");
	I(OFS_PARM0) = QSTR(62994, "owned/mg3/armagon/idle2.wav");
	QCPP_BUILTIN(401216, 1, 18); // precache_sound
	// precache_sound("owned/mg3/armagon/idle3.wav");
	I(OFS_PARM0) = QSTR(62995, "owned/mg3/armagon/idle3.wav");
	QCPP_BUILTIN(401218, 1, 18); // precache_sound
	// precache_sound("owned/mg3/armagon/idle4.wav");
	I(OFS_PARM0) = QSTR(62996, "owned/mg3/armagon/idle4.wav");
	QCPP_BUILTIN(401220, 1, 18); // precache_sound
	// precache_sound("owned/mg3/armagon/pain.wav");
	I(OFS_PARM0) = QSTR(62997, "owned/mg3/armagon/pain.wav");
	QCPP_BUILTIN(401222, 1, 18); // precache_sound
	// precache_sound("owned/mg3/armagon/sight.wav");
	I(OFS_PARM0) = QSTR(62998, "owned/mg3/armagon/sight.wav");
	QCPP_BUILTIN(401224, 1, 18); // precache_sound
	// precache_sound("owned/mg3/armagon/sight2.wav");
	I(OFS_PARM0) = QSTR(62999, "owned/mg3/armagon/sight2.wav");
	QCPP_BUILTIN(401226, 1, 18); // precache_sound
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_ogre.qc:70
int MG3_RocketOgre_Sound (float xWhich, int xOwn)
{
	QCPP_ENTERF(8520, 3);
	float r;
	int ternary, ternary_77503;
	// if(self.vr_mg3_mon != MG3_MON_ROCKET_OGRE)
	if (E(G->self)->vr_mg3_mon != G->TRUE_)
	{
		// return xOwn;
		return QRET(xOwn);
	}
	// float r = random() < 0.5;
	r = qbi::random() < 0.5f;
	// if(xWhich == MG3_RO_IDLE_STAND || xWhich == MG3_RO_IDLE_RUN)
	if ((xWhich == G->TRUE_) || (xWhich == G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
	{
		// return r ? "owned/mg3/armagon/idle1.wav" : "owned/mg3/armagon/idle2.wav";
		if (r != 0.0f)
		{
			ternary = QSTR(62993, "owned/mg3/armagon/idle1.wav");
			return QRET(ternary);
		}
		ternary = QSTR(62994, "owned/mg3/armagon/idle2.wav");
		return QRET(ternary);
	}
	// if(xWhich == MG3_RO_IDLE_WALK)
	if (xWhich == G->VR_ATT_DAGGER_)
	{
		// return r ? "owned/mg3/armagon/idle3.wav" : "owned/mg3/armagon/idle4.wav";
		if (r != 0.0f)
		{
			ternary_77503 = QSTR(62995, "owned/mg3/armagon/idle3.wav");
			return QRET(ternary_77503);
		}
		ternary_77503 = QSTR(62996, "owned/mg3/armagon/idle4.wav");
		return QRET(ternary_77503);
	}
	// if(xWhich == MG3_RO_PAIN) { return "owned/mg3/armagon/pain.wav"; }
	if (xWhich == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return QRET(QSTR(62997, "owned/mg3/armagon/pain.wav"));
	}
	// if(xWhich == MG3_RO_DEATH) { return "owned/mg3/armagon/sight2.wav"; }
	if (xWhich == G->AID_LAVA_NAILS_)
	{
		return QRET(QSTR(62999, "owned/mg3/armagon/sight2.wav"));
	}
	// if(xWhich == MG3_RO_SIGHT) { return "owned/mg3/armagon/sight.wav"; }
	if (xWhich == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return QRET(QSTR(62998, "owned/mg3/armagon/sight.wav"));
	}
	// return xOwn;
	return QRET(xOwn);
}

// vr_mg3_ogre.qc:92
float MG3_RocketOgre_Flinches (float xDamage)
{
	QCPP_ENTERF(8521, 3);
	float t1 = F(86367); // (read before written on a path: the VM's slot)
	float t0;
	// return self.vr_mg3_mon != MG3_MON_ROCKET_OGRE || random() * 200 <= xDamage;
	t0 = E(G->self)->vr_mg3_mon != G->TRUE_;
	if (!QI(t0))
	{
		t1 = qbi::random() * 200.0f;
		t1 = t1 <= xDamage;
	}
	return QRET(t0 || t1);
}

// vr_mg3_ogre.qc:97
void MG3_OgreMissileTouch ()
{
	QCPP_ENTERF(8522, 3);
	float damg;
	glm::vec3 v0, v1;
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return; // don't explode on owner
		QCPP_LEAVE(); return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SKY_)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.vr_mg3_close_until > time)
	if (E(G->self)->vr_mg3_close_until > G->time)
	{
		// spawn_touchblood(18);
		qc::spawn_touchblood(18.0f);
		// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
		// T_Damage(other, self, self.owner, 20);
		qc::T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), 20.0f);
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_KNIGHTSPIKE);
		qc::WriteByte(G->cVR_OffHand, G->FL_CLIENT_);
		// WriteVec3(MSG_BROADCAST, self.origin);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// float damg = 40;
	damg = 40.0f;
	// if(other.health)
	if (E(G->other)->health != 0.0f)
	{
		// if(other.classname == "monster_shambler")
		if (QCPP_SEQ(E(G->other)->classname, QSTR(53630, "monster_shambler")))
		{
			// T_Damage(other, self, self.owner, damg * 0.5);
			qc::T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), damg * 0.5f);
			// else if(other.classname == "monster_zombie")
		}
		else if (QCPP_SEQ(E(G->other)->classname, QSTR(53635, "monster_zombie")))
		{
			// T_Damage(other, self, self.owner, damg + 20);
			qc::T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), damg + 20.0f);
			// else
			// T_Damage(other, self, self.owner, damg);
		}
		else
		{
			qc::T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), damg);
			// T_RadiusDamage(self, self.owner, damg, other);
		}
	}
	qc::T_RadiusDamage(G->self, QI(QF(E(G->self)->owner)), damg, G->other);
	// self.origin = self.origin - 8 * normalize(self.velocity);
	v0 = E(G->self)->origin;
	v1 = 8.0f * qbi::normalize(E(G->self)->velocity);
	QSETV3(G->self, fld::origin, 401345, v0 - v1);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// BecomeExplosion();
	qc::BecomeExplosion();
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_ogre.qc:147
void MG3_OgreFireRocket ()
{
	QCPP_ENTERF(8523, 2);
	float offset, t, t1;
	int missile;
	glm::vec3 lead, at, v;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// float offset = self.vr_mg3_volley * 64;
	offset = E(G->self)->vr_mg3_volley * 64.0f;
	// if(random() > 0.5)
	t1 = qbi::random() > 0.5f;
	if (QI(t1))
	{
		// offset = -offset;
		offset = 0.0f - offset;
	}
	// float t = vlen(self.enemy.origin - self.origin) / 1200;
	t = qbi::vlen(E(E(G->self)->enemy)->origin - E(G->self)->origin) / 1200.0f;
	// vector lead = self.enemy.velocity;
	lead = E(E(G->self)->enemy)->velocity;
	// lead_z = 0;
	lead.z = 0.0f;
	// vector at = self.enemy.origin + '0 0 -8' + t * lead;
	at = (E(E(G->self)->enemy)->origin + glm::vec3(0.0f, 0.0f, -8.0f)) + (t * lead);
	// vector v = normalize(at - (self.origin + '0 0 16') + v_right * offset) * 600;
	v = qbi::normalize((at - (E(G->self)->origin + glm::vec3(0.0f, 0.0f, 16.0f))) + (G->v_right * offset)) * 600.0f;
	// self.effects = self.effects | EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 401389, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound(self, CHAN_WEAPON, "weapons/sgun1.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(56737, "weapons/sgun1.wav"), 1.0f, G->TRUE_);
	// entity missile = spawn();
	missile = QBUILTINI(qb::spawn);
	// missile.owner = self;
	QSETI(missile, fld::owner, 401399, G->self);
	// missile.movetype = MOVETYPE_FLYMISSILE;
	QSETF(missile, fld::movetype, 401401, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// missile.solid = SOLID_BBOX;
	QSETF(missile, fld::solid, 401403, G->VR_ATT_DAGGER_);
	// missile.classname = "ogre_missile";
	QSETI(missile, fld::classname, 401405, QSTR(63000, "ogre_missile"));
	// missile.velocity = VR_AimCone_Bend(v, VR_AIM_NARROW); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	QSETV(OFS_RETURN, qc::VR_AimCone_Bend(v, G->TRUE_));
	QSETV3(missile, fld::velocity, 401410, QV(OFS_RETURN));
	// missile.angles = vectoangles(missile.velocity);
	QBUILTIN(qb::vectoangles, E(missile)->velocity);
	QSETV3(missile, fld::angles, 401414, QV(OFS_RETURN));
	// missile.touch = MG3_OgreMissileTouch;
	QSETI(missile, fld::touch, 401416, G->MG3_OgreMissileTouch);
	// missile.vr_mg3_close_until = time + 0.2;
	QSETF(missile, fld::vr_mg3_close_until, 401419, G->time + 0.200000003f);
	// missile.nextthink = time + 5;
	QSETF(missile, fld::nextthink, 401422, G->time + 5.0f);
	// missile.think = SUB_Remove;
	QSETI(missile, fld::think, 401424, G->SUB_Remove);
	// setmodel(missile, "progs/missile.mdl");
	QBUILTIN(qb::setmodel, missile, QSTR(56739, "progs/missile.mdl"));
	// setsize(missile, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(missile, self.origin + v_forward * 8 + '0 0 16');
	QBUILTIN(qb::setorigin, missile, (E(G->self)->origin + (G->v_forward * 8.0f)) + glm::vec3(0.0f, 0.0f, 16.0f));
	// vr_mg3_rockets = vr_mg3_rockets + 1;
	G->vr_mg3_rockets = G->vr_mg3_rockets + 1.0f;
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_ogre.qc:181
float MG3_RocketOgre_Shoot ()
{
	QCPP_ENTERF(8524, 3);
	// if(self.vr_mg3_mon != MG3_MON_ROCKET_OGRE)
	if (E(G->self)->vr_mg3_mon != G->TRUE_)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// MG3_OgreFireRocket();
	qc::MG3_OgreFireRocket();
	// self.vr_mg3_volley = self.vr_mg3_volley + 1;
	QSETF(G->self, fld::vr_mg3_volley, 401449, E(G->self)->vr_mg3_volley + 1.0f);
	// if(self.vr_mg3_volley < 2)
	if (E(G->self)->vr_mg3_volley < 2.0f)
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// self.vr_mg3_volley = 0;
	QSETF(G->self, fld::vr_mg3_volley, 401455, 0.0f);
	// return FALSE;
	return QRET(0.0f);
}

// vr_mg3_ogre.qc:199
float MG3_PositionalHead (int e)
{
	QCPP_ENTERF(8525, 3);
	// if(e.vr_mg3_mon == MG3_MON_ROCKET_OGRE)
	if (E(e)->vr_mg3_mon == G->TRUE_)
	{
		// xHeadForward = 10; xHeadUp = 33; xHeadRadius = 9; // (headfit.py ogre_rocket 28 2 9: 9.4 0 33.5, 9.7)
		G->xHeadForward = 10.0f;
		G->xHeadUp = 33.0f;
		G->xHeadRadius = 9.0f;
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// if(e.vr_mg3_mon == MG3_MON_RANGED_KNIGHT)
	if (E(e)->vr_mg3_mon == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// xHeadForward = 7; xHeadUp = 33; xHeadRadius = 6.5; // (headfit.py rknight 28 0 6: 7.7 -1.1 33.0, 5.9; a helmet)
		G->xHeadForward = 7.0f;
		G->xHeadUp = 33.0f;
		G->xHeadRadius = 6.5f;
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// return FALSE;
	return QRET(0.0f);
}

/*QUAKED monster_ogre_rocket (1 0 0) (-32 -32 -24) (32 32 64) Ambush
Dawn of the Machine: the rocket ogre. 200 health, a chainsaw up close, volleys of two rockets at range. Needs the Dawn
of the Machine data (its model is read from it in place), else it is not there.
*/
// vr_mg3_ogre.qc:218
void monster_ogre_rocket ()
{
	QCPP_ENTERF(8526, 1);
	float t0;
	// if(!VR_Pack_RequireSpawn(MG3_RocketOgre_Available(), "Dawn of the Machine"))
	t0 = qc::VR_Pack_RequireSpawn(qc::MG3_RocketOgre_Available(), QSTR(56928, "Dawn of the Machine"));
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// MG3_RocketOgre_Precache();
	qc::MG3_RocketOgre_Precache();
	// self.vr_mg3_mon = MG3_MON_ROCKET_OGRE;
	QSETF(G->self, fld::vr_mg3_mon, 401481, G->TRUE_);
	// self.classname = "monster_ogre";
	QSETI(G->self, fld::classname, 401483, QSTR(53624, "monster_ogre"));
	// if(!MG_WorldCampaign() && self.spawnflags <= 1)
	if (!qc::MG_WorldCampaign() && E(G->self)->spawnflags <= 1.0f)
	{
		// self.spawnflags = self.spawnflags | OGRE_NORMAL; // (never Honey's random multi-grenade boss: it fires rockets)
		QSETF(G->self, fld::spawnflags, 401494, (float)((int)E(G->self)->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// self.wad = MG3_OGRE_ROCKET_MDL;
	QSETI(G->self, fld::wad, 401496, G->MG3_OGRE_ROCKET_MDL_);
	// monster_ogre_real();
	qc::monster_ogre_real();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_RocketOgre_Available ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_RocketOgre_Available ();
}
void MG3_RocketOgre_Precache ()
{
	float *const qg = qcvm->globals;
	qc::MG3_RocketOgre_Precache ();
	QCPP_DONEG();
}
void MG3_RocketOgre_Sound ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG3_RocketOgre_Sound (F(OFS_PARM0), I(OFS_PARM1));
}
void MG3_RocketOgre_Flinches ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_RocketOgre_Flinches (F(OFS_PARM0));
}
void MG3_OgreMissileTouch ()
{
	float *const qg = qcvm->globals;
	qc::MG3_OgreMissileTouch ();
	QCPP_DONEG();
}
void MG3_OgreFireRocket ()
{
	float *const qg = qcvm->globals;
	qc::MG3_OgreFireRocket ();
	QCPP_DONEG();
}
void MG3_RocketOgre_Shoot ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_RocketOgre_Shoot ();
}
void MG3_PositionalHead ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_PositionalHead (I(OFS_PARM0));
}
void monster_ogre_rocket ()
{
	float *const qg = qcvm->globals;
	qc::monster_ogre_rocket ();
	QCPP_DONEG();
}
} // namespace qct
