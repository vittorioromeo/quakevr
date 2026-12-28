// cu_ai.cpp -- the game code of QuakeC's copper/cu_ai.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/copper/cu_ai.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int enemy = 75;
constexpr int cu_search_time = 4292;
constexpr int nextthink = 46;
constexpr int targetname = 91;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_eyeline = 21869;
constexpr int cu_range = 21870;
constexpr int cu_visible = 21871;
constexpr int cu_infront = 21872;
constexpr int cu_z_overlap = 21873;
constexpr int cu_enemy_vispos = 21874;
constexpr int cu_alive = 21875;
constexpr int cu_enemy_yaw = 21876;
constexpr int cu_FacingIdeal = 21877;
constexpr int cu_enemy_aim_vertical = 21878;
constexpr int cu_LeadTarget = 21879;
constexpr int cu_enemy_priority = 21881;
constexpr int cu_ReprioritizeEnemy = 21882;
constexpr int cu_CheckClearAttack = 21883;
constexpr int cu_ai_attack_finished = 21884;
constexpr int cu_ai_check_refire = 21885;
constexpr int cu_nmspeed = 21886;
constexpr int cu_nmfast = 21887;
constexpr int cu_CheckAttack = 21888;
constexpr int cu_HuntTarget = 21889;
constexpr int cu_SightSound = 21890;
constexpr int cu_FoundTarget = 21891;
constexpr int cu_FilterTarget = 21892;
constexpr int cu_FindTarget = 21893;
constexpr int cu_ai_freeze_monster = 21894;
constexpr int cu_ai_unfreeze_monster = 21895;
constexpr int cu_path_corner_touch = 21896;
constexpr int cu_path_corner = 21897;
constexpr int cu_victim_path_expand = 21898;
constexpr int cu_ai_approach_victim = 21899;
constexpr int cu_ai_check_liquid = 21900;
constexpr int cu_ai_face = 21901;
constexpr int cu_ai_floatmove_start = 21902;
constexpr int cu_ai_floatmove_ceiltrace = 21903;
constexpr int cu_ai_floatmove_ceilcheck = 21904;
constexpr int cu_ai_fishmovecheck = 21905;
constexpr int cu_ai_floatmove_vertical_nav = 21906;
constexpr int cu_ai_floatmove_finish = 21907;
constexpr int cu_movetogoalplus = 21908;
constexpr int cu_walkmoveplus = 21909;
constexpr int cu_walkmove_jitter = 21910;
constexpr int cu_ai_rush = 21911;
constexpr int cu_ai_charge = 21912;
constexpr int cu_ai_charge_side = 21913;
constexpr int cu_ai_melee = 21914;
constexpr int cu_ai_melee_side = 21915;
constexpr int cu_ai_forward = 21916;
constexpr int cu_ai_back = 21917;
constexpr int cu_ai_pain = 21918;
constexpr int cu_ai_painforward = 21919;
constexpr int cu_ai_walk = 21920;
constexpr int cu_ai_stand = 21921;
constexpr int cu_ai_turn = 21922;
constexpr int cu_ai_run_melee = 21923;
constexpr int cu_ai_run_missile = 21924;
constexpr int cu_ai_run_slide = 21925;
constexpr int cu_ai_run = 21926;
constexpr int cu_ai_nop = 21927;
constexpr int cu_SUB_Remove = 21829;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm blob_sight1_wav {53641}; // "blob/sight1.wav"
constexpr game::StrImm boss {61606}; // "boss"
constexpr game::StrImm demon_sight2_wav {53632}; // "demon/sight2.wav"
constexpr game::StrImm dog_dsight_wav {53637}; // "dog/dsight.wav"
constexpr game::StrImm enforcer_sight1_wav {53647}; // "enforcer/sight1.wav"
constexpr game::StrImm enforcer_sight2_wav {53648}; // "enforcer/sight2.wav"
constexpr game::StrImm enforcer_sight3_wav {53649}; // "enforcer/sight3.wav"
constexpr game::StrImm enforcer_sight4_wav {53650}; // "enforcer/sight4.wav"
constexpr game::StrImm hknight_sight1_wav {53639}; // "hknight/sight1.wav"
constexpr game::StrImm knight_ksight_wav {53629}; // "knight/ksight.wav"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_axegrunt {75684}; // "monster_axegrunt"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_rotfish {75698}; // "monster_rotfish"
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_tarbaby {53521}; // "monster_tarbaby"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm ogre_ogdrag_wav {53625}; // "ogre/ogdrag.wav"
constexpr game::StrImm ogre_ogwake_wav {53628}; // "ogre/ogwake.wav"
constexpr game::StrImm path_corner {55363}; // "path_corner"
constexpr game::StrImm path_corner_with_no_targetname_at {75687}; // "path_corner with no targetname at "
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm shalrath_sight_wav {53654}; // "shalrath/sight.wav"
constexpr game::StrImm shambler_ssight_wav {53631}; // "shambler/ssight.wav"
constexpr game::StrImm soldier_sight1_wav {53652}; // "soldier/sight1.wav"
constexpr game::StrImm tried_to_freeze_the_world {75685}; // "tried to freeze the world"
constexpr game::StrImm tried_to_unfreeze_the_world {75686}; // "tried to unfreeze the world"
constexpr game::StrImm victim_path {75691}; // "victim_path"
constexpr game::StrImm wizard_wsight_wav {53634}; // "wizard/wsight.wav"
constexpr game::StrImm zombie_z_idle_wav {53636}; // "zombie/z_idle.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_ai.qc:24
glm::vec3 cu_eyeline (Ent self, Ent cu_targ)
{
	const FnFrame frame (fnum::cu_eyeline);
	glm::vec3 cu_spot1 = self->origin + self->view_ofs;
	glm::vec3 cu_spot2 = E (cu_targ)->origin + E (cu_targ)->view_ofs;
	return cu_spot2 - cu_spot1;
}

// copper/cu_ai.qc:40
float cu_range (Ent self, Ent cu_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_range);
	// always melee someone standing on your head
	if (qc::cu_EntitiesTouching (self, cu_targ) != 0.0f)
	{
		return qk::RANGE_MELEE;
	}
	glm::vec3 cu_d = qc::cu_eyeline (self, cu_targ);
	float cu_r = qbi::vlen (cu_d);
	if (cu_r < 120.0f)
	{
		return qk::RANGE_MELEE;
	}
	if (cu_r < 500.0f)
	{
		return qk::RANGE_NEAR;
	}
	if (cu_r < 900.0f)
	{
		return qk::RANGE_MID;
	}
	if (cu_r < 1250.0f)
	{
		return qk::RANGE_FAR;
	}
	return qk::cu_RANGE_TOOFAR;
}

// copper/cu_ai.qc:71
float cu_visible (Ent self, Ent cu_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_visible);
	glm::vec3 cu_spot1 = self->origin + self->view_ofs;
	glm::vec3 cu_spot2 = E (cu_targ)->origin + E (cu_targ)->view_ofs;
	// cu_traceline2(cu_spot1, cu_spot2, self, cu_TRACE_NOMONSTERS|cu_TRACE_WATER); // see through other monsters
	qc::cu_traceline2 (cu_spot1, cu_spot2, self, 3.0f);
	if (G->trace_inopen && G->trace_inwater)
	{
		// sight line crossed contents
		return 0.0f;
	}
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// copper/cu_ai.qc:95
float cu_infront (Ent self, Ent cu_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_infront);
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_OMNIVISION) != 0.0f)
	{
		return 1.0f;
	}
	bi::makevectors (self->angles);
	glm::vec3 cu_vec = qbi::normalize (E (cu_targ)->origin - self->origin);
	float cu_dot = qdot (cu_vec, G->v_forward);
	if (cu_dot > 0.300000012f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// copper/cu_ai.qc:124
float cu_z_overlap (Ent self, Ent cu_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_z_overlap);
	return (self->absmin.z < E (cu_targ)->absmax.z) && (E (cu_targ)->absmin.z < self->absmax.z);
}

// copper/cu_ai.qc:137
glm::vec3 cu_enemy_vispos (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enemy_vispos);
	if (!qc::cu_has_invis (self->enemy) || QCPP_SEQ (self->classname, qstr::monster_dog))
	{
		return E (self->enemy)->origin;
	}
	// shooting right at a monster gives you away for a moment
	if (G->time < (self->cu_dmgtime + 1.0f))
	{
		return E (self->enemy)->origin;
	}
	glm::vec3 cu_dir = E (self->enemy)->origin - self->origin;
	// * 0.4 + 64);
	glm::vec3 v0 = qc::cu_SinCos (((G->time * 121.0f) - self->origin.x) - self->origin.y);
	glm::vec3 cu_visOrg = v0 * ((qbi::vlen (cu_dir) * 0.800000012f) - 64.0f);
	float cu_hadjust = qdot (qbi::normalize (cu_dir), qbi::normalize (cu_visOrg));
	cu_visOrg.z = (cu_dir.z * cu_hadjust) * 0.5f;
	cu_visOrg = cu_visOrg + E (self->enemy)->origin;
	return cu_visOrg;
}

// copper/cu_ai.qc:167
float cu_alive (Ent cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_alive);
	if (E (cu_e)->health <= 0.0f)
	{
		return 0.0f;
	}
	if ((float)((int)E (cu_e)->cu_customflags & (int)qk::cu_CFL_KNOCKEDDOWN) != 0.0f)
	{
		return 0.0f;
	}
	if (E (cu_e)->deadflag != 0.0f)
	{
		return 0.0f;
	}
	return 1.0f;
}

// copper/cu_ai.qc:182
float cu_enemy_yaw (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enemy_yaw);
	if (!self->enemy)
	{
		return self->ideal_yaw;
	}
	QSETV (OFS_RETURN, qc::cu_enemy_vispos (self));
	return bi::vectoyaw (QV (OFS_RETURN) - self->origin);
}

// copper/cu_ai.qc:195
float cu_FacingIdeal (Ent self)
{
	const FnFrame frame (fnum::cu_FacingIdeal);
	return float (qc::cu_angledif (self->angles.y, self->ideal_yaw) < 45.0f);
}

// copper/cu_ai.qc:207
glm::vec3 cu_enemy_aim_vertical (Ent self)
{
	const FnFrame frame (fnum::cu_enemy_aim_vertical);
	float cu_up = E (self->enemy)->maxs.z * 1.60000002f;
	glm::vec3 cu_dir = qbi::normalize (E (self->enemy)->origin - self->origin);
	cu_up = cu_up * qc::cu_max (0.0f, cu_dir.z);
	return qc::cu_Vector (0.0f, 0.0f, cu_up);
}

// copper/cu_ai.qc:228
glm::vec3 cu_LeadTarget (Ent self, glm::vec3 cu_source, float cu_misvel, float cu_degree)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_LeadTarget);
	glm::vec3 cu_vel = qc::cu_enemy_vispos (self) - cu_source;
	if (qc::cu_has_invis (self->enemy) != 0.0f)
	{
		return cu_vel;
	}
	glm::vec3 cu_evel = E (self->enemy)->velocity;
	if (!(float)((int)E (self->enemy)->flags & (int)qk::FL_ONGROUND) && (qbi::fabs (cu_evel.z) < 275.0f))
	{
		// ignore if the player is jumping around
		cu_evel.z = 0.0f;
	}
	glm::vec3 cu_lead_offset = ((qbi::vlen (cu_vel) / cu_misvel) * cu_evel) * cu_degree;
	return cu_vel + cu_lead_offset;
}

// copper/cu_ai.qc:275
float cu_enemy_priority (Ent self, Ent cu_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enemy_priority);
	// melee = 4, near = 3 ...
	float cu_r = qk::cu_RANGE_TOOFAR - qc::cu_range (self, cu_targ);
	bi::makevectors (self->angles);
	glm::vec3 cu_vec = E (cu_targ)->origin - self->origin;
	cu_vec.z = cu_vec.z * 2.0f;
	cu_vec = qbi::normalize (cu_vec);
	// 0.5=behind, 1.5=dead ahead
	float cu_d = (qdot (cu_vec, G->v_forward) + 2.0f) / 2.0f;
	float cu_p = cu_r * cu_d;
	if (!QI (qc::cu_visible (self, cu_targ)))
	{
		// no LOS
		cu_p = cu_p * 0.5f;
	}
	if (qc::cu_has_invis (cu_targ) != 0.0f)
	{
		// under the radar
		cu_p = cu_p * 0.25f;
	}
	if (qc::cu_has_quad (cu_targ) != 0.0f)
	{
		// way over the radar
		cu_p = cu_p * 4.0f;
	}
	return cu_p;
}

// copper/cu_ai.qc:321
float cu_ReprioritizeEnemy (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ReprioritizeEnemy);
	int t0;
	if (QI (QCPP_SNE (E (self->enemy)->classname, qstr::player)))
	{
		return 0.0f;
	}
	float cu_bestp = -1.0f;
	int cu_best = G->world.ofs ();
	int cu_pl = bi::nextent (G->world).ofs ();
	while (frame.turn ())
	{
		t0 = QI ((float)((int)E (cu_pl)->flags & (int)qk::FL_CLIENT) != 0.0f);
		if (!t0)
			break;
		t0 = QI (qc::cu_FilterTarget (self, Ent (cu_pl)) != 0.0f);
		if (t0)
		{
			float cu_priority = qc::cu_enemy_priority (self, Ent (cu_pl));
			if (cu_priority > cu_bestp)
			{
				cu_bestp = cu_priority;
				cu_best = cu_pl;
			}
		}
		cu_pl = bi::nextent (Ent (cu_pl)).ofs ();
	}
	if (cu_best)
	{
		t0 = QI (cu_best != self->enemy.ofs ());
	}
	if (QF (cu_best) && QF (t0))
	{
		self.set (&qfields::cu_oldenemy, self->enemy);
		self.set (&qfields::enemy, Ent (cu_best));
		self.set (&qfields::goalentity, Ent (cu_best));
		self.set (&qfields::cu_search_time, G->time + 1.0f);
		G->cu_sight_entity = self;
		G->cu_sight_entity_time = G->time;
		self.set (&qfields::cu_show_hostile, G->time + 1.0f);
		qc::cu_ai_attack_finished (self, 1.0f);
		return 1.0f;
	}
	return 0.0f;
}

// copper/cu_ai.qc:371
float cu_CheckClearAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckClearAttack);
	// if (self.enemy.cu_customflags & (cu_CFL_PLUNGE|cu_CFL_LIMBO) || self.enemy.deadflag == cu_DEAD_SPECTATING)
	if ((float)((int)E (self->enemy)->cu_customflags & (int)2112.0f) ||
	    (E (self->enemy)->deadflag == qk::cu_DEAD_SPECTATING))
	{
		return 0.0f;
	}
	if (qc::cu_has_invis (self->enemy) != 0.0f)
	{
		return 1.0f;
	}
	glm::vec3 cu_spot1 = self->origin + self->view_ofs;
	QSETV (OFS_RETURN, qc::cu_enemy_vispos (self));
	glm::vec3 cu_spot2 = QV (OFS_RETURN) + E (self->enemy)->view_ofs;
	qc::cu_traceline2 (cu_spot1, cu_spot2, self, qk::cu_TRACE_WATER);
	if (G->trace_inopen && G->trace_inwater)
	{
		// sight line crossed contents
		return 0.0f;
	}
	if (G->trace_ent != self->enemy)
	{
		if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::player))
		{
			// go ahead and hit a player
			return 1.0f;
		}
		// don't have a clear shot
		return 0.0f;
	}
	return 1.0f;
}

// copper/cu_ai.qc:408
void cu_ai_attack_finished (Ent self, float cu_t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_attack_finished);
	self.set (&qfields::cu_attack_finished, G->time + cu_t);
}

// copper/cu_ai.qc:420
void cu_ai_check_refire (Ent self, game::Fn cu_th)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_check_refire);
	if (G->cu_skill != 3.0f)
	{
		return;
	}
	if (!QI (qc::cu_alive (self->enemy)))
	{
		return;
	}
	if (qc::cu_has_invis (self->enemy) != 0.0f)
	{
		// let the ring buy breathing room on nightmare
		return;
	}
	qc::cu_range (self, self->enemy);
	if (G->cu_enemy_range == qk::RANGE_MELEE)
	{
		self.set (&qfields::cu_attack_finished, 0.0f);
		return;
	}
	if (G->cu_enemy_range >= qk::RANGE_FAR)
	{
		return;
	}
	if (!QI (qc::cu_CheckClearAttack (self)))
	{
		return;
	}
	float cu_r = qbi::random () * 4.0f;
	if (cu_r > (self->cu_cnt + 0.5f))
	{
		self.set (&qfields::cu_cnt, self->cu_cnt + 1.0f);
		self.set (&qfields::think, cu_th);
		return;
	}
	self.set (&qfields::cu_cnt, 0.0f);
}

// copper/cu_ai.qc:453
void cu_nmspeed (Ent self, float cu_rate)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_nmspeed);
	if (G->cu_skill == 3.0f)
	{
		self.set (&qfields::cu_walkframe, cu_rate);
		return;
	}
	self.set (&qfields::cu_walkframe, 0.100000001f);
}

// copper/cu_ai.qc:460
void cu_nmfast (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_nmfast);
	if (self->health > 0.0f && self->nextthink > 0.0f)
	{
		self.set (&qfields::nextthink, G->time + self->cu_walkframe);
	}
}

// copper/cu_ai.qc:474
float cu_CheckAttack (Ent self)
{
	QVR_TRACY_SCOPE (tracyZone, "game: cu_CheckAttack");
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckAttack);
	float cu_chance = F (77324); // (read before written on a path: the VM's slot)
	if (!QI (qc::cu_CheckClearAttack (self)))
	{
		return 0.0f;
	}
	// wave arms randomly now and then if target is invisible
	if ((G->cu_enemy_range == qk::RANGE_MELEE && qc::cu_z_overlap (self, self->enemy)) ||
	    (qc::cu_has_invis (self->enemy) && (qbi::random () < 0.100000001f)))
	{
		if (self->cu_th_melee)
		{
			self.set (&qfields::cu_attack_state, qk::AS_MELEE);
			return 1.0f;
		}
	}
	if (!self->cu_th_missile)
	{
		return 0.0f;
	}
	if (G->cu_enemy_range >= qk::RANGE_FAR)
	{
		return 0.0f;
	}
	if (G->cu_enemy_range == qk::RANGE_MELEE)
	{
		cu_chance = 0.899999976f;
		self.set (&qfields::cu_attack_finished, 0.0f);
	}
	// after melee check
	if (G->time < self->cu_attack_finished)
	{
		return 0.0f;
	}
	if (G->cu_enemy_range == qk::RANGE_NEAR)
	{
		if (self->cu_th_melee)
		{
			cu_chance = 0.200000003f;
		}
		else
		{
			cu_chance = 0.400000006f;
		}
	}
	else if (G->cu_enemy_range == qk::RANGE_MID)
	{
		if (self->cu_th_melee)
		{
			cu_chance = 0.0500000007f;
		}
		else
		{
			cu_chance = 0.100000001f;
		}
	}
	else if (G->cu_enemy_range >= qk::RANGE_FAR)
	{
		cu_chance = 0.0f;
	}
	if (qbi::random () < cu_chance)
	{
		self.set (&qfields::cu_attack_state, qk::AS_MISSILE);
		qc::cu_ai_attack_finished (self, 2.0f * qbi::random ());
		return 1.0f;
	}
	return 0.0f;
}

// copper/cu_ai.qc:535
void cu_HuntTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_HuntTarget);
	self.set (&qfields::goalentity, self->enemy);
	self.set (&qfields::ideal_yaw, qc::cu_enemy_yaw (self));
	self.set (&qfields::think, self->cu_th_run);
	QSETF (self, fld::nextthink, 785394, G->time + 0.0500000007f);
	if (G->cu_skill == 3.0f)
	{
		if (QCPP_SEQ (self->classname, qstr::monster_tarbaby) || QCPP_SEQ (self->classname, qstr::monster_army))
		{
			qc::cu_ai_attack_finished (self, 0.300000012f);
			return;
		}
		qc::cu_ai_attack_finished (self, 0.699999988f);
		return;
	}
	qc::cu_ai_attack_finished (self, 1.0f);
}

// copper/cu_ai.qc:553
void cu_SightSound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SightSound);
	if (QCPP_SEQ (self->classname, qstr::monster_ogre))
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::ogre_ogwake_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (QCPP_SEQ (self->classname, qstr::monster_knight) || QCPP_SEQ (self->classname, qstr::monster_axegrunt))
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::knight_ksight_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (QCPP_SEQ (self->classname, qstr::monster_shambler))
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::shambler_ssight_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (QCPP_SEQ (self->classname, qstr::monster_demon1))
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::demon_sight2_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (QCPP_SEQ (self->classname, qstr::monster_wizard))
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::wizard_wsight_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (QCPP_SEQ (self->classname, qstr::monster_zombie))
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::zombie_z_idle_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (QCPP_SEQ (self->classname, qstr::monster_dog))
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::dog_dsight_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (QCPP_SEQ (self->classname, qstr::monster_hell_knight))
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::hknight_sight1_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (QCPP_SEQ (self->classname, qstr::monster_tarbaby))
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::blob_sight1_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (QCPP_SEQ (self->classname, qstr::monster_enforcer))
	{
		float cu_rsnd = qbi::random ();
		if (cu_rsnd < 0.25f)
		{
			qc::sound (self, qk::CHAN_VOICE, qstr::enforcer_sight1_wav, 1.0f, qk::ATTN_NORM);
			return;
		}
		if (cu_rsnd < 0.5f)
		{
			qc::sound (self, qk::CHAN_VOICE, qstr::enforcer_sight2_wav, 1.0f, qk::ATTN_NORM);
			return;
		}
		if (cu_rsnd < 0.75f)
		{
			qc::sound (self, qk::CHAN_VOICE, qstr::enforcer_sight3_wav, 1.0f, qk::ATTN_NORM);
			return;
		}
		qc::sound (self, qk::CHAN_VOICE, qstr::enforcer_sight4_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (QCPP_SEQ (self->classname, qstr::monster_army))
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::soldier_sight1_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (QCPP_SEQ (self->classname, qstr::monster_shalrath))
	{
		qc::sound (self, qk::CHAN_VOICE, qstr::shalrath_sight_wav, 1.0f, qk::ATTN_NORM);
	}
}

// copper/cu_ai.qc:592
void cu_FoundTarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_FoundTarget);
	float t0;
	int t1;
	for (;;)
	{
		frame.loop ();
		t0 = qc::cu_alive (Ent (QI (E (G->self)->enemy.bits ())));
		if (QI (t0))
			goto s785589;
		t0 = E (G->self)->cu_oldenemy.bits ();
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::cu_alive (Ent (QI (E (G->self)->cu_oldenemy.bits ())));
		}
		if (!(t0 && F (OFS_RETURN)))
			break;
		game::self ().set (&qfields::enemy, E (G->self)->cu_oldenemy);
		game::self ().set (&qfields::cu_oldenemy, G->world);
	}
	game::self ().set (&qfields::enemy, G->world);
	QCALLD (E (G->self)->cu_th_stand);
	return;
	// fire wake target if applicable
s785589:
	qc::cu_monster_alt_use (1.0f, 0.0f, 0.0f, 0.0f);
	if (QCPP_SEQ (E (E (G->self)->enemy)->classname, qstr::player))
	{
		G->cu_sight_entity = G->self;
		G->cu_sight_entity_time = G->time;
	}
	// wake up other monsters
	game::self ().set (&qfields::cu_show_hostile, G->time + 1.0f);
	// aggro timer
	game::self ().set (&qfields::cu_dmgtime, G->time + 1.0f);
	// aggro timer
	t1 = QCPP_ADDRESS (G->self, fld::cu_search_time, 785607);
	QCPP_STOREP (t1, QI (G->time + 3.0f));
	qc::cu_SightSound (game::self ());
	t0 = E (G->self)->movetype == qk::MOVETYPE_STEP;
	if (QI (t0))
	{
		t1 = QI (qvne (E (G->self)->movedir, glm::vec3 (0.0f, 0.0f, 0.0f)));
	}
	if (t0 && QF (t1))
	{
		game::self ().set (&qfields::velocity, E (G->self)->movedir);
		F (OFS_RETURN) = qc::cu_not (E (G->self)->flags, qk::FL_ONGROUND);
		game::self ().set (&qfields::flags, F (OFS_RETURN));
		// don't leap again if an infight starts
		game::self ().set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	qc::cu_HuntTarget (game::self ());
}

// copper/cu_ai.qc:634
float cu_FilterTarget (Ent self, Ent cu_client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_FilterTarget);
	if ((float)((int)E (cu_client)->flags & (int)qk::FL_NOTARGET) || (E (cu_client)->movetype == qk::MOVETYPE_NOCLIP))
	{
		return 0.0f;
	}
	if ((E (cu_client)->health <= 0.0f) || E (cu_client)->deadflag)
	{
		return 0.0f;
	}
	// if (cu_client.cu_customflags & (cu_CFL_PLUNGE|cu_CFL_LIMBO))
	if ((float)((int)E (cu_client)->cu_customflags & (int)2112.0f) != 0.0f)
	{
		return 0.0f;
	}
	if (qc::cu_range (self, cu_client) == qk::cu_RANGE_TOOFAR)
	{
		return 0.0f;
	}
	return 1.0f;
}

// copper/cu_ai.qc:661
float cu_FindTarget ()
{
	QVR_TRACY_SCOPE (tracyZone, "game: cu_FindTarget");
	QCPP_VM ();
	const FnFrame frame (fnum::cu_FindTarget);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_r, t0;
	int cu_client;
	t0 = G->cu_sight_entity_time >= (G->time - 0.100000001f);
	if (QI (t0))
	{
		t1 = !(float)((int)E (G->self)->spawnflags & (int)qk::cu_SPAWN_AMBUSH);
	}
	if (t0 && t1)
	{
		cu_client = G->cu_sight_entity.ofs ();
		t1 = E (G->self)->enemy.bits ();
		if (!(E (cu_client)->enemy.ofs () == QI (t1)))
			goto s785674;
		return 0.0f;
	}
	cu_client = bi::checkclient ().ofs ();
	if (!cu_client)
	{
		// no check entities in PVS
		return 0.0f;
	}
s785674:
	if (cu_client == E (G->self)->enemy.ofs ())
	{
		return 0.0f;
	}
	t0 = qc::cu_FilterTarget (game::self (), Ent (cu_client));
	if (!QI (t0))
	{
		return 0.0f;
	}
	t0 = QCPP_SNE (E (cu_client)->classname, qstr::player);
	if (QI (t0))
	{
		t1 = !qc::cu_FilterTarget (game::self (), E (cu_client)->enemy);
	}
	if (t0 && t1)
	{
		// don't wake up other monsters in notarget mode
		return 0.0f;
	}
	t0 = qc::cu_visible (game::self (), Ent (cu_client));
	if (!QI (t0))
	{
		return 0.0f;
	}
	cu_r = qc::cu_range (game::self (), Ent (cu_client));
	if (cu_r == qk::RANGE_NEAR)
	{
		t0 = E (cu_client)->cu_show_hostile < G->time;
		if (QI (t0))
		{
			t1 = !qc::cu_infront (game::self (), Ent (cu_client));
		}
		if (!(t0 && t1))
			goto s785721;
		return 0.0f;
	}
	t1 = cu_r == qk::RANGE_FAR;
	if ((cu_r == qk::RANGE_MID) || t1)
	{
		t0 = qc::cu_infront (game::self (), Ent (cu_client));
		if (!QI (t0))
		{
			return 0.0f;
		}
	}
s785721:
	t0 = qc::cu_has_invis (Ent (cu_client)) != 0.0f;
	if (QI (t0))
	{
		t0 = cu_r == qk::RANGE_MELEE;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (G->self)->classname, qstr::monster_dog);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (cu_client)->classname, qstr::player);
		}
		if (!(t0 && t1))
		{
			if (E (cu_client)->cu_show_hostile < G->time)
			{
				return 0.0f;
			}
			if (cu_r == qk::RANGE_FAR)
			{
				return 0.0f;
			}
		}
	}
	game::self ().set (&qfields::enemy, Ent (cu_client));
	if (QI (QCPP_SNE (E (E (G->self)->enemy)->classname, qstr::player)))
	{
		// angered by a monster angering, use its enemy
		game::self ().set (&qfields::enemy, E (E (G->self)->enemy)->enemy);
		if (QI (QCPP_SNE (E (E (G->self)->enemy)->classname, qstr::player)))
		{
			game::self ().set (&qfields::enemy, G->world);
			return 0.0f;
		}
	}
	qc::cu_FoundTarget ();
	return 1.0f;
}

// copper/cu_ai.qc:740
void cu_ai_freeze_monster (Ent cu_m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_freeze_monster);
	if (cu_m == G->world)
	{
		bi::error (qstr::tried_to_freeze_the_world);
	}
	if (E (cu_m)->nextthink > (G->time + 0.109999999f) || E (cu_m)->nextthink < G->time)
	{
		// don't mess with what isn't active anyway
		return;
	}
	cu_m.set (&qfields::nextthink, G->time + qk::cu_A_SHITLOAD);
	cu_m.set (&qfields::button0, E (cu_m)->movetype);
	cu_m.set (&qfields::button1, E (cu_m)->solid);
	cu_m.set (&qfields::button2, E (cu_m)->takedamage);
	cu_m.set (&qfields::oldorigin, E (cu_m)->velocity);
	cu_m.set (&qfields::movetype, qk::MOVETYPE_NONE);
	cu_m.set (&qfields::solid, qk::SOLID_NOT);
	cu_m.set (&qfields::takedamage, qk::DAMAGE_NO);
	cu_m.set (&qfields::velocity, qk::VEC_ORIGIN);
}

// copper/cu_ai.qc:761
void cu_ai_unfreeze_monster (Ent cu_m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_unfreeze_monster);
	if (cu_m == G->world)
	{
		bi::error (qstr::tried_to_unfreeze_the_world);
	}
	if ((!E (cu_m)->button0 && !E (cu_m)->button1) && !E (cu_m)->button2)
	{
		// never frozen
		return;
	}
	cu_m.set (&qfields::nextthink, (G->time + (qbi::random () * 0.100000001f)) + 0.00999999978f);
	cu_m.set (&qfields::movetype, E (cu_m)->button0);
	cu_m.set (&qfields::solid, E (cu_m)->button1);
	cu_m.set (&qfields::takedamage, E (cu_m)->button2);
	cu_m.set (&qfields::velocity, E (cu_m)->oldorigin);
	cu_m.set (&qfields::button2, 0.0f);
	cu_m.set (&qfields::button1, 0.0f);
	cu_m.set (&qfields::button0, 0.0f);
}

// copper/cu_ai.qc:787
void cu_path_corner_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_path_corner_touch);
	// QVR: our monsters follow it as ours (vr_rules_monsters.qc)
	if (qc::VR_Rules_PathCornerTouch () != 0.0f)
	{
		return;
	}
	if (E (G->other)->goalentity != G->self)
	{
		return;
	}
	// fighting, not following a path
	if (E (G->other)->enemy)
	{
		return;
	}
	if (QI (QCPP_SNE (E (G->self)->target, G->cu_string_null)))
	{
		I (OFS_RETURN) = qc::cu_findunlocked (G->world, fld::targetname, game::Str (QI (E (G->self)->target.bits ()))).ofs ();
		G->other.set (&qfields::goalentity, Ent (I (OFS_RETURN)));
	}
	else
	{
		G->other.set (&qfields::goalentity, G->world);
	}
	if (!E (G->other)->goalentity)
	{
		G->other.set (&qfields::pausetime, G->time + qk::cu_A_SHITLOAD);
		G->other.set (&qfields::think, E (G->other)->cu_th_stand);
		if (E (G->self)->angles.y != 0.0f)
		{
			G->other.set (&qfields::ideal_yaw, E (G->self)->angles.y);
		}
		return;
	}
	if (QCPP_SEQ (E (G->other)->classname, qstr::monster_ogre))
	{
		// play chainsaw drag sound
		qc::sound (G->other, qk::CHAN_VOICE, qstr::ogre_ogdrag_wav, 1.0f, qk::ATTN_IDLE);
	}
	if (E (G->self)->wait != 0.0f)
	{
		G->other.set (&qfields::pausetime, G->time + E (G->self)->wait);
		G->other.set (&qfields::think, E (G->other)->cu_th_stand);
		if (E (G->self)->angles.y != 0.0f)
		{
			G->other.set (&qfields::ideal_yaw, E (G->self)->angles.y);
		}
		return;
	}
	bi::vectoyaw (E (E (G->other)->goalentity)->origin - E (G->other)->origin);
	G->other.set (&qfields::ideal_yaw, F (OFS_RETURN));
}

/*cu:QUAKED path_corner (0.5 0.3 0) (-8 -8 -8) (8 8 8) - - - - BEZIER
Waypoint for platforms and monsters. Will stop here for good if no path_corner is targeted by this entity.
Monsters who wait here will turn to face 'angle'.

Keys:
"targetname" must be present.  The name of this pathcorner.
"target" the next spot to move to.  If not present, stop here for good.
"wait" The number of seconds to spend standing here
"angle" direction to face while standing here
"speed" tell a visiting func_train to change its speed. If a path_corner's speed is -1, the func_train's move when LEAVING that corner will be to snap instantly to the next corner.

Spawnflags:
BEZIER	Act as a bilinear control point between the previous and next pathcorner in the chain (train only, no monster patrols)
	"count"	override number of steps of interpolation along the curve the train will make
*/
// copper/cu_ai.qc:864
void cu_path_corner (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_path_corner);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (QCPP_SEQ (self->targetname, G->cu_string_null))
	{
		qc::cu_dprint3 (qstr::path_corner_with_no_targetname_at, game::Str (QI (bi::vtos (self->origin).bits ())), qstr::nl);
		bi::remove (self);
		return;
	}
	if (!QI (self->wait))
	{
		if (self->pausetime != 0.0f)
		{
			self.set (&qfields::wait, self->pausetime);
		}
	}
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	self.set (&qfields::touch, game::Fn (fnum::cu_path_corner_touch));
	bi::setsize (self, glm::vec3 (-8.0f, -8.0f, -8.0f), glm::vec3 (8.0f, 8.0f, 8.0f));
}

// copper/cu_ai.qc:897
void cu_victim_path_expand (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_victim_path_expand);
	self.set (&qfields::cu_cnt, self->cu_cnt + 1.0f);
	if (self->cu_cnt > 4.0f)
	{
		bi::setsize (self, self->mins - glm::vec3 (512.0f, 512.0f, 0.0f), self->maxs + glm::vec3 (512.0f, 512.0f, 0.0f));
		self.set (&qfields::think, game::Fn (fnum::cu_SUB_Remove));
		self.set (&qfields::nextthink, G->time + 0.200000003f);
		G->force_retouch = 2.0f;
		return;
	}
	glm::vec3 v0 = self->mins - (glm::vec3 (64.0f, 64.0f, 0.0f) * self->cu_cnt);
	bi::setsize (self, v0, self->maxs + (glm::vec3 (64.0f, 64.0f, 0.0f) * self->cu_cnt));
	self.set (&qfields::nextthink, G->time + (2.0f * (5.0f - self->cu_cnt)));
}

// copper/cu_ai.qc:920
void cu_ai_approach_victim (Ent cu_vic)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_approach_victim);
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	int cu_targ;
	int t0 = E (cu_vic)->enemy.ofs ();
	if (t0)
	{
		t1 = QI (QCPP_SEQ (E (E (cu_vic)->enemy)->classname, qstr::victim_path));
	}
	if (QF (t0) && QF (t1))
	{
		cu_targ = E (cu_vic)->enemy.ofs ();
	}
	else
	{
		cu_targ = bi::spawn ().ofs ();
		Ent (cu_targ).set (&qfields::classname, qstr::victim_path);
		Ent (cu_targ).set (&qfields::solid, qk::SOLID_TRIGGER);
		bi::setorigin (Ent (cu_targ), E (E (G->self)->goalentity)->origin);
		bi::setsize (Ent (cu_targ), glm::vec3 (-64.0f, -64.0f, -512.0f), glm::vec3 (64.0f, 64.0f, 1024.0f));
		Ent (cu_targ).set (&qfields::touch, game::Fn (fnum::cu_path_corner_touch));
		Ent (cu_targ).set (&qfields::think, game::Fn (fnum::cu_victim_path_expand));
		Ent (cu_targ).set (&qfields::nextthink, G->time + 5.0f);
		Ent (cu_targ).set (&qfields::cu_lifetime_finished, G->time + 10.0f);
		cu_vic.set (&qfields::enemy, Ent (cu_targ));
	}
	game::self ().set (&qfields::goalentity, Ent (cu_targ));
	QCALLD (E (G->self)->cu_th_walk);
}

// copper/cu_ai.qc:954
float cu_ai_check_liquid ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_check_liquid);
	if (QCPP_SEQ (E (G->self)->cu_type, qstr::boss) || QCPP_SEQ (E (G->self)->classname, qstr::monster_rotfish))
	{
		return 1.0f;
	}
	glm::vec3 cu_wtt = qc::cu_WaterTest (game::self ());
	float cu_wl = cu_wtt.x;
	float cu_wt = cu_wtt.y;
	if (cu_wl < 3.0f)
	{
		return 1.0f;
	}
	if (!QI (cu_wl))
	{
		float t90 = qc::cu_not (E (G->self)->cu_customflags, qk::cu_CFL_LIQUID_IMMUNE);
		game::self ().set (&qfields::cu_customflags, t90);
		return 1.0f;
	}
	if ((float)((int)E (G->self)->cu_customflags & (int)qk::cu_CFL_LIQUID_IMMUNE) != 0.0f)
	{
		return 1.0f;
	}
	if (cu_wt == qk::CONTENT_LAVA)
	{
		qc::cu_T_Damage (G->self, G->world, G->world, cu_wl * 10.0f, qk::cu_DMGTYPE_LAVA);
	}
	else if (cu_wt == qk::CONTENT_SLIME)
	{
		qc::cu_T_Damage (G->self, G->world, G->world, cu_wl * 5.0f, qk::cu_DMGTYPE_SLIME);
	}
	return E (G->self)->health > 0.0f;
}

// copper/cu_ai.qc:1007
void cu_ai_face (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_face);
	// if (self.flags & (cu_FL_FLY|cu_FL_SWIM))
	if ((float)((int)self->flags & (int)3.0f) != 0.0f)
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	self.set (&qfields::ideal_yaw, qc::cu_enemy_yaw (self));
	bi::ChangeYaw ();
}

// copper/cu_ai.qc:1024
void cu_ai_floatmove_start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_floatmove_start);
	// if ((self.flags & (cu_FL_FLY|cu_FL_SWIM)) == 0)
	if ((float)((int)self->flags & (int)3.0f) == 0.0f)
	{
		return;
	}
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	self.set (&qfields::oldorigin, self->origin);
	self.set (&qfields::flags, qc::cu_not (self->flags, qk::FL_ONGROUND));
}

// copper/cu_ai.qc:1035
float cu_ai_floatmove_ceiltrace (Ent self, glm::vec3 cu_mask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_floatmove_ceiltrace);
	glm::vec3 v0 = self->origin;
	glm::vec3 cu_start = v0 + qc::cu_vec_scale (self->maxs, cu_mask);
	v0 = self->origin;
	glm::vec3 cu_end = v0 + qc::cu_vec_scale (qk::VEC_HULL_MAX, cu_mask);
	bi::traceline (cu_start, cu_end, 0.0f, self);
	if (((G->trace_fraction < 1.0f) || G->trace_startsolid) || G->trace_allsolid)
	{
		return 0.0f;
	}
	return 1.0f;
}

// copper/cu_ai.qc:1047
float cu_ai_floatmove_ceilcheck (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_floatmove_ceilcheck);
	if (!QI (qc::cu_ai_floatmove_ceiltrace (self, glm::vec3 (0.0f, 0.0f, 1.0f))))
	{
		return 0.0f;
	}
	if (!QI (qc::cu_ai_floatmove_ceiltrace (self, glm::vec3 (1.0f, 1.0f, 1.0f))))
	{
		return 0.0f;
	}
	if (!QI (qc::cu_ai_floatmove_ceiltrace (self, glm::vec3 (-1.0f, 1.0f, 1.0f))))
	{
		return 0.0f;
	}
	if (!QI (qc::cu_ai_floatmove_ceiltrace (self, glm::vec3 (1.0f, -1.0f, 1.0f))))
	{
		return 0.0f;
	}
	if (!QI (qc::cu_ai_floatmove_ceiltrace (self, glm::vec3 (-1.0f, -1.0f, 1.0f))))
	{
		return 0.0f;
	}
	return 1.0f;
}

// copper/cu_ai.qc:1057
float cu_ai_fishmovecheck (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_fishmovecheck);
	float cu_opc = bi::pointcontents (self->oldorigin);
	// goddamn fish noclipping through ceilings
	if ((bi::pointcontents (self->origin) != cu_opc) ||
	    (bi::pointcontents (self->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) != cu_opc) ||
	    !qc::cu_ai_floatmove_ceilcheck (self))
	{
		return 0.0f;
	}
	return 1.0f;
}

// copper/cu_ai.qc:1070
float cu_ai_floatmove_vertical_nav (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_floatmove_vertical_nav);
	float cu_bl_high = F (77326); // (read before written on a path: the VM's slot)
	float cu_bl_low = F (77327); // (read before written on a path: the VM's slot)
	glm::vec3 cu_dir;
	if (!QI ((float)((int)self->flags & (int)qk::FL_FLY)))
	{
		return 0.0f;
	}
	cu_dir.z = (E (self->enemy)->origin.z + self->height) - self->origin.z;
	// we're still approaching vertically
	if (qbi::fabs (cu_dir.z) > self->size.z)
	{
		return 0.0f;
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * self->ideal_yaw);
	cu_dir = G->v_forward * 80.0f;
	glm::vec3 cu_org = self->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->mins.z);
	bi::traceline (cu_org, cu_org + cu_dir, 0.0f, self);
	if (G->trace_ent == self->enemy)
	{
		return 0.0f;
	}
	if (G->trace_fraction < 1.0f)
	{
		cu_bl_low = 1.0f;
	}
	cu_org = self->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->maxs.z);
	bi::traceline (cu_org, cu_org + cu_dir, 0.0f, self);
	if (G->trace_ent == self->enemy)
	{
		return 0.0f;
	}
	if (G->trace_fraction < 1.0f)
	{
		cu_bl_high = 1.0f;
	}
	// either free to move, or totally blocked
	if (cu_bl_low == cu_bl_high)
	{
		return 0.0f;
	}
	if (cu_bl_low != 0.0f)
	{
		self.set (&qfields::height, self->height + 16.0f);
		return 1.0f;
	}
	if (cu_bl_high != 0.0f)
	{
		self.set (&qfields::height, self->height - 16.0f);
	}
	return 1.0f;
}

// copper/cu_ai.qc:1106
void cu_ai_floatmove_finish (Ent self, float cu_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_floatmove_finish);
	// if ((self.flags & (cu_FL_FLY|cu_FL_SWIM)) == 0)
	if ((float)((int)self->flags & (int)3.0f) == 0.0f)
	{
		return;
	}
	self.set (&qfields::movetype, qk::MOVETYPE_FLY);
	glm::vec3 cu_move = self->origin - self->oldorigin;
	if (bi::pointcontents (self->origin) == qk::CONTENT_SOLID)
	{
		bi::setorigin (self, self->oldorigin);
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		return;
	}
	if (qbi::vlen (cu_move) > (cu_dist + 16.0f))
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		return;
	}
	float cu_interv = qc::cu_max (0.00999999978f, self->nextthink - G->time);
	if (QCPP_SEQ (E (self->goalentity)->classname, qstr::path_corner))
	{
		glm::vec3 cu_dst = E (self->goalentity)->origin - self->origin;
		if (qbi::fabs (cu_dst.z) > 16.0f)
		{
			float cu_delta = qbi::vlen (cu_move);
			float cu_amt = cu_delta / qbi::vlen (cu_dst);
			cu_move.z = cu_amt * cu_dst.z;
		}
	}
	else if (self->goalentity == self->enemy)
	{
		if (!QI (qc::cu_ai_floatmove_vertical_nav (self)))
		{
			if (self->height > self->cu_jump_flag)
			{
				float t90 = qc::cu_min (4.0f, self->height - self->cu_jump_flag);
				self.set (&qfields::height, self->height - t90);
			}
			else
			{
				float t91 = qc::cu_min (4.0f, self->cu_jump_flag - self->height);
				self.set (&qfields::height, self->height + t91);
			}
		}
		float cu_engine_rise_to = E (self->enemy)->origin.z + 30.0f;
		float cu_engine_sink_to = E (self->enemy)->origin.z + 40.0f;
		float cu_desired_h = E (self->enemy)->origin.z + self->height;
		if ((self->height < 40.0f) && (self->origin.z < cu_engine_sink_to) && (self->origin.z > cu_desired_h))
		{
			cu_move.z = qc::cu_max (-8.0f, cu_desired_h - self->oldorigin.z);
		}
		else
		{
			if ((self->height > 30.0f) && (self->origin.z > cu_engine_rise_to) && (self->origin.z < cu_desired_h))
			{
				cu_move.z = qc::cu_min (8.0f, cu_desired_h - self->oldorigin.z);
			}
		}
	}
	if ((float)((int)self->flags & (int)qk::FL_SWIM) != 0.0f)
	{
		if (!QI (qc::cu_ai_fishmovecheck (self)))
		{
			cu_move.z = -1.0f;
		}
	}
	bi::setorigin (self, self->oldorigin);
	self.set (&qfields::velocity, cu_move * (1.0f / cu_interv));
}

// copper/cu_ai.qc:1201
void cu_movetogoalplus (Ent self, float cu_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_movetogoalplus);
	qc::cu_ai_floatmove_start (self);
	bi::movetogoal (cu_dist);
	qc::cu_ai_floatmove_finish (self, cu_dist);
}

// copper/cu_ai.qc:1208
float cu_walkmoveplus (Ent self, float cu_yaw, float cu_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_walkmoveplus);
	qc::cu_ai_floatmove_start (self);
	glm::vec3 cu_oldorg = self->origin;
	float cu_result = bi::walkmove (cu_yaw, cu_dist);
	if (qveq (cu_oldorg, self->origin) || (!cu_result))
	{
		qc::cu_ai_floatmove_finish (self, 0.0f);
		return 0.0f;
	}
	qc::cu_ai_floatmove_finish (self, cu_dist);
	return 1.0f;
}

// copper/cu_ai.qc:1231
float cu_walkmove_jitter (Ent self, float cu_yaw, float cu_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_walkmove_jitter);
	float cu_yd;
	if (qc::cu_walkmoveplus (self, cu_yaw, cu_dist) != 0.0f)
	{
		return 1.0f;
	}
	if (qbi::random () < 0.5f)
	{
		cu_yd = -15.0f;
	}
	else
	{
		cu_yd = 15.0f;
	}
	if (qc::cu_walkmoveplus (self, cu_yaw + cu_yd, cu_dist) != 0.0f)
	{
		return 1.0f;
	}
	if (qc::cu_walkmoveplus (self, cu_yaw - cu_yd, cu_dist) != 0.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// copper/cu_ai.qc:1257
void cu_ai_rush (float cu_d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_rush);
	if (!QI (qc::cu_ai_check_liquid ()))
	{
		return;
	}
	qc::cu_ai_face (game::self ());
	if (!QI (qc::cu_walkmove_jitter (game::self (), E (G->self)->ideal_yaw, cu_d)))
	{
		if (!QI (qc::cu_walkmove_jitter (game::self (), E (G->self)->ideal_yaw, cu_d * 0.5f)))
		{
			if (!QI (qc::cu_walkmove_jitter (game::self (), E (G->self)->ideal_yaw, 1.0f)))
			{
				if (qveq (E (G->self)->oldorigin, E (G->self)->origin) && (cu_d > 0.0f))
				{
					F (OFS_RETURN) = qc::cu_range (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
					if (F (OFS_RETURN) != qk::RANGE_MELEE ||
					    !qc::cu_visible (game::self (), Ent (QI (E (G->self)->enemy.bits ()))))
					{
						game::self ().set (&qfields::think, E (G->self)->cu_th_run);
						// take a half second to get around the obstacle
						qc::cu_ai_attack_finished (game::self (), 0.400000006f);
						return;
					}
				}
			}
		}
	}
	game::self ().set (&qfields::oldorigin, E (G->self)->origin);
}

// copper/cu_ai.qc:1296
float cu_ai_charge (float cu_d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_charge);
	if (!QI (qc::cu_ai_check_liquid ()))
	{
		return 0.0f;
	}
	qc::cu_ai_face (game::self ());
	if (!QI (qc::cu_walkmove_jitter (game::self (), E (G->self)->ideal_yaw, cu_d)))
	{
		if (!QI (qc::cu_walkmove_jitter (game::self (), E (G->self)->ideal_yaw, cu_d * 0.5f)))
		{
			if (!(qc::cu_walkmove_jitter (game::self (), E (G->self)->ideal_yaw, 1.0f) != 0.0f))
			{
				return 0.0f;
			}
			return 1.0f;
		}
		return 1.0f;
	}
	return 1.0f;
	return 0.0f;
}

// copper/cu_ai.qc:1325
void cu_ai_charge_side ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_charge_side);
	if (!QI (qc::cu_ai_check_liquid ()))
	{
		return;
	}
	float t90 = qc::cu_enemy_yaw (game::self ());
	game::self ().set (&qfields::ideal_yaw, t90);
	bi::ChangeYaw ();
	bi::makevectors (E (G->self)->angles);
	glm::vec3 cu_dtemp = E (E (G->self)->enemy)->origin - (30.0f * G->v_right);
	float cu_heading = bi::vectoyaw (cu_dtemp - E (G->self)->origin);
	qc::cu_walkmove_jitter (game::self (), cu_heading, 20.0f);
}

// copper/cu_ai.qc:1351
void cu_ai_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_melee);
	if (!E (G->self)->enemy)
	{
		// removed before stroke
		return;
	}
	if ((qbi::vlen (E (E (G->self)->enemy)->origin - E (G->self)->origin) <= 60.0f) ||
	    qc::cu_EntitiesTouching (G->self, Ent (QI (E (G->self)->enemy.bits ()))))
	{
		// (random() + random() + random()) * 3;
		float cu_ldmg = 3.0f + (qbi::random () * 2.0f);
		qc::cu_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, cu_ldmg, qk::cu_DMGTYPE_MELEE);
	}
}

// copper/cu_ai.qc:1366
void cu_ai_melee_side ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_melee_side);
	if (!E (G->self)->enemy)
	{
		// removed before stroke
		return;
	}
	qc::cu_ai_charge_side ();
	if (qbi::vlen (E (E (G->self)->enemy)->origin - E (G->self)->origin) > 60.0f)
	{
		return;
	}
	if (!QI (qc::cu_CanDamage (game::self (), Ent (QI (E (G->self)->enemy.bits ())), E (G->self)->origin)))
	{
		return;
	}
	int t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	float cu_ldmg = (QF (t0) + qbi::random ()) * 3.0f;
	qc::cu_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, cu_ldmg, qk::cu_DMGTYPE_MELEE);
}

// copper/cu_ai.qc:1392
void cu_ai_forward (Ent self, float cu_dist)
{
	const FnFrame frame (fnum::cu_ai_forward);
	qc::cu_walkmove_jitter (self, self->angles.y, cu_dist);
}

// copper/cu_ai.qc:1397
void cu_ai_back (Ent self, float cu_dist)
{
	const FnFrame frame (fnum::cu_ai_back);
	qc::cu_walkmove_jitter (self, self->angles.y + 180.0f, cu_dist);
}

// copper/cu_ai.qc:1410
void cu_ai_pain (Ent self, float cu_dist)
{
	const FnFrame frame (fnum::cu_ai_pain);
	qc::cu_ai_back (self, cu_dist);
}

// copper/cu_ai.qc:1422
void cu_ai_painforward (Ent self, float cu_dist)
{
	const FnFrame frame (fnum::cu_ai_painforward);
	qc::cu_ai_forward (self, cu_dist);
}

// copper/cu_ai.qc:1435
void cu_ai_walk (float cu_dist)
{
	QVR_TRACY_SCOPE (tracyZone, "game: cu_ai_walk");
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_walk);
	if (!QI (qc::cu_ai_check_liquid ()))
	{
		return;
	}
	if (qc::cu_FindTarget () != 0.0f)
	{
		return;
	}
	// wraps movetogoal
	qc::cu_movetogoalplus (game::self (), cu_dist);
}

// copper/cu_ai.qc:1455
void cu_ai_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_stand);
	if (!QI (qc::cu_ai_check_liquid ()))
	{
		return;
	}
	// if (self.flags & (cu_FL_FLY|cu_FL_SWIM))
	if ((float)((int)E (G->self)->flags & (int)3.0f) != 0.0f)
	{
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (qc::cu_FindTarget () != 0.0f)
	{
		return;
	}
	if ((G->time > E (G->self)->pausetime) && E (G->self)->goalentity.bits ())
	{
		QCALLD (E (G->self)->cu_th_walk);
		return;
	}
	bi::ChangeYaw ();
}

// copper/cu_ai.qc:1481
void cu_ai_turn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_turn);
	if (qc::cu_FindTarget () != 0.0f)
	{
		return;
	}
	bi::ChangeYaw ();
}

// copper/cu_ai.qc:1500
void cu_ai_run_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_run_melee);
	float t90 = qc::cu_enemy_yaw (game::self ());
	game::self ().set (&qfields::ideal_yaw, t90);
	bi::ChangeYaw ();
	if (qc::cu_FacingIdeal (game::self ()) != 0.0f)
	{
		QCALLD (E (G->self)->cu_th_melee);
		game::self ().set (&qfields::cu_attack_state, qk::AS_STRAIGHT);
	}
}

// copper/cu_ai.qc:1520
void cu_ai_run_missile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_run_missile);
	float t90 = qc::cu_enemy_yaw (game::self ());
	game::self ().set (&qfields::ideal_yaw, t90);
	bi::ChangeYaw ();
	if (qc::cu_FacingIdeal (game::self ()) != 0.0f)
	{
		QCALLD (E (G->self)->cu_th_missile);
		game::self ().set (&qfields::cu_attack_state, qk::AS_STRAIGHT);
		return;
	}
	game::self ().set (&qfields::cu_attack_finished, 0.0f);
}

// copper/cu_ai.qc:1549
void cu_ai_run_slide (Ent self, float cu_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_run_slide);
	float cu_ofs;
	self.set (&qfields::ideal_yaw, qc::cu_enemy_yaw (self));
	bi::ChangeYaw ();
	if ((float)((int)self->cu_customflags & (int)qk::cu_CFL_LEFTY) != 0.0f)
	{
		cu_ofs = 90.0f;
	}
	else
	{
		cu_ofs = -90.0f;
	}
	if (qc::cu_walkmoveplus (self, self->ideal_yaw + cu_ofs, cu_dist) != 0.0f)
	{
		return;
	}
	self.set (&qfields::cu_customflags, qc::cu_xor (self->cu_customflags, qk::cu_CFL_LEFTY));
	qc::cu_walkmoveplus (self, self->ideal_yaw - cu_ofs, cu_dist);
}

// copper/cu_ai.qc:1577
void cu_ai_run (float cu_dist)
{
	QVR_TRACY_SCOPE (tracyZone, "game: cu_ai_run");
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_run);
	// died in slime/lava already
	if (!QI (qc::cu_ai_check_liquid ()))
	{
		return;
	}
	if (QCPP_SNE (E (E (G->self)->enemy)->classname, qstr::player) &&
	    QCPP_SEQ (E (E (G->self)->cu_oldenemy)->classname, qstr::player))
	{
		game::self ().set (&qfields::frags, E (G->self)->frags + 1.0f);
		float t0 = (float)((int)E (G->self)->cu_customflags & (int)qk::cu_CFL_MELEEONLY);
		if ((t0 && (t0 != 0.0f) && (E (G->self)->frags > 100.0f)) || (E (G->self)->frags > 150.0f))
		{
			game::self ().set (&qfields::frags, 0.0f);
			int t1 = QCPP_ADDRESS (G->self, fld::enemy, 786730);
			QCPP_STOREP (t1, E (G->self)->cu_oldenemy);
			qc::cu_FoundTarget ();
		}
	}
	if (!QI (qc::cu_alive (Ent (QI (E (G->self)->enemy.bits ())))))
	{
		int cu_e = E (G->self)->enemy.ofs ();
		game::self ().set (&qfields::enemy, G->world);
		game::self ().set (&qfields::frags, 0.0f);
		if (qc::cu_alive (Ent (QI (E (G->self)->cu_oldenemy.bits ()))) != 0.0f)
		{
			game::self ().set (&qfields::enemy, E (G->self)->cu_oldenemy);
			qc::cu_HuntTarget (game::self ());
		}
		else
		{
			if (QCPP_SEQ (E (cu_e)->classname, qstr::player))
			{
				if (!(!G->coop || !qc::cu_ReprioritizeEnemy (game::self ())))
				{
					return;
				}
				qc::cu_ai_approach_victim (Ent (cu_e));
				return;
			}
			game::self ().set (&qfields::goalentity, G->world);
			QCALLD (E (G->self)->cu_th_stand);
			return;
		}
	}
	G->cu_enemy_vis = qc::cu_visible (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	G->cu_enemy_range = qc::cu_range (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	if (G->coop && (G->coop != 0.0f) && (E (G->self)->cu_search_time < G->time))
	{
		qc::cu_ReprioritizeEnemy (game::self ());
	}
	// if (cu_enemy_vis && !(self.enemy.cu_customflags & (cu_CFL_PLUNGE|cu_CFL_LIMBO)))
	if (G->cu_enemy_vis && (G->cu_enemy_vis != 0.0f) && !(float)((int)E (E (G->self)->enemy)->cu_customflags & (int)2112.0f))
	{
		if (QCALLDF (E (G->self)->cu_th_checkattack) != 0.0f)
		{
			if (E (G->self)->cu_attack_state == qk::AS_MISSILE)
			{
				qc::cu_ai_run_missile ();
				return;
			}
			if (E (G->self)->cu_attack_state == qk::AS_MELEE)
			{
				game::self ().set (&qfields::cu_attack_finished, 0.0f);
				qc::cu_ai_run_melee ();
				return;
			}
			if (E (G->self)->cu_attack_state == qk::AS_SLIDING)
			{
				qc::cu_ai_run_slide (game::self (), cu_dist);
			}
			return;
		}
	}
	if (E (G->self)->cu_attack_state == qk::AS_SLIDING)
	{
		qc::cu_ai_run_slide (game::self (), cu_dist);
		return;
	}
	// wraps movetogoal()
	qc::cu_movetogoalplus (game::self (), cu_dist);
}

// copper/cu_ai.qc:1676
void cu_ai_nop (Ent self)
{
	const FnFrame frame (fnum::cu_ai_nop);
	// if (self.flags & (cu_FL_FLY | cu_FL_SWIM))
	if ((float)((int)self->flags & (int)3.0f) != 0.0f)
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
