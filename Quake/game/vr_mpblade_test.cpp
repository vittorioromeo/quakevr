// vr_mpblade_test.cpp -- two fixtures for mp_test.py. The clients still have to thrust,
// walk, grip and release via their own inputs. No local player is needed on the server.
#include "game_rt.h"
#include "game_ent.h"
#include "game_fields.h"
#include "decls/vr.h"
#include "decls/vr_embed.h"
#include "decls/vr_melee.h"
#include "gview/vr_mpblade_test.h"
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "vr/vr_progs.hpp"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS
namespace mpblade
{
using game::Ent;

void test_f ()
{
	const int n = Q_atoi (Cmd_Argv (1));
	if (!sv.active || n < 1 || n > svs.maxclients || !svs.clients[n - 1].spawned)
		return;
	const qvr::progs::ServerVm vm;
	const auto* G = &game::glob<QG_VIEW> ();
	const Ent p (EDICT_TO_PROG (EDICT_NUM (n)));
	const game::SelfScope scope (p);
	switch (Q_atoi (Cmd_Argv (2)))
	{
		case 1:
			qc::VR_EH_Give (p, WID_SWORD, 0.0f);
			qc::VR_EP_Crate (2.0f, 44.0f); // same heavy crate as flatembedwalk
			break;
		case 2:
			if (qc::VR_Skewer_HasBlade (p, 1.0f) && qc::VR_Melee_Line (p, 1.0f, qc::VR_Melee_Thing (p, 1.0f)))
			{
				const glm::vec3 way = qbi::normalize (G->vr_mline_far - G->vr_mline_grip);
				const glm::vec3 at = G->vr_mline_far - way * 2.0f;
				p.set (&qfields::mh_far, G->vr_mline_far);
				p.set (&qfields::mh_grip, G->vr_mline_grip);
				const Ent gib = qc::VR_AS_Gib (p, p, at, 0.0f);
				qc::VR_Skewer_Blow (p, 1.0f, p, gib, at, way, 10.0f, -1.0f);
			}
			break;
	}
	const Ent blade = qc::VR_EH_Blade (p);
	int item = 0;
	float grip = 0.f;
	glm::vec3 point {};
	for (int i = svs.maxclients + 1; i < qcvm->num_edicts; ++i)
	{
		auto* ed = EDICT_NUM (i);
		if (ed->free)
			continue;
		const Ent g (EDICT_TO_PROG (ed));
		if (g->vr_skewer_p != p)
			continue;
		point = g->vr_skewer_c;
		grip = g->vr_skewer_grip;
		item = i;
		break;
	}
	Con_Printf ("mp_blade: held=%d past=%.2f seen=%.2f eye=%.2f item=%d grip=%.0f x=%.2f y=%.2f z=%.2f\n",
	            blade != G->world,
	            p->vr_embed_armpast.y,
	            qbi::vlen (p->vr_embed_armseenmain),
	            qbi::vlen (p->vr_embed_armeye),
	            item,
	            grip,
	            point.x,
	            point.y,
	            point.z);
}
} // namespace mpblade
#endif // QVR_TESTS
