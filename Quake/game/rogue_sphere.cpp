// rogue_sphere.cpp -- the game code of QuakeC's rogue_sphere.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/rogue.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/rogue_sphere.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int sphere_impact = 8142;
constexpr int sphere_remove = 8143;
constexpr int sphere_attack = 8144;
constexpr int sphere_think = 8145;
constexpr int sphere_spawn = 8146;
constexpr int item_sphere = 8147;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm is_denied_vengeance_nl {62670}; // " is denied Vengeance.\n"
constexpr game::StrImm item_sphere {62437}; // "item_sphere"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_sphere_mdl {53448}; // "progs/sphere.mdl"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm sound_sphere_sphere_wav {53449}; // "sound/sphere/sphere.wav"
constexpr game::StrImm sphere_sphere_wav {62672}; // "sphere/sphere.wav"
constexpr game::StrImm vengeance {53700}; // "Vengeance"
constexpr game::StrImm vengeance_sphere {62674}; // "Vengeance Sphere"
constexpr game::StrImm vengeance_sphere_lost_nl {62673}; // "Vengeance Sphere Lost\n"
constexpr game::StrImm you_are_denied_vengeance {62671}; // "You are denied Vengeance"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_sphere.qc:7
void sphere_impact ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sphere_impact);
	glm::vec3 v0, v1;
	// if(other.health)
	if (E (G->other)->health != 0.0f)
	{
		// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
		// T_Damage(other, self, self, 1000);
		qc::T_Damage (G->other, G->self, G->self, 1000.0f);
	}
	// T_RadiusDamage(self, self, 300, other);
	qc::T_RadiusDamage (G->self, G->self, 300.0f, G->other);
	// self.origin = self.origin - 8*normalize(self.velocity);
	v0 = E (G->self)->origin;
	v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
	game::self ().set (&qfields::origin, v0 - v1);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// BecomeExplosion ();
	qc::BecomeExplosion (game::self ());
	// };
}

// rogue_sphere.qc:29
void sphere_remove (Ent self, Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sphere_remove);
	int theSphere;
	// theSphere = find(world, classname, "Vengeance");
	theSphere = bi::find (G->world, fld::classname, qstr::vengeance).ofs ();
	// while(theSphere != world)
	for (;;)
	{
		frame.loop ();
		if (!(theSphere != G->world.ofs ()))
			break;
		// if(theSphere.owner == self)
		if (E (theSphere)->owner == self)
		{
			// bprint(theSphere.owner.netname);
			// bprint(" is denied Vengeance.\n");
			game::bprint (E (E (theSphere)->owner)->netname, qstr::is_denied_vengeance_nl);
			// remove(theSphere);
			bi::remove (Ent (theSphere));
			// theSphere = find(world, classname, "Vengeance");
			theSphere = bi::find (G->world, fld::classname, qstr::vengeance).ofs ();
			// else
			continue;
		}
		// theSphere = find(theSphere, classname, "Vengeance");
		theSphere = bi::find (Ent (theSphere), fld::classname, qstr::vengeance).ofs ();
	}
	// }
	// };
}

// rogue_sphere.qc:51
void sphere_attack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sphere_attack);
	// self.solid = SOLID_TRIGGER;
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	// self.touch = sphere_impact;
	self.set (&qfields::touch, G->sphere_impact);
	// if(self.enemy.health < 1)
	if (E (self->enemy)->health < 1.0f)
	{
		// sprint(self.owner, "You are denied Vengeance");
		qc::sprint (self->owner, qstr::you_are_denied_vengeance);
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// ai_track(self.enemy, 650);
	qc::ai_track (self, self->enemy, 650.0f);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = sphere_attack;
	self.set (&qfields::think, G->sphere_attack);
	// };
}

// rogue_sphere.qc:71
void sphere_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sphere_think);
	// if(self.shieldSoundTime < time)
	if (self->shieldSoundTime < G->time)
	{
		// sound(self, CHAN_VOICE, "sphere/sphere.wav", 1, ATTN_NORM);
		qc::sound (self, qk::CHAN_VOICE, qstr::sphere_sphere_wav, 1.0f, qk::ATTN_NORM);
		// self.shieldSoundTime = time + 4;
		self.set (&qfields::shieldSoundTime, G->time + 4.0f);
	}
	// if(time > self.delay)
	if (G->time > self->delay)
	{
		// VR_ItemUtil_EntDelItem(self.owner, IID_V_SPHERE);
		qc::VR_ItemUtil_EntDelItem (self->owner, qk::IID_V_SPHERE);
		// sprint(self.owner, "Vengeance Sphere Lost\n");
		qc::sprint (self->owner, qstr::vengeance_sphere_lost_nl);
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if(self.owner.health < 1)
	if (E (self->owner)->health < 1.0f)
	{
		// VR_ItemUtil_EntDelItem(self.owner, IID_V_SPHERE);
		qc::VR_ItemUtil_EntDelItem (self->owner, qk::IID_V_SPHERE);
		// if(self.owner.enemy.classname == "player")
		if (QCPP_SEQ (E (E (self->owner)->enemy)->classname, qstr::player))
		{
			// self.enemy = self.owner.enemy;
			self.set (&qfields::enemy, E (self->owner)->enemy);
			// sphere_attack();
			qc::sphere_attack (self);
			// return;
			return;
		}
		// if(self.owner.enemy.owner.classname == "player")
		if (QCPP_SEQ (E (E (E (self->owner)->enemy)->owner)->classname, qstr::player))
		{
			// self.enemy = self.owner.enemy.owner;
			self.set (&qfields::enemy, E (E (self->owner)->enemy)->owner);
			// sphere_attack();
			qc::sphere_attack (self);
			// return;
			return;
		}
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// ai_orbit(self.owner, 16, '0 0 48');
	qc::ai_orbit (self, self->owner, 16.0f, glm::vec3 (0.0f, 0.0f, 48.0f));
	// self.think = sphere_think;
	self.set (&qfields::think, G->sphere_think);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_sphere.qc:117
void sphere_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sphere_spawn);
	int missile;
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.movetype = MOVETYPE_FLYMISSILE;
	Ent (missile).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	// missile.solid = SOLID_NOT;
	Ent (missile).set (&qfields::solid, 0.0f);
	// missile.classname = "Vengeance";
	Ent (missile).set (&qfields::classname, qstr::vengeance);
	// missile.owner = other;
	Ent (missile).set (&qfields::owner, G->other);
	// missile.weapon = 0;
	Ent (missile).set (&qfields::weapon, 0.0f);
	// missile.delay = time + 30;
	Ent (missile).set (&qfields::delay, G->time + 30.0f);
	// setmodel(missile, "progs/sphere.mdl");
	bi::setmodel (Ent (missile), qstr::progs_sphere_mdl);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(missile, self.origin);
	bi::setorigin (Ent (missile), self->origin);
	// missile.avelocity = '40 40 40';
	Ent (missile).set (&qfields::avelocity, glm::vec3 (40.0f, 40.0f, 40.0f));
	// missile.think = sphere_think;
	Ent (missile).set (&qfields::think, G->sphere_think);
	// missile.nextthink = time + 0.1;
	Ent (missile).set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

/*QUAKED item_sphere (0 0 1) (-8 -8 -8) (8 8 8) ?
The Vengeance Sphere. DEATHMATCH ONLY.
*/
// rogue_sphere.qc:140
void item_sphere (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_sphere);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/sphere.mdl", "sound/sphere/sphere.wav", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::progs_sphere_mdl, qstr::sound_sphere_sphere_wav, qstr::empty, qstr::empty),
	                               qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// if(!deathmatch && !vr_spawn_live) // VR: a map's in deathmatch only; the toolgun's anywhere
	if ((!G->deathmatch) && (!G->vr_spawn_live))
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// precache_model("progs/sphere.mdl");
	bi::precache_model (qstr::progs_sphere_mdl);
	// precache_sound("sphere/sphere.wav");
	bi::precache_sound (qstr::sphere_sphere_wav);
	// self.noise = "sphere/sphere.wav";
	self.set (&qfields::noise, qstr::sphere_sphere_wav);
	// self.netname = "Vengeance Sphere";
	self.set (&qfields::netname, qstr::vengeance_sphere);
	// self.classname = "item_sphere";
	self.set (&qfields::classname, qstr::item_sphere);
	// self.handtouch = newitems_touch;
	self.set (&qfields::handtouch, G->newitems_touch);
	// setmodel(self, "progs/sphere.mdl");
	bi::setmodel (self, qstr::progs_sphere_mdl);
	// setsize(self, '-8 -8 -8', '8 8 8');
	bi::setsize (self, glm::vec3 (-8.0f, -8.0f, -8.0f), glm::vec3 (8.0f, 8.0f, 8.0f));
	// self.avelocity = '40 40 40';
	self.set (&qfields::avelocity, glm::vec3 (40.0f, 40.0f, 40.0f));
	// StartItem();
	qc::StartItem (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void sphere_impact ()
{
	float* const qg = qcvm->globals;
	qc::sphere_impact ();
	QCPP_DONEG ();
}
void sphere_remove ()
{
	float* const qg = qcvm->globals;
	qc::sphere_remove (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void sphere_attack ()
{
	float* const qg = qcvm->globals;
	qc::sphere_attack (game::self ());
	QCPP_DONEG ();
}
void sphere_think ()
{
	float* const qg = qcvm->globals;
	qc::sphere_think (game::self ());
	QCPP_DONEG ();
}
void sphere_spawn ()
{
	float* const qg = qcvm->globals;
	qc::sphere_spawn (game::self ());
	QCPP_DONEG ();
}
void item_sphere ()
{
	float* const qg = qcvm->globals;
	qc::item_sphere (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
