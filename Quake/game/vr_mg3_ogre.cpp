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
constexpr int SUB_Remove = 881;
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
	bi::precache_model (qstr::progs_missile_mdl);
	bi::precache_sound (qstr::weapons_sgun1_wav);
	bi::precache_sound (qstr::owned_mg3_armagon_idle1_wav);
	bi::precache_sound (qstr::owned_mg3_armagon_idle2_wav);
	bi::precache_sound (qstr::owned_mg3_armagon_idle3_wav);
	bi::precache_sound (qstr::owned_mg3_armagon_idle4_wav);
	bi::precache_sound (qstr::owned_mg3_armagon_pain_wav);
	bi::precache_sound (qstr::owned_mg3_armagon_sight_wav);
	bi::precache_sound (qstr::owned_mg3_armagon_sight2_wav);
}

// vr_mg3_ogre.qc:70
game::Str MG3_RocketOgre_Sound (Ent self, float xWhich, game::Str xOwn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_RocketOgre_Sound);
	int ternary, ternary_77503;
	if (self->vr_mg3_mon != qk::MG3_MON_ROCKET_OGRE)
	{
		return xOwn;
	}
	float r = qbi::random () < 0.5f;
	if ((xWhich == qk::MG3_RO_IDLE_STAND) || (xWhich == qk::MG3_RO_IDLE_RUN))
	{
		if (r != 0.0f)
		{
			ternary = qstr::owned_mg3_armagon_idle1_wav.id ();
			return game::Str (ternary);
		}
		ternary = qstr::owned_mg3_armagon_idle2_wav.id ();
		return game::Str (ternary);
	}
	if (xWhich == qk::MG3_RO_IDLE_WALK)
	{
		if (r != 0.0f)
		{
			ternary_77503 = qstr::owned_mg3_armagon_idle3_wav.id ();
			return game::Str (ternary_77503);
		}
		ternary_77503 = qstr::owned_mg3_armagon_idle4_wav.id ();
		return game::Str (ternary_77503);
	}
	if (xWhich == qk::MG3_RO_PAIN)
	{
		return qstr::owned_mg3_armagon_pain_wav;
	}
	if (xWhich == qk::MG3_RO_DEATH)
	{
		return qstr::owned_mg3_armagon_sight2_wav;
	}
	if (xWhich == qk::MG3_RO_SIGHT)
	{
		return qstr::owned_mg3_armagon_sight_wav;
	}
	return xOwn;
}

// vr_mg3_ogre.qc:92
float MG3_RocketOgre_Flinches (Ent self, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_RocketOgre_Flinches);
	float t1 = F (86367); // (read before written on a path: the VM's slot)
	float t0 = self->vr_mg3_mon != qk::MG3_MON_ROCKET_OGRE;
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
	if (G->other == E (G->self)->owner)
	{
		// don't explode on owner
		return;
	}
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	if (E (G->self)->vr_mg3_close_until > G->time)
	{
		qc::spawn_touchblood (game::self (), 18.0f);
		// VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, 0.0f);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), 20.0f);
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_KNIGHTSPIKE);
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
		bi::remove (G->self);
		return;
	}
	float damg = 40.0f;
	if (E (G->other)->health != 0.0f)
	{
		if (QCPP_SEQ (E (G->other)->classname, qstr::monster_shambler))
		{
			qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), damg * 0.5f);
		}
		else if (QCPP_SEQ (E (G->other)->classname, qstr::monster_zombie))
		{
			qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), damg + 20.0f);
		}
		else
		{
			qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), damg);
		}
	}
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), damg, G->other);
	glm::vec3 v0 = E (G->self)->origin;
	glm::vec3 v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
	game::self ().set (&qfields::origin, v0 - v1);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	qc::BecomeExplosion (game::self ());
}

// vr_mg3_ogre.qc:147
void MG3_OgreFireRocket (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_OgreFireRocket);
	bi::makevectors (self->angles);
	float offset = self->vr_mg3_volley * 64.0f;
	if (qbi::random () > 0.5f)
	{
		offset = 0.0f - offset;
	}
	float t = qbi::vlen (E (self->enemy)->origin - self->origin) / 1200.0f;
	glm::vec3 lead = E (self->enemy)->velocity;
	lead.z = 0.0f;
	glm::vec3 at = (E (self->enemy)->origin + glm::vec3 (0.0f, 0.0f, -8.0f)) + (t * lead);
	glm::vec3 v = qbi::normalize ((at - (self->origin + glm::vec3 (0.0f, 0.0f, 16.0f))) + (G->v_right * offset)) * 600.0f;
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sgun1_wav, 1.0f, qk::ATTN_NORM);
	int missile = bi::spawn ().ofs ();
	Ent (missile).set (&qfields::owner, self);
	Ent (missile).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	Ent (missile).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (missile).set (&qfields::classname, qstr::ogre_missile);
	// QVR: bent to its facing's aim cone (vr_aimcone.qc)
	Ent (missile).set (&qfields::velocity, qc::VR_AimCone_Bend (self, v, qk::VR_AIM_NARROW));
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	Ent (missile).set (&qfields::touch, game::Fn (fnum::MG3_OgreMissileTouch));
	Ent (missile).set (&qfields::vr_mg3_close_until, G->time + 0.200000003f);
	Ent (missile).set (&qfields::nextthink, G->time + 5.0f);
	Ent (missile).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	bi::setmodel (Ent (missile), qstr::progs_missile_mdl);
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (missile), (self->origin + (G->v_forward * 8.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f));
	G->vr_mg3_rockets = G->vr_mg3_rockets + 1.0f;
}

// vr_mg3_ogre.qc:181
float MG3_RocketOgre_Shoot (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_RocketOgre_Shoot);
	if (self->vr_mg3_mon != qk::MG3_MON_ROCKET_OGRE)
	{
		return 0.0f;
	}
	qc::MG3_OgreFireRocket (self);
	self.set (&qfields::vr_mg3_volley, self->vr_mg3_volley + 1.0f);
	if (self->vr_mg3_volley < 2.0f)
	{
		return 1.0f;
	}
	self.set (&qfields::vr_mg3_volley, 0.0f);
	return 0.0f;
}

// vr_mg3_ogre.qc:199
float MG3_PositionalHead (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_PositionalHead);
	if (E (e)->vr_mg3_mon == qk::MG3_MON_ROCKET_OGRE && E (e)->vr_ag == 0.0f) // (an armed one's model is id's ogre's)
	{
		// (headfit.py ogre_rocket 28 2 9: 9.4 0 33.5, 9.7)
		G->xHeadForward = 10.0f;
		G->xHeadUp = 33.0f;
		G->xHeadRadius = 9.0f;
		return 1.0f;
	}
	if (E (e)->vr_mg3_mon == qk::MG3_MON_RANGED_KNIGHT)
	{
		// (headfit.py rknight 28 0 6: 7.7 -1.1 33.0, 5.9; a helmet)
		G->xHeadForward = 7.0f;
		G->xHeadUp = 33.0f;
		G->xHeadRadius = 6.5f;
		return 1.0f;
	}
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
	if (!QI (qc::VR_Pack_RequireSpawn (self, qc::MG3_RocketOgre_Available (), qstr::dawn_of_the_machine)))
	{
		return;
	}
	qc::MG3_RocketOgre_Precache ();
	self.set (&qfields::vr_mg3_mon, qk::MG3_MON_ROCKET_OGRE);
	self.set (&qfields::classname, qstr::monster_ogre);
	if (!qc::MG_WorldCampaign () && self->spawnflags <= 1.0f)
	{
		// (never Honey's random multi-grenade boss: it fires rockets)
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::OGRE_NORMAL));
	}
	if (qc::VR_HUM_Replace (armed::ogreRocket) != 0.0f)
	{
		return; // VR: an armed ogre with a rocket launcher (vr_agogre: vr_humrepl.cpp)
	}
	// self.wad = MG3_OGRE_ROCKET_MDL;
	self.set (&qfields::wad, game::Str (G->MG3_OGRE_ROCKET_MDL_));
	qc::monster_ogre_real (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
