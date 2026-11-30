// vr_ragimpact_test.cpp -- the game code of QuakeC's vr_ragimpact_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_wpnholster.h"
#include "game_globals.h"
#include "game_fields.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_rimp_test_parts = 23429;
} // namespace g
namespace fld
{
constexpr int velocity = 16;
constexpr int vr_rag_letgo = 1155;
constexpr int vr_rag_letgo_hand = 1156;
constexpr int vr_rag_letgo_time = 1157;
constexpr int flags = 76;
constexpr int health = 48;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int error = 9;
constexpr int dprint = 22;
constexpr int nextent = 41;
constexpr int isragdoll = 149;
constexpr int ragdolllimbs = 184;
constexpr int ragdollpoint = 179;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int setorigin = 3;
constexpr int limbplace = 186;
} // namespace qb
} // namespace

namespace qc
{

// vr_ragimpact_test.qc:15
void ArrayGet_vr_rimp_test_parts (float __indexg)
{
	QCPP_ENTERF(24954, 2);
	// vector vr_rimp_test_parts[VR_LIMB_JOINTS];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 13.0f)
		{
			if (__indexg < 7.0f)
			{
				if (__indexg < 4.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG(g::vr_rimp_test_parts); return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG(g::vr_rimp_test_parts + 3); return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG(g::vr_rimp_test_parts + 6); return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG(g::vr_rimp_test_parts + 9); return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG(g::vr_rimp_test_parts + 12); return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG(g::vr_rimp_test_parts + 15); return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG(g::vr_rimp_test_parts + 18); return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG(g::vr_rimp_test_parts + 21); return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG(g::vr_rimp_test_parts + 24); return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG(g::vr_rimp_test_parts + 27); return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG(g::vr_rimp_test_parts + 30); return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG(g::vr_rimp_test_parts + 33); return;
			}
		}
		if (__indexg < 19.0f)
		{
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG(g::vr_rimp_test_parts + 36); return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG(g::vr_rimp_test_parts + 39); return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG(g::vr_rimp_test_parts + 42); return;
				}
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG(g::vr_rimp_test_parts + 45); return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG(g::vr_rimp_test_parts + 48); return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG(g::vr_rimp_test_parts + 51); return;
			}
		}
		if (__indexg < 22.0f)
		{
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG(g::vr_rimp_test_parts + 54); return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG(g::vr_rimp_test_parts + 57); return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG(g::vr_rimp_test_parts + 60); return;
			}
		}
		if (__indexg < 22.0f)
		{
			QCPP_RETURNG(g::vr_rimp_test_parts + 63); return;
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG(g::vr_rimp_test_parts + 66); return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG(g::vr_rimp_test_parts + 69); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 24.0f));
	QCPP_RETURNG(g::vr_rimp_test_parts + 69); return;
}

// vr_ragimpact_test.qc:15
void ArraySet_vr_rimp_test_parts (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF(24955, 2);
	// vector vr_rimp_test_parts[VR_LIMB_JOINTS];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 24.0f))
		{
			if (indexs___ < 13.0f)
			{
				if (indexs___ < 7.0f)
				{
					if (indexs___ < 4.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->vr_rimp_test_parts[0] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_rimp_test_parts[1] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_rimp_test_parts[2] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 4.0f)
					{
						G->vr_rimp_test_parts[3] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 5.0f)
					{
						G->vr_rimp_test_parts[4] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_rimp_test_parts[5] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 10.0f)
				{
					if (indexs___ < 7.0f)
					{
						G->vr_rimp_test_parts[6] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 8.0f)
					{
						G->vr_rimp_test_parts[7] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 9.0f)
					{
						G->vr_rimp_test_parts[8] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 10.0f)
				{
					G->vr_rimp_test_parts[9] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 11.0f)
				{
					G->vr_rimp_test_parts[10] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 12.0f)
				{
					G->vr_rimp_test_parts[11] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 19.0f)
			{
				if (indexs___ < 16.0f)
				{
					if (indexs___ < 13.0f)
					{
						G->vr_rimp_test_parts[12] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 14.0f)
					{
						G->vr_rimp_test_parts[13] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 15.0f)
					{
						G->vr_rimp_test_parts[14] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 16.0f)
				{
					G->vr_rimp_test_parts[15] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 17.0f)
				{
					G->vr_rimp_test_parts[16] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 18.0f)
				{
					G->vr_rimp_test_parts[17] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 22.0f)
			{
				if (indexs___ < 19.0f)
				{
					G->vr_rimp_test_parts[18] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 20.0f)
				{
					G->vr_rimp_test_parts[19] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 21.0f)
				{
					G->vr_rimp_test_parts[20] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 22.0f)
			{
				G->vr_rimp_test_parts[21] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 23.0f)
			{
				G->vr_rimp_test_parts[22] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 24.0f)
			{
				G->vr_rimp_test_parts[23] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}


// vr_ragimpact_test.qc:18
void VR_RagImpact_Test (float xMode)
{
	QCPP_ENTERF(9434, 4);
	float bestDist, down, limbs, i, head, near_, k, speed, up, ternary_77525, part, ternary_77530, ternary_77534, most, sum, n, b, moved, ternary_77547, drop, wall, w, move, full, ternary_77559, t0, t4;
	int ternary, best, m, ternary_77505, ternary_77535;
	glm::vec3 at, ternary_77512, from, dir, mid, on, over, at2, mid_77549, way, v0, v3, v4;
	// if(xMode == 56 || xMode == 57)
	t4 = xMode == 57.0f;
	if ((xMode == 56.0f) || t4)
	{
		// vr_rimp_test = xMode == 56;
		G->vr_rimp_test = xMode == 56.0f;
		// dprint(sprintf("ragimpact test: prints %s\n", vr_rimp_test ? "on" : "off"));
		if (G->vr_rimp_test != 0.0f)
		{
			ternary = QSTR(58909, "on");
		}
		else
		{
			ternary = QSTR(53501, "off");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63967, "ragimpact test: prints %s\n"), ternary));
		// return;
		QCPP_LEAVE(); return;
	}
	// entity best = world;
	best = G->world;
	// float bestDist = 100000;
	bestDist = 100000.0f;
	// for(entity m = nextent(world); m; m = nextent(m))
	m = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		QCPP_LOOP(1);
		if (!m) break;
		// if(!(m.flags & FL_MONSTER) || vlen(m.origin - self.origin) >= bestDist)
		t0 = !(float)((int)E(m)->flags & (int)G->FL_MONSTER_);
		if (!QI(t0))
		{
			t4 = qbi::vlen(E(m)->origin - E(G->self)->origin) >= bestDist;
		}
		if (t0 || t4)
		{
			// continue;
			// float down = m.health > 0 && m.vr_knockdown == 1;
		}
		else
		{
			down = E(m)->health > 0.0f && E(m)->vr_knockdown == 1.0f;
			// if(xMode == 60 || xMode == 61 || xMode == 62 || xMode == 63 || xMode == 64)
			t0 = (xMode == 60.0f) || (xMode == 61.0f);
			t0 = t0 || (xMode == 62.0f);
			t0 = t0 || (xMode == 63.0f);
			t4 = xMode == 64.0f;
			if (t0 || t4)
			{
				// down = ((xMode == 62) ? (m.health > 0) : (isragdoll(m) && !m.vr_gib));
				if (xMode == 62.0f)
				{
					ternary_77505 = QI(E(m)->health > 0.0f);
				}
				else
				{
					t0 = QBUILTINF(qb::isragdoll, m);
					t4 = t0 != 0.0f;
					if (QI(t4))
					{
						t4 = !E(m)->vr_gib;
					}
					ternary_77505 = QI(t0 && t4);
				}
				down = QF(ternary_77505);
				// else if(xMode == 54 || xMode == 55 || xMode == 58 || xMode == 59)
			}
			else
			{
				t0 = (xMode == 54.0f) || (xMode == 55.0f);
				t0 = t0 || (xMode == 58.0f);
				t4 = xMode == 59.0f;
				if (t0 || t4)
				{
					// down = ((m.health > 0) && !m.vr_knockdown);
					t0 = E(m)->health > 0.0f;
					if (QI(t0))
					{
						t4 = !E(m)->vr_knockdown;
					}
					down = t0 && t4;
					// else if(xMode == 50)
				}
				else if (xMode == 50.0f)
				{
					// down = (isragdoll(m) || (m.health > 0));
					t0 = QBUILTINF(qb::isragdoll, m);
					t4 = t0 != 0.0f;
					if (!QI(t4))
					{
						t4 = E(m)->health > 0.0f;
					}
					down = t0 || t4;
				}
				// if(down)
			}
			if (down != 0.0f)
			{
				// best = m;
				best = m;
				// bestDist = vlen(m.origin - self.origin);
				bestDist = qbi::vlen(E(m)->origin - E(G->self)->origin);
			}
			// }
		}
		m = QBUILTINI(qb::nextent, m);
	}
	// if(best == world)
	if (best == G->world)
	{
		// dprint("ragimpact test: no monster\n");
		QBUILTIN(qb::dprint, QSTR(63968, "ragimpact test: no monster\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 50)
	if (xMode == 50.0f)
	{
		// float limbs = 0;
		limbs = 0.0f;
		// for(float i = 1; i < VR_LIMB_JOINTS; i++)
		i = 1.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(i < 24.0f)) break;
			// limbs = max(limbs, best.vr_limb_corpse_dmg[i]);
			limbs = qbi::max_(limbs, QCPP_LOADF(best, (qc::ArrayGet_vr_limb_corpse_dmg(i), I(OFS_RETURN))));
			// }
			i = i + 1.0f;
		}
		// best.classname, best.health, best.vr_knockdown, best.vr_headless, best.vr_limb_corpse_dmg[0], limbs));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63969, "ragimpact state: %s health %g knockdown %g headless %g head ..."), QF(E(best)->classname), E(best)->health, E(best)->vr_knockdown, E(best)->vr_headless, E(best)->vr_limb_corpse_dmg_0_, limbs));
		// vr_decap_count, vr_limb_pops));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63970, "; strikes %g, %.1f damage; decaps %g, limb pops %g"), G->vr_rimp_dealt, G->vr_rimp_total, G->vr_decap_count, G->vr_limb_pops));
		// float head = ragdolllimbs(best, 3);
		head = QBUILTINF(qb::ragdolllimbs, best, 3.0f);
		// vector at = (isragdoll(best) && head >= 0) ? ragdollpoint(best, head, '0 0 0', 1) : best.origin;
		t0 = QBUILTINF(qb::isragdoll, best);
		if (t0 && (head >= 0.0f))
		{
			v0 = QBUILTINV(qb::ragdollpoint, best, head, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
			ternary_77512 = v0;
		}
		else
		{
			ternary_77512 = E(best)->origin;
		}
		at = ternary_77512;
		// VRGetHandPos(cVR_MainHand)));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63971, "; its head at %v, its feet at %.0f; your main hand at %v\n"), at, E(best)->absmin.z, (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f)));
		// dprint(sprintf("ragimpact you: health %g\n", self.health));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63972, "ragimpact you: health %g\n"), E(G->self)->health));
		// dprint(sprintf("ragimpact doll: %s ragdoll %g knockdown %g health %g\n", best.classname, isragdoll(best),
		QBUILTIN(qb::isragdoll, best);
		// best.vr_knockdown, best.health));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63973, "ragimpact doll: %s ragdoll %g knockdown %g health %g\n"), QF(E(best)->classname), F(OFS_RETURN), E(best)->vr_knockdown, E(best)->health));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 51)
	if (xMode == 51.0f)
	{
		// vector from = (best.absmin + best.absmax) * 0.5;
		from = (E(best)->absmin + E(best)->absmax) * 0.5f;
		// vector dir = '0 0 0';
		dir = glm::vec3(0.0f, 0.0f, 0.0f);
		// float near = 2;
		near_ = 2.0f;
		// for(float k = 0; k < 8; k++)
		k = 0.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(k < 8.0f)) break;
			// makevectors('0 1 0' * k * 45);
			QBUILTIN(qb::makevectors, (glm::vec3(0.0f, 1.0f, 0.0f) * k) * 45.0f);
			// traceline(from, from + v_forward * 512, TRUE, best);
			QBUILTIN(qb::traceline, from, from + (G->v_forward * 512.0f), G->TRUE_, best);
			// if(trace_fraction < near)
			if (G->trace_fraction < near_)
			{
				// near = trace_fraction;
				near_ = G->trace_fraction;
				// dir = v_forward;
				dir = G->v_forward;
			}
			// }
			k = k + 1.0f;
		}
		// if(dir == '0 0 0')
		if (qveq(dir, glm::vec3(0.0f, 0.0f, 0.0f)))
		{
			// dir = best.origin - self.origin;
			dir = E(best)->origin - E(G->self)->origin;
			// dir_z = 0;
			dir.z = 0.0f;
			// dir = normalize(dir);
			dir = qbi::normalize(dir);
		}
		// float speed = cvar_hget(cvarh_vr_test_throw_up_speed) * VRMetersToUnits();
		t0 = qbi::cvar_hget(G->cvarh_vr_test_throw_up_speed);
		speed = t0 * qc::VRMetersToUnits();
		// best.velocity = dir * speed + '0 0 1' * 3 * VRMetersToUnits();
		v3 = dir * speed;
		v4 = glm::vec3(0.0f, 0.0f, 3.0f) * qc::VRMetersToUnits();
		QSETV3(best, fld::velocity, 427388, v3 + v4);
		// best.vr_rag_letgo = self;
		QSETI(best, fld::vr_rag_letgo, 427390, G->self);
		// best.vr_rag_letgo_hand = 0;
		QSETF(best, fld::vr_rag_letgo_hand, 427392, 0.0f);
		// best.vr_rag_letgo_time = time;
		QSETF(best, fld::vr_rag_letgo_time, 427394, G->time);
		// cvar_hget(cvarh_vr_test_throw_up_speed), near * 512));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_test_throw_up_speed);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63974, "ragimpact test: %s flung at %.1f m/s at a wall %.0f units aw..."), QF(E(best)->classname), F(OFS_RETURN), near_ * 512.0f));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 52 || xMode == 53)
	if ((xMode == 52.0f) || (xMode == 53.0f))
	{
		// float up = xMode == 52 ? cvar_hget(cvarh_vr_test_drop_height) : 96;
		if (xMode == 52.0f)
		{
			t0 = qbi::cvar_hget(G->cvarh_vr_test_drop_height);
			ternary_77525 = t0;
		}
		else
		{
			ternary_77525 = 96.0f;
		}
		up = ternary_77525;
		// vector mid = (best.absmin + best.absmax) * 0.5;
		mid = (E(best)->absmin + E(best)->absmax) * 0.5f;
		// setorigin(self, mid + '0 0 1' * (up - self.mins_z));
		QBUILTIN(qb::setorigin, G->self, mid + (glm::vec3(0.0f, 0.0f, 1.0f) * (up - E(G->self)->mins.z)));
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 427431, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.flags = self.flags - (self.flags & FL_ONGROUND);
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		QSETF(G->self, fld::flags, 427437, t0);
		// dprint(sprintf("ragimpact test: you %g units over %s\n", up, best.classname));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63975, "ragimpact test: you %g units over %s\n"), up, QF(E(best)->classname)));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 60 || xMode == 61)
	if ((xMode == 60.0f) || (xMode == 61.0f))
	{
		// float part = (xMode == 60) ? ragdolllimbs(best, 3) : ragdolllimbs(best, 6, 6);
		if (xMode == 60.0f)
		{
			t0 = QBUILTINF(qb::ragdolllimbs, best, 3.0f);
			ternary_77530 = t0;
		}
		else
		{
			ternary_77530 = QBUILTINF(qb::ragdolllimbs, best, 6.0f, 6.0f);
		}
		part = ternary_77530;
		// if(part < 0)
		if (part < 0.0f)
		{
			// dprint(sprintf("ragimpact test: %s has no such part\n", best.classname));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63976, "ragimpact test: %s has no such part\n"), QF(E(best)->classname)));
			// return;
			QCPP_LEAVE(); return;
		}
		// vector on = limbplace(best, part, (xMode == 60) ? 0 : 3); // (the head's middle; a point on the shin)
		if (xMode == 60.0f)
		{
			ternary_77534 = 0.0f;
		}
		else
		{
			ternary_77534 = 3.0f;
		}
		on = QBUILTINV(qb::limbplace, best, part, ternary_77534);
		// traceline(on, on - '0 0 256', TRUE, best);
		QBUILTIN(qb::traceline, on, on - glm::vec3(0.0f, 0.0f, 256.0f), G->TRUE_, best);
		// on_z = trace_endpos_z + cvar_hget(cvarh_vr_test_drop_height);
		on.z = G->trace_endpos.z + qbi::cvar_hget(G->cvarh_vr_test_drop_height);
		// setorigin(self, on - '0 0 1' * self.mins_z);
		QBUILTIN(qb::setorigin, G->self, on - (glm::vec3(0.0f, 0.0f, 1.0f) * E(G->self)->mins.z));
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 427497, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.flags = self.flags - (self.flags & FL_ONGROUND);
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		QSETF(G->self, fld::flags, 427503, t0);
		// dprint(sprintf("ragimpact test: you %g units over %s's %s (health %g)\n", cvar_hget(cvarh_vr_test_drop_height),
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_test_drop_height);
		// best.classname, (xMode == 60) ? "head" : "left shin", best.health));
		t4 = F(OFS_RETURN);
		if (xMode == 60.0f)
		{
			ternary_77535 = QSTR(57789, "head");
		}
		else
		{
			ternary_77535 = QSTR(63978, "left shin");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63977, "ragimpact test: you %g units over %s's %s (health %g)\n"), t4, QF(E(best)->classname), ternary_77535, E(best)->health));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 63)
	if (xMode == 63.0f)
	{
		// vector over = (best.absmin + best.absmax) * 0.5;
		over = (E(best)->absmin + E(best)->absmax) * 0.5f;
		// traceline(over, over - '0 0 256', TRUE, best);
		QBUILTIN(qb::traceline, over, over - glm::vec3(0.0f, 0.0f, 256.0f), G->TRUE_, best);
		// over_z = trace_endpos_z + cvar_hget(cvarh_vr_test_drop_height);
		over.z = G->trace_endpos.z + qbi::cvar_hget(G->cvarh_vr_test_drop_height);
		// setorigin(self, over - '0 0 1' * self.mins_z);
		QBUILTIN(qb::setorigin, G->self, over - (glm::vec3(0.0f, 0.0f, 1.0f) * E(G->self)->mins.z));
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 427543, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.flags = self.flags - (self.flags & FL_ONGROUND);
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		QSETF(G->self, fld::flags, 427549, t0);
		// dprint(sprintf("ragimpact test: you %g units over %s's middle (health %g)\n", cvar_hget(cvarh_vr_test_drop_height),
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_test_drop_height);
		// best.classname, best.health));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63979, "ragimpact test: you %g units over %s's middle (health %g)\n"), F(OFS_RETURN), QF(E(best)->classname), E(best)->health));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 64)
	if (xMode == 64.0f)
	{
		// float most = 0;
		most = 0.0f;
		// float sum = 0;
		sum = 0.0f;
		// float n = 0;
		n = 0.0f;
		// for(float b = 0; b < VR_LIMB_JOINTS; b++)
		b = 0.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(b < 24.0f)) break;
			// vector at2 = ragdollpoint(best, b, '0 0 0', 1);
			at2 = QBUILTINV(qb::ragdollpoint, best, b, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
			// if(at2 == '0 0 0')
			if (qveq(at2, glm::vec3(0.0f, 0.0f, 0.0f)))
			{
				// continue;
				// if(vr_rimp_test_kept)
			}
			else if (G->vr_rimp_test_kept != 0.0f)
			{
				// float moved = vlen(at2 - vr_rimp_test_parts[b]);
				moved = qbi::vlen(at2 - (qc::ArrayGet_vr_rimp_test_parts((b * 3.0f) / 3.0f), QV(OFS_RETURN)));
				// most = max(most, moved);
				most = qbi::max_(most, moved);
				// sum = sum + moved;
				sum = sum + moved;
				// n = n + 1;
				n = n + 1.0f;
				// else
				// vr_rimp_test_parts[b] = at2;
			}
			else
			{
				qc::ArraySet_vr_rimp_test_parts((b * 3.0f) / 3.0f, at2);
				// }
			}
			b = b + 1.0f;
		}
		// if(vr_rimp_test_kept)
		if (G->vr_rimp_test_kept != 0.0f)
		{
			// most, n > 0 ? sum / n : 0));
			if (n > 0.0f)
			{
				ternary_77547 = sum / n;
			}
			else
			{
				ternary_77547 = 0.0f;
			}
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63982, "ragimpact parts: %s, %g parts moved %.1f units at most, %.1f..."), QF(E(best)->classname), n, most, ternary_77547));
			// else
			// ragdollpoint(best, ragdolllimbs(best, 3), '0 0 0', 1)));
		}
		else
		{
			QBUILTIN(qb::ragdolllimbs, best, 3.0f);
			QBUILTIN(qb::ragdollpoint, best, F(OFS_RETURN), glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63983, "ragimpact parts: %s, its parts' places kept (head at %v)\n"), QF(E(best)->classname), QV(OFS_RETURN)));
			// vr_rimp_test_kept = 1;
		}
		G->vr_rimp_test_kept = 1.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 65)
	if (xMode == 65.0f)
	{
		// T_Damage(best, self, self, 1);
		qc::T_Damage(best, G->self, G->self, 1.0f);
		// best.health, time - best.vr_kd_since, best.vr_kd_until - best.vr_kd_since));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63984, "ragimpact test: %s hit for 1 (health %g), %.2f s down, up at..."), QF(E(best)->classname), E(best)->health, G->time - E(best)->vr_kd_since, E(best)->vr_kd_until - E(best)->vr_kd_since));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 62)
	if (xMode == 62.0f)
	{
		// T_Damage(best, world, self, best.health + 1);
		qc::T_Damage(best, G->world, G->self, E(best)->health + 1.0f);
		// dprint(sprintf("ragimpact test: %s killed, ragdoll %g\n", best.classname, isragdoll(best)));
		QBUILTIN(qb::isragdoll, best);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63985, "ragimpact test: %s killed, ragdoll %g\n"), QF(E(best)->classname), F(OFS_RETURN)));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 59)
	if (xMode == 59.0f)
	{
		// float drop = cvar_hget(cvarh_vr_test_drop_height);
		drop = qbi::cvar_hget(G->cvarh_vr_test_drop_height);
		// setorigin(self, best.origin + '0 0 1' * (best.maxs_z + drop - self.mins_z));
		QBUILTIN(qb::setorigin, G->self, E(best)->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * ((E(best)->maxs.z + drop) - E(G->self)->mins.z)));
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 427685, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.flags = self.flags - (self.flags & FL_ONGROUND);
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		QSETF(G->self, fld::flags, 427691, t0);
		// dprint(sprintf("ragimpact test: you %g units over standing %s (health %g)\n", drop, best.classname, best.health));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63986, "ragimpact test: you %g units over standing %s (health %g)\n"), drop, QF(E(best)->classname), E(best)->health));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 58)
	if (xMode == 58.0f)
	{
		// vector mid = (best.absmin + best.absmax) * 0.5;
		mid_77549 = (E(best)->absmin + E(best)->absmax) * 0.5f;
		// float wall = 2;
		wall = 2.0f;
		// vector way = '0 0 0';
		way = glm::vec3(0.0f, 0.0f, 0.0f);
		// for(float w = 0; w < 8; w++)
		w = 0.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(w < 8.0f)) break;
			// makevectors('0 1 0' * w * 45);
			QBUILTIN(qb::makevectors, (glm::vec3(0.0f, 1.0f, 0.0f) * w) * 45.0f);
			// traceline(mid, mid + v_forward * 512, TRUE, best);
			QBUILTIN(qb::traceline, mid_77549, mid_77549 + (G->v_forward * 512.0f), G->TRUE_, best);
			// if(trace_fraction < wall)
			if (G->trace_fraction < wall)
			{
				// wall = trace_fraction;
				wall = G->trace_fraction;
				// way = v_forward;
				way = G->v_forward;
			}
			// }
			w = w + 1.0f;
		}
		// if(way == '0 0 0')
		if (qveq(way, glm::vec3(0.0f, 0.0f, 0.0f)))
		{
			// dprint("ragimpact test: no wall near\n");
			QBUILTIN(qb::dprint, QSTR(63987, "ragimpact test: no wall near\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// float move = wall * 512 - 48 - best.maxs_x;
		move = ((wall * 512.0f) - 48.0f) - E(best)->maxs.x;
		// setorigin(best, best.origin + way * move);
		QBUILTIN(qb::setorigin, best, E(best)->origin + (way * move));
		// dprint(sprintf("ragimpact test: %s moved %.0f units towards a wall, 48 off it\n", best.classname, move));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63988, "ragimpact test: %s moved %.0f units towards a wall, 48 off i..."), QF(E(best)->classname), move));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 54)
	if (xMode == 54.0f)
	{
		// VR_Manhandle_Shaken(best);
		qc::VR_Manhandle_Shaken(best);
		// dprint(sprintf("ragimpact test: %s staggered now\n", best.classname));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63989, "ragimpact test: %s staggered now\n"), QF(E(best)->classname)));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xMode == 55)
	if (xMode == 55.0f)
	{
		// float full = best.max_health > 0 ? best.max_health : best.health;
		if (E(best)->max_health > 0.0f)
		{
			ternary_77559 = E(best)->max_health;
		}
		else
		{
			ternary_77559 = E(best)->health;
		}
		full = ternary_77559;
		// best.health = max(1, rint(full * 0.2));
		F(OFS_RETURN) = qbi::rint(full * 0.200000003f);
		F(OFS_RETURN) = qbi::max_(1.0f, F(OFS_RETURN));
		QSETF(best, fld::health, 427774, F(OFS_RETURN));
		// dprint(sprintf("ragimpact test: %s at %g of %g health\n", best.classname, best.health, full));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63990, "ragimpact test: %s at %g of %g health\n"), QF(E(best)->classname), E(best)->health, full));
		// return;
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_vr_rimp_test_parts ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_rimp_test_parts (F(OFS_PARM0));
}
void ArraySet_vr_rimp_test_parts ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_rimp_test_parts (F(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void VR_RagImpact_Test ()
{
	float *const qg = qcvm->globals;
	qc::VR_RagImpact_Test (F(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
