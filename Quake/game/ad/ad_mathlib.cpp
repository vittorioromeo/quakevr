// ad_mathlib.cpp -- the game code of QuakeC's ad/ad_mathlib.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "gview/ad/ad_mathlib.h"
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
} // namespace qb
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
	float t0;
	// float() ad_crandom = { return 2*(random() - 0.5); };
	t0 = qbi::random () - 0.5f;
	return 2.0f * t0;
}

// ad/ad_mathlib.qc:46
float ad_mathlib_bitvalue (float ad_bitvalue, float ad_bitflag)
{
	const FnFrame frame (fnum::ad_mathlib_bitvalue);
	// return floor( (ad_bitvalue & ad_bitflag) / ad_bitflag);
	return qbi::floor ((float)((int)ad_bitvalue & (int)ad_bitflag) / ad_bitflag);
}

// ad/ad_mathlib.qc:54
float ad_mathlib_sqrt (float ad_num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_sqrt);
	float ad_apr;
	// if(ad_mathlib_accuracy <= 0) ad_mathlib_accuracy = 0.001;
	if (G->ad_mathlib_accuracy <= 0.0f)
	{
		G->ad_mathlib_accuracy = 0.00100000005f;
	}
	// if (ad_num < ad_mathlib_accuracy) return 0;
	if (ad_num < G->ad_mathlib_accuracy)
	{
		return 0.0f;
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
	do
	{
		frame.loop ();
		ad_apr = (ad_num + (ad_apr * ad_apr)) / (2.0f * ad_apr);
		// while (fabs((ad_apr * ad_apr) - ad_num) > (ad_num * ad_mathlib_accuracy));
	} while (qbi::fabs ((ad_apr * ad_apr) - ad_num) > (ad_num * G->ad_mathlib_accuracy));
	// return ad_apr;
	return ad_apr;
}

// ad/ad_mathlib.qc:74
float ad_mathlib_sin (float ad_num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_sin);
	glm::vec3 ad_ang, ad_vf, ad_vu, ad_vr;
	// ad_vf = v_forward;
	ad_vf = G->v_forward;
	// ad_vu = v_up;
	ad_vu = G->v_up;
	// ad_vr = v_right;
	ad_vr = G->v_right;
	// ad_ang = '0 1 0' * ad_num;
	ad_ang = glm::vec3 (0.0f, 1.0f, 0.0f) * ad_num;
	// makevectors(ad_ang);
	bi::makevectors (ad_ang);
	// ad_num = v_forward_y;
	ad_num = G->v_forward.y;
	// v_forward = ad_vf;
	G->v_forward = ad_vf;
	// v_up = ad_vu;
	G->v_up = ad_vu;
	// v_right = ad_vr;
	G->v_right = ad_vr;
	// return ad_num;
	return ad_num;
}

// ad/ad_mathlib.qc:97
float ad_mathlib_cos (float ad_num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_cos);
	glm::vec3 ad_ang, ad_vf, ad_vu, ad_vr;
	// ad_vf = v_forward;
	ad_vf = G->v_forward;
	// ad_vu = v_up;
	ad_vu = G->v_up;
	// ad_vr = v_right;
	ad_vr = G->v_right;
	// ad_ang = '0 1 0' * ad_num;
	ad_ang = glm::vec3 (0.0f, 1.0f, 0.0f) * ad_num;
	// makevectors(ad_ang);
	bi::makevectors (ad_ang);
	// ad_num = v_forward_x;
	ad_num = G->v_forward.x;
	// v_forward = ad_vf;
	G->v_forward = ad_vf;
	// v_up = ad_vu;
	G->v_up = ad_vu;
	// v_right = ad_vr;
	G->v_right = ad_vr;
	// return ad_num;
	return ad_num;
}

// ad/ad_mathlib.qc:124
float ad_mathlib_fast_pow (float ad_a, float ad_b)
{
	const FnFrame frame (fnum::ad_mathlib_fast_pow);
	float ad_fb, ad_n, ad_bit, ad_factor;
	// ad_fb = fabs(ad_b);
	ad_fb = qbi::fabs (ad_b);
	// ad_bit = 1;
	ad_bit = 1.0f;
	// ad_n = 1;
	ad_n = 1.0f;
	// ad_factor = ad_a;
	ad_factor = ad_a;
	// while (ad_bit <= ad_fb)
	for (;;)
	{
		frame.loop ();
		if (!(ad_bit <= ad_fb))
			break;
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
		return 1.0f / ad_n;
	}
	// return ad_n;
	return ad_n;
}

// ad/ad_mathlib.qc:145
float ad_mathlib_pow (float ad_a, float ad_b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_pow);
	float ad_e1, ad_e2, ad_f, ad_i, t0;
	// if (ad_mathlib_accuracy <= 0)
	if (G->ad_mathlib_accuracy <= 0.0f)
	{
		// ad_mathlib_accuracy = 0.001;
		G->ad_mathlib_accuracy = 0.00100000005f;
	}
	// if (fabs(rint(ad_b) - ad_b) <= ad_mathlib_accuracy)
	if (qbi::fabs (qbi::rint (ad_b) - ad_b) <= G->ad_mathlib_accuracy)
	{
		// return ad_mathlib_fast_pow(ad_a, rint(ad_b));
		return qc::ad_mathlib_fast_pow (ad_a, qbi::rint (ad_b));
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
		frame.loop ();
		if (!(qbi::fabs (ad_e2) > G->ad_mathlib_accuracy))
			break;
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
		frame.loop ();
		if (!(qbi::fabs (ad_e2) > G->ad_mathlib_accuracy))
			break;
		// ad_e1 = ad_e1 + ad_e2;
		ad_e1 = ad_e1 + ad_e2;
		// ad_i = ad_i + 1;
		ad_i = ad_i + 1.0f;
		// ad_e2 = ad_e2 * ad_f / ad_i;
		ad_e2 = (ad_e2 * ad_f) / ad_i;
	}
	// }
	// return ad_e1;
	return ad_e1;
}

// ad/ad_mathlib.qc:198
float ad_mathlib_bitshift (float ad_number, float ad_exp)
{
	const FnFrame frame (fnum::ad_mathlib_bitshift);
	float ad_bit, ad_fexp;
	// ad_bit = 1;
	ad_bit = 1.0f;
	// ad_fexp = fabs(ad_exp);
	ad_fexp = qbi::fabs (ad_exp);
	// ad_number = rint(ad_number);
	ad_number = qbi::rint (ad_number);
	// while (ad_bit <= ad_fexp) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_bit <= ad_fexp))
			break;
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
				ad_number = qbi::floor (ad_number / (ad_bit * 2.0f));
				// ad_bit = ad_bit * 2;
			}
		}
		ad_bit = ad_bit * 2.0f;
	}
	// }
	// return ad_number;
	return ad_number;
}

// ad/ad_mathlib.qc:218
float ad_mathlib_powbit (float ad_pow_loop, float ad_pow_bit)
{
	const FnFrame frame (fnum::ad_mathlib_powbit);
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
		frame.loop ();
		if (!(ad_pow_counter < ad_pow_loop))
			break;
		// ad_pow_num = ad_pow_num * ad_pow_bit;
		ad_pow_num = ad_pow_num * ad_pow_bit;
		// ad_pow_counter = ad_pow_counter + 1;
		ad_pow_counter = ad_pow_counter + 1.0f;
	}
	// }
	// return ad_pow_num;
	return ad_pow_num;
}

// ad/ad_mathlib.qc:236
float ad_mathlib_divisible (float ad_divnum, float ad_divider)
{
	const FnFrame frame (fnum::ad_mathlib_divisible);
	float ad_retval;
	// ad_retval = 0;
	ad_retval = 0.0f;
	// if (ad_divider > ad_divnum) return ad_retval;
	if (ad_divider > ad_divnum)
	{
		return ad_retval;
	}
	// while (ad_divnum >= ad_divider) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_divnum >= ad_divider))
			break;
		// ad_divnum = ad_divnum - ad_divider;
		ad_divnum = ad_divnum - ad_divider;
		// ad_retval = ad_retval + 1;
		ad_retval = ad_retval + 1.0f;
	}
	// }
	// return ad_retval;
	return ad_retval;
}

// ad/ad_mathlib.qc:253
float ad_mathlib_truncate (float ad_trnum, float ad_topbit, float ad_botbit)
{
	const FnFrame frame (fnum::ad_mathlib_truncate);
	float ad_tr_pow, ad_tr_counter, ad_tr_result;
	// ad_tr_counter = 0;
	ad_tr_counter = 0.0f;
	// ad_tr_pow = ad_mathlib_powbit(ad_topbit,10);
	ad_tr_pow = qc::ad_mathlib_powbit (ad_topbit, 10.0f);
	// while (ad_tr_pow < ad_trnum) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_tr_pow < ad_trnum))
			break;
		// ad_tr_counter = ad_tr_counter + 1;
		ad_tr_counter = ad_tr_counter + 1.0f;
		// ad_tr_pow = ad_tr_pow * 10;
		ad_tr_pow = ad_tr_pow * 10.0f;
	}
	// }
	// while (ad_tr_counter > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_tr_counter > 0.0f))
			break;
		// ad_tr_pow = ad_tr_pow / 10;
		ad_tr_pow = ad_tr_pow / 10.0f;
		// ad_tr_result = ad_mathlib_divisible(ad_trnum, ad_tr_pow);
		ad_tr_result = qc::ad_mathlib_divisible (ad_trnum, ad_tr_pow);
		// ad_trnum = ad_trnum - (ad_tr_result * ad_tr_pow);
		ad_trnum = ad_trnum - (ad_tr_result * ad_tr_pow);
		// ad_tr_counter = ad_tr_counter - 1;
		ad_tr_counter = ad_tr_counter - 1.0f;
	}
	// }
	// ad_tr_pow = ad_mathlib_powbit(ad_botbit,10);
	ad_tr_pow = qc::ad_mathlib_powbit (ad_botbit, 10.0f);
	// ad_trnum = rint(ad_trnum*ad_tr_pow);
	ad_trnum = qbi::rint (ad_trnum * ad_tr_pow);
	// ad_trnum = ad_trnum / ad_tr_pow;
	ad_trnum = ad_trnum / ad_tr_pow;
	// return ad_trnum;
	return ad_trnum;
}

// ad/ad_mathlib.qc:289
float ad_mod (float ad_a, float ad_b)
{
	const FnFrame frame (fnum::ad_mod);
	float t0;
	// return ad_a - (floor(ad_a / ad_b) * ad_b);
	t0 = qbi::floor (ad_a / ad_b) * ad_b;
	return ad_a - t0;
}

// ad/ad_mathlib.qc:299
float ad_anglemod (float ad_v)
{
	const FnFrame frame (fnum::ad_anglemod);
	float t0;
	// return ad_v - floor(ad_v/360) * 360;
	t0 = qbi::floor (ad_v / 360.0f) * 360.0f;
	return ad_v - t0;
}

// ad/ad_mathlib.qc:306
glm::vec3 ad_vectormod (glm::vec3 ad_targang)
{
	const FnFrame frame (fnum::ad_vectormod);
	glm::vec3 ad_finang;
	// ad_finang_x = ad_anglemod(ad_targang_x);
	ad_finang.x = qc::ad_anglemod (ad_targang.x);
	// ad_finang_y = ad_anglemod(ad_targang_y);
	ad_finang.y = qc::ad_anglemod (ad_targang.y);
	// ad_finang_z = ad_anglemod(ad_targang_z);
	ad_finang.z = qc::ad_anglemod (ad_targang.z);
	// return ad_finang;
	return ad_finang;
}

// ad/ad_mathlib.qc:332
float ad_angcomp (float ad_y1, float ad_y2)
{
	const FnFrame frame (fnum::ad_angcomp);
	float ad_answer;
	// ad_y1 = ad_anglemod(ad_y1);
	ad_y1 = qc::ad_anglemod (ad_y1);
	// ad_y2 = ad_anglemod(ad_y2);
	ad_y2 = qc::ad_anglemod (ad_y2);
	// ad_answer = ad_y1 - ad_y2;
	ad_answer = ad_y1 - ad_y2;
	// if (ad_answer > 180)
	if (ad_answer > 180.0f)
	{
		// ad_answer = ad_answer - 360;
		ad_answer = ad_answer - 360.0f;
		// return ad_answer;
		return ad_answer;
	}
	// else if (ad_answer < -180)
	if (ad_answer < -180.0f)
	{
		// ad_answer = ad_answer + 360;
		ad_answer = ad_answer + 360.0f;
	}
	// return ad_answer;
	return ad_answer;
}

// ad/ad_mathlib.qc:350
float ad_mathlib_min (float ad_a, float ad_b)
{
	const FnFrame frame (fnum::ad_mathlib_min);
	// if (ad_a<ad_b)
	if (ad_a < ad_b)
	{
		// return ad_a;
		return ad_a;
	}
	// return ad_b;
	return ad_b;
}

// ad/ad_mathlib.qc:358
float ad_mathlib_min3 (float ad_a, float ad_b, float ad_c)
{
	const FnFrame frame (fnum::ad_mathlib_min3);
	// if (ad_a<ad_b)
	if (ad_a < ad_b)
	{
		// if (ad_c<ad_a)
		if (ad_c < ad_a)
		{
			// return ad_c;
			return ad_c;
		}
		// return ad_a;
		return ad_a;
	}
	// if (ad_c<ad_b)
	if (ad_c < ad_b)
	{
		// return ad_c;
		return ad_c;
	}
	// return ad_b;
	return ad_b;
}

// ad/ad_mathlib.qc:376
float ad_mathlib_min4 (float ad_a, float ad_b, float ad_c, float ad_d)
{
	const FnFrame frame (fnum::ad_mathlib_min4);
	// return ad_mathlib_min(ad_mathlib_min3(ad_a,ad_b,ad_c),ad_d);
	return qc::ad_mathlib_min (qc::ad_mathlib_min3 (ad_a, ad_b, ad_c), ad_d);
}

// ad/ad_mathlib.qc:380
float ad_mathlib_min5 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e)
{
	const FnFrame frame (fnum::ad_mathlib_min5);
	// return ad_mathlib_min3(ad_mathlib_min3(ad_a,ad_b,ad_c),ad_d,ad_e);
	return qc::ad_mathlib_min3 (qc::ad_mathlib_min3 (ad_a, ad_b, ad_c), ad_d, ad_e);
}

// ad/ad_mathlib.qc:384
float ad_mathlib_min6 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e, float ad_f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_min6);
	float t0;
	// return ad_mathlib_min(ad_mathlib_min3(ad_a,ad_b,ad_c), ad_mathlib_min3(ad_d,ad_e,ad_f));
	t0 = qc::ad_mathlib_min3 (ad_a, ad_b, ad_c);
	return qc::ad_mathlib_min (t0, qc::ad_mathlib_min3 (ad_d, ad_e, ad_f));
}

// ad/ad_mathlib.qc:388
float ad_mathlib_min7 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e, float ad_f, float ad_g)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_min7);
	float t0;
	// return ad_mathlib_min3(ad_mathlib_min3(ad_a,ad_b,ad_c), ad_mathlib_min3(ad_d,ad_e,ad_f), ad_g);
	t0 = qc::ad_mathlib_min3 (ad_a, ad_b, ad_c);
	return qc::ad_mathlib_min3 (t0, qc::ad_mathlib_min3 (ad_d, ad_e, ad_f), ad_g);
}

// ad/ad_mathlib.qc:392
float ad_mathlib_min8 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e, float ad_f, float ad_g, float ad_h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_min8);
	float t0, t1;
	// return ad_mathlib_min3(ad_mathlib_min3(ad_a,ad_b,ad_c), ad_mathlib_min3(ad_d,ad_e,ad_f), ad_mathlib_min(ad_g, ad_h));
	t0 = qc::ad_mathlib_min3 (ad_a, ad_b, ad_c);
	t1 = qc::ad_mathlib_min3 (ad_d, ad_e, ad_f);
	return qc::ad_mathlib_min3 (t0, t1, qc::ad_mathlib_min (ad_g, ad_h));
}

// ad/ad_mathlib.qc:401
float ad_mathlib_max (float ad_a, float ad_b)
{
	const FnFrame frame (fnum::ad_mathlib_max);
	// if (ad_a>ad_b)
	if (ad_a > ad_b)
	{
		// return ad_a;
		return ad_a;
	}
	// return ad_b;
	return ad_b;
}

// ad/ad_mathlib.qc:408
float ad_mathlib_max3 (float ad_a, float ad_b, float ad_c)
{
	const FnFrame frame (fnum::ad_mathlib_max3);
	// if (ad_a>ad_b)
	if (ad_a > ad_b)
	{
		// if (ad_c>ad_a)
		if (ad_c > ad_a)
		{
			// return ad_c;
			return ad_c;
		}
		// return ad_a;
		return ad_a;
	}
	// if (ad_c>ad_b)
	if (ad_c > ad_b)
	{
		// return ad_c;
		return ad_c;
	}
	// return ad_b;
	return ad_b;
}

// ad/ad_mathlib.qc:425
float ad_mathlib_max4 (float ad_a, float ad_b, float ad_c, float ad_d)
{
	const FnFrame frame (fnum::ad_mathlib_max4);
	// return ad_mathlib_max(ad_mathlib_max3(ad_a,ad_b,ad_c),ad_d);
	return qc::ad_mathlib_max (qc::ad_mathlib_max3 (ad_a, ad_b, ad_c), ad_d);
}

// ad/ad_mathlib.qc:429
float ad_mathlib_max5 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e)
{
	const FnFrame frame (fnum::ad_mathlib_max5);
	// return ad_mathlib_max3(ad_mathlib_max3(ad_a,ad_b,ad_c),ad_d,ad_e);
	return qc::ad_mathlib_max3 (qc::ad_mathlib_max3 (ad_a, ad_b, ad_c), ad_d, ad_e);
}

// ad/ad_mathlib.qc:433
float ad_mathlib_max6 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e, float ad_f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_max6);
	float t0;
	// return ad_mathlib_max(ad_mathlib_max3(ad_a,ad_b,ad_c), ad_mathlib_max3(ad_d,ad_e,ad_f));
	t0 = qc::ad_mathlib_max3 (ad_a, ad_b, ad_c);
	return qc::ad_mathlib_max (t0, qc::ad_mathlib_max3 (ad_d, ad_e, ad_f));
}

// ad/ad_mathlib.qc:437
float ad_mathlib_max7 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e, float ad_f, float ad_g)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_max7);
	float t0;
	// return ad_mathlib_max3(ad_mathlib_max3(ad_a,ad_b,ad_c), ad_mathlib_max3(ad_d,ad_e,ad_f), ad_g);
	t0 = qc::ad_mathlib_max3 (ad_a, ad_b, ad_c);
	return qc::ad_mathlib_max3 (t0, qc::ad_mathlib_max3 (ad_d, ad_e, ad_f), ad_g);
}

// ad/ad_mathlib.qc:441
float ad_mathlib_max8 (float ad_a, float ad_b, float ad_c, float ad_d, float ad_e, float ad_f, float ad_g, float ad_h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_max8);
	float t0, t1;
	// return ad_mathlib_max3(ad_mathlib_max3(ad_a,ad_b,ad_c), ad_mathlib_max3(ad_d,ad_e,ad_f), ad_mathlib_max(ad_g, ad_h));
	t0 = qc::ad_mathlib_max3 (ad_a, ad_b, ad_c);
	t1 = qc::ad_mathlib_max3 (ad_d, ad_e, ad_f);
	return qc::ad_mathlib_max3 (t0, t1, qc::ad_mathlib_max (ad_g, ad_h));
}

// ad/ad_mathlib.qc:450
float ad_mathlib_bound (float ad_minimum, float ad_val, float ad_maximum)
{
	const FnFrame frame (fnum::ad_mathlib_bound);
	// if (ad_val<ad_minimum)
	if (ad_val < ad_minimum)
	{
		// ad_val=ad_minimum;
		ad_val = ad_minimum;
		// return ad_val;
		return ad_val;
	}
	// else if (ad_val>ad_minimum)
	if (ad_val > ad_minimum)
	{
		// ad_val=ad_maximum;
		ad_val = ad_maximum;
	}
	// return ad_val;
	return ad_val;
}

// ad/ad_mathlib.qc:463
glm::vec3 ad_mathlib_randomvec ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_randomvec);
	float t3;
	glm::vec3 ad_v;
	// ad_v_x = random() * 2 - 1;
	do
	{
		frame.loop ();
		t3 = qbi::random () * 2.0f;
		ad_v.x = t3 - 1.0f;
		// ad_v_y = random() * 2 - 1;
		t3 = qbi::random () * 2.0f;
		ad_v.y = t3 - 1.0f;
		// ad_v_z = random() * 2 - 1;
		t3 = qbi::random () * 2.0f;
		ad_v.z = t3 - 1.0f;
		// while(vlen(ad_v) > 1);
		t3 = qbi::vlen (ad_v) > 1.0f;
	} while (QI (t3));
	// return ad_v;
	return ad_v;
}

// ad/ad_mathlib.qc:481
float ad_rad2deg (float ad_num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rad2deg);
	// float (float ad_num) ad_rad2deg = { return ad_num*ad_OneEightyOverPi; };
	return ad_num * G->ad_OneEightyOverPi;
}

// ad/ad_mathlib.qc:482
float ad_deg2rad (float ad_num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_deg2rad);
	// float (float ad_num) ad_deg2rad = { return ad_num*ad_PiOverOneEighty; };
	return ad_num * G->ad_PiOverOneEighty;
}

// ad/ad_mathlib.qc:498
glm::vec3 ad_mathlib_vectorotateY (glm::vec3 ad_targvec, float ad_targang)
{
	const FnFrame frame (fnum::ad_mathlib_vectorotateY);
	float t0, t4;
	glm::vec3 ad_retvec;
	// ad_retvec_x = (ad_targvec_x * ad_mathlib_cos(ad_targang)) + (ad_targvec_z * ad_mathlib_sin(ad_targang));
	t0 = ad_targvec.x * qc::ad_mathlib_cos (ad_targang);
	t4 = ad_targvec.z * qc::ad_mathlib_sin (ad_targang);
	ad_retvec.x = t0 + t4;
	// ad_retvec_y = ad_targvec_y;
	ad_retvec.y = ad_targvec.y;
	// ad_retvec_z = (-ad_targvec_x * ad_mathlib_sin(ad_targang)) + (ad_targvec_z * ad_mathlib_cos(ad_targang));
	t0 = 0.0f - ad_targvec.x;
	t0 = t0 * qc::ad_mathlib_sin (ad_targang);
	t4 = ad_targvec.z * qc::ad_mathlib_cos (ad_targang);
	ad_retvec.z = t0 + t4;
	// return(ad_retvec);
	return ad_retvec;
}

// ad/ad_mathlib.qc:507
glm::vec3 ad_mathlib_vectorotateZ (glm::vec3 ad_targvec, float ad_targang)
{
	const FnFrame frame (fnum::ad_mathlib_vectorotateZ);
	float t0, t4;
	glm::vec3 ad_retvec;
	// ad_retvec_x = (ad_targvec_x * ad_mathlib_cos(ad_targang)) - (ad_targvec_y * ad_mathlib_sin(ad_targang));
	t0 = ad_targvec.x * qc::ad_mathlib_cos (ad_targang);
	t4 = ad_targvec.y * qc::ad_mathlib_sin (ad_targang);
	ad_retvec.x = t0 - t4;
	// ad_retvec_y = (ad_targvec_x * ad_mathlib_sin(ad_targang)) + (ad_targvec_y * ad_mathlib_cos(ad_targang));
	t0 = ad_targvec.x * qc::ad_mathlib_sin (ad_targang);
	t4 = ad_targvec.y * qc::ad_mathlib_cos (ad_targang);
	ad_retvec.y = t0 + t4;
	// ad_retvec_z = ad_targvec_z;
	ad_retvec.z = ad_targvec.z;
	// return(ad_retvec);
	return ad_retvec;
}

// ad/ad_mathlib.qc:520
float ad_mathlib_tan (float ad_theta)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_tan);
	glm::vec3 ad_ang;
	// ad_ang = '0 0 0';
	ad_ang = glm::vec3 (0.0f, 0.0f, 0.0f);
	// ad_ang_y = ad_theta; //assign theta to the yaw to simplify reasoning
	ad_ang.y = ad_theta;
	// makevectors(ad_ang);
	bi::makevectors (ad_ang);
	// return v_forward_y / v_forward_x;
	return G->v_forward.y / G->v_forward.x;
}

// ad/ad_mathlib.qc:532
float ad_mathlib_atan2 (float y, float x)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_atan2);
	glm::vec3 ad_ang;
	// ad_ang = '0 0 0';
	ad_ang = glm::vec3 (0.0f, 0.0f, 0.0f);
	// ad_ang_x = x;
	ad_ang.x = x;
	// ad_ang_y = y;
	ad_ang.y = y;
	// return vectoyaw(ad_ang);
	return bi::vectoyaw (ad_ang);
}

// ad/ad_mathlib.qc:580
glm::vec3 ad_mathlib_vectoangles (glm::vec3 ad_targvec)
{
	const FnFrame frame (fnum::ad_mathlib_vectoangles);
	glm::vec3 ad_ang;
	// ad_ang = '0 0 0';
	ad_ang = glm::vec3 (0.0f, 0.0f, 0.0f);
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
		ad_ang.y = qc::ad_mathlib_atan2 (ad_targvec.y, ad_targvec.x);
		// if (ad_ang_y < 0) ad_ang_y = ad_ang_y + 360; // yaw += 360;
		if (ad_ang.y < 0.0f)
		{
			ad_ang.y = ad_ang.y + 360.0f;
		}
		// ad_ang_z = ad_mathlib_sqrt(ad_targvec_x * ad_targvec_x + ad_targvec_y * ad_targvec_y);
		ad_ang.z = qc::ad_mathlib_sqrt ((ad_targvec.x * ad_targvec.x) + (ad_targvec.y * ad_targvec.y));
		// ad_ang_x = ad_mathlib_atan2(ad_targvec_z, ad_ang_z);
		ad_ang.x = qc::ad_mathlib_atan2 (ad_targvec.z, ad_ang.z);
		// if (ad_ang_x < 0) ad_ang_x = ad_ang_x + 360; // pitch += 360;
		if (ad_ang.x < 0.0f)
		{
			ad_ang.x = ad_ang.x + 360.0f;
		}
		// ad_ang_z = 0;
	}
	ad_ang.z = 0.0f;
	// return ad_ang;
	return ad_ang;
}

// ad/ad_mathlib.qc:617
void ad_mathlib_makevectors (glm::vec3 ad_targang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mathlib_makevectors);
	float ad_sr, ad_sp, ad_sy, ad_cr, ad_cp, ad_cy;
	// ad_sp = ad_mathlib_sin(ad_targang_x);
	ad_sp = qc::ad_mathlib_sin (ad_targang.x);
	// ad_cp = ad_mathlib_cos(ad_targang_x);
	ad_cp = qc::ad_mathlib_cos (ad_targang.x);
	// ad_sy = ad_mathlib_sin(ad_targang_y);
	ad_sy = qc::ad_mathlib_sin (ad_targang.y);
	// ad_cy = ad_mathlib_cos(ad_targang_y);
	ad_cy = qc::ad_mathlib_cos (ad_targang.y);
	// ad_sr = ad_mathlib_sin(ad_targang_z);
	ad_sr = qc::ad_mathlib_sin (ad_targang.z);
	// ad_cr = ad_mathlib_cos(ad_targang_z);
	ad_cr = qc::ad_mathlib_cos (ad_targang.z);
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
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_crandom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_crandom ();
}
void ad_mathlib_bitvalue ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_bitvalue (F (OFS_PARM0), F (OFS_PARM1));
}
void ad_mathlib_sqrt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_sqrt (F (OFS_PARM0));
}
void ad_mathlib_sin ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_sin (F (OFS_PARM0));
}
void ad_mathlib_cos ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_cos (F (OFS_PARM0));
}
void ad_mathlib_fast_pow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_fast_pow (F (OFS_PARM0), F (OFS_PARM1));
}
void ad_mathlib_pow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_pow (F (OFS_PARM0), F (OFS_PARM1));
}
void ad_mathlib_bitshift ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_bitshift (F (OFS_PARM0), F (OFS_PARM1));
}
void ad_mathlib_powbit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_powbit (F (OFS_PARM0), F (OFS_PARM1));
}
void ad_mathlib_divisible ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_divisible (F (OFS_PARM0), F (OFS_PARM1));
}
void ad_mathlib_truncate ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_truncate (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void ad_mod ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mod (F (OFS_PARM0), F (OFS_PARM1));
}
void ad_anglemod ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_anglemod (F (OFS_PARM0));
}
void ad_vectormod ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_vectormod (QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void ad_angcomp ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_angcomp (F (OFS_PARM0), F (OFS_PARM1));
}
void ad_mathlib_min ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_min (F (OFS_PARM0), F (OFS_PARM1));
}
void ad_mathlib_min3 ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_min3 (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void ad_mathlib_min4 ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_min4 (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void ad_mathlib_min5 ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_min5 (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
}
void ad_mathlib_min6 ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_min6 (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5));
}
void ad_mathlib_min7 ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_min7 (F (OFS_PARM0),
	                                      F (OFS_PARM1),
	                                      F (OFS_PARM2),
	                                      F (OFS_PARM3),
	                                      F (OFS_PARM4),
	                                      F (OFS_PARM5),
	                                      F (OFS_PARM6));
}
void ad_mathlib_min8 ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_min8 (F (OFS_PARM0),
	                                      F (OFS_PARM1),
	                                      F (OFS_PARM2),
	                                      F (OFS_PARM3),
	                                      F (OFS_PARM4),
	                                      F (OFS_PARM5),
	                                      F (OFS_PARM6),
	                                      F (OFS_PARM7));
}
void ad_mathlib_max ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_max (F (OFS_PARM0), F (OFS_PARM1));
}
void ad_mathlib_max3 ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_max3 (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void ad_mathlib_max4 ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_max4 (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void ad_mathlib_max5 ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_max5 (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
}
void ad_mathlib_max6 ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_max6 (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5));
}
void ad_mathlib_max7 ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_max7 (F (OFS_PARM0),
	                                      F (OFS_PARM1),
	                                      F (OFS_PARM2),
	                                      F (OFS_PARM3),
	                                      F (OFS_PARM4),
	                                      F (OFS_PARM5),
	                                      F (OFS_PARM6));
}
void ad_mathlib_max8 ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_max8 (F (OFS_PARM0),
	                                      F (OFS_PARM1),
	                                      F (OFS_PARM2),
	                                      F (OFS_PARM3),
	                                      F (OFS_PARM4),
	                                      F (OFS_PARM5),
	                                      F (OFS_PARM6),
	                                      F (OFS_PARM7));
}
void ad_mathlib_bound ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_bound (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void ad_mathlib_randomvec ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_mathlib_randomvec ();
	QSETV (OFS_RETURN, r);
}
void ad_rad2deg ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_rad2deg (F (OFS_PARM0));
}
void ad_deg2rad ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_deg2rad (F (OFS_PARM0));
}
void ad_mathlib_vectorotateY ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_mathlib_vectorotateY (QV (OFS_PARM0), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void ad_mathlib_vectorotateZ ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_mathlib_vectorotateZ (QV (OFS_PARM0), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void ad_mathlib_tan ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_tan (F (OFS_PARM0));
}
void ad_mathlib_atan2 ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_mathlib_atan2 (F (OFS_PARM0), F (OFS_PARM1));
}
void ad_mathlib_vectoangles ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_mathlib_vectoangles (QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void ad_mathlib_makevectors ()
{
	float* const qg = qcvm->globals;
	qc::ad_mathlib_makevectors (QV (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct
