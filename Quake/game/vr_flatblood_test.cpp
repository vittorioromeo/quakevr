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
	float d, ternary, ternary_77502, t0;
	// float d = xCase - floor(xCase / 4) * 4;
	t0 = qbi::floor (xCase / 4.0f) * 4.0f;
	d = xCase - t0;
	// if(xCase >= VR_FBT_POP)
	if (xCase >= qk::VR_FBT_POP)
	{
		// d = xCase - VR_FBT_POP;
		d = xCase - qk::VR_FBT_POP;
		// return d == 0 ? 30 : (d == 1 ? 12 : 4);
		if (d == 0.0f)
		{
			ternary = 30.0f;
			return ternary;
		}
		if (d == 1.0f)
		{
			ternary_77502 = 12.0f;
		}
		else
		{
			ternary_77502 = 4.0f;
		}
		ternary = ternary_77502;
		return ternary;
	}
	// if(xCase >= VR_FBT_CROUCH)
	if (xCase >= qk::VR_FBT_CROUCH)
	{
		// if(d == 0) { return 20; }
		if (d == 0.0f)
		{
			return 20.0f;
		}
		// if(d == 1) { return 12; }
		if (d == 1.0f)
		{
			return 12.0f;
		}
		// if(d == 2) { return 6; }
		if (d == 2.0f)
		{
			return 6.0f;
		}
		// return 3;
		return 3.0f;
	}
	// if(d == 0) { return 60; }
	if (d == 0.0f)
	{
		return 60.0f;
	}
	// if(d == 1) { return 30; }
	if (d == 1.0f)
	{
		return 30.0f;
	}
	// if(d == 2) { return 12; }
	if (d == 2.0f)
	{
		return 12.0f;
	}
	// return 4;
	return 4.0f;
}

// vr_flatblood_test.qc:64
float VR_FBT_Gun (float xCase)
{
	const FnFrame frame (fnum::VR_FBT_Gun);
	float g_, t0, t1;
	// float g = floor(xCase / 4) - floor(xCase / 12) * 3;
	t0 = qbi::floor (xCase / 4.0f);
	t1 = qbi::floor (xCase / 12.0f) * 3.0f;
	g_ = t0 - t1;
	// if(g == 0) { return WID_SHOTGUN; }
	if (g_ == 0.0f)
	{
		return 4.0f;
	}
	// if(g == 1) { return WID_SUPER_SHOTGUN; }
	if (g_ == 1.0f)
	{
		return 5.0f;
	}
	// return WID_NAILGUN;
	return 6.0f;
}

// vr_flatblood_test.qc:72
Str VR_FBT_Name (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FBT_Name);
	float g_;
	int ternary, ternary_77502, ternary_77503, ternary_77504;
	// float g = VR_FBT_Gun(xCase);
	g_ = qc::VR_FBT_Gun (xCase);
	// if(xCase >= VR_FBT_POP)
	if (xCase >= qk::VR_FBT_POP)
	{
		// return sprintf("crouched by a corpse, a limb popped, %g units", VR_FBT_Dist(xCase));
		F (OFS_RETURN) = qc::VR_FBT_Dist (xCase);
		return bi::sprintf (qstr::crouched_by_a_corpse_a_limb, F (OFS_RETURN));
	}
	// return sprintf("%s, %s, %g units", xCase < 12 ? "a live grunt" : (xCase >= VR_FBT_CROUCH ? "crouched over a corpse ragdoll" : "a corpse ragdoll"),
	if (xCase < 12.0f)
	{
		ternary = qstr::a_live_grunt.id ();
	}
	else
	{
		if (xCase >= qk::VR_FBT_CROUCH)
		{
			ternary_77502 = qstr::crouched_over_a_corpse_ragdoll.id ();
		}
		else
		{
			ternary_77502 = qstr::a_corpse_ragdoll.id ();
		}
		ternary = ternary_77502;
		// g == WID_SHOTGUN ? "shotgun" : (g == WID_SUPER_SHOTGUN ? "super shotgun" : "nailgun"), VR_FBT_Dist(xCase));
	}
	if (g_ == 4.0f)
	{
		ternary_77503 = qstr::shotgun.id ();
	}
	else
	{
		if (g_ == 5.0f)
		{
			ternary_77504 = qstr::super_shotgun.id ();
		}
		else
		{
			ternary_77504 = qstr::nailgun.id ();
		}
		ternary_77503 = ternary_77504;
	}
	F (OFS_RETURN) = qc::VR_FBT_Dist (xCase);
	return bi::sprintf (qstr::s_s_g_units, ternary, ternary_77503, F (OFS_RETURN));
}

// vr_flatblood_test.qc:83
void VR_FBT_To (float xS)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FBT_To);
	// vr_fbt_s = xS;
	G->vr_fbt_s = xS;
	// vr_fbt_frames = 0;
	G->vr_fbt_frames = 0.0f;
	// };
}

// vr_flatblood_test.qc:89
void VR_FBT_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FBT_Finish);
	int ternary;
	bool t0;
	// localcmd(VR_FlatPlay(VR_Player()) ? "-attack\n-flatcrouch\n" : "vr_mock_button main trigger 0\nvr_mock_hand_aim main off\nvr_mock_hand_to_absolute 0\n");
	t0 = qc::VR_FlatPlay (Ent (QI (bi::find (G->world, fld::classname, qstr::player).bits ()))) != 0.0f;
	if (t0)
	{
		ternary = qstr::attack_nl_flatcrouch_nl.id ();
	}
	else
	{
		ternary = qstr::vr_mock_button_main_trigger_0.id ();
	}
	bi::localcmd (Str (ternary));
	// if(vr_fbt_m != world)
	if (G->vr_fbt_m != G->world)
	{
		// remove(vr_fbt_m);
		bi::remove (G->vr_fbt_m);
		// vr_fbt_m = world;
		G->vr_fbt_m = G->world;
	}
	// vr_gore_test_only = world;
	G->vr_gore_test_only = G->world;
	// vr_fbt_on = 0;
	G->vr_fbt_on = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// localcmd("vr_blood_emitters\n"); // (pcopt E: the blood by emitter after the verdict; its last line "blood emitters: made")
	bi::localcmd (qstr::vr_blood_emitters_nl);
	// };
}

// vr_flatblood_test.qc:103
glm::vec3 VR_FBT_Mid ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FBT_Mid);
	// return (vr_fbt_m.absmin + vr_fbt_m.absmax) * 0.5;
	return (E (G->vr_fbt_m)->absmin + E (G->vr_fbt_m)->absmax) * 0.5f;
}

// vr_flatblood_test.qc:110
void VR_FBT_Stand (Ent p, float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FBT_Stand);
	float ternary_77516;
	glm::vec3 mid, onBone, onLimb, ternary, at, eye, a, v0;
	// vector mid = VR_FBT_Mid();
	mid = qc::VR_FBT_Mid ();
	// vector onBone = limbplace(vr_fbt_m, 0, 3);
	onBone = bi::limbplace (G->vr_fbt_m, 0.0f, 3.0f);
	// if(vr_fbt_case >= 12 && onBone != '0 0 0')
	if ((G->vr_fbt_case >= 12.0f) && qvne (onBone, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// mid = onBone;
		mid = onBone;
	}
	// vector onLimb = vr_fbt_case >= VR_FBT_POP ? limbplace(vr_fbt_m, vr_fbt_bone, 3) : '0 0 0';
	if (G->vr_fbt_case >= qk::VR_FBT_POP)
	{
		v0 = bi::limbplace (G->vr_fbt_m, G->vr_fbt_bone, 3.0f);
		ternary = v0;
	}
	else
	{
		ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	onLimb = ternary;
	// if(onLimb != '0 0 0')
	if (qvne (onLimb, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// mid = onLimb; // (the limb to pop)
		mid = onLimb;
	}
	// vector at = mid - vr_fbt_fw * (vr_fbt_case >= VR_FBT_CROUCH ? xDist : xDist + 16);
	if (G->vr_fbt_case >= qk::VR_FBT_CROUCH)
	{
		ternary_77516 = xDist;
	}
	else
	{
		ternary_77516 = xDist + 16.0f;
	}
	at = mid - (G->vr_fbt_fw * ternary_77516);
	// at_z = vr_fbt_home_z;
	at.z = G->vr_fbt_home.z;
	// setorigin(p, at);
	bi::setorigin (p, at);
	// p.velocity = '0 0 0';
	p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// vector eye = VRGetHeadPos(p);
	eye = qc::VRGetHeadPos (p);
	// if(vr_fbt_case < 12)
	if (G->vr_fbt_case < 12.0f)
	{
		// mid_z = vr_fbt_m.absmin_z + vr_fbt_m.size_z * 0.75; // (a grunt standing: its chest, a little under his eye)
		mid.z = E (G->vr_fbt_m)->absmin.z + (E (G->vr_fbt_m)->size.z * 0.75f);
	}
	// vr_fbt_aim = mid;
	G->vr_fbt_aim = mid;
	// vector a = vectoangles(mid - eye);
	a = bi::vectoangles (mid - eye);
	// a_x = -a_x;
	a.x = 0.0f - a.x;
	// p.angles = a;
	p.set (&qfields::angles, a);
	// p.v_angle = a;
	p.set (&qfields::v_angle, a);
	// p.fixangle = TRUE;
	p.set (&qfields::fixangle, 1.0f);
	// };
}

// vr_flatblood_test.qc:140
void VR_FBT_Begin (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FBT_Begin);
	float t0, t1, t2;
	// VR_Test_BeginFlags("flatblood", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::flatblood, qk::VR_TEST_LOUD);
	// if(!VR_FlatPlay(p))
	t0 = qc::VR_FlatPlay (p);
	if (!QI (t0))
	{
		// localcmd("vr_mock_hand_to_absolute 1\n");
		bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
	}
	// vr_fbt_on = 1;
	G->vr_fbt_on = 1.0f;
	// vr_fbt_case = 0;
	G->vr_fbt_case = 0.0f;
	// vr_fbt_quick = FALSE;
	G->vr_fbt_quick = 0.0f;
	// vr_fbt_home = p.origin;
	G->vr_fbt_home = E (p)->origin;
	// makevectors('0 1 0' * p.v_angle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	// vr_fbt_fw = v_forward;
	G->vr_fbt_fw = G->v_forward;
	// VR_Test_Print(sprintf("flatblood: flat play %g, near fade %g cull %g, mist near %g\n", VR_FlatPlay(p),
	// cvar_hget(cvarh_vr_particle_near_fade), cvar_hget(cvarh_vr_particle_near_cull), cvar_hget(cvarh_vr_gore_mist_near)));
	t0 = qc::VR_FlatPlay (p);
	t1 = qbi::cvar_hget (G->cvarh_vr_particle_near_fade);
	t2 = qbi::cvar_hget (G->cvarh_vr_particle_near_cull);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_gore_mist_near);
	qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::flatblood_flat_play_g_near_fade, t0, t1, t2, F (OFS_RETURN)).bits ())));
	// VR_FBT_To(0);
	qc::VR_FBT_To (0.0f);
	// };
}

// vr_flatblood_test.qc:158
void VR_FlatBloodTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatBloodTest_Frame);
	float ask, corpse, ternary, ternary_77507, crouch, ternary_77509, ternary_77513, g_, sent, made, drawn, d, tick,
	    popped, fmade, fdrawn, t0, t1;
	int p, oldself;
	glm::vec3 mid, way, eye, eye2, across, v0;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(!vr_fbt_on)
	if (!QI (G->vr_fbt_on))
	{
		// float ask = cvar_hget(cvarh_vr_flatblood_test);
		ask = qbi::cvar_hget (G->cvarh_vr_flatblood_test);
		// if(!ask || !p)
		if ((!ask) || QCPP_ENOT (p))
		{
			// return;
			return;
		}
		// cvar_set("vr_flatblood_test", "0");
		bi::cvar_set (qstr::vr_flatblood_test, qstr::n0);
		// if(ask >= 1 && ask <= 7)
		if ((ask >= 1.0f) && (ask <= 7.0f))
		{
			// VR_FBT_Begin(p);
			qc::VR_FBT_Begin (Ent (p));
			// if(ask >= 5)
			if (ask >= 5.0f)
			{
				// vr_fbt_quick = ask - 1; // (5: the limb pops, crouched by a corpse; 6: and he steps 3 units 4 frames after; 7: shot)
				G->vr_fbt_quick = ask - 1.0f;
				// vr_fbt_case = VR_FBT_POP;
				G->vr_fbt_case = qk::VR_FBT_POP;
				// return;
				return;
			}
			// else if(ask == 4)
			if (ask == 4.0f)
			{
				// vr_fbt_quick = 3; // (4: the grunt's shotgun shots, a picture of each)
				G->vr_fbt_quick = 3.0f;
				// return;
				return;
			}
			// else if(ask >= 2)
			if (ask >= 2.0f)
			{
				// vr_fbt_case = 12; // (2: the corpse's shotgun shot from 60, then the crouched ones; 3: and a picture of
				G->vr_fbt_case = 12.0f;
				// vr_fbt_quick = ask - 1; // each crouched shot's blood, 4 frames after it)
				G->vr_fbt_quick = ask - 1.0f;
			}
			// return;
		}
		return;
	}
	// vr_fbt_frames = vr_fbt_frames + 1;
	G->vr_fbt_frames = G->vr_fbt_frames + 1.0f;
	// if(vr_fbt_frames > VR_FBT_GIVEUP)
	if (G->vr_fbt_frames > qk::VR_FBT_GIVEUP)
	{
		// VR_Test_Check(FALSE, sprintf("timed out in state %g (%s)", vr_fbt_s, VR_FBT_Name(vr_fbt_case)));
		I (OFS_RETURN) = qc::VR_FBT_Name (G->vr_fbt_case).id ();
		bi::sprintf (qstr::timed_out_in_state_g_s, G->vr_fbt_s, F (OFS_RETURN));
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		// VR_FBT_Finish();
		qc::VR_FBT_Finish ();
		// return;
		return;
	}
	// entity oldself = self;
	oldself = G->self.ofs ();
	// float corpse = vr_fbt_case >= 12;
	corpse = G->vr_fbt_case >= 12.0f;
	// if(vr_fbt_s == 0) // a fresh target ahead
	if (G->vr_fbt_s == 0.0f)
	{
		// if(vr_fbt_case >= (vr_fbt_quick >= 4 ? VR_FBT_POP + 3 : VR_FBT_CASES))
		if (G->vr_fbt_quick >= 4.0f)
		{
			ternary = 31.0f;
		}
		else
		{
			ternary = 28.0f;
		}
		if (G->vr_fbt_case >= ternary)
		{
			// VR_FBT_Finish();
			qc::VR_FBT_Finish ();
			// return;
			return;
		}
		// if(vr_fbt_m != world)
		if (G->vr_fbt_m != G->world)
		{
			// remove(vr_fbt_m);
			bi::remove (G->vr_fbt_m);
		}
		// setorigin(p, vr_fbt_home);
		bi::setorigin (Ent (p), G->vr_fbt_home);
		// vr_fbt_m = VR_Test_Spawn(p, 0, vr_fbt_home + vr_fbt_fw * 96, vectoyaw(vr_fbt_fw * -1));
		v0 = G->vr_fbt_home + (G->vr_fbt_fw * 96.0f);
		G->vr_fbt_m = qc::VR_Test_Spawn (Ent (p), 0.0f, v0, bi::vectoyaw (G->vr_fbt_fw * -1.0f));
		// if(vr_fbt_m == world)
		if (G->vr_fbt_m == G->world)
		{
			// VR_Test_Check(FALSE, "a grunt spawned");
			qc::VR_Test_Check (0.0f, qstr::a_grunt_spawned);
			// VR_FBT_Finish();
			qc::VR_FBT_Finish ();
			// return;
			return;
		}
		// self = p;
		G->self = Ent (p);
		// VR_WeaponUtil_EntAddWeapon(p, VR_FBT_Gun(vr_fbt_case)); // (owned, and in the hand: as vr_nail_test gives it)
		qc::VR_WeaponUtil_EntAddWeapon (Ent (p), qc::VR_FBT_Gun (G->vr_fbt_case));
		// VRGiveEntWeapon(p, cVR_MainHand, VR_FBT_Gun(vr_fbt_case), 0, 50);
		F (OFS_RETURN) = qc::VR_FBT_Gun (G->vr_fbt_case);
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, F (OFS_RETURN), 0.0f, 50.0f);
		// p.ammo_shells = 100;
		Ent (p).set (&qfields::ammo_shells, 100.0f);
		// p.ammo_nails = 200;
		Ent (p).set (&qfields::ammo_nails, 200.0f);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
		// self = oldself;
		G->self = Ent (oldself);
		// VR_FBT_To(1);
		qc::VR_FBT_To (1.0f);
		// return;
		return;
	}
	// if(vr_fbt_s == 1) // its spawn done (a few frames); a corpse killed whole and let settle
	if (G->vr_fbt_s == 1.0f)
	{
		// if(vr_fbt_frames < 10)
		if (G->vr_fbt_frames < 10.0f)
		{
			// return;
			return;
		}
		// if(!corpse)
		if (!QI (corpse))
		{
			// vr_fbt_m.health = 100000;
			G->vr_fbt_m.set (&qfields::health, 100000.0f);
			// VR_FBT_To(3);
			qc::VR_FBT_To (3.0f);
			// return;
			return;
		}
		// T_Damage(vr_fbt_m, world, p, vr_fbt_m.health + 1);
		qc::T_Damage (G->vr_fbt_m, G->world, Ent (p), E (G->vr_fbt_m)->health + 1.0f);
		// vr_fbt_still = 0;
		G->vr_fbt_still = 0.0f;
		// vr_fbt_last = VR_FBT_Mid();
		G->vr_fbt_last = qc::VR_FBT_Mid ();
		// VR_FBT_To(2);
		qc::VR_FBT_To (2.0f);
		// return;
		return;
	}
	// if(vr_fbt_s == 2) // the corpse settling: its middle still for 36 frames
	if (G->vr_fbt_s == 2.0f)
	{
		// vector mid = VR_FBT_Mid();
		mid = qc::VR_FBT_Mid ();
		// vr_fbt_still = vlen(mid - vr_fbt_last) < 0.6 ? vr_fbt_still + 1 : 0;
		t0 = qbi::vlen (mid - G->vr_fbt_last) < 0.600000024f;
		if (QI (t0))
		{
			ternary_77507 = G->vr_fbt_still + 1.0f;
		}
		else
		{
			ternary_77507 = 0.0f;
		}
		G->vr_fbt_still = ternary_77507;
		// vr_fbt_last = mid;
		G->vr_fbt_last = mid;
		// if(isragdoll(vr_fbt_m) && vr_fbt_still >= 36 && vr_fbt_frames >= 36)
		t0 = bi::isragdoll (G->vr_fbt_m);
		t0 = t0 && (G->vr_fbt_still >= 36.0f);
		if (t0 && (G->vr_fbt_frames >= 36.0f))
		{
			// VR_FBT_To(3);
			qc::VR_FBT_To (3.0f);
		}
		// return;
		return;
	}
	// if(vr_fbt_s == 3) // he stands there, the view on it; the hands settle onto the view (36 frames: the flat hand's lag)
	if (G->vr_fbt_s == 3.0f)
	{
		// float crouch = vr_fbt_case >= VR_FBT_CROUCH;
		crouch = G->vr_fbt_case >= qk::VR_FBT_CROUCH;
		// if(crouch && vr_fbt_frames == 1)
		if (crouch && (G->vr_fbt_frames == 1.0f))
		{
			// vr_fbt_bone = vr_fbt_case >= VR_FBT_POP ? VR_Limb_TestBone(vr_fbt_m) : 0;
			if (G->vr_fbt_case >= qk::VR_FBT_POP)
			{
				t0 = qc::VR_Limb_TestBone (G->vr_fbt_m);
				ternary_77509 = t0;
			}
			else
			{
				ternary_77509 = 0.0f;
			}
			G->vr_fbt_bone = ternary_77509;
			// localcmd("+flatcrouch\n"); // (Left Ctrl's hold, the console's way)
			bi::localcmd (qstr::flatcrouch_nl);
		}
		// VR_FBT_Stand(p, VR_FBT_Dist(vr_fbt_case));
		qc::VR_FBT_Stand (Ent (p), qc::VR_FBT_Dist (G->vr_fbt_case));
		// if(!corpse)
		if (!QI (corpse))
		{
			// if(vr_fbt_frames == 1)
			if (G->vr_fbt_frames == 1.0f)
			{
				// vr_fbt_last = vr_fbt_m.origin;
				G->vr_fbt_last = E (G->vr_fbt_m)->origin;
			}
			// setorigin(vr_fbt_m, vr_fbt_last); // (kept where it stood: it turns to him, it doesn't walk)
			bi::setorigin (G->vr_fbt_m, G->vr_fbt_last);
			// vr_fbt_m.velocity = '0 0 0';
			G->vr_fbt_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		// if(!VR_FlatPlay(p))
		t0 = qc::VR_FlatPlay (Ent (p));
		if (!QI (t0))
		{
			// vector way = normalize(vr_fbt_aim - VRGetHeadPos(p));
			QSETV (OFS_RETURN, qc::VRGetHeadPos (Ent (p)));
			way = qbi::normalize (G->vr_fbt_aim - QV (OFS_RETURN));
			// vr_fbt_aim - way * (VR_FBT_Dist(vr_fbt_case) + 16), vr_fbt_aim + way * 8000));
			t0 = qc::VR_FBT_Dist (G->vr_fbt_case) + 16.0f;
			bi::localcmd (
			    bi::sprintf (qstr::vr_mock_hand_to_main_v, G->vr_fbt_aim - (way * t0), G->vr_fbt_aim + (way * 8000.0f)));
		}
		// if(vr_fbt_frames < (crouch ? 72 : 36)) // (crouched: the crouch's own travel too)
		if (crouch != 0.0f)
		{
			ternary_77513 = 72.0f;
		}
		else
		{
			ternary_77513 = 36.0f;
		}
		if (G->vr_fbt_frames < ternary_77513)
		{
			// return;
			return;
		}
		// p.fixangle = FALSE;
		Ent (p).set (&qfields::fixangle, 0.0f);
		// vr_fbt_sent0 = vr_blood_sent;
		G->vr_fbt_sent0 = G->vr_blood_sent;
		// vr_fbt_tally0 = cvar_hget(cvarh_vr_blood_tally);
		G->vr_fbt_tally0 = qbi::cvar_hget (G->cvarh_vr_blood_tally);
		// vr_fbt_drawn0 = cvar_hget(cvarh_vr_blood_tally_drawn);
		G->vr_fbt_drawn0 = qbi::cvar_hget (G->cvarh_vr_blood_tally_drawn);
		// vr_fbt_clip0 = VRGetEntWeaponInst(p, cVR_MainHand).wi_clip + p.ammo_shells * 1000 + p.ammo_nails * 1000000;
		t0 = E (qc::VRGetEntWeaponInst (Ent (p), qk::cVR_MainHand))->wi_clip;
		t0 = t0 + (E (p)->ammo_shells * 1000.0f);
		G->vr_fbt_clip0 = t0 + (E (p)->ammo_nails * 1000000.0f);
		// if(vr_fbt_case >= VR_FBT_POP)
		if (G->vr_fbt_case >= qk::VR_FBT_POP)
		{
			// vr_fbt_pops0 = vr_limb_pops;
			G->vr_fbt_pops0 = G->vr_limb_pops;
			// vr_fbt_fount = 0;
			G->vr_fbt_fount = 0.0f;
			// if(vr_fbt_quick == 6 && VR_FlatPlay(p))
			if (G->vr_fbt_quick == 6.0f && qc::VR_FlatPlay (Ent (p)))
			{
				// vr_fbt_shots = 0;
				G->vr_fbt_shots = 0.0f;
				// VR_FBT_To(7); // (7: shot with the shotgun at the limb, a tap a second until it pops)
				qc::VR_FBT_To (7.0f);
				// return;
				return;
			}
			// vr_gore_test_only = vr_fbt_m;
			G->vr_gore_test_only = G->vr_fbt_m;
			// cvar_set("vr_limb_test", "24");
			bi::cvar_set (qstr::vr_limb_test, qstr::n24);
			// VR_FBT_To(6);
			qc::VR_FBT_To (6.0f);
			// return;
			return;
		}
		// if(VR_FlatPlay(p))
		t0 = qc::VR_FlatPlay (Ent (p)) != 0.0f;
		if (QI (t0))
		{
			// localcmd("+attack\n"); // (flat: the real input, the view's aim)
			bi::localcmd (qstr::attack_nl);
			// VR_FBT_To(4);
			qc::VR_FBT_To (4.0f);
			// return;
			return;
		}
		// self = p;
		G->self = Ent (p);
		// float g = VR_FBT_Gun(vr_fbt_case);
		g_ = qc::VR_FBT_Gun (G->vr_fbt_case);
		// if(g == WID_SHOTGUN) { W_FireShotgun(cVR_MainHand); }
		if (g_ == 4.0f)
		{
			qc::W_FireShotgun (qk::cVR_MainHand);
			// else if(g == WID_SUPER_SHOTGUN) { W_FireSuperShotgun(cVR_MainHand); }
		}
		else if (g_ == 5.0f)
		{
			qc::W_FireSuperShotgun (qk::cVR_MainHand);
			// else { W_FireSpikes(cVR_MainHand, 0); }
		}
		else
		{
			qc::W_FireSpikes (qk::cVR_MainHand, 0.0f);
			// self = oldself;
		}
		G->self = Ent (oldself);
		// VR_FBT_To(5);
		qc::VR_FBT_To (5.0f);
		// return;
		return;
	}
	// if(vr_fbt_s == 4) // the shot: a tap (one frame of +attack: one shot, the counts its own), then a nail's flight and
	if (G->vr_fbt_s == 4.0f)
	{
		// if(vr_fbt_frames >= 2)
		if (G->vr_fbt_frames >= 2.0f)
		{
			// localcmd("-attack\n");
			bi::localcmd (qstr::attack_nl_2);
			// VR_FBT_To(5);
			qc::VR_FBT_To (5.0f);
		}
		// return;
		return;
	}
	// if(vr_fbt_s == 5)
	if (G->vr_fbt_s == 5.0f)
	{
		// if(((vr_fbt_quick == 2 && vr_fbt_case >= VR_FBT_CROUCH) || vr_fbt_quick == 3) && vr_fbt_frames == 4)
		t0 = (G->vr_fbt_quick == 2.0f) && (G->vr_fbt_case >= qk::VR_FBT_CROUCH);
		t0 = t0 || (G->vr_fbt_quick == 3.0f);
		t1 = G->vr_fbt_frames == 4.0f;
		if (t0 && t1)
		{
			// localcmd("screenshot\n");
			bi::localcmd (qstr::screenshot_nl);
		}
		// if(vr_fbt_frames < 18)
		if (G->vr_fbt_frames < 18.0f)
		{
			// return;
			return;
		}
		// float sent = vr_blood_sent - vr_fbt_sent0;
		sent = G->vr_blood_sent - G->vr_fbt_sent0;
		// float made = cvar_hget(cvarh_vr_blood_tally) - vr_fbt_tally0;
		made = qbi::cvar_hget (G->cvarh_vr_blood_tally) - G->vr_fbt_tally0;
		// float drawn = cvar_hget(cvarh_vr_blood_tally_drawn) - vr_fbt_drawn0;
		drawn = qbi::cvar_hget (G->cvarh_vr_blood_tally_drawn) - G->vr_fbt_drawn0;
		// vector eye = VRGetHeadPos(p);
		eye = qc::VRGetHeadPos (Ent (p));
		// VR_Test_Print(sprintf("flatblood: %s: eye %v, its box %v .. %v,", VR_FBT_Name(vr_fbt_case), eye, vr_fbt_m.absmin,
		I (OFS_RETURN) = qc::VR_FBT_Name (G->vr_fbt_case).id ();
		// vr_fbt_m.absmax));
		qc::VR_Test_Print (Str (QI (
		    bi::sprintf (qstr::flatblood_s_eye_v_its_box, F (OFS_RETURN), eye, E (G->vr_fbt_m)->absmin, E (G->vr_fbt_m)->absmax)
		        .bits ())));
		// VR_Test_Print(sprintf(" blood sent %g, particles %g, drawn %g, its health %g\n", sent, made, drawn, vr_fbt_m.health));
		qc::VR_Test_Print (Str (
		    QI (bi::sprintf (qstr::blood_sent_g_particles_g_drawn, sent, made, drawn, E (G->vr_fbt_m)->health).bits ())));
		// float d = VR_FBT_Dist(vr_fbt_case);
		d = qc::VR_FBT_Dist (G->vr_fbt_case);
		// if(vr_fbt_case == 12)
		if (G->vr_fbt_case == 12.0f)
		{
			// vr_fbt_ref_sg_corpse = made;
			G->vr_fbt_ref_sg_corpse = made;
			// vr_fbt_ref_sg_sent = sent;
			G->vr_fbt_ref_sg_sent = sent;
		}
		// if(vr_fbt_case >= VR_FBT_CROUCH)
		if (G->vr_fbt_case >= qk::VR_FBT_CROUCH)
		{
			// localcmd("-flatcrouch\n");
			bi::localcmd (qstr::flatcrouch_nl_2);
			// VR_Test_Print(sprintf("flatblood: crouched: eye %.1f over the point, pitch %.0f\n", eye_z - vr_fbt_aim_z, p.v_angle_x));
			qc::VR_Test_Print (Str (QI (
			    bi::sprintf (qstr::flatblood_crouched_eye_1f_over_the, eye.z - G->vr_fbt_aim.z, E (p)->v_angle.x).bits ())));
			// if(VR_FlatPlay(p))
			t0 = qc::VR_FlatPlay (Ent (p)) != 0.0f;
			if (QI (t0))
			{
				// VR_Test_Check(sent >= vr_fbt_ref_sg_sent - 1 && made >= sent * 60 && drawn >= made * 0.9,
				t0 = sent >= (G->vr_fbt_ref_sg_sent - 1.0f);
				if (QI (t0))
				{
					t1 = made >= (sent * 60.0f);
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = drawn >= (made * 0.899999976f);
				}
				t0 = t0 && t1;
				// VR_FBT_Name(vr_fbt_case), sent, made, drawn, vr_fbt_ref_sg_sent, vr_fbt_ref_sg_corpse));
				I (OFS_RETURN) = qc::VR_FBT_Name (G->vr_fbt_case).id ();
				bi::sprintf (qstr::s_it_bleeds_as_from_60, F (OFS_RETURN), sent, made, drawn, G->vr_fbt_ref_sg_sent, G->vr_fbt_ref_sg_corpse);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			}
			// else if(!VR_FlatPlay(p))
		}
		else
		{
			t0 = qc::VR_FlatPlay (Ent (p));
			if (!QI (t0))
			{
				// else if(d == 60)
			}
			else if (d == 60.0f)
			{
				// vr_fbt_ref_tally = made;
				G->vr_fbt_ref_tally = made;
				// vr_fbt_ref_drawn = drawn;
				G->vr_fbt_ref_drawn = drawn;
				// VR_Test_Check(sent > 0 && made > 0, sprintf("%s: it bleeds (%g sent, %g particles)", VR_FBT_Name(vr_fbt_case),
				t0 = (sent > 0.0f) && (made > 0.0f);
				I (OFS_RETURN) = qc::VR_FBT_Name (G->vr_fbt_case).id ();
				// sent, made));
				bi::sprintf (qstr::s_it_bleeds_g_sent_g, F (OFS_RETURN), sent, made);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				// else
				// VR_Test_Check(sent > 0 && made >= vr_fbt_ref_tally / 3 && drawn >= made * 0.9,
			}
			else
			{
				t0 = sent > 0.0f;
				if (QI (t0))
				{
					t1 = made >= (G->vr_fbt_ref_tally / 3.0f);
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = drawn >= (made * 0.899999976f);
				}
				t0 = t0 && t1;
				// sprintf("%s: it bleeds as at 60 (%g sent, %g particles, %g drawn; at 60: %g, %g)", VR_FBT_Name(vr_fbt_case),
				I (OFS_RETURN) = qc::VR_FBT_Name (G->vr_fbt_case).id ();
				// sent, made, drawn, vr_fbt_ref_tally, vr_fbt_ref_drawn));
				bi::sprintf (qstr::s_it_bleeds_as_at_60, F (OFS_RETURN), sent, made, drawn, G->vr_fbt_ref_tally, G->vr_fbt_ref_drawn);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				// vr_fbt_case = vr_fbt_case + 1;
			}
		}
		G->vr_fbt_case = G->vr_fbt_case + 1.0f;
		// if(vr_fbt_quick == 3 && vr_fbt_case == 4)
		if ((G->vr_fbt_quick == 3.0f) && (G->vr_fbt_case == 4.0f))
		{
			// vr_fbt_case = VR_FBT_CASES; // (4: the grunt's shotgun shots alone)
			G->vr_fbt_case = qk::VR_FBT_CASES;
		}
		// if(vr_fbt_quick && vr_fbt_quick != 3 && vr_fbt_case == 13)
		if ((G->vr_fbt_quick && (G->vr_fbt_quick != 3.0f)) && (G->vr_fbt_case == 13.0f))
		{
			// vr_fbt_case = VR_FBT_CROUCH;
			G->vr_fbt_case = qk::VR_FBT_CROUCH;
		}
		// VR_FBT_To(0);
		qc::VR_FBT_To (0.0f);
		// return;
		return;
	}
	// if(vr_fbt_s == 7) // vr_flatblood_test 7: the shotgun at the limb, a tap every 36 frames until it pops (8 at most)
	if (G->vr_fbt_s == 7.0f)
	{
		// if(vr_limb_pops > vr_fbt_pops0)
		if (G->vr_limb_pops > G->vr_fbt_pops0)
		{
			// localcmd("-attack\n");
			bi::localcmd (qstr::attack_nl_2);
			// VR_Test_Print(sprintf("flatblood: %s: popped by shot %g\n", VR_FBT_Name(vr_fbt_case), vr_fbt_shots));
			I (OFS_RETURN) = qc::VR_FBT_Name (G->vr_fbt_case).id ();
			qc::VR_Test_Print (
			    Str (QI (bi::sprintf (qstr::flatblood_s_popped_by_shot_g, F (OFS_RETURN), G->vr_fbt_shots).bits ())));
			// VR_FBT_To(6);
			qc::VR_FBT_To (6.0f);
			// return;
			return;
		}
		// float tick = vr_fbt_frames - floor(vr_fbt_frames / 36) * 36;
		t0 = qbi::floor (G->vr_fbt_frames / 36.0f) * 36.0f;
		tick = G->vr_fbt_frames - t0;
		// if(tick == 1)
		if (tick == 1.0f)
		{
			// if(vr_fbt_shots >= 8)
			if (G->vr_fbt_shots >= 8.0f)
			{
				// VR_Test_Check(FALSE, sprintf("%s: the limb popped by 8 shots", VR_FBT_Name(vr_fbt_case)));
				I (OFS_RETURN) = qc::VR_FBT_Name (G->vr_fbt_case).id ();
				bi::sprintf (qstr::s_the_limb_popped_by_8, F (OFS_RETURN));
				qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
				// localcmd("-flatcrouch\n");
				bi::localcmd (qstr::flatcrouch_nl_2);
				// vr_fbt_case = vr_fbt_case + 1;
				G->vr_fbt_case = G->vr_fbt_case + 1.0f;
				// VR_FBT_To(0);
				qc::VR_FBT_To (0.0f);
				// return;
				return;
			}
			// vr_fbt_shots = vr_fbt_shots + 1;
			G->vr_fbt_shots = G->vr_fbt_shots + 1.0f;
			// localcmd("+attack\n");
			bi::localcmd (qstr::attack_nl);
		}
		// if(tick == 3)
		if (tick == 3.0f)
		{
			// localcmd("-attack\n");
			bi::localcmd (qstr::attack_nl_2);
		}
		// return;
		return;
	}
	// if(vr_fbt_s == 6) // the limb popped: its fountain's blood, he still (frames 6-36 after it: the pop's own burst before)
	if (G->vr_fbt_s == 6.0f)
	{
		// vr_fbt_fount = max(vr_fbt_fount, VR_Limb_TestFountains());
		F (OFS_RETURN) = qc::VR_Limb_TestFountains ();
		G->vr_fbt_fount = qbi::max_ (G->vr_fbt_fount, F (OFS_RETURN));
		// if(vr_fbt_frames == 3)
		if (G->vr_fbt_frames == 3.0f)
		{
			// vr_gore_test_only = world;
			G->vr_gore_test_only = G->world;
		}
		// if(vr_fbt_frames == 6)
		if (G->vr_fbt_frames == 6.0f)
		{
			// vr_fbt_made6 = cvar_hget(cvarh_vr_blood_tally);
			G->vr_fbt_made6 = qbi::cvar_hget (G->cvarh_vr_blood_tally);
			// vr_fbt_drawn6 = cvar_hget(cvarh_vr_blood_tally_drawn);
			G->vr_fbt_drawn6 = qbi::cvar_hget (G->cvarh_vr_blood_tally_drawn);
		}
		// if(vr_fbt_quick == 5 && vr_fbt_frames == 4)
		if ((G->vr_fbt_quick == 5.0f) && (G->vr_fbt_frames == 4.0f))
		{
			// setorigin(p, p.origin + vr_fbt_fw * 3);
			bi::setorigin (Ent (p), E (p)->origin + (G->vr_fbt_fw * 3.0f));
		}
		// if(vr_fbt_frames == 8 || vr_fbt_frames == 24)
		if ((G->vr_fbt_frames == 8.0f) || (G->vr_fbt_frames == 24.0f))
		{
			// localcmd("screenshot\n");
			bi::localcmd (qstr::screenshot_nl);
		}
		// if(vr_fbt_frames < 36)
		if (G->vr_fbt_frames < 36.0f)
		{
			// return;
			return;
		}
		// float popped = vr_limb_pops - vr_fbt_pops0;
		popped = G->vr_limb_pops - G->vr_fbt_pops0;
		// float fmade = cvar_hget(cvarh_vr_blood_tally) - vr_fbt_made6;
		fmade = qbi::cvar_hget (G->cvarh_vr_blood_tally) - G->vr_fbt_made6;
		// float fdrawn = cvar_hget(cvarh_vr_blood_tally_drawn) - vr_fbt_drawn6;
		fdrawn = qbi::cvar_hget (G->cvarh_vr_blood_tally_drawn) - G->vr_fbt_drawn6;
		// vector eye2 = VRGetHeadPos(p);
		eye2 = qc::VRGetHeadPos (Ent (p));
		// vector across = eye2 - vr_fbt_aim;
		across = eye2 - G->vr_fbt_aim;
		// across_z = 0;
		across.z = 0.0f;
		// localcmd("-flatcrouch\n");
		bi::localcmd (qstr::flatcrouch_nl_2);
		// VR_Test_Print(sprintf("flatblood: %s: joint %g, eye %.1f over it, %.1f across;", VR_FBT_Name(vr_fbt_case), vr_fbt_bone,
		I (OFS_RETURN) = qc::VR_FBT_Name (G->vr_fbt_case).id ();
		// eye2_z - vr_fbt_aim_z, vlen(across)));
		t0 = eye2.z - G->vr_fbt_aim.z;
		t1 = F (OFS_RETURN);
		F (OFS_RETURN) = qbi::vlen (across);
		qc::VR_Test_Print (
		    Str (QI (bi::sprintf (qstr::flatblood_s_joint_g_eye_1f, t1, G->vr_fbt_bone, t0, F (OFS_RETURN)).bits ())));
		// fdrawn));
		qc::VR_Test_Print (
		    Str (QI (bi::sprintf (qstr::popped_g_fountains_g_frames_6, popped, G->vr_fbt_fount, fmade, fdrawn).bits ())));
		// VR_Test_Check(popped >= 1 && vr_fbt_fount >= 1 && fdrawn >= 60 && fdrawn >= fmade * 0.5,
		t0 = (popped >= 1.0f) && (G->vr_fbt_fount >= 1.0f);
		t1 = fdrawn >= 60.0f;
		t0 = (t0 && t1) && fdrawn >= (fmade * 0.5f);
		// VR_FBT_Name(vr_fbt_case), popped, vr_fbt_fount, fmade, fdrawn));
		I (OFS_RETURN) = qc::VR_FBT_Name (G->vr_fbt_case).id ();
		bi::sprintf (qstr::s_the_stump_s_fountain_pours, F (OFS_RETURN), popped, G->vr_fbt_fount, fmade, fdrawn);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_fbt_case = vr_fbt_case + 1;
		G->vr_fbt_case = G->vr_fbt_case + 1.0f;
		// VR_FBT_To(0);
		qc::VR_FBT_To (0.0f);
		// return;
		return;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FBT_Dist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FBT_Dist (F (OFS_PARM0));
}
void VR_FBT_Gun ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FBT_Gun (F (OFS_PARM0));
}
void VR_FBT_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FBT_Name (F (OFS_PARM0)).id ();
}
void VR_FBT_To ()
{
	float* const qg = qcvm->globals;
	qc::VR_FBT_To (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FBT_Finish ()
{
	float* const qg = qcvm->globals;
	qc::VR_FBT_Finish ();
	QCPP_DONEG ();
}
void VR_FBT_Mid ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FBT_Mid ();
	QSETV (OFS_RETURN, r);
}
void VR_FBT_Stand ()
{
	float* const qg = qcvm->globals;
	qc::VR_FBT_Stand (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FBT_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_FBT_Begin (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FlatBloodTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatBloodTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
