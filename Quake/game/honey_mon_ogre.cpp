// honey_mon_ogre.cpp -- the game code of QuakeC's honey_mon_ogre.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
#include "gview/honey_mon_ogre.h"
#include "game_fields.h"
#include "game_ent.h"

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
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int precache_model = 19;
constexpr int WriteVec3 = 273;
constexpr int remove = 14;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ogre_start = 8390;
constexpr int VR_IsHoneyMarksman = 8391;
constexpr int monster_ogre_marksman = 8392;
constexpr int ogre_crown_update = 8393;
constexpr int ogre_spawncrown = 8394;
constexpr int ogre_crown_die = 8395;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// honey_mon_ogre.qc:2
void ogre_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_start, 4);
	float t0, t1;
	int n;
	// if(self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE && self.cnt != 0)
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->cnt != 0.0f;
	}
	if (t0 && t1)
	{
		// self.cnt = self.cnt - 1;
		game::self ().set (&qfields::cnt, E(G->self)->cnt - 1.0f);
		// n = spawn();
		n = QBUILTINI(qb::spawn);
		// setorigin(n, self.origin);
		QBUILTIN(qb::setorigin, n, E(G->self)->origin);
		// n.angles = self.angles;
		Ent (n).set (&qfields::angles, E(G->self)->angles);
		// n.classname = self.classname;
		Ent (n).set (&qfields::classname, E(G->self)->classname);
		// n.spawnflags = self.spawnflags;
		Ent (n).set (&qfields::spawnflags, E(G->self)->spawnflags);
		// n.target = self.target;
		Ent (n).set (&qfields::target, E(G->self)->target);
		// n.killtarget = self.killtarget;
		Ent (n).set (&qfields::killtarget, E(G->self)->killtarget);
		// n.wad = self.wad;
		Ent (n).set (&qfields::wad, E(G->self)->wad);
		// n.health = 200;
		Ent (n).set (&qfields::health, 200.0f);
		// n.th_stand = ogre_stand1;
		Ent (n).set (&qfields::th_stand, G->ogre_stand1);
		// n.th_walk = ogre_walk1;
		Ent (n).set (&qfields::th_walk, G->ogre_walk1);
		// n.th_run = ogre_run1;
		Ent (n).set (&qfields::th_run, G->ogre_run1);
		// n.th_die = ogre_die;
		Ent (n).set (&qfields::th_die, G->ogre_die);
		// n.th_melee = ogre_melee;
		Ent (n).set (&qfields::th_melee, G->ogre_melee);
		// n.th_missile = ogre_nail1;
		Ent (n).set (&qfields::th_missile, G->ogre_nail1);
		// n.th_pain = ogre_pain;
		Ent (n).set (&qfields::th_pain, G->ogre_pain);
		// if(self.cnt <= -1){
		if (E(G->self)->cnt <= -1.0f)
		{
			// total_monsters = total_monsters + 1;
			G->total_monsters = G->total_monsters + 1.0f;
			// WriteByte(MSG_ALL, SVC_UPDATESTAT);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// WriteByte(MSG_ALL, 12);
			qc::WriteByte(G->VR_ATT_DAGGER_, 12.0f);
			// WriteLong (MSG_ALL, total_monsters);
			qc::WriteLong(G->VR_ATT_DAGGER_, G->total_monsters);
		}
		// }else{
		// n = self;
	}
	else
	{
		n = G->self.ofs ();
		// n.solid = SOLID_SLIDEBOX;
	}
	Ent (n).set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// n.movetype = MOVETYPE_STEP;
	Ent (n).set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(n, n.wad);
	QBUILTIN(qb::setmodel, n, E(n)->wad.bits ());
	// setsize(n, VEC_HULL2_MIN, VEC_HULL2_MAX);
	QBUILTIN(qb::setsize, n, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// self = n;
	G->self = Ent (n);
	// ogre_spawncrown();
	qc::ogre_spawncrown();
	// teleport_glitter();
	qc::teleport_glitter();
	// walkmonster_start();
	qc::walkmonster_start();
	// };
}

// honey_mon_ogre.qc:52
float VR_IsHoneyMarksman (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_IsHoneyMarksman, 3);
	int t1 = I(86367); // (read before written on a path: the VM's slot)
	int t0;
	// float(entity e) VR_IsHoneyMarksman = { return e.classname == "monster_ogre_marksman" && e.wad == "progs/mogre.mdl"; };
	t0 = QI(QCPP_SEQ(E(e)->classname, QSTR(53665, "monster_ogre_marksman")));
	if (t0)
	{
		t1 = QI(QCPP_SEQ(E(e)->wad, QSTR(62847, "progs/mogre.mdl")));
	}
	return QF(t0) && QF(t1);
}

// honey_mon_ogre.qc:55
void monster_ogre_marksman ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_ogre_marksman, 1);
	const Ent self = game::self ();
	float t1 = F(77501); // (read before written on a path: the VM's slot)
	float honeyMap, t0;
	// float honeyMap = !MG_WorldCampaign() && (cvar_hget(cvarh_vr_honey_context) || VR_GameUtil_InHoneyMap());
	t0 = !qc::MG_WorldCampaign();
	if (QI(t0))
	{
		t1 = qbi::cvar_hget(G->cvarh_vr_honey_context);
		if (!(t1 != 0.0f))
		{
			F(OFS_RETURN) = qc::VR_GameUtil_InHoneyMap();
		}
		t1 = t1 || F(OFS_RETURN);
	}
	honeyMap = t0 && t1;
	// if(!honeyMap || !VR_Has("progs/mogre.mdl") || !VR_Has("progs/s_light2.spr"))
	t0 = !honeyMap;
	if (!QI(t0))
	{
		t1 = !qc::VR_Has(QSTR(62847, "progs/mogre.mdl"));
	}
	if ((t0 || t1) || !qc::VR_Has(QSTR(62848, "progs/s_light2.spr")))
	{
		// self.wad = "progs/ogre.mdl";
		self.set (&qfields::wad, game::Str (QSTR(55360, "progs/ogre.mdl")));
		// monster_ogre_real();
		qc::monster_ogre_real();
		// return;
		return;
	}
	// self.wad = "progs/mogre.mdl";
	self.set (&qfields::wad, game::Str (QSTR(62847, "progs/mogre.mdl")));
	// precache_model("progs/s_light2.spr");
	QBUILTIN(qb::precache_model, QSTR(62848, "progs/s_light2.spr"));
	// monster_ogre_real();
	qc::monster_ogre_real();
	// };
}

// honey_mon_ogre.qc:79
void ogre_crown_update ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_crown_update, 3);
	const Ent self = game::self ();
	float tm, overshoot, t9;
	int t8;
	glm::vec3 ogr_org, ogr_ang, offs;
	// if(self.owner.enemy){     tm = 3;        offs = '4 4 32';    overshoot = 40;}
	if (E(self->owner)->enemy)
	{
		tm = 3.0f;
		offs = glm::vec3(4.0f, 4.0f, 32.0f);
		overshoot = 40.0f;
		// else                {    tm = 8;        offs = '32 32 16';    overshoot = 8;}
	}
	else
	{
		tm = 8.0f;
		offs = glm::vec3(32.0f, 32.0f, 16.0f);
		overshoot = 8.0f;
		// ogr_ang = '0 0 0';
	}
	ogr_ang = glm::vec3(0.0f, 0.0f, 0.0f);
	// ogr_ang_x = (4 * random()) - 2;
	t8 = QI(4.0f * qbi::random());
	ogr_ang.x = QF(t8) - 2.0f;
	// if(self.owner.enemy)    ogr_ang_y = self.owner.angles_y + ((40 * random()) - 20);
	if (E(self->owner)->enemy)
	{
		t8 = QI(E(self->owner)->angles.y);
		t9 = 40.0f * qbi::random();
		ogr_ang.y = QF(t8) + (t9 - 20.0f);
		// else                    ogr_ang_y = self.angles_y + ((20 * random()) - 10) + 180;
	}
	else
	{
		t8 = QI(self->angles.y);
		t9 = 20.0f * qbi::random();
		ogr_ang.y = (QF(t8) + (t9 - 10.0f)) + 180.0f;
		// ogr_org = self.owner.origin + ogre_crownheight;
	}
	ogr_org = E(self->owner)->origin + G->ogre_crownheight;
	// ogr_org_x = ogr_org_x + (random() * offs_x) - (offs_x / 2);
	t8 = QI(qbi::random() * offs.x);
	ogr_org.x = (ogr_org.x + QF(t8)) - (offs.x / 2.0f);
	// ogr_org_y = ogr_org_y + (random() * offs_y) - (offs_y / 2);
	t8 = QI(qbi::random() * offs.y);
	ogr_org.y = (ogr_org.y + QF(t8)) - (offs.y / 2.0f);
	// ogr_org_z = ogr_org_z + (random() * offs_z);
	t8 = QI(qbi::random() * offs.z);
	ogr_org.z = ogr_org.z + QF(t8);
	// SUB_CalcMoveSpline_norotate(ogr_org, ogr_ang, tm, overshoot, ogre_crown_update);
	qc::SUB_CalcMoveSpline_norotate(ogr_org, ogr_ang, tm, overshoot, G->ogre_crown_update.num ());
	// };
}

// honey_mon_ogre.qc:102
void ogre_spawncrown ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_spawncrown, 2);
	const Ent self = game::self ();
	float t0;
	int tf;
	// if(!VR_IsHoneyMarksman(self)) return;
	t0 = qc::VR_IsHoneyMarksman(G->self.ofs ());
	if (!QI(t0))
	{
		return;
	}
	// if(self.trigger_field) return;
	if (self->trigger_field)
	{
		return;
	}
	// tf = spawn();
	tf = QBUILTINI(qb::spawn);
	// tf.owner = self;
	Ent (tf).set (&qfields::owner, G->self);
	// tf.alpha = 0.6;
	Ent (tf).set (&qfields::alpha, 0.600000024f);
	// tf.movetype = MOVETYPE_NOCLIP;
	Ent (tf).set (&qfields::movetype, G->FL_CLIENT_);
	// setmodel(tf,"progs/s_light2.spr");
	QBUILTIN(qb::setmodel, tf, QSTR(62848, "progs/s_light2.spr"));
	// setorigin(tf, self.origin);
	QBUILTIN(qb::setorigin, tf, self->origin);
	// tf.oldorigin = self.angles;
	Ent (tf).set (&qfields::oldorigin, self->angles);
	// tf.nextthink = time + 0.2;
	Ent (tf).set (&qfields::nextthink, G->time + 0.200000003f);
	// tf.think = ogre_crown_update;
	Ent (tf).set (&qfields::think, G->ogre_crown_update);
	// self.trigger_field = tf;
	self.set (&qfields::trigger_field, Ent (tf));
	// }
}

// honey_mon_ogre.qc:122
void ogre_crown_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ogre_crown_die, 3);
	const Ent self = game::self ();
	int tf;
	// tf = self.trigger_field;
	tf = self->trigger_field.ofs ();
	// if(tf == world)
	if (tf == G->world.ofs ())
	{
		// return;
		return;
	}
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_TAREXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, tf.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(tf)->origin);
	// self.trigger_field = world;
	self.set (&qfields::trigger_field, G->world);
	// remove(tf);
	QBUILTIN(qb::remove, tf);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ogre_start ()
{
	float *const qg = qcvm->globals;
	qc::ogre_start ();
	QCPP_DONEG();
}
void VR_IsHoneyMarksman ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_IsHoneyMarksman (I(OFS_PARM0));
}
void monster_ogre_marksman ()
{
	float *const qg = qcvm->globals;
	qc::monster_ogre_marksman ();
	QCPP_DONEG();
}
void ogre_crown_update ()
{
	float *const qg = qcvm->globals;
	qc::ogre_crown_update ();
	QCPP_DONEG();
}
void ogre_spawncrown ()
{
	float *const qg = qcvm->globals;
	qc::ogre_spawncrown ();
	QCPP_DONEG();
}
void ogre_crown_die ()
{
	float *const qg = qcvm->globals;
	qc::ogre_crown_die ();
	QCPP_DONEG();
}
} // namespace qct
