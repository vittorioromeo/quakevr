// honey_mon_ogre.cpp -- the game code of QuakeC's honey_mon_ogre.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
#include "gview/honey_mon_ogre.h"
#include "game_fields.h"
#include "vr_ogrevariants.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ogre_start = 8390;
constexpr int VR_IsHoneyMarksman = 8391;
constexpr int monster_ogre_marksman = 8392;
constexpr int ogre_crown_update = 8393;
constexpr int ogre_spawncrown = 8394;
constexpr int ogre_crown_die = 8395;
constexpr int ogre_stand1 = 5610;
constexpr int ogre_walk1 = 5619;
constexpr int ogre_run1 = 5635;
constexpr int ogre_nail1 = 5671;
constexpr int ogre_pain = 5723;
constexpr int ogre_die = 5749;
constexpr int ogre_melee = 5750;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_ogre_marksman {53665}; // "monster_ogre_marksman"
constexpr game::StrImm progs_mogre_mdl {62847}; // "progs/mogre.mdl"
constexpr game::StrImm progs_ogre_mdl {55360}; // "progs/ogre.mdl"
constexpr game::StrImm progs_s_light2_spr {62848}; // "progs/s_light2.spr"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// honey_mon_ogre.qc:2
void ogre_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_start);
	int n;
	if ((float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE) && (E (G->self)->cnt != 0.0f))
	{
		game::self ().set (&qfields::cnt, E (G->self)->cnt - 1.0f);
		n = bi::spawn ().ofs ();
		bi::setorigin (Ent (n), E (G->self)->origin);
		Ent (n).set (&qfields::angles, E (G->self)->angles);
		Ent (n).set (&qfields::classname, E (G->self)->classname);
		Ent (n).set (&qfields::spawnflags, E (G->self)->spawnflags);
		Ent (n).set (&qfields::target, E (G->self)->target);
		Ent (n).set (&qfields::killtarget, E (G->self)->killtarget);
		Ent (n).set (&qfields::wad, E (G->self)->wad);
		Ent (n).set (&qfields::health, 200.0f);
		Ent (n).set (&qfields::th_stand, game::Fn (fnum::ogre_stand1));
		Ent (n).set (&qfields::th_walk, game::Fn (fnum::ogre_walk1));
		Ent (n).set (&qfields::th_run, game::Fn (fnum::ogre_run1));
		Ent (n).set (&qfields::th_die, game::Fn (fnum::ogre_die));
		Ent (n).set (&qfields::th_melee, game::Fn (fnum::ogre_melee));
		Ent (n).set (&qfields::th_missile, game::Fn (fnum::ogre_nail1));
		Ent (n).set (&qfields::th_pain, game::Fn (fnum::ogre_pain));
		if (E (G->self)->cnt <= -1.0f)
		{
			G->total_monsters = G->total_monsters + 1.0f;
			qc::WriteByte (to::everyone (), qk::SVC_UPDATESTAT);
			qc::WriteByte (to::everyone (), 12.0f);
			qc::WriteLong (to::everyone (), G->total_monsters);
		}
	}
	else
	{
		n = G->self.ofs ();
	}
	Ent (n).set (&qfields::solid, qk::SOLID_SLIDEBOX);
	Ent (n).set (&qfields::movetype, qk::MOVETYPE_STEP);
	bi::setmodel (Ent (n), E (n)->wad);
	bi::setsize (Ent (n), qk::VEC_HULL2_MIN, qk::VEC_HULL2_MAX);
	G->self = Ent (n);
	qc::ogre_spawncrown (game::self ());
	qc::teleport_glitter (game::self ());
	qc::walkmonster_start (game::self ());
}

// honey_mon_ogre.qc:52
float VR_IsHoneyMarksman (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_IsHoneyMarksman);
	// float(entity e) VR_IsHoneyMarksman = { return e.classname == "monster_ogre_marksman" && e.wad == "progs/mogre.mdl"; };
	return QCPP_SEQ (E (e)->classname, qstr::monster_ogre_marksman) && QCPP_SEQ (E (e)->wad, qstr::progs_mogre_mdl);
}

// honey_mon_ogre.qc:55
void monster_ogre_marksman (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_ogre_marksman);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	if (qc::VR_HUM_Replace (armed::ogreMarksman) != 0.0f)
	{
		return; // VR: an armed ogre (vr_agogre: vr_humrepl.cpp)
	}
	float t0 = !qc::MG_WorldCampaign ();
	if (QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_honey_context);
		if (!(t1 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_GameUtil_InHoneyMap ();
		}
		t1 = t1 || F (OFS_RETURN);
	}
	float honeyMap = t0 && t1;
	if ((!honeyMap || !qc::VR_Has (qstr::progs_mogre_mdl)) || !qc::VR_Has (qstr::progs_s_light2_spr))
	{
		self.set (&qfields::wad, qstr::progs_ogre_mdl);
		qc::monster_ogre_real (self);
		return;
	}
	self.set (&qfields::wad, qstr::progs_mogre_mdl);
	bi::precache_model (qstr::progs_s_light2_spr);
	qc::monster_ogre_real (self);
}

// honey_mon_ogre.qc:79
void ogre_crown_update (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_crown_update);
	float tm, overshoot;
	glm::vec3 offs;
	if (E (self->owner)->enemy)
	{
		tm = 3.0f;
		offs = glm::vec3 (4.0f, 4.0f, 32.0f);
		overshoot = 40.0f;
	}
	else
	{
		tm = 8.0f;
		offs = glm::vec3 (32.0f, 32.0f, 16.0f);
		overshoot = 8.0f;
	}
	glm::vec3 ogr_ang = glm::vec3 (0.0f, 0.0f, 0.0f);
	ogr_ang.x = (4.0f * qbi::random ()) - 2.0f;
	if (E (self->owner)->enemy)
	{
		ogr_ang.y = E (self->owner)->angles.y + ((40.0f * qbi::random ()) - 20.0f);
	}
	else
	{
		ogr_ang.y = (self->angles.y + ((20.0f * qbi::random ()) - 10.0f)) + 180.0f;
	}
	glm::vec3 ogr_org = E (self->owner)->origin + qk::ogre_crownheight;
	ogr_org.x = (ogr_org.x + (qbi::random () * offs.x)) - (offs.x / 2.0f);
	ogr_org.y = (ogr_org.y + (qbi::random () * offs.y)) - (offs.y / 2.0f);
	ogr_org.z = ogr_org.z + (qbi::random () * offs.z);
	qc::SUB_CalcMoveSpline_norotate (self, ogr_org, ogr_ang, tm, overshoot, game::Fn (fnum::ogre_crown_update));
}

// honey_mon_ogre.qc:102
void ogre_spawncrown (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_spawncrown);
	if (!QI (qc::VR_IsHoneyMarksman (self)))
	{
		return;
	}
	if (self->trigger_field)
	{
		return;
	}
	int tf = bi::spawn ().ofs ();
	Ent (tf).set (&qfields::owner, self);
	Ent (tf).set (&qfields::alpha, 0.600000024f);
	Ent (tf).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	bi::setmodel (Ent (tf), qstr::progs_s_light2_spr);
	bi::setorigin (Ent (tf), self->origin);
	Ent (tf).set (&qfields::oldorigin, self->angles);
	Ent (tf).set (&qfields::nextthink, G->time + 0.200000003f);
	Ent (tf).set (&qfields::think, game::Fn (fnum::ogre_crown_update));
	self.set (&qfields::trigger_field, Ent (tf));
}

// honey_mon_ogre.qc:122
void ogre_crown_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_crown_die);
	int tf = self->trigger_field.ofs ();
	if (tf == G->world.ofs ())
	{
		return;
	}
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_TAREXPLOSION);
	qc::WriteVec3 (to::everyoneLossy (), E (tf)->origin);
	self.set (&qfields::trigger_field, G->world);
	bi::remove (Ent (tf));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
