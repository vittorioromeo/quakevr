// ad_triggers_states.cpp -- the game code of QuakeC's ad/ad_triggers_states.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
namespace fld
{
constexpr int oldorigin = 13;
constexpr int spawnflags = 89;
constexpr int pos1_z = 532;
} // namespace fld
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
constexpr int ad_SUB_Null = 9730;
constexpr int ad_entity_state_use = 9790;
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
	// Default
	if (self->volume == 0.0f)
	{
		self.set (&qfields::volume, ad_defvol);
		return;
	}
	// Out of range
	if (self->volume < 0.0f)
	{
		self.set (&qfields::volume, 0.0f);
		return;
	}
	// Out of range
	if (self->volume > 1.0f)
	{
		self.set (&qfields::volume, 1.0f);
	}
}

// ad/ad_triggers_states.qc:46
void ad_trigger_bmodel_sounds (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_sounds);
	switch (qcpp_case (self->sounds))
	{
		case 1:
			self.set (&qfields::noise, qstr::misc_secret_wav);
			break;
		case 2:
			self.set (&qfields::noise, game::Str (G->ad_SOUND_TALK));
			break;
		case 3:
			self.set (&qfields::noise, qstr::misc_trigger1_wav);
			break;
		case 4:
			self.set (&qfields::noise, game::Str (G->ad_SOUND_EMPTY));
			break;
		case 6:
			self.set (&qfields::noise, qstr::misc_secret3_wav);
			break;
	}
	if (QI (QCPP_SNE (self->noise, qstr::empty)))
	{
		bi::precache_sound (self->noise);
	}
	qc::ad_trigger_bmodel_volume (self, 1.0f);
}

// ad/ad_triggers_states.qc:64
void ad_trigger_bmodel_inview ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_inview);
	float ad_play_range;
	int ad_client;
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	if (!E (G->self)->ad_attachment)
	{
		game::self ().set (&qfields::ad_attachment, bi::spawn ());
		Ent (E (G->self)->ad_attachment).set (&qfields::owner, G->self);
		QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
		QSETV3 (G->self, fld::oldorigin, 509775, QV (OFS_RETURN));
		bi::setorigin (E (G->self)->ad_attachment, E (G->self)->oldorigin);
	}
	{
		const SelfScope selfScope (E (G->self)->ad_attachment);
		// Find a client in current PVS
		ad_client = bi::checkclient ().ofs ();
	}
	if ((float)((int)E (ad_client)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		if (qc::ad_visxray (game::self (), Ent (ad_client), qk::VEC_ORIGIN, qk::VEC_ORIGIN, 0.0f) != 0.0f)
		{
			float ad_play_dist = qbi::vlen (E (G->self)->oldorigin - E (ad_client)->origin);
			if (!QI (E (G->self)->t_length))
			{
				ad_play_range = ad_play_dist + 1.0f;
			}
			else
			{
				ad_play_range = E (G->self)->t_length;
			}
			float ad_play_angle = qc::ad_viewangle (E (G->self)->oldorigin,
			                                        E (ad_client)->origin,
			                                        45.0f,
			                                        1.0f,
			                                        E (ad_client)->v_angle.y);
			if ((ad_play_dist < ad_play_range) && (ad_play_angle > 30.0f) && (ad_play_angle < 60.0f))
			{
				game::self ().set (&qfields::wait, -1.0f);
				game::self ().set (&qfields::ad_bmodel_act, G->ad_activator);
				QCALLD (E (G->self)->ad_estate_fire);
				return;
			}
		}
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_trigger_bmodel_inview));
}

// ad/ad_triggers_states.qc:118
void ad_trigger_bmodel_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_fire);
	const Ent self = game::self ();
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if (((float)((int)self->spawnflags & (int)qk::ad_TRIG_DEVMODE)) && (G->ad_developer == 0.0f))
	{
		if ((self->ad_classtype == qk::ad_CT_TRIGONCE) || (self->ad_classtype == qk::ad_CT_TRIGMULTI))
		{
			return;
		}
	}
	if ((float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		if (self->ad_upgrade_axe && !qc::VR_AD_HasUpgrade (self->ad_bmodel_act, qk::ad_IT_UPGRADE_AXE))
		{
			return;
		}
		if (self->ad_upgrade_ssg && !qc::VR_AD_HasUpgrade (self->ad_bmodel_act, qk::ad_IT_UPGRADE_SSG))
		{
			return;
		}
		if (self->ad_upgrade_lg && !qc::VR_AD_HasUpgrade (self->ad_bmodel_act, qk::ad_IT_UPGRADE_LG))
		{
			return;
		}
	}
	if (self->ad_classtype == qk::ad_CT_TRIGSECRET)
	{
		if (!QI ((float)((int)E (self->ad_bmodel_act)->flags & (int)qk::FL_CLIENT)))
		{
			return;
		}
		if (self->count > 0.0f)
		{
			G->found_secrets = G->found_secrets + self->count;
			qc::WriteByte (to::everyone (), qk::SVC_FOUNDSECRET);
			// Secrets only work once
			self.set (&qfields::count, 0.0f);
		}
	}
	else
	{
		if (self->ad_classtype == qk::ad_CT_TRIGMULTI && self->count > 0.0f)
		{
			self.set (&qfields::count, self->count - 1.0f);
			if (self->count <= 0.0f)
			{
				self.set (&qfields::wait, -1.0f);
			}
		}
	}
	if (QI (QCPP_SNE (self->noise, qstr::empty)))
	{
		qc::sound (G->self, qk::CHAN_VOICE, self->noise, self->volume, qk::ATTN_NORM);
	}
	G->ad_activator = self->ad_bmodel_act;
	qc::ad_SUB_UseTargets ();
	if (self->wait > 0.0f)
	{
		if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
		{
			return;
		}
		self.set (&qfields::ad_attack_finished, G->time + self->wait);
		self.set (&qfields::nextthink, self->ad_attack_finished);
		self.set (&qfields::think, self->ad_estate_on);
		return;
	}
	self.set (&qfields::ad_attack_finished, G->time + qk::ad_LARGE_TIMER);
	QCALLD (self->ad_estate_off);
}

// ad/ad_triggers_states.qc:192
void ad_trigger_bmodel_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_use);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_bmodel_act, G->ad_activator);
	QCALLD (E (G->self)->ad_estate_fire);
}

// ad/ad_triggers_states.qc:202
void ad_trigger_bmodel_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_touch);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (!(float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_MONSTERS) &&
	    !(float)((int)E (G->other)->flags & (int)qk::FL_CLIENT))
	{
		return;
	}
	qc::ad_TargetMovedir (game::self (), G->self, 0.0f);
	if (!QI (qc::ad_CheckZeroVector (E (G->self)->movedir)))
	{
		bi::makevectors (E (G->other)->angles);
		if (qdot (G->v_forward, E (G->self)->movedir) < 0.0f)
		{
			return;
		}
	}
	game::self ().set (&qfields::ad_bmodel_act, G->other);
	QCALLD (E (G->self)->ad_estate_fire);
}

// ad/ad_triggers_states.qc:222
void ad_trigger_bmodel_anytouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_anytouch);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_bmodel_act, G->other);
	QCALLD (E (G->self)->ad_estate_fire);
}

// ad/ad_triggers_states.qc:231
void ad_trigger_bmodel_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_killed);
	game::self ().set (&qfields::health, E (G->self)->max_health);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
	game::self ().set (&qfields::ad_bmodel_act, G->ad_damage_attacker);
	QCALLD (E (G->self)->ad_estate_fire);
}

// ad/ad_triggers_states.qc:245
void ad_trigger_bmodel_restore (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_restore);
	if ((self->max_health > 0.0f) && !(float)((int)self->spawnflags & (int)qk::ad_TRIG_NODAMAGE))
	{
		self.set (&qfields::health, self->max_health);
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		self.set (&qfields::solid, qk::SOLID_BBOX);
	}
	else
	{
		if (!(float)((int)self->spawnflags & (int)qk::ad_TRIG_NOTOUCH) ||
		    (float)((int)self->spawnflags & (int)qk::ad_TRIG_ALWAYTOUCH))
		{
			self.set (&qfields::solid, qk::SOLID_TRIGGER);
		}
		else
		{
			self.set (&qfields::solid, qk::SOLID_NOT);
		}
	}
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
}

// ad/ad_triggers_states.qc:271
void ad_trigger_bmodel_delay ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_delay);
	if (E (G->self)->ad_estate == qk::ad_ESTATE_DISABLE)
	{
		return;
	}
	QSETF (G->self,
	       fld::spawnflags,
	       510075,
	       E (G->self)->spawnflags - (float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF));
	game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_bmodel_use));
	game::self ().set (&qfields::ad_attack_finished, 0.0f);
	game::self ().set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	if (E (G->self)->ad_classtype == qk::ad_CT_TRIGONCE && (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_INVIEW))
	{
		bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
		game::self ().set (&qfields::spawnflags,
		                   (float)((int)(float)((int)E (G->self)->spawnflags | (int)qk::ad_TRIG_NOTOUCH) |
		                           (int)qk::ad_TRIG_NODAMAGE));
		game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_bmodel_inview));
		QCALLD (E (G->self)->ad_estate_use);
		return;
	}
	if (E (G->self)->health && !(float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_NODAMAGE))
	{
		// save health for later
		game::self ().set (&qfields::max_health, E (G->self)->health);
		// damage trigger
		game::self ().set (&qfields::ad_th_die, game::Fn (fnum::ad_trigger_bmodel_killed));
	}
	else
	{
		if (!(float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_NOTOUCH) ||
		    (float)((int)E (G->self)->spawnflags & (int)qk::ad_TRIG_ALWAYTOUCH))
		{
			if (!E (G->self)->touch)
			{
				game::self ().set (&qfields::touch, game::Fn (fnum::ad_trigger_bmodel_touch));
			}
		}
	}
	qc::ad_trigger_bmodel_restore (game::self ());
}

// ad/ad_triggers_states.qc:318
void ad_trigger_bmodel_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_on);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) || (self->ad_attack_finished > G->time))
	{
		self.set (&qfields::solid, qk::SOLID_NOT);
		return;
	}
	qc::ad_trigger_bmodel_restore (self);
}

// ad/ad_triggers_states.qc:333
void ad_trigger_bmodel_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_off);
	const Ent self = game::self ();
	self.set (&qfields::oldorigin, qc::ad_bmodel_origin (G->self));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setsize (G->self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	QCALLD (self->ad_estate_disable);
}

// ad/ad_triggers_states.qc:344
void ad_trigger_bmodel_disable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_disable);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::think, game::Fn (fnum::ad_SUB_Null));
}

// ad/ad_triggers_states.qc:352
void ad_trigger_bmodel_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_reset);
	game::self ().set (&qfields::ad_attack_finished, 0.0f);
	QCALLD (E (G->self)->ad_estate_on);
}

// ad/ad_triggers_states.qc:360
void ad_trigger_bmodel_default (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_default);
	self.set (&qfields::ad_classgroup, qk::ad_CG_TRIGGERS);
	self.set (&qfields::ad_estate_on, game::Fn (fnum::ad_trigger_bmodel_on));
	self.set (&qfields::ad_estate_off, game::Fn (fnum::ad_trigger_bmodel_off));
	if (!self->ad_estate_fire)
	{
		self.set (&qfields::ad_estate_fire, game::Fn (fnum::ad_trigger_bmodel_fire));
	}
	self.set (&qfields::ad_estate_disable, game::Fn (fnum::ad_trigger_bmodel_disable));
	self.set (&qfields::ad_estate_reset, game::Fn (fnum::ad_trigger_bmodel_reset));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	qc::ad_trigger_bmodel_volume (self, 1.0f);
}

// ad/ad_triggers_states.qc:374
void ad_trigger_bmodel_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_bmodel_setup);
	qc::ad_trigger_bmodel_default (game::self ());
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_bmodel_delay));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_trigger_bmodel_delay));
		game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_trigger_bmodel_delay));
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	QCALLD (E (G->self)->ad_estate_use);
}

// ad/ad_triggers_states.qc:392
float ad_check_bmodel_keys (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_bmodel_keys);
	if (QCPP_SEQ (self->model, qstr::empty))
	{
		game::dprint (qstr::dot_dot_dot_dot_dot_dot, self->classname, qstr::space_lp, self->targetname, qstr::missing_model_key_nl);
		// Useless entity
		self.set (&qfields::ad_classtype, qk::ad_CT_DEVMARKER);
		// Stationary
		self.set (&qfields::movetype, qk::MOVETYPE_NONE);
		// no world interaction
		self.set (&qfields::solid, qk::SOLID_NOT);
		if (G->ad_developer > 0.0f)
		{
			bi::setmodel (self, Str (G->ad_MODEL_BROKEN));
		}
		else
		{
			bi::setmodel (self, qstr::empty);
		}
		bi::setsize (self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
		self.set (&qfields::pos1, glm::vec3 (0.0f, 0.0f, 0.0f));
		QSETF (self, fld::pos1_z, 510253, qbi::random () * 64.0f);
		bi::setorigin (self, self->pos1);
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_triggers_states.qc:423
float ad_check_bmodel_notouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_bmodel_notouch);
	if (((float)((int)self->spawnflags & (int)qk::ad_TRIG_NOTOUCH) && QCPP_SEQ (self->targetname, qstr::empty)) &&
	    self->health < 1.0f)
	{
		bi::dprint (qstr::no_touch_no_targetname_nl);
		bi::setmodel (self, self->model);
		self.set (&qfields::oldorigin, qc::ad_bmodel_origin (self));
		qc::ad_spawn_marker (self->oldorigin, qk::ad_SPNMARK_YELLOW);
		qc::ad_entity_hide (self);
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_triggers_states.qc:443
float ad_check_bmodel_modver (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_bmodel_modver);
	if ((float)((int)self->spawnflags & (int)qk::ad_TRIG_MODCHECK) != 0.0f)
	{
		if (qc::ad_CheckZeroVector (self->ad_modver_check) != 0.0f)
		{
			qc::ad_entity_hide (self);
			return 1.0f;
		}
		game::dprint (qstr::test,
		              self->ad_modver_check,
		              qstr::mod,
		              G->ad_mod_version,
		              qstr::patch,
		              G->ad_mod_patch,
		              qstr::beta,
		              G->ad_mod_beta,
		              qstr::nl);
		if (self->ad_modver_check.x > G->ad_mod_version)
		{
			return 0.0f;
		}
		if (self->ad_modver_check.y > G->ad_mod_patch)
		{
			return 0.0f;
		}
		if (self->ad_modver_check.z > G->ad_mod_beta)
		{
			return 0.0f;
		}
		qc::ad_entity_hide (self);
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_triggers_states.qc:473
void ad_multi_trigger ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_multi_trigger);
	qc::ad_trigger_bmodel_default (game::self ());
	qc::ad_trigger_bmodel_fire ();
}

// ad/ad_triggers_states.qc:477
void ad_multi_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_multi_killed);
	qc::ad_trigger_bmodel_default (game::self ());
	qc::ad_trigger_bmodel_killed ();
}

// ad/ad_triggers_states.qc:481
void ad_multi_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_multi_use);
	qc::ad_trigger_bmodel_default (game::self ());
	qc::ad_trigger_bmodel_use ();
}

// ad/ad_triggers_states.qc:485
void ad_multi_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_multi_touch);
	qc::ad_trigger_bmodel_default (game::self ());
	qc::ad_trigger_bmodel_touch ();
}

// ad/ad_triggers_states.qc:489
void ad_multi_wait (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_multi_wait);
	if (self->max_health != 0.0f)
	{
		self.set (&qfields::health, self->max_health);
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		self.set (&qfields::solid, qk::SOLID_BBOX);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
