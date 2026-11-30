// ad_subs_soc.cpp -- the game code of QuakeC's ad/ad_subs_soc.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_entno_unique = 3264;
constexpr int targetname = 91;
constexpr int ad_activate = 3200;
constexpr int oldorigin = 13;
constexpr int origin_z = 12;
constexpr int flags = 76;
constexpr int velocity_z = 18;
constexpr int velocity = 16;
constexpr int touch = 42;
constexpr int use = 43;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int ad_estate = 3338;
constexpr int takedamage = 59;
constexpr int height = 536;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int avelocity = 22;
constexpr int effects = 32;
constexpr int spawnflags = 89;
constexpr int waitmin = 537;
constexpr int ad_attack_finished = 3034;
constexpr int modelindex = 0;
constexpr int ad_classtype = 3226;
constexpr int skin = 31;
constexpr int frame = 30;
constexpr int angles = 19;
constexpr int alpha = 662;
constexpr int target = 90;
constexpr int ad_target2 = 3220;
constexpr int killtarget = 459;
constexpr int model = 29;
} // namespace fld
namespace qb
{
constexpr int dprint = 22;
constexpr int find = 17;
constexpr int ftos = 23;
constexpr int traceline = 15;
constexpr int droptofloor = 30;
constexpr int setorigin = 3;
constexpr int getsurfacenearpoint = 9673;
constexpr int getsurfacetexture = 9674;
constexpr int strncasecmp = 9679;
constexpr int pointcontents = 36;
constexpr int setsize = 5;
constexpr int setmodel = 4;
constexpr int spawn = 13;
constexpr int cvar = 38;
constexpr int makevectors = 2;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_subs_soc.qc:10
void ad_gen_unique_no (int ad_targ)
{
	QCPP_ENTERF(9755, 3);
	float t0;
	// if (ad_targ.ad_entno_unique == 0)
	if (E(ad_targ)->ad_entno_unique == 0.0f)
	{
		// ad_targ.ad_entno_unique = rint(random()*1000) * rint(random()*1000);
		t0 = qbi::rint(qbi::random() * 1000.0f);
		t0 = t0 * qbi::rint(qbi::random() * 1000.0f);
		QSETF(ad_targ, fld::ad_entno_unique, 445235, t0);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs_soc.qc:23
glm::vec3 ad_attack_vector (glm::vec3 ad_attack_dir)
{
	QCPP_ENTERF(9756, 6);
	glm::vec3 ad_retvec;
	// ad_retvec = v_forward * ad_attack_dir_x;
	ad_retvec = G->v_forward * ad_attack_dir.x;
	// ad_retvec = ad_retvec + (v_right * ad_attack_dir_y);
	ad_retvec = ad_retvec + (G->v_right * ad_attack_dir.y);
	// ad_retvec = ad_retvec + (v_up * ad_attack_dir_z);
	ad_retvec = ad_retvec + (G->v_up * ad_attack_dir.z);
	// return ad_retvec;
	return QRET(ad_retvec);
}

// ad/ad_subs_soc.qc:35
float ad_CheckZeroVector (glm::vec3 ad_check_vec)
{
	QCPP_ENTERF(9757, 6);
	bool t0;
	// if (ad_check_vec_x == 0 && ad_check_vec_y == 0 && ad_check_vec_z == 0)
	t0 = (ad_check_vec.x == 0.0f) && (ad_check_vec.y == 0.0f);
	if (t0 && (ad_check_vec.z == 0.0f))
	{
		// return ad_TRUE;
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_subs_soc.qc:45
glm::vec3 ad_CheckRangeVector (glm::vec3 ad_mrange)
{
	QCPP_ENTERF(9758, 2);
	glm::vec3 ad_retvec;
	// ad_retvec_x = rint(fabs(ad_mrange_x));
	ad_retvec.x = qbi::rint(qbi::fabs(ad_mrange.x));
	// ad_retvec_y = rint(fabs(ad_mrange_y));
	ad_retvec.y = qbi::rint(qbi::fabs(ad_mrange.y));
	// ad_retvec_z = rint(ad_mrange_z);
	ad_retvec.z = qbi::rint(ad_mrange.z);
	// return ad_retvec;
	return QRET(ad_retvec);
}

// ad/ad_subs_soc.qc:57
glm::vec3 ad_bbox_volume (int ad_targ)
{
	QCPP_ENTERF(9759, 2);
	float t0;
	glm::vec3 ad_retvec;
	// ad_retvec_x = fabs(ad_targ.ad_bbmins_x) + fabs(ad_targ.ad_bbmaxs_x);
	t0 = qbi::fabs(E(ad_targ)->ad_bbmins.x);
	ad_retvec.x = t0 + qbi::fabs(E(ad_targ)->ad_bbmaxs.x);
	// ad_retvec_y = fabs(ad_targ.ad_bbmins_y) + fabs(ad_targ.ad_bbmaxs_y);
	t0 = qbi::fabs(E(ad_targ)->ad_bbmins.y);
	ad_retvec.y = t0 + qbi::fabs(E(ad_targ)->ad_bbmaxs.y);
	// ad_retvec_z = fabs(ad_targ.ad_bbmins_z) + fabs(ad_targ.ad_bbmaxs_z);
	t0 = qbi::fabs(E(ad_targ)->ad_bbmins.z);
	ad_retvec.z = t0 + qbi::fabs(E(ad_targ)->ad_bbmaxs.z);
	// return ad_retvec;
	return QRET(ad_retvec);
}

// ad/ad_subs_soc.qc:70
glm::vec3 ad_bmodel_origin (int ad_bmodel_ent)
{
	QCPP_ENTERF(9760, 17);
	glm::vec3 ad_vdiff, ad_vorigin;
	// ad_vdiff_x = (ad_bmodel_ent.maxs_x - ad_bmodel_ent.mins_x) * 0.5;
	ad_vdiff.x = (E(ad_bmodel_ent)->maxs.x - E(ad_bmodel_ent)->mins.x) * 0.5f;
	// ad_vdiff_y = (ad_bmodel_ent.maxs_y - ad_bmodel_ent.mins_y) * 0.5;
	ad_vdiff.y = (E(ad_bmodel_ent)->maxs.y - E(ad_bmodel_ent)->mins.y) * 0.5f;
	// ad_vdiff_z = (ad_bmodel_ent.maxs_z - ad_bmodel_ent.mins_z) * 0.5;
	ad_vdiff.z = (E(ad_bmodel_ent)->maxs.z - E(ad_bmodel_ent)->mins.z) * 0.5f;
	// ad_vorigin = ad_bmodel_ent.origin + ad_bmodel_ent.mins + ad_vdiff;
	ad_vorigin = (E(ad_bmodel_ent)->origin + E(ad_bmodel_ent)->mins) + ad_vdiff;
	// return ad_vorigin;
	return QRET(ad_vorigin);
}

// ad/ad_subs_soc.qc:94
glm::vec3 ad_bmodel_bborigin (int ad_bmodel_ent)
{
	QCPP_ENTERF(9761, 17);
	glm::vec3 ad_vdiff, ad_vorigin;
	// ad_vdiff_x = (ad_bmodel_ent.ad_bbmaxs_x - ad_bmodel_ent.ad_bbmins_x) * 0.5;
	ad_vdiff.x = (E(ad_bmodel_ent)->ad_bbmaxs.x - E(ad_bmodel_ent)->ad_bbmins.x) * 0.5f;
	// ad_vdiff_y = (ad_bmodel_ent.ad_bbmaxs_y - ad_bmodel_ent.ad_bbmins_y) * 0.5;
	ad_vdiff.y = (E(ad_bmodel_ent)->ad_bbmaxs.y - E(ad_bmodel_ent)->ad_bbmins.y) * 0.5f;
	// ad_vdiff_z = (ad_bmodel_ent.ad_bbmaxs_z - ad_bmodel_ent.ad_bbmins_z) * 0.5;
	ad_vdiff.z = (E(ad_bmodel_ent)->ad_bbmaxs.z - E(ad_bmodel_ent)->ad_bbmins.z) * 0.5f;
	// ad_vorigin = ad_bmodel_ent.origin + ad_bmodel_ent.ad_bbmins + ad_vdiff;
	ad_vorigin = (E(ad_bmodel_ent)->origin + E(ad_bmodel_ent)->ad_bbmins) + ad_vdiff;
	// return ad_vorigin;
	return QRET(ad_vorigin);
}

// ad/ad_subs_soc.qc:109
glm::vec3 ad_vecrand (float ad_base, float ad_rndmix, float ad_plusminus)
{
	QCPP_ENTERF(9762, 2);
	float t3;
	glm::vec3 ad_vecmix;
	// if (ad_plusminus) {
	if (ad_plusminus != 0.0f)
	{
		// ad_vecmix_x = ad_base + ad_crandom() * ad_rndmix;
		t3 = qc::ad_crandom() * ad_rndmix;
		ad_vecmix.x = ad_base + t3;
		// ad_vecmix_y = ad_base + ad_crandom() * ad_rndmix;
		t3 = qc::ad_crandom() * ad_rndmix;
		ad_vecmix.y = ad_base + t3;
		// ad_vecmix_z = ad_base + ad_crandom() * ad_rndmix;
		t3 = qc::ad_crandom() * ad_rndmix;
		ad_vecmix.z = ad_base + t3;
		// return ad_vecmix;
		return QRET(ad_vecmix);
	}
	// ad_vecmix_x = ad_base + random() * ad_rndmix;
	t3 = qbi::random() * ad_rndmix;
	ad_vecmix.x = ad_base + t3;
	// ad_vecmix_y = ad_base + random() * ad_rndmix;
	t3 = qbi::random() * ad_rndmix;
	ad_vecmix.y = ad_base + t3;
	// ad_vecmix_z = ad_base + random() * ad_rndmix;
	t3 = qbi::random() * ad_rndmix;
	ad_vecmix.z = ad_base + t3;
	// return ad_vecmix;
	return QRET(ad_vecmix);
}

// ad/ad_subs_soc.qc:130
void ad_trigger_strs (int ad_target_strs, int ad_activator_ent)
{
	QCPP_ENTERF(9763, 3);
	int ad_tself, ad_tother, ad_tactivator, ad_ent_list;
	// if (ad_activator_ent.ad_nodebuginfo == ad_FALSE) {
	if (E(ad_activator_ent)->ad_nodebuginfo == G->cVR_OffHand)
	{
		// dprint("\b[STR_TRIG]\b Str ("); dprint(ad_target_strs);
		QBUILTIN(qb::dprint, QSTR(66934, ".......... Str ("));
		QBUILTIN(qb::dprint, ad_target_strs);
		// dprint(") Activator ("); dprint(ad_activator_ent.classname);
		QBUILTIN(qb::dprint, QSTR(66935, ") Activator ("));
		QBUILTIN(qb::dprint, QF(E(ad_activator_ent)->classname));
		// if (ad_target_strs == "") dprint(") - ERROR!!\n");
		if (QCPP_SEQ(ad_target_strs, QSTR(53425, "")))
		{
			QBUILTIN(qb::dprint, QSTR(66936, ") - ERROR!!\n"));
			// else dprint(")\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
			// if (ad_target_strs != "") {
		}
	}
	if (QI(QCPP_SNE(ad_target_strs, QSTR(53425, ""))))
	{
		// ad_tself = self;
		ad_tself = G->self;
		// ad_tother = other;
		ad_tother = G->other;
		// ad_tactivator = ad_activator;
		ad_tactivator = G->ad_activator;
		// if (ad_activator_ent.flags & ad_FL_CLIENT) ad_activator = ad_activator_ent;
		if ((float)((int)E(ad_activator_ent)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			G->ad_activator = ad_activator_ent;
		}
		// ad_ent_list = find(world, targetname, ad_target_strs);
		ad_ent_list = QBUILTINI(qb::find, G->world, fld::targetname, ad_target_strs);
		// while(ad_ent_list) {
		for (;;)
		{
			QCPP_LOOP(1);
			if (!ad_ent_list) break;
			// self = ad_ent_list;
			G->self = ad_ent_list;
			// other = ad_tself;
			G->other = ad_tself;
			// if (self.use) {
			if (E(G->self)->use)
			{
				// self.ad_activate = ad_activator_ent;  // Link activator
				QSETI(G->self, fld::ad_activate, 445379, ad_activator_ent);
				// self.use();       // Fire use function
				QCALLD(E(G->self)->use);
			}
			// ad_ent_list = find(ad_ent_list, targetname, ad_target_strs);
			ad_ent_list = QBUILTINI(qb::find, ad_ent_list, fld::targetname, ad_target_strs);
		}
		// }
		// self = ad_tself;
		G->self = ad_tself;
		// other = ad_tother;
		G->other = ad_tother;
		// if (ad_activator_ent.flags & ad_FL_CLIENT) ad_activator = ad_tactivator;
		if ((float)((int)E(ad_activator_ent)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			G->ad_activator = ad_tactivator;
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_subs_soc.qc:178
void ad_trigger_ent (int ad_target_ent, int ad_activator_ent)
{
	QCPP_ENTERF(9764, 3);
	int ad_tself, ad_tother, ad_tactivator;
	// if (ad_activator_ent.ad_nodebuginfo == ad_FALSE) {
	if (E(ad_activator_ent)->ad_nodebuginfo == G->cVR_OffHand)
	{
		// dprint("\b[ENT_TRIG]\b Ent ("); dprint(ftos(ad_target_ent.ad_classtype));
		QBUILTIN(qb::dprint, QSTR(66937, ".......... Ent ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(ad_target_ent)->ad_classtype));
		// dprint(") Activator ("); dprint(ad_activator_ent.classname);
		QBUILTIN(qb::dprint, QSTR(66935, ") Activator ("));
		QBUILTIN(qb::dprint, QF(E(ad_activator_ent)->classname));
		// if (!ad_target_ent) dprint(") - ERROR!!\n");
		if (!ad_target_ent)
		{
			QBUILTIN(qb::dprint, QSTR(66936, ") - ERROR!!\n"));
			// else dprint(")\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
			// if (ad_target_ent && ad_target_ent.use) {
		}
	}
	if (QF(ad_target_ent) && QF(E(ad_target_ent)->use))
	{
		// ad_tself = self;
		ad_tself = G->self;
		// ad_tother = other;
		ad_tother = G->other;
		// ad_tactivator = ad_activator;
		ad_tactivator = G->ad_activator;
		// if (ad_activator_ent.flags & ad_FL_CLIENT) ad_activator = ad_activator_ent;
		if ((float)((int)E(ad_activator_ent)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			G->ad_activator = ad_activator_ent;
		}
		// self = ad_target_ent;
		G->self = ad_target_ent;
		// other = ad_tself;
		G->other = ad_tself;
		// if (self.use) {
		if (E(G->self)->use)
		{
			// self.ad_activate = ad_activator_ent;  // Link activator
			QSETI(G->self, fld::ad_activate, 445431, ad_activator_ent);
			// self.use();       // Fire use function
			QCALLD(E(G->self)->use);
		}
		// self = ad_tself;
		G->self = ad_tself;
		// other = ad_tother;
		G->other = ad_tother;
		// if (ad_activator_ent.flags & ad_FL_CLIENT) ad_activator = ad_tactivator;
		if ((float)((int)E(ad_activator_ent)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			G->ad_activator = ad_tactivator;
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_subs_soc.qc:229
void ad_ent_floorcheck (int ad_source, float ad_floor_dist)
{
	QCPP_ENTERF(9765, 7);
	float t2 = F(86474); // (read before written on a path: the VM's slot)
	float ad_trace_dist, t1;
	glm::vec3 ad_trace_pos1;
	// ad_trace_pos1 = ad_source.origin;
	ad_trace_pos1 = E(ad_source)->origin;
	// ad_trace_pos1_z = ad_trace_pos1_z - ad_FLOOR_TRACE_DIST;
	ad_trace_pos1.z = ad_trace_pos1.z - G->QVR_VRBITS0_MAINHAND_RELOADING_;
	// traceline (ad_source.origin, ad_trace_pos1, ad_TRUE, ad_source);
	QBUILTIN(qb::traceline, E(ad_source)->origin, ad_trace_pos1, G->TRUE_, ad_source);
	// ad_trace_dist = ad_source.origin_z - trace_endpos_z;
	ad_trace_dist = E(ad_source)->origin.z - G->trace_endpos.z;
	// if (ad_trace_dist > ad_floor_dist && ad_source.flags & ad_FL_ONGROUND) {
	t1 = ad_trace_dist > ad_floor_dist;
	if (QI(t1))
	{
		t2 = (float)((int)E(ad_source)->flags & (int)G->FL_ONGROUND_);
	}
	if (t1 && t2)
	{
		// ad_source.oldorigin = ad_source.origin;
		QSETV3(ad_source, fld::oldorigin, 445459, E(ad_source)->origin);
		// ad_source.origin_z = ad_source.origin_z + 1;
		QSETF(ad_source, fld::origin_z, 445463, E(ad_source)->origin.z + 1.0f);
		// droptofloor();
		QBUILTIN(qb::droptofloor);
		// if (ad_source.oldorigin != ad_source.origin) {
		if (qvne(E(ad_source)->oldorigin, E(ad_source)->origin))
		{
			// ad_source.flags = ad_source.flags - (ad_source.flags & ad_FL_ONGROUND);
			t1 = E(ad_source)->flags - (float)((int)E(ad_source)->flags & (int)G->FL_ONGROUND_);
			QSETF(ad_source, fld::flags, 445474, t1);
			// ad_source.velocity_z = 10 + 10*random();
			t1 = 10.0f * qbi::random();
			QSETF(ad_source, fld::velocity_z, 445479, 10.0f + t1);
			// if (ad_source.ad_classgroup == ad_CG_AMMOITEM && ad_source.ad_attachment) {
			if ((E(ad_source)->ad_classgroup == G->MAX_CHARMER_DISTANCE_) && QF(E(ad_source)->ad_attachment))
			{
				// ad_source.ad_attachment.flags = ad_source.ad_attachment.flags - (ad_source.ad_attachment.flags & ad_FL_ONGROUND);
				t2 = E(E(ad_source)->ad_attachment)->flags - (float)((int)E(E(ad_source)->ad_attachment)->flags & (int)G->FL_ONGROUND_);
				QSETF(E(ad_source)->ad_attachment, fld::flags, 445493, t2);
				// ad_source.ad_attachment.velocity = ad_source.velocity;
				QSETV3(E(ad_source)->ad_attachment, fld::velocity, 445497, E(ad_source)->velocity);
			}
			// setorigin(ad_source, ad_source.oldorigin);
		}
		QBUILTIN(qb::setorigin, ad_source, E(ad_source)->oldorigin);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs_soc.qc:273
float ad_check_skycontent (glm::vec3 ad_targ_origin)
{
	QCPP_ENTERF(9766, 4);
	float ad_surfnum;
	int ad_texturename, t0;
	// if (self.owner.ad_proj_noskycheck == ad_TRUE) return ad_FALSE;
	if (E(E(G->self)->owner)->ad_proj_noskycheck == G->TRUE_)
	{
		return QRET(0.0f);
	}
	// else if (ad_ext_dpsurf) {
	if (G->ad_ext_dpsurf != 0.0f)
	{
		// ad_surfnum = getsurfacenearpoint(world, ad_targ_origin);
		ad_surfnum = QBUILTINF(qb::getsurfacenearpoint, G->world, ad_targ_origin);
		// if (ad_surfnum >= 0) {
		if (!(ad_surfnum >= 0.0f)) goto s445533;
		// ad_texturename = getsurfacetexture(world, ad_surfnum);
		ad_texturename = QBUILTINI(qb::getsurfacetexture, G->world, ad_surfnum);
		// if (strncasecmp(ad_texturename, "SKY", 3) == 0) return ad_TRUE;
		t0 = QI(QBUILTINF(qb::strncasecmp, ad_texturename, QSTR(66938, "SKY"), 3.0f) == 0.0f);
		if (!t0) goto s445533;
		return QRET(G->TRUE_);
	}
	// if (pointcontents(ad_targ_origin) == ad_CONTENT_SKY) return ad_TRUE;
	QBUILTIN(qb::pointcontents, ad_targ_origin);
	if (F(OFS_RETURN) == G->CONTENT_SKY_)
	{
		return QRET(G->TRUE_);
	}
	// return ad_FALSE;
s445533:
	return QRET(0.0f);
}

// ad/ad_subs_soc.qc:299
float ad_check_skyvector (glm::vec3 ad_bborg, float ad_bbx, float ad_bby, float ad_bbz)
{
	QCPP_ENTERF(9767, 5);
	glm::vec3 ad_skyorg;
	// ad_skyorg_x = ad_bborg_x + ad_bbx;
	ad_skyorg.x = ad_bborg.x + ad_bbx;
	// ad_skyorg_y = ad_bborg_y + ad_bby;
	ad_skyorg.y = ad_bborg.y + ad_bby;
	// ad_skyorg_z = ad_bborg_z + ad_bbz;
	ad_skyorg.z = ad_bborg.z + ad_bbz;
	// if (ad_check_skycontent(ad_skyorg) == ad_TRUE) return ad_TRUE;
	F(OFS_RETURN) = qc::ad_check_skycontent(ad_skyorg);
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_subs_soc.qc:336
float ad_entity_pcontent (glm::vec3 ad_pc_org)
{
	QCPP_ENTERF(9768, 2);
	float ad_pcontent;
	bool t0;
	// ad_pcontent = pointcontents(ad_pc_org);
	ad_pcontent = QBUILTINF(qb::pointcontents, ad_pc_org);
	// if (ad_pcontent == ad_CONTENT_SOLID) return ad_TRUE;
	if (ad_pcontent == G->CONTENT_SOLID_)
	{
		return QRET(G->TRUE_);
	}
	// if (ad_check_skycontent(ad_pc_org)) return ad_TRUE;
	t0 = qc::ad_check_skycontent(ad_pc_org) != 0.0f;
	if (t0)
	{
		return QRET(G->TRUE_);
	}
	// return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_subs_soc.qc:352
void ad_update_hud_totals (float ad_hud_item)
{
	QCPP_ENTERF(9769, 1);
	float t0 = F(86473); // (read before written on a path: the VM's slot)
	// if (ad_client_ent && ad_client_ent.flags & ad_FL_CLIENT) {
	if (G->ad_client_ent)
	{
		t0 = (float)((int)E(G->ad_client_ent)->flags & (int)G->FL_CLIENT_);
	}
	if (QF(G->ad_client_ent) && t0)
	{
		// if (ad_hud_item & ad_HUD_SECRETS) {
		if ((float)((int)ad_hud_item & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// msg_entity = ad_client_ent;
			G->msg_entity = G->ad_client_ent;
			// WriteByte (ad_MSG_ONE, ad_SVC_UPDATESTAT);
			qc::WriteByte(G->TRUE_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// WriteByte (ad_MSG_ONE, ad_STAT_TOTALSECRETS);
			qc::WriteByte(G->TRUE_, G->IID_WETSUIT_);
			// WriteLong (ad_MSG_ONE, total_secrets);
			qc::WriteLong(G->TRUE_, G->total_secrets);
		}
		// if (ad_hud_item & ad_HUD_MONSTERS) {
		if ((float)((int)ad_hud_item & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// msg_entity = ad_client_ent;
			G->msg_entity = G->ad_client_ent;
			// WriteByte (ad_MSG_ONE, ad_SVC_UPDATESTAT);
			qc::WriteByte(G->TRUE_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// WriteByte (ad_MSG_ONE, ad_STAT_TOTALMONSTERS);
			qc::WriteByte(G->TRUE_, G->IID_EMPATHY_SHIELDS_);
			// WriteLong (ad_MSG_ONE, total_monsters);
			qc::WriteLong(G->TRUE_, G->total_monsters);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_subs_soc.qc:378
void ad_entity_stop (int ad_targ)
{
	QCPP_ENTERF(9770, 2);
	// if (ad_targ == world) return;   // Targ is wrong
	if (ad_targ == G->world)
	{
		QCPP_LEAVE(); return;
	}
	// ad_targ.use = ad_targ.touch = ad_SUB_Null; // No more touchy
	QSETI(ad_targ, fld::touch, 445590, G->ad_SUB_Null);
	QSETI(ad_targ, fld::use, 445592, G->ad_SUB_Null);
	// ad_targ.think = ad_SUB_Null;    // No more thinking/animation
	QSETI(ad_targ, fld::think, 445594, G->ad_SUB_Null);
	// ad_targ.nextthink = -1;    // Never fire think
	QSETF(ad_targ, fld::nextthink, 445596, -1.0f);
	// ad_targ.ad_estate = ad_ESTATE_OFF;   // Entity state off
	QSETF(ad_targ, fld::ad_estate, 445598, G->VR_ATT_DAGGER_);
	// ad_targ.takedamage = ad_DAMAGE_NO;  // No pain/death triggers
	QSETF(ad_targ, fld::takedamage, 445600, 0.0f);
	// ad_targ.height = 0;     // Model fade functionality
	QSETF(ad_targ, fld::height, 445602, 0.0f);
	// ad_targ.movetype = ad_MOVETYPE_NONE;  // Stationary
	QSETF(ad_targ, fld::movetype, 445604, 0.0f);
	// ad_targ.solid = ad_SOLID_NOT;    // no world interaction
	QSETF(ad_targ, fld::solid, 445606, 0.0f);
	// setsize (ad_targ, ad_VEC_ORIGIN, ad_VEC_ORIGIN);  // No size, no impact
	QBUILTIN(qb::setsize, ad_targ, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_targ.velocity = ad_targ.avelocity = '0 0 0'; // Frozen velocity
	QSETV3(ad_targ, fld::avelocity, 445612, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(ad_targ, fld::velocity, 445614, glm::vec3(0.0f, 0.0f, 0.0f));
	// ad_targ.spawnflags = ad_targ.effects = 0;   // reset flags
	QSETF(ad_targ, fld::effects, 445616, 0.0f);
	QSETF(ad_targ, fld::spawnflags, 445618, 0.0f);
	// ad_targ.waitmin = time + ad_LARGE_TIMER;   // Block touch function
	QSETF(ad_targ, fld::waitmin, 445621, G->time + G->ad_LARGE_TIMER);
	// ad_targ.ad_attack_finished = time + ad_LARGE_TIMER; // Block all functions
	QSETF(ad_targ, fld::ad_attack_finished, 445624, G->time + G->ad_LARGE_TIMER);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs_soc.qc:397
void ad_entity_hide (int ad_targ)
{
	QCPP_ENTERF(9771, 2);
	// if (ad_targ == world) return;   // Targ is wrong
	if (ad_targ == G->world)
	{
		QCPP_LEAVE(); return;
	}
	// ad_entity_stop(ad_targ);     // No world interaction
	qc::ad_entity_stop(ad_targ);
	// ad_targ.modelindex = 0;    // Make sure no model
	QSETF(ad_targ, fld::modelindex, 445632, 0.0f);
	// setmodel (ad_targ, "");    // invisible
	QBUILTIN(qb::setmodel, ad_targ, QSTR(53425, ""));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs_soc.qc:406
void ad_entity_remove (int ad_targ, float ad_removetime)
{
	QCPP_ENTERF(9772, 2);
	// if (ad_targ == world) return;   // Targ is wrong
	if (ad_targ == G->world)
	{
		QCPP_LEAVE(); return;
	}
	// ad_entity_hide(ad_targ);     // Prepare entity for removal
	qc::ad_entity_hide(ad_targ);
	// ad_targ.think = ad_SUB_Remove;   // Remove entity gradually
	QSETI(ad_targ, fld::think, 445643, G->ad_SUB_Remove);
	// ad_targ.nextthink = time + ad_removetime;
	QSETF(ad_targ, fld::nextthink, 445646, G->time + ad_removetime);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs_soc.qc:419
void ad_spawn_marker (glm::vec3 ad_marker_org, float ad_marker_type)
{
	QCPP_ENTERF(9773, 2);
	float t0;
	int ad_marker;
	// if (ad_query_configflag(ad_SVR_DEVHELPER)) return;
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_developer == 0) return;
	if (G->ad_developer == 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_marker = spawn();
	ad_marker = QBUILTINI(qb::spawn);
	// ad_marker.ad_classtype = ad_CT_DEVMARKER;
	QSETF(ad_marker, fld::ad_classtype, 445659, G->VR_WALLTORCH_KNOCK_SPEED_);
	// ad_marker.movetype = ad_MOVETYPE_NONE;
	QSETF(ad_marker, fld::movetype, 445661, 0.0f);
	// ad_marker.solid = ad_SOLID_NOT;
	QSETF(ad_marker, fld::solid, 445663, 0.0f);
	// setmodel(ad_marker, ad_MODEL_BROKEN);
	QBUILTIN(qb::setmodel, ad_marker, G->ad_MODEL_BROKEN);
	// setorigin(ad_marker, ad_marker_org);
	QBUILTIN(qb::setorigin, ad_marker, ad_marker_org);
	// setsize (ad_marker, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, ad_marker, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_marker.skin = ad_marker_type;
	QSETF(ad_marker, fld::skin, 445675, ad_marker_type);
	// ad_marker.frame = 0;
	QSETF(ad_marker, fld::frame, 445677, 0.0f);
	// if (ad_engine == ad_ENG_DPEXT) ad_marker.effects = ad_marker.effects + ad_EF_NOSHADOW;
	if (G->ad_engine == G->VR_ATT_DAGGER_)
	{
		QSETF(ad_marker, fld::effects, 445683, E(ad_marker)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs_soc.qc:444
void ad_spawn_arrow (glm::vec3 ad_marker_org, glm::vec3 ad_marker_ang, float ad_marker_type)
{
	QCPP_ENTERF(9774, 2);
	float t0;
	int ad_marker;
	// if (ad_query_configflag(ad_SVR_DEVHELPER)) return;
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_developer == 0) return;
	if (G->ad_developer == 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_marker = spawn();
	ad_marker = QBUILTINI(qb::spawn);
	// ad_marker.ad_classtype = ad_CT_DEVMARKER;
	QSETF(ad_marker, fld::ad_classtype, 445696, G->VR_WALLTORCH_KNOCK_SPEED_);
	// ad_marker.movetype = ad_MOVETYPE_NONE;
	QSETF(ad_marker, fld::movetype, 445698, 0.0f);
	// ad_marker.solid = ad_SOLID_NOT;
	QSETF(ad_marker, fld::solid, 445700, 0.0f);
	// setmodel(ad_marker, ad_MODEL_CORNER1);
	QBUILTIN(qb::setmodel, ad_marker, G->ad_MODEL_CORNER1);
	// setorigin(ad_marker, ad_marker_org);
	QBUILTIN(qb::setorigin, ad_marker, ad_marker_org);
	// setsize (ad_marker, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, ad_marker, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_marker.angles = ad_marker_ang;
	QSETV3(ad_marker, fld::angles, 445712, ad_marker_ang);
	// ad_marker.skin = ad_marker_type;
	QSETF(ad_marker, fld::skin, 445714, ad_marker_type);
	// ad_marker.frame = 0;
	QSETF(ad_marker, fld::frame, 445716, 0.0f);
	// ad_marker.alpha = 0.5 + random()*0.5;
	t0 = qbi::random() * 0.5f;
	QSETF(ad_marker, fld::alpha, 445721, 0.5f + t0);
	// if (ad_engine == ad_ENG_DPEXT) ad_marker.effects = ad_marker.effects + ad_EF_NOSHADOW;
	if (G->ad_engine == G->VR_ATT_DAGGER_)
	{
		QSETF(ad_marker, fld::effects, 445727, E(ad_marker)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs_soc.qc:471
int ad_spawn_devmarker (glm::vec3 ad_spawn_org)
{
	QCPP_ENTERF(9775, 1);
	int ad_spawn_ent;
	// ad_spawn_ent = spawn();
	ad_spawn_ent = QBUILTINI(qb::spawn);
	// ad_spawn_ent.ad_classtype = ad_CT_DEVMARKER;
	QSETF(ad_spawn_ent, fld::ad_classtype, 445732, G->VR_WALLTORCH_KNOCK_SPEED_);
	// ad_spawn_ent.movetype = ad_MOVETYPE_NONE;
	QSETF(ad_spawn_ent, fld::movetype, 445734, 0.0f);
	// ad_spawn_ent.solid = ad_SOLID_NOT;
	QSETF(ad_spawn_ent, fld::solid, 445736, 0.0f);
	// setmodel(ad_spawn_ent, ad_MODEL_BROKEN);
	QBUILTIN(qb::setmodel, ad_spawn_ent, G->ad_MODEL_BROKEN);
	// setorigin(ad_spawn_ent, ad_spawn_org);
	QBUILTIN(qb::setorigin, ad_spawn_ent, ad_spawn_org);
	// setsize (ad_spawn_ent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, ad_spawn_ent, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// return ad_spawn_ent;
	return QRET(ad_spawn_ent);
}

// ad/ad_subs_soc.qc:489
void ad_monster_devmarker (int ad_targ)
{
	QCPP_ENTERF(9776, 2);
	float t0;
	// if (ad_query_configflag(ad_SVR_DEVHELPER)) return;
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_developer == 0) return;
	if (G->ad_developer == 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_targ.movetype = ad_MOVETYPE_NONE;
	QSETF(ad_targ, fld::movetype, 445757, 0.0f);
	// ad_targ.solid = ad_SOLID_NOT;
	QSETF(ad_targ, fld::solid, 445759, 0.0f);
	// setmodel(ad_targ, ad_MODEL_BROKEN);
	QBUILTIN(qb::setmodel, ad_targ, G->ad_MODEL_BROKEN);
	// if (ad_targ.ad_nomonstercount == 1) ad_targ.skin = ad_SPNMARK_GREEN;
	if (E(ad_targ)->ad_nomonstercount == 1.0f)
	{
		QSETF(ad_targ, fld::skin, 445767, G->VR_ATT_DAGGER_);
		// else if (ad_targ.ad_delaymonstercount == 1) ad_targ.skin = ad_SPNMARK_GREEN;
	}
	else if (E(ad_targ)->ad_delaymonstercount == 1.0f)
	{
		QSETF(ad_targ, fld::skin, 445773, G->VR_ATT_DAGGER_);
		// else ad_targ.skin = ad_SPNMARK_BLUE;
	}
	else
	{
		QSETF(ad_targ, fld::skin, 445776, G->TRUE_);
		// ad_targ.frame = 0;
	}
	QSETF(ad_targ, fld::frame, 445778, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs_soc.qc:508
float ad_check_nightmare ()
{
	QCPP_ENTERF(9777, 3);
	// if (self.ad_nightmare == ad_TRUE) {
	if (E(G->self)->ad_nightmare == G->TRUE_)
	{
		// if (ad_skill_cvar != ad_TRUE) { ad_skill = cvar("skill"); ad_skill_cvar = ad_TRUE; }
		if (G->ad_skill_cvar != G->TRUE_)
		{
			G->ad_skill = QBUILTINF(qb::cvar, QSTR(51107, "skill"));
			G->ad_skill_cvar = G->TRUE_;
		}
		// if (ad_skill >= ad_SKILL_NIGHTMARE) return ad_FALSE;
		if (G->ad_skill >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			return QRET(0.0f);
		}
		// if (self.ad_bsporigin) ad_spawn_marker(ad_bmodel_origin(self), ad_SPNMARK_RED);
		if (E(G->self)->ad_bsporigin != 0.0f)
		{
			QSETV(OFS_PARM0, qc::ad_bmodel_origin(G->self));
			F(OFS_PARM1) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			QCPP_CALL(445800, 2, qct::ad_spawn_marker);
			// else ad_spawn_marker(self.origin, ad_SPNMARK_RED);
		}
		else
		{
			qc::ad_spawn_marker(E(G->self)->origin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// ad_entity_hide(self);
		}
		qc::ad_entity_hide(G->self);
		// return ad_TRUE;
		return QRET(G->TRUE_);
	}
	// return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_subs_soc.qc:533
float ad_check_coop ()
{
	QCPP_ENTERF(9778, 3);
	// if (self.ad_cooponly == ad_TRUE || self.ad_cooponly == ad_NEGATIVE) {
	if (E(G->self)->ad_cooponly == G->TRUE_ || E(G->self)->ad_cooponly == G->MGH_HORDE_SQUAD_CAT_ERROR_)
	{
		// if (ad_coop_cvar != ad_TRUE) { coop = cvar("coop"); ad_coop_cvar = ad_TRUE; }
		if (G->ad_coop_cvar != G->TRUE_)
		{
			G->coop = QBUILTINF(qb::cvar, QSTR(56024, "coop"));
			G->ad_coop_cvar = G->TRUE_;
		}
		// if (self.ad_cooponly == ad_TRUE && coop == ad_TRUE) return ad_FALSE;
		if ((E(G->self)->ad_cooponly == G->TRUE_) && (G->coop == G->TRUE_))
		{
			return QRET(0.0f);
		}
		// else if (self.ad_cooponly == ad_NEGATIVE && coop == ad_FALSE) return ad_FALSE;
		if ((E(G->self)->ad_cooponly == G->MGH_HORDE_SQUAD_CAT_ERROR_) && (G->coop == G->cVR_OffHand))
		{
			return QRET(0.0f);
		}
		// if (self.ad_bsporigin) ad_spawn_marker(ad_bmodel_origin(self), ad_SPNMARK_PURPLE);
		if (E(G->self)->ad_bsporigin != 0.0f)
		{
			QSETV(OFS_PARM0, qc::ad_bmodel_origin(G->self));
			F(OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			QCPP_CALL(445841, 2, qct::ad_spawn_marker);
			// else ad_spawn_marker(self.origin, ad_SPNMARK_PURPLE);
		}
		else
		{
			qc::ad_spawn_marker(E(G->self)->origin, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// ad_entity_hide(self);
		}
		qc::ad_entity_hide(G->self);
		// return ad_TRUE;
		return QRET(G->TRUE_);
	}
	// return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_subs_soc.qc:566
void ad_clear_trigstrs (int ad_targ)
{
	QCPP_ENTERF(9779, 3);
	// if (ad_targ.target != "") ad_targ.target = ad_string_null;
	if (QI(QCPP_SNE(E(ad_targ)->target, QSTR(53425, ""))))
	{
		QSETI(ad_targ, fld::target, 445853, G->ad_string_null);
	}
	// if (ad_targ.ad_target2 != "") ad_targ.ad_target2 = ad_string_null;
	if (QI(QCPP_SNE(E(ad_targ)->ad_target2, QSTR(53425, ""))))
	{
		QSETI(ad_targ, fld::ad_target2, 445858, G->ad_string_null);
	}
	// if (ad_targ.killtarget != "") ad_targ.killtarget = ad_string_null;
	if (QI(QCPP_SNE(E(ad_targ)->killtarget, QSTR(53425, ""))))
	{
		QSETI(ad_targ, fld::killtarget, 445863, G->ad_string_null);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs_soc.qc:578
void ad_model_fade ()
{
	QCPP_ENTERF(9780, 8);
	// self.alpha = 1 - ((time - self.ltime) / 1);
	QSETF(G->self, fld::alpha, 445869, 1.0f - (G->time - E(G->self)->ltime));
	// if (self.alpha > 1) self.alpha = 1;
	if (E(G->self)->alpha > 1.0f)
	{
		QSETF(G->self, fld::alpha, 445874, 1.0f);
		// else if (self.alpha <= 0) {
	}
	else if (E(G->self)->alpha <= 0.0f)
	{
		// self.alpha = 0;
		QSETF(G->self, fld::alpha, 445880, 0.0f);
		// self.modelindex = 0; // Make sure no model
		QSETF(G->self, fld::modelindex, 445882, 0.0f);
		// self.model = "";
		QSETI(G->self, fld::model, 445884, QSTR(53425, ""));
		// if (self.height == 0) {
		if (E(G->self)->height == 0.0f)
		{
			// self.think = ad_SUB_Remove;
			QSETI(G->self, fld::think, 445889, G->ad_SUB_Remove);
			// self.nextthink = time + 1;
			QSETF(G->self, fld::nextthink, 445892, G->time + 1.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + ad_FADEMODEL_TIME;
	QSETF(G->self, fld::nextthink, 445896, G->time + G->ad_FADEMODEL_TIME);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_subs_soc.qc:611
float ad_SUB_ChanceAttack ()
{
	QCPP_ENTERF(9781, 5);
	float ad_chrange, ad_chskill, ad_chance, t0;
	// ad_chrange = ad_chskill = 0;     // taniwha patch
	ad_chskill = 0.0f;
	ad_chrange = 0.0f;
	// if (self.ad_enemydist > ad_MON_MAX_RANGE) ad_chance =  0.05;
	if (E(G->self)->ad_enemydist > G->VR_DUMMY_HEALTH_)
	{
		ad_chance = 0.0500000007f;
		// else if (self.ad_enemydist < ad_MON_RANGE_MELEE) ad_chance = 0.95;
	}
	else if (E(G->self)->ad_enemydist < G->TOOCLOSE_CHARMER_DISTANCE_)
	{
		ad_chance = 0.949999988f;
		// else {
		// ad_chrange = ((ad_MON_MAX_RANGE - self.ad_enemydist) / ad_MON_STEPRANGE) / 10;
	}
	else
	{
		ad_chrange = ((G->VR_DUMMY_HEALTH_ - E(G->self)->ad_enemydist) / G->VR_SHOVE_MINSPEED_) / 10.0f;
		// ad_chskill = ((ad_skill-ad_SKILL_HARD)*0.1);
		ad_chskill = (G->ad_skill - G->VR_ATT_DAGGER_) * 0.100000001f;
		// ad_chance = ad_chrange + ad_chskill;
		ad_chance = ad_chrange + ad_chskill;
		// if (ad_chance > 0.95) ad_chance = 0.95;
		if (ad_chance > 0.949999988f)
		{
			ad_chance = 0.949999988f;
			// else if (ad_chance < 0.05) ad_chance = 0.05;
		}
		else if (ad_chance < 0.0500000007f)
		{
			ad_chance = 0.0500000007f;
		}
		// if (random() < ad_chance) return ad_TRUE;
	}
	t0 = qbi::random() < ad_chance;
	if (QI(t0))
	{
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_subs_soc.qc:642
float ad_SUB_SkillAttack (float ad_min_time, float ad_ranbase_time)
{
	QCPP_ENTERF(9782, 4);
	float ad_ran_time, ad_sub_time, t0;
	// ad_ran_time = ad_ranbase_time + ((ad_SKILL_NIGHTMARE - ad_skill) * 0.5);
	ad_ran_time = ad_ranbase_time + ((G->QVR_HS_LEFT_SHOULDER_HOLSTER_ - G->ad_skill) * 0.5f);
	// ad_sub_time = ad_min_time + (ad_ran_time * random());
	t0 = ad_ran_time * qbi::random();
	ad_sub_time = ad_min_time + t0;
	// return ad_sub_time;
	return QRET(ad_sub_time);
}

// ad/ad_subs_soc.qc:659
glm::vec3 ad_SUB_Tracking (glm::vec3 ad_iorg, glm::vec3 ad_org_offset, int ad_targ, float ad_zspeed)
{
	QCPP_ENTERF(9783, 2);
	float ad_diff;
	glm::vec3 ad_vec, ad_org, v0;
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(ad_org_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_org_offset);
	// ad_diff = vlen(ad_iorg - ad_org) / ad_zspeed;  // Workout difference
	ad_diff = qbi::vlen(ad_iorg - ad_org) / ad_zspeed;
	// ad_vec = ad_targ.velocity;
	ad_vec = E(ad_targ)->velocity;
	// if (ad_targ.flags & ad_FL_MONSTER) ad_vec_z = 0; // Flatten Z axis for monsters
	if ((float)((int)E(ad_targ)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		ad_vec.z = 0.0f;
		// else ad_vec_z = ad_vec_z * 0.2;    // Aim for headshot with players
	}
	else
	{
		ad_vec.z = ad_vec.z * 0.200000003f;
		// ad_iorg = ad_targ.origin + ad_diff * ad_vec;  // Refine target origin
	}
	ad_iorg = E(ad_targ)->origin + (ad_diff * ad_vec);
	// return ad_iorg;
	return QRET(ad_iorg);
}

// ad/ad_subs_soc.qc:684
float ad_SUB_Elevation (float ad_theta, glm::vec3 ad_sorg, glm::vec3 ad_mdest, float ad_zspeed)
{
	QCPP_ENTERF(9784, 3);
	float t2 = F(86474); // (read before written on a path: the VM's slot)
	float ad_a, ad_b, ad_c, y, z, ad_tan_theta, ad_dist, ad_sperc, t1;
	glm::vec3 ad_ofs, ad_vec, ad_eorg;
	// if (self.ad_classtype == ad_CT_MONSPIDER) ad_mdest = ad_mdest + ad_ELEV_SPID_OFS;
	if (E(G->self)->ad_classtype == G->ad_CT_MONSPIDER)
	{
		ad_mdest = ad_mdest + G->ad_ELEV_SPID_OFS;
		// else ad_mdest = ad_mdest + ad_ELEV_VIEW_OFS;
	}
	else
	{
		ad_mdest = ad_mdest + G->ad_ELEV_VIEW_OFS;
		// if (self.ad_classgroup != ad_CG_ZOMBIE && self.ad_classtype != ad_CT_MONSPIDER
	}
	t1 = E(G->self)->ad_classgroup != G->ad_CG_ZOMBIE;
	if (QI(t1))
	{
		t2 = E(G->self)->ad_classtype != G->ad_CT_MONSPIDER;
	}
	t1 = t1 && t2;
	// && self.ad_classtype != ad_CT_MONBOGLORD) {
	if (QI(t1))
	{
		t2 = E(G->self)->ad_classtype != G->ad_CT_MONBOGLORD;
	}
	if (t1 && t2)
	{
		// ad_vec = ad_mdest - ad_sorg;
		ad_vec = ad_mdest - ad_sorg;
		// ad_dist = vlen(ad_vec);
		ad_dist = qbi::vlen(ad_vec);
		// ad_vec = normalize(ad_vec);
		ad_vec = qbi::normalize(ad_vec);
		// ad_sperc = 0.45 + ad_skill*0.15;
		ad_sperc = 0.449999988f + (G->ad_skill * 0.150000006f);
		// ad_eorg = ad_sorg + (ad_vec * (ad_dist*ad_sperc));
		ad_eorg = ad_sorg + (ad_vec * (ad_dist * ad_sperc));
		// ad_ofs = ad_eorg - ad_sorg;
		ad_ofs = ad_eorg - ad_sorg;
		// else ad_ofs = ad_mdest - ad_sorg;
	}
	else
	{
		ad_ofs = ad_mdest - ad_sorg;
		// z = ad_ofs_z;
	}
	z = ad_ofs.z;
	// ad_ofs_z = 0;
	ad_ofs.z = 0.0f;
	// y = vlen(ad_ofs);
	y = qbi::vlen(ad_ofs);
	// ad_a = 0.5 * ad_map_gravity * y * y / (ad_zspeed * ad_zspeed);
	ad_a = (((0.5f * G->ad_map_gravity) * y) * y) / (ad_zspeed * ad_zspeed);
	// ad_b = -y;
	ad_b = 0.0f - y;
	// ad_c = ad_a + z;
	ad_c = ad_a + z;
	// if(ad_b*ad_b < 4*ad_a*ad_c) return ad_ELEV_DEFAULT;
	if ((ad_b * ad_b) < ((4.0f * ad_a) * ad_c))
	{
		return QRET(G->IID_LAVA_NAILGUN_);
	}
	// ad_tan_theta = ad_mathlib_tan(ad_theta);
	ad_tan_theta = qc::ad_mathlib_tan(ad_theta);
	// ad_theta = ad_mathlib_atan2(ad_a*ad_tan_theta*ad_tan_theta - ad_c, 2*ad_a*ad_tan_theta + ad_b);
	ad_theta = qc::ad_mathlib_atan2(((ad_a * ad_tan_theta) * ad_tan_theta) - ad_c, ((2.0f * ad_a) * ad_tan_theta) + ad_b);
	// while(ad_theta > 90) ad_theta = ad_theta - 180;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_theta > 90.0f)) break;
		ad_theta = ad_theta - 180.0f;
	}
	// return ad_theta;
	return QRET(ad_theta);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_gen_unique_no ()
{
	float *const qg = qcvm->globals;
	qc::ad_gen_unique_no (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_attack_vector ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_attack_vector (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void ad_CheckZeroVector ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_CheckZeroVector (QV(OFS_PARM0));
}
void ad_CheckRangeVector ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_CheckRangeVector (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void ad_bbox_volume ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_bbox_volume (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void ad_bmodel_origin ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_bmodel_origin (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void ad_bmodel_bborigin ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_bmodel_bborigin (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void ad_vecrand ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_vecrand (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QSETV(OFS_RETURN, r);
}
void ad_trigger_strs ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_strs (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void ad_trigger_ent ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_ent (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void ad_ent_floorcheck ()
{
	float *const qg = qcvm->globals;
	qc::ad_ent_floorcheck (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_check_skycontent ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_check_skycontent (QV(OFS_PARM0));
}
void ad_check_skyvector ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_check_skyvector (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void ad_entity_pcontent ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_entity_pcontent (QV(OFS_PARM0));
}
void ad_update_hud_totals ()
{
	float *const qg = qcvm->globals;
	qc::ad_update_hud_totals (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_entity_stop ()
{
	float *const qg = qcvm->globals;
	qc::ad_entity_stop (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_entity_hide ()
{
	float *const qg = qcvm->globals;
	qc::ad_entity_hide (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_entity_remove ()
{
	float *const qg = qcvm->globals;
	qc::ad_entity_remove (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_spawn_marker ()
{
	float *const qg = qcvm->globals;
	qc::ad_spawn_marker (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_spawn_arrow ()
{
	float *const qg = qcvm->globals;
	qc::ad_spawn_arrow (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_spawn_devmarker ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::ad_spawn_devmarker (QV(OFS_PARM0));
}
void ad_monster_devmarker ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_devmarker (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_check_nightmare ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_check_nightmare ();
}
void ad_check_coop ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_check_coop ();
}
void ad_clear_trigstrs ()
{
	float *const qg = qcvm->globals;
	qc::ad_clear_trigstrs (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_model_fade ()
{
	float *const qg = qcvm->globals;
	qc::ad_model_fade ();
	QCPP_DONEG();
}
void ad_SUB_ChanceAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_SUB_ChanceAttack ();
}
void ad_SUB_SkillAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_SUB_SkillAttack (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_SUB_Tracking ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_SUB_Tracking (QV(OFS_PARM0), QV(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
	QSETV(OFS_RETURN, r);
}
void ad_SUB_Elevation ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_SUB_Elevation (F(OFS_PARM0), QV(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
}
} // namespace qct
