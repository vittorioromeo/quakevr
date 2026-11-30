// cu_maths.cpp -- the game code of QuakeC's copper/cu_maths.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "gview/copper/cu_maths.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int vectoyaw = 12;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_Vector = 21737;
constexpr int cu_vdist = 21738;
constexpr int cu_hdist = 21739;
constexpr int cu_vlensqr = 21740;
constexpr int cu_SinCos = 21741;
constexpr int cu_tan = 21744;
constexpr int cu_atan2 = 21745;
constexpr int cu_CrossProduct = 21746;
constexpr int cu_lerp = 21748;
constexpr int cu_lerpVector = 21749;
constexpr int cu_lerpHermite = 21750;
constexpr int cu_lerpVectorHermite = 21751;
constexpr int cu_bez = 21754;
constexpr int cu_bez_lenApprox = 21755;
constexpr int cu_rotateVectorAround = 21756;
constexpr int cu_crandom = 21757;
constexpr int cu_vabs = 21758;
constexpr int cu_vec_scale = 21759;
constexpr int cu_is_angular = 21760;
constexpr int cu_min = 21761;
constexpr int cu_max = 21762;
constexpr int cu_clamp = 21763;
constexpr int cu_saturate = 21764;
constexpr int cu_xor = 21765;
constexpr int cu_not = 21766;
constexpr int cu_cycle = 21767;
constexpr int cu_BallisticTheta = 21768;
constexpr int cu_ipow = 21769;
constexpr int cu_mod = 21770;
constexpr int cu_anglemod = 21771;
constexpr int cu_angledif = 21772;
constexpr int cu_sqrt = 21773;
constexpr int cu_reflect = 21774;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// copper/cu_maths.qc:14
glm::vec3 cu_Vector (float x, float y, float z)
{
	const FnFrame frame (fnum::cu_Vector, 4);
	glm::vec3 cu_swiz;
	// cu_swiz_x = x;
	cu_swiz.x = x;
	// cu_swiz_y = y;
	cu_swiz.y = y;
	// cu_swiz_z = z;
	cu_swiz.z = z;
	// return cu_swiz;
	return cu_swiz;
}

// copper/cu_maths.qc:23
float cu_vdist (glm::vec3 cu_a, glm::vec3 cu_b)
{
	const FnFrame frame (fnum::cu_vdist, 2);
	// return vlen(cu_b-cu_a);
	return qbi::vlen(cu_b - cu_a);
}

// copper/cu_maths.qc:27
float cu_hdist (glm::vec3 cu_a, glm::vec3 cu_b)
{
	const FnFrame frame (fnum::cu_hdist, 4);
	glm::vec3 cu_c;
	// vector cu_c = cu_b - cu_a;
	cu_c = cu_b - cu_a;
	// cu_c_z = 0;
	cu_c.z = 0.0f;
	// return vlen(cu_c);
	return qbi::vlen(cu_c);
}

// copper/cu_maths.qc:34
float cu_vlensqr (glm::vec3 cu_v)
{
	const FnFrame frame (fnum::cu_vlensqr, 6);
	float t0;
	// return cu_v_x * cu_v_x + cu_v_y * cu_v_y + cu_v_z * cu_v_z;
	t0 = (cu_v.x * cu_v.x) + (cu_v.y * cu_v.y);
	return t0 + (cu_v.z * cu_v.z);
}

// copper/cu_maths.qc:39
glm::vec3 cu_SinCos (float cu_num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SinCos, 6);
	glm::vec3 cu_angle, cu_vf, cu_vu, cu_vr, cu_result;
	// cu_vf = v_forward;
	cu_vf = G->v_forward;
	// cu_vu = v_up;
	cu_vu = G->v_up;
	// cu_vr = v_right;
	cu_vr = G->v_right;
	// cu_angle = '0 1 0' * cu_num;
	cu_angle = glm::vec3(0.0f, 1.0f, 0.0f) * cu_num;
	// makevectors(cu_angle);
	QBUILTIN(qb::makevectors, cu_angle);
	// cu_result = cu_Vector(v_forward_y, v_forward_x, 0);
	cu_result = qc::cu_Vector(G->v_forward.y, G->v_forward.x, 0.0f);
	// v_forward = cu_vf;
	G->v_forward = cu_vf;
	// v_up = cu_vu;
	G->v_up = cu_vu;
	// v_right = cu_vr;
	G->v_right = cu_vr;
	// return cu_result;
	return cu_result;
}

// copper/cu_maths.qc:58
float cu_sin (float cu_num)
{
	QCPP_ENTERF(21742, 2);
	glm::vec3 cu_temp;
	// cu_temp = cu_SinCos(cu_num);
	cu_temp = qc::cu_SinCos(cu_num);
	// return cu_temp_x;
	QSETV(OFS_RETURN, cu_temp); QCPP_LEAVE(); return F(OFS_RETURN);
}

// copper/cu_maths.qc:65
float cu_cos (float cu_num)
{
	QCPP_ENTERF(21743, 2);
	glm::vec3 cu_temp;
	// cu_temp = cu_SinCos(cu_num);
	cu_temp = qc::cu_SinCos(cu_num);
	// return cu_temp_y;
	I(OFS_RETURN + 0) = QI(cu_temp.y); QCPP_LEAVE(); return F(OFS_RETURN);
}

// copper/cu_maths.qc:72
float cu_tan (float cu_num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tan, 2);
	glm::vec3 cu_temp;
	// cu_temp = cu_SinCos(cu_num);
	cu_temp = qc::cu_SinCos(cu_num);
	// if (cu_temp_y == 0) return cu_A_SHITLOAD; // to infinity and beyond
	if (cu_temp.y == 0.0f)
	{
		return G->cu_A_SHITLOAD;
	}
	// return cu_temp_x / cu_temp_y;
	return cu_temp.x / cu_temp.y;
}

// copper/cu_maths.qc:80
float cu_atan2 (float y, float x)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_atan2, 5);
	glm::vec3 cu_ang;
	// cu_ang = '0 0 0';
	cu_ang = glm::vec3(0.0f, 0.0f, 0.0f);
	// cu_ang_x = x;
	cu_ang.x = x;
	// cu_ang_y = y;
	cu_ang.y = y;
	// return vectoyaw(cu_ang);
	return QBUILTINF(qb::vectoyaw, cu_ang);
}

// copper/cu_maths.qc:89
glm::vec3 cu_CrossProduct (glm::vec3 cu_a, glm::vec3 cu_b)
{
	const FnFrame frame (fnum::cu_CrossProduct, 10);
	glm::vec3 cu_c;
	// cu_c_x = cu_a_y * cu_b_z - cu_a_z * cu_b_y;
	cu_c.x = (cu_a.y * cu_b.z) - (cu_a.z * cu_b.y);
	// cu_c_y = cu_a_z * cu_b_x - cu_a_x * cu_b_z;
	cu_c.y = (cu_a.z * cu_b.x) - (cu_a.x * cu_b.z);
	// cu_c_z = cu_a_x * cu_b_y - cu_a_y * cu_b_x;
	cu_c.z = (cu_a.x * cu_b.y) - (cu_a.y * cu_b.x);
	// return cu_c;
	return cu_c;
}

// copper/cu_maths.qc:106
float cu_lerp (float cu_a, float cu_b, float cu_mix)
{
	const FnFrame frame (fnum::cu_lerp, 2);
	// if (cu_mix <= 0) return cu_a;
	if (cu_mix <= 0.0f)
	{
		return cu_a;
	}
	// if (cu_mix >= 1) return cu_b;
	if (cu_mix >= 1.0f)
	{
		return cu_b;
	}
	// return (cu_b * cu_mix + cu_a * ( 1 - cu_mix ) );
	return (cu_b * cu_mix) + (cu_a * (1.0f - cu_mix));
}

// copper/cu_maths.qc:113
glm::vec3 cu_lerpVector (glm::vec3 cu_a, glm::vec3 cu_b, float cu_mix)
{
	const FnFrame frame (fnum::cu_lerpVector, 2);
	// if (cu_mix <= 0) return cu_a;
	if (cu_mix <= 0.0f)
	{
		return cu_a;
	}
	// if (cu_mix >= 1) return cu_b;
	if (cu_mix >= 1.0f)
	{
		return cu_b;
	}
	// return (cu_b * cu_mix + cu_a * ( 1 - cu_mix ) );
	return (cu_b * cu_mix) + (cu_a * (1.0f - cu_mix));
}

// copper/cu_maths.qc:121
float cu_lerpHermite (float cu_a, float cu_b, float cu_mix)
{
	const FnFrame frame (fnum::cu_lerpHermite, 2);
	float cu_h01;
	// if (cu_mix <= 0) return cu_a;
	if (cu_mix <= 0.0f)
	{
		return cu_a;
	}
	// if (cu_mix >= 1) return cu_b;
	if (cu_mix >= 1.0f)
	{
		return cu_b;
	}
	// cu_h01 = cu_mix * cu_mix;
	cu_h01 = cu_mix * cu_mix;
	// cu_h01 *= 3 - 2 * cu_mix;
	cu_h01 = cu_h01 * (3.0f - (2.0f * cu_mix));
	// return (cu_b * cu_h01 + cu_a * ( 1 - cu_h01 ) );
	return (cu_b * cu_h01) + (cu_a * (1.0f - cu_h01));
}

// copper/cu_maths.qc:134
glm::vec3 cu_lerpVectorHermite (glm::vec3 cu_a, glm::vec3 cu_b, float cu_mix)
{
	const FnFrame frame (fnum::cu_lerpVectorHermite, 2);
	float cu_h01;
	// if (cu_mix <= 0) return cu_a;
	if (cu_mix <= 0.0f)
	{
		return cu_a;
	}
	// if (cu_mix >= 1) return cu_b;
	if (cu_mix >= 1.0f)
	{
		return cu_b;
	}
	// cu_h01 = cu_mix * cu_mix;
	cu_h01 = cu_mix * cu_mix;
	// cu_h01 *= 3 - 2 * cu_mix;
	cu_h01 = cu_h01 * (3.0f - (2.0f * cu_mix));
	// return (cu_b * cu_h01 + cu_a * ( 1 - cu_h01 ) );
	return (cu_b * cu_h01) + (cu_a * (1.0f - cu_h01));
}

// copper/cu_maths.qc:171
glm::vec3 cu_bez (glm::vec3 cu_start, glm::vec3 cu_ctrl, glm::vec3 cu_end, float cu_t)
{
	const FnFrame frame (fnum::cu_bez, 13);
	glm::vec3 cu_b1, cu_b2;
	// vector cu_b1 = cu_t * cu_ctrl + (1-cu_t) * cu_start;
	cu_b1 = (cu_t * cu_ctrl) + ((1.0f - cu_t) * cu_start);
	// vector cu_b2 = cu_t * cu_end + (1-cu_t) * cu_ctrl;
	cu_b2 = (cu_t * cu_end) + ((1.0f - cu_t) * cu_ctrl);
	// return cu_t * cu_b2 + (1-cu_t) * cu_b1;
	return (cu_t * cu_b2) + ((1.0f - cu_t) * cu_b1);
}

// copper/cu_maths.qc:179
float cu_bez_lenApprox (glm::vec3 cu_start, glm::vec3 cu_ctrl, glm::vec3 cu_end)
{
	const FnFrame frame (fnum::cu_bez_lenApprox, 2);
	float cu_chord, cu_peri, t0;
	// cu_chord = vlen(cu_start - cu_end);
	cu_chord = qbi::vlen(cu_start - cu_end);
	// cu_peri = vlen(cu_start - cu_ctrl) + vlen(cu_ctrl - cu_end);
	t0 = qbi::vlen(cu_start - cu_ctrl);
	cu_peri = t0 + qbi::vlen(cu_ctrl - cu_end);
	// return (2 * cu_chord + cu_peri) / 3;
	return ((2.0f * cu_chord) + cu_peri) / 3.0f;
}

// copper/cu_maths.qc:190
glm::vec3 cu_rotateVectorAround (glm::vec3 cu_b, glm::vec3 cu_a, float cu_r)
{
	const FnFrame frame (fnum::cu_rotateVectorAround, 3);
	float cu_sin, cu_cos, cu_dot;
	glm::vec3 cu_cross, cu_temp, v0;
	// cu_cross = cu_CrossProduct(cu_a, cu_b);
	cu_cross = qc::cu_CrossProduct(cu_a, cu_b);
	// cu_dot = cu_a*cu_b;
	cu_dot = qdot(cu_a, cu_b);
	// cu_temp = cu_SinCos(cu_r);
	cu_temp = qc::cu_SinCos(cu_r);
	// cu_sin = cu_temp_x;
	cu_sin = cu_temp.x;
	// cu_cos = cu_temp_y;
	cu_cos = cu_temp.y;
	// return cu_b*cu_cos + cu_cross*cu_sin + cu_a*cu_dot*(1-cu_cos);
	v0 = (cu_b * cu_cos) + (cu_cross * cu_sin);
	return v0 + ((cu_a * cu_dot) * (1.0f - cu_cos));
}

// copper/cu_maths.qc:205
float cu_crandom ()
{
	const FnFrame frame (fnum::cu_crandom, 1);
	float t0;
	// return 2*(random() - 0.5);
	t0 = qbi::random() - 0.5f;
	return 2.0f * t0;
}

// copper/cu_maths.qc:210
glm::vec3 cu_vabs (glm::vec3 cu_v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_vabs, 2);
	float t0, t1;
	// return cu_Vector(fabs(cu_v_x),fabs(cu_v_y),fabs(cu_v_z));
	t0 = qbi::fabs(cu_v.x);
	t1 = qbi::fabs(cu_v.y);
	F(OFS_RETURN) = qbi::fabs(cu_v.z);
	return qc::cu_Vector(t0, t1, F(OFS_RETURN));
}

// copper/cu_maths.qc:215
glm::vec3 cu_vec_scale (glm::vec3 cu_a, glm::vec3 cu_b)
{
	const FnFrame frame (fnum::cu_vec_scale, 7);
	// return cu_Vector(cu_a_x * cu_b_x, cu_a_y * cu_b_y, cu_a_z * cu_b_z);
	return qc::cu_Vector(cu_a.x * cu_b.x, cu_a.y * cu_b.y, cu_a.z * cu_b.z);
}

// copper/cu_maths.qc:220
float cu_is_angular (glm::vec3 cu_ang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_is_angular, 2);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	// return (fabs(cu_ang_x) > 1 || fabs(cu_ang_y) > 1 || fabs(cu_ang_z) > 1);
	t0 = qbi::fabs(cu_ang.x) > 1.0f;
	if (!QI(t0))
	{
		t1 = qbi::fabs(cu_ang.y) > 1.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = qbi::fabs(cu_ang.z) > 1.0f;
	}
	return t0 || t1;
}

// copper/cu_maths.qc:224
float cu_min (float cu_a, float cu_b)
{
	const FnFrame frame (fnum::cu_min, 2);
	// float(float cu_a, float cu_b) cu_min = { if (cu_a <= cu_b) return cu_a; return cu_b; }
	if (cu_a <= cu_b)
	{
		return cu_a;
	}
	return cu_b;
}

// copper/cu_maths.qc:225
float cu_max (float cu_a, float cu_b)
{
	const FnFrame frame (fnum::cu_max, 2);
	// float(float cu_a, float cu_b) cu_max = { if (cu_a >= cu_b) return cu_a; return cu_b; }
	if (cu_a >= cu_b)
	{
		return cu_a;
	}
	return cu_b;
}

// copper/cu_maths.qc:226
float cu_clamp (float cu_a, float cu_mn, float cu_mx)
{
	const FnFrame frame (fnum::cu_clamp, 2);
	// float(float cu_a, float cu_mn, float cu_mx) cu_clamp = { if (cu_a >= cu_mx) return cu_mx; if (cu_a <= cu_mn) return cu_mn; return cu_a; }
	if (cu_a >= cu_mx)
	{
		return cu_mx;
	}
	if (cu_a <= cu_mn)
	{
		return cu_mn;
	}
	return cu_a;
}

// copper/cu_maths.qc:227
float cu_saturate (float cu_a)
{
	const FnFrame frame (fnum::cu_saturate, 4);
	// float(float cu_a) cu_saturate = { return cu_clamp(cu_a, 0, 1); }
	return qc::cu_clamp(cu_a, 0.0f, 1.0f);
}

// copper/cu_maths.qc:229
float cu_xor (float cu_a, float cu_b)
{
	const FnFrame frame (fnum::cu_xor, 4);
	// float(float cu_a, float cu_b) cu_xor = { return (cu_a | cu_b) - (cu_a & cu_b); }
	return (float)((int)cu_a | (int)cu_b) - (float)((int)cu_a & (int)cu_b);
}

// copper/cu_maths.qc:230
float cu_not (float cu_a, float cu_b)
{
	const FnFrame frame (fnum::cu_not, 3);
	// float(float cu_a, float cu_b) cu_not = { return cu_a - (cu_a & cu_b); }
	return cu_a - (float)((int)cu_a & (int)cu_b);
}

// copper/cu_maths.qc:233
float cu_cycle (float cu_a, float cu_limit)
{
	const FnFrame frame (fnum::cu_cycle, 3);
	// cu_a += 1;
	cu_a = cu_a + 1.0f;
	// if (cu_a >= cu_limit) return 0;
	if (cu_a >= cu_limit)
	{
		return 0.0f;
	}
	// return cu_a;
	return cu_a;
}

// copper/cu_maths.qc:245
float cu_BallisticTheta (glm::vec3 dest, float speed, float cu_th)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_BallisticTheta, 5);
	float cu_oldtheta = F(77321); // (read before written on a path: the VM's slot)
	float cu_a, cu_b, cu_c, y, z, cu_theta, cu_tan_theta, t0;
	// cu_theta = cu_th;
	cu_theta = cu_th;
	// z = dest_z;
	z = dest.z;
	// dest_z = 0;
	dest.z = 0.0f;
	// y = vlen(dest);
	y = qbi::vlen(dest);
	// cu_a = 0.5 * world.gravity * y * y / (speed * speed);
	cu_a = (((0.5f * E(G->world)->gravity) * y) * y) / (speed * speed);
	// cu_b = -y;
	cu_b = 0.0f - y;
	// cu_c = cu_a + z;
	cu_c = cu_a + z;
	// if(cu_b*cu_b >= 4*cu_a*cu_c) //check if the destination is too far to reach
	if ((cu_b * cu_b) >= ((4.0f * cu_a) * cu_c))
	{
		// y = 0;
		y = 0.0f;
		// while (fabs(cu_oldtheta - cu_theta) > 1 && y < 4)
		for (;;)
		{
			frame.loop (2);
			t0 = qbi::fabs(cu_oldtheta - cu_theta) > 1.0f;
			if (!(t0 && (y < 4.0f))) break;
			// cu_oldtheta = cu_theta;
			cu_oldtheta = cu_theta;
			// cu_tan_theta = cu_tan(cu_theta);
			cu_tan_theta = qc::cu_tan(cu_theta);
			// cu_theta = cu_atan2(cu_a*cu_tan_theta*cu_tan_theta - cu_c, 2*cu_a*cu_tan_theta + cu_b);
			cu_theta = qc::cu_atan2(((cu_a * cu_tan_theta) * cu_tan_theta) - cu_c, ((2.0f * cu_a) * cu_tan_theta) + cu_b);
			// y += 1;
			y = y + 1.0f;
		}
		// }
		// while(cu_theta > 90)
		for (;;)
		{
			frame.loop (2);
			if (!(cu_theta > 90.0f)) goto s782376;
			// cu_theta = cu_theta - 180;
			cu_theta = cu_theta - 180.0f;
		}
	}
	// cu_theta = cu_BAD_THETA;
	cu_theta = G->cu_BAD_THETA;
	// return cu_theta;
s782376:
	return cu_theta;
}

// copper/cu_maths.qc:288
float cu_ipow (float cu_base, float cu_exp)
{
	const FnFrame frame (fnum::cu_ipow, 2);
	float x, cu_out;
	// x = cu_exp - 1;
	x = cu_exp - 1.0f;
	// cu_out = cu_base;
	cu_out = cu_base;
	// while (x)
	for (;;)
	{
		frame.loop (2);
		if (!(x != 0.0f)) break;
		// cu_out *= cu_base;
		cu_out = cu_out * cu_base;
		// x -= 1;
		x = x - 1.0f;
	}
	// }
	// return cu_out;
	return cu_out;
}

// copper/cu_maths.qc:309
float cu_mod (float cu_a, float cu_b)
{
	const FnFrame frame (fnum::cu_mod, 2);
	float t0;
	// return cu_a - (floor(cu_a / cu_b) * cu_b);
	t0 = qbi::floor(cu_a / cu_b) * cu_b;
	return cu_a - t0;
}

// copper/cu_maths.qc:315
float cu_anglemod (float cu_v)
{
	const FnFrame frame (fnum::cu_anglemod, 2);
	float t0;
	// return cu_v - floor(cu_v/360) * 360;
	t0 = qbi::floor(cu_v / 360.0f) * 360.0f;
	return cu_v - t0;
}

// copper/cu_maths.qc:320
float cu_angledif (float cu_anga, float cu_angb)
{
	const FnFrame frame (fnum::cu_angledif, 2);
	float cu_dif;
	// cu_dif = fabs(cu_anga - cu_angb);
	cu_dif = qbi::fabs(cu_anga - cu_angb);
	// if (cu_dif > 180)
	if (cu_dif > 180.0f)
	{
		// cu_dif = 360 - cu_dif;
		cu_dif = 360.0f - cu_dif;
	}
	// return cu_dif;
	return cu_dif;
}

// copper/cu_maths.qc:330
float cu_sqrt (float cu_num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_sqrt, 2);
	float cu_apr;
	// if(cu_mathlib_accuracy <= 0)
	if (G->cu_mathlib_accuracy <= 0.0f)
	{
		// cu_mathlib_accuracy = 0.001;   //this sets a level of accuracy, it's a global float
		G->cu_mathlib_accuracy = 0.00100000005f;
	}
	// if (cu_num < cu_mathlib_accuracy)
	if (cu_num < G->cu_mathlib_accuracy)
	{
		// return 0;
		return 0.0f;
	}
	// if (cu_num>1)
	if (cu_num > 1.0f)
	{
		// cu_apr = cu_num;
		cu_apr = cu_num;
		// else
		// cu_apr = 1;
	}
	else
	{
		cu_apr = 1.0f;
		// cu_apr = (cu_num + (cu_apr * cu_apr)) / (2 * cu_apr);
	}
s782413:
	frame.loop (7);
	cu_apr = (cu_num + (cu_apr * cu_apr)) / (2.0f * cu_apr);
	// while (fabs((cu_apr * cu_apr) - cu_num) > (cu_num * cu_mathlib_accuracy));
	if (qbi::fabs((cu_apr * cu_apr) - cu_num) > (cu_num * G->cu_mathlib_accuracy)) goto s782413;
	// return cu_apr;
	return cu_apr;
}

// copper/cu_maths.qc:351
glm::vec3 cu_reflect (glm::vec3 cu_incident, glm::vec3 cu_normal, float cu_dampening)
{
	const FnFrame frame (fnum::cu_reflect, 9);
	float cu_d;
	glm::vec3 cu_p, cu_i2p, cu_reflected;
	// float cu_d = cu_incident * cu_normal;
	cu_d = qdot(cu_incident, cu_normal);
	// vector cu_p = cu_d * cu_normal;
	cu_p = cu_d * cu_normal;
	// vector cu_i2p = cu_p - cu_incident;
	cu_i2p = cu_p - cu_incident;
	// vector cu_reflected = cu_incident + 2 * cu_i2p;
	cu_reflected = cu_incident + (2.0f * cu_i2p);
	// return cu_reflected - cu_d * cu_dampening * cu_normal;
	return cu_reflected - ((cu_d * cu_dampening) * cu_normal);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_Vector ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_Vector (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void cu_vdist ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_vdist (QV(OFS_PARM0), QV(OFS_PARM1));
}
void cu_hdist ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_hdist (QV(OFS_PARM0), QV(OFS_PARM1));
}
void cu_vlensqr ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_vlensqr (QV(OFS_PARM0));
}
void cu_SinCos ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_SinCos (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void cu_sin ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_sin (F(OFS_PARM0));
}
void cu_cos ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_cos (F(OFS_PARM0));
}
void cu_tan ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_tan (F(OFS_PARM0));
}
void cu_atan2 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_atan2 (F(OFS_PARM0), F(OFS_PARM1));
}
void cu_CrossProduct ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_CrossProduct (QV(OFS_PARM0), QV(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void cu_lerp ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_lerp (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void cu_lerpVector ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_lerpVector (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void cu_lerpHermite ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_lerpHermite (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void cu_lerpVectorHermite ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_lerpVectorHermite (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void cu_bez ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_bez (QV(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
	QSETV(OFS_RETURN, r);
}
void cu_bez_lenApprox ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_bez_lenApprox (QV(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2));
}
void cu_rotateVectorAround ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_rotateVectorAround (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void cu_crandom ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_crandom ();
}
void cu_vabs ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_vabs (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void cu_vec_scale ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_vec_scale (QV(OFS_PARM0), QV(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void cu_is_angular ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_is_angular (QV(OFS_PARM0));
}
void cu_min ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_min (F(OFS_PARM0), F(OFS_PARM1));
}
void cu_max ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_max (F(OFS_PARM0), F(OFS_PARM1));
}
void cu_clamp ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_clamp (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void cu_saturate ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_saturate (F(OFS_PARM0));
}
void cu_xor ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_xor (F(OFS_PARM0), F(OFS_PARM1));
}
void cu_not ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_not (F(OFS_PARM0), F(OFS_PARM1));
}
void cu_cycle ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_cycle (F(OFS_PARM0), F(OFS_PARM1));
}
void cu_BallisticTheta ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_BallisticTheta (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void cu_ipow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_ipow (F(OFS_PARM0), F(OFS_PARM1));
}
void cu_mod ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_mod (F(OFS_PARM0), F(OFS_PARM1));
}
void cu_anglemod ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_anglemod (F(OFS_PARM0));
}
void cu_angledif ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_angledif (F(OFS_PARM0), F(OFS_PARM1));
}
void cu_sqrt ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_sqrt (F(OFS_PARM0));
}
void cu_reflect ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_reflect (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
} // namespace qct
