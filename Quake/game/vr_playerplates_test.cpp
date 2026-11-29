// vr_playerplates_test.cpp -- the game code of QuakeC's vr_playerplates_test.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int armortype = 81;
constexpr int armorvalue = 82;
constexpr int classname = 28;
constexpr int health = 48;
constexpr int velocity = 16;
constexpr int model = 29;
constexpr int flags = 76;
constexpr int invincible_finished = 477;
constexpr int skin = 31;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int angles = 19;
constexpr int angles_y = 20;
constexpr int ideal_yaw = 85;
constexpr int vr_pp_type = 547;
} // namespace fld
namespace qb
{
constexpr int ragdollbone = 176;
constexpr int find = 17;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int sprintf = 65;
constexpr int makevectors = 2;
constexpr int cvar_set = 49;
constexpr int ftos = 23;
constexpr int localcmdfirst = 40;
constexpr int localcmd = 39;
constexpr int dprint = 22;
constexpr int bprint = 21;
constexpr int limbmodel = 185;
constexpr int precache_model = 19;
constexpr int setmodel = 4;
} // namespace qb
} // namespace

namespace qc
{

// vr_playerplates_test.qc:30
void VR_PPT_To (float s, float frames)
{
	QCPP_ENTERF(4199, 4);
	// vr_ppt_s = s;
	G->vr_ppt_s = s;
	// vr_ppt_wait = frames;
	G->vr_ppt_wait = frames;
	// vr_ppt_t0 = time;
	G->vr_ppt_t0 = G->time;
	// };
	QCPP_LEAVE(); return;
}

// vr_playerplates_test.qc:37
float VR_PPT_Client (int p, float what)
{
	QCPP_ENTERF(4200, 5);
	// return ragdollbone(p, [what, 0, 0], QVR_ARMOR_CLIENT);
	return QRET(QBUILTINF(qb::ragdollbone, p, glm::vec3(1.0f, 0.0f, 0.0f) * what, G->QVR_ARMOR_CLIENT_));
}

// vr_playerplates_test.qc:43
void VR_PPT_Set (int p, float tier, float value)
{
	QCPP_ENTERF(4201, 2);
	float ternary, ternary_77486, ternary_77487, ternary_77488, ternary_77489;
	// p.armortype = tier == 3 ? 0.8 : tier == 2 ? 0.6 : tier == 1 ? 0.3 : 0;
	if (tier == 3.0f)
	{
		ternary = 0.800000012f;
	}
	else
	{
		if (tier == 2.0f)
		{
			ternary_77486 = 0.600000024f;
		}
		else
		{
			if (tier == 1.0f)
			{
				ternary_77487 = 0.300000012f;
			}
			else
			{
				ternary_77487 = 0.0f;
			}
			ternary_77486 = ternary_77487;
		}
		ternary = ternary_77486;
	}
	QSETF(p, fld::armortype, 296869, ternary);
	// p.armorvalue = value;
	QSETF(p, fld::armorvalue, 296871, value);
	// VR_ItemUtil_EntDelItem(p, IID_ARMOR1);
	qc::VR_ItemUtil_EntDelItem(p, G->TRUE_);
	// VR_ItemUtil_EntDelItem(p, IID_ARMOR2);
	qc::VR_ItemUtil_EntDelItem(p, G->VR_ATT_DAGGER_);
	// VR_ItemUtil_EntDelItem(p, IID_ARMOR3);
	qc::VR_ItemUtil_EntDelItem(p, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if(tier > 0)
	if (tier > 0.0f)
	{
		// VR_ItemUtil_EntAddItem(p, tier == 3 ? IID_ARMOR3 : tier == 2 ? IID_ARMOR2 : IID_ARMOR1);
		if (tier == 3.0f)
		{
			ternary_77488 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		else
		{
			if (tier == 2.0f)
			{
				ternary_77489 = G->VR_ATT_DAGGER_;
			}
			else
			{
				ternary_77489 = G->TRUE_;
			}
			ternary_77488 = ternary_77489;
		}
		qc::VR_ItemUtil_EntAddItem(p, ternary_77488);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_playerplates_test.qc:56
void VR_PPT_CleanDebris ()
{
	QCPP_ENTERF(4202, 4);
	int e, next;
	// for(entity e = find(world, classname, "vr_ar_debris"); e; )
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(57972, "vr_ar_debris"));
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// entity next = find(e, classname, "vr_ar_debris");
		next = QBUILTINI(qb::find, e, fld::classname, QSTR(57972, "vr_ar_debris"));
		// remove(e);
		QBUILTIN(qb::remove, e);
		// e = next;
		e = next;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// vr_playerplates_test.qc:67
void VR_PPT_Hit (int p, glm::vec3 at, float dmg)
{
	QCPP_ENTERF(4203, 1);
	int inf;
	// entity inf = spawn();
	inf = QBUILTINI(qb::spawn);
	// inf.classname = "vr_ppt_inflictor";
	QSETI(inf, fld::classname, 296916, QSTR(59517, "vr_ppt_inflictor"));
	// setorigin(inf, at);
	QBUILTIN(qb::setorigin, inf, at);
	// p.health = 10000;
	QSETF(p, fld::health, 296921, 10000.0f);
	// T_Damage(p, inf, world, dmg);
	qc::T_Damage(p, inf, G->world, dmg);
	// p.velocity = '0 0 0';
	QSETV3(p, fld::velocity, 296928, glm::vec3(0.0f, 0.0f, 0.0f));
	// remove(inf);
	QBUILTIN(qb::remove, inf);
	// };
	QCPP_LEAVE(); return;
}

// vr_playerplates_test.qc:79
void VR_PPT_Counts (int p)
{
	QCPP_ENTERF(4204, 1);
	float t1 = F(84815); // (read before written on a path: the VM's slot)
	float tier, most, ok, last, v, n, same, pct, c1, c2, c3, t0;
	// for(float tier = 1; tier <= 3; tier++)
	tier = 1.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(tier <= 3.0f)) break;
		// float most = 50 + 50 * tier;
		most = 50.0f + (50.0f * tier);
		// VR_PPT_Set(p, tier, most);
		qc::VR_PPT_Set(p, tier, most);
		// VR_PP_Frame(p);
		qc::VR_PP_Frame(p);
		// VR_Test_Check(p.vr_pp_mask == 1023 && p.vr_pp_type == tier, sprintf("tier %g at %g: every piece (mask %g, colour %g)", tier, most, p.vr_pp_mask, p.vr_pp_type));
		t0 = E(p)->vr_pp_mask == 1023.0f;
		if (QI(t0))
		{
			t1 = E(p)->vr_pp_type == tier;
		}
		t0 = t0 && t1;
		QBUILTIN(qb::sprintf, QSTR(59518, "tier %g at %g: every piece (mask %g, colour %g)"), tier, most, E(p)->vr_pp_mask, E(p)->vr_pp_type);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_PPT_Set(p, tier, most * 0.5);
		qc::VR_PPT_Set(p, tier, most * 0.5f);
		// VR_PP_Frame(p);
		qc::VR_PP_Frame(p);
		// VR_Test_Check(VR_PP_CountOf(p.vr_pp_mask) == 5, sprintf("tier %g at half: 5 pieces (%g)", tier, VR_PP_CountOf(p.vr_pp_mask)));
		t0 = qc::VR_PP_CountOf(E(p)->vr_pp_mask) == 5.0f;
		F(OFS_RETURN) = qc::VR_PP_CountOf(E(p)->vr_pp_mask);
		QBUILTIN(qb::sprintf, QSTR(59519, "tier %g at half: 5 pieces (%g)"), tier, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check((p.vr_pp_mask & 1) != 0, sprintf("tier %g at half: the cuirass on", tier));
		t0 = (float)((int)E(p)->vr_pp_mask & (int)1.0f) != 0.0f;
		QBUILTIN(qb::sprintf, QSTR(59520, "tier %g at half: the cuirass on"), tier);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// float ok = TRUE;
		ok = G->TRUE_;
		// float last = 11;
		last = 11.0f;
		// for(float v = most; v >= 1; v--)
		v = most;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(v >= 1.0f)) break;
			// VR_PPT_Set(p, tier, v);
			qc::VR_PPT_Set(p, tier, v);
			// VR_PP_Frame(p);
			qc::VR_PP_Frame(p);
			// float n = VR_PP_CountOf(p.vr_pp_mask);
			n = qc::VR_PP_CountOf(E(p)->vr_pp_mask);
			// if(n != VR_PP_Count(tier, v) || !(p.vr_pp_mask & 1) || n > last)
			t0 = n != qc::VR_PP_Count(tier, v) || !(float)((int)E(p)->vr_pp_mask & (int)1.0f);
			t1 = n > last;
			if (t0 || t1)
			{
				// ok = FALSE;
				ok = G->cVR_OffHand;
			}
			// last = n;
			last = n;
			// }
			v = v + -1.0f;
		}
		// VR_Test_Check(ok, sprintf("tier %g: the count follows the armour down, the cuirass stays", tier));
		QBUILTIN(qb::sprintf, QSTR(59521, "tier %g: the count follows the armour down, the cuirass stay..."), tier);
		qc::VR_Test_Check(ok, QI(F(OFS_RETURN)));
		// VR_PPT_Set(p, tier, 1);
		qc::VR_PPT_Set(p, tier, 1.0f);
		// VR_PP_Frame(p);
		qc::VR_PP_Frame(p);
		// VR_Test_Check(p.vr_pp_mask == 1, sprintf("tier %g at 1: the torso only (mask %g)", tier, p.vr_pp_mask));
		t0 = E(p)->vr_pp_mask == 1.0f;
		QBUILTIN(qb::sprintf, QSTR(59522, "tier %g at 1: the torso only (mask %g)"), tier, E(p)->vr_pp_mask);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_PPT_Set(p, 0, 0);
		qc::VR_PPT_Set(p, 0.0f, 0.0f);
		// VR_PP_Frame(p);
		qc::VR_PP_Frame(p);
		// VR_Test_Check(p.vr_pp_mask == 0 && p.vr_pp_type == 0, sprintf("tier %g at 0: none (mask %g)", tier, p.vr_pp_mask));
		t0 = E(p)->vr_pp_mask == 0.0f;
		if (QI(t0))
		{
			t1 = E(p)->vr_pp_type == 0.0f;
		}
		t0 = t0 && t1;
		QBUILTIN(qb::sprintf, QSTR(59523, "tier %g at 0: none (mask %g)"), tier, E(p)->vr_pp_mask);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// }
		tier = tier + 1.0f;
	}
	// float same = TRUE;
	same = G->TRUE_;
	// for(float pct = 0.05; pct < 1.01; pct = pct + 0.05)
	pct = 0.0500000007f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(pct < 1.00999999f)) break;
		// float c1 = VR_PP_Count(1, 100 * pct);
		c1 = qc::VR_PP_Count(1.0f, 100.0f * pct);
		// float c2 = VR_PP_Count(2, 150 * pct);
		c2 = qc::VR_PP_Count(2.0f, 150.0f * pct);
		// float c3 = VR_PP_Count(3, 200 * pct);
		c3 = qc::VR_PP_Count(3.0f, 200.0f * pct);
		// if(c1 != c2 || c2 != c3)
		if ((c1 != c2) || (c2 != c3))
		{
			// same = FALSE;
			same = G->cVR_OffHand;
		}
		// }
		pct = pct + 0.0500000007f;
	}
	// VR_Test_Check(same, "a damaged red, yellow and green lose pieces at the same pace");
	qc::VR_Test_Check(same, QSTR(59525, "a damaged red, yellow and green lose pieces at the same pace"));
	// VR_PPT_CleanDebris();
	qc::VR_PPT_CleanDebris();
	// };
	QCPP_LEAVE(); return;
}

// vr_playerplates_test.qc:129
void VR_PPT_Hits (int p)
{
	QCPP_ENTERF(4205, 3);
	float t1 = F(77501); // (read before written on a path: the VM's slot)
	float cracks, pulses, made, i, halves, ternary, ternary_77496, split0, sp, ok, t0;
	int d;
	glm::vec3 left, right, v0;
	// makevectors([0, p.angles_y, 0]);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
	// vector left = p.origin + v_up * 8 - v_right * 400;
	v0 = E(p)->origin + (G->v_up * 8.0f);
	left = v0 - (G->v_right * 400.0f);
	// vector right = p.origin + v_up * 8 + v_right * 400;
	v0 = E(p)->origin + (G->v_up * 8.0f);
	right = v0 + (G->v_right * 400.0f);
	// float cracks = vr_pp_cracks;
	cracks = G->vr_pp_cracks;
	// float pulses = vr_pp_pulses;
	pulses = G->vr_pp_pulses;
	// float made = vr_ar_debris_made;
	made = G->vr_ar_debris_made;
	// VR_PPT_Set(p, 1, 100);
	qc::VR_PPT_Set(p, 1.0f, 100.0f);
	// VR_PP_Frame(p);
	qc::VR_PP_Frame(p);
	// VR_PPT_Hit(p, left, 30);
	qc::VR_PPT_Hit(p, left, 30.0f);
	// VR_PP_Frame(p);
	qc::VR_PP_Frame(p);
	// float i = vr_pp_last_pop;
	i = G->vr_pp_last_pop;
	// VR_Test_Check(VR_PP_CountOf(p.vr_pp_mask) == 9 && (i == 2 || i == 4 || i == 6 || i == 8), sprintf("a hit from the left: one piece, on the left (piece %g, armour
	t0 = qc::VR_PP_CountOf(E(p)->vr_pp_mask) == 9.0f;
	if (QI(t0))
	{
		t1 = (i == 2.0f) || (i == 4.0f);
		t1 = t1 || (i == 6.0f);
		t1 = t1 || (i == 8.0f);
	}
	t0 = t0 && t1;
	QBUILTIN(qb::sprintf, QSTR(59526, "a hit from the left: one piece, on the left (piece %g, armou..."), i, E(p)->armorvalue);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(vr_pp_cracks == cracks + 1, "... its crack");
	qc::VR_Test_Check(float(G->vr_pp_cracks == (cracks + 1.0f)), QSTR(59527, "... its crack"));
	// VR_Test_Check(vr_pp_pulses > pulses, "... a pulse in the hands");
	qc::VR_Test_Check(float(G->vr_pp_pulses > pulses), QSTR(59528, "... a pulse in the hands"));
	// float halves = cvar_hget(cvarh_vr_agarmor_split) ? 2 : 1;
	t0 = qbi::cvar_hget(G->cvarh_vr_agarmor_split) != 0.0f;
	if (QI(t0))
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	halves = ternary;
	// VR_Test_Check(vr_ar_debris_made == made + halves, sprintf("... its debris (%g, %g)", vr_ar_debris_made - made, halves));
	t0 = G->vr_ar_debris_made == (made + halves);
	t1 = G->vr_ar_debris_made - made;
	QBUILTIN(qb::sprintf, QSTR(59529, "... its debris (%g, %g)"), t1, halves);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// entity d = find(world, classname, "vr_ar_debris");
	d = QBUILTINI(qb::find, G->world, fld::classname, QSTR(57972, "vr_ar_debris"));
	// VR_Test_Check(d != world && vlen(d.origin - p.origin) < 80, sprintf("... where it was (%g from you)", d != world ? vlen(d.origin - p.origin) : -1));
	t0 = d != G->world && qbi::vlen(E(d)->origin - E(p)->origin) < 80.0f;
	t1 = d != G->world;
	if (QI(t1))
	{
		t1 = qbi::vlen(E(d)->origin - E(p)->origin);
		ternary_77496 = t1;
	}
	else
	{
		ternary_77496 = -1.0f;
	}
	QBUILTIN(qb::sprintf, QSTR(59530, "... where it was (%g from you)"), ternary_77496);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// float split0 = cvar_hget(cvarh_vr_agarmor_split);
	split0 = qbi::cvar_hget(G->cvarh_vr_agarmor_split);
	// cvar_set("vr_agarmor_split", "1");
	QBUILTIN(qb::cvar_set, QSTR(51202, "vr_agarmor_split"), QSTR(54846, "1"));
	// VR_PPT_Set(p, 2, 150);
	qc::VR_PPT_Set(p, 2.0f, 150.0f);
	// VR_PP_Frame(p);
	qc::VR_PP_Frame(p);
	// VR_PPT_CleanDebris(); // (the hit's above: its piece's halves)
	qc::VR_PPT_CleanDebris();
	// for(float sp = 0; sp < VR_AR_PIECES; sp++)
	sp = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(sp < G->MOVETYPE_BOUNCE_)) break;
		// if(sp != VR_AR_HELMET && (p.vr_pp_mask & VR_AgArmor_Bit(sp)))
		t0 = sp != G->TRUE_;
		if (QI(t0))
		{
			t1 = E(p)->vr_pp_mask;
			t1 = (float)((int)t1 & (int)qc::VR_AgArmor_Bit(sp));
		}
		if (t0 && t1)
		{
			// VR_PP_Shed(p, sp, 2, FALSE);
			qc::VR_PP_Shed(p, sp, 2.0f, G->cVR_OffHand);
			// VR_ART_SplitCheckBy(VR_Test_Check, "your plates", "progs/vrbody.mdl", sp);
			qc::VR_ART_SplitCheckBy(G->VR_Test_Check, QSTR(59531, "your plates"), QSTR(57949, "progs/vrbody.mdl"), sp);
		}
		// }
		sp = sp + 1.0f;
	}
	// cvar_set("vr_agarmor_split", "0");
	QBUILTIN(qb::cvar_set, QSTR(51202, "vr_agarmor_split"), QSTR(53518, "0"));
	// VR_PPT_Set(p, 2, 150);
	qc::VR_PPT_Set(p, 2.0f, 150.0f);
	// VR_PP_Frame(p);
	qc::VR_PP_Frame(p);
	// VR_PP_Shed(p, 0, 2, FALSE);
	qc::VR_PP_Shed(p, 0.0f, 2.0f, G->cVR_OffHand);
	// VR_ART_SplitCheckBy(VR_Test_Check, "your plates, vr_agarmor_split 0", "progs/vrbody.mdl", 0);
	qc::VR_ART_SplitCheckBy(G->VR_Test_Check, QSTR(59532, "your plates, vr_agarmor_split 0"), QSTR(57949, "progs/vrbody.mdl"), 0.0f);
	// cvar_set("vr_agarmor_split", ftos(split0));
	QBUILTIN(qb::ftos, split0);
	QBUILTIN(qb::cvar_set, QSTR(51202, "vr_agarmor_split"), F(OFS_RETURN));
	// VR_PPT_Set(p, 1, 100);
	qc::VR_PPT_Set(p, 1.0f, 100.0f);
	// VR_PP_Frame(p);
	qc::VR_PP_Frame(p);
	// VR_PPT_Hit(p, right, 30);
	qc::VR_PPT_Hit(p, right, 30.0f);
	// VR_PP_Frame(p);
	qc::VR_PP_Frame(p);
	// i = vr_pp_last_pop;
	i = G->vr_pp_last_pop;
	// VR_Test_Check(VR_PP_CountOf(p.vr_pp_mask) == 9 && (i == 3 || i == 5 || i == 7 || i == 9), sprintf("a hit from the right: one piece, on the right (piece %g)", i)
	t0 = qc::VR_PP_CountOf(E(p)->vr_pp_mask) == 9.0f;
	if (QI(t0))
	{
		t1 = (i == 3.0f) || (i == 5.0f);
		t1 = t1 || (i == 7.0f);
		t1 = t1 || (i == 9.0f);
	}
	t0 = t0 && t1;
	QBUILTIN(qb::sprintf, QSTR(59533, "a hit from the right: one piece, on the right (piece %g)"), i);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_PPT_Set(p, 1, 100);
	qc::VR_PPT_Set(p, 1.0f, 100.0f);
	// VR_PP_Frame(p);
	qc::VR_PP_Frame(p);
	// VR_PPT_CleanDebris();
	qc::VR_PPT_CleanDebris();
	// made = vr_ar_debris_made;
	made = G->vr_ar_debris_made;
	// VR_PPT_Hit(p, p.origin + '0 0 400', 30);
	qc::VR_PPT_Hit(p, E(p)->origin + glm::vec3(0.0f, 0.0f, 400.0f), 30.0f);
	// VR_PP_Frame(p);
	qc::VR_PP_Frame(p);
	// VR_Test_Check(vr_pp_last_pop == 1 && vr_ar_debris_made == made, sprintf("a hit from above: the helmet, no debris round your eyes (piece %g, debris %g)", vr_pp_l
	t0 = (G->vr_pp_last_pop == 1.0f) && (G->vr_ar_debris_made == made);
	t1 = G->vr_ar_debris_made - made;
	QBUILTIN(qb::sprintf, QSTR(59534, "a hit from above: the helmet, no debris round your eyes (pie..."), G->vr_pp_last_pop, t1);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_PPT_Set(p, 1, 100);
	qc::VR_PPT_Set(p, 1.0f, 100.0f);
	// VR_PP_Frame(p);
	qc::VR_PP_Frame(p);
	// float ok = TRUE;
	ok = G->TRUE_;
	// while(p.armorvalue > 0)
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(E(p)->armorvalue > 0.0f)) break;
		// VR_PPT_Hit(p, left, 20);
		qc::VR_PPT_Hit(p, left, 20.0f);
		// VR_PP_Frame(p);
		qc::VR_PP_Frame(p);
		// if(p.armorvalue > 0 && !(p.vr_pp_mask & 1))
		t0 = E(p)->armorvalue > 0.0f;
		if (QI(t0))
		{
			t1 = !(float)((int)E(p)->vr_pp_mask & (int)1.0f);
		}
		if (!(t0 && t1)) continue;
		// ok = FALSE;
		ok = G->cVR_OffHand;
	}
	// }
	// VR_Test_Check(ok, "hit down to nothing: the cuirass on while any armour's left");
	qc::VR_Test_Check(ok, QSTR(59535, "hit down to nothing: the cuirass on while any armour's left"));
	// VR_Test_Check(p.vr_pp_mask == 0 && vr_pp_last_pop == 0, sprintf("... and gone last (mask %g, last piece %g)", p.vr_pp_mask, vr_pp_last_pop));
	t0 = (E(p)->vr_pp_mask == 0.0f) && (G->vr_pp_last_pop == 0.0f);
	QBUILTIN(qb::sprintf, QSTR(59536, "... and gone last (mask %g, last piece %g)"), E(p)->vr_pp_mask, G->vr_pp_last_pop);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_PPT_CleanDebris();
	qc::VR_PPT_CleanDebris();
	// };
	QCPP_LEAVE(); return;
}

// vr_playerplates_test.qc:207
float VR_PPT_Absorb (int p, float on)
{
	QCPP_ENTERF(4206, 2);
	float t1 = F(77504); // (read before written on a path: the VM's slot)
	float sum, bad, tier, frac, ternary_77489, ternary_77490, value, k, dmg, ternary_77494, ternary_77495, ternary_77496, ternary_77497, ternary_77498, ternary_77499, ternary_77500, save, ternary_77502, t0, t2;
	int ternary;
	// cvar_set("vr_player_plates", on ? "1" : "0");
	if (on != 0.0f)
	{
		ternary = QSTR(54846, "1");
	}
	else
	{
		ternary = QSTR(53518, "0");
	}
	QBUILTIN(qb::cvar_set, QSTR(52786, "vr_player_plates"), ternary);
	// float sum = 0;
	sum = 0.0f;
	// float bad = 0;
	bad = 0.0f;
	// for(float tier = 1; tier <= 3; tier++)
	tier = 1.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(tier <= 3.0f)) break;
		// float frac = tier == 3 ? 0.8 : tier == 2 ? 0.6 : 0.3;
		if (tier == 3.0f)
		{
			ternary_77489 = 0.800000012f;
		}
		else
		{
			if (tier == 2.0f)
			{
				ternary_77490 = 0.600000024f;
			}
			else
			{
				ternary_77490 = 0.300000012f;
			}
			ternary_77489 = ternary_77490;
		}
		frac = ternary_77489;
		// float value = 50 + 50 * tier;
		value = 50.0f + (50.0f * tier);
		// VR_PPT_Set(p, tier, value);
		qc::VR_PPT_Set(p, tier, value);
		// VR_PP_Frame(p);
		qc::VR_PP_Frame(p);
		// for(float k = 0; k < 8; k++)
		k = 0.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(k < 8.0f)) break;
			// float dmg = k == 0 ? 5 : k == 1 ? 17 : k == 2 ? 33 : k == 3 ? 60 : k == 4 ? 120 : k == 5 ? 3 : k == 6 ? 250 : 40;
			if (k == 0.0f)
			{
				ternary_77494 = 5.0f;
			}
			else
			{
				if (k == 1.0f)
				{
					ternary_77495 = 17.0f;
				}
				else
				{
					if (k == 2.0f)
					{
						ternary_77496 = 33.0f;
					}
					else
					{
						if (k == 3.0f)
						{
							ternary_77497 = 60.0f;
						}
						else
						{
							if (k == 4.0f)
							{
								ternary_77498 = 120.0f;
							}
							else
							{
								if (k == 5.0f)
								{
									ternary_77499 = 3.0f;
								}
								else
								{
									if (k == 6.0f)
									{
										ternary_77500 = 250.0f;
									}
									else
									{
										ternary_77500 = 40.0f;
									}
									ternary_77499 = ternary_77500;
								}
								ternary_77498 = ternary_77499;
							}
							ternary_77497 = ternary_77498;
						}
						ternary_77496 = ternary_77497;
					}
					ternary_77495 = ternary_77496;
				}
				ternary_77494 = ternary_77495;
			}
			dmg = ternary_77494;
			// VR_PPT_Hit(p, p.origin + '300 0 0', dmg);
			qc::VR_PPT_Hit(p, E(p)->origin + glm::vec3(300.0f, 0.0f, 0.0f), dmg);
			// VR_PP_Frame(p);
			qc::VR_PP_Frame(p);
			// float save = frac > 0 ? ceil(frac * dmg) : 0;
			if (frac > 0.0f)
			{
				t0 = qbi::ceil(frac * dmg);
				ternary_77502 = t0;
			}
			else
			{
				ternary_77502 = 0.0f;
			}
			save = ternary_77502;
			// if(save >= value)
			if (save >= value)
			{
				// save = value;
				save = value;
				// frac = 0;
				frac = 0.0f;
			}
			// value = value - save;
			value = value - save;
			// if(p.armorvalue != value || p.health != 10000 - ceil(dmg - save))
			t0 = E(p)->armorvalue != value;
			if (!QI(t0))
			{
				t1 = E(p)->health;
				t2 = 10000.0f - qbi::ceil(dmg - save);
				t1 = t1 != t2;
			}
			if (t0 || t1)
			{
				// bad = bad + 1;
				bad = bad + 1.0f;
			}
			// sum = sum * 3 % 65536 + p.armorvalue + p.health + p.armortype * 100;
			F(OFS_RETURN) = qc::mod(sum * 3.0f, 65536.0f);
			t0 = (F(OFS_RETURN) + E(p)->armorvalue) + E(p)->health;
			t1 = E(p)->armortype * 100.0f;
			sum = t0 + t1;
			// }
			k = k + 1.0f;
		}
		// }
		tier = tier + 1.0f;
	}
	// vr_ppt_mask = bad;
	G->vr_ppt_mask = bad;
	// return sum;
	return QRET(sum);
}

// vr_playerplates_test.qc:242
void VR_PPT_Pick (int p, float which)
{
	QCPP_ENTERF(4207, 1);
	int it, ternary, ternary_77486, oldself, oldother;
	// entity it = spawn();
	it = QBUILTINI(qb::spawn);
	// it.classname = which == 1 ? ITEM_NAME_ARMOR1 : which == 3 ? ITEM_NAME_ARMORINV : "item_armor_shard";
	if (which == 1.0f)
	{
		ternary = G->ITEM_NAME_ARMOR1_;
	}
	else
	{
		if (which == 3.0f)
		{
			ternary_77486 = G->ITEM_NAME_ARMORINV_;
		}
		else
		{
			ternary_77486 = QSTR(53894, "item_armor_shard");
		}
		ternary = ternary_77486;
	}
	QSETI(it, fld::classname, 297484, ternary);
	// it.model = "pp";
	QSETI(it, fld::model, 297486, QSTR(59540, "pp"));
	// entity oldself = self;
	oldself = G->self;
	// entity oldother = other;
	oldother = G->other;
	// self = it;
	G->self = it;
	// other = p;
	G->other = p;
	// if(which == 2)
	if (which == 2.0f)
	{
		// MG3_armor_shard_touch();
		qc::MG3_armor_shard_touch();
		// else
		// armor_touch();
	}
	else
	{
		qc::armor_touch();
		// self = oldself;
	}
	G->self = oldself;
	// other = oldother;
	G->other = oldother;
	// remove(it);
	QBUILTIN(qb::remove, it);
	// };
	QCPP_LEAVE(); return;
}

// vr_playerplates_test.qc:264
void VR_PPT_Main (int p)
{
	QCPP_ENTERF(4208, 3);
	float t1 = F(77497); // (read before written on a path: the VM's slot)
	float t, coming, want, now, took, expect, ternary, on, badOn, off, badOff, eyes, t0;
	int ternary_77495;
	// float t = time - vr_ppt_t0;
	t = G->time - G->vr_ppt_t0;
	// if(vr_ppt_wait > 0)
	if (G->vr_ppt_wait > 0.0f)
	{
		// vr_ppt_wait = vr_ppt_wait - 1;
		G->vr_ppt_wait = G->vr_ppt_wait - 1.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(t > VR_PPT_GIVEUP)
	if (t > G->MOVETYPE_BOUNCE_)
	{
		// VR_Test_Check(FALSE, sprintf("timed out in state %g", vr_ppt_s));
		QBUILTIN(qb::sprintf, QSTR(58932, "timed out in state %g"), G->vr_ppt_s);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// vr_ppt_s = 100;
		G->vr_ppt_s = 100.0f;
	}
	// if(vr_ppt_s == 0)
	if (G->vr_ppt_s == 0.0f)
	{
		// VR_Test_Check(VR_PPT_Client(p, 17) > 0, sprintf("the plates' model is made on the body (%g bones)", VR_PPT_Client(p, 17)));
		t0 = qc::VR_PPT_Client(p, 17.0f) > 0.0f;
		F(OFS_RETURN) = qc::VR_PPT_Client(p, 17.0f);
		QBUILTIN(qb::sprintf, QSTR(59541, "the plates' model is made on the body (%g bones)"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_PPT_Counts(p);
		qc::VR_PPT_Counts(p);
		// VR_PPT_Hits(p);
		qc::VR_PPT_Hits(p);
		// VR_PPT_Set(p, 2, 75);
		qc::VR_PPT_Set(p, 2.0f, 75.0f);
		// VR_PP_Frame(p);
		qc::VR_PP_Frame(p);
		// vr_ppt_mask = p.vr_pp_mask;
		G->vr_ppt_mask = E(p)->vr_pp_mask;
		// VR_PPT_To(1, 3);
		qc::VR_PPT_To(1.0f, 3.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_s == 1)
	if (G->vr_ppt_s == 1.0f)
	{
		// VR_Test_Check(VR_PPT_Client(p, 0) == 2 && VR_PPT_Client(p, 1) == vr_ppt_mask, sprintf("the client has the word (colour %g, pieces %g)", VR_PPT_Client(p, 0), VR_
		t0 = qc::VR_PPT_Client(p, 0.0f) == 2.0f;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_PPT_Client(p, 1.0f);
			t1 = F(OFS_RETURN) == G->vr_ppt_mask;
		}
		t0 = t0 && t1;
		F(OFS_RETURN) = qc::VR_PPT_Client(p, 0.0f);
		t1 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_PPT_Client(p, 1.0f);
		QBUILTIN(qb::sprintf, QSTR(59542, "the client has the word (colour %g, pieces %g)"), t1, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_PPT_Set(p, 0, 0);
		qc::VR_PPT_Set(p, 0.0f, 0.0f);
		// vr_ppt_case = 1;
		G->vr_ppt_case = 1.0f;
		// VR_PPT_To(10, 3);
		qc::VR_PPT_To(10.0f, 3.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_s == 10)
	if (G->vr_ppt_s == 10.0f)
	{
		// if(vr_ppt_case == 2)
		if (G->vr_ppt_case == 2.0f)
		{
			// VR_PPT_Set(p, 1, 42);
			qc::VR_PPT_Set(p, 1.0f, 42.0f);
			// VR_PPT_To(11, 3 + rint(0.8 * 72)); // (its own morph out of the way)
			t0 = 3.0f + qbi::rint(57.6000023f);
			qc::VR_PPT_To(11.0f, t0);
			// else if(vr_ppt_case == 3)
			goto s297951;
		}
		if (G->vr_ppt_case == 3.0f)
		{
			// VR_PPT_Set(p, 1, 42);
			qc::VR_PPT_Set(p, 1.0f, 42.0f);
			// VR_PPT_To(11, 3);
			qc::VR_PPT_To(11.0f, 3.0f);
			// else
			goto s297951;
		}
		// VR_PPT_To(11, 3);
		qc::VR_PPT_To(11.0f, 3.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_s == 11)
	if (G->vr_ppt_s == 11.0f)
	{
		// vr_ppt_mask = p.vr_pp_mask;
		G->vr_ppt_mask = E(p)->vr_pp_mask;
		// vr_ppt_begun = VR_PPT_Client(p, 14);
		G->vr_ppt_begun = qc::VR_PPT_Client(p, 14.0f);
		// vr_ppt_frames = 0;
		G->vr_ppt_frames = 0.0f;
		// VR_PPT_Pick(p, vr_ppt_case);
		qc::VR_PPT_Pick(p, G->vr_ppt_case);
		// VR_PPT_To(12, 0);
		qc::VR_PPT_To(12.0f, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_s == 12)
	if (G->vr_ppt_s == 12.0f)
	{
		// float coming = VR_PPT_Client(p, 11);
		coming = qc::VR_PPT_Client(p, 11.0f);
		// if(coming)
		if (!(coming != 0.0f)) goto s297951;
		// vr_ppt_start = time;
		G->vr_ppt_start = G->time;
		// vr_ppt_prog0 = VR_PPT_Client(p, 13);
		G->vr_ppt_prog0 = qc::VR_PPT_Client(p, 13.0f);
		// vr_ppt_prog = vr_ppt_prog0;
		G->vr_ppt_prog = G->vr_ppt_prog0;
		// vr_ppt_frames = 1;
		G->vr_ppt_frames = 1.0f;
		// float want = p.vr_pp_mask;
		want = E(p)->vr_pp_mask;
		// if(vr_ppt_case == 1)
		if (G->vr_ppt_case == 1.0f)
		{
			// VR_Test_Check(coming == want && want == 1023 && VR_PPT_Client(p, 10) == 0, sprintf("new armour: every piece morphing in, none popped in (coming %g, settled %g)"
			t1 = want == 1023.0f;
			t0 = (coming == want) && t1;
			if (QI(t0))
			{
				t1 = qc::VR_PPT_Client(p, 10.0f) == 0.0f;
			}
			t0 = t0 && t1;
			F(OFS_RETURN) = qc::VR_PPT_Client(p, 10.0f);
			QBUILTIN(qb::sprintf, QSTR(59544, "new armour: every piece morphing in, none popped in (coming ..."), coming, F(OFS_RETURN));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// else if(vr_ppt_case == 2)
		}
		else if (G->vr_ppt_case == 2.0f)
		{
			// VR_Test_Check(VR_PP_CountOf(coming) == 1 && (coming | VR_PPT_Client(p, 10)) == want && p.armorvalue == 47, sprintf("a shard (armour %g): the one piece it restor
			t0 = qc::VR_PP_CountOf(coming) == 1.0f;
			if (QI(t0))
			{
				t1 = (float)((int)coming | (int)qc::VR_PPT_Client(p, 10.0f));
				t1 = t1 == want;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				t1 = E(p)->armorvalue == 47.0f;
			}
			t0 = t0 && t1;
			F(OFS_RETURN) = qc::VR_PPT_Client(p, 10.0f);
			QBUILTIN(qb::sprintf, QSTR(59545, "a shard (armour %g): the one piece it restores morphing in (..."), E(p)->armorvalue, coming, F(OFS_RETURN), want);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// else
			// VR_Test_Check(coming == 1023 && VR_PPT_Client(p, 12) == vr_ppt_mask && VR_PPT_Client(p, 18) == 3, sprintf("an upgrade: every piece in red morphing in, the old g
		}
		else
		{
			t0 = coming == 1023.0f;
			if (QI(t0))
			{
				F(OFS_RETURN) = qc::VR_PPT_Client(p, 12.0f);
				t1 = F(OFS_RETURN) == G->vr_ppt_mask;
			}
			t0 = (t0 && t1) && qc::VR_PPT_Client(p, 18.0f) == 3.0f;
			F(OFS_RETURN) = qc::VR_PPT_Client(p, 12.0f);
			t1 = F(OFS_RETURN);
			F(OFS_RETURN) = qc::VR_PPT_Client(p, 18.0f);
			QBUILTIN(qb::sprintf, QSTR(59546, "an upgrade: every piece in red morphing in, the old green's ..."), coming, t1, F(OFS_RETURN));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(VR_PPT_Client(p, 14) > vr_ppt_begun, "... a morph begun");
		}
		F(OFS_RETURN) = qc::VR_PPT_Client(p, 14.0f);
		qc::VR_Test_Check(float(F(OFS_RETURN) > G->vr_ppt_begun), QSTR(59547, "... a morph begun"));
		// VR_PPT_To(13, 0);
		qc::VR_PPT_To(13.0f, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_s == 13)
	if (G->vr_ppt_s == 13.0f)
	{
		// float now = VR_PPT_Client(p, 11);
		now = qc::VR_PPT_Client(p, 11.0f);
		// if(now)
		if (now != 0.0f)
		{
			// vr_ppt_frames = vr_ppt_frames + 1;
			G->vr_ppt_frames = G->vr_ppt_frames + 1.0f;
			// vr_ppt_prog = VR_PPT_Client(p, 13);
			G->vr_ppt_prog = qc::VR_PPT_Client(p, 13.0f);
			// if(vr_ppt_frames == 10)
			if (!(G->vr_ppt_frames == 10.0f)) goto s297951;
			// VR_Test_Check((VR_PPT_Client(p, 10) & now) == 0, "... a piece coming in not drawn whole meanwhile");
			t0 = (float)((int)qc::VR_PPT_Client(p, 10.0f) & (int)now);
			qc::VR_Test_Check(float(t0 == 0.0f), QSTR(59548, "... a piece coming in not drawn whole meanwhile"));
			// else
			goto s297951;
		}
		// float took = time - vr_ppt_start;
		took = G->time - G->vr_ppt_start;
		// float expect = cvar_hget(cvarh_vr_player_plates_morph_time);
		expect = qbi::cvar_hget(G->cvarh_vr_player_plates_morph_time);
		// VR_Test_Check(vr_ppt_frames > 10 && took > expect * 0.8, sprintf("... over time, not a frame: %g frames, %g s (of %g), progress %g to %g per mille", vr_ppt_fram
		t0 = G->vr_ppt_frames > 10.0f;
		if (QI(t0))
		{
			t1 = took > (expect * 0.800000012f);
		}
		t0 = t0 && t1;
		QBUILTIN(qb::sprintf, QSTR(59549, "... over time, not a frame: %g frames, %g s (of %g), progres..."), G->vr_ppt_frames, took, expect, G->vr_ppt_prog0, G->vr_ppt_prog);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(vr_ppt_prog > vr_ppt_prog0 + 500, "... its progress climbing");
		qc::VR_Test_Check(float(G->vr_ppt_prog > (G->vr_ppt_prog0 + 500.0f)), QSTR(59550, "... its progress climbing"));
		// VR_Test_Check(VR_PPT_Client(p, 10) == p.vr_pp_mask && VR_PPT_Client(p, 12) == 0, sprintf("... then settled (%g, want %g)", VR_PPT_Client(p, 10), p.vr_pp_mask));
		F(OFS_RETURN) = qc::VR_PPT_Client(p, 10.0f);
		t0 = F(OFS_RETURN) == E(p)->vr_pp_mask;
		if (QI(t0))
		{
			t1 = qc::VR_PPT_Client(p, 12.0f) == 0.0f;
		}
		t0 = t0 && t1;
		F(OFS_RETURN) = qc::VR_PPT_Client(p, 10.0f);
		QBUILTIN(qb::sprintf, QSTR(59551, "... then settled (%g, want %g)"), F(OFS_RETURN), E(p)->vr_pp_mask);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vr_ppt_case = vr_ppt_case + 1;
		G->vr_ppt_case = G->vr_ppt_case + 1.0f;
		// VR_PPT_To(vr_ppt_case > 3 ? 20 : 10, 0);
		if (G->vr_ppt_case > 3.0f)
		{
			ternary = 20.0f;
		}
		else
		{
			ternary = 10.0f;
		}
		qc::VR_PPT_To(ternary, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_s == 20)
	if (G->vr_ppt_s == 20.0f)
	{
		// float on = VR_PPT_Absorb(p, TRUE);
		on = qc::VR_PPT_Absorb(p, G->TRUE_);
		// float badOn = vr_ppt_mask;
		badOn = G->vr_ppt_mask;
		// float off = VR_PPT_Absorb(p, FALSE);
		off = qc::VR_PPT_Absorb(p, G->cVR_OffHand);
		// float badOff = vr_ppt_mask;
		badOff = G->vr_ppt_mask;
		// cvar_set("vr_player_plates", "1");
		QBUILTIN(qb::cvar_set, QSTR(52786, "vr_player_plates"), QSTR(54846, "1"));
		// VR_PP_Frame(p);
		qc::VR_PP_Frame(p);
		// VR_Test_Check(on == off, sprintf("damage absorbed the same with the plates on and off (%g, %g)", on, off));
		t0 = on == off;
		QBUILTIN(qb::sprintf, QSTR(59552, "damage absorbed the same with the plates on and off (%g, %g)"), on, off);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(badOn == 0 && badOff == 0, sprintf("... and as the old rule has it (off by %g, %g)", badOn, badOff));
		t0 = (badOn == 0.0f) && (badOff == 0.0f);
		QBUILTIN(qb::sprintf, QSTR(59553, "... and as the old rule has it (off by %g, %g)"), badOn, badOff);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_PPT_CleanDebris();
		qc::VR_PPT_CleanDebris();
		// VR_PPT_Set(p, 3, 200);
		qc::VR_PPT_Set(p, 3.0f, 200.0f);
		// VR_PPT_To(30, 3);
		qc::VR_PPT_To(30.0f, 3.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_s == 30)
	if (G->vr_ppt_s == 30.0f)
	{
		// if(VR_PPT_Client(p, 10) == 1023 && VR_PPT_Client(p, 11) == 0)
		t0 = qc::VR_PPT_Client(p, 10.0f) == 1023.0f;
		if (QI(t0))
		{
			t1 = qc::VR_PPT_Client(p, 11.0f) == 0.0f;
		}
		if (!(t0 && t1)) goto s297951;
		// VR_PPT_To(31, 3);
		qc::VR_PPT_To(31.0f, 3.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_s == 31)
	if (G->vr_ppt_s == 31.0f)
	{
		// float eyes = VR_PPT_Client(p, 15);
		eyes = qc::VR_PPT_Client(p, 15.0f);
		// VR_Test_Check((p.vr_pp_mask & 2) && (eyes & 1) && !(eyes & 2), sprintf("from the eyes (%s): the helmet worn, not drawn (drawn %g)", p.vr_flatscreen ? "flat-scre
		t0 = (float)((int)E(p)->vr_pp_mask & (int)2.0f);
		t1 = (float)((int)eyes & (int)1.0f);
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = !(float)((int)eyes & (int)2.0f);
		}
		t0 = t0 && t1;
		if (E(p)->vr_flatscreen != 0.0f)
		{
			ternary_77495 = QSTR(59555, "flat-screen");
		}
		else
		{
			ternary_77495 = QSTR(57414, "VR");
		}
		QBUILTIN(qb::sprintf, QSTR(59554, "from the eyes (%s): the helmet worn, not drawn (drawn %g)"), ternary_77495, eyes);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(VR_PPT_Client(p, 16) == 0, "... nothing drawn with the head");
		qc::VR_Test_Check(float(qc::VR_PPT_Client(p, 16.0f) == 0.0f), QSTR(59556, "... nothing drawn with the head"));
		// if(p.vr_flatscreen)
		if (E(p)->vr_flatscreen != 0.0f)
		{
			// VR_PPT_To(100, 0);
			qc::VR_PPT_To(100.0f, 0.0f);
			// else
			goto s297951;
		}
		// localcmdfirst("vr_mock_camera 0 1.3 -1.8 0 180\n");
		QBUILTIN(qb::localcmdfirst, QSTR(59557, "vr_mock_camera 0 1.3 -1.8 0 180\n"));
		// VR_PPT_To(32, 4);
		qc::VR_PPT_To(32.0f, 4.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_s == 32)
	if (G->vr_ppt_s == 32.0f)
	{
		// VR_Test_Check((VR_PPT_Client(p, 16) & 2) != 0, sprintf("from outside: the helmet with the head (drawn %g)", VR_PPT_Client(p, 16)));
		t0 = (float)((int)qc::VR_PPT_Client(p, 16.0f) & (int)2.0f);
		t0 = t0 != 0.0f;
		F(OFS_RETURN) = qc::VR_PPT_Client(p, 16.0f);
		QBUILTIN(qb::sprintf, QSTR(59558, "from outside: the helmet with the head (drawn %g)"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// localcmdfirst("vr_mock_camera\n");
		QBUILTIN(qb::localcmdfirst, QSTR(59559, "vr_mock_camera\n"));
		// VR_PPT_To(100, 2);
		qc::VR_PPT_To(100.0f, 2.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_s == 100)
	if (G->vr_ppt_s == 100.0f)
	{
		// VR_PPT_Set(p, 0, 0);
		qc::VR_PPT_Set(p, 0.0f, 0.0f);
		// p.flags = p.flags | vr_ppt_god;
		QSETF(p, fld::flags, 297945, (float)((int)E(p)->flags | (int)G->vr_ppt_god));
		// p.invincible_finished = vr_ppt_invinc;
		QSETF(p, fld::invincible_finished, 297947, G->vr_ppt_invinc);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// vr_ppt_on = 0;
		G->vr_ppt_on = 0.0f;
	}
	// };
s297951:
	QCPP_LEAVE(); return;
}

// vr_playerplates_test.qc:426
void VR_PPT_Crooked (int p)
{
	QCPP_ENTERF(4209, 3);
	// makevectors([0, p.angles_y, 0]);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
	// VR_PPT_Set(p, 3, 200);
	qc::VR_PPT_Set(p, 3.0f, 200.0f);
	// VR_PP_Frame(p);
	qc::VR_PP_Frame(p);
	// while(p.armorvalue > 105)
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(E(p)->armorvalue > 105.0f)) break;
		// VR_PPT_Hit(p, p.origin - v_right * 400, 30);
		qc::VR_PPT_Hit(p, E(p)->origin - (G->v_right * 400.0f), 30.0f);
		// VR_PP_Frame(p);
		qc::VR_PP_Frame(p);
	}
	// }
	// vr_ppt_mask = p.vr_pp_mask;
	G->vr_ppt_mask = E(p)->vr_pp_mask;
	// VR_PPT_CleanDebris();
	qc::VR_PPT_CleanDebris();
	// };
	QCPP_LEAVE(); return;
}

// vr_playerplates_test.qc:441
void VR_PPT_Shots (int p)
{
	QCPP_ENTERF(4210, 2);
	float n, ternary, level, ternary_77486, ternary_77487, t0, t1, t2;
	int ternary_77488, ternary_77489;
	// float n = vr_ppt_on == 9 ? 1 : 6;
	if (G->vr_ppt_on == 9.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 6.0f;
	}
	n = ternary;
	// if(vr_ppt_wait > 0)
	if (G->vr_ppt_wait > 0.0f)
	{
		// vr_ppt_wait = vr_ppt_wait - 1;
		G->vr_ppt_wait = G->vr_ppt_wait - 1.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_ppt_s == 0)
	if (G->vr_ppt_s == 0.0f)
	{
		// float level = floor(vr_ppt_shot / 2);
		level = qbi::floor(G->vr_ppt_shot / 2.0f);
		// VR_PPT_Set(p, 3, level == 0 ? 200 : level == 1 ? 100 : 1);
		if (level == 0.0f)
		{
			ternary_77486 = 200.0f;
		}
		else
		{
			if (level == 1.0f)
			{
				ternary_77487 = 100.0f;
			}
			else
			{
				ternary_77487 = 1.0f;
			}
			ternary_77486 = ternary_77487;
		}
		qc::VR_PPT_Set(p, 3.0f, ternary_77486);
		// p.health = 100;
		QSETF(p, fld::health, 298006, 100.0f);
		// localcmd(vr_ppt_on == 9 ? "vr_mock_look 55 0\n" : vr_ppt_shot % 2 == 0 ? "vr_mock_camera 0 1.0 -1.7 0 180\n" : "vr_mock_camera 0 1.0 1.7 0 0\n");
		if (G->vr_ppt_on == 9.0f)
		{
			ternary_77488 = QSTR(59560, "vr_mock_look 55 0\n");
		}
		else
		{
			t0 = qc::mod(G->vr_ppt_shot, 2.0f) == 0.0f;
			if (QI(t0))
			{
				ternary_77489 = QSTR(59561, "vr_mock_camera 0 1.0 -1.7 0 180\n");
			}
			else
			{
				ternary_77489 = QSTR(59562, "vr_mock_camera 0 1.0 1.7 0 0\n");
			}
			ternary_77488 = ternary_77489;
		}
		QBUILTIN(qb::localcmd, ternary_77488);
		// VR_PPT_To(1, rint(0.8 * 72));
		F(OFS_RETURN) = qbi::rint(57.6000023f);
		qc::VR_PPT_To(1.0f, F(OFS_RETURN));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_s == 1)
	if (G->vr_ppt_s == 1.0f)
	{
		// dprint(sprintf("ppshot: %g: drawn %g, coming %g, eyes %g, head %g\n", vr_ppt_shot, VR_PPT_Client(p, 10), VR_PPT_Client(p, 11), VR_PPT_Client(p, 15), VR_PPT_Clie
		F(OFS_RETURN) = qc::VR_PPT_Client(p, 10.0f);
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_PPT_Client(p, 11.0f);
		t1 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_PPT_Client(p, 15.0f);
		t2 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_PPT_Client(p, 16.0f);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(59563, "ppshot: %g: drawn %g, coming %g, eyes %g, head %g\n"), G->vr_ppt_shot, t0, t1, t2, F(OFS_RETURN)));
		// localcmd("screenshot\n");
		QBUILTIN(qb::localcmd, QSTR(58257, "screenshot\n"));
		// VR_PPT_To(2, 4);
		qc::VR_PPT_To(2.0f, 4.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_s == 2)
	if (G->vr_ppt_s == 2.0f)
	{
		// vr_ppt_shot = vr_ppt_shot + 1;
		G->vr_ppt_shot = G->vr_ppt_shot + 1.0f;
		// VR_PPT_To(0, 0);
		qc::VR_PPT_To(0.0f, 0.0f);
		// if(vr_ppt_shot >= n)
		if (G->vr_ppt_shot >= n)
		{
			// localcmd("vr_mock_camera\n");
			QBUILTIN(qb::localcmd, QSTR(59559, "vr_mock_camera\n"));
			// bprint("ppshot: done\n");
			QBUILTIN(qb::bprint, QSTR(59564, "ppshot: done\n"));
			// vr_ppt_on = 0;
			G->vr_ppt_on = 0.0f;
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// vr_playerplates_test.qc:482
void VR_PPT_LookClean ()
{
	QCPP_ENTERF(4211, 4);
	int h, nx;
	// entity h = find(world, classname, "vr_ppt_half");
	h = QBUILTINI(qb::find, G->world, fld::classname, QSTR(59565, "vr_ppt_half"));
	// while(h)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!h) break;
		// entity nx = find(h, classname, "vr_ppt_half");
		nx = QBUILTINI(qb::find, h, fld::classname, QSTR(59565, "vr_ppt_half"));
		// remove(h);
		QBUILTIN(qb::remove, h);
		// h = nx;
		h = nx;
	}
	// }
	// if(vr_ppt_g0) { remove(vr_ppt_g0); }
	if (G->vr_ppt_g0)
	{
		QBUILTIN(qb::remove, G->vr_ppt_g0);
	}
	// if(vr_ppt_g1) { remove(vr_ppt_g1); }
	if (G->vr_ppt_g1)
	{
		QBUILTIN(qb::remove, G->vr_ppt_g1);
	}
	// if(vr_ppt_g2) { remove(vr_ppt_g2); }
	if (G->vr_ppt_g2)
	{
		QBUILTIN(qb::remove, G->vr_ppt_g2);
	}
	// vr_ppt_g0 = world;
	G->vr_ppt_g0 = G->world;
	// vr_ppt_g1 = world;
	G->vr_ppt_g1 = G->world;
	// vr_ppt_g2 = world;
	G->vr_ppt_g2 = G->world;
	// };
	QCPP_LEAVE(); return;
}

// vr_playerplates_test.qc:502
float VR_PPT_Halves (int p, int base, float back)
{
	QCPP_ENTERF(4212, 1);
	float made, cell, i, half, ternary, ternary_77496, ternary_77497;
	int t, m, h, t0;
	glm::vec3 at, v0;
	// entity t = spawn();
	t = QBUILTINI(qb::spawn);
	// t.model = base;
	QSETI(t, fld::model, 298105, base);
	// makevectors([0, p.angles_y, 0]);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
	// float made = 0;
	made = 0.0f;
	// float cell = 0;
	cell = 0.0f;
	// for(float i = 0; i < VR_AR_PIECES; i++)
	i = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < G->MOVETYPE_BOUNCE_)) break;
		// if(i == VR_AR_HELMET)
		if (i == G->TRUE_)
		{
			// continue;
			// vector at = p.origin + v_forward * 72 + v_right * (cell % 3 - 1) * 34 + v_up * (48 - floor(cell / 3) * 19);
		}
		else
		{
			v0 = E(p)->origin + (G->v_forward * 72.0f);
			t0 = QI(qc::mod(cell, 3.0f) - 1.0f);
			v0 = v0 + ((G->v_right * QF(t0)) * 34.0f);
			t0 = QI(qbi::floor(cell / 3.0f) * 19.0f);
			at = v0 + (G->v_up * (48.0f - QF(t0)));
			// cell = cell + 1;
			cell = cell + 1.0f;
			// for(float half = 0; half < 2; half++)
			half = 0.0f;
			for (;;)
			{
				QCPP_LOOP(2);
				if (!(half < 2.0f)) break;
				// string m = limbmodel(t, QVR_ARMOR_HALF - (2 * i + half));
				m = QBUILTINI(qb::limbmodel, t, G->QVR_ARMOR_HALF_ - ((2.0f * i) + half));
				// if(m == "")
				if (QCPP_SEQ(m, QSTR(53418, "")))
				{
					// continue;
					// precache_model(m);
				}
				else
				{
					QBUILTIN(qb::precache_model, m);
					// entity h = spawn();
					h = QBUILTINI(qb::spawn);
					// h.classname = "vr_ppt_half";
					QSETI(h, fld::classname, 298152, QSTR(59565, "vr_ppt_half"));
					// setmodel(h, m);
					QBUILTIN(qb::setmodel, h, m);
					// h.skin = 1;
					QSETF(h, fld::skin, 298157, 1.0f);
					// h.movetype = MOVETYPE_NONE;
					QSETF(h, fld::movetype, 298159, 0.0f);
					// h.solid = SOLID_NOT;
					QSETF(h, fld::solid, 298161, 0.0f);
					// h.angles = [0, p.angles_y + (back ? 0 : 180), 0];
					t0 = QI(E(p)->angles.y);
					if (back != 0.0f)
					{
						ternary = 0.0f;
					}
					else
					{
						ternary = 180.0f;
					}
					v0 = glm::vec3(0.0f, 1.0f, 0.0f) * (QF(t0) + ternary);
					QSETV3(h, fld::angles, 298171, v0);
					// setorigin(h, at + v_right * (half ? 1 : -1) * (i == 0 ? 8 : 5));
					if (half != 0.0f)
					{
						ternary_77496 = 1.0f;
					}
					else
					{
						ternary_77496 = -1.0f;
					}
					v0 = G->v_right * ternary_77496;
					if (i == 0.0f)
					{
						ternary_77497 = 8.0f;
					}
					else
					{
						ternary_77497 = 5.0f;
					}
					QBUILTIN(qb::setorigin, h, at + (v0 * ternary_77497));
					// made = made + 1;
					made = made + 1.0f;
					// }
				}
				half = half + 1.0f;
			}
			// }
		}
		i = i + 1.0f;
	}
	// remove(t);
	QBUILTIN(qb::remove, t);
	// return made;
	return QRET(made);
}

// vr_playerplates_test.qc:540
int VR_PPT_LookWearer (int p, float kind, float type, float side, float ahead)
{
	QCPP_ENTERF(4213, 5);
	int g_;
	// entity g = VR_ART_SpawnKind(p, side, kind, ahead);
	g_ = qc::VR_ART_SpawnKind(p, side, kind, ahead);
	// VR_AgArmor_Give(g, type, 1023);
	qc::VR_AgArmor_Give(g_, type, 1023.0f);
	// return g;
	return QRET(g_);
}

// vr_playerplates_test.qc:547
void VR_PPT_Look (int p)
{
	QCPP_ENTERF(4214, 2);
	float n, ternary, ternary_77485, ternary_77486, ternary_77487, k, ternary_77489, ternary_77490, ternary_77493, ternary_77494, ternary_77498, ternary_77499, mask, ternary_77501, ternary_77502, made, kind, ternary_77512, ternary_77513, h, ternary_77517, view, ternary_77519, ternary_77520, ternary_77522, t0;
	int ternary_77491, ternary_77492, ternary_77495, ternary_77496, ternary_77497, ternary_77503, ternary_77504, base, ternary_77506, ternary_77507, ternary_77508, ternary_77510, ternary_77514, ternary_77515, ternary_77521, ternary_77523;
	glm::vec3 v0;
	// float n = vr_ppt_on == 10 ? 7 : vr_ppt_on == 12 ? 4 : vr_ppt_on == 16 ? 3 : vr_ppt_on == 17 ? 14 : 12;
	if (G->vr_ppt_on == 10.0f)
	{
		ternary = 7.0f;
	}
	else
	{
		if (G->vr_ppt_on == 12.0f)
		{
			ternary_77485 = 4.0f;
		}
		else
		{
			if (G->vr_ppt_on == 16.0f)
			{
				ternary_77486 = 3.0f;
			}
			else
			{
				if (G->vr_ppt_on == 17.0f)
				{
					ternary_77487 = 14.0f;
				}
				else
				{
					ternary_77487 = 12.0f;
				}
				ternary_77486 = ternary_77487;
			}
			ternary_77485 = ternary_77486;
		}
		ternary = ternary_77485;
	}
	n = ternary;
	// float k = vr_ppt_shot;
	k = G->vr_ppt_shot;
	// if(vr_ppt_g0) { setorigin(vr_ppt_g0, [vr_ppt_at0_x, vr_ppt_at0_y, vr_ppt_g0.origin_z]); }
	if (G->vr_ppt_g0)
	{
		v0.x = G->vr_ppt_at0.x;
		v0.y = G->vr_ppt_at0.y;
		v0.z = E(G->vr_ppt_g0)->origin.z;
		QBUILTIN(qb::setorigin, G->vr_ppt_g0, v0);
	}
	// if(vr_ppt_g1) { setorigin(vr_ppt_g1, [vr_ppt_at1_x, vr_ppt_at1_y, vr_ppt_g1.origin_z]); }
	if (G->vr_ppt_g1)
	{
		v0.x = G->vr_ppt_at1.x;
		v0.y = G->vr_ppt_at1.y;
		v0.z = E(G->vr_ppt_g1)->origin.z;
		QBUILTIN(qb::setorigin, G->vr_ppt_g1, v0);
	}
	// if(vr_ppt_g2) { setorigin(vr_ppt_g2, [vr_ppt_at2_x, vr_ppt_at2_y, vr_ppt_g2.origin_z]); }
	if (G->vr_ppt_g2)
	{
		v0.x = G->vr_ppt_at2.x;
		v0.y = G->vr_ppt_at2.y;
		v0.z = E(G->vr_ppt_g2)->origin.z;
		QBUILTIN(qb::setorigin, G->vr_ppt_g2, v0);
	}
	// if(vr_ppt_wait > 0)
	if (G->vr_ppt_wait > 0.0f)
	{
		// vr_ppt_wait = vr_ppt_wait - 1;
		G->vr_ppt_wait = G->vr_ppt_wait - 1.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_ppt_s == 0)
	if (G->vr_ppt_s == 0.0f)
	{
		// VR_PPT_LookClean();
		qc::VR_PPT_LookClean();
		// if(vr_ppt_on == 10)
		switch (qcpp_case(G->vr_ppt_on))
		{
		case 10:
			// VR_PPT_Set(p, k < 3 ? k + 1 : 0, k < 3 ? 50 + 50 * (k + 1) : 0);
			if (k < 3.0f)
			{
				ternary_77489 = k + 1.0f;
			}
			else
			{
				ternary_77489 = 0.0f;
			}
			if (k < 3.0f)
			{
				ternary_77490 = 50.0f + (50.0f * (k + 1.0f));
			}
			else
			{
				ternary_77490 = 0.0f;
			}
			qc::VR_PPT_Set(p, ternary_77489, ternary_77490);
			// localcmd(k < 3 ? "vr_mock_camera 0 0.95 -1.95 0 180\n" : k < 6 ? "vr_mock_camera 0 0.95 -0.9 0 0\n" : "vr_mock_camera\n");
			if (k < 3.0f)
			{
				ternary_77491 = QSTR(59566, "vr_mock_camera 0 0.95 -1.95 0 180\n");
			}
			else
			{
				if (k < 6.0f)
				{
					ternary_77492 = QSTR(59567, "vr_mock_camera 0 0.95 -0.9 0 0\n");
				}
				else
				{
					ternary_77492 = QSTR(59559, "vr_mock_camera\n");
				}
				ternary_77491 = ternary_77492;
			}
			QBUILTIN(qb::localcmd, ternary_77491);
			// if(k >= 3 && k < 6)
			if ((k >= 3.0f) && (k < 6.0f))
			{
				// vr_ppt_g0 = VR_PPT_LookWearer(p, 0, k - 2, 0, 100);
				G->vr_ppt_g0 = qc::VR_PPT_LookWearer(p, 0.0f, k - 2.0f, 0.0f, 100.0f);
			}
			// if(k == 6)
			if (k == 6.0f)
			{
				// vr_ppt_g0 = VR_PPT_LookWearer(p, 0, 1, -60, 262);
				G->vr_ppt_g0 = qc::VR_PPT_LookWearer(p, 0.0f, 1.0f, -60.0f, 262.0f);
				// vr_ppt_g1 = VR_PPT_LookWearer(p, 0, 2, 0, 262);
				G->vr_ppt_g1 = qc::VR_PPT_LookWearer(p, 0.0f, 2.0f, 0.0f, 262.0f);
				// vr_ppt_g2 = VR_PPT_LookWearer(p, 0, 3, 60, 262);
				G->vr_ppt_g2 = qc::VR_PPT_LookWearer(p, 0.0f, 3.0f, 60.0f, 262.0f);
			}
			// else if(vr_ppt_on == 12)
			break;
		case 12:
			// VR_PPT_Set(p, k < 2 ? 2 : 0, k < 2 ? 150 : 0);
			if (k < 2.0f)
			{
				ternary_77493 = 2.0f;
			}
			else
			{
				ternary_77493 = 0.0f;
			}
			if (k < 2.0f)
			{
				ternary_77494 = 150.0f;
			}
			else
			{
				ternary_77494 = 0.0f;
			}
			qc::VR_PPT_Set(p, ternary_77493, ternary_77494);
			// localcmd("vr_mock_hand main 0.18 1.0 -0.25 0 0 0;vr_mock_hand off -0.18 1.0 -0.25 0 0 0;vr_mock_hand head 0 1.15 0.1\n");
			QBUILTIN(qb::localcmd, QSTR(59569, "vr_mock_hand main 0.18 1.0 -0.25 0 0 0;vr_mock_hand off -0.1..."));
			// localcmd(k == 0 ? "vr_mock_camera 0 0.8 -1.8 0 180\n" : k == 1 ? "vr_mock_camera 1.8 0.8 0 0 90\n" : k == 2 ? "vr_mock_camera 0 0.95 -0.9 0 0\n" : "vr_mock_came
			if (k == 0.0f)
			{
				ternary_77495 = QSTR(59570, "vr_mock_camera 0 0.8 -1.8 0 180\n");
			}
			else
			{
				if (k == 1.0f)
				{
					ternary_77496 = QSTR(59571, "vr_mock_camera 1.8 0.8 0 0 90\n");
				}
				else
				{
					if (k == 2.0f)
					{
						ternary_77497 = QSTR(59567, "vr_mock_camera 0 0.95 -0.9 0 0\n");
					}
					else
					{
						ternary_77497 = QSTR(59572, "vr_mock_camera 2.0 0.95 -3.3 0 90\n");
					}
					ternary_77496 = ternary_77497;
				}
				ternary_77495 = ternary_77496;
			}
			QBUILTIN(qb::localcmd, ternary_77495);
			// if(k >= 2)
			if (k >= 2.0f)
			{
				// vr_ppt_g0 = VR_PPT_LookWearer(p, 0, 2, 0, 100);
				G->vr_ppt_g0 = qc::VR_PPT_LookWearer(p, 0.0f, 2.0f, 0.0f, 100.0f);
			}
			// else if(vr_ppt_on == 13)
			break;
		case 13:
			// VR_PPT_Set(p, k >= 10 ? 2 : 0, k >= 10 ? 150 : 0);
			if (k >= 10.0f)
			{
				ternary_77498 = 2.0f;
			}
			else
			{
				ternary_77498 = 0.0f;
			}
			if (k >= 10.0f)
			{
				ternary_77499 = 150.0f;
			}
			else
			{
				ternary_77499 = 0.0f;
			}
			qc::VR_PPT_Set(p, ternary_77498, ternary_77499);
			// localcmd("vr_mock_hand main 0.18 1.0 -0.25 0 0 0;vr_mock_hand off -0.18 1.0 -0.25 0 0 0;vr_mock_hand head 0 1.15 0.1\n");
			QBUILTIN(qb::localcmd, QSTR(59569, "vr_mock_hand main 0.18 1.0 -0.25 0 0 0;vr_mock_hand off -0.1..."));
			// if(k == 10) { localcmd("vr_mock_camera 0 0.8 -1.3 0 180\n"); }
			if (k == 10.0f)
			{
				QBUILTIN(qb::localcmd, QSTR(59573, "vr_mock_camera 0 0.8 -1.3 0 180\n"));
				// else if(k == 11) { localcmd("vr_mock_camera 0.8 0.5 -0.5 0 110\n"); }
			}
			else if (k == 11.0f)
			{
				QBUILTIN(qb::localcmd, QSTR(59574, "vr_mock_camera 0.8 0.5 -0.5 0 110\n"));
				// else if(k < 2) { localcmd("vr_mock_camera 0 0.8 -1.3 0 0\n"); }
			}
			else if (k < 2.0f)
			{
				QBUILTIN(qb::localcmd, QSTR(59575, "vr_mock_camera 0 0.8 -1.3 0 0\n"));
				// else if(k == 2 || k == 4 || k == 5) { localcmd("vr_mock_camera 0.3 0.95 -1.85 0 0\n"); }
			}
			else
			{
				t0 = (k == 2.0f) || (k == 4.0f);
				if (t0 || (k == 5.0f))
				{
					QBUILTIN(qb::localcmd, QSTR(59576, "vr_mock_camera 0.3 0.95 -1.85 0 0\n"));
					// else { localcmd("vr_mock_camera 0.2 0.4 -1.75 0 0\n"); }
				}
				else
				{
					QBUILTIN(qb::localcmd, QSTR(59577, "vr_mock_camera 0.2 0.4 -1.75 0 0\n"));
					// if(k < 10)
				}
			}
			if (k < 10.0f)
			{
				// float mask = 1023;
				mask = 1023.0f;
				// if(k == 4 || k == 6) { mask = 12; }
				if ((k == 4.0f) || (k == 6.0f))
				{
					mask = 12.0f;
				}
				// if(k == 5 || k == 7) { mask = 48; }
				if ((k == 5.0f) || (k == 7.0f))
				{
					mask = 48.0f;
				}
				// if(k == 8) { mask = 192; }
				if (k == 8.0f)
				{
					mask = 192.0f;
				}
				// if(k == 9) { mask = 768; }
				if (k == 9.0f)
				{
					mask = 768.0f;
				}
				// vr_ppt_g0 = VR_ART_SpawnKind(p, 0, 0, 100);
				G->vr_ppt_g0 = qc::VR_ART_SpawnKind(p, 0.0f, 0.0f, 100.0f);
				// VR_AgArmor_Give(vr_ppt_g0, 1, mask);
				qc::VR_AgArmor_Give(G->vr_ppt_g0, 1.0f, mask);
				// if(k == 1)
				if (k == 1.0f)
				{
					// vr_ppt_g0.angles_y = vr_ppt_g0.angles_y + 180;
					QSETF(G->vr_ppt_g0, fld::angles_y, 298449, E(G->vr_ppt_g0)->angles.y + 180.0f);
					// vr_ppt_g0.ideal_yaw = vr_ppt_g0.angles_y;
					QSETF(G->vr_ppt_g0, fld::ideal_yaw, 298452, E(G->vr_ppt_g0)->angles.y);
				}
				// else if(vr_ppt_on == 16)
			}
			break;
		default:
			if (G->vr_ppt_on == 16.0f)
			{
				// VR_PPT_Set(p, k == 0 ? 2 : 0, k == 0 ? 150 : 0);
				if (k == 0.0f)
				{
					ternary_77501 = 2.0f;
				}
				else
				{
					ternary_77501 = 0.0f;
				}
				if (k == 0.0f)
				{
					ternary_77502 = 150.0f;
				}
				else
				{
					ternary_77502 = 0.0f;
				}
				qc::VR_PPT_Set(p, ternary_77501, ternary_77502);
				// localcmd(k == 0 ? "vr_mock_camera 0 0.95 -1.95 0 180\n" : k == 1 ? "vr_mock_camera 0 0.95 -0.9 0 0\n" : "vr_mock_camera 0 1.0 -2.0 35 0\n");
				if (k == 0.0f)
				{
					ternary_77503 = QSTR(59566, "vr_mock_camera 0 0.95 -1.95 0 180\n");
				}
				else
				{
					if (k == 1.0f)
					{
						ternary_77504 = QSTR(59567, "vr_mock_camera 0 0.95 -0.9 0 0\n");
					}
					else
					{
						ternary_77504 = QSTR(59578, "vr_mock_camera 0 1.0 -2.0 35 0\n");
					}
					ternary_77503 = ternary_77504;
				}
				QBUILTIN(qb::localcmd, ternary_77503);
				// if(k > 0)
				if (k > 0.0f)
				{
					// vr_ppt_g0 = VR_PPT_LookWearer(p, 0, 2, 0, 100);
					G->vr_ppt_g0 = qc::VR_PPT_LookWearer(p, 0.0f, 2.0f, 0.0f, 100.0f);
				}
				// vr_ppt_at0 = vr_ppt_g0.origin;
				G->vr_ppt_at0 = E(G->vr_ppt_g0)->origin;
				// VR_PPT_To(4, 36);
				qc::VR_PPT_To(4.0f, 36.0f);
				// return;
				QCPP_LEAVE(); return;
			}
			// else if(vr_ppt_on == 17)
			if (G->vr_ppt_on == 17.0f)
			{
				// VR_PPT_Set(p, 0, 0);
				qc::VR_PPT_Set(p, 0.0f, 0.0f);
				// localcmd("vr_mock_camera\n");
				QBUILTIN(qb::localcmd, QSTR(59559, "vr_mock_camera\n"));
				// if(k < 8)
				if (k < 8.0f)
				{
					// localcmd("vr_agarmor_bend 0\n");
					QBUILTIN(qb::localcmd, QSTR(59579, "vr_agarmor_bend 0\n"));
					// string base = k < 2 ? "progs/vrgrunt.mdl" : k < 4 ? "progs/vrenforcer.mdl" : k < 6 ? "progs/vrknight.mdl" : "progs/vrhknight.mdl";
					if (k < 2.0f)
					{
						ternary_77506 = QSTR(57960, "progs/vrgrunt.mdl");
					}
					else
					{
						if (k < 4.0f)
						{
							ternary_77507 = QSTR(57894, "progs/vrenforcer.mdl");
						}
						else
						{
							if (k < 6.0f)
							{
								ternary_77508 = QSTR(57927, "progs/vrknight.mdl");
							}
							else
							{
								ternary_77508 = QSTR(57938, "progs/vrhknight.mdl");
							}
							ternary_77507 = ternary_77508;
						}
						ternary_77506 = ternary_77507;
					}
					base = ternary_77506;
					// float made = VR_PPT_Halves(p, base, k % 2);
					F(OFS_RETURN) = qc::mod(k, 2.0f);
					made = qc::VR_PPT_Halves(p, base, F(OFS_RETURN));
					// dprint(sprintf("ppshot: halves of %s: %g made\n", base, made));
					QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(59580, "ppshot: halves of %s: %g made\n"), base, made));
					// else
					goto s298685;
				}
				// localcmd(k >= 11 ? "vr_agarmor_bend 100; vr_eyeshot 1\n" : "vr_agarmor_bend 0.01; vr_eyeshot 1\n");
				if (k >= 11.0f)
				{
					ternary_77510 = QSTR(59581, "vr_agarmor_bend 100; vr_eyeshot 1\n");
				}
				else
				{
					ternary_77510 = QSTR(59582, "vr_agarmor_bend 0.01; vr_eyeshot 1\n");
				}
				QBUILTIN(qb::localcmd, ternary_77510);
				// vr_ppt_g0 = VR_PPT_LookWearer(p, 0, 2, -40, 80);
				G->vr_ppt_g0 = qc::VR_PPT_LookWearer(p, 0.0f, 2.0f, -40.0f, 80.0f);
				// vr_ppt_g1 = VR_PPT_LookWearer(p, 1, 2, 40, 80);
				G->vr_ppt_g1 = qc::VR_PPT_LookWearer(p, 1.0f, 2.0f, 40.0f, 80.0f);
				// vr_ppt_at0 = vr_ppt_g0.origin;
				G->vr_ppt_at0 = E(G->vr_ppt_g0)->origin;
				// vr_ppt_at1 = vr_ppt_g1.origin;
				G->vr_ppt_at1 = E(G->vr_ppt_g1)->origin;
				// VR_PPT_To(6, rint(1.3 * 72));
				F(OFS_RETURN) = qbi::rint(93.5999985f);
				qc::VR_PPT_To(6.0f, F(OFS_RETURN));
				// return;
				QCPP_LEAVE(); return;
			}
			// else if(vr_ppt_on == 15)
			if (G->vr_ppt_on == 15.0f)
			{
				// VR_PPT_Set(p, 0, 0);
				qc::VR_PPT_Set(p, 0.0f, 0.0f);
				// float kind = k < 8 ? floor(k / 2) : k == 9 ? 3 : 0;
				if (k < 8.0f)
				{
					t0 = qbi::floor(k / 2.0f);
					ternary_77512 = t0;
				}
				else
				{
					if (k == 9.0f)
					{
						ternary_77513 = 3.0f;
					}
					else
					{
						ternary_77513 = 0.0f;
					}
					ternary_77512 = ternary_77513;
				}
				kind = ternary_77512;
				// if(k == 8 || k == 9) { localcmd("vr_mock_camera 0.1 0.7 -1.85 8 0\n"); }
				if ((k == 8.0f) || (k == 9.0f))
				{
					QBUILTIN(qb::localcmd, QSTR(59584, "vr_mock_camera 0.1 0.7 -1.85 8 0\n"));
					// else if(k >= 10) { localcmd(k == 10 ? "vr_mock_camera 0 1.0 -2.0 35 0\n" : "vr_mock_camera 0.6 0.9 -2.3 35 30\n"); }
				}
				else if (k >= 10.0f)
				{
					if (k == 10.0f)
					{
						ternary_77514 = QSTR(59578, "vr_mock_camera 0 1.0 -2.0 35 0\n");
					}
					else
					{
						ternary_77514 = QSTR(59585, "vr_mock_camera 0.6 0.9 -2.3 35 30\n");
					}
					QBUILTIN(qb::localcmd, ternary_77514);
					// else { localcmd(kind == 3 ? "vr_mock_camera 0 1.3 -1.2 8 0\n" : "vr_mock_camera 0 0.95 -1.45 0 0\n"); }
				}
				else
				{
					if (kind == 3.0f)
					{
						ternary_77515 = QSTR(59586, "vr_mock_camera 0 1.3 -1.2 8 0\n");
					}
					else
					{
						ternary_77515 = QSTR(59587, "vr_mock_camera 0 0.95 -1.45 0 0\n");
					}
					QBUILTIN(qb::localcmd, ternary_77515);
					// vr_ppt_g0 = VR_PPT_LookWearer(p, kind, 2, 0, 100);
				}
				G->vr_ppt_g0 = qc::VR_PPT_LookWearer(p, kind, 2.0f, 0.0f, 100.0f);
				// if(k % 2 && k < 8)
				t0 = qc::mod(k, 2.0f);
				if (t0 && (k < 8.0f))
				{
					// vr_ppt_g0.angles_y = vr_ppt_g0.angles_y + 180;
					QSETF(G->vr_ppt_g0, fld::angles_y, 298631, E(G->vr_ppt_g0)->angles.y + 180.0f);
					// vr_ppt_g0.ideal_yaw = vr_ppt_g0.angles_y;
					QSETF(G->vr_ppt_g0, fld::ideal_yaw, 298634, E(G->vr_ppt_g0)->angles.y);
				}
				// if(k >= 10)
				if (!(k >= 10.0f)) goto s298685;
				// vr_ppt_at0 = vr_ppt_g0.origin;
				G->vr_ppt_at0 = E(G->vr_ppt_g0)->origin;
				// vr_ppt_frames = 0;
				G->vr_ppt_frames = 0.0f;
				// VR_PPT_To(3, 0);
				qc::VR_PPT_To(3.0f, 0.0f);
				// return;
				QCPP_LEAVE(); return;
			}
			// else if(k < 8)
			if (k < 8.0f)
			{
				// VR_PPT_Set(p, 0, 0);
				qc::VR_PPT_Set(p, 0.0f, 0.0f);
				// localcmd("vr_mock_camera 0 0.95 -0.9 0 0\n");
				QBUILTIN(qb::localcmd, QSTR(59567, "vr_mock_camera 0 0.95 -0.9 0 0\n"));
				// vr_ppt_g0 = VR_PPT_LookWearer(p, floor(k / 2), 3, 0, 100);
				F(OFS_RETURN) = qbi::floor(k / 2.0f);
				G->vr_ppt_g0 = qc::VR_PPT_LookWearer(p, F(OFS_RETURN), 3.0f, 0.0f, 100.0f);
				// if(k % 2)
				t0 = qc::mod(k, 2.0f) != 0.0f;
				if (QI(t0))
				{
					// vr_ppt_g0.angles_y = vr_ppt_g0.angles_y + 180;
					QSETF(G->vr_ppt_g0, fld::angles_y, 298669, E(G->vr_ppt_g0)->angles.y + 180.0f);
					// vr_ppt_g0.ideal_yaw = vr_ppt_g0.angles_y;
					QSETF(G->vr_ppt_g0, fld::ideal_yaw, 298672, E(G->vr_ppt_g0)->angles.y);
				}
				// else
				// VR_PPT_Set(p, 3, 200);
			}
			else
			{
				qc::VR_PPT_Set(p, 3.0f, 200.0f);
				// localcmd(sprintf("vr_body_build %g; vr_mock_camera 0.9 0.95 -1.1 0 140\n", k - 8));
				QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(59588, "vr_body_build %g; vr_mock_camera 0.9 0.95 -1.1 0 140\n"), k - 8.0f));
				// vr_ppt_at0 = vr_ppt_g0.origin;
			}
			break;
		}
s298685:
		G->vr_ppt_at0 = E(G->vr_ppt_g0)->origin;
		// vr_ppt_at1 = vr_ppt_g1.origin;
		G->vr_ppt_at1 = E(G->vr_ppt_g1)->origin;
		// vr_ppt_at2 = vr_ppt_g2.origin;
		G->vr_ppt_at2 = E(G->vr_ppt_g2)->origin;
		// VR_PPT_To(1, rint(1.3 * 72));
		F(OFS_RETURN) = qbi::rint(93.5999985f);
		qc::VR_PPT_To(1.0f, F(OFS_RETURN));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_s == 3)
	if (G->vr_ppt_s == 3.0f)
	{
		// if(vr_ppt_g0.health > 0)
		if (E(G->vr_ppt_g0)->health > 0.0f)
		{
			// if(vr_ppt_g0.takedamage == DAMAGE_NO)
			if (E(G->vr_ppt_g0)->takedamage == G->cVR_OffHand)
			{
				// if(time - vr_ppt_t0 > 5)
				if ((G->time - G->vr_ppt_t0) > 5.0f)
				{
					// vr_ppt_g0.classname, vr_ppt_g0.nextthink - time, vr_ppt_g0.health));
					QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59589, "ppshot: FAIL timed out: the corpse's monster never took dama..."), QF(E(G->vr_ppt_g0)->classname), E(G->vr_ppt_g0)->nextthink - G->time, E(G->vr_ppt_g0)->health));
					// VR_PPT_To(2, 0);
					qc::VR_PPT_To(2.0f, 0.0f);
				}
				// return;
				QCPP_LEAVE(); return;
			}
			// vr_ppt_g0.health = 1;
			QSETF(G->vr_ppt_g0, fld::health, 298718, 1.0f);
			// T_Damage(vr_ppt_g0, p, p, 20);
			qc::T_Damage(G->vr_ppt_g0, p, p, 20.0f);
			// vr_ppt_prog = vr_ppt_g0.frame;
			G->vr_ppt_prog = E(G->vr_ppt_g0)->frame;
			// return;
			QCPP_LEAVE(); return;
		}
		// if(vr_ppt_g0.frame != vr_ppt_prog)
		if (E(G->vr_ppt_g0)->frame != G->vr_ppt_prog)
		{
			// vr_ppt_prog = vr_ppt_g0.frame;
			G->vr_ppt_prog = E(G->vr_ppt_g0)->frame;
			// vr_ppt_frames = 0;
			G->vr_ppt_frames = 0.0f;
			// return;
			QCPP_LEAVE(); return;
		}
		// vr_ppt_frames = vr_ppt_frames + 1;
		G->vr_ppt_frames = G->vr_ppt_frames + 1.0f;
		// if(vr_ppt_frames >= 36)
		if (G->vr_ppt_frames >= 36.0f)
		{
			// VR_PPT_To(1, 0);
			qc::VR_PPT_To(1.0f, 0.0f);
			// else if(time - vr_ppt_t0 > 10)
			goto s298880;
		}
		if (!((G->time - G->vr_ppt_t0) > 10.0f)) goto s298880;
		// bprint("ppshot: FAIL timed out: the corpse never settled\n");
		QBUILTIN(qb::bprint, QSTR(59590, "ppshot: FAIL timed out: the corpse never settled\n"));
		// VR_PPT_To(1, 0);
		qc::VR_PPT_To(1.0f, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_s == 4)
	if (G->vr_ppt_s == 4.0f)
	{
		// if(k == 0)
		if (k == 0.0f)
		{
			// makevectors([0, p.angles_y, 0]);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
			// for(float h = 0; h < 4; h++)
			h = 0.0f;
			for (;;)
			{
				QCPP_LOOP(2);
				if (!(h < 4.0f)) goto s298797;
				// VR_PPT_Hit(p, p.origin + v_up * 8 + v_right * (h % 2 ? 400 : -400), 30);
				v0 = E(p)->origin + (G->v_up * 8.0f);
				t0 = qc::mod(h, 2.0f) != 0.0f;
				if (QI(t0))
				{
					ternary_77517 = 400.0f;
				}
				else
				{
					ternary_77517 = -400.0f;
				}
				qc::VR_PPT_Hit(p, v0 + (G->v_right * ternary_77517), 30.0f);
				// VR_PP_Frame(p);
				qc::VR_PP_Frame(p);
				// }
				h = h + 1.0f;
			}
		}
		// else if(vr_ppt_g0)
		if (G->vr_ppt_g0)
		{
			// VR_AgArmor_Break(vr_ppt_g0, 0);
			qc::VR_AgArmor_Break(G->vr_ppt_g0, 0.0f);
			// VR_AgArmor_Break(vr_ppt_g0, 3);
			qc::VR_AgArmor_Break(G->vr_ppt_g0, 3.0f);
			// VR_AgArmor_Break(vr_ppt_g0, 4);
			qc::VR_AgArmor_Break(G->vr_ppt_g0, 4.0f);
			// VR_AgArmor_Break(vr_ppt_g0, 7);
			qc::VR_AgArmor_Break(G->vr_ppt_g0, 7.0f);
			// VR_AgArmor_Break(vr_ppt_g0, 8);
			qc::VR_AgArmor_Break(G->vr_ppt_g0, 8.0f);
		}
		// dprint(sprintf("ppshot: split %g: %g plates split so far, %g debris made\n", k, vr_ar_split_made, vr_ar_debris_made));
s298797:
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(59592, "ppshot: split %g: %g plates split so far, %g debris made\n"), k, G->vr_ar_split_made, G->vr_ar_debris_made));
		// VR_PPT_To(1, rint(1.5 * 72));
		F(OFS_RETURN) = qbi::rint(108.0f);
		qc::VR_PPT_To(1.0f, F(OFS_RETURN));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_s == 6)
	if (G->vr_ppt_s == 6.0f)
	{
		// float view = k % 3 == 0 ? 2 : k % 3 == 1 ? 5 : 4;
		t0 = qc::mod(k, 3.0f) == 0.0f;
		if (QI(t0))
		{
			ternary_77519 = 2.0f;
		}
		else
		{
			t0 = qc::mod(k, 3.0f) == 1.0f;
			if (QI(t0))
			{
				ternary_77520 = 5.0f;
			}
			else
			{
				ternary_77520 = 4.0f;
			}
			ternary_77519 = ternary_77520;
		}
		view = ternary_77519;
		// localcmd(view == 4 ? "vr_agarmor_headcam 4 26 0 17\n" : sprintf("vr_agarmor_headcam %g 30 0 0 %g\n", view, view == 2 ? 2 : 1));
		if (view == 4.0f)
		{
			ternary_77521 = QSTR(59593, "vr_agarmor_headcam 4 26 0 17\n");
		}
		else
		{
			if (view == 2.0f)
			{
				ternary_77522 = 2.0f;
			}
			else
			{
				ternary_77522 = 1.0f;
			}
			ternary_77521 = QBUILTINI(qb::sprintf, QSTR(59594, "vr_agarmor_headcam %g 30 0 0 %g\n"), view, ternary_77522);
		}
		QBUILTIN(qb::localcmd, ternary_77521);
		// VR_PPT_To(1, 3);
		qc::VR_PPT_To(1.0f, 3.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_s == 1)
	if (G->vr_ppt_s == 1.0f)
	{
		// localcmd("screenshot\n");
		QBUILTIN(qb::localcmd, QSTR(58257, "screenshot\n"));
		// VR_PPT_To(2, 4);
		qc::VR_PPT_To(2.0f, 4.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_s == 2)
	if (G->vr_ppt_s == 2.0f)
	{
		// vr_ppt_shot = vr_ppt_shot + 1;
		G->vr_ppt_shot = G->vr_ppt_shot + 1.0f;
		// VR_PPT_To(0, 0);
		qc::VR_PPT_To(0.0f, 0.0f);
		// if(vr_ppt_shot >= n)
		if (G->vr_ppt_shot >= n)
		{
			// VR_PPT_LookClean();
			qc::VR_PPT_LookClean();
			// VR_PPT_Set(p, 0, 0);
			qc::VR_PPT_Set(p, 0.0f, 0.0f);
			// localcmd(vr_ppt_on == 17 ? "vr_mock_camera; vr_agarmor_bend 0; vr_agarmor_headcam 0; vr_eyeshot 0\n" : "vr_mock_camera\n");
			if (G->vr_ppt_on == 17.0f)
			{
				ternary_77523 = QSTR(59595, "vr_mock_camera; vr_agarmor_bend 0; vr_agarmor_headcam 0; vr_...");
			}
			else
			{
				ternary_77523 = QSTR(59559, "vr_mock_camera\n");
			}
			QBUILTIN(qb::localcmd, ternary_77523);
			// bprint("ppshot: done\n");
			QBUILTIN(qb::bprint, QSTR(59564, "ppshot: done\n"));
			// vr_ppt_on = 0;
			G->vr_ppt_on = 0.0f;
		}
		// };
	}
s298880:
	QCPP_LEAVE(); return;
}

// vr_playerplates_test.qc:798
void VR_PPT_Live (int p)
{
	QCPP_ENTERF(4215, 1);
	glm::vec3 v0;
	// if(vr_ppt_g0) { setorigin(vr_ppt_g0, [vr_ppt_at0_x, vr_ppt_at0_y, vr_ppt_g0.origin_z]); }
	if (G->vr_ppt_g0)
	{
		v0.x = G->vr_ppt_at0.x;
		v0.y = G->vr_ppt_at0.y;
		v0.z = E(G->vr_ppt_g0)->origin.z;
		QBUILTIN(qb::setorigin, G->vr_ppt_g0, v0);
	}
	// if(vr_ppt_g1) { setorigin(vr_ppt_g1, [vr_ppt_at1_x, vr_ppt_at1_y, vr_ppt_g1.origin_z]); }
	if (G->vr_ppt_g1)
	{
		v0.x = G->vr_ppt_at1.x;
		v0.y = G->vr_ppt_at1.y;
		v0.z = E(G->vr_ppt_g1)->origin.z;
		QBUILTIN(qb::setorigin, G->vr_ppt_g1, v0);
	}
	// if(vr_ppt_g2) { setorigin(vr_ppt_g2, [vr_ppt_at2_x, vr_ppt_at2_y, vr_ppt_g2.origin_z]); }
	if (G->vr_ppt_g2)
	{
		v0.x = G->vr_ppt_at2.x;
		v0.y = G->vr_ppt_at2.y;
		v0.z = E(G->vr_ppt_g2)->origin.z;
		QBUILTIN(qb::setorigin, G->vr_ppt_g2, v0);
	}
	// if(vr_ppt_wait > 0)
	if (G->vr_ppt_wait > 0.0f)
	{
		// vr_ppt_wait = vr_ppt_wait - 1;
		G->vr_ppt_wait = G->vr_ppt_wait - 1.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_ppt_s == 0)
	if (G->vr_ppt_s == 0.0f)
	{
		// vr_ppt_g0 = VR_PPT_LookWearer(p, 0, 1, -80, 200);
		G->vr_ppt_g0 = qc::VR_PPT_LookWearer(p, 0.0f, 1.0f, -80.0f, 200.0f);
		// vr_ppt_g1 = VR_PPT_LookWearer(p, 1, 1, 0, 200);
		G->vr_ppt_g1 = qc::VR_PPT_LookWearer(p, 1.0f, 1.0f, 0.0f, 200.0f);
		// vr_ppt_g2 = VR_PPT_LookWearer(p, 3, 1, 80, 200);
		G->vr_ppt_g2 = qc::VR_PPT_LookWearer(p, 3.0f, 1.0f, 80.0f, 200.0f);
		// vr_ppt_at0 = vr_ppt_g0.origin;
		G->vr_ppt_at0 = E(G->vr_ppt_g0)->origin;
		// vr_ppt_at1 = vr_ppt_g1.origin;
		G->vr_ppt_at1 = E(G->vr_ppt_g1)->origin;
		// vr_ppt_at2 = vr_ppt_g2.origin;
		G->vr_ppt_at2 = E(G->vr_ppt_g2)->origin;
		// vr_ppt_samples = 0;
		G->vr_ppt_samples = 0.0f;
		// VR_PPT_To(1, 72);
		qc::VR_PPT_To(1.0f, 72.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// localcmd("vr_agarmor_pop_sample\n");
	QBUILTIN(qb::localcmd, QSTR(59597, "vr_agarmor_pop_sample\n"));
	// vr_ppt_samples = vr_ppt_samples + 1;
	G->vr_ppt_samples = G->vr_ppt_samples + 1.0f;
	// VR_PPT_To(1, 6);
	qc::VR_PPT_To(1.0f, 6.0f);
	// if(vr_ppt_samples >= 80)
	if (G->vr_ppt_samples >= 80.0f)
	{
		// VR_PPT_LookClean();
		qc::VR_PPT_LookClean();
		// localcmd("vr_agarmor_pop_report\n");
		QBUILTIN(qb::localcmd, QSTR(59598, "vr_agarmor_pop_report\n"));
		// vr_ppt_on = 0;
		G->vr_ppt_on = 0.0f;
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_playerplates_test.qc:831
void VR_PP_TestFrame ()
{
	QCPP_ENTERF(4216, 2);
	float ask, ternary, ternary_77485, ternary_77486, mask, ternary_77488, begun, ternary_77490, told, t0;
	int p, t1;
	// float ask = cvar_hget(cvarh_vr_pp_test);
	ask = qbi::cvar_hget(G->cvarh_vr_pp_test);
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53476, "player"));
	// if(ask && p) // (the request kept for when the player is in: `map x; vr_pp_test n` asks in the level's first frames)
	if (ask && QF(p))
	{
		// cvar_set("vr_pp_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(52792, "vr_pp_test"), QSTR(53518, "0"));
		// if(ask == 1)
		if (ask == 1.0f)
		{
			// VR_Test_BeginFlags("pptest", VR_TEST_LOUD);
			qc::VR_Test_BeginFlags(QSTR(59599, "pptest"), G->TRUE_);
			// vr_ppt_on = 1;
			G->vr_ppt_on = 1.0f;
			// vr_ppt_god = p.flags & FL_GODMODE;
			G->vr_ppt_god = (float)((int)E(p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
			// vr_ppt_invinc = p.invincible_finished;
			G->vr_ppt_invinc = E(p)->invincible_finished;
			// if(vr_ppt_god || vr_ppt_invinc > time)
			if (G->vr_ppt_god || (G->vr_ppt_invinc > G->time))
			{
				// bprint(sprintf("pptest: god mode (%g) and the Pentagram (%g s) off for the test\n", vr_ppt_god ? 1 : 0, max(0, vr_ppt_invinc - time)));
				if (G->vr_ppt_god != 0.0f)
				{
					ternary = 1.0f;
				}
				else
				{
					ternary = 0.0f;
				}
				F(OFS_RETURN) = qbi::max_(0.0f, G->vr_ppt_invinc - G->time);
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59600, "pptest: god mode (%g) and the Pentagram (%g s) off for the t..."), ternary, F(OFS_RETURN)));
			}
			// p.flags = p.flags - vr_ppt_god;
			QSETF(p, fld::flags, 298997, E(p)->flags - G->vr_ppt_god);
			// p.invincible_finished = 0;
			QSETF(p, fld::invincible_finished, 298999, 0.0f);
			// VR_PPT_To(0, 110);
			qc::VR_PPT_To(0.0f, 110.0f);
		}
		// if(ask == 2)
		if (ask == 2.0f)
		{
			// VR_Test_BeginFlags("ppsave", VR_TEST_LOUD);
			qc::VR_Test_BeginFlags(QSTR(59601, "ppsave"), G->TRUE_);
			// VR_PPT_Crooked(p);
			qc::VR_PPT_Crooked(p);
			// p.vr_pp_type = 3;
			QSETF(p, fld::vr_pp_type, 299011, 3.0f);
			// vr_ppt_begun = VR_PPT_Client(p, 14);
			G->vr_ppt_begun = qc::VR_PPT_Client(p, 14.0f);
			// bprint(sprintf("ppsave: saving mask %g, armour %g\n", vr_ppt_mask, p.armorvalue));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59602, "ppsave: saving mask %g, armour %g\n"), G->vr_ppt_mask, E(p)->armorvalue));
			// localcmd("wait; wait; save pp_test; wait; vr_pp_test 20\n");
			QBUILTIN(qb::localcmd, QSTR(59603, "wait; wait; save pp_test; wait; vr_pp_test 20\n"));
		}
		// if(ask == 20)
		if (ask == 20.0f)
		{
			// VR_PPT_Set(p, 1, 3);
			qc::VR_PPT_Set(p, 1.0f, 3.0f);
			// VR_PP_Frame(p);
			qc::VR_PP_Frame(p);
			// VR_Test_Check(p.vr_pp_mask != vr_ppt_mask, sprintf("after the save the pieces are others (%g)", p.vr_pp_mask));
			t0 = E(p)->vr_pp_mask != G->vr_ppt_mask;
			QBUILTIN(qb::sprintf, QSTR(59604, "after the save the pieces are others (%g)"), E(p)->vr_pp_mask);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// localcmd("load pp_test; wait; vr_pp_test 21\n");
			QBUILTIN(qb::localcmd, QSTR(59605, "load pp_test; wait; vr_pp_test 21\n"));
		}
		// if(ask == 21)
		if (ask == 21.0f)
		{
			// vr_ppt_on = 21;
			G->vr_ppt_on = 21.0f;
			// VR_PPT_To(0, 3);
			qc::VR_PPT_To(0.0f, 3.0f);
		}
		// if(ask == 3)
		if (ask == 3.0f)
		{
			// VR_Test_BeginFlags("pplevel", VR_TEST_LOUD);
			qc::VR_Test_BeginFlags(QSTR(59606, "pplevel"), G->TRUE_);
			// VR_PPT_Crooked(p);
			qc::VR_PPT_Crooked(p);
			// cvar_set("scratch1", ftos(vr_ppt_mask));
			QBUILTIN(qb::ftos, G->vr_ppt_mask);
			QBUILTIN(qb::cvar_set, QSTR(51096, "scratch1"), F(OFS_RETURN));
			// cvar_set("scratch2", ftos(VR_PPT_Client(p, 14)));
			QBUILTIN(qb::ftos, qc::VR_PPT_Client(p, 14.0f));
			QBUILTIN(qb::cvar_set, QSTR(51097, "scratch2"), F(OFS_RETURN));
			// bprint(sprintf("pplevel: leaving with mask %g, armour %g\n", vr_ppt_mask, p.armorvalue));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59607, "pplevel: leaving with mask %g, armour %g\n"), G->vr_ppt_mask, E(p)->armorvalue));
			// localcmd("wait; wait; changelevel e1m1; wait; vr_pp_test 30\n");
			QBUILTIN(qb::localcmd, QSTR(59608, "wait; wait; changelevel e1m1; wait; vr_pp_test 30\n"));
		}
		// if(ask == 30)
		if (ask == 30.0f)
		{
			// VR_Test_BeginFlags("pplevel", VR_TEST_LOUD);
			qc::VR_Test_BeginFlags(QSTR(59606, "pplevel"), G->TRUE_);
			// vr_ppt_on = 30;
			G->vr_ppt_on = 30.0f;
			// VR_PPT_To(0, 3);
			qc::VR_PPT_To(0.0f, 3.0f);
		}
		// if(ask == 5 || ask == 6 || ask == 7)
		t0 = (ask == 5.0f) || (ask == 6.0f);
		if (t0 || (ask == 7.0f))
		{
			// VR_PPT_Set(p, 3, ask == 5 ? 200 : ask == 6 ? 100 : 1);
			if (ask == 5.0f)
			{
				ternary_77485 = 200.0f;
			}
			else
			{
				if (ask == 6.0f)
				{
					ternary_77486 = 100.0f;
				}
				else
				{
					ternary_77486 = 1.0f;
				}
				ternary_77485 = ternary_77486;
			}
			qc::VR_PPT_Set(p, 3.0f, ternary_77485);
			// bprint(sprintf("pp: armour %g (Debug > Tests)\n", p.armorvalue));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59609, "pp: armour %g (Debug > Tests)\n"), E(p)->armorvalue));
		}
		// if(ask == 8 || ask == 9 || ask == 10 || ask == 11 || ask == 12 || ask == 13 || ask == 14 || ask == 15 || ask == 16 || ask == 17)
		t0 = (ask == 8.0f) || (ask == 9.0f);
		t0 = t0 || (ask == 10.0f);
		t0 = t0 || (ask == 11.0f);
		t0 = t0 || (ask == 12.0f);
		t0 = t0 || (ask == 13.0f);
		t0 = t0 || (ask == 14.0f);
		t0 = t0 || (ask == 15.0f);
		t0 = t0 || (ask == 16.0f);
		if (t0 || (ask == 17.0f))
		{
			// vr_ppt_on = ask;
			G->vr_ppt_on = ask;
			// vr_ppt_shot = 0;
			G->vr_ppt_shot = 0.0f;
			// VR_PPT_To(0, 110);
			qc::VR_PPT_To(0.0f, 110.0f);
		}
		// if(!vr_ppt_on || !p)
	}
	if ((!G->vr_ppt_on) || QCPP_ENOT(p))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_ppt_on == 1)
	if (G->vr_ppt_on == 1.0f)
	{
		// VR_PPT_Main(p);
		qc::VR_PPT_Main(p);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_on == 14)
	if (G->vr_ppt_on == 14.0f)
	{
		// VR_PPT_Live(p);
		qc::VR_PPT_Live(p);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_on == 10 || vr_ppt_on == 11 || vr_ppt_on == 12 || vr_ppt_on == 13 || vr_ppt_on == 15 || vr_ppt_on == 16 || vr_ppt_on == 17)
	t0 = (G->vr_ppt_on == 10.0f) || (G->vr_ppt_on == 11.0f);
	t0 = t0 || (G->vr_ppt_on == 12.0f);
	t0 = t0 || (G->vr_ppt_on == 13.0f);
	t0 = t0 || (G->vr_ppt_on == 15.0f);
	t0 = t0 || (G->vr_ppt_on == 16.0f);
	if (t0 || (G->vr_ppt_on == 17.0f))
	{
		// VR_PPT_Look(p);
		qc::VR_PPT_Look(p);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_on == 8 || vr_ppt_on == 9)
	if ((G->vr_ppt_on == 8.0f) || (G->vr_ppt_on == 9.0f))
	{
		// VR_PPT_Shots(p);
		qc::VR_PPT_Shots(p);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(vr_ppt_on == 21 || vr_ppt_on == 30)
	if ((G->vr_ppt_on == 21.0f) || (G->vr_ppt_on == 30.0f))
	{
		// if(vr_ppt_wait > 0)
		if (G->vr_ppt_wait > 0.0f)
		{
			// vr_ppt_wait = vr_ppt_wait - 1;
			G->vr_ppt_wait = G->vr_ppt_wait - 1.0f;
			// return;
			QCPP_LEAVE(); return;
		}
		// float mask = vr_ppt_on == 21 ? vr_ppt_mask : cvar_hget(cvarh_scratch1);
		if (G->vr_ppt_on == 21.0f)
		{
			ternary_77488 = G->vr_ppt_mask;
		}
		else
		{
			ternary_77488 = qbi::cvar_hget(G->cvarh_scratch1);
		}
		mask = ternary_77488;
		// float begun = vr_ppt_on == 21 ? vr_ppt_begun : cvar_hget(cvarh_scratch2);
		if (G->vr_ppt_on == 21.0f)
		{
			ternary_77490 = G->vr_ppt_begun;
		}
		else
		{
			ternary_77490 = qbi::cvar_hget(G->cvarh_scratch2);
		}
		begun = ternary_77490;
		// float told = VR_PPT_Client(p, 1);
		told = qc::VR_PPT_Client(p, 1.0f);
		// if(vr_ppt_s == 0 && told != mask && time - vr_ppt_t0 < VR_PPT_GIVEUP)
		t1 = QI(told != mask);
		t0 = (G->vr_ppt_s == 0.0f) && QF(t1);
		if (QI(t0))
		{
			t1 = QI((G->time - G->vr_ppt_t0) < G->MOVETYPE_BOUNCE_);
		}
		if (t0 && QF(t1))
		{
			// return; // (the client's not told yet)
			QCPP_LEAVE(); return;
		}
		// if(vr_ppt_s == 0)
		if (G->vr_ppt_s == 0.0f)
		{
			// VR_PPT_To(1, 10);
			qc::VR_PPT_To(1.0f, 10.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// VR_Test_Check(p.vr_pp_mask == mask, sprintf("the very pieces kept (%g, was %g; armour %g)", p.vr_pp_mask, mask, p.armorvalue));
		t0 = E(p)->vr_pp_mask == mask;
		QBUILTIN(qb::sprintf, QSTR(59610, "the very pieces kept (%g, was %g; armour %g)"), E(p)->vr_pp_mask, mask, E(p)->armorvalue);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(p.vr_pp_type == 3 && VR_PPT_Client(p, 0) == 3, sprintf("the colour kept (%g)", p.vr_pp_type));
		t0 = E(p)->vr_pp_type == 3.0f;
		if (QI(t0))
		{
			t1 = QI(qc::VR_PPT_Client(p, 0.0f) == 3.0f);
		}
		t0 = t0 && QF(t1);
		QBUILTIN(qb::sprintf, QSTR(59611, "the colour kept (%g)"), E(p)->vr_pp_type);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(told == mask, sprintf("the client told (%g)", told));
		t0 = told == mask;
		QBUILTIN(qb::sprintf, QSTR(59612, "the client told (%g)"), told);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(VR_PPT_Client(p, 14) == begun && VR_PPT_Client(p, 11) == 0, sprintf("no morph for it (begun %g, was %g; coming %g)", VR_PPT_Client(p, 14), begun, 
		t0 = qc::VR_PPT_Client(p, 14.0f) == begun;
		if (QI(t0))
		{
			t1 = QI(qc::VR_PPT_Client(p, 11.0f) == 0.0f);
		}
		t0 = t0 && QF(t1);
		F(OFS_RETURN) = qc::VR_PPT_Client(p, 14.0f);
		t1 = QI(F(OFS_RETURN));
		F(OFS_RETURN) = qc::VR_PPT_Client(p, 11.0f);
		QBUILTIN(qb::sprintf, QSTR(59613, "no morph for it (begun %g, was %g; coming %g)"), t1, begun, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(VR_PPT_Client(p, 10) == mask, sprintf("drawn (%g)", VR_PPT_Client(p, 10)));
		t0 = qc::VR_PPT_Client(p, 10.0f) == mask;
		F(OFS_RETURN) = qc::VR_PPT_Client(p, 10.0f);
		QBUILTIN(qb::sprintf, QSTR(59614, "drawn (%g)"), F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// vr_ppt_on = 0;
		G->vr_ppt_on = 0.0f;
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_PPT_To ()
{
	float *const qg = qcvm->globals;
	qc::VR_PPT_To (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_PPT_Client ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PPT_Client (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_PPT_Set ()
{
	float *const qg = qcvm->globals;
	qc::VR_PPT_Set (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_PPT_CleanDebris ()
{
	float *const qg = qcvm->globals;
	qc::VR_PPT_CleanDebris ();
	QCPP_DONEG();
}
void VR_PPT_Hit ()
{
	float *const qg = qcvm->globals;
	qc::VR_PPT_Hit (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_PPT_Counts ()
{
	float *const qg = qcvm->globals;
	qc::VR_PPT_Counts (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PPT_Hits ()
{
	float *const qg = qcvm->globals;
	qc::VR_PPT_Hits (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PPT_Absorb ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PPT_Absorb (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_PPT_Pick ()
{
	float *const qg = qcvm->globals;
	qc::VR_PPT_Pick (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_PPT_Main ()
{
	float *const qg = qcvm->globals;
	qc::VR_PPT_Main (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PPT_Crooked ()
{
	float *const qg = qcvm->globals;
	qc::VR_PPT_Crooked (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PPT_Shots ()
{
	float *const qg = qcvm->globals;
	qc::VR_PPT_Shots (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PPT_LookClean ()
{
	float *const qg = qcvm->globals;
	qc::VR_PPT_LookClean ();
	QCPP_DONEG();
}
void VR_PPT_Halves ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_PPT_Halves (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void VR_PPT_LookWearer ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_PPT_LookWearer (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void VR_PPT_Look ()
{
	float *const qg = qcvm->globals;
	qc::VR_PPT_Look (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PPT_Live ()
{
	float *const qg = qcvm->globals;
	qc::VR_PPT_Live (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_PP_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_PP_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
