// ad_func.cpp -- the game code of QuakeC's ad/ad_func.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_func.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_func.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int spawnflags = 89;
constexpr int classname = 28;
constexpr int height = 536;
constexpr int origin = 10;
constexpr int targetname = 91;
constexpr int movedir = 96;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_func_bmodelfade_think = 10975;
constexpr int ad_func_bmodelfade_use = 10976;
constexpr int ad_func_bmodelfade_setup = 10977;
constexpr int ad_func_wall_use = 10978;
constexpr int ad_func_wall_on = 10979;
constexpr int ad_func_wall_off = 10980;
constexpr int ad_func_wall_aframe = 10981;
constexpr int ad_func_wall = 10982;
constexpr int ad_func_illusionary_on = 10983;
constexpr int ad_func_illusionary_aframe = 10984;
constexpr int ad_func_illusionary = 10985;
constexpr int ad_func_togglewall_touch = 10986;
constexpr int ad_func_togglewall_use = 10987;
constexpr int ad_func_togglewall_on = 10988;
constexpr int ad_func_togglewall_off = 10989;
constexpr int vr_twall_fx_think = 10990;
constexpr int vr_twall_fx = 10991;
constexpr int ad_func_togglewall = 10992;
constexpr int ad_func_episodegate_touch = 10993;
constexpr int ad_func_episodegate_use = 10994;
constexpr int ad_func_episodegate_aframe = 10995;
constexpr int ad_func_episodegate = 10996;
constexpr int ad_func_bossgate_use = 10997;
constexpr int ad_func_bossgate_aframe = 10998;
constexpr int ad_func_bossgate = 10999;
constexpr int ad_func_laser_touch = 11000;
constexpr int ad_func_laser_think = 11001;
constexpr int ad_func_laser_on = 11002;
constexpr int ad_func_laser_off = 11003;
constexpr int ad_func_laser = 11004;
constexpr int ad_func_pillar_particles = 11005;
constexpr int ad_func_chaos_check = 11006;
constexpr int ad_func_chaos_touch = 11007;
constexpr int ad_func_skill_check = 11008;
constexpr int ad_func_skill_touch = 11009;
constexpr int ad_func_skill_killed = 11010;
constexpr int ad_func_skill_on = 11011;
constexpr int ad_func_skill_finishmove = 11012;
constexpr int ad_func_skill_startmove = 11013;
constexpr int ad_func_skill_disable = 11014;
constexpr int ad_func_skill_off = 11015;
constexpr int ad_func_skill = 11016;
constexpr int ad_func_bob_use = 11017;
constexpr int ad_func_bob_timer = 11018;
constexpr int ad_func_bob_on = 11019;
constexpr int ad_func_bob_off = 11020;
constexpr int ad_func_bob = 11021;
constexpr int ad_misc_bob = 11022;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_entity_state_use = 9790;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ambience_power_off_wav {68379}; // "ambience/power_off.wav"
constexpr game::StrImm ambience_power_on_wav {68378}; // "ambience/power_on.wav"
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm chaos_mode_has_been_enabled_nl {68380}; // "Chaos mode has been enabled!\n"
constexpr game::StrImm doors_drclos4_wav {55537}; // "doors/drclos4.wav"
constexpr game::StrImm doors_stndr1_wav {56704}; // "doors/stndr1.wav"
constexpr game::StrImm easy {68382}; // "EASY"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm evil {68386}; // "EVIL"
constexpr game::StrImm fade_diff_0_1_too_small {68374}; // "............. Fade diff (<0.1) too small!\n"
constexpr game::StrImm hard {68384}; // "HARD"
constexpr game::StrImm has_been_selected {68387}; // " has been selected!"
constexpr game::StrImm misc_laseroff_wav {68376}; // "misc/laseroff.wav"
constexpr game::StrImm misc_laseron_wav {68377}; // "misc/laseron.wav"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm nightmare {68385}; // "NIGHTMARE"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm normal {68383}; // "NORMAL"
constexpr game::StrImm plats_medplat2_wav {56764}; // "plats/medplat2.wav"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm scratch4 {51106}; // "scratch4"
constexpr game::StrImm skill {51107}; // "skill"
constexpr game::StrImm skill_level {68381}; // "Skill level "
constexpr game::StrImm vr_twall_fx {68375}; // "vr_twall_fx"
constexpr game::StrImm weapons_laser_hit_wav {66914}; // "weapons/laser_hit.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_func.qc:43
void ad_func_bmodelfade_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bmodelfade_think);
	self.set (&qfields::ad_waitmin2, G->time - self->ltime);
	self.set (&qfields::ad_waitmin3, (self->waitmin - self->ad_waitmin2) / self->waitmin);
	if (self->lip == qk::ad_FUNC_FADEUP)
	{
		self.set (&qfields::ad_waitmin3, (1.0f - self->ad_waitmin3) + 0.00999999978f);
	}
	if (self->ad_alphadiff < 1.0f)
	{
		if (self->lip == qk::ad_FUNC_FADEDN)
		{
			self.set (&qfields::alpha, self->ad_waitmin3 * self->ad_alphadiff);
		}
		else
		{
			self.set (&qfields::alpha, self->ad_alphastart + (self->ad_waitmin3 * self->ad_alphadiff));
		}
	}
	else
	{
		self.set (&qfields::alpha, self->ad_waitmin3);
	}
	if (self->alpha > qk::ad_FUNC_FADEFULL)
	{
		self.set (&qfields::alpha, qk::ad_FUNC_FADEFULL);
		if (!(self->ad_classtype == qk::ad_CT_FUNCWALL))
		{
			return;
		}
		self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
		self.set (&qfields::solid, qk::SOLID_BSP);
		bi::setmodel (self, self->mdl);
		return;
	}
	// else if (self.alpha < ad_FUNC_FADEZERO) ad_entity_hide(self);
	if (self->alpha < 0.00999999978f)
	{
		qc::ad_entity_hide (self);
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::ad_func_bmodelfade_think));
	// self.nextthink = time + ad_FADEMODEL_TIME;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
}

// ad/ad_func.qc:81
void ad_func_bmodelfade_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bmodelfade_use);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_on);
		return;
	}
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (E (G->self)->wait < 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::wait, -1.0f);
	if (E (G->self)->ad_classtype == qk::ad_CT_FUNCWALL)
	{
		game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
		game::self ().set (&qfields::solid, qk::SOLID_NOT);
		bi::setmodel (G->self, E (G->self)->mdl);
	}
	game::self ().set (&qfields::alpha, E (G->self)->ad_alphastart);
	if (E (G->self)->delay > 0.0f)
	{
		game::self ().set (&qfields::think, game::Fn (fnum::ad_func_bmodelfade_think));
		game::self ().set (&qfields::nextthink, G->time + E (G->self)->delay);
		game::self ().set (&qfields::ltime, E (G->self)->nextthink);
		return;
	}
	game::self ().set (&qfields::ltime, G->time);
	qc::ad_func_bmodelfade_think (game::self ());
}

// ad/ad_func.qc:116
float ad_func_bmodelfade_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bmodelfade_setup);
	if (self->ad_alphastart > 0.0f)
	{
		if (self->waitmin <= 0.0f)
		{
			self.set (&qfields::waitmin, 1.0f);
		}
		if (self->lip >= 0.0f)
		{
			self.set (&qfields::lip, qk::ad_FUNC_FADEUP);
		}
		else
		{
			self.set (&qfields::lip, qk::ad_FUNC_FADEDN);
		}
		if (self->delay <= 0.0f)
		{
			self.set (&qfields::delay, 0.0f);
		}
		self.set (&qfields::wait, 0.0f);
		// if (self.ad_alphastart < ad_FUNC_FADEZERO) self.ad_alphastart = ad_FUNC_FADEZERO;
		if (self->ad_alphastart < 0.00999999978f)
		{
			self.set (&qfields::ad_alphastart, 0.00999999978f);
		}
		if (self->ad_alphastart > qk::ad_FUNC_FADEFULL)
		{
			self.set (&qfields::ad_alphastart, qk::ad_FUNC_FADEFULL);
		}
		self.set (&qfields::alpha, self->ad_alphastart);
		if (self->lip == qk::ad_FUNC_FADEUP)
		{
			self.set (&qfields::ad_alphadiff, 1.0f - self->ad_alphastart);
		}
		else
		{
			self.set (&qfields::ad_alphadiff, self->ad_alphastart);
		}
		if (self->ad_alphadiff < 0.100000001f)
		{
			bi::dprint (qstr::fade_diff_0_1_too_small);
			self.set (&qfields::ad_alphastart, 0.0f);
			return 0.0f;
		}
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_func.qc:177
void ad_func_wall_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_wall_use);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_on);
		return;
	}
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::frame, 1.0f - E (G->self)->frame);
}

// ad/ad_func.qc:190
void ad_func_wall_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_wall_on);
	QSETF (self, fld::spawnflags, 518433, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF));
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	if (self->ad_alphastart > 0.0f && self->ad_alphastart < 1.0f)
	{
		self.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self.set (&qfields::solid, qk::SOLID_NOT);
	}
	else
	{
		self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
		self.set (&qfields::solid, qk::SOLID_BSP);
	}
	bi::setmodel (self, self->mdl);
	qc::ad_switch_shadow_on (self);
}

// ad/ad_func.qc:219
void ad_func_wall_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_wall_off);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, qstr::empty);
	qc::ad_switch_shadow_off (self);
}

// ad/ad_func.qc:229
void ad_func_wall_aframe ()
{
	const FnFrame frame (fnum::ad_func_wall_aframe);
}

// ad/ad_func.qc:233
void ad_func_wall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_wall);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_FUNCWALL);
	game::self ().set (&qfields::ad_bsporigin, 1.0f);
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::mdl, E (G->self)->model);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_FUNC_AFRAME) != 0.0f)
	{
		game::self ().set (&qfields::frame, 1.0f);
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_FUNC_MODCHECK) != 0.0f)
	{
		bi::remove (G->self);
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_SPNSTATIC) != 0.0f)
	{
		game::self ().set (&qfields::movetype, qk::MOVETYPE_PUSH);
		game::self ().set (&qfields::solid, qk::SOLID_BSP);
		bi::setmodel (G->self, E (G->self)->mdl);
		bi::makestatic (G->self);
		return;
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_wall_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_wall_off));
	if (qc::ad_func_bmodelfade_setup (game::self ()) != 0.0f)
	{
		game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_func_bmodelfade_use));
	}
	else
	{
		game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_func_wall_use));
	}
	game::self ().set (&qfields::ad_estate_aframe, game::Fn (fnum::ad_func_wall_aframe));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	QCALLD (E (G->self)->ad_estate_on);
}

// ad/ad_func.qc:287
void ad_func_illusionary_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_illusionary_on);
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF));
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, self->mdl);
	qc::ad_switch_shadow_on (self);
}

// ad/ad_func.qc:305
void ad_func_illusionary_aframe ()
{
	const FnFrame frame (fnum::ad_func_illusionary_aframe);
}

// ad/ad_func.qc:309
void ad_func_illusionary ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_illusionary);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_FUNCILLUSIONARY);
	game::self ().set (&qfields::ad_bsporigin, 1.0f);
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::mdl, E (G->self)->model);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_FUNC_AFRAME) != 0.0f)
	{
		game::self ().set (&qfields::frame, 1.0f);
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_SPNSTATIC) != 0.0f)
	{
		game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
		game::self ().set (&qfields::solid, qk::SOLID_NOT);
		bi::setmodel (G->self, E (G->self)->mdl);
		bi::makestatic (G->self);
		return;
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_illusionary_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_wall_off));
	game::self ().set (&qfields::ad_estate_aframe, game::Fn (fnum::ad_func_illusionary_aframe));
	if (qc::ad_func_bmodelfade_setup (game::self ()) != 0.0f)
	{
		game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_func_bmodelfade_use));
	}
	else
	{
		game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_func_wall_use));
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	QCALLD (E (G->self)->ad_estate_on);
}

// ad/ad_func.qc:365
void ad_func_togglewall_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_togglewall_touch);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	if (E (G->other)->takedamage == qk::DAMAGE_NO)
	{
		return;
	}
	if ((float)((int)E (G->other)->flags & (int)qk::FL_MONSTER) && (E (G->self)->dmg > 0.0f))
	{
		G->vr_twall_monhits = G->vr_twall_monhits + 1.0f;
	}
	game::self ().set (&qfields::ad_attack_finished, G->time + E (G->self)->wait);
	qc::sound (G->other, qk::CHAN_ITEM, game::Str (QI (E (G->self)->noise2.bits ())), E (G->self)->volume, qk::ATTN_NORM);
	if (E (G->self)->dmg > 0.0f)
	{
		qc::ad_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, qk::ad_DAMARMOR);
	}
}

// ad/ad_func.qc:380
void ad_func_togglewall_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_togglewall_use);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_DISABLE) != 0.0f)
	{
		return;
	}
	if (E (G->self)->ad_estate == qk::ad_ESTATE_ON)
	{
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	QCALLD (E (G->self)->ad_estate_on);
}

// ad/ad_func.qc:390
void ad_func_togglewall_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_togglewall_on);
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::solid, qk::SOLID_BSP);
	bi::setmodel (self, self->mdl);
	self.set (&qfields::model, G->ad_string_null);
	qc::sound (self, qk::CHAN_VOICE, self->noise1, self->volume, qk::ATTN_NORM);
}

// ad/ad_func.qc:405
void ad_func_togglewall_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_togglewall_off);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, qstr::empty);
	qc::sound (self, qk::CHAN_VOICE, self->noise, self->volume, qk::ATTN_NORM);
}

// ad/ad_func.qc:423
void vr_twall_fx_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_twall_fx_think);
	float ternary, ternary_77513, ternary_77514;
	int w = self->owner.ofs ();
	if (QCPP_ENOT (w) || E (w)->ad_classtype != qk::ad_CT_FUNCTOGWALL)
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	if (E (w)->ad_estate != qk::ad_ESTATE_ON)
	{
		return;
	}
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && QF (e) && (!n))
	{
		n = qbi::vlen (E (e)->origin - self->origin) < 1500.0f;
		e = bi::find (Ent (e), fld::classname, qstr::player).ofs ();
	}
	// (no player near: no sparks sent)
	if (!QI (n))
	{
		return;
	}
	glm::vec3 pos = glm::vec3 (0.0f, 0.0f, 0.0f);
	glm::vec3 lo = self->pos1;
	glm::vec3 hi = self->pos2;
	float axis = self->cnt;
	n = 0.0f;
	while (frame.turn () && (n < self->count))
	{
		if (axis == 0.0f)
		{
			ternary = (lo.x + hi.x) * 0.5f;
		}
		else
		{
			ternary = lo.x + (qbi::random () * (hi.x - lo.x));
		}
		pos.x = ternary;
		if (axis == 1.0f)
		{
			ternary_77513 = (lo.y + hi.y) * 0.5f;
		}
		else
		{
			ternary_77513 = lo.y + (qbi::random () * (hi.y - lo.y));
		}
		pos.y = ternary_77513;
		if (axis == 2.0f)
		{
			ternary_77514 = (lo.z + hi.z) * 0.5f;
		}
		else
		{
			ternary_77514 = lo.z + (qbi::random () * (hi.z - lo.z));
		}
		pos.z = ternary_77514;
		bi::particle (pos, glm::vec3 (0.0f, 0.0f, 0.0f), self->color, 1.0f);
		n = n + 1.0f;
	}
	G->vr_twall_sparks = G->vr_twall_sparks + self->count;
}

// ad/ad_func.qc:450
void vr_twall_fx (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_twall_fx);
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::classname, qstr::vr_twall_fx);
	Ent (e).set (&qfields::owner, w);
	// (its brush: absmin and absmax are a unit out)
	Ent (e).set (&qfields::pos1, E (w)->absmin + glm::vec3 (1.0f, 1.0f, 1.0f));
	Ent (e).set (&qfields::pos2, E (w)->absmax - glm::vec3 (1.0f, 1.0f, 1.0f));
	glm::vec3 sz = E (e)->pos2 - E (e)->pos1;
	// (its thin axis)
	Ent (e).set (&qfields::cnt, 2.0f);
	if ((sz.x <= sz.y) && (sz.x <= sz.z))
	{
		Ent (e).set (&qfields::cnt, 0.0f);
	}
	else if (sz.y <= sz.z)
	{
		Ent (e).set (&qfields::cnt, 1.0f);
	}
	Ent (e).set (&qfields::color, E (w)->color > 0.0f ? E (w)->color : 47.0f);
	Ent (e).set (&qfields::count, E (w)->style > 0.0f ? qbi::min_ (E (w)->style, 64.0f) : 24.0f);
	// (checkclient's eye)
	bi::setorigin (Ent (e), (E (e)->pos1 + E (e)->pos2) * 0.5f);
	Ent (e).set (&qfields::think, game::Fn (fnum::vr_twall_fx_think));
	Ent (e).set (&qfields::nextthink, (G->time + 0.100000001f) + (qbi::random () * 0.100000001f));
}

// ad/ad_func.qc:471
void ad_func_togglewall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_togglewall);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, qstr::misc_laseroff_wav);
	}
	if (QCPP_SEQ (E (G->self)->noise1, qstr::empty))
	{
		game::self ().set (&qfields::noise1, qstr::misc_laseron_wav);
	}
	if (QCPP_SEQ (E (G->self)->noise2, qstr::empty))
	{
		game::self ().set (&qfields::noise2, qstr::weapons_laser_hit_wav);
	}
	bi::precache_sound (E (G->self)->noise);
	bi::precache_sound (E (G->self)->noise1);
	bi::precache_sound (E (G->self)->noise2);
	qc::ad_trigger_bmodel_volume (game::self (), 1.0f);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_FUNCTOGWALL);
	game::self ().set (&qfields::ad_bsporigin, 1.0f);
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::mdl, E (G->self)->model);
	if (E (G->self)->wait <= 0.0f)
	{
		game::self ().set (&qfields::wait, 0.5f);
	}
	if (E (G->self)->dmg <= 0.0f)
	{
		game::self ().set (&qfields::dmg, 0.0f);
	}
	// Wall always transparent
	if (!QI (E (G->self)->alpha))
	{
		game::self ().set (&qfields::alpha, 0.5f);
	}
	// Used for think function
	game::self ().set (&qfields::height, E (G->self)->alpha);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_PUSH);
	game::self ().set (&qfields::solid, qk::SOLID_BSP);
	bi::setmodel (G->self, E (G->self)->mdl);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_FUNC_TWALLOFF) != 0.0f)
	{
		game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)qk::ad_ENT_STARTOFF));
	}
	if (qc::ad_check_nightmare (game::self ()) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (game::self ()) == 1.0f)
	{
		return;
	}
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_func_togglewall_touch));
	// QVR: monsters keep off a hurting one (the engine's SV_movestep; defs.qc)
	game::self ().set (&qfields::vr_monster_avoid, E (G->self)->dmg > 0.0f);
	// QVR: Quoth's visible field (above)
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_FUNC_TWALLFX) != 0.0f)
	{
		qc::vr_twall_fx (G->self);
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_togglewall_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_togglewall_off));
	game::self ().set (&qfields::ad_estate_use, game::Fn (fnum::ad_func_togglewall_use));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	QCALLD (E (G->self)->ad_estate_on);
}

// ad/ad_func.qc:541
void ad_func_episodegate_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_episodegate_touch);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (QI (QCPP_SNE (self->message, qstr::empty)))
	{
		qc::ad_centerprint (G->other, self->message);
		qc::sound (G->other, qk::CHAN_AUTO, self->noise, 1.0f, qk::ATTN_NORM);
		self.set (&qfields::ad_attack_finished, G->time + 2.0f);
	}
}

// ad/ad_func.qc:559
void ad_func_episodegate_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_episodegate_use);
	float t90 = qc::ad_query_configflag (E (G->self)->ad_customkey);
	if (t90 == E (G->self)->ad_customkey)
	{
		QCALLD (E (G->self)->ad_estate_on);
		game::self ().set (&qfields::touch, game::Fn (fnum::ad_func_episodegate_touch));
		return;
	}
	QCALLD (E (G->self)->ad_estate_off);
}

// ad/ad_func.qc:571
void ad_func_episodegate_aframe ()
{
	const FnFrame frame (fnum::ad_func_episodegate_aframe);
}

// ad/ad_func.qc:575
void ad_func_episodegate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_episodegate);
	const Ent self = game::self ();
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_FUNCEPISODEGATE);
	self.set (&qfields::ad_bsporigin, 1.0f);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::mdl, self->model);
	if (QCPP_SEQ (self->noise, qstr::empty))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_TALK));
	}
	bi::precache_sound (self->noise);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	self.set (&qfields::ad_customkey, (float)((int)self->spawnflags & (int)qk::ad_SVR_RUNE_ALL));
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_wall_on));
	self.set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_wall_off));
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_func_episodegate_use));
	self.set (&qfields::ad_estate_aframe, game::Fn (fnum::ad_func_episodegate_aframe));
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (self->ad_estate_off);
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::ad_func_episodegate_use));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_func.qc:625
void ad_func_bossgate_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bossgate_use);
	if (qc::ad_query_configflag (qk::ad_SVR_RUNE_ALL) == qk::ad_SVR_RUNE_ALL)
	{
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	QCALLD (E (G->self)->ad_estate_on);
}

// ad/ad_func.qc:632
void ad_func_bossgate_aframe ()
{
	const FnFrame frame (fnum::ad_func_bossgate_aframe);
}

// ad/ad_func.qc:636
void ad_func_bossgate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bossgate);
	const Ent self = game::self ();
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::ad_classtype, qk::ad_CT_FUNCBOSSGATE);
	self.set (&qfields::ad_bsporigin, 1.0f);
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::mdl, self->model);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	self.set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_wall_on));
	self.set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_wall_off));
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_func_bossgate_use));
	self.set (&qfields::ad_estate_aframe, game::Fn (fnum::ad_func_bossgate_aframe));
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (self->ad_estate_off);
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::ad_func_bossgate_use));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_func.qc:707
void ad_func_laser_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_laser_touch);
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_FUNC_LASERNODMG) != 0.0f)
	{
		return;
	}
	if (E (G->other)->takedamage == qk::DAMAGE_NO)
	{
		return;
	}
	if (E (G->self)->ad_attack_finished < G->time)
	{
		qc::ad_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, qk::ad_DAMARMOR);
		game::self ().set (&qfields::ad_attack_finished, G->time + 0.100000001f);
	}
}

// ad/ad_func.qc:719
void ad_func_laser_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_laser_think);
	if (self->ad_estate == qk::ad_ESTATE_BLOCK)
	{
		return;
	}
	self.set (&qfields::alpha, (self->height * 0.800000012f) + (self->alpha * (qbi::random () * 0.400000006f)));
	if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_LASERSOLID) != 0.0f)
	{
		self.set (&qfields::nextthink, self->ltime + 0.0500000007f);
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
}

// ad/ad_func.qc:730
void ad_func_laser_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_laser_on);
	float t0 = self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF);
	float t1 = QF (QCPP_ADDRESS (self, fld::spawnflags, 519209));
	QCPP_STOREP (QI (t1), QI (t0));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	if (self->waitmin == 1.0f)
	{
		t0 = self->ad_sound_emitter.bits ();
		if (QI (t0))
		{
			t1 = QCPP_SNE (self->noise1, qstr::empty);
		}
		if (t0 && t1)
		{
			qc::sound (self->ad_sound_emitter, qk::CHAN_VOICE, self->noise1, self->volume, qk::ATTN_NORM);
		}
		t0 = (float)((int)E (G->ad_activator)->flags & (int)qk::FL_CLIENT);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = QCPP_SNE (self->message, qstr::empty);
		}
		if (t0 && t1)
		{
			qc::ad_centerprint (G->ad_activator, self->message);
		}
		if (self->wait == 1.0f)
		{
			self.set (&qfields::message, qstr::empty);
		}
	}
	else
	{
		self.set (&qfields::waitmin, 1.0f);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_LASERSOLID) != 0.0f)
	{
		self.set (&qfields::solid, qk::SOLID_BSP);
		self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
		self.set (&qfields::ltime, G->time);
	}
	else
	{
		self.set (&qfields::solid, qk::SOLID_TRIGGER);
		self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	}
	bi::setmodel (self, self->mdl);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if (self->ad_part_emitter)
	{
		qc::ad_misc_particle_on (self->ad_part_emitter);
	}
	self.set (&qfields::touch, game::Fn (fnum::ad_func_laser_touch));
	self.set (&qfields::think, game::Fn (fnum::ad_func_laser_think));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_func.qc:779
void ad_func_laser_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_laser_off);
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	if (self->waitmin == 1.0f)
	{
		int t0 = self->ad_sound_emitter.ofs ();
		if (t0)
		{
			t1 = QI (QCPP_SNE (self->noise2, qstr::empty));
		}
		if (QF (t0) && QF (t1))
		{
			qc::sound (self->ad_sound_emitter, qk::CHAN_VOICE, self->noise2, self->volume, qk::ATTN_NORM);
		}
		t0 = QI ((float)((int)E (G->ad_activator)->flags & (int)qk::FL_CLIENT));
		t1 = QI (QF (t0) != 0.0f);
		if (t1)
		{
			t1 = QI (QCPP_SNE (self->ad_message2, qstr::empty));
		}
		if (QF (t0) && QF (t1))
		{
			qc::ad_centerprint (G->ad_activator, self->ad_message2);
		}
		if (self->wait == 1.0f)
		{
			self.set (&qfields::ad_message2, qstr::empty);
		}
	}
	else
	{
		self.set (&qfields::waitmin, 1.0f);
	}
	if (self->ad_part_emitter)
	{
		qc::ad_misc_particle_off (self, self->ad_part_emitter);
	}
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, qstr::empty);
}

// ad/ad_func.qc:804
void ad_func_laser ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_laser);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	// Classtype
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_FUNCLASER);
	// Save for later (on function)
	game::self ().set (&qfields::mdl, E (G->self)->model);
	if (E (G->self)->ad_spr_frame > 0.0f && qc::ad_CheckZeroVector (E (G->self)->angles))
	{
		game::self ().set (&qfields::angles, glm::vec3 (0.0f, -2.0f, 0.0f));
	}
	// Add to work and initialize
	qc::ad_InitTrigger (game::self ());
	// Lasers always transparent
	if (!QI (E (G->self)->alpha))
	{
		game::self ().set (&qfields::alpha, 0.5f);
	}
	// Used for think function
	QSETF (G->self, fld::height, 519357, E (G->self)->alpha);
	// Default tickle
	if (!QI (E (G->self)->dmg))
	{
		game::self ().set (&qfields::dmg, 1.0f);
	}
	// Display message once?
	if (E (G->self)->wait < 0.0f)
	{
		game::self ().set (&qfields::wait, 1.0f);
	}
	else
	{
		game::self ().set (&qfields::wait, 0.0f);
		// Spawning no message check
	}
	game::self ().set (&qfields::waitmin, 0.0f);
	qc::ad_trigger_bmodel_volume (game::self (), 1.0f);
	if ((E (G->self)->sounds > 0.0f) && (E (G->self)->sounds < 3.0f))
	{
		if (E (G->self)->sounds == 1.0f)
		{
			game::self ().set (&qfields::noise1, qstr::misc_laseron_wav);
			game::self ().set (&qfields::noise2, qstr::misc_laseroff_wav);
		}
		else if (E (G->self)->sounds == 2.0f)
		{
			game::self ().set (&qfields::noise1, qstr::ambience_power_on_wav);
			game::self ().set (&qfields::noise2, qstr::ambience_power_off_wav);
		}
		bi::precache_sound (E (G->self)->noise1);
		bi::precache_sound (E (G->self)->noise2);
		game::self ().set (&qfields::ad_sound_emitter, bi::spawn ());
		float t0 = E (G->self)->ad_sound_emitter.bits ();
		QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
		QSETV3 (QI (t0), fld::origin, 519407, QV (OFS_RETURN));
		bi::setorigin (E (G->self)->ad_sound_emitter, E (E (G->self)->ad_sound_emitter)->origin);
		Ent (E (G->self)->ad_sound_emitter).set (&qfields::ad_classtype, qk::ad_CT_SOUNDEMITTER);
	}
	if (E (G->self)->ad_spr_frame > 0.0f)
	{
		game::self ().set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_FFIELD);
		game::self ().set (&qfields::ad_part_vol, E (G->self)->size * 0.5f);
		game::self ().set (&qfields::ad_part_vel, E (G->self)->movedir * 4.0f);
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
		{
			game::self ().set (&qfields::lip, qk::ad_PARTICLE_START_OFF);
		}
		else
		{
			game::self ().set (&qfields::lip, qk::ad_PARTICLE_START_ON);
		}
		int t90 = qc::ad_spawn_pemitter (G->self, G->self, E (G->self)->ad_part_active, E (G->self)->lip).ofs ();
		game::self ().set (&qfields::ad_part_emitter, Ent (t90));
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_laser_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_laser_off));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		qc::ad_entity_state_off ();
		return;
	}
	qc::ad_entity_state_on ();
}

// ad/ad_func.qc:897
void ad_func_pillar_particles (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pillar_particles);
	if (QI (QCPP_SNE (self->target, qstr::empty)))
	{
		self.set (&qfields::enemy, bi::find (G->world, fld::targetname, self->target));
		while (frame.turn () && self->enemy)
		{
			if (E (self->enemy)->ad_classtype == qk::ad_CT_PARTICLEEMIT)
			{
				if (self->frame == 0.0f)
				{
					qc::ad_misc_particle_on (self->enemy);
				}
				else
				{
					qc::ad_misc_particle_off (self, self->enemy);
				}
			}
			self.set (&qfields::enemy, bi::find (self->enemy, fld::targetname, self->target));
		}
	}
}

// ad/ad_func.qc:917
void ad_func_chaos_check (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_chaos_check);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if (!QI ((float)((int)self->spawnflags & (int)qk::ad_FUNC_SKILLCHAOSMODE)))
	{
		return;
	}
	self.set (&qfields::ad_randomized, qc::ad_read_randflags ());
	if (self->lefty != self->ad_randomized)
	{
		self.set (&qfields::lefty, self->ad_randomized);
		// +0 frame (on)
		if (self->style == self->ad_randomized)
		{
			self.set (&qfields::frame, 0.0f);
			// A frame (off)
		}
		else
		{
			self.set (&qfields::frame, 1.0f);
		}
		qc::ad_func_pillar_particles (self);
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::ad_func_chaos_check));
}

// ad/ad_func.qc:942
void ad_func_chaos_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_chaos_touch);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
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
	if (!QI ((float)((int)self->spawnflags & (int)qk::ad_FUNC_SKILLCHAOSMODE)))
	{
		return;
	}
	if (self->ad_pausetime > G->time)
	{
		return;
	}
	self.set (&qfields::ad_pausetime, G->time + self->waitmin);
	self.set (&qfields::ad_randomized, qc::ad_read_randflags ());
	if (self->ad_randomized == self->style)
	{
		qc::ad_disable_randflags ();
	}
	else
	{
		qc::ad_set_randflags (self->style);
		if (QI (QCPP_SNE (self->ad_message2, qstr::empty)))
		{
			qc::ad_centerprint (G->other, self->ad_message2);
		}
		else
		{
			qc::ad_centerprint (G->other, qstr::chaos_mode_has_been_enabled_nl);
		}
		qc::stuffcmd (G->other, qstr::bf_nl);
	}
	qc::ad_func_chaos_check (self);
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		qc::ad_trigger_strs (self->ad_target2, G->other);
	}
	qc::sound (G->self, qk::CHAN_VOICE, self->noise3, self->volume, qk::ATTN_NORM);
}

// ad/ad_func.qc:980
void ad_func_skill_check (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_skill_check);
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_SKILLCHAOSMODE) != 0.0f)
	{
		return;
	}
	if (self->lefty != G->ad_skill)
	{
		self.set (&qfields::lefty, G->ad_skill);
		// +0 frame (on)
		if (self->style == G->ad_skill)
		{
			self.set (&qfields::frame, 0.0f);
			// A frame (off)         // Blank texture (off)
		}
		else
		{
			self.set (&qfields::frame, 1.0f);
		}
		qc::ad_func_pillar_particles (self);
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::ad_func_skill_check));
}

// ad/ad_func.qc:1002
void ad_func_skill_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_skill_touch);
	const Ent self = game::self ();
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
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
	if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_SKILLCHAOSMODE) != 0.0f)
	{
		return;
	}
	if (G->ad_skill != self->style)
	{
		if (QI (QCPP_SNE (self->ad_message2, qstr::empty)))
		{
			qc::sprint (G->other, self->ad_message2);
		}
		else
		{
			qc::sprint (G->other, qstr::skill_level);
			if (self->style == qk::ad_SKILL_EASY)
			{
				qc::sprint (G->other, qstr::easy);
			}
			else if (self->style == qk::ad_SKILL_NORMAL)
			{
				qc::sprint (G->other, qstr::normal);
			}
			else if (self->style == qk::ad_SKILL_HARD)
			{
				qc::sprint (G->other, qstr::hard);
			}
			else if (self->style == qk::ad_SKILL_NIGHTMARE)
			{
				qc::sprint (G->other, qstr::nightmare);
			}
			else
			{
				qc::sprint (G->other, qstr::evil);
			}
			qc::sprint (G->other, qstr::has_been_selected);
		}
		qc::sprint (G->other, qstr::nl);
		qc::stuffcmd (G->other, qstr::bf_nl);
		qc::VR_AD_SetSkill (self->style);
		G->ad_skill = self->style;
		if (G->ad_skill == qk::ad_SKILL_EVIL)
		{
			bi::cvar_set (qstr::scratch4, qstr::n1);
		}
		else
		{
			bi::cvar_set (qstr::scratch4, qstr::n0);
		}
		qc::ad_func_skill_check (self);
		if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
		{
			qc::ad_trigger_strs (self->ad_target2, G->other);
		}
	}
	if (self->ad_pausetime < G->time)
	{
		qc::sound (G->self, qk::CHAN_VOICE, self->noise3, self->volume, qk::ATTN_NORM);
		// No constant sound
		self.set (&qfields::ad_pausetime, G->time + 1.0f);
	}
}

// ad/ad_func.qc:1048
void ad_func_skill_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_skill_killed);
	// The attacker
	G->other = G->ad_damage_attacker;
	// Reset health to original value
	game::self ().set (&qfields::health, E (G->self)->max_health);
	QCALLD (E (G->self)->ad_touch2);
}

// ad/ad_func.qc:1057
void ad_func_skill_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_skill_on);
	const Ent self = game::self ();
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF));
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_FUNC_SKILLSTARTDIS));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setmodel (G->self, self->mdl);
	QCALLD (self->ad_th_wakeup);
}

// ad/ad_func.qc:1072
void ad_func_skill_finishmove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_skill_finishmove);
	qc::sound (G->self, qk::CHAN_VOICE, game::Str (QI (E (G->self)->noise1.bits ())), E (G->self)->volume, qk::ATTN_NORM);
	game::self ().set (&qfields::ltime, G->time);
	QCALLD (E (G->self)->ad_estate_on);
}

// ad/ad_func.qc:1083
void ad_func_skill_startmove (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_skill_startmove);
	self.set (&qfields::ad_estate_use, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF));
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_FUNC_SKILLSTARTDIS));
	qc::sound (self, qk::CHAN_VOICE, self->noise2, self->volume, qk::ATTN_NORM);
	qc::ad_SUB_CalcMove (self, self->pos2, self->speed, game::Fn (fnum::ad_func_skill_finishmove));
}

// ad/ad_func.qc:1096
void ad_func_skill_disable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_skill_disable);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_DISABLE);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setmodel (self, self->mdl);
	self.set (&qfields::frame, 1.0f);
	qc::ad_func_pillar_particles (self);
}

// ad/ad_func.qc:1109
void ad_func_skill_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_skill_off);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, qstr::empty);
	self.set (&qfields::frame, 1.0f);
	qc::ad_func_pillar_particles (self);
}

// ad/ad_func.qc:1122
void ad_func_skill (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_skill);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (self) != 0.0f)
	{
		return;
	}
	if (QCPP_SEQ (self->noise1, qstr::empty))
	{
		self.set (&qfields::noise1, qstr::doors_drclos4_wav);
	}
	if (QCPP_SEQ (self->noise2, qstr::empty))
	{
		self.set (&qfields::noise2, qstr::doors_stndr1_wav);
	}
	if (QCPP_SEQ (self->noise3, qstr::empty))
	{
		self.set (&qfields::noise3, qstr::plats_medplat2_wav);
	}
	// stop sound (big clunk sound)
	bi::precache_sound (self->noise1);
	// moving sound (door moving)
	bi::precache_sound (self->noise2);
	// Touch sound
	bi::precache_sound (self->noise3);
	qc::ad_trigger_bmodel_volume (self, 1.0f);
	// Bmodel (0,0,0 origin)
	self.set (&qfields::ad_bsporigin, 1.0f);
	self.set (&qfields::mdl, self->model);
	qc::ad_SetMovedir (self);
	// Default movement speed
	if (self->speed <= 0.0f)
	{
		self.set (&qfields::speed, 100.0f);
	}
	// End movement distance
	if (self->lip <= 0.0f)
	{
		self.set (&qfields::lip, 8.0f);
	}
	// Touch timeout for chaos
	if (self->waitmin <= 0.0f)
	{
		self.set (&qfields::waitmin, 1.0f);
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_SKILLCHAOSMODE) != 0.0f)
	{
		self.set (&qfields::ad_classtype, qk::ad_CT_FUNCCHAOS);
		self.set (&qfields::ad_touch2, game::Fn (fnum::ad_func_chaos_touch));
		self.set (&qfields::ad_th_wakeup, game::Fn (fnum::ad_func_chaos_check));
		if (self->style <= 0.0f)
		{
			self.set (&qfields::style, 0.0f);
		}
		self.set (&qfields::lefty, qc::ad_check_randflags ());
		// +A (off)
		if (self->lefty == 0.0f)
		{
			self.set (&qfields::frame, 1.0f);
			// +0 (on)
		}
		else
		{
			self.set (&qfields::frame, 0.0f);
			// Type
		}
	}
	else
	{
		self.set (&qfields::ad_classtype, qk::ad_CT_FUNCSKILL);
		self.set (&qfields::ad_touch2, game::Fn (fnum::ad_func_skill_touch));
		self.set (&qfields::ad_th_wakeup, game::Fn (fnum::ad_func_skill_check));
		if (self->style < qk::ad_SKILL_EASY)
		{
			self.set (&qfields::style, 0.0f);
		}
		// Read current setting
		self.set (&qfields::lefty, bi::cvar (qstr::skill));
		// +A (off)
		if (self->style != self->lefty)
		{
			self.set (&qfields::frame, 1.0f);
			// +0 (on)
		}
		else
		{
			self.set (&qfields::frame, 0.0f);
		}
	}
	self.set (&qfields::lefty, -1.0f);
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setmodel (self, self->mdl);
	bi::setorigin (self, self->origin);
	bi::setsize (self, self->mins, self->maxs);
	self.set (&qfields::pos1, self->origin);
	self.set (&qfields::pos2, self->pos1 + (self->movedir * (qbi::fabs (qdot (self->movedir, self->size)) - self->lip)));
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_SKILLSTARTOPEN) != 0.0f)
	{
		bi::setorigin (self, self->pos2);
		self.set (&qfields::pos2, self->pos1);
		self.set (&qfields::pos1, self->origin);
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_FUNC_SKILLSTARTDIS));
		self.set (&qfields::use, game::Fn (fnum::ad_func_skill_startmove));
	}
	else
	{
		self.set (&qfields::use, game::Fn (fnum::ad_func_skill_on));
	}
	self.set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_skill_on));
	self.set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_skill_off));
	self.set (&qfields::ad_estate_disable, game::Fn (fnum::ad_func_skill_disable));
	if (self->wait < 0.0f)
	{
		self.set (&qfields::max_health, 0.0f);
		self.set (&qfields::health, 0.0f);
		self.set (&qfields::ad_th_die, game::Fn (fnum::ad_SUB_Null));
		self.set (&qfields::takedamage, qk::DAMAGE_NO);
		self.set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	}
	else if (self->health != 0.0f)
	{
		self.set (&qfields::max_health, 1.0f);
		self.set (&qfields::health, 1.0f);
		self.set (&qfields::ad_th_die, game::Fn (fnum::ad_func_skill_killed));
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		self.set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	}
	else
	{
		self.set (&qfields::max_health, 0.0f);
		self.set (&qfields::health, 0.0f);
		self.set (&qfields::ad_th_die, game::Fn (fnum::ad_SUB_Null));
		self.set (&qfields::takedamage, qk::DAMAGE_NO);
		self.set (&qfields::touch, self->ad_touch2);
	}
	self.set (&qfields::nextthink, (G->time + 0.100000001f) + (qbi::random () * 0.200000003f));
	if ((float)((int)self->spawnflags & (int)qk::ad_FUNC_SKILLSTARTDIS) != 0.0f)
	{
		self.set (&qfields::think, self->ad_estate_disable);
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		self.set (&qfields::think, self->ad_estate_off);
		return;
	}
	self.set (&qfields::think, self->ad_estate_on);
}

// ad/ad_func.qc:1255
void ad_func_bob_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bob_use);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_on);
		return;
	}
	if ((float)((int)E (G->self)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		game::self ().set (&qfields::ad_estate, qk::ad_ESTATE_ON);
		return;
	}
	game::self ().set (&qfields::ad_estate, qk::ad_ESTATE_DISABLE);
}

// ad/ad_func.qc:1267
void ad_func_bob_timer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bob_timer);
	self.set (&qfields::think, game::Fn (fnum::ad_func_bob_timer));
	if (self->ad_bsporigin != 0.0f)
	{
		self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	}
	else
	{
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_OFF) != 0.0f)
	{
		return;
	}
	if (self->ad_attack_timer < G->time)
	{
		if ((float)((int)self->ad_estate & (int)qk::ad_ESTATE_DISABLE) != 0.0f)
		{
			self.set (&qfields::ad_attack_timer, qk::ad_LARGE_TIMER);
			self.set (&qfields::lefty, -1.0f);
		}
		else
		{
			self.set (&qfields::ad_attack_timer, G->time + self->count);
			self.set (&qfields::distance, G->time + (self->count * 0.5f));
			self.set (&qfields::lefty, 1.0f - self->lefty);
			if (self->lefty < 1.0f)
			{
				self.set (&qfields::t_length, self->height);
			}
			else
			{
				self.set (&qfields::t_length, 0.0f - self->height);
			}
		}
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::flags, 0.0f);
	}
	if (self->lefty != -1.0f)
	{
		if (self->distance < G->time)
		{
			self.set (&qfields::velocity, self->velocity * self->ad_waitmin2);
			return;
		}
		self.set (&qfields::t_length, self->t_length * self->waitmin);
		self.set (&qfields::velocity, self->velocity + (self->movedir * self->t_length));
	}
}

// ad/ad_func.qc:1313
void ad_func_bob_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bob_on);
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	if (self->ad_bsporigin != 0.0f)
	{
		if ((float)((int)self->spawnflags & (int)qk::ad_BOB_NONSOLID) != 0.0f)
		{
			self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
			self.set (&qfields::solid, qk::SOLID_NOT);
		}
		else
		{
			self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
			self.set (&qfields::solid, qk::SOLID_BSP);
		}
	}
	else
	{
		self.set (&qfields::movetype, qk::MOVETYPE_FLY);
		if ((float)((int)self->spawnflags & (int)qk::ad_BOB_COLLISION) != 0.0f)
		{
			self.set (&qfields::solid, qk::SOLID_BBOX);
		}
		else
		{
			self.set (&qfields::solid, qk::SOLID_NOT);
			// Reset any onground flags
		}
		self.set (&qfields::flags, 0.0f);
	}
	bi::setmodel (self, self->mdl);
	bi::setsize (self, self->mins, self->maxs);
	if (qc::ad_check_nightmare (self) == 1.0f)
	{
		return;
	}
	if (qc::ad_check_coop (self) == 1.0f)
	{
		return;
	}
}

// ad/ad_func.qc:1347
void ad_func_bob_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bob_off);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (self, qstr::empty);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// ad/ad_func.qc:1357
void ad_func_bob ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bob);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_FUNCBOB);
	if (QCPP_SEQ (E (G->self)->mdl, qstr::empty))
	{
		game::self ().set (&qfields::ad_bsporigin, 1.0f);
		game::self ().set (&qfields::mdl, E (G->self)->model);
	}
	else
	{
		game::self ().set (&qfields::ad_bsporigin, 0.0f);
		game::self ().set (&qfields::modelindex, 0.0f);
		game::self ().set (&qfields::model, qstr::empty);
	}
	qc::ad_SetMovedir (game::self ());
	QSETV (OFS_RETURN, qbi::normalize (E (G->self)->movedir));
	QSETV3 (G->self, fld::movedir, 520240, QV (OFS_RETURN));
	// Direction intensity
	if (E (G->self)->height <= 0.0f)
	{
		game::self ().set (&qfields::height, 8.0f);
	}
	// Direction switch timer
	if (E (G->self)->count < 1.0f)
	{
		game::self ().set (&qfields::count, 2.0f);
	}
	// Speed up
	if (E (G->self)->waitmin <= 0.0f)
	{
		game::self ().set (&qfields::waitmin, 1.0f);
	}
	// Slow down
	if (E (G->self)->ad_waitmin2 <= 0.0f)
	{
		game::self ().set (&qfields::ad_waitmin2, 0.75f);
	}
	if (E (G->self)->delay < 0.0f)
	{
		int t0 = QI (qbi::random ());
		t0 = QI (QF (t0) + qbi::random ());
		game::self ().set (&qfields::delay, QF (t0) + qbi::random ());
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_bob_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_bob_off));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
	}
	else
	{
		QCALLD (E (G->self)->ad_estate_on);
	}
	game::self ().set (&qfields::think, game::Fn (fnum::ad_func_bob_timer));
	game::self ().set (&qfields::nextthink, (G->time + 0.100000001f) + E (G->self)->delay);
}

// ad/ad_func.qc:1392
void ad_misc_bob ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_bob);
	if (QCPP_SEQ (E (G->self)->mdl, qstr::empty))
	{
		game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_BROKEN));
	}
	bi::precache_model (E (G->self)->mdl);
	qc::ad_func_bob ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
