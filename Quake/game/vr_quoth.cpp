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
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int nextthink = 46;
} // namespace fld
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
constexpr int ad_trigger_once = 10855;
constexpr int ad_trigger_secret = 10856;
constexpr int ad_trigger_monsterjump = 10908;
constexpr int ad_trigger_drolejump = 10909;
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
	if (!E (E (G->self)->owner)->use)
	{
		return;
	}
	const SelfScope selfScope (E (G->self)->owner);
	QCALLD (E (G->self)->use);
}

// vr_quoth.qc:30
void VR_Quoth_Alias (Ent e, Str name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_Alias);
	if (QCPP_SEQ (name, qstr::empty))
	{
		return;
	}
	int a = bi::spawn ().ofs ();
	Ent (a).set (&qfields::classname, qstr::vr_quoth_alias);
	Ent (a).set (&qfields::targetname, name);
	Ent (a).set (&qfields::owner, e);
	Ent (a).set (&qfields::use, game::Fn (fnum::VR_Quoth_AliasUse));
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
	G->vr_quoth_relays = G->vr_quoth_relays + 1.0f;
	int r = bi::spawn ().ofs ();
	Ent (r).set (&qfields::classname, qstr::vr_quoth_relay);
	bi::strzone (bi::sprintf (qstr::vr_quoth_relay_g, G->vr_quoth_relays));
	Ent (r).set (&qfields::targetname, game::Str (I (OFS_RETURN)));
	Ent (r).set (&qfields::target, first);
	Ent (r).set (&qfields::ad_target2, second);
	Ent (r).set (&qfields::use, game::Fn (fnum::VR_Quoth_RelayUse));
	return E (r)->targetname;
}

// vr_quoth.qc:64
void VR_Quoth_MoreTargets (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_MoreTargets);
	int last = E (e)->ad_target3.id ();
	if (QI (QCPP_SNE (E (e)->ad_target4, qstr::empty)))
	{
		last = qc::VR_Quoth_Relay (E (e)->ad_target3, E (e)->ad_target4).id ();
	}
	e.set (&qfields::ad_target2, qc::VR_Quoth_Relay (E (e)->ad_target2, Str (last)));
	bi::find (G->world, fld::targetname, E (e)->ad_target2);
	Ent (I (OFS_RETURN)).set (&qfields::killtarget, E (e)->ad_killtarget2);
	e.set (&qfields::ad_killtarget2, qstr::empty);
	e.set (&qfields::ad_target4, qstr::empty);
	e.set (&qfields::ad_target3, qstr::empty);
}

// vr_quoth.qc:82
float VR_Quoth_KellInCorridor (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_KellInCorridor);
	return (E (e)->origin.x > -159.0f) && (E (e)->origin.x < 223.0f) && (E (e)->origin.y > -1169.0f) &&
	       (E (e)->origin.y < -745.0f) && (E (e)->origin.z > 600.0f) && (E (e)->origin.z < 800.0f);
}

// vr_quoth.qc:88
float VR_Quoth_KellDoorsShut (Str name, float southOnly)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_KellDoorsShut);
	float t1 = F (88024); // (read before written on a path: the VM's slot)
	int d = bi::find (G->world, fld::targetname, name).ofs ();
	while (frame.turn () && d)
	{
		int t0 = QI (QCPP_SEQ (E (d)->classname, qstr::func_door));
		if (t0)
		{
			t1 = !southOnly || (E (d)->absmax.y < -700.0f);
		}
		t0 = QI (QF (t0) && t1);
		if (t0)
		{
			t1 = (qbi::vlen (E (d)->origin - E (d)->pos1) > 1.0f) || qvne (E (d)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		if (QF (t0) && t1)
		{
			return 0.0f;
		}
		d = bi::find (Ent (d), fld::targetname, name).ofs ();
	}
	return 1.0f;
}

// vr_quoth.qc:97
void VR_Quoth_KellThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_KellThink);
	float t90, t91;
	const Ent self = game::self ();
	float t0;
	int p = G->world.ofs ();
	QSETF (G->self, fld::nextthink, 837765, G->time + 1.0f);
	int e = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && e)
	{
		t0 = E (e)->health > 0.0f;
		if (QI (t0))
		{
			t90 = qc::VR_Quoth_KellInCorridor (Ent (e));
		}
		if (t0 && t90)
		{
			p = e;
		}
		e = bi::find (Ent (e), fld::classname, qstr::player).ofs ();
	}
	e = bi::nextent (G->world).ofs ();
	while (frame.turn () && QF (e) && QF (p))
	{
		t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		t0 = t0 && float ((t0 != 0.0f) && (E (e)->health > 0.0f));
		if (QI (t0))
		{
			t91 = qc::VR_Quoth_KellInCorridor (Ent (e));
		}
		if (t0 && t91)
		{
			p = G->world.ofs ();
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (QCPP_ENOT (p) || !qc::VR_Quoth_KellDoorsShut (qstr::topdoors, 0.0f) ||
	    !qc::VR_Quoth_KellDoorsShut (qstr::exitlock, 1.0f))
	{
		G->vr_quoth_kell_trapped = 0.0f;
		return;
	}
	G->vr_quoth_kell_trapped = G->vr_quoth_kell_trapped + 1.0f;
	if (G->vr_quoth_kell_trapped < 10.0f)
	{
		return;
	}
	bi::dprint (qstr::quoth_kellbase1_s_corridor_shut_in);
	G->activator = Ent (p);
	self.set (&qfields::target, qstr::topdoors);
	qc::ad_SUB_UseTargets ();
	bi::remove (G->self);
}

// vr_quoth.qc:125
void VR_Quoth_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_Frame);
	int t1 = I (88024); // (read before written on a path: the VM's slot)
	int e;
	if (G->vr_quoth_aliased != 0.0f)
	{
		return;
	}
	G->vr_quoth_aliased = 1.0f;
	float t0 = QCPP_SEQ (G->mapname, qstr::kellbase1);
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
		e = bi::spawn ().ofs ();
		Ent (e).set (&qfields::classname, qstr::vr_quoth_kellguard);
		Ent (e).set (&qfields::think, game::Fn (fnum::VR_Quoth_KellThink));
		t1 = QCPP_ADDRESS (e, fld::nextthink, 837863);
		QCPP_STOREP (t1, QI (G->time + 1.0f));
	}
	e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		t0 = QCPP_SNE (E (e)->classname, qstr::vr_quoth_alias);
		if (QI (t0))
		{
			t1 = QI (QCPP_SNE (E (e)->classname, qstr::vr_quoth_relay));
		}
		if (t0 && QF (t1))
		{
			qc::VR_Quoth_Alias (Ent (e), E (e)->targetname2);
			qc::VR_Quoth_Alias (Ent (e), E (e)->targetname3);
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
				qc::VR_Quoth_MoreTargets (Ent (e));
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
}

// vr_quoth.qc:151
void VR_Quoth_PointTrigger (game::Fn spawnfn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_PointTrigger);
	glm::vec3 sz = E (G->self)->size;
	if (qveq (sz, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		sz = E (G->self)->mangle;
		// (not its angle)
		game::self ().set (&qfields::mangle, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	game::self ().set (&qfields::model, game::Str (G->ad_MODEL_EMPTY));
	QCALLD (spawnfn);
	game::self ().set (&qfields::mdl, qstr::empty);
	bi::setsize (G->self, sz * -0.5f, sz * 0.5f);
	// (AD's entity state restores these)
	game::self ().set (&qfields::ad_bbmins, E (G->self)->mins);
	game::self ().set (&qfields::ad_bbmaxs, E (G->self)->maxs);
	bi::setorigin (G->self, E (G->self)->origin);
}

// vr_quoth.qc:170
void ad_trigger_once_point ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_once_point);
	qc::VR_Quoth_PointTrigger (game::Fn (fnum::ad_trigger_once));
}

// vr_quoth.qc:171
void ad_trigger_secret_point ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_secret_point);
	qc::VR_Quoth_PointTrigger (game::Fn (fnum::ad_trigger_secret));
}

// vr_quoth.qc:172
void ad_trigger_monsterjump_point ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterjump_point);
	qc::VR_Quoth_PointTrigger (game::Fn (fnum::ad_trigger_monsterjump));
}

// vr_quoth.qc:173
void ad_trigger_drolejump_point ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_drolejump_point);
	qc::VR_Quoth_PointTrigger (game::Fn (fnum::ad_trigger_drolejump));
}

// vr_quoth.qc:180
void VR_Quoth_SpawnOne ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_SpawnOne);
	int m = bi::spawn ().ofs ();
	Ent (m).set (&qfields::classname, E (G->self)->spawnclassname);
	Ent (m).set (&qfields::angles, E (G->self)->angles);
	Ent (m).set (&qfields::target, E (G->self)->target);
	Ent (m).set (&qfields::killtarget, E (G->self)->killtarget);
	Ent (m).set (&qfields::spawnflags, E (G->self)->spawnflags);
	bi::setorigin (Ent (m), E (G->self)->origin);
	int oself = G->self.ofs ();
	G->self = Ent (m);
	QCALLD (E (oself)->spawnfunction);
	G->self = Ent (oself);
	if ((float)((int)E (m)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		qc::WriteByte (to::everyone (), qk::SVC_UPDATESTAT);
		qc::WriteByte (to::everyone (), qk::STAT_TOTALMONSTERS);
		qc::WriteLong (to::everyone (), G->total_monsters);
	}
	qc::spawn_tfog (E (m)->origin);
	// (its last one)
	game::self ().set (&qfields::enemy, Ent (m));
}

// vr_quoth.qc:204
void VR_Quoth_SpawnerThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_SpawnerThink);
	const Ent self = game::self ();
	qc::VR_Quoth_SpawnOne ();
	self.set (&qfields::cnt, self->cnt - 1.0f);
	if (self->cnt > 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::VR_Quoth_SpawnerThink));
		self.set (&qfields::nextthink, G->time + self->wait);
	}
}

// vr_quoth.qc:215
void VR_Quoth_SpawnerUse ()
{
	const FnFrame frame (fnum::VR_Quoth_SpawnerUse);
	const Ent self = game::self ();
	self.set (&qfields::cnt, self->count);
	qc::VR_Quoth_SpawnerThink ();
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
	if (!self->spawnfunction)
	{
		// (its monster unknown: the engine said which)
		bi::remove (self);
		return;
	}
	if (self->count <= 0.0f)
	{
		self.set (&qfields::count, 3.0f);
	}
	if (self->wait <= 0.0f)
	{
		self.set (&qfields::wait, 0.300000012f);
	}
	if (QCPP_SEQ (self->spawnclassname, qstr::empty))
	{
		// (the engine names it from spawnfunction: pr_edict.c ED_ParseEdict)
		self.set (&qfields::spawnclassname, qstr::monster);
	}
	self.set (&qfields::use, game::Fn (fnum::VR_Quoth_SpawnerUse));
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
	qc::info_multispawn (self);
}

// vr_quoth.qc:250
void ad_monster_deathguard ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_deathguard);
	const Ent self = game::self ();
	self.set (&qfields::classname, qstr::monster_death_guard);
	qc::ad_monster_death_guard ();
}

// vr_quoth.qc:253
void ad_mapobject_grill64 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mapobject_grill64);
	game::self ().set (&qfields::model, qstr::progs_grill64_spr);
	qc::ad_mapobject_custom ();
}

// vr_quoth.qc:254
void ad_mapobject_grill128 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mapobject_grill128);
	game::self ().set (&qfields::model, qstr::progs_grill128_spr);
	qc::ad_mapobject_custom ();
}

// vr_quoth.qc:257
void ad_ambient_driveshaft (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_driveshaft);
	self.set (&qfields::noise, qstr::necros_drivshft_wav);
	qc::ad_ambient_custom_loop (self);
}

// vr_quoth.qc:258
void ad_ambient_thrum (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ambient_thrum);
	self.set (&qfields::noise, qstr::ambience_thrum_wav);
	qc::ad_ambient_custom_loop (self);
}

// vr_quoth.qc:261
void ad_misc_biobox_l ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_biobox_l);
	qc::ad_misc_explobox ();
}

// vr_quoth.qc:262
void ad_misc_biobox_s ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_biobox_s);
	qc::ad_misc_explobox2 ();
}

// vr_quoth.qc:263
void ad_misc_plasmabox_l ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_plasmabox_l);
	qc::ad_misc_explobox ();
}

// vr_quoth.qc:264
void ad_misc_plasmabox_s ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_plasmabox_s);
	qc::ad_misc_explobox2 ();
}

// vr_quoth.qc:268
void ad_info_rubble (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_rubble);
	float ternary, ternary_77500;
	if (!QI (self->style))
	{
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
	qc::ad_func_breakable_spawner (self);
}

// vr_quoth.qc:276
void ad_info_command_spawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_info_command_spawn);
	qc::ad_info_command (self);
}

// vr_quoth.qc:277
void ad_trigger_command_contact (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_command_contact);
	bi::remove (self);
}

// vr_quoth.qc:280
void ad_item_flashlight (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_flashlight);
	bi::remove (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
