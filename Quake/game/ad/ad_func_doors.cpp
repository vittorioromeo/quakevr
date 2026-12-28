// ad_func_doors.cpp -- the game code of QuakeC's ad/ad_func_doors.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_func.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_func_doors.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int nextthink = 46;
constexpr int health = 48;
constexpr int targetname = 91;
constexpr int message = 99;
constexpr int classname = 28;
constexpr int spawnflags = 89;
constexpr int ad_trigger_field = 3060;
constexpr int frame = 30;
constexpr int max_health = 79;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_EntitiesTouching = 11023;
constexpr int ad_func_door_trigger_touch = 11024;
constexpr int ad_func_door_spawn_field = 11025;
constexpr int ad_func_door_angletarget = 11026;
constexpr int ad_func_door_final_setup = 11027;
constexpr int ad_func_door_link = 11028;
constexpr int ad_func_door_hit_bottom = 11029;
constexpr int ad_func_door_go_down = 11030;
constexpr int ad_func_door_hit_top = 11031;
constexpr int ad_func_door_go_up = 11032;
constexpr int ad_func_door_fire = 11033;
constexpr int ad_func_door_use = 11034;
constexpr int ad_func_door_killed = 11035;
constexpr int ad_func_door_touch = 11036;
constexpr int ad_func_door_on = 11037;
constexpr int ad_func_door_off = 11038;
constexpr int ad_func_door_disable = 11039;
constexpr int ad_func_door_reset = 11040;
constexpr int ad_func_door_blocked = 11041;
constexpr int ad_func_door = 11042;
constexpr int ad_trigger_doorstate_use = 11043;
constexpr int ad_trigger_doorstate_delay = 11044;
constexpr int ad_trigger_doorstate_setup = 11045;
constexpr int ad_trigger_doorstate = 11046;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_entity_state_use = 9790;
constexpr int ad_trigger_counter_use = 10935;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a {55407}; // "a"
constexpr game::StrImm angletarget_start_open_not_supported_nl {68408}; // "........... angletarget + start open not supported!\n"
constexpr game::StrImm custom_key_value_not_supported_nl {68404}; // "........... Custom key value not supported\n"
constexpr game::StrImm doors_basetry_wav {55510}; // "doors/basetry.wav"
constexpr game::StrImm doors_baseuse_wav {55511}; // "doors/baseuse.wav"
constexpr game::StrImm doors_ddoor1_wav {56706}; // "doors/ddoor1.wav"
constexpr game::StrImm doors_ddoor2_wav {56707}; // "doors/ddoor2.wav"
constexpr game::StrImm doors_doormv1_wav {55538}; // "doors/doormv1.wav"
constexpr game::StrImm doors_drclos4_wav {55537}; // "doors/drclos4.wav"
constexpr game::StrImm doors_hydro1_wav {56702}; // "doors/hydro1.wav"
constexpr game::StrImm doors_hydro2_wav {56703}; // "doors/hydro2.wav"
constexpr game::StrImm doors_medtry_wav {55514}; // "doors/medtry.wav"
constexpr game::StrImm doors_meduse_wav {55515}; // "doors/meduse.wav"
constexpr game::StrImm doors_rattle1_wav {68396}; // "doors/rattle1.wav"
constexpr game::StrImm doors_rattle2_wav {68397}; // "doors/rattle2.wav"
constexpr game::StrImm doors_rattle6_wav {68398}; // "doors/rattle6.wav"
constexpr game::StrImm doors_rattle_tech1_wav {68399}; // "doors/rattle_tech1.wav"
constexpr game::StrImm doors_rattle_tech2_wav {68400}; // "doors/rattle_tech2.wav"
constexpr game::StrImm doors_rattle_tech3_wav {68401}; // "doors/rattle_tech3.wav"
constexpr game::StrImm doors_rattle_tech4_wav {68402}; // "doors/rattle_tech4.wav"
constexpr game::StrImm doors_runetry_wav {55512}; // "doors/runetry.wav"
constexpr game::StrImm doors_runeuse_wav {55513}; // "doors/runeuse.wav"
constexpr game::StrImm doors_stndr1_wav {56704}; // "doors/stndr1.wav"
constexpr game::StrImm doors_stndr2_wav {56705}; // "doors/stndr2.wav"
constexpr game::StrImm dot_dot_dot_dot_dot_dot {68411}; // "................ "
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm gold_key_nl {68395}; // "Gold key\n"
constexpr game::StrImm misc_secret3_wav {66953}; // "misc/secret3.wav"
constexpr game::StrImm misc_trigger1_wav {56846}; // "misc/trigger1.wav"
constexpr game::StrImm missing_target_nl {68415}; // "................ Missing target!\n"
constexpr game::StrImm missing_toggle_spawnflag_nl {68412}; // " missing toggle spawnflag!\n"
constexpr game::StrImm nl {68389}; // "-----------------------------------------------\n"
constexpr game::StrImm nl_2 {53510}; // "\n"
constexpr game::StrImm nl_door_light_style {68410}; // "\n[DOOR] Light style ("
constexpr game::StrImm nl_nl {68390}; // "-----------------------------------------------\n\n"
constexpr game::StrImm nl_nl_2 {66973}; // ")\n\n"
constexpr game::StrImm plats_medplat1_wav {56763}; // "plats/medplat1.wav"
constexpr game::StrImm plats_medplat2_wav {56764}; // "plats/medplat2.wav"
constexpr game::StrImm plats_plat1_wav {56761}; // "plats/plat1.wav"
constexpr game::StrImm plats_plat2_wav {56762}; // "plats/plat2.wav"
constexpr game::StrImm really_bad_situation_must_fix_nl {68388}; // "........... really bad situation, must fix!\n"
constexpr game::StrImm rp_space_lp {68414}; // ") ("
constexpr game::StrImm self_owner_self_nl {68391}; // "........... self.owner != self\n"
constexpr game::StrImm silver_key_nl {68394}; // "Silver key\n"
constexpr game::StrImm target {68413}; // "................ Target ("
constexpr game::StrImm targetname_required_for_midstart_nl {68409}; // "........... targetname required for midstart!\n"
constexpr game::StrImm wrong_nl {67078}; // ") Wrong!\n"
constexpr game::StrImm you_keep_the_key_after_use {68392}; // "You keep the key after use!\n"
constexpr game::StrImm you_need_the_custom_key {68403}; // "You need the custom key"
constexpr game::StrImm you_need_the_gold_key {56696}; // "You need the gold key"
constexpr game::StrImm you_need_the_gold_keycard {56694}; // "You need the gold keycard"
constexpr game::StrImm you_need_the_gold_runekey {56695}; // "You need the gold runekey"
constexpr game::StrImm you_need_the_silver_key {56693}; // "You need the silver key"
constexpr game::StrImm you_need_the_silver_keycard {56691}; // "You need the silver keycard"
constexpr game::StrImm you_need_the_silver_runekey {56692}; // "You need the silver runekey"
constexpr game::StrImm you_used_the {68393}; // "You used the "
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_func_doors.qc:66
float ad_EntitiesTouching (Ent ad_e1, Ent ad_e2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_EntitiesTouching);
	if (E (ad_e1)->mins.x > E (ad_e2)->maxs.x)
	{
		return 0.0f;
	}
	if (E (ad_e1)->mins.y > E (ad_e2)->maxs.y)
	{
		return 0.0f;
	}
	if (E (ad_e1)->mins.z > E (ad_e2)->maxs.z)
	{
		return 0.0f;
	}
	if (E (ad_e1)->maxs.x < E (ad_e2)->mins.x)
	{
		return 0.0f;
	}
	if (E (ad_e1)->maxs.y < E (ad_e2)->mins.y)
	{
		return 0.0f;
	}
	if (E (ad_e1)->maxs.z < E (ad_e2)->mins.z)
	{
		return 0.0f;
	}
	return 1.0f;
}

// ad/ad_func_doors.qc:78
void ad_func_door_trigger_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_trigger_touch);
	if (E (E (G->self)->owner)->ad_estate == qk::ad_ESTATE_BLOCK)
	{
		return;
	}
	if ((float)((int)E (E (G->self)->owner)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		return;
	}
	if (E (G->other)->health < 1.0f)
	{
		return;
	}
	if (E (G->other)->ad_classtype == qk::ad_CT_FUNCBREAK)
	{
		return;
	}
	if ((float)((int)E (G->other)->flags & (int)qk::FL_ITEM) != 0.0f)
	{
		return;
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	game::self ().set (&qfields::ad_attack_finished, G->time + 1.0f);
	G->ad_activator = G->other;
	G->self = E (G->self)->owner;
	// func_door_use
	QCALLD (E (G->self)->ad_estate_use);
}

// ad/ad_func_doors.qc:96
Ent ad_func_door_spawn_field (Ent self, glm::vec3 ad_fmins, glm::vec3 ad_fmaxs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_spawn_field);
	int ad_trigger = bi::spawn ().ofs ();
	Ent (ad_trigger).set (&qfields::ad_classtype, qk::ad_CT_FUNCDOORTRIG);
	Ent (ad_trigger).set (&qfields::ad_bsporigin, 1.0f);
	Ent (ad_trigger).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (ad_trigger).set (&qfields::solid, qk::SOLID_TRIGGER);
	Ent (ad_trigger).set (&qfields::owner, self);
	Ent (ad_trigger).set (&qfields::touch, game::Fn (fnum::ad_func_door_trigger_touch));
	glm::vec3 ad_t1 = ad_fmins;
	glm::vec3 ad_t2 = ad_fmaxs;
	bi::setsize (Ent (ad_trigger), ad_t1 + self->ad_bbmins, ad_t2 + self->ad_bbmaxs);
	return Ent (ad_trigger);
}

// ad/ad_func_doors.qc:120
void ad_func_door_angletarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_angletarget);
	glm::vec3 v0;
	qc::ad_TargetMovedir (self, self, 1.0f);
	self.set (&qfields::dest2, self->oldorigin);
	if (self->height != 0.0f)
	{
		self.set (&qfields::dest2, self->dest2 - (self->size * 0.5f));
		self.set (&qfields::movedir, qbi::normalize (self->dest1 - self->dest2));
		v0 = self->pos1 + (self->movedir * self->height);
		self.set (&qfields::pos2, v0);
		return;
	}
	v0 = self->pos1 + (self->dest1 - self->dest2);
	self.set (&qfields::pos2, v0 + (self->size * 0.5f));
}

// ad/ad_func_doors.qc:147
void ad_func_door_final_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_final_setup);
	const Ent self = game::self ();
	if (QI (QCPP_SNE (self->ad_angletarget, qstr::empty)))
	{
		qc::ad_func_door_angletarget (self);
		if (self->ad_midstart > 0.0f)
		{
			bi::setorigin (G->self, self->pos2);
			self.set (&qfields::state, qk::STATE_TOP);
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (self->ad_estate_off);
	}
}

// ad/ad_func_doors.qc:167
void ad_func_door_link ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_link);
	int t0;
	game::self ().set (&qfields::think, game::Fn (fnum::ad_func_door_final_setup));
	int t7 = QCPP_ADDRESS (G->self, fld::nextthink, 520463);
	QCPP_STOREP (t7, QI (E (G->self)->ltime + 0.100000001f));
	if (E (G->self)->enemy)
	{
		return;
	}
	glm::vec3 ad_cmins = E (G->self)->mins;
	glm::vec3 ad_cmaxs = E (G->self)->maxs;
	float ad_loopcondition = 1.0f;
	int ad_master = G->self.ofs ();
	int ad_linkdoor = G->self.ofs ();
	while (frame.turn () && (ad_loopcondition != 0.0f))
	{
		game::self ().set (&qfields::owner, Ent (ad_master));
		if (E (G->self)->health != 0.0f)
		{
			t7 = QCPP_ADDRESS (ad_master, fld::health, 520481);
			QCPP_STOREP (t7, QI (E (G->self)->health));
		}
		if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
		{
			t7 = QCPP_ADDRESS (ad_master, fld::targetname, 520487);
			QCPP_STOREP (t7, E (G->self)->targetname);
		}
		if (QI (QCPP_SNE (E (G->self)->message, qstr::empty)))
		{
			t7 = QCPP_ADDRESS (ad_master, fld::message, 520493);
			QCPP_STOREP (t7, E (G->self)->message);
		}
		ad_linkdoor = bi::find (Ent (ad_linkdoor), fld::classname, E (G->self)->classname).ofs ();
		if (!ad_linkdoor)
		{
			// make the chain a loop
			game::self ().set (&qfields::enemy, Ent (ad_master));
			ad_loopcondition = 0.0f;
			G->self = E (G->self)->owner;
			t0 = QI (E (G->self)->health == 0.0f);
			if (t0)
			{
				t7 = QI (E (G->self)->items == 0.0f);
			}
			if (!(QF (t0) && QF (t7)))
				continue;
			if (QCPP_SEQ (E (G->self)->targetname, qstr::empty))
			{
				t7 = QCPP_ADDRESS (G->self, fld::spawnflags, 520517);
				QCPP_STOREP (t7, QI ((float)((int)E (G->self)->spawnflags | (int)qk::ad_DOOR_SPAWN_TRIGGER)));
			}
			if (!((float)((int)E (G->self)->spawnflags & (int)qk::ad_DOOR_SPAWN_TRIGGER) != 0.0f))
				continue;
			t0 = E (G->self)->owner.ofs ();
			I (OFS_RETURN) = qc::ad_func_door_spawn_field (game::self (), ad_cmins, ad_cmaxs).ofs ();
			t7 = QCPP_ADDRESS (t0, fld::ad_trigger_field, 520527);
			QCPP_STOREP (t7, I (OFS_RETURN));
			continue;
		}
		t0 = QI (qc::ad_EntitiesTouching (G->self, Ent (ad_linkdoor)) != 0.0f);
		if (!t0)
			continue;
		if (E (ad_linkdoor)->enemy)
		{
			if (QI ((float)((int)E (ad_linkdoor)->spawnflags & (int)qk::DOOR_DONT_LINK)))
				continue;
			game::dprint (qstr::really_bad_situation_must_fix_nl, qstr::nl);
			bi::eprint (E (ad_linkdoor)->enemy);
			bi::dprint (qstr::nl_nl);
			continue;
		}
		game::self ().set (&qfields::enemy, Ent (ad_linkdoor));
		G->self = Ent (ad_linkdoor);
		if (E (ad_linkdoor)->mins.x < ad_cmins.x)
		{
			ad_cmins.x = E (ad_linkdoor)->mins.x;
		}
		if (E (ad_linkdoor)->mins.y < ad_cmins.y)
		{
			ad_cmins.y = E (ad_linkdoor)->mins.y;
		}
		if (E (ad_linkdoor)->mins.z < ad_cmins.z)
		{
			ad_cmins.z = E (ad_linkdoor)->mins.z;
		}
		if (E (ad_linkdoor)->maxs.x > ad_cmaxs.x)
		{
			ad_cmaxs.x = E (ad_linkdoor)->maxs.x;
		}
		if (E (ad_linkdoor)->maxs.y > ad_cmaxs.y)
		{
			ad_cmaxs.y = E (ad_linkdoor)->maxs.y;
		}
		if (!(E (ad_linkdoor)->maxs.z > ad_cmaxs.z))
			continue;
		ad_cmaxs.z = E (ad_linkdoor)->maxs.z;
	}
}

// ad/ad_func_doors.qc:268
void ad_func_door_hit_bottom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_hit_bottom);
	if (self->ad_midstart != 0.0f)
	{
		self.set (&qfields::ad_midstart, 0.0f);
	}
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise1, self->volume, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_BOTTOM);
	// switch textures
	self.set (&qfields::frame, 1.0f - self->frame);
}

// ad/ad_func_doors.qc:281
void ad_func_door_go_down (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_go_down);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	if (self->max_health != 0.0f)
	{
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		self.set (&qfields::health, self->max_health);
	}
	self.set (&qfields::state, qk::STATE_DOWN);
	qc::sound (self, qk::CHAN_VOICE, self->noise2, self->volume, qk::ATTN_NORM);
	qc::ad_SUB_CalcMove (self, self->pos1, self->yaw_speed, game::Fn (fnum::ad_func_door_hit_bottom));
}

// ad/ad_func_doors.qc:299
void ad_func_door_hit_top (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_hit_top);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise1, self->volume, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_TOP);
	if ((float)((int)self->spawnflags & (int)qk::DOOR_TOGGLE) != 0.0f)
	{
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::ad_func_door_go_down));
	self.set (&qfields::nextthink, self->ltime + self->wait);
}

// ad/ad_func_doors.qc:313
void ad_func_door_go_up ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_go_up);
	const Ent self = game::self ();
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	// already going up
	if (self->state == qk::STATE_UP)
	{
		return;
	}
	// reset top wait time
	if (self->state == qk::STATE_TOP)
	{
		self.set (&qfields::nextthink, self->ltime + self->wait);
		return;
	}
	if (QI (QCPP_SNE (self->ad_angletarget, qstr::empty)))
	{
		qc::ad_func_door_angletarget (self);
	}
	qc::sound (G->self, qk::CHAN_VOICE, self->noise2, self->volume, qk::ATTN_NORM);
	self.set (&qfields::state, qk::STATE_UP);
	qc::ad_SUB_CalcMove (self, self->pos2, self->speed, game::Fn (fnum::ad_func_door_hit_top));
	qc::ad_SUB_UseTargets ();
	// switch textures
	self.set (&qfields::frame, 1.0f - self->frame);
}

// ad/ad_func_doors.qc:336
void ad_func_door_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_fire);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	int ad_oself, ad_starte;
	if (E (G->self)->ad_estate == qk::ad_ESTATE_BLOCK)
	{
		return;
	}
	if (E (G->self)->owner != G->self)
	{
		bi::dprint (qstr::self_owner_self_nl);
	}
	ad_starte = G->self.ofs ();
	ad_oself = G->self.ofs ();
	if (E (G->self)->ad_midstart > 0.0f)
	{
		do
		{
			frame.loop ();
			if (E (G->self)->state != qk::STATE_DOWN)
			{
				qc::ad_func_door_go_down (game::self ());
			}
			G->self = E (G->self)->enemy;
			if (G->self == G->world)
			{
				G->self = Ent (ad_starte);
			}
		} while (G->self.ofs () != ad_starte);
		G->self = Ent (ad_oself);
		return;
	}
	if (E (G->other)->ad_classtype == qk::ad_CT_TRIGDOORSTATE)
	{
		if (E (G->other)->state == 0.0f)
		{
			t0 = E (G->self)->state == qk::STATE_DOWN;
			if (!QI (t0))
			{
				t1 = E (G->self)->state == qk::STATE_BOTTOM;
			}
			if (!(t0 || t1))
				goto s520738;
			return;
		}
		t0 = E (G->self)->state == qk::STATE_UP;
		if (!QI (t0))
		{
			t1 = E (G->self)->state == qk::STATE_TOP;
		}
		if (t0 || t1)
		{
			return;
		}
	}
s520738:
	if (E (G->self)->items != 0.0f)
	{
		qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise4.bits ())), E (G->self)->volume, qk::ATTN_NORM);
	}
	// no more message
	game::self ().set (&qfields::message, G->ad_string_null);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::DOOR_TOGGLE) != 0.0f)
	{
		t0 = E (G->self)->state == qk::STATE_UP;
		if (!QI (t0))
		{
			t1 = E (G->self)->state == qk::STATE_TOP;
		}
		if (t0 || t1)
		{
			// Reset
			ad_starte = G->self.ofs ();
			do
			{
				frame.loop ();
				qc::ad_func_door_go_down (game::self ());
				G->self = E (G->self)->enemy;
				if (G->self == G->world)
				{
					G->self = Ent (ad_starte);
				}
			} while (G->self.ofs () != ad_starte);
			G->self = Ent (ad_oself);
			return;
		}
		// Reset
	}
	ad_starte = G->self.ofs ();
	do
	{
		frame.loop ();
		qc::ad_func_door_go_up ();
		G->self = E (G->self)->enemy;
		if (G->self == G->world)
		{
			G->self = Ent (ad_starte);
		}
	} while (G->self.ofs () != ad_starte);
	G->self = Ent (ad_oself);
}

// ad/ad_func_doors.qc:404
void ad_func_door_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_use);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_on);
		return;
	}
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::message, G->ad_string_null);
	Ent (E (G->self)->owner).set (&qfields::message, G->ad_string_null);
	Ent (E (G->self)->enemy).set (&qfields::message, G->ad_string_null);
	const SelfScope selfScope (E (G->self)->owner);
	qc::ad_func_door_fire ();
}

// ad/ad_func_doors.qc:426
void ad_func_door_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_killed);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	const SelfScope selfScope (E (G->self)->owner);
	game::self ().set (&qfields::health, E (G->self)->max_health);
	// wil be reset upon return
	game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
	qc::ad_func_door_use ();
}

// ad/ad_func_doors.qc:442
void ad_func_door_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_touch);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (E (E (G->self)->owner)->ad_attack_finished > G->time)
	{
		return;
	}
	Ent (E (G->self)->owner).set (&qfields::ad_attack_finished, G->time + 2.0f);
	if (E (G->self)->items == 0.0f)
	{
		if (!QI (QCPP_SNE (E (E (G->self)->owner)->message, qstr::empty)))
		{
			return;
		}
		qc::ad_centerprint (G->other, game::Str (QI (E (E (G->self)->owner)->message.bits ())));
		qc::sound (G->other, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise.bits ())), E (G->self)->volume, qk::ATTN_NORM);
		return;
	}
	if (E (G->self)->ad_moditems > 0.0f)
	{
		if (((float)((int)E (G->self)->ad_moditems & (int)E (G->other)->ad_moditems)) != E (G->self)->ad_moditems)
		{
			qc::ad_centerprint (G->other, game::Str (QI (E (G->self)->ad_message2.bits ())));
			if (E (G->self)->ad_locksounds > 0.0f)
			{
				qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise.bits ())), E (G->self)->volume, qk::ATTN_NORM);
				return;
			}
			qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise3.bits ())), E (G->self)->volume, qk::ATTN_NORM);
			return;
		}
		if (E (G->self)->ad_persistentkey == 1.0f)
		{
			qc::sprint (G->other, qstr::you_keep_the_key_after_use);
		}
		else
		{
			G->other.set (&qfields::ad_moditems, E (G->other)->ad_moditems - E (G->self)->ad_moditems);
			qc::sprint (G->other, qstr::you_used_the);
			float t0 = (float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_CKEY1);
			float t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = QCPP_SNE (E (G->other)->ad_ckeyname1, qstr::empty);
			}
			if (t0 && t1)
			{
				qc::sprint (G->other, game::Str (QI (E (G->other)->ad_ckeyname1.bits ())));
			}
			else
			{
				t0 = (float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_CKEY2);
				t1 = t0 != 0.0f;
				if (QI (t1))
				{
					t1 = QCPP_SNE (E (G->other)->ad_ckeyname2, qstr::empty);
				}
				if (t0 && t1)
				{
					qc::sprint (G->other, game::Str (QI (E (G->other)->ad_ckeyname2.bits ())));
				}
				else
				{
					t0 = (float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_CKEY3);
					t1 = t0 != 0.0f;
					if (QI (t1))
					{
						t1 = QCPP_SNE (E (G->other)->ad_ckeyname3, qstr::empty);
					}
					if (t0 && t1)
					{
						qc::sprint (G->other, game::Str (QI (E (G->other)->ad_ckeyname3.bits ())));
					}
					else
					{
						t0 = (float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_CKEY4);
						t1 = t0 != 0.0f;
						if (QI (t1))
						{
							t1 = QCPP_SNE (E (G->other)->ad_ckeyname4, qstr::empty);
						}
						if (t0 && t1)
						{
							qc::sprint (G->other, game::Str (QI (E (G->other)->ad_ckeyname4.bits ())));
						}
					}
				}
			}
			qc::sprint (G->other, qstr::nl_2);
		}
	}
	else
	{
		if (((float)((int)E (G->self)->items & (int)E (G->other)->items)) != E (G->self)->items)
		{
			if (E (E (G->self)->owner)->items == qk::IT_KEY1)
			{
				if (QI (QCPP_SNE (E (G->self)->ad_message2, qstr::empty)))
				{
					qc::ad_centerprint (G->other, game::Str (QI (E (G->self)->ad_message2.bits ())));
				}
				else if (E (G->self)->worldtype == 1.0f)
				{
					qc::ad_centerprint (G->other, qstr::you_need_the_silver_runekey);
				}
				else if (E (G->self)->worldtype == 2.0f)
				{
					qc::ad_centerprint (G->other, qstr::you_need_the_silver_keycard);
				}
				else
				{
					qc::ad_centerprint (G->other, qstr::you_need_the_silver_key);
				}
			}
			else if (QI (QCPP_SNE (E (G->self)->ad_message2, qstr::empty)))
			{
				qc::ad_centerprint (G->other, game::Str (QI (E (G->self)->ad_message2.bits ())));
			}
			else if (E (G->self)->worldtype == 1.0f)
			{
				qc::ad_centerprint (G->other, qstr::you_need_the_gold_runekey);
			}
			else if (E (G->self)->worldtype == 2.0f)
			{
				qc::ad_centerprint (G->other, qstr::you_need_the_gold_keycard);
			}
			else
			{
				qc::ad_centerprint (G->other, qstr::you_need_the_gold_key);
			}
			if (E (G->self)->ad_locksounds > 0.0f)
			{
				qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise.bits ())), E (G->self)->volume, qk::ATTN_NORM);
				return;
			}
			qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise3.bits ())), E (G->self)->volume, qk::ATTN_NORM);
			return;
		}
		if (E (G->self)->ad_persistentkey == 1.0f)
		{
			qc::sprint (G->other, qstr::you_keep_the_key_after_use);
		}
		else
		{
			qc::sprint (G->other, qstr::you_used_the);
			if ((float)((int)E (G->other)->items & (int)qk::IT_KEY1) != 0.0f)
			{
				qc::sprint (G->other, qstr::silver_key_nl);
			}
			else
			{
				qc::sprint (G->other, qstr::gold_key_nl);
			}
			G->other.set (&qfields::items, E (G->other)->items - E (G->self)->items);
		}
	}
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	if (E (G->self)->enemy)
	{
		Ent (E (G->self)->enemy).set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	}
	qc::ad_func_door_use ();
}

// ad/ad_func_doors.qc:538
void ad_func_door_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_on);
	if (self->ad_estate == qk::ad_ESTATE_ON)
	{
		return;
	}
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::solid, qk::SOLID_BSP);
	bi::setmodel (self, self->mdl);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// Reset to default
	QSETF (self, fld::frame, 521084, self->ad_frame_override);
	if (self->items == 0.0f && self->wait != -1.0f)
	{
		bi::setorigin (self, self->pos1);
		self.set (&qfields::state, qk::STATE_BOTTOM);
		self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
	}
	if (self->max_health > 0.0f)
	{
		self.set (&qfields::health, self->max_health);
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
}

// ad/ad_func_doors.qc:567
void ad_func_door_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_off);
	if (self->ad_estate == qk::ad_ESTATE_OFF)
	{
		return;
	}
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, qstr::empty);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
	qc::sound (self, qk::CHAN_VOICE, game::Str (G->ad_SOUND_EMPTY), self->volume, qk::ATTN_NORM);
	if (self->items == 0.0f && self->wait != -1.0f)
	{
		bi::setorigin (self, self->pos2);
		self.set (&qfields::state, qk::STATE_BOTTOM);
	}
}

// ad/ad_func_doors.qc:591
void ad_func_door_disable (Ent self)
{
	const FnFrame frame (fnum::ad_func_door_disable);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	// Turn off alt textures
	self.set (&qfields::frame, 1.0f - self->ad_frame_override);
}

// ad/ad_func_doors.qc:599
void ad_func_door_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_reset);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		return;
	}
	if (E (G->self)->items > 0.0f)
	{
		game::self ().set (&qfields::touch, game::Fn (fnum::ad_func_door_touch));
		if (E (G->self)->enemy)
		{
			Ent (E (G->self)->enemy).set (&qfields::touch, game::Fn (fnum::ad_func_door_touch));
		}
	}
	bi::setorigin (G->self, E (G->self)->pos1);
	game::self ().set (&qfields::state, qk::STATE_BOTTOM);
	game::self ().set (&qfields::ad_attack_finished, 0.0f);
	// Reset Alt textures
	game::self ().set (&qfields::frame, E (G->self)->ad_frame_override);
	if (E (G->self)->ad_midstart != 0.0f)
	{
		game::self ().set (&qfields::ad_midstart, 0.0f);
	}
	game::self ().set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	QCALLD (E (G->self)->ad_estate_on);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
}

// ad/ad_func_doors.qc:626
void ad_func_door_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_blocked);
	qc::VR_AD_ShaftBlocked (G->other);
	if (E (G->self)->ad_midstart != 0.0f)
	{
		game::self ().set (&qfields::ad_midstart, 0.0f);
	}
	qc::ad_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, qk::ad_DAMARMOR);
	if (E (G->self)->wait != -1.0f)
	{
		if (E (G->self)->state == qk::STATE_DOWN)
		{
			qc::ad_func_door_go_up ();
			return;
		}
		qc::ad_func_door_go_down (game::self ());
	}
}

// ad/ad_func_doors.qc:642
void ad_func_door ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door);
	const Ent self = game::self ();
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (self) != 0.0f)
	{
		return;
	}
	if (QCPP_SEQ (self->noise1, qstr::empty))
	{
		self.set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
	}
	if (QCPP_SEQ (self->noise2, qstr::empty))
	{
		self.set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
	}
	switch (qcpp_case (self->sounds))
	{
		case 1:
			self.set (&qfields::noise1, qstr::doors_drclos4_wav);
			self.set (&qfields::noise2, qstr::doors_doormv1_wav);
			break;
		case 2:
			self.set (&qfields::noise1, qstr::doors_hydro2_wav);
			self.set (&qfields::noise2, qstr::doors_hydro1_wav);
			break;
		case 3:
			self.set (&qfields::noise1, qstr::doors_stndr2_wav);
			self.set (&qfields::noise2, qstr::doors_stndr1_wav);
			break;
		case 4:
			self.set (&qfields::noise1, qstr::doors_ddoor2_wav);
			self.set (&qfields::noise2, qstr::doors_ddoor1_wav);
			break;
		case 11:
			self.set (&qfields::noise1, qstr::plats_plat2_wav);
			self.set (&qfields::noise2, qstr::plats_plat1_wav);
			break;
		case 12:
			self.set (&qfields::noise1, qstr::plats_medplat2_wav);
			self.set (&qfields::noise2, qstr::plats_medplat1_wav);
			break;
	}
	if (!QI (self->worldtype))
	{
		self.set (&qfields::worldtype, E (G->world)->worldtype);
	}
	if (QCPP_SEQ (self->noise3, qstr::empty))
	{
		if (self->worldtype == 1.0f)
		{
			self.set (&qfields::noise3, qstr::doors_runetry_wav);
		}
		else if (self->worldtype == 2.0f)
		{
			self.set (&qfields::noise3, qstr::doors_basetry_wav);
		}
		else
		{
			self.set (&qfields::noise3, qstr::doors_medtry_wav);
		}
	}
	if (QCPP_SEQ (self->noise4, qstr::empty))
	{
		if (self->worldtype == 1.0f)
		{
			self.set (&qfields::noise4, qstr::doors_runeuse_wav);
		}
		else if (self->worldtype == 2.0f)
		{
			self.set (&qfields::noise4, qstr::doors_baseuse_wav);
		}
		else
		{
			self.set (&qfields::noise4, qstr::doors_meduse_wav);
		}
	}
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_TALK));
	}
	switch (qcpp_case (self->ad_locksounds))
	{
		case 1:
			self.set (&qfields::noise, qstr::doors_rattle1_wav);
			break;
		case 2:
			self.set (&qfields::noise, qstr::doors_rattle2_wav);
			break;
		case 3:
			self.set (&qfields::noise, qstr::doors_rattle6_wav);
			break;
		case 13:
			self.set (&qfields::noise, qstr::misc_trigger1_wav);
			break;
		case 14:
			self.set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
			break;
		case 16:
			self.set (&qfields::noise, qstr::misc_secret3_wav);
			break;
		case 21:
			self.set (&qfields::noise, qstr::doors_rattle_tech1_wav);
			break;
		case 22:
			self.set (&qfields::noise, qstr::doors_rattle_tech2_wav);
			break;
		case 23:
			self.set (&qfields::noise, qstr::doors_rattle_tech3_wav);
			break;
		case 24:
			self.set (&qfields::noise, qstr::doors_rattle_tech4_wav);
			break;
	}
	bi::precache_sound (self->noise);
	bi::precache_sound (self->noise1);
	bi::precache_sound (self->noise2);
	bi::precache_sound (self->noise3);
	bi::precache_sound (self->noise4);
	qc::ad_trigger_bmodel_volume (self, 1.0f);
	self.set (&qfields::ad_classtype, qk::ad_CT_FUNCDOOR);
	self.set (&qfields::ad_classgroup, qk::ad_CG_FUNCMOVER);
	self.set (&qfields::ad_bsporigin, 1.0f);
	self.set (&qfields::mdl, self->model);
	qc::ad_SetMovedir (self);
	if (self->speed <= 0.0f)
	{
		self.set (&qfields::speed, 100.0f);
	}
	if (self->yaw_speed <= 0.0f)
	{
		self.set (&qfields::yaw_speed, self->speed);
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 3.0f);
	}
	if (!QI (self->lip))
	{
		self.set (&qfields::lip, 8.0f);
	}
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 2.0f);
	}
	self.set (&qfields::state, qk::STATE_BOTTOM);
	self.set (&qfields::ad_attack_finished, 0.0f);
	if (!QI (self->ad_frame_override))
	{
		self.set (&qfields::ad_frame_override, 0.0f);
	}
	QSETF (G->self, fld::frame, 521432, self->ad_frame_override);
	self.set (&qfields::ad_moditems, 0.0f);
	self.set (&qfields::items, 0.0f);
	if ((float)((int)self->spawnflags & (int)qk::DOOR_SILVER_KEY) != 0.0f)
	{
		self.set (&qfields::items, qk::IT_KEY1);
	}
	else if ((float)((int)self->spawnflags & (int)qk::DOOR_GOLD_KEY) != 0.0f)
	{
		self.set (&qfields::items, qk::IT_KEY2);
	}
	else if (self->ad_customkey > 0.0f)
	{
		// self.items = ad_IT_KEY1 | ad_IT_KEY2;
		self.set (&qfields::items, 393216.0f);
		if (QCPP_SEQ (self->ad_message2, qstr::empty))
		{
			self.set (&qfields::ad_message2, qstr::you_need_the_custom_key);
		}
		switch (qcpp_case (self->ad_customkey))
		{
			case 1:
				self.set (&qfields::ad_moditems, qk::ad_IT_CKEY1);
				break;
			case 2:
				self.set (&qfields::ad_moditems, qk::ad_IT_CKEY2);
				break;
			case 3:
				self.set (&qfields::ad_moditems, qk::ad_IT_CKEY3);
				break;
			case 4:
				self.set (&qfields::ad_moditems, qk::ad_IT_CKEY4);
				break;
			default:
				bi::dprint (qstr::custom_key_value_not_supported_nl);
				self.set (&qfields::items, 0.0f);
				self.set (&qfields::ad_moditems, 0.0f);
				break;
		}
	}
	if (self->items > 0.0f)
	{
		// Work once
		self.set (&qfields::wait, -1.0f);
		// no shoot/damage
		self.set (&qfields::health, 0.0f);
	}
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setmodel (G->self, self->mdl);
	bi::setorigin (G->self, self->origin);
	bi::setsize (G->self, self->mins, self->maxs);
	self.set (&qfields::pos1, self->origin);
	self.set (&qfields::oldorigin, qc::ad_bmodel_origin (G->self));
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		qc::ad_entity_hide (G->self);
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		qc::ad_entity_hide (G->self);
		return;
	}
	if ((self->items > 0.0f) || QCPP_SNE (self->message, qstr::empty))
	{
		self.set (&qfields::touch, game::Fn (fnum::ad_func_door_touch));
	}
	self.set (&qfields::blocked, game::Fn (fnum::ad_func_door_blocked));
	if (qc::ad_CheckZeroVector (self->ad_bbmins) != 0.0f)
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-60.0f, -60.0f, -8.0f));
	}
	if (qc::ad_CheckZeroVector (self->ad_bbmaxs) != 0.0f)
	{
		self.set (&qfields::ad_bbmaxs, glm::vec3 (60.0f, 60.0f, 8.0f));
	}
	if (QCPP_SNE (self->ad_angletarget, qstr::empty) && (float)((int)self->spawnflags & (int)qk::DOOR_START_OPEN))
	{
		bi::dprint (qstr::angletarget_start_open_not_supported_nl);
		qc::ad_spawn_marker (self->oldorigin, qk::ad_SPNMARK_YELLOW);
		bi::remove (G->self);
		return;
	}
	if (self->height > 0.0f)
	{
		self.set (&qfields::pos2, self->pos1 + (self->movedir * self->height));
	}
	else
	{
		self.set (&qfields::pos2,
		          self->pos1 + (self->movedir * (qbi::fabs (qdot (self->movedir, self->size)) - self->lip)));
	}
	if ((float)((int)self->spawnflags & (int)qk::DOOR_START_OPEN) != 0.0f)
	{
		bi::setorigin (G->self, self->pos2);
		self.set (&qfields::pos2, self->pos1);
		self.set (&qfields::pos1, self->origin);
	}
	if (self->health != 0.0f)
	{
		QSETF (G->self, fld::max_health, 521610, self->health);
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		self.set (&qfields::ad_th_die, game::Fn (fnum::ad_func_door_killed));
	}
	if (self->ad_midstart > 0.0f)
	{
		if (QCPP_SEQ (self->targetname, qstr::empty))
		{
			bi::dprint (qstr::targetname_required_for_midstart_nl);
			qc::ad_spawn_marker (self->oldorigin, qk::ad_SPNMARK_YELLOW);
			bi::remove (G->self);
			return;
		}
		if (QCPP_SEQ (self->ad_angletarget, qstr::empty))
		{
			bi::setorigin (G->self, self->pos2);
			self.set (&qfields::state, qk::STATE_TOP);
		}
	}
	self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	self.set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_door_on));
	self.set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_door_off));
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_func_door_use));
	self.set (&qfields::ad_estate_disable, game::Fn (fnum::ad_func_door_disable));
	self.set (&qfields::ad_estate_reset, game::Fn (fnum::ad_func_door_reset));
	if (QCPP_SNE (self->targetname, qstr::empty) && (self->ad_estate > 0.0f))
	{
		if (self->ad_estate == qk::ad_ESTATE_OFF)
		{
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_ENT_STARTOFF));
		}
	}
	else
	{
		self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	}
	if (self->ad_switchshadstyle > 0.0f)
	{
		game::dprint (qstr::nl_door_light_style, self->ad_switchshadstyle, qstr::nl_nl_2);
		bi::lightstyle (self->ad_switchshadstyle, qstr::a);
	}
	if ((float)((int)self->spawnflags & (int)qk::DOOR_DONT_LINK) != 0.0f)
	{
		self.set (&qfields::enemy, G->self);
		self.set (&qfields::owner, G->self);
		if (QI (QCPP_SNE (self->ad_angletarget, qstr::empty)))
		{
			self.set (&qfields::think, game::Fn (fnum::ad_func_door_final_setup));
			self.set (&qfields::nextthink, self->ltime + 0.100000001f);
			return;
		}
		qc::ad_func_door_final_setup ();
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::ad_func_door_link));
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
}

// ad/ad_func_doors.qc:909
void ad_trigger_doorstate_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_doorstate_use);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	qc::ad_trigger_strs (self->target, G->self);
	if (self->wait < 0.0f)
	{
		self.set (&qfields::ad_attack_finished, qk::ad_LARGE_TIMER);
	}
}

// ad/ad_func_doors.qc:922
void ad_trigger_doorstate_delay (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_doorstate_delay);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - qk::ad_ENT_STARTOFF);
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_counter_use));
}

// ad/ad_func_doors.qc:935
void ad_trigger_doorstate_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_doorstate_setup);
	self.set (&qfields::lefty, 0.0f);
	self.set (&qfields::enemy, bi::find (G->world, fld::targetname, self->target));
	while (frame.turn () && self->enemy)
	{
		if (E (self->enemy)->ad_classtype == qk::ad_CT_FUNCDOOR)
		{
			if ((float)((int)E (self->enemy)->spawnflags & (int)qk::DOOR_TOGGLE) != 0.0f)
			{
				self.set (&qfields::lefty, 1.0f);
			}
			else
			{
				game::dprint (qstr::dot_dot_dot_dot_dot_dot, E (self->enemy)->targetname, qstr::missing_toggle_spawnflag_nl);
			}
		}
		else
		{
			game::dprint (qstr::target, self->target, qstr::rp_space_lp, E (self->enemy)->classname, qstr::wrong_nl);
			self.set (&qfields::lefty, 0.0f);
		}
		self.set (&qfields::enemy, bi::find (self->enemy, fld::targetname, self->target));
	}
	if (self->lefty == 0.0f)
	{
		qc::ad_spawn_marker (self->oldorigin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_doorstate_delay));
		return;
	}
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_doorstate_use));
}

// ad/ad_func_doors.qc:981
void ad_trigger_doorstate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_doorstate);
	self.set (&qfields::ad_classtype, qk::ad_CT_TRIGDOORSTATE);
	if ((self->state < 0.0f) || (self->state > 1.0f))
	{
		self.set (&qfields::state, 0.0f);
	}
	self.set (&qfields::sounds, 0.0f);
	self.set (&qfields::delay, 0.0f);
	self.set (&qfields::noise, qstr::empty);
	self.set (&qfields::message, qstr::empty);
	self.set (&qfields::ad_nodebuginfo, 1.0f);
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		bi::dprint (qstr::missing_target_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		bi::remove (self);
		return;
	}
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::ad_trigger_doorstate_setup));
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
