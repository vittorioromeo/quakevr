// qcconv_test.cpp -- the game code of QuakeC's qcconv_test.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int netname = 74;
constexpr int frags = 49;
constexpr int oldorigin = 13;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
} // namespace qb
} // namespace

namespace qc
{

// qcconv_test.qc:11
float qcconv_bench_id (float x)
{
	QCPP_ENTERF(1521, 1);
	// return x;
	return QRET(x);
}

// qcconv_test.qc:16
float qcconv_bench_empty (float n)
{
	QCPP_ENTERF(1522, 2);
	float i, x;
	// local float i = 0, x = 1;
	i = 0.0f;
	x = 1.0f;
	// while(i < n)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < n)) break;
		// x = x + 1;
		x = x + 1.0f;
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// qcconv_bench_sink = x;
	G->qcconv_bench_sink = x;
	// return x;
	return QRET(x);
}

// qcconv_test.qc:28
float qcconv_bench_builtin (float n)
{
	QCPP_ENTERF(1523, 2);
	float i, x;
	// local float i = 0, x = 1;
	i = 0.0f;
	x = 1.0f;
	// while(i < n)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < n)) break;
		// x = fabs(x) + 1;
		x = qbi::fabs(x) + 1.0f;
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// qcconv_bench_sink = x;
	G->qcconv_bench_sink = x;
	// return x;
	return QRET(x);
}

// qcconv_test.qc:40
float qcconv_bench_vbuiltin (float n)
{
	QCPP_ENTERF(1524, 3);
	float i, x;
	glm::vec3 v;
	// local float i = 0, x = 1;
	i = 0.0f;
	x = 1.0f;
	// local vector v = '1 2 3';
	v = glm::vec3(1.0f, 2.0f, 3.0f);
	// while(i < n)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < n)) break;
		// x = vlen(v) + 1;
		x = qbi::vlen(v) + 1.0f;
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// qcconv_bench_sink = x;
	G->qcconv_bench_sink = x;
	// return x;
	return QRET(x);
}

// qcconv_test.qc:53
float qcconv_bench_qccall (float n)
{
	QCPP_ENTERF(1525, 2);
	float i, x;
	// local float i = 0, x = 1;
	i = 0.0f;
	x = 1.0f;
	// while(i < n)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < n)) break;
		// x = qcconv_bench_id(x) + 1;
		x = qc::qcconv_bench_id(x) + 1.0f;
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// qcconv_bench_sink = x;
	G->qcconv_bench_sink = x;
	// return x;
	return QRET(x);
}

// qcconv_test.qc:65
float qcconv_bench_field (float n)
{
	QCPP_ENTERF(1526, 2);
	float i, x;
	// local float i = 0, x = 1;
	i = 0.0f;
	x = 1.0f;
	// while(i < n)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < n)) break;
		// x = world.frags + 1;
		x = E(G->world)->frags + 1.0f;
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// qcconv_bench_sink = x;
	G->qcconv_bench_sink = x;
	// return x;
	return QRET(x);
}

// qcconv_test.qc:83
float qcconv_bench_add2 (float a, float b)
{
	QCPP_ENTERF(1527, 2);
	// return a + b;
	return QRET(a + b);
}

// qcconv_test.qc:88
float qcconv_bench_add3 (float a, float b, float c)
{
	QCPP_ENTERF(1528, 4);
	// if(a > b && b > c)
	if ((a > b) && (b > c))
	{
		// return a;
		return QRET(a);
	}
	// return a + b + c;
	return QRET((a + b) + c);
}

// qcconv_test.qc:95
float qcconv_fuse_check (float n)
{
	QCPP_ENTERF(1529, 4);
	float i, h, x, y, t1;
	int e, t0;
	glm::vec3 v;
	// local float i = 0, h = 7, x, y;
	i = 0.0f;
	h = 7.0f;
	// local vector v = '0 0 0';
	v = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(!qcconv_bench_ent)
	if (!G->qcconv_bench_ent)
	{
		// qcconv_bench_ent = spawn();
		G->qcconv_bench_ent = QBUILTINI(qb::spawn);
	}
	// e = qcconv_bench_ent;
	e = G->qcconv_bench_ent;
	// e.netname = "abc";
	QSETI(e, fld::netname, 139063, QSTR(55047, "abc"));
	// while(i < n)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < n)) break;
		// x = i * 0.5;
		x = i * 0.5f;
		// y = n - i;
		y = n - i;
		// e.frags = x;
		QSETF(e, fld::frags, 139069, x);
		// e.oldorigin = v;
		QSETV3(e, fld::oldorigin, 139071, v);
		// v = e.oldorigin + '1 0 0';
		v = E(e)->oldorigin + glm::vec3(1.0f, 0.0f, 0.0f);
		// if(x > 3 && y < 40)
		if ((x > 3.0f) && (y < 40.0f))
		{
			// h = h + 1;
			h = h + 1.0f;
		}
		// if(x == 2 || y == 5 || x == y)
		t0 = QI((x == 2.0f) || (y == 5.0f));
		t1 = x == y;
		if (QF(t0) || t1)
		{
			// h = h * 2;
			h = h * 2.0f;
		}
		// if(x != y && !(h > 1000))
		t0 = QI(x != y);
		if (t0)
		{
			t1 = !(h > 1000.0f);
		}
		if (QF(t0) && t1)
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
		if (E(e)->frags != x)
		{
			// h = h + 100;
			h = h + 100.0f;
		}
		// if(e.frags == x && e != world)
		t1 = e != G->world;
		if ((E(e)->frags == x) && t1)
		{
			// h = h + 2;
			h = h + 2.0f;
		}
		// if(e.netname == "abc")
		if (QCPP_SEQ(E(e)->netname, QSTR(55047, "abc")))
		{
			// h = h + 1;
			h = h + 1.0f;
		}
		// if(!e.frags)
		if (!QI(E(e)->frags))
		{
			// h = h + 9;
			h = h + 9.0f;
		}
		// if(e.frags < 4 || e.frags > 90)
		t0 = QI(E(e)->frags < 4.0f);
		if (!t0)
		{
			t1 = E(e)->frags > 90.0f;
		}
		if (QF(t0) || t1)
		{
			// h = h + 4;
			h = h + 4.0f;
		}
		// if(e.frags <= 10)
		if (E(e)->frags <= 10.0f)
		{
			// h = h + 6;
			h = h + 6.0f;
		}
		// h = qcconv_bench_add2(h, x);
		h = qc::qcconv_bench_add2(h, x);
		// h = qcconv_bench_add3(h, y, x);
		h = qc::qcconv_bench_add3(h, y, x);
		// h = fabs(h);
		h = qbi::fabs(h);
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
	t0 = QI(h + qbi::vlen(v));
	return QRET(QF(t0));
}

// qcconv_test.qc:144
void qcconv_bench_keep ()
{
	QCPP_ENTERF(1530, 9);
	int f;
	// f = qcconv_bench_empty;
	f = G->qcconv_bench_empty;
	// f = qcconv_bench_builtin;
	f = G->qcconv_bench_builtin;
	// f = qcconv_bench_vbuiltin;
	f = G->qcconv_bench_vbuiltin;
	// f = qcconv_bench_qccall;
	f = G->qcconv_bench_qccall;
	// f = qcconv_bench_field;
	f = G->qcconv_bench_field;
	// f = qcconv_fuse_check;
	f = G->qcconv_fuse_check;
	// qcconv_bench_sink = (f != world.think);
	G->qcconv_bench_sink = f != E(G->world)->think;
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void qcconv_bench_id ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::qcconv_bench_id (F(OFS_PARM0));
}
void qcconv_bench_empty ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::qcconv_bench_empty (F(OFS_PARM0));
}
void qcconv_bench_builtin ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::qcconv_bench_builtin (F(OFS_PARM0));
}
void qcconv_bench_vbuiltin ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::qcconv_bench_vbuiltin (F(OFS_PARM0));
}
void qcconv_bench_qccall ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::qcconv_bench_qccall (F(OFS_PARM0));
}
void qcconv_bench_field ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::qcconv_bench_field (F(OFS_PARM0));
}
void qcconv_bench_add2 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::qcconv_bench_add2 (F(OFS_PARM0), F(OFS_PARM1));
}
void qcconv_bench_add3 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::qcconv_bench_add3 (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void qcconv_fuse_check ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::qcconv_fuse_check (F(OFS_PARM0));
}
void qcconv_bench_keep ()
{
	float *const qg = qcvm->globals;
	qc::qcconv_bench_keep ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
