// ad_defs.cpp -- the game code of QuakeC's ad/ad_defs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_lastorigin = 3091;
} // namespace fld
namespace qb
{
constexpr int ad_walkmove_builtin = 9684;
constexpr int ad_movetogoal_builtin = 9675;
constexpr int ad_centerprint_builtin = 9664;
constexpr int ad_centerprint_msg3 = 9666;
constexpr int ad_centerprint_msg7 = 9668;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_defs.qc:224
float ad_walkmove (float ad_yaw, float ad_dist)
{
	QCPP_ENTERF(9685, 3);
	// if (self.ad_attack_state == ad_AS_TURRET) return ad_FALSE;
	if (E(G->self)->ad_attack_state == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return QRET(0.0f);
	}
	// if (self.ad_movespeed < 0) return ad_FALSE;
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		return QRET(0.0f);
	}
	// if (self.ad_tetherlock == ad_TRUE) return ad_FALSE;
	if (E(G->self)->ad_tetherlock == G->TRUE_)
	{
		return QRET(0.0f);
	}
	// return ad_walkmove_builtin(ad_yaw,ad_dist);
	return QRET(QBUILTINF(qb::ad_walkmove_builtin, ad_yaw, ad_dist));
}

// ad/ad_defs.qc:231
void ad_movetogoal (float ad_step)
{
	QCPP_ENTERF(9686, 6);
	// self.ad_lastorigin = self.origin;
	QSETV3(G->self, fld::ad_lastorigin, 443780, E(G->self)->origin);
	// if (self.ad_attack_state == ad_AS_TURRET) return;
	if (E(G->self)->ad_attack_state == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed < 0) return;
	if (E(G->self)->ad_movespeed < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_tetherlock == ad_TRUE) return;
	if (E(G->self)->ad_tetherlock == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// ad_movetogoal_builtin(ad_step);
	QBUILTIN(qb::ad_movetogoal_builtin, ad_step);
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_defs.qc:241
void ad_centerprint (int ad_client, int ad_s1)
{
	QCPP_ENTERF(9687, 2);
	// if (!ad_client.ad_suppressCenterPrint)
	if (!QI(E(ad_client)->ad_suppressCenterPrint))
	{
		// ad_centerprint_builtin(ad_client, ad_s1);
		QBUILTIN(qb::ad_centerprint_builtin, ad_client, ad_s1);
		// }
		QCPP_LEAVE(); return;
	}
	// sprint(ad_client, "(centerprint) ");
	qc::sprint(ad_client, QSTR(66911, "(centerprint) "));
	// sprint(ad_client, ad_s1);
	qc::sprint(ad_client, ad_s1);
	// sprint(ad_client, "\n");
	qc::sprint(ad_client, QSTR(53510, "\n"));
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_defs.qc:252
void ad_centerprint3 (int ad_client, int ad_s1, int ad_s2, int ad_s3)
{
	QCPP_ENTERF(9688, 2);
	// if (!ad_client.ad_suppressCenterPrint)
	if (!QI(E(ad_client)->ad_suppressCenterPrint))
	{
		// ad_centerprint_msg3(ad_client, ad_s1, ad_s2, ad_s3);
		QBUILTIN(qb::ad_centerprint_msg3, ad_client, ad_s1, ad_s2, ad_s3);
		// }
		QCPP_LEAVE(); return;
	}
	// sprint(ad_client, "(centerprint) ");
	qc::sprint(ad_client, QSTR(66911, "(centerprint) "));
	// sprint(ad_client, ad_s1);
	qc::sprint(ad_client, ad_s1);
	// sprint(ad_client, ad_s2);
	qc::sprint(ad_client, ad_s2);
	// sprint(ad_client, ad_s3);
	qc::sprint(ad_client, ad_s3);
	// sprint(ad_client, "\n");
	qc::sprint(ad_client, QSTR(53510, "\n"));
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_defs.qc:265
void ad_centerprint7 (int ad_client, int ad_s1, int ad_s2, int ad_s3, int ad_s4, int ad_s5, int ad_s6, int ad_s7)
{
	QCPP_ENTERF(9689, 2);
	// if (!ad_client.ad_suppressCenterPrint)
	if (!QI(E(ad_client)->ad_suppressCenterPrint))
	{
		// ad_centerprint_msg7(ad_client, ad_s1, ad_s2, ad_s3, ad_s4, ad_s5, ad_s6, ad_s7);
		QBUILTIN(qb::ad_centerprint_msg7, ad_client, ad_s1, ad_s2, ad_s3, ad_s4, ad_s5, ad_s6, ad_s7);
		// }
		QCPP_LEAVE(); return;
	}
	// sprint(ad_client, "(centerprint) ");
	qc::sprint(ad_client, QSTR(66911, "(centerprint) "));
	// sprint(ad_client, ad_s1);
	qc::sprint(ad_client, ad_s1);
	// sprint(ad_client, ad_s2);
	qc::sprint(ad_client, ad_s2);
	// sprint(ad_client, ad_s3);
	qc::sprint(ad_client, ad_s3);
	// sprint(ad_client, ad_s4);
	qc::sprint(ad_client, ad_s4);
	// sprint(ad_client, ad_s5);
	qc::sprint(ad_client, ad_s5);
	// sprint(ad_client, ad_s6);
	qc::sprint(ad_client, ad_s6);
	// sprint(ad_client, ad_s7);
	qc::sprint(ad_client, ad_s7);
	// sprint(ad_client, "\n");
	qc::sprint(ad_client, QSTR(53510, "\n"));
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_walkmove ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_walkmove (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_movetogoal ()
{
	float *const qg = qcvm->globals;
	qc::ad_movetogoal (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_centerprint ()
{
	float *const qg = qcvm->globals;
	qc::ad_centerprint (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void ad_centerprint3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_centerprint3 (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void ad_centerprint7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_centerprint7 (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), I(OFS_PARM3), I(OFS_PARM4), I(OFS_PARM5), I(OFS_PARM6), I(OFS_PARM7));
	QCPP_DONEG();
}
} // namespace qct
