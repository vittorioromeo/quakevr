// vr_embed_1108_test.cpp -- the game code of QuakeC's vr_embed_1108_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "world.h" // (MOVE_)
#include "game_consts.h"
#include "decls/vr_embed.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_carry.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_embed_1108_test.h"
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
constexpr int VR_E8_Begin = 4230;
constexpr int VR_E8_Next = 4231;
constexpr int VR_E8_Step = 4232;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_force_grab_finds_the_blade {59720}; // "a force grab finds the blade in its own host (found %s, t..."
constexpr game::StrImm a_shot_across_it_hits_it {59700}; // "a shot across it hits it, off the blade (the trace alone ..."
constexpr game::StrImm an_axe_swung_into_it_doesn {59702}; // "an axe swung into it doesn't gib it (its blow %.1f on its..."
constexpr game::StrImm axe_swung {59706}; // "axe swung"
constexpr game::StrImm brake_0_nothing_taken_off_1f {59718}; // "Brake 0: nothing taken off (%.1f m/s; %.1f m/s left)"
constexpr game::StrImm case_0_a_stab_that_kills {59713}; // "case 0: a stab that kills is stuck (blade %g, health %g)"
constexpr game::StrImm case_3_stuck {59719}; // "case 3: stuck"
constexpr game::StrImm case_4_a_blade_s_strike {59698}; // "case 4: a blade's strike on a dead ragdoll wounds where i..."
constexpr game::StrImm case_5_a_gib_skewered_on {59699}; // "case 5: a gib skewered on the blade in the hand"
constexpr game::StrImm case_6_the_grunt_lies_dead {59701}; // "case 6: the grunt lies dead, a ragdoll"
constexpr game::StrImm case_g_stuck {59353}; // "case %g: stuck"
constexpr game::StrImm case_g_the_s_stays_in {59705}; // "case %g: the %s stays in the %s"
constexpr game::StrImm dummy {59708}; // "dummy"
constexpr game::StrImm echo_embedblood_g_in_hand_nl {59711}; // "echo embedblood: %g in hand\nvr_gore_hands_info\nvr_wound..."
constexpr game::StrImm echo_embedblood_g_stuck_nl_vr {59709}; // "echo embedblood: %g stuck\nvr_gore_hands_info\n"
constexpr game::StrImm embed1108 {59696}; // "embed1108"
constexpr game::StrImm grabmain_nl {59145}; // "+grabmain\n"
constexpr game::StrImm grabmain_nl_2 {59186}; // "-grabmain\n"
constexpr game::StrImm grunt {55662}; // "grunt"
constexpr game::StrImm in_the_dying_body_s_model {59714}; // "in the dying body's model, not its box (kind %g)"
constexpr game::StrImm let_go_it_stays_in_the {59715}; // "let go: it stays in the body (kind %g)"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm pulled_out_back_in_the_hand {59710}; // "pulled out: back in the hand"
constexpr game::StrImm running_on_into_it_8_4 {59717}; // "running on into it (8.4 m/s): the blade pushes back, %.1f..."
constexpr game::StrImm sword_s_stab {59707}; // "sword's stab"
constexpr game::StrImm the_axe_stays_in_it_held {59703}; // "the axe stays in it, held"
constexpr game::StrImm the_body_fallen_the_blade_with {59716}; // "the body fallen, the blade with it: its wound %.1f units ..."
constexpr game::StrImm tune_vr_embed_brake_0_nl {59712}; // "tune vr_embed_brake 0\n"
constexpr game::StrImm tune_vr_embed_brake_g_nl {59697}; // "tune vr_embed_brake %g\n"
constexpr game::StrImm vr_decap_corpses {51827}; // "vr_decap_corpses"
constexpr game::StrImm vr_knockdown {52552}; // "vr_knockdown"
constexpr game::StrImm vr_limbs_corpses {52617}; // "vr_limbs_corpses"
constexpr game::StrImm vr_mock_hand_to_absolute_1 {59510}; // "vr_mock_hand_to_absolute 1\n"
constexpr game::StrImm vr_wounds_debug_1_nl {59704}; // "vr_wounds_debug 1\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_embed_1108_test.qc:24
void VR_E8_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_E8_Begin);
	// VR_Test_BeginFlags("embed1108", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::embed1108, qk::VR_TEST_LOUD);
	// cvar_set("vr_knockdown", "0"); // (as test 7: a blow's chance of one takes the body from the hand)
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	// vr_e8_brake = cvar_hget(cvarh_vr_embed_brake);
	F (OFS_PARM0) = G->cvarh_vr_embed_brake;
	QCPP_BUILTIN (301480, 1, 241); // cvar_hget
	G->vr_e8_brake = F (OFS_RETURN);
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	// localcmd("vr_mock_hand_to_absolute 1\n");
	bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
	// vr_et_on = 28;
	G->vr_et_on = 28.0f;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	qc::VR_ET_To (0.0f);
	// };
}

// vr_embed_1108_test.qc:36
void VR_E8_Next (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_E8_Next);
	// localcmd(sprintf("tune vr_embed_brake %g\n", vr_e8_brake));
	bi::sprintf (qstr::tune_vr_embed_brake_g_nl, G->vr_e8_brake);
	bi::localcmd (Str (QI (F (OFS_RETURN))));
	// VR_EH_NextCase();
	qc::VR_EH_NextCase (self);
	// };
}

// vr_embed_1108_test.qc:42
void VR_E8_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_E8_Step);
	float t4 = F (77556); // (read before written on a path: the VM's slot)
	float t10 = F (85061); // (read before written on a path: the VM's slot)
	float t, b, k, before, dummy, wid, ternary, ternary_77524, ternary_77527, off, along, behind, t0, t1, t2;
	int t5 = I (85056); // (read before written on a path: the VM's slot)
	int p, w, g_, d, ternary_77528, ternary_77529, found;
	glm::vec3 at, mid, eye, from, to, torso, c, from_77538, v4;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade (game::self ()).ofs ();
	// if(vr_et_case == 4)
	if (G->vr_et_case == 4.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// setorigin(p, vr_eh_home);
			bi::setorigin (Ent (p), G->vr_eh_home);
			// p.velocity = '0 0 0';
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// vr_et_m = VR_ET_Grunt(54);
			G->vr_et_m = qc::VR_ET_Grunt (54.0f);
			// VR_ET_To(1);
			qc::VR_ET_To (1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && vr_et_m.takedamage && t > 0.1)
		t0 = (G->vr_et_s == 1.0f) && E (G->vr_et_m)->takedamage;
		if (t0 && (t > 0.100000001f))
		{
			// vr_et_m.health = 1;
			G->vr_et_m.set (&qfields::health, 1.0f);
			// T_Damage(vr_et_m, p, p, 2);
			qc::T_Damage (G->vr_et_m, Ent (p), Ent (p), 2.0f);
			// VR_ET_To(2);
			qc::VR_ET_To (2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && t > 2)
		if ((G->vr_et_s == 2.0f) && (t > 2.0f))
		{
			// vector at = limbplace(vr_et_m, 0, 3);
			at = bi::limbplace (G->vr_et_m, 0.0f, 3.0f);
			// float b = ragdolllimbs(vr_et_m, 0);
			b = bi::ragdolllimbs (G->vr_et_m, 0.0f);
			// for(float k = 0; k < VR_LIMB_JOINTS; k++)
			k = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(k < 24.0f))
					break;
				// if(b & VR_AgArmor_Bit(k))
				t0 = (float)((int)b & (int)qc::VR_AgArmor_Bit (k));
				if (t0 != 0.0f)
				{
					// at = limbplace(vr_et_m, k, 3);
					at = bi::limbplace (G->vr_et_m, k, 3.0f);
				}
				// }
				k = k + 1.0f;
			}
			// vector mid = (vr_et_m.absmin + vr_et_m.absmax) * 0.5;
			mid = (E (G->vr_et_m)->absmin + E (G->vr_et_m)->absmax) * 0.5f;
			// vector eye = p.origin + p.view_ofs;
			eye = E (p)->origin + E (p)->view_ofs;
			// hit_where = '0 0 0';
			G->hit_where = glm::vec3 (0.0f, 0.0f, 0.0f);
			// VR_Corpse_Struck(cVR_MainHand, vr_et_m, at, normalize(at - eye), 400, FALSE);
			QSETV (OFS_RETURN, qbi::normalize (at - eye));
			qc::VR_Corpse_Struck (qk::cVR_MainHand, G->vr_et_m, at, QV (OFS_RETURN), 400.0f, 0.0f);
			// VR_Test_Check(vlen(hit_where - at) < 1,
			t0 = qbi::vlen (G->hit_where - at) < 1.0f;
			// sprintf("case 4: a blade's strike on a dead ragdoll wounds where it struck (%.1f units off it; its box's middle %.1f off)", vlen(hit_where - at), vlen(mid - at)
			t1 = qbi::vlen (G->hit_where - at);
			F (OFS_RETURN) = qbi::vlen (mid - at);
			bi::sprintf (qstr::case_4_a_blade_s_strike, t1, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_E8_Next();
			qc::VR_E8_Next (game::self ());
		}
		// return;
		return;
	}
	// if(vr_et_case == 5)
	if (G->vr_et_case == 5.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// setorigin(p, vr_eh_home);
			bi::setorigin (Ent (p), G->vr_eh_home);
			// p.velocity = '0 0 0';
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// localcmd("+grabmain\n");
			bi::localcmd (qstr::grabmain_nl);
			// VR_ET_To(1);
			qc::VR_ET_To (1.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 1 && VR_HandGrabUtil_IsHandGrabbing(p, cVR_MainHand) && t > 0.1)
		t0 = G->vr_et_s == 1.0f;
		if (QI (t0))
		{
			t4 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
			t10 = t4 + ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f);
		}
		if ((t0 && t10) && (t > 0.100000001f))
		{
			// VR_EH_Give(WID_SWORD, 0);
			qc::VR_EH_Give (game::self (), 13.0f, 0.0f);
			// VR_ET_To(2);
			qc::VR_ET_To (2.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 2 && t > 0.3)
		if ((G->vr_et_s == 2.0f) && (t > 0.300000012f))
		{
			// vr_e8_g = VR_ETS_Gib(p, VR_ETS_OnLine(0));
			QSETV (OFS_RETURN, qc::VR_ETS_OnLine (game::self (), 0.0f));
			G->vr_e8_g = qc::VR_ETS_Gib (Ent (p), QV (OFS_RETURN));
			// VR_ETS_PutOn(vr_e8_g, 0);
			qc::VR_ETS_PutOn (G->vr_e8_g, 0.0f);
			// VR_ETS_Blow(p, vr_e8_g, VR_MKIND_STAB, 6);
			qc::VR_ETS_Blow (Ent (p), G->vr_e8_g, qk::VR_MKIND_STAB, 6.0f);
			// VR_ET_To(3);
			qc::VR_ET_To (3.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 3 && t > 0.2)
		t1 = t > 0.200000003f;
		if ((G->vr_et_s == 3.0f) && t1)
		{
			// VR_Test_Check(vr_e8_g.vr_skewer_p == p, "case 5: a gib skewered on the blade in the hand");
			qc::VR_Test_Check (float (E (G->vr_e8_g)->vr_skewer_p.ofs () == p), qstr::case_5_a_gib_skewered_on);
			// if(vr_e8_g.vr_skewer_p == p)
			if (E (G->vr_e8_g)->vr_skewer_p.ofs () == p)
			{
				// makevectors(p.angles);
				bi::makevectors (E (p)->angles);
				// vector from = vr_e8_g.vr_skewer_c + v_right * 60;
				from = E (G->vr_e8_g)->vr_skewer_c + (G->v_right * 60.0f);
				// vector to = vr_e8_g.vr_skewer_c - v_right * 60;
				to = E (G->vr_e8_g)->vr_skewer_c - (G->v_right * 60.0f);
				// traceline(from, to, MOVE_HITGIBS | MOVE_HITMODEL, p);
				bi::traceline (from, to, 768.0f, Ent (p));
				// float before = trace_ent == vr_e8_g;
				before = G->trace_ent == G->vr_e8_g;
				// trace_fraction = 1;
				G->trace_fraction = 1.0f;
				// trace_ent = world;
				G->trace_ent = G->world;
				// VR_Gib_TraceHeld(from, to); // (FireBulletsImpl's, after its traceline)
				qc::VR_Gib_TraceHeld (game::self (), from, to);
				// VR_Test_Check(trace_ent == vr_e8_g && vr_e8_g.vr_skewer_p == world && vr_e8_g.takedamage,
				t0 = G->trace_ent == G->vr_e8_g;
				if (QI (t0))
				{
					t1 = E (G->vr_e8_g)->vr_skewer_p == G->world;
				}
				t0 = t0 && t1;
				t0 = t0 && E (G->vr_e8_g)->takedamage;
				// sprintf("a shot across it hits it, off the blade (the trace alone met it %g; it hit %s)", before, trace_ent.classname));
				bi::sprintf (qstr::a_shot_across_it_hits_it, before, E (G->trace_ent)->classname.bits ());
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			}
			// remove(vr_e8_g); // (loose now, or still on the blade: nothing removed it)
			bi::remove (G->vr_e8_g);
			// VR_E8_Next();
			qc::VR_E8_Next (game::self ());
		}
		// return;
		return;
	}
	// if(vr_et_case == 6)
	if (G->vr_et_case == 6.0f)
	{
		// if(vr_et_s == 0 && vr_e8_rag == 0)
		if ((G->vr_et_s == 0.0f) && (G->vr_e8_rag == 0.0f))
		{
			// setorigin(p, vr_eh_home);
			bi::setorigin (Ent (p), G->vr_eh_home);
			// p.velocity = '0 0 0';
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// vr_et_m = VR_ET_Grunt(44);
			G->vr_et_m = qc::VR_ET_Grunt (44.0f);
			// vr_e8_rag = 1;
			G->vr_e8_rag = 1.0f;
			// vr_e8_limbs = cvar_hget(cvarh_vr_limbs_corpses);
			G->vr_e8_limbs = qbi::cvar_hget (G->cvarh_vr_limbs_corpses);
			// vr_e8_decap = cvar_hget(cvarh_vr_decap_corpses);
			G->vr_e8_decap = qbi::cvar_hget (G->cvarh_vr_decap_corpses);
			// cvar_set("vr_limbs_corpses", "0");
			bi::cvar_set (qstr::vr_limbs_corpses, qstr::n0);
			// cvar_set("vr_decap_corpses", "0");
			bi::cvar_set (qstr::vr_decap_corpses, qstr::n0);
			// vr_et_t0 = time;
			G->vr_et_t0 = G->time;
			// return;
			return;
		}
		// if(vr_et_s == 0 && vr_e8_rag == 1)
		t1 = G->vr_e8_rag == 1.0f;
		if ((G->vr_et_s == 0.0f) && t1)
		{
			// if(vr_et_m.health > 0 && t > 0.1)
			if ((E (G->vr_et_m)->health > 0.0f) && (t > 0.100000001f))
			{
				// vr_et_m.health = 1;
				G->vr_et_m.set (&qfields::health, 1.0f);
				// T_Damage(vr_et_m, p, p, 2);
				qc::T_Damage (G->vr_et_m, Ent (p), Ent (p), 2.0f);
				// vr_et_t0 = time;
				G->vr_et_t0 = G->time;
				// return;
				return;
			}
			// else if(vr_et_m.health <= 0 && t > 2.5)
			if ((E (G->vr_et_m)->health <= 0.0f) && (t > 2.5f))
			{
				// VR_Test_Check(isragdoll(vr_et_m) && !vr_et_m.vr_gib, "case 6: the grunt lies dead, a ragdoll");
				t0 = bi::isragdoll (G->vr_et_m);
				t1 = t0 != 0.0f;
				if (QI (t1))
				{
					t1 = !E (G->vr_et_m)->vr_gib;
				}
				qc::VR_Test_Check (float (t0 && t1), qstr::case_6_the_grunt_lies_dead);
				// vr_ee_target = vr_et_m;
				G->vr_ee_target = G->vr_et_m;
				// vr_eh_down = 1;
				G->vr_eh_down = 1.0f;
				// closeswing: at its chest joint itself (vr_eh_part 2: limb 0's middle). VR_ET_Chest's 6 units over it are up
				// a standing grunt's chest; over a lying one they are in the air, and the axe passed 1.4 to 2.8 units over him.
				G->vr_eh_part = 2.0f;
				G->vr_eh_limb = 0.0f;
				// From `reach` units off it, as the other cases' axes stand off theirs: he falls up to 60 units from you,
				// where the arm ended 14 units short of him (VR_EH_Blow stands you at vr_eh_home).
				{
					constexpr float reach = 44.0f;
					const glm::vec3 lies = bi::limbplace (G->vr_et_m, 0.0f, 3.0f);
					glm::vec3 off = G->vr_eh_home - lies;
					off.z = 0.0f;
					G->vr_la_home = G->vr_eh_home; // (back there after the case)
					G->vr_eh_home = glm::vec3 (lies.x, lies.y, G->vr_eh_home.z) + qbi::normalize (off) * reach;
				}
				// vr_e8_rag = 2;
				G->vr_e8_rag = 2.0f;
				// vr_corpse_last_hit = -1;
				G->vr_corpse_last_hit = -1.0f;
			}
			// return;
			return;
		}
		// if(VR_EH_Blow(WID_AXE, 7, 0, TRUE, t))
		t0 = qc::VR_EH_Blow (2.0f, 7.0f, 0.0f, 1.0f, t) != 0.0f;
		if (QI (t0))
		{
			// VR_Test_Check(!vr_et_m.vr_gib && vr_et_m.model != string_null, sprintf("an axe swung into it doesn't gib it (its blow %.1f on its corpse health, overkill %g)",
			t0 = !E (G->vr_et_m)->vr_gib;
			if (QI (t0))
			{
				t1 = QCPP_SNE (E (G->vr_et_m)->model, G->string_null);
			}
			t0 = t0 && t1;
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_corpse_gib_overkill);
			bi::sprintf (qstr::an_axe_swung_into_it_doesn, G->vr_corpse_last_hit, F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(VR_EH_Blade() != world, "the axe stays in it, held");
			I (OFS_RETURN) = qc::VR_EH_Blade (game::self ()).ofs ();
			qc::VR_Test_Check (float (I (OFS_RETURN) != G->world.ofs ()), qstr::the_axe_stays_in_it_held);
			// vr_ee_target = world;
			G->vr_ee_target = G->world;
			// vr_eh_down = 0;
			G->vr_eh_down = 0.0f;
			G->vr_eh_part = 0.0f;
			G->vr_eh_home = G->vr_la_home;
			// vr_e8_rag = 0;
			G->vr_e8_rag = 0.0f;
			// cvar_set("vr_limbs_corpses", ftos(vr_e8_limbs));
			bi::cvar_set (qstr::vr_limbs_corpses, Str (QI (bi::ftos (G->vr_e8_limbs).bits ())));
			// cvar_set("vr_decap_corpses", ftos(vr_e8_decap));
			bi::cvar_set (qstr::vr_decap_corpses, Str (QI (bi::ftos (G->vr_e8_decap).bits ())));
			// VR_E8_Next();
			qc::VR_E8_Next (game::self ());
		}
		// return;
		return;
	}
	// if(vr_et_case >= 7 && vr_et_case <= 10)
	if ((G->vr_et_case >= 7.0f) && (G->vr_et_case <= 10.0f))
	{
		// float dummy = vr_et_case <= 8;
		dummy = G->vr_et_case <= 8.0f;
		// float wid = (vr_et_case == 7 || vr_et_case == 9) ? WID_AXE : WID_SWORD;
		if ((G->vr_et_case == 7.0f) || (G->vr_et_case == 9.0f))
		{
			ternary = 2.0f;
		}
		else
		{
			ternary = 13.0f;
		}
		wid = ternary;
		// if(vr_et_s == 0 && vr_e8_rag == 0)
		if ((G->vr_et_s == 0.0f) && (G->vr_e8_rag == 0.0f))
		{
			// setorigin(p, vr_eh_home);
			bi::setorigin (Ent (p), G->vr_eh_home);
			// p.velocity = '0 0 0';
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// localcmd("vr_wounds_debug 1\n");
			bi::localcmd (qstr::vr_wounds_debug_1_nl);
			// entity g = VR_ET_Grunt(wid == WID_AXE ? 44 : 54);
			if (wid == 2.0f)
			{
				ternary_77524 = 44.0f;
			}
			else
			{
				ternary_77524 = 54.0f;
			}
			g_ = qc::VR_ET_Grunt (ternary_77524).ofs ();
			// if(dummy)
			if (dummy != 0.0f)
			{
				// entity d = spawn();
				d = bi::spawn ().ofs ();
				// d.classname = "monster_army"; // (as the map's: the dummy stands as a grunt)
				Ent (d).set (&qfields::classname, qstr::monster_army);
				// setorigin(d, g.origin);
				bi::setorigin (Ent (d), E (g_)->origin);
				// d.angles = g.angles;
				Ent (d).set (&qfields::angles, E (g_)->angles);
				// remove(g);
				bi::remove (Ent (g_));
				// entity os = self;
				// self = d;
				{
					const SelfScope selfScope {Ent (d)};
					// vr_dummy();
					qc::vr_dummy ();
					// self = os;
				}
				// g = d;
				g_ = d;
				// else
				// g.health = 500;
			}
			else
			{
				Ent (g_).set (&qfields::health, 500.0f);
				// vr_et_m = g;
			}
			G->vr_et_m = Ent (g_);
			// vr_e8_rag = 1;
			G->vr_e8_rag = 1.0f;
			// vr_et_t0 = time;
			G->vr_et_t0 = G->time;
			// return;
			return;
		}
		// if(vr_et_s == 0 && vr_e8_rag == 1)
		t1 = G->vr_e8_rag == 1.0f;
		if ((G->vr_et_s == 0.0f) && t1)
		{
			// if(t > 0.6)
			if (t > 0.600000024f)
			{
				// vr_ee_target = vr_et_m;
				G->vr_ee_target = G->vr_et_m;
				// vr_e8_rag = 2;
				G->vr_e8_rag = 2.0f;
			}
			// return;
			return;
		}
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// if(!dummy && vr_et_m.health > 0)
			if (!dummy && E (G->vr_et_m)->health > 0.0f)
			{
				// vr_et_m.nextthink = time + 0.5; // (stands still for the blow)
				G->vr_et_m.set (&qfields::nextthink, G->time + 0.5f);
				// vr_et_m.velocity = '0 0 0';
				G->vr_et_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			}
			// if(VR_EH_Blow(wid, wid == WID_AXE ? 7 : 6, 0, wid == WID_AXE, t))
			if (wid == 2.0f)
			{
				ternary_77527 = 7.0f;
			}
			else
			{
				ternary_77527 = 6.0f;
			}
			t0 = qc::VR_EH_Blow (wid, ternary_77527, 0.0f, float (wid == 2.0f), t) != 0.0f;
			if (QI (t0))
			{
				// VR_Test_Check(VR_EH_Blade() != world, sprintf("case %g: the %s stays in the %s", vr_et_case,
				I (OFS_RETURN) = qc::VR_EH_Blade (game::self ()).ofs ();
				t0 = I (OFS_RETURN) != G->world.ofs ();
				// wid == WID_AXE ? "axe swung" : "sword's stab", dummy ? "dummy" : "grunt"));
				if (wid == 2.0f)
				{
					ternary_77528 = qstr::axe_swung.id ();
				}
				else
				{
					ternary_77528 = qstr::sword_s_stab.id ();
				}
				if (dummy != 0.0f)
				{
					ternary_77529 = qstr::dummy.id ();
				}
				else
				{
					ternary_77529 = qstr::grunt.id ();
				}
				bi::sprintf (qstr::case_g_the_s_stays_in, G->vr_et_case, ternary_77528, ternary_77529);
				qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
				// VR_ET_To(10);
				qc::VR_ET_To (10.0f);
			}
			// return;
			return;
		}
		// if(vr_et_s == 10 && t > 0.2) // (before the stuck blade's own bleeding adds to it)
		t1 = t > 0.200000003f;
		if ((G->vr_et_s == 10.0f) && t1)
		{
			// localcmd(sprintf("echo embedblood: %g stuck\nvr_gore_hands_info\n", vr_et_case));
			bi::localcmd (bi::sprintf (qstr::echo_embedblood_g_stuck_nl_vr, G->vr_et_case));
			// if(w != world)
			if (w != G->world.ofs ())
			{
				// VR_EH_HandTo(VRGetHandPos(cVR_MainHand) - w.vr_stick_dir * 50, 1.6);
				v4 = (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f);
				// testfails3: in 0.8 s, not 1.6: eased in, that tug read 0.40 of the 0.80 m/s an axe in a living body needs.
				// closeswing: 0.6: at 0.8 it read 0.78 in some runs ("tugged too gently"), and the axe stayed in.
				qc::VR_EH_HandTo (v4 - (E (w)->vr_stick_dir * 50.0f), 0.600000024f);
			}
			// VR_ET_To(11);
			qc::VR_ET_To (11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && ((w == world && VRGetEntWeapon(p, cVR_MainHand) == wid) || t > 4))
		t0 = G->vr_et_s == 11.0f;
		if (QI (t0))
		{
			t1 = w == G->world.ofs ();
			if (QI (t1))
			{
				t2 = E (p)->weapon;
				t5 = QI (t2 + (E (p)->weapon2 * 0.0f));
				t4 = QF (t5) == wid;
			}
			t1 = t1 && t4;
			t1 = t1 || (t > 4.0f);
		}
		if (t0 && t1)
		{
			// VR_Test_Check(w == world && VRGetEntWeapon(p, cVR_MainHand) == wid, "pulled out: back in the hand");
			t0 = w == G->world.ofs ();
			if (QI (t0))
			{
				t1 = E (p)->weapon;
				t5 = QI ((t1 + (E (p)->weapon2 * 0.0f)) == wid);
			}
			qc::VR_Test_Check (float (t0 && QF (t5)), qstr::pulled_out_back_in_the_hand);
			// VR_ET_To(12);
			qc::VR_ET_To (12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 && t > 0.5)
		if ((G->vr_et_s == 12.0f) && (t > 0.5f))
		{
			// localcmd(sprintf("echo embedblood: %g in hand\nvr_gore_hands_info\nvr_wounds_debug 0\n", vr_et_case));
			bi::localcmd (bi::sprintf (qstr::echo_embedblood_g_in_hand_nl, G->vr_et_case));
			// VR_ET_To(13);
			qc::VR_ET_To (13.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 13 && t > 0.3)
		if ((G->vr_et_s == 13.0f) && (t > 0.300000012f))
		{
			// vr_ee_target = world;
			G->vr_ee_target = G->world;
			// vr_e8_rag = 0;
			G->vr_e8_rag = 0.0f;
			// if(dummy)
			if (dummy != 0.0f)
			{
				// remove(vr_et_m); // (the dummy: not a grunt the cases clean up)
				bi::remove (G->vr_et_m);
				// vr_et_m = world;
				G->vr_et_m = G->world;
			}
			// VR_E8_Next();
			qc::VR_E8_Next (game::self ());
		}
		// return;
		return;
	}
	// if(vr_et_case > 10)
	if (G->vr_et_case > 10.0f)
	{
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
		// return;
		return;
	}
	// if(vr_et_m != world && vr_et_m.health > 0)
	t0 = G->vr_et_m != G->world;
	if (QI (t0))
	{
		t5 = QI (E (G->vr_et_m)->health > 0.0f);
	}
	if (t0 && QF (t5))
	{
		// vr_et_m.nextthink = time + 0.5;
		G->vr_et_m.set (&qfields::nextthink, G->time + 0.5f);
		// vr_et_m.velocity = '0 0 0';
		G->vr_et_m.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// if(vr_et_case <= 2)
		if (G->vr_et_case <= 2.0f)
		{
			// vr_et_m.health = 1; // (1, 2: a body the stab kills is no longer solid: nothing but the blade stops you running on, his case)
			G->vr_et_m.set (&qfields::health, 1.0f);
		}
		// if(vr_et_s < 10)
	}
	if (G->vr_et_s < 10.0f)
	{
		// if(vr_et_case == 2)
		if (G->vr_et_case == 2.0f)
		{
			// localcmd("tune vr_embed_brake 0\n"); // (a tunable: set ahead, it takes a frame or so)
			bi::localcmd (qstr::tune_vr_embed_brake_0_nl);
		}
		// if(VR_EH_Blow(WID_SWORD, 6, 0, FALSE, t))
		t0 = qc::VR_EH_Blow (13.0f, 6.0f, 0.0f, 0.0f, t) != 0.0f;
		if (QI (t0))
		{
			// VR_ET_To(10);
			qc::VR_ET_To (10.0f);
		}
		// return;
		return;
	}
	// if(vr_et_case == 0 && vr_et_s == 10)
	t5 = QI (G->vr_et_s == 10.0f);
	if ((G->vr_et_case == 0.0f) && QF (t5))
	{
		// VR_Test_Check(w != world && vr_et_m.health <= 0, sprintf("case 0: a stab that kills is stuck (blade %g, health %g)", w != world, vr_et_m.health));
		t0 = w != G->world.ofs ();
		if (QI (t0))
		{
			t5 = QI (E (G->vr_et_m)->health <= 0.0f);
		}
		t0 = t0 && QF (t5);
		bi::sprintf (qstr::case_0_a_stab_that_kills, float (w != G->world.ofs ()), E (G->vr_et_m)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(w == world)
		if (w == G->world.ofs ())
		{
			// VR_E8_Next();
			qc::VR_E8_Next (game::self ());
			// return;
			return;
		}
		// vr_et_w = w;
		G->vr_et_w = Ent (w);
		// VR_Test_Check(w.vr_stick_kind == AXESTICK_MODEL, sprintf("in the dying body's model, not its box (kind %g)", w.vr_stick_kind));
		t0 = E (w)->vr_stick_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		bi::sprintf (qstr::in_the_dying_body_s_model, E (w)->vr_stick_kind);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// localcmd("-grabmain\n"); // (let go: it stays in the body)
		bi::localcmd (qstr::grabmain_nl_2);
		// VR_ET_To(11);
		qc::VR_ET_To (11.0f);
		// return;
		return;
	}
	// if(vr_et_case == 0 && vr_et_s == 11 && t > 2)
	t0 = (G->vr_et_case == 0.0f) && (G->vr_et_s == 11.0f);
	if (t0 && (t > 2.0f))
	{
		// vector torso = limbplace(vr_et_m, 0, 3);
		torso = bi::limbplace (G->vr_et_m, 0.0f, 3.0f);
		// float off = vlen(vr_et_w.vr_stick_at - torso);
		off = qbi::vlen (E (G->vr_et_w)->vr_stick_at - torso);
		// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && !VR_Embed_Held(vr_et_w), sprintf("let go: it stays in the body (kind %g)", vr_et_w.vr_stick_kind));
		t0 = qc::VR_AxeStick_InMonster (G->vr_et_w);
		t5 = QI (t0 != 0.0f);
		if (t5)
		{
			t5 = QI (!qc::VR_Embed_Held (G->vr_et_w));
		}
		t0 = t0 && QF (t5);
		bi::sprintf (qstr::let_go_it_stays_in_the, E (G->vr_et_w)->vr_stick_kind);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(off < 32, sprintf("the body fallen, the blade with it: its wound %.1f units from the torso (at %v, the torso %v)", off, vr_et_w.vr_stick_at, torso
		t0 = off < 32.0f;
		bi::sprintf (qstr::the_body_fallen_the_blade_with, off, E (G->vr_et_w)->vr_stick_at, torso);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_E8_Next();
		qc::VR_E8_Next (game::self ());
		// return;
		return;
	}
	// if((vr_et_case == 1 || vr_et_case == 2) && vr_et_s == 10)
	t0 = (G->vr_et_case == 1.0f) || (G->vr_et_case == 2.0f);
	if (t0 && (G->vr_et_s == 10.0f))
	{
		// VR_Test_Check(w != world, sprintf("case %g: stuck", vr_et_case));
		t0 = w != G->world.ofs ();
		bi::sprintf (qstr::case_g_stuck, G->vr_et_case);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(w == world)
		if (w == G->world.ofs ())
		{
			// VR_E8_Next();
			qc::VR_E8_Next (game::self ());
			// return;
			return;
		}
		// if(vr_et_case == 2)
		if (G->vr_et_case == 2.0f)
		{
		}
		// vr_et_w = w;
		G->vr_et_w = Ent (w);
		// vr_e8_at = vr_eh_fw; // (the way in, level)
		G->vr_e8_at = G->vr_eh_fw;
		// p.velocity = vr_e8_at * 320; // (running at it)
		Ent (p).set (&qfields::velocity, G->vr_e8_at * 320.0f);
		// vr_embed_braked = 0;
		G->vr_embed_braked = 0.0f;
		// vr_e8_v = 0;
		G->vr_e8_v = 0.0f;
		// VR_ET_To(12);
		qc::VR_ET_To (12.0f);
		// return;
		return;
	}
	// if((vr_et_case == 1 || vr_et_case == 2) && vr_et_s == 12)
	t0 = (G->vr_et_case == 1.0f) || (G->vr_et_case == 2.0f);
	if (t0 && (G->vr_et_s == 12.0f))
	{
		// float along = p.velocity * vr_e8_at / VRMetersToUnits();
		t0 = qdot (E (p)->velocity, G->vr_e8_at);
		along = t0 / qc::VRMetersToUnits ();
		// if(vr_et_case == 1)
		if (G->vr_et_case == 1.0f)
		{
			// VR_Test_Check(vr_embed_braked > 1.5, sprintf("running on into it (8.4 m/s): the blade pushes back, %.1f m/s off in a frame (%.1f m/s left)", vr_embed_braked, al
			t0 = G->vr_embed_braked > 1.5f;
			bi::sprintf (qstr::running_on_into_it_8_4, G->vr_embed_braked, along);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// else
			// VR_Test_Check(vr_embed_braked == 0, sprintf("Brake 0: nothing taken off (%.1f m/s; %.1f m/s left)", vr_embed_braked, along));
		}
		else
		{
			t0 = G->vr_embed_braked == 0.0f;
			bi::sprintf (qstr::brake_0_nothing_taken_off_1f, G->vr_embed_braked, along);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// p.velocity = '0 0 0';
		}
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// VR_E8_Next();
		qc::VR_E8_Next (game::self ());
		// return;
		return;
	}
	// if(vr_et_case == 3 && vr_et_s == 10)
	if ((G->vr_et_case == 3.0f) && (G->vr_et_s == 10.0f))
	{
		// VR_Test_Check(w != world, "case 3: stuck");
		qc::VR_Test_Check (float (w != G->world.ofs ()), qstr::case_3_stuck);
		// if(w == world)
		if (w == G->world.ofs ())
		{
			// VR_E8_Next();
			qc::VR_E8_Next (game::self ());
			// return;
			return;
		}
		// vr_et_w = w;
		G->vr_et_w = Ent (w);
		// localcmd("-grabmain\n");
		bi::localcmd (qstr::grabmain_nl_2);
		// VR_ET_To(13);
		qc::VR_ET_To (13.0f);
		// return;
		return;
	}
	// if(vr_et_case == 3 && vr_et_s == 13 && t > 0.3)
	t0 = (G->vr_et_case == 3.0f) && (G->vr_et_s == 13.0f);
	if (t0 && (t > 0.300000012f))
	{
		// vector c = VR_Forcegrab_Centre(vr_et_w);
		c = qc::VR_Forcegrab_Centre (G->vr_et_w);
		// vector from = c - vr_eh_fw * 60 + '0 0 4';
		from_77538 = (c - (G->vr_eh_fw * 60.0f)) + glm::vec3 (0.0f, 0.0f, 4.0f);
		// traceline(from, c, MOVE_PORTALS, p);
		bi::traceline (from_77538, c, MOVE_PORTALS, Ent (p));
		// float behind = trace_ent == vr_et_m;
		behind = G->trace_ent == G->vr_et_m;
		// entity found = VR_Forcegrab_FindTargetAlong(from, normalize(c - from));
		QSETV (OFS_RETURN, qbi::normalize (c - from_77538));
		found = qc::VR_Forcegrab_FindTargetAlong (game::self (), from_77538, QV (OFS_RETURN)).ofs ();
		// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && found == vr_et_w, sprintf("a force grab finds the blade in its own host (found %s, the line meets the body first
		t0 = qc::VR_AxeStick_InMonster (G->vr_et_w);
		t0 = t0 && (found == G->vr_et_w.ofs ());
		bi::sprintf (qstr::a_force_grab_finds_the_blade, E (found)->classname.bits (), behind);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_E8_Next();
		qc::VR_E8_Next (game::self ());
		// return;
		return;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_E8_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_E8_Begin ();
	QCPP_DONEG ();
}
void VR_E8_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_E8_Next (game::self ());
	QCPP_DONEG ();
}
void VR_E8_Step ()
{
	float* const qg = qcvm->globals;
	qc::VR_E8_Step ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
