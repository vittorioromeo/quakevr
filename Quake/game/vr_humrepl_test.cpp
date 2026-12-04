// vr_humrepl_test.cpp -- the game code of QuakeC's vr_humrepl_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/ad_mon_dcrossbow.h"
#include "decls/ad_mon_dguard.h"
#include "decls/ad_mon_enforcer.h"
#include "decls/ad_mon_pyro.h"
#include "decls/ad_mon_soldier.h"
#include "decls/combat.h"
#include "decls/items.h"
#include "decls/vr_ad.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_humrepl_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "game_consts.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int parm0 = 4;
constexpr int world = 30;
constexpr int parm1 = 7;
constexpr int vr_humt_row = 51063;
constexpr int parm2 = 10;
constexpr int v_forward = 59;
constexpr int v_right = 65;
constexpr int self = 28;
constexpr int parm3 = 13;
constexpr int parm4 = 16;
constexpr int parm5 = 19;
constexpr int VR_HUM_CAT_EXPLOSIVE_ = 617;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int weapon = 50;
constexpr int vr_humt_row = 4385;
constexpr int angles_y = 20;
constexpr int vr_ag_prop = 867;
constexpr int vr_ag_prop2 = 882;
constexpr int vr_wp_pack = 1006;
constexpr int origin = 10;
constexpr int vr_humt_yaw = 4386;
constexpr int vr_wp_worn = 1005;
constexpr int alpha = 662;
constexpr int vr_ag = 863;
constexpr int vr_hum_look = 981;
constexpr int vr_ag_kind = 864;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int vr_humo_prop = 4387;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_HUMT_Used = 24738;
constexpr int VR_HUMT_Spawn = 24739;
constexpr int VR_HUMT_Cat = 24740;
constexpr int VR_HUMT_Looks = 24741;
constexpr int VR_HUMT_ClientThink = 24742;
constexpr int VR_HUM_Test = 24743;
constexpr int VR_HUM_LineupTurn = 24744;
constexpr int VR_HUM_Lineup = 24746;
constexpr int VR_HUM_CensusNow = 24747;
constexpr int VR_HUM_CensusThink = 24748;
constexpr int VR_HUM_Census = 24749;
constexpr int VR_HUMO_Ours = 24750;
constexpr int VR_HUMO_Theirs = 24751;
constexpr int VR_HUMO_Prop = 24752;
constexpr int VR_HUM_Overlay = 24753;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_grunt_with_a_rocket_launcher {76548}; // "a grunt with a rocket launcher: look %g"
constexpr game::StrImm a_rocket_soldier_s_death_fired {76529}; // "a rocket soldier's death fired its target (%g) and counte..."
constexpr game::StrImm a_thunderbolt_enforcer_s_dropped_pack {76553}; // "a thunderbolt enforcer's dropped pack: look %g (want %g; ..."
constexpr game::StrImm ad_s_rules_run_in_an {76535}; // "AD's rules (run in an AD map, or e1m1 in the AD campaign)"
constexpr game::StrImm an_enforcer_with_a_nailgun_look {76549}; // "an enforcer with a nailgun: look %g"
constexpr game::StrImm an_enforcer_with_its_laser_rifle {76551}; // "an enforcer with its laser rifle: look %g (want %g)"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm crossbow_off_the_crossbow_knight_ad {76547}; // "crossbow off: the crossbow knight AD's (%s, armed %g)"
constexpr game::StrImm dguard_off_the_death_guard_ad {76546}; // "dguard off: the death guard AD's (%s, armed %g)"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm humcensus_done_nl {76561}; // "humcensus: done\n"
constexpr game::StrImm humcensus_s_monsters_g_armed_g {76560}; // "humcensus: %s monsters %g armed %g variants %g left %g\n"
constexpr game::StrImm humoverlay_no_pair_g_0_g {76564}; // "humoverlay: no pair %g (0..%g)\n"
constexpr game::StrImm humoverlay_pair_g_s_s_nl {76565}; // "humoverlay: pair %g: %s %s\n"
constexpr game::StrImm humrepl {76534}; // "humrepl"
constexpr game::StrImm monster_army_plasma {57090}; // "monster_army_plasma"
constexpr game::StrImm monster_dcrossbow {57078}; // "monster_dcrossbow"
constexpr game::StrImm monster_dguard {57079}; // "monster_dguard"
constexpr game::StrImm monster_dguard_its_sword_s_kind {76542}; // "monster_dguard: its sword's kind %g (want %g)"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm off_the_plasma_soldier_ad_s {76545}; // "off: the plasma soldier AD's (%s, armed %g)"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_backpack_mdl {54033}; // "progs/backpack.mdl"
constexpr game::StrImm progs_mon_centurion_mdl {68883}; // "progs/mon_centurion.mdl"
constexpr game::StrImm progs_mon_dfury_mdl {68935}; // "progs/mon_dfury.mdl"
constexpr game::StrImm progs_mon_dguard_mdl {68951}; // "progs/mon_dguard.mdl"
constexpr game::StrImm progs_mon_dguardq_mdl {68960}; // "progs/mon_dguardq.mdl"
constexpr game::StrImm progs_mon_dknight_mdl {68453}; // "progs/mon_dknight.mdl"
constexpr game::StrImm progs_mon_dlord_mdl {68977}; // "progs/mon_dlord.mdl"
constexpr game::StrImm progs_mon_dsergeant_mdl {69011}; // "progs/mon_dsergeant.mdl"
constexpr game::StrImm progs_mon_hknight_mdl {68581}; // "progs/mon_hknight.mdl"
constexpr game::StrImm progs_mon_judge_mdl {70272}; // "progs/mon_judge.mdl"
constexpr game::StrImm progs_mon_justice_mdl {70299}; // "progs/mon_justice.mdl"
constexpr game::StrImm progs_mon_skullwiz_mdl {69532}; // "progs/mon_skullwiz.mdl"
constexpr game::StrImm progs_mon_zombiek_mdl {69696}; // "progs/mon_zombiek.mdl"
constexpr game::StrImm progs_vrenforcer_mdl {57901}; // "progs/vrenforcer.mdl"
constexpr game::StrImm progs_vrgrunt_mdl {57967}; // "progs/vrgrunt.mdl"
constexpr game::StrImm progs_vrhknight_mdl {57945}; // "progs/vrhknight.mdl"
constexpr game::StrImm progs_vrknight_mdl {57934}; // "progs/vrknight.mdl"
constexpr game::StrImm s_an_armed_row_g_want {76537}; // "%s: an armed row %g (want %g, armed %g)"
constexpr game::StrImm s_counted_once_g_g {76543}; // "%s: counted once (%g -> %g)"
constexpr game::StrImm s_health_g_want_g {76539}; // "%s: health %g (want %g)"
constexpr game::StrImm s_holds_g_want_g {76538}; // "%s: holds %g (want %g)"
constexpr game::StrImm s_look_g_want_g {76540}; // "%s: look %g (want %g)"
constexpr game::StrImm s_model_s_want_s {76541}; // "%s: model %s (want %s)"
constexpr game::StrImm the_client_knows_g_looks_the {76531}; // "the client knows %g looks (the armed ones with a look: %g)%s"
constexpr game::StrImm the_rocket_grunt_wears_a_pack {76550}; // "the rocket grunt wears a pack (its look the engine's from..."
constexpr game::StrImm timed_out {76532}; // ": timed out"
constexpr game::StrImm timed_out_waiting_for_it_to {76530}; // ": timed out waiting for it to be up"
constexpr game::StrImm vr_agknight {51215}; // "vr_agknight"
constexpr game::StrImm vr_agrunt_repl {51372}; // "vr_agrunt_repl"
constexpr game::StrImm vr_agrunt_repl_ad {51373}; // "vr_agrunt_repl_ad"
constexpr game::StrImm vr_agrunt_repl_crossbow {51375}; // "vr_agrunt_repl_crossbow"
constexpr game::StrImm vr_agrunt_repl_dguard {51376}; // "vr_agrunt_repl_dguard"
constexpr game::StrImm vr_agrunt_repl_g_vr_agrunt {76536}; // "vr_agrunt_repl %g;vr_agrunt_repl_ad %g;vr_agrunt_repl_var..."
constexpr game::StrImm vr_agrunt_repl_variants {51389}; // "vr_agrunt_repl_variants"
constexpr game::StrImm vr_humlook_info_nl {76533}; // "vr_humlook_info\n"
constexpr game::StrImm vr_humo_prop {76563}; // "vr_humo_prop"
constexpr game::StrImm vr_humt_census {76562}; // "vr_humt_census"
constexpr game::StrImm vr_humt_relay {76544}; // "vr_humt_relay"
constexpr game::StrImm vr_humt_wait {76554}; // "vr_humt_wait"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_humrepl_test.qc:254
void ArrayGet_w (float __indexg)
{
	QCPP_ENTERF (25217);
	constexpr int l_w = 77505;
	// float w[5];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 3.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (l_w);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (l_w + 1);
				return;
			}
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (l_w + 2);
			return;
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (l_w + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (l_w + 4);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 5.0f));
	QCPP_RETURNG (l_w + 4);
	return;
}


// vr_humrepl_test.qc:13
void VR_HUMT_Used ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUMT_Used);
	// void() VR_HUMT_Used = { vr_humt_used = vr_humt_used + 1; };
	G->vr_humt_used = G->vr_humt_used + 1.0f;
}

// vr_humrepl_test.qc:17
Ent VR_HUMT_Spawn (float v, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUMT_Spawn);
	int os, e;
	// entity os = self;
	os = G->self.ofs ();
	// entity e = spawn();
	e = bi::spawn ().ofs ();
	// e.classname = VR_HUM_ClassName(v);
	Ent (e).set (&qfields::classname, qc::VR_HUM_ClassName (v));
	// setorigin(e, at);
	bi::setorigin (Ent (e), at);
	// self = e;
	G->self = Ent (e);
	// if(v == VR_HUM_V_ROCKET)          { ad_monster_army_rocket(); }
	if (v == G->TRUE_)
	{
		qc::ad_monster_army_rocket ();
		// else if(v == VR_HUM_V_GRENADE)    { ad_monster_army_grenade(); }
	}
	else if (v == G->VR_ATT_DAGGER_)
	{
		qc::ad_monster_army_grenade ();
		// else if(v == VR_HUM_V_PLASMA)     { ad_monster_army_plasma(); }
	}
	else if (v == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ad_monster_army_plasma ();
		// else if(v == VR_HUM_V_DEFENDER)   { ad_monster_defender(); }
	}
	else if (v == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		qc::ad_monster_defender ();
		// else if(v == VR_HUM_V_ELIMINATOR) { ad_monster_eliminator(); }
	}
	else if (v == G->AID_LAVA_NAILS_)
	{
		qc::ad_monster_eliminator ();
		// else if(v == VR_HUM_V_PYRO)       { ad_monster_pyro(); }
	}
	else if (v == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		qc::ad_monster_pyro ();
		// else if(v == VR_HUM_V_FUMIGATOR)  { ad_monster_fumigator(); }
	}
	else if (v == G->AID_PLASMA_)
	{
		qc::ad_monster_fumigator ();
		// else if(v == VR_HUM_V_DGUARD)     { ad_monster_dguard(); }
	}
	else if (v == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		qc::ad_monster_dguard ();
		// else                              { ad_monster_dcrossbow(); }
	}
	else
	{
		qc::ad_monster_dcrossbow ();
		// self = os;
	}
	G->self = Ent (os);
	// return e;
	return Ent (e);
}

// vr_humrepl_test.qc:38
float VR_HUMT_Cat (float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUMT_Cat);
	// if(v == VR_HUM_V_DGUARD) { return VR_HUM_CAT_MELEE; } // (the Death Guard's Sword; its look counts since texstudio)
	if (v == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
	{
		return G->AID_PLASMA_;
	}
	// if(v == VR_HUM_V_ROCKET || v == VR_HUM_V_GRENADE) { return VR_HUM_CAT_EXPLOSIVE; }
	if ((v == G->TRUE_) || (v == G->VR_ATT_DAGGER_))
	{
		return G->TRUE_;
	}
	// if(v == VR_HUM_V_PLASMA || v == VR_HUM_V_ELIMINATOR) { return VR_HUM_CAT_ENERGY; }
	if ((v == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) || (v == G->AID_LAVA_NAILS_))
	{
		return G->VR_ATT_DAGGER_;
	}
	// if(v == VR_HUM_V_PYRO) { return VR_HUM_CAT_FLAME; }
	if (v == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(v == VR_HUM_V_FUMIGATOR) { return VR_HUM_CAT_POISON; }
	if (v == G->AID_PLASMA_)
	{
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// return VR_HUM_CAT_SHELLS; // (the defender's shotgun, the crossbow)
	return G->AID_LAVA_NAILS_;
}

// vr_humrepl_test.qc:48
float VR_HUMT_Looks ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUMT_Looks);
	float n, ternary, t0, t1;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// n = n + ((e.vr_ag && e.vr_hum_look > 0) ? 1 : 0);
		t0 = E (e)->vr_ag;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->vr_hum_look > 0.0f;
		}
		if (t0 && t1)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		n = n + ternary;
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// return n;
	return n;
}

// vr_humrepl_test.qc:60
void VR_HUMT_ClientThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUMT_ClientThink);
	float timedOut, killed, known, t0, t1;
	int r, ternary, ternary_77504;
	// float timedOut = time > self.ltime;
	timedOut = G->time > E (G->self)->ltime;
	// entity r = self.enemy;
	r = E (G->self)->enemy.ofs ();
	// if(r)
	if (r)
	{
		// if(r.takedamage == DAMAGE_NO && !timedOut)
		t1 = !timedOut;
		if ((E (r)->takedamage == G->cVR_OffHand) && t1)
		{
			// self.nextthink = time;
			game::self ().set (&qfields::nextthink, G->time);
			// return;
			return;
		}
		// vr_humt_used = 0;
		G->vr_humt_used = 0.0f;
		// float killed = killed_monsters;
		killed = G->killed_monsters;
		// T_Damage(r, self.owner, self.owner, 5000);
		qc::T_Damage (Ent (r), Ent (QI (E (G->self)->owner.bits ())), Ent (QI (E (G->self)->owner.bits ())), 5000.0f);
		// VR_Test_Check(vr_humt_used == 1 && killed_monsters == killed + 1, sprintf("a rocket soldier's death fired its target (%g) and counted (%g -> %g)%s",
		t0 = G->vr_humt_used == 1.0f && G->killed_monsters == (killed + 1.0f);
		// vr_humt_used, killed, killed_monsters, timedOut ? ": timed out waiting for it to be up" : ""));
		if (timedOut != 0.0f)
		{
			ternary = qstr::timed_out_waiting_for_it_to.id ();
		}
		else
		{
			ternary = qstr::empty.id ();
		}
		bi::sprintf (qstr::a_rocket_soldier_s_death_fired, G->vr_humt_used, killed, G->killed_monsters, ternary);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// self.enemy = world;
		game::self ().set (&qfields::enemy, G->world);
	}
	// float known = cvar_hget(cvarh_vr_humlook_known);
	known = qbi::cvar_hget (G->cvarh_vr_humlook_known);
	// if(known >= self.cnt || timedOut)
	if ((known >= E (G->self)->cnt) || timedOut)
	{
		// VR_Test_Check(known >= self.cnt, sprintf("the client knows %g looks (the armed ones with a look: %g)%s", known,
		t0 = known >= E (G->self)->cnt;
		// self.cnt, timedOut ? ": timed out" : ""));
		if (timedOut != 0.0f)
		{
			ternary_77504 = qstr::timed_out.id ();
		}
		else
		{
			ternary_77504 = qstr::empty.id ();
		}
		bi::sprintf (qstr::the_client_knows_g_looks_the, known, E (G->self)->cnt, ternary_77504);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// localcmd("vr_humlook_info\n");
		bi::localcmd (qstr::vr_humlook_info_nl);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// self.nextthink = time; // (the next frame: the reliable messages come with it)
	game::self ().set (&qfields::nextthink, G->time);
	// };
}

// adhead (2026-12-04): the head armed humanoid `e` (variant `v`, row `kind`) throws: its decapitation's
// (VR_Decap_HeadModel) and its corpse burst's (VR_Corpse_Parts; knight_die's gib death takes the same VR_AM_HeadOf):
// AD's armed knights their own (h_dguard, h_dcrossbow, as AD's ad_headmdl), the grunt and enforcer rows their bodies'.
void VR_HUMT_CheckHead (Ent e, float v, float kind)
{
	QCPP_VM ();
	int want = PR_SetEngineString ("progs/h_guard.mdl");
	if (kind == qk::VR_AM_DGUARD)
	{
		want = PR_SetEngineString ("progs/h_dguard.mdl");
	}
	else if (kind == qk::VR_AM_DCROSSBOW)
	{
		want = PR_SetEngineString ("progs/h_dcrossbow.mdl");
	}
	else if (kind != 0.0f)
	{
		want = PR_SetEngineString (kind == 1.0f ? "progs/h_mega.mdl" : "progs/h_knight.mdl");
	}
	const game::Str cls = qc::VR_HUM_ClassName (v);
	const game::Str decap = qc::VR_Decap_HeadModel (e);
	qc::VR_Test_Check (QCPP_SEQ (decap, want),
	                   bi::sprintf (game::Str (PR_SetEngineString ("%s: decapitation's head %s (want %s)")),
	                                cls,
	                                decap,
	                                game::Str (want)));
	qc::VR_Corpse_Parts (e);
	const game::Str corpse = G->vr_corpse_head;
	qc::VR_Test_Check (QCPP_SEQ (corpse, want),
	                   bi::sprintf (game::Str (PR_SetEngineString ("%s: corpse burst's head %s (want %s)")),
	                                cls,
	                                corpse,
	                                game::Str (want)));
}

// adhead (vr_ad_test 237): an armed Death Guard (left) and Crossbow Knight (right) 110 units before the player, facing
// him; vr_ad_test 238 beheads them (adhead_shots.sh)
void VR_HUM_HeadPair (Ent p)
{
	QCPP_VM ();
	const float yaw = E (p)->angles.y;
	bi::makevectors (glm::vec3 (0.0f, yaw, 0.0f));
	const glm::vec3 fwd = G->v_forward, right = G->v_right;
	const glm::vec3 at = E (p)->origin + fwd * 110.0f;
	const float vs[2] = {G->QVR_HS_RIGHT_UPPER_HOLSTER_, G->FL_CLIENT_}; // (VR_HUM_V_DGUARD, VR_HUM_V_CROSSBOW)
	for (int i = 0; i < 2; i++)
	{
		const Ent e = qc::VR_HUMT_Spawn (vs[i], at + right * (i == 0 ? -36.0f : 36.0f));
		e.set (&qfields::angles, glm::vec3 (0.0f, yaw + 180.0f, 0.0f));
		e.set (&qfields::ideal_yaw, yaw + 180.0f);
	}
}

// adhead (vr_ad_test 238): every live armed AD knight near the player beheaded as vr_decap_test 1 does; its thrown
// head's model printed against AD's own (VR_AM_RowHead); the verdict "adheadpair: N passed, M failed"
void VR_HUM_HeadPairCut (Ent p)
{
	QCPP_VM ();
	float passed = 0.0f, failed = 0.0f;
	for (Ent e = bi::nextent (G->world); e.ofs () != G->world.ofs (); e = bi::nextent (e))
	{
		if (E (e)->vr_ag == 0.0f || E (e)->health <= 0.0f || QCPP_SEQ (qc::VR_AM_RowHead (E (e)->vr_ag_kind), qstr::empty))
		{
			continue;
		}
		const game::Str want = qc::VR_AM_RowHead (E (e)->vr_ag_kind);
		// (bare: the Death Guard's rolled armour, its helmet, would take the test's one slash; vr_agarmor.qc)
		qc::VR_AgArmor_SetCmd (e, 0.0f, 0.0f);
		G->vr_gore_test_only = e;
		G->vr_decap_lasthead = G->world;
		{
			const game::SelfScope selfScope (p);
			qc::VR_Decap_Test (1.0f);
		}
		G->vr_gore_test_only = G->world;
		const Ent h = G->vr_decap_lasthead;
		const game::Str got = h.ofs () != G->world.ofs () ? E (h)->model : qstr::empty;
		const bool ok = QCPP_SEQ (got, want);
		(ok ? passed : failed) += 1.0f;
		bi::bprint (bi::sprintf (game::Str (PR_SetEngineString ("adheadpair: %s armed row %g: head %s (want %s)\n")),
		                         game::Str (PR_SetEngineString (ok ? "PASS" : "FAIL")),
		                         E (e)->vr_ag_kind,
		                         got,
		                         want));
	}
	if (passed + failed == 0.0f)
	{
		failed = 1.0f;
		bi::bprint (game::Str (PR_SetEngineString ("adheadpair: FAIL no live armed AD knight (vr_ad_test 237 first)\n")));
	}
	bi::bprint (bi::sprintf (game::Str (PR_SetEngineString ("adheadpair: %g passed, %g failed\n")), passed, failed));
}

// vr_humrepl_test.qc:92
void VR_HUM_Test (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_Test);
	float v, before, kind, wid, look, wantPack, t0, t1, t2, t3;
	int keep, e, relay, r, off, dg, xb, os, g1, g2, g4, g3, pk, it, w;
	glm::vec3 hf, hr, at;
	// VR_Test_BeginFlags("humrepl", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::humrepl, G->TRUE_);
	// if(!AD_Rules())
	t0 = qc::AD_Rules ();
	if (!QI (t0))
	{
		// VR_Test_Check(FALSE, "AD's rules (run in an AD map, or e1m1 in the AD campaign)");
		qc::VR_Test_Check (G->cVR_OffHand, qstr::ad_s_rules_run_in_an);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// return;
		return;
	}
	// cvar_hget(cvarh_vr_agrunt_repl), cvar_hget(cvarh_vr_agrunt_repl_ad), cvar_hget(cvarh_vr_agrunt_repl_variants),
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_repl);
	t1 = qbi::cvar_hget (G->cvarh_vr_agrunt_repl_ad);
	// cvar_hget(cvarh_vr_agknight), cvar_hget(cvarh_vr_agrunt_repl_crossbow)));
	t2 = qbi::cvar_hget (G->cvarh_vr_agrunt_repl_variants);
	t3 = qbi::cvar_hget (G->cvarh_vr_agknight);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_repl_crossbow);
	keep = bi::strzone (bi::sprintf (qstr::vr_agrunt_repl_g_vr_agrunt, t0, t1, t2, t3, F (OFS_RETURN))).id ();
	// cvar_set("vr_agrunt_repl", "1");
	bi::cvar_set (qstr::vr_agrunt_repl, qstr::n1);
	// cvar_set("vr_agrunt_repl_ad", "1");
	bi::cvar_set (qstr::vr_agrunt_repl_ad, qstr::n1);
	// cvar_set("vr_agrunt_repl_variants", "1");
	bi::cvar_set (qstr::vr_agrunt_repl_variants, qstr::n1);
	// cvar_set("vr_agknight", "1");
	bi::cvar_set (qstr::vr_agknight, qstr::n1);
	// cvar_set("vr_agrunt_repl_crossbow", "1"); // (its own switch, on by default since adknights; on for the rows below)
	bi::cvar_set (qstr::vr_agrunt_repl_crossbow, qstr::n1);
	// cvar_set("vr_agrunt_repl_dguard", "1");
	bi::cvar_set (qstr::vr_agrunt_repl_dguard, qstr::n1);
	// makevectors([0, p.v_angle_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	// vector hf = v_forward; // (kept: each spawn makes its own vectors)
	hf = G->v_forward;
	// vector hr = v_right;
	hr = G->v_right;
	// vector at = p.origin + hf * 200;
	at = E (p)->origin + (hf * 200.0f);
	// for(v = 1; v < VR_HUM_V_COUNT; v++)
	v = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(v < G->MOVETYPE_BOUNCE_))
			break;
		// float before = total_monsters;
		before = G->total_monsters;
		// entity e = VR_HUMT_Spawn(v, at + hr * (v - 4.5) * 56);
		e = qc::VR_HUMT_Spawn (v, at + ((hr * (v - 4.5f)) * 56.0f)).ofs ();
		// float kind = VR_HUM_Row(v);
		kind = qc::VR_HUM_Row (v);
		// VR_AG_Decode(VR_HUM_Weapon(v));
		qc::VR_AG_Decode (qc::VR_HUM_Weapon (v));
		// float wid = vr_ag_dec_wid;
		wid = G->vr_ag_dec_wid;
		// VR_Test_Check(e.vr_ag && e.vr_ag_kind == kind && e.vr_hum_variant == v, sprintf("%s: an armed row %g (want %g, armed %g)",
		t0 = E (e)->vr_ag;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->vr_ag_kind == kind;
		}
		t0 = (t0 && t1) && E (e)->vr_hum_variant == v;
		// VR_HUM_ClassName(v), e.vr_ag_kind, kind, e.vr_ag));
		I (OFS_RETURN) = qc::VR_HUM_ClassName (v).id ();
		bi::sprintf (qstr::s_an_armed_row_g_want, F (OFS_RETURN), E (e)->vr_ag_kind, kind, E (e)->vr_ag);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(e.vr_ag_wid == wid && e.vr_ag_prop != world, sprintf("%s: holds %g (want %g)", VR_HUM_ClassName(v), e.vr_ag_wid, wid));
		t0 = E (e)->vr_ag_wid == wid && E (e)->vr_ag_prop != G->world;
		I (OFS_RETURN) = qc::VR_HUM_ClassName (v).id ();
		bi::sprintf (qstr::s_holds_g_want_g, F (OFS_RETURN), E (e)->vr_ag_wid, wid);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(e.health == VR_HUM_Health(v), sprintf("%s: health %g (want %g)", VR_HUM_ClassName(v), e.health, VR_HUM_Health(v)));
		t0 = E (e)->health;
		t0 = t0 == qc::VR_HUM_Health (v);
		t1 = qc::VR_HUM_ClassName (v).bits ();
		F (OFS_RETURN) = qc::VR_HUM_Health (v);
		bi::sprintf (qstr::s_health_g_want_g, t1, E (e)->health, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// float look = kind * 16 + VR_HUMT_Cat(v); // (AD's armed knights too: undyed, no rows of theirs in humlook.txt)
		t0 = kind * 16.0f;
		look = t0 + qc::VR_HUMT_Cat (v);
		// VR_Test_Check(e.vr_hum_look == look, sprintf("%s: look %g (want %g)", VR_HUM_ClassName(v), e.vr_hum_look, look));
		t0 = E (e)->vr_hum_look == look;
		I (OFS_RETURN) = qc::VR_HUM_ClassName (v).id ();
		bi::sprintf (qstr::s_look_g_want_g, F (OFS_RETURN), E (e)->vr_hum_look, look);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AM_Row(kind);
		qc::VR_AM_Row (kind);
		// VR_Test_Check(e.model == vr_am_model, sprintf("%s: model %s (want %s)", VR_HUM_ClassName(v), e.model, vr_am_model));
		t0 = QCPP_SEQ (E (e)->model, G->vr_am_model);
		I (OFS_RETURN) = qc::VR_HUM_ClassName (v).id ();
		bi::sprintf (qstr::s_model_s_want_s, F (OFS_RETURN), E (e)->model.bits (), G->vr_am_model);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(v == VR_HUM_V_DGUARD)
		if (v == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			// VR_Test_Check(VR_ADMelee_Kind(e.vr_ag_wflags) == VR_ADMELEE_DGUARD, sprintf("monster_dguard: its sword's kind %g (want %g)",
			F (OFS_RETURN) = qc::VR_ADMelee_Kind (E (e)->vr_ag_wflags);
			t0 = F (OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			// VR_ADMelee_Kind(e.vr_ag_wflags), VR_ADMELEE_DGUARD));
			F (OFS_RETURN) = qc::VR_ADMelee_Kind (E (e)->vr_ag_wflags);
			bi::sprintf (qstr::monster_dguard_its_sword_s_kind, F (OFS_RETURN), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		// VR_Test_Check(total_monsters == before + 1, sprintf("%s: counted once (%g -> %g)", VR_HUM_ClassName(v), before, total_monsters));
		t0 = G->total_monsters == (before + 1.0f);
		I (OFS_RETURN) = qc::VR_HUM_ClassName (v).id ();
		bi::sprintf (qstr::s_counted_once_g_g, F (OFS_RETURN), before, G->total_monsters);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		VR_HUMT_CheckHead (Ent (e), v, kind);
		// }
		v = v + 1.0f;
	}
	// entity relay = spawn();
	relay = bi::spawn ().ofs ();
	// relay.targetname = "vr_humt_relay";
	Ent (relay).set (&qfields::targetname, qstr::vr_humt_relay);
	// relay.use = VR_HUMT_Used;
	Ent (relay).set (&qfields::use, G->VR_HUMT_Used);
	// entity r = VR_HUMT_Spawn(VR_HUM_V_ROCKET, at + hf * 96);
	r = qc::VR_HUMT_Spawn (G->TRUE_, at + (hf * 96.0f)).ofs ();
	// r.target = "vr_humt_relay";
	Ent (r).set (&qfields::target, qstr::vr_humt_relay);
	// cvar_set("vr_agrunt_repl_variants", "0");
	bi::cvar_set (qstr::vr_agrunt_repl_variants, qstr::n0);
	// entity off = VR_HUMT_Spawn(VR_HUM_V_PLASMA, at + hf * 160);
	off = qc::VR_HUMT_Spawn (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, at + (hf * 160.0f)).ofs ();
	// cvar_set("vr_agrunt_repl_variants", "1");
	bi::cvar_set (qstr::vr_agrunt_repl_variants, qstr::n1);
	// VR_Test_Check(!off.vr_ag && off.classname == "monster_army_plasma", sprintf("off: the plasma soldier AD's (%s, armed %g)",
	t0 = !E (off)->vr_ag;
	if (QI (t0))
	{
		t1 = QCPP_SEQ (E (off)->classname, qstr::monster_army_plasma);
	}
	t0 = t0 && t1;
	// off.classname, off.vr_ag));
	bi::sprintf (qstr::off_the_plasma_soldier_ad_s, E (off)->classname.bits (), E (off)->vr_ag);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// cvar_set("vr_agrunt_repl_dguard", "0");
	bi::cvar_set (qstr::vr_agrunt_repl_dguard, qstr::n0);
	// entity dg = VR_HUMT_Spawn(VR_HUM_V_DGUARD, at + hf * 160 - hr * 64);
	dg = qc::VR_HUMT_Spawn (G->QVR_HS_RIGHT_UPPER_HOLSTER_, (at + (hf * 160.0f)) - (hr * 64.0f)).ofs ();
	// cvar_set("vr_agrunt_repl_dguard", "1");
	bi::cvar_set (qstr::vr_agrunt_repl_dguard, qstr::n1);
	// VR_Test_Check(!dg.vr_ag && dg.classname == "monster_dguard", sprintf("dguard off: the death guard AD's (%s, armed %g)",
	t0 = !E (dg)->vr_ag;
	if (QI (t0))
	{
		t1 = QCPP_SEQ (E (dg)->classname, qstr::monster_dguard);
	}
	t0 = t0 && t1;
	// dg.classname, dg.vr_ag));
	bi::sprintf (qstr::dguard_off_the_death_guard_ad, E (dg)->classname.bits (), E (dg)->vr_ag);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// cvar_set("vr_agrunt_repl_crossbow", "0");
	bi::cvar_set (qstr::vr_agrunt_repl_crossbow, qstr::n0);
	// entity xb = VR_HUMT_Spawn(VR_HUM_V_CROSSBOW, at + hf * 160 + hr * 64);
	xb = qc::VR_HUMT_Spawn (G->FL_CLIENT_, (at + (hf * 160.0f)) + (hr * 64.0f)).ofs ();
	// cvar_set("vr_agrunt_repl_crossbow", "1");
	bi::cvar_set (qstr::vr_agrunt_repl_crossbow, qstr::n1);
	// VR_Test_Check(!xb.vr_ag && xb.classname == "monster_dcrossbow", sprintf("crossbow off: the crossbow knight AD's (%s, armed %g)",
	t0 = !E (xb)->vr_ag;
	if (QI (t0))
	{
		t1 = QCPP_SEQ (E (xb)->classname, qstr::monster_dcrossbow);
	}
	t0 = t0 && t1;
	// xb.classname, xb.vr_ag));
	bi::sprintf (qstr::crossbow_off_the_crossbow_knight_ad, E (xb)->classname.bits (), E (xb)->vr_ag);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// entity os = self;
	os = G->self.ofs ();
	// entity g1 = spawn();
	g1 = bi::spawn ().ofs ();
	// setorigin(g1, at - hf * 60);
	bi::setorigin (Ent (g1), at - (hf * 60.0f));
	// g1.weapon = WID_ROCKET_LAUNCHER;
	Ent (g1).set (&qfields::weapon, 10.0f);
	// self = g1;
	G->self = Ent (g1);
	// monster_vr_grunt();
	qc::monster_vr_grunt ();
	// entity g2 = spawn();
	g2 = bi::spawn ().ofs ();
	// setorigin(g2, at - hf * 60 + hr * 60);
	bi::setorigin (Ent (g2), (at - (hf * 60.0f)) + (hr * 60.0f));
	// g2.weapon = WID_NAILGUN;
	Ent (g2).set (&qfields::weapon, 6.0f);
	// self = g2;
	G->self = Ent (g2);
	// monster_vr_enforcer();
	qc::monster_vr_enforcer ();
	// self = os;
	G->self = Ent (os);
	// VR_Test_Check(g1.vr_hum_look == VR_AM_GRUNT * 16 + VR_HUM_CAT_EXPLOSIVE, sprintf("a grunt with a rocket launcher: look %g", g1.vr_hum_look));
	t0 = E (g1)->vr_hum_look == 1.0f;
	bi::sprintf (qstr::a_grunt_with_a_rocket_launcher, E (g1)->vr_hum_look);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(g2.vr_hum_look == VR_AM_ENFORCER * 16 + VR_HUM_CAT_NAILS, sprintf("an enforcer with a nailgun: look %g", g2.vr_hum_look));
	t0 = E (g2)->vr_hum_look == 22.0f;
	bi::sprintf (qstr::an_enforcer_with_a_nailgun_look, E (g2)->vr_hum_look);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(g1.vr_wp_pack != world, "the rocket grunt wears a pack (its look the engine's from its wearer)");
	qc::VR_Test_Check (float (E (g1)->vr_wp_pack != G->world), qstr::the_rocket_grunt_wears_a_pack);
	// entity g4 = spawn();
	g4 = bi::spawn ().ofs ();
	// setorigin(g4, at - hf * 120);
	bi::setorigin (Ent (g4), at - (hf * 120.0f));
	// g4.weapon = WID_ENFRIFLE;
	Ent (g4).set (&qfields::weapon, 16.0f);
	// self = g4;
	G->self = Ent (g4);
	// monster_vr_enforcer();
	qc::monster_vr_enforcer ();
	// self = os;
	G->self = Ent (os);
	// VR_Test_Check(g4.vr_hum_look == VR_AM_ENFORCER * 16 + VR_HUM_CAT_ENERGY, sprintf("an enforcer with its laser rifle: look %g (want %g)",
	t0 = E (g4)->vr_hum_look == 18.0f;
	// g4.vr_hum_look, VR_AM_ENFORCER * 16 + VR_HUM_CAT_ENERGY));
	bi::sprintf (qstr::an_enforcer_with_its_laser_rifle, E (g4)->vr_hum_look, 18.0f);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// entity g3 = spawn();
	g3 = bi::spawn ().ofs ();
	// setorigin(g3, at - hf * 60 - hr * 60);
	bi::setorigin (Ent (g3), (at - (hf * 60.0f)) - (hr * 60.0f));
	// g3.weapon = WID_LIGHTNING;
	Ent (g3).set (&qfields::weapon, 11.0f);
	// self = g3;
	G->self = Ent (g3);
	// monster_vr_enforcer();
	qc::monster_vr_enforcer ();
	// self.ammo_cells = 10;
	game::self ().set (&qfields::ammo_cells, 10.0f);
	// DropBackpack();
	qc::DropBackpack (game::self ());
	// self = os;
	G->self = Ent (os);
	// entity pk = world;
	pk = G->world.ofs ();
	// entity it = nextent(world);
	it = bi::nextent (G->world).ofs ();
	// while(it)
	for (;;)
	{
		frame.loop ();
		if (!it)
			break;
		// if(it.model == "progs/backpack.mdl" && it.vr_monster_drop == time && vlen(it.origin - g3.origin) < 40)
		t0 = QCPP_SEQ (E (it)->model, qstr::progs_backpack_mdl);
		if (QI (t0))
		{
			t1 = E (it)->vr_monster_drop == G->time;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (it)->origin - E (g3)->origin) < 40.0f;
		}
		if (t0 && t1)
		{
			// pk = it;
			pk = it;
		}
		// it = nextent(it);
		it = bi::nextent (Ent (it)).ofs ();
	}
	// }
	// float wantPack = VR_AM_ENFORCER * 16 + VR_HUM_CAT_ENERGY + 4096;
	wantPack = 4114.0f;
	// VR_Test_Check(g3.vr_hum_look == VR_AM_ENFORCER * 16 + VR_HUM_CAT_ENERGY && pk != world && pk.vr_hum_look == wantPack,
	t1 = pk != G->world.ofs ();
	t0 = ((E (g3)->vr_hum_look == 18.0f) && t1) && E (pk)->vr_hum_look == wantPack;
	// sprintf("a thunderbolt enforcer's dropped pack: look %g (want %g; its body %g)", pk.vr_hum_look, wantPack, g3.vr_hum_look));
	bi::sprintf (qstr::a_thunderbolt_enforcer_s_dropped_pack, E (pk)->vr_hum_look, wantPack, E (g3)->vr_hum_look);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// localcmd(keep); // (the settings as they were)
	bi::localcmd (Str (keep));
	// entity w = spawn();
	w = bi::spawn ().ofs ();
	// w.classname = "vr_humt_wait";
	Ent (w).set (&qfields::classname, qstr::vr_humt_wait);
	// w.cnt = VR_HUMT_Looks() - 1; // (less the rocket soldier killed first: its corpse keeps its look, but it may be gibbed)
	t0 = qc::VR_HUMT_Looks () - 1.0f;
	Ent (w).set (&qfields::cnt, t0);
	// w.enemy = r;
	Ent (w).set (&qfields::enemy, Ent (r));
	// w.owner = p;
	Ent (w).set (&qfields::owner, p);
	// w.ltime = time + 3;
	Ent (w).set (&qfields::ltime, G->time + 3.0f);
	// w.think = VR_HUMT_ClientThink;
	Ent (w).set (&qfields::think, G->VR_HUMT_ClientThink);
	// w.nextthink = time;
	Ent (w).set (&qfields::nextthink, G->time);
	// };
}

// vr_humrepl_test.qc:229
void VR_HUM_LineupTurn (Ent, float, float, float turn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_LineupTurn);
	int e;
	// entity e = findflags(world, vr_humt_row, 1);
	e = bi::findflags (G->world, fld::vr_humt_row, 1.0f).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// e.angles_y = anglemod(e.vr_humt_yaw + turn);
		bi::anglemod (E (e)->vr_humt_yaw + turn);
		QSETF (e, fld::angles_y, 839478, F (OFS_RETURN));
		// e.ideal_yaw = e.angles_y;
		Ent (e).set (&qfields::ideal_yaw, E (e)->angles.y);
		// e = findflags(e, vr_humt_row, 1);
		e = bi::findflags (Ent (e), fld::vr_humt_row, 1.0f).ofs ();
	}
	// }
	// };
}

// vr_humrepl_test.qc:240
void VR_HUM_LineupKind (Ent p0, float p1, float p2, float p3)
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	qcpp_parm (qg, OFS_PARM0, p0);
	qcpp_parm (qg, OFS_PARM1, p1);
	qcpp_parm (qg, OFS_PARM2, p2);
	qcpp_parm (qg, OFS_PARM3, p3);
	QCCpp_EnterFn (vm, 24745);
	constexpr int l_e = 77503;
	constexpr int l_return = 1;
	constexpr int l_next = 77504;
	constexpr int l_w = 77505;
	constexpr int l_ternary = 77510;
	constexpr int l_ternary_77511 = 77511;
	constexpr int l_p = 77499;
	constexpr int l_fw = 77512;
	constexpr int l_rt = 77515;
	constexpr int l_os = 77518;
	constexpr int l_made = 77519;
	constexpr int l_i = 77520;
	constexpr int l_g = 77521;
	constexpr int l_kind = 77500;
	constexpr int l_opts = 77501;
	constexpr int l_ternary_77522 = 77522;
	constexpr int l_pk = 77523;
	constexpr int l_turn = 77502;
	// entity e = findflags(world, vr_humt_row, 1);
	I (g::parm0) = I (g::world);
	I (g::parm1) = I (g::vr_humt_row);
	F (g::parm2) = 1.0f;
	QCPP_BUILTIN (839493, 3, 304); // findflags
	I (l_e) = I (l_return);
	// while(e)
	for (;;)
	{
		if (!I (l_e))
			break;
		// entity next = findflags(e, vr_humt_row, 1);
		I (g::parm0) = I (l_e);
		I (g::parm1) = I (g::vr_humt_row);
		F (g::parm2) = 1.0f;
		QCPP_BUILTIN (839499, 3, 304); // findflags
		I (l_next) = I (l_return);
		// VR_AGR_Unmake(e.vr_ag_prop);
		I (g::parm0) = QCPP_LOAD (I (l_e), fld::vr_ag_prop);
		QCPP_CALL (839502, 1, qct::VR_AGR_Unmake);
		// VR_AGR_Unmake(e.vr_ag_prop2);
		I (g::parm0) = QCPP_LOAD (I (l_e), fld::vr_ag_prop2);
		QCPP_CALL (839504, 1, qct::VR_AGR_Unmake);
		// if(e.vr_wp_pack)
		I (88023) = QCPP_LOAD (I (l_e), fld::vr_wp_pack);
		if (I (88023))
		{
			// remove(e.vr_wp_pack);
			I (g::parm0) = QCPP_LOAD (I (l_e), fld::vr_wp_pack);
			QCPP_BUILTIN (839508, 1, 14); // remove
		}
		// remove(e);
		I (g::parm0) = I (l_e);
		QCPP_BUILTIN (839510, 1, 14); // remove
		// e = next;
		I (l_e) = I (l_next);
	}
	// }
	// w[0] = WID_SHOTGUN;
	F (l_w) = 4.0f;
	// w[1] = WID_ROCKET_LAUNCHER;
	F (l_w + 1) = 10.0f;
	// w[2] = WID_LIGHTNING;
	F (l_w + 2) = 11.0f;
	// w[3] = VR_ADGun_Available() ? WID_ADPYRO : WID_FLAREGUN; // (without AD's data: the flare gun, flame too)
	QCPP_CALL (839516, 0, qct::VR_ADGun_Available);
	F (88023) = F (l_return) != 0.0f;
	if (I (88023))
	{
		F (l_ternary) = 26.0f;
	}
	else
	{
		F (l_ternary) = 30.0f;
	}
	I (l_w + 3) = I (l_ternary);
	// w[4] = VR_ADGun_Available() ? WID_ADFUMIGATOR : WID_SUPER_NAILGUN; // (... nails: as it is)
	QCPP_CALL (839523, 0, qct::VR_ADGun_Available);
	F (88023) = F (l_return) != 0.0f;
	if (I (88023))
	{
		F (l_ternary_77511) = 27.0f;
	}
	else
	{
		F (l_ternary_77511) = 7.0f;
	}
	I (l_w + 4) = I (l_ternary_77511);
	// makevectors([0, p.angles_y, 0]); // (its body's yaw: the view's in the tests' mock headset)
	I (88023) = QCPP_LOAD (I (l_p), fld::angles_y);
	QCPP_MULVF (g::parm0, 53614, 88023);
	QCPP_BUILTIN (839532, 1, 2); // makevectors
	// vector fw = v_forward; // (kept: each spawn makes its own vectors)
	QCPP_VSTORE (l_fw, g::v_forward);
	// vector rt = v_right;
	QCPP_VSTORE (l_rt, g::v_right);
	// entity os = self;
	I (l_os) = I (g::self);
	// float made = 0;
	F (l_made) = 0.0f;
	// for(i = 0; i < 6; i++) // (nailgrey: a sixth, the nailgun: the nails' grey)
	F (l_i) = 0.0f;
	for (;;)
	{
		F (88023) = F (l_i) < 6.0f;
		if (!I (88023))
			break;
		// entity g = spawn();
		QCPP_BUILTIN (839540, 0, 13); // spawn
		I (l_g) = I (l_return);
		// setorigin(g, p.origin + fw * 170 + rt * (i - 2.5) * 58); // (58 apart: one's held-out gun arm clear of the next;
		// six in a flat view's field)
		QCPP_LOADV (88007, I (l_p), fld::origin);
		QCPP_MULVF (88010, l_fw, 24809);
		QCPP_VADD (88007, 88007, 88010);
		F (88023) = (F (l_i) - 2.5f) * (58.0f / 64.0f); // (times slot 623's 64 below)
		QCPP_MULVF (88010, l_rt, 88023);
		QCPP_MULVF (88010, 88010, 623);
		QCPP_VADD (88007, 88007, 88010);
		I (g::parm0) = I (l_g);
		QCPP_VSTORE (g::parm1, 88007);
		QCPP_BUILTIN (839551, 2, 3); // setorigin
		// g.angles_y = vectoyaw(p.origin - g.origin);
		QCPP_LOADV (88007, I (l_p), fld::origin);
		QCPP_LOADV (88010, I (l_g), fld::origin);
		QCPP_VSUB (g::parm0, 88007, 88010);
		QCPP_BUILTIN (839555, 1, 12); // vectoyaw
		I (88023) = QCPP_ADDRESS (I (l_g), fld::angles_y, 839556);
		QCPP_STOREP (I (88023), I (l_return));
		// g.weapon = i == 5 ? WID_NAILGUN : w[i];
		if (F (l_i) == 5.0f)
		{
			F (OFS_RETURN) = 6.0f; // (WID_NAILGUN)
		}
		else
		{
			I (g::parm0) = I (l_i);
			QCPP_CALL (839559, 1, qct::ArrayGet_w);
		}
		I (88023) = QCPP_ADDRESS (I (l_g), fld::weapon, 839560);
		QCPP_STOREP (I (88023), I (l_return));
		// self = g;
		I (g::self) = I (l_g);
		// VR_AM_Spawn(kind);
		I (g::parm0) = I (l_kind);
		QCPP_CALL (839564, 1, qct::VR_AM_Spawn);
		// self = os;
		I (g::self) = I (l_os);
		// g.vr_humt_row = 1;
		I (88023) = QCPP_ADDRESS (I (l_g), fld::vr_humt_row, 839566);
		QCPP_STOREP (I (88023), I (617));
		// g.vr_humt_yaw = g.angles_y;
		I (88023) = QCPP_LOAD (I (l_g), fld::angles_y);
		I (88024) = QCPP_ADDRESS (I (l_g), fld::vr_humt_yaw, 839569);
		QCPP_STOREP (I (88024), I (88023));
		// if((opts & 1) && g.vr_wp_pack)
		F (88023) = (float)((int)F (l_opts) & (int)F (617));
		F (88024) = F (88023) != 0.0f;
		I (88024) = QCPP_LOAD (I (l_g), fld::vr_wp_pack);
		F (88023) = F (88023) && F (88024);
		if (I (88023))
		{
			// remove(g.vr_wp_pack);
			I (g::parm0) = QCPP_LOAD (I (l_g), fld::vr_wp_pack);
			QCPP_BUILTIN (839577, 1, 14); // remove
			// g.vr_wp_pack = world;
			I (88023) = QCPP_ADDRESS (I (l_g), fld::vr_wp_pack, 839578);
			QCPP_STOREP (I (88023), I (g::world));
			// g.vr_wp_worn = 0;
			I (88023) = QCPP_ADDRESS (I (l_g), fld::vr_wp_worn, 839580);
			QCPP_STOREP (I (88023), I (616));
		}
		// if(opts & 2)
		F (88023) = (float)((int)F (l_opts) & (int)F (618));
		F (88023) = F (88023) != 0.0f;
		if (I (88023))
		{
			// VR_AgArmor_Give(g, 0, 0);
			I (g::parm0) = I (l_g);
			F (g::parm1) = 0.0f;
			F (g::parm2) = 0.0f;
			QCPP_CALL (839588, 3, qct::VR_AgArmor_Give);
		}
		// if(opts & 4)
		F (88023) = (float)((int)F (l_opts) & (int)F (619));
		F (88023) = F (88023) != 0.0f;
		if (I (88023))
		{
			// if(g.vr_ag_prop) { g.vr_ag_prop.alpha = 0.001; } // (drawn not at all: ENTALPHA_ZERO; held as before)
			I (88023) = QCPP_LOAD (I (l_g), fld::vr_ag_prop);
			if (I (88023))
			{
				I (88023) = QCPP_LOAD (I (l_g), fld::vr_ag_prop);
				I (88024) = QCPP_ADDRESS (I (88023), fld::alpha, 839595);
				QCPP_STOREP (I (88024), I (54186));
			}
			// if(g.vr_ag_prop2) { g.vr_ag_prop2.alpha = 0.001; }
			I (88023) = QCPP_LOAD (I (l_g), fld::vr_ag_prop2);
			if (I (88023))
			{
				I (88023) = QCPP_LOAD (I (l_g), fld::vr_ag_prop2);
				I (88024) = QCPP_ADDRESS (I (88023), fld::alpha, 839600);
				QCPP_STOREP (I (88024), I (54186));
			}
			// made = made + (g.vr_ag ? 1 : 0);
		}
		I (88023) = QCPP_LOAD (I (l_g), fld::vr_ag);
		F (88023) = F (88023) != 0.0f;
		if (I (88023))
		{
			F (l_ternary_77522) = 1.0f;
		}
		else
		{
			F (l_ternary_77522) = 0.0f;
		}
		F (l_made) = F (l_made) + F (l_ternary_77522);
		// bprint(sprintf("humlineup: %g at %v (you %v), armed %g, look %g\n", i, g.origin, p.origin, g.vr_ag, g.vr_hum_look));
		QCPP_LOADV (g::parm2, I (l_g), fld::origin);
		QCPP_LOADV (g::parm3, I (l_p), fld::origin);
		I (g::parm4) = QCPP_LOAD (I (l_g), fld::vr_ag);
		I (g::parm5) = QCPP_LOAD (I (l_g), fld::vr_hum_look);
		I (g::parm0) = PR_SetEngineString ("humlineup: %g at %v (you %v), armed %g, look %g\n");
		I (g::parm1) = I (l_i);
		QCPP_BUILTIN (839615, 6, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (839617, 1, 21); // bprint
		// }
		F (l_i) = F (l_i) + 1.0f;
	}
	// if(opts & 8)
	F (88023) = (float)((int)F (l_opts) & (int)F (620));
	F (88023) = F (88023) != 0.0f;
	if (I (88023))
	{
		// precache_model("progs/backpack.mdl");
		I (g::parm0) = qstr::progs_backpack_mdl.id ();
		QCPP_BUILTIN (839624, 1, 19); // precache_model
		// entity pk = spawn();
		QCPP_BUILTIN (839625, 0, 13); // spawn
		I (l_pk) = I (l_return);
		// pk.classname = "vr_humt_pack";
		I (88023) = QCPP_ADDRESS (I (l_pk), fld::classname, 839627);
		QCPP_STOREP (I (88023), I (76557)); // "vr_humt_pack"
		// setmodel(pk, "progs/backpack.mdl");
		I (g::parm0) = I (l_pk);
		I (g::parm1) = qstr::progs_backpack_mdl.id ();
		QCPP_BUILTIN (839631, 2, 4); // setmodel
		// pk.vr_ag_kind = kind;
		I (88023) = QCPP_ADDRESS (I (l_pk), fld::vr_ag_kind, 839632);
		QCPP_STOREP (I (88023), I (l_kind));
		// VR_WP_Size(pk);
		I (g::parm0) = I (l_pk);
		QCPP_CALL (839635, 1, qct::VR_WP_Size);
		// pk.solid = SOLID_NOT;
		I (88023) = QCPP_ADDRESS (I (l_pk), fld::solid, 839636);
		QCPP_STOREP (I (88023), I (616));
		// pk.movetype = MOVETYPE_NONE;
		I (88023) = QCPP_ADDRESS (I (l_pk), fld::movetype, 839638);
		QCPP_STOREP (I (88023), I (616));
		// setorigin(pk, p.origin + fw * 110 + rt * 73 - '0 0 8'); // (before the row's right half, seen in the gap between its
		// last two (nailgrey: six in the row); in a flat view's field too)
		QCPP_LOADV (88007, I (l_p), fld::origin);
		QCPP_MULVF (88010, l_fw, 23730);
		QCPP_VADD (88007, 88007, 88010);
		F (88023) = 73.0f;
		QCPP_MULVF (88010, l_rt, 88023);
		QCPP_VADD (88007, 88007, 88010);
		QCPP_VSUB (88007, 88007, 54943);
		I (g::parm0) = I (l_pk);
		QCPP_VSTORE (g::parm1, 88007);
		QCPP_BUILTIN (839648, 2, 3); // setorigin
		// pk.angles_y = vectoyaw(p.origin - pk.origin) + 180; // (its back to you: the side a wearer shows)
		QCPP_LOADV (88007, I (l_p), fld::origin);
		QCPP_LOADV (88010, I (l_pk), fld::origin);
		QCPP_VSUB (g::parm0, 88007, 88010);
		QCPP_BUILTIN (839652, 1, 12); // vectoyaw
		F (88023) = F (l_return) + 180.0f;
		I (88024) = QCPP_ADDRESS (I (l_pk), fld::angles_y, 839654);
		QCPP_STOREP (I (88024), I (88023));
		// pk.vr_humt_yaw = pk.angles_y;
		I (88023) = QCPP_LOAD (I (l_pk), fld::angles_y);
		I (88024) = QCPP_ADDRESS (I (l_pk), fld::vr_humt_yaw, 839657);
		QCPP_STOREP (I (88024), I (88023));
		// pk.vr_hum_look = kind * 16 + VR_HUM_CAT_EXPLOSIVE + 4096; // (its own look: a worn pack's, its wearer's + 4096)
		F (88023) = F (l_kind) * 16.0f;
		F (88023) = F (88023) + F (g::VR_HUM_CAT_EXPLOSIVE_);
		F (88023) = F (88023) + 4096.0f;
		I (88024) = QCPP_ADDRESS (I (l_pk), fld::vr_hum_look, 839662);
		QCPP_STOREP (I (88024), I (88023));
		// pk.vr_humt_row = 1;
		I (88023) = QCPP_ADDRESS (I (l_pk), fld::vr_humt_row, 839664);
		QCPP_STOREP (I (88023), I (617));
		// bprint(sprintf("humlineup: a pack on its stand at %v\n", pk.origin));
		QCPP_LOADV (g::parm1, I (l_pk), fld::origin);
		I (g::parm0) = PR_SetEngineString ("humlineup: a pack on its stand at %v\n");
		QCPP_BUILTIN (839668, 2, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (839670, 1, 21); // bprint
	}
	// if(opts & 16)
	F (88023) = (float)((int)F (l_opts) & (int)F (621));
	F (88023) = F (88023) != 0.0f;
	if (I (88023))
	{
		// VR_HUM_LineupTurn(p, kind, opts, turn);
		I (g::parm0) = I (l_p);
		I (g::parm1) = I (l_kind);
		I (g::parm2) = I (l_opts);
		I (g::parm3) = I (l_turn);
		QCPP_CALL (839678, 4, qct::VR_HUM_LineupTurn);
	}
	// bprint(sprintf("humlineup: row %g: %g made\n", kind, made));
	I (g::parm0) = PR_SetEngineString ("humlineup: row %g: %g made\n");
	I (g::parm1) = I (l_kind);
	I (g::parm2) = I (l_made);
	QCPP_BUILTIN (839682, 3, 65); // sprintf
	I (g::parm0) = I (l_return);
	QCPP_BUILTIN (839684, 1, 21); // bprint
	// };
	QCPP_RETURN (0, 839685);
	return;
}

// vr_humrepl_test.qc:320
void VR_HUM_Lineup (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_Lineup);
	// VR_HUM_LineupKind(p, rint(cvar_hget(cvarh_scratch1)), 0, 0);
	qc::VR_HUM_LineupKind (p, qbi::rint (qbi::cvar_hget (G->cvarh_scratch1)), 0.0f, 0.0f);
	// };
}

// vr_humrepl_test.qc:325
void VR_HUM_CensusNow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_CensusNow);
	float armed, left, ternary, v, ternary_77504, t0, t1;
	int e;
	// float armed = 0;
	armed = 0.0f;
	// float left = 0;
	left = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// armed = armed + ((e.vr_ag && (e.flags & FL_MONSTER)) ? 1 : 0);
		t0 = E (e)->vr_ag;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
		}
		if (t0 && t1)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		armed = armed + ternary;
		// for(v = 1; v < VR_HUM_V_COUNT; v++)
		v = 1.0f;
		for (;;)
		{
			frame.loop ();
			if (!(v < G->MOVETYPE_BOUNCE_))
				break;
			// left = left + (e.classname == VR_HUM_ClassName(v) ? 1 : 0);
			t0 = E (e)->classname.bits ();
			t0 = QCPP_SEQ (QI (t0), qc::VR_HUM_ClassName (v));
			if (QI (t0))
			{
				ternary_77504 = 1.0f;
			}
			else
			{
				ternary_77504 = 0.0f;
			}
			left = left + ternary_77504;
			// }
			v = v + 1.0f;
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// bprint(sprintf("humcensus: %s monsters %g armed %g variants %g left %g\n", mapname, total_monsters, armed, vr_hum_made, left));
	bi::bprint (
	    bi::sprintf (qstr::humcensus_s_monsters_g_armed_g, G->mapname, G->total_monsters, armed, G->vr_hum_made, left));
	// bprint("humcensus: done\n");
	bi::bprint (qstr::humcensus_done_nl);
	// };
}

// vr_humrepl_test.qc:346
void VR_HUM_CensusThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_CensusThink);
	// if(!VR_Player() && time < self.ltime)
	if (QCPP_ENOT (bi::find (G->world, fld::classname, qstr::player).ofs ()) && G->time < self->ltime)
	{
		// self.nextthink = time;
		self.set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// if(self.cnt < 3) // (three frames more: its client's sign-on done, the lines reach its console)
	if (self->cnt < 3.0f)
	{
		// self.cnt = self.cnt + 1;
		self.set (&qfields::cnt, self->cnt + 1.0f);
		// self.nextthink = time;
		self.set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// VR_HUM_CensusNow();
	qc::VR_HUM_CensusNow ();
	// remove(self);
	bi::remove (self);
	// };
}

// vr_humrepl_test.qc:363
void VR_HUM_Census ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_Census);
	int w;
	// entity w = spawn();
	w = bi::spawn ().ofs ();
	// w.classname = "vr_humt_census";
	Ent (w).set (&qfields::classname, qstr::vr_humt_census);
	// w.ltime = time + 10;
	Ent (w).set (&qfields::ltime, G->time + 10.0f);
	// w.think = VR_HUM_CensusThink;
	Ent (w).set (&qfields::think, G->VR_HUM_CensusThink);
	// w.nextthink = time;
	Ent (w).set (&qfields::nextthink, G->time);
	// };
}

// vr_humrepl_test.qc:379
Str VR_HUMO_Ours (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUMO_Ours);
	// if(k == 1 || k == 7) { return "progs/vrknight.mdl"; }
	if ((k == 1.0f) || (k == 7.0f))
	{
		return qstr::progs_vrknight_mdl;
	}
	// if(k == 9) { return "progs/vrenforcer.mdl"; }
	if (k == 9.0f)
	{
		return qstr::progs_vrenforcer_mdl;
	}
	// if(k == 11) { return "progs/vrgrunt.mdl"; }
	if (k == 11.0f)
	{
		return qstr::progs_vrgrunt_mdl;
	}
	// return "progs/vrhknight.mdl";
	return qstr::progs_vrhknight_mdl;
}

// vr_humrepl_test.qc:387
Str VR_HUMO_Theirs (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUMO_Theirs);
	// if(k == 0) { return "progs/mon_dknight.mdl"; }
	if (k == 0.0f)
	{
		return qstr::progs_mon_dknight_mdl;
	}
	// if(k == 1) { return "progs/mon_dguard.mdl"; }
	if (k == 1.0f)
	{
		return qstr::progs_mon_dguard_mdl;
	}
	// if(k == 2) { return "progs/mon_dguardq.mdl"; }
	if (k == 2.0f)
	{
		return qstr::progs_mon_dguardq_mdl;
	}
	// if(k == 3) { return "progs/mon_dsergeant.mdl"; }
	if (k == 3.0f)
	{
		return qstr::progs_mon_dsergeant_mdl;
	}
	// if(k == 4) { return "progs/mon_dfury.mdl"; }
	if (k == 4.0f)
	{
		return qstr::progs_mon_dfury_mdl;
	}
	// if(k == 5) { return "progs/mon_dlord.mdl"; }
	if (k == 5.0f)
	{
		return qstr::progs_mon_dlord_mdl;
	}
	// if(k == 6) { return "progs/mon_hknight.mdl"; }
	if (k == 6.0f)
	{
		return qstr::progs_mon_hknight_mdl;
	}
	// if(k == 7) { return "progs/mon_zombiek.mdl"; }
	if (k == 7.0f)
	{
		return qstr::progs_mon_zombiek_mdl;
	}
	// if(k == 8) { return "progs/mon_justice.mdl"; }
	if (k == 8.0f)
	{
		return qstr::progs_mon_justice_mdl;
	}
	// if(k == 9) { return "progs/mon_centurion.mdl"; }
	if (k == 9.0f)
	{
		return qstr::progs_mon_centurion_mdl;
	}
	// if(k == 10) { return "progs/mon_judge.mdl"; }
	if (k == 10.0f)
	{
		return qstr::progs_mon_judge_mdl;
	}
	// return "progs/mon_skullwiz.mdl";
	return qstr::progs_mon_skullwiz_mdl;
}

// vr_humrepl_test.qc:403
Ent VR_HUMO_Prop (Str m, glm::vec3 at, float yaw, float a)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUMO_Prop);
	int e;
	// entity e = spawn();
	e = bi::spawn ().ofs ();
	// e.classname = "vr_humo_prop";
	Ent (e).set (&qfields::classname, qstr::vr_humo_prop);
	// e.vr_humo_prop = 1;
	Ent (e).set (&qfields::vr_humo_prop, 1.0f);
	// precache_model(m);
	bi::precache_model (m);
	// setmodel(e, m);
	bi::setmodel (Ent (e), m);
	// setorigin(e, at);
	bi::setorigin (Ent (e), at);
	// e.solid = SOLID_NOT;
	Ent (e).set (&qfields::solid, 0.0f);
	// e.movetype = MOVETYPE_NONE;
	Ent (e).set (&qfields::movetype, 0.0f);
	// e.frame = 0;
	Ent (e).set (&qfields::frame, 0.0f);
	// e.angles_y = yaw;
	QSETF (e, fld::angles_y, 839848, yaw);
	// e.alpha = a;
	Ent (e).set (&qfields::alpha, a);
	// return e;
	return Ent (e);
}

// vr_humrepl_test.qc:419
void VR_HUM_Overlay (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HUM_Overlay);
	float k, far_, ternary, gap, ternary_77514, face;
	int e, next, ours, theirs;
	glm::vec3 fw, rt, mid;
	// entity e = findflags(world, vr_humo_prop, 1);
	e = bi::findflags (G->world, fld::vr_humo_prop, 1.0f).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next = findflags(e, vr_humo_prop, 1);
		next = bi::findflags (Ent (e), fld::vr_humo_prop, 1.0f).ofs ();
		// remove(e);
		bi::remove (Ent (e));
		// e = next;
		e = next;
	}
	// }
	// float k = rint(cvar_hget(cvarh_scratch1));
	k = qbi::rint (qbi::cvar_hget (G->cvarh_scratch1));
	// if(k < 0 || k >= VR_HUMO_COUNT)
	if ((k < 0.0f) || (k >= G->IID_EMPATHY_SHIELDS_))
	{
		// bprint(sprintf("humoverlay: no pair %g (0..%g)\n", k, VR_HUMO_COUNT - 1));
		bi::bprint (bi::sprintf (qstr::humoverlay_no_pair_g_0_g, k, 11.0f));
		// return;
		return;
	}
	// string ours = VR_HUMO_Ours(k);
	ours = qc::VR_HUMO_Ours (k).id ();
	// string theirs = VR_HUMO_Theirs(k);
	theirs = qc::VR_HUMO_Theirs (k).id ();
	// makevectors([0, p.angles_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// vector fw = v_forward;
	fw = G->v_forward;
	// vector rt = v_right;
	rt = G->v_right;
	// float far = k == 10 ? 210 : 140; // (the judicator twice our height)
	if (k == 10.0f)
	{
		ternary = 210.0f;
	}
	else
	{
		ternary = 140.0f;
	}
	far_ = ternary;
	// float gap = k == 10 ? 80 : 50;
	if (k == 10.0f)
	{
		ternary_77514 = 80.0f;
	}
	else
	{
		ternary_77514 = 50.0f;
	}
	gap = ternary_77514;
	// vector mid = p.origin + fw * far;
	mid = E (p)->origin + (fw * far_);
	// float face = vectoyaw(p.origin - mid);
	face = bi::vectoyaw (E (p)->origin - mid);
	// VR_HUMO_Prop(ours, mid - rt * gap * 1.5, face, 0);
	qc::VR_HUMO_Prop (Str (ours), mid - ((rt * gap) * 1.5f), face, 0.0f);
	// VR_HUMO_Prop(ours, mid - rt * gap * 0.5, face, 0);
	qc::VR_HUMO_Prop (Str (ours), mid - ((rt * gap) * 0.5f), face, 0.0f);
	// VR_HUMO_Prop(theirs, mid - rt * gap * 0.5, face, 0.45);
	qc::VR_HUMO_Prop (Str (theirs), mid - ((rt * gap) * 0.5f), face, 0.449999988f);
	// VR_HUMO_Prop(theirs, mid + rt * gap * 0.5, face, 0);
	qc::VR_HUMO_Prop (Str (theirs), mid + ((rt * gap) * 0.5f), face, 0.0f);
	// VR_HUMO_Prop(ours, mid + rt * gap * 1.5, face + 90, 0);
	qc::VR_HUMO_Prop (Str (ours), mid + ((rt * gap) * 1.5f), face + 90.0f, 0.0f);
	// VR_HUMO_Prop(theirs, mid + rt * gap * 1.5, face + 90, 0.45);
	qc::VR_HUMO_Prop (Str (theirs), mid + ((rt * gap) * 1.5f), face + 90.0f, 0.449999988f);
	// bprint(sprintf("humoverlay: pair %g: %s %s\n", k, ours, theirs));
	bi::bprint (bi::sprintf (qstr::humoverlay_pair_g_s_s_nl, k, ours, theirs));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_w ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_w (F (OFS_PARM0));
}
void VR_HUMT_Used ()
{
	float* const qg = qcvm->globals;
	qc::VR_HUMT_Used ();
	QCPP_DONEG ();
}
void VR_HUMT_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_HUMT_Spawn (F (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void VR_HUMT_Cat ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HUMT_Cat (F (OFS_PARM0));
}
void VR_HUMT_Looks ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HUMT_Looks ();
}
void VR_HUMT_ClientThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_HUMT_ClientThink ();
	QCPP_DONEG ();
}
void VR_HUM_Test ()
{
	float* const qg = qcvm->globals;
	qc::VR_HUM_Test (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_HUM_LineupTurn ()
{
	float* const qg = qcvm->globals;
	qc::VR_HUM_LineupTurn (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_HUM_LineupKind ()
{
	float* const qg = qcvm->globals;
	qc::VR_HUM_LineupKind (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_HUM_Lineup ()
{
	float* const qg = qcvm->globals;
	qc::VR_HUM_Lineup (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_HUM_CensusNow ()
{
	float* const qg = qcvm->globals;
	qc::VR_HUM_CensusNow ();
	QCPP_DONEG ();
}
void VR_HUM_CensusThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_HUM_CensusThink (game::self ());
	QCPP_DONEG ();
}
void VR_HUM_Census ()
{
	float* const qg = qcvm->globals;
	qc::VR_HUM_Census ();
	QCPP_DONEG ();
}
void VR_HUMO_Ours ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_HUMO_Ours (F (OFS_PARM0)).id ();
}
void VR_HUMO_Theirs ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_HUMO_Theirs (F (OFS_PARM0)).id ();
}
void VR_HUMO_Prop ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_HUMO_Prop (Str (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3)).ofs ();
}
void VR_HUM_Overlay ()
{
	float* const qg = qcvm->globals;
	qc::VR_HUM_Overlay (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
