// vr_ragsmash_test.cpp -- the game code of QuakeC's vr_ragsmash_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_melee.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_ragsmash_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_rwg_sum_h = 39743;
constexpr int vr_rwg_sum_n = 39695;
constexpr int vr_rwg_sum_rag = 39703;
constexpr int vr_rwg_sum_wall = 39711;
constexpr int vr_rwg_sum_prop = 39719;
constexpr int vr_rwg_sum_most = 39727;
constexpr int vr_rwg_sum_kd = 39735;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
constexpr int error = 9;
constexpr int sprintf = 65;
constexpr int isragdoll = 149;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int find = 17;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int vectoyaw = 12;
constexpr int setorigin = 3;
constexpr int ragdollpoint = 179;
constexpr int remove = 14;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RST_Settled = 20865;
constexpr int VR_RST_FindWall = 20866;
constexpr int VR_RST_Fling = 20867;
constexpr int VR_RST_Finish = 20868;
constexpr int VR_RST_Begin = 20869;
constexpr int VR_RWG_Variant = 20870;
constexpr int VR_RWG_Var = 20871;
constexpr int VR_RWG_SetVariant = 20872;
constexpr int VR_RWG_Spawn = 20873;
constexpr int VR_RWG_Begin = 20874;
constexpr int VR_RWG_Finish = 20875;
constexpr int VR_RWG_Frame = 20876;
constexpr int VR_RagSmash_TestFrame = 20877;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_ragsmash_test.qc:134
void ArraySet_vr_rwg_sum_rag (float indexs___, float value___)
{
	QCPP_ENTERF(25059, 2);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_rwg_sum_rag[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_rwg_sum_rag[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_rwg_sum_rag[2] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_rwg_sum_rag[3] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_rwg_sum_rag[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_rwg_sum_rag[5] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_rwg_sum_rag[6] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_rwg_sum_rag[7] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_ragsmash_test.qc:134
void ArraySet_vr_rwg_sum_wall (float indexs___, float value___)
{
	QCPP_ENTERF(25060, 2);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_rwg_sum_wall[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_rwg_sum_wall[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_rwg_sum_wall[2] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_rwg_sum_wall[3] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_rwg_sum_wall[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_rwg_sum_wall[5] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_rwg_sum_wall[6] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_rwg_sum_wall[7] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_ragsmash_test.qc:134
void ArraySet_vr_rwg_sum_prop (float indexs___, float value___)
{
	QCPP_ENTERF(25061, 2);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_rwg_sum_prop[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_rwg_sum_prop[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_rwg_sum_prop[2] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_rwg_sum_prop[3] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_rwg_sum_prop[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_rwg_sum_prop[5] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_rwg_sum_prop[6] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_rwg_sum_prop[7] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_ragsmash_test.qc:134
void ArraySet_vr_rwg_sum_most (float indexs___, float value___)
{
	QCPP_ENTERF(25062, 2);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_rwg_sum_most[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_rwg_sum_most[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_rwg_sum_most[2] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_rwg_sum_most[3] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_rwg_sum_most[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_rwg_sum_most[5] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_rwg_sum_most[6] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_rwg_sum_most[7] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_ragsmash_test.qc:134
void ArraySet_vr_rwg_sum_kd (float indexs___, float value___)
{
	QCPP_ENTERF(25063, 2);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_rwg_sum_kd[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_rwg_sum_kd[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_rwg_sum_kd[2] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_rwg_sum_kd[3] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_rwg_sum_kd[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_rwg_sum_kd[5] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_rwg_sum_kd[6] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_rwg_sum_kd[7] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_ragsmash_test.qc:134
void ArraySet_vr_rwg_sum_h (float indexs___, float value___)
{
	QCPP_ENTERF(25064, 2);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_rwg_sum_h[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_rwg_sum_h[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_rwg_sum_h[2] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_rwg_sum_h[3] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_rwg_sum_h[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_rwg_sum_h[5] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_rwg_sum_h[6] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_rwg_sum_h[7] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_ragsmash_test.qc:133
void ArraySet_vr_rwg_sum_n (float indexs___, float value___)
{
	QCPP_ENTERF(25065, 2);
	// float vr_rwg_sum_n[8]; // trials a ragdoll a while
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_rwg_sum_n[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_rwg_sum_n[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_rwg_sum_n[2] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 4.0f)
				{
					G->vr_rwg_sum_n[3] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->vr_rwg_sum_n[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_rwg_sum_n[5] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 7.0f)
			{
				G->vr_rwg_sum_n[6] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 8.0f)
			{
				G->vr_rwg_sum_n[7] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_ragsmash_test.qc:134
void ArrayGet_vr_rwg_sum_h (float __indexg)
{
	QCPP_ENTERF(25066, 2);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_h); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_h + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_h + 2); return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_h + 3); return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_h + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_h + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_h + 6); return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_h + 7); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 8.0f));
	QCPP_RETURNG(g::vr_rwg_sum_h + 7); return;
}

// vr_ragsmash_test.qc:133
void ArrayGet_vr_rwg_sum_n (float __indexg)
{
	QCPP_ENTERF(25067, 2);
	// float vr_rwg_sum_n[8]; // trials a ragdoll a while
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_n); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_n + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_n + 2); return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_n + 3); return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_n + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_n + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_n + 6); return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_n + 7); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 8.0f));
	QCPP_RETURNG(g::vr_rwg_sum_n + 7); return;
}

// vr_ragsmash_test.qc:134
void ArrayGet_vr_rwg_sum_rag (float __indexg)
{
	QCPP_ENTERF(25068, 2);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_rag); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_rag + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_rag + 2); return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_rag + 3); return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_rag + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_rag + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_rag + 6); return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_rag + 7); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 8.0f));
	QCPP_RETURNG(g::vr_rwg_sum_rag + 7); return;
}

// vr_ragsmash_test.qc:134
void ArrayGet_vr_rwg_sum_wall (float __indexg)
{
	QCPP_ENTERF(25069, 2);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_wall); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_wall + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_wall + 2); return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_wall + 3); return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_wall + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_wall + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_wall + 6); return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_wall + 7); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 8.0f));
	QCPP_RETURNG(g::vr_rwg_sum_wall + 7); return;
}

// vr_ragsmash_test.qc:134
void ArrayGet_vr_rwg_sum_prop (float __indexg)
{
	QCPP_ENTERF(25070, 2);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_prop); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_prop + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_prop + 2); return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_prop + 3); return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_prop + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_prop + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_prop + 6); return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_prop + 7); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 8.0f));
	QCPP_RETURNG(g::vr_rwg_sum_prop + 7); return;
}

// vr_ragsmash_test.qc:134
void ArrayGet_vr_rwg_sum_most (float __indexg)
{
	QCPP_ENTERF(25071, 2);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_most); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_most + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_most + 2); return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_most + 3); return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_most + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_most + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_most + 6); return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_most + 7); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 8.0f));
	QCPP_RETURNG(g::vr_rwg_sum_most + 7); return;
}

// vr_ragsmash_test.qc:134
void ArrayGet_vr_rwg_sum_kd (float __indexg)
{
	QCPP_ENTERF(25072, 2);
	// float vr_rwg_sum_rag[8], vr_rwg_sum_wall[8], vr_rwg_sum_prop[8], vr_rwg_sum_most[8], vr_rwg_sum_kd[8], vr_rwg_sum_h[8];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_kd); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_kd + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_kd + 2); return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::vr_rwg_sum_kd + 3); return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_kd + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_kd + 5); return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_kd + 6); return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG(g::vr_rwg_sum_kd + 7); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 8.0f));
	QCPP_RETURNG(g::vr_rwg_sum_kd + 7); return;
}


// vr_ragsmash_test.qc:28
float VR_RST_Settled ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RST_Settled, 6);
	float moved, ternary, t0;
	glm::vec3 at;
	// vector at = (vr_rst_g.absmin + vr_rst_g.absmax) * 0.5;
	at = (E(G->vr_rst_g)->absmin + E(G->vr_rst_g)->absmax) * 0.5f;
	// float moved = vlen(at - vr_rst_last);
	moved = qbi::vlen(at - G->vr_rst_last);
	// vr_rst_last = at;
	G->vr_rst_last = at;
	// vr_rst_still = moved < 0.6 ? vr_rst_still + 1 : 0; // (a corpse's twitches: its box a few tenths a frame)
	if (moved < 0.600000024f)
	{
		ternary = G->vr_rst_still + 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_rst_still = ternary;
	// return isragdoll(vr_rst_g) && vr_rst_still >= 36;
	t0 = QBUILTINF(qb::isragdoll, G->vr_rst_g);
	return t0 && (G->vr_rst_still >= 36.0f);
}

// vr_ragsmash_test.qc:39
float VR_RST_FindWall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RST_FindWall, 6);
	float near_, k, ternary;
	glm::vec3 from;
	// vector from = (vr_rst_g.absmin + vr_rst_g.absmax) * 0.5;
	from = (E(G->vr_rst_g)->absmin + E(G->vr_rst_g)->absmax) * 0.5f;
	// float near = 2;
	near_ = 2.0f;
	// for(float k = 0; k < 8; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < 8.0f)) break;
		// makevectors('0 1 0' * k * 45);
		QBUILTIN(qb::makevectors, (glm::vec3(0.0f, 1.0f, 0.0f) * k) * 45.0f);
		// traceline(from, from + v_forward * 256, TRUE, vr_rst_g);
		QBUILTIN(qb::traceline, from, from + (G->v_forward * 256.0f), G->TRUE_, G->vr_rst_g);
		// if(trace_fraction < near && fabs(trace_plane_normal_z) < 0.3)
		if (G->trace_fraction < near_ && qbi::fabs(G->trace_plane_normal.z) < 0.300000012f)
		{
			// near = trace_fraction;
			near_ = G->trace_fraction;
			// vr_rst_way = v_forward;
			G->vr_rst_way = G->v_forward;
			// vr_rst_wall = trace_endpos;
			G->vr_rst_wall = G->trace_endpos;
			// vr_rst_wn = trace_plane_normal;
			G->vr_rst_wn = G->trace_plane_normal;
		}
		// }
		k = k + 1.0f;
	}
	// return near > 1 ? 1000 : near * 256;
	if (near_ > 1.0f)
	{
		ternary = 1000.0f;
		return ternary;
	}
	ternary = near_ * 256.0f;
	return ternary;
}

// vr_ragsmash_test.qc:59
void VR_RST_Fling (float xSpeed, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RST_Fling, 1);
	float u;
	// float u = VRMetersToUnits();
	u = qc::VRMetersToUnits();
	// vr_rst_g.velocity = vr_rst_way * xSpeed * u + '0 0 1' * xUp * u;
	Ent (G->vr_rst_g).set (&qfields::velocity, ((G->vr_rst_way * xSpeed) * u) + ((glm::vec3(0.0f, 0.0f, 1.0f) * xUp) * u));
	// vr_rst_g.vr_rag_letgo = VR_Player();
	QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	Ent (G->vr_rst_g).set (&qfields::vr_rag_letgo, Ent (I(OFS_RETURN)));
	// vr_rst_g.vr_rag_letgo_hand = 0;
	Ent (G->vr_rst_g).set (&qfields::vr_rag_letgo_hand, 0.0f);
	// vr_rst_g.vr_rag_letgo_time = time;
	Ent (G->vr_rst_g).set (&qfields::vr_rag_letgo_time, G->time);
	// vr_rst_s0 = vr_rsmash_sounds;
	G->vr_rst_s0 = G->vr_rsmash_sounds;
	// vr_rst_b0 = vr_rsmash_bloods;
	G->vr_rst_b0 = G->vr_rsmash_bloods;
	// vr_rst_k0 = vr_rsmash_strikes;
	G->vr_rst_k0 = G->vr_rsmash_strikes;
	// vr_rsmash_fastest = 0;
	G->vr_rsmash_fastest = 0.0f;
	// vr_rst_first = -1;
	G->vr_rst_first = -1.0f;
	// vr_rst_still = 0;
	G->vr_rst_still = 0.0f;
	// vr_rst_frames = 0;
	G->vr_rst_frames = 0.0f;
	// (vr_rst_g.absmin + vr_rst_g.absmax) * 0.5));
	qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(72622, "ragsmash: flung at the wall at %g m/s (and %g up) from %v\n"), xSpeed, xUp, (E(G->vr_rst_g)->absmin + E(G->vr_rst_g)->absmax) * 0.5f)));
	// };
}

// vr_ragsmash_test.qc:77
void VR_RST_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RST_Finish, 2);
	// cvar_set("vr_knockdown_debug", ftos(vr_rst_old_debug));
	F(OFS_PARM0) = G->vr_rst_old_debug;
	QCPP_BUILTIN(706234, 1, 23); // ftos
	I(OFS_PARM0) = QSTR(52568, "vr_knockdown_debug");
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_BUILTIN(706237, 2, 49); // cvar_set
	// vr_rimp_test = 0;
	G->vr_rimp_test = 0.0f;
	// vr_rst_state = 0;
	G->vr_rst_state = 0.0f;
	// VR_Test_Verdict();
	QCPP_CALL(706240, 0, qct::VR_Test_Verdict);
	// };
}

// vr_ragsmash_test.qc:85
void VR_RST_Begin (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RST_Begin, 2);
	glm::vec3 fw, v0;
	// VR_Test_Begin("ragsmash");
	qc::VR_Test_Begin(QSTR(72623, "ragsmash"));
	// vr_rst_old_debug = cvar_hget(cvarh_vr_knockdown_debug);
	G->vr_rst_old_debug = qbi::cvar_hget(G->cvarh_vr_knockdown_debug);
	// cvar_set("vr_knockdown_debug", ftos(max(1, vr_rst_old_debug))); // (2: the engine's every strike too)
	QBUILTIN(qb::ftos, qbi::max_(1.0f, G->vr_rst_old_debug));
	QBUILTIN(qb::cvar_set, QSTR(52568, "vr_knockdown_debug"), F(OFS_RETURN));
	// vr_rimp_test = 1;
	G->vr_rimp_test = 1.0f;
	// makevectors(p.angles);
	QBUILTIN(qb::makevectors, E(p)->angles);
	// vector fw = v_forward;
	fw = G->v_forward;
	// fw_z = 0;
	fw.z = 0.0f;
	// fw = normalize(fw);
	fw = qbi::normalize(fw);
	// vr_rst_g = VR_Test_Spawn(p, 0, p.origin + fw * 128, vectoyaw(fw * -1));
	v0 = E(p)->origin + (fw * 128.0f);
	QBUILTIN(qb::vectoyaw, fw * -1.0f);
	G->vr_rst_g = Ent (qc::VR_Test_Spawn(p, 0.0f, v0, F(OFS_RETURN)));
	// if(vr_rst_g == world)
	if (G->vr_rst_g == G->world)
	{
		// VR_Test_Check(FALSE, "a grunt spawned");
		qc::VR_Test_Check(G->cVR_OffHand, QSTR(60785, "a grunt spawned"));
		// VR_RST_Finish();
		qc::VR_RST_Finish();
		// return;
		return;
	}
	// vr_rst_state = 1;
	G->vr_rst_state = 1.0f;
	// vr_rst_frames = 0;
	G->vr_rst_frames = 0.0f;
	// vr_rst_still = 0;
	G->vr_rst_still = 0.0f;
	// };
}

// vr_ragsmash_test.qc:141
int VR_RWG_Variant (float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RWG_Variant, 2);
	int ternary, ternary_77501, ternary_77502;
	// return v == 0 ? "all on" : v == 1 ? "active ragdoll off" : v == 2 ? "wiggle off" : "all on, open floor";
	if (v == 0.0f)
	{
		ternary = QSTR(72624, "all on");
		return ternary;
	}
	if (v == 1.0f)
	{
		ternary_77501 = QSTR(72625, "active ragdoll off");
	}
	else
	{
		if (v == 2.0f)
		{
			ternary_77502 = QSTR(72626, "wiggle off");
		}
		else
		{
			ternary_77502 = QSTR(72627, "all on, open floor");
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_ragsmash_test.qc:144
float VR_RWG_Var ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RWG_Var, 2);
	float t0, t1;
	// float() VR_RWG_Var = { return floor(vr_rwg_trial / 3) - 4 * floor(vr_rwg_trial / 12); };
	t0 = qbi::floor(G->vr_rwg_trial / 3.0f);
	t1 = 4.0f * qbi::floor(G->vr_rwg_trial / 12.0f);
	return t0 - t1;
}

// vr_ragsmash_test.qc:147
void VR_RWG_SetVariant (float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RWG_SetVariant, 2);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	// cvar_set("vr_ragdoll_active", ftos(v == 1 ? 0 : vr_rwg_keep_active));
	if (v == 1.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = G->vr_rwg_keep_active;
	}
	QBUILTIN(qb::ftos, ternary);
	QBUILTIN(qb::cvar_set, QSTR(52843, "vr_ragdoll_active"), F(OFS_RETURN));
	// cvar_set("vr_ragdoll_active_stagger", ftos(v == 1 ? 0 : vr_rwg_keep_stagger));
	if (v == 1.0f)
	{
		ternary_77501 = 0.0f;
	}
	else
	{
		ternary_77501 = G->vr_rwg_keep_stagger;
	}
	QBUILTIN(qb::ftos, ternary_77501);
	QBUILTIN(qb::cvar_set, QSTR(52848, "vr_ragdoll_active_stagger"), F(OFS_RETURN));
	// cvar_set("vr_ragdoll_active_getup", ftos(v == 1 ? 0 : vr_rwg_keep_getup));
	if (v == 1.0f)
	{
		ternary_77502 = 0.0f;
	}
	else
	{
		ternary_77502 = G->vr_rwg_keep_getup;
	}
	QBUILTIN(qb::ftos, ternary_77502);
	QBUILTIN(qb::cvar_set, QSTR(52846, "vr_ragdoll_active_getup"), F(OFS_RETURN));
	// cvar_set("vr_ragdoll_active_env", ftos(v == 1 ? 0 : vr_rwg_keep_env));
	if (v == 1.0f)
	{
		ternary_77503 = 0.0f;
	}
	else
	{
		ternary_77503 = G->vr_rwg_keep_env;
	}
	QBUILTIN(qb::ftos, ternary_77503);
	QBUILTIN(qb::cvar_set, QSTR(52845, "vr_ragdoll_active_env"), F(OFS_RETURN));
	// cvar_set("vr_knockdown_wiggle", ftos(v == 2 ? 0 : vr_rwg_keep_wiggle));
	if (v == 2.0f)
	{
		ternary_77504 = 0.0f;
	}
	else
	{
		ternary_77504 = G->vr_rwg_keep_wiggle;
	}
	QBUILTIN(qb::ftos, ternary_77504);
	QBUILTIN(qb::cvar_set, QSTR(52603, "vr_knockdown_wiggle"), F(OFS_RETURN));
	// };
}

// vr_ragsmash_test.qc:156
void VR_RWG_Spawn (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RWG_Spawn, 2);
	float kind, ternary;
	// float kind = vr_rwg_trial >= 12 ? 7 : 0; // (the dispenser's: 0 a grunt, 7 a dog)
	if (G->vr_rwg_trial >= 12.0f)
	{
		ternary = 7.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	kind = ternary;
	// VR_RWG_SetVariant(VR_RWG_Var());
	qc::VR_RWG_SetVariant(qc::VR_RWG_Var());
	// vr_rwg_g = VR_Test_Spawn(p, kind, vr_rwg_spot, vectoyaw(p.origin - vr_rwg_spot));
	QBUILTIN(qb::vectoyaw, E(p)->origin - G->vr_rwg_spot);
	G->vr_rwg_g = Ent (qc::VR_Test_Spawn(p, kind, G->vr_rwg_spot, F(OFS_RETURN)));
	// vr_rwg_state = 1;
	G->vr_rwg_state = 1.0f;
	// vr_rwg_frames = 0;
	G->vr_rwg_frames = 0.0f;
	// };
}

// vr_ragsmash_test.qc:165
void VR_RWG_Begin (int p, float xFirst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RWG_Begin, 2);
	float i;
	glm::vec3 fw, v0, v1;
	// VR_Test_Begin("wallglue");
	qc::VR_Test_Begin(QSTR(72628, "wallglue"));
	// vr_rwg_keep_active = cvar_hget(cvarh_vr_ragdoll_active);
	G->vr_rwg_keep_active = qbi::cvar_hget(G->cvarh_vr_ragdoll_active);
	// vr_rwg_keep_stagger = cvar_hget(cvarh_vr_ragdoll_active_stagger);
	G->vr_rwg_keep_stagger = qbi::cvar_hget(G->cvarh_vr_ragdoll_active_stagger);
	// vr_rwg_keep_getup = cvar_hget(cvarh_vr_ragdoll_active_getup);
	G->vr_rwg_keep_getup = qbi::cvar_hget(G->cvarh_vr_ragdoll_active_getup);
	// vr_rwg_keep_env = cvar_hget(cvarh_vr_ragdoll_active_env);
	G->vr_rwg_keep_env = qbi::cvar_hget(G->cvarh_vr_ragdoll_active_env);
	// vr_rwg_keep_wiggle = cvar_hget(cvarh_vr_knockdown_wiggle);
	G->vr_rwg_keep_wiggle = qbi::cvar_hget(G->cvarh_vr_knockdown_wiggle);
	// vr_rwg_keep_chance = cvar_hget(cvarh_vr_knockdown_chance);
	G->vr_rwg_keep_chance = qbi::cvar_hget(G->cvarh_vr_knockdown_chance);
	// cvar_set("vr_knockdown_chance", "100"); // (every shove a knockdown, or the active stagger's fall)
	QBUILTIN(qb::cvar_set, QSTR(52554, "vr_knockdown_chance"), QSTR(61166, "100"));
	// for(float i = 0; i < 8; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 8.0f)) break;
		// vr_rwg_sum_rag[i] = 0;
		qc::ArraySet_vr_rwg_sum_rag(i, 0.0f);
		// vr_rwg_sum_wall[i] = 0;
		qc::ArraySet_vr_rwg_sum_wall(i, 0.0f);
		// vr_rwg_sum_prop[i] = 0;
		qc::ArraySet_vr_rwg_sum_prop(i, 0.0f);
		// vr_rwg_sum_most[i] = 0;
		qc::ArraySet_vr_rwg_sum_most(i, 0.0f);
		// vr_rwg_sum_kd[i] = 0;
		qc::ArraySet_vr_rwg_sum_kd(i, 0.0f);
		// vr_rwg_sum_h[i] = 0;
		qc::ArraySet_vr_rwg_sum_h(i, 0.0f);
		// vr_rwg_sum_n[i] = 0;
		qc::ArraySet_vr_rwg_sum_n(i, 0.0f);
		// }
		i = i + 1.0f;
	}
	// makevectors(p.angles);
	QBUILTIN(qb::makevectors, E(p)->angles);
	// vector fw = v_forward;
	fw = G->v_forward;
	// fw_z = 0;
	fw.z = 0.0f;
	// vr_rwg_spot = p.origin + normalize(fw) * 128;
	v0 = E(p)->origin;
	v1 = qbi::normalize(fw) * 128.0f;
	G->vr_rwg_spot = v0 + v1;
	// vr_rwg_trial = xFirst; // (vr_ragsmash_test 3: the dogs only, from trial 12)
	G->vr_rwg_trial = xFirst;
	// VR_RWG_Spawn(p);
	qc::VR_RWG_Spawn(p);
	// };
}

// vr_ragsmash_test.qc:193
void VR_RWG_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RWG_Finish, 2);
	float c, t0, t1, t2, t3;
	int cell, ternary, height;
	// VR_RWG_SetVariant(0);
	qc::VR_RWG_SetVariant(0.0f);
	// cvar_set("vr_knockdown_chance", ftos(vr_rwg_keep_chance));
	QBUILTIN(qb::ftos, G->vr_rwg_keep_chance);
	QBUILTIN(qb::cvar_set, QSTR(52554, "vr_knockdown_chance"), F(OFS_RETURN));
	// for(float c = 0; c < 8; c++)
	c = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(c < 8.0f)) break;
		// string cell = sprintf("%s, %s", c >= 4 ? "dog" : "grunt", VR_RWG_Variant(c - 4 * floor(c / 4)));
		if (c >= 4.0f)
		{
			ternary = QSTR(55666, "dog");
		}
		else
		{
			ternary = QSTR(55662, "grunt");
		}
		t0 = 4.0f * qbi::floor(c / 4.0f);
		I(OFS_RETURN) = qc::VR_RWG_Variant(c - t0);
		cell = QBUILTINI(qb::sprintf, QSTR(60272, "%s, %s"), ternary, F(OFS_RETURN));
		// string height = sprintf("its middle %.1f units up while a ragdoll", vr_rwg_sum_h[c] / max(1, vr_rwg_sum_n[c]));
		qc::ArrayGet_vr_rwg_sum_h(c);
		t0 = F(OFS_RETURN);
		qc::ArrayGet_vr_rwg_sum_n(c);
		t0 = t0 / qbi::max_(1.0f, F(OFS_RETURN));
		height = QBUILTINI(qb::sprintf, QSTR(72636, "its middle %.1f units up while a ragdoll"), t0);
		// cell, vr_rwg_sum_rag[c] / 3, vr_rwg_sum_wall[c] / 3, vr_rwg_sum_prop[c] / 3, vr_rwg_sum_most[c] / 3,
		t0 = (qc::ArrayGet_vr_rwg_sum_rag(c), F(OFS_RETURN)) / 3.0f;
		t1 = (qc::ArrayGet_vr_rwg_sum_wall(c), F(OFS_RETURN)) / 3.0f;
		t2 = (qc::ArrayGet_vr_rwg_sum_prop(c), F(OFS_RETURN)) / 3.0f;
		t3 = (qc::ArrayGet_vr_rwg_sum_most(c), F(OFS_RETURN)) / 3.0f;
		// vr_rwg_sum_kd[c], height));
		qc::ArrayGet_vr_rwg_sum_kd(c);
		qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(72639, "wallglue: mean %s: rag %.2f s, at the wall %.2f s, propped %..."), cell, t0, t1, t2, t3, F(OFS_RETURN), height)));
		// }
		c = c + 1.0f;
	}
	// vr_rwg_state = 0;
	G->vr_rwg_state = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_ragsmash_test.qc:209
void VR_RWG_Frame (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RWG_Frame, 4);
	float t2 = F(87690); // (read before written on a path: the VM's slot)
	float w, open, ternary, ternary_77504, ternary_77505, ternary_77507, rag, ternary_77509, ternary_77510, near_, propped, ternary_77516, ternary_77517, ternary_77518, ternary_77519, c, tick, ternary_77522, hmean, t0;
	int g_, oldSelf, how, ternary_77525, ternary_77526, ternary_77527, cell, ternary_77529;
	glm::vec3 mid, v0, v1;
	// entity g = vr_rwg_g;
	g_ = G->vr_rwg_g.ofs ();
	// vr_rwg_frames = vr_rwg_frames + 1;
	G->vr_rwg_frames = G->vr_rwg_frames + 1.0f;
	// if(!g || g.health <= 0 || (vr_rwg_state < 3 && vr_rwg_frames > 360))
	t0 = QCPP_ENOT(g_);
	if (!QI(t0))
	{
		t2 = E(g_)->health <= 0.0f;
	}
	t0 = t0 || t2;
	if (!QI(t0))
	{
		t2 = (G->vr_rwg_state < 3.0f) && (G->vr_rwg_frames > 360.0f);
	}
	if (t0 || t2)
	{
		// VR_Test_Check(FALSE, sprintf("trial %g: its monster spawned and lived (state %g)", vr_rwg_trial, vr_rwg_state));
		QBUILTIN(qb::sprintf, QSTR(72645, "trial %g: its monster spawned and lived (state %g)"), G->vr_rwg_trial, G->vr_rwg_state);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_RWG_Finish();
		qc::VR_RWG_Finish();
		// return;
		return;
	}
	// if(vr_rwg_state == 1)
	if (G->vr_rwg_state == 1.0f)
	{
		// if(vr_rwg_frames < 10)
		if (G->vr_rwg_frames < 10.0f)
		{
			// return; // (its spawn done: its health set as it starts)
			return;
		}
		// vr_rst_g = g;
		G->vr_rst_g = Ent (g_);
		// float w = VR_RST_FindWall();
		w = qc::VR_RST_FindWall();
		// if(w >= 1000)
		if (w >= 1000.0f)
		{
			// VR_Test_Check(FALSE, sprintf("trial %g: a wall within 256 units", vr_rwg_trial));
			QBUILTIN(qb::sprintf, QSTR(72646, "trial %g: a wall within 256 units"), G->vr_rwg_trial);
			qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
			// VR_RWG_Finish();
			qc::VR_RWG_Finish();
			// return;
			return;
		}
		// float open = VR_RWG_Var() == 3;
		open = qc::VR_RWG_Var() == 3.0f;
		// setorigin(g, g.origin + vr_rst_way * (w - g.maxs_x - (open ? 120 : 8)));
		v0 = E(g_)->origin;
		t0 = w - E(g_)->maxs.x;
		if (open != 0.0f)
		{
			ternary = 120.0f;
		}
		else
		{
			ternary = 8.0f;
		}
		QBUILTIN(qb::setorigin, g_, v0 + (G->vr_rst_way * (t0 - ternary)));
		// g.angles_y = vectoyaw(vr_rst_wn * (open ? -1 : 1));
		if (open != 0.0f)
		{
			ternary_77504 = -1.0f;
		}
		else
		{
			ternary_77504 = 1.0f;
		}
		QBUILTIN(qb::vectoyaw, G->vr_rst_wn * ternary_77504);
		QSETF(g_, fld::angles_y, 706574, F(OFS_RETURN));
		// g.ideal_yaw = g.angles_y;
		Ent (g_).set (&qfields::ideal_yaw, E(g_)->angles.y);
		// g.health = 1000;
		Ent (g_).set (&qfields::health, 1000.0f);
		// vr_rwg_half = g.maxs_x;
		G->vr_rwg_half = E(g_)->maxs.x;
		// vr_rwg_h = g.maxs_z - g.mins_z;
		G->vr_rwg_h = E(g_)->maxs.z - E(g_)->mins.z;
		// vr_rwg_floor = g.origin_z + g.mins_z;
		G->vr_rwg_floor = E(g_)->origin.z + E(g_)->mins.z;
		// setorigin(p, g.origin + vr_rst_wn * (g.maxs_x + 16 + 40) * (open ? -1 : 1));
		v0 = E(g_)->origin;
		v1 = G->vr_rst_wn * ((E(g_)->maxs.x + 16.0f) + 40.0f);
		if (open != 0.0f)
		{
			ternary_77505 = -1.0f;
		}
		else
		{
			ternary_77505 = 1.0f;
		}
		QBUILTIN(qb::setorigin, p, v0 + (v1 * ternary_77505));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// g.enemy = p;
		Ent (g_).set (&qfields::enemy, Ent (p));
		// vr_rwg_state = 2;
		G->vr_rwg_state = 2.0f;
		// vr_rwg_frames = 0;
		G->vr_rwg_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_rwg_state == 2)
	if (G->vr_rwg_state == 2.0f)
	{
		// if(vr_rwg_frames < 18)
		if (G->vr_rwg_frames < 18.0f)
		{
			// return;
			return;
		}
		// vr_rwg_rag = vr_rwg_wallf = vr_rwg_prop = vr_rwg_kd = vr_rwg_stg = vr_rwg_wallmost = vr_rwg_run = vr_rwg_up = 0;
		G->vr_rwg_up = 0.0f;
		G->vr_rwg_run = 0.0f;
		G->vr_rwg_wallmost = 0.0f;
		G->vr_rwg_stg = 0.0f;
		G->vr_rwg_kd = 0.0f;
		G->vr_rwg_prop = 0.0f;
		G->vr_rwg_wallf = 0.0f;
		G->vr_rwg_rag = 0.0f;
		// g.enemy = p;
		Ent (g_).set (&qfields::enemy, Ent (p));
		// entity oldSelf = self;
		oldSelf = G->self.ofs ();
		// self = p;
		G->self = Ent (p);
		// vr_bash_exhaust_dmg = 0;
		G->vr_bash_exhaust_dmg = 0.0f;
		// vr_bash_exhaust_push = 0;
		G->vr_bash_exhaust_push = 0.0f;
		// VR_Bash_Hit(g, g.origin + '0 0 16', vr_rst_way * (VR_RWG_Var() == 3 ? -1 : 1), QVR_HITKIND_SHOVE, -1, 0,
		v0 = E(g_)->origin + glm::vec3(0.0f, 0.0f, 16.0f);
		t0 = qc::VR_RWG_Var() == 3.0f;
		if (QI(t0))
		{
			ternary_77507 = -1.0f;
		}
		else
		{
			ternary_77507 = 1.0f;
		}
		v1 = G->vr_rst_way * ternary_77507;
		// VR_Shove_HandsPush(TRUE));
		F(OFS_RETURN) = qc::VR_Shove_HandsPush(G->TRUE_);
		qc::VR_Bash_Hit(g_, v0, v1, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, -1.0f, 0.0f, F(OFS_RETURN));
		// self = oldSelf;
		G->self = Ent (oldSelf);
		// vr_rwg_hsum = 0;
		G->vr_rwg_hsum = 0.0f;
		// vr_rwg_state = 3;
		G->vr_rwg_state = 3.0f;
		// vr_rwg_frames = 0;
		G->vr_rwg_frames = 0.0f;
		// return;
		return;
	}
	// float rag = isragdoll(g);
	rag = QBUILTINF(qb::isragdoll, g_);
	// vr_rwg_kd = (vr_rwg_kd || (g.vr_knockdown == 1)) ? 1 : 0;
	t0 = G->vr_rwg_kd != 0.0f;
	if (!QI(t0))
	{
		t0 = E(g_)->vr_knockdown == 1.0f;
	}
	if (G->vr_rwg_kd || t0)
	{
		ternary_77509 = 1.0f;
	}
	else
	{
		ternary_77509 = 0.0f;
	}
	G->vr_rwg_kd = ternary_77509;
	// vr_rwg_stg = (vr_rwg_stg || g.vr_kd_stagger) ? 1 : 0;
	if (G->vr_rwg_stg || E(g_)->vr_kd_stagger)
	{
		ternary_77510 = 1.0f;
	}
	else
	{
		ternary_77510 = 0.0f;
	}
	G->vr_rwg_stg = ternary_77510;
	// float near = FALSE;
	near_ = 0.0f;
	// float propped = FALSE;
	propped = 0.0f;
	// if(rag)
	if (rag != 0.0f)
	{
		// vector mid = ragdollpoint(g, 0, '0 0 0', 2);
		mid = QBUILTINV(qb::ragdollpoint, g_, 0.0f, glm::vec3(0.0f, 0.0f, 0.0f), 2.0f);
		// near = (((mid - vr_rst_wall) * vr_rst_wn) <= (vr_rwg_half + 12));
		near_ = qdot(mid - G->vr_rst_wall, G->vr_rst_wn) <= (G->vr_rwg_half + 12.0f);
		// propped = (near && ((mid_z - vr_rwg_floor) > (vr_rwg_h / 3)));
		t0 = near_ != 0.0f;
		if (QI(t0))
		{
			t0 = (mid.z - G->vr_rwg_floor) > (G->vr_rwg_h / 3.0f);
		}
		propped = near_ && t0;
		// vr_rwg_hsum = vr_rwg_hsum + (mid_z - vr_rwg_floor);
		G->vr_rwg_hsum = G->vr_rwg_hsum + (mid.z - G->vr_rwg_floor);
		// vr_rwg_rag++;
		G->vr_rwg_rag = G->vr_rwg_rag + 1.0f;
	}
	// vr_rwg_wallf = vr_rwg_wallf + (near ? 1 : 0);
	if (near_ != 0.0f)
	{
		ternary_77516 = 1.0f;
	}
	else
	{
		ternary_77516 = 0.0f;
	}
	G->vr_rwg_wallf = G->vr_rwg_wallf + ternary_77516;
	// vr_rwg_prop = vr_rwg_prop + (propped ? 1 : 0);
	if (propped != 0.0f)
	{
		ternary_77517 = 1.0f;
	}
	else
	{
		ternary_77517 = 0.0f;
	}
	G->vr_rwg_prop = G->vr_rwg_prop + ternary_77517;
	// vr_rwg_run = propped ? vr_rwg_run + 1 : 0;
	if (propped != 0.0f)
	{
		ternary_77518 = G->vr_rwg_run + 1.0f;
	}
	else
	{
		ternary_77518 = 0.0f;
	}
	G->vr_rwg_run = ternary_77518;
	// vr_rwg_wallmost = max(vr_rwg_wallmost, vr_rwg_run);
	G->vr_rwg_wallmost = qbi::max_(G->vr_rwg_wallmost, G->vr_rwg_run);
	// vr_rwg_up = (rag || g.vr_knockdown) ? 0 : vr_rwg_up + 1;
	if (rag || E(g_)->vr_knockdown)
	{
		ternary_77519 = 0.0f;
	}
	else
	{
		ternary_77519 = G->vr_rwg_up + 1.0f;
	}
	G->vr_rwg_up = ternary_77519;
	// if(vr_rwg_up < 72 && vr_rwg_frames < 720)
	if ((G->vr_rwg_up < 72.0f) && (G->vr_rwg_frames < 720.0f))
	{
		// return;
		return;
	}
	// float c = floor(vr_rwg_trial / 3);
	c = qbi::floor(G->vr_rwg_trial / 3.0f);
	// float tick = 1 / 72; // (fast mode: a frame is 1/72 s of game time)
	tick = 0.013888889f;
	// vr_rwg_sum_rag[c] = vr_rwg_sum_rag[c] + vr_rwg_rag * tick;
	qc::ArrayGet_vr_rwg_sum_rag(c);
	qc::ArraySet_vr_rwg_sum_rag(c, F(OFS_RETURN) + (G->vr_rwg_rag * tick));
	// vr_rwg_sum_wall[c] = vr_rwg_sum_wall[c] + vr_rwg_wallf * tick;
	qc::ArrayGet_vr_rwg_sum_wall(c);
	qc::ArraySet_vr_rwg_sum_wall(c, F(OFS_RETURN) + (G->vr_rwg_wallf * tick));
	// vr_rwg_sum_prop[c] = vr_rwg_sum_prop[c] + vr_rwg_prop * tick;
	qc::ArrayGet_vr_rwg_sum_prop(c);
	qc::ArraySet_vr_rwg_sum_prop(c, F(OFS_RETURN) + (G->vr_rwg_prop * tick));
	// vr_rwg_sum_most[c] = vr_rwg_sum_most[c] + vr_rwg_wallmost * tick;
	qc::ArrayGet_vr_rwg_sum_most(c);
	qc::ArraySet_vr_rwg_sum_most(c, F(OFS_RETURN) + (G->vr_rwg_wallmost * tick));
	// vr_rwg_sum_kd[c] = vr_rwg_sum_kd[c] + (vr_rwg_kd ? 1 : 0);
	qc::ArrayGet_vr_rwg_sum_kd(c);
	t2 = F(OFS_RETURN);
	if (G->vr_rwg_kd != 0.0f)
	{
		ternary_77522 = 1.0f;
	}
	else
	{
		ternary_77522 = 0.0f;
	}
	qc::ArraySet_vr_rwg_sum_kd(c, t2 + ternary_77522);
	// float hmean = vr_rwg_hsum / max(1, vr_rwg_rag);
	F(OFS_RETURN) = qbi::max_(1.0f, G->vr_rwg_rag);
	hmean = G->vr_rwg_hsum / F(OFS_RETURN);
	// if(vr_rwg_rag >= 36)
	if (G->vr_rwg_rag >= 36.0f)
	{
		// vr_rwg_sum_h[c] = vr_rwg_sum_h[c] + hmean;
		t0 = (qc::ArrayGet_vr_rwg_sum_h(c), F(OFS_RETURN)) + hmean;
		qc::ArraySet_vr_rwg_sum_h(c, t0);
		// vr_rwg_sum_n[c] = vr_rwg_sum_n[c] + 1;
		t0 = (qc::ArrayGet_vr_rwg_sum_n(c), F(OFS_RETURN)) + 1.0f;
		qc::ArraySet_vr_rwg_sum_n(c, t0);
	}
	// string how = sprintf("%s%s%s, its middle %.1f up", vr_rwg_kd ? "knocked down" : "kept its feet",
	if (G->vr_rwg_kd != 0.0f)
	{
		ternary_77525 = QSTR(58549, "knocked down");
	}
	else
	{
		ternary_77525 = QSTR(72648, "kept its feet");
		// vr_rwg_stg ? ", staggered" : "", vr_rwg_up < 72 ? ", NOT UP after 10 s" : "", hmean);
	}
	if (G->vr_rwg_stg != 0.0f)
	{
		ternary_77526 = QSTR(72649, ", staggered");
	}
	else
	{
		ternary_77526 = QSTR(53425, "");
	}
	if (G->vr_rwg_up < 72.0f)
	{
		ternary_77527 = QSTR(72650, ", NOT UP after 10 s");
	}
	else
	{
		ternary_77527 = QSTR(53425, "");
	}
	how = QBUILTINI(qb::sprintf, QSTR(72647, "%s%s%s, its middle %.1f up"), ternary_77525, ternary_77526, ternary_77527, hmean);
	// string cell = sprintf("%s, %s, %g", vr_rwg_trial >= 12 ? "dog" : "grunt", VR_RWG_Variant(VR_RWG_Var()),
	if (G->vr_rwg_trial >= 12.0f)
	{
		ternary_77529 = QSTR(55666, "dog");
	}
	else
	{
		ternary_77529 = QSTR(55662, "grunt");
	}
	I(OFS_RETURN) = qc::VR_RWG_Variant(qc::VR_RWG_Var());
	// vr_rwg_trial - 3 * c);
	cell = QBUILTINI(qb::sprintf, QSTR(72651, "%s, %s, %g"), ternary_77529, F(OFS_RETURN), G->vr_rwg_trial - (3.0f * c));
	// vr_rwg_rag * tick, vr_rwg_wallf * tick, vr_rwg_prop * tick, vr_rwg_wallmost * tick, how));
	t2 = G->vr_rwg_wallf * tick;
	qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(72652, "wallglue: %s: rag %.2f s, at the wall %.2f s, propped %.2f s..."), cell, G->vr_rwg_rag * tick, t2, G->vr_rwg_prop * tick, G->vr_rwg_wallmost * tick, how)));
	// VR_Test_Check(vr_rwg_up >= 72 && vr_rwg_wallmost * tick <= VR_RWG_MOST,
	t0 = G->vr_rwg_up >= 72.0f && (G->vr_rwg_wallmost * tick) <= G->AID_PLASMA_;
	// VR_RWG_MOST, vr_rwg_wallmost * tick));
	QBUILTIN(qb::sprintf, QSTR(72653, "trial %g: up again within 10 s, propped against the wall at ..."), G->vr_rwg_trial, G->AID_PLASMA_, G->vr_rwg_wallmost * tick);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// remove(g);
	QBUILTIN(qb::remove, g_);
	// vr_rwg_g = world;
	G->vr_rwg_g = G->world;
	// vr_rwg_trial = vr_rwg_trial + 1;
	G->vr_rwg_trial = G->vr_rwg_trial + 1.0f;
	// if(vr_rwg_trial >= VR_RWG_TRIALS)
	if (G->vr_rwg_trial >= G->IID_NAILS_)
	{
		// VR_RWG_Finish();
		qc::VR_RWG_Finish();
		// return;
		return;
	}
	// VR_RWG_Spawn(p);
	qc::VR_RWG_Spawn(p);
	// };
}

// vr_ragsmash_test.qc:327
void VR_RagSmash_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RagSmash_TestFrame, 4);
	float request, w, d, s1, b1, sv_, mult, d1, t0, t1;
	int p;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(vr_rwg_state > 0)
	if (G->vr_rwg_state > 0.0f)
	{
		// if(p)
		if (p)
		{
			// VR_RWG_Frame(p);
			qc::VR_RWG_Frame(p);
		}
		// return;
		return;
	}
	// if(vr_rst_state == 0)
	if (G->vr_rst_state == 0.0f)
	{
		// float request = cvar_hget(cvarh_vr_ragsmash_test);
		request = qbi::cvar_hget(G->cvarh_vr_ragsmash_test);
		// if(!request || !p)
		if ((!request) || QCPP_ENOT(p))
		{
			// return;
			return;
		}
		// cvar_set("vr_ragsmash_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(52892, "vr_ragsmash_test"), QSTR(53525, "0"));
		// if(request == 1)
		if (request == 1.0f)
		{
			// VR_RST_Begin(p);
			qc::VR_RST_Begin(p);
		}
		// if(request == 2)
		if (request == 2.0f)
		{
			// VR_RWG_Begin(p, 0);
			qc::VR_RWG_Begin(p, 0.0f);
		}
		// if(request == 3)
		if (request == 3.0f)
		{
			// VR_RWG_Begin(p, 12);
			qc::VR_RWG_Begin(p, 12.0f);
		}
		// return;
		return;
	}
	// vr_rst_frames = vr_rst_frames + 1;
	G->vr_rst_frames = G->vr_rst_frames + 1.0f;
	// if(vr_rst_frames > VR_RST_GIVEUP || !vr_rst_g || vr_rst_g.vr_gib)
	t0 = (G->vr_rst_frames > G->VR_BT_FRAMES_) || QCPP_ENOT(G->vr_rst_g);
	if (t0 || E(G->vr_rst_g)->vr_gib)
	{
		// vr_rst_state, vr_rst_g.classname, isragdoll(vr_rst_g), vr_rst_g.health, vr_rst_still));
		QBUILTIN(qb::isragdoll, G->vr_rst_g);
		QBUILTIN(qb::sprintf, QSTR(72654, "timed out (or the corpse gone) in state %g (%s ragdoll %g he..."), G->vr_rst_state, E(G->vr_rst_g)->classname.bits (), F(OFS_RETURN), E(G->vr_rst_g)->health, G->vr_rst_still);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_RST_Finish();
		qc::VR_RST_Finish();
		// return;
		return;
	}
	// if(vr_rst_state == 1)
	if (G->vr_rst_state == 1.0f)
	{
		// if(vr_rst_frames < 10)
		if (G->vr_rst_frames < 10.0f)
		{
			// return;
			return;
		}
		// float w = VR_RST_FindWall();
		w = qc::VR_RST_FindWall();
		// if(w < 1000)
		if (w < 1000.0f)
		{
			// setorigin(vr_rst_g, vr_rst_g.origin + vr_rst_way * (w - 48 - vr_rst_g.maxs_x));
			QBUILTIN(qb::setorigin, G->vr_rst_g, E(G->vr_rst_g)->origin + (G->vr_rst_way * ((w - 48.0f) - E(G->vr_rst_g)->maxs.x)));
		}
		// T_Damage(vr_rst_g, world, p, vr_rst_g.health + 1);
		qc::T_Damage(G->vr_rst_g.ofs (), G->world.ofs (), p, E(G->vr_rst_g)->health + 1.0f);
		// vr_rst_state = 2;
		G->vr_rst_state = 2.0f;
		// vr_rst_frames = 0;
		G->vr_rst_frames = 0.0f;
		// vr_rst_still = 0;
		G->vr_rst_still = 0.0f;
		// return;
		return;
	}
	// if(vr_rst_state >= 3 && vr_rst_first < 0 && vr_rsmash_sounds > vr_rst_s0)
	t0 = (G->vr_rst_state >= 3.0f) && (G->vr_rst_first < 0.0f);
	if (t0 && (G->vr_rsmash_sounds > G->vr_rst_s0))
	{
		// vr_rst_first = fabs((vr_rsmash_at - vr_rst_wall) * vr_rst_wn);
		G->vr_rst_first = qbi::fabs(qdot(G->vr_rsmash_at - G->vr_rst_wall, G->vr_rst_wn));
	}
	// if(!VR_RST_Settled() || vr_rst_frames < 36)
	t0 = !qc::VR_RST_Settled();
	if (t0 || (G->vr_rst_frames < 36.0f))
	{
		// return;
		return;
	}
	// if(vr_rst_state == 2)
	if (G->vr_rst_state == 2.0f)
	{
		// VR_Test_Check(isragdoll(vr_rst_g) && vr_rst_g.health <= 0, "the grunt is a corpse ragdoll");
		t0 = QBUILTINF(qb::isragdoll, G->vr_rst_g);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(G->vr_rst_g)->health <= 0.0f;
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(72655, "the grunt is a corpse ragdoll"));
		// float d = VR_RST_FindWall();
		d = qc::VR_RST_FindWall();
		// VR_Test_Check(d < 160, sprintf("a wall near it (%.0f units)", d));
		t0 = d < 160.0f;
		QBUILTIN(qb::sprintf, QSTR(72656, "a wall near it (%.0f units)"), d);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// if(d >= 160)
		if (d >= 160.0f)
		{
			// VR_RST_Finish();
			qc::VR_RST_Finish();
			// return;
			return;
		}
		// VR_RST_Fling(9, 0.5);
		qc::VR_RST_Fling(9.0f, 0.5f);
		// vr_rst_state = 3;
		G->vr_rst_state = 3.0f;
		// return;
		return;
	}
	// if(vr_rst_state == 3)
	if (G->vr_rst_state == 3.0f)
	{
		// VR_Test_Check(vr_rsmash_strikes > vr_rst_k0, sprintf("the hard fling struck (%g strikes, fastest %.1f m/s)",
		t0 = G->vr_rsmash_strikes > G->vr_rst_k0;
		// vr_rsmash_strikes - vr_rst_k0, vr_rsmash_fastest));
		QBUILTIN(qb::sprintf, QSTR(72657, "the hard fling struck (%g strikes, fastest %.1f m/s)"), G->vr_rsmash_strikes - G->vr_rst_k0, G->vr_rsmash_fastest);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(vr_rsmash_sounds > vr_rst_s0, sprintf("it sounded (%g)", vr_rsmash_sounds - vr_rst_s0));
		t0 = G->vr_rsmash_sounds > G->vr_rst_s0;
		QBUILTIN(qb::sprintf, QSTR(72658, "it sounded (%g)"), G->vr_rsmash_sounds - G->vr_rst_s0);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(vr_rsmash_bloods > vr_rst_b0, sprintf("it bled (%g)", vr_rsmash_bloods - vr_rst_b0));
		t0 = G->vr_rsmash_bloods > G->vr_rst_b0;
		QBUILTIN(qb::sprintf, QSTR(72659, "it bled (%g)"), G->vr_rsmash_bloods - G->vr_rst_b0);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Check(vr_rst_first >= 0 && vr_rst_first <= 24, sprintf("the first smash at the wall (%.1f units off its plane)",
		t0 = (G->vr_rst_first >= 0.0f) && (G->vr_rst_first <= 24.0f);
		// vr_rst_first));
		QBUILTIN(qb::sprintf, QSTR(72660, "the first smash at the wall (%.1f units off its plane)"), G->vr_rst_first);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_Test_Print(sprintf("ragsmash: the wall %.0f units off its middle\n", VR_RST_FindWall()));
		F(OFS_RETURN) = qc::VR_RST_FindWall();
		qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(72661, "ragsmash: the wall %.0f units off its middle\n"), F(OFS_RETURN))));
		// VR_RST_Fling(1, 2.4); // (up off the floor, a new touch: it lands back on it as softly)
		qc::VR_RST_Fling(1.0f, 2.4000001f);
		// vr_rst_state = 4;
		G->vr_rst_state = 4.0f;
		// return;
		return;
	}
	// if(vr_rst_state == 4)
	if (G->vr_rst_state == 4.0f)
	{
		// (vr_rst_g.absmin + vr_rst_g.absmax) * 0.5, vr_rsmash_strikes - vr_rst_k0, vr_rsmash_fastest));
		qc::VR_Test_Print(QI(QBUILTINF(qb::sprintf, QSTR(72662, "ragsmash: settled at %v (%g strikes reported, fastest %.1f m..."), (E(G->vr_rst_g)->absmin + E(G->vr_rst_g)->absmax) * 0.5f, G->vr_rsmash_strikes - G->vr_rst_k0, G->vr_rsmash_fastest)));
		// VR_Test_Check(vr_rsmash_sounds == vr_rst_s0 && vr_rsmash_bloods == vr_rst_b0,
		t0 = (G->vr_rsmash_sounds == G->vr_rst_s0) && (G->vr_rsmash_bloods == G->vr_rst_b0);
		// sprintf("the soft fling neither sounded nor bled (%g, %g)", vr_rsmash_sounds - vr_rst_s0, vr_rsmash_bloods - vr_rst_b0));
		QBUILTIN(qb::sprintf, QSTR(72663, "the soft fling neither sounded nor bled (%g, %g)"), G->vr_rsmash_sounds - G->vr_rst_s0, G->vr_rsmash_bloods - G->vr_rst_b0);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// float s1 = vr_rsmash_sounds;
		s1 = G->vr_rsmash_sounds;
		// float b1 = vr_rsmash_bloods;
		b1 = G->vr_rsmash_bloods;
		// VR_RagImpact_Hit(vr_rst_g, vr_rst_wall, 2, 15, 2, 0, vr_rst_wn);
		qc::VR_RagImpact_Hit(G->vr_rst_g.ofs (), G->vr_rst_wall, 2.0f, 15.0f, 2.0f, 0.0f, G->vr_rst_wn);
		// VR_Test_Check(vr_rsmash_sounds == s1 && vr_rsmash_bloods == b1, "a slow touch (2 m/s): no sound, no blood");
		t1 = G->vr_rsmash_bloods == b1;
		qc::VR_Test_Check(float(float(G->vr_rsmash_sounds == s1) && t1), QSTR(72664, "a slow touch (2 m/s): no sound, no blood"));
		// VR_RagImpact_Hit(vr_rst_g, vr_rst_wall, 5, 30, 5, 1, vr_rst_wn);
		qc::VR_RagImpact_Hit(G->vr_rst_g.ofs (), G->vr_rst_wall, 5.0f, 30.0f, 5.0f, 1.0f, G->vr_rst_wn);
		// VR_Test_Check(vr_rsmash_sounds == s1 + 1 && vr_rsmash_bloods == b1 + 1, "a held slam (5 m/s): a sound and blood");
		t0 = G->vr_rsmash_sounds == (s1 + 1.0f);
		if (QI(t0))
		{
			t1 = G->vr_rsmash_bloods == (b1 + 1.0f);
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(72665, "a held slam (5 m/s): a sound and blood"));
		// VR_RagImpact_Hit(vr_rst_g, vr_rst_wall, 5, 30, 5, 1, vr_rst_wn);
		qc::VR_RagImpact_Hit(G->vr_rst_g.ofs (), G->vr_rst_wall, 5.0f, 30.0f, 5.0f, 1.0f, G->vr_rst_wn);
		// VR_Test_Check(vr_rsmash_sounds == s1 + 1 && vr_rsmash_bloods == b1 + 1, "the same again at once: none (cooldown)");
		t0 = G->vr_rsmash_sounds == (s1 + 1.0f);
		if (QI(t0))
		{
			t1 = G->vr_rsmash_bloods == (b1 + 1.0f);
		}
		qc::VR_Test_Check(float(t0 && t1), QSTR(72666, "the same again at once: none (cooldown)"));
		// float sv = cvar_hget(cvarh_vr_ragsmash_volume);
		sv_ = qbi::cvar_hget(G->cvarh_vr_ragsmash_volume);
		// VR_Test_Check(fabs(sv - 1.35) < 0.001 && fabs(vr_rsmash_vol - min(4, (0.25 + 0.75 * vr_rsmash_t) * sv)) < 0.001 &&
		t0 = qbi::fabs(sv_ - 1.35000002f) < 0.00100000005f && qbi::fabs(G->vr_rsmash_vol - qbi::min_(4.0f, (0.25f + (0.75f * G->vr_rsmash_t)) * sv_)) < 0.00100000005f;
		// vr_rsmash_vol > 1, sprintf("the held slam's volume %.3f (strength %.2f, Smash Volume %.2f: louder than full)",
		t0 = t0 && (G->vr_rsmash_vol > 1.0f);
		// vr_rsmash_vol, vr_rsmash_t, sv));
		QBUILTIN(qb::sprintf, QSTR(72667, "the held slam's volume %.3f (strength %.2f, Smash Volume %.2..."), G->vr_rsmash_vol, G->vr_rsmash_t, sv_);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// float mult = cvar_hget(cvarh_vr_ragimpact_mult);
		mult = qbi::cvar_hget(G->cvarh_vr_ragimpact_mult);
		// float d1 = VR_RagImpact_Scale(VR_RagImpact_Amount(30, 5 - max(0.25, cvar_hget(cvarh_vr_ragimpact_held_speed))),
		t0 = 5.0f - qbi::max_(0.25f, qbi::cvar_hget(G->cvarh_vr_ragimpact_held_speed));
		F(OFS_RETURN) = qc::VR_RagImpact_Amount(30.0f, t0);
		// VR_RagImpact_Piece(vr_rst_g, vr_rst_wall));
		t0 = F(OFS_RETURN);
		F(OFS_RETURN) = qc::VR_RagImpact_Piece(G->vr_rst_g.ofs (), G->vr_rst_wall);
		d1 = qc::VR_RagImpact_Scale(t0, F(OFS_RETURN));
		// VR_RagImpact_Hit(vr_rst_g, vr_rst_wall, 5, 30, 5, 1, vr_rst_wn);
		qc::VR_RagImpact_Hit(G->vr_rst_g.ofs (), G->vr_rst_wall, 5.0f, 30.0f, 5.0f, 1.0f, G->vr_rst_wn);
		// VR_Test_Check(mult > 1 && d1 > 0.5 && fabs(vr_rimp_last - d1 * mult) < 0.01, // (the shipped default: 1.25 since fc3f51a52)
		t1 = d1 > 0.5f;
		t0 = ((mult > 1.0f) && t1) && qbi::fabs(G->vr_rimp_last - (d1 * mult)) < 0.00999999978f;
		// sprintf("Impact Multiplier %.2f: the strike %.2f -> %.2f damage", mult, d1, vr_rimp_last));
		QBUILTIN(qb::sprintf, QSTR(72668, "Impact Multiplier %.2f: the strike %.2f -> %.2f damage"), mult, d1, G->vr_rimp_last);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_RST_Finish();
		qc::VR_RST_Finish();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_rwg_sum_rag ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_rwg_sum_rag (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_vr_rwg_sum_wall ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_rwg_sum_wall (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_vr_rwg_sum_prop ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_rwg_sum_prop (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_vr_rwg_sum_most ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_rwg_sum_most (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_vr_rwg_sum_kd ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_rwg_sum_kd (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_vr_rwg_sum_h ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_rwg_sum_h (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_vr_rwg_sum_n ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_rwg_sum_n (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_rwg_sum_h ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_rwg_sum_h (F(OFS_PARM0));
}
void ArrayGet_vr_rwg_sum_n ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_rwg_sum_n (F(OFS_PARM0));
}
void ArrayGet_vr_rwg_sum_rag ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_rwg_sum_rag (F(OFS_PARM0));
}
void ArrayGet_vr_rwg_sum_wall ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_rwg_sum_wall (F(OFS_PARM0));
}
void ArrayGet_vr_rwg_sum_prop ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_rwg_sum_prop (F(OFS_PARM0));
}
void ArrayGet_vr_rwg_sum_most ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_rwg_sum_most (F(OFS_PARM0));
}
void ArrayGet_vr_rwg_sum_kd ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_rwg_sum_kd (F(OFS_PARM0));
}
void VR_RST_Settled ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RST_Settled ();
}
void VR_RST_FindWall ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RST_FindWall ();
}
void VR_RST_Fling ()
{
	float *const qg = qcvm->globals;
	qc::VR_RST_Fling (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_RST_Finish ()
{
	float *const qg = qcvm->globals;
	qc::VR_RST_Finish ();
	QCPP_DONEG();
}
void VR_RST_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_RST_Begin (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_RWG_Variant ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_RWG_Variant (F(OFS_PARM0));
}
void VR_RWG_Var ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RWG_Var ();
}
void VR_RWG_SetVariant ()
{
	float *const qg = qcvm->globals;
	qc::VR_RWG_SetVariant (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_RWG_Spawn ()
{
	float *const qg = qcvm->globals;
	qc::VR_RWG_Spawn (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_RWG_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_RWG_Begin (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_RWG_Finish ()
{
	float *const qg = qcvm->globals;
	qc::VR_RWG_Finish ();
	QCPP_DONEG();
}
void VR_RWG_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_RWG_Frame (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_RagSmash_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_RagSmash_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
