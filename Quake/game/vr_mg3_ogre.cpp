// vr_mg3_ogre.cpp -- the game code of QuakeC's vr_mg3_ogre.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg3.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_ogre.h"
#include "game_fields.h"
#include "vr_ogrevariants.h"
#include "game_ent.h"
#include "vr_to.h"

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
constexpr int MG3_RocketOgre_Available = 8518;
constexpr int MG3_RocketOgre_Precache = 8519;
constexpr int MG3_RocketOgre_Sound = 8520;
constexpr int MG3_RocketOgre_Flinches = 8521;
constexpr int MG3_OgreMissileTouch = 8522;
constexpr int MG3_OgreFireRocket = 8523;
constexpr int MG3_RocketOgre_Shoot = 8524;
constexpr int MG3_PositionalHead = 8525;
constexpr int monster_ogre_rocket = 8526;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dawn_of_the_machine {56928}; // "Dawn of the Machine"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm ogre_missile {63000}; // "ogre_missile"
constexpr game::StrImm owned_mg3_armagon_idle1_wav {62993}; // "owned/mg3/armagon/idle1.wav"
constexpr game::StrImm owned_mg3_armagon_idle2_wav {62994}; // "owned/mg3/armagon/idle2.wav"
constexpr game::StrImm owned_mg3_armagon_idle3_wav {62995}; // "owned/mg3/armagon/idle3.wav"
constexpr game::StrImm owned_mg3_armagon_idle4_wav {62996}; // "owned/mg3/armagon/idle4.wav"
constexpr game::StrImm owned_mg3_armagon_pain_wav {62997}; // "owned/mg3/armagon/pain.wav"
constexpr game::StrImm owned_mg3_armagon_sight2_wav {62999}; // "owned/mg3/armagon/sight2.wav"
constexpr game::StrImm owned_mg3_armagon_sight_wav {62998}; // "owned/mg3/armagon/sight.wav"
constexpr game::StrImm progs_missile_mdl {56739}; // "progs/missile.mdl"
constexpr game::StrImm weapons_sgun1_wav {56737}; // "weapons/sgun1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg3_ogre.qc:52
float MG3_RocketOgre_Available ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_RocketOgre_Available);
	// float() MG3_RocketOgre_Available = { return fileexists(MG3_OGRE_ROCKET_MDL); };
	return bi::fileexists (game::Str (G->MG3_OGRE_ROCKET_MDL_));
}

// vr_mg3_ogre.qc:55
void MG3_RocketOgre_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_RocketOgre_Precache);
	// precache_model(MG3_OGRE_ROCKET_MDL);
	bi::precache_model (game::Str (G->MG3_OGRE_ROCKET_MDL_));
	// precache_model("progs/missile.mdl");
	bi::precache_model (qstr::progs_missile_mdl);
	// precache_sound("weapons/sgun1.wav");
	bi::precache_sound (qstr::weapons_sgun1_wav);
	// precache_sound("owned/mg3/armagon/idle1.wav");
	bi::precache_sound (qstr::owned_mg3_armagon_idle1_wav);
	// precache_sound("owned/mg3/armagon/idle2.wav");
	bi::precache_sound (qstr::owned_mg3_armagon_idle2_wav);
	// precache_sound("owned/mg3/armagon/idle3.wav");
	bi::precache_sound (qstr::owned_mg3_armagon_idle3_wav);
	// precache_sound("owned/mg3/armagon/idle4.wav");
	bi::precache_sound (qstr::owned_mg3_armagon_idle4_wav);
	// precache_sound("owned/mg3/armagon/pain.wav");
	bi::precache_sound (qstr::owned_mg3_armagon_pain_wav);
	// precache_sound("owned/mg3/armagon/sight.wav");
	bi::precache_sound (qstr::owned_mg3_armagon_sight_wav);
	// precache_sound("owned/mg3/armagon/sight2.wav");
	bi::precache_sound (qstr::owned_mg3_armagon_sight2_wav);
	// };
}

// vr_mg3_ogre.qc:70
game::Str MG3_RocketOgre_Sound (Ent self, float xWhich, game::Str xOwn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_RocketOgre_Sound);
	float r;
	int ternary, ternary_77503;
	// if(self.vr_mg3_mon != MG3_MON_ROCKET_OGRE)
	if (self->vr_mg3_mon != qk::MG3_MON_ROCKET_OGRE)
	{
		// return xOwn;
		return xOwn;
	}
	// float r = random() < 0.5;
	r = qbi::random () < 0.5f;
	// if(xWhich == MG3_RO_IDLE_STAND || xWhich == MG3_RO_IDLE_RUN)
	if ((xWhich == qk::MG3_RO_IDLE_STAND) || (xWhich == G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
	{
		// return r ? "owned/mg3/armagon/idle1.wav" : "owned/mg3/armagon/idle2.wav";
		if (r != 0.0f)
		{
			ternary = qstr::owned_mg3_armagon_idle1_wav.id ();
			return game::Str (ternary);
		}
		ternary = qstr::owned_mg3_armagon_idle2_wav.id ();
		return game::Str (ternary);
	}
	// if(xWhich == MG3_RO_IDLE_WALK)
	if (xWhich == qk::MG3_RO_IDLE_WALK)
	{
		// return r ? "owned/mg3/armagon/idle3.wav" : "owned/mg3/armagon/idle4.wav";
		if (r != 0.0f)
		{
			ternary_77503 = qstr::owned_mg3_armagon_idle3_wav.id ();
			return game::Str (ternary_77503);
		}
		ternary_77503 = qstr::owned_mg3_armagon_idle4_wav.id ();
		return game::Str (ternary_77503);
	}
	// if(xWhich == MG3_RO_PAIN) { return "owned/mg3/armagon/pain.wav"; }
	if (xWhich == qk::MG3_RO_PAIN)
	{
		return qstr::owned_mg3_armagon_pain_wav;
	}
	// if(xWhich == MG3_RO_DEATH) { return "owned/mg3/armagon/sight2.wav"; }
	if (xWhich == qk::MG3_RO_DEATH)
	{
		return qstr::owned_mg3_armagon_sight2_wav;
	}
	// if(xWhich == MG3_RO_SIGHT) { return "owned/mg3/armagon/sight.wav"; }
	if (xWhich == qk::MG3_RO_SIGHT)
	{
		return qstr::owned_mg3_armagon_sight_wav;
	}
	// return xOwn;
	return xOwn;
}

// vr_mg3_ogre.qc:92
float MG3_RocketOgre_Flinches (Ent self, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_RocketOgre_Flinches);
	float t1 = F (86367); // (read before written on a path: the VM's slot)
	float t0;
	// return self.vr_mg3_mon != MG3_MON_ROCKET_OGRE || random() * 200 <= xDamage;
	t0 = self->vr_mg3_mon != qk::MG3_MON_ROCKET_OGRE;
	if (!QI (t0))
	{
		t1 = qbi::random () * 200.0f;
		t1 = t1 <= xDamage;
	}
	return t0 || t1;
}

// vr_mg3_ogre.qc:97
void MG3_OgreMissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_OgreMissileTouch);
	float damg;
	glm::vec3 v0, v1;
	// if(other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return; // don't explode on owner
		return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if(self.vr_mg3_close_until > time)
	if (E (G->self)->vr_mg3_close_until > G->time)
	{
		// spawn_touchblood(18);
		qc::spawn_touchblood (game::self (), 18.0f);
		// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
		// T_Damage(other, self, self.owner, 20);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), 20.0f);
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		// WriteByte(MSG_BROADCAST, TE_KNIGHTSPIKE);
		qc::WriteByte (to::everyoneLossy (), TE_KNIGHTSPIKE);
		// WriteVec3(MSG_BROADCAST, self.origin);
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// float damg = 40;
	damg = 40.0f;
	// if(other.health)
	if (E (G->other)->health != 0.0f)
	{
		// if(other.classname == "monster_shambler")
		if (QCPP_SEQ (E (G->other)->classname, qstr::monster_shambler))
		{
			// T_Damage(other, self, self.owner, damg * 0.5);
			qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), damg * 0.5f);
			// else if(other.classname == "monster_zombie")
		}
		else if (QCPP_SEQ (E (G->other)->classname, qstr::monster_zombie))
		{
			// T_Damage(other, self, self.owner, damg + 20);
			qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), damg + 20.0f);
			// else
			// T_Damage(other, self, self.owner, damg);
		}
		else
		{
			qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), damg);
			// T_RadiusDamage(self, self.owner, damg, other);
		}
	}
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), damg, G->other);
	// self.origin = self.origin - 8 * normalize(self.velocity);
	v0 = E (G->self)->origin;
	v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
	game::self ().set (&qfields::origin, v0 - v1);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// BecomeExplosion();
	qc::BecomeExplosion (game::self ());
	// };
}

// vr_mg3_ogre.qc:147
void MG3_OgreFireRocket (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_OgreFireRocket);
	float offset, t, t1;
	int missile;
	glm::vec3 lead, at, v;
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// float offset = self.vr_mg3_volley * 64;
	offset = self->vr_mg3_volley * 64.0f;
	// if(random() > 0.5)
	t1 = qbi::random () > 0.5f;
	if (QI (t1))
	{
		// offset = -offset;
		offset = 0.0f - offset;
	}
	// float t = vlen(self.enemy.origin - self.origin) / 1200;
	t = qbi::vlen (E (self->enemy)->origin - self->origin) / 1200.0f;
	// vector lead = self.enemy.velocity;
	lead = E (self->enemy)->velocity;
	// lead_z = 0;
	lead.z = 0.0f;
	// vector at = self.enemy.origin + '0 0 -8' + t * lead;
	at = (E (self->enemy)->origin + glm::vec3 (0.0f, 0.0f, -8.0f)) + (t * lead);
	// vector v = normalize(at - (self.origin + '0 0 16') + v_right * offset) * 600;
	v = qbi::normalize ((at - (self->origin + glm::vec3 (0.0f, 0.0f, 16.0f))) + (G->v_right * offset)) * 600.0f;
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	// sound(self, CHAN_WEAPON, "weapons/sgun1.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sgun1_wav, 1.0f, qk::ATTN_NORM);
	// entity missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, self);
	// missile.movetype = MOVETYPE_FLYMISSILE;
	Ent (missile).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, qk::SOLID_BBOX);
	// missile.classname = "ogre_missile";
	Ent (missile).set (&qfields::classname, qstr::ogre_missile);
	// missile.velocity = VR_AimCone_Bend(v, VR_AIM_NARROW); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	Ent (missile).set (&qfields::velocity, qc::VR_AimCone_Bend (self, v, qk::VR_AIM_NARROW));
	// missile.angles = vectoangles(missile.velocity);
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	// missile.touch = MG3_OgreMissileTouch;
	Ent (missile).set (&qfields::touch, G->MG3_OgreMissileTouch);
	// missile.vr_mg3_close_until = time + 0.2;
	Ent (missile).set (&qfields::vr_mg3_close_until, G->time + 0.200000003f);
	// missile.nextthink = time + 5;
	Ent (missile).set (&qfields::nextthink, G->time + 5.0f);
	// missile.think = SUB_Remove;
	Ent (missile).set (&qfields::think, G->SUB_Remove);
	// setmodel(missile, "progs/missile.mdl");
	bi::setmodel (Ent (missile), qstr::progs_missile_mdl);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(missile, self.origin + v_forward * 8 + '0 0 16');
	bi::setorigin (Ent (missile), (self->origin + (G->v_forward * 8.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f));
	// vr_mg3_rockets = vr_mg3_rockets + 1;
	G->vr_mg3_rockets = G->vr_mg3_rockets + 1.0f;
	// };
}

// vr_mg3_ogre.qc:181
float MG3_RocketOgre_Shoot (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_RocketOgre_Shoot);
	// if(self.vr_mg3_mon != MG3_MON_ROCKET_OGRE)
	if (self->vr_mg3_mon != qk::MG3_MON_ROCKET_OGRE)
	{
		// return FALSE;
		return 0.0f;
	}
	// MG3_OgreFireRocket();
	qc::MG3_OgreFireRocket (self);
	// self.vr_mg3_volley = self.vr_mg3_volley + 1;
	self.set (&qfields::vr_mg3_volley, self->vr_mg3_volley + 1.0f);
	// if(self.vr_mg3_volley < 2)
	if (self->vr_mg3_volley < 2.0f)
	{
		// return TRUE;
		return 1.0f;
	}
	// self.vr_mg3_volley = 0;
	self.set (&qfields::vr_mg3_volley, 0.0f);
	// return FALSE;
	return 0.0f;
}

// vr_mg3_ogre.qc:199
float MG3_PositionalHead (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_PositionalHead);
	// if(e.vr_mg3_mon == MG3_MON_ROCKET_OGRE)
	if (E (e)->vr_mg3_mon == qk::MG3_MON_ROCKET_OGRE && E (e)->vr_ag == 0.0f) // (an armed one's model is id's ogre's)
	{
		// xHeadForward = 10; xHeadUp = 33; xHeadRadius = 9; // (headfit.py ogre_rocket 28 2 9: 9.4 0 33.5, 9.7)
		G->xHeadForward = 10.0f;
		G->xHeadUp = 33.0f;
		G->xHeadRadius = 9.0f;
		// return TRUE;
		return 1.0f;
	}
	// if(e.vr_mg3_mon == MG3_MON_RANGED_KNIGHT)
	if (E (e)->vr_mg3_mon == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// xHeadForward = 7; xHeadUp = 33; xHeadRadius = 6.5; // (headfit.py rknight 28 0 6: 7.7 -1.1 33.0, 5.9; a helmet)
		G->xHeadForward = 7.0f;
		G->xHeadUp = 33.0f;
		G->xHeadRadius = 6.5f;
		// return TRUE;
		return 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

/*QUAKED monster_ogre_rocket (1 0 0) (-32 -32 -24) (32 32 64) Ambush
Dawn of the Machine: the rocket ogre. 200 health, a chainsaw up close, volleys of two rockets at range. Needs the Dawn
of the Machine data (its model is read from it in place), else it is not there.
*/
// vr_mg3_ogre.qc:218
void monster_ogre_rocket (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_ogre_rocket);
	float t0;
	// if(!VR_Pack_RequireSpawn(MG3_RocketOgre_Available(), "Dawn of the Machine"))
	t0 = qc::VR_Pack_RequireSpawn (self, qc::MG3_RocketOgre_Available (), qstr::dawn_of_the_machine);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// MG3_RocketOgre_Precache();
	qc::MG3_RocketOgre_Precache ();
	// self.vr_mg3_mon = MG3_MON_ROCKET_OGRE;
	self.set (&qfields::vr_mg3_mon, qk::MG3_MON_ROCKET_OGRE);
	// self.classname = "monster_ogre";
	self.set (&qfields::classname, qstr::monster_ogre);
	// if(!MG_WorldCampaign() && self.spawnflags <= 1)
	if (!qc::MG_WorldCampaign () && self->spawnflags <= 1.0f)
	{
		// self.spawnflags = self.spawnflags | OGRE_NORMAL; // (never Honey's random multi-grenade boss: it fires rockets)
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::OGRE_NORMAL));
	}
	if (qc::VR_HUM_Replace (armed::ogreRocket) != 0.0f)
	{
		return; // VR: an armed ogre with a rocket launcher (vr_agogre: vr_humrepl.cpp)
	}
	// self.wad = MG3_OGRE_ROCKET_MDL;
	self.set (&qfields::wad, game::Str (G->MG3_OGRE_ROCKET_MDL_));
	// monster_ogre_real();
	qc::monster_ogre_real (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_RocketOgre_Available ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_RocketOgre_Available ();
}
void MG3_RocketOgre_Precache ()
{
	float* const qg = qcvm->globals;
	qc::MG3_RocketOgre_Precache ();
	QCPP_DONEG ();
}
void MG3_RocketOgre_Sound ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG3_RocketOgre_Sound (game::self (), F (OFS_PARM0), game::Str (I (OFS_PARM1))).id ();
}
void MG3_RocketOgre_Flinches ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_RocketOgre_Flinches (game::self (), F (OFS_PARM0));
}
void MG3_OgreMissileTouch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_OgreMissileTouch ();
	QCPP_DONEG ();
}
void MG3_OgreFireRocket ()
{
	float* const qg = qcvm->globals;
	qc::MG3_OgreFireRocket (game::self ());
	QCPP_DONEG ();
}
void MG3_RocketOgre_Shoot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_RocketOgre_Shoot (game::self ());
}
void MG3_PositionalHead ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_PositionalHead (Ent (I (OFS_PARM0)));
}
void monster_ogre_rocket ()
{
	float* const qg = qcvm->globals;
	qc::monster_ogre_rocket (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
