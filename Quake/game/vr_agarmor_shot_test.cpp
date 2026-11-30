// vr_agarmor_shot_test.cpp -- the game code of QuakeC's vr_agarmor_shot_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_agarmor.h"
#include "decls/combat.h"
#include "decls/rogue.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/weapons.h"
#include "gview/vr_agarmor_shot_test.h"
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
constexpr int flags = 76;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int ragdollbone = 176;
constexpr int limbpiece = 187;
constexpr int makevectors = 2;
constexpr int find = 17;
constexpr int traceline = 15;
constexpr int sprintf = 65;
constexpr int remove = 14;
constexpr int droptofloor = 30;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int limbplace = 186;
constexpr int isragdoll = 149;
constexpr int localcmd = 39;
constexpr int propvalue = 118;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ARS_NoPain = 4424;
constexpr int VR_ARS_Body = 4425;
constexpr int VR_ARS_Still = 4426;
constexpr int VR_ARS_Pool = 4427;
constexpr int VR_ARS_Meets = 4428;
constexpr int VR_ARS_Line = 4429;
constexpr int VR_ARS_WeaponName = 4430;
constexpr int VR_ARS_Fire = 4432;
constexpr int VR_ARS_End = 4433;
constexpr int VR_ARS_PartsVel = 4434;
constexpr int VR_ARS_Frame = 4435;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_agarmor_shot_test.qc:44
void VR_ARS_NoPain (int, float)
{
	const FnFrame frame (fnum::VR_ARS_NoPain, 1);
	// void(entity attacker, float damage) VR_ARS_NoPain = {};
}

// vr_agarmor_shot_test.qc:47
int VR_ARS_Body (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Body, 2);
	int ternary, ternary_77501, ternary_77502;
	// return i == 0 ? vr_ars_e0 : i == 1 ? vr_ars_e1 : i == 2 ? vr_ars_e2 : vr_ars_e3;
	if (i == 0.0f)
	{
		ternary = G->vr_ars_e0.ofs ();
		return ternary;
	}
	if (i == 1.0f)
	{
		ternary_77501 = G->vr_ars_e1.ofs ();
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = G->vr_ars_e2.ofs ();
		}
		else
		{
			ternary_77502 = G->vr_ars_e3.ofs ();
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_agarmor_shot_test.qc:53
void VR_ARS_Still (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Still, 15);
	// e.think = SUB_Null;
	Ent (e).set (&qfields::think, G->SUB_Null);
	// e.nextthink = 0;
	Ent (e).set (&qfields::nextthink, 0.0f);
	// e.th_pain = VR_ARS_NoPain;
	Ent (e).set (&qfields::th_pain, G->VR_ARS_NoPain);
	// e.health = 1000;
	Ent (e).set (&qfields::health, 1000.0f);
	// e.takedamage = DAMAGE_AIM;
	Ent (e).set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// e.flags = e.flags | FL_MONSTER;
	Ent (e).set (&qfields::flags, (float)((int)E(e)->flags | (int)G->FL_MONSTER_));
	// };
}

// vr_agarmor_shot_test.qc:65
float VR_ARS_Pool (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Pool, 2);
	float i, s, t0;
	// float i, s = 0;
	s = 0.0f;
	// for(i = 0; i < VR_AR_PIECES; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->MOVETYPE_BOUNCE_)) break;
		// s = s + e.vr_ar_hp[i];
		t0 = QCPP_LOADF(e, (qc::ArrayGet_vr_ar_hp(i), I(OFS_RETURN)));
		s = s + t0;
		// }
		i = i + 1.0f;
	}
	// return s;
	return s;
}

// vr_agarmor_shot_test.qc:84
float VR_ARS_Meets (int e, float i, glm::vec3 at, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Meets, 2);
	float j, t3, t4;
	glm::vec3 su, ternary, sw, off, ternary_77520, ternary_77523, ternary_77526, ternary_77529, v0;
	// vector su = fabs(dir_z) < 0.9 ? normalize([dir_y, -dir_x, 0]) : normalize([0, dir_z, -dir_y]);
	t3 = qbi::fabs(dir.z) < 0.899999976f;
	if (QI(t3))
	{
		v0.x = dir.y;
		v0.y = 0.0f - dir.x;
		v0.z = 0.0f;
		v0 = qbi::normalize(v0);
		ternary = v0;
	}
	else
	{
		v0.x = 0.0f;
		v0.y = dir.z;
		v0.z = 0.0f - dir.y;
		ternary = qbi::normalize(v0);
	}
	su = ternary;
	// vector sw = [dir_y * su_z - dir_z * su_y, dir_z * su_x - dir_x * su_z, dir_x * su_y - dir_y * su_x];
	t3 = (dir.y * su.z) - (dir.z * su.y);
	t4 = (dir.z * su.x) - (dir.x * su.z);
	v0.x = t3;
	v0.y = t4;
	v0.z = (dir.x * su.y) - (dir.y * su.x);
	sw = v0;
	// for(j = 0; j < 5; j++)
	j = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(j < 5.0f)) break;
		// vector off = j == 0 ? '0 0 0' : j == 1 ? su * 0.5 : j == 2 ? su * -0.5 : j == 3 ? sw * 0.5 : sw * -0.5;
		if (j == 0.0f)
		{
			ternary_77520 = glm::vec3(0.0f, 0.0f, 0.0f);
		}
		else
		{
			if (j == 1.0f)
			{
				ternary_77523 = su * 0.5f;
			}
			else
			{
				if (j == 2.0f)
				{
					ternary_77526 = su * -0.5f;
				}
				else
				{
					if (j == 3.0f)
					{
						ternary_77529 = sw * 0.5f;
					}
					else
					{
						ternary_77529 = sw * -0.5f;
					}
					ternary_77526 = ternary_77529;
				}
				ternary_77523 = ternary_77526;
			}
			ternary_77520 = ternary_77523;
		}
		off = ternary_77520;
		// if(ragdollbone(e, at + off, QVR_ARMOR_SHOT, dir) != i)
		t3 = QBUILTINF(qb::ragdollbone, e, at + off, G->QVR_ARMOR_SHOT_, dir) != i;
		if (QI(t3))
		{
			// return FALSE;
			return 0.0f;
		}
		// }
		j = j + 1.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_agarmor_shot_test.qc:105
glm::vec3 VR_ARS_Line (int e, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Line, 4);
	float k, pt, kk, az, tilt, ternary_77549, k2, ternary_77551, wayClear, t0, t8;
	int pl;
	glm::vec3 nrm, tu, ternary, tw, mid, lo, hi, at, ternary_77528, ternary_77531, ternary_77534, ternary_77537, radial, out, ternary_77552, ternary_77555, ternary_77558, ternary_77561, ternary_77564, ternary_77567, v0, v1, v2;
	// vector nrm = limbpiece(e, i, 15);
	nrm = QBUILTINV(qb::limbpiece, e, i, 15.0f);
	// makevectors([0, e.angles_y, 0]);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(e)->angles.y);
	// entity pl = VR_Player();
	pl = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// vector tu = fabs(nrm_z) < 0.9 ? normalize([nrm_y, -nrm_x, 0]) : normalize([0, nrm_z, -nrm_y]); // (nrm x up, nrm x x)
	t0 = qbi::fabs(nrm.z) < 0.899999976f;
	if (QI(t0))
	{
		v0.x = nrm.y;
		v0.y = 0.0f - nrm.x;
		v0.z = 0.0f;
		v0 = qbi::normalize(v0);
		ternary = v0;
	}
	else
	{
		v0.x = 0.0f;
		v0.y = nrm.z;
		v0.z = 0.0f - nrm.y;
		ternary = qbi::normalize(v0);
	}
	tu = ternary;
	// vector tw = [nrm_y * tu_z - nrm_z * tu_y, nrm_z * tu_x - nrm_x * tu_z, nrm_x * tu_y - nrm_y * tu_x];
	t0 = (nrm.y * tu.z) - (nrm.z * tu.y);
	t8 = (nrm.z * tu.x) - (nrm.x * tu.z);
	v0.x = t0;
	v0.y = t8;
	v0.z = (nrm.x * tu.y) - (nrm.y * tu.x);
	tw = v0;
	// vector mid = limbpiece(e, i, 14), lo = limbpiece(e, i, 12), hi = limbpiece(e, i, 13);
	mid = QBUILTINV(qb::limbpiece, e, i, 14.0f);
	lo = QBUILTINV(qb::limbpiece, e, i, 12.0f);
	hi = QBUILTINV(qb::limbpiece, e, i, 13.0f);
	// for(k = 0; k < 115; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < 115.0f)) break;
		// float pt = floor(k / 23);
		pt = qbi::floor(k / 23.0f);
		// vector at = pt == 0 ? mid : pt == 1 ? (mid + lo) * 0.5 : pt == 2 ? (mid + hi) * 0.5 : pt == 3 ? lo : hi;
		if (pt == 0.0f)
		{
			ternary_77528 = mid;
		}
		else
		{
			if (pt == 1.0f)
			{
				ternary_77531 = (mid + lo) * 0.5f;
			}
			else
			{
				if (pt == 2.0f)
				{
					ternary_77534 = (mid + hi) * 0.5f;
				}
				else
				{
					if (pt == 3.0f)
					{
						ternary_77537 = lo;
					}
					else
					{
						ternary_77537 = hi;
					}
					ternary_77534 = ternary_77537;
				}
				ternary_77531 = ternary_77534;
			}
			ternary_77528 = ternary_77531;
		}
		at = ternary_77528;
		// vr_ars_lineat = at;
		G->vr_ars_lineat = at;
		// vector radial = at - e.origin;
		radial = at - E(e)->origin;
		// radial_z = 0;
		radial.z = 0.0f;
		// radial = normalize(radial);
		radial = qbi::normalize(radial);
		// float kk = k - floor(k / 23) * 23;
		t0 = qbi::floor(k / 23.0f) * 23.0f;
		kk = k - t0;
		// if(kk >= 1 && kk <= 16)
		if ((kk >= 1.0f) && (kk <= 16.0f))
		{
			// float az = (kk - 1) * 45 * 0.0174533, tilt = (kk <= 8 ? 25 : 40) * 0.0174533; // (radians)
			az = ((kk - 1.0f) * 45.0f) * 0.0174532998f;
			if (kk <= 8.0f)
			{
				ternary_77549 = 25.0f;
			}
			else
			{
				ternary_77549 = 40.0f;
			}
			tilt = ternary_77549 * 0.0174532998f;
			// out = nrm * cos(tilt) + (tu * cos(az) + tw * sin(az)) * sin(tilt);
			v0 = nrm * qbi::cos(tilt);
			v1 = tu * qbi::cos(az);
			v2 = tw * qbi::sin(az);
			v1 = v1 + v2;
			v1 = v1 * qbi::sin(tilt);
			out = v0 + v1;
			// else
			// float k2 = kk == 0 ? 0 : kk - 16;
		}
		else
		{
			if (kk == 0.0f)
			{
				ternary_77551 = 0.0f;
			}
			else
			{
				ternary_77551 = kk - 16.0f;
			}
			k2 = ternary_77551;
			// out = k2 == 0 ? nrm : k2 == 1 ? radial : k2 == 2 ? v_forward : k2 == 3 ? v_right : k2 == 4 ? -v_right : k2 == 5 ? '0 0 1' : -v_forward;
			if (k2 == 0.0f)
			{
				ternary_77552 = nrm;
			}
			else
			{
				if (k2 == 1.0f)
				{
					ternary_77555 = radial;
				}
				else
				{
					if (k2 == 2.0f)
					{
						ternary_77558 = G->v_forward;
					}
					else
					{
						if (k2 == 3.0f)
						{
							ternary_77561 = G->v_right;
						}
						else
						{
							if (k2 == 4.0f)
							{
								ternary_77564 = glm::vec3(0.0f, 0.0f, 0.0f) - G->v_right;
							}
							else
							{
								if (k2 == 5.0f)
								{
									ternary_77567 = glm::vec3(0.0f, 0.0f, 1.0f);
								}
								else
								{
									ternary_77567 = glm::vec3(0.0f, 0.0f, 0.0f) - G->v_forward;
								}
								ternary_77564 = ternary_77567;
							}
							ternary_77561 = ternary_77564;
						}
						ternary_77558 = ternary_77561;
					}
					ternary_77555 = ternary_77558;
				}
				ternary_77552 = ternary_77555;
			}
			out = ternary_77552;
			// if(out * nrm < 0.7)
		}
		if (qdot(out, nrm) < 0.699999988f)
		{
			// continue;
			// traceline(at + out * 56, at, TRUE, pl); // (nomonsters)
		}
		else
		{
			QBUILTIN(qb::traceline, at + (out * 56.0f), at, G->TRUE_, pl);
			// float wayClear = (!trace_startsolid && (trace_fraction == 1));
			t8 = G->trace_fraction == 1.0f;
			wayClear = (!G->trace_startsolid) && t8;
			// traceline(at + out * 56, at - out * 8, MOVE_HITMODEL, pl);
			QBUILTIN(qb::traceline, at + (out * 56.0f), at - (out * 8.0f), G->FL_ONGROUND_, pl);
			// if(wayClear && (trace_ent == e) && (vlen(trace_endpos - at) < 3.5) && VR_ARS_Meets(e, i, at, -out))
			t0 = wayClear && (G->trace_ent.ofs () == e);
			if (QI(t0))
			{
				t8 = qbi::vlen(G->trace_endpos - at) < 3.5f;
			}
			t0 = t0 && t8;
			if (QI(t0))
			{
				F(OFS_RETURN) = qc::VR_ARS_Meets(e, i, at, glm::vec3(0.0f, 0.0f, 0.0f) - out);
			}
			if (t0 && F(OFS_RETURN))
			{
				// return out;
				return out;
			}
			// if(k == 0)
			if (k == 0.0f)
			{
				// vr_ars_why = sprintf("its normal %v met %s %.1f from it", nrm, trace_ent.classname, vlen(trace_endpos - at));
				F(OFS_RETURN) = qbi::vlen(G->trace_endpos - at);
				G->vr_ars_why = game::Str (QBUILTINI(qb::sprintf, QSTR(60451, "its normal %v met %s %.1f from it"), nrm, E(G->trace_ent)->classname.bits (), F(OFS_RETURN)));
			}
			// }
		}
		k = k + 1.0f;
	}
	// vr_ars_lineat = limbpiece(e, i, 14);
	G->vr_ars_lineat = QBUILTINV(qb::limbpiece, e, i, 14.0f);
	// return '0 0 0';
	return glm::vec3(0.0f, 0.0f, 0.0f);
}

// vr_agarmor_shot_test.qc:160
int VR_ARS_WeaponName (float w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_WeaponName, 2);
	int ternary, ternary_77501, ternary_77502, ternary_77503;
	// return w == 0 ? "pellet" : w == 1 ? "revolver" : w == 2 ? "nail" : w == 3 ? "plasma" : "rocket";
	if (w == 0.0f)
	{
		ternary = QSTR(60452, "pellet");
		return ternary;
	}
	if (w == 1.0f)
	{
		ternary_77501 = QSTR(58166, "revolver");
	}
	else
	{
		if (w == 2.0f)
		{
			ternary_77502 = QSTR(57641, "nail");
		}
		else
		{
			if (w == 3.0f)
			{
				ternary_77503 = QSTR(53560, "plasma");
			}
			else
			{
				ternary_77503 = QSTR(53558, "rocket");
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_agarmor_shot_test.qc:166
void VR_ARS_Judge ()
{
	QCPP_ENTERF(4431, 3);
	float b, i, w, took, plates, ok, t0;
	int e, head, ternary;
	glm::vec3 v0;
	// entity e = vr_ars_targ;
	e = G->vr_ars_targ.ofs ();
	// float b = floor(vr_ars_n / 50), i = floor(vr_ars_n / 5) - b * 10, w = vr_ars_n - floor(vr_ars_n / 5) * 5;
	b = qbi::floor(G->vr_ars_n / 50.0f);
	i = qbi::floor(G->vr_ars_n / 5.0f) - (b * 10.0f);
	t0 = qbi::floor(G->vr_ars_n / 5.0f) * 5.0f;
	w = G->vr_ars_n - t0;
	// float took = vr_ars_h0 - e.health;
	took = G->vr_ars_h0 - E(e)->health;
	// float plates = vr_ars_hp0 - VR_ARS_Pool(e);
	F(OFS_RETURN) = qc::VR_ARS_Pool(e);
	plates = G->vr_ars_hp0 - F(OFS_RETURN);
	// float ok = (took <= 0) && ((plates > 0) || (e.vr_ar_mask != vr_ars_m0));
	ok = took <= 0.0f && (plates > 0.0f || E(e)->vr_ar_mask != G->vr_ars_m0);
	// if(!ok && w >= 2 && vr_proj_target != e)
	t0 = (!ok) && (w >= 2.0f);
	if (t0 && (G->vr_proj_target.ofs () != e))
	{
		// vr_ars_missed = vr_ars_missed + 1;
		G->vr_ars_missed = G->vr_ars_missed + 1.0f;
		// b, i, VR_ARS_WeaponName(w), vr_proj_target.classname, took, plates));
		I(OFS_RETURN) = qc::VR_ARS_WeaponName(w);
		qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(60453, "agarmor shot test: kind %g piece %g %s: missed the body (met..."), b, i, F(OFS_RETURN), E(G->vr_proj_target)->classname.bits (), took, plates)));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!ok)
	if (!QI(ok))
	{
		// vr_ars_fails = vr_ars_fails + 1;
		G->vr_ars_fails = G->vr_ars_fails + 1.0f;
		// VR_Test_Count(FALSE);
		qc::VR_Test_Count(G->cVR_OffHand);
		// b, i, VR_ARS_WeaponName(w), took, plates, vr_ars_m0, e.vr_ar_mask);
		I(OFS_RETURN) = qc::VR_ARS_WeaponName(w);
		head = QBUILTINI(qb::sprintf, QSTR(60454, "agarmor shot test: FAIL kind %g piece %g %s: the body took %..."), b, i, F(OFS_RETURN), took, plates, G->vr_ars_m0, E(e)->vr_ar_mask);
		// head = sprintf("%s shot asked %g, its piece %g, %s at %v;", head, vr_ar_shots - vr_ars_shots0, vr_ar_shot_piece,
		t0 = G->vr_ar_shots - G->vr_ars_shots0;
		// (vr_ar_shot_ent == e) ? "on it" : "elsewhere", vr_ar_shot_at - vr_ars_at);
		if (G->vr_ar_shot_ent.ofs () == e)
		{
			ternary = QSTR(58507, "on it");
		}
		else
		{
			ternary = QSTR(60456, "elsewhere");
		}
		head = QBUILTINI(qb::sprintf, QSTR(60455, "%s shot asked %g, its piece %g, %s at %v;"), head, t0, G->vr_ar_shot_piece, ternary, G->vr_ar_shot_at - G->vr_ars_at);
		// vr_proj_target.classname, vr_proj_at - vr_ars_at, (vr_proj_at - vr_ars_at) * vr_ars_dir, vr_ar_fly_from - vr_ars_at));
		t0 = qdot(G->vr_proj_at - G->vr_ars_at, G->vr_ars_dir);
		qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(60457, "%s projectile met %s at %v, %.1f along the line, its flight ..."), head, E(G->vr_proj_target)->classname.bits (), G->vr_proj_at - G->vr_ars_at, t0, G->vr_ar_fly_from - G->vr_ars_at)));
		// ragdollbone(e, vr_proj_at, QVR_ARMOR_SHOT, vr_proj_dir),
		QBUILTIN(qb::ragdollbone, e, G->vr_proj_at, G->QVR_ARMOR_SHOT_, G->vr_proj_dir);
		// ragdollbone(e, vr_ars_at, QVR_ARMOR_SHOT, vr_ars_dir), e.origin - vr_ars_org, vr_ars_pre - vr_ars_org,
		t0 = F(OFS_RETURN);
		QBUILTIN(qb::ragdollbone, e, G->vr_ars_at, G->QVR_ARMOR_SHOT_, G->vr_ars_dir);
		// e.velocity, e.movetype, e.flags));
		qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(60458, "agarmor shot test:   asked now %g, from the face %g; the bod..."), t0, F(OFS_RETURN), E(e)->origin - G->vr_ars_org, G->vr_ars_pre - G->vr_ars_org, E(e)->velocity, E(e)->movetype, E(e)->flags)));
		// vr_ars_fc - vr_ars_fc0, limbpiece(e, i, 14) - vr_ars_fc0, e.frame));
		v0 = G->vr_ars_fc - G->vr_ars_fc0;
		QBUILTIN(qb::limbpiece, e, i, 14.0f);
		qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(60459, "agarmor shot test:   its face moved %v by its hit's frame, %..."), v0, QV(OFS_RETURN) - G->vr_ars_fc0, E(e)->frame)));
		// };
		QCPP_LEAVE(); return;
	}
	// VR_Test_Count(TRUE);
	qc::VR_Test_Count(G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// vr_agarmor_shot_test.qc:208
float VR_ARS_Fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Fire, 4);
	float t1 = F(85777); // (read before written on a path: the VM's slot)
	float b, i, w, ternary, ternary_77518, t0;
	int p, e, oldself0, deb, debNext, oldself, launcher;
	glm::vec3 fc, out, at;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(vr_ars_n < 200)
	for (;;)
	{
		frame.loop (2);
		if (!(G->vr_ars_n < 200.0f)) goto s322788;
		// float b = floor(vr_ars_n / 50), i = floor(vr_ars_n / 5) - b * 10, w = vr_ars_n - floor(vr_ars_n / 5) * 5;
		b = qbi::floor(G->vr_ars_n / 50.0f);
		i = qbi::floor(G->vr_ars_n / 5.0f) - (b * 10.0f);
		t0 = qbi::floor(G->vr_ars_n / 5.0f) * 5.0f;
		w = G->vr_ars_n - t0;
		// if(b != vr_ars_kind)
		if (b != G->vr_ars_kind)
		{
			// if(vr_ars_e0 != world && vr_ars_e0.modelindex != 0)
			t0 = G->vr_ars_e0 != G->world;
			if (QI(t0))
			{
				t1 = E(G->vr_ars_e0)->modelindex != 0.0f;
			}
			if (t0 && t1)
			{
				// remove(vr_ars_e0);
				QBUILTIN(qb::remove, G->vr_ars_e0);
			}
			// vr_ars_e0 = VR_ART_SpawnKind(p, 0, b, b == 3 ? 180 : 160);
			if (b == 3.0f)
			{
				ternary = 180.0f;
			}
			else
			{
				ternary = 160.0f;
			}
			G->vr_ars_e0 = Ent (qc::VR_ART_SpawnKind(p, 0.0f, b, ternary));
			// VR_ARS_Still(vr_ars_e0);
			qc::VR_ARS_Still(G->vr_ars_e0.ofs ());
			// vr_ars_org = vr_ars_e0.origin;
			G->vr_ars_org = E(G->vr_ars_e0)->origin;
			// vr_ars_kind = b;
			G->vr_ars_kind = b;
			// VR_Test_Print(sprintf("agarmor shot test: kind %g (%s) at %.1f s\n", b, vr_ars_e0.classname, time - vr_ars_t0));
			qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(60460, "agarmor shot test: kind %g (%s) at %.1f s\n"), b, E(G->vr_ars_e0)->classname.bits (), G->time - G->vr_ars_t0)));
			// vr_ars_proj = world; // (the last kind's last projectile, gone, is not this shot's)
			G->vr_ars_proj = G->world;
			// return TRUE; // (no projectile: the next frame fires)
			return G->TRUE_;
		}
		// entity e = vr_ars_e0;
		e = G->vr_ars_e0.ofs ();
		// e.velocity = '0 0 0';
		Ent (e).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// entity oldself0 = self;
		oldself0 = G->self.ofs ();
		// self = e;
		G->self = Ent (e);
		// droptofloor();
		QBUILTIN(qb::droptofloor);
		// self = oldself0;
		G->self = Ent (oldself0);
		// e.flags = e.flags | FL_ONGROUND;
		Ent (e).set (&qfields::flags, (float)((int)E(e)->flags | (int)G->FL_ONGROUND_));
		// vr_ars_org = vr_ars_pre = e.origin;
		G->vr_ars_pre = E(e)->origin;
		G->vr_ars_org = G->vr_ars_pre;
		// entity deb = find(world, classname, "vr_ar_debris");
		deb = QBUILTINI(qb::find, G->world, fld::classname, QSTR(57979, "vr_ar_debris"));
		// while(deb != world)
		for (;;)
		{
			frame.loop (2);
			if (!(deb != G->world.ofs ())) break;
			// entity debNext = find(deb, classname, "vr_ar_debris");
			debNext = QBUILTINI(qb::find, deb, fld::classname, QSTR(57979, "vr_ar_debris"));
			// remove(deb);
			QBUILTIN(qb::remove, deb);
			// deb = debNext;
			deb = debNext;
		}
		// }
		// VR_AgArmor_Give(e, 3, 1023);
		qc::VR_AgArmor_Give(e, 3.0f, 1023.0f);
		// VR_ARS_Still(e);
		qc::VR_ARS_Still(e);
		// vector fc = limbpiece(e, i, 14);
		fc = QBUILTINV(qb::limbpiece, e, i, 14.0f);
		// if(vr_ars_settle_n != vr_ars_n)
		if (G->vr_ars_settle_n != G->vr_ars_n)
		{
			// vr_ars_settle_n = vr_ars_n;
			G->vr_ars_settle_n = G->vr_ars_n;
			// vr_ars_settle = time + 1;
			G->vr_ars_settle = G->time + 1.0f;
			// vr_ars_fc = fc;
			G->vr_ars_fc = fc;
			// return TRUE;
			return G->TRUE_;
		}
		// if((vlen(fc - vr_ars_fc) > 0.01) && (time < vr_ars_settle))
		t0 = qbi::vlen(fc - G->vr_ars_fc) > 0.00999999978f;
		t1 = G->time < G->vr_ars_settle;
		if (t0 && t1)
		{
			// vr_ars_fc = fc;
			G->vr_ars_fc = fc;
			// return TRUE;
			return G->TRUE_;
		}
		// vector out = VR_ARS_Line(e, i);
		out = qc::VR_ARS_Line(e, i);
		// if(out == '0 0 0')
		if (qveq(out, glm::vec3(0.0f, 0.0f, 0.0f)))
		{
			// if(w == 0)
			if (w == 0.0f)
			{
				// vr_ars_noline = vr_ars_noline + 1;
				G->vr_ars_noline = G->vr_ars_noline + 1.0f;
				// vr_ars_why));
				qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(60461, "agarmor shot test: kind %g piece %g: no clear line to its fa..."), b, i, G->vr_ars_why)));
			}
			// vr_ars_n = vr_ars_n + 1;
			G->vr_ars_n = G->vr_ars_n + 1.0f;
			// continue;
			continue;
		}
		// vector at = vr_ars_lineat; // (the face point VR_ARS_Line found a clear line to)
		at = G->vr_ars_lineat;
		// vr_ars_at = at;
		G->vr_ars_at = at;
		// vr_ars_fc0 = vr_ars_fc = limbpiece(e, i, 14);
		QBUILTIN(qb::limbpiece, e, i, 14.0f);
		G->vr_ars_fc = QV(OFS_RETURN);
		G->vr_ars_fc0 = QV(OFS_RETURN);
		// vr_ars_dir = -out;
		G->vr_ars_dir = glm::vec3(0.0f, 0.0f, 0.0f) - out;
		// vr_ars_targ = e;
		G->vr_ars_targ = Ent (e);
		// vr_ars_h0 = e.health;
		G->vr_ars_h0 = E(e)->health;
		// vr_ars_hp0 = VR_ARS_Pool(e);
		G->vr_ars_hp0 = qc::VR_ARS_Pool(e);
		// vr_ars_m0 = e.vr_ar_mask;
		G->vr_ars_m0 = E(e)->vr_ar_mask;
		// vr_ars_shots0 = vr_ar_shots;
		G->vr_ars_shots0 = G->vr_ar_shots;
		// vr_ar_shot_ent = world;
		G->vr_ar_shot_ent = G->world;
		// vr_proj_target = world;
		G->vr_proj_target = G->world;
		// vr_ars_proj = world;
		G->vr_ars_proj = G->world;
		// entity oldself = self;
		oldself = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// if(w <= 1)
		if (w <= 1.0f)
		{
			// vr_pellet_damage = w == 0 ? 4 : 35;
			if (w == 0.0f)
			{
				ternary_77518 = 4.0f;
			}
			else
			{
				ternary_77518 = 35.0f;
			}
			G->vr_pellet_damage = ternary_77518;
			// FireBulletsImpl(1, -out, '0 0 0', at + out * 48, 96, 0);
			qc::FireBulletsImpl(1.0f, glm::vec3(0.0f, 0.0f, 0.0f) - out, glm::vec3(0.0f, 0.0f, 0.0f), at + (out * 48.0f), 96.0f, 0.0f);
			// vr_pellet_damage = vr_ars_pdmg;
			G->vr_pellet_damage = G->vr_ars_pdmg;
			// else if(w == 2)
		}
		else if (w == 2.0f)
		{
			// vr_ars_proj = launch_spike(at + out * 44, -out);
			G->vr_ars_proj = Ent (qc::launch_spike(at + (out * 44.0f), glm::vec3(0.0f, 0.0f, 0.0f) - out));
			// else if(w == 3)
		}
		else if (w == 3.0f)
		{
			// vr_ars_proj = launch_plasma(at + out * 44, -out);
			G->vr_ars_proj = Ent (qc::launch_plasma(at + (out * 44.0f), glm::vec3(0.0f, 0.0f, 0.0f) - out));
			// entity launcher = self;
			launcher = G->self.ofs ();
			// self = vr_ars_proj;
			G->self = G->vr_ars_proj;
			// PlasmaLaunch();
			qc::PlasmaLaunch();
			// self = launcher;
			G->self = Ent (launcher);
			// else
			// vr_ars_proj = VR_LaunchRocket(p, at + out * 44, -out);
		}
		else
		{
			G->vr_ars_proj = Ent (qc::VR_LaunchRocket(p, at + (out * 44.0f), glm::vec3(0.0f, 0.0f, 0.0f) - out));
			// self = oldself;
		}
		G->self = Ent (oldself);
		// vr_ars_until = time + 2; // (a projectile that never lands: given up, a miss)
		G->vr_ars_until = G->time + 2.0f;
		// if(vr_ars_proj == world)
		if (!(G->vr_ars_proj == G->world)) break;
		// VR_ARS_Judge();
		qc::VR_ARS_Judge();
		// vr_ars_n = vr_ars_n + 1;
		G->vr_ars_n = G->vr_ars_n + 1.0f;
	}
	// continue; // (hitscan: judged at once; the next shot this frame too)
	// return TRUE;
	return G->TRUE_;
	// return FALSE;
s322788:
	return 0.0f;
}

// vr_agarmor_shot_test.qc:332
void VR_ARS_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_End, 2);
	float t1 = F(85777); // (read before written on a path: the VM's slot)
	float i, t0;
	int pl, e;
	// cvar_set("vr_agarmor_rule", ftos(vr_ars_rule));
	QBUILTIN(qb::ftos, G->vr_ars_rule);
	QBUILTIN(qb::cvar_set, QSTR(51196, "vr_agarmor_rule"), F(OFS_RETURN));
	// cvar_set("vr_agarmor_debris_time", ftos(vr_ars_dtime));
	QBUILTIN(qb::ftos, G->vr_ars_dtime);
	QBUILTIN(qb::cvar_set, QSTR(51188, "vr_agarmor_debris_time"), F(OFS_RETURN));
	// vr_pellet_damage = vr_ars_pdmg;
	G->vr_pellet_damage = G->vr_ars_pdmg;
	// if(vr_ars_busy == 11)
	if (G->vr_ars_busy == 11.0f)
	{
		// cvar_set("vr_ragdoll_active", ftos(vr_ars_ragact));
		QBUILTIN(qb::ftos, G->vr_ars_ragact);
		QBUILTIN(qb::cvar_set, QSTR(52843, "vr_ragdoll_active"), F(OFS_RETURN));
		// cvar_set("vr_shot_push", ftos(vr_ars_push));
		QBUILTIN(qb::ftos, G->vr_ars_push);
		QBUILTIN(qb::cvar_set, QSTR(53089, "vr_shot_push"), F(OFS_RETURN));
		// cvar_set("vr_shot_push_speed", ftos(vr_ars_pspeed));
		QBUILTIN(qb::ftos, G->vr_ars_pspeed);
		QBUILTIN(qb::cvar_set, QSTR(53093, "vr_shot_push_speed"), F(OFS_RETURN));
	}
	// if(vr_ars_busy == 10)
	if (G->vr_ars_busy == 10.0f)
	{
		// cvar_set("vr_hit_react", ftos(vr_ars_react));
		QBUILTIN(qb::ftos, G->vr_ars_react);
		QBUILTIN(qb::cvar_set, QSTR(52433, "vr_hit_react"), F(OFS_RETURN));
		// entity pl = VR_Player();
		pl = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		// pl.flags = pl.flags - (pl.flags & FL_GODMODE) + vr_ars_god;
		t0 = (E(pl)->flags - (float)((int)E(pl)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)) + G->vr_ars_god;
		t1 = QF(QCPP_ADDRESS(pl, fld::flags, 322834));
		QCPP_STOREP(QI(t1), QI(t0));
	}
	// for(i = 0; i < 4; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 4.0f)) break;
		// entity e = VR_ARS_Body(i);
		e = qc::VR_ARS_Body(i);
		// if(e != world && e.modelindex != 0)
		t0 = e != G->world.ofs ();
		if (QI(t0))
		{
			t1 = E(e)->modelindex != 0.0f;
		}
		if (t0 && t1)
		{
			// remove(e);
			QBUILTIN(qb::remove, e);
		}
		// }
		i = i + 1.0f;
	}
	// vr_ars_e0 = vr_ars_e1 = vr_ars_e2 = vr_ars_e3 = world;
	G->vr_ars_e3 = G->world;
	G->vr_ars_e2 = G->world;
	G->vr_ars_e1 = G->world;
	G->vr_ars_e0 = G->world;
	// vr_ars_busy = 0;
	G->vr_ars_busy = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_agarmor_shot_test.qc:366
glm::vec3 VR_ARS_PartsVel (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_PartsVel, 2);
	float bone;
	glm::vec3 v;
	// vector v = '0 0 0';
	v = glm::vec3(0.0f, 0.0f, 0.0f);
	// for(bone = 0; bone < 32; bone++)
	bone = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(bone < 32.0f)) break;
		// v = v + limbplace(e, bone, 2);
		v = v + QBUILTINV(qb::limbplace, e, bone, 2.0f);
		// }
		bone = bone + 1.0f;
	}
	// return v;
	return v;
}

// vr_agarmor_shot_test.qc:377
void VR_ARS_Frame (float request)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARS_Frame, 4);
	float gb, gi, ready, sb, want, ternary_77513, g_, k, t0;
	int t1 = I(77526); // (read before written on a path: the VM's slot)
	int p, b, oldself, g__77517, oldself2;
	glm::vec3 pb, ternary, from, to, v0;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(request)
	if (request != 0.0f)
	{
		// VR_Test_BeginFlags("agarmor shot test", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags(QSTR(60462, "agarmor shot test"), G->TRUE_);
		// vr_ars_rule = cvar_hget(cvarh_vr_agarmor_rule);
		G->vr_ars_rule = qbi::cvar_hget(G->cvarh_vr_agarmor_rule);
		// vr_ars_dtime = cvar_hget(cvarh_vr_agarmor_debris_time);
		G->vr_ars_dtime = qbi::cvar_hget(G->cvarh_vr_agarmor_debris_time);
		// vr_ars_pdmg = vr_pellet_damage;
		G->vr_ars_pdmg = G->vr_pellet_damage;
		// cvar_set("vr_agarmor_rule", "1");
		QBUILTIN(qb::cvar_set, QSTR(51196, "vr_agarmor_rule"), QSTR(54853, "1"));
		// cvar_set("vr_agarmor_debris_time", "0.5");
		QBUILTIN(qb::cvar_set, QSTR(51188, "vr_agarmor_debris_time"), QSTR(58905, "0.5"));
		// vr_ars_busy = request;
		G->vr_ars_busy = request;
		// vr_ars_step = 0;
		G->vr_ars_step = 0.0f;
		// vr_ars_n = 0;
		G->vr_ars_n = 0.0f;
		// vr_ars_fails = 0;
		G->vr_ars_fails = 0.0f;
		// vr_ars_noline = 0;
		G->vr_ars_noline = 0.0f;
		// vr_ars_missed = 0;
		G->vr_ars_missed = 0.0f;
		// vr_ars_until = time + 8;
		G->vr_ars_until = G->time + 8.0f;
		// if(request == 10)
		if (request == 10.0f)
		{
			// vr_ars_kind = -1; // (VR_ARS_Fire spawns each kind in turn)
			G->vr_ars_kind = -1.0f;
			// vr_ars_settle_n = -1;
			G->vr_ars_settle_n = -1.0f;
			// vr_ars_react = cvar_hget(cvarh_vr_hit_react);
			G->vr_ars_react = qbi::cvar_hget(G->cvarh_vr_hit_react);
			// cvar_set("vr_hit_react", "0");
			QBUILTIN(qb::cvar_set, QSTR(52433, "vr_hit_react"), QSTR(53525, "0"));
			// vr_ars_god = p.flags & FL_GODMODE;
			G->vr_ars_god = (float)((int)E(p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
			// p.flags = p.flags | FL_GODMODE;
			Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
			// vr_ars_t0 = time;
			G->vr_ars_t0 = G->time;
			// return; // (their poses first drawn)
			return;
		}
		// else if(request == 11)
		if (request == 11.0f)
		{
			// vr_ars_e1 = VR_ART_SpawnKind(p, 60, 0, 120);
			G->vr_ars_e1 = Ent (qc::VR_ART_SpawnKind(p, 60.0f, 0.0f, 120.0f));
			// VR_AgArmor_Give(vr_ars_e1, 3, 1023); // (worn as it spawns, as a map's; off for its death: step 0)
			qc::VR_AgArmor_Give(G->vr_ars_e1.ofs (), 3.0f, 1023.0f);
			// vr_ars_ragact = cvar_hget(cvarh_vr_ragdoll_active);
			G->vr_ars_ragact = qbi::cvar_hget(G->cvarh_vr_ragdoll_active);
			// cvar_set("vr_ragdoll_active", "0");
			QBUILTIN(qb::cvar_set, QSTR(52843, "vr_ragdoll_active"), QSTR(53525, "0"));
			// vr_ars_push = cvar_hget(cvarh_vr_shot_push);
			G->vr_ars_push = qbi::cvar_hget(G->cvarh_vr_shot_push);
			// vr_ars_pspeed = cvar_hget(cvarh_vr_shot_push_speed);
			G->vr_ars_pspeed = qbi::cvar_hget(G->cvarh_vr_shot_push_speed);
			// cvar_set("vr_shot_push", ftos(max(1, vr_ars_push) * 100));
			QBUILTIN(qb::ftos, qbi::max_(1.0f, G->vr_ars_push) * 100.0f);
			QBUILTIN(qb::cvar_set, QSTR(53089, "vr_shot_push"), F(OFS_RETURN));
			// cvar_set("vr_shot_push_speed", ftos(max(1, vr_ars_pspeed) * 100));
			QBUILTIN(qb::ftos, qbi::max_(1.0f, G->vr_ars_pspeed) * 100.0f);
			QBUILTIN(qb::cvar_set, QSTR(53093, "vr_shot_push_speed"), F(OFS_RETURN));
			// vr_ars_until = time + 15;
			G->vr_ars_until = G->time + 15.0f;
			// return; // (their poses first drawn)
			return;
		}
		// vr_ars_e0 = VR_ART_SpawnKind(p, 0, 0, 96);
		G->vr_ars_e0 = Ent (qc::VR_ART_SpawnKind(p, 0.0f, 0.0f, 96.0f));
		// VR_ARS_Still(vr_ars_e0);
		qc::VR_ARS_Still(G->vr_ars_e0.ofs ());
		// vr_ars_e0.health = 100;
		Ent (G->vr_ars_e0).set (&qfields::health, 100.0f);
		// return; // (their poses first drawn)
		return;
	}
	// if(vr_ars_busy == 10)
	if (G->vr_ars_busy == 10.0f)
	{
		// if(vr_ars_proj != world)
		if (G->vr_ars_proj != G->world)
		{
			// if((vr_proj_target == world) && (vr_ars_proj.modelindex != 0) && (time < vr_ars_until))
			t0 = G->vr_proj_target == G->world;
			if (QI(t0))
			{
				t1 = QI(E(G->vr_ars_proj)->modelindex != 0.0f);
			}
			t0 = t0 && QF(t1);
			t1 = QI(G->time < G->vr_ars_until);
			if (t0 && QF(t1))
			{
				// vr_ars_pre = vr_ars_targ.origin;
				G->vr_ars_pre = E(G->vr_ars_targ)->origin;
				// vr_ars_fc = limbpiece(vr_ars_targ, floor(vr_ars_n / 5) - floor(vr_ars_n / 50) * 10, 14);
				t0 = qbi::floor(G->vr_ars_n / 5.0f);
				t1 = QI(qbi::floor(G->vr_ars_n / 50.0f) * 10.0f);
				G->vr_ars_fc = QBUILTINV(qb::limbpiece, G->vr_ars_targ, t0 - QF(t1), 14.0f);
				// return; // (in flight)
				return;
			}
			// if((vr_proj_target == world) && (vr_ars_proj.modelindex != 0))
			t0 = G->vr_proj_target == G->world;
			if (QI(t0))
			{
				t1 = QI(E(G->vr_ars_proj)->modelindex != 0.0f);
			}
			if (t0 && QF(t1))
			{
				// float gb = floor(vr_ars_n / 50), gi = floor(vr_ars_n / 5) - gb * 10;
				gb = qbi::floor(G->vr_ars_n / 50.0f);
				gi = qbi::floor(G->vr_ars_n / 5.0f) - (gb * 10.0f);
				// vr_ars_missed = vr_ars_missed + 1;
				G->vr_ars_missed = G->vr_ars_missed + 1.0f;
				// gb, gi, VR_ARS_WeaponName(vr_ars_n - floor(vr_ars_n / 5) * 5), vr_ars_proj.origin - vr_ars_at));
				t0 = qbi::floor(G->vr_ars_n / 5.0f) * 5.0f;
				I(OFS_RETURN) = qc::VR_ARS_WeaponName(G->vr_ars_n - t0);
				qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(60463, "agarmor shot test: kind %g piece %g %s: never landed (given ..."), gb, gi, F(OFS_RETURN), E(G->vr_ars_proj)->origin - G->vr_ars_at)));
				// remove(vr_ars_proj);
				QBUILTIN(qb::remove, G->vr_ars_proj);
				// else
				// VR_ARS_Judge();
			}
			else
			{
				qc::VR_ARS_Judge();
				// vr_ars_n = vr_ars_n + 1;
			}
			G->vr_ars_n = G->vr_ars_n + 1.0f;
			// vr_ars_proj = world; // (judged: the next shot may wait for its pose to settle first)
			G->vr_ars_proj = G->world;
		}
		// if(VR_ARS_Fire())
		t0 = qc::VR_ARS_Fire() != 0.0f;
		if (QI(t0))
		{
			// return;
			return;
		}
		// vr_ars_n, vr_ars_fails, vr_ars_noline));
		qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(60464, "agarmor shot test: %g shots, %g let damage through; %g plate..."), G->vr_ars_n, G->vr_ars_fails, G->vr_ars_noline)));
		// time - vr_ars_t0));
		qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(60465, "agarmor shot test: %g projectiles missed the body; %.1f s of..."), G->vr_ars_missed, G->time - G->vr_ars_t0)));
		// VR_ART_Check(vr_ars_noline <= 4, sprintf("a clear line to most plates' faces (%g of 40 without)", vr_ars_noline));
		t0 = G->vr_ars_noline <= 4.0f;
		QBUILTIN(qb::sprintf, QSTR(60466, "a clear line to most plates' faces (%g of 40 without)"), G->vr_ars_noline);
		qc::VR_ART_Check(t0, QI(F(OFS_RETURN)));
		// VR_ART_Check(vr_ars_missed <= 12, sprintf("most projectiles met the body (%g missed)", vr_ars_missed));
		t0 = G->vr_ars_missed <= 12.0f;
		QBUILTIN(qb::sprintf, QSTR(60467, "most projectiles met the body (%g missed)"), G->vr_ars_missed);
		qc::VR_ART_Check(t0, QI(F(OFS_RETURN)));
		// VR_ARS_End();
		qc::VR_ARS_End();
		// return;
		return;
	}
	// if(vr_ars_busy == 11)
	if (G->vr_ars_busy == 11.0f)
	{
		// entity b = vr_ars_e1;
		b = G->vr_ars_e1.ofs ();
		// if(vr_ars_step == 0)
		if (G->vr_ars_step == 0.0f)
		{
			// VR_AgArmor_Give(b, 0, 0);
			qc::VR_AgArmor_Give(b, 0.0f, 0.0f);
			// b.health = 1;
			Ent (b).set (&qfields::health, 1.0f);
			// T_Damage(b, p, p, 5);
			qc::T_Damage(b, p, p, 5.0f);
			// VR_ART_Check(b.health <= 0, sprintf("killed (health %g)", b.health));
			t0 = E(b)->health <= 0.0f;
			QBUILTIN(qb::sprintf, QSTR(60468, "killed (health %g)"), E(b)->health);
			qc::VR_ART_Check(t0, QI(F(OFS_RETURN)));
			// vr_ars_step = 1;
			G->vr_ars_step = 1.0f;
			// return;
			return;
		}
		// if(vr_ars_step == 1)
		if (G->vr_ars_step == 1.0f)
		{
			// vector pb = limbpiece(b, 6, 14);
			pb = QBUILTINV(qb::limbpiece, b, 6.0f, 14.0f);
			// vr_ars_bone1 = ragdollbone(b, pb);
			G->vr_ars_bone1 = QBUILTINF(qb::ragdollbone, b, pb);
			// float ready = isragdoll(b) && ((b.vr_corpse == 2) || b.vr_corpse_dying) && (vlen(limbplace(b, vr_ars_bone1, 2)) < 8);
			t0 = QBUILTINF(qb::isragdoll, b);
			t1 = QI(t0 != 0.0f);
			if (t1)
			{
				t1 = QI((E(b)->vr_corpse == 2.0f) || E(b)->vr_corpse_dying);
			}
			t0 = t0 && QF(t1);
			if (QI(t0))
			{
				t1 = QI(qbi::vlen(QBUILTINV(qb::limbplace, b, G->vr_ars_bone1, 2.0f)) < 8.0f);
			}
			ready = t0 && QF(t1);
			// if(!ready && time < vr_ars_until)
			if ((!ready) && (G->time < G->vr_ars_until))
			{
				// return;
				return;
			}
			// if(!ready)
			if (!QI(ready))
			{
				// VR_ART_Check(FALSE, sprintf("timed out: the ragdoll at rest (shot %g)", vr_ars_n));
				QBUILTIN(qb::sprintf, QSTR(60469, "timed out: the ragdoll at rest (shot %g)"), G->vr_ars_n);
				qc::VR_ART_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
				// VR_ARS_End();
				qc::VR_ARS_End();
				// return;
				return;
			}
			// if(vr_ars_n == 1)
			if (G->vr_ars_n == 1.0f)
			{
				// VR_AgArmor_Give(b, 3, 1023); // (the second shot: its plates on, on its ragdoll)
				qc::VR_AgArmor_Give(b, 3.0f, 1023.0f);
				// if(cvar_hget(cvarh_vr_agarmor_debug))
				t0 = qbi::cvar_hget(G->cvarh_vr_agarmor_debug) != 0.0f;
				if (QI(t0))
				{
					// localcmd("screenshot\n"); // (the debug view on the ragdoll at rest: Debug > Show Armour Plates)
					QBUILTIN(qb::localcmd, QSTR(58264, "screenshot\n"));
				}
				// vr_ars_dir = -VR_ARS_Line(b, 6);
			}
			G->vr_ars_dir = glm::vec3(0.0f, 0.0f, 0.0f) - qc::VR_ARS_Line(b, 6.0f);
			// pb = vr_ars_lineat;
			pb = G->vr_ars_lineat;
			// vr_ars_dir = vr_ars_dir == '0 0 0' ? normalize([pb_x - p.origin_x, pb_y - p.origin_y, 0]) : vr_ars_dir;
			if (qveq(G->vr_ars_dir, glm::vec3(0.0f, 0.0f, 0.0f)))
			{
				v0.x = pb.x - E(p)->origin.x;
				v0.y = pb.y - E(p)->origin.y;
				v0.z = 0.0f;
				v0 = qbi::normalize(v0);
				ternary = v0;
			}
			else
			{
				ternary = G->vr_ars_dir;
			}
			G->vr_ars_dir = ternary;
			// vr_ars_v1 = VR_ARS_PartsVel(b);
			G->vr_ars_v1 = qc::VR_ARS_PartsVel(b);
			// vr_ars_hp0 = VR_ARS_Pool(b);
			G->vr_ars_hp0 = qc::VR_ARS_Pool(b);
			// float sb = VR_AgArmor_PushScale(b, pb, vr_ars_dir);
			sb = qc::VR_AgArmor_PushScale(b, pb, G->vr_ars_dir);
			// float want = vr_ars_n == 1 ? cvar_hget(cvarh_vr_agarmor_impulse) : 1;
			if (G->vr_ars_n == 1.0f)
			{
				t0 = qbi::cvar_hget(G->cvarh_vr_agarmor_impulse);
				ternary_77513 = t0;
			}
			else
			{
				ternary_77513 = 1.0f;
			}
			want = ternary_77513;
			// VR_ART_Check(sb == want, sprintf("shot %g: the push's scale %g (%g)", vr_ars_n, sb, want));
			t0 = sb == want;
			QBUILTIN(qb::sprintf, QSTR(60470, "shot %g: the push's scale %g (%g)"), G->vr_ars_n, sb, want);
			qc::VR_ART_Check(t0, QI(F(OFS_RETURN)));
			// entity oldself = self;
			oldself = G->self.ofs ();
			// self = p;
			G->self = Ent (p);
			// vr_pellet_damage = 6;
			G->vr_pellet_damage = 6.0f;
			// FireBulletsImpl(1, vr_ars_dir, '0 0 0', pb - vr_ars_dir * 48, 96, 0);
			qc::FireBulletsImpl(1.0f, G->vr_ars_dir, glm::vec3(0.0f, 0.0f, 0.0f), pb - (G->vr_ars_dir * 48.0f), 96.0f, 0.0f);
			// vr_pellet_damage = vr_ars_pdmg;
			G->vr_pellet_damage = G->vr_ars_pdmg;
			// self = oldself;
			G->self = Ent (oldself);
			// vr_ars_step = 2;
			G->vr_ars_step = 2.0f;
			// return;
			return;
		}
		// float g = (VR_ARS_PartsVel(b) - vr_ars_v1) * vr_ars_dir;
		QSETV(OFS_RETURN, qc::VR_ARS_PartsVel(b));
		g_ = qdot(QV(OFS_RETURN) - G->vr_ars_v1, G->vr_ars_dir);
		// if(vr_ars_n == 0)
		if (G->vr_ars_n == 0.0f)
		{
			// vr_ars_h0 = g; // (the bare thigh's)
			G->vr_ars_h0 = g_;
			// vr_ars_n = 1;
			G->vr_ars_n = 1.0f;
			// vr_ars_step = 1;
			G->vr_ars_step = 1.0f;
			// vr_ars_until = time + 15;
			G->vr_ars_until = G->time + 15.0f;
			// return;
			return;
		}
		// float k = cvar_hget(cvarh_vr_agarmor_impulse);
		k = qbi::cvar_hget(G->cvarh_vr_agarmor_impulse);
		// vr_ars_h0, g, g / max(0.01, vr_ars_h0), k, vr_ars_hp0 - VR_ARS_Pool(b)));
		t0 = g_ / qbi::max_(0.00999999978f, G->vr_ars_h0);
		F(OFS_RETURN) = qc::VR_ARS_Pool(b);
		qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(60471, "agarmor shot test: the parts' gain: bare %.1f u/s, armoured ..."), G->vr_ars_h0, g_, t0, k, G->vr_ars_hp0 - F(OFS_RETURN))));
		// VR_ART_Check(vr_ars_hp0 - VR_ARS_Pool(b) > 0, "the armoured thigh's plate took the slug");
		F(OFS_RETURN) = qc::VR_ARS_Pool(b);
		qc::VR_ART_Check(float((G->vr_ars_hp0 - F(OFS_RETURN)) > 0.0f), QSTR(60472, "the armoured thigh's plate took the slug"));
		// VR_ARS_End();
		qc::VR_ARS_End();
		// return;
		return;
	}
	// entity g = vr_ars_e0;
	g__77517 = G->vr_ars_e0.ofs ();
	// if(vr_ars_step == 0)
	if (G->vr_ars_step == 0.0f)
	{
		// makevectors(p.angles);
		QBUILTIN(qb::makevectors, E(p)->angles);
		// vector from = p.origin + p.view_ofs;
		from = E(p)->origin + E(p)->view_ofs;
		// vector to = (g.absmin + g.absmax) * 0.5;
		to = (E(g__77517)->absmin + E(g__77517)->absmax) * 0.5f;
		// vr_ars_proj = VR_AgArmor_DebrisAt(g, 0, from + normalize(to - from) * 32, '0 0 0', '0 0 0');
		v0 = qbi::normalize(to - from) * 32.0f;
		G->vr_ars_proj = Ent (qc::VR_AgArmor_DebrisAt(g__77517, 0.0f, from + v0, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f)));
		// if(vr_ars_proj == world)
		if (G->vr_ars_proj == G->world)
		{
			// VR_ART_Check(FALSE, "a plate's debris made");
			qc::VR_ART_Check(G->cVR_OffHand, QSTR(60473, "a plate's debris made"));
			// VR_ARS_End();
			qc::VR_ARS_End();
			// return;
			return;
		}
		// VR_ART_Check(propvalue(vr_ars_proj, "melee_dmg") > 0, sprintf("a plate in the fist has a prop's blow (Melee Damage x %g, %g kg)",
		t0 = QBUILTINF(qb::propvalue, G->vr_ars_proj, QSTR(54355, "melee_dmg")) > 0.0f;
		// propvalue(vr_ars_proj, "melee_dmg"), propvalue(vr_ars_proj, "mass")));
		QBUILTIN(qb::propvalue, G->vr_ars_proj, QSTR(54355, "melee_dmg"));
		t1 = QI(F(OFS_RETURN));
		QBUILTIN(qb::propvalue, G->vr_ars_proj, QSTR(54238, "mass"));
		QBUILTIN(qb::sprintf, QSTR(60474, "a plate in the fist has a prop's blow (Melee Damage x %g, %g..."), t1, F(OFS_RETURN));
		qc::VR_ART_Check(t0, QI(F(OFS_RETURN)));
		// entity oldself2 = self;
		oldself2 = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// VR_Carry_Throw(vr_ars_proj, normalize(to - from) * 700);
		v0 = qbi::normalize(to - from) * 700.0f;
		qc::VR_Carry_Throw(G->vr_ars_proj.ofs (), v0);
		// self = oldself2;
		G->self = Ent (oldself2);
		// vr_ars_h0 = g.health;
		G->vr_ars_h0 = E(g__77517)->health;
		// vr_ars_step = 1;
		G->vr_ars_step = 1.0f;
		// vr_ars_until = time + 2;
		G->vr_ars_until = G->time + 2.0f;
		// return;
		return;
	}
	// if((g.health >= vr_ars_h0) && (time < vr_ars_until))
	if ((E(g__77517)->health >= G->vr_ars_h0) && (G->time < G->vr_ars_until))
	{
		// return;
		return;
	}
	// VR_ART_Check(g.health < vr_ars_h0, sprintf("the thrown plate hurt the grunt (%g, else timed out)", vr_ars_h0 - g.health));
	t0 = E(g__77517)->health < G->vr_ars_h0;
	QBUILTIN(qb::sprintf, QSTR(60475, "the thrown plate hurt the grunt (%g, else timed out)"), G->vr_ars_h0 - E(g__77517)->health);
	qc::VR_ART_Check(t0, QI(F(OFS_RETURN)));
	// VR_ARS_End();
	qc::VR_ARS_End();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_ARS_NoPain ()
{
	float *const qg = qcvm->globals;
	qc::VR_ARS_NoPain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_ARS_Body ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ARS_Body (F(OFS_PARM0));
}
void VR_ARS_Still ()
{
	float *const qg = qcvm->globals;
	qc::VR_ARS_Still (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_ARS_Pool ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ARS_Pool (I(OFS_PARM0));
}
void VR_ARS_Meets ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ARS_Meets (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3));
}
void VR_ARS_Line ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_ARS_Line (I(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void VR_ARS_WeaponName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_ARS_WeaponName (F(OFS_PARM0));
}
void VR_ARS_Judge ()
{
	float *const qg = qcvm->globals;
	qc::VR_ARS_Judge ();
	QCPP_DONEG();
}
void VR_ARS_Fire ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ARS_Fire ();
}
void VR_ARS_End ()
{
	float *const qg = qcvm->globals;
	qc::VR_ARS_End ();
	QCPP_DONEG();
}
void VR_ARS_PartsVel ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_ARS_PartsVel (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_ARS_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_ARS_Frame (F(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
