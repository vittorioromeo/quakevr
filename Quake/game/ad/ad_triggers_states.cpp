// ad_triggers_states.cpp -- the game code of QuakeC's ad/ad_triggers_states.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_triggers.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_triggers_states.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int oldorigin = 13;
constexpr int spawnflags = 89;
constexpr int pos1_z = 532;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_trigger_bmodel_volume = 10823;
constexpr int ad_trigger_bmodel_sounds = 10824;
constexpr int ad_trigger_bmodel_inview = 10825;
constexpr int ad_trigger_bmodel_fire = 10826;
constexpr int ad_trigger_bmodel_use = 10827;
constexpr int ad_trigger_bmodel_touch = 10828;
constexpr int ad_trigger_bmodel_anytouch = 10829;
constexpr int ad_trigger_bmodel_killed = 10830;
constexpr int ad_trigger_bmodel_restore = 10831;
constexpr int ad_trigger_bmodel_delay = 10832;
constexpr int ad_trigger_bmodel_on = 10833;
constexpr int ad_trigger_bmodel_off = 10834;
constexpr int ad_trigger_bmodel_disable = 10835;
constexpr int ad_trigger_bmodel_reset = 10836;
constexpr int ad_trigger_bmodel_default = 10837;
constexpr int ad_trigger_bmodel_setup = 10838;
constexpr int ad_check_bmodel_keys = 10839;
constexpr int ad_check_bmodel_notouch = 10840;
constexpr int ad_check_bmodel_modver = 10841;
constexpr int ad_multi_trigger = 10842;
constexpr int ad_multi_killed = 10843;
constexpr int ad_multi_use = 10844;
constexpr int ad_multi_touch = 10845;
constexpr int ad_multi_wait = 10846;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm beta {68274}; // ") Beta ("
constexpr game::StrImm dot_dot_dot_dot_dot_dot {68268}; // "........ "
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm misc_secret3_wav {66953}; // "misc/secret3.wav"
constexpr game::StrImm misc_secret_wav {56845}; // "misc/secret.wav"
constexpr game::StrImm misc_trigger1_wav {56846}; // "misc/trigger1.wav"
constexpr game::StrImm missing_model_key_nl {68269}; // ") missing MODEL key!\n"
constexpr game::StrImm mod {68272}; // ") Mod ("
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm no_touch_no_targetname_nl {68270}; // "......... NO touch + NO targetname!\n"
constexpr game::StrImm patch {68273}; // ") Patch ("
constexpr game::StrImm space_lp {54256}; // " ("
constexpr game::StrImm test {68271}; // "Test ("
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_triggers_states.qc:37
void ad_trigger_bmodel_volume (Ent self, float ad_defvol)
{
	const FnFrame frame (fnum::ad_trigger_bmodel_volume);
	// if (self.volume == 0) self.volume = ad_defvol; // Default
	if (self->volume == 0.0f)
	{
		self.set (&qfields::volume, ad_defvol);
		// };
		return;
	}
	// else if (self.volume < 0) self.volume = 0; // Out of range
	if (self->volume < 0.0f)
	{
		self.set (&qfields::volume, 0.0f);
		// };
		return;
	}
	// else if (self.volume > 1) self.volume = 1; // Out of range
	if (self->volume > 1.0f)
	{
		self.set (&qfields::volume, 1.0f);
	}
	// };
}

// ad/ad_triggers_states.qc:46
void ad_trigger_bmodel_sounds (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_sounds);
	// if (self.sounds == 1) self.noise = "misc/secret.wav";
	switch (qcpp_case (self->sounds))
	{
		case 1:
			self.set (&qfields::noise, qstr::misc_secret_wav);
			// else if (self.sounds == 2) self.noise = ad_SOUND_TALK;
			break;
		case 2:
			self.set (&qfields::noise, game::Str (G->ad_SOUND_TALK));
			// else if (self.sounds == 3) self.noise = "misc/trigger1.wav";
			break;
		case 3:
			self.set (&qfields::noise, qstr::misc_trigger1_wav);
			// else if (self.sounds == 4) self.noise = ad_SOUND_EMPTY;
			break;
		case 4:
			self.set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
			// else if (self.sounds == 6) self.noise = "misc/secret3.wav";
			break;
		case 6:
			self.set (&qfields::noise, qstr::misc_secret3_wav);
			break;
	}
	// if (self.noise != "") precache_sound(self.noise);
	if (QI (QCPP_SNE (self->noise, qstr::empty)))
	{
		bi::precache_sound (self->noise);
	}
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume (self, 1.0f);
	// };
}

// ad/ad_triggers_states.qc:64
void ad_trigger_bmodel_inview ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_inview);
	float ad_play_dist, ad_play_range, ad_play_angle, t0;
	int ad_client;
	// if (self.ad_attack_finished > time) return;
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	// if (!self.ad_attachment) {
	if (!E (G->self)->ad_attachment)
	{
		// self.ad_attachment = spawn();
		game::self ().set (&qfields::ad_attachment, bi::spawn ());
		// self.ad_attachment.owner = self;
		Ent (E (G->self)->ad_attachment).set (&qfields::owner, G->self);
		// self.oldorigin = ad_bmodel_origin(self);
		QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
		QSETV3 (G->self, fld::oldorigin, 509775, QV (OFS_RETURN));
		// setorigin(self.ad_attachment, self.oldorigin);
		bi::setorigin (E (G->self)->ad_attachment, E (G->self)->oldorigin);
	}
	// ad_tself = self; self = self.ad_attachment;
	{
		const SelfScope selfScope (E (G->self)->ad_attachment);
		// ad_client = checkclient ();  // Find a client in current PVS
		ad_client = bi::checkclient ().ofs ();
		// self = ad_tself;
	}
	// if (ad_client.flags & ad_FL_CLIENT) {
	if ((float)((int)E (ad_client)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (ad_visxray(ad_client, ad_VEC_ORIGIN, ad_VEC_ORIGIN, ad_FALSE)) {
		t0 = qc::ad_visxray (game::self (), Ent (ad_client), G->VEC_ORIGIN_, G->VEC_ORIGIN_, G->cVR_OffHand) != 0.0f;
		if (QI (t0))
		{
			// ad_play_dist = vlen(self.oldorigin - ad_client.origin);
			ad_play_dist = qbi::vlen (E (G->self)->oldorigin - E (ad_client)->origin);
			// if (!self.t_length) ad_play_range = ad_play_dist + 1;
			if (!QI (E (G->self)->t_length))
			{
				ad_play_range = ad_play_dist + 1.0f;
				// else ad_play_range = self.t_length;
			}
			else
			{
				ad_play_range = E (G->self)->t_length;
				// ad_play_angle = ad_viewangle(self.oldorigin, ad_client.origin, 45, ad_TRUE, ad_client.v_angle_y);
			}
			ad_play_angle = qc::ad_viewangle (E (G->self)->oldorigin,
			                                  E (ad_client)->origin,
			                                  45.0f,
			                                  G->TRUE_,
			                                  E (ad_client)->v_angle.y);
			// if (ad_play_dist < ad_play_range && ad_play_angle > 30 && ad_play_angle < 60) {
			t0 = (ad_play_dist < ad_play_range) && (ad_play_angle > 30.0f);
			if (t0 && (ad_play_angle < 60.0f))
			{
				// self.wait = -1;
				game::self ().set (&qfields::wait, -1.0f);
				// self.ad_bmodel_act = ad_activator;
				game::self ().set (&qfields::ad_bmodel_act, G->ad_activator);
				// self.ad_estate_fire();
				QCALLD (E (G->self)->ad_estate_fire);
				// return;
				return;
			}
			// self.nextthink = time + 0.1;
		}
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_trigger_bmodel_inview;
	game::self ().set (&qfields::think, G->ad_trigger_bmodel_inview);
	// };
}

// ad/ad_triggers_states.qc:118
void ad_trigger_bmodel_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_fire);
	const Ent self = game::self ();
	float t0, t1;
	// if (self.ad_attack_finished > time) return;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// if (self.spawnflags & ad_TRIG_DEVMODE && ad_developer == 0) {
	t0 = (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = G->ad_developer == 0.0f;
	if (t0 && t1)
	{
		// if (self.ad_classtype == ad_CT_TRIGONCE ||
		t0 = self->ad_classtype == G->ad_CT_TRIGONCE;
		if (!QI (t0))
		{
			// self.ad_classtype == ad_CT_TRIGMULTI) return;
			t1 = self->ad_classtype == G->ad_CT_TRIGMULTI;
		}
		if (t0 || t1)
		{
			return;
		}
		// if ( self.ad_bmodel_act.flags & ad_FL_CLIENT ) {
	}
	if ((float)((int)E (self->ad_bmodel_act)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.ad_upgrade_axe && !VR_AD_HasUpgrade(self.ad_bmodel_act, ad_IT_UPGRADE_AXE)) return;
		t0 = self->ad_upgrade_axe;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = !qc::VR_AD_HasUpgrade (self->ad_bmodel_act, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		}
		if (t0 && t1)
		{
			return;
		}
		// if (self.ad_upgrade_ssg && !VR_AD_HasUpgrade(self.ad_bmodel_act, ad_IT_UPGRADE_SSG)) return;
		t0 = self->ad_upgrade_ssg;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = !qc::VR_AD_HasUpgrade (self->ad_bmodel_act, G->VR_ATT_DAGGER_);
		}
		if (t0 && t1)
		{
			return;
		}
		// if (self.ad_upgrade_lg && !VR_AD_HasUpgrade(self.ad_bmodel_act, ad_IT_UPGRADE_LG)) return;
		t0 = self->ad_upgrade_lg;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = !qc::VR_AD_HasUpgrade (self->ad_bmodel_act, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		}
		if (t0 && t1)
		{
			return;
		}
		// if (self.ad_classtype == ad_CT_TRIGSECRET) {
	}
	if (self->ad_classtype == G->ad_CT_TRIGSECRET)
	{
		// if (!(self.ad_bmodel_act.flags & ad_FL_CLIENT)) return;
		if (!QI ((float)((int)E (self->ad_bmodel_act)->flags & (int)G->FL_CLIENT_)))
		{
			return;
		}
		// if (self.count > 0) {
		if (self->count > 0.0f)
		{
			// found_secrets = found_secrets + self.count;
			G->found_secrets = G->found_secrets + self->count;
			// WriteByte (ad_MSG_ALL, ad_SVC_FOUNDSECRET);
			qc::WriteByte (to::everyone (), G->SVC_FOUNDSECRET_);
			// self.count = 0; // Secrets only work once
			self.set (&qfields::count, 0.0f);
		}
		// else if (self.ad_classtype == ad_CT_TRIGMULTI && self.count > 0) {
	}
	else
	{
		if (self->ad_classtype == G->ad_CT_TRIGMULTI && self->count > 0.0f)
		{
			// self.count = self.count - 1;
			self.set (&qfields::count, self->count - 1.0f);
			// if (self.count <= 0) self.wait = -1;
			if (self->count <= 0.0f)
			{
				self.set (&qfields::wait, -1.0f);
			}
			// if (self.noise != "") sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
		}
	}
	if (QI (QCPP_SNE (self->noise, qstr::empty)))
	{
		qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise, self->volume, G->TRUE_);
	}
	// ad_activator = self.ad_bmodel_act;
	G->ad_activator = self->ad_bmodel_act;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets ();
	// if (self.wait > 0) {
	if (self->wait > 0.0f)
	{
		// if (self.ad_estate & ad_ESTATE_BLOCK) return;
		if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
		{
			return;
		}
		// self.ad_attack_finished = time + self.wait;
		self.set (&qfields::ad_attack_finished, G->time + self->wait);
		// self.nextthink = self.ad_attack_finished;
		self.set (&qfields::nextthink, self->ad_attack_finished);
		// self.think = self.ad_estate_on;
		self.set (&qfields::think, self->ad_estate_on);
		// };
		return;
	}
	// self.ad_attack_finished = time + ad_LARGE_TIMER;
	self.set (&qfields::ad_attack_finished, G->time + G->ad_LARGE_TIMER);
	// self.ad_estate_off();
	QCALLD (self->ad_estate_off);
	// };
}

// ad/ad_triggers_states.qc:192
void ad_trigger_bmodel_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_use);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E (G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.ad_bmodel_act = ad_activator;
	game::self ().set (&qfields::ad_bmodel_act, G->ad_activator);
	// self.ad_estate_fire();
	QCALLD (E (G->self)->ad_estate_fire);
	// };
}

// ad/ad_triggers_states.qc:202
void ad_trigger_bmodel_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_touch);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E (G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if ( !(self.spawnflags & ad_TRIG_MONSTERS) && !(other.flags & ad_FL_CLIENT) ) return;
	t0 = !(float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_);
	if (QI (t0))
	{
		t1 = !(float)((int)E (G->other)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		return;
	}
	// ad_TargetMovedir(self, ad_FALSE);
	qc::ad_TargetMovedir (game::self (), G->self, G->cVR_OffHand);
	// if (!ad_CheckZeroVector(self.movedir)) {
	t0 = qc::ad_CheckZeroVector (E (G->self)->movedir);
	if (!QI (t0))
	{
		// makevectors (other.angles);
		bi::makevectors (E (G->other)->angles);
		// if (v_forward * self.movedir < 0) return;
		if (qdot (G->v_forward, E (G->self)->movedir) < 0.0f)
		{
			return;
		}
		// self.ad_bmodel_act = other;
	}
	game::self ().set (&qfields::ad_bmodel_act, G->other);
	// self.ad_estate_fire();
	QCALLD (E (G->self)->ad_estate_fire);
	// };
}

// ad/ad_triggers_states.qc:222
void ad_trigger_bmodel_anytouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_anytouch);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E (G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.ad_bmodel_act = other;
	game::self ().set (&qfields::ad_bmodel_act, G->other);
	// self.ad_estate_fire();
	QCALLD (E (G->self)->ad_estate_fire);
	// };
}

// ad/ad_triggers_states.qc:231
void ad_trigger_bmodel_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_killed);
	// self.health = self.max_health;
	game::self ().set (&qfields::health, E (G->self)->max_health);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E (G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.takedamage = ad_DAMAGE_NO;
	game::self ().set (&qfields::takedamage, 0.0f);
	// self.ad_bmodel_act = ad_damage_attacker;
	game::self ().set (&qfields::ad_bmodel_act, G->ad_damage_attacker);
	// self.ad_estate_fire();
	QCALLD (E (G->self)->ad_estate_fire);
	// };
}

// ad/ad_triggers_states.qc:245
void ad_trigger_bmodel_restore (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_restore);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.max_health > 0 && !(self.spawnflags & ad_TRIG_NODAMAGE) ) {
	t0 = self->max_health > 0.0f;
	if (QI (t0))
	{
		t1 = !(float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_);
	}
	if (t0 && t1)
	{
		// self.health = self.max_health;
		self.set (&qfields::health, self->max_health);
		// self.takedamage = ad_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// self.solid = ad_SOLID_BBOX;
		self.set (&qfields::solid, G->VR_ATT_DAGGER_);
		// else if ( !(self.spawnflags & ad_TRIG_NOTOUCH) || self.spawnflags & ad_TRIG_ALWAYTOUCH)
	}
	else
	{
		t0 = !(float)((int)self->spawnflags & (int)G->TRUE_);
		if (!QI (t0))
		{
			t1 = (float)((int)self->spawnflags & (int)G->FL_FORCEGRABBABLE_);
		}
		if (t0 || t1)
		{
			// self.solid = ad_SOLID_TRIGGER;
			self.set (&qfields::solid, G->TRUE_);
			// else self.solid = ad_SOLID_NOT;
		}
		else
		{
			self.set (&qfields::solid, 0.0f);
			// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
		}
	}
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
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
	// };
}

// ad/ad_triggers_states.qc:271
void ad_trigger_bmodel_delay ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_delay);
	float t0, t1;
	// if (self.ad_estate == ad_ESTATE_DISABLE) return;
	if (E (G->self)->ad_estate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return;
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = QF (QCPP_ADDRESS (G->self, fld::spawnflags, 510075));
	QCPP_STOREP (QI (t1), QI (t0));
	// self.ad_estate_use = ad_trigger_bmodel_use;
	game::self ().set (&qfields::ad_estate_use, G->ad_trigger_bmodel_use);
	// self.ad_attack_finished = 0;
	game::self ().set (&qfields::ad_attack_finished, 0.0f);
	// self.ad_estate = ad_ESTATE_ON;
	game::self ().set (&qfields::ad_estate, G->TRUE_);
	// if (self.ad_classtype == ad_CT_TRIGONCE && self.spawnflags & ad_TRIG_INVIEW) {
	if (E (G->self)->ad_classtype == G->ad_CT_TRIGONCE && (float)((int)E (G->self)->spawnflags & (int)G->FL_CLIENT_))
	{
		// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
		bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
		// self.spawnflags = self.spawnflags | ad_TRIG_NOTOUCH | ad_TRIG_NODAMAGE;
		game::self ().set (&qfields::spawnflags,
		                   (float)((int)(float)((int)E (G->self)->spawnflags | (int)G->TRUE_) |
		                           (int)G->QVR_VRBITS0_HANDSTRACKED_));
		// self.ad_estate_use = ad_trigger_bmodel_inview;
		game::self ().set (&qfields::ad_estate_use, G->ad_trigger_bmodel_inview);
		// self.ad_estate_use();
		QCALLD (E (G->self)->ad_estate_use);
		// return;
		return;
	}
	// if (self.health && !(self.spawnflags & ad_TRIG_NODAMAGE)) {
	t0 = E (G->self)->health;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !(float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_);
	}
	if (t0 && t1)
	{
		// self.max_health = self.health;   // save health for later
		game::self ().set (&qfields::max_health, E (G->self)->health);
		// self.ad_th_die = ad_trigger_bmodel_killed; // damage trigger
		game::self ().set (&qfields::ad_th_die, G->ad_trigger_bmodel_killed);
		// else {
		// if ( !(self.spawnflags & ad_TRIG_NOTOUCH) || self.spawnflags & ad_TRIG_ALWAYTOUCH) {
	}
	else
	{
		t0 = !(float)((int)E (G->self)->spawnflags & (int)G->TRUE_);
		if (!QI (t0))
		{
			t1 = (float)((int)E (G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
		}
		if (t0 || t1)
		{
			// if (!self.touch) self.touch = ad_trigger_bmodel_touch;
			if (!E (G->self)->touch)
			{
				game::self ().set (&qfields::touch, G->ad_trigger_bmodel_touch);
			}
			// ad_trigger_bmodel_restore();
		}
	}
	qc::ad_trigger_bmodel_restore (game::self ());
	// };
}

// ad/ad_triggers_states.qc:318
void ad_trigger_bmodel_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_on);
	float t1;
	int t0;
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// if (self.spawnflags & ad_ENT_STARTOFF || self.ad_attack_finished > time)
	t0 = QI ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	t1 = QF (t0) != 0.0f;
	if (!QI (t1))
	{
		t1 = self->ad_attack_finished > G->time;
	}
	if (QF (t0) || t1)
	{
		// self.solid = ad_SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// };
		return;
	}
	// ad_trigger_bmodel_restore();
	qc::ad_trigger_bmodel_restore (self);
	// };
}

// ad/ad_triggers_states.qc:333
void ad_trigger_bmodel_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_off);
	const Ent self = game::self ();
	// self.oldorigin = ad_bmodel_origin(self);
	self.set (&qfields::oldorigin, qc::ad_bmodel_origin (G->self));
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_estate_disable();
	QCALLD (self->ad_estate_disable);
	// };
}

// ad/ad_triggers_states.qc:344
void ad_trigger_bmodel_disable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_disable);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.think = ad_SUB_Null;
	self.set (&qfields::think, G->ad_SUB_Null);
	// };
}

// ad/ad_triggers_states.qc:352
void ad_trigger_bmodel_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_reset);
	// self.ad_attack_finished = 0;
	game::self ().set (&qfields::ad_attack_finished, 0.0f);
	// self.ad_estate_on();
	QCALLD (E (G->self)->ad_estate_on);
	// };
}

// ad/ad_triggers_states.qc:360
void ad_trigger_bmodel_default (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_default);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	self.set (&qfields::ad_classgroup, G->ad_CG_TRIGGERS);
	// self.ad_estate_on = ad_trigger_bmodel_on;
	self.set (&qfields::ad_estate_on, G->ad_trigger_bmodel_on);
	// self.ad_estate_off = ad_trigger_bmodel_off;
	self.set (&qfields::ad_estate_off, G->ad_trigger_bmodel_off);
	// if (!self.ad_estate_fire) self.ad_estate_fire = ad_trigger_bmodel_fire;
	if (!self->ad_estate_fire)
	{
		self.set (&qfields::ad_estate_fire, G->ad_trigger_bmodel_fire);
	}
	// self.ad_estate_disable = ad_trigger_bmodel_disable;
	self.set (&qfields::ad_estate_disable, G->ad_trigger_bmodel_disable);
	// self.ad_estate_reset = ad_trigger_bmodel_reset;
	self.set (&qfields::ad_estate_reset, G->ad_trigger_bmodel_reset);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume (self, 1.0f);
	// };
}

// ad/ad_triggers_states.qc:374
void ad_trigger_bmodel_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_setup);
	// ad_trigger_bmodel_default();
	qc::ad_trigger_bmodel_default (game::self ());
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_bmodel_delay;
	game::self ().set (&qfields::ad_estate_use, G->ad_trigger_bmodel_delay);
	// if (self.spawnflags & ad_ENT_STARTOFF) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.ad_estate_use = ad_trigger_bmodel_delay;
		game::self ().set (&qfields::ad_estate_use, G->ad_trigger_bmodel_delay);
		// self.ad_estate_on = ad_trigger_bmodel_delay;
		game::self ().set (&qfields::ad_estate_on, G->ad_trigger_bmodel_delay);
		// self.ad_estate_off();
		QCALLD (E (G->self)->ad_estate_off);
		// };
		return;
	}
	// else self.ad_estate_use();
	QCALLD (E (G->self)->ad_estate_use);
	// };
}

// ad/ad_triggers_states.qc:392
float ad_check_bmodel_keys (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_bmodel_keys);
	int t0;
	// if (self.model == "") {
	if (QCPP_SEQ (self->model, qstr::empty))
	{
		// dprint ("\b[BMODEL]\b "); dprint (self.classname);
		// dprint (" ("); dprint (self.targetname);
		// dprint (") missing MODEL key!\n");
		game::dprint (qstr::dot_dot_dot_dot_dot_dot, self->classname, qstr::space_lp, self->targetname, qstr::missing_model_key_nl);
		// self.ad_classtype = ad_CT_DEVMARKER;  // Useless entity
		self.set (&qfields::ad_classtype, G->VR_WALLTORCH_KNOCK_SPEED_);
		// self.movetype = ad_MOVETYPE_NONE;  // Stationary
		self.set (&qfields::movetype, 0.0f);
		// self.solid = ad_SOLID_NOT;    // no world interaction
		self.set (&qfields::solid, 0.0f);
		// if (ad_developer > 0) setmodel(self, ad_MODEL_BROKEN);
		if (G->ad_developer > 0.0f)
		{
			bi::setmodel (self, Str (G->ad_MODEL_BROKEN));
			// else setmodel(self,"");
		}
		else
		{
			bi::setmodel (self, qstr::empty);
			// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		}
		bi::setsize (self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.pos1 = '0 0 0';
		self.set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.pos1_z = random()*64;
		t0 = QI (qbi::random () * 64.0f);
		QSETF (self, fld::pos1_z, 510253, QF (t0));
		// setorigin(self, self.pos1);
		bi::setorigin (self, self->pos1);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_triggers_states.qc:423
float ad_check_bmodel_notouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_bmodel_notouch);
	float t0, t1;
	// if (self.spawnflags & ad_TRIG_NOTOUCH && self.targetname == "" && self.health < 1) {
	t0 = (float)((int)self->spawnflags & (int)G->TRUE_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = QCPP_SEQ (self->targetname, qstr::empty);
	}
	if ((t0 && t1) && self->health < 1.0f)
	{
		// dprint("\b[TRIGGER]\b NO touch + NO targetname!\n");
		bi::dprint (qstr::no_touch_no_targetname_nl);
		// setmodel (self, self.model);
		bi::setmodel (self, self->model);
		// self.oldorigin = ad_bmodel_origin(self);
		self.set (&qfields::oldorigin, qc::ad_bmodel_origin (self));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->oldorigin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide (self);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_triggers_states.qc:443
float ad_check_bmodel_modver (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_bmodel_modver);
	float t0;
	// if (self.spawnflags & ad_TRIG_MODCHECK) {
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// if (ad_CheckZeroVector(self.ad_modver_check)) {
		t0 = qc::ad_CheckZeroVector (self->ad_modver_check) != 0.0f;
		if (QI (t0))
		{
			// ad_entity_hide(self);
			qc::ad_entity_hide (self);
			// return ad_TRUE;
			return G->TRUE_;
		}
		// dprint("Test ("); dprint(vtos(self.ad_modver_check));
		// dprint(") Mod ("); dprint(ftos(ad_mod_version));
		// dprint(") Patch ("); dprint(ftos(ad_mod_patch));
		// dprint(") Beta ("); dprint(ftos(ad_mod_beta));
		// dprint(")\n");
		game::dprint (qstr::test,
		              self->ad_modver_check,
		              qstr::mod,
		              G->ad_mod_version,
		              qstr::patch,
		              G->ad_mod_patch,
		              qstr::beta,
		              G->ad_mod_beta,
		              qstr::nl);
		// if (self.ad_modver_check_x > ad_mod_version) return ad_FALSE;
		if (self->ad_modver_check.x > G->ad_mod_version)
		{
			return 0.0f;
		}
		// else if (self.ad_modver_check_y > ad_mod_patch) return ad_FALSE;
		if (self->ad_modver_check.y > G->ad_mod_patch)
		{
			return 0.0f;
		}
		// else if (self.ad_modver_check_z > ad_mod_beta) return ad_FALSE;
		if (self->ad_modver_check.z > G->ad_mod_beta)
		{
			return 0.0f;
		}
		// else { ad_entity_hide(self); return ad_TRUE; }
		qc::ad_entity_hide (self);
		return G->TRUE_;
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_triggers_states.qc:473
void ad_multi_trigger ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_multi_trigger);
	// ad_trigger_bmodel_default();
	qc::ad_trigger_bmodel_default (game::self ());
	// ad_trigger_bmodel_fire();
	qc::ad_trigger_bmodel_fire ();
	// };
}

// ad/ad_triggers_states.qc:477
void ad_multi_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_multi_killed);
	// ad_trigger_bmodel_default();
	qc::ad_trigger_bmodel_default (game::self ());
	// ad_trigger_bmodel_killed();
	qc::ad_trigger_bmodel_killed ();
	// };
}

// ad/ad_triggers_states.qc:481
void ad_multi_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_multi_use);
	// ad_trigger_bmodel_default();
	qc::ad_trigger_bmodel_default (game::self ());
	// ad_trigger_bmodel_use();
	qc::ad_trigger_bmodel_use ();
	// };
}

// ad/ad_triggers_states.qc:485
void ad_multi_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_multi_touch);
	// ad_trigger_bmodel_default();
	qc::ad_trigger_bmodel_default (game::self ());
	// ad_trigger_bmodel_touch();
	qc::ad_trigger_bmodel_touch ();
	// };
}

// ad/ad_triggers_states.qc:489
void ad_multi_wait (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_multi_wait);
	// if (self.max_health) {
	if (self->max_health != 0.0f)
	{
		// self.health = self.max_health;
		self.set (&qfields::health, self->max_health);
		// self.takedamage = ad_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// self.solid = ad_SOLID_BBOX;
		self.set (&qfields::solid, G->VR_ATT_DAGGER_);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_trigger_bmodel_volume ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_bmodel_volume (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_trigger_bmodel_sounds ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_bmodel_sounds (game::self ());
	QCPP_DONEG ();
}
void ad_trigger_bmodel_inview ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_bmodel_inview ();
	QCPP_DONEG ();
}
void ad_trigger_bmodel_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_bmodel_fire ();
	QCPP_DONEG ();
}
void ad_trigger_bmodel_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_bmodel_use ();
	QCPP_DONEG ();
}
void ad_trigger_bmodel_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_bmodel_touch ();
	QCPP_DONEG ();
}
void ad_trigger_bmodel_anytouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_bmodel_anytouch ();
	QCPP_DONEG ();
}
void ad_trigger_bmodel_killed ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_bmodel_killed ();
	QCPP_DONEG ();
}
void ad_trigger_bmodel_restore ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_bmodel_restore (game::self ());
	QCPP_DONEG ();
}
void ad_trigger_bmodel_delay ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_bmodel_delay ();
	QCPP_DONEG ();
}
void ad_trigger_bmodel_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_bmodel_on (game::self ());
	QCPP_DONEG ();
}
void ad_trigger_bmodel_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_bmodel_off ();
	QCPP_DONEG ();
}
void ad_trigger_bmodel_disable ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_bmodel_disable (game::self ());
	QCPP_DONEG ();
}
void ad_trigger_bmodel_reset ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_bmodel_reset ();
	QCPP_DONEG ();
}
void ad_trigger_bmodel_default ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_bmodel_default (game::self ());
	QCPP_DONEG ();
}
void ad_trigger_bmodel_setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_bmodel_setup ();
	QCPP_DONEG ();
}
void ad_check_bmodel_keys ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_check_bmodel_keys (game::self ());
}
void ad_check_bmodel_notouch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_check_bmodel_notouch (game::self ());
}
void ad_check_bmodel_modver ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_check_bmodel_modver (game::self ());
}
void ad_multi_trigger ()
{
	float* const qg = qcvm->globals;
	qc::ad_multi_trigger ();
	QCPP_DONEG ();
}
void ad_multi_killed ()
{
	float* const qg = qcvm->globals;
	qc::ad_multi_killed ();
	QCPP_DONEG ();
}
void ad_multi_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_multi_use ();
	QCPP_DONEG ();
}
void ad_multi_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_multi_touch ();
	QCPP_DONEG ();
}
void ad_multi_wait ()
{
	float* const qg = qcvm->globals;
	qc::ad_multi_wait (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
