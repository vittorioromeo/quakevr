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
namespace fld
{
constexpr int punchangle_x = 25;
} // namespace fld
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
	float t0 = qc::cu_crandom () * cu_spread.x;
	glm::vec3 v0 = cu_dir + (t0 * G->v_right);
	t0 = qc::cu_crandom () * cu_spread.y;
	return v0 + (t0 * G->v_up);
}

// copper/cu_w_shotguns.qc:32
glm::vec3 cu_BulletImpact (float cu_damage, glm::vec3 cu_dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_BulletImpact);
	float t90 = qc::cu_crandom ();
	glm::vec3 v0 = cu_dir + (G->v_up * t90);
	float t91 = qc::cu_crandom ();
	glm::vec3 cu_vel = qbi::normalize (v0 + (G->v_right * t91));
	cu_vel = cu_vel + (2.0f * G->trace_plane_normal);
	glm::vec3 cu_org = G->trace_endpos - (cu_dir * 4.0f);
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		qc::cu_SpawnBlood (cu_org, cu_vel * 40.0f, cu_damage);
		qc::cu_AddMultiDamage (G->trace_ent, cu_damage);
		return cu_org;
	}
	qc::cu_gunshot (cu_org);
	return cu_org;
}

// copper/cu_w_shotguns.qc:51
float cu_HasBeenShotToDeath (Ent cu_t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_HasBeenShotToDeath);
	if (E (cu_t)->cu_multi_dmg < E (cu_t)->health)
	{
		return 0.0f;
	}
	if (qc::cu_DamageCanKill (cu_t, E (cu_t)->cu_multi_dmg) != 0.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// copper/cu_w_shotguns.qc:65
void cu_FireBullets (Ent self, float cu_shotcount, glm::vec3 cu_dir, glm::vec3 cu_spread)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_FireBullets);
	float t90;
	if (cu_shotcount <= 0.0f)
	{
		return;
	}
	bi::makevectors (self->v_angle);
	if (G->cu_trace_debug != 0.0f)
	{
		qc::cu_dprint3 (qstr::firing, game::Str (QI (bi::ftos (cu_shotcount).bits ())), qstr::bullets_nl_nl);
	}
	float cu_s = 0.0f;
	while (frame.turn () && (cu_s < cu_shotcount))
	{
		glm::vec3 cu_src = self->origin + (G->v_forward * 10.0f);
		cu_src.z = self->absmin.z + (self->size.z * 0.699999988f);
		glm::vec3 cu_direction = qc::cu_SpreadVector (cu_dir, cu_spread);
		if (G->cu_trace_debug != 0.0f)
		{
			bi::dprint (qstr::firing_a_bullet_nl);
		}
		float cu_lim = 0.0f;
		// ig == world if we hit a wall or hit nothing
		int cu_ig = self.ofs ();
		while (frame.turn () && (cu_ig != G->world.ofs ()))
		{
			qc::cu_traceline2 (cu_src, cu_src + (cu_direction * 2048.0f), Ent (cu_ig), 0.0f);
			if (G->trace_ent == self)
			{
				// some notrace shit happened
				return;
			}
			float t0 = E (G->trace_ent)->takedamage && ((float)((int)E (G->trace_ent)->flags & (int)qk::FL_MONSTER) ||
			                                            QCPP_SEQ (E (G->trace_ent)->classname, qstr::player));
			if (QI (t0))
			{
				t90 = qc::cu_HasBeenShotToDeath (G->trace_ent);
			}
			if (t0 && t90)
			{
				qc::cu_BulletImpact (2.0f + (2.0f * qbi::random ()), cu_direction);
				cu_src = G->trace_endpos + (cu_direction * 0.100000001f);
				cu_ig = G->trace_ent.ofs ();
				if (G->cu_trace_debug != 0.0f)
				{
					qc::cu_dprint3 (qstr::bullet_hit, E (cu_ig)->classname, qstr::continuing_thru_nl);
				}
			}
			else
			{
				if (G->cu_trace_debug != 0.0f)
				{
					bi::dprint (qstr::bullet_reached_world_nl);
				}
				cu_ig = G->world.ofs ();
			}
			if (cu_lim > 8.0f)
			{
				bi::dprint (qstr::bullet_pen_limit_exceeded_nl);
				break;
			}
			cu_lim = cu_lim + 1.0f;
		}
		if (G->trace_fraction != 1.0f)
		{
			qc::cu_BulletImpact (4.0f, cu_direction);
		}
		if (G->cu_trace_debug != 0.0f)
		{
			bi::dprint (qstr::bullet_is_over_nl_nl);
		}
		cu_s = cu_s + 1.0f;
	}
}

// copper/cu_w_shotguns.qc:138
void cu_W_FireShotgun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_FireShotgun);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_guncock_wav, 1.0f, qk::ATTN_NORM);
	QSETF (G->self, fld::punchangle_x, 793590, -2.0f);
	bi::makevectors (E (G->self)->v_angle);
	int t0 = QI (E (G->self)->ammo_shells - 1.0f);
	game::self ().set (&qfields::ammo_shells, QF (t0));
	game::self ().set (&qfields::currentammo, QF (t0));
	glm::vec3 cu_dir = qc::aim (G->self, qk::cu_AUTOAIM_DIST);
	qc::cu_ClearMultiDamage ();
	qc::cu_FireBullets (game::self (), 6.0f, cu_dir, glm::vec3 (0.0399999991f, 0.0399999991f, 0.0f));
	game::self ().set (&qfields::cu_attack_finished, G->time + 0.5f);
	qc::cu_ApplyMultiDamage (0.0f);
}

// copper/cu_w_shotguns.qc:170
void cu_W_FireSuperShotgun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_FireSuperShotgun);
	if (E (G->self)->currentammo == 1.0f)
	{
		if ((float)((int)E (G->self)->items & (int)qk::IT_SHOTGUN) != 0.0f)
		{
			qc::cu_W_FireShotgun ();
		}
		return;
	}
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_shotgn2_wav, 1.0f, qk::ATTN_NORM);
	QSETF (G->self, fld::punchangle_x, 793630, -4.0f);
	float t0 = E (G->self)->ammo_shells - 2.0f;
	game::self ().set (&qfields::ammo_shells, t0);
	game::self ().set (&qfields::currentammo, t0);
	glm::vec3 cu_dir = qc::aim (G->self, qk::cu_AUTOAIM_DIST);
	qc::cu_ClearMultiDamage ();
	qc::cu_FireBullets (game::self (), 14.0f, cu_dir, glm::vec3 (0.140000001f, 0.0799999982f, 0.0f));
	game::self ().set (&qfields::cu_attack_finished, G->time + 0.699999988f);
	qc::cu_ApplyMultiDamage (0.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
