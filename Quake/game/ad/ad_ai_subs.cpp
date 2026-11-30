// ad_ai_subs.cpp -- the game code of QuakeC's ad/ad_ai_subs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_ai_subs.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
constexpr int angles_z = 21;
constexpr int angles_x = 19;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
constexpr int pointcontents = 36;
constexpr int traceline = 15;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int vectoyaw = 12;
constexpr int find = 17;
constexpr int checkclient = 16;
constexpr int ChangeYaw = 43;
constexpr int findradius = 20;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
} // namespace qb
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_ai_subs.qc:17
float ad_check_liquidblock (glm::vec3 ad_org_source, glm::vec3 ad_org_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_liquidblock, 4);
	const Ent self = game::self ();
	float ad_pc_source, ad_pc_targ;
	// if (ad_liquid_alpha == 1 || self.ad_liquidblock) {
	if ((G->ad_liquid_alpha == 1.0f) || self->ad_liquidblock)
	{
		// ad_pc_source = pointcontents(ad_org_source);
		ad_pc_source = QBUILTINF(qb::pointcontents, ad_org_source);
		// ad_pc_targ = pointcontents(ad_org_targ);
		ad_pc_targ = QBUILTINF(qb::pointcontents, ad_org_targ);
		// if (ad_pc_source != ad_pc_targ) return ad_TRUE;
		if (ad_pc_source != ad_pc_targ)
		{
			return G->TRUE_;
		}
		// if (trace_inopen && trace_inwater) return ad_TRUE;
		if (G->trace_inopen && G->trace_inwater)
		{
			return G->TRUE_;
		}
		// return ad_FALSE;
	}
	return 0.0f;
}

// ad/ad_ai_subs.qc:42
float ad_visible (int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_visible, 6);
	const Ent self = game::self ();
	glm::vec3 ad_spot1, ad_spot2, v0;
	// ad_spot1 = self.origin + self.view_ofs;
	ad_spot1 = self->origin + self->view_ofs;
	// ad_spot2 = ad_targ.origin + VR_AD_ViewOfs(ad_targ);
	v0 = E(ad_targ)->origin;
	ad_spot2 = v0 + qc::VR_AD_ViewOfs(ad_targ);
	// traceline (ad_spot1, ad_spot2, ad_TRUE, self); // see through other monsters
	QBUILTIN(qb::traceline, ad_spot1, ad_spot2, G->TRUE_, G->self);
	// if (self.ad_debuglvl) {
	if (self->ad_debuglvl != 0.0f)
	{
		// if (!ad_debugent1) ad_debugent1 = ad_spawn_devmarker(self.origin);
		if (!G->ad_debugent1)
		{
			G->ad_debugent1 = Ent (qc::ad_spawn_devmarker(self->origin));
		}
		// ad_spot1 = vectoangles(self.origin - trace_endpos);
		ad_spot1 = QBUILTINV(qb::vectoangles, self->origin - G->trace_endpos);
		// makevectors(ad_spot1);
		QBUILTIN(qb::makevectors, ad_spot1);
		// ad_spot2 = trace_endpos + (v_up * -16) + (v_forward * 50);
		ad_spot2 = (G->trace_endpos + (G->v_up * -16.0f)) + (G->v_forward * 50.0f);
		// setorigin(ad_debugent1,'0 0 0');
		QBUILTIN(qb::setorigin, G->ad_debugent1, glm::vec3(0.0f, 0.0f, 0.0f));
		// setorigin(ad_debugent1, ad_spot2);
		QBUILTIN(qb::setorigin, G->ad_debugent1, ad_spot2);
	}
	// if (ad_check_liquidblock(ad_spot1, ad_spot2) == ad_TRUE) return ad_FALSE;
	F(OFS_RETURN) = qc::ad_check_liquidblock(ad_spot1, ad_spot2);
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return 0.0f;
	}
	// if (trace_fraction == 1) return ad_TRUE;
	if (G->trace_fraction == 1.0f)
	{
		return G->TRUE_;
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_ai_subs.qc:75
float ad_visxray (int ad_targ, glm::vec3 ad_s_offset, glm::vec3 ad_t_offset, float ad_nomonsters)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_visxray, 3);
	const Ent self = game::self ();
	glm::vec3 ad_spot1, ad_spot2;
	// if (self.ad_bsporigin) ad_spot1 = ad_bmodel_origin(self) + ad_s_offset;
	if (self->ad_bsporigin != 0.0f)
	{
		ad_spot1 = qc::ad_bmodel_origin(G->self.ofs ()) + ad_s_offset;
		// else ad_spot1 = self.origin + ad_s_offset;
	}
	else
	{
		ad_spot1 = self->origin + ad_s_offset;
		// ad_spot2 = ad_targ.origin + ad_t_offset;
	}
	ad_spot2 = E(ad_targ)->origin + ad_t_offset;
	// traceline (ad_spot1, ad_spot2, ad_nomonsters, self); // custom options
	QBUILTIN(qb::traceline, ad_spot1, ad_spot2, ad_nomonsters, G->self);
	// if (ad_check_liquidblock(ad_spot1, ad_spot2) == ad_TRUE) return ad_FALSE;
	F(OFS_RETURN) = qc::ad_check_liquidblock(ad_spot1, ad_spot2);
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return 0.0f;
	}
	// if (ad_nomonsters) {
	if (ad_nomonsters != 0.0f)
	{
		// if (trace_fraction == 1) return ad_TRUE;
		if (G->trace_fraction == 1.0f)
		{
			return G->TRUE_;
		}
		// return ad_FALSE;
		return 0.0f;
	}
	// if (trace_ent == ad_targ) return ad_TRUE;
	if (G->trace_ent.ofs () == ad_targ)
	{
		return G->TRUE_;
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_ai_subs.qc:110
float ad_visang (int ad_targ, glm::vec3 ad_s_offset, glm::vec3 ad_targang, float ad_nomonsters)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_visang, 3);
	const Ent self = game::self ();
	glm::vec3 ad_spot1, ad_spot2;
	// if (self.ad_bsporigin) ad_spot1 = ad_bmodel_origin(self) + ad_s_offset;
	if (self->ad_bsporigin != 0.0f)
	{
		ad_spot1 = qc::ad_bmodel_origin(G->self.ofs ()) + ad_s_offset;
		// else ad_spot1 = self.origin + ad_s_offset;
	}
	else
	{
		ad_spot1 = self->origin + ad_s_offset;
		// makevectors(ad_targang);
	}
	QBUILTIN(qb::makevectors, ad_targang);
	// ad_spot2 = ad_spot1 + (v_forward * 4096);
	ad_spot2 = ad_spot1 + (G->v_forward * 4096.0f);
	// traceline (ad_spot1, ad_spot2, ad_nomonsters, self);
	QBUILTIN(qb::traceline, ad_spot1, ad_spot2, ad_nomonsters, G->self);
	// if (ad_check_liquidblock(ad_spot1, ad_spot2) == ad_TRUE) return ad_FALSE;
	F(OFS_RETURN) = qc::ad_check_liquidblock(ad_spot1, ad_spot2);
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return 0.0f;
	}
	// if (ad_nomonsters) {
	if (ad_nomonsters != 0.0f)
	{
		// if (trace_fraction == 1) return ad_TRUE;
		if (G->trace_fraction == 1.0f)
		{
			return G->TRUE_;
		}
		// return ad_FALSE;
		return 0.0f;
	}
	// if (trace_ent == ad_targ) return ad_TRUE;
	if (G->trace_ent.ofs () == ad_targ)
	{
		return G->TRUE_;
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_ai_subs.qc:146
float ad_visblocked (int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_visblocked, 6);
	const Ent self = game::self ();
	glm::vec3 ad_spot1, ad_spot2, v0;
	// ad_spot1 = self.origin + self.view_ofs;
	ad_spot1 = self->origin + self->view_ofs;
	// ad_spot2 = ad_targ.origin + VR_AD_ViewOfs(ad_targ);
	v0 = E(ad_targ)->origin;
	ad_spot2 = v0 + qc::VR_AD_ViewOfs(ad_targ);
	// traceline (ad_spot1, ad_spot2, ad_FALSE, self); // blocked by monsters
	QBUILTIN(qb::traceline, ad_spot1, ad_spot2, G->cVR_OffHand, G->self);
	// if (ad_check_liquidblock(ad_spot1, ad_spot2) == ad_TRUE) return ad_FALSE;
	F(OFS_RETURN) = qc::ad_check_liquidblock(ad_spot1, ad_spot2);
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return 0.0f;
	}
	// if (trace_ent == ad_targ) return ad_FALSE;
	if (G->trace_ent.ofs () == ad_targ)
	{
		return 0.0f;
	}
	// return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_ai_subs.qc:169
float ad_visblocked_wide (int ad_targ, glm::vec3 ad_s_ofset, glm::vec3 ad_t_ofset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_visblocked_wide, 5);
	const Ent self = game::self ();
	float ad_tr_leftmon, ad_tr_rightmon, ad_tr_result;
	glm::vec3 ad_spot1, ad_spot2, ad_spot3, ad_tr_line, v0;
	// ad_tr_line = '0 0 0';
	ad_tr_line = glm::vec3(0.0f, 0.0f, 0.0f);
	// ad_tr_leftmon = ad_tr_rightmon = 0;
	ad_tr_rightmon = 0.0f;
	ad_tr_leftmon = 0.0f;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_spot1 = self.origin + ad_s_ofset_x * v_forward + ad_s_ofset_y * v_right + ad_s_ofset_z * v_up;
	v0 = self->origin + (ad_s_ofset.x * G->v_forward);
	v0 = v0 + (ad_s_ofset.y * G->v_right);
	ad_spot1 = v0 + (ad_s_ofset.z * G->v_up);
	// ad_spot2 = ad_targ.origin + ad_t_ofset;
	ad_spot2 = E(ad_targ)->origin + ad_t_ofset;
	// traceline (ad_spot1, ad_spot2, ad_FALSE, self);
	QBUILTIN(qb::traceline, ad_spot1, ad_spot2, G->cVR_OffHand, G->self);
	// if (trace_ent == ad_targ) ad_tr_line_x = 1;
	if (G->trace_ent.ofs () == ad_targ)
	{
		ad_tr_line.x = 1.0f;
	}
	// if (ad_check_liquidblock(ad_spot1, ad_spot2) == ad_TRUE) ad_tr_line_x = 0;
	F(OFS_RETURN) = qc::ad_check_liquidblock(ad_spot1, ad_spot2);
	if (F(OFS_RETURN) == G->TRUE_)
	{
		ad_tr_line.x = 0.0f;
	}
	// ad_spot3 = ad_spot1 - (v_right * 16);
	ad_spot3 = ad_spot1 - (G->v_right * 16.0f);
	// traceline (ad_spot3, ad_spot2, ad_FALSE, self);
	QBUILTIN(qb::traceline, ad_spot3, ad_spot2, G->cVR_OffHand, G->self);
	// if (trace_ent == ad_targ) ad_tr_line_y = 1;
	if (G->trace_ent.ofs () == ad_targ)
	{
		ad_tr_line.y = 1.0f;
		// else if (trace_ent != world) ad_tr_leftmon = 1;
	}
	else if (G->trace_ent != G->world)
	{
		ad_tr_leftmon = 1.0f;
	}
	// if (self.ad_debuglvl) {
	if (self->ad_debuglvl != 0.0f)
	{
		// if (!ad_debugent2) ad_debugent2 = ad_spawn_devmarker(self.origin);
		if (!G->ad_debugent2)
		{
			G->ad_debugent2 = Ent (qc::ad_spawn_devmarker(self->origin));
		}
		// setorigin(ad_debugent2, trace_endpos);
		QBUILTIN(qb::setorigin, G->ad_debugent2, G->trace_endpos);
	}
	// ad_spot3 = ad_spot1 + (v_right * 16);
	ad_spot3 = ad_spot1 + (G->v_right * 16.0f);
	// traceline (ad_spot3, ad_spot2, ad_FALSE, self);
	QBUILTIN(qb::traceline, ad_spot3, ad_spot2, G->cVR_OffHand, G->self);
	// if (trace_ent == ad_targ) ad_tr_line_z = 1;
	if (G->trace_ent.ofs () == ad_targ)
	{
		ad_tr_line.z = 1.0f;
		// else if (trace_ent != world) ad_tr_rightmon = 1;
	}
	else if (G->trace_ent != G->world)
	{
		ad_tr_rightmon = 1.0f;
	}
	// if (self.ad_debuglvl) {
	if (self->ad_debuglvl != 0.0f)
	{
		// if (!ad_debugent3) ad_debugent3 = ad_spawn_devmarker(self.origin);
		if (!G->ad_debugent3)
		{
			G->ad_debugent3 = Ent (qc::ad_spawn_devmarker(self->origin));
		}
		// setorigin(ad_debugent3, trace_endpos);
		QBUILTIN(qb::setorigin, G->ad_debugent3, G->trace_endpos);
	}
	// ad_tr_result = ad_TRUE;
	ad_tr_result = G->TRUE_;
	// if (ad_tr_line_x + ad_tr_line_y + ad_tr_line_z == 3) ad_tr_result = ad_FALSE;
	if (((ad_tr_line.x + ad_tr_line.y) + ad_tr_line.z) == 3.0f)
	{
		ad_tr_result = G->cVR_OffHand;
		// else if (ad_tr_line_x) {
	}
	else if (ad_tr_line.x != 0.0f)
	{
		// if (ad_tr_leftmon || ad_tr_rightmon) ad_tr_result = ad_TRUE;
		if (ad_tr_leftmon || ad_tr_rightmon)
		{
			ad_tr_result = G->TRUE_;
			// else if (self.ad_classtype == ad_CT_MONDCROSS) {
		}
		else if (self->ad_classtype == G->ad_CT_MONDCROSS)
		{
			// if (ad_tr_line_y == 0 && ad_tr_line_z == 1) ad_tr_result = ad_FALSE;
			if ((ad_tr_line.y == 0.0f) && (ad_tr_line.z == 1.0f))
			{
				ad_tr_result = G->cVR_OffHand;
			}
			// else if (ad_tr_line_y + ad_tr_line_z == 1) ad_tr_result = ad_FALSE;
		}
		else if ((ad_tr_line.y + ad_tr_line.z) == 1.0f)
		{
			ad_tr_result = G->cVR_OffHand;
		}
		// if (self.ad_debuglvl) {
	}
	if (self->ad_debuglvl != 0.0f)
	{
		// dprint("Trace ("); dprint(ftos(ad_tr_line_x));
		QBUILTIN(qb::dprint, QSTR(67601, "Trace ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, ad_tr_line.x));
		// dprint(" "); dprint(ftos(ad_tr_line_y));
		QBUILTIN(qb::dprint, QSTR(53739, " "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, ad_tr_line.y));
		// dprint(" "); dprint(ftos(ad_tr_line_z));
		QBUILTIN(qb::dprint, QSTR(53739, " "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, ad_tr_line.z));
		// dprint(") Ent ("); dprint(ftos(ad_tr_leftmon));
		QBUILTIN(qb::dprint, QSTR(67602, ") Ent ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, ad_tr_leftmon));
		// dprint(" "); dprint(ftos(ad_tr_rightmon));
		QBUILTIN(qb::dprint, QSTR(53739, " "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, ad_tr_rightmon));
		// dprint(") = ("); dprint(ftos(ad_tr_result));
		QBUILTIN(qb::dprint, QSTR(67603, ") = ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, ad_tr_result));
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// return ad_tr_result;
	return ad_tr_result;
}

// ad/ad_ai_subs.qc:252
float ad_infront (int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_infront, 2);
	const Ent self = game::self ();
	float ad_dot;
	glm::vec3 ad_vec;
	// makevectors (self.angles); // sets v_forward, etc globals
	QBUILTIN(qb::makevectors, self->angles);
	// ad_vec = normalize (ad_targ.origin - self.origin);
	ad_vec = qbi::normalize(E(ad_targ)->origin - self->origin);
	// ad_dot = ad_vec * v_forward;
	ad_dot = qdot(ad_vec, G->v_forward);
	// if ( ad_dot > 0.3) return ad_TRUE;
	if (ad_dot > 0.300000012f)
	{
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_ai_subs.qc:270
float ad_range (int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_range, 6);
	const Ent self = game::self ();
	float ad_r;
	glm::vec3 ad_spot1, ad_spot2, v0;
	// ad_spot1 = self.origin + self.view_ofs;
	ad_spot1 = self->origin + self->view_ofs;
	// ad_spot2 = ad_targ.origin + VR_AD_ViewOfs(ad_targ);
	v0 = E(ad_targ)->origin;
	ad_spot2 = v0 + qc::VR_AD_ViewOfs(ad_targ);
	// ad_r = vlen (ad_spot1 - ad_spot2);
	ad_r = qbi::vlen(ad_spot1 - ad_spot2);
	// if (ad_r < ad_MON_RANGE_MELEE) return ad_RANGE_MELEE;  // <120 = MELEE
	if (ad_r < G->TOOCLOSE_CHARMER_DISTANCE_)
	{
		return 0.0f;
	}
	// else if (ad_r < ad_MON_RANGE_NEAR) return ad_RANGE_NEAR;  // <500 = NEAR
	if (ad_r < G->VR_SHOVE_FRICTION_)
	{
		return G->TRUE_;
	}
	// else if (ad_r < ad_MON_RANGE_MID) return ad_RANGE_MID;  // <1000 = MID
	if (ad_r < G->VR_DUMMY_HEALTH_)
	{
		return G->VR_ATT_DAGGER_;
	}
	// return ad_RANGE_FAR;                 // >1000 = FAR
	return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
}

// ad/ad_ai_subs.qc:289
float ad_range_distance (int ad_targ, float ad_flat2d)
{
	const FnFrame frame (fnum::ad_range_distance, 6);
	const Ent self = game::self ();
	float ad_r;
	glm::vec3 ad_spot1, ad_spot2, v0;
	// ad_spot1 = self.origin + self.view_ofs;
	ad_spot1 = self->origin + self->view_ofs;
	// ad_spot2 = ad_targ.origin + VR_AD_ViewOfs(ad_targ);
	v0 = E(ad_targ)->origin;
	ad_spot2 = v0 + qc::VR_AD_ViewOfs(ad_targ);
	// if (ad_flat2d) { ad_spot1_z = ad_spot2_z = 0; }
	if (ad_flat2d != 0.0f)
	{
		ad_spot2.z = 0.0f;
		ad_spot1.z = 0.0f;
	}
	// ad_r = vlen (ad_spot1 - ad_spot2);
	ad_r = qbi::vlen(ad_spot1 - ad_spot2);
	// return ad_r;
	return ad_r;
}

// ad/ad_ai_subs.qc:307
float ad_rangeattack_check (int ad_source, int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rangeattack_check, 6);
	float ad_r;
	glm::vec3 ad_spot1, ad_spot2, v0;
	// ad_spot1 = ad_source.origin + ad_source.view_ofs;
	ad_spot1 = E(ad_source)->origin + E(ad_source)->view_ofs;
	// ad_spot2 = ad_targ.origin + VR_AD_ViewOfs(ad_targ);
	v0 = E(ad_targ)->origin;
	ad_spot2 = v0 + qc::VR_AD_ViewOfs(ad_targ);
	// ad_r = vlen(ad_spot1 - ad_spot2);
	ad_r = qbi::vlen(ad_spot1 - ad_spot2);
	// if (ad_r > ad_MON_RANGE_MID) return ad_FALSE;
	if (ad_r > G->VR_DUMMY_HEALTH_)
	{
		return 0.0f;
	}
	// if (!ad_source.ad_th_melee && ad_r < ad_MON_RANGE_MELEE) return ad_TRUE;
	if ((!(E(ad_source)->ad_th_melee)) && (ad_r < G->TOOCLOSE_CHARMER_DISTANCE_))
	{
		return G->TRUE_;
	}
	// traceline (ad_spot1, ad_spot2, ad_FALSE, ad_source); // trace hits monsters (infighting)
	QBUILTIN(qb::traceline, ad_spot1, ad_spot2, G->cVR_OffHand, ad_source);
	// if (trace_ent != ad_targ) return ad_FALSE;  // don't have a clear shot
	if (G->trace_ent.ofs () != ad_targ)
	{
		return 0.0f;
	}
	// if (ad_liquid_alpha == 1 || ad_source.ad_liquidblock) {
	if ((G->ad_liquid_alpha == 1.0f) || E(ad_source)->ad_liquidblock)
	{
		// if (trace_inopen && trace_inwater) return ad_FALSE;
		if (G->trace_inopen && G->trace_inwater)
		{
			return 0.0f;
		}
		// return ad_TRUE;
	}
	return G->TRUE_;
}

// ad/ad_ai_subs.qc:343
float ad_targangle (int ad_source, int ad_targ, float ad_offset, float ad_reverse)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_targangle, 2);
	float ad_targ_dir, ad_targ_ang;
	// if (ad_reverse) ad_targ_dir = vectoyaw(ad_source.origin - ad_targ.origin);
	if (ad_reverse != 0.0f)
	{
		ad_targ_dir = QBUILTINF(qb::vectoyaw, E(ad_source)->origin - E(ad_targ)->origin);
		// else ad_targ_dir = vectoyaw(ad_targ.origin - ad_source.origin);
	}
	else
	{
		ad_targ_dir = QBUILTINF(qb::vectoyaw, E(ad_targ)->origin - E(ad_source)->origin);
		// ad_targ_ang = ad_anglemod( (ad_source.angles_y - ad_targ_dir) + ad_offset );
	}
	ad_targ_ang = qc::ad_anglemod((E(ad_source)->angles.y - ad_targ_dir) + ad_offset);
	// return ad_targ_ang;
	return ad_targ_ang;
}

// ad/ad_ai_subs.qc:357
float ad_viewangle (glm::vec3 ad_source, glm::vec3 ad_targ, float ad_offset, float ad_reverse, float ad_dst_ang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_viewangle, 2);
	float ad_targ_dir, ad_targ_ang;
	// if (ad_reverse) ad_targ_dir = vectoyaw(ad_source - ad_targ);
	if (ad_reverse != 0.0f)
	{
		ad_targ_dir = QBUILTINF(qb::vectoyaw, ad_source - ad_targ);
		// else ad_targ_dir = vectoyaw(ad_targ - ad_source);
	}
	else
	{
		ad_targ_dir = QBUILTINF(qb::vectoyaw, ad_targ - ad_source);
		// ad_targ_ang = ad_anglemod( (ad_dst_ang - ad_targ_dir) + ad_offset );
	}
	ad_targ_ang = qc::ad_anglemod((ad_dst_ang - ad_targ_dir) + ad_offset);
	// return ad_targ_ang;
	return ad_targ_ang;
}

// ad/ad_ai_subs.qc:374
float ad_targzone (int ad_source, int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_targzone, 5);
	float ad_target_ang;
	// ad_target_ang = ad_targangle(ad_source, ad_targ, 45, ad_TRUE);
	ad_target_ang = qc::ad_targangle(ad_source, ad_targ, 45.0f, G->TRUE_);
	// if (ad_target_ang > 270) return ad_TARGET_RIGHT;
	if (ad_target_ang > 270.0f)
	{
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// else if (ad_target_ang > 180) return ad_TARGET_FRONT;
	if (ad_target_ang > 180.0f)
	{
		return G->VR_ATT_DAGGER_;
	}
	// else if (ad_target_ang > 90) return ad_TARGET_LEFT;
	if (ad_target_ang > 90.0f)
	{
		return G->TRUE_;
	}
	// else return ad_TARGET_BACK;
	return 0.0f;
}

// ad/ad_ai_subs.qc:393
void ad_HuntTarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_HuntTarget, 3);
	const Ent self = game::self ();
	// if (self.health < 1) return; // Dead monsters don't hunt!
	if (self->health < 1.0f)
	{
		return;
	}
	// self.oldorigin = self.origin; // Save origin
	self.set (&qfields::oldorigin, self->origin);
	// self.goalentity = self.enemy; // Focus on enemy
	self.set (&qfields::goalentity, self->enemy);
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
	QBUILTIN(qb::vectoyaw, E(self->enemy)->origin - self->origin);
	self.set (&qfields::ideal_yaw, F(OFS_RETURN));
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = self.ad_th_run;
	self.set (&qfields::think, self->ad_th_run);
	// if (!self.ad_attack_instant) ad_SUB_AttackFinished (1);
	if (!QI(self->ad_attack_instant))
	{
		qc::ad_SUB_AttackFinished(1.0f);
	}
	// };
}

// ad/ad_ai_subs.qc:414
void ad_FoundTarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_FoundTarget, 3);
	const Ent self = game::self ();
	float t0;
	int t1;
	// if (self.health < 1) return ad_FALSE; // Dead monsters don't hunt!
	if (self->health < 1.0f)
	{
		I(OFS_RETURN) = I(616); return;
	}
	// VR_AD_StealthHostile();
	qc::VR_AD_StealthHostile();
	// if (self.ad_liquidblock == ad_TRUE && self.ad_th_missile)
	t1 = self->ad_th_missile.num ();
	if ((self->ad_liquidblock == G->TRUE_) && QF(t1))
	{
		// self.ad_liquidblock = ad_FALSE;
		self.set (&qfields::ad_liquidblock, 0.0f);
	}
	// if (self.ad_sightgroup != "") {
	if (QI(QCPP_SNE(self->ad_sightgroup, QSTR(53425, ""))))
	{
		// if (self.enemy.health > 0 && self.enemy.takedamage > ad_DAMAGE_NO) {
		t0 = E(self->enemy)->health > 0.0f;
		if (QI(t0))
		{
			t1 = QI(E(self->enemy)->takedamage > G->cVR_OffHand);
		}
		if (!(t0 && QF(t1))) goto s470535;
		// ad_sightgroup_entity = self;  // Highlight target for others
		G->ad_sightgroup_entity = G->self;
		// ad_sightgroup_entity_time = time; // reset wakeup timer
		G->ad_sightgroup_entity_time = G->time;
		// if (self.enemy.flags & ad_FL_CLIENT) ad_monster_sightsound();
		if ((float)((int)E(self->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			qc::ad_monster_sightsound();
		}
		// ad_HuntTarget ();     // Keep running after enemy
		qc::ad_HuntTarget();
		// return;
		QCPP_DONE(); return;
	}
	// if (self.enemy.flags & ad_FL_CLIENT) {
	if ((float)((int)E(self->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// ad_sight_entity = self;   // angry monster for others
		G->ad_sight_entity = G->self;
		// ad_sight_entity_time = time;  // reset wakeup timer
		G->ad_sight_entity_time = G->time;
	}
	// if (self.ad_sighttarget != "") {
s470535:
	if (QI(QCPP_SNE(self->ad_sighttarget, QSTR(53425, ""))))
	{
		// if (self.enemy.targetname == self.ad_sighttarget) {
		if (QCPP_SEQ(E(self->enemy)->targetname, self->ad_sighttarget))
		{
			// self.ad_oldenemy = find(world, targetname, self.ad_sighttarget);
			QBUILTIN(qb::find, G->world, fld::targetname, self->ad_sighttarget.bits ());
			self.set (&qfields::ad_oldenemy, Ent (I(OFS_RETURN)));
			// if (self.ad_oldenemy.health > 0) {
			if (E(self->ad_oldenemy)->health > 0.0f)
			{
				// if (self.ad_oldenemy.takedamage > ad_DAMAGE_NO) {
				if (E(self->ad_oldenemy)->takedamage > G->cVR_OffHand)
				{
					// ad_sight_entity = self.enemy;  // Highlight target for others
					G->ad_sight_entity = self->enemy;
					// ad_sight_entity_time = time;  // reset wakeup timer
					G->ad_sight_entity_time = G->time;
					// ad_monster_sightsound();   // Always make wakeup noise!
					qc::ad_monster_sightsound();
				}
				// self.ad_oldenemy = world;
			}
			self.set (&qfields::ad_oldenemy, G->world);
		}
		// self.ad_show_hostile = time + 1;  // wake up other monsters
	}
	self.set (&qfields::ad_show_hostile, G->time + 1.0f);
	// if (self.enemy.flags & ad_FL_CLIENT) ad_monster_sightsound();
	if ((float)((int)E(self->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		qc::ad_monster_sightsound();
	}
	// ad_HuntTarget ();      // Keep running after enemy
	qc::ad_HuntTarget();
	// };
	QCPP_DONE(); return;
}

// ad/ad_ai_subs.qc:481
void ad_FoundHuntTarget (float ad_wakeupothers)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_FoundHuntTarget, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.health < 1) return; // Dead monsters don't hunt!
	if (self->health < 1.0f)
	{
		return;
	}
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (ad_check_passivestate_switch(self)) return;
	t0 = qc::ad_check_passivestate_switch(G->self.ofs ()) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// VR_AD_StealthHostile();
	qc::VR_AD_StealthHostile();
	// if (self.ad_liquidblock == ad_TRUE && self.ad_th_missile)
	if ((self->ad_liquidblock == G->TRUE_) && self->ad_th_missile.bits ())
	{
		// self.ad_liquidblock = ad_FALSE;
		self.set (&qfields::ad_liquidblock, 0.0f);
	}
	// if (self.enemy.flags & ad_FL_CLIENT && ad_wakeupothers == ad_TRUE) {
	t0 = (float)((int)E(self->enemy)->flags & (int)G->FL_CLIENT_);
	if (t0 && (ad_wakeupothers == G->TRUE_))
	{
		// if (self.ad_sightgroup != "") {
		if (QI(QCPP_SNE(self->ad_sightgroup, QSTR(53425, ""))))
		{
			// ad_sightgroup_entity = self;  // Angry monster for others
			G->ad_sightgroup_entity = G->self;
			// ad_sightgroup_entity_time = time; // reset wakeup timer
			G->ad_sightgroup_entity_time = G->time;
			// else {
			// ad_sight_entity = self;  // Angry monster for others
		}
		else
		{
			G->ad_sight_entity = G->self;
			// ad_sight_entity_time = time; // reset wakeup timer
			G->ad_sight_entity_time = G->time;
			// self.ad_show_hostile = time + 1;  // wake up other monsters
		}
	}
	self.set (&qfields::ad_show_hostile, G->time + 1.0f);
	// self.oldorigin = self.origin;  // Save origin
	self.set (&qfields::oldorigin, self->origin);
	// self.goalentity = self.enemy;  // Focus on enemy
	self.set (&qfields::goalentity, self->enemy);
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
	QBUILTIN(qb::vectoyaw, E(self->enemy)->origin - self->origin);
	self.set (&qfields::ideal_yaw, F(OFS_RETURN));
	// ad_SUB_AttackFinished (1);    // wait a while before first attack
	qc::ad_SUB_AttackFinished(1.0f);
	// };
}

// ad/ad_ai_subs.qc:518
float ad_FindTarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_FindTarget, 3);
	const Ent self = game::self ();
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int ad_client, ad_playtarg;
	// if (self.health < 1) return ad_FALSE; // Dead monsters don't hunt!
	if (self->health < 1.0f)
	{
		return 0.0f;
	}
	// if (ad_intermission_running > 0) return ad_FALSE;
	if (G->ad_intermission_running > 0.0f)
	{
		return 0.0f;
	}
	// if (ad_cinematic_running > 0) return ad_FALSE;
	if (G->ad_cinematic_running > 0.0f)
	{
		return 0.0f;
	}
	// self.ad_enemyexit = ad_FALSE;
	self.set (&qfields::ad_enemyexit, 0.0f);
	// if (VR_AD_StealthTick()) return ad_TRUE;
	t0 = qc::VR_AD_StealthTick() != 0.0f;
	if (QI(t0))
	{
		return G->TRUE_;
	}
	// if (self.ad_sighttarget != "") {
	if (QI(QCPP_SNE(self->ad_sighttarget, QSTR(53425, ""))))
	{
		// if (ad_sight_entity.targetname == self.ad_sighttarget) {
		t1 = self->ad_sighttarget.id ();
		if (QCPP_SEQ(E(G->ad_sight_entity)->targetname, t1))
		{
			// if (ad_sight_entity.health < 0) self.ad_sighttarget = "";
			if (E(G->ad_sight_entity)->health < 0.0f)
			{
				self.set (&qfields::ad_sighttarget, game::Str (QSTR(53425, "")));
				// else {
				// if (self.enemy.ad_classtype == ad_CT_ENEMYTARGET) ad_SUB_switchEnemyTarget();
			}
			else
			{
				if (E(self->enemy)->ad_classtype == G->VR_GRENSHOT_KNOCK_MIN_)
				{
					qc::ad_SUB_switchEnemyTarget();
				}
				// self.enemy = ad_sight_entity; // Switch to new enemy
				self.set (&qfields::enemy, G->ad_sight_entity);
				// self.ad_passive_state = ad_MON_PASSIVESTATE_OFF;
				self.set (&qfields::ad_passive_state, 0.0f);
				// ad_FoundTarget ();    // Run+turn towards new enemy
				qc::ad_FoundTarget();
				// return ad_TRUE;
				return G->TRUE_;
				// if (self.ad_sightgroup != "") {
			}
		}
	}
	if (QI(QCPP_SNE(self->ad_sightgroup, QSTR(53425, ""))))
	{
		// if (ad_sightgroup_entity_time >= time - 0.1) {
		if (G->ad_sightgroup_entity_time >= (G->time - 0.100000001f))
		{
			// if (self.ad_sightgroup == ad_sightgroup_entity.ad_sightgroup) {
			t1 = E(G->ad_sightgroup_entity)->ad_sightgroup.id ();
			if (QCPP_SEQ(self->ad_sightgroup, t1))
			{
				// self.enemy = ad_sightgroup_entity.enemy; // Monster who wokeup
				self.set (&qfields::enemy, E(G->ad_sightgroup_entity)->enemy);
				// self.ad_passive_state = ad_MON_PASSIVESTATE_OFF;
				self.set (&qfields::ad_passive_state, 0.0f);
				// ad_FoundTarget ();       // Run+turn at new enemy
				qc::ad_FoundTarget();
				// return ad_TRUE;
				return G->TRUE_;
			}
			// if (ad_check_passivestate_switch(self)) return ad_FALSE;
		}
	}
	t0 = qc::ad_check_passivestate_switch(G->self.ofs ()) != 0.0f;
	if (QI(t0))
	{
		return 0.0f;
	}
	// if (ad_sight_entity_time >= time - 0.1 && !(self.spawnflags & ad_MON_AMBUSH) ) {
	t0 = G->ad_sight_entity_time >= (G->time - 0.100000001f);
	if (QI(t0))
	{
		t1 = QI(!(float)((int)self->spawnflags & (int)G->TRUE_));
	}
	if (t0 && QF(t1))
	{
		// ad_client = ad_sight_entity;  // Global variable
		ad_client = G->ad_sight_entity.ofs ();
		// if (ad_client.enemy == self.enemy) return ad_TRUE;
		if (!(E(ad_client)->enemy == self->enemy)) goto s470708;
		return G->TRUE_;
	}
	// ad_client = checkclient (); // Find a client in current PVS
	ad_client = QBUILTINI(qb::checkclient);
	// if (!ad_client) return ad_FALSE; // If no client found, return
	if (!ad_client)
	{
		return 0.0f;
	}
	// if (ad_client.flags & ad_FL_CLIENT) ad_playtarg = ad_client;
s470708:
	if ((float)((int)E(ad_client)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		ad_playtarg = ad_client;
		// else {
		// if (ad_client.enemy) ad_playtarg = ad_client;
	}
	else if (E(ad_client)->enemy)
	{
		ad_playtarg = ad_client;
		// else ad_playtarg = find(world,targetname,"player");
	}
	else
	{
		ad_playtarg = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(53483, "player"));
		// if (ad_client == self.enemy) return ad_FALSE;
	}
	if (ad_client == self->enemy.ofs ())
	{
		return 0.0f;
	}
	// if (ad_playtarg.flags & ad_FL_NOTARGET) return ad_FALSE;
	if ((float)((int)E(ad_playtarg)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		return 0.0f;
	}
	// if (ad_playtarg.items & ad_IT_INVISIBILITY && self.ad_bossflag == ad_FALSE) return ad_FALSE;
	t0 = (float)((int)E(ad_playtarg)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI(self->ad_bossflag == G->cVR_OffHand);
	}
	if (t0 && QF(t1))
	{
		return 0.0f;
	}
	// if (VR_AD_StealthSight(ad_client)) return VR_AD_StealthSee(ad_client);
	t0 = qc::VR_AD_StealthSight(ad_client) != 0.0f;
	if (QI(t0))
	{
		return qc::VR_AD_StealthSee(ad_client);
	}
	// ad_enemy_range = ad_range (ad_client);
	G->ad_enemy_range = qc::ad_range(ad_client);
	// if (ad_enemy_range == ad_RANGE_FAR && !self.ad_attack_sniper) return ad_FALSE;
	t0 = G->ad_enemy_range == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (QI(t0))
	{
		t1 = QI(!self->ad_attack_sniper);
	}
	if (t0 && QF(t1))
	{
		return 0.0f;
	}
	// ad_enemy_vis = ad_visible(ad_client);
	G->ad_enemy_vis = qc::ad_visible(ad_client);
	// if (!ad_enemy_vis) return ad_FALSE;
	if (!QI(G->ad_enemy_vis))
	{
		return 0.0f;
	}
	// if (ad_enemy_range == ad_RANGE_NEAR) {
	if (G->ad_enemy_range == G->TRUE_)
	{
		// if (ad_client.ad_show_hostile < time) {
		if (!(E(ad_client)->ad_show_hostile < G->time)) goto s470789;
		// if (self.ad_sight_nofront == ad_FALSE && !ad_infront (ad_client))
		t0 = self->ad_sight_nofront == G->cVR_OffHand;
		if (QI(t0))
		{
			t1 = QI(!qc::ad_infront(ad_client));
		}
		if (!(t0 && QF(t1))) goto s470789;
		// return ad_FALSE;
		return 0.0f;
	}
	// else if (ad_enemy_range > ad_RANGE_NEAR) {
	if (G->ad_enemy_range > G->TRUE_)
	{
		// if (self.ad_sight_nofront == ad_FALSE && !ad_infront (ad_client))
		t0 = self->ad_sight_nofront == G->cVR_OffHand;
		if (QI(t0))
		{
			t1 = QI(!qc::ad_infront(ad_client));
		}
		if (t0 && QF(t1))
		{
			// return ad_FALSE;
			return 0.0f;
		}
		// self.enemy = ad_client;
	}
s470789:
	self.set (&qfields::enemy, Ent (ad_client));
	// if ( !(ad_client.flags & ad_FL_CLIENT) ) {
	if (!QI((float)((int)E(ad_client)->flags & (int)G->FL_CLIENT_)))
	{
		// self.enemy = self.enemy.enemy;
		self.set (&qfields::enemy, E(self->enemy)->enemy);
		// if ( !(ad_client.enemy.flags & ad_FL_CLIENT) ) {
		if (!QI((float)((int)E(E(ad_client)->enemy)->flags & (int)G->FL_CLIENT_)))
		{
			// self.enemy = world;
			self.set (&qfields::enemy, G->world);
			// return ad_FALSE;
			return 0.0f;
		}
		// ad_FoundTarget ();   // Run+turn towards new enemy
	}
	qc::ad_FoundTarget();
	// return ad_TRUE;   // stop previous routine got a target
	return G->TRUE_;
}

// ad/ad_ai_subs.qc:676
void ad_ai_face ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_face, 3);
	const Ent self = game::self ();
	// if (self.health < 1) return;// Unusual check, caught elsewhere
	if (self->health < 1.0f)
	{
		return;
	}
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
	QBUILTIN(qb::vectoyaw, E(self->enemy)->origin - self->origin);
	self.set (&qfields::ideal_yaw, F(OFS_RETURN));
	// ChangeYaw ();     // Done in code
	QBUILTIN(qb::ChangeYaw);
	// };
}

// ad/ad_ai_subs.qc:686
void ad_ai_forward (float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_forward, 4);
	const Ent self = game::self ();
	glm::vec3 ad_before;
	// local vector ad_before = self.origin; // QVR: (VR_MeleeSpace_Step: fight.qc)
	ad_before = self->origin;
	// ad_walkmove (self.angles_y, ad_dist);
	qc::ad_walkmove(self->angles.y, ad_dist);
	// if (time - self.vr_melee_time < 0.25) { self.vr_melee_time = time; VR_MeleeSpace_Step(ad_before); } // QVR: a step in a swing
	if ((G->time - self->vr_melee_time) < 0.25f)
	{
		self.set (&qfields::vr_melee_time, G->time);
		qc::VR_MeleeSpace_Step(ad_before);
	}
	// };
}

// ad/ad_ai_subs.qc:696
void ad_ai_faceforward (float ad_dist)
{
	const FnFrame frame (fnum::ad_ai_faceforward, 1);
	const Ent self = game::self ();
	// ad_ai_face();
	qc::ad_ai_face();
	// ad_walkmove (self.angles_y, ad_dist);
	qc::ad_walkmove(self->angles.y, ad_dist);
	// };
}

// ad/ad_ai_subs.qc:705
void ad_ai_back (float ad_dist)
{
	const FnFrame frame (fnum::ad_ai_back, 4);
	const Ent self = game::self ();
	// ad_walkmove ( (self.angles_y+180), ad_dist);
	qc::ad_walkmove(self->angles.y + 180.0f, ad_dist);
	// };
}

// ad/ad_ai_subs.qc:710
void ad_ai_backface (float ad_dist)
{
	const FnFrame frame (fnum::ad_ai_backface, 1);
	// ad_ai_face();
	qc::ad_ai_face();
	// ad_ai_back(ad_dist);
	qc::ad_ai_back(ad_dist);
	// };
}

// ad/ad_ai_subs.qc:719
void ad_ai_pain (float ad_dist)
{
	const FnFrame frame (fnum::ad_ai_pain, 2);
	// ad_ai_back (ad_dist);
	qc::ad_ai_back(ad_dist);
	// };
}

// ad/ad_ai_subs.qc:727
void ad_ai_painforward (float ad_dist)
{
	const FnFrame frame (fnum::ad_ai_painforward, 3);
	const Ent self = game::self ();
	// ad_walkmove (self.angles_y, ad_dist);
	qc::ad_walkmove(self->angles.y, ad_dist);
	// };
}

// ad/ad_ai_subs.qc:737
void ad_ai_turn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_turn, 1);
	bool t0;
	// if (ad_FindTarget ()) return;
	t0 = qc::ad_FindTarget() != 0.0f;
	if (t0)
	{
		return;
	}
	// ChangeYaw ();   // Code function
	QBUILTIN(qb::ChangeYaw);
	// };
}

// ad/ad_ai_subs.qc:747
float ad_FacingIdeal ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_FacingIdeal, 4);
	const Ent self = game::self ();
	float ad_delta;
	// ad_delta = ad_anglemod(self.angles_y - self.ideal_yaw);
	ad_delta = qc::ad_anglemod(self->angles.y - self->ideal_yaw);
	// if (ad_delta > 45 && ad_delta < 315) return ad_FALSE;
	if ((ad_delta > 45.0f) && (ad_delta < 315.0f))
	{
		return 0.0f;
	}
	// else return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_ai_subs.qc:759
float ad_ai_trackenemy ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_trackenemy, 2);
	const Ent self = game::self ();
	float t0;
	// if (ad_visible(self.enemy)) {
	t0 = qc::ad_visible(QI(self->enemy.bits ())) != 0.0f;
	if (QI(t0))
	{
		// self.ad_attack_track = ad_SUB_orgEnemyTarget();
		QSETV(OFS_RETURN, qc::ad_SUB_orgEnemyTarget());
		self.set (&qfields::ad_attack_track, QV(OFS_RETURN));
		// ad_ai_face();
		qc::ad_ai_face();
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_ai_subs.qc:772
void ad_ai_resetangles ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_resetangles, 5);
	// self.angles_x = self.angles_z = 0;
	QSETF(G->self, fld::angles_z, 470881, 0.0f);
	QSETF(G->self, fld::angles_x, 470883, 0.0f);
	// };
}

// ad/ad_ai_subs.qc:785
void ad_ai_charge (float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_charge, 3);
	const Ent self = game::self ();
	glm::vec3 ad_before;
	// self.vr_melee_time = time; // QVR: kept out of the player's head meanwhile (vr_enemy_melee_space)
	self.set (&qfields::vr_melee_time, G->time);
	// VR_MeleeArc_TurnBegin(); // AD support: melee arc: the swing's turn held, ai_face's and movetogoal's step's (fight.qc)
	qc::VR_MeleeArc_TurnBegin();
	// ad_ai_face ();
	qc::ad_ai_face();
	// local vector ad_before = self.origin; // QVR: (VR_MeleeSpace_Step: fight.qc)
	ad_before = self->origin;
	// ad_movetogoal (ad_dist);
	qc::ad_movetogoal(ad_dist);
	// VR_MeleeArc_TurnEnd(); // AD support: (melee arc)
	qc::VR_MeleeArc_TurnEnd();
	// VR_MeleeSpace_Step(ad_before);
	qc::VR_MeleeSpace_Step(ad_before);
	// };
}

// ad/ad_ai_subs.qc:799
void ad_ai_chargenoturn (float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_chargenoturn, 4);
	const Ent self = game::self ();
	glm::vec3 ad_before;
	// self.vr_melee_time = time; // QVR: kept out of the player's head meanwhile (vr_enemy_melee_space)
	self.set (&qfields::vr_melee_time, G->time);
	// local vector ad_before = self.origin;
	ad_before = self->origin;
	// VR_MeleeArc_TurnBegin(); // AD support: melee arc: movetogoal's step turns it too (fight.qc)
	qc::VR_MeleeArc_TurnBegin();
	// ad_movetogoal (ad_dist);
	qc::ad_movetogoal(ad_dist);
	// VR_MeleeArc_TurnEnd(); // AD support: (melee arc)
	qc::VR_MeleeArc_TurnEnd();
	// VR_MeleeSpace_Step(ad_before);
	qc::VR_MeleeSpace_Step(ad_before);
	// };
}

// ad/ad_ai_subs.qc:812
void ad_ai_charge_side ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_charge_side, 7);
	const Ent self = game::self ();
	float ad_heading;
	glm::vec3 ad_dtemp;
	// self.vr_melee_time = time; // QVR: kept out of the player's head meanwhile (vr_enemy_melee_space)
	self.set (&qfields::vr_melee_time, G->time);
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
	QBUILTIN(qb::vectoyaw, E(self->enemy)->origin - self->origin);
	self.set (&qfields::ideal_yaw, F(OFS_RETURN));
	// VR_MeleeArc_TurnBegin(); ChangeYaw (); VR_MeleeArc_TurnEnd(); // AD support: melee arc: the swing's turn held (fight.qc)
	qc::VR_MeleeArc_TurnBegin();
	QBUILTIN(qb::ChangeYaw);
	qc::VR_MeleeArc_TurnEnd();
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_dtemp = self.enemy.origin - (30 * v_right);
	ad_dtemp = E(self->enemy)->origin - (30.0f * G->v_right);
	// ad_heading = vectoyaw(ad_dtemp - self.origin);
	ad_heading = QBUILTINF(qb::vectoyaw, ad_dtemp - self->origin);
	// ad_dtemp = self.origin; // QVR: (VR_MeleeSpace_Step: fight.qc)
	ad_dtemp = self->origin;
	// ad_walkmove(ad_heading, 20);
	qc::ad_walkmove(ad_heading, 20.0f);
	// VR_MeleeSpace_Step(ad_dtemp);
	qc::VR_MeleeSpace_Step(ad_dtemp);
	// };
}

// ad/ad_ai_subs.qc:834
void ad_ai_charge_front ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_charge_front, 3);
	const Ent self = game::self ();
	float ad_heading;
	glm::vec3 ad_before;
	// self.vr_melee_time = time; // QVR: kept out of the player's head meanwhile (vr_enemy_melee_space)
	self.set (&qfields::vr_melee_time, G->time);
	// VR_MeleeArc_TurnBegin(); ad_ai_face(); VR_MeleeArc_TurnEnd(); // AD support: melee arc: the swing's turn held (fight.qc)   // Turn towards enemy first
	qc::VR_MeleeArc_TurnBegin();
	qc::ad_ai_face();
	qc::VR_MeleeArc_TurnEnd();
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_heading = vectoyaw(self.enemy.origin - self.origin);
	ad_heading = QBUILTINF(qb::vectoyaw, E(self->enemy)->origin - self->origin);
	// local vector ad_before = self.origin; // QVR: (VR_MeleeSpace_Step: fight.qc)
	ad_before = self->origin;
	// ad_walkmove(ad_heading, 10);
	qc::ad_walkmove(ad_heading, 10.0f);
	// VR_MeleeSpace_Step(ad_before);
	qc::VR_MeleeSpace_Step(ad_before);
	// };
}

// ad/ad_ai_subs.qc:853
void ad_ai_run_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_run_melee, 3);
	int t0;
	// self.ideal_yaw = ad_enemy_yaw;  // This is defined in ai_run
	game::self ().set (&qfields::ideal_yaw, G->ad_enemy_yaw);
	// ChangeYaw ();     // Code function
	QBUILTIN(qb::ChangeYaw);
	// if (ad_FacingIdeal()) {
	t0 = QI(qc::ad_FacingIdeal() != 0.0f);
	if (t0)
	{
		// self.ad_th_melee ();
		QCALLD(E(G->self)->ad_th_melee);
		// self.ad_attack_state = ad_AS_STRAIGHT;
		game::self ().set (&qfields::ad_attack_state, G->TRUE_);
	}
	// };
}

// ad/ad_ai_subs.qc:871
void ad_ai_run_missile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_run_missile, 3);
	int t0;
	// self.ideal_yaw = ad_enemy_yaw;  // This is defined in ai_run
	game::self ().set (&qfields::ideal_yaw, G->ad_enemy_yaw);
	// ChangeYaw ();     // Code function
	QBUILTIN(qb::ChangeYaw);
	// if (ad_FacingIdeal()) {
	t0 = QI(qc::ad_FacingIdeal() != 0.0f);
	if (t0)
	{
		// self.ad_th_missile ();
		QCALLD(E(G->self)->ad_th_missile);
		// self.ad_attack_state = ad_AS_STRAIGHT;
		game::self ().set (&qfields::ad_attack_state, G->TRUE_);
	}
	// };
}

// ad/ad_ai_subs.qc:889
void ad_ai_run_jump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_run_jump, 3);
	int t0;
	// self.ideal_yaw = ad_enemy_yaw;  // This is defined in ai_run
	game::self ().set (&qfields::ideal_yaw, G->ad_enemy_yaw);
	// ChangeYaw ();     // Code function
	QBUILTIN(qb::ChangeYaw);
	// if (ad_FacingIdeal()) {
	t0 = QI(qc::ad_FacingIdeal() != 0.0f);
	if (t0)
	{
		// self.ad_th_jump ();
		QCALLD(E(G->self)->ad_th_jump);
		// self.ad_attack_state = ad_AS_STRAIGHT;
		game::self ().set (&qfields::ad_attack_state, G->TRUE_);
	}
	// };
}

// ad/ad_ai_subs.qc:907
void ad_ai_run_slide (float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_run_slide, 5);
	const Ent self = game::self ();
	float ad_ofs;
	int t0;
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
	QBUILTIN(qb::vectoyaw, E(self->enemy)->origin - self->origin);
	self.set (&qfields::ideal_yaw, F(OFS_RETURN));
	// ChangeYaw ();      // Code function
	QBUILTIN(qb::ChangeYaw);
	// if (self.lefty > 0) ad_ofs = 90;
	if (self->lefty > 0.0f)
	{
		ad_ofs = 90.0f;
		// else ad_ofs = -90;
	}
	else
	{
		ad_ofs = -90.0f;
		// if (ad_walkmove (self.ideal_yaw + ad_ofs, ad_dist)) return;
	}
	t0 = QI(qc::ad_walkmove(self->ideal_yaw + ad_ofs, ad_dist) != 0.0f);
	if (t0)
	{
		return;
	}
	// self.lefty = rint(1 - self.lefty);
	F(OFS_RETURN) = qbi::rint(1.0f - self->lefty);
	self.set (&qfields::lefty, F(OFS_RETURN));
	// if (ad_walkmove (self.ideal_yaw - ad_ofs, ad_dist)) return;
	t0 = QI(qc::ad_walkmove(self->ideal_yaw - ad_ofs, ad_dist) != 0.0f);
	if (t0)
	{
		return;
	}
	// ad_walkmove (self.ideal_yaw - 180, ad_dist);
	qc::ad_walkmove(self->ideal_yaw - 180.0f, ad_dist);
	// };
}

// ad/ad_ai_subs.qc:933
void ad_ai_run_sidestep (float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_run_sidestep, 3);
	const Ent self = game::self ();
	float ad_ofs, t0, t1;
	// if (self.ad_attack_sidestep < time) {
	if (self->ad_attack_sidestep < G->time)
	{
		// self.ad_attack_sidestep = time + 4 + random()*4;
		t0 = G->time + 4.0f;
		t1 = qbi::random() * 4.0f;
		t0 = t0 + t1;
		self.set (&qfields::ad_attack_sidestep, t0);
		// self.lefty = rint(1 - self.lefty);
		F(OFS_RETURN) = qbi::rint(1.0f - self->lefty);
		self.set (&qfields::lefty, F(OFS_RETURN));
	}
	// if (self.lefty > 0) ad_ofs = 85;
	if (self->lefty > 0.0f)
	{
		ad_ofs = 85.0f;
		// else ad_ofs = -85;
	}
	else
	{
		ad_ofs = -85.0f;
		// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin) + ad_ofs;
	}
	t0 = QBUILTINF(qb::vectoyaw, E(self->enemy)->origin - self->origin) + ad_ofs;
	self.set (&qfields::ideal_yaw, t0);
	// ChangeYaw ();
	QBUILTIN(qb::ChangeYaw);
	// if (ad_walkmove (self.ideal_yaw, ad_dist)) return;
	t0 = qc::ad_walkmove(self->ideal_yaw, ad_dist) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.ad_attack_sidestep = -1;
	self.set (&qfields::ad_attack_sidestep, -1.0f);
	// };
}

// ad/ad_ai_subs.qc:959
void ad_ai_run_backward (float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_run_backward, 5);
	const Ent self = game::self ();
	int t0;
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin) + 180;
	t0 = QI(QBUILTINF(qb::vectoyaw, E(self->enemy)->origin - self->origin) + 180.0f);
	self.set (&qfields::ideal_yaw, QF(t0));
	// ChangeYaw ();
	QBUILTIN(qb::ChangeYaw);
	// if (ad_walkmove (self.ideal_yaw, ad_dist)) return;
	t0 = QI(qc::ad_walkmove(self->ideal_yaw, ad_dist) != 0.0f);
	if (t0)
	{
		return;
	}
	// self.ad_attack_state = ad_AS_SIDESTEP;
	self.set (&qfields::ad_attack_state, G->AID_PLASMA_);
	// };
}

// ad/ad_ai_subs.qc:976
float ad_ai_foundbreakable (int ad_source, int ad_targ, float ad_ignorenoshoot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_foundbreakable, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_targ.ad_classtype == ad_CT_FUNCBREAK || ad_targ.ad_classtype == ad_CT_FUNCBREAKMDL) {
	t0 = E(ad_targ)->ad_classtype == G->ad_CT_FUNCBREAK;
	if (!QI(t0))
	{
		t1 = E(ad_targ)->ad_classtype == G->ad_CT_FUNCBREAKMDL;
	}
	if (t0 || t1)
	{
		// if (ad_source.flags & ad_FL_MONSTER && ad_targ.spawnflags & ad_BREAK_NOMONSTER) return ad_FALSE;
		t0 = (float)((int)E(ad_source)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = (float)((int)E(ad_targ)->spawnflags & (int)G->FL_MONSTER_);
		}
		if (t0 && t1)
		{
			return 0.0f;
		}
		// else if (ad_ignorenoshoot == ad_TRUE) return ad_TRUE;
		if (ad_ignorenoshoot == G->TRUE_)
		{
			return G->TRUE_;
		}
		// else if (ad_targ.ad_brktrigmissile && ad_source.ad_attack_explosive) return ad_TRUE;
		t0 = E(ad_targ)->ad_brktrigmissile;
		if (t0 && E(ad_source)->ad_attack_explosive)
		{
			return G->TRUE_;
		}
		// else if (ad_targ.spawnflags & ad_BREAK_NOSHOOT) return ad_FALSE;
		if ((float)((int)E(ad_targ)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			return 0.0f;
		}
		// else return ad_TRUE;
		return G->TRUE_;
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_ai_subs.qc:1002
float ad_ai_tracebreakable (float ad_tracedist, float ad_traceang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_tracebreakable, 2);
	const Ent self = game::self ();
	float ad_mon_height, t0;
	glm::vec3 ad_spot1, ad_spot2;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_spot1 = self.origin;
	ad_spot1 = self->origin;
	// ad_mon_height = (self.maxs_z - self.mins_z) * ad_traceang;
	ad_mon_height = (self->maxs.z - self->mins.z) * ad_traceang;
	// ad_spot2 = ad_spot1 + (v_forward * ad_tracedist);
	ad_spot2 = ad_spot1 + (G->v_forward * ad_tracedist);
	// traceline (ad_spot1, ad_spot2, ad_FALSE, self);
	QBUILTIN(qb::traceline, ad_spot1, ad_spot2, G->cVR_OffHand, G->self);
	// if (ad_ai_foundbreakable(self, trace_ent, ad_FALSE)) return ad_TRUE;
	t0 = qc::ad_ai_foundbreakable(G->self.ofs (), G->trace_ent.ofs (), G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		return G->TRUE_;
	}
	// ad_spot2 = ad_spot1 + (v_forward * ad_tracedist) + (v_up * ad_mon_height);
	ad_spot2 = (ad_spot1 + (G->v_forward * ad_tracedist)) + (G->v_up * ad_mon_height);
	// traceline (ad_spot1, ad_spot2, ad_FALSE, self);
	QBUILTIN(qb::traceline, ad_spot1, ad_spot2, G->cVR_OffHand, G->self);
	// if (ad_ai_foundbreakable(self, trace_ent, ad_FALSE)) return ad_TRUE;
	t0 = qc::ad_ai_foundbreakable(G->self.ofs (), G->trace_ent.ofs (), G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		return G->TRUE_;
	}
	// ad_spot2 = ad_spot1 + (v_forward * ad_tracedist) - (v_up * ad_mon_height);
	ad_spot2 = (ad_spot1 + (G->v_forward * ad_tracedist)) - (G->v_up * ad_mon_height);
	// traceline (ad_spot1, ad_spot2, ad_FALSE, self);
	QBUILTIN(qb::traceline, ad_spot1, ad_spot2, G->cVR_OffHand, G->self);
	// if (ad_ai_foundbreakable(self, trace_ent, ad_FALSE)) return ad_TRUE;
	t0 = qc::ad_ai_foundbreakable(G->self.ofs (), G->trace_ent.ofs (), G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		return G->TRUE_;
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_ai_subs.qc:1037
float ad_ai_immunebreakable (int ad_source, int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_immunebreakable, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_targ.ad_classtype == ad_CT_FUNCBREAK || ad_targ.ad_classtype == ad_CT_FUNCBREAKMDL) {
	t0 = E(ad_targ)->ad_classtype == G->ad_CT_FUNCBREAK;
	if (!QI(t0))
	{
		t1 = E(ad_targ)->ad_classtype == G->ad_CT_FUNCBREAKMDL;
	}
	if (t0 || t1)
	{
		// if (ad_source.flags & ad_FL_MONSTER && ad_targ.spawnflags & ad_BREAK_NOMONSTER)
		t0 = (float)((int)E(ad_source)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = (float)((int)E(ad_targ)->spawnflags & (int)G->FL_MONSTER_);
		}
		if (!(t0 && t1)) goto s471198;
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else if (ad_targ.ad_classtype == ad_CT_FUNCPUSHABLE) {
	if (E(ad_targ)->ad_classtype == G->ad_CT_FUNCPUSHABLE)
	{
		// if (ad_source.flags & ad_FL_MONSTER && ad_targ.spawnflags & ad_PUSH_NOMONSTER)
		t0 = (float)((int)E(ad_source)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = (float)((int)E(ad_targ)->spawnflags & (int)G->FL_MONSTER_);
		}
		if (t0 && t1)
		{
			// return ad_TRUE;
			return G->TRUE_;
		}
		// return ad_FALSE;
	}
s471198:
	return 0.0f;
}

// ad/ad_ai_subs.qc:1059
void ad_ai_damagebreakable (float ad_brkdmg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_damagebreakable, 1);
	float ad_ldmg, t0, t1;
	// ad_ldmg = (random() + random() + random()) * ad_brkdmg;
	t0 = qbi::random();
	t0 = t0 + qbi::random();
	t0 = t0 + qbi::random();
	ad_ldmg = t0 * ad_brkdmg;
	// if (ad_ai_tracebreakable(ad_BRKTRACE_DIST, ad_BRKTRACE_ANG)) {
	t0 = qc::ad_ai_tracebreakable(G->VR_HANDGUARD_MAIN_, G->VR_MELEE_POMMEL_RUN_) != 0.0f;
	if (QI(t0))
	{
		// if (self.flags & ad_FL_MONSTER && trace_ent.ad_brkmondmg > 0)
		t0 = (float)((int)E(G->self)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(G->trace_ent)->ad_brkmondmg > 0.0f;
		}
		if (t0 && t1)
		{
			// ad_ldmg = ad_ldmg * trace_ent.ad_brkmondmg;
			ad_ldmg = ad_ldmg * E(G->trace_ent)->ad_brkmondmg;
		}
		// ad_T_Damage (trace_ent, self, self, ad_ldmg, ad_DAMARMOR);
		qc::ad_T_Damage(G->trace_ent.ofs (), G->self.ofs (), G->self.ofs (), ad_ldmg, G->TRUE_);
	}
	// };
}

// ad/ad_ai_subs.qc:1081
void ad_ai_jumpbreakable (float ad_brkdmg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_jumpbreakable, 4);
	float t0, t1;
	// if (ad_ai_foundbreakable(self, other, ad_TRUE) && other.ad_brktrigjump != 0) {
	t0 = qc::ad_ai_foundbreakable(G->self.ofs (), G->other.ofs (), G->TRUE_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->other)->ad_brktrigjump != 0.0f;
	}
	if (t0 && t1)
	{
		// ad_trigger_ent(other, self);
		qc::ad_trigger_ent(G->other.ofs (), G->self.ofs ());
		// };
		return;
	}
	// else ad_ai_damagebreakable(ad_brkdmg); // Damage any breakables
	qc::ad_ai_damagebreakable(ad_brkdmg);
	// };
}

// ad/ad_ai_subs.qc:1094
void ad_CheckBlockedBreakable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckBlockedBreakable, 3);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float ad_brklen, t0;
	// if (time < self.ad_attack_finished) return;
	if (G->time < self->ad_attack_finished)
	{
		return;
	}
	// if (self.ad_th_melee && !self.ad_meleerange)
	t0 = self->ad_th_melee.bits ();
	if (QI(t0))
	{
		t1 = !self->ad_meleerange;
	}
	if (t0 && t1)
	{
		// self.ad_meleerange = ad_MONAI_MELEEKNIGHT;
		self.set (&qfields::ad_meleerange, G->VR_TD_FROM_);
	}
	// if (ad_ai_tracebreakable(ad_BRKTRACE_DIST, ad_BRKTRACE_ANG)) {
	t0 = qc::ad_ai_tracebreakable(G->VR_HANDGUARD_MAIN_, G->VR_MELEE_POMMEL_RUN_) != 0.0f;
	if (QI(t0))
	{
		// if (ad_ai_foundbreakable(self, trace_ent, ad_FALSE)) {
		t0 = qc::ad_ai_foundbreakable(G->self.ofs (), G->trace_ent.ofs (), G->cVR_OffHand) != 0.0f;
		if (QI(t0))
		{
			// ad_brklen = fabs(vlen(self.origin - trace_endpos));
			ad_brklen = qbi::fabs(qbi::vlen(self->origin - G->trace_endpos));
			// if (self.ad_attack_explosive && trace_ent.ad_brktrigmissile) {
			t0 = self->ad_attack_explosive;
			if (t0 && E(G->trace_ent)->ad_brktrigmissile)
			{
				// ad_SUB_AttackFinished (1+random());
				qc::ad_SUB_AttackFinished(1.0f + qbi::random());
				// self.ad_attack_state = ad_AS_MISSILE;
				self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// };
				return;
			}
			// else if (ad_brklen < self.ad_meleerange && self.ad_th_melee) {
			if ((ad_brklen < self->ad_meleerange) && self->ad_th_melee.bits ())
			{
				// ad_SUB_AttackFinished (1+random());
				qc::ad_SUB_AttackFinished(1.0f + qbi::random());
				// self.ad_attack_state = ad_AS_MELEE;
				self.set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// };
				return;
			}
			// else if (self.ad_th_missile) {
			if (self->ad_th_missile)
			{
				// ad_SUB_AttackFinished (1+random());
				qc::ad_SUB_AttackFinished(1.0f + qbi::random());
				// self.ad_attack_state = ad_AS_MISSILE;
				self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			}
			// };
		}
	}
}

// ad/ad_ai_subs.qc:1134
float ad_ai_checkmelee (float ad_attackdist, float ad_attackzaxis)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_checkmelee, 2);
	const Ent self = game::self ();
	float ad_delta, ad_zdiff;
	glm::vec3 ad_spot1, ad_spot2;
	bool t2;
	// if (ad_attackzaxis <= 0) ad_attackzaxis = ad_MONAI_MELEEZAXIS;
	if (ad_attackzaxis <= 0.0f)
	{
		ad_attackzaxis = G->VR_MELEE_RIBS_;
	}
	// ad_spot1 = ad_SUB_orgEnemyTarget();
	ad_spot1 = qc::ad_SUB_orgEnemyTarget();
	// ad_spot2 = self.origin;
	ad_spot2 = self->origin;
	// ad_zdiff = fabs(ad_spot1_z - ad_spot2_z);
	ad_zdiff = qbi::fabs(ad_spot1.z - ad_spot2.z);
	// ad_spot1_z = ad_spot2_z = 0;    // Flatten Z axis before vector length
	ad_spot2.z = 0.0f;
	ad_spot1.z = 0.0f;
	// ad_delta = vlen(ad_spot1 - ad_spot2);  // Calculate vector distance
	ad_delta = qbi::vlen(ad_spot1 - ad_spot2);
	// if (ad_delta <= VR_MeleeReach(ad_attackdist) && ad_zdiff <= ad_MONAI_MELEEZAXIS) return ad_TRUE;
	t2 = ad_delta <= qc::VR_MeleeReach(ad_attackdist);
	if (t2 && (ad_zdiff <= G->VR_MELEE_RIBS_))
	{
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_ai_subs.qc:1160
void ad_ai_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_melee, 4);
	float ad_ldmg;
	int t0;
	// self.vr_melee_time = time; // QVR: kept out of the player's head meanwhile (vr_enemy_melee_space)
	game::self ().set (&qfields::vr_melee_time, G->time);
	// if (!self.enemy) return;   // removed before stroke
	if (!E(G->self)->enemy)
	{
		return;
	}
	// ad_ai_damagebreakable(10);    // Damage any breakables
	qc::ad_ai_damagebreakable(10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEFRONT,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc VR_M
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->ad_PARTICLE_STYLE_FLAMES, G->cVR_OffHand);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(471340, 3, qct::VR_MeleeBlow);
	if (!QI(F(OFS_RETURN)))
	{
		return;
	}
	// if (!ad_CanDamage (self.enemy, self)) return;
	t0 = QI(qc::ad_CanDamage(QI(E(G->self)->enemy.bits ()), G->self.ofs ()));
	if (!t0)
	{
		return;
	}
	// ad_ldmg = (random() + random() + random()) * 3;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ad_ldmg = QF(t0) * 3.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), ad_ldmg, G->TRUE_);
	// if (self.ad_meleetimer < time) {
	if (E(G->self)->ad_meleetimer < G->time)
	{
		// self.ad_meleetimer = time + 1;
		game::self ().set (&qfields::ad_meleetimer, G->time + 1.0f);
		// ad_SpawnMeatSpray (self, self.enemy, random() * 100);
		t0 = QI(qbi::random() * 100.0f);
		qc::ad_SpawnMeatSpray(G->self.ofs (), QI(E(G->self)->enemy.bits ()), QF(t0));
	}
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff(QI(E(G->self)->enemy.bits ()));
	}
	// if (self.ad_meleecontact) {
	if (E(G->self)->ad_meleecontact != 0.0f)
	{
		// self.ad_meleecontact = ad_FALSE;
		game::self ().set (&qfields::ad_meleecontact, 0.0f);
		// sound (self, ad_CHAN_WEAPON, self.ad_meleehitsound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QI(E(G->self)->ad_meleehitsound.bits ()), 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_ai_subs.qc:1201
void ad_ai_meleesmash (float ad_dmg_multiplier)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_meleesmash, 4);
	float ad_ldmg;
	int t0;
	// self.vr_melee_time = time; // QVR: kept out of the player's head meanwhile (vr_enemy_melee_space)
	game::self ().set (&qfields::vr_melee_time, G->time);
	// if (!self.enemy) return;      // removed before stroke
	if (!E(G->self)->enemy)
	{
		return;
	}
	// ad_ai_damagebreakable(3*ad_dmg_multiplier);   // Damage any breakables
	qc::ad_ai_damagebreakable(3.0f * ad_dmg_multiplier);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(self.ad_meleerange, ad_MONAI_MELEEZTALL), ad_FALSE, ad_FALSE)) return; // AD support: reach and melee arc (fight.qc VR_MeleeB
	F(OFS_PARM0) = qc::ad_ai_checkmelee(E(G->self)->ad_meleerange, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(471408, 3, qct::VR_MeleeBlow);
	if (!QI(F(OFS_RETURN)))
	{
		return;
	}
	// if (!ad_CanDamage (self.enemy, self)) return;
	t0 = QI(qc::ad_CanDamage(QI(E(G->self)->enemy.bits ()), G->self.ofs ()));
	if (!t0)
	{
		return;
	}
	// if (self.enemy.flags & ad_FL_MONSTER) ad_dmg_multiplier = ad_dmg_multiplier * 2;
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		ad_dmg_multiplier = ad_dmg_multiplier * 2.0f;
	}
	// ad_ldmg = (random() + random() + random()) * ad_dmg_multiplier;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ad_ldmg = QF(t0) * ad_dmg_multiplier;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// if (self.enemy.health < ad_ldmg) ad_ldmg = ad_ldmg*3;
	if (E(E(G->self)->enemy)->health < ad_ldmg)
	{
		ad_ldmg = ad_ldmg * 3.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), ad_ldmg, G->TRUE_);
	// ad_SpawnMeatSpray (self, self.enemy, ad_crandom() * 100);
	t0 = QI(qc::ad_crandom() * 100.0f);
	qc::ad_SpawnMeatSpray(G->self.ofs (), QI(E(G->self)->enemy.bits ()), QF(t0));
	// ad_SpawnMeatSpray (self, self.enemy, ad_crandom() * 100);
	t0 = QI(qc::ad_crandom() * 100.0f);
	qc::ad_SpawnMeatSpray(G->self.ofs (), QI(E(G->self)->enemy.bits ()), QF(t0));
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff(QI(E(G->self)->enemy.bits ()));
	}
	// if (self.ad_meleecontact) {
	if (E(G->self)->ad_meleecontact != 0.0f)
	{
		// self.ad_meleecontact = ad_FALSE;
		game::self ().set (&qfields::ad_meleecontact, 0.0f);
		// if (self.ad_meleehitsound) sound (self, ad_CHAN_WEAPON, self.ad_meleehitsound, 1, ad_ATTN_NORM);
		if (E(G->self)->ad_meleehitsound.id ())
		{
			qc::sound(G->self.ofs (), G->TRUE_, QI(E(G->self)->ad_meleehitsound.bits ()), 1.0f, G->TRUE_);
		}
		// };
	}
}

// ad/ad_ai_subs.qc:1247
void ad_ai_melee_side ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_melee_side, 2);
	float ad_ldmg;
	int t0;
	// if (!self.enemy) return; // removed before stroke
	if (!E(G->self)->enemy)
	{
		return;
	}
	// ad_ai_damagebreakable(10);  // Damage any breakables
	qc::ad_ai_damagebreakable(10.0f);
	// ad_ai_charge_side();   // move (20 units) to the side of enemy
	qc::ad_ai_charge_side();
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEESIDE,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc VR_Me
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(471488, 3, qct::VR_MeleeBlow);
	if (!QI(F(OFS_RETURN)))
	{
		return;
	}
	// if (!ad_CanDamage (self.enemy, self)) return;
	t0 = QI(qc::ad_CanDamage(QI(E(G->self)->enemy.bits ()), G->self.ofs ()));
	if (!t0)
	{
		return;
	}
	// ad_ldmg = (random() + random() + random()) * 3;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ad_ldmg = QF(t0) * 3.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), ad_ldmg, G->TRUE_);
	// ad_SpawnMeatSpray (self, self.enemy, random() * 50);
	t0 = QI(qbi::random() * 50.0f);
	qc::ad_SpawnMeatSpray(G->self.ofs (), QI(E(G->self)->enemy.bits ()), QF(t0));
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff(QI(E(G->self)->enemy.bits ()));
	}
	// if (self.ad_meleecontact) {
	if (E(G->self)->ad_meleecontact != 0.0f)
	{
		// self.ad_meleecontact = ad_FALSE;
		game::self ().set (&qfields::ad_meleecontact, 0.0f);
		// sound (self, ad_CHAN_WEAPON, self.ad_meleehitsound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QI(E(G->self)->ad_meleehitsound.bits ()), 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_ai_subs.qc:1282
void ad_ai_shockwave_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_shockwave_think, 4);
	const Ent self = game::self ();
	float t0;
	// self.wait = rint((time - self.ltime)*10);
	F(OFS_RETURN) = qbi::rint((G->time - self->ltime) * 10.0f);
	self.set (&qfields::wait, F(OFS_RETURN));
	// if (self.wait > 6) ad_SUB_Remove();
	if (self->wait > 6.0f)
	{
		qc::ad_SUB_Remove();
		// };
		return;
	}
	// self.frame = self.wait;
	self.set (&qfields::frame, self->wait);
	// if (self.wait > 4) {
	if (self->wait > 4.0f)
	{
		// if (!self.delay) {self.delay = time;}
		if (!QI(self->delay))
		{
			self.set (&qfields::delay, G->time);
		}
		// self.alpha = 1-((time - self.delay)*5);
		self.set (&qfields::alpha, 1.0f - ((G->time - self->delay) * 5.0f));
	}
	// self.angles_y = ad_anglemod(self.angles_y + rint(random()*20));
	t0 = self->angles.y;
	F(OFS_RETURN) = qc::ad_anglemod(t0 + qbi::rint(qbi::random() * 20.0f));
	QSETF(G->self, fld::angles_y, 471570, F(OFS_RETURN));
	// self.nextthink = time + ad_TIME_MINTICK;
	self.set (&qfields::nextthink, G->time + G->ad_FADEMODEL_TIME);
	// };
}

// ad/ad_ai_subs.qc:1298
void ad_ai_shockwave (glm::vec3 ad_imp_vec, float ad_imp_damage, float ad_imp_radius, float ad_imp_forward, float ad_imp_up)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ai_shockwave, 10);
	float ad_vdist, ad_vpercent, ad_vdamage, ad_vpart, ad_impzdiff, t1;
	int ad_swave, ad_sjump, t2;
	glm::vec3 ad_impact, ad_fvel, v0;
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, self.ad_meleehitsound, 1, ad_ATTN_IDLE);
	qc::sound(G->self.ofs (), G->TRUE_, QI(E(G->self)->ad_meleehitsound.bits ()), 1.0f, G->VR_ATT_DAGGER_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_impact = self.origin + ad_attack_vector(ad_imp_vec);
	v0 = E(G->self)->origin;
	ad_impact = v0 + qc::ad_attack_vector(ad_imp_vec);
	// ad_sjump = findradius(ad_impact, ad_imp_radius);
	ad_sjump = QBUILTINI(qb::findradius, ad_impact, ad_imp_radius);
	// while(ad_sjump) {
	for (;;)
	{
		frame.loop (1);
		if (!ad_sjump) break;
		// if (ad_sjump != self) {
		if (ad_sjump != G->self.ofs ())
		{
			// if (ad_sjump.flags & ad_FL_CLIENT && ad_sjump.ad_moditems & ad_IT_ARTBLASTBELT)
			t1 = (float)((int)E(ad_sjump)->flags & (int)G->FL_CLIENT_);
			t2 = QI(t1 != 0.0f);
			if (t2)
			{
				t2 = QI((float)((int)E(ad_sjump)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
			}
			if (t1 && QF(t2))
			{
				// ad_PlayBlastBeltSound(ad_sjump);
				qc::ad_PlayBlastBeltSound(ad_sjump);
				// else if (ad_sjump.flags & ad_FL_CLIENT || ad_sjump.flags & ad_FL_MONSTER || ad_sjump.ad_classgroup == ad_CG_BREAKABLE) {
			}
			else
			{
				t1 = (float)((int)E(ad_sjump)->flags & (int)G->FL_CLIENT_);
				t2 = QI(t1 != 0.0f);
				if (!t2)
				{
					t2 = QI((float)((int)E(ad_sjump)->flags & (int)G->FL_MONSTER_));
				}
				t1 = t1 || QF(t2);
				if (!QI(t1))
				{
					t2 = QI(E(ad_sjump)->ad_classgroup == G->ad_CG_BREAKABLE);
				}
				if (t1 || QF(t2))
				{
					// if (ad_ai_immunebreakable(self, ad_sjump)) {
					t1 = qc::ad_ai_immunebreakable(G->self.ofs (), ad_sjump) != 0.0f;
					if (QI(t1))
					{
						// dprint("[SHOCKWAVE] Breakable (");
						QBUILTIN(qb::dprint, QSTR(67605, "[SHOCKWAVE] Breakable ("));
						// dprint(ftos(ad_sjump.ad_classtype));
						QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(ad_sjump)->ad_classtype));
						// dprint(") spnflg ("); dprint(ftos(ad_sjump.spawnflags));
						QBUILTIN(qb::dprint, QSTR(67606, ") spnflg ("));
						QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(ad_sjump)->spawnflags));
						// dprint(") Immune\n");
						QBUILTIN(qb::dprint, QSTR(67607, ") Immune\n"));
						// else if (ad_sjump.ad_classgroup != ad_CG_STONE && ad_sjump.ad_bossflag == ad_FALSE) {
					}
					else
					{
						t1 = E(ad_sjump)->ad_classgroup != G->ad_CG_STONE;
						if (QI(t1))
						{
							t2 = QI(E(ad_sjump)->ad_bossflag == G->cVR_OffHand);
						}
						if (t1 && QF(t2))
						{
							// if (ad_sjump.flags & ad_FL_ONGROUND || ad_sjump.ad_classgroup == ad_CG_BREAKABLE) {
							t1 = (float)((int)E(ad_sjump)->flags & (int)G->FL_ONGROUND_);
							t2 = QI(t1 != 0.0f);
							if (!t2)
							{
								t2 = QI(E(ad_sjump)->ad_classgroup == G->ad_CG_BREAKABLE);
							}
							if (t1 || QF(t2))
							{
								// ad_impzdiff = fabs(ad_sjump.origin_z - ad_impact_z);
								ad_impzdiff = qbi::fabs(E(ad_sjump)->origin.z - ad_impact.z);
								// if (ad_impzdiff < ad_MONAI_IMPACTZAXIS) {
								if (ad_impzdiff < G->VR_HANDGUARD_MAIN_)
								{
									// ad_vdist = vlen(ad_sjump.origin - ad_impact);
									ad_vdist = qbi::vlen(E(ad_sjump)->origin - ad_impact);
									// ad_vpercent = 1 - (ad_vdist / ad_imp_radius);
									ad_vpercent = 1.0f - (ad_vdist / ad_imp_radius);
									// ad_vdamage = rint(ad_imp_damage * ad_vpercent);
									ad_vdamage = qbi::rint(ad_imp_damage * ad_vpercent);
									// if (ad_sjump.ad_classgroup == ad_CG_BREAKABLE) {
									if (E(ad_sjump)->ad_classgroup == G->ad_CG_BREAKABLE)
									{
										// if (ad_vdist > (ad_imp_radius * 0.5)) ad_vdamage = 0;
										if (ad_vdist > (ad_imp_radius * 0.5f))
										{
											ad_vdamage = 0.0f;
										}
										// if (ad_vdamage > 0) {
									}
									if (ad_vdamage > 0.0f)
									{
										// if (ad_sjump.ad_classgroup == ad_CG_BREAKABLE)
										if (E(ad_sjump)->ad_classgroup == G->ad_CG_BREAKABLE)
										{
											// ad_T_Damage (ad_sjump, self, self, ad_imp_damage*ad_vpercent, ad_DAMARMOR);
											qc::ad_T_Damage(ad_sjump, G->self.ofs (), G->self.ofs (), ad_imp_damage * ad_vpercent, G->TRUE_);
											// else
											// ad_T_Damage (ad_sjump, world, world, ad_imp_damage*ad_vpercent, ad_DAMARMOR);
										}
										else
										{
											qc::ad_T_Damage(ad_sjump, G->world.ofs (), G->world.ofs (), ad_imp_damage * ad_vpercent, G->TRUE_);
											// if (ad_sjump.flags & ad_FL_MONSTER) ad_vpercent = ad_vpercent * 0.75;
										}
									}
									if ((float)((int)E(ad_sjump)->flags & (int)G->FL_MONSTER_) != 0.0f)
									{
										ad_vpercent = ad_vpercent * 0.75f;
									}
									// makevectors(self.angles);
									QBUILTIN(qb::makevectors, E(G->self)->angles);
									// ad_fvel = (v_forward * (ad_imp_forward * ad_vpercent)) + (v_up * (ad_imp_up * ad_vpercent));
									v0 = G->v_forward * (ad_imp_forward * ad_vpercent);
									ad_fvel = v0 + (G->v_up * (ad_imp_up * ad_vpercent));
									// ad_sjump.velocity = ad_sjump.velocity + ad_fvel;
									Ent (ad_sjump).set (&qfields::velocity, E(ad_sjump)->velocity + ad_fvel);
									// ad_sjump.flags = ad_sjump.flags - (ad_sjump.flags & ad_FL_ONGROUND);
									t1 = E(ad_sjump)->flags - (float)((int)E(ad_sjump)->flags & (int)G->FL_ONGROUND_);
									Ent (ad_sjump).set (&qfields::flags, t1);
								}
								// ad_sjump = ad_sjump.chain;
							}
						}
					}
				}
			}
		}
		ad_sjump = E(ad_sjump)->chain.ofs ();
	}
	// }
	// ad_swave = spawn();
	ad_swave = QBUILTINI(qb::spawn);
	// ad_swave.mdl = ad_MODEL_PROJ_RINGSHOCK;
	Ent (ad_swave).set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_RINGSHOCK));
	// setmodel(ad_swave,ad_swave.mdl);
	QBUILTIN(qb::setmodel, ad_swave, E(ad_swave)->mdl.bits ());
	// setsize(ad_swave, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, ad_swave, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin(ad_swave, ad_impact);  // on floor, slight up (2 pixels)
	QBUILTIN(qb::setorigin, ad_swave, ad_impact);
	// ad_swave.solid = ad_SOLID_NOT;  // No interaction with world
	Ent (ad_swave).set (&qfields::solid, 0.0f);
	// ad_swave.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	Ent (ad_swave).set (&qfields::movetype, 0.0f);
	// ad_swave.think = ad_ai_shockwave_think;
	Ent (ad_swave).set (&qfields::think, G->ad_ai_shockwave_think);
	// ad_swave.nextthink = time + ad_TIME_MINTICK; // High time loop
	Ent (ad_swave).set (&qfields::nextthink, G->time + G->ad_FADEMODEL_TIME);
	// ad_swave.ltime = ad_swave.nextthink;
	Ent (ad_swave).set (&qfields::ltime, E(ad_swave)->nextthink);
	// ad_vpart = 64 + rint(random()*64);
	ad_vpart = 64.0f + qbi::rint(qbi::random() * 64.0f);
	// ad_particle_explode(ad_impact, ad_vpart, 0.5, ad_PARTICLE_BURST_FIRE, ad_PARTICLE_BURST_SHOCKWAVE);
	qc::ad_particle_explode(ad_impact, ad_vpart, 0.5f, G->FL_MONSTER_, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_check_liquidblock ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_check_liquidblock (QV(OFS_PARM0), QV(OFS_PARM1));
}
void ad_visible ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_visible (I(OFS_PARM0));
}
void ad_visxray ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_visxray (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
}
void ad_visang ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_visang (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
}
void ad_visblocked ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_visblocked (I(OFS_PARM0));
}
void ad_visblocked_wide ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_visblocked_wide (I(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2));
}
void ad_infront ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_infront (I(OFS_PARM0));
}
void ad_range ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_range (I(OFS_PARM0));
}
void ad_range_distance ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_range_distance (I(OFS_PARM0), F(OFS_PARM1));
}
void ad_rangeattack_check ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_rangeattack_check (I(OFS_PARM0), I(OFS_PARM1));
}
void ad_targangle ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_targangle (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void ad_viewangle ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_viewangle (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void ad_targzone ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_targzone (I(OFS_PARM0), I(OFS_PARM1));
}
void ad_HuntTarget ()
{
	float *const qg = qcvm->globals;
	qc::ad_HuntTarget ();
	QCPP_DONEG();
}
void ad_FoundTarget ()
{
	qc::ad_FoundTarget ();
}
void ad_FoundHuntTarget ()
{
	float *const qg = qcvm->globals;
	qc::ad_FoundHuntTarget (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_FindTarget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_FindTarget ();
}
void ad_ai_face ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_face ();
	QCPP_DONEG();
}
void ad_ai_forward ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_forward (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ai_faceforward ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_faceforward (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ai_back ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_back (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ai_backface ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_backface (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ai_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_pain (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ai_painforward ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_painforward (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ai_turn ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_turn ();
	QCPP_DONEG();
}
void ad_FacingIdeal ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_FacingIdeal ();
}
void ad_ai_trackenemy ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_ai_trackenemy ();
}
void ad_ai_resetangles ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_resetangles ();
	QCPP_DONEG();
}
void ad_ai_charge ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_charge (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ai_chargenoturn ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_chargenoturn (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ai_charge_side ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_charge_side ();
	QCPP_DONEG();
}
void ad_ai_charge_front ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_charge_front ();
	QCPP_DONEG();
}
void ad_ai_run_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_run_melee ();
	QCPP_DONEG();
}
void ad_ai_run_missile ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_run_missile ();
	QCPP_DONEG();
}
void ad_ai_run_jump ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_run_jump ();
	QCPP_DONEG();
}
void ad_ai_run_slide ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_run_slide (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ai_run_sidestep ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_run_sidestep (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ai_run_backward ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_run_backward (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ai_foundbreakable ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_ai_foundbreakable (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void ad_ai_tracebreakable ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_ai_tracebreakable (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_ai_immunebreakable ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_ai_immunebreakable (I(OFS_PARM0), I(OFS_PARM1));
}
void ad_ai_damagebreakable ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_damagebreakable (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ai_jumpbreakable ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_jumpbreakable (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_CheckBlockedBreakable ()
{
	float *const qg = qcvm->globals;
	qc::ad_CheckBlockedBreakable ();
	QCPP_DONEG();
}
void ad_ai_checkmelee ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_ai_checkmelee (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_ai_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_melee ();
	QCPP_DONEG();
}
void ad_ai_meleesmash ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_meleesmash (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ai_melee_side ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_melee_side ();
	QCPP_DONEG();
}
void ad_ai_shockwave_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_shockwave_think ();
	QCPP_DONEG();
}
void ad_ai_shockwave ()
{
	float *const qg = qcvm->globals;
	qc::ad_ai_shockwave (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
} // namespace qct
