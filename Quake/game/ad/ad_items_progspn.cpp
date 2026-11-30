// ad_items_progspn.cpp -- the game code of QuakeC's ad/ad_items_progspn.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_items.h"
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
constexpr int think = 44;
constexpr int touch = 42;
constexpr int nextthink = 46;
constexpr int effects = 32;
constexpr int modelindex = 0;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int ad_estate = 3338;
constexpr int takedamage = 59;
constexpr int avelocity = 22;
constexpr int velocity = 16;
constexpr int ad_item_skinanim_no = 3254;
constexpr int skin = 31;
constexpr int state = 529;
constexpr int ad_item_skinanim = 3252;
constexpr int frame = 30;
constexpr int angles = 19;
constexpr int origin_z = 12;
constexpr int ad_part_active = 3711;
constexpr int ad_respawn_style = 3300;
constexpr int ad_respawn_ofs = 3301;
constexpr int items = 58;
constexpr int ad_moditems = 3188;
constexpr int ad_part_emitter = 3704;
constexpr int ad_part_style = 3709;
constexpr int angles_y = 20;
constexpr int ad_frame_box = 3248;
constexpr int ad_attachment = 3257;
constexpr int owner = 95;
constexpr int flags = 76;
constexpr int targetname = 91;
constexpr int goalentity = 88;
constexpr int ad_movetarget = 3064;
constexpr int ad_waitmin2 = 3087;
constexpr int waitmin = 537;
constexpr int ad_sighttarget = 3095;
constexpr int ad_progspawncont = 3284;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int target = 90;
constexpr int ad_target2 = 3220;
constexpr int ad_bbmaxs = 3206;
constexpr int ad_bbmins = 3203;
constexpr int oldorigin = 13;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int spawn = 13;
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int ftos = 23;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_items_progspn.qc:35
void ad_item_proglist_setup (int ad_targ)
{
	QCPP_ENTERF(10590, 3);
	// if (!(ad_targ.flags & ad_FL_ITEM)) return;// Only works with items
	if (!QI((float)((int)E(ad_targ)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_)))
	{
		QCPP_LEAVE(); return;
	}
	// ad_targ.touch = ad_targ.think = ad_SUB_Null; // No more thinking/animation
	QSETI(ad_targ, fld::think, 504068, G->ad_SUB_Null);
	QSETI(ad_targ, fld::touch, 504070, G->ad_SUB_Null);
	// ad_targ.nextthink = -1;    // Never fire think
	QSETF(ad_targ, fld::nextthink, 504072, -1.0f);
	// ad_targ.effects = 0;     // reset effects
	QSETF(ad_targ, fld::effects, 504074, 0.0f);
	// ad_targ.modelindex = 0;    // Make sure no model
	QSETF(ad_targ, fld::modelindex, 504076, 0.0f);
	// setmodel (ad_targ, "");    // invisible
	QBUILTIN(qb::setmodel, ad_targ, QSTR(53425, ""));
	// setsize (ad_targ, ad_VEC_ORIGIN, ad_VEC_ORIGIN); // No size, no impact
	QBUILTIN(qb::setsize, ad_targ, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_targ.movetype = ad_MOVETYPE_NONE;  // Stationary
	QSETF(ad_targ, fld::movetype, 504085, 0.0f);
	// ad_targ.solid = ad_SOLID_NOT;    // no world interaction
	QSETF(ad_targ, fld::solid, 504087, 0.0f);
	// ad_targ.ad_estate = ad_ESTATE_OFF;   // Entity state off
	QSETF(ad_targ, fld::ad_estate, 504089, G->VR_ATT_DAGGER_);
	// ad_targ.takedamage = ad_DAMAGE_NO;  // No pain/death triggers
	QSETF(ad_targ, fld::takedamage, 504091, 0.0f);
	// ad_targ.velocity = ad_targ.avelocity = '0 0 0'; // Frozen inplace
	QSETV3(ad_targ, fld::avelocity, 504093, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(ad_targ, fld::velocity, 504095, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items_progspn.qc:53
void ad_item_progspawn_animateskin ()
{
	QCPP_ENTERF(10591, 3);
	// if (self.state == ad_STATE_OFF) return;
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_item_skinanim == ad_FALSE) return;
	if (E(G->self)->ad_item_skinanim == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_item_skinanim_no = self.ad_item_skinanim_no + 1;
	QSETF(G->self, fld::ad_item_skinanim_no, 504108, E(G->self)->ad_item_skinanim_no + 1.0f);
	// if (self.ad_item_skinanim_no > ad_MODEL_ANIM_RANGE) {
	if (E(G->self)->ad_item_skinanim_no > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.ad_item_skinanim_no = 0;
		QSETF(G->self, fld::ad_item_skinanim_no, 504113, 0.0f);
	}
	// self.skin = self.ad_item_skinanim_no;
	QSETF(G->self, fld::skin, 504116, E(G->self)->ad_item_skinanim_no);
	// self.think = ad_item_progspawn_animateskin;
	QSETI(G->self, fld::think, 504118, G->ad_item_progspawn_animateskin);
	// self.nextthink = time + (ad_MODEL_ANIM_SPEED * 0.1);
	QSETF(G->self, fld::nextthink, 504121, G->time + 0.300000012f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items_progspn.qc:74
void ad_item_progspawn_fx (glm::vec3 ad_org)
{
	QCPP_ENTERF(10592, 3);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_TELEPORT);
	qc::WriteByte(G->cVR_OffHand, G->IID_WETSUIT_);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_x);
	qc::WriteCoord(G->cVR_OffHand, ad_org.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_y);
	qc::WriteCoord(G->cVR_OffHand, ad_org.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_org_z);
	qc::WriteCoord(G->cVR_OffHand, ad_org.z);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items_progspn.qc:84
void ad_item_progspawn_off (int ad_targ)
{
	QCPP_ENTERF(10593, 7);
	int t0;
	// ad_targ.movetype = ad_MOVETYPE_NONE;
	QSETF(ad_targ, fld::movetype, 504140, 0.0f);
	// ad_targ.solid = ad_SOLID_NOT;
	QSETF(ad_targ, fld::solid, 504142, 0.0f);
	// setmodel (ad_targ, "");
	QBUILTIN(qb::setmodel, ad_targ, QSTR(53425, ""));
	// setsize (ad_targ, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, ad_targ, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (ad_targ.ad_attachment) {
	if (E(ad_targ)->ad_attachment)
	{
		// setmodel(ad_targ.ad_attachment,"");
		QBUILTIN(qb::setmodel, QF(E(ad_targ)->ad_attachment), QSTR(53425, ""));
		// setsize(ad_targ.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, QF(E(ad_targ)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	}
	// ad_targ.state = ad_STATE_OFF;
	QSETF(ad_targ, fld::state, 504160, G->VR_ATT_DAGGER_);
	// ad_targ.ad_item_skinanim = ad_FALSE;
	QSETF(ad_targ, fld::ad_item_skinanim, 504162, 0.0f);
	// if (ad_query_configflag(ad_SVR_PARTICLES) && ad_targ.ad_part_emitter)
	t0 = QI(qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
	if (QF(t0) && QF(E(ad_targ)->ad_part_emitter))
	{
		// ad_misc_particle_off(ad_targ.ad_part_emitter);
		qc::ad_misc_particle_off(QI(QF(E(ad_targ)->ad_part_emitter)));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items_progspn.qc:106
void ad_item_progspawn_on (int ad_targ, int ad_spnlist)
{
	QCPP_ENTERF(10594, 11);
	float t1;
	int t0;
	// ad_targ.movetype = ad_MOVETYPE_NONE;
	QSETF(ad_targ, fld::movetype, 504174, 0.0f);
	// ad_targ.solid = ad_SOLID_TRIGGER;
	QSETF(ad_targ, fld::solid, 504176, G->TRUE_);
	// ad_targ.skin = ad_targ.frame = 0;
	QSETF(ad_targ, fld::frame, 504178, 0.0f);
	QSETF(ad_targ, fld::skin, 504180, 0.0f);
	// setmodel (ad_targ, ad_spnlist.mdl);
	QBUILTIN(qb::setmodel, ad_targ, QF(E(ad_spnlist)->mdl));
	// setsize (ad_targ, ad_spnlist.ad_bbmins, ad_spnlist.ad_bbmaxs);
	QBUILTIN(qb::setsize, ad_targ, E(ad_spnlist)->ad_bbmins, E(ad_spnlist)->ad_bbmaxs);
	// setorigin (ad_targ, ad_targ.oldorigin);
	QBUILTIN(qb::setorigin, ad_targ, E(ad_targ)->oldorigin);
	// ad_targ.velocity = '0 0 0';
	QSETV3(ad_targ, fld::velocity, 504192, glm::vec3(0.0f, 0.0f, 0.0f));
	// ad_targ.angles = '0 0 0';
	QSETV3(ad_targ, fld::angles, 504194, glm::vec3(0.0f, 0.0f, 0.0f));
	// ad_targ.state = ad_STATE_ON;
	QSETF(ad_targ, fld::state, 504196, G->TRUE_);
	// ad_targ.ad_estate = ad_ESTATE_ON;
	QSETF(ad_targ, fld::ad_estate, 504198, G->TRUE_);
	// if (ad_spnlist.ad_bbmins_z < 0) ad_targ.origin_z = ad_targ.oldorigin_z - ad_spnlist.ad_bbmins_z;
	if (E(ad_spnlist)->ad_bbmins.z < 0.0f)
	{
		t0 = QI(E(ad_targ)->oldorigin.z - E(ad_spnlist)->ad_bbmins.z);
		QSETF(ad_targ, fld::origin_z, 504206, QF(t0));
	}
	// ad_targ.ad_part_active = ad_spnlist.ad_part_active;
	QSETF(ad_targ, fld::ad_part_active, 504209, E(ad_spnlist)->ad_part_active);
	// ad_targ.ad_respawn_style = ad_spnlist.ad_respawn_style;
	QSETF(ad_targ, fld::ad_respawn_style, 504212, E(ad_spnlist)->ad_respawn_style);
	// ad_targ.ad_respawn_ofs = ad_spnlist.ad_respawn_ofs;
	QSETV3(ad_targ, fld::ad_respawn_ofs, 504215, E(ad_spnlist)->ad_respawn_ofs);
	// ad_targ.items = ad_spnlist.items;
	QSETF(ad_targ, fld::items, 504218, E(ad_spnlist)->items);
	// ad_targ.ad_moditems = ad_spnlist.ad_moditems;
	QSETF(ad_targ, fld::ad_moditems, 504221, E(ad_spnlist)->ad_moditems);
	// if (ad_query_configflag(ad_SVR_PARTICLES) == ad_SVR_PARTICLES) {
	F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (F(OFS_RETURN) == G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		// if (ad_spnlist.spawnflags & ad_ITEM_NOEFFECTS && ad_targ.ad_part_emitter)
		t0 = QI((float)((int)E(ad_spnlist)->spawnflags & (int)G->VR_HANDGUARD_MAIN_));
		if (QF(t0) && QF(E(ad_targ)->ad_part_emitter))
		{
			// ad_misc_particle_off(ad_targ.ad_part_emitter);
			qc::ad_misc_particle_off(QI(QF(E(ad_targ)->ad_part_emitter)));
			// else if (ad_targ.ad_part_active < 1 && ad_targ.ad_part_emitter)
		}
		else if ((E(ad_targ)->ad_part_active < 1.0f) && QF(E(ad_targ)->ad_part_emitter))
		{
			// ad_misc_particle_off(ad_targ.ad_part_emitter);
			qc::ad_misc_particle_off(QI(QF(E(ad_targ)->ad_part_emitter)));
			// else if (ad_targ.ad_part_active > 0) {
		}
		else if (E(ad_targ)->ad_part_active > 0.0f)
		{
			// if (!ad_targ.ad_part_emitter)
			if (!E(ad_targ)->ad_part_emitter)
			{
				// ad_targ.ad_part_emitter = ad_spawn_pemitter(ad_targ, ad_targ, ad_targ.ad_part_active, ad_PARTICLE_START_ON);
				I(OFS_RETURN) = qc::ad_spawn_pemitter(ad_targ, ad_targ, E(ad_targ)->ad_part_active, G->VR_ATT_DAGGER_);
				QSETI(ad_targ, fld::ad_part_emitter, 504254, I(OFS_RETURN));
				// else {
				// ad_targ.ad_part_emitter.ad_part_style = ad_targ.ad_part_active;
			}
			else
			{
				QSETF(E(ad_targ)->ad_part_emitter, fld::ad_part_style, 504259, E(ad_targ)->ad_part_active);
				// ad_misc_particle_style(ad_targ.ad_part_emitter);
				qc::ad_misc_particle_style(QI(QF(E(ad_targ)->ad_part_emitter)));
				// ad_misc_particle_on(ad_targ.ad_part_emitter);
				qc::ad_misc_particle_on(QI(QF(E(ad_targ)->ad_part_emitter)));
				// if (ad_spnlist.ad_classgroup == ad_CG_AMMOITEM) {
			}
		}
	}
	if (E(ad_spnlist)->ad_classgroup == G->MAX_CHARMER_DISTANCE_)
	{
		// if (ad_spnlist.angles_y < 1) ad_targ.angles_y = rint(random()*359);
		if (E(ad_spnlist)->angles.y < 1.0f)
		{
			F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
			QSETF(ad_targ, fld::angles_y, 504274, F(OFS_RETURN));
			// else ad_targ.angles = ad_spnlist.angles;
		}
		else
		{
			QSETV3(ad_targ, fld::angles, 504278, E(ad_spnlist)->angles);
			// if (ad_spnlist.ad_frame_override) {
		}
		if (E(ad_spnlist)->ad_frame_override != 0.0f)
		{
			// if (ad_spnlist.ad_frame_box == -1) ad_targ.frame = rint(1 + random()*6);
			if (E(ad_spnlist)->ad_frame_box == -1.0f)
			{
				t0 = QI(qbi::random() * 6.0f);
				F(OFS_RETURN) = qbi::rint(1.0f + QF(t0));
				QSETF(ad_targ, fld::frame, 504290, F(OFS_RETURN));
				// else if (ad_spnlist.ad_frame_box > 7) ad_spnlist.ad_frame_box = 1;
			}
			else if (E(ad_spnlist)->ad_frame_box > 7.0f)
			{
				QSETF(ad_spnlist, fld::ad_frame_box, 504296, 1.0f);
			}
			// if (ad_spnlist.ad_frame_box > 0) ad_targ.frame = ad_spnlist.ad_frame_box;
			if (E(ad_spnlist)->ad_frame_box > 0.0f)
			{
				QSETF(ad_targ, fld::frame, 504302, E(ad_spnlist)->ad_frame_box);
			}
			// if (ad_targ.ad_attachment) {
			if (E(ad_targ)->ad_attachment)
			{
				// setmodel(ad_targ.ad_attachment,"");
				QBUILTIN(qb::setmodel, QF(E(ad_targ)->ad_attachment), QSTR(53425, ""));
				// setsize(ad_targ.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
				QBUILTIN(qb::setsize, QF(E(ad_targ)->ad_attachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
			}
			// else if (ad_spnlist.spawnflags & ad_A_LID && ad_spnlist.ad_headmdl != "") {
		}
		else
		{
			t0 = QI((float)((int)E(ad_spnlist)->spawnflags & (int)G->VR_ATT_DAGGER_));
			t1 = QF(t0) != 0.0f;
			if (QI(t1))
			{
				t1 = QCPP_SNE(E(ad_spnlist)->ad_headmdl, QSTR(53425, ""));
			}
			if (QF(t0) && t1)
			{
				// if (!ad_targ.ad_attachment) {
				if (!E(ad_targ)->ad_attachment)
				{
					// ad_targ.ad_attachment = spawn();
					QBUILTIN(qb::spawn);
					QSETI(ad_targ, fld::ad_attachment, 504325, I(OFS_RETURN));
					// ad_targ.ad_attachment.owner = ad_targ;
					QSETI(E(ad_targ)->ad_attachment, fld::owner, 504328, ad_targ);
				}
				// ad_targ.ad_attachment.solid = ad_SOLID_NOT;
				QSETF(E(ad_targ)->ad_attachment, fld::solid, 504331, 0.0f);
				// ad_targ.ad_attachment.movetype = ad_targ.movetype;
				QSETF(E(ad_targ)->ad_attachment, fld::movetype, 504335, E(ad_targ)->movetype);
				// setmodel(ad_targ.ad_attachment, ad_spnlist.ad_headmdl);
				QBUILTIN(qb::setmodel, QF(E(ad_targ)->ad_attachment), QF(E(ad_spnlist)->ad_headmdl));
				// setsize (ad_targ.ad_attachment, ad_targ.mins, ad_targ.maxs);
				QBUILTIN(qb::setsize, QF(E(ad_targ)->ad_attachment), E(ad_targ)->mins, E(ad_targ)->maxs);
				// setorigin(ad_targ.ad_attachment, ad_targ.origin + '0 0 1');
				QBUILTIN(qb::setorigin, QF(E(ad_targ)->ad_attachment), E(ad_targ)->origin + glm::vec3(0.0f, 0.0f, 1.0f));
				// ad_targ.ad_attachment.flags = ad_targ.ad_attachment.flags - (ad_targ.ad_attachment.flags & ad_FL_ONGROUND);
				t1 = E(E(ad_targ)->ad_attachment)->flags - (float)((int)E(E(ad_targ)->ad_attachment)->flags & (int)G->FL_ONGROUND_);
				QSETF(E(ad_targ)->ad_attachment, fld::flags, 504356, t1);
				// ad_targ.ad_attachment.angles = ad_targ.angles;
				QSETV3(E(ad_targ)->ad_attachment, fld::angles, 504360, E(ad_targ)->angles);
				// if (ad_spnlist.ad_frame_box == 0) ad_targ.ad_attachment.frame = rint(1 + random()*6);
				if (E(ad_spnlist)->ad_frame_box == 0.0f)
				{
					t0 = E(ad_targ)->ad_attachment;
					t1 = qbi::random() * 6.0f;
					F(OFS_RETURN) = qbi::rint(1.0f + t1);
					QSETF(t0, fld::frame, 504370, F(OFS_RETURN));
					// else if (ad_spnlist.ad_frame_box > 7) ad_spnlist.ad_frame_box = 1;
				}
				else if (E(ad_spnlist)->ad_frame_box > 7.0f)
				{
					QSETF(ad_spnlist, fld::ad_frame_box, 504376, 1.0f);
				}
				// if (ad_spnlist.ad_frame_box > 0) ad_targ.ad_attachment.frame = ad_spnlist.ad_frame_box;
				if (E(ad_spnlist)->ad_frame_box > 0.0f)
				{
					QSETF(E(ad_targ)->ad_attachment, fld::frame, 504383, E(ad_spnlist)->ad_frame_box);
				}
				// if (ad_targ.ad_classtype == ad_CT_AMMOSHELLS) ad_targ.ad_attachment.skin = ad_targ.skin;
				if (E(ad_targ)->ad_classtype == G->ad_CT_AMMOSHELLS)
				{
					QSETF(E(ad_targ)->ad_attachment, fld::skin, 504390, E(ad_targ)->skin);
					// else ad_targ.ad_attachment.skin = 2 + ad_targ.skin;
				}
				else
				{
					QSETF(E(ad_targ)->ad_attachment, fld::skin, 504396, 2.0f + E(ad_targ)->skin);
					// if (ad_spnlist.ad_classgroup == ad_CG_ARMOR) ad_targ.skin = ad_spnlist.skin;
				}
			}
		}
	}
	if (E(ad_spnlist)->ad_classgroup == G->ad_CG_ARMOR)
	{
		QSETF(ad_targ, fld::skin, 504402, E(ad_spnlist)->skin);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_spnlist.ad_classgroup == ad_CG_KEY) ad_targ.skin = ad_spnlist.skin;
	if (E(ad_spnlist)->ad_classgroup == G->VR_GRENSHOT_KNOCK_MIN_)
	{
		QSETF(ad_targ, fld::skin, 504409, E(ad_spnlist)->skin);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_spnlist.ad_classtype == ad_CT_AMMOITEMPACK) ad_targ.skin = ad_spnlist.ad_exactskin;
	if (E(ad_spnlist)->ad_classtype == G->ad_CT_AMMOITEMPACK)
	{
		QSETF(ad_targ, fld::skin, 504416, E(ad_spnlist)->ad_exactskin);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_spnlist.ad_classgroup == ad_CG_HEALTH && ad_spnlist.ad_item_skinanim) {
	if ((E(ad_spnlist)->ad_classgroup == G->VR_SHOVE_MINSPEED_) && E(ad_spnlist)->ad_item_skinanim)
	{
		// ad_targ.ad_item_skinanim = ad_spnlist.ad_item_skinanim;
		QSETF(ad_targ, fld::ad_item_skinanim, 504425, E(ad_spnlist)->ad_item_skinanim);
		// ad_targ.ad_item_skinanim_no = 0;
		QSETF(ad_targ, fld::ad_item_skinanim_no, 504427, 0.0f);
		// ad_targ.think = ad_item_progspawn_animateskin;
		QSETI(ad_targ, fld::think, 504429, G->ad_item_progspawn_animateskin);
		// ad_targ.nextthink = time + 0.1;
		QSETF(ad_targ, fld::nextthink, 504432, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items_progspn.qc:217
void ad_item_progspawn_touch ()
{
	QCPP_ENTERF(10595, 3);
	float t0;
	int ad_oself;
	// if (self.ad_touchedvoid) {ad_entity_hide(self); return;}
	if (E(G->self)->ad_touchedvoid != 0.0f)
	{
		qc::ad_entity_hide(G->self);
		QCPP_LEAVE(); return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if ( other.health < 1 ) return;
	if (E(G->other)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if ( other.flags & ad_FL_NOTARGET ) return;
	if ((float)((int)E(G->other)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_OFF) return;
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.owner.state == ad_STATE_OFF) return;
	if (E(E(G->self)->owner)->state == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.owner.ad_movetarget.ad_classgroup == ad_CG_HEALTH) {
	if (E(E(E(G->self)->owner)->ad_movetarget)->ad_classgroup == G->VR_SHOVE_MINSPEED_)
	{
		// if (ad_health_pickupcondition(other, self.owner.ad_movetarget)) return;
		t0 = qc::ad_health_pickupcondition(G->other, QI(QF(E(E(G->self)->owner)->ad_movetarget))) != 0.0f;
		if (!QI(t0)) goto s504526;
		QCPP_LEAVE(); return;
	}
	// else if (self.owner.ad_movetarget.ad_classgroup == ad_CG_ARMOR) {
	if (E(E(E(G->self)->owner)->ad_movetarget)->ad_classgroup == G->ad_CG_ARMOR)
	{
		// if (ad_armor_pickupcondition(other, self.owner.ad_movetarget)) return;
		t0 = qc::ad_armor_pickupcondition(G->other, QI(QF(E(E(G->self)->owner)->ad_movetarget))) != 0.0f;
		if (!QI(t0)) goto s504526;
		QCPP_LEAVE(); return;
	}
	// else if (self.owner.ad_movetarget.ad_classgroup == ad_CG_AMMOITEM) {
	if (E(E(E(G->self)->owner)->ad_movetarget)->ad_classgroup == G->MAX_CHARMER_DISTANCE_)
	{
		// if (ad_ammo_pickupcondition(other, self.owner.ad_movetarget)) return;
		t0 = qc::ad_ammo_pickupcondition(G->other, QI(QF(E(E(G->self)->owner)->ad_movetarget))) != 0.0f;
		if (!QI(t0)) goto s504526;
		QCPP_LEAVE(); return;
	}
	// else if (self.owner.ad_movetarget.ad_classgroup == ad_CG_KEY) {
	if (E(E(E(G->self)->owner)->ad_movetarget)->ad_classgroup == G->VR_GRENSHOT_KNOCK_MIN_)
	{
		// if (ad_key_pickupcondition(other, self.owner.ad_movetarget)) return;
		t0 = qc::ad_key_pickupcondition(G->other, QI(QF(E(E(G->self)->owner)->ad_movetarget))) != 0.0f;
		if (!QI(t0)) goto s504526;
		QCPP_LEAVE(); return;
	}
	// else if (self.owner.ad_movetarget.ad_classgroup == ad_CG_RUNE) {
	if (E(E(E(G->self)->owner)->ad_movetarget)->ad_classgroup == G->ad_CG_RUNE)
	{
		// if (ad_sigil_pickupcondition(self.owner.ad_movetarget)) return;
		t0 = qc::ad_sigil_pickupcondition(QI(QF(E(E(G->self)->owner)->ad_movetarget))) != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// ad_item_progspawn_off(self);
	}
s504526:
	qc::ad_item_progspawn_off(G->self);
	// if (self.ad_target2 != "") ad_trigger_strs(self.ad_target2, other);
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_target2)), G->other);
	}
	// if (self.message != "") ad_centerprint (other, self.message);
	if (QI(QCPP_SNE(E(G->self)->message, QSTR(53425, ""))))
	{
		qc::ad_centerprint(G->other, QI(QF(E(G->self)->message)));
	}
	// if (self.owner.ad_movetarget.ad_touch2) {
	if (E(E(E(G->self)->owner)->ad_movetarget)->ad_touch2)
	{
		// ad_oself = self; self = self.owner.ad_movetarget;
		ad_oself = G->self;
		G->self = E(E(G->self)->owner)->ad_movetarget;
		// self.ad_touch2();
		QCALLD(E(G->self)->ad_touch2);
		// self = ad_oself;
		G->self = ad_oself;
	}
	// if (self.owner.ad_movetarget.target == "") self.owner.state = ad_STATE_OFF;
	if (QCPP_SEQ(E(E(E(G->self)->owner)->ad_movetarget)->target, QSTR(53425, "")))
	{
		QSETF(E(G->self)->owner, fld::state, 504556, G->VR_ATT_DAGGER_);
		// else {
		// self.goalentity = find(world, targetname, self.owner.ad_movetarget.target);
	}
	else
	{
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(E(E(G->self)->owner)->ad_movetarget)->target));
		QSETI(G->self, fld::goalentity, 504565, I(OFS_RETURN));
		// if (!self.goalentity) self.owner.state = ad_STATE_OFF;
		if (!E(G->self)->goalentity)
		{
			QSETF(E(G->self)->owner, fld::state, 504570, G->VR_ATT_DAGGER_);
			// else self.owner.ad_movetarget = self.goalentity;
		}
		else
		{
			QSETI(E(G->self)->owner, fld::ad_movetarget, 504575, E(G->self)->goalentity);
			// self.goalentity = find(world, targetname, self.owner.ad_target2);
		}
	}
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(E(G->self)->owner)->ad_target2));
	QSETI(G->self, fld::goalentity, 504582, I(OFS_RETURN));
	// while (self.goalentity) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!E(G->self)->goalentity) break;
		// if (self.owner.state == ad_STATE_OFF) ad_item_progspawn_off(self.goalentity);
		if (E(E(G->self)->owner)->state == G->VR_ATT_DAGGER_)
		{
			qc::ad_item_progspawn_off(QI(QF(E(G->self)->goalentity)));
			// else if (self.goalentity.state == ad_STATE_ON) {
		}
		else if (E(E(G->self)->goalentity)->state == G->TRUE_)
		{
			// if (!(self.goalentity.spawnflags & ad_PROG_NOTELEFX))
			if (!QI((float)((int)E(E(G->self)->goalentity)->spawnflags & (int)G->FL_MONSTER_)))
			{
				// ad_item_progspawn_fx(self.goalentity.origin);
				qc::ad_item_progspawn_fx(E(E(G->self)->goalentity)->origin);
			}
			// ad_item_progspawn_on(self.goalentity, self.owner.ad_movetarget);
			qc::ad_item_progspawn_on(QI(QF(E(G->self)->goalentity)), QI(QF(E(E(G->self)->owner)->ad_movetarget)));
			// else ad_item_progspawn_off(self.goalentity);
		}
		else
		{
			qc::ad_item_progspawn_off(QI(QF(E(G->self)->goalentity)));
			// self.goalentity = find(self.goalentity, targetname, self.owner.ad_target2);
		}
		QBUILTIN(qb::find, QF(E(G->self)->goalentity), fld::targetname, QF(E(E(G->self)->owner)->ad_target2));
		QSETI(G->self, fld::goalentity, 504616, I(OFS_RETURN));
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items_progspn.qc:312
void ad_item_proglist_controller_setup ()
{
	QCPP_ENTERF(10596, 19);
	[[maybe_unused]] float ad_float_spnflag;
	[[maybe_unused]] float ad_coop_warning;
	float ad_error_ekey, ad_error_flag, ad_error_targ, ad_error_spawn, ad_exit_targ, ad_respawn_spnflag;
	int t0, t1;
	// self.waitmin = self.ad_waitmin2 = 0;
	QSETF(G->self, fld::ad_waitmin2, 504620, 0.0f);
	QSETF(G->self, fld::waitmin, 504622, 0.0f);
	// ad_error_ekey = ad_error_flag = ad_error_targ = ad_error_spawn = ad_FALSE;
	ad_error_spawn = G->cVR_OffHand;
	ad_error_targ = G->cVR_OffHand;
	ad_error_flag = G->cVR_OffHand;
	ad_error_ekey = G->cVR_OffHand;
	// ad_exit_targ = ad_coop_warning = ad_respawn_spnflag = ad_float_spnflag = ad_FALSE;
	ad_float_spnflag = G->cVR_OffHand;
	ad_respawn_spnflag = G->cVR_OffHand;
	ad_coop_warning = G->cVR_OffHand;
	ad_exit_targ = G->cVR_OffHand;
	// self.ad_sighttarget = self.target;
	QSETI(G->self, fld::ad_sighttarget, 504633, E(G->self)->target);
	// self.goalentity = find(world, targetname, self.ad_sighttarget);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_sighttarget));
	QSETI(G->self, fld::goalentity, 504639, I(OFS_RETURN));
	// dprint("\b[-- Progression List Info --]\b\n");
	QBUILTIN(qb::dprint, QSTR(68214, ".............................\n"));
	// dprint("--------------------------------------\n");
	QBUILTIN(qb::dprint, QSTR(67122, "--------------------------------------\n"));
	// dprint("No Ekey Item Targ Class\n");
	QBUILTIN(qb::dprint, QSTR(68215, "No Ekey Item Targ Class\n"));
	// while (self.goalentity) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!E(G->self)->goalentity) break;
		// self.waitmin = self.waitmin + 1;
		QSETF(G->self, fld::waitmin, 504651, E(G->self)->waitmin + 1.0f);
		// self.ad_sighttarget = self.goalentity.target;
		t1 = QCPP_ADDRESS(G->self, fld::ad_sighttarget, 504655);
		QCPP_STOREP(t1, E(E(G->self)->goalentity)->target);
		// if (self.waitmin < 9) dprint("0");
		if (E(G->self)->waitmin < 9.0f)
		{
			QBUILTIN(qb::dprint, QSTR(53525, "0"));
		}
		// dprint(ftos(self.waitmin));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->waitmin));
		// if (self.goalentity.ad_progspawnlist) dprint(" Yes ");
		if (E(E(G->self)->goalentity)->ad_progspawnlist != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(68216, " Yes "));
			// else { dprint(" No  "); ad_error_ekey = ad_TRUE; }
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(68217, " No  "));
			ad_error_ekey = G->TRUE_;
			// if (self.goalentity.flags & ad_FL_ITEM) dprint(" Yes ");
		}
		if ((float)((int)E(E(G->self)->goalentity)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(68216, " Yes "));
			// else { dprint(" No  "); ad_error_flag = ad_TRUE; }
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(68217, " No  "));
			ad_error_flag = G->TRUE_;
			// if (self.goalentity.ad_classgroup == ad_CG_KEY) ad_coop_warning = ad_TRUE;
		}
		if (E(E(G->self)->goalentity)->ad_classgroup == G->VR_GRENSHOT_KNOCK_MIN_)
		{
			ad_coop_warning = G->TRUE_;
		}
		// if (self.goalentity.spawnflags & ad_ITEM_RESPAWN) ad_respawn_spnflag = ad_TRUE;
		if ((float)((int)E(E(G->self)->goalentity)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			ad_respawn_spnflag = G->TRUE_;
		}
		// if (self.goalentity.spawnflags & ad_ITEM_FLOATING) ad_float_spnflag = ad_TRUE;
		if ((float)((int)E(E(G->self)->goalentity)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
		{
			ad_float_spnflag = G->TRUE_;
		}
		// if (self.goalentity.target != "") dprint(" Yes ");
		if (QI(QCPP_SNE(E(E(G->self)->goalentity)->target, QSTR(53425, ""))))
		{
			QBUILTIN(qb::dprint, QSTR(68216, " Yes "));
			// else { dprint(" END "); ad_exit_targ = ad_TRUE; }
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(68218, " END "));
			ad_exit_targ = G->TRUE_;
			// dprint(" "); dprint(self.goalentity.classname);
		}
		QBUILTIN(qb::dprint, QSTR(53739, " "));
		QBUILTIN(qb::dprint, QF(E(E(G->self)->goalentity)->classname));
		// dprint("\n");
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// if (ad_exit_targ) self.goalentity = world;
		if (ad_exit_targ != 0.0f)
		{
			QSETI(G->self, fld::goalentity, 504723, G->world);
			// else {
			continue;
		}
		// self.goalentity = find(world, targetname, self.ad_sighttarget);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_sighttarget));
		QSETI(G->self, fld::goalentity, 504730, I(OFS_RETURN));
		// if (self.waitmin == 1 && !self.goalentity) ad_error_targ = ad_TRUE;
		t0 = QI(E(G->self)->waitmin == 1.0f);
		if (t0)
		{
			t1 = QI(QCPP_ENOT(E(G->self)->goalentity));
		}
		if (!(QF(t0) && QF(t1))) continue;
		ad_error_targ = G->TRUE_;
	}
	// }
	// dprint("--------------------------------------\n");
	QBUILTIN(qb::dprint, QSTR(67122, "--------------------------------------\n"));
	// self.goalentity = find(world, targetname, self.ad_target2);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_target2));
	QSETI(G->self, fld::goalentity, 504747, I(OFS_RETURN));
	// while (self.goalentity) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!E(G->self)->goalentity) break;
		// self.ad_waitmin2 = self.ad_waitmin2 + 1;
		QSETF(G->self, fld::ad_waitmin2, 504753, E(G->self)->ad_waitmin2 + 1.0f);
		// if (self.goalentity.ad_classtype != ad_CT_PROGSPAWN)
		if (E(E(G->self)->goalentity)->ad_classtype != G->ad_CT_PROGSPAWN)
		{
			// ad_error_spawn = ad_TRUE;
			ad_error_spawn = G->TRUE_;
		}
		// self.goalentity = find(self.goalentity, targetname, self.ad_target2);
		QBUILTIN(qb::find, QF(E(G->self)->goalentity), fld::targetname, QF(E(G->self)->ad_target2));
		QSETI(G->self, fld::goalentity, 504764, I(OFS_RETURN));
	}
	// }
	// if (ad_error_ekey) {
	if (ad_error_ekey != 0.0f)
	{
		// dprint("\b[PROG_LIST]\b missing progspawnlist key!\n");
		QBUILTIN(qb::dprint, QSTR(68219, "........... missing progspawnlist key!\n"));
		// ad_spawn_marker(self.ad_movetarget.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(E(G->self)->ad_movetarget)->origin, G->cVR_OffHand);
		// self.state = ad_STATE_OFF;
		QSETF(G->self, fld::state, 504775, G->VR_ATT_DAGGER_);
	}
	// if (ad_error_flag) {
	if (ad_error_flag != 0.0f)
	{
		// dprint("\b[PROG_LIST]\b wrong entity type!\n");
		QBUILTIN(qb::dprint, QSTR(68220, "........... wrong entity type!\n"));
		// ad_spawn_marker(self.ad_movetarget.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(E(G->self)->ad_movetarget)->origin, G->cVR_OffHand);
		// self.state = ad_STATE_OFF;
		QSETF(G->self, fld::state, 504785, G->VR_ATT_DAGGER_);
	}
	// if (self.waitmin == 1) {
	if (E(G->self)->waitmin == 1.0f)
	{
		// dprint("\b[PROG_LIST]\b Only 1 item in list!\n");
		QBUILTIN(qb::dprint, QSTR(68221, "........... Only 1 item in list!\n"));
		// ad_spawn_marker(self.ad_movetarget.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(E(G->self)->ad_movetarget)->origin, G->cVR_OffHand);
		// self.state = ad_STATE_OFF;
		QSETF(G->self, fld::state, 504796, G->VR_ATT_DAGGER_);
	}
	// if (self.waitmin == 1 && ad_error_targ) {
	if ((E(G->self)->waitmin == 1.0f) && ad_error_targ)
	{
		// dprint("\b[PROG_LIST]\b 2nd list item missing!\n");
		QBUILTIN(qb::dprint, QSTR(68222, "........... 2nd list item missing!\n"));
		// ad_spawn_marker(self.ad_movetarget.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(E(G->self)->ad_movetarget)->origin, G->cVR_OffHand);
		// self.state = ad_STATE_OFF;
		QSETF(G->self, fld::state, 504808, G->VR_ATT_DAGGER_);
	}
	// if (ad_respawn_spnflag)
	if (ad_respawn_spnflag != 0.0f)
	{
		// dprint("\b[PROG_LIST]\b RESPAWN spawnflag ignored!\n");
		QBUILTIN(qb::dprint, QSTR(68223, "........... RESPAWN spawnflag ignored!\n"));
	}
	// if (ad_error_spawn) {
	if (ad_error_spawn != 0.0f)
	{
		// dprint("\b[PROG_SPN]\b wrong entity type!\n");
		QBUILTIN(qb::dprint, QSTR(68224, ".......... wrong entity type!\n"));
		// ad_spawn_marker(self.ad_movetarget.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(E(G->self)->ad_movetarget)->origin, G->cVR_OffHand);
		// self.state = ad_STATE_OFF;
		QSETF(G->self, fld::state, 504822, G->VR_ATT_DAGGER_);
	}
	// if (self.waitmin != self.ad_waitmin2) {
	if (E(G->self)->waitmin != E(G->self)->ad_waitmin2)
	{
		// dprint("\b[TOTAL]\b List ("); dprint(ftos(self.waitmin));
		QBUILTIN(qb::dprint, QSTR(68225, "....... List ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->waitmin));
		// dprint(") Spn ("); dprint(ftos(self.ad_waitmin2));
		QBUILTIN(qb::dprint, QSTR(68226, ") Spn ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->ad_waitmin2));
		// dprint(") Dont match!\n");
		QBUILTIN(qb::dprint, QSTR(68227, ") Dont match!\n"));
		// ad_spawn_marker(self.ad_movetarget.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(E(G->self)->ad_movetarget)->origin, G->cVR_OffHand);
		// self.state = ad_STATE_OFF;
		QSETF(G->self, fld::state, 504846, G->VR_ATT_DAGGER_);
	}
	// if (self.state == ad_STATE_OFF)
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// dprint("--------------------------------------\n\n");
		QBUILTIN(qb::dprint, QSTR(68228, "--------------------------------------\n\n"));
		// };
		QCPP_LEAVE(); return;
	}
	// self.goalentity = find(world, targetname, self.ad_target2);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_target2));
	QSETI(G->self, fld::goalentity, 504858, I(OFS_RETURN));
	// while (self.goalentity) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!E(G->self)->goalentity) break;
		// self.goalentity.touch = ad_item_progspawn_touch;
		QSETI(E(G->self)->goalentity, fld::touch, 504863, G->ad_item_progspawn_touch);
		// ad_item_progspawn_on(self.goalentity, self.ad_movetarget);
		qc::ad_item_progspawn_on(QI(QF(E(G->self)->goalentity)), QI(QF(E(G->self)->ad_movetarget)));
		// self.goalentity.owner = self;
		QSETI(E(G->self)->goalentity, fld::owner, 504869, G->self);
		// self.goalentity = find(self.goalentity, targetname, self.ad_target2);
		QBUILTIN(qb::find, QF(E(G->self)->goalentity), fld::targetname, QF(E(G->self)->ad_target2));
		QSETI(G->self, fld::goalentity, 504875, I(OFS_RETURN));
	}
	// }
	// dprint("\bTOTALS\b List ("); dprint(ftos(self.waitmin));
	QBUILTIN(qb::dprint, QSTR(68229, "...... List ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->waitmin));
	// dprint(") Spawns ("); dprint(ftos(self.ad_waitmin2));
	QBUILTIN(qb::dprint, QSTR(68230, ") Spawns ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->ad_waitmin2));
	// dprint(")\n\n");
	QBUILTIN(qb::dprint, QSTR(66973, ")\n\n"));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items_progspn.qc:454
void ad_item_proglist_controller ()
{
	QCPP_ENTERF(10597, 3);
	int t0;
	// if (!self.ad_movetarget.ad_progspawncont) {
	if (!E(E(G->self)->ad_movetarget)->ad_progspawncont)
	{
		// self.ad_movetarget.ad_progspawncont = spawn();
		t0 = E(G->self)->ad_movetarget;
		QBUILTIN(qb::spawn);
		QSETI(t0, fld::ad_progspawncont, 504898, I(OFS_RETURN));
		// self.ad_movetarget.ad_progspawncont.ad_classtype = ad_CT_CONTROL;
		QSETF(E(E(G->self)->ad_movetarget)->ad_progspawncont, fld::ad_classtype, 504902, G->MIN_CHARMER_DISTANCE_);
		// self.ad_movetarget.ad_progspawncont.ad_classgroup = ad_CG_PROGRESSION;
		QSETF(E(E(G->self)->ad_movetarget)->ad_progspawncont, fld::ad_classgroup, 504906, G->VR_WALLTORCH_KNOCK_SPEED_);
		// self.ad_movetarget.ad_progspawncont.solid = ad_SOLID_NOT;
		QSETF(E(E(G->self)->ad_movetarget)->ad_progspawncont, fld::solid, 504910, 0.0f);
		// self.ad_movetarget.ad_progspawncont.movetype = ad_MOVETYPE_NONE;
		QSETF(E(E(G->self)->ad_movetarget)->ad_progspawncont, fld::movetype, 504914, 0.0f);
		// setorigin(self.ad_movetarget.ad_progspawncont, self.ad_movetarget.origin+'0 0 32');
		QBUILTIN(qb::setorigin, QF(E(E(G->self)->ad_movetarget)->ad_progspawncont), E(E(G->self)->ad_movetarget)->origin + glm::vec3(0.0f, 0.0f, 32.0f));
		// setsize(self.ad_movetarget.ad_progspawncont, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, QF(E(E(G->self)->ad_movetarget)->ad_progspawncont), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_movetarget.ad_progspawncont.owner = self.ad_movetarget;
		QSETI(E(E(G->self)->ad_movetarget)->ad_progspawncont, fld::owner, 504931, E(G->self)->ad_movetarget);
		// self.ad_movetarget.ad_progspawncont.target = self.target;
		QSETI(E(E(G->self)->ad_movetarget)->ad_progspawncont, fld::target, 504936, E(G->self)->target);
		// self.ad_movetarget.ad_progspawncont.ad_movetarget = self.ad_movetarget;
		QSETI(E(E(G->self)->ad_movetarget)->ad_progspawncont, fld::ad_movetarget, 504941, E(G->self)->ad_movetarget);
		// self.ad_movetarget.ad_progspawncont.ad_target2 = self.targetname;
		QSETI(E(E(G->self)->ad_movetarget)->ad_progspawncont, fld::ad_target2, 504946, E(G->self)->targetname);
		// self.ad_movetarget.ad_progspawncont.state = ad_STATE_ON;
		QSETF(E(E(G->self)->ad_movetarget)->ad_progspawncont, fld::state, 504950, G->TRUE_);
		// self.ad_movetarget.ad_progspawncont.nextthink = time + 0.5;
		QSETF(E(E(G->self)->ad_movetarget)->ad_progspawncont, fld::nextthink, 504955, G->time + 0.5f);
		// self.ad_movetarget.ad_progspawncont.think = ad_item_proglist_controller_setup;
		QSETI(E(E(G->self)->ad_movetarget)->ad_progspawncont, fld::think, 504959, G->ad_item_proglist_controller_setup);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items_progspn.qc:490
void ad_item_progspawn_setup ()
{
	QCPP_ENTERF(10598, 3);
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[PROG_SPN]\b targetname is missing!\n");
		QBUILTIN(qb::dprint, QSTR(68231, ".......... targetname is missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.target == "") {
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		// dprint("\b[PROG_SPN]\b target is missing!\n");
		QBUILTIN(qb::dprint, QSTR(68232, ".......... target is missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.ad_movetarget = find(world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	QSETI(G->self, fld::ad_movetarget, 504988, I(OFS_RETURN));
	// if (!self.ad_movetarget) {
	if (!E(G->self)->ad_movetarget)
	{
		// dprint("\b[PROG_SPN]\b missing target entity!\n");
		QBUILTIN(qb::dprint, QSTR(68233, ".......... missing target entity!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.state = ad_STATE_ON;
	QSETF(G->self, fld::state, 505000, G->TRUE_);
	// ad_item_proglist_controller();
	qc::ad_item_proglist_controller();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_items_progspn.qc:521
void ad_item_progspawn ()
{
	QCPP_ENTERF(10599, 16);
	float t1;
	int t0;
	// self.ad_classtype = ad_CT_PROGSPAWN;
	QSETF(G->self, fld::ad_classtype, 505004, G->ad_CT_PROGSPAWN);
	// self.ad_classgroup = ad_CG_PROGRESSION;
	QSETF(G->self, fld::ad_classgroup, 505006, G->VR_WALLTORCH_KNOCK_SPEED_);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 505008, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 505010, 0.0f);
	// self.ad_bbmins = self.ad_bbmaxs = ad_VEC_ORIGIN;
	QSETV3(G->self, fld::ad_bbmaxs, 505012, G->VEC_ORIGIN_);
	QSETV3(G->self, fld::ad_bbmins, 505014, G->VEC_ORIGIN_);
	// setsize(self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 505021, E(G->self)->origin);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 505023, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.skin = self.frame = 0;
	QSETF(G->self, fld::frame, 505025, 0.0f);
	QSETF(G->self, fld::skin, 505027, 0.0f);
	// self.velocity = self.avelocity = '0 0 0';
	QSETV3(G->self, fld::avelocity, 505029, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::velocity, 505031, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 505033, G->VR_ATT_DAGGER_);
	// self.nextthink = time + 0.1 + (random()*0.4);
	t0 = QI(G->time + 0.100000001f);
	t1 = qbi::random() * 0.400000006f;
	t0 = QI(QF(t0) + t1);
	QSETF(G->self, fld::nextthink, 505039, QF(t0));
	// self.think = ad_item_progspawn_setup;
	QSETI(G->self, fld::think, 505041, G->ad_item_progspawn_setup);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_item_proglist_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_proglist_setup (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_item_progspawn_animateskin ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_progspawn_animateskin ();
	QCPP_DONEG();
}
void ad_item_progspawn_fx ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_progspawn_fx (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_item_progspawn_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_progspawn_off (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_item_progspawn_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_progspawn_on (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void ad_item_progspawn_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_progspawn_touch ();
	QCPP_DONEG();
}
void ad_item_proglist_controller_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_proglist_controller_setup ();
	QCPP_DONEG();
}
void ad_item_proglist_controller ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_proglist_controller ();
	QCPP_DONEG();
}
void ad_item_progspawn_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_progspawn_setup ();
	QCPP_DONEG();
}
void ad_item_progspawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_item_progspawn ();
	QCPP_DONEG();
}
} // namespace qct
