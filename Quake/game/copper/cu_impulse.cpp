// cu_impulse.cpp -- the game code of QuakeC's copper/cu_impulse.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "gview/copper/cu_impulse.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_impulse.qc:62
void cu_Cheat_Genocide ()
{
	QCPP_FN (cu_Cheat_Genocide);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	int cu_t = bi::nextent (G->world).ofs ();
	while (frame.turn () && (cu_t != G->world.ofs ()))
	{
		if ((float)((int)E (cu_t)->cu_customflags & (int)qk::cu_CFL_SPAWNER) != 0.0f)
		{
			Ent (cu_t).set (&qfields::classname, QS ("trigger_relay"));
			Ent (cu_t).set (&qfields::count, 0.0f);
			Ent (cu_t).set (&qfields::use, game::Fn (fnum::cu_trigger_relay_use));
			Ent (cu_t).set (&qfields::spawnflags, 0.0f);
		}
		cu_t = bi::nextent (Ent (cu_t)).ofs ();
	}
	cu_t = bi::nextent (G->world).ofs ();
	while (frame.turn () && (cu_t != G->world.ofs ()))
	{
		if ((float)((int)E (cu_t)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			float t0 = E (cu_t)->think == game::Fn (fnum::cu_mon_spawner_tryspawn);
			if (!QI (t0))
			{
				t1 = E (cu_t)->modelindex == 0.0f;
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				t1 = QCPP_SEQ (E (cu_t)->classname, game::Str {});
			}
			if (t0 || t1)
			{
				bi::remove (Ent (cu_t));
				// waurgh
			}
			else
			{
				qc::cu_T_Damage (Ent (cu_t), G->self, G->self, E (cu_t)->health, qk::cu_DMGTYPE_SCRIPT);
			}
		}
		cu_t = bi::nextent (Ent (cu_t)).ofs ();
	}
}

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
