// ad_targets.cpp -- the game code of QuakeC's ad/ad_targets.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_targets.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_attack_finished = 3034;
constexpr int targetname = 91;
constexpr int style = 461;
constexpr int ad_pos3_x = 3075;
constexpr int ad_pos3_y = 3076;
constexpr int ad_pos3_z = 3077;
constexpr int angles_y = 20;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_trigger_relay_fire = 10928;
constexpr int ad_trigger_relay_use = 10929;
constexpr int ad_trigger_relay_off = 10930;
constexpr int ad_trigger_relay_reset = 10931;
constexpr int ad_trigger_relay = 10932;
constexpr int ad_trigger_counter_updateno = 10933;
constexpr int ad_trigger_counter_reset = 10934;
constexpr int ad_trigger_counter_use = 10935;
constexpr int ad_trigger_counter_delay = 10936;
constexpr int ad_trigger_counter_setup = 10937;
constexpr int ad_trigger_counter = 10938;
constexpr int ad_trigger_timer_updateno = 10939;
constexpr int ad_trigger_timer_think = 10940;
constexpr int ad_trigger_timer_use = 10941;
constexpr int ad_trigger_timer_delay = 10942;
constexpr int ad_trigger_timer_off = 10943;
constexpr int ad_trigger_timer_on = 10944;
constexpr int ad_trigger_timer_setup = 10945;
constexpr int ad_trigger_timer = 10946;
constexpr int ad_trigger_engine_fire = 10947;
constexpr int ad_trigger_engine_use = 10948;
constexpr int ad_trigger_engine = 10949;
constexpr int ad_trigger_playerparticles_use = 10950;
constexpr int ad_trigger_playerparticles_off = 10951;
constexpr int ad_trigger_playerparticles = 10952;
constexpr int ad_trigger_lightstyle_use = 10953;
constexpr int ad_trigger_lightstyle_setup = 10954;
constexpr int ad_trigger_lightstyle = 10955;
constexpr int ad_trigger_clientmsg_use = 10956;
constexpr int ad_trigger_clientmsg = 10957;
constexpr int ad_trigger_cdtrack_change = 10958;
constexpr int ad_trigger_cdtrack_use = 10959;
constexpr int ad_trigger_cdtrack = 10960;
constexpr int ad_trigger_skybox_change = 10961;
constexpr int ad_trigger_skybox_use = 10962;
constexpr int ad_trigger_skybox = 10963;
constexpr int ad_trigger_itemrespawnupd_use = 10964;
constexpr int ad_trigger_itemrespawnupd = 10965;
constexpr int ad_trigger_monstermovespeed_use = 10966;
constexpr int ad_trigger_monstermovespeed = 10967;
constexpr int ad_trigger_monsterkill_use = 10968;
constexpr int ad_trigger_monsterkill = 10969;
constexpr int ad_trigger_monsterattack_use = 10970;
constexpr int ad_trigger_monsterattack = 10971;
constexpr int ad_trig_explode_fire = 10972;
constexpr int ad_trig_explode_use = 10973;
constexpr int ad_trigger_explode = 10974;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_targets.qc:74
void ad_trigger_relay_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_relay_fire, 4);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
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
	// if (self.spawnflags & ad_TRIG_REPEATTARGET) {
	if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (!self.lefty) {
		if (!QI(self->lefty))
		{
			// if (self.ad_endstate > 0 && self.state != self.ad_endstate) {
			t0 = self->ad_endstate > 0.0f;
			if (QI(t0))
			{
				t1 = self->state != self->ad_endstate;
			}
			if (t0 && t1)
			{
				// self.state = self.ad_endstate;
				self.set (&qfields::state, self->ad_endstate);
				// if (self.state == ad_TRIG_RELAYSW1) {
				if (self->state == G->TRUE_)
				{
					// sound (self, ad_CHAN_BODY, self.noise1, self.volume, ad_ATTN_NORM);
					qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(self->noise1.bits ()), self->volume, G->TRUE_);
					// self.target = self.noise3;
					self.set (&qfields::target, self->noise3);
					// else {
					// sound (self, ad_CHAN_BODY, self.noise2, self.volume, ad_ATTN_NORM);
				}
				else
				{
					qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(self->noise2.bits ()), self->volume, G->TRUE_);
					// self.target = self.noise4;
					self.set (&qfields::target, self->noise4);
					// if (self.target != "") ad_trigger_strs(self.target, self);
				}
				if (QI(QCPP_SNE(self->target, QSTR(53425, ""))))
				{
					qc::ad_trigger_strs(QI(self->target.bits ()), G->self.ofs ());
				}
				// self.think = ad_SUB_Null;
			}
			self.set (&qfields::think, G->ad_SUB_Null);
			// return;
			return;
		}
		// if (self.state == ad_TRIG_RELAYSW1) {
		if (self->state == G->TRUE_)
		{
			// self.nextthink = time + self.wait + (random() * self.delay);
			t0 = G->time + self->wait;
			F(OFS_RETURN) = qbi::random();
			t0 = t0 + (F(OFS_RETURN) * self->delay);
			self.set (&qfields::nextthink, t0);
			// sound (self, ad_CHAN_BODY, self.noise1, self.volume, ad_ATTN_NORM);
			qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(self->noise1.bits ()), self->volume, G->TRUE_);
			// else {
			// self.nextthink = time + self.ad_wait2 + (random() * self.ad_delay2);
		}
		else
		{
			t0 = G->time + self->ad_wait2;
			F(OFS_RETURN) = qbi::random();
			t0 = t0 + (F(OFS_RETURN) * self->ad_delay2);
			self.set (&qfields::nextthink, t0);
			// sound (self, ad_CHAN_BODY, self.noise2, self.volume, ad_ATTN_NORM);
			qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(self->noise2.bits ()), self->volume, G->TRUE_);
			// self.think = ad_trigger_relay_fire;
		}
		self.set (&qfields::think, G->ad_trigger_relay_fire);
		// else {
		// if (self.wait < 0) self.ad_attack_finished = time + ad_LARGE_TIMER;
	}
	else
	{
		if (self->wait < 0.0f)
		{
			self.set (&qfields::ad_attack_finished, G->time + G->ad_LARGE_TIMER);
		}
		// if (self.noise != "")
		if (QI(QCPP_SNE(self->noise, QSTR(53425, ""))))
		{
			// sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), self->volume, G->TRUE_);
		}
		// if (self.spawnflags & ad_TRIG_RANDOMTARGET) {
	}
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (random() < self.waitmin) self.target = self.noise3;
		F(OFS_RETURN) = qbi::random();
		if (F(OFS_RETURN) < self->waitmin)
		{
			self.set (&qfields::target, self->noise3);
			// else self.target = self.noise4;
		}
		else
		{
			self.set (&qfields::target, self->noise4);
			// else if (self.spawnflags & ad_TRIG_TOGGLETARGET) {
		}
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// if (self.state == ad_TRIG_RELAYSW1) {
		if (self->state == G->TRUE_)
		{
			// self.target = self.noise3;
			self.set (&qfields::target, self->noise3);
			// self.state = ad_TRIG_RELAYSW2;
			self.set (&qfields::state, G->VR_ATT_DAGGER_);
			// else {
			// self.target = self.noise4;
		}
		else
		{
			self.set (&qfields::target, self->noise4);
			// self.state =ad_TRIG_RELAYSW1;
			self.set (&qfields::state, G->TRUE_);
			// if (self.spawnflags & ad_TRIG_REPEATTARGET) {
		}
	}
	if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.target != "") ad_trigger_strs(self.target, self);
		if (!QI(QCPP_SNE(self->target, QSTR(53425, "")))) goto s515872;
		qc::ad_trigger_strs(QI(self->target.bits ()), G->self.ofs ());
		// };
		return;
	}
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// };
s515872:
}

// ad/ad_targets.qc:162
void ad_trigger_relay_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_relay_use, 4);
	const Ent self = game::self ();
	// if (self.spawnflags & ad_TRIG_REPEATTARGET) {
	if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.lefty) self.lefty = ad_FALSE;
		if (self->lefty != 0.0f)
		{
			self.set (&qfields::lefty, 0.0f);
			// else self.lefty = ad_TRUE;
		}
		else
		{
			self.set (&qfields::lefty, G->TRUE_);
			// ad_trigger_relay_fire();
		}
	}
	qc::ad_trigger_relay_fire();
	// };
}

// ad/ad_targets.qc:174
void ad_trigger_relay_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_relay_off, 10);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.lefty = ad_FALSE;
	self.set (&qfields::lefty, 0.0f);
	// sound (self, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// sound (self, ad_CHAN_BODY, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// };
}

// ad/ad_targets.qc:184
void ad_trigger_relay_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_relay_reset, 9);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.state = ad_TRIG_RELAYSW1;
	self.set (&qfields::state, G->TRUE_);
	// self.ad_attack_finished = 0;
	self.set (&qfields::ad_attack_finished, 0.0f);
	// self.lefty = ad_FALSE;
	self.set (&qfields::lefty, 0.0f);
	// };
}

// ad/ad_targets.qc:193
void ad_trigger_relay ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_relay, 5);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_classtype = ad_CT_TRIGRELAY;  // Class type
	game::self ().set (&qfields::ad_classtype, G->ad_CT_TRIGRELAY);
	// self.ad_classgroup = ad_CG_TARGETS;
	game::self ().set (&qfields::ad_classgroup, G->ad_CG_TARGETS);
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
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
		return;
	}
	// ad_trigger_bmodel_sounds();
	qc::ad_trigger_bmodel_sounds();
	// if (self.state == ad_TRIG_RELAYSW2) self.state = ad_TRIG_RELAYSW2;
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
		// else self.state = ad_TRIG_RELAYSW1;
	}
	else
	{
		game::self ().set (&qfields::state, G->TRUE_);
		// if (self.ad_endstate < ad_TRIG_RELAYSW1) self.ad_endstate = 0;
	}
	if (E(G->self)->ad_endstate < G->TRUE_)
	{
		game::self ().set (&qfields::ad_endstate, 0.0f);
	}
	// if (self.ad_endstate > ad_TRIG_RELAYSW2) self.ad_endstate = ad_TRIG_RELAYSW2;
	if (E(G->self)->ad_endstate > G->VR_ATT_DAGGER_)
	{
		game::self ().set (&qfields::ad_endstate, G->VR_ATT_DAGGER_);
	}
	// if (self.delay <= 0) self.delay = 0;
	if (E(G->self)->delay <= 0.0f)
	{
		game::self ().set (&qfields::delay, 0.0f);
	}
	// if (self.cnt > 0) self.delay = self.delay + random()*self.cnt;
	if (E(G->self)->cnt > 0.0f)
	{
		t0 = QI(E(G->self)->delay);
		F(OFS_RETURN) = qbi::random();
		t0 = QI(QF(t0) + (F(OFS_RETURN) * E(G->self)->cnt));
		game::self ().set (&qfields::delay, QF(t0));
	}
	// if (self.spawnflags & ad_TRIG_REPEATTARGET) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.lefty = ad_FALSE;
		game::self ().set (&qfields::lefty, 0.0f);
		// self.ad_nodebuginfo = ad_TRUE;
		game::self ().set (&qfields::ad_nodebuginfo, G->TRUE_);
		// if (self.noise1 == "") self.noise1 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
		{
			game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_EMPTY));
		}
		// if (self.noise2 == "") self.noise2 = ad_SOUND_EMPTY;
		if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
		{
			game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_EMPTY));
		}
		// precache_sound (self.noise1);
		QBUILTIN(qb::precache_sound, E(G->self)->noise1.bits ());
		// precache_sound (self.noise2);
		QBUILTIN(qb::precache_sound, E(G->self)->noise2.bits ());
		// if (self.wait < 0) self.wait = 0;
		if (E(G->self)->wait < 0.0f)
		{
			game::self ().set (&qfields::wait, 0.0f);
		}
		// if (self.ad_wait2 <= 0) self.ad_wait2 = self.wait;
		if (E(G->self)->ad_wait2 <= 0.0f)
		{
			game::self ().set (&qfields::ad_wait2, E(G->self)->wait);
		}
		// if (self.ad_delay2 <= 0) self.ad_delay2 = self.delay;
		if (E(G->self)->ad_delay2 <= 0.0f)
		{
			game::self ().set (&qfields::ad_delay2, E(G->self)->delay);
		}
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_TRIG_RANDOMTARGET);
		t0 = QI(E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_));
		game::self ().set (&qfields::spawnflags, QF(t0));
		// self.spawnflags = self.spawnflags | ad_TRIG_TOGGLETARGET;
		game::self ().set (&qfields::spawnflags, (float)((int)E(G->self)->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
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
			game::self ().set (&qfields::waitmin, 0.5f);
		}
		// self.noise3 = self.noise4 = "";
		game::self ().set (&qfields::noise4, game::Str (QSTR(53425, "")));
		game::self ().set (&qfields::noise3, game::Str (QSTR(53425, "")));
		// if (self.target != "") self.noise3 = self.target;
		if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
		{
			game::self ().set (&qfields::noise3, E(G->self)->target);
		}
		// if (self.ad_target2 != "") self.noise4 = self.ad_target2;
		if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
		{
			game::self ().set (&qfields::noise4, E(G->self)->ad_target2);
			// else self.noise4 = self.noise3;
		}
		else
		{
			game::self ().set (&qfields::noise4, E(G->self)->noise3);
			// self.target = self.ad_target2 = "";
		}
		game::self ().set (&qfields::ad_target2, game::Str (QSTR(53425, "")));
		game::self ().set (&qfields::target, game::Str (QSTR(53425, "")));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_relay_use;
	game::self ().set (&qfields::ad_estate_use, G->ad_trigger_relay_use);
	// self.ad_estate_off = ad_trigger_relay_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_trigger_relay_off);
	// self.ad_estate_reset = ad_trigger_relay_reset;
	game::self ().set (&qfields::ad_estate_reset, G->ad_trigger_relay_reset);
	// if (self.spawnflags & ad_TRIG_RELAYSTARTDIS) self.ad_estate = ad_ESTATE_DISABLE;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		game::self ().set (&qfields::ad_estate, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// };
		return;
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
		return;
	}
	// else self.ad_estate = ad_ESTATE_ON;
	game::self ().set (&qfields::ad_estate, G->TRUE_);
	// };
}

// ad/ad_targets.qc:307
void ad_trigger_counter_updateno ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_counter_updateno, 3);
	int ad_tdfind, ad_tself, ad_tother, t0;
	// if (self.ad_counttarget == "") return;
	if (QCPP_SEQ(E(G->self)->ad_counttarget, QSTR(53425, "")))
	{
		return;
	}
	// if (self.lip >= 0) self.ad_targetnumber = self.height - self.count;
	if (E(G->self)->lip >= 0.0f)
	{
		t0 = QI(E(G->self)->height - E(G->self)->count);
		game::self ().set (&qfields::ad_targetnumber, QF(t0));
		// else self.ad_targetnumber = self.count;
	}
	else
	{
		game::self ().set (&qfields::ad_targetnumber, E(G->self)->count);
		// ad_tdfind = find(world, targetname, self.ad_counttarget);
	}
	ad_tdfind = QBUILTINI(qb::find, G->world, fld::targetname, E(G->self)->ad_counttarget.bits ());
	// if (ad_tdfind.ad_classtype == ad_CT_TARGETNUMBER) {
	if (E(ad_tdfind)->ad_classtype == G->ad_CT_TARGETNUMBER)
	{
		// ad_tself = self; ad_tother = other;
		ad_tself = G->self.ofs ();
		ad_tother = G->other.ofs ();
		// self = ad_tdfind; other = ad_tself;
		G->self = Ent (ad_tdfind);
		G->other = Ent (ad_tself);
		// self.use();
		QCALLD(E(G->self)->use);
		// self = ad_tself; other = ad_tother;
		G->self = Ent (ad_tself);
		G->other = Ent (ad_tother);
	}
	// };
}

// ad/ad_targets.qc:325
void ad_trigger_counter_reset ()
{
	const FnFrame frame (fnum::ad_trigger_counter_reset, 4);
	const Ent self = game::self ();
	// self.count = self.height;
	self.set (&qfields::count, self->height);
	// };
}

// ad/ad_targets.qc:332
void ad_trigger_counter_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_counter_use, 4);
	const Ent self = game::self ();
	float t0;
	int t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.ad_startmsg != "") {
	if (QI(QCPP_SNE(self->ad_startmsg, QSTR(53425, ""))))
	{
		// ad_centerprint (ad_activator, self.ad_startmsg);
		qc::ad_centerprint(G->ad_activator.ofs (), QI(self->ad_startmsg.bits ()));
		// self.ad_startmsg = "";
		self.set (&qfields::ad_startmsg, game::Str (QSTR(53425, "")));
		// self.nextthink = time + self.wait;
		self.set (&qfields::nextthink, G->time + self->wait);
		// self.think = self.ad_estate_use;
		self.set (&qfields::think, self->ad_estate_use);
		// return;
		return;
	}
	// self.count = self.count - 1;
	self.set (&qfields::count, self->count - 1.0f);
	// if (self.count < 0) return;
	if (self->count < 0.0f)
	{
		return;
	}
	// ad_trigger_counter_updateno();
	qc::ad_trigger_counter_updateno();
	// if (self.count > 0) {
	if (self->count > 0.0f)
	{
		// if (ad_activator.flags & ad_FL_CLIENT && !(self.spawnflags & ad_TRIG_COUNTNOMESSAGE) ) {
		t0 = (float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_);
		t1 = QI(t0 != 0.0f);
		if (t1)
		{
			t1 = QI(!(float)((int)self->spawnflags & (int)G->TRUE_));
		}
		if (t0 && QF(t1))
		{
			// if (self.count >= 4) {
			if (self->count >= 4.0f)
			{
				// if (self.spawnflags & ad_TRIG_COUNTEXACTNO)
				if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
				{
					// ad_centerprint3 (ad_activator, "Only ", ftos(self.count), " more to go...");
					QBUILTIN(qb::ftos, self->count);
					qc::ad_centerprint3(G->ad_activator.ofs (), QSTR(68337, "Only "), QI(F(OFS_RETURN)), QSTR(68338, " more to go..."));
					// else ad_centerprint (ad_activator, "There are more to go...");
					goto s516212;
				}
				qc::ad_centerprint(G->ad_activator.ofs (), QSTR(56849, "There are more to go..."));
				// return;
				return;
			}
			// else if (self.count == 3) ad_centerprint (ad_activator, "Only 3 more to go...");
			if (self->count == 3.0f)
			{
				qc::ad_centerprint(G->ad_activator.ofs (), QSTR(56850, "Only 3 more to go..."));
				// return;
				return;
			}
			// else if (self.count == 2) ad_centerprint (ad_activator, "Only 2 more to go...");
			if (self->count == 2.0f)
			{
				qc::ad_centerprint(G->ad_activator.ofs (), QSTR(56851, "Only 2 more to go..."));
				// return;
				return;
			}
			// else ad_centerprint (ad_activator, "Only 1 more to go...");
			qc::ad_centerprint(G->ad_activator.ofs (), QSTR(56852, "Only 1 more to go..."));
		}
		// return;
s516212:
		return;
	}
	// if (ad_activator.flags & ad_FL_CLIENT) {
	if ((float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.ad_message2 != "") ad_centerprint(ad_activator, self.ad_message2);
		if (QI(QCPP_SNE(self->ad_message2, QSTR(53425, ""))))
		{
			qc::ad_centerprint(G->ad_activator.ofs (), QI(self->ad_message2.bits ()));
			// else if ( !(self.spawnflags & ad_TRIG_COUNTNOMESSAGE) )
		}
		else if (!QI((float)((int)self->spawnflags & (int)G->TRUE_)))
		{
			// ad_centerprint(ad_activator, "Sequence completed!");
			qc::ad_centerprint(G->ad_activator.ofs (), QSTR(56853, "Sequence completed!"));
		}
		// if (self.noise != "") sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	}
	if (QI(QCPP_SNE(self->noise, QSTR(53425, ""))))
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	}
	// self.enemy = ad_activator;
	self.set (&qfields::enemy, G->ad_activator);
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// };
}

// ad/ad_targets.qc:386
void ad_trigger_counter_delay ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_counter_delay, 4);
	const Ent self = game::self ();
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

// ad/ad_targets.qc:399
void ad_trigger_counter_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_counter_setup, 1);
	// ad_trigger_counter_updateno();
	QCPP_CALL(516259, 0, qct::ad_trigger_counter_updateno);
	// };
}

// ad/ad_targets.qc:406
void ad_trigger_counter ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_counter, 5);
	const Ent self = game::self ();
	int t0;
	// self.ad_classtype = ad_CT_TRIGCOUNT;
	self.set (&qfields::ad_classtype, G->ad_CT_TRIGCOUNT);
	// self.ad_classgroup = ad_CG_TARGETS;
	self.set (&qfields::ad_classgroup, G->ad_CG_TARGETS);
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[COUNTER]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68339, "......... targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// ad_trigger_bmodel_sounds();   // Precache any sounds
	qc::ad_trigger_bmodel_sounds();
	// if (!self.count) self.count = 2; // default count
	if (!QI(self->count))
	{
		self.set (&qfields::count, 2.0f);
	}
	// self.height = self.count;   // Save for later, reset
	self.set (&qfields::height, self->count);
	// if (self.wait <= 0) self.wait = 2; // Default pre-message time
	if (self->wait <= 0.0f)
	{
		self.set (&qfields::wait, 2.0f);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_reset = ad_trigger_counter_reset;
	self.set (&qfields::ad_estate_reset, G->ad_trigger_counter_reset);
	// if (!self.ad_estate) self.ad_estate = ad_ESTATE_ON;
	if (!QI(self->ad_estate))
	{
		self.set (&qfields::ad_estate, G->TRUE_);
	}
	// if (self.spawnflags & ad_TRIG_COUNTSTARTDIS) self.ad_estate = ad_ESTATE_DISABLE;
	if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		self.set (&qfields::ad_estate, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_use = ad_trigger_counter_delay;
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		self.set (&qfields::ad_estate_use, G->ad_trigger_counter_delay);
		// else self.ad_estate_use = ad_trigger_counter_use;
	}
	else
	{
		self.set (&qfields::ad_estate_use, G->ad_trigger_counter_use);
		// self.think = ad_trigger_counter_setup;
	}
	self.set (&qfields::think, G->ad_trigger_counter_setup);
	// self.nextthink = time + 0.5 + random();
	t0 = QI(G->time + 0.5f);
	t0 = QI(QF(t0) + qbi::random());
	self.set (&qfields::nextthink, QF(t0));
	// };
}

// ad/ad_targets.qc:470
void ad_trigger_timer_updateno (float ad_tvalue, int ad_tdstr)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_timer_updateno, 2);
	int ad_tdfind, ad_tself, ad_tother;
	// if (ad_tdstr == "") return;
	if (QCPP_SEQ(ad_tdstr, QSTR(53425, "")))
	{
		return;
	}
	// self.ad_targetnumber = ad_tvalue;
	game::self ().set (&qfields::ad_targetnumber, ad_tvalue);
	// ad_tdfind = find(world, targetname, ad_tdstr);
	ad_tdfind = QBUILTINI(qb::find, G->world, fld::targetname, ad_tdstr);
	// if (ad_tdfind.ad_classtype == ad_CT_TARGETNUMBER) {
	if (E(ad_tdfind)->ad_classtype == G->ad_CT_TARGETNUMBER)
	{
		// ad_tself = self; ad_tother = other;
		ad_tself = G->self.ofs ();
		ad_tother = G->other.ofs ();
		// self = ad_tdfind; other = ad_tself;
		G->self = Ent (ad_tdfind);
		G->other = Ent (ad_tself);
		// self.use();
		QCALLD(E(G->self)->use);
		// self = ad_tself; other = ad_tother;
		G->self = Ent (ad_tself);
		G->other = Ent (ad_tother);
	}
	// };
}

// ad/ad_targets.qc:486
void ad_trigger_timer_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_timer_think, 4);
	const Ent self = game::self ();
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.state == ad_STATE_OFF) return;
	if (self->state == G->VR_ATT_DAGGER_)
	{
		return;
	}
	// self.ad_attack_finished = time - self.count;
	self.set (&qfields::ad_attack_finished, G->time - self->count);
	// ad_trigger_timer_updateno(self.ad_attack_finished, self.ad_timertarget);
	qc::ad_trigger_timer_updateno(self->ad_attack_finished, QI(self->ad_timertarget.bits ()));
	// self.think = ad_trigger_timer_think;
	self.set (&qfields::think, G->ad_trigger_timer_think);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_targets.qc:499
void ad_trigger_timer_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_timer_use, 3);
	const Ent self = game::self ();
	float t0;
	int t1;
	// if (self.ad_meleetimer > time) { self.ad_meleeattack = ad_TRUE; return; }
	if (self->ad_meleetimer > G->time)
	{
		self.set (&qfields::ad_meleeattack, G->TRUE_);
		return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.state == ad_STATE_OFF) {
	if (self->state == G->VR_ATT_DAGGER_)
	{
		// self.state = ad_STATE_ON;
		self.set (&qfields::state, G->TRUE_);
		// self.count = time;
		self.set (&qfields::count, G->time);
		// self.ad_attack_finished = 0;
		self.set (&qfields::ad_attack_finished, 0.0f);
		// if (ad_activator.flags & ad_FL_CLIENT) self.owner = ad_activator;
		if ((float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			self.set (&qfields::owner, G->ad_activator);
			// else self.owner = ad_client_ent;
		}
		else
		{
			self.set (&qfields::owner, G->ad_client_ent);
			// if (self.ad_startmsg != "" ) ad_centerprint(self.owner, self.ad_startmsg);
		}
		if (QI(QCPP_SNE(self->ad_startmsg, QSTR(53425, ""))))
		{
			qc::ad_centerprint(QI(self->owner.bits ()), QI(self->ad_startmsg.bits ()));
		}
		// if (self.ad_timertarget != "") ad_trigger_timer_think();
		if (!QI(QCPP_SNE(self->ad_timertarget, QSTR(53425, "")))) goto s516474;
		qc::ad_trigger_timer_think();
		// };
		return;
	}
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.ad_attack_finished = time - self.count;
	t1 = QCPP_ADDRESS(G->self, fld::ad_attack_finished, 516419);
	QCPP_STOREP(t1, QI(G->time - self->count));
	// ad_trigger_timer_updateno(self.ad_attack_finished, self.ad_timertarget);
	qc::ad_trigger_timer_updateno(self->ad_attack_finished, QI(self->ad_timertarget.bits ()));
	// if (ad_activator.flags & ad_FL_CLIENT) self.owner = ad_activator;
	if ((float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		self.set (&qfields::owner, G->ad_activator);
		// else self.owner = ad_client_ent;
	}
	else
	{
		self.set (&qfields::owner, G->ad_client_ent);
		// if (self.message != "") ad_centerprint(self.owner, self.message);
	}
	if (QI(QCPP_SNE(self->message, QSTR(53425, ""))))
	{
		qc::ad_centerprint(QI(self->owner.bits ()), QI(self->message.bits ()));
	}
	// if (self.waitmin > 0 && self.ad_attack_finished <= self.waitmin)
	t0 = self->waitmin > 0.0f;
	if (QI(t0))
	{
		t1 = QI(self->ad_attack_finished <= self->waitmin);
	}
	if (t0 && QF(t1))
	{
		// ad_trigger_strs(self.target, self.owner);
		qc::ad_trigger_strs(QI(self->target.bits ()), QI(self->owner.bits ()));
		// };
		return;
	}
	// else if (self.ad_waitmin2 > 0 && self.ad_attack_finished <= self.ad_waitmin2)
	t0 = self->ad_waitmin2 > 0.0f;
	if (QI(t0))
	{
		t1 = QI(self->ad_attack_finished <= self->ad_waitmin2);
	}
	if (t0 && QF(t1))
	{
		// ad_trigger_strs(self.ad_target2, self.owner);
		qc::ad_trigger_strs(QI(self->ad_target2.bits ()), QI(self->owner.bits ()));
		// };
		return;
	}
	// else if (self.ad_waitmin3 > 0 && self.ad_attack_finished <= self.ad_waitmin3)
	t0 = self->ad_waitmin3 > 0.0f;
	if (QI(t0))
	{
		t1 = QI(self->ad_attack_finished <= self->ad_waitmin3);
	}
	if (t0 && QF(t1))
	{
		// ad_trigger_strs(self.ad_target3, self.owner);
		qc::ad_trigger_strs(QI(self->ad_target3.bits ()), QI(self->owner.bits ()));
	}
	// };
s516474:
}

// ad/ad_targets.qc:542
void ad_trigger_timer_delay ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_timer_delay, 4);
	const Ent self = game::self ();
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
	// self.ad_estate_use = ad_trigger_timer_use;
	self.set (&qfields::ad_estate_use, G->ad_trigger_timer_use);
	// };
}

// ad/ad_targets.qc:555
void ad_trigger_timer_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_timer_off, 7);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// ad_trigger_timer_updateno(0, self.ad_timertarget);
	qc::ad_trigger_timer_updateno(0.0f, QI(self->ad_timertarget.bits ()));
	// };
}

// ad/ad_targets.qc:564
void ad_trigger_timer_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_timer_on, 7);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// ad_trigger_timer_updateno(0, self.ad_timertarget);
	qc::ad_trigger_timer_updateno(0.0f, QI(self->ad_timertarget.bits ()));
	// };
}

// ad/ad_targets.qc:573
void ad_trigger_timer_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_timer_setup, 5);
	const Ent self = game::self ();
	// self.ad_meleetimer = 0;
	self.set (&qfields::ad_meleetimer, 0.0f);
	// ad_trigger_timer_updateno(self.waitmin, self.noise);
	qc::ad_trigger_timer_updateno(self->waitmin, QI(self->noise.bits ()));
	// ad_trigger_timer_updateno(self.ad_waitmin2, self.noise2);
	qc::ad_trigger_timer_updateno(self->ad_waitmin2, QI(self->noise2.bits ()));
	// ad_trigger_timer_updateno(self.ad_waitmin3, self.noise3);
	qc::ad_trigger_timer_updateno(self->ad_waitmin3, QI(self->noise3.bits ()));
	// if (self.ad_meleeattack == ad_TRUE) ad_trigger_timer_use();
	if (self->ad_meleeattack == G->TRUE_)
	{
		qc::ad_trigger_timer_use();
	}
	// };
}

// ad/ad_targets.qc:586
void ad_trigger_timer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_timer, 5);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t2 = F(86476); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_classtype = ad_CT_TRIGTIMER;
	self.set (&qfields::ad_classtype, G->ad_CT_TRIGTIMER);
	// self.ad_classgroup = ad_CG_TARGETS;
	self.set (&qfields::ad_classgroup, G->ad_CG_TARGETS);
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[TIMER]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68340, "....... targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.target == "") {
	if (QCPP_SEQ(self->target, QSTR(53425, "")))
	{
		// dprint("\b[TIMER]\b 1st event not defined!\n");
		QBUILTIN(qb::dprint, QSTR(68341, "....... 1st event not defined!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.waitmin <= 0) self.waitmin = 1;
	if (self->waitmin <= 0.0f)
	{
		self.set (&qfields::waitmin, 1.0f);
	}
	// if ((self.ad_waitmin2 > 0 && self.ad_waitmin2 <= self.waitmin) ||
	t0 = QI(self->ad_waitmin2 > 0.0f);
	if (t0)
	{
		t2 = self->waitmin;
		t1 = self->ad_waitmin2 <= t2;
	}
	t0 = QI(QF(t0) && t1);
	if (!t0)
	{
		// (self.ad_waitmin3 > 0 && self.ad_waitmin3 <= self.waitmin) ||
		t1 = self->ad_waitmin3 > 0.0f && self->ad_waitmin3 <= self->waitmin;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		// (self.ad_waitmin3 > 0 && self.ad_waitmin3 <= self.ad_waitmin2) ) {
		t1 = self->ad_waitmin3 > 0.0f && self->ad_waitmin3 <= self->ad_waitmin2;
	}
	if (QF(t0) || t1)
	{
		// dprint("\b[TIMER]\b Event times out of sync!\n");
		QBUILTIN(qb::dprint, QSTR(68342, "....... Event times out of sync!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.ad_nodebuginfo = ad_TRUE;
	self.set (&qfields::ad_nodebuginfo, G->TRUE_);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// if (self.spawnflags & ad_TRIG_COUNTSTARTDIS) self.ad_estate = ad_ESTATE_DISABLE;
	if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		self.set (&qfields::ad_estate, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate = ad_ESTATE_OFF;
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
		// else self.ad_estate = ad_ESTATE_ON;
	}
	else
	{
		self.set (&qfields::ad_estate, G->TRUE_);
		// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_use = ad_trigger_timer_delay;
	}
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		self.set (&qfields::ad_estate_use, G->ad_trigger_timer_delay);
		// else self.ad_estate_use = ad_trigger_timer_use;
	}
	else
	{
		self.set (&qfields::ad_estate_use, G->ad_trigger_timer_use);
		// self.ad_estate_on = ad_trigger_timer_on;
	}
	self.set (&qfields::ad_estate_on, G->ad_trigger_timer_on);
	// self.ad_estate_off = ad_trigger_timer_off;
	self.set (&qfields::ad_estate_off, G->ad_trigger_timer_off);
	// self.ad_estate_reset = ad_trigger_timer_on;
	self.set (&qfields::ad_estate_reset, G->ad_trigger_timer_on);
	// if (self.ad_spawndelay < 0.1) self.ad_spawndelay = 0.5;
	if (self->ad_spawndelay < 0.100000001f)
	{
		self.set (&qfields::ad_spawndelay, 0.5f);
	}
	// self.ad_meleetimer = time + self.ad_spawndelay;
	self.set (&qfields::ad_meleetimer, G->time + self->ad_spawndelay);
	// self.think = ad_trigger_timer_setup;
	self.set (&qfields::think, G->ad_trigger_timer_setup);
	// self.nextthink = self.ad_meleetimer;
	self.set (&qfields::nextthink, self->ad_meleetimer);
	// };
}

// ad/ad_targets.qc:669
void ad_trigger_engine_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_engine_fire, 8);
	const Ent self = game::self ();
	int t0;
	// self.aflag = ad_FALSE;
	self.set (&qfields::aflag, 0.0f);
	// if (self.spawnflags & ad_TRIG_ENGFITZ && ad_engine == ad_ENG_FITZ) self.aflag = ad_TRUE;
	t0 = QI((float)((int)self->spawnflags & (int)G->TRUE_));
	if (QF(t0) && (G->ad_engine == G->TRUE_))
	{
		self.set (&qfields::aflag, G->TRUE_);
		// else if (self.spawnflags & ad_TRIG_ENGDP && ad_engine == ad_ENG_DPEXT) self.aflag = ad_TRUE;
	}
	else
	{
		t0 = QI((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_));
		if (QF(t0) && (G->ad_engine == G->VR_ATT_DAGGER_))
		{
			self.set (&qfields::aflag, G->TRUE_);
			// else if (self.spawnflags & ad_TRIG_ENGFTE && ad_engine == ad_ENG_DPEXT) {
		}
		else
		{
			t0 = QI((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
			if (QF(t0) && (G->ad_engine == G->VR_ATT_DAGGER_))
			{
				// if (ad_checkextension("FTE_SV_POINTPARTICLES")) self.aflag = ad_TRUE;
				t0 = QI(QBUILTINF(qb::ad_checkextension, QSTR(67286, "FTE_SV_POINTPARTICLES")) != 0.0f);
				if (t0)
				{
					self.set (&qfields::aflag, G->TRUE_);
				}
				// if (self.aflag == ad_TRUE) {
			}
		}
	}
	if (self->aflag == G->TRUE_)
	{
		// if (self.spawnflags & ad_TRIG_ENGRAIN && !ad_ext_dprain) self.aflag = ad_FALSE;
		t0 = QI((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		if (QF(t0) && (!G->ad_ext_dprain))
		{
			self.set (&qfields::aflag, 0.0f);
		}
		// if (self.spawnflags & ad_TRIG_ENGSNOW && !ad_ext_dpsnow) self.aflag = ad_FALSE;
		t0 = QI((float)((int)self->spawnflags & (int)G->FL_MONSTER_));
		if (QF(t0) && (!G->ad_ext_dpsnow))
		{
			self.set (&qfields::aflag, 0.0f);
		}
		// if (self.spawnflags & (ad_TRIG_ENGRAIN | ad_TRIG_ENGSNOW)) {
		if ((float)((int)self->spawnflags & (int)48.0f) != 0.0f)
		{
			// if (ad_query_weathersystem() == ad_FALSE) self.aflag = ad_FALSE;
			F(OFS_RETURN) = qc::ad_query_weathersystem();
			if (F(OFS_RETURN) == G->cVR_OffHand)
			{
				self.set (&qfields::aflag, 0.0f);
			}
			// if (self.aflag == ad_TRUE) {
		}
		if (self->aflag == G->TRUE_)
		{
			// if (self.wait < 0) {
			if (self->wait < 0.0f)
			{
				// self.ad_attack_finished = ad_LARGE_TIMER;
				self.set (&qfields::ad_attack_finished, G->ad_LARGE_TIMER);
				// self.ad_estate = ad_ESTATE_OFF;
				self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
				// else self.ad_attack_finished = time + self.waitmin;
			}
			else
			{
				self.set (&qfields::ad_attack_finished, G->time + self->waitmin);
				// if (self.target != "") ad_trigger_strs(self.target, self.ad_bmodel_act);
			}
			if (QI(QCPP_SNE(self->target, QSTR(53425, ""))))
			{
				qc::ad_trigger_strs(QI(self->target.bits ()), QI(self->ad_bmodel_act.bits ()));
			}
			// };
		}
	}
}

// ad/ad_targets.qc:711
void ad_trigger_engine_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_engine_use, 4);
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
	// if (self.delay > 0) {
	if (self->delay > 0.0f)
	{
		// self.think = ad_trigger_engine_fire;
		self.set (&qfields::think, G->ad_trigger_engine_fire);
		// self.nextthink = time + self.delay;
		self.set (&qfields::nextthink, G->time + self->delay);
		// };
		return;
	}
	// else ad_trigger_engine_fire();
	qc::ad_trigger_engine_fire();
	// };
}

// ad/ad_targets.qc:725
void ad_trigger_engine ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_engine, 5);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CR_TRIGENG;
	self.set (&qfields::ad_classtype, G->ad_CR_TRIGENG);
	// self.ad_classgroup = ad_CG_TARGETS;
	self.set (&qfields::ad_classgroup, G->ad_CG_TARGETS);
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[TRIG_ENG]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68343, ".......... targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.waitmin <= 0) self.waitmin = 1;
	if (self->waitmin <= 0.0f)
	{
		self.set (&qfields::waitmin, 1.0f);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_engine_use;
	self.set (&qfields::ad_estate_use, G->ad_trigger_engine_use);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// };
}

// ad/ad_targets.qc:765
void ad_trigger_playerparticles_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_playerparticles_use, 4);
	const Ent self = game::self ();
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// if (!ad_ext_ftepart) return;
	if (!QI(G->ad_ext_ftepart))
	{
		return;
	}
	// self.enemy = other;
	self.set (&qfields::enemy, G->other);
	// if (!self.enemy.ad_entattachment) {
	if (!E(self->enemy)->ad_entattachment)
	{
		// self.enemy.ad_entattachment = spawn();
		t0 = self->enemy.bits ();
		QBUILTIN(qb::spawn);
		Ent (QI(t0)).set (&qfields::ad_entattachment, Ent (I(OFS_RETURN)));
		// self.enemy.ad_entattachment.owner = self;
		Ent (E(self->enemy)->ad_entattachment).set (&qfields::owner, G->self);
		// self.enemy.ad_entattachment.solid = ad_SOLID_NOT;
		Ent (E(self->enemy)->ad_entattachment).set (&qfields::solid, 0.0f);
		// self.enemy.ad_entattachment.movetype = ad_MOVETYPE_NOCLIP;
		Ent (E(self->enemy)->ad_entattachment).set (&qfields::movetype, G->FL_CLIENT_);
		// self.enemy.ad_entattachment.mdl = ad_MODEL_EMPTY;
		Ent (E(self->enemy)->ad_entattachment).set (&qfields::mdl, game::Str (G->ad_MODEL_EMPTY));
		// setmodel(self.enemy.ad_entattachment, self.enemy.ad_entattachment.mdl);
		QBUILTIN(qb::setmodel, E(self->enemy)->ad_entattachment.bits (), E(E(self->enemy)->ad_entattachment)->mdl.bits ());
		// setorigin(self.enemy.ad_entattachment, self.enemy.origin);
		t1 = self->enemy.ofs ();
		QBUILTIN(qb::setorigin, E(self->enemy)->ad_entattachment.bits (), E(t1)->origin);
		// setsize(self.enemy.ad_entattachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, E(self->enemy)->ad_entattachment.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	}
	// if (self.state == ad_TRUE || self.enemy.ad_entactive == ad_FALSE) {
	t0 = self->state == G->TRUE_;
	if (!QI(t0))
	{
		t1 = QI(E(self->enemy)->ad_entactive == G->cVR_OffHand);
	}
	if (t0 || QF(t1))
	{
		// self.enemy.ad_entactive = ad_TRUE;
		Ent (self->enemy).set (&qfields::ad_entactive, G->TRUE_);
		// self.enemy.ad_entattachment.angles = self.mangle;
		Ent (E(self->enemy)->ad_entattachment).set (&qfields::angles, self->mangle);
		// self.enemy.ad_entattachment.noise = self.noise;
		Ent (E(self->enemy)->ad_entattachment).set (&qfields::noise, self->noise);
		// self.enemy.ad_entattachment.ad_emiteffectnum = particleeffectnum(self.noise);
		t0 = E(self->enemy)->ad_entattachment.bits ();
		QBUILTIN(qb::particleeffectnum, self->noise.bits ());
		Ent (QI(t0)).set (&qfields::ad_emiteffectnum, F(OFS_RETURN));
		// else {
		// self.enemy.ad_entactive = ad_FALSE;
	}
	else
	{
		Ent (self->enemy).set (&qfields::ad_entactive, 0.0f);
		// self.ad_entattachment.ad_emiteffectnum = particleeffectnum("");
		t0 = self->ad_entattachment.bits ();
		QBUILTIN(qb::particleeffectnum, QSTR(53425, ""));
		Ent (QI(t0)).set (&qfields::ad_emiteffectnum, F(OFS_RETURN));
		// if (self.target != "") ad_trigger_strs(self.target, self.enemy);
	}
	if (QI(QCPP_SNE(self->target, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(self->target.bits ()), QI(self->enemy.bits ()));
	}
	// if (self.wait < 0) {
	if (self->wait < 0.0f)
	{
		// self.ad_attack_finished = ad_LARGE_TIMER;
		self.set (&qfields::ad_attack_finished, G->ad_LARGE_TIMER);
		// self.ad_estate_off();
		QCALLD(self->ad_estate_off);
	}
	// };
}

// ad/ad_targets.qc:818
void ad_trigger_playerparticles_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_playerparticles_off, 3);
	const Ent self = game::self ();
	int t0;
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// if (!ad_ext_ftepart) return;
	if (!QI(G->ad_ext_ftepart))
	{
		return;
	}
	// if (self.enemy.flags & ad_FL_CLIENT) {
	if ((float)((int)E(self->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.enemy.ad_entactive = ad_FALSE;
		Ent (self->enemy).set (&qfields::ad_entactive, 0.0f);
		// if (self.enemy.ad_entattachment)
		if (E(self->enemy)->ad_entattachment)
		{
			// self.enemy.ad_entattachment.ad_emiteffectnum = particleeffectnum("");
			t0 = E(self->enemy)->ad_entattachment.ofs ();
			QBUILTIN(qb::particleeffectnum, QSTR(53425, ""));
			Ent (t0).set (&qfields::ad_emiteffectnum, F(OFS_RETURN));
		}
		// };
	}
}

// ad/ad_targets.qc:833
void ad_trigger_playerparticles ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_playerparticles, 5);
	const Ent self = game::self ();
	int t0;
	// self.ad_classtype = ad_CT_TRIGPLAYPART;
	self.set (&qfields::ad_classtype, G->ad_CT_TRIGPLAYPART);
	// self.ad_classgroup = ad_CG_TARGETS;
	self.set (&qfields::ad_classgroup, G->ad_CG_TARGETS);
	// if (!ad_ext_ftepart) return;
	if (!QI(G->ad_ext_ftepart))
	{
		return;
	}
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[TRIG_PLAYPART]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68344, "............... targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.noise == "") {
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// dprint("\b[TRIG_PLAYPART]\b particle name missing!\n");
		QBUILTIN(qb::dprint, QSTR(68345, "............... particle name missing!\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (ad_checkextension("FTE_SV_POINTPARTICLES"))
	t0 = QI(QBUILTINF(qb::ad_checkextension, QSTR(67286, "FTE_SV_POINTPARTICLES")) != 0.0f);
	if (t0)
	{
		// particleeffectnum(self.noise);
		QBUILTIN(qb::particleeffectnum, self->noise.bits ());
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_playerparticles_use;
	self.set (&qfields::ad_estate_use, G->ad_trigger_playerparticles_use);
	// self.ad_estate_off = ad_trigger_playerparticles_off;
	self.set (&qfields::ad_estate_off, G->ad_trigger_playerparticles_off);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// };
}

// ad/ad_targets.qc:889
void ad_trigger_lightstyle_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_lightstyle_use, 4);
	const Ent self = game::self ();
	float t0 = F(77499); // (read before written on a path: the VM's slot)
	float t1;
	int t2 = I(86476); // (read before written on a path: the VM's slot)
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
	// if (self.ad_customstyle_remap > 0 && self.style > 0) {
	t1 = self->ad_customstyle_remap > 0.0f;
	if (QI(t1))
	{
		t0 = self->style > 0.0f;
	}
	if (t1 && t0)
	{
		// self.ad_customstyle_string = ad_light_style_str[self.ad_customstyle_remap];
		qc::ArrayGet_ad_light_style_str(self->ad_customstyle_remap);
		self.set (&qfields::ad_customstyle_string, game::Str (I(OFS_RETURN)));
		// dprint("\b[TRIG_LS]\b remap ("); dprint(ftos(self.ad_customstyle_remap));
		QBUILTIN(qb::dprint, QSTR(68346, "......... remap ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->ad_customstyle_remap));
		// dprint(") string ("); dprint(self.ad_customstyle_string);
		QBUILTIN(qb::dprint, QSTR(68253, ") string ("));
		QBUILTIN(qb::dprint, self->ad_customstyle_string.bits ());
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (self.ad_customstyle_string != "") {
	if (QI(QCPP_SNE(self->ad_customstyle_string, QSTR(53425, ""))))
	{
		// ad_light_style_str[self.style] = self.ad_customstyle_string;
		t0 = self->ad_customstyle_string.bits ();
		qc::ArraySet_ad_light_style_str(self->style, QI(t0));
		// if (self.ad_customstyle_update == 0 || (self.ad_customstyle_update == 2 && self.enemy.ad_estate == ad_ESTATE_ON))
		t1 = self->ad_customstyle_update == 0.0f;
		if (!QI(t1))
		{
			t0 = self->ad_customstyle_update == 2.0f;
			if (QI(t0))
			{
				t2 = QI(E(self->enemy)->ad_estate == G->TRUE_);
			}
			t0 = t0 && QF(t2);
		}
		if (t1 || t0)
		{
			// lightstyle(self.style, self.ad_customstyle_string);
			QBUILTIN(qb::lightstyle, self->style, self->ad_customstyle_string.bits ());
		}
		// dprint("\b[TRIG_LS]\b style ("); dprint(ftos(self.style));
		QBUILTIN(qb::dprint, QSTR(68347, "......... style ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->style));
		// dprint(") string ("); dprint(self.ad_customstyle_string);
		QBUILTIN(qb::dprint, QSTR(68253, ") string ("));
		QBUILTIN(qb::dprint, self->ad_customstyle_string.bits ());
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (self.ad_target2 != "") ad_trigger_strs(self.ad_target2, other);
	if (QI(QCPP_SNE(self->ad_target2, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(self->ad_target2.bits ()), G->other.ofs ());
	}
	// if (self.wait < 0) {
	if (self->wait < 0.0f)
	{
		// self.ad_attack_finished = ad_LARGE_TIMER;
		self.set (&qfields::ad_attack_finished, G->ad_LARGE_TIMER);
		// self.ad_estate_off();
		QCALLD(self->ad_estate_off);
	}
	// };
}

// ad/ad_targets.qc:929
void ad_trigger_lightstyle_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_lightstyle_setup, 3);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.style < 0 || self.style >= ad_LIGHT_MAXLIGHTSTYLE) {
	t0 = self->style < 0.0f;
	if (!QI(t0))
	{
		t1 = self->style >= G->QVR_VRBITS0_OFFHAND_RELOADING_;
	}
	if (t0 || t1)
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// dprint("\b[TRIG_LS]\b light style ("); dprint(ftos(self.style));
		QBUILTIN(qb::dprint, QSTR(68348, "......... light style ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->style));
		// dprint(") out of range!\n");
		QBUILTIN(qb::dprint, QSTR(68255, ") out of range!\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// else if (self.ad_customstyle_remap < 0 || self.ad_customstyle_remap >= ad_LIGHT_MAXLIGHTSTYLE) {
	t0 = self->ad_customstyle_remap < 0.0f;
	if (!QI(t0))
	{
		t1 = self->ad_customstyle_remap >= G->QVR_VRBITS0_OFFHAND_RELOADING_;
	}
	if (t0 || t1)
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// dprint("\b[TRIG_LS]\b remap style ("); dprint(ftos(self.ad_customstyle_remap));
		QBUILTIN(qb::dprint, QSTR(68349, "......... remap style ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->ad_customstyle_remap));
		// dprint(") out of range!\n");
		QBUILTIN(qb::dprint, QSTR(68255, ") out of range!\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.target != "") {
	if (QI(QCPP_SNE(self->target, QSTR(53425, ""))))
	{
		// self.enemy = find(world, targetname, self.target);
		QBUILTIN(qb::find, G->world, fld::targetname, self->target.bits ());
		self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
		// if (self.enemy) {
		if (self->enemy)
		{
			// if (self.enemy.targetname != "" && self.enemy.style >= 0 &&
			t0 = QCPP_SNE(E(self->enemy)->targetname, QSTR(53425, ""));
			if (QI(t0))
			{
				t1 = E(self->enemy)->style >= 0.0f;
			}
			t0 = t0 && t1;
			if (QI(t0))
			{
				// self.enemy.style < ad_LIGHT_MAXLIGHTSTYLE ) {
				t1 = E(self->enemy)->style < G->QVR_VRBITS0_OFFHAND_RELOADING_;
			}
			if (t0 && t1)
			{
				// self.style = self.enemy.style;
				t1 = QF(QCPP_ADDRESS(G->self, fld::style, 517124));
				QCPP_STOREP(QI(t1), QI(E(self->enemy)->style));
				// else {
				// dprint("\b[TRIG_LS]\b target not valid switch light!\n");
			}
			else
			{
				QBUILTIN(qb::dprint, QSTR(68350, "......... target not valid switch light!\n"));
				// self.enemy = world;
				self.set (&qfields::enemy, G->world);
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
		self.set (&qfields::enemy, G->world);
		// if (self.ad_customstyle_remap > 0 && self.ad_customstyle_remap == self.style) {
	}
	if (self->ad_customstyle_remap > 0.0f && self->ad_customstyle_remap == self->style)
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// dprint("\b[TRIG_LS]\b remap and style are the same!\n");
		QBUILTIN(qb::dprint, QSTR(68352, "......... remap and style are the same!\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_lightstyle_use;
	self.set (&qfields::ad_estate_use, G->ad_trigger_lightstyle_use);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// };
}

// ad/ad_targets.qc:984
void ad_trigger_lightstyle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_lightstyle, 5);
	const Ent self = game::self ();
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_classtype = ad_CT_TRIGLIGHTSTYLE;
	self.set (&qfields::ad_classtype, G->ad_CT_TRIGLIGHTSTYLE);
	// self.ad_classgroup = ad_CG_TARGETS;
	self.set (&qfields::ad_classgroup, G->ad_CG_TARGETS);
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[TRIG_LS]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68353, "......... targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.ad_customstyle_remap < 1 && self.ad_customstyle_string == "") {
	t0 = QI(self->ad_customstyle_remap < 1.0f);
	if (t0)
	{
		t1 = QI(QCPP_SEQ(self->ad_customstyle_string, QSTR(53425, "")));
	}
	if (QF(t0) && QF(t1))
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// dprint("\b[TRIG_LS]\b remap or string missing!\n");
		QBUILTIN(qb::dprint, QSTR(68354, "......... remap or string missing!\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// self.think = ad_trigger_lightstyle_setup;
	self.set (&qfields::think, G->ad_trigger_lightstyle_setup);
	// self.nextthink = time + 0.5;
	self.set (&qfields::nextthink, G->time + 0.5f);
	// };
}

// ad/ad_targets.qc:1026
void ad_trigger_clientmsg_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_clientmsg_use, 4);
	const Ent self = game::self ();
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// msg_entity = self;
	G->msg_entity = G->self;
	// WriteByte (ad_MSG_ALL, ad_SVC_CENTERPRINT);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_CELLS_);
	// WriteString (ad_MSG_ALL, self.message);
	qc::WriteString(G->VR_ATT_DAGGER_, QI(self->message.bits ()));
	// if (self.noise != "") sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	if (QI(QCPP_SNE(self->noise, QSTR(53425, ""))))
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	}
	// };
}

// ad/ad_targets.qc:1040
void ad_trigger_clientmsg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_clientmsg, 5);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_TRIGCLMSG;
	self.set (&qfields::ad_classtype, G->ad_CT_TRIGCLMSG);
	// self.ad_classgroup = ad_CG_TARGETS;
	self.set (&qfields::ad_classgroup, G->ad_CG_TARGETS);
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[TRIG_MSG]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68355, ".......... targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.sounds == 0) self.sounds = 4;
	if (self->sounds == 0.0f)
	{
		self.set (&qfields::sounds, 4.0f);
	}
	// ad_trigger_bmodel_sounds();
	qc::ad_trigger_bmodel_sounds();
	// if (self.message == "") self.message = "Default Trigger Message!\n";
	if (QCPP_SEQ(self->message, QSTR(53425, "")))
	{
		self.set (&qfields::message, game::Str (QSTR(68356, "Default Trigger Message!\n")));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_clientmsg_use;
	self.set (&qfields::ad_estate_use, G->ad_trigger_clientmsg_use);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// };
}

// ad/ad_targets.qc:1080
void ad_trigger_cdtrack_change ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_cdtrack_change, 4);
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
}

// ad/ad_targets.qc:1090
void ad_trigger_cdtrack_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_cdtrack_use, 4);
	const Ent self = game::self ();
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// ad_trig_cdtrack = self.count;
	G->ad_trig_cdtrack = self->count;
	// ad_trigger_cdtrack_change();
	qc::ad_trigger_cdtrack_change();
	// };
}

// ad/ad_targets.qc:1103
void ad_trigger_cdtrack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_cdtrack, 5);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_TRIGCDTRACK;
	self.set (&qfields::ad_classtype, G->ad_CT_TRIGCDTRACK);
	// self.ad_classgroup = ad_CG_TARGETS;
	self.set (&qfields::ad_classgroup, G->ad_CG_TARGETS);
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[TRIG_CD]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68357, "......... targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// self.count = fabs(rint(self.count));
	F(OFS_RETURN) = qbi::fabs(qbi::rint(self->count));
	self.set (&qfields::count, F(OFS_RETURN));
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_cdtrack_use;
	self.set (&qfields::ad_estate_use, G->ad_trigger_cdtrack_use);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// };
}

// ad/ad_targets.qc:1139
void ad_trigger_skybox_change (int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_skybox_change, 2);
	bool t0;
	// if (VR_AD_Skybox(ad_targ)) return;
	t0 = qc::VR_AD_Skybox(ad_targ) != 0.0f;
	if (t0)
	{
		return;
	}
	// stuffcmd(ad_targ, "sky ");
	qc::stuffcmd(ad_targ, QSTR(68358, "sky "));
	// stuffcmd(ad_targ, ad_trig_skybox);
	qc::stuffcmd(ad_targ, G->ad_trig_skybox.id ());
	// stuffcmd(ad_targ, "\n");
	qc::stuffcmd(ad_targ, QSTR(53510, "\n"));
	// };
}

// ad/ad_targets.qc:1150
void ad_trigger_skybox_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_skybox_use, 4);
	const Ent self = game::self ();
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (ad_activator.ad_classtype == ad_CT_PLAYER) self.enemy = ad_activator;
	if (E(G->ad_activator)->ad_classtype == G->AID_PLASMA_)
	{
		self.set (&qfields::enemy, G->ad_activator);
	}
	// if (!self.enemy) {
	if (!self->enemy)
	{
		// self.enemy = find(world,targetname,"player");
		QBUILTIN(qb::find, G->world, fld::targetname, QSTR(53483, "player"));
		self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
		// if (self.enemy.ad_classtype != ad_CT_PLAYER) return;
		if (E(self->enemy)->ad_classtype != G->AID_PLASMA_)
		{
			return;
		}
		// ad_trig_skybox = self.message;
	}
	G->ad_trig_skybox = self->message;
	// ad_trigger_skybox_change(self.enemy);
	qc::ad_trigger_skybox_change(QI(self->enemy.bits ()));
	// };
}

// ad/ad_targets.qc:1170
void ad_trigger_skybox ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_skybox, 5);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_TRIGSKYBOX;
	self.set (&qfields::ad_classtype, G->ad_CT_TRIGSKYBOX);
	// self.ad_classgroup = ad_CG_TARGETS;
	self.set (&qfields::ad_classgroup, G->ad_CG_TARGETS);
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[TRIG_SKYBOX]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68359, "............. targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.message == "") self.message = "Sky";
	if (QCPP_SEQ(self->message, QSTR(53425, "")))
	{
		self.set (&qfields::message, game::Str (QSTR(68360, "Sky")));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_skybox_use;
	self.set (&qfields::ad_estate_use, G->ad_trigger_skybox_use);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// };
}

// ad/ad_targets.qc:1206
void ad_trigger_itemrespawnupd_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_itemrespawnupd_use, 4);
	const Ent self = game::self ();
	int t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.enemy = find (world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, self->target.bits ());
	self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
	// while(self.enemy) {
	for (;;)
	{
		frame.loop (2);
		if (!self->enemy) break;
		// if (self.enemy.flags & ad_FL_ITEM) {
		if ((float)((int)E(self->enemy)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
		{
			// if (self.spawnflags & ad_ITEM_RESPAWN) {
			if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
			{
				// self.enemy.spawnflags = self.enemy.spawnflags | ad_ITEM_RESPAWN;
				Ent (self->enemy).set (&qfields::spawnflags, (float)((int)E(self->enemy)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
				// else {
				// self.enemy.spawnflags = self.enemy.spawnflags - (self.enemy.spawnflags & ad_ITEM_RESPAWN);
			}
			else
			{
				t1 = QI(E(self->enemy)->spawnflags - (float)((int)E(self->enemy)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
				Ent (self->enemy).set (&qfields::spawnflags, QF(t1));
				// self.enemy = find (self.enemy, targetname, self.target);
			}
		}
		QBUILTIN(qb::find, self->enemy.bits (), fld::targetname, self->target.bits ());
		self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
	}
	// }
	// };
}

// ad/ad_targets.qc:1229
void ad_trigger_itemrespawnupd ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_itemrespawnupd, 5);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_TRIGITEMFLAG;
	self.set (&qfields::ad_classtype, G->ad_CT_TRIGITEMFLAG);
	// self.ad_classgroup = ad_CG_TARGETS;
	self.set (&qfields::ad_classgroup, G->ad_CG_TARGETS);
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[ITEM_RESPN]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68361, "............ targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.target == "") {
	if (QCPP_SEQ(self->target, QSTR(53425, "")))
	{
		// dprint("\b[ITEM_RESPN]\b target missing!\n");
		QBUILTIN(qb::dprint, QSTR(68362, "............ target missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_itemrespawnupd_use;
	self.set (&qfields::ad_estate_use, G->ad_trigger_itemrespawnupd_use);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// };
}

// ad/ad_targets.qc:1271
void ad_trigger_monstermovespeed_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monstermovespeed_use, 4);
	const Ent self = game::self ();
	float t0, t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.enemy = find (world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, self->target.bits ());
	self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
	// while(self.enemy) {
	for (;;)
	{
		frame.loop (2);
		if (!self->enemy) break;
		// if (self.enemy.flags & ad_FL_MONSTER && self.enemy.health > 0) {
		t0 = (float)((int)E(self->enemy)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(self->enemy)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// if (self.state == 0) {
			if (self->state == 0.0f)
			{
				// if (self.enemy.ad_movespeed < 1) self.enemy.ad_movespeed = 1;
				if (E(self->enemy)->ad_movespeed < 1.0f)
				{
					Ent (self->enemy).set (&qfields::ad_movespeed, 1.0f);
					// else self.enemy.ad_movespeed = -1;
				}
				else
				{
					Ent (self->enemy).set (&qfields::ad_movespeed, -1.0f);
					// else self.enemy.ad_movespeed = self.state;
				}
			}
			else
			{
				Ent (self->enemy).set (&qfields::ad_movespeed, self->state);
				// self.enemy = find (self.enemy, targetname, self.target);
			}
		}
		QBUILTIN(qb::find, self->enemy.bits (), fld::targetname, self->target.bits ());
		self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
	}
	// }
	// if (self.wait < 0) self.ad_estate = ad_ESTATE_OFF;
	if (self->wait < 0.0f)
	{
		self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_targets.qc:1297
void ad_trigger_monstermovespeed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monstermovespeed, 5);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_classtype = ad_CT_TRIGMONMOVE;
	self.set (&qfields::ad_classtype, G->ad_CT_TRIGMONMOVE);
	// self.ad_classgroup = ad_CG_TARGETS;
	self.set (&qfields::ad_classgroup, G->ad_CG_TARGETS);
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[MON_MOVESPD]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68363, "............. targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.target == "") {
	if (QCPP_SEQ(self->target, QSTR(53425, "")))
	{
		// dprint("\b[MON_MOVESPD]\b target missing!\n");
		QBUILTIN(qb::dprint, QSTR(68364, "............. target missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.state < -1 || self.state > 1) self.state = 0;
	t0 = QI(self->state < -1.0f);
	if (!t0)
	{
		t1 = self->state > 1.0f;
	}
	if (QF(t0) || t1)
	{
		self.set (&qfields::state, 0.0f);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_monstermovespeed_use;
	self.set (&qfields::ad_estate_use, G->ad_trigger_monstermovespeed_use);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// };
}

// ad/ad_targets.qc:1342
void ad_trigger_monsterkill_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterkill_use, 4);
	float t0, t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.use = ad_SUB_Null;
	game::self ().set (&qfields::use, G->ad_SUB_Null);
	// self.enemy = find (world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, E(G->self)->target.bits ());
	game::self ().set (&qfields::enemy, Ent (I(OFS_RETURN)));
	// while(self.enemy) {
	for (;;)
	{
		frame.loop (2);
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
			Ent (E(G->self)->enemy).set (&qfields::flags, (float)((int)E(E(G->self)->enemy)->flags | (int)G->FL_MONSTER_));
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
				t1 = E(E(G->self)->enemy)->ad_th_die.bits ();
			}
			if (t0 && t1)
			{
				// if (self.spawnflags & ad_TRIG_MONKILLGIB) self.enemy.ad_gibondeath = ad_TRUE;
				if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
				{
					Ent (E(G->self)->enemy).set (&qfields::ad_gibondeath, G->TRUE_);
				}
				// self.enemy.takedamage = ad_DAMAGE_YES;
				Ent (E(G->self)->enemy).set (&qfields::takedamage, G->TRUE_);
				// ad_T_Damage (self.enemy, self, self, self.enemy.health+1, ad_NOARMOR);
				qc::ad_T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), E(E(G->self)->enemy)->health + 1.0f, G->VR_ATT_DAGGER_);
				// else {
				// self.enemy.deadflag = ad_DEAD_DEAD;
			}
			else
			{
				Ent (E(G->self)->enemy).set (&qfields::deadflag, G->VR_ATT_DAGGER_);
				// self.enemy.enemy = world;
				Ent (E(G->self)->enemy).set (&qfields::enemy, G->world);
				// self.enemy.health = self.enemy.ad_gibhealth;
				Ent (E(G->self)->enemy).set (&qfields::health, E(E(G->self)->enemy)->ad_gibhealth);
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
				Ent (E(G->self)->enemy).set (&qfields::think, G->ad_SUB_Null);
				// self.enemy.nextthink = time + ad_LARGE_TIMER;
				Ent (E(G->self)->enemy).set (&qfields::nextthink, G->time + G->ad_LARGE_TIMER);
				// ad_entity_hide(self.enemy);
				qc::ad_entity_hide(QI(E(G->self)->enemy.bits ()));
				// ad_entity_remove(self.enemy.ad_attachment, 0.1);
				qc::ad_entity_remove(QI(E(E(G->self)->enemy)->ad_attachment.bits ()), 0.100000001f);
				// ad_entity_remove(self.enemy.ad_attachment2, 0.1);
				qc::ad_entity_remove(QI(E(E(G->self)->enemy)->ad_attachment2.bits ()), 0.100000001f);
				// ad_entity_remove(self.enemy.ad_attachment3, 0.1);
				qc::ad_entity_remove(QI(E(E(G->self)->enemy)->ad_attachment3.bits ()), 0.100000001f);
				// self.enemy = find (self.enemy, targetname, self.target);
			}
		}
		QBUILTIN(qb::find, E(G->self)->enemy.bits (), fld::targetname, E(G->self)->target.bits ());
		game::self ().set (&qfields::enemy, Ent (I(OFS_RETURN)));
	}
	// }
	// };
}

// ad/ad_targets.qc:1406
void ad_trigger_monsterkill ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterkill, 5);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_TRIGMONKILL;
	self.set (&qfields::ad_classtype, G->ad_CT_TRIGMONKILL);
	// self.ad_classgroup = ad_CG_TARGETS;
	self.set (&qfields::ad_classgroup, G->ad_CG_TARGETS);
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[MON_KILL]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68366, ".......... targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.target == "") {
	if (QCPP_SEQ(self->target, QSTR(53425, "")))
	{
		// dprint("\b[MON_KILL]\b target missing!\n");
		QBUILTIN(qb::dprint, QSTR(68367, ".......... target missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.spawnflags & ad_TRIG_MONKILLGIB)
	if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags | ad_TRIG_MONKILLDFUNC;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_monsterkill_use;
	self.set (&qfields::ad_estate_use, G->ad_trigger_monsterkill_use);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// };
}

// ad/ad_targets.qc:1451
void ad_trigger_monsterattack_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterattack_use, 4);
	float t0, t1;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.enemy = find (world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, E(G->self)->target.bits ());
	game::self ().set (&qfields::enemy, Ent (I(OFS_RETURN)));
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
		QBUILTIN(qb::find, G->world, fld::targetname, E(G->self)->ad_target2.bits ());
		game::self ().set (&qfields::ad_oldenemy, Ent (I(OFS_RETURN)));
		// if (self.ad_oldenemy.health > 0 && self.ad_oldenemy.takedamage != ad_DAMAGE_NO) {
		if (E(E(G->self)->ad_oldenemy)->health > 0.0f && E(E(G->self)->ad_oldenemy)->takedamage != G->cVR_OffHand)
		{
			// ad_T_Damage (self.enemy, self.ad_oldenemy, self.ad_oldenemy, 1, ad_NOARMOR);
			qc::ad_T_Damage(QI(E(G->self)->enemy.bits ()), QI(E(G->self)->ad_oldenemy.bits ()), QI(E(G->self)->ad_oldenemy.bits ()), 1.0f, G->VR_ATT_DAGGER_);
		}
		// };
	}
}

// ad/ad_targets.qc:1469
void ad_trigger_monsterattack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_monsterattack, 5);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_TRIGMONATT;
	self.set (&qfields::ad_classtype, G->ad_CT_TRIGMONATT);
	// self.ad_classgroup = ad_CG_TARGETS;
	self.set (&qfields::ad_classgroup, G->ad_CG_TARGETS);
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[MON_ATTACK]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68368, "............ targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.target == "") {
	if (QCPP_SEQ(self->target, QSTR(53425, "")))
	{
		// dprint("\b[MON_ATTACK]\b target missing!\n");
		QBUILTIN(qb::dprint, QSTR(68369, "............ target missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_monsterattack_use;
	self.set (&qfields::ad_estate_use, G->ad_trigger_monsterattack_use);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// };
}

// ad/ad_targets.qc:1522
void ad_trig_explode_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trig_explode_fire, 4);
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
		game::self ().set (&qfields::lip, t0);
		// while (self.lip > 0) {
		for (;;)
		{
			frame.loop (3);
			if (!(E(G->self)->lip > 0.0f)) break;
			// ad_newmis = spawn();
			G->ad_newmis = Ent (QBUILTINI(qb::spawn));
			// ad_newmis.ad_classgroup = ad_CG_TEMPENT;
			Ent (G->ad_newmis).set (&qfields::ad_classgroup, G->ad_CG_TEMPENT);
			// ad_newmis.movetype = ad_MOVETYPE_TOSS;
			Ent (G->ad_newmis).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
			// ad_newmis.solid = ad_SOLID_NOT;
			Ent (G->ad_newmis).set (&qfields::solid, 0.0f);
			// setmodel(ad_newmis, ad_MODEL_PROJ_SMOKE);
			QBUILTIN(qb::setmodel, G->ad_newmis, G->ad_MODEL_PROJ_SMOKE);
			// self.oldorigin = self.origin + (v_right*(ad_crandom()*self.pos1_y));
			v0 = E(G->self)->origin;
			F(OFS_RETURN) = qc::ad_crandom();
			v0 = v0 + (G->v_right * (F(OFS_RETURN) * E(G->self)->pos1.y));
			game::self ().set (&qfields::oldorigin, v0);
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
			Ent (G->ad_newmis).set (&qfields::velocity, v0);
			// ad_newmis.nextthink = time + 1 + random()*3;
			t0 = G->time + 1.0f;
			t1 = QI(qbi::random() * 3.0f);
			t0 = t0 + QF(t1);
			Ent (G->ad_newmis).set (&qfields::nextthink, t0);
			// ad_newmis.think = ad_SUB_Remove;
			Ent (G->ad_newmis).set (&qfields::think, G->ad_SUB_Remove);
			// self.lip = self.lip - 1;
			game::self ().set (&qfields::lip, E(G->self)->lip - 1.0f);
		}
		// }
		// return;
		return;
	}
	// if (self.dmg > 0) ad_T_RadiusDamage (self, self, self.dmg, self, ad_DAMAGEALL);
	if (E(G->self)->dmg > 0.0f)
	{
		qc::ad_T_RadiusDamage(G->self.ofs (), G->self.ofs (), E(G->self)->dmg, G->self.ofs (), G->FL_CLIENT_);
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
		game::self ().set (&qfields::lip, F(OFS_RETURN));
		// else self.lip = rint(self.height);
	}
	else
	{
		F(OFS_RETURN) = qbi::rint(E(G->self)->height);
		game::self ().set (&qfields::lip, F(OFS_RETURN));
		// self.lip = self.lip + rint(self.style) * 10;
	}
	t0 = E(G->self)->lip;
	t1 = QI(qbi::rint(E(G->self)->style) * 10.0f);
	t0 = t0 + QF(t1);
	game::self ().set (&qfields::lip, t0);
	// ad_SpawnExplosion(self.lip, self.origin, self.noise);
	qc::ad_SpawnExplosion(E(G->self)->lip, E(G->self)->origin, QI(E(G->self)->noise.bits ()));
	// };
}

// ad/ad_targets.qc:1604
void ad_trig_explode_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trig_explode_use, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	// if (self.wait < 0) self.ad_attack_finished = ad_LARGE_TIMER;
	if (E(G->self)->wait < 0.0f)
	{
		game::self ().set (&qfields::ad_attack_finished, G->ad_LARGE_TIMER);
	}
	// if (self.delay > 0) {
	if (E(G->self)->delay > 0.0f)
	{
		// self.nextthink = time + self.delay;
		game::self ().set (&qfields::nextthink, G->time + E(G->self)->delay);
		// self.think = ad_trig_explode_fire;
		game::self ().set (&qfields::think, G->ad_trig_explode_fire);
		// };
		return;
	}
	// else ad_trig_explode_fire();
	qc::ad_trig_explode_fire();
	// };
}

// ad/ad_targets.qc:1621
void ad_trigger_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_explode, 5);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_classtype = ad_CT_TRIGEXPLODE;
	self.set (&qfields::ad_classtype, G->ad_CT_TRIGEXPLODE);
	// self.ad_classgroup = ad_CG_TARGETS;
	self.set (&qfields::ad_classgroup, G->ad_CG_TARGETS);
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.targetname == "") {
	if (QCPP_SEQ(self->targetname, QSTR(53425, "")))
	{
		// dprint("\b[TRIG_EXP]\b targetname missing!\n");
		QBUILTIN(qb::dprint, QSTR(68370, ".......... targetname missing!\n"));
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if (self.dmg >= 0) self.dmg = ad_DAMAGE_MONROCKET;
	if (self->dmg >= 0.0f)
	{
		self.set (&qfields::dmg, G->IID_ANTIGRAV_);
	}
	// if (self.wait == 0) self.wait = -1;
	if (self->wait == 0.0f)
	{
		self.set (&qfields::wait, -1.0f);
	}
	// if (self.height == 0 || self.height > 3) self.height = 1;
	t0 = QI(self->height == 0.0f);
	if (!t0)
	{
		t1 = self->height > 3.0f;
	}
	if (QF(t0) || t1)
	{
		self.set (&qfields::height, 1.0f);
	}
	// if (self.style < 0 || self.style > 4) self.style = 0;
	t0 = QI(self->style < 0.0f);
	if (!t0)
	{
		t1 = self->style > 4.0f;
	}
	if (QF(t0) || t1)
	{
		self.set (&qfields::style, 0.0f);
	}
	// self.ad_attack_finished = 0;
	self.set (&qfields::ad_attack_finished, 0.0f);
	// if (self.noise == "") {
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		// if (self.style == 3) self.noise = ad_SOUND_PLASMA_HIT;
		if (self->style == 3.0f)
		{
			self.set (&qfields::noise, game::Str (G->ad_SOUND_PLASMA_HIT));
			// else if (self.style == 4) self.noise = ad_SOUND_RESIST_ROCKET;
		}
		else if (self->style == 4.0f)
		{
			self.set (&qfields::noise, game::Str (G->ad_SOUND_RESIST_ROCKET));
			// else self.noise = ad_SOUND_REXP3;  // Default
		}
		else
		{
			self.set (&qfields::noise, game::Str (G->ad_SOUND_REXP3));
			// precache_sound (self.noise);
		}
	}
	QBUILTIN(qb::precache_sound, self->noise.bits ());
	// if (self.spawnflags & ad_TRIG_EXPLODEDUST) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// precache_model(ad_MODEL_PROJ_SMOKE);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SMOKE);
		// if (ad_CheckZeroVector(self.angles)) self.angles_y = 360;
		t0 = QI(qc::ad_CheckZeroVector(self->angles) != 0.0f);
		if (t0)
		{
			QSETF(G->self, fld::angles_y, 518186, 360.0f);
		}
		// if (ad_CheckZeroVector(self.pos1)) self.pos1 = '100 25 100';
		t0 = QI(qc::ad_CheckZeroVector(self->pos1) != 0.0f);
		if (t0)
		{
			self.set (&qfields::pos1, glm::vec3(100.0f, 25.0f, 100.0f));
		}
		// if (ad_CheckZeroVector(self.pos2)) self.pos2 = '100 25 100';
		t0 = QI(qc::ad_CheckZeroVector(self->pos2) != 0.0f);
		if (t0)
		{
			self.set (&qfields::pos2, glm::vec3(100.0f, 25.0f, 100.0f));
		}
		// if (self.style == 4) {
	}
	if (self->style == 4.0f)
	{
		// if (self.height == -1) {
		switch (qcpp_case(self->height))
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
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trig_explode_use;
	self.set (&qfields::ad_estate_use, G->ad_trig_explode_use);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// };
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
