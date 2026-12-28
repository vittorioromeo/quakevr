// cu_w_lightning.cpp -- the game code of QuakeC's copper/cu_w_lightning.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_w_lightning.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "../vr_radiuslist.h"

namespace
{
namespace fld
{
constexpr int cu_customflags = 4335;
constexpr int velocity_z = 18;
constexpr int punchangle_x = 25;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_W_ChainLightning = 22092;
constexpr int cu_LightningBeam = 22093;
constexpr int cu_W_FireLightning = 22094;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm weapons_lhit_wav {57012}; // "weapons/lhit.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_w_lightning.qc:26
void cu_W_ChainLightning (Ent self, glm::vec3 cu_start, Ent cu_from, float dmg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_ChainLightning);
	// self still attacker (player)
	glm::vec3 cu_dir = qbi::normalize (cu_start - self->origin);
	RadiusList inRange (cu_start + (cu_dir * 120.0f), 100.0f);
	int cu_head = inRange.next ();
	int cu_targ = cu_from.ofs ();
	float cu_len = qk::cu_A_SHITLOAD;
	while (frame.turn () && cu_head)
	{
		if ((cu_head != cu_from.ofs ()) && E (cu_head)->takedamage &&
		    !(float)((int)E (cu_head)->cu_customflags & (int)qk::cu_CFL_ZAPPED) &&
		    (E (cu_head)->movetype >= qk::MOVETYPE_WALK) && (E (cu_head)->movetype <= qk::MOVETYPE_FLY))
		{
			glm::vec3 cu_h_org = qc::cu_BoundsCenter (Ent (cu_head));
			qc::cu_traceline2 (cu_start, cu_h_org, cu_from, 0.0f);
			if (G->trace_ent.ofs () == cu_head)
			{
				float cu_dist = qbi::vlen (cu_h_org - cu_start);
				float cu_dot = qdot (qbi::normalize (cu_h_org - cu_start), cu_dir);
				if (cu_dist <= cu_len)
				{
					float cu_zpc = bi::pointcontents (E (cu_from)->origin);
					if ((cu_dot > 0.824999988f) || ((cu_dist < 72.0f) && (cu_dot > 0.725000024f)) ||
					    ((cu_dot > 0.25f) && ((cu_zpc == qk::CONTENT_WATER) || (cu_zpc == qk::CONTENT_SLIME)) &&
					     (bi::pointcontents (E (cu_head)->origin) == cu_zpc)))
					{
						cu_targ = cu_head;
						cu_len = cu_dist;
					}
				}
			}
		}
		cu_head = inRange.next ();
	}
	if (cu_targ != cu_from.ofs ())
	{
		qc::cu_LightningBeam (self, cu_start, E (cu_targ)->origin, cu_from, dmg);
	}
}

// copper/cu_w_lightning.qc:85
void cu_LightningBeam (Ent self, glm::vec3 cu_start, glm::vec3 cu_limit, Ent cu_from, float cu_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_LightningBeam);
	int cu_targ = I (77361); // (read before written on a path: the VM's slot)
	glm::vec3 cu_left = cu_limit - cu_start;
	cu_left = qc::cu_Vector (0.0f - cu_left.y, cu_left.x, 0.0f);
	if (!qvnot (cu_left))
	{
		cu_left = qbi::normalize (cu_left) * 12.0f;
	}
	else
	{
		bi::makevectors (E (cu_from)->angles);
		cu_left = G->v_right * -12.0f;
	}
	qc::cu_traceline2 (cu_start, cu_limit, cu_from, 0.0f);
	glm::vec3 cu_end = G->trace_endpos;
	if (E (G->trace_ent)->takedamage && !(float)((int)E (G->trace_ent)->cu_customflags & (int)qk::cu_CFL_ZAPPED))
	{
		cu_targ = G->trace_ent.ofs ();
		QSETF (cu_targ, fld::cu_customflags, 793224, (float)((int)E (cu_targ)->cu_customflags | (int)qk::cu_CFL_ZAPPED));
		if (((E (cu_targ)->solid == qk::SOLID_BBOX || E (cu_targ)->solid == qk::SOLID_SLIDEBOX) && E (cu_targ)->movetype) &&
		    E (cu_targ)->movetype != qk::MOVETYPE_PUSH)
		{
			cu_end = G->trace_endpos;
			if (QCPP_SEQ (self->classname, qstr::player))
			{
				if (QCPP_SEQ (E (cu_targ)->classname, qstr::player))
				{
					QSETF (cu_targ, fld::velocity_z, 793248, E (cu_targ)->velocity.z + 400.0f);
				}
				if (cu_damage > 4.0f)
				{
					// 30 12 6 4
					qc::cu_W_ChainLightning (self, cu_end, Ent (cu_targ), qbi::ceil ((cu_damage / 3.0f) + 2.0f));
				}
			}
		}
		qc::cu_AddMultiDamage (Ent (cu_targ), cu_damage);
		bi::particle (cu_end, glm::vec3 (0.0f, 0.0f, 100.0f), 225.0f, cu_damage * 4.0f);
	}
	if (QCPP_SEQ (self->classname, qstr::monster_shambler))
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING1);
	}
	else
	{
		if (cu_targ != G->world.ofs ())
		{
			qc::sound (Ent (cu_targ), qk::CHAN_BODY, qstr::weapons_lhit_wav, 1.0f, qk::ATTN_NORM);
		}
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
	}
	qc::WriteEntity (to::everyoneLossy (), cu_from);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	qc::WriteCoord (to::everyoneLossy (), cu_start.x);
	qc::WriteCoord (to::everyoneLossy (), cu_start.y);
	qc::WriteCoord (to::everyoneLossy (), cu_start.z);
	qc::WriteCoord (to::everyoneLossy (), cu_end.x);
	qc::WriteCoord (to::everyoneLossy (), cu_end.y);
	qc::WriteCoord (to::everyoneLossy (), cu_end.z);
	// tone down the side prongs or the LG is a total scythe vs crowds
	cu_damage = cu_damage * 0.300000012f;
	qc::cu_traceline2 (cu_start + cu_left, cu_end + cu_left, cu_from, 0.0f);
	// don't add damage to any target twice
	if (E (G->trace_ent)->takedamage && !(float)((int)E (G->trace_ent)->cu_customflags & (int)qk::cu_CFL_ZAPPED))
	{
		G->trace_ent.set (&qfields::cu_customflags, (float)((int)E (G->trace_ent)->cu_customflags | (int)qk::cu_CFL_ZAPPED));
		bi::particle (G->trace_endpos, glm::vec3 (0.0f, 0.0f, 100.0f), 225.0f, cu_damage * 4.0f);
		qc::cu_AddMultiDamage (G->trace_ent, cu_damage);
	}
	qc::cu_traceline2 (cu_start - cu_left, cu_end - cu_left, cu_from, 0.0f);
	if (E (G->trace_ent)->takedamage && !(float)((int)E (G->trace_ent)->cu_customflags & (int)qk::cu_CFL_ZAPPED))
	{
		G->trace_ent.set (&qfields::cu_customflags, (float)((int)E (G->trace_ent)->cu_customflags | (int)qk::cu_CFL_ZAPPED));
		bi::particle (G->trace_endpos, glm::vec3 (0.0f, 0.0f, 100.0f), 225.0f, cu_damage * 4.0f);
		qc::cu_AddMultiDamage (G->trace_ent, cu_damage);
	}
}

// copper/cu_w_lightning.qc:301
void cu_W_FireLightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_FireLightning);
	if (E (G->self)->ammo_cells < 1.0f)
	{
		qc::cu_W_SelectBestWeapon (game::self ());
		return;
	}
	if (E (G->self)->waterlevel > 1.0f)
	{
		float cu_cells = E (G->self)->ammo_cells;
		game::self ().set (&qfields::ammo_cells, 0.0f);
		qc::cu_W_SetCurrentAmmo (game::self ());
		qc::cu_T_RadiusDamage (G->self, G->self, 35.0f * cu_cells, G->world, qk::cu_DMGTYPE_EXPLOSION);
		return;
	}
	if (E (G->self)->cu_width < G->time)
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_lhit_wav, 1.0f, qk::ATTN_NORM);
		game::self ().set (&qfields::cu_width, G->time + 0.600000024f);
	}
	QSETF (G->self, fld::punchangle_x, 793406, -2.0f);
	float t0 = E (G->self)->ammo_cells - 1.0f;
	game::self ().set (&qfields::ammo_cells, t0);
	game::self ().set (&qfields::currentammo, t0);
	glm::vec3 cu_org = (E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) + (G->v_forward * 8.0f);
	qc::cu_traceline2 (cu_org, cu_org + (G->v_forward * 720.0f), G->self, qk::cu_TRACE_NOMONSTERS);
	qc::cu_ClearMultiDamage ();
	qc::cu_LightningBeam (game::self (), cu_org, G->trace_endpos + (G->v_forward * 8.0f), G->self, 30.0f);
	qc::cu_ApplyMultiDamage (qk::cu_DMGTYPE_LIGHTNING);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
