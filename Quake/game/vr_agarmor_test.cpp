// vr_agarmor_test.cpp -- the game code of QuakeC's vr_agarmor_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "world.h" // (MOVE_)
#include "game_consts.h"
#include "decls/vr_agarmor.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/weapons.h"
#include "gview/vr_agarmor_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS
	#include "../vr/vr_view_probes.hpp"

namespace
{
namespace g
{
constexpr int vr_ar_hp = 4711;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ART_Check = 4114;
constexpr int VR_ART_PieceDebris = 4115;
constexpr int VR_ART_Wear = 4116;
constexpr int VR_ART_ClientWear = 4117;
constexpr int VR_ART_SplitCheckBy = 4118;
constexpr int VR_ART_SpawnKind = 4119;
constexpr int VR_ART_Spawn = 4120;
constexpr int VR_ART_Hit = 4121;
constexpr int VR_ART_Count = 4122;
constexpr int VR_ART_Run = 4123;
constexpr int VR_ART_PlateShot = 4124;
constexpr int VR_ART_RunEnforcer = 4125;
constexpr int VR_ART_RunKnight = 4126;
constexpr int VR_ART_Heard = 4127;
constexpr int VR_ART_Kill = 4128;
constexpr int VR_ART_CheckDead = 4129;
constexpr int VR_ART_Deaths = 4130;
constexpr int VR_AgArmor_TestFrame = 4131;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_cut_once_the_pauldron_broke {59029}; // "a cut once the pauldron broke let through"
constexpr game::StrImm a_cut_under_the_unbroken_pauldron {59028}; // "a cut under the unbroken pauldron stopped"
constexpr game::StrImm agarmor_test {59059}; // "agarmor test"
constexpr game::StrImm agarmor_test_13_break_g_nl {59062}; // "agarmor test: 13 break %g\n"
constexpr game::StrImm agarmor_test_fail_s_nl {59012}; // "agarmor test: FAIL %s\n"
constexpr game::StrImm agarmor_test_pass_s_nl {59011}; // "agarmor test: PASS %s\n"
constexpr game::StrImm an_unarmoured_grunt_takes_all_of {59030}; // "an unarmoured grunt takes all of it (%g of 10, %g of 13)"
constexpr game::StrImm both_killed_health_g_g {59052}; // "both killed (health %g, %g)"
constexpr game::StrImm both_ragdolls_knight_g_death_knight {59053}; // "both ragdolls (knight %g, death knight %g; else timed out)"
constexpr game::StrImm death_knight {59054}; // "death knight"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer {55673}; // "enforcer"
constexpr game::StrImm enforcer_rule_1_10_on_the {59038}; // "enforcer: rule 1: 10 on the cuirass takes %g (0), pool %g"
constexpr game::StrImm enforcer_s_a_shot_at_each {59036}; // "enforcer (%s): a shot at each plate strikes that plate (w..."
constexpr game::StrImm enforcer_the_client_s_word_type {59067}; // "enforcer: the client's word: type %g, pieces %g, wear %g ..."
constexpr game::StrImm enforcer_the_power_pack_no_plate {59037}; // "enforcer: the power pack no plate (piece %g), 10 there ta..."
constexpr game::StrImm enforcer_the_right_pauldron_broken_its {
    59039}; // "enforcer: the right pauldron broken, its debris %s (skin ..."
constexpr game::StrImm enforcer_the_skill_s_roll_dresses {59041}; // "enforcer: the skill's roll dresses it (type %g, pieces %g)"
constexpr game::StrImm enforcer_wear_on_the_server_g {59043}; // "enforcer: wear on the server %g (4099: the cuirass batter..."
constexpr game::StrImm every_piece_broke_into_debris_g {59063}; // "every piece broke into debris (%g of %g; %g half models p..."
constexpr game::StrImm g_g {59035}; // " %g:%g"
constexpr game::StrImm gibbed_g_plates_shed_8 {59032}; // "gibbed: %g plates shed (8)"
constexpr game::StrImm grunt {55662}; // "grunt"
constexpr game::StrImm grunt_vr_agarmor_split_0 {59023}; // "grunt, vr_agarmor_split 0"
constexpr game::StrImm h {55414}; // "h"
constexpr game::StrImm headshot_of_g_on_a_helmet {59024}; // "headshot of %g on a helmet takes %g (%g), the pop stopped"
constexpr game::StrImm headshot_of_g_with_no_helmet {59026}; // "headshot of %g with no helmet takes %g, the pop stands"
constexpr game::StrImm knight {55675}; // "knight"
constexpr game::StrImm knights_the_client_s_word_wear {59065}; // "knights: the client's word (wear %g, %g; the server's %g,..."
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_5 {58905}; // "0.5"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm pellets_cuirass_g_g_pauldron_g {59027}; // "pellets: cuirass %g -> %g, pauldron %g -> %g, health took..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_vrenforcer_mdl {57901}; // "progs/vrenforcer.mdl"
constexpr game::StrImm progs_vrgrunt_mdl {57967}; // "progs/vrgrunt.mdl"
constexpr game::StrImm progs_vrhknight_mdl {57945}; // "progs/vrhknight.mdl"
constexpr game::StrImm progs_vrknight_mdl {57934}; // "progs/vrknight.mdl"
constexpr game::StrImm rule_0_10_on_green_cuirass {59017}; // "rule 0: 10 on green cuirass takes %g (7), pool %g -> %g"
constexpr game::StrImm rule_0_10_on_red_takes {59018}; // "rule 0: 10 on red takes %g (2)"
constexpr game::StrImm rule_1_10_on_the_cuirass {59019}; // "rule 1: 10 on the cuirass takes %g (0), pool %g"
constexpr game::StrImm rule_1_60_past_a_pool {59021}; // "rule 1: 60 past a pool of %g takes %g (0), the cuirass br..."
constexpr game::StrImm s_a_blow_of_4_on {59047}; // "%s: a blow of 4 on a red cuirass: sparks (%g), no blood (%g)"
constexpr game::StrImm s_piece_g_broke_into_g {59015}; // "%s: piece %g broke into %g halves (%s, %s), %g apart, mas..."
constexpr game::StrImm s_piece_g_broke_off_whole {59014}; // "%s: piece %g broke off whole (%g piece: %s, mass %g of %g)"
constexpr game::StrImm s_rule_1_10_on_the {59045}; // "%s: rule 1: 10 on the cuirass takes %g (0), pool %g"
constexpr game::StrImm s_s_a_shot_at_each {59044}; // "%s (%s): a shot at each plate strikes that plate (wrong: ..."
constexpr game::StrImm s_s_corpse_wears_both_pauldrons {59050}; // "%s's corpse wears both pauldrons (pieces %g)"
constexpr game::StrImm s_s_ragdoll_where_it_fell {59051}; // "%s's ragdoll where it fell: %.1f units from its death's p..."
constexpr game::StrImm s_the_right_pauldron_broken_its {59046}; // "%s: the right pauldron broken, its debris %s (skin %g: th..."
constexpr game::StrImm s_the_skill_s_roll_dresses {59048}; // "%s: the skill's roll dresses it (type %g, pieces %g)"
constexpr game::StrImm s_wear_on_the_server_g {59049}; // "%s: wear on the server %g (4099: the cuirass battered, th..."
constexpr game::StrImm skill_g_g_of_200_armoured {59033}; // "skill %g: %g of 200 armoured (chance %g), %g of them off ..."
constexpr game::StrImm the_broken_cuirass_falls_as_a {59022}; // "the broken cuirass falls as a physics prop (%s, rigid %g)..."
constexpr game::StrImm the_debris_gone_after_its_fade {59066}; // "the debris gone after its fade (else timed out)"
constexpr game::StrImm the_level_s_load_precached_the {59064}; // "the level's load precached the armed kinds' plates (%g)"
constexpr game::StrImm the_pieces_found_at_their_places {59016}; // "the pieces found at their places (cuirass %g, helmet %g, ..."
constexpr game::StrImm vr_agarmor_block_cuts {51187}; // "vr_agarmor_block_cuts"
constexpr game::StrImm vr_agarmor_debris_time {51188}; // "vr_agarmor_debris_time"
constexpr game::StrImm vr_agarmor_helmet_head {51190}; // "vr_agarmor_helmet_head"
constexpr game::StrImm vr_agarmor_rule {51196}; // "vr_agarmor_rule"
constexpr game::StrImm vr_agarmor_skill {59040}; // "vr_agarmor_skill"
constexpr game::StrImm vr_agarmor_split {51209}; // "vr_agarmor_split"
constexpr game::StrImm vr_agarmor_test {51211}; // "vr_agarmor_test"
constexpr game::StrImm vr_ar_debris {57979}; // "vr_ar_debris"
constexpr game::StrImm vr_ragdoll_speeds_nl_vr_ragdoll {59055}; // "vr_ragdoll_speeds\nvr_ragdoll_list\necho agarmor deaths o..."
constexpr game::StrImm wear_the_cuirass_at_20_of {59034}; // "wear: the cuirass at 20 of 31 dented (wear %g), at 10 bat..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_agarmor_test.qc:32
void VR_ART_Check (float ok, Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_Check);
	// if(ok)
	if (ok != 0.0f)
	{
		// VR_Test_Count(TRUE);
		qc::VR_Test_Count (1.0f);
		// VR_Test_Print(sprintf("agarmor test: PASS %s\n", what));
		qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::agarmor_test_pass_s_nl, what).bits ())));
		// };
		return;
	}
	// VR_Test_Count(FALSE);
	qc::VR_Test_Count (0.0f);
	// VR_Test_Print(sprintf("agarmor test: FAIL %s\n", what));
	qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::agarmor_test_fail_s_nl, what).bits ())));
	// };
}

// vr_agarmor_test.qc:55
float VR_ART_PieceDebris (Str base, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_PieceDebris);
	float t1 = F (77508); // (read before written on a path: the VM's slot)
	float n, mine, t0;
	int whole, h, ternary, ternary_77506;
	// string whole = VR_AgArmor_ModelOf(base, i);
	whole = qc::VR_AgArmor_ModelOf (base, i).id ();
	// float n = 0;
	n = 0.0f;
	// vr_art_deb = world;
	G->vr_art_deb = G->world;
	// vr_art_deb2 = world;
	G->vr_art_deb2 = G->world;
	// vr_art_deb_mass = 0;
	G->vr_art_deb_mass = 0.0f;
	// vr_art_deb_bad = 0;
	G->vr_art_deb_bad = 0.0f;
	// for(entity h = find(world, classname, "vr_ar_debris"); h != world; h = find(h, classname, "vr_ar_debris"))
	h = bi::find (G->world, fld::classname, qstr::vr_ar_debris).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!(h != G->world.ofs ()))
			break;
		// float mine = h.model == whole || substring(h.model, 0, strlen(whole) + 1) == strcat(whole, "h");
		t0 = QCPP_SEQ (E (h)->model, whole);
		if (!QI (t0))
		{
			t1 = bi::strlen (Str (whole)) + 1.0f;
			t1 = bi::substring (E (h)->model, 0.0f, t1).bits ();
			t1 = QCPP_SEQ (QI (t1), bi::strcat (Str (whole), qstr::h).id ());
		}
		mine = t0 || t1;
		// if(!mine || h.nextthink < time + VR_AgArmor_DebrisTime() - 0.01 || h.cnt == -77)
		t0 = !mine;
		if (!QI (t0))
		{
			t1 = E (h)->nextthink;
			F (OFS_RETURN) = qc::VR_AgArmor_DebrisTime ();
			t1 = t1 < ((G->time + F (OFS_RETURN)) - 0.00999999978f);
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = E (h)->cnt == -77.0f;
		}
		if (t0 || t1)
		{
			// continue; // (another's, or older: made before this frame, or checked already: VR_ART_SplitCheckBy)
			// n = n + 1;
		}
		else
		{
			n = n + 1.0f;
			// vr_art_deb2 = vr_art_deb != world ? h : world;
			if (G->vr_art_deb != G->world)
			{
				ternary = h;
			}
			else
			{
				ternary = G->world.ofs ();
			}
			G->vr_art_deb2 = Ent (ternary);
			// vr_art_deb = vr_art_deb == world ? h : vr_art_deb;
			if (G->vr_art_deb == G->world)
			{
				ternary_77506 = h;
			}
			else
			{
				ternary_77506 = G->vr_art_deb.ofs ();
			}
			G->vr_art_deb = Ent (ternary_77506);
			// vr_art_deb_mass = vr_art_deb_mass + h.vr_prop_mass;
			G->vr_art_deb_mass = G->vr_art_deb_mass + E (h)->vr_prop_mass;
			// vr_art_deb_bad = vr_art_deb_bad + (h.vr_rigid != 1 || (h.flags & FL_FORCEGRABBABLE) || vlen(h.maxs - h.mins) < 1);
			t0 = E (h)->vr_rigid != 1.0f;
			if (!QI (t0))
			{
				t1 = (float)((int)E (h)->flags & (int)qk::FL_FORCEGRABBABLE);
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				t1 = qbi::vlen (E (h)->maxs - E (h)->mins) < 1.0f;
			}
			G->vr_art_deb_bad = G->vr_art_deb_bad + (t0 || t1);
			// }
		}
		h = bi::find (Ent (h), fld::classname, qstr::vr_ar_debris).ofs ();
	}
	// return n;
	return n;
}

// vr_agarmor_test.qc:80
float VR_ART_Wear (Ent e)
{
	const FnFrame frame (fnum::VR_ART_Wear);
	// float(entity e) VR_ART_Wear = { return e.vr_ar_wear + e.vr_ar_wear2 * 4096; };
	return E (e)->vr_ar_wear + (E (e)->vr_ar_wear2 * 4096.0f);
}

// vr_agarmor_test.qc:82
float VR_ART_ClientWear (Ent c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_ClientWear);
	#ifdef QVR_DEDICATED
	(void)c;
	return -1.0f;
	#else
	float w66, ternary, t0;
	// float w66 = ragdollbone(c, '2 0 0', QVR_ARMOR_CLIENT);
	w66 = qvr::viewprobes::receivedArmour (NUM_FOR_EDICT (c.ed ()), 2);
	// return w66 < 0 ? -1 : w66 + ragdollbone(c, '3 0 0', QVR_ARMOR_CLIENT) * 4096;
	if (w66 < 0.0f)
	{
		ternary = -1.0f;
		return ternary;
	}
	t0 = qvr::viewprobes::receivedArmour (NUM_FOR_EDICT (c.ed ()), 3) * 4096.0f;
	ternary = w66 + t0;
	return ternary;
	#endif
}

// vr_agarmor_test.qc:92
void VR_ART_SplitCheckBy (game::Fn check, Str who, Str base, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_SplitCheckBy);
	float n, whole, ternary, apart, ternary_77507, t0, t1;
	// float n = VR_ART_PieceDebris(base, i);
	n = qc::VR_ART_PieceDebris (base, i);
	// float whole = i == 0 ? 4 : 1.5;
	if (i == 0.0f)
	{
		ternary = 4.0f;
	}
	else
	{
		ternary = 1.5f;
	}
	whole = ternary;
	// if(vr_art_deb != world)
	if (G->vr_art_deb != G->world)
	{
		// vr_art_deb.cnt = -77; // (checked: a later break of the same piece this frame counts its own)
		G->vr_art_deb.set (&qfields::cnt, -77.0f);
	}
	// if(vr_art_deb2 != world)
	if (G->vr_art_deb2 != G->world)
	{
		// vr_art_deb2.cnt = -77;
		G->vr_art_deb2.set (&qfields::cnt, -77.0f);
	}
	// if(!cvar_hget(cvarh_vr_agarmor_split) || i == VR_AR_HELMET)
	t0 = !qbi::cvar_hget (G->cvarh_vr_agarmor_split);
	t1 = i == qk::VR_AR_HELMET;
	if (t0 || t1)
	{
		// check(n == 1 && vr_art_deb.model == VR_AgArmor_ModelOf(base, i) && vr_art_deb_bad == 0 && vr_art_deb_mass == whole,
		t0 = n == 1.0f;
		if (QI (t0))
		{
			t1 = E (G->vr_art_deb)->model.bits ();
			t1 = QCPP_SEQ (QI (t1), qc::VR_AgArmor_ModelOf (base, i));
		}
		t0 = t0 && t1;
		t0 = t0 && (G->vr_art_deb_bad == 0.0f);
		t0 = t0 && (G->vr_art_deb_mass == whole);
		// sprintf("%s: piece %g broke off whole (%g piece: %s, mass %g of %g)", who, i, n, vr_art_deb.model, vr_art_deb_mass, whole));
		bi::sprintf (qstr::s_piece_g_broke_off_whole, who, i, n, E (G->vr_art_deb)->model.bits (), G->vr_art_deb_mass, whole);
		QCALLD (check, t0, F (OFS_RETURN));
		// return;
		return;
	}
	// float apart = vr_art_deb2 != world ? vlen(vr_art_deb2.origin - vr_art_deb.origin) : 0;
	if (G->vr_art_deb2 != G->world)
	{
		t0 = qbi::vlen (E (G->vr_art_deb2)->origin - E (G->vr_art_deb)->origin);
		ternary_77507 = t0;
	}
	else
	{
		ternary_77507 = 0.0f;
	}
	apart = ternary_77507;
	// check(n == 2 && vr_art_deb.model != vr_art_deb2.model && vr_art_deb_bad == 0 && apart > 1 &&
	t0 = n == 2.0f && QCPP_SNE (E (G->vr_art_deb)->model, E (G->vr_art_deb2)->model);
	t0 = t0 && (G->vr_art_deb_bad == 0.0f);
	t1 = apart > 1.0f;
	t0 = t0 && t1;
	if (QI (t0))
	{
		// fabs(vr_art_deb_mass - whole) < 0.001 && vr_art_deb.vr_prop_mass == vr_art_deb2.vr_prop_mass,
		t1 = qbi::fabs (G->vr_art_deb_mass - whole) < 0.00100000005f;
	}
	t0 = (t0 && t1) && E (G->vr_art_deb)->vr_prop_mass == E (G->vr_art_deb2)->vr_prop_mass;
	// who, i, n, vr_art_deb.model, vr_art_deb2.model, apart, vr_art_deb_mass));
	bi::sprintf (qstr::s_piece_g_broke_into_g,
	             who,
	             i,
	             n,
	             E (G->vr_art_deb)->model.bits (),
	             E (G->vr_art_deb2)->model.bits (),
	             apart,
	             G->vr_art_deb_mass);
	QCALLD (check, t0, F (OFS_RETURN));
	// };
}

// vr_agarmor_test.qc:118
Ent VR_ART_SpawnKind (Ent p, float side, float kind, float ahead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_SpawnKind);
	int oldself, g_;
	glm::vec3 fw, v0;
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// vector fw = v_forward;
	fw = G->v_forward;
	// fw_z = 0;
	fw.z = 0.0f;
	// fw = normalize(fw);
	fw = qbi::normalize (fw);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, p.origin + fw * ahead + v_right * side);
	v0 = E (p)->origin + (fw * ahead);
	bi::setorigin (G->self, v0 + (G->v_right * side));
	// self.angles_y = vectoyaw(p.origin - self.origin);
	bi::vectoyaw (E (p)->origin - E (G->self)->origin);
	QSETF (G->self, fld::angles_y, 281160, F (OFS_RETURN));
	// self.weapon = -1; // (its fists)
	game::self ().set (&qfields::weapon, -1.0f);
	// VR_AM_Spawn(kind);
	qc::VR_AM_Spawn (kind);
	// entity g = self;
	g_ = G->self.ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// g.vr_ar_type = 0;
	Ent (g_).set (&qfields::vr_ar_type, 0.0f);
	// g.vr_ar_mask = 0;
	Ent (g_).set (&qfields::vr_ar_mask, 0.0f);
	// g.health = 1000;
	Ent (g_).set (&qfields::health, 1000.0f);
	// return g;
	return Ent (g_);
}

// vr_agarmor_test.qc:137
Ent VR_ART_Spawn (Ent p, float side)
{
	const FnFrame frame (fnum::VR_ART_Spawn);
	// entity(entity p, float side) VR_ART_Spawn = { return VR_ART_SpawnKind(p, side, 0, 128); };
	return qc::VR_ART_SpawnKind (p, side, 0.0f, 128.0f);
}

// vr_agarmor_test.qc:141
float VR_ART_Hit (Ent g_, glm::vec3 p, float part, float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_Hit);
	float h0;
	// float h0 = g.health;
	h0 = E (g_)->health;
	// VR_Hit_SetZone(g, part, p);
	qc::VR_Hit_SetZone (g_, part, p);
	// T_Damage(g, world, world, d);
	qc::T_Damage (g_, G->world, G->world, d);
	// return h0 - g.health;
	return h0 - E (g_)->health;
}

// vr_agarmor_test.qc:149
float VR_ART_Count (float m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_Count);
	float n, i, t0;
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < VR_AR_PIECES; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < qk::VR_AR_PIECES))
			break;
		// n = n + ((m & VR_AgArmor_Bit(i)) != 0);
		t0 = (float)((int)m & (int)qc::VR_AgArmor_Bit (i));
		n = n + (t0 != 0.0f);
		// }
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_agarmor_test.qc:160
void VR_ART_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_Run);
	float i, d, hp, n, f0, c0, c1, c2, made, pieces, split0, sp, m, halve, dm, ternary, h0, h2, hb, d2, sk, chance,
	    best, want, got, bad, w1, t0, t1;
	int a, deb;
	glm::vec3 pc, ph, pp, ternary_77528, v1;
	// entity a = vr_art_a;
	a = G->vr_art_a.ofs ();
	// float f0 = a.frame; // (its pain frames move its arms: the places found in this one, so put back before each hit)
	f0 = E (a)->frame;
	// vector pc = limbpiece(a, 0, 10);
	pc = bi::limbpiece (Ent (a), 0.0f, 10.0f);
	// vector ph = limbpiece(a, 1, 10);
	ph = bi::limbpiece (Ent (a), 1.0f, 10.0f);
	// vector pp = limbpiece(a, 2, 14);
	pp = bi::limbpiece (Ent (a), 2.0f, 14.0f);
	// float c0 = ragdollbone(a, pc, QVR_ARMOR_PIECE_AT);
	c0 = bi::ragdollbone (Ent (a), pc, qk::QVR_ARMOR_PIECE_AT);
	// float c1 = ragdollbone(a, ph, QVR_ARMOR_PIECE_AT);
	c1 = bi::ragdollbone (Ent (a), ph, qk::QVR_ARMOR_PIECE_AT);
	// float c2 = ragdollbone(a, pp, QVR_ARMOR_PIECE_AT);
	c2 = bi::ragdollbone (Ent (a), pp, qk::QVR_ARMOR_PIECE_AT);
	// VR_ART_Check(c0 == 0 && c1 == 1 && c2 == 2, sprintf("the pieces found at their places (cuirass %g, helmet %g, pauldron %g)", c0, c1, c2));
	t0 = (c0 == 0.0f) && (c1 == 1.0f);
	t1 = c2 == 2.0f;
	t0 = t0 && t1;
	bi::sprintf (qstr::the_pieces_found_at_their_places, c0, c1, c2);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// cvar_set("vr_agarmor_rule", "0");
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
	// VR_AgArmor_Give(a, 1, 1023);
	qc::VR_AgArmor_Give (Ent (a), 1.0f, 1023.0f);
	// hp = a.vr_ar_hp[0];
	hp = E (a)->vr_ar_hp_0_;
	// d = VR_ART_Hit(a, pc, 0, 10);
	d = qc::VR_ART_Hit (Ent (a), pc, 0.0f, 10.0f);
	// VR_ART_Check(d == 7 && a.vr_ar_hp[0] == hp - 3, sprintf("rule 0: 10 on green cuirass takes %g (7), pool %g -> %g", d, hp, a.vr_ar_hp[0]));
	t0 = d == 7.0f;
	if (QI (t0))
	{
		t1 = E (a)->vr_ar_hp_0_ == (hp - 3.0f);
	}
	t0 = t0 && t1;
	bi::sprintf (qstr::rule_0_10_on_green_cuirass, d, hp, E (a)->vr_ar_hp_0_);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AgArmor_Give(a, 3, 1023);
	qc::VR_AgArmor_Give (Ent (a), 3.0f, 1023.0f);
	// d = VR_ART_Hit(a, pc, 0, 10);
	d = qc::VR_ART_Hit (Ent (a), pc, 0.0f, 10.0f);
	// VR_ART_Check(d == 2, sprintf("rule 0: 10 on red takes %g (2)", d));
	t0 = d == 2.0f;
	bi::sprintf (qstr::rule_0_10_on_red_takes, d);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// cvar_set("vr_agarmor_rule", "1");
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n1);
	// VR_AgArmor_Give(a, 1, 1023);
	qc::VR_AgArmor_Give (Ent (a), 1.0f, 1023.0f);
	// hp = a.vr_ar_hp[0];
	hp = E (a)->vr_ar_hp_0_;
	// d = VR_ART_Hit(a, pc, 0, 10);
	d = qc::VR_ART_Hit (Ent (a), pc, 0.0f, 10.0f);
	// VR_ART_Check(d == 0 && a.vr_ar_hp[0] == hp - 10, sprintf("rule 1: 10 on the cuirass takes %g (0), pool %g", d, a.vr_ar_hp[0]));
	t0 = d == 0.0f;
	if (QI (t0))
	{
		t1 = E (a)->vr_ar_hp_0_ == (hp - 10.0f);
	}
	t0 = t0 && t1;
	bi::sprintf (qstr::rule_1_10_on_the_cuirass, d, E (a)->vr_ar_hp_0_);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// float made = vr_ar_debris_made;
	made = G->vr_ar_debris_made;
	// hp = a.vr_ar_hp[0];
	hp = E (a)->vr_ar_hp_0_;
	// d = VR_ART_Hit(a, pc, 0, 60);
	d = qc::VR_ART_Hit (Ent (a), pc, 0.0f, 60.0f);
	// VR_ART_Check(d == 0 && !VR_AgArmor_On(a, 0) && a.vr_ar_mask == 1022,
	t0 = d == 0.0f;
	if (QI (t0))
	{
		t1 = !qc::VR_AgArmor_On (Ent (a), 0.0f);
	}
	t0 = (t0 && t1) && E (a)->vr_ar_mask == 1022.0f;
	// sprintf("rule 1: 60 past a pool of %g takes %g (0), the cuirass broken (mask %g)", hp, d, a.vr_ar_mask));
	bi::sprintf (qstr::rule_1_60_past_a_pool, hp, d, E (a)->vr_ar_mask);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// float pieces = VR_ART_PieceDebris("progs/vrgrunt.mdl", 0);
	pieces = qc::VR_ART_PieceDebris (qstr::progs_vrgrunt_mdl, 0.0f);
	// entity deb = vr_art_deb;
	deb = G->vr_art_deb.ofs ();
	// VR_ART_Check(vr_ar_debris_made == made + pieces && deb != world && deb.vr_rigid == 1 &&
	t1 = deb != G->world.ofs ();
	t0 = (G->vr_ar_debris_made == (made + pieces)) && t1;
	if (QI (t0))
	{
		t1 = E (deb)->vr_rigid == 1.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// deb.movetype == MOVETYPE_BOUNCE && !(deb.flags & FL_FORCEGRABBABLE),
		t1 = E (deb)->movetype == qk::MOVETYPE_BOUNCE;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !(float)((int)E (deb)->flags & (int)qk::FL_FORCEGRABBABLE);
	}
	t0 = t0 && t1;
	// sprintf("the broken cuirass falls as a physics prop (%s, rigid %g), not force-grabbable", deb.model, deb.vr_rigid));
	bi::sprintf (qstr::the_broken_cuirass_falls_as_a, E (deb)->model.bits (), E (deb)->vr_rigid);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_ART_SplitCheckBy(VR_ART_Check, "grunt", "progs/vrgrunt.mdl", 0);
	qc::VR_ART_SplitCheckBy (G->VR_ART_Check, qstr::grunt, qstr::progs_vrgrunt_mdl, 0.0f);
	// cvar_set("vr_agarmor_rule", "0");
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
	// float split0 = cvar_hget(cvarh_vr_agarmor_split);
	split0 = qbi::cvar_hget (G->cvarh_vr_agarmor_split);
	// cvar_set("vr_agarmor_split", "1");
	bi::cvar_set (qstr::vr_agarmor_split, qstr::n1);
	// VR_AgArmor_Give(a, 2, 1023);
	qc::VR_AgArmor_Give (Ent (a), 2.0f, 1023.0f);
	// for(float sp = 1; sp < VR_AR_PIECES; sp++)
	sp = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(sp < qk::VR_AR_PIECES))
			break;
		// VR_AgArmor_Break(a, sp);
		qc::VR_AgArmor_Break (Ent (a), sp);
		// VR_ART_SplitCheckBy(VR_ART_Check, "grunt", "progs/vrgrunt.mdl", sp);
		qc::VR_ART_SplitCheckBy (G->VR_ART_Check, qstr::grunt, qstr::progs_vrgrunt_mdl, sp);
		// }
		sp = sp + 1.0f;
	}
	// cvar_set("vr_agarmor_split", "0");
	bi::cvar_set (qstr::vr_agarmor_split, qstr::n0);
	// VR_AgArmor_Give(a, 2, 1023);
	qc::VR_AgArmor_Give (Ent (a), 2.0f, 1023.0f);
	// VR_AgArmor_Break(a, 4);
	qc::VR_AgArmor_Break (Ent (a), 4.0f);
	// VR_ART_SplitCheckBy(VR_ART_Check, "grunt, vr_agarmor_split 0", "progs/vrgrunt.mdl", 4);
	qc::VR_ART_SplitCheckBy (G->VR_ART_Check, qstr::grunt_vr_agarmor_split_0, qstr::progs_vrgrunt_mdl, 4.0f);
	// cvar_set("vr_agarmor_split", ftos(split0));
	bi::cvar_set (qstr::vr_agarmor_split, Str (QI (bi::ftos (split0).bits ())));
	// float m = cvar_hget(cvarh_vr_headshot_mult);
	m = qbi::cvar_hget (G->cvarh_vr_headshot_mult);
	// float halve = cvar_hget(cvarh_vr_positional_damage) && m > 1;
	t0 = qbi::cvar_hget (G->cvarh_vr_positional_damage);
	halve = t0 && (m > 1.0f);
	// float dm = halve ? 10 * (1 + (m - 1) * 0.5) : 10 * m;
	if (halve != 0.0f)
	{
		ternary = 10.0f * (1.0f + ((m - 1.0f) * 0.5f));
	}
	else
	{
		ternary = 10.0f * m;
	}
	dm = ternary;
	// VR_AgArmor_Give(a, 1, 1023);
	qc::VR_AgArmor_Give (Ent (a), 1.0f, 1023.0f);
	// vr_decap_ent = a;
	G->vr_decap_ent = Ent (a);
	// vr_decap_time = time;
	G->vr_decap_time = G->time;
	// vr_decap_limb = -1;
	G->vr_decap_limb = -1.0f;
	// d = VR_ART_Hit(a, ph, 1, 10 * m);
	d = qc::VR_ART_Hit (Ent (a), ph, 1.0f, 10.0f * m);
	// VR_ART_Check(d == ceil(dm - ceil(0.3 * dm)) && vr_decap_ent == world,
	t0 = d == qbi::ceil (dm - qbi::ceil (0.300000012f * dm));
	t0 = t0 && (G->vr_decap_ent == G->world);
	// sprintf("headshot of %g on a helmet takes %g (%g), the pop stopped", 10 * m, d, ceil(dm - ceil(0.3 * dm))));
	t1 = 10.0f * m;
	F (OFS_RETURN) = qbi::ceil (dm - qbi::ceil (0.300000012f * dm));
	bi::sprintf (qstr::headshot_of_g_on_a_helmet, t1, d, F (OFS_RETURN));
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AgArmor_Give(a, 1, 1023 - 2);
	qc::VR_AgArmor_Give (Ent (a), 1.0f, 1021.0f);
	// vr_decap_ent = a;
	G->vr_decap_ent = Ent (a);
	// vr_decap_time = time;
	G->vr_decap_time = G->time;
	// vr_decap_limb = -1;
	G->vr_decap_limb = -1.0f;
	// d = VR_ART_Hit(a, ph, 1, 10 * m);
	d = qc::VR_ART_Hit (Ent (a), ph, 1.0f, 10.0f * m);
	// VR_ART_Check(d == ceil(10 * m) && vr_decap_ent == a, sprintf("headshot of %g with no helmet takes %g, the pop stands", 10 * m, d));
	t0 = d == qbi::ceil (10.0f * m);
	t0 = t0 && (G->vr_decap_ent.ofs () == a);
	bi::sprintf (qstr::headshot_of_g_with_no_helmet, 10.0f * m, d);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// vr_decap_ent = world;
	G->vr_decap_ent = G->world;
	// VR_AgArmor_Give(a, 1, 1023);
	qc::VR_AgArmor_Give (Ent (a), 1.0f, 1023.0f);
	// float h0 = a.vr_ar_hp[0];
	h0 = E (a)->vr_ar_hp_0_;
	// float h2 = a.vr_ar_hp[2];
	h2 = QCPP_LOADF (a, I (g::vr_ar_hp + 2));
	// a.frame = f0;
	Ent (a).set (&qfields::frame, f0);
	// ClearMultiDamage();
	qc::ClearMultiDamage ();
	// for(i = 0; i < 6; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 6.0f))
			break;
		// VR_Hit_SetZone(a, 0, (i < 3) ? pc : pp);
		if (i < 3.0f)
		{
			ternary_77528 = pc;
		}
		else
		{
			ternary_77528 = pp;
		}
		qc::VR_Hit_SetZone (Ent (a), 0.0f, ternary_77528);
		// AddMultiDamage(a, 4);
		qc::AddMultiDamage (Ent (a), 4.0f);
		// }
		i = i + 1.0f;
	}
	// float hb = a.health;
	hb = E (a)->health;
	// ApplyMultiDamage();
	qc::ApplyMultiDamage ();
	// VR_ART_Check(a.vr_ar_hp[0] == h0 - 4 && a.vr_ar_hp[2] == h2 - 4 && hb - a.health == 16,
	t1 = h0 - 4.0f;
	t0 = E (a)->vr_ar_hp_0_ == t1;
	if (QI (t0))
	{
		t1 = QCPP_LOADF (a, I (g::vr_ar_hp + 2)) == (h2 - 4.0f);
	}
	t0 = (t0 && t1) && (hb - E (a)->health) == 16.0f;
	// sprintf("pellets: cuirass %g -> %g, pauldron %g -> %g, health took %g (16)", h0, a.vr_ar_hp[0], h2, a.vr_ar_hp[2], hb - a.health));
	bi::sprintf (qstr::pellets_cuirass_g_g_pauldron_g,
	             h0,
	             E (a)->vr_ar_hp_0_,
	             h2,
	             QCPP_LOADF (a, I (g::vr_ar_hp + 2)),
	             hb - E (a)->health);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AgArmor_Give(a, 1, 1023);
	qc::VR_AgArmor_Give (Ent (a), 1.0f, 1023.0f);
	// vr_decap_ent = a;
	G->vr_decap_ent = Ent (a);
	// vr_decap_time = time;
	G->vr_decap_time = G->time;
	// vr_decap_limb = 0;
	G->vr_decap_limb = 0.0f;
	// vr_decap_at = pp;
	G->vr_decap_at = pp;
	// a.frame = f0;
	Ent (a).set (&qfields::frame, f0);
	// VR_ART_Hit(a, pp, 2, 1);
	qc::VR_ART_Hit (Ent (a), pp, 2.0f, 1.0f);
	// VR_ART_Check(vr_decap_ent == world, "a cut under the unbroken pauldron stopped");
	qc::VR_ART_Check (float (G->vr_decap_ent == G->world), qstr::a_cut_under_the_unbroken_pauldron);
	// a.vr_ar_hp[2] = 1;
	QSETF (a, I (g::vr_ar_hp + 2), 281581, 1.0f);
	// a.frame = f0;
	Ent (a).set (&qfields::frame, f0);
	// VR_ART_Hit(a, pp, 2, 10);
	qc::VR_ART_Hit (Ent (a), pp, 2.0f, 10.0f);
	// vr_decap_ent = a;
	G->vr_decap_ent = Ent (a);
	// vr_decap_time = time;
	G->vr_decap_time = G->time;
	// vr_decap_limb = 0;
	G->vr_decap_limb = 0.0f;
	// vr_decap_at = pp;
	G->vr_decap_at = pp;
	// a.frame = f0;
	Ent (a).set (&qfields::frame, f0);
	// VR_ART_Hit(a, pp, 2, 1);
	qc::VR_ART_Hit (Ent (a), pp, 2.0f, 1.0f);
	// VR_ART_Check(!VR_AgArmor_On(a, 2) && vr_decap_ent == a, "a cut once the pauldron broke let through");
	t0 = !qc::VR_AgArmor_On (Ent (a), 2.0f);
	qc::VR_ART_Check (float (t0 && float (G->vr_decap_ent.ofs () == a)), qstr::a_cut_once_the_pauldron_broke);
	// vr_decap_ent = world;
	G->vr_decap_ent = G->world;
	// d = VR_ART_Hit(vr_art_b, limbpiece(a, 0, 10) - a.origin + vr_art_b.origin, 0, 10);
	bi::limbpiece (Ent (a), 0.0f, 10.0f);
	d = qc::VR_ART_Hit (G->vr_art_b, (QV (OFS_RETURN) - E (a)->origin) + E (G->vr_art_b)->origin, 0.0f, 10.0f);
	// float d2 = VR_ART_Hit(vr_art_b, vr_art_b.origin, 1, 13);
	d2 = qc::VR_ART_Hit (G->vr_art_b, E (G->vr_art_b)->origin, 1.0f, 13.0f);
	// VR_ART_Check(d == 10 && d2 == 13 && vr_art_b.vr_ar_type == 0, sprintf("an unarmoured grunt takes all of it (%g of 10, %g of 13)", d, d2));
	t1 = d2 == 13.0f;
	t0 = ((d == 10.0f) && t1) && E (G->vr_art_b)->vr_ar_type == 0.0f;
	bi::sprintf (qstr::an_unarmoured_grunt_takes_all_of, d, d2);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AgArmor_Give(a, 2, 1023 - 1 - 16);
	qc::VR_AgArmor_Give (Ent (a), 2.0f, 1006.0f);
	// made = vr_ar_debris_made;
	made = G->vr_ar_debris_made;
	// VR_AgArmor_Shed(a, -40);
	qc::VR_AgArmor_Shed (game::self (), Ent (a), -40.0f);
	// VR_ART_Check(vr_ar_debris_made == made + 8 && a.vr_ar_mask == 0, sprintf("gibbed: %g plates shed (8)", vr_ar_debris_made - made));
	t0 = G->vr_ar_debris_made == (made + 8.0f) && E (a)->vr_ar_mask == 0.0f;
	t1 = G->vr_ar_debris_made - made;
	bi::sprintf (qstr::gibbed_g_plates_shed_8, t1);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// for(sk = 0; sk < 4; sk++)
	sk = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(sk < 4.0f))
			break;
		// float chance = VR_AgArmor_SkillValue(sk, 0);
		chance = qc::VR_AgArmor_SkillValue (sk, 0.0f);
		// float best = VR_AgArmor_SkillValue(sk, 1);
		best = qc::VR_AgArmor_SkillValue (sk, 1.0f);
		// float want = VR_AgArmor_SkillValue(sk, 2);
		want = qc::VR_AgArmor_SkillValue (sk, 2.0f);
		// float got = 0;
		got = 0.0f;
		// float bad = 0;
		bad = 0.0f;
		// for(i = 0; i < 200; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 200.0f))
				break;
			// VR_AgArmor_Roll(sk, a.origin + [i * 37, i * 11, 0]);
			v1.x = i * 37.0f;
			v1.y = i * 11.0f;
			v1.z = 0.0f;
			qc::VR_AgArmor_Roll (sk, E (a)->origin + v1);
			// if(vr_ar_roll_type > 0)
			if (G->vr_ar_roll_type > 0.0f)
			{
				// got = got + 1;
				got = got + 1.0f;
				// n = VR_ART_Count(vr_ar_roll_mask);
				n = qc::VR_ART_Count (G->vr_ar_roll_mask);
				// bad = bad + (vr_ar_roll_type > best || n != want || !(vr_ar_roll_mask & 1));
				t1 = n != want;
				t0 = (G->vr_ar_roll_type > best) || t1;
				if (!QI (t0))
				{
					t1 = !(float)((int)G->vr_ar_roll_mask & (int)1.0f);
				}
				bad = bad + (t0 || t1);
			}
			// }
			i = i + 1.0f;
		}
		// VR_ART_Check(fabs(got / 200 - chance) <= 0.05 && bad == 0,
		t0 = qbi::fabs ((got / 200.0f) - chance) <= 0.0500000007f;
		t1 = bad == 0.0f;
		t0 = t0 && t1;
		// sprintf("skill %g: %g of 200 armoured (chance %g), %g of them off the cap or the count", sk, got, chance, bad));
		bi::sprintf (qstr::skill_g_g_of_200_armoured, sk, got, chance, bad);
		qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
		// }
		sk = sk + 1.0f;
	}
	// cvar_set("vr_agarmor_rule", "1");
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n1);
	// VR_AgArmor_Give(a, 1, 1023);
	qc::VR_AgArmor_Give (Ent (a), 1.0f, 1023.0f);
	// a.frame = f0;
	Ent (a).set (&qfields::frame, f0);
	// VR_ART_Hit(a, pc, 0, 11);
	qc::VR_ART_Hit (Ent (a), pc, 0.0f, 11.0f);
	// float w1 = VR_ART_Wear(a);
	w1 = qc::VR_ART_Wear (Ent (a));
	// a.frame = f0;
	Ent (a).set (&qfields::frame, f0);
	// VR_ART_Hit(a, pc, 0, 10);
	qc::VR_ART_Hit (Ent (a), pc, 0.0f, 10.0f);
	// VR_ART_Check(w1 == 1 && VR_ART_Wear(a) == 1 + 4096 && a.vr_ar_hp[0] == 10,
	t0 = w1 == 1.0f;
	if (QI (t0))
	{
		t1 = qc::VR_ART_Wear (Ent (a)) == 4097.0f;
	}
	t0 = (t0 && t1) && E (a)->vr_ar_hp_0_ == 10.0f;
	// sprintf("wear: the cuirass at 20 of 31 dented (wear %g), at 10 battered (%g)", w1, VR_ART_Wear(a)));
	F (OFS_RETURN) = qc::VR_ART_Wear (Ent (a));
	bi::sprintf (qstr::wear_the_cuirass_at_20_of, w1, F (OFS_RETURN));
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// cvar_set("vr_agarmor_rule", "0");
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
	// };
}

// vr_agarmor_test.qc:331
float VR_ART_PlateShot (Ent c, float piece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_PlateShot);
	float ternary, k, got, first, ternary_77527, ternary_77528, t0;
	int pl;
	glm::vec3 mid, fwd, side, out, ternary_77518, ternary_77521, ternary_77524;
	// vector mid = limbpiece(c, piece, 10);
	mid = bi::limbpiece (c, piece, 10.0f);
	// if(piece <= 1)
	if (piece <= 1.0f)
	{
		// return ragdollbone(c, mid, QVR_ARMOR_PIECE_AT);
		return bi::ragdollbone (c, mid, qk::QVR_ARMOR_PIECE_AT);
	}
	// makevectors([0, c.angles_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (c)->angles.y);
	// vector fwd = v_forward;
	fwd = G->v_forward;
	// vector side = v_right * (((mid - c.origin) * v_right) < 0 ? -1 : 1);
	if (qdot (mid - E (c)->origin, G->v_right) < 0.0f)
	{
		ternary = -1.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	side = G->v_right * ternary;
	// entity pl = VR_Player();
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// float k, got, first = -3;
	first = -3.0f;
	// for(k = 0; k < 4; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 4.0f))
			break;
		// vector out = k == 0 ? fwd : k == 1 ? side : k == 2 ? -side : -fwd;
		if (k == 0.0f)
		{
			ternary_77518 = fwd;
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77521 = side;
			}
			else
			{
				if (k == 2.0f)
				{
					ternary_77524 = glm::vec3 (0.0f, 0.0f, 0.0f) - side;
				}
				else
				{
					ternary_77524 = glm::vec3 (0.0f, 0.0f, 0.0f) - fwd;
				}
				ternary_77521 = ternary_77524;
			}
			ternary_77518 = ternary_77521;
		}
		out = ternary_77518;
		// traceline(mid + out * 64, mid - out * 24, MOVE_HITMODEL, pl);
		bi::traceline (mid + (out * 64.0f), mid - (out * 24.0f), MOVE_HITMODEL, Ent (pl));
		// got = trace_ent == c ? ragdollbone(c, trace_endpos, QVR_ARMOR_PIECE_AT) : -3;
		if (G->trace_ent == c)
		{
			t0 = bi::ragdollbone (c, G->trace_endpos, qk::QVR_ARMOR_PIECE_AT);
			ternary_77527 = t0;
		}
		else
		{
			ternary_77527 = -3.0f;
		}
		got = ternary_77527;
		// if(got == piece)
		if (got == piece)
		{
			// return got;
			return got;
		}
		// first = k == 0 ? got : first;
		if (k == 0.0f)
		{
			ternary_77528 = got;
		}
		else
		{
			ternary_77528 = first;
		}
		first = ternary_77528;
		// }
		k = k + 1.0f;
	}
	// return first;
	return first;
}

// vr_agarmor_test.qc:359
void VR_ART_RunEnforcer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_RunEnforcer);
	float t2 = F (84052); // (read before written on a path: the VM's slot)
	float d, hp, f0, i, found, bad, cp, made, pieces, chance, rolled, t0, t1;
	int c, miss, ternary, deb, base;
	glm::vec3 pc, ph, pp, pack, v0;
	// entity c = vr_art_c;
	c = G->vr_art_c.ofs ();
	// float f0 = c.frame;
	f0 = E (c)->frame;
	// vector pc = limbpiece(c, 0, 10);
	pc = bi::limbpiece (Ent (c), 0.0f, 10.0f);
	// vector ph = limbpiece(c, 1, 10);
	ph = bi::limbpiece (Ent (c), 1.0f, 10.0f);
	// vector pp = limbpiece(c, 3, 10);
	pp = bi::limbpiece (Ent (c), 3.0f, 10.0f);
	// float i, found, bad = 0;
	bad = 0.0f;
	// string miss = "";
	miss = qstr::empty.id ();
	// for(i = 0; i < VR_AR_PIECES; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < qk::VR_AR_PIECES))
			break;
		// found = VR_ART_PlateShot(c, i);
		found = qc::VR_ART_PlateShot (Ent (c), i);
		// bad = bad + (found != i);
		bad = bad + (found != i);
		// miss = found != i ? strcat(miss, sprintf(" %g:%g", i, found)) : miss;
		if (found != i)
		{
			bi::sprintf (qstr::g_g, i, found);
			t0 = bi::strcat (Str (miss), Str (QI (F (OFS_RETURN)))).bits ();
			ternary = QI (t0);
		}
		else
		{
			ternary = miss;
		}
		miss = ternary;
		// }
		i = i + 1.0f;
	}
	// VR_ART_Check(c.model == "progs/vrenforcer.mdl" && bad == 0,
	t0 = QCPP_SEQ (E (c)->model, qstr::progs_vrenforcer_mdl) && (bad == 0.0f);
	// sprintf("enforcer (%s): a shot at each plate strikes that plate (wrong: %g%s)", c.model, bad, miss));
	bi::sprintf (qstr::enforcer_s_a_shot_at_each, E (c)->model.bits (), bad, miss);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// makevectors(c.angles);
	bi::makevectors (E (c)->angles);
	// vector pack = c.origin - v_forward * 20 + v_up * 15;
	v0 = E (c)->origin - (G->v_forward * 20.0f);
	pack = v0 + (G->v_up * 15.0f);
	// float cp = ragdollbone(c, pack, QVR_ARMOR_PIECE_AT);
	cp = bi::ragdollbone (Ent (c), pack, qk::QVR_ARMOR_PIECE_AT);
	// cvar_set("vr_agarmor_rule", "1");
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n1);
	// VR_AgArmor_Give(c, 2, 1023);
	qc::VR_AgArmor_Give (Ent (c), 2.0f, 1023.0f);
	// hp = c.vr_ar_hp[0];
	hp = E (c)->vr_ar_hp_0_;
	// c.frame = f0;
	Ent (c).set (&qfields::frame, f0);
	// d = VR_ART_Hit(c, pack, 0, 10);
	d = qc::VR_ART_Hit (Ent (c), pack, 0.0f, 10.0f);
	// VR_ART_Check(cp == -1 && d == 10 && c.vr_ar_hp[0] == hp, sprintf("enforcer: the power pack no plate (piece %g), 10 there takes %g", cp, d));
	t1 = d == 10.0f;
	t0 = (cp == -1.0f) && t1;
	if (QI (t0))
	{
		t1 = E (c)->vr_ar_hp_0_ == hp;
	}
	t0 = t0 && t1;
	bi::sprintf (qstr::enforcer_the_power_pack_no_plate, cp, d);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// c.frame = f0;
	Ent (c).set (&qfields::frame, f0);
	// d = VR_ART_Hit(c, pc, 0, 10);
	d = qc::VR_ART_Hit (Ent (c), pc, 0.0f, 10.0f);
	// VR_ART_Check(d == 0 && c.vr_ar_hp[0] == hp - 10, sprintf("enforcer: rule 1: 10 on the cuirass takes %g (0), pool %g", d, c.vr_ar_hp[0]));
	t0 = d == 0.0f;
	if (QI (t0))
	{
		t2 = hp - 10.0f;
		t1 = E (c)->vr_ar_hp_0_ == t2;
	}
	t0 = t0 && t1;
	bi::sprintf (qstr::enforcer_rule_1_10_on_the, d, E (c)->vr_ar_hp_0_);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// float made = vr_ar_debris_made;
	made = G->vr_ar_debris_made;
	// c.frame = f0;
	Ent (c).set (&qfields::frame, f0);
	// d = VR_ART_Hit(c, pp, 2, 60);
	d = qc::VR_ART_Hit (Ent (c), pp, 2.0f, 60.0f);
	// float pieces = VR_ART_PieceDebris("progs/vrenforcer.mdl", 3);
	pieces = qc::VR_ART_PieceDebris (qstr::progs_vrenforcer_mdl, 3.0f);
	// entity deb = vr_art_deb;
	deb = G->vr_art_deb.ofs ();
	// VR_ART_Check(!VR_AgArmor_On(c, 3) && vr_ar_debris_made == made + pieces && deb != world && deb.skin == 1 + 6 &&
	t0 = !qc::VR_AgArmor_On (Ent (c), 3.0f) && G->vr_ar_debris_made == (made + pieces);
	t1 = deb != G->world.ofs ();
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (deb)->skin == 7.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (vr_art_deb2 == world || vr_art_deb2.skin == deb.skin),
		t1 = G->vr_art_deb2 == G->world || E (G->vr_art_deb2)->skin == E (deb)->skin;
	}
	t0 = t0 && t1;
	// sprintf("enforcer: the right pauldron broken, its debris %s (skin %g: the battered yellow)", deb.model, deb.skin));
	bi::sprintf (qstr::enforcer_the_right_pauldron_broken_its, E (deb)->model.bits (), E (deb)->skin);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_ART_SplitCheckBy(VR_ART_Check, "enforcer", "progs/vrenforcer.mdl", 3);
	qc::VR_ART_SplitCheckBy (G->VR_ART_Check, qstr::enforcer, qstr::progs_vrenforcer_mdl, 3.0f);
	// cvar_set("vr_agarmor_rule", "0");
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
	// string base = strcat("vr_agarmor_skill", ftos(max(0, min(3, floor(skill)))));
	F (OFS_RETURN) = qbi::floor (G->skill);
	F (OFS_RETURN) = qbi::min_ (3.0f, F (OFS_RETURN));
	bi::ftos (qbi::max_ (0.0f, F (OFS_RETURN)));
	base = bi::strcat (qstr::vr_agarmor_skill, Str (QI (F (OFS_RETURN)))).id ();
	// float chance = cvar(base);
	chance = bi::cvar (Str (base));
	// cvar_set(base, "1");
	bi::cvar_set (Str (base), qstr::n1);
	// c.vr_ar_type = 0;
	Ent (c).set (&qfields::vr_ar_type, 0.0f);
	// c.vr_ar_mask = 0;
	Ent (c).set (&qfields::vr_ar_mask, 0.0f);
	// VR_AgArmor_Spawn(c);
	qc::VR_AgArmor_Spawn (Ent (c));
	// float rolled = c.vr_ar_type;
	rolled = E (c)->vr_ar_type;
	// cvar_set(base, ftos(chance));
	bi::cvar_set (Str (base), Str (QI (bi::ftos (chance).bits ())));
	// VR_ART_Check(rolled > 0 && (c.vr_ar_mask & 1), sprintf("enforcer: the skill's roll dresses it (type %g, pieces %g)", rolled, c.vr_ar_mask));
	t0 = rolled > 0.0f && (float)((int)E (c)->vr_ar_mask & (int)1.0f);
	bi::sprintf (qstr::enforcer_the_skill_s_roll_dresses, rolled, E (c)->vr_ar_mask);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AgArmor_Give(c, 2, 1023);
	qc::VR_AgArmor_Give (Ent (c), 2.0f, 1023.0f);
	// cvar_set("vr_agarmor_rule", "1");
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n1);
	// c.frame = f0;
	Ent (c).set (&qfields::frame, f0);
	// VR_ART_Hit(c, pc, 0, 32);
	qc::VR_ART_Hit (Ent (c), pc, 0.0f, 32.0f);
	// c.frame = f0;
	Ent (c).set (&qfields::frame, f0);
	// VR_ART_Hit(c, ph, 0, 7); // (no headshot's multiplier: the piece is the point's)
	qc::VR_ART_Hit (Ent (c), ph, 0.0f, 7.0f);
	// cvar_set("vr_agarmor_rule", "0");
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
	// vr_art_cwear = VR_ART_Wear(c);
	G->vr_art_cwear = qc::VR_ART_Wear (Ent (c));
	// VR_ART_Check(vr_art_cwear == 1 + 2 + 4096, sprintf("enforcer: wear on the server %g (4099: the cuirass battered, the helmet dented)", vr_art_cwear));
	t0 = G->vr_art_cwear == 4099.0f;
	bi::sprintf (qstr::enforcer_wear_on_the_server_g, G->vr_art_cwear);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// };
}

// vr_agarmor_test.qc:431
float VR_ART_RunKnight (Ent c, Str mdl, Str who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_RunKnight);
	float d, hp, s0, b0, f0, i, found, bad, made, pieces, chance, rolled, rmask, t0, t1;
	int miss, ternary, deb, base;
	glm::vec3 pc, ph, pp;
	// float f0 = c.frame;
	f0 = E (c)->frame;
	// vector pc = limbpiece(c, 0, 10);
	pc = bi::limbpiece (c, 0.0f, 10.0f);
	// vector ph = limbpiece(c, 1, 10);
	ph = bi::limbpiece (c, 1.0f, 10.0f);
	// vector pp = limbpiece(c, 3, 10);
	pp = bi::limbpiece (c, 3.0f, 10.0f);
	// float i, found, bad = 0;
	bad = 0.0f;
	// string miss = "";
	miss = qstr::empty.id ();
	// for(i = 0; i < VR_AR_PIECES; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < qk::VR_AR_PIECES))
			break;
		// found = VR_ART_PlateShot(c, i);
		found = qc::VR_ART_PlateShot (c, i);
		// bad = bad + (found != i);
		bad = bad + (found != i);
		// miss = found != i ? strcat(miss, sprintf(" %g:%g", i, found)) : miss;
		if (found != i)
		{
			bi::sprintf (qstr::g_g, i, found);
			t0 = bi::strcat (Str (miss), Str (QI (F (OFS_RETURN)))).bits ();
			ternary = QI (t0);
		}
		else
		{
			ternary = miss;
		}
		miss = ternary;
		// }
		i = i + 1.0f;
	}
	// VR_ART_Check(c.model == mdl && bad == 0,
	t1 = bad == 0.0f;
	t0 = QCPP_SEQ (E (c)->model, mdl) && t1;
	// sprintf("%s (%s): a shot at each plate strikes that plate (wrong: %g%s)", who, c.model, bad, miss));
	bi::sprintf (qstr::s_s_a_shot_at_each, who, E (c)->model.bits (), bad, miss);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// cvar_set("vr_agarmor_rule", "1");
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n1);
	// VR_AgArmor_Give(c, 2, 1023);
	qc::VR_AgArmor_Give (c, 2.0f, 1023.0f);
	// hp = c.vr_ar_hp[0];
	hp = E (c)->vr_ar_hp_0_;
	// c.frame = f0;
	c.set (&qfields::frame, f0);
	// d = VR_ART_Hit(c, pc, 0, 10);
	d = qc::VR_ART_Hit (c, pc, 0.0f, 10.0f);
	// VR_ART_Check(d == 0 && c.vr_ar_hp[0] == hp - 10, sprintf("%s: rule 1: 10 on the cuirass takes %g (0), pool %g", who, d, c.vr_ar_hp[0]));
	t0 = d == 0.0f && E (c)->vr_ar_hp_0_ == (hp - 10.0f);
	bi::sprintf (qstr::s_rule_1_10_on_the, who, d, E (c)->vr_ar_hp_0_);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// float made = vr_ar_debris_made;
	made = G->vr_ar_debris_made;
	// c.frame = f0;
	c.set (&qfields::frame, f0);
	// d = VR_ART_Hit(c, pp, 2, 60);
	d = qc::VR_ART_Hit (c, pp, 2.0f, 60.0f);
	// float pieces = VR_ART_PieceDebris(mdl, 3);
	pieces = qc::VR_ART_PieceDebris (mdl, 3.0f);
	// entity deb = vr_art_deb;
	deb = G->vr_art_deb.ofs ();
	// VR_ART_Check(!VR_AgArmor_On(c, 3) && vr_ar_debris_made == made + pieces && deb != world && deb.skin == 1 + 6,
	t0 = !qc::VR_AgArmor_On (c, 3.0f) && G->vr_ar_debris_made == (made + pieces);
	t1 = deb != G->world.ofs ();
	t0 = (t0 && t1) && E (deb)->skin == 7.0f;
	// sprintf("%s: the right pauldron broken, its debris %s (skin %g: the battered yellow)", who, deb.model, deb.skin));
	bi::sprintf (qstr::s_the_right_pauldron_broken_its, who, E (deb)->model.bits (), E (deb)->skin);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_ART_SplitCheckBy(VR_ART_Check, who, mdl, 3);
	qc::VR_ART_SplitCheckBy (G->VR_ART_Check, who, mdl, 3.0f);
	// VR_AgArmor_Give(c, 3, 1023);
	qc::VR_AgArmor_Give (c, 3.0f, 1023.0f);
	// makevectors(c.angles);
	bi::makevectors (E (c)->angles);
	// s0 = vr_ar_fx_sparks;
	s0 = G->vr_ar_fx_sparks;
	// b0 = vr_blood_sent;
	b0 = G->vr_blood_sent;
	// VR_HitBlood(c, pc, v_forward * 200, 4);
	qc::VR_HitBlood (c, pc, G->v_forward * 200.0f, 4.0f);
	// VR_ART_Check(vr_ar_fx_sparks == s0 + 1 && vr_blood_sent == b0,
	t0 = (G->vr_ar_fx_sparks == (s0 + 1.0f)) && (G->vr_blood_sent == b0);
	// sprintf("%s: a blow of 4 on a red cuirass: sparks (%g), no blood (%g)", who, vr_ar_fx_sparks - s0, vr_blood_sent - b0));
	bi::sprintf (qstr::s_a_blow_of_4_on, who, G->vr_ar_fx_sparks - s0, G->vr_blood_sent - b0);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// cvar_set("vr_agarmor_rule", "0");
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
	// string base = strcat("vr_agarmor_skill", ftos(max(0, min(3, floor(skill)))));
	F (OFS_RETURN) = qbi::floor (G->skill);
	F (OFS_RETURN) = qbi::min_ (3.0f, F (OFS_RETURN));
	bi::ftos (qbi::max_ (0.0f, F (OFS_RETURN)));
	base = bi::strcat (qstr::vr_agarmor_skill, Str (QI (F (OFS_RETURN)))).id ();
	// float chance = cvar(base);
	chance = bi::cvar (Str (base));
	// cvar_set(base, "1");
	bi::cvar_set (Str (base), qstr::n1);
	// c.vr_ar_type = 0;
	c.set (&qfields::vr_ar_type, 0.0f);
	// c.vr_ar_mask = 0;
	c.set (&qfields::vr_ar_mask, 0.0f);
	// VR_AgArmor_Spawn(c);
	qc::VR_AgArmor_Spawn (c);
	// float rolled = c.vr_ar_type;
	rolled = E (c)->vr_ar_type;
	// float rmask = c.vr_ar_mask;
	rmask = E (c)->vr_ar_mask;
	// cvar_set(base, ftos(chance));
	bi::cvar_set (Str (base), Str (QI (bi::ftos (chance).bits ())));
	// VR_ART_Check(rolled > 0 && (rmask & 1), sprintf("%s: the skill's roll dresses it (type %g, pieces %g)", who, rolled, rmask));
	t0 = (rolled > 0.0f) && (float)((int)rmask & (int)1.0f);
	bi::sprintf (qstr::s_the_skill_s_roll_dresses, who, rolled, rmask);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AgArmor_Give(c, 2, 1023);
	qc::VR_AgArmor_Give (c, 2.0f, 1023.0f);
	// cvar_set("vr_agarmor_rule", "1");
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n1);
	// c.frame = f0;
	c.set (&qfields::frame, f0);
	// VR_ART_Hit(c, pc, 0, 32);
	qc::VR_ART_Hit (c, pc, 0.0f, 32.0f);
	// c.frame = f0;
	c.set (&qfields::frame, f0);
	// VR_ART_Hit(c, ph, 0, 7);
	qc::VR_ART_Hit (c, ph, 0.0f, 7.0f);
	// cvar_set("vr_agarmor_rule", "0");
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
	// VR_ART_Check(VR_ART_Wear(c) == 1 + 2 + 4096, sprintf("%s: wear on the server %g (4099: the cuirass battered, the helmet dented)", who, VR_ART_Wear(c)));
	t0 = qc::VR_ART_Wear (c) == 4099.0f;
	F (OFS_RETURN) = qc::VR_ART_Wear (c);
	bi::sprintf (qstr::s_wear_on_the_server_g, who, F (OFS_RETURN));
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// return VR_ART_Wear(c);
	return qc::VR_ART_Wear (c);
}

// vr_agarmor_test.qc:494
float VR_ART_Heard (Ent c, float wear)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_Heard);
	#ifdef QVR_DEDICATED
	(void)c;
	(void)wear;
	return 0.0f;
	#else
	float t1 = F (84051); // (read before written on a path: the VM's slot)
	float t0;
	// return VR_ART_ClientWear(c) == wear && ragdollbone(c, '0 0 0', QVR_ARMOR_CLIENT) == c.vr_ar_type &&
	t0 = qc::VR_ART_ClientWear (c) == wear;
	if (QI (t0))
	{
		t1 = qvr::viewprobes::receivedArmour (NUM_FOR_EDICT (c.ed ()), 0) == E (c)->vr_ar_type;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// ragdollbone(c, '1 0 0', QVR_ARMOR_CLIENT) == c.vr_ar_mask;
		t1 = qvr::viewprobes::receivedArmour (NUM_FOR_EDICT (c.ed ()), 1) == E (c)->vr_ar_mask;
	}
	return t0 && t1;
	#endif
}

// vr_agarmor_test.qc:503
void VR_ART_Kill (Ent e, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_Kill);
	float t1 = F (84051); // (read before written on a path: the VM's slot)
	float n;
	int t0;
	// e.health = 1;
	e.set (&qfields::health, 1.0f);
	// for(n = 0; n < 40 && e.health > 0; n++)
	n = 0.0f;
	for (;;)
	{
		frame.loop ();
		t0 = QI (n < 40.0f);
		if (t0)
		{
			t1 = E (e)->health > 0.0f;
		}
		if (!(QF (t0) && t1))
			break;
		// T_Damage(e, p, p, 4); // (small blows: no gibbing; the cuirass may take some)
		qc::T_Damage (e, p, p, 4.0f);
		// }
		n = n + 1.0f;
	}
	// };
}

// vr_agarmor_test.qc:513
void VR_ART_CheckDead (Ent e, glm::vec3 died, Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_CheckDead);
	float moved, t0;
	// VR_ART_Check(VR_AgArmor_On(e, 2) && VR_AgArmor_On(e, 3),
	t0 = qc::VR_AgArmor_On (e, 2.0f);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_AgArmor_On (e, 3.0f);
	}
	t0 = t0 && F (OFS_RETURN);
	// sprintf("%s's corpse wears both pauldrons (pieces %g)", what, e.vr_ar_mask));
	bi::sprintf (qstr::s_s_corpse_wears_both_pauldrons, what, E (e)->vr_ar_mask);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// float moved = vlen(e.origin - died);
	moved = qbi::vlen (E (e)->origin - died);
	// VR_ART_Check(moved < 48, sprintf("%s's ragdoll where it fell: %.1f units from its death's place (under 48)", what, moved));
	t0 = moved < 48.0f;
	bi::sprintf (qstr::s_s_ragdoll_where_it_fell, what, moved);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// };
}

// vr_agarmor_test.qc:521
void VR_ART_Deaths ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_Deaths);
	float t1 = F (84051); // (read before written on a path: the VM's slot)
	float ready, t0;
	int p;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(vr_art_state == 1)
	if (G->vr_art_state == 1.0f)
	{
		// VR_ART_Kill(vr_art_k, p);
		qc::VR_ART_Kill (G->vr_art_k, Ent (p));
		// VR_ART_Kill(vr_art_dk, p);
		qc::VR_ART_Kill (G->vr_art_dk, Ent (p));
		// VR_ART_Check(vr_art_k.health <= 0 && vr_art_dk.health <= 0, sprintf("both killed (health %g, %g)", vr_art_k.health,
		t0 = E (G->vr_art_k)->health <= 0.0f;
		if (QI (t0))
		{
			t1 = E (G->vr_art_dk)->health <= 0.0f;
		}
		t0 = t0 && t1;
		// vr_art_dk.health));
		bi::sprintf (qstr::both_killed_health_g_g, E (G->vr_art_k)->health, E (G->vr_art_dk)->health);
		qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_art_kdied = vr_art_k.origin;
		G->vr_art_kdied = E (G->vr_art_k)->origin;
		// vr_art_dkdied = vr_art_dk.origin;
		G->vr_art_dkdied = E (G->vr_art_dk)->origin;
		// vr_art_state = 2;
		G->vr_art_state = 2.0f;
		// vr_art_until = time + 15;
		G->vr_art_until = G->time + 15.0f;
		// return;
		return;
	}
	// if(vr_art_state == 2)
	if (G->vr_art_state == 2.0f)
	{
		// float ready = isragdoll(vr_art_k) && (vr_art_k.vr_corpse == 2 || vr_art_k.vr_corpse_dying) && isragdoll(vr_art_dk) &&
		t0 = bi::isragdoll (G->vr_art_k);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (E (G->vr_art_k)->vr_corpse == 2.0f) || E (G->vr_art_k)->vr_corpse_dying;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			bi::isragdoll (G->vr_art_dk);
		}
		t0 = t0 && F (OFS_RETURN);
		if (QI (t0))
		{
			// (vr_art_dk.vr_corpse == 2 || vr_art_dk.vr_corpse_dying);
			t1 = (E (G->vr_art_dk)->vr_corpse == 2.0f) || E (G->vr_art_dk)->vr_corpse_dying;
		}
		ready = t0 && t1;
		// if(!ready && time < vr_art_until)
		if ((!ready) && (G->time < G->vr_art_until))
		{
			// return;
			return;
		}
		// VR_ART_Check(ready, sprintf("both ragdolls (knight %g, death knight %g; else timed out)", isragdoll(vr_art_k), isragdoll(vr_art_dk)));
		t0 = bi::isragdoll (G->vr_art_k);
		bi::isragdoll (G->vr_art_dk);
		bi::sprintf (qstr::both_ragdolls_knight_g_death_knight, t0, F (OFS_RETURN));
		qc::VR_ART_Check (ready, Str (QI (F (OFS_RETURN))));
		// vr_art_state = 3;
		G->vr_art_state = 3.0f;
		// vr_art_until = time + 3;
		G->vr_art_until = G->time + 3.0f;
		// return;
		return;
	}
	// if(time < vr_art_until)
	if (G->time < G->vr_art_until)
	{
		// return;
		return;
	}
	// VR_ART_CheckDead(vr_art_k, vr_art_kdied, "knight");
	qc::VR_ART_CheckDead (G->vr_art_k, G->vr_art_kdied, qstr::knight);
	// VR_ART_CheckDead(vr_art_dk, vr_art_dkdied, "death knight");
	qc::VR_ART_CheckDead (G->vr_art_dk, G->vr_art_dkdied, qstr::death_knight);
	// vr_art_mode = 0;
	G->vr_art_mode = 0.0f;
	// vr_art_state = 0;
	G->vr_art_state = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// localcmd("vr_ragdoll_speeds\nvr_ragdoll_list\necho agarmor deaths over\n");
	bi::localcmd (qstr::vr_ragdoll_speeds_nl_vr_ragdoll);
	// };
}

// vr_agarmor_test.qc:567
void VR_AgArmor_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_TestFrame);
	float request, k24, i24, k, i, bi, want, ternary, kh, heard, t0, t1;
	int p, e24, e3, g_, c;
	// if(vr_aft_busy)
	if (G->vr_aft_busy != 0.0f)
	{
		// VR_AgArmor_FxTestFrame(0);
		qc::VR_AgArmor_FxTestFrame (0.0f);
		// return;
		return;
	}
	// if(vr_ars_busy)
	if (G->vr_ars_busy != 0.0f)
	{
		// VR_ARS_Frame(0); // (10-12: vr_agarmor_shot_test.qc)
		qc::VR_ARS_Frame (0.0f);
		// return;
		return;
	}
	// if(vr_bat_busy)
	if (G->vr_bat_busy != 0.0f)
	{
		// VR_BAT_Frame(0); // (15: the beasts' armour, vr_beastarmour_test.qc)
		qc::VR_BAT_Frame (0.0f);
		// return;
		return;
	}
	// if(vr_dlt_busy)
	if (G->vr_dlt_busy != 0.0f)
	{
		// VR_DLT_Frame(0); // (21: the drawn body smooth, the armour in step; vr_beastarmour_test.qc)
		qc::VR_DLT_Frame (0.0f);
		// return;
		return;
	}
	// if(vr_ttk_busy)
	if (G->vr_ttk_busy != 0.0f)
	{
		// VR_TTK_Frame(0); // (22: time to kill, armoured and bare; vr_beastarmour_test.qc)
		qc::VR_TTK_Frame (0.0f);
		// return;
		return;
	}
	// if(vr_arc_busy)
	if (G->vr_arc_busy != 0.0f)
	{
		// VR_ARC_Frame(0); // (23: the cost of the armour on the drawn body, ten ogres; vr_beastarmour_test.qc)
		qc::VR_ARC_Frame (0.0f);
		// return;
		return;
	}
	// if(vr_art_state == 0)
	if (G->vr_art_state == 0.0f)
	{
		// if(cvar_hget(cvarh_vr_agarmor_test) == 0)
		t0 = qbi::cvar_hget (G->cvarh_vr_agarmor_test) == 0.0f;
		if (QI (t0))
		{
			// return;
			return;
		}
		// entity p = VR_Player();
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		// if(!p)
		if (!p)
		{
			// return; // (the request kept for when the player is in: `map x; vr_agarmor_test n` asks in the level's first frames)
			return;
		}
		// float request = cvar_hget(cvarh_vr_agarmor_test);
		request = qbi::cvar_hget (G->cvarh_vr_agarmor_test);
		// cvar_set("vr_agarmor_test", "0");
		bi::cvar_set (qstr::vr_agarmor_test, qstr::n0);
		// if(request == 5)
		if (request == 5.0f)
		{
			// VR_AgArmor_FxTestFrame(1); // (ragdolls, cuts, debris, sparks: vr_agarmor_fx_test.qc)
			qc::VR_AgArmor_FxTestFrame (1.0f);
			// return;
			return;
		}
		// if(request >= 10 && request <= 12)
		if ((request >= 10.0f) && (request <= 12.0f))
		{
			// VR_ARS_Frame(request); // (real shots at every plate, an absorbed shot's push, a thrown plate)
			qc::VR_ARS_Frame (request);
			// return;
			return;
		}
		// if(request >= 15 && request <= 20)
		if ((request >= 15.0f) && (request <= 20.0f))
		{
			// VR_BAT_Frame(request); // (the beasts' armour: the test, the scene, the renders; vr_beastarmour_test.qc)
			qc::VR_BAT_Frame (request);
			// return;
			return;
		}
		// if(request == 21)
		if (request == 21.0f)
		{
			// VR_DLT_Frame(request); // (doglerp: the drawn body smooth, the armour in step; vr_beastarmour_test.qc)
			qc::VR_DLT_Frame (request);
			// return;
			return;
		}
		// if(request == 22)
		if (request == 22.0f)
		{
			// VR_TTK_Frame(request); // (armourhits: time to kill, armoured and bare; vr_beastarmour_test.qc)
			qc::VR_TTK_Frame (request);
			// return;
			return;
		}
		// if(request == 23)
		if (request == 23.0f)
		{
			// VR_ARC_Frame(request); // (armourrebuild: the armour on the drawn body's cost, ten ogres; vr_beastarmour_test.qc)
			qc::VR_ARC_Frame (request);
			// return;
			return;
		}
		// if(request >= 25 && request <= 27)
		if ((request >= 25.0f) && (request <= 27.0f))
		{
			// VR_BMP_Frame(request); // (beastmp: an armoured ogre and scrag for the MP test, a part broken, killed; vr_beastarmour_test.qc)
			qc::VR_BMP_Frame (request);
			// return;
			return;
		}
		// if(request == 2)
		if (request == 2.0f)
		{
			// VR_AgArmor_Give(VR_ART_Spawn(p, -44), 1, 1023);
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_ART_Spawn (Ent (p), -44.0f).bits ())), 1.0f, 1023.0f);
			// VR_AgArmor_Give(VR_ART_Spawn(p, 0), 2, 1023);
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_ART_Spawn (Ent (p), 0.0f).bits ())), 2.0f, 1023.0f);
			// VR_AgArmor_Give(VR_ART_Spawn(p, 44), 3, 1023);
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_ART_Spawn (Ent (p), 44.0f).bits ())), 3.0f, 1023.0f);
			// return;
			return;
		}
		// if(request == 24)
		if (request == 24.0f)
		{
			// float k24 = cvar_hget(cvarh_temp1);
			k24 = qbi::cvar_hget (G->cvarh_temp1);
			// for(i24 = 0; i24 < 4; i24++)
			i24 = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(i24 < 4.0f))
					break;
				// entity e24 = VR_ART_SpawnKind(p, -57 + 38 * i24, k24, 370);
				e24 = qc::VR_ART_SpawnKind (Ent (p), -57.0f + (38.0f * i24), k24, 370.0f).ofs ();
				// e24.angles_y = e24.angles_y - 35;
				QSETF (e24, fld::angles_y, 282637, E (e24)->angles.y - 35.0f);
				// if(i24 > 0)
				if (i24 > 0.0f)
				{
					// VR_AgArmor_Give(e24, i24, 1023);
					qc::VR_AgArmor_Give (Ent (e24), i24, 1023.0f);
				}
				// }
				i24 = i24 + 1.0f;
			}
			// return;
			return;
		}
		// if(request == 3)
		if (request == 3.0f)
		{
			// entity e3 = VR_ART_SpawnKind(p, -44, 1, 128);
			e3 = qc::VR_ART_SpawnKind (Ent (p), -44.0f, 1.0f, 128.0f).ofs ();
			// VR_AgArmor_Give(e3, 1, 1023);
			qc::VR_AgArmor_Give (Ent (e3), 1.0f, 1023.0f);
			// e3 = VR_ART_SpawnKind(p, 0, 1, 128);
			e3 = qc::VR_ART_SpawnKind (Ent (p), 0.0f, 1.0f, 128.0f).ofs ();
			// e3.angles_y = e3.angles_y + 90;
			QSETF (e3, fld::angles_y, 282668, E (e3)->angles.y + 90.0f);
			// VR_AgArmor_Give(e3, 2, 1023);
			qc::VR_AgArmor_Give (Ent (e3), 2.0f, 1023.0f);
			// e3 = VR_ART_SpawnKind(p, 44, 1, 128);
			e3 = qc::VR_ART_SpawnKind (Ent (p), 44.0f, 1.0f, 128.0f).ofs ();
			// e3.angles_y = e3.angles_y + 180;
			QSETF (e3, fld::angles_y, 282682, E (e3)->angles.y + 180.0f);
			// VR_AgArmor_Give(e3, 3, 1023);
			qc::VR_AgArmor_Give (Ent (e3), 3.0f, 1023.0f);
			// return;
			return;
		}
		// if(request == 6)
		if (request == 6.0f)
		{
			// VR_AgArmor_Give(VR_ART_SpawnKind(p, -40, 0, 80), 2, 1023);
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_ART_SpawnKind (Ent (p), -40.0f, 0.0f, 80.0f).bits ())), 2.0f, 1023.0f);
			// VR_AgArmor_Give(VR_ART_SpawnKind(p, 40, 1, 80), 2, 1023);
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_ART_SpawnKind (Ent (p), 40.0f, 1.0f, 80.0f).bits ())), 2.0f, 1023.0f);
			// return;
			return;
		}
		// if(request == 8)
		if (request == 8.0f)
		{
			// VR_AgArmor_Give(VR_ART_SpawnKind(p, -44, 2, 110), 2, 1023);
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_ART_SpawnKind (Ent (p), -44.0f, 2.0f, 110.0f).bits ())), 2.0f, 1023.0f);
			// VR_AgArmor_Give(VR_ART_SpawnKind(p, 44, 3, 130), 2, 1023);
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_ART_SpawnKind (Ent (p), 44.0f, 3.0f, 130.0f).bits ())), 2.0f, 1023.0f);
			// return;
			return;
		}
		// if(request == 14)
		if (request == 14.0f)
		{
			// VR_AgArmor_Give(VR_ART_SpawnKind(p, -44, 2, 110), 2, 2);
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_ART_SpawnKind (Ent (p), -44.0f, 2.0f, 110.0f).bits ())), 2.0f, 2.0f);
			// VR_AgArmor_Give(VR_ART_SpawnKind(p, 44, 3, 130), 2, 2);
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_ART_SpawnKind (Ent (p), 44.0f, 3.0f, 130.0f).bits ())), 2.0f, 2.0f);
			// return;
			return;
		}
		// if(request == 9)
		if (request == 9.0f)
		{
			// VR_Test_BeginFlags("agarmor test", VR_TEST_LOUD); // (its lines printed without developer 1)
			qc::VR_Test_BeginFlags (qstr::agarmor_test, 1.0f);
			// vr_art_k = VR_ART_SpawnKind(p, -48, 2, 128);
			G->vr_art_k = qc::VR_ART_SpawnKind (Ent (p), -48.0f, 2.0f, 128.0f);
			// vr_art_dk = VR_ART_SpawnKind(p, 48, 3, 160);
			G->vr_art_dk = qc::VR_ART_SpawnKind (Ent (p), 48.0f, 3.0f, 160.0f);
			// VR_AgArmor_Give(vr_art_k, 2, 1023);
			qc::VR_AgArmor_Give (G->vr_art_k, 2.0f, 1023.0f);
			// VR_AgArmor_Give(vr_art_dk, 2, 1023);
			qc::VR_AgArmor_Give (G->vr_art_dk, 2.0f, 1023.0f);
			// vr_art_mode = 9;
			G->vr_art_mode = 9.0f;
			// vr_art_state = 1;
			G->vr_art_state = 1.0f;
			// return; // (their poses first drawn)
			return;
		}
		// if(request == 13)
		if (request == 13.0f)
		{
			// VR_Test_BeginFlags("agarmor test", VR_TEST_LOUD);
			qc::VR_Test_BeginFlags (qstr::agarmor_test, qk::VR_TEST_LOUD);
			// vr_art_pre0 = vr_ar_precached;
			G->vr_art_pre0 = G->vr_ar_precached;
			// vr_art_made0 = vr_ar_debris_made;
			G->vr_art_made0 = G->vr_ar_debris_made;
			// vr_art_a = VR_ART_Spawn(p, 0);
			G->vr_art_a = qc::VR_ART_Spawn (Ent (p), 0.0f);
			// VR_AgArmor_Give(vr_art_a, 1, 1023);
			qc::VR_AgArmor_Give (G->vr_art_a, 1.0f, 1023.0f);
			// vr_art_frames = 0;
			G->vr_art_frames = 0.0f;
			// vr_art_mode = 13;
			G->vr_art_mode = 13.0f;
			// vr_art_state = 1;
			G->vr_art_state = 1.0f;
			// return;
			return;
		}
		// if(request == 7)
		if (request == 7.0f)
		{
			// VR_Test_BeginFlags("agarmor test", VR_TEST_LOUD); // (its lines printed without developer 1)
			qc::VR_Test_BeginFlags (qstr::agarmor_test, 1.0f);
			// vr_art_rule = cvar_hget(cvarh_vr_agarmor_rule);
			G->vr_art_rule = qbi::cvar_hget (G->cvarh_vr_agarmor_rule);
			// vr_art_helm = cvar_hget(cvarh_vr_agarmor_helmet_head);
			G->vr_art_helm = qbi::cvar_hget (G->cvarh_vr_agarmor_helmet_head);
			// vr_art_cuts = cvar_hget(cvarh_vr_agarmor_block_cuts);
			G->vr_art_cuts = qbi::cvar_hget (G->cvarh_vr_agarmor_block_cuts);
			// vr_art_dtime = cvar_hget(cvarh_vr_agarmor_debris_time);
			G->vr_art_dtime = qbi::cvar_hget (G->cvarh_vr_agarmor_debris_time);
			// cvar_set("vr_agarmor_helmet_head", "1");
			bi::cvar_set (qstr::vr_agarmor_helmet_head, qstr::n1);
			// cvar_set("vr_agarmor_block_cuts", "1");
			bi::cvar_set (qstr::vr_agarmor_block_cuts, qstr::n1);
			// cvar_set("vr_agarmor_debris_time", "0.5");
			bi::cvar_set (qstr::vr_agarmor_debris_time, qstr::n0_5);
			// vr_art_k = VR_ART_SpawnKind(p, -48, 2, 128);
			G->vr_art_k = qc::VR_ART_SpawnKind (Ent (p), -48.0f, 2.0f, 128.0f);
			// vr_art_dk = VR_ART_SpawnKind(p, 48, 3, 160);
			G->vr_art_dk = qc::VR_ART_SpawnKind (Ent (p), 48.0f, 3.0f, 160.0f);
			// vr_art_mode = 7;
			G->vr_art_mode = 7.0f;
			// vr_art_state = 1;
			G->vr_art_state = 1.0f;
			// return; // (their poses first drawn)
			return;
		}
		// if(request == 4)
		if (request == 4.0f)
		{
			// for(k = 0; k < 3; k++)
			k = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(k < 3.0f))
					break;
				// entity g = VR_ART_SpawnKind(p, -36 + 36 * k, 0, 96);
				g_ = qc::VR_ART_SpawnKind (Ent (p), -36.0f + (36.0f * k), 0.0f, 96.0f).ofs ();
				// VR_AgArmor_Give(g, 2, 1023);
				qc::VR_AgArmor_Give (Ent (g_), 2.0f, 1023.0f);
				// for(i = 0; i < VR_AR_PIECES; i++)
				i = 0.0f;
				for (;;)
				{
					frame.loop ();
					if (!(i < qk::VR_AR_PIECES))
						break;
					// g.vr_ar_hp[i] = floor(VR_AgArmor_Full(2, i) * (1 - k / 3));
					I (OFS_RETURN) = game::at (G->vr_ar_hp, i);
					t0 = F (OFS_RETURN);
					F (OFS_RETURN) = qc::VR_AgArmor_Full (2.0f, i);
					F (OFS_RETURN) = qbi::floor (F (OFS_RETURN) * (1.0f - (k / 3.0f)));
					QSETF (g_, QI (t0), 282870, F (OFS_RETURN));
					// VR_AgArmor_Wear(g, i);
					qc::VR_AgArmor_Wear (Ent (g_), i);
					// }
					i = i + 1.0f;
				}
				// }
				k = k + 1.0f;
			}
			// return;
			return;
		}
		// VR_Test_BeginFlags("agarmor test", VR_TEST_LOUD); // (its lines printed without developer 1)
		qc::VR_Test_BeginFlags (qstr::agarmor_test, 1.0f);
		// vr_art_rule = cvar_hget(cvarh_vr_agarmor_rule);
		G->vr_art_rule = qbi::cvar_hget (G->cvarh_vr_agarmor_rule);
		// vr_art_helm = cvar_hget(cvarh_vr_agarmor_helmet_head);
		G->vr_art_helm = qbi::cvar_hget (G->cvarh_vr_agarmor_helmet_head);
		// vr_art_cuts = cvar_hget(cvarh_vr_agarmor_block_cuts);
		G->vr_art_cuts = qbi::cvar_hget (G->cvarh_vr_agarmor_block_cuts);
		// vr_art_dtime = cvar_hget(cvarh_vr_agarmor_debris_time);
		G->vr_art_dtime = qbi::cvar_hget (G->cvarh_vr_agarmor_debris_time);
		// cvar_set("vr_agarmor_helmet_head", "1");
		bi::cvar_set (qstr::vr_agarmor_helmet_head, qstr::n1);
		// cvar_set("vr_agarmor_block_cuts", "1");
		bi::cvar_set (qstr::vr_agarmor_block_cuts, qstr::n1);
		// cvar_set("vr_agarmor_debris_time", "0.5");
		bi::cvar_set (qstr::vr_agarmor_debris_time, qstr::n0_5);
		// vr_art_a = VR_ART_Spawn(p, -40);
		G->vr_art_a = qc::VR_ART_Spawn (Ent (p), -40.0f);
		// vr_art_b = VR_ART_Spawn(p, 40);
		G->vr_art_b = qc::VR_ART_Spawn (Ent (p), 40.0f);
		// vr_art_c = VR_ART_SpawnKind(p, 0, 1, 200);
		G->vr_art_c = qc::VR_ART_SpawnKind (Ent (p), 0.0f, 1.0f, 200.0f);
		// vr_art_state = 1;
		G->vr_art_state = 1.0f;
		// return; // (their poses first drawn)
		return;
	}
	// if(vr_art_mode == 9)
	if (G->vr_art_mode == 9.0f)
	{
		// VR_ART_Deaths();
		qc::VR_ART_Deaths ();
		// return;
		return;
	}
	// if(vr_art_mode == 13)
	if (G->vr_art_mode == 13.0f)
	{
		// vr_art_frames = vr_art_frames + 1;
		G->vr_art_frames = G->vr_art_frames + 1.0f;
		// float bi = vr_art_frames - 20;
		bi = G->vr_art_frames - 20.0f;
		// if(bi >= 0 && bi < VR_AR_PIECES)
		if ((bi >= 0.0f) && (bi < qk::VR_AR_PIECES))
		{
			// dprint(sprintf("agarmor test: 13 break %g\n", bi));
			bi::dprint (bi::sprintf (qstr::agarmor_test_13_break_g_nl, bi));
			// VR_AgArmor_Break(vr_art_a, bi);
			qc::VR_AgArmor_Break (G->vr_art_a, bi);
			// return;
			return;
		}
		// if(bi < VR_AR_PIECES + 5)
		if (bi < 15.0f)
		{
			// return;
			return;
		}
		// float want = cvar_hget(cvarh_vr_agarmor_split) ? VR_AR_PIECES * 2 - 1 : VR_AR_PIECES;
		t0 = qbi::cvar_hget (G->cvarh_vr_agarmor_split) != 0.0f;
		if (QI (t0))
		{
			ternary = 19.0f;
		}
		else
		{
			ternary = qk::VR_AR_PIECES;
		}
		want = ternary;
		// VR_ART_Check(vr_ar_debris_made == vr_art_made0 + want, sprintf("every piece broke into debris (%g of %g; %g half models precached)",
		t0 = G->vr_ar_debris_made == (G->vr_art_made0 + want);
		// vr_ar_debris_made - vr_art_made0, want, vr_ar_half_precached));
		bi::sprintf (qstr::every_piece_broke_into_debris_g, G->vr_ar_debris_made - G->vr_art_made0, want, G->vr_ar_half_precached);
		qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_ART_Check(vr_art_pre0 >= VR_AR_PIECES * 4, sprintf("the level's load precached the armed kinds' plates (%g)",
		t0 = G->vr_art_pre0 >= 40.0f;
		// vr_art_pre0));
		bi::sprintf (qstr::the_level_s_load_precached_the, G->vr_art_pre0);
		qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
		// remove(vr_art_a);
		bi::remove (G->vr_art_a);
		// vr_art_mode = 0;
		G->vr_art_mode = 0.0f;
		// vr_art_state = 0;
		G->vr_art_state = 0.0f;
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// return;
		return;
	}
	// if(vr_art_state == 1 && vr_art_mode == 7)
	t1 = G->vr_art_mode == 7.0f;
	if ((G->vr_art_state == 1.0f) && t1)
	{
		// vr_art_kwear = VR_ART_RunKnight(vr_art_k, "progs/vrknight.mdl", "knight");
		G->vr_art_kwear = qc::VR_ART_RunKnight (G->vr_art_k, qstr::progs_vrknight_mdl, qstr::knight);
		// vr_art_dkwear = VR_ART_RunKnight(vr_art_dk, "progs/vrhknight.mdl", "death knight");
		G->vr_art_dkwear = qc::VR_ART_RunKnight (G->vr_art_dk, qstr::progs_vrhknight_mdl, qstr::death_knight);
		// vr_art_state = 2;
		G->vr_art_state = 2.0f;
		// vr_art_until = time + 5;
		G->vr_art_until = G->time + 5.0f;
		// return;
		return;
	}
	// if(vr_art_mode == 7)
	if (G->vr_art_mode == 7.0f)
	{
		// float kh = VR_ART_Heard(vr_art_k, vr_art_kwear) && VR_ART_Heard(vr_art_dk, vr_art_dkwear);
		t0 = qc::VR_ART_Heard (G->vr_art_k, G->vr_art_kwear);
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_ART_Heard (G->vr_art_dk, G->vr_art_dkwear);
		}
		kh = t0 && F (OFS_RETURN);
		// if((find(world, classname, "vr_ar_debris") != world || !kh) && time < vr_art_until)
		t0 = (bi::find (G->world, fld::classname, qstr::vr_ar_debris).ofs () != G->world.ofs ()) || (!kh);
		if (t0 && (G->time < G->vr_art_until))
		{
			// return;
			return;
		}
		// VR_ART_Check(kh, sprintf("knights: the client's word (wear %g, %g; the server's %g, %g)", VR_ART_ClientWear(vr_art_k),
		F (OFS_RETURN) = qc::VR_ART_ClientWear (G->vr_art_k);
		// VR_ART_ClientWear(vr_art_dk), vr_art_kwear, vr_art_dkwear));
		t0 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_ART_ClientWear (G->vr_art_dk);
		bi::sprintf (qstr::knights_the_client_s_word_wear, t0, F (OFS_RETURN), G->vr_art_kwear, G->vr_art_dkwear);
		qc::VR_ART_Check (kh, Str (QI (F (OFS_RETURN))));
		// VR_ART_Check(find(world, classname, "vr_ar_debris") == world, "the debris gone after its fade (else timed out)");
		bi::find (G->world, fld::classname, qstr::vr_ar_debris);
		qc::VR_ART_Check (float (I (OFS_RETURN) == G->world.ofs ()), qstr::the_debris_gone_after_its_fade);
		// remove(vr_art_k);
		bi::remove (G->vr_art_k);
		// remove(vr_art_dk);
		bi::remove (G->vr_art_dk);
		// cvar_set("vr_agarmor_rule", ftos(vr_art_rule));
		bi::cvar_set (qstr::vr_agarmor_rule, Str (QI (bi::ftos (G->vr_art_rule).bits ())));
		// cvar_set("vr_agarmor_helmet_head", ftos(vr_art_helm));
		bi::cvar_set (qstr::vr_agarmor_helmet_head, Str (QI (bi::ftos (G->vr_art_helm).bits ())));
		// cvar_set("vr_agarmor_block_cuts", ftos(vr_art_cuts));
		bi::cvar_set (qstr::vr_agarmor_block_cuts, Str (QI (bi::ftos (G->vr_art_cuts).bits ())));
		// cvar_set("vr_agarmor_debris_time", ftos(vr_art_dtime));
		bi::cvar_set (qstr::vr_agarmor_debris_time, Str (QI (bi::ftos (G->vr_art_dtime).bits ())));
		// vr_art_mode = 0;
		G->vr_art_mode = 0.0f;
		// vr_art_state = 0;
		G->vr_art_state = 0.0f;
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// return;
		return;
	}
	// if(vr_art_state == 1)
	if (G->vr_art_state == 1.0f)
	{
		// VR_ART_Run();
		qc::VR_ART_Run ();
		// VR_ART_RunEnforcer();
		qc::VR_ART_RunEnforcer ();
		// vr_art_state = 2;
		G->vr_art_state = 2.0f;
		// vr_art_until = time + 5;
		G->vr_art_until = G->time + 5.0f;
		// return;
		return;
	}
	// entity c = vr_art_c;
	c = G->vr_art_c.ofs ();
	#ifdef QVR_DEDICATED
	(void)c;
	(void)heard;
	t0 = (bi::find (G->world, fld::classname, qstr::vr_ar_debris).ofs () != G->world.ofs ());
	if (t0 && (G->time < G->vr_art_until))
	{
		return;
	}
	#else
	// float heard = VR_ART_ClientWear(c) == vr_art_cwear && ragdollbone(c, '0 0 0', QVR_ARMOR_CLIENT) == c.vr_ar_type &&
	F (OFS_RETURN) = qc::VR_ART_ClientWear (Ent (c));
	t0 = F (OFS_RETURN) == G->vr_art_cwear;
	if (QI (t0))
	{
		t1 = qvr::viewprobes::receivedArmour (NUM_FOR_EDICT (Ent (c).ed ()), 0) == E (c)->vr_ar_type;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// ragdollbone(c, '1 0 0', QVR_ARMOR_CLIENT) == c.vr_ar_mask;
		t1 = qvr::viewprobes::receivedArmour (NUM_FOR_EDICT (Ent (c).ed ()), 1) == E (c)->vr_ar_mask;
	}
	heard = t0 && t1;
	// if((find(world, classname, "vr_ar_debris") != world || !heard) && time < vr_art_until)
	t0 = (bi::find (G->world, fld::classname, qstr::vr_ar_debris).ofs () != G->world.ofs ()) || (!heard);
	if (t0 && (G->time < G->vr_art_until))
	{
		// return;
		return;
	}
	// ragdollbone(c, '0 0 0', QVR_ARMOR_CLIENT), ragdollbone(c, '1 0 0', QVR_ARMOR_CLIENT), VR_ART_ClientWear(c),
	t0 = qvr::viewprobes::receivedArmour (NUM_FOR_EDICT (Ent (c).ed ()), 0);
	t1 = qvr::viewprobes::receivedArmour (NUM_FOR_EDICT (Ent (c).ed ()), 1);
	F (OFS_RETURN) = qc::VR_ART_ClientWear (Ent (c));
	// c.vr_ar_type, c.vr_ar_mask, vr_art_cwear));
	bi::sprintf (qstr::enforcer_the_client_s_word_type, t0, t1, F (OFS_RETURN), E (c)->vr_ar_type, E (c)->vr_ar_mask, G->vr_art_cwear);
	qc::VR_ART_Check (heard, Str (QI (F (OFS_RETURN))));
	#endif
	// VR_ART_Check(find(world, classname, "vr_ar_debris") == world, "the debris gone after its fade (else timed out)");
	bi::find (G->world, fld::classname, qstr::vr_ar_debris);
	qc::VR_ART_Check (float (I (OFS_RETURN) == G->world.ofs ()), qstr::the_debris_gone_after_its_fade);
	// remove(vr_art_a);
	bi::remove (G->vr_art_a);
	// remove(vr_art_b);
	bi::remove (G->vr_art_b);
	// remove(vr_art_c);
	bi::remove (G->vr_art_c);
	// cvar_set("vr_agarmor_rule", ftos(vr_art_rule));
	bi::cvar_set (qstr::vr_agarmor_rule, Str (QI (bi::ftos (G->vr_art_rule).bits ())));
	// cvar_set("vr_agarmor_helmet_head", ftos(vr_art_helm));
	bi::cvar_set (qstr::vr_agarmor_helmet_head, Str (QI (bi::ftos (G->vr_art_helm).bits ())));
	// cvar_set("vr_agarmor_block_cuts", ftos(vr_art_cuts));
	bi::cvar_set (qstr::vr_agarmor_block_cuts, Str (QI (bi::ftos (G->vr_art_cuts).bits ())));
	// cvar_set("vr_agarmor_debris_time", ftos(vr_art_dtime));
	bi::cvar_set (qstr::vr_agarmor_debris_time, Str (QI (bi::ftos (G->vr_art_dtime).bits ())));
	// vr_art_state = 0;
	G->vr_art_state = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_ART_Check ()
{
	float* const qg = qcvm->globals;
	qc::VR_ART_Check (F (OFS_PARM0), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_ART_PieceDebris ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ART_PieceDebris (Str (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_ART_Wear ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ART_Wear (Ent (I (OFS_PARM0)));
}
void VR_ART_ClientWear ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ART_ClientWear (Ent (I (OFS_PARM0)));
}
void VR_ART_SplitCheckBy ()
{
	float* const qg = qcvm->globals;
	qc::VR_ART_SplitCheckBy (game::Fn (I (OFS_PARM0)), Str (I (OFS_PARM1)), Str (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_ART_SpawnKind ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ART_SpawnKind (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3)).ofs ();
}
void VR_ART_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ART_Spawn (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void VR_ART_Hit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ART_Hit (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_ART_Count ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ART_Count (F (OFS_PARM0));
}
void VR_ART_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_ART_Run ();
	QCPP_DONEG ();
}
void VR_ART_PlateShot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ART_PlateShot (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_ART_RunEnforcer ()
{
	float* const qg = qcvm->globals;
	qc::VR_ART_RunEnforcer ();
	QCPP_DONEG ();
}
void VR_ART_RunKnight ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ART_RunKnight (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)), Str (I (OFS_PARM2)));
}
void VR_ART_Heard ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ART_Heard (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_ART_Kill ()
{
	float* const qg = qcvm->globals;
	qc::VR_ART_Kill (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_ART_CheckDead ()
{
	float* const qg = qcvm->globals;
	qc::VR_ART_CheckDead (Ent (I (OFS_PARM0)), QV (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_ART_Deaths ()
{
	float* const qg = qcvm->globals;
	qc::VR_ART_Deaths ();
	QCPP_DONEG ();
}
void VR_AgArmor_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
