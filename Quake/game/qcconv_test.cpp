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
	return x;
}

// qcconv_test.qc:16
float qcconv_bench_empty (float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::qcconv_bench_empty);
	float i = 0.0f;
	float x = 1.0f;
	while (frame.turn () && (i < n))
	{
		x = x + 1.0f;
		i = i + 1.0f;
	}
	G->qcconv_bench_sink = x;
	return x;
}

// qcconv_test.qc:28
float qcconv_bench_builtin (float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::qcconv_bench_builtin);
	float i = 0.0f;
	float x = 1.0f;
	while (frame.turn () && (i < n))
	{
		x = qbi::fabs (x) + 1.0f;
		i = i + 1.0f;
	}
	G->qcconv_bench_sink = x;
	return x;
}

// qcconv_test.qc:40
float qcconv_bench_vbuiltin (float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::qcconv_bench_vbuiltin);
	float i = 0.0f;
	float x = 1.0f;
	glm::vec3 v = glm::vec3 (1.0f, 2.0f, 3.0f);
	while (frame.turn () && (i < n))
	{
		x = qbi::vlen (v) + 1.0f;
		i = i + 1.0f;
	}
	G->qcconv_bench_sink = x;
	return x;
}

// qcconv_test.qc:53
float qcconv_bench_qccall (float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::qcconv_bench_qccall);
	float i = 0.0f;
	float x = 1.0f;
	while (frame.turn () && (i < n))
	{
		x = qc::qcconv_bench_id (x) + 1.0f;
		i = i + 1.0f;
	}
	G->qcconv_bench_sink = x;
	return x;
}

// qcconv_test.qc:65
float qcconv_bench_field (float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::qcconv_bench_field);
	float i = 0.0f;
	float x = 1.0f;
	while (frame.turn () && (i < n))
	{
		x = E (G->world)->frags + 1.0f;
		i = i + 1.0f;
	}
	G->qcconv_bench_sink = x;
	return x;
}

// qcconv_test.qc:83
float qcconv_bench_add2 (float a, float b)
{
	const FnFrame frame (fnum::qcconv_bench_add2);
	return a + b;
}

// qcconv_test.qc:88
float qcconv_bench_add3 (float a, float b, float c)
{
	const FnFrame frame (fnum::qcconv_bench_add3);
	if ((a > b) && (b > c))
	{
		return a;
	}
	return (a + b) + c;
}

// qcconv_test.qc:95
float qcconv_fuse_check (float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::qcconv_fuse_check);
	float i = 0.0f;
	float h = 7.0f;
	glm::vec3 v = glm::vec3 (0.0f, 0.0f, 0.0f);
	if (!G->qcconv_bench_ent)
	{
		G->qcconv_bench_ent = Ent (bi::spawn ().ofs ());
	}
	int e = G->qcconv_bench_ent.ofs ();
	Ent (e).set (&qfields::netname, qstr::abc);
	while (frame.turn () && (i < n))
	{
		float x = i * 0.5f;
		float y = n - i;
		Ent (e).set (&qfields::frags, x);
		Ent (e).set (&qfields::oldorigin, v);
		v = E (e)->oldorigin + glm::vec3 (1.0f, 0.0f, 0.0f);
		if ((x > 3.0f) && (y < 40.0f))
		{
			h = h + 1.0f;
		}
		if ((x == 2.0f) || (y == 5.0f) || (x == y))
		{
			h = h * 2.0f;
		}
		if ((x != y) && !(h > 1000.0f))
		{
			h = h + 3.0f;
		}
		if (x <= y)
		{
			h = h - 1.0f;
		}
		if ((x >= y) || (i == 3.0f))
		{
			h = h + 5.0f;
		}
		if (E (e)->frags != x)
		{
			h = h + 100.0f;
		}
		if ((E (e)->frags == x) && (e != G->world.ofs ()))
		{
			h = h + 2.0f;
		}
		if (QCPP_SEQ (E (e)->netname, qstr::abc))
		{
			h = h + 1.0f;
		}
		if (!QI (E (e)->frags))
		{
			h = h + 9.0f;
		}
		if ((E (e)->frags < 4.0f) || (E (e)->frags > 90.0f))
		{
			h = h + 4.0f;
		}
		if (E (e)->frags <= 10.0f)
		{
			h = h + 6.0f;
		}
		h = qc::qcconv_bench_add2 (h, x);
		h = qc::qcconv_bench_add3 (h, y, x);
		h = qbi::fabs (h);
		if (h > 100000.0f)
		{
			h = h - 99999.0f;
		}
		i = i + 1.0f;
	}
	return h + qbi::vlen (v);
}

// qcconv_test.qc:144
void qcconv_bench_keep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::qcconv_bench_keep);
	int f = game::Fn (fnum::qcconv_bench_empty).num ();
	f = game::Fn (fnum::qcconv_bench_builtin).num ();
	f = game::Fn (fnum::qcconv_bench_vbuiltin).num ();
	f = game::Fn (fnum::qcconv_bench_qccall).num ();
	f = game::Fn (fnum::qcconv_bench_field).num ();
	f = game::Fn (fnum::qcconv_fuse_check).num ();
	G->qcconv_bench_sink = f != E (G->world)->think.num ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
