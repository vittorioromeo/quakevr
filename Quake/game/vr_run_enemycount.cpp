// vr_run_enemycount.cpp -- the game code of QuakeC's vr_run_enemycount.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_run.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/vr_run_enemycount.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int VR_MONSTER_KINDS_ = 12481;
} // namespace g
namespace fld
{
constexpr int target = 90;
constexpr int targetname = 91;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RunEnemyCount_Copies = 2999;
constexpr int VR_RunEnemyCount_Crowded = 3000;
constexpr int VR_RunEnemyCount_NewTrigger = 3001;
constexpr int VR_RunEnemyCount_Fits = 3002;
constexpr int VR_RunEnemyCount_Place = 3003;
constexpr int VR_Run_MonsterCopied = 3004;
constexpr int VR_RunEnemyCount_Check = 3005;
constexpr int VR_RunEnemyCount_Chains = 3006;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enemy_count_copy_g_of_s {57214}; // "Enemy Count: copy %g of %s spawned in solid at %v (its bo..."
constexpr game::StrImm enemy_count_no_room_for_copy {57213}; // "Enemy Count: no room for copy %g of %s at %v\n"
constexpr game::StrImm monster {57159}; // "monster_"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm trigger {57212}; // "trigger_"
constexpr game::StrImm trigger_counter {57223}; // "trigger_counter"
constexpr game::StrImm vr_run_enemies_check_chains_g {57224}; // "vr_run_enemies_check: chains %g links, %g counter uses\n"
constexpr game::StrImm vr_run_enemies_check_copy_s {57217}; // "vr_run_enemies_check: copy %s at %v: beside its kind %g, ..."
constexpr game::StrImm vr_run_enemies_check_g_copies {57218}; // "vr_run_enemies_check: %g copies in solid (the map's swapp..."
constexpr game::StrImm vr_run_enemies_check_g_copies_2 {57219}; // "vr_run_enemies_check: %g copies spawned in solid\n"
constexpr game::StrImm vr_run_enemies_check_g_copies_3 {57220}; // "vr_run_enemies_check: %g copies of %g monsters at enemy c..."
constexpr game::StrImm vr_run_enemies_check_g_copies_4 {57222}; // "vr_run_enemies_check: %g copies of %g monsters (%g there,..."
constexpr game::StrImm vr_run_enemies_check_s_s {57215}; // "vr_run_enemies_check: %s (%s, copy %g) at %v dead at the ..."
constexpr game::StrImm vr_run_enemies_check_s_the {57216}; // "vr_run_enemies_check: %s (the map's %s) at %v in solid, i..."
constexpr game::StrImm vr_run_enemies_check_total_monsters {57221}; // "vr_run_enemies_check: total_monsters %g, %g monsters there\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_run_enemycount.qc:24
float VR_RunEnemyCount_Copies (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyCount_Copies);
	float n;
	// float n = min(2, rint(cvar_hget(cvarh_vr_run_enemycount)));
	n = qbi::min_ (2.0f, qbi::rint (qbi::cvar_hget (G->cvarh_vr_run_enemycount)));
	// if(n <= 0) return 0;
	if (n <= 0.0f)
	{
		return 0.0f;
	}
	// if(VR_MonsterKind_Row(self.classname) < 0 || VR_RunEnemyRandom_Crucified(self)) return 0;
	if (qc::VR_MonsterKind_Row (self->classname) < 0.0f || qc::VR_RunEnemyRandom_Crucified (self))
	{
		return 0.0f;
	}
	// return n;
	return n;
}

// vr_run_enemycount.qc:35
float VR_RunEnemyCount_Crowded (Ent self, glm::vec3 p, float half)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyCount_Crowded);
	float row, reach, ternary, t1;
	int e, t0;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.vr_run_kind != "" && e != self)
		if (QCPP_SNE (E (e)->vr_run_kind, qstr::empty) && (e != self.ofs ()))
		{
			// float row = VR_MonsterKind_Row(e.vr_run_kind);
			row = qc::VR_MonsterKind_Row (E (e)->vr_run_kind);
			// float reach = half + 4 + ((row >= 0 && VR_MONSTER_KINDS[row].size == 1) ? 16 : 32);
			t0 = QI (half + 4.0f);
			t1 = row >= 0.0f && F (g::VR_MONSTER_KINDS_ + game::arrayIndex ((row * 7.0f) + 2.0f, 903)) == 1.0f;
			if (QI (t1))
			{
				ternary = 16.0f;
			}
			else
			{
				ternary = 32.0f;
			}
			reach = QF (t0) + ternary;
			// if(fabs(e.origin_x - p_x) < reach && fabs(e.origin_y - p_y) < reach && fabs(e.origin_z - p_z) < 88)
			t0 = QI (qbi::fabs (E (e)->origin.x - p.x) < reach);
			if (t0)
			{
				t1 = qbi::fabs (E (e)->origin.y - p.y) < reach;
			}
			t0 = QI (QF (t0) && t1);
			if (t0)
			{
				t1 = qbi::fabs (E (e)->origin.z - p.z) < 88.0f;
			}
			if (QF (t0) && t1)
			{
				// return TRUE;
				return G->TRUE_;
			}
			// e = nextent(e);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// return FALSE;
	return 0.0f;
}

// vr_run_enemycount.qc:56
float VR_RunEnemyCount_NewTrigger (glm::vec3 o, glm::vec3 p, glm::vec3 mn, glm::vec3 mx)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyCount_NewTrigger);
	float t1 = F (81444); // (read before written on a path: the VM's slot)
	float atP, atO, t0;
	int t;
	// entity t = nextent(world);
	t = bi::nextent (G->world).ofs ();
	// while(t)
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(t.solid == SOLID_TRIGGER && substring(t.classname, 0, 8) == "trigger_")
		t0 = E (t)->solid == G->TRUE_;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (bi::substring (E (t)->classname, 0.0f, 8.0f).id (), qstr::trigger);
		}
		if (t0 && t1)
		{
			// float atP = (p_x + mn_x < t.absmax_x && p_x + mx_x > t.absmin_x && p_y + mn_y < t.absmax_y &&
			t1 = E (t)->absmax.x;
			t0 = (p.x + mn.x) < t1;
			if (QI (t0))
			{
				t1 = (p.x + mx.x) > E (t)->absmin.x;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = (p.y + mn.y) < E (t)->absmax.y;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				// p_y + mx_y > t.absmin_y && p_z + mn_z < t.absmax_z && p_z + mx_z > t.absmin_z);
				t1 = (p.y + mx.y) > E (t)->absmin.y;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = (p.z + mn.z) < E (t)->absmax.z;
			}
			atP = (t0 && t1) && (p.z + mx.z) > E (t)->absmin.z;
			// float atO = (o_x + mn_x < t.absmax_x && o_x + mx_x > t.absmin_x && o_y + mn_y < t.absmax_y &&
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
				// o_y + mx_y > t.absmin_y && o_z + mn_z < t.absmax_z && o_z + mx_z > t.absmin_z);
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
			atO = t0 && t1;
			// if(atP && !atO) return TRUE;
			if (atP && (!atO))
			{
				return G->TRUE_;
			}
			// t = nextent(t);
		}
		t = bi::nextent (Ent (t)).ofs ();
	}
	// }
	// return FALSE;
	return 0.0f;
}

// vr_run_enemycount.qc:80
float VR_RunEnemyCount_Fits (Ent self, glm::vec3 o, glm::vec3 p, float row, glm::vec3 bmn, glm::vec3 bmx)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyCount_Fits);
	float t3 = F (81444); // (read before written on a path: the VM's slot)
	float move, here, ofloor, ternary, feet, t0;
	glm::vec3 mn, mx, up;
	// vector mn = VR_RunEnemyRandom_Mins(row);
	mn = qc::VR_RunEnemyRandom_Mins (row);
	// vector mx = VR_RunEnemyRandom_Maxs(row);
	mx = qc::VR_RunEnemyRandom_Maxs (row);
	// float move = VR_MONSTER_KINDS[row].move;
	move = F (g::VR_MONSTER_KINDS_ + game::arrayIndex ((row * 7.0f) + 1.0f, 903));
	// vector up = '0 0 1';
	up = glm::vec3 (0.0f, 0.0f, 1.0f);
	// tracebox(o + up, mn, mx, p + up, TRUE, self);
	bi::tracebox (o + up, mn, mx, p + up, G->TRUE_, self);
	// if(trace_fraction < 1 || trace_allsolid) return FALSE;
	if ((G->trace_fraction < 1.0f) || G->trace_allsolid)
	{
		return 0.0f;
	}
	// tracebox(p + up, mn, mx, p + up, FALSE, self);
	bi::tracebox (p + up, mn, mx, p + up, G->cVR_OffHand, self);
	// if(trace_startsolid || trace_allsolid) return FALSE;
	if (G->trace_startsolid || G->trace_allsolid)
	{
		return 0.0f;
	}
	// if(bmx_x > bmn_x && (bmn != mn || bmx != mx))
	t0 = bmx.x > bmn.x;
	if (QI (t0))
	{
		t3 = qvne (bmn, mn) || qvne (bmx, mx);
	}
	if (t0 && t3)
	{
		// tracebox(p + up, bmn, bmx, p + up, FALSE, self);
		bi::tracebox (p + up, bmn, bmx, p + up, G->cVR_OffHand, self);
		// if(trace_startsolid || trace_allsolid) return FALSE;
		if (G->trace_startsolid || G->trace_allsolid)
		{
			return 0.0f;
		}
		// if(VR_RunEnemyCount_Crowded(p, mx_x)) return FALSE;
	}
	t0 = qc::VR_RunEnemyCount_Crowded (self, p, mx.x) != 0.0f;
	if (QI (t0))
	{
		return 0.0f;
	}
	// if(VR_RunEnemyCount_NewTrigger(o, p, mn, mx)) return FALSE;
	t0 = qc::VR_RunEnemyCount_NewTrigger (o, p, mn, mx) != 0.0f;
	if (QI (t0))
	{
		return 0.0f;
	}
	// float here = pointcontents(p);
	here = bi::pointcontents (p);
	// if(move == RUN_ER_SWIM) return here == CONTENT_WATER && pointcontents(o) == CONTENT_WATER;
	if (move == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		t0 = here == G->CONTENT_WATER_;
		if (QI (t0))
		{
			t3 = bi::pointcontents (o) == G->CONTENT_WATER_;
		}
		return t0 && t3;
	}
	// if(here == CONTENT_LAVA || here == CONTENT_SLIME || here == CONTENT_SKY) return FALSE;
	t0 = (here == G->CONTENT_LAVA_) || (here == G->CONTENT_SLIME_);
	if (t0 || (here == G->CONTENT_SKY_))
	{
		return 0.0f;
	}
	// if(move == RUN_ER_FLY) return here == CONTENT_EMPTY;
	if (move == G->VR_ATT_DAGGER_)
	{
		return here == G->MGH_HORDE_SQUAD_CAT_ERROR_;
	}
	// tracebox(o + up, mn, mx, o - '0 0 64', TRUE, self);
	bi::tracebox (o + up, mn, mx, o - glm::vec3 (0.0f, 0.0f, 64.0f), G->TRUE_, self);
	// float ofloor = trace_fraction < 1 ? trace_endpos_z : o_z;
	if (G->trace_fraction < 1.0f)
	{
		ternary = G->trace_endpos.z;
	}
	else
	{
		ternary = o.z;
	}
	ofloor = ternary;
	// tracebox(p + up, mn, mx, p - '0 0 64', TRUE, self);
	bi::tracebox (p + up, mn, mx, p - glm::vec3 (0.0f, 0.0f, 64.0f), G->TRUE_, self);
	// if(trace_fraction >= 1 || trace_plane_normal_z < 0.7 || fabs(trace_endpos_z - ofloor) > 24) return FALSE;
	t3 = G->trace_plane_normal.z < 0.699999988f;
	if (((G->trace_fraction >= 1.0f) || t3) || qbi::fabs (G->trace_endpos.z - ofloor) > 24.0f)
	{
		return 0.0f;
	}
	// float feet = pointcontents(trace_endpos + '0 0 1' * (mn_z + 2));
	feet = bi::pointcontents (G->trace_endpos + (glm::vec3 (0.0f, 0.0f, 1.0f) * (mn.z + 2.0f)));
	// return feet != CONTENT_LAVA && feet != CONTENT_SLIME;
	return (feet != G->CONTENT_LAVA_) && (feet != G->CONTENT_SLIME_);
}

// vr_run_enemycount.qc:116
float VR_RunEnemyCount_Place (Ent self, float k, Ent orig)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyCount_Place);
	float row, step, a0, ring, i, t2;
	glm::vec3 o, mx, ang, p;
	// float row = VR_MonsterKind_Row(self.classname);
	row = qc::VR_MonsterKind_Row (self->classname);
	// if(row < 0) return FALSE;
	if (row < 0.0f)
	{
		return 0.0f;
	}
	// vector o = self.origin;
	o = self->origin;
	// vector mx = VR_RunEnemyRandom_Maxs(row);
	mx = qc::VR_RunEnemyRandom_Maxs (row);
	// float step = mx_x * 2 + 16;
	step = (mx.x * 2.0f) + 16.0f;
	// VR_RunEnemyRandom_Seed(self, 50 + k);
	qc::VR_RunEnemyRandom_Seed (self, 50.0f + k);
	// float a0 = VR_RunEnemyRandom_Roll() * 360 + (k - 1) * 180;
	t2 = qc::VR_RunEnemyRandom_Roll () * 360.0f;
	a0 = t2 + ((k - 1.0f) * 180.0f);
	// for(ring = 1; ring <= 2; ring++)
	ring = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(ring <= 2.0f))
			break;
		// for(i = 0; i < 8; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 8.0f))
				break;
			// vector ang = '0 0 0';
			ang = glm::vec3 (0.0f, 0.0f, 0.0f);
			// ang_y = a0 + i * 45 + (ring - 1) * 22.5;
			ang.y = (a0 + (i * 45.0f)) + ((ring - 1.0f) * 22.5f);
			// makevectors(ang);
			bi::makevectors (ang);
			// vector p = o + v_forward * step * ring;
			p = o + ((G->v_forward * step) * ring);
			// if(VR_RunEnemyCount_Fits(o, p, row, orig.mins, orig.maxs))
			t2 = qc::VR_RunEnemyCount_Fits (self, o, p, row, E (orig)->mins, E (orig)->maxs) != 0.0f;
			if (QI (t2))
			{
				// self.origin = p;
				self.set (&qfields::origin, p);
				// self.vr_run_copy = k;
				self.set (&qfields::vr_run_copy, k);
				// self.target = "";
				self.set (&qfields::target, qstr::empty);
				// self.killtarget = "";
				self.set (&qfields::killtarget, qstr::empty);
				// AD_ForgetDeathTarget(self);
				qc::AD_ForgetDeathTarget (self);
				// return TRUE;
				return G->TRUE_;
			}
			// }
			i = i + 1.0f;
		}
		// }
		ring = ring + 1.0f;
	}
	// dprint(sprintf("Enemy Count: no room for copy %g of %s at %v\n", k, self.classname, o));
	bi::dprint (bi::sprintf (qstr::enemy_count_no_room_for_copy, k, self->classname.bits (), o));
	// return FALSE;
	return 0.0f;
}

// vr_run_enemycount.qc:156
void VR_Run_MonsterCopied (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Run_MonsterCopied);
	// if(self.solid == SOLID_NOT || self.size_x <= 0) return; // (AD's start later: their box set then)
	if (self->solid == G->cVR_OffHand || self->size.x <= 0.0f)
	{
		return;
	}
	// tracebox(self.origin + '0 0 1', self.mins, self.maxs, self.origin + '0 0 1', FALSE, self);
	bi::tracebox (self->origin + glm::vec3 (0.0f, 0.0f, 1.0f),
	              self->mins,
	              self->maxs,
	              self->origin + glm::vec3 (0.0f, 0.0f, 1.0f),
	              G->cVR_OffHand,
	              self);
	// if(trace_startsolid)
	if (G->trace_startsolid != 0.0f)
	{
		// vr_run_ec_spawnsolid = vr_run_ec_spawnsolid + 1;
		G->vr_run_ec_spawnsolid = G->vr_run_ec_spawnsolid + 1.0f;
		// self.classname, self.origin, self.mins, self.maxs, trace_ent.classname));
		bi::dprint (bi::sprintf (qstr::enemy_count_copy_g_of_s,
		                         self->vr_run_copy,
		                         self->classname.bits (),
		                         self->origin,
		                         self->mins,
		                         self->maxs,
		                         E (G->trace_ent)->classname.bits ()));
	}
	// };
}

// vr_run_enemycount.qc:172
float VR_RunEnemyCount_Check (float xCount)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyCount_Check);
	float t1 = F (81444); // (read before written on a path: the VM's slot)
	float t2 = F (81445); // (read before written on a path: the VM's slot)
	float ok, copyable, copies, alive, stuckOwn, stuckSwapped, stuckCopies, stuck, near_, want, t0;
	int e, o, ternary;
	// float ok = TRUE;
	ok = G->TRUE_;
	// float copyable = 0;
	copyable = 0.0f;
	// float copies = 0;
	copies = 0.0f;
	// float alive = 0;
	alive = 0.0f;
	// float stuckOwn = 0;    // (the map's own monsters in solid by the same test)
	stuckOwn = 0.0f;
	// float stuckSwapped = 0; // (... of those, the swapped ones: the unswapped stand where the map put them, a crucified
	stuckSwapped = 0.0f;
	// float stuckCopies = 0;
	stuckCopies = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if((e.flags & FL_MONSTER) || e.MG_deferred || (substring(e.classname, 0, 8) == "monster_" && e.health > 0))
		t0 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
		t1 = E (e)->MG_deferred;
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = QCPP_SEQ (bi::substring (E (e)->classname, 0.0f, 8.0f).id (), qstr::monster);
			if (QI (t1))
			{
				t2 = E (e)->health > 0.0f;
			}
			t1 = t1 && t2;
		}
		if (t0 || t1)
		{
			// alive = alive + 1; // (a monster still to come: one in a closet, a trigger-spawned one)
			alive = alive + 1.0f;
			// else if(e.vr_run_mapclass != "" && VR_MonsterKind_Row(e.vr_run_kind) >= 0 && e.health <= 0)
		}
		else
		{
			t0 = QCPP_SNE (E (e)->vr_run_mapclass, qstr::empty);
			if (QI (t0))
			{
				t1 = qc::VR_MonsterKind_Row (E (e)->vr_run_kind) >= 0.0f;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (e)->health <= 0.0f;
			}
			if (t0 && t1)
			{
				// ok = FALSE; // (the checks run as the map starts, before any fight)
				ok = G->cVR_OffHand;
				// e.classname, e.vr_run_mapclass, e.vr_run_copy, e.origin, e.health, e.enemy.classname,
				// e.enemy.origin));
				t1 = E (e)->enemy.bits ();
				bi::dprint (bi::sprintf (qstr::vr_run_enemies_check_s_s,
				                         E (e)->classname.bits (),
				                         E (e)->vr_run_mapclass.bits (),
				                         E (e)->vr_run_copy,
				                         E (e)->origin,
				                         E (e)->health,
				                         E (E (e)->enemy)->classname.bits (),
				                         E (QI (t1))->origin));
			}
			// if(e.vr_run_mapclass != "" && !e.vr_run_copy && VR_MonsterKind_Row(e.vr_run_kind) >= 0 &&
		}
		t0 = QCPP_SNE (E (e)->vr_run_mapclass, qstr::empty);
		if (QI (t0))
		{
			t1 = !E (e)->vr_run_copy;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qc::VR_MonsterKind_Row (E (e)->vr_run_kind) >= 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// !(e.vr_run_mapclass == "monster_zombie" && (e.spawnflags & 1)))
			t1 = QCPP_SEQ (E (e)->vr_run_mapclass, qstr::monster_zombie);
			if (QI (t1))
			{
				t2 = (float)((int)E (e)->spawnflags & (int)1.0f);
			}
			t1 = !(t1 && t2);
		}
		if (t0 && t1)
		{
			// copyable = copyable + 1;
			copyable = copyable + 1.0f;
		}
		// float stuck = FALSE;
		stuck = 0.0f;
		// if(e.vr_run_mapclass != "" && e.health > 0 && !e.MG_deferred && e.solid != SOLID_NOT)
		t0 = QCPP_SNE (E (e)->vr_run_mapclass, qstr::empty);
		if (QI (t0))
		{
			t1 = E (e)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !E (e)->MG_deferred;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (e)->solid != G->cVR_OffHand;
		}
		if (t0 && t1)
		{
			// tracebox(e.origin + '0 0 1', e.mins, e.maxs, e.origin + '0 0 1', TRUE, e);
			bi::tracebox (E (e)->origin + glm::vec3 (0.0f, 0.0f, 1.0f),
			              E (e)->mins,
			              E (e)->maxs,
			              E (e)->origin + glm::vec3 (0.0f, 0.0f, 1.0f),
			              G->TRUE_,
			              Ent (e));
			// stuck = trace_startsolid;
			stuck = G->trace_startsolid;
			// if(stuck) { if(e.vr_run_copy) stuckCopies = stuckCopies + 1; else stuckOwn = stuckOwn + 1; }
			if (stuck != 0.0f)
			{
				if (E (e)->vr_run_copy != 0.0f)
				{
					stuckCopies = stuckCopies + 1.0f;
				}
				else
				{
					stuckOwn = stuckOwn + 1.0f;
					// if(stuck && !e.vr_run_copy && e.vr_run_mapclass != e.vr_run_kind) { stuckSwapped = stuckSwapped + 1; }
				}
			}
			t0 = stuck != 0.0f;
			if (QI (t0))
			{
				t0 = !E (e)->vr_run_copy;
			}
			t0 = stuck && t0;
			if (QI (t0))
			{
				t2 = E (e)->vr_run_kind.bits ();
				t1 = QCPP_SNE (E (e)->vr_run_mapclass, QI (t2));
			}
			if (t0 && t1)
			{
				stuckSwapped = stuckSwapped + 1.0f;
			}
			// if(stuck && !e.vr_run_copy)
			t0 = stuck != 0.0f;
			if (QI (t0))
			{
				t0 = !E (e)->vr_run_copy;
			}
			if (stuck && t0)
			{
				// e.vr_run_mapclass, e.origin, e.mins, e.maxs));
				bi::dprint (bi::sprintf (qstr::vr_run_enemies_check_s_the,
				                         E (e)->classname.bits (),
				                         E (e)->vr_run_mapclass.bits (),
				                         E (e)->origin,
				                         E (e)->mins,
				                         E (e)->maxs));
			}
			// if(e.vr_run_copy)
		}
		if (E (e)->vr_run_copy != 0.0f)
		{
			// copies = copies + 1;
			copies = copies + 1.0f;
			// float near = FALSE;
			near_ = 0.0f;
			// o = nextent(world);
			o = bi::nextent (G->world).ofs ();
			// while(o && !near)
			for (;;)
			{
				frame.loop ();
				if (!(QF (o) && (!near_)))
					break;
				// near = (!o.vr_run_copy && o.vr_run_kind == e.vr_run_kind && vlen(o.origin - e.origin) < 400);
				t0 = !E (o)->vr_run_copy;
				if (QI (t0))
				{
					t2 = E (e)->vr_run_kind.bits ();
					t1 = QCPP_SEQ (E (o)->vr_run_kind, QI (t2));
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = qbi::vlen (E (o)->origin - E (e)->origin) < 400.0f;
				}
				near_ = t0 && t1;
				// o = nextent(o);
				o = bi::nextent (Ent (o)).ofs ();
			}
			// }
			// if(!near || stuck || e.target != "" || e.killtarget != "")
			t0 = (!near_) || stuck;
			if (!QI (t0))
			{
				t1 = QCPP_SNE (E (e)->target, qstr::empty);
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				t1 = QCPP_SNE (E (e)->killtarget, qstr::empty);
			}
			if (t0 || t1)
			{
				// if(!near || e.target != "" || e.killtarget != "") { ok = FALSE; }
				t0 = !near_;
				if (!QI (t0))
				{
					t1 = QCPP_SNE (E (e)->target, qstr::empty);
				}
				t0 = t0 || t1;
				if (!QI (t0))
				{
					t1 = QCPP_SNE (E (e)->killtarget, qstr::empty);
				}
				if (t0 || t1)
				{
					ok = G->cVR_OffHand;
				}
				// e.vr_run_kind, e.origin, near, stuck, e.target));
				bi::dprint (bi::sprintf (qstr::vr_run_enemies_check_copy_s,
				                         E (e)->vr_run_kind.bits (),
				                         E (e)->origin,
				                         near_,
				                         stuck,
				                         E (e)->target.bits ()));
			}
			// e = nextent(e);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// if(stuckCopies > 1 + stuckSwapped * copies / max(1, copyable))
	t0 = stuckSwapped * copies;
	t0 = t0 / qbi::max_ (1.0f, copyable);
	if (stuckCopies > (1.0f + t0))
	{
		// ok = FALSE;
		ok = G->cVR_OffHand;
		// dprint(sprintf("vr_run_enemies_check: %g copies in solid (the map's swapped ones: %g)\n", stuckCopies, stuckSwapped));
		bi::dprint (bi::sprintf (qstr::vr_run_enemies_check_g_copies, stuckCopies, stuckSwapped));
	}
	// if(vr_run_ec_spawnsolid > 0) ok = FALSE;
	if (G->vr_run_ec_spawnsolid > 0.0f)
	{
		ok = G->cVR_OffHand;
	}
	// dprint(sprintf("vr_run_enemies_check: %g copies spawned in solid\n", vr_run_ec_spawnsolid));
	bi::dprint (bi::sprintf (qstr::vr_run_enemies_check_g_copies_2, G->vr_run_ec_spawnsolid));
	// float want = copyable * min(2, xCount);
	want = copyable * qbi::min_ (2.0f, xCount);
	// if(xCount <= 0 ? copies != 0 : (copies > want || copies < want * 0.6))
	if (xCount <= 0.0f)
	{
		ternary = QI (copies != 0.0f);
	}
	else
	{
		t0 = copies > want;
		if (!QI (t0))
		{
			t1 = copies < (want * 0.600000024f);
		}
		ternary = QI (t0 || t1);
	}
	if (ternary)
	{
		// ok = FALSE;
		ok = G->cVR_OffHand;
		// dprint(sprintf("vr_run_enemies_check: %g copies of %g monsters at enemy count %g\n", copies, copyable, xCount));
		bi::dprint (bi::sprintf (qstr::vr_run_enemies_check_g_copies_3, copies, copyable, xCount));
	}
	// if(!killed_monsters && !AD_Rules() && total_monsters != alive)
	t0 = !G->killed_monsters && !qc::AD_Rules ();
	if (t0 && (G->total_monsters != alive))
	{
		// ok = FALSE;
		ok = G->cVR_OffHand;
		// dprint(sprintf("vr_run_enemies_check: total_monsters %g, %g monsters there\n", total_monsters, alive));
		bi::dprint (bi::sprintf (qstr::vr_run_enemies_check_total_monsters, G->total_monsters, alive));
	}
	// copies, copyable, alive, total_monsters, stuckOwn, stuckSwapped, stuckCopies));
	bi::dprint (
	    bi::sprintf (qstr::vr_run_enemies_check_g_copies_4, copies, copyable, alive, G->total_monsters, stuckOwn, stuckSwapped, stuckCopies));
	// return ok;
	return ok;
}

// vr_run_enemycount.qc:266
float VR_RunEnemyCount_Chains ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyCount_Chains);
	float links, uses, t0;
	int e, o, ternary;
	// float links = 0;
	links = 0.0f;
	// float uses = 0;
	uses = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(!e.vr_run_copy)
		if (!QI (E (e)->vr_run_copy))
		{
			// if(e.target != "" && find(world, targetname, e.target)) { links = links + 1; }
			t0 = QCPP_SNE (E (e)->target, qstr::empty);
			if (QI (t0))
			{
				bi::find (G->world, fld::targetname, E (e)->target);
			}
			if (t0 && F (OFS_RETURN))
			{
				links = links + 1.0f;
			}
			// if(e.killtarget != "" && find(world, targetname, e.killtarget)) { links = links + 1; }
			t0 = QCPP_SNE (E (e)->killtarget, qstr::empty);
			if (QI (t0))
			{
				bi::find (G->world, fld::targetname, E (e)->killtarget);
			}
			if (t0 && F (OFS_RETURN))
			{
				links = links + 1.0f;
			}
			// e = nextent(e);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// e = find(world, classname, "trigger_counter");
	e = bi::find (G->world, fld::classname, qstr::trigger_counter).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity o = e.targetname != "" ? find(world, target, e.targetname) : world;
		if (QI (QCPP_SNE (E (e)->targetname, qstr::empty)))
		{
			t0 = bi::find (G->world, fld::target, E (e)->targetname).bits ();
			ternary = QI (t0);
		}
		else
		{
			ternary = G->world.ofs ();
		}
		o = ternary;
		// while(o) { uses = uses + 1; o = find(o, target, e.targetname); }
		for (;;)
		{
			frame.loop ();
			if (!o)
				break;
			uses = uses + 1.0f;
			o = bi::find (Ent (o), fld::target, E (e)->targetname).ofs ();
		}
		// e = find(e, classname, "trigger_counter");
		e = bi::find (Ent (e), fld::classname, qstr::trigger_counter).ofs ();
	}
	// }
	// dprint(sprintf("vr_run_enemies_check: chains %g links, %g counter uses\n", links, uses));
	bi::dprint (bi::sprintf (qstr::vr_run_enemies_check_chains_g, links, uses));
	// return links * 1000 + uses;
	return (links * 1000.0f) + uses;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_RunEnemyCount_Copies ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyCount_Copies (game::self ());
}
void VR_RunEnemyCount_Crowded ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyCount_Crowded (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
}
void VR_RunEnemyCount_NewTrigger ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyCount_NewTrigger (QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
}
void VR_RunEnemyCount_Fits ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyCount_Fits (game::self (),
	                                            QV (OFS_PARM0),
	                                            QV (OFS_PARM1),
	                                            F (OFS_PARM2),
	                                            QV (OFS_PARM3),
	                                            QV (OFS_PARM4));
}
void VR_RunEnemyCount_Place ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyCount_Place (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Run_MonsterCopied ()
{
	float* const qg = qcvm->globals;
	qc::VR_Run_MonsterCopied (game::self ());
	QCPP_DONEG ();
}
void VR_RunEnemyCount_Check ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyCount_Check (F (OFS_PARM0));
}
void VR_RunEnemyCount_Chains ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyCount_Chains ();
}
} // namespace qct
