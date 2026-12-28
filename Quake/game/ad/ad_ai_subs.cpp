// ad_ai_subs.cpp -- the game code of QuakeC's ad/ad_ai_subs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_ai_subs.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr_radiuslist.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
constexpr int angles_z = 21;
constexpr int angles_x = 19;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_check_liquidblock = 10149;
constexpr int ad_visible = 10150;
constexpr int ad_visxray = 10151;
constexpr int ad_visang = 10152;
constexpr int ad_visblocked = 10153;
constexpr int ad_visblocked_wide = 10154;
constexpr int ad_infront = 10155;
constexpr int ad_range = 10156;
constexpr int ad_range_distance = 10157;
constexpr int ad_rangeattack_check = 10158;
constexpr int ad_targangle = 10159;
constexpr int ad_viewangle = 10160;
constexpr int ad_targzone = 10161;
constexpr int ad_HuntTarget = 10162;
constexpr int ad_FoundTarget = 10163;
constexpr int ad_FoundHuntTarget = 10164;
constexpr int ad_FindTarget = 10165;
constexpr int ad_ai_face = 10166;
constexpr int ad_ai_forward = 10167;
constexpr int ad_ai_faceforward = 10168;
constexpr int ad_ai_back = 10169;
constexpr int ad_ai_backface = 10170;
constexpr int ad_ai_pain = 10171;
constexpr int ad_ai_painforward = 10172;
constexpr int ad_ai_turn = 10173;
constexpr int ad_FacingIdeal = 10174;
constexpr int ad_ai_trackenemy = 10175;
constexpr int ad_ai_resetangles = 10176;
constexpr int ad_ai_charge = 10177;
constexpr int ad_ai_chargenoturn = 10178;
constexpr int ad_ai_charge_side = 10179;
constexpr int ad_ai_charge_front = 10180;
constexpr int ad_ai_run_melee = 10181;
constexpr int ad_ai_run_missile = 10182;
constexpr int ad_ai_run_jump = 10183;
constexpr int ad_ai_run_slide = 10184;
constexpr int ad_ai_run_sidestep = 10185;
constexpr int ad_ai_run_backward = 10186;
constexpr int ad_ai_foundbreakable = 10187;
constexpr int ad_ai_tracebreakable = 10188;
constexpr int ad_ai_immunebreakable = 10189;
constexpr int ad_ai_damagebreakable = 10190;
constexpr int ad_ai_jumpbreakable = 10191;
constexpr int ad_CheckBlockedBreakable = 10192;
constexpr int ad_ai_checkmelee = 10193;
constexpr int ad_ai_melee = 10194;
constexpr int ad_ai_meleesmash = 10195;
constexpr int ad_ai_melee_side = 10196;
constexpr int ad_ai_shockwave_think = 10197;
constexpr int ad_ai_shockwave = 10198;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm ent {67602}; // ") Ent ("
constexpr game::StrImm immune_nl {67607}; // ") Immune\n"
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm rp_space_eq_space_lp {67603}; // ") = ("
constexpr game::StrImm shockwave_breakable {67605}; // "[SHOCKWAVE] Breakable ("
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm spnflg {67606}; // ") spnflg ("
constexpr game::StrImm trace {67601}; // "Trace ("
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_ai_subs.qc:17
float ad_check_liquidblock (Ent self, glm::vec3 ad_org_source, glm::vec3 ad_org_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_liquidblock);
	if ((G->ad_liquid_alpha == 1.0f) || self->ad_liquidblock)
	{
		float ad_pc_source = bi::pointcontents (ad_org_source);
		float ad_pc_targ = bi::pointcontents (ad_org_targ);
		if (ad_pc_source != ad_pc_targ)
		{
			return 1.0f;
		}
		if (G->trace_inopen && G->trace_inwater)
		{
			return 1.0f;
		}
	}
	return 0.0f;
}

// ad/ad_ai_subs.qc:42
float ad_visible (Ent self, Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_visible);
	glm::vec3 ad_spot1 = self->origin + self->view_ofs;
	glm::vec3 v0 = E (ad_targ)->origin;
	glm::vec3 ad_spot2 = v0 + qc::VR_AD_ViewOfs (ad_targ);
	// see through other monsters
	bi::traceline (ad_spot1, ad_spot2, 1.0f, self);
	if (self->ad_debuglvl != 0.0f)
	{
		if (!G->ad_debugent1)
		{
			G->ad_debugent1 = qc::ad_spawn_devmarker (self->origin);
		}
		ad_spot1 = bi::vectoangles (self->origin - G->trace_endpos);
		bi::makevectors (ad_spot1);
		ad_spot2 = (G->trace_endpos + (G->v_up * -16.0f)) + (G->v_forward * 50.0f);
		bi::setorigin (G->ad_debugent1, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::setorigin (G->ad_debugent1, ad_spot2);
	}
	if (qc::ad_check_liquidblock (self, ad_spot1, ad_spot2) == 1.0f)
	{
		return 0.0f;
	}
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_ai_subs.qc:75
float ad_visxray (Ent self, Ent ad_targ, glm::vec3 ad_s_offset, glm::vec3 ad_t_offset, float ad_nomonsters)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_visxray);
	glm::vec3 ad_spot1;
	if (self->ad_bsporigin != 0.0f)
	{
		ad_spot1 = qc::ad_bmodel_origin (self) + ad_s_offset;
	}
	else
	{
		ad_spot1 = self->origin + ad_s_offset;
	}
	glm::vec3 ad_spot2 = E (ad_targ)->origin + ad_t_offset;
	// custom options
	bi::traceline (ad_spot1, ad_spot2, ad_nomonsters, self);
	if (qc::ad_check_liquidblock (self, ad_spot1, ad_spot2) == 1.0f)
	{
		return 0.0f;
	}
	if (ad_nomonsters != 0.0f)
	{
		if (G->trace_fraction == 1.0f)
		{
			return 1.0f;
		}
		return 0.0f;
	}
	if (G->trace_ent == ad_targ)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_ai_subs.qc:110
float ad_visang (Ent self, Ent ad_targ, glm::vec3 ad_s_offset, glm::vec3 ad_targang, float ad_nomonsters)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_visang);
	glm::vec3 ad_spot1;
	if (self->ad_bsporigin != 0.0f)
	{
		ad_spot1 = qc::ad_bmodel_origin (self) + ad_s_offset;
	}
	else
	{
		ad_spot1 = self->origin + ad_s_offset;
	}
	bi::makevectors (ad_targang);
	glm::vec3 ad_spot2 = ad_spot1 + (G->v_forward * 4096.0f);
	bi::traceline (ad_spot1, ad_spot2, ad_nomonsters, self);
	if (qc::ad_check_liquidblock (self, ad_spot1, ad_spot2) == 1.0f)
	{
		return 0.0f;
	}
	if (ad_nomonsters != 0.0f)
	{
		if (G->trace_fraction == 1.0f)
		{
			return 1.0f;
		}
		return 0.0f;
	}
	if (G->trace_ent == ad_targ)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_ai_subs.qc:146
float ad_visblocked (Ent self, Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_visblocked);
	glm::vec3 ad_spot1 = self->origin + self->view_ofs;
	glm::vec3 v0 = E (ad_targ)->origin;
	glm::vec3 ad_spot2 = v0 + qc::VR_AD_ViewOfs (ad_targ);
	// blocked by monsters
	bi::traceline (ad_spot1, ad_spot2, 0.0f, self);
	if (qc::ad_check_liquidblock (self, ad_spot1, ad_spot2) == 1.0f)
	{
		return 0.0f;
	}
	if (G->trace_ent == ad_targ)
	{
		return 0.0f;
	}
	return 1.0f;
}

// ad/ad_ai_subs.qc:169
float ad_visblocked_wide (Ent self, Ent ad_targ, glm::vec3 ad_s_ofset, glm::vec3 ad_t_ofset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_visblocked_wide);
	glm::vec3 ad_tr_line = glm::vec3 (0.0f, 0.0f, 0.0f);
	float ad_tr_rightmon = 0.0f;
	float ad_tr_leftmon = 0.0f;
	bi::makevectors (self->angles);
	glm::vec3 ad_spot1 = ((self->origin + (ad_s_ofset.x * G->v_forward)) + (ad_s_ofset.y * G->v_right)) +
	                     (ad_s_ofset.z * G->v_up);
	glm::vec3 ad_spot2 = E (ad_targ)->origin + ad_t_ofset;
	bi::traceline (ad_spot1, ad_spot2, 0.0f, self);
	if (G->trace_ent == ad_targ)
	{
		ad_tr_line.x = 1.0f;
	}
	if (qc::ad_check_liquidblock (self, ad_spot1, ad_spot2) == 1.0f)
	{
		ad_tr_line.x = 0.0f;
	}
	glm::vec3 ad_spot3 = ad_spot1 - (G->v_right * 16.0f);
	bi::traceline (ad_spot3, ad_spot2, 0.0f, self);
	if (G->trace_ent == ad_targ)
	{
		ad_tr_line.y = 1.0f;
	}
	else if (G->trace_ent != G->world)
	{
		ad_tr_leftmon = 1.0f;
	}
	if (self->ad_debuglvl != 0.0f)
	{
		if (!G->ad_debugent2)
		{
			G->ad_debugent2 = qc::ad_spawn_devmarker (self->origin);
		}
		bi::setorigin (G->ad_debugent2, G->trace_endpos);
	}
	ad_spot3 = ad_spot1 + (G->v_right * 16.0f);
	bi::traceline (ad_spot3, ad_spot2, 0.0f, self);
	if (G->trace_ent == ad_targ)
	{
		ad_tr_line.z = 1.0f;
	}
	else if (G->trace_ent != G->world)
	{
		ad_tr_rightmon = 1.0f;
	}
	if (self->ad_debuglvl != 0.0f)
	{
		if (!G->ad_debugent3)
		{
			G->ad_debugent3 = qc::ad_spawn_devmarker (self->origin);
		}
		bi::setorigin (G->ad_debugent3, G->trace_endpos);
	}
	float ad_tr_result = 1.0f;
	if (((ad_tr_line.x + ad_tr_line.y) + ad_tr_line.z) == 3.0f)
	{
		ad_tr_result = 0.0f;
	}
	else if (ad_tr_line.x != 0.0f)
	{
		if (ad_tr_leftmon || ad_tr_rightmon)
		{
			ad_tr_result = 1.0f;
		}
		else if (self->ad_classtype == qk::ad_CT_MONDCROSS)
		{
			if ((ad_tr_line.y == 0.0f) && (ad_tr_line.z == 1.0f))
			{
				ad_tr_result = 0.0f;
			}
		}
		else if ((ad_tr_line.y + ad_tr_line.z) == 1.0f)
		{
			ad_tr_result = 0.0f;
		}
	}
	if (self->ad_debuglvl != 0.0f)
	{
		game::dprint (qstr::trace,
		              ad_tr_line.x,
		              qstr::space,
		              ad_tr_line.y,
		              qstr::space,
		              ad_tr_line.z,
		              qstr::ent,
		              ad_tr_leftmon,
		              qstr::space,
		              ad_tr_rightmon,
		              qstr::rp_space_eq_space_lp,
		              ad_tr_result,
		              qstr::nl);
	}
	return ad_tr_result;
}

// ad/ad_ai_subs.qc:252
float ad_infront (Ent self, Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_infront);
	// sets v_forward, etc globals
	bi::makevectors (self->angles);
	glm::vec3 ad_vec = qbi::normalize (E (ad_targ)->origin - self->origin);
	float ad_dot = qdot (ad_vec, G->v_forward);
	if (ad_dot > 0.300000012f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_ai_subs.qc:270
float ad_range (Ent self, Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_range);
	glm::vec3 ad_spot1 = self->origin + self->view_ofs;
	glm::vec3 v0 = E (ad_targ)->origin;
	glm::vec3 ad_spot2 = v0 + qc::VR_AD_ViewOfs (ad_targ);
	float ad_r = qbi::vlen (ad_spot1 - ad_spot2);
	// <120 = MELEE
	if (ad_r < qk::ad_MON_RANGE_MELEE)
	{
		return qk::RANGE_MELEE;
	}
	// else if (ad_r < ad_MON_RANGE_NEAR) return ad_RANGE_NEAR;  // <500 = NEAR
	if (ad_r < 500.0f)
	{
		return qk::RANGE_NEAR;
	}
	// <1000 = MID
	if (ad_r < qk::ad_MON_RANGE_MID)
	{
		return qk::RANGE_MID;
	}
	// >1000 = FAR
	return qk::RANGE_FAR;
}

// ad/ad_ai_subs.qc:289
float ad_range_distance (Ent self, Ent ad_targ, float ad_flat2d)
{
	const FnFrame frame (fnum::ad_range_distance);
	glm::vec3 ad_spot1 = self->origin + self->view_ofs;
	glm::vec3 v0 = E (ad_targ)->origin;
	glm::vec3 ad_spot2 = v0 + qc::VR_AD_ViewOfs (ad_targ);
	if (ad_flat2d != 0.0f)
	{
		ad_spot2.z = 0.0f;
		ad_spot1.z = 0.0f;
	}
	float ad_r = qbi::vlen (ad_spot1 - ad_spot2);
	return ad_r;
}

// ad/ad_ai_subs.qc:307
float ad_rangeattack_check (Ent ad_source, Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rangeattack_check);
	glm::vec3 ad_spot1 = E (ad_source)->origin + E (ad_source)->view_ofs;
	glm::vec3 v0 = E (ad_targ)->origin;
	glm::vec3 ad_spot2 = v0 + qc::VR_AD_ViewOfs (ad_targ);
	float ad_r = qbi::vlen (ad_spot1 - ad_spot2);
	if (ad_r > qk::ad_MON_RANGE_MID)
	{
		return 0.0f;
	}
	if ((!(E (ad_source)->ad_th_melee)) && (ad_r < qk::ad_MON_RANGE_MELEE))
	{
		return 1.0f;
	}
	// trace hits monsters (infighting)
	bi::traceline (ad_spot1, ad_spot2, 0.0f, ad_source);
	// don't have a clear shot
	if (G->trace_ent != ad_targ)
	{
		return 0.0f;
	}
	if ((G->ad_liquid_alpha == 1.0f) || E (ad_source)->ad_liquidblock)
	{
		if (G->trace_inopen && G->trace_inwater)
		{
			return 0.0f;
		}
	}
	return 1.0f;
}

// ad/ad_ai_subs.qc:343
float ad_targangle (Ent ad_source, Ent ad_targ, float ad_offset, float ad_reverse)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_targangle);
	float ad_targ_dir;
	if (ad_reverse != 0.0f)
	{
		ad_targ_dir = bi::vectoyaw (E (ad_source)->origin - E (ad_targ)->origin);
	}
	else
	{
		ad_targ_dir = bi::vectoyaw (E (ad_targ)->origin - E (ad_source)->origin);
	}
	float ad_targ_ang = qc::ad_anglemod ((E (ad_source)->angles.y - ad_targ_dir) + ad_offset);
	return ad_targ_ang;
}

// ad/ad_ai_subs.qc:357
float ad_viewangle (glm::vec3 ad_source, glm::vec3 ad_targ, float ad_offset, float ad_reverse, float ad_dst_ang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_viewangle);
	float ad_targ_dir;
	if (ad_reverse != 0.0f)
	{
		ad_targ_dir = bi::vectoyaw (ad_source - ad_targ);
	}
	else
	{
		ad_targ_dir = bi::vectoyaw (ad_targ - ad_source);
	}
	float ad_targ_ang = qc::ad_anglemod ((ad_dst_ang - ad_targ_dir) + ad_offset);
	return ad_targ_ang;
}

// ad/ad_ai_subs.qc:374
float ad_targzone (Ent ad_source, Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_targzone);
	float ad_target_ang = qc::ad_targangle (ad_source, ad_targ, 45.0f, 1.0f);
	if (ad_target_ang > 270.0f)
	{
		return qk::ad_TARGET_RIGHT;
	}
	if (ad_target_ang > 180.0f)
	{
		return qk::ad_TARGET_FRONT;
	}
	if (ad_target_ang > 90.0f)
	{
		return qk::ad_TARGET_LEFT;
	}
	// else return ad_TARGET_BACK;
	return 0.0f;
}

// ad/ad_ai_subs.qc:393
void ad_HuntTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_HuntTarget);
	// Dead monsters don't hunt!
	if (self->health < 1.0f)
	{
		return;
	}
	// Save origin
	self.set (&qfields::oldorigin, self->origin);
	// Focus on enemy
	self.set (&qfields::goalentity, self->enemy);
	self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->origin));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, self->ad_th_run);
	if (!QI (self->ad_attack_instant))
	{
		qc::ad_SUB_AttackFinished (self, 1.0f);
	}
}

// ad/ad_ai_subs.qc:414
void ad_FoundTarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_FoundTarget);
	float t0;
	int t1;
	// Dead monsters don't hunt!
	if (self->health < 1.0f)
	{
		I (OFS_RETURN) = I (616);
		return;
	}
	qc::VR_AD_StealthHostile (self);
	t1 = self->ad_th_missile.num ();
	if ((self->ad_liquidblock == 1.0f) && QF (t1))
	{
		self.set (&qfields::ad_liquidblock, 0.0f);
	}
	if (QI (QCPP_SNE (self->ad_sightgroup, qstr::empty)))
	{
		// if (self.enemy.health > 0 && self.enemy.takedamage > ad_DAMAGE_NO) {
		t0 = E (self->enemy)->health > 0.0f;
		if (QI (t0))
		{
			t1 = QI (E (self->enemy)->takedamage > 0.0f);
		}
		if (!(t0 && QF (t1)))
			goto s470535;
		// Highlight target for others
		G->ad_sightgroup_entity = self;
		// reset wakeup timer
		G->ad_sightgroup_entity_time = G->time;
		if ((float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			qc::ad_monster_sightsound (self);
		}
		// Keep running after enemy
		qc::ad_HuntTarget (self);
		QCPP_DONE ();
		return;
	}
	if ((float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		// angry monster for others
		G->ad_sight_entity = self;
		// reset wakeup timer
		G->ad_sight_entity_time = G->time;
	}
s470535:
	if (QI (QCPP_SNE (self->ad_sighttarget, qstr::empty)))
	{
		if (QCPP_SEQ (E (self->enemy)->targetname, self->ad_sighttarget))
		{
			self.set (&qfields::ad_oldenemy, bi::find (G->world, fld::targetname, self->ad_sighttarget));
			if (E (self->ad_oldenemy)->health > 0.0f)
			{
				if (E (self->ad_oldenemy)->takedamage > qk::DAMAGE_NO)
				{
					// Highlight target for others
					G->ad_sight_entity = self->enemy;
					// reset wakeup timer
					G->ad_sight_entity_time = G->time;
					// Always make wakeup noise!
					qc::ad_monster_sightsound (self);
				}
			}
			self.set (&qfields::ad_oldenemy, G->world);
		}
		// wake up other monsters
	}
	self.set (&qfields::ad_show_hostile, G->time + 1.0f);
	if ((float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		qc::ad_monster_sightsound (self);
	}
	// Keep running after enemy
	qc::ad_HuntTarget (self);
	QCPP_DONE ();
	return;
}

// ad/ad_ai_subs.qc:481
void ad_FoundHuntTarget (Ent self, float ad_wakeupothers)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_FoundHuntTarget);
	// Dead monsters don't hunt!
	if (self->health < 1.0f)
	{
		return;
	}
	if (!self->enemy)
	{
		return;
	}
	if (qc::ad_check_passivestate_switch (self) != 0.0f)
	{
		return;
	}
	qc::VR_AD_StealthHostile (self);
	if ((self->ad_liquidblock == 1.0f) && self->ad_th_missile.bits ())
	{
		self.set (&qfields::ad_liquidblock, 0.0f);
	}
	if ((float)((int)E (self->enemy)->flags & (int)qk::FL_CLIENT) && (ad_wakeupothers == 1.0f))
	{
		if (QI (QCPP_SNE (self->ad_sightgroup, qstr::empty)))
		{
			// Angry monster for others
			G->ad_sightgroup_entity = self;
			// reset wakeup timer
			G->ad_sightgroup_entity_time = G->time;
			// Angry monster for others
		}
		else
		{
			G->ad_sight_entity = self;
			// reset wakeup timer
			G->ad_sight_entity_time = G->time;
			// wake up other monsters
		}
	}
	self.set (&qfields::ad_show_hostile, G->time + 1.0f);
	// Save origin
	self.set (&qfields::oldorigin, self->origin);
	// Focus on enemy
	self.set (&qfields::goalentity, self->enemy);
	self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->origin));
	// wait a while before first attack
	qc::ad_SUB_AttackFinished (self, 1.0f);
}

// ad/ad_ai_subs.qc:518
float ad_FindTarget ()
{
	QVR_TRACY_SCOPE (tracyZone, "game: ad_FindTarget");
	QCPP_VM ();
	const FnFrame frame (fnum::ad_FindTarget);
	const Ent self = game::self ();
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int ad_client, ad_playtarg;
	// Dead monsters don't hunt!
	if (self->health < 1.0f)
	{
		return 0.0f;
	}
	if (G->ad_intermission_running > 0.0f)
	{
		return 0.0f;
	}
	if (G->ad_cinematic_running > 0.0f)
	{
		return 0.0f;
	}
	self.set (&qfields::ad_enemyexit, 0.0f);
	t0 = qc::VR_AD_StealthTick () != 0.0f;
	if (QI (t0))
	{
		return 1.0f;
	}
	if (QI (QCPP_SNE (self->ad_sighttarget, qstr::empty)))
	{
		t1 = self->ad_sighttarget.id ();
		if (QCPP_SEQ (E (G->ad_sight_entity)->targetname, t1))
		{
			if (E (G->ad_sight_entity)->health < 0.0f)
			{
				self.set (&qfields::ad_sighttarget, qstr::empty);
			}
			else
			{
				if (E (self->enemy)->ad_classtype == qk::ad_CT_ENEMYTARGET)
				{
					qc::ad_SUB_switchEnemyTarget (self);
				}
				// Switch to new enemy
				self.set (&qfields::enemy, G->ad_sight_entity);
				self.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_OFF);
				// Run+turn towards new enemy
				qc::ad_FoundTarget (self);
				return 1.0f;
			}
		}
	}
	if (QI (QCPP_SNE (self->ad_sightgroup, qstr::empty)))
	{
		if (G->ad_sightgroup_entity_time >= (G->time - 0.100000001f))
		{
			t1 = E (G->ad_sightgroup_entity)->ad_sightgroup.id ();
			if (QCPP_SEQ (self->ad_sightgroup, t1))
			{
				// Monster who wokeup
				self.set (&qfields::enemy, E (G->ad_sightgroup_entity)->enemy);
				self.set (&qfields::ad_passive_state, qk::ad_MON_PASSIVESTATE_OFF);
				// Run+turn at new enemy
				qc::ad_FoundTarget (self);
				return 1.0f;
			}
		}
	}
	t0 = qc::ad_check_passivestate_switch (G->self) != 0.0f;
	if (QI (t0))
	{
		return 0.0f;
	}
	t0 = G->ad_sight_entity_time >= (G->time - 0.100000001f);
	if (QI (t0))
	{
		t1 = QI (!(float)((int)self->spawnflags & (int)qk::ad_MON_AMBUSH));
	}
	if (t0 && QF (t1))
	{
		// Global variable
		ad_client = G->ad_sight_entity.ofs ();
		if (!(E (ad_client)->enemy == self->enemy))
			goto s470708;
		return 1.0f;
	}
	// Find a client in current PVS
	ad_client = bi::checkclient ().ofs ();
	// If no client found, return
	if (!ad_client)
	{
		return 0.0f;
	}
s470708:
	if ((float)((int)E (ad_client)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		ad_playtarg = ad_client;
	}
	else if (E (ad_client)->enemy)
	{
		ad_playtarg = ad_client;
	}
	else
	{
		ad_playtarg = bi::find (G->world, fld::targetname, qstr::player).ofs ();
	}
	if (ad_client == self->enemy.ofs ())
	{
		return 0.0f;
	}
	if ((float)((int)E (ad_playtarg)->flags & (int)qk::FL_NOTARGET) != 0.0f)
	{
		return 0.0f;
	}
	t0 = (float)((int)E (ad_playtarg)->items & (int)qk::IT_INVISIBILITY);
	t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI (self->ad_bossflag == 0.0f);
	}
	if (t0 && QF (t1))
	{
		return 0.0f;
	}
	t0 = qc::VR_AD_StealthSight (self, Ent (ad_client)) != 0.0f;
	if (QI (t0))
	{
		return qc::VR_AD_StealthSee (Ent (ad_client));
	}
	G->ad_enemy_range = qc::ad_range (self, Ent (ad_client));
	t0 = G->ad_enemy_range == qk::RANGE_FAR;
	if (QI (t0))
	{
		t1 = QI (!self->ad_attack_sniper);
	}
	if (t0 && QF (t1))
	{
		return 0.0f;
	}
	G->ad_enemy_vis = qc::ad_visible (self, Ent (ad_client));
	if (!QI (G->ad_enemy_vis))
	{
		return 0.0f;
	}
	if (G->ad_enemy_range == qk::RANGE_NEAR)
	{
		if (!(E (ad_client)->ad_show_hostile < G->time))
			goto s470789;
		t0 = self->ad_sight_nofront == 0.0f;
		if (QI (t0))
		{
			t1 = QI (!qc::ad_infront (self, Ent (ad_client)));
		}
		if (!(t0 && QF (t1)))
			goto s470789;
		return 0.0f;
	}
	if (G->ad_enemy_range > qk::RANGE_NEAR)
	{
		t0 = self->ad_sight_nofront == 0.0f;
		if (QI (t0))
		{
			t1 = QI (!qc::ad_infront (self, Ent (ad_client)));
		}
		if (t0 && QF (t1))
		{
			return 0.0f;
		}
	}
s470789:
	self.set (&qfields::enemy, Ent (ad_client));
	if (!QI ((float)((int)E (ad_client)->flags & (int)qk::FL_CLIENT)))
	{
		self.set (&qfields::enemy, E (self->enemy)->enemy);
		if (!QI ((float)((int)E (E (ad_client)->enemy)->flags & (int)qk::FL_CLIENT)))
		{
			self.set (&qfields::enemy, G->world);
			return 0.0f;
		}
		// Run+turn towards new enemy
	}
	qc::ad_FoundTarget (self);
	// stop previous routine got a target
	return 1.0f;
}

// ad/ad_ai_subs.qc:676
void ad_ai_face (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_face);
	// Unusual check, caught elsewhere
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->origin));
	// Done in code
	bi::ChangeYaw ();
}

// ad/ad_ai_subs.qc:686
void ad_ai_forward (Ent self, float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_forward);
	// QVR: (VR_MeleeSpace_Step: fight.qc)
	glm::vec3 ad_before = self->origin;
	qc::ad_walkmove (self, self->angles.y, ad_dist);
	// QVR: a step in a swing
	if ((G->time - self->vr_melee_time) < 0.25f)
	{
		self.set (&qfields::vr_melee_time, G->time);
		qc::VR_MeleeSpace_Step (self, ad_before);
	}
}

// ad/ad_ai_subs.qc:696
void ad_ai_faceforward (Ent self, float ad_dist)
{
	const FnFrame frame (fnum::ad_ai_faceforward);
	qc::ad_ai_face (self);
	qc::ad_walkmove (self, self->angles.y, ad_dist);
}

// ad/ad_ai_subs.qc:705
void ad_ai_back (Ent self, float ad_dist)
{
	const FnFrame frame (fnum::ad_ai_back);
	qc::ad_walkmove (self, self->angles.y + 180.0f, ad_dist);
}

// ad/ad_ai_subs.qc:710
void ad_ai_backface (Ent self, float ad_dist)
{
	const FnFrame frame (fnum::ad_ai_backface);
	qc::ad_ai_face (self);
	qc::ad_ai_back (self, ad_dist);
}

// ad/ad_ai_subs.qc:719
void ad_ai_pain (Ent self, float ad_dist)
{
	const FnFrame frame (fnum::ad_ai_pain);
	qc::ad_ai_back (self, ad_dist);
}

// ad/ad_ai_subs.qc:727
void ad_ai_painforward (Ent self, float ad_dist)
{
	const FnFrame frame (fnum::ad_ai_painforward);
	qc::ad_walkmove (self, self->angles.y, ad_dist);
}

// ad/ad_ai_subs.qc:737
void ad_ai_turn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_turn);
	if (qc::ad_FindTarget () != 0.0f)
	{
		return;
	}
	// Code function
	bi::ChangeYaw ();
}

// ad/ad_ai_subs.qc:747
float ad_FacingIdeal (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_FacingIdeal);
	float ad_delta = qc::ad_anglemod (self->angles.y - self->ideal_yaw);
	if ((ad_delta > 45.0f) && (ad_delta < 315.0f))
	{
		return 0.0f;
	}
	return 1.0f;
}

// ad/ad_ai_subs.qc:759
float ad_ai_trackenemy (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_trackenemy);
	if (qc::ad_visible (self, self->enemy) != 0.0f)
	{
		self.set (&qfields::ad_attack_track, qc::ad_SUB_orgEnemyTarget (self));
		qc::ad_ai_face (self);
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_ai_subs.qc:772
void ad_ai_resetangles (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_resetangles);
	QSETF (self, fld::angles_z, 470881, 0.0f);
	QSETF (self, fld::angles_x, 470883, 0.0f);
}

// ad/ad_ai_subs.qc:785
void ad_ai_charge (Ent self, float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_charge);
	// QVR: kept out of the player's head meanwhile (vr_enemy_melee_space)
	self.set (&qfields::vr_melee_time, G->time);
	// AD support: melee arc: the swing's turn held, ai_face's and movetogoal's step's (fight.qc)
	qc::VR_MeleeArc_TurnBegin (self);
	qc::ad_ai_face (self);
	// QVR: (VR_MeleeSpace_Step: fight.qc)
	glm::vec3 ad_before = self->origin;
	qc::ad_movetogoal (self, ad_dist);
	// AD support: (melee arc)
	qc::VR_MeleeArc_TurnEnd (self);
	qc::VR_MeleeSpace_Step (self, ad_before);
}

// ad/ad_ai_subs.qc:799
void ad_ai_chargenoturn (Ent self, float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_chargenoturn);
	// QVR: kept out of the player's head meanwhile (vr_enemy_melee_space)
	self.set (&qfields::vr_melee_time, G->time);
	glm::vec3 ad_before = self->origin;
	// AD support: melee arc: movetogoal's step turns it too (fight.qc)
	qc::VR_MeleeArc_TurnBegin (self);
	qc::ad_movetogoal (self, ad_dist);
	// AD support: (melee arc)
	qc::VR_MeleeArc_TurnEnd (self);
	qc::VR_MeleeSpace_Step (self, ad_before);
}

// ad/ad_ai_subs.qc:812
void ad_ai_charge_side (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_charge_side);
	// QVR: kept out of the player's head meanwhile (vr_enemy_melee_space)
	self.set (&qfields::vr_melee_time, G->time);
	self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->origin));
	// AD support: melee arc: the swing's turn held (fight.qc)
	qc::VR_MeleeArc_TurnBegin (self);
	bi::ChangeYaw ();
	qc::VR_MeleeArc_TurnEnd (self);
	bi::makevectors (self->angles);
	glm::vec3 ad_dtemp = E (self->enemy)->origin - (30.0f * G->v_right);
	float ad_heading = bi::vectoyaw (ad_dtemp - self->origin);
	// QVR: (VR_MeleeSpace_Step: fight.qc)
	ad_dtemp = self->origin;
	qc::ad_walkmove (self, ad_heading, 20.0f);
	qc::VR_MeleeSpace_Step (self, ad_dtemp);
}

// ad/ad_ai_subs.qc:834
void ad_ai_charge_front (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_charge_front);
	// QVR: kept out of the player's head meanwhile (vr_enemy_melee_space)
	self.set (&qfields::vr_melee_time, G->time);
	// AD support: melee arc: the swing's turn held (fight.qc)   // Turn towards enemy first
	qc::VR_MeleeArc_TurnBegin (self);
	qc::ad_ai_face (self);
	qc::VR_MeleeArc_TurnEnd (self);
	bi::makevectors (self->angles);
	float ad_heading = bi::vectoyaw (E (self->enemy)->origin - self->origin);
	// QVR: (VR_MeleeSpace_Step: fight.qc)
	glm::vec3 ad_before = self->origin;
	qc::ad_walkmove (self, ad_heading, 10.0f);
	qc::VR_MeleeSpace_Step (self, ad_before);
}

// ad/ad_ai_subs.qc:853
void ad_ai_run_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_run_melee);
	// This is defined in ai_run
	game::self ().set (&qfields::ideal_yaw, G->ad_enemy_yaw);
	// Code function
	bi::ChangeYaw ();
	if (qc::ad_FacingIdeal (game::self ()) != 0.0f)
	{
		QCALLD (E (G->self)->ad_th_melee);
		game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
	}
}

// ad/ad_ai_subs.qc:871
void ad_ai_run_missile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_run_missile);
	// This is defined in ai_run
	game::self ().set (&qfields::ideal_yaw, G->ad_enemy_yaw);
	// Code function
	bi::ChangeYaw ();
	if (qc::ad_FacingIdeal (game::self ()) != 0.0f)
	{
		QCALLD (E (G->self)->ad_th_missile);
		game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
	}
}

// ad/ad_ai_subs.qc:889
void ad_ai_run_jump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_run_jump);
	// This is defined in ai_run
	game::self ().set (&qfields::ideal_yaw, G->ad_enemy_yaw);
	// Code function
	bi::ChangeYaw ();
	if (qc::ad_FacingIdeal (game::self ()) != 0.0f)
	{
		QCALLD (E (G->self)->ad_th_jump);
		game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
	}
}

// ad/ad_ai_subs.qc:907
void ad_ai_run_slide (Ent self, float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_run_slide);
	float ad_ofs;
	self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->origin));
	// Code function
	bi::ChangeYaw ();
	if (self->lefty > 0.0f)
	{
		ad_ofs = 90.0f;
	}
	else
	{
		ad_ofs = -90.0f;
	}
	if (qc::ad_walkmove (self, self->ideal_yaw + ad_ofs, ad_dist) != 0.0f)
	{
		return;
	}
	self.set (&qfields::lefty, qbi::rint (1.0f - self->lefty));
	if (qc::ad_walkmove (self, self->ideal_yaw - ad_ofs, ad_dist) != 0.0f)
	{
		return;
	}
	qc::ad_walkmove (self, self->ideal_yaw - 180.0f, ad_dist);
}

// ad/ad_ai_subs.qc:933
void ad_ai_run_sidestep (Ent self, float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_run_sidestep);
	float ad_ofs;
	if (self->ad_attack_sidestep < G->time)
	{
		self.set (&qfields::ad_attack_sidestep, (G->time + 4.0f) + (qbi::random () * 4.0f));
		self.set (&qfields::lefty, qbi::rint (1.0f - self->lefty));
	}
	if (self->lefty > 0.0f)
	{
		ad_ofs = 85.0f;
	}
	else
	{
		ad_ofs = -85.0f;
	}
	self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->origin) + ad_ofs);
	bi::ChangeYaw ();
	if (qc::ad_walkmove (self, self->ideal_yaw, ad_dist) != 0.0f)
	{
		return;
	}
	self.set (&qfields::ad_attack_sidestep, -1.0f);
}

// ad/ad_ai_subs.qc:959
void ad_ai_run_backward (Ent self, float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_run_backward);
	int t0 = QI (bi::vectoyaw (E (self->enemy)->origin - self->origin) + 180.0f);
	self.set (&qfields::ideal_yaw, QF (t0));
	bi::ChangeYaw ();
	if (qc::ad_walkmove (self, self->ideal_yaw, ad_dist) != 0.0f)
	{
		return;
	}
	self.set (&qfields::ad_attack_state, qk::ad_AS_SIDESTEP);
}

// ad/ad_ai_subs.qc:976
float ad_ai_foundbreakable (Ent ad_source, Ent ad_targ, float ad_ignorenoshoot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_foundbreakable);
	if ((E (ad_targ)->ad_classtype == qk::ad_CT_FUNCBREAK) || (E (ad_targ)->ad_classtype == qk::ad_CT_FUNCBREAKMDL))
	{
		float t0 = (float)((int)E (ad_source)->flags & (int)qk::FL_MONSTER);
		float t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)E (ad_targ)->spawnflags & (int)qk::ad_BREAK_NOMONSTER);
		}
		if (t0 && t1)
		{
			return 0.0f;
		}
		if (ad_ignorenoshoot == 1.0f)
		{
			return 1.0f;
		}
		if (E (ad_targ)->ad_brktrigmissile && E (ad_source)->ad_attack_explosive)
		{
			return 1.0f;
		}
		if ((float)((int)E (ad_targ)->spawnflags & (int)qk::ad_BREAK_NOSHOOT) != 0.0f)
		{
			return 0.0f;
		}
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_ai_subs.qc:1002
float ad_ai_tracebreakable (Ent self, float ad_tracedist, float ad_traceang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_tracebreakable);
	bi::makevectors (self->angles);
	glm::vec3 ad_spot1 = self->origin;
	float ad_mon_height = (self->maxs.z - self->mins.z) * ad_traceang;
	glm::vec3 ad_spot2 = ad_spot1 + (G->v_forward * ad_tracedist);
	bi::traceline (ad_spot1, ad_spot2, 0.0f, self);
	if (qc::ad_ai_foundbreakable (self, G->trace_ent, 0.0f) != 0.0f)
	{
		return 1.0f;
	}
	ad_spot2 = (ad_spot1 + (G->v_forward * ad_tracedist)) + (G->v_up * ad_mon_height);
	bi::traceline (ad_spot1, ad_spot2, 0.0f, self);
	if (qc::ad_ai_foundbreakable (self, G->trace_ent, 0.0f) != 0.0f)
	{
		return 1.0f;
	}
	ad_spot2 = (ad_spot1 + (G->v_forward * ad_tracedist)) - (G->v_up * ad_mon_height);
	bi::traceline (ad_spot1, ad_spot2, 0.0f, self);
	if (qc::ad_ai_foundbreakable (self, G->trace_ent, 0.0f) != 0.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_ai_subs.qc:1037
float ad_ai_immunebreakable (Ent ad_source, Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_immunebreakable);
	float t1;
	float t0;
	if ((E (ad_targ)->ad_classtype == qk::ad_CT_FUNCBREAK) || (E (ad_targ)->ad_classtype == qk::ad_CT_FUNCBREAKMDL))
	{
		t0 = (float)((int)E (ad_source)->flags & (int)qk::FL_MONSTER);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)E (ad_targ)->spawnflags & (int)qk::ad_BREAK_NOMONSTER);
		}
		if (!(t0 && t1))
		{
			return 0.0f;
		}
		return 1.0f;
	}
	if (E (ad_targ)->ad_classtype == qk::ad_CT_FUNCPUSHABLE)
	{
		t0 = (float)((int)E (ad_source)->flags & (int)qk::FL_MONSTER);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)E (ad_targ)->spawnflags & (int)qk::ad_PUSH_NOMONSTER);
		}
		if (t0 && t1)
		{
			return 1.0f;
		}
	}
	return 0.0f;
}

// ad/ad_ai_subs.qc:1059
void ad_ai_damagebreakable (float ad_brkdmg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_damagebreakable);
	float t0 = qbi::random ();
	t0 = t0 + qbi::random ();
	float ad_ldmg = (t0 + qbi::random ()) * ad_brkdmg;
	if (qc::ad_ai_tracebreakable (game::self (), qk::ad_BRKTRACE_DIST, qk::ad_BRKTRACE_ANG) != 0.0f)
	{
		if ((float)((int)E (G->self)->flags & (int)qk::FL_MONSTER) && (E (G->trace_ent)->ad_brkmondmg > 0.0f))
		{
			ad_ldmg = ad_ldmg * E (G->trace_ent)->ad_brkmondmg;
		}
		qc::ad_T_Damage (G->trace_ent, G->self, G->self, ad_ldmg, qk::ad_DAMARMOR);
	}
}

// ad/ad_ai_subs.qc:1081
void ad_ai_jumpbreakable (float ad_brkdmg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_jumpbreakable);
	if (qc::ad_ai_foundbreakable (G->self, G->other, 1.0f) && (E (G->other)->ad_brktrigjump != 0.0f))
	{
		qc::ad_trigger_ent (G->other, G->self);
		return;
	}
	// Damage any breakables
	qc::ad_ai_damagebreakable (ad_brkdmg);
}

// ad/ad_ai_subs.qc:1094
void ad_CheckBlockedBreakable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckBlockedBreakable);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	float t0 = self->ad_th_melee.bits ();
	if (QI (t0))
	{
		t1 = !self->ad_meleerange;
	}
	if (t0 && t1)
	{
		self.set (&qfields::ad_meleerange, qk::ad_MONAI_MELEEKNIGHT);
	}
	if (qc::ad_ai_tracebreakable (self, qk::ad_BRKTRACE_DIST, qk::ad_BRKTRACE_ANG) != 0.0f)
	{
		if (qc::ad_ai_foundbreakable (self, G->trace_ent, 0.0f) != 0.0f)
		{
			float ad_brklen = qbi::fabs (qbi::vlen (self->origin - G->trace_endpos));
			if (self->ad_attack_explosive && E (G->trace_ent)->ad_brktrigmissile)
			{
				qc::ad_SUB_AttackFinished (self, 1.0f + qbi::random ());
				self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
				return;
			}
			if ((ad_brklen < self->ad_meleerange) && self->ad_th_melee.bits ())
			{
				qc::ad_SUB_AttackFinished (self, 1.0f + qbi::random ());
				self.set (&qfields::ad_attack_state, qk::AS_MELEE);
				return;
			}
			if (self->ad_th_missile)
			{
				qc::ad_SUB_AttackFinished (self, 1.0f + qbi::random ());
				self.set (&qfields::ad_attack_state, qk::AS_MISSILE);
			}
		}
	}
}

// ad/ad_ai_subs.qc:1134
float ad_ai_checkmelee (Ent self, float ad_attackdist, float ad_attackzaxis)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_checkmelee);
	if (ad_attackzaxis <= 0.0f)
	{
		ad_attackzaxis = qk::ad_MONAI_MELEEZAXIS;
	}
	glm::vec3 ad_spot1 = qc::ad_SUB_orgEnemyTarget (self);
	glm::vec3 ad_spot2 = self->origin;
	float ad_zdiff = qbi::fabs (ad_spot1.z - ad_spot2.z);
	// Flatten Z axis before vector length
	ad_spot2.z = 0.0f;
	ad_spot1.z = 0.0f;
	// Calculate vector distance
	float ad_delta = qbi::vlen (ad_spot1 - ad_spot2);
	if ((ad_delta <= qc::VR_MeleeReach (self, ad_attackdist)) && (ad_zdiff <= qk::ad_MONAI_MELEEZAXIS))
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_ai_subs.qc:1160
void ad_ai_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_melee);
	// QVR: kept out of the player's head meanwhile (vr_enemy_melee_space)
	game::self ().set (&qfields::vr_melee_time, G->time);
	// removed before stroke
	if (!E (G->self)->enemy)
	{
		return;
	}
	// Damage any breakables
	qc::ad_ai_damagebreakable (10.0f);
	// Too far away // AD support: reach and melee arc (fight.qc VR_M
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEEFRONT, 0.0f);
	F (OFS_PARM1) = 0.0f;
	F (OFS_PARM2) = 0.0f;
	QCPP_CALL (471340, 3, game::entrySelf<qc::VR_MeleeBlow>);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	if (!QI (qc::ad_CanDamage (Ent (QI (E (G->self)->enemy.bits ())), G->self)))
	{
		return;
	}
	int t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	float ad_ldmg = (QF (t0) + qbi::random ()) * 3.0f;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, qk::ad_DAMARMOR);
	if (E (G->self)->ad_meleetimer < G->time)
	{
		game::self ().set (&qfields::ad_meleetimer, G->time + 1.0f);
		qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), qbi::random () * 100.0f);
	}
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
	}
	if (E (G->self)->ad_meleecontact != 0.0f)
	{
		game::self ().set (&qfields::ad_meleecontact, 0.0f);
		qc::sound (G->self, qk::CHAN_WEAPON, game::Str (QI (E (G->self)->ad_meleehitsound.bits ())), 1.0f, qk::ATTN_NORM);
	}
}

// ad/ad_ai_subs.qc:1201
void ad_ai_meleesmash (float ad_dmg_multiplier)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_meleesmash);
	// QVR: kept out of the player's head meanwhile (vr_enemy_melee_space)
	game::self ().set (&qfields::vr_melee_time, G->time);
	// removed before stroke
	if (!E (G->self)->enemy)
	{
		return;
	}
	// Damage any breakables
	qc::ad_ai_damagebreakable (3.0f * ad_dmg_multiplier);
	// AD support: reach and melee arc (fight.qc VR_MeleeB
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), E (G->self)->ad_meleerange, qk::ad_MONAI_MELEEZTALL);
	F (OFS_PARM1) = 0.0f;
	F (OFS_PARM2) = 0.0f;
	QCPP_CALL (471408, 3, game::entrySelf<qc::VR_MeleeBlow>);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	if (!QI (qc::ad_CanDamage (Ent (QI (E (G->self)->enemy.bits ())), G->self)))
	{
		return;
	}
	if ((float)((int)E (E (G->self)->enemy)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		ad_dmg_multiplier = ad_dmg_multiplier * 2.0f;
	}
	int t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	float ad_ldmg = (QF (t0) + qbi::random ()) * ad_dmg_multiplier;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	if (E (E (G->self)->enemy)->health < ad_ldmg)
	{
		ad_ldmg = ad_ldmg * 3.0f;
	}
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, qk::ad_DAMARMOR);
	t0 = QI (qc::ad_crandom () * 100.0f);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), QF (t0));
	t0 = QI (qc::ad_crandom () * 100.0f);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), QF (t0));
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
	}
	if (E (G->self)->ad_meleecontact != 0.0f)
	{
		game::self ().set (&qfields::ad_meleecontact, 0.0f);
		if (E (G->self)->ad_meleehitsound.id ())
		{
			qc::sound (G->self, qk::CHAN_WEAPON, game::Str (QI (E (G->self)->ad_meleehitsound.bits ())), 1.0f, qk::ATTN_NORM);
		}
	}
}

// ad/ad_ai_subs.qc:1247
void ad_ai_melee_side ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_melee_side);
	// removed before stroke
	if (!E (G->self)->enemy)
	{
		return;
	}
	// Damage any breakables
	qc::ad_ai_damagebreakable (10.0f);
	// move (20 units) to the side of enemy
	qc::ad_ai_charge_side (game::self ());
	// Too far away // AD support: reach and melee arc (fight.qc VR_Me
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEESIDE, 0.0f);
	F (OFS_PARM1) = 0.0f;
	F (OFS_PARM2) = 0.0f;
	QCPP_CALL (471488, 3, game::entrySelf<qc::VR_MeleeBlow>);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	if (!QI (qc::ad_CanDamage (Ent (QI (E (G->self)->enemy.bits ())), G->self)))
	{
		return;
	}
	int t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	float ad_ldmg = (QF (t0) + qbi::random ()) * 3.0f;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, qk::ad_DAMARMOR);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), qbi::random () * 50.0f);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
	}
	if (E (G->self)->ad_meleecontact != 0.0f)
	{
		game::self ().set (&qfields::ad_meleecontact, 0.0f);
		qc::sound (G->self, qk::CHAN_WEAPON, game::Str (QI (E (G->self)->ad_meleehitsound.bits ())), 1.0f, qk::ATTN_NORM);
	}
}

// ad/ad_ai_subs.qc:1282
void ad_ai_shockwave_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_shockwave_think);
	self.set (&qfields::wait, qbi::rint ((G->time - self->ltime) * 10.0f));
	if (self->wait > 6.0f)
	{
		qc::ad_SUB_Remove (self);
		return;
	}
	self.set (&qfields::frame, self->wait);
	if (self->wait > 4.0f)
	{
		if (!QI (self->delay))
		{
			self.set (&qfields::delay, G->time);
		}
		self.set (&qfields::alpha, 1.0f - ((G->time - self->delay) * 5.0f));
	}
	QSETF (self, fld::angles_y, 471570, qc::ad_anglemod (self->angles.y + qbi::rint (qbi::random () * 20.0f)));
	// self.nextthink = time + ad_TIME_MINTICK;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
}

// ad/ad_ai_subs.qc:1298
void ad_ai_shockwave (glm::vec3 ad_imp_vec, float ad_imp_damage, float ad_imp_radius, float ad_imp_forward, float ad_imp_up)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_shockwave);
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)qk::EF_MUZZLEFLASH));
	qc::sound (G->self, qk::CHAN_WEAPON, game::Str (QI (E (G->self)->ad_meleehitsound.bits ())), 1.0f, qk::ATTN_IDLE);
	bi::makevectors (E (G->self)->angles);
	glm::vec3 v0 = E (G->self)->origin;
	glm::vec3 ad_impact = v0 + qc::ad_attack_vector (ad_imp_vec);
	// (AD's own walk of the shared chain: one that blows up in it cuts the rest off, as in AD)
	SharedChain inRange (ad_impact, ad_imp_radius);
	int ad_sjump = inRange.next ();
	while (frame.turn () && ad_sjump)
	{
		if (ad_sjump != G->self.ofs ())
		{
			float t1 = (float)((int)E (ad_sjump)->flags & (int)qk::FL_CLIENT);
			int t2 = QI (t1 != 0.0f);
			if (t2)
			{
				t2 = QI ((float)((int)E (ad_sjump)->ad_moditems & (int)qk::ad_IT_ARTBLASTBELT));
			}
			if (t1 && QF (t2))
			{
				qc::ad_PlayBlastBeltSound (Ent (ad_sjump));
			}
			else
			{
				t1 = (float)((int)E (ad_sjump)->flags & (int)qk::FL_CLIENT);
				t2 = QI (t1 != 0.0f);
				if (!t2)
				{
					t2 = QI ((float)((int)E (ad_sjump)->flags & (int)qk::FL_MONSTER));
				}
				if (t1 || QF (t2) || (E (ad_sjump)->ad_classgroup == qk::ad_CG_BREAKABLE))
				{
					if (qc::ad_ai_immunebreakable (G->self, Ent (ad_sjump)) != 0.0f)
					{
						game::dprint (qstr::shockwave_breakable,
						              E (ad_sjump)->ad_classtype,
						              qstr::spnflg,
						              E (ad_sjump)->spawnflags,
						              qstr::immune_nl);
					}
					else
					{
						if ((E (ad_sjump)->ad_classgroup != qk::ad_CG_STONE) && (E (ad_sjump)->ad_bossflag == 0.0f))
						{
							if ((float)((int)E (ad_sjump)->flags & (int)qk::FL_ONGROUND) ||
							    (E (ad_sjump)->ad_classgroup == qk::ad_CG_BREAKABLE))
							{
								float ad_impzdiff = qbi::fabs (E (ad_sjump)->origin.z - ad_impact.z);
								if (ad_impzdiff < qk::ad_MONAI_IMPACTZAXIS)
								{
									float ad_vdist = qbi::vlen (E (ad_sjump)->origin - ad_impact);
									float ad_vpercent = 1.0f - (ad_vdist / ad_imp_radius);
									float ad_vdamage = qbi::rint (ad_imp_damage * ad_vpercent);
									if (E (ad_sjump)->ad_classgroup == qk::ad_CG_BREAKABLE)
									{
										if (ad_vdist > (ad_imp_radius * 0.5f))
										{
											ad_vdamage = 0.0f;
										}
									}
									if (ad_vdamage > 0.0f)
									{
										if (E (ad_sjump)->ad_classgroup == qk::ad_CG_BREAKABLE)
										{
											qc::ad_T_Damage (Ent (ad_sjump),
											                 G->self,
											                 G->self,
											                 ad_imp_damage * ad_vpercent,
											                 qk::ad_DAMARMOR);
										}
										else
										{
											qc::ad_T_Damage (Ent (ad_sjump),
											                 G->world,
											                 G->world,
											                 ad_imp_damage * ad_vpercent,
											                 qk::ad_DAMARMOR);
										}
									}
									if ((float)((int)E (ad_sjump)->flags & (int)qk::FL_MONSTER) != 0.0f)
									{
										ad_vpercent = ad_vpercent * 0.75f;
									}
									bi::makevectors (E (G->self)->angles);
									glm::vec3 ad_fvel = (G->v_forward * (ad_imp_forward * ad_vpercent)) +
									                    (G->v_up * (ad_imp_up * ad_vpercent));
									Ent (ad_sjump).set (&qfields::velocity, E (ad_sjump)->velocity + ad_fvel);
									Ent (ad_sjump).set (&qfields::flags,
									                    E (ad_sjump)->flags -
									                        (float)((int)E (ad_sjump)->flags & (int)qk::FL_ONGROUND));
								}
							}
						}
					}
				}
			}
		}
		ad_sjump = inRange.next ();
	}
	int ad_swave = bi::spawn ().ofs ();
	Ent (ad_swave).set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_RINGSHOCK));
	bi::setmodel (Ent (ad_swave), E (ad_swave)->mdl);
	bi::setsize (Ent (ad_swave), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// on floor, slight up (2 pixels)
	bi::setorigin (Ent (ad_swave), ad_impact);
	// No interaction with world
	Ent (ad_swave).set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	Ent (ad_swave).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (ad_swave).set (&qfields::think, game::Fn (fnum::ad_ai_shockwave_think));
	// ad_swave.nextthink = time + ad_TIME_MINTICK; // High time loop
	Ent (ad_swave).set (&qfields::nextthink, G->time + 0.00999999978f);
	Ent (ad_swave).set (&qfields::ltime, E (ad_swave)->nextthink);
	float ad_vpart = 64.0f + qbi::rint (qbi::random () * 64.0f);
	qc::ad_particle_explode (game::self (), ad_impact, ad_vpart, 0.5f, qk::ad_PARTICLE_BURST_FIRE, qk::ad_PARTICLE_BURST_SHOCKWAVE);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_FoundTarget ()
{
	qc::ad_FoundTarget (game::self ());
}
} // namespace qct
