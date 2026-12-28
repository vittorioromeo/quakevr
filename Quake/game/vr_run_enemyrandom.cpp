// vr_run_enemyrandom.cpp -- the game code of QuakeC's vr_run_enemyrandom.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_run.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/vr_run_enemyrandom.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int VR_MONSTER_KINDS_ = 12481;
constexpr int vr_run_er_bad = 14020;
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
constexpr int VR_RunEnemyRandom_Mins = 2987;
constexpr int VR_RunEnemyRandom_Maxs = 2988;
constexpr int VR_RunEnemyRandom_ADHere = 2989;
constexpr int VR_RunEnemyRandom_Crucified = 2990;
constexpr int VR_RunEnemyRandom_Seed = 2991;
constexpr int VR_RunEnemyRandom_Roll = 2992;
constexpr int VR_RunEnemyRandom_Headroom = 2993;
constexpr int VR_RunEnemyRandom_Allowed = 2994;
constexpr int VR_RunEnemyRandom_Swap = 2995;
constexpr int VR_RunEnemyRandom_Become = 2996;
constexpr int VR_RunEnemyRandom_Check = 2997;
constexpr int VR_Run_KindRefused = 2998;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster_spider {57080}; // "monster_spider"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm randomized_enemies_s_refused_on_this {57211}; // "Randomized enemies: %s refused on this map (its spawn fun..."
constexpr game::StrImm vr_run_enemies_check_g_monsters {57210}; // "vr_run_enemies_check: %g monsters looked at, %g swapped (..."
constexpr game::StrImm vr_run_enemies_check_none_of {57209}; // "vr_run_enemies_check: none of %g monsters swapped (mode %..."
constexpr game::StrImm vr_run_enemies_check_s_at {57208}; // "vr_run_enemies_check: %s at %v swapped for %s (mode %g)\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{


// vr_run_enemyrandom.qc:30
glm::vec3 VR_RunEnemyRandom_Mins (float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Mins);
	float t0;
	glm::vec3 ternary;
	// vector(float xRow) VR_RunEnemyRandom_Mins = { return VR_MONSTER_KINDS[xRow].size == 2 ? VEC_HULL2_MIN : VEC_HULL_MIN; };
	t0 = F (g::VR_MONSTER_KINDS_ + game::arrayIndex ((xRow * 7.0f) + 2.0f, 903)) == 2.0f;
	if (QI (t0))
	{
		ternary = G->VEC_HULL2_MIN_;
		return ternary;
	}
	ternary = G->VEC_HULL_MIN_;
	return ternary;
}

// vr_run_enemyrandom.qc:31
glm::vec3 VR_RunEnemyRandom_Maxs (float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Maxs);
	float t0;
	glm::vec3 ternary;
	// vector(float xRow) VR_RunEnemyRandom_Maxs = { return VR_MONSTER_KINDS[xRow].size == 2 ? VEC_HULL2_MAX : '16 16 40'; };
	t0 = F (g::VR_MONSTER_KINDS_ + game::arrayIndex ((xRow * 7.0f) + 2.0f, 903)) == 2.0f;
	if (QI (t0))
	{
		ternary = G->VEC_HULL2_MAX_;
		return ternary;
	}
	ternary = glm::vec3 (16.0f, 16.0f, 40.0f);
	return ternary;
}

// vr_run_enemyrandom.qc:36
float VR_RunEnemyRandom_ADHere ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_ADHere);
	float t0;
	// if(!cvar_hget(cvarh_vr_ad_mounted)) return FALSE;
	t0 = qbi::cvar_hget (G->cvarh_vr_ad_mounted);
	if (!QI (t0))
	{
		return 0.0f;
	}
	// return AD_Rules() || cvar_hget(cvarh_vr_ad_everywhere);
	t0 = qc::AD_Rules ();
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_ad_everywhere);
	}
	return t0 || F (OFS_RETURN);
}

// vr_run_enemyrandom.qc:44
float VR_RunEnemyRandom_Crucified (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Crucified);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	int t0;
	// return (e.classname == "monster_zombie" && (e.spawnflags & 1)) ||
	t0 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_zombie));
	if (t0)
	{
		t1 = (float)((int)E (e)->spawnflags & (int)1.0f);
	}
	t0 = QI (QF (t0) && t1);
	if (!t0)
	{
		// (e.classname == "monster_spider" && AD_Rules() && (e.spawnflags & 4));
		t1 = (QCPP_SEQ (E (e)->classname, qstr::monster_spider) && qc::AD_Rules ()) &&
		     (float)((int)E (e)->spawnflags & (int)4.0f);
	}
	return QF (t0) || t1;
}

// vr_run_enemyrandom.qc:53
void VR_RunEnemyRandom_Seed (Ent e, float salt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Seed);
	float c, t3;
	glm::vec3 s;
	// vector s = VR_AGR_SeedOf(e, salt);
	s = qc::VR_AGR_SeedOf (e, salt);
	// float c = VR_AGR_Mod(fabs(rint(vr_map_content_seed)), 30011);
	c = qc::VR_AGR_Mod (qbi::fabs (qbi::rint (G->vr_map_content_seed)), 30011.0f);
	// vr_run_er_state = 1 + VR_AGR_Mod(s_x * 7 + s_y * 13 + s_z * 101 + c * 17, 30260);
	t3 = (s.x * 7.0f) + (s.y * 13.0f);
	t3 = t3 + (s.z * 101.0f);
	G->vr_run_er_state = 1.0f + qc::VR_AGR_Mod (t3 + (c * 17.0f), 30260.0f);
	// };
}

// vr_run_enemyrandom.qc:60
float VR_RunEnemyRandom_Roll ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Roll);
	// vr_run_er_state = VR_AGR_Mod(vr_run_er_state * 171, 30269);
	G->vr_run_er_state = qc::VR_AGR_Mod (G->vr_run_er_state * 171.0f, 30269.0f);
	// return vr_run_er_state / 30269;
	return G->vr_run_er_state / 30269.0f;
}

// vr_run_enemyrandom.qc:69
float VR_RunEnemyRandom_Headroom (Ent e, float xTop, float to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Headroom);
	float top, r, k, t2;
	glm::vec3 at;
	// float top = VR_MONSTER_KINDS[to].top;
	top = F (g::VR_MONSTER_KINDS_ + game::arrayIndex ((to * 7.0f) + 5.0f, 903));
	// if(top <= xTop) return TRUE;
	if (top <= xTop)
	{
		return G->TRUE_;
	}
	// float r = 15;
	r = 15.0f;
	// if(VR_MONSTER_KINDS[to].size == 2) { r = 31; }
	t2 = F (g::VR_MONSTER_KINDS_ + game::arrayIndex ((to * 7.0f) + 2.0f, 903)) == 2.0f;
	if (QI (t2))
	{
		r = 31.0f;
	}
	// for(float k = 0; k < 5; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 5.0f))
			break;
		// vector at = e.origin;
		at = E (e)->origin;
		// if(k == 1 || k == 2) { at_x = at_x + r; }
		if ((k == 1.0f) || (k == 2.0f))
		{
			at.x = at.x + r;
		}
		// if(k == 3 || k == 4) { at_x = at_x - r; }
		if ((k == 3.0f) || (k == 4.0f))
		{
			at.x = at.x - r;
		}
		// if(k == 1 || k == 3) { at_y = at_y + r; }
		if ((k == 1.0f) || (k == 3.0f))
		{
			at.y = at.y + r;
		}
		// if(k == 2 || k == 4) { at_y = at_y - r; }
		if ((k == 2.0f) || (k == 4.0f))
		{
			at.y = at.y - r;
		}
		// traceline(at, at + '0 0 1' * top, TRUE, e);
		bi::traceline (at, at + (glm::vec3 (0.0f, 0.0f, 1.0f) * top), G->TRUE_, e);
		// if(trace_startsolid || trace_allsolid)
		if (G->trace_startsolid || G->trace_allsolid)
		{
			// if(k == 0) return FALSE; // (its origin in solid: no room known)
			if (!(k == 0.0f))
				goto s204476;
			return 0.0f;
		}
		// if(trace_fraction < 1) return FALSE;
		if (G->trace_fraction < 1.0f)
		{
			return 0.0f;
		}
		// }
	s204476:
		k = k + 1.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_run_enemyrandom.qc:102
float VR_RunEnemyRandom_Allowed (Ent e, float from, float to, float mode)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Allowed);
	float src, fmove, tmove, t0, t1;
	// if(to != from && vr_run_er_bad[to]) return FALSE;
	t0 = to != from;
	if (QI (t0))
	{
		F (OFS_RETURN) = game::at (G->vr_run_er_bad, to);
	}
	if (t0 && F (OFS_RETURN))
	{
		return 0.0f;
	}
	// float src = VR_MONSTER_KINDS[to].src;
	src = (F (OFS_RETURN) = F (g::VR_MONSTER_KINDS_ + game::arrayIndex ((to * 7.0f) + 4.0f, 903)));
	// float fmove = VR_MONSTER_KINDS[from].move;
	fmove = (F (OFS_RETURN) = F (g::VR_MONSTER_KINDS_ + game::arrayIndex ((from * 7.0f) + 1.0f, 903)));
	// float tmove = VR_MONSTER_KINDS[to].move;
	tmove = (F (OFS_RETURN) = F (g::VR_MONSTER_KINDS_ + game::arrayIndex ((to * 7.0f) + 1.0f, 903)));
	// if(VR_MONSTER_KINDS[to].tier <= 0 || src == RUN_ER_PACK) return FALSE;
	t0 = (F (OFS_RETURN) = F (g::VR_MONSTER_KINDS_ + game::arrayIndex ((to * 7.0f) + 3.0f, 903))) <= 0.0f;
	t1 = src == G->VR_ATT_DAGGER_;
	if (t0 || t1)
	{
		return 0.0f;
	}
	// if(src == RUN_ER_AD && !VR_RunEnemyRandom_ADHere()) return FALSE;
	t0 = src == G->TRUE_;
	if (QI (t0))
	{
		t1 = !qc::VR_RunEnemyRandom_ADHere ();
	}
	if (t0 && t1)
	{
		return 0.0f;
	}
	// if(src == RUN_ER_EXP && !VR_MonsterKind_DataHere(to)) return FALSE;
	t0 = src == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (QI (t0))
	{
		t1 = !qc::VR_MonsterKind_DataHere (to);
	}
	if (t0 && t1)
	{
		return 0.0f;
	}
	// if(mode == 1)
	if (mode == 1.0f)
	{
		// if(tmove != fmove || VR_MONSTER_KINDS[to].tier != VR_MONSTER_KINDS[from].tier) return FALSE;
		t0 = tmove != fmove;
		if (!QI (t0))
		{
			I (OFS_RETURN) = I (g::VR_MONSTER_KINDS_ + game::arrayIndex ((to * 7.0f) + 3.0f, 903));
			F (OFS_PARM0) = (from * 7.0f) + 3.0f;
			t1 = F (OFS_RETURN);
			I (OFS_RETURN) = I (g::VR_MONSTER_KINDS_ + game::arrayIndex (F (OFS_PARM0), 903));
			t1 = t1 != F (OFS_RETURN);
		}
		if (!(t0 || t1))
			goto s204546;
		return 0.0f;
	}
	// else if(tmove != fmove && !(fmove == RUN_ER_WALK && tmove == RUN_ER_FLY))
	t0 = tmove != fmove;
	if (QI (t0))
	{
		t1 = !((fmove == G->TRUE_) && (tmove == G->VR_ATT_DAGGER_));
	}
	if (t0 && t1)
	{
		// return FALSE; // (a flyer's spot may be over a drop, a swimmer's is water)
		return 0.0f;
	}
	// if(VR_MONSTER_KINDS[to].cls == "monster_zombie" && (e.spawnflags & 1)) return FALSE; // (1: a zombie's crucifixion)
s204546:
	if (QCPP_SEQ ((I (OFS_RETURN) = I (g::VR_MONSTER_KINDS_ + game::arrayIndex (to * 7.0f, 903))), qstr::monster_zombie) &&
	    (float)((int)E (e)->spawnflags & (int)1.0f))
	{
		return 0.0f;
	}
	// if(VR_MONSTER_KINDS[to].size > VR_MONSTER_KINDS[from].size) return FALSE;
	I (OFS_RETURN) = I (g::VR_MONSTER_KINDS_ + game::arrayIndex ((to * 7.0f) + 2.0f, 903));
	F (OFS_PARM0) = (from * 7.0f) + 2.0f;
	t0 = F (OFS_RETURN);
	I (OFS_RETURN) = I (g::VR_MONSTER_KINDS_ + game::arrayIndex (F (OFS_PARM0), 903));
	if (t0 > F (OFS_RETURN))
	{
		return 0.0f;
	}
	// return VR_RunEnemyRandom_Headroom(e, VR_MONSTER_KINDS[from].top, to);
	I (OFS_RETURN) = I (g::VR_MONSTER_KINDS_ + game::arrayIndex ((from * 7.0f) + 5.0f, 903));
	return qc::VR_RunEnemyRandom_Headroom (e, F (OFS_RETURN), to);
}

// vr_run_enemyrandom.qc:132
void VR_RunEnemyRandom_Swap (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Swap);
	float t1 = F (77510); // (read before written on a path: the VM's slot)
	float t2 = F (81445); // (read before written on a path: the VM's slot)
	float mode, b, from, n, i, pick, ambush, flags, ternary, ternary_77508, t0;
	// float mode = cvar_hget(cvarh_vr_run_enemyrandom);
	mode = qbi::cvar_hget (G->cvarh_vr_run_enemyrandom);
	// vr_run_er_lastrow = -1;
	G->vr_run_er_lastrow = -1.0f;
	// vr_run_er_tm = total_monsters;
	G->vr_run_er_tm = G->total_monsters;
	// if(vr_run_er_badmap != mapname)
	if (QI (QCPP_SNE (G->vr_run_er_badmap, G->mapname)))
	{
		// for(float b = 0; b < VR_MONSTER_KINDS_MAX; b++) vr_run_er_bad[b] = FALSE;
		b = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(b < 160.0f))
				break;
			game::ref (G->vr_run_er_bad, b) = 0.0f;
			b = b + 1.0f;
		}
		// vr_run_er_badmap = mapname;
		G->vr_run_er_badmap = G->mapname;
	}
	// if(mode <= 0) return;
	if (mode <= 0.0f)
	{
		return;
	}
	// float from = VR_MonsterKind_Row(self.classname);
	from = qc::VR_MonsterKind_Row (self->classname);
	// if(from < 0 || VR_MONSTER_KINDS[from].src == RUN_ER_PACK || VR_RunEnemyRandom_Crucified(self)) return;
	t0 = from < 0.0f;
	if (!QI (t0))
	{
		I (OFS_RETURN) = I (g::VR_MONSTER_KINDS_ + game::arrayIndex ((from * 7.0f) + 4.0f, 903));
		t1 = F (OFS_RETURN) == G->VR_ATT_DAGGER_;
	}
	if ((t0 || t1) || qc::VR_RunEnemyRandom_Crucified (self))
	{
		return;
	}
	// if(AD_Rules() && (self.spawnflags & 6)) return; // (AD's placed it for its kind's own: a lying zombie, a ceiling spider)
	t0 = qc::AD_Rules ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)self->spawnflags & (int)6.0f);
	}
	if (t0 && t1)
	{
		return;
	}
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < VR_MONSTER_KINDS_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 129.0f))
			break;
		// if(VR_RunEnemyRandom_Allowed(self, from, i, mode)) { n = n + 1; }
		t0 = qc::VR_RunEnemyRandom_Allowed (self, from, i, mode) != 0.0f;
		if (QI (t0))
		{
			n = n + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// if(n <= 1) return;
	if (n <= 1.0f)
	{
		return;
	}
	// VR_RunEnemyRandom_Seed(self, 31);
	qc::VR_RunEnemyRandom_Seed (self, 31.0f);
	// float pick = floor(VR_RunEnemyRandom_Roll() * n);
	pick = qbi::floor (qc::VR_RunEnemyRandom_Roll () * n);
	// for(i = 0; i < VR_MONSTER_KINDS_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 129.0f))
			break;
		// if(!VR_RunEnemyRandom_Allowed(self, from, i, mode)) continue;
		t0 = qc::VR_RunEnemyRandom_Allowed (self, from, i, mode);
		if (!QI (t0))
		{
			// if(pick > 0) { pick = pick - 1; continue; }
		}
		else if (pick > 0.0f)
		{
			pick = pick - 1.0f;
			// if(i == from) return; // (it stays what it was: a kind has its own chance too)
		}
		else
		{
			if (i == from)
			{
				return;
			}
			// float ambush = (self.spawnflags & 1) || (self.classname == "monster_zombie" && (self.spawnflags & 2));
			t0 = (float)((int)self->spawnflags & (int)1.0f);
			t1 = t0 != 0.0f;
			if (!QI (t1))
			{
				t1 = QCPP_SEQ (self->classname, qstr::monster_zombie) && (float)((int)self->spawnflags & (int)2.0f);
			}
			ambush = t0 || t1;
			// float flags = self.spawnflags - (self.spawnflags & (AD_Rules() ? 7 : 3));
			t0 = self->spawnflags;
			t1 = self->spawnflags;
			t2 = qc::AD_Rules () != 0.0f;
			if (QI (t2))
			{
				ternary = 7.0f;
			}
			else
			{
				ternary = 3.0f;
			}
			flags = t0 - (float)((int)t1 & (int)ternary);
			// if(ambush)
			if (ambush != 0.0f)
			{
				// flags = flags | (VR_MONSTER_KINDS[i].cls == "monster_zombie" ? 2 : 1);
				t0 = QCPP_SEQ (I (g::VR_MONSTER_KINDS_ + game::arrayIndex (i * 7.0f, 903)), qstr::monster_zombie);
				if (QI (t0))
				{
					ternary_77508 = 2.0f;
				}
				else
				{
					ternary_77508 = 1.0f;
				}
				flags = (float)((int)flags | (int)ternary_77508);
			}
			// vr_run_er_lastrow = i;
			G->vr_run_er_lastrow = i;
			// VR_RunEnemyRandom_Become(VR_MONSTER_KINDS[i].cls, flags);
			qc::VR_RunEnemyRandom_Become (self,
			                              game::Str (QI (F (g::VR_MONSTER_KINDS_ + game::arrayIndex (i * 7.0f, 903)))),
			                              flags);
			// return;
			return;
			// }
		}
		i = i + 1.0f;
	}
	// };
}

// vr_run_enemyrandom.qc:173
void VR_RunEnemyRandom_Become (Ent self, game::Str xCls, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Become);
	// self.classname = xCls;
	self.set (&qfields::classname, xCls);
	// self.spawnflags = xFlags;
	self.set (&qfields::spawnflags, xFlags);
	// self.health = 0;
	self.set (&qfields::health, 0.0f);
	// self.skin = 0;
	self.set (&qfields::skin, 0.0f);
	// AD_ForgetKindKeys(self);
	qc::AD_ForgetKindKeys (self);
	// };
}

// vr_run_enemyrandom.qc:184
float VR_RunEnemyRandom_Check (float mode)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Check);
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float t3 = F (77513); // (read before written on a path: the VM's slot)
	float ok, swapped, adin, expin, looked, hash, kl, f, t, t2;
	int e, t0;
	// float ok = TRUE;
	ok = G->TRUE_;
	// float swapped = 0;
	swapped = 0.0f;
	// float adin = 0;
	adin = 0.0f;
	// float expin = 0;
	expin = 0.0f;
	// float looked = 0;
	looked = 0.0f;
	// float hash = 0; // (the outcome: each map monster's kind and place, compared across changes of the kinds' data)
	hash = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.vr_run_mapclass != "" && !e.vr_run_copy)
		t0 = QI (QCPP_SNE (E (e)->vr_run_mapclass, qstr::empty));
		if (t0)
		{
			t1 = !E (e)->vr_run_copy;
		}
		if (QF (t0) && t1)
		{
			// looked = looked + 1;
			looked = looked + 1.0f;
			// float kl = strlen(e.vr_run_kind);
			kl = bi::strlen (E (e)->vr_run_kind);
			// hash = VR_AGR_Mod(hash * 31 + kl * 7 + str2chr(e.vr_run_kind, 8) * 13 + str2chr(e.vr_run_kind, kl - 1) * 3 +
			t0 = QI ((hash * 31.0f) + (kl * 7.0f));
			t1 = bi::str2chr (E (e)->vr_run_kind, 8.0f) * 13.0f;
			t0 = QI (QF (t0) + t1);
			t1 = bi::str2chr (E (e)->vr_run_kind, kl - 1.0f) * 3.0f;
			t0 = QI (QF (t0) + t1);
			// VR_AGR_Mod(fabs(rint(e.origin_x + e.origin_y * 3)), 1009), 1000003);
			t2 = E (e)->origin.y * 3.0f;
			hash = qc::VR_AGR_Mod (QF (t0) + qc::VR_AGR_Mod (qbi::fabs (qbi::rint (E (e)->origin.x + t2)), 1009.0f),
			                       1000003.0f);
			// if(e.vr_run_mapclass != e.vr_run_kind)
			t1 = E (e)->vr_run_kind.bits ();
			if (QI (QCPP_SNE (E (e)->vr_run_mapclass, QI (t1))))
			{
				// swapped = swapped + 1;
				swapped = swapped + 1.0f;
				// float f = VR_MonsterKind_Row(e.vr_run_mapclass);
				f = qc::VR_MonsterKind_Row (E (e)->vr_run_mapclass);
				// float t = VR_MonsterKind_Row(e.vr_run_kind);
				t = qc::VR_MonsterKind_Row (E (e)->vr_run_kind);
				// if(t >= 0 && VR_MONSTER_KINDS[t].src == RUN_ER_AD) { adin = adin + 1; }
				t0 = QI (t >= 0.0f);
				if (t0)
				{
					I (OFS_RETURN) = I (g::VR_MONSTER_KINDS_ + game::arrayIndex ((t * 7.0f) + 4.0f, 903));
					t1 = F (OFS_RETURN) == G->TRUE_;
				}
				if (QF (t0) && t1)
				{
					adin = adin + 1.0f;
				}
				// if(t >= 0 && VR_MONSTER_KINDS[t].src == RUN_ER_EXP) { expin = expin + 1; }
				t0 = QI (t >= 0.0f);
				if (t0)
				{
					I (OFS_RETURN) = I (g::VR_MONSTER_KINDS_ + game::arrayIndex ((t * 7.0f) + 4.0f, 903));
					t1 = F (OFS_RETURN) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				}
				if (QF (t0) && t1)
				{
					expin = expin + 1.0f;
				}
				// if(mode <= 0 || f < 0 || t < 0 || VR_MONSTER_KINDS[t].src == RUN_ER_PACK ||
				t0 = QI ((mode <= 0.0f) || (f < 0.0f));
				t1 = t < 0.0f;
				t0 = QI (QF (t0) || t1);
				if (!t0)
				{
					I (OFS_RETURN) = I (g::VR_MONSTER_KINDS_ + game::arrayIndex ((t * 7.0f) + 4.0f, 903));
					t1 = F (OFS_RETURN) == G->VR_ATT_DAGGER_;
				}
				t0 = QI (QF (t0) || t1);
				if (!t0)
				{
					// (VR_MONSTER_KINDS[t].src == RUN_ER_AD && !VR_RunEnemyRandom_ADHere()) ||
					I (OFS_RETURN) = I (g::VR_MONSTER_KINDS_ + game::arrayIndex ((t * 7.0f) + 4.0f, 903));
					t1 = F (OFS_RETURN) == G->TRUE_;
					if (QI (t1))
					{
						t2 = !qc::VR_RunEnemyRandom_ADHere ();
					}
					t1 = t1 && t2;
				}
				t0 = QI (QF (t0) || t1);
				if (!t0)
				{
					// (VR_MONSTER_KINDS[t].src == RUN_ER_EXP && !VR_MonsterKind_DataHere(t)) ||
					I (OFS_RETURN) = I (g::VR_MONSTER_KINDS_ + game::arrayIndex ((t * 7.0f) + 4.0f, 903));
					t1 = F (OFS_RETURN) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
					if (QI (t1))
					{
						t2 = !qc::VR_MonsterKind_DataHere (t);
					}
					t1 = t1 && t2;
				}
				t0 = QI (QF (t0) || t1);
				if (!t0)
				{
					// (mode == 1 && (VR_MONSTER_KINDS[t].move != VR_MONSTER_KINDS[f].move ||
					t1 = mode == 1.0f;
					if (QI (t1))
					{
						I (OFS_RETURN) = I (g::VR_MONSTER_KINDS_ + game::arrayIndex ((t * 7.0f) + 1.0f, 903));
						F (OFS_PARM0) = (f * 7.0f) + 1.0f;
						t2 = F (OFS_RETURN);
						I (OFS_RETURN) = I (g::VR_MONSTER_KINDS_ + game::arrayIndex (F (OFS_PARM0), 903));
						t2 = t2 != F (OFS_RETURN);
						if (!QI (t2))
						{
							// VR_MONSTER_KINDS[t].tier != VR_MONSTER_KINDS[f].tier)))
							I (OFS_RETURN) = I (g::VR_MONSTER_KINDS_ + game::arrayIndex ((t * 7.0f) + 3.0f, 903));
							F (OFS_PARM0) = (f * 7.0f) + 3.0f;
							t3 = F (OFS_RETURN);
							I (OFS_RETURN) = I (g::VR_MONSTER_KINDS_ + game::arrayIndex (F (OFS_PARM0), 903));
							t3 = t3 != F (OFS_RETURN);
						}
						t2 = t2 || t3;
					}
					t1 = t1 && t2;
				}
				if (QF (t0) || t1)
				{
					// ok = FALSE;
					ok = G->cVR_OffHand;
					// e.origin, e.vr_run_kind, mode));
					bi::dprint (bi::sprintf (qstr::vr_run_enemies_check_s_at,
					                         E (e)->vr_run_mapclass.bits (),
					                         E (e)->origin,
					                         E (e)->vr_run_kind.bits (),
					                         mode));
				}
				// e = nextent(e);
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// if(mode > 0 && looked >= 8 && !swapped)
	t0 = QI ((mode > 0.0f) && (looked >= 8.0f));
	if (QF (t0) && (!swapped))
	{
		// ok = FALSE;
		ok = G->cVR_OffHand;
		// dprint(sprintf("vr_run_enemies_check: none of %g monsters swapped (mode %g)\n", looked, mode));
		bi::dprint (bi::sprintf (qstr::vr_run_enemies_check_none_of, looked, mode));
	}
	// looked, swapped, adin, expin, VR_MONSTER_KINDS_N, hash));
	bi::dprint (bi::sprintf (qstr::vr_run_enemies_check_g_monsters, looked, swapped, adin, expin, 129.0f, hash));
	// return ok;
	return ok;
}

// vr_run_enemyrandom.qc:235
void VR_Run_KindRefused ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Run_KindRefused);
	// if(vr_run_er_lastrow < 0) return;
	if (G->vr_run_er_lastrow < 0.0f)
	{
		return;
	}
	// vr_run_er_bad[vr_run_er_lastrow] = TRUE;
	game::ref (G->vr_run_er_bad, G->vr_run_er_lastrow) = G->TRUE_;
	// total_monsters = vr_run_er_tm;
	G->total_monsters = G->vr_run_er_tm;
	// VR_MONSTER_KINDS[vr_run_er_lastrow].cls));
	I (OFS_RETURN) = I (g::VR_MONSTER_KINDS_ + game::arrayIndex (G->vr_run_er_lastrow * 7.0f, 903));
	bi::dprint (bi::sprintf (qstr::randomized_enemies_s_refused_on_this, F (OFS_RETURN)));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_RunEnemyRandom_Mins ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_RunEnemyRandom_Mins (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_RunEnemyRandom_Maxs ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_RunEnemyRandom_Maxs (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_RunEnemyRandom_ADHere ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyRandom_ADHere ();
}
void VR_RunEnemyRandom_Crucified ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyRandom_Crucified (Ent (I (OFS_PARM0)));
}
void VR_RunEnemyRandom_Seed ()
{
	float* const qg = qcvm->globals;
	qc::VR_RunEnemyRandom_Seed (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_RunEnemyRandom_Roll ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyRandom_Roll ();
}
void VR_RunEnemyRandom_Headroom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyRandom_Headroom (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_RunEnemyRandom_Allowed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyRandom_Allowed (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_RunEnemyRandom_Swap ()
{
	float* const qg = qcvm->globals;
	qc::VR_RunEnemyRandom_Swap (game::self ());
	QCPP_DONEG ();
}
void VR_RunEnemyRandom_Become ()
{
	float* const qg = qcvm->globals;
	qc::VR_RunEnemyRandom_Become (game::self (), game::Str (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_RunEnemyRandom_Check ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyRandom_Check (F (OFS_PARM0));
}
void VR_Run_KindRefused ()
{
	float* const qg = qcvm->globals;
	qc::VR_Run_KindRefused ();
	QCPP_DONEG ();
}
} // namespace qct
