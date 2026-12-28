// vr_flatblood_test.cpp -- the game code of QuakeC's vr_flatblood_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_flatblood_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FBT_Dist = 4533;
constexpr int VR_FBT_Gun = 4534;
constexpr int VR_FBT_Name = 4535;
constexpr int VR_FBT_To = 4536;
constexpr int VR_FBT_Finish = 4537;
constexpr int VR_FBT_Mid = 4538;
constexpr int VR_FBT_Stand = 4539;
constexpr int VR_FBT_Begin = 4540;
constexpr int VR_FlatBloodTest_Frame = 4541;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_corpse_ragdoll {60778}; // "a corpse ragdoll"
constexpr game::StrImm a_grunt_spawned {60785}; // "a grunt spawned"
constexpr game::StrImm a_live_grunt {60776}; // "a live grunt"
constexpr game::StrImm attack_nl {58719}; // "+attack\n"
constexpr game::StrImm attack_nl_2 {58720}; // "-attack\n"
constexpr game::StrImm attack_nl_flatcrouch_nl {60779}; // "-attack\n-flatcrouch\n"
constexpr game::StrImm blood_sent_g_particles_g_drawn {60790}; // " blood sent %g, particles %g, drawn %g, its health %g\n"
constexpr game::StrImm crouched_by_a_corpse_a_limb {60774}; // "crouched by a corpse, a limb popped, %g units"
constexpr game::StrImm crouched_over_a_corpse_ragdoll {60777}; // "crouched over a corpse ragdoll"
constexpr game::StrImm flatblood {60782}; // "flatblood"
constexpr game::StrImm flatblood_crouched_eye_1f_over_the {60791}; // "flatblood: crouched: eye %.1f over the point, pitch %.0f\n"
constexpr game::StrImm flatblood_flat_play_g_near_fade {60783}; // "flatblood: flat play %g, near fade %g cull %g, mist near ..."
constexpr game::StrImm flatblood_s_eye_v_its_box {60789}; // "flatblood: %s: eye %v, its box %v .. %v,"
constexpr game::StrImm flatblood_s_joint_g_eye_1f {60797}; // "flatblood: %s: joint %g, eye %.1f over it, %.1f across;"
constexpr game::StrImm flatblood_s_popped_by_shot_g {60795}; // "flatblood: %s: popped by shot %g\n"
constexpr game::StrImm flatcrouch_nl {60786}; // "+flatcrouch\n"
constexpr game::StrImm flatcrouch_nl_2 {58728}; // "-flatcrouch\n"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n24 {60788}; // "24"
constexpr game::StrImm nailgun {58998}; // "nailgun"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm popped_g_fountains_g_frames_6 {60798}; // " popped %g, fountains %g, frames 6-36: %g particles, %g d..."
constexpr game::StrImm s_it_bleeds_as_at_60 {60794}; // "%s: it bleeds as at 60 (%g sent, %g particles, %g drawn; ..."
constexpr game::StrImm s_it_bleeds_as_from_60 {60792}; // "%s: it bleeds as from 60 (%g sent, %g particles, %g drawn..."
constexpr game::StrImm s_it_bleeds_g_sent_g {60793}; // "%s: it bleeds (%g sent, %g particles)"
constexpr game::StrImm s_s_g_units {60775}; // "%s, %s, %g units"
constexpr game::StrImm s_the_limb_popped_by_8 {60796}; // "%s: the limb popped by 8 shots"
constexpr game::StrImm s_the_stump_s_fountain_pours {60799}; // "%s: the stump's fountain pours at once (popped %g, founta..."
constexpr game::StrImm screenshot_nl {58264}; // "screenshot\n"
constexpr game::StrImm shotgun {58864}; // "shotgun"
constexpr game::StrImm super_shotgun {58865}; // "super shotgun"
constexpr game::StrImm timed_out_in_state_g_s {60784}; // "timed out in state %g (%s)"
constexpr game::StrImm vr_blood_emitters_nl {60781}; // "vr_blood_emitters\n"
constexpr game::StrImm vr_flatblood_test {52278}; // "vr_flatblood_test"
constexpr game::StrImm vr_limb_test {52611}; // "vr_limb_test"
constexpr game::StrImm vr_mock_button_main_trigger_0 {60780}; // "vr_mock_button main trigger 0\nvr_mock_hand_aim main off\..."
constexpr game::StrImm vr_mock_hand_to_absolute_1 {59510}; // "vr_mock_hand_to_absolute 1\n"
constexpr game::StrImm vr_mock_hand_to_main_v {60787}; // "vr_mock_hand_to main %v\nvr_mock_hand_aim main %v\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_flatblood_test.qc:42
float VR_FBT_Dist (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FBT_Dist);
	float d = xCase - (qbi::floor (xCase / 4.0f) * 4.0f);
	if (xCase >= qk::VR_FBT_POP)
	{
		d = xCase - qk::VR_FBT_POP;
		if (d == 0.0f)
		{
			return 30.0f;
		}
		return d == 1.0f ? 12.0f : 4.0f;
	}
	if (xCase >= qk::VR_FBT_CROUCH)
	{
		if (d == 0.0f)
		{
			return 20.0f;
		}
		if (d == 1.0f)
		{
			return 12.0f;
		}
		if (d == 2.0f)
		{
			return 6.0f;
		}
		return 3.0f;
	}
	if (d == 0.0f)
	{
		return 60.0f;
	}
	if (d == 1.0f)
	{
		return 30.0f;
	}
	if (d == 2.0f)
	{
		return 12.0f;
	}
	return 4.0f;
}

// vr_flatblood_test.qc:64
float VR_FBT_Gun (float xCase)
{
	const FnFrame frame (fnum::VR_FBT_Gun);
	float g_ = qbi::floor (xCase / 4.0f) - (qbi::floor (xCase / 12.0f) * 3.0f);
	if (g_ == 0.0f)
	{
		return WID_SHOTGUN;
	}
	if (g_ == 1.0f)
	{
		return WID_SUPER_SHOTGUN;
	}
	return WID_NAILGUN;
}

// vr_flatblood_test.qc:72
Str VR_FBT_Name (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FBT_Name);
	float g_ = qc::VR_FBT_Gun (xCase);
	if (xCase >= qk::VR_FBT_POP)
	{
		return bi::sprintf (qstr::crouched_by_a_corpse_a_limb, qc::VR_FBT_Dist (xCase));
	}
	int ternary = xCase < 12.0f ? qstr::a_live_grunt.id ()
	                            : (xCase >= qk::VR_FBT_CROUCH ? qstr::crouched_over_a_corpse_ragdoll.id ()
	                                                          : qstr::a_corpse_ragdoll.id ());
	int ternary_77503 = g_ == WID_SHOTGUN ? qstr::shotgun.id ()
	                                      : (g_ == WID_SUPER_SHOTGUN ? qstr::super_shotgun.id () : qstr::nailgun.id ());
	return bi::sprintf (qstr::s_s_g_units, ternary, ternary_77503, qc::VR_FBT_Dist (xCase));
}

// vr_flatblood_test.qc:83
void VR_FBT_To (float xS)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FBT_To);
	G->vr_fbt_s = xS;
	G->vr_fbt_frames = 0.0f;
}

// vr_flatblood_test.qc:89
void VR_FBT_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FBT_Finish);
	int ternary;
	if (qc::VR_FlatPlay (Ent (QI (bi::find (G->world, fld::classname, qstr::player).bits ()))) != 0.0f)
	{
		ternary = qstr::attack_nl_flatcrouch_nl.id ();
	}
	else
	{
		ternary = qstr::vr_mock_button_main_trigger_0.id ();
	}
	bi::localcmd (Str (ternary));
	if (G->vr_fbt_m != G->world)
	{
		bi::remove (G->vr_fbt_m);
		G->vr_fbt_m = G->world;
	}
	G->vr_gore_test_only = G->world;
	G->vr_fbt_on = 0.0f;
	qc::VR_Test_Verdict ();
	// (pcopt E: the blood by emitter after the verdict; its last line "blood emitters: made")
	bi::localcmd (qstr::vr_blood_emitters_nl);
}

// vr_flatblood_test.qc:103
glm::vec3 VR_FBT_Mid ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FBT_Mid);
	return (E (G->vr_fbt_m)->absmin + E (G->vr_fbt_m)->absmax) * 0.5f;
}

// vr_flatblood_test.qc:110
void VR_FBT_Stand (Ent p, float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FBT_Stand);
	float ternary_77516;
	glm::vec3 ternary;
	glm::vec3 mid = qc::VR_FBT_Mid ();
	glm::vec3 onBone = bi::limbplace (G->vr_fbt_m, 0.0f, 3.0f);
	if ((G->vr_fbt_case >= 12.0f) && qvne (onBone, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		mid = onBone;
	}
	if (G->vr_fbt_case >= qk::VR_FBT_POP)
	{
		glm::vec3 v0 = bi::limbplace (G->vr_fbt_m, G->vr_fbt_bone, 3.0f);
		ternary = v0;
	}
	else
	{
		ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	glm::vec3 onLimb = ternary;
	if (qvne (onLimb, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// (the limb to pop)
		mid = onLimb;
	}
	if (G->vr_fbt_case >= qk::VR_FBT_CROUCH)
	{
		ternary_77516 = xDist;
	}
	else
	{
		ternary_77516 = xDist + 16.0f;
	}
	glm::vec3 at = mid - (G->vr_fbt_fw * ternary_77516);
	at.z = G->vr_fbt_home.z;
	bi::setorigin (p, at);
	p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	glm::vec3 eye = qc::VRGetHeadPos (p);
	if (G->vr_fbt_case < 12.0f)
	{
		// (a grunt standing: its chest, a little under his eye)
		mid.z = E (G->vr_fbt_m)->absmin.z + (E (G->vr_fbt_m)->size.z * 0.75f);
	}
	G->vr_fbt_aim = mid;
	glm::vec3 a = bi::vectoangles (mid - eye);
	a.x = 0.0f - a.x;
	p.set (&qfields::angles, a);
	p.set (&qfields::v_angle, a);
	p.set (&qfields::fixangle, 1.0f);
}

// vr_flatblood_test.qc:140
void VR_FBT_Begin (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FBT_Begin);
	qc::VR_Test_BeginFlags (qstr::flatblood, qk::VR_TEST_LOUD);
	if (!QI (qc::VR_FlatPlay (p)))
	{
		bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
	}
	G->vr_fbt_on = 1.0f;
	G->vr_fbt_case = 0.0f;
	G->vr_fbt_quick = 0.0f;
	G->vr_fbt_home = E (p)->origin;
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	G->vr_fbt_fw = G->v_forward;
	float t0 = qc::VR_FlatPlay (p);
	float t1 = qbi::cvar_hget (G->cvarh_vr_particle_near_fade);
	float t2 = qbi::cvar_hget (G->cvarh_vr_particle_near_cull);
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (qstr::flatblood_flat_play_g_near_fade, t0, t1, t2, qbi::cvar_hget (G->cvarh_vr_gore_mist_near)).bits ())));
	qc::VR_FBT_To (0.0f);
}

// vr_flatblood_test.qc:158
void VR_FlatBloodTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatBloodTest_Frame);
	float t0;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!QI (G->vr_fbt_on))
	{
		float ask = qbi::cvar_hget (G->cvarh_vr_flatblood_test);
		if ((!ask) || QCPP_ENOT (p))
		{
			return;
		}
		bi::cvar_set (qstr::vr_flatblood_test, qstr::n0);
		if ((ask >= 1.0f) && (ask <= 7.0f))
		{
			qc::VR_FBT_Begin (Ent (p));
			if (ask >= 5.0f)
			{
				// (5: the limb pops, crouched by a corpse; 6: and he steps 3 units 4 frames after; 7: shot)
				G->vr_fbt_quick = ask - 1.0f;
				G->vr_fbt_case = qk::VR_FBT_POP;
				return;
			}
			if (ask == 4.0f)
			{
				// (4: the grunt's shotgun shots, a picture of each)
				G->vr_fbt_quick = 3.0f;
				return;
			}
			if (ask >= 2.0f)
			{
				// (2: the corpse's shotgun shot from 60, then the crouched ones; 3: and a picture of
				G->vr_fbt_case = 12.0f;
				// each crouched shot's blood, 4 frames after it)
				G->vr_fbt_quick = ask - 1.0f;
			}
		}
		return;
	}
	G->vr_fbt_frames = G->vr_fbt_frames + 1.0f;
	if (G->vr_fbt_frames > qk::VR_FBT_GIVEUP)
	{
		I (OFS_RETURN) = qc::VR_FBT_Name (G->vr_fbt_case).id ();
		bi::sprintf (qstr::timed_out_in_state_g_s, G->vr_fbt_s, F (OFS_RETURN));
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_FBT_Finish ();
		return;
	}
	int oldself = G->self.ofs ();
	float corpse = G->vr_fbt_case >= 12.0f;
	// a fresh target ahead
	if (G->vr_fbt_s == 0.0f)
	{
		// if(vr_fbt_case >= (vr_fbt_quick >= 4 ? VR_FBT_POP + 3 : VR_FBT_CASES))
		if (G->vr_fbt_case >= (G->vr_fbt_quick >= 4.0f ? 31.0f : qk::VR_FBT_CASES))
		{
			qc::VR_FBT_Finish ();
			return;
		}
		if (G->vr_fbt_m != G->world)
		{
			bi::remove (G->vr_fbt_m);
		}
		bi::setorigin (Ent (p), G->vr_fbt_home);
		glm::vec3 v0 = G->vr_fbt_home + (G->vr_fbt_fw * 96.0f);
		G->vr_fbt_m = qc::VR_Test_Spawn (Ent (p), 0.0f, v0, bi::vectoyaw (G->vr_fbt_fw * -1.0f));
		if (G->vr_fbt_m == G->world)
		{
			qc::VR_Test_Check (0.0f, qstr::a_grunt_spawned);
			qc::VR_FBT_Finish ();
			return;
		}
		G->self = Ent (p);
		// (owned, and in the hand: as vr_nail_test gives it)
		qc::VR_WeaponUtil_EntAddWeapon (Ent (p), qc::VR_FBT_Gun (G->vr_fbt_case));
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, qc::VR_FBT_Gun (G->vr_fbt_case), 0.0f, 50.0f);
		Ent (p).set (&qfields::ammo_shells, 100.0f);
		Ent (p).set (&qfields::ammo_nails, 200.0f);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
		G->self = Ent (oldself);
		qc::VR_FBT_To (1.0f);
		return;
	}
	// its spawn done (a few frames); a corpse killed whole and let settle
	if (G->vr_fbt_s == 1.0f)
	{
		if (G->vr_fbt_frames < 10.0f)
		{
			return;
		}
		if (!QI (corpse))
		{
			G->vr_fbt_m.set (&qfields::health, 100000.0f);
			qc::VR_FBT_To (3.0f);
			return;
		}
		qc::T_Damage (G->vr_fbt_m, G->world, Ent (p), E (G->vr_fbt_m)->health + 1.0f);
		G->vr_fbt_still = 0.0f;
		G->vr_fbt_last = qc::VR_FBT_Mid ();
		qc::VR_FBT_To (2.0f);
		return;
	}
	// the corpse settling: its middle still for 36 frames
	if (G->vr_fbt_s == 2.0f)
	{
		glm::vec3 mid = qc::VR_FBT_Mid ();
		G->vr_fbt_still = qbi::vlen (mid - G->vr_fbt_last) < 0.600000024f ? G->vr_fbt_still + 1.0f : 0.0f;
		G->vr_fbt_last = mid;
		if (bi::isragdoll (G->vr_fbt_m) && (G->vr_fbt_still >= 36.0f) && (G->vr_fbt_frames >= 36.0f))
		{
			qc::VR_FBT_To (3.0f);
		}
		return;
	}
	// he stands there, the view on it; the hands settle onto the view (36 frames: the flat hand's lag)
	if (G->vr_fbt_s == 3.0f)
	{
		float crouch = G->vr_fbt_case >= qk::VR_FBT_CROUCH;
		if (crouch && (G->vr_fbt_frames == 1.0f))
		{
			G->vr_fbt_bone = G->vr_fbt_case >= qk::VR_FBT_POP ? qc::VR_Limb_TestBone (G->vr_fbt_m) : 0.0f;
			// (Left Ctrl's hold, the console's way)
			bi::localcmd (qstr::flatcrouch_nl);
		}
		qc::VR_FBT_Stand (Ent (p), qc::VR_FBT_Dist (G->vr_fbt_case));
		if (!QI (corpse))
		{
			if (G->vr_fbt_frames == 1.0f)
			{
				G->vr_fbt_last = E (G->vr_fbt_m)->origin;
			}
			// (kept where it stood: it turns to him, it doesn't walk)
			bi::setorigin (G->vr_fbt_m, G->vr_fbt_last);
			G->vr_fbt_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		if (!QI (qc::VR_FlatPlay (Ent (p))))
		{
			QSETV (OFS_RETURN, qc::VRGetHeadPos (Ent (p)));
			glm::vec3 way = qbi::normalize (G->vr_fbt_aim - QV (OFS_RETURN));
			t0 = qc::VR_FBT_Dist (G->vr_fbt_case) + 16.0f;
			bi::localcmd (
			    bi::sprintf (qstr::vr_mock_hand_to_main_v, G->vr_fbt_aim - (way * t0), G->vr_fbt_aim + (way * 8000.0f)));
		}
		// (crouched: the crouch's own travel too)
		if (G->vr_fbt_frames < (crouch != 0.0f ? 72.0f : 36.0f))
		{
			return;
		}
		Ent (p).set (&qfields::fixangle, 0.0f);
		G->vr_fbt_sent0 = G->vr_blood_sent;
		G->vr_fbt_tally0 = qbi::cvar_hget (G->cvarh_vr_blood_tally);
		G->vr_fbt_drawn0 = qbi::cvar_hget (G->cvarh_vr_blood_tally_drawn);
		t0 = E (qc::VRGetEntWeaponInst (Ent (p), qk::cVR_MainHand))->wi_clip;
		G->vr_fbt_clip0 = (t0 + (E (p)->ammo_shells * 1000.0f)) + (E (p)->ammo_nails * 1000000.0f);
		if (G->vr_fbt_case >= qk::VR_FBT_POP)
		{
			G->vr_fbt_pops0 = G->vr_limb_pops;
			G->vr_fbt_fount = 0.0f;
			if (G->vr_fbt_quick == 6.0f && qc::VR_FlatPlay (Ent (p)))
			{
				G->vr_fbt_shots = 0.0f;
				// (7: shot with the shotgun at the limb, a tap a second until it pops)
				qc::VR_FBT_To (7.0f);
				return;
			}
			G->vr_gore_test_only = G->vr_fbt_m;
			bi::cvar_set (qstr::vr_limb_test, qstr::n24);
			qc::VR_FBT_To (6.0f);
			return;
		}
		if (qc::VR_FlatPlay (Ent (p)) != 0.0f)
		{
			// (flat: the real input, the view's aim)
			bi::localcmd (qstr::attack_nl);
			qc::VR_FBT_To (4.0f);
			return;
		}
		G->self = Ent (p);
		float g_ = qc::VR_FBT_Gun (G->vr_fbt_case);
		if (g_ == WID_SHOTGUN)
		{
			qc::W_FireShotgun (qk::cVR_MainHand);
		}
		else if (g_ == WID_SUPER_SHOTGUN)
		{
			qc::W_FireSuperShotgun (qk::cVR_MainHand);
		}
		else
		{
			qc::W_FireSpikes (qk::cVR_MainHand, 0.0f);
		}
		G->self = Ent (oldself);
		qc::VR_FBT_To (5.0f);
		return;
	}
	// the shot: a tap (one frame of +attack: one shot, the counts its own), then a nail's flight and
	if (G->vr_fbt_s == 4.0f)
	{
		if (G->vr_fbt_frames >= 2.0f)
		{
			bi::localcmd (qstr::attack_nl_2);
			qc::VR_FBT_To (5.0f);
		}
		return;
	}
	if (G->vr_fbt_s == 5.0f)
	{
		if ((((G->vr_fbt_quick == 2.0f) && (G->vr_fbt_case >= qk::VR_FBT_CROUCH)) || (G->vr_fbt_quick == 3.0f)) &&
		    (G->vr_fbt_frames == 4.0f))
		{
			bi::localcmd (qstr::screenshot_nl);
		}
		if (G->vr_fbt_frames < 18.0f)
		{
			return;
		}
		float sent = G->vr_blood_sent - G->vr_fbt_sent0;
		float made = qbi::cvar_hget (G->cvarh_vr_blood_tally) - G->vr_fbt_tally0;
		float drawn = qbi::cvar_hget (G->cvarh_vr_blood_tally_drawn) - G->vr_fbt_drawn0;
		glm::vec3 eye = qc::VRGetHeadPos (Ent (p));
		int t91 = qc::VR_FBT_Name (G->vr_fbt_case).id ();
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::flatblood_s_eye_v_its_box, QF (t91), eye, E (G->vr_fbt_m)->absmin, E (G->vr_fbt_m)->absmax)
		        .bits ())));
		qc::VR_Test_Print (Str (
		    QI (bi::sprintf (qstr::blood_sent_g_particles_g_drawn, sent, made, drawn, E (G->vr_fbt_m)->health).bits ())));
		float d = qc::VR_FBT_Dist (G->vr_fbt_case);
		if (G->vr_fbt_case == 12.0f)
		{
			G->vr_fbt_ref_sg_corpse = made;
			G->vr_fbt_ref_sg_sent = sent;
		}
		if (G->vr_fbt_case >= qk::VR_FBT_CROUCH)
		{
			bi::localcmd (qstr::flatcrouch_nl_2);
			qc::VR_Test_Print (Str (QI (
			    bi::sprintf (qstr::flatblood_crouched_eye_1f_over_the, eye.z - G->vr_fbt_aim.z, E (p)->v_angle.x).bits ())));
			if (qc::VR_FlatPlay (Ent (p)) != 0.0f)
			{
				t0 = (sent >= (G->vr_fbt_ref_sg_sent - 1.0f)) && (made >= (sent * 60.0f)) &&
				     (drawn >= (made * 0.899999976f));
				I (OFS_RETURN) = qc::VR_FBT_Name (G->vr_fbt_case).id ();
				bi::sprintf (qstr::s_it_bleeds_as_from_60, F (OFS_RETURN), sent, made, drawn, G->vr_fbt_ref_sg_sent, G->vr_fbt_ref_sg_corpse);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			}
		}
		else
		{
			if (!QI (qc::VR_FlatPlay (Ent (p))))
			{
			}
			else if (d == 60.0f)
			{
				G->vr_fbt_ref_tally = made;
				G->vr_fbt_ref_drawn = drawn;
				t0 = (sent > 0.0f) && (made > 0.0f);
				I (OFS_RETURN) = qc::VR_FBT_Name (G->vr_fbt_case).id ();
				bi::sprintf (qstr::s_it_bleeds_g_sent_g, F (OFS_RETURN), sent, made);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			}
			else
			{
				t0 = (sent > 0.0f) && (made >= (G->vr_fbt_ref_tally / 3.0f)) && (drawn >= (made * 0.899999976f));
				I (OFS_RETURN) = qc::VR_FBT_Name (G->vr_fbt_case).id ();
				bi::sprintf (qstr::s_it_bleeds_as_at_60, F (OFS_RETURN), sent, made, drawn, G->vr_fbt_ref_tally, G->vr_fbt_ref_drawn);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			}
		}
		G->vr_fbt_case = G->vr_fbt_case + 1.0f;
		if ((G->vr_fbt_quick == 3.0f) && (G->vr_fbt_case == 4.0f))
		{
			// (4: the grunt's shotgun shots alone)
			G->vr_fbt_case = qk::VR_FBT_CASES;
		}
		if ((G->vr_fbt_quick && (G->vr_fbt_quick != 3.0f)) && (G->vr_fbt_case == 13.0f))
		{
			G->vr_fbt_case = qk::VR_FBT_CROUCH;
		}
		qc::VR_FBT_To (0.0f);
		return;
	}
	// vr_flatblood_test 7: the shotgun at the limb, a tap every 36 frames until it pops (8 at most)
	if (G->vr_fbt_s == 7.0f)
	{
		if (G->vr_limb_pops > G->vr_fbt_pops0)
		{
			bi::localcmd (qstr::attack_nl_2);
			int t92 = qc::VR_FBT_Name (G->vr_fbt_case).id ();
			qc::VR_Test_Print (
			    Str (QI (bi::sprintf (qstr::flatblood_s_popped_by_shot_g, QF (t92), G->vr_fbt_shots).bits ())));
			qc::VR_FBT_To (6.0f);
			return;
		}
		float tick = G->vr_fbt_frames - (qbi::floor (G->vr_fbt_frames / 36.0f) * 36.0f);
		if (tick == 1.0f)
		{
			if (G->vr_fbt_shots >= 8.0f)
			{
				I (OFS_RETURN) = qc::VR_FBT_Name (G->vr_fbt_case).id ();
				bi::sprintf (qstr::s_the_limb_popped_by_8, F (OFS_RETURN));
				qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
				bi::localcmd (qstr::flatcrouch_nl_2);
				G->vr_fbt_case = G->vr_fbt_case + 1.0f;
				qc::VR_FBT_To (0.0f);
				return;
			}
			G->vr_fbt_shots = G->vr_fbt_shots + 1.0f;
			bi::localcmd (qstr::attack_nl);
		}
		if (tick == 3.0f)
		{
			bi::localcmd (qstr::attack_nl_2);
		}
		return;
	}
	// the limb popped: its fountain's blood, he still (frames 6-36 after it: the pop's own burst before)
	if (G->vr_fbt_s == 6.0f)
	{
		float t93 = qc::VR_Limb_TestFountains ();
		G->vr_fbt_fount = qbi::max_ (G->vr_fbt_fount, t93);
		if (G->vr_fbt_frames == 3.0f)
		{
			G->vr_gore_test_only = G->world;
		}
		if (G->vr_fbt_frames == 6.0f)
		{
			G->vr_fbt_made6 = qbi::cvar_hget (G->cvarh_vr_blood_tally);
			G->vr_fbt_drawn6 = qbi::cvar_hget (G->cvarh_vr_blood_tally_drawn);
		}
		if ((G->vr_fbt_quick == 5.0f) && (G->vr_fbt_frames == 4.0f))
		{
			bi::setorigin (Ent (p), E (p)->origin + (G->vr_fbt_fw * 3.0f));
		}
		if ((G->vr_fbt_frames == 8.0f) || (G->vr_fbt_frames == 24.0f))
		{
			bi::localcmd (qstr::screenshot_nl);
		}
		if (G->vr_fbt_frames < 36.0f)
		{
			return;
		}
		float popped = G->vr_limb_pops - G->vr_fbt_pops0;
		float fmade = qbi::cvar_hget (G->cvarh_vr_blood_tally) - G->vr_fbt_made6;
		float fdrawn = qbi::cvar_hget (G->cvarh_vr_blood_tally_drawn) - G->vr_fbt_drawn6;
		glm::vec3 eye2 = qc::VRGetHeadPos (Ent (p));
		glm::vec3 across = eye2 - G->vr_fbt_aim;
		across.z = 0.0f;
		bi::localcmd (qstr::flatcrouch_nl_2);
		int t94 = qc::VR_FBT_Name (G->vr_fbt_case).id ();
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::flatblood_s_joint_g_eye_1f, QF (t94), G->vr_fbt_bone, eye2.z - G->vr_fbt_aim.z, qbi::vlen (across))
		        .bits ())));
		qc::VR_Test_Print (
		    Str (QI (bi::sprintf (qstr::popped_g_fountains_g_frames_6, popped, G->vr_fbt_fount, fmade, fdrawn).bits ())));
		t0 = ((popped >= 1.0f) && (G->vr_fbt_fount >= 1.0f) && (fdrawn >= 60.0f)) && fdrawn >= (fmade * 0.5f);
		I (OFS_RETURN) = qc::VR_FBT_Name (G->vr_fbt_case).id ();
		bi::sprintf (qstr::s_the_stump_s_fountain_pours, F (OFS_RETURN), popped, G->vr_fbt_fount, fmade, fdrawn);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_fbt_case = G->vr_fbt_case + 1.0f;
		qc::VR_FBT_To (0.0f);
		return;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
