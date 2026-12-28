// cu_w_shotguns.cpp -- the game code of QuakeC's copper/cu_w_shotguns.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_w_shotguns.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int punchangle_x = 25;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_SpreadVector = 22095;
constexpr int cu_BulletImpact = 22096;
constexpr int cu_HasBeenShotToDeath = 22097;
constexpr int cu_FireBullets = 22098;
constexpr int cu_W_FireShotgun = 22099;
constexpr int cu_W_FireSuperShotgun = 22100;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bullet_hit {75802}; // "bullet hit "
constexpr game::StrImm bullet_is_over_nl_nl {75806}; // "bullet is over\n\n"
constexpr game::StrImm bullet_pen_limit_exceeded_nl {75805}; // "bullet pen limit exceeded\n"
constexpr game::StrImm bullet_reached_world_nl {75804}; // "bullet reached world\n"
constexpr game::StrImm bullets_nl_nl {75800}; // " bullets *\n\n"
constexpr game::StrImm continuing_thru_nl {75803}; // ", continuing thru\n"
constexpr game::StrImm firing {75799}; // "*** firing "
constexpr game::StrImm firing_a_bullet_nl {75801}; // "* firing a bullet *\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm weapons_guncock_wav {56970}; // "weapons/guncock.wav"
constexpr game::StrImm weapons_shotgn2_wav {56974}; // "weapons/shotgn2.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_w_shotguns.qc:21
glm::vec3 cu_SpreadVector (glm::vec3 cu_dir, glm::vec3 cu_spread)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SpreadVector);
	float t0;
	glm::vec3 v0;
	// return cu_dir + cu_crandom()*cu_spread_x*v_right + cu_crandom()*cu_spread_y*v_up;
	t0 = qc::cu_crandom () * cu_spread.x;
	v0 = cu_dir + (t0 * G->v_right);
	t0 = qc::cu_crandom () * cu_spread.y;
	return v0 + (t0 * G->v_up);
}

// copper/cu_w_shotguns.qc:32
glm::vec3 cu_BulletImpact (float cu_damage, glm::vec3 cu_dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_BulletImpact);
	glm::vec3 cu_vel, cu_org, v0;
	// cu_vel = normalize(cu_dir + v_up*cu_crandom() + v_right*cu_crandom());
	F (OFS_RETURN) = qc::cu_crandom ();
	v0 = cu_dir + (G->v_up * F (OFS_RETURN));
	F (OFS_RETURN) = qc::cu_crandom ();
	cu_vel = qbi::normalize (v0 + (G->v_right * F (OFS_RETURN)));
	// cu_vel = cu_vel + 2*trace_plane_normal;
	cu_vel = cu_vel + (2.0f * G->trace_plane_normal);
	// cu_org = trace_endpos - cu_dir*4;
	cu_org = G->trace_endpos - (cu_dir * 4.0f);
	// if (trace_ent.takedamage)
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		// cu_SpawnBlood (cu_org, cu_vel*40, cu_damage);
		qc::cu_SpawnBlood (cu_org, cu_vel * 40.0f, cu_damage);
		// cu_AddMultiDamage (trace_ent, cu_damage);
		qc::cu_AddMultiDamage (G->trace_ent, cu_damage);
		// return cu_org;
		return cu_org;
	}
	// else cu_gunshot(cu_org);
	qc::cu_gunshot (cu_org);
	// return cu_org;
	return cu_org;
}

// copper/cu_w_shotguns.qc:51
float cu_HasBeenShotToDeath (Ent cu_t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_HasBeenShotToDeath);
	float t0;
	// if (cu_t.cu_multi_dmg < cu_t.health) return cu_FALSE;
	if (E (cu_t)->cu_multi_dmg < E (cu_t)->health)
	{
		return 0.0f;
	}
	// if (cu_DamageCanKill(cu_t,cu_t.cu_multi_dmg)) return cu_TRUE;
	t0 = qc::cu_DamageCanKill (cu_t, E (cu_t)->cu_multi_dmg) != 0.0f;
	if (QI (t0))
	{
		return 1.0f;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_w_shotguns.qc:65
void cu_FireBullets (Ent self, float cu_shotcount, glm::vec3 cu_dir, glm::vec3 cu_spread)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_FireBullets);
	float cu_s, cu_lim, t0, t2, t3;
	int cu_ig;
	glm::vec3 cu_src, cu_direction;
	// if (cu_shotcount <= 0) return;
	if (cu_shotcount <= 0.0f)
	{
		return;
	}
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// if (cu_trace_debug) cu_dprint3("*** firing ", ftos(cu_shotcount), " bullets *\n\n");
	if (G->cu_trace_debug != 0.0f)
	{
		qc::cu_dprint3 (qstr::firing, game::Str (QI (bi::ftos (cu_shotcount).bits ())), qstr::bullets_nl_nl);
	}
	// for (cu_s = 0; cu_s < cu_shotcount; cu_s++)
	cu_s = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(cu_s < cu_shotcount))
			break;
		// cu_src = self.origin + v_forward*10;
		cu_src = self->origin + (G->v_forward * 10.0f);
		// cu_src_z = self.absmin_z + self.size_z * 0.7;
		cu_src.z = self->absmin.z + (self->size.z * 0.699999988f);
		// cu_direction = cu_SpreadVector(cu_dir, cu_spread);
		cu_direction = qc::cu_SpreadVector (cu_dir, cu_spread);
		// if (cu_trace_debug) dprint("* firing a bullet *\n");
		if (G->cu_trace_debug != 0.0f)
		{
			bi::dprint (qstr::firing_a_bullet_nl);
		}
		// cu_lim = 0;
		cu_lim = 0.0f;
		// for (cu_ig = self; cu_ig != world; cu_lim++) // ig == world if we hit a wall or hit nothing
		cu_ig = self.ofs ();
		for (;;)
		{
			frame.loop ();
			if (!(cu_ig != G->world.ofs ()))
				break;
			// cu_traceline2(cu_src, cu_src + cu_direction*2048, cu_ig, 0);
			qc::cu_traceline2 (cu_src, cu_src + (cu_direction * 2048.0f), Ent (cu_ig), 0.0f);
			// if (trace_ent == self)
			if (G->trace_ent == self)
			{
				// return; // some notrace shit happened
				return;
			}
			// if (trace_ent.takedamage &&
			t0 = E (G->trace_ent)->takedamage;
			t2 = t0 != 0.0f;
			if (QI (t2))
			{
				// (trace_ent.flags & cu_FL_MONSTER || trace_ent.classname == "player" ) &&
				t2 = (float)((int)E (G->trace_ent)->flags & (int)qk::FL_MONSTER);
				t3 = t2 != 0.0f;
				if (!QI (t3))
				{
					t3 = QCPP_SEQ (E (G->trace_ent)->classname, qstr::player);
				}
				t2 = t2 || t3;
			}
			t0 = t0 && t2;
			if (QI (t0))
			{
				// cu_HasBeenShotToDeath(trace_ent) )
				F (OFS_RETURN) = qc::cu_HasBeenShotToDeath (G->trace_ent);
			}
			if (t0 && F (OFS_RETURN))
			{
				// cu_BulletImpact (2+2*random(), cu_direction);
				t0 = 2.0f * qbi::random ();
				qc::cu_BulletImpact (2.0f + t0, cu_direction);
				// cu_src = trace_endpos + cu_direction * 0.1;
				cu_src = G->trace_endpos + (cu_direction * 0.100000001f);
				// cu_ig = trace_ent;
				cu_ig = G->trace_ent.ofs ();
				// if (cu_trace_debug) cu_dprint3("bullet hit ", cu_ig.classname, ", continuing thru\n");
				if (G->cu_trace_debug != 0.0f)
				{
					qc::cu_dprint3 (qstr::bullet_hit, E (cu_ig)->classname, qstr::continuing_thru_nl);
				}
				// else
				// if (cu_trace_debug) dprint("bullet reached world\n");
			}
			else
			{
				if (G->cu_trace_debug != 0.0f)
				{
					bi::dprint (qstr::bullet_reached_world_nl);
				}
				// cu_ig = world;
				cu_ig = G->world.ofs ();
				// if (cu_lim > 8)
			}
			if (cu_lim > 8.0f)
			{
				// dprint("bullet pen limit exceeded\n");
				bi::dprint (qstr::bullet_pen_limit_exceeded_nl);
				// break;
				break;
			}
			// }
			cu_lim = cu_lim + 1.0f;
		}
		// if (trace_fraction != 1.0)
		if (G->trace_fraction != 1.0f)
		{
			// cu_BulletImpact (4, cu_direction);
			qc::cu_BulletImpact (4.0f, cu_direction);
		}
		// if (cu_trace_debug) dprint("bullet is over\n\n");
		if (G->cu_trace_debug != 0.0f)
		{
			bi::dprint (qstr::bullet_is_over_nl_nl);
		}
		// }
		cu_s = cu_s + 1.0f;
	}
	// }
}

// copper/cu_w_shotguns.qc:138
void cu_W_FireShotgun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_FireShotgun);
	int t0;
	glm::vec3 cu_dir;
	// sound (self, cu_CHAN_WEAPON, "weapons/guncock.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_guncock_wav, 1.0f, qk::ATTN_NORM);
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 793590, -2.0f);
	// makevectors(self.v_angle);
	bi::makevectors (E (G->self)->v_angle);
	// self.currentammo = self.ammo_shells = self.ammo_shells - 1;
	t0 = QI (E (G->self)->ammo_shells - 1.0f);
	game::self ().set (&qfields::ammo_shells, QF (t0));
	game::self ().set (&qfields::currentammo, QF (t0));
	// cu_dir = aim (self, cu_AUTOAIM_DIST);
	cu_dir = qc::aim (G->self, qk::cu_AUTOAIM_DIST);
	// cu_ClearMultiDamage ();
	qc::cu_ClearMultiDamage ();
	// cu_FireBullets (6, cu_dir, '0.04 0.04 0');
	qc::cu_FireBullets (game::self (), 6.0f, cu_dir, glm::vec3 (0.0399999991f, 0.0399999991f, 0.0f));
	// self.cu_attack_finished = time + 0.5;
	game::self ().set (&qfields::cu_attack_finished, G->time + 0.5f);
	// cu_ApplyMultiDamage ();
	qc::cu_ApplyMultiDamage (0.0f);
	// }
}

// copper/cu_w_shotguns.qc:170
void cu_W_FireSuperShotgun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_FireSuperShotgun);
	float t0;
	glm::vec3 cu_dir;
	// if (self.currentammo == 1)
	if (E (G->self)->currentammo == 1.0f)
	{
		// if (self.items & cu_IT_SHOTGUN)
		if ((float)((int)E (G->self)->items & (int)qk::IT_SHOTGUN) != 0.0f)
		{
			// cu_W_FireShotgun ();
			qc::cu_W_FireShotgun ();
		}
		// return;
		return;
	}
	// sound (self ,cu_CHAN_WEAPON, "weapons/shotgn2.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_shotgn2_wav, 1.0f, qk::ATTN_NORM);
	// self.punchangle_x = -4;
	QSETF (G->self, fld::punchangle_x, 793630, -4.0f);
	// self.currentammo = self.ammo_shells = self.ammo_shells - 2;
	t0 = E (G->self)->ammo_shells - 2.0f;
	game::self ().set (&qfields::ammo_shells, t0);
	game::self ().set (&qfields::currentammo, t0);
	// cu_dir = aim (self, cu_AUTOAIM_DIST);
	cu_dir = qc::aim (G->self, qk::cu_AUTOAIM_DIST);
	// cu_ClearMultiDamage ();
	qc::cu_ClearMultiDamage ();
	// cu_FireBullets (14, cu_dir, '0.14 0.08 0');
	qc::cu_FireBullets (game::self (), 14.0f, cu_dir, glm::vec3 (0.140000001f, 0.0799999982f, 0.0f));
	// self.cu_attack_finished = time + 0.7;
	game::self ().set (&qfields::cu_attack_finished, G->time + 0.699999988f);
	// cu_ApplyMultiDamage ();
	qc::cu_ApplyMultiDamage (0.0f);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_SpreadVector ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_SpreadVector (QV (OFS_PARM0), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void cu_BulletImpact ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_BulletImpact (F (OFS_PARM0), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void cu_HasBeenShotToDeath ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_HasBeenShotToDeath (Ent (I (OFS_PARM0)));
}
void cu_FireBullets ()
{
	float* const qg = qcvm->globals;
	qc::cu_FireBullets (game::self (), F (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void cu_W_FireShotgun ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_FireShotgun ();
	QCPP_DONEG ();
}
void cu_W_FireSuperShotgun ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_FireSuperShotgun ();
	QCPP_DONEG ();
}
} // namespace qct
