// honey_mon_ogre.cpp -- the game code of QuakeC's honey_mon_ogre.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int cnt = 519;
constexpr int angles = 19;
constexpr int classname = 28;
constexpr int spawnflags = 89;
constexpr int target = 90;
constexpr int killtarget = 459;
constexpr int wad = 456;
constexpr int health = 48;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_die = 468;
constexpr int th_melee = 466;
constexpr int th_missile = 465;
constexpr int th_pain = 467;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int owner = 95;
constexpr int alpha = 662;
constexpr int oldorigin = 13;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int trigger_field = 513;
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
} // namespace

namespace qc
{

// honey_mon_ogre.qc:2
void ogre_start ()
{
	QCPP_ENTERF(8390, 4);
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
		QSETF(G->self, fld::cnt, 397858, E(G->self)->cnt - 1.0f);
		// n = spawn();
		n = QBUILTINI(qb::spawn);
		// setorigin(n, self.origin);
		QBUILTIN(qb::setorigin, n, E(G->self)->origin);
		// n.angles = self.angles;
		QSETV3(n, fld::angles, 397866, E(G->self)->angles);
		// n.classname = self.classname;
		QSETI(n, fld::classname, 397869, E(G->self)->classname);
		// n.spawnflags = self.spawnflags;
		QSETF(n, fld::spawnflags, 397872, E(G->self)->spawnflags);
		// n.target = self.target;
		QSETI(n, fld::target, 397875, E(G->self)->target);
		// n.killtarget = self.killtarget;
		QSETI(n, fld::killtarget, 397878, E(G->self)->killtarget);
		// n.wad = self.wad;
		QSETI(n, fld::wad, 397881, E(G->self)->wad);
		// n.health = 200;
		QSETF(n, fld::health, 397883, 200.0f);
		// n.th_stand = ogre_stand1;
		QSETI(n, fld::th_stand, 397885, G->ogre_stand1);
		// n.th_walk = ogre_walk1;
		QSETI(n, fld::th_walk, 397887, G->ogre_walk1);
		// n.th_run = ogre_run1;
		QSETI(n, fld::th_run, 397889, G->ogre_run1);
		// n.th_die = ogre_die;
		QSETI(n, fld::th_die, 397891, G->ogre_die);
		// n.th_melee = ogre_melee;
		QSETI(n, fld::th_melee, 397893, G->ogre_melee);
		// n.th_missile = ogre_nail1;
		QSETI(n, fld::th_missile, 397895, G->ogre_nail1);
		// n.th_pain = ogre_pain;
		QSETI(n, fld::th_pain, 397897, G->ogre_pain);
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
		n = G->self;
		// n.solid = SOLID_SLIDEBOX;
	}
	QSETF(n, fld::solid, 397914, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// n.movetype = MOVETYPE_STEP;
	QSETF(n, fld::movetype, 397916, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(n, n.wad);
	QBUILTIN(qb::setmodel, n, QF(E(n)->wad));
	// setsize(n, VEC_HULL2_MIN, VEC_HULL2_MAX);
	QBUILTIN(qb::setsize, n, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// self = n;
	G->self = n;
	// ogre_spawncrown();
	qc::ogre_spawncrown();
	// teleport_glitter();
	qc::teleport_glitter();
	// walkmonster_start();
	qc::walkmonster_start();
	// };
	QCPP_LEAVE(); return;
}

// honey_mon_ogre.qc:52
float VR_IsHoneyMarksman (int e)
{
	QCPP_ENTERF(8391, 3);
	int t1 = I(86367); // (read before written on a path: the VM's slot)
	int t0;
	// float(entity e) VR_IsHoneyMarksman = { return e.classname == "monster_ogre_marksman" && e.wad == "progs/mogre.mdl"; };
	t0 = QI(QCPP_SEQ(E(e)->classname, QSTR(53665, "monster_ogre_marksman")));
	if (t0)
	{
		t1 = QI(QCPP_SEQ(E(e)->wad, QSTR(62847, "progs/mogre.mdl")));
	}
	return QRET(QF(t0) && QF(t1));
}

// honey_mon_ogre.qc:55
void monster_ogre_marksman ()
{
	QCPP_ENTERF(8392, 1);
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
		QSETI(G->self, fld::wad, 397960, QSTR(55360, "progs/ogre.mdl"));
		// monster_ogre_real();
		qc::monster_ogre_real();
		// return;
		QCPP_LEAVE(); return;
	}
	// self.wad = "progs/mogre.mdl";
	QSETI(G->self, fld::wad, 397964, QSTR(62847, "progs/mogre.mdl"));
	// precache_model("progs/s_light2.spr");
	QBUILTIN(qb::precache_model, QSTR(62848, "progs/s_light2.spr"));
	// monster_ogre_real();
	qc::monster_ogre_real();
	// };
	QCPP_LEAVE(); return;
}

// honey_mon_ogre.qc:79
void ogre_crown_update ()
{
	QCPP_ENTERF(8393, 3);
	float tm, overshoot, t9;
	int t8;
	glm::vec3 ogr_org, ogr_ang, offs;
	// if(self.owner.enemy){     tm = 3;        offs = '4 4 32';    overshoot = 40;}
	if (E(E(G->self)->owner)->enemy)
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
	if (E(E(G->self)->owner)->enemy)
	{
		t8 = QI(E(E(G->self)->owner)->angles.y);
		t9 = 40.0f * qbi::random();
		ogr_ang.y = QF(t8) + (t9 - 20.0f);
		// else                    ogr_ang_y = self.angles_y + ((20 * random()) - 10) + 180;
	}
	else
	{
		t8 = QI(E(G->self)->angles.y);
		t9 = 20.0f * qbi::random();
		ogr_ang.y = (QF(t8) + (t9 - 10.0f)) + 180.0f;
		// ogr_org = self.owner.origin + ogre_crownheight;
	}
	ogr_org = E(E(G->self)->owner)->origin + G->ogre_crownheight;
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
	qc::SUB_CalcMoveSpline_norotate(ogr_org, ogr_ang, tm, overshoot, G->ogre_crown_update);
	// };
	QCPP_LEAVE(); return;
}

// honey_mon_ogre.qc:102
void ogre_spawncrown ()
{
	QCPP_ENTERF(8394, 2);
	float t0;
	int tf;
	// if(!VR_IsHoneyMarksman(self)) return;
	t0 = qc::VR_IsHoneyMarksman(G->self);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(self.trigger_field) return;
	if (E(G->self)->trigger_field)
	{
		QCPP_LEAVE(); return;
	}
	// tf = spawn();
	tf = QBUILTINI(qb::spawn);
	// tf.owner = self;
	QSETI(tf, fld::owner, 398033, G->self);
	// tf.alpha = 0.6;
	QSETF(tf, fld::alpha, 398035, 0.600000024f);
	// tf.movetype = MOVETYPE_NOCLIP;
	QSETF(tf, fld::movetype, 398037, G->FL_CLIENT_);
	// setmodel(tf,"progs/s_light2.spr");
	QBUILTIN(qb::setmodel, tf, QSTR(62848, "progs/s_light2.spr"));
	// setorigin(tf, self.origin);
	QBUILTIN(qb::setorigin, tf, E(G->self)->origin);
	// tf.oldorigin = self.angles;
	QSETV3(tf, fld::oldorigin, 398046, E(G->self)->angles);
	// tf.nextthink = time + 0.2;
	QSETF(tf, fld::nextthink, 398049, G->time + 0.200000003f);
	// tf.think = ogre_crown_update;
	QSETI(tf, fld::think, 398051, G->ogre_crown_update);
	// self.trigger_field = tf;
	QSETI(G->self, fld::trigger_field, 398053, tf);
	// }
	QCPP_LEAVE(); return;
}

// honey_mon_ogre.qc:122
void ogre_crown_die ()
{
	QCPP_ENTERF(8395, 3);
	int tf;
	// tf = self.trigger_field;
	tf = E(G->self)->trigger_field;
	// if(tf == world)
	if (tf == G->world)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_TAREXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, tf.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(tf)->origin);
	// self.trigger_field = world;
	QSETI(G->self, fld::trigger_field, 398069, G->world);
	// remove(tf);
	QBUILTIN(qb::remove, tf);
	// }
	QCPP_LEAVE(); return;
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
