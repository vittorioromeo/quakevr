// ad_func_doors.cpp -- the game code of QuakeC's ad/ad_func_doors.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_func.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_attack_finished = 3034;
constexpr int ad_classtype = 3226;
constexpr int ad_bsporigin = 3191;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int owner = 95;
constexpr int touch = 42;
constexpr int dest2 = 508;
constexpr int movedir = 96;
constexpr int pos2 = 533;
constexpr int state = 529;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int health = 48;
constexpr int targetname = 91;
constexpr int message = 99;
constexpr int classname = 28;
constexpr int enemy = 75;
constexpr int spawnflags = 89;
constexpr int ad_trigger_field = 3060;
constexpr int ad_midstart = 3282;
constexpr int frame = 30;
constexpr int takedamage = 59;
constexpr int ad_moditems = 3188;
constexpr int items = 58;
constexpr int ad_estate = 3338;
constexpr int velocity = 16;
constexpr int noise1 = 102;
constexpr int noise2 = 103;
constexpr int worldtype = 458;
constexpr int noise3 = 104;
constexpr int noise4 = 514;
constexpr int noise = 101;
constexpr int ad_classgroup = 3227;
constexpr int mdl = 496;
constexpr int speed = 470;
constexpr int yaw_speed = 86;
constexpr int wait = 511;
constexpr int lip = 528;
constexpr int dmg = 518;
constexpr int ad_frame_override = 3247;
constexpr int ad_message2 = 3217;
constexpr int pos1 = 530;
constexpr int oldorigin = 13;
constexpr int blocked = 45;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int max_health = 79;
constexpr int ad_th_die = 3029;
constexpr int use = 43;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_use = 3342;
constexpr int ad_estate_disable = 3341;
constexpr int ad_estate_reset = 3344;
constexpr int lefty = 471;
constexpr int sounds = 100;
constexpr int delay = 512;
constexpr int ad_nodebuginfo = 3256;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int find = 17;
constexpr int dprint = 22;
constexpr int eprint = 28;
constexpr int setmodel = 4;
constexpr int precache_sound = 18;
constexpr int remove = 14;
constexpr int ftos = 23;
constexpr int lightstyle = 31;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_func_doors.qc:66
float ad_EntitiesTouching (int ad_e1, int ad_e2)
{
	QCPP_ENTERF(11023, 4);
	// if (ad_e1.mins_x > ad_e2.maxs_x) return ad_FALSE;
	if (E(ad_e1)->mins.x > E(ad_e2)->maxs.x)
	{
		return QRET(0.0f);
	}
	// if (ad_e1.mins_y > ad_e2.maxs_y) return ad_FALSE;
	if (E(ad_e1)->mins.y > E(ad_e2)->maxs.y)
	{
		return QRET(0.0f);
	}
	// if (ad_e1.mins_z > ad_e2.maxs_z) return ad_FALSE;
	if (E(ad_e1)->mins.z > E(ad_e2)->maxs.z)
	{
		return QRET(0.0f);
	}
	// if (ad_e1.maxs_x < ad_e2.mins_x) return ad_FALSE;
	if (E(ad_e1)->maxs.x < E(ad_e2)->mins.x)
	{
		return QRET(0.0f);
	}
	// if (ad_e1.maxs_y < ad_e2.mins_y) return ad_FALSE;
	if (E(ad_e1)->maxs.y < E(ad_e2)->mins.y)
	{
		return QRET(0.0f);
	}
	// if (ad_e1.maxs_z < ad_e2.mins_z) return ad_FALSE;
	if (E(ad_e1)->maxs.z < E(ad_e2)->mins.z)
	{
		return QRET(0.0f);
	}
	// return ad_TRUE;
	return QRET(G->TRUE_);
}

// ad/ad_func_doors.qc:78
void ad_func_door_trigger_touch ()
{
	QCPP_ENTERF(11024, 4);
	// if (self.owner.ad_estate == ad_ESTATE_BLOCK) return;
	if (E(E(G->self)->owner)->ad_estate == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.owner.spawnflags & ad_ENT_STARTOFF) return;
	if ((float)((int)E(E(G->self)->owner)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.health < 1) return;
	if (E(G->other)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.ad_classtype == ad_CT_FUNCBREAK) return;
	if (E(G->other)->ad_classtype == G->ad_CT_FUNCBREAK)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.flags & ad_FL_ITEM) return;
	if ((float)((int)E(G->other)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (time < self.ad_attack_finished) return;
	if (G->time < E(G->self)->ad_attack_finished)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = time + 1;
	QSETF(G->self, fld::ad_attack_finished, 520368, G->time + 1.0f);
	// ad_activator = other;
	G->ad_activator = G->other;
	// self = self.owner;
	G->self = E(G->self)->owner;
	// self.ad_estate_use(); // func_door_use
	QCALLD(E(G->self)->ad_estate_use);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:96
int ad_func_door_spawn_field (glm::vec3 ad_fmins, glm::vec3 ad_fmaxs)
{
	QCPP_ENTERF(11025, 1);
	int ad_trigger;
	glm::vec3 ad_t1, ad_t2;
	// ad_trigger = spawn();
	ad_trigger = QBUILTINI(qb::spawn);
	// ad_trigger.ad_classtype = ad_CT_FUNCDOORTRIG;
	QSETF(ad_trigger, fld::ad_classtype, 520377, G->ad_CT_FUNCDOORTRIG);
	// ad_trigger.ad_bsporigin = ad_TRUE;
	QSETF(ad_trigger, fld::ad_bsporigin, 520379, G->TRUE_);
	// ad_trigger.movetype = ad_MOVETYPE_NONE;
	QSETF(ad_trigger, fld::movetype, 520381, 0.0f);
	// ad_trigger.solid = ad_SOLID_TRIGGER;
	QSETF(ad_trigger, fld::solid, 520383, G->TRUE_);
	// ad_trigger.owner = self;
	QSETI(ad_trigger, fld::owner, 520385, G->self);
	// ad_trigger.touch = ad_func_door_trigger_touch;
	QSETI(ad_trigger, fld::touch, 520387, G->ad_func_door_trigger_touch);
	// ad_t1 = ad_fmins;
	ad_t1 = ad_fmins;
	// ad_t2 = ad_fmaxs;
	ad_t2 = ad_fmaxs;
	// setsize (ad_trigger, ad_t1 + self.ad_bbmins, ad_t2 + self.ad_bbmaxs);
	QBUILTIN(qb::setsize, ad_trigger, ad_t1 + E(G->self)->ad_bbmins, ad_t2 + E(G->self)->ad_bbmaxs);
	// return (ad_trigger);
	return QRET(ad_trigger);
}

// ad/ad_func_doors.qc:120
void ad_func_door_angletarget ()
{
	QCPP_ENTERF(11026, 3);
	glm::vec3 v0;
	// ad_TargetMovedir(self, ad_TRUE);
	qc::ad_TargetMovedir(G->self, G->TRUE_);
	// self.dest2 = self.oldorigin;
	QSETV3(G->self, fld::dest2, 520404, E(G->self)->oldorigin);
	// if (self.height) {
	if (E(G->self)->height != 0.0f)
	{
		// self.dest2 = self.dest2 - (self.size*0.5);
		QSETV3(G->self, fld::dest2, 520413, E(G->self)->dest2 - (E(G->self)->size * 0.5f));
		// self.movedir = normalize(self.dest1 - self.dest2);
		QSETV(OFS_RETURN, qbi::normalize(E(G->self)->dest1 - E(G->self)->dest2));
		QSETV3(G->self, fld::movedir, 520419, QV(OFS_RETURN));
		// self.pos2 = self.pos1 + (self.movedir * self.height);
		v0 = E(G->self)->pos1 + (E(G->self)->movedir * E(G->self)->height);
		QSETV3(G->self, fld::pos2, 520426, v0);
		// };
		QCPP_LEAVE(); return;
	}
	// self.pos2 = self.pos1 + (self.dest1 - self.dest2) + (self.size*0.5);
	v0 = E(G->self)->pos1 + (E(G->self)->dest1 - E(G->self)->dest2);
	QSETV3(G->self, fld::pos2, 520437, v0 + (E(G->self)->size * 0.5f));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:147
void ad_func_door_final_setup ()
{
	QCPP_ENTERF(11027, 3);
	// if (self.ad_angletarget != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_angletarget, QSTR(53425, ""))))
	{
		// ad_func_door_angletarget();
		qc::ad_func_door_angletarget();
		// if (self.ad_midstart > 0) {
		if (E(G->self)->ad_midstart > 0.0f)
		{
			// setorigin (self, self.pos2);
			QBUILTIN(qb::setorigin, G->self, E(G->self)->pos2);
			// self.state = ad_STATE_TOP;
			QSETF(G->self, fld::state, 520450, 0.0f);
		}
		// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:167
void ad_func_door_link ()
{
	QCPP_ENTERF(11028, 8);
	float ad_loopcondition;
	int ad_linkdoor, ad_master, t0, t7;
	glm::vec3 ad_cmins, ad_cmaxs;
	// self.think = ad_func_door_final_setup;
	QSETI(G->self, fld::think, 520459, G->ad_func_door_final_setup);
	// self.nextthink = self.ltime + 0.1;
	t7 = QCPP_ADDRESS(G->self, fld::nextthink, 520463);
	QCPP_STOREP(t7, QI(E(G->self)->ltime + 0.100000001f));
	// if (self.enemy) return;
	if (E(G->self)->enemy)
	{
		QCPP_LEAVE(); return;
	}
	// ad_cmins = self.mins; ad_cmaxs = self.maxs;
	ad_cmins = E(G->self)->mins;
	ad_cmaxs = E(G->self)->maxs;
	// ad_loopcondition = ad_TRUE;
	ad_loopcondition = G->TRUE_;
	// ad_master = self;
	ad_master = G->self;
	// ad_linkdoor = self;
	ad_linkdoor = G->self;
	// while (ad_loopcondition)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_loopcondition != 0.0f)) break;
		// self.owner = ad_master;
		QSETI(G->self, fld::owner, 520475, ad_master);
		// if (self.health) ad_master.health = self.health;
		if (E(G->self)->health != 0.0f)
		{
			t7 = QCPP_ADDRESS(ad_master, fld::health, 520481);
			QCPP_STOREP(t7, QI(E(G->self)->health));
		}
		// if (self.targetname != "") ad_master.targetname = self.targetname;
		if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
		{
			t7 = QCPP_ADDRESS(ad_master, fld::targetname, 520487);
			QCPP_STOREP(t7, E(G->self)->targetname);
		}
		// if (self.message != "") ad_master.message = self.message;
		if (QI(QCPP_SNE(E(G->self)->message, QSTR(53425, ""))))
		{
			t7 = QCPP_ADDRESS(ad_master, fld::message, 520493);
			QCPP_STOREP(t7, E(G->self)->message);
		}
		// ad_linkdoor = find (ad_linkdoor, classname, self.classname);
		ad_linkdoor = QBUILTINI(qb::find, ad_linkdoor, fld::classname, QF(E(G->self)->classname));
		// if (!ad_linkdoor) {
		if (!ad_linkdoor)
		{
			// self.enemy = ad_master; // make the chain a loop
			QSETI(G->self, fld::enemy, 520501, ad_master);
			// ad_loopcondition = ad_FALSE;
			ad_loopcondition = G->cVR_OffHand;
			// self = self.owner;
			G->self = E(G->self)->owner;
			// if (self.health == 0 && self.items == 0) {
			t0 = QI(E(G->self)->health == 0.0f);
			if (t0)
			{
				t7 = QI(E(G->self)->items == 0.0f);
			}
			if (!(QF(t0) && QF(t7))) continue;
			// if (self.targetname == "")
			if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
			{
				// self.spawnflags = self.spawnflags | ad_DOOR_SPAWN_TRIGGER;
				t7 = QCPP_ADDRESS(G->self, fld::spawnflags, 520517);
				QCPP_STOREP(t7, QI((float)((int)E(G->self)->spawnflags | (int)G->VR_ATT_DAGGER_)));
			}
			// if (self.spawnflags & ad_DOOR_SPAWN_TRIGGER)
			if (!((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)) continue;
			// self.owner.ad_trigger_field = ad_func_door_spawn_field(ad_cmins, ad_cmaxs);
			t0 = E(G->self)->owner;
			I(OFS_RETURN) = qc::ad_func_door_spawn_field(ad_cmins, ad_cmaxs);
			t7 = QCPP_ADDRESS(t0, fld::ad_trigger_field, 520527);
			QCPP_STOREP(t7, I(OFS_RETURN));
			// else {
			continue;
		}
		// if (ad_EntitiesTouching(self,ad_linkdoor)) {
		t0 = QI(qc::ad_EntitiesTouching(G->self, ad_linkdoor) != 0.0f);
		if (!t0) continue;
		// if (ad_linkdoor.enemy) {
		if (E(ad_linkdoor)->enemy)
		{
			// if ( !(ad_linkdoor.spawnflags & ad_DOOR_DONT_LINK)) {
			if (QI((float)((int)E(ad_linkdoor)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))) continue;
			// dprint("\b[CROSSLINK]\b really bad situation, must fix!\n");
			QBUILTIN(qb::dprint, QSTR(68388, "........... really bad situation, must fix!\n"));
			// dprint("-----------------------------------------------\n");
			QBUILTIN(qb::dprint, QSTR(68389, "-----------------------------------------------\n"));
			// eprint(ad_linkdoor.enemy);
			QBUILTIN(qb::eprint, QF(E(ad_linkdoor)->enemy));
			// dprint("-----------------------------------------------\n\n");
			QBUILTIN(qb::dprint, QSTR(68390, "-----------------------------------------------\n\n"));
			// else {
			continue;
		}
		// self.enemy = ad_linkdoor;
		QSETI(G->self, fld::enemy, 520549, ad_linkdoor);
		// self = ad_linkdoor;
		G->self = ad_linkdoor;
		// if (ad_linkdoor.mins_x < ad_cmins_x) ad_cmins_x = ad_linkdoor.mins_x;
		if (E(ad_linkdoor)->mins.x < ad_cmins.x)
		{
			ad_cmins.x = E(ad_linkdoor)->mins.x;
		}
		// if (ad_linkdoor.mins_y < ad_cmins_y) ad_cmins_y = ad_linkdoor.mins_y;
		if (E(ad_linkdoor)->mins.y < ad_cmins.y)
		{
			ad_cmins.y = E(ad_linkdoor)->mins.y;
		}
		// if (ad_linkdoor.mins_z < ad_cmins_z) ad_cmins_z = ad_linkdoor.mins_z;
		if (E(ad_linkdoor)->mins.z < ad_cmins.z)
		{
			ad_cmins.z = E(ad_linkdoor)->mins.z;
		}
		// if (ad_linkdoor.maxs_x > ad_cmaxs_x) ad_cmaxs_x = ad_linkdoor.maxs_x;
		if (E(ad_linkdoor)->maxs.x > ad_cmaxs.x)
		{
			ad_cmaxs.x = E(ad_linkdoor)->maxs.x;
		}
		// if (ad_linkdoor.maxs_y > ad_cmaxs_y) ad_cmaxs_y = ad_linkdoor.maxs_y;
		if (E(ad_linkdoor)->maxs.y > ad_cmaxs.y)
		{
			ad_cmaxs.y = E(ad_linkdoor)->maxs.y;
		}
		// if (ad_linkdoor.maxs_z > ad_cmaxs_z) ad_cmaxs_z = ad_linkdoor.maxs_z;
		if (!(E(ad_linkdoor)->maxs.z > ad_cmaxs.z)) continue;
		ad_cmaxs.z = E(ad_linkdoor)->maxs.z;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:268
void ad_func_door_hit_bottom ()
{
	QCPP_ENTERF(11029, 3);
	// if (self.ad_midstart) self.ad_midstart = ad_FALSE;
	if (E(G->self)->ad_midstart != 0.0f)
	{
		QSETF(G->self, fld::ad_midstart, 520581, 0.0f);
	}
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), E(G->self)->volume, G->TRUE_);
	// self.state = ad_STATE_BOTTOM;
	QSETF(G->self, fld::state, 520593, G->TRUE_);
	// self.frame = 1 - self.frame; //switch textures
	QSETF(G->self, fld::frame, 520597, 1.0f - E(G->self)->frame);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:281
void ad_func_door_go_down ()
{
	QCPP_ENTERF(11030, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.max_health) {
	if (E(G->self)->max_health != 0.0f)
	{
		// self.takedamage = ad_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 520607, G->TRUE_);
		// self.health = self.max_health;
		QSETF(G->self, fld::health, 520610, E(G->self)->max_health);
	}
	// self.state = ad_STATE_DOWN;
	QSETF(G->self, fld::state, 520612, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// sound (self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), E(G->self)->volume, G->TRUE_);
	// ad_SUB_CalcMove (self.pos1, self.yaw_speed, ad_func_door_hit_bottom);
	qc::ad_SUB_CalcMove(E(G->self)->pos1, E(G->self)->yaw_speed, G->ad_func_door_hit_bottom);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:299
void ad_func_door_hit_top ()
{
	QCPP_ENTERF(11031, 3);
	float t0;
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), E(G->self)->volume, G->TRUE_);
	// self.state = ad_STATE_TOP;
	QSETF(G->self, fld::state, 520635, 0.0f);
	// if (self.spawnflags & ad_DOOR_TOGGLE) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.think = ad_func_door_go_down;
	QSETI(G->self, fld::think, 520642, G->ad_func_door_go_down);
	// self.nextthink = self.ltime + self.wait;
	t0 = E(G->self)->ltime + E(G->self)->wait;
	QSETF(G->self, fld::nextthink, 520647, t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:313
void ad_func_door_go_up ()
{
	QCPP_ENTERF(11032, 3);
	float t0;
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_UP) return;  // already going up
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_TOP) {   // reset top wait time
	if (E(G->self)->state == G->cVR_OffHand)
	{
		// self.nextthink = self.ltime + self.wait;
		t0 = E(G->self)->ltime + E(G->self)->wait;
		QSETF(G->self, fld::nextthink, 520664, t0);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_angletarget != "") ad_func_door_angletarget();
	if (QI(QCPP_SNE(E(G->self)->ad_angletarget, QSTR(53425, ""))))
	{
		qc::ad_func_door_angletarget();
	}
	// sound (self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), E(G->self)->volume, G->TRUE_);
	// self.state = ad_STATE_UP;
	QSETF(G->self, fld::state, 520677, G->VR_ATT_DAGGER_);
	// ad_SUB_CalcMove (self.pos2, self.speed, ad_func_door_hit_top);
	qc::ad_SUB_CalcMove(E(G->self)->pos2, E(G->self)->speed, G->ad_func_door_hit_top);
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// self.frame = 1 - self.frame; //switch textures
	QSETF(G->self, fld::frame, 520686, 1.0f - E(G->self)->frame);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:336
void ad_func_door_fire ()
{
	QCPP_ENTERF(11033, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	int ad_oself, ad_starte;
	// if (self.ad_estate == ad_ESTATE_BLOCK) return;
	if (E(G->self)->ad_estate == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.owner != self) dprint ("\b[door_fire]\b self.owner != self\n");
	if (E(G->self)->owner != G->self)
	{
		QBUILTIN(qb::dprint, QSTR(68391, "........... self.owner != self\n"));
	}
	// ad_oself = ad_starte = self;
	ad_starte = G->self;
	ad_oself = G->self;
	// if (self.ad_midstart > 0) {
	if (E(G->self)->ad_midstart > 0.0f)
	{
		// if (self.state != ad_STATE_DOWN) ad_func_door_go_down ();
s520703:
		QCPP_LOOP(3);
		if (E(G->self)->state != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			qc::ad_func_door_go_down();
		}
		// self = self.enemy;
		G->self = E(G->self)->enemy;
		// if (self == world) self = ad_starte;
		if (G->self == G->world)
		{
			G->self = ad_starte;
		}
		// } while ( self != ad_starte );
		if (G->self != ad_starte) goto s520703;
		// self = ad_oself;
		G->self = ad_oself;
		// return;
		QCPP_LEAVE(); return;
	}
	// if (other.ad_classtype == ad_CT_TRIGDOORSTATE) {
	if (E(G->other)->ad_classtype == G->ad_CT_TRIGDOORSTATE)
	{
		// if (other.state == 0) {
		if (E(G->other)->state == 0.0f)
		{
			// if (self.state == ad_STATE_DOWN || self.state == ad_STATE_BOTTOM) return;
			t0 = E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			if (!QI(t0))
			{
				t1 = E(G->self)->state == G->TRUE_;
			}
			if (!(t0 || t1)) goto s520738;
			QCPP_LEAVE(); return;
		}
		// if (self.state == ad_STATE_UP || self.state == ad_STATE_TOP) return;
		t0 = E(G->self)->state == G->VR_ATT_DAGGER_;
		if (!QI(t0))
		{
			t1 = E(G->self)->state == G->cVR_OffHand;
		}
		if (t0 || t1)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.items) sound (self, ad_CHAN_VOICE, self.noise4, self.volume, ad_ATTN_NORM);
	}
s520738:
	if (E(G->self)->items != 0.0f)
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise4)), E(G->self)->volume, G->TRUE_);
	}
	// self.message = ad_string_null;  // no more message
	QSETI(G->self, fld::message, 520747, G->ad_string_null);
	// if (self.spawnflags & ad_DOOR_TOGGLE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (self.state == ad_STATE_UP || self.state == ad_STATE_TOP) {
		t0 = E(G->self)->state == G->VR_ATT_DAGGER_;
		if (!QI(t0))
		{
			t1 = E(G->self)->state == G->cVR_OffHand;
		}
		if (t0 || t1)
		{
			// ad_starte = self; // Reset
			ad_starte = G->self;
			// ad_func_door_go_down ();
s520761:
			QCPP_LOOP(1);
			qc::ad_func_door_go_down();
			// self = self.enemy;
			G->self = E(G->self)->enemy;
			// if (self == world) self = ad_starte;
			if (G->self == G->world)
			{
				G->self = ad_starte;
			}
			// } while ( self != ad_starte );
			if (G->self != ad_starte) goto s520761;
			// self = ad_oself;
			G->self = ad_oself;
			// return;
			QCPP_LEAVE(); return;
		}
		// ad_starte = self; // Reset
	}
	ad_starte = G->self;
	// ad_func_door_go_up ();
s520771:
	QCPP_LOOP(1);
	qc::ad_func_door_go_up();
	// self = self.enemy;
	G->self = E(G->self)->enemy;
	// if (self == world) self = ad_starte;
	if (G->self == G->world)
	{
		G->self = ad_starte;
	}
	// } while ( self != ad_starte );
	if (G->self != ad_starte) goto s520771;
	// self = ad_oself;
	G->self = ad_oself;
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:404
void ad_func_door_use ()
{
	QCPP_ENTERF(11034, 4);
	int ad_oself;
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_on();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_on);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.message = ad_string_null;
	QSETI(G->self, fld::message, 520792, G->ad_string_null);
	// self.owner.message = ad_string_null;
	QSETI(E(G->self)->owner, fld::message, 520795, G->ad_string_null);
	// self.enemy.message = ad_string_null;
	QSETI(E(G->self)->enemy, fld::message, 520798, G->ad_string_null);
	// ad_oself = self;
	ad_oself = G->self;
	// self = self.owner;
	G->self = E(G->self)->owner;
	// ad_func_door_fire ();
	qc::ad_func_door_fire();
	// self = ad_oself;
	G->self = ad_oself;
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:426
void ad_func_door_killed ()
{
	QCPP_ENTERF(11035, 4);
	int ad_oself;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_oself = self;
	ad_oself = G->self;
	// self = self.owner;
	G->self = E(G->self)->owner;
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 520813, E(G->self)->max_health);
	// self.takedamage = ad_DAMAGE_NO; // wil be reset upon return
	QSETF(G->self, fld::takedamage, 520815, 0.0f);
	// ad_func_door_use ();
	qc::ad_func_door_use();
	// self = ad_oself;
	G->self = ad_oself;
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:442
void ad_func_door_touch ()
{
	QCPP_ENTERF(11036, 4);
	float t0, t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.owner.ad_attack_finished > time) return;
	if (E(E(G->self)->owner)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// self.owner.ad_attack_finished = time + 2;
	QSETF(E(G->self)->owner, fld::ad_attack_finished, 520836, G->time + 2.0f);
	// if (self.items == 0) {
	if (E(G->self)->items == 0.0f)
	{
		// if (self.owner.message != "") {
		if (!QI(QCPP_SNE(E(E(G->self)->owner)->message, QSTR(53425, "")))) goto s521061;
		// ad_centerprint (other, self.owner.message);
		qc::ad_centerprint(G->other, QI(QF(E(E(G->self)->owner)->message)));
		// sound (other, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
		qc::sound(G->other, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_moditems > 0) {
	if (E(G->self)->ad_moditems > 0.0f)
	{
		// if ( (self.ad_moditems & other.ad_moditems) != self.ad_moditems ) {
		t0 = (float)((int)E(G->self)->ad_moditems & (int)E(G->other)->ad_moditems);
		if (t0 != E(G->self)->ad_moditems)
		{
			// ad_centerprint (other, self.ad_message2);
			qc::ad_centerprint(G->other, QI(QF(E(G->self)->ad_message2)));
			// if (self.ad_locksounds > 0)
			if (E(G->self)->ad_locksounds > 0.0f)
			{
				// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
				qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
				// return;
				QCPP_LEAVE(); return;
			}
			// else sound (self, ad_CHAN_VOICE, self.noise3, self.volume, ad_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), E(G->self)->volume, G->TRUE_);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (self.ad_persistentkey == ad_TRUE)
		if (E(G->self)->ad_persistentkey == G->TRUE_)
		{
			// sprint(other, "You keep the key after use!\n");
			qc::sprint(G->other, QSTR(68392, "You keep the key after use!\n"));
			// else {
			// other.ad_moditems = other.ad_moditems - self.ad_moditems;
		}
		else
		{
			t0 = E(G->other)->ad_moditems - E(G->self)->ad_moditems;
			QSETF(G->other, fld::ad_moditems, 520895, t0);
			// sprint(other, "You used the ");
			qc::sprint(G->other, QSTR(68393, "You used the "));
			// if (self.ad_moditems & ad_IT_CKEY1 && other.ad_ckeyname1 != "") sprint(other, other.ad_ckeyname1);
			t0 = (float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = QCPP_SNE(E(G->other)->ad_ckeyname1, QSTR(53425, ""));
			}
			if (t0 && t1)
			{
				qc::sprint(G->other, QI(QF(E(G->other)->ad_ckeyname1)));
				// else if (self.ad_moditems & ad_IT_CKEY2 && other.ad_ckeyname2 != "") sprint(other, other.ad_ckeyname2);
			}
			else
			{
				t0 = (float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_HANDSTRACKED_);
				t1 = t0 != 0.0f;
				if (QI(t1))
				{
					t1 = QCPP_SNE(E(G->other)->ad_ckeyname2, QSTR(53425, ""));
				}
				if (t0 && t1)
				{
					qc::sprint(G->other, QI(QF(E(G->other)->ad_ckeyname2)));
					// else if (self.ad_moditems & ad_IT_CKEY3 && other.ad_ckeyname3 != "") sprint(other, other.ad_ckeyname3);
				}
				else
				{
					t0 = (float)((int)E(G->self)->ad_moditems & (int)G->FL_FORCEGRABBABLE_);
					t1 = t0 != 0.0f;
					if (QI(t1))
					{
						t1 = QCPP_SNE(E(G->other)->ad_ckeyname3, QSTR(53425, ""));
					}
					if (t0 && t1)
					{
						qc::sprint(G->other, QI(QF(E(G->other)->ad_ckeyname3)));
						// else if (self.ad_moditems & ad_IT_CKEY4 && other.ad_ckeyname4 != "") sprint(other, other.ad_ckeyname4);
					}
					else
					{
						t0 = (float)((int)E(G->self)->ad_moditems & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_);
						t1 = t0 != 0.0f;
						if (QI(t1))
						{
							t1 = QCPP_SNE(E(G->other)->ad_ckeyname4, QSTR(53425, ""));
						}
						if (t0 && t1)
						{
							qc::sprint(G->other, QI(QF(E(G->other)->ad_ckeyname4)));
						}
						// sprint(other, "\n");
					}
				}
			}
			qc::sprint(G->other, QSTR(53510, "\n"));
			// else {
			// if ( (self.items & other.items) != self.items ) {
		}
	}
	else
	{
		t0 = (float)((int)E(G->self)->items & (int)E(G->other)->items);
		if (t0 != E(G->self)->items)
		{
			// if (self.owner.items == ad_IT_KEY1) {
			if (E(E(G->self)->owner)->items == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
			{
				// if (self.ad_message2 != "") ad_centerprint (other, self.ad_message2);
				if (QI(QCPP_SNE(E(G->self)->ad_message2, QSTR(53425, ""))))
				{
					qc::ad_centerprint(G->other, QI(QF(E(G->self)->ad_message2)));
					// else if (self.worldtype == 1) ad_centerprint (other, "You need the silver runekey");
				}
				else if (E(G->self)->worldtype == 1.0f)
				{
					qc::ad_centerprint(G->other, QSTR(56692, "You need the silver runekey"));
					// else if (self.worldtype == 2) ad_centerprint (other, "You need the silver keycard");
				}
				else if (E(G->self)->worldtype == 2.0f)
				{
					qc::ad_centerprint(G->other, QSTR(56691, "You need the silver keycard"));
					// else ad_centerprint (other, "You need the silver key");
				}
				else
				{
					qc::ad_centerprint(G->other, QSTR(56693, "You need the silver key"));
					// else {
					// if (self.ad_message2 != "") ad_centerprint (other, self.ad_message2);
				}
			}
			else if (QI(QCPP_SNE(E(G->self)->ad_message2, QSTR(53425, ""))))
			{
				qc::ad_centerprint(G->other, QI(QF(E(G->self)->ad_message2)));
				// else if (self.worldtype == 1) ad_centerprint (other, "You need the gold runekey");
			}
			else if (E(G->self)->worldtype == 1.0f)
			{
				qc::ad_centerprint(G->other, QSTR(56695, "You need the gold runekey"));
				// else if (self.worldtype == 2) ad_centerprint (other, "You need the gold keycard");
			}
			else if (E(G->self)->worldtype == 2.0f)
			{
				qc::ad_centerprint(G->other, QSTR(56694, "You need the gold keycard"));
				// else ad_centerprint (other, "You need the gold key");
			}
			else
			{
				qc::ad_centerprint(G->other, QSTR(56696, "You need the gold key"));
				// if (self.ad_locksounds > 0)
			}
			if (E(G->self)->ad_locksounds > 0.0f)
			{
				// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
				qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
				// return;
				QCPP_LEAVE(); return;
			}
			// else sound (self, ad_CHAN_VOICE, self.noise3, self.volume, ad_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise3)), E(G->self)->volume, G->TRUE_);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (self.ad_persistentkey == ad_TRUE)
		if (E(G->self)->ad_persistentkey == G->TRUE_)
		{
			// sprint(other, "You keep the key after use!\n");
			qc::sprint(G->other, QSTR(68392, "You keep the key after use!\n"));
			// else {
			// sprint(other, "You used the ");
		}
		else
		{
			qc::sprint(G->other, QSTR(68393, "You used the "));
			// if (other.items & ad_IT_KEY1) sprint(other, "Silver key\n");
			if ((float)((int)E(G->other)->items & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
			{
				qc::sprint(G->other, QSTR(68394, "Silver key\n"));
				// else sprint(other, "Gold key\n");
			}
			else
			{
				qc::sprint(G->other, QSTR(68395, "Gold key\n"));
				// other.items = other.items - self.items;
			}
			t0 = E(G->other)->items - E(G->self)->items;
			QSETF(G->other, fld::items, 521051, t0);
			// self.touch = ad_SUB_Null;
		}
	}
	QSETI(G->self, fld::touch, 521053, G->ad_SUB_Null);
	// if (self.enemy) self.enemy.touch = ad_SUB_Null;
	if (E(G->self)->enemy)
	{
		QSETI(E(G->self)->enemy, fld::touch, 521058, G->ad_SUB_Null);
	}
	// ad_func_door_use ();
	qc::ad_func_door_use();
	// };
s521061:
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:538
void ad_func_door_on ()
{
	QCPP_ENTERF(11037, 3);
	float t0, t1;
	// if (self.ad_estate == ad_ESTATE_ON) return;
	if (E(G->self)->ad_estate == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	QSETF(G->self, fld::spawnflags, 521070, t0);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 521072, G->TRUE_);
	// self.movetype = ad_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 521074, G->AID_PLASMA_);
	// self.solid = ad_SOLID_BSP;
	QSETF(G->self, fld::solid, 521076, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 521081, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.frame = self.ad_frame_override; // Reset to default
	t1 = QF(QCPP_ADDRESS(G->self, fld::frame, 521084));
	QCPP_STOREP(QI(t1), QI(E(G->self)->ad_frame_override));
	// if (self.items == 0 && self.wait != -1) {
	if (E(G->self)->items == 0.0f && E(G->self)->wait != -1.0f)
	{
		// setorigin(self, self.pos1);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->pos1);
		// self.state = ad_STATE_BOTTOM;
		QSETF(G->self, fld::state, 521096, G->TRUE_);
		// self.think = ad_SUB_Null;
		QSETI(G->self, fld::think, 521098, G->ad_SUB_Null);
	}
	// if (self.max_health > 0) {
	if (E(G->self)->max_health > 0.0f)
	{
		// self.health = self.max_health;
		QSETF(G->self, fld::health, 521104, E(G->self)->max_health);
		// self.takedamage = ad_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 521106, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:567
void ad_func_door_off ()
{
	QCPP_ENTERF(11038, 3);
	// if (self.ad_estate == ad_ESTATE_OFF) return;
	if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 521113, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 521115, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 521117, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// self.velocity = '0 0 0';
	QSETV3(G->self, fld::velocity, 521122, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 521124, 0.0f);
	// self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 521126, G->ad_SUB_Null);
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, self.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, E(G->self)->volume, G->TRUE_);
	// if (self.items == 0 && self.wait != -1) {
	if (E(G->self)->items == 0.0f && E(G->self)->wait != -1.0f)
	{
		// setorigin(self, self.pos2);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->pos2);
		// self.state = ad_STATE_BOTTOM;
		QSETF(G->self, fld::state, 521144, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:591
void ad_func_door_disable ()
{
	QCPP_ENTERF(11039, 7);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 521147, 0.0f);
	// self.frame = 1 - self.ad_frame_override; // Turn off alt textures
	QSETF(G->self, fld::frame, 521151, 1.0f - E(G->self)->ad_frame_override);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:599
void ad_func_door_reset ()
{
	QCPP_ENTERF(11040, 4);
	// if (self.spawnflags & ad_ENT_STARTOFF) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.items > 0 ) {
	if (E(G->self)->items > 0.0f)
	{
		// self.touch = ad_func_door_touch;
		QSETI(G->self, fld::touch, 521162, G->ad_func_door_touch);
		// if (self.enemy) self.enemy.touch = ad_func_door_touch;
		if (E(G->self)->enemy)
		{
			QSETI(E(G->self)->enemy, fld::touch, 521167, G->ad_func_door_touch);
		}
		// setorigin(self, self.pos1);
	}
	QBUILTIN(qb::setorigin, G->self, E(G->self)->pos1);
	// self.state = ad_STATE_BOTTOM;
	QSETF(G->self, fld::state, 521172, G->TRUE_);
	// self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 521174, 0.0f);
	// self.frame = self.ad_frame_override; // Reset Alt textures
	QSETF(G->self, fld::frame, 521177, E(G->self)->ad_frame_override);
	// if (self.ad_midstart) self.ad_midstart = ad_FALSE;
	if (E(G->self)->ad_midstart != 0.0f)
	{
		QSETF(G->self, fld::ad_midstart, 521182, 0.0f);
	}
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 521184, G->VR_ATT_DAGGER_);
	// self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 521188, G->ad_SUB_Null);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:626
void ad_func_door_blocked ()
{
	QCPP_ENTERF(11041, 2);
	// VR_AD_ShaftBlocked(other);
	qc::VR_AD_ShaftBlocked(G->other);
	// if (self.ad_midstart) self.ad_midstart = ad_FALSE;
	if (E(G->self)->ad_midstart != 0.0f)
	{
		QSETF(G->self, fld::ad_midstart, 521196, 0.0f);
	}
	// ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
	qc::ad_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, G->TRUE_);
	// if (self.wait != -1) {
	if (E(G->self)->wait != -1.0f)
	{
		// if (self.state == ad_STATE_DOWN) ad_func_door_go_up ();
		if (E(G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			qc::ad_func_door_go_up();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_func_door_go_down ();
		qc::ad_func_door_go_down();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:642
void ad_func_door ()
{
	QCPP_ENTERF(11042, 1);
	float t0;
	int t1;
	glm::vec3 v0, v1;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.noise1 == "") self.noise1 = ad_SOUND_EMPTY;
	if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise1, 521221, G->ad_SOUND_EMPTY);
	}
	// if (self.noise2 == "") self.noise2 = ad_SOUND_EMPTY;
	if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise2, 521226, G->ad_SOUND_EMPTY);
	}
	// if (self.sounds == 1) {
	switch (qcpp_case(E(G->self)->sounds))
	{
	case 1:
		// self.noise1 = "doors/drclos4.wav";
		QSETI(G->self, fld::noise1, 521231, QSTR(55537, "doors/drclos4.wav"));
		// self.noise2 = "doors/doormv1.wav";
		QSETI(G->self, fld::noise2, 521233, QSTR(55538, "doors/doormv1.wav"));
		// else if (self.sounds == 2) {
		break;
	case 2:
		// self.noise1 = "doors/hydro2.wav";
		QSETI(G->self, fld::noise1, 521239, QSTR(56703, "doors/hydro2.wav"));
		// self.noise2 = "doors/hydro1.wav";
		QSETI(G->self, fld::noise2, 521241, QSTR(56702, "doors/hydro1.wav"));
		// else if (self.sounds == 3) {
		break;
	case 3:
		// self.noise1 = "doors/stndr2.wav";
		QSETI(G->self, fld::noise1, 521247, QSTR(56705, "doors/stndr2.wav"));
		// self.noise2 = "doors/stndr1.wav";
		QSETI(G->self, fld::noise2, 521249, QSTR(56704, "doors/stndr1.wav"));
		// else if (self.sounds == 4) {
		break;
	case 4:
		// self.noise1 = "doors/ddoor2.wav";
		QSETI(G->self, fld::noise1, 521255, QSTR(56707, "doors/ddoor2.wav"));
		// self.noise2 = "doors/ddoor1.wav";
		QSETI(G->self, fld::noise2, 521257, QSTR(56706, "doors/ddoor1.wav"));
		// else if (self.sounds == 11) {
		break;
	case 11:
		// self.noise1 = "plats/plat2.wav";
		QSETI(G->self, fld::noise1, 521263, QSTR(56762, "plats/plat2.wav"));
		// self.noise2 = "plats/plat1.wav";
		QSETI(G->self, fld::noise2, 521265, QSTR(56761, "plats/plat1.wav"));
		// else if (self.sounds == 12) {
		break;
	case 12:
		// self.noise1 = "plats/medplat2.wav";
		QSETI(G->self, fld::noise1, 521271, QSTR(56764, "plats/medplat2.wav"));
		// self.noise2 = "plats/medplat1.wav";
		QSETI(G->self, fld::noise2, 521273, QSTR(56763, "plats/medplat1.wav"));
		break;
	}
	// if (!self.worldtype) self.worldtype = world.worldtype;
	if (!QI(E(G->self)->worldtype))
	{
		QSETF(G->self, fld::worldtype, 521278, E(G->world)->worldtype);
	}
	// if (self.noise3 == "") {
	if (QCPP_SEQ(E(G->self)->noise3, QSTR(53425, "")))
	{
		// if (self.worldtype == 1) self.noise3 = "doors/runetry.wav";
		if (E(G->self)->worldtype == 1.0f)
		{
			QSETI(G->self, fld::noise3, 521286, QSTR(55512, "doors/runetry.wav"));
			// else if (self.worldtype == 2) self.noise3 = "doors/basetry.wav";
		}
		else if (E(G->self)->worldtype == 2.0f)
		{
			QSETI(G->self, fld::noise3, 521292, QSTR(55510, "doors/basetry.wav"));
			// else self.noise3 = "doors/medtry.wav";
		}
		else
		{
			QSETI(G->self, fld::noise3, 521295, QSTR(55514, "doors/medtry.wav"));
			// if (self.noise4 == "") {
		}
	}
	if (QCPP_SEQ(E(G->self)->noise4, QSTR(53425, "")))
	{
		// if (self.worldtype == 1) self.noise4 = "doors/runeuse.wav";
		if (E(G->self)->worldtype == 1.0f)
		{
			QSETI(G->self, fld::noise4, 521303, QSTR(55513, "doors/runeuse.wav"));
			// else if (self.worldtype == 2) self.noise4 = "doors/baseuse.wav";
		}
		else if (E(G->self)->worldtype == 2.0f)
		{
			QSETI(G->self, fld::noise4, 521309, QSTR(55511, "doors/baseuse.wav"));
			// else self.noise4 = "doors/meduse.wav";
		}
		else
		{
			QSETI(G->self, fld::noise4, 521312, QSTR(55515, "doors/meduse.wav"));
			// if (self.noise == "") self.noise = ad_SOUND_TALK;
		}
	}
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 521317, G->ad_SOUND_TALK);
	}
	// if (self.ad_locksounds == 1) self.noise = "doors/rattle1.wav";
	switch (qcpp_case(E(G->self)->ad_locksounds))
	{
	case 1:
		QSETI(G->self, fld::noise, 521322, QSTR(68396, "doors/rattle1.wav"));
		// else if (self.ad_locksounds == 2) self.noise = "doors/rattle2.wav";
		break;
	case 2:
		QSETI(G->self, fld::noise, 521328, QSTR(68397, "doors/rattle2.wav"));
		// else if (self.ad_locksounds == 3) self.noise = "doors/rattle6.wav";
		break;
	case 3:
		QSETI(G->self, fld::noise, 521334, QSTR(68398, "doors/rattle6.wav"));
		// else if (self.ad_locksounds == 13) self.noise = "misc/trigger1.wav";
		break;
	case 13:
		QSETI(G->self, fld::noise, 521340, QSTR(56846, "misc/trigger1.wav"));
		// else if (self.ad_locksounds == 14) self.noise = ad_SOUND_EMPTY;
		break;
	case 14:
		QSETI(G->self, fld::noise, 521346, G->ad_SOUND_EMPTY);
		// else if (self.ad_locksounds == 16) self.noise = "misc/secret3.wav";
		break;
	case 16:
		QSETI(G->self, fld::noise, 521352, QSTR(66953, "misc/secret3.wav"));
		// else if (self.ad_locksounds == 21) self.noise = "doors/rattle_tech1.wav";
		break;
	case 21:
		QSETI(G->self, fld::noise, 521358, QSTR(68399, "doors/rattle_tech1.wav"));
		// else if (self.ad_locksounds == 22) self.noise = "doors/rattle_tech2.wav";
		break;
	case 22:
		QSETI(G->self, fld::noise, 521364, QSTR(68400, "doors/rattle_tech2.wav"));
		// else if (self.ad_locksounds == 23) self.noise = "doors/rattle_tech3.wav";
		break;
	case 23:
		QSETI(G->self, fld::noise, 521370, QSTR(68401, "doors/rattle_tech3.wav"));
		// else if (self.ad_locksounds == 24) self.noise = "doors/rattle_tech4.wav";
		break;
	case 24:
		QSETI(G->self, fld::noise, 521376, QSTR(68402, "doors/rattle_tech4.wav"));
		break;
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// precache_sound (self.noise1);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// precache_sound (self.noise2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	// precache_sound (self.noise3);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise3));
	// precache_sound (self.noise4);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise4));
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// self.ad_classtype = ad_CT_FUNCDOOR;
	QSETF(G->self, fld::ad_classtype, 521390, G->ad_CT_FUNCDOOR);
	// self.ad_classgroup = ad_CG_FUNCMOVER;
	QSETF(G->self, fld::ad_classgroup, 521392, G->VR_BAT_MIN_SPEED_);
	// self.ad_bsporigin = ad_TRUE;
	QSETF(G->self, fld::ad_bsporigin, 521394, G->TRUE_);
	// self.mdl = self.model;
	QSETI(G->self, fld::mdl, 521397, E(G->self)->model);
	// ad_SetMovedir ();
	qc::ad_SetMovedir();
	// if (self.speed <=0) self.speed = 100;
	if (E(G->self)->speed <= 0.0f)
	{
		QSETF(G->self, fld::speed, 521403, 100.0f);
	}
	// if (self.yaw_speed <=0) self.yaw_speed = self.speed;
	if (E(G->self)->yaw_speed <= 0.0f)
	{
		QSETF(G->self, fld::yaw_speed, 521409, E(G->self)->speed);
	}
	// if (!self.wait) self.wait = 3;
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 521413, 3.0f);
	}
	// if (!self.lip) self.lip = 8;
	if (!QI(E(G->self)->lip))
	{
		QSETF(G->self, fld::lip, 521417, 8.0f);
	}
	// if (!self.dmg) self.dmg = 2;
	if (!QI(E(G->self)->dmg))
	{
		QSETF(G->self, fld::dmg, 521421, 2.0f);
	}
	// self.state = ad_STATE_BOTTOM;
	QSETF(G->self, fld::state, 521423, G->TRUE_);
	// self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 521425, 0.0f);
	// if (!self.ad_frame_override) self.ad_frame_override = 0;
	if (!QI(E(G->self)->ad_frame_override))
	{
		QSETF(G->self, fld::ad_frame_override, 521429, 0.0f);
	}
	// self.frame = self.ad_frame_override;
	t1 = QCPP_ADDRESS(G->self, fld::frame, 521432);
	QCPP_STOREP(t1, QI(E(G->self)->ad_frame_override));
	// self.items = self.ad_moditems = 0;
	QSETF(G->self, fld::ad_moditems, 521434, 0.0f);
	QSETF(G->self, fld::items, 521436, 0.0f);
	// if (self.spawnflags & ad_DOOR_SILVER_KEY) self.items = ad_IT_KEY1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QSETF(G->self, fld::items, 521442, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
		// else if (self.spawnflags & ad_DOOR_GOLD_KEY) self.items = ad_IT_KEY2;
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QSETF(G->self, fld::items, 521449, G->QVR_VRBITS0_MAINHAND_BUSY_);
		// else if (self.ad_customkey > 0) {
	}
	else if (E(G->self)->ad_customkey > 0.0f)
	{
		// self.items = ad_IT_KEY1 | ad_IT_KEY2;
		QSETF(G->self, fld::items, 521455, 393216.0f);
		// if (self.ad_message2 == "") self.ad_message2 = "You need the custom key";
		if (QCPP_SEQ(E(G->self)->ad_message2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::ad_message2, 521460, QSTR(68403, "You need the custom key"));
		}
		// if (self.ad_customkey == 1) self.ad_moditems = ad_IT_CKEY1;
		switch (qcpp_case(E(G->self)->ad_customkey))
		{
		case 1:
			QSETF(G->self, fld::ad_moditems, 521465, G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
			// else if (self.ad_customkey == 2) self.ad_moditems = ad_IT_CKEY2;
			break;
		case 2:
			QSETF(G->self, fld::ad_moditems, 521471, G->QVR_VRBITS0_HANDSTRACKED_);
			// else if (self.ad_customkey == 3) self.ad_moditems = ad_IT_CKEY3;
			break;
		case 3:
			QSETF(G->self, fld::ad_moditems, 521477, G->FL_FORCEGRABBABLE_);
			// else if (self.ad_customkey == 4) self.ad_moditems = ad_IT_CKEY4;
			break;
		case 4:
			QSETF(G->self, fld::ad_moditems, 521483, G->SPAWNFLAG_SF_SILENT_WAKEUP_);
			// else {
			// dprint("\b[FUNC_DOOR]\b Custom key value not supported\n");
			break;
		default:
			QBUILTIN(qb::dprint, QSTR(68404, "........... Custom key value not supported\n"));
			// self.ad_moditems = self.items = 0;
			QSETF(G->self, fld::items, 521488, 0.0f);
			QSETF(G->self, fld::ad_moditems, 521490, 0.0f);
			// if (self.items > 0) {
			break;
		}
	}
	if (E(G->self)->items > 0.0f)
	{
		// self.wait = -1;  // Work once
		QSETF(G->self, fld::wait, 521495, -1.0f);
		// self.health = 0; // no shoot/damage
		QSETF(G->self, fld::health, 521497, 0.0f);
	}
	// self.solid = ad_SOLID_BSP;
	QSETF(G->self, fld::solid, 521499, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 521501, G->AID_PLASMA_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setsize (self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// self.pos1 = self.origin;
	QSETV3(G->self, fld::pos1, 521514, E(G->self)->origin);
	// self.oldorigin = ad_bmodel_origin(self);
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
	QSETV3(G->self, fld::oldorigin, 521518, QV(OFS_RETURN));
	// if (ad_check_nightmare() == ad_TRUE) { ad_entity_hide(self); return; }
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		qc::ad_entity_hide(G->self);
		QCPP_LEAVE(); return;
	}
	// if (ad_check_coop() == ad_TRUE) { ad_entity_hide(self); return; }
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		qc::ad_entity_hide(G->self);
		QCPP_LEAVE(); return;
	}
	// if (self.items > 0 || self.message != "") self.touch = ad_func_door_touch;
	t0 = E(G->self)->items > 0.0f;
	if (!QI(t0))
	{
		t1 = QI(QCPP_SNE(E(G->self)->message, QSTR(53425, "")));
	}
	if (t0 || QF(t1))
	{
		QSETI(G->self, fld::touch, 521539, G->ad_func_door_touch);
	}
	// self.blocked = ad_func_door_blocked;
	QSETI(G->self, fld::blocked, 521541, G->ad_func_door_blocked);
	// if (ad_CheckZeroVector(self.ad_bbmins)) self.ad_bbmins = '-60 -60 -8';
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_bbmins) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::ad_bbmins, 521547, glm::vec3(-60.0f, -60.0f, -8.0f));
	}
	// if (ad_CheckZeroVector(self.ad_bbmaxs)) self.ad_bbmaxs = '60 60 8';
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_bbmaxs) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::ad_bbmaxs, 521553, glm::vec3(60.0f, 60.0f, 8.0f));
	}
	// if (self.ad_angletarget != "" && self.spawnflags & ad_DOOR_START_OPEN) {
	t0 = QCPP_SNE(E(G->self)->ad_angletarget, QSTR(53425, ""));
	if (QI(t0))
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_));
	}
	if (t0 && QF(t1))
	{
		// dprint("\b[FUNC_DOOR]\b angletarget + start open not supported!\n");
		QBUILTIN(qb::dprint, QSTR(68408, "........... angletarget + start open not supported!\n"));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.height > 0) self.pos2 = self.pos1 + (self.movedir*self.height);
	if (E(G->self)->height > 0.0f)
	{
		v0 = E(G->self)->pos1 + (E(G->self)->movedir * E(G->self)->height);
		QSETV3(G->self, fld::pos2, 521578, v0);
		// else {
		// self.pos2 = self.pos1 + self.movedir*(fabs(self.movedir*self.size) - self.lip);
	}
	else
	{
		v0 = E(G->self)->pos1;
		v1 = E(G->self)->movedir;
		v0 = v0 + (v1 * (qbi::fabs(qdot(E(G->self)->movedir, E(G->self)->size)) - E(G->self)->lip));
		QSETV3(G->self, fld::pos2, 521591, v0);
		// if (self.spawnflags & ad_DOOR_START_OPEN) {
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setorigin (self, self.pos2);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->pos2);
		// self.pos2 = self.pos1;
		QSETV3(G->self, fld::pos2, 521601, E(G->self)->pos1);
		// self.pos1 = self.origin;
		QSETV3(G->self, fld::pos1, 521604, E(G->self)->origin);
	}
	// if (self.health) {
	if (E(G->self)->health != 0.0f)
	{
		// self.max_health = self.health;
		t1 = QCPP_ADDRESS(G->self, fld::max_health, 521610);
		QCPP_STOREP(t1, QI(E(G->self)->health));
		// self.takedamage = ad_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 521612, G->TRUE_);
		// self.ad_th_die = ad_func_door_killed;
		QSETI(G->self, fld::ad_th_die, 521614, G->ad_func_door_killed);
	}
	// if (self.ad_midstart > 0) {
	if (E(G->self)->ad_midstart > 0.0f)
	{
		// if (self.targetname == "") {
		if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
		{
			// dprint("\b[FUNC_DOOR]\b targetname required for midstart!\n");
			QBUILTIN(qb::dprint, QSTR(68409, "........... targetname required for midstart!\n"));
			// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (self.ad_angletarget == "") {
		if (QCPP_SEQ(E(G->self)->ad_angletarget, QSTR(53425, "")))
		{
			// setorigin (self, self.pos2);
			QBUILTIN(qb::setorigin, G->self, E(G->self)->pos2);
			// self.state = ad_STATE_TOP;
			QSETF(G->self, fld::state, 521636, 0.0f);
		}
		// self.use = ad_entity_state_use;
	}
	QSETI(G->self, fld::use, 521638, G->ad_entity_state_use);
	// self.ad_estate_on = ad_func_door_on;
	QSETI(G->self, fld::ad_estate_on, 521640, G->ad_func_door_on);
	// self.ad_estate_off = ad_func_door_off;
	QSETI(G->self, fld::ad_estate_off, 521642, G->ad_func_door_off);
	// self.ad_estate_use = ad_func_door_use;
	QSETI(G->self, fld::ad_estate_use, 521644, G->ad_func_door_use);
	// self.ad_estate_disable = ad_func_door_disable;
	QSETI(G->self, fld::ad_estate_disable, 521646, G->ad_func_door_disable);
	// self.ad_estate_reset = ad_func_door_reset;
	QSETI(G->self, fld::ad_estate_reset, 521648, G->ad_func_door_reset);
	// if (self.targetname != "" && self.ad_estate > 0) {
	t0 = QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""));
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_estate > 0.0f);
	}
	if (t0 && QF(t1))
	{
		// if (self.ad_estate == ad_ESTATE_OFF)
		if (E(G->self)->ad_estate == G->VR_ATT_DAGGER_)
		{
			// self.spawnflags = self.spawnflags | ad_ENT_STARTOFF;
			QSETF(G->self, fld::spawnflags, 521662, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		}
		// else self.ad_estate = ad_ESTATE_ON;
	}
	else
	{
		QSETF(G->self, fld::ad_estate, 521665, G->TRUE_);
		// if (self.ad_switchshadstyle > 0) {
	}
	if (E(G->self)->ad_switchshadstyle > 0.0f)
	{
		// dprint("\n[DOOR] Light style (");
		QBUILTIN(qb::dprint, QSTR(68410, "\n[DOOR] Light style ("));
		// dprint(ftos(self.ad_switchshadstyle));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->ad_switchshadstyle));
		// dprint(")\n\n");
		QBUILTIN(qb::dprint, QSTR(66973, ")\n\n"));
		// lightstyle(self.ad_switchshadstyle, "a");
		QBUILTIN(qb::lightstyle, E(G->self)->ad_switchshadstyle, QSTR(55407, "a"));
	}
	// if (self.spawnflags & ad_DOOR_DONT_LINK) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.owner = self.enemy = self;
		QSETI(G->self, fld::enemy, 521685, G->self);
		QSETI(G->self, fld::owner, 521687, G->self);
		// if (self.ad_angletarget != "") {
		if (QI(QCPP_SNE(E(G->self)->ad_angletarget, QSTR(53425, ""))))
		{
			// self.think = ad_func_door_final_setup;
			QSETI(G->self, fld::think, 521692, G->ad_func_door_final_setup);
			// self.nextthink = self.ltime + 0.1;
			QSETF(G->self, fld::nextthink, 521696, E(G->self)->ltime + 0.100000001f);
			// else ad_func_door_final_setup();
			goto s521707;
		}
		qc::ad_func_door_final_setup();
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = ad_func_door_link;
	QSETI(G->self, fld::think, 521701, G->ad_func_door_link);
	// self.nextthink = self.ltime + 0.1;
	QSETF(G->self, fld::nextthink, 521705, E(G->self)->ltime + 0.100000001f);
	// };
s521707:
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:909
void ad_trigger_doorstate_use ()
{
	QCPP_ENTERF(11043, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// ad_trigger_strs(self.target, self);
	qc::ad_trigger_strs(QI(QF(E(G->self)->target)), G->self);
	// if (self.wait < 0) self.ad_attack_finished = ad_LARGE_TIMER;
	if (E(G->self)->wait < 0.0f)
	{
		QSETF(G->self, fld::ad_attack_finished, 521723, G->ad_LARGE_TIMER);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:922
void ad_trigger_doorstate_delay ()
{
	QCPP_ENTERF(11044, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_ENT_STARTOFF)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_ENT_STARTOFF;
		QSETF(G->self, fld::spawnflags, 521737, E(G->self)->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	// self.ad_estate_use = ad_trigger_counter_use;
	QSETI(G->self, fld::ad_estate_use, 521739, G->ad_trigger_counter_use);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:935
void ad_trigger_doorstate_setup ()
{
	QCPP_ENTERF(11045, 6);
	// self.lefty = ad_FALSE;
	QSETF(G->self, fld::lefty, 521742, 0.0f);
	// self.enemy = find(world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	QSETI(G->self, fld::enemy, 521748, I(OFS_RETURN));
	// while (self.enemy) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!E(G->self)->enemy) break;
		// if (self.enemy.ad_classtype == ad_CT_FUNCDOOR) {
		if (E(E(G->self)->enemy)->ad_classtype == G->ad_CT_FUNCDOOR)
		{
			// if (self.enemy.spawnflags & ad_DOOR_TOGGLE) self.lefty = ad_TRUE;
			if ((float)((int)E(E(G->self)->enemy)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
			{
				QSETF(G->self, fld::lefty, 521761, G->TRUE_);
				// else {
				// dprint("\b[TRIG_DOORSTATE]\b ");
			}
			else
			{
				QBUILTIN(qb::dprint, QSTR(68411, "................ "));
				// dprint(self.enemy.targetname);
				QBUILTIN(qb::dprint, QF(E(E(G->self)->enemy)->targetname));
				// dprint(" missing toggle spawnflag!\n");
				QBUILTIN(qb::dprint, QSTR(68412, " missing toggle spawnflag!\n"));
				// else {
				// dprint("\b[TRIG_DOORSTATE]\b Target ("); dprint(self.target);
			}
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(68413, "................ Target ("));
			QBUILTIN(qb::dprint, QF(E(G->self)->target));
			// dprint(") ("); dprint(self.enemy.classname);
			QBUILTIN(qb::dprint, QSTR(68414, ") ("));
			QBUILTIN(qb::dprint, QF(E(E(G->self)->enemy)->classname));
			// dprint(") Wrong!\n");
			QBUILTIN(qb::dprint, QSTR(67078, ") Wrong!\n"));
			// self.lefty = ad_FALSE;
			QSETF(G->self, fld::lefty, 521783, 0.0f);
			// self.enemy = find(self.enemy, targetname, self.target);
		}
		QBUILTIN(qb::find, QF(E(G->self)->enemy), fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::enemy, 521789, I(OFS_RETURN));
	}
	// }
	// if (self.lefty == ad_FALSE) {
	if (E(G->self)->lefty == G->cVR_OffHand)
	{
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 521804, G->ad_entity_state_use);
	}
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_use = ad_trigger_doorstate_delay;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QSETI(G->self, fld::ad_estate_use, 521810, G->ad_trigger_doorstate_delay);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate_use = ad_trigger_doorstate_use;
	QSETI(G->self, fld::ad_estate_use, 521813, G->ad_trigger_doorstate_use);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_func_doors.qc:981
void ad_trigger_doorstate ()
{
	QCPP_ENTERF(11046, 5);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_classtype = ad_CT_TRIGDOORSTATE;
	QSETF(G->self, fld::ad_classtype, 521816, G->ad_CT_TRIGDOORSTATE);
	// if (self.state < 0 || self.state > 1) self.state = 0;
	t0 = QI(E(G->self)->state < 0.0f);
	if (!t0)
	{
		t1 = E(G->self)->state > 1.0f;
	}
	if (QF(t0) || t1)
	{
		QSETF(G->self, fld::state, 521825, 0.0f);
	}
	// self.delay = self.sounds = 0;
	QSETF(G->self, fld::sounds, 521827, 0.0f);
	QSETF(G->self, fld::delay, 521829, 0.0f);
	// self.message = self.noise = "";
	QSETI(G->self, fld::noise, 521831, QSTR(53425, ""));
	QSETI(G->self, fld::message, 521833, QSTR(53425, ""));
	// self.ad_nodebuginfo = ad_TRUE;
	QSETF(G->self, fld::ad_nodebuginfo, 521835, G->TRUE_);
	// if (self.target == "") {
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		// dprint("\b[TRIG_DOORSTATE]\b Missing target!\n");
		QBUILTIN(qb::dprint, QSTR(68415, "................ Missing target!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.think = ad_trigger_doorstate_setup;
	QSETI(G->self, fld::think, 521856, G->ad_trigger_doorstate_setup);
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 521859, G->time + 0.200000003f);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_EntitiesTouching ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_EntitiesTouching (I(OFS_PARM0), I(OFS_PARM1));
}
void ad_func_door_trigger_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_trigger_touch ();
	QCPP_DONEG();
}
void ad_func_door_spawn_field ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::ad_func_door_spawn_field (QV(OFS_PARM0), QV(OFS_PARM1));
}
void ad_func_door_angletarget ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_angletarget ();
	QCPP_DONEG();
}
void ad_func_door_final_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_final_setup ();
	QCPP_DONEG();
}
void ad_func_door_link ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_link ();
	QCPP_DONEG();
}
void ad_func_door_hit_bottom ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_hit_bottom ();
	QCPP_DONEG();
}
void ad_func_door_go_down ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_go_down ();
	QCPP_DONEG();
}
void ad_func_door_hit_top ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_hit_top ();
	QCPP_DONEG();
}
void ad_func_door_go_up ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_go_up ();
	QCPP_DONEG();
}
void ad_func_door_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_fire ();
	QCPP_DONEG();
}
void ad_func_door_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_use ();
	QCPP_DONEG();
}
void ad_func_door_killed ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_killed ();
	QCPP_DONEG();
}
void ad_func_door_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_touch ();
	QCPP_DONEG();
}
void ad_func_door_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_on ();
	QCPP_DONEG();
}
void ad_func_door_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_off ();
	QCPP_DONEG();
}
void ad_func_door_disable ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_disable ();
	QCPP_DONEG();
}
void ad_func_door_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_reset ();
	QCPP_DONEG();
}
void ad_func_door_blocked ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door_blocked ();
	QCPP_DONEG();
}
void ad_func_door ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_door ();
	QCPP_DONEG();
}
void ad_trigger_doorstate_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_doorstate_use ();
	QCPP_DONEG();
}
void ad_trigger_doorstate_delay ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_doorstate_delay ();
	QCPP_DONEG();
}
void ad_trigger_doorstate_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_doorstate_setup ();
	QCPP_DONEG();
}
void ad_trigger_doorstate ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_doorstate ();
	QCPP_DONEG();
}
} // namespace qct
