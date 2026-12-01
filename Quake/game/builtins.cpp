// builtins.cpp -- the game code of QuakeC's builtins.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/base.h"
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
constexpr int ragdolltug = 156;
constexpr int ragdollgrabreach = 157;
constexpr int ragdollthrow = 158;
constexpr int ragdollaim = 168;
constexpr int ragdollpace = 171;
} // namespace fnum
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
} // namespace

namespace qc
{

// builtins.qc:456
float ragdolltug (Ent e, Ent player, float hand, float what, glm::vec3 grip, float strength, float force)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ragdolltug);
	return bi::ragdollgrab (e, player, hand, what + 1.0f, grip, strength, force);
}

// builtins.qc:463
float ragdollgrabreach (Ent e, Ent player, float hand, glm::vec3 target, float reach, float avoidPart, glm::vec3 aim)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ragdollgrabreach);
	return bi::ragdollgrab (e, player, hand, -1.0f, target, reach, avoidPart, aim);
}

// builtins.qc:468
float ragdollthrow (Ent e, Ent player, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ragdollthrow);
	return bi::ragdollgrab (e, player, 0.0f, -2.0f, vel, 0.0f, 0.0f);
}

// builtins.qc:529
float ragdollaim (Ent e, glm::vec3 at, float hold, glm::vec3 grip, float strength, glm::vec3 barrel, glm::vec3 look)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ragdollaim);
	return bi::ragdollguard (e, at, hold, grip, strength, barrel, look);
}

// builtins.qc:543
float ragdollpace (Ent e, float stagger, float rise)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ragdollpace);
	return bi::ragdollstagger (e, glm::vec3 (0.0f, 0.0f, 0.0f), stagger, rise, 0.0f, 0.0f, 4.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ragdolltug ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ragdolltug (Ent (I (OFS_PARM0)),
	                                 Ent (I (OFS_PARM1)),
	                                 F (OFS_PARM2),
	                                 F (OFS_PARM3),
	                                 QV (OFS_PARM4),
	                                 F (OFS_PARM5),
	                                 F (OFS_PARM6));
}
void ragdollgrabreach ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ragdollgrabreach (Ent (I (OFS_PARM0)),
	                                       Ent (I (OFS_PARM1)),
	                                       F (OFS_PARM2),
	                                       QV (OFS_PARM3),
	                                       F (OFS_PARM4),
	                                       F (OFS_PARM5),
	                                       QV (OFS_PARM6));
}
void ragdollthrow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ragdollthrow (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
}
void ragdollaim ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ragdollaim (Ent (I (OFS_PARM0)),
	                                 QV (OFS_PARM1),
	                                 F (OFS_PARM2),
	                                 QV (OFS_PARM3),
	                                 F (OFS_PARM4),
	                                 QV (OFS_PARM5),
	                                 QV (OFS_PARM6));
}
void ragdollpace ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ragdollpace (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
} // namespace qct
