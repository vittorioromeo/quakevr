// qcconv_test.cpp -- the game code of QuakeC's qcconv_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/base.h"
#include "gview/qcconv_test.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int qcconv_bench_id = 1521;
constexpr int qcconv_bench_empty = 1522;
constexpr int qcconv_bench_builtin = 1523;
constexpr int qcconv_bench_vbuiltin = 1524;
constexpr int qcconv_bench_qccall = 1525;
constexpr int qcconv_bench_field = 1526;
constexpr int qcconv_bench_add2 = 1527;
constexpr int qcconv_bench_add3 = 1528;
constexpr int qcconv_fuse_check = 1529;
constexpr int qcconv_bench_keep = 1530;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm abc {55054}; // "abc"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// qcconv_test.qc:11
float qcconv_bench_id (float x)
{
	const FnFrame frame (fnum::qcconv_bench_id);
	// return x;
	return x;
}

// qcconv_test.qc:16
float qcconv_bench_empty (float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::qcconv_bench_empty);
	float i, x;
	// local float i = 0, x = 1;
	i = 0.0f;
	x = 1.0f;
	// while(i < n)
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// x = x + 1;
		x = x + 1.0f;
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// qcconv_bench_sink = x;
	G->qcconv_bench_sink = x;
	// return x;
	return x;
}

// qcconv_test.qc:28
float qcconv_bench_builtin (float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::qcconv_bench_builtin);
	float i, x;
	// local float i = 0, x = 1;
	i = 0.0f;
	x = 1.0f;
	// while(i < n)
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// x = fabs(x) + 1;
		x = qbi::fabs (x) + 1.0f;
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// qcconv_bench_sink = x;
	G->qcconv_bench_sink = x;
	// return x;
	return x;
}

// qcconv_test.qc:40
float qcconv_bench_vbuiltin (float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::qcconv_bench_vbuiltin);
	float i, x;
	glm::vec3 v;
	// local float i = 0, x = 1;
	i = 0.0f;
	x = 1.0f;
	// local vector v = '1 2 3';
	v = glm::vec3 (1.0f, 2.0f, 3.0f);
	// while(i < n)
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// x = vlen(v) + 1;
		x = qbi::vlen (v) + 1.0f;
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// qcconv_bench_sink = x;
	G->qcconv_bench_sink = x;
	// return x;
	return x;
}

// qcconv_test.qc:53
float qcconv_bench_qccall (float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::qcconv_bench_qccall);
	float i, x;
	// local float i = 0, x = 1;
	i = 0.0f;
	x = 1.0f;
	// while(i < n)
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// x = qcconv_bench_id(x) + 1;
		x = qc::qcconv_bench_id (x) + 1.0f;
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// qcconv_bench_sink = x;
	G->qcconv_bench_sink = x;
	// return x;
	return x;
}

// qcconv_test.qc:65
float qcconv_bench_field (float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::qcconv_bench_field);
	float i, x;
	// local float i = 0, x = 1;
	i = 0.0f;
	x = 1.0f;
	// while(i < n)
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// x = world.frags + 1;
		x = E (G->world)->frags + 1.0f;
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// qcconv_bench_sink = x;
	G->qcconv_bench_sink = x;
	// return x;
	return x;
}

// qcconv_test.qc:83
float qcconv_bench_add2 (float a, float b)
{
	const FnFrame frame (fnum::qcconv_bench_add2);
	// return a + b;
	return a + b;
}

// qcconv_test.qc:88
float qcconv_bench_add3 (float a, float b, float c)
{
	const FnFrame frame (fnum::qcconv_bench_add3);
	// if(a > b && b > c)
	if ((a > b) && (b > c))
	{
		// return a;
		return a;
	}
	// return a + b + c;
	return (a + b) + c;
}

// qcconv_test.qc:95
float qcconv_fuse_check (float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::qcconv_fuse_check);
	float i, h, x, y, t1;
	int e, t0;
	glm::vec3 v;
	// local float i = 0, h = 7, x, y;
	i = 0.0f;
	h = 7.0f;
	// local vector v = '0 0 0';
	v = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(!qcconv_bench_ent)
	if (!G->qcconv_bench_ent)
	{
		// qcconv_bench_ent = spawn();
		G->qcconv_bench_ent = Ent (bi::spawn ().ofs ());
	}
	// e = qcconv_bench_ent;
	e = G->qcconv_bench_ent.ofs ();
	// e.netname = "abc";
	Ent (e).set (&qfields::netname, qstr::abc);
	// while(i < n)
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// x = i * 0.5;
		x = i * 0.5f;
		// y = n - i;
		y = n - i;
		// e.frags = x;
		Ent (e).set (&qfields::frags, x);
		// e.oldorigin = v;
		Ent (e).set (&qfields::oldorigin, v);
		// v = e.oldorigin + '1 0 0';
		v = E (e)->oldorigin + glm::vec3 (1.0f, 0.0f, 0.0f);
		// if(x > 3 && y < 40)
		if ((x > 3.0f) && (y < 40.0f))
		{
			// h = h + 1;
			h = h + 1.0f;
		}
		// if(x == 2 || y == 5 || x == y)
		t0 = QI ((x == 2.0f) || (y == 5.0f));
		t1 = x == y;
		if (QF (t0) || t1)
		{
			// h = h * 2;
			h = h * 2.0f;
		}
		// if(x != y && !(h > 1000))
		t0 = QI (x != y);
		if (t0)
		{
			t1 = !(h > 1000.0f);
		}
		if (QF (t0) && t1)
		{
			// h = h + 3;
			h = h + 3.0f;
		}
		// if(x <= y)
		if (x <= y)
		{
			// h = h - 1;
			h = h - 1.0f;
		}
		// if(x >= y || i == 3)
		if ((x >= y) || (i == 3.0f))
		{
			// h = h + 5;
			h = h + 5.0f;
		}
		// if(e.frags != x)
		if (E (e)->frags != x)
		{
			// h = h + 100;
			h = h + 100.0f;
		}
		// if(e.frags == x && e != world)
		t1 = e != G->world.ofs ();
		if ((E (e)->frags == x) && t1)
		{
			// h = h + 2;
			h = h + 2.0f;
		}
		// if(e.netname == "abc")
		if (QCPP_SEQ (E (e)->netname, qstr::abc))
		{
			// h = h + 1;
			h = h + 1.0f;
		}
		// if(!e.frags)
		if (!QI (E (e)->frags))
		{
			// h = h + 9;
			h = h + 9.0f;
		}
		// if(e.frags < 4 || e.frags > 90)
		t0 = QI (E (e)->frags < 4.0f);
		if (!t0)
		{
			t1 = E (e)->frags > 90.0f;
		}
		if (QF (t0) || t1)
		{
			// h = h + 4;
			h = h + 4.0f;
		}
		// if(e.frags <= 10)
		if (E (e)->frags <= 10.0f)
		{
			// h = h + 6;
			h = h + 6.0f;
		}
		// h = qcconv_bench_add2(h, x);
		h = qc::qcconv_bench_add2 (h, x);
		// h = qcconv_bench_add3(h, y, x);
		h = qc::qcconv_bench_add3 (h, y, x);
		// h = fabs(h);
		h = qbi::fabs (h);
		// if(h > 100000)
		if (h > 100000.0f)
		{
			// h = h - 99999;
			h = h - 99999.0f;
		}
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// return h + vlen(v);
	t0 = QI (h + qbi::vlen (v));
	return QF (t0);
}

// qcconv_test.qc:144
void qcconv_bench_keep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::qcconv_bench_keep);
	int f;
	// f = qcconv_bench_empty;
	f = G->qcconv_bench_empty.num ();
	// f = qcconv_bench_builtin;
	f = G->qcconv_bench_builtin.num ();
	// f = qcconv_bench_vbuiltin;
	f = G->qcconv_bench_vbuiltin.num ();
	// f = qcconv_bench_qccall;
	f = G->qcconv_bench_qccall.num ();
	// f = qcconv_bench_field;
	f = G->qcconv_bench_field.num ();
	// f = qcconv_fuse_check;
	f = G->qcconv_fuse_check.num ();
	// qcconv_bench_sink = (f != world.think);
	G->qcconv_bench_sink = f != E (G->world)->think.num ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void qcconv_bench_id ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::qcconv_bench_id (F (OFS_PARM0));
}
void qcconv_bench_empty ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::qcconv_bench_empty (F (OFS_PARM0));
}
void qcconv_bench_builtin ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::qcconv_bench_builtin (F (OFS_PARM0));
}
void qcconv_bench_vbuiltin ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::qcconv_bench_vbuiltin (F (OFS_PARM0));
}
void qcconv_bench_qccall ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::qcconv_bench_qccall (F (OFS_PARM0));
}
void qcconv_bench_field ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::qcconv_bench_field (F (OFS_PARM0));
}
void qcconv_bench_add2 ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::qcconv_bench_add2 (F (OFS_PARM0), F (OFS_PARM1));
}
void qcconv_bench_add3 ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::qcconv_bench_add3 (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void qcconv_fuse_check ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::qcconv_fuse_check (F (OFS_PARM0));
}
void qcconv_bench_keep ()
{
	float* const qg = qcvm->globals;
	qc::qcconv_bench_keep ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
