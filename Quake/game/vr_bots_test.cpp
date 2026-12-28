// vr_bots_test.cpp -- the game code of QuakeC's vr_bots_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/vr_armedgrunt.h"
#include "decls/weapons.h"
#include "gview/vr_bots_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "vr/vr_weapon_ids.h"
#include "vr/vr_agpose_shared.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int attack_finished = 475;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_BT_End = 20406;
constexpr int VR_BT_Place = 20407;
constexpr int VR_BT_Find = 20408;
constexpr int VR_BT_Hold = 20409;
constexpr int VR_BT_Shot = 20410;
constexpr int VR_BT_Arm = 20411;
constexpr int VR_BT_Skill = 20412;
constexpr int VR_BT_Weapons = 20413;
constexpr int VR_BT_Windup = 20414;
constexpr int VR_BT_Run = 20415;
constexpr int VR_BotsTest_Frame = 20416;
constexpr int VR_STT7_BotGoal = 20417;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_free_place_for_the_swinger {72144}; // "a free place for the swinger 36 units from the other bot ..."
constexpr game::StrImm a_human_s_living_bots_s {72150}; // "a human (%s), living bots (%s, %s) and room for them (%.0..."
constexpr game::StrImm a_nail_pistol_and_nails_the {72140}; // "a nail pistol and nails: the nail pistol (%s)"
constexpr game::StrImm a_revolver_it_took_its_clip {72141}; // "a revolver it took (its clip loaded), %s: %g slugs in %.2..."
constexpr game::StrImm a_skill_0_bot_its_guard {72149}; // "a skill 0 bot (its guard up 0.3 s after it sees the blow)..."
constexpr game::StrImm dmtest {72053}; // "dmtest"
constexpr game::StrImm dmtest_skill_1_s_blow_windup {72146}; // "dmtest: skill 1's blow, windup %s: lands %.3f s after its..."
constexpr game::StrImm dmtest_table_skill_g_aim_error {72132}; // "dmtest: table: skill %g, aim error %s, reaction %s: first..."
constexpr game::StrImm in_its_main_hand_no_shells {72142}; // "in its main hand, no shells of its own"
constexpr game::StrImm in_its_off_hand_beside_its {72143}; // "in its off hand beside its shotgun"
constexpr game::StrImm its_ai_fires_the_revolver_at {72138}; // "its AI fires the revolver at the human: %g slugs in %.2f ..."
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n100 {61166}; // "100"
constexpr game::StrImm no_shells_its_revolver_empty_its {72139}; // "no shells, its revolver empty: its melee weapon (%s)"
constexpr game::StrImm only_a_revolver_and_shells_of {72137}; // "only a revolver and shells of its own: it draws the revol..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm skill_0_hits_the_strafing_human {72134}; // "skill 0 hits the strafing human less than dead on (%.0f%%..."
constexpr game::StrImm skill_0_s_first_shot_after {72133}; // "skill 0's first shot after its reaction (%.2f s; dead on ..."
constexpr game::StrImm skill_1_hits_him_less_than {72135}; // "skill 1 hits him less than dead on (%.0f%%, %.0f%%)"
constexpr game::StrImm skill_1_s_blow_lands_3f {72147}; // "skill 1's blow lands %.3f s after its swing's start, held..."
constexpr game::StrImm skill_3_sharper_than_skill_0 {72136}; // "skill 3 sharper than skill 0 (hits %.0f%% and %.0f%%, fir..."
constexpr game::StrImm vr_bot_aim_error {51620}; // "vr_bot_aim_error"
constexpr game::StrImm vr_bot_parry_chance {51627}; // "vr_bot_parry_chance"
constexpr game::StrImm vr_bot_reaction {51628}; // "vr_bot_reaction"
constexpr game::StrImm vr_bot_swing_windup {51629}; // "vr_bot_swing_windup"
constexpr game::StrImm vr_bot_swing_windup_0_the {72148}; // "vr_bot_swing_windup 0: the old swing, its blow lands %.3f..."
constexpr game::StrImm vr_dm_test {51903}; // "vr_dm_test"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_bots_test.qc:40
void VR_BT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_End);
	bi::cvar_set (qstr::vr_bot_aim_error, Str (QI (bi::ftos (G->vr_bt_aim).bits ())));
	bi::cvar_set (qstr::vr_bot_reaction, Str (QI (bi::ftos (G->vr_bt_react).bits ())));
	bi::cvar_set (qstr::vr_bot_swing_windup, Str (QI (bi::ftos (G->vr_bt_wind).bits ())));
	bi::cvar_set (qstr::vr_bot_parry_chance, Str (QI (bi::ftos (G->vr_bt_pch).bits ())));
	if (G->vr_dmt_bot)
	{
		G->vr_dmt_bot.set (&qfields::b_skill, G->vr_bt_skill);
		G->vr_dmt_bot.set (&qfields::takedamage, qk::DAMAGE_AIM);
	}
	if (G->vr_dmt_human)
	{
		G->vr_dmt_human.set (&qfields::health, 100.0f);
	}
	qc::VR_Test_Verdict ();
	bi::cvar_set (qstr::vr_dm_test, qstr::n0);
	G->vr_bt_on = 0.0f;
	G->vr_bt_s = -1.0f;
}

// vr_bots_test.qc:63
float VR_BT_Place (float d, float side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_Place);
	int h = G->vr_dmt_human.ofs ();
	float k = 0.0f;
	while (frame.turn () && (k < 8.0f))
	{
		bi::makevectors ((E (h)->angles.y + (k * 45.0f)) * glm::vec3 (0.0f, 1.0f, 0.0f));
		glm::vec3 p = E (h)->origin + (G->v_forward * d);
		bi::tracebox (E (h)->origin, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX, p, 1.0f, Ent (h));
		float ok = (G->trace_fraction == 1.0f) && (!G->trace_startsolid);
		float s = -1.0f;
		while (frame.turn () && (s <= 1.0f) && ok)
		{
			bi::tracebox (E (h)->origin,
			              qk::VEC_HULL_MIN,
			              qk::VEC_HULL_MAX,
			              E (h)->origin + (G->v_right * (side * s)),
			              1.0f,
			              Ent (h));
			ok = (G->trace_fraction == 1.0f) && (!G->trace_startsolid);
			bi::traceline (p + glm::vec3 (0.0f, 0.0f, 22.0f), E (h)->origin + (G->v_right * (side * s)), 1.0f, Ent (h));
			ok = ok && (G->trace_fraction == 1.0f);
			s = s + 2.0f;
		}
		if (ok != 0.0f)
		{
			G->vr_bt_spot = p;
			G->vr_bt_base = E (h)->origin;
			G->vr_bt_right = G->v_right;
			G->vr_bt_side = side;
			return 1.0f;
		}
		k = k + 1.0f;
	}
	return 0.0f;
}

// vr_bots_test.qc:92
float VR_BT_Find (float two)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_Find);
	G->vr_dmt_human = G->world;
	G->vr_dmt_bot2 = G->world;
	G->vr_dmt_bot = G->world;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		if (E (p)->ishuman && (E (p)->health > 0.0f) && QCPP_ENOT (G->vr_dmt_human))
		{
			G->vr_dmt_human = Ent (p);
		}
		if (!E (p)->ishuman && (float)((int)E (p)->flags & (int)qk::FL_CLIENT) && (E (p)->health > 0.0f))
		{
			if (!G->vr_dmt_bot)
			{
				G->vr_dmt_bot = Ent (p);
			}
			else if (!G->vr_dmt_bot2)
			{
				G->vr_dmt_bot2 = Ent (p);
			}
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	if (((two && G->vr_dmt_human.bits ()) && G->vr_dmt_bot.bits ()) && QCPP_ENOT (G->vr_dmt_bot2) && (G->vr_bt_n == 36.0f))
	{
		const SelfScope selfScope (G->vr_dmt_human);
		qc::BotConnect (0.0f, 0.0f, qbi::cvar_hget (G->cvarh_skill));
	}
	return G->vr_dmt_bot.bits () && G->vr_dmt_human.bits () && ((!two) || G->vr_dmt_bot2.bits ());
}

// vr_bots_test.qc:116
void VR_BT_Hold (glm::vec3 at, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_Hold);
	int b = G->vr_dmt_bot.ofs ();
	int h = G->vr_dmt_human.ofs ();
	bi::setorigin (Ent (b), G->vr_bt_spot);
	Ent (b).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (b).set (&qfields::health, qbi::max_ (E (b)->health, 100.0f));
	bi::setorigin (Ent (h), at);
	Ent (h).set (&qfields::velocity, vel);
	if (!E (b)->enemy)
	{
		// (seen: its AI keeps him or loses him; held here, FrikBot's own look for players never ran)
		Ent (b).set (&qfields::enemy, Ent (h));
	}
}

// vr_bots_test.qc:131
float VR_BT_Shot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_Shot);
	float shot = E (G->vr_dmt_bot)->attack_finished != G->vr_bt_af && E (G->vr_dmt_bot)->attack_finished > G->time;
	G->vr_bt_af = E (G->vr_dmt_bot)->attack_finished;
	return shot;
}

// vr_bots_test.qc:138
void VR_BT_Arm (Ent b, float wid, float aid, float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_Arm);
	qc::VR_WeaponUtil_EntAddWeapon (b, wid);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (b, aid, n);
	// VRGiveEntWeapon(b, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (b, qk::cVR_OffHand, 0.0f, 0.0f, 0.0f);
	qc::VRGiveEntWeapon (b, qk::cVR_MainHand, wid, 0.0f, qc::WeaponIdToBaseClipSize (wid));
}

// vr_bots_test.qc:146
void VR_BT_Skill ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_Skill);
	int b = G->vr_dmt_bot.ofs ();
	int h = G->vr_dmt_human.ofs ();
	// a case's start
	if (G->vr_bt_s == 1.0f)
	{
		float tuned = G->vr_bt_case < 4.0f;
		Ent (b).set (&qfields::b_skill, tuned != 0.0f ? G->vr_bt_case : G->vr_bt_case - 4.0f);
		bi::cvar_set (qstr::vr_bot_aim_error, Str (tuned != 0.0f ? qstr::n1.id () : qstr::n0.id ()));
		bi::cvar_set (qstr::vr_bot_reaction, Str (tuned != 0.0f ? qstr::n1.id () : qstr::n0.id ()));
		qc::VR_BT_Arm (Ent (b), WID_SHOTGUN, qk::AID_SHELLS, 100.0f);
		Ent (b).set (&qfields::vr_botreact_of, G->world);
		Ent (b).set (&qfields::enemy, G->world);
		Ent (b).set (&qfields::angles, bi::vectoangles (G->vr_bt_base - G->vr_bt_spot));
		Ent (b).set (&qfields::v_angle, QV (OFS_RETURN));
		Ent (b).set (&qfields::fixangle, 1.0f);
		qc::VR_BT_Hold (G->vr_bt_base, glm::vec3 (0.0f, 0.0f, 0.0f));
		G->vr_bt_t0 = G->time;
		G->vr_bt_af = E (b)->attack_finished;
		G->vr_bt_hits = 0.0f;
		G->vr_bt_shots = 0.0f;
		G->vr_bt_first = -1.0f;
		Ent (h).set (&qfields::health, 999.0f);
		G->vr_bt_s = 2.0f;
		G->vr_bt_n = 0.0f;
		return;
	}
	float shot = qc::VR_BT_Shot ();
	if (shot != 0.0f)
	{
		G->vr_bt_shots = G->vr_bt_shots + 1.0f;
		G->vr_bt_first = G->vr_bt_first < 0.0f ? G->time - G->vr_bt_t0 : G->vr_bt_first;
		G->vr_bt_hits = G->vr_bt_hits + (E (h)->health < 999.0f);
	}
	Ent (h).set (&qfields::health, 999.0f);
	float tt = (G->time - G->vr_bt_t0) * 250.0f;
	float per = 4.0f * G->vr_bt_side;
	// (a triangle wave: vr_bt_side each way)
	float ph = tt - (qbi::floor (tt / per) * per);
	float off = ph < (per / 2.0f) ? ph - G->vr_bt_side : (3.0f * G->vr_bt_side) - ph;
	qc::VR_BT_Hold (G->vr_bt_base + (G->vr_bt_right * off), G->vr_bt_right * (ph < (per / 2.0f) ? 250.0f : -250.0f));
	if (G->vr_bt_n < qk::VR_BT_FRAMES)
	{
		return;
	}
	float rate = G->vr_bt_shots > 0.0f ? G->vr_bt_hits / G->vr_bt_shots : 0.0f;
	game::ref (G->vr_bt_rate, G->vr_bt_case) = rate;
	game::ref (G->vr_bt_fs, G->vr_bt_case) = G->vr_bt_first;
	float t0 = bi::ftos (qbi::cvar_hget (G->cvarh_vr_bot_aim_error)).bits ();
	bi::ftos (qbi::cvar_hget (G->cvarh_vr_bot_reaction));
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (qstr::dmtest_table_skill_g_aim_error,
	                 E (b)->b_skill,
	                 t0,
	                 F (OFS_RETURN),
	                 G->vr_bt_first,
	                 G->vr_bt_shots,
	                 G->vr_bt_hits,
	                 rate * 100.0f)
	        .bits ())));
	G->vr_bt_case = G->vr_bt_case + 1.0f;
	if (G->vr_bt_case < 6.0f)
	{
		G->vr_bt_s = 1.0f;
		return;
	}
	t0 = (G->vr_bt_fs[0] >= 0.75f) && (G->vr_bt_fs[0] > G->vr_bt_fs[4]);
	bi::sprintf (qstr::skill_0_s_first_shot_after, G->vr_bt_fs[0], G->vr_bt_fs[4]);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->vr_bt_rate[0] < G->vr_bt_rate[4];
	bi::sprintf (qstr::skill_0_hits_the_strafing_human, G->vr_bt_rate[0] * 100.0f, G->vr_bt_rate[4] * 100.0f);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = G->vr_bt_rate[1] < G->vr_bt_rate[5];
	bi::sprintf (qstr::skill_1_hits_him_less_than, G->vr_bt_rate[1] * 100.0f, G->vr_bt_rate[5] * 100.0f);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = (G->vr_bt_rate[0] <= G->vr_bt_rate[3]) && (G->vr_bt_fs[3] < G->vr_bt_fs[0]);
	bi::sprintf (qstr::skill_3_sharper_than_skill_0,
	             G->vr_bt_rate[3] * 100.0f,
	             G->vr_bt_rate[0] * 100.0f,
	             G->vr_bt_fs[3],
	             G->vr_bt_fs[0]);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_BT_End ();
}

// vr_bots_test.qc:211
void VR_BT_Weapons ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_Weapons);
	float t0;
	int b = G->vr_dmt_bot.ofs ();
	int h = G->vr_dmt_human.ofs ();
	int os = G->self.ofs ();
	// only a revolver and shells: drawn
	if (G->vr_bt_s == 1.0f)
	{
		float w = WID_AXE;
		while (frame.turn () && (w <= WID_LAST))
		{
			if ((w != WID_SWORD) && (w != WID_AXE))
			{
				qc::VR_WeaponUtil_EntDelWeapon (Ent (b), w);
			}
			w = w + 1.0f;
		}
		qc::VR_WeaponUtil_EntAddWeapon (Ent (b), WID_REVOLVER);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId (Ent (b), qk::AID_SHELLS, 25.0f);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId (Ent (b), qk::AID_NAILS, 0.0f);
		// VRGiveEntWeapon(b, cVR_OffHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (b), qk::cVR_OffHand, 0.0f, 0.0f, 0.0f);
		qc::VRGiveEntWeapon (Ent (b), qk::cVR_MainHand, WID_AXE, 0.0f, 0.0f);
		G->self = Ent (b);
		float pick = qc::bot_pick_weapon (game::self (), -1.0f);
		qc::bot_weapon_switch (game::self (), -1.0f);
		G->self = Ent (os);
		t0 = pick == WID_REVOLVER && E (b)->weapon == WID_REVOLVER;
		float t1 = qc::WeaponIdToWeaponName (pick).bits ();
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (E (b)->weapon).id ();
		bi::sprintf (qstr::only_a_revolver_and_shells_of, t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		Ent (b).set (&qfields::vr_botreact_of, G->world);
		Ent (b).set (&qfields::enemy, G->world);
		Ent (b).set (&qfields::angles, bi::vectoangles (G->vr_bt_base - G->vr_bt_spot));
		Ent (b).set (&qfields::v_angle, QV (OFS_RETURN));
		Ent (b).set (&qfields::fixangle, 1.0f);
		G->vr_bt_af = E (b)->attack_finished;
		G->vr_bt_t0 = G->time;
		G->vr_bt_first = -1.0f;
		G->vr_bt_s = 2.0f;
		G->vr_bt_n = 0.0f;
		return;
	}
	// it fires the revolver at him
	if (G->vr_bt_s == 2.0f)
	{
		Ent (h).set (&qfields::health, 999.0f);
		qc::VR_BT_Hold (G->vr_bt_base, glm::vec3 (0.0f, 0.0f, 0.0f));
		float slugs = 25.0f - qc::VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (b), qk::AID_SHELLS);
		if ((slugs >= 1.0f) && (G->vr_bt_first < 0.0f))
		{
			G->vr_bt_first = G->time - G->vr_bt_t0;
		}
		float fired = slugs >= 3.0f && E (b)->weapon == WID_REVOLVER;
		// if(!fired && vr_bt_n < VR_BT_GIVEUP * 2)
		if ((!fired) && (G->vr_bt_n < 720.0f))
		{
			return;
		}
		t0 = G->time - G->vr_bt_t0;
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (E (b)->weapon).id ();
		bi::sprintf (qstr::its_ai_fires_the_revolver_at, slugs, t0, G->vr_bt_first, F (OFS_RETURN));
		qc::VR_Test_Check (fired, Str (QI (F (OFS_RETURN))));
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId (Ent (b), qk::AID_SHELLS, 0.0f);
		qc::VRSetEntWeaponClip (Ent (b), qk::cVR_MainHand, 0.0f);
		G->self = Ent (b);
		float melee = qc::bot_pick_weapon (game::self (), -1.0f);
		qc::VR_WeaponUtil_EntAddWeapon (Ent (b), WID_NAILPISTOL);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId (Ent (b), qk::AID_NAILS, 50.0f);
		float np = qc::bot_pick_weapon (game::self (), -1.0f);
		G->self = Ent (os);
		t0 = qc::VR_AG_Class (melee) == VR_AG_CLASS_MELEE;
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (melee).id ();
		bi::sprintf (qstr::no_shells_its_revolver_empty_its, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = np == WID_NAILPISTOL;
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (np).id ();
		bi::sprintf (qstr::a_nail_pistol_and_nails_the, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_WeaponUtil_EntDelWeapon (Ent (b), WID_NAILPISTOL);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId (Ent (b), qk::AID_NAILS, 0.0f);
		G->vr_bt_case = 0.0f;
		G->vr_bt_s = 3.0f;
		G->vr_bt_n = 0.0f;
		return;
	}
	// a revolver taken (his, by a disarm: its clip loaded): case 0 in its main hand, no shells of its
	if (G->vr_bt_s == 3.0f)
	{
		qc::VR_WeaponUtil_EntAddWeapon (Ent (b), WID_REVOLVER);
		if (G->vr_bt_case == 0.0f)
		{
			qc::VR_AmmoUtil_SetAmmoCountByAmmoId (Ent (b), qk::AID_SHELLS, 0.0f);
			// VRGiveEntWeapon(b, cVR_OffHand, WID_FIST, 0, 0);
			qc::VRGiveEntWeapon (Ent (b), qk::cVR_OffHand, 0.0f, 0.0f, 0.0f);
			F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (WID_REVOLVER);
			qc::VRGiveEntWeapon (Ent (b), qk::cVR_MainHand, WID_REVOLVER, 0.0f, F (OFS_RETURN));
		}
		else
		{
			qc::VR_WeaponUtil_EntAddWeapon (Ent (b), WID_SHOTGUN);
			qc::VR_AmmoUtil_SetAmmoCountByAmmoId (Ent (b), qk::AID_SHELLS, 25.0f);
			qc::VRGiveEntWeapon (Ent (b), qk::cVR_MainHand, WID_SHOTGUN, 0.0f, 0.0f);
			F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (WID_REVOLVER);
			qc::VRGiveEntWeapon (Ent (b), qk::cVR_OffHand, WID_REVOLVER, 0.0f, F (OFS_RETURN));
			// b.weapon = VRGetEntWeapon(b, cVR_MainHand);
		}
		Ent (b).set (&qfields::weapon, E (b)->weapon + (E (b)->weapon2 * 0.0f));
		G->self = Ent (b);
		qc::W_SetCurrentAmmo (game::self ());
		G->self = Ent (os);
		Ent (b).set (&qfields::vr_botreact_of, G->world);
		Ent (b).set (&qfields::enemy, G->world);
		Ent (b).set (&qfields::angles, bi::vectoangles (G->vr_bt_base - G->vr_bt_spot));
		Ent (b).set (&qfields::v_angle, QV (OFS_RETURN));
		Ent (b).set (&qfields::fixangle, 1.0f);
		G->vr_rv_bot_slugs = 0.0f;
		G->vr_bt_t0 = G->time;
		G->vr_bt_first = -1.0f;
		G->vr_bt_s = 4.0f;
		G->vr_bt_n = 0.0f;
		return;
	}
	// it fires the taken revolver at him: three slugs
	if (G->vr_bt_s == 4.0f)
	{
		Ent (h).set (&qfields::health, 999.0f);
		qc::VR_BT_Hold (G->vr_bt_base, glm::vec3 (0.0f, 0.0f, 0.0f));
		float rh = G->vr_bt_case == 0.0f ? qk::cVR_MainHand : qk::cVR_OffHand;
		if ((G->vr_rv_bot_slugs >= 1.0f) && (G->vr_bt_first < 0.0f))
		{
			G->vr_bt_first = G->time - G->vr_bt_t0;
		}
		float ok = G->vr_rv_bot_slugs >= 3.0f &&
		           ((E (b)->weapon * (rh != 0.0f)) + (E (b)->weapon2 * (rh == 0.0f))) == WID_REVOLVER;
		// if(!ok && vr_bt_n < VR_BT_GIVEUP * 2)
		if ((!ok) && (G->vr_bt_n < 720.0f))
		{
			return;
		}
		int ternary_77511 = G->vr_bt_case == 0.0f ? qstr::in_its_main_hand_no_shells.id ()
		                                          : qstr::in_its_off_hand_beside_its.id ();
		float t2 = G->time - G->vr_bt_t0;
		float t11 = qc::WeaponIdToWeaponName ((E (b)->weapon * (rh != 0.0f)) + (E (b)->weapon2 * (rh == 0.0f))).bits ();
		F (OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (b), qk::AID_SHELLS);
		bi::sprintf (qstr::a_revolver_it_took_its_clip, ternary_77511, G->vr_rv_bot_slugs, t2, G->vr_bt_first, t11, F (OFS_RETURN));
		qc::VR_Test_Check (ok, Str (QI (F (OFS_RETURN))));
		// VRGiveEntWeapon(b, cVR_OffHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (b), qk::cVR_OffHand, 0.0f, 0.0f, 0.0f);
		G->vr_bt_case = G->vr_bt_case + 1.0f;
		G->vr_bt_s = G->vr_bt_case < 2.0f ? 3.0f : 5.0f;
		G->vr_bt_n = 0.0f;
		if (G->vr_bt_s == 5.0f)
		{
			qc::VR_BT_End ();
		}
	}
}

// vr_bots_test.qc:338
void VR_BT_Windup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_Windup);
	float t0;
	int d = G->vr_dmt_bot.ofs ();
	int a = G->vr_dmt_bot2.ofs ();
	// held apart, then the swing (case 0, 1: the blow lands, windup default / none; 2: parried)
	if (G->vr_bt_s == 1.0f)
	{
		bi::cvar_set (qstr::vr_bot_swing_windup,
		              Str (G->vr_bt_case == 1.0f ? qstr::n0.id () : bi::ftos (G->vr_bt_wind).id ()));
		bi::cvar_set (qstr::vr_bot_parry_chance, Str (G->vr_bt_case == 2.0f ? qstr::n100.id () : qstr::n0.id ()));
		// (its blade's way the same each case: test 13 measures the aim's error)
		bi::cvar_set (qstr::vr_bot_aim_error, qstr::n0);
		Ent (a).set (&qfields::b_skill, 1.0f);
		Ent (d).set (&qfields::b_skill, 0.0f);
		float t1 = G->vr_bt_case == 0.0f;
		if (((G->vr_bt_n == 1.0f) && t1) && !qc::VR_DMT_PairFree ())
		{
			qc::VR_Test_Check (0.0f, qstr::a_free_place_for_the_swinger);
		}
		qc::VR_DMT_HoldPair ();
		if (G->vr_bt_n < qk::VR_DMT_HOLD)
		{
			return;
		}
		G->vr_dmt_blows0 = G->vr_melee_blows;
		G->vr_dmt_parry0 = G->vr_parry_count;
		Ent (a).set (&qfields::attack_finished, 0.0f);
		Ent (a).set (&qfields::vr_botswing, 0.0f);
		{
			const SelfScope selfScope {Ent (a)};
			t0 = QF (QCPP_ADDRESS (a, fld::attack_finished, 684524));
			qc::W_Fire_Melee (game::self (), qk::cVR_MainHand, QI (t0));
		}
		G->vr_bt_t0 = G->time;
		G->vr_bt_first = -1.0f;
		G->vr_bt_s = 2.0f;
		G->vr_bt_n = 0.0f;
		return;
	}
	qc::VR_DMT_HoldPair ();
	float landed = (G->vr_melee_blows > G->vr_dmt_blows0) && (G->vr_melee_blow_by.ofs () == a) &&
	               (G->vr_melee_blow_on.ofs () == d);
	if (landed && (G->vr_bt_first < 0.0f))
	{
		G->vr_bt_first = G->time - G->vr_bt_t0;
	}
	if ((G->time - G->vr_bt_t0) < ((qk::BOT_SWING_LEN + E (a)->vr_botwindup) + 0.100000001f))
	{
		return;
	}
	float parried = (G->vr_parry_count > G->vr_dmt_parry0) && (G->vr_parry_count_by.ofs () == a);
	if (G->vr_bt_case < 2.0f)
	{
		game::ref (G->vr_bt_land, G->vr_bt_case) = G->vr_bt_first;
		bi::ftos (qbi::cvar_hget (G->cvarh_vr_bot_swing_windup));
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::dmtest_skill_1_s_blow_windup, F (OFS_RETURN), G->vr_bt_first, E (a)->vr_botwindup).bits ())));
		G->vr_bt_case = G->vr_bt_case + 1.0f;
		G->vr_bt_s = 1.0f;
		G->vr_bt_n = 0.0f;
		if (G->vr_bt_case == 2.0f)
		{
			float want = G->vr_bt_wind * 0.75f;
			t0 = G->vr_bt_land[0] >= (0.319999993f + want);
			bi::sprintf (qstr::skill_1_s_blow_lands_3f, G->vr_bt_land[0], want);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = (G->vr_bt_land[1] >= 0.319999993f) && (G->vr_bt_land[1] < 0.550000012f);
			bi::sprintf (qstr::vr_bot_swing_windup_0_the, G->vr_bt_land[1]);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		return;
	}
	t0 = parried && (G->vr_bt_first < 0.0f);
	bi::sprintf (qstr::a_skill_0_bot_its_guard, parried, float (G->vr_bt_first >= 0.0f));
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_BT_End ();
}

// vr_bots_test.qc:407
void VR_BT_Run (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BT_Run);
	if (G->vr_bt_on != ask)
	{
		// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO);
		qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
		G->vr_bt_on = ask;
		G->vr_bt_aim = qbi::cvar_hget (G->cvarh_vr_bot_aim_error);
		G->vr_bt_react = qbi::cvar_hget (G->cvarh_vr_bot_reaction);
		G->vr_bt_wind = qbi::cvar_hget (G->cvarh_vr_bot_swing_windup);
		G->vr_bt_pch = qbi::cvar_hget (G->cvarh_vr_bot_parry_chance);
		G->vr_bt_case = 0.0f;
		G->vr_bt_s = 0.0f;
		G->vr_bt_n = 0.0f;
	}
	if (G->vr_bt_s < 0.0f)
	{
		return;
	}
	G->vr_bt_n = G->vr_bt_n + 1.0f;
	// the human and living bots (two for 15), a place for the bot (13, 14)
	if (G->vr_bt_s == 0.0f)
	{
		float ok = qc::VR_BT_Find (float (ask == 15.0f));
		if ((!ok) && (G->vr_bt_n < qk::VR_BT_GIVEUP))
		{
			return;
		}
		G->vr_bt_skill = E (G->vr_dmt_bot)->b_skill;
		ok = ok && (((ask == 15.0f || qc::VR_BT_Place (350.0f, 128.0f)) || qc::VR_BT_Place (300.0f, 96.0f)) ||
		            qc::VR_BT_Place (250.0f, 64.0f) || qc::VR_BT_Place (200.0f, 48.0f));
		F (OFS_RETURN) = qbi::vlen (G->vr_bt_spot - G->vr_bt_base);
		bi::sprintf (qstr::a_human_s_living_bots_s,
		             E (G->vr_dmt_human)->netname.bits (),
		             E (G->vr_dmt_bot)->netname.bits (),
		             E (G->vr_dmt_bot2)->netname.bits (),
		             F (OFS_RETURN),
		             G->vr_bt_side);
		qc::VR_Test_Check (ok, Str (QI (F (OFS_RETURN))));
		if (!QI (ok))
		{
			qc::VR_BT_End ();
			return;
		}
		if (ask != 15.0f)
		{
			// (15: its blow lands on it)
			G->vr_dmt_bot.set (&qfields::takedamage, qk::DAMAGE_NO);
		}
		G->vr_bt_s = 1.0f;
		G->vr_bt_n = 0.0f;
	}
	if (ask == 13.0f)
	{
		qc::VR_BT_Skill ();
	}
	if (ask == 14.0f)
	{
		qc::VR_BT_Weapons ();
	}
	if (ask == 15.0f)
	{
		qc::VR_BT_Windup ();
	}
}

// vr_bots_test.qc:455
// (player11) 29: a bot held up (AI_OBSTRUCTED: by a player it presses against, all through a melee) tries a step of 32
// units and is put back: its box must be where it stands, or others walk into it.
static void botDodge ()
{
	QCPP_VM ();
	constexpr float obstructed = 1.0f;
	if (!qc::VR_BT_Find (0.0f))
		return; // (asked again next frame)
	qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
	const Ent bot = G->vr_dmt_bot;
	const SelfScope selfScope (bot);
	float steps = 0.0f, off = 0.0f;
	for (int i = 0; i < 4; i++)
	{
		const float way = i & 1 ? -1.0f : 1.0f;
		bot.set (&qfields::obs_dir, i < 2 ? glm::vec3 (way, 0.0f, 0.0f) : glm::vec3 (0.0f, way, 0.0f));
		bot.set (&qfields::b_aiflags, obstructed);
		bot.set (&qfields::flags, (float)((int)bot->flags | (int)qk::FL_ONGROUND));
		qc::frik_dodge_obstruction (bot);
		steps += bot->b_aiflags == 0.0f ? 1.0f : 0.0f; // (the step it tried was free)
		const glm::vec3 stands = (bot->absmin + bot->absmax) * 0.5f - (bot->mins + bot->maxs) * 0.5f;
		off = qbi::max_ (off, qbi::vlen (stands - bot->origin));
	}
	bot.set (&qfields::b_aiflags, 0.0f);
	Con_Printf ("dmtest: a held up bot: %g steps of 4 free, its box %.2f units off at most\n", steps, off);
	qc::VR_Test_Check (steps > 0.0f, Str::engine ("a held up bot tries a step"));
	qc::VR_Test_Check (off < 0.1f, Str::engine ("its box is where it stands"));
	qc::VR_Test_Verdict ();
	bi::cvar_set (qstr::vr_dm_test, qstr::n0);
}

void VR_BotsTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BotsTest_Frame);
	float ask = qbi::cvar_hget (G->cvarh_vr_dm_test);
	// (player11) a held up bot has its box with it
	if (ask == 29.0f)
	{
		botDodge ();
	}
	if ((ask >= 13.0f) && (ask <= 15.0f))
	{
		qc::VR_BT_Run (ask);
	}
}

// vr_bots_test.qc:462
void VR_STT7_BotGoal (Ent b, float what, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT7_BotGoal);
	if (what == 0.0f)
	{
		b.set (&qfields::enemy, G->world);
		b.set (&qfields::target4, G->world);
		b.set (&qfields::target3, G->world);
		b.set (&qfields::target2, G->world);
		b.set (&qfields::target1, G->world);
		b.set (&qfields::b_aiflags, 0.0f);
		return;
	}
	{
		const SelfScope selfScope (b);
		qc::SpawnTempWaypoint (game::self (), at);
	}
	if (what == 2.0f)
	{
		b.set (&qfields::search_time, G->time + 5.0f);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
