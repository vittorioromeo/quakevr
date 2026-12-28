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
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int mg3_burst = 711;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float t0, t1;
	// float(entity e) MG3_NoBackpack = { return MG3_Campaign() && (e.flags & FL_MONSTER); };
	t0 = qc::MG3_Campaign ();
	t1 = t0 != 0.0f;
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
	float t0, t1;
	// float(float xRange, float damage) MG3_ShrugsOff = { return MG3_Campaign() && skill > 2 && random() * xRange > damage; };
	t0 = qc::MG3_Campaign ();
	t1 = G->skill > 2.0f;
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
	float t0;
	int t1 = I (86387); // (read before written on a path: the VM's slot)
	int t2 = I (86388); // (read before written on a path: the VM's slot)
	// if(e.mg3_chthon) return FALSE; // (Dawn of the Machine's Chthon, in any campaign: his fits are his phases)
	if (E (e)->mg3_chthon != 0.0f)
	{
		return 0.0f;
	}
	// return !MG3_Campaign() || (e.classname != "monster_zombie" && e.classname != "monster_boss");
	t0 = !qc::MG3_Campaign ();
	if (!QI (t0))
	{
		t1 = QI (QCPP_SNE (E (e)->classname, qstr::monster_zombie));
		if (t1)
		{
			t2 = QI (QCPP_SNE (E (e)->classname, qstr::monster_boss));
		}
		t1 = QI (QF (t1) && QF (t2));
	}
	return t0 || QF (t1);
}

// vr_mg3_bn.qc:54
float MG3_ShamblerCasts (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ShamblerCasts);
	float cap, t0;
	// if(!MG3_Campaign() || skill <= 2)
	t0 = !qc::MG3_Campaign ();
	if (t0 || (G->skill <= 2.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// float cap = 3 + floor(random() * 2 + 0.5);
	t0 = qbi::random () * 2.0f;
	cap = 3.0f + qbi::floor (t0 + 0.5f);
	// if(MG3_BloodyNightmare())
	t0 = qc::MG3_BloodyNightmare () != 0.0f;
	if (QI (t0))
	{
		// cap = cap - 1;
		cap = cap - 1.0f;
	}
	// self.count = self.count + 1;
	self.set (&qfields::count, self->count + 1.0f);
	// return self.count > cap;
	return self->count > cap;
}

// vr_mg3_bn.qc:69
float MG3_ShalSteer (Ent self, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ShalSteer);
	float speed, ternary, maxd, dist, d, t0;
	int nearest, cur;
	glm::vec3 v0, v1;
	// if(!MG3_Campaign())
	t0 = qc::MG3_Campaign ();
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float speed = skill == 3 ? 285 : 250;
	if (G->skill == 3.0f)
	{
		ternary = 285.0f;
	}
	else
	{
		ternary = 250.0f;
	}
	speed = ternary;
	// float maxd = 32;
	maxd = 32.0f;
	// float dist = maxd;
	dist = maxd;
	// entity nearest = world;
	nearest = G->world.ofs ();
	// entity cur = find(world, classname, "shal_missile");
	cur = bi::find (G->world, fld::classname, qstr::shal_missile).ofs ();
	// while(cur)
	for (;;)
	{
		frame.loop ();
		if (!cur)
			break;
		// if(cur != self)
		if (cur != self.ofs ())
		{
			// float d = vlen(cur.origin - self.origin);
			d = qbi::vlen (E (cur)->origin - self->origin);
			// if(d < dist) { dist = d; nearest = cur; }
			if (d < dist)
			{
				dist = d;
				nearest = cur;
			}
			// cur = find(cur, classname, "shal_missile");
		}
		cur = bi::find (Ent (cur), fld::classname, qstr::shal_missile).ofs ();
	}
	// }
	// dist = dist / maxd;
	dist = dist / maxd;
	// dist = 0.25 - dist * dist * 0.25;
	dist = 0.25f - ((dist * dist) * 0.25f);
	// if(nearest != world)
	if (nearest != G->world.ofs ())
	{
		// dir = dir * (1 - dist) + normalize(self.origin - nearest.origin) * dist;
		v0 = dir * (1.0f - dist);
		v1 = qbi::normalize (self->origin - E (nearest)->origin) * dist;
		dir = v0 + v1;
	}
	// self.velocity = dir * speed;
	self.set (&qfields::velocity, dir * speed);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// return TRUE;
	return 1.0f;
}

// vr_mg3_bn.qc:98
void MG3_LaserAltTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_LaserAltTouch);
	glm::vec3 org, v0, v1;
	// if(other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return;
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
	// vector org = self.origin - 8 * normalize(self.velocity);
	v0 = E (G->self)->origin;
	v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
	org = v0 - v1;
	// if(other.health)
	if (E (G->other)->health != 0.0f)
	{
		// SpawnBlood(org, self.velocity * 0.2, 15);
		qc::SpawnBlood (org, E (G->self)->velocity * 0.200000003f, 15.0f);
		// VR_Proj_Begin(QVR_PROJ_LASER, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_LASER, 0.0f);
		// T_Damage(other, self, self.owner, 15);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), 15.0f);
		// else
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		// WriteByte(MSG_BROADCAST, TE_GUNSHOT);
		qc::WriteByte (to::everyoneLossy (), TE_GUNSHOT);
		// WriteVec3(MSG_BROADCAST, org);
		qc::WriteVec3 (to::everyoneLossy (), org);
		// VR_Proj_End();
	}
	qc::VR_Proj_End ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// vr_mg3_bn.qc:125
void MG3_EnforcerAltLaser (Ent self, glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_EnforcerAltLaser);
	float ternary, t0;
	int m;
	glm::vec3 vec;
	// if(!MG3_BloodyNightmare())
	t0 = qc::MG3_BloodyNightmare ();
	if (!QI (t0))
	{
		// return;
		return;
	}
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// vector vec = normalize(VR_AI_Origin(self.enemy) - self.origin);
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	vec = qbi::normalize (QV (OFS_RETURN) - self->origin);
	// vec = normalize(vec + v_right * (self.mg3_altside ? 0.05 : -0.05));
	if (self->mg3_altside != 0.0f)
	{
		ternary = 0.0500000007f;
	}
	else
	{
		ternary = -0.0500000007f;
	}
	vec = qbi::normalize (vec + (G->v_right * ternary));
	// self.mg3_altside = 1 - self.mg3_altside;
	self.set (&qfields::mg3_altside, 1.0f - self->mg3_altside);
	// entity m = spawn();
	m = bi::spawn ().ofs ();
	// m.owner = self;
	Ent (m).set (&qfields::owner, self);
	// VR_AI_Tag(m);
	qc::VR_AI_Tag (self, Ent (m));
	// m.classname = "laser";
	Ent (m).set (&qfields::classname, qstr::laser);
	// m.movetype = MOVETYPE_FLY;
	Ent (m).set (&qfields::movetype, qk::MOVETYPE_FLY);
	// VR_Proj_Mark(m); // (a projectile: it meets corpses, gibs, knocked-down bodies: weapons.qc)
	qc::VR_Proj_Mark (Ent (m));
	// m.solid = SOLID_BBOX;
	Ent (m).set (&qfields::solid, qk::SOLID_BBOX);
	// setmodel(m, "progs/laser.mdl");
	bi::setmodel (Ent (m), qstr::progs_laser_mdl);
	// setsize(m, '0 0 0', '0 0 0');
	bi::setsize (Ent (m), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(m, org);
	bi::setorigin (Ent (m), org);
	// m.velocity = vec * 600;
	Ent (m).set (&qfields::velocity, vec * projectile::rifleSpeed);
	// m.angles = vectoangles(m.velocity);
	Ent (m).set (&qfields::angles, bi::vectoangles (E (m)->velocity));
	// m.nextthink = time + 5;
	Ent (m).set (&qfields::nextthink, G->time + 5.0f);
	// m.think = SUB_Remove;
	Ent (m).set (&qfields::think, G->SUB_Remove);
	// m.touch = MG3_LaserAltTouch;
	Ent (m).set (&qfields::touch, G->MG3_LaserAltTouch);
	// mg3_bn_extra = mg3_bn_extra + 1;
	G->mg3_bn_extra = G->mg3_bn_extra + 1.0f;
	// };
}

// vr_mg3_bn.qc:151
float MG3_HknightSpikeSpeed ()
{
	const FnFrame frame (fnum::MG3_HknightSpikeSpeed);
	float ternary;
	bool t0;
	// float() MG3_HknightSpikeSpeed = { return MG3_BloodyNightmare() ? 500 : 300; };
	t0 = qc::MG3_BloodyNightmare () != 0.0f;
	if (t0)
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
	float t, offs, offs2, t0, t1;
	int m, ternary;
	glm::vec3 vec2, v0;
	// if(!MG3_BloodyNightmare())
	t0 = qc::MG3_BloodyNightmare ();
	if (!QI (t0))
	{
		// return;
		return;
	}
	// float t = floor(random() * 2 + 0.5);
	t0 = qbi::random () * 2.0f;
	t = qbi::floor (t0 + 0.5f);
	// while(t > 0)
	for (;;)
	{
		frame.loop ();
		if (!(t > 0.0f))
			break;
		// float offs = 0.05 + random() * 0.05;
		t0 = qbi::random () * 0.0500000007f;
		offs = 0.0500000007f + t0;
		// if(random() > 0.5) offs = -offs;
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			offs = 0.0f - offs;
		}
		// float offs2 = 0.01 + random() * 0.01;
		t0 = qbi::random () * 0.00999999978f;
		offs2 = 0.00999999978f + t0;
		// if(random() > 0.5) offs2 = -offs2;
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			offs2 = 0.0f - offs2;
		}
		// vector vec2 = normalize(vec * 0.9 + v_right * offs + v_up * offs2);
		v0 = (vec * 0.899999976f) + (G->v_right * offs);
		vec2 = qbi::normalize (v0 + (G->v_up * offs2));
		// entity m = launch_spike(self.origin, vec2);
		m = qc::launch_spike (self->origin, vec2).ofs ();
		// m.velocity = vec2 * (600 - (5 * t + random() * 50));
		t0 = 5.0f * t;
		t1 = qbi::random () * 50.0f;
		v0 = vec2 * (600.0f - (t0 + t1));
		Ent (m).set (&qfields::velocity, v0);
		// m.owner = self.owner;
		Ent (m).set (&qfields::owner, self->owner);
		// m.classname = "wizspike";
		Ent (m).set (&qfields::classname, qstr::wizspike);
		// setmodel(m, fileexists("owned/mg3/progs/w_spike2.mdl") ? "owned/mg3/progs/w_spike2.mdl" : "progs/w_spike.mdl");
		t0 = bi::fileexists (qstr::owned_mg3_progs_w_spike2_mdl) != 0.0f;
		if (QI (t0))
		{
			ternary = qstr::owned_mg3_progs_w_spike2_mdl.id ();
		}
		else
		{
			ternary = qstr::progs_w_spike_mdl.id ();
		}
		bi::setmodel (Ent (m), Str (ternary));
		// setsize(m, VEC_ORIGIN, VEC_ORIGIN);
		bi::setsize (Ent (m), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		// mg3_bn_extra = mg3_bn_extra + 1;
		G->mg3_bn_extra = G->mg3_bn_extra + 1.0f;
		// t--;
		t = t + -1.0f;
	}
	// }
	// };
}

// vr_mg3_bn.qc:180
void MG3_WizardPrecache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WizardPrecache);
	float t0;
	// if(MG3_Campaign() && fileexists("owned/mg3/progs/w_spike2.mdl"))
	t0 = qc::MG3_Campaign ();
	if (t0 != 0.0f)
	{
		bi::fileexists (qstr::owned_mg3_progs_w_spike2_mdl);
	}
	if (t0 && F (OFS_RETURN))
	{
		// precache_model("owned/mg3/progs/w_spike2.mdl");
		bi::precache_model (qstr::owned_mg3_progs_w_spike2_mdl);
	}
	// };
}

// vr_mg3_bn.qc:189
void MG3_OgreBurstThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_OgreBurstThink);
	float t0;
	int t1 = I (86387); // (read before written on a path: the VM's slot)
	int ogre;
	// entity ogre = self.owner;
	ogre = E (G->self)->owner.ofs ();
	// if(ogre.health <= 0 || !ogre.enemy || ogre.mg3_burst <= 0)
	t0 = E (ogre)->health <= 0.0f;
	if (!QI (t0))
	{
		t1 = QI (QCPP_ENOT (E (ogre)->enemy));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (ogre)->mg3_burst <= 0.0f);
	}
	if (t0 || QF (t1))
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// entity oldself = self;
	// self = ogre;
	{
		const SelfScope selfScope {Ent (ogre)};
		// self.mg3_burst = self.mg3_burst - 1;
		t1 = QCPP_ADDRESS (G->self, fld::mg3_burst, 408768);
		QCPP_STOREP (t1, QI (E (G->self)->mg3_burst - 1.0f));
		// self.mg3_bursting = TRUE;
		game::self ().set (&qfields::mg3_bursting, 1.0f);
		// if(cvar_hget(cvarh_vr_ogre_friendly_care) <= 0 || !VR_Ogre_FriendInWay()) // (a friend come in the way: this one not thrown)
		t0 = qbi::cvar_hget (G->cvarh_vr_ogre_friendly_care) <= 0.0f;
		if (!QI (t0))
		{
			t1 = QI (QCPP_ENOT (qc::VR_Ogre_FriendInWay (game::self ())));
		}
		if (t0 || QF (t1))
		{
			// OgreFireGrenade();
			qc::OgreFireGrenade (game::self ());
		}
		// self.mg3_bursting = FALSE;
		game::self ().set (&qfields::mg3_bursting, 0.0f);
		// self = oldself;
	}
	// mg3_bn_extra = mg3_bn_extra + 1;
	G->mg3_bn_extra = G->mg3_bn_extra + 1.0f;
	// self.nextthink = time + 0.3;
	game::self ().set (&qfields::nextthink, G->time + 0.300000012f);
	// };
}

// vr_mg3_bn.qc:211
void MG3_OgreBurst (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_OgreBurst);
	float t0, t1;
	int h;
	// if(!MG3_BloodyNightmare() || self.mg3_bursting || self.aflag || random() <= 0.3)
	t0 = !qc::MG3_BloodyNightmare ();
	t0 = t0 || self->mg3_bursting;
	t1 = self->aflag;
	if ((t0 || t1) || qbi::random () <= 0.300000012f)
	{
		// return;
		return;
	}
	// self.mg3_burst = 2;
	self.set (&qfields::mg3_burst, 2.0f);
	// entity h = spawn();
	h = bi::spawn ().ofs ();
	// h.owner = self;
	Ent (h).set (&qfields::owner, self);
	// h.classname = "ogre_burst";
	Ent (h).set (&qfields::classname, qstr::ogre_burst);
	// h.think = MG3_OgreBurstThink;
	Ent (h).set (&qfields::think, G->MG3_OgreBurstThink);
	// h.nextthink = time + 0.3;
	Ent (h).set (&qfields::nextthink, G->time + 0.300000012f);
	// };
}

// vr_mg3_bn.qc:224
glm::vec3 MG3_OgreBurstVelocity (Ent self, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_OgreBurstVelocity);
	float t3 = F (86387); // (read before written on a path: the VM's slot)
	float zBoost, t0;
	glm::vec3 at, flat;
	// if(!self.mg3_bursting)
	if (!QI (self->mg3_bursting))
	{
		// return vel;
		return vel;
	}
	// vector at = VR_AI_Origin(self.enemy);
	at = qc::VR_AI_Origin (self, self->enemy);
	// float zBoost = at_z - self.origin_z;
	zBoost = at.z - self->origin.z;
	// vector flat = at - self.origin;
	flat = at - self->origin;
	// flat_z = 0;
	flat.z = 0.0f;
	// if(zBoost > 30 || vlen(flat) > 500)
	t0 = zBoost > 30.0f;
	if (!QI (t0))
	{
		t3 = qbi::vlen (flat) > 500.0f;
	}
	if (t0 || t3)
	{
		// vel_z = 300 + crandom() * 50;
		t0 = qc::crandom () * 50.0f;
		vel.z = 300.0f + t0;
		// else if(zBoost < -30 || vlen(flat) < 100)
	}
	else
	{
		t0 = zBoost < -30.0f;
		if (!QI (t0))
		{
			t3 = qbi::vlen (flat) < 100.0f;
		}
		if (t0 || t3)
		{
			// vel_z = 100 + crandom() * 25;
			t0 = qc::crandom () * 25.0f;
			vel.z = 100.0f + t0;
		}
		// makevectors(self.angles);
	}
	bi::makevectors (self->angles);
	// return vel + v_right * crandom() * 64;
	F (OFS_RETURN) = qc::crandom ();
	return vel + ((G->v_right * F (OFS_RETURN)) * 64.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_NoBackpack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_NoBackpack (Ent (I (OFS_PARM0)));
}
void MG3_ShrugsOff ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_ShrugsOff (F (OFS_PARM0), F (OFS_PARM1));
}
void MG3_NightmarePainRest ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_NightmarePainRest (Ent (I (OFS_PARM0)));
}
void MG3_ShamblerCasts ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_ShamblerCasts (game::self ());
}
void MG3_ShalSteer ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_ShalSteer (game::self (), QV (OFS_PARM0));
}
void MG3_LaserAltTouch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_LaserAltTouch ();
	QCPP_DONEG ();
}
void MG3_EnforcerAltLaser ()
{
	float* const qg = qcvm->globals;
	qc::MG3_EnforcerAltLaser (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void MG3_HknightSpikeSpeed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_HknightSpikeSpeed ();
}
void MG3_WizardExtraSpikes ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WizardExtraSpikes (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void MG3_WizardPrecache ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WizardPrecache ();
	QCPP_DONEG ();
}
void MG3_OgreBurstThink ()
{
	float* const qg = qcvm->globals;
	qc::MG3_OgreBurstThink ();
	QCPP_DONEG ();
}
void MG3_OgreBurst ()
{
	float* const qg = qcvm->globals;
	qc::MG3_OgreBurst (game::self ());
	QCPP_DONEG ();
}
void MG3_OgreBurstVelocity ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::MG3_OgreBurstVelocity (game::self (), QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
} // namespace qct
