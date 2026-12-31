// cu_dev.cpp -- the game code of QuakeC's copper/cu_dev.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "gview/copper/cu_dev.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_dev.qc:213
void cu_dev_enemychain (Ent self)
{
	QCPP_FN (cu_dev_enemychain);
	float cu_i, t0;
	int cu_e;
	glm::vec3 cu_org;
	bi::makevectors (self->v_angle);
	cu_org = self->origin + self->view_ofs;
	bi::traceline (cu_org, cu_org + (G->v_forward * 8192.0f), 0.0f, self);
	cu_i = 0.0f;
	if ((G->trace_fraction < 1.0f) && G->trace_ent.bits ())
	{
		cu_e = G->trace_ent.ofs ();
		do
		{
			frame.loop ();
			t0 = bi::ftos (cu_i).bits ();
			qc::cu_bprint5 (game::Str (QI (t0)),
			                QS (": "),
			                E (cu_e)->classname,
			                QS (" at ~ "),
			                game::Str (QI (bi::vtos ((E (cu_e)->absmin + E (cu_e)->absmax) * 0.5f).bits ())));
			bi::bprint (QS ("\n"));
			cu_e = E (cu_e)->enemy.ofs ();
			cu_i = cu_i + 1.0f;
		} while (cu_e != G->trace_ent.ofs ());
	}
}

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
