// vr_deadleap_test.cpp -- the game code of QuakeC's vr_deadleap_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/orig_mon.h"
#include "decls/orig_mon_demon.h"
#include "decls/orig_mon_dog.h"
#include "decls/vr_melee.h"
#include "gview/vr_deadleap_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
constexpr int enemy = 75;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DL_Name = 19750;
constexpr int VR_DL_PreyDie = 19751;
constexpr int VR_DL_Kill = 19752;
constexpr int VR_DL_Next = 19753;
constexpr int VR_DL_DoKill = 19754;
constexpr int VR_DL_Poke = 19755;
[[maybe_unused]] constexpr int VR_DeadLeap_Frame = 19756; // (its function keeps QCPP_ENTERF: unused unless a release build)
constexpr int VR_DeadLeap_Start = 19757;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blow_in_mid_leap {70920}; // "a blow in mid-leap"
constexpr game::StrImm a_blow_on_the_ground {70919}; // "a blow on the ground"
constexpr game::StrImm corpse_knocked_down {70933}; // "corpse knocked down"
constexpr game::StrImm corpse_provoked {70932}; // "corpse provoked"
constexpr game::StrImm corpse_s_use_fired {70934}; // "corpse's use fired"
constexpr game::StrImm corpse_shot {70928}; // "corpse shot"
constexpr game::StrImm corpse_shoved {70930}; // "corpse shoved"
constexpr game::StrImm corpse_struck {70929}; // "corpse struck"
constexpr game::StrImm corpse_taken_hold_of {70931}; // "corpse taken hold of"
constexpr game::StrImm deadleap {70945}; // "deadleap"
constexpr game::StrImm deadleap_g_runs_its_ai_which {70942}; // "deadleap: %g: runs its AI (which %g) %.2f s after its dea..."
constexpr game::StrImm deadleap_g_s_never_left_the {70940}; // "deadleap: %g %s: never left the ground: killed where it s..."
constexpr game::StrImm dies_inside_its_own_leap_s {70925}; // "dies inside its own leap's touch"
constexpr game::StrImm g_s_gibbed {70941}; // "%g %s: gibbed"
constexpr game::StrImm g_s_s_ai_frames_g {70944}; // "%g %s (%s; AI frames %g, touch frames %g, moved %.0f afte..."
constexpr game::StrImm health_g_frame_g_ragdoll_g {70943}; // "health %g, frame %g, ragdoll %g, corpse %g, solid %g"
constexpr game::StrImm killed_by_a_thrown_thing {70926}; // "killed by a thrown thing"
constexpr game::StrImm knocked_down_shot {70923}; // "knocked down, shot"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_tarbaby {53521}; // "monster_tarbaby"
constexpr game::StrImm neck_snapped_in_mid_leap {70922}; // "neck snapped in mid-leap"
constexpr game::StrImm neck_snapped_standing {70921}; // "neck snapped standing"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm shot_in_mid_leap {70918}; // "shot in mid-leap"
constexpr game::StrImm shot_in_mid_leap_by_a {70927}; // "shot in mid-leap by a thrown thing"
constexpr game::StrImm shot_on_the_ground {70917}; // "shot on the ground"
constexpr game::StrImm staggered_shot {70924}; // "staggered, shot"
constexpr game::StrImm vr_dl_prey {70935}; // "vr_dl_prey"
constexpr game::StrImm vr_dl_thrown {70939}; // "vr_dl_thrown"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_deadleap_test.qc:23
game::Str VR_DL_Name (float xScene)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DL_Name);
	if (xScene == 1.0f)
	{
		return qstr::shot_on_the_ground;
	}
	if (xScene == 2.0f)
	{
		return qstr::shot_in_mid_leap;
	}
	if (xScene == 3.0f)
	{
		return qstr::a_blow_on_the_ground;
	}
	if (xScene == 4.0f)
	{
		return qstr::a_blow_in_mid_leap;
	}
	if (xScene == 5.0f)
	{
		return qstr::neck_snapped_standing;
	}
	if (xScene == 6.0f)
	{
		return qstr::neck_snapped_in_mid_leap;
	}
	if (xScene == 7.0f)
	{
		return qstr::knocked_down_shot;
	}
	if (xScene == 8.0f)
	{
		return qstr::staggered_shot;
	}
	if (xScene == 9.0f)
	{
		return qstr::dies_inside_its_own_leap_s;
	}
	if (xScene == 10.0f)
	{
		return qstr::killed_by_a_thrown_thing;
	}
	if (xScene == 11.0f)
	{
		return qstr::shot_in_mid_leap_by_a;
	}
	if (xScene == 12.0f)
	{
		return qstr::corpse_shot;
	}
	if (xScene == 13.0f)
	{
		return qstr::corpse_struck;
	}
	if (xScene == 14.0f)
	{
		return qstr::corpse_shoved;
	}
	if (xScene == 15.0f)
	{
		return qstr::corpse_taken_hold_of;
	}
	if (xScene == 16.0f)
	{
		return qstr::corpse_provoked;
	}
	if (xScene == 17.0f)
	{
		return qstr::corpse_knocked_down;
	}
	return qstr::corpse_s_use_fired;
}

// vr_deadleap_test.qc:46
void VR_DL_PreyDie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DL_PreyDie);
	game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
	G->dl_m.set (&qfields::health, 1.0f);
	qc::T_RadiusDamage (G->self, G->self, 160.0f, G->world);
}

// vr_deadleap_test.qc:53
void VR_DL_Kill (Ent xBy, float xBlow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DL_Kill);
	const SelfScope selfScope (xBy);
	if (xBlow != 0.0f)
	{
		G->hit_kind = qk::QVR_HITKIND_MELEE;
		G->hit_hand = 0.0f;
		qc::T_Damage_VRMelee (G->dl_m, xBy, xBy, E (G->dl_m)->health + 5.0f);
		G->hit_kind = qk::QVR_HITKIND_NONE;
	}
	else
	{
		qc::T_Damage (G->dl_m, xBy, xBy, E (G->dl_m)->health + 5.0f);
	}
}

// vr_deadleap_test.qc:71
void VR_DL_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DL_Next);
	if (G->dl_m)
	{
		bi::remove (G->dl_m);
		G->dl_m = G->world;
	}
	G->dl_scene = G->dl_scene + 1.0f;
	if (G->dl_scene > qk::VR_DL_LAST)
	{
		qc::VR_Test_Verdict ();
		G->dl_ask = 0.0f;
		return;
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	int oself = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, (E (p)->origin + (G->v_forward * 220.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f));
	QSETF (G->self, fld::angles_y, 639866, E (p)->angles.y + 180.0f);
	if (G->dl_ask == 21.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_dog);
		qc::monster_dog (game::self ());
	}
	else if (G->dl_ask == 22.0f)
	{
		game::self ().set (&qfields::classname, qstr::monster_tarbaby);
		qc::monster_tarbaby (game::self ());
	}
	else
	{
		game::self ().set (&qfields::classname, qstr::monster_demon1);
		qc::monster_demon1 (game::self ());
	}
	G->dl_m = G->self;
	G->self = Ent (oself);
	G->dl_stage = 0.0f;
	G->dl_t0 = G->time;
	G->dl_ai = 0.0f;
	G->dl_touch = 0.0f;
	G->dl_far = 0.0f;
	G->dl_poked = 0.0f;
	G->dl_settled = glm::vec3 (0.0f, 0.0f, 0.0f);
}

// vr_deadleap_test.qc:118
void VR_DL_DoKill ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DL_DoKill);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	int oself = G->self.ofs ();
	glm::vec3 dir = E (G->dl_m)->origin - E (p)->origin;
	dir.z = 0.0f;
	dir = qbi::normalize (dir);
	float s = G->dl_scene;
	if ((s == 3.0f) || (s == 4.0f))
	{
		qc::VR_DL_Kill (Ent (p), 1.0f);
		return;
	}
	if ((s == 5.0f) || (s == 6.0f))
	{
		G->self = Ent (p);
		qc::VR_FoeGrab_NeckSnap (G->dl_m, 1.0f, 0.0f);
		G->self = Ent (oself);
		return;
	}
	if (s == 7.0f)
	{
		qc::VR_Knockdown_Start (G->dl_m);
		qc::VR_DL_Kill (Ent (p), 0.0f);
		return;
	}
	if (s == 8.0f)
	{
		if (bi::ragdollcanstagger (G->dl_m) != 0.0f)
		{
			qc::VR_Knockdown_Stagger (G->dl_m, dir, 0.400000006f, 1.0f);
		}
		qc::VR_DL_Kill (Ent (p), 0.0f);
		return;
	}
	if (s == 9.0f)
	{
		G->dl_prey = Ent (bi::spawn ().ofs ());
		G->dl_prey.set (&qfields::classname, qstr::vr_dl_prey);
		G->dl_prey.set (&qfields::takedamage, qk::DAMAGE_YES);
		G->dl_prey.set (&qfields::health, 1.0f);
		G->dl_prey.set (&qfields::th_die, game::Fn (fnum::VR_DL_PreyDie));
		G->dl_prey.set (&qfields::solid, qk::SOLID_NOT);
		bi::setorigin (G->dl_prey, E (G->dl_m)->origin + glm::vec3 (16.0f, 0.0f, 0.0f));
		G->dl_m.set (&qfields::velocity, glm::vec3 (600.0f, 0.0f, -50.0f));
		bi::tracebox (E (G->dl_m)->origin,
		              E (G->dl_m)->mins,
		              E (G->dl_m)->maxs,
		              E (G->dl_m)->origin - glm::vec3 (0.0f, 0.0f, 200.0f),
		              1.0f,
		              G->dl_m);
		bi::setorigin (G->dl_m, G->trace_endpos + glm::vec3 (0.0f, 0.0f, 1.0f));
		G->self = G->dl_m;
		G->other = G->dl_prey;
		if (E (G->self)->touch != game::Fn (fnum::SUB_Null))
		{
			QCALLD (E (G->self)->touch);
		}
		G->self = Ent (oself);
		bi::remove (G->dl_prey);
		G->dl_prey = G->world;
		if (!(E (G->dl_m)->health > 0.0f))
		{
			return;
		}
		// (a leap whose touch deals no blow, the velocity gone: killed all the same)
		qc::VR_DL_Kill (Ent (p), 0.0f);
		return;
	}
	if ((s == 10.0f) || (s == 11.0f))
	{
		G->dl_prey = Ent (bi::spawn ().ofs ());
		G->dl_prey.set (&qfields::classname, qstr::vr_dl_thrown);
		G->dl_prey.set (&qfields::solid, qk::SOLID_NOT);
		qc::VR_DL_Kill (G->dl_prey, 0.0f);
		bi::remove (G->dl_prey);
		G->dl_prey = G->world;
		return;
	}
	qc::VR_DL_Kill (Ent (p), 0.0f);
}

// vr_deadleap_test.qc:192
void VR_DL_Poke ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DL_Poke);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	int oself = G->self.ofs ();
	glm::vec3 dir = E (G->dl_m)->origin - E (p)->origin;
	dir.z = 0.0f;
	dir = qbi::normalize (dir);
	float s = G->dl_scene;
	G->self = Ent (p);
	switch (qcpp_case (s))
	{
		case 12:
			qc::T_Damage (G->dl_m, Ent (p), Ent (p), 1.0f);
			break;
		case 13:
			G->hit_kind = qk::QVR_HITKIND_MELEE;
			G->hit_hand = 0.0f;
			qc::T_Damage_VRMelee (G->dl_m, Ent (p), Ent (p), 1.0f);
			G->hit_kind = qk::QVR_HITKIND_NONE;
			break;
		case 14:
			qc::VR_Bash_Hit (G->dl_m, E (G->dl_m)->origin, dir, qk::QVR_HITKIND_SHOVE, 0.0f, 1.0f, 1.0f);
			break;
		case 15:
			// (killed by nothing: as a fall's or a slime's)
			G->dl_m.set (&qfields::enemy, G->world);
			qc::VR_FoeGrab_Taken (G->dl_m, 0.0f, 0.0f);
			break;
		case 16:
			qc::VR_Provoke (G->dl_m, Ent (p));
			break;
		case 17:
			qc::VR_Knockdown_Try (G->dl_m, dir, qk::QVR_HITKIND_SHOVE, 0.0f, 1.0f);
			break;
		default:
			if (E (G->dl_m)->use)
			{
				G->activator = Ent (p);
				G->self = G->dl_m;
				QCALLD (E (G->self)->use);
			}
			break;
	}
	G->self = Ent (oself);
}

// vr_deadleap_test.qc:238
void VR_DeadLeap_Frame ()
{
	QCPP_ENTERF (19756);
	if (!QI (G->dl_ask))
	{
		QCPP_LEAVE ();
		return;
	}
	if (!G->dl_m)
	{
		qc::VR_DL_Next ();
		QCPP_LEAVE ();
		return;
	}
	if (G->dl_stage == 0.0f)
	{
		if ((G->time < (G->dl_t0 + 0.800000012f)) || !E (G->dl_m)->takedamage)
		{
			QCPP_LEAVE ();
			return;
		}
		int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		QSETI (G->dl_m, fld::enemy, 640119, p);
		float s = G->dl_scene;
		if ((s == 2.0f) || (s == 4.0f) || (s == 6.0f) || (s == 9.0f) || (s == 11.0f))
		{
			{
				const SelfScope selfScope (G->dl_m);
				QCALLD (E (G->self)->th_missile);
			}
			G->dl_stage = 1.0f;
			G->dl_t0 = G->time;
			QCPP_LEAVE ();
			return;
		}
		qc::VR_DL_DoKill ();
		G->dl_stage = 2.0f;
		G->dl_t0 = G->time;
		QCPP_LEAVE ();
		return;
	}
	if (G->dl_stage == 1.0f)
	{
		if (!(float)((int)E (G->dl_m)->flags & (int)qk::FL_ONGROUND) && (E (G->dl_m)->velocity.z != 0.0f))
		{
			qc::VR_DL_DoKill ();
			G->dl_stage = 2.0f;
			G->dl_t0 = G->time;
			QCPP_LEAVE ();
			return;
		}
		if (G->time > (G->dl_t0 + 3.0f))
		{
			int t90 = qc::VR_DL_Name (G->dl_scene).id ();
			bi::bprint (bi::sprintf (qstr::deadleap_g_s_never_left_the, G->dl_scene, QF (t90)));
			qc::VR_DL_DoKill ();
			G->dl_stage = 2.0f;
			G->dl_t0 = G->time;
		}
		QCPP_LEAVE ();
		return;
	}
	if ((!E (G->dl_m)->modelindex) || E (G->dl_m)->vr_gib)
	{
		I (OFS_RETURN) = qc::VR_DL_Name (G->dl_scene).id ();
		bi::sprintf (qstr::g_s_gibbed, G->dl_scene, F (OFS_RETURN));
		qc::VR_Test_Check (1.0f, game::Str (QI (F (OFS_RETURN))));
		G->dl_m = G->world;
		QCPP_LEAVE ();
		return;
	}
	if (((G->dl_scene >= 12.0f) && !G->dl_poked) && G->time > (G->dl_t0 + 2.0f))
	{
		G->dl_poked = 1.0f;
		qc::VR_DL_Poke ();
	}
	if (qc::VR_DeadAnim_AiThink (G->dl_m) && (E (G->dl_m)->nextthink > 0.0f))
	{
		if (!QI (G->dl_ai))
		{
			F (OFS_RETURN) = qc::VR_DeadAnim_AiThink (G->dl_m);
			bi::bprint (bi::sprintf (qstr::deadleap_g_runs_its_ai_which,
			                         G->dl_scene,
			                         F (OFS_RETURN),
			                         G->time - G->dl_t0,
			                         E (G->dl_m)->frame));
		}
		G->dl_ai = G->dl_ai + 1.0f;
	}
	if (E (G->dl_m)->touch != game::Fn (fnum::SUB_Null))
	{
		G->dl_touch = G->dl_touch + 1.0f;
	}
	if ((G->time > (G->dl_t0 + 1.5f)) && qvnot (G->dl_settled))
	{
		G->dl_settled = E (G->dl_m)->origin;
	}
	if (!qvnot (G->dl_settled))
	{
		G->dl_far = qbi::max_ (G->dl_far, qbi::vlen (E (G->dl_m)->origin - G->dl_settled));
	}
	if (G->time < (G->dl_t0 + qk::VR_DL_WATCH))
	{
		QCPP_LEAVE ();
		return;
	}
	float pass = ((G->dl_ai == 0.0f) && (G->dl_touch == 0.0f) && (G->dl_far <= qk::VR_DL_FAR)) &&
	             E (G->dl_m)->health <= 0.0f;
	bi::isragdoll (G->dl_m);
	int state = bi::sprintf (qstr::health_g_frame_g_ragdoll_g,
	                         E (G->dl_m)->health,
	                         E (G->dl_m)->frame,
	                         F (OFS_RETURN),
	                         E (G->dl_m)->vr_corpse,
	                         E (G->dl_m)->solid)
	                .id ();
	I (OFS_RETURN) = qc::VR_DL_Name (G->dl_scene).id ();
	bi::sprintf (qstr::g_s_s_ai_frames_g, G->dl_scene, F (OFS_RETURN), state, G->dl_ai, G->dl_touch, G->dl_far);
	qc::VR_Test_Check (pass, game::Str (QI (F (OFS_RETURN))));
	qc::VR_DL_Next ();
	QCPP_LEAVE ();
	return;
}

// vr_deadleap_test.qc:337
void VR_DeadLeap_Start (float xAsk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeadLeap_Start);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	Ent (p).set (&qfields::flags, (float)((int)(float)((int)E (p)->flags | (int)qk::FL_NOTARGET) | (int)qk::FL_GODMODE));
	G->dl_ask = xAsk;
	G->dl_scene = 0.0f;
	qc::VR_Test_BeginFlags (qstr::deadleap, qk::VR_TEST_LOUD);
	G->dl_m = G->world;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#else // (a release: the QuakeC's empty stubs)

namespace // (the tests' fnum and FnFrame above are inside QVR_TESTS: the stubs' own, the same numbers)
{
namespace fnum
{
constexpr int VR_DeadLeap_Frame = 19756;
constexpr int VR_DeadLeap_Start = 19757;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{
void VR_DeadLeap_Frame ()
{
	const FnFrame frame (fnum::VR_DeadLeap_Frame);
}
void VR_DeadLeap_Start (float xAsk)
{
	const FnFrame frame (fnum::VR_DeadLeap_Start);
}
} // namespace qc


#endif // QVR_TESTS
