// vr_dagger_test.cpp -- the game code of QuakeC's vr_dagger_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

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
constexpr int mh_far = 1271;
constexpr int vr_prop_mass = 1917;
} // namespace fld
namespace qb
{
constexpr int cvar_set = 49;
constexpr int find = 17;
constexpr int localcmd = 39;
constexpr int sprintf = 65;
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int remove = 14;
} // namespace qb
} // namespace

namespace qc
{

// vr_dagger_test.qc:20
float VR_DG_Flags ()
{
	QCPP_ENTERF(4260, 2);
	// float() VR_DG_Flags = { return VR_ADMelee_Flags(VR_SWORDKIND_DAGGER); };
	F(OFS_PARM0) = G->IID_EMPATHY_SHIELDS_;
	QCPP_CALL(304984, 1, qct::VR_ADMelee_Flags);
	return QRET(F(OFS_RETURN));
}

// vr_dagger_test.qc:23
void VR_DG_Begin ()
{
	QCPP_ENTERF(4261, 3);
	float ternary;
	bool t0;
	// VR_Test_BeginFlags("embeddagger", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(59815, "embeddagger"), G->TRUE_);
	// cvar_set("vr_knockdown", "0"); // (as test 7: a blow's chance of one takes the body from the hand)
	QBUILTIN(qb::cvar_set, QSTR(52545, "vr_knockdown"), QSTR(53518, "0"));
	// cvar_set("vr_hit_stagger", "0"); // (as test 11: a blow's own chance of a stagger moves the body off the stab)
	QBUILTIN(qb::cvar_set, QSTR(52429, "vr_hit_stagger"), QSTR(53518, "0"));
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E(QBUILTINI(qb::find, G->world, fld::classname, QSTR(53476, "player")))->origin;
	// localcmd("vr_mock_hand_to_absolute 1\n");
	QBUILTIN(qb::localcmd, QSTR(59503, "vr_mock_hand_to_absolute 1\n"));
	// vr_et_on = 40;
	G->vr_et_on = 40.0f;
	// vr_et_case = VR_FlatPlay(VR_Player()) ? 5 : 0; // (flat-screen play: its swing alone)
	t0 = qc::VR_FlatPlay(QI(QBUILTINF(qb::find, G->world, fld::classname, QSTR(53476, "player")))) != 0.0f;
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
	QCPP_LEAVE(); return;
}

// vr_dagger_test.qc:35
void VR_DG_Frame ()
{
	QCPP_ENTERF(4262, 4);
	float t9 = F(77521); // (read before written on a path: the VM's slot)
	float t25 = F(77537); // (read before written on a path: the VM's slot)
	float t45 = F(85289); // (read before written on a path: the VM's slot)
	float t, h, ternary, kind, stuck, depth, ternary_77492, blade, ternary_77494, k, dag, want, ternary_77498, ternary_77499, len, back, len2, back2, shift, ternary_77510, t0, t1, t4, t13, t20, t28, t33;
	int p, w, name, ternary_77489, g_, ternary_77503, ternary_77504, g__77505, ternary_77508, ternary_77511;
	glm::vec3 v0;
	// entity p = self;
	p = G->self;
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade();
	// if(t > VR_ET_GIVEUP)
	if (t > G->MOVETYPE_BOUNCE_)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", vr_et_case, vr_et_s));
		QBUILTIN(qb::sprintf, QSTR(59514, "timed out: case %g state %g"), G->vr_et_case, G->vr_et_s);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_EH_NextCase();
		qc::VR_EH_NextCase();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_et_case <= 2 && vr_et_m != world && vr_et_m.health > 0)
	t1 = G->vr_et_m != G->world;
	t0 = (G->vr_et_case <= 2.0f) && t1;
	if (QI(t0))
	{
		t1 = E(G->vr_et_m)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// vr_et_m.nextthink = time + 0.5; // (the body stands where it is, its blow's anger put off: as test 7's)
		QSETF(G->vr_et_m, fld::nextthink, 305043, G->time + 0.5f);
		// vr_et_m.velocity = '0 0 0';
		QSETV3(G->vr_et_m, fld::velocity, 305045, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// vr_eh_flags = (vr_et_case == 2 || vr_et_case == 7) ? 0 : VR_DG_Flags(); // (VR_EH_Blow's give; VR_EH_NextCase clears it)
	if ((G->vr_et_case == 2.0f) || (G->vr_et_case == 7.0f))
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = qc::VR_DG_Flags();
	}
	G->vr_eh_flags = ternary;
	// if(vr_et_case == 0)
	if (G->vr_et_case == 0.0f)
	{
		// if(VR_EH_Blow(WID_SWORD, 6, 0, TRUE, t))
		t0 = qc::VR_EH_Blow(13.0f, 6.0f, 0.0f, G->TRUE_, t) != 0.0f;
		if (QI(t0))
		{
			// float kind = VR_ADMelee_Kind(VRGetEntWeaponFlags(p, h));
			kind = qc::VR_ADMelee_Kind((E(p)->weaponflags * (h != G->cVR_OffHand)) + (E(p)->weaponflags2 * (h == G->cVR_OffHand)));
			// VR_Test_Check(vr_et_m.health < vr_et_m.max_health, sprintf("a dagger's swing at 6 m/s hurts a grunt (%g damage)",
			t4 = E(G->vr_et_m)->health < E(G->vr_et_m)->max_health;
			// vr_et_m.max_health - vr_et_m.health));
			QBUILTIN(qb::sprintf, QSTR(59816, "a dagger's swing at 6 m/s hurts a grunt (%g damage)"), E(G->vr_et_m)->max_health - E(G->vr_et_m)->health);
			qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
			// VR_Test_Check(w != world || (VRGetEntWeapon(p, h) == WID_SWORD && kind == VR_SWORDKIND_DAGGER),
			t4 = w != G->world;
			if (!QI(t4))
			{
				t9 = ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
				t9 = t9 && (kind == G->IID_EMPATHY_SHIELDS_);
			}
			t4 = t4 || t9;
			// sprintf("the dagger is still in the hand (holds %g, kind %g)", VRGetEntWeapon(p, h), kind));
			QBUILTIN(qb::sprintf, QSTR(59817, "the dagger is still in the hand (holds %g, kind %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)), kind);
			qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_et_case == 1 || vr_et_case == 2)
	t13 = G->vr_et_case == 2.0f;
	if ((G->vr_et_case == 1.0f) || t13)
	{
		// if(VR_EH_Blow(WID_SWORD, 6, 0, FALSE, t))
		t4 = qc::VR_EH_Blow(13.0f, 6.0f, 0.0f, G->cVR_OffHand, t) != 0.0f;
		if (QI(t4))
		{
			// string name = vr_et_case == 1 ? "dagger" : "knight's sword";
			if (G->vr_et_case == 1.0f)
			{
				ternary_77489 = QSTR(59818, "dagger");
			}
			else
			{
				ternary_77489 = QSTR(59819, "knight's sword");
			}
			name = ternary_77489;
			// float stuck = w != world && VR_AxeStick_InMonster(w) && w.vr_stick_embed == AXESTICK_POINT;
			stuck = (w != G->world && qc::VR_AxeStick_InMonster(w)) && E(w)->vr_stick_embed == G->TRUE_;
			// float depth = w != world ? w.vr_stick_depth : 0;
			if (w != G->world)
			{
				ternary_77492 = E(w)->vr_stick_depth;
			}
			else
			{
				ternary_77492 = 0.0f;
			}
			depth = ternary_77492;
			// float blade = w != world ? w.vr_stick_bladelen : 0;
			if (w != G->world)
			{
				ternary_77494 = E(w)->vr_stick_bladelen;
			}
			else
			{
				ternary_77494 = 0.0f;
			}
			blade = ternary_77494;
			// VR_Test_Check(stuck, sprintf("a %s's stab at 6 m/s is stuck by its point (depth %.1f units)", name, depth));
			QBUILTIN(qb::sprintf, QSTR(59820, "a %s's stab at 6 m/s is stuck by its point (depth %.1f units..."), name, depth);
			qc::VR_Test_Check(stuck, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_et_m.health < vr_et_m.max_health, sprintf("its blow dealt %g damage", vr_et_m.max_health - vr_et_m.health));
			t4 = E(G->vr_et_m)->health < E(G->vr_et_m)->max_health;
			t13 = E(G->vr_et_m)->max_health - E(G->vr_et_m)->health;
			QBUILTIN(qb::sprintf, QSTR(59821, "its blow dealt %g damage"), t13);
			qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
			// if(vr_et_case == 1)
			if (G->vr_et_case == 1.0f)
			{
				// VR_Test_Check(w == world || w.model == "progs/v_dagger.mdl", sprintf("the stuck blade is the dagger (%s)", w.model));
				t4 = w == G->world || QCPP_SEQ(E(w)->model, QSTR(53578, "progs/v_dagger.mdl"));
				QBUILTIN(qb::sprintf, QSTR(59822, "the stuck blade is the dagger (%s)"), QF(E(w)->model));
				qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
				// vr_dg_blade = blade;
				G->vr_dg_blade = blade;
				// else if(stuck)
			}
			else if (stuck != 0.0f)
			{
				// VR_Test_Check(vr_dg_blade > blade * 0.25 && vr_dg_blade < blade * 0.45, sprintf("the dagger's blade (a held stab's "
				t4 = G->vr_dg_blade > (blade * 0.25f) && G->vr_dg_blade < (blade * 0.449999988f);
				// "reach in) is a third of the sword's: %.1f units of %.1f", vr_dg_blade, blade));
				QBUILTIN(qb::sprintf, QSTR(59823, "the dagger's blade (a held stab's reach in) is a third of th..."), G->vr_dg_blade, blade);
				qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
			}
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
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
			// setorigin(p, vr_eh_home);
			QBUILTIN(qb::setorigin, p, G->vr_eh_home);
			// vr_et_at = VR_ET_FaceWall(220);
			G->vr_et_at = qc::VR_ET_FaceWall(220.0f);
			// makevectors('0 1 0' * p.v_viewangle_y);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
			// vr_et_flags = VR_DG_Flags();
			G->vr_et_flags = qc::VR_DG_Flags();
			// vr_et_w = VR_ET_ThrowSword(WID_SWORD, vr_et_at - v_forward * 90, v_forward, v_forward, FALSE);
			G->vr_et_w = qc::VR_ET_ThrowSword(13.0f, G->vr_et_at - (G->v_forward * 90.0f), G->v_forward, G->v_forward, G->cVR_OffHand);
			// vr_et_flags = 0;
			G->vr_et_flags = 0.0f;
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(VR_ET_Resolved(vr_et_w))
		t4 = qc::VR_ET_Resolved(G->vr_et_w) != 0.0f;
		if (QI(t4))
		{
			// VR_Test_Check(vr_et_w.vr_stick_kind == AXESTICK_LEVEL && vr_et_w.model == "progs/v_dagger.mdl",
			t4 = E(G->vr_et_w)->vr_stick_kind == G->TRUE_ && QCPP_SEQ(E(G->vr_et_w)->model, QSTR(53578, "progs/v_dagger.mdl"));
			// vr_et_w.vr_stick_embed, vr_et_w.vr_stick_depth, vr_et_w.model));
			QBUILTIN(qb::sprintf, QSTR(59824, "a thrown dagger sticks in the wall (kind %g, how %g, depth %..."), E(G->vr_et_w)->vr_stick_kind, E(G->vr_et_w)->vr_stick_embed, E(G->vr_et_w)->vr_stick_depth, QF(E(G->vr_et_w)->model));
			qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
			// if(vr_et_w.vr_stick_embed == AXESTICK_POINT)
			if (E(G->vr_et_w)->vr_stick_embed == G->TRUE_)
			{
				// VR_ET_CheckTip(vr_et_w);
				qc::VR_ET_CheckTip(G->vr_et_w);
			}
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
			// vr_et_m = VR_ET_Grunt(110);
			G->vr_et_m = qc::VR_ET_Grunt(110.0f);
			// vr_dg_hp = vr_et_m.health;
			G->vr_dg_hp = E(G->vr_et_m)->health;
			// vr_et_flags = VR_DG_Flags();
			G->vr_et_flags = qc::VR_DG_Flags();
			// vr_et_w = VR_ET_SwordAt(VR_ET_Chest(vr_et_m), 80, TRUE);
			QSETV(OFS_PARM0, qc::VR_ET_Chest(G->vr_et_m));
			F(OFS_PARM1) = 80.0f;
			F(OFS_PARM2) = G->TRUE_;
			QCPP_CALL(305275, 3, qct::VR_ET_SwordAt);
			G->vr_et_w = I(OFS_RETURN);
			// vr_et_flags = 0;
			G->vr_et_flags = 0.0f;
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(VR_ET_Resolved(vr_et_w))
		t4 = qc::VR_ET_Resolved(G->vr_et_w) != 0.0f;
		if (QI(t4))
		{
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w), sprintf("a dagger thrown at a grunt sticks in it (kind %g, how %g, depth %.1f)",
			F(OFS_RETURN) = qc::VR_AxeStick_InMonster(G->vr_et_w);
			// vr_et_w.vr_stick_kind, vr_et_w.vr_stick_embed, vr_et_w.vr_stick_depth));
			t4 = F(OFS_RETURN);
			QBUILTIN(qb::sprintf, QSTR(59825, "a dagger thrown at a grunt sticks in it (kind %g, how %g, de..."), E(G->vr_et_w)->vr_stick_kind, E(G->vr_et_w)->vr_stick_embed, E(G->vr_et_w)->vr_stick_depth);
			qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
			// VR_Test_Check(vr_et_m.health < vr_dg_hp, sprintf("the throw hurt it (%g damage)", vr_dg_hp - vr_et_m.health));
			t4 = E(G->vr_et_m)->health < G->vr_dg_hp;
			QBUILTIN(qb::sprintf, QSTR(59826, "the throw hurt it (%g damage)"), G->vr_dg_hp - E(G->vr_et_m)->health);
			qc::VR_Test_Check(t4, QI(F(OFS_RETURN)));
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_et_case == 5 && VR_FlatPlay(p))
	if (G->vr_et_case == 5.0f && qc::VR_FlatPlay(p))
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// setorigin(p, vr_eh_home);
			QBUILTIN(qb::setorigin, p, G->vr_eh_home);
			// p.velocity = '0 0 0';
			QSETV3(p, fld::velocity, 305319, glm::vec3(0.0f, 0.0f, 0.0f));
			// VR_EH_Give(WID_SWORD, VR_DG_Flags());
			F(OFS_RETURN) = qc::VR_DG_Flags();
			qc::VR_EH_Give(13.0f, F(OFS_RETURN));
			// vr_et_m = VR_ET_Grunt(34);
			G->vr_et_m = qc::VR_ET_Grunt(34.0f);
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 1 && t > 0.3)
		if ((G->vr_et_s == 1.0f) && (t > 0.300000012f))
		{
			// float k = VR_ADMelee_Kind(VRGetEntWeaponFlags(p, h));
			k = qc::VR_ADMelee_Kind((E(p)->weaponflags * (h != G->cVR_OffHand)) + (E(p)->weaponflags2 * (h == G->cVR_OffHand)));
			// VR_Test_Check(VRGetEntWeapon(p, h) == WID_SWORD && k == VR_SWORDKIND_DAGGER, sprintf("flat screen: the dagger held in "
			t20 = ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
			t20 = t20 && (k == G->IID_EMPATHY_SHIELDS_);
			// "the main hand (holds %g, kind %g)", VRGetEntWeapon(p, h), k));
			QBUILTIN(qb::sprintf, QSTR(59827, "flat screen: the dagger held in the main hand (holds %g, kin..."), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)), k);
			qc::VR_Test_Check(t20, QI(F(OFS_RETURN)));
			// vr_dg_hp = vr_et_m.health;
			G->vr_dg_hp = E(G->vr_et_m)->health;
			// localcmd("vr_flat_punch main\n");
			QBUILTIN(qb::localcmd, QSTR(59491, "vr_flat_punch main\n"));
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 2 && (vr_et_m.health < vr_dg_hp || t > 2.5))
		t20 = G->vr_et_s == 2.0f;
		if (QI(t20))
		{
			t25 = (E(G->vr_et_m)->health < G->vr_dg_hp) || (t > 2.5f);
		}
		if (t20 && t25)
		{
			// VR_Test_Check(vr_et_m.health < vr_dg_hp, sprintf("flat screen: its swing hurts a grunt ahead (%g damage)",
			t20 = E(G->vr_et_m)->health < G->vr_dg_hp;
			// vr_dg_hp - vr_et_m.health));
			QBUILTIN(qb::sprintf, QSTR(59828, "flat screen: its swing hurts a grunt ahead (%g damage)"), G->vr_dg_hp - E(G->vr_et_m)->health);
			qc::VR_Test_Check(t20, QI(F(OFS_RETURN)));
			// VR_Test_Check(VRGetEntWeapon(p, h) == WID_SWORD, sprintf("the dagger still in the hand (holds %g)", VRGetEntWeapon(p, h)));
			t28 = ((E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
			QBUILTIN(qb::sprintf, QSTR(59829, "the dagger still in the hand (holds %g)"), (E(p)->weapon * (h != G->cVR_OffHand)) + (E(p)->weapon2 * (h == G->cVR_OffHand)));
			qc::VR_Test_Check(t28, QI(F(OFS_RETURN)));
			// VR_ET_NextCase();
			qc::VR_ET_NextCase();
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if((vr_et_case == 6 || vr_et_case == 7) && !VR_FlatPlay(p))
	t33 = G->vr_et_case == 7.0f;
	t28 = (G->vr_et_case == 6.0f) || t33;
	if (QI(t28))
	{
		t33 = !qc::VR_FlatPlay(p);
	}
	if (t28 && t33)
	{
		// float dag = vr_et_case == 6;
		dag = G->vr_et_case == 6.0f;
		// float want = cvar_hget(cvarh_vr_embed_skewer_depth) * (dag ? 0.5 : 1);
		t33 = qbi::cvar_hget(G->cvarh_vr_embed_skewer_depth);
		if (dag != 0.0f)
		{
			ternary_77498 = 0.5f;
		}
		else
		{
			ternary_77498 = 1.0f;
		}
		want = t33 * ternary_77498;
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// setorigin(p, vr_eh_home);
			QBUILTIN(qb::setorigin, p, G->vr_eh_home);
			// p.velocity = '0 0 0';
			QSETV3(p, fld::velocity, 305439, glm::vec3(0.0f, 0.0f, 0.0f));
			// cvar_set("vr_embed", "1");
			QBUILTIN(qb::cvar_set, QSTR(51984, "vr_embed"), QSTR(54846, "1"));
			// cvar_set("vr_embed_skewer_most", "3");
			QBUILTIN(qb::cvar_set, QSTR(52072, "vr_embed_skewer_most"), QSTR(54883, "3"));
			// localcmd("+grabmain\n");
			QBUILTIN(qb::localcmd, QSTR(59138, "+grabmain\n"));
			// VR_ET_To(10);
			qc::VR_ET_To(10.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 10 && VR_HandGrabUtil_IsHandGrabbing(p, h))
		t28 = G->vr_et_s == 10.0f;
		if (QI(t28))
		{
			t33 = E(p)->vrbits0;
			t45 = ((!(!(float)((int)t33 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand));
		}
		if (t28 && t45)
		{
			// VR_EH_Give(WID_SWORD, dag ? VR_DG_Flags() : 0);
			if (dag != 0.0f)
			{
				t28 = qc::VR_DG_Flags();
				ternary_77499 = t28;
			}
			else
			{
				ternary_77499 = 0.0f;
			}
			qc::VR_EH_Give(13.0f, ternary_77499);
			// VR_Blow(h).mh_far = '0 0 0';
			I(OFS_RETURN) = qc::VR_Blow(h);
			QSETV3(I(OFS_RETURN), fld::mh_far, 305481, glm::vec3(0.0f, 0.0f, 0.0f));
			// VR_ET_To(1);
			qc::VR_ET_To(1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 1 && VR_Blow(h).mh_far != '0 0 0')
		t28 = G->vr_et_s == 1.0f;
		if (QI(t28))
		{
			v0 = E(qc::VR_Blow(h))->mh_far;
			t33 = qvne(v0, glm::vec3(0.0f, 0.0f, 0.0f));
		}
		if (t28 && t33)
		{
			// makevectors(p.v_angle);
			QBUILTIN(qb::makevectors, E(p)->v_angle);
			// vr_ets_g[0] = VR_ETS_Head(p, VR_ETS_OnLine(0));
			QSETV(OFS_RETURN, qc::VR_ETS_OnLine(0.0f));
			G->vr_ets_g[0] = qc::VR_ETS_Head(p, QV(OFS_RETURN));
			// vr_ets_g[1] = VR_ETS_Gib(p, VR_ETS_OnLine(0));
			QSETV(OFS_RETURN, qc::VR_ETS_OnLine(0.0f));
			G->vr_ets_g[1] = qc::VR_ETS_Gib(p, QV(OFS_RETURN));
			// vr_ets_g[1].vr_prop_mass = 12.4; // (a soldier's leg)
			QSETF(G->vr_ets_g[1], fld::vr_prop_mass, 305508, 12.3999996f);
			// vr_ets_g[2] = VR_ETS_Gib(p, VR_ETS_OnLine(0));
			QSETV(OFS_RETURN, qc::VR_ETS_OnLine(0.0f));
			G->vr_ets_g[2] = qc::VR_ETS_Gib(p, QV(OFS_RETURN));
			// VR_ET_To(2);
			qc::VR_ET_To(2.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 2 && vr_ets_g[0].takedamage && vr_ets_g[1].takedamage && vr_ets_g[2].takedamage)
		t28 = (G->vr_et_s == 2.0f) && E(G->vr_ets_g[0])->takedamage;
		t28 = t28 && E(G->vr_ets_g[1])->takedamage;
		if (t28 && E(G->vr_ets_g[2])->takedamage)
		{
			// entity g = vr_ets_g[0];
			g_ = G->vr_ets_g[0];
			// VR_ETS_PutOn(g, 0);
			qc::VR_ETS_PutOn(g_, 0.0f);
			// VR_ETS_Blow(p, g, VR_MKIND_STAB, 6);
			qc::VR_ETS_Blow(p, g_, G->TRUE_, 6.0f);
			// float len = VR_Skewer_Line(g);
			len = qc::VR_Skewer_Line(g_);
			// float back = VR_Skewer_Back(g, len);
			back = qc::VR_Skewer_Back(g_, len);
			// VR_Test_Check(g.vr_skewer_p == p, sprintf("%s: a head skewered", dag ? "dagger" : "sword"));
			t28 = E(g_)->vr_skewer_p == p;
			if (dag != 0.0f)
			{
				ternary_77503 = QSTR(59818, "dagger");
			}
			else
			{
				ternary_77503 = QSTR(59831, "sword");
			}
			QBUILTIN(qb::sprintf, QSTR(59830, "%s: a head skewered"), ternary_77503);
			qc::VR_Test_Check(t28, QI(F(OFS_RETURN)));
			// VR_Test_Check(fabs(back - want) < 0.5, sprintf("%s: the head's middle %.1f from the tip (wanted %.1f); %.1f from the hilt end of the blade's line (%.1f long)",
			t28 = qbi::fabs(back - want) < 0.5f;
			// dag ? "dagger" : "sword", back, want, len - back, len));
			if (dag != 0.0f)
			{
				ternary_77504 = QSTR(59818, "dagger");
			}
			else
			{
				ternary_77504 = QSTR(59831, "sword");
			}
			QBUILTIN(qb::sprintf, QSTR(59832, "%s: the head's middle %.1f from the tip (wanted %.1f); %.1f ..."), ternary_77504, back, want, len - back, len);
			qc::VR_Test_Check(t28, QI(F(OFS_RETURN)));
			// VR_Test_Check(len - back > len * 0.5, sprintf("well short of the hilt: %.0f%% of the line from it", 100 * (len - back) / len));
			t28 = (len - back) > (len * 0.5f);
			QBUILTIN(qb::sprintf, QSTR(59833, "well short of the hilt: %.0f%% of the line from it"), (100.0f * (len - back)) / len);
			qc::VR_Test_Check(t28, QI(F(OFS_RETURN)));
			// g = vr_ets_g[1];
			g_ = G->vr_ets_g[1];
			// VR_ETS_PutOn(g, 0);
			qc::VR_ETS_PutOn(g_, 0.0f);
			// VR_ETS_Blow(p, g, VR_MKIND_STAB, 6);
			qc::VR_ETS_Blow(p, g_, G->TRUE_, 6.0f);
			// if(dag)
			if (dag != 0.0f)
			{
				// VR_Test_Check(g.vr_skewer_p == world, "a second gib is not taken (blade full: one at most)");
				qc::VR_Test_Check(float(E(g_)->vr_skewer_p == G->world), QSTR(59834, "a second gib is not taken (blade full: one at most)"));
				// else
				// VR_Test_Check(g.vr_skewer_p == p, "a second gib is taken, as before");
			}
			else
			{
				qc::VR_Test_Check(float(E(g_)->vr_skewer_p == p), QSTR(59835, "a second gib is taken, as before"));
				// VR_ET_To(3);
			}
			qc::VR_ET_To(3.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// else if(vr_et_s == 3)
		if (G->vr_et_s == 3.0f)
		{
			// if(vr_ets_g[0].vr_skewer_p == p)
			if (E(G->vr_ets_g[0])->vr_skewer_p == p)
			{
				// remove(vr_ets_g[0]);
				QBUILTIN(qb::remove, G->vr_ets_g[0]);
			}
			// entity g = vr_ets_g[2];
			g__77505 = G->vr_ets_g[2];
			// if(dag && vr_ets_g[1].vr_skewer_p == p)
			t28 = dag != 0.0f;
			if (QI(t28))
			{
				t28 = E(G->vr_ets_g[1])->vr_skewer_p == p;
			}
			if (dag && t28)
			{
				// remove(vr_ets_g[1]);
				QBUILTIN(qb::remove, G->vr_ets_g[1]);
			}
			// if(!dag)
			if (!QI(dag))
			{
				// g = vr_ets_g[1]; // (the sword: the limb that is on it)
				g__77505 = G->vr_ets_g[1];
			}
			// if(g.vr_skewer_p != p)
			if (E(g__77505)->vr_skewer_p != p)
			{
				// VR_ETS_PutOn(g, 0);
				qc::VR_ETS_PutOn(g__77505, 0.0f);
				// g.vr_prop_mass = 12.4;
				QSETF(g__77505, fld::vr_prop_mass, 305634, 12.3999996f);
				// VR_ETS_Blow(p, g, VR_MKIND_STAB, 6);
				qc::VR_ETS_Blow(p, g__77505, G->TRUE_, 6.0f);
			}
			// float len2 = VR_Skewer_Line(g);
			len2 = qc::VR_Skewer_Line(g__77505);
			// float back2 = VR_Skewer_Back(g, len2);
			back2 = qc::VR_Skewer_Back(g__77505, len2);
			// VR_Test_Check(g.vr_skewer_p == p, sprintf("%s: a limb skewered", dag ? "dagger" : "sword"));
			t28 = E(g__77505)->vr_skewer_p == p;
			if (dag != 0.0f)
			{
				ternary_77508 = QSTR(59818, "dagger");
			}
			else
			{
				ternary_77508 = QSTR(59831, "sword");
			}
			QBUILTIN(qb::sprintf, QSTR(59836, "%s: a limb skewered"), ternary_77508);
			qc::VR_Test_Check(t28, QI(F(OFS_RETURN)));
			// float shift = dag ? 0 : cvar_hget(cvarh_vr_embed_skewer_gap) * g.vr_skewer_slot;
			if (dag != 0.0f)
			{
				ternary_77510 = 0.0f;
			}
			else
			{
				ternary_77510 = qbi::cvar_hget(G->cvarh_vr_embed_skewer_gap) * E(g__77505)->vr_skewer_slot;
			}
			shift = ternary_77510;
			// VR_Test_Check(fabs(back2 - (want + shift)) < 0.5, sprintf("%s: the limb's middle %.1f from the tip (wanted %.1f); %.1f from the hilt end (%.1f long)",
			t28 = qbi::fabs(back2 - (want + shift)) < 0.5f;
			// dag ? "dagger" : "sword", back2, want + shift, len2 - back2, len2));
			if (dag != 0.0f)
			{
				ternary_77511 = QSTR(59818, "dagger");
			}
			else
			{
				ternary_77511 = QSTR(59831, "sword");
			}
			QBUILTIN(qb::sprintf, QSTR(59837, "%s: the limb's middle %.1f from the tip (wanted %.1f); %.1f ..."), ternary_77511, back2, want + shift, len2 - back2, len2);
			qc::VR_Test_Check(t28, QI(F(OFS_RETURN)));
			// VR_EH_NextCase();
			qc::VR_EH_NextCase();
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_et_case == 5 && !VR_FlatPlay(p))
	if (G->vr_et_case == 5.0f && !qc::VR_FlatPlay(p))
	{
		// VR_ET_NextCase();
		qc::VR_ET_NextCase();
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
void VR_DG_Flags ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_DG_Flags ();
}
void VR_DG_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_DG_Begin ();
	QCPP_DONEG();
}
void VR_DG_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_DG_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
