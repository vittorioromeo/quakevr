// vr_spear_test.cpp -- the game code of QuakeC's vr_spear_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/dwell.h"
#include "decls/vr_ad.h"
#include "decls/vr_embed.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_spear_test.h"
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
constexpr int velocity = 16;
constexpr int max_health = 79;
constexpr int health = 48;
constexpr int wi_dwvar = 717;
constexpr int frame = 30;
constexpr int think = 44;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_SP_Flags = 4263;
constexpr int VR_SP_InHand = 4264;
constexpr int VR_SP_Begin = 4265;
} // namespace fnum
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
} // namespace

namespace qc
{

// vr_spear_test.qc:29
float VR_SP_Flags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SP_Flags);
	// float() VR_SP_Flags = { return VR_ADMelee_Flags(VR_SWORDKIND_SPEAR); };
	return qc::VR_ADMelee_Flags (G->IID_HORN_OF_CONJURING_);
}

// vr_spear_test.qc:32
float VR_SP_InHand (Ent p, float h)
{
	QCPP_VM ();
	float retF = F(OFS_RETURN);
	const FnFrame frame (fnum::VR_SP_InHand);
	float t9 = F(85302); // (read before written on a path: the VM's slot)
	float t4;
	// return VRGetEntWeapon(p, h) == WID_SWORD && VR_ADMelee_Kind(VRGetEntWeaponFlags(p, h)) == VR_SWORDKIND_SPEAR;
	t4 = ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
	if (QI(t4))
	{
		retF = qc::VR_ADMelee_Kind((E(p)->weaponflags * (h != G->cVR_OffHand)) + (E(p)->weaponflags2 * (h == G->cVR_OffHand)));
		t9 = retF == G->IID_HORN_OF_CONJURING_;
	}
	return t4 && t9;
}

// vr_spear_test.qc:37
void VR_SP_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SP_Begin);
	float ternary;
	bool t0;
	// VR_Test_BeginFlags("embedspear", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTRS(59845, "embedspear"), G->TRUE_);
	// cvar_set("vr_knockdown", "0"); // (as test 40: a blow's chance of one takes the body from the hand)
	bi::cvar_set (QSTRS(52552, "vr_knockdown"), QSTRS(53525, "0"));
	// cvar_set("vr_hit_stagger", "0"); // (a blow's own chance of a stagger moves the body off the stab)
	bi::cvar_set (QSTRS(52436, "vr_hit_stagger"), QSTRS(53525, "0"));
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E(bi::find (G->world, fld::classname, QSTRS(53483, "player")).ofs ())->origin;
	// localcmd("vr_mock_hand_to_absolute 1\n");
	bi::localcmd (QSTRS(59510, "vr_mock_hand_to_absolute 1\n"));
	// vr_et_on = 53;
	G->vr_et_on = 53.0f;
	// vr_et_case = VR_FlatPlay(VR_Player()) ? 5 : 0; // (flat-screen play: its own case alone)
	t0 = qc::VR_FlatPlay(Ent (QI(bi::find (G->world, fld::classname, QSTRS(53483, "player")).bits ()))) != 0.0f;
	if (t0)
	{
		ternary = 5.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_et_case = ternary;
	// VR_ET_To(0);
	qc::VR_ET_To(0.0f);
	// };
}

// vr_spear_test.qc:49
void VR_SP_Frame ()
{
	QCPP_ENTERF(4266);
	float t21 = F(77542); // (read before written on a path: the VM's slot)
	float t29 = F(77550); // (read before written on a path: the VM's slot)
	float t33 = F(85334); // (read before written on a path: the VM's slot)
	float t, h, stuck, ternary, lance, ternary_77509, ternary_77511, ternary_77512, inIt, t0, t1, t8, t12, t16, t24, t28;
	int p, w, what, ternary_77507, inst, b, ternary_77517;
	glm::vec3 aim, v0;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade(game::self ()).ofs ();
	// if(t > VR_ET_GIVEUP)
	if (t > G->MOVETYPE_BOUNCE_)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", vr_et_case, vr_et_s));
		bi::sprintf (QSTRS(59521, "timed out: case %g state %g"), G->vr_et_case, G->vr_et_s);
		qc::VR_Test_Check(G->cVR_OffHand, game::Str (QI(F(OFS_RETURN))));
		// VR_EH_NextCase();
		qc::VR_EH_NextCase(game::self ());
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_et_case != 2 && vr_et_case != 4 && vr_et_m != world && vr_et_m.health > 0)
	t0 = (G->vr_et_case != 2.0f) && (G->vr_et_case != 4.0f);
	t1 = G->vr_et_m != G->world;
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(G->vr_et_m)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// vr_et_m.nextthink = time + 0.5; // (the body stands where it is, its blow's anger put off: as test 40's)
		t1 = QF(QCPP_ADDRESS(G->vr_et_m, fld::nextthink, 305796));
		QCPP_STOREP(QI(t1), QI(G->time + 0.5f));
		// vr_et_m.velocity = '0 0 0';
		QSETV3(G->vr_et_m, fld::velocity, 305798, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// vr_eh_flags = VR_SP_Flags(); // (VR_EH_Blow's give; VR_EH_NextCase clears it)
	G->vr_eh_flags = qc::VR_SP_Flags();
	// if(vr_et_case == 0)
	if (G->vr_et_case == 0.0f)
	{
		// if(vr_et_s <= 4)
		if (G->vr_et_s <= 4.0f)
		{
			// if(vr_et_s == 1 && t <= 0.1) { vr_sp_hp = 0; }
			if ((G->vr_et_s == 1.0f) && (t <= 0.100000001f))
			{
				G->vr_sp_hp = 0.0f;
			}
			// if(vr_et_s == 2 && vr_sp_hp == 0)
			t1 = G->vr_sp_hp == 0.0f;
			if ((G->vr_et_s == 2.0f) && t1)
			{
				// vr_sp_hp = vr_et_m.health;
				G->vr_sp_hp = E(G->vr_et_m)->health;
				// VR_Test_Check(VR_PoleHeld(h), "the spear in the hand is a pole weapon (VR_PoleHeld: the Lance's blow, VR_PoleMelee)");
				qc::VR_Test_Check(qc::VR_PoleHeld(game::self (), h), QSTRS(59846, "the spear in the hand is a pole weapon (VR_PoleHeld: the Lan..."));
			}
			// if(VR_EH_Blow(WID_SWORD, 6, 0, FALSE, t))
			t0 = qc::VR_EH_Blow(13.0f, 6.0f, 0.0f, G->cVR_OffHand, t) != 0.0f;
			if (QI(t0))
			{
				// float stuck = w != world && VR_AxeStick_InMonster(w) && w.vr_stick_embed == AXESTICK_POINT;
				stuck = (w != G->world.ofs () && qc::VR_AxeStick_InMonster(Ent (w))) && E(w)->vr_stick_embed == G->TRUE_;
				// VR_Test_Check(stuck, sprintf("a spear's thrust at 6 m/s is stuck by its point (depth %.1f units)", w != world ? w.vr_stick_depth : 0));
				if (w != G->world.ofs ())
				{
					ternary = E(w)->vr_stick_depth;
				}
				else
				{
					ternary = 0.0f;
				}
				bi::sprintf (QSTRS(59847, "a spear's thrust at 6 m/s is stuck by its point (depth %.1f ..."), ternary);
				qc::VR_Test_Check(stuck, game::Str (QI(F(OFS_RETURN))));
				// VR_Test_Check(vr_et_m.health < vr_sp_hp, sprintf("its thrust dealt %g damage", vr_sp_hp - vr_et_m.health));
				t0 = E(G->vr_et_m)->health < G->vr_sp_hp;
				t1 = G->vr_sp_hp - E(G->vr_et_m)->health;
				bi::sprintf (QSTRS(59848, "its thrust dealt %g damage"), t1);
				qc::VR_Test_Check(t0, game::Str (QI(F(OFS_RETURN))));
				// VR_Test_Check(w == world || w.model == "progs/v_spear.mdl", sprintf("the stuck blade is the spear (%s)", w.model));
				t0 = w == G->world.ofs ();
				if (!QI(t0))
				{
					t1 = QCPP_SEQ(E(w)->model, QSTR(53586, "progs/v_spear.mdl"));
				}
				t0 = t0 || t1;
				bi::sprintf (QSTRS(59849, "the stuck blade is the spear (%s)"), E(w)->model.bits ());
				qc::VR_Test_Check(t0, game::Str (QI(F(OFS_RETURN))));
				// if(stuck)
				if (stuck != 0.0f)
				{
					// VR_Test_Check(w.vr_stick_bladelen > 4 && w.vr_stick_bladelen < 10 && w.vr_stick_depth <= w.vr_stick_bladelen,
					t0 = E(w)->vr_stick_bladelen > 4.0f;
					if (QI(t0))
					{
						t1 = E(w)->vr_stick_bladelen < 10.0f;
					}
					t0 = t0 && t1;
					if (QI(t0))
					{
						t1 = E(w)->vr_stick_depth <= E(w)->vr_stick_bladelen;
					}
					t0 = t0 && t1;
					// sprintf("its blade is its head alone: %.1f units (4 .. 10), %.1f in", w.vr_stick_bladelen, w.vr_stick_depth));
					bi::sprintf (QSTRS(59850, "its blade is its head alone: %.1f units (4 .. 10), %.1f in"), E(w)->vr_stick_bladelen, E(w)->vr_stick_depth);
					qc::VR_Test_Check(t0, game::Str (QI(F(OFS_RETURN))));
					// VR_EH_HandTo(vr_eh_start - vr_eh_fw * 12, 0.5); // (drawn straight back along the thrust)
					qc::VR_EH_HandTo(G->vr_eh_start - (G->vr_eh_fw * 12.0f), 0.5f);
					// VR_ET_To(5);
					qc::VR_ET_To(5.0f);
					// return;
					QCPP_LEAVE(); return;
				}
				// VR_EH_NextCase();
				qc::VR_EH_NextCase(game::self ());
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// if(vr_et_s == 5 && (w == world || t > 3))
		t0 = G->vr_et_s == 5.0f;
		if (QI(t0))
		{
			t1 = (w == G->world.ofs ()) || (t > 3.0f);
		}
		if (t0 && t1)
		{
			// VR_Test_Check(w == world && VR_SP_InHand(p, h), sprintf("drawn back, it comes out into the hand (stuck: %g; holds %g, kind %g)",
			t0 = w == G->world.ofs () && qc::VR_SP_InHand(Ent (p), h);
			// w != world, VRGetEntWeapon(p, h), VR_ADMelee_Kind(VRGetEntWeaponFlags(p, h))));
			t1 = w != G->world.ofs ();
			t8 = (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand));
			F(OFS_RETURN) = qc::VR_ADMelee_Kind((E(p)->weaponflags * (h != G->cVR_OffHand)) + (E(p)->weaponflags2 * (h == G->cVR_OffHand)));
			bi::sprintf (QSTRS(59851, "drawn back, it comes out into the hand (stuck: %g; holds %g,..."), t1, t8, F(OFS_RETURN));
			qc::VR_Test_Check(t0, game::Str (QI(F(OFS_RETURN))));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase(game::self ());
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_et_case == 1)
	if (G->vr_et_case == 1.0f)
	{
		// if(vr_et_s == 2 && vr_sp_hp == 0) { vr_sp_hp = vr_et_m.health; }
		if ((G->vr_et_s == 2.0f) && (G->vr_sp_hp == 0.0f))
		{
			G->vr_sp_hp = E(G->vr_et_m)->health;
		}
		// if(vr_et_s == 0) { vr_sp_hp = 0; }
		if (G->vr_et_s == 0.0f)
		{
			G->vr_sp_hp = 0.0f;
		}
		// if(VR_EH_Blow(WID_SWORD, 6, 0, TRUE, t))
		t0 = qc::VR_EH_Blow(13.0f, 6.0f, 0.0f, G->TRUE_, t) != 0.0f;
		if (QI(t0))
		{
			// VR_Test_Check(vr_et_m.health < vr_sp_hp, sprintf("a spear's swing at 6 m/s hurts a grunt (%g damage)", vr_sp_hp - vr_et_m.health));
			t0 = E(G->vr_et_m)->health < G->vr_sp_hp;
			bi::sprintf (QSTRS(59852, "a spear's swing at 6 m/s hurts a grunt (%g damage)"), G->vr_sp_hp - E(G->vr_et_m)->health);
			qc::VR_Test_Check(t0, game::Str (QI(F(OFS_RETURN))));
			// VR_Test_Check(VR_Blow(h).mh_kind == VR_MKIND_SLASH, sprintf("with its head: a cut, not the shaft's blunt blow (kind %g, %s)",
			t0 = E(qc::VR_Blow(game::self (), h))->mh_kind;
			t0 = t0 == G->cVR_OffHand;
			// VR_Blow(h).mh_kind, VR_Blow(h).mh_part));
			I(OFS_RETURN) = qc::VR_Blow(game::self (), h).ofs ();
			t1 = F(OFS_RETURN);
			I(OFS_RETURN) = qc::VR_Blow(game::self (), h).ofs ();
			bi::sprintf (QSTRS(59853, "with its head: a cut, not the shaft's blunt blow (kind %g, %..."), E(QI(t1))->mh_kind, E(I(OFS_RETURN))->mh_part.bits ());
			qc::VR_Test_Check(t0, game::Str (QI(F(OFS_RETURN))));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase(game::self ());
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_et_case == 2)
	if (G->vr_et_case == 2.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// setorigin(p, vr_eh_home);
			bi::setorigin (Ent (p), G->vr_eh_home);
			// vr_et_at = VR_ET_FaceWall(220);
			G->vr_et_at = qc::VR_ET_FaceWall(game::self (), 220.0f);
			// makevectors('0 1 0' * p.v_viewangle_y);
			bi::makevectors (glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
			// vr_et_flags = VR_SP_Flags();
			G->vr_et_flags = qc::VR_SP_Flags();
			// vr_et_w = VR_ET_ThrowSword(WID_SWORD, vr_et_at - v_forward * 90, v_forward, v_forward, FALSE);
			G->vr_et_w = qc::VR_ET_ThrowSword(game::self (), 13.0f, G->vr_et_at - (G->v_forward * 90.0f), G->v_forward, G->v_forward, G->cVR_OffHand);
			// vr_et_flags = 0;
			G->vr_et_flags = 0.0f;
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(VR_ET_Resolved(vr_et_w))
		t0 = qc::VR_ET_Resolved(G->vr_et_w) != 0.0f;
		if (QI(t0))
		{
			// VR_Test_Check(vr_et_w.vr_stick_kind == AXESTICK_LEVEL && vr_et_w.vr_stick_embed == AXESTICK_POINT &&
			t0 = E(G->vr_et_w)->vr_stick_kind == G->TRUE_;
			if (QI(t0))
			{
				t1 = E(G->vr_et_w)->vr_stick_embed == G->TRUE_;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				// vr_et_w.model == "progs/v_spear.mdl", sprintf("a thrown spear sticks in the wall by its point (kind %g, how %g, depth %.1f, %s)",
				t1 = QCPP_SEQ(E(G->vr_et_w)->model, QSTR(53586, "progs/v_spear.mdl"));
			}
			t0 = t0 && t1;
			// vr_et_w.vr_stick_kind, vr_et_w.vr_stick_embed, vr_et_w.vr_stick_depth, vr_et_w.model));
			bi::sprintf (QSTRS(59854, "a thrown spear sticks in the wall by its point (kind %g, how..."), E(G->vr_et_w)->vr_stick_kind, E(G->vr_et_w)->vr_stick_embed, E(G->vr_et_w)->vr_stick_depth, E(G->vr_et_w)->model.bits ());
			qc::VR_Test_Check(t0, game::Str (QI(F(OFS_RETURN))));
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_et_case == 3)
	if (G->vr_et_case == 3.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// setorigin(p, vr_eh_home); // (case 2 left you facing the wall from 220 units: the grunt was against it, the throw began in it)
			bi::setorigin (Ent (p), G->vr_eh_home);
			// vr_et_m = VR_ET_Grunt(110);
			G->vr_et_m = qc::VR_ET_Grunt(110.0f);
			// vr_et_m.health = vr_et_m.max_health = 400; // (a thrown spear's blow, a sword's, kills a grunt outright: gibbed, no body to stay in)
			QSETF(G->vr_et_m, fld::max_health, 306047, 400.0f);
			QSETF(G->vr_et_m, fld::health, 306049, 400.0f);
			// vr_sp_hp = vr_et_m.health;
			G->vr_sp_hp = E(G->vr_et_m)->health;
			// vr_et_flags = VR_SP_Flags();
			G->vr_et_flags = qc::VR_SP_Flags();
			// vr_et_w = VR_ET_SwordAt(VR_ET_Chest(vr_et_m), 80, TRUE);
			QSETV(OFS_PARM0, qc::VR_ET_Chest(G->vr_et_m));
			F(OFS_PARM1) = 80.0f;
			F(OFS_PARM2) = G->TRUE_;
			QCPP_CALL(306059, 3, qct::VR_ET_SwordAt);
			G->vr_et_w = game::Ent (I(OFS_RETURN));
			// vr_et_flags = 0;
			G->vr_et_flags = 0.0f;
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(VR_ET_Resolved(vr_et_w))
		t0 = qc::VR_ET_Resolved(G->vr_et_w) != 0.0f;
		if (QI(t0))
		{
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && vr_et_w.vr_stick_embed == AXESTICK_POINT, sprintf("a spear thrown at a grunt stays in it by its point (kind %g, 
			t0 = qc::VR_AxeStick_InMonster(G->vr_et_w);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = E(G->vr_et_w)->vr_stick_embed == G->TRUE_;
			}
			t0 = t0 && t1;
			// vr_et_w.vr_stick_kind, vr_et_w.vr_stick_embed, vr_et_w.vr_stick_depth));
			bi::sprintf (QSTRS(59855, "a spear thrown at a grunt stays in it by its point (kind %g,..."), E(G->vr_et_w)->vr_stick_kind, E(G->vr_et_w)->vr_stick_embed, E(G->vr_et_w)->vr_stick_depth);
			qc::VR_Test_Check(t0, game::Str (QI(F(OFS_RETURN))));
			// VR_Test_Check(vr_et_m.health < vr_sp_hp, sprintf("the throw hurt it (%g damage)", vr_sp_hp - vr_et_m.health));
			t0 = E(G->vr_et_m)->health < G->vr_sp_hp;
			bi::sprintf (QSTRS(59833, "the throw hurt it (%g damage)"), G->vr_sp_hp - E(G->vr_et_m)->health);
			qc::VR_Test_Check(t0, game::Str (QI(F(OFS_RETURN))));
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_et_case == 4)
	if (G->vr_et_case == 4.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// setorigin(p, vr_eh_home);
			bi::setorigin (Ent (p), G->vr_eh_home);
			// localcmd("+grabmain\n"); // (the mock hand's grip closed, as VR_EH_Blow's: else the hand lets it fall)
			bi::localcmd (QSTRS(59145, "+grabmain\n"));
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 1 && VR_HandGrabUtil_IsHandGrabbing(p, h) && t > 0.1)
		t0 = G->vr_et_s == 1.0f;
		if (QI(t0))
		{
			t21 = ((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand));
		}
		if ((t0 && t21) && (t > 0.100000001f))
		{
			// VR_EH_Give(WID_SWORD, VR_SP_Flags());
			F(OFS_RETURN) = qc::VR_SP_Flags();
			qc::VR_EH_Give(game::self (), 13.0f, F(OFS_RETURN));
			// VR_ET_To(6);
			qc::VR_ET_To(6.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 6 && t > 0.2)
		t1 = t > 0.200000003f;
		if ((G->vr_et_s == 6.0f) && t1)
		{
			// VR_Test_Check(!VR_HasOtherAmmo(h) && WeaponIdToAmmoId(WID_SWORD, VR_SP_Flags()) == AID_NONE && VR_SP_InHand(p, h),
			t0 = !qc::VR_HasOtherAmmo(game::self (), h);
			if (QI(t0))
			{
				F(OFS_RETURN) = qc::VR_SP_Flags();
				F(OFS_RETURN) = qc::WeaponIdToAmmoId(13.0f, F(OFS_RETURN));
				t1 = F(OFS_RETURN) == G->cVR_OffHand;
			}
			t0 = (t0 && t1) && qc::VR_SP_InHand(Ent (p), h);
			// sprintf("no ammo: no other ammo, none to show (other ammo %g, ammo id %g)", VR_HasOtherAmmo(h), WeaponIdToAmmoId(WID_SWORD, VR_SP_Flags())));
			t1 = qc::VR_HasOtherAmmo(game::self (), h);
			F(OFS_RETURN) = qc::VR_SP_Flags();
			F(OFS_RETURN) = qc::WeaponIdToAmmoId(13.0f, F(OFS_RETURN));
			bi::sprintf (QSTRS(59856, "no ammo: no other ammo, none to show (other ammo %g, ammo id..."), t1, F(OFS_RETURN));
			qc::VR_Test_Check(t0, game::Str (QI(F(OFS_RETURN))));
			// VR_RevGrip_Flip(h);
			qc::VR_RevGrip_Flip(game::self (), h);
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 2 && t > 0.2)
		if ((G->vr_et_s == 2.0f) && (t > 0.200000003f))
		{
			// VR_Test_Check((VRGetEntWeaponFlags(p, h) & QVR_WPNFLAG_REVGRIP) && VR_SP_InHand(p, h), "the flip grip: reversed, still the spear");
			t12 = (float)((int)((E(p)->weaponflags * (h != G->cVR_OffHand)) + (E(p)->weaponflags2 * (h == G->cVR_OffHand))) & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
			if (t12 != 0.0f)
			{
				F(OFS_RETURN) = qc::VR_SP_InHand(Ent (p), h);
			}
			qc::VR_Test_Check(float(t12 && F(OFS_RETURN)), QSTRS(59857, "the flip grip: reversed, still the spear"));
			// VR_RevGrip_Flip(h);
			qc::VR_RevGrip_Flip(game::self (), h);
			// VR_ET_To(3);
			qc::VR_ET_To(3.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 3 && t > 0.2)
		if ((G->vr_et_s == 3.0f) && (t > 0.200000003f))
		{
			// VR_Test_Check(!(VRGetEntWeaponFlags(p, h) & QVR_WPNFLAG_REVGRIP), "flipped again: upright");
			qc::VR_Test_Check(float(!(float)((int)((E(p)->weaponflags * (h != G->cVR_OffHand)) + (E(p)->weaponflags2 * (h == G->cVR_OffHand))) & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_)), QSTRS(59858, "flipped again: upright"));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase(game::self ());
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_et_case == 5 && VR_FlatPlay(p))
	t16 = G->vr_et_case == 5.0f;
	if (QI(t16))
	{
		F(OFS_RETURN) = qc::VR_FlatPlay(Ent (p));
	}
	if (t16 && F(OFS_RETURN))
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// setorigin(p, vr_eh_home - '0 40 0'); // (back from the hall's obstacle 60 ahead of where you began)
			bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3(0.0f, 40.0f, 0.0f));
			// p.velocity = '0 0 0';
			QSETV3(p, fld::velocity, 306227, glm::vec3(0.0f, 0.0f, 0.0f));
			// VR_EH_Give(WID_SWORD, VR_SP_Flags());
			F(OFS_RETURN) = qc::VR_SP_Flags();
			qc::VR_EH_Give(game::self (), 13.0f, F(OFS_RETURN));
			// vr_et_m = VR_ET_Grunt(52);
			G->vr_et_m = qc::VR_ET_Grunt(52.0f);
			// makevectors('0 1 0' * p.v_viewangle_y);
			bi::makevectors (glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
			// setorigin(vr_et_m, p.origin + v_forward * 42 - '0 0 1'); // (its body's front just past the spear at rest: its tip 32 ahead, the thrust 14 on)
			bi::setorigin (G->vr_et_m, (E(p)->origin + (G->v_forward * 42.0f)) - glm::vec3(0.0f, 0.0f, 1.0f));
			// vr_sp_n = 0;
			G->vr_sp_n = 0.0f;
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 1 && t > 0.3)
		if ((G->vr_et_s == 1.0f) && (t > 0.300000012f))
		{
			// VR_Test_Check(VR_SP_InHand(p, h), "flat screen: the spear held in the main hand");
			qc::VR_Test_Check(qc::VR_SP_InHand(Ent (p), h), QSTRS(59859, "flat screen: the spear held in the main hand"));
			// vr_sp_hp = vr_et_m.health;
			G->vr_sp_hp = E(G->vr_et_m)->health;
			// localcmd("vr_flatplay_status\nvr_flat_punch main\n"); // (its "spear:" line: flat play's spear pose, a pole weapon's) // (the fire button's punch: a pole weapon
			bi::localcmd (QSTRS(59860, "vr_flatplay_status\nvr_flat_punch main\n"));
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 2 && t > 0.9)
		if ((G->vr_et_s == 2.0f) && (t > 0.899999976f))
		{
			// VR_Test_Check(vr_et_m.health < vr_sp_hp, sprintf("flat screen: its thrust hurts a grunt ahead (%g damage; it at %v, you at %v)", vr_sp_hp - vr_et_m.health, vr_e
			t16 = E(G->vr_et_m)->health < G->vr_sp_hp;
			bi::sprintf (QSTRS(59861, "flat screen: its thrust hurts a grunt ahead (%g damage; it a..."), G->vr_sp_hp - E(G->vr_et_m)->health, E(G->vr_et_m)->origin, E(p)->origin);
			qc::VR_Test_Check(t16, game::Str (QI(F(OFS_RETURN))));
			// VR_Test_Check(w != world || VR_SP_InHand(p, h), sprintf("the spear stuck in it or still in the hand (holds %g)", VRGetEntWeapon(p, h)));
			t16 = w != G->world.ofs () || qc::VR_SP_InHand(Ent (p), h);
			bi::sprintf (QSTRS(59862, "the spear stuck in it or still in the hand (holds %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
			qc::VR_Test_Check(t16, game::Str (QI(F(OFS_RETURN))));
			// if(w != world)
			if (w != G->world.ofs ())
			{
				// dprint("spear: flat thrust stuck, pulling\n");
				bi::dprint (QSTRS(59863, "spear: flat thrust stuck, pulling\n"));
			}
			// VR_ET_To(3);
			qc::VR_ET_To(3.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 3 && w != world && t > 0.75 && vr_sp_n < 8)
		t16 = (G->vr_et_s == 3.0f) && (w != G->world.ofs ());
		t16 = t16 && (t > 0.75f);
		if (t16 && (G->vr_sp_n < 8.0f))
		{
			// localcmd("+attack\n"); // (a fresh press of the fire button pulls a stuck blade: VR_Embed_FlatPull)
			bi::localcmd (QSTRS(58719, "+attack\n"));
			// vr_sp_n = vr_sp_n + 1;
			G->vr_sp_n = G->vr_sp_n + 1.0f;
			// VR_ET_To(7);
			qc::VR_ET_To(7.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 7 && t > 0.1)
		t21 = t > 0.100000001f;
		if ((G->vr_et_s == 7.0f) && t21)
		{
			// localcmd("-attack\n"); // (let go: the next press is a fresh one)
			bi::localcmd (QSTRS(58720, "-attack\n"));
			// VR_ET_To(3);
			qc::VR_ET_To(3.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 3 && (w == world || vr_sp_n >= 8) && t > 0.75)
		t16 = G->vr_et_s == 3.0f && ((w == G->world.ofs ()) || (G->vr_sp_n >= 8.0f));
		if (t16 && (t > 0.75f))
		{
			// VR_Test_Check(w == world && VR_SP_InHand(p, h), sprintf("flat screen: out (%g presses), back in the hand", vr_sp_n));
			t16 = w == G->world.ofs () && qc::VR_SP_InHand(Ent (p), h);
			bi::sprintf (QSTRS(59864, "flat screen: out (%g presses), back in the hand"), G->vr_sp_n);
			qc::VR_Test_Check(t16, game::Str (QI(F(OFS_RETURN))));
			// localcmd("impulse 43\n"); // (B: no other ammo, so the grip flips)
			bi::localcmd (QSTRS(59865, "impulse 43\n"));
			// VR_ET_To(4);
			qc::VR_ET_To(4.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 4 && t > 0.3)
		if ((G->vr_et_s == 4.0f) && (t > 0.300000012f))
		{
			// VR_Test_Check((VRGetEntWeaponFlags(p, h) & QVR_WPNFLAG_REVGRIP) && VR_SP_InHand(p, h), "flat screen: B flips its grip, still the spear");
			t24 = (float)((int)((E(p)->weaponflags * (h != G->cVR_OffHand)) + (E(p)->weaponflags2 * (h == G->cVR_OffHand))) & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
			if (t24 != 0.0f)
			{
				F(OFS_RETURN) = qc::VR_SP_InHand(Ent (p), h);
			}
			qc::VR_Test_Check(float(t24 && F(OFS_RETURN)), QSTRS(59866, "flat screen: B flips its grip, still the spear"));
			// localcmd("impulse 43\n");
			bi::localcmd (QSTRS(59865, "impulse 43\n"));
			// VR_ET_To(5);
			qc::VR_ET_To(5.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 5 && t > 0.3)
		if ((G->vr_et_s == 5.0f) && (t > 0.300000012f))
		{
			// VR_Test_Check(!(VRGetEntWeaponFlags(p, h) & QVR_WPNFLAG_REVGRIP), "flat screen: B again: upright");
			qc::VR_Test_Check(float(!(float)((int)((E(p)->weaponflags * (h != G->cVR_OffHand)) + (E(p)->weaponflags2 * (h == G->cVR_OffHand))) & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_)), QSTRS(59867, "flat screen: B again: upright"));
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_et_case == 5 && !VR_FlatPlay(p))
	t28 = G->vr_et_case == 5.0f;
	if (QI(t28))
	{
		t29 = !qc::VR_FlatPlay(Ent (p));
	}
	if (t28 && t29)
	{
		// VR_ET_NextCase();
		qc::VR_ET_NextCase();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_et_case == 6 || vr_et_case == 7)
	if ((G->vr_et_case == 6.0f) || (G->vr_et_case == 7.0f))
	{
		// if(VR_FlatPlay(p))
		t28 = qc::VR_FlatPlay(Ent (p)) != 0.0f;
		if (QI(t28))
		{
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
			// return;
			QCPP_LEAVE(); return;
		}
		// float lance = vr_et_case == 7;
		lance = G->vr_et_case == 7.0f;
		// string what = lance ? "the Lance" : "the spear";
		if (lance != 0.0f)
		{
			ternary_77507 = QSTR(59868, "the Lance");
		}
		else
		{
			ternary_77507 = QSTR(59869, "the spear");
		}
		what = ternary_77507;
		// vr_eh_along = 0.3; // (the body meets the line 0.3 of the way out: its head, from 0.55 or 0.73, passes it by)
		G->vr_eh_along = 0.300000012f;
		// if(lance)
		if (lance != 0.0f)
		{
			// vr_eh_flags = 0;
			G->vr_eh_flags = 0.0f;
			// entity inst = VRGetEntWeaponInst(p, h);
			inst = qc::VRGetEntWeaponInst(Ent (p), h).ofs ();
			// if(vr_et_s == 2 && inst != world && VRGetEntWeapon(p, h) == WID_LIGHTNING && !DW_LanceHeld(h))
			t28 = (G->vr_et_s == 2.0f) && (inst != G->world.ofs ());
			if (QI(t28))
			{
				t33 = ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 11.0f;
			}
			if ((t28 && t33) && !qc::DW_LanceHeld(game::self (), h))
			{
				// inst.wi_dwvar = DW_VariantFor(WID_LIGHTNING); // (the lightning gun's record as the Lance: vr_ad_test 207's)
				F(OFS_RETURN) = qc::DW_VariantFor(11.0f);
				QSETF(inst, fld::wi_dwvar, 306454, F(OFS_RETURN));
			}
			// if(vr_et_s == 0)
		}
		if (G->vr_et_s == 0.0f)
		{
			// vr_sp_hp = 0;
			G->vr_sp_hp = 0.0f;
			// vr_wound_lastkind = 0;
			G->vr_wound_lastkind = 0.0f;
		}
		// if(vr_et_s == 2 && vr_sp_hp == 0) { vr_sp_hp = vr_et_m.health; }
		t33 = G->vr_sp_hp == 0.0f;
		if ((G->vr_et_s == 2.0f) && t33)
		{
			G->vr_sp_hp = E(G->vr_et_m)->health;
		}
		// vr_eh_ahead = 34;
		G->vr_eh_ahead = 34.0f;
		// if(VR_EH_Blow(lance ? WID_LIGHTNING : WID_SWORD, 6, 0, TRUE, t))
		if (lance != 0.0f)
		{
			ternary_77509 = 11.0f;
		}
		else
		{
			ternary_77509 = 13.0f;
		}
		t28 = qc::VR_EH_Blow(ternary_77509, 6.0f, 0.0f, G->TRUE_, t) != 0.0f;
		if (QI(t28))
		{
			// entity b = VR_Blow(h);
			b = qc::VR_Blow(game::self (), h).ofs ();
			// VR_Test_Check(lance ? DW_LanceHeld(h) : VR_SP_InHand(p, h), sprintf("%s in the hand (a pole weapon: %g)", what, VR_PoleHeld(h)));
			if (lance != 0.0f)
			{
				t28 = qc::DW_LanceHeld(game::self (), h);
				ternary_77511 = t28;
			}
			else
			{
				ternary_77511 = qc::VR_SP_InHand(Ent (p), h);
			}
			F(OFS_RETURN) = qc::VR_PoleHeld(game::self (), h);
			bi::sprintf (QSTRS(59870, "%s in the hand (a pole weapon: %g)"), what, F(OFS_RETURN));
			qc::VR_Test_Check(ternary_77511, game::Str (QI(F(OFS_RETURN))));
			// VR_Test_Check(b.mh_kind == VR_MKIND_POMMEL && b.mh_part == "the shaft", sprintf("%s's swing landed with its shaft, a blunt blow (kind %g, %s, %.2f of the line)"
			t28 = E(b)->mh_kind == G->VR_ATT_DAGGER_;
			if (QI(t28))
			{
				t33 = QCPP_SEQ(E(b)->mh_part, QSTR(54413, "the shaft"));
			}
			t28 = t28 && t33;
			// what, b.mh_kind, b.mh_part, b.mh_c_f));
			bi::sprintf (QSTRS(59871, "%s's swing landed with its shaft, a blunt blow (kind %g, %s,..."), what, E(b)->mh_kind, E(b)->mh_part.bits (), E(b)->mh_c_f);
			qc::VR_Test_Check(t28, game::Str (QI(F(OFS_RETURN))));
			// VR_Test_Check(vr_et_m.health < vr_sp_hp, sprintf("its shaft hurts a grunt (%g damage)", vr_sp_hp - vr_et_m.health));
			t28 = E(G->vr_et_m)->health < G->vr_sp_hp;
			bi::sprintf (QSTRS(59872, "its shaft hurts a grunt (%g damage)"), G->vr_sp_hp - E(G->vr_et_m)->health);
			qc::VR_Test_Check(t28, game::Str (QI(F(OFS_RETURN))));
			// VR_Test_Check(w == world, "the shaft's blow leaves nothing stuck in it (no embed)");
			qc::VR_Test_Check(float(w == G->world.ofs ()), QSTRS(59873, "the shaft's blow leaves nothing stuck in it (no embed)"));
			// VR_Test_Check(vr_wound_lastkind - floor(vr_wound_lastkind) == 0.5, sprintf("its wound a blunt blow's (wound kind %g: + 0.5 blunt)", vr_wound_lastkind));
			t28 = (G->vr_wound_lastkind - qbi::floor(G->vr_wound_lastkind)) == 0.5f;
			bi::sprintf (QSTRS(59874, "its wound a blunt blow's (wound kind %g: + 0.5 blunt)"), G->vr_wound_lastkind);
			qc::VR_Test_Check(t28, game::Str (QI(F(OFS_RETURN))));
			// vr_eh_ahead = 0;
			G->vr_eh_ahead = 0.0f;
			// VR_EH_NextCase();
			qc::VR_EH_NextCase(game::self ());
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_et_case == 8)
	if (G->vr_et_case == 8.0f)
	{
		// if(VR_FlatPlay(p))
		t28 = qc::VR_FlatPlay(Ent (p)) != 0.0f;
		if (QI(t28))
		{
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
			// return;
			QCPP_LEAVE(); return;
		}
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// setorigin(p, vr_eh_home);
			bi::setorigin (Ent (p), G->vr_eh_home);
			// vr_et_m = VR_ET_Grunt(110);
			G->vr_et_m = qc::VR_ET_Grunt(110.0f);
			// vr_et_m.health = vr_et_m.max_health = 400; // (as case 3: a body to stay in)
			QSETF(G->vr_et_m, fld::max_health, 306559, 400.0f);
			QSETF(G->vr_et_m, fld::health, 306561, 400.0f);
			// vr_et_m.frame = vr_sp_k < 8 ? VR_SP_RUN1 + vr_sp_k : (vr_sp_k - 8) * 4; // (run1 .. run8, stand1, stand5)
			if (G->vr_sp_k < 8.0f)
			{
				ternary_77512 = G->VR_SP_RUN1_ + G->vr_sp_k;
			}
			else
			{
				ternary_77512 = (G->vr_sp_k - 8.0f) * 4.0f;
			}
			QSETF(G->vr_et_m, fld::frame, 306569, ternary_77512);
			// vr_et_m.think = SUB_Null; // (no AI step of its own: its spawn's start would set its frame, at a random time)
			QSETI(G->vr_et_m, fld::think, 306571, G->SUB_Null);
			// vr_et_m.nextthink = time + 1;
			QSETF(G->vr_et_m, fld::nextthink, 306574, G->time + 1.0f);
			// vr_et_m.angles_y = vr_et_m.angles_y + (vr_sp_k - 3 * floor(vr_sp_k / 3) - 1) * 35;
			t28 = E(G->vr_et_m)->angles.y;
			t33 = 3.0f * qbi::floor(G->vr_sp_k / 3.0f);
			t28 = t28 + (((G->vr_sp_k - t33) - 1.0f) * 35.0f);
			QSETF(G->vr_et_m, fld::angles_y, 306584, t28);
			// makevectors('0 1 0' * p.angles_y);
			bi::makevectors (glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
			// vector aim = VR_ET_Chest(vr_et_m) + v_right * ((vr_sp_k - 5 * floor(vr_sp_k / 5)) - 2) * 2.5;
			QSETV(OFS_RETURN, qc::VR_ET_Chest(G->vr_et_m));
			v0 = QV(OFS_RETURN);
			t28 = 5.0f * qbi::floor(G->vr_sp_k / 5.0f);
			aim = v0 + ((G->v_right * ((G->vr_sp_k - t28) - 2.0f)) * 2.5f);
			// vr_et_flags = VR_SP_Flags();
			G->vr_et_flags = qc::VR_SP_Flags();
			// vr_et_w = VR_ET_SwordAt(aim, 80, TRUE);
			G->vr_et_w = qc::VR_ET_SwordAt(game::self (), aim, 80.0f, G->TRUE_);
			// vr_et_flags = 0;
			G->vr_et_flags = 0.0f;
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 1 && VR_ET_Resolved(vr_et_w))
		t28 = G->vr_et_s == 1.0f;
		if (QI(t28))
		{
			F(OFS_RETURN) = qc::VR_ET_Resolved(G->vr_et_w);
		}
		if (t28 && F(OFS_RETURN))
		{
			// float inIt = VR_AxeStick_InMonster(vr_et_w) && vr_et_w.vr_stick_embed == AXESTICK_POINT;
			t28 = qc::VR_AxeStick_InMonster(G->vr_et_w);
			t33 = t28 != 0.0f;
			if (QI(t33))
			{
				t33 = E(G->vr_et_w)->vr_stick_embed == G->TRUE_;
			}
			inIt = t28 && t33;
			// vr_sp_stuck = vr_sp_stuck + inIt;
			G->vr_sp_stuck = G->vr_sp_stuck + inIt;
			// dprint(sprintf("embedspear: throw %g (frame %g): %s (kind %g, how %g, depth %.1f)\n", vr_sp_k + 1, vr_et_m.frame,
			t28 = G->vr_sp_k + 1.0f;
			// inIt ? "stuck in the grunt" : "did not stay in it", vr_et_w.vr_stick_kind, vr_et_w.vr_stick_embed, vr_et_w.vr_stick_depth));
			if (inIt != 0.0f)
			{
				ternary_77517 = QSTR(59876, "stuck in the grunt");
			}
			else
			{
				ternary_77517 = QSTR(59877, "did not stay in it");
			}
			bi::dprint (bi::sprintf (QSTRS(59875, "embedspear: throw %g (frame %g): %s (kind %g, how %g, depth ..."), t28, E(G->vr_et_m)->frame, ternary_77517, E(G->vr_et_w)->vr_stick_kind, E(G->vr_et_w)->vr_stick_embed, E(G->vr_et_w)->vr_stick_depth));
			// vr_sp_k = vr_sp_k + 1;
			G->vr_sp_k = G->vr_sp_k + 1.0f;
			// VR_ET_Clean();
			qc::VR_ET_Clean();
			// if(vr_sp_k < VR_SP_THROWS)
			if (G->vr_sp_k < G->MOVETYPE_BOUNCE_)
			{
				// VR_ET_To(0);
				qc::VR_ET_To(0.0f);
				// return;
				QCPP_LEAVE(); return;
			}
			// VR_Test_Check(vr_sp_stuck == VR_SP_THROWS, sprintf("%g of %g straight throws at a grunt (run and stand poses) stay in it by the point",
			t28 = G->vr_sp_stuck == G->MOVETYPE_BOUNCE_;
			// vr_sp_stuck, VR_SP_THROWS));
			bi::sprintf (QSTRS(59878, "%g of %g straight throws at a grunt (run and stand poses) st..."), G->vr_sp_stuck, G->MOVETYPE_BOUNCE_);
			qc::VR_Test_Check(t28, game::Str (QI(F(OFS_RETURN))));
			// vr_sp_k = vr_sp_stuck = 0;
			G->vr_sp_stuck = 0.0f;
			G->vr_sp_k = 0.0f;
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// vr_et_on = 0;
	G->vr_et_on = 0.0f;
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_SP_Flags ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_SP_Flags ();
}
void VR_SP_InHand ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_SP_InHand (Ent (I(OFS_PARM0)), F(OFS_PARM1));
}
void VR_SP_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_SP_Begin ();
	QCPP_DONEG();
}
void VR_SP_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_SP_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
