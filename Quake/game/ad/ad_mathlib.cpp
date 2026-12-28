// ad_mathlib.cpp -- the game code of QuakeC's ad/ad_mathlib.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "gview/ad/ad_mathlib.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_crandom = 9690;
constexpr int ad_mathlib_bitvalue = 9691;
constexpr int ad_mathlib_sqrt = 9692;
constexpr int ad_mathlib_sin = 9693;
constexpr int ad_mathlib_cos = 9694;
constexpr int ad_mathlib_fast_pow = 9695;
constexpr int ad_mathlib_pow = 9696;
constexpr int ad_mathlib_bitshift = 9697;
constexpr int ad_mathlib_powbit = 9698;
constexpr int ad_mathlib_divisible = 9699;
constexpr int ad_mathlib_truncate = 9700;
constexpr int ad_mod = 9701;
constexpr int ad_anglemod = 9702;
constexpr int ad_vectormod = 9703;
constexpr int ad_angcomp = 9704;
constexpr int ad_mathlib_min = 9705;
constexpr int ad_mathlib_min3 = 9706;
constexpr int ad_mathlib_min4 = 9707;
constexpr int ad_mathlib_min5 = 9708;
constexpr int ad_mathlib_min6 = 9709;
constexpr int ad_mathlib_min7 = 9710;
constexpr int ad_mathlib_min8 = 9711;
constexpr int ad_mathlib_max = 9712;
constexpr int ad_mathlib_max3 = 9713;
constexpr int ad_mathlib_max4 = 9714;
constexpr int ad_mathlib_max5 = 9715;
constexpr int ad_mathlib_max6 = 9716;
constexpr int ad_mathlib_max7 = 9717;
constexpr int ad_mathlib_max8 = 9718;
constexpr int ad_mathlib_bound = 9719;
constexpr int ad_mathlib_randomvec = 9720;
constexpr int ad_rad2deg = 9721;
constexpr int ad_deg2rad = 9722;
constexpr int ad_mathlib_vectorotateY = 9724;
constexpr int ad_mathlib_vectorotateZ = 9725;
constexpr int ad_mathlib_tan = 9726;
constexpr int ad_mathlib_atan2 = 9727;
constexpr int ad_mathlib_vectoangles = 9728;
constexpr int ad_mathlib_makevectors = 9729;
} // namespace fnum
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mathlib.qc:18
float ad_crandom ()
{
	const FnFrame frame (fnum::ad_crandom);
	return 2.0f * (qbi::random () - 0.5f);
}

// ad/ad_mathlib.qc:46
float ad_mathlib_bitvalue (float ad_bitvalue, float ad_bitflag)
{
	const FnFrame frame (fnum::ad_mathlib_bitvalue);
	return qbi::floor ((float)((int)ad_bitvalue & (int)ad_bitflag) / ad_bitflag);
}

// ad/ad_mathlib.qc:54
float ad_mathlib_sqrt (float ad_num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_sqrt);
	float ad_apr;
	if (G->ad_mathlib_accuracy <= 0.0f)
	{
		G->ad_mathlib_accuracy = 0.00100000005f;
	}
	if (ad_num < G->ad_mathlib_accuracy)
	{
		return 0.0f;
	}
	if (ad_num > 1.0f)
	{
		ad_apr = ad_num;
	}
	else
	{
		ad_apr = 1.0f;
	}
	do
	{
		frame.loop ();
		ad_apr = (ad_num + (ad_apr * ad_apr)) / (2.0f * ad_apr);
	} while (qbi::fabs ((ad_apr * ad_apr) - ad_num) > (ad_num * G->ad_mathlib_accuracy));
	return ad_apr;
}

// ad/ad_mathlib.qc:74
float ad_mathlib_sin (float ad_num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_sin);
	glm::vec3 ad_vf = G->v_forward;
	glm::vec3 ad_vu = G->v_up;
	glm::vec3 ad_vr = G->v_right;
	glm::vec3 ad_ang = glm::vec3 (0.0f, 1.0f, 0.0f) * ad_num;
	bi::makevectors (ad_ang);
	ad_num = G->v_forward.y;
	G->v_forward = ad_vf;
	G->v_up = ad_vu;
	G->v_right = ad_vr;
	return ad_num;
}

// ad/ad_mathlib.qc:97
float ad_mathlib_cos (float ad_num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_cos);
	glm::vec3 ad_vf = G->v_forward;
	glm::vec3 ad_vu = G->v_up;
	glm::vec3 ad_vr = G->v_right;
	glm::vec3 ad_ang = glm::vec3 (0.0f, 1.0f, 0.0f) * ad_num;
	bi::makevectors (ad_ang);
	ad_num = G->v_forward.x;
	G->v_forward = ad_vf;
	G->v_up = ad_vu;
	G->v_right = ad_vr;
	return ad_num;
}

// ad/ad_mathlib.qc:124
float ad_mathlib_fast_pow (float ad_a, float ad_b)
{
	const FnFrame frame (fnum::ad_mathlib_fast_pow);
	float ad_fb = qbi::fabs (ad_b);
	float ad_bit = 1.0f;
	float ad_n = 1.0f;
	float ad_factor = ad_a;
	while (frame.turn () && (ad_bit <= ad_fb))
	{
		if ((float)((int)ad_fb & (int)ad_bit) != 0.0f)
		{
			ad_n = ad_n * ad_factor;
		}
		ad_factor = ad_factor * ad_factor;
		ad_bit = ad_bit * 2.0f;
	}
	if (ad_b < 0.0f)
	{
		return 1.0f / ad_n;
	}
	return ad_n;
}

// ad/ad_mathlib.qc:145
float ad_mathlib_pow (float ad_a, float ad_b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_pow);
	if (G->ad_mathlib_accuracy <= 0.0f)
	{
		G->ad_mathlib_accuracy = 0.00100000005f;
	}
	if (qbi::fabs (qbi::rint (ad_b) - ad_b) <= G->ad_mathlib_accuracy)
	{
		return qc::ad_mathlib_fast_pow (ad_a, qbi::rint (ad_b));
	}
	float ad_f = (ad_a - 1.0f) / (ad_a + 1.0f);
	float ad_e1 = 0.0f;
	float ad_e2 = 2.0f * ad_f;
	float ad_i = 1.0f;
	ad_f = ad_f * ad_f;
	while (frame.turn () && (qbi::fabs (ad_e2) > G->ad_mathlib_accuracy))
	{
		ad_e1 = ad_e1 + ad_e2;
		ad_e2 = ((ad_e2 * ad_f) * ((2.0f * ad_i) - 1.0f)) / ((2.0f * ad_i) + 1.0f);
		ad_i = ad_i + 1.0f;
	}
	ad_e2 = ad_e1 * ad_b;
	ad_f = ad_e2;
	ad_e1 = 1.0f;
	ad_i = 1.0f;
	while (frame.turn () && (qbi::fabs (ad_e2) > G->ad_mathlib_accuracy))
	{
		ad_e1 = ad_e1 + ad_e2;
		ad_i = ad_i + 1.0f;
		ad_e2 = (ad_e2 * ad_f) / ad_i;
	}
	return ad_e1;
}

// ad/ad_mathlib.qc:198
float ad_mathlib_bitshift (float ad_number, float ad_exp)
{
	const FnFrame frame (fnum::ad_mathlib_bitshift);
	float ad_bit = 1.0f;
	float ad_fexp = qbi::fabs (ad_exp);
	ad_number = qbi::rint (ad_number);
	while (frame.turn () && (ad_bit <= ad_fexp))
	{
		if ((float)((int)ad_fexp & (int)ad_bit) != 0.0f)
		{
			if (ad_exp > 0.0f)
			{
				ad_number = (ad_number * ad_bit) * 2.0f;
			}
			else
			{
				ad_number = qbi::floor (ad_number / (ad_bit * 2.0f));
			}
		}
		ad_bit = ad_bit * 2.0f;
	}
	return ad_number;
}

// ad/ad_mathlib.qc:218
float ad_mathlib_powbit (float ad_pow_loop, float ad_pow_bit)
{
	const FnFrame frame (fnum::ad_mathlib_powbit);
	float ad_pow_num = ad_pow_bit;
	float ad_pow_counter = 1.0f;
	if (ad_pow_loop < 1.0f)
	{
		ad_pow_loop = 1.0f;
	}
	while (frame.turn () && (ad_pow_counter < ad_pow_loop))
	{
		ad_pow_num = ad_pow_num * ad_pow_bit;
		ad_pow_counter = ad_pow_counter + 1.0f;
	}
	return ad_pow_num;
}

// ad/ad_mathlib.qc:236
float ad_mathlib_divisible (float ad_divnum, float ad_divider)
{
	const FnFrame frame (fnum::ad_mathlib_divisible);
	float ad_retval = 0.0f;
	if (ad_divider > ad_divnum)
	{
		return ad_retval;
	}
	while (frame.turn () && (ad_divnum >= ad_divider))
	{
		ad_divnum = ad_divnum - ad_divider;
		ad_retval = ad_retval + 1.0f;
	}
	return ad_retval;
}

// ad/ad_mathlib.qc:253
float ad_mathlib_truncate (float ad_trnum, float ad_topbit, float ad_botbit)
{
	const FnFrame frame (fnum::ad_mathlib_truncate);
	float ad_tr_counter = 0.0f;
	float ad_tr_pow = qc::ad_mathlib_powbit (ad_topbit, 10.0f);
	while (frame.turn () && (ad_tr_pow < ad_trnum))
	{
		ad_tr_counter = ad_tr_counter + 1.0f;
		ad_tr_pow = ad_tr_pow * 10.0f;
	}
	while (frame.turn () && (ad_tr_counter > 0.0f))
	{
		ad_tr_pow = ad_tr_pow / 10.0f;
		float ad_tr_result = qc::ad_mathlib_divisible (ad_trnum, ad_tr_pow);
		ad_trnum = ad_trnum - (ad_tr_result * ad_tr_pow);
		ad_tr_counter = ad_tr_counter - 1.0f;
	}
	ad_tr_pow = qc::ad_mathlib_powbit (ad_botbit, 10.0f);
	ad_trnum = qbi::rint (ad_trnum * ad_tr_pow);
	ad_trnum = ad_trnum / ad_tr_pow;
	return ad_trnum;
}

// ad/ad_mathlib.qc:289
float ad_mod (float ad_a, float ad_b)
{
	const FnFrame frame (fnum::ad_mod);
	return ad_a - (qbi::floor (ad_a / ad_b) * ad_b);
}

// ad/ad_mathlib.qc:299
float ad_anglemod (float ad_v)
{
	const FnFrame frame (fnum::ad_anglemod);
	return ad_v - (qbi::floor (ad_v / 360.0f) * 360.0f);
}

// ad/ad_mathlib.qc:306
glm::vec3 ad_vectormod (glm::vec3 ad_targang)
{
	const FnFrame frame (fnum::ad_vectormod);
	glm::vec3 ad_finang;
	ad_finang.x = qc::ad_anglemod (ad_targang.x);
	ad_finang.y = qc::ad_anglemod (ad_targang.y);
	ad_finang.z = qc::ad_anglemod (ad_targang.z);
	return ad_finang;
}

// ad/ad_mathlib.qc:332
float ad_angcomp (float ad_y1, float ad_y2)
{
	const FnFrame frame (fnum::ad_angcomp);
	ad_y1 = qc::ad_anglemod (ad_y1);
	ad_y2 = qc::ad_anglemod (ad_y2);
	float ad_answer = ad_y1 - ad_y2;
	if (ad_answer > 180.0f)
	{
		ad_answer = ad_answer - 360.0f;
		return ad_answer;
	}
	if (ad_answer < -180.0f)
	{
		ad_answer = ad_answer + 360.0f;
	}
	return ad_answer;
}

// ad/ad_mathlib.qc:350
float ad_mathlib_min (float ad_a, float ad_b)
{
	const FnFrame frame (fnum::ad_mathlib_min);
	if (ad_a < ad_b)
	{
		return ad_a;
	}
	return ad_b;
}

// ad/ad_mathlib.qc:358
float ad_mathlib_min3 (float ad_a, float ad_b, float ad_c)
{
	const FnFrame frame (fnum::ad_mathlib_min3);
	if (ad_a < ad_b)
	{
		if (ad_c < ad_a)
		{
			return ad_c;
		}
		return ad_a;
	}
	if (ad_c < ad_b)
	{
		return ad_c;
	}
	return ad_b;
}

// ad/ad_mathlib.qc:376
float ad_mathlib_min4 (float ad_a, float ad_b, float ad_c, float ad_d)
{
	const FnFrame frame (fnum::ad_mathlib_min4);
	return qc::ad_mathlib_min (qc::ad_mathlib_min3 (ad_a, ad_b, ad_c), ad_d);
}

// ad/ad_mathlib.qc:380
float ad_mathlib_min5 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e)
{
	const FnFrame frame (fnum::ad_mathlib_min5);
	return qc::ad_mathlib_min3 (qc::ad_mathlib_min3 (ad_a, ad_b, ad_c), ad_d, ad_e);
}

// ad/ad_mathlib.qc:384
float ad_mathlib_min6 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e, float ad_f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_min6);
	float t0 = qc::ad_mathlib_min3 (ad_a, ad_b, ad_c);
	return qc::ad_mathlib_min (t0, qc::ad_mathlib_min3 (ad_d, ad_e, ad_f));
}

// ad/ad_mathlib.qc:388
float ad_mathlib_min7 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e, float ad_f, float ad_g)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_min7);
	float t0 = qc::ad_mathlib_min3 (ad_a, ad_b, ad_c);
	return qc::ad_mathlib_min3 (t0, qc::ad_mathlib_min3 (ad_d, ad_e, ad_f), ad_g);
}

// ad/ad_mathlib.qc:392
float ad_mathlib_min8 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e, float ad_f, float ad_g, float ad_h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_min8);
	float t0 = qc::ad_mathlib_min3 (ad_a, ad_b, ad_c);
	float t1 = qc::ad_mathlib_min3 (ad_d, ad_e, ad_f);
	return qc::ad_mathlib_min3 (t0, t1, qc::ad_mathlib_min (ad_g, ad_h));
}

// ad/ad_mathlib.qc:401
float ad_mathlib_max (float ad_a, float ad_b)
{
	const FnFrame frame (fnum::ad_mathlib_max);
	if (ad_a > ad_b)
	{
		return ad_a;
	}
	return ad_b;
}

// ad/ad_mathlib.qc:408
float ad_mathlib_max3 (float ad_a, float ad_b, float ad_c)
{
	const FnFrame frame (fnum::ad_mathlib_max3);
	if (ad_a > ad_b)
	{
		if (ad_c > ad_a)
		{
			return ad_c;
		}
		return ad_a;
	}
	if (ad_c > ad_b)
	{
		return ad_c;
	}
	return ad_b;
}

// ad/ad_mathlib.qc:425
float ad_mathlib_max4 (float ad_a, float ad_b, float ad_c, float ad_d)
{
	const FnFrame frame (fnum::ad_mathlib_max4);
	return qc::ad_mathlib_max (qc::ad_mathlib_max3 (ad_a, ad_b, ad_c), ad_d);
}

// ad/ad_mathlib.qc:429
float ad_mathlib_max5 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e)
{
	const FnFrame frame (fnum::ad_mathlib_max5);
	return qc::ad_mathlib_max3 (qc::ad_mathlib_max3 (ad_a, ad_b, ad_c), ad_d, ad_e);
}

// ad/ad_mathlib.qc:433
float ad_mathlib_max6 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e, float ad_f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_max6);
	float t0 = qc::ad_mathlib_max3 (ad_a, ad_b, ad_c);
	return qc::ad_mathlib_max (t0, qc::ad_mathlib_max3 (ad_d, ad_e, ad_f));
}

// ad/ad_mathlib.qc:437
float ad_mathlib_max7 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e, float ad_f, float ad_g)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_max7);
	float t0 = qc::ad_mathlib_max3 (ad_a, ad_b, ad_c);
	return qc::ad_mathlib_max3 (t0, qc::ad_mathlib_max3 (ad_d, ad_e, ad_f), ad_g);
}

// ad/ad_mathlib.qc:441
float ad_mathlib_max8 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e, float ad_f, float ad_g, float ad_h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_max8);
	float t0 = qc::ad_mathlib_max3 (ad_a, ad_b, ad_c);
	float t1 = qc::ad_mathlib_max3 (ad_d, ad_e, ad_f);
	return qc::ad_mathlib_max3 (t0, t1, qc::ad_mathlib_max (ad_g, ad_h));
}

// ad/ad_mathlib.qc:450
float ad_mathlib_bound (float ad_minimum, float ad_val, float ad_maximum)
{
	const FnFrame frame (fnum::ad_mathlib_bound);
	if (ad_val < ad_minimum)
	{
		ad_val = ad_minimum;
		return ad_val;
	}
	if (ad_val > ad_minimum)
	{
		ad_val = ad_maximum;
	}
	return ad_val;
}

// ad/ad_mathlib.qc:463
glm::vec3 ad_mathlib_randomvec ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_randomvec);
	float t3;
	glm::vec3 ad_v;
	do
	{
		frame.loop ();
		t3 = qbi::random () * 2.0f;
		ad_v.x = t3 - 1.0f;
		t3 = qbi::random () * 2.0f;
		ad_v.y = t3 - 1.0f;
		t3 = qbi::random () * 2.0f;
		ad_v.z = t3 - 1.0f;
		t3 = qbi::vlen (ad_v) > 1.0f;
	} while (QI (t3));
	return ad_v;
}

// ad/ad_mathlib.qc:481
float ad_rad2deg (float ad_num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rad2deg);
	return ad_num * 57.2957687f;
}

// ad/ad_mathlib.qc:482
float ad_deg2rad (float ad_num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deg2rad);
	return ad_num * 0.0174529999f;
}

// ad/ad_mathlib.qc:498
glm::vec3 ad_mathlib_vectorotateY (glm::vec3 ad_targvec, float ad_targang)
{
	const FnFrame frame (fnum::ad_mathlib_vectorotateY);
	glm::vec3 ad_retvec;
	float t0 = ad_targvec.x * qc::ad_mathlib_cos (ad_targang);
	ad_retvec.x = t0 + (ad_targvec.z * qc::ad_mathlib_sin (ad_targang));
	ad_retvec.y = ad_targvec.y;
	t0 = 0.0f - ad_targvec.x;
	t0 = t0 * qc::ad_mathlib_sin (ad_targang);
	ad_retvec.z = t0 + (ad_targvec.z * qc::ad_mathlib_cos (ad_targang));
	return ad_retvec;
}

// ad/ad_mathlib.qc:507
glm::vec3 ad_mathlib_vectorotateZ (glm::vec3 ad_targvec, float ad_targang)
{
	const FnFrame frame (fnum::ad_mathlib_vectorotateZ);
	glm::vec3 ad_retvec;
	float t0 = ad_targvec.x * qc::ad_mathlib_cos (ad_targang);
	ad_retvec.x = t0 - (ad_targvec.y * qc::ad_mathlib_sin (ad_targang));
	t0 = ad_targvec.x * qc::ad_mathlib_sin (ad_targang);
	ad_retvec.y = t0 + (ad_targvec.y * qc::ad_mathlib_cos (ad_targang));
	ad_retvec.z = ad_targvec.z;
	return ad_retvec;
}

// ad/ad_mathlib.qc:520
float ad_mathlib_tan (float ad_theta)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_tan);
	glm::vec3 ad_ang = glm::vec3 (0.0f, 0.0f, 0.0f);
	// assign theta to the yaw to simplify reasoning
	ad_ang.y = ad_theta;
	bi::makevectors (ad_ang);
	return G->v_forward.y / G->v_forward.x;
}

// ad/ad_mathlib.qc:532
float ad_mathlib_atan2 (float y, float x)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_atan2);
	glm::vec3 ad_ang = glm::vec3 (0.0f, 0.0f, 0.0f);
	ad_ang.x = x;
	ad_ang.y = y;
	return bi::vectoyaw (ad_ang);
}

// ad/ad_mathlib.qc:580
glm::vec3 ad_mathlib_vectoangles (glm::vec3 ad_targvec)
{
	const FnFrame frame (fnum::ad_mathlib_vectoangles);
	glm::vec3 ad_ang = glm::vec3 (0.0f, 0.0f, 0.0f);
	if ((ad_targvec.y == 0.0f) && (ad_targvec.x == 0.0f))
	{
		// yaw=0
		ad_ang.y = 0.0f;
		// pitch=90
		if (ad_targvec.z > 0.0f)
		{
			ad_ang.x = 90.0f;
			// pitch=270
		}
		else
		{
			ad_ang.x = 270.0f;
		}
	}
	else
	{
		ad_ang.y = qc::ad_mathlib_atan2 (ad_targvec.y, ad_targvec.x);
		// yaw += 360;
		if (ad_ang.y < 0.0f)
		{
			ad_ang.y = ad_ang.y + 360.0f;
		}
		ad_ang.z = qc::ad_mathlib_sqrt ((ad_targvec.x * ad_targvec.x) + (ad_targvec.y * ad_targvec.y));
		ad_ang.x = qc::ad_mathlib_atan2 (ad_targvec.z, ad_ang.z);
		// pitch += 360;
		if (ad_ang.x < 0.0f)
		{
			ad_ang.x = ad_ang.x + 360.0f;
		}
	}
	ad_ang.z = 0.0f;
	return ad_ang;
}

// ad/ad_mathlib.qc:617
void ad_mathlib_makevectors (glm::vec3 ad_targang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_makevectors);
	float ad_sp = qc::ad_mathlib_sin (ad_targang.x);
	float ad_cp = qc::ad_mathlib_cos (ad_targang.x);
	float ad_sy = qc::ad_mathlib_sin (ad_targang.y);
	float ad_cy = qc::ad_mathlib_cos (ad_targang.y);
	float ad_sr = qc::ad_mathlib_sin (ad_targang.z);
	float ad_cr = qc::ad_mathlib_cos (ad_targang.z);
	G->v_forward.x = ad_cp * ad_cy;
	G->v_forward.y = ad_cp * ad_sy;
	G->v_forward.z = 0.0f - ad_sp;
	G->v_right.x = (((-1.0f * ad_sr) * ad_sp) * ad_cy) + ((-1.0f * ad_cr) * (0.0f - ad_sy));
	G->v_right.y = (((-1.0f * ad_sr) * ad_sp) * ad_sy) + ((-1.0f * ad_cr) * ad_cy);
	G->v_right.z = (-1.0f * ad_sr) * ad_cp;
	G->v_up.x = ((ad_cr * ad_sp) * ad_cy) + ((0.0f - ad_sr) * (0.0f - ad_sy));
	G->v_up.y = ((ad_cr * ad_sp) * ad_sy) + ((0.0f - ad_sr) * ad_cy);
	G->v_up.z = ad_cr * ad_cp;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
