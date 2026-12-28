// ad_items_progspn.cpp -- the game code of QuakeC's ad/ad_items_progspn.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_items.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_items_progspn.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int origin_z = 12;
constexpr int angles_y = 20;
constexpr int targetname = 91;
constexpr int ad_sighttarget = 3095;
} // namespace fld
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
constexpr int ad_SUB_Null = 9730;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dont_match_nl {68227}; // ") Dont match!\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm end {68218}; // " END "
constexpr game::StrImm list {68225}; // "....... List ("
constexpr game::StrImm list_2 {68229}; // "...... List ("
constexpr game::StrImm missing_progspawnlist_key_nl {68219}; // "........... missing progspawnlist key!\n"
constexpr game::StrImm missing_target_entity_nl {68233}; // ".......... missing target entity!\n"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n2nd_list_item_missing_nl {68222}; // "........... 2nd list item missing!\n"
constexpr game::StrImm nl {68214}; // ".............................\n"
constexpr game::StrImm nl_2 {67122}; // "--------------------------------------\n"
constexpr game::StrImm nl_3 {53510}; // "\n"
constexpr game::StrImm nl_nl {68228}; // "--------------------------------------\n\n"
constexpr game::StrImm nl_nl_2 {66973}; // ")\n\n"
constexpr game::StrImm no {68217}; // " No  "
constexpr game::StrImm no_ekey_item_targ_class_nl {68215}; // "No Ekey Item Targ Class\n"
constexpr game::StrImm only_1_item_in_list_nl {68221}; // "........... Only 1 item in list!\n"
constexpr game::StrImm respawn_spawnflag_ignored_nl {68223}; // "........... RESPAWN spawnflag ignored!\n"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm spawns {68230}; // ") Spawns ("
constexpr game::StrImm spn {68226}; // ") Spn ("
constexpr game::StrImm target_is_missing_nl {68232}; // ".......... target is missing!\n"
constexpr game::StrImm targetname_is_missing_nl {68231}; // ".......... targetname is missing!\n"
constexpr game::StrImm wrong_entity_type_nl {68220}; // "........... wrong entity type!\n"
constexpr game::StrImm wrong_entity_type_nl_2 {68224}; // ".......... wrong entity type!\n"
constexpr game::StrImm yes {68216}; // " Yes "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_items_progspn.qc:35
void ad_item_proglist_setup (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_proglist_setup);
	// Only works with items
	if (!QI ((float)((int)E (ad_targ)->flags & (int)qk::FL_ITEM)))
	{
		return;
	}
	// No more thinking/animation
	ad_targ.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
	ad_targ.set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	// Never fire think
	ad_targ.set (&qfields::nextthink, -1.0f);
	// reset effects
	ad_targ.set (&qfields::effects, 0.0f);
	// Make sure no model
	ad_targ.set (&qfields::modelindex, 0.0f);
	// invisible
	bi::setmodel (ad_targ, qstr::empty);
	// No size, no impact
	bi::setsize (ad_targ, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// Stationary
	ad_targ.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// no world interaction
	ad_targ.set (&qfields::solid, qk::SOLID_NOT);
	// Entity state off
	ad_targ.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	// No pain/death triggers
	ad_targ.set (&qfields::takedamage, qk::DAMAGE_NO);
	// Frozen inplace
	ad_targ.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	ad_targ.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// ad/ad_items_progspn.qc:53
void ad_item_progspawn_animateskin (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_progspawn_animateskin);
	if (self->state == qk::ad_STATE_OFF)
	{
		return;
	}
	if (self->ad_item_skinanim == 0.0f)
	{
		return;
	}
	self.set (&qfields::ad_item_skinanim_no, self->ad_item_skinanim_no + 1.0f);
	if (self->ad_item_skinanim_no > qk::ad_MODEL_ANIM_RANGE)
	{
		self.set (&qfields::ad_item_skinanim_no, 0.0f);
	}
	self.set (&qfields::skin, self->ad_item_skinanim_no);
	self.set (&qfields::think, game::Fn (fnum::ad_item_progspawn_animateskin));
	// self.nextthink = time + (ad_MODEL_ANIM_SPEED * 0.1);
	self.set (&qfields::nextthink, G->time + 0.300000012f);
}

// ad/ad_items_progspn.qc:74
void ad_item_progspawn_fx (glm::vec3 ad_org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_progspawn_fx);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_TELEPORT);
	qc::WriteCoord (to::everyoneLossy (), ad_org.x);
	qc::WriteCoord (to::everyoneLossy (), ad_org.y);
	qc::WriteCoord (to::everyoneLossy (), ad_org.z);
}

// ad/ad_items_progspn.qc:84
void ad_item_progspawn_off (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_progspawn_off);
	ad_targ.set (&qfields::movetype, qk::MOVETYPE_NONE);
	ad_targ.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (ad_targ, qstr::empty);
	bi::setsize (ad_targ, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	if (E (ad_targ)->ad_attachment)
	{
		bi::setmodel (E (ad_targ)->ad_attachment, qstr::empty);
		bi::setsize (E (ad_targ)->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	}
	ad_targ.set (&qfields::state, qk::ad_STATE_OFF);
	ad_targ.set (&qfields::ad_item_skinanim, 0.0f);
	if (qc::ad_query_configflag (qk::ad_SVR_PARTICLES) && E (ad_targ)->ad_part_emitter.bits ())
	{
		qc::ad_misc_particle_off (game::self (), E (ad_targ)->ad_part_emitter);
	}
}

// ad/ad_items_progspn.qc:106
void ad_item_progspawn_on (Ent ad_targ, Ent ad_spnlist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_progspawn_on);
	ad_targ.set (&qfields::movetype, qk::MOVETYPE_NONE);
	ad_targ.set (&qfields::solid, qk::SOLID_TRIGGER);
	ad_targ.set (&qfields::frame, 0.0f);
	ad_targ.set (&qfields::skin, 0.0f);
	bi::setmodel (ad_targ, E (ad_spnlist)->mdl);
	bi::setsize (ad_targ, E (ad_spnlist)->ad_bbmins, E (ad_spnlist)->ad_bbmaxs);
	bi::setorigin (ad_targ, E (ad_targ)->oldorigin);
	ad_targ.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	ad_targ.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	ad_targ.set (&qfields::state, qk::ad_STATE_ON);
	ad_targ.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	if (E (ad_spnlist)->ad_bbmins.z < 0.0f)
	{
		QSETF (ad_targ, fld::origin_z, 504206, E (ad_targ)->oldorigin.z - E (ad_spnlist)->ad_bbmins.z);
	}
	ad_targ.set (&qfields::ad_part_active, E (ad_spnlist)->ad_part_active);
	ad_targ.set (&qfields::ad_respawn_style, E (ad_spnlist)->ad_respawn_style);
	ad_targ.set (&qfields::ad_respawn_ofs, E (ad_spnlist)->ad_respawn_ofs);
	ad_targ.set (&qfields::items, E (ad_spnlist)->items);
	ad_targ.set (&qfields::ad_moditems, E (ad_spnlist)->ad_moditems);
	if (qc::ad_query_configflag (qk::ad_SVR_PARTICLES) == qk::ad_SVR_PARTICLES)
	{
		if ((float)((int)E (ad_spnlist)->spawnflags & (int)qk::ad_ITEM_NOEFFECTS) && E (ad_targ)->ad_part_emitter.bits ())
		{
			qc::ad_misc_particle_off (game::self (), E (ad_targ)->ad_part_emitter);
		}
		else if ((E (ad_targ)->ad_part_active < 1.0f) && E (ad_targ)->ad_part_emitter.bits ())
		{
			qc::ad_misc_particle_off (game::self (), E (ad_targ)->ad_part_emitter);
		}
		else if (E (ad_targ)->ad_part_active > 0.0f)
		{
			if (!E (ad_targ)->ad_part_emitter)
			{
				ad_targ.set (&qfields::ad_part_emitter,
				             qc::ad_spawn_pemitter (ad_targ, ad_targ, E (ad_targ)->ad_part_active, qk::ad_PARTICLE_START_ON));
			}
			else
			{
				E (ad_targ)->ad_part_emitter.set (&qfields::ad_part_style, E (ad_targ)->ad_part_active);
				qc::ad_misc_particle_style (E (ad_targ)->ad_part_emitter);
				qc::ad_misc_particle_on (E (ad_targ)->ad_part_emitter);
			}
		}
	}
	if (E (ad_spnlist)->ad_classgroup == qk::ad_CG_AMMOITEM)
	{
		if (E (ad_spnlist)->angles.y < 1.0f)
		{
			QSETF (ad_targ, fld::angles_y, 504274, qbi::rint (qbi::random () * 359.0f));
		}
		else
		{
			ad_targ.set (&qfields::angles, E (ad_spnlist)->angles);
		}
		if (E (ad_spnlist)->ad_frame_override != 0.0f)
		{
			if (E (ad_spnlist)->ad_frame_box == -1.0f)
			{
				ad_targ.set (&qfields::frame, qbi::rint (1.0f + (qbi::random () * 6.0f)));
			}
			else if (E (ad_spnlist)->ad_frame_box > 7.0f)
			{
				ad_spnlist.set (&qfields::ad_frame_box, 1.0f);
			}
			if (E (ad_spnlist)->ad_frame_box > 0.0f)
			{
				ad_targ.set (&qfields::frame, E (ad_spnlist)->ad_frame_box);
			}
			if (E (ad_targ)->ad_attachment)
			{
				bi::setmodel (E (ad_targ)->ad_attachment, qstr::empty);
				bi::setsize (E (ad_targ)->ad_attachment, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
			}
		}
		else
		{
			int t0 = QI ((float)((int)E (ad_spnlist)->spawnflags & (int)qk::ad_A_LID));
			float t1 = QF (t0) != 0.0f;
			if (QI (t1))
			{
				t1 = QCPP_SNE (E (ad_spnlist)->ad_headmdl, qstr::empty);
			}
			if (QF (t0) && t1)
			{
				if (!E (ad_targ)->ad_attachment)
				{
					ad_targ.set (&qfields::ad_attachment, bi::spawn ());
					E (ad_targ)->ad_attachment.set (&qfields::owner, ad_targ);
				}
				E (ad_targ)->ad_attachment.set (&qfields::solid, qk::SOLID_NOT);
				E (ad_targ)->ad_attachment.set (&qfields::movetype, E (ad_targ)->movetype);
				bi::setmodel (E (ad_targ)->ad_attachment, E (ad_spnlist)->ad_headmdl);
				bi::setsize (E (ad_targ)->ad_attachment, E (ad_targ)->mins, E (ad_targ)->maxs);
				bi::setorigin (E (ad_targ)->ad_attachment, E (ad_targ)->origin + glm::vec3 (0.0f, 0.0f, 1.0f));
				t1 = E (E (ad_targ)->ad_attachment)->flags -
				     (float)((int)E (E (ad_targ)->ad_attachment)->flags & (int)qk::FL_ONGROUND);
				E (ad_targ)->ad_attachment.set (&qfields::flags, t1);
				E (ad_targ)->ad_attachment.set (&qfields::angles, E (ad_targ)->angles);
				if (E (ad_spnlist)->ad_frame_box == 0.0f)
				{
					t0 = E (ad_targ)->ad_attachment.ofs ();
					Ent (t0).set (&qfields::frame, qbi::rint (1.0f + (qbi::random () * 6.0f)));
				}
				else if (E (ad_spnlist)->ad_frame_box > 7.0f)
				{
					ad_spnlist.set (&qfields::ad_frame_box, 1.0f);
				}
				if (E (ad_spnlist)->ad_frame_box > 0.0f)
				{
					E (ad_targ)->ad_attachment.set (&qfields::frame, E (ad_spnlist)->ad_frame_box);
				}
				if (E (ad_targ)->ad_classtype == qk::ad_CT_AMMOSHELLS)
				{
					E (ad_targ)->ad_attachment.set (&qfields::skin, E (ad_targ)->skin);
				}
				else
				{
					E (ad_targ)->ad_attachment.set (&qfields::skin, 2.0f + E (ad_targ)->skin);
				}
			}
		}
	}
	if (E (ad_spnlist)->ad_classgroup == qk::ad_CG_ARMOR)
	{
		ad_targ.set (&qfields::skin, E (ad_spnlist)->skin);
		return;
	}
	if (E (ad_spnlist)->ad_classgroup == qk::ad_CG_KEY)
	{
		ad_targ.set (&qfields::skin, E (ad_spnlist)->skin);
		return;
	}
	if (E (ad_spnlist)->ad_classtype == qk::ad_CT_AMMOITEMPACK)
	{
		ad_targ.set (&qfields::skin, E (ad_spnlist)->ad_exactskin);
		return;
	}
	if ((E (ad_spnlist)->ad_classgroup == qk::ad_CG_HEALTH) && E (ad_spnlist)->ad_item_skinanim)
	{
		ad_targ.set (&qfields::ad_item_skinanim, E (ad_spnlist)->ad_item_skinanim);
		ad_targ.set (&qfields::ad_item_skinanim_no, 0.0f);
		ad_targ.set (&qfields::think, game::Fn (fnum::ad_item_progspawn_animateskin));
		ad_targ.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// ad/ad_items_progspn.qc:217
void ad_item_progspawn_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_progspawn_touch);
	float t0;
	int ad_oself;
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		qc::ad_entity_hide (G->self);
		return;
	}
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (E (G->other)->health < 1.0f)
	{
		return;
	}
	if ((float)((int)E (G->other)->flags & (int)qk::FL_NOTARGET) != 0.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_STATE_OFF)
	{
		return;
	}
	if (E (E (G->self)->owner)->state == qk::ad_STATE_OFF)
	{
		return;
	}
	if (E (E (E (G->self)->owner)->ad_movetarget)->ad_classgroup == qk::ad_CG_HEALTH)
	{
		t0 = qc::ad_health_pickupcondition (G->other, Ent (QI (E (E (G->self)->owner)->ad_movetarget.bits ()))) != 0.0f;
		if (!QI (t0))
			goto s504526;
		return;
	}
	if (E (E (E (G->self)->owner)->ad_movetarget)->ad_classgroup == qk::ad_CG_ARMOR)
	{
		t0 = qc::ad_armor_pickupcondition (G->other, Ent (QI (E (E (G->self)->owner)->ad_movetarget.bits ()))) != 0.0f;
		if (!QI (t0))
			goto s504526;
		return;
	}
	if (E (E (E (G->self)->owner)->ad_movetarget)->ad_classgroup == qk::ad_CG_AMMOITEM)
	{
		t0 = qc::ad_ammo_pickupcondition (G->other, Ent (QI (E (E (G->self)->owner)->ad_movetarget.bits ()))) != 0.0f;
		if (!QI (t0))
			goto s504526;
		return;
	}
	if (E (E (E (G->self)->owner)->ad_movetarget)->ad_classgroup == qk::ad_CG_KEY)
	{
		t0 = qc::ad_key_pickupcondition (G->other, Ent (QI (E (E (G->self)->owner)->ad_movetarget.bits ()))) != 0.0f;
		if (!QI (t0))
			goto s504526;
		return;
	}
	if (E (E (E (G->self)->owner)->ad_movetarget)->ad_classgroup == qk::ad_CG_RUNE)
	{
		t0 = qc::ad_sigil_pickupcondition (Ent (QI (E (E (G->self)->owner)->ad_movetarget.bits ()))) != 0.0f;
		if (QI (t0))
		{
			return;
		}
	}
s504526:
	qc::ad_item_progspawn_off (G->self);
	if (QI (QCPP_SNE (E (G->self)->ad_target2, qstr::empty)))
	{
		qc::ad_trigger_strs (game::Str (QI (E (G->self)->ad_target2.bits ())), G->other);
	}
	if (QI (QCPP_SNE (E (G->self)->message, qstr::empty)))
	{
		qc::ad_centerprint (G->other, game::Str (QI (E (G->self)->message.bits ())));
	}
	if (E (E (E (G->self)->owner)->ad_movetarget)->ad_touch2)
	{
		ad_oself = G->self.ofs ();
		G->self = E (E (G->self)->owner)->ad_movetarget;
		QCALLD (E (G->self)->ad_touch2);
		G->self = Ent (ad_oself);
	}
	if (QCPP_SEQ (E (E (E (G->self)->owner)->ad_movetarget)->target, qstr::empty))
	{
		Ent (E (G->self)->owner).set (&qfields::state, qk::ad_STATE_OFF);
	}
	else
	{
		game::self ().set (&qfields::goalentity,
		                   bi::find (G->world, fld::targetname, E (E (E (G->self)->owner)->ad_movetarget)->target));
		if (!E (G->self)->goalentity)
		{
			Ent (E (G->self)->owner).set (&qfields::state, qk::ad_STATE_OFF);
		}
		else
		{
			Ent (E (G->self)->owner).set (&qfields::ad_movetarget, E (G->self)->goalentity);
		}
	}
	game::self ().set (&qfields::goalentity, bi::find (G->world, fld::targetname, E (E (G->self)->owner)->ad_target2));
	for (;;)
	{
		frame.loop ();
		if (!E (G->self)->goalentity)
			break;
		if (E (E (G->self)->owner)->state == qk::ad_STATE_OFF)
		{
			qc::ad_item_progspawn_off (Ent (QI (E (G->self)->goalentity.bits ())));
		}
		else if (E (E (G->self)->goalentity)->state == qk::ad_STATE_ON)
		{
			if (!QI ((float)((int)E (E (G->self)->goalentity)->spawnflags & (int)qk::ad_PROG_NOTELEFX)))
			{
				qc::ad_item_progspawn_fx (E (E (G->self)->goalentity)->origin);
			}
			qc::ad_item_progspawn_on (Ent (QI (E (G->self)->goalentity.bits ())),
			                          Ent (QI (E (E (G->self)->owner)->ad_movetarget.bits ())));
		}
		else
		{
			qc::ad_item_progspawn_off (Ent (QI (E (G->self)->goalentity.bits ())));
		}
		game::self ().set (&qfields::goalentity,
		                   bi::find (E (G->self)->goalentity, fld::targetname, E (E (G->self)->owner)->ad_target2));
	}
}

// ad/ad_items_progspn.qc:312
void ad_item_proglist_controller_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_proglist_controller_setup);
	[[maybe_unused]] float ad_float_spnflag;
	[[maybe_unused]] float ad_coop_warning;
	self.set (&qfields::ad_waitmin2, 0.0f);
	self.set (&qfields::waitmin, 0.0f);
	float ad_error_spawn = 0.0f;
	float ad_error_targ = 0.0f;
	float ad_error_flag = 0.0f;
	float ad_error_ekey = 0.0f;
	ad_float_spnflag = 0.0f;
	float ad_respawn_spnflag = 0.0f;
	ad_coop_warning = 0.0f;
	float ad_exit_targ = 0.0f;
	self.set (&qfields::ad_sighttarget, self->target);
	self.set (&qfields::goalentity, bi::find (G->world, fld::targetname, self->ad_sighttarget));
	game::dprint (qstr::nl, qstr::nl_2, qstr::no_ekey_item_targ_class_nl);
	while (frame.turn () && self->goalentity)
	{
		self.set (&qfields::waitmin, self->waitmin + 1.0f);
		int t1 = QCPP_ADDRESS (self, fld::ad_sighttarget, 504655);
		QCPP_STOREP (t1, E (self->goalentity)->target);
		if (self->waitmin < 9.0f)
		{
			bi::dprint (qstr::n0);
		}
		game::dprint (self->waitmin);
		if (E (self->goalentity)->ad_progspawnlist != 0.0f)
		{
			bi::dprint (qstr::yes);
		}
		else
		{
			bi::dprint (qstr::no);
			ad_error_ekey = 1.0f;
		}
		if ((float)((int)E (self->goalentity)->flags & (int)qk::FL_ITEM) != 0.0f)
		{
			bi::dprint (qstr::yes);
		}
		else
		{
			bi::dprint (qstr::no);
			ad_error_flag = 1.0f;
		}
		if (E (self->goalentity)->ad_classgroup == qk::ad_CG_KEY)
		{
			ad_coop_warning = 1.0f;
		}
		if ((float)((int)E (self->goalentity)->spawnflags & (int)qk::ad_ITEM_RESPAWN) != 0.0f)
		{
			ad_respawn_spnflag = 1.0f;
		}
		if ((float)((int)E (self->goalentity)->spawnflags & (int)qk::ad_ITEM_FLOATING) != 0.0f)
		{
			ad_float_spnflag = 1.0f;
		}
		if (QI (QCPP_SNE (E (self->goalentity)->target, qstr::empty)))
		{
			bi::dprint (qstr::yes);
		}
		else
		{
			bi::dprint (qstr::end);
			ad_exit_targ = 1.0f;
		}
		game::dprint (qstr::space, E (self->goalentity)->classname, qstr::nl_3);
		if (ad_exit_targ != 0.0f)
		{
			self.set (&qfields::goalentity, G->world);
			continue;
		}
		self.set (&qfields::goalentity, bi::find (G->world, fld::targetname, self->ad_sighttarget));
		int t0 = QI (self->waitmin == 1.0f);
		if (t0)
		{
			t1 = QI (QCPP_ENOT (self->goalentity));
		}
		if (!(QF (t0) && QF (t1)))
			continue;
		ad_error_targ = 1.0f;
	}
	bi::dprint (qstr::nl_2);
	self.set (&qfields::goalentity, bi::find (G->world, fld::targetname, self->ad_target2));
	while (frame.turn () && self->goalentity)
	{
		self.set (&qfields::ad_waitmin2, self->ad_waitmin2 + 1.0f);
		if (E (self->goalentity)->ad_classtype != qk::ad_CT_PROGSPAWN)
		{
			ad_error_spawn = 1.0f;
		}
		self.set (&qfields::goalentity, bi::find (self->goalentity, fld::targetname, self->ad_target2));
	}
	if (ad_error_ekey != 0.0f)
	{
		bi::dprint (qstr::missing_progspawnlist_key_nl);
		qc::ad_spawn_marker (E (self->ad_movetarget)->origin, qk::ad_SPNMARK_YELLOW);
		self.set (&qfields::state, qk::ad_STATE_OFF);
	}
	if (ad_error_flag != 0.0f)
	{
		bi::dprint (qstr::wrong_entity_type_nl);
		qc::ad_spawn_marker (E (self->ad_movetarget)->origin, qk::ad_SPNMARK_YELLOW);
		self.set (&qfields::state, qk::ad_STATE_OFF);
	}
	if (self->waitmin == 1.0f)
	{
		bi::dprint (qstr::only_1_item_in_list_nl);
		qc::ad_spawn_marker (E (self->ad_movetarget)->origin, qk::ad_SPNMARK_YELLOW);
		self.set (&qfields::state, qk::ad_STATE_OFF);
	}
	if ((self->waitmin == 1.0f) && ad_error_targ)
	{
		bi::dprint (qstr::n2nd_list_item_missing_nl);
		qc::ad_spawn_marker (E (self->ad_movetarget)->origin, qk::ad_SPNMARK_YELLOW);
		self.set (&qfields::state, qk::ad_STATE_OFF);
	}
	if (ad_respawn_spnflag != 0.0f)
	{
		bi::dprint (qstr::respawn_spawnflag_ignored_nl);
	}
	if (ad_error_spawn != 0.0f)
	{
		bi::dprint (qstr::wrong_entity_type_nl_2);
		qc::ad_spawn_marker (E (self->ad_movetarget)->origin, qk::ad_SPNMARK_YELLOW);
		self.set (&qfields::state, qk::ad_STATE_OFF);
	}
	if (self->waitmin != self->ad_waitmin2)
	{
		game::dprint (qstr::list, self->waitmin, qstr::spn, self->ad_waitmin2, qstr::dont_match_nl);
		qc::ad_spawn_marker (E (self->ad_movetarget)->origin, qk::ad_SPNMARK_YELLOW);
		self.set (&qfields::state, qk::ad_STATE_OFF);
	}
	if (self->state == qk::ad_STATE_OFF)
	{
		bi::dprint (qstr::nl_nl);
		return;
	}
	self.set (&qfields::goalentity, bi::find (G->world, fld::targetname, self->ad_target2));
	while (frame.turn () && self->goalentity)
	{
		self->goalentity.set (&qfields::touch, game::Fn (fnum::ad_item_progspawn_touch));
		qc::ad_item_progspawn_on (self->goalentity, self->ad_movetarget);
		self->goalentity.set (&qfields::owner, self);
		self.set (&qfields::goalentity, bi::find (self->goalentity, fld::targetname, self->ad_target2));
	}
	game::dprint (qstr::list_2, self->waitmin, qstr::spawns, self->ad_waitmin2, qstr::nl_nl_2);
}

// ad/ad_items_progspn.qc:454
void ad_item_proglist_controller (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_proglist_controller);
	if (!E (self->ad_movetarget)->ad_progspawncont)
	{
		int t0 = self->ad_movetarget.ofs ();
		Ent (t0).set (&qfields::ad_progspawncont, bi::spawn ());
		Ent (E (self->ad_movetarget)->ad_progspawncont).set (&qfields::ad_classtype, qk::ad_CT_CONTROL);
		Ent (E (self->ad_movetarget)->ad_progspawncont).set (&qfields::ad_classgroup, qk::ad_CG_PROGRESSION);
		Ent (E (self->ad_movetarget)->ad_progspawncont).set (&qfields::solid, qk::SOLID_NOT);
		Ent (E (self->ad_movetarget)->ad_progspawncont).set (&qfields::movetype, qk::MOVETYPE_NONE);
		bi::setorigin (E (self->ad_movetarget)->ad_progspawncont,
		               E (self->ad_movetarget)->origin + glm::vec3 (0.0f, 0.0f, 32.0f));
		bi::setsize (E (self->ad_movetarget)->ad_progspawncont, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		Ent (E (self->ad_movetarget)->ad_progspawncont).set (&qfields::owner, self->ad_movetarget);
		Ent (E (self->ad_movetarget)->ad_progspawncont).set (&qfields::target, self->target);
		Ent (E (self->ad_movetarget)->ad_progspawncont).set (&qfields::ad_movetarget, self->ad_movetarget);
		Ent (E (self->ad_movetarget)->ad_progspawncont).set (&qfields::ad_target2, self->targetname);
		Ent (E (self->ad_movetarget)->ad_progspawncont).set (&qfields::state, qk::ad_STATE_ON);
		Ent (E (self->ad_movetarget)->ad_progspawncont).set (&qfields::nextthink, G->time + 0.5f);
		Ent (E (self->ad_movetarget)->ad_progspawncont).set (&qfields::think, game::Fn (fnum::ad_item_proglist_controller_setup));
	}
}

// ad/ad_items_progspn.qc:490
void ad_item_progspawn_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_progspawn_setup);
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::targetname_is_missing_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		qc::ad_entity_hide (self);
		return;
	}
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		bi::dprint (qstr::target_is_missing_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		qc::ad_entity_hide (self);
		return;
	}
	self.set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, self->target));
	if (!self->ad_movetarget)
	{
		bi::dprint (qstr::missing_target_entity_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		qc::ad_entity_hide (self);
		return;
	}
	self.set (&qfields::state, qk::ad_STATE_ON);
	qc::ad_item_proglist_controller (self);
}

// ad/ad_items_progspn.qc:521
void ad_item_progspawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_item_progspawn);
	self.set (&qfields::ad_classtype, qk::ad_CT_PROGSPAWN);
	self.set (&qfields::ad_classgroup, qk::ad_CG_PROGRESSION);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::ad_bbmaxs, qk::VEC_ORIGIN);
	self.set (&qfields::ad_bbmins, qk::VEC_ORIGIN);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	self.set (&qfields::oldorigin, self->origin);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::frame, 0.0f);
	self.set (&qfields::skin, 0.0f);
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::state, qk::ad_STATE_OFF);
	self.set (&qfields::nextthink, (G->time + 0.100000001f) + (qbi::random () * 0.400000006f));
	self.set (&qfields::think, game::Fn (fnum::ad_item_progspawn_setup));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
