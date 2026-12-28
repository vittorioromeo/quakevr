// honey_sknight_tbl.cpp -- the game code of QuakeC's honey_sknight_tbl.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "gview/honey_sknight_tbl.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int sknight_spearpos_init = 8406;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm nl {62959}; // ".\n"
constexpr game::StrImm warning_unaccounted_for_spear {62958}; // "WARNING: Unaccounted for spear: #"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// honey_sknight_tbl.qc:8
void sknight_spearpos_init (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sknight_spearpos_init);
	if (self->cnt == 0.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (-19.8999996f, -17.2999992f, 34.2999992f));
		self.set (&qfields::pos2, glm::vec3 (-42.2000008f, 33.7999992f, 0.0f));
		return;
	}
	if (self->cnt == 1.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (-18.7000008f, 5.0999999f, 34.2999992f));
		self.set (&qfields::pos2, glm::vec3 (-54.7999992f, -12.6999998f, 0.0f));
		return;
	}
	if (self->cnt == 2.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (-3.9000001f, 9.60000038f, 12.8000002f));
		self.set (&qfields::pos2, glm::vec3 (-57.7000008f, -39.4000015f, 0.0f));
		return;
	}
	if (self->cnt == 3.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (-7.30000019f, 2.0f, 15.0f));
		self.set (&qfields::pos2, glm::vec3 (-54.7999992f, -7.0f, 0.0f));
		return;
	}
	if (self->cnt == 4.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (-10.1000004f, -9.80000019f, 13.3000002f));
		self.set (&qfields::pos2, glm::vec3 (-40.7999992f, 29.5f, 0.0f));
		return;
	}
	if (self->cnt == 5.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (-12.6000004f, 16.0f, 17.7999992f));
		self.set (&qfields::pos2, glm::vec3 (-40.7999992f, -42.2000008f, 0.0f));
		return;
	}
	if (self->cnt == 6.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (-15.3000002f, 3.0f, 25.7999992f));
		self.set (&qfields::pos2, glm::vec3 (-64.6999969f, -11.3000002f, 0.0f));
		return;
	}
	if (self->cnt == 7.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (-3.20000005f, 5.19999981f, 11.3000002f));
		self.set (&qfields::pos2, glm::vec3 (-56.2999992f, -52.0f, 0.0f));
		return;
	}
	if (self->cnt == 8.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (-1.39999998f, 15.3000002f, 14.0f));
		self.set (&qfields::pos2, glm::vec3 (-60.5f, -50.5999985f, 0.0f));
		return;
	}
	if (self->cnt == 9.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (-6.0999999f, 6.0f, 6.5999999f));
		self.set (&qfields::pos2, glm::vec3 (-57.7000008f, -52.0f, 0.0f));
		return;
	}
	if (self->cnt == 10.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (-11.0f, 14.1000004f, 21.6000004f));
		self.set (&qfields::pos2, glm::vec3 (-54.7999992f, -39.4000015f, 0.0f));
		return;
	}
	if (self->cnt == 11.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (-17.2000008f, 8.0f, 27.5f));
		self.set (&qfields::pos2, glm::vec3 (-47.7999992f, -15.5f, 0.0f));
		return;
	}
	if (self->cnt == 12.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (-16.1000004f, -5.5999999f, 20.8999996f));
		self.set (&qfields::pos2, glm::vec3 (-47.7999992f, 12.6999998f, 0.0f));
		return;
	}
	if (self->cnt == 13.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (-25.7000008f, -8.30000019f, 36.7000008f));
		self.set (&qfields::pos2, glm::vec3 (-42.2000008f, 12.6999998f, 0.0f));
		return;
	}
	if (self->cnt == 14.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (-14.5f, 21.2000008f, 31.3999996f));
		self.set (&qfields::pos2, glm::vec3 (-45.0f, -39.4000015f, 0.0f));
		return;
	}
	if (self->cnt == 15.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (-9.89999962f, 13.6999998f, 27.7000008f));
		self.set (&qfields::pos2, glm::vec3 (-40.7999992f, -46.4000015f, 0.0f));
		return;
	}
	if (self->cnt == 16.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (-8.39999962f, 15.8999996f, 20.2999992f));
		self.set (&qfields::pos2, glm::vec3 (-46.4000015f, -57.7000008f, 0.0f));
		return;
	}
	if (self->cnt == 17.0f)
	{
		self.set (&qfields::pos1, glm::vec3 (-19.5f, -6.0999999f, 27.1000004f));
		self.set (&qfields::pos2, glm::vec3 (-40.7999992f, 18.2999992f, 0.0f));
		return;
	}
	game::dprint (qstr::warning_unaccounted_for_spear, self->cnt, qstr::nl);
	self.set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::pos2, glm::vec3 (0.0f, 0.0f, 0.0f));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
