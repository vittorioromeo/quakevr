// ad_triggers_states.cpp -- the game code of QuakeC's ad/ad_triggers_states.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_triggers.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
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
constexpr int volume = 540;
constexpr int noise = 101;
constexpr int ad_attachment = 3257;
constexpr int owner = 95;
constexpr int oldorigin = 13;
constexpr int wait = 511;
constexpr int ad_bmodel_act = 3201;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int count = 527;
constexpr int ad_attack_finished = 3034;
constexpr int health = 48;
constexpr int takedamage = 59;
constexpr int solid = 9;
constexpr int spawnflags = 89;
constexpr int ad_estate_use = 3342;
constexpr int ad_estate = 3338;
constexpr int max_health = 79;
constexpr int ad_th_die = 3029;
constexpr int touch = 42;
constexpr int movetype = 8;
constexpr int ad_classgroup = 3227;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_fire = 3343;
constexpr int ad_estate_disable = 3341;
constexpr int ad_estate_reset = 3344;
constexpr int use = 43;
constexpr int ad_classtype = 3226;
constexpr int pos1 = 530;
constexpr int pos1_z = 532;
} // namespace fld
namespace qb
{
constexpr int precache_sound = 18;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int checkclient = 16;
constexpr int makevectors = 2;
constexpr int setsize = 5;
constexpr int dprint = 22;
constexpr int setmodel = 4;
constexpr int vtos = 24;
constexpr int ftos = 23;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_triggers_states.qc:37
void ad_trigger_bmodel_volume (float ad_defvol)
{
	QCPP_ENTERF(10823, 3);
	// if (self.volume == 0) self.volume = ad_defvol; // Default
	if (E(G->self)->volume == 0.0f)
	{
		QSETF(G->self, fld::volume, 509709, ad_defvol);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.volume < 0) self.volume = 0; // Out of range
	if (E(G->self)->volume < 0.0f)
	{
		QSETF(G->self, fld::volume, 509715, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.volume > 1) self.volume = 1; // Out of range
	if (E(G->self)->volume > 1.0f)
	{
		QSETF(G->self, fld::volume, 509721, 1.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:46
void ad_trigger_bmodel_sounds ()
{
	QCPP_ENTERF(10824, 3);
	// if (self.sounds == 1) self.noise = "misc/secret.wav";
	switch (qcpp_case(E(G->self)->sounds))
	{
	case 1:
		QSETI(G->self, fld::noise, 509727, QSTR(56845, "misc/secret.wav"));
		// else if (self.sounds == 2) self.noise = ad_SOUND_TALK;
		break;
	case 2:
		QSETI(G->self, fld::noise, 509733, G->ad_SOUND_TALK);
		// else if (self.sounds == 3) self.noise = "misc/trigger1.wav";
		break;
	case 3:
		QSETI(G->self, fld::noise, 509739, QSTR(56846, "misc/trigger1.wav"));
		// else if (self.sounds == 4) self.noise = ad_SOUND_EMPTY;
		break;
	case 4:
		QSETI(G->self, fld::noise, 509745, G->ad_SOUND_EMPTY);
		// else if (self.sounds == 6) self.noise = "misc/secret3.wav";
		break;
	case 6:
		QSETI(G->self, fld::noise, 509751, QSTR(66953, "misc/secret3.wav"));
		break;
	}
	// if (self.noise != "") precache_sound(self.noise);
	if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	}
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:64
void ad_trigger_bmodel_inview ()
{
	QCPP_ENTERF(10825, 3);
	float ad_play_dist, ad_play_range, ad_play_angle, t0;
	int ad_client, ad_tself;
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_attachment) {
	if (!E(G->self)->ad_attachment)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_attachment, 509768, I(OFS_RETURN));
		// self.ad_attachment.owner = self;
		QSETI(E(G->self)->ad_attachment, fld::owner, 509771, G->self);
		// self.oldorigin = ad_bmodel_origin(self);
		QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
		QSETV3(G->self, fld::oldorigin, 509775, QV(OFS_RETURN));
		// setorigin(self.ad_attachment, self.oldorigin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->oldorigin);
	}
	// ad_tself = self; self = self.ad_attachment;
	ad_tself = G->self;
	G->self = E(G->self)->ad_attachment;
	// ad_client = checkclient ();  // Find a client in current PVS
	ad_client = QBUILTINI(qb::checkclient);
	// self = ad_tself;
	G->self = ad_tself;
	// if (ad_client.flags & ad_FL_CLIENT) {
	if ((float)((int)E(ad_client)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (ad_visxray(ad_client, ad_VEC_ORIGIN, ad_VEC_ORIGIN, ad_FALSE)) {
		t0 = qc::ad_visxray(ad_client, G->VEC_ORIGIN_, G->VEC_ORIGIN_, G->cVR_OffHand) != 0.0f;
		if (QI(t0))
		{
			// ad_play_dist = vlen(self.oldorigin - ad_client.origin);
			ad_play_dist = qbi::vlen(E(G->self)->oldorigin - E(ad_client)->origin);
			// if (!self.t_length) ad_play_range = ad_play_dist + 1;
			if (!QI(E(G->self)->t_length))
			{
				ad_play_range = ad_play_dist + 1.0f;
				// else ad_play_range = self.t_length;
			}
			else
			{
				ad_play_range = E(G->self)->t_length;
				// ad_play_angle = ad_viewangle(self.oldorigin, ad_client.origin, 45, ad_TRUE, ad_client.v_angle_y);
			}
			ad_play_angle = qc::ad_viewangle(E(G->self)->oldorigin, E(ad_client)->origin, 45.0f, G->TRUE_, E(ad_client)->v_angle.y);
			// if (ad_play_dist < ad_play_range && ad_play_angle > 30 && ad_play_angle < 60) {
			t0 = (ad_play_dist < ad_play_range) && (ad_play_angle > 30.0f);
			if (t0 && (ad_play_angle < 60.0f))
			{
				// self.wait = -1;
				QSETF(G->self, fld::wait, 509819, -1.0f);
				// self.ad_bmodel_act = ad_activator;
				QSETI(G->self, fld::ad_bmodel_act, 509821, G->ad_activator);
				// self.ad_estate_fire();
				QCALLD(E(G->self)->ad_estate_fire);
				// return;
				QCPP_LEAVE(); return;
			}
			// self.nextthink = time + 0.1;
		}
	}
	QSETF(G->self, fld::nextthink, 509827, G->time + 0.100000001f);
	// self.think = ad_trigger_bmodel_inview;
	QSETI(G->self, fld::think, 509829, G->ad_trigger_bmodel_inview);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:118
void ad_trigger_bmodel_fire ()
{
	QCPP_ENTERF(10826, 3);
	float t0, t1;
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_TRIG_DEVMODE && ad_developer == 0) {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = G->ad_developer == 0.0f;
	if (t0 && t1)
	{
		// if (self.ad_classtype == ad_CT_TRIGONCE ||
		t0 = E(G->self)->ad_classtype == G->ad_CT_TRIGONCE;
		if (!QI(t0))
		{
			// self.ad_classtype == ad_CT_TRIGMULTI) return;
			t1 = E(G->self)->ad_classtype == G->ad_CT_TRIGMULTI;
		}
		if (t0 || t1)
		{
			QCPP_LEAVE(); return;
		}
		// if ( self.ad_bmodel_act.flags & ad_FL_CLIENT ) {
	}
	if ((float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (self.ad_upgrade_axe && !VR_AD_HasUpgrade(self.ad_bmodel_act, ad_IT_UPGRADE_AXE)) return;
		t0 = E(G->self)->ad_upgrade_axe;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = !qc::VR_AD_HasUpgrade(QI(QF(E(G->self)->ad_bmodel_act)), G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		}
		if (t0 && t1)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.ad_upgrade_ssg && !VR_AD_HasUpgrade(self.ad_bmodel_act, ad_IT_UPGRADE_SSG)) return;
		t0 = E(G->self)->ad_upgrade_ssg;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = !qc::VR_AD_HasUpgrade(QI(QF(E(G->self)->ad_bmodel_act)), G->VR_ATT_DAGGER_);
		}
		if (t0 && t1)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.ad_upgrade_lg && !VR_AD_HasUpgrade(self.ad_bmodel_act, ad_IT_UPGRADE_LG)) return;
		t0 = E(G->self)->ad_upgrade_lg;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = !qc::VR_AD_HasUpgrade(QI(QF(E(G->self)->ad_bmodel_act)), G->QVR_VRBITS0_OFFHAND_RELOADING_);
		}
		if (t0 && t1)
		{
			QCPP_LEAVE(); return;
		}
		// if (self.ad_classtype == ad_CT_TRIGSECRET) {
	}
	if (E(G->self)->ad_classtype == G->ad_CT_TRIGSECRET)
	{
		// if (!(self.ad_bmodel_act.flags & ad_FL_CLIENT)) return;
		if (!QI((float)((int)E(E(G->self)->ad_bmodel_act)->flags & (int)G->FL_CLIENT_)))
		{
			QCPP_LEAVE(); return;
		}
		// if (self.count > 0) {
		if (E(G->self)->count > 0.0f)
		{
			// found_secrets = found_secrets + self.count;
			G->found_secrets = G->found_secrets + E(G->self)->count;
			// WriteByte (ad_MSG_ALL, ad_SVC_FOUNDSECRET);
			qc::WriteByte(G->VR_ATT_DAGGER_, G->SVC_FOUNDSECRET_);
			// self.count = 0; // Secrets only work once
			QSETF(G->self, fld::count, 509901, 0.0f);
		}
		// else if (self.ad_classtype == ad_CT_TRIGMULTI && self.count > 0) {
	}
	else
	{
		if (E(G->self)->ad_classtype == G->ad_CT_TRIGMULTI && E(G->self)->count > 0.0f)
		{
			// self.count = self.count - 1;
			QSETF(G->self, fld::count, 509913, E(G->self)->count - 1.0f);
			// if (self.count <= 0) self.wait = -1;
			if (E(G->self)->count <= 0.0f)
			{
				QSETF(G->self, fld::wait, 509918, -1.0f);
			}
			// if (self.noise != "") sound (self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
		}
	}
	if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), E(G->self)->volume, G->TRUE_);
	}
	// ad_activator = self.ad_bmodel_act;
	G->ad_activator = E(G->self)->ad_bmodel_act;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.wait > 0) {
	if (E(G->self)->wait > 0.0f)
	{
		// if (self.ad_estate & ad_ESTATE_BLOCK) return;
		if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_attack_finished = time + self.wait;
		QSETF(G->self, fld::ad_attack_finished, 509941, G->time + E(G->self)->wait);
		// self.nextthink = self.ad_attack_finished;
		QSETF(G->self, fld::nextthink, 509944, E(G->self)->ad_attack_finished);
		// self.think = self.ad_estate_on;
		QSETI(G->self, fld::think, 509947, E(G->self)->ad_estate_on);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = time + ad_LARGE_TIMER;
	QSETF(G->self, fld::ad_attack_finished, 509951, G->time + G->ad_LARGE_TIMER);
	// self.ad_estate_off();
	QCALLD(E(G->self)->ad_estate_off);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:192
void ad_trigger_bmodel_use ()
{
	QCPP_ENTERF(10827, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_bmodel_act = ad_activator;
	QSETI(G->self, fld::ad_bmodel_act, 509961, G->ad_activator);
	// self.ad_estate_fire();
	QCALLD(E(G->self)->ad_estate_fire);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:202
void ad_trigger_bmodel_touch ()
{
	QCPP_ENTERF(10828, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if ( !(self.spawnflags & ad_TRIG_MONSTERS) && !(other.flags & ad_FL_CLIENT) ) return;
	t0 = !(float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_);
	if (QI(t0))
	{
		t1 = !(float)((int)E(G->other)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// ad_TargetMovedir(self, ad_FALSE);
	qc::ad_TargetMovedir(G->self, G->cVR_OffHand);
	// if (!ad_CheckZeroVector(self.movedir)) {
	t0 = qc::ad_CheckZeroVector(E(G->self)->movedir);
	if (!QI(t0))
	{
		// makevectors (other.angles);
		QBUILTIN(qb::makevectors, E(G->other)->angles);
		// if (v_forward * self.movedir < 0) return;
		if (qdot(G->v_forward, E(G->self)->movedir) < 0.0f)
		{
			QCPP_LEAVE(); return;
		}
		// self.ad_bmodel_act = other;
	}
	QSETI(G->self, fld::ad_bmodel_act, 509995, G->other);
	// self.ad_estate_fire();
	QCALLD(E(G->self)->ad_estate_fire);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:222
void ad_trigger_bmodel_anytouch ()
{
	QCPP_ENTERF(10829, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_bmodel_act = other;
	QSETI(G->self, fld::ad_bmodel_act, 510005, G->other);
	// self.ad_estate_fire();
	QCALLD(E(G->self)->ad_estate_fire);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:231
void ad_trigger_bmodel_killed ()
{
	QCPP_ENTERF(10830, 7);
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 510011, E(G->self)->max_health);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 510018, 0.0f);
	// self.ad_bmodel_act = ad_damage_attacker;
	QSETI(G->self, fld::ad_bmodel_act, 510020, G->ad_damage_attacker);
	// self.ad_estate_fire();
	QCALLD(E(G->self)->ad_estate_fire);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:245
void ad_trigger_bmodel_restore ()
{
	QCPP_ENTERF(10831, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.max_health > 0 && !(self.spawnflags & ad_TRIG_NODAMAGE) ) {
	t0 = E(G->self)->max_health > 0.0f;
	if (QI(t0))
	{
		t1 = !(float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_);
	}
	if (t0 && t1)
	{
		// self.health = self.max_health;
		QSETF(G->self, fld::health, 510034, E(G->self)->max_health);
		// self.takedamage = ad_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 510036, G->TRUE_);
		// self.solid = ad_SOLID_BBOX;
		QSETF(G->self, fld::solid, 510038, G->VR_ATT_DAGGER_);
		// else if ( !(self.spawnflags & ad_TRIG_NOTOUCH) || self.spawnflags & ad_TRIG_ALWAYTOUCH)
	}
	else
	{
		t0 = !(float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
		if (!QI(t0))
		{
			t1 = (float)((int)E(G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
		}
		if (t0 || t1)
		{
			// self.solid = ad_SOLID_TRIGGER;
			QSETF(G->self, fld::solid, 510049, G->TRUE_);
			// else self.solid = ad_SOLID_NOT;
		}
		else
		{
			QSETF(G->self, fld::solid, 510052, 0.0f);
			// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
		}
	}
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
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
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:271
void ad_trigger_bmodel_delay ()
{
	QCPP_ENTERF(10832, 3);
	float t0, t1;
	// if (self.ad_estate == ad_ESTATE_DISABLE) return;
	if (E(G->self)->ad_estate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = QF(QCPP_ADDRESS(G->self, fld::spawnflags, 510075));
	QCPP_STOREP(QI(t1), QI(t0));
	// self.ad_estate_use = ad_trigger_bmodel_use;
	QSETI(G->self, fld::ad_estate_use, 510077, G->ad_trigger_bmodel_use);
	// self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 510079, 0.0f);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 510081, G->TRUE_);
	// if (self.ad_classtype == ad_CT_TRIGONCE && self.spawnflags & ad_TRIG_INVIEW) {
	if (E(G->self)->ad_classtype == G->ad_CT_TRIGONCE && (float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_))
	{
		// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
		QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
		// self.spawnflags = self.spawnflags | ad_TRIG_NOTOUCH | ad_TRIG_NODAMAGE;
		QSETF(G->self, fld::spawnflags, 510097, (float)((int)(float)((int)E(G->self)->spawnflags | (int)G->TRUE_) | (int)G->QVR_VRBITS0_HANDSTRACKED_));
		// self.ad_estate_use = ad_trigger_bmodel_inview;
		QSETI(G->self, fld::ad_estate_use, 510099, G->ad_trigger_bmodel_inview);
		// self.ad_estate_use();
		QCALLD(E(G->self)->ad_estate_use);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.health && !(self.spawnflags & ad_TRIG_NODAMAGE)) {
	t0 = E(G->self)->health;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !(float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_);
	}
	if (t0 && t1)
	{
		// self.max_health = self.health;   // save health for later
		QSETF(G->self, fld::max_health, 510113, E(G->self)->health);
		// self.ad_th_die = ad_trigger_bmodel_killed; // damage trigger
		QSETI(G->self, fld::ad_th_die, 510115, G->ad_trigger_bmodel_killed);
		// else {
		// if ( !(self.spawnflags & ad_TRIG_NOTOUCH) || self.spawnflags & ad_TRIG_ALWAYTOUCH) {
	}
	else
	{
		t0 = !(float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
		if (!QI(t0))
		{
			t1 = (float)((int)E(G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
		}
		if (t0 || t1)
		{
			// if (!self.touch) self.touch = ad_trigger_bmodel_touch;
			if (!E(G->self)->touch)
			{
				QSETI(G->self, fld::touch, 510128, G->ad_trigger_bmodel_touch);
			}
			// ad_trigger_bmodel_restore();
		}
	}
	qc::ad_trigger_bmodel_restore();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:318
void ad_trigger_bmodel_on ()
{
	QCPP_ENTERF(10833, 8);
	float t1;
	int t0;
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 510132, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 510134, 0.0f);
	// if (self.spawnflags & ad_ENT_STARTOFF || self.ad_attack_finished > time)
	t0 = QI((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	t1 = QF(t0) != 0.0f;
	if (!QI(t1))
	{
		t1 = E(G->self)->ad_attack_finished > G->time;
	}
	if (QF(t0) || t1)
	{
		// self.solid = ad_SOLID_NOT;
		QSETF(G->self, fld::solid, 510144, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// ad_trigger_bmodel_restore();
	qc::ad_trigger_bmodel_restore();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:333
void ad_trigger_bmodel_off ()
{
	QCPP_ENTERF(10834, 2);
	// self.oldorigin = ad_bmodel_origin(self);
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
	QSETV3(G->self, fld::oldorigin, 510151, QV(OFS_RETURN));
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 510153, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 510155, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 510157, 0.0f);
	// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_estate_disable();
	QCALLD(E(G->self)->ad_estate_disable);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:344
void ad_trigger_bmodel_disable ()
{
	QCPP_ENTERF(10835, 5);
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 510166, 0.0f);
	// self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 510168, G->ad_SUB_Null);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:352
void ad_trigger_bmodel_reset ()
{
	QCPP_ENTERF(10836, 4);
	// self.ad_attack_finished = 0;
	QSETF(G->self, fld::ad_attack_finished, 510171, 0.0f);
	// self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:360
void ad_trigger_bmodel_default ()
{
	QCPP_ENTERF(10837, 8);
	// self.ad_classgroup = ad_CG_TRIGGERS;
	QSETF(G->self, fld::ad_classgroup, 510176, G->ad_CG_TRIGGERS);
	// self.ad_estate_on = ad_trigger_bmodel_on;
	QSETI(G->self, fld::ad_estate_on, 510178, G->ad_trigger_bmodel_on);
	// self.ad_estate_off = ad_trigger_bmodel_off;
	QSETI(G->self, fld::ad_estate_off, 510180, G->ad_trigger_bmodel_off);
	// if (!self.ad_estate_fire) self.ad_estate_fire = ad_trigger_bmodel_fire;
	if (!E(G->self)->ad_estate_fire)
	{
		QSETI(G->self, fld::ad_estate_fire, 510184, G->ad_trigger_bmodel_fire);
	}
	// self.ad_estate_disable = ad_trigger_bmodel_disable;
	QSETI(G->self, fld::ad_estate_disable, 510186, G->ad_trigger_bmodel_disable);
	// self.ad_estate_reset = ad_trigger_bmodel_reset;
	QSETI(G->self, fld::ad_estate_reset, 510188, G->ad_trigger_bmodel_reset);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 510190, G->TRUE_);
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:374
void ad_trigger_bmodel_setup ()
{
	QCPP_ENTERF(10838, 1);
	// ad_trigger_bmodel_default();
	qc::ad_trigger_bmodel_default();
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 510199, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_bmodel_delay;
	QSETI(G->self, fld::ad_estate_use, 510201, G->ad_trigger_bmodel_delay);
	// if (self.spawnflags & ad_ENT_STARTOFF) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.ad_estate_use = ad_trigger_bmodel_delay;
		QSETI(G->self, fld::ad_estate_use, 510207, G->ad_trigger_bmodel_delay);
		// self.ad_estate_on = ad_trigger_bmodel_delay;
		QSETI(G->self, fld::ad_estate_on, 510209, G->ad_trigger_bmodel_delay);
		// self.ad_estate_off();
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate_use();
	QCALLD(E(G->self)->ad_estate_use);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:392
float ad_check_bmodel_keys ()
{
	QCPP_ENTERF(10839, 3);
	int t0;
	// if (self.model == "") {
	if (QCPP_SEQ(E(G->self)->model, QSTR(53425, "")))
	{
		// dprint ("\b[BMODEL]\b "); dprint (self.classname);
		QBUILTIN(qb::dprint, QSTR(68268, "........ "));
		QBUILTIN(qb::dprint, QF(E(G->self)->classname));
		// dprint (" ("); dprint (self.targetname);
		QBUILTIN(qb::dprint, QSTR(54256, " ("));
		QBUILTIN(qb::dprint, QF(E(G->self)->targetname));
		// dprint (") missing MODEL key!\n");
		QBUILTIN(qb::dprint, QSTR(68269, ") missing MODEL key!\n"));
		// self.ad_classtype = ad_CT_DEVMARKER;  // Useless entity
		QSETF(G->self, fld::ad_classtype, 510230, G->VR_WALLTORCH_KNOCK_SPEED_);
		// self.movetype = ad_MOVETYPE_NONE;  // Stationary
		QSETF(G->self, fld::movetype, 510232, 0.0f);
		// self.solid = ad_SOLID_NOT;    // no world interaction
		QSETF(G->self, fld::solid, 510234, 0.0f);
		// if (ad_developer > 0) setmodel(self, ad_MODEL_BROKEN);
		if (G->ad_developer > 0.0f)
		{
			QBUILTIN(qb::setmodel, G->self, G->ad_MODEL_BROKEN);
			// else setmodel(self,"");
		}
		else
		{
			QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
			// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		}
		QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.pos1 = '0 0 0';
		QSETV3(G->self, fld::pos1, 510249, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.pos1_z = random()*64;
		t0 = QI(qbi::random() * 64.0f);
		QSETF(G->self, fld::pos1_z, 510253, QF(t0));
		// setorigin(self, self.pos1);
		QBUILTIN(qb::setorigin, G->self, E(G->self)->pos1);
		// return ad_TRUE;
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_triggers_states.qc:423
float ad_check_bmodel_notouch ()
{
	QCPP_ENTERF(10840, 4);
	float t0, t1;
	// if (self.spawnflags & ad_TRIG_NOTOUCH && self.targetname == "" && self.health < 1) {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = QCPP_SEQ(E(G->self)->targetname, QSTR(53425, ""));
	}
	if ((t0 && t1) && E(G->self)->health < 1.0f)
	{
		// dprint("\b[TRIGGER]\b NO touch + NO targetname!\n");
		QBUILTIN(qb::dprint, QSTR(68270, "......... NO touch + NO targetname!\n"));
		// setmodel (self, self.model);
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
		// self.oldorigin = ad_bmodel_origin(self);
		QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
		QSETV3(G->self, fld::oldorigin, 510279, QV(OFS_RETURN));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide(G->self);
		// return ad_TRUE;
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_triggers_states.qc:443
float ad_check_bmodel_modver ()
{
	QCPP_ENTERF(10841, 4);
	float t0;
	// if (self.spawnflags & ad_TRIG_MODCHECK) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// if (ad_CheckZeroVector(self.ad_modver_check)) {
		t0 = qc::ad_CheckZeroVector(E(G->self)->ad_modver_check) != 0.0f;
		if (QI(t0))
		{
			// ad_entity_hide(self);
			qc::ad_entity_hide(G->self);
			// return ad_TRUE;
			return QRET(G->TRUE_);
		}
		// dprint("Test ("); dprint(vtos(self.ad_modver_check));
		QBUILTIN(qb::dprint, QSTR(68271, "Test ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->ad_modver_check));
		// dprint(") Mod ("); dprint(ftos(ad_mod_version));
		QBUILTIN(qb::dprint, QSTR(68272, ") Mod ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_mod_version));
		// dprint(") Patch ("); dprint(ftos(ad_mod_patch));
		QBUILTIN(qb::dprint, QSTR(68273, ") Patch ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_mod_patch));
		// dprint(") Beta ("); dprint(ftos(ad_mod_beta));
		QBUILTIN(qb::dprint, QSTR(68274, ") Beta ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_mod_beta));
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		// if (self.ad_modver_check_x > ad_mod_version) return ad_FALSE;
		if (E(G->self)->ad_modver_check.x > G->ad_mod_version)
		{
			return QRET(0.0f);
		}
		// else if (self.ad_modver_check_y > ad_mod_patch) return ad_FALSE;
		if (E(G->self)->ad_modver_check.y > G->ad_mod_patch)
		{
			return QRET(0.0f);
		}
		// else if (self.ad_modver_check_z > ad_mod_beta) return ad_FALSE;
		if (E(G->self)->ad_modver_check.z > G->ad_mod_beta)
		{
			return QRET(0.0f);
		}
		// else { ad_entity_hide(self); return ad_TRUE; }
		qc::ad_entity_hide(G->self);
		return QRET(G->TRUE_);
	}
	// return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_triggers_states.qc:473
void ad_multi_trigger ()
{
	QCPP_ENTERF(10842, 1);
	// ad_trigger_bmodel_default();
	QCPP_CALL(510341, 0, qct::ad_trigger_bmodel_default);
	// ad_trigger_bmodel_fire();
	QCPP_CALL(510342, 0, qct::ad_trigger_bmodel_fire);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:477
void ad_multi_killed ()
{
	QCPP_ENTERF(10843, 1);
	// ad_trigger_bmodel_default();
	QCPP_CALL(510344, 0, qct::ad_trigger_bmodel_default);
	// ad_trigger_bmodel_killed();
	QCPP_CALL(510345, 0, qct::ad_trigger_bmodel_killed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:481
void ad_multi_use ()
{
	QCPP_ENTERF(10844, 1);
	// ad_trigger_bmodel_default();
	QCPP_CALL(510347, 0, qct::ad_trigger_bmodel_default);
	// ad_trigger_bmodel_use();
	QCPP_CALL(510348, 0, qct::ad_trigger_bmodel_use);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:485
void ad_multi_touch ()
{
	QCPP_ENTERF(10845, 1);
	// ad_trigger_bmodel_default();
	QCPP_CALL(510350, 0, qct::ad_trigger_bmodel_default);
	// ad_trigger_bmodel_touch();
	QCPP_CALL(510351, 0, qct::ad_trigger_bmodel_touch);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_triggers_states.qc:489
void ad_multi_wait ()
{
	QCPP_ENTERF(10846, 3);
	// if (self.max_health) {
	if (E(G->self)->max_health != 0.0f)
	{
		// self.health = self.max_health;
		QSETF(G->self, fld::health, 510357, E(G->self)->max_health);
		// self.takedamage = ad_DAMAGE_YES;
		QSETF(G->self, fld::takedamage, 510359, G->TRUE_);
		// self.solid = ad_SOLID_BBOX;
		QSETF(G->self, fld::solid, 510361, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_trigger_bmodel_volume ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_bmodel_volume (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_trigger_bmodel_sounds ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_bmodel_sounds ();
	QCPP_DONEG();
}
void ad_trigger_bmodel_inview ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_bmodel_inview ();
	QCPP_DONEG();
}
void ad_trigger_bmodel_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_bmodel_fire ();
	QCPP_DONEG();
}
void ad_trigger_bmodel_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_bmodel_use ();
	QCPP_DONEG();
}
void ad_trigger_bmodel_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_bmodel_touch ();
	QCPP_DONEG();
}
void ad_trigger_bmodel_anytouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_bmodel_anytouch ();
	QCPP_DONEG();
}
void ad_trigger_bmodel_killed ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_bmodel_killed ();
	QCPP_DONEG();
}
void ad_trigger_bmodel_restore ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_bmodel_restore ();
	QCPP_DONEG();
}
void ad_trigger_bmodel_delay ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_bmodel_delay ();
	QCPP_DONEG();
}
void ad_trigger_bmodel_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_bmodel_on ();
	QCPP_DONEG();
}
void ad_trigger_bmodel_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_bmodel_off ();
	QCPP_DONEG();
}
void ad_trigger_bmodel_disable ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_bmodel_disable ();
	QCPP_DONEG();
}
void ad_trigger_bmodel_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_bmodel_reset ();
	QCPP_DONEG();
}
void ad_trigger_bmodel_default ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_bmodel_default ();
	QCPP_DONEG();
}
void ad_trigger_bmodel_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_bmodel_setup ();
	QCPP_DONEG();
}
void ad_check_bmodel_keys ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_check_bmodel_keys ();
}
void ad_check_bmodel_notouch ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_check_bmodel_notouch ();
}
void ad_check_bmodel_modver ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_check_bmodel_modver ();
}
void ad_multi_trigger ()
{
	float *const qg = qcvm->globals;
	qc::ad_multi_trigger ();
	QCPP_DONEG();
}
void ad_multi_killed ()
{
	float *const qg = qcvm->globals;
	qc::ad_multi_killed ();
	QCPP_DONEG();
}
void ad_multi_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_multi_use ();
	QCPP_DONEG();
}
void ad_multi_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_multi_touch ();
	QCPP_DONEG();
}
void ad_multi_wait ()
{
	float *const qg = qcvm->globals;
	qc::ad_multi_wait ();
	QCPP_DONEG();
}
} // namespace qct
