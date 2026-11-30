// ad_targets.cpp -- the game code of QuakeC's ad/ad_targets.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
constexpr int state = 529;
constexpr int target = 90;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int ad_attack_finished = 3034;
constexpr int lefty = 471;
constexpr int ad_estate = 3338;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_endstate = 3071;
constexpr int delay = 512;
constexpr int ad_nodebuginfo = 3256;
constexpr int noise1 = 102;
constexpr int noise2 = 103;
constexpr int wait = 511;
constexpr int ad_wait2 = 3058;
constexpr int ad_delay2 = 3059;
constexpr int spawnflags = 89;
constexpr int waitmin = 537;
constexpr int noise4 = 514;
constexpr int noise3 = 104;
constexpr int ad_target2 = 3220;
constexpr int use = 43;
constexpr int ad_estate_use = 3342;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_reset = 3344;
constexpr int ad_targetnumber = 3328;
constexpr int targetname = 91;
constexpr int count = 527;
constexpr int ad_startmsg = 3216;
constexpr int enemy = 75;
constexpr int height = 536;
constexpr int ad_meleeattack = 3453;
constexpr int owner = 95;
constexpr int ad_meleetimer = 3455;
constexpr int ad_estate_on = 3339;
constexpr int ad_spawndelay = 3473;
constexpr int aflag = 517;
constexpr int ad_entattachment = 3261;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int mdl = 496;
constexpr int ad_entactive = 3260;
constexpr int angles = 19;
constexpr int noise = 101;
constexpr int ad_emiteffectnum = 3661;
constexpr int ad_customstyle_string = 3901;
constexpr int style = 461;
constexpr int sounds = 100;
constexpr int message = 99;
constexpr int ad_movespeed = 3089;
constexpr int flags = 76;
constexpr int ad_gibondeath = 3777;
constexpr int takedamage = 59;
constexpr int deadflag = 61;
constexpr int health = 48;
constexpr int ad_oldenemy = 3030;
constexpr int lip = 528;
constexpr int oldorigin = 13;
constexpr int ad_pos3_x = 3075;
constexpr int ad_pos3_y = 3076;
constexpr int ad_pos3_z = 3077;
constexpr int velocity = 16;
constexpr int dmg = 518;
constexpr int angles_y = 20;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
} // namespace fld
namespace qb
{
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int precache_sound = 18;
constexpr int find = 17;
constexpr int ftos = 23;
constexpr int ad_checkextension = 9669;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int particleeffectnum = 9676;
constexpr int lightstyle = 31;
constexpr int makevectors = 2;
constexpr int precache_model = 19;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_targets.qc:74
void ad_trigger_relay_fire ()
{
	QCPP_ENTERF(10928, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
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
	// if (self.spawnflags & ad_TRIG_REPEATTARGET) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (!self.lefty) {
		if (!QI(E(G->self)->lefty))
		{
			// if (self.ad_endstate > 0 && self.state != self.ad_endstate) {
			t0 = E(G->self)->ad_endstate > 0.0f;
			if (QI(t0))
			{
				t1 = E(G->self)->state != E(G->self)->ad_endstate;
			}
			if (t0 && t1)
			{
				// self.state = self.ad_endstate;
				QSETF(G->self, fld::state, 515743, E(G->self)->ad_endstate);
				// if (self.state == ad_TRIG_RELAYSW1) {
				if (E(G->self)->state == G->TRUE_)
				{
					// sound (self, ad_CHAN_BODY, self.noise1, self.volume, ad_ATTN_NORM);
					qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise1)), E(G->self)->volume, G->TRUE_);
					// self.target = self.noise3;
					QSETI(G->self, fld::target, 515755, E(G->self)->noise3);
					// else {
					// sound (self, ad_CHAN_BODY, self.noise2, self.volume, ad_ATTN_NORM);
				}
				else
				{
					qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise2)), E(G->self)->volume, G->TRUE_);
					// self.target = self.noise4;
					QSETI(G->self, fld::target, 515765, E(G->self)->noise4);
					// if (self.target != "") ad_trigger_strs(self.target, self);
				}
				if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
				{
					qc::ad_trigger_strs(QI(QF(E(G->self)->target)), G->self);
				}
				// self.think = ad_SUB_Null;
			}
			QSETI(G->self, fld::think, 515773, G->ad_SUB_Null);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (self.state == ad_TRIG_RELAYSW1) {
		if (E(G->self)->state == G->TRUE_)
		{
			// self.nextthink = time + self.wait + (random() * self.delay);
			t0 = G->time + E(G->self)->wait;
			F(OFS_RETURN) = qbi::random();
			t0 = t0 + (F(OFS_RETURN) * E(G->self)->delay);
			QSETF(G->self, fld::nextthink, 515785, t0);
			// sound (self, ad_CHAN_BODY, self.noise1, self.volume, ad_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise1)), E(G->self)->volume, G->TRUE_);
			// else {
			// self.nextthink = time + self.ad_wait2 + (random() * self.ad_delay2);
		}
		else
		{
			t0 = G->time + E(G->self)->ad_wait2;
			F(OFS_RETURN) = qbi::random();
			t0 = t0 + (F(OFS_RETURN) * E(G->self)->ad_delay2);
			QSETF(G->self, fld::nextthink, 515800, t0);
			// sound (self, ad_CHAN_BODY, self.noise2, self.volume, ad_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->noise2)), E(G->self)->volume, G->TRUE_);
			// self.think = ad_trigger_relay_fire;
		}
		QSETI(G->self, fld::think, 515808, G->ad_trigger_relay_fire);
		// else {
		// if (self.wait < 0) self.ad_attack_finished = time + ad_LARGE_TIMER;
	}
	else
	{
		if (E(G->self)->wait < 0.0f)
		{
			QSETF(G->self, fld::ad_attack_finished, 515815, G->time + G->ad_LARGE_TIMER);
		}
		// if (self.noise != "")
		if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
		{
			// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
		}
		// if (self.spawnflags & ad_TRIG_RANDOMTARGET) {
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (random() < self.waitmin) self.target = self.noise3;
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < E(G->self)->waitmin)
		{
			QSETI(G->self, fld::target, 515835, E(G->self)->noise3);
			// else self.target = self.noise4;
		}
		else
		{
			QSETI(G->self, fld::target, 515839, E(G->self)->noise4);
			// else if (self.spawnflags & ad_TRIG_TOGGLETARGET) {
		}
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.state == ad_TRIG_RELAYSW1) {
		if (E(G->self)->state == G->TRUE_)
		{
			// self.target = self.noise3;
			QSETI(G->self, fld::target, 515850, E(G->self)->noise3);
			// self.state = ad_TRIG_RELAYSW2;
			QSETF(G->self, fld::state, 515852, G->VR_ATT_DAGGER_);
			// else {
			// self.target = self.noise4;
		}
		else
		{
			QSETI(G->self, fld::target, 515856, E(G->self)->noise4);
			// self.state =ad_TRIG_RELAYSW1;
			QSETF(G->self, fld::state, 515858, G->TRUE_);
			// if (self.spawnflags & ad_TRIG_REPEATTARGET) {
		}
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.target != "") ad_trigger_strs(self.target, self);
		if (!QI(QCPP_SNE(E(G->self)->target, QSTR(53425, "")))) goto s515872;
		qc::ad_trigger_strs(QI(QF(E(G->self)->target)), G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// };
s515872:
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:162
void ad_trigger_relay_use ()
{
	QCPP_ENTERF(10929, 4);
	// if (self.spawnflags & ad_TRIG_REPEATTARGET) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.lefty) self.lefty = ad_FALSE;
		if (E(G->self)->lefty != 0.0f)
		{
			QSETF(G->self, fld::lefty, 515880, 0.0f);
			// else self.lefty = ad_TRUE;
		}
		else
		{
			QSETF(G->self, fld::lefty, 515883, G->TRUE_);
			// ad_trigger_relay_fire();
		}
	}
	qc::ad_trigger_relay_fire();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:174
void ad_trigger_relay_off ()
{
	QCPP_ENTERF(10930, 10);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 515887, G->VR_ATT_DAGGER_);
	// self.lefty = ad_FALSE;
	QSETF(G->self, fld::lefty, 515889, 0.0f);
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// sound (self, ad_CHAN_BODY, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:184
void ad_trigger_relay_reset ()
{
	QCPP_ENTERF(10931, 9);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 515904, G->TRUE_);
	// self.state = ad_TRIG_RELAYSW1;
	QSETF(G->self, fld::state, 515906, G->TRUE_);
	// self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 515908, 0.0f);
	// self.lefty = ad_FALSE;
	QSETF(G->self, fld::lefty, 515910, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:193
void ad_trigger_relay ()
{
	QCPP_ENTERF(10932, 5);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_classtype = ad_CT_TRIGRELAY;  // Class type
	QSETF(G->self, fld::ad_classtype, 515913, G->ad_CT_TRIGRELAY);
	// self.ad_classgroup = ad_CG_TARGETS;
	QSETF(G->self, fld::ad_classgroup, 515915, G->ad_CG_TARGETS);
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
	// if (self.targetname == "" && !(self.spawnflags & ad_TRIG_REPEATTARGET)) {
	t0 = QI(QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")));
	if (t0)
	{
		t1 = !(float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_);
	}
	if (QF(t0) && t1)
	{
		// dprint("\b[TRIG_RELAY]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68336, "............ targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_trigger_bmodel_sounds();
	qc::ad_trigger_bmodel_sounds();
	// if (self.state == ad_TRIG_RELAYSW2) self.state = ad_TRIG_RELAYSW2;
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::state, 515945, G->VR_ATT_DAGGER_);
		// else self.state = ad_TRIG_RELAYSW1;
	}
	else
	{
		QSETF(G->self, fld::state, 515948, G->TRUE_);
		// if (self.ad_endstate < ad_TRIG_RELAYSW1) self.ad_endstate = 0;
	}
	if (E(G->self)->ad_endstate < G->TRUE_)
	{
		QSETF(G->self, fld::ad_endstate, 515953, 0.0f);
	}
	// if (self.ad_endstate > ad_TRIG_RELAYSW2) self.ad_endstate = ad_TRIG_RELAYSW2;
	if (E(G->self)->ad_endstate > G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::ad_endstate, 515958, G->VR_ATT_DAGGER_);
	}
	// if (self.delay <= 0) self.delay = 0;
	if (E(G->self)->delay <= 0.0f)
	{
		QSETF(G->self, fld::delay, 515963, 0.0f);
	}
	// if (self.cnt > 0) self.delay = self.delay + random()*self.cnt;
	if (E(G->self)->cnt > 0.0f)
	{
		t0 = QI(E(G->self)->delay);
		F(OFS_RETURN) = qbi::random();
		t0 = QI(QF(t0) + (F(OFS_RETURN) * E(G->self)->cnt));
		QSETF(G->self, fld::delay, 515973, QF(t0));
	}
	// if (self.spawnflags & ad_TRIG_REPEATTARGET) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.lefty = ad_FALSE;
		QSETF(G->self, fld::lefty, 515979, 0.0f);
		// self.ad_nodebuginfo = ad_TRUE;
		QSETF(G->self, fld::ad_nodebuginfo, 515981, G->TRUE_);
		// if (self.noise1 == "") self.noise1 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise1, 515986, G->ad_SOUND_EMPTY);
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
		{
			QSETI(G->self, fld::noise2, 515991, G->ad_SOUND_EMPTY);
		}
		// precache_sound (self.noise1);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
		// precache_sound (self.noise2);
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
		// if (self.wait < 0) self.wait = 0;
		if (E(G->self)->wait < 0.0f)
		{
			QSETF(G->self, fld::wait, 516000, 0.0f);
		}
		// if (self.ad_wait2 <= 0) self.ad_wait2 = self.wait;
		if (E(G->self)->ad_wait2 <= 0.0f)
		{
			QSETF(G->self, fld::ad_wait2, 516006, E(G->self)->wait);
		}
		// if (self.ad_delay2 <= 0) self.ad_delay2 = self.delay;
		if (E(G->self)->ad_delay2 <= 0.0f)
		{
			QSETF(G->self, fld::ad_delay2, 516012, E(G->self)->delay);
		}
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_TRIG_RANDOMTARGET);
		t0 = QI(E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_));
		QSETF(G->self, fld::spawnflags, 516018, QF(t0));
		// self.spawnflags = self.spawnflags | ad_TRIG_TOGGLETARGET;
		QSETF(G->self, fld::spawnflags, 516022, (float)((int)E(G->self)->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// if (self.spawnflags & ad_TRIG_RANDOMTARGET || self.spawnflags & ad_TRIG_TOGGLETARGET) {
	t0 = QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_));
	t1 = QF(t0) != 0.0f;
	if (!QI(t1))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (QF(t0) || t1)
	{
		// if (self.waitmin <= 0 || self.waitmin >= 1) self.waitmin = 0.5;
		t0 = QI(E(G->self)->waitmin <= 0.0f);
		if (!t0)
		{
			t1 = E(G->self)->waitmin >= 1.0f;
		}
		if (QF(t0) || t1)
		{
			QSETF(G->self, fld::waitmin, 516039, 0.5f);
		}
		// self.noise3 = self.noise4 = "";
		QSETI(G->self, fld::noise4, 516041, QSTR(53425, ""));
		QSETI(G->self, fld::noise3, 516043, QSTR(53425, ""));
		// if (self.target != "") self.noise3 = self.target;
		if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
		{
			QSETI(G->self, fld::noise3, 516049, E(G->self)->target);
		}
		// if (self.ad_target2 != "") self.noise4 = self.ad_target2;
		if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
		{
			QSETI(G->self, fld::noise4, 516055, E(G->self)->ad_target2);
			// else self.noise4 = self.noise3;
		}
		else
		{
			QSETI(G->self, fld::noise4, 516059, E(G->self)->noise3);
			// self.target = self.ad_target2 = "";
		}
		QSETI(G->self, fld::ad_target2, 516061, QSTR(53425, ""));
		QSETI(G->self, fld::target, 516063, QSTR(53425, ""));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 516068, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_relay_use;
	QSETI(G->self, fld::ad_estate_use, 516070, G->ad_trigger_relay_use);
	// self.ad_estate_off = ad_trigger_relay_off;
	QSETI(G->self, fld::ad_estate_off, 516072, G->ad_trigger_relay_off);
	// self.ad_estate_reset = ad_trigger_relay_reset;
	QSETI(G->self, fld::ad_estate_reset, 516074, G->ad_trigger_relay_reset);
	// if (self.spawnflags & ad_TRIG_RELAYSTARTDIS) self.ad_estate = ad_ESTATE_DISABLE;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETF(G->self, fld::ad_estate, 516080, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.spawnflags & ad_TRIG_REPEATTARGET && self.targetname == "")
	t0 = QI((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_));
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = QCPP_SEQ(E(G->self)->targetname, QSTR(53425, ""));
	}
	if (QF(t0) && t1)
	{
		// self.ad_estate_use();
		QCALLD(E(G->self)->ad_estate_use);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 516094, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:307
void ad_trigger_counter_updateno ()
{
	QCPP_ENTERF(10933, 3);
	int ad_tdfind, ad_tself, ad_tother, t0;
	// if (self.ad_counttarget == "") return;
	if (QCPP_SEQ(E(G->self)->ad_counttarget, QSTR(53425, "")))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.lip >= 0) self.ad_targetnumber = self.height - self.count;
	if (E(G->self)->lip >= 0.0f)
	{
		t0 = QI(E(G->self)->height - E(G->self)->count);
		QSETF(G->self, fld::ad_targetnumber, 516107, QF(t0));
		// else self.ad_targetnumber = self.count;
	}
	else
	{
		QSETF(G->self, fld::ad_targetnumber, 516111, E(G->self)->count);
		// ad_tdfind = find(world, targetname, self.ad_counttarget);
	}
	ad_tdfind = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_counttarget));
	// if (ad_tdfind.ad_classtype == ad_CT_TARGETNUMBER) {
	if (E(ad_tdfind)->ad_classtype == G->ad_CT_TARGETNUMBER)
	{
		// ad_tself = self; ad_tother = other;
		ad_tself = G->self;
		ad_tother = G->other;
		// self = ad_tdfind; other = ad_tself;
		G->self = ad_tdfind;
		G->other = ad_tself;
		// self.use();
		QCALLD(E(G->self)->use);
		// self = ad_tself; other = ad_tother;
		G->self = ad_tself;
		G->other = ad_tother;
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:325
void ad_trigger_counter_reset ()
{
	QCPP_ENTERF(10934, 4);
	// self.count = self.height;
	QSETF(G->self, fld::count, 516131, E(G->self)->height);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:332
void ad_trigger_counter_use ()
{
	QCPP_ENTERF(10935, 4);
	float t0;
	int t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_startmsg != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_startmsg, QSTR(53425, ""))))
	{
		// ad_centerprint (ad_activator, self.ad_startmsg);
		qc::ad_centerprint(G->ad_activator, QI(QF(E(G->self)->ad_startmsg)));
		// self.ad_startmsg = "";
		QSETI(G->self, fld::ad_startmsg, 516145, QSTR(53425, ""));
		// self.nextthink = time + self.wait;
		QSETF(G->self, fld::nextthink, 516149, G->time + E(G->self)->wait);
		// self.think = self.ad_estate_use;
		QSETI(G->self, fld::think, 516152, E(G->self)->ad_estate_use);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.count = self.count - 1;
	QSETF(G->self, fld::count, 516157, E(G->self)->count - 1.0f);
	// if (self.count < 0) return;
	if (E(G->self)->count < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_trigger_counter_updateno();
	qc::ad_trigger_counter_updateno();
	// if (self.count > 0) {
	if (E(G->self)->count > 0.0f)
	{
		// if (ad_activator.flags & ad_FL_CLIENT && !(self.spawnflags & ad_TRIG_COUNTNOMESSAGE) ) {
		t0 = (float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_);
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI(!(float)((int)E(G->self)->spawnflags & (int)G->TRUE_));
		}
		if (t0 && QF(t1))
		{
			// if (self.count >= 4) {
			if (E(G->self)->count >= 4.0f)
			{
				// if (self.spawnflags & ad_TRIG_COUNTEXACTNO)
				if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
				{
					// ad_centerprint3 (ad_activator, "Only ", ftos(self.count), " more to go...");
					QBUILTIN(qb::ftos, E(G->self)->count);
					qc::ad_centerprint3(G->ad_activator, QSTR(68337, "Only "), QI(F(OFS_RETURN)), QSTR(68338, " more to go..."));
					// else ad_centerprint (ad_activator, "There are more to go...");
					goto s516212;
				}
				qc::ad_centerprint(G->ad_activator, QSTR(56849, "There are more to go..."));
				// return;
				QCPP_LEAVE(); return;
			}
			// else if (self.count == 3) ad_centerprint (ad_activator, "Only 3 more to go...");
			if (E(G->self)->count == 3.0f)
			{
				qc::ad_centerprint(G->ad_activator, QSTR(56850, "Only 3 more to go..."));
				// return;
				QCPP_LEAVE(); return;
			}
			// else if (self.count == 2) ad_centerprint (ad_activator, "Only 2 more to go...");
			if (E(G->self)->count == 2.0f)
			{
				qc::ad_centerprint(G->ad_activator, QSTR(56851, "Only 2 more to go..."));
				// return;
				QCPP_LEAVE(); return;
			}
			// else ad_centerprint (ad_activator, "Only 1 more to go...");
			qc::ad_centerprint(G->ad_activator, QSTR(56852, "Only 1 more to go..."));
		}
		// return;
s516212:
		QCPP_LEAVE(); return;
	}
	// if (ad_activator.flags & ad_FL_CLIENT) {
	if ((float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.ad_message2 != "") ad_centerprint(ad_activator, self.ad_message2);
		if (QI(QCPP_SNE(E(G->self)->ad_message2, QSTR(53425, ""))))
		{
			qc::ad_centerprint(G->ad_activator, QI(QF(E(G->self)->ad_message2)));
			// else if ( !(self.spawnflags & ad_TRIG_COUNTNOMESSAGE) )
		}
		else if (!QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_)))
		{
			// ad_centerprint(ad_activator, "Sequence completed!");
			qc::ad_centerprint(G->ad_activator, QSTR(56853, "Sequence completed!"));
		}
		// if (self.noise != "") sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	}
	if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// self.enemy = ad_activator;
	QSETI(G->self, fld::enemy, 516239, G->ad_activator);
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:386
void ad_trigger_counter_delay ()
{
	QCPP_ENTERF(10936, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_ENT_STARTOFF)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_ENT_STARTOFF;
		QSETF(G->self, fld::spawnflags, 516254, E(G->self)->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	// self.ad_estate_use = ad_trigger_counter_use;
	QSETI(G->self, fld::ad_estate_use, 516256, G->ad_trigger_counter_use);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:399
void ad_trigger_counter_setup ()
{
	QCPP_ENTERF(10937, 1);
	// ad_trigger_counter_updateno();
	QCPP_CALL(516259, 0, qct::ad_trigger_counter_updateno);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:406
void ad_trigger_counter ()
{
	QCPP_ENTERF(10938, 5);
	int t0;
	// self.ad_classtype = ad_CT_TRIGCOUNT;
	QSETF(G->self, fld::ad_classtype, 516261, G->ad_CT_TRIGCOUNT);
	// self.ad_classgroup = ad_CG_TARGETS;
	QSETF(G->self, fld::ad_classgroup, 516263, G->ad_CG_TARGETS);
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
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[COUNTER]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68339, "......... targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_trigger_bmodel_sounds();   // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// if (!self.count) self.count = 2; // default count
	if (!QI(E(G->self)->count))
	{
		QSETF(G->self, fld::count, 516287, 2.0f);
	}
	// self.height = self.count;   // Save for later, reset
	QSETF(G->self, fld::height, 516290, E(G->self)->count);
	// if (self.wait <= 0) self.wait = 2; // Default pre-message time
	if (E(G->self)->wait <= 0.0f)
	{
		QSETF(G->self, fld::wait, 516295, 2.0f);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 516300, G->ad_entity_state_use);
	}
	// self.ad_estate_reset = ad_trigger_counter_reset;
	QSETI(G->self, fld::ad_estate_reset, 516302, G->ad_trigger_counter_reset);
	// if (!self.ad_estate) self.ad_estate = ad_ESTATE_ON;
	if (!QI(E(G->self)->ad_estate))
	{
		QSETF(G->self, fld::ad_estate, 516306, G->TRUE_);
	}
	// if (self.spawnflags & ad_TRIG_COUNTSTARTDIS) self.ad_estate = ad_ESTATE_DISABLE;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETF(G->self, fld::ad_estate, 516312, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_use = ad_trigger_counter_delay;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QSETI(G->self, fld::ad_estate_use, 516318, G->ad_trigger_counter_delay);
		// else self.ad_estate_use = ad_trigger_counter_use;
	}
	else
	{
		QSETI(G->self, fld::ad_estate_use, 516321, G->ad_trigger_counter_use);
		// self.think = ad_trigger_counter_setup;
	}
	QSETI(G->self, fld::think, 516323, G->ad_trigger_counter_setup);
	// self.nextthink = time + 0.5 + random();
	t0 = QI(G->time + 0.5f);
	t0 = QI(QF(t0) + qbi::random());
	QSETF(G->self, fld::nextthink, 516328, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:470
void ad_trigger_timer_updateno (float ad_tvalue, int ad_tdstr)
{
	QCPP_ENTERF(10939, 2);
	int ad_tdfind, ad_tself, ad_tother;
	// if (ad_tdstr == "") return;
	if (QCPP_SEQ(ad_tdstr, QSTR(53425, "")))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_targetnumber = ad_tvalue;
	QSETF(G->self, fld::ad_targetnumber, 516334, ad_tvalue);
	// ad_tdfind = find(world, targetname, ad_tdstr);
	ad_tdfind = QBUILTINI(qb::find, G->world, fld::targetname, ad_tdstr);
	// if (ad_tdfind.ad_classtype == ad_CT_TARGETNUMBER) {
	if (E(ad_tdfind)->ad_classtype == G->ad_CT_TARGETNUMBER)
	{
		// ad_tself = self; ad_tother = other;
		ad_tself = G->self;
		ad_tother = G->other;
		// self = ad_tdfind; other = ad_tself;
		G->self = ad_tdfind;
		G->other = ad_tself;
		// self.use();
		QCALLD(E(G->self)->use);
		// self = ad_tself; other = ad_tother;
		G->self = ad_tself;
		G->other = ad_tother;
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:486
void ad_trigger_timer_think ()
{
	QCPP_ENTERF(10940, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_OFF) return;
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = time - self.count;
	QSETF(G->self, fld::ad_attack_finished, 516364, G->time - E(G->self)->count);
	// ad_trigger_timer_updateno(self.ad_attack_finished, self.ad_timertarget);
	qc::ad_trigger_timer_updateno(E(G->self)->ad_attack_finished, QI(QF(E(G->self)->ad_timertarget)));
	// self.think = ad_trigger_timer_think;
	QSETI(G->self, fld::think, 516369, G->ad_trigger_timer_think);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 516372, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:499
void ad_trigger_timer_use ()
{
	QCPP_ENTERF(10941, 3);
	float t0;
	int t1;
	// if (self.ad_meleetimer > time) { self.ad_meleeattack = ad_TRUE; return; }
	if (E(G->self)->ad_meleetimer > G->time)
	{
		QSETF(G->self, fld::ad_meleeattack, 516378, G->TRUE_);
		QCPP_LEAVE(); return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_OFF) {
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// self.state = ad_STATE_ON;
		QSETF(G->self, fld::state, 516389, G->TRUE_);
		// self.count = time;
		QSETF(G->self, fld::count, 516391, G->time);
		// self.ad_attack_finished = 0;
		QSETF(G->self, fld::ad_attack_finished, 516393, 0.0f);
		// if (ad_activator.flags & ad_FL_CLIENT) self.owner = ad_activator;
		if ((float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			QSETI(G->self, fld::owner, 516399, G->ad_activator);
			// else self.owner = ad_client_ent;
		}
		else
		{
			QSETI(G->self, fld::owner, 516402, G->ad_client_ent);
			// if (self.ad_startmsg != "" ) ad_centerprint(self.owner, self.ad_startmsg);
		}
		if (QI(QCPP_SNE(E(G->self)->ad_startmsg, QSTR(53425, ""))))
		{
			qc::ad_centerprint(QI(QF(E(G->self)->owner)), QI(QF(E(G->self)->ad_startmsg)));
		}
		// if (self.ad_timertarget != "") ad_trigger_timer_think();
		if (!QI(QCPP_SNE(E(G->self)->ad_timertarget, QSTR(53425, "")))) goto s516474;
		qc::ad_trigger_timer_think();
		// };
		QCPP_LEAVE(); return;
	}
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 516415, G->VR_ATT_DAGGER_);
	// self.ad_attack_finished = time - self.count;
	t1 = QCPP_ADDRESS(G->self, fld::ad_attack_finished, 516419);
	QCPP_STOREP(t1, QI(G->time - E(G->self)->count));
	// ad_trigger_timer_updateno(self.ad_attack_finished, self.ad_timertarget);
	qc::ad_trigger_timer_updateno(E(G->self)->ad_attack_finished, QI(QF(E(G->self)->ad_timertarget)));
	// if (ad_activator.flags & ad_FL_CLIENT) self.owner = ad_activator;
	if ((float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		QSETI(G->self, fld::owner, 516428, G->ad_activator);
		// else self.owner = ad_client_ent;
	}
	else
	{
		QSETI(G->self, fld::owner, 516431, G->ad_client_ent);
		// if (self.message != "") ad_centerprint(self.owner, self.message);
	}
	if (QI(QCPP_SNE(E(G->self)->message, QSTR(53425, ""))))
	{
		qc::ad_centerprint(QI(QF(E(G->self)->owner)), QI(QF(E(G->self)->message)));
	}
	// if (self.waitmin > 0 && self.ad_attack_finished <= self.waitmin)
	t0 = E(G->self)->waitmin > 0.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_attack_finished <= E(G->self)->waitmin);
	}
	if (t0 && QF(t1))
	{
		// ad_trigger_strs(self.target, self.owner);
		qc::ad_trigger_strs(QI(QF(E(G->self)->target)), QI(QF(E(G->self)->owner)));
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_waitmin2 > 0 && self.ad_attack_finished <= self.ad_waitmin2)
	t0 = E(G->self)->ad_waitmin2 > 0.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_attack_finished <= E(G->self)->ad_waitmin2);
	}
	if (t0 && QF(t1))
	{
		// ad_trigger_strs(self.ad_target2, self.owner);
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_target2)), QI(QF(E(G->self)->owner)));
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_waitmin3 > 0 && self.ad_attack_finished <= self.ad_waitmin3)
	t0 = E(G->self)->ad_waitmin3 > 0.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_attack_finished <= E(G->self)->ad_waitmin3);
	}
	if (t0 && QF(t1))
	{
		// ad_trigger_strs(self.ad_target3, self.owner);
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_target3)), QI(QF(E(G->self)->owner)));
	}
	// };
s516474:
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:542
void ad_trigger_timer_delay ()
{
	QCPP_ENTERF(10942, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_ENT_STARTOFF)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_ENT_STARTOFF;
		QSETF(G->self, fld::spawnflags, 516486, E(G->self)->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	// self.ad_estate_use = ad_trigger_timer_use;
	QSETI(G->self, fld::ad_estate_use, 516488, G->ad_trigger_timer_use);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:555
void ad_trigger_timer_off ()
{
	QCPP_ENTERF(10943, 7);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 516491, G->VR_ATT_DAGGER_);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 516493, G->VR_ATT_DAGGER_);
	// ad_trigger_timer_updateno(0, self.ad_timertarget);
	qc::ad_trigger_timer_updateno(0.0f, QI(QF(E(G->self)->ad_timertarget)));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:564
void ad_trigger_timer_on ()
{
	QCPP_ENTERF(10944, 7);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 516499, G->TRUE_);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 516501, G->VR_ATT_DAGGER_);
	// ad_trigger_timer_updateno(0, self.ad_timertarget);
	qc::ad_trigger_timer_updateno(0.0f, QI(QF(E(G->self)->ad_timertarget)));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:573
void ad_trigger_timer_setup ()
{
	QCPP_ENTERF(10945, 5);
	// self.ad_meleetimer = 0;
	QSETF(G->self, fld::ad_meleetimer, 516507, 0.0f);
	// ad_trigger_timer_updateno(self.waitmin, self.noise);
	qc::ad_trigger_timer_updateno(E(G->self)->waitmin, QI(QF(E(G->self)->noise)));
	// ad_trigger_timer_updateno(self.ad_waitmin2, self.noise2);
	qc::ad_trigger_timer_updateno(E(G->self)->ad_waitmin2, QI(QF(E(G->self)->noise2)));
	// ad_trigger_timer_updateno(self.ad_waitmin3, self.noise3);
	qc::ad_trigger_timer_updateno(E(G->self)->ad_waitmin3, QI(QF(E(G->self)->noise3)));
	// if (self.ad_meleeattack == ad_TRUE) ad_trigger_timer_use();
	if (E(G->self)->ad_meleeattack == G->TRUE_)
	{
		qc::ad_trigger_timer_use();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:586
void ad_trigger_timer ()
{
	QCPP_ENTERF(10946, 5);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t2 = F(86476); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_classtype = ad_CT_TRIGTIMER;
	QSETF(G->self, fld::ad_classtype, 516523, G->ad_CT_TRIGTIMER);
	// self.ad_classgroup = ad_CG_TARGETS;
	QSETF(G->self, fld::ad_classgroup, 516525, G->ad_CG_TARGETS);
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
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[TIMER]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68340, "....... targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.target == "") {
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		// dprint("\b[TIMER]\b 1st event not defined!\n");
		QBUILTIN(qb::dprint, QSTR(68341, "....... 1st event not defined!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.waitmin <= 0) self.waitmin = 1;
	if (E(G->self)->waitmin <= 0.0f)
	{
		QSETF(G->self, fld::waitmin, 516560, 1.0f);
	}
	// if ((self.ad_waitmin2 > 0 && self.ad_waitmin2 <= self.waitmin) ||
	t0 = QI(E(G->self)->ad_waitmin2 > 0.0f);
	if (t0)
	{
		t2 = E(G->self)->waitmin;
		t1 = E(G->self)->ad_waitmin2 <= t2;
	}
	t0 = QI(QF(t0) && t1);
	if (!t0)
	{
		// (self.ad_waitmin3 > 0 && self.ad_waitmin3 <= self.waitmin) ||
		t1 = E(G->self)->ad_waitmin3 > 0.0f && E(G->self)->ad_waitmin3 <= E(G->self)->waitmin;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		// (self.ad_waitmin3 > 0 && self.ad_waitmin3 <= self.ad_waitmin2) ) {
		t1 = E(G->self)->ad_waitmin3 > 0.0f && E(G->self)->ad_waitmin3 <= E(G->self)->ad_waitmin2;
	}
	if (QF(t0) || t1)
	{
		// dprint("\b[TIMER]\b Event times out of sync!\n");
		QBUILTIN(qb::dprint, QSTR(68342, "....... Event times out of sync!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 516596, G->VR_ATT_DAGGER_);
	// self.ad_nodebuginfo = ad_TRUE;
	QSETF(G->self, fld::ad_nodebuginfo, 516598, G->TRUE_);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 516603, G->ad_entity_state_use);
	}
	// if (self.spawnflags & ad_TRIG_COUNTSTARTDIS) self.ad_estate = ad_ESTATE_DISABLE;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETF(G->self, fld::ad_estate, 516609, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate = ad_ESTATE_OFF;
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QSETF(G->self, fld::ad_estate, 516616, G->VR_ATT_DAGGER_);
		// else self.ad_estate = ad_ESTATE_ON;
	}
	else
	{
		QSETF(G->self, fld::ad_estate, 516619, G->TRUE_);
		// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_use = ad_trigger_timer_delay;
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QSETI(G->self, fld::ad_estate_use, 516625, G->ad_trigger_timer_delay);
		// else self.ad_estate_use = ad_trigger_timer_use;
	}
	else
	{
		QSETI(G->self, fld::ad_estate_use, 516628, G->ad_trigger_timer_use);
		// self.ad_estate_on = ad_trigger_timer_on;
	}
	QSETI(G->self, fld::ad_estate_on, 516630, G->ad_trigger_timer_on);
	// self.ad_estate_off = ad_trigger_timer_off;
	QSETI(G->self, fld::ad_estate_off, 516632, G->ad_trigger_timer_off);
	// self.ad_estate_reset = ad_trigger_timer_on;
	QSETI(G->self, fld::ad_estate_reset, 516634, G->ad_trigger_timer_on);
	// if (self.ad_spawndelay < 0.1) self.ad_spawndelay = 0.5;
	if (E(G->self)->ad_spawndelay < 0.100000001f)
	{
		QSETF(G->self, fld::ad_spawndelay, 516639, 0.5f);
	}
	// self.ad_meleetimer = time + self.ad_spawndelay;
	QSETF(G->self, fld::ad_meleetimer, 516643, G->time + E(G->self)->ad_spawndelay);
	// self.think = ad_trigger_timer_setup;
	QSETI(G->self, fld::think, 516645, G->ad_trigger_timer_setup);
	// self.nextthink = self.ad_meleetimer;
	QSETF(G->self, fld::nextthink, 516648, E(G->self)->ad_meleetimer);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:669
void ad_trigger_engine_fire ()
{
	QCPP_ENTERF(10947, 8);
	int t0;
	// self.aflag = ad_FALSE;
	QSETF(G->self, fld::aflag, 516651, 0.0f);
	// if (self.spawnflags & ad_TRIG_ENGFITZ && ad_engine == ad_ENG_FITZ) self.aflag = ad_TRUE;
	t0 = QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_));
	if (QF(t0) && (G->ad_engine == G->TRUE_))
	{
		QSETF(G->self, fld::aflag, 516659, G->TRUE_);
		// else if (self.spawnflags & ad_TRIG_ENGDP && ad_engine == ad_ENG_DPEXT) self.aflag = ad_TRUE;
	}
	else
	{
		t0 = QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_));
		if (QF(t0) && (G->ad_engine == G->VR_ATT_DAGGER_))
		{
			QSETF(G->self, fld::aflag, 516668, G->TRUE_);
			// else if (self.spawnflags & ad_TRIG_ENGFTE && ad_engine == ad_ENG_DPEXT) {
		}
		else
		{
			t0 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
			if (QF(t0) && (G->ad_engine == G->VR_ATT_DAGGER_))
			{
				// if (ad_checkextension("FTE_SV_POINTPARTICLES")) self.aflag = ad_TRUE;
				t0 = QI(QBUILTINF(qb::ad_checkextension, QSTR(67286, "FTE_SV_POINTPARTICLES")) != 0.0f);
				if (t0)
				{
					QSETF(G->self, fld::aflag, 516681, G->TRUE_);
				}
				// if (self.aflag == ad_TRUE) {
			}
		}
	}
	if (E(G->self)->aflag == G->TRUE_)
	{
		// if (self.spawnflags & ad_TRIG_ENGRAIN && !ad_ext_dprain) self.aflag = ad_FALSE;
		t0 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		if (QF(t0) && (!G->ad_ext_dprain))
		{
			QSETF(G->self, fld::aflag, 516692, 0.0f);
		}
		// if (self.spawnflags & ad_TRIG_ENGSNOW && !ad_ext_dpsnow) self.aflag = ad_FALSE;
		t0 = QI((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_));
		if (QF(t0) && (!G->ad_ext_dpsnow))
		{
			QSETF(G->self, fld::aflag, 516700, 0.0f);
		}
		// if (self.spawnflags & (ad_TRIG_ENGRAIN | ad_TRIG_ENGSNOW)) {
		if ((float)((int)E(G->self)->spawnflags & (int)48.0f) != 0.0f)
		{
			// if (ad_query_weathersystem() == ad_FALSE) self.aflag = ad_FALSE;
			F(OFS_RETURN) = qc::ad_query_weathersystem();
			if (F(OFS_RETURN) == G->cVR_OffHand)
			{
				QSETF(G->self, fld::aflag, 516709, 0.0f);
			}
			// if (self.aflag == ad_TRUE) {
		}
		if (E(G->self)->aflag == G->TRUE_)
		{
			// if (self.wait < 0) {
			if (E(G->self)->wait < 0.0f)
			{
				// self.ad_attack_finished = ad_LARGE_TIMER;
				QSETF(G->self, fld::ad_attack_finished, 516717, G->ad_LARGE_TIMER);
				// self.ad_estate = ad_ESTATE_OFF;
				QSETF(G->self, fld::ad_estate, 516719, G->VR_ATT_DAGGER_);
				// else self.ad_attack_finished = time + self.waitmin;
			}
			else
			{
				QSETF(G->self, fld::ad_attack_finished, 516724, G->time + E(G->self)->waitmin);
				// if (self.target != "") ad_trigger_strs(self.target, self.ad_bmodel_act);
			}
			if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
			{
				qc::ad_trigger_strs(QI(QF(E(G->self)->target)), QI(QF(E(G->self)->ad_bmodel_act)));
			}
			// };
		}
	}
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:711
void ad_trigger_engine_use ()
{
	QCPP_ENTERF(10948, 4);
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
	// if (self.delay > 0) {
	if (E(G->self)->delay > 0.0f)
	{
		// self.think = ad_trigger_engine_fire;
		QSETI(G->self, fld::think, 516745, G->ad_trigger_engine_fire);
		// self.nextthink = time + self.delay;
		QSETF(G->self, fld::nextthink, 516749, G->time + E(G->self)->delay);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_trigger_engine_fire();
	qc::ad_trigger_engine_fire();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:725
void ad_trigger_engine ()
{
	QCPP_ENTERF(10949, 5);
	// self.ad_classtype = ad_CR_TRIGENG;
	QSETF(G->self, fld::ad_classtype, 516754, G->ad_CR_TRIGENG);
	// self.ad_classgroup = ad_CG_TARGETS;
	QSETF(G->self, fld::ad_classgroup, 516756, G->ad_CG_TARGETS);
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
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[TRIG_ENG]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68343, ".......... targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.waitmin <= 0) self.waitmin = 1;
	if (E(G->self)->waitmin <= 0.0f)
	{
		QSETF(G->self, fld::waitmin, 516780, 1.0f);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 516785, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_engine_use;
	QSETI(G->self, fld::ad_estate_use, 516787, G->ad_trigger_engine_use);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 516789, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:765
void ad_trigger_playerparticles_use ()
{
	QCPP_ENTERF(10950, 4);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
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
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (!ad_ext_ftepart) return;
	if (!QI(G->ad_ext_ftepart))
	{
		QCPP_LEAVE(); return;
	}
	// self.enemy = other;
	QSETI(G->self, fld::enemy, 516807, G->other);
	// if (!self.enemy.ad_entattachment) {
	if (!E(E(G->self)->enemy)->ad_entattachment)
	{
		// self.enemy.ad_entattachment = spawn();
		t0 = QF(E(G->self)->enemy);
		QBUILTIN(qb::spawn);
		QSETI(QI(t0), fld::ad_entattachment, 516814, I(OFS_RETURN));
		// self.enemy.ad_entattachment.owner = self;
		QSETI(E(E(G->self)->enemy)->ad_entattachment, fld::owner, 516818, G->self);
		// self.enemy.ad_entattachment.solid = ad_SOLID_NOT;
		QSETF(E(E(G->self)->enemy)->ad_entattachment, fld::solid, 516822, 0.0f);
		// self.enemy.ad_entattachment.movetype = ad_MOVETYPE_NOCLIP;
		QSETF(E(E(G->self)->enemy)->ad_entattachment, fld::movetype, 516826, G->FL_CLIENT_);
		// self.enemy.ad_entattachment.mdl = ad_MODEL_EMPTY;
		QSETI(E(E(G->self)->enemy)->ad_entattachment, fld::mdl, 516830, G->ad_MODEL_EMPTY);
		// setmodel(self.enemy.ad_entattachment, self.enemy.ad_entattachment.mdl);
		QBUILTIN(qb::setmodel, QF(E(E(G->self)->enemy)->ad_entattachment), QF(E(E(E(G->self)->enemy)->ad_entattachment)->mdl));
		// setorigin(self.enemy.ad_entattachment, self.enemy.origin);
		t1 = E(G->self)->enemy;
		QBUILTIN(qb::setorigin, QF(E(E(G->self)->enemy)->ad_entattachment), E(t1)->origin);
		// setsize(self.enemy.ad_entattachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, QF(E(E(G->self)->enemy)->ad_entattachment), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	}
	// if (self.state == ad_TRUE || self.enemy.ad_entactive == ad_FALSE) {
	t0 = E(G->self)->state == G->TRUE_;
	if (!QI(t0))
	{
		t1 = QI(E(E(G->self)->enemy)->ad_entactive == G->cVR_OffHand);
	}
	if (t0 || QF(t1))
	{
		// self.enemy.ad_entactive = ad_TRUE;
		QSETF(E(G->self)->enemy, fld::ad_entactive, 516857, G->TRUE_);
		// self.enemy.ad_entattachment.angles = self.mangle;
		QSETV3(E(E(G->self)->enemy)->ad_entattachment, fld::angles, 516862, E(G->self)->mangle);
		// self.enemy.ad_entattachment.noise = self.noise;
		QSETI(E(E(G->self)->enemy)->ad_entattachment, fld::noise, 516867, E(G->self)->noise);
		// self.enemy.ad_entattachment.ad_emiteffectnum = particleeffectnum(self.noise);
		t0 = QF(E(E(G->self)->enemy)->ad_entattachment);
		QBUILTIN(qb::particleeffectnum, QF(E(G->self)->noise));
		QSETF(QI(t0), fld::ad_emiteffectnum, 516873, F(OFS_RETURN));
		// else {
		// self.enemy.ad_entactive = ad_FALSE;
	}
	else
	{
		QSETF(E(G->self)->enemy, fld::ad_entactive, 516877, 0.0f);
		// self.ad_entattachment.ad_emiteffectnum = particleeffectnum("");
		t0 = QF(E(G->self)->ad_entattachment);
		QBUILTIN(qb::particleeffectnum, QSTR(53425, ""));
		QSETF(QI(t0), fld::ad_emiteffectnum, 516882, F(OFS_RETURN));
		// if (self.target != "") ad_trigger_strs(self.target, self.enemy);
	}
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->target)), QI(QF(E(G->self)->enemy)));
	}
	// if (self.wait < 0) {
	if (E(G->self)->wait < 0.0f)
	{
		// self.ad_attack_finished = ad_LARGE_TIMER;
		QSETF(G->self, fld::ad_attack_finished, 516893, G->ad_LARGE_TIMER);
		// self.ad_estate_off();
		QCALLD(E(G->self)->ad_estate_off);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:818
void ad_trigger_playerparticles_off ()
{
	QCPP_ENTERF(10951, 3);
	int t0;
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 516898, G->VR_ATT_DAGGER_);
	// if (!ad_ext_ftepart) return;
	if (!QI(G->ad_ext_ftepart))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.flags & ad_FL_CLIENT) {
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.enemy.ad_entactive = ad_FALSE;
		QSETF(E(G->self)->enemy, fld::ad_entactive, 516908, 0.0f);
		// if (self.enemy.ad_entattachment)
		if (E(E(G->self)->enemy)->ad_entattachment)
		{
			// self.enemy.ad_entattachment.ad_emiteffectnum = particleeffectnum("");
			t0 = E(E(G->self)->enemy)->ad_entattachment;
			QBUILTIN(qb::particleeffectnum, QSTR(53425, ""));
			QSETF(t0, fld::ad_emiteffectnum, 516917, F(OFS_RETURN));
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:833
void ad_trigger_playerparticles ()
{
	QCPP_ENTERF(10952, 5);
	int t0;
	// self.ad_classtype = ad_CT_TRIGPLAYPART;
	QSETF(G->self, fld::ad_classtype, 516920, G->ad_CT_TRIGPLAYPART);
	// self.ad_classgroup = ad_CG_TARGETS;
	QSETF(G->self, fld::ad_classgroup, 516922, G->ad_CG_TARGETS);
	// if (!ad_ext_ftepart) return;
	if (!QI(G->ad_ext_ftepart))
	{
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
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[TRIG_PLAYPART]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68344, "............... targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.noise == "") {
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// dprint("\b[TRIG_PLAYPART]\b particle name missing!\n");
		QBUILTIN(qb::dprint, QSTR(68345, "............... particle name missing!\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_checkextension("FTE_SV_POINTPARTICLES"))
	t0 = QI(QBUILTINF(qb::ad_checkextension, QSTR(67286, "FTE_SV_POINTPARTICLES")) != 0.0f);
	if (t0)
	{
		// particleeffectnum(self.noise);
		QBUILTIN(qb::particleeffectnum, QF(E(G->self)->noise));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 516965, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_playerparticles_use;
	QSETI(G->self, fld::ad_estate_use, 516967, G->ad_trigger_playerparticles_use);
	// self.ad_estate_off = ad_trigger_playerparticles_off;
	QSETI(G->self, fld::ad_estate_off, 516969, G->ad_trigger_playerparticles_off);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 516971, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:889
void ad_trigger_lightstyle_use ()
{
	QCPP_ENTERF(10953, 4);
	float t0 = F(77499); // (read before written on a path: the VM's slot)
	float t1;
	int t2 = I(86476); // (read before written on a path: the VM's slot)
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
	// if (self.ad_customstyle_remap > 0 && self.style > 0) {
	t1 = E(G->self)->ad_customstyle_remap > 0.0f;
	if (QI(t1))
	{
		t0 = E(G->self)->style > 0.0f;
	}
	if (t1 && t0)
	{
		// self.ad_customstyle_string = ad_light_style_str[self.ad_customstyle_remap];
		qc::ArrayGet_ad_light_style_str(E(G->self)->ad_customstyle_remap);
		QSETI(G->self, fld::ad_customstyle_string, 516992, I(OFS_RETURN));
		// dprint("\b[TRIG_LS]\b remap ("); dprint(ftos(self.ad_customstyle_remap));
		QBUILTIN(qb::dprint, QSTR(68346, "......... remap ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->ad_customstyle_remap));
		// dprint(") string ("); dprint(self.ad_customstyle_string);
		QBUILTIN(qb::dprint, QSTR(68253, ") string ("));
		QBUILTIN(qb::dprint, QF(E(G->self)->ad_customstyle_string));
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (self.ad_customstyle_string != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_customstyle_string, QSTR(53425, ""))))
	{
		// ad_light_style_str[self.style] = self.ad_customstyle_string;
		t0 = QF(E(G->self)->ad_customstyle_string);
		qc::ArraySet_ad_light_style_str(E(G->self)->style, QI(t0));
		// if (self.ad_customstyle_update == 0 || (self.ad_customstyle_update == 2 && self.enemy.ad_estate == ad_ESTATE_ON))
		t1 = E(G->self)->ad_customstyle_update == 0.0f;
		if (!QI(t1))
		{
			t0 = E(G->self)->ad_customstyle_update == 2.0f;
			if (QI(t0))
			{
				t2 = QI(E(E(G->self)->enemy)->ad_estate == G->TRUE_);
			}
			t0 = t0 && QF(t2);
		}
		if (t1 || t0)
		{
			// lightstyle(self.style, self.ad_customstyle_string);
			QBUILTIN(qb::lightstyle, E(G->self)->style, QF(E(G->self)->ad_customstyle_string));
		}
		// dprint("\b[TRIG_LS]\b style ("); dprint(ftos(self.style));
		QBUILTIN(qb::dprint, QSTR(68347, "......... style ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->style));
		// dprint(") string ("); dprint(self.ad_customstyle_string);
		QBUILTIN(qb::dprint, QSTR(68253, ") string ("));
		QBUILTIN(qb::dprint, QF(E(G->self)->ad_customstyle_string));
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (self.ad_target2 != "") ad_trigger_strs(self.ad_target2, other);
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_target2)), G->other);
	}
	// if (self.wait < 0) {
	if (E(G->self)->wait < 0.0f)
	{
		// self.ad_attack_finished = ad_LARGE_TIMER;
		QSETF(G->self, fld::ad_attack_finished, 517050, G->ad_LARGE_TIMER);
		// self.ad_estate_off();
		QCALLD(E(G->self)->ad_estate_off);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:929
void ad_trigger_lightstyle_setup ()
{
	QCPP_ENTERF(10954, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.style < 0 || self.style >= ad_LIGHT_MAXLIGHTSTYLE) {
	t0 = E(G->self)->style < 0.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->style >= G->QVR_VRBITS0_OFFHAND_RELOADING_;
	}
	if (t0 || t1)
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// dprint("\b[TRIG_LS]\b light style ("); dprint(ftos(self.style));
		QBUILTIN(qb::dprint, QSTR(68348, "......... light style ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->style));
		// dprint(") out of range!\n");
		QBUILTIN(qb::dprint, QSTR(68255, ") out of range!\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_customstyle_remap < 0 || self.ad_customstyle_remap >= ad_LIGHT_MAXLIGHTSTYLE) {
	t0 = E(G->self)->ad_customstyle_remap < 0.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->ad_customstyle_remap >= G->QVR_VRBITS0_OFFHAND_RELOADING_;
	}
	if (t0 || t1)
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// dprint("\b[TRIG_LS]\b remap style ("); dprint(ftos(self.ad_customstyle_remap));
		QBUILTIN(qb::dprint, QSTR(68349, "......... remap style ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->ad_customstyle_remap));
		// dprint(") out of range!\n");
		QBUILTIN(qb::dprint, QSTR(68255, ") out of range!\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.target != "") {
	if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
	{
		// self.enemy = find(world, targetname, self.target);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::enemy, 517104, I(OFS_RETURN));
		// if (self.enemy) {
		if (E(G->self)->enemy)
		{
			// if (self.enemy.targetname != "" && self.enemy.style >= 0 &&
			t0 = QCPP_SNE(E(E(G->self)->enemy)->targetname, QSTR(53425, ""));
			if (QI(t0))
			{
				t1 = E(E(G->self)->enemy)->style >= 0.0f;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				// self.enemy.style < ad_LIGHT_MAXLIGHTSTYLE ) {
				t1 = E(E(G->self)->enemy)->style < G->QVR_VRBITS0_OFFHAND_RELOADING_;
			}
			if (t0 && t1)
			{
				// self.style = self.enemy.style;
				t1 = QF(QCPP_ADDRESS(G->self, fld::style, 517124));
				QCPP_STOREP(QI(t1), QI(E(E(G->self)->enemy)->style));
				// else {
				// dprint("\b[TRIG_LS]\b target not valid switch light!\n");
			}
			else
			{
				QBUILTIN(qb::dprint, QSTR(68350, "......... target not valid switch light!\n"));
				// self.enemy = world;
				QSETI(G->self, fld::enemy, 517129, G->world);
				// else dprint("\b[TRIG_LS]\b invalid target entity!\n");
			}
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(68351, "......... invalid target entity!\n"));
			// else self.enemy = world;
		}
	}
	else
	{
		QSETI(G->self, fld::enemy, 517135, G->world);
		// if (self.ad_customstyle_remap > 0 && self.ad_customstyle_remap == self.style) {
	}
	if (E(G->self)->ad_customstyle_remap > 0.0f && E(G->self)->ad_customstyle_remap == E(G->self)->style)
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// dprint("\b[TRIG_LS]\b remap and style are the same!\n");
		QBUILTIN(qb::dprint, QSTR(68352, "......... remap and style are the same!\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 517156, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_lightstyle_use;
	QSETI(G->self, fld::ad_estate_use, 517158, G->ad_trigger_lightstyle_use);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 517160, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:984
void ad_trigger_lightstyle ()
{
	QCPP_ENTERF(10955, 5);
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_classtype = ad_CT_TRIGLIGHTSTYLE;
	QSETF(G->self, fld::ad_classtype, 517163, G->ad_CT_TRIGLIGHTSTYLE);
	// self.ad_classgroup = ad_CG_TARGETS;
	QSETF(G->self, fld::ad_classgroup, 517165, G->ad_CG_TARGETS);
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
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[TRIG_LS]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68353, "......... targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_customstyle_remap < 1 && self.ad_customstyle_string == "") {
	t0 = QI(E(G->self)->ad_customstyle_remap < 1.0f);
	if (t0)
	{
		t1 = QI(QCPP_SEQ(E(G->self)->ad_customstyle_string, QSTR(53425, "")));
	}
	if (QF(t0) && QF(t1))
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// dprint("\b[TRIG_LS]\b remap or string missing!\n");
		QBUILTIN(qb::dprint, QSTR(68354, "......... remap or string missing!\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.think = ad_trigger_lightstyle_setup;
	QSETI(G->self, fld::think, 517201, G->ad_trigger_lightstyle_setup);
	// self.nextthink = time + 0.5;
	QSETF(G->self, fld::nextthink, 517204, G->time + 0.5f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1026
void ad_trigger_clientmsg_use ()
{
	QCPP_ENTERF(10956, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// msg_entity = self;
	G->msg_entity = G->self;
	// WriteByte (ad_MSG_ALL, ad_SVC_CENTERPRINT);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_CELLS_);
	// WriteString (ad_MSG_ALL, self.message);
	qc::WriteString(G->VR_ATT_DAGGER_, QI(QF(E(G->self)->message)));
	// if (self.noise != "") sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1040
void ad_trigger_clientmsg ()
{
	QCPP_ENTERF(10957, 5);
	// self.ad_classtype = ad_CT_TRIGCLMSG;
	QSETF(G->self, fld::ad_classtype, 517229, G->ad_CT_TRIGCLMSG);
	// self.ad_classgroup = ad_CG_TARGETS;
	QSETF(G->self, fld::ad_classgroup, 517231, G->ad_CG_TARGETS);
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
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[TRIG_MSG]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68355, ".......... targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.sounds == 0) self.sounds = 4;
	if (E(G->self)->sounds == 0.0f)
	{
		QSETF(G->self, fld::sounds, 517255, 4.0f);
	}
	// ad_trigger_bmodel_sounds();
	qc::ad_trigger_bmodel_sounds();
	// if (self.message == "") self.message = "Default Trigger Message!\n";
	if (QCPP_SEQ(E(G->self)->message, QSTR(53425, "")))
	{
		QSETI(G->self, fld::message, 517261, QSTR(68356, "Default Trigger Message!\n"));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 517266, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_clientmsg_use;
	QSETI(G->self, fld::ad_estate_use, 517268, G->ad_trigger_clientmsg_use);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 517270, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1080
void ad_trigger_cdtrack_change ()
{
	QCPP_ENTERF(10958, 4);
	// msg_entity = self;
	G->msg_entity = G->self;
	// WriteByte (ad_MSG_ALL, ad_SVC_CDTRACK);
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	F(OFS_PARM1) = G->FL_MONSTER_;
	QCPP_CALL(517276, 2, qct::WriteByte);
	// WriteByte (ad_MSG_ALL, ad_trig_cdtrack);
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	F(OFS_PARM1) = G->ad_trig_cdtrack;
	QCPP_CALL(517279, 2, qct::WriteByte);
	// WriteByte (ad_MSG_ALL, ad_trig_cdtrack);
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	F(OFS_PARM1) = G->ad_trig_cdtrack;
	QCPP_CALL(517282, 2, qct::WriteByte);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1090
void ad_trigger_cdtrack_use ()
{
	QCPP_ENTERF(10959, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_trig_cdtrack = self.count;
	G->ad_trig_cdtrack = E(G->self)->count;
	// ad_trigger_cdtrack_change();
	qc::ad_trigger_cdtrack_change();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1103
void ad_trigger_cdtrack ()
{
	QCPP_ENTERF(10960, 5);
	// self.ad_classtype = ad_CT_TRIGCDTRACK;
	QSETF(G->self, fld::ad_classtype, 517292, G->ad_CT_TRIGCDTRACK);
	// self.ad_classgroup = ad_CG_TARGETS;
	QSETF(G->self, fld::ad_classgroup, 517294, G->ad_CG_TARGETS);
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
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[TRIG_CD]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68357, "......... targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.count = fabs(rint(self.count));
	F(OFS_RETURN) = qbi::fabs(qbi::rint(E(G->self)->count));
	QSETF(G->self, fld::count, 517319, F(OFS_RETURN));
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 517324, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_cdtrack_use;
	QSETI(G->self, fld::ad_estate_use, 517326, G->ad_trigger_cdtrack_use);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 517328, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1139
void ad_trigger_skybox_change (int ad_targ)
{
	QCPP_ENTERF(10961, 2);
	bool t0;
	// if (VR_AD_Skybox(ad_targ)) return;
	t0 = qc::VR_AD_Skybox(ad_targ) != 0.0f;
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// stuffcmd(ad_targ, "sky ");
	qc::stuffcmd(ad_targ, QSTR(68358, "sky "));
	// stuffcmd(ad_targ, ad_trig_skybox);
	qc::stuffcmd(ad_targ, G->ad_trig_skybox);
	// stuffcmd(ad_targ, "\n");
	qc::stuffcmd(ad_targ, QSTR(53510, "\n"));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1150
void ad_trigger_skybox_use ()
{
	QCPP_ENTERF(10962, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_activator.ad_classtype == ad_CT_PLAYER) self.enemy = ad_activator;
	if (E(G->ad_activator)->ad_classtype == G->AID_PLASMA_)
	{
		QSETI(G->self, fld::enemy, 517354, G->ad_activator);
	}
	// if (!self.enemy) {
	if (!E(G->self)->enemy)
	{
		// self.enemy = find(world,targetname,"player");
		QBUILTIN(qb::find, G->world, fld::targetname, QSTR(53483, "player"));
		QSETI(G->self, fld::enemy, 517362, I(OFS_RETURN));
		// if (self.enemy.ad_classtype != ad_CT_PLAYER) return;
		if (E(E(G->self)->enemy)->ad_classtype != G->AID_PLASMA_)
		{
			QCPP_LEAVE(); return;
		}
		// ad_trig_skybox = self.message;
	}
	G->ad_trig_skybox = E(G->self)->message;
	// ad_trigger_skybox_change(self.enemy);
	qc::ad_trigger_skybox_change(QI(QF(E(G->self)->enemy)));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1170
void ad_trigger_skybox ()
{
	QCPP_ENTERF(10963, 5);
	// self.ad_classtype = ad_CT_TRIGSKYBOX;
	QSETF(G->self, fld::ad_classtype, 517373, G->ad_CT_TRIGSKYBOX);
	// self.ad_classgroup = ad_CG_TARGETS;
	QSETF(G->self, fld::ad_classgroup, 517375, G->ad_CG_TARGETS);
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
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[TRIG_SKYBOX]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68359, "............. targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.message == "") self.message = "Sky";
	if (QCPP_SEQ(E(G->self)->message, QSTR(53425, "")))
	{
		QSETI(G->self, fld::message, 517399, QSTR(68360, "Sky"));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 517404, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_skybox_use;
	QSETI(G->self, fld::ad_estate_use, 517406, G->ad_trigger_skybox_use);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 517408, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1206
void ad_trigger_itemrespawnupd_use ()
{
	QCPP_ENTERF(10964, 4);
	int t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.enemy = find (world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	QSETI(G->self, fld::enemy, 517420, I(OFS_RETURN));
	// while(self.enemy) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!E(G->self)->enemy) break;
		// if (self.enemy.flags & ad_FL_ITEM) {
		if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
		{
			// if (self.spawnflags & ad_ITEM_RESPAWN) {
			if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
			{
				// self.enemy.spawnflags = self.enemy.spawnflags | ad_ITEM_RESPAWN;
				QSETF(E(G->self)->enemy, fld::spawnflags, 517437, (float)((int)E(E(G->self)->enemy)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
				// else {
				// self.enemy.spawnflags = self.enemy.spawnflags - (self.enemy.spawnflags & ad_ITEM_RESPAWN);
			}
			else
			{
				t1 = QI(E(E(G->self)->enemy)->spawnflags - (float)((int)E(E(G->self)->enemy)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
				QSETF(E(G->self)->enemy, fld::spawnflags, 517447, QF(t1));
				// self.enemy = find (self.enemy, targetname, self.target);
			}
		}
		QBUILTIN(qb::find, QF(E(G->self)->enemy), fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::enemy, 517453, I(OFS_RETURN));
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1229
void ad_trigger_itemrespawnupd ()
{
	QCPP_ENTERF(10965, 5);
	// self.ad_classtype = ad_CT_TRIGITEMFLAG;
	QSETF(G->self, fld::ad_classtype, 517457, G->ad_CT_TRIGITEMFLAG);
	// self.ad_classgroup = ad_CG_TARGETS;
	QSETF(G->self, fld::ad_classgroup, 517459, G->ad_CG_TARGETS);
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
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[ITEM_RESPN]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68361, "............ targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.target == "") {
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		// dprint("\b[ITEM_RESPN]\b target missing!\n");
		QBUILTIN(qb::dprint, QSTR(68362, "............ target missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 517494, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_itemrespawnupd_use;
	QSETI(G->self, fld::ad_estate_use, 517496, G->ad_trigger_itemrespawnupd_use);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 517498, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1271
void ad_trigger_monstermovespeed_use ()
{
	QCPP_ENTERF(10966, 4);
	float t0, t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.enemy = find (world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	QSETI(G->self, fld::enemy, 517510, I(OFS_RETURN));
	// while(self.enemy) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!E(G->self)->enemy) break;
		// if (self.enemy.flags & ad_FL_MONSTER && self.enemy.health > 0) {
		t0 = (float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(E(G->self)->enemy)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// if (self.state == 0) {
			if (E(G->self)->state == 0.0f)
			{
				// if (self.enemy.ad_movespeed < 1) self.enemy.ad_movespeed = 1;
				if (E(E(G->self)->enemy)->ad_movespeed < 1.0f)
				{
					QSETF(E(G->self)->enemy, fld::ad_movespeed, 517532, 1.0f);
					// else self.enemy.ad_movespeed = -1;
				}
				else
				{
					QSETF(E(G->self)->enemy, fld::ad_movespeed, 517536, -1.0f);
					// else self.enemy.ad_movespeed = self.state;
				}
			}
			else
			{
				QSETF(E(G->self)->enemy, fld::ad_movespeed, 517541, E(G->self)->state);
				// self.enemy = find (self.enemy, targetname, self.target);
			}
		}
		QBUILTIN(qb::find, QF(E(G->self)->enemy), fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::enemy, 517547, I(OFS_RETURN));
	}
	// }
	// if (self.wait < 0) self.ad_estate = ad_ESTATE_OFF;
	if (E(G->self)->wait < 0.0f)
	{
		QSETF(G->self, fld::ad_estate, 517553, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1297
void ad_trigger_monstermovespeed ()
{
	QCPP_ENTERF(10967, 5);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_classtype = ad_CT_TRIGMONMOVE;
	QSETF(G->self, fld::ad_classtype, 517556, G->ad_CT_TRIGMONMOVE);
	// self.ad_classgroup = ad_CG_TARGETS;
	QSETF(G->self, fld::ad_classgroup, 517558, G->ad_CG_TARGETS);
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
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[MON_MOVESPD]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68363, "............. targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.target == "") {
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		// dprint("\b[MON_MOVESPD]\b target missing!\n");
		QBUILTIN(qb::dprint, QSTR(68364, "............. target missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.state < -1 || self.state > 1) self.state = 0;
	t0 = QI(E(G->self)->state < -1.0f);
	if (!t0)
	{
		t1 = E(G->self)->state > 1.0f;
	}
	if (QF(t0) || t1)
	{
		QSETF(G->self, fld::state, 517597, 0.0f);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 517602, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_monstermovespeed_use;
	QSETI(G->self, fld::ad_estate_use, 517604, G->ad_trigger_monstermovespeed_use);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 517606, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1342
void ad_trigger_monsterkill_use ()
{
	QCPP_ENTERF(10968, 4);
	float t0, t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.use = ad_SUB_Null;
	QSETI(G->self, fld::use, 517614, G->ad_SUB_Null);
	// self.enemy = find (world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	QSETI(G->self, fld::enemy, 517620, I(OFS_RETURN));
	// while(self.enemy) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!E(G->self)->enemy) break;
		// if (self.enemy.spawnflags & ad_MON_POINT_KNIGHT && self.enemy.health > 0)
		t0 = (float)((int)E(E(G->self)->enemy)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(E(G->self)->enemy)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// self.enemy.flags = self.enemy.flags | ad_FL_MONSTER;
			QSETF(E(G->self)->enemy, fld::flags, 517638, (float)((int)E(E(G->self)->enemy)->flags | (int)G->FL_MONSTER_));
		}
		// if (self.enemy.ad_bossflag) {
		if (E(E(G->self)->enemy)->ad_bossflag != 0.0f)
		{
			// dprint("\b[MON_KILL]\b Not designed to work on bosses!\n");
			QBUILTIN(qb::dprint, QSTR(68365, ".......... Not designed to work on bosses!\n"));
			// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
			qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		}
		// if (self.enemy.flags & ad_FL_MONSTER && self.enemy.health > 0 && !self.enemy.deadflag) {
		t0 = (float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(E(G->self)->enemy)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = !E(E(G->self)->enemy)->deadflag;
		}
		if (t0 && t1)
		{
			// if (self.spawnflags & ad_TRIG_MONKILLDFUNC && self.enemy.ad_th_die) {
			t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = QF(E(E(G->self)->enemy)->ad_th_die);
			}
			if (t0 && t1)
			{
				// if (self.spawnflags & ad_TRIG_MONKILLGIB) self.enemy.ad_gibondeath = ad_TRUE;
				if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
				{
					QSETF(E(G->self)->enemy, fld::ad_gibondeath, 517677, G->TRUE_);
				}
				// self.enemy.takedamage = ad_DAMAGE_YES;
				QSETF(E(G->self)->enemy, fld::takedamage, 517680, G->TRUE_);
				// ad_T_Damage (self.enemy, self, self, self.enemy.health+1, ad_NOARMOR);
				qc::ad_T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, E(E(G->self)->enemy)->health + 1.0f, G->VR_ATT_DAGGER_);
				// else {
				// self.enemy.deadflag = ad_DEAD_DEAD;
			}
			else
			{
				QSETF(E(G->self)->enemy, fld::deadflag, 517693, G->VR_ATT_DAGGER_);
				// self.enemy.enemy = world;
				QSETI(E(G->self)->enemy, fld::enemy, 517696, G->world);
				// self.enemy.health = self.enemy.ad_gibhealth;
				QSETF(E(G->self)->enemy, fld::health, 517701, E(E(G->self)->enemy)->ad_gibhealth);
				// if (self.enemy.ad_nomonstercount) {
				if (E(E(G->self)->enemy)->ad_nomonstercount != 0.0f)
				{
					// total_monsters = total_monsters + 1;
					G->total_monsters = G->total_monsters + 1.0f;
					// ad_update_hud_totals(ad_HUD_MONSTERS);
					qc::ad_update_hud_totals(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				}
				// killed_monsters = killed_monsters + 1;
				G->killed_monsters = G->killed_monsters + 1.0f;
				// WriteByte (ad_MSG_ALL, ad_SVC_KILLEDMONSTER);
				qc::WriteByte(G->VR_ATT_DAGGER_, G->SVC_KILLEDMONSTER_);
				// self.enemy.think = ad_SUB_Null;
				QSETI(E(G->self)->enemy, fld::think, 517715, G->ad_SUB_Null);
				// self.enemy.nextthink = time + ad_LARGE_TIMER;
				QSETF(E(G->self)->enemy, fld::nextthink, 517719, G->time + G->ad_LARGE_TIMER);
				// ad_entity_hide(self.enemy);
				qc::ad_entity_hide(QI(QF(E(G->self)->enemy)));
				// ad_entity_remove(self.enemy.ad_attachment, 0.1);
				qc::ad_entity_remove(QI(QF(E(E(G->self)->enemy)->ad_attachment)), 0.100000001f);
				// ad_entity_remove(self.enemy.ad_attachment2, 0.1);
				qc::ad_entity_remove(QI(QF(E(E(G->self)->enemy)->ad_attachment2)), 0.100000001f);
				// ad_entity_remove(self.enemy.ad_attachment3, 0.1);
				qc::ad_entity_remove(QI(QF(E(E(G->self)->enemy)->ad_attachment3)), 0.100000001f);
				// self.enemy = find (self.enemy, targetname, self.target);
			}
		}
		QBUILTIN(qb::find, QF(E(G->self)->enemy), fld::targetname, QF(E(G->self)->target));
		QSETI(G->self, fld::enemy, 517739, I(OFS_RETURN));
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1406
void ad_trigger_monsterkill ()
{
	QCPP_ENTERF(10969, 5);
	// self.ad_classtype = ad_CT_TRIGMONKILL;
	QSETF(G->self, fld::ad_classtype, 517743, G->ad_CT_TRIGMONKILL);
	// self.ad_classgroup = ad_CG_TARGETS;
	QSETF(G->self, fld::ad_classgroup, 517745, G->ad_CG_TARGETS);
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
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[MON_KILL]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68366, ".......... targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.target == "") {
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		// dprint("\b[MON_KILL]\b target missing!\n");
		QBUILTIN(qb::dprint, QSTR(68367, ".......... target missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_TRIG_MONKILLGIB)
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags | ad_TRIG_MONKILLDFUNC;
		QSETF(G->self, fld::spawnflags, 517783, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 517788, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_monsterkill_use;
	QSETI(G->self, fld::ad_estate_use, 517790, G->ad_trigger_monsterkill_use);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 517792, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1451
void ad_trigger_monsterattack_use ()
{
	QCPP_ENTERF(10970, 4);
	float t0, t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.enemy = find (world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	QSETI(G->self, fld::enemy, 517804, I(OFS_RETURN));
	// if (self.enemy.flags & ad_FL_MONSTER && self.enemy.health > 0) {
	t0 = (float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(E(G->self)->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// self.ad_oldenemy = find(world, targetname, self.ad_target2);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_target2));
		QSETI(G->self, fld::ad_oldenemy, 517820, I(OFS_RETURN));
		// if (self.ad_oldenemy.health > 0 && self.ad_oldenemy.takedamage != ad_DAMAGE_NO) {
		if (E(E(G->self)->ad_oldenemy)->health > 0.0f && E(E(G->self)->ad_oldenemy)->takedamage != G->cVR_OffHand)
		{
			// ad_T_Damage (self.enemy, self.ad_oldenemy, self.ad_oldenemy, 1, ad_NOARMOR);
			qc::ad_T_Damage(QI(QF(E(G->self)->enemy)), QI(QF(E(G->self)->ad_oldenemy)), QI(QF(E(G->self)->ad_oldenemy)), 1.0f, G->VR_ATT_DAGGER_);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1469
void ad_trigger_monsterattack ()
{
	QCPP_ENTERF(10971, 5);
	// self.ad_classtype = ad_CT_TRIGMONATT;
	QSETF(G->self, fld::ad_classtype, 517838, G->ad_CT_TRIGMONATT);
	// self.ad_classgroup = ad_CG_TARGETS;
	QSETF(G->self, fld::ad_classgroup, 517840, G->ad_CG_TARGETS);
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
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[MON_ATTACK]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68368, "............ targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.target == "") {
	if (QCPP_SEQ(E(G->self)->target, QSTR(53425, "")))
	{
		// dprint("\b[MON_ATTACK]\b target missing!\n");
		QBUILTIN(qb::dprint, QSTR(68369, "............ target missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 517875, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_monsterattack_use;
	QSETI(G->self, fld::ad_estate_use, 517877, G->ad_trigger_monsterattack_use);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 517879, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1522
void ad_trig_explode_fire ()
{
	QCPP_ENTERF(10972, 4);
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.spawnflags & ad_TRIG_EXPLODEDUST) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// self.lip = 1 + rint(random() * self.count);
		F(OFS_RETURN) = qbi::random();
		t0 = 1.0f + qbi::rint(F(OFS_RETURN) * E(G->self)->count);
		QSETF(G->self, fld::lip, 517893, t0);
		// while (self.lip > 0) {
		for (;;)
		{
			QCPP_LOOP(3);
			if (!(E(G->self)->lip > 0.0f)) break;
			// ad_newmis = spawn();
			G->ad_newmis = QBUILTINI(qb::spawn);
			// ad_newmis.ad_classgroup = ad_CG_TEMPENT;
			QSETF(G->ad_newmis, fld::ad_classgroup, 517900, G->ad_CG_TEMPENT);
			// ad_newmis.movetype = ad_MOVETYPE_TOSS;
			QSETF(G->ad_newmis, fld::movetype, 517902, G->QVR_HS_RIGHT_HIP_HOLSTER_);
			// ad_newmis.solid = ad_SOLID_NOT;
			QSETF(G->ad_newmis, fld::solid, 517904, 0.0f);
			// setmodel(ad_newmis, ad_MODEL_PROJ_SMOKE);
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SMOKE);
			// self.oldorigin = self.origin + (v_right*(ad_crandom()*self.pos1_y));
			v0 = E(G->self)->origin;
			F(OFS_RETURN) = qc::ad_crandom();
			v0 = v0 + (G->v_right * (F(OFS_RETURN) * E(G->self)->pos1.y));
			QSETV3(G->self, fld::oldorigin, 517915, v0);
			// setorigin(ad_newmis, self.oldorigin);
			QBUILTIN(qb::setorigin, G->ad_newmis, E(G->self)->oldorigin);
			// setsize (ad_newmis, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
			QBUILTIN(qb::setsize, G->ad_newmis, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
			// self.ad_pos3_x = self.pos1_x + ( random() * self.pos2_x );
			t0 = E(G->self)->pos1.x;
			F(OFS_RETURN) = qbi::random();
			t0 = t0 + (F(OFS_RETURN) * E(G->self)->pos2.x);
			QSETF(G->self, fld::ad_pos3_x, 517929, t0);
			// self.ad_pos3_y = ad_crandom() * (self.pos1_y + ( random() * self.pos2_y ));
			F(OFS_RETURN) = qc::ad_crandom();
			t0 = E(G->self)->pos1.y;
			t1 = QI(F(OFS_RETURN));
			F(OFS_RETURN) = qbi::random();
			t0 = QF(t1) * (t0 + (F(OFS_RETURN) * E(G->self)->pos2.y));
			QSETF(G->self, fld::ad_pos3_y, 517939, t0);
			// self.ad_pos3_z = self.pos1_z + ( random() * self.pos2_z );
			t0 = E(G->self)->pos1.z;
			F(OFS_RETURN) = qbi::random();
			t0 = t0 + (F(OFS_RETURN) * E(G->self)->pos2.z);
			QSETF(G->self, fld::ad_pos3_z, 517946, t0);
			// ad_newmis.velocity = (v_forward*self.ad_pos3_x) + (v_right*self.ad_pos3_y) + (v_up*self.ad_pos3_z);
			v0 = G->v_forward * E(G->self)->ad_pos3.x;
			v0 = v0 + (G->v_right * E(G->self)->ad_pos3.y);
			v0 = v0 + (G->v_up * E(G->self)->ad_pos3.z);
			QSETV3(G->ad_newmis, fld::velocity, 517956, v0);
			// ad_newmis.nextthink = time + 1 + random()*3;
			t0 = G->time + 1.0f;
			t1 = QI(qbi::random() * 3.0f);
			t0 = t0 + QF(t1);
			QSETF(G->ad_newmis, fld::nextthink, 517962, t0);
			// ad_newmis.think = ad_SUB_Remove;
			QSETI(G->ad_newmis, fld::think, 517964, G->ad_SUB_Remove);
			// self.lip = self.lip - 1;
			QSETF(G->self, fld::lip, 517968, E(G->self)->lip - 1.0f);
		}
		// }
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.dmg > 0) ad_T_RadiusDamage (self, self, self.dmg, self, ad_DAMAGEALL);
	if (E(G->self)->dmg > 0.0f)
	{
		qc::ad_T_RadiusDamage(G->self, G->self, E(G->self)->dmg, G->self, G->FL_CLIENT_);
	}
	// if ( !(self.spawnflags & ad_TRIG_EXPLODENOEFF) ) {
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		// if (self.style == 0) {
		switch (qcpp_case(E(G->self)->style))
		{
		case 0:
			// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
			qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
			// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION);
			qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
			// else if (self.style == 1) {
			break;
		case 1:
			// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
			qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
			// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION2);
			qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
			// WriteByte (ad_MSG_BROADCAST, 39); // Blue 32 + 7
			qc::WriteByte(G->cVR_OffHand, 39.0f);
			// WriteByte (ad_MSG_BROADCAST, 8); // Colour range
			qc::WriteByte(G->cVR_OffHand, 8.0f);
			// else if (self.style == 2) {
			break;
		case 2:
			// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
			qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
			// WriteByte (ad_MSG_BROADCAST, ad_TE_EXPLOSION2);
			qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
			// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
			qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
			// WriteByte (ad_MSG_BROADCAST, 55); // Green 48 + 7
			qc::WriteByte(G->cVR_OffHand, 55.0f);
			// WriteByte (ad_MSG_BROADCAST, 8); // Colour range
			qc::WriteByte(G->cVR_OffHand, 8.0f);
			break;
		}
		// if (self.height == -1) self.lip = rint(0.5+ random() * 2.5);
	}
	if (E(G->self)->height == -1.0f)
	{
		t0 = qbi::random() * 2.5f;
		F(OFS_RETURN) = qbi::rint(0.5f + t0);
		QSETF(G->self, fld::lip, 518059, F(OFS_RETURN));
		// else self.lip = rint(self.height);
	}
	else
	{
		F(OFS_RETURN) = qbi::rint(E(G->self)->height);
		QSETF(G->self, fld::lip, 518064, F(OFS_RETURN));
		// self.lip = self.lip + rint(self.style) * 10;
	}
	t0 = E(G->self)->lip;
	t1 = QI(qbi::rint(E(G->self)->style) * 10.0f);
	t0 = t0 + QF(t1);
	QSETF(G->self, fld::lip, 518071, t0);
	// ad_SpawnExplosion(self.lip, self.origin, self.noise);
	qc::ad_SpawnExplosion(E(G->self)->lip, E(G->self)->origin, QI(QF(E(G->self)->noise)));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1604
void ad_trig_explode_use ()
{
	QCPP_ENTERF(10973, 4);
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
	// if (self.wait < 0) self.ad_attack_finished = ad_LARGE_TIMER;
	if (E(G->self)->wait < 0.0f)
	{
		QSETF(G->self, fld::ad_attack_finished, 518090, G->ad_LARGE_TIMER);
	}
	// if (self.delay > 0) {
	if (E(G->self)->delay > 0.0f)
	{
		// self.nextthink = time + self.delay;
		QSETF(G->self, fld::nextthink, 518097, G->time + E(G->self)->delay);
		// self.think = ad_trig_explode_fire;
		QSETI(G->self, fld::think, 518099, G->ad_trig_explode_fire);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_trig_explode_fire();
	qc::ad_trig_explode_fire();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_targets.qc:1621
void ad_trigger_explode ()
{
	QCPP_ENTERF(10974, 5);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_classtype = ad_CT_TRIGEXPLODE;
	QSETF(G->self, fld::ad_classtype, 518104, G->ad_CT_TRIGEXPLODE);
	// self.ad_classgroup = ad_CG_TARGETS;
	QSETF(G->self, fld::ad_classgroup, 518106, G->ad_CG_TARGETS);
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
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[TRIG_EXP]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68370, ".......... targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.dmg >= 0) self.dmg = ad_DAMAGE_MONROCKET;
	if (E(G->self)->dmg >= 0.0f)
	{
		QSETF(G->self, fld::dmg, 518130, G->IID_ANTIGRAV_);
	}
	// if (self.wait == 0) self.wait = -1;
	if (E(G->self)->wait == 0.0f)
	{
		QSETF(G->self, fld::wait, 518135, -1.0f);
	}
	// if (self.height == 0 || self.height > 3) self.height = 1;
	t0 = QI(E(G->self)->height == 0.0f);
	if (!t0)
	{
		t1 = E(G->self)->height > 3.0f;
	}
	if (QF(t0) || t1)
	{
		QSETF(G->self, fld::height, 518144, 1.0f);
	}
	// if (self.style < 0 || self.style > 4) self.style = 0;
	t0 = QI(E(G->self)->style < 0.0f);
	if (!t0)
	{
		t1 = E(G->self)->style > 4.0f;
	}
	if (QF(t0) || t1)
	{
		QSETF(G->self, fld::style, 518153, 0.0f);
	}
	// self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 518155, 0.0f);
	// if (self.noise == "") {
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		// if (self.style == 3) self.noise = ad_SOUND_PLASMA_HIT;
		if (E(G->self)->style == 3.0f)
		{
			QSETI(G->self, fld::noise, 518163, G->ad_SOUND_PLASMA_HIT);
			// else if (self.style == 4) self.noise = ad_SOUND_RESIST_ROCKET;
		}
		else if (E(G->self)->style == 4.0f)
		{
			QSETI(G->self, fld::noise, 518169, G->ad_SOUND_RESIST_ROCKET);
			// else self.noise = ad_SOUND_REXP3;  // Default
		}
		else
		{
			QSETI(G->self, fld::noise, 518172, G->ad_SOUND_REXP3);
			// precache_sound (self.noise);
		}
	}
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// if (self.spawnflags & ad_TRIG_EXPLODEDUST) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// precache_model(ad_MODEL_PROJ_SMOKE);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SMOKE);
		// if (ad_CheckZeroVector(self.angles)) self.angles_y = 360;
		t0 = QI(qc::ad_CheckZeroVector(E(G->self)->angles) != 0.0f);
		if (t0)
		{
			QSETF(G->self, fld::angles_y, 518186, 360.0f);
		}
		// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '100 25 100';
		t0 = QI(qc::ad_CheckZeroVector(E(G->self)->pos1) != 0.0f);
		if (t0)
		{
			QSETV3(G->self, fld::pos1, 518192, glm::vec3(100.0f, 25.0f, 100.0f));
		}
		// if (ad_CheckZeroVector(self.pos2)) self.pos2 = '100 25 100';
		t0 = QI(qc::ad_CheckZeroVector(E(G->self)->pos2) != 0.0f);
		if (t0)
		{
			QSETV3(G->self, fld::pos2, 518198, glm::vec3(100.0f, 25.0f, 100.0f));
		}
		// if (self.style == 4) {
	}
	if (E(G->self)->style == 4.0f)
	{
		// if (self.height == -1) {
		switch (qcpp_case(E(G->self)->height))
		{
		case -1:
			// precache_model(ad_SBURST_SMOKE);
			QBUILTIN(qb::precache_model, G->ad_SBURST_SMOKE);
			// precache_model(ad_SBURST_FLAME);
			QBUILTIN(qb::precache_model, G->ad_SBURST_FLAME);
			// precache_model(ad_SBURST_POISON);
			QBUILTIN(qb::precache_model, G->ad_SBURST_POISON);
			// else if (self.height == 1) precache_model(ad_SBURST_SMOKE);
			break;
		case 1:
			QBUILTIN(qb::precache_model, G->ad_SBURST_SMOKE);
			// else if (self.height == 2) precache_model(ad_SBURST_FLAME);
			break;
		case 2:
			QBUILTIN(qb::precache_model, G->ad_SBURST_FLAME);
			// else precache_model(ad_SBURST_POISON);
			break;
		default:
			QBUILTIN(qb::precache_model, G->ad_SBURST_POISON);
			// if (self.targetname != "") self.use = ad_entity_state_use;
			break;
		}
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 518230, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trig_explode_use;
	QSETI(G->self, fld::ad_estate_use, 518232, G->ad_trig_explode_use);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 518234, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_trigger_relay_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_relay_fire ();
	QCPP_DONEG();
}
void ad_trigger_relay_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_relay_use ();
	QCPP_DONEG();
}
void ad_trigger_relay_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_relay_off ();
	QCPP_DONEG();
}
void ad_trigger_relay_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_relay_reset ();
	QCPP_DONEG();
}
void ad_trigger_relay ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_relay ();
	QCPP_DONEG();
}
void ad_trigger_counter_updateno ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_counter_updateno ();
	QCPP_DONEG();
}
void ad_trigger_counter_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_counter_reset ();
	QCPP_DONEG();
}
void ad_trigger_counter_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_counter_use ();
	QCPP_DONEG();
}
void ad_trigger_counter_delay ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_counter_delay ();
	QCPP_DONEG();
}
void ad_trigger_counter_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_counter_setup ();
	QCPP_DONEG();
}
void ad_trigger_counter ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_counter ();
	QCPP_DONEG();
}
void ad_trigger_timer_updateno ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_timer_updateno (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void ad_trigger_timer_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_timer_think ();
	QCPP_DONEG();
}
void ad_trigger_timer_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_timer_use ();
	QCPP_DONEG();
}
void ad_trigger_timer_delay ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_timer_delay ();
	QCPP_DONEG();
}
void ad_trigger_timer_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_timer_off ();
	QCPP_DONEG();
}
void ad_trigger_timer_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_timer_on ();
	QCPP_DONEG();
}
void ad_trigger_timer_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_timer_setup ();
	QCPP_DONEG();
}
void ad_trigger_timer ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_timer ();
	QCPP_DONEG();
}
void ad_trigger_engine_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_engine_fire ();
	QCPP_DONEG();
}
void ad_trigger_engine_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_engine_use ();
	QCPP_DONEG();
}
void ad_trigger_engine ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_engine ();
	QCPP_DONEG();
}
void ad_trigger_playerparticles_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_playerparticles_use ();
	QCPP_DONEG();
}
void ad_trigger_playerparticles_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_playerparticles_off ();
	QCPP_DONEG();
}
void ad_trigger_playerparticles ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_playerparticles ();
	QCPP_DONEG();
}
void ad_trigger_lightstyle_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_lightstyle_use ();
	QCPP_DONEG();
}
void ad_trigger_lightstyle_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_lightstyle_setup ();
	QCPP_DONEG();
}
void ad_trigger_lightstyle ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_lightstyle ();
	QCPP_DONEG();
}
void ad_trigger_clientmsg_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_clientmsg_use ();
	QCPP_DONEG();
}
void ad_trigger_clientmsg ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_clientmsg ();
	QCPP_DONEG();
}
void ad_trigger_cdtrack_change ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_cdtrack_change ();
	QCPP_DONEG();
}
void ad_trigger_cdtrack_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_cdtrack_use ();
	QCPP_DONEG();
}
void ad_trigger_cdtrack ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_cdtrack ();
	QCPP_DONEG();
}
void ad_trigger_skybox_change ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_skybox_change (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_trigger_skybox_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_skybox_use ();
	QCPP_DONEG();
}
void ad_trigger_skybox ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_skybox ();
	QCPP_DONEG();
}
void ad_trigger_itemrespawnupd_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_itemrespawnupd_use ();
	QCPP_DONEG();
}
void ad_trigger_itemrespawnupd ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_itemrespawnupd ();
	QCPP_DONEG();
}
void ad_trigger_monstermovespeed_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_monstermovespeed_use ();
	QCPP_DONEG();
}
void ad_trigger_monstermovespeed ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_monstermovespeed ();
	QCPP_DONEG();
}
void ad_trigger_monsterkill_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_monsterkill_use ();
	QCPP_DONEG();
}
void ad_trigger_monsterkill ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_monsterkill ();
	QCPP_DONEG();
}
void ad_trigger_monsterattack_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_monsterattack_use ();
	QCPP_DONEG();
}
void ad_trigger_monsterattack ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_monsterattack ();
	QCPP_DONEG();
}
void ad_trig_explode_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trig_explode_fire ();
	QCPP_DONEG();
}
void ad_trig_explode_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trig_explode_use ();
	QCPP_DONEG();
}
void ad_trigger_explode ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_explode ();
	QCPP_DONEG();
}
} // namespace qct
