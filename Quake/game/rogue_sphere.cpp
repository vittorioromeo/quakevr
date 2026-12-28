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
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int sphere_impact = 8142;
constexpr int sphere_remove = 8143;
constexpr int sphere_attack = 8144;
constexpr int sphere_think = 8145;
constexpr int sphere_spawn = 8146;
constexpr int item_sphere = 8147;
constexpr int newitems_touch = 7929;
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
	if (E (G->other)->health != 0.0f)
	{
		// VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, 0.0f);
		qc::T_Damage (G->other, G->self, G->self, 1000.0f);
	}
	qc::T_RadiusDamage (G->self, G->self, 300.0f, G->other);
	glm::vec3 v0 = E (G->self)->origin;
	glm::vec3 v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
	game::self ().set (&qfields::origin, v0 - v1);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	qc::BecomeExplosion (game::self ());
}

// rogue_sphere.qc:29
void sphere_remove (Ent self, Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sphere_remove);
	int theSphere = bi::find (G->world, fld::classname, qstr::vengeance).ofs ();
	while (frame.turn () && (theSphere != G->world.ofs ()))
	{
		if (E (theSphere)->owner == self)
		{
			game::bprint (E (E (theSphere)->owner)->netname, qstr::is_denied_vengeance_nl);
			bi::remove (Ent (theSphere));
			theSphere = bi::find (G->world, fld::classname, qstr::vengeance).ofs ();
			continue;
		}
		theSphere = bi::find (Ent (theSphere), fld::classname, qstr::vengeance).ofs ();
	}
}

// rogue_sphere.qc:51
void sphere_attack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sphere_attack);
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	self.set (&qfields::touch, game::Fn (fnum::sphere_impact));
	if (E (self->enemy)->health < 1.0f)
	{
		qc::sprint (self->owner, qstr::you_are_denied_vengeance);
		bi::remove (self);
		return;
	}
	qc::ai_track (self, self->enemy, 650.0f);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::sphere_attack));
}

// rogue_sphere.qc:71
void sphere_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sphere_think);
	if (self->shieldSoundTime < G->time)
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::sphere_sphere_wav, 1.0f, qk::ATTN_NORM);
		self.set (&qfields::shieldSoundTime, G->time + 4.0f);
	}
	if (G->time > self->delay)
	{
		qc::VR_ItemUtil_EntDelItem (self->owner, qk::IID_V_SPHERE);
		qc::sprint (self->owner, qstr::vengeance_sphere_lost_nl);
		bi::remove (self);
		return;
	}
	if (E (self->owner)->health < 1.0f)
	{
		qc::VR_ItemUtil_EntDelItem (self->owner, qk::IID_V_SPHERE);
		if (QCPP_SEQ (E (E (self->owner)->enemy)->classname, qstr::player))
		{
			self.set (&qfields::enemy, E (self->owner)->enemy);
			qc::sphere_attack (self);
			return;
		}
		if (QCPP_SEQ (E (E (E (self->owner)->enemy)->owner)->classname, qstr::player))
		{
			self.set (&qfields::enemy, E (E (self->owner)->enemy)->owner);
			qc::sphere_attack (self);
			return;
		}
		bi::remove (self);
		return;
	}
	qc::ai_orbit (self, self->owner, 16.0f, glm::vec3 (0.0f, 0.0f, 48.0f));
	self.set (&qfields::think, game::Fn (fnum::sphere_think));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// rogue_sphere.qc:117
void sphere_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sphere_spawn);
	int missile = bi::spawn ().ofs ();
	Ent (missile).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	Ent (missile).set (&qfields::solid, qk::SOLID_NOT);
	Ent (missile).set (&qfields::classname, qstr::vengeance);
	Ent (missile).set (&qfields::owner, G->other);
	Ent (missile).set (&qfields::weapon, 0.0f);
	Ent (missile).set (&qfields::delay, G->time + 30.0f);
	bi::setmodel (Ent (missile), qstr::progs_sphere_mdl);
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (missile), self->origin);
	Ent (missile).set (&qfields::avelocity, glm::vec3 (40.0f, 40.0f, 40.0f));
	Ent (missile).set (&qfields::think, game::Fn (fnum::sphere_think));
	Ent (missile).set (&qfields::nextthink, G->time + 0.100000001f);
}

/*QUAKED item_sphere (0 0 1) (-8 -8 -8) (8 8 8) ?
The Vengeance Sphere. DEATHMATCH ONLY.
*/
// rogue_sphere.qc:140
void item_sphere (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::item_sphere);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::progs_sphere_mdl, qstr::sound_sphere_sphere_wav, qstr::empty, qstr::empty),
	                                   qstr::rogue)))
	{
		return;
	}
	// VR: a map's in deathmatch only; the toolgun's anywhere
	if ((!G->deathmatch) && (!G->vr_spawn_live))
	{
		bi::remove (self);
		return;
	}
	bi::precache_model (qstr::progs_sphere_mdl);
	bi::precache_sound (qstr::sphere_sphere_wav);
	self.set (&qfields::noise, qstr::sphere_sphere_wav);
	self.set (&qfields::netname, qstr::vengeance_sphere);
	self.set (&qfields::classname, qstr::item_sphere);
	self.set (&qfields::handtouch, game::Fn (fnum::newitems_touch));
	bi::setmodel (self, qstr::progs_sphere_mdl);
	bi::setsize (self, glm::vec3 (-8.0f, -8.0f, -8.0f), glm::vec3 (8.0f, 8.0f, 8.0f));
	self.set (&qfields::avelocity, glm::vec3 (40.0f, 40.0f, 40.0f));
	qc::StartItem (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
