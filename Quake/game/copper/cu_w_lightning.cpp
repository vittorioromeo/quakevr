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
namespace g
{
} // namespace g
namespace fld
{
constexpr int cu_customflags = 4335;
constexpr int velocity_z = 18;
constexpr int punchangle_x = 25;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float t2 = F (87873); // (read before written on a path: the VM's slot)
	float cu_len, cu_dist, cu_dot, cu_zpc, t1;
	int cu_head, cu_targ;
	glm::vec3 cu_dir, cu_h_org;
	bool t0;
	// cu_dir = normalize(cu_start - self.origin); // self still attacker (player)
	cu_dir = qbi::normalize (cu_start - self->origin);
	// cu_head = findradius(cu_start + cu_dir * 120, 100);
	RadiusList inRange (cu_start + (cu_dir * 120.0f), 100.0f);
	cu_head = inRange.next ();
	// cu_targ = cu_from;
	cu_targ = cu_from.ofs ();
	// cu_len = cu_A_SHITLOAD;
	cu_len = qk::cu_A_SHITLOAD;
	// while (cu_head)
	for (;;)
	{
		frame.loop ();
		if (!cu_head)
			break;
		// if (cu_head != cu_from &&
		// cu_head.takedamage &&
		t1 = E (cu_head)->takedamage;
		t0 = (cu_head != cu_from.ofs ()) && t1;
		if (t0)
		{
			// !(cu_head.cu_customflags & cu_CFL_ZAPPED) &&
			t1 = !(float)((int)E (cu_head)->cu_customflags & (int)qk::cu_CFL_ZAPPED);
		}
		t0 = t0 && t1;
		if (t0)
		{
			// (cu_head.movetype >= cu_MOVETYPE_WALK && cu_head.movetype <= cu_MOVETYPE_FLY))
			t1 = E (cu_head)->movetype >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			if (QI (t1))
			{
				t2 = E (cu_head)->movetype <= qk::MOVETYPE_FLY;
			}
			t1 = t1 && t2;
		}
		if (t0 && t1)
		{
			// cu_h_org = cu_BoundsCenter(cu_head);
			cu_h_org = qc::cu_BoundsCenter (Ent (cu_head));
			// cu_traceline2(cu_start, cu_h_org, cu_from, 0);
			qc::cu_traceline2 (cu_start, cu_h_org, cu_from, 0.0f);
			// if (trace_ent == cu_head)
			if (G->trace_ent.ofs () == cu_head)
			{
				// cu_dist = vlen(cu_h_org - cu_start);
				cu_dist = qbi::vlen (cu_h_org - cu_start);
				// cu_dot = normalize(cu_h_org - cu_start) * cu_dir;
				cu_dot = qdot (qbi::normalize (cu_h_org - cu_start), cu_dir);
				// if (cu_dist <= cu_len)
				if (cu_dist <= cu_len)
				{
					// cu_zpc = pointcontents(cu_from.origin);
					cu_zpc = bi::pointcontents (E (cu_from)->origin);
					// if ( cu_dot > 0.825 ||
					t0 = cu_dot > 0.824999988f;
					if (!t0)
					{
						// (cu_dist < 72 && cu_dot > 0.725) ||
						t2 = cu_dot > 0.725000024f;
						t1 = (cu_dist < 72.0f) && t2;
					}
					t0 = t0 || t1;
					if (!t0)
					{
						// (cu_dot > 0.25 && (cu_zpc == cu_CONTENT_WATER || cu_zpc == cu_CONTENT_SLIME) && pointcontents(cu_head.origin) == cu_zpc ) )
						t1 = cu_dot > 0.25f;
						if (QI (t1))
						{
							t2 = (cu_zpc == qk::CONTENT_WATER) || (cu_zpc == qk::CONTENT_SLIME);
						}
						t1 = t1 && t2;
						if (QI (t1))
						{
							t2 = bi::pointcontents (E (cu_head)->origin) == cu_zpc;
						}
						t1 = t1 && t2;
					}
					if (t0 || t1)
					{
						// cu_targ = cu_head;
						cu_targ = cu_head;
						// cu_len = cu_dist;
						cu_len = cu_dist;
					}
					// cu_head = cu_head.chain;
				}
			}
		}
		cu_head = inRange.next ();
	}
	// }
	// if (cu_targ != cu_from)
	if (cu_targ != cu_from.ofs ())
	{
		// cu_LightningBeam(cu_start, cu_targ.origin, cu_from, dmg);
		qc::cu_LightningBeam (self, cu_start, E (cu_targ)->origin, cu_from, dmg);
	}
	// }
}

// copper/cu_w_lightning.qc:85
void cu_LightningBeam (Ent self, glm::vec3 cu_start, glm::vec3 cu_limit, Ent cu_from, float cu_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_LightningBeam);
	float t5, t6;
	int cu_targ = I (77361); // (read before written on a path: the VM's slot)
	glm::vec3 cu_left, cu_end;
	// cu_left = cu_limit - cu_start;
	cu_left = cu_limit - cu_start;
	// cu_left = cu_Vector(0 - cu_left_y, cu_left_x, 0);
	cu_left = qc::cu_Vector (0.0f - cu_left.y, cu_left.x, 0.0f);
	// if (cu_left) {
	if (!qvnot (cu_left))
	{
		// cu_left = normalize(cu_left) * 12;
		cu_left = qbi::normalize (cu_left) * 12.0f;
		// } else {
		// makevectors(cu_from.angles);
	}
	else
	{
		bi::makevectors (E (cu_from)->angles);
		// cu_left = v_right * -12;
		cu_left = G->v_right * -12.0f;
		// cu_traceline2(cu_start, cu_limit, cu_from, 0);
	}
	qc::cu_traceline2 (cu_start, cu_limit, cu_from, 0.0f);
	// cu_end = trace_endpos;
	cu_end = G->trace_endpos;
	// if (trace_ent.takedamage && !(trace_ent.cu_customflags & cu_CFL_ZAPPED))
	t5 = E (G->trace_ent)->takedamage;
	t6 = t5 != 0.0f;
	if (QI (t6))
	{
		t6 = !(float)((int)E (G->trace_ent)->cu_customflags & (int)qk::cu_CFL_ZAPPED);
	}
	if (t5 && t6)
	{
		// cu_targ = trace_ent;
		cu_targ = G->trace_ent.ofs ();
		// cu_targ.cu_customflags |= cu_CFL_ZAPPED;
		t6 = QF (QCPP_ADDRESS (cu_targ, fld::cu_customflags, 793224));
		QCPP_STOREP (QI (t6), QI ((float)((int)E (cu_targ)->cu_customflags | (int)qk::cu_CFL_ZAPPED)));
		// if ((cu_targ.solid == cu_SOLID_BBOX || cu_targ.solid == cu_SOLID_SLIDEBOX) &&
		t5 = E (cu_targ)->solid == qk::SOLID_BBOX || E (cu_targ)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		// cu_targ.movetype && cu_targ.movetype != cu_MOVETYPE_PUSH)
		t6 = E (cu_targ)->movetype;
		if ((t5 && t6) && E (cu_targ)->movetype != qk::MOVETYPE_PUSH)
		{
			// cu_end = trace_endpos;
			cu_end = G->trace_endpos;
			// if (self.classname == "player")
			if (QCPP_SEQ (self->classname, qstr::player))
			{
				// if (cu_targ.classname == "player")
				if (QCPP_SEQ (E (cu_targ)->classname, qstr::player))
				{
					// cu_targ.velocity_z = cu_targ.velocity_z + 400;
					QSETF (cu_targ, fld::velocity_z, 793248, E (cu_targ)->velocity.z + 400.0f);
				}
				// if (cu_damage > 4)
				if (cu_damage > 4.0f)
				{
					// cu_W_ChainLightning(cu_end, cu_targ, ceil(cu_damage / 3 + 2)); // 30 12 6 4
					qc::cu_W_ChainLightning (self, cu_end, Ent (cu_targ), qbi::ceil ((cu_damage / 3.0f) + 2.0f));
				}
				// cu_AddMultiDamage (cu_targ, cu_damage);
			}
		}
		qc::cu_AddMultiDamage (Ent (cu_targ), cu_damage);
		// particle (cu_end, '0 0 100', 225, cu_damage*4);
		bi::particle (cu_end, glm::vec3 (0.0f, 0.0f, 100.0f), 225.0f, cu_damage * 4.0f);
	}
	// if (self.classname == "monster_shambler")
	if (QCPP_SEQ (self->classname, qstr::monster_shambler))
	{
		// WriteByte (cu_MSG_BROADCAST, cu_SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		// WriteByte (cu_MSG_BROADCAST, cu_TE_LIGHTNING1);
		qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING1);
		// else
		// if (cu_targ != world)
	}
	else
	{
		if (cu_targ != G->world.ofs ())
		{
			// sound (cu_targ, cu_CHAN_BODY, "weapons/lhit.wav", 1, cu_ATTN_NORM);
			qc::sound (Ent (cu_targ), qk::CHAN_BODY, qstr::weapons_lhit_wav, 1.0f, qk::ATTN_NORM);
		}
		// WriteByte (cu_MSG_BROADCAST, cu_SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		// WriteByte (cu_MSG_BROADCAST, cu_TE_LIGHTNING2);
		qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
		// WriteEntity (cu_MSG_BROADCAST, cu_from); WriteByte (cu_MSG_BROADCAST, 0);
	}
	qc::WriteEntity (to::everyoneLossy (), cu_from);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteCoord (cu_MSG_BROADCAST, cu_start_x);
	qc::WriteCoord (to::everyoneLossy (), cu_start.x);
	// WriteCoord (cu_MSG_BROADCAST, cu_start_y);
	qc::WriteCoord (to::everyoneLossy (), cu_start.y);
	// WriteCoord (cu_MSG_BROADCAST, cu_start_z);
	qc::WriteCoord (to::everyoneLossy (), cu_start.z);
	// WriteCoord (cu_MSG_BROADCAST, cu_end_x);
	qc::WriteCoord (to::everyoneLossy (), cu_end.x);
	// WriteCoord (cu_MSG_BROADCAST, cu_end_y);
	qc::WriteCoord (to::everyoneLossy (), cu_end.y);
	// WriteCoord (cu_MSG_BROADCAST, cu_end_z);
	qc::WriteCoord (to::everyoneLossy (), cu_end.z);
	// cu_damage *= 0.3; // tone down the side prongs or the LG is a total scythe vs crowds
	cu_damage = cu_damage * 0.300000012f;
	// cu_traceline2(cu_start + cu_left, cu_end + cu_left, cu_from, 0);
	qc::cu_traceline2 (cu_start + cu_left, cu_end + cu_left, cu_from, 0.0f);
	// if (trace_ent.takedamage && !(trace_ent.cu_customflags & cu_CFL_ZAPPED)) // don't add damage to any target twice
	t5 = E (G->trace_ent)->takedamage;
	t6 = t5 != 0.0f;
	if (QI (t6))
	{
		t6 = !(float)((int)E (G->trace_ent)->cu_customflags & (int)qk::cu_CFL_ZAPPED);
	}
	if (t5 && t6)
	{
		// trace_ent.cu_customflags |= cu_CFL_ZAPPED;
		G->trace_ent.set (&qfields::cu_customflags, (float)((int)E (G->trace_ent)->cu_customflags | (int)qk::cu_CFL_ZAPPED));
		// particle (trace_endpos, '0 0 100', 225, cu_damage*4);
		bi::particle (G->trace_endpos, glm::vec3 (0.0f, 0.0f, 100.0f), 225.0f, cu_damage * 4.0f);
		// cu_AddMultiDamage (trace_ent, cu_damage);
		qc::cu_AddMultiDamage (G->trace_ent, cu_damage);
	}
	// cu_traceline2(cu_start - cu_left, cu_end - cu_left, cu_from, 0);
	qc::cu_traceline2 (cu_start - cu_left, cu_end - cu_left, cu_from, 0.0f);
	// if (trace_ent.takedamage && !(trace_ent.cu_customflags & cu_CFL_ZAPPED))
	t5 = E (G->trace_ent)->takedamage;
	t6 = t5 != 0.0f;
	if (QI (t6))
	{
		t6 = !(float)((int)E (G->trace_ent)->cu_customflags & (int)qk::cu_CFL_ZAPPED);
	}
	if (t5 && t6)
	{
		// trace_ent.cu_customflags |= cu_CFL_ZAPPED;
		G->trace_ent.set (&qfields::cu_customflags, (float)((int)E (G->trace_ent)->cu_customflags | (int)qk::cu_CFL_ZAPPED));
		// particle (trace_endpos, '0 0 100', 225, cu_damage*4);
		bi::particle (G->trace_endpos, glm::vec3 (0.0f, 0.0f, 100.0f), 225.0f, cu_damage * 4.0f);
		// cu_AddMultiDamage (trace_ent, cu_damage);
		qc::cu_AddMultiDamage (G->trace_ent, cu_damage);
	}
	// }
}

// copper/cu_w_lightning.qc:301
void cu_W_FireLightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_W_FireLightning);
	float cu_cells, t0;
	glm::vec3 cu_org;
	// if (self.ammo_cells < 1)
	if (E (G->self)->ammo_cells < 1.0f)
	{
		// cu_W_SelectBestWeapon();
		qc::cu_W_SelectBestWeapon (game::self ());
		// return;
		return;
	}
	// if (self.waterlevel > 1)
	if (E (G->self)->waterlevel > 1.0f)
	{
		// cu_cells = self.ammo_cells;
		cu_cells = E (G->self)->ammo_cells;
		// self.ammo_cells = 0;
		game::self ().set (&qfields::ammo_cells, 0.0f);
		// cu_W_SetCurrentAmmo ();
		qc::cu_W_SetCurrentAmmo (game::self ());
		// cu_T_RadiusDamage (self, self, 35*cu_cells, world, cu_DMGTYPE_EXPLOSION);
		qc::cu_T_RadiusDamage (G->self, G->self, 35.0f * cu_cells, G->world, qk::cu_DMGTYPE_EXPLOSION);
		// return;
		return;
	}
	// if (self.cu_width < time)
	if (E (G->self)->cu_width < G->time)
	{
		// sound (self, cu_CHAN_WEAPON, "weapons/lhit.wav", 1, cu_ATTN_NORM);
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_lhit_wav, 1.0f, qk::ATTN_NORM);
		// self.cu_width = time + 0.6;
		game::self ().set (&qfields::cu_width, G->time + 0.600000024f);
	}
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 793406, -2.0f);
	// self.currentammo = self.ammo_cells = self.ammo_cells - 1;
	t0 = E (G->self)->ammo_cells - 1.0f;
	game::self ().set (&qfields::ammo_cells, t0);
	game::self ().set (&qfields::currentammo, t0);
	// cu_org = self.origin + '0 0 16'+ v_forward * 8;
	cu_org = (E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) + (G->v_forward * 8.0f);
	// cu_traceline2(cu_org, cu_org + v_forward * 720, self, cu_TRACE_NOMONSTERS);
	qc::cu_traceline2 (cu_org, cu_org + (G->v_forward * 720.0f), G->self, qk::cu_TRACE_NOMONSTERS);
	// cu_ClearMultiDamage();
	qc::cu_ClearMultiDamage ();
	// cu_LightningBeam(cu_org, trace_endpos + v_forward * 8, self, 30);
	qc::cu_LightningBeam (game::self (), cu_org, G->trace_endpos + (G->v_forward * 8.0f), G->self, 30.0f);
	// cu_ApplyMultiDamage(cu_DMGTYPE_LIGHTNING);
	qc::cu_ApplyMultiDamage (qk::cu_DMGTYPE_LIGHTNING);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_W_ChainLightning ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_ChainLightning (game::self (), QV (OFS_PARM0), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void cu_LightningBeam ()
{
	float* const qg = qcvm->globals;
	qc::cu_LightningBeam (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void cu_W_FireLightning ()
{
	float* const qg = qcvm->globals;
	qc::cu_W_FireLightning ();
	QCPP_DONEG ();
}
} // namespace qct
