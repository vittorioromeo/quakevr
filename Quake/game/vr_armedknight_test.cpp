// vr_armedknight_test.cpp -- the game code of QuakeC's vr_armedknight_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/orig_mon_hknight.h"
#include "decls/orig_mon_knight.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr_arena.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_mg3.h"
#include "gview/vr_armedknight_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AKNT_Dk = 21222;
constexpr int VR_AKNT_Flag = 21223;
constexpr int VR_AKNT_Name = 21224;
constexpr int VR_AKNT_Spells = 21225;
constexpr int VR_AKNT_Spawn = 21226;
constexpr int VR_AKNT_Lying = 21227;
constexpr int VR_AKNT_Disarm = 21228;
constexpr int VR_AKNT_Frame = 21229;
constexpr int VR_KMT_TargetUse = 21230;
constexpr int VR_KMT_IsKnight = 21231;
constexpr int VR_KMT_Armed = 21232;
constexpr int VR_KMT_ExpectArmed = 21233;
constexpr int VR_KMT_Census = 21234;
constexpr int VR_KMT_SpawnArmed = 21235;
constexpr int VR_KMT_TargetKnight = 21236;
constexpr int VR_KMT_Deferred = 21237;
constexpr int VR_KMT_Nearest = 21238;
constexpr int VR_KMT_Lying = 21239;
constexpr int VR_KMT_OnlyGuns = 21240;
constexpr int VR_KMT_Rest = 21241;
constexpr int VR_KMT_Infight = 21242;
constexpr int VR_KMT_DisarmGun = 21243;
constexpr int VR_KMT_Frame = 21244;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_death_knight_spawned_with_a {73816}; // "a death knight spawned with a shotgun holds it (%g), wear..."
constexpr game::StrImm a_knight_spawned_with_a_shotgun {73815}; // "a knight spawned with a shotgun holds it (%g), wears the ..."
constexpr game::StrImm a_knight_spawned_with_its_sword {73832}; // "a knight spawned with its sword takes no gun up (%g)"
constexpr game::StrImm a_knight_to_try_none_armed {73839}; // "a knight to try: none armed on this map"
constexpr game::StrImm a_map_s_knight_disarmed_leaves {73840}; // "a map's knight, disarmed, leaves the gun %.0f away for %...."
constexpr game::StrImm a_wave_s_armed_death_knight {73829}; // "a wave's armed death knight given a shotgun: holds %g, ta..."
constexpr game::StrImm a_wave_s_armed_knight_given {73825}; // "a wave's armed knight given a shotgun: holds %g, takes gu..."
constexpr game::StrImm an_arena_wave_s_death_knight {73821}; // "an arena wave's death knight: armed %g, holds %g (the sword)"
constexpr game::StrImm an_arena_wave_s_knight_armed {73817}; // "an arena wave's knight: armed %g, holds %g (the sword)"
constexpr game::StrImm armed_g_plain_g_deferred_g {73813}; // " armed %g plain %g deferred %g wrong %g\n"
constexpr game::StrImm control_with_vr_agknight_ranged_pickup {
    73841}; // "control: with vr_agknight_ranged_pickup 1 it takes it in ..."
constexpr game::StrImm death_knight {59054}; // "death knight"
constexpr game::StrImm death_knight_a_shotgun_0f_away {73843}; // "death knight: a shotgun %.0f away (%.0f up), it reaches i..."
constexpr game::StrImm death_knight_spell_cast_g_fireballs {73803}; // "death knight spell: cast %g fireballs at %.0f in %.1f s%s..."
constexpr game::StrImm death_knight_spell_from_his_off {73804}; // "death knight spell from his off hand's palm: by %g, %.1f ..."
constexpr game::StrImm death_knight_with_a_gun_a {73808}; // "death knight with a gun: a fresh one's first cast %.2f..%..."
constexpr game::StrImm death_knight_with_a_gun_ready {73809}; // "death knight with a gun: ready he casts (%g), then fires ..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm func_door {56900}; // "func_door"
constexpr game::StrImm infighting_hurt_by_a_knight_a {73830}; // "infighting: hurt by a knight, a knight stays off it (%g, ..."
constexpr game::StrImm infighting_hurt_by_an_ogre_a {73831}; // "infighting: hurt by an ogre, a knight turns on it (enemy %s)"
constexpr game::StrImm knight {55675}; // "knight"
constexpr game::StrImm knight_death_its_sword_fell_once {73806}; // "knight death: its sword fell once (%g lying), dead (%g)"
constexpr game::StrImm knight_disarm_empty_handed_g_its {73798}; // "knight disarm: empty-handed (%g), its sword lying by it (%g)"
constexpr game::StrImm knight_re_arm_took_up_g {73805}; // "knight re-arm: took up %g in %.1f s%s"
constexpr game::StrImm knight_spawn_its_sword_1f_from {73801}; // "knight spawn: its sword %.1f from its hand"
constexpr game::StrImm knight_swing_hurt_you_g_in {73802}; // "knight swing: hurt you %g in %.1f s%s, holding %g"
constexpr game::StrImm knightmap_s_otherflags_g {73811}; // "knightmap: %s otherflags %g"
constexpr game::StrImm knightmap_wrong_s_at_v_health {73810}; // "knightmap: wrong: %s at %v health %g dead %g flags %g mod..."
constexpr game::StrImm knightspike {55222}; // "knightspike"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monsters_g_knights_g_dknights_g {73812}; // " monsters %g knights %g dknights %g"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm near_s_s_0f {73807}; // "  near: %s %s %.0f"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm path_corner {55363}; // "path_corner"
constexpr game::StrImm progs_hknight_mdl {55472}; // "progs/hknight.mdl"
constexpr game::StrImm progs_knight_mdl {55473}; // "progs/knight.mdl"
constexpr game::StrImm progs_vr {73838}; // "progs/vr"
constexpr game::StrImm progs_vrhknight_mdl {57945}; // "progs/vrhknight.mdl"
constexpr game::StrImm progs_vrknight_mdl {57934}; // "progs/vrknight.mdl"
constexpr game::StrImm s_armed_by_the_rule_g {73814}; // "%s: armed by the rule (%g armed, %g plain, %g wrong), swo..."
constexpr game::StrImm s_armed_g_with_target_s {73835}; // "%s (armed %g) with target %s killed; its %s, state %g -> %g"
constexpr game::StrImm s_none_with_a_target_that {73834}; // "%s: none with a target that is no path: the kill not run"
constexpr game::StrImm s_off_a_plain_one_armed {73799}; // "%s off: a plain one (armed %g, model %s)"
constexpr game::StrImm s_on_armed_g_kind_g {73800}; // "%s on: armed (%g), kind %g, model %s, a sword (%g)"
constexpr game::StrImm test_206 {73833}; // "test 206"
constexpr game::StrImm test_95 {73797}; // "test 95"
constexpr game::StrImm the_kill_counted_g_g_its {73836}; // "the kill: counted (%g -> %g), its target used (%g times),..."
constexpr game::StrImm the_setting_g_a_death_knight {73844}; // "the setting %g: a death knight spawned with a shotgun, di..."
constexpr game::StrImm the_setting_g_a_knight_spawned {73842}; // "the setting %g: a knight spawned with a shotgun, disarmed..."
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm timed_out {61011}; // " (timed out)"
constexpr game::StrImm vr_agdknight {51213}; // "vr_agdknight"
constexpr game::StrImm vr_agknight {51215}; // "vr_agknight"
constexpr game::StrImm vr_agknight_ranged_pickup {51216}; // "vr_agknight_ranged_pickup"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm woken_by_its_trigger_s_model {73837}; // "woken by its trigger: %s, model %s, its sword's model %s,..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedknight_test.qc:28
float VR_AKNT_Dk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKNT_Dk);
	// float() VR_AKNT_Dk = { return rint(cvar_hget(cvarh_vr_agrunt_test_kind)) == VR_AM_DKNIGHT; };
	return qbi::rint (qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind)) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
}

// vr_armedknight_test.qc:29
Str VR_AKNT_Flag ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKNT_Flag);
	int ternary;
	bool t0;
	// string() VR_AKNT_Flag = { return VR_AKNT_Dk() ? "vr_agdknight" : "vr_agknight"; };
	t0 = qc::VR_AKNT_Dk () != 0.0f;
	if (t0)
	{
		ternary = qstr::vr_agdknight.id ();
		return Str (ternary);
	}
	ternary = qstr::vr_agknight.id ();
	return Str (ternary);
}

// vr_armedknight_test.qc:30
Str VR_AKNT_Name ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKNT_Name);
	int ternary;
	bool t0;
	// string() VR_AKNT_Name = { return VR_AKNT_Dk() ? "death knight" : "knight"; };
	t0 = qc::VR_AKNT_Dk () != 0.0f;
	if (t0)
	{
		ternary = qstr::death_knight.id ();
		return Str (ternary);
	}
	ternary = qstr::knight.id ();
	return Str (ternary);
}

// vr_armedknight_test.qc:34
float VR_AKNT_Spells (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKNT_Spells);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, "knightspike");
	e = bi::find (G->world, fld::classname, qstr::knightspike).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// n = n + (e.owner == g);
		n = n + (E (e)->owner == g_);
		// e = find(e, classname, "knightspike");
		e = bi::find (Ent (e), fld::classname, qstr::knightspike).ofs ();
	}
	// }
	// return n;
	return n;
}

// vr_armedknight_test.qc:47
Ent VR_AKNT_Spawn (float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKNT_Spawn);
	float t1;
	int p, oldself, ternary, g_;
	glm::vec3 fw, at;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// vector fw = v_forward;
	fw = G->v_forward;
	// fw_z = 0;
	fw.z = 0.0f;
	// fw = normalize(fw);
	fw = qbi::normalize (fw);
	// traceline(p.origin, p.origin + fw * dist, TRUE, p);
	bi::traceline (E (p)->origin, E (p)->origin + (fw * dist), G->TRUE_, Ent (p));
	// vector at = trace_endpos - fw * 24;
	at = G->trace_endpos - (fw * 24.0f);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// self.classname = VR_AKNT_Dk() ? "monster_hell_knight" : "monster_knight";
	t1 = qc::VR_AKNT_Dk () != 0.0f;
	if (QI (t1))
	{
		ternary = qstr::monster_hell_knight.id ();
	}
	else
	{
		ternary = qstr::monster_knight.id ();
	}
	game::self ().set (&qfields::classname, game::Str (ternary));
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.angles_y = vectoyaw(p.origin - at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 740045, F (OFS_RETURN));
	// if(VR_AKNT_Dk())
	t1 = qc::VR_AKNT_Dk () != 0.0f;
	if (QI (t1))
	{
		// monster_hell_knight();
		qc::monster_hell_knight ();
		// else
		// monster_knight();
	}
	else
	{
		qc::monster_knight ();
		// entity g = self;
	}
	g_ = G->self.ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// return g;
	return Ent (g_);
}

// vr_armedknight_test.qc:75
float VR_AKNT_Lying (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKNT_Lying);
	float n;
	int e;
	bool t0;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, "thrown_weapon");
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(vlen(e.origin - at) < 200) // (a dying one throws it 150 away)
		t0 = qbi::vlen (E (e)->origin - at) < 200.0f;
		if (t0)
		{
			// n = n + 1;
			n = n + 1.0f;
		}
		// e = find(e, classname, "thrown_weapon");
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// }
	// return n;
	return n;
}

// vr_armedknight_test.qc:91
void VR_AKNT_Disarm (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKNT_Disarm);
	float t2 = F (87718); // (read before written on a path: the VM's slot)
	int p, t0, t1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// p.health = 100;
	Ent (p).set (&qfields::health, 100.0f);
	// p.flags = p.flags | FL_NOTARGET;
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
	// g.enemy = world;
	g_.set (&qfields::enemy, G->world);
	// makevectors(g.angles);
	bi::makevectors (E (g_)->angles);
	// VR_AG_Disarm(g, v_right, 120, "test 95");
	qc::VR_AG_Disarm (g_, G->v_right, 120.0f, qstr::test_95);
	// VR_AKNT_Lying(g.origin)), !g.vr_ag_prop && VR_AKNT_Lying(g.origin) == 1);
	F (OFS_RETURN) = qc::VR_AKNT_Lying (E (g_)->origin);
	bi::sprintf (qstr::knight_disarm_empty_handed_g_its, E (g_)->vr_ag_wid, F (OFS_RETURN));
	t0 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
	t1 = QI (F (OFS_RETURN));
	if (t0)
	{
		t2 = qc::VR_AKNT_Lying (E (g_)->origin) == 1.0f;
	}
	qc::VR_AGT_Check (Str (t1), float (QF (t0) && t2));
	// vr_aknt_case = 3;
	G->vr_aknt_case = 3.0f;
	// vr_aknt_t0 = time;
	G->vr_aknt_t0 = G->time;
	// };
}

// vr_armedknight_test.qc:105
void VR_AKNT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AKNT_Frame);
	float t, ternary_77503, d, ternary_77506, ahead, out, ternary_77520, er, cd, k, least, most, early, now, again, t0, t1;
	int t2 = I (77536); // (read before written on a path: the VM's slot)
	int p, g_, ternary, ternary_77504, ternary_77507, ternary_77511, ternary_77521, e;
	glm::vec3 dir, mid, tw, v0;
	bool t5;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float t = time - vr_aknt_t0;
	t = G->time - G->vr_aknt_t0;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_aknt_case == 0)
		if (G->vr_aknt_case == 0.0f)
		{
			// vr_aknt_home = p.origin;
			G->vr_aknt_home = E (p)->origin;
			// vr_aknt_flag0 = cvar(VR_AKNT_Flag());
			G->vr_aknt_flag0 = bi::cvar (Str (QI (qc::VR_AKNT_Flag ().bits ())));
			// VR_AGT_ClearWeapons();
			qc::VR_AGT_ClearWeapons ();
			// cvar_set(VR_AKNT_Flag(), "0");
			bi::cvar_set (Str (QI (qc::VR_AKNT_Flag ().bits ())), qstr::n0);
			// g = VR_AKNT_Spawn(90);
			g_ = qc::VR_AKNT_Spawn (90.0f).ofs ();
			// VR_AGT_Check(sprintf("%s off: a plain one (armed %g, model %s)", VR_AKNT_Name(), g.vr_ag, g.model),
			I (OFS_RETURN) = qc::VR_AKNT_Name ().id ();
			bi::sprintf (qstr::s_off_a_plain_one_armed, F (OFS_RETURN), E (g_)->vr_ag, E (g_)->model.bits ());
			// !g.vr_ag && g.model == (VR_AKNT_Dk() ? "progs/hknight.mdl" : "progs/knight.mdl"));
			t0 = !E (g_)->vr_ag;
			t1 = F (OFS_RETURN);
			if (QI (t0))
			{
				t2 = E (g_)->model.id ();
				t5 = qc::VR_AKNT_Dk () != 0.0f;
				if (t5)
				{
					ternary = qstr::progs_hknight_mdl.id ();
				}
				else
				{
					ternary = qstr::progs_knight_mdl.id ();
				}
				t2 = QI (QCPP_SEQ (t2, ternary));
			}
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
			// remove(g);
			bi::remove (Ent (g_));
			// cvar_set(VR_AKNT_Flag(), "1");
			bi::cvar_set (Str (QI (qc::VR_AKNT_Flag ().bits ())), qstr::n1);
			// p.flags = p.flags | FL_NOTARGET;
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
			// vr_agt_grunt = g = VR_AKNT_Spawn(90);
			I (OFS_RETURN) = qc::VR_AKNT_Spawn (90.0f).ofs ();
			g_ = I (OFS_RETURN);
			G->vr_agt_grunt = Ent (I (OFS_RETURN));
			// VR_AGT_Check(sprintf("%s on: armed (%g), kind %g, model %s, a sword (%g)", VR_AKNT_Name(), g.vr_ag,
			I (OFS_RETURN) = qc::VR_AKNT_Name ().id ();
			// g.vr_ag_kind, g.model, g.vr_ag_wid), g.vr_ag &&
			bi::sprintf (qstr::s_on_armed_g_kind_g,
			             F (OFS_RETURN),
			             E (g_)->vr_ag,
			             E (g_)->vr_ag_kind,
			             E (g_)->model.bits (),
			             E (g_)->vr_ag_wid);
			t0 = E (g_)->vr_ag;
			t1 = F (OFS_RETURN);
			t2 = QI (t0 != 0.0f);
			if (t2)
			{
				// g.vr_ag_kind == (VR_AKNT_Dk() ? VR_AM_DKNIGHT : VR_AM_KNIGHT) &&
				t2 = QI (E (g_)->vr_ag_kind);
				t5 = qc::VR_AKNT_Dk () != 0.0f;
				if (t5)
				{
					ternary_77503 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				}
				else
				{
					ternary_77503 = G->VR_ATT_DAGGER_;
				}
				t2 = QI (QF (t2) == ternary_77503);
			}
			t0 = t0 && QF (t2);
			if (QI (t0))
			{
				// g.model == (VR_AKNT_Dk() ? "progs/vrhknight.mdl" : "progs/vrknight.mdl") &&
				t2 = E (g_)->model.id ();
				t5 = qc::VR_AKNT_Dk () != 0.0f;
				if (t5)
				{
					ternary_77504 = qstr::progs_vrhknight_mdl.id ();
				}
				else
				{
					ternary_77504 = qstr::progs_vrknight_mdl.id ();
				}
				t2 = QI (QCPP_SEQ (t2, ternary_77504));
			}
			t0 = t0 && QF (t2);
			if (QI (t0))
			{
				// g.vr_ag_wid == WID_SWORD && g.vr_ag_prop != world);
				t2 = QI (E (g_)->vr_ag_wid == 13.0f);
			}
			t0 = t0 && QF (t2);
			if (QI (t0))
			{
				t2 = QI (E (g_)->vr_ag_prop != G->world);
			}
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
			// vr_aknt_case = 1;
			G->vr_aknt_case = 1.0f;
			// vr_aknt_t0 = time;
			G->vr_aknt_t0 = G->time;
			// vr_agt_step = 1;
			G->vr_agt_step = 1.0f;
		}
		// return;
		return;
	}
	// if(vr_aknt_case == 1)
	if (G->vr_aknt_case == 1.0f)
	{
		// if(t < 0.5)
		if (t < 0.5f)
		{
			// return; // (its pose sent, its sword placed)
			return;
		}
		// float d = g.vr_ag_prop ? vlen(g.vr_ag_prop.origin - VR_AM_Hand(g)) : 999;
		if (E (g_)->vr_ag_prop)
		{
			v0 = E (E (g_)->vr_ag_prop)->origin;
			t0 = qbi::vlen (v0 - qc::VR_AM_Hand (Ent (g_)));
			ternary_77506 = t0;
		}
		else
		{
			ternary_77506 = 999.0f;
		}
		d = ternary_77506;
		// VR_AGT_Check(sprintf("knight spawn: its sword %.1f from its hand", d), d < 16);
		bi::sprintf (qstr::knight_spawn_its_sword_1f_from, d);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (d < 16.0f));
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// p.health = 1000;
		Ent (p).set (&qfields::health, 1000.0f);
		// vr_aknt_hp = p.health;
		G->vr_aknt_hp = E (p)->health;
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// vr_aknt_case = 2;
		G->vr_aknt_case = 2.0f;
		// vr_aknt_t0 = time;
		G->vr_aknt_t0 = G->time;
		// return;
		return;
	}
	// if(vr_aknt_case == 2)
	if (G->vr_aknt_case == 2.0f)
	{
		// if(p.health < vr_aknt_hp || t > 15)
		if ((E (p)->health < G->vr_aknt_hp) || (t > 15.0f))
		{
			// VR_AGT_Check(sprintf("knight swing: hurt you %g in %.1f s%s, holding %g", vr_aknt_hp - p.health, t,
			t0 = G->vr_aknt_hp - E (p)->health;
			// t > 15 ? " (timed out)" : "", g.vr_ag_wid), p.health < vr_aknt_hp && g.vr_ag_wid == WID_SWORD);
			if (t > 15.0f)
			{
				ternary_77507 = qstr::timed_out.id ();
			}
			else
			{
				ternary_77507 = qstr::empty.id ();
			}
			bi::sprintf (qstr::knight_swing_hurt_you_g_in, t0, t, ternary_77507, E (g_)->vr_ag_wid);
			t0 = E (p)->health < G->vr_aknt_hp;
			t1 = F (OFS_RETURN);
			if (QI (t0))
			{
				t2 = QI (E (g_)->vr_ag_wid == 13.0f);
			}
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
			// if(VR_AKNT_Dk())
			t0 = qc::VR_AKNT_Dk () != 0.0f;
			if (QI (t0))
			{
				// vector dir = normalize(g.origin - p.origin);
				dir = qbi::normalize (E (g_)->origin - E (p)->origin);
				// dir_z = 0;
				dir.z = 0.0f;
				// traceline(g.origin, g.origin + dir * 360, TRUE, g);
				bi::traceline (E (g_)->origin, E (g_)->origin + (dir * 360.0f), G->TRUE_, Ent (g_));
				// setorigin(g, trace_endpos - dir * 32);
				bi::setorigin (Ent (g_), G->trace_endpos - (dir * 32.0f));
				// g.angles_y = vectoyaw(p.origin - g.origin);
				bi::vectoyaw (E (p)->origin - E (g_)->origin);
				QSETF (g_, fld::angles_y, 740309, F (OFS_RETURN));
				// p.health = 1000;
				Ent (p).set (&qfields::health, 1000.0f);
				// vr_aknt_case = 6;
				G->vr_aknt_case = 6.0f;
				// vr_aknt_t0 = time;
				G->vr_aknt_t0 = G->time;
				// return;
				return;
			}
			// VR_AKNT_Disarm(g);
			qc::VR_AKNT_Disarm (Ent (g_));
		}
		// return;
		return;
	}
	// if(vr_aknt_case == 6)
	if (G->vr_aknt_case == 6.0f)
	{
		// if(VR_AKNT_Spells(g) > 0 || t > 15)
		t0 = qc::VR_AKNT_Spells (Ent (g_)) > 0.0f;
		if (t0 || (t > 15.0f))
		{
			// VR_AKNT_Spells(g), vlen(g.origin - p.origin), t, t > 15 ? " (timed out)" : "", g.vr_ag_wid),
			F (OFS_RETURN) = qc::VR_AKNT_Spells (Ent (g_));
			t0 = F (OFS_RETURN);
			t2 = QI (qbi::vlen (E (g_)->origin - E (p)->origin));
			if (t > 15.0f)
			{
				ternary_77511 = qstr::timed_out.id ();
			}
			else
			{
				ternary_77511 = qstr::empty.id ();
			}
			bi::sprintf (qstr::death_knight_spell_cast_g_fireballs, t0, t2, t, ternary_77511, E (g_)->vr_ag_wid);
			// VR_AKNT_Spells(g) > 0 && g.vr_ag_wid == WID_SWORD && g.vr_ag_prop != world);
			t0 = F (OFS_RETURN);
			t1 = qc::VR_AKNT_Spells (Ent (g_)) > 0.0f;
			if (QI (t1))
			{
				t2 = QI (E (g_)->vr_ag_wid == 13.0f);
			}
			t1 = t1 && QF (t2);
			if (QI (t1))
			{
				t2 = QI (E (g_)->vr_ag_prop != G->world);
			}
			qc::VR_AGT_Check (Str (QI (t0)), float (t1 && QF (t2)));
			// vector mid = g.origin + (g.mins + g.maxs) * 0.5;
			mid = E (g_)->origin + ((E (g_)->mins + E (g_)->maxs) * 0.5f);
			// vector tw = p.origin - g.origin;
			tw = E (p)->origin - E (g_)->origin;
			// tw_z = 0;
			tw.z = 0.0f;
			// float ahead = (vr_am_cast_org - mid) * normalize(tw);
			v0 = G->vr_am_cast_org - mid;
			ahead = qdot (v0, qbi::normalize (tw));
			// float out = vr_am_cast_grip != '0 0 0' ? vlen(vr_am_cast_org - vr_am_cast_grip) : 0;
			if (qvne (G->vr_am_cast_grip, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				t0 = qbi::vlen (G->vr_am_cast_org - G->vr_am_cast_grip);
				ternary_77520 = t0;
			}
			else
			{
				ternary_77520 = 0.0f;
			}
			out = ternary_77520;
			// "his middle, %g fireballs", vr_am_cast_by, out, ahead, vr_am_cast_shots),
			bi::sprintf (qstr::death_knight_spell_from_his_off, G->vr_am_cast_by, out, ahead, G->vr_am_cast_shots);
			// vr_am_casts > 0 && vr_am_cast_by == 4 && out > 8 && ahead > 8);
			t0 = (G->vr_am_casts > 0.0f) && (G->vr_am_cast_by == 4.0f);
			t0 = t0 && (out > 8.0f);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && (ahead > 8.0f)));
			// VR_AKNT_Disarm(g);
			qc::VR_AKNT_Disarm (Ent (g_));
		}
		// return;
		return;
	}
	// if(vr_aknt_case == 3)
	if (G->vr_aknt_case == 3.0f)
	{
		// if(g.vr_ag_prop || t > 15)
		if (E (g_)->vr_ag_prop.bits () || (t > 15.0f))
		{
			// VR_AGT_Check(sprintf("knight re-arm: took up %g in %.1f s%s", g.vr_ag_wid, t, t > 15 ? " (timed out)" : ""),
			if (t > 15.0f)
			{
				ternary_77521 = qstr::timed_out.id ();
			}
			else
			{
				ternary_77521 = qstr::empty.id ();
			}
			bi::sprintf (qstr::knight_re_arm_took_up_g, E (g_)->vr_ag_wid, t, ternary_77521);
			// g.vr_ag_wid == WID_SWORD);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (E (g_)->vr_ag_wid == 13.0f));
			// T_Damage(g, p, p, g.health + 10); // (dies, not gibbed)
			qc::T_Damage (Ent (g_), Ent (p), Ent (p), E (g_)->health + 10.0f);
			// vr_aknt_case = 4;
			G->vr_aknt_case = 4.0f;
			// vr_aknt_t0 = time;
			G->vr_aknt_t0 = G->time;
		}
		// return;
		return;
	}
	// if(vr_aknt_case == 4)
	if (G->vr_aknt_case == 4.0f)
	{
		// if(g.health > 0 && t < 5)
		if ((E (g_)->health > 0.0f) && (t < 5.0f))
		{
			// T_Damage(g, p, p, g.health + 10); // (its armour, rolled by the skill, took some of the blow)
			qc::T_Damage (Ent (g_), Ent (p), Ent (p), E (g_)->health + 10.0f);
			// vr_aknt_t0 = time;
			G->vr_aknt_t0 = G->time;
			// return;
			return;
		}
		// if(t < 0.3)
		if (t < 0.300000012f)
		{
			// if(g.health > 0)
			if (E (g_)->health > 0.0f)
			{
				// T_Damage(g, p, p, g.health + 10);
				qc::T_Damage (Ent (g_), Ent (p), Ent (p), E (g_)->health + 10.0f);
			}
			// return;
			return;
		}
		// VR_AGT_Check(sprintf("knight death: its sword fell once (%g lying), dead (%g)", VR_AKNT_Lying(g.origin),
		F (OFS_RETURN) = qc::VR_AKNT_Lying (E (g_)->origin);
		// g.health), VR_AKNT_Lying(g.origin) == 1 && g.health <= 0);
		bi::sprintf (qstr::knight_death_its_sword_fell_once, F (OFS_RETURN), E (g_)->health);
		t0 = F (OFS_RETURN);
		t1 = qc::VR_AKNT_Lying (E (g_)->origin) == 1.0f;
		if (QI (t1))
		{
			t2 = QI (E (g_)->health <= 0.0f);
		}
		qc::VR_AGT_Check (Str (QI (t0)), float (t1 && QF (t2)));
		// if(VR_AKNT_Lying(g.origin) != 1)
		t0 = qc::VR_AKNT_Lying (E (g_)->origin) != 1.0f;
		if (QI (t0))
		{
			// entity e = findradius(g.origin, 300);
			RadiusList inRange (E (g_)->origin, 300.0f);
			e = inRange.next ();
			// while(e)
			for (;;)
			{
				frame.loop ();
				if (!e)
					break;
				// VR_AGT_Print(sprintf("  near: %s %s %.0f", e.classname, e.model, vlen(e.origin - g.origin)));
				F (OFS_RETURN) = qbi::vlen (E (e)->origin - E (g_)->origin);
				qc::VR_AGT_Print (Str (QI (
				    bi::sprintf (qstr::near_s_s_0f, E (e)->classname.bits (), E (e)->model.bits (), F (OFS_RETURN)).bits ())));
				// e = e.chain;
				e = inRange.next ();
			}
			// }
		}
		// if(VR_AKNT_Dk())
		t0 = qc::VR_AKNT_Dk () != 0.0f;
		if (QI (t0))
		{
			// float er = enemy_range;
			er = G->enemy_range;
			// enemy_range = RANGE_MID;
			G->enemy_range = G->VR_ATT_DAGGER_;
			// float cd = max(1, cvar_hget(cvarh_vr_agdknight_cast_cooldown));
			cd = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agdknight_cast_cooldown));
			// float least = 999999;
			least = 999999.0f;
			// float most = -1;
			most = -1.0f;
			// float early = 0;
			early = 0.0f;
			// for(k = 0; k < 500; k++)
			k = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(k < 500.0f))
					break;
				// g.vr_ag_cast_ready = 0;
				Ent (g_).set (&qfields::vr_ag_cast_ready, 0.0f);
				// early = early + VR_AM_GunCasts(g);
				early = early + qc::VR_AM_GunCasts (Ent (g_));
				// least = min(least, g.vr_ag_cast_ready - time);
				least = qbi::min_ (least, E (g_)->vr_ag_cast_ready - G->time);
				// most = max(most, g.vr_ag_cast_ready - time);
				most = qbi::max_ (most, E (g_)->vr_ag_cast_ready - G->time);
				// }
				k = k + 1.0f;
			}
			// least, most, cd, early), least >= 0 && most <= cd && least < 0.1 * cd && most > 0.9 * cd && early <= 5);
			bi::sprintf (qstr::death_knight_with_a_gun_a, least, most, cd, early);
			t1 = F (OFS_RETURN);
			t2 = QI (most <= cd);
			t0 = (least >= 0.0f) && QF (t2);
			if (QI (t0))
			{
				t2 = QI (least < (0.100000001f * cd));
			}
			t0 = t0 && QF (t2);
			if (QI (t0))
			{
				t2 = QI (most > (0.899999976f * cd));
			}
			t0 = t0 && QF (t2);
			t2 = QI (early <= 5.0f);
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
			// g.vr_ag_cast_ready = time;
			Ent (g_).set (&qfields::vr_ag_cast_ready, G->time);
			// float now = VR_AM_GunCasts(g);
			now = qc::VR_AM_GunCasts (Ent (g_));
			// float again = VR_AM_GunCasts(g);
			again = qc::VR_AM_GunCasts (Ent (g_));
			// now, again, g.vr_ag_cast_ready - time), now && !again && fabs(g.vr_ag_cast_ready - time - cd) < 0.01);
			t0 = bi::sprintf (qstr::death_knight_with_a_gun_ready, now, again, E (g_)->vr_ag_cast_ready - G->time).bits ();
			t1 = now && (!again);
			if (QI (t1))
			{
				t2 = QI (qbi::fabs ((E (g_)->vr_ag_cast_ready - G->time) - cd) < 0.00999999978f);
			}
			qc::VR_AGT_Check (Str (QI (t0)), float (t1 && QF (t2)));
			// enemy_range = er;
			G->enemy_range = er;
		}
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// setorigin(p, vr_aknt_home);
		bi::setorigin (Ent (p), G->vr_aknt_home);
		// cvar_set(VR_AKNT_Flag(), ftos(vr_aknt_flag0));
		t0 = qc::VR_AKNT_Flag ().bits ();
		bi::cvar_set (Str (QI (t0)), Str (QI (bi::ftos (G->vr_aknt_flag0).bits ())));
		// vr_aknt_case = 0;
		G->vr_aknt_case = 0.0f;
		// vr_agt_step = 0;
		G->vr_agt_step = 0.0f;
		// vr_agt_grunt = world;
		G->vr_agt_grunt = G->world;
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}

// vr_armedknight_test.qc:302
void VR_KMT_TargetUse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_TargetUse);
	// vr_kmt_fired = vr_kmt_fired + 1;
	G->vr_kmt_fired = G->vr_kmt_fired + 1.0f;
	// self.use = vr_kmt_keep.use;
	game::self ().set (&qfields::use, E (G->vr_kmt_keep)->use);
	// self.use();
	QCALLD (E (G->self)->use);
	// };
}

// vr_armedknight_test.qc:308
float VR_KMT_IsKnight (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_IsKnight);
	int t1 = I (87717); // (read before written on a path: the VM's slot)
	int t0;
	// float(entity e) VR_KMT_IsKnight = { return e.classname == "monster_knight" || e.classname == "monster_hell_knight"; };
	t0 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_knight));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_hell_knight));
	}
	return QF (t0) || QF (t1);
}

// vr_armedknight_test.qc:309
float VR_KMT_Armed (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_Armed);
	float ternary;
	// float(entity e) VR_KMT_Armed = { return e.vr_ag ? TRUE : FALSE; };
	if (E (e)->vr_ag != 0.0f)
	{
		ternary = G->TRUE_;
		return ternary;
	}
	ternary = G->cVR_OffHand;
	return ternary;
}

// vr_armedknight_test.qc:312
float VR_KMT_ExpectArmed (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_ExpectArmed);
	float ternary, t1;
	int t0;
	// if(!cvar_hget(e.classname == "monster_knight" ? cvarh_vr_agknight : cvarh_vr_agdknight) ||
	if (QCPP_SEQ (E (e)->classname, qstr::monster_knight))
	{
		ternary = G->cvarh_vr_agknight;
	}
	else
	{
		ternary = G->cvarh_vr_agdknight;
	}
	t0 = QI (!qbi::cvar_hget (ternary));
	// e.vr_mg3_infected || !VR_AGR_InScope() || VR_AGR_ADVariant(e))
	t1 = E (e)->vr_mg3_infected;
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = !qc::VR_AGR_InScope ();
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		F (OFS_RETURN) = qc::VR_AGR_ADVariant (e);
	}
	if (QF (t0) || F (OFS_RETURN))
	{
		// return FALSE;
		return 0.0f;
	}
	// return VR_OtherFlags() || !(e.spawnflags & (2 | SPAWNFLAG_TRIGGER_SPAWN | SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE));
	t0 = QI (qc::VR_OtherFlags ());
	t1 = QF (t0) != 0.0f;
	if (!QI (t1))
	{
		t1 = !(float)((int)E (e)->spawnflags & (int)49154.0f);
	}
	return QF (t0) || t1;
}

// vr_armedknight_test.qc:322
void VR_KMT_Census (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_Census);
	float kn, dk, armed, kept, deferred, wrong, notsword, packs, guns, ternary, t0, t1;
	int e;
	// float kn = 0;
	kn = 0.0f;
	// float dk = 0;
	dk = 0.0f;
	// float armed = 0;
	armed = 0.0f;
	// float kept = 0;
	kept = 0.0f;
	// float deferred = 0;
	deferred = 0.0f;
	// float wrong = 0;
	wrong = 0.0f;
	// float notsword = 0;
	notsword = 0.0f;
	// float packs = 0;
	packs = 0.0f;
	// float guns = 0;
	guns = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(VR_KMT_IsKnight(e) && !e.vr_corpse_placed) // (MG's authored bodies wear the names too: vr_mg_corpses.qc)
		t1 = qc::VR_KMT_IsKnight (Ent (e));
		t0 = t1 != 0.0f;
		if (QI (t0))
		{
			t0 = !E (e)->vr_corpse_placed;
		}
		if (t1 && t0)
		{
			// if(e.classname == "monster_knight") { kn = kn + 1; } else { dk = dk + 1; }
			if (QCPP_SEQ (E (e)->classname, qstr::monster_knight))
			{
				kn = kn + 1.0f;
			}
			else
			{
				dk = dk + 1.0f;
				// if(e.vr_ag) { armed = armed + 1; } else { kept = kept + 1; }
			}
			if (E (e)->vr_ag != 0.0f)
			{
				armed = armed + 1.0f;
			}
			else
			{
				kept = kept + 1.0f;
				// if(e.MG_deferred) { deferred = deferred + 1; }
			}
			if (E (e)->MG_deferred != 0.0f)
			{
				deferred = deferred + 1.0f;
			}
			// if(VR_KMT_Armed(e) != (t == 208 ? FALSE : VR_KMT_ExpectArmed(e)))
			t0 = qc::VR_KMT_Armed (Ent (e));
			if (t == 208.0f)
			{
				ternary = G->cVR_OffHand;
			}
			else
			{
				ternary = qc::VR_KMT_ExpectArmed (Ent (e));
			}
			if (t0 != ternary)
			{
				// wrong = wrong + 1;
				wrong = wrong + 1.0f;
				// e.deadflag, e.spawnflags, e.model));
				bi::bprint (bi::sprintf (qstr::knightmap_wrong_s_at_v_health,
				                         E (e)->classname.bits (),
				                         E (e)->origin,
				                         E (e)->health,
				                         E (e)->deadflag,
				                         E (e)->spawnflags,
				                         E (e)->model.bits ()));
			}
			// if(e.vr_ag)
			if (E (e)->vr_ag != 0.0f)
			{
				// if(e.vr_ag_wid != WID_SWORD || !e.vr_ag_prop || e.vr_ag_prop2) { notsword = notsword + 1; }
				t1 = E (e)->vr_ag_wid != 13.0f;
				if (!QI (t1))
				{
					t0 = QCPP_ENOT (E (e)->vr_ag_prop);
				}
				t1 = t1 || t0;
				if (t1 || E (e)->vr_ag_prop2.bits ())
				{
					notsword = notsword + 1.0f;
				}
				// if(e.vr_wp_pack) { packs = packs + 1; }
				if (E (e)->vr_wp_pack)
				{
					packs = packs + 1.0f;
				}
				// if(VR_AM_Takes(e, WID_SHOTGUN)) { guns = guns + 1; }
				t1 = qc::VR_AM_Takes (Ent (e), 4.0f) != 0.0f;
				if (QI (t1))
				{
					guns = guns + 1.0f;
				}
				// e = nextent(e);
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// bprint(sprintf("knightmap: %s otherflags %g", mapname, VR_OtherFlags()));
	F (OFS_RETURN) = qc::VR_OtherFlags ();
	bi::bprint (bi::sprintf (qstr::knightmap_s_otherflags_g, G->mapname, F (OFS_RETURN)));
	// bprint(sprintf(" monsters %g knights %g dknights %g", total_monsters, kn, dk));
	bi::bprint (bi::sprintf (qstr::monsters_g_knights_g_dknights_g, G->total_monsters, kn, dk));
	// bprint(sprintf(" armed %g plain %g deferred %g wrong %g\n", armed, kept, deferred, wrong));
	bi::bprint (bi::sprintf (qstr::armed_g_plain_g_deferred_g, armed, kept, deferred, wrong));
	// mapname, armed, kept, wrong, notsword, packs, guns), wrong == 0 && notsword == 0 && packs == 0 && guns == 0);
	bi::sprintf (qstr::s_armed_by_the_rule_g, G->mapname, armed, kept, wrong, notsword, packs, guns);
	t1 = (wrong == 0.0f) && (notsword == 0.0f);
	t1 = t1 && (packs == 0.0f);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t1 && (guns == 0.0f)));
	// };
}

// vr_armedknight_test.qc:364
Ent VR_KMT_SpawnArmed (float dk, float w, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_SpawnArmed);
	int oldself, g_;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.weapon = w;
	game::self ().set (&qfields::weapon, w);
	// if(dk) { monster_vr_hknight(); } else { monster_vr_knight(); }
	if (dk != 0.0f)
	{
		qc::monster_vr_hknight ();
	}
	else
	{
		qc::monster_vr_knight ();
		// entity g = self;
	}
	g_ = G->self.ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// return g;
	return Ent (g_);
}

// vr_armedknight_test.qc:377
Ent VR_KMT_TargetKnight (float armed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_TargetKnight);
	float t0, t1;
	int e, t;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(VR_KMT_IsKnight(e) && VR_KMT_Armed(e) == armed && e.health > 0 && !e.MG_deferred && e.target != "")
		t0 = qc::VR_KMT_IsKnight (Ent (e));
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = qc::VR_KMT_Armed (Ent (e)) == armed;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (e)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !E (e)->MG_deferred;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = QCPP_SNE (E (e)->target, qstr::empty);
		}
		if (t0 && t1)
		{
			// entity t = find(world, targetname, e.target);
			t = bi::find (G->world, fld::targetname, E (e)->target).ofs ();
			// if(t && t.use && t.classname != "path_corner")
			t0 = QF (t) && E (t)->use.bits ();
			if (QI (t0))
			{
				t1 = QCPP_SNE (E (t)->classname, qstr::path_corner);
			}
			if (t0 && t1)
			{
				// return e;
				return Ent (e);
			}
			// e = nextent(e);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// return world;
	return G->world;
}

// vr_armedknight_test.qc:396
Ent VR_KMT_Deferred ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_Deferred);
	float t0, t1;
	int e;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(VR_KMT_IsKnight(e) && e.vr_ag && e.MG_deferred && e.health > 0)
		t0 = qc::VR_KMT_IsKnight (Ent (e));
		t0 = t0 && E (e)->vr_ag;
		t1 = E (e)->MG_deferred;
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (e)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// return e;
			return Ent (e);
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// return world;
	return G->world;
}

// vr_armedknight_test.qc:411
Ent VR_KMT_Nearest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_Nearest);
	float d, t0, t1;
	int best, e;
	// entity best = world;
	best = G->world.ofs ();
	// float d = 99999;
	d = 99999.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(VR_KMT_IsKnight(e) && e.vr_ag && e.health > 0 && !e.MG_deferred && e.vr_ag_prop && vlen(e.origin - vr_agt_player.origin) < d)
		t0 = qc::VR_KMT_IsKnight (Ent (e));
		t1 = E (e)->vr_ag;
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (e)->health > 0.0f;
		}
		t0 = (t0 && t1) && !E (e)->MG_deferred;
		t1 = E (e)->vr_ag_prop.bits ();
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (e)->origin - E (G->vr_agt_player)->origin) < d;
		}
		if (t0 && t1)
		{
			// best = e;
			best = e;
			// d = vlen(e.origin - vr_agt_player.origin);
			d = qbi::vlen (E (e)->origin - E (G->vr_agt_player)->origin);
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// return best;
	return Ent (best);
}

// vr_armedknight_test.qc:429
Ent VR_KMT_Lying (float w, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_Lying);
	float d;
	int best, e;
	// entity best = world;
	best = G->world.ofs ();
	// float d = 99999;
	d = 99999.0f;
	// entity e = find(world, classname, "thrown_weapon");
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.weapon == w && vlen(e.origin - at) < d)
		if (E (e)->weapon == w && qbi::vlen (E (e)->origin - at) < d)
		{
			// best = e;
			best = e;
			// d = vlen(e.origin - at);
			d = qbi::vlen (E (e)->origin - at);
		}
		// e = find(e, classname, "thrown_weapon");
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// }
	// return best;
	return Ent (best);
}

// vr_armedknight_test.qc:448
void VR_KMT_OnlyGuns ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_OnlyGuns);
	int e, n;
	// entity e = find(world, classname, "thrown_weapon");
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity n = find(e, classname, "thrown_weapon");
		n = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		// if(e.weapon != WID_SHOTGUN)
		if (E (e)->weapon != 4.0f)
		{
			// remove(e);
			bi::remove (Ent (e));
		}
		// e = n;
		e = n;
	}
	// }
	// };
}

// vr_armedknight_test.qc:463
void VR_KMT_Rest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_Rest);
	float t0, t1;
	int t2 = I (77507); // (read before written on a path: the VM's slot)
	int p, g_, oldself;
	glm::vec3 at;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// makevectors([0, p.angles_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// traceline(p.origin, p.origin + v_forward * 220, TRUE, p);
	bi::traceline (E (p)->origin, E (p)->origin + (G->v_forward * 220.0f), G->TRUE_, Ent (p));
	// vector at = trace_endpos - v_forward * 48;
	at = G->trace_endpos - (G->v_forward * 48.0f);
	// entity g = VR_KMT_SpawnArmed(FALSE, WID_SHOTGUN, at + v_right * 40);
	g_ = qc::VR_KMT_SpawnArmed (G->cVR_OffHand, 4.0f, at + (G->v_right * 40.0f)).ofs ();
	// g.vr_ag_wid, g.vr_wp_pack != world, VR_AM_Takes(g, WID_SHOTGUN), cvar_hget(cvarh_vr_agknight_ranged_pickup)),
	t0 = E (g_)->vr_wp_pack != G->world;
	t1 = qc::VR_AM_Takes (Ent (g_), 4.0f);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agknight_ranged_pickup);
	bi::sprintf (qstr::a_knight_spawned_with_a_shotgun, E (g_)->vr_ag_wid, t0, t1, F (OFS_RETURN));
	// g.vr_ag_wid == WID_SHOTGUN && (g.vr_wp_pack != world || MG3_Campaign()) && VR_AM_Takes(g, WID_SHOTGUN));
	t0 = E (g_)->vr_ag_wid == 4.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = QI (E (g_)->vr_wp_pack != G->world);
		if (!t2)
		{
			F (OFS_RETURN) = qc::MG3_Campaign ();
		}
		t2 = QI (QF (t2) || F (OFS_RETURN));
	}
	t0 = t0 && QF (t2);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AM_Takes (Ent (g_), 4.0f);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && F (OFS_RETURN)));
	// vr_kmt_gun1 = g;
	G->vr_kmt_gun1 = Ent (g_);
	// g.health = 2000; // (the map's own may fight them meanwhile: an Arcane Dimensions room's did)
	Ent (g_).set (&qfields::health, 2000.0f);
	// g = VR_KMT_SpawnArmed(TRUE, WID_SHOTGUN, at - v_right * 40);
	g_ = qc::VR_KMT_SpawnArmed (G->TRUE_, 4.0f, at - (G->v_right * 40.0f)).ofs ();
	// g.vr_ag_wid, g.vr_wp_pack != world, VR_AM_Takes(g, WID_SHOTGUN), cvar_hget(cvarh_vr_agknight_ranged_pickup)),
	t0 = E (g_)->vr_wp_pack != G->world;
	t1 = qc::VR_AM_Takes (Ent (g_), 4.0f);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agknight_ranged_pickup);
	bi::sprintf (qstr::a_death_knight_spawned_with_a, E (g_)->vr_ag_wid, t0, t1, F (OFS_RETURN));
	// g.vr_ag_wid == WID_SHOTGUN && (g.vr_wp_pack != world || MG3_Campaign()) && VR_AM_Takes(g, WID_SHOTGUN));
	t0 = E (g_)->vr_ag_wid == 4.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = QI (E (g_)->vr_wp_pack != G->world);
		if (!t2)
		{
			F (OFS_RETURN) = qc::MG3_Campaign ();
		}
		t2 = QI (QF (t2) || F (OFS_RETURN));
	}
	t0 = t0 && QF (t2);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AM_Takes (Ent (g_), 4.0f);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && F (OFS_RETURN)));
	// vr_kmt_gun2 = g;
	G->vr_kmt_gun2 = Ent (g_);
	// g.health = 2000;
	Ent (g_).set (&qfields::health, 2000.0f);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, at + '0 0 512');
	bi::setorigin (G->self, at + glm::vec3 (0.0f, 0.0f, 512.0f));
	// self.classname = VR_ARENA_ClassName(AR_SP_KNIGHT);
	I (OFS_RETURN) = qc::VR_ARENA_ClassName (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_).id ();
	game::self ().set (&qfields::classname, game::Str (I (OFS_RETURN)));
	// vr_ar_hold_roll = 1;
	G->vr_ar_hold_roll = 1.0f;
	// VR_ARENA_CallSpawn(AR_SP_KNIGHT);
	qc::VR_ARENA_CallSpawn (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// vr_ar_hold_roll = 0;
	G->vr_ar_hold_roll = 0.0f;
	// VR_AGT_Check(sprintf("an arena wave's knight: armed %g, holds %g (the sword)", self.vr_ag, self.vr_ag_wid),
	bi::sprintf (qstr::an_arena_wave_s_knight_armed, E (G->self)->vr_ag, E (G->self)->vr_ag_wid);
	// self.vr_ag && self.vr_ag_wid == WID_SWORD);
	t0 = E (G->self)->vr_ag;
	t1 = F (OFS_RETURN);
	t2 = QI (t0 != 0.0f);
	if (t2)
	{
		t2 = QI (E (G->self)->vr_ag_wid == 13.0f);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, at + '0 96 512');
	bi::setorigin (G->self, at + glm::vec3 (0.0f, 96.0f, 512.0f));
	// self.classname = VR_ARENA_ClassName(AR_SP_HKNIGHT);
	I (OFS_RETURN) = qc::VR_ARENA_ClassName (G->AID_PLASMA_).id ();
	game::self ().set (&qfields::classname, game::Str (I (OFS_RETURN)));
	// vr_ar_hold_roll = 1;
	G->vr_ar_hold_roll = 1.0f;
	// VR_ARENA_CallSpawn(AR_SP_HKNIGHT);
	qc::VR_ARENA_CallSpawn (G->AID_PLASMA_);
	// vr_ar_hold_roll = 0;
	G->vr_ar_hold_roll = 0.0f;
	// VR_AGT_Check(sprintf("an arena wave's death knight: armed %g, holds %g (the sword)", self.vr_ag, self.vr_ag_wid),
	bi::sprintf (qstr::an_arena_wave_s_death_knight, E (G->self)->vr_ag, E (G->self)->vr_ag_wid);
	// self.vr_ag && self.vr_ag_wid == WID_SWORD);
	t0 = E (G->self)->vr_ag;
	t1 = F (OFS_RETURN);
	t2 = QI (t0 != 0.0f);
	if (t2)
	{
		t2 = QI (E (G->self)->vr_ag_wid == 13.0f);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && QF (t2)));
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, at + '0 192 512');
	bi::setorigin (G->self, at + glm::vec3 (0.0f, 192.0f, 512.0f));
	// self.classname = VR_ARENA_ClassName(AR_SP_AKNIGHT);
	I (OFS_RETURN) = qc::VR_ARENA_ClassName (G->IID_WETSUIT_).id ();
	game::self ().set (&qfields::classname, game::Str (I (OFS_RETURN)));
	// self.weapon = WID_SHOTGUN;
	game::self ().set (&qfields::weapon, 4.0f);
	// vr_ar_hold_roll = 1;
	G->vr_ar_hold_roll = 1.0f;
	// VR_ARENA_CallSpawn(AR_SP_AKNIGHT);
	qc::VR_ARENA_CallSpawn (G->IID_WETSUIT_);
	// vr_ar_hold_roll = 0;
	G->vr_ar_hold_roll = 0.0f;
	// VR_AGT_Check(sprintf("a wave's armed knight given a shotgun: holds %g, takes guns up (%g)", self.vr_ag_wid, VR_AM_Takes(self, WID_SHOTGUN)),
	F (OFS_RETURN) = qc::VR_AM_Takes (G->self, 4.0f);
	bi::sprintf (qstr::a_wave_s_armed_knight_given, E (G->self)->vr_ag_wid, F (OFS_RETURN));
	// self.vr_ag_wid == WID_SHOTGUN && VR_AM_Takes(self, WID_SHOTGUN));
	t0 = E (G->self)->vr_ag_wid == 4.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AM_Takes (G->self, 4.0f);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && F (OFS_RETURN)));
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, at + '0 288 512');
	bi::setorigin (G->self, at + glm::vec3 (0.0f, 288.0f, 512.0f));
	// self.classname = VR_ARENA_ClassName(AR_SP_ADKNIGHT);
	I (OFS_RETURN) = qc::VR_ARENA_ClassName (G->IID_EMPATHY_SHIELDS_).id ();
	game::self ().set (&qfields::classname, game::Str (I (OFS_RETURN)));
	// self.weapon = WID_SHOTGUN;
	game::self ().set (&qfields::weapon, 4.0f);
	// vr_ar_hold_roll = 1;
	G->vr_ar_hold_roll = 1.0f;
	// VR_ARENA_CallSpawn(AR_SP_ADKNIGHT);
	qc::VR_ARENA_CallSpawn (G->IID_EMPATHY_SHIELDS_);
	// vr_ar_hold_roll = 0;
	G->vr_ar_hold_roll = 0.0f;
	// VR_AGT_Check(sprintf("a wave's armed death knight given a shotgun: holds %g, takes guns up (%g)", self.vr_ag_wid, VR_AM_Takes(self, WID_SHOTGUN)),
	F (OFS_RETURN) = qc::VR_AM_Takes (G->self, 4.0f);
	bi::sprintf (qstr::a_wave_s_armed_death_knight, E (G->self)->vr_ag_wid, F (OFS_RETURN));
	// self.vr_ag_wid == WID_SHOTGUN && VR_AM_Takes(self, WID_SHOTGUN));
	t0 = E (G->self)->vr_ag_wid == 4.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AM_Takes (G->self, 4.0f);
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && F (OFS_RETURN)));
	// self = oldself;
	G->self = Ent (oldself);
	// vr_kmt_k = VR_KMT_SpawnArmed(FALSE, 0, at);
	G->vr_kmt_k = qc::VR_KMT_SpawnArmed (G->cVR_OffHand, 0.0f, at);
	// vr_kmt_h = VR_KMT_SpawnArmed(FALSE, 0, at + v_forward * 40);
	G->vr_kmt_h = qc::VR_KMT_SpawnArmed (G->cVR_OffHand, 0.0f, at + (G->v_forward * 40.0f));
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, at + v_right * 80);
	bi::setorigin (G->self, at + (G->v_right * 80.0f));
	// self.classname = "monster_ogre";
	game::self ().set (&qfields::classname, qstr::monster_ogre);
	// vr_agr_hold = vr_agr_hold + 1;
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	// monster_ogre();
	qc::monster_ogre (game::self ());
	// vr_agr_hold = vr_agr_hold - 1;
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	// vr_kmt_t = self;
	G->vr_kmt_t = G->self;
	// self = oldself;
	G->self = Ent (oldself);
	// };
}

// vr_armedknight_test.qc:532
void VR_KMT_Infight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_Infight);
	float t2 = F (87718); // (read before written on a path: the VM's slot)
	float t1;
	int k1, k2, ogre, t0;
	// entity k1 = vr_kmt_k;
	k1 = G->vr_kmt_k.ofs ();
	// entity k2 = vr_kmt_h;
	k2 = G->vr_kmt_h.ofs ();
	// entity ogre = vr_kmt_t;
	ogre = G->vr_kmt_t.ofs ();
	// T_Damage(k1, k2, k2, 1);
	qc::T_Damage (Ent (k1), Ent (k2), Ent (k2), 1.0f);
	// VR_AGT_Check(sprintf("infighting: hurt by a knight, a knight stays off it (%g, enemy %s)", k1.health, k1.enemy.classname),
	bi::sprintf (qstr::infighting_hurt_by_a_knight_a, E (k1)->health, E (E (k1)->enemy)->classname.bits ());
	// k1.enemy != k2 && k1.health < 75);
	t0 = QI (E (k1)->enemy.ofs () != k2);
	t1 = F (OFS_RETURN);
	if (t0)
	{
		t2 = E (k1)->health < 75.0f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (QF (t0) && t2));
	// T_Damage(k1, ogre, ogre, 1);
	qc::T_Damage (Ent (k1), Ent (ogre), Ent (ogre), 1.0f);
	// VR_AGT_Check(sprintf("infighting: hurt by an ogre, a knight turns on it (enemy %s)", k1.enemy.classname), k1.enemy == ogre);
	bi::sprintf (qstr::infighting_hurt_by_an_ogre_a, E (E (k1)->enemy)->classname.bits ());
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (E (k1)->enemy.ofs () == ogre));
	// VR_AGT_Check(sprintf("a knight spawned with its sword takes no gun up (%g)", VR_AM_Takes(k2, WID_SHOTGUN)), !VR_AM_Takes(k2, WID_SHOTGUN));
	F (OFS_RETURN) = qc::VR_AM_Takes (Ent (k2), 4.0f);
	bi::sprintf (qstr::a_knight_spawned_with_its_sword, F (OFS_RETURN));
	t0 = QI (F (OFS_RETURN));
	t1 = !qc::VR_AM_Takes (Ent (k2), 4.0f);
	qc::VR_AGT_Check (Str (t0), t1);
	// VR_AGT_Remove(k1); // (gone, with what they hold: nothing else to take up below)
	qc::VR_AGT_Remove (Ent (k1));
	// VR_AGT_Remove(k2);
	qc::VR_AGT_Remove (Ent (k2));
	// remove(ogre);
	bi::remove (Ent (ogre));
	// };
}

// vr_armedknight_test.qc:549
void VR_KMT_DisarmGun (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_DisarmGun);
	// VR_AGT_Hunt(g);
	qc::VR_AGT_Hunt (g_);
	// vr_agt_player.flags = vr_agt_player.flags | FL_NOTARGET;
	G->vr_agt_player.set (&qfields::flags, (float)((int)E (G->vr_agt_player)->flags | (int)G->VR_HANDGUARD_MAIN_));
	// g.enemy = world;
	g_.set (&qfields::enemy, G->world);
	// makevectors(g.angles);
	bi::makevectors (E (g_)->angles);
	// VR_AG_Disarm(g, v_right, 120, "test 206");
	qc::VR_AG_Disarm (g_, G->v_right, 120.0f, qstr::test_206);
	// VR_KMT_OnlyGuns();
	qc::VR_KMT_OnlyGuns ();
	// };
}

// vr_armedknight_test.qc:559
void VR_KMT_Frame (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KMT_Frame);
	float t2 = F (87718); // (read before written on a path: the VM's slot)
	float t3 = F (87719); // (read before written on a path: the VM's slot)
	float dt, ternary_77505, ternary_77510, ternary_77511, ternary_77512, t0;
	int t1 = I (77515); // (read before written on a path: the VM's slot)
	int p, ternary, lies, ternary_77506, ternary_77507, ternary_77508, lying, ternary_77513;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// float dt = time - vr_kmt_t0;
	dt = G->time - G->vr_kmt_t0;
	// if(vr_kmt_step == 0)
	if (G->vr_kmt_step == 0.0f)
	{
		// VR_KMT_Census(t);
		qc::VR_KMT_Census (t);
		// if(t == 207)
		if (t == 207.0f)
		{
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// vr_kmt_k = VR_KMT_TargetKnight(t == 206);
		G->vr_kmt_k = qc::VR_KMT_TargetKnight (float (t == 206.0f));
		// if(!vr_kmt_k)
		if (!G->vr_kmt_k)
		{
			// VR_AGT_Print(sprintf("%s: none with a target that is no path: the kill not run", mapname));
			qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::s_none_with_a_target_that, G->mapname).bits ())));
			// vr_kmt_step = 2;
			G->vr_kmt_step = 2.0f;
			// vr_kmt_t0 = time;
			G->vr_kmt_t0 = G->time;
			// return;
			return;
		}
		// vr_kmt_t = find(world, targetname, vr_kmt_k.target);
		G->vr_kmt_t = Ent (bi::find (G->world, fld::targetname, E (G->vr_kmt_k)->target).ofs ());
		// vr_kmt_keep = spawn();
		G->vr_kmt_keep = Ent (bi::spawn ().ofs ());
		// vr_kmt_keep.use = vr_kmt_t.use;
		G->vr_kmt_keep.set (&qfields::use, E (G->vr_kmt_t)->use);
		// vr_kmt_t.use = VR_KMT_TargetUse;
		G->vr_kmt_t.set (&qfields::use, G->VR_KMT_TargetUse);
		// vr_kmt_fired = 0;
		G->vr_kmt_fired = 0.0f;
		// vr_kmt_state0 = vr_kmt_t.state;
		G->vr_kmt_state0 = E (G->vr_kmt_t)->state;
		// vr_kmt_killed = killed_monsters;
		G->vr_kmt_killed = G->killed_monsters;
		// vr_kmt_k.health = 1;
		G->vr_kmt_k.set (&qfields::health, 1.0f);
		// vr_kmt_t0 = time;
		G->vr_kmt_t0 = G->time;
		// vr_kmt_step = 1;
		G->vr_kmt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_kmt_step == 1)
	if (G->vr_kmt_step == 1.0f)
	{
		// if(vr_kmt_k.health > 0 && dt < 5)
		if ((E (G->vr_kmt_k)->health > 0.0f) && (dt < 5.0f))
		{
			// T_Damage(vr_kmt_k, p, p, 30); // (its armour may take some)
			qc::T_Damage (G->vr_kmt_k, Ent (p), Ent (p), 30.0f);
			// return;
			return;
		}
		// if(!vr_kmt_fired && dt < 5)
		if ((!G->vr_kmt_fired) && (dt < 5.0f))
		{
			// return; // (its target's use, a delay on it)
			return;
		}
		// vr_kmt_t.targetname, vr_kmt_t.classname, vr_kmt_state0, vr_kmt_t.state));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::s_armed_g_with_target_s,
		                 E (G->vr_kmt_k)->classname.bits (),
		                 E (G->vr_kmt_k)->vr_ag,
		                 E (G->vr_kmt_t)->targetname.bits (),
		                 E (G->vr_kmt_t)->classname.bits (),
		                 G->vr_kmt_state0,
		                 E (G->vr_kmt_t)->state)
		        .bits ())));
		// killed_monsters, vr_kmt_fired), killed_monsters == vr_kmt_killed + 1 && vr_kmt_fired >= 1 &&
		bi::sprintf (qstr::the_kill_counted_g_g_its, G->vr_kmt_killed, G->killed_monsters, G->vr_kmt_fired);
		t1 = QI (F (OFS_RETURN));
		t2 = G->vr_kmt_fired >= 1.0f;
		t0 = (G->killed_monsters == (G->vr_kmt_killed + 1.0f)) && t2;
		if (QI (t0))
		{
			// (vr_kmt_t.classname != "func_door" || vr_kmt_t.state != vr_kmt_state0));
			t2 = QCPP_SNE (E (G->vr_kmt_t)->classname, qstr::func_door);
			if (!QI (t2))
			{
				t3 = E (G->vr_kmt_t)->state != G->vr_kmt_state0;
			}
			t2 = t2 || t3;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		// if(t == 208)
		if (t == 208.0f)
		{
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// vr_kmt_step = 2;
		G->vr_kmt_step = 2.0f;
		// vr_kmt_t0 = time;
		G->vr_kmt_t0 = G->time;
		// vr_kmt_k = world;
		G->vr_kmt_k = G->world;
		// return;
		return;
	}
	// if(vr_kmt_step == 2) // (and 8: a deferred one woken first)
	if (G->vr_kmt_step == 2.0f)
	{
		// if(t == 208)
		if (t == 208.0f)
		{
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// vr_kmt_k = VR_KMT_Deferred();
		G->vr_kmt_k = qc::VR_KMT_Deferred ();
		// if(vr_kmt_k)
		if (G->vr_kmt_k)
		{
			// entity oldself = self;
			// self = vr_kmt_k;
			{
				const SelfScope selfScope (G->vr_kmt_k);
				// activator = p;
				G->activator = Ent (p);
				// self.use();
				QCALLD (E (G->self)->use);
				// self = oldself;
			}
			// vr_kmt_t0 = time;
			G->vr_kmt_t0 = G->time;
			// vr_kmt_step = 8;
			G->vr_kmt_step = 8.0f;
			// return;
			return;
		}
		// vr_kmt_step = 9;
		G->vr_kmt_step = 9.0f;
		// return;
		return;
	}
	// if(vr_kmt_step == 8)
	if (G->vr_kmt_step == 8.0f)
	{
		// if(dt < 1 && !(vr_kmt_k.flags & FL_MONSTER && vr_kmt_k.takedamage != DAMAGE_NO))
		t0 = dt < 1.0f;
		if (QI (t0))
		{
			t1 = QI ((float)((int)E (G->vr_kmt_k)->flags & (int)G->FL_MONSTER_));
			t2 = QF (t1) != 0.0f;
			if (QI (t2))
			{
				t2 = E (G->vr_kmt_k)->takedamage != G->cVR_OffHand;
			}
			t1 = QI (!(QF (t1) && t2));
		}
		if (t0 && QF (t1))
		{
			// return;
			return;
		}
		// vr_kmt_k.vr_ag_prop ? vr_kmt_k.vr_ag_prop.model : "none", vr_kmt_k.takedamage),
		if (E (G->vr_kmt_k)->vr_ag_prop)
		{
			ternary = E (E (G->vr_kmt_k)->vr_ag_prop)->model.id ();
		}
		else
		{
			ternary = qstr::none.id ();
		}
		bi::sprintf (qstr::woken_by_its_trigger_s_model,
		             E (G->vr_kmt_k)->classname.bits (),
		             E (G->vr_kmt_k)->model.bits (),
		             ternary,
		             E (G->vr_kmt_k)->takedamage);
		// !vr_kmt_k.MG_deferred && substring(vr_kmt_k.model, 0, 8) == "progs/vr" && vr_kmt_k.vr_ag_prop && vr_kmt_k.vr_ag_prop.model != "" &&
		t0 = !E (G->vr_kmt_k)->MG_deferred;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = QCPP_SEQ (bi::substring (E (G->vr_kmt_k)->model, 0.0f, 8.0f).id (), qstr::progs_vr);
		}
		t0 = t0 && t2;
		t2 = E (G->vr_kmt_k)->vr_ag_prop.bits ();
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = QCPP_SNE (E (E (G->vr_kmt_k)->vr_ag_prop)->model, qstr::empty);
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			// vr_kmt_k.takedamage != DAMAGE_NO);
			t2 = E (G->vr_kmt_k)->takedamage != G->cVR_OffHand;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		// vr_kmt_step = 9;
		G->vr_kmt_step = 9.0f;
		// return;
		return;
	}
	// if(vr_kmt_step == 9)
	if (G->vr_kmt_step == 9.0f)
	{
		// vr_kmt_k = VR_KMT_Nearest();
		G->vr_kmt_k = qc::VR_KMT_Nearest ();
		// if(!vr_kmt_k)
		if (!G->vr_kmt_k)
		{
			// VR_AGT_Check("a knight to try: none armed on this map", FALSE);
			qc::VR_AGT_Check (qstr::a_knight_to_try_none_armed, G->cVR_OffHand);
			// vr_kmt_step = 6;
			G->vr_kmt_step = 6.0f;
			// return;
			return;
		}
		// makevectors(vr_kmt_k.angles);
		bi::makevectors (E (G->vr_kmt_k)->angles);
		// traceline(vr_kmt_k.origin, vr_kmt_k.origin + v_forward * 64, TRUE, vr_kmt_k);
		bi::traceline (E (G->vr_kmt_k)->origin, E (G->vr_kmt_k)->origin + (G->v_forward * 64.0f), G->TRUE_, G->vr_kmt_k);
		// vr_kmt_h = VR_KMT_SpawnArmed(FALSE, WID_SHOTGUN, trace_endpos - v_forward * 24);
		G->vr_kmt_h = qc::VR_KMT_SpawnArmed (G->cVR_OffHand, 4.0f, G->trace_endpos - (G->v_forward * 24.0f));
		// vr_kmt_t0 = time;
		G->vr_kmt_t0 = G->time;
		// vr_kmt_step = 3;
		G->vr_kmt_step = 3.0f;
		// return;
		return;
	}
	// if(vr_kmt_step == 3)
	if (G->vr_kmt_step == 3.0f)
	{
		// if(dt < 0.3)
		if (dt < 0.300000012f)
		{
			// return; // (its prop placed)
			return;
		}
		// if(vr_kmt_h.health > 0)
		if (E (G->vr_kmt_h)->health > 0.0f)
		{
			// T_Damage(vr_kmt_h, p, p, 5000);
			qc::T_Damage (G->vr_kmt_h, Ent (p), Ent (p), 5000.0f);
		}
		// if(!VR_KMT_Lying(WID_SHOTGUN, vr_kmt_k.origin) && dt < 5)
		t0 = QCPP_ENOT (qc::VR_KMT_Lying (4.0f, E (G->vr_kmt_k)->origin));
		if (t0 && (dt < 5.0f))
		{
			// return;
			return;
		}
		// VR_AGT_Hunt(vr_kmt_k);
		qc::VR_AGT_Hunt (G->vr_kmt_k);
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// vr_kmt_k.enemy = world;
		G->vr_kmt_k.set (&qfields::enemy, G->world);
		// makevectors(vr_kmt_k.angles);
		bi::makevectors (E (G->vr_kmt_k)->angles);
		// VR_AG_Disarm(vr_kmt_k, v_right, 120, "test 206");
		qc::VR_AG_Disarm (G->vr_kmt_k, G->v_right, 120.0f, qstr::test_206);
		// VR_KMT_OnlyGuns();
		qc::VR_KMT_OnlyGuns ();
		// vr_kmt_t0 = time;
		G->vr_kmt_t0 = G->time;
		// vr_kmt_step = 4;
		G->vr_kmt_step = 4.0f;
		// return;
		return;
	}
	// if(vr_kmt_step == 4)
	if (G->vr_kmt_step == 4.0f)
	{
		// if(dt < 8 && !vr_kmt_k.vr_ag_prop)
		t0 = dt < 8.0f;
		if (QI (t0))
		{
			t1 = QI (QCPP_ENOT (E (G->vr_kmt_k)->vr_ag_prop));
		}
		if (t0 && QF (t1))
		{
			// return;
			return;
		}
		// entity lies = VR_KMT_Lying(WID_SHOTGUN, vr_kmt_k.origin);
		lies = qc::VR_KMT_Lying (4.0f, E (G->vr_kmt_k)->origin).ofs ();
		// lies ? vlen(lies.origin - vr_kmt_k.origin) : -1, dt, vr_kmt_k.vr_ag_pickups,
		if (lies)
		{
			t0 = qbi::vlen (E (lies)->origin - E (G->vr_kmt_k)->origin);
			ternary_77505 = t0;
		}
		else
		{
			ternary_77505 = -1.0f;
			// vr_kmt_k.vr_ag_prop ? vr_kmt_k.vr_ag_prop.netname : "nothing"),
		}
		if (E (G->vr_kmt_k)->vr_ag_prop)
		{
			ternary_77506 = E (E (G->vr_kmt_k)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77506 = qstr::nothing.id ();
		}
		bi::sprintf (qstr::a_map_s_knight_disarmed_leaves, ternary_77505, dt, E (G->vr_kmt_k)->vr_ag_pickups, ternary_77506);
		// lies != world && !vr_kmt_k.vr_ag_prop && vr_kmt_k.vr_ag_pickups == 0);
		t0 = lies != G->world.ofs ();
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = QCPP_ENOT (E (G->vr_kmt_k)->vr_ag_prop);
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = E (G->vr_kmt_k)->vr_ag_pickups == 0.0f;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		// cvar_set("vr_agknight_ranged_pickup", "1");
		bi::cvar_set (qstr::vr_agknight_ranged_pickup, qstr::n1);
		// vr_kmt_t0 = time;
		G->vr_kmt_t0 = G->time;
		// vr_kmt_step = 5;
		G->vr_kmt_step = 5.0f;
		// return;
		return;
	}
	// if(vr_kmt_step == 5)
	if (G->vr_kmt_step == 5.0f)
	{
		// if((!vr_kmt_k.vr_ag_prop || vr_kmt_k.vr_ag_pickups < 1) && dt < 20)
		t0 = QCPP_ENOT (E (G->vr_kmt_k)->vr_ag_prop);
		if (!QI (t0))
		{
			t1 = QI (E (G->vr_kmt_k)->vr_ag_pickups < 1.0f);
		}
		t0 = t0 || QF (t1);
		if (t0 && (dt < 20.0f))
		{
			// return;
			return;
		}
		// vr_kmt_k.vr_ag_pickups, vr_kmt_k.vr_ag_prop ? vr_kmt_k.vr_ag_prop.netname : "nothing"),
		if (E (G->vr_kmt_k)->vr_ag_prop)
		{
			ternary_77507 = E (E (G->vr_kmt_k)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77507 = qstr::nothing.id ();
		}
		bi::sprintf (qstr::control_with_vr_agknight_ranged_pickup, dt, E (G->vr_kmt_k)->vr_ag_pickups, ternary_77507);
		// vr_kmt_k.vr_ag_pickups >= 1 && vr_kmt_k.vr_ag_wid == WID_SHOTGUN);
		t0 = E (G->vr_kmt_k)->vr_ag_pickups >= 1.0f;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = E (G->vr_kmt_k)->vr_ag_wid == 4.0f;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		// cvar_set("vr_agknight_ranged_pickup", "0");
		bi::cvar_set (qstr::vr_agknight_ranged_pickup, qstr::n0);
		// vr_kmt_step = 6;
		G->vr_kmt_step = 6.0f;
		// return;
		return;
	}
	// if(vr_kmt_step == 6)
	if (G->vr_kmt_step == 6.0f)
	{
		// VR_KMT_Rest();
		qc::VR_KMT_Rest ();
		// vr_kmt_t0 = time;
		G->vr_kmt_t0 = G->time;
		// vr_kmt_step = 7;
		G->vr_kmt_step = 7.0f;
		// return;
		return;
	}
	// if(vr_kmt_step == 7 && dt < 3 && !((vr_kmt_k.flags & FL_MONSTER) && (vr_kmt_k.takedamage != DAMAGE_NO) && (vr_kmt_t.flags & FL_MONSTER) &&
	t1 = QI (dt < 3.0f);
	t0 = (G->vr_kmt_step == 7.0f) && QF (t1);
	if (QI (t0))
	{
		t1 = QI ((float)((int)E (G->vr_kmt_k)->flags & (int)G->FL_MONSTER_));
		t2 = QF (t1) != 0.0f;
		if (QI (t2))
		{
			t2 = E (G->vr_kmt_k)->takedamage != G->cVR_OffHand;
		}
		t1 = QI (QF (t1) && t2);
		if (t1)
		{
			t2 = (float)((int)E (G->vr_kmt_t)->flags & (int)G->FL_MONSTER_);
		}
		t1 = QI (QF (t1) && t2);
		if (t1)
		{
			// (vr_kmt_gun1.flags & FL_MONSTER) && (vr_kmt_gun2.flags & FL_MONSTER)))
			t2 = (float)((int)E (G->vr_kmt_gun1)->flags & (int)G->FL_MONSTER_);
		}
		t1 = QI (QF (t1) && t2);
		if (t1)
		{
			t2 = (float)((int)E (G->vr_kmt_gun2)->flags & (int)G->FL_MONSTER_);
		}
		t1 = QI (!(QF (t1) && t2));
	}
	if (t0 && QF (t1))
	{
		// return;
		return;
	}
	// if(vr_kmt_step == 7)
	if (G->vr_kmt_step == 7.0f)
	{
		// VR_KMT_Infight();
		qc::VR_KMT_Infight ();
		// VR_KMT_DisarmGun(vr_kmt_gun1);
		qc::VR_KMT_DisarmGun (G->vr_kmt_gun1);
		// vr_kmt_t0 = time;
		G->vr_kmt_t0 = G->time;
		// vr_kmt_step = 10;
		G->vr_kmt_step = 10.0f;
		// return;
		return;
	}
	// if(vr_kmt_step == 10)
	if (G->vr_kmt_step == 10.0f)
	{
		// if((!vr_kmt_gun1.vr_ag_prop || vr_kmt_gun1.vr_ag_pickups < 1) && dt < 20)
		t0 = QCPP_ENOT (E (G->vr_kmt_gun1)->vr_ag_prop);
		if (!QI (t0))
		{
			t1 = QI (E (G->vr_kmt_gun1)->vr_ag_pickups < 1.0f);
		}
		t0 = t0 || QF (t1);
		if (t0 && (dt < 20.0f))
		{
			// return;
			return;
		}
		// cvar_hget(cvarh_vr_agknight_ranged_pickup), dt, vr_kmt_gun1.vr_ag_pickups, vr_kmt_gun1.vr_ag_prop ? vr_kmt_gun1.vr_ag_prop.netname : "nothing"),
		t1 = QI (qbi::cvar_hget (G->cvarh_vr_agknight_ranged_pickup));
		if (E (G->vr_kmt_gun1)->vr_ag_prop)
		{
			ternary_77508 = E (E (G->vr_kmt_gun1)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77508 = qstr::nothing.id ();
		}
		bi::sprintf (qstr::the_setting_g_a_knight_spawned, t1, dt, E (G->vr_kmt_gun1)->vr_ag_pickups, ternary_77508);
		// vr_kmt_gun1.vr_ag_pickups >= 1 && vr_kmt_gun1.vr_ag_wid == WID_SHOTGUN);
		t0 = E (G->vr_kmt_gun1)->vr_ag_pickups >= 1.0f;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = E (G->vr_kmt_gun1)->vr_ag_wid == 4.0f;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		// T_Damage(vr_kmt_gun1, p, p, 9000);
		qc::T_Damage (G->vr_kmt_gun1, Ent (p), Ent (p), 9000.0f);
		// VR_KMT_DisarmGun(vr_kmt_gun2);
		qc::VR_KMT_DisarmGun (G->vr_kmt_gun2);
		// vr_kmt_t0 = time;
		G->vr_kmt_t0 = G->time;
		// vr_kmt_step = 11;
		G->vr_kmt_step = 11.0f;
		// return;
		return;
	}
	// if((!vr_kmt_gun2.vr_ag_prop || vr_kmt_gun2.vr_ag_pickups < 1) && dt < 20)
	t0 = QCPP_ENOT (E (G->vr_kmt_gun2)->vr_ag_prop);
	if (!QI (t0))
	{
		t1 = QI (E (G->vr_kmt_gun2)->vr_ag_pickups < 1.0f);
	}
	t0 = t0 || QF (t1);
	if (t0 && (dt < 20.0f))
	{
		// return;
		return;
	}
	// entity lying = VR_KMT_Lying(WID_SHOTGUN, vr_kmt_gun2.origin);
	lying = qc::VR_KMT_Lying (4.0f, E (G->vr_kmt_gun2)->origin).ofs ();
	// VR_AGT_Print(sprintf("death knight: a shotgun %.0f away (%.0f up), it reaches it %g, seek %s, health %g, frame %g", lying ? vlen(lying.origin - vr_kmt_gun2.orig
	if (lying)
	{
		t0 = qbi::vlen (E (lying)->origin - E (G->vr_kmt_gun2)->origin);
		ternary_77510 = t0;
	}
	else
	{
		ternary_77510 = -1.0f;
		// lying ? lying.origin_z - vr_kmt_gun2.origin_z : 0, lying ? VR_AG_Reachable(vr_kmt_gun2, lying) : 0, vr_kmt_gun2.vr_ag_seek.classname, vr_kmt_gun2.health, vr_kmt
	}
	if (lying)
	{
		ternary_77511 = E (lying)->origin.z - E (G->vr_kmt_gun2)->origin.z;
	}
	else
	{
		ternary_77511 = 0.0f;
	}
	if (lying)
	{
		t0 = qc::VR_AG_Reachable (G->vr_kmt_gun2, Ent (lying));
		ternary_77512 = t0;
	}
	else
	{
		ternary_77512 = 0.0f;
	}
	qc::VR_AGT_Print (Str (QI (
	    bi::sprintf (qstr::death_knight_a_shotgun_0f_away,
	                 ternary_77510,
	                 ternary_77511,
	                 ternary_77512,
	                 E (E (G->vr_kmt_gun2)->vr_ag_seek)->classname.bits (),
	                 E (G->vr_kmt_gun2)->health,
	                 E (G->vr_kmt_gun2)->frame)
	        .bits ())));
	// cvar_hget(cvarh_vr_agknight_ranged_pickup), dt, vr_kmt_gun2.vr_ag_pickups, vr_kmt_gun2.vr_ag_prop ? vr_kmt_gun2.vr_ag_prop.netname : "nothing"),
	t1 = QI (qbi::cvar_hget (G->cvarh_vr_agknight_ranged_pickup));
	if (E (G->vr_kmt_gun2)->vr_ag_prop)
	{
		ternary_77513 = E (E (G->vr_kmt_gun2)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary_77513 = qstr::nothing.id ();
	}
	bi::sprintf (qstr::the_setting_g_a_death_knight, t1, dt, E (G->vr_kmt_gun2)->vr_ag_pickups, ternary_77513);
	// vr_kmt_gun2.vr_ag_pickups >= 1 && vr_kmt_gun2.vr_ag_wid == WID_SHOTGUN);
	t0 = E (G->vr_kmt_gun2)->vr_ag_pickups >= 1.0f;
	t1 = QI (F (OFS_RETURN));
	if (QI (t0))
	{
		t2 = E (G->vr_kmt_gun2)->vr_ag_wid == 4.0f;
	}
	qc::VR_AGT_Check (Str (t1), float (t0 && t2));
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AKNT_Dk ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AKNT_Dk ();
}
void VR_AKNT_Flag ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AKNT_Flag ().id ();
}
void VR_AKNT_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AKNT_Name ().id ();
}
void VR_AKNT_Spells ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AKNT_Spells (Ent (I (OFS_PARM0)));
}
void VR_AKNT_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AKNT_Spawn (F (OFS_PARM0)).ofs ();
}
void VR_AKNT_Lying ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AKNT_Lying (QV (OFS_PARM0));
}
void VR_AKNT_Disarm ()
{
	float* const qg = qcvm->globals;
	qc::VR_AKNT_Disarm (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AKNT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AKNT_Frame ();
	QCPP_DONEG ();
}
void VR_KMT_TargetUse ()
{
	float* const qg = qcvm->globals;
	qc::VR_KMT_TargetUse ();
	QCPP_DONEG ();
}
void VR_KMT_IsKnight ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_KMT_IsKnight (Ent (I (OFS_PARM0)));
}
void VR_KMT_Armed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_KMT_Armed (Ent (I (OFS_PARM0)));
}
void VR_KMT_ExpectArmed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_KMT_ExpectArmed (Ent (I (OFS_PARM0)));
}
void VR_KMT_Census ()
{
	float* const qg = qcvm->globals;
	qc::VR_KMT_Census (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_KMT_SpawnArmed ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_KMT_SpawnArmed (F (OFS_PARM0), F (OFS_PARM1), QV (OFS_PARM2)).ofs ();
}
void VR_KMT_TargetKnight ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_KMT_TargetKnight (F (OFS_PARM0)).ofs ();
}
void VR_KMT_Deferred ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_KMT_Deferred ().ofs ();
}
void VR_KMT_Nearest ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_KMT_Nearest ().ofs ();
}
void VR_KMT_Lying ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_KMT_Lying (F (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void VR_KMT_OnlyGuns ()
{
	float* const qg = qcvm->globals;
	qc::VR_KMT_OnlyGuns ();
	QCPP_DONEG ();
}
void VR_KMT_Rest ()
{
	float* const qg = qcvm->globals;
	qc::VR_KMT_Rest ();
	QCPP_DONEG ();
}
void VR_KMT_Infight ()
{
	float* const qg = qcvm->globals;
	qc::VR_KMT_Infight ();
	QCPP_DONEG ();
}
void VR_KMT_DisarmGun ()
{
	float* const qg = qcvm->globals;
	qc::VR_KMT_DisarmGun (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_KMT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_KMT_Frame (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
