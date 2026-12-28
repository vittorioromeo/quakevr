// vr_agarmor_fx_test.cpp -- the game code of QuakeC's vr_agarmor_fx_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_agarmor.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/weapons.h"
#include "gview/vr_agarmor_fx_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int nextthink = 46;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AFT_HitUntilCut = 4416;
constexpr int VR_AFT_DebrisCount = 4417;
constexpr int VR_AFT_LimbPiece = 4418;
constexpr int VR_AFT_PiecesAt = 4419;
constexpr int VR_AFT_RightLegWear = 4420;
constexpr int VR_AFT_Run = 4421;
constexpr int VR_AgArmor_FxTestEnd = 4422;
constexpr int VR_AgArmor_FxTestFrame = 4423;
constexpr int SUB_Null = 879;
constexpr int VR_Carry_Handtouch = 1073;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blow_of_4_on_a {60443}; // "a blow of 4 on a red cuirass: sparks (%g), no blood (%g)"
constexpr game::StrImm a_limb_plate_found_at_its {60425}; // "a limb plate found at its place on the dead ragdoll (%g) ..."
constexpr game::StrImm a_pellet_of_4_on_a {60442}; // "a pellet of 4 on a red cuirass: sparks (%g), no blood (%g..."
constexpr game::StrImm a_shot_of_10_on_a {60441}; // "a shot of 10 on a green cuirass: sparks (%g) and blood (%..."
constexpr game::StrImm active_ragdoll {60424}; // "active ragdoll"
constexpr game::StrImm active_ragdoll_10_on_its_green {60426}; // "active ragdoll: 10 on its green plate %g takes %g (7), po..."
constexpr game::StrImm active_ragdoll_a_killing_cut_armed {60427}; // "active ragdoll: a killing cut armed at joint %g (armed %g..."
constexpr game::StrImm agarmor_fx_test {60445}; // "agarmor fx test"
constexpr game::StrImm agarmor_fx_test_killed_a_health {60448}; // "agarmor fx test: killed A (health %g), C (%g); B down %g\n"
constexpr game::StrImm b_can_be_knocked_down {60447}; // "B can be knocked down"
constexpr game::StrImm beheaded_g_g_plates_dislodged_1 {60433}; // "beheaded (%g): %g plates dislodged (1, the helmet), piece..."
constexpr game::StrImm corpse_s_right_thigh_and_shin {60422}; // "corpse's right thigh and shin (joints 16+) worn as their ..."
constexpr game::StrImm cut_at_the_left_shoulder_joint {60432}; // "cut at the left shoulder (joint %g, cut %g): %g plates di..."
constexpr game::StrImm dead_ragdoll {60423}; // "dead ragdoll"
constexpr game::StrImm dead_ragdoll_10_on_its_green {60429}; // "dead ragdoll: 10 on its green plate %g: pool %g -> %g (it..."
constexpr game::StrImm dead_ragdoll_the_plate_broke_at {60430}; // "dead ragdoll: the plate broke at hit %g, the limb off at ..."
constexpr game::StrImm debris_held_when_its_time_is {60439}; // "debris held when its time is up: kept, its fade put off a..."
constexpr game::StrImm debris_let_go_still_there {60440}; // "debris let go: still there"
constexpr game::StrImm debris_taken_by_a_hand_solid {60437}; // "debris: taken by a hand (solid %g, size %v), not force-gr..."
constexpr game::StrImm debris_taken_mid_fade_alpha_g {60438}; // "debris taken mid-fade: alpha %g, its fade in %.2f s (its ..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm every_plate_off_is_debris_still {60436}; // "every plate off is debris still there: %g of %g"
constexpr game::StrImm items_armor1_wav {53900}; // "items/armor1.wav"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n30 {60446}; // "30"
constexpr game::StrImm no_armour_all_blood_g_no {60444}; // "no armour: all blood (%g), no sparks"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_g_g_g {60419}; // "%s %g@%g->%g"
constexpr game::StrImm s_g_of_g_points_on {60420}; // "%s: %g of %g points on the limb plates read as their own ..."
constexpr game::StrImm s_plate_g_joint_g_worn {60421}; // "%s plate %g: joint %g worn %g, body %g -> %g;"
constexpr game::StrImm standing {58499}; // "standing"
constexpr game::StrImm the_active_ragdoll_dead_g_its {60449}; // "the active ragdoll dead (%g): its limb (plate broken) off..."
constexpr game::StrImm the_break_s_sound_s_not {60428}; // "the break's sound %s (not the pickup's items/armor1.wav)"
constexpr game::StrImm the_corpse_gibbed_with_its_head {60435}; // "the corpse gibbed with its head: %g plates shed (%g left ..."
constexpr game::StrImm the_headless_corpse_gibbed_g_plates {60434}; // "the headless corpse gibbed: %g plates shed (%g left on it..."
constexpr game::StrImm timed_out_the_ragdolls_a_g {60450}; // "timed out: the ragdolls (A %g corpse %g, B %g health %g, ..."
constexpr game::StrImm vr_agarmor_block_cuts {51187}; // "vr_agarmor_block_cuts"
constexpr game::StrImm vr_agarmor_debris_time {51188}; // "vr_agarmor_debris_time"
constexpr game::StrImm vr_agarmor_helmet_head {51190}; // "vr_agarmor_helmet_head"
constexpr game::StrImm vr_agarmor_rule {51196}; // "vr_agarmor_rule"
constexpr game::StrImm vr_ar_debris {57979}; // "vr_ar_debris"
constexpr game::StrImm vr_armor_crack_wav {57876}; // "vr/armor_crack.wav"
constexpr game::StrImm vr_limbs_chance_scale {52616}; // "vr_limbs_chance_scale"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_agarmor_fx_test.qc:23
void VR_AFT_HitUntilCut (Ent e, float i, float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AFT_HitUntilCut);
	G->vr_aft_broke = qc::VR_AgArmor_On (e, i) != 0.0f ? -1.0f : 0.0f;
	G->vr_aft_cut = -1.0f;
	float k = 1.0f;
	while (frame.turn ())
	{
		float t1 = G->vr_aft_cut < 0.0f;
		bool t0 = (k <= 60.0f) && t1;
		if (t0)
		{
			t1 = (E (e)->vr_corpse == 2.0f) || E (e)->vr_corpse_dying;
		}
		if (!(t0 && t1))
			break;
		glm::vec3 at = bi::limbpiece (e, i, 10.0f);
		qc::VR_Hit_End ();
		qc::VR_ART_Hit (e, at, 3.0f, d);
		if (G->vr_aft_broke < 0.0f && !qc::VR_AgArmor_On (e, i))
		{
			G->vr_aft_broke = k;
		}
		if (bi::ragdolllimbs (e, 2.0f) != 0.0f)
		{
			G->vr_aft_cut = k;
		}
		k = k + 1.0f;
	}
}

// vr_agarmor_fx_test.qc:44
float VR_AFT_DebrisCount ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AFT_DebrisCount);
	float n = 0.0f;
	int h = bi::find (G->world, fld::classname, qstr::vr_ar_debris).ofs ();
	while (frame.turn () && (h != G->world.ofs ()))
	{
		n = n + 1.0f;
		h = bi::find (Ent (h), fld::classname, qstr::vr_ar_debris).ofs ();
	}
	return n;
}

// vr_agarmor_fx_test.qc:57
float VR_AFT_LimbPiece (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AFT_LimbPiece);
	float i = 9.0f;
	while (frame.turn () && (i >= 2.0f))
	{
		glm::vec3 at = bi::limbpiece (e, i, 10.0f);
		float j = qc::VR_Limb_At (e, at);
		// if(ragdollbone(e, at, QVR_ARMOR_PIECE_AT) == i && j > 0 && j < VR_LIMB_JOINTS) // (a corpse wears every limb joint: VR_Limb_WearPiece)
		if ((bi::ragdollbone (e, at, qk::QVR_ARMOR_PIECE_AT) == i) && (j > 0.0f) && (j < 24.0f))
		{
			return i;
		}
		i = i + -1.0f;
	}
	return -1.0f;
}

// vr_agarmor_fx_test.qc:74
void VR_AFT_PiecesAt (Ent e, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AFT_PiecesAt);
	float own = 0.0f;
	int bad = qstr::empty.id ();
	float i = 2.0f;
	while (frame.turn () && (i < qk::VR_AR_PIECES))
	{
		float k = 12.0f;
		while (frame.turn () && (k <= 14.0f))
		{
			bi::limbpiece (e, i, k);
			float got = bi::ragdollbone (e, QV (OFS_RETURN), qk::QVR_ARMOR_PIECE_AT);
			own = own + (got == i);
			bad = got == i ? bad : bi::sprintf (qstr::s_g_g_g, bad, i, k, got).id ();
			k = k + 1.0f;
		}
		i = i + 1.0f;
	}
	// VR_ART_Check(own == (VR_AR_PIECES - 2) * 3, sprintf("%s: %g of %g points on the limb plates read as their own piece%s", xWhat,
	float t0 = own == 24.0f;
	// own, (VR_AR_PIECES - 2) * 3, bad));
	bi::sprintf (qstr::s_g_of_g_points_on, xWhat, own, 24.0f, bad);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_agarmor_fx_test.qc:94
void VR_AFT_RightLegWear (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AFT_RightLegWear);
	float ternary_77512, ternary_77515, t0, t1;
	float keepType = E (e)->vr_ar_type;
	float keepMask = E (e)->vr_ar_mask;
	float chance = qbi::cvar_hget (G->cvarh_vr_limbs_chance_scale);
	bi::cvar_set (qstr::vr_limbs_chance_scale, qstr::n0);
	qc::VR_AgArmor_Give (e, 0.0f, 0.0f);
	float ok = 0.0f;
	int got = qstr::empty.id ();
	float i = 7.0f;
	while (frame.turn () && (i <= 9.0f))
	{
		// (The plate's place, he wears none: whatever is nearest there is a limb, his own hand if it lies on his thigh, never
		// the body: the gun cut out of his model, undrawn, lay along that leg and took its hits. Then a hit on the leg.)
		glm::vec3 at = bi::limbpiece (e, i, i == 7.0f ? 13.0f : 14.0f);
		const bool limbThere = qc::VR_Limb_At (e, at) > 0.0f;
		at = bi::limbplace (e, bi::ragdolllimbs (e, 6.0f, i == 7.0f ? 3.0f : 7.0f), 3.0f);
		float j = qc::VR_Limb_WearPiece (e, at);
		if (j >= 0.0f)
		{
			ternary_77512 = QCPP_LOADF (e, game::at (G->vr_limb_corpse_dmg, j));
		}
		else
		{
			ternary_77512 = 0.0f;
		}
		float d0 = ternary_77512;
		float hp0 = E (e)->vr_corpse_hp;
		qc::VR_Hit_End ();
		qc::VR_ART_Hit (e, at, 3.0f, 3.0f);
		if (j >= 0.0f)
		{
			t0 = QCPP_LOADF (e, game::at (G->vr_limb_corpse_dmg, j));
			ternary_77515 = t0 - d0;
		}
		else
		{
			ternary_77515 = 0.0f;
		}
		float worn = ternary_77515;
		t0 = (j >= 16.0f) && float (worn > 0.0f);
		if (QI (t0))
		{
			t1 = E (e)->vr_corpse_hp == hp0;
		}
		ok = ok + (t0 && t1 && limbThere);
		got = bi::sprintf (qstr::s_plate_g_joint_g_worn, got, i, j, worn, hp0, E (e)->vr_corpse_hp).id ();
		i = i + 2.0f;
	}
	t0 = ok == 2.0f;
	bi::sprintf (qstr::corpse_s_right_thigh_and_shin, ok, got);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AgArmor_Give (e, keepType, keepMask);
	bi::cvar_set (qstr::vr_limbs_chance_scale, Str (QI (bi::ftos (chance).bits ())));
}

// vr_agarmor_fx_test.qc:122
void VR_AFT_Run (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AFT_Run);
	int a = G->vr_aft_a.ofs ();
	int b = G->vr_aft_b.ofs ();
	int c = G->vr_aft_c.ofs ();
	int d = G->vr_aft_d.ofs ();
	qc::VR_AFT_PiecesAt (Ent (a), qstr::dead_ragdoll);
	qc::VR_AFT_PiecesAt (Ent (b), qstr::active_ragdoll);
	qc::VR_AFT_PiecesAt (Ent (d), qstr::standing);
	qc::VR_AFT_RightLegWear (Ent (a));
	float pb = qc::VR_AFT_LimbPiece (Ent (b));
	float pa = qc::VR_AFT_LimbPiece (Ent (a));
	float t0 = (pa >= 2.0f) && (pb >= 2.0f);
	bi::sprintf (qstr::a_limb_plate_found_at_its, pa, pb);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	pa = qbi::max_ (2.0f, pa);
	pb = qbi::max_ (2.0f, pb);
	qc::VR_AgArmor_Give (Ent (b), 1.0f, (float)((int)1.0f | (int)qc::VR_AgArmor_Bit (pb)));
	glm::vec3 at = bi::limbpiece (Ent (b), pb, 10.0f);
	float h0 = QCPP_LOADF (b, game::at (G->vr_ar_hp, pb));
	float took = qc::VR_ART_Hit (Ent (b), at, 2.0f, 10.0f);
	t0 = QCPP_LOADF (b, game::at (G->vr_ar_hp, pb));
	t0 = (t0 == (h0 - 3.0f)) && float (took == 7.0f);
	bi::sprintf (qstr::active_ragdoll_10_on_its_green, pb, took, h0, QCPP_LOADF (b, game::at (G->vr_ar_hp, pb)));
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	I (OFS_RETURN) = game::at (G->vr_ar_hp, pb);
	QSETF (b, I (OFS_RETURN), 321348, 2.0f);
	Ent (b).set (&qfields::health, 5.0f);
	float made = G->vr_ar_debris_made;
	int oldself = G->self.ofs ();
	G->self = p;
	float joint = qc::VR_Limb_At (Ent (b), at);
	float armed = qc::VR_Limb_Arm (Ent (b), p, at, qbi::normalize (at - E (p)->origin) * 300.0f, qk::QVR_DECAP_SWING, joint);
	G->self = Ent (oldself);
	qc::VR_ART_Hit (Ent (b), at, 2.0f, 20.0f);
	// (a broken limb plate falls as two halves: vr_agarmor_split)
	float halves = qbi::cvar_hget (G->cvarh_vr_agarmor_split) != 0.0f ? 2.0f : 1.0f;
	t0 = (armed && (E (b)->health <= 0.0f) && !qc::VR_AgArmor_On (Ent (b), pb) &&
	      (G->vr_ar_debris_made == (made + halves))) &&
	     bi::ragdolllimbs (Ent (b), 2.0f) == 0.0f;
	float t1 = G->vr_ar_debris_made - made;
	bi::ragdolllimbs (Ent (b), 2.0f);
	bi::sprintf (qstr::active_ragdoll_a_killing_cut_armed, joint, armed, t1, halves, F (OFS_RETURN));
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = QCPP_SEQ (G->vr_ar_break_sound_last, qstr::vr_armor_crack_wav) &&
	     QCPP_SNE (G->vr_ar_break_sound_last, qstr::items_armor1_wav);
	bi::sprintf (qstr::the_break_s_sound_s_not, G->vr_ar_break_sound_last);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AgArmor_Give (Ent (a), 1.0f, (float)((int)1.0f | (int)qc::VR_AgArmor_Bit (pa)));
	at = bi::limbpiece (Ent (a), pa, 10.0f);
	h0 = QCPP_LOADF (a, game::at (G->vr_ar_hp, pa));
	qc::VR_Hit_End ();
	qc::VR_ART_Hit (Ent (a), at, 2.0f, 10.0f);
	t0 = QCPP_LOADF (a, game::at (G->vr_ar_hp, pa));
	t0 = t0 < h0;
	bi::sprintf (qstr::dead_ragdoll_10_on_its_green, pa, h0, QCPP_LOADF (a, game::at (G->vr_ar_hp, pa)));
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AFT_HitUntilCut (Ent (a), pa, 12.0f);
	t0 = (G->vr_aft_broke > 0.0f) && float (G->vr_aft_cut > G->vr_aft_broke);
	bi::sprintf (qstr::dead_ragdoll_the_plate_broke_at, G->vr_aft_broke, G->vr_aft_cut);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// (B's limb worn off once it is a corpse: VR_AgArmor_FxTestFrame's last step)
	G->vr_aft_pb = pb;
	qc::VR_AgArmor_Give (Ent (c), 1.0f, 1023.0f);
	glm::vec3 vel = qbi::normalize (E (c)->origin - E (p)->origin) * 200.0f;
	made = G->vr_ar_debris_made;
	float shoulder = bi::ragdolllimbs (Ent (c), 6.0f, 0.0f);
	float cutOk = qc::VR_Limb_Cut (Ent (c), p, vel, qk::QVR_DECAP_SWING, shoulder, 0.0f);
	t0 = (cutOk && (G->vr_ar_debris_made == (made + 2.0f))) && E (c)->vr_ar_mask == 1003.0f;
	bi::sprintf (qstr::cut_at_the_left_shoulder_joint, shoulder, cutOk, G->vr_ar_debris_made - made, E (c)->vr_ar_mask);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	made = G->vr_ar_debris_made;
	float decOk = qc::VR_Decap_Cut (Ent (c), p, vel, qk::QVR_DECAP_SWING);
	t0 = (decOk && (G->vr_ar_debris_made == (made + 1.0f))) && !qc::VR_AgArmor_On (Ent (c), qk::VR_AR_HELMET);
	bi::sprintf (qstr::beheaded_g_g_plates_dislodged_1, decOk, G->vr_ar_debris_made - made, E (c)->vr_ar_mask);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	made = G->vr_ar_debris_made;
	float left = qc::VR_ART_Count (E (c)->vr_ar_mask);
	qc::VR_Corpse_Gib (Ent (c), p, p, 100.0f);
	t0 = ((G->vr_ar_debris_made == (made + left)) && (left == 7.0f)) && E (c)->vr_ar_mask == 0.0f;
	bi::sprintf (qstr::the_headless_corpse_gibbed_g_plates, G->vr_ar_debris_made - made, left);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	made = G->vr_ar_debris_made;
	left = qc::VR_ART_Count (E (a)->vr_ar_mask);
	qc::VR_Corpse_Gib (Ent (a), p, p, 100.0f);
	t0 = ((G->vr_ar_debris_made == (made + left)) && (left == 1.0f)) && E (a)->vr_ar_mask == 0.0f;
	bi::sprintf (qstr::the_corpse_gibbed_with_its_head, G->vr_ar_debris_made - made, left);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	float t90 = qc::VR_AFT_DebrisCount ();
	t0 = t90 == (G->vr_ar_debris_made - G->vr_aft_made0);
	F (OFS_RETURN) = qc::VR_AFT_DebrisCount ();
	bi::sprintf (qstr::every_plate_off_is_debris_still, F (OFS_RETURN), G->vr_ar_debris_made - G->vr_aft_made0);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	int h = bi::find (G->world, fld::classname, qstr::vr_ar_debris).ofs ();
	t0 = ((h != G->world.ofs ()) && !(float)((int)E (h)->flags & (int)qk::FL_FORCEGRABBABLE) &&
	      !(float)((int)E (h)->flags & (int)qk::FL_ITEM) && (E (h)->solid == qk::SOLID_NOT_BUT_TOUCHABLE) &&
	      (E (h)->handtouch == game::Fn (fnum::VR_Carry_Handtouch)) &&
	      (E (h)->carry_use == game::Fn (fnum::SUB_Null)) && !qc::VR_Carry_IsCollectable (Ent (h), 1.0f)) &&
	     qvne (E (h)->size, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::sprintf (qstr::debris_taken_by_a_hand_solid, E (h)->solid, E (h)->size, E (h)->flags);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	Ent (h).set (&qfields::wait, G->time - 0.5f);
	Ent (h).set (&qfields::alpha, 0.5f);
	t1 = QF (QCPP_ADDRESS (h, fld::nextthink, 321662));
	QCPP_STOREP (QI (t1), QI (G->time + 0.0500000007f));
	float g0 = G->vr_ar_debris_grabs;
	oldself = G->self.ofs ();
	G->self = p;
	qc::VR_Carry_Start (p, qk::cVR_MainHand, Ent (h));
	t0 = G->vr_ar_debris_grabs == (g0 + 1.0f);
	if (QI (t0))
	{
		t1 = E (h)->alpha == 1.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (h)->wait == 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (h)->nextthink;
		float t91 = qc::VR_AgArmor_DebrisTime ();
		t1 = t1 >= ((G->time + t91) - 0.00999999978f);
	}
	t0 = t0 && t1;
	t1 = E (h)->nextthink - G->time;
	F (OFS_RETURN) = qc::VR_AgArmor_DebrisTime ();
	bi::sprintf (qstr::debris_taken_mid_fade_alpha_g, E (h)->alpha, t1, F (OFS_RETURN));
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	int fade = h;
	G->self = Ent (fade);
	Ent (fade).set (&qfields::nextthink, G->time);
	qc::VR_AgArmor_DebrisFade (game::self ());
	t0 = QCPP_SEQ (E (fade)->classname, qstr::vr_ar_debris);
	if (QI (t0))
	{
		t1 = E (fade)->alpha == 1.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (fade)->nextthink;
		F (OFS_RETURN) = qc::VR_AgArmor_DebrisTime ();
		t1 = t1 >= ((G->time + F (OFS_RETURN)) - 0.00999999978f);
	}
	qc::VR_ART_Check (float (t0 && t1), qstr::debris_held_when_its_time_is);
	G->self = p;
	qc::VR_Carry_Release (qk::cVR_MainHand, Ent (fade));
	G->self = Ent (oldself);
	qc::VR_ART_Check (float (QCPP_SEQ (E (fade)->classname, qstr::vr_ar_debris) && (E (fade)->carry_player == G->world)),
	                  qstr::debris_let_go_still_there);
	qc::VR_AgArmor_Give (Ent (d), 1.0f, 1023.0f);
	at = bi::limbpiece (Ent (d), 0.0f, 10.0f);
	float s0 = G->vr_ar_fx_sparks;
	float b0 = G->vr_ar_fx_bled;
	oldself = G->self.ofs ();
	G->self = p;
	glm::vec3 dir = qbi::normalize (at - (E (p)->origin + E (p)->view_ofs));
	qc::PositionalDamage (game::self (), Ent (d), at, dir);
	qc::ClearMultiDamage ();
	G->trace_ent = Ent (d);
	G->trace_endpos = at;
	G->trace_plane_normal = dir * -1.0f;
	qc::TraceAttack (10.0f, dir);
	qc::ApplyMultiDamage ();
	t0 = G->vr_ar_fx_sparks == (s0 + 1.0f) && G->vr_ar_fx_bled == (b0 + 1.0f);
	bi::sprintf (qstr::a_shot_of_10_on_a, G->vr_ar_fx_sparks - s0, G->vr_ar_fx_bled - b0);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_AgArmor_Give (Ent (d), 3.0f, 1023.0f);
	s0 = G->vr_ar_fx_sparks;
	b0 = G->vr_ar_fx_bled;
	qc::PositionalDamage (game::self (), Ent (d), at, dir);
	qc::ClearMultiDamage ();
	G->trace_ent = Ent (d);
	G->trace_endpos = at;
	G->trace_plane_normal = dir * -1.0f;
	float hd = E (d)->health;
	qc::TraceAttack (4.0f, dir);
	qc::ApplyMultiDamage ();
	G->self = Ent (oldself);
	t0 = ((G->vr_ar_fx_sparks == (s0 + 1.0f)) && (G->vr_ar_fx_bled == b0)) && E (d)->health == hd;
	bi::sprintf (qstr::a_pellet_of_4_on_a, G->vr_ar_fx_sparks - s0, G->vr_ar_fx_bled - b0, hd - E (d)->health);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	s0 = G->vr_ar_fx_sparks;
	b0 = G->vr_blood_sent;
	qc::VR_HitBlood (Ent (d), at, dir * -200.0f, 4.0f);
	t0 = (G->vr_ar_fx_sparks == (s0 + 1.0f)) && (G->vr_blood_sent == b0);
	bi::sprintf (qstr::a_blow_of_4_on_a, G->vr_ar_fx_sparks - s0, G->vr_blood_sent - b0);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	Ent (d).set (&qfields::vr_ar_type, 0.0f);
	Ent (d).set (&qfields::vr_ar_mask, 0.0f);
	s0 = G->vr_ar_fx_sparks;
	float bl = qc::VR_AgArmor_HitFx (Ent (d), at, dir * -1.0f, 10.0f);
	t0 = (bl == 1.0f) && (G->vr_ar_fx_sparks == s0);
	bi::sprintf (qstr::no_armour_all_blood_g_no, bl);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_agarmor_fx_test.qc:277
void VR_AgArmor_FxTestEnd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_FxTestEnd);
	bi::remove (G->vr_aft_b);
	bi::remove (G->vr_aft_d);
	bi::cvar_set (qstr::vr_agarmor_rule, Str (QI (bi::ftos (G->vr_aft_rule).bits ())));
	bi::cvar_set (qstr::vr_agarmor_helmet_head, Str (QI (bi::ftos (G->vr_aft_helm).bits ())));
	bi::cvar_set (qstr::vr_agarmor_block_cuts, Str (QI (bi::ftos (G->vr_aft_cuts).bits ())));
	bi::cvar_set (qstr::vr_agarmor_debris_time, Str (QI (bi::ftos (G->vr_aft_dtime).bits ())));
	G->vr_aft_busy = 0.0f;
	qc::VR_Test_Verdict ();
}

// vr_agarmor_fx_test.qc:290
void VR_AgArmor_FxTestFrame (float start)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_FxTestFrame);
	float t0;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (start != 0.0f)
	{
		// (its lines printed without developer 1)
		qc::VR_Test_BeginFlags (qstr::agarmor_fx_test, qk::VR_TEST_LOUD);
		G->vr_aft_rule = qbi::cvar_hget (G->cvarh_vr_agarmor_rule);
		G->vr_aft_helm = qbi::cvar_hget (G->cvarh_vr_agarmor_helmet_head);
		G->vr_aft_cuts = qbi::cvar_hget (G->cvarh_vr_agarmor_block_cuts);
		G->vr_aft_dtime = qbi::cvar_hget (G->cvarh_vr_agarmor_debris_time);
		bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
		bi::cvar_set (qstr::vr_agarmor_helmet_head, qstr::n1);
		bi::cvar_set (qstr::vr_agarmor_block_cuts, qstr::n1);
		bi::cvar_set (qstr::vr_agarmor_debris_time, qstr::n30);
		G->vr_aft_made0 = G->vr_ar_debris_made;
		G->vr_aft_a = qc::VR_ART_SpawnKind (Ent (p), -60.0f, 0.0f, 120.0f);
		G->vr_aft_b = qc::VR_ART_SpawnKind (Ent (p), -20.0f, 0.0f, 120.0f);
		G->vr_aft_c = qc::VR_ART_SpawnKind (Ent (p), 20.0f, 0.0f, 120.0f);
		G->vr_aft_d = qc::VR_ART_SpawnKind (Ent (p), 60.0f, 0.0f, 120.0f);
		G->vr_aft_busy = 1.0f;
		G->vr_aft_until = G->time + 5.0f;
		// (they start next frame: killed and knocked down then)
		return;
	}
	if (G->vr_aft_busy == 1.0f)
	{
		G->vr_aft_a.set (&qfields::health, 1.0f);
		G->vr_aft_c.set (&qfields::health, 1.0f);
		qc::T_Damage (G->vr_aft_a, Ent (p), Ent (p), 5.0f);
		qc::T_Damage (G->vr_aft_c, Ent (p), Ent (p), 5.0f);
		if (!bi::canragdoll (G->vr_aft_b) || !qc::VR_Knockdown_MakeRoom (G->vr_aft_b))
		{
			qc::VR_ART_Check (0.0f, qstr::b_can_be_knocked_down);
		}
		G->vr_aft_b.set (&qfields::velocity,
		                 (qbi::normalize (E (G->vr_aft_b)->origin - E (p)->origin) * 220.0f) +
		                     glm::vec3 (0.0f, 0.0f, 120.0f));
		float t90 = qc::VR_Knockdown_Start (G->vr_aft_b);
		bi::dprint (
		    bi::sprintf (qstr::agarmor_fx_test_killed_a_health, E (G->vr_aft_a)->health, E (G->vr_aft_c)->health, t90));
		G->vr_aft_busy = 2.0f;
		return;
	}
	if (G->vr_aft_busy == 3.0f)
	{
		int b = G->vr_aft_b.ofs ();
		float dead = bi::isragdoll (Ent (b)) && ((E (b)->vr_corpse == 2.0f) || E (b)->vr_corpse_dying);
		if ((!dead) && (G->time < G->vr_aft_until))
		{
			return;
		}
		qc::VR_AFT_HitUntilCut (Ent (b), G->vr_aft_pb, 12.0f);
		t0 = dead && (G->vr_aft_cut > 0.0f);
		bi::sprintf (qstr::the_active_ragdoll_dead_g_its, dead, G->vr_aft_cut);
		qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AgArmor_FxTestEnd ();
		return;
	}
	// float ready = isragdoll(vr_aft_a) && (vr_aft_a.vr_corpse == 2 || vr_aft_a.vr_corpse_dying) && isragdoll(vr_aft_c) && (vr_aft_c.vr_corpse == 2 || vr_aft_c.vr_cor
	t0 = bi::isragdoll (G->vr_aft_a) && ((E (G->vr_aft_a)->vr_corpse == 2.0f) || E (G->vr_aft_a)->vr_corpse_dying);
	if (QI (t0))
	{
		bi::isragdoll (G->vr_aft_c);
	}
	t0 = t0 && F (OFS_RETURN) && ((E (G->vr_aft_c)->vr_corpse == 2.0f) || E (G->vr_aft_c)->vr_corpse_dying);
	if (QI (t0))
	{
		bi::isragdoll (G->vr_aft_b);
	}
	float ready = t0 && F (OFS_RETURN) && (E (G->vr_aft_b)->health > 0.0f);
	if ((!ready) && (G->time < G->vr_aft_until))
	{
		return;
	}
	if (!QI (ready))
	{
		t0 = bi::isragdoll (G->vr_aft_a);
		float t1 = bi::isragdoll (G->vr_aft_b);
		bi::isragdoll (G->vr_aft_c);
		bi::sprintf (qstr::timed_out_the_ragdolls_a_g,
		             t0,
		             E (G->vr_aft_a)->vr_corpse,
		             t1,
		             E (G->vr_aft_b)->health,
		             F (OFS_RETURN),
		             E (G->vr_aft_c)->vr_corpse);
		qc::VR_ART_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_AgArmor_FxTestEnd ();
		return;
	}
	qc::VR_AFT_Run (Ent (p));
	G->vr_aft_busy = 3.0f;
	G->vr_aft_until = G->time + 5.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
