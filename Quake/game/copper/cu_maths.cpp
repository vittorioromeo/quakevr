// cu_maths.cpp -- the game code of QuakeC's copper/cu_maths.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "game_globals.h"
#include "game_fields.h"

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
} // namespace

namespace qc
{

// copper/cu_maths.qc:14
glm::vec3 cu_Vector (float x, float y, float z)
{
	QCPP_ENTERF(21737, 4);
	glm::vec3 cu_swiz;
	// cu_swiz_x = x;
	cu_swiz.x = x;
	// cu_swiz_y = y;
	cu_swiz.y = y;
	// cu_swiz_z = z;
	cu_swiz.z = z;
	// return cu_swiz;
	return QRET(cu_swiz);
}

// copper/cu_maths.qc:23
float cu_vdist (glm::vec3 cu_a, glm::vec3 cu_b)
{
	QCPP_ENTERF(21738, 2);
	// return vlen(cu_b-cu_a);
	return QRET(qbi::vlen(cu_b - cu_a));
}

// copper/cu_maths.qc:27
float cu_hdist (glm::vec3 cu_a, glm::vec3 cu_b)
{
	QCPP_ENTERF(21739, 4);
	glm::vec3 cu_c;
	// vector cu_c = cu_b - cu_a;
	cu_c = cu_b - cu_a;
	// cu_c_z = 0;
	cu_c.z = 0.0f;
	// return vlen(cu_c);
	return QRET(qbi::vlen(cu_c));
}

// copper/cu_maths.qc:34
float cu_vlensqr (glm::vec3 cu_v)
{
	QCPP_ENTERF(21740, 6);
	float t0;
	// return cu_v_x * cu_v_x + cu_v_y * cu_v_y + cu_v_z * cu_v_z;
	t0 = (cu_v.x * cu_v.x) + (cu_v.y * cu_v.y);
	return QRET(t0 + (cu_v.z * cu_v.z));
}

// copper/cu_maths.qc:39
glm::vec3 cu_SinCos (float cu_num)
{
	QCPP_ENTERF(21741, 6);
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
	return QRET(cu_result);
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
	QCPP_ENTERF(21744, 2);
	glm::vec3 cu_temp;
	// cu_temp = cu_SinCos(cu_num);
	cu_temp = qc::cu_SinCos(cu_num);
	// if (cu_temp_y == 0) return cu_A_SHITLOAD; // to infinity and beyond
	if (cu_temp.y == 0.0f)
	{
		return QRET(G->cu_A_SHITLOAD);
	}
	// return cu_temp_x / cu_temp_y;
	return QRET(cu_temp.x / cu_temp.y);
}

// copper/cu_maths.qc:80
float cu_atan2 (float y, float x)
{
	QCPP_ENTERF(21745, 5);
	glm::vec3 cu_ang;
	// cu_ang = '0 0 0';
	cu_ang = glm::vec3(0.0f, 0.0f, 0.0f);
	// cu_ang_x = x;
	cu_ang.x = x;
	// cu_ang_y = y;
	cu_ang.y = y;
	// return vectoyaw(cu_ang);
	return QRET(QBUILTINF(qb::vectoyaw, cu_ang));
}

// copper/cu_maths.qc:89
glm::vec3 cu_CrossProduct (glm::vec3 cu_a, glm::vec3 cu_b)
{
	QCPP_ENTERF(21746, 10);
	glm::vec3 cu_c;
	// cu_c_x = cu_a_y * cu_b_z - cu_a_z * cu_b_y;
	cu_c.x = (cu_a.y * cu_b.z) - (cu_a.z * cu_b.y);
	// cu_c_y = cu_a_z * cu_b_x - cu_a_x * cu_b_z;
	cu_c.y = (cu_a.z * cu_b.x) - (cu_a.x * cu_b.z);
	// cu_c_z = cu_a_x * cu_b_y - cu_a_y * cu_b_x;
	cu_c.z = (cu_a.x * cu_b.y) - (cu_a.y * cu_b.x);
	// return cu_c;
	return QRET(cu_c);
}

// copper/cu_maths.qc:100
float cu_DotProduct (glm::vec3 cu_a, glm::vec3 cu_b)
{
	QCPP_ENTERF(21747, 2);
	// return cu_a * cu_b; // you idiot
	return QRET(qdot(cu_a, cu_b));
}

// copper/cu_maths.qc:106
float cu_lerp (float cu_a, float cu_b, float cu_mix)
{
	QCPP_ENTERF(21748, 2);
	// if (cu_mix <= 0) return cu_a;
	if (cu_mix <= 0.0f)
	{
		return QRET(cu_a);
	}
	// if (cu_mix >= 1) return cu_b;
	if (cu_mix >= 1.0f)
	{
		return QRET(cu_b);
	}
	// return (cu_b * cu_mix + cu_a * ( 1 - cu_mix ) );
	return QRET((cu_b * cu_mix) + (cu_a * (1.0f - cu_mix)));
}

// copper/cu_maths.qc:113
glm::vec3 cu_lerpVector (glm::vec3 cu_a, glm::vec3 cu_b, float cu_mix)
{
	QCPP_ENTERF(21749, 2);
	// if (cu_mix <= 0) return cu_a;
	if (cu_mix <= 0.0f)
	{
		return QRET(cu_a);
	}
	// if (cu_mix >= 1) return cu_b;
	if (cu_mix >= 1.0f)
	{
		return QRET(cu_b);
	}
	// return (cu_b * cu_mix + cu_a * ( 1 - cu_mix ) );
	return QRET((cu_b * cu_mix) + (cu_a * (1.0f - cu_mix)));
}

// copper/cu_maths.qc:121
float cu_lerpHermite (float cu_a, float cu_b, float cu_mix)
{
	QCPP_ENTERF(21750, 2);
	float cu_h01;
	// if (cu_mix <= 0) return cu_a;
	if (cu_mix <= 0.0f)
	{
		return QRET(cu_a);
	}
	// if (cu_mix >= 1) return cu_b;
	if (cu_mix >= 1.0f)
	{
		return QRET(cu_b);
	}
	// cu_h01 = cu_mix * cu_mix;
	cu_h01 = cu_mix * cu_mix;
	// cu_h01 *= 3 - 2 * cu_mix;
	cu_h01 = cu_h01 * (3.0f - (2.0f * cu_mix));
	// return (cu_b * cu_h01 + cu_a * ( 1 - cu_h01 ) );
	return QRET((cu_b * cu_h01) + (cu_a * (1.0f - cu_h01)));
}

// copper/cu_maths.qc:134
glm::vec3 cu_lerpVectorHermite (glm::vec3 cu_a, glm::vec3 cu_b, float cu_mix)
{
	QCPP_ENTERF(21751, 2);
	float cu_h01;
	// if (cu_mix <= 0) return cu_a;
	if (cu_mix <= 0.0f)
	{
		return QRET(cu_a);
	}
	// if (cu_mix >= 1) return cu_b;
	if (cu_mix >= 1.0f)
	{
		return QRET(cu_b);
	}
	// cu_h01 = cu_mix * cu_mix;
	cu_h01 = cu_mix * cu_mix;
	// cu_h01 *= 3 - 2 * cu_mix;
	cu_h01 = cu_h01 * (3.0f - (2.0f * cu_mix));
	// return (cu_b * cu_h01 + cu_a * ( 1 - cu_h01 ) );
	return QRET((cu_b * cu_h01) + (cu_a * (1.0f - cu_h01)));
}

// copper/cu_maths.qc:148
float cu_lerpCosine (float cu_a, float cu_b, float cu_mix)
{
	QCPP_ENTERF(21752, 2);
	float cu_cmx, t0;
	// if (cu_mix <= 0) return cu_a;
	if (cu_mix <= 0.0f)
	{
		return QRET(cu_a);
	}
	// if (cu_mix >= 1) return cu_b;
	if (cu_mix >= 1.0f)
	{
		return QRET(cu_b);
	}
	// cu_cmx = (1 - cu_cos(cu_mix * 180)) / 2;
	t0 = 1.0f - qc::cu_cos(cu_mix * 180.0f);
	cu_cmx = t0 / 2.0f;
	// return (cu_b * cu_cmx + cu_a * ( 1 - cu_cmx ) );
	return QRET((cu_b * cu_cmx) + (cu_a * (1.0f - cu_cmx)));
}

// copper/cu_maths.qc:159
glm::vec3 cu_lerpVectorCosine (glm::vec3 cu_a, glm::vec3 cu_b, float cu_mix)
{
	QCPP_ENTERF(21753, 2);
	float cu_cmx, t0;
	// if (cu_mix <= 0) return cu_a;
	if (cu_mix <= 0.0f)
	{
		return QRET(cu_a);
	}
	// if (cu_mix >= 1) return cu_b;
	if (cu_mix >= 1.0f)
	{
		return QRET(cu_b);
	}
	// cu_cmx = (1 - cu_cos(cu_mix * 180)) / 2;
	t0 = 1.0f - qc::cu_cos(cu_mix * 180.0f);
	cu_cmx = t0 / 2.0f;
	// return (cu_b * cu_cmx + cu_a * ( 1 - cu_cmx ) );
	return QRET((cu_b * cu_cmx) + (cu_a * (1.0f - cu_cmx)));
}

// copper/cu_maths.qc:171
glm::vec3 cu_bez (glm::vec3 cu_start, glm::vec3 cu_ctrl, glm::vec3 cu_end, float cu_t)
{
	QCPP_ENTERF(21754, 13);
	glm::vec3 cu_b1, cu_b2;
	// vector cu_b1 = cu_t * cu_ctrl + (1-cu_t) * cu_start;
	cu_b1 = (cu_t * cu_ctrl) + ((1.0f - cu_t) * cu_start);
	// vector cu_b2 = cu_t * cu_end + (1-cu_t) * cu_ctrl;
	cu_b2 = (cu_t * cu_end) + ((1.0f - cu_t) * cu_ctrl);
	// return cu_t * cu_b2 + (1-cu_t) * cu_b1;
	return QRET((cu_t * cu_b2) + ((1.0f - cu_t) * cu_b1));
}

// copper/cu_maths.qc:179
float cu_bez_lenApprox (glm::vec3 cu_start, glm::vec3 cu_ctrl, glm::vec3 cu_end)
{
	QCPP_ENTERF(21755, 2);
	float cu_chord, cu_peri, t0;
	// cu_chord = vlen(cu_start - cu_end);
	cu_chord = qbi::vlen(cu_start - cu_end);
	// cu_peri = vlen(cu_start - cu_ctrl) + vlen(cu_ctrl - cu_end);
	t0 = qbi::vlen(cu_start - cu_ctrl);
	cu_peri = t0 + qbi::vlen(cu_ctrl - cu_end);
	// return (2 * cu_chord + cu_peri) / 3;
	return QRET(((2.0f * cu_chord) + cu_peri) / 3.0f);
}

// copper/cu_maths.qc:190
glm::vec3 cu_rotateVectorAround (glm::vec3 cu_b, glm::vec3 cu_a, float cu_r)
{
	QCPP_ENTERF(21756, 3);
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
	return QRET(v0 + ((cu_a * cu_dot) * (1.0f - cu_cos)));
}

// copper/cu_maths.qc:205
float cu_crandom ()
{
	QCPP_ENTERF(21757, 1);
	float t0;
	// return 2*(random() - 0.5);
	t0 = qbi::random() - 0.5f;
	return QRET(2.0f * t0);
}

// copper/cu_maths.qc:210
glm::vec3 cu_vabs (glm::vec3 cu_v)
{
	QCPP_ENTERF(21758, 2);
	float t0, t1;
	// return cu_Vector(fabs(cu_v_x),fabs(cu_v_y),fabs(cu_v_z));
	t0 = qbi::fabs(cu_v.x);
	t1 = qbi::fabs(cu_v.y);
	F(OFS_RETURN) = qbi::fabs(cu_v.z);
	return QRET(qc::cu_Vector(t0, t1, F(OFS_RETURN)));
}

// copper/cu_maths.qc:215
glm::vec3 cu_vec_scale (glm::vec3 cu_a, glm::vec3 cu_b)
{
	QCPP_ENTERF(21759, 7);
	// return cu_Vector(cu_a_x * cu_b_x, cu_a_y * cu_b_y, cu_a_z * cu_b_z);
	return QRET(qc::cu_Vector(cu_a.x * cu_b.x, cu_a.y * cu_b.y, cu_a.z * cu_b.z));
}

// copper/cu_maths.qc:220
float cu_is_angular (glm::vec3 cu_ang)
{
	QCPP_ENTERF(21760, 2);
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
	return QRET(t0 || t1);
}

// copper/cu_maths.qc:224
float cu_min (float cu_a, float cu_b)
{
	QCPP_ENTERF(21761, 2);
	// float(float cu_a, float cu_b) cu_min = { if (cu_a <= cu_b) return cu_a; return cu_b; }
	if (cu_a <= cu_b)
	{
		return QRET(cu_a);
	}
	return QRET(cu_b);
}

// copper/cu_maths.qc:225
float cu_max (float cu_a, float cu_b)
{
	QCPP_ENTERF(21762, 2);
	// float(float cu_a, float cu_b) cu_max = { if (cu_a >= cu_b) return cu_a; return cu_b; }
	if (cu_a >= cu_b)
	{
		return QRET(cu_a);
	}
	return QRET(cu_b);
}

// copper/cu_maths.qc:226
float cu_clamp (float cu_a, float cu_mn, float cu_mx)
{
	QCPP_ENTERF(21763, 2);
	// float(float cu_a, float cu_mn, float cu_mx) cu_clamp = { if (cu_a >= cu_mx) return cu_mx; if (cu_a <= cu_mn) return cu_mn; return cu_a; }
	if (cu_a >= cu_mx)
	{
		return QRET(cu_mx);
	}
	if (cu_a <= cu_mn)
	{
		return QRET(cu_mn);
	}
	return QRET(cu_a);
}

// copper/cu_maths.qc:227
float cu_saturate (float cu_a)
{
	QCPP_ENTERF(21764, 4);
	// float(float cu_a) cu_saturate = { return cu_clamp(cu_a, 0, 1); }
	return QRET(qc::cu_clamp(cu_a, 0.0f, 1.0f));
}

// copper/cu_maths.qc:229
float cu_xor (float cu_a, float cu_b)
{
	QCPP_ENTERF(21765, 4);
	// float(float cu_a, float cu_b) cu_xor = { return (cu_a | cu_b) - (cu_a & cu_b); }
	return QRET((float)((int)cu_a | (int)cu_b) - (float)((int)cu_a & (int)cu_b));
}

// copper/cu_maths.qc:230
float cu_not (float cu_a, float cu_b)
{
	QCPP_ENTERF(21766, 3);
	// float(float cu_a, float cu_b) cu_not = { return cu_a - (cu_a & cu_b); }
	return QRET(cu_a - (float)((int)cu_a & (int)cu_b));
}

// copper/cu_maths.qc:233
float cu_cycle (float cu_a, float cu_limit)
{
	QCPP_ENTERF(21767, 3);
	// cu_a += 1;
	cu_a = cu_a + 1.0f;
	// if (cu_a >= cu_limit) return 0;
	if (cu_a >= cu_limit)
	{
		return QRET(0.0f);
	}
	// return cu_a;
	return QRET(cu_a);
}

// copper/cu_maths.qc:245
float cu_BallisticTheta (glm::vec3 dest, float speed, float cu_th)
{
	QCPP_ENTERF(21768, 5);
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
			QCPP_LOOP(2);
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
			QCPP_LOOP(2);
			if (!(cu_theta > 90.0f)) goto s782376;
			// cu_theta = cu_theta - 180;
			cu_theta = cu_theta - 180.0f;
		}
	}
	// cu_theta = cu_BAD_THETA;
	cu_theta = G->cu_BAD_THETA;
	// return cu_theta;
s782376:
	return QRET(cu_theta);
}

// copper/cu_maths.qc:288
float cu_ipow (float cu_base, float cu_exp)
{
	QCPP_ENTERF(21769, 2);
	float x, cu_out;
	// x = cu_exp - 1;
	x = cu_exp - 1.0f;
	// cu_out = cu_base;
	cu_out = cu_base;
	// while (x)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(x != 0.0f)) break;
		// cu_out *= cu_base;
		cu_out = cu_out * cu_base;
		// x -= 1;
		x = x - 1.0f;
	}
	// }
	// return cu_out;
	return QRET(cu_out);
}

// copper/cu_maths.qc:309
float cu_mod (float cu_a, float cu_b)
{
	QCPP_ENTERF(21770, 2);
	float t0;
	// return cu_a - (floor(cu_a / cu_b) * cu_b);
	t0 = qbi::floor(cu_a / cu_b) * cu_b;
	return QRET(cu_a - t0);
}

// copper/cu_maths.qc:315
float cu_anglemod (float cu_v)
{
	QCPP_ENTERF(21771, 2);
	float t0;
	// return cu_v - floor(cu_v/360) * 360;
	t0 = qbi::floor(cu_v / 360.0f) * 360.0f;
	return QRET(cu_v - t0);
}

// copper/cu_maths.qc:320
float cu_angledif (float cu_anga, float cu_angb)
{
	QCPP_ENTERF(21772, 2);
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
	return QRET(cu_dif);
}

// copper/cu_maths.qc:330
float cu_sqrt (float cu_num)
{
	QCPP_ENTERF(21773, 2);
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
		return QRET(0.0f);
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
	QCPP_LOOP(7);
	cu_apr = (cu_num + (cu_apr * cu_apr)) / (2.0f * cu_apr);
	// while (fabs((cu_apr * cu_apr) - cu_num) > (cu_num * cu_mathlib_accuracy));
	if (qbi::fabs((cu_apr * cu_apr) - cu_num) > (cu_num * G->cu_mathlib_accuracy)) goto s782413;
	// return cu_apr;
	return QRET(cu_apr);
}

// copper/cu_maths.qc:351
glm::vec3 cu_reflect (glm::vec3 cu_incident, glm::vec3 cu_normal, float cu_dampening)
{
	QCPP_ENTERF(21774, 9);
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
	return QRET(cu_reflected - ((cu_d * cu_dampening) * cu_normal));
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
void cu_DotProduct ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_DotProduct (QV(OFS_PARM0), QV(OFS_PARM1));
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
void cu_lerpCosine ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_lerpCosine (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void cu_lerpVectorCosine ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_lerpVectorCosine (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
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
