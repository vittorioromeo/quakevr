// vr_run_promote_test.cpp -- Promote Humanoids' check (runpreset2; the engine's vr_run_promote_check, vr_runsetup.cpp):
// the running map's humanoids as the run's Promote Humanoids spawned them.
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_run.h"
#include "decls/vr.h"
#include "gview/vr_run_promote_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"

#ifdef QVR_TESTS

namespace
{
namespace promotetest
{
constexpr const char* rungClass[] = {"monster_army", "monster_enforcer", "monster_knight", "monster_hell_knight"};

[[nodiscard]] int rungOf (game::Str className)
{
	for (int r = 0; r < 4; r++)
	{
		if (!ZA_STRCMP (className.c_str (), rungClass[r]))
		{
			return r;
		}
	}
	return -1;
}
} // namespace promotetest
} // namespace

namespace qc
{

// VR_Run_PromoteCheck(setting): each map monster (not Enemy Count's copies) as Promote Humanoids left it: with the
// setting off none promoted; on, some (e1m1 on Extreme), each its map kind (after Randomized Enemies' swap) a step or
// more up the ladder, the armed ones' vr_run_promo their old kind and their gun the one that kind rolls at their place
// (VR_AGR_Pick on their seed, as VR_AGR_Resolve rolled it; the native gun without the variety). Returns a hash of the
// promotions (kind and place: the same seed, the same hash), or -1 when a check failed.
float VR_Run_PromoteCheck (float setting, float, float)
{
	QCPP_VM ();
	int humanoids = 0, promoted = 0, steps = 0, armedKept = 0, bad = 0;
	float hash = 0.0f;
	for (game::Ent e = game::bi::nextent (G->world); e; e = game::bi::nextent (e))
	{
		if (e->vr_run_mapclass.empty () || e->vr_run_copy != 0.0f || e->health <= 0.0f)
		{
			continue;
		}
		const int kind = promotetest::rungOf (e->vr_run_kind);
		const int promo = static_cast<int> (e->vr_run_promo);
		if (kind < 0)
		{
			if (promo != 0)
			{
				Con_Printf ("runpromote: FAIL %s (not a humanoid) marked promoted (%d)\n", e->vr_run_kind.c_str (), promo);
				bad++;
			}
			continue;
		}
		humanoids++;
		if (promo == 0)
		{
			continue;
		}
		// (vr_run_promo: its old kind + 1, negative for an unarmed one: Quake's own, no gun to keep)
		const bool marked = promo > 0;
		const int was = (marked ? promo : -promo) - 1;
		const bool armed = e->vr_ag != 0.0f;
		promoted++;
		// (its kind, its old kind and its entity: a save keeps the numbers, the monsters move)
		hash = qc::VR_AGR_Mod (hash * 31.0f + static_cast<float> (kind * 7 + (was + 1)) +
		                           static_cast<float> ((e.ofs () / static_cast<int> (sizeof (float))) % 1009),
		                       1000003.0f);
		if (setting == 0.0f || was < 0 || was >= kind || marked != armed)
		{
			Con_Printf ("runpromote: FAIL %s at %.0f %.0f: promoted (from %d) with the setting %g, or armed %d not as marked\n",
			            e->vr_run_kind.c_str (),
			            e->origin.x,
			            e->origin.y,
			            was,
			            setting,
			            armed ? 1 : 0);
			bad++;
			continue;
		}
		steps += kind - was;
		if (!marked)
		{
			Con_Printf ("runpromote: %s -> %s (unarmed: Quake's own) at %.0f %.0f\n",
			            promotetest::rungClass[was],
			            e->vr_run_kind.c_str (),
			            e->origin.x,
			            e->origin.y);
			continue;
		}
		// The gun its old kind rolls here.
		float want = qc::VR_AGR_NativeOf (static_cast<float> (was));
		if (qc::VR_AGR_Varied () != 0.0f)
		{
			qc::VR_AGR_Pick (static_cast<float> (was), e->vr_agr_seed);
			want = G->vr_agr_code;
		}
		const bool kept = e->vr_ag_code == want && e->vr_ag_kind == static_cast<float> (kind) && e->vr_agr_pending == 0.0f;
		armedKept += kept ? 1 : 0;
		bad += kept ? 0 : 1;
		Con_Printf ("runpromote: %s%s -> %s at %.0f %.0f holding %s (code %g, its old kind's %g)\n",
		            kept ? "" : "FAIL ",
		            promotetest::rungClass[was],
		            e->vr_run_kind.c_str (),
		            e->origin.x,
		            e->origin.y,
		            e->vr_ag_prop ? e->vr_ag_prop->netname.c_str () : "nothing",
		            e->vr_ag_code,
		            want);
	}
	// (on: some promoted where there are enough to roll: a few humanoids, Randomized Enemies' leftovers, may all stay)
	const bool some = setting == 0.0f ? promoted == 0 : promoted > 0 || humanoids < 6;
	Con_Printf (
	    "runpromote: setting %g: %d humanoids, %d promoted (%d steps), %d armed ones holding their old kind's gun, "
	    "%d wrong\n",
	    setting,
	    humanoids,
	    promoted,
	    steps,
	    armedKept,
	    bad);
	return some && bad == 0 ? hash : -1.0f;
}

} // namespace qc

namespace qct
{
void VR_Run_PromoteCheck ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Run_PromoteCheck (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
} // namespace qct

#endif
