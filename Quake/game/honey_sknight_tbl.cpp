// honey_sknight_tbl.cpp -- the game code of QuakeC's honey_sknight_tbl.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "gview/honey_sknight_tbl.h"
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
	// if(self.cnt == 0){
	if (self->cnt == 0.0f)
	{
		// self.pos1 = '-19.9 -17.3  34.3';
		self.set (&qfields::pos1, glm::vec3 (-19.8999996f, -17.2999992f, 34.2999992f));
		// self.pos2 = '-42.2  33.8   0.0';
		self.set (&qfields::pos2, glm::vec3 (-42.2000008f, 33.7999992f, 0.0f));
		// return;
		return;
	}
	// }else if(self.cnt == 1){
	if (self->cnt == 1.0f)
	{
		// self.pos1 = '-18.7   5.1  34.3';
		self.set (&qfields::pos1, glm::vec3 (-18.7000008f, 5.0999999f, 34.2999992f));
		// self.pos2 = '-54.8 -12.7   0.0';
		self.set (&qfields::pos2, glm::vec3 (-54.7999992f, -12.6999998f, 0.0f));
		// return;
		return;
	}
	// }else if(self.cnt == 2){
	if (self->cnt == 2.0f)
	{
		// self.pos1 = '-3.9   9.6  12.8';
		self.set (&qfields::pos1, glm::vec3 (-3.9000001f, 9.60000038f, 12.8000002f));
		// self.pos2 = '-57.7 -39.4   0.0';
		self.set (&qfields::pos2, glm::vec3 (-57.7000008f, -39.4000015f, 0.0f));
		// return;
		return;
	}
	// }else if(self.cnt == 3){
	if (self->cnt == 3.0f)
	{
		// self.pos1 = '-7.3   2.0  15.0';
		self.set (&qfields::pos1, glm::vec3 (-7.30000019f, 2.0f, 15.0f));
		// self.pos2 = '-54.8  -7.0   0.0';
		self.set (&qfields::pos2, glm::vec3 (-54.7999992f, -7.0f, 0.0f));
		// return;
		return;
	}
	// }else if(self.cnt == 4){
	if (self->cnt == 4.0f)
	{
		// self.pos1 = '-10.1  -9.8  13.3';
		self.set (&qfields::pos1, glm::vec3 (-10.1000004f, -9.80000019f, 13.3000002f));
		// self.pos2 = '-40.8  29.5   0.0';
		self.set (&qfields::pos2, glm::vec3 (-40.7999992f, 29.5f, 0.0f));
		// return;
		return;
	}
	// }else if(self.cnt == 5){
	if (self->cnt == 5.0f)
	{
		// self.pos1 = '-12.6  16.0  17.8';
		self.set (&qfields::pos1, glm::vec3 (-12.6000004f, 16.0f, 17.7999992f));
		// self.pos2 = '-40.8 -42.2   0.0';
		self.set (&qfields::pos2, glm::vec3 (-40.7999992f, -42.2000008f, 0.0f));
		// return;
		return;
	}
	// }else if(self.cnt == 6){
	if (self->cnt == 6.0f)
	{
		// self.pos1 = '-15.3   3.0  25.8';
		self.set (&qfields::pos1, glm::vec3 (-15.3000002f, 3.0f, 25.7999992f));
		// self.pos2 = '-64.7 -11.3   0.0';
		self.set (&qfields::pos2, glm::vec3 (-64.6999969f, -11.3000002f, 0.0f));
		// return;
		return;
	}
	// }else if(self.cnt == 7){
	if (self->cnt == 7.0f)
	{
		// self.pos1 = '-3.2   5.2  11.3';
		self.set (&qfields::pos1, glm::vec3 (-3.20000005f, 5.19999981f, 11.3000002f));
		// self.pos2 = '-56.3 -52.0   0.0';
		self.set (&qfields::pos2, glm::vec3 (-56.2999992f, -52.0f, 0.0f));
		// return;
		return;
	}
	// }else if(self.cnt == 8){
	if (self->cnt == 8.0f)
	{
		// self.pos1 = '-1.4  15.3  14.0';
		self.set (&qfields::pos1, glm::vec3 (-1.39999998f, 15.3000002f, 14.0f));
		// self.pos2 = '-60.5 -50.6   0.0';
		self.set (&qfields::pos2, glm::vec3 (-60.5f, -50.5999985f, 0.0f));
		// return;
		return;
	}
	// }else if(self.cnt == 9){
	if (self->cnt == 9.0f)
	{
		// self.pos1 = '-6.1   6.0   6.6';
		self.set (&qfields::pos1, glm::vec3 (-6.0999999f, 6.0f, 6.5999999f));
		// self.pos2 = '-57.7 -52.0   0.0';
		self.set (&qfields::pos2, glm::vec3 (-57.7000008f, -52.0f, 0.0f));
		// return;
		return;
	}
	// }else if(self.cnt == 10){
	if (self->cnt == 10.0f)
	{
		// self.pos1 = '-11.0  14.1  21.6';
		self.set (&qfields::pos1, glm::vec3 (-11.0f, 14.1000004f, 21.6000004f));
		// self.pos2 = '-54.8 -39.4   0.0';
		self.set (&qfields::pos2, glm::vec3 (-54.7999992f, -39.4000015f, 0.0f));
		// return;
		return;
	}
	// }else if(self.cnt == 11){
	if (self->cnt == 11.0f)
	{
		// self.pos1 = '-17.2   8.0  27.5';
		self.set (&qfields::pos1, glm::vec3 (-17.2000008f, 8.0f, 27.5f));
		// self.pos2 = '-47.8 -15.5   0.0';
		self.set (&qfields::pos2, glm::vec3 (-47.7999992f, -15.5f, 0.0f));
		// return;
		return;
	}
	// }else if(self.cnt == 12){
	if (self->cnt == 12.0f)
	{
		// self.pos1 = '-16.1  -5.6  20.9';
		self.set (&qfields::pos1, glm::vec3 (-16.1000004f, -5.5999999f, 20.8999996f));
		// self.pos2 = '-47.8  12.7   0.0';
		self.set (&qfields::pos2, glm::vec3 (-47.7999992f, 12.6999998f, 0.0f));
		// return;
		return;
	}
	// }else if(self.cnt == 13){
	if (self->cnt == 13.0f)
	{
		// self.pos1 = '-25.7  -8.3  36.7';
		self.set (&qfields::pos1, glm::vec3 (-25.7000008f, -8.30000019f, 36.7000008f));
		// self.pos2 = '-42.2  12.7   0.0';
		self.set (&qfields::pos2, glm::vec3 (-42.2000008f, 12.6999998f, 0.0f));
		// return;
		return;
	}
	// }else if(self.cnt == 14){
	if (self->cnt == 14.0f)
	{
		// self.pos1 = '-14.5  21.2  31.4';
		self.set (&qfields::pos1, glm::vec3 (-14.5f, 21.2000008f, 31.3999996f));
		// self.pos2 = '-45.0 -39.4   0.0';
		self.set (&qfields::pos2, glm::vec3 (-45.0f, -39.4000015f, 0.0f));
		// return;
		return;
	}
	// }else if(self.cnt == 15){
	if (self->cnt == 15.0f)
	{
		// self.pos1 = '-9.9  13.7  27.7';
		self.set (&qfields::pos1, glm::vec3 (-9.89999962f, 13.6999998f, 27.7000008f));
		// self.pos2 = '-40.8 -46.4   0.0';
		self.set (&qfields::pos2, glm::vec3 (-40.7999992f, -46.4000015f, 0.0f));
		// return;
		return;
	}
	// }else if(self.cnt == 16){
	if (self->cnt == 16.0f)
	{
		// self.pos1 = '-8.4  15.9  20.3';
		self.set (&qfields::pos1, glm::vec3 (-8.39999962f, 15.8999996f, 20.2999992f));
		// self.pos2 = '-46.4 -57.7   0.0';
		self.set (&qfields::pos2, glm::vec3 (-46.4000015f, -57.7000008f, 0.0f));
		// return;
		return;
	}
	// }else if(self.cnt == 17){
	if (self->cnt == 17.0f)
	{
		// self.pos1 = '-19.5  -6.1  27.1';
		self.set (&qfields::pos1, glm::vec3 (-19.5f, -6.0999999f, 27.1000004f));
		// self.pos2 = '-40.8  18.3   0.0';
		self.set (&qfields::pos2, glm::vec3 (-40.7999992f, 18.2999992f, 0.0f));
		// return;
		return;
	}
	// dprint("WARNING: Unaccounted for spear: #");
	// dprint(ftos(self.cnt));
	// dprint(".\n");
	game::dprint (qstr::warning_unaccounted_for_spear, self->cnt, qstr::nl);
	// self.pos1 = '0 0 0';
	self.set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.pos2 = '0 0 0';
	self.set (&qfields::pos2, glm::vec3 (0.0f, 0.0f, 0.0f));
	// return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void sknight_spearpos_init ()
{
	float* const qg = qcvm->globals;
	qc::sknight_spearpos_init (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
