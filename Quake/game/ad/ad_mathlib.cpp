// ad_mathlib.cpp -- the game code of QuakeC's ad/ad_mathlib.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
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

// ad/ad_mathlib.qc:18
float ad_crandom ()
{
	QCPP_ENTERF(9690, 1);
	float t0;
	// float() ad_crandom = { return 2*(random() - 0.5); };
	t0 = qbi::random() - 0.5f;
	return QRET(2.0f * t0);
}

// ad/ad_mathlib.qc:46
float ad_mathlib_bitvalue (float ad_bitvalue, float ad_bitflag)
{
	QCPP_ENTERF(9691, 3);
	// return floor( (ad_bitvalue & ad_bitflag) / ad_bitflag);
	return QRET(qbi::floor((float)((int)ad_bitvalue & (int)ad_bitflag) / ad_bitflag));
}

// ad/ad_mathlib.qc:54
float ad_mathlib_sqrt (float ad_num)
{
	QCPP_ENTERF(9692, 2);
	float ad_apr;
	// if(ad_mathlib_accuracy <= 0) ad_mathlib_accuracy = 0.001;
	if (G->ad_mathlib_accuracy <= 0.0f)
	{
		G->ad_mathlib_accuracy = 0.00100000005f;
	}
	// if (ad_num < ad_mathlib_accuracy) return 0;
	if (ad_num < G->ad_mathlib_accuracy)
	{
		return QRET(0.0f);
	}
	// if (ad_num>1) ad_apr = ad_num;
	if (ad_num > 1.0f)
	{
		ad_apr = ad_num;
		// else ad_apr = 1;
	}
	else
	{
		ad_apr = 1.0f;
		// ad_apr = (ad_num + (ad_apr * ad_apr)) / (2 * ad_apr);
	}
s443887:
	QCPP_LOOP(7);
	ad_apr = (ad_num + (ad_apr * ad_apr)) / (2.0f * ad_apr);
	// while (fabs((ad_apr * ad_apr) - ad_num) > (ad_num * ad_mathlib_accuracy));
	if (qbi::fabs((ad_apr * ad_apr) - ad_num) > (ad_num * G->ad_mathlib_accuracy)) goto s443887;
	// return ad_apr;
	return QRET(ad_apr);
}

// ad/ad_mathlib.qc:74
float ad_mathlib_sin (float ad_num)
{
	QCPP_ENTERF(9693, 6);
	glm::vec3 ad_ang, ad_vf, ad_vu, ad_vr;
	// ad_vf = v_forward;
	ad_vf = G->v_forward;
	// ad_vu = v_up;
	ad_vu = G->v_up;
	// ad_vr = v_right;
	ad_vr = G->v_right;
	// ad_ang = '0 1 0' * ad_num;
	ad_ang = glm::vec3(0.0f, 1.0f, 0.0f) * ad_num;
	// makevectors(ad_ang);
	QBUILTIN(qb::makevectors, ad_ang);
	// ad_num = v_forward_y;
	ad_num = G->v_forward.y;
	// v_forward = ad_vf;
	G->v_forward = ad_vf;
	// v_up = ad_vu;
	G->v_up = ad_vu;
	// v_right = ad_vr;
	G->v_right = ad_vr;
	// return ad_num;
	return QRET(ad_num);
}

// ad/ad_mathlib.qc:97
float ad_mathlib_cos (float ad_num)
{
	QCPP_ENTERF(9694, 6);
	glm::vec3 ad_ang, ad_vf, ad_vu, ad_vr;
	// ad_vf = v_forward;
	ad_vf = G->v_forward;
	// ad_vu = v_up;
	ad_vu = G->v_up;
	// ad_vr = v_right;
	ad_vr = G->v_right;
	// ad_ang = '0 1 0' * ad_num;
	ad_ang = glm::vec3(0.0f, 1.0f, 0.0f) * ad_num;
	// makevectors(ad_ang);
	QBUILTIN(qb::makevectors, ad_ang);
	// ad_num = v_forward_x;
	ad_num = G->v_forward.x;
	// v_forward = ad_vf;
	G->v_forward = ad_vf;
	// v_up = ad_vu;
	G->v_up = ad_vu;
	// v_right = ad_vr;
	G->v_right = ad_vr;
	// return ad_num;
	return QRET(ad_num);
}

// ad/ad_mathlib.qc:124
float ad_mathlib_fast_pow (float ad_a, float ad_b)
{
	QCPP_ENTERF(9695, 2);
	float ad_fb, ad_n, ad_bit, ad_factor;
	// ad_fb = fabs(ad_b);
	ad_fb = qbi::fabs(ad_b);
	// ad_bit = 1;
	ad_bit = 1.0f;
	// ad_n = 1;
	ad_n = 1.0f;
	// ad_factor = ad_a;
	ad_factor = ad_a;
	// while (ad_bit <= ad_fb)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_bit <= ad_fb)) break;
		// if (ad_fb&ad_bit)
		if ((float)((int)ad_fb & (int)ad_bit) != 0.0f)
		{
			// ad_n = ad_n * ad_factor;
			ad_n = ad_n * ad_factor;
		}
		// ad_factor = ad_factor * ad_factor;
		ad_factor = ad_factor * ad_factor;
		// ad_bit = ad_bit * 2;
		ad_bit = ad_bit * 2.0f;
	}
	// }
	// if (ad_b < 0)
	if (ad_b < 0.0f)
	{
		// return 1/ad_n;
		return QRET(1.0f / ad_n);
	}
	// return ad_n;
	return QRET(ad_n);
}

// ad/ad_mathlib.qc:145
float ad_mathlib_pow (float ad_a, float ad_b)
{
	QCPP_ENTERF(9696, 2);
	float ad_e1, ad_e2, ad_f, ad_i, t0;
	// if (ad_mathlib_accuracy <= 0)
	if (G->ad_mathlib_accuracy <= 0.0f)
	{
		// ad_mathlib_accuracy = 0.001;
		G->ad_mathlib_accuracy = 0.00100000005f;
	}
	// if (fabs(rint(ad_b) - ad_b) <= ad_mathlib_accuracy)
	if (qbi::fabs(qbi::rint(ad_b) - ad_b) <= G->ad_mathlib_accuracy)
	{
		// return ad_mathlib_fast_pow(ad_a, rint(ad_b));
		F(OFS_RETURN) = qbi::rint(ad_b);
		return QRET(qc::ad_mathlib_fast_pow(ad_a, F(OFS_RETURN)));
	}
	// ad_f = (ad_a - 1) / (ad_a + 1);
	ad_f = (ad_a - 1.0f) / (ad_a + 1.0f);
	// ad_e1 = 0;
	ad_e1 = 0.0f;
	// ad_e2 = 2 * ad_f;
	ad_e2 = 2.0f * ad_f;
	// ad_i = 1;
	ad_i = 1.0f;
	// ad_f = ad_f * ad_f;
	ad_f = ad_f * ad_f;
	// while(fabs(ad_e2) > ad_mathlib_accuracy)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(qbi::fabs(ad_e2) > G->ad_mathlib_accuracy)) break;
		// ad_e1 = ad_e1 + ad_e2;
		ad_e1 = ad_e1 + ad_e2;
		// ad_e2 = ad_e2 * ad_f * ((2 * ad_i) - 1) / ((2 * ad_i) + 1);
		t0 = (ad_e2 * ad_f) * ((2.0f * ad_i) - 1.0f);
		ad_e2 = t0 / ((2.0f * ad_i) + 1.0f);
		// ad_i = ad_i + 1;
		ad_i = ad_i + 1.0f;
	}
	// }
	// ad_f = ad_e2 = ad_e1 * ad_b;
	ad_e2 = ad_e1 * ad_b;
	ad_f = ad_e2;
	// ad_e1 = 1;
	ad_e1 = 1.0f;
	// ad_i = 1;
	ad_i = 1.0f;
	// while(fabs(ad_e2) > ad_mathlib_accuracy)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(qbi::fabs(ad_e2) > G->ad_mathlib_accuracy)) break;
		// ad_e1 = ad_e1 + ad_e2;
		ad_e1 = ad_e1 + ad_e2;
		// ad_i = ad_i + 1;
		ad_i = ad_i + 1.0f;
		// ad_e2 = ad_e2 * ad_f / ad_i;
		ad_e2 = (ad_e2 * ad_f) / ad_i;
	}
	// }
	// return ad_e1;
	return QRET(ad_e1);
}

// ad/ad_mathlib.qc:198
float ad_mathlib_bitshift (float ad_number, float ad_exp)
{
	QCPP_ENTERF(9697, 3);
	float ad_bit, ad_fexp;
	// ad_bit = 1;
	ad_bit = 1.0f;
	// ad_fexp = fabs(ad_exp);
	ad_fexp = qbi::fabs(ad_exp);
	// ad_number = rint(ad_number);
	ad_number = qbi::rint(ad_number);
	// while (ad_bit <= ad_fexp) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_bit <= ad_fexp)) break;
		// if (ad_fexp & ad_bit) {
		if ((float)((int)ad_fexp & (int)ad_bit) != 0.0f)
		{
			// if (ad_exp > 0) ad_number = ad_number * ad_bit * 2;
			if (ad_exp > 0.0f)
			{
				ad_number = (ad_number * ad_bit) * 2.0f;
				// else ad_number = floor(ad_number / (ad_bit * 2));
			}
			else
			{
				ad_number = qbi::floor(ad_number / (ad_bit * 2.0f));
				// ad_bit = ad_bit * 2;
			}
		}
		ad_bit = ad_bit * 2.0f;
	}
	// }
	// return ad_number;
	return QRET(ad_number);
}

// ad/ad_mathlib.qc:218
float ad_mathlib_powbit (float ad_pow_loop, float ad_pow_bit)
{
	QCPP_ENTERF(9698, 4);
	float ad_pow_num, ad_pow_counter;
	// ad_pow_num = ad_pow_bit;
	ad_pow_num = ad_pow_bit;
	// ad_pow_counter = 1;
	ad_pow_counter = 1.0f;
	// if (ad_pow_loop < 1) ad_pow_loop = 1;
	if (ad_pow_loop < 1.0f)
	{
		ad_pow_loop = 1.0f;
	}
	// while (ad_pow_counter < ad_pow_loop) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_pow_counter < ad_pow_loop)) break;
		// ad_pow_num = ad_pow_num * ad_pow_bit;
		ad_pow_num = ad_pow_num * ad_pow_bit;
		// ad_pow_counter = ad_pow_counter + 1;
		ad_pow_counter = ad_pow_counter + 1.0f;
	}
	// }
	// return ad_pow_num;
	return QRET(ad_pow_num);
}

// ad/ad_mathlib.qc:236
float ad_mathlib_divisible (float ad_divnum, float ad_divider)
{
	QCPP_ENTERF(9699, 3);
	float ad_retval;
	// ad_retval = 0;
	ad_retval = 0.0f;
	// if (ad_divider > ad_divnum) return ad_retval;
	if (ad_divider > ad_divnum)
	{
		return QRET(ad_retval);
	}
	// while (ad_divnum >= ad_divider) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_divnum >= ad_divider)) break;
		// ad_divnum = ad_divnum - ad_divider;
		ad_divnum = ad_divnum - ad_divider;
		// ad_retval = ad_retval + 1;
		ad_retval = ad_retval + 1.0f;
	}
	// }
	// return ad_retval;
	return QRET(ad_retval);
}

// ad/ad_mathlib.qc:253
float ad_mathlib_truncate (float ad_trnum, float ad_topbit, float ad_botbit)
{
	QCPP_ENTERF(9700, 4);
	float ad_tr_pow, ad_tr_counter, ad_tr_result;
	// ad_tr_counter = 0;
	ad_tr_counter = 0.0f;
	// ad_tr_pow = ad_mathlib_powbit(ad_topbit,10);
	ad_tr_pow = qc::ad_mathlib_powbit(ad_topbit, 10.0f);
	// while (ad_tr_pow < ad_trnum) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_tr_pow < ad_trnum)) break;
		// ad_tr_counter = ad_tr_counter + 1;
		ad_tr_counter = ad_tr_counter + 1.0f;
		// ad_tr_pow = ad_tr_pow * 10;
		ad_tr_pow = ad_tr_pow * 10.0f;
	}
	// }
	// while (ad_tr_counter > 0) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_tr_counter > 0.0f)) break;
		// ad_tr_pow = ad_tr_pow / 10;
		ad_tr_pow = ad_tr_pow / 10.0f;
		// ad_tr_result = ad_mathlib_divisible(ad_trnum, ad_tr_pow);
		ad_tr_result = qc::ad_mathlib_divisible(ad_trnum, ad_tr_pow);
		// ad_trnum = ad_trnum - (ad_tr_result * ad_tr_pow);
		ad_trnum = ad_trnum - (ad_tr_result * ad_tr_pow);
		// ad_tr_counter = ad_tr_counter - 1;
		ad_tr_counter = ad_tr_counter - 1.0f;
	}
	// }
	// ad_tr_pow = ad_mathlib_powbit(ad_botbit,10);
	ad_tr_pow = qc::ad_mathlib_powbit(ad_botbit, 10.0f);
	// ad_trnum = rint(ad_trnum*ad_tr_pow);
	ad_trnum = qbi::rint(ad_trnum * ad_tr_pow);
	// ad_trnum = ad_trnum / ad_tr_pow;
	ad_trnum = ad_trnum / ad_tr_pow;
	// return ad_trnum;
	return QRET(ad_trnum);
}

// ad/ad_mathlib.qc:289
float ad_mod (float ad_a, float ad_b)
{
	QCPP_ENTERF(9701, 2);
	float t0;
	// return ad_a - (floor(ad_a / ad_b) * ad_b);
	t0 = qbi::floor(ad_a / ad_b) * ad_b;
	return QRET(ad_a - t0);
}

// ad/ad_mathlib.qc:299
float ad_anglemod (float ad_v)
{
	QCPP_ENTERF(9702, 2);
	float t0;
	// return ad_v - floor(ad_v/360) * 360;
	t0 = qbi::floor(ad_v / 360.0f) * 360.0f;
	return QRET(ad_v - t0);
}

// ad/ad_mathlib.qc:306
glm::vec3 ad_vectormod (glm::vec3 ad_targang)
{
	QCPP_ENTERF(9703, 2);
	glm::vec3 ad_finang;
	// ad_finang_x = ad_anglemod(ad_targang_x);
	ad_finang.x = qc::ad_anglemod(ad_targang.x);
	// ad_finang_y = ad_anglemod(ad_targang_y);
	ad_finang.y = qc::ad_anglemod(ad_targang.y);
	// ad_finang_z = ad_anglemod(ad_targang_z);
	ad_finang.z = qc::ad_anglemod(ad_targang.z);
	// return ad_finang;
	return QRET(ad_finang);
}

// ad/ad_mathlib.qc:332
float ad_angcomp (float ad_y1, float ad_y2)
{
	QCPP_ENTERF(9704, 2);
	float ad_answer;
	// ad_y1 = ad_anglemod(ad_y1);
	ad_y1 = qc::ad_anglemod(ad_y1);
	// ad_y2 = ad_anglemod(ad_y2);
	ad_y2 = qc::ad_anglemod(ad_y2);
	// ad_answer = ad_y1 - ad_y2;
	ad_answer = ad_y1 - ad_y2;
	// if (ad_answer > 180)
	if (ad_answer > 180.0f)
	{
		// ad_answer = ad_answer - 360;
		ad_answer = ad_answer - 360.0f;
		// return ad_answer;
		return QRET(ad_answer);
	}
	// else if (ad_answer < -180)
	if (ad_answer < -180.0f)
	{
		// ad_answer = ad_answer + 360;
		ad_answer = ad_answer + 360.0f;
	}
	// return ad_answer;
	return QRET(ad_answer);
}

// ad/ad_mathlib.qc:350
float ad_mathlib_min (float ad_a, float ad_b)
{
	QCPP_ENTERF(9705, 2);
	// if (ad_a<ad_b)
	if (ad_a < ad_b)
	{
		// return ad_a;
		return QRET(ad_a);
	}
	// return ad_b;
	return QRET(ad_b);
}

// ad/ad_mathlib.qc:358
float ad_mathlib_min3 (float ad_a, float ad_b, float ad_c)
{
	QCPP_ENTERF(9706, 2);
	// if (ad_a<ad_b)
	if (ad_a < ad_b)
	{
		// if (ad_c<ad_a)
		if (ad_c < ad_a)
		{
			// return ad_c;
			return QRET(ad_c);
		}
		// return ad_a;
		return QRET(ad_a);
	}
	// if (ad_c<ad_b)
	if (ad_c < ad_b)
	{
		// return ad_c;
		return QRET(ad_c);
	}
	// return ad_b;
	return QRET(ad_b);
}

// ad/ad_mathlib.qc:376
float ad_mathlib_min4 (float ad_a, float ad_b, float ad_c, float ad_d)
{
	QCPP_ENTERF(9707, 4);
	// return ad_mathlib_min(ad_mathlib_min3(ad_a,ad_b,ad_c),ad_d);
	return QRET(qc::ad_mathlib_min(qc::ad_mathlib_min3(ad_a, ad_b, ad_c), ad_d));
}

// ad/ad_mathlib.qc:380
float ad_mathlib_min5 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e)
{
	QCPP_ENTERF(9708, 4);
	// return ad_mathlib_min3(ad_mathlib_min3(ad_a,ad_b,ad_c),ad_d,ad_e);
	return QRET(qc::ad_mathlib_min3(qc::ad_mathlib_min3(ad_a, ad_b, ad_c), ad_d, ad_e));
}

// ad/ad_mathlib.qc:384
float ad_mathlib_min6 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e, float ad_f)
{
	QCPP_ENTERF(9709, 4);
	float t0;
	// return ad_mathlib_min(ad_mathlib_min3(ad_a,ad_b,ad_c), ad_mathlib_min3(ad_d,ad_e,ad_f));
	F(OFS_RETURN) = qc::ad_mathlib_min3(ad_a, ad_b, ad_c);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::ad_mathlib_min3(ad_d, ad_e, ad_f);
	return QRET(qc::ad_mathlib_min(t0, F(OFS_RETURN)));
}

// ad/ad_mathlib.qc:388
float ad_mathlib_min7 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e, float ad_f, float ad_g)
{
	QCPP_ENTERF(9710, 4);
	float t0;
	// return ad_mathlib_min3(ad_mathlib_min3(ad_a,ad_b,ad_c), ad_mathlib_min3(ad_d,ad_e,ad_f), ad_g);
	F(OFS_RETURN) = qc::ad_mathlib_min3(ad_a, ad_b, ad_c);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::ad_mathlib_min3(ad_d, ad_e, ad_f);
	return QRET(qc::ad_mathlib_min3(t0, F(OFS_RETURN), ad_g));
}

// ad/ad_mathlib.qc:392
float ad_mathlib_min8 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e, float ad_f, float ad_g, float ad_h)
{
	QCPP_ENTERF(9711, 4);
	float t0, t1;
	// return ad_mathlib_min3(ad_mathlib_min3(ad_a,ad_b,ad_c), ad_mathlib_min3(ad_d,ad_e,ad_f), ad_mathlib_min(ad_g, ad_h));
	F(OFS_RETURN) = qc::ad_mathlib_min3(ad_a, ad_b, ad_c);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::ad_mathlib_min3(ad_d, ad_e, ad_f);
	t1 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::ad_mathlib_min(ad_g, ad_h);
	return QRET(qc::ad_mathlib_min3(t0, t1, F(OFS_RETURN)));
}

// ad/ad_mathlib.qc:401
float ad_mathlib_max (float ad_a, float ad_b)
{
	QCPP_ENTERF(9712, 2);
	// if (ad_a>ad_b)
	if (ad_a > ad_b)
	{
		// return ad_a;
		return QRET(ad_a);
	}
	// return ad_b;
	return QRET(ad_b);
}

// ad/ad_mathlib.qc:408
float ad_mathlib_max3 (float ad_a, float ad_b, float ad_c)
{
	QCPP_ENTERF(9713, 2);
	// if (ad_a>ad_b)
	if (ad_a > ad_b)
	{
		// if (ad_c>ad_a)
		if (ad_c > ad_a)
		{
			// return ad_c;
			return QRET(ad_c);
		}
		// return ad_a;
		return QRET(ad_a);
	}
	// if (ad_c>ad_b)
	if (ad_c > ad_b)
	{
		// return ad_c;
		return QRET(ad_c);
	}
	// return ad_b;
	return QRET(ad_b);
}

// ad/ad_mathlib.qc:425
float ad_mathlib_max4 (float ad_a, float ad_b, float ad_c, float ad_d)
{
	QCPP_ENTERF(9714, 4);
	// return ad_mathlib_max(ad_mathlib_max3(ad_a,ad_b,ad_c),ad_d);
	return QRET(qc::ad_mathlib_max(qc::ad_mathlib_max3(ad_a, ad_b, ad_c), ad_d));
}

// ad/ad_mathlib.qc:429
float ad_mathlib_max5 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e)
{
	QCPP_ENTERF(9715, 4);
	// return ad_mathlib_max3(ad_mathlib_max3(ad_a,ad_b,ad_c),ad_d,ad_e);
	return QRET(qc::ad_mathlib_max3(qc::ad_mathlib_max3(ad_a, ad_b, ad_c), ad_d, ad_e));
}

// ad/ad_mathlib.qc:433
float ad_mathlib_max6 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e, float ad_f)
{
	QCPP_ENTERF(9716, 4);
	float t0;
	// return ad_mathlib_max(ad_mathlib_max3(ad_a,ad_b,ad_c), ad_mathlib_max3(ad_d,ad_e,ad_f));
	F(OFS_RETURN) = qc::ad_mathlib_max3(ad_a, ad_b, ad_c);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::ad_mathlib_max3(ad_d, ad_e, ad_f);
	return QRET(qc::ad_mathlib_max(t0, F(OFS_RETURN)));
}

// ad/ad_mathlib.qc:437
float ad_mathlib_max7 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e, float ad_f, float ad_g)
{
	QCPP_ENTERF(9717, 4);
	float t0;
	// return ad_mathlib_max3(ad_mathlib_max3(ad_a,ad_b,ad_c), ad_mathlib_max3(ad_d,ad_e,ad_f), ad_g);
	F(OFS_RETURN) = qc::ad_mathlib_max3(ad_a, ad_b, ad_c);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::ad_mathlib_max3(ad_d, ad_e, ad_f);
	return QRET(qc::ad_mathlib_max3(t0, F(OFS_RETURN), ad_g));
}

// ad/ad_mathlib.qc:441
float ad_mathlib_max8 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e, float ad_f, float ad_g, float ad_h)
{
	QCPP_ENTERF(9718, 4);
	float t0, t1;
	// return ad_mathlib_max3(ad_mathlib_max3(ad_a,ad_b,ad_c), ad_mathlib_max3(ad_d,ad_e,ad_f), ad_mathlib_max(ad_g, ad_h));
	F(OFS_RETURN) = qc::ad_mathlib_max3(ad_a, ad_b, ad_c);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::ad_mathlib_max3(ad_d, ad_e, ad_f);
	t1 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::ad_mathlib_max(ad_g, ad_h);
	return QRET(qc::ad_mathlib_max3(t0, t1, F(OFS_RETURN)));
}

// ad/ad_mathlib.qc:450
float ad_mathlib_bound (float ad_minimum, float ad_val, float ad_maximum)
{
	QCPP_ENTERF(9719, 2);
	// if (ad_val<ad_minimum)
	if (ad_val < ad_minimum)
	{
		// ad_val=ad_minimum;
		ad_val = ad_minimum;
		// return ad_val;
		return QRET(ad_val);
	}
	// else if (ad_val>ad_minimum)
	if (ad_val > ad_minimum)
	{
		// ad_val=ad_maximum;
		ad_val = ad_maximum;
	}
	// return ad_val;
	return QRET(ad_val);
}

// ad/ad_mathlib.qc:463
glm::vec3 ad_mathlib_randomvec ()
{
	QCPP_ENTERF(9720, 1);
	float t3;
	glm::vec3 ad_v;
	// ad_v_x = random() * 2 - 1;
s444260:
	QCPP_LOOP(1);
	t3 = qbi::random() * 2.0f;
	ad_v.x = t3 - 1.0f;
	// ad_v_y = random() * 2 - 1;
	t3 = qbi::random() * 2.0f;
	ad_v.y = t3 - 1.0f;
	// ad_v_z = random() * 2 - 1;
	t3 = qbi::random() * 2.0f;
	ad_v.z = t3 - 1.0f;
	// while(vlen(ad_v) > 1);
	t3 = qbi::vlen(ad_v) > 1.0f;
	if (QI(t3)) goto s444260;
	// return ad_v;
	return QRET(ad_v);
}

// ad/ad_mathlib.qc:481
float ad_rad2deg (float ad_num)
{
	QCPP_ENTERF(9721, 2);
	// float (float ad_num) ad_rad2deg = { return ad_num*ad_OneEightyOverPi; };
	return QRET(ad_num * G->ad_OneEightyOverPi);
}

// ad/ad_mathlib.qc:482
float ad_deg2rad (float ad_num)
{
	QCPP_ENTERF(9722, 2);
	// float (float ad_num) ad_deg2rad = { return ad_num*ad_PiOverOneEighty; };
	return QRET(ad_num * G->ad_PiOverOneEighty);
}

// ad/ad_mathlib.qc:489
glm::vec3 ad_mathlib_vectorotateX (glm::vec3 ad_targvec, float ad_targang)
{
	QCPP_ENTERF(9723, 3);
	float t0, t4;
	glm::vec3 ad_retvec;
	// ad_retvec_x = ad_targvec_x;
	ad_retvec.x = ad_targvec.x;
	// ad_retvec_y = (ad_targvec_y * ad_mathlib_cos(ad_targang)) - (ad_targvec_z * ad_mathlib_sin(ad_targang));
	t0 = ad_targvec.y * qc::ad_mathlib_cos(ad_targang);
	t4 = ad_targvec.z * qc::ad_mathlib_sin(ad_targang);
	ad_retvec.y = t0 - t4;
	// ad_retvec_z = (ad_targvec_y * ad_mathlib_sin(ad_targang)) + (ad_targvec_z * ad_mathlib_cos(ad_targang));
	t0 = ad_targvec.y * qc::ad_mathlib_sin(ad_targang);
	t4 = ad_targvec.z * qc::ad_mathlib_cos(ad_targang);
	ad_retvec.z = t0 + t4;
	// return(ad_retvec);
	return QRET(ad_retvec);
}

// ad/ad_mathlib.qc:498
glm::vec3 ad_mathlib_vectorotateY (glm::vec3 ad_targvec, float ad_targang)
{
	QCPP_ENTERF(9724, 2);
	float t0, t4;
	glm::vec3 ad_retvec;
	// ad_retvec_x = (ad_targvec_x * ad_mathlib_cos(ad_targang)) + (ad_targvec_z * ad_mathlib_sin(ad_targang));
	t0 = ad_targvec.x * qc::ad_mathlib_cos(ad_targang);
	t4 = ad_targvec.z * qc::ad_mathlib_sin(ad_targang);
	ad_retvec.x = t0 + t4;
	// ad_retvec_y = ad_targvec_y;
	ad_retvec.y = ad_targvec.y;
	// ad_retvec_z = (-ad_targvec_x * ad_mathlib_sin(ad_targang)) + (ad_targvec_z * ad_mathlib_cos(ad_targang));
	t0 = 0.0f - ad_targvec.x;
	t0 = t0 * qc::ad_mathlib_sin(ad_targang);
	t4 = ad_targvec.z * qc::ad_mathlib_cos(ad_targang);
	ad_retvec.z = t0 + t4;
	// return(ad_retvec);
	return QRET(ad_retvec);
}

// ad/ad_mathlib.qc:507
glm::vec3 ad_mathlib_vectorotateZ (glm::vec3 ad_targvec, float ad_targang)
{
	QCPP_ENTERF(9725, 2);
	float t0, t4;
	glm::vec3 ad_retvec;
	// ad_retvec_x = (ad_targvec_x * ad_mathlib_cos(ad_targang)) - (ad_targvec_y * ad_mathlib_sin(ad_targang));
	t0 = ad_targvec.x * qc::ad_mathlib_cos(ad_targang);
	t4 = ad_targvec.y * qc::ad_mathlib_sin(ad_targang);
	ad_retvec.x = t0 - t4;
	// ad_retvec_y = (ad_targvec_x * ad_mathlib_sin(ad_targang)) + (ad_targvec_y * ad_mathlib_cos(ad_targang));
	t0 = ad_targvec.x * qc::ad_mathlib_sin(ad_targang);
	t4 = ad_targvec.y * qc::ad_mathlib_cos(ad_targang);
	ad_retvec.y = t0 + t4;
	// ad_retvec_z = ad_targvec_z;
	ad_retvec.z = ad_targvec.z;
	// return(ad_retvec);
	return QRET(ad_retvec);
}

// ad/ad_mathlib.qc:520
float ad_mathlib_tan (float ad_theta)
{
	QCPP_ENTERF(9726, 4);
	glm::vec3 ad_ang;
	// ad_ang = '0 0 0';
	ad_ang = glm::vec3(0.0f, 0.0f, 0.0f);
	// ad_ang_y = ad_theta; //assign theta to the yaw to simplify reasoning
	ad_ang.y = ad_theta;
	// makevectors(ad_ang);
	QBUILTIN(qb::makevectors, ad_ang);
	// return v_forward_y / v_forward_x;
	return QRET(G->v_forward.y / G->v_forward.x);
}

// ad/ad_mathlib.qc:532
float ad_mathlib_atan2 (float y, float x)
{
	QCPP_ENTERF(9727, 5);
	glm::vec3 ad_ang;
	// ad_ang = '0 0 0';
	ad_ang = glm::vec3(0.0f, 0.0f, 0.0f);
	// ad_ang_x = x;
	ad_ang.x = x;
	// ad_ang_y = y;
	ad_ang.y = y;
	// return vectoyaw(ad_ang);
	return QRET(QBUILTINF(qb::vectoyaw, ad_ang));
}

// ad/ad_mathlib.qc:580
glm::vec3 ad_mathlib_vectoangles (glm::vec3 ad_targvec)
{
	QCPP_ENTERF(9728, 5);
	glm::vec3 ad_ang;
	// ad_ang = '0 0 0';
	ad_ang = glm::vec3(0.0f, 0.0f, 0.0f);
	// if (ad_targvec_y == 0 && ad_targvec_x == 0) {
	if ((ad_targvec.y == 0.0f) && (ad_targvec.x == 0.0f))
	{
		// ad_ang_y = 0; // yaw=0
		ad_ang.y = 0.0f;
		// if (ad_targvec_z > 0) ad_ang_x = 90; // pitch=90
		if (ad_targvec.z > 0.0f)
		{
			ad_ang.x = 90.0f;
			// else ad_ang_x = 270;    // pitch=270
		}
		else
		{
			ad_ang.x = 270.0f;
			// else {
			// ad_ang_y = ad_mathlib_atan2(ad_targvec_y, ad_targvec_x);
		}
	}
	else
	{
		ad_ang.y = qc::ad_mathlib_atan2(ad_targvec.y, ad_targvec.x);
		// if (ad_ang_y < 0) ad_ang_y = ad_ang_y + 360; // yaw += 360;
		if (ad_ang.y < 0.0f)
		{
			ad_ang.y = ad_ang.y + 360.0f;
		}
		// ad_ang_z = ad_mathlib_sqrt(ad_targvec_x * ad_targvec_x + ad_targvec_y * ad_targvec_y);
		ad_ang.z = qc::ad_mathlib_sqrt((ad_targvec.x * ad_targvec.x) + (ad_targvec.y * ad_targvec.y));
		// ad_ang_x = ad_mathlib_atan2(ad_targvec_z, ad_ang_z);
		ad_ang.x = qc::ad_mathlib_atan2(ad_targvec.z, ad_ang.z);
		// if (ad_ang_x < 0) ad_ang_x = ad_ang_x + 360; // pitch += 360;
		if (ad_ang.x < 0.0f)
		{
			ad_ang.x = ad_ang.x + 360.0f;
		}
		// ad_ang_z = 0;
	}
	ad_ang.z = 0.0f;
	// return ad_ang;
	return QRET(ad_ang);
}

// ad/ad_mathlib.qc:617
void ad_mathlib_makevectors (glm::vec3 ad_targang)
{
	QCPP_ENTERF(9729, 2);
	float ad_sr, ad_sp, ad_sy, ad_cr, ad_cp, ad_cy;
	// ad_sp = ad_mathlib_sin(ad_targang_x);
	ad_sp = qc::ad_mathlib_sin(ad_targang.x);
	// ad_cp = ad_mathlib_cos(ad_targang_x);
	ad_cp = qc::ad_mathlib_cos(ad_targang.x);
	// ad_sy = ad_mathlib_sin(ad_targang_y);
	ad_sy = qc::ad_mathlib_sin(ad_targang.y);
	// ad_cy = ad_mathlib_cos(ad_targang_y);
	ad_cy = qc::ad_mathlib_cos(ad_targang.y);
	// ad_sr = ad_mathlib_sin(ad_targang_z);
	ad_sr = qc::ad_mathlib_sin(ad_targang.z);
	// ad_cr = ad_mathlib_cos(ad_targang_z);
	ad_cr = qc::ad_mathlib_cos(ad_targang.z);
	// v_forward_x = ad_cp*ad_cy;
	G->v_forward.x = ad_cp * ad_cy;
	// v_forward_y = ad_cp*ad_sy;
	G->v_forward.y = ad_cp * ad_sy;
	// v_forward_z = -ad_sp;
	G->v_forward.z = 0.0f - ad_sp;
	// v_right_x = (-1*ad_sr*ad_sp*ad_cy+-1*ad_cr*-ad_sy);
	G->v_right.x = (((-1.0f * ad_sr) * ad_sp) * ad_cy) + ((-1.0f * ad_cr) * (0.0f - ad_sy));
	// v_right_y = (-1*ad_sr*ad_sp*ad_sy+-1*ad_cr*ad_cy);
	G->v_right.y = (((-1.0f * ad_sr) * ad_sp) * ad_sy) + ((-1.0f * ad_cr) * ad_cy);
	// v_right_z = -1*ad_sr*ad_cp;
	G->v_right.z = (-1.0f * ad_sr) * ad_cp;
	// v_up_x = (ad_cr*ad_sp*ad_cy+-ad_sr*-ad_sy);
	G->v_up.x = ((ad_cr * ad_sp) * ad_cy) + ((0.0f - ad_sr) * (0.0f - ad_sy));
	// v_up_y = (ad_cr*ad_sp*ad_sy+-ad_sr*ad_cy);
	G->v_up.y = ((ad_cr * ad_sp) * ad_sy) + ((0.0f - ad_sr) * ad_cy);
	// v_up_z = ad_cr*ad_cp;
	G->v_up.z = ad_cr * ad_cp;
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_crandom ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_crandom ();
}
void ad_mathlib_bitvalue ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_bitvalue (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_mathlib_sqrt ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_sqrt (F(OFS_PARM0));
}
void ad_mathlib_sin ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_sin (F(OFS_PARM0));
}
void ad_mathlib_cos ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_cos (F(OFS_PARM0));
}
void ad_mathlib_fast_pow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_fast_pow (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_mathlib_pow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_pow (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_mathlib_bitshift ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_bitshift (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_mathlib_powbit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_powbit (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_mathlib_divisible ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_divisible (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_mathlib_truncate ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_truncate (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void ad_mod ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mod (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_anglemod ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_anglemod (F(OFS_PARM0));
}
void ad_vectormod ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_vectormod (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void ad_angcomp ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_angcomp (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_mathlib_min ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_min (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_mathlib_min3 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_min3 (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void ad_mathlib_min4 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_min4 (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void ad_mathlib_min5 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_min5 (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void ad_mathlib_min6 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_min6 (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5));
}
void ad_mathlib_min7 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_min7 (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6));
}
void ad_mathlib_min8 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_min8 (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6), F(OFS_PARM7));
}
void ad_mathlib_max ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_max (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_mathlib_max3 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_max3 (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void ad_mathlib_max4 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_max4 (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void ad_mathlib_max5 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_max5 (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void ad_mathlib_max6 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_max6 (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5));
}
void ad_mathlib_max7 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_max7 (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6));
}
void ad_mathlib_max8 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_max8 (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6), F(OFS_PARM7));
}
void ad_mathlib_bound ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_bound (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void ad_mathlib_randomvec ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_mathlib_randomvec ();
	QSETV(OFS_RETURN, r);
}
void ad_rad2deg ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_rad2deg (F(OFS_PARM0));
}
void ad_deg2rad ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_deg2rad (F(OFS_PARM0));
}
void ad_mathlib_vectorotateX ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_mathlib_vectorotateX (QV(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void ad_mathlib_vectorotateY ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_mathlib_vectorotateY (QV(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void ad_mathlib_vectorotateZ ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_mathlib_vectorotateZ (QV(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void ad_mathlib_tan ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_tan (F(OFS_PARM0));
}
void ad_mathlib_atan2 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_mathlib_atan2 (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_mathlib_vectoangles ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_mathlib_vectoangles (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void ad_mathlib_makevectors ()
{
	float *const qg = qcvm->globals;
	qc::ad_mathlib_makevectors (QV(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
