// vr_quoth.cpp -- the game code of QuakeC's vr_quoth.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/ad.h"
#include "decls/ad_client.h"
#include "decls/ad_misc.h"
#include "decls/ad_mon_dguardquoth.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/vr_quoth.h"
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
constexpr int targetname = 91;
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Quoth_AliasUse = 24693;
constexpr int VR_Quoth_Alias = 24694;
constexpr int VR_Quoth_RelayUse = 24695;
constexpr int VR_Quoth_Relay = 24696;
constexpr int VR_Quoth_MoreTargets = 24697;
constexpr int VR_Quoth_KellInCorridor = 24698;
constexpr int VR_Quoth_KellDoorsShut = 24699;
constexpr int VR_Quoth_KellThink = 24700;
constexpr int VR_Quoth_Frame = 24701;
constexpr int VR_Quoth_PointTrigger = 24702;
constexpr int ad_trigger_once_point = 24703;
constexpr int ad_trigger_secret_point = 24704;
constexpr int ad_trigger_monsterjump_point = 24705;
constexpr int ad_trigger_drolejump_point = 24706;
constexpr int VR_Quoth_SpawnOne = 24707;
constexpr int VR_Quoth_SpawnerThink = 24708;
constexpr int VR_Quoth_SpawnerUse = 24709;
constexpr int info_multispawn = 24710;
constexpr int func_hordespawn = 24711;
constexpr int ad_monster_deathguard = 24712;
constexpr int ad_mapobject_grill64 = 24713;
constexpr int ad_mapobject_grill128 = 24714;
constexpr int ad_ambient_driveshaft = 24715;
constexpr int ad_ambient_thrum = 24716;
constexpr int ad_misc_biobox_l = 24717;
constexpr int ad_misc_biobox_s = 24718;
constexpr int ad_misc_plasmabox_l = 24719;
constexpr int ad_misc_plasmabox_s = 24720;
constexpr int ad_info_rubble = 24721;
constexpr int ad_info_command_spawn = 24722;
constexpr int ad_trigger_command_contact = 24723;
constexpr int ad_item_flashlight = 24724;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ambience_thrum_wav {76479}; // "ambience/thrum.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm exitlock {76472}; // "exitlock"
constexpr game::StrImm func_door {56900}; // "func_door"
constexpr game::StrImm kellbase1 {76474}; // "kellbase1"
constexpr game::StrImm monster {55539}; // "monster"
constexpr game::StrImm monster_death_guard {57111}; // "monster_death_guard"
constexpr game::StrImm necros_drivshft_wav {76478}; // "necros/drivshft.wav"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_glass_mdl {76480}; // "progs/glass.mdl"
constexpr game::StrImm progs_grill128_spr {76477}; // "progs/grill128.spr"
constexpr game::StrImm progs_grill64_spr {76476}; // "progs/grill64.spr"
constexpr game::StrImm progs_metal_mdl {76481}; // "progs/metal.mdl"
constexpr game::StrImm quoth_kellbase1_s_corridor_shut_in {76473}; // "quoth: kellbase1's corridor: shut in, the top doors opene..."
constexpr game::StrImm topdoors {76471}; // "topdoors"
constexpr game::StrImm vr_quoth_alias {76465}; // "vr_quoth_alias"
constexpr game::StrImm vr_quoth_kellguard {76475}; // "vr_quoth_kellguard"
constexpr game::StrImm vr_quoth_relay {76466}; // "vr_quoth_relay"
constexpr game::StrImm vr_quoth_relay_g {76467}; // "vr_quoth_relay%g"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_quoth.qc:19
void VR_Quoth_AliasUse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_AliasUse);
	// if (!self.owner.use)
	if (!E (E (G->self)->owner)->use)
	{
		// return;
		return;
	}
	// oself = self;
	// self = self.owner;
	const SelfScope selfScope (E (G->self)->owner);
	// self.use();
	QCALLD (E (G->self)->use);
	// self = oself;
	// };
}

// vr_quoth.qc:30
void VR_Quoth_Alias (Ent e, Str name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_Alias);
	int a;
	// if (name == "")
	if (QCPP_SEQ (name, qstr::empty))
	{
		// return;
		return;
	}
	// a = spawn();
	a = bi::spawn ().ofs ();
	// a.classname = "vr_quoth_alias";
	Ent (a).set (&qfields::classname, qstr::vr_quoth_alias);
	// a.targetname = name;
	Ent (a).set (&qfields::targetname, name);
	// a.owner = e;
	Ent (a).set (&qfields::owner, e);
	// a.use = VR_Quoth_AliasUse;
	Ent (a).set (&qfields::use, G->VR_Quoth_AliasUse);
	// };
}

// vr_quoth.qc:48
void VR_Quoth_RelayUse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_RelayUse);
	// void() VR_Quoth_RelayUse = { ad_SUB_UseTargets(); };
	qc::ad_SUB_UseTargets ();
}

// vr_quoth.qc:51
Str VR_Quoth_Relay (Str first, Str second)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_Relay);
	int r;
	// vr_quoth_relays = vr_quoth_relays + 1;
	G->vr_quoth_relays = G->vr_quoth_relays + 1.0f;
	// r = spawn();
	r = bi::spawn ().ofs ();
	// r.classname = "vr_quoth_relay";
	Ent (r).set (&qfields::classname, qstr::vr_quoth_relay);
	// r.targetname = strzone(sprintf("vr_quoth_relay%g", vr_quoth_relays));
	bi::strzone (bi::sprintf (qstr::vr_quoth_relay_g, G->vr_quoth_relays));
	Ent (r).set (&qfields::targetname, game::Str (I (OFS_RETURN)));
	// r.target = first;
	Ent (r).set (&qfields::target, first);
	// r.ad_target2 = second;
	Ent (r).set (&qfields::ad_target2, second);
	// r.use = VR_Quoth_RelayUse;
	Ent (r).set (&qfields::use, G->VR_Quoth_RelayUse);
	// return r.targetname;
	return E (r)->targetname;
}

// vr_quoth.qc:64
void VR_Quoth_MoreTargets (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_MoreTargets);
	int last;
	// last = e.ad_target3;
	last = E (e)->ad_target3.id ();
	// if (e.ad_target4 != "")
	if (QI (QCPP_SNE (E (e)->ad_target4, qstr::empty)))
	{
		// last = VR_Quoth_Relay(e.ad_target3, e.ad_target4);
		last = qc::VR_Quoth_Relay (E (e)->ad_target3, E (e)->ad_target4).id ();
	}
	// e.ad_target2 = VR_Quoth_Relay(e.ad_target2, last);
	e.set (&qfields::ad_target2, qc::VR_Quoth_Relay (E (e)->ad_target2, Str (last)));
	// find(world, targetname, e.ad_target2).killtarget = e.ad_killtarget2;
	bi::find (G->world, fld::targetname, E (e)->ad_target2);
	Ent (I (OFS_RETURN)).set (&qfields::killtarget, E (e)->ad_killtarget2);
	// e.ad_target3 = e.ad_target4 = e.ad_killtarget2 = "";
	e.set (&qfields::ad_killtarget2, qstr::empty);
	e.set (&qfields::ad_target4, qstr::empty);
	e.set (&qfields::ad_target3, qstr::empty);
	// };
}

// vr_quoth.qc:82
float VR_Quoth_KellInCorridor (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_KellInCorridor);
	float t1 = F (88024); // (read before written on a path: the VM's slot)
	float t0;
	// return e.origin_x > -159 && e.origin_x < 223 && e.origin_y > -1169 && e.origin_y < -745 && e.origin_z > 600 &&
	t0 = E (e)->origin.x > -159.0f;
	if (QI (t0))
	{
		t1 = E (e)->origin.x < 223.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (e)->origin.y > -1169.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (e)->origin.y < -745.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (e)->origin.z > 600.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// e.origin_z < 800;
		t1 = E (e)->origin.z < 800.0f;
	}
	return t0 && t1;
}

// vr_quoth.qc:88
float VR_Quoth_KellDoorsShut (Str name, float southOnly)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_KellDoorsShut);
	float t1 = F (88024); // (read before written on a path: the VM's slot)
	float t2 = F (88025); // (read before written on a path: the VM's slot)
	int d, t0;
	// for (d = find(world, targetname, name); d; d = find(d, targetname, name))
	d = bi::find (G->world, fld::targetname, name).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!d)
			break;
		// if (d.classname == "func_door" && (!southOnly || d.absmax_y < -700) && (vlen(d.origin - d.pos1) > 1 || d.velocity != '0 0 0'))
		t0 = QI (QCPP_SEQ (E (d)->classname, qstr::func_door));
		if (t0)
		{
			t1 = !southOnly;
			if (!QI (t1))
			{
				t2 = E (d)->absmax.y < -700.0f;
			}
			t1 = t1 || t2;
		}
		t0 = QI (QF (t0) && t1);
		if (t0)
		{
			t1 = qbi::vlen (E (d)->origin - E (d)->pos1) > 1.0f;
			if (!QI (t1))
			{
				t2 = qvne (E (d)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			}
			t1 = t1 || t2;
		}
		if (QF (t0) && t1)
		{
			// return FALSE;
			return 0.0f;
		}
		d = bi::find (Ent (d), fld::targetname, name).ofs ();
	}
	// return TRUE;
	return 1.0f;
}

// vr_quoth.qc:97
void VR_Quoth_KellThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_KellThink);
	const Ent self = game::self ();
	float t0;
	int e, p, t1;
	// local entity e, p = world;
	p = G->world.ofs ();
	// self.nextthink = time + 1;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 837765);
	QCPP_STOREP (t1, QI (G->time + 1.0f));
	// for (e = VR_Player(); e; e = VR_NextPlayer(e))
	e = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if (e.health > 0 && VR_Quoth_KellInCorridor(e))
		t0 = E (e)->health > 0.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_Quoth_KellInCorridor (Ent (e));
		}
		if (t0 && F (OFS_RETURN))
		{
			// p = e;
			p = e;
		}
		e = bi::find (Ent (e), fld::classname, qstr::player).ofs ();
	}
	// for (e = nextent(world); e && p; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!(QF (e) && QF (p)))
			break;
		// if ((e.flags & FL_MONSTER) && e.health > 0 && VR_Quoth_KellInCorridor(e))
		t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (E (e)->health > 0.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_Quoth_KellInCorridor (Ent (e));
		}
		if (t0 && F (OFS_RETURN))
		{
			// p = world;
			p = G->world.ofs ();
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// if (!p || !VR_Quoth_KellDoorsShut("topdoors", FALSE) || !VR_Quoth_KellDoorsShut("exitlock", TRUE))
	t0 = QCPP_ENOT (p);
	if (!QI (t0))
	{
		t1 = QI (!qc::VR_Quoth_KellDoorsShut (qstr::topdoors, 0.0f));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!qc::VR_Quoth_KellDoorsShut (qstr::exitlock, 1.0f));
	}
	if (t0 || QF (t1))
	{
		// vr_quoth_kell_trapped = 0;
		G->vr_quoth_kell_trapped = 0.0f;
		// return;
		return;
	}
	// vr_quoth_kell_trapped = vr_quoth_kell_trapped + 1;
	G->vr_quoth_kell_trapped = G->vr_quoth_kell_trapped + 1.0f;
	// if (vr_quoth_kell_trapped < 10)
	if (G->vr_quoth_kell_trapped < 10.0f)
	{
		// return;
		return;
	}
	// dprint("quoth: kellbase1's corridor: shut in, the top doors opened again\n");
	bi::dprint (qstr::quoth_kellbase1_s_corridor_shut_in);
	// activator = p;
	G->activator = Ent (p);
	// self.target = "topdoors";
	self.set (&qfields::target, qstr::topdoors);
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// vr_quoth.qc:125
void VR_Quoth_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_Frame);
	float t0;
	int t1 = I (88024); // (read before written on a path: the VM's slot)
	int e;
	// if (vr_quoth_aliased)
	if (G->vr_quoth_aliased != 0.0f)
	{
		// return;
		return;
	}
	// vr_quoth_aliased = 1;
	G->vr_quoth_aliased = 1.0f;
	// if (mapname == "kellbase1" && find(world, targetname, "topdoors") && find(world, targetname, "exitlock"))
	t0 = QCPP_SEQ (G->mapname, qstr::kellbase1);
	if (QI (t0))
	{
		bi::find (G->world, fld::targetname, qstr::topdoors);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		bi::find (G->world, fld::targetname, qstr::exitlock);
	}
	if (t0 && F (OFS_RETURN))
	{
		// e = spawn();
		e = bi::spawn ().ofs ();
		// e.classname = "vr_quoth_kellguard";
		Ent (e).set (&qfields::classname, qstr::vr_quoth_kellguard);
		// e.think = VR_Quoth_KellThink;
		Ent (e).set (&qfields::think, G->VR_Quoth_KellThink);
		// e.nextthink = time + 1;
		t1 = QCPP_ADDRESS (e, fld::nextthink, 837863);
		QCPP_STOREP (t1, QI (G->time + 1.0f));
	}
	// for (e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if (e.classname != "vr_quoth_alias" && e.classname != "vr_quoth_relay")
		t0 = QCPP_SNE (E (e)->classname, qstr::vr_quoth_alias);
		if (QI (t0))
		{
			t1 = QI (QCPP_SNE (E (e)->classname, qstr::vr_quoth_relay));
		}
		if (t0 && QF (t1))
		{
			// VR_Quoth_Alias(e, e.targetname2);
			qc::VR_Quoth_Alias (Ent (e), E (e)->targetname2);
			// VR_Quoth_Alias(e, e.targetname3);
			qc::VR_Quoth_Alias (Ent (e), E (e)->targetname3);
			// if (e.ad_target3 != "" || e.ad_target4 != "" || e.ad_killtarget2 != "")
			t0 = QCPP_SNE (E (e)->ad_target3, qstr::empty);
			if (!QI (t0))
			{
				t1 = QI (QCPP_SNE (E (e)->ad_target4, qstr::empty));
			}
			t0 = t0 || QF (t1);
			if (!QI (t0))
			{
				t1 = QI (QCPP_SNE (E (e)->ad_killtarget2, qstr::empty));
			}
			if (t0 || QF (t1))
			{
				// VR_Quoth_MoreTargets(e);
				qc::VR_Quoth_MoreTargets (Ent (e));
			}
			// }
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// };
}

// vr_quoth.qc:151
void VR_Quoth_PointTrigger (game::Fn spawnfn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_PointTrigger);
	glm::vec3 sz;
	// sz = self.size;
	sz = E (G->self)->size;
	// if (sz == '0 0 0')
	if (qveq (sz, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// sz = self.mangle;
		sz = E (G->self)->mangle;
		// self.mangle = '0 0 0'; // (not its angle)
		game::self ().set (&qfields::mangle, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// self.model = ad_MODEL_EMPTY;
	game::self ().set (&qfields::model, game::Str (G->ad_MODEL_EMPTY));
	// spawnfn();
	QCALLD (spawnfn);
	// self.mdl = "";
	game::self ().set (&qfields::mdl, qstr::empty);
	// setsize(self, sz * -0.5, sz * 0.5);
	bi::setsize (G->self, sz * -0.5f, sz * 0.5f);
	// self.ad_bbmins = self.mins; // (AD's entity state restores these)
	game::self ().set (&qfields::ad_bbmins, E (G->self)->mins);
	// self.ad_bbmaxs = self.maxs;
	game::self ().set (&qfields::ad_bbmaxs, E (G->self)->maxs);
	// setorigin(self, self.origin);
	bi::setorigin (G->self, E (G->self)->origin);
	// };
}

// vr_quoth.qc:170
void ad_trigger_once_point ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_once_point);
	// void() ad_trigger_once_point = { VR_Quoth_PointTrigger(ad_trigger_once); };
	qc::VR_Quoth_PointTrigger (G->ad_trigger_once);
}

// vr_quoth.qc:171
void ad_trigger_secret_point ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_secret_point);
	// void() ad_trigger_secret_point = { VR_Quoth_PointTrigger(ad_trigger_secret); };
	qc::VR_Quoth_PointTrigger (G->ad_trigger_secret);
}

// vr_quoth.qc:172
void ad_trigger_monsterjump_point ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterjump_point);
	// void() ad_trigger_monsterjump_point = { VR_Quoth_PointTrigger(ad_trigger_monsterjump); };
	qc::VR_Quoth_PointTrigger (G->ad_trigger_monsterjump);
}

// vr_quoth.qc:173
void ad_trigger_drolejump_point ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_drolejump_point);
	// void() ad_trigger_drolejump_point = { VR_Quoth_PointTrigger(ad_trigger_drolejump); };
	qc::VR_Quoth_PointTrigger (G->ad_trigger_drolejump);
}

// vr_quoth.qc:180
void VR_Quoth_SpawnOne ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_SpawnOne);
	int m, oself;
	// m = spawn();
	m = bi::spawn ().ofs ();
	// m.classname = self.spawnclassname;
	Ent (m).set (&qfields::classname, E (G->self)->spawnclassname);
	// m.angles = self.angles;
	Ent (m).set (&qfields::angles, E (G->self)->angles);
	// m.target = self.target;
	Ent (m).set (&qfields::target, E (G->self)->target);
	// m.killtarget = self.killtarget;
	Ent (m).set (&qfields::killtarget, E (G->self)->killtarget);
	// m.spawnflags = self.spawnflags;
	Ent (m).set (&qfields::spawnflags, E (G->self)->spawnflags);
	// setorigin(m, self.origin);
	bi::setorigin (Ent (m), E (G->self)->origin);
	// oself = self;
	oself = G->self.ofs ();
	// self = m;
	G->self = Ent (m);
	// oself.spawnfunction();
	QCALLD (E (oself)->spawnfunction);
	// self = oself;
	G->self = Ent (oself);
	// if (m.flags & FL_MONSTER)
	if ((float)((int)E (m)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		// WriteByte(MSG_ALL, SVC_UPDATESTAT);
		qc::WriteByte (to::everyone (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteByte(MSG_ALL, STAT_TOTALMONSTERS);
		qc::WriteByte (to::everyone (), qk::STAT_TOTALMONSTERS);
		// WriteLong(MSG_ALL, total_monsters);
		qc::WriteLong (to::everyone (), G->total_monsters);
	}
	// spawn_tfog(m.origin);
	qc::spawn_tfog (E (m)->origin);
	// self.enemy = m; // (its last one)
	game::self ().set (&qfields::enemy, Ent (m));
	// };
}

// vr_quoth.qc:204
void VR_Quoth_SpawnerThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_SpawnerThink);
	const Ent self = game::self ();
	// VR_Quoth_SpawnOne();
	qc::VR_Quoth_SpawnOne ();
	// self.cnt = self.cnt - 1;
	self.set (&qfields::cnt, self->cnt - 1.0f);
	// if (self.cnt > 0)
	if (self->cnt > 0.0f)
	{
		// self.think = VR_Quoth_SpawnerThink;
		self.set (&qfields::think, G->VR_Quoth_SpawnerThink);
		// self.nextthink = time + self.wait;
		self.set (&qfields::nextthink, G->time + self->wait);
	}
	// };
}

// vr_quoth.qc:215
void VR_Quoth_SpawnerUse ()
{
	const FnFrame frame (fnum::VR_Quoth_SpawnerUse);
	const Ent self = game::self ();
	// self.cnt = self.count;
	self.set (&qfields::cnt, self->count);
	// VR_Quoth_SpawnerThink();
	qc::VR_Quoth_SpawnerThink ();
	// };
}

/*QUAKED info_multispawn (1 0.5 0.5) (-16 -16 -16) (16 16 16)
Quoth's monster spawner (Quoth maps, under Arcane Dimensions' rules). When used, spawns "count" monsters (default 3)
of the classname "spawnfunction" names, "wait" seconds apart (default 0.3), each with this entity's target (fired as
it dies), angles and spawnflags.
*/
// vr_quoth.qc:226
void info_multispawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_multispawn);
	// if (!self.spawnfunction)
	if (!self->spawnfunction)
	{
		// remove(self); // (its monster unknown: the engine said which)
		bi::remove (self);
		// return;
		return;
	}
	// if (self.count <= 0)
	if (self->count <= 0.0f)
	{
		// self.count = 3;
		self.set (&qfields::count, 3.0f);
	}
	// if (self.wait <= 0)
	if (self->wait <= 0.0f)
	{
		// self.wait = 0.3;
		self.set (&qfields::wait, 0.300000012f);
	}
	// if (self.spawnclassname == "")
	if (QCPP_SEQ (self->spawnclassname, qstr::empty))
	{
		// self.spawnclassname = "monster"; // (the engine names it from spawnfunction: pr_edict.c ED_ParseEdict)
		self.set (&qfields::spawnclassname, qstr::monster);
	}
	// self.use = VR_Quoth_SpawnerUse;
	self.set (&qfields::use, G->VR_Quoth_SpawnerUse);
	// };
}

/*QUAKED func_hordespawn (1 0.5 0.5) (-16 -16 -16) (16 16 16)
Quoth's horde spawner: the same as info_multispawn (Quoth maps, under Arcane Dimensions' rules). When used, spawns
"count" monsters (default 3) of the classname "spawnfunction" names, "wait" seconds apart (default 0.3).
*/
// vr_quoth.qc:245
void func_hordespawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_hordespawn);
	// void() func_hordespawn = { info_multispawn(); };
	qc::info_multispawn (self);
}

// vr_quoth.qc:250
void ad_monster_deathguard ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_deathguard);
	const Ent self = game::self ();
	// void() ad_monster_deathguard = { self.classname = "monster_death_guard"; ad_monster_death_guard(); };
	self.set (&qfields::classname, qstr::monster_death_guard);
	qc::ad_monster_death_guard ();
}

// vr_quoth.qc:253
void ad_mapobject_grill64 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mapobject_grill64);
	// void() ad_mapobject_grill64 = { self.model = "progs/grill64.spr"; ad_mapobject_custom(); };
	game::self ().set (&qfields::model, qstr::progs_grill64_spr);
	qc::ad_mapobject_custom ();
}

// vr_quoth.qc:254
void ad_mapobject_grill128 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mapobject_grill128);
	// void() ad_mapobject_grill128 = { self.model = "progs/grill128.spr"; ad_mapobject_custom(); };
	game::self ().set (&qfields::model, qstr::progs_grill128_spr);
	qc::ad_mapobject_custom ();
}

// vr_quoth.qc:257
void ad_ambient_driveshaft (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_driveshaft);
	// void() ad_ambient_driveshaft = { self.noise = "necros/drivshft.wav"; ad_ambient_custom_loop(); };
	self.set (&qfields::noise, qstr::necros_drivshft_wav);
	qc::ad_ambient_custom_loop (self);
}

// vr_quoth.qc:258
void ad_ambient_thrum (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_thrum);
	// void() ad_ambient_thrum = { self.noise = "ambience/thrum.wav"; ad_ambient_custom_loop(); };
	self.set (&qfields::noise, qstr::ambience_thrum_wav);
	qc::ad_ambient_custom_loop (self);
}

// vr_quoth.qc:261
void ad_misc_biobox_l ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_biobox_l);
	// void() ad_misc_biobox_l = { ad_misc_explobox(); };
	qc::ad_misc_explobox ();
}

// vr_quoth.qc:262
void ad_misc_biobox_s ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_biobox_s);
	// void() ad_misc_biobox_s = { ad_misc_explobox2(); };
	qc::ad_misc_explobox2 ();
}

// vr_quoth.qc:263
void ad_misc_plasmabox_l ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_plasmabox_l);
	// void() ad_misc_plasmabox_l = { ad_misc_explobox(); };
	qc::ad_misc_explobox ();
}

// vr_quoth.qc:264
void ad_misc_plasmabox_s ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_plasmabox_s);
	// void() ad_misc_plasmabox_s = { ad_misc_explobox2(); };
	qc::ad_misc_explobox2 ();
}

// vr_quoth.qc:268
void ad_info_rubble (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_rubble);
	float ternary, ternary_77500;
	// if (!self.style)
	if (!QI (self->style))
	{
		// self.style = self.modelpath == "progs/glass.mdl" ? 3 : self.modelpath == "progs/metal.mdl" ? 4 : 1;
		if (QCPP_SEQ (self->modelpath, qstr::progs_glass_mdl))
		{
			ternary = 3.0f;
		}
		else
		{
			if (QCPP_SEQ (self->modelpath, qstr::progs_metal_mdl))
			{
				ternary_77500 = 4.0f;
			}
			else
			{
				ternary_77500 = 1.0f;
			}
			ternary = ternary_77500;
		}
		self.set (&qfields::style, ternary);
	}
	// ad_func_breakable_spawner();
	qc::ad_func_breakable_spawner (self);
	// };
}

// vr_quoth.qc:276
void ad_info_command_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_command_spawn);
	// void() ad_info_command_spawn = { ad_info_command(); };
	qc::ad_info_command (self);
}

// vr_quoth.qc:277
void ad_trigger_command_contact (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_command_contact);
	// void() ad_trigger_command_contact = { remove(self); };
	bi::remove (self);
}

// vr_quoth.qc:280
void ad_item_flashlight (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_flashlight);
	// void() ad_item_flashlight = { remove(self); };
	bi::remove (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Quoth_AliasUse ()
{
	float* const qg = qcvm->globals;
	qc::VR_Quoth_AliasUse ();
	QCPP_DONEG ();
}
void VR_Quoth_Alias ()
{
	float* const qg = qcvm->globals;
	qc::VR_Quoth_Alias (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Quoth_RelayUse ()
{
	float* const qg = qcvm->globals;
	qc::VR_Quoth_RelayUse ();
	QCPP_DONEG ();
}
void VR_Quoth_Relay ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Quoth_Relay (Str (I (OFS_PARM0)), Str (I (OFS_PARM1))).id ();
}
void VR_Quoth_MoreTargets ()
{
	float* const qg = qcvm->globals;
	qc::VR_Quoth_MoreTargets (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Quoth_KellInCorridor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Quoth_KellInCorridor (Ent (I (OFS_PARM0)));
}
void VR_Quoth_KellDoorsShut ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Quoth_KellDoorsShut (Str (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Quoth_KellThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_Quoth_KellThink ();
	QCPP_DONEG ();
}
void VR_Quoth_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Quoth_Frame ();
	QCPP_DONEG ();
}
void VR_Quoth_PointTrigger ()
{
	float* const qg = qcvm->globals;
	qc::VR_Quoth_PointTrigger (game::Fn (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_trigger_once_point ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_once_point ();
	QCPP_DONEG ();
}
void ad_trigger_secret_point ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_secret_point ();
	QCPP_DONEG ();
}
void ad_trigger_monsterjump_point ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_monsterjump_point ();
	QCPP_DONEG ();
}
void ad_trigger_drolejump_point ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_drolejump_point ();
	QCPP_DONEG ();
}
void VR_Quoth_SpawnOne ()
{
	float* const qg = qcvm->globals;
	qc::VR_Quoth_SpawnOne ();
	QCPP_DONEG ();
}
void VR_Quoth_SpawnerThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_Quoth_SpawnerThink ();
	QCPP_DONEG ();
}
void VR_Quoth_SpawnerUse ()
{
	float* const qg = qcvm->globals;
	qc::VR_Quoth_SpawnerUse ();
	QCPP_DONEG ();
}
void info_multispawn ()
{
	float* const qg = qcvm->globals;
	qc::info_multispawn (game::self ());
	QCPP_DONEG ();
}
void func_hordespawn ()
{
	float* const qg = qcvm->globals;
	qc::func_hordespawn (game::self ());
	QCPP_DONEG ();
}
void ad_monster_deathguard ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_deathguard ();
	QCPP_DONEG ();
}
void ad_mapobject_grill64 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mapobject_grill64 ();
	QCPP_DONEG ();
}
void ad_mapobject_grill128 ()
{
	float* const qg = qcvm->globals;
	qc::ad_mapobject_grill128 ();
	QCPP_DONEG ();
}
void ad_ambient_driveshaft ()
{
	float* const qg = qcvm->globals;
	qc::ad_ambient_driveshaft (game::self ());
	QCPP_DONEG ();
}
void ad_ambient_thrum ()
{
	float* const qg = qcvm->globals;
	qc::ad_ambient_thrum (game::self ());
	QCPP_DONEG ();
}
void ad_misc_biobox_l ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_biobox_l ();
	QCPP_DONEG ();
}
void ad_misc_biobox_s ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_biobox_s ();
	QCPP_DONEG ();
}
void ad_misc_plasmabox_l ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_plasmabox_l ();
	QCPP_DONEG ();
}
void ad_misc_plasmabox_s ()
{
	float* const qg = qcvm->globals;
	qc::ad_misc_plasmabox_s ();
	QCPP_DONEG ();
}
void ad_info_rubble ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_rubble (game::self ());
	QCPP_DONEG ();
}
void ad_info_command_spawn ()
{
	float* const qg = qcvm->globals;
	qc::ad_info_command_spawn (game::self ());
	QCPP_DONEG ();
}
void ad_trigger_command_contact ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_command_contact (game::self ());
	QCPP_DONEG ();
}
void ad_item_flashlight ()
{
	float* const qg = qcvm->globals;
	qc::ad_item_flashlight (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
