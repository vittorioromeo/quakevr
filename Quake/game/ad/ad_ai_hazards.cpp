// ad_ai_hazards.cpp -- the game code of QuakeC's ad/ad_ai_hazards.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_ai.h"
#include "decls/ad.h"
#include "decls/ad_client.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_ai_hazards.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int frame = 30;
constexpr int volume = 540;
constexpr int ad_pos3 = 3075;
constexpr int ad_pos3_z = 3077;
constexpr int ad_finaldest_z = 3070;
constexpr int angles = 19;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_PreCache_Flame = 10217;
constexpr int ad_HazardProjectile_CheckLimit = 10219;
constexpr int ad_HazardProjectile_AddCounter = 10220;
constexpr int ad_HazardProjectile_Finished = 10221;
constexpr int ad_Animate_HazardProjectile = 10223;
constexpr int ad_Touch_HazardProjectile = 10224;
constexpr int ad_SpriteCount_Flame = 10225;
constexpr int ad_Launch_Flame = 10226;
constexpr int ad_Fire_Trail = 10227;
constexpr int ad_Launch_Trail = 10228;
constexpr int ad_Launch_Hazard = 10229;
constexpr int ad_model_fade = 9780;
constexpr int ad_Custom_ParticleTrail = 10072;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ambience_flames1_wav {67614}; // "ambience/flames1.wav"
constexpr game::StrImm ambience_flames2_wav {67615}; // "ambience/flames2.wav"
constexpr game::StrImm ambience_flames3_wav {67616}; // "ambience/flames3.wav"
constexpr game::StrImm ambience_flames4_wav {67617}; // "ambience/flames4.wav"
constexpr game::StrImm dknight_dprince_miss_wav {67629}; // "dknight/dprince_miss.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster {67618}; // "........ Monster ("
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm proj_flame {67620}; // "proj_flame"
constexpr game::StrImm proj_hazard {67628}; // "proj_hazard"
constexpr game::StrImm proj_trail {67627}; // "proj_trail"
constexpr game::StrImm setup_max {67619}; // ") Setup Max ("
constexpr game::StrImm sweeper_hazard_miss_wav {67630}; // "sweeper/hazard_miss.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_ai_hazards.qc:78
void ad_PreCache_Flame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PreCache_Flame);
	// 16 (wide) x  48 (high)
	bi::precache_model (Str (G->ad_MODEL_PROJ_FLAMETINY));
	// 24 (wide) x  64 (high)
	bi::precache_model (Str (G->ad_MODEL_PROJ_FLAMESML));
	// 32 (wide) x  96 (high)
	bi::precache_model (Str (G->ad_MODEL_PROJ_FLAMEMED));
	bi::precache_sound (qstr::ambience_flames1_wav);
	bi::precache_sound (qstr::ambience_flames2_wav);
	bi::precache_sound (qstr::ambience_flames3_wav);
	bi::precache_sound (qstr::ambience_flames4_wav);
}

// ad/ad_ai_hazards.qc:107
float ad_HazardProjectile_CheckLimit (Ent ad_targ, float ad_maxextra)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_HazardProjectile_CheckLimit);
	if (E (ad_targ)->ad_proj_limit <= 0.0f)
	{
		ad_targ.set (&qfields::ad_proj_limit, qk::ad_PROJ_MAXLIMIT);
		game::dprint (qstr::monster, E (ad_targ)->classname, qstr::setup_max, E (ad_targ)->ad_proj_limit, qstr::nl);
	}
	if (E (ad_targ)->ad_dpp_flame == 0.0f)
	{
		ad_targ.set (&qfields::ad_dpp_flame, 0.0199999996f);
	}
	if (E (ad_targ)->ad_proj_count < (E (ad_targ)->ad_proj_limit - ad_maxextra))
	{
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_ai_hazards.qc:134
void ad_HazardProjectile_AddCounter (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_HazardProjectile_AddCounter);
	if (E (ad_targ)->ad_proj_source != G->world)
	{
		if (E (E (ad_targ)->ad_proj_source)->ad_proj_count >= 0.0f)
		{
			E (ad_targ)->ad_proj_source.set (&qfields::ad_proj_count, E (E (ad_targ)->ad_proj_source)->ad_proj_count + 1.0f);
		}
	}
}

// ad/ad_ai_hazards.qc:148
void ad_HazardProjectile_Finished (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_HazardProjectile_Finished);
	if (E (ad_targ)->ad_proj_source != G->world)
	{
		if (E (E (ad_targ)->ad_proj_source)->ad_proj_count > 0.0f)
		{
			E (ad_targ)->ad_proj_source.set (&qfields::ad_proj_count, E (E (ad_targ)->ad_proj_source)->ad_proj_count - 1.0f);
		}
	}
	ad_targ.set (&qfields::ad_proj_source, G->world);
	if (E (ad_targ)->ad_part_exitpuff != 0.0f)
	{
		qc::ad_SpawnExplosion (qk::ad_EXPLODE_BURST_SMOKE, E (ad_targ)->origin + E (ad_targ)->view_ofs, qstr::empty);
	}
	if (E (ad_targ)->ad_part_exitsound != 0.0f)
	{
		qc::sound (ad_targ, qk::CHAN_WEAPON, Str (G->ad_SOUND_EMPTY), 1.0f, 1.0f);
		qc::sound (ad_targ, qk::CHAN_VOICE, Str (G->ad_SOUND_EMPTY), 1.0f, 1.0f);
		qc::sound (ad_targ, qk::CHAN_ITEM, Str (G->ad_SOUND_EMPTY), 1.0f, 1.0f);
		qc::sound (ad_targ, qk::CHAN_BODY, Str (G->ad_SOUND_EMPTY), 1.0f, 1.0f);
	}
	if (E (ad_targ)->ad_part_exitfade != 0.0f)
	{
		qc::ad_entity_stop (ad_targ);
		ad_targ.set (&qfields::nextthink, G->time + 0.0199999996f);
		ad_targ.set (&qfields::think, game::Fn (fnum::ad_model_fade));
		return;
	}
	qc::ad_entity_remove (ad_targ, 0.100000001f);
}

// ad/ad_ai_hazards.qc:187
void ad_Animate_HazardProjectile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Animate_HazardProjectile);
	if ((E (self->owner)->ad_part_exitbusy > 0.0f) && (self->ad_part_exitbusy == 0.0f))
	{
		if (qbi::random () < 0.5f)
		{
			self.set (&qfields::ad_attack_finished, 0.0f);
		}
		else
		{
			self.set (&qfields::ad_attack_finished, G->time + 0.0500000007f);
		}
		if (self->ad_part_exitpuff && (qbi::random () < 0.5f))
		{
			self.set (&qfields::ad_part_exitpuff, 0.0f);
		}
		self.set (&qfields::ad_part_exitbusy, 1.0f);
	}
	if (self->ad_attack_finished < G->time)
	{
		qc::ad_HazardProjectile_Finished (self);
		return;
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	if (self->ad_walkframe >= qk::ad_FRAME_FLAME)
	{
		self.set (&qfields::ad_walkframe, 0.0f);
	}
	float t1 = QF (QCPP_ADDRESS (self, fld::frame, 473608));
	QCPP_STOREP (QI (t1), QI (self->ad_walkframe));
	int t0 = QI (QCPP_SNE (self->noise, qstr::empty));
	if (t0)
	{
		t1 = self->volume < G->time;
	}
	if (QF (t0) && t1)
	{
		qc::sound (self, qk::CHAN_AUTO, self->noise, 0.300000012f, qk::ATTN_IDLE);
		t1 = QF (QCPP_ADDRESS (self, fld::volume, 473624));
		QCPP_STOREP (QI (t1), QI (G->time + 1.0f));
	}
	if (G->ad_ext_dppart != 0.0f)
	{
		if (E (self->owner)->ad_dpp_flame > 0.0f)
		{
			F (OFS_RETURN) = qc::ad_query_configflag (qk::ad_SVR_SPRPARTON);
			t0 = QI (F (OFS_RETURN) == 0.0f);
			if (t0)
			{
				F (OFS_RETURN) = qbi::random ();
				t1 = F (OFS_RETURN) < E (self->owner)->ad_dpp_flame;
			}
			if (QF (t0) && t1)
			{
				if (self->ad_part_style == qk::ad_PARTICLE_BURST_RED)
				{
					bi::particleeffectnum (Str (G->ad_DPP_FLAMES));
					bi::pointparticles (F (OFS_RETURN), self->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
				}
			}
		}
	}
	else
	{
		if (qbi::random () < 0.0500000007f)
		{
			qc::ad_SpawnProjectileSmoke (self->origin, 200.0f, 50.0f, 250.0f);
		}
		if (qbi::random () < self->ad_part_chance)
		{
			glm::vec3 v0 = self->origin + self->ad_part_ofs;
			t0 = QI (self->ad_part_base);
			t0 = QI (QF (t0) + (qbi::random () * self->ad_part_rand));
			qc::ad_particle_explode (self, v0, QF (t0), self->ad_part_life + qbi::random (), self->ad_part_style, 0.0f);
		}
	}
	self.set (&qfields::think, game::Fn (fnum::ad_Animate_HazardProjectile));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_ai_hazards.qc:241
void ad_Touch_HazardProjectile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Touch_HazardProjectile);
	// Marked for removal
	if (E (G->self)->ad_touchedvoid != 0.0f)
	{
		return;
	}
	if (qc::ad_check_skycontent (game::self (), E (G->self)->origin) != 0.0f)
	{
		qc::ad_HazardProjectile_Finished (G->self);
		return;
	}
	// Touching attacker, do nothing
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// trigger field, do nothing
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		return;
	}
	// Touching other hazards
	if (E (G->other)->ad_classgroup == qk::ad_CG_PROJHAZARD)
	{
		return;
	}
	// Hazard finished, no more touch
	if (E (G->self)->ad_attack_finished < G->time)
	{
		return;
	}
	// Slow down touch damage
	if (E (G->self)->ad_pain_finished > G->time)
	{
		return;
	}
	// Slow down velocity bounce
	game::self ().set (&qfields::velocity, E (G->self)->velocity * 0.5f);
	// Slow down touch/pain cycle
	game::self ().set (&qfields::ad_pain_finished, G->time + 0.100000001f);
	// No more particle trail effect
	game::self ().set (&qfields::ad_part_qctrail, 0.0f);
	if (E (G->self)->solid != qk::SOLID_TRIGGER)
	{
		game::self ().set (&qfields::solid, qk::SOLID_TRIGGER);
		bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
	}
	if (E (G->other)->takedamage != 0.0f)
	{
		if (E (G->other)->ad_classgroup == E (E (G->self)->owner)->ad_classgroup)
		{
			game::self ().set (&qfields::dmg, 0.0f);
		}
		else
		{
			game::self ().set (&qfields::dmg, 1.0f);
			game::self ().set (&qfields::cnt, 1.0f + G->ad_skill);
			while (frame.turn () && (E (G->self)->cnt > 0.0f))
			{
				game::self ().set (&qfields::dmg, E (G->self)->dmg + qbi::random ());
				game::self ().set (&qfields::cnt, E (G->self)->cnt - 1.0f);
			}
		}
		float t0 = (float)((int)E (G->other)->flags & (int)qk::FL_CLIENT);
		int t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI ((float)((int)E (G->other)->ad_moditems & (int)qk::ad_IT_ARTLAVASHIELD));
		}
		if (t0 && QF (t1))
		{
			qc::ad_PlayLavaShieldSound (G->other);
			if (E (G->self)->dmg > 0.0f)
			{
				game::self ().set (&qfields::dmg, qbi::floor (E (G->self)->dmg * 0.5f));
			}
		}
		if (E (G->self)->ad_infightextra <= 0.0f)
		{
			game::self ().set (&qfields::ad_infightextra, 1.0f);
		}
		if (E (G->self)->dmg > 0.0f)
		{
			game::self ().set (&qfields::dmg, qbi::floor (E (G->self)->ad_infightextra * E (G->self)->dmg));
		}
		if (!(E (G->self)->dmg > 0.0f))
		{
			return;
		}
		qc::ad_spawn_touchblood (G->self, G->other, E (G->self)->dmg);
		qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->dmg, qk::ad_DAMARMOR);
		if (!(QCPP_SNE (E (G->self)->ad_part_soundtouch, qstr::empty) && (E (G->self)->ad_part_soundtimer < G->time)))
		{
			return;
		}
		game::self ().set (&qfields::ad_part_soundtimer, G->time + 0.300000012f);
		game::self ().set (&qfields::volume, 0.5f + (qbi::random () * 0.5f));
		qc::sound (G->self,
		           qk::CHAN_WEAPON,
		           Str (QI (E (G->self)->ad_part_soundtouch.bits ())),
		           E (G->self)->volume,
		           qk::ad_ATTN_FEET);
		return;
	}
	if (QI (QCPP_SNE (E (G->self)->ad_part_soundmiss, qstr::empty)))
	{
		qc::sound (G->self, qk::CHAN_WEAPON, Str (QI (E (G->self)->ad_part_soundmiss.bits ())), 1.0f, qk::ad_ATTN_FEET);
		game::self ().set (&qfields::ad_part_soundmiss, qstr::empty);
	}
}

// ad/ad_ai_hazards.qc:323
float ad_SpriteCount_Flame (glm::vec3 ad_waveqty)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SpriteCount_Flame);
	float ad_wave_count = ad_waveqty.x + (G->ad_skill * ad_waveqty.y);
	if (ad_wave_count > ad_waveqty.z)
	{
		ad_wave_count = ad_waveqty.z;
	}
	return ad_wave_count;
}

// ad/ad_ai_hazards.qc:333
void ad_Launch_Flame (Ent ad_targ,
                      glm::vec3 ad_org,
                      glm::vec3 ad_dir,
                      float ad_proj_color,
                      float ad_proj_size,
                      float ad_proj_life,
                      float ad_proj_speed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Launch_Flame);
	if (!QI (qc::ad_HazardProjectile_CheckLimit (ad_targ, 1.0f)))
	{
		return;
	}
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	G->ad_newmis.set (&qfields::owner, ad_targ);
	// obj name, not really used anymore
	G->ad_newmis.set (&qfields::classname, qstr::proj_flame);
	// Class type number, quick identity
	G->ad_newmis.set (&qfields::ad_classtype, qk::ad_CT_PROJ_FLAME);
	// Special Hazard Projectile Type
	G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_PROJHAZARD);
	// Projectile Speed (velocity)
	G->ad_newmis.set (&qfields::ad_attack_speed, ad_proj_speed);
	// Offset for particle effects
	G->ad_newmis.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 16.0f));
	// Save starting origin
	G->ad_newmis.set (&qfields::origin, ad_org);
	G->ad_newmis.set (&qfields::oldorigin, ad_org);
	// Move to start point
	bi::setorigin (G->ad_newmis, E (G->ad_newmis)->origin);
	if (E (G->ad_newmis)->ad_attack_speed <= 0.0f)
	{
		G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_NONE);
	}
	else
	{
		G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	}
	G->ad_newmis.set (&qfields::solid, qk::SOLID_TRIGGER);
	float t0 = (float)((int)E (ad_targ)->flags & (int)qk::FL_MONSTER);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (E (ad_targ)->enemy)->flags & (int)qk::FL_MONSTER);
	}
	if (t0 && t1)
	{
		G->ad_newmis.set (&qfields::ad_infightextra, E (ad_targ)->ad_infightextra);
	}
	G->ad_newmis.set (&qfields::touch, game::Fn (fnum::ad_Touch_HazardProjectile));
	if (ad_proj_life <= 0.0f)
	{
		t0 = G->time + qk::ad_LIFE_FLAME;
		t0 = t0 + qbi::random ();
		G->ad_newmis.set (&qfields::ad_attack_finished, t0 + qbi::random ());
	}
	else
	{
		G->ad_newmis.set (&qfields::ad_attack_finished, G->time + ad_proj_life);
	}
	G->ad_newmis.set (&qfields::ad_part_exitpuff, E (ad_targ)->ad_part_exitpuff);
	G->ad_newmis.set (&qfields::ad_part_exitsound, E (ad_targ)->ad_part_exitsound);
	G->ad_newmis.set (&qfields::ad_part_exitfade, E (ad_targ)->ad_part_exitfade);
	G->ad_newmis.set (&qfields::ad_proj_source, ad_targ);
	qc::ad_HazardProjectile_AddCounter (G->ad_newmis);
	if (ad_proj_size <= 0.0f)
	{
		G->ad_newmis.set (&qfields::lip, qbi::random ());
		if (E (G->ad_newmis)->lip < 0.200000003f)
		{
			ad_proj_size = qk::ad_FLAME_MED;
		}
		else if (E (G->ad_newmis)->lip < 0.5f)
		{
			ad_proj_size = qk::ad_FLAME_SML;
		}
		else
		{
			ad_proj_size = qk::ad_FLAME_TINY;
		}
	}
	if (ad_proj_size == qk::ad_FLAME_SML)
	{
		G->ad_newmis.set (&qfields::ad_bbmins, glm::vec3 (-6.0f, -6.0f, 0.0f));
		G->ad_newmis.set (&qfields::ad_bbmaxs, glm::vec3 (6.0f, 6.0f, 24.0f));
		if (ad_proj_color == qk::ad_FLAME_BLUE)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_BFLAMESML));
			// 24x64 BB=12x24
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_FLAMESML));
		}
	}
	else if (ad_proj_size == qk::ad_FLAME_MED)
	{
		G->ad_newmis.set (&qfields::ad_bbmins, glm::vec3 (-8.0f, -8.0f, 0.0f));
		G->ad_newmis.set (&qfields::ad_bbmaxs, glm::vec3 (8.0f, 8.0f, 32.0f));
		if (ad_proj_color == qk::ad_FLAME_BLUE)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_BFLAMEMED));
			// 32x96 BB=16x32
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_FLAMEMED));
		}
	}
	else
	{
		G->ad_newmis.set (&qfields::ad_bbmins, glm::vec3 (-4.0f, -4.0f, 0.0f));
		G->ad_newmis.set (&qfields::ad_bbmaxs, glm::vec3 (4.0f, 4.0f, 16.0f));
		if (ad_proj_color == qk::ad_FLAME_BLUE)
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_BFLAMETINY));
			// 16x48 BB=8x16
		}
		else
		{
			bi::setmodel (G->ad_newmis, Str (G->ad_MODEL_PROJ_FLAMETINY));
		}
	}
	bi::setsize (G->ad_newmis, E (G->ad_newmis)->ad_bbmins, E (G->ad_newmis)->ad_bbmaxs);
	G->ad_newmis.set (&qfields::ad_walkframe, qbi::rint (qbi::random () * qk::ad_FRAME_FLAME));
	if (E (G->ad_newmis)->ad_walkframe >= qk::ad_FRAME_FLAME)
	{
		G->ad_newmis.set (&qfields::ad_walkframe, 0.0f);
	}
	G->ad_newmis.set (&qfields::frame, E (G->ad_newmis)->ad_walkframe);
	G->ad_newmis.set (&qfields::velocity, ad_dir);
	G->ad_newmis.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	G->ad_newmis.set (&qfields::lip, qbi::random ());
	if (E (G->ad_newmis)->lip < 0.25f)
	{
		G->ad_newmis.set (&qfields::noise, qstr::ambience_flames1_wav);
	}
	else if (E (G->ad_newmis)->lip < 0.5f)
	{
		G->ad_newmis.set (&qfields::noise, qstr::ambience_flames2_wav);
	}
	else if (E (G->ad_newmis)->lip < 0.75f)
	{
		G->ad_newmis.set (&qfields::noise, qstr::ambience_flames3_wav);
	}
	else
	{
		G->ad_newmis.set (&qfields::noise, qstr::ambience_flames4_wav);
	}
	qc::sound (G->ad_newmis, qk::CHAN_VOICE, Str (QI (E (G->ad_newmis)->noise.bits ())), 0.300000012f, qk::ATTN_IDLE);
	G->ad_newmis.set (&qfields::volume, G->time + 1.0f);
	if (ad_proj_color == qk::ad_FLAME_BLUE)
	{
		G->ad_newmis.set (&qfields::ad_part_trstyle, qk::ad_PARTICLE_TRAIL_PLASMA);
	}
	G->ad_newmis.set (&qfields::ad_part_trstyle, qk::ad_PARTICLE_TRAIL_YELLOW);
	qc::ad_Default_ParticleTrail (G->ad_newmis);
	G->ad_newmis.set (&qfields::nextthink, G->time + 0.100000001f);
	G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_Animate_HazardProjectile));
}

// ad/ad_ai_hazards.qc:441
void ad_Fire_Trail ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Fire_Trail);
	float ad_trblocked;
	if (E (G->self)->count < 0.0f)
	{
		return;
	}
	if (!QI (qc::ad_HazardProjectile_CheckLimit (Ent (QI (E (G->self)->owner.bits ())), 1.0f)))
	{
		ad_trblocked = 1.0f;
	}
	else
	{
		float ad_trstepup = 0.0f;
		ad_trblocked = 0.0f;
		game::self ().set (&qfields::pos2,
		                   E (G->self)->pos1 + (E (G->self)->movedir * E (E (G->self)->owner)->ad_proj_trdist));
		if (bi::pointcontents (E (G->self)->pos2) == qk::CONTENT_SOLID)
		{
			if (bi::pointcontents (E (G->self)->pos2 + E (G->self)->ad_finaldest) == qk::CONTENT_EMPTY)
			{
				bi::traceline (E (G->self)->pos2 + E (G->self)->ad_finaldest, E (G->self)->pos2, 1.0f, G->self);
				game::self ().set (&qfields::pos2, G->trace_endpos + glm::vec3 (0.0f, 0.0f, 8.0f));
				ad_trstepup = 1.0f;
			}
			else
			{
				ad_trblocked = 1.0f;
			}
		}
		if (bi::pointcontents (E (G->self)->pos2) != qk::CONTENT_EMPTY)
		{
			ad_trblocked = 1.0f;
		}
		else
		{
			bi::traceline (E (G->self)->pos1, E (G->self)->pos2, 1.0f, G->self);
			if ((G->trace_fraction < 1.0f) && (ad_trstepup == 0.0f))
			{
				ad_trblocked = 1.0f;
			}
			else
			{
				bi::traceline (E (G->self)->pos2, E (G->self)->pos2 - (E (G->self)->ad_finaldest * 2.0f), 1.0f, G->self);
				game::self ().set (&qfields::t_length, qbi::fabs (E (G->self)->pos1.z - G->trace_endpos.z));
				if (E (G->self)->t_length > (E (E (G->self)->owner)->ad_proj_trstep + 8.0f))
				{
					ad_trblocked = 1.0f;
				}
				if (bi::pointcontents (G->trace_endpos) != qk::CONTENT_EMPTY)
				{
					ad_trblocked = 1.0f;
				}
			}
		}
		if (ad_trblocked == 0.0f)
		{
			game::self ().set (&qfields::pos1, G->trace_endpos);
			float t0 = E (E (G->self)->owner)->ad_proj_trlife;
			t0 = t0 + qbi::random ();
			game::self ().set (&qfields::height, t0 + qbi::random ());
			QSETV (OFS_RETURN, qc::ad_vecrand (0.0f, E (E (G->self)->owner)->ad_proj_trwobble, 1.0f));
			QSETV3 (G->self, fld::ad_pos3, 474161, QV (OFS_RETURN));
			QSETF (G->self, fld::ad_pos3_z, 474163, 0.0f);
			game::self ().set (&qfields::ad_pos3, E (G->self)->ad_pos3 + E (G->self)->pos1);
			qc::ad_Launch_Flame (Ent (QI (E (G->self)->owner.bits ())),
			                     E (G->self)->ad_pos3,
			                     glm::vec3 (0.0f, 0.0f, 0.0f),
			                     E (G->self)->lip,
			                     -1.0f,
			                     E (G->self)->height,
			                     0.0f);
		}
	}
	game::self ().set (&qfields::count, E (G->self)->count - 1.0f);
	if ((E (G->self)->count <= 0.0f) || (ad_trblocked == 1.0f))
	{
		game::self ().set (&qfields::count, 0.0f);
		game::self ().set (&qfields::origin, E (G->self)->pos1 + glm::vec3 (0.0f, 0.0f, 24.0f));
		bi::setorigin (G->self, E (G->self)->origin);
		qc::ad_SpawnExplosion (E (G->self)->ad_attack_expflame, E (G->self)->origin, Str (QI (E (G->self)->noise.bits ())));
		if (!(E (E (G->self)->owner)->ad_proj_trdmg > 0.0f))
		{
			return;
		}
		qc::ad_T_RadiusDamage (G->self,
		                       Ent (QI (E (G->self)->owner.bits ())),
		                       E (E (G->self)->owner)->ad_proj_trdmg,
		                       G->world,
		                       qk::ad_DAMAGEALL);
		return;
	}
	game::self ().set (&qfields::think, game::Fn (fnum::ad_Fire_Trail));
	game::self ().set (&qfields::nextthink, G->time + E (G->self)->speed);
}

// ad/ad_ai_hazards.qc:522
void ad_Launch_Trail (Ent self, glm::vec3 ad_org, glm::vec3 ad_dir, float ad_proj_color, Str ad_proj_sfx)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Launch_Trail);
	if (!QI (qc::ad_HazardProjectile_CheckLimit (self, 1.0f)))
	{
		return;
	}
	if (!self->ad_proj_trcont)
	{
		self.set (&qfields::ad_proj_trcont, bi::spawn ());
	}
	if (E (self->ad_proj_trcont)->count > 0.0f)
	{
		return;
	}
	self->ad_proj_trcont.set (&qfields::owner, self);
	self->ad_proj_trcont.set (&qfields::classname, qstr::proj_trail);
	self->ad_proj_trcont.set (&qfields::ad_classtype, qk::ad_CT_CONTROL);
	self->ad_proj_trcont.set (&qfields::ad_classgroup, qk::ad_CG_PROJHAZARD);
	self->ad_proj_trcont.set (&qfields::solid, qk::SOLID_NOT);
	self->ad_proj_trcont.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self->ad_proj_trcont.set (&qfields::origin, self->origin + glm::vec3 (0.0f, 0.0f, 64.0f));
	bi::setorigin (self->ad_proj_trcont, E (self->ad_proj_trcont)->origin);
	bi::setsize (self->ad_proj_trcont, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	self->ad_proj_trcont.set (&qfields::movedir, ad_dir);
	if (self->ad_proj_trqty <= 0.0f)
	{
		self.set (&qfields::ad_proj_trqty, qk::ad_FLAME_TRCOUNT);
	}
	self->ad_proj_trcont.set (&qfields::count, self->ad_proj_trqty);
	if (ad_proj_color <= 0.0f)
	{
		self->ad_proj_trcont.set (&qfields::lip, qk::ad_FLAME_RED);
	}
	else
	{
		self->ad_proj_trcont.set (&qfields::lip, ad_proj_color);
	}
	if (E (self->ad_proj_trcont)->lip == qk::ad_FLAME_BLUE)
	{
		self->ad_proj_trcont.set (&qfields::ad_attack_expflame, qk::ad_EXPLODE_PLASMA_BIG);
	}
	else
	{
		self->ad_proj_trcont.set (&qfields::ad_attack_expflame, qk::ad_EXPLODE_BIG);
	}
	if (QCPP_SEQ (ad_proj_sfx, qstr::empty))
	{
		self->ad_proj_trcont.set (&qfields::noise, game::Str (G->ad_SOUND_REXP3));
	}
	else
	{
		self->ad_proj_trcont.set (&qfields::noise, ad_proj_sfx);
	}
	if (self->ad_proj_trdist <= 0.0f)
	{
		self.set (&qfields::ad_proj_trdist, qk::ad_FLAME_TRDIST);
	}
	if (self->ad_proj_trwobble <= 0.0f)
	{
		self.set (&qfields::ad_proj_trwobble, qk::ad_FLAME_TRWOBBLE);
	}
	if (self->ad_proj_trstep <= 0.0f)
	{
		self.set (&qfields::ad_proj_trstep, qk::ad_FLAME_TRSTEP);
	}
	if (self->ad_proj_trdmg == 0.0f)
	{
		self.set (&qfields::ad_proj_trdmg, qk::ad_FLAME_TREXPLODE);
	}
	if (self->ad_proj_trlife <= 0.0f)
	{
		self.set (&qfields::ad_proj_trlife, qk::ad_FLAME_TRLIFE);
	}
	if (self->ad_proj_trspeed > 0.0399999991f)
	{
		self->ad_proj_trcont.set (&qfields::speed, self->ad_proj_trspeed);
		// else self.ad_proj_trcont.speed = 0.1 - (ad_skill * ad_FLAME_TRSPEED);
	}
	else
	{
		self->ad_proj_trcont.set (&qfields::speed, 0.100000001f - (G->ad_skill * 0.0199999996f));
	}
	if (E (self->ad_proj_trcont)->speed < 0.0399999991f)
	{
		self->ad_proj_trcont.set (&qfields::speed, 0.0399999991f);
	}
	self->ad_proj_trcont.set (&qfields::ad_finaldest, glm::vec3 (0.0f, 0.0f, 0.0f));
	QSETF (self->ad_proj_trcont, fld::ad_finaldest_z, 474358, self->ad_proj_trstep + 8.0f);
	bi::traceline (ad_org, ad_org - E (self->ad_proj_trcont)->ad_finaldest, 1.0f, self);
	self->ad_proj_trcont.set (&qfields::pos1, G->trace_endpos);
	qc::ad_Launch_Flame (self,
	                     E (self->ad_proj_trcont)->pos1,
	                     glm::vec3 (0.0f, 0.0f, 0.0f),
	                     E (self->ad_proj_trcont)->lip,
	                     -1.0f,
	                     -1.0f,
	                     0.0f);
	self->ad_proj_trcont.set (&qfields::think, game::Fn (fnum::ad_Fire_Trail));
	self->ad_proj_trcont.set (&qfields::nextthink, G->time + E (self->ad_proj_trcont)->speed);
}

// ad/ad_ai_hazards.qc:599
void ad_Launch_Hazard (Ent self, glm::vec3 ad_org, glm::vec3 ad_dir, glm::vec3 ad_avel, float ad_proj_type)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Launch_Hazard);
	if (!QI (qc::ad_HazardProjectile_CheckLimit (self, 1.0f)))
	{
		return;
	}
	G->ad_newmis = Ent (bi::spawn ().ofs ());
	G->ad_newmis.set (&qfields::owner, self);
	// obj name, not really used anymore
	G->ad_newmis.set (&qfields::classname, qstr::proj_hazard);
	// Class type number, quick identity
	G->ad_newmis.set (&qfields::ad_classtype, ad_proj_type);
	// Special Hazard Projectile Type
	G->ad_newmis.set (&qfields::ad_classgroup, qk::ad_CG_PROJHAZARD);
	// Bounce like a grenade, classic arc
	G->ad_newmis.set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	// trigger is limited, use bbox until touch
	G->ad_newmis.set (&qfields::solid, qk::SOLID_BBOX);
	// Save for touch function
	G->ad_newmis.set (&qfields::ad_bbmins, glm::vec3 (-4.0f, -4.0f, 0.0f));
	G->ad_newmis.set (&qfields::ad_bbmaxs, glm::vec3 (4.0f, 4.0f, 0.0f));
	G->ad_newmis.set (&qfields::touch, game::Fn (fnum::ad_Touch_HazardProjectile));
	float t0 = G->time + qk::ad_LIFE_HAZARD;
	t0 = t0 + qbi::random ();
	G->ad_newmis.set (&qfields::ad_attack_finished, t0 + qbi::random ());
	G->ad_newmis.set (&qfields::ad_proj_source, self);
	qc::ad_HazardProjectile_AddCounter (G->ad_newmis);
	t0 = (float)((int)self->flags & (int)qk::FL_MONSTER);
	int t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI ((float)((int)E (self->enemy)->flags & (int)qk::FL_MONSTER));
	}
	if (t0 && QF (t1))
	{
		G->ad_newmis.set (&qfields::ad_infightextra, self->ad_infightextra);
	}
	if (ad_proj_type == qk::ad_CT_PROJ_DPRINCE2)
	{
		bi::setmodel (G->ad_newmis, self->ad_attack_proj2);
		G->ad_newmis.set (&qfields::ad_part_qctrail, 1.0f);
		G->ad_newmis.set (&qfields::ad_part_trstyle, self->ad_part_trstyle);
		F (OFS_RETURN) = qbi::rint (qbi::random () * 9.0f);
		G->ad_newmis.set (&qfields::frame, F (OFS_RETURN));
		G->ad_newmis.set (&qfields::ad_part_soundmiss, qstr::dknight_dprince_miss_wav);
	}
	else if (ad_proj_type == qk::ad_CT_PROJ_SWEEPER2)
	{
		bi::setmodel (G->ad_newmis, self->ad_attack_proj2);
		G->ad_newmis.set (&qfields::ad_part_qctrail, 1.0f);
		G->ad_newmis.set (&qfields::ad_part_trstyle, self->ad_part_trstyle);
		F (OFS_RETURN) = qbi::rint (qbi::random () * 9.0f);
		G->ad_newmis.set (&qfields::frame, F (OFS_RETURN));
		G->ad_newmis.set (&qfields::ad_part_soundmiss, qstr::sweeper_hazard_miss_wav);
	}
	G->ad_newmis.set (&qfields::velocity, ad_dir);
	G->ad_newmis.set (&qfields::avelocity, ad_avel);
	bi::vectoangles (E (G->ad_newmis)->velocity);
	QSETV3 (G->ad_newmis, fld::angles, 474481, QV (OFS_RETURN));
	// Save starting origin
	G->ad_newmis.set (&qfields::origin, ad_org);
	G->ad_newmis.set (&qfields::oldorigin, ad_org);
	// Move to start point
	bi::setorigin (G->ad_newmis, E (G->ad_newmis)->origin);
	bi::setsize (G->ad_newmis, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	G->ad_newmis.set (&qfields::ad_part_soundtouch, game::Str (G->ad_GIB_SOUND_ACID));
	qc::ad_Default_ParticleTrail (G->ad_newmis);
	G->ad_newmis.set (&qfields::think, game::Fn (fnum::ad_Custom_ParticleTrail));
	G->ad_newmis.set (&qfields::nextthink, G->time + 0.100000001f);
	if (E (G->ad_newmis)->ad_part_qctrail == 1.0f)
	{
		t0 = G->ad_ext_dppart != 0.0f;
		if (QI (t0))
		{
			t0 = QCPP_SNE (E (G->ad_newmis)->ad_dpp_name, qstr::empty);
		}
		if (G->ad_ext_dppart && t0)
		{
			bi::particleeffectnum (E (G->ad_newmis)->ad_dpp_name);
			G->ad_newmis.set (&qfields::ad_traileffectnum, F (OFS_RETURN));
			G->ad_newmis.set (&qfields::effects, 0.0f);
		}
		G->ad_newmis.set (&qfields::nextthink, G->time + 0.0199999996f);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
