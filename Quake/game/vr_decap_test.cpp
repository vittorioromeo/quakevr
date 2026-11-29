// vr_decap_test.cpp -- the game code of QuakeC's vr_decap_test.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int QVR_DECAP_SHOTGUN_ = 619;
constexpr int QVR_DECAP_SSG_ = 634;
constexpr int QVR_DECAP_LIGHTNING_ = 635;
constexpr int parm0 = 4;
constexpr int parm1 = 7;
constexpr int parm2 = 10;
constexpr int return_ = 1;
constexpr int VR_DECAP_PLAYER_LENGTH_ = 720;
constexpr int TRUE_ = 617;
constexpr int world = 30;
constexpr int v_forward = 59;
constexpr int xHeadForward = 12252;
constexpr int xHeadUp = 12253;
constexpr int cvarh_vr_decap_poptest_dist = 2202;
constexpr int self = 28;
constexpr int FALSE_ = 616;
constexpr int parm3 = 13;
constexpr int trace_startsolid = 69;
constexpr int trace_ent = 78;
constexpr int trace_fraction = 70;
constexpr int cvarh_vr_decap_poptest_body = 2201;
constexpr int cvarh_vr_decap_poptest_wid = 2204;
constexpr int parm4 = 16;
constexpr int parm5 = 19;
constexpr int parm6 = 22;
constexpr int parm7 = 25;
constexpr int time = 31;
constexpr int cvarh_vr_carry_throw_damage = 2040;
constexpr int vr_decap_pops = 14711;
constexpr int other = 29;
constexpr int vr_decap_rolls = 14777;
constexpr int cvarh_vr_decap_poptest_n = 2203;
constexpr int vr_poptest_spread = 14786;
constexpr int vr_decap_ent = 14695;
constexpr int vr_decap_time = 14697;
constexpr int vr_sgib_blastserial = 9241;
constexpr int vr_decap_chance = 14698;
} // namespace g
namespace fld
{
constexpr int mh_thing = 1181;
constexpr int mh_wid = 1182;
constexpr int mh_kind = 1356;
constexpr int mh_speed = 1169;
constexpr int mh_free = 1324;
constexpr int mh_grip = 1265;
constexpr int mh_far = 1271;
constexpr int mh_near = 1262;
constexpr int mh_rgrip = 1277;
constexpr int mh_rfar = 1280;
constexpr int mh_rnear = 1274;
constexpr int mh_vgrip = 1289;
constexpr int mh_vfar = 1292;
constexpr int mh_vnear = 1286;
constexpr int mh_c_pos = 1366;
constexpr int mh_c_dir = 1369;
constexpr int mh_c_ent = 1365;
constexpr int mh_c_f = 1376;
constexpr int mh_bfrom = 1331;
constexpr int damage_weapon = 729;
constexpr int angles_y = 20;
constexpr int origin = 10;
constexpr int view_ofs = 62;
constexpr int health = 48;
constexpr int takedamage = 59;
constexpr int velocity = 16;
constexpr int owner = 95;
constexpr int throwhit = 612;
constexpr int carry_thrown = 1107;
constexpr int throwdmgspeed = 617;
constexpr int classname = 28;
constexpr int netname = 74;
constexpr int vr_headless = 1043;
constexpr int vr_gib = 554;
constexpr int angles = 19;
constexpr int frame = 30;
constexpr int vr_decap_bserial = 2239;
constexpr int vr_decap_bn = 2245;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int vr_rigid = 348;
constexpr int vr_sgib = 562;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int error = 9;
constexpr int nextent = 41;
constexpr int hitmodel_target = 209;
constexpr int hitmodel_segment = 210;
constexpr int bprint = 21;
constexpr int makevectors = 2;
constexpr int strcat = 9630;
constexpr int spawn = 13;
constexpr int vectoangles = 44;
constexpr int setorigin = 3;
constexpr int ragdollheld = 174;
constexpr int remove = 14;
constexpr int find = 17;
constexpr int isragdoll = 149;
constexpr int ragdollcut = 181;
constexpr int cvar_set = 49;
} // namespace qb
} // namespace

namespace qc
{

// vr_decap_test.qc:165
void ArrayGet_lengths (float __indexg)
{
	QCPP_ENTERF(24862, 2);
	constexpr int l_lengths = 77483;
	// float lengths[12] = {1, 2, 3, 3.5, 5, 7, 9, 11, 13, 14.5, 15, 25};
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 7.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG(l_lengths); return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG(l_lengths + 1); return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG(l_lengths + 2); return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(l_lengths + 3); return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG(l_lengths + 4); return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG(l_lengths + 5); return;
			}
		}
		if (__indexg < 10.0f)
		{
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG(l_lengths + 6); return;
			}
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG(l_lengths + 7); return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG(l_lengths + 8); return;
			}
		}
		if (__indexg < 10.0f)
		{
			QCPP_RETURNG(l_lengths + 9); return;
		}
		if (__indexg < 11.0f)
		{
			QCPP_RETURNG(l_lengths + 10); return;
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG(l_lengths + 11); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76581, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 12.0f));
	QCPP_RETURNG(l_lengths + 11); return;
}


// vr_decap_test.qc:7
int VR_Decap_TestTarget (float xLive)
{
	QCPP_ENTERF(3390, 3);
	float bestDist, ternary, d, t0, t1;
	int ternary_77487 = I(77487); // (read before written on a path: the VM's slot)
	int best, e;
	// entity best = world;
	best = G->world;
	// float bestDist = vr_gore_test_only != world ? 999999 : 400;
	if (G->vr_gore_test_only != G->world)
	{
		ternary = 999999.0f;
	}
	else
	{
		ternary = 400.0f;
	}
	bestDist = ternary;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(!(e.flags & FL_MONSTER) || e.vr_gib || e.vr_headless || (xLive ? e.health <= 0 : e.health > 0) ||
		t0 = (!(float)((int)E(e)->flags & (int)G->FL_MONSTER_)) || E(e)->vr_gib;
		t1 = E(e)->vr_headless;
		t0 = t0 || t1;
		if (!QI(t0))
		{
			if (xLive != 0.0f)
			{
				t1 = E(e)->health;
				ternary_77487 = QI(t1 <= 0.0f);
			}
			else
			{
				t1 = E(e)->health;
				ternary_77487 = QI(t1 > 0.0f);
			}
		}
		t0 = t0 || QF(ternary_77487);
		if (!QI(t0))
		{
			// (vr_gore_test_only != world && e != vr_gore_test_only))
			t1 = (G->vr_gore_test_only != G->world) && (e != G->vr_gore_test_only);
		}
		if (t0 || t1)
		{
			// continue;
			// float d = vlen(e.origin - self.origin);
		}
		else
		{
			d = qbi::vlen(E(e)->origin - E(G->self)->origin);
			// if(d < bestDist)
			if (d < bestDist)
			{
				// best = e;
				best = e;
				// bestDist = d;
				bestDist = d;
			}
			// }
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// return best;
	return QRET(best);
}

// vr_decap_test.qc:30
void VR_Decap_TestBlow (glm::vec3 xAt, float xThing, float xKind, float xF, float xAlong, float xSpeed)
{
	QCPP_ENTERF(3391, 2);
	float len;
	int b, t6;
	glm::vec3 toward, axis, eye, way, v, v0;
	// entity b = VR_Blow(cVR_MainHand);
	b = qc::VR_Blow(G->TRUE_);
	// vector toward = xAt - self.origin;
	toward = xAt - E(G->self)->origin;
	// toward_z = 0;
	toward.z = 0.0f;
	// toward = normalize(toward);
	toward = qbi::normalize(toward);
	// axis_x = -toward_y;
	axis.x = 0.0f - toward.y;
	// axis_y = toward_x;
	axis.y = toward.x;
	// axis_z = 0;
	axis.z = 0.0f;
	// float len = 30;
	len = 30.0f;
	// b.mh_thing = xThing;
	QSETF(b, fld::mh_thing, 230573, xThing);
	// b.mh_wid = WID_SWORD;
	QSETF(b, fld::mh_wid, 230575, 13.0f);
	// if(xThing == VR_MTHING_AXE)
	if (xThing == G->VR_ATT_DAGGER_)
	{
		// b.mh_wid = WID_AXE;
		QSETF(b, fld::mh_wid, 230579, 2.0f);
		// else if(xThing == VR_MTHING_SAW)
	}
	else if (xThing == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// b.mh_wid = WID_CHAINSAW;
		QSETF(b, fld::mh_wid, 230584, 14.0f);
	}
	// b.mh_kind = xKind;
	QSETF(b, fld::mh_kind, 230586, xKind);
	// b.mh_speed = xSpeed;
	QSETF(b, fld::mh_speed, 230588, xSpeed);
	// b.mh_free = 0;
	QSETF(b, fld::mh_free, 230590, 0.0f);
	// b.mh_grip = xAt - axis * (len * xF);
	v0 = xAt - (axis * (len * xF));
	QSETV3(b, fld::mh_grip, 230595, v0);
	// b.mh_far = b.mh_grip + axis * len;
	QSETV3(b, fld::mh_far, 230600, E(b)->mh_grip + (axis * len));
	// b.mh_near = b.mh_grip - axis * 6;
	QSETV3(b, fld::mh_near, 230605, E(b)->mh_grip - (axis * 6.0f));
	// vector eye = self.origin + self.view_ofs;
	eye = E(G->self)->origin + E(G->self)->view_ofs;
	// b.mh_rgrip = VR_Blow_ToPlaySpace(b.mh_grip - eye) * (1 / VRMetersToUnits());
	v0 = qc::VR_Blow_ToPlaySpace(E(b)->mh_grip - eye);
	t6 = QI(1.0f / qc::VRMetersToUnits());
	v0 = v0 * QF(t6);
	QSETV3(b, fld::mh_rgrip, 230617, v0);
	// b.mh_rfar = VR_Blow_ToPlaySpace(b.mh_far - eye) * (1 / VRMetersToUnits());
	v0 = qc::VR_Blow_ToPlaySpace(E(b)->mh_far - eye);
	t6 = QI(1.0f / qc::VRMetersToUnits());
	v0 = v0 * QF(t6);
	QSETV3(b, fld::mh_rfar, 230626, v0);
	// b.mh_rnear = VR_Blow_ToPlaySpace(b.mh_near - eye) * (1 / VRMetersToUnits());
	v0 = qc::VR_Blow_ToPlaySpace(E(b)->mh_near - eye);
	t6 = QI(1.0f / qc::VRMetersToUnits());
	v0 = v0 * QF(t6);
	QSETV3(b, fld::mh_rnear, 230635, v0);
	// vector way = normalize(toward * (1 - xAlong) + axis * xAlong);
	way = qbi::normalize((toward * (1.0f - xAlong)) + (axis * xAlong));
	// vector v = VR_Blow_ToPlaySpace(way) * xSpeed;
	v = qc::VR_Blow_ToPlaySpace(way) * xSpeed;
	// b.mh_vgrip = v;
	QSETV3(b, fld::mh_vgrip, 230646, v);
	// b.mh_vfar = v;
	QSETV3(b, fld::mh_vfar, 230648, v);
	// b.mh_vnear = v;
	QSETV3(b, fld::mh_vnear, 230650, v);
	// b.mh_c_pos = xAt;
	QSETV3(b, fld::mh_c_pos, 230652, xAt);
	// b.mh_c_dir = way;
	QSETV3(b, fld::mh_c_dir, 230654, way);
	// b.mh_c_ent = world;
	QSETI(b, fld::mh_c_ent, 230656, G->world);
	// b.mh_c_f = xF;
	QSETF(b, fld::mh_c_f, 230658, xF);
	// b.mh_bfrom = 0;
	QSETF(b, fld::mh_bfrom, 230660, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// vr_decap_test.qc:79
float VR_Decap_TestSweep (int m, glm::vec3)
{
	QCPP_ENTERF(3392, 2);
	float t1 = F(82753); // (read before written on a path: the VM's slot)
	float best, k, t, ternary, t0;
	int b;
	glm::vec3 way, p, v0, v1;
	// entity b = VR_Blow(cVR_MainHand);
	b = qc::VR_Blow(G->TRUE_);
	// VR_Melee_LayoutOf(b);
	qc::VR_Melee_LayoutOf(b);
	// vector way = b.mh_c_dir;
	way = E(b)->mh_c_dir;
	// if(!VR_Blow_Strikable(m) || !VR_Melee_BoxTarget(m))
	t0 = !qc::VR_Blow_Strikable(m);
	if (!QI(t0))
	{
		t1 = !qc::VR_Melee_BoxTarget(m);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// float best = 2;
	best = 2.0f;
	// for(float k = 0; k < vr_mpt_n; k++)
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(k < G->vr_mpt_n)) break;
		// vector p = b.mh_grip + (b.mh_far - b.mh_grip) * vr_mpt_f[k];
		v0 = E(b)->mh_grip;
		v1 = E(b)->mh_far - E(b)->mh_grip;
		v1 = v1 * (qc::ArrayGet_vr_mpt_f(k), F(OFS_RETURN));
		p = v0 + v1;
		// float t = hitmodel_target(m) ? hitmodel_segment(m, p - way * 10, p + way * 10, VR_MELEE_RADIUS, HITCLASS_MELEE) : 0;
		t0 = QBUILTINF(qb::hitmodel_target, m) != 0.0f;
		if (QI(t0))
		{
			t0 = QBUILTINF(qb::hitmodel_segment, m, p - (way * 10.0f), p + (way * 10.0f), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->VR_ATT_DAGGER_);
			ternary = t0;
		}
		else
		{
			ternary = 0.0f;
		}
		t = ternary;
		// if(t >= 0 && t < best && VR_Melee_Strikes(vr_mpt_kind[k]))
		t0 = (t >= 0.0f) && (t < best);
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_Melee_Strikes((qc::ArrayGet_vr_mpt_kind(k), F(OFS_RETURN)));
		}
		if (t0 && F(OFS_RETURN))
		{
			// best = t;
			best = t;
			// b.mh_c_pos = p - way * 10 + way * (20 * t);
			v0 = (p - (way * 10.0f)) + (way * (20.0f * t));
			QSETV3(b, fld::mh_c_pos, 230726, v0);
		}
		// }
		k = k + 1.0f;
	}
	// return best <= 1;
	return QRET(best <= 1.0f);
}

// vr_decap_test.qc:104
void VR_Decap_TestShot (float xWeapon, glm::vec3 xAt)
{
	QCPP_ENTERF(3393, 5);
	float ternary, ternary_77499;
	glm::vec3 src, dir, spread, ternary_77496, v0;
	// vector src = self.origin + self.view_ofs;
	src = E(G->self)->origin + E(G->self)->view_ofs;
	// if(vr_gore_test_only != world)
	if (G->vr_gore_test_only != G->world)
	{
		// src = xAt + normalize(src - xAt) * 24; // (a crowd's: from just before it, not through the others)
		v0 = qbi::normalize(src - xAt) * 24.0f;
		src = xAt + v0;
	}
	// vector dir = normalize(xAt - src);
	dir = qbi::normalize(xAt - src);
	// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', dir);
	qc::VR_Hit_Begin(G->AID_LAVA_NAILS_, G->TRUE_, glm::vec3(0.0f, 0.0f, 0.0f), dir);
	// vr_decap_weapon = xWeapon;
	G->vr_decap_weapon = xWeapon;
	// if(xWeapon == QVR_DECAP_LIGHTNING)
	if (xWeapon == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// self.damage_weapon = IT_LIGHTNING;
		QSETF(G->self, fld::damage_weapon, 230752, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// LightningDamage(src, xAt + dir * 40, self, cvar_hget(cvarh_vr_dmg_lightning));
		v0 = xAt + (dir * 40.0f);
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_dmg_lightning);
		qc::LightningDamage(src, v0, G->self, F(OFS_RETURN));
		// else
		// self.damage_weapon = IT_SHOTGUN;
	}
	else
	{
		QSETF(G->self, fld::damage_weapon, 230764, G->TRUE_);
		// vr_pellet_damage = cvar_hget(xWeapon == QVR_DECAP_SSG ? cvarh_vr_dmg_super_shotgun : cvarh_vr_dmg_shotgun);
		if (xWeapon == G->AID_LAVA_NAILS_)
		{
			ternary = G->cvarh_vr_dmg_super_shotgun;
		}
		else
		{
			ternary = G->cvarh_vr_dmg_shotgun;
		}
		G->vr_pellet_damage = qbi::cvar_hget(ternary);
		// vr_tracer_hand = cVR_MainHand;
		G->vr_tracer_hand = G->TRUE_;
		// vr_tracer_from = src;
		G->vr_tracer_from = src;
		// vector spread = '0 0 0';
		spread = glm::vec3(0.0f, 0.0f, 0.0f);
		// if(vr_poptest_spread)
		if (G->vr_poptest_spread != 0.0f)
		{
			// spread = (xWeapon == QVR_DECAP_SSG) ? '0.035 0.025 0' : '0.01 0.01 0'; // (W_FireSuperShotgun's, W_FireShotgun's)
			if (xWeapon == G->AID_LAVA_NAILS_)
			{
				ternary_77496 = glm::vec3(0.0350000001f, 0.0250000004f, 0.0f);
			}
			else
			{
				ternary_77496 = glm::vec3(0.00999999978f, 0.00999999978f, 0.0f);
			}
			spread = ternary_77496;
		}
		// FireBulletsImpl(xWeapon == QVR_DECAP_SSG ? 14 : 6, dir, spread, src, 4096, FALSE);
		if (xWeapon == G->AID_LAVA_NAILS_)
		{
			ternary_77499 = 14.0f;
		}
		else
		{
			ternary_77499 = 6.0f;
		}
		qc::FireBulletsImpl(ternary_77499, dir, spread, src, 4096.0f, G->cVR_OffHand);
		// vr_pellet_damage = 0;
		G->vr_pellet_damage = 0.0f;
		// vr_decap_weapon = 0;
	}
	G->vr_decap_weapon = 0.0f;
	// VR_Hit_End();
	qc::VR_Hit_End();
	// };
	QCPP_LEAVE(); return;
}

// vr_decap_test.qc:138
float VR_Decap_TestBlastDamage (float xWeapon)
{
	QCPP_ENTERF(3394, 2);
	float head, ternary, t0;
	// float head = cvar_hget(cvarh_vr_positional_damage) ? PositionalDamageFactor(1) : 1;
	t0 = qbi::cvar_hget(G->cvarh_vr_positional_damage) != 0.0f;
	if (QI(t0))
	{
		t0 = qc::PositionalDamageFactor(1.0f);
		ternary = t0;
	}
	else
	{
		ternary = 1.0f;
	}
	head = ternary;
	// if(xWeapon == QVR_DECAP_SSG)
	if (xWeapon == G->AID_LAVA_NAILS_)
	{
		// return 14 * cvar_hget(cvarh_vr_dmg_super_shotgun) * head;
		t0 = 14.0f * qbi::cvar_hget(G->cvarh_vr_dmg_super_shotgun);
		return QRET(t0 * head);
	}
	// return 6 * cvar_hget(cvarh_vr_dmg_shotgun) * head;
	t0 = 6.0f * qbi::cvar_hget(G->cvarh_vr_dmg_shotgun);
	return QRET(t0 * head);
}

// vr_decap_test.qc:149
float VR_Decap_TestHeads ()
{
	QCPP_ENTERF(3395, 3);
	float n, t0;
	int e;
	// float n = 0;
	n = 0.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(e.vr_gib && e.gorging) // (a head: ThrowHead's, VR_Decap_ThrowHead's)
		t0 = E(e)->vr_gib;
		if (t0 && E(e)->gorging)
		{
			// n++;
			n = n + 1.0f;
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// return n;
	return QRET(n);
}

// vr_decap_test.qc:162
void VR_Decap_PopTest (float p0)
{
	qcvm_t *const vm = qcvm;
	float *const qg = vm->globals;
	qcpp_parm (qg, OFS_PARM0, p0);
	QCCpp_EnterFn (vm, 3396);
	constexpr int l_locked_4905 = 77570;
	constexpr int l_xTest = 77482;
	constexpr int l_lengths = 77483;
	constexpr int l_w = 77495;
	constexpr int l_ternary = 77497;
	constexpr int l_ternary_77498 = 77498;
	constexpr int l_how = 77496;
	constexpr int l_sh = 77499;
	constexpr int l_ternary_77501 = 77501;
	constexpr int l_ternary_77502 = 77502;
	constexpr int l_share = 77500;
	constexpr int l_return = 1;
	constexpr int l_line = 77503;
	constexpr int l_i = 77504;
	constexpr int l_locked_4906 = 77571;
	constexpr int l_m = 77505;
	constexpr int l_locked_4919 = 77572;
	constexpr int l_locked_4928 = 77575;
	constexpr int l_at = 77506;
	constexpr int l_aim = 77509;
	constexpr int l_dist = 77512;
	constexpr int l_away = 77513;
	constexpr int l_away_z = 77515;
	constexpr int l_yaw0 = 77516;
	constexpr int l_eye = 77517;
	constexpr int l_clear = 77520;
	constexpr int l_k = 77521;
	constexpr int l_locked_4937 = 77578;
	constexpr int l_old = 77522;
	constexpr int l_range = 77525;
	constexpr int l_to = 77526;
	constexpr int l_dir = 77529;
	constexpr int l_vel = 77532;
	constexpr int l_thing = 77535;
	constexpr int l_wid = 77536;
	constexpr int l_oldSelf = 77537;
	constexpr int l_pops0 = 77538;
	constexpr int l_me = 77539;
	constexpr int l_ternary_77540 = 77540;
	constexpr int l_ternary_77541 = 77541;
	constexpr int l_ternary_77543 = 77543;
	constexpr int l_ternary_77544 = 77544;
	constexpr int l_weapon = 77542;
	constexpr int l_pops = 77545;
	constexpr int l_rolls = 77546;
	constexpr int l_ternary_77547 = 77547;
	constexpr int l_ternary_77548 = 77548;
	constexpr int l_ternary_77550 = 77550;
	constexpr int l_wpn = 77549;
	constexpr int l_n = 77551;
	constexpr int l_b = 77552;
	constexpr int l_armed = 77553;
	constexpr int l_popped = 77554;
	constexpr int l_sum = 77555;
	constexpr int l_morg = 77556;
	constexpr int l_mang = 77559;
	constexpr int l_mframe = 77562;
	constexpr int l_t = 77563;
	constexpr int l_ternary_77565 = 77565;
	constexpr int l_hp = 77564;
	constexpr int l_c = 77566;
	constexpr int l_won = 77567;
	constexpr int l_byp = 77568;
	constexpr int l_q = 77569;
	// if(xTest == 40)
	QCPP_COUNT(2, 230840);
	F(l_locked_4905) = F(l_xTest) == 40.0f;
	if (I(l_locked_4905))
	{
		// float lengths[12] = {1, 2, 3, 3.5, 5, 7, 9, 11, 13, 14.5, 15, 25};
		QCPP_COUNT(13, 230842);
		F(l_lengths) = 1.0f;
		F(l_lengths + 1) = 2.0f;
		F(l_lengths + 2) = 3.0f;
		F(l_lengths + 3) = 3.5f;
		F(l_lengths + 4) = 5.0f;
		F(l_lengths + 5) = 7.0f;
		F(l_lengths + 6) = 9.0f;
		F(l_lengths + 7) = 11.0f;
		F(l_lengths + 8) = 13.0f;
		F(l_lengths + 9) = 14.5f;
		F(l_lengths + 10) = 15.0f;
		F(l_lengths + 11) = 25.0f;
		// for(float w = 0; w < 3; ++w)
		F(l_w) = 0.0f;
		for (;;)
		{
			QCPP_COUNT(2, 230855);
			F(l_locked_4905) = F(l_w) < 3.0f;
			if (!I(l_locked_4905)) break;
			// float how = (w == 0) ? QVR_DECAP_SHOTGUN : (w == 1) ? QVR_DECAP_SSG : QVR_DECAP_LIGHTNING;
			QCPP_COUNT(2, 230857);
			F(l_locked_4905) = F(l_w) == 0.0f;
			if (I(l_locked_4905))
			{
				QCPP_COUNT(2, 230859);
				I(l_ternary) = I(g::QVR_DECAP_SHOTGUN_);
			}
			else
			{
				QCPP_COUNT(2, 230861);
				F(l_locked_4905) = F(l_w) == 1.0f;
				if (I(l_locked_4905))
				{
					QCPP_COUNT(2, 230863);
					I(l_ternary_77498) = I(g::QVR_DECAP_SSG_);
				}
				else
				{
					QCPP_COUNT(1, 230865);
					I(l_ternary_77498) = I(g::QVR_DECAP_LIGHTNING_);
				}
				QCPP_COUNT(1, 230866);
				I(l_ternary) = I(l_ternary_77498);
			}
			QCPP_COUNT(2, 230867);
			I(l_how) = I(l_ternary);
			// for(float sh = 0; sh < 3; ++sh)
			F(l_sh) = 0.0f;
			for (;;)
			{
				QCPP_COUNT(2, 230869);
				F(l_locked_4905) = F(l_sh) < 3.0f;
				if (!I(l_locked_4905)) break;
				// float share = (sh == 0) ? 1 : (sh == 1) ? 0.5 : 0.2;
				QCPP_COUNT(2, 230871);
				F(l_locked_4905) = F(l_sh) == 0.0f;
				if (I(l_locked_4905))
				{
					QCPP_COUNT(2, 230873);
					F(l_ternary_77501) = 1.0f;
				}
				else
				{
					QCPP_COUNT(2, 230875);
					F(l_locked_4905) = F(l_sh) == 1.0f;
					if (I(l_locked_4905))
					{
						QCPP_COUNT(2, 230877);
						F(l_ternary_77502) = 0.5f;
					}
					else
					{
						QCPP_COUNT(1, 230879);
						F(l_ternary_77502) = 0.200000003f;
					}
					QCPP_COUNT(1, 230880);
					I(l_ternary_77501) = I(l_ternary_77502);
				}
				QCPP_COUNT(3, 230881);
				I(l_share) = I(l_ternary_77501);
				// string line = sprintf("poptest: table %s share %.1f:", VR_Decap_HowName(how), share);
				I(g::parm0) = I(l_how);
				QCPP_CALL(230883, 1, qct::VR_Decap_HowName);
				QCPP_COUNT(4, 230884);
				F(g::parm0) = 2.20324756e-40f;
				I(g::parm1) = I(l_return);
				I(g::parm2) = I(l_share);
				QCPP_BUILTIN(230887, 3, 65); // sprintf
				QCPP_COUNT(2, 230888);
				I(l_line) = I(l_return);
				// for(float i = 0; i < 12; ++i)
				F(l_i) = 0.0f;
				for (;;)
				{
					QCPP_COUNT(2, 230890);
					F(l_locked_4905) = F(l_i) < 12.0f;
					if (!I(l_locked_4905)) break;
					// line = strcat(line, sprintf(" %g=%.2f", lengths[i],
					QCPP_COUNT(2, 230892);
					I(g::parm0) = I(l_i);
					QCPP_CALL(230893, 1, qct::ArrayGet_lengths);
					// VR_Decap_PopChance(how, lengths[i] * VR_DECAP_PLAYER_LENGTH, share)));
					QCPP_COUNT(3, 230894);
					I(g::parm0) = I(l_i);
					I(l_locked_4905) = I(g::return_);
					QCPP_CALL(230896, 1, qct::ArrayGet_lengths);
					QCPP_COUNT(5, 230897);
					F(l_locked_4906) = F(l_return) * F(g::VR_DECAP_PLAYER_LENGTH_);
					I(g::parm0) = I(l_how);
					I(g::parm1) = I(l_locked_4906);
					I(g::parm2) = I(l_share);
					QCPP_CALL(230901, 3, qct::VR_Decap_PopChance);
					QCPP_COUNT(4, 230902);
					F(g::parm0) = 2.20366795e-40f;
					I(g::parm1) = I(l_locked_4905);
					I(g::parm2) = I(l_return);
					QCPP_BUILTIN(230905, 3, 65); // sprintf
					QCPP_COUNT(3, 230906);
					I(g::parm0) = I(l_line);
					I(g::parm1) = I(l_return);
					QCPP_BUILTIN(230908, 2, 9630); // strcat
					QCPP_COUNT(3, 230909);
					I(l_line) = I(l_return);
					// }
					F(l_i) = F(l_i) + 1.0f;
				}
				// bprint(strcat(line, "\n"));
				QCPP_COUNT(3, 230912);
				I(g::parm0) = I(l_line);
				F(g::parm1) = 7.17787112e-41f;
				QCPP_BUILTIN(230914, 2, 9630); // strcat
				QCPP_COUNT(2, 230915);
				I(g::parm0) = I(l_return);
				QCPP_BUILTIN(230916, 1, 21); // bprint
				// }
				QCPP_COUNT(2, 230917);
				F(l_sh) = F(l_sh) + 1.0f;
			}
			// }
			QCPP_COUNT(2, 230919);
			F(l_w) = F(l_w) + 1.0f;
		}
		// return;
		QCPP_COUNT(1, 230921);
		QCPP_RETURN(0, 230921); return;
	}
	// entity m = VR_Decap_TestTarget(TRUE);
	QCPP_COUNT(2, 230922);
	I(g::parm0) = I(g::TRUE_);
	QCPP_CALL(230923, 1, qct::VR_Decap_TestTarget);
	QCPP_COUNT(3, 230924);
	I(l_m) = I(l_return);
	// if(m == world)
	F(l_locked_4905) = I(l_m) == I(g::world);
	if (I(l_locked_4905))
	{
		// bprint(sprintf("poptest: %g: no live monster near\n", xTest));
		QCPP_COUNT(3, 230927);
		F(g::parm0) = 2.20379407e-40f;
		I(g::parm1) = I(l_xTest);
		QCPP_BUILTIN(230929, 2, 65); // sprintf
		QCPP_COUNT(2, 230930);
		I(g::parm0) = I(l_return);
		QCPP_BUILTIN(230931, 1, 21); // bprint
		// return;
		QCPP_COUNT(1, 230932);
		QCPP_RETURN(0, 230932); return;
	}
	// VR_Decap_HeadZone(m);
	QCPP_COUNT(2, 230933);
	I(g::parm0) = I(l_m);
	QCPP_CALL(230934, 1, qct::VR_Decap_HeadZone);
	// makevectors('0 1 0' * m.angles_y);
	QCPP_COUNT(3, 230935);
	I(l_locked_4905) = QCPP_LOAD(I(l_m), fld::angles_y);
	QCPP_MULVF(g::parm0, 53607, l_locked_4905);
	QCPP_BUILTIN(230937, 1, 2); // makevectors
	// vector at = m.origin + v_forward * xHeadForward + VR_HeadSide(v_forward) + '0 0 1' * xHeadUp;
	QCPP_COUNT(5, 230938);
	QCPP_LOADV(l_locked_4919, I(l_m), fld::origin);
	QCPP_MULVF(l_locked_4928, g::v_forward, g::xHeadForward);
	QCPP_VADD(l_locked_4919, l_locked_4919, l_locked_4928);
	QCPP_VSTORE(g::parm0, g::v_forward);
	QCPP_CALL(230942, 1, qct::VR_HeadSide);
	QCPP_COUNT(6, 230943);
	QCPP_VADD(l_locked_4919, l_locked_4919, l_return);
	QCPP_MULVF(l_locked_4928, 47852, g::xHeadUp);
	QCPP_VADD(l_at, l_locked_4919, l_locked_4928);
	// vector aim = at;
	QCPP_VSTORE(l_aim, l_at);
	// if(xTest == 44)
	F(l_locked_4905) = F(l_xTest) == 44.0f;
	if (I(l_locked_4905))
	{
		// aim = m.origin + '0 0 4';
		QCPP_COUNT(2, 230949);
		QCPP_LOADV(l_locked_4919, I(l_m), fld::origin);
		QCPP_VADD(l_aim, l_locked_4919, 53749);
	}
	// float dist = cvar_hget(cvarh_vr_decap_poptest_dist) * VR_DECAP_PLAYER_LENGTH;
	QCPP_COUNT(2, 230951);
	I(g::parm0) = I(g::cvarh_vr_decap_poptest_dist);
	QCPP_BUILTIN(230952, 1, 241); // cvar_hget
	QCPP_COUNT(6, 230953);
	F(l_dist) = F(l_return) * F(g::VR_DECAP_PLAYER_LENGTH_);
	// vector away = self.origin - at;
	QCPP_LOADV(l_locked_4919, I(g::self), fld::origin);
	QCPP_VSUB(l_away, l_locked_4919, l_at);
	// away_z = 0;
	F(l_away_z) = 0.0f;
	// float yaw0 = vectoyaw(away);
	QCPP_VSTORE(g::parm0, l_away);
	QCPP_BUILTIN(230958, 1, 12); // vectoyaw
	QCPP_COUNT(4, 230959);
	I(l_yaw0) = I(l_return);
	// vector eye = '0 0 0';
	QCPP_VSTORE(l_eye, 654); // '0 0 0'
	// float clear = FALSE;
	F(l_clear) = 0.0f;
	// for(float k = 0; k < 16; ++k)
	F(l_k) = 0.0f;
	for (;;)
	{
		QCPP_COUNT(2, 230963);
		F(l_locked_4905) = F(l_k) < 16.0f;
		if (!I(l_locked_4905)) break;
		// makevectors('0 1 0' * (yaw0 + k * 22.5));
		QCPP_COUNT(4, 230965);
		F(l_locked_4905) = F(l_k) * 22.5f;
		F(l_locked_4905) = F(l_yaw0) + F(l_locked_4905);
		QCPP_MULVF(g::parm0, 53607, l_locked_4905);
		QCPP_BUILTIN(230968, 1, 2); // makevectors
		// eye = aim + v_forward * dist;
		QCPP_COUNT(7, 230969);
		QCPP_MULVF(l_locked_4919, g::v_forward, l_dist);
		QCPP_VADD(l_eye, l_aim, l_locked_4919);
		// traceline(eye, aim, FALSE, self); // (nothing in the way: no wall, no other monster, no training dummy)
		QCPP_VSTORE(g::parm0, l_eye);
		QCPP_VSTORE(g::parm1, l_aim);
		I(g::parm2) = I(g::FALSE_);
		I(g::parm3) = I(g::self);
		QCPP_BUILTIN(230975, 4, 15); // traceline
		// if(!trace_startsolid && (trace_ent == m || trace_fraction == 1))
		QCPP_COUNT(2, 230976);
		F(l_locked_4905) = !F(g::trace_startsolid);
		if (I(l_locked_4905))
		{
			QCPP_COUNT(3, 230978);
			F(l_locked_4906) = I(g::trace_ent) == I(l_m);
			F(l_locked_4937) = F(g::trace_fraction) == 1.0f;
			F(l_locked_4906) = F(l_locked_4906) || F(l_locked_4937);
		}
		QCPP_COUNT(2, 230981);
		F(l_locked_4905) = F(l_locked_4905) && F(l_locked_4906);
		if (I(l_locked_4905))
		{
			// clear = TRUE;
			QCPP_COUNT(2, 230983);
			I(l_clear) = I(g::TRUE_);
			// break;
			break;
		}
		// }
		QCPP_COUNT(2, 230985);
		F(l_k) = F(l_k) + 1.0f;
	}
	// if(!clear)
	QCPP_COUNT(1, 230987);
	if (!I(l_clear))
	{
		// bprint(sprintf("poptest: %g: no clear line %.0f units from it\n", xTest, dist));
		QCPP_COUNT(4, 230988);
		F(g::parm0) = 2.20428452e-40f;
		I(g::parm1) = I(l_xTest);
		I(g::parm2) = I(l_dist);
		QCPP_BUILTIN(230991, 3, 65); // sprintf
		QCPP_COUNT(2, 230992);
		I(g::parm0) = I(l_return);
		QCPP_BUILTIN(230993, 1, 21); // bprint
		// return;
		QCPP_COUNT(1, 230994);
		QCPP_RETURN(0, 230994); return;
	}
	// vector old = self.origin;
	QCPP_COUNT(6, 230995);
	QCPP_LOADV(l_old, I(g::self), fld::origin);
	// setorigin(self, eye - self.view_ofs);
	QCPP_LOADV(l_locked_4919, I(g::self), fld::view_ofs);
	QCPP_VSUB(l_locked_4919, l_eye, l_locked_4919);
	I(g::parm0) = I(g::self);
	QCPP_VSTORE(g::parm1, l_locked_4919);
	QCPP_BUILTIN(231000, 2, 3); // setorigin
	// float range = vlen(at - eye);
	QCPP_COUNT(2, 231001);
	QCPP_VSUB(g::parm0, l_at, l_eye);
	QCPP_BUILTIN(231002, 1, 11); // vlen
	QCPP_COUNT(5, 231003);
	I(l_range) = I(l_return);
	// if(xTest == 47 || xTest == 48)
	F(l_locked_4905) = F(l_xTest) == 47.0f;
	F(l_locked_4906) = F(l_xTest) == 48.0f;
	F(l_locked_4905) = F(l_locked_4905) || F(l_locked_4906);
	if (I(l_locked_4905))
	{
		// vector to = at;
		QCPP_COUNT(3, 231008);
		QCPP_VSTORE(l_to, l_at);
		// if(cvar_hget(cvarh_vr_decap_poptest_body))
		I(g::parm0) = I(g::cvarh_vr_decap_poptest_body);
		QCPP_BUILTIN(231010, 1, 241); // cvar_hget
		QCPP_COUNT(2, 231011);
		F(l_locked_4905) = F(l_return) != 0.0f;
		if (I(l_locked_4905))
		{
			// to = m.origin + '0 0 4';
			QCPP_COUNT(2, 231013);
			QCPP_LOADV(l_locked_4919, I(l_m), fld::origin);
			QCPP_VADD(l_to, l_locked_4919, 53749);
		}
		// vector dir = normalize(to - eye);
		QCPP_COUNT(2, 231015);
		QCPP_VSUB(g::parm0, l_to, l_eye);
		QCPP_BUILTIN(231016, 1, 8); // normalize
		QCPP_COUNT(3, 231017);
		QCPP_VSTORE(l_dir, l_return);
		// vector vel = dir * 16 * VRMetersToUnits();
		QCPP_MULVF(l_locked_4919, l_dir, 621);
		QCPP_CALL(231019, 0, qct::VRMetersToUnits);
		QCPP_COUNT(6, 231020);
		QCPP_MULVF(l_vel, l_locked_4919, l_return);
		// entity thing = world;
		I(l_thing) = I(g::world);
		// m.health = 1;
		I(l_locked_4905) = QCPP_ADDRESS(I(l_m), fld::health, 231022);
		QCPP_STOREP(I(l_locked_4905), I(617));
		// if(xTest == 47)
		F(l_locked_4905) = F(l_xTest) == 47.0f;
		if (I(l_locked_4905))
		{
			// float wid = cvar_hget(cvarh_vr_decap_poptest_wid);
			QCPP_COUNT(2, 231026);
			I(g::parm0) = I(g::cvarh_vr_decap_poptest_wid);
			QCPP_BUILTIN(231027, 1, 241); // cvar_hget
			QCPP_COUNT(3, 231028);
			I(l_wid) = I(l_return);
			// thing = CreateThrownWeapon(self, wid, 0, WeaponInst_New(0), to - dir * 2, vectoangles(dir), vel, '0 0 0',
			F(g::parm0) = 0.0f;
			QCPP_CALL(231030, 1, qct::WeaponInst_New);
			QCPP_COUNT(5, 231031);
			QCPP_MULVF(l_locked_4919, l_dir, 618);
			QCPP_VSUB(l_locked_4919, l_to, l_locked_4919);
			QCPP_VSTORE(g::parm0, l_dir);
			I(l_locked_4905) = I(g::return_);
			QCPP_BUILTIN(231035, 1, 44); // vectoangles
			// FALSE, TRUE, WeaponIdToThrowDamage(wid));
			QCPP_COUNT(3, 231036);
			I(g::parm0) = I(l_wid);
			QCPP_VSTORE(l_locked_4928, g::return_);
			QCPP_CALL(231038, 1, qct::WeaponIdToThrowDamage);
			QCPP_COUNT(12, 231039);
			I(g::parm0) = I(g::self);
			I(g::parm1) = I(l_wid);
			F(g::parm2) = 0.0f;
			I(g::parm3) = I(l_locked_4905);
			QCPP_VSTORE(g::parm4, l_locked_4919);
			QCPP_VSTORE(g::parm5, l_locked_4928);
			QCPP_VSTORE(g::parm6, l_vel);
			QCPP_VSTORE(g::parm7, 654); // '0 0 0'
			I(54552) = I(g::FALSE_);
			I(54555) = I(g::TRUE_);
			I(54598) = I(l_return);
			QCPP_CALL(231050, 8, qc::CreateThrownWeapon);
			QCPP_COUNT(2, 231051);
			I(l_thing) = I(l_return);
			// else
			// entity oldSelf = self;
		}
		else
		{
			QCPP_COUNT(2, 231053);
			I(l_oldSelf) = I(g::self);
			// self = spawn();
			QCPP_BUILTIN(231054, 0, 13); // spawn
			QCPP_COUNT(6, 231055);
			I(g::self) = I(l_return);
			// setorigin(self, to - dir * 2);
			QCPP_MULVF(l_locked_4919, l_dir, 618);
			QCPP_VSUB(l_locked_4919, l_to, l_locked_4919);
			I(g::parm0) = I(g::self);
			QCPP_VSTORE(g::parm1, l_locked_4919);
			QCPP_BUILTIN(231060, 2, 3); // setorigin
			// misc_explobox();
			QCPP_COUNT(1, 231061);
			QCPP_CALL(231061, 0, qct::misc_explobox);
			// thing = self;
			QCPP_COUNT(9, 231062);
			I(l_thing) = I(g::self);
			// self = oldSelf;
			I(g::self) = I(l_oldSelf);
			// thing.takedamage = DAMAGE_NO; // (never blows up)
			I(l_locked_4905) = QCPP_ADDRESS(I(l_thing), fld::takedamage, 231064);
			QCPP_STOREP(I(l_locked_4905), I(616));
			// setorigin(thing, to - dir * 2);
			QCPP_MULVF(l_locked_4919, l_dir, 618);
			QCPP_VSUB(l_locked_4919, l_to, l_locked_4919);
			I(g::parm0) = I(l_thing);
			QCPP_VSTORE(g::parm1, l_locked_4919);
			QCPP_BUILTIN(231070, 2, 3); // setorigin
			// thing.velocity = vel;
			QCPP_COUNT(9, 231071);
			I(l_locked_4905) = QCPP_ADDRESS(I(l_thing), fld::velocity, 231071);
			QCPP_STOREPV(I(l_locked_4905), l_vel);
			// thing.owner = self;
			I(l_locked_4905) = QCPP_ADDRESS(I(l_thing), fld::owner, 231073);
			QCPP_STOREP(I(l_locked_4905), I(g::self));
			// thing.throwhit = QVR_THROWHIT_NEVER_HIT;
			I(l_locked_4905) = QCPP_ADDRESS(I(l_thing), fld::throwhit, 231075);
			QCPP_STOREP(I(l_locked_4905), I(616));
			// thing.carry_thrown = time;
			I(l_locked_4905) = QCPP_ADDRESS(I(l_thing), fld::carry_thrown, 231077);
			QCPP_STOREP(I(l_locked_4905), I(g::time));
			// thing.throwdmgspeed = 700 * VRMetersToUnits() / 120; // (as VR_Carry_Release throws it)
			QCPP_CALL(231079, 0, qct::VRMetersToUnits);
			QCPP_COUNT(6, 231080);
			F(l_locked_4905) = 700.0f * F(l_return);
			F(l_locked_4905) = F(l_locked_4905) / 120.0f;
			I(l_locked_4906) = QCPP_ADDRESS(I(l_thing), fld::throwdmgspeed, 231082);
			QCPP_STOREP(I(l_locked_4906), I(l_locked_4905));
			// SetThrownWeaponBaseDamage(thing, cvar_hget(cvarh_vr_carry_throw_damage));
			I(g::parm0) = I(g::cvarh_vr_carry_throw_damage);
			QCPP_BUILTIN(231085, 1, 241); // cvar_hget
			QCPP_COUNT(3, 231086);
			I(g::parm0) = I(l_thing);
			I(g::parm1) = I(l_return);
			QCPP_CALL(231088, 2, qct::SetThrownWeaponBaseDamage);
			// float pops0 = vr_decap_pops;
		}
		QCPP_COUNT(6, 231089);
		I(l_pops0) = I(g::vr_decap_pops);
		// entity me = self;
		I(l_me) = I(g::self);
		// self = thing;
		I(g::self) = I(l_thing);
		// other = m;
		I(g::other) = I(l_m);
		// if(xTest == 47)
		F(l_locked_4905) = F(l_xTest) == 47.0f;
		if (I(l_locked_4905))
		{
			// forcegrabbable_touch();
			QCPP_COUNT(1, 231095);
			QCPP_CALL(231095, 0, qct::forcegrabbable_touch);
			// else
			QCPP_COUNT(1, 231096);
			// VR_SolidProp_Impact(16);
		}
		else
		{
			QCPP_COUNT(2, 231097);
			F(g::parm0) = 16.0f;
			QCPP_CALL(231098, 1, qct::VR_SolidProp_Impact);
			// self = me;
		}
		QCPP_COUNT(3, 231099);
		I(g::self) = I(l_me);
		// VR_Thrown_Mass(thing), cvar_hget(cvarh_vr_decap_poptest_body) ? "body" : "head", m.classname));
		I(g::parm0) = I(l_thing);
		QCPP_CALL(231101, 1, qct::VR_Thrown_Mass);
		QCPP_COUNT(3, 231102);
		I(g::parm0) = I(g::cvarh_vr_decap_poptest_body);
		I(l_locked_4905) = I(g::return_);
		QCPP_BUILTIN(231104, 1, 241); // cvar_hget
		QCPP_COUNT(2, 231105);
		F(l_locked_4906) = F(l_return) != 0.0f;
		if (I(l_locked_4906))
		{
			QCPP_COUNT(2, 231107);
			F(l_ternary_77540) = 2.1252653e-40f;
		}
		else
		{
			QCPP_COUNT(1, 231109);
			I(l_ternary_77540) = I(57782); // "head"
		}
		QCPP_COUNT(8, 231110);
		I(g::parm2) = QCPP_LOAD(I(l_thing), fld::classname);
		I(g::parm3) = QCPP_LOAD(I(l_thing), fld::netname);
		I(g::parm6) = QCPP_LOAD(I(l_m), fld::classname);
		F(g::parm0) = 2.20494313e-40f;
		I(g::parm1) = I(l_xTest);
		I(g::parm4) = I(l_locked_4905);
		I(g::parm5) = I(l_ternary_77540);
		QCPP_BUILTIN(231117, 7, 65); // sprintf
		QCPP_COUNT(2, 231118);
		I(g::parm0) = I(l_return);
		QCPP_BUILTIN(231119, 1, 21); // bprint
		// bprint(sprintf("%s, headless %g, gibbed %g, health %g\n", (vr_decap_pops > pops0) ? "popped" : "not popped",
		QCPP_COUNT(2, 231120);
		F(l_locked_4905) = F(g::vr_decap_pops) > F(l_pops0);
		if (I(l_locked_4905))
		{
			QCPP_COUNT(2, 231122);
			F(l_ternary_77541) = 2.19825894e-40f;
		}
		else
		{
			QCPP_COUNT(1, 231124);
			I(l_ternary_77541) = I(57784); // "not popped"
			// m.vr_headless, m.vr_gib, m.health));
		}
		QCPP_COUNT(6, 231125);
		I(g::parm2) = QCPP_LOAD(I(l_m), fld::vr_headless);
		I(g::parm3) = QCPP_LOAD(I(l_m), fld::vr_gib);
		I(g::parm4) = QCPP_LOAD(I(l_m), fld::health);
		F(g::parm0) = 2.20569983e-40f;
		I(g::parm1) = I(l_ternary_77541);
		QCPP_BUILTIN(231130, 5, 65); // sprintf
		QCPP_COUNT(2, 231131);
		I(g::parm0) = I(l_return);
		QCPP_BUILTIN(231132, 1, 21); // bprint
		// remove(thing);
		QCPP_COUNT(2, 231133);
		I(g::parm0) = I(l_thing);
		QCPP_BUILTIN(231134, 1, 14); // remove
		// else if(xTest >= 41 && xTest <= 44)
		QCPP_COUNT(1, 231135);
	}
	else
	{
		QCPP_COUNT(4, 231136);
		F(l_locked_4905) = F(l_xTest) >= 41.0f;
		F(l_locked_4906) = F(l_xTest) <= 44.0f;
		F(l_locked_4905) = F(l_locked_4905) && F(l_locked_4906);
		if (I(l_locked_4905))
		{
			// float weapon = (xTest == 41) ? QVR_DECAP_SHOTGUN : (xTest == 43) ? QVR_DECAP_LIGHTNING : QVR_DECAP_SSG;
			QCPP_COUNT(2, 231140);
			F(l_locked_4905) = F(l_xTest) == 41.0f;
			if (I(l_locked_4905))
			{
				QCPP_COUNT(2, 231142);
				I(l_ternary_77543) = I(g::QVR_DECAP_SHOTGUN_);
			}
			else
			{
				QCPP_COUNT(2, 231144);
				F(l_locked_4905) = F(l_xTest) == 43.0f;
				if (I(l_locked_4905))
				{
					QCPP_COUNT(2, 231146);
					I(l_ternary_77544) = I(g::QVR_DECAP_LIGHTNING_);
				}
				else
				{
					QCPP_COUNT(1, 231148);
					I(l_ternary_77544) = I(g::QVR_DECAP_SSG_);
				}
				QCPP_COUNT(1, 231149);
				I(l_ternary_77543) = I(l_ternary_77544);
			}
			QCPP_COUNT(8, 231150);
			I(l_weapon) = I(l_ternary_77543);
			// m.health = 1;
			I(l_locked_4905) = QCPP_ADDRESS(I(l_m), fld::health, 231151);
			QCPP_STOREP(I(l_locked_4905), I(617));
			// float pops = vr_decap_pops;
			I(l_pops) = I(g::vr_decap_pops);
			// float rolls = vr_decap_rolls;
			I(l_rolls) = I(g::vr_decap_rolls);
			// VR_Decap_TestShot(weapon, aim);
			I(g::parm0) = I(l_weapon);
			QCPP_VSTORE(g::parm1, l_aim);
			QCPP_CALL(231157, 2, qct::VR_Decap_TestShot);
			// bprint(sprintf("poptest: %g %s at the %s of %s from %.0f units (%.1f lengths): ", xTest, VR_Decap_HowName(weapon),
			QCPP_COUNT(2, 231158);
			I(g::parm0) = I(l_weapon);
			QCPP_CALL(231159, 1, qct::VR_Decap_HowName);
			// (xTest == 44) ? "body" : "head", m.classname, range, range / VR_DECAP_PLAYER_LENGTH));
			QCPP_COUNT(3, 231160);
			F(l_locked_4905) = F(l_xTest) == 44.0f;
			I(l_locked_4906) = I(g::return_);
			if (I(l_locked_4905))
			{
				QCPP_COUNT(2, 231163);
				F(l_ternary_77547) = 2.1252653e-40f;
			}
			else
			{
				QCPP_COUNT(1, 231165);
				I(l_ternary_77547) = I(57782); // "head"
			}
			QCPP_COUNT(9, 231166);
			F(l_locked_4905) = F(l_range) / F(g::VR_DECAP_PLAYER_LENGTH_);
			I(g::parm4) = QCPP_LOAD(I(l_m), fld::classname);
			F(g::parm0) = 2.20640048e-40f;
			I(g::parm1) = I(l_xTest);
			I(g::parm2) = I(l_locked_4906);
			I(g::parm3) = I(l_ternary_77547);
			I(g::parm5) = I(l_range);
			I(g::parm6) = I(l_locked_4905);
			QCPP_BUILTIN(231174, 7, 65); // sprintf
			QCPP_COUNT(2, 231175);
			I(g::parm0) = I(l_return);
			QCPP_BUILTIN(231176, 1, 21); // bprint
			// bprint(sprintf("%s, rolled %g, headless %g, gibbed %g, health %g\n", (vr_decap_pops > pops) ? "popped" : "not popped",
			QCPP_COUNT(2, 231177);
			F(l_locked_4905) = F(g::vr_decap_pops) > F(l_pops);
			if (I(l_locked_4905))
			{
				QCPP_COUNT(2, 231179);
				F(l_ternary_77548) = 2.19825894e-40f;
			}
			else
			{
				QCPP_COUNT(1, 231181);
				I(l_ternary_77548) = I(57784); // "not popped"
				// vr_decap_rolls - rolls, m.vr_headless, m.vr_gib, m.health));
			}
			QCPP_COUNT(8, 231182);
			F(l_locked_4905) = F(g::vr_decap_rolls) - F(l_rolls);
			I(g::parm3) = QCPP_LOAD(I(l_m), fld::vr_headless);
			I(g::parm4) = QCPP_LOAD(I(l_m), fld::vr_gib);
			I(g::parm5) = QCPP_LOAD(I(l_m), fld::health);
			F(g::parm0) = 2.20729732e-40f;
			I(g::parm1) = I(l_ternary_77548);
			I(g::parm2) = I(l_locked_4905);
			QCPP_BUILTIN(231189, 6, 65); // sprintf
			QCPP_COUNT(2, 231190);
			I(g::parm0) = I(l_return);
			QCPP_BUILTIN(231191, 1, 21); // bprint
			// else if(xTest == 45 || xTest == 46)
			QCPP_COUNT(1, 231192);
		}
		else
		{
			QCPP_COUNT(4, 231193);
			F(l_locked_4905) = F(l_xTest) == 45.0f;
			F(l_locked_4906) = F(l_xTest) == 46.0f;
			F(l_locked_4905) = F(l_locked_4905) || F(l_locked_4906);
			if (I(l_locked_4905))
			{
				// float wpn = (xTest == 46) ? QVR_DECAP_SSG : QVR_DECAP_SHOTGUN;
				QCPP_COUNT(2, 231197);
				F(l_locked_4905) = F(l_xTest) == 46.0f;
				if (I(l_locked_4905))
				{
					QCPP_COUNT(2, 231199);
					I(l_ternary_77550) = I(g::QVR_DECAP_SSG_);
				}
				else
				{
					QCPP_COUNT(1, 231201);
					I(l_ternary_77550) = I(g::QVR_DECAP_SHOTGUN_);
				}
				QCPP_COUNT(3, 231202);
				I(l_wpn) = I(l_ternary_77550);
				// float n = max(1, cvar_hget(cvarh_vr_decap_poptest_n));
				I(g::parm0) = I(g::cvarh_vr_decap_poptest_n);
				QCPP_BUILTIN(231204, 1, 241); // cvar_hget
				QCPP_COUNT(3, 231205);
				F(g::parm0) = 1.0f;
				I(g::parm1) = I(l_return);
				QCPP_BUILTIN(231207, 2, 58); // max
				QCPP_COUNT(2, 231208);
				I(l_n) = I(l_return);
				// for(float b = 0; b < 15; ++b)
				F(l_b) = 0.0f;
				for (;;)
				{
					QCPP_COUNT(2, 231210);
					F(l_locked_4905) = F(l_b) < 15.0f;
					if (!I(l_locked_4905)) break;
					// vr_poptest_bn[b] = 0;
					QCPP_COUNT(3, 231212);
					I(g::parm0) = I(l_b);
					F(g::parm1) = 0.0f;
					QCPP_CALL(231214, 2, qct::ArraySet_vr_poptest_bn);
					// vr_poptest_bpop[b] = 0;
					QCPP_COUNT(3, 231215);
					I(g::parm0) = I(l_b);
					F(g::parm1) = 0.0f;
					QCPP_CALL(231217, 2, qct::ArraySet_vr_poptest_bpop);
					// vr_poptest_bsum[b] = 0;
					QCPP_COUNT(3, 231218);
					I(g::parm0) = I(l_b);
					F(g::parm1) = 0.0f;
					QCPP_CALL(231220, 2, qct::ArraySet_vr_poptest_bsum);
					// }
					QCPP_COUNT(2, 231221);
					F(l_b) = F(l_b) + 1.0f;
				}
				// float armed = 0, popped = 0, sum = 0;
				QCPP_COUNT(8, 231223);
				F(l_armed) = 0.0f;
				F(l_popped) = 0.0f;
				F(l_sum) = 0.0f;
				// vr_poptest_spread = TRUE;
				I(g::vr_poptest_spread) = I(g::TRUE_);
				// vector morg = m.origin, mang = m.angles;
				QCPP_LOADV(l_morg, I(l_m), fld::origin);
				QCPP_LOADV(l_mang, I(l_m), fld::angles);
				// float mframe = m.frame;
				I(l_mframe) = QCPP_LOAD(I(l_m), fld::frame);
				// for(float t = 0; t < n; ++t)
				F(l_t) = 0.0f;
				for (;;)
				{
					QCPP_COUNT(2, 231231);
					F(l_locked_4905) = F(l_t) < F(l_n);
					if (!I(l_locked_4905)) break;
					// setorigin(m, morg);
					QCPP_COUNT(3, 231233);
					I(g::parm0) = I(l_m);
					QCPP_VSTORE(g::parm1, l_morg);
					QCPP_BUILTIN(231235, 2, 3); // setorigin
					// m.angles = mang;
					QCPP_COUNT(13, 231236);
					I(l_locked_4905) = QCPP_ADDRESS(I(l_m), fld::angles, 231236);
					QCPP_STOREPV(I(l_locked_4905), l_mang);
					// m.frame = mframe;
					I(l_locked_4905) = QCPP_ADDRESS(I(l_m), fld::frame, 231238);
					QCPP_STOREP(I(l_locked_4905), I(l_mframe));
					// m.velocity = '0 0 0';
					I(l_locked_4905) = QCPP_ADDRESS(I(l_m), fld::velocity, 231240);
					QCPP_STOREPV(I(l_locked_4905), 654); // '0 0 0'
					// m.health = 100000;
					I(l_locked_4905) = QCPP_ADDRESS(I(l_m), fld::health, 231242);
					QCPP_STOREP(I(l_locked_4905), I(53831));
					// vr_decap_ent = world;
					I(g::vr_decap_ent) = I(g::world);
					// vr_decap_time = -1;
					F(g::vr_decap_time) = -1.0f;
					// VR_Decap_TestShot(wpn, at);
					I(g::parm0) = I(l_wpn);
					QCPP_VSTORE(g::parm1, l_at);
					QCPP_CALL(231248, 2, qct::VR_Decap_TestShot);
					// float hp = (m.vr_decap_bserial == vr_sgib_blastserial) ? m.vr_decap_bn : 0;
					QCPP_COUNT(3, 231249);
					I(l_locked_4905) = QCPP_LOAD(I(l_m), fld::vr_decap_bserial);
					F(l_locked_4905) = F(l_locked_4905) == F(g::vr_sgib_blastserial);
					if (I(l_locked_4905))
					{
						QCPP_COUNT(2, 231252);
						I(l_ternary_77565) = QCPP_LOAD(I(l_m), fld::vr_decap_bn);
					}
					else
					{
						QCPP_COUNT(1, 231254);
						F(l_ternary_77565) = 0.0f;
					}
					QCPP_COUNT(3, 231255);
					I(l_hp) = I(l_ternary_77565);
					// if(vr_decap_time != time)
					F(l_locked_4905) = F(g::vr_decap_time) != F(g::time);
					if (I(l_locked_4905))
					{
						// continue; // (not armed: no headshot, under the Head Share)
						QCPP_COUNT(1, 231258);
						// vr_decap_ent = world; // (not killed: VR_Decap_After let it go; the chance it would have rolled kept)
					}
					else
					{
						QCPP_COUNT(4, 231259);
						I(g::vr_decap_ent) = I(g::world);
						// float c = vr_decap_chance;
						I(l_c) = I(g::vr_decap_chance);
						// float won = VR_Decap_Roll(m); // (its roll: random, vr_decap_pop_roll; Quad Damage pops all)
						I(g::parm0) = I(l_m);
						QCPP_CALL(231262, 1, qct::VR_Decap_Roll);
						QCPP_COUNT(7, 231263);
						I(l_won) = I(l_return);
						// armed++;
						F(l_armed) = F(l_armed) + 1.0f;
						// sum += c;
						F(l_sum) = F(l_sum) + F(l_c);
						// popped += won;
						F(l_popped) = F(l_popped) + F(l_won);
						// hp = min(14, hp);
						F(g::parm0) = 14.0f;
						I(g::parm1) = I(l_hp);
						QCPP_BUILTIN(231269, 2, 57); // min
						QCPP_COUNT(3, 231270);
						I(l_hp) = I(l_return);
						// vr_poptest_bn[hp] += 1;
						I(g::parm0) = I(l_hp);
						QCPP_CALL(231272, 1, qct::ArrayGet_vr_poptest_bn);
						QCPP_COUNT(4, 231273);
						F(l_locked_4905) = F(l_return) + 1.0f;
						I(g::parm0) = I(l_hp);
						I(g::parm1) = I(l_locked_4905);
						QCPP_CALL(231276, 2, qct::ArraySet_vr_poptest_bn);
						// vr_poptest_bpop[hp] += won;
						QCPP_COUNT(2, 231277);
						I(g::parm0) = I(l_hp);
						QCPP_CALL(231278, 1, qct::ArrayGet_vr_poptest_bpop);
						QCPP_COUNT(4, 231279);
						F(l_locked_4905) = F(l_return) + F(l_won);
						I(g::parm0) = I(l_hp);
						I(g::parm1) = I(l_locked_4905);
						QCPP_CALL(231282, 2, qct::ArraySet_vr_poptest_bpop);
						// vr_poptest_bsum[hp] += c;
						QCPP_COUNT(2, 231283);
						I(g::parm0) = I(l_hp);
						QCPP_CALL(231284, 1, qct::ArrayGet_vr_poptest_bsum);
						QCPP_COUNT(4, 231285);
						F(l_locked_4905) = F(l_return) + F(l_c);
						I(g::parm0) = I(l_hp);
						I(g::parm1) = I(l_locked_4905);
						QCPP_CALL(231288, 2, qct::ArraySet_vr_poptest_bsum);
						// }
					}
					QCPP_COUNT(2, 231289);
					F(l_t) = F(l_t) + 1.0f;
				}
				// vr_poptest_spread = FALSE;
				QCPP_COUNT(5, 231291);
				I(g::vr_poptest_spread) = I(g::FALSE_);
				// m.health = 100;
				I(l_locked_4905) = QCPP_ADDRESS(I(l_m), fld::health, 231292);
				QCPP_STOREP(I(l_locked_4905), I(737));
				// bprint(sprintf("poptest: %g %s at %s's head from %.0f units (%.1f lengths): ", xTest, VR_Decap_HowName(wpn),
				I(g::parm0) = I(l_wpn);
				QCPP_CALL(231295, 1, qct::VR_Decap_HowName);
				// m.classname, range, range / VR_DECAP_PLAYER_LENGTH));
				QCPP_COUNT(8, 231296);
				F(l_locked_4905) = F(l_range) / F(g::VR_DECAP_PLAYER_LENGTH_);
				I(g::parm3) = QCPP_LOAD(I(l_m), fld::classname);
				F(g::parm0) = 2.20799796e-40f;
				I(g::parm1) = I(l_xTest);
				I(g::parm2) = I(l_return);
				I(g::parm4) = I(l_range);
				I(g::parm5) = I(l_locked_4905);
				QCPP_BUILTIN(231303, 6, 65); // sprintf
				QCPP_COUNT(2, 231304);
				I(g::parm0) = I(l_return);
				QCPP_BUILTIN(231305, 1, 21); // bprint
				// bprint(sprintf("%g blasts, %g headshots, mean chance %.3f, popped %g (rate %.3f)\n", n, armed, sum / max(1, armed),
				QCPP_COUNT(3, 231306);
				F(g::parm0) = 1.0f;
				I(g::parm1) = I(l_armed);
				QCPP_BUILTIN(231308, 2, 58); // max
				QCPP_COUNT(4, 231309);
				F(l_locked_4905) = F(l_sum) / F(l_return);
				// popped, popped / max(1, armed)));
				F(g::parm0) = 1.0f;
				I(g::parm1) = I(l_armed);
				QCPP_BUILTIN(231312, 2, 58); // max
				QCPP_COUNT(8, 231313);
				F(l_locked_4906) = F(l_popped) / F(l_return);
				F(g::parm0) = 2.20885276e-40f;
				I(g::parm1) = I(l_n);
				I(g::parm2) = I(l_armed);
				I(g::parm3) = I(l_locked_4905);
				I(g::parm4) = I(l_popped);
				I(g::parm5) = I(l_locked_4906);
				QCPP_BUILTIN(231320, 6, 65); // sprintf
				QCPP_COUNT(2, 231321);
				I(g::parm0) = I(l_return);
				QCPP_BUILTIN(231322, 1, 21); // bprint
				// string byp = "poptest: by pellets at the head (n chance rate):";
				QCPP_COUNT(2, 231323);
				I(l_byp) = I(57795); // "poptest: by pellets at the head (n chance rate):"
				// for(float q = 0; q < 15; ++q)
				F(l_q) = 0.0f;
				for (;;)
				{
					QCPP_COUNT(2, 231325);
					F(l_locked_4905) = F(l_q) < 15.0f;
					if (!I(l_locked_4905)) break;
					// if(vr_poptest_bn[q] > 0)
					QCPP_COUNT(2, 231327);
					I(g::parm0) = I(l_q);
					QCPP_CALL(231328, 1, qct::ArrayGet_vr_poptest_bn);
					QCPP_COUNT(2, 231329);
					F(l_locked_4905) = F(l_return) > 0.0f;
					if (I(l_locked_4905))
					{
						// byp = strcat(byp, sprintf(" %g:%g %.2f %.2f", q, vr_poptest_bn[q], vr_poptest_bsum[q] / vr_poptest_bn[q],
						QCPP_COUNT(2, 231331);
						I(g::parm0) = I(l_q);
						QCPP_CALL(231332, 1, qct::ArrayGet_vr_poptest_bn);
						QCPP_COUNT(3, 231333);
						I(g::parm0) = I(l_q);
						I(l_locked_4905) = I(g::return_);
						QCPP_CALL(231335, 1, qct::ArrayGet_vr_poptest_bsum);
						QCPP_COUNT(3, 231336);
						I(g::parm0) = I(l_q);
						I(l_locked_4906) = I(g::return_);
						QCPP_CALL(231338, 1, qct::ArrayGet_vr_poptest_bn);
						QCPP_COUNT(3, 231339);
						F(l_locked_4906) = F(l_locked_4906) / F(l_return);
						// vr_poptest_bpop[q] / vr_poptest_bn[q]));
						I(g::parm0) = I(l_q);
						QCPP_CALL(231341, 1, qct::ArrayGet_vr_poptest_bpop);
						QCPP_COUNT(3, 231342);
						I(g::parm0) = I(l_q);
						I(l_locked_4937) = I(g::return_);
						QCPP_CALL(231344, 1, qct::ArrayGet_vr_poptest_bn);
						QCPP_COUNT(7, 231345);
						F(l_locked_4937) = F(l_locked_4937) / F(l_return);
						F(g::parm0) = 2.21046425e-40f;
						I(g::parm1) = I(l_q);
						I(g::parm2) = I(l_locked_4905);
						I(g::parm3) = I(l_locked_4906);
						I(g::parm4) = I(l_locked_4937);
						QCPP_BUILTIN(231351, 5, 65); // sprintf
						QCPP_COUNT(3, 231352);
						I(g::parm0) = I(l_byp);
						I(g::parm1) = I(l_return);
						QCPP_BUILTIN(231354, 2, 9630); // strcat
						QCPP_COUNT(1, 231355);
						I(l_byp) = I(l_return);
					}
					// }
					QCPP_COUNT(2, 231356);
					F(l_q) = F(l_q) + 1.0f;
				}
				// bprint(strcat(byp, "\n"));
				QCPP_COUNT(3, 231358);
				I(g::parm0) = I(l_byp);
				F(g::parm1) = 7.17787112e-41f;
				QCPP_BUILTIN(231360, 2, 9630); // strcat
				QCPP_COUNT(2, 231361);
				I(g::parm0) = I(l_return);
				QCPP_BUILTIN(231362, 1, 21); // bprint
			}
			// setorigin(self, old);
		}
	}
	QCPP_COUNT(3, 231363);
	I(g::parm0) = I(g::self);
	QCPP_VSTORE(g::parm1, l_old);
	QCPP_BUILTIN(231365, 2, 3); // setorigin
	// };
	QCPP_COUNT(1, 231366);
	QCPP_RETURN(0, 231366); return;
}

// vr_decap_test.qc:355
float VR_Decap_TestBluntBlow (glm::vec3 xAt, float xClass, float xLevel)
{
	QCPP_ENTERF(3397, 5);
	float thing, kind, f, base, t0;
	// float thing = VR_MTHING_FIST, kind = VR_MKIND_PUNCH, f = 0.7, base = cvar_hget(cvarh_vr_dmg_fist);
	thing = 0.0f;
	kind = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	f = 0.699999988f;
	base = qbi::cvar_hget(G->cvarh_vr_dmg_fist);
	// if(xClass == VR_DECAP_BCLASS_GUN) { thing = VR_MTHING_GUN; kind = VR_MKIND_SLASH; base = cvar_hget(cvarh_vr_dmg_gun_bash); }
	if (xClass == G->TRUE_)
	{
		thing = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		kind = G->cVR_OffHand;
		base = qbi::cvar_hget(G->cvarh_vr_dmg_gun_bash);
		// else if(xClass == VR_DECAP_BCLASS_CROWBAR) { thing = VR_MTHING_CROWBAR; kind = VR_MKIND_SLASH; base = cvar_hget(cvarh_vr_crowbar_damage); }
	}
	else if (xClass == G->VR_ATT_DAGGER_)
	{
		thing = G->AID_PLASMA_;
		kind = G->cVR_OffHand;
		base = qbi::cvar_hget(G->cvarh_vr_crowbar_damage);
		// else if(xClass == VR_DECAP_BCLASS_POMMEL) { thing = VR_MTHING_SWORD; kind = VR_MKIND_POMMEL; f = -0.15; base = 20; }
	}
	else if (xClass == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		thing = G->TRUE_;
		kind = G->VR_ATT_DAGGER_;
		f = -0.150000006f;
		base = 20.0f;
		// else if(xClass == VR_DECAP_BCLASS_CLUB) { thing = VR_MTHING_CLUB; kind = VR_MKIND_SLASH; base = cvar_hget(cvarh_vr_walltorch_damage); }
	}
	else if (xClass == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		thing = G->AID_LAVA_NAILS_;
		kind = G->cVR_OffHand;
		base = qbi::cvar_hget(G->cvarh_vr_walltorch_damage);
		// else if(xClass == VR_DECAP_BCLASS_MJOLNIR) { thing = VR_MTHING_AXE; kind = VR_MKIND_SLASH; base = cvar_hget(cvarh_vr_dmg_mjolnir); }
	}
	else if (xClass == G->AID_LAVA_NAILS_)
	{
		thing = G->VR_ATT_DAGGER_;
		kind = G->cVR_OffHand;
		base = qbi::cvar_hget(G->cvarh_vr_dmg_mjolnir);
	}
	// VR_Decap_TestBlow(xAt, thing, kind, f, 0, VR_DECAP_TEST_SPEED[xLevel]);
	qc::ArrayGet_VR_DECAP_TEST_SPEED(xLevel);
	qc::VR_Decap_TestBlow(xAt, thing, kind, f, 0.0f, F(OFS_RETURN));
	// if(xClass == VR_DECAP_BCLASS_MJOLNIR)
	if (xClass == G->AID_LAVA_NAILS_)
	{
		// VR_Blow(cVR_MainHand).mh_wid = WID_MJOLNIR;
		I(OFS_RETURN) = qc::VR_Blow(G->TRUE_);
		QSETF(I(OFS_RETURN), fld::mh_wid, 231424, 3.0f);
	}
	// return base * VR_DECAP_TEST_STRENGTH[xLevel];
	t0 = base * (qc::ArrayGet_VR_DECAP_TEST_STRENGTH(xLevel), F(OFS_RETURN));
	return QRET(t0);
}

// vr_decap_test.qc:371
void VR_Decap_BluntTest (float xTest)
{
	QCPP_ENTERF(3398, 2);
	float quad, n, oldHealth, hm, cls_, lvl, armed, popped, c, dmg, yes, t, player, pops, rolls, ternary_77509, k, d, ternary_77513, t0, t1;
	int m, line, ternary, ternary_77504, what, p, old, ternary_77515;
	glm::vec3 at, dir, v0;
	// entity m = VR_Decap_TestTarget(TRUE);
	m = qc::VR_Decap_TestTarget(G->TRUE_);
	// if(m == world)
	if (m == G->world)
	{
		// bprint(sprintf("poptest: %g: no live monster near\n", xTest));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(57778, "poptest: %g: no live monster near\n"), xTest));
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_Decap_HeadZone(m);
	qc::VR_Decap_HeadZone(m);
	// makevectors('0 1 0' * m.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(m)->angles.y);
	// vector at = m.origin + v_forward * xHeadForward + VR_HeadSide(v_forward) + '0 0 1' * xHeadUp;
	v0 = E(m)->origin + (G->v_forward * G->xHeadForward);
	v0 = v0 + qc::VR_HeadSide(G->v_forward);
	at = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * G->xHeadUp);
	// vector dir = normalize(at - (self.origin + self.view_ofs));
	dir = qbi::normalize(at - (E(G->self)->origin + E(G->self)->view_ofs));
	// float quad = VR_Decap_QuadPops(self);
	quad = qc::VR_Decap_QuadPops(G->self);
	// m.frame = 0; // (standing: the head zone's middle is its head's, not where a pain or run frame put it)
	QSETF(m, fld::frame, 231463, 0.0f);
	// if(xTest == 49)
	if (xTest == 49.0f)
	{
		// float n = max(1, cvar_hget(cvarh_vr_decap_poptest_n));
		n = qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_decap_poptest_n));
		// float oldHealth = m.health;
		oldHealth = E(m)->health;
		// float hm = max(1, cvar_hget(cvarh_vr_headshot_mult));
		hm = qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_headshot_mult));
		// for(float cls = 0; cls < 6; ++cls)
		cls_ = 0.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(cls_ < 6.0f)) break;
			// string line = sprintf("poptest: 49 %s on %s (quad %g):", VR_Decap_BluntName(cls), m.classname, quad);
			I(OFS_RETURN) = qc::VR_Decap_BluntName(cls_);
			line = QBUILTINI(qb::sprintf, QSTR(57799, "poptest: 49 %s on %s (quad %g):"), F(OFS_RETURN), QF(E(m)->classname), quad);
			// for(float lvl = 0; lvl < 3; ++lvl)
			lvl = 0.0f;
			for (;;)
			{
				QCPP_LOOP(2);
				if (!(lvl < 3.0f)) break;
				// float armed = 0, popped = 0, c = 0;
				armed = 0.0f;
				popped = 0.0f;
				c = 0.0f;
				// float dmg = VR_Decap_TestBluntBlow(at, cls, lvl) * hm;
				dmg = qc::VR_Decap_TestBluntBlow(at, cls_, lvl) * hm;
				// m.health = 100000;
				QSETF(m, fld::health, 231502, 100000.0f);
				// vr_decap_ent = world;
				G->vr_decap_ent = G->world;
				// vr_decap_time = -1;
				G->vr_decap_time = -1.0f;
				// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, dir);
				qc::VR_Hit_Begin(G->TRUE_, G->TRUE_, at, dir);
				// float yes = VR_Decap_Blow(m, self, dmg);
				yes = qc::VR_Decap_Blow(m, G->self, dmg);
				// VR_Hit_End();
				qc::VR_Hit_End();
				// vr_decap_ent = world;
				G->vr_decap_ent = G->world;
				// c = vr_decap_chance;
				c = G->vr_decap_chance;
				// for(float t = 0; yes && t < n; ++t)
				t = 0.0f;
				for (;;)
				{
					QCPP_LOOP(4);
					if (!(yes && (t < n))) break;
					// vr_decap_chance = c;
					G->vr_decap_chance = c;
					// armed++;
					armed = armed + 1.0f;
					// popped += VR_Decap_Roll(m);
					popped = popped + qc::VR_Decap_Roll(m);
					// }
					t = t + 1.0f;
				}
				// (lvl == 0) ? "soft" : (lvl == 1) ? "medium" : "hard", VR_DECAP_TEST_SPEED[lvl], dmg, c, armed, popped,
				if (lvl == 0.0f)
				{
					ternary = QSTR(57801, "soft");
				}
				else
				{
					if (lvl == 1.0f)
					{
						ternary_77504 = QSTR(55812, "medium");
					}
					else
					{
						ternary_77504 = QSTR(57802, "hard");
					}
					ternary = ternary_77504;
				}
				qc::ArrayGet_VR_DECAP_TEST_SPEED(lvl);
				// popped / max(1, armed)));
				t0 = F(OFS_RETURN);
				t1 = popped / qbi::max_(1.0f, armed);
				QBUILTIN(qb::sprintf, QSTR(57800, " %s %.0fm/s %.0fdmg chance %.4f armed %g popped %g rate %.4f..."), ternary, t0, dmg, c, armed, popped, t1);
				line = QBUILTINI(qb::strcat, line, F(OFS_RETURN));
				// }
				lvl = lvl + 1.0f;
			}
			// bprint(strcat(line, "\n"));
			QBUILTIN(qb::bprint, QBUILTINF(qb::strcat, line, QSTR(53503, "\n")));
			// }
			cls_ = cls_ + 1.0f;
		}
		// m.health = oldHealth;
		QSETF(m, fld::health, 231570, oldHealth);
		// return;
		QCPP_LEAVE(); return;
	}
	// float player = self.takedamage;
	player = E(G->self)->takedamage;
	// float pops = vr_decap_pops;
	pops = G->vr_decap_pops;
	// float rolls = vr_decap_rolls;
	rolls = G->vr_decap_rolls;
	// m.health = (m.classname == "monster_zombie") ? 60 : 1;
	if (QCPP_SEQ(E(m)->classname, QSTR(53628, "monster_zombie")))
	{
		ternary_77509 = 60.0f;
	}
	else
	{
		ternary_77509 = 1.0f;
	}
	QSETF(m, fld::health, 231582, ternary_77509);
	// if(xTest >= 50 && xTest <= 55)
	if ((xTest >= 50.0f) && (xTest <= 55.0f))
	{
		// float k = xTest - 50;
		k = xTest - 50.0f;
		// float d = VR_Decap_TestBluntBlow(at, k, 2);
		d = qc::VR_Decap_TestBluntBlow(at, k, 2.0f);
		// what = sprintf("a hard %s blow (%.0f damage, chance %.4f)", VR_Decap_BluntName(k), d,
		I(OFS_RETURN) = qc::VR_Decap_BluntName(k);
		// VR_Decap_BluntChance(k, VR_DECAP_TEST_SPEED[2], d * max(1, cvar_hget(cvarh_vr_headshot_mult))));
		t0 = F(OFS_RETURN);
		t1 = d * qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_headshot_mult));
		F(OFS_RETURN) = qc::VR_Decap_BluntChance(k, G->VR_DECAP_TEST_SPEED_[2], t1);
		what = QBUILTINI(qb::sprintf, QSTR(57803, "a hard %s blow (%.0f damage, chance %.4f)"), t0, d, F(OFS_RETURN));
		// if(m.classname == "monster_zombie") { d = max(d, 30); }
		if (QCPP_SEQ(E(m)->classname, QSTR(53628, "monster_zombie")))
		{
			d = qbi::max_(d, 30.0f);
		}
		// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, dir);
		qc::VR_Hit_Begin(G->TRUE_, G->TRUE_, at, dir);
		// T_Damage_VRMelee(m, self, self, d);
		qc::T_Damage_VRMelee(m, G->self, G->self, d);
		// VR_Hit_End();
		qc::VR_Hit_End();
		// else
		// entity p = spawn();
	}
	else
	{
		p = QBUILTINI(qb::spawn);
		// p.owner = self;
		QSETI(p, fld::owner, 231634, G->self);
		// p.movetype = MOVETYPE_FLYMISSILE;
		QSETF(p, fld::movetype, 231636, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		// p.solid = SOLID_BBOX;
		QSETF(p, fld::solid, 231638, G->VR_ATT_DAGGER_);
		// p.angles = vectoangles(dir);
		QBUILTIN(qb::vectoangles, dir);
		QSETV3(p, fld::angles, 231642, QV(OFS_RETURN));
		// p.velocity = dir * ((xTest == 58) ? 600 : 1000);
		if (xTest == 58.0f)
		{
			ternary_77513 = 600.0f;
		}
		else
		{
			ternary_77513 = 1000.0f;
		}
		QSETV3(p, fld::velocity, 231650, dir * ternary_77513);
		// setorigin(p, at - dir * 6);
		QBUILTIN(qb::setorigin, p, at - (dir * 6.0f));
		// entity old = self;
		old = G->self;
		// self.takedamage = DAMAGE_NO; // (the blast spares you)
		QSETF(G->self, fld::takedamage, 231658, 0.0f);
		// self = p;
		G->self = p;
		// other = m;
		G->other = m;
		// if(xTest == 56) { what = "a nail"; p.classname = "spike"; spike_touch(); }
		if (xTest == 56.0f)
		{
			what = QSTR(57804, "a nail");
			QSETI(p, fld::classname, 231665, QSTR(55211, "spike"));
			qc::spike_touch();
			// else if(xTest == 57) { what = "a rocket"; p.classname = "missile"; T_MissileTouch(); }
		}
		else if (xTest == 57.0f)
		{
			what = QSTR(54717, "a rocket");
			QSETI(p, fld::classname, 231672, QSTR(55208, "missile"));
			qc::T_MissileTouch();
			// else { what = "a grenade"; p.classname = "grenade"; GrenadeTouch(); }
		}
		else
		{
			what = QSTR(54719, "a grenade");
			QSETI(p, fld::classname, 231677, QSTR(53552, "grenade"));
			qc::GrenadeTouch();
			// self = old;
		}
		G->self = old;
		// self.takedamage = player;
		QSETF(G->self, fld::takedamage, 231681, player);
		// (vr_decap_pops > pops) ? "popped" : "not popped", vr_decap_rolls - rolls));
	}
	if (G->vr_decap_pops > pops)
	{
		ternary_77515 = QSTR(57763, "popped");
	}
	else
	{
		ternary_77515 = QSTR(57784, "not popped");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(57805, "poptest: %g %s at the head of %s (quad %g): %s, rolled %g"), xTest, what, QF(E(m)->classname), quad, ternary_77515, G->vr_decap_rolls - rolls));
	// bprint(sprintf(", headless %g, gibbed %g, health %g\n", m.vr_headless, m.vr_gib, m.health));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(57806, ", headless %g, gibbed %g, health %g\n"), E(m)->vr_headless, E(m)->vr_gib, E(m)->health));
	// };
	QCPP_LEAVE(); return;
}

// vr_decap_test.qc:461
void VR_Decap_Test (float xTest)
{
	QCPP_ENTERF(3399, 4);
	float rejected, heads, before, pops, ternary_77496, dmg, saw, ternary_77507, ternary_77508, weapon, thing, ternary_77515, kind, f, along, speed, ternary_77521, struck, headsNow, rag, t0, t2;
	int small_, g_, player, m, hl, ternary, what, ternary_77499, b, ternary_77520, cb, ternary_77527, ternary_77528, ternary_77531, h;
	glm::vec3 at, playerOrigin, away, aim, down, neck, v0;
	// if(xTest >= 49 && xTest <= 58)
	if ((xTest >= 49.0f) && (xTest <= 58.0f))
	{
		// VR_Decap_BluntTest(xTest);
		qc::VR_Decap_BluntTest(xTest);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xTest >= 40 && xTest <= 48)
	t2 = xTest <= 48.0f;
	if ((xTest >= 40.0f) && t2)
	{
		// VR_Decap_PopTest(xTest);
		qc::VR_Decap_PopTest(xTest);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xTest == 32)
	if (xTest == 32.0f)
	{
		// VR_Gore_Print(sprintf("gremlingrabtest: held=%g\n", ragdollheld(self, cVR_MainHand)));
		QBUILTIN(qb::ragdollheld, G->self, G->TRUE_);
		qc::VR_Gore_Print(QI(QBUILTINF(qb::sprintf, QSTR(57807, "gremlingrabtest: held=%g\n"), F(OFS_RETURN))));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xTest == 30)
	if (xTest == 30.0f)
	{
		// entity small = spawn(); small.vr_rigid = 1; small.classname = "vr_smallgib"; small.vr_sgib = time;
		small_ = QBUILTINI(qb::spawn);
		QSETF(small_, fld::vr_rigid, 231736, 1.0f);
		QSETI(small_, fld::classname, 231738, QSTR(55198, "vr_smallgib"));
		QSETF(small_, fld::vr_sgib, 231740, G->time);
		// float rejected = !VR_Button_Thrown(small);
		rejected = !qc::VR_Button_Thrown(small_);
		// small.classname = "gib"; small.vr_sgib = 0;
		QSETI(small_, fld::classname, 231745, QSTR(54294, "gib"));
		QSETF(small_, fld::vr_sgib, 231747, 0.0f);
		// VR_Gore_Print(sprintf("buttongibtest: small_rejected=%g large_allowed=%g\n", rejected, VR_Button_Thrown(small)));
		F(OFS_RETURN) = qc::VR_Button_Thrown(small_);
		qc::VR_Gore_Print(QI(QBUILTINF(qb::sprintf, QSTR(57808, "buttongibtest: small_rejected=%g large_allowed=%g\n"), rejected, F(OFS_RETURN))));
		// remove(small);
		QBUILTIN(qb::remove, small_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xTest == 31)
	if (xTest == 31.0f)
	{
		// entity g = find(world, classname, "monster_gremlin");
		g_ = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53511, "monster_gremlin"));
		// if(g != world && g.health <= 0)
		if (g_ != G->world && E(g_)->health <= 0.0f)
		{
			// entity player = self; self = g;
			player = G->self;
			G->self = g_;
			// self.solid = SOLID_NOT;
			QSETF(G->self, fld::solid, 231775, 0.0f);
			// gremlin_flip8();
			qc::gremlin_flip8();
			// VR_Corpse_Watch(g);
			qc::VR_Corpse_Watch(g_);
			// self = player;
			G->self = player;
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// float heads = VR_Decap_TestHeads();
	heads = qc::VR_Decap_TestHeads();
	// float before = vr_decap_count;
	before = G->vr_decap_count;
	// float pops = vr_decap_pops;
	pops = G->vr_decap_pops;
	// entity m = VR_Decap_TestTarget((xTest != 5 && xTest != 8 && xTest != 10 && (xTest < 20 || xTest >= 24)));
	t0 = (xTest != 5.0f) && (xTest != 8.0f);
	t2 = xTest != 10.0f;
	t0 = t0 && t2;
	if (QI(t0))
	{
		t2 = (xTest < 20.0f) || (xTest >= 24.0f);
	}
	m = qc::VR_Decap_TestTarget(float(t0 && t2));
	// if(xTest == 33 && m != world)
	if ((xTest == 33.0f) && (m != G->world))
	{
		// LightningDamage(self.origin + self.view_ofs, m.origin + 0.5 * (m.mins + m.maxs), self, 1);
		v0 = E(G->self)->origin + E(G->self)->view_ofs;
		qc::LightningDamage(v0, E(m)->origin + (0.5f * (E(m)->mins + E(m)->maxs)), G->self, 1.0f);
		// VR_Gore_Print(sprintf("bodyshocktest: target=%s health=%g corpse=%g\n", m.classname, m.health, m.vr_corpse));
		qc::VR_Gore_Print(QI(QBUILTINF(qb::sprintf, QSTR(57809, "bodyshocktest: target=%s health=%g corpse=%g\n"), QF(E(m)->classname), E(m)->health, E(m)->vr_corpse)));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xTest == 8)
	if (xTest == 8.0f)
	{
		// for(entity hl = nextent(world); hl; hl = nextent(hl))
		hl = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			QCPP_LOOP(1);
			if (!hl) break;
			// if(hl.vr_headless && !hl.vr_gib && hl.health <= 0 && vlen(hl.origin - self.origin) < 400)
			t0 = E(hl)->vr_headless;
			t2 = t0 != 0.0f;
			if (QI(t2))
			{
				t2 = !E(hl)->vr_gib;
			}
			t0 = t0 && t2;
			if (QI(t0))
			{
				t2 = E(hl)->health <= 0.0f;
			}
			t0 = t0 && t2;
			if (QI(t0))
			{
				t2 = qbi::vlen(E(hl)->origin - E(G->self)->origin) < 400.0f;
			}
			if (t0 && t2)
			{
				// m = hl;
				m = hl;
			}
			// }
			hl = QBUILTINI(qb::nextent, hl);
		}
	}
	// if(m == world)
	if (m == G->world)
	{
		// VR_Gore_Print(sprintf("decaptest: %g: no %s monster near\n", xTest, (xTest == 5 || xTest == 8 || xTest == 10) ? "dead" : "live"));
		t0 = (xTest == 5.0f) || (xTest == 8.0f);
		if (t0 || (xTest == 10.0f))
		{
			ternary = QSTR(54769, "dead");
		}
		else
		{
			ternary = QSTR(57494, "live");
		}
		qc::VR_Gore_Print(QI(QBUILTINF(qb::sprintf, QSTR(57810, "decaptest: %g: no %s monster near\n"), xTest, ternary)));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(isragdoll(m))
	t0 = QBUILTINF(qb::isragdoll, m) != 0.0f;
	if (QI(t0))
	{
		// at = ragdollcut(m, 6);
		at = QBUILTINV(qb::ragdollcut, m, 6.0f);
		// else
		// VR_Decap_HeadZone(m);
	}
	else
	{
		qc::VR_Decap_HeadZone(m);
		// makevectors('0 1 0' * m.angles_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(m)->angles.y);
		// at = m.origin + v_forward * xHeadForward + VR_HeadSide(v_forward) + '0 0 1' * xHeadUp;
		v0 = E(m)->origin + (G->v_forward * G->xHeadForward);
		v0 = v0 + qc::VR_HeadSide(G->v_forward);
		at = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * G->xHeadUp);
		// if(xTest == 19 || xTest == 28)
	}
	if ((xTest == 19.0f) || (xTest == 28.0f))
	{
		// VR_Decap_Sweep(m, xTest == 28 ? 45 : 0);
		if (xTest == 28.0f)
		{
			ternary_77496 = 45.0f;
		}
		else
		{
			ternary_77496 = 0.0f;
		}
		qc::VR_Decap_Sweep(m, ternary_77496);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xTest == 11)
	if (xTest == 11.0f)
	{
		// m.health = 1; // (no blow: the next one kills it, a thrown axe's)
		QSETF(m, fld::health, 231908, 1.0f);
		// VR_Gore_Print(sprintf("decaptest: 11 %s at health 1\n", m.classname));
		qc::VR_Gore_Print(QI(QBUILTINF(qb::sprintf, QSTR(57811, "decaptest: 11 %s at health 1\n"), QF(E(m)->classname))));
		// return;
		QCPP_LEAVE(); return;
	}
	// float dmg = 30;
	dmg = 30.0f;
	// string what = "";
	what = QSTR(53418, "");
	// if(xTest == 8)
	if (xTest == 8.0f)
	{
		// what = "gibbed";
		what = QSTR(57812, "gibbed");
		// T_Damage(m, self, self, 1000);
		qc::T_Damage(m, G->self, G->self, 1000.0f);
		// else if(xTest == 5)
	}
	else if (xTest == 5.0f)
	{
		// what = "a slash at a corpse's head";
		what = QSTR(57813, "a slash at a corpse's head");
		// VR_Decap_TestBlow(at, VR_MTHING_SWORD, VR_MKIND_SLASH, 0.7, 0, 8);
		qc::VR_Decap_TestBlow(at, G->TRUE_, G->cVR_OffHand, 0.699999988f, 0.0f, 8.0f);
		// if(!VR_Decap_CorpseBlow(m, cVR_MainHand, at))
		t0 = qc::VR_Decap_CorpseBlow(m, G->TRUE_, at);
		if (!QI(t0))
		{
			// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, normalize(at - self.origin));
			QSETV(OFS_RETURN, qbi::normalize(at - E(G->self)->origin));
			qc::VR_Hit_Begin(G->TRUE_, G->TRUE_, at, QV(OFS_RETURN));
			// T_Damage(m, self, self, dmg);
			qc::T_Damage(m, G->self, G->self, dmg);
			// VR_Hit_End();
			qc::VR_Hit_End();
		}
		// else if(xTest == 6 || xTest == 10)
	}
	else if ((xTest == 6.0f) || (xTest == 10.0f))
	{
		// what = (xTest == 6) ? "the chainsaw" : "the chainsaw at a corpse's head";
		if (xTest == 6.0f)
		{
			ternary_77499 = QSTR(57711, "the chainsaw");
		}
		else
		{
			ternary_77499 = QSTR(57814, "the chainsaw at a corpse's head");
		}
		what = ternary_77499;
		// if(xTest == 6)
		if (xTest == 6.0f)
		{
			// m.health = 1;
			QSETF(m, fld::health, 231970, 1.0f);
		}
		// VR_Decap_TestBlow(at, VR_MTHING_SAW, VR_MKIND_SLASH, 0.8, 0, 0.5);
		qc::VR_Decap_TestBlow(at, G->QVR_HS_RIGHT_HIP_HOLSTER_, G->cVR_OffHand, 0.800000012f, 0.0f, 0.5f);
		// float saw = VR_Decap_Saw(m, cVR_MainHand, at);
		saw = qc::VR_Decap_Saw(m, G->TRUE_, at);
		// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, normalize(at - self.origin));
		QSETV(OFS_RETURN, qbi::normalize(at - E(G->self)->origin));
		qc::VR_Hit_Begin(G->TRUE_, G->TRUE_, at, QV(OFS_RETURN));
		// VR_DamageCredit_SetWeapon(self, WID_CHAINSAW);
		qc::VR_DamageCredit_SetWeapon(G->self, 14.0f);
		// if(saw != 2)
		if (saw != 2.0f)
		{
			// vr_dmg_dealonly = TRUE; // (a chainsaw's tick: VR_Chainsaw_Cut)
			G->vr_dmg_dealonly = G->TRUE_;
			// T_Damage(m, self, self, 8);
			qc::T_Damage(m, G->self, G->self, 8.0f);
		}
		// VR_Hit_End();
		qc::VR_Hit_End();
		// if(saw == 1)
		if (saw == 1.0f)
		{
			// VR_Decap_After(m);
			qc::VR_Decap_After(m);
		}
		// else if(xTest >= 20 && xTest <= 22)
	}
	else if ((xTest >= 20.0f) && (xTest <= 22.0f))
	{
		// what = "a headshot on a corpse";
		what = QSTR(57815, "a headshot on a corpse");
		// vector playerOrigin = self.origin;
		playerOrigin = E(G->self)->origin;
		// vector away = at - m.origin;
		away = at - E(m)->origin;
		// away_z = 0;
		away.z = 0.0f;
		// setorigin(self, at + normalize(away) * 64 + '0 0 24' - self.view_ofs);
		v0 = qbi::normalize(away) * 64.0f;
		QBUILTIN(qb::setorigin, G->self, ((at + v0) + glm::vec3(0.0f, 0.0f, 24.0f)) - E(G->self)->view_ofs);
		// VR_Decap_TestShot(xTest == 22 ? QVR_DECAP_LIGHTNING : xTest == 21 ? QVR_DECAP_SSG : QVR_DECAP_SHOTGUN, at);
		if (xTest == 22.0f)
		{
			ternary_77507 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
		}
		else
		{
			if (xTest == 21.0f)
			{
				ternary_77508 = G->AID_LAVA_NAILS_;
			}
			else
			{
				ternary_77508 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			}
			ternary_77507 = ternary_77508;
		}
		qc::VR_Decap_TestShot(ternary_77507, at);
		// setorigin(self, playerOrigin);
		QBUILTIN(qb::setorigin, G->self, playerOrigin);
		// else if(xTest >= 23 && xTest <= 27)
	}
	else if ((xTest >= 23.0f) && (xTest <= 27.0f))
	{
		// what = "a blunt head blow";
		what = QSTR(57716, "a blunt head blow");
		// if(xTest == 24 || xTest == 26 || xTest == 27) { m.health = 1; }
		t0 = (xTest == 24.0f) || (xTest == 26.0f);
		if (t0 || (xTest == 27.0f))
		{
			QSETF(m, fld::health, 232056, 1.0f);
		}
		// if(xTest == 25) { m.health = 500; }
		if (xTest == 25.0f)
		{
			QSETF(m, fld::health, 232060, 500.0f);
		}
		// if(xTest == 26) { at = m.origin; what = "a blunt body blow"; }
		if (xTest == 26.0f)
		{
			at = E(m)->origin;
			what = QSTR(57816, "a blunt body blow");
		}
		// VR_Decap_TestBlow(at, VR_MTHING_FIST, VR_MKIND_POMMEL, 0.7, 0, 8);
		qc::VR_Decap_TestBlow(at, G->cVR_OffHand, G->VR_ATT_DAGGER_, 0.699999988f, 0.0f, 8.0f);
		// if(xTest == 27)
		if (xTest == 27.0f)
		{
			// entity b = VR_Blow(cVR_MainHand);
			b = qc::VR_Blow(G->TRUE_);
			// b.mh_thing = VR_MTHING_AXE;
			QSETF(b, fld::mh_thing, 232078, G->VR_ATT_DAGGER_);
			// b.mh_kind = VR_MKIND_SLASH;
			QSETF(b, fld::mh_kind, 232080, 0.0f);
			// b.mh_wid = WID_MJOLNIR;
			QSETF(b, fld::mh_wid, 232082, 3.0f);
			// what = "Mjolnir's head blow";
			what = QSTR(57817, "Mjolnir's head blow");
		}
		// if(xTest == 23)
		if (xTest == 23.0f)
		{
			// if(!VR_Decap_CorpseBlow(m, cVR_MainHand, at)) { T_Damage(m, self, self, dmg); }
			t0 = qc::VR_Decap_CorpseBlow(m, G->TRUE_, at);
			if (!QI(t0))
			{
				qc::T_Damage(m, G->self, G->self, dmg);
			}
			// else
			// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, normalize(at - self.origin));
		}
		else
		{
			QSETV(OFS_RETURN, qbi::normalize(at - E(G->self)->origin));
			qc::VR_Hit_Begin(G->TRUE_, G->TRUE_, at, QV(OFS_RETURN));
			// T_Damage_VRMelee(m, self, self, dmg);
			qc::T_Damage_VRMelee(m, G->self, G->self, dmg);
			// VR_Hit_End();
			qc::VR_Hit_End();
			// else if(xTest >= 12 && xTest <= 18)
		}
	}
	else if ((xTest >= 12.0f) && (xTest <= 18.0f))
	{
		// float weapon = QVR_DECAP_SHOTGUN;
		weapon = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// vector aim = at;
		aim = at;
		// if(xTest == 12) { what = "a shotgun headshot"; m.health = VR_Decap_TestBlastDamage(weapon) - 1; }
		switch (qcpp_case(xTest))
		{
		case 12:
			what = QSTR(57818, "a shotgun headshot");
			t0 = qc::VR_Decap_TestBlastDamage(weapon) - 1.0f;
			QSETF(m, fld::health, 232126, t0);
			// else if(xTest == 13) { weapon = QVR_DECAP_SSG; what = "a super shotgun headshot"; m.health = VR_Decap_TestBlastDamage(weapon) - 1; }
			break;
		case 13:
			weapon = G->AID_LAVA_NAILS_;
			what = QSTR(57819, "a super shotgun headshot");
			t0 = qc::VR_Decap_TestBlastDamage(weapon) - 1.0f;
			QSETF(m, fld::health, 232136, t0);
			// else if(xTest == 14) { weapon = QVR_DECAP_SSG; what = "a super shotgun headshot, overkill"; m.health = 1; }
			break;
		case 14:
			weapon = G->AID_LAVA_NAILS_;
			what = QSTR(57820, "a super shotgun headshot, overkill");
			QSETF(m, fld::health, 232143, 1.0f);
			// else if(xTest == 15) { weapon = QVR_DECAP_LIGHTNING; what = "a lightning bolt at the head"; m.health = 1; }
			break;
		case 15:
			weapon = G->QVR_HS_RIGHT_HIP_HOLSTER_;
			what = QSTR(57821, "a lightning bolt at the head");
			QSETF(m, fld::health, 232150, 1.0f);
			// else if(xTest == 16) { what = "a shotgun body shot"; m.health = 1; aim = m.origin + '0 0 4'; }
			break;
		case 16:
			what = QSTR(57822, "a shotgun body shot");
			QSETF(m, fld::health, 232156, 1.0f);
			aim = E(m)->origin + glm::vec3(0.0f, 0.0f, 4.0f);
			// else if(xTest == 17) { what = "a shotgun headshot not killing"; m.health = max(m.health, 500); }
			break;
		case 17:
			what = QSTR(57823, "a shotgun headshot not killing");
			F(OFS_RETURN) = qbi::max_(E(m)->health, 500.0f);
			QSETF(m, fld::health, 232167, F(OFS_RETURN));
			// else { weapon = QVR_DECAP_LIGHTNING; what = "a lightning bolt at the body"; m.health = 1; aim = m.origin + '0 0 4'; }
			break;
		default:
			weapon = G->QVR_HS_RIGHT_HIP_HOLSTER_;
			what = QSTR(57824, "a lightning bolt at the body");
			QSETF(m, fld::health, 232172, 1.0f);
			aim = E(m)->origin + glm::vec3(0.0f, 0.0f, 4.0f);
			// if(m.classname == "monster_zombie")
			break;
		}
		if (QCPP_SEQ(E(m)->classname, QSTR(53628, "monster_zombie")))
		{
			// m.health = 60; // (a zombie: its own health, as it always is)
			QSETF(m, fld::health, 232179, 60.0f);
		}
		// VR_Gore_Print(sprintf("decaptest: %g at health %g\n", xTest, m.health));
		qc::VR_Gore_Print(QI(QBUILTINF(qb::sprintf, QSTR(57825, "decaptest: %g at health %g\n"), xTest, E(m)->health)));
		// VR_Decap_TestShot(weapon, aim);
		qc::VR_Decap_TestShot(weapon, aim);
		// else
		// float thing = (xTest == 9 || xTest == 61 || xTest == 29) ? VR_MTHING_AXE : VR_MTHING_SWORD;
	}
	else
	{
		t0 = (xTest == 9.0f) || (xTest == 61.0f);
		if (t0 || (xTest == 29.0f))
		{
			ternary_77515 = G->VR_ATT_DAGGER_;
		}
		else
		{
			ternary_77515 = G->TRUE_;
		}
		thing = ternary_77515;
		// float kind = VR_MKIND_SLASH;
		kind = 0.0f;
		// float f = 0.7;
		f = 0.699999988f;
		// float along = 0;
		along = 0.0f;
		// float speed = 8;
		speed = 8.0f;
		// if(xTest == 2) { what = "a stab"; along = 1; }
		switch (qcpp_case(xTest))
		{
		case 2:
			what = QSTR(57725, "a stab");
			along = 1.0f;
			// else if(xTest == 3) { what = "a pommel strike"; f = -0.15; kind = VR_MKIND_POMMEL; }
			break;
		case 3:
			what = QSTR(57826, "a pommel strike");
			f = -0.150000006f;
			kind = G->VR_ATT_DAGGER_;
			// else if(xTest == 4) { what = "a slow slash"; speed = max(0.2, cvar_hget(cvarh_vr_decap_speed) * 0.5); }
			break;
		case 4:
			what = QSTR(57827, "a slow slash");
			t0 = qbi::cvar_hget(G->cvarh_vr_decap_speed) * 0.5f;
			speed = qbi::max_(0.200000003f, t0);
			// else if(xTest == 7) { what = "a slash at full health"; dmg = 10; }
			break;
		case 7:
			what = QSTR(57828, "a slash at full health");
			dmg = 10.0f;
			// else if(xTest == 61) { what = "an axe's slash swept through the neck"; f = 0.85; }
			break;
		case 61:
			what = QSTR(57829, "an axe's slash swept through the neck");
			f = 0.850000024f;
			// else if(xTest == 29)
			break;
		case 29:
			// what = "an axe's chop swept into the upper chest";
			what = QSTR(57830, "an axe's chop swept into the upper chest");
			// f = 0.85;
			f = 0.850000024f;
			// at = at - '0 0 16';
			at = at - glm::vec3(0.0f, 0.0f, 16.0f);
			// else { what = (xTest == 9) ? "an axe's slash" : "a sword's slash"; f = (xTest == 9) ? 0.85 : 0.7; }
			break;
		default:
			if (xTest == 9.0f)
			{
				ternary_77520 = QSTR(57831, "an axe's slash");
			}
			else
			{
				ternary_77520 = QSTR(57832, "a sword's slash");
			}
			what = ternary_77520;
			if (xTest == 9.0f)
			{
				ternary_77521 = 0.850000024f;
			}
			else
			{
				ternary_77521 = 0.699999988f;
			}
			f = ternary_77521;
			// if(xTest != 7)
			break;
		}
		if (xTest != 7.0f)
		{
			// m.health = 1;
			QSETF(m, fld::health, 232257, 1.0f);
		}
		// VR_Decap_TestBlow(at, thing, kind, f, along, speed);
		qc::VR_Decap_TestBlow(at, thing, kind, f, along, speed);
		// if(xTest == 29)
		if (xTest == 29.0f)
		{
			// entity cb = VR_Blow(cVR_MainHand);
			cb = qc::VR_Blow(G->TRUE_);
			// vector down = normalize(cb.mh_c_dir + '0 0 -1');
			down = qbi::normalize(E(cb)->mh_c_dir + glm::vec3(0.0f, 0.0f, -1.0f));
			// cb.mh_c_dir = down;
			QSETV3(cb, fld::mh_c_dir, 232275, down);
			// cb.mh_vgrip = VR_Blow_ToPlaySpace(down) * speed;
			v0 = qc::VR_Blow_ToPlaySpace(down) * speed;
			QSETV3(cb, fld::mh_vgrip, 232280, v0);
			// cb.mh_vfar = cb.mh_vgrip;
			QSETV3(cb, fld::mh_vfar, 232283, E(cb)->mh_vgrip);
			// cb.mh_vnear = cb.mh_vgrip;
			QSETV3(cb, fld::mh_vnear, 232286, E(cb)->mh_vgrip);
		}
		// if(xTest == 61 || xTest == 29)
		if ((xTest == 61.0f) || (xTest == 29.0f))
		{
			// float struck = VR_Decap_TestSweep(m, at);
			struck = qc::VR_Decap_TestSweep(m, at);
			// VR_Gore_Print(sprintf("decaptest: 61 the sweep %s %s%s at %v\n", struck ? "strikes" : "misses", m.classname,
			if (struck != 0.0f)
			{
				ternary_77527 = QSTR(54449, "strikes");
			}
			else
			{
				ternary_77527 = QSTR(53846, "misses");
				// m.vr_knockdown == 1 ? " (knocked down)" : "", VR_Blow(cVR_MainHand).mh_c_pos));
			}
			if (E(m)->vr_knockdown == 1.0f)
			{
				ternary_77528 = QSTR(53742, " (knocked down)");
			}
			else
			{
				ternary_77528 = QSTR(53418, "");
			}
			I(OFS_RETURN) = qc::VR_Blow(G->TRUE_);
			qc::VR_Gore_Print(QI(QBUILTINF(qb::sprintf, QSTR(57833, "decaptest: 61 the sweep %s %s%s at %v\n"), ternary_77527, QF(E(m)->classname), ternary_77528, E(I(OFS_RETURN))->mh_c_pos)));
			// if(!struck)
			if (!QI(struck))
			{
				// m = world;
				m = G->world;
				// else
				// at = VR_Blow(cVR_MainHand).mh_c_pos;
			}
			else
			{
				at = E(qc::VR_Blow(G->TRUE_))->mh_c_pos;
				// if(m != world)
			}
		}
		if (m != G->world)
		{
			// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, normalize(at - self.origin));
			QSETV(OFS_RETURN, qbi::normalize(at - E(G->self)->origin));
			qc::VR_Hit_Begin(G->TRUE_, G->TRUE_, at, QV(OFS_RETURN));
			// T_Damage_VRMelee(m, self, self, dmg);
			qc::T_Damage_VRMelee(m, G->self, G->self, dmg);
			// VR_Hit_End();
			qc::VR_Hit_End();
		}
		// float headsNow = VR_Decap_TestHeads(); // (not in the call's arguments: a call there overwrites the ones before it)
	}
	headsNow = qc::VR_Decap_TestHeads();
	// float rag = isragdoll(m);
	rag = QBUILTINF(qb::isragdoll, m);
	// (vr_decap_count > before) ? "beheaded" : "not beheaded", m.health, m.vr_headless));
	if (G->vr_decap_count > before)
	{
		ternary_77531 = QSTR(57835, "beheaded");
	}
	else
	{
		ternary_77531 = QSTR(57836, "not beheaded");
	}
	qc::VR_Gore_Print(QI(QBUILTINF(qb::sprintf, QSTR(57834, "decaptest: %g %s on %s: %s, health %g, headless %g"), xTest, what, QF(E(m)->classname), ternary_77531, E(m)->health, E(m)->vr_headless)));
	// VR_Gore_Print(sprintf(", ragdoll %g, heads %g -> %g, popped %g, gibbed %g\n", rag, heads, headsNow, vr_decap_pops - pops,
	// m.vr_gib));
	qc::VR_Gore_Print(QI(QBUILTINF(qb::sprintf, QSTR(57837, ", ragdoll %g, heads %g -> %g, popped %g, gibbed %g\n"), rag, heads, headsNow, G->vr_decap_pops - pops, E(m)->vr_gib)));
	// if(vr_decap_count > before && vr_decap_lasthead != world)
	if ((G->vr_decap_count > before) && (G->vr_decap_lasthead != G->world))
	{
		// entity h = vr_decap_lasthead;
		h = G->vr_decap_lasthead;
		// vector neck = ragdollcut(m, 4);
		neck = QBUILTINV(qb::ragdollcut, m, 4.0f);
		// VR_Gore_Print(sprintf("decaptest: head %s at %v (the neck %v), %.0f u/s %v", h.model, h.origin, neck, vlen(h.velocity),
		F(OFS_RETURN) = qbi::vlen(E(h)->velocity);
		// h.velocity));
		qc::VR_Gore_Print(QI(QBUILTINF(qb::sprintf, QSTR(57838, "decaptest: head %s at %v (the neck %v), %.0f u/s %v"), QF(E(h)->model), E(h)->origin, neck, F(OFS_RETURN), E(h)->velocity)));
		// VR_Gore_Print(sprintf(", spin %.1f rad/s %v (gib %g, rigid %g)\n", vlen(h.vr_spin), h.vr_spin, h.vr_gib, h.vr_rigid));
		F(OFS_RETURN) = qbi::vlen(E(h)->vr_spin);
		qc::VR_Gore_Print(QI(QBUILTINF(qb::sprintf, QSTR(57839, ", spin %.1f rad/s %v (gib %g, rigid %g)\n"), F(OFS_RETURN), E(h)->vr_spin, E(h)->vr_gib, E(h)->vr_rigid)));
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_decap_test.qc:722
void VR_Decap_TestFrame ()
{
	QCPP_ENTERF(3400, 2);
	float ask;
	int p, oself;
	bool t0;
	// float ask = cvar_hget(cvarh_vr_decap_test);
	ask = qbi::cvar_hget(G->cvarh_vr_decap_test);
	// if(!ask)
	if (!QI(ask))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cvar_set("vr_decap_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(51865, "vr_decap_test"), QSTR(53518, "0"));
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53476, "player"));
	// if(p == world)
	if (p == G->world)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// entity oself = self;
	oself = G->self;
	// self = p;
	G->self = p;
	// if(cvar_hget(cvarh_vr_gore_test_crowd) > 0)
	t0 = qbi::cvar_hget(G->cvarh_vr_gore_test_crowd) > 0.0f;
	if (t0)
	{
		// VR_Gore_TestCrowd(ask, TRUE);
		qc::VR_Gore_TestCrowd(ask, G->TRUE_);
		// self = oself;
		G->self = oself;
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_Decap_Test(ask);
	qc::VR_Decap_Test(ask);
	// self = oself;
	G->self = oself;
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_lengths ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_lengths (F(OFS_PARM0));
}
void VR_Decap_TestTarget ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Decap_TestTarget (F(OFS_PARM0));
}
void VR_Decap_TestBlow ()
{
	float *const qg = qcvm->globals;
	qc::VR_Decap_TestBlow (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5));
	QCPP_DONEG();
}
void VR_Decap_TestSweep ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Decap_TestSweep (I(OFS_PARM0), QV(OFS_PARM1));
}
void VR_Decap_TestShot ()
{
	float *const qg = qcvm->globals;
	qc::VR_Decap_TestShot (F(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Decap_TestBlastDamage ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Decap_TestBlastDamage (F(OFS_PARM0));
}
void VR_Decap_TestHeads ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Decap_TestHeads ();
}
void VR_Decap_PopTest ()
{
	float *const qg = qcvm->globals;
	qc::VR_Decap_PopTest (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Decap_TestBluntBlow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Decap_TestBluntBlow (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Decap_BluntTest ()
{
	float *const qg = qcvm->globals;
	qc::VR_Decap_BluntTest (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Decap_Test ()
{
	float *const qg = qcvm->globals;
	qc::VR_Decap_Test (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Decap_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Decap_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
