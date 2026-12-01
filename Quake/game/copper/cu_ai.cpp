// cu_ai.cpp -- the game code of QuakeC's copper/cu_ai.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/copper/cu_ai.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int enemy = 75;
constexpr int cu_search_time = 4292;
constexpr int nextthink = 46;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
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
	glm::vec3 cu_spot1, cu_spot2;
	// cu_spot1 = self.origin + self.view_ofs;
	cu_spot1 = self->origin + self->view_ofs;
	// cu_spot2 = cu_targ.origin + cu_targ.view_ofs;
	cu_spot2 = E (cu_targ)->origin + E (cu_targ)->view_ofs;
	// return (cu_spot2 - cu_spot1);
	return cu_spot2 - cu_spot1;
}

// copper/cu_ai.qc:40
float cu_range (Ent self, Ent cu_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_range);
	float cu_r;
	glm::vec3 cu_d;
	bool t0;
	// if (cu_EntitiesTouching(self, cu_targ)) // always melee someone standing on your head
	t0 = qc::cu_EntitiesTouching (self, cu_targ) != 0.0f;
	if (t0)
	{
		// return cu_RANGE_MELEE;
		return 0.0f;
	}
	// cu_d = cu_eyeline(cu_targ);
	cu_d = qc::cu_eyeline (self, cu_targ);
	// cu_r = vlen(cu_d);
	cu_r = qbi::vlen (cu_d);
	// if (cu_r < 120)
	if (cu_r < 120.0f)
	{
		// return cu_RANGE_MELEE;
		return 0.0f;
	}
	// if (cu_r < 500)
	if (cu_r < 500.0f)
	{
		// return cu_RANGE_NEAR;
		return G->TRUE_;
	}
	// if (cu_r < 900)
	if (cu_r < 900.0f)
	{
		// return cu_RANGE_MID;
		return G->VR_ATT_DAGGER_;
	}
	// if (cu_r < 1250)
	if (cu_r < 1250.0f)
	{
		// return cu_RANGE_FAR;
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// return cu_RANGE_TOOFAR;
	return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
}

// copper/cu_ai.qc:71
float cu_visible (Ent self, Ent cu_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_visible);
	glm::vec3 cu_spot1, cu_spot2;
	// cu_spot1 = self.origin + self.view_ofs;
	cu_spot1 = self->origin + self->view_ofs;
	// cu_spot2 = cu_targ.origin + cu_targ.view_ofs;
	cu_spot2 = E (cu_targ)->origin + E (cu_targ)->view_ofs;
	// cu_traceline2(cu_spot1, cu_spot2, self, cu_TRACE_NOMONSTERS|cu_TRACE_WATER); // see through other monsters
	qc::cu_traceline2 (cu_spot1, cu_spot2, self, 3.0f);
	// if (trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// return cu_FALSE;   // sight line crossed contents
		return 0.0f;
	}
	// if (trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_ai.qc:95
float cu_infront (Ent self, Ent cu_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_infront);
	float cu_dot;
	glm::vec3 cu_vec;
	// if (self.cu_customflags & cu_CFL_OMNIVISION)
	if ((float)((int)self->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// cu_vec = normalize (cu_targ.origin - self.origin);
	cu_vec = qbi::normalize (E (cu_targ)->origin - self->origin);
	// cu_dot = cu_vec * v_forward;
	cu_dot = qdot (cu_vec, G->v_forward);
	// if ( cu_dot > 0.3)
	if (cu_dot > 0.300000012f)
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_ai.qc:124
float cu_z_overlap (Ent self, Ent cu_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_z_overlap);
	float t0, t1;
	// return (self.absmin_z < cu_targ.absmax_z && cu_targ.absmin_z < self.absmax_z);
	t1 = E (cu_targ)->absmax.z;
	t0 = self->absmin.z < t1;
	if (QI (t0))
	{
		t1 = E (cu_targ)->absmin.z < self->absmax.z;
	}
	return t0 && t1;
}

// copper/cu_ai.qc:137
glm::vec3 cu_enemy_vispos (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enemy_vispos);
	float cu_hadjust, t2;
	int t3 = I (87872); // (read before written on a path: the VM's slot)
	glm::vec3 cu_dir, cu_visOrg, v0;
	// if (!cu_has_invis(self.enemy) || self.classname == "monster_dog" )
	t2 = !qc::cu_has_invis (self->enemy);
	if (!QI (t2))
	{
		t3 = QI (QCPP_SEQ (self->classname, qstr::monster_dog));
	}
	if (t2 || QF (t3))
	{
		// return self.enemy.origin;
		return E (self->enemy)->origin;
	}
	// if ( time < self.cu_dmgtime + 1 ) // shooting right at a monster gives you away for a moment
	if (G->time < (self->cu_dmgtime + 1.0f))
	{
		// return self.enemy.origin;
		return E (self->enemy)->origin;
	}
	// cu_dir = self.enemy.origin - self.origin;
	cu_dir = E (self->enemy)->origin - self->origin;
	// cu_visOrg = cu_SinCos(time * 121 - self.origin_x - self.origin_y) * (vlen(cu_dir) * 0.8 - 64);// * 0.4 + 64);
	t2 = (G->time * 121.0f) - self->origin.x;
	v0 = qc::cu_SinCos (t2 - self->origin.y);
	t2 = qbi::vlen (cu_dir) * 0.800000012f;
	cu_visOrg = v0 * (t2 - 64.0f);
	// cu_hadjust = normalize(cu_dir) * normalize(cu_visOrg);
	v0 = qbi::normalize (cu_dir);
	cu_hadjust = qdot (v0, qbi::normalize (cu_visOrg));
	// cu_visOrg_z = cu_dir_z * cu_hadjust * 0.5;
	cu_visOrg.z = (cu_dir.z * cu_hadjust) * 0.5f;
	// cu_visOrg += self.enemy.origin;
	cu_visOrg = cu_visOrg + E (self->enemy)->origin;
	// return cu_visOrg;
	return cu_visOrg;
}

// copper/cu_ai.qc:167
float cu_alive (Ent cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_alive);
	// if (cu_e.health <= 0) return cu_FALSE;
	if (E (cu_e)->health <= 0.0f)
	{
		return 0.0f;
	}
	// if (cu_e.cu_customflags & (cu_CFL_KNOCKEDDOWN)) return cu_FALSE;
	if ((float)((int)E (cu_e)->cu_customflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		return 0.0f;
	}
	// if (cu_e.deadflag) return cu_FALSE;
	if (E (cu_e)->deadflag != 0.0f)
	{
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_ai.qc:182
float cu_enemy_yaw (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enemy_yaw);
	// if (!self.enemy)
	if (!self->enemy)
	{
		// return self.ideal_yaw;
		return self->ideal_yaw;
	}
	// return vectoyaw(cu_enemy_vispos() - self.origin);
	QSETV (OFS_RETURN, qc::cu_enemy_vispos (self));
	return bi::vectoyaw (QV (OFS_RETURN) - self->origin);
}

// copper/cu_ai.qc:195
float cu_FacingIdeal (Ent self)
{
	const FnFrame frame (fnum::cu_FacingIdeal);
	float t0;
	// return (cu_angledif(self.angles_y,self.ideal_yaw) < 45);
	t0 = qc::cu_angledif (self->angles.y, self->ideal_yaw) < 45.0f;
	return t0;
}

// copper/cu_ai.qc:207
glm::vec3 cu_enemy_aim_vertical (Ent self)
{
	const FnFrame frame (fnum::cu_enemy_aim_vertical);
	float cu_up;
	glm::vec3 cu_dir;
	// float cu_up = self.enemy.maxs_z * 1.6;
	cu_up = E (self->enemy)->maxs.z * 1.60000002f;
	// vector cu_dir = normalize(self.enemy.origin - self.origin);
	cu_dir = qbi::normalize (E (self->enemy)->origin - self->origin);
	// cu_up *= cu_max(0, cu_dir_z);
	cu_up = cu_up * qc::cu_max (0.0f, cu_dir.z);
	// return cu_Vector(0,0,cu_up);
	return qc::cu_Vector (0.0f, 0.0f, cu_up);
}

// copper/cu_ai.qc:228
glm::vec3 cu_LeadTarget (Ent self, glm::vec3 cu_source, float cu_misvel, float cu_degree)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_LeadTarget);
	float t2 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 cu_vel, cu_lead_offset, cu_evel;
	// cu_vel = cu_enemy_vispos() - cu_source;
	cu_vel = qc::cu_enemy_vispos (self) - cu_source;
	// if (cu_has_invis(self.enemy))
	t0 = qc::cu_has_invis (self->enemy) != 0.0f;
	if (QI (t0))
	{
		// return cu_vel;
		return cu_vel;
	}
	// cu_evel = self.enemy.velocity;
	cu_evel = E (self->enemy)->velocity;
	// if( !(self.enemy.flags & cu_FL_ONGROUND) && fabs(cu_evel_z) < 275 )
	t0 = !(float)((int)E (self->enemy)->flags & (int)G->FL_ONGROUND_);
	if (QI (t0))
	{
		t2 = qbi::fabs (cu_evel.z) < 275.0f;
	}
	if (t0 && t2)
	{
		// cu_evel_z = 0; // ignore if the player is jumping around
		cu_evel.z = 0.0f;
	}
	// cu_lead_offset = (vlen(cu_vel) / cu_misvel) * cu_evel * cu_degree;
	t0 = qbi::vlen (cu_vel) / cu_misvel;
	cu_lead_offset = (t0 * cu_evel) * cu_degree;
	// return cu_vel + cu_lead_offset;
	return cu_vel + cu_lead_offset;
}

// copper/cu_ai.qc:275
float cu_enemy_priority (Ent self, Ent cu_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_enemy_priority);
	float cu_r, cu_d, cu_p, t1;
	glm::vec3 cu_vec;
	// cu_r = cu_RANGE_TOOFAR - cu_range(cu_targ); // melee = 4, near = 3 ...
	F (OFS_RETURN) = qc::cu_range (self, cu_targ);
	cu_r = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ - F (OFS_RETURN);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// cu_vec = cu_targ.origin - self.origin;
	cu_vec = E (cu_targ)->origin - self->origin;
	// cu_vec_z *= 2;
	cu_vec.z = cu_vec.z * 2.0f;
	// cu_vec = normalize(cu_vec);
	cu_vec = qbi::normalize (cu_vec);
	// cu_d = (cu_vec * v_forward + 2) / 2; // 0.5=behind, 1.5=dead ahead
	cu_d = (qdot (cu_vec, G->v_forward) + 2.0f) / 2.0f;
	// cu_p = cu_r * cu_d;
	cu_p = cu_r * cu_d;
	// if (!cu_visible(cu_targ))
	t1 = qc::cu_visible (self, cu_targ);
	if (!QI (t1))
	{
		// cu_p *= 0.5; // no LOS
		cu_p = cu_p * 0.5f;
	}
	// if (cu_has_invis(cu_targ))
	t1 = qc::cu_has_invis (cu_targ) != 0.0f;
	if (QI (t1))
	{
		// cu_p *= 0.25; // under the radar
		cu_p = cu_p * 0.25f;
	}
	// if (cu_has_quad(cu_targ))
	t1 = qc::cu_has_quad (cu_targ) != 0.0f;
	if (QI (t1))
	{
		// cu_p *= 4;  // way over the radar
		cu_p = cu_p * 4.0f;
	}
	// return cu_p;
	return cu_p;
}

// copper/cu_ai.qc:321
float cu_ReprioritizeEnemy (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ReprioritizeEnemy);
	float cu_priority, cu_bestp;
	int cu_pl, cu_best, t0;
	// if (self.enemy.classname != "player") return cu_FALSE;
	if (QI (QCPP_SNE (E (self->enemy)->classname, qstr::player)))
	{
		return 0.0f;
	}
	// cu_bestp = -1;
	cu_bestp = -1.0f;
	// cu_best = world;
	cu_best = G->world.ofs ();
	// cu_pl = nextent(world);
	cu_pl = bi::nextent (G->world).ofs ();
	// while (cu_pl.flags & cu_FL_CLIENT)
	for (;;)
	{
		frame.loop ();
		t0 = QI ((float)((int)E (cu_pl)->flags & (int)G->FL_CLIENT_) != 0.0f);
		if (!t0)
			break;
		// if (cu_FilterTarget(cu_pl))
		t0 = QI (qc::cu_FilterTarget (self, Ent (cu_pl)) != 0.0f);
		if (t0)
		{
			// cu_priority = cu_enemy_priority(cu_pl);
			cu_priority = qc::cu_enemy_priority (self, Ent (cu_pl));
			// if (cu_priority > cu_bestp)
			if (cu_priority > cu_bestp)
			{
				// cu_bestp = cu_priority;
				cu_bestp = cu_priority;
				// cu_best = cu_pl;
				cu_best = cu_pl;
			}
			// cu_pl = nextent(cu_pl);
		}
		cu_pl = bi::nextent (Ent (cu_pl)).ofs ();
	}
	// }
	// if (cu_best && cu_best != self.enemy)
	if (cu_best)
	{
		t0 = QI (cu_best != self->enemy.ofs ());
	}
	if (QF (cu_best) && QF (t0))
	{
		// self.cu_oldenemy = self.enemy;
		self.set (&qfields::cu_oldenemy, self->enemy);
		// self.enemy = cu_best;
		self.set (&qfields::enemy, Ent (cu_best));
		// self.goalentity = cu_best;
		self.set (&qfields::goalentity, Ent (cu_best));
		// self.cu_search_time = time + 1;
		self.set (&qfields::cu_search_time, G->time + 1.0f);
		// cu_sight_entity = self;
		G->cu_sight_entity = self;
		// cu_sight_entity_time = time;
		G->cu_sight_entity_time = G->time;
		// self.cu_show_hostile = time + 1;
		self.set (&qfields::cu_show_hostile, G->time + 1.0f);
		// cu_ai_attack_finished(1);
		qc::cu_ai_attack_finished (self, 1.0f);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_ai.qc:371
float cu_CheckClearAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckClearAttack);
	float t1;
	int t0;
	glm::vec3 cu_spot1, cu_spot2;
	// if (self.enemy.cu_customflags & (cu_CFL_PLUNGE|cu_CFL_LIMBO) || self.enemy.deadflag == cu_DEAD_SPECTATING)
	t0 = QI ((float)((int)E (self->enemy)->cu_customflags & (int)2112.0f));
	t1 = QF (t0) != 0.0f;
	if (!QI (t1))
	{
		t1 = E (self->enemy)->deadflag == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (QF (t0) || t1)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_has_invis(self.enemy))
	t0 = QI (qc::cu_has_invis (self->enemy) != 0.0f);
	if (t0)
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// cu_spot1 = self.origin + self.view_ofs;
	cu_spot1 = self->origin + self->view_ofs;
	// cu_spot2 = cu_enemy_vispos() + self.enemy.view_ofs;
	QSETV (OFS_RETURN, qc::cu_enemy_vispos (self));
	cu_spot2 = QV (OFS_RETURN) + E (self->enemy)->view_ofs;
	// cu_traceline2(cu_spot1, cu_spot2, self, cu_TRACE_WATER);
	qc::cu_traceline2 (cu_spot1, cu_spot2, self, G->VR_ATT_DAGGER_);
	// if (trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// return cu_FALSE; // sight line crossed contents
		return 0.0f;
	}
	// if (trace_ent != self.enemy)
	if (G->trace_ent != self->enemy)
	{
		// if (trace_ent.classname == "player")
		if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::player))
		{
			// return cu_TRUE; // go ahead and hit a player
			return G->TRUE_;
		}
		// return cu_FALSE; // don't have a clear shot
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_ai.qc:408
void cu_ai_attack_finished (Ent self, float cu_t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_attack_finished);
	// self.cu_attack_finished = time + cu_t;
	self.set (&qfields::cu_attack_finished, G->time + cu_t);
	// }
}

// copper/cu_ai.qc:420
void cu_ai_check_refire (Ent self, game::Fn cu_th)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_check_refire);
	float cu_r, t0;
	// if (cu_skill != 3)
	if (G->cu_skill != 3.0f)
	{
		// return;
		return;
	}
	// if (!cu_alive(self.enemy))
	t0 = qc::cu_alive (self->enemy);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// if (cu_has_invis(self.enemy))
	t0 = qc::cu_has_invis (self->enemy) != 0.0f;
	if (QI (t0))
	{
		// return; // let the ring buy breathing room on nightmare
		return;
	}
	// cu_enemy_range == cu_range(self.enemy);
	F (OFS_RETURN) = qc::cu_range (self, self->enemy);
	// if (cu_enemy_range == cu_RANGE_MELEE)
	if (G->cu_enemy_range == G->cVR_OffHand)
	{
		// self.cu_attack_finished = 0;
		self.set (&qfields::cu_attack_finished, 0.0f);
		// return;
		return;
	}
	// else if (cu_enemy_range >= cu_RANGE_FAR)
	if (G->cu_enemy_range >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return;
		return;
	}
	// if (!cu_CheckClearAttack())
	t0 = qc::cu_CheckClearAttack (self);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// float cu_r = random() * 4;
	cu_r = qbi::random () * 4.0f;
	// if ( cu_r > self.cu_cnt + 0.5 )
	if (cu_r > (self->cu_cnt + 0.5f))
	{
		// self.cu_cnt += 1;
		self.set (&qfields::cu_cnt, self->cu_cnt + 1.0f);
		// self.think = cu_th;
		self.set (&qfields::think, cu_th);
		// return;
		return;
	}
	// self.cu_cnt = 0;
	self.set (&qfields::cu_cnt, 0.0f);
	// }
}

// copper/cu_ai.qc:453
void cu_nmspeed (Ent self, float cu_rate)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_nmspeed);
	// if (cu_skill == 3)
	if (G->cu_skill == 3.0f)
	{
		// self.cu_walkframe = cu_rate;
		self.set (&qfields::cu_walkframe, cu_rate);
		// }
		return;
	}
	// self.cu_walkframe = 0.1;
	self.set (&qfields::cu_walkframe, 0.100000001f);
	// }
}

// copper/cu_ai.qc:460
void cu_nmfast (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_nmfast);
	// if (self.health > 0 && self.nextthink > 0)
	if (self->health > 0.0f && self->nextthink > 0.0f)
	{
		// self.nextthink = time + self.cu_walkframe;
		self.set (&qfields::nextthink, G->time + self->cu_walkframe);
	}
	// }
}

// copper/cu_ai.qc:474
float cu_CheckAttack (Ent self)
{
	QVR_TRACY_SCOPE (tracyZone, "game: cu_CheckAttack");
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckAttack);
	float cu_chance = F (77324); // (read before written on a path: the VM's slot)
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	bool t2;
	// if (!cu_CheckClearAttack()) return cu_FALSE;
	t0 = qc::cu_CheckClearAttack (self);
	if (!QI (t0))
	{
		return 0.0f;
	}
	// if ((cu_enemy_range == cu_RANGE_MELEE  && cu_z_overlap(self.enemy)) ||
	t0 = G->cu_enemy_range == G->cVR_OffHand && qc::cu_z_overlap (self, self->enemy);
	if (!QI (t0))
	{
		// (cu_has_invis(self.enemy) && random() < 0.1) ) // wave arms randomly now and then if target is invisible
		t1 = qc::cu_has_invis (self->enemy);
		t2 = t1 != 0.0f;
		if (t2)
		{
			t2 = qbi::random () < 0.100000001f;
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// if (self.cu_th_melee)
		if (self->cu_th_melee)
		{
			// self.cu_attack_state = cu_AS_MELEE;
			self.set (&qfields::cu_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return cu_TRUE;
			return G->TRUE_;
		}
		// if (!self.cu_th_missile) return cu_FALSE;
	}
	if (!self->cu_th_missile)
	{
		return 0.0f;
	}
	// if (cu_enemy_range >= cu_RANGE_FAR) return cu_FALSE;
	if (G->cu_enemy_range >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return 0.0f;
	}
	// if (cu_enemy_range == cu_RANGE_MELEE)
	if (G->cu_enemy_range == G->cVR_OffHand)
	{
		// cu_chance = 0.9;
		cu_chance = 0.899999976f;
		// self.cu_attack_finished = 0;
		self.set (&qfields::cu_attack_finished, 0.0f);
	}
	// if (time < self.cu_attack_finished) return cu_FALSE; // after melee check
	if (G->time < self->cu_attack_finished)
	{
		return 0.0f;
	}
	// if (cu_enemy_range == cu_RANGE_NEAR)
	if (G->cu_enemy_range == G->TRUE_)
	{
		// if (self.cu_th_melee)
		if (self->cu_th_melee)
		{
			// cu_chance = 0.2;
			cu_chance = 0.200000003f;
			// else
			// cu_chance = 0.4;
		}
		else
		{
			cu_chance = 0.400000006f;
			// else if (cu_enemy_range == cu_RANGE_MID)
		}
	}
	else if (G->cu_enemy_range == G->VR_ATT_DAGGER_)
	{
		// if (self.cu_th_melee)
		if (self->cu_th_melee)
		{
			// cu_chance = 0.05;
			cu_chance = 0.0500000007f;
			// else
			// cu_chance = 0.1;
		}
		else
		{
			cu_chance = 0.100000001f;
			// else if (cu_enemy_range >= cu_RANGE_FAR)
		}
	}
	else if (G->cu_enemy_range >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// cu_chance = 0;
		cu_chance = 0.0f;
	}
	// if (random() < cu_chance)
	t0 = qbi::random () < cu_chance;
	if (QI (t0))
	{
		// self.cu_attack_state = cu_AS_MISSILE;
		self.set (&qfields::cu_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// cu_ai_attack_finished (2*random());
		qc::cu_ai_attack_finished (self, 2.0f * qbi::random ());
		// return cu_TRUE;
		return G->TRUE_;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_ai.qc:535
void cu_HuntTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_HuntTarget);
	int t0, t1;
	// self.goalentity = self.enemy;
	self.set (&qfields::goalentity, self->enemy);
	// self.ideal_yaw = cu_enemy_yaw();
	self.set (&qfields::ideal_yaw, qc::cu_enemy_yaw (self));
	// self.think = self.cu_th_run;
	self.set (&qfields::think, self->cu_th_run);
	// self.nextthink = time + 0.05;
	t1 = QCPP_ADDRESS (self, fld::nextthink, 785394);
	QCPP_STOREP (t1, QI (G->time + 0.0500000007f));
	// if (cu_skill == 3)
	if (G->cu_skill == 3.0f)
	{
		// if (self.classname == "monster_tarbaby" || self.classname == "monster_army")
		t0 = QI (QCPP_SEQ (self->classname, qstr::monster_tarbaby));
		if (!t0)
		{
			t1 = QI (QCPP_SEQ (self->classname, qstr::monster_army));
		}
		if (QF (t0) || QF (t1))
		{
			// cu_ai_attack_finished(0.3);
			qc::cu_ai_attack_finished (self, 0.300000012f);
			// else
			return;
		}
		// cu_ai_attack_finished(0.7);
		qc::cu_ai_attack_finished (self, 0.699999988f);
		// }
		return;
	}
	// else cu_ai_attack_finished (1);
	qc::cu_ai_attack_finished (self, 1.0f);
	// }
}

// copper/cu_ai.qc:553
void cu_SightSound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SightSound);
	float cu_rsnd;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.classname == "monster_ogre" )
	if (QCPP_SEQ (self->classname, qstr::monster_ogre))
	{
		// sound (self, cu_CHAN_VOICE, "ogre/ogwake.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::ogre_ogwake_wav, 1.0f, G->TRUE_);
		// }
		return;
	}
	// else if (self.classname == "monster_knight" || self.classname == "monster_axegrunt")
	t0 = QI (QCPP_SEQ (self->classname, qstr::monster_knight));
	if (!t0)
	{
		t1 = QI (QCPP_SEQ (self->classname, qstr::monster_axegrunt));
	}
	if (QF (t0) || QF (t1))
	{
		// sound (self, cu_CHAN_VOICE, "knight/ksight.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::knight_ksight_wav, 1.0f, G->TRUE_);
		// }
		return;
	}
	// else if (self.classname == "monster_shambler")
	if (QCPP_SEQ (self->classname, qstr::monster_shambler))
	{
		// sound (self, cu_CHAN_VOICE, "shambler/ssight.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::shambler_ssight_wav, 1.0f, G->TRUE_);
		// }
		return;
	}
	// else if (self.classname == "monster_demon1")
	if (QCPP_SEQ (self->classname, qstr::monster_demon1))
	{
		// sound (self, cu_CHAN_VOICE, "demon/sight2.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::demon_sight2_wav, 1.0f, G->TRUE_);
		// }
		return;
	}
	// else if (self.classname == "monster_wizard")
	if (QCPP_SEQ (self->classname, qstr::monster_wizard))
	{
		// sound (self, cu_CHAN_VOICE, "wizard/wsight.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::wizard_wsight_wav, 1.0f, G->TRUE_);
		// }
		return;
	}
	// else if (self.classname == "monster_zombie")
	if (QCPP_SEQ (self->classname, qstr::monster_zombie))
	{
		// sound (self, cu_CHAN_VOICE, "zombie/z_idle.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->TRUE_);
		// }
		return;
	}
	// else if (self.classname == "monster_dog")
	if (QCPP_SEQ (self->classname, qstr::monster_dog))
	{
		// sound (self, cu_CHAN_VOICE, "dog/dsight.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::dog_dsight_wav, 1.0f, G->TRUE_);
		// }
		return;
	}
	// else if (self.classname == "monster_hell_knight" )
	if (QCPP_SEQ (self->classname, qstr::monster_hell_knight))
	{
		// sound (self, cu_CHAN_VOICE, "hknight/sight1.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::hknight_sight1_wav, 1.0f, G->TRUE_);
		// }
		return;
	}
	// else if (self.classname == "monster_tarbaby")
	if (QCPP_SEQ (self->classname, qstr::monster_tarbaby))
	{
		// sound (self, cu_CHAN_VOICE, "blob/sight1.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::blob_sight1_wav, 1.0f, G->TRUE_);
		// }
		return;
	}
	// else if (self.classname == "monster_enforcer")
	if (QCPP_SEQ (self->classname, qstr::monster_enforcer))
	{
		// cu_rsnd = random();
		cu_rsnd = qbi::random ();
		// if (cu_rsnd < 0.25)
		if (cu_rsnd < 0.25f)
		{
			// sound (self, cu_CHAN_VOICE, "enforcer/sight1.wav", 1, cu_ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::enforcer_sight1_wav, 1.0f, G->TRUE_);
			// else if (cu_rsnd < 0.5)
			return;
		}
		if (cu_rsnd < 0.5f)
		{
			// sound (self, cu_CHAN_VOICE, "enforcer/sight2.wav", 1, cu_ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::enforcer_sight2_wav, 1.0f, G->TRUE_);
			// else if (cu_rsnd < 0.75)
			return;
		}
		if (cu_rsnd < 0.75f)
		{
			// sound (self, cu_CHAN_VOICE, "enforcer/sight3.wav", 1, cu_ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::enforcer_sight3_wav, 1.0f, G->TRUE_);
			// else
			return;
		}
		// sound (self, cu_CHAN_VOICE, "enforcer/sight4.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::enforcer_sight4_wav, 1.0f, G->TRUE_);
		// }
		return;
	}
	// else if (self.classname == "monster_army")
	if (QCPP_SEQ (self->classname, qstr::monster_army))
	{
		// sound (self, cu_CHAN_VOICE, "soldier/sight1.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::soldier_sight1_wav, 1.0f, G->TRUE_);
		// }
		return;
	}
	// else if (self.classname == "monster_shalrath")
	if (QCPP_SEQ (self->classname, qstr::monster_shalrath))
	{
		// sound (self, cu_CHAN_VOICE, "shalrath/sight.wav", 1, cu_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::shalrath_sight_wav, 1.0f, G->TRUE_);
	}
	// }
}

// copper/cu_ai.qc:592
void cu_FoundTarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_FoundTarget);
	float t0;
	int t1;
	// while(!cu_alive(self.enemy))
	for (;;)
	{
		frame.loop ();
		t0 = qc::cu_alive (Ent (QI (E (G->self)->enemy.bits ())));
		if (QI (t0))
			goto s785589;
		// if (self.cu_oldenemy && cu_alive(self.cu_oldenemy))
		t0 = E (G->self)->cu_oldenemy.bits ();
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::cu_alive (Ent (QI (E (G->self)->cu_oldenemy.bits ())));
		}
		if (!(t0 && F (OFS_RETURN)))
			break;
		// self.enemy = self.cu_oldenemy;
		game::self ().set (&qfields::enemy, E (G->self)->cu_oldenemy);
		// self.cu_oldenemy = world;
		game::self ().set (&qfields::cu_oldenemy, G->world);
	}
	// else
	// self.enemy = world;
	game::self ().set (&qfields::enemy, G->world);
	// self.cu_th_stand();
	QCALLD (E (G->self)->cu_th_stand);
	// return;
	return;
	// cu_monster_alt_use(cu_TRUE, cu_FALSE, cu_FALSE, cu_FALSE); // fire wake target if applicable
s785589:
	qc::cu_monster_alt_use (G->TRUE_, G->cVR_OffHand, G->cVR_OffHand, G->cVR_OffHand);
	// if (self.enemy.classname == "player")
	if (QCPP_SEQ (E (E (G->self)->enemy)->classname, qstr::player))
	{
		// cu_sight_entity = self;
		G->cu_sight_entity = G->self;
		// cu_sight_entity_time = time;
		G->cu_sight_entity_time = G->time;
	}
	// self.cu_show_hostile = time + 1; // wake up other monsters
	game::self ().set (&qfields::cu_show_hostile, G->time + 1.0f);
	// self.cu_dmgtime = time + 1;  // aggro timer
	game::self ().set (&qfields::cu_dmgtime, G->time + 1.0f);
	// self.cu_search_time = time + 3; // aggro timer
	t1 = QCPP_ADDRESS (G->self, fld::cu_search_time, 785607);
	QCPP_STOREP (t1, QI (G->time + 3.0f));
	// cu_SightSound ();
	qc::cu_SightSound (game::self ());
	// if (self.movetype == cu_MOVETYPE_STEP && self.movedir != '0 0 0')
	t0 = E (G->self)->movetype == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (QI (t0))
	{
		t1 = QI (qvne (E (G->self)->movedir, glm::vec3 (0.0f, 0.0f, 0.0f)));
	}
	if (t0 && QF (t1))
	{
		// self.velocity = self.movedir;
		game::self ().set (&qfields::velocity, E (G->self)->movedir);
		// self.flags = cu_not(self.flags, cu_FL_ONGROUND);
		F (OFS_RETURN) = qc::cu_not (E (G->self)->flags, G->FL_ONGROUND_);
		game::self ().set (&qfields::flags, F (OFS_RETURN));
		// self.movedir = '0 0 0'; // don't leap again if an infight starts
		game::self ().set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// cu_HuntTarget ();
	qc::cu_HuntTarget (game::self ());
	// }
}

// copper/cu_ai.qc:634
float cu_FilterTarget (Ent self, Ent cu_client)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_FilterTarget);
	float t0, t1;
	// if (cu_client.flags & cu_FL_NOTARGET || cu_client.movetype == cu_MOVETYPE_NOCLIP)
	t0 = (float)((int)E (cu_client)->flags & (int)G->VR_HANDGUARD_MAIN_);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (cu_client)->movetype == G->FL_CLIENT_;
	}
	if (t0 || t1)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_client.health <= 0 || cu_client.deadflag)
	if ((E (cu_client)->health <= 0.0f) || E (cu_client)->deadflag)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_client.cu_customflags & (cu_CFL_PLUNGE|cu_CFL_LIMBO))
	if ((float)((int)E (cu_client)->cu_customflags & (int)2112.0f) != 0.0f)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_range(cu_client) == cu_RANGE_TOOFAR)
	F (OFS_RETURN) = qc::cu_range (self, cu_client);
	if (F (OFS_RETURN) == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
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
	// if ( cu_sight_entity_time >= time - 0.1 && ( !(self.spawnflags & cu_SPAWN_AMBUSH ) ) )
	t0 = G->cu_sight_entity_time >= (G->time - 0.100000001f);
	if (QI (t0))
	{
		t1 = !(float)((int)E (G->self)->spawnflags & (int)G->TRUE_);
	}
	if (t0 && t1)
	{
		// cu_client = cu_sight_entity;
		cu_client = G->cu_sight_entity.ofs ();
		// if (cu_client.enemy == self.enemy)
		t1 = E (G->self)->enemy.bits ();
		if (!(E (cu_client)->enemy.ofs () == QI (t1)))
			goto s785674;
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_client = checkclient();
	cu_client = bi::checkclient ().ofs ();
	// if (!cu_client)
	if (!cu_client)
	{
		// return cu_FALSE; // no check entities in PVS
		return 0.0f;
	}
	// if (cu_client == self.enemy)
s785674:
	if (cu_client == E (G->self)->enemy.ofs ())
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (!cu_FilterTarget(cu_client))
	t0 = qc::cu_FilterTarget (game::self (), Ent (cu_client));
	if (!QI (t0))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_client.classname != "player" && !cu_FilterTarget(cu_client.enemy))
	t0 = QCPP_SNE (E (cu_client)->classname, qstr::player);
	if (QI (t0))
	{
		t1 = !qc::cu_FilterTarget (game::self (), E (cu_client)->enemy);
	}
	if (t0 && t1)
	{
		// return cu_FALSE; // don't wake up other monsters in notarget mode
		return 0.0f;
	}
	// if (!cu_visible (cu_client))
	t0 = qc::cu_visible (game::self (), Ent (cu_client));
	if (!QI (t0))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_r = cu_range(cu_client);
	cu_r = qc::cu_range (game::self (), Ent (cu_client));
	// if (cu_r == cu_RANGE_NEAR)
	if (cu_r == G->TRUE_)
	{
		// if (cu_client.cu_show_hostile < time && !cu_infront(cu_client))
		t0 = E (cu_client)->cu_show_hostile < G->time;
		if (QI (t0))
		{
			t1 = !qc::cu_infront (game::self (), Ent (cu_client));
		}
		if (!(t0 && t1))
			goto s785721;
		// return cu_FALSE;
		return 0.0f;
	}
	// else if (cu_r == cu_RANGE_MID || cu_r == cu_RANGE_FAR)
	t1 = cu_r == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if ((cu_r == G->VR_ATT_DAGGER_) || t1)
	{
		// if ( !cu_infront(cu_client) )
		t0 = qc::cu_infront (game::self (), Ent (cu_client));
		if (!QI (t0))
		{
			// return cu_FALSE;
			return 0.0f;
		}
		// if (cu_has_invis(cu_client))
	}
s785721:
	t0 = qc::cu_has_invis (Ent (cu_client)) != 0.0f;
	if (QI (t0))
	{
		// if (!(cu_r == cu_RANGE_MELEE && self.classname == "monster_dog" && cu_client.classname == "player"))
		t0 = cu_r == G->cVR_OffHand;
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
			// if (cu_client.cu_show_hostile < time)
			if (E (cu_client)->cu_show_hostile < G->time)
			{
				// return cu_FALSE;
				return 0.0f;
			}
			// if (cu_r == cu_RANGE_FAR)
			if (cu_r == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// return cu_FALSE;
				return 0.0f;
			}
			// self.enemy = cu_client;
		}
	}
	game::self ().set (&qfields::enemy, Ent (cu_client));
	// if (self.enemy.classname != "player")
	if (QI (QCPP_SNE (E (E (G->self)->enemy)->classname, qstr::player)))
	{
		// self.enemy = self.enemy.enemy; // angered by a monster angering, use its enemy
		game::self ().set (&qfields::enemy, E (E (G->self)->enemy)->enemy);
		// if (self.enemy.classname != "player")
		if (QI (QCPP_SNE (E (E (G->self)->enemy)->classname, qstr::player)))
		{
			// self.enemy = world;
			game::self ().set (&qfields::enemy, G->world);
			// return cu_FALSE;
			return 0.0f;
		}
		// cu_FoundTarget();
	}
	qc::cu_FoundTarget ();
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_ai.qc:740
void cu_ai_freeze_monster (Ent cu_m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_freeze_monster);
	float t1;
	// if (cu_m == world)
	if (cu_m == G->world)
	{
		// error("tried to freeze the world");
		bi::error (qstr::tried_to_freeze_the_world);
	}
	// if (cu_m.nextthink > time + 0.11 || cu_m.nextthink < time)
	t1 = G->time + 0.109999999f;
	if (E (cu_m)->nextthink > t1 || E (cu_m)->nextthink < G->time)
	{
		// return; // don't mess with what isn't active anyway
		return;
	}
	// cu_m.nextthink = time + cu_A_SHITLOAD;
	cu_m.set (&qfields::nextthink, G->time + G->cu_A_SHITLOAD);
	// cu_m.button0 = cu_m.movetype;
	cu_m.set (&qfields::button0, E (cu_m)->movetype);
	// cu_m.button1 = cu_m.solid;
	cu_m.set (&qfields::button1, E (cu_m)->solid);
	// cu_m.button2 = cu_m.takedamage;
	cu_m.set (&qfields::button2, E (cu_m)->takedamage);
	// cu_m.oldorigin = cu_m.velocity;
	cu_m.set (&qfields::oldorigin, E (cu_m)->velocity);
	// cu_m.movetype = cu_MOVETYPE_NONE;
	cu_m.set (&qfields::movetype, 0.0f);
	// cu_m.solid = cu_SOLID_NOT;
	cu_m.set (&qfields::solid, 0.0f);
	// cu_m.takedamage = cu_DAMAGE_NO;
	cu_m.set (&qfields::takedamage, 0.0f);
	// cu_m.velocity = cu_VEC_ORIGIN;
	cu_m.set (&qfields::velocity, G->VEC_ORIGIN_);
	// }
}

// copper/cu_ai.qc:761
void cu_ai_unfreeze_monster (Ent cu_m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_unfreeze_monster);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (cu_m == world)
	if (cu_m == G->world)
	{
		// error("tried to unfreeze the world");
		bi::error (qstr::tried_to_unfreeze_the_world);
	}
	// if (!cu_m.button0 && !cu_m.button1 && !cu_m.button2)
	t0 = !E (cu_m)->button0;
	if (QI (t0))
	{
		t1 = !E (cu_m)->button1;
	}
	if ((t0 && t1) && !E (cu_m)->button2)
	{
		// return; // never frozen
		return;
	}
	// cu_m.nextthink = time + random() * 0.1 + 0.01;
	t0 = qbi::random () * 0.100000001f;
	cu_m.set (&qfields::nextthink, (G->time + t0) + 0.00999999978f);
	// cu_m.movetype = cu_m.button0;
	cu_m.set (&qfields::movetype, E (cu_m)->button0);
	// cu_m.solid = cu_m.button1;
	cu_m.set (&qfields::solid, E (cu_m)->button1);
	// cu_m.takedamage = cu_m.button2;
	cu_m.set (&qfields::takedamage, E (cu_m)->button2);
	// cu_m.velocity = cu_m.oldorigin;
	cu_m.set (&qfields::velocity, E (cu_m)->oldorigin);
	// cu_m.button0 = cu_m.button1 = cu_m.button2 = 0;
	cu_m.set (&qfields::button2, 0.0f);
	cu_m.set (&qfields::button1, 0.0f);
	cu_m.set (&qfields::button0, 0.0f);
	// }
}

// copper/cu_ai.qc:787
void cu_path_corner_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_path_corner_touch);
	float t0;
	// if (VR_Rules_PathCornerTouch()) return; // QVR: our monsters follow it as ours (vr_rules_monsters.qc)
	t0 = qc::VR_Rules_PathCornerTouch () != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (other.goalentity != self) return;
	if (E (G->other)->goalentity != G->self)
	{
		return;
	}
	// if (other.enemy) return;  // fighting, not following a path
	if (E (G->other)->enemy)
	{
		return;
	}
	// if (self.target != cu_string_null)
	if (QI (QCPP_SNE (E (G->self)->target, G->cu_string_null)))
	{
		// other.goalentity = cu_findunlocked(world, targetname, self.target);
		I (OFS_RETURN) = qc::cu_findunlocked (G->world, fld::targetname, game::Str (QI (E (G->self)->target.bits ()))).ofs ();
		G->other.set (&qfields::goalentity, Ent (I (OFS_RETURN)));
		// else
		// other.goalentity = world;
	}
	else
	{
		G->other.set (&qfields::goalentity, G->world);
		// if (!other.goalentity)
	}
	if (!E (G->other)->goalentity)
	{
		// other.pausetime = time + cu_A_SHITLOAD;
		G->other.set (&qfields::pausetime, G->time + G->cu_A_SHITLOAD);
		// other.think = other.cu_th_stand;
		G->other.set (&qfields::think, E (G->other)->cu_th_stand);
		// if (self.angles_y)
		if (E (G->self)->angles.y != 0.0f)
		{
			// other.ideal_yaw = self.angles_y;
			G->other.set (&qfields::ideal_yaw, E (G->self)->angles.y);
		}
		// return;
		return;
	}
	// if (other.classname == "monster_ogre")
	if (QCPP_SEQ (E (G->other)->classname, qstr::monster_ogre))
	{
		// sound (other, cu_CHAN_VOICE, "ogre/ogdrag.wav", 1, cu_ATTN_IDLE);// play chainsaw drag sound
		qc::sound (G->other, G->VR_ATT_DAGGER_, qstr::ogre_ogdrag_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// if (self.wait)
	if (E (G->self)->wait != 0.0f)
	{
		// other.pausetime = time + self.wait;
		G->other.set (&qfields::pausetime, G->time + E (G->self)->wait);
		// other.think = other.cu_th_stand;
		G->other.set (&qfields::think, E (G->other)->cu_th_stand);
		// if (self.angles_y)
		if (E (G->self)->angles.y != 0.0f)
		{
			// other.ideal_yaw = self.angles_y;
			G->other.set (&qfields::ideal_yaw, E (G->self)->angles.y);
		}
		// return;
		return;
	}
	// other.ideal_yaw = vectoyaw(other.goalentity.origin - other.origin);
	bi::vectoyaw (E (E (G->other)->goalentity)->origin - E (G->other)->origin);
	G->other.set (&qfields::ideal_yaw, F (OFS_RETURN));
	// }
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
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		return;
	}
	// if (self.targetname == cu_string_null)
	if (QCPP_SEQ (self->targetname, G->cu_string_null))
	{
		// cu_dprint3("path_corner with no targetname at ", vtos(self.origin), "\n");
		qc::cu_dprint3 (qstr::path_corner_with_no_targetname_at, game::Str (QI (bi::vtos (self->origin).bits ())), qstr::nl);
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if (!self.wait)
	if (!QI (self->wait))
	{
		// if (self.pausetime)
		if (self->pausetime != 0.0f)
		{
			// self.wait = self.pausetime;
			self.set (&qfields::wait, self->pausetime);
		}
		// self.solid = cu_SOLID_TRIGGER;
	}
	self.set (&qfields::solid, G->TRUE_);
	// self.touch = cu_path_corner_touch;
	self.set (&qfields::touch, G->cu_path_corner_touch);
	// setsize (self, '-8 -8 -8', '8 8 8');
	bi::setsize (self, glm::vec3 (-8.0f, -8.0f, -8.0f), glm::vec3 (8.0f, 8.0f, 8.0f));
	// }
}

// copper/cu_ai.qc:897
void cu_victim_path_expand (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_victim_path_expand);
	glm::vec3 v0;
	// self.cu_cnt += 1;
	self.set (&qfields::cu_cnt, self->cu_cnt + 1.0f);
	// if (self.cu_cnt > 4)
	if (self->cu_cnt > 4.0f)
	{
		// setsize(self, self.mins - '512 512 0', self.maxs + '512 512 0');
		bi::setsize (self, self->mins - glm::vec3 (512.0f, 512.0f, 0.0f), self->maxs + glm::vec3 (512.0f, 512.0f, 0.0f));
		// self.think = cu_SUB_Remove;
		self.set (&qfields::think, G->cu_SUB_Remove);
		// self.nextthink = time + 0.2;
		self.set (&qfields::nextthink, G->time + 0.200000003f);
		// force_retouch = 2;
		G->force_retouch = 2.0f;
		// return;
		return;
	}
	// setsize(self, self.mins - '64 64 0' * self.cu_cnt, self.maxs + '64 64 0' * self.cu_cnt);
	v0 = self->mins - (glm::vec3 (64.0f, 64.0f, 0.0f) * self->cu_cnt);
	bi::setsize (self, v0, self->maxs + (glm::vec3 (64.0f, 64.0f, 0.0f) * self->cu_cnt));
	// self.nextthink = time + 2 * (5-self.cu_cnt);
	self.set (&qfields::nextthink, G->time + (2.0f * (5.0f - self->cu_cnt)));
	// }
}

// copper/cu_ai.qc:920
void cu_ai_approach_victim (Ent cu_vic)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_approach_victim);
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	int cu_targ, t0;
	// if (cu_vic.enemy && cu_vic.enemy.classname == "victim_path")
	t0 = E (cu_vic)->enemy.ofs ();
	if (t0)
	{
		t1 = QI (QCPP_SEQ (E (E (cu_vic)->enemy)->classname, qstr::victim_path));
	}
	if (QF (t0) && QF (t1))
	{
		// cu_targ = cu_vic.enemy;
		cu_targ = E (cu_vic)->enemy.ofs ();
		// else
		// cu_targ = spawn();
	}
	else
	{
		cu_targ = bi::spawn ().ofs ();
		// cu_targ.classname = "victim_path";
		Ent (cu_targ).set (&qfields::classname, qstr::victim_path);
		// cu_targ.solid = cu_SOLID_TRIGGER;
		Ent (cu_targ).set (&qfields::solid, G->TRUE_);
		// setorigin(cu_targ, self.goalentity.origin);
		bi::setorigin (Ent (cu_targ), E (E (G->self)->goalentity)->origin);
		// setsize (cu_targ, '-64 -64 -512', '64 64 1024');
		bi::setsize (Ent (cu_targ), glm::vec3 (-64.0f, -64.0f, -512.0f), glm::vec3 (64.0f, 64.0f, 1024.0f));
		// cu_targ.touch = cu_path_corner_touch;
		Ent (cu_targ).set (&qfields::touch, G->cu_path_corner_touch);
		// cu_targ.think = cu_victim_path_expand;
		Ent (cu_targ).set (&qfields::think, G->cu_victim_path_expand);
		// cu_targ.nextthink = time + 5;
		Ent (cu_targ).set (&qfields::nextthink, G->time + 5.0f);
		// cu_targ.cu_lifetime_finished = time + 10;
		Ent (cu_targ).set (&qfields::cu_lifetime_finished, G->time + 10.0f);
		// cu_vic.enemy = cu_targ;
		cu_vic.set (&qfields::enemy, Ent (cu_targ));
		// self.goalentity = cu_targ;
	}
	game::self ().set (&qfields::goalentity, Ent (cu_targ));
	// self.cu_th_walk ();
	QCALLD (E (G->self)->cu_th_walk);
	// }
}

// copper/cu_ai.qc:954
float cu_ai_check_liquid ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_check_liquid);
	float cu_wl, cu_wt;
	int t3 = I (87872); // (read before written on a path: the VM's slot)
	int t2;
	glm::vec3 cu_wtt;
	// if (self.cu_type == "boss" || self.classname == "monster_rotfish")
	t2 = QI (QCPP_SEQ (E (G->self)->cu_type, qstr::boss));
	if (!t2)
	{
		t3 = QI (QCPP_SEQ (E (G->self)->classname, qstr::monster_rotfish));
	}
	if (QF (t2) || QF (t3))
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// cu_wtt = cu_WaterTest();
	cu_wtt = qc::cu_WaterTest (game::self ());
	// cu_wl = cu_wtt_x;
	cu_wl = cu_wtt.x;
	// cu_wt = cu_wtt_y;
	cu_wt = cu_wtt.y;
	// if (cu_wl < 3)
	if (cu_wl < 3.0f)
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if (!cu_wl)
	if (!QI (cu_wl))
	{
		// self.cu_customflags = cu_not(self.cu_customflags, cu_CFL_LIQUID_IMMUNE);
		F (OFS_RETURN) = qc::cu_not (E (G->self)->cu_customflags, G->FL_ONGROUND_);
		game::self ().set (&qfields::cu_customflags, F (OFS_RETURN));
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if (self.cu_customflags & cu_CFL_LIQUID_IMMUNE)
	if ((float)((int)E (G->self)->cu_customflags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if (cu_wt == cu_CONTENT_LAVA)
	if (cu_wt == G->CONTENT_LAVA_)
	{
		// cu_T_Damage(self, world, world, cu_wl * 10, cu_DMGTYPE_LAVA);
		qc::cu_T_Damage (G->self, G->world, G->world, cu_wl * 10.0f, G->QVR_VRBITS0_MAINHAND_RELOADING_);
		// else if (cu_wt == cu_CONTENT_SLIME)
	}
	else if (cu_wt == G->CONTENT_SLIME_)
	{
		// cu_T_Damage(self, world, world, cu_wl * 5, cu_DMGTYPE_SLIME);
		qc::cu_T_Damage (G->self, G->world, G->world, cu_wl * 5.0f, G->FL_ONGROUND_);
	}
	// return self.health > 0;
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
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// self.ideal_yaw = cu_enemy_yaw();
	self.set (&qfields::ideal_yaw, qc::cu_enemy_yaw (self));
	// ChangeYaw ();
	bi::ChangeYaw ();
	// }
}

// copper/cu_ai.qc:1024
void cu_ai_floatmove_start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_floatmove_start);
	// if ((self.flags & (cu_FL_FLY|cu_FL_SWIM)) == 0)
	if ((float)((int)self->flags & (int)3.0f) == 0.0f)
	{
		// return;
		return;
	}
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.movetype = cu_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// self.flags = cu_not(self.flags, cu_FL_ONGROUND);
	self.set (&qfields::flags, qc::cu_not (self->flags, G->FL_ONGROUND_));
	// }
}

// copper/cu_ai.qc:1035
float cu_ai_floatmove_ceiltrace (Ent self, glm::vec3 cu_mask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_floatmove_ceiltrace);
	glm::vec3 cu_start, cu_end, v0;
	// cu_start = self.origin + cu_vec_scale(self.maxs, cu_mask);
	v0 = self->origin;
	cu_start = v0 + qc::cu_vec_scale (self->maxs, cu_mask);
	// cu_end = self.origin + cu_vec_scale(cu_VEC_HULL_MAX, cu_mask);
	v0 = self->origin;
	cu_end = v0 + qc::cu_vec_scale (G->VEC_HULL_MAX_, cu_mask);
	// traceline(cu_start, cu_end, cu_FALSE, self);
	bi::traceline (cu_start, cu_end, G->cVR_OffHand, self);
	// if (trace_fraction < 1.0 || trace_startsolid || trace_allsolid)
	if (((G->trace_fraction < 1.0f) || G->trace_startsolid) || G->trace_allsolid)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_ai.qc:1047
float cu_ai_floatmove_ceilcheck (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_floatmove_ceilcheck);
	float t0;
	// if (!cu_ai_floatmove_ceiltrace('0 0 1')) return cu_FALSE;
	t0 = qc::cu_ai_floatmove_ceiltrace (self, glm::vec3 (0.0f, 0.0f, 1.0f));
	if (!QI (t0))
	{
		return 0.0f;
	}
	// if (!cu_ai_floatmove_ceiltrace('1 1 1')) return cu_FALSE;
	t0 = qc::cu_ai_floatmove_ceiltrace (self, glm::vec3 (1.0f, 1.0f, 1.0f));
	if (!QI (t0))
	{
		return 0.0f;
	}
	// if (!cu_ai_floatmove_ceiltrace('-1 1 1')) return cu_FALSE;
	t0 = qc::cu_ai_floatmove_ceiltrace (self, glm::vec3 (-1.0f, 1.0f, 1.0f));
	if (!QI (t0))
	{
		return 0.0f;
	}
	// if (!cu_ai_floatmove_ceiltrace('1 -1 1')) return cu_FALSE;
	t0 = qc::cu_ai_floatmove_ceiltrace (self, glm::vec3 (1.0f, -1.0f, 1.0f));
	if (!QI (t0))
	{
		return 0.0f;
	}
	// if (!cu_ai_floatmove_ceiltrace('-1 -1 1')) return cu_FALSE;
	t0 = qc::cu_ai_floatmove_ceiltrace (self, glm::vec3 (-1.0f, -1.0f, 1.0f));
	if (!QI (t0))
	{
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_ai.qc:1057
float cu_ai_fishmovecheck (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_fishmovecheck);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_opc;
	bool t0;
	// cu_opc = pointcontents(self.oldorigin);
	cu_opc = bi::pointcontents (self->oldorigin);
	// if ( pointcontents(self.origin) != cu_opc ||
	t0 = bi::pointcontents (self->origin) != cu_opc;
	if (!t0)
	{
		// pointcontents(self.origin + '0 0 16') != cu_opc ||
		t1 = bi::pointcontents (self->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) != cu_opc;
	}
	t0 = t0 || t1;
	if (!t0)
	{
		// !cu_ai_floatmove_ceilcheck()) // goddamn fish noclipping through ceilings
		t1 = !qc::cu_ai_floatmove_ceilcheck (self);
	}
	if (t0 || t1)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_ai.qc:1070
float cu_ai_floatmove_vertical_nav (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_floatmove_vertical_nav);
	float cu_bl_high = F (77326); // (read before written on a path: the VM's slot)
	float cu_bl_low = F (77327); // (read before written on a path: the VM's slot)
	float t1;
	glm::vec3 cu_dir, cu_org;
	// if (!(self.flags & cu_FL_FLY))
	if (!QI ((float)((int)self->flags & (int)G->TRUE_)))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_dir_z = self.enemy.origin_z + self.height - self.origin_z;
	t1 = E (self->enemy)->origin.z + self->height;
	cu_dir.z = t1 - self->origin.z;
	// if (fabs(cu_dir_z) > self.size_z) return cu_FALSE; // we're still approaching vertically
	if (qbi::fabs (cu_dir.z) > self->size.z)
	{
		return 0.0f;
	}
	// makevectors('0 1 0' * self.ideal_yaw);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * self->ideal_yaw);
	// cu_dir = v_forward * 80;
	cu_dir = G->v_forward * 80.0f;
	// cu_org = self.origin + '0 0 1' * self.mins_z;
	cu_org = self->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->mins.z);
	// traceline(cu_org, cu_org + cu_dir, cu_FALSE, self);
	bi::traceline (cu_org, cu_org + cu_dir, G->cVR_OffHand, self);
	// if (trace_ent == self.enemy) return cu_FALSE;
	if (G->trace_ent == self->enemy)
	{
		return 0.0f;
	}
	// if (trace_fraction < 1.0) cu_bl_low = cu_TRUE;
	if (G->trace_fraction < 1.0f)
	{
		cu_bl_low = G->TRUE_;
	}
	// cu_org = self.origin + '0 0 1' * self.maxs_z;
	cu_org = self->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->maxs.z);
	// traceline(cu_org, cu_org + cu_dir, cu_FALSE, self);
	bi::traceline (cu_org, cu_org + cu_dir, G->cVR_OffHand, self);
	// if (trace_ent == self.enemy) return cu_FALSE;
	if (G->trace_ent == self->enemy)
	{
		return 0.0f;
	}
	// if (trace_fraction < 1.0) cu_bl_high = cu_TRUE;
	if (G->trace_fraction < 1.0f)
	{
		cu_bl_high = G->TRUE_;
	}
	// if (cu_bl_low == cu_bl_high) // either free to move, or totally blocked
	if (cu_bl_low == cu_bl_high)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_bl_low)
	if (cu_bl_low != 0.0f)
	{
		// self.height += 16;
		self.set (&qfields::height, self->height + 16.0f);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// else if (cu_bl_high)
	if (cu_bl_high != 0.0f)
	{
		// self.height -= 16;
		self.set (&qfields::height, self->height - 16.0f);
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_ai.qc:1106
void cu_ai_floatmove_finish (Ent self, float cu_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_floatmove_finish);
	float cu_interv, cu_delta, cu_amt, cu_engine_rise_to, cu_engine_sink_to, cu_desired_h, t2;
	int t3;
	glm::vec3 cu_move, cu_dst, v0;
	// if ((self.flags & (cu_FL_FLY|cu_FL_SWIM)) == 0)
	if ((float)((int)self->flags & (int)3.0f) == 0.0f)
	{
		// return;
		return;
	}
	// self.movetype = cu_MOVETYPE_FLY;
	self.set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// cu_move = self.origin - self.oldorigin;
	cu_move = self->origin - self->oldorigin;
	// if (pointcontents(self.origin) == cu_CONTENT_SOLID)
	if (bi::pointcontents (self->origin) == G->CONTENT_SOLID_)
	{
		// setorigin(self, self.oldorigin);
		bi::setorigin (self, self->oldorigin);
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// return;
		return;
	}
	// if (vlen(cu_move) > cu_dist + 16)
	if (qbi::vlen (cu_move) > (cu_dist + 16.0f))
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// return;
		return;
	}
	// cu_interv = cu_max(0.01, self.nextthink - time);
	cu_interv = qc::cu_max (0.00999999978f, self->nextthink - G->time);
	// if (self.goalentity.classname == "path_corner")
	if (QCPP_SEQ (E (self->goalentity)->classname, qstr::path_corner))
	{
		// cu_dst = self.goalentity.origin - self.origin;
		cu_dst = E (self->goalentity)->origin - self->origin;
		// if (fabs(cu_dst_z) > 16)
		t2 = qbi::fabs (cu_dst.z) > 16.0f;
		if (QI (t2))
		{
			// cu_delta = vlen(cu_move);
			cu_delta = qbi::vlen (cu_move);
			// cu_amt = cu_delta / vlen(cu_dst);
			cu_amt = cu_delta / qbi::vlen (cu_dst);
			// cu_move_z = cu_amt * (cu_dst_z);
			cu_move.z = cu_amt * cu_dst.z;
		}
		// else if (self.goalentity == self.enemy)
	}
	else if (self->goalentity == self->enemy)
	{
		// if (!cu_ai_floatmove_vertical_nav())
		t2 = qc::cu_ai_floatmove_vertical_nav (self);
		if (!QI (t2))
		{
			// if (self.height > self.cu_jump_flag)
			if (self->height > self->cu_jump_flag)
			{
				// self.height -= cu_min(4, self.height - self.cu_jump_flag);
				F (OFS_RETURN) = qc::cu_min (4.0f, self->height - self->cu_jump_flag);
				self.set (&qfields::height, self->height - F (OFS_RETURN));
				// else
				// self.height += cu_min(4, self.cu_jump_flag - self.height);
			}
			else
			{
				F (OFS_RETURN) = qc::cu_min (4.0f, self->cu_jump_flag - self->height);
				self.set (&qfields::height, self->height + F (OFS_RETURN));
				// float cu_engine_rise_to = self.enemy.origin_z + 30;
			}
		}
		cu_engine_rise_to = E (self->enemy)->origin.z + 30.0f;
		// float cu_engine_sink_to = self.enemy.origin_z + 40;
		cu_engine_sink_to = E (self->enemy)->origin.z + 40.0f;
		// float cu_desired_h = self.enemy.origin_z + self.height;
		t3 = QI (self->height);
		cu_desired_h = E (self->enemy)->origin.z + QF (t3);
		// if (self.height < 40 && self.origin_z < cu_engine_sink_to && self.origin_z > cu_desired_h)
		t2 = self->height < 40.0f;
		if (QI (t2))
		{
			t3 = QI (self->origin.z < cu_engine_sink_to);
		}
		t2 = t2 && QF (t3);
		if (QI (t2))
		{
			t3 = QI (self->origin.z > cu_desired_h);
		}
		if (t2 && QF (t3))
		{
			// cu_move_z = cu_max(-8, cu_desired_h - self.oldorigin_z);
			cu_move.z = qc::cu_max (-8.0f, cu_desired_h - self->oldorigin.z);
			// else if (self.height > 30 && self.origin_z > cu_engine_rise_to && self.origin_z < cu_desired_h)
		}
		else
		{
			t2 = self->height > 30.0f;
			if (QI (t2))
			{
				t3 = QI (self->origin.z > cu_engine_rise_to);
			}
			t2 = t2 && QF (t3);
			if (QI (t2))
			{
				t3 = QI (self->origin.z < cu_desired_h);
			}
			if (t2 && QF (t3))
			{
				// cu_move_z = cu_min(8, cu_desired_h - self.oldorigin_z);
				cu_move.z = qc::cu_min (8.0f, cu_desired_h - self->oldorigin.z);
			}
			// if (self.flags & cu_FL_SWIM)
		}
	}
	if ((float)((int)self->flags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (!cu_ai_fishmovecheck())
		t2 = qc::cu_ai_fishmovecheck (self);
		if (!QI (t2))
		{
			// cu_move_z = -1;
			cu_move.z = -1.0f;
		}
		// setorigin(self, self.oldorigin);
	}
	bi::setorigin (self, self->oldorigin);
	// self.velocity = cu_move / cu_interv;
	v0 = cu_move * (1.0f / cu_interv);
	self.set (&qfields::velocity, v0);
	// }
}

// copper/cu_ai.qc:1201
void cu_movetogoalplus (Ent self, float cu_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_movetogoalplus);
	// cu_ai_floatmove_start();
	qc::cu_ai_floatmove_start (self);
	// movetogoal(cu_dist);
	bi::movetogoal (cu_dist);
	// cu_ai_floatmove_finish(cu_dist);
	qc::cu_ai_floatmove_finish (self, cu_dist);
	// }
}

// copper/cu_ai.qc:1208
float cu_walkmoveplus (Ent self, float cu_yaw, float cu_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_walkmoveplus);
	float cu_result;
	glm::vec3 cu_oldorg;
	// cu_ai_floatmove_start();
	qc::cu_ai_floatmove_start (self);
	// cu_oldorg = self.origin;
	cu_oldorg = self->origin;
	// cu_result = walkmove(cu_yaw, cu_dist);
	cu_result = bi::walkmove (cu_yaw, cu_dist);
	// if (cu_oldorg == self.origin || !cu_result)
	if (qveq (cu_oldorg, self->origin) || (!cu_result))
	{
		// cu_ai_floatmove_finish(0);
		qc::cu_ai_floatmove_finish (self, 0.0f);
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_ai_floatmove_finish(cu_dist);
	qc::cu_ai_floatmove_finish (self, cu_dist);
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_ai.qc:1231
float cu_walkmove_jitter (Ent self, float cu_yaw, float cu_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_walkmove_jitter);
	float cu_yd;
	bool t0;
	// if (cu_walkmoveplus(cu_yaw, cu_dist)) return cu_TRUE;
	t0 = qc::cu_walkmoveplus (self, cu_yaw, cu_dist) != 0.0f;
	if (t0)
	{
		return G->TRUE_;
	}
	// if (random() < 0.5) cu_yd = -15;
	t0 = qbi::random () < 0.5f;
	if (t0)
	{
		cu_yd = -15.0f;
		// else cu_yd = 15;
	}
	else
	{
		cu_yd = 15.0f;
		// if (cu_walkmoveplus(cu_yaw + cu_yd, cu_dist)) return cu_TRUE;
	}
	t0 = qc::cu_walkmoveplus (self, cu_yaw + cu_yd, cu_dist) != 0.0f;
	if (t0)
	{
		return G->TRUE_;
	}
	// if (cu_walkmoveplus(cu_yaw - cu_yd, cu_dist)) return cu_TRUE;
	t0 = qc::cu_walkmoveplus (self, cu_yaw - cu_yd, cu_dist) != 0.0f;
	if (t0)
	{
		return G->TRUE_;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_ai.qc:1257
void cu_ai_rush (float cu_d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_rush);
	float t0, t1;
	// if (!cu_ai_check_liquid()) return;
	t0 = qc::cu_ai_check_liquid ();
	if (!QI (t0))
	{
		return;
	}
	// cu_ai_face();
	qc::cu_ai_face (game::self ());
	// if ( !cu_walkmove_jitter(self.ideal_yaw, cu_d) )
	t0 = qc::cu_walkmove_jitter (game::self (), E (G->self)->ideal_yaw, cu_d);
	if (!QI (t0))
	{
		// if ( !cu_walkmove_jitter(self.ideal_yaw, cu_d * 0.5) )
		t0 = qc::cu_walkmove_jitter (game::self (), E (G->self)->ideal_yaw, cu_d * 0.5f);
		if (!QI (t0))
		{
			// if (!cu_walkmove_jitter(self.ideal_yaw, 1))
			t0 = qc::cu_walkmove_jitter (game::self (), E (G->self)->ideal_yaw, 1.0f);
			if (!QI (t0))
			{
				// if (self.oldorigin == self.origin && cu_d > 0)
				t1 = cu_d > 0.0f;
				if (qveq (E (G->self)->oldorigin, E (G->self)->origin) && t1)
				{
					// if (cu_range(self.enemy) != cu_RANGE_MELEE || !cu_visible(self.enemy))
					F (OFS_RETURN) = qc::cu_range (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
					if (F (OFS_RETURN) != G->cVR_OffHand ||
					    !qc::cu_visible (game::self (), Ent (QI (E (G->self)->enemy.bits ()))))
					{
						// self.think = self.cu_th_run;
						game::self ().set (&qfields::think, E (G->self)->cu_th_run);
						// cu_ai_attack_finished(0.4); // take a half second to get around the obstacle
						qc::cu_ai_attack_finished (game::self (), 0.400000006f);
						// return;
						return;
					}
					// self.oldorigin = self.origin;
				}
			}
		}
	}
	game::self ().set (&qfields::oldorigin, E (G->self)->origin);
	// }
}

// copper/cu_ai.qc:1296
float cu_ai_charge (float cu_d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_charge);
	float t0;
	// if (!cu_ai_check_liquid()) return cu_FALSE;
	t0 = qc::cu_ai_check_liquid ();
	if (!QI (t0))
	{
		return 0.0f;
	}
	// cu_ai_face();
	qc::cu_ai_face (game::self ());
	// if ( !cu_walkmove_jitter(self.ideal_yaw, cu_d) )
	t0 = qc::cu_walkmove_jitter (game::self (), E (G->self)->ideal_yaw, cu_d);
	if (!QI (t0))
	{
		// if ( !cu_walkmove_jitter(self.ideal_yaw, cu_d * 0.5) )
		t0 = qc::cu_walkmove_jitter (game::self (), E (G->self)->ideal_yaw, cu_d * 0.5f);
		if (!QI (t0))
		{
			// if (cu_walkmove_jitter(self.ideal_yaw, 1))
			t0 = qc::cu_walkmove_jitter (game::self (), E (G->self)->ideal_yaw, 1.0f) != 0.0f;
			if (!QI (t0))
			{
				return 0.0f;
			}
			// return cu_TRUE;
			return G->TRUE_;
		}
		// return cu_TRUE;
		return G->TRUE_;
	}
	// return cu_TRUE;
	return G->TRUE_;
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_ai.qc:1325
void cu_ai_charge_side ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_charge_side);
	float cu_heading, t0;
	glm::vec3 cu_dtemp;
	// if (!cu_ai_check_liquid()) return;
	t0 = qc::cu_ai_check_liquid ();
	if (!QI (t0))
	{
		return;
	}
	// self.ideal_yaw = cu_enemy_yaw();
	F (OFS_RETURN) = qc::cu_enemy_yaw (game::self ());
	game::self ().set (&qfields::ideal_yaw, F (OFS_RETURN));
	// ChangeYaw ();
	bi::ChangeYaw ();
	// makevectors (self.angles);
	bi::makevectors (E (G->self)->angles);
	// cu_dtemp = self.enemy.origin - 30*v_right;
	cu_dtemp = E (E (G->self)->enemy)->origin - (30.0f * G->v_right);
	// cu_heading = vectoyaw(cu_dtemp - self.origin);
	cu_heading = bi::vectoyaw (cu_dtemp - E (G->self)->origin);
	// cu_walkmove_jitter(cu_heading, 20);
	qc::cu_walkmove_jitter (game::self (), cu_heading, 20.0f);
	// }
}

// copper/cu_ai.qc:1351
void cu_ai_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_melee);
	float cu_ldmg;
	int t0;
	// if (!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;  // removed before stroke
		return;
	}
	// if (vlen(self.enemy.origin - self.origin) <= 60 || cu_EntitiesTouching(self, self.enemy))
	t0 = QI (qbi::vlen (E (E (G->self)->enemy)->origin - E (G->self)->origin) <= 60.0f);
	if (!t0)
	{
		F (OFS_RETURN) = qc::cu_EntitiesTouching (G->self, Ent (QI (E (G->self)->enemy.bits ())));
	}
	if (QF (t0) || F (OFS_RETURN))
	{
		// cu_ldmg = 3 + random() * 2; //(random() + random() + random()) * 3;
		t0 = QI (qbi::random () * 2.0f);
		cu_ldmg = 3.0f + QF (t0);
		// cu_T_Damage(self.enemy, self, self, cu_ldmg, cu_DMGTYPE_MELEE);
		qc::cu_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, cu_ldmg, G->FL_CLIENT_);
	}
	// }
}

// copper/cu_ai.qc:1366
void cu_ai_melee_side ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_melee_side);
	float cu_ldmg;
	int t0;
	// if (!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;  // removed before stroke
		return;
	}
	// cu_ai_charge_side();
	qc::cu_ai_charge_side ();
	// if (vlen(self.enemy.origin - self.origin) > 60)
	t0 = QI (qbi::vlen (E (E (G->self)->enemy)->origin - E (G->self)->origin) > 60.0f);
	if (t0)
	{
		// return;
		return;
	}
	// if (!cu_CanDamage (self.enemy, self.origin))
	t0 = QI (qc::cu_CanDamage (game::self (), Ent (QI (E (G->self)->enemy.bits ())), E (G->self)->origin));
	if (!t0)
	{
		// return;
		return;
	}
	// cu_ldmg = (random() + random() + random()) * 3;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	cu_ldmg = QF (t0) * 3.0f;
	// cu_T_Damage(self.enemy, self, self, cu_ldmg, cu_DMGTYPE_MELEE);
	qc::cu_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, cu_ldmg, G->FL_CLIENT_);
	// }
}

// copper/cu_ai.qc:1392
void cu_ai_forward (Ent self, float cu_dist)
{
	const FnFrame frame (fnum::cu_ai_forward);
	// cu_walkmove_jitter (self.angles_y, cu_dist);
	qc::cu_walkmove_jitter (self, self->angles.y, cu_dist);
	// }
}

// copper/cu_ai.qc:1397
void cu_ai_back (Ent self, float cu_dist)
{
	const FnFrame frame (fnum::cu_ai_back);
	// cu_walkmove_jitter ( (self.angles_y+180), cu_dist);
	qc::cu_walkmove_jitter (self, self->angles.y + 180.0f, cu_dist);
	// }
}

// copper/cu_ai.qc:1410
void cu_ai_pain (Ent self, float cu_dist)
{
	const FnFrame frame (fnum::cu_ai_pain);
	// cu_ai_back (cu_dist);
	qc::cu_ai_back (self, cu_dist);
	// }
}

// copper/cu_ai.qc:1422
void cu_ai_painforward (Ent self, float cu_dist)
{
	const FnFrame frame (fnum::cu_ai_painforward);
	// cu_ai_forward (cu_dist);
	qc::cu_ai_forward (self, cu_dist);
	// }
}

// copper/cu_ai.qc:1435
void cu_ai_walk (float cu_dist)
{
	QVR_TRACY_SCOPE (tracyZone, "game: cu_ai_walk");
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_walk);
	float t0;
	// if (!cu_ai_check_liquid()) return;
	t0 = qc::cu_ai_check_liquid ();
	if (!QI (t0))
	{
		return;
	}
	// if (cu_FindTarget ())
	t0 = qc::cu_FindTarget () != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// cu_movetogoalplus(cu_dist); // wraps movetogoal
	qc::cu_movetogoalplus (game::self (), cu_dist);
	// }
}

// copper/cu_ai.qc:1455
void cu_ai_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_stand);
	float t0;
	// if (!cu_ai_check_liquid()) return;
	t0 = qc::cu_ai_check_liquid ();
	if (!QI (t0))
	{
		return;
	}
	// if (self.flags & (cu_FL_FLY|cu_FL_SWIM))
	if ((float)((int)E (G->self)->flags & (int)3.0f) != 0.0f)
	{
		// self.velocity = '0 0 0';
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// if (cu_FindTarget ())
	t0 = qc::cu_FindTarget () != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if (time > self.pausetime && self.goalentity)
	if ((G->time > E (G->self)->pausetime) && E (G->self)->goalentity.bits ())
	{
		// self.cu_th_walk ();
		QCALLD (E (G->self)->cu_th_walk);
		// return;
		return;
	}
	// ChangeYaw();
	bi::ChangeYaw ();
	// }
}

// copper/cu_ai.qc:1481
void cu_ai_turn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_turn);
	bool t0;
	// if (cu_FindTarget ())
	t0 = qc::cu_FindTarget () != 0.0f;
	if (t0)
	{
		// return;
		return;
	}
	// ChangeYaw ();
	bi::ChangeYaw ();
	// }
}

// copper/cu_ai.qc:1500
void cu_ai_run_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_run_melee);
	int t0;
	// self.ideal_yaw = cu_enemy_yaw();
	F (OFS_RETURN) = qc::cu_enemy_yaw (game::self ());
	game::self ().set (&qfields::ideal_yaw, F (OFS_RETURN));
	// ChangeYaw ();
	bi::ChangeYaw ();
	// if (cu_FacingIdeal())
	t0 = QI (qc::cu_FacingIdeal (game::self ()) != 0.0f);
	if (t0)
	{
		// self.cu_th_melee ();
		QCALLD (E (G->self)->cu_th_melee);
		// self.cu_attack_state = cu_AS_STRAIGHT;
		game::self ().set (&qfields::cu_attack_state, G->TRUE_);
	}
	// }
}

// copper/cu_ai.qc:1520
void cu_ai_run_missile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_run_missile);
	int t0;
	// self.ideal_yaw = cu_enemy_yaw();
	F (OFS_RETURN) = qc::cu_enemy_yaw (game::self ());
	game::self ().set (&qfields::ideal_yaw, F (OFS_RETURN));
	// ChangeYaw ();
	bi::ChangeYaw ();
	// if (cu_FacingIdeal())
	t0 = QI (qc::cu_FacingIdeal (game::self ()) != 0.0f);
	if (t0)
	{
		// self.cu_th_missile ();
		QCALLD (E (G->self)->cu_th_missile);
		// self.cu_attack_state = cu_AS_STRAIGHT;
		game::self ().set (&qfields::cu_attack_state, G->TRUE_);
		// }
		return;
	}
	// self.cu_attack_finished = 0;
	game::self ().set (&qfields::cu_attack_finished, 0.0f);
	// }
}

// copper/cu_ai.qc:1549
void cu_ai_run_slide (Ent self, float cu_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_run_slide);
	float cu_ofs;
	int t0;
	// self.ideal_yaw = cu_enemy_yaw();
	self.set (&qfields::ideal_yaw, qc::cu_enemy_yaw (self));
	// ChangeYaw ();
	bi::ChangeYaw ();
	// if (self.cu_customflags & cu_CFL_LEFTY)
	if ((float)((int)self->cu_customflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_ofs = 90;
		cu_ofs = 90.0f;
		// else
		// cu_ofs = -90;
	}
	else
	{
		cu_ofs = -90.0f;
		// if (cu_walkmoveplus (self.ideal_yaw + cu_ofs, cu_dist))
	}
	t0 = QI (qc::cu_walkmoveplus (self, self->ideal_yaw + cu_ofs, cu_dist) != 0.0f);
	if (t0)
	{
		// return;
		return;
	}
	// self.cu_customflags = cu_xor(self.cu_customflags, cu_CFL_LEFTY);
	self.set (&qfields::cu_customflags, qc::cu_xor (self->cu_customflags, G->TRUE_));
	// cu_walkmoveplus (self.ideal_yaw - cu_ofs, cu_dist);
	qc::cu_walkmoveplus (self, self->ideal_yaw - cu_ofs, cu_dist);
	// }
}

// copper/cu_ai.qc:1577
void cu_ai_run (float cu_dist)
{
	QVR_TRACY_SCOPE (tracyZone, "game: cu_ai_run");
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ai_run);
	float t0;
	int t1 = I (87872); // (read before written on a path: the VM's slot)
	int cu_e;
	// if (!cu_ai_check_liquid()) return; // died in slime/lava already
	t0 = qc::cu_ai_check_liquid ();
	if (!QI (t0))
	{
		return;
	}
	// if (self.enemy.classname != "player" && self.cu_oldenemy.classname == "player")
	t0 = QCPP_SNE (E (E (G->self)->enemy)->classname, qstr::player);
	if (QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (E (G->self)->cu_oldenemy)->classname, qstr::player));
	}
	if (t0 && QF (t1))
	{
		// self.frags += 1;
		game::self ().set (&qfields::frags, E (G->self)->frags + 1.0f);
		// if (((self.cu_customflags & cu_CFL_MELEEONLY) && self.frags > 100) || self.frags > 150)
		t0 = (float)((int)E (G->self)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (E (G->self)->frags > 100.0f);
		}
		t0 = t0 && QF (t1);
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->frags > 150.0f);
		}
		if (t0 || QF (t1))
		{
			// self.frags = 0;
			game::self ().set (&qfields::frags, 0.0f);
			// self.enemy = self.cu_oldenemy;
			t1 = QCPP_ADDRESS (G->self, fld::enemy, 786730);
			QCPP_STOREP (t1, E (G->self)->cu_oldenemy);
			// cu_FoundTarget();
			qc::cu_FoundTarget ();
		}
		// if (!cu_alive(self.enemy))
	}
	t0 = qc::cu_alive (Ent (QI (E (G->self)->enemy.bits ())));
	if (!QI (t0))
	{
		// cu_e = self.enemy;
		cu_e = E (G->self)->enemy.ofs ();
		// self.enemy = world;
		game::self ().set (&qfields::enemy, G->world);
		// self.frags = 0;
		game::self ().set (&qfields::frags, 0.0f);
		// if (cu_alive(self.cu_oldenemy))
		t0 = qc::cu_alive (Ent (QI (E (G->self)->cu_oldenemy.bits ()))) != 0.0f;
		if (QI (t0))
		{
			// self.enemy = self.cu_oldenemy;
			game::self ().set (&qfields::enemy, E (G->self)->cu_oldenemy);
			// cu_HuntTarget();
			qc::cu_HuntTarget (game::self ());
			// else
			// if (cu_e.classname == "player")
		}
		else
		{
			if (QCPP_SEQ (E (cu_e)->classname, qstr::player))
			{
				// if (!coop || !(cu_ReprioritizeEnemy()))
				t0 = !G->coop;
				if (!QI (t0))
				{
					t1 = QI (!qc::cu_ReprioritizeEnemy (game::self ()));
				}
				if (!(t0 || QF (t1)))
				{
					return;
				}
				// cu_ai_approach_victim(cu_e);
				qc::cu_ai_approach_victim (Ent (cu_e));
				// return;
				return;
			}
			// self.goalentity = world;
			game::self ().set (&qfields::goalentity, G->world);
			// self.cu_th_stand ();
			QCALLD (E (G->self)->cu_th_stand);
			// return;
			return;
			// cu_enemy_vis = cu_visible(self.enemy);
		}
	}
	G->cu_enemy_vis = qc::cu_visible (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	// cu_enemy_range = cu_range(self.enemy);
	G->cu_enemy_range = qc::cu_range (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	// if (coop && self.cu_search_time < time)
	t0 = G->coop != 0.0f;
	if (QI (t0))
	{
		t0 = E (G->self)->cu_search_time < G->time;
	}
	if (G->coop && t0)
	{
		// cu_ReprioritizeEnemy();
		qc::cu_ReprioritizeEnemy (game::self ());
	}
	// if (cu_enemy_vis && !(self.enemy.cu_customflags & (cu_CFL_PLUNGE|cu_CFL_LIMBO)))
	t0 = G->cu_enemy_vis != 0.0f;
	if (QI (t0))
	{
		t0 = !(float)((int)E (E (G->self)->enemy)->cu_customflags & (int)2112.0f);
	}
	if (G->cu_enemy_vis && t0)
	{
		// if (self.cu_th_checkattack())
		t0 = QCALLDF (E (G->self)->cu_th_checkattack) != 0.0f;
		if (QI (t0))
		{
			// if (self.cu_attack_state == cu_AS_MISSILE)
			if (E (G->self)->cu_attack_state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
			{
				// cu_ai_run_missile ();
				qc::cu_ai_run_missile ();
				// return;
				return;
			}
			// else if (self.cu_attack_state == cu_AS_MELEE)
			if (E (G->self)->cu_attack_state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				// self.cu_attack_finished = 0;
				game::self ().set (&qfields::cu_attack_finished, 0.0f);
				// cu_ai_run_melee ();
				qc::cu_ai_run_melee ();
				// return;
				return;
			}
			// else if (self.cu_attack_state == cu_AS_SLIDING)
			if (E (G->self)->cu_attack_state == G->VR_ATT_DAGGER_)
			{
				// cu_ai_run_slide (cu_dist);
				qc::cu_ai_run_slide (game::self (), cu_dist);
			}
			// return;
			return;
		}
		// if (self.cu_attack_state == cu_AS_SLIDING)
	}
	if (E (G->self)->cu_attack_state == G->VR_ATT_DAGGER_)
	{
		// cu_ai_run_slide (cu_dist);
		qc::cu_ai_run_slide (game::self (), cu_dist);
		// return;
		return;
	}
	// cu_movetogoalplus(cu_dist); // wraps movetogoal()
	qc::cu_movetogoalplus (game::self (), cu_dist);
	// }
}

// copper/cu_ai.qc:1676
void cu_ai_nop (Ent self)
{
	const FnFrame frame (fnum::cu_ai_nop);
	// if (self.flags & (cu_FL_FLY | cu_FL_SWIM))
	if ((float)((int)self->flags & (int)3.0f) != 0.0f)
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_eyeline ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_eyeline (game::self (), Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void cu_range ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_range (game::self (), Ent (I (OFS_PARM0)));
}
void cu_visible ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_visible (game::self (), Ent (I (OFS_PARM0)));
}
void cu_infront ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_infront (game::self (), Ent (I (OFS_PARM0)));
}
void cu_z_overlap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_z_overlap (game::self (), Ent (I (OFS_PARM0)));
}
void cu_enemy_vispos ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_enemy_vispos (game::self ());
	QSETV (OFS_RETURN, r);
}
void cu_alive ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_alive (Ent (I (OFS_PARM0)));
}
void cu_enemy_yaw ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_enemy_yaw (game::self ());
}
void cu_FacingIdeal ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_FacingIdeal (game::self ());
}
void cu_enemy_aim_vertical ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_enemy_aim_vertical (game::self ());
	QSETV (OFS_RETURN, r);
}
void cu_LeadTarget ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_LeadTarget (game::self (), QV (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void cu_enemy_priority ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_enemy_priority (game::self (), Ent (I (OFS_PARM0)));
}
void cu_ReprioritizeEnemy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_ReprioritizeEnemy (game::self ());
}
void cu_CheckClearAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_CheckClearAttack (game::self ());
}
void cu_ai_attack_finished ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_attack_finished (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_ai_check_refire ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_check_refire (game::self (), game::Fn (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_nmspeed ()
{
	float* const qg = qcvm->globals;
	qc::cu_nmspeed (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_nmfast ()
{
	float* const qg = qcvm->globals;
	qc::cu_nmfast (game::self ());
	QCPP_DONEG ();
}
void cu_CheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_CheckAttack (game::self ());
}
void cu_HuntTarget ()
{
	float* const qg = qcvm->globals;
	qc::cu_HuntTarget (game::self ());
	QCPP_DONEG ();
}
void cu_SightSound ()
{
	float* const qg = qcvm->globals;
	qc::cu_SightSound (game::self ());
	QCPP_DONEG ();
}
void cu_FoundTarget ()
{
	float* const qg = qcvm->globals;
	qc::cu_FoundTarget ();
	QCPP_DONEG ();
}
void cu_FilterTarget ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_FilterTarget (game::self (), Ent (I (OFS_PARM0)));
}
void cu_FindTarget ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_FindTarget ();
}
void cu_ai_freeze_monster ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_freeze_monster (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_ai_unfreeze_monster ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_unfreeze_monster (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_path_corner_touch ()
{
	float* const qg = qcvm->globals;
	qc::cu_path_corner_touch ();
	QCPP_DONEG ();
}
void cu_path_corner ()
{
	float* const qg = qcvm->globals;
	qc::cu_path_corner (game::self ());
	QCPP_DONEG ();
}
void cu_victim_path_expand ()
{
	float* const qg = qcvm->globals;
	qc::cu_victim_path_expand (game::self ());
	QCPP_DONEG ();
}
void cu_ai_approach_victim ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_approach_victim (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void cu_ai_check_liquid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_ai_check_liquid ();
}
void cu_ai_face ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_face (game::self ());
	QCPP_DONEG ();
}
void cu_ai_floatmove_start ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_floatmove_start (game::self ());
	QCPP_DONEG ();
}
void cu_ai_floatmove_ceiltrace ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_ai_floatmove_ceiltrace (game::self (), QV (OFS_PARM0));
}
void cu_ai_floatmove_ceilcheck ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_ai_floatmove_ceilcheck (game::self ());
}
void cu_ai_fishmovecheck ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_ai_fishmovecheck (game::self ());
}
void cu_ai_floatmove_vertical_nav ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_ai_floatmove_vertical_nav (game::self ());
}
void cu_ai_floatmove_finish ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_floatmove_finish (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_movetogoalplus ()
{
	float* const qg = qcvm->globals;
	qc::cu_movetogoalplus (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_walkmoveplus ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_walkmoveplus (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void cu_walkmove_jitter ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_walkmove_jitter (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void cu_ai_rush ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_rush (F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_ai_charge ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_ai_charge (F (OFS_PARM0));
}
void cu_ai_charge_side ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_charge_side ();
	QCPP_DONEG ();
}
void cu_ai_melee ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_melee ();
	QCPP_DONEG ();
}
void cu_ai_melee_side ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_melee_side ();
	QCPP_DONEG ();
}
void cu_ai_forward ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_forward (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_ai_back ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_back (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_ai_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_pain (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_ai_painforward ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_painforward (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_ai_walk ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_walk (F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_ai_stand ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_stand ();
	QCPP_DONEG ();
}
void cu_ai_turn ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_turn ();
	QCPP_DONEG ();
}
void cu_ai_run_melee ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_run_melee ();
	QCPP_DONEG ();
}
void cu_ai_run_missile ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_run_missile ();
	QCPP_DONEG ();
}
void cu_ai_run_slide ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_run_slide (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_ai_run ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_run (F (OFS_PARM0));
	QCPP_DONEG ();
}
void cu_ai_nop ()
{
	float* const qg = qcvm->globals;
	qc::cu_ai_nop (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
