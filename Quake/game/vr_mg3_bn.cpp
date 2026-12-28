// vr_mg3_bn.cpp -- the game code of QuakeC's vr_mg3_bn.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "projectile_speeds.h"
#include "decls/vr_mg3.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_bn.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int mg3_burst = 711;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_NoBackpack = 9077;
constexpr int MG3_ShrugsOff = 9078;
constexpr int MG3_NightmarePainRest = 9079;
constexpr int MG3_ShamblerCasts = 9080;
constexpr int MG3_ShalSteer = 9081;
constexpr int MG3_LaserAltTouch = 9082;
constexpr int MG3_EnforcerAltLaser = 9083;
constexpr int MG3_HknightSpikeSpeed = 9084;
constexpr int MG3_WizardExtraSpikes = 9085;
constexpr int MG3_WizardPrecache = 9086;
constexpr int MG3_OgreBurstThink = 9087;
constexpr int MG3_OgreBurst = 9088;
constexpr int MG3_OgreBurstVelocity = 9089;
constexpr int SUB_Remove = 881;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm laser {55220}; // "laser"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm ogre_burst {63131}; // "ogre_burst"
constexpr game::StrImm owned_mg3_progs_w_spike2_mdl {63130}; // "owned/mg3/progs/w_spike2.mdl"
constexpr game::StrImm progs_laser_mdl {55587}; // "progs/laser.mdl"
constexpr game::StrImm progs_w_spike_mdl {53531}; // "progs/w_spike.mdl"
constexpr game::StrImm shal_missile {62028}; // "shal_missile"
constexpr game::StrImm wizspike {55223}; // "wizspike"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg3_bn.qc:40
float MG3_NoBackpack (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_NoBackpack);
	float t0 = qc::MG3_Campaign ();
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
	}
	return t0 && t1;
}

// vr_mg3_bn.qc:43
float MG3_ShrugsOff (float xRange, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ShrugsOff);
	float t0 = qc::MG3_Campaign ();
	float t1 = G->skill > 2.0f;
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qbi::random () * xRange;
		t1 = t1 > damage;
	}
	return t0 && t1;
}

// vr_mg3_bn.qc:46
float MG3_NightmarePainRest (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_NightmarePainRest);
	// (Dawn of the Machine's Chthon, in any campaign: his fits are his phases)
	if (E (e)->mg3_chthon != 0.0f)
	{
		return 0.0f;
	}
	return !qc::MG3_Campaign () ||
	       (QCPP_SNE (E (e)->classname, qstr::monster_zombie) && QCPP_SNE (E (e)->classname, qstr::monster_boss));
}

// vr_mg3_bn.qc:54
float MG3_ShamblerCasts (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ShamblerCasts);
	if (!qc::MG3_Campaign () || (G->skill <= 2.0f))
	{
		return 0.0f;
	}
	float cap = 3.0f + qbi::floor ((qbi::random () * 2.0f) + 0.5f);
	if (qc::MG3_BloodyNightmare () != 0.0f)
	{
		cap = cap - 1.0f;
	}
	self.set (&qfields::count, self->count + 1.0f);
	return self->count > cap;
}

// vr_mg3_bn.qc:69
float MG3_ShalSteer (Ent self, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ShalSteer);
	float ternary;
	if (!QI (qc::MG3_Campaign ()))
	{
		return 0.0f;
	}
	if (G->skill == 3.0f)
	{
		ternary = 285.0f;
	}
	else
	{
		ternary = 250.0f;
	}
	float speed = ternary;
	float maxd = 32.0f;
	float dist = maxd;
	int nearest = G->world.ofs ();
	int cur = bi::find (G->world, fld::classname, qstr::shal_missile).ofs ();
	while (frame.turn () && cur)
	{
		if (cur != self.ofs ())
		{
			float d = qbi::vlen (E (cur)->origin - self->origin);
			if (d < dist)
			{
				dist = d;
				nearest = cur;
			}
		}
		cur = bi::find (Ent (cur), fld::classname, qstr::shal_missile).ofs ();
	}
	dist = dist / maxd;
	dist = 0.25f - ((dist * dist) * 0.25f);
	if (nearest != G->world.ofs ())
	{
		glm::vec3 v0 = dir * (1.0f - dist);
		glm::vec3 v1 = qbi::normalize (self->origin - E (nearest)->origin) * dist;
		dir = v0 + v1;
	}
	self.set (&qfields::velocity, dir * speed);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	return 1.0f;
}

// vr_mg3_bn.qc:98
void MG3_LaserAltTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_LaserAltTouch);
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	glm::vec3 v0 = E (G->self)->origin;
	glm::vec3 v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
	glm::vec3 org = v0 - v1;
	if (E (G->other)->health != 0.0f)
	{
		qc::SpawnBlood (org, E (G->self)->velocity * 0.200000003f, 15.0f);
		// VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_LASER, 0.0f);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), 15.0f);
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_GUNSHOT);
		qc::WriteVec3 (to::everyoneLossy (), org);
	}
	qc::VR_Proj_End ();
	bi::remove (G->self);
}

// vr_mg3_bn.qc:125
void MG3_EnforcerAltLaser (Ent self, glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_EnforcerAltLaser);
	float ternary;
	if (!QI (qc::MG3_BloodyNightmare ()))
	{
		return;
	}
	bi::makevectors (self->angles);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	glm::vec3 vec = qbi::normalize (QV (OFS_RETURN) - self->origin);
	if (self->mg3_altside != 0.0f)
	{
		ternary = 0.0500000007f;
	}
	else
	{
		ternary = -0.0500000007f;
	}
	vec = qbi::normalize (vec + (G->v_right * ternary));
	self.set (&qfields::mg3_altside, 1.0f - self->mg3_altside);
	int m = bi::spawn ().ofs ();
	Ent (m).set (&qfields::owner, self);
	qc::VR_AI_Tag (self, Ent (m));
	Ent (m).set (&qfields::classname, qstr::laser);
	Ent (m).set (&qfields::movetype, qk::MOVETYPE_FLY);
	// (a projectile: it meets corpses, gibs, knocked-down bodies: weapons.qc)
	qc::VR_Proj_Mark (Ent (m));
	Ent (m).set (&qfields::solid, qk::SOLID_BBOX);
	bi::setmodel (Ent (m), qstr::progs_laser_mdl);
	bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (m), org);
	Ent (m).set (&qfields::velocity, vec * projectile::rifleSpeed);
	Ent (m).set (&qfields::angles, bi::vectoangles (E (m)->velocity));
	Ent (m).set (&qfields::nextthink, G->time + 5.0f);
	Ent (m).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (m).set (&qfields::touch, game::Fn (fnum::MG3_LaserAltTouch));
	G->mg3_bn_extra = G->mg3_bn_extra + 1.0f;
}

// vr_mg3_bn.qc:151
float MG3_HknightSpikeSpeed ()
{
	const FnFrame frame (fnum::MG3_HknightSpikeSpeed);
	float ternary;
	if (qc::MG3_BloodyNightmare () != 0.0f)
	{
		ternary = 500.0f;
		return ternary;
	}
	ternary = 300.0f;
	return ternary;
}

// vr_mg3_bn.qc:156
void MG3_WizardExtraSpikes (glm::vec3 vec)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WizardExtraSpikes);
	const Ent self = game::self ();
	if (!QI (qc::MG3_BloodyNightmare ()))
	{
		return;
	}
	float t = qbi::floor ((qbi::random () * 2.0f) + 0.5f);
	while (frame.turn () && (t > 0.0f))
	{
		float offs = 0.0500000007f + (qbi::random () * 0.0500000007f);
		if (qbi::random () > 0.5f)
		{
			offs = 0.0f - offs;
		}
		float offs2 = 0.00999999978f + (qbi::random () * 0.00999999978f);
		if (qbi::random () > 0.5f)
		{
			offs2 = 0.0f - offs2;
		}
		glm::vec3 vec2 = qbi::normalize (((vec * 0.899999976f) + (G->v_right * offs)) + (G->v_up * offs2));
		int m = qc::launch_spike (self->origin, vec2).ofs ();
		Ent (m).set (&qfields::velocity, vec2 * (600.0f - ((5.0f * t) + (qbi::random () * 50.0f))));
		Ent (m).set (&qfields::owner, self->owner);
		Ent (m).set (&qfields::classname, qstr::wizspike);
		bi::setmodel (Ent (m),
		              Str (bi::fileexists (qstr::owned_mg3_progs_w_spike2_mdl) != 0.0f
		                       ? qstr::owned_mg3_progs_w_spike2_mdl.id ()
		                       : qstr::progs_w_spike_mdl.id ()));
		bi::setsize (Ent (m), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		G->mg3_bn_extra = G->mg3_bn_extra + 1.0f;
		t = t + -1.0f;
	}
}

// vr_mg3_bn.qc:180
void MG3_WizardPrecache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WizardPrecache);
	float t0 = qc::MG3_Campaign ();
	if (t0 != 0.0f)
	{
		bi::fileexists (qstr::owned_mg3_progs_w_spike2_mdl);
	}
	if (t0 && F (OFS_RETURN))
	{
		bi::precache_model (qstr::owned_mg3_progs_w_spike2_mdl);
	}
}

// vr_mg3_bn.qc:189
void MG3_OgreBurstThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_OgreBurstThink);
	int ogre = E (G->self)->owner.ofs ();
	if ((E (ogre)->health <= 0.0f) || QCPP_ENOT (E (ogre)->enemy) || (E (ogre)->mg3_burst <= 0.0f))
	{
		bi::remove (G->self);
		return;
	}
	{
		const SelfScope selfScope {Ent (ogre)};
		QSETF (G->self, fld::mg3_burst, 408768, E (G->self)->mg3_burst - 1.0f);
		game::self ().set (&qfields::mg3_bursting, 1.0f);
		// (a friend come in the way: this one not thrown)
		if ((qbi::cvar_hget (G->cvarh_vr_ogre_friendly_care) <= 0.0f) ||
		    QCPP_ENOT (qc::VR_Ogre_FriendInWay (game::self ())))
		{
			qc::OgreFireGrenade (game::self ());
		}
		game::self ().set (&qfields::mg3_bursting, 0.0f);
	}
	G->mg3_bn_extra = G->mg3_bn_extra + 1.0f;
	game::self ().set (&qfields::nextthink, G->time + 0.300000012f);
}

// vr_mg3_bn.qc:211
void MG3_OgreBurst (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_OgreBurst);
	if ((!qc::MG3_BloodyNightmare () || self->mg3_bursting || self->aflag) || qbi::random () <= 0.300000012f)
	{
		return;
	}
	self.set (&qfields::mg3_burst, 2.0f);
	int h = bi::spawn ().ofs ();
	Ent (h).set (&qfields::owner, self);
	Ent (h).set (&qfields::classname, qstr::ogre_burst);
	Ent (h).set (&qfields::think, game::Fn (fnum::MG3_OgreBurstThink));
	Ent (h).set (&qfields::nextthink, G->time + 0.300000012f);
}

// vr_mg3_bn.qc:224
glm::vec3 MG3_OgreBurstVelocity (Ent self, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_OgreBurstVelocity);
	if (!QI (self->mg3_bursting))
	{
		return vel;
	}
	glm::vec3 at = qc::VR_AI_Origin (self, self->enemy);
	float zBoost = at.z - self->origin.z;
	glm::vec3 flat = at - self->origin;
	flat.z = 0.0f;
	if ((zBoost > 30.0f) || (qbi::vlen (flat) > 500.0f))
	{
		vel.z = 300.0f + (qc::crandom () * 50.0f);
	}
	else
	{
		if ((zBoost < -30.0f) || (qbi::vlen (flat) < 100.0f))
		{
			vel.z = 100.0f + (qc::crandom () * 25.0f);
		}
	}
	bi::makevectors (self->angles);
	return vel + ((G->v_right * qc::crandom ()) * 64.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
