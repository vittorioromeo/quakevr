// ad_items_progspn.cpp -- the game code of QuakeC's ad/ad_items_progspn.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_items.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_items_progspn.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int origin_z = 12;
constexpr int angles_y = 20;
constexpr int targetname = 91;
constexpr int ad_sighttarget = 3095;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_item_proglist_setup = 10590;
constexpr int ad_item_progspawn_animateskin = 10591;
constexpr int ad_item_progspawn_fx = 10592;
constexpr int ad_item_progspawn_off = 10593;
constexpr int ad_item_progspawn_on = 10594;
constexpr int ad_item_progspawn_touch = 10595;
constexpr int ad_item_proglist_controller_setup = 10596;
constexpr int ad_item_proglist_controller = 10597;
constexpr int ad_item_progspawn_setup = 10598;
constexpr int ad_item_progspawn = 10599;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_items_progspn.qc:35
void ad_item_proglist_setup (int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_proglist_setup, 3);
	// if (!(ad_targ.flags & ad_FL_ITEM)) return;// Only works with items
	if (!QI((float)((int)E(ad_targ)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_)))
	{
		return;
	}
	// ad_targ.touch = ad_targ.think = ad_SUB_Null; // No more thinking/animation
	Ent (ad_targ).set (&qfields::think, G->ad_SUB_Null);
	Ent (ad_targ).set (&qfields::touch, G->ad_SUB_Null);
	// ad_targ.nextthink = -1;    // Never fire think
	Ent (ad_targ).set (&qfields::nextthink, -1.0f);
	// ad_targ.effects = 0;     // reset effects
	Ent (ad_targ).set (&qfields::effects, 0.0f);
	// ad_targ.modelindex = 0;    // Make sure no model
	Ent (ad_targ).set (&qfields::modelindex, 0.0f);
	// setmodel (ad_targ, "");    // invisible
	QBUILTIN(qb::setmodel, ad_targ, QSTR(53425, ""));
	// setsize (ad_targ, ad_VEC_ORIGIN, ad_VEC_ORIGIN); // No size, no impact
	QBUILTIN(qb::setsize, ad_targ, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// ad_targ.movetype = ad_MOVETYPE_NONE;  // Stationary
	Ent (ad_targ).set (&qfields::movetype, 0.0f);
	// ad_targ.solid = ad_SOLID_NOT;    // no world interaction
	Ent (ad_targ).set (&qfields::solid, 0.0f);
	// ad_targ.ad_estate = ad_ESTATE_OFF;   // Entity state off
	Ent (ad_targ).set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// ad_targ.takedamage = ad_DAMAGE_NO;  // No pain/death triggers
	Ent (ad_targ).set (&qfields::takedamage, 0.0f);
	// ad_targ.velocity = ad_targ.avelocity = '0 0 0'; // Frozen inplace
	Ent (ad_targ).set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	Ent (ad_targ).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
}

// ad/ad_items_progspn.qc:53
void ad_item_progspawn_animateskin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_progspawn_animateskin, 3);
	const Ent self = game::self ();
	// if (self.state == ad_STATE_OFF) return;
	if (self->state == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// if (self.ad_item_skinanim == ad_FALSE) return;
	if (self->ad_item_skinanim == G->cVR_OffHand)
	{
		return;
	}
	// self.ad_item_skinanim_no = self.ad_item_skinanim_no + 1;
	self.set (&qfields::ad_item_skinanim_no, self->ad_item_skinanim_no + 1.0f);
	// if (self.ad_item_skinanim_no > ad_MODEL_ANIM_RANGE) {
	if (self->ad_item_skinanim_no > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.ad_item_skinanim_no = 0;
		self.set (&qfields::ad_item_skinanim_no, 0.0f);
	}
	// self.skin = self.ad_item_skinanim_no;
	self.set (&qfields::skin, self->ad_item_skinanim_no);
	// self.think = ad_item_progspawn_animateskin;
	self.set (&qfields::think, G->ad_item_progspawn_animateskin);
	// self.nextthink = time + (ad_MODEL_ANIM_SPEED * 0.1);
	self.set (&qfields::nextthink, G->time + 0.300000012f);
	// };
}

// ad/ad_items_progspn.qc:74
void ad_item_progspawn_fx (glm::vec3 ad_org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_progspawn_fx, 3);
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
}

// ad/ad_items_progspn.qc:84
void ad_item_progspawn_off (int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_progspawn_off, 7);
	int t0;
	// ad_targ.movetype = ad_MOVETYPE_NONE;
	Ent (ad_targ).set (&qfields::movetype, 0.0f);
	// ad_targ.solid = ad_SOLID_NOT;
	Ent (ad_targ).set (&qfields::solid, 0.0f);
	// setmodel (ad_targ, "");
	QBUILTIN(qb::setmodel, ad_targ, QSTR(53425, ""));
	// setsize (ad_targ, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, ad_targ, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (ad_targ.ad_attachment) {
	if (E(ad_targ)->ad_attachment)
	{
		// setmodel(ad_targ.ad_attachment,"");
		QBUILTIN(qb::setmodel, E(ad_targ)->ad_attachment.bits (), QSTR(53425, ""));
		// setsize(ad_targ.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, E(ad_targ)->ad_attachment.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	}
	// ad_targ.state = ad_STATE_OFF;
	Ent (ad_targ).set (&qfields::state, G->VR_ATT_DAGGER_);
	// ad_targ.ad_item_skinanim = ad_FALSE;
	Ent (ad_targ).set (&qfields::ad_item_skinanim, 0.0f);
	// if (ad_query_configflag(ad_SVR_PARTICLES) && ad_targ.ad_part_emitter)
	t0 = QI(qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
	if (QF(t0) && E(ad_targ)->ad_part_emitter.bits ())
	{
		// ad_misc_particle_off(ad_targ.ad_part_emitter);
		qc::ad_misc_particle_off(QI(E(ad_targ)->ad_part_emitter.bits ()));
	}
	// };
}

// ad/ad_items_progspn.qc:106
void ad_item_progspawn_on (int ad_targ, int ad_spnlist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_progspawn_on, 11);
	float t1;
	int t0;
	// ad_targ.movetype = ad_MOVETYPE_NONE;
	Ent (ad_targ).set (&qfields::movetype, 0.0f);
	// ad_targ.solid = ad_SOLID_TRIGGER;
	Ent (ad_targ).set (&qfields::solid, G->TRUE_);
	// ad_targ.skin = ad_targ.frame = 0;
	Ent (ad_targ).set (&qfields::frame, 0.0f);
	Ent (ad_targ).set (&qfields::skin, 0.0f);
	// setmodel (ad_targ, ad_spnlist.mdl);
	QBUILTIN(qb::setmodel, ad_targ, E(ad_spnlist)->mdl.bits ());
	// setsize (ad_targ, ad_spnlist.ad_bbmins, ad_spnlist.ad_bbmaxs);
	QBUILTIN(qb::setsize, ad_targ, E(ad_spnlist)->ad_bbmins, E(ad_spnlist)->ad_bbmaxs);
	// setorigin (ad_targ, ad_targ.oldorigin);
	QBUILTIN(qb::setorigin, ad_targ, E(ad_targ)->oldorigin);
	// ad_targ.velocity = '0 0 0';
	Ent (ad_targ).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// ad_targ.angles = '0 0 0';
	Ent (ad_targ).set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// ad_targ.state = ad_STATE_ON;
	Ent (ad_targ).set (&qfields::state, G->TRUE_);
	// ad_targ.ad_estate = ad_ESTATE_ON;
	Ent (ad_targ).set (&qfields::ad_estate, G->TRUE_);
	// if (ad_spnlist.ad_bbmins_z < 0) ad_targ.origin_z = ad_targ.oldorigin_z - ad_spnlist.ad_bbmins_z;
	if (E(ad_spnlist)->ad_bbmins.z < 0.0f)
	{
		t0 = QI(E(ad_targ)->oldorigin.z - E(ad_spnlist)->ad_bbmins.z);
		QSETF(ad_targ, fld::origin_z, 504206, QF(t0));
	}
	// ad_targ.ad_part_active = ad_spnlist.ad_part_active;
	Ent (ad_targ).set (&qfields::ad_part_active, E(ad_spnlist)->ad_part_active);
	// ad_targ.ad_respawn_style = ad_spnlist.ad_respawn_style;
	Ent (ad_targ).set (&qfields::ad_respawn_style, E(ad_spnlist)->ad_respawn_style);
	// ad_targ.ad_respawn_ofs = ad_spnlist.ad_respawn_ofs;
	Ent (ad_targ).set (&qfields::ad_respawn_ofs, E(ad_spnlist)->ad_respawn_ofs);
	// ad_targ.items = ad_spnlist.items;
	Ent (ad_targ).set (&qfields::items, E(ad_spnlist)->items);
	// ad_targ.ad_moditems = ad_spnlist.ad_moditems;
	Ent (ad_targ).set (&qfields::ad_moditems, E(ad_spnlist)->ad_moditems);
	// if (ad_query_configflag(ad_SVR_PARTICLES) == ad_SVR_PARTICLES) {
	F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (F(OFS_RETURN) == G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		// if (ad_spnlist.spawnflags & ad_ITEM_NOEFFECTS && ad_targ.ad_part_emitter)
		t0 = QI((float)((int)E(ad_spnlist)->spawnflags & (int)G->VR_HANDGUARD_MAIN_));
		if (QF(t0) && E(ad_targ)->ad_part_emitter.bits ())
		{
			// ad_misc_particle_off(ad_targ.ad_part_emitter);
			qc::ad_misc_particle_off(QI(E(ad_targ)->ad_part_emitter.bits ()));
			// else if (ad_targ.ad_part_active < 1 && ad_targ.ad_part_emitter)
		}
		else if ((E(ad_targ)->ad_part_active < 1.0f) && E(ad_targ)->ad_part_emitter.bits ())
		{
			// ad_misc_particle_off(ad_targ.ad_part_emitter);
			qc::ad_misc_particle_off(QI(E(ad_targ)->ad_part_emitter.bits ()));
			// else if (ad_targ.ad_part_active > 0) {
		}
		else if (E(ad_targ)->ad_part_active > 0.0f)
		{
			// if (!ad_targ.ad_part_emitter)
			if (!E(ad_targ)->ad_part_emitter)
			{
				// ad_targ.ad_part_emitter = ad_spawn_pemitter(ad_targ, ad_targ, ad_targ.ad_part_active, ad_PARTICLE_START_ON);
				I(OFS_RETURN) = qc::ad_spawn_pemitter(ad_targ, ad_targ, E(ad_targ)->ad_part_active, G->VR_ATT_DAGGER_);
				Ent (ad_targ).set (&qfields::ad_part_emitter, Ent (I(OFS_RETURN)));
				// else {
				// ad_targ.ad_part_emitter.ad_part_style = ad_targ.ad_part_active;
			}
			else
			{
				Ent (E(ad_targ)->ad_part_emitter).set (&qfields::ad_part_style, E(ad_targ)->ad_part_active);
				// ad_misc_particle_style(ad_targ.ad_part_emitter);
				qc::ad_misc_particle_style(QI(E(ad_targ)->ad_part_emitter.bits ()));
				// ad_misc_particle_on(ad_targ.ad_part_emitter);
				qc::ad_misc_particle_on(QI(E(ad_targ)->ad_part_emitter.bits ()));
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
			Ent (ad_targ).set (&qfields::angles, E(ad_spnlist)->angles);
			// if (ad_spnlist.ad_frame_override) {
		}
		if (E(ad_spnlist)->ad_frame_override != 0.0f)
		{
			// if (ad_spnlist.ad_frame_box == -1) ad_targ.frame = rint(1 + random()*6);
			if (E(ad_spnlist)->ad_frame_box == -1.0f)
			{
				t0 = QI(qbi::random() * 6.0f);
				F(OFS_RETURN) = qbi::rint(1.0f + QF(t0));
				Ent (ad_targ).set (&qfields::frame, F(OFS_RETURN));
				// else if (ad_spnlist.ad_frame_box > 7) ad_spnlist.ad_frame_box = 1;
			}
			else if (E(ad_spnlist)->ad_frame_box > 7.0f)
			{
				Ent (ad_spnlist).set (&qfields::ad_frame_box, 1.0f);
			}
			// if (ad_spnlist.ad_frame_box > 0) ad_targ.frame = ad_spnlist.ad_frame_box;
			if (E(ad_spnlist)->ad_frame_box > 0.0f)
			{
				Ent (ad_targ).set (&qfields::frame, E(ad_spnlist)->ad_frame_box);
			}
			// if (ad_targ.ad_attachment) {
			if (E(ad_targ)->ad_attachment)
			{
				// setmodel(ad_targ.ad_attachment,"");
				QBUILTIN(qb::setmodel, E(ad_targ)->ad_attachment.bits (), QSTR(53425, ""));
				// setsize(ad_targ.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
				QBUILTIN(qb::setsize, E(ad_targ)->ad_attachment.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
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
					Ent (ad_targ).set (&qfields::ad_attachment, Ent (I(OFS_RETURN)));
					// ad_targ.ad_attachment.owner = ad_targ;
					Ent (E(ad_targ)->ad_attachment).set (&qfields::owner, Ent (ad_targ));
				}
				// ad_targ.ad_attachment.solid = ad_SOLID_NOT;
				Ent (E(ad_targ)->ad_attachment).set (&qfields::solid, 0.0f);
				// ad_targ.ad_attachment.movetype = ad_targ.movetype;
				Ent (E(ad_targ)->ad_attachment).set (&qfields::movetype, E(ad_targ)->movetype);
				// setmodel(ad_targ.ad_attachment, ad_spnlist.ad_headmdl);
				QBUILTIN(qb::setmodel, E(ad_targ)->ad_attachment.bits (), E(ad_spnlist)->ad_headmdl.bits ());
				// setsize (ad_targ.ad_attachment, ad_targ.mins, ad_targ.maxs);
				QBUILTIN(qb::setsize, E(ad_targ)->ad_attachment.bits (), E(ad_targ)->mins, E(ad_targ)->maxs);
				// setorigin(ad_targ.ad_attachment, ad_targ.origin + '0 0 1');
				QBUILTIN(qb::setorigin, E(ad_targ)->ad_attachment.bits (), E(ad_targ)->origin + glm::vec3(0.0f, 0.0f, 1.0f));
				// ad_targ.ad_attachment.flags = ad_targ.ad_attachment.flags - (ad_targ.ad_attachment.flags & ad_FL_ONGROUND);
				t1 = E(E(ad_targ)->ad_attachment)->flags - (float)((int)E(E(ad_targ)->ad_attachment)->flags & (int)G->FL_ONGROUND_);
				Ent (E(ad_targ)->ad_attachment).set (&qfields::flags, t1);
				// ad_targ.ad_attachment.angles = ad_targ.angles;
				Ent (E(ad_targ)->ad_attachment).set (&qfields::angles, E(ad_targ)->angles);
				// if (ad_spnlist.ad_frame_box == 0) ad_targ.ad_attachment.frame = rint(1 + random()*6);
				if (E(ad_spnlist)->ad_frame_box == 0.0f)
				{
					t0 = E(ad_targ)->ad_attachment.ofs ();
					t1 = qbi::random() * 6.0f;
					F(OFS_RETURN) = qbi::rint(1.0f + t1);
					Ent (t0).set (&qfields::frame, F(OFS_RETURN));
					// else if (ad_spnlist.ad_frame_box > 7) ad_spnlist.ad_frame_box = 1;
				}
				else if (E(ad_spnlist)->ad_frame_box > 7.0f)
				{
					Ent (ad_spnlist).set (&qfields::ad_frame_box, 1.0f);
				}
				// if (ad_spnlist.ad_frame_box > 0) ad_targ.ad_attachment.frame = ad_spnlist.ad_frame_box;
				if (E(ad_spnlist)->ad_frame_box > 0.0f)
				{
					Ent (E(ad_targ)->ad_attachment).set (&qfields::frame, E(ad_spnlist)->ad_frame_box);
				}
				// if (ad_targ.ad_classtype == ad_CT_AMMOSHELLS) ad_targ.ad_attachment.skin = ad_targ.skin;
				if (E(ad_targ)->ad_classtype == G->ad_CT_AMMOSHELLS)
				{
					Ent (E(ad_targ)->ad_attachment).set (&qfields::skin, E(ad_targ)->skin);
					// else ad_targ.ad_attachment.skin = 2 + ad_targ.skin;
				}
				else
				{
					Ent (E(ad_targ)->ad_attachment).set (&qfields::skin, 2.0f + E(ad_targ)->skin);
					// if (ad_spnlist.ad_classgroup == ad_CG_ARMOR) ad_targ.skin = ad_spnlist.skin;
				}
			}
		}
	}
	if (E(ad_spnlist)->ad_classgroup == G->ad_CG_ARMOR)
	{
		Ent (ad_targ).set (&qfields::skin, E(ad_spnlist)->skin);
		// };
		return;
	}
	// else if (ad_spnlist.ad_classgroup == ad_CG_KEY) ad_targ.skin = ad_spnlist.skin;
	if (E(ad_spnlist)->ad_classgroup == G->VR_GRENSHOT_KNOCK_MIN_)
	{
		Ent (ad_targ).set (&qfields::skin, E(ad_spnlist)->skin);
		// };
		return;
	}
	// else if (ad_spnlist.ad_classtype == ad_CT_AMMOITEMPACK) ad_targ.skin = ad_spnlist.ad_exactskin;
	if (E(ad_spnlist)->ad_classtype == G->ad_CT_AMMOITEMPACK)
	{
		Ent (ad_targ).set (&qfields::skin, E(ad_spnlist)->ad_exactskin);
		// };
		return;
	}
	// else if (ad_spnlist.ad_classgroup == ad_CG_HEALTH && ad_spnlist.ad_item_skinanim) {
	if ((E(ad_spnlist)->ad_classgroup == G->VR_SHOVE_MINSPEED_) && E(ad_spnlist)->ad_item_skinanim)
	{
		// ad_targ.ad_item_skinanim = ad_spnlist.ad_item_skinanim;
		Ent (ad_targ).set (&qfields::ad_item_skinanim, E(ad_spnlist)->ad_item_skinanim);
		// ad_targ.ad_item_skinanim_no = 0;
		Ent (ad_targ).set (&qfields::ad_item_skinanim_no, 0.0f);
		// ad_targ.think = ad_item_progspawn_animateskin;
		Ent (ad_targ).set (&qfields::think, G->ad_item_progspawn_animateskin);
		// ad_targ.nextthink = time + 0.1;
		Ent (ad_targ).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_items_progspn.qc:217
void ad_item_progspawn_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_progspawn_touch, 3);
	float t0;
	int ad_oself;
	// if (self.ad_touchedvoid) {ad_entity_hide(self); return;}
	if (E(G->self)->ad_touchedvoid != 0.0f)
	{
		qc::ad_entity_hide(G->self.ofs ());
		return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if ( other.health < 1 ) return;
	if (E(G->other)->health < 1.0f)
	{
		return;
	}
	// if ( other.flags & ad_FL_NOTARGET ) return;
	if ((float)((int)E(G->other)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		return;
	}
	// if (self.state == ad_STATE_OFF) return;
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// if (self.owner.state == ad_STATE_OFF) return;
	if (E(E(G->self)->owner)->state == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// if (self.owner.ad_movetarget.ad_classgroup == ad_CG_HEALTH) {
	if (E(E(E(G->self)->owner)->ad_movetarget)->ad_classgroup == G->VR_SHOVE_MINSPEED_)
	{
		// if (ad_health_pickupcondition(other, self.owner.ad_movetarget)) return;
		t0 = qc::ad_health_pickupcondition(G->other.ofs (), QI(E(E(G->self)->owner)->ad_movetarget.bits ())) != 0.0f;
		if (!QI(t0)) goto s504526;
		return;
	}
	// else if (self.owner.ad_movetarget.ad_classgroup == ad_CG_ARMOR) {
	if (E(E(E(G->self)->owner)->ad_movetarget)->ad_classgroup == G->ad_CG_ARMOR)
	{
		// if (ad_armor_pickupcondition(other, self.owner.ad_movetarget)) return;
		t0 = qc::ad_armor_pickupcondition(G->other.ofs (), QI(E(E(G->self)->owner)->ad_movetarget.bits ())) != 0.0f;
		if (!QI(t0)) goto s504526;
		return;
	}
	// else if (self.owner.ad_movetarget.ad_classgroup == ad_CG_AMMOITEM) {
	if (E(E(E(G->self)->owner)->ad_movetarget)->ad_classgroup == G->MAX_CHARMER_DISTANCE_)
	{
		// if (ad_ammo_pickupcondition(other, self.owner.ad_movetarget)) return;
		t0 = qc::ad_ammo_pickupcondition(G->other.ofs (), QI(E(E(G->self)->owner)->ad_movetarget.bits ())) != 0.0f;
		if (!QI(t0)) goto s504526;
		return;
	}
	// else if (self.owner.ad_movetarget.ad_classgroup == ad_CG_KEY) {
	if (E(E(E(G->self)->owner)->ad_movetarget)->ad_classgroup == G->VR_GRENSHOT_KNOCK_MIN_)
	{
		// if (ad_key_pickupcondition(other, self.owner.ad_movetarget)) return;
		t0 = qc::ad_key_pickupcondition(G->other.ofs (), QI(E(E(G->self)->owner)->ad_movetarget.bits ())) != 0.0f;
		if (!QI(t0)) goto s504526;
		return;
	}
	// else if (self.owner.ad_movetarget.ad_classgroup == ad_CG_RUNE) {
	if (E(E(E(G->self)->owner)->ad_movetarget)->ad_classgroup == G->ad_CG_RUNE)
	{
		// if (ad_sigil_pickupcondition(self.owner.ad_movetarget)) return;
		t0 = qc::ad_sigil_pickupcondition(QI(E(E(G->self)->owner)->ad_movetarget.bits ())) != 0.0f;
		if (QI(t0))
		{
			return;
		}
		// ad_item_progspawn_off(self);
	}
s504526:
	qc::ad_item_progspawn_off(G->self.ofs ());
	// if (self.ad_target2 != "") ad_trigger_strs(self.ad_target2, other);
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(E(G->self)->ad_target2.bits ()), G->other.ofs ());
	}
	// if (self.message != "") ad_centerprint (other, self.message);
	if (QI(QCPP_SNE(E(G->self)->message, QSTR(53425, ""))))
	{
		qc::ad_centerprint(G->other.ofs (), QI(E(G->self)->message.bits ()));
	}
	// if (self.owner.ad_movetarget.ad_touch2) {
	if (E(E(E(G->self)->owner)->ad_movetarget)->ad_touch2)
	{
		// ad_oself = self; self = self.owner.ad_movetarget;
		ad_oself = G->self.ofs ();
		G->self = E(E(G->self)->owner)->ad_movetarget;
		// self.ad_touch2();
		QCALLD(E(G->self)->ad_touch2);
		// self = ad_oself;
		G->self = Ent (ad_oself);
	}
	// if (self.owner.ad_movetarget.target == "") self.owner.state = ad_STATE_OFF;
	if (QCPP_SEQ(E(E(E(G->self)->owner)->ad_movetarget)->target, QSTR(53425, "")))
	{
		Ent (E(G->self)->owner).set (&qfields::state, G->VR_ATT_DAGGER_);
		// else {
		// self.goalentity = find(world, targetname, self.owner.ad_movetarget.target);
	}
	else
	{
		QBUILTIN(qb::find, G->world, fld::targetname, E(E(E(G->self)->owner)->ad_movetarget)->target.bits ());
		game::self ().set (&qfields::goalentity, Ent (I(OFS_RETURN)));
		// if (!self.goalentity) self.owner.state = ad_STATE_OFF;
		if (!E(G->self)->goalentity)
		{
			Ent (E(G->self)->owner).set (&qfields::state, G->VR_ATT_DAGGER_);
			// else self.owner.ad_movetarget = self.goalentity;
		}
		else
		{
			Ent (E(G->self)->owner).set (&qfields::ad_movetarget, E(G->self)->goalentity);
			// self.goalentity = find(world, targetname, self.owner.ad_target2);
		}
	}
	QBUILTIN(qb::find, G->world, fld::targetname, E(E(G->self)->owner)->ad_target2.bits ());
	game::self ().set (&qfields::goalentity, Ent (I(OFS_RETURN)));
	// while (self.goalentity) {
	for (;;)
	{
		frame.loop (2);
		if (!E(G->self)->goalentity) break;
		// if (self.owner.state == ad_STATE_OFF) ad_item_progspawn_off(self.goalentity);
		if (E(E(G->self)->owner)->state == G->VR_ATT_DAGGER_)
		{
			qc::ad_item_progspawn_off(QI(E(G->self)->goalentity.bits ()));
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
			qc::ad_item_progspawn_on(QI(E(G->self)->goalentity.bits ()), QI(E(E(G->self)->owner)->ad_movetarget.bits ()));
			// else ad_item_progspawn_off(self.goalentity);
		}
		else
		{
			qc::ad_item_progspawn_off(QI(E(G->self)->goalentity.bits ()));
			// self.goalentity = find(self.goalentity, targetname, self.owner.ad_target2);
		}
		QBUILTIN(qb::find, E(G->self)->goalentity.bits (), fld::targetname, E(E(G->self)->owner)->ad_target2.bits ());
		game::self ().set (&qfields::goalentity, Ent (I(OFS_RETURN)));
	}
	// }
	// };
}

// ad/ad_items_progspn.qc:312
void ad_item_proglist_controller_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_proglist_controller_setup, 19);
	const Ent self = game::self ();
	[[maybe_unused]] float ad_float_spnflag;
	[[maybe_unused]] float ad_coop_warning;
	float ad_error_ekey, ad_error_flag, ad_error_targ, ad_error_spawn, ad_exit_targ, ad_respawn_spnflag;
	int t0, t1;
	// self.waitmin = self.ad_waitmin2 = 0;
	self.set (&qfields::ad_waitmin2, 0.0f);
	self.set (&qfields::waitmin, 0.0f);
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
	self.set (&qfields::ad_sighttarget, self->target);
	// self.goalentity = find(world, targetname, self.ad_sighttarget);
	QBUILTIN(qb::find, G->world, fld::targetname, self->ad_sighttarget.bits ());
	self.set (&qfields::goalentity, Ent (I(OFS_RETURN)));
	// dprint("\b[-- Progression List Info --]\b\n");
	QBUILTIN(qb::dprint, QSTR(68214, ".............................\n"));
	// dprint("--------------------------------------\n");
	QBUILTIN(qb::dprint, QSTR(67122, "--------------------------------------\n"));
	// dprint("No Ekey Item Targ Class\n");
	QBUILTIN(qb::dprint, QSTR(68215, "No Ekey Item Targ Class\n"));
	// while (self.goalentity) {
	for (;;)
	{
		frame.loop (2);
		if (!self->goalentity) break;
		// self.waitmin = self.waitmin + 1;
		self.set (&qfields::waitmin, self->waitmin + 1.0f);
		// self.ad_sighttarget = self.goalentity.target;
		t1 = QCPP_ADDRESS(G->self, fld::ad_sighttarget, 504655);
		QCPP_STOREP(t1, E(self->goalentity)->target);
		// if (self.waitmin < 9) dprint("0");
		if (self->waitmin < 9.0f)
		{
			QBUILTIN(qb::dprint, QSTR(53525, "0"));
		}
		// dprint(ftos(self.waitmin));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->waitmin));
		// if (self.goalentity.ad_progspawnlist) dprint(" Yes ");
		if (E(self->goalentity)->ad_progspawnlist != 0.0f)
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
		if ((float)((int)E(self->goalentity)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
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
		if (E(self->goalentity)->ad_classgroup == G->VR_GRENSHOT_KNOCK_MIN_)
		{
			ad_coop_warning = G->TRUE_;
		}
		// if (self.goalentity.spawnflags & ad_ITEM_RESPAWN) ad_respawn_spnflag = ad_TRUE;
		if ((float)((int)E(self->goalentity)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			ad_respawn_spnflag = G->TRUE_;
		}
		// if (self.goalentity.spawnflags & ad_ITEM_FLOATING) ad_float_spnflag = ad_TRUE;
		if ((float)((int)E(self->goalentity)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
		{
			ad_float_spnflag = G->TRUE_;
		}
		// if (self.goalentity.target != "") dprint(" Yes ");
		if (QI(QCPP_SNE(E(self->goalentity)->target, QSTR(53425, ""))))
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
		QBUILTIN(qb::dprint, E(self->goalentity)->classname.bits ());
		// dprint("\n");
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// if (ad_exit_targ) self.goalentity = world;
		if (ad_exit_targ != 0.0f)
		{
			self.set (&qfields::goalentity, G->world);
			// else {
			continue;
		}
		// self.goalentity = find(world, targetname, self.ad_sighttarget);
		QBUILTIN(qb::find, G->world, fld::targetname, self->ad_sighttarget.bits ());
		self.set (&qfields::goalentity, Ent (I(OFS_RETURN)));
		// if (self.waitmin == 1 && !self.goalentity) ad_error_targ = ad_TRUE;
		t0 = QI(self->waitmin == 1.0f);
		if (t0)
		{
			t1 = QI(QCPP_ENOT(self->goalentity));
		}
		if (!(QF(t0) && QF(t1))) continue;
		ad_error_targ = G->TRUE_;
	}
	// }
	// dprint("--------------------------------------\n");
	QBUILTIN(qb::dprint, QSTR(67122, "--------------------------------------\n"));
	// self.goalentity = find(world, targetname, self.ad_target2);
	QBUILTIN(qb::find, G->world, fld::targetname, self->ad_target2.bits ());
	self.set (&qfields::goalentity, Ent (I(OFS_RETURN)));
	// while (self.goalentity) {
	for (;;)
	{
		frame.loop (2);
		if (!self->goalentity) break;
		// self.ad_waitmin2 = self.ad_waitmin2 + 1;
		self.set (&qfields::ad_waitmin2, self->ad_waitmin2 + 1.0f);
		// if (self.goalentity.ad_classtype != ad_CT_PROGSPAWN)
		if (E(self->goalentity)->ad_classtype != G->ad_CT_PROGSPAWN)
		{
			// ad_error_spawn = ad_TRUE;
			ad_error_spawn = G->TRUE_;
		}
		// self.goalentity = find(self.goalentity, targetname, self.ad_target2);
		QBUILTIN(qb::find, self->goalentity.bits (), fld::targetname, self->ad_target2.bits ());
		self.set (&qfields::goalentity, Ent (I(OFS_RETURN)));
	}
	// }
	// if (ad_error_ekey) {
	if (ad_error_ekey != 0.0f)
	{
		// dprint("\b[PROG_LIST]\b missing progspawnlist key!\n");
		QBUILTIN(qb::dprint, QSTR(68219, "........... missing progspawnlist key!\n"));
		// ad_spawn_marker(self.ad_movetarget.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(self->ad_movetarget)->origin, G->cVR_OffHand);
		// self.state = ad_STATE_OFF;
		self.set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// if (ad_error_flag) {
	if (ad_error_flag != 0.0f)
	{
		// dprint("\b[PROG_LIST]\b wrong entity type!\n");
		QBUILTIN(qb::dprint, QSTR(68220, "........... wrong entity type!\n"));
		// ad_spawn_marker(self.ad_movetarget.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(self->ad_movetarget)->origin, G->cVR_OffHand);
		// self.state = ad_STATE_OFF;
		self.set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// if (self.waitmin == 1) {
	if (self->waitmin == 1.0f)
	{
		// dprint("\b[PROG_LIST]\b Only 1 item in list!\n");
		QBUILTIN(qb::dprint, QSTR(68221, "........... Only 1 item in list!\n"));
		// ad_spawn_marker(self.ad_movetarget.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(self->ad_movetarget)->origin, G->cVR_OffHand);
		// self.state = ad_STATE_OFF;
		self.set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// if (self.waitmin == 1 && ad_error_targ) {
	if ((self->waitmin == 1.0f) && ad_error_targ)
	{
		// dprint("\b[PROG_LIST]\b 2nd list item missing!\n");
		QBUILTIN(qb::dprint, QSTR(68222, "........... 2nd list item missing!\n"));
		// ad_spawn_marker(self.ad_movetarget.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(self->ad_movetarget)->origin, G->cVR_OffHand);
		// self.state = ad_STATE_OFF;
		self.set (&qfields::state, G->VR_ATT_DAGGER_);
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
		qc::ad_spawn_marker(E(self->ad_movetarget)->origin, G->cVR_OffHand);
		// self.state = ad_STATE_OFF;
		self.set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// if (self.waitmin != self.ad_waitmin2) {
	if (self->waitmin != self->ad_waitmin2)
	{
		// dprint("\b[TOTAL]\b List ("); dprint(ftos(self.waitmin));
		QBUILTIN(qb::dprint, QSTR(68225, "....... List ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->waitmin));
		// dprint(") Spn ("); dprint(ftos(self.ad_waitmin2));
		QBUILTIN(qb::dprint, QSTR(68226, ") Spn ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->ad_waitmin2));
		// dprint(") Dont match!\n");
		QBUILTIN(qb::dprint, QSTR(68227, ") Dont match!\n"));
		// ad_spawn_marker(self.ad_movetarget.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(self->ad_movetarget)->origin, G->cVR_OffHand);
		// self.state = ad_STATE_OFF;
		self.set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// if (self.state == ad_STATE_OFF)
	if (self->state == G->VR_ATT_DAGGER_)
	{
		// dprint("--------------------------------------\n\n");
		QBUILTIN(qb::dprint, QSTR(68228, "--------------------------------------\n\n"));
		// };
		return;
	}
	// self.goalentity = find(world, targetname, self.ad_target2);
	QBUILTIN(qb::find, G->world, fld::targetname, self->ad_target2.bits ());
	self.set (&qfields::goalentity, Ent (I(OFS_RETURN)));
	// while (self.goalentity) {
	for (;;)
	{
		frame.loop (2);
		if (!self->goalentity) break;
		// self.goalentity.touch = ad_item_progspawn_touch;
		Ent (self->goalentity).set (&qfields::touch, G->ad_item_progspawn_touch);
		// ad_item_progspawn_on(self.goalentity, self.ad_movetarget);
		qc::ad_item_progspawn_on(QI(self->goalentity.bits ()), QI(self->ad_movetarget.bits ()));
		// self.goalentity.owner = self;
		Ent (self->goalentity).set (&qfields::owner, G->self);
		// self.goalentity = find(self.goalentity, targetname, self.ad_target2);
		QBUILTIN(qb::find, self->goalentity.bits (), fld::targetname, self->ad_target2.bits ());
		self.set (&qfields::goalentity, Ent (I(OFS_RETURN)));
	}
	// }
	// dprint("\bTOTALS\b List ("); dprint(ftos(self.waitmin));
	QBUILTIN(qb::dprint, QSTR(68229, "...... List ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->waitmin));
	// dprint(") Spawns ("); dprint(ftos(self.ad_waitmin2));
	QBUILTIN(qb::dprint, QSTR(68230, ") Spawns ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->ad_waitmin2));
	// dprint(")\n\n");
	QBUILTIN(qb::dprint, QSTR(66973, ")\n\n"));
	// };
}

// ad/ad_items_progspn.qc:454
void ad_item_proglist_controller ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_proglist_controller, 3);
	const Ent self = game::self ();
	int t0;
	// if (!self.ad_movetarget.ad_progspawncont) {
	if (!E(self->ad_movetarget)->ad_progspawncont)
	{
		// self.ad_movetarget.ad_progspawncont = spawn();
		t0 = self->ad_movetarget.ofs ();
		QBUILTIN(qb::spawn);
		Ent (t0).set (&qfields::ad_progspawncont, Ent (I(OFS_RETURN)));
		// self.ad_movetarget.ad_progspawncont.ad_classtype = ad_CT_CONTROL;
		Ent (E(self->ad_movetarget)->ad_progspawncont).set (&qfields::ad_classtype, G->MIN_CHARMER_DISTANCE_);
		// self.ad_movetarget.ad_progspawncont.ad_classgroup = ad_CG_PROGRESSION;
		Ent (E(self->ad_movetarget)->ad_progspawncont).set (&qfields::ad_classgroup, G->VR_WALLTORCH_KNOCK_SPEED_);
		// self.ad_movetarget.ad_progspawncont.solid = ad_SOLID_NOT;
		Ent (E(self->ad_movetarget)->ad_progspawncont).set (&qfields::solid, 0.0f);
		// self.ad_movetarget.ad_progspawncont.movetype = ad_MOVETYPE_NONE;
		Ent (E(self->ad_movetarget)->ad_progspawncont).set (&qfields::movetype, 0.0f);
		// setorigin(self.ad_movetarget.ad_progspawncont, self.ad_movetarget.origin+'0 0 32');
		QBUILTIN(qb::setorigin, E(self->ad_movetarget)->ad_progspawncont.bits (), E(self->ad_movetarget)->origin + glm::vec3(0.0f, 0.0f, 32.0f));
		// setsize(self.ad_movetarget.ad_progspawncont, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, E(self->ad_movetarget)->ad_progspawncont.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_movetarget.ad_progspawncont.owner = self.ad_movetarget;
		Ent (E(self->ad_movetarget)->ad_progspawncont).set (&qfields::owner, self->ad_movetarget);
		// self.ad_movetarget.ad_progspawncont.target = self.target;
		Ent (E(self->ad_movetarget)->ad_progspawncont).set (&qfields::target, self->target);
		// self.ad_movetarget.ad_progspawncont.ad_movetarget = self.ad_movetarget;
		Ent (E(self->ad_movetarget)->ad_progspawncont).set (&qfields::ad_movetarget, self->ad_movetarget);
		// self.ad_movetarget.ad_progspawncont.ad_target2 = self.targetname;
		Ent (E(self->ad_movetarget)->ad_progspawncont).set (&qfields::ad_target2, self->targetname);
		// self.ad_movetarget.ad_progspawncont.state = ad_STATE_ON;
		Ent (E(self->ad_movetarget)->ad_progspawncont).set (&qfields::state, G->TRUE_);
		// self.ad_movetarget.ad_progspawncont.nextthink = time + 0.5;
		Ent (E(self->ad_movetarget)->ad_progspawncont).set (&qfields::nextthink, G->time + 0.5f);
		// self.ad_movetarget.ad_progspawncont.think = ad_item_proglist_controller_setup;
		Ent (E(self->ad_movetarget)->ad_progspawncont).set (&qfields::think, G->ad_item_proglist_controller_setup);
	}
	// };
}

// ad/ad_items_progspn.qc:490
void ad_item_progspawn_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_progspawn_setup, 3);
	const Ent self = game::self ();
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[PROG_SPN]\b targetname is missing!\n");
		QBUILTIN(qb::dprint, QSTR(68231, ".......... targetname is missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self.ofs ());
		// return;
		return;
	}
	// if (self.target == "") {
	if (QCPP_SEQ(self->target, QSTR(53425, "")))
	{
		// dprint("\b[PROG_SPN]\b target is missing!\n");
		QBUILTIN(qb::dprint, QSTR(68232, ".......... target is missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self.ofs ());
		// return;
		return;
	}
	// self.ad_movetarget = find(world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, self->target.bits ());
	self.set (&qfields::ad_movetarget, Ent (I(OFS_RETURN)));
	// if (!self.ad_movetarget) {
	if (!self->ad_movetarget)
	{
		// dprint("\b[PROG_SPN]\b missing target entity!\n");
		QBUILTIN(qb::dprint, QSTR(68233, ".......... missing target entity!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self.ofs ());
		// return;
		return;
	}
	// self.state = ad_STATE_ON;
	self.set (&qfields::state, G->TRUE_);
	// ad_item_proglist_controller();
	qc::ad_item_proglist_controller();
	// };
}

// ad/ad_items_progspn.qc:521
void ad_item_progspawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_progspawn, 16);
	const Ent self = game::self ();
	float t1;
	int t0;
	// self.ad_classtype = ad_CT_PROGSPAWN;
	self.set (&qfields::ad_classtype, G->ad_CT_PROGSPAWN);
	// self.ad_classgroup = ad_CG_PROGRESSION;
	self.set (&qfields::ad_classgroup, G->VR_WALLTORCH_KNOCK_SPEED_);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.ad_bbmins = self.ad_bbmaxs = ad_VEC_ORIGIN;
	self.set (&qfields::ad_bbmaxs, G->VEC_ORIGIN_);
	self.set (&qfields::ad_bbmins, G->VEC_ORIGIN_);
	// setsize(self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, self->ad_bbmins, self->ad_bbmaxs);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.skin = self.frame = 0;
	self.set (&qfields::frame, 0.0f);
	self.set (&qfields::skin, 0.0f);
	// self.velocity = self.avelocity = '0 0 0';
	self.set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.nextthink = time + 0.1 + (random()*0.4);
	t0 = QI(G->time + 0.100000001f);
	t1 = qbi::random() * 0.400000006f;
	t0 = QI(QF(t0) + t1);
	self.set (&qfields::nextthink, QF(t0));
	// self.think = ad_item_progspawn_setup;
	self.set (&qfields::think, G->ad_item_progspawn_setup);
	// };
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
