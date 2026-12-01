// ad_func_doors.cpp -- the game code of QuakeC's ad/ad_func_doors.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
	// if (ad_e1.mins_x > ad_e2.maxs_x) return ad_FALSE;
	if (E (ad_e1)->mins.x > E (ad_e2)->maxs.x)
	{
		return 0.0f;
	}
	// if (ad_e1.mins_y > ad_e2.maxs_y) return ad_FALSE;
	if (E (ad_e1)->mins.y > E (ad_e2)->maxs.y)
	{
		return 0.0f;
	}
	// if (ad_e1.mins_z > ad_e2.maxs_z) return ad_FALSE;
	if (E (ad_e1)->mins.z > E (ad_e2)->maxs.z)
	{
		return 0.0f;
	}
	// if (ad_e1.maxs_x < ad_e2.mins_x) return ad_FALSE;
	if (E (ad_e1)->maxs.x < E (ad_e2)->mins.x)
	{
		return 0.0f;
	}
	// if (ad_e1.maxs_y < ad_e2.mins_y) return ad_FALSE;
	if (E (ad_e1)->maxs.y < E (ad_e2)->mins.y)
	{
		return 0.0f;
	}
	// if (ad_e1.maxs_z < ad_e2.mins_z) return ad_FALSE;
	if (E (ad_e1)->maxs.z < E (ad_e2)->mins.z)
	{
		return 0.0f;
	}
	// return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_func_doors.qc:78
void ad_func_door_trigger_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_trigger_touch);
	// if (self.owner.ad_estate == ad_ESTATE_BLOCK) return;
	if (E (E (G->self)->owner)->ad_estate == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return;
	}
	// if (self.owner.spawnflags & ad_ENT_STARTOFF) return;
	if ((float)((int)E (E (G->self)->owner)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		return;
	}
	// if (other.health < 1) return;
	if (E (G->other)->health < 1.0f)
	{
		return;
	}
	// if (other.ad_classtype == ad_CT_FUNCBREAK) return;
	if (E (G->other)->ad_classtype == G->ad_CT_FUNCBREAK)
	{
		return;
	}
	// if (other.flags & ad_FL_ITEM) return;
	if ((float)((int)E (G->other)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
	{
		return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// self.ad_attack_finished = time + 1;
	game::self ().set (&qfields::ad_attack_finished, G->time + 1.0f);
	// ad_activator = other;
	G->ad_activator = G->other;
	// self = self.owner;
	G->self = E (G->self)->owner;
	// self.ad_estate_use(); // func_door_use
	QCALLD (E (G->self)->ad_estate_use);
	// };
}

// ad/ad_func_doors.qc:96
Ent ad_func_door_spawn_field (Ent self, glm::vec3 ad_fmins, glm::vec3 ad_fmaxs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_spawn_field);
	int ad_trigger;
	glm::vec3 ad_t1, ad_t2;
	// ad_trigger = spawn();
	ad_trigger = bi::spawn ().ofs ();
	// ad_trigger.ad_classtype = ad_CT_FUNCDOORTRIG;
	Ent (ad_trigger).set (&qfields::ad_classtype, G->ad_CT_FUNCDOORTRIG);
	// ad_trigger.ad_bsporigin = ad_TRUE;
	Ent (ad_trigger).set (&qfields::ad_bsporigin, G->TRUE_);
	// ad_trigger.movetype = ad_MOVETYPE_NONE;
	Ent (ad_trigger).set (&qfields::movetype, 0.0f);
	// ad_trigger.solid = ad_SOLID_TRIGGER;
	Ent (ad_trigger).set (&qfields::solid, G->TRUE_);
	// ad_trigger.owner = self;
	Ent (ad_trigger).set (&qfields::owner, self);
	// ad_trigger.touch = ad_func_door_trigger_touch;
	Ent (ad_trigger).set (&qfields::touch, G->ad_func_door_trigger_touch);
	// ad_t1 = ad_fmins;
	ad_t1 = ad_fmins;
	// ad_t2 = ad_fmaxs;
	ad_t2 = ad_fmaxs;
	// setsize (ad_trigger, ad_t1 + self.ad_bbmins, ad_t2 + self.ad_bbmaxs);
	bi::setsize (Ent (ad_trigger), ad_t1 + self->ad_bbmins, ad_t2 + self->ad_bbmaxs);
	// return (ad_trigger);
	return Ent (ad_trigger);
}

// ad/ad_func_doors.qc:120
void ad_func_door_angletarget (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_angletarget);
	glm::vec3 v0;
	// ad_TargetMovedir(self, ad_TRUE);
	qc::ad_TargetMovedir (self, self, G->TRUE_);
	// self.dest2 = self.oldorigin;
	self.set (&qfields::dest2, self->oldorigin);
	// if (self.height) {
	if (self->height != 0.0f)
	{
		// self.dest2 = self.dest2 - (self.size*0.5);
		self.set (&qfields::dest2, self->dest2 - (self->size * 0.5f));
		// self.movedir = normalize(self.dest1 - self.dest2);
		self.set (&qfields::movedir, qbi::normalize (self->dest1 - self->dest2));
		// self.pos2 = self.pos1 + (self.movedir * self.height);
		v0 = self->pos1 + (self->movedir * self->height);
		self.set (&qfields::pos2, v0);
		// };
		return;
	}
	// self.pos2 = self.pos1 + (self.dest1 - self.dest2) + (self.size*0.5);
	v0 = self->pos1 + (self->dest1 - self->dest2);
	self.set (&qfields::pos2, v0 + (self->size * 0.5f));
	// };
}

// ad/ad_func_doors.qc:147
void ad_func_door_final_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_final_setup);
	const Ent self = game::self ();
	// if (self.ad_angletarget != "") {
	if (QI (QCPP_SNE (self->ad_angletarget, qstr::empty)))
	{
		// ad_func_door_angletarget();
		qc::ad_func_door_angletarget (self);
		// if (self.ad_midstart > 0) {
		if (self->ad_midstart > 0.0f)
		{
			// setorigin (self, self.pos2);
			bi::setorigin (G->self, self->pos2);
			// self.state = ad_STATE_TOP;
			self.set (&qfields::state, 0.0f);
		}
		// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	}
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD (self->ad_estate_off);
	}
	// };
}

// ad/ad_func_doors.qc:167
void ad_func_door_link ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_link);
	float ad_loopcondition;
	int ad_linkdoor, ad_master, t0, t7;
	glm::vec3 ad_cmins, ad_cmaxs;
	// self.think = ad_func_door_final_setup;
	game::self ().set (&qfields::think, G->ad_func_door_final_setup);
	// self.nextthink = self.ltime + 0.1;
	t7 = QCPP_ADDRESS (G->self, fld::nextthink, 520463);
	QCPP_STOREP (t7, QI (E (G->self)->ltime + 0.100000001f));
	// if (self.enemy) return;
	if (E (G->self)->enemy)
	{
		return;
	}
	// ad_cmins = self.mins; ad_cmaxs = self.maxs;
	ad_cmins = E (G->self)->mins;
	ad_cmaxs = E (G->self)->maxs;
	// ad_loopcondition = ad_TRUE;
	ad_loopcondition = G->TRUE_;
	// ad_master = self;
	ad_master = G->self.ofs ();
	// ad_linkdoor = self;
	ad_linkdoor = G->self.ofs ();
	// while (ad_loopcondition)
	for (;;)
	{
		frame.loop ();
		if (!(ad_loopcondition != 0.0f))
			break;
		// self.owner = ad_master;
		game::self ().set (&qfields::owner, Ent (ad_master));
		// if (self.health) ad_master.health = self.health;
		if (E (G->self)->health != 0.0f)
		{
			t7 = QCPP_ADDRESS (ad_master, fld::health, 520481);
			QCPP_STOREP (t7, QI (E (G->self)->health));
		}
		// if (self.targetname != "") ad_master.targetname = self.targetname;
		if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
		{
			t7 = QCPP_ADDRESS (ad_master, fld::targetname, 520487);
			QCPP_STOREP (t7, E (G->self)->targetname);
		}
		// if (self.message != "") ad_master.message = self.message;
		if (QI (QCPP_SNE (E (G->self)->message, qstr::empty)))
		{
			t7 = QCPP_ADDRESS (ad_master, fld::message, 520493);
			QCPP_STOREP (t7, E (G->self)->message);
		}
		// ad_linkdoor = find (ad_linkdoor, classname, self.classname);
		ad_linkdoor = bi::find (Ent (ad_linkdoor), fld::classname, E (G->self)->classname).ofs ();
		// if (!ad_linkdoor) {
		if (!ad_linkdoor)
		{
			// self.enemy = ad_master; // make the chain a loop
			game::self ().set (&qfields::enemy, Ent (ad_master));
			// ad_loopcondition = ad_FALSE;
			ad_loopcondition = G->cVR_OffHand;
			// self = self.owner;
			G->self = E (G->self)->owner;
			// if (self.health == 0 && self.items == 0) {
			t0 = QI (E (G->self)->health == 0.0f);
			if (t0)
			{
				t7 = QI (E (G->self)->items == 0.0f);
			}
			if (!(QF (t0) && QF (t7)))
				continue;
			// if (self.targetname == "")
			if (QCPP_SEQ (E (G->self)->targetname, qstr::empty))
			{
				// self.spawnflags = self.spawnflags | ad_DOOR_SPAWN_TRIGGER;
				t7 = QCPP_ADDRESS (G->self, fld::spawnflags, 520517);
				QCPP_STOREP (t7, QI ((float)((int)E (G->self)->spawnflags | (int)G->VR_ATT_DAGGER_)));
			}
			// if (self.spawnflags & ad_DOOR_SPAWN_TRIGGER)
			if (!((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f))
				continue;
			// self.owner.ad_trigger_field = ad_func_door_spawn_field(ad_cmins, ad_cmaxs);
			t0 = E (G->self)->owner.ofs ();
			I (OFS_RETURN) = qc::ad_func_door_spawn_field (game::self (), ad_cmins, ad_cmaxs).ofs ();
			t7 = QCPP_ADDRESS (t0, fld::ad_trigger_field, 520527);
			QCPP_STOREP (t7, I (OFS_RETURN));
			// else {
			continue;
		}
		// if (ad_EntitiesTouching(self,ad_linkdoor)) {
		t0 = QI (qc::ad_EntitiesTouching (G->self, Ent (ad_linkdoor)) != 0.0f);
		if (!t0)
			continue;
		// if (ad_linkdoor.enemy) {
		if (E (ad_linkdoor)->enemy)
		{
			// if ( !(ad_linkdoor.spawnflags & ad_DOOR_DONT_LINK)) {
			if (QI ((float)((int)E (ad_linkdoor)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)))
				continue;
			// dprint("\b[CROSSLINK]\b really bad situation, must fix!\n");
			// dprint("-----------------------------------------------\n");
			game::dprint (qstr::really_bad_situation_must_fix_nl, qstr::nl);
			// eprint(ad_linkdoor.enemy);
			bi::eprint (E (ad_linkdoor)->enemy);
			// dprint("-----------------------------------------------\n\n");
			bi::dprint (qstr::nl_nl);
			// else {
			continue;
		}
		// self.enemy = ad_linkdoor;
		game::self ().set (&qfields::enemy, Ent (ad_linkdoor));
		// self = ad_linkdoor;
		G->self = Ent (ad_linkdoor);
		// if (ad_linkdoor.mins_x < ad_cmins_x) ad_cmins_x = ad_linkdoor.mins_x;
		if (E (ad_linkdoor)->mins.x < ad_cmins.x)
		{
			ad_cmins.x = E (ad_linkdoor)->mins.x;
		}
		// if (ad_linkdoor.mins_y < ad_cmins_y) ad_cmins_y = ad_linkdoor.mins_y;
		if (E (ad_linkdoor)->mins.y < ad_cmins.y)
		{
			ad_cmins.y = E (ad_linkdoor)->mins.y;
		}
		// if (ad_linkdoor.mins_z < ad_cmins_z) ad_cmins_z = ad_linkdoor.mins_z;
		if (E (ad_linkdoor)->mins.z < ad_cmins.z)
		{
			ad_cmins.z = E (ad_linkdoor)->mins.z;
		}
		// if (ad_linkdoor.maxs_x > ad_cmaxs_x) ad_cmaxs_x = ad_linkdoor.maxs_x;
		if (E (ad_linkdoor)->maxs.x > ad_cmaxs.x)
		{
			ad_cmaxs.x = E (ad_linkdoor)->maxs.x;
		}
		// if (ad_linkdoor.maxs_y > ad_cmaxs_y) ad_cmaxs_y = ad_linkdoor.maxs_y;
		if (E (ad_linkdoor)->maxs.y > ad_cmaxs.y)
		{
			ad_cmaxs.y = E (ad_linkdoor)->maxs.y;
		}
		// if (ad_linkdoor.maxs_z > ad_cmaxs_z) ad_cmaxs_z = ad_linkdoor.maxs_z;
		if (!(E (ad_linkdoor)->maxs.z > ad_cmaxs.z))
			continue;
		ad_cmaxs.z = E (ad_linkdoor)->maxs.z;
	}
	// }
	// };
}

// ad/ad_func_doors.qc:268
void ad_func_door_hit_bottom (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_hit_bottom);
	// if (self.ad_midstart) self.ad_midstart = ad_FALSE;
	if (self->ad_midstart != 0.0f)
	{
		self.set (&qfields::ad_midstart, 0.0f);
	}
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise1, self->volume, G->TRUE_);
	// self.state = ad_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// self.frame = 1 - self.frame; //switch textures
	self.set (&qfields::frame, 1.0f - self->frame);
	// };
}

// ad/ad_func_doors.qc:281
void ad_func_door_go_down (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_go_down);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// if (self.max_health) {
	if (self->max_health != 0.0f)
	{
		// self.takedamage = ad_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// self.health = self.max_health;
		self.set (&qfields::health, self->max_health);
	}
	// self.state = ad_STATE_DOWN;
	self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// sound (self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise2, self->volume, G->TRUE_);
	// ad_SUB_CalcMove (self.pos1, self.yaw_speed, ad_func_door_hit_bottom);
	qc::ad_SUB_CalcMove (self, self->pos1, self->yaw_speed, G->ad_func_door_hit_bottom);
	// };
}

// ad/ad_func_doors.qc:299
void ad_func_door_hit_top (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_hit_top);
	float t0;
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise1, self->volume, G->TRUE_);
	// self.state = ad_STATE_TOP;
	self.set (&qfields::state, 0.0f);
	// if (self.spawnflags & ad_DOOR_TOGGLE) return;
	if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		return;
	}
	// self.think = ad_func_door_go_down;
	self.set (&qfields::think, G->ad_func_door_go_down);
	// self.nextthink = self.ltime + self.wait;
	t0 = self->ltime + self->wait;
	self.set (&qfields::nextthink, t0);
	// };
}

// ad/ad_func_doors.qc:313
void ad_func_door_go_up ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_go_up);
	const Ent self = game::self ();
	float t0;
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// if (self.state == ad_STATE_UP) return;  // already going up
	if (self->state == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// if (self.state == ad_STATE_TOP) {   // reset top wait time
	if (self->state == G->cVR_OffHand)
	{
		// self.nextthink = self.ltime + self.wait;
		t0 = self->ltime + self->wait;
		self.set (&qfields::nextthink, t0);
		// return;
		return;
	}
	// if (self.ad_angletarget != "") ad_func_door_angletarget();
	if (QI (QCPP_SNE (self->ad_angletarget, qstr::empty)))
	{
		qc::ad_func_door_angletarget (self);
	}
	// sound (self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise2, self->volume, G->TRUE_);
	// self.state = ad_STATE_UP;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// ad_SUB_CalcMove (self.pos2, self.speed, ad_func_door_hit_top);
	qc::ad_SUB_CalcMove (self, self->pos2, self->speed, G->ad_func_door_hit_top);
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets ();
	// self.frame = 1 - self.frame; //switch textures
	self.set (&qfields::frame, 1.0f - self->frame);
	// };
}

// ad/ad_func_doors.qc:336
void ad_func_door_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_fire);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	int ad_oself, ad_starte;
	// if (self.ad_estate == ad_ESTATE_BLOCK) return;
	if (E (G->self)->ad_estate == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return;
	}
	// if (self.owner != self) dprint ("\b[door_fire]\b self.owner != self\n");
	if (E (G->self)->owner != G->self)
	{
		bi::dprint (qstr::self_owner_self_nl);
	}
	// ad_oself = ad_starte = self;
	ad_starte = G->self.ofs ();
	ad_oself = G->self.ofs ();
	// if (self.ad_midstart > 0) {
	if (E (G->self)->ad_midstart > 0.0f)
	{
		// if (self.state != ad_STATE_DOWN) ad_func_door_go_down ();
		do
		{
			frame.loop ();
			if (E (G->self)->state != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				qc::ad_func_door_go_down (game::self ());
			}
			// self = self.enemy;
			G->self = E (G->self)->enemy;
			// if (self == world) self = ad_starte;
			if (G->self == G->world)
			{
				G->self = Ent (ad_starte);
			}
			// } while ( self != ad_starte );
		} while (G->self.ofs () != ad_starte);
		// self = ad_oself;
		G->self = Ent (ad_oself);
		// return;
		return;
	}
	// if (other.ad_classtype == ad_CT_TRIGDOORSTATE) {
	if (E (G->other)->ad_classtype == G->ad_CT_TRIGDOORSTATE)
	{
		// if (other.state == 0) {
		if (E (G->other)->state == 0.0f)
		{
			// if (self.state == ad_STATE_DOWN || self.state == ad_STATE_BOTTOM) return;
			t0 = E (G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			if (!QI (t0))
			{
				t1 = E (G->self)->state == G->TRUE_;
			}
			if (!(t0 || t1))
				goto s520738;
			return;
		}
		// if (self.state == ad_STATE_UP || self.state == ad_STATE_TOP) return;
		t0 = E (G->self)->state == G->VR_ATT_DAGGER_;
		if (!QI (t0))
		{
			t1 = E (G->self)->state == G->cVR_OffHand;
		}
		if (t0 || t1)
		{
			return;
		}
		// if (self.items) sound (self, ad_CHAN_VOICE, self.noise4, self.volume, ad_ATTN_NORM);
	}
s520738:
	if (E (G->self)->items != 0.0f)
	{
		qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise4.bits ())), E (G->self)->volume, G->TRUE_);
	}
	// self.message = ad_string_null;  // no more message
	game::self ().set (&qfields::message, G->ad_string_null);
	// if (self.spawnflags & ad_DOOR_TOGGLE) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (self.state == ad_STATE_UP || self.state == ad_STATE_TOP) {
		t0 = E (G->self)->state == G->VR_ATT_DAGGER_;
		if (!QI (t0))
		{
			t1 = E (G->self)->state == G->cVR_OffHand;
		}
		if (t0 || t1)
		{
			// ad_starte = self; // Reset
			ad_starte = G->self.ofs ();
			// ad_func_door_go_down ();
			do
			{
				frame.loop ();
				qc::ad_func_door_go_down (game::self ());
				// self = self.enemy;
				G->self = E (G->self)->enemy;
				// if (self == world) self = ad_starte;
				if (G->self == G->world)
				{
					G->self = Ent (ad_starte);
				}
				// } while ( self != ad_starte );
			} while (G->self.ofs () != ad_starte);
			// self = ad_oself;
			G->self = Ent (ad_oself);
			// return;
			return;
		}
		// ad_starte = self; // Reset
	}
	ad_starte = G->self.ofs ();
	// ad_func_door_go_up ();
	do
	{
		frame.loop ();
		qc::ad_func_door_go_up ();
		// self = self.enemy;
		G->self = E (G->self)->enemy;
		// if (self == world) self = ad_starte;
		if (G->self == G->world)
		{
			G->self = Ent (ad_starte);
		}
		// } while ( self != ad_starte );
	} while (G->self.ofs () != ad_starte);
	// self = ad_oself;
	G->self = Ent (ad_oself);
	// };
}

// ad/ad_func_doors.qc:404
void ad_func_door_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_use);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_on();
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_on);
		// };
		return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E (G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.message = ad_string_null;
	game::self ().set (&qfields::message, G->ad_string_null);
	// self.owner.message = ad_string_null;
	Ent (E (G->self)->owner).set (&qfields::message, G->ad_string_null);
	// self.enemy.message = ad_string_null;
	Ent (E (G->self)->enemy).set (&qfields::message, G->ad_string_null);
	// ad_oself = self;
	// self = self.owner;
	const SelfScope selfScope (E (G->self)->owner);
	// ad_func_door_fire ();
	qc::ad_func_door_fire ();
	// self = ad_oself;
	// };
}

// ad/ad_func_doors.qc:426
void ad_func_door_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_killed);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E (G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// ad_oself = self;
	// self = self.owner;
	const SelfScope selfScope (E (G->self)->owner);
	// self.health = self.max_health;
	game::self ().set (&qfields::health, E (G->self)->max_health);
	// self.takedamage = ad_DAMAGE_NO; // wil be reset upon return
	game::self ().set (&qfields::takedamage, 0.0f);
	// ad_func_door_use ();
	qc::ad_func_door_use ();
	// self = ad_oself;
	// };
}

// ad/ad_func_doors.qc:442
void ad_func_door_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_touch);
	float t0, t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E (G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI ((float)((int)E (G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (self.owner.ad_attack_finished > time) return;
	if (E (E (G->self)->owner)->ad_attack_finished > G->time)
	{
		return;
	}
	// self.owner.ad_attack_finished = time + 2;
	Ent (E (G->self)->owner).set (&qfields::ad_attack_finished, G->time + 2.0f);
	// if (self.items == 0) {
	if (E (G->self)->items == 0.0f)
	{
		// if (self.owner.message != "") {
		if (!QI (QCPP_SNE (E (E (G->self)->owner)->message, qstr::empty)))
		{
			return;
		}
		// ad_centerprint (other, self.owner.message);
		qc::ad_centerprint (G->other, game::Str (QI (E (E (G->self)->owner)->message.bits ())));
		// sound (other, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
		qc::sound (G->other, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise.bits ())), E (G->self)->volume, G->TRUE_);
		// };
		return;
	}
	// if (self.ad_moditems > 0) {
	if (E (G->self)->ad_moditems > 0.0f)
	{
		// if ( (self.ad_moditems & other.ad_moditems) != self.ad_moditems ) {
		t0 = (float)((int)E (G->self)->ad_moditems & (int)E (G->other)->ad_moditems);
		if (t0 != E (G->self)->ad_moditems)
		{
			// ad_centerprint (other, self.ad_message2);
			qc::ad_centerprint (G->other, game::Str (QI (E (G->self)->ad_message2.bits ())));
			// if (self.ad_locksounds > 0)
			if (E (G->self)->ad_locksounds > 0.0f)
			{
				// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
				qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise.bits ())), E (G->self)->volume, G->TRUE_);
				// return;
				return;
			}
			// else sound (self, ad_CHAN_VOICE, self.noise3, self.volume, ad_ATTN_NORM);
			qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise3.bits ())), E (G->self)->volume, G->TRUE_);
			// return;
			return;
		}
		// if (self.ad_persistentkey == ad_TRUE)
		if (E (G->self)->ad_persistentkey == G->TRUE_)
		{
			// sprint(other, "You keep the key after use!\n");
			qc::sprint (G->other, qstr::you_keep_the_key_after_use);
			// else {
			// other.ad_moditems = other.ad_moditems - self.ad_moditems;
		}
		else
		{
			t0 = E (G->other)->ad_moditems - E (G->self)->ad_moditems;
			G->other.set (&qfields::ad_moditems, t0);
			// sprint(other, "You used the ");
			qc::sprint (G->other, qstr::you_used_the);
			// if (self.ad_moditems & ad_IT_CKEY1 && other.ad_ckeyname1 != "") sprint(other, other.ad_ckeyname1);
			t0 = (float)((int)E (G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = QCPP_SNE (E (G->other)->ad_ckeyname1, qstr::empty);
			}
			if (t0 && t1)
			{
				qc::sprint (G->other, game::Str (QI (E (G->other)->ad_ckeyname1.bits ())));
				// else if (self.ad_moditems & ad_IT_CKEY2 && other.ad_ckeyname2 != "") sprint(other, other.ad_ckeyname2);
			}
			else
			{
				t0 = (float)((int)E (G->self)->ad_moditems & (int)G->QVR_VRBITS0_HANDSTRACKED_);
				t1 = t0 != 0.0f;
				if (QI (t1))
				{
					t1 = QCPP_SNE (E (G->other)->ad_ckeyname2, qstr::empty);
				}
				if (t0 && t1)
				{
					qc::sprint (G->other, game::Str (QI (E (G->other)->ad_ckeyname2.bits ())));
					// else if (self.ad_moditems & ad_IT_CKEY3 && other.ad_ckeyname3 != "") sprint(other, other.ad_ckeyname3);
				}
				else
				{
					t0 = (float)((int)E (G->self)->ad_moditems & (int)G->FL_FORCEGRABBABLE_);
					t1 = t0 != 0.0f;
					if (QI (t1))
					{
						t1 = QCPP_SNE (E (G->other)->ad_ckeyname3, qstr::empty);
					}
					if (t0 && t1)
					{
						qc::sprint (G->other, game::Str (QI (E (G->other)->ad_ckeyname3.bits ())));
						// else if (self.ad_moditems & ad_IT_CKEY4 && other.ad_ckeyname4 != "") sprint(other, other.ad_ckeyname4);
					}
					else
					{
						t0 = (float)((int)E (G->self)->ad_moditems & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_);
						t1 = t0 != 0.0f;
						if (QI (t1))
						{
							t1 = QCPP_SNE (E (G->other)->ad_ckeyname4, qstr::empty);
						}
						if (t0 && t1)
						{
							qc::sprint (G->other, game::Str (QI (E (G->other)->ad_ckeyname4.bits ())));
						}
						// sprint(other, "\n");
					}
				}
			}
			qc::sprint (G->other, qstr::nl_2);
			// else {
			// if ( (self.items & other.items) != self.items ) {
		}
	}
	else
	{
		t0 = (float)((int)E (G->self)->items & (int)E (G->other)->items);
		if (t0 != E (G->self)->items)
		{
			// if (self.owner.items == ad_IT_KEY1) {
			if (E (E (G->self)->owner)->items == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
			{
				// if (self.ad_message2 != "") ad_centerprint (other, self.ad_message2);
				if (QI (QCPP_SNE (E (G->self)->ad_message2, qstr::empty)))
				{
					qc::ad_centerprint (G->other, game::Str (QI (E (G->self)->ad_message2.bits ())));
					// else if (self.worldtype == 1) ad_centerprint (other, "You need the silver runekey");
				}
				else if (E (G->self)->worldtype == 1.0f)
				{
					qc::ad_centerprint (G->other, qstr::you_need_the_silver_runekey);
					// else if (self.worldtype == 2) ad_centerprint (other, "You need the silver keycard");
				}
				else if (E (G->self)->worldtype == 2.0f)
				{
					qc::ad_centerprint (G->other, qstr::you_need_the_silver_keycard);
					// else ad_centerprint (other, "You need the silver key");
				}
				else
				{
					qc::ad_centerprint (G->other, qstr::you_need_the_silver_key);
					// else {
					// if (self.ad_message2 != "") ad_centerprint (other, self.ad_message2);
				}
			}
			else if (QI (QCPP_SNE (E (G->self)->ad_message2, qstr::empty)))
			{
				qc::ad_centerprint (G->other, game::Str (QI (E (G->self)->ad_message2.bits ())));
				// else if (self.worldtype == 1) ad_centerprint (other, "You need the gold runekey");
			}
			else if (E (G->self)->worldtype == 1.0f)
			{
				qc::ad_centerprint (G->other, qstr::you_need_the_gold_runekey);
				// else if (self.worldtype == 2) ad_centerprint (other, "You need the gold keycard");
			}
			else if (E (G->self)->worldtype == 2.0f)
			{
				qc::ad_centerprint (G->other, qstr::you_need_the_gold_keycard);
				// else ad_centerprint (other, "You need the gold key");
			}
			else
			{
				qc::ad_centerprint (G->other, qstr::you_need_the_gold_key);
				// if (self.ad_locksounds > 0)
			}
			if (E (G->self)->ad_locksounds > 0.0f)
			{
				// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
				qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise.bits ())), E (G->self)->volume, G->TRUE_);
				// return;
				return;
			}
			// else sound (self, ad_CHAN_VOICE, self.noise3, self.volume, ad_ATTN_NORM);
			qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise3.bits ())), E (G->self)->volume, G->TRUE_);
			// return;
			return;
		}
		// if (self.ad_persistentkey == ad_TRUE)
		if (E (G->self)->ad_persistentkey == G->TRUE_)
		{
			// sprint(other, "You keep the key after use!\n");
			qc::sprint (G->other, qstr::you_keep_the_key_after_use);
			// else {
			// sprint(other, "You used the ");
		}
		else
		{
			qc::sprint (G->other, qstr::you_used_the);
			// if (other.items & ad_IT_KEY1) sprint(other, "Silver key\n");
			if ((float)((int)E (G->other)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
			{
				qc::sprint (G->other, qstr::silver_key_nl);
				// else sprint(other, "Gold key\n");
			}
			else
			{
				qc::sprint (G->other, qstr::gold_key_nl);
				// other.items = other.items - self.items;
			}
			t0 = E (G->other)->items - E (G->self)->items;
			G->other.set (&qfields::items, t0);
			// self.touch = ad_SUB_Null;
		}
	}
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// if (self.enemy) self.enemy.touch = ad_SUB_Null;
	if (E (G->self)->enemy)
	{
		Ent (E (G->self)->enemy).set (&qfields::touch, G->ad_SUB_Null);
	}
	// ad_func_door_use ();
	qc::ad_func_door_use ();
	// };
}

// ad/ad_func_doors.qc:538
void ad_func_door_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_on);
	float t0, t1;
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (self->ad_estate == G->TRUE_)
	{
		return;
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	self.set (&qfields::spawnflags, t0);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.movetype = ad_MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// self.solid = ad_SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.mdl);
	bi::setmodel (self, self->mdl);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.frame = self.ad_frame_override; // Reset to default
	t1 = QF (QCPP_ADDRESS (self, fld::frame, 521084));
	QCPP_STOREP (QI (t1), QI (self->ad_frame_override));
	// if (self.items == 0 && self.wait != -1) {
	if (self->items == 0.0f && self->wait != -1.0f)
	{
		// setorigin(self, self.pos1);
		bi::setorigin (self, self->pos1);
		// self.state = ad_STATE_BOTTOM;
		self.set (&qfields::state, G->TRUE_);
		// self.think = ad_SUB_Null;
		self.set (&qfields::think, G->ad_SUB_Null);
	}
	// if (self.max_health > 0) {
	if (self->max_health > 0.0f)
	{
		// self.health = self.max_health;
		self.set (&qfields::health, self->max_health);
		// self.takedamage = ad_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
	}
	// };
}

// ad/ad_func_doors.qc:567
void ad_func_door_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_off);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (self->ad_estate == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel (self, "");
	bi::setmodel (self, qstr::empty);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.think = ad_SUB_Null;
	self.set (&qfields::think, G->ad_SUB_Null);
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, self.volume, ad_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, game::Str (G->ad_SOUND_EMPTY), self->volume, G->TRUE_);
	// if (self.items == 0 && self.wait != -1) {
	if (self->items == 0.0f && self->wait != -1.0f)
	{
		// setorigin(self, self.pos2);
		bi::setorigin (self, self->pos2);
		// self.state = ad_STATE_BOTTOM;
		self.set (&qfields::state, G->TRUE_);
	}
	// };
}

// ad/ad_func_doors.qc:591
void ad_func_door_disable (Ent self)
{
	const FnFrame frame (fnum::ad_func_door_disable);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.frame = 1 - self.ad_frame_override; // Turn off alt textures
	self.set (&qfields::frame, 1.0f - self->ad_frame_override);
	// };
}

// ad/ad_func_doors.qc:599
void ad_func_door_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_reset);
	// if (self.spawnflags & ad_ENT_STARTOFF) return;
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		return;
	}
	// if (self.items > 0 ) {
	if (E (G->self)->items > 0.0f)
	{
		// self.touch = ad_func_door_touch;
		game::self ().set (&qfields::touch, G->ad_func_door_touch);
		// if (self.enemy) self.enemy.touch = ad_func_door_touch;
		if (E (G->self)->enemy)
		{
			Ent (E (G->self)->enemy).set (&qfields::touch, G->ad_func_door_touch);
		}
		// setorigin(self, self.pos1);
	}
	bi::setorigin (G->self, E (G->self)->pos1);
	// self.state = ad_STATE_BOTTOM;
	game::self ().set (&qfields::state, G->TRUE_);
	// self.ad_attack_finished = 0;
	game::self ().set (&qfields::ad_attack_finished, 0.0f);
	// self.frame = self.ad_frame_override; // Reset Alt textures
	game::self ().set (&qfields::frame, E (G->self)->ad_frame_override);
	// if (self.ad_midstart) self.ad_midstart = ad_FALSE;
	if (E (G->self)->ad_midstart != 0.0f)
	{
		game::self ().set (&qfields::ad_midstart, 0.0f);
	}
	// self.ad_estate = ad_ESTATE_OFF;
	game::self ().set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.ad_estate_on();
	QCALLD (E (G->self)->ad_estate_on);
	// self.think = ad_SUB_Null;
	game::self ().set (&qfields::think, G->ad_SUB_Null);
	// };
}

// ad/ad_func_doors.qc:626
void ad_func_door_blocked ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door_blocked);
	// VR_AD_ShaftBlocked(other);
	qc::VR_AD_ShaftBlocked (G->other);
	// if (self.ad_midstart) self.ad_midstart = ad_FALSE;
	if (E (G->self)->ad_midstart != 0.0f)
	{
		game::self ().set (&qfields::ad_midstart, 0.0f);
	}
	// ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
	qc::ad_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, G->TRUE_);
	// if (self.wait != -1) {
	if (E (G->self)->wait != -1.0f)
	{
		// if (self.state == ad_STATE_DOWN) ad_func_door_go_up ();
		if (E (G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			qc::ad_func_door_go_up ();
			// };
			return;
		}
		// else ad_func_door_go_down ();
		qc::ad_func_door_go_down (game::self ());
	}
	// };
}

// ad/ad_func_doors.qc:642
void ad_func_door ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_door);
	const Ent self = game::self ();
	float t0;
	int t1;
	glm::vec3 v0, v1;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (self.noise1 == "") self.noise1 = ad_SOUND_EMPTY;
	if (QCPP_SEQ (self->noise1, qstr::empty))
	{
		self.set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
	}
	// if (self.noise2 == "") self.noise2 = ad_SOUND_EMPTY;
	if (QCPP_SEQ (self->noise2, qstr::empty))
	{
		self.set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
	}
	// if (self.sounds == 1) {
	switch (qcpp_case (self->sounds))
	{
		case 1:
			// self.noise1 = "doors/drclos4.wav";
			self.set (&qfields::noise1, qstr::doors_drclos4_wav);
			// self.noise2 = "doors/doormv1.wav";
			self.set (&qfields::noise2, qstr::doors_doormv1_wav);
			// else if (self.sounds == 2) {
			break;
		case 2:
			// self.noise1 = "doors/hydro2.wav";
			self.set (&qfields::noise1, qstr::doors_hydro2_wav);
			// self.noise2 = "doors/hydro1.wav";
			self.set (&qfields::noise2, qstr::doors_hydro1_wav);
			// else if (self.sounds == 3) {
			break;
		case 3:
			// self.noise1 = "doors/stndr2.wav";
			self.set (&qfields::noise1, qstr::doors_stndr2_wav);
			// self.noise2 = "doors/stndr1.wav";
			self.set (&qfields::noise2, qstr::doors_stndr1_wav);
			// else if (self.sounds == 4) {
			break;
		case 4:
			// self.noise1 = "doors/ddoor2.wav";
			self.set (&qfields::noise1, qstr::doors_ddoor2_wav);
			// self.noise2 = "doors/ddoor1.wav";
			self.set (&qfields::noise2, qstr::doors_ddoor1_wav);
			// else if (self.sounds == 11) {
			break;
		case 11:
			// self.noise1 = "plats/plat2.wav";
			self.set (&qfields::noise1, qstr::plats_plat2_wav);
			// self.noise2 = "plats/plat1.wav";
			self.set (&qfields::noise2, qstr::plats_plat1_wav);
			// else if (self.sounds == 12) {
			break;
		case 12:
			// self.noise1 = "plats/medplat2.wav";
			self.set (&qfields::noise1, qstr::plats_medplat2_wav);
			// self.noise2 = "plats/medplat1.wav";
			self.set (&qfields::noise2, qstr::plats_medplat1_wav);
			break;
	}
	// if (!self.worldtype) self.worldtype = world.worldtype;
	if (!QI (self->worldtype))
	{
		self.set (&qfields::worldtype, E (G->world)->worldtype);
	}
	// if (self.noise3 == "") {
	if (QCPP_SEQ (self->noise3, qstr::empty))
	{
		// if (self.worldtype == 1) self.noise3 = "doors/runetry.wav";
		if (self->worldtype == 1.0f)
		{
			self.set (&qfields::noise3, qstr::doors_runetry_wav);
			// else if (self.worldtype == 2) self.noise3 = "doors/basetry.wav";
		}
		else if (self->worldtype == 2.0f)
		{
			self.set (&qfields::noise3, qstr::doors_basetry_wav);
			// else self.noise3 = "doors/medtry.wav";
		}
		else
		{
			self.set (&qfields::noise3, qstr::doors_medtry_wav);
			// if (self.noise4 == "") {
		}
	}
	if (QCPP_SEQ (self->noise4, qstr::empty))
	{
		// if (self.worldtype == 1) self.noise4 = "doors/runeuse.wav";
		if (self->worldtype == 1.0f)
		{
			self.set (&qfields::noise4, qstr::doors_runeuse_wav);
			// else if (self.worldtype == 2) self.noise4 = "doors/baseuse.wav";
		}
		else if (self->worldtype == 2.0f)
		{
			self.set (&qfields::noise4, qstr::doors_baseuse_wav);
			// else self.noise4 = "doors/meduse.wav";
		}
		else
		{
			self.set (&qfields::noise4, qstr::doors_meduse_wav);
			// if (self.noise == "") self.noise = ad_SOUND_TALK;
		}
	}
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_TALK));
	}
	// if (self.ad_locksounds == 1) self.noise = "doors/rattle1.wav";
	switch (qcpp_case (self->ad_locksounds))
	{
		case 1:
			self.set (&qfields::noise, qstr::doors_rattle1_wav);
			// else if (self.ad_locksounds == 2) self.noise = "doors/rattle2.wav";
			break;
		case 2:
			self.set (&qfields::noise, qstr::doors_rattle2_wav);
			// else if (self.ad_locksounds == 3) self.noise = "doors/rattle6.wav";
			break;
		case 3:
			self.set (&qfields::noise, qstr::doors_rattle6_wav);
			// else if (self.ad_locksounds == 13) self.noise = "misc/trigger1.wav";
			break;
		case 13:
			self.set (&qfields::noise, qstr::misc_trigger1_wav);
			// else if (self.ad_locksounds == 14) self.noise = ad_SOUND_EMPTY;
			break;
		case 14:
			self.set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
			// else if (self.ad_locksounds == 16) self.noise = "misc/secret3.wav";
			break;
		case 16:
			self.set (&qfields::noise, qstr::misc_secret3_wav);
			// else if (self.ad_locksounds == 21) self.noise = "doors/rattle_tech1.wav";
			break;
		case 21:
			self.set (&qfields::noise, qstr::doors_rattle_tech1_wav);
			// else if (self.ad_locksounds == 22) self.noise = "doors/rattle_tech2.wav";
			break;
		case 22:
			self.set (&qfields::noise, qstr::doors_rattle_tech2_wav);
			// else if (self.ad_locksounds == 23) self.noise = "doors/rattle_tech3.wav";
			break;
		case 23:
			self.set (&qfields::noise, qstr::doors_rattle_tech3_wav);
			// else if (self.ad_locksounds == 24) self.noise = "doors/rattle_tech4.wav";
			break;
		case 24:
			self.set (&qfields::noise, qstr::doors_rattle_tech4_wav);
			break;
	}
	// precache_sound (self.noise);
	bi::precache_sound (self->noise);
	// precache_sound (self.noise1);
	bi::precache_sound (self->noise1);
	// precache_sound (self.noise2);
	bi::precache_sound (self->noise2);
	// precache_sound (self.noise3);
	bi::precache_sound (self->noise3);
	// precache_sound (self.noise4);
	bi::precache_sound (self->noise4);
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume (self, 1.0f);
	// self.ad_classtype = ad_CT_FUNCDOOR;
	self.set (&qfields::ad_classtype, G->ad_CT_FUNCDOOR);
	// self.ad_classgroup = ad_CG_FUNCMOVER;
	self.set (&qfields::ad_classgroup, G->VR_BAT_MIN_SPEED_);
	// self.ad_bsporigin = ad_TRUE;
	self.set (&qfields::ad_bsporigin, G->TRUE_);
	// self.mdl = self.model;
	self.set (&qfields::mdl, self->model);
	// ad_SetMovedir ();
	qc::ad_SetMovedir (self);
	// if (self.speed <=0) self.speed = 100;
	if (self->speed <= 0.0f)
	{
		self.set (&qfields::speed, 100.0f);
	}
	// if (self.yaw_speed <=0) self.yaw_speed = self.speed;
	if (self->yaw_speed <= 0.0f)
	{
		self.set (&qfields::yaw_speed, self->speed);
	}
	// if (!self.wait) self.wait = 3;
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 3.0f);
	}
	// if (!self.lip) self.lip = 8;
	if (!QI (self->lip))
	{
		self.set (&qfields::lip, 8.0f);
	}
	// if (!self.dmg) self.dmg = 2;
	if (!QI (self->dmg))
	{
		self.set (&qfields::dmg, 2.0f);
	}
	// self.state = ad_STATE_BOTTOM;
	self.set (&qfields::state, G->TRUE_);
	// self.ad_attack_finished = 0;
	self.set (&qfields::ad_attack_finished, 0.0f);
	// if (!self.ad_frame_override) self.ad_frame_override = 0;
	if (!QI (self->ad_frame_override))
	{
		self.set (&qfields::ad_frame_override, 0.0f);
	}
	// self.frame = self.ad_frame_override;
	t1 = QCPP_ADDRESS (G->self, fld::frame, 521432);
	QCPP_STOREP (t1, QI (self->ad_frame_override));
	// self.items = self.ad_moditems = 0;
	self.set (&qfields::ad_moditems, 0.0f);
	self.set (&qfields::items, 0.0f);
	// if (self.spawnflags & ad_DOOR_SILVER_KEY) self.items = ad_IT_KEY1;
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		self.set (&qfields::items, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
		// else if (self.spawnflags & ad_DOOR_GOLD_KEY) self.items = ad_IT_KEY2;
	}
	else if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		self.set (&qfields::items, G->QVR_VRBITS0_MAINHAND_BUSY_);
		// else if (self.ad_customkey > 0) {
	}
	else if (self->ad_customkey > 0.0f)
	{
		// self.items = ad_IT_KEY1 | ad_IT_KEY2;
		self.set (&qfields::items, 393216.0f);
		// if (self.ad_message2 == "") self.ad_message2 = "You need the custom key";
		if (QCPP_SEQ (self->ad_message2, qstr::empty))
		{
			self.set (&qfields::ad_message2, qstr::you_need_the_custom_key);
		}
		// if (self.ad_customkey == 1) self.ad_moditems = ad_IT_CKEY1;
		switch (qcpp_case (self->ad_customkey))
		{
			case 1:
				self.set (&qfields::ad_moditems, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
				// else if (self.ad_customkey == 2) self.ad_moditems = ad_IT_CKEY2;
				break;
			case 2:
				self.set (&qfields::ad_moditems, G->QVR_VRBITS0_HANDSTRACKED_);
				// else if (self.ad_customkey == 3) self.ad_moditems = ad_IT_CKEY3;
				break;
			case 3:
				self.set (&qfields::ad_moditems, G->FL_FORCEGRABBABLE_);
				// else if (self.ad_customkey == 4) self.ad_moditems = ad_IT_CKEY4;
				break;
			case 4:
				self.set (&qfields::ad_moditems, G->SPAWNFLAG_SF_SILENT_WAKEUP_);
				// else {
				// dprint("\b[FUNC_DOOR]\b Custom key value not supported\n");
				break;
			default:
				bi::dprint (qstr::custom_key_value_not_supported_nl);
				// self.ad_moditems = self.items = 0;
				self.set (&qfields::items, 0.0f);
				self.set (&qfields::ad_moditems, 0.0f);
				// if (self.items > 0) {
				break;
		}
	}
	if (self->items > 0.0f)
	{
		// self.wait = -1;  // Work once
		self.set (&qfields::wait, -1.0f);
		// self.health = 0; // no shoot/damage
		self.set (&qfields::health, 0.0f);
	}
	// self.solid = ad_SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setmodel (self, self.mdl);
	bi::setmodel (G->self, self->mdl);
	// setorigin (self, self.origin);
	bi::setorigin (G->self, self->origin);
	// setsize (self, self.mins , self.maxs);
	bi::setsize (G->self, self->mins, self->maxs);
	// self.pos1 = self.origin;
	self.set (&qfields::pos1, self->origin);
	// self.oldorigin = ad_bmodel_origin(self);
	self.set (&qfields::oldorigin, qc::ad_bmodel_origin (G->self));
	// if (ad_check_nightmare() == ad_TRUE) { ad_entity_hide(self); return; }
	F (OFS_RETURN) = qc::ad_check_nightmare (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		qc::ad_entity_hide (G->self);
		return;
	}
	// if (ad_check_coop() == ad_TRUE) { ad_entity_hide(self); return; }
	F (OFS_RETURN) = qc::ad_check_coop (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		qc::ad_entity_hide (G->self);
		return;
	}
	// if (self.items > 0 || self.message != "") self.touch = ad_func_door_touch;
	t0 = self->items > 0.0f;
	if (!QI (t0))
	{
		t1 = QI (QCPP_SNE (self->message, qstr::empty));
	}
	if (t0 || QF (t1))
	{
		self.set (&qfields::touch, G->ad_func_door_touch);
	}
	// self.blocked = ad_func_door_blocked;
	self.set (&qfields::blocked, G->ad_func_door_blocked);
	// if (ad_CheckZeroVector(self.ad_bbmins)) self.ad_bbmins = '-60 -60 -8';
	t0 = qc::ad_CheckZeroVector (self->ad_bbmins) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ad_bbmins, glm::vec3 (-60.0f, -60.0f, -8.0f));
	}
	// if (ad_CheckZeroVector(self.ad_bbmaxs)) self.ad_bbmaxs = '60 60 8';
	t0 = qc::ad_CheckZeroVector (self->ad_bbmaxs) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ad_bbmaxs, glm::vec3 (60.0f, 60.0f, 8.0f));
	}
	// if (self.ad_angletarget != "" && self.spawnflags & ad_DOOR_START_OPEN) {
	t0 = QCPP_SNE (self->ad_angletarget, qstr::empty);
	if (QI (t0))
	{
		t1 = QI ((float)((int)self->spawnflags & (int)G->TRUE_));
	}
	if (t0 && QF (t1))
	{
		// dprint("\b[FUNC_DOOR]\b angletarget + start open not supported!\n");
		bi::dprint (qstr::angletarget_start_open_not_supported_nl);
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->oldorigin, G->cVR_OffHand);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if (self.height > 0) self.pos2 = self.pos1 + (self.movedir*self.height);
	if (self->height > 0.0f)
	{
		v0 = self->pos1 + (self->movedir * self->height);
		self.set (&qfields::pos2, v0);
		// else {
		// self.pos2 = self.pos1 + self.movedir*(fabs(self.movedir*self.size) - self.lip);
	}
	else
	{
		v0 = self->pos1;
		v1 = self->movedir;
		v0 = v0 + (v1 * (qbi::fabs (qdot (self->movedir, self->size)) - self->lip));
		self.set (&qfields::pos2, v0);
		// if (self.spawnflags & ad_DOOR_START_OPEN) {
	}
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setorigin (self, self.pos2);
		bi::setorigin (G->self, self->pos2);
		// self.pos2 = self.pos1;
		self.set (&qfields::pos2, self->pos1);
		// self.pos1 = self.origin;
		self.set (&qfields::pos1, self->origin);
	}
	// if (self.health) {
	if (self->health != 0.0f)
	{
		// self.max_health = self.health;
		t1 = QCPP_ADDRESS (G->self, fld::max_health, 521610);
		QCPP_STOREP (t1, QI (self->health));
		// self.takedamage = ad_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// self.ad_th_die = ad_func_door_killed;
		self.set (&qfields::ad_th_die, G->ad_func_door_killed);
	}
	// if (self.ad_midstart > 0) {
	if (self->ad_midstart > 0.0f)
	{
		// if (self.targetname == "") {
		if (QCPP_SEQ (self->targetname, qstr::empty))
		{
			// dprint("\b[FUNC_DOOR]\b targetname required for midstart!\n");
			bi::dprint (qstr::targetname_required_for_midstart_nl);
			// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker (self->oldorigin, G->cVR_OffHand);
			// remove(self);
			bi::remove (G->self);
			// return;
			return;
		}
		// if (self.ad_angletarget == "") {
		if (QCPP_SEQ (self->ad_angletarget, qstr::empty))
		{
			// setorigin (self, self.pos2);
			bi::setorigin (G->self, self->pos2);
			// self.state = ad_STATE_TOP;
			self.set (&qfields::state, 0.0f);
		}
		// self.use = ad_entity_state_use;
	}
	self.set (&qfields::use, G->ad_entity_state_use);
	// self.ad_estate_on = ad_func_door_on;
	self.set (&qfields::ad_estate_on, G->ad_func_door_on);
	// self.ad_estate_off = ad_func_door_off;
	self.set (&qfields::ad_estate_off, G->ad_func_door_off);
	// self.ad_estate_use = ad_func_door_use;
	self.set (&qfields::ad_estate_use, G->ad_func_door_use);
	// self.ad_estate_disable = ad_func_door_disable;
	self.set (&qfields::ad_estate_disable, G->ad_func_door_disable);
	// self.ad_estate_reset = ad_func_door_reset;
	self.set (&qfields::ad_estate_reset, G->ad_func_door_reset);
	// if (self.targetname != "" && self.ad_estate > 0) {
	t0 = QCPP_SNE (self->targetname, qstr::empty);
	if (QI (t0))
	{
		t1 = QI (self->ad_estate > 0.0f);
	}
	if (t0 && QF (t1))
	{
		// if (self.ad_estate == ad_ESTATE_OFF)
		if (self->ad_estate == G->VR_ATT_DAGGER_)
		{
			// self.spawnflags = self.spawnflags | ad_ENT_STARTOFF;
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		}
		// else self.ad_estate = ad_ESTATE_ON;
	}
	else
	{
		self.set (&qfields::ad_estate, G->TRUE_);
		// if (self.ad_switchshadstyle > 0) {
	}
	if (self->ad_switchshadstyle > 0.0f)
	{
		// dprint("\n[DOOR] Light style (");
		// dprint(ftos(self.ad_switchshadstyle));
		// dprint(")\n\n");
		game::dprint (qstr::nl_door_light_style, self->ad_switchshadstyle, qstr::nl_nl_2);
		// lightstyle(self.ad_switchshadstyle, "a");
		bi::lightstyle (self->ad_switchshadstyle, qstr::a);
	}
	// if (self.spawnflags & ad_DOOR_DONT_LINK) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.owner = self.enemy = self;
		self.set (&qfields::enemy, G->self);
		self.set (&qfields::owner, G->self);
		// if (self.ad_angletarget != "") {
		if (QI (QCPP_SNE (self->ad_angletarget, qstr::empty)))
		{
			// self.think = ad_func_door_final_setup;
			self.set (&qfields::think, G->ad_func_door_final_setup);
			// self.nextthink = self.ltime + 0.1;
			self.set (&qfields::nextthink, self->ltime + 0.100000001f);
			// else ad_func_door_final_setup();
			return;
		}
		qc::ad_func_door_final_setup ();
		// };
		return;
	}
	// self.think = ad_func_door_link;
	self.set (&qfields::think, G->ad_func_door_link);
	// self.nextthink = self.ltime + 0.1;
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	// };
}

// ad/ad_func_doors.qc:909
void ad_trigger_doorstate_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_doorstate_use);
	const Ent self = game::self ();
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// ad_trigger_strs(self.target, self);
	qc::ad_trigger_strs (self->target, G->self);
	// if (self.wait < 0) self.ad_attack_finished = ad_LARGE_TIMER;
	if (self->wait < 0.0f)
	{
		self.set (&qfields::ad_attack_finished, G->ad_LARGE_TIMER);
	}
	// };
}

// ad/ad_func_doors.qc:922
void ad_trigger_doorstate_delay (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_doorstate_delay);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.spawnflags & ad_ENT_STARTOFF)
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_ENT_STARTOFF;
		self.set (&qfields::spawnflags, self->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	// self.ad_estate_use = ad_trigger_counter_use;
	self.set (&qfields::ad_estate_use, G->ad_trigger_counter_use);
	// };
}

// ad/ad_func_doors.qc:935
void ad_trigger_doorstate_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_doorstate_setup);
	// self.lefty = ad_FALSE;
	self.set (&qfields::lefty, 0.0f);
	// self.enemy = find(world, targetname, self.target);
	self.set (&qfields::enemy, bi::find (G->world, fld::targetname, self->target));
	// while (self.enemy) {
	for (;;)
	{
		frame.loop ();
		if (!self->enemy)
			break;
		// if (self.enemy.ad_classtype == ad_CT_FUNCDOOR) {
		if (E (self->enemy)->ad_classtype == G->ad_CT_FUNCDOOR)
		{
			// if (self.enemy.spawnflags & ad_DOOR_TOGGLE) self.lefty = ad_TRUE;
			if ((float)((int)E (self->enemy)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
			{
				self.set (&qfields::lefty, G->TRUE_);
				// else {
				// dprint("\b[TRIG_DOORSTATE]\b ");
			}
			else
			{
				// dprint(self.enemy.targetname);
				// dprint(" missing toggle spawnflag!\n");
				game::dprint (qstr::dot_dot_dot_dot_dot_dot, E (self->enemy)->targetname, qstr::missing_toggle_spawnflag_nl);
				// else {
				// dprint("\b[TRIG_DOORSTATE]\b Target ("); dprint(self.target);
			}
		}
		else
		{
			// dprint(") ("); dprint(self.enemy.classname);
			// dprint(") Wrong!\n");
			game::dprint (qstr::target, self->target, qstr::rp_space_lp, E (self->enemy)->classname, qstr::wrong_nl);
			// self.lefty = ad_FALSE;
			self.set (&qfields::lefty, 0.0f);
			// self.enemy = find(self.enemy, targetname, self.target);
		}
		self.set (&qfields::enemy, bi::find (self->enemy, fld::targetname, self->target));
	}
	// }
	// if (self.lefty == ad_FALSE) {
	if (self->lefty == G->cVR_OffHand)
	{
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->oldorigin, G->cVR_OffHand);
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_use = ad_trigger_doorstate_delay;
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		self.set (&qfields::ad_estate_use, G->ad_trigger_doorstate_delay);
		// };
		return;
	}
	// else self.ad_estate_use = ad_trigger_doorstate_use;
	self.set (&qfields::ad_estate_use, G->ad_trigger_doorstate_use);
	// };
}

// ad/ad_func_doors.qc:981
void ad_trigger_doorstate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_doorstate);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_classtype = ad_CT_TRIGDOORSTATE;
	self.set (&qfields::ad_classtype, G->ad_CT_TRIGDOORSTATE);
	// if (self.state < 0 || self.state > 1) self.state = 0;
	t0 = QI (self->state < 0.0f);
	if (!t0)
	{
		t1 = self->state > 1.0f;
	}
	if (QF (t0) || t1)
	{
		self.set (&qfields::state, 0.0f);
	}
	// self.delay = self.sounds = 0;
	self.set (&qfields::sounds, 0.0f);
	self.set (&qfields::delay, 0.0f);
	// self.message = self.noise = "";
	self.set (&qfields::noise, qstr::empty);
	self.set (&qfields::message, qstr::empty);
	// self.ad_nodebuginfo = ad_TRUE;
	self.set (&qfields::ad_nodebuginfo, G->TRUE_);
	// if (self.target == "") {
	if (QCPP_SEQ (self->target, qstr::empty))
	{
		// dprint("\b[TRIG_DOORSTATE]\b Missing target!\n");
		bi::dprint (qstr::missing_target_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, G->cVR_OffHand);
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if (ad_check_nightmare() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_check_nightmare (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_check_coop (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.think = ad_trigger_doorstate_setup;
	self.set (&qfields::think, G->ad_trigger_doorstate_setup);
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_EntitiesTouching ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_EntitiesTouching (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void ad_func_door_trigger_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_trigger_touch ();
	QCPP_DONEG ();
}
void ad_func_door_spawn_field ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::ad_func_door_spawn_field (game::self (), QV (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void ad_func_door_angletarget ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_angletarget (game::self ());
	QCPP_DONEG ();
}
void ad_func_door_final_setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_final_setup ();
	QCPP_DONEG ();
}
void ad_func_door_link ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_link ();
	QCPP_DONEG ();
}
void ad_func_door_hit_bottom ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_hit_bottom (game::self ());
	QCPP_DONEG ();
}
void ad_func_door_go_down ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_go_down (game::self ());
	QCPP_DONEG ();
}
void ad_func_door_hit_top ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_hit_top (game::self ());
	QCPP_DONEG ();
}
void ad_func_door_go_up ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_go_up ();
	QCPP_DONEG ();
}
void ad_func_door_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_fire ();
	QCPP_DONEG ();
}
void ad_func_door_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_use ();
	QCPP_DONEG ();
}
void ad_func_door_killed ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_killed ();
	QCPP_DONEG ();
}
void ad_func_door_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_touch ();
	QCPP_DONEG ();
}
void ad_func_door_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_on (game::self ());
	QCPP_DONEG ();
}
void ad_func_door_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_off (game::self ());
	QCPP_DONEG ();
}
void ad_func_door_disable ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_disable (game::self ());
	QCPP_DONEG ();
}
void ad_func_door_reset ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_reset ();
	QCPP_DONEG ();
}
void ad_func_door_blocked ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door_blocked ();
	QCPP_DONEG ();
}
void ad_func_door ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_door ();
	QCPP_DONEG ();
}
void ad_trigger_doorstate_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_doorstate_use ();
	QCPP_DONEG ();
}
void ad_trigger_doorstate_delay ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_doorstate_delay (game::self ());
	QCPP_DONEG ();
}
void ad_trigger_doorstate_setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_doorstate_setup (game::self ());
	QCPP_DONEG ();
}
void ad_trigger_doorstate ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_doorstate (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
