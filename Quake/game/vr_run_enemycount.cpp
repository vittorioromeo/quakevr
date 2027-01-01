// vr_run_enemycount.cpp -- the game code of QuakeC's vr_run_enemycount.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg.h"
#include "decls/vr_run.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/vr_run_enemycount.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_run_enemycount.qc:24
float VR_RunEnemyCount_Copies (Ent self)
{
	QCPP_FN (VR_RunEnemyCount_Copies);
	float n = qbi::min_ (2.0f, qbi::rint (qvr::vr_run_enemycount.value));
	if (n <= 0.0f)
	{
		return 0.0f;
	}
	if (qc::VR_MonsterKind_Row (self->classname) < 0.0f || qc::VR_RunEnemyRandom_Crucified (self))
	{
		return 0.0f;
	}
	return n;
}

// vr_run_enemycount.qc:35
float VR_RunEnemyCount_Crowded (Ent self, glm::vec3 p, float half)
{
	QCPP_FN (VR_RunEnemyCount_Crowded);
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (QCPP_SNE (E (e)->vr_run_kind, QS ("")) && (e != self.ofs ()))
		{
			float row = qc::VR_MonsterKind_Row (E (e)->vr_run_kind);
			// float reach = half + 4 + ((row >= 0 && VR_MONSTER_KINDS[row].size == 1) ? 16 : 32);
			float reach = (half + 4.0f) +
			              (row >= 0.0f && F (g::VR_MONSTER_KINDS_ + game::arrayIndex ((row * 7.0f) + 2.0f, 903)) == 1.0f
			                   ? 16.0f
			                   : 32.0f);
			if ((qbi::fabs (E (e)->origin.x - p.x) < reach) && (qbi::fabs (E (e)->origin.y - p.y) < reach) &&
			    (qbi::fabs (E (e)->origin.z - p.z) < 88.0f))
			{
				return 1.0f;
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return 0.0f;
}

// vr_run_enemycount.qc:56
float VR_RunEnemyCount_NewTrigger (glm::vec3 o, glm::vec3 p, glm::vec3 mn, glm::vec3 mx)
{
	QCPP_FN (VR_RunEnemyCount_NewTrigger);
	float t1 = F (81444); // (read before written on a path: the VM's slot)
	int t = bi::nextent (G->world).ofs ();
	while (frame.turn () && t)
	{
		float t0 = E (t)->solid == qk::SOLID_TRIGGER;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (bi::substring (E (t)->classname, 0.0f, 8.0f).id (), QS ("trigger_"));
		}
		if (t0 && t1)
		{
			float atP = (((p.x + mn.x) < E (t)->absmax.x) && ((p.x + mx.x) > E (t)->absmin.x) &&
			             ((p.y + mn.y) < E (t)->absmax.y) && ((p.y + mx.y) > E (t)->absmin.y) &&
			             ((p.z + mn.z) < E (t)->absmax.z)) &&
			            (p.z + mx.z) > E (t)->absmin.z;
			t1 = E (t)->absmax.x;
			t0 = (o.x + mn.x) < t1;
			if (QI (t0))
			{
				t1 = (o.x + mx.x) > E (t)->absmin.x;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = (o.y + mn.y) < E (t)->absmax.y;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = (o.y + mx.y) > E (t)->absmin.y;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = (o.z + mn.z) < E (t)->absmax.z;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = (o.z + mx.z) > E (t)->absmin.z;
			}
			float atO = t0 && t1;
			if (atP && (!atO))
			{
				return 1.0f;
			}
		}
		t = bi::nextent (Ent (t)).ofs ();
	}
	return 0.0f;
}

// vr_run_enemycount.qc:80
float VR_RunEnemyCount_Fits (Ent self, glm::vec3 o, glm::vec3 p, float row, glm::vec3 bmn, glm::vec3 bmx)
{
	QCPP_FN (VR_RunEnemyCount_Fits);
	glm::vec3 mn = qc::VR_RunEnemyRandom_Mins (row);
	glm::vec3 mx = qc::VR_RunEnemyRandom_Maxs (row);
	// float move = VR_MONSTER_KINDS[row].move;
	float move = F (g::VR_MONSTER_KINDS_ + game::arrayIndex ((row * 7.0f) + 1.0f, 903));
	glm::vec3 up = glm::vec3 (0.0f, 0.0f, 1.0f);
	bi::tracebox (o + up, mn, mx, p + up, 1.0f, self);
	if ((G->trace_fraction < 1.0f) || G->trace_allsolid)
	{
		return 0.0f;
	}
	bi::tracebox (p + up, mn, mx, p + up, 0.0f, self);
	if (G->trace_startsolid || G->trace_allsolid)
	{
		return 0.0f;
	}
	if ((bmx.x > bmn.x) && (qvne (bmn, mn) || qvne (bmx, mx)))
	{
		bi::tracebox (p + up, bmn, bmx, p + up, 0.0f, self);
		if (G->trace_startsolid || G->trace_allsolid)
		{
			return 0.0f;
		}
	}
	if (qc::VR_RunEnemyCount_Crowded (self, p, mx.x) != 0.0f)
	{
		return 0.0f;
	}
	if (qc::VR_RunEnemyCount_NewTrigger (o, p, mn, mx) != 0.0f)
	{
		return 0.0f;
	}
	float here = bi::pointcontents (p);
	if (move == qk::RUN_ER_SWIM)
	{
		return (here == qk::CONTENT_WATER) && (bi::pointcontents (o) == qk::CONTENT_WATER);
	}
	if ((here == qk::CONTENT_LAVA) || (here == qk::CONTENT_SLIME) || (here == qk::CONTENT_SKY))
	{
		return 0.0f;
	}
	if (move == qk::RUN_ER_FLY)
	{
		return here == qk::CONTENT_EMPTY;
	}
	bi::tracebox (o + up, mn, mx, o - glm::vec3 (0.0f, 0.0f, 64.0f), 1.0f, self);
	float ofloor = G->trace_fraction < 1.0f ? G->trace_endpos.z : o.z;
	bi::tracebox (p + up, mn, mx, p - glm::vec3 (0.0f, 0.0f, 64.0f), 1.0f, self);
	if (((G->trace_fraction >= 1.0f) || (G->trace_plane_normal.z < 0.699999988f)) ||
	    qbi::fabs (G->trace_endpos.z - ofloor) > 24.0f)
	{
		return 0.0f;
	}
	float feet = bi::pointcontents (G->trace_endpos + (glm::vec3 (0.0f, 0.0f, 1.0f) * (mn.z + 2.0f)));
	return (feet != qk::CONTENT_LAVA) && (feet != qk::CONTENT_SLIME);
}

// vr_run_enemycount.qc:116
float VR_RunEnemyCount_Place (Ent self, float k, Ent orig)
{
	QCPP_FN (VR_RunEnemyCount_Place);
	float row = qc::VR_MonsterKind_Row (self->classname);
	if (row < 0.0f)
	{
		return 0.0f;
	}
	glm::vec3 o = self->origin;
	glm::vec3 mx = qc::VR_RunEnemyRandom_Maxs (row);
	float step = (mx.x * 2.0f) + 16.0f;
	qc::VR_RunEnemyRandom_Seed (self, 50.0f + k);
	float a0 = (qc::VR_RunEnemyRandom_Roll () * 360.0f) + ((k - 1.0f) * 180.0f);
	float ring = 1.0f;
	while (frame.turn () && (ring <= 2.0f))
	{
		float i = 0.0f;
		while (frame.turn () && (i < 8.0f))
		{
			glm::vec3 ang = glm::vec3 (0.0f, 0.0f, 0.0f);
			ang.y = (a0 + (i * 45.0f)) + ((ring - 1.0f) * 22.5f);
			bi::makevectors (ang);
			glm::vec3 p = o + ((G->v_forward * step) * ring);
			if (qc::VR_RunEnemyCount_Fits (self, o, p, row, E (orig)->mins, E (orig)->maxs) != 0.0f)
			{
				self.set (&qfields::origin, p);
				self.set (&qfields::vr_run_copy, k);
				self.set (&qfields::target, QS (""));
				self.set (&qfields::killtarget, QS (""));
				self.set (&qfields::cu_target2, QS (""));
				self.set (&qfields::cu_target3, QS (""));
				self.set (&qfields::cu_target4, QS (""));
				qc::AD_ForgetDeathTarget (self);
				return 1.0f;
			}
			i = i + 1.0f;
		}
		ring = ring + 1.0f;
	}
	bi::dprint (bi::sprintf (QS ("Enemy Count: no room for copy %g of %s at %v\n"), k, self->classname.bits (), o));
	return 0.0f;
}

// vr_run_enemycount.qc:156
void VR_Run_MonsterCopied (Ent self)
{
	QCPP_FN (VR_Run_MonsterCopied);
	// (AD's start later: their box set then)
	if (self->solid == qk::SOLID_NOT || self->size.x <= 0.0f)
	{
		return;
	}
	bi::tracebox (self->origin + glm::vec3 (0.0f, 0.0f, 1.0f),
	              self->mins,
	              self->maxs,
	              self->origin + glm::vec3 (0.0f, 0.0f, 1.0f),
	              0.0f,
	              self);
	if (G->trace_startsolid != 0.0f)
	{
		G->vr_run_ec_spawnsolid = G->vr_run_ec_spawnsolid + 1.0f;
		bi::dprint (bi::sprintf (QS ("Enemy Count: copy %g of %s spawned in solid at %v (its box %v %v, in %s)\n"),
		                         self->vr_run_copy,
		                         self->classname.bits (),
		                         self->origin,
		                         self->mins,
		                         self->maxs,
		                         E (G->trace_ent)->classname.bits ()));
	}
}

// What looks like a monster and is none of the level's count: a body its map lays out (misc_corpse), and in the
// re-release's campaigns a ghost, and a crucified zombie as long as it hangs (monster_add_to_counter, VR_Cruc_TearOff).
static bool neverCounted (Ent e)
{
	QCPP_VM ();
	if (e->vr_corpse_placed != 0.0f || QCPP_SEQ (e->classname, QS ("monster_ghost")))
	{
		return true;
	}
	return qc::MG_WorldCampaign () && QCPP_SEQ (e->classname, QS ("monster_zombie")) && ((int)e->spawnflags & 1) != 0 &&
	       ((int)e->flags & (int)qk::FL_MONSTER) == 0;
}

// Counted already, and nothing of a monster yet: Chthon and a lava man until a trigger wakes them.
static bool waitsToRise (Ent e)
{
	QCPP_VM ();
	return e->use == game::Fn (fnum::boss_awake) || e->use == game::Fn (fnum::lavaman_awake);
}

// vr_run_enemycount.qc:172
float VR_RunEnemyCount_Check (float xCount)
{
	QCPP_FN (VR_RunEnemyCount_Check);
	float ok = 1.0f;
	float copyable = 0.0f;
	float copies = 0.0f;
	float alive = 0.0f;
	// (the map's own monsters in solid by the same test)
	float stuckOwn = 0.0f;
	// (... of those, the swapped ones: the unswapped stand where the map put them, a crucified
	float stuckSwapped = 0.0f;
	float stuckCopies = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (QCPP_SEQ (E (e)->classname, QS ("vr_spawner")))
		{
			// (a Copper map's, with its monster's keys: the one it holds is there itself, the rest as they are counted)
			alive = alive + (E (e)->count > 1.0f ? E (e)->count - 1.0f : -1.0f);
			e = bi::nextent (Ent (e)).ofs ();
			continue;
		}
		if (neverCounted (Ent (e)))
		{
			e = bi::nextent (Ent (e)).ofs ();
			continue;
		}
		float t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		float t1 = E (e)->MG_deferred;
		if (t0 || t1 || waitsToRise (Ent (e)) ||
		    (QCPP_SEQ (bi::substring (E (e)->classname, 0.0f, 8.0f).id (), QS ("monster_")) && (E (e)->health > 0.0f)))
		{
			// (a monster still to come: one in a closet, a trigger-spawned one)
			alive = alive + 1.0f;
		}
		else
		{
			if (QCPP_SNE (E (e)->vr_run_mapclass, QS ("")) && (qc::VR_MonsterKind_Row (E (e)->vr_run_kind) >= 0.0f) &&
			    (E (e)->health <= 0.0f))
			{
				// (the checks run as the map starts, before any fight)
				ok = 0.0f;
				bi::dprint (
				    bi::sprintf (QS ("vr_run_enemies_check: %s (%s, copy %g) at %v dead at the start: health %g, its enemy %s at %v\n"),
				                 E (e)->classname.bits (),
				                 E (e)->vr_run_mapclass.bits (),
				                 E (e)->vr_run_copy,
				                 E (e)->origin,
				                 E (e)->health,
				                 E (E (e)->enemy)->classname.bits (),
				                 E (QI (E (e)->enemy.bits ()))->origin));
			}
		}
		if (QCPP_SNE (E (e)->vr_run_mapclass, QS ("")) && !E (e)->vr_run_copy &&
		    (qc::VR_MonsterKind_Row (E (e)->vr_run_kind) >= 0.0f) &&
		    !(QCPP_SEQ (E (e)->vr_run_mapclass, QS ("monster_zombie")) && (float)((int)E (e)->spawnflags & (int)1.0f)))
		{
			copyable = copyable + 1.0f;
		}
		float stuck = 0.0f;
		if (QCPP_SNE (E (e)->vr_run_mapclass, QS ("")) && (E (e)->health > 0.0f) && !E (e)->MG_deferred &&
		    (E (e)->solid != qk::SOLID_NOT))
		{
			bi::tracebox (E (e)->origin + glm::vec3 (0.0f, 0.0f, 1.0f),
			              E (e)->mins,
			              E (e)->maxs,
			              E (e)->origin + glm::vec3 (0.0f, 0.0f, 1.0f),
			              1.0f,
			              Ent (e));
			stuck = G->trace_startsolid;
			if (stuck != 0.0f)
			{
				if (E (e)->vr_run_copy != 0.0f)
				{
					stuckCopies = stuckCopies + 1.0f;
				}
				else
				{
					stuckOwn = stuckOwn + 1.0f;
				}
			}
			if (stuck && !E (e)->vr_run_copy && QCPP_SNE (E (e)->vr_run_mapclass, QI (E (e)->vr_run_kind.bits ())))
			{
				stuckSwapped = stuckSwapped + 1.0f;
			}
			if (stuck && !E (e)->vr_run_copy)
			{
				bi::dprint (bi::sprintf (QS ("vr_run_enemies_check: %s (the map's %s) at %v in solid, its box %v %v\n"),
				                         E (e)->classname.bits (),
				                         E (e)->vr_run_mapclass.bits (),
				                         E (e)->origin,
				                         E (e)->mins,
				                         E (e)->maxs));
			}
		}
		if (E (e)->vr_run_copy != 0.0f)
		{
			copies = copies + 1.0f;
			float near_ = 0.0f;
			int o = bi::nextent (G->world).ofs ();
			while (frame.turn () && QF (o) && (!near_))
			{
				near_ = !E (o)->vr_run_copy && QCPP_SEQ (E (o)->vr_run_kind, QI (E (e)->vr_run_kind.bits ())) &&
				        (qbi::vlen (E (o)->origin - E (e)->origin) < 400.0f);
				o = bi::nextent (Ent (o)).ofs ();
			}
			const bool fires = QCPP_SNE (E (e)->target, QS ("")) || QCPP_SNE (E (e)->killtarget, QS ("")) ||
			                   qc::VR_CU_MoreTargets (Ent (e));
			if (!near_ || stuck || fires)
			{
				if (!near_ || fires)
				{
					ok = 0.0f;
				}
				bi::dprint (
				    bi::sprintf (QS ("vr_run_enemies_check: copy %s at %v: beside its kind %g, stuck %g, target \"%s\"\n"),
				                 E (e)->vr_run_kind.bits (),
				                 E (e)->origin,
				                 near_,
				                 stuck,
				                 E (e)->target.bits ()));
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (stuckCopies > (1.0f + ((stuckSwapped * copies) / qbi::max_ (1.0f, copyable))))
	{
		ok = 0.0f;
		bi::dprint (bi::sprintf (QS ("vr_run_enemies_check: %g copies in solid (the map's swapped ones: %g)\n"),
		                         stuckCopies,
		                         stuckSwapped));
	}
	if (G->vr_run_ec_spawnsolid > 0.0f)
	{
		ok = 0.0f;
	}
	bi::dprint (bi::sprintf (QS ("vr_run_enemies_check: %g copies spawned in solid\n"), G->vr_run_ec_spawnsolid));
	float want = copyable * qbi::min_ (2.0f, xCount);
	if (xCount <= 0.0f ? QI (copies != 0.0f) : QI ((copies > want) || (copies < (want * 0.600000024f))))
	{
		ok = 0.0f;
		bi::dprint (
		    bi::sprintf (QS ("vr_run_enemies_check: %g copies of %g monsters at enemy count %g\n"), copies, copyable, xCount));
	}
	if (!G->killed_monsters && !qc::AD_Rules () && (G->total_monsters != alive))
	{
		ok = 0.0f;
		bi::dprint (
		    bi::sprintf (QS ("vr_run_enemies_check: total_monsters %g, %g monsters there\n"), G->total_monsters, alive));
	}
	bi::dprint (
	    bi::sprintf (QS ("vr_run_enemies_check: %g copies of %g monsters (%g there, total_monsters %g; in solid: %g of the map's own, %g swapped, %g copies)\n"),
	                 copies,
	                 copyable,
	                 alive,
	                 G->total_monsters,
	                 stuckOwn,
	                 stuckSwapped,
	                 stuckCopies));
	return ok;
}

// vr_run_enemycount.qc:266
float VR_RunEnemyCount_Chains ()
{
	QCPP_FN (VR_RunEnemyCount_Chains);
	float t0;
	int ternary;
	float links = 0.0f;
	float uses = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (!QI (E (e)->vr_run_copy))
		{
			t0 = QCPP_SNE (E (e)->target, QS (""));
			if (QI (t0))
			{
				bi::find (G->world, fld::targetname, E (e)->target);
			}
			if (t0 && F (OFS_RETURN))
			{
				links = links + 1.0f;
			}
			t0 = QCPP_SNE (E (e)->killtarget, QS (""));
			if (QI (t0))
			{
				bi::find (G->world, fld::targetname, E (e)->killtarget);
			}
			if (t0 && F (OFS_RETURN))
			{
				links = links + 1.0f;
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	e = bi::find (G->world, fld::classname, QS ("trigger_counter")).ofs ();
	while (frame.turn () && e)
	{
		if (QI (QCPP_SNE (E (e)->targetname, QS (""))))
		{
			t0 = bi::find (G->world, fld::target, E (e)->targetname).bits ();
			ternary = QI (t0);
		}
		else
		{
			ternary = G->world.ofs ();
		}
		int o = ternary;
		while (frame.turn () && o)
		{
			uses = uses + 1.0f;
			o = bi::find (Ent (o), fld::target, E (e)->targetname).ofs ();
		}
		e = bi::find (Ent (e), fld::classname, QS ("trigger_counter")).ofs ();
	}
	bi::dprint (bi::sprintf (QS ("vr_run_enemies_check: chains %g links, %g counter uses\n"), links, uses));
	return (links * 1000.0f) + uses;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
