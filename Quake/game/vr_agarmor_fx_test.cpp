// vr_agarmor_fx_test.cpp -- the game code of QuakeC's vr_agarmor_fx_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float k, ternary, t1;
	glm::vec3 at;
	bool t0;
	// vr_aft_broke = VR_AgArmor_On(e, i) ? -1 : 0;
	t0 = qc::VR_AgArmor_On (e, i) != 0.0f;
	if (t0)
	{
		ternary = -1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_aft_broke = ternary;
	// vr_aft_cut = -1;
	G->vr_aft_cut = -1.0f;
	// for(k = 1; k <= 60 && vr_aft_cut < 0 && (e.vr_corpse == 2 || e.vr_corpse_dying); k++)
	k = 1.0f;
	for (;;)
	{
		frame.loop ();
		t1 = G->vr_aft_cut < 0.0f;
		t0 = (k <= 60.0f) && t1;
		if (t0)
		{
			t1 = (E (e)->vr_corpse == 2.0f) || E (e)->vr_corpse_dying;
		}
		if (!(t0 && t1))
			break;
		// vector at = limbpiece(e, i, 10);
		at = bi::limbpiece (e, i, 10.0f);
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// VR_ART_Hit(e, at, 3, d);
		qc::VR_ART_Hit (e, at, 3.0f, d);
		// if(vr_aft_broke < 0 && !VR_AgArmor_On(e, i))
		if (G->vr_aft_broke < 0.0f && !qc::VR_AgArmor_On (e, i))
		{
			// vr_aft_broke = k;
			G->vr_aft_broke = k;
		}
		// if(ragdolllimbs(e, 2) != 0)
		t0 = bi::ragdolllimbs (e, 2.0f) != 0.0f;
		if (t0)
		{
			// vr_aft_cut = k;
			G->vr_aft_cut = k;
		}
		// }
		k = k + 1.0f;
	}
	// };
}

// vr_agarmor_fx_test.qc:44
float VR_AFT_DebrisCount ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AFT_DebrisCount);
	float n;
	int h;
	// float n = 0;
	n = 0.0f;
	// entity h = find(world, classname, "vr_ar_debris");
	h = bi::find (G->world, fld::classname, qstr::vr_ar_debris).ofs ();
	// while(h != world)
	for (;;)
	{
		frame.loop ();
		if (!(h != G->world.ofs ()))
			break;
		// n = n + 1;
		n = n + 1.0f;
		// h = find(h, classname, "vr_ar_debris");
		h = bi::find (Ent (h), fld::classname, qstr::vr_ar_debris).ofs ();
	}
	// }
	// return n;
	return n;
}

// vr_agarmor_fx_test.qc:57
float VR_AFT_LimbPiece (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AFT_LimbPiece);
	float i, j;
	glm::vec3 at;
	bool t0;
	// for(i = 9; i >= 2; i--)
	i = 9.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i >= 2.0f))
			break;
		// vector at = limbpiece(e, i, 10);
		at = bi::limbpiece (e, i, 10.0f);
		// float j = VR_Limb_At(e, at);
		j = qc::VR_Limb_At (e, at);
		// if(ragdollbone(e, at, QVR_ARMOR_PIECE_AT) == i && j > 0 && j < VR_LIMB_JOINTS) // (a corpse wears every limb joint: VR_Limb_WearPiece)
		t0 = bi::ragdollbone (e, at, G->QVR_ARMOR_PIECE_AT_) == i;
		t0 = t0 && (j > 0.0f);
		if (t0 && (j < 24.0f))
		{
			// return i;
			return i;
		}
		// }
		i = i + -1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_agarmor_fx_test.qc:74
void VR_AFT_PiecesAt (Ent e, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AFT_PiecesAt);
	float i, k, own, got, t0;
	int bad, ternary;
	// float i, k, own = 0;
	own = 0.0f;
	// string bad = "";
	bad = qstr::empty.id ();
	// for(i = 2; i < VR_AR_PIECES; i++)
	i = 2.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->MOVETYPE_BOUNCE_))
			break;
		// for(k = 12; k <= 14; k++)
		k = 12.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k <= 14.0f))
				break;
			// float got = ragdollbone(e, limbpiece(e, i, k), QVR_ARMOR_PIECE_AT);
			bi::limbpiece (e, i, k);
			got = bi::ragdollbone (e, QV (OFS_RETURN), G->QVR_ARMOR_PIECE_AT_);
			// own = own + (got == i);
			own = own + (got == i);
			// bad = (got == i) ? bad : sprintf("%s %g@%g->%g", bad, i, k, got);
			if (got == i)
			{
				ternary = bad;
			}
			else
			{
				ternary = bi::sprintf (qstr::s_g_g_g, bad, i, k, got).id ();
			}
			bad = ternary;
			// }
			k = k + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// VR_ART_Check(own == (VR_AR_PIECES - 2) * 3, sprintf("%s: %g of %g points on the limb plates read as their own piece%s", xWhat,
	t0 = own == 24.0f;
	// own, (VR_AR_PIECES - 2) * 3, bad));
	bi::sprintf (qstr::s_g_of_g_points_on, xWhat, own, 24.0f, bad);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// };
}

// vr_agarmor_fx_test.qc:94
void VR_AFT_RightLegWear (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AFT_RightLegWear);
	float keepType, keepMask, chance, i, ok, ternary, j, d0, ternary_77512, hp0, worn, ternary_77515, t0, t1;
	int got;
	glm::vec3 at;
	// float keepType = e.vr_ar_type;
	keepType = E (e)->vr_ar_type;
	// float keepMask = e.vr_ar_mask;
	keepMask = E (e)->vr_ar_mask;
	// float chance = cvar_hget(cvarh_vr_limbs_chance_scale);
	chance = qbi::cvar_hget (G->cvarh_vr_limbs_chance_scale);
	// cvar_set("vr_limbs_chance_scale", "0");
	bi::cvar_set (qstr::vr_limbs_chance_scale, qstr::n0);
	// VR_AgArmor_Give(e, 0, 0);
	qc::VR_AgArmor_Give (e, 0.0f, 0.0f);
	// float i, ok = 0;
	ok = 0.0f;
	// string got = "";
	got = qstr::empty.id ();
	// for(i = 7; i <= 9; i = i + 2)
	i = 7.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i <= 9.0f))
			break;
		// vector at = limbpiece(e, i, i == 7 ? 13 : 14);
		if (i == 7.0f)
		{
			ternary = 13.0f;
		}
		else
		{
			ternary = 14.0f;
		}
		// (The plate's place, he wears none: whatever is nearest there is a limb, his own hand if it lies on his thigh, never
		// the body: the gun cut out of his model, undrawn, lay along that leg and took its hits. Then a hit on the leg.)
		at = bi::limbpiece (e, i, ternary);
		const bool limbThere = qc::VR_Limb_At (e, at) > 0.0f;
		at = bi::limbplace (e, bi::ragdolllimbs (e, 6.0f, i == 7.0f ? 3.0f : 7.0f), 3.0f);
		// float j = VR_Limb_WearPiece(e, at);
		j = qc::VR_Limb_WearPiece (e, at);
		// float d0 = (j >= 0) ? e.vr_limb_corpse_dmg[j] : 0;
		if (j >= 0.0f)
		{
			ternary_77512 = QCPP_LOADF (e, (qc::ArrayGet_vr_limb_corpse_dmg (j), I (OFS_RETURN)));
		}
		else
		{
			ternary_77512 = 0.0f;
		}
		d0 = ternary_77512;
		// float hp0 = e.vr_corpse_hp;
		hp0 = E (e)->vr_corpse_hp;
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// VR_ART_Hit(e, at, 3, 3);
		qc::VR_ART_Hit (e, at, 3.0f, 3.0f);
		// float worn = (j >= 0) ? e.vr_limb_corpse_dmg[j] - d0 : 0;
		if (j >= 0.0f)
		{
			t0 = QCPP_LOADF (e, (qc::ArrayGet_vr_limb_corpse_dmg (j), I (OFS_RETURN)));
			ternary_77515 = t0 - d0;
		}
		else
		{
			ternary_77515 = 0.0f;
		}
		worn = ternary_77515;
		// ok = ok + (j >= 16 && worn > 0 && e.vr_corpse_hp == hp0);
		t1 = worn > 0.0f;
		t0 = (j >= 16.0f) && t1;
		if (QI (t0))
		{
			t1 = E (e)->vr_corpse_hp == hp0;
		}
		ok = ok + (t0 && t1 && limbThere);
		// got = sprintf("%s plate %g: joint %g worn %g, body %g -> %g;", got, i, j, worn, hp0, e.vr_corpse_hp);
		got = bi::sprintf (qstr::s_plate_g_joint_g_worn, got, i, j, worn, hp0, E (e)->vr_corpse_hp).id ();
		// }
		i = i + 2.0f;
	}
	// VR_ART_Check(ok == 2, sprintf("corpse's right thigh and shin (joints 16+) worn as their own pieces %g of 2:%s", ok, got));
	t0 = ok == 2.0f;
	bi::sprintf (qstr::corpse_s_right_thigh_and_shin, ok, got);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AgArmor_Give(e, keepType, keepMask);
	qc::VR_AgArmor_Give (e, keepType, keepMask);
	// cvar_set("vr_limbs_chance_scale", ftos(chance));
	bi::cvar_set (qstr::vr_limbs_chance_scale, Str (QI (bi::ftos (chance).bits ())));
	// };
}

// vr_agarmor_fx_test.qc:122
void VR_AFT_Run (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AFT_Run);
	float h0, made, s0, b0, pb, pa, took, joint, armed, halves, ternary, shoulder, cutOk, decOk, left, g0, hd, bl, t0, t1;
	int a, b, c, d, oldself, h, fade;
	glm::vec3 at, vel, dir, v0;
	// entity a = vr_aft_a;
	a = G->vr_aft_a.ofs ();
	// entity b = vr_aft_b;
	b = G->vr_aft_b.ofs ();
	// entity c = vr_aft_c;
	c = G->vr_aft_c.ofs ();
	// entity d = vr_aft_d;
	d = G->vr_aft_d.ofs ();
	// VR_AFT_PiecesAt(a, "dead ragdoll");
	qc::VR_AFT_PiecesAt (Ent (a), qstr::dead_ragdoll);
	// VR_AFT_PiecesAt(b, "active ragdoll");
	qc::VR_AFT_PiecesAt (Ent (b), qstr::active_ragdoll);
	// VR_AFT_PiecesAt(d, "standing");
	qc::VR_AFT_PiecesAt (Ent (d), qstr::standing);
	// VR_AFT_RightLegWear(a);
	qc::VR_AFT_RightLegWear (Ent (a));
	// float pb = VR_AFT_LimbPiece(b);
	pb = qc::VR_AFT_LimbPiece (Ent (b));
	// float pa = VR_AFT_LimbPiece(a);
	pa = qc::VR_AFT_LimbPiece (Ent (a));
	// VR_ART_Check(pa >= 2 && pb >= 2, sprintf("a limb plate found at its place on the dead ragdoll (%g) and the active one (%g)", pa, pb));
	t0 = (pa >= 2.0f) && (pb >= 2.0f);
	bi::sprintf (qstr::a_limb_plate_found_at_its, pa, pb);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// pa = max(2, pa);
	pa = qbi::max_ (2.0f, pa);
	// pb = max(2, pb);
	pb = qbi::max_ (2.0f, pb);
	// VR_AgArmor_Give(b, 1, 1 | VR_AgArmor_Bit(pb));
	t0 = (float)((int)1.0f | (int)qc::VR_AgArmor_Bit (pb));
	qc::VR_AgArmor_Give (Ent (b), 1.0f, t0);
	// at = limbpiece(b, pb, 10);
	at = bi::limbpiece (Ent (b), pb, 10.0f);
	// h0 = b.vr_ar_hp[pb];
	h0 = QCPP_LOADF (b, (qc::ArrayGet_vr_ar_hp (pb), I (OFS_RETURN)));
	// float took = VR_ART_Hit(b, at, 2, 10);
	took = qc::VR_ART_Hit (Ent (b), at, 2.0f, 10.0f);
	// VR_ART_Check(b.vr_ar_hp[pb] == h0 - 3 && took == 7, sprintf("active ragdoll: 10 on its green plate %g takes %g (7), pool %g -> %g",
	t0 = QCPP_LOADF (b, (qc::ArrayGet_vr_ar_hp (pb), I (OFS_RETURN)));
	t0 = t0 == (h0 - 3.0f);
	t1 = took == 7.0f;
	t0 = t0 && t1;
	// pb, took, h0, b.vr_ar_hp[pb]));
	bi::sprintf (qstr::active_ragdoll_10_on_its_green,
	             pb,
	             took,
	             h0,
	             QCPP_LOADF (b, (qc::ArrayGet_vr_ar_hp (pb), I (OFS_RETURN))));
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// b.vr_ar_hp[pb] = 2;
	qc::ArrayGet_vr_ar_hp (pb);
	QSETF (b, I (OFS_RETURN), 321348, 2.0f);
	// b.health = 5;
	Ent (b).set (&qfields::health, 5.0f);
	// made = vr_ar_debris_made;
	made = G->vr_ar_debris_made;
	// oldself = self;
	oldself = G->self.ofs ();
	// self = p;
	G->self = p;
	// float joint = VR_Limb_At(b, at);
	joint = qc::VR_Limb_At (Ent (b), at);
	// float armed = VR_Limb_Arm(b, p, at, normalize(at - p.origin) * 300, QVR_DECAP_SWING, joint);
	v0 = qbi::normalize (at - E (p)->origin) * 300.0f;
	armed = qc::VR_Limb_Arm (Ent (b), p, at, v0, G->TRUE_, joint);
	// self = oldself;
	G->self = Ent (oldself);
	// VR_ART_Hit(b, at, 2, 20);
	qc::VR_ART_Hit (Ent (b), at, 2.0f, 20.0f);
	// float halves = cvar_hget(cvarh_vr_agarmor_split) ? 2 : 1; // (a broken limb plate falls as two halves: vr_agarmor_split)
	t0 = qbi::cvar_hget (G->cvarh_vr_agarmor_split) != 0.0f;
	if (QI (t0))
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	halves = ternary;
	// VR_ART_Check(armed && b.health <= 0 && !VR_AgArmor_On(b, pb) && vr_ar_debris_made == made + halves && ragdolllimbs(b, 2) == 0,
	t0 = armed != 0.0f;
	if (QI (t0))
	{
		t0 = E (b)->health <= 0.0f;
	}
	t0 = armed && t0;
	if (QI (t0))
	{
		t1 = !qc::VR_AgArmor_On (Ent (b), pb);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = G->vr_ar_debris_made == (made + halves);
	}
	t0 = (t0 && t1) && bi::ragdolllimbs (Ent (b), 2.0f) == 0.0f;
	// joint, armed, vr_ar_debris_made - made, halves, ragdolllimbs(b, 2)));
	t1 = G->vr_ar_debris_made - made;
	bi::ragdolllimbs (Ent (b), 2.0f);
	bi::sprintf (qstr::active_ragdoll_a_killing_cut_armed, joint, armed, t1, halves, F (OFS_RETURN));
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_ART_Check(vr_ar_break_sound_last == "vr/armor_crack.wav" && vr_ar_break_sound_last != "items/armor1.wav",
	t0 = QCPP_SEQ (G->vr_ar_break_sound_last, qstr::vr_armor_crack_wav) &&
	     QCPP_SNE (G->vr_ar_break_sound_last, qstr::items_armor1_wav);
	// sprintf("the break's sound %s (not the pickup's items/armor1.wav)", vr_ar_break_sound_last));
	bi::sprintf (qstr::the_break_s_sound_s_not, G->vr_ar_break_sound_last);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AgArmor_Give(a, 1, 1 | VR_AgArmor_Bit(pa));
	t0 = (float)((int)1.0f | (int)qc::VR_AgArmor_Bit (pa));
	qc::VR_AgArmor_Give (Ent (a), 1.0f, t0);
	// at = limbpiece(a, pa, 10);
	at = bi::limbpiece (Ent (a), pa, 10.0f);
	// h0 = a.vr_ar_hp[pa];
	h0 = QCPP_LOADF (a, (qc::ArrayGet_vr_ar_hp (pa), I (OFS_RETURN)));
	// VR_Hit_End();
	qc::VR_Hit_End ();
	// VR_ART_Hit(a, at, 2, 10);
	qc::VR_ART_Hit (Ent (a), at, 2.0f, 10.0f);
	// VR_ART_Check(a.vr_ar_hp[pa] < h0, sprintf("dead ragdoll: 10 on its green plate %g: pool %g -> %g (its share saved)", pa, h0, a.vr_ar_hp[pa]));
	t0 = QCPP_LOADF (a, (qc::ArrayGet_vr_ar_hp (pa), I (OFS_RETURN)));
	t0 = t0 < h0;
	bi::sprintf (qstr::dead_ragdoll_10_on_its_green, pa, h0, QCPP_LOADF (a, (qc::ArrayGet_vr_ar_hp (pa), I (OFS_RETURN))));
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AFT_HitUntilCut(a, pa, 12);
	qc::VR_AFT_HitUntilCut (Ent (a), pa, 12.0f);
	// VR_ART_Check(vr_aft_broke > 0 && vr_aft_cut > vr_aft_broke, sprintf("dead ragdoll: the plate broke at hit %g, the limb off at hit %g (after)",
	t1 = G->vr_aft_cut > G->vr_aft_broke;
	t0 = (G->vr_aft_broke > 0.0f) && t1;
	// vr_aft_broke, vr_aft_cut));
	bi::sprintf (qstr::dead_ragdoll_the_plate_broke_at, G->vr_aft_broke, G->vr_aft_cut);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// vr_aft_pb = pb; // (B's limb worn off once it is a corpse: VR_AgArmor_FxTestFrame's last step)
	G->vr_aft_pb = pb;
	// VR_AgArmor_Give(c, 1, 1023);
	qc::VR_AgArmor_Give (Ent (c), 1.0f, 1023.0f);
	// vector vel = normalize(c.origin - p.origin) * 200;
	vel = qbi::normalize (E (c)->origin - E (p)->origin) * 200.0f;
	// made = vr_ar_debris_made;
	made = G->vr_ar_debris_made;
	// float shoulder = ragdolllimbs(c, 6, 0);
	shoulder = bi::ragdolllimbs (Ent (c), 6.0f, 0.0f);
	// float cutOk = VR_Limb_Cut(c, p, vel, QVR_DECAP_SWING, shoulder, FALSE);
	cutOk = qc::VR_Limb_Cut (Ent (c), p, vel, G->TRUE_, shoulder, G->cVR_OffHand);
	// VR_ART_Check(cutOk && vr_ar_debris_made == made + 2 && c.vr_ar_mask == 1023 - 4 - 16,
	t0 = cutOk != 0.0f;
	if (QI (t0))
	{
		t0 = G->vr_ar_debris_made == (made + 2.0f);
	}
	t0 = (cutOk && t0) && E (c)->vr_ar_mask == 1003.0f;
	// vr_ar_debris_made - made, c.vr_ar_mask));
	t1 = G->vr_ar_debris_made - made;
	bi::sprintf (qstr::cut_at_the_left_shoulder_joint, shoulder, cutOk, t1, E (c)->vr_ar_mask);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// made = vr_ar_debris_made;
	made = G->vr_ar_debris_made;
	// float decOk = VR_Decap_Cut(c, p, vel, QVR_DECAP_SWING);
	decOk = qc::VR_Decap_Cut (Ent (c), p, vel, G->TRUE_);
	// VR_ART_Check(decOk && vr_ar_debris_made == made + 1 && !VR_AgArmor_On(c, VR_AR_HELMET),
	t0 = decOk != 0.0f;
	if (QI (t0))
	{
		t0 = G->vr_ar_debris_made == (made + 1.0f);
	}
	t0 = (decOk && t0) && !qc::VR_AgArmor_On (Ent (c), G->TRUE_);
	// sprintf("beheaded (%g): %g plates dislodged (1, the helmet), pieces left %g", decOk, vr_ar_debris_made - made, c.vr_ar_mask));
	bi::sprintf (qstr::beheaded_g_g_plates_dislodged_1, decOk, G->vr_ar_debris_made - made, E (c)->vr_ar_mask);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// made = vr_ar_debris_made;
	made = G->vr_ar_debris_made;
	// float left = VR_ART_Count(c.vr_ar_mask);
	left = qc::VR_ART_Count (E (c)->vr_ar_mask);
	// VR_Corpse_Gib(c, p, p, 100);
	qc::VR_Corpse_Gib (Ent (c), p, p, 100.0f);
	// VR_ART_Check(vr_ar_debris_made == made + left && left == 7 && c.vr_ar_mask == 0,
	t1 = left == 7.0f;
	t0 = ((G->vr_ar_debris_made == (made + left)) && t1) && E (c)->vr_ar_mask == 0.0f;
	// sprintf("the headless corpse gibbed: %g plates shed (%g left on it, 7)", vr_ar_debris_made - made, left));
	bi::sprintf (qstr::the_headless_corpse_gibbed_g_plates, G->vr_ar_debris_made - made, left);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// made = vr_ar_debris_made;
	made = G->vr_ar_debris_made;
	// left = VR_ART_Count(a.vr_ar_mask);
	left = qc::VR_ART_Count (E (a)->vr_ar_mask);
	// VR_Corpse_Gib(a, p, p, 100);
	qc::VR_Corpse_Gib (Ent (a), p, p, 100.0f);
	// VR_ART_Check(vr_ar_debris_made == made + left && left == 1 && a.vr_ar_mask == 0,
	t1 = left == 1.0f;
	t0 = ((G->vr_ar_debris_made == (made + left)) && t1) && E (a)->vr_ar_mask == 0.0f;
	// sprintf("the corpse gibbed with its head: %g plates shed (%g left on it, 1)", vr_ar_debris_made - made, left));
	bi::sprintf (qstr::the_corpse_gibbed_with_its_head, G->vr_ar_debris_made - made, left);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_ART_Check(VR_AFT_DebrisCount() == vr_ar_debris_made - vr_aft_made0,
	F (OFS_RETURN) = qc::VR_AFT_DebrisCount ();
	t0 = F (OFS_RETURN) == (G->vr_ar_debris_made - G->vr_aft_made0);
	// sprintf("every plate off is debris still there: %g of %g", VR_AFT_DebrisCount(), vr_ar_debris_made - vr_aft_made0));
	F (OFS_RETURN) = qc::VR_AFT_DebrisCount ();
	t1 = G->vr_ar_debris_made - G->vr_aft_made0;
	bi::sprintf (qstr::every_plate_off_is_debris_still, F (OFS_RETURN), t1);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// entity h = find(world, classname, "vr_ar_debris");
	h = bi::find (G->world, fld::classname, qstr::vr_ar_debris).ofs ();
	// VR_ART_Check(h != world && !(h.flags & FL_FORCEGRABBABLE) && !(h.flags & FL_ITEM) && h.solid == SOLID_NOT_BUT_TOUCHABLE &&
	t0 = h != G->world.ofs ();
	if (QI (t0))
	{
		t1 = !(float)((int)E (h)->flags & (int)G->FL_FORCEGRABBABLE_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !(float)((int)E (h)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (h)->solid == G->AID_LAVA_NAILS_;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// h.handtouch == VR_Carry_Handtouch && h.carry_use == SUB_Null && !VR_Carry_IsCollectable(h, TRUE) && h.size != '0 0 0',
		t1 = E (h)->handtouch == G->VR_Carry_Handtouch;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (h)->carry_use == G->SUB_Null;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !qc::VR_Carry_IsCollectable (Ent (h), G->TRUE_);
	}
	t0 = (t0 && t1) && qvne (E (h)->size, glm::vec3 (0.0f, 0.0f, 0.0f));
	// sprintf("debris: taken by a hand (solid %g, size %v), not force-grabbable (flags %g), nothing to wear or put away", h.solid, h.size, h.flags));
	bi::sprintf (qstr::debris_taken_by_a_hand_solid, E (h)->solid, E (h)->size, E (h)->flags);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// h.wait = time - 0.5;
	Ent (h).set (&qfields::wait, G->time - 0.5f);
	// h.alpha = 0.5;
	Ent (h).set (&qfields::alpha, 0.5f);
	// h.nextthink = time + 0.05;
	t1 = QF (QCPP_ADDRESS (h, fld::nextthink, 321662));
	QCPP_STOREP (QI (t1), QI (G->time + 0.0500000007f));
	// float g0 = vr_ar_debris_grabs;
	g0 = G->vr_ar_debris_grabs;
	// oldself = self;
	oldself = G->self.ofs ();
	// self = p;
	G->self = p;
	// VR_Carry_Start(p, cVR_MainHand, h);
	qc::VR_Carry_Start (p, G->TRUE_, Ent (h));
	// VR_ART_Check(vr_ar_debris_grabs == g0 + 1 && h.alpha == 1 && h.wait == 0 && h.nextthink >= time + VR_AgArmor_DebrisTime() - 0.01,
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
		F (OFS_RETURN) = qc::VR_AgArmor_DebrisTime ();
		t1 = t1 >= ((G->time + F (OFS_RETURN)) - 0.00999999978f);
	}
	t0 = t0 && t1;
	// sprintf("debris taken mid-fade: alpha %g, its fade in %.2f s (its whole %g again)", h.alpha, h.nextthink - time, VR_AgArmor_DebrisTime()));
	t1 = E (h)->nextthink - G->time;
	F (OFS_RETURN) = qc::VR_AgArmor_DebrisTime ();
	bi::sprintf (qstr::debris_taken_mid_fade_alpha_g, E (h)->alpha, t1, F (OFS_RETURN));
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// entity fade = h;
	fade = h;
	// self = fade;
	G->self = Ent (fade);
	// fade.nextthink = time;
	Ent (fade).set (&qfields::nextthink, G->time);
	// VR_AgArmor_DebrisFade();
	qc::VR_AgArmor_DebrisFade (game::self ());
	// VR_ART_Check(fade.classname == "vr_ar_debris" && fade.alpha == 1 && fade.nextthink >= time + VR_AgArmor_DebrisTime() - 0.01,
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
	// "debris held when its time is up: kept, its fade put off again");
	qc::VR_ART_Check (float (t0 && t1), qstr::debris_held_when_its_time_is);
	// self = p;
	G->self = p;
	// VR_Carry_Release(cVR_MainHand, fade);
	qc::VR_Carry_Release (G->TRUE_, Ent (fade));
	// self = oldself;
	G->self = Ent (oldself);
	// VR_ART_Check(fade.classname == "vr_ar_debris" && fade.carry_player == world, "debris let go: still there");
	t0 = QCPP_SEQ (E (fade)->classname, qstr::vr_ar_debris);
	if (QI (t0))
	{
		t1 = E (fade)->carry_player == G->world;
	}
	qc::VR_ART_Check (float (t0 && t1), qstr::debris_let_go_still_there);
	// VR_AgArmor_Give(d, 1, 1023);
	qc::VR_AgArmor_Give (Ent (d), 1.0f, 1023.0f);
	// at = limbpiece(d, 0, 10);
	at = bi::limbpiece (Ent (d), 0.0f, 10.0f);
	// s0 = vr_ar_fx_sparks;
	s0 = G->vr_ar_fx_sparks;
	// b0 = vr_ar_fx_bled;
	b0 = G->vr_ar_fx_bled;
	// oldself = self;
	oldself = G->self.ofs ();
	// self = p;
	G->self = p;
	// dir = normalize(at - (p.origin + p.view_ofs));
	dir = qbi::normalize (at - (E (p)->origin + E (p)->view_ofs));
	// PositionalDamage(d, at, dir);
	qc::PositionalDamage (game::self (), Ent (d), at, dir);
	// ClearMultiDamage();
	qc::ClearMultiDamage ();
	// trace_ent = d;
	G->trace_ent = Ent (d);
	// trace_endpos = at;
	G->trace_endpos = at;
	// trace_plane_normal = dir * -1;
	G->trace_plane_normal = dir * -1.0f;
	// TraceAttack(10, dir);
	qc::TraceAttack (10.0f, dir);
	// ApplyMultiDamage();
	qc::ApplyMultiDamage ();
	// VR_ART_Check(vr_ar_fx_sparks == s0 + 1 && vr_ar_fx_bled == b0 + 1,
	t0 = G->vr_ar_fx_sparks == (s0 + 1.0f) && G->vr_ar_fx_bled == (b0 + 1.0f);
	// sprintf("a shot of 10 on a green cuirass: sparks (%g) and blood (%g: 7 got through)", vr_ar_fx_sparks - s0, vr_ar_fx_bled - b0));
	bi::sprintf (qstr::a_shot_of_10_on_a, G->vr_ar_fx_sparks - s0, G->vr_ar_fx_bled - b0);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_AgArmor_Give(d, 3, 1023);
	qc::VR_AgArmor_Give (Ent (d), 3.0f, 1023.0f);
	// s0 = vr_ar_fx_sparks;
	s0 = G->vr_ar_fx_sparks;
	// b0 = vr_ar_fx_bled;
	b0 = G->vr_ar_fx_bled;
	// PositionalDamage(d, at, dir);
	qc::PositionalDamage (game::self (), Ent (d), at, dir);
	// ClearMultiDamage();
	qc::ClearMultiDamage ();
	// trace_ent = d;
	G->trace_ent = Ent (d);
	// trace_endpos = at;
	G->trace_endpos = at;
	// trace_plane_normal = dir * -1;
	G->trace_plane_normal = dir * -1.0f;
	// float hd = d.health;
	hd = E (d)->health;
	// TraceAttack(4, dir);
	qc::TraceAttack (4.0f, dir);
	// ApplyMultiDamage();
	qc::ApplyMultiDamage ();
	// self = oldself;
	G->self = Ent (oldself);
	// VR_ART_Check(vr_ar_fx_sparks == s0 + 1 && vr_ar_fx_bled == b0 && d.health == hd,
	t1 = G->vr_ar_fx_bled == b0;
	t0 = ((G->vr_ar_fx_sparks == (s0 + 1.0f)) && t1) && E (d)->health == hd;
	// sprintf("a pellet of 4 on a red cuirass: sparks (%g), no blood (%g), no damage (%g)", vr_ar_fx_sparks - s0, vr_ar_fx_bled - b0, hd - d.health));
	bi::sprintf (qstr::a_pellet_of_4_on_a, G->vr_ar_fx_sparks - s0, G->vr_ar_fx_bled - b0, hd - E (d)->health);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// s0 = vr_ar_fx_sparks;
	s0 = G->vr_ar_fx_sparks;
	// b0 = vr_blood_sent;
	b0 = G->vr_blood_sent;
	// VR_HitBlood(d, at, dir * -200, 4);
	qc::VR_HitBlood (Ent (d), at, dir * -200.0f, 4.0f);
	// VR_ART_Check(vr_ar_fx_sparks == s0 + 1 && vr_blood_sent == b0,
	t0 = (G->vr_ar_fx_sparks == (s0 + 1.0f)) && (G->vr_blood_sent == b0);
	// sprintf("a blow of 4 on a red cuirass: sparks (%g), no blood (%g)", vr_ar_fx_sparks - s0, vr_blood_sent - b0));
	bi::sprintf (qstr::a_blow_of_4_on_a, G->vr_ar_fx_sparks - s0, G->vr_blood_sent - b0);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// d.vr_ar_type = 0;
	Ent (d).set (&qfields::vr_ar_type, 0.0f);
	// d.vr_ar_mask = 0;
	Ent (d).set (&qfields::vr_ar_mask, 0.0f);
	// s0 = vr_ar_fx_sparks;
	s0 = G->vr_ar_fx_sparks;
	// float bl = VR_AgArmor_HitFx(d, at, dir * -1, 10);
	bl = qc::VR_AgArmor_HitFx (Ent (d), at, dir * -1.0f, 10.0f);
	// VR_ART_Check(bl == 1 && vr_ar_fx_sparks == s0, sprintf("no armour: all blood (%g), no sparks", bl));
	t0 = (bl == 1.0f) && (G->vr_ar_fx_sparks == s0);
	bi::sprintf (qstr::no_armour_all_blood_g_no, bl);
	qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
	// };
}

// vr_agarmor_fx_test.qc:277
void VR_AgArmor_FxTestEnd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_FxTestEnd);
	// remove(vr_aft_b);
	bi::remove (G->vr_aft_b);
	// remove(vr_aft_d);
	bi::remove (G->vr_aft_d);
	// cvar_set("vr_agarmor_rule", ftos(vr_aft_rule));
	bi::cvar_set (qstr::vr_agarmor_rule, Str (QI (bi::ftos (G->vr_aft_rule).bits ())));
	// cvar_set("vr_agarmor_helmet_head", ftos(vr_aft_helm));
	bi::cvar_set (qstr::vr_agarmor_helmet_head, Str (QI (bi::ftos (G->vr_aft_helm).bits ())));
	// cvar_set("vr_agarmor_block_cuts", ftos(vr_aft_cuts));
	bi::cvar_set (qstr::vr_agarmor_block_cuts, Str (QI (bi::ftos (G->vr_aft_cuts).bits ())));
	// cvar_set("vr_agarmor_debris_time", ftos(vr_aft_dtime));
	bi::cvar_set (qstr::vr_agarmor_debris_time, Str (QI (bi::ftos (G->vr_aft_dtime).bits ())));
	// vr_aft_busy = 0;
	G->vr_aft_busy = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_agarmor_fx_test.qc:290
void VR_AgArmor_FxTestFrame (float start)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AgArmor_FxTestFrame);
	float t1 = F (77505); // (read before written on a path: the VM's slot)
	float dead, ready, t0;
	int p, b;
	glm::vec3 v0;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(start)
	if (start != 0.0f)
	{
		// VR_Test_BeginFlags("agarmor fx test", VR_TEST_LOUD); // (its lines printed without developer 1)
		qc::VR_Test_BeginFlags (qstr::agarmor_fx_test, G->TRUE_);
		// vr_aft_rule = cvar_hget(cvarh_vr_agarmor_rule);
		G->vr_aft_rule = qbi::cvar_hget (G->cvarh_vr_agarmor_rule);
		// vr_aft_helm = cvar_hget(cvarh_vr_agarmor_helmet_head);
		G->vr_aft_helm = qbi::cvar_hget (G->cvarh_vr_agarmor_helmet_head);
		// vr_aft_cuts = cvar_hget(cvarh_vr_agarmor_block_cuts);
		G->vr_aft_cuts = qbi::cvar_hget (G->cvarh_vr_agarmor_block_cuts);
		// vr_aft_dtime = cvar_hget(cvarh_vr_agarmor_debris_time);
		G->vr_aft_dtime = qbi::cvar_hget (G->cvarh_vr_agarmor_debris_time);
		// cvar_set("vr_agarmor_rule", "0");
		bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
		// cvar_set("vr_agarmor_helmet_head", "1");
		bi::cvar_set (qstr::vr_agarmor_helmet_head, qstr::n1);
		// cvar_set("vr_agarmor_block_cuts", "1");
		bi::cvar_set (qstr::vr_agarmor_block_cuts, qstr::n1);
		// cvar_set("vr_agarmor_debris_time", "30");
		bi::cvar_set (qstr::vr_agarmor_debris_time, qstr::n30);
		// vr_aft_made0 = vr_ar_debris_made;
		G->vr_aft_made0 = G->vr_ar_debris_made;
		// vr_aft_a = VR_ART_SpawnKind(p, -60, 0, 120);
		G->vr_aft_a = qc::VR_ART_SpawnKind (Ent (p), -60.0f, 0.0f, 120.0f);
		// vr_aft_b = VR_ART_SpawnKind(p, -20, 0, 120);
		G->vr_aft_b = qc::VR_ART_SpawnKind (Ent (p), -20.0f, 0.0f, 120.0f);
		// vr_aft_c = VR_ART_SpawnKind(p, 20, 0, 120);
		G->vr_aft_c = qc::VR_ART_SpawnKind (Ent (p), 20.0f, 0.0f, 120.0f);
		// vr_aft_d = VR_ART_SpawnKind(p, 60, 0, 120);
		G->vr_aft_d = qc::VR_ART_SpawnKind (Ent (p), 60.0f, 0.0f, 120.0f);
		// vr_aft_busy = 1;
		G->vr_aft_busy = 1.0f;
		// vr_aft_until = time + 5;
		G->vr_aft_until = G->time + 5.0f;
		// return; // (they start next frame: killed and knocked down then)
		return;
	}
	// if(vr_aft_busy == 1)
	if (G->vr_aft_busy == 1.0f)
	{
		// vr_aft_a.health = 1;
		G->vr_aft_a.set (&qfields::health, 1.0f);
		// vr_aft_c.health = 1;
		G->vr_aft_c.set (&qfields::health, 1.0f);
		// T_Damage(vr_aft_a, p, p, 5);
		qc::T_Damage (G->vr_aft_a, Ent (p), Ent (p), 5.0f);
		// T_Damage(vr_aft_c, p, p, 5);
		qc::T_Damage (G->vr_aft_c, Ent (p), Ent (p), 5.0f);
		// if(!canragdoll(vr_aft_b) || !VR_Knockdown_MakeRoom(vr_aft_b))
		t0 = !bi::canragdoll (G->vr_aft_b);
		if (!QI (t0))
		{
			t1 = !qc::VR_Knockdown_MakeRoom (G->vr_aft_b);
		}
		if (t0 || t1)
		{
			// VR_ART_Check(FALSE, "B can be knocked down");
			qc::VR_ART_Check (G->cVR_OffHand, qstr::b_can_be_knocked_down);
		}
		// vr_aft_b.velocity = normalize(vr_aft_b.origin - p.origin) * 220 + '0 0 120';
		v0 = qbi::normalize (E (G->vr_aft_b)->origin - E (p)->origin) * 220.0f;
		G->vr_aft_b.set (&qfields::velocity, v0 + glm::vec3 (0.0f, 0.0f, 120.0f));
		// VR_Knockdown_Start(vr_aft_b)));
		F (OFS_RETURN) = qc::VR_Knockdown_Start (G->vr_aft_b);
		bi::dprint (bi::sprintf (qstr::agarmor_fx_test_killed_a_health,
		                         E (G->vr_aft_a)->health,
		                         E (G->vr_aft_c)->health,
		                         F (OFS_RETURN)));
		// vr_aft_busy = 2;
		G->vr_aft_busy = 2.0f;
		// return;
		return;
	}
	// if(vr_aft_busy == 3)
	if (G->vr_aft_busy == 3.0f)
	{
		// entity b = vr_aft_b;
		b = G->vr_aft_b.ofs ();
		// float dead = isragdoll(b) && (b.vr_corpse == 2 || b.vr_corpse_dying);
		t0 = bi::isragdoll (Ent (b));
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (E (b)->vr_corpse == 2.0f) || E (b)->vr_corpse_dying;
		}
		dead = t0 && t1;
		// if(!dead && time < vr_aft_until)
		if ((!dead) && (G->time < G->vr_aft_until))
		{
			// return;
			return;
		}
		// VR_AFT_HitUntilCut(b, vr_aft_pb, 12);
		qc::VR_AFT_HitUntilCut (Ent (b), G->vr_aft_pb, 12.0f);
		// VR_ART_Check(dead && vr_aft_cut > 0, sprintf("the active ragdoll dead (%g): its limb (plate broken) off at hit %g", dead, vr_aft_cut));
		t0 = dead && (G->vr_aft_cut > 0.0f);
		bi::sprintf (qstr::the_active_ragdoll_dead_g_its, dead, G->vr_aft_cut);
		qc::VR_ART_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AgArmor_FxTestEnd();
		qc::VR_AgArmor_FxTestEnd ();
		// return;
		return;
	}
	// float ready = isragdoll(vr_aft_a) && (vr_aft_a.vr_corpse == 2 || vr_aft_a.vr_corpse_dying) && isragdoll(vr_aft_c) && (vr_aft_c.vr_corpse == 2 || vr_aft_c.vr_cor
	t0 = bi::isragdoll (G->vr_aft_a);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (E (G->vr_aft_a)->vr_corpse == 2.0f) || E (G->vr_aft_a)->vr_corpse_dying;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		bi::isragdoll (G->vr_aft_c);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		t1 = (E (G->vr_aft_c)->vr_corpse == 2.0f) || E (G->vr_aft_c)->vr_corpse_dying;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		bi::isragdoll (G->vr_aft_b);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		// vr_aft_b.health > 0;
		t1 = E (G->vr_aft_b)->health > 0.0f;
	}
	ready = t0 && t1;
	// if(!ready && time < vr_aft_until)
	if ((!ready) && (G->time < G->vr_aft_until))
	{
		// return;
		return;
	}
	// if(!ready)
	if (!QI (ready))
	{
		// VR_ART_Check(FALSE, sprintf("timed out: the ragdolls (A %g corpse %g, B %g health %g, C %g corpse %g)", isragdoll(vr_aft_a),
		// vr_aft_a.vr_corpse, isragdoll(vr_aft_b), vr_aft_b.health, isragdoll(vr_aft_c), vr_aft_c.vr_corpse));
		t0 = bi::isragdoll (G->vr_aft_a);
		t1 = bi::isragdoll (G->vr_aft_b);
		bi::isragdoll (G->vr_aft_c);
		bi::sprintf (qstr::timed_out_the_ragdolls_a_g,
		             t0,
		             E (G->vr_aft_a)->vr_corpse,
		             t1,
		             E (G->vr_aft_b)->health,
		             F (OFS_RETURN),
		             E (G->vr_aft_c)->vr_corpse);
		qc::VR_ART_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_AgArmor_FxTestEnd();
		qc::VR_AgArmor_FxTestEnd ();
		// return;
		return;
	}
	// VR_AFT_Run(p);
	qc::VR_AFT_Run (Ent (p));
	// vr_aft_busy = 3;
	G->vr_aft_busy = 3.0f;
	// vr_aft_until = time + 5;
	G->vr_aft_until = G->time + 5.0f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AFT_HitUntilCut ()
{
	float* const qg = qcvm->globals;
	qc::VR_AFT_HitUntilCut (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AFT_DebrisCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AFT_DebrisCount ();
}
void VR_AFT_LimbPiece ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AFT_LimbPiece (Ent (I (OFS_PARM0)));
}
void VR_AFT_PiecesAt ()
{
	float* const qg = qcvm->globals;
	qc::VR_AFT_PiecesAt (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AFT_RightLegWear ()
{
	float* const qg = qcvm->globals;
	qc::VR_AFT_RightLegWear (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AFT_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_AFT_Run (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AgArmor_FxTestEnd ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_FxTestEnd ();
	QCPP_DONEG ();
}
void VR_AgArmor_FxTestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AgArmor_FxTestFrame (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
