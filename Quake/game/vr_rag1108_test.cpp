// vr_rag1108_test.cpp -- the game code of QuakeC's vr_rag1108_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_melee.h"
#include "gview/vr_rag1108_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_armedkinds.h"
#include "decls/vr_armedgrunt.h"
#include "../vr/cvars/vr_cvars_adgun.hpp"
#include "../vr/cvars/vr_cvars_worn.hpp"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_R18_Left = 20850;
constexpr int VR_R18_Tank = 20851;
constexpr int VR_R18_RemoveBegin = 20852;
constexpr int VR_R18_RemoveFrame = 20853;
constexpr int VR_R18_TankBegin = 20854;
constexpr int VR_R18_TankCheck = 20855;
constexpr int VR_R18_TankFrame = 20856;
constexpr int VR_R18_Corpse = 20857;
constexpr int VR_R18_Hit = 20858;
constexpr int VR_R18_GibBegin = 20859;
constexpr int VR_R18_GibFrame = 20860;
constexpr int VR_R18_Shove = 20861;
constexpr int VR_R18_ShoveBegin = 20862;
constexpr int VR_R18_ShoveFrame = 20863;
constexpr int VR_Rag1108_TestFrame = 20864;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_balance_step {63761}; // "a balance step"
constexpr game::StrImm a_death_knight_s_flamethrower {72603}; // "a death knight's flamethrower"
constexpr game::StrImm a_fresh_one_a_hit_of {72612}; // "a fresh one, a hit of %.1f: whole"
constexpr game::StrImm a_grunt_s_flamethrower {72601}; // "a grunt's flamethrower"
constexpr game::StrImm a_grunt_s_poison_sprayer {72605}; // "a grunt's poison sprayer"
constexpr game::StrImm a_hit_of_1f_past_the {72613}; // "a hit of %.1f (past the overkill): gibbed"
constexpr game::StrImm a_hit_of_1f_under_the {72610}; // "a hit of %.1f (under the per-hit least) on it worn out: w..."
constexpr game::StrImm a_knight_s_flamethrower {72602}; // "a knight's flamethrower"
constexpr game::StrImm a_one_hand_shove_late_in {72619}; // "a one-hand shove late in its rise lands (%s)"
constexpr game::StrImm a_raw_remove_its_pack_weapon {72591}; // "a raw remove: its pack, weapon and tank gone by themselve..."
constexpr game::StrImm a_shove_on_one_rising_through {72621}; // "a shove on one rising through its get-up's frames: down a..."
constexpr game::StrImm a_solid_hit_of_1f_on {72611}; // "a solid hit of %.1f on it worn out: gibbed"
constexpr game::StrImm a_two_hand_shove_early_in {72618}; // "a two-hand shove early in its rise: back down (how %g, kn..."
constexpr game::StrImm an_enforcer_s_flamethrower {72604}; // "an enforcer's flamethrower"
constexpr game::StrImm back_down {72620}; // "back down"
constexpr game::StrImm blasts_of_1f_gib_it_as {72614}; // "blasts of %.1f gib it as its pool runs out (%g blasts)"
constexpr game::StrImm it_got_up_before_the_shove {72617}; // "it got up before the shove"
constexpr game::StrImm knocked_down {58549}; // "knocked down"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n24_small_hits_1f_each_wear {72609}; // "24 small hits (%.1f each) wear its pool out (%.1f) but ne..."
constexpr game::StrImm n35 {72607}; // "35"
constexpr game::StrImm n50 {63538}; // "50"
constexpr game::StrImm no_pack_torn_off_as_the {72594}; // "no pack torn off as the edicts were made again (rips %g -..."
constexpr game::StrImm no_worn_pack_left_without_a {72595}; // "no worn pack left without a wearer (%g)"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm rag1108gib {72606}; // "rag1108gib"
constexpr game::StrImm rag1108rm {72587}; // "rag1108rm"
constexpr game::StrImm rag1108shove {72615}; // "rag1108shove"
constexpr game::StrImm rag1108tank {72597}; // "rag1108tank"
constexpr game::StrImm s_s_tank_is_to_its {72599}; // "%s's tank is to its right (%.1f units)"
constexpr game::StrImm s_s_tank_s_middle_is {72600}; // "%s's tank's middle is off its pack's box (%.1f units)"
constexpr game::StrImm s_wears_a_tank {72598}; // "%s wears a tank"
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm the_scene_s_cleanup_takes_a {72592}; // "the scene's cleanup takes a dead wearer's pack with it"
constexpr game::StrImm the_toolgun_s_remover_takes_the {72589}; // "the toolgun's remover takes the pack, weapon and tank wit..."
constexpr game::StrImm timed_out_in_state_g_knockdown {72616}; // "timed out in state %g (knockdown %g, rise %g, ragdoll %g,..."
constexpr game::StrImm timed_out_waiting_for_the_corpses {72608}; // "timed out waiting for the corpses (%s health %g corpse %g..."
constexpr game::StrImm timed_out_waiting_for_the_dead {72590}; // "timed out waiting for the dead one's pack"
constexpr game::StrImm timed_out_waiting_for_the_packs {72588}; // "timed out waiting for the packs and tanks (a %g, b %g, c %g)"
constexpr game::StrImm vr_ag_weapon {54163}; // "vr_ag_weapon"
constexpr game::StrImm vr_corpse_gib_hit_min {51749}; // "vr_corpse_gib_hit_min"
constexpr game::StrImm vr_corpse_gib_overkill {51750}; // "vr_corpse_gib_overkill"
constexpr game::StrImm vr_fueltank_worn {55117}; // "vr_fueltank_worn"
constexpr game::StrImm vr_r18_filler {72593}; // "vr_r18_filler"
constexpr game::StrImm vr_r18_gone {72596}; // "vr_r18_gone"
constexpr game::StrImm vr_rag1108_test {52841}; // "vr_rag1108_test"
constexpr game::StrImm vr_ragdoll_active_getup {52846}; // "vr_ragdoll_active_getup"
constexpr game::StrImm vr_wornpack {58772}; // "vr_wornpack"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;

// (enftank) The tank case's last step: the grunt's and the enforcer's tanks where they were (to the wearer's right,
// along its facing), before the enforcer's own side is moved; the side it had (put back after).
struct TankShift
{
	float gruntRight {0.f}, gruntAhead {0.f}, enfRight {0.f}, enfAhead {0.f}, side {0.f};
};
TankShift tankShift;

// (ogresaw) Case 6's: where the ogre's (0) and the grunt's (1) packs and tanks were before the ogre's fit is moved.
struct FitShift
{
	glm::vec3 pack[2] {}, tank[2] {};
	float packX {0.f}, tankSide {0.f}, scale {0.f}, size {0.f};
};
FitShift fitShift;
} // namespace

namespace qc
{

// (enftank) The tank `t` on `g`: how far to its right (`ahead` set to how far along its facing), C++ only.
float VR_R18_TankRight (Ent g_, Ent t, float& ahead)
{
	QCPP_VM ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	ahead = qdot (E (t)->origin - E (g_)->origin, G->v_forward);
	return qdot (E (t)->origin - E (g_)->origin, G->v_right);
}

// (ogresaw) Case 6: an armed ogre and a grunt with flamethrowers, their backs to you. The ogre's pack and tank lie on its
// back; its own pack fit and tank cvars move and size its own and leave the grunt's.
void VR_R18_OgreFitBegin (Ent p)
{
	QCPP_VM ();
	qc::VR_Test_Begin (Str::engine ("ogrefit"));
	G->vr_r18_a = qc::VR_WPT_SpawnKind (p, armed::ogre, 26.0f, -40.0f, 150.0f, G->TRUE_);
	G->vr_r18_b = qc::VR_WPT_SpawnKind (p, G->cVR_OffHand, 26.0f, 40.0f, 150.0f, G->TRUE_);
	G->vr_r18_state = 50.0f;
	G->vr_r18_frames = 0.0f;
}

static void ogreFitSet (const char* name, float value)
{
	bi::cvar_set (Str::engine (name), Str (QI (bi::ftos (value).bits ())));
}

void VR_R18_OgreFitFrame (Ent)
{
	QCPP_VM ();
	G->vr_r18_frames = G->vr_r18_frames + 1.0f;
	const Ent who[2] = {G->vr_r18_a, G->vr_r18_b};
	Ent tank[2] {}, pack[2] {};
	bool all = true;
	for (int i = 0; i < 2; i++)
	{
		tank[i] = qc::VR_R18_Tank (who[i]);
		pack[i] = E (who[i])->vr_wp_pack;
		all = all && tank[i].bits () && pack[i].bits () && !E (pack[i])->vr_wp_baked;
	}
	if (!all && G->vr_r18_frames <= 144.0f)
	{
		return;
	}
	if (!all)
	{
		qc::VR_Test_Check (G->cVR_OffHand, Str::engine ("the ogre and the grunt wear a pack and a tank"));
		qc::VR_Test_Verdict ();
		G->vr_r18_state = 0.0f;
		return;
	}
	if (G->vr_r18_frames < 36.0f && G->vr_r18_state == 50.0f)
	{
		return; // (their packs placed on their drawn backs)
	}
	if (G->vr_r18_state == 50.0f)
	{
		const Ent g_ = who[0], t = tank[0], pk = pack[0];
		// Its back's surface (the plane through its two anchors): how far from it the pack's box is at its own middle's
		// height, and the tank's front.
		const glm::vec3 lo = (qc::modelvertex (g_, E (t)->vr_tw_lo.x) + qc::modelvertex (g_, E (t)->vr_tw_lo.y)) * 0.5f;
		const glm::vec3 hi = (qc::modelvertex (g_, E (t)->vr_tw_hi.x) + qc::modelvertex (g_, E (t)->vr_tw_hi.y)) * 0.5f;
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		const glm::vec3 fw = G->v_forward, rt = G->v_right, up = qbi::normalize (hi - lo);
		const glm::vec3 f = qbi::normalize (fw - up * qdot (fw, up));
		const float packHalf = bi::modelbounds (pk, 1.0f).z * 0.5f * E (pk)->vr_wp_size;
		const glm::vec3 at = lo + up * (qdot (E (pk)->origin - lo, up) + packHalf);
		const float gap = bi::ragdollbone (g_, at, G->QVR_WORNPACK_AT_);
		const float out = bi::ragdollbone (g_, at - f * 6.0f, G->QVR_WORNPACK_AT_);
		const float front = qdot (lo - E (t)->origin, f) - E (t)->maxs.x;
		const float right = qdot (E (t)->origin - lo, rt);
		const float off = bi::ragdollbone (g_, E (t)->origin, G->QVR_WORNPACK_AT_);
		qc::VR_Test_Check (gap >= 0.0f && gap <= 1.5f && out == 0.0f,
		                   bi::sprintf (Str::engine ("the ogre's pack lies on its back (%.1f units off it; %.1f from 6 units behind it)"),
		                                gap,
		                                out));
		qc::VR_Test_Check (front > -3.0f && front < 1.5f && right > 3.0f && off >= 1.0f,
		                   bi::sprintf (Str::engine ("its tank lies on its back beside the pack (front %.1f off, %.1f right, %.1f off the pack)"),
		                                front,
		                                right,
		                                off));
		fitShift.packX = qvr::vr_worn_backpack_ogre_x.value;
		fitShift.tankSide = qvr::vr_adgun_tank_worn_ogre_side.value;
		fitShift.scale = qvr::vr_worn_backpack_ogre_scale.value;
		fitShift.size = E (pk)->vr_wp_size;
		for (int i = 0; i < 2; i++)
		{
			fitShift.pack[i] = E (pack[i])->origin - E (who[i])->origin;
			fitShift.tank[i] = E (tank[i])->origin - E (who[i])->origin;
		}
		ogreFitSet ("vr_worn_backpack_ogre_x", fitShift.packX - 3.0f);
		ogreFitSet ("vr_adgun_tank_worn_ogre_side", fitShift.tankSide + 4.0f);
		G->vr_r18_state = 51.0f;
		G->vr_r18_frames = 0.0f;
		return;
	}
	if (G->vr_r18_state == 51.0f && G->vr_r18_frames >= 4.0f)
	{
		float moved[4];
		for (int i = 0; i < 2; i++)
		{
			moved[i] = qbi::vlen (E (pack[i])->origin - E (who[i])->origin - fitShift.pack[i]);
			moved[2 + i] = qbi::vlen (E (tank[i])->origin - E (who[i])->origin - fitShift.tank[i]);
		}
		qc::VR_Test_Check (moved[0] > 2.5f && moved[0] < 3.5f && moved[1] < 0.5f,
		                   bi::sprintf (Str::engine ("Ogres: Pack Fit out by 3: its pack moves %.2f, the grunt's %.2f"),
		                                moved[0],
		                                moved[1]));
		qc::VR_Test_Check (moved[2] > 3.5f && moved[2] < 4.5f && moved[3] < 0.5f,
		                   bi::sprintf (Str::engine ("Ogres: Fuel Tank right by 4: its tank moves %.2f, the grunt's %.2f"),
		                                moved[2],
		                                moved[3]));
		ogreFitSet ("vr_worn_backpack_ogre_x", fitShift.packX);
		ogreFitSet ("vr_adgun_tank_worn_ogre_side", fitShift.tankSide);
		ogreFitSet ("vr_worn_backpack_ogre_scale", fitShift.scale + 0.2f);
		G->vr_r18_state = 52.0f;
		G->vr_r18_frames = 0.0f;
		return;
	}
	if (G->vr_r18_state == 52.0f && G->vr_r18_frames >= 12.0f)
	{
		const float grown = E (pack[0])->vr_wp_size - fitShift.size;
		qc::VR_Test_Check (grown > 0.19f && grown < 0.21f,
		                   bi::sprintf (Str::engine ("Ogres: Size up by 0.2: its pack's by %.2f"), grown));
		ogreFitSet ("vr_worn_backpack_ogre_scale", fitShift.scale);
		qc::VR_Test_Verdict ();
		G->vr_r18_state = 0.0f;
	}
}

// vr_rag1108_test.qc:27
float VR_R18_Left (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_R18_Left);
	float n;
	int k, w, t;
	// float n = 0;
	n = 0.0f;
	// for(entity k = find(world, classname, "vr_wornpack"); k; k = find(k, classname, "vr_wornpack"))
	k = bi::find (G->world, fld::classname, qstr::vr_wornpack).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!k)
			break;
		// if(k.vr_wp_wearer == g) { n = n | 2; }
		if (E (k)->vr_wp_wearer == g_)
		{
			n = (float)((int)n | (int)2.0f);
		}
		// }
		k = bi::find (Ent (k), fld::classname, qstr::vr_wornpack).ofs ();
	}
	// for(entity w = find(world, classname, "vr_ag_weapon"); w; w = find(w, classname, "vr_ag_weapon"))
	w = bi::find (G->world, fld::classname, qstr::vr_ag_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!w)
			break;
		// if(w.owner == g) { n = n | 4; }
		if (E (w)->owner == g_)
		{
			n = (float)((int)n | (int)4.0f);
		}
		// }
		w = bi::find (Ent (w), fld::classname, qstr::vr_ag_weapon).ofs ();
	}
	// for(entity t = find(world, classname, "vr_fueltank_worn"); t; t = find(t, classname, "vr_fueltank_worn"))
	t = bi::find (G->world, fld::classname, qstr::vr_fueltank_worn).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(t.owner == g) { n = n | 1; }
		if (E (t)->owner == g_)
		{
			n = (float)((int)n | (int)1.0f);
		}
		// }
		t = bi::find (Ent (t), fld::classname, qstr::vr_fueltank_worn).ofs ();
	}
	// return n;
	return n;
}

// vr_rag1108_test.qc:45
Ent VR_R18_Tank (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_R18_Tank);
	int t;
	// for(entity t = find(world, classname, "vr_fueltank_worn"); t; t = find(t, classname, "vr_fueltank_worn"))
	t = bi::find (G->world, fld::classname, qstr::vr_fueltank_worn).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(t.owner == g) { return t; }
		if (E (t)->owner == g_)
		{
			return Ent (t);
		}
		// }
		t = bi::find (Ent (t), fld::classname, qstr::vr_fueltank_worn).ofs ();
	}
	// return world;
	return G->world;
}

// vr_rag1108_test.qc:54
void VR_R18_RemoveBegin (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_R18_RemoveBegin);
	// VR_Test_Begin("rag1108rm");
	qc::VR_Test_Begin (qstr::rag1108rm);
	// vr_r18_a = VR_WPT_SpawnKind(p, VR_AM_GRUNT, WID_ADPYRO, -50, 140, TRUE);
	G->vr_r18_a = qc::VR_WPT_SpawnKind (p, G->cVR_OffHand, 26.0f, -50.0f, 140.0f, G->TRUE_);
	// vr_r18_b = VR_WPT_SpawnKind(p, VR_AM_GRUNT, WID_SHOTGUN, 50, 140, TRUE);
	G->vr_r18_b = qc::VR_WPT_SpawnKind (p, G->cVR_OffHand, 4.0f, 50.0f, 140.0f, G->TRUE_);
	// vr_r18_c = VR_WPT_SpawnKind(p, VR_AM_GRUNT, WID_ADPYRO, 0, 220, TRUE);
	G->vr_r18_c = qc::VR_WPT_SpawnKind (p, G->cVR_OffHand, 26.0f, 0.0f, 220.0f, G->TRUE_);
	// vr_r18_state = 10;
	G->vr_r18_state = 10.0f;
	// vr_r18_frames = 0;
	G->vr_r18_frames = 0.0f;
	// };
}

// vr_rag1108_test.qc:64
void VR_R18_RemoveFrame (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_R18_RemoveFrame);
	float t1 = F (77507); // (read before written on a path: the VM's slot)
	float i, items, t0;
	int body, f, k, f2;
	// vr_r18_frames++;
	G->vr_r18_frames = G->vr_r18_frames + 1.0f;
	// if(vr_r18_state == 10)
	if (G->vr_r18_state == 10.0f)
	{
		// if(VR_R18_Left(vr_r18_a) != 7 || VR_R18_Left(vr_r18_c) != 7 || !(VR_R18_Left(vr_r18_b) & 2))
		t0 = qc::VR_R18_Left (G->vr_r18_a) != 7.0f;
		if (!QI (t0))
		{
			t1 = qc::VR_R18_Left (G->vr_r18_c) != 7.0f;
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = (float)((int)qc::VR_R18_Left (G->vr_r18_b) & (int)2.0f);
			t1 = !t1;
		}
		if (t0 || t1)
		{
			// if(vr_r18_frames > 144)
			if (G->vr_r18_frames > 144.0f)
			{
				// VR_R18_Left(vr_r18_a), VR_R18_Left(vr_r18_b), VR_R18_Left(vr_r18_c)));
				F (OFS_RETURN) = qc::VR_R18_Left (G->vr_r18_a);
				t0 = F (OFS_RETURN);
				F (OFS_RETURN) = qc::VR_R18_Left (G->vr_r18_b);
				t1 = F (OFS_RETURN);
				F (OFS_RETURN) = qc::VR_R18_Left (G->vr_r18_c);
				bi::sprintf (qstr::timed_out_waiting_for_the_packs, t0, t1, F (OFS_RETURN));
				qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
				// VR_Test_Verdict();
				qc::VR_Test_Verdict ();
				// vr_r18_state = 0;
				G->vr_r18_state = 0.0f;
			}
			// return;
			return;
		}
		// vr_r18_rips = vr_wp_rips;
		G->vr_r18_rips = G->vr_wp_rips;
		// VR_Toolgun_Remove(vr_r18_a);
		qc::VR_Toolgun_Remove (G->vr_r18_a);
		// VR_Test_Check(VR_R18_Left(vr_r18_a) == 0, sprintf("the toolgun's remover takes the pack, weapon and tank with it (left %g)",
		t0 = qc::VR_R18_Left (G->vr_r18_a) == 0.0f;
		// VR_R18_Left(vr_r18_a)));
		F (OFS_RETURN) = qc::VR_R18_Left (G->vr_r18_a);
		bi::sprintf (qstr::the_toolgun_s_remover_takes_the, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_r18_b.health = 10;
		G->vr_r18_b.set (&qfields::health, 10.0f);
		// T_Damage(vr_r18_b, p, p, 11); // (dies whole: its pack takeable on its back)
		qc::T_Damage (G->vr_r18_b, p, p, 11.0f);
		// remove(vr_r18_c); // (a raw remove: the pack's and the weapon's own think take them)
		bi::remove (G->vr_r18_c);
		// vr_r18_state = 11;
		G->vr_r18_state = 11.0f;
		// vr_r18_frames = 0;
		G->vr_r18_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_r18_state == 11)
	if (G->vr_r18_state == 11.0f)
	{
		// if(!vr_r18_b.vr_wp_pack || vr_r18_b.vr_wp_pack.vr_wp_state != VR_WP_DEAD)
		t0 = QCPP_ENOT (E (G->vr_r18_b)->vr_wp_pack);
		if (!QI (t0))
		{
			t1 = E (E (G->vr_r18_b)->vr_wp_pack)->vr_wp_state != G->VR_ATT_DAGGER_;
		}
		if (t0 || t1)
		{
			// if(vr_r18_frames > 144)
			if (G->vr_r18_frames > 144.0f)
			{
				// VR_Test_Check(FALSE, "timed out waiting for the dead one's pack");
				qc::VR_Test_Check (G->cVR_OffHand, qstr::timed_out_waiting_for_the_dead);
				// vr_r18_state = 13;
				G->vr_r18_state = 13.0f;
			}
			// return;
			return;
		}
		// VR_Test_Check(VR_R18_Left(vr_r18_c) == 0, sprintf("a raw remove: its pack, weapon and tank gone by themselves (left %g)",
		t0 = qc::VR_R18_Left (G->vr_r18_c) == 0.0f;
		// VR_R18_Left(vr_r18_c)));
		F (OFS_RETURN) = qc::VR_R18_Left (G->vr_r18_c);
		bi::sprintf (qstr::a_raw_remove_its_pack_weapon, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// entity body = vr_r18_b;
		body = G->vr_r18_b.ofs ();
		// VR_Scene_Remove(body); // (vr_scene_clean corpses)
		qc::VR_Scene_Remove (Ent (body));
		// VR_Test_Check(VR_R18_Left(body) == 0, "the scene's cleanup takes a dead wearer's pack with it");
		qc::VR_Test_Check (float (qc::VR_R18_Left (Ent (body)) == 0.0f), qstr::the_scene_s_cleanup_takes_a);
		// vr_r18_state = 12;
		G->vr_r18_state = 12.0f;
		// vr_r18_frames = 0;
		G->vr_r18_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_r18_state == 12)
	if (G->vr_r18_state == 12.0f)
	{
		// if(vr_r18_frames == 72)
		if (G->vr_r18_frames == 72.0f)
		{
			// for(float i = 0; i < 24; i++)
			i = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(i < 24.0f))
					break;
				// entity f = spawn();
				f = bi::spawn ().ofs ();
				// f.classname = "vr_r18_filler";
				Ent (f).set (&qfields::classname, qstr::vr_r18_filler);
				// }
				i = i + 1.0f;
			}
		}
		// if(vr_r18_frames < 108)
		if (G->vr_r18_frames < 108.0f)
		{
			// return;
			return;
		}
		// VR_Test_Check(vr_wp_rips == vr_r18_rips, sprintf("no pack torn off as the edicts were made again (rips %g -> %g)",
		t0 = G->vr_wp_rips == G->vr_r18_rips;
		// vr_r18_rips, vr_wp_rips));
		bi::sprintf (qstr::no_pack_torn_off_as_the, G->vr_r18_rips, G->vr_wp_rips);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// float items = 0;
		items = 0.0f;
		// for(entity k = find(world, classname, "vr_wornpack"); k; k = find(k, classname, "vr_wornpack"))
		k = bi::find (G->world, fld::classname, qstr::vr_wornpack).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!k)
				break;
			// if(!(k.vr_wp_wearer.flags & FL_MONSTER)) // (the map's own armed ones wear theirs)
			if (!QI ((float)((int)E (E (k)->vr_wp_wearer)->flags & (int)G->FL_MONSTER_)))
			{
				// items++;
				items = items + 1.0f;
			}
			// }
			k = bi::find (Ent (k), fld::classname, qstr::vr_wornpack).ofs ();
		}
		// VR_Test_Check(items == 0, sprintf("no worn pack left without a wearer (%g)", items));
		t0 = items == 0.0f;
		bi::sprintf (qstr::no_worn_pack_left_without_a, items);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// for(entity f2 = find(world, classname, "vr_r18_filler"); f2; f2 = find(f2, classname, "vr_r18_filler"))
		f2 = bi::find (G->world, fld::classname, qstr::vr_r18_filler).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!f2)
				break;
			// f2.classname = "vr_r18_gone";
			Ent (f2).set (&qfields::classname, qstr::vr_r18_gone);
			// remove(f2);
			bi::remove (Ent (f2));
			// }
			f2 = bi::find (Ent (f2), fld::classname, qstr::vr_r18_filler).ofs ();
		}
		// vr_r18_state = 13;
		G->vr_r18_state = 13.0f;
	}
	// if(vr_r18_state == 13)
	if (G->vr_r18_state == 13.0f)
	{
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// vr_r18_state = 0;
		G->vr_r18_state = 0.0f;
	}
	// };
}

// vr_rag1108_test.qc:151
void VR_R18_TankBegin (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_R18_TankBegin);
	// VR_Test_Begin("rag1108tank");
	qc::VR_Test_Begin (qstr::rag1108tank);
	// vr_r18_a = VR_WPT_SpawnKind(p, VR_AM_GRUNT, WID_ADPYRO, -100, 150, TRUE);
	G->vr_r18_a = qc::VR_WPT_SpawnKind (p, G->cVR_OffHand, 26.0f, -100.0f, 150.0f, G->TRUE_);
	// vr_r18_b = VR_WPT_SpawnKind(p, VR_AM_KNIGHT, WID_ADPYRO, -50, 150, TRUE);
	G->vr_r18_b = qc::VR_WPT_SpawnKind (p, G->VR_ATT_DAGGER_, 26.0f, -50.0f, 150.0f, G->TRUE_);
	// vr_r18_c = VR_WPT_SpawnKind(p, VR_AM_DKNIGHT, WID_ADPYRO, 0, 150, TRUE);
	G->vr_r18_c = qc::VR_WPT_SpawnKind (p, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 26.0f, 0.0f, 150.0f, G->TRUE_);
	// vr_r18_d = VR_WPT_SpawnKind(p, VR_AM_ENFORCER, WID_ADPYRO, 50, 150, TRUE);
	G->vr_r18_d = qc::VR_WPT_SpawnKind (p, G->TRUE_, 26.0f, 50.0f, 150.0f, G->TRUE_);
	// vr_r18_e = VR_WPT_SpawnKind(p, VR_AM_GRUNT, WID_ADFUMIGATOR, 100, 150, TRUE);
	G->vr_r18_e = qc::VR_WPT_SpawnKind (p, G->cVR_OffHand, 27.0f, 100.0f, 150.0f, G->TRUE_);
	// vr_r18_state = 20;
	G->vr_r18_state = 20.0f;
	// vr_r18_frames = 0;
	G->vr_r18_frames = 0.0f;
	// };
}

// vr_rag1108_test.qc:164
void VR_R18_TankCheck (Ent g_, Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_R18_TankCheck);
	float right, off, t0;
	int t1 = I (87690); // (read before written on a path: the VM's slot)
	int t;
	// entity t = VR_R18_Tank(g);
	t = qc::VR_R18_Tank (g_).ofs ();
	// if(!t)
	if (!t)
	{
		// VR_Test_Check(FALSE, sprintf("%s wears a tank", what));
		bi::sprintf (qstr::s_wears_a_tank, what);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// return;
		return;
	}
	// makevectors([0, g.angles_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	// float right = (t.origin - g.origin) * v_right;
	right = qdot (E (t)->origin - E (g_)->origin, G->v_right);
	// VR_Test_Check(right > 3, sprintf("%s's tank is to its right (%.1f units)", what, right));
	t0 = right > 3.0f;
	bi::sprintf (qstr::s_s_tank_is_to_its, what, right);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// if(g.vr_wp_pack && !g.vr_wp_pack.vr_wp_baked)
	t0 = E (g_)->vr_wp_pack.bits ();
	if (QI (t0))
	{
		t1 = QI (!E (E (g_)->vr_wp_pack)->vr_wp_baked);
	}
	if (t0 && QF (t1))
	{
		// float off = ragdollbone(g, t.origin, QVR_WORNPACK_AT);
		off = bi::ragdollbone (g_, E (t)->origin, G->QVR_WORNPACK_AT_);
		// VR_Test_Check(off >= 1, sprintf("%s's tank's middle is off its pack's box (%.1f units)", what, off));
		t0 = off >= 1.0f;
		bi::sprintf (qstr::s_s_tank_s_middle_is, what, off);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (g_ == G->vr_r18_d) // (enftank: the enforcer's on its pack's back, wholly out of it: its front face too)
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
			off = bi::ragdollbone (g_, E (t)->origin + G->v_forward * E (t)->maxs.x, G->QVR_WORNPACK_AT_);
			qc::VR_Test_Check (off >= 0.25f,
			                   bi::sprintf (Str::engine ("%s's tank is wholly out of its pack (its front %.1f units off)"),
			                                what,
			                                off));
		}
	}
	// };
}

// vr_rag1108_test.qc:182
void VR_R18_TankFrame (Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_R18_TankFrame);
	float all, t0;
	// vr_r18_frames++;
	G->vr_r18_frames = G->vr_r18_frames + 1.0f;
	// if(vr_r18_state == 20)
	if (G->vr_r18_state == 20.0f)
	{
		// float all = (VR_R18_Tank(vr_r18_a) && VR_R18_Tank(vr_r18_b) && VR_R18_Tank(vr_r18_c) && VR_R18_Tank(vr_r18_d) &&
		t0 = qc::VR_R18_Tank (G->vr_r18_a).bits ();
		if (QI (t0))
		{
			I (OFS_RETURN) = qc::VR_R18_Tank (G->vr_r18_b).ofs ();
		}
		t0 = t0 && F (OFS_RETURN);
		if (QI (t0))
		{
			I (OFS_RETURN) = qc::VR_R18_Tank (G->vr_r18_c).ofs ();
		}
		t0 = t0 && F (OFS_RETURN);
		if (QI (t0))
		{
			I (OFS_RETURN) = qc::VR_R18_Tank (G->vr_r18_d).ofs ();
		}
		t0 = t0 && F (OFS_RETURN);
		if (QI (t0))
		{
			// VR_R18_Tank(vr_r18_e));
			I (OFS_RETURN) = qc::VR_R18_Tank (G->vr_r18_e).ofs ();
		}
		all = t0 && F (OFS_RETURN);
		// if(!all && vr_r18_frames <= 144)
		if ((!all) && (G->vr_r18_frames <= 144.0f))
		{
			// return;
			return;
		}
		// if(vr_r18_frames < 36)
		if (G->vr_r18_frames < 36.0f)
		{
			// return; // (their packs placed on their drawn backs)
			return;
		}
		// VR_R18_TankCheck(vr_r18_a, "a grunt's flamethrower");
		qc::VR_R18_TankCheck (G->vr_r18_a, qstr::a_grunt_s_flamethrower);
		// VR_R18_TankCheck(vr_r18_b, "a knight's flamethrower");
		qc::VR_R18_TankCheck (G->vr_r18_b, qstr::a_knight_s_flamethrower);
		// VR_R18_TankCheck(vr_r18_c, "a death knight's flamethrower");
		qc::VR_R18_TankCheck (G->vr_r18_c, qstr::a_death_knight_s_flamethrower);
		// VR_R18_TankCheck(vr_r18_d, "an enforcer's flamethrower");
		qc::VR_R18_TankCheck (G->vr_r18_d, qstr::an_enforcer_s_flamethrower);
		// VR_R18_TankCheck(vr_r18_e, "a grunt's poison sprayer");
		qc::VR_R18_TankCheck (G->vr_r18_e, qstr::a_grunt_s_poison_sprayer);
		// localcmd("screenshot\n");
		bi::localcmd (qstr::screenshot_nl);
		// vr_r18_state = 21;
		G->vr_r18_state = 21.0f;
		// vr_r18_frames = 0;
		G->vr_r18_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_r18_state == 21 && vr_r18_frames >= 4) // (the screenshot taken)
	if ((G->vr_r18_state == 21.0f) && (G->vr_r18_frames >= 4.0f))
	{
		// (enftank) The enforcer's own tank side moved 4 units: its tank follows, the grunt's stays.
		const Ent a = G->vr_r18_a, d = G->vr_r18_d, ta = qc::VR_R18_Tank (a), td = qc::VR_R18_Tank (d);
		if (ta.bits () && td.bits ())
		{
			tankShift.gruntRight = qc::VR_R18_TankRight (a, ta, tankShift.gruntAhead);
			tankShift.enfRight = qc::VR_R18_TankRight (d, td, tankShift.enfAhead);
			tankShift.side = qbi::cvar_hget (G->cvarh_vr_adgun_tank_worn_enforcer_side);
			bi::cvar_set (Str::engine ("vr_adgun_tank_worn_enforcer_side"),
			              Str (QI (bi::ftos (tankShift.side + 4.0f).bits ())));
			G->vr_r18_state = 22.0f;
			G->vr_r18_frames = 0.0f;
			return;
		}
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// vr_r18_state = 0;
		G->vr_r18_state = 0.0f;
	}
	if ((G->vr_r18_state == 22.0f) && (G->vr_r18_frames >= 3.0f))
	{
		const Ent a = G->vr_r18_a, d = G->vr_r18_d, ta = qc::VR_R18_Tank (a), td = qc::VR_R18_Tank (d);
		float gAhead = 0.0f, eAhead = 0.0f;
		const float gRight = ta.bits () ? qc::VR_R18_TankRight (a, ta, gAhead) : -100.0f;
		const float eRight = td.bits () ? qc::VR_R18_TankRight (d, td, eAhead) : -100.0f;
		bi::cvar_set (Str::engine ("vr_adgun_tank_worn_enforcer_side"), Str (QI (bi::ftos (tankShift.side).bits ())));
		const float eMoved = eRight - tankShift.enfRight;
		qc::VR_Test_Check (eMoved > 3.5f && eMoved < 4.5f && qbi::fabs (eAhead - tankShift.enfAhead) < 0.5f,
		                   bi::sprintf (Str::engine ("the enforcer's tank side moved 4: its tank moves %.2f to its right, %.2f along"),
		                                eMoved,
		                                eAhead - tankShift.enfAhead));
		const float gMoved = qbi::fabs (gRight - tankShift.gruntRight) + qbi::fabs (gAhead - tankShift.gruntAhead);
		qc::VR_Test_Check (gMoved < 0.5f,
		                   bi::sprintf (Str::engine ("... the grunt's tank stays (moved %.3f; right %.1f)"), gMoved, gRight));
		qc::VR_Test_Verdict ();
		G->vr_r18_state = 0.0f;
	}
	// };
}

// vr_rag1108_test.qc:215
Ent VR_R18_Corpse (Ent p, float side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_R18_Corpse);
	// return VR_WPT_SpawnKind(p, VR_AM_GRUNT, -1, side, 120, FALSE); // (killed whole once it has started: VR_R18_GibFrame)
	return qc::VR_WPT_SpawnKind (p, G->cVR_OffHand, -1.0f, side, 120.0f, G->cVR_OffHand);
}

// vr_rag1108_test.qc:221
void VR_R18_Hit (Ent p, Ent g_, float d, float blast)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_R18_Hit);
	float ternary;
	// VR_Hit_BeginAs(blast ? QVR_HITKIND_SPLASH : QVR_HITKIND_SHOT, FALSE);
	if (blast != 0.0f)
	{
		ternary = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	else
	{
		ternary = G->AID_LAVA_NAILS_;
	}
	qc::VR_Hit_BeginAs (ternary, G->cVR_OffHand);
	// T_Damage(g, p, p, d);
	qc::T_Damage (g_, p, p, d);
	// VR_Hit_End();
	qc::VR_Hit_End ();
	// };
}

// vr_rag1108_test.qc:228
void VR_R18_GibBegin (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_R18_GibBegin);
	// VR_Test_Begin("rag1108gib");
	qc::VR_Test_Begin (qstr::rag1108gib);
	// cvar_set("vr_corpse_gib_overkill", "50");
	bi::cvar_set (qstr::vr_corpse_gib_overkill, qstr::n50);
	// cvar_set("vr_corpse_gib_hit_min", "35");
	bi::cvar_set (qstr::vr_corpse_gib_hit_min, qstr::n35);
	// vr_r18_a = VR_R18_Corpse(p, -60);
	G->vr_r18_a = qc::VR_R18_Corpse (p, -60.0f);
	// vr_r18_b = VR_R18_Corpse(p, 0);
	G->vr_r18_b = qc::VR_R18_Corpse (p, 0.0f);
	// vr_r18_c = VR_R18_Corpse(p, 60);
	G->vr_r18_c = qc::VR_R18_Corpse (p, 60.0f);
	// vr_r18_state = 30;
	G->vr_r18_state = 30.0f;
	// vr_r18_frames = 0;
	G->vr_r18_frames = 0.0f;
	// };
}

// vr_rag1108_test.qc:240
void VR_R18_GibFrame (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_R18_GibFrame);
	float k, ready, gibbed, i, blasts, t0, t1;
	int g_, ternary, ternary_77503;
	// vr_r18_frames++;
	G->vr_r18_frames = G->vr_r18_frames + 1.0f;
	// if(vr_r18_frames == 5)
	if (G->vr_r18_frames == 5.0f)
	{
		// for(float k = 0; k < 3; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < 3.0f))
				break;
			// entity g = k == 0 ? vr_r18_a : (k == 1 ? vr_r18_b : vr_r18_c);
			if (k == 0.0f)
			{
				ternary = G->vr_r18_a.ofs ();
			}
			else
			{
				if (k == 1.0f)
				{
					ternary_77503 = G->vr_r18_b.ofs ();
				}
				else
				{
					ternary_77503 = G->vr_r18_c.ofs ();
				}
				ternary = ternary_77503;
			}
			g_ = ternary;
			// g.health = 10;
			Ent (g_).set (&qfields::health, 10.0f);
			// T_Damage(g, p, p, 11); // (dies whole)
			qc::T_Damage (Ent (g_), p, p, 11.0f);
			// }
			k = k + 1.0f;
		}
	}
	// float ready = ((vr_r18_a.vr_corpse == 2 || vr_r18_a.vr_corpse_dying) && (vr_r18_b.vr_corpse == 2 || vr_r18_b.vr_corpse_dying) &&
	t1 = E (G->vr_r18_a)->vr_corpse_dying;
	t0 = (E (G->vr_r18_a)->vr_corpse == 2.0f) || t1;
	if (QI (t0))
	{
		t1 = (E (G->vr_r18_b)->vr_corpse == 2.0f) || E (G->vr_r18_b)->vr_corpse_dying;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (vr_r18_c.vr_corpse == 2 || vr_r18_c.vr_corpse_dying));
		t1 = (E (G->vr_r18_c)->vr_corpse == 2.0f) || E (G->vr_r18_c)->vr_corpse_dying;
	}
	ready = t0 && t1;
	// if(!ready)
	if (!QI (ready))
	{
		// if(vr_r18_frames > 720)
		if (G->vr_r18_frames > 720.0f)
		{
			// vr_r18_a.classname, vr_r18_a.health, vr_r18_a.vr_corpse, vr_r18_a.vr_corpse_dying, isragdoll(vr_r18_a)));
			bi::isragdoll (G->vr_r18_a);
			bi::sprintf (qstr::timed_out_waiting_for_the_corpses,
			             E (G->vr_r18_a)->classname.bits (),
			             E (G->vr_r18_a)->health,
			             E (G->vr_r18_a)->vr_corpse,
			             E (G->vr_r18_a)->vr_corpse_dying,
			             F (OFS_RETURN));
			qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
			// VR_Test_Verdict();
			qc::VR_Test_Verdict ();
			// vr_r18_state = 0;
			G->vr_r18_state = 0.0f;
		}
		// return;
		return;
	}
	// float gibbed = FALSE;
	gibbed = 0.0f;
	// for(float i = 0; i < 24 && !gibbed; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		t1 = !gibbed;
		if (!((i < 24.0f) && t1))
			break;
		// VR_R18_Hit(p, vr_r18_a, 10, FALSE);
		qc::VR_R18_Hit (p, G->vr_r18_a, 10.0f, G->cVR_OffHand);
		// gibbed = vr_corpse_last_gibbed;
		gibbed = G->vr_corpse_last_gibbed;
		// }
		i = i + 1.0f;
	}
	// VR_Test_Check(!gibbed && vr_r18_a.vr_corpse_hp <= 0, sprintf("24 small hits (%.1f each) wear its pool out (%.1f) but never gib it",
	t0 = !gibbed;
	if (QI (t0))
	{
		t1 = E (G->vr_r18_a)->vr_corpse_hp <= 0.0f;
	}
	t0 = t0 && t1;
	// vr_corpse_last_hit, vr_r18_a.vr_corpse_hp));
	bi::sprintf (qstr::n24_small_hits_1f_each_wear, G->vr_corpse_last_hit, E (G->vr_r18_a)->vr_corpse_hp);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_R18_Hit(p, vr_r18_a, 30, FALSE);
	qc::VR_R18_Hit (p, G->vr_r18_a, 30.0f, G->cVR_OffHand);
	// VR_Test_Check(!vr_corpse_last_gibbed, sprintf("a hit of %.1f (under the per-hit least) on it worn out: whole", vr_corpse_last_hit));
	t0 = !G->vr_corpse_last_gibbed;
	bi::sprintf (qstr::a_hit_of_1f_under_the, G->vr_corpse_last_hit);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_R18_Hit(p, vr_r18_a, 42, FALSE);
	qc::VR_R18_Hit (p, G->vr_r18_a, 42.0f, G->cVR_OffHand);
	// VR_Test_Check(vr_corpse_last_gibbed, sprintf("a solid hit of %.1f on it worn out: gibbed", vr_corpse_last_hit));
	bi::sprintf (qstr::a_solid_hit_of_1f_on, G->vr_corpse_last_hit);
	qc::VR_Test_Check (G->vr_corpse_last_gibbed, Str (QI (F (OFS_RETURN))));
	// VR_R18_Hit(p, vr_r18_b, 45, FALSE);
	qc::VR_R18_Hit (p, G->vr_r18_b, 45.0f, G->cVR_OffHand);
	// VR_Test_Check(!vr_corpse_last_gibbed, sprintf("a fresh one, a hit of %.1f: whole", vr_corpse_last_hit));
	t0 = !G->vr_corpse_last_gibbed;
	bi::sprintf (qstr::a_fresh_one_a_hit_of, G->vr_corpse_last_hit);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_R18_Hit(p, vr_r18_b, 60, FALSE);
	qc::VR_R18_Hit (p, G->vr_r18_b, 60.0f, G->cVR_OffHand);
	// VR_Test_Check(vr_corpse_last_gibbed, sprintf("a hit of %.1f (past the overkill): gibbed", vr_corpse_last_hit));
	bi::sprintf (qstr::a_hit_of_1f_past_the, G->vr_corpse_last_hit);
	qc::VR_Test_Check (G->vr_corpse_last_gibbed, Str (QI (F (OFS_RETURN))));
	// float blasts = 0;
	blasts = 0.0f;
	// gibbed = FALSE;
	gibbed = G->cVR_OffHand;
	// while(!gibbed && blasts < 12)
	for (;;)
	{
		frame.loop ();
		if (!((!gibbed) && (blasts < 12.0f)))
			break;
		// VR_R18_Hit(p, vr_r18_c, 30, TRUE);
		qc::VR_R18_Hit (p, G->vr_r18_c, 30.0f, G->TRUE_);
		// blasts++;
		blasts = blasts + 1.0f;
		// gibbed = vr_corpse_last_gibbed;
		gibbed = G->vr_corpse_last_gibbed;
	}
	// }
	// VR_Test_Check(gibbed && blasts > 1, sprintf("blasts of %.1f gib it as its pool runs out (%g blasts)", vr_corpse_last_hit, blasts));
	t0 = gibbed && (blasts > 1.0f);
	bi::sprintf (qstr::blasts_of_1f_gib_it_as, G->vr_corpse_last_hit, blasts);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// vr_r18_state = 0;
	G->vr_r18_state = 0.0f;
	// };
}

// vr_rag1108_test.qc:298
void VR_R18_Shove (Ent p, Ent g_, float hand, float push)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_R18_Shove);
	// makevectors([0, p.angles_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// entity oldSelf = self;
	// self = p;
	const SelfScope selfScope (p);
	// VR_Bash_Hit(g, g.origin + '0 0 16', v_forward, QVR_HITKIND_SHOVE, hand, 0, push);
	qc::VR_Bash_Hit (g_,
	                 E (g_)->origin + glm::vec3 (0.0f, 0.0f, 16.0f),
	                 G->v_forward,
	                 G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
	                 hand,
	                 0.0f,
	                 push);
	// self = oldSelf;
	// };
}

// vr_rag1108_test.qc:307
void VR_R18_ShoveBegin (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_R18_ShoveBegin);
	// VR_Test_Begin("rag1108shove");
	qc::VR_Test_Begin (qstr::rag1108shove);
	// vr_r18_old = cvar_hget(cvarh_vr_ragdoll_active_getup);
	G->vr_r18_old = qbi::cvar_hget (G->cvarh_vr_ragdoll_active_getup);
	// cvar_set("vr_ragdoll_active_getup", "1");
	bi::cvar_set (qstr::vr_ragdoll_active_getup, qstr::n1);
	// vr_r18_a = VR_WPT_SpawnKind(p, VR_AM_GRUNT, WID_SHOTGUN, 0, 110, FALSE);
	G->vr_r18_a = qc::VR_WPT_SpawnKind (p, G->cVR_OffHand, 4.0f, 0.0f, 110.0f, G->cVR_OffHand);
	// vr_r18_state = 40;
	G->vr_r18_state = 40.0f;
	// vr_r18_frames = 0;
	G->vr_r18_frames = 0.0f;
	// vr_r18_n = vr_kd_getup_shoves;
	G->vr_r18_n = G->vr_kd_getup_shoves;
	// };
}

// vr_rag1108_test.qc:318
void VR_R18_ShoveFrame (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_R18_ShoveFrame);
	float ternary_77503, before, ternary_77505, ternary_77506, t0, t1;
	int g_, tb, ternary, ternary_77507;
	// vr_r18_frames++;
	G->vr_r18_frames = G->vr_r18_frames + 1.0f;
	// entity g = vr_r18_a;
	g_ = G->vr_r18_a.ofs ();
	// if(vr_r18_frames > 1440)
	if (G->vr_r18_frames > 1440.0f)
	{
		// entity tb = vr_r18_state >= 45 ? vr_r18_b : vr_r18_a;
		if (G->vr_r18_state >= 45.0f)
		{
			ternary = G->vr_r18_b.ofs ();
		}
		else
		{
			ternary = G->vr_r18_a.ofs ();
		}
		tb = ternary;
		// vr_r18_state, tb.vr_knockdown, tb.vr_kd_rise, isragdoll(tb), tb.health, tb.vr_kd_until, time));
		bi::isragdoll (Ent (tb));
		bi::sprintf (qstr::timed_out_in_state_g_knockdown,
		             G->vr_r18_state,
		             E (tb)->vr_knockdown,
		             E (tb)->vr_kd_rise,
		             F (OFS_RETURN),
		             E (tb)->health,
		             E (tb)->vr_kd_until,
		             G->time);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// vr_r18_state = 49;
		G->vr_r18_state = 49.0f;
	}
	// if(vr_r18_state == 40 && vr_r18_frames >= 3)
	if ((G->vr_r18_state == 40.0f) && (G->vr_r18_frames >= 3.0f))
	{
		// VR_Test_Check(VR_Knockdown_Start(g), "knocked down");
		qc::VR_Test_Check (qc::VR_Knockdown_Start (Ent (g_)), qstr::knocked_down);
		// g.vr_kd_until = time + 0.5;
		Ent (g_).set (&qfields::vr_kd_until, G->time + 0.5f);
		// vr_r18_state = 41;
		G->vr_r18_state = 41.0f;
		// vr_r18_frames = 0;
		G->vr_r18_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_r18_state == 41 || vr_r18_state == 43)
	t1 = G->vr_r18_state == 43.0f;
	if ((G->vr_r18_state == 41.0f) || t1)
	{
		// if(g.vr_knockdown != 1 || !g.vr_kd_rise)
		t0 = E (g_)->vr_knockdown != 1.0f;
		if (!QI (t0))
		{
			t1 = !E (g_)->vr_kd_rise;
		}
		if (t0 || t1)
		{
			// vr_r18_n = 0;
			G->vr_r18_n = 0.0f;
			// if(g.vr_knockdown == 0 && g.vr_kd_rise == 0 && vr_r18_frames > 360)
			t0 = E (g_)->vr_knockdown == 0.0f;
			if (QI (t0))
			{
				t1 = E (g_)->vr_kd_rise == 0.0f;
			}
			t0 = t0 && t1;
			if (t0 && (G->vr_r18_frames > 360.0f))
			{
				// VR_Test_Check(FALSE, "it got up before the shove");
				qc::VR_Test_Check (G->cVR_OffHand, qstr::it_got_up_before_the_shove);
				// vr_r18_state = 49;
				G->vr_r18_state = 49.0f;
			}
			// return;
			return;
		}
		// vr_r18_n++;
		G->vr_r18_n = G->vr_r18_n + 1.0f;
		// if(vr_r18_n < (vr_r18_state == 41 ? 24 : vr_r18_late))
		if (G->vr_r18_state == 41.0f)
		{
			ternary_77503 = 24.0f;
		}
		else
		{
			ternary_77503 = G->vr_r18_late;
		}
		if (G->vr_r18_n < ternary_77503)
		{
			// return;
			return;
		}
		// float before = vr_kd_getup_shoves;
		before = G->vr_kd_getup_shoves;
		// VR_R18_Shove(p, g, vr_r18_state == 41 ? -1 : 0, vr_r18_state == 41 ? 1 : 0.7);
		if (G->vr_r18_state == 41.0f)
		{
			ternary_77505 = -1.0f;
		}
		else
		{
			ternary_77505 = 0.0f;
		}
		if (G->vr_r18_state == 41.0f)
		{
			ternary_77506 = 1.0f;
		}
		else
		{
			ternary_77506 = 0.699999988f;
		}
		qc::VR_R18_Shove (p, Ent (g_), ternary_77505, ternary_77506);
		// if(vr_r18_state == 41)
		if (G->vr_r18_state == 41.0f)
		{
			// VR_Test_Check(vr_kd_getup_shoves == before + 1 && vr_kd_getup_shove_how == 1 && g.vr_knockdown == 1 && !g.vr_kd_rise,
			t1 = G->vr_kd_getup_shove_how == 1.0f;
			t0 = (G->vr_kd_getup_shoves == (before + 1.0f)) && t1;
			if (QI (t0))
			{
				t1 = E (g_)->vr_knockdown == 1.0f;
			}
			t0 = (t0 && t1) && !E (g_)->vr_kd_rise;
			// g.vr_knockdown, g.vr_kd_rise));
			bi::sprintf (qstr::a_two_hand_shove_early_in, G->vr_kd_getup_shove_how, E (g_)->vr_knockdown, E (g_)->vr_kd_rise);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// g.vr_kd_until = time + 0.5;
			Ent (g_).set (&qfields::vr_kd_until, G->time + 0.5f);
			// vr_r18_state = 43;
			G->vr_r18_state = 43.0f;
			// else
			// VR_Test_Check(vr_kd_getup_shoves == before + 1 && (vr_kd_getup_shove_how == 1 || vr_kd_getup_shove_how == 2),
		}
		else
		{
			t0 = G->vr_kd_getup_shoves == (before + 1.0f) &&
			     ((G->vr_kd_getup_shove_how == 1.0f) || (G->vr_kd_getup_shove_how == 2.0f));
			// sprintf("a one-hand shove late in its rise lands (%s)", vr_kd_getup_shove_how == 2 ? "a balance step" : "back down"));
			if (G->vr_kd_getup_shove_how == 2.0f)
			{
				ternary_77507 = qstr::a_balance_step.id ();
			}
			else
			{
				ternary_77507 = qstr::back_down.id ();
			}
			bi::sprintf (qstr::a_one_hand_shove_late_in, ternary_77507);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// vr_r18_state = 44;
			G->vr_r18_state = 44.0f;
			// vr_r18_frames = 0;
		}
		G->vr_r18_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_r18_state == 44)
	if (G->vr_r18_state == 44.0f)
	{
		// cvar_set("vr_ragdoll_active_getup", "0");
		bi::cvar_set (qstr::vr_ragdoll_active_getup, qstr::n0);
		// vr_r18_b = VR_WPT_SpawnKind(p, VR_AM_GRUNT, WID_SHOTGUN, 60, 110, FALSE);
		G->vr_r18_b = qc::VR_WPT_SpawnKind (p, G->cVR_OffHand, 4.0f, 60.0f, 110.0f, G->cVR_OffHand);
		// vr_r18_state = 45;
		G->vr_r18_state = 45.0f;
		// vr_r18_frames = 0;
		G->vr_r18_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_r18_state == 45 && vr_r18_frames >= 3)
	t1 = G->vr_r18_frames >= 3.0f;
	if ((G->vr_r18_state == 45.0f) && t1)
	{
		// VR_Knockdown_Start(vr_r18_b);
		qc::VR_Knockdown_Start (G->vr_r18_b);
		// vr_r18_b.vr_kd_until = time + 0.5;
		G->vr_r18_b.set (&qfields::vr_kd_until, G->time + 0.5f);
		// vr_r18_state = 46;
		G->vr_r18_state = 46.0f;
		// return;
		return;
	}
	// if(vr_r18_state == 46)
	if (G->vr_r18_state == 46.0f)
	{
		// if(vr_r18_b.vr_knockdown != 2)
		if (E (G->vr_r18_b)->vr_knockdown != 2.0f)
		{
			// return;
			return;
		}
		// VR_R18_Shove(p, vr_r18_b, -1, 1);
		qc::VR_R18_Shove (p, G->vr_r18_b, -1.0f, 1.0f);
		// VR_Test_Check(vr_kd_getup_shove_how == 3 && vr_r18_b.vr_knockdown == 1 && isragdoll(vr_r18_b),
		t0 = G->vr_kd_getup_shove_how == 3.0f && E (G->vr_r18_b)->vr_knockdown == 1.0f;
		if (QI (t0))
		{
			bi::isragdoll (G->vr_r18_b);
		}
		t0 = t0 && F (OFS_RETURN);
		// vr_r18_b.vr_knockdown));
		bi::sprintf (qstr::a_shove_on_one_rising_through, G->vr_kd_getup_shove_how, E (G->vr_r18_b)->vr_knockdown);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_r18_state = 49;
		G->vr_r18_state = 49.0f;
	}
	// if(vr_r18_state == 49)
	if (G->vr_r18_state == 49.0f)
	{
		// cvar_set("vr_ragdoll_active_getup", ftos(vr_r18_old));
		bi::cvar_set (qstr::vr_ragdoll_active_getup, Str (QI (bi::ftos (G->vr_r18_old).bits ())));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// vr_r18_state = 0;
		G->vr_r18_state = 0.0f;
	}
	// };
}

// vr_rag1108_test.qc:410
void VR_Rag1108_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Rag1108_TestFrame);
	float request;
	int p;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(!p)
	if (!p)
	{
		// return;
		return;
	}
	// if(vr_r18_state == 0)
	if (G->vr_r18_state == 0.0f)
	{
		// float request = cvar_hget(cvarh_vr_rag1108_test);
		request = qbi::cvar_hget (G->cvarh_vr_rag1108_test);
		// if(!request)
		if (!QI (request))
		{
			// return;
			return;
		}
		// cvar_set("vr_rag1108_test", "0");
		bi::cvar_set (qstr::vr_rag1108_test, qstr::n0);
		// if(request == 1)
		if (request == 1.0f)
		{
			// VR_R18_RemoveBegin(p);
			qc::VR_R18_RemoveBegin (Ent (p));
		}
		// if(request == 2)
		if (request == 2.0f)
		{
			// VR_R18_TankBegin(p);
			qc::VR_R18_TankBegin (Ent (p));
		}
		// if(request == 6)
		if (request == 6.0f)
		{
			qc::VR_R18_OgreFitBegin (Ent (p));
		}
		// if(request == 3)
		if (request == 3.0f)
		{
			// VR_R18_GibBegin(p);
			qc::VR_R18_GibBegin (Ent (p));
		}
		// if(request == 4)
		if (request == 4.0f)
		{
			// vr_r18_late = 60;
			G->vr_r18_late = 60.0f;
			// VR_R18_ShoveBegin(p);
			qc::VR_R18_ShoveBegin (Ent (p));
		}
		// if(request == 5)
		if (request == 5.0f)
		{
			// vr_r18_late = 130; // (nearly up: its balance step)
			G->vr_r18_late = 130.0f;
			// VR_R18_ShoveBegin(p);
			qc::VR_R18_ShoveBegin (Ent (p));
		}
		// return;
		return;
	}
	// if(vr_r18_state >= 10 && vr_r18_state < 20)
	if ((G->vr_r18_state >= 10.0f) && (G->vr_r18_state < 20.0f))
	{
		// VR_R18_RemoveFrame(p);
		qc::VR_R18_RemoveFrame (Ent (p));
		// };
		return;
	}
	// else if(vr_r18_state >= 20 && vr_r18_state < 30)
	if ((G->vr_r18_state >= 20.0f) && (G->vr_r18_state < 30.0f))
	{
		// VR_R18_TankFrame(p);
		qc::VR_R18_TankFrame (Ent (p));
		// };
		return;
	}
	if (G->vr_r18_state >= 50.0f)
	{
		qc::VR_R18_OgreFitFrame (Ent (p));
		return;
	}
	// else if(vr_r18_state >= 30 && vr_r18_state < 40)
	if ((G->vr_r18_state >= 30.0f) && (G->vr_r18_state < 40.0f))
	{
		// VR_R18_GibFrame(p);
		qc::VR_R18_GibFrame (Ent (p));
		// };
		return;
	}
	// else if(vr_r18_state >= 40 && vr_r18_state < 50)
	if ((G->vr_r18_state >= 40.0f) && (G->vr_r18_state < 50.0f))
	{
		// VR_R18_ShoveFrame(p);
		qc::VR_R18_ShoveFrame (Ent (p));
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_R18_Left ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_R18_Left (Ent (I (OFS_PARM0)));
}
void VR_R18_Tank ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_R18_Tank (Ent (I (OFS_PARM0))).ofs ();
}
void VR_R18_RemoveBegin ()
{
	float* const qg = qcvm->globals;
	qc::VR_R18_RemoveBegin (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_R18_RemoveFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_R18_RemoveFrame (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_R18_TankBegin ()
{
	float* const qg = qcvm->globals;
	qc::VR_R18_TankBegin (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_R18_TankCheck ()
{
	float* const qg = qcvm->globals;
	qc::VR_R18_TankCheck (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_R18_TankFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_R18_TankFrame (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_R18_Corpse ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_R18_Corpse (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void VR_R18_Hit ()
{
	float* const qg = qcvm->globals;
	qc::VR_R18_Hit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_R18_GibBegin ()
{
	float* const qg = qcvm->globals;
	qc::VR_R18_GibBegin (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_R18_GibFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_R18_GibFrame (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_R18_Shove ()
{
	float* const qg = qcvm->globals;
	qc::VR_R18_Shove (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_R18_ShoveBegin ()
{
	float* const qg = qcvm->globals;
	qc::VR_R18_ShoveBegin (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_R18_ShoveFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_R18_ShoveFrame (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Rag1108_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Rag1108_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
