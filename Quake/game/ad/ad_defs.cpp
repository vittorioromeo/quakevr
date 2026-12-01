// ad_defs.cpp -- the game code of QuakeC's ad/ad_defs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_defs.h"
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
constexpr int ad_walkmove = 9685;
constexpr int ad_movetogoal = 9686;
constexpr int ad_centerprint = 9687;
constexpr int ad_centerprint3 = 9688;
constexpr int ad_centerprint7 = 9689;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm centerprint {66911}; // "(centerprint) "
constexpr game::StrImm nl {53510}; // "\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_defs.qc:224
float ad_walkmove (Ent self, float ad_yaw, float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_walkmove);
	// if (self.ad_attack_state == ad_AS_TURRET) return ad_FALSE;
	if (self->ad_attack_state == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return 0.0f;
	}
	// if (self.ad_movespeed < 0) return ad_FALSE;
	if (self->ad_movespeed < 0.0f)
	{
		return 0.0f;
	}
	// if (self.ad_tetherlock == ad_TRUE) return ad_FALSE;
	if (self->ad_tetherlock == G->TRUE_)
	{
		return 0.0f;
	}
	// return ad_walkmove_builtin(ad_yaw,ad_dist);
	return bi::ad_walkmove_builtin (ad_yaw, ad_dist);
}

// ad/ad_defs.qc:231
void ad_movetogoal (Ent self, float ad_step)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_movetogoal);
	// self.ad_lastorigin = self.origin;
	self.set (&qfields::ad_lastorigin, self->origin);
	// if (self.ad_attack_state == ad_AS_TURRET) return;
	if (self->ad_attack_state == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return;
	}
	// if (self.ad_movespeed < 0) return;
	if (self->ad_movespeed < 0.0f)
	{
		return;
	}
	// if (self.ad_tetherlock == ad_TRUE) return;
	if (self->ad_tetherlock == G->TRUE_)
	{
		return;
	}
	// ad_movetogoal_builtin(ad_step);
	bi::ad_movetogoal_builtin (ad_step);
	// }
}

// ad/ad_defs.qc:241
void ad_centerprint (Ent ad_client, Str ad_s1)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_centerprint);
	// if (!ad_client.ad_suppressCenterPrint)
	if (!QI (E (ad_client)->ad_suppressCenterPrint))
	{
		// ad_centerprint_builtin(ad_client, ad_s1);
		bi::ad_centerprint_builtin (ad_client.ofs (), ad_s1.id ());
		// }
		return;
	}
	// sprint(ad_client, "(centerprint) ");
	qc::sprint (ad_client, qstr::centerprint);
	// sprint(ad_client, ad_s1);
	qc::sprint (ad_client, ad_s1);
	// sprint(ad_client, "\n");
	qc::sprint (ad_client, qstr::nl);
	// }
}

// ad/ad_defs.qc:252
void ad_centerprint3 (Ent ad_client, Str ad_s1, Str ad_s2, Str ad_s3)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_centerprint3);
	// if (!ad_client.ad_suppressCenterPrint)
	if (!QI (E (ad_client)->ad_suppressCenterPrint))
	{
		// ad_centerprint_msg3(ad_client, ad_s1, ad_s2, ad_s3);
		bi::ad_centerprint_msg3 (ad_client, ad_s1, ad_s2, ad_s3);
		// }
		return;
	}
	// sprint(ad_client, "(centerprint) ");
	qc::sprint (ad_client, qstr::centerprint);
	// sprint(ad_client, ad_s1);
	qc::sprint (ad_client, ad_s1);
	// sprint(ad_client, ad_s2);
	qc::sprint (ad_client, ad_s2);
	// sprint(ad_client, ad_s3);
	qc::sprint (ad_client, ad_s3);
	// sprint(ad_client, "\n");
	qc::sprint (ad_client, qstr::nl);
	// }
}

// ad/ad_defs.qc:265
void ad_centerprint7 (Ent ad_client, Str ad_s1, Str ad_s2, Str ad_s3, Str ad_s4, Str ad_s5, Str ad_s6, Str ad_s7)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_centerprint7);
	// if (!ad_client.ad_suppressCenterPrint)
	if (!QI (E (ad_client)->ad_suppressCenterPrint))
	{
		// ad_centerprint_msg7(ad_client, ad_s1, ad_s2, ad_s3, ad_s4, ad_s5, ad_s6, ad_s7);
		bi::ad_centerprint_msg7 (ad_client.ofs (),
		                         ad_s1.id (),
		                         ad_s2.id (),
		                         ad_s3.id (),
		                         ad_s4.id (),
		                         ad_s5.id (),
		                         ad_s6.id (),
		                         ad_s7.id ());
		// }
		return;
	}
	// sprint(ad_client, "(centerprint) ");
	qc::sprint (ad_client, qstr::centerprint);
	// sprint(ad_client, ad_s1);
	qc::sprint (ad_client, ad_s1);
	// sprint(ad_client, ad_s2);
	qc::sprint (ad_client, ad_s2);
	// sprint(ad_client, ad_s3);
	qc::sprint (ad_client, ad_s3);
	// sprint(ad_client, ad_s4);
	qc::sprint (ad_client, ad_s4);
	// sprint(ad_client, ad_s5);
	qc::sprint (ad_client, ad_s5);
	// sprint(ad_client, ad_s6);
	qc::sprint (ad_client, ad_s6);
	// sprint(ad_client, ad_s7);
	qc::sprint (ad_client, ad_s7);
	// sprint(ad_client, "\n");
	qc::sprint (ad_client, qstr::nl);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_walkmove ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_walkmove (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void ad_movetogoal ()
{
	float* const qg = qcvm->globals;
	qc::ad_movetogoal (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_centerprint ()
{
	float* const qg = qcvm->globals;
	qc::ad_centerprint (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void ad_centerprint3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_centerprint3 (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)), Str (I (OFS_PARM2)), Str (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void ad_centerprint7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_centerprint7 (Ent (I (OFS_PARM0)),
	                     Str (I (OFS_PARM1)),
	                     Str (I (OFS_PARM2)),
	                     Str (I (OFS_PARM3)),
	                     Str (I (OFS_PARM4)),
	                     Str (I (OFS_PARM5)),
	                     Str (I (OFS_PARM6)),
	                     Str (I (OFS_PARM7)));
	QCPP_DONEG ();
}
} // namespace qct
