// vr_quoth.cpp -- the game code of QuakeC's vr_quoth.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/ad.h"
#include "decls/ad_client.h"
#include "decls/ad_misc.h"
#include "decls/ad_mon_dguardquoth.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int owner = 95;
constexpr int use = 43;
constexpr int target = 90;
constexpr int ad_target2 = 3220;
constexpr int killtarget = 459;
constexpr int ad_killtarget2 = 4382;
constexpr int ad_target4 = 3222;
constexpr int ad_target3 = 3221;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int mangle = 497;
constexpr int model = 29;
constexpr int mdl = 496;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int angles = 19;
constexpr int spawnflags = 89;
constexpr int enemy = 75;
constexpr int cnt = 519;
constexpr int count = 527;
constexpr int wait = 511;
constexpr int spawnclassname = 2750;
constexpr int noise = 101;
constexpr int style = 461;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int sprintf = 65;
constexpr int strzone = 66;
constexpr int find = 17;
constexpr int nextent = 41;
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int setsize = 5;
constexpr int setorigin = 3;
} // namespace qb
} // namespace

namespace qc
{

// vr_quoth.qc:19
void VR_Quoth_AliasUse ()
{
	QCPP_ENTERF(24693, 3);
	int oself;
	// if (!self.owner.use)
	if (!E(E(G->self)->owner)->use)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// oself = self;
	oself = G->self;
	// self = self.owner;
	G->self = E(G->self)->owner;
	// self.use();
	QCALLD(E(G->self)->use);
	// self = oself;
	G->self = oself;
	// };
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:30
void VR_Quoth_Alias (int e, int name)
{
	QCPP_ENTERF(24694, 2);
	int a;
	// if (name == "")
	if (QCPP_SEQ(name, QSTR(53425, "")))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// a = spawn();
	a = QBUILTINI(qb::spawn);
	// a.classname = "vr_quoth_alias";
	QSETI(a, fld::classname, 837647, QSTR(76465, "vr_quoth_alias"));
	// a.targetname = name;
	QSETI(a, fld::targetname, 837649, name);
	// a.owner = e;
	QSETI(a, fld::owner, 837651, e);
	// a.use = VR_Quoth_AliasUse;
	QSETI(a, fld::use, 837653, G->VR_Quoth_AliasUse);
	// };
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:48
void VR_Quoth_RelayUse ()
{
	QCPP_ENTERF(24695, 1);
	// void() VR_Quoth_RelayUse = { ad_SUB_UseTargets(); };
	QCPP_CALL(837656, 0, qct::ad_SUB_UseTargets);
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:51
int VR_Quoth_Relay (int first, int second)
{
	QCPP_ENTERF(24696, 2);
	int r;
	// vr_quoth_relays = vr_quoth_relays + 1;
	G->vr_quoth_relays = G->vr_quoth_relays + 1.0f;
	// r = spawn();
	r = QBUILTINI(qb::spawn);
	// r.classname = "vr_quoth_relay";
	QSETI(r, fld::classname, 837661, QSTR(76466, "vr_quoth_relay"));
	// r.targetname = strzone(sprintf("vr_quoth_relay%g", vr_quoth_relays));
	QBUILTIN(qb::strzone, QBUILTINF(qb::sprintf, QSTR(76467, "vr_quoth_relay%g"), G->vr_quoth_relays));
	QSETI(r, fld::targetname, 837668, I(OFS_RETURN));
	// r.target = first;
	QSETI(r, fld::target, 837670, first);
	// r.ad_target2 = second;
	QSETI(r, fld::ad_target2, 837672, second);
	// r.use = VR_Quoth_RelayUse;
	QSETI(r, fld::use, 837674, G->VR_Quoth_RelayUse);
	// return r.targetname;
	return QRET(E(r)->targetname);
}

// vr_quoth.qc:64
void VR_Quoth_MoreTargets (int e)
{
	QCPP_ENTERF(24697, 4);
	int last;
	// last = e.ad_target3;
	last = E(e)->ad_target3;
	// if (e.ad_target4 != "")
	if (QI(QCPP_SNE(E(e)->ad_target4, QSTR(53425, ""))))
	{
		// last = VR_Quoth_Relay(e.ad_target3, e.ad_target4);
		last = qc::VR_Quoth_Relay(QI(QF(E(e)->ad_target3)), QI(QF(E(e)->ad_target4)));
	}
	// e.ad_target2 = VR_Quoth_Relay(e.ad_target2, last);
	I(OFS_RETURN) = qc::VR_Quoth_Relay(QI(QF(E(e)->ad_target2)), last);
	QSETI(e, fld::ad_target2, 837689, I(OFS_RETURN));
	// find(world, targetname, e.ad_target2).killtarget = e.ad_killtarget2;
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(e)->ad_target2));
	QSETI(I(OFS_RETURN), fld::killtarget, 837696, E(e)->ad_killtarget2);
	// e.ad_target3 = e.ad_target4 = e.ad_killtarget2 = "";
	QSETI(e, fld::ad_killtarget2, 837698, QSTR(53425, ""));
	QSETI(e, fld::ad_target4, 837700, QSTR(53425, ""));
	QSETI(e, fld::ad_target3, 837702, QSTR(53425, ""));
	// };
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:82
float VR_Quoth_KellInCorridor (int e)
{
	QCPP_ENTERF(24698, 3);
	float t1 = F(88024); // (read before written on a path: the VM's slot)
	float t0;
	// return e.origin_x > -159 && e.origin_x < 223 && e.origin_y > -1169 && e.origin_y < -745 && e.origin_z > 600 &&
	t0 = E(e)->origin.x > -159.0f;
	if (QI(t0))
	{
		t1 = E(e)->origin.x < 223.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(e)->origin.y > -1169.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(e)->origin.y < -745.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(e)->origin.z > 600.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// e.origin_z < 800;
		t1 = E(e)->origin.z < 800.0f;
	}
	return QRET(t0 && t1);
}

// vr_quoth.qc:88
float VR_Quoth_KellDoorsShut (int name, float southOnly)
{
	QCPP_ENTERF(24699, 4);
	float t1 = F(88024); // (read before written on a path: the VM's slot)
	float t2 = F(88025); // (read before written on a path: the VM's slot)
	int d, t0;
	// for (d = find(world, targetname, name); d; d = find(d, targetname, name))
	d = QBUILTINI(qb::find, G->world, fld::targetname, name);
	for (;;)
	{
		QCPP_LOOP(1);
		if (!d) break;
		// if (d.classname == "func_door" && (!southOnly || d.absmax_y < -700) && (vlen(d.origin - d.pos1) > 1 || d.velocity != '0 0 0'))
		t0 = QI(QCPP_SEQ(E(d)->classname, QSTR(56900, "func_door")));
		if (t0)
		{
			t1 = !southOnly;
			if (!QI(t1))
			{
				t2 = E(d)->absmax.y < -700.0f;
			}
			t1 = t1 || t2;
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = qbi::vlen(E(d)->origin - E(d)->pos1) > 1.0f;
			if (!QI(t1))
			{
				t2 = qvne(E(d)->velocity, glm::vec3(0.0f, 0.0f, 0.0f));
			}
			t1 = t1 || t2;
		}
		if (QF(t0) && t1)
		{
			// return FALSE;
			return QRET(0.0f);
		}
		d = QBUILTINI(qb::find, d, fld::targetname, name);
	}
	// return TRUE;
	return QRET(G->TRUE_);
}

// vr_quoth.qc:97
void VR_Quoth_KellThink ()
{
	QCPP_ENTERF(24700, 8);
	float t0;
	int e, p, t1;
	// local entity e, p = world;
	p = G->world;
	// self.nextthink = time + 1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 837765);
	QCPP_STOREP(t1, QI(G->time + 1.0f));
	// for (e = VR_Player(); e; e = VR_NextPlayer(e))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if (e.health > 0 && VR_Quoth_KellInCorridor(e))
		t0 = E(e)->health > 0.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_Quoth_KellInCorridor(e);
		}
		if (t0 && F(OFS_RETURN))
		{
			// p = e;
			p = e;
		}
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53483, "player"));
	}
	// for (e = nextent(world); e && p; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(QF(e) && QF(p))) break;
		// if ((e.flags & FL_MONSTER) && e.health > 0 && VR_Quoth_KellInCorridor(e))
		t0 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI(E(e)->health > 0.0f);
		}
		t0 = t0 && QF(t1);
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_Quoth_KellInCorridor(e);
		}
		if (t0 && F(OFS_RETURN))
		{
			// p = world;
			p = G->world;
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// if (!p || !VR_Quoth_KellDoorsShut("topdoors", FALSE) || !VR_Quoth_KellDoorsShut("exitlock", TRUE))
	t0 = QCPP_ENOT(p);
	if (!QI(t0))
	{
		t1 = QI(!qc::VR_Quoth_KellDoorsShut(QSTR(76471, "topdoors"), G->cVR_OffHand));
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(!qc::VR_Quoth_KellDoorsShut(QSTR(76472, "exitlock"), G->TRUE_));
	}
	if (t0 || QF(t1))
	{
		// vr_quoth_kell_trapped = 0;
		G->vr_quoth_kell_trapped = 0.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_quoth_kell_trapped = vr_quoth_kell_trapped + 1;
	G->vr_quoth_kell_trapped = G->vr_quoth_kell_trapped + 1.0f;
	// if (vr_quoth_kell_trapped < 10)
	if (G->vr_quoth_kell_trapped < 10.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// dprint("quoth: kellbase1's corridor: shut in, the top doors opened again\n");
	QBUILTIN(qb::dprint, QSTR(76473, "quoth: kellbase1's corridor: shut in, the top doors opened a..."));
	// activator = p;
	G->activator = p;
	// self.target = "topdoors";
	QSETI(G->self, fld::target, 837832, QSTR(76471, "topdoors"));
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:125
void VR_Quoth_Frame ()
{
	QCPP_ENTERF(24701, 2);
	float t0;
	int t1 = I(88024); // (read before written on a path: the VM's slot)
	int e;
	// if (vr_quoth_aliased)
	if (G->vr_quoth_aliased != 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// vr_quoth_aliased = 1;
	G->vr_quoth_aliased = 1.0f;
	// if (mapname == "kellbase1" && find(world, targetname, "topdoors") && find(world, targetname, "exitlock"))
	t0 = QCPP_SEQ(G->mapname, QSTR(76474, "kellbase1"));
	if (QI(t0))
	{
		QBUILTIN(qb::find, G->world, fld::targetname, QSTR(76471, "topdoors"));
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		QBUILTIN(qb::find, G->world, fld::targetname, QSTR(76472, "exitlock"));
	}
	if (t0 && F(OFS_RETURN))
	{
		// e = spawn();
		e = QBUILTINI(qb::spawn);
		// e.classname = "vr_quoth_kellguard";
		QSETI(e, fld::classname, 837858, QSTR(76475, "vr_quoth_kellguard"));
		// e.think = VR_Quoth_KellThink;
		QSETI(e, fld::think, 837860, G->VR_Quoth_KellThink);
		// e.nextthink = time + 1;
		t1 = QCPP_ADDRESS(e, fld::nextthink, 837863);
		QCPP_STOREP(t1, QI(G->time + 1.0f));
	}
	// for (e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if (e.classname != "vr_quoth_alias" && e.classname != "vr_quoth_relay")
		t0 = QCPP_SNE(E(e)->classname, QSTR(76465, "vr_quoth_alias"));
		if (QI(t0))
		{
			t1 = QI(QCPP_SNE(E(e)->classname, QSTR(76466, "vr_quoth_relay")));
		}
		if (t0 && QF(t1))
		{
			// VR_Quoth_Alias(e, e.targetname2);
			qc::VR_Quoth_Alias(e, QI(QF(E(e)->targetname2)));
			// VR_Quoth_Alias(e, e.targetname3);
			qc::VR_Quoth_Alias(e, QI(QF(E(e)->targetname3)));
			// if (e.ad_target3 != "" || e.ad_target4 != "" || e.ad_killtarget2 != "")
			t0 = QCPP_SNE(E(e)->ad_target3, QSTR(53425, ""));
			if (!QI(t0))
			{
				t1 = QI(QCPP_SNE(E(e)->ad_target4, QSTR(53425, "")));
			}
			t0 = t0 || QF(t1);
			if (!QI(t0))
			{
				t1 = QI(QCPP_SNE(E(e)->ad_killtarget2, QSTR(53425, "")));
			}
			if (t0 || QF(t1))
			{
				// VR_Quoth_MoreTargets(e);
				qc::VR_Quoth_MoreTargets(e);
			}
			// }
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:151
void VR_Quoth_PointTrigger (int spawnfn)
{
	QCPP_ENTERF(24702, 3);
	glm::vec3 sz;
	// sz = self.size;
	sz = E(G->self)->size;
	// if (sz == '0 0 0')
	if (qveq(sz, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// sz = self.mangle;
		sz = E(G->self)->mangle;
		// self.mangle = '0 0 0'; // (not its angle)
		QSETV3(G->self, fld::mangle, 837904, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// self.model = ad_MODEL_EMPTY;
	QSETI(G->self, fld::model, 837906, G->ad_MODEL_EMPTY);
	// spawnfn();
	QCALLD(spawnfn);
	// self.mdl = "";
	QSETI(G->self, fld::mdl, 837909, QSTR(53425, ""));
	// setsize(self, sz * -0.5, sz * 0.5);
	QBUILTIN(qb::setsize, G->self, sz * -0.5f, sz * 0.5f);
	// self.ad_bbmins = self.mins; // (AD's entity state restores these)
	QSETV3(G->self, fld::ad_bbmins, 837918, E(G->self)->mins);
	// self.ad_bbmaxs = self.maxs;
	QSETV3(G->self, fld::ad_bbmaxs, 837921, E(G->self)->maxs);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:170
void ad_trigger_once_point ()
{
	QCPP_ENTERF(24703, 2);
	// void() ad_trigger_once_point = { VR_Quoth_PointTrigger(ad_trigger_once); };
	I(OFS_PARM0) = G->ad_trigger_once;
	QCPP_CALL(837928, 1, qct::VR_Quoth_PointTrigger);
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:171
void ad_trigger_secret_point ()
{
	QCPP_ENTERF(24704, 2);
	// void() ad_trigger_secret_point = { VR_Quoth_PointTrigger(ad_trigger_secret); };
	I(OFS_PARM0) = G->ad_trigger_secret;
	QCPP_CALL(837931, 1, qct::VR_Quoth_PointTrigger);
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:172
void ad_trigger_monsterjump_point ()
{
	QCPP_ENTERF(24705, 2);
	// void() ad_trigger_monsterjump_point = { VR_Quoth_PointTrigger(ad_trigger_monsterjump); };
	I(OFS_PARM0) = G->ad_trigger_monsterjump;
	QCPP_CALL(837934, 1, qct::VR_Quoth_PointTrigger);
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:173
void ad_trigger_drolejump_point ()
{
	QCPP_ENTERF(24706, 2);
	// void() ad_trigger_drolejump_point = { VR_Quoth_PointTrigger(ad_trigger_drolejump); };
	I(OFS_PARM0) = G->ad_trigger_drolejump;
	QCPP_CALL(837937, 1, qct::VR_Quoth_PointTrigger);
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:180
void VR_Quoth_SpawnOne ()
{
	QCPP_ENTERF(24707, 1);
	int m, oself;
	// m = spawn();
	m = QBUILTINI(qb::spawn);
	// m.classname = self.spawnclassname;
	QSETI(m, fld::classname, 837942, E(G->self)->spawnclassname);
	// m.angles = self.angles;
	QSETV3(m, fld::angles, 837945, E(G->self)->angles);
	// m.target = self.target;
	QSETI(m, fld::target, 837948, E(G->self)->target);
	// m.killtarget = self.killtarget;
	QSETI(m, fld::killtarget, 837951, E(G->self)->killtarget);
	// m.spawnflags = self.spawnflags;
	QSETF(m, fld::spawnflags, 837954, E(G->self)->spawnflags);
	// setorigin(m, self.origin);
	QBUILTIN(qb::setorigin, m, E(G->self)->origin);
	// oself = self;
	oself = G->self;
	// self = m;
	G->self = m;
	// oself.spawnfunction();
	QCALLD(E(oself)->spawnfunction);
	// self = oself;
	G->self = oself;
	// if (m.flags & FL_MONSTER)
	if ((float)((int)E(m)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// WriteByte(MSG_ALL, SVC_UPDATESTAT);
		qc::WriteByte(G->VR_ATT_DAGGER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteByte(MSG_ALL, STAT_TOTALMONSTERS);
		qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_EMPATHY_SHIELDS_);
		// WriteLong(MSG_ALL, total_monsters);
		qc::WriteLong(G->VR_ATT_DAGGER_, G->total_monsters);
	}
	// spawn_tfog(m.origin);
	qc::spawn_tfog(E(m)->origin);
	// self.enemy = m; // (its last one)
	QSETI(G->self, fld::enemy, 837979, m);
	// };
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:204
void VR_Quoth_SpawnerThink ()
{
	QCPP_ENTERF(24708, 1);
	// VR_Quoth_SpawnOne();
	qc::VR_Quoth_SpawnOne();
	// self.cnt = self.cnt - 1;
	QSETF(G->self, fld::cnt, 837985, E(G->self)->cnt - 1.0f);
	// if (self.cnt > 0)
	if (E(G->self)->cnt > 0.0f)
	{
		// self.think = VR_Quoth_SpawnerThink;
		QSETI(G->self, fld::think, 837990, G->VR_Quoth_SpawnerThink);
		// self.nextthink = time + self.wait;
		QSETF(G->self, fld::nextthink, 837994, G->time + E(G->self)->wait);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:215
void VR_Quoth_SpawnerUse ()
{
	QCPP_ENTERF(24709, 4);
	// self.cnt = self.count;
	QSETF(G->self, fld::cnt, 837998, E(G->self)->count);
	// VR_Quoth_SpawnerThink();
	qc::VR_Quoth_SpawnerThink();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED info_multispawn (1 0.5 0.5) (-16 -16 -16) (16 16 16)
Quoth's monster spawner (Quoth maps, under Arcane Dimensions' rules). When used, spawns "count" monsters (default 3)
of the classname "spawnfunction" names, "wait" seconds apart (default 0.3), each with this entity's target (fired as
it dies), angles and spawnflags.
*/
// vr_quoth.qc:226
void info_multispawn ()
{
	QCPP_ENTERF(24710, 2);
	// if (!self.spawnfunction)
	if (!E(G->self)->spawnfunction)
	{
		// remove(self); // (its monster unknown: the engine said which)
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.count <= 0)
	if (E(G->self)->count <= 0.0f)
	{
		// self.count = 3;
		QSETF(G->self, fld::count, 838010, 3.0f);
	}
	// if (self.wait <= 0)
	if (E(G->self)->wait <= 0.0f)
	{
		// self.wait = 0.3;
		QSETF(G->self, fld::wait, 838015, 0.300000012f);
	}
	// if (self.spawnclassname == "")
	if (QCPP_SEQ(E(G->self)->spawnclassname, QSTR(53425, "")))
	{
		// self.spawnclassname = "monster"; // (the engine names it from spawnfunction: pr_edict.c ED_ParseEdict)
		QSETI(G->self, fld::spawnclassname, 838020, QSTR(55539, "monster"));
	}
	// self.use = VR_Quoth_SpawnerUse;
	QSETI(G->self, fld::use, 838022, G->VR_Quoth_SpawnerUse);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED func_hordespawn (1 0.5 0.5) (-16 -16 -16) (16 16 16)
Quoth's horde spawner: the same as info_multispawn (Quoth maps, under Arcane Dimensions' rules). When used, spawns
"count" monsters (default 3) of the classname "spawnfunction" names, "wait" seconds apart (default 0.3).
*/
// vr_quoth.qc:245
void func_hordespawn ()
{
	QCPP_ENTERF(24711, 1);
	// void() func_hordespawn = { info_multispawn(); };
	QCPP_CALL(838025, 0, qct::info_multispawn);
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:250
void ad_monster_deathguard ()
{
	QCPP_ENTERF(24712, 3);
	// void() ad_monster_deathguard = { self.classname = "monster_death_guard"; ad_monster_death_guard(); };
	QSETI(G->self, fld::classname, 838027, QSTR(57111, "monster_death_guard"));
	qc::ad_monster_death_guard();
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:253
void ad_mapobject_grill64 ()
{
	QCPP_ENTERF(24713, 3);
	// void() ad_mapobject_grill64 = { self.model = "progs/grill64.spr"; ad_mapobject_custom(); };
	QSETI(G->self, fld::model, 838031, QSTR(76476, "progs/grill64.spr"));
	qc::ad_mapobject_custom();
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:254
void ad_mapobject_grill128 ()
{
	QCPP_ENTERF(24714, 3);
	// void() ad_mapobject_grill128 = { self.model = "progs/grill128.spr"; ad_mapobject_custom(); };
	QSETI(G->self, fld::model, 838035, QSTR(76477, "progs/grill128.spr"));
	qc::ad_mapobject_custom();
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:257
void ad_ambient_driveshaft ()
{
	QCPP_ENTERF(24715, 3);
	// void() ad_ambient_driveshaft = { self.noise = "necros/drivshft.wav"; ad_ambient_custom_loop(); };
	QSETI(G->self, fld::noise, 838039, QSTR(76478, "necros/drivshft.wav"));
	qc::ad_ambient_custom_loop();
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:258
void ad_ambient_thrum ()
{
	QCPP_ENTERF(24716, 3);
	// void() ad_ambient_thrum = { self.noise = "ambience/thrum.wav"; ad_ambient_custom_loop(); };
	QSETI(G->self, fld::noise, 838043, QSTR(76479, "ambience/thrum.wav"));
	qc::ad_ambient_custom_loop();
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:261
void ad_misc_biobox_l ()
{
	QCPP_ENTERF(24717, 1);
	// void() ad_misc_biobox_l = { ad_misc_explobox(); };
	QCPP_CALL(838047, 0, qct::ad_misc_explobox);
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:262
void ad_misc_biobox_s ()
{
	QCPP_ENTERF(24718, 1);
	// void() ad_misc_biobox_s = { ad_misc_explobox2(); };
	QCPP_CALL(838049, 0, qct::ad_misc_explobox2);
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:263
void ad_misc_plasmabox_l ()
{
	QCPP_ENTERF(24719, 1);
	// void() ad_misc_plasmabox_l = { ad_misc_explobox(); };
	QCPP_CALL(838051, 0, qct::ad_misc_explobox);
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:264
void ad_misc_plasmabox_s ()
{
	QCPP_ENTERF(24720, 1);
	// void() ad_misc_plasmabox_s = { ad_misc_explobox2(); };
	QCPP_CALL(838053, 0, qct::ad_misc_explobox2);
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:268
void ad_info_rubble ()
{
	QCPP_ENTERF(24721, 2);
	float ternary, ternary_77500;
	// if (!self.style)
	if (!QI(E(G->self)->style))
	{
		// self.style = self.modelpath == "progs/glass.mdl" ? 3 : self.modelpath == "progs/metal.mdl" ? 4 : 1;
		if (QCPP_SEQ(E(G->self)->modelpath, QSTR(76480, "progs/glass.mdl")))
		{
			ternary = 3.0f;
		}
		else
		{
			if (QCPP_SEQ(E(G->self)->modelpath, QSTR(76481, "progs/metal.mdl")))
			{
				ternary_77500 = 4.0f;
			}
			else
			{
				ternary_77500 = 1.0f;
			}
			ternary = ternary_77500;
		}
		QSETF(G->self, fld::style, 838069, ternary);
	}
	// ad_func_breakable_spawner();
	qc::ad_func_breakable_spawner();
	// };
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:276
void ad_info_command_spawn ()
{
	QCPP_ENTERF(24722, 1);
	// void() ad_info_command_spawn = { ad_info_command(); };
	QCPP_CALL(838073, 0, qct::ad_info_command);
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:277
void ad_trigger_command_contact ()
{
	QCPP_ENTERF(24723, 2);
	// void() ad_trigger_command_contact = { remove(self); };
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(838076, 1, 14); // remove
	QCPP_LEAVE(); return;
}

// vr_quoth.qc:280
void ad_item_flashlight ()
{
	QCPP_ENTERF(24724, 2);
	// void() ad_item_flashlight = { remove(self); };
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(838079, 1, 14); // remove
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Quoth_AliasUse ()
{
	float *const qg = qcvm->globals;
	qc::VR_Quoth_AliasUse ();
	QCPP_DONEG();
}
void VR_Quoth_Alias ()
{
	float *const qg = qcvm->globals;
	qc::VR_Quoth_Alias (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Quoth_RelayUse ()
{
	float *const qg = qcvm->globals;
	qc::VR_Quoth_RelayUse ();
	QCPP_DONEG();
}
void VR_Quoth_Relay ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Quoth_Relay (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Quoth_MoreTargets ()
{
	float *const qg = qcvm->globals;
	qc::VR_Quoth_MoreTargets (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Quoth_KellInCorridor ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Quoth_KellInCorridor (I(OFS_PARM0));
}
void VR_Quoth_KellDoorsShut ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Quoth_KellDoorsShut (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Quoth_KellThink ()
{
	float *const qg = qcvm->globals;
	qc::VR_Quoth_KellThink ();
	QCPP_DONEG();
}
void VR_Quoth_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Quoth_Frame ();
	QCPP_DONEG();
}
void VR_Quoth_PointTrigger ()
{
	float *const qg = qcvm->globals;
	qc::VR_Quoth_PointTrigger (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_trigger_once_point ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_once_point ();
	QCPP_DONEG();
}
void ad_trigger_secret_point ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_secret_point ();
	QCPP_DONEG();
}
void ad_trigger_monsterjump_point ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_monsterjump_point ();
	QCPP_DONEG();
}
void ad_trigger_drolejump_point ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_drolejump_point ();
	QCPP_DONEG();
}
void VR_Quoth_SpawnOne ()
{
	float *const qg = qcvm->globals;
	qc::VR_Quoth_SpawnOne ();
	QCPP_DONEG();
}
void VR_Quoth_SpawnerThink ()
{
	float *const qg = qcvm->globals;
	qc::VR_Quoth_SpawnerThink ();
	QCPP_DONEG();
}
void VR_Quoth_SpawnerUse ()
{
	float *const qg = qcvm->globals;
	qc::VR_Quoth_SpawnerUse ();
	QCPP_DONEG();
}
void info_multispawn ()
{
	float *const qg = qcvm->globals;
	qc::info_multispawn ();
	QCPP_DONEG();
}
void func_hordespawn ()
{
	float *const qg = qcvm->globals;
	qc::func_hordespawn ();
	QCPP_DONEG();
}
void ad_monster_deathguard ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_deathguard ();
	QCPP_DONEG();
}
void ad_mapobject_grill64 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mapobject_grill64 ();
	QCPP_DONEG();
}
void ad_mapobject_grill128 ()
{
	float *const qg = qcvm->globals;
	qc::ad_mapobject_grill128 ();
	QCPP_DONEG();
}
void ad_ambient_driveshaft ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_driveshaft ();
	QCPP_DONEG();
}
void ad_ambient_thrum ()
{
	float *const qg = qcvm->globals;
	qc::ad_ambient_thrum ();
	QCPP_DONEG();
}
void ad_misc_biobox_l ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_biobox_l ();
	QCPP_DONEG();
}
void ad_misc_biobox_s ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_biobox_s ();
	QCPP_DONEG();
}
void ad_misc_plasmabox_l ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_plasmabox_l ();
	QCPP_DONEG();
}
void ad_misc_plasmabox_s ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_plasmabox_s ();
	QCPP_DONEG();
}
void ad_info_rubble ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_rubble ();
	QCPP_DONEG();
}
void ad_info_command_spawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_info_command_spawn ();
	QCPP_DONEG();
}
void ad_trigger_command_contact ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_command_contact ();
	QCPP_DONEG();
}
void ad_item_flashlight ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_flashlight ();
	QCPP_DONEG();
}
} // namespace qct
