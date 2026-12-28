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
	if (ok != 0.0f)
	{
		qc::VR_Test_Count (1.0f);
		qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::agarmor_test_pass_s_nl, what).bits ())));
		return;
	}
	qc::VR_Test_Count (0.0f);
	qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::agarmor_test_fail_s_nl, what).bits ())));
}

// vr_agarmor_test.qc:55
float VR_ART_PieceDebris (Str base, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_PieceDebris);
	float t1 = F (77508); // (read before written on a path: the VM's slot)
	int whole = qc::VR_AgArmor_ModelOf (base, i).id ();
	float n = 0.0f;
	G->vr_art_deb = G->world;
	G->vr_art_deb2 = G->world;
	G->vr_art_deb_mass = 0.0f;
	G->vr_art_deb_bad = 0.0f;
	int h = bi::find (G->world, fld::classname, qstr::vr_ar_debris).ofs ();
	while (frame.turn () && (h != G->world.ofs ()))
	{
		float t0 = QCPP_SEQ (E (h)->model, whole);
		if (!QI (t0))
		{
			t1 = bi::strlen (Str (whole)) + 1.0f;
			t1 = bi::substring (E (h)->model, 0.0f, t1).bits ();
			t1 = QCPP_SEQ (QI (t1), bi::strcat (Str (whole), qstr::h).id ());
		}
		float mine = t0 || t1;
		t0 = !mine;
		if (!QI (t0))
		{
			t1 = E (h)->nextthink;
			float t90 = qc::VR_AgArmor_DebrisTime ();
			t1 = t1 < ((G->time + t90) - 0.00999999978f);
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = E (h)->cnt == -77.0f;
		}
		if (t0 || t1)
		{
			// (another's, or older: made before this frame, or checked already: VR_ART_SplitCheckBy)
		}
		else
		{
			n = n + 1.0f;
			G->vr_art_deb2 = Ent (G->vr_art_deb != G->world ? h : G->world.ofs ());
			G->vr_art_deb = Ent (G->vr_art_deb == G->world ? h : G->vr_art_deb.ofs ());
			G->vr_art_deb_mass = G->vr_art_deb_mass + E (h)->vr_prop_mass;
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
		}
		h = bi::find (Ent (h), fld::classname, qstr::vr_ar_debris).ofs ();
	}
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
	float n = qc::VR_ART_PieceDebris (base, i);
	float whole = i == 0.0f ? 4.0f : 1.5f;
	if (G->vr_art_deb != G->world)
	{
		// (checked: a later break of the same piece this frame counts its own)
		G->vr_art_deb.set (&qfields::cnt, -77.0f);
	}
	if (G->vr_art_deb2 != G->world)
	{
		G->vr_art_deb2.set (&qfields::cnt, -77.0f);
	}
	float t0 = !qbi::cvar_hget (G->cvarh_vr_agarmor_split);
	float t1 = i == qk::VR_AR_HELMET;
	if (t0 || t1)
	{
		t0 = n == 1.0f;
		if (QI (t0))
		{
			t1 = E (G->vr_art_deb)->model.bits ();
			t1 = QCPP_SEQ (QI (t1), qc::VR_AgArmor_ModelOf (base, i));
		}
		t0 = t0 && t1 && (G->vr_art_deb_bad == 0.0f) && (G->vr_art_deb_mass == whole);
		bi::sprintf (qstr::s_piece_g_broke_off_whole, who, i, n, E (G->vr_art_deb)->model.bits (), G->vr_art_deb_mass, whole);
		QCALLD (check, t0, F (OFS_RETURN));
		return;
	}
	float apart = G->vr_art_deb2 != G->world ? qbi::vlen (E (G->vr_art_deb2)->origin - E (G->vr_art_deb)->origin) : 0.0f;
	t0 = (n == 2.0f && QCPP_SNE (E (G->vr_art_deb)->model, E (G->vr_art_deb2)->model) && (G->vr_art_deb_bad == 0.0f) &&
	      (apart > 1.0f) && (qbi::fabs (G->vr_art_deb_mass - whole) < 0.00100000005f)) &&
	     E (G->vr_art_deb)->vr_prop_mass == E (G->vr_art_deb2)->vr_prop_mass;
	bi::sprintf (qstr::s_piece_g_broke_into_g,
	             who,
	             i,
	             n,
	             E (G->vr_art_deb)->model.bits (),
	             E (G->vr_art_deb2)->model.bits (),
	             apart,
	             G->vr_art_deb_mass);
	QCALLD (check, t0, F (OFS_RETURN));
}

// vr_agarmor_test.qc:118
Ent VR_ART_SpawnKind (Ent p, float side, float kind, float ahead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_SpawnKind);
	bi::makevectors (E (p)->angles);
	glm::vec3 fw = G->v_forward;
	fw.z = 0.0f;
	fw = qbi::normalize (fw);
	int oldself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	glm::vec3 v0 = E (p)->origin + (fw * ahead);
	bi::setorigin (G->self, v0 + (G->v_right * side));
	bi::vectoyaw (E (p)->origin - E (G->self)->origin);
	QSETF (G->self, fld::angles_y, 281160, F (OFS_RETURN));
	// (its fists)
	game::self ().set (&qfields::weapon, -1.0f);
	qc::VR_AM_Spawn (kind);
	int g_ = G->self.ofs ();
	G->self = Ent (oldself);
	Ent (g_).set (&qfields::vr_ar_type, 0.0f);
	Ent (g_).set (&qfields::vr_ar_mask, 0.0f);
	Ent (g_).set (&qfields::health, 1000.0f);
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
	float h0 = E (g_)->health;
	qc::VR_Hit_SetZone (g_, part, p);
	qc::T_Damage (g_, G->world, G->world, d);
	return h0 - E (g_)->health;
}

// vr_agarmor_test.qc:149
float VR_ART_Count (float m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_Count);
	float n = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AR_PIECES))
	{
		n = n + (((float)((int)m & (int)qc::VR_AgArmor_Bit (i))) != 0.0f);
		i = i + 1.0f;
	}
	return n;
}

// vr_agarmor_test.qc:160
void VR_ART_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_Run);
	glm::vec3 v1;
	int a = G->vr_art_a.ofs ();
	// (its pain frames move its arms: the places found in this one, so put back before each hit)
	float f0 = E (a)->frame;
	glm::vec3 pc = bi::limbpiece (Ent (a), 0.0f, 10.0f);
	glm::vec3 ph = bi::limbpiece (Ent (a), 1.0f, 10.0f);
	glm::vec3 pp = bi::limbpiece (Ent (a), 2.0f, 14.0f);
	float c0 = bi::ragdollbone (Ent (a), pc, qk::QVR_ARMOR_PIECE_AT);
	float c1 = bi::ragdollbone (Ent (a), ph, qk::QVR_ARMOR_PIECE_AT);
	float c2 = bi::ragdollbone (Ent (a), pp, qk::QVR_ARMOR_PIECE_AT);
	float t0 = (c0 == 0.0f) && (c1 == 1.0f) && float (c2 == 2.0f);
	bi::sprintf (qstr::the_pieces_found_at_their_places, c0, c1, c2);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
	qc::VR_AgArmor_Give (Ent (a), 1.0f, 1023.0f);
	float hp = E (a)->vr_ar_hp_0_;
	float d = qc::VR_ART_Hit (Ent (a), pc, 0.0f, 10.0f);
	t0 = (d == 7.0f) && (E (a)->vr_ar_hp_0_ == (hp - 3.0f));
	bi::sprintf (qstr::rule_0_10_on_green_cuirass, d, hp, E (a)->vr_ar_hp_0_);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AgArmor_Give (Ent (a), 3.0f, 1023.0f);
	d = qc::VR_ART_Hit (Ent (a), pc, 0.0f, 10.0f);
	t0 = d == 2.0f;
	bi::sprintf (qstr::rule_0_10_on_red_takes, d);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n1);
	qc::VR_AgArmor_Give (Ent (a), 1.0f, 1023.0f);
	hp = E (a)->vr_ar_hp_0_;
	d = qc::VR_ART_Hit (Ent (a), pc, 0.0f, 10.0f);
	t0 = (d == 0.0f) && (E (a)->vr_ar_hp_0_ == (hp - 10.0f));
	bi::sprintf (qstr::rule_1_10_on_the_cuirass, d, E (a)->vr_ar_hp_0_);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	float made = G->vr_ar_debris_made;
	hp = E (a)->vr_ar_hp_0_;
	d = qc::VR_ART_Hit (Ent (a), pc, 0.0f, 60.0f);
	t0 = ((d == 0.0f) && !qc::VR_AgArmor_On (Ent (a), 0.0f)) && E (a)->vr_ar_mask == 1022.0f;
	bi::sprintf (qstr::rule_1_60_past_a_pool, hp, d, E (a)->vr_ar_mask);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	float pieces = qc::VR_ART_PieceDebris (qstr::progs_vrgrunt_mdl, 0.0f);
	int deb = G->vr_art_deb.ofs ();
	t0 = (G->vr_ar_debris_made == (made + pieces)) && (deb != G->world.ofs ()) && (E (deb)->vr_rigid == 1.0f) &&
	     (E (deb)->movetype == qk::MOVETYPE_BOUNCE) && !(float)((int)E (deb)->flags & (int)qk::FL_FORCEGRABBABLE);
	bi::sprintf (qstr::the_broken_cuirass_falls_as_a, E (deb)->model.bits (), E (deb)->vr_rigid);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_ART_SplitCheckBy (game::Fn (fnum::VR_ART_Check), qstr::grunt, qstr::progs_vrgrunt_mdl, 0.0f);
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
	float split0 = qbi::cvar_hget (G->cvarh_vr_agarmor_split);
	bi::cvar_set (qstr::vr_agarmor_split, qstr::n1);
	qc::VR_AgArmor_Give (Ent (a), 2.0f, 1023.0f);
	float sp = 1.0f;
	while (frame.turn () && (sp < qk::VR_AR_PIECES))
	{
		qc::VR_AgArmor_Break (Ent (a), sp);
		qc::VR_ART_SplitCheckBy (game::Fn (fnum::VR_ART_Check), qstr::grunt, qstr::progs_vrgrunt_mdl, sp);
		sp = sp + 1.0f;
	}
	bi::cvar_set (qstr::vr_agarmor_split, qstr::n0);
	qc::VR_AgArmor_Give (Ent (a), 2.0f, 1023.0f);
	qc::VR_AgArmor_Break (Ent (a), 4.0f);
	qc::VR_ART_SplitCheckBy (game::Fn (fnum::VR_ART_Check), qstr::grunt_vr_agarmor_split_0, qstr::progs_vrgrunt_mdl, 4.0f);
	bi::cvar_set (qstr::vr_agarmor_split, Str (QI (bi::ftos (split0).bits ())));
	float m = qbi::cvar_hget (G->cvarh_vr_headshot_mult);
	float halve = qbi::cvar_hget (G->cvarh_vr_positional_damage) && (m > 1.0f);
	float dm = halve != 0.0f ? 10.0f * (1.0f + ((m - 1.0f) * 0.5f)) : 10.0f * m;
	qc::VR_AgArmor_Give (Ent (a), 1.0f, 1023.0f);
	G->vr_decap_ent = Ent (a);
	G->vr_decap_time = G->time;
	G->vr_decap_limb = -1.0f;
	d = qc::VR_ART_Hit (Ent (a), ph, 1.0f, 10.0f * m);
	t0 = (d == qbi::ceil (dm - qbi::ceil (0.300000012f * dm))) && (G->vr_decap_ent == G->world);
	float t1 = 10.0f * m;
	F (OFS_RETURN) = qbi::ceil (dm - qbi::ceil (0.300000012f * dm));
	bi::sprintf (qstr::headshot_of_g_on_a_helmet, t1, d, F (OFS_RETURN));
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AgArmor_Give (Ent (a), 1.0f, 1021.0f);
	G->vr_decap_ent = Ent (a);
	G->vr_decap_time = G->time;
	G->vr_decap_limb = -1.0f;
	d = qc::VR_ART_Hit (Ent (a), ph, 1.0f, 10.0f * m);
	t0 = (d == qbi::ceil (10.0f * m)) && (G->vr_decap_ent.ofs () == a);
	bi::sprintf (qstr::headshot_of_g_with_no_helmet, 10.0f * m, d);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	G->vr_decap_ent = G->world;
	qc::VR_AgArmor_Give (Ent (a), 1.0f, 1023.0f);
	float h0 = E (a)->vr_ar_hp_0_;
	float h2 = QCPP_LOADF (a, I (g::vr_ar_hp + 2));
	Ent (a).set (&qfields::frame, f0);
	qc::ClearMultiDamage ();
	float i = 0.0f;
	while (frame.turn () && (i < 6.0f))
	{
		qc::VR_Hit_SetZone (Ent (a), 0.0f, i < 3.0f ? pc : pp);
		qc::AddMultiDamage (Ent (a), 4.0f);
		i = i + 1.0f;
	}
	float hb = E (a)->health;
	qc::ApplyMultiDamage ();
	t1 = h0 - 4.0f;
	t0 = ((E (a)->vr_ar_hp_0_ == t1) && (QCPP_LOADF (a, I (g::vr_ar_hp + 2)) == (h2 - 4.0f))) &&
	     (hb - E (a)->health) == 16.0f;
	bi::sprintf (qstr::pellets_cuirass_g_g_pauldron_g,
	             h0,
	             E (a)->vr_ar_hp_0_,
	             h2,
	             QCPP_LOADF (a, I (g::vr_ar_hp + 2)),
	             hb - E (a)->health);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AgArmor_Give (Ent (a), 1.0f, 1023.0f);
	G->vr_decap_ent = Ent (a);
	G->vr_decap_time = G->time;
	G->vr_decap_limb = 0.0f;
	G->vr_decap_at = pp;
	Ent (a).set (&qfields::frame, f0);
	qc::VR_ART_Hit (Ent (a), pp, 2.0f, 1.0f);
	qc::VR_ART_Check (float (G->vr_decap_ent == G->world), qstr::a_cut_under_the_unbroken_pauldron);
	QSETF (a, I (g::vr_ar_hp + 2), 281581, 1.0f);
	Ent (a).set (&qfields::frame, f0);
	qc::VR_ART_Hit (Ent (a), pp, 2.0f, 10.0f);
	G->vr_decap_ent = Ent (a);
	G->vr_decap_time = G->time;
	G->vr_decap_limb = 0.0f;
	G->vr_decap_at = pp;
	Ent (a).set (&qfields::frame, f0);
	qc::VR_ART_Hit (Ent (a), pp, 2.0f, 1.0f);
	qc::VR_ART_Check (float (!qc::VR_AgArmor_On (Ent (a), 2.0f) && (G->vr_decap_ent.ofs () == a)),
	                  qstr::a_cut_once_the_pauldron_broke);
	G->vr_decap_ent = G->world;
	bi::limbpiece (Ent (a), 0.0f, 10.0f);
	d = qc::VR_ART_Hit (G->vr_art_b, (QV (OFS_RETURN) - E (a)->origin) + E (G->vr_art_b)->origin, 0.0f, 10.0f);
	float d2 = qc::VR_ART_Hit (G->vr_art_b, E (G->vr_art_b)->origin, 1.0f, 13.0f);
	t0 = ((d == 10.0f) && (d2 == 13.0f)) && E (G->vr_art_b)->vr_ar_type == 0.0f;
	bi::sprintf (qstr::an_unarmoured_grunt_takes_all_of, d, d2);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AgArmor_Give (Ent (a), 2.0f, 1006.0f);
	made = G->vr_ar_debris_made;
	qc::VR_AgArmor_Shed (game::self (), Ent (a), -40.0f);
	t0 = G->vr_ar_debris_made == (made + 8.0f) && E (a)->vr_ar_mask == 0.0f;
	bi::sprintf (qstr::gibbed_g_plates_shed_8, G->vr_ar_debris_made - made);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	float sk = 0.0f;
	while (frame.turn () && (sk < 4.0f))
	{
		float chance = qc::VR_AgArmor_SkillValue (sk, 0.0f);
		float best = qc::VR_AgArmor_SkillValue (sk, 1.0f);
		float want = qc::VR_AgArmor_SkillValue (sk, 2.0f);
		float got = 0.0f;
		float bad = 0.0f;
		i = 0.0f;
		while (frame.turn () && (i < 200.0f))
		{
			v1.x = i * 37.0f;
			v1.y = i * 11.0f;
			v1.z = 0.0f;
			qc::VR_AgArmor_Roll (sk, E (a)->origin + v1);
			if (G->vr_ar_roll_type > 0.0f)
			{
				got = got + 1.0f;
				float n = qc::VR_ART_Count (G->vr_ar_roll_mask);
				t0 = (G->vr_ar_roll_type > best) || float (n != want);
				if (!QI (t0))
				{
					t1 = !(float)((int)G->vr_ar_roll_mask & (int)1.0f);
				}
				bad = bad + (t0 || t1);
			}
			i = i + 1.0f;
		}
		t0 = (qbi::fabs ((got / 200.0f) - chance) <= 0.0500000007f) && float (bad == 0.0f);
		bi::sprintf (qstr::skill_g_g_of_200_armoured, sk, got, chance, bad);
		qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
		sk = sk + 1.0f;
	}
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n1);
	qc::VR_AgArmor_Give (Ent (a), 1.0f, 1023.0f);
	Ent (a).set (&qfields::frame, f0);
	qc::VR_ART_Hit (Ent (a), pc, 0.0f, 11.0f);
	float w1 = qc::VR_ART_Wear (Ent (a));
	Ent (a).set (&qfields::frame, f0);
	qc::VR_ART_Hit (Ent (a), pc, 0.0f, 10.0f);
	t0 = ((w1 == 1.0f) && (qc::VR_ART_Wear (Ent (a)) == 4097.0f)) && E (a)->vr_ar_hp_0_ == 10.0f;
	F (OFS_RETURN) = qc::VR_ART_Wear (Ent (a));
	bi::sprintf (qstr::wear_the_cuirass_at_20_of, w1, F (OFS_RETURN));
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
}

// vr_agarmor_test.qc:331
float VR_ART_PlateShot (Ent c, float piece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_PlateShot);
	glm::vec3 mid = bi::limbpiece (c, piece, 10.0f);
	if (piece <= 1.0f)
	{
		return bi::ragdollbone (c, mid, qk::QVR_ARMOR_PIECE_AT);
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (c)->angles.y);
	glm::vec3 fwd = G->v_forward;
	glm::vec3 side = G->v_right * (qdot (mid - E (c)->origin, G->v_right) < 0.0f ? -1.0f : 1.0f);
	int pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	float first = -3.0f;
	float k = 0.0f;
	while (frame.turn () && (k < 4.0f))
	{
		glm::vec3 out = k == 0.0f ? fwd
		                          : (k == 1.0f ? side
		                                       : (k == 2.0f ? glm::vec3 (0.0f, 0.0f, 0.0f) - side
		                                                    : glm::vec3 (0.0f, 0.0f, 0.0f) - fwd));
		bi::traceline (mid + (out * 64.0f), mid - (out * 24.0f), MOVE_HITMODEL, Ent (pl));
		float got = G->trace_ent == c ? bi::ragdollbone (c, G->trace_endpos, qk::QVR_ARMOR_PIECE_AT) : -3.0f;
		if (got == piece)
		{
			return got;
		}
		first = k == 0.0f ? got : first;
		k = k + 1.0f;
	}
	return first;
}

// vr_agarmor_test.qc:359
void VR_ART_RunEnforcer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_RunEnforcer);
	float t0;
	int ternary;
	int c = G->vr_art_c.ofs ();
	float f0 = E (c)->frame;
	glm::vec3 pc = bi::limbpiece (Ent (c), 0.0f, 10.0f);
	glm::vec3 ph = bi::limbpiece (Ent (c), 1.0f, 10.0f);
	glm::vec3 pp = bi::limbpiece (Ent (c), 3.0f, 10.0f);
	float bad = 0.0f;
	int miss = qstr::empty.id ();
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AR_PIECES))
	{
		float found = qc::VR_ART_PlateShot (Ent (c), i);
		bad = bad + (found != i);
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
		i = i + 1.0f;
	}
	t0 = QCPP_SEQ (E (c)->model, qstr::progs_vrenforcer_mdl) && (bad == 0.0f);
	bi::sprintf (qstr::enforcer_s_a_shot_at_each, E (c)->model.bits (), bad, miss);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::makevectors (E (c)->angles);
	glm::vec3 pack = (E (c)->origin - (G->v_forward * 20.0f)) + (G->v_up * 15.0f);
	float cp = bi::ragdollbone (Ent (c), pack, qk::QVR_ARMOR_PIECE_AT);
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n1);
	qc::VR_AgArmor_Give (Ent (c), 2.0f, 1023.0f);
	float hp = E (c)->vr_ar_hp_0_;
	Ent (c).set (&qfields::frame, f0);
	float d = qc::VR_ART_Hit (Ent (c), pack, 0.0f, 10.0f);
	t0 = (cp == -1.0f) && (d == 10.0f) && (E (c)->vr_ar_hp_0_ == hp);
	bi::sprintf (qstr::enforcer_the_power_pack_no_plate, cp, d);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	Ent (c).set (&qfields::frame, f0);
	d = qc::VR_ART_Hit (Ent (c), pc, 0.0f, 10.0f);
	t0 = (d == 0.0f) && (E (c)->vr_ar_hp_0_ == (hp - 10.0f));
	bi::sprintf (qstr::enforcer_rule_1_10_on_the, d, E (c)->vr_ar_hp_0_);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	float made = G->vr_ar_debris_made;
	Ent (c).set (&qfields::frame, f0);
	d = qc::VR_ART_Hit (Ent (c), pp, 2.0f, 60.0f);
	float pieces = qc::VR_ART_PieceDebris (qstr::progs_vrenforcer_mdl, 3.0f);
	int deb = G->vr_art_deb.ofs ();
	t0 = !qc::VR_AgArmor_On (Ent (c), 3.0f) && G->vr_ar_debris_made == (made + pieces) && (deb != G->world.ofs ()) &&
	     (E (deb)->skin == 7.0f) && (G->vr_art_deb2 == G->world || E (G->vr_art_deb2)->skin == E (deb)->skin);
	bi::sprintf (qstr::enforcer_the_right_pauldron_broken_its, E (deb)->model.bits (), E (deb)->skin);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_ART_SplitCheckBy (game::Fn (fnum::VR_ART_Check), qstr::enforcer, qstr::progs_vrenforcer_mdl, 3.0f);
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
	F (OFS_RETURN) = qbi::min_ (3.0f, qbi::floor (G->skill));
	bi::ftos (qbi::max_ (0.0f, F (OFS_RETURN)));
	int base = bi::strcat (qstr::vr_agarmor_skill, Str (QI (F (OFS_RETURN)))).id ();
	float chance = bi::cvar (Str (base));
	bi::cvar_set (Str (base), qstr::n1);
	Ent (c).set (&qfields::vr_ar_type, 0.0f);
	Ent (c).set (&qfields::vr_ar_mask, 0.0f);
	qc::VR_AgArmor_Spawn (Ent (c));
	float rolled = E (c)->vr_ar_type;
	bi::cvar_set (Str (base), Str (QI (bi::ftos (chance).bits ())));
	t0 = rolled > 0.0f && (float)((int)E (c)->vr_ar_mask & (int)1.0f);
	bi::sprintf (qstr::enforcer_the_skill_s_roll_dresses, rolled, E (c)->vr_ar_mask);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AgArmor_Give (Ent (c), 2.0f, 1023.0f);
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n1);
	Ent (c).set (&qfields::frame, f0);
	qc::VR_ART_Hit (Ent (c), pc, 0.0f, 32.0f);
	Ent (c).set (&qfields::frame, f0);
	// (no headshot's multiplier: the piece is the point's)
	qc::VR_ART_Hit (Ent (c), ph, 0.0f, 7.0f);
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
	G->vr_art_cwear = qc::VR_ART_Wear (Ent (c));
	t0 = G->vr_art_cwear == 4099.0f;
	bi::sprintf (qstr::enforcer_wear_on_the_server_g, G->vr_art_cwear);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_agarmor_test.qc:431
float VR_ART_RunKnight (Ent c, Str mdl, Str who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_RunKnight);
	float t0;
	int ternary;
	float f0 = E (c)->frame;
	glm::vec3 pc = bi::limbpiece (c, 0.0f, 10.0f);
	glm::vec3 ph = bi::limbpiece (c, 1.0f, 10.0f);
	glm::vec3 pp = bi::limbpiece (c, 3.0f, 10.0f);
	float bad = 0.0f;
	int miss = qstr::empty.id ();
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_AR_PIECES))
	{
		float found = qc::VR_ART_PlateShot (c, i);
		bad = bad + (found != i);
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
		i = i + 1.0f;
	}
	t0 = QCPP_SEQ (E (c)->model, mdl) && float (bad == 0.0f);
	bi::sprintf (qstr::s_s_a_shot_at_each, who, E (c)->model.bits (), bad, miss);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n1);
	qc::VR_AgArmor_Give (c, 2.0f, 1023.0f);
	float hp = E (c)->vr_ar_hp_0_;
	c.set (&qfields::frame, f0);
	float d = qc::VR_ART_Hit (c, pc, 0.0f, 10.0f);
	t0 = d == 0.0f && E (c)->vr_ar_hp_0_ == (hp - 10.0f);
	bi::sprintf (qstr::s_rule_1_10_on_the, who, d, E (c)->vr_ar_hp_0_);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	float made = G->vr_ar_debris_made;
	c.set (&qfields::frame, f0);
	d = qc::VR_ART_Hit (c, pp, 2.0f, 60.0f);
	float pieces = qc::VR_ART_PieceDebris (mdl, 3.0f);
	int deb = G->vr_art_deb.ofs ();
	t0 = (!qc::VR_AgArmor_On (c, 3.0f) && G->vr_ar_debris_made == (made + pieces) && (deb != G->world.ofs ())) &&
	     E (deb)->skin == 7.0f;
	bi::sprintf (qstr::s_the_right_pauldron_broken_its, who, E (deb)->model.bits (), E (deb)->skin);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_ART_SplitCheckBy (game::Fn (fnum::VR_ART_Check), who, mdl, 3.0f);
	qc::VR_AgArmor_Give (c, 3.0f, 1023.0f);
	bi::makevectors (E (c)->angles);
	float s0 = G->vr_ar_fx_sparks;
	float b0 = G->vr_blood_sent;
	qc::VR_HitBlood (c, pc, G->v_forward * 200.0f, 4.0f);
	t0 = (G->vr_ar_fx_sparks == (s0 + 1.0f)) && (G->vr_blood_sent == b0);
	bi::sprintf (qstr::s_a_blow_of_4_on, who, G->vr_ar_fx_sparks - s0, G->vr_blood_sent - b0);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
	F (OFS_RETURN) = qbi::min_ (3.0f, qbi::floor (G->skill));
	bi::ftos (qbi::max_ (0.0f, F (OFS_RETURN)));
	int base = bi::strcat (qstr::vr_agarmor_skill, Str (QI (F (OFS_RETURN)))).id ();
	float chance = bi::cvar (Str (base));
	bi::cvar_set (Str (base), qstr::n1);
	c.set (&qfields::vr_ar_type, 0.0f);
	c.set (&qfields::vr_ar_mask, 0.0f);
	qc::VR_AgArmor_Spawn (c);
	float rolled = E (c)->vr_ar_type;
	float rmask = E (c)->vr_ar_mask;
	bi::cvar_set (Str (base), Str (QI (bi::ftos (chance).bits ())));
	t0 = (rolled > 0.0f) && (float)((int)rmask & (int)1.0f);
	bi::sprintf (qstr::s_the_skill_s_roll_dresses, who, rolled, rmask);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AgArmor_Give (c, 2.0f, 1023.0f);
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n1);
	c.set (&qfields::frame, f0);
	qc::VR_ART_Hit (c, pc, 0.0f, 32.0f);
	c.set (&qfields::frame, f0);
	qc::VR_ART_Hit (c, ph, 0.0f, 7.0f);
	bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
	t0 = qc::VR_ART_Wear (c) == 4099.0f;
	F (OFS_RETURN) = qc::VR_ART_Wear (c);
	bi::sprintf (qstr::s_wear_on_the_server_g, who, F (OFS_RETURN));
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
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
	e.set (&qfields::health, 1.0f);
	float n = 0.0f;
	while (frame.turn ())
	{
		int t0 = QI (n < 40.0f);
		if (t0)
		{
			t1 = E (e)->health > 0.0f;
		}
		if (!(QF (t0) && t1))
			break;
		// (small blows: no gibbing; the cuirass may take some)
		qc::T_Damage (e, p, p, 4.0f);
		n = n + 1.0f;
	}
}

// vr_agarmor_test.qc:513
void VR_ART_CheckDead (Ent e, glm::vec3 died, Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_CheckDead);
	float t0 = qc::VR_AgArmor_On (e, 2.0f);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_AgArmor_On (e, 3.0f);
	}
	t0 = t0 && F (OFS_RETURN);
	bi::sprintf (qstr::s_s_corpse_wears_both_pauldrons, what, E (e)->vr_ar_mask);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	float moved = qbi::vlen (E (e)->origin - died);
	t0 = moved < 48.0f;
	bi::sprintf (qstr::s_s_ragdoll_where_it_fell, what, moved);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_agarmor_test.qc:521
void VR_ART_Deaths ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ART_Deaths);
	float t0;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (G->vr_art_state == 1.0f)
	{
		qc::VR_ART_Kill (G->vr_art_k, Ent (p));
		qc::VR_ART_Kill (G->vr_art_dk, Ent (p));
		t0 = (E (G->vr_art_k)->health <= 0.0f) && (E (G->vr_art_dk)->health <= 0.0f);
		bi::sprintf (qstr::both_killed_health_g_g, E (G->vr_art_k)->health, E (G->vr_art_dk)->health);
		qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_art_kdied = E (G->vr_art_k)->origin;
		G->vr_art_dkdied = E (G->vr_art_dk)->origin;
		G->vr_art_state = 2.0f;
		G->vr_art_until = G->time + 15.0f;
		return;
	}
	if (G->vr_art_state == 2.0f)
	{
		t0 = bi::isragdoll (G->vr_art_k) && ((E (G->vr_art_k)->vr_corpse == 2.0f) || E (G->vr_art_k)->vr_corpse_dying);
		if (QI (t0))
		{
			bi::isragdoll (G->vr_art_dk);
		}
		float ready = t0 && F (OFS_RETURN) && ((E (G->vr_art_dk)->vr_corpse == 2.0f) || E (G->vr_art_dk)->vr_corpse_dying);
		if ((!ready) && (G->time < G->vr_art_until))
		{
			return;
		}
		t0 = bi::isragdoll (G->vr_art_k);
		bi::isragdoll (G->vr_art_dk);
		bi::sprintf (qstr::both_ragdolls_knight_g_death_knight, t0, F (OFS_RETURN));
		qc::VR_ART_Check (ready, Str (QI (F (OFS_RETURN))));
		G->vr_art_state = 3.0f;
		G->vr_art_until = G->time + 3.0f;
		return;
	}
	if (G->time < G->vr_art_until)
	{
		return;
	}
	qc::VR_ART_CheckDead (G->vr_art_k, G->vr_art_kdied, qstr::knight);
	qc::VR_ART_CheckDead (G->vr_art_dk, G->vr_art_dkdied, qstr::death_knight);
	G->vr_art_mode = 0.0f;
	G->vr_art_state = 0.0f;
	qc::VR_Test_Verdict ();
	bi::localcmd (qstr::vr_ragdoll_speeds_nl_vr_ragdoll);
}

// vr_agarmor_test.qc:567
void VR_AgArmor_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_TestFrame);
	float request, k24, i24, k, i, bi, want, ternary, kh, heard, t0, t1;
	int p, e24, e3, g_, c;
	if (G->vr_aft_busy != 0.0f)
	{
		qc::VR_AgArmor_FxTestFrame (0.0f);
		return;
	}
	if (G->vr_ars_busy != 0.0f)
	{
		// (10-12: vr_agarmor_shot_test.qc)
		qc::VR_ARS_Frame (0.0f);
		return;
	}
	if (G->vr_bat_busy != 0.0f)
	{
		// (15: the beasts' armour, vr_beastarmour_test.qc)
		qc::VR_BAT_Frame (0.0f);
		return;
	}
	if (G->vr_dlt_busy != 0.0f)
	{
		// (21: the drawn body smooth, the armour in step; vr_beastarmour_test.qc)
		qc::VR_DLT_Frame (0.0f);
		return;
	}
	if (G->vr_ttk_busy != 0.0f)
	{
		// (22: time to kill, armoured and bare; vr_beastarmour_test.qc)
		qc::VR_TTK_Frame (0.0f);
		return;
	}
	if (G->vr_arc_busy != 0.0f)
	{
		// (23: the cost of the armour on the drawn body, ten ogres; vr_beastarmour_test.qc)
		qc::VR_ARC_Frame (0.0f);
		return;
	}
	if (G->vr_art_state == 0.0f)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_agarmor_test) == 0.0f;
		if (QI (t0))
		{
			return;
		}
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		if (!p)
		{
			// (the request kept for when the player is in: `map x; vr_agarmor_test n` asks in the level's first frames)
			return;
		}
		request = qbi::cvar_hget (G->cvarh_vr_agarmor_test);
		bi::cvar_set (qstr::vr_agarmor_test, qstr::n0);
		if (request == 5.0f)
		{
			// (ragdolls, cuts, debris, sparks: vr_agarmor_fx_test.qc)
			qc::VR_AgArmor_FxTestFrame (1.0f);
			return;
		}
		if ((request >= 10.0f) && (request <= 12.0f))
		{
			// (real shots at every plate, an absorbed shot's push, a thrown plate)
			qc::VR_ARS_Frame (request);
			return;
		}
		if ((request >= 15.0f) && (request <= 20.0f))
		{
			// (the beasts' armour: the test, the scene, the renders; vr_beastarmour_test.qc)
			qc::VR_BAT_Frame (request);
			return;
		}
		if (request == 21.0f)
		{
			// (doglerp: the drawn body smooth, the armour in step; vr_beastarmour_test.qc)
			qc::VR_DLT_Frame (request);
			return;
		}
		if (request == 22.0f)
		{
			// (armourhits: time to kill, armoured and bare; vr_beastarmour_test.qc)
			qc::VR_TTK_Frame (request);
			return;
		}
		if (request == 23.0f)
		{
			// (armourrebuild: the armour on the drawn body's cost, ten ogres; vr_beastarmour_test.qc)
			qc::VR_ARC_Frame (request);
			return;
		}
		if ((request >= 25.0f) && (request <= 27.0f))
		{
			// (beastmp: an armoured ogre and scrag for the MP test, a part broken, killed; vr_beastarmour_test.qc)
			qc::VR_BMP_Frame (request);
			return;
		}
		if (request == 2.0f)
		{
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_ART_Spawn (Ent (p), -44.0f).bits ())), 1.0f, 1023.0f);
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_ART_Spawn (Ent (p), 0.0f).bits ())), 2.0f, 1023.0f);
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_ART_Spawn (Ent (p), 44.0f).bits ())), 3.0f, 1023.0f);
			return;
		}
		if (request == 24.0f)
		{
			k24 = qbi::cvar_hget (G->cvarh_temp1);
			i24 = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(i24 < 4.0f))
					break;
				e24 = qc::VR_ART_SpawnKind (Ent (p), -57.0f + (38.0f * i24), k24, 370.0f).ofs ();
				QSETF (e24, fld::angles_y, 282637, E (e24)->angles.y - 35.0f);
				if (i24 > 0.0f)
				{
					qc::VR_AgArmor_Give (Ent (e24), i24, 1023.0f);
				}
				i24 = i24 + 1.0f;
			}
			return;
		}
		if (request == 3.0f)
		{
			e3 = qc::VR_ART_SpawnKind (Ent (p), -44.0f, 1.0f, 128.0f).ofs ();
			qc::VR_AgArmor_Give (Ent (e3), 1.0f, 1023.0f);
			e3 = qc::VR_ART_SpawnKind (Ent (p), 0.0f, 1.0f, 128.0f).ofs ();
			QSETF (e3, fld::angles_y, 282668, E (e3)->angles.y + 90.0f);
			qc::VR_AgArmor_Give (Ent (e3), 2.0f, 1023.0f);
			e3 = qc::VR_ART_SpawnKind (Ent (p), 44.0f, 1.0f, 128.0f).ofs ();
			QSETF (e3, fld::angles_y, 282682, E (e3)->angles.y + 180.0f);
			qc::VR_AgArmor_Give (Ent (e3), 3.0f, 1023.0f);
			return;
		}
		if (request == 6.0f)
		{
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_ART_SpawnKind (Ent (p), -40.0f, 0.0f, 80.0f).bits ())), 2.0f, 1023.0f);
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_ART_SpawnKind (Ent (p), 40.0f, 1.0f, 80.0f).bits ())), 2.0f, 1023.0f);
			return;
		}
		if (request == 8.0f)
		{
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_ART_SpawnKind (Ent (p), -44.0f, 2.0f, 110.0f).bits ())), 2.0f, 1023.0f);
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_ART_SpawnKind (Ent (p), 44.0f, 3.0f, 130.0f).bits ())), 2.0f, 1023.0f);
			return;
		}
		if (request == 14.0f)
		{
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_ART_SpawnKind (Ent (p), -44.0f, 2.0f, 110.0f).bits ())), 2.0f, 2.0f);
			qc::VR_AgArmor_Give (Ent (QI (qc::VR_ART_SpawnKind (Ent (p), 44.0f, 3.0f, 130.0f).bits ())), 2.0f, 2.0f);
			return;
		}
		if (request == 9.0f)
		{
			// (its lines printed without developer 1)
			qc::VR_Test_BeginFlags (qstr::agarmor_test, qk::VR_TEST_LOUD);
			G->vr_art_k = qc::VR_ART_SpawnKind (Ent (p), -48.0f, 2.0f, 128.0f);
			G->vr_art_dk = qc::VR_ART_SpawnKind (Ent (p), 48.0f, 3.0f, 160.0f);
			qc::VR_AgArmor_Give (G->vr_art_k, 2.0f, 1023.0f);
			qc::VR_AgArmor_Give (G->vr_art_dk, 2.0f, 1023.0f);
			G->vr_art_mode = 9.0f;
			G->vr_art_state = 1.0f;
			// (their poses first drawn)
			return;
		}
		if (request == 13.0f)
		{
			qc::VR_Test_BeginFlags (qstr::agarmor_test, qk::VR_TEST_LOUD);
			G->vr_art_pre0 = G->vr_ar_precached;
			G->vr_art_made0 = G->vr_ar_debris_made;
			G->vr_art_a = qc::VR_ART_Spawn (Ent (p), 0.0f);
			qc::VR_AgArmor_Give (G->vr_art_a, 1.0f, 1023.0f);
			G->vr_art_frames = 0.0f;
			G->vr_art_mode = 13.0f;
			G->vr_art_state = 1.0f;
			return;
		}
		if (request == 7.0f)
		{
			// (its lines printed without developer 1)
			qc::VR_Test_BeginFlags (qstr::agarmor_test, qk::VR_TEST_LOUD);
			G->vr_art_rule = qbi::cvar_hget (G->cvarh_vr_agarmor_rule);
			G->vr_art_helm = qbi::cvar_hget (G->cvarh_vr_agarmor_helmet_head);
			G->vr_art_cuts = qbi::cvar_hget (G->cvarh_vr_agarmor_block_cuts);
			G->vr_art_dtime = qbi::cvar_hget (G->cvarh_vr_agarmor_debris_time);
			bi::cvar_set (qstr::vr_agarmor_helmet_head, qstr::n1);
			bi::cvar_set (qstr::vr_agarmor_block_cuts, qstr::n1);
			bi::cvar_set (qstr::vr_agarmor_debris_time, qstr::n0_5);
			G->vr_art_k = qc::VR_ART_SpawnKind (Ent (p), -48.0f, 2.0f, 128.0f);
			G->vr_art_dk = qc::VR_ART_SpawnKind (Ent (p), 48.0f, 3.0f, 160.0f);
			G->vr_art_mode = 7.0f;
			G->vr_art_state = 1.0f;
			// (their poses first drawn)
			return;
		}
		if (request == 4.0f)
		{
			k = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(k < 3.0f))
					break;
				g_ = qc::VR_ART_SpawnKind (Ent (p), -36.0f + (36.0f * k), 0.0f, 96.0f).ofs ();
				qc::VR_AgArmor_Give (Ent (g_), 2.0f, 1023.0f);
				i = 0.0f;
				for (;;)
				{
					frame.loop ();
					if (!(i < qk::VR_AR_PIECES))
						break;
					I (OFS_RETURN) = game::at (G->vr_ar_hp, i);
					t0 = F (OFS_RETURN);
					F (OFS_RETURN) = qc::VR_AgArmor_Full (2.0f, i);
					F (OFS_RETURN) = qbi::floor (F (OFS_RETURN) * (1.0f - (k / 3.0f)));
					QSETF (g_, QI (t0), 282870, F (OFS_RETURN));
					qc::VR_AgArmor_Wear (Ent (g_), i);
					i = i + 1.0f;
				}
				k = k + 1.0f;
			}
			return;
		}
		// (its lines printed without developer 1)
		qc::VR_Test_BeginFlags (qstr::agarmor_test, qk::VR_TEST_LOUD);
		G->vr_art_rule = qbi::cvar_hget (G->cvarh_vr_agarmor_rule);
		G->vr_art_helm = qbi::cvar_hget (G->cvarh_vr_agarmor_helmet_head);
		G->vr_art_cuts = qbi::cvar_hget (G->cvarh_vr_agarmor_block_cuts);
		G->vr_art_dtime = qbi::cvar_hget (G->cvarh_vr_agarmor_debris_time);
		bi::cvar_set (qstr::vr_agarmor_helmet_head, qstr::n1);
		bi::cvar_set (qstr::vr_agarmor_block_cuts, qstr::n1);
		bi::cvar_set (qstr::vr_agarmor_debris_time, qstr::n0_5);
		G->vr_art_a = qc::VR_ART_Spawn (Ent (p), -40.0f);
		G->vr_art_b = qc::VR_ART_Spawn (Ent (p), 40.0f);
		G->vr_art_c = qc::VR_ART_SpawnKind (Ent (p), 0.0f, 1.0f, 200.0f);
		G->vr_art_state = 1.0f;
		// (their poses first drawn)
		return;
	}
	if (G->vr_art_mode == 9.0f)
	{
		qc::VR_ART_Deaths ();
		return;
	}
	if (G->vr_art_mode == 13.0f)
	{
		G->vr_art_frames = G->vr_art_frames + 1.0f;
		bi = G->vr_art_frames - 20.0f;
		if ((bi >= 0.0f) && (bi < qk::VR_AR_PIECES))
		{
			bi::dprint (bi::sprintf (qstr::agarmor_test_13_break_g_nl, bi));
			qc::VR_AgArmor_Break (G->vr_art_a, bi);
			return;
		}
		// if(bi < VR_AR_PIECES + 5)
		if (bi < 15.0f)
		{
			return;
		}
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
		t0 = G->vr_ar_debris_made == (G->vr_art_made0 + want);
		bi::sprintf (qstr::every_piece_broke_into_debris_g, G->vr_ar_debris_made - G->vr_art_made0, want, G->vr_ar_half_precached);
		qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_ART_Check(vr_art_pre0 >= VR_AR_PIECES * 4, sprintf("the level's load precached the armed kinds' plates (%g)",
		t0 = G->vr_art_pre0 >= 40.0f;
		bi::sprintf (qstr::the_level_s_load_precached_the, G->vr_art_pre0);
		qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::remove (G->vr_art_a);
		G->vr_art_mode = 0.0f;
		G->vr_art_state = 0.0f;
		qc::VR_Test_Verdict ();
		return;
	}
	t1 = G->vr_art_mode == 7.0f;
	if ((G->vr_art_state == 1.0f) && t1)
	{
		G->vr_art_kwear = qc::VR_ART_RunKnight (G->vr_art_k, qstr::progs_vrknight_mdl, qstr::knight);
		G->vr_art_dkwear = qc::VR_ART_RunKnight (G->vr_art_dk, qstr::progs_vrhknight_mdl, qstr::death_knight);
		G->vr_art_state = 2.0f;
		G->vr_art_until = G->time + 5.0f;
		return;
	}
	if (G->vr_art_mode == 7.0f)
	{
		t0 = qc::VR_ART_Heard (G->vr_art_k, G->vr_art_kwear);
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_ART_Heard (G->vr_art_dk, G->vr_art_dkwear);
		}
		kh = t0 && F (OFS_RETURN);
		t0 = (bi::find (G->world, fld::classname, qstr::vr_ar_debris).ofs () != G->world.ofs ()) || (!kh);
		if (t0 && (G->time < G->vr_art_until))
		{
			return;
		}
		F (OFS_RETURN) = qc::VR_ART_ClientWear (G->vr_art_k);
		t0 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_ART_ClientWear (G->vr_art_dk);
		bi::sprintf (qstr::knights_the_client_s_word_wear, t0, F (OFS_RETURN), G->vr_art_kwear, G->vr_art_dkwear);
		qc::VR_ART_Check (kh, Str (QI (F (OFS_RETURN))));
		bi::find (G->world, fld::classname, qstr::vr_ar_debris);
		qc::VR_ART_Check (float (I (OFS_RETURN) == G->world.ofs ()), qstr::the_debris_gone_after_its_fade);
		bi::remove (G->vr_art_k);
		bi::remove (G->vr_art_dk);
		bi::cvar_set (qstr::vr_agarmor_rule, Str (QI (bi::ftos (G->vr_art_rule).bits ())));
		bi::cvar_set (qstr::vr_agarmor_helmet_head, Str (QI (bi::ftos (G->vr_art_helm).bits ())));
		bi::cvar_set (qstr::vr_agarmor_block_cuts, Str (QI (bi::ftos (G->vr_art_cuts).bits ())));
		bi::cvar_set (qstr::vr_agarmor_debris_time, Str (QI (bi::ftos (G->vr_art_dtime).bits ())));
		G->vr_art_mode = 0.0f;
		G->vr_art_state = 0.0f;
		qc::VR_Test_Verdict ();
		return;
	}
	if (G->vr_art_state == 1.0f)
	{
		qc::VR_ART_Run ();
		qc::VR_ART_RunEnforcer ();
		G->vr_art_state = 2.0f;
		G->vr_art_until = G->time + 5.0f;
		return;
	}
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
	t0 = (bi::find (G->world, fld::classname, qstr::vr_ar_debris).ofs () != G->world.ofs ()) || (!heard);
	if (t0 && (G->time < G->vr_art_until))
	{
		return;
	}
	// ragdollbone(c, '0 0 0', QVR_ARMOR_CLIENT), ragdollbone(c, '1 0 0', QVR_ARMOR_CLIENT), VR_ART_ClientWear(c),
	t0 = qvr::viewprobes::receivedArmour (NUM_FOR_EDICT (Ent (c).ed ()), 0);
	t1 = qvr::viewprobes::receivedArmour (NUM_FOR_EDICT (Ent (c).ed ()), 1);
	F (OFS_RETURN) = qc::VR_ART_ClientWear (Ent (c));
	bi::sprintf (qstr::enforcer_the_client_s_word_type, t0, t1, F (OFS_RETURN), E (c)->vr_ar_type, E (c)->vr_ar_mask, G->vr_art_cwear);
	qc::VR_ART_Check (heard, Str (QI (F (OFS_RETURN))));
	#endif
	bi::find (G->world, fld::classname, qstr::vr_ar_debris);
	qc::VR_ART_Check (float (I (OFS_RETURN) == G->world.ofs ()), qstr::the_debris_gone_after_its_fade);
	bi::remove (G->vr_art_a);
	bi::remove (G->vr_art_b);
	bi::remove (G->vr_art_c);
	bi::cvar_set (qstr::vr_agarmor_rule, Str (QI (bi::ftos (G->vr_art_rule).bits ())));
	bi::cvar_set (qstr::vr_agarmor_helmet_head, Str (QI (bi::ftos (G->vr_art_helm).bits ())));
	bi::cvar_set (qstr::vr_agarmor_block_cuts, Str (QI (bi::ftos (G->vr_art_cuts).bits ())));
	bi::cvar_set (qstr::vr_agarmor_debris_time, Str (QI (bi::ftos (G->vr_art_dtime).bits ())));
	G->vr_art_state = 0.0f;
	qc::VR_Test_Verdict ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
