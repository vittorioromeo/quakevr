// honey_client.cpp -- the game code of QuakeC's honey_client.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/frikbot.h"
#include "gview/honey_client.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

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
constexpr int Honey_UpdateSecrets = 8302;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// honey_client.qc:2
void Honey_UpdateSecrets ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Honey_UpdateSecrets);
	// WriteByte(MSG_ALL, SVC_UPDATESTAT);
	qc::WriteByte (to::everyone (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteByte(MSG_ALL, 11); // STAT_SECRETS
	qc::WriteByte (to::everyone (), 11.0f);
	// WriteLong(MSG_ALL, total_secrets);
	qc::WriteLong (to::everyone (), G->total_secrets);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void Honey_UpdateSecrets ()
{
	float* const qg = qcvm->globals;
	qc::Honey_UpdateSecrets ();
	QCPP_DONEG ();
}
} // namespace qct
