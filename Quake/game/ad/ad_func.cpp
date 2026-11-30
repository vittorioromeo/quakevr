// ad_func.cpp -- the game code of QuakeC's ad/ad_func.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int spawnflags = 89;
constexpr int classname = 28;
constexpr int height = 536;
constexpr int origin = 10;
constexpr int targetname = 91;
constexpr int movedir = 96;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int makestatic = 47;
constexpr int find = 17;
constexpr int particle = 42;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int precache_sound = 18;
constexpr int cvar_set = 49;
constexpr int cvar = 38;
constexpr int setsize = 5;
constexpr int precache_model = 19;
} // namespace qb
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
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_func.qc:43
void ad_func_bmodelfade_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bmodelfade_think, 14);
	const Ent self = game::self ();
	float t0;
	// self.ad_waitmin2 = time - self.ltime;
	self.set (&qfields::ad_waitmin2, G->time - self->ltime);
	// self.ad_waitmin3 = (self.waitmin - self.ad_waitmin2)/self.waitmin;
	t0 = self->waitmin - self->ad_waitmin2;
	t0 = t0 / self->waitmin;
	self.set (&qfields::ad_waitmin3, t0);
	// if (self.lip == ad_FUNC_FADEUP) self.ad_waitmin3 = (1 - self.ad_waitmin3) + 0.01;
	if (self->lip == G->TRUE_)
	{
		self.set (&qfields::ad_waitmin3, (1.0f - self->ad_waitmin3) + 0.00999999978f);
	}
	// if (self.ad_alphadiff < 1) {
	if (self->ad_alphadiff < 1.0f)
	{
		// if (self.lip == ad_FUNC_FADEDN) self.alpha = self.ad_waitmin3 * self.ad_alphadiff;
		if (self->lip == G->MGH_HORDE_SQUAD_CAT_ERROR_)
		{
			t0 = self->ad_waitmin3 * self->ad_alphadiff;
			self.set (&qfields::alpha, t0);
			// else self.alpha = self.ad_alphastart + (self.ad_waitmin3 * self.ad_alphadiff);
		}
		else
		{
			t0 = self->ad_alphastart + (self->ad_waitmin3 * self->ad_alphadiff);
			self.set (&qfields::alpha, t0);
			// else self.alpha = self.ad_waitmin3;
		}
	}
	else
	{
		self.set (&qfields::alpha, self->ad_waitmin3);
		// if (self.alpha > ad_FUNC_FADEFULL) {
	}
	if (self->alpha > G->TRUE_)
	{
		// self.alpha = ad_FUNC_FADEFULL;
		self.set (&qfields::alpha, G->TRUE_);
		// if (self.ad_classtype == ad_CT_FUNCWALL) {
		if (!(self->ad_classtype == G->ad_CT_FUNCWALL)) goto s518306;
		// self.movetype = ad_MOVETYPE_PUSH;
		self.set (&qfields::movetype, G->AID_PLASMA_);
		// self.solid = ad_SOLID_BSP;
		self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// setmodel (self, self.mdl);
		QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
		// };
		return;
	}
	// else if (self.alpha < ad_FUNC_FADEZERO) ad_entity_hide(self);
	if (self->alpha < G->ad_FADEMODEL_TIME)
	{
		qc::ad_entity_hide(G->self.ofs ());
		// };
		return;
	}
	// self.think = ad_func_bmodelfade_think;
	self.set (&qfields::think, G->ad_func_bmodelfade_think);
	// self.nextthink = time + ad_FADEMODEL_TIME;
	self.set (&qfields::nextthink, G->time + G->ad_FADEMODEL_TIME);
	// };
s518306:
}

// ad/ad_func.qc:81
void ad_func_bmodelfade_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bmodelfade_use, 4);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_on();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_on);
		// };
		return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.wait < 0) return;
	if (E(G->self)->wait < 0.0f)
	{
		return;
	}
	// self.wait = -1;
	game::self ().set (&qfields::wait, -1.0f);
	// if (self.ad_classtype == ad_CT_FUNCWALL) {
	if (E(G->self)->ad_classtype == G->ad_CT_FUNCWALL)
	{
		// self.movetype = ad_MOVETYPE_NONE;
		game::self ().set (&qfields::movetype, 0.0f);
		// self.solid = ad_SOLID_NOT;
		game::self ().set (&qfields::solid, 0.0f);
		// setmodel (self, self.mdl);
		QBUILTIN(qb::setmodel, G->self, E(G->self)->mdl.bits ());
	}
	// self.alpha = self.ad_alphastart;
	game::self ().set (&qfields::alpha, E(G->self)->ad_alphastart);
	// if (self.delay > 0) {
	if (E(G->self)->delay > 0.0f)
	{
		// self.think = ad_func_bmodelfade_think;
		game::self ().set (&qfields::think, G->ad_func_bmodelfade_think);
		// self.nextthink = time + self.delay;
		game::self ().set (&qfields::nextthink, G->time + E(G->self)->delay);
		// self.ltime = self.nextthink;
		game::self ().set (&qfields::ltime, E(G->self)->nextthink);
		// };
		return;
	}
	// self.ltime = time;
	game::self ().set (&qfields::ltime, G->time);
	// ad_func_bmodelfade_think();
	qc::ad_func_bmodelfade_think();
	// };
}

// ad/ad_func.qc:116
float ad_func_bmodelfade_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bmodelfade_setup, 3);
	const Ent self = game::self ();
	// if (self.ad_alphastart > 0) {
	if (self->ad_alphastart > 0.0f)
	{
		// if (self.waitmin <= 0) self.waitmin = 1;
		if (self->waitmin <= 0.0f)
		{
			self.set (&qfields::waitmin, 1.0f);
		}
		// if (self.lip >= 0) self.lip = ad_FUNC_FADEUP;
		if (self->lip >= 0.0f)
		{
			self.set (&qfields::lip, G->TRUE_);
			// else self.lip = ad_FUNC_FADEDN;
		}
		else
		{
			self.set (&qfields::lip, G->MGH_HORDE_SQUAD_CAT_ERROR_);
			// if (self.delay <= 0) self.delay = 0;
		}
		if (self->delay <= 0.0f)
		{
			self.set (&qfields::delay, 0.0f);
		}
		// self.wait = 0;
		self.set (&qfields::wait, 0.0f);
		// if (self.ad_alphastart < ad_FUNC_FADEZERO) self.ad_alphastart = ad_FUNC_FADEZERO;
		if (self->ad_alphastart < G->ad_FADEMODEL_TIME)
		{
			self.set (&qfields::ad_alphastart, G->ad_FADEMODEL_TIME);
		}
		// if (self.ad_alphastart > ad_FUNC_FADEFULL) self.ad_alphastart = ad_FUNC_FADEFULL;
		if (self->ad_alphastart > G->TRUE_)
		{
			self.set (&qfields::ad_alphastart, G->TRUE_);
		}
		// self.alpha = self.ad_alphastart;
		self.set (&qfields::alpha, self->ad_alphastart);
		// if (self.lip == ad_FUNC_FADEUP) self.ad_alphadiff = 1 - self.ad_alphastart;
		if (self->lip == G->TRUE_)
		{
			self.set (&qfields::ad_alphadiff, 1.0f - self->ad_alphastart);
			// else self.ad_alphadiff = self.ad_alphastart;
		}
		else
		{
			self.set (&qfields::ad_alphadiff, self->ad_alphastart);
			// if (self.ad_alphadiff < 0.1) {
		}
		if (self->ad_alphadiff < 0.100000001f)
		{
			// dprint("\b[BMODEL_FADE]\b Fade diff (<0.1) too small!\n");
			QBUILTIN(qb::dprint, QSTR(68374, "............. Fade diff (<0.1) too small!\n"));
			// self.ad_alphastart = 0;
			self.set (&qfields::ad_alphastart, 0.0f);
			// return ad_FALSE;
			return 0.0f;
		}
		// else return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_func.qc:177
void ad_func_wall_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_wall_use, 4);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_on();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_on);
		// };
		return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.frame = 1 - self.frame;
	game::self ().set (&qfields::frame, 1.0f - E(G->self)->frame);
	// };
}

// ad/ad_func.qc:190
void ad_func_wall_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_wall_on, 7);
	const Ent self = game::self ();
	float t0, t1;
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = QF(QCPP_ADDRESS(G->self, fld::spawnflags, 518433));
	QCPP_STOREP(QI(t1), QI(t0));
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
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// if (self.ad_alphastart > 0 && self.ad_alphastart < 1) {
	if (self->ad_alphastart > 0.0f && self->ad_alphastart < 1.0f)
	{
		// self.movetype = ad_MOVETYPE_NONE;
		self.set (&qfields::movetype, 0.0f);
		// self.solid = ad_SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// else {
		// self.movetype = ad_MOVETYPE_PUSH;
	}
	else
	{
		self.set (&qfields::movetype, G->AID_PLASMA_);
		// self.solid = ad_SOLID_BSP;
		self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// setmodel (self, self.mdl);
	}
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// ad_switch_shadow_on();
	qc::ad_switch_shadow_on();
	// };
}

// ad/ad_func.qc:219
void ad_func_wall_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_wall_off, 9);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// ad_switch_shadow_off();
	qc::ad_switch_shadow_off();
	// };
}

// ad/ad_func.qc:229
void ad_func_wall_aframe ()
{
	const FnFrame frame (fnum::ad_func_wall_aframe, 1);
	// void() ad_func_wall_aframe = { };
}

// ad/ad_func.qc:233
void ad_func_wall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_wall, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_FUNCWALL;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_FUNCWALL);
	// self.ad_bsporigin = ad_TRUE;
	game::self ().set (&qfields::ad_bsporigin, G->TRUE_);
	// self.angles = '0 0 0';
	game::self ().set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.mdl = self.model;
	game::self ().set (&qfields::mdl, E(G->self)->model);
	// if (self.spawnflags & ad_FUNC_AFRAME) self.frame = 1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		game::self ().set (&qfields::frame, 1.0f);
	}
	// if (self.spawnflags & ad_FUNC_MODCHECK) { remove(self); return; }
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// if (self.spawnflags & ad_ENT_SPNSTATIC) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.movetype = ad_MOVETYPE_PUSH;
		game::self ().set (&qfields::movetype, G->AID_PLASMA_);
		// self.solid = ad_SOLID_BSP;
		game::self ().set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// setmodel (self, self.mdl);
		QBUILTIN(qb::setmodel, G->self, E(G->self)->mdl.bits ());
		// makestatic(self);
		QBUILTIN(qb::makestatic, G->self);
		// };
		return;
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_wall_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_func_wall_on);
	// self.ad_estate_off = ad_func_wall_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_func_wall_off);
	// if (ad_func_bmodelfade_setup()) self.ad_estate_use = ad_func_bmodelfade_use;
	t0 = qc::ad_func_bmodelfade_setup() != 0.0f;
	if (QI(t0))
	{
		game::self ().set (&qfields::ad_estate_use, G->ad_func_bmodelfade_use);
		// else self.ad_estate_use = ad_func_wall_use;
	}
	else
	{
		game::self ().set (&qfields::ad_estate_use, G->ad_func_wall_use);
		// self.ad_estate_aframe = ad_func_wall_aframe;
	}
	game::self ().set (&qfields::ad_estate_aframe, G->ad_func_wall_aframe);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
}

// ad/ad_func.qc:287
void ad_func_illusionary_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_illusionary_on, 7);
	const Ent self = game::self ();
	float t0;
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	self.set (&qfields::spawnflags, t0);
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
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// ad_switch_shadow_on();
	qc::ad_switch_shadow_on();
	// };
}

// ad/ad_func.qc:305
void ad_func_illusionary_aframe ()
{
	const FnFrame frame (fnum::ad_func_illusionary_aframe, 1);
	// void() ad_func_illusionary_aframe = { };
}

// ad/ad_func.qc:309
void ad_func_illusionary ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_illusionary, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_FUNCILLUSIONARY;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_FUNCILLUSIONARY);
	// self.ad_bsporigin = ad_TRUE;
	game::self ().set (&qfields::ad_bsporigin, G->TRUE_);
	// self.angles = '0 0 0';
	game::self ().set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.mdl = self.model;
	game::self ().set (&qfields::mdl, E(G->self)->model);
	// if (self.spawnflags & ad_FUNC_AFRAME) self.frame = 1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		game::self ().set (&qfields::frame, 1.0f);
	}
	// if (self.spawnflags & ad_ENT_SPNSTATIC) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.movetype = ad_MOVETYPE_NONE;
		game::self ().set (&qfields::movetype, 0.0f);
		// self.solid = ad_SOLID_NOT;
		game::self ().set (&qfields::solid, 0.0f);
		// setmodel (self, self.mdl);
		QBUILTIN(qb::setmodel, G->self, E(G->self)->mdl.bits ());
		// makestatic(self);
		QBUILTIN(qb::makestatic, G->self);
		// };
		return;
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_illusionary_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_func_illusionary_on);
	// self.ad_estate_off = ad_func_wall_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_func_wall_off);
	// self.ad_estate_aframe = ad_func_illusionary_aframe;
	game::self ().set (&qfields::ad_estate_aframe, G->ad_func_illusionary_aframe);
	// if (ad_func_bmodelfade_setup()) self.ad_estate_use = ad_func_bmodelfade_use;
	t0 = qc::ad_func_bmodelfade_setup() != 0.0f;
	if (QI(t0))
	{
		game::self ().set (&qfields::ad_estate_use, G->ad_func_bmodelfade_use);
		// else self.ad_estate_use = ad_func_wall_use;
	}
	else
	{
		game::self ().set (&qfields::ad_estate_use, G->ad_func_wall_use);
		// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
}

// ad/ad_func.qc:365
void ad_func_togglewall_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_togglewall_touch, 4);
	float t0, t1;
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
	// if (other.takedamage == ad_DAMAGE_NO) return;
	if (E(G->other)->takedamage == G->cVR_OffHand)
	{
		return;
	}
	// if ((other.flags & ad_FL_MONSTER) && self.dmg > 0)
	t0 = (float)((int)E(G->other)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(G->self)->dmg > 0.0f;
	}
	if (t0 && t1)
	{
		// vr_twall_monhits = vr_twall_monhits + 1;
		G->vr_twall_monhits = G->vr_twall_monhits + 1.0f;
	}
	// self.ad_attack_finished = (time + self.wait);
	game::self ().set (&qfields::ad_attack_finished, G->time + E(G->self)->wait);
	// sound(other, ad_CHAN_ITEM, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QI(E(G->self)->noise2.bits ()), E(G->self)->volume, G->TRUE_);
	// if (self.dmg > 0) ad_T_Damage(other, self, self, self.dmg, ad_DAMARMOR);
	if (E(G->self)->dmg > 0.0f)
	{
		qc::ad_T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), E(G->self)->dmg, G->TRUE_);
	}
	// };
}

// ad/ad_func.qc:380
void ad_func_togglewall_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_togglewall_use, 4);
	// if (self.ad_estate & ad_ESTATE_DISABLE) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.ad_estate == ad_ESTATE_ON) self.ad_estate_off();
	if (E(G->self)->ad_estate == G->TRUE_)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
}

// ad/ad_func.qc:390
void ad_func_togglewall_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_togglewall_on, 15);
	const Ent self = game::self ();
	float t0;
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
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// self.model = ad_string_null;
	self.set (&qfields::model, G->ad_string_null);
	// sound(self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise1.bits ()), self->volume, G->TRUE_);
	// };
}

// ad/ad_func.qc:405
void ad_func_togglewall_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_togglewall_off, 9);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// sound(self, ad_CHAN_VOICE, self.noise, self.volume, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), self->volume, G->TRUE_);
	// };
}

// ad/ad_func.qc:423
void vr_twall_fx_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_twall_fx_think, 3);
	const Ent self = game::self ();
	float n, axis, ternary, ternary_77513, ternary_77514;
	int w, e;
	glm::vec3 lo, hi, pos;
	// w = self.owner;
	w = self->owner.ofs ();
	// if (!w || w.ad_classtype != ad_CT_FUNCTOGWALL) { remove(self); return; }
	if (QCPP_ENOT(w) || E(w)->ad_classtype != G->ad_CT_FUNCTOGWALL)
	{
		QBUILTIN(qb::remove, G->self);
		return;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// if (w.ad_estate != ad_ESTATE_ON) return;
	if (E(w)->ad_estate != G->TRUE_)
	{
		return;
	}
	// n = 0;
	n = 0.0f;
	// for (e = find(world, classname, "player"); e && !n; e = find(e, classname, "player"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	for (;;)
	{
		frame.loop (3);
		if (!(QF(e) && (!n))) break;
		// n = vlen(e.origin - self.origin) < 1500;
		n = qbi::vlen(E(e)->origin - self->origin) < 1500.0f;
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53483, "player"));
	}
	// if (!n) return; // (no player near: no sparks sent)
	if (!QI(n))
	{
		return;
	}
	// pos = '0 0 0';
	pos = glm::vec3(0.0f, 0.0f, 0.0f);
	// lo = self.pos1;
	lo = self->pos1;
	// hi = self.pos2;
	hi = self->pos2;
	// axis = self.cnt;
	axis = self->cnt;
	// for (n = 0; n < self.count; n = n + 1)
	n = 0.0f;
	for (;;)
	{
		frame.loop (3);
		if (!(n < self->count)) break;
		// pos_x = axis == 0 ? (lo_x + hi_x) * 0.5 : lo_x + random() * (hi_x - lo_x);
		if (axis == 0.0f)
		{
			ternary = (lo.x + hi.x) * 0.5f;
		}
		else
		{
			F(OFS_RETURN) = qbi::random();
			ternary = lo.x + (F(OFS_RETURN) * (hi.x - lo.x));
		}
		pos.x = ternary;
		// pos_y = axis == 1 ? (lo_y + hi_y) * 0.5 : lo_y + random() * (hi_y - lo_y);
		if (axis == 1.0f)
		{
			ternary_77513 = (lo.y + hi.y) * 0.5f;
		}
		else
		{
			F(OFS_RETURN) = qbi::random();
			ternary_77513 = lo.y + (F(OFS_RETURN) * (hi.y - lo.y));
		}
		pos.y = ternary_77513;
		// pos_z = axis == 2 ? (lo_z + hi_z) * 0.5 : lo_z + random() * (hi_z - lo_z);
		if (axis == 2.0f)
		{
			ternary_77514 = (lo.z + hi.z) * 0.5f;
		}
		else
		{
			F(OFS_RETURN) = qbi::random();
			ternary_77514 = lo.z + (F(OFS_RETURN) * (hi.z - lo.z));
		}
		pos.z = ternary_77514;
		// particle(pos, '0 0 0', self.color, 1);
		QBUILTIN(qb::particle, pos, glm::vec3(0.0f, 0.0f, 0.0f), self->color, 1.0f);
		// }
		n = n + 1.0f;
	}
	// vr_twall_sparks = vr_twall_sparks + self.count;
	G->vr_twall_sparks = G->vr_twall_sparks + self->count;
	// };
}

// ad/ad_func.qc:450
void vr_twall_fx (int w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_twall_fx, 1);
	float ternary, ternary_77505, t4;
	int e, t3;
	glm::vec3 sz;
	// e = spawn();
	e = QBUILTINI(qb::spawn);
	// e.classname = "vr_twall_fx";
	Ent (e).set (&qfields::classname, game::Str (QSTR(68375, "vr_twall_fx")));
	// e.owner = w;
	Ent (e).set (&qfields::owner, Ent (w));
	// e.pos1 = w.absmin + '1 1 1'; // (its brush: absmin and absmax are a unit out)
	Ent (e).set (&qfields::pos1, E(w)->absmin + glm::vec3(1.0f, 1.0f, 1.0f));
	// e.pos2 = w.absmax - '1 1 1';
	Ent (e).set (&qfields::pos2, E(w)->absmax - glm::vec3(1.0f, 1.0f, 1.0f));
	// sz = e.pos2 - e.pos1;
	sz = E(e)->pos2 - E(e)->pos1;
	// e.cnt = 2; // (its thin axis)
	Ent (e).set (&qfields::cnt, 2.0f);
	// if (sz_x <= sz_y && sz_x <= sz_z) e.cnt = 0;
	if ((sz.x <= sz.y) && (sz.x <= sz.z))
	{
		Ent (e).set (&qfields::cnt, 0.0f);
		// else if (sz_y <= sz_z) e.cnt = 1;
	}
	else if (sz.y <= sz.z)
	{
		Ent (e).set (&qfields::cnt, 1.0f);
	}
	// e.color = w.color > 0 ? w.color : 47;
	if (E(w)->color > 0.0f)
	{
		ternary = E(w)->color;
	}
	else
	{
		ternary = 47.0f;
	}
	Ent (e).set (&qfields::color, ternary);
	// e.count = w.style > 0 ? min(w.style, 64) : 24;
	if (E(w)->style > 0.0f)
	{
		t3 = QI(qbi::min_(E(w)->style, 64.0f));
		ternary_77505 = QF(t3);
	}
	else
	{
		ternary_77505 = 24.0f;
	}
	Ent (e).set (&qfields::count, ternary_77505);
	// setorigin(e, (e.pos1 + e.pos2) * 0.5); // (checkclient's eye)
	QBUILTIN(qb::setorigin, e, (E(e)->pos1 + E(e)->pos2) * 0.5f);
	// e.think = vr_twall_fx_think;
	Ent (e).set (&qfields::think, G->vr_twall_fx_think);
	// e.nextthink = time + 0.1 + random() * 0.1;
	t3 = QI(G->time + 0.100000001f);
	t4 = qbi::random() * 0.100000001f;
	t3 = QI(QF(t3) + t4);
	Ent (e).set (&qfields::nextthink, QF(t3));
	// };
}

// ad/ad_func.qc:471
void ad_func_togglewall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_togglewall, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (self.noise == "") self.noise = "misc/laseroff.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		game::self ().set (&qfields::noise, game::Str (QSTR(68376, "misc/laseroff.wav")));
	}
	// if (self.noise1 == "") self.noise1 = "misc/laseron.wav";
	if (QCPP_SEQ(E(G->self)->noise1, QSTR(53425, "")))
	{
		game::self ().set (&qfields::noise1, game::Str (QSTR(68377, "misc/laseron.wav")));
	}
	// if (self.noise2 == "") self.noise2 = "weapons/laser_hit.wav";
	if (QCPP_SEQ(E(G->self)->noise2, QSTR(53425, "")))
	{
		game::self ().set (&qfields::noise2, game::Str (QSTR(66914, "weapons/laser_hit.wav")));
	}
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, E(G->self)->noise.bits ());
	// precache_sound(self.noise1);
	QBUILTIN(qb::precache_sound, E(G->self)->noise1.bits ());
	// precache_sound(self.noise2);
	QBUILTIN(qb::precache_sound, E(G->self)->noise2.bits ());
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// self.ad_classtype = ad_CT_FUNCTOGWALL;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_FUNCTOGWALL);
	// self.ad_bsporigin = ad_TRUE;
	game::self ().set (&qfields::ad_bsporigin, G->TRUE_);
	// self.angles = '0 0 0';
	game::self ().set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.mdl = self.model;
	game::self ().set (&qfields::mdl, E(G->self)->model);
	// if (self.wait <= 0) self.wait = 0.5;
	if (E(G->self)->wait <= 0.0f)
	{
		game::self ().set (&qfields::wait, 0.5f);
	}
	// if (self.dmg <= 0) self.dmg = 0;
	if (E(G->self)->dmg <= 0.0f)
	{
		game::self ().set (&qfields::dmg, 0.0f);
	}
	// if (!self.alpha) self.alpha = 0.5; // Wall always transparent
	if (!QI(E(G->self)->alpha))
	{
		game::self ().set (&qfields::alpha, 0.5f);
	}
	// self.height = self.alpha;   // Used for think function
	game::self ().set (&qfields::height, E(G->self)->alpha);
	// self.movetype = ad_MOVETYPE_PUSH;
	game::self ().set (&qfields::movetype, G->AID_PLASMA_);
	// self.solid = ad_SOLID_BSP;
	game::self ().set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, E(G->self)->mdl.bits ());
	// if (self.spawnflags & ad_FUNC_TWALLOFF)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags | ad_ENT_STARTOFF;
		game::self ().set (&qfields::spawnflags, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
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
	// self.touch = ad_func_togglewall_touch;
	game::self ().set (&qfields::touch, G->ad_func_togglewall_touch);
	// self.vr_monster_avoid = self.dmg > 0; // QVR: monsters keep off a hurting one (the engine's SV_movestep; defs.qc)
	game::self ().set (&qfields::vr_monster_avoid, E(G->self)->dmg > 0.0f);
	// if (self.spawnflags & ad_FUNC_TWALLFX) vr_twall_fx(self); // QVR: Quoth's visible field (above)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::vr_twall_fx(G->self.ofs ());
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_togglewall_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_func_togglewall_on);
	// self.ad_estate_off = ad_func_togglewall_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_func_togglewall_off);
	// self.ad_estate_use = ad_func_togglewall_use;
	game::self ().set (&qfields::ad_estate_use, G->ad_func_togglewall_use);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
}

// ad/ad_func.qc:541
void ad_func_episodegate_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_episodegate_touch, 4);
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
	// if (!(other.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (self.message != "") {
	if (QI(QCPP_SNE(self->message, QSTR(53425, ""))))
	{
		// ad_centerprint(other, self.message);
		qc::ad_centerprint(G->other.ofs (), QI(self->message.bits ()));
		// sound (other, ad_CHAN_AUTO, self.noise, 1, ad_ATTN_NORM);
		qc::sound(G->other.ofs (), G->cVR_OffHand, QI(self->noise.bits ()), 1.0f, G->TRUE_);
		// self.ad_attack_finished = time + 2;
		self.set (&qfields::ad_attack_finished, G->time + 2.0f);
	}
	// };
}

// ad/ad_func.qc:559
void ad_func_episodegate_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_episodegate_use, 2);
	// if (ad_query_configflag(self.ad_customkey) == self.ad_customkey) {
	F(OFS_RETURN) = qc::ad_query_configflag(E(G->self)->ad_customkey);
	if (F(OFS_RETURN) == E(G->self)->ad_customkey)
	{
		// self.ad_estate_on();
		QCALLD(E(G->self)->ad_estate_on);
		// self.touch = ad_func_episodegate_touch;
		game::self ().set (&qfields::touch, G->ad_func_episodegate_touch);
		// };
		return;
	}
	// else self.ad_estate_off();
	QCALLD(E(G->self)->ad_estate_off);
	// };
}

// ad/ad_func.qc:571
void ad_func_episodegate_aframe ()
{
	const FnFrame frame (fnum::ad_func_episodegate_aframe, 1);
	// void() ad_func_episodegate_aframe = { };
}

// ad/ad_func.qc:575
void ad_func_episodegate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_episodegate, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_FUNCEPISODEGATE;
	self.set (&qfields::ad_classtype, G->ad_CT_FUNCEPISODEGATE);
	// self.ad_bsporigin = ad_TRUE;
	self.set (&qfields::ad_bsporigin, G->TRUE_);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.mdl = self.model;
	self.set (&qfields::mdl, self->model);
	// if (self.noise == "") self.noise = ad_SOUND_TALK;
	if (QCPP_SEQ(self->noise, QSTR(53425, "")))
	{
		self.set (&qfields::noise, game::Str (G->ad_SOUND_TALK));
	}
	// precache_sound(self.noise);
	QBUILTIN(qb::precache_sound, self->noise.bits ());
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
	// self.ad_customkey = self.spawnflags & ad_SVR_RUNE_ALL;
	self.set (&qfields::ad_customkey, (float)((int)self->spawnflags & (int)G->VR_GRAB_AMMO_POUCH_));
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_wall_on;
	self.set (&qfields::ad_estate_on, G->ad_func_wall_on);
	// self.ad_estate_off = ad_func_wall_off;
	self.set (&qfields::ad_estate_off, G->ad_func_wall_off);
	// self.ad_estate_use = ad_func_episodegate_use;
	self.set (&qfields::ad_estate_use, G->ad_func_episodegate_use);
	// self.ad_estate_aframe = ad_func_episodegate_aframe;
	self.set (&qfields::ad_estate_aframe, G->ad_func_episodegate_aframe);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(self->ad_estate_off);
		// };
		return;
	}
	// self.think = ad_func_episodegate_use;
	self.set (&qfields::think, G->ad_func_episodegate_use);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_func.qc:625
void ad_func_bossgate_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bossgate_use, 2);
	// if (ad_query_configflag(ad_SVR_RUNE_ALL) == ad_SVR_RUNE_ALL) self.ad_estate_off();
	F(OFS_RETURN) = qc::ad_query_configflag(G->VR_GRAB_AMMO_POUCH_);
	if (F(OFS_RETURN) == G->VR_GRAB_AMMO_POUCH_)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
}

// ad/ad_func.qc:632
void ad_func_bossgate_aframe ()
{
	const FnFrame frame (fnum::ad_func_bossgate_aframe, 1);
	// void() ad_func_bossgate_aframe = { };
}

// ad/ad_func.qc:636
void ad_func_bossgate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bossgate, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_FUNCBOSSGATE;
	self.set (&qfields::ad_classtype, G->ad_CT_FUNCBOSSGATE);
	// self.ad_bsporigin = ad_TRUE;
	self.set (&qfields::ad_bsporigin, G->TRUE_);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.mdl = self.model;
	self.set (&qfields::mdl, self->model);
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
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(self->targetname, QSTR(53425, ""))))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_wall_on;
	self.set (&qfields::ad_estate_on, G->ad_func_wall_on);
	// self.ad_estate_off = ad_func_wall_off;
	self.set (&qfields::ad_estate_off, G->ad_func_wall_off);
	// self.ad_estate_use = ad_func_bossgate_use;
	self.set (&qfields::ad_estate_use, G->ad_func_bossgate_use);
	// self.ad_estate_aframe = ad_func_bossgate_aframe;
	self.set (&qfields::ad_estate_aframe, G->ad_func_bossgate_aframe);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(self->ad_estate_off);
		// };
		return;
	}
	// self.think = ad_func_bossgate_use;
	self.set (&qfields::think, G->ad_func_bossgate_use);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_func.qc:707
void ad_func_laser_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_laser_touch, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.spawnflags & ad_FUNC_LASERNODMG) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (other.takedamage == ad_DAMAGE_NO) return;
	if (E(G->other)->takedamage == G->cVR_OffHand)
	{
		return;
	}
	// if (self.ad_attack_finished < time) {
	if (E(G->self)->ad_attack_finished < G->time)
	{
		// ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
		qc::ad_T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), E(G->self)->dmg, G->TRUE_);
		// self.ad_attack_finished = time + 0.1;
		game::self ().set (&qfields::ad_attack_finished, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_func.qc:719
void ad_func_laser_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_laser_think, 3);
	const Ent self = game::self ();
	float t0, t1, t2;
	// if (self.ad_estate == ad_ESTATE_BLOCK) return;
	if (self->ad_estate == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return;
	}
	// self.alpha = self.height*0.8 + (self.alpha * (random()*0.4));
	t0 = self->height * 0.800000012f;
	t1 = self->alpha;
	t2 = qbi::random() * 0.400000006f;
	t0 = t0 + (t1 * t2);
	self.set (&qfields::alpha, t0);
	// if (self.spawnflags & ad_FUNC_LASERSOLID) self.nextthink = self.ltime + 0.05;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		self.set (&qfields::nextthink, self->ltime + 0.0500000007f);
		// };
		return;
	}
	// else self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// ad/ad_func.qc:730
void ad_func_laser_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_laser_on, 11);
	const Ent self = game::self ();
	float t0, t1;
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = QF(QCPP_ADDRESS(G->self, fld::spawnflags, 519209));
	QCPP_STOREP(QI(t1), QI(t0));
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// if (self.waitmin == ad_TRUE) {
	if (self->waitmin == G->TRUE_)
	{
		// if (self.ad_sound_emitter && self.noise1 != "")
		t0 = self->ad_sound_emitter.bits ();
		if (QI(t0))
		{
			t1 = QCPP_SNE(self->noise1, QSTR(53425, ""));
		}
		if (t0 && t1)
		{
			// sound (self.ad_sound_emitter, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
			qc::sound(QI(self->ad_sound_emitter.bits ()), G->VR_ATT_DAGGER_, QI(self->noise1.bits ()), self->volume, G->TRUE_);
		}
		// if (ad_activator.flags & ad_FL_CLIENT && self.message != "")
		t0 = (float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = QCPP_SNE(self->message, QSTR(53425, ""));
		}
		if (t0 && t1)
		{
			// ad_centerprint(ad_activator,self.message);
			qc::ad_centerprint(G->ad_activator.ofs (), QI(self->message.bits ()));
		}
		// if (self.wait == ad_TRUE) self.message = "";
		if (self->wait == G->TRUE_)
		{
			self.set (&qfields::message, game::Str (QSTR(53425, "")));
		}
		// else self.waitmin = ad_TRUE;
	}
	else
	{
		self.set (&qfields::waitmin, G->TRUE_);
		// if (self.spawnflags & ad_FUNC_LASERSOLID) {
	}
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.solid = ad_SOLID_BSP;
		self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.movetype = ad_MOVETYPE_PUSH;
		self.set (&qfields::movetype, G->AID_PLASMA_);
		// self.ltime = time;
		self.set (&qfields::ltime, G->time);
		// else {
		// self.solid = ad_SOLID_TRIGGER;
	}
	else
	{
		self.set (&qfields::solid, G->TRUE_);
		// self.movetype = ad_MOVETYPE_NONE;
		self.set (&qfields::movetype, 0.0f);
		// setmodel (self, self.mdl);
	}
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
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
	// if (self.ad_part_emitter) ad_misc_particle_on(self.ad_part_emitter);
	if (self->ad_part_emitter)
	{
		qc::ad_misc_particle_on(QI(self->ad_part_emitter.bits ()));
	}
	// self.touch = ad_func_laser_touch;
	self.set (&qfields::touch, G->ad_func_laser_touch);
	// self.think = ad_func_laser_think;
	self.set (&qfields::think, G->ad_func_laser_think);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_func.qc:779
void ad_func_laser_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_laser_off, 5);
	const Ent self = game::self ();
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// if (self.waitmin == ad_TRUE) {
	if (self->waitmin == G->TRUE_)
	{
		// if (self.ad_sound_emitter && self.noise2 != "")
		t0 = self->ad_sound_emitter.ofs ();
		if (t0)
		{
			t1 = QI(QCPP_SNE(self->noise2, QSTR(53425, "")));
		}
		if (QF(t0) && QF(t1))
		{
			// sound (self.ad_sound_emitter, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
			qc::sound(QI(self->ad_sound_emitter.bits ()), G->VR_ATT_DAGGER_, QI(self->noise2.bits ()), self->volume, G->TRUE_);
		}
		// if (ad_activator.flags & ad_FL_CLIENT && self.ad_message2 != "")
		t0 = QI((float)((int)E(G->ad_activator)->flags & (int)G->FL_CLIENT_));
		t1 = QI(QF(t0) != 0.0f);
		if (t1)
		{
			t1 = QI(QCPP_SNE(self->ad_message2, QSTR(53425, "")));
		}
		if (QF(t0) && QF(t1))
		{
			// ad_centerprint(ad_activator,self.ad_message2);
			qc::ad_centerprint(G->ad_activator.ofs (), QI(self->ad_message2.bits ()));
		}
		// if (self.wait == ad_TRUE) self.ad_message2 = "";
		if (self->wait == G->TRUE_)
		{
			self.set (&qfields::ad_message2, game::Str (QSTR(53425, "")));
		}
		// else self.waitmin = ad_TRUE;
	}
	else
	{
		self.set (&qfields::waitmin, G->TRUE_);
		// if (self.ad_part_emitter) ad_misc_particle_off(self.ad_part_emitter);
	}
	if (self->ad_part_emitter)
	{
		qc::ad_misc_particle_off(QI(self->ad_part_emitter.bits ()));
	}
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel(self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// };
}

// ad/ad_func.qc:804
void ad_func_laser ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_laser, 1);
	float t0;
	int t1;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_FUNCLASER;  // Classtype
	game::self ().set (&qfields::ad_classtype, G->ad_CT_FUNCLASER);
	// self.mdl = self.model;    // Save for later (on function)
	game::self ().set (&qfields::mdl, E(G->self)->model);
	// if (self.ad_spr_frame > 0 && ad_CheckZeroVector(self.angles))
	if (E(G->self)->ad_spr_frame > 0.0f && qc::ad_CheckZeroVector(E(G->self)->angles))
	{
		// self.angles = '0 -2 0';
		game::self ().set (&qfields::angles, glm::vec3(0.0f, -2.0f, 0.0f));
	}
	// ad_InitTrigger();      // Add to work and initialize
	qc::ad_InitTrigger();
	// if (!self.alpha) self.alpha = 0.5; // Lasers always transparent
	if (!QI(E(G->self)->alpha))
	{
		game::self ().set (&qfields::alpha, 0.5f);
	}
	// self.height = self.alpha;   // Used for think function
	t1 = QCPP_ADDRESS(G->self, fld::height, 519357);
	QCPP_STOREP(t1, QI(E(G->self)->alpha));
	// if (!self.dmg) self.dmg = 1;  // Default tickle
	if (!QI(E(G->self)->dmg))
	{
		game::self ().set (&qfields::dmg, 1.0f);
	}
	// if (self.wait < 0) self.wait = ad_TRUE;// Display message once?
	if (E(G->self)->wait < 0.0f)
	{
		game::self ().set (&qfields::wait, G->TRUE_);
		// else self.wait = ad_FALSE;
	}
	else
	{
		game::self ().set (&qfields::wait, 0.0f);
		// self.waitmin = ad_FALSE;    // Spawning no message check
	}
	game::self ().set (&qfields::waitmin, 0.0f);
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// if (self.sounds > 0 && self.sounds < 3) {
	t0 = E(G->self)->sounds > 0.0f;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->sounds < 3.0f);
	}
	if (t0 && QF(t1))
	{
		// if (self.sounds == 1) {
		if (E(G->self)->sounds == 1.0f)
		{
			// self.noise1 = "misc/laseron.wav";
			game::self ().set (&qfields::noise1, game::Str (QSTR(68377, "misc/laseron.wav")));
			// self.noise2 = "misc/laseroff.wav";
			game::self ().set (&qfields::noise2, game::Str (QSTR(68376, "misc/laseroff.wav")));
			// else if (self.sounds == 2) {
		}
		else if (E(G->self)->sounds == 2.0f)
		{
			// self.noise1 = "ambience/power_on.wav";
			game::self ().set (&qfields::noise1, game::Str (QSTR(68378, "ambience/power_on.wav")));
			// self.noise2 = "ambience/power_off.wav";
			game::self ().set (&qfields::noise2, game::Str (QSTR(68379, "ambience/power_off.wav")));
		}
		// precache_sound(self.noise1);
		QBUILTIN(qb::precache_sound, E(G->self)->noise1.bits ());
		// precache_sound(self.noise2);
		QBUILTIN(qb::precache_sound, E(G->self)->noise2.bits ());
		// self.ad_sound_emitter = spawn();
		QBUILTIN(qb::spawn);
		game::self ().set (&qfields::ad_sound_emitter, Ent (I(OFS_RETURN)));
		// self.ad_sound_emitter.origin = ad_bmodel_origin(self);
		t0 = E(G->self)->ad_sound_emitter.bits ();
		QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self.ofs ()));
		QSETV3(QI(t0), fld::origin, 519407, QV(OFS_RETURN));
		// setorigin(self.ad_sound_emitter, self.ad_sound_emitter.origin);
		QBUILTIN(qb::setorigin, E(G->self)->ad_sound_emitter.bits (), E(E(G->self)->ad_sound_emitter)->origin);
		// self.ad_sound_emitter.ad_classtype = ad_CT_SOUNDEMITTER;
		Ent (E(G->self)->ad_sound_emitter).set (&qfields::ad_classtype, G->VR_THROW_MISSILE_SPEED_);
	}
	// if (self.ad_spr_frame > 0) {
	if (E(G->self)->ad_spr_frame > 0.0f)
	{
		// self.ad_part_active = ad_PARTICLE_STYLE_FFIELD;
		game::self ().set (&qfields::ad_part_active, G->IID_ROCKETS_);
		// self.ad_part_vol = self.size * 0.5;
		game::self ().set (&qfields::ad_part_vol, E(G->self)->size * 0.5f);
		// self.ad_part_vel = self.movedir * 4;
		game::self ().set (&qfields::ad_part_vel, E(G->self)->movedir * 4.0f);
		// if (self.spawnflags & ad_ENT_STARTOFF) self.lip = ad_PARTICLE_START_OFF;
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			game::self ().set (&qfields::lip, G->TRUE_);
			// else self.lip = ad_PARTICLE_START_ON;
		}
		else
		{
			game::self ().set (&qfields::lip, G->VR_ATT_DAGGER_);
			// self.ad_part_emitter = ad_spawn_pemitter(self, self, self.ad_part_active, self.lip);
		}
		I(OFS_RETURN) = qc::ad_spawn_pemitter(G->self.ofs (), G->self.ofs (), E(G->self)->ad_part_active, E(G->self)->lip);
		game::self ().set (&qfields::ad_part_emitter, Ent (I(OFS_RETURN)));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_laser_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_func_laser_on);
	// self.ad_estate_off = ad_func_laser_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_func_laser_off);
	// if (self.spawnflags & ad_ENT_STARTOFF) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::ad_entity_state_off();
		// };
		return;
	}
	// else ad_entity_state_on();
	qc::ad_entity_state_on();
	// };
}

// ad/ad_func.qc:897
void ad_func_pillar_particles ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_pillar_particles, 3);
	const Ent self = game::self ();
	// if (self.target != "") {
	if (QI(QCPP_SNE(self->target, QSTR(53425, ""))))
	{
		// self.enemy = find(world,targetname,self.target);
		QBUILTIN(qb::find, G->world, fld::targetname, self->target.bits ());
		self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
		// while (self.enemy) {
		for (;;)
		{
			frame.loop (2);
			if (!self->enemy) break;
			// if (self.enemy.ad_classtype == ad_CT_PARTICLEEMIT) {
			if (E(self->enemy)->ad_classtype == G->ad_CT_PARTICLEEMIT)
			{
				// if (self.frame == 0) ad_misc_particle_on(self.enemy);
				if (self->frame == 0.0f)
				{
					qc::ad_misc_particle_on(QI(self->enemy.bits ()));
					// else ad_misc_particle_off(self.enemy);
				}
				else
				{
					qc::ad_misc_particle_off(QI(self->enemy.bits ()));
					// self.enemy = find(self.enemy,targetname,self.target);
				}
			}
			QBUILTIN(qb::find, self->enemy.bits (), fld::targetname, self->target.bits ());
			self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
		}
		// }
	}
	// };
}

// ad/ad_func.qc:917
void ad_func_chaos_check ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_chaos_check, 4);
	const Ent self = game::self ();
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (!(self.spawnflags & ad_FUNC_SKILLCHAOSMODE)) return;
	if (!QI((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		return;
	}
	// self.ad_randomized = ad_read_randflags();
	F(OFS_RETURN) = qc::ad_read_randflags();
	self.set (&qfields::ad_randomized, F(OFS_RETURN));
	// if (self.lefty != self.ad_randomized) {
	if (self->lefty != self->ad_randomized)
	{
		// self.lefty = self.ad_randomized;
		self.set (&qfields::lefty, self->ad_randomized);
		// if (self.style == self.ad_randomized) self.frame = 0; // +0 frame (on)
		if (self->style == self->ad_randomized)
		{
			self.set (&qfields::frame, 0.0f);
			// else self.frame = 1;     // A frame (off)
		}
		else
		{
			self.set (&qfields::frame, 1.0f);
			// ad_func_pillar_particles();
		}
		qc::ad_func_pillar_particles();
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_func_chaos_check;
	self.set (&qfields::think, G->ad_func_chaos_check);
	// };
}

// ad/ad_func.qc:942
void ad_func_chaos_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_chaos_touch, 4);
	const Ent self = game::self ();
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.spawnflags & ad_ENT_STARTOFF) return;
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if ( other.health < 1 ) return;
	if (E(G->other)->health < 1.0f)
	{
		return;
	}
	// if (!(self.spawnflags & ad_FUNC_SKILLCHAOSMODE)) return;
	if (!QI((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		return;
	}
	// if (self.ad_pausetime > time) return;
	if (self->ad_pausetime > G->time)
	{
		return;
	}
	// self.ad_pausetime = time + self.waitmin;
	self.set (&qfields::ad_pausetime, G->time + self->waitmin);
	// self.ad_randomized = ad_read_randflags();
	F(OFS_RETURN) = qc::ad_read_randflags();
	self.set (&qfields::ad_randomized, F(OFS_RETURN));
	// if (self.ad_randomized == self.style) {
	if (self->ad_randomized == self->style)
	{
		// ad_disable_randflags();
		qc::ad_disable_randflags();
		// else {
		// ad_set_randflags(self.style);
	}
	else
	{
		qc::ad_set_randflags(self->style);
		// if (self.ad_message2 != "") ad_centerprint(other, self.ad_message2);
		if (QI(QCPP_SNE(self->ad_message2, QSTR(53425, ""))))
		{
			qc::ad_centerprint(G->other.ofs (), QI(self->ad_message2.bits ()));
			// else ad_centerprint(other,"Chaos mode has been enabled!\n");
		}
		else
		{
			qc::ad_centerprint(G->other.ofs (), QSTR(68380, "Chaos mode has been enabled!\n"));
			// stuffcmd (other, "bf\n");
		}
		qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
		// ad_func_chaos_check();
	}
	qc::ad_func_chaos_check();
	// if (self.ad_target2 != "") ad_trigger_strs(self.ad_target2, other);
	if (QI(QCPP_SNE(self->ad_target2, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(self->ad_target2.bits ()), G->other.ofs ());
	}
	// sound (self, ad_CHAN_VOICE, self.noise3, self.volume, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise3.bits ()), self->volume, G->TRUE_);
	// };
}

// ad/ad_func.qc:980
void ad_func_skill_check ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_skill_check, 4);
	const Ent self = game::self ();
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.spawnflags & ad_FUNC_SKILLCHAOSMODE) return;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		return;
	}
	// if (self.lefty != ad_skill) {
	if (self->lefty != G->ad_skill)
	{
		// self.lefty = ad_skill;
		self.set (&qfields::lefty, G->ad_skill);
		// if (self.style == ad_skill) self.frame = 0; // +0 frame (on)
		if (self->style == G->ad_skill)
		{
			self.set (&qfields::frame, 0.0f);
			// else self.frame = 1;      // A frame (off)         // Blank texture (off)
		}
		else
		{
			self.set (&qfields::frame, 1.0f);
			// ad_func_pillar_particles();
		}
		qc::ad_func_pillar_particles();
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_func_skill_check;
	self.set (&qfields::think, G->ad_func_skill_check);
	// };
}

// ad/ad_func.qc:1002
void ad_func_skill_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_skill_touch, 4);
	const Ent self = game::self ();
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.spawnflags & ad_ENT_STARTOFF) return;
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		return;
	}
	// if ( !(other.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if ( other.health < 1 ) return;
	if (E(G->other)->health < 1.0f)
	{
		return;
	}
	// if (self.spawnflags & ad_FUNC_SKILLCHAOSMODE) return;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		return;
	}
	// if (ad_skill != self.style) {
	if (G->ad_skill != self->style)
	{
		// if (self.ad_message2 != "") sprint(other, self.ad_message2);
		if (QI(QCPP_SNE(self->ad_message2, QSTR(53425, ""))))
		{
			qc::sprint(G->other.ofs (), QI(self->ad_message2.bits ()));
			// else {
			// sprint(other,"Skill level ");
		}
		else
		{
			qc::sprint(G->other.ofs (), QSTR(68381, "Skill level "));
			// if (self.style == ad_SKILL_EASY) sprint(other,"EASY");
			if (self->style == G->cVR_OffHand)
			{
				qc::sprint(G->other.ofs (), QSTR(68382, "EASY"));
				// else if (self.style == ad_SKILL_NORMAL) sprint(other,"NORMAL");
			}
			else if (self->style == G->TRUE_)
			{
				qc::sprint(G->other.ofs (), QSTR(68383, "NORMAL"));
				// else if (self.style == ad_SKILL_HARD) sprint(other,"HARD");
			}
			else if (self->style == G->VR_ATT_DAGGER_)
			{
				qc::sprint(G->other.ofs (), QSTR(68384, "HARD"));
				// else if (self.style == ad_SKILL_NIGHTMARE) sprint(other,"NIGHTMARE");
			}
			else if (self->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
			{
				qc::sprint(G->other.ofs (), QSTR(68385, "NIGHTMARE"));
				// else sprint(other,"EVIL");
			}
			else
			{
				qc::sprint(G->other.ofs (), QSTR(68386, "EVIL"));
				// sprint(other," has been selected!");
			}
			qc::sprint(G->other.ofs (), QSTR(68387, " has been selected!"));
			// sprint(other,"\n");
		}
		qc::sprint(G->other.ofs (), QSTR(53510, "\n"));
		// stuffcmd (other, "bf\n");
		qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
		// VR_AD_SetSkill(self.style);
		qc::VR_AD_SetSkill(self->style);
		// ad_skill = self.style;
		G->ad_skill = self->style;
		// if (ad_skill == ad_SKILL_EVIL) cvar_set("scratch4", "1");
		if (G->ad_skill == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			QBUILTIN(qb::cvar_set, QSTR(51106, "scratch4"), QSTR(54853, "1"));
			// else cvar_set("scratch4", "0");
		}
		else
		{
			QBUILTIN(qb::cvar_set, QSTR(51106, "scratch4"), QSTR(53525, "0"));
			// ad_func_skill_check();
		}
		qc::ad_func_skill_check();
		// if (self.ad_target2 != "") ad_trigger_strs(self.ad_target2, other);
		if (QI(QCPP_SNE(self->ad_target2, QSTR(53425, ""))))
		{
			qc::ad_trigger_strs(QI(self->ad_target2.bits ()), G->other.ofs ());
		}
		// if (self.ad_pausetime < time) {
	}
	if (self->ad_pausetime < G->time)
	{
		// sound (self, ad_CHAN_VOICE, self.noise3, self.volume, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise3.bits ()), self->volume, G->TRUE_);
		// self.ad_pausetime = time + 1; // No constant sound
		self.set (&qfields::ad_pausetime, G->time + 1.0f);
	}
	// };
}

// ad/ad_func.qc:1048
void ad_func_skill_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_skill_killed, 6);
	// other = ad_damage_attacker;  // The attacker
	G->other = G->ad_damage_attacker;
	// self.health = self.max_health; // Reset health to original value
	game::self ().set (&qfields::health, E(G->self)->max_health);
	// self.ad_touch2();
	QCALLD(E(G->self)->ad_touch2);
	// };
}

// ad/ad_func.qc:1057
void ad_func_skill_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_skill_on, 21);
	const Ent self = game::self ();
	float t0;
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	self.set (&qfields::spawnflags, t0);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_FUNC_SKILLSTARTDIS);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->FL_MONSTER_);
	self.set (&qfields::spawnflags, t0);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.solid = ad_SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// self.ad_th_wakeup();
	QCALLD(self->ad_th_wakeup);
	// };
}

// ad/ad_func.qc:1072
void ad_func_skill_finishmove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_skill_finishmove, 6);
	// sound (self, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->noise1.bits ()), E(G->self)->volume, G->TRUE_);
	// self.ltime = time;
	game::self ().set (&qfields::ltime, G->time);
	// self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
}

// ad/ad_func.qc:1083
void ad_func_skill_startmove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_skill_startmove, 20);
	const Ent self = game::self ();
	int t0;
	// self.ad_estate_use = ad_SUB_Null;
	self.set (&qfields::ad_estate_use, G->ad_SUB_Null);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = QI(self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	self.set (&qfields::spawnflags, QF(t0));
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_FUNC_SKILLSTARTDIS);
	t0 = QI(self->spawnflags - (float)((int)self->spawnflags & (int)G->FL_MONSTER_));
	self.set (&qfields::spawnflags, QF(t0));
	// sound (self, ad_CHAN_VOICE, self.noise2, self.volume, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise2.bits ()), self->volume, G->TRUE_);
	// ad_SUB_CalcMove (self.pos2, self.speed, ad_func_skill_finishmove);
	qc::ad_SUB_CalcMove(self->pos2, self->speed, G->ad_func_skill_finishmove.num ());
	// };
}

// ad/ad_func.qc:1096
void ad_func_skill_disable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_skill_disable, 9);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_DISABLE;
	self.set (&qfields::ad_estate, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.solid = ad_SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// self.frame = 1;
	self.set (&qfields::frame, 1.0f);
	// ad_func_pillar_particles();
	qc::ad_func_pillar_particles();
	// };
}

// ad/ad_func.qc:1109
void ad_func_skill_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_skill_off, 9);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// self.frame = 1;
	self.set (&qfields::frame, 1.0f);
	// ad_func_pillar_particles();
	qc::ad_func_pillar_particles();
	// };
}

// ad/ad_func.qc:1122
void ad_func_skill ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_skill, 1);
	const Ent self = game::self ();
	float t0;
	int t1;
	glm::vec3 v0, v1;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (self.noise1 == "") self.noise1 = "doors/drclos4.wav";
	if (QCPP_SEQ(self->noise1, QSTR(53425, "")))
	{
		self.set (&qfields::noise1, game::Str (QSTR(55537, "doors/drclos4.wav")));
	}
	// if (self.noise2 == "") self.noise2 = "doors/stndr1.wav";
	if (QCPP_SEQ(self->noise2, QSTR(53425, "")))
	{
		self.set (&qfields::noise2, game::Str (QSTR(56704, "doors/stndr1.wav")));
	}
	// if (self.noise3 == "") self.noise3 = "plats/medplat2.wav";
	if (QCPP_SEQ(self->noise3, QSTR(53425, "")))
	{
		self.set (&qfields::noise3, game::Str (QSTR(56764, "plats/medplat2.wav")));
	}
	// precache_sound(self.noise1); // stop sound (big clunk sound)
	QBUILTIN(qb::precache_sound, self->noise1.bits ());
	// precache_sound(self.noise2); // moving sound (door moving)
	QBUILTIN(qb::precache_sound, self->noise2.bits ());
	// precache_sound(self.noise3); // Touch sound
	QBUILTIN(qb::precache_sound, self->noise3.bits ());
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// self.ad_bsporigin = ad_TRUE;   // Bmodel (0,0,0 origin)
	self.set (&qfields::ad_bsporigin, G->TRUE_);
	// self.mdl = self.model;
	self.set (&qfields::mdl, self->model);
	// ad_SetMovedir ();
	qc::ad_SetMovedir();
	// if (self.speed <= 0) self.speed = 100; // Default movement speed
	if (self->speed <= 0.0f)
	{
		self.set (&qfields::speed, 100.0f);
	}
	// if (self.lip <= 0) self.lip = 8;  // End movement distance
	if (self->lip <= 0.0f)
	{
		self.set (&qfields::lip, 8.0f);
	}
	// if (self.waitmin <= 0) self.waitmin = 1;// Touch timeout for chaos
	if (self->waitmin <= 0.0f)
	{
		self.set (&qfields::waitmin, 1.0f);
	}
	// if (self.spawnflags & ad_FUNC_SKILLCHAOSMODE) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_classtype = ad_CT_FUNCCHAOS;
		self.set (&qfields::ad_classtype, G->ad_CT_FUNCCHAOS);
		// self.ad_touch2 = ad_func_chaos_touch;
		self.set (&qfields::ad_touch2, G->ad_func_chaos_touch);
		// self.ad_th_wakeup = ad_func_chaos_check;
		self.set (&qfields::ad_th_wakeup, G->ad_func_chaos_check);
		// if (self.style <= 0) self.style = 0;
		if (self->style <= 0.0f)
		{
			self.set (&qfields::style, 0.0f);
		}
		// self.lefty = ad_check_randflags();
		F(OFS_RETURN) = qc::ad_check_randflags();
		self.set (&qfields::lefty, F(OFS_RETURN));
		// if (self.lefty == ad_FALSE) self.frame = 1; // +A (off)
		if (self->lefty == G->cVR_OffHand)
		{
			self.set (&qfields::frame, 1.0f);
			// else self.frame = 0;      // +0 (on)
		}
		else
		{
			self.set (&qfields::frame, 0.0f);
			// else {
			// self.ad_classtype = ad_CT_FUNCSKILL; // Type
		}
	}
	else
	{
		self.set (&qfields::ad_classtype, G->ad_CT_FUNCSKILL);
		// self.ad_touch2 = ad_func_skill_touch;
		self.set (&qfields::ad_touch2, G->ad_func_skill_touch);
		// self.ad_th_wakeup = ad_func_skill_check;
		self.set (&qfields::ad_th_wakeup, G->ad_func_skill_check);
		// if (self.style < ad_SKILL_EASY) self.style = ad_SKILL_EASY;
		if (self->style < G->cVR_OffHand)
		{
			self.set (&qfields::style, 0.0f);
		}
		// self.lefty = cvar("skill");   // Read current setting
		QBUILTIN(qb::cvar, QSTR(51107, "skill"));
		self.set (&qfields::lefty, F(OFS_RETURN));
		// if (self.style != self.lefty) self.frame = 1; // +A (off)
		if (self->style != self->lefty)
		{
			self.set (&qfields::frame, 1.0f);
			// else self.frame = 0;       // +0 (on)
		}
		else
		{
			self.set (&qfields::frame, 0.0f);
			// self.lefty = -1;
		}
	}
	self.set (&qfields::lefty, -1.0f);
	// self.solid = ad_SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// setsize (self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, self->mins, self->maxs);
	// self.pos1 = self.origin;
	self.set (&qfields::pos1, self->origin);
	// self.pos2 = self.pos1 + self.movedir*(fabs(self.movedir*self.size) - self.lip);
	v0 = self->pos1;
	v1 = self->movedir;
	v0 = v0 + (v1 * (qbi::fabs(qdot(self->movedir, self->size)) - self->lip));
	self.set (&qfields::pos2, v0);
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.spawnflags & ad_FUNC_SKILLSTARTOPEN) {
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// setorigin (self, self.pos2);
		QBUILTIN(qb::setorigin, G->self, self->pos2);
		// self.pos2 = self.pos1;
		self.set (&qfields::pos2, self->pos1);
		// self.pos1 = self.origin;
		self.set (&qfields::pos1, self->origin);
		// self.spawnflags = self.spawnflags | ad_FUNC_SKILLSTARTDIS;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->FL_MONSTER_));
		// self.use = ad_func_skill_startmove;
		self.set (&qfields::use, G->ad_func_skill_startmove);
		// else self.use = ad_func_skill_on;
	}
	else
	{
		self.set (&qfields::use, G->ad_func_skill_on);
		// self.ad_estate_on = ad_func_skill_on;
	}
	self.set (&qfields::ad_estate_on, G->ad_func_skill_on);
	// self.ad_estate_off = ad_func_skill_off;
	self.set (&qfields::ad_estate_off, G->ad_func_skill_off);
	// self.ad_estate_disable = ad_func_skill_disable;
	self.set (&qfields::ad_estate_disable, G->ad_func_skill_disable);
	// if (self.wait < 0) {
	if (self->wait < 0.0f)
	{
		// self.health = self.max_health = 0;
		self.set (&qfields::max_health, 0.0f);
		self.set (&qfields::health, 0.0f);
		// self.ad_th_die = ad_SUB_Null;
		self.set (&qfields::ad_th_die, G->ad_SUB_Null);
		// self.takedamage = ad_DAMAGE_NO;
		self.set (&qfields::takedamage, 0.0f);
		// self.touch = ad_SUB_Null;
		self.set (&qfields::touch, G->ad_SUB_Null);
		// else if (self.health != 0) {
	}
	else if (self->health != 0.0f)
	{
		// self.health = self.max_health = 1;
		self.set (&qfields::max_health, 1.0f);
		self.set (&qfields::health, 1.0f);
		// self.ad_th_die = ad_func_skill_killed;
		self.set (&qfields::ad_th_die, G->ad_func_skill_killed);
		// self.takedamage = ad_DAMAGE_YES;
		self.set (&qfields::takedamage, G->TRUE_);
		// self.touch = ad_SUB_Null;
		self.set (&qfields::touch, G->ad_SUB_Null);
		// else {
		// self.health = self.max_health = 0;
	}
	else
	{
		self.set (&qfields::max_health, 0.0f);
		self.set (&qfields::health, 0.0f);
		// self.ad_th_die = ad_SUB_Null;
		self.set (&qfields::ad_th_die, G->ad_SUB_Null);
		// self.takedamage = ad_DAMAGE_NO;
		self.set (&qfields::takedamage, 0.0f);
		// self.touch = self.ad_touch2;
		self.set (&qfields::touch, self->ad_touch2);
		// self.nextthink = time + 0.1 + random()*0.2;
	}
	t0 = G->time + 0.100000001f;
	t1 = QI(qbi::random() * 0.200000003f);
	t0 = t0 + QF(t1);
	self.set (&qfields::nextthink, t0);
	// if (self.spawnflags & ad_FUNC_SKILLSTARTDIS) self.think = self.ad_estate_disable;
	if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		self.set (&qfields::think, self->ad_estate_disable);
		// };
		return;
	}
	// else if (self.spawnflags & ad_ENT_STARTOFF) self.think = self.ad_estate_off;
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		self.set (&qfields::think, self->ad_estate_off);
		// };
		return;
	}
	// else self.think = self.ad_estate_on;
	self.set (&qfields::think, self->ad_estate_on);
	// };
}

// ad/ad_func.qc:1255
void ad_func_bob_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bob_use, 4);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_on();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_on);
		// };
		return;
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) self.ad_estate = ad_ESTATE_ON;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		game::self ().set (&qfields::ad_estate, G->TRUE_);
		// };
		return;
	}
	// else self.ad_estate = ad_ESTATE_DISABLE;
	game::self ().set (&qfields::ad_estate, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
}

// ad/ad_func.qc:1267
void ad_func_bob_timer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bob_timer, 5);
	const Ent self = game::self ();
	int t0;
	glm::vec3 v0;
	// self.think = ad_func_bob_timer;
	self.set (&qfields::think, G->ad_func_bob_timer);
	// if (self.ad_bsporigin) self.nextthink = self.ltime + 0.1;
	if (self->ad_bsporigin != 0.0f)
	{
		self.set (&qfields::nextthink, self->ltime + 0.100000001f);
		// else self.nextthink = time + 0.1;
	}
	else
	{
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// if (self.ad_estate & ad_ESTATE_OFF) return;
	}
	if ((float)((int)self->ad_estate & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		return;
	}
	// if (self.ad_attack_timer < time) {
	if (self->ad_attack_timer < G->time)
	{
		// if (self.ad_estate & ad_ESTATE_DISABLE) {
		if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.ad_attack_timer = ad_LARGE_TIMER;
			self.set (&qfields::ad_attack_timer, G->ad_LARGE_TIMER);
			// self.lefty = -1;
			self.set (&qfields::lefty, -1.0f);
			// else {
			// self.ad_attack_timer = time + self.count;
		}
		else
		{
			self.set (&qfields::ad_attack_timer, G->time + self->count);
			// self.distance = time + (self.count * 0.5);
			self.set (&qfields::distance, G->time + (self->count * 0.5f));
			// self.lefty = 1 - self.lefty;
			self.set (&qfields::lefty, 1.0f - self->lefty);
			// if (self.lefty < 1) self.t_length = self.height;
			if (self->lefty < 1.0f)
			{
				self.set (&qfields::t_length, self->height);
				// else self.t_length = -self.height;
			}
			else
			{
				self.set (&qfields::t_length, 0.0f - self->height);
				// self.velocity = '0 0 0';
			}
		}
		self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.flags = 0;
		self.set (&qfields::flags, 0.0f);
	}
	// if (self.lefty != -1) {
	if (self->lefty != -1.0f)
	{
		// if (self.distance < time)
		if (self->distance < G->time)
		{
			// self.velocity = self.velocity * self.ad_waitmin2;
			v0 = self->velocity * self->ad_waitmin2;
			self.set (&qfields::velocity, v0);
			// };
			return;
		}
		// self.t_length = self.t_length * self.waitmin;
		t0 = QI(self->t_length * self->waitmin);
		self.set (&qfields::t_length, QF(t0));
		// self.velocity = self.velocity + (self.movedir * self.t_length);
		v0 = self->velocity + (self->movedir * self->t_length);
		self.set (&qfields::velocity, v0);
	}
	// };
}

// ad/ad_func.qc:1313
void ad_func_bob_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bob_on, 11);
	const Ent self = game::self ();
	float t0;
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	self.set (&qfields::spawnflags, t0);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// if (self.ad_bsporigin) {
	if (self->ad_bsporigin != 0.0f)
	{
		// if (self.spawnflags & ad_BOB_NONSOLID) {
		if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.movetype = ad_MOVETYPE_PUSH;
			self.set (&qfields::movetype, G->AID_PLASMA_);
			// self.solid = ad_SOLID_NOT;
			self.set (&qfields::solid, 0.0f);
			// else {
			// self.movetype = ad_MOVETYPE_PUSH;
		}
		else
		{
			self.set (&qfields::movetype, G->AID_PLASMA_);
			// self.solid = ad_SOLID_BSP;
			self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else {
			// self.movetype = ad_MOVETYPE_FLY;
		}
	}
	else
	{
		self.set (&qfields::movetype, G->AID_LAVA_NAILS_);
		// if (self.spawnflags & ad_BOB_COLLISION) self.solid = ad_SOLID_BBOX;
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			self.set (&qfields::solid, G->VR_ATT_DAGGER_);
			// else self.solid = ad_SOLID_NOT;
		}
		else
		{
			self.set (&qfields::solid, 0.0f);
			// self.flags = 0; // Reset any onground flags
		}
		self.set (&qfields::flags, 0.0f);
		// setmodel (self, self.mdl);
	}
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// setsize (self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, self->mins, self->maxs);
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
	// };
}

// ad/ad_func.qc:1347
void ad_func_bob_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bob_off, 9);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// };
}

// ad/ad_func.qc:1357
void ad_func_bob ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_bob, 5);
	int t0;
	// self.ad_classtype = ad_CT_FUNCBOB;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_FUNCBOB);
	// if (self.mdl == "") {
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		// self.ad_bsporigin = ad_TRUE;
		game::self ().set (&qfields::ad_bsporigin, G->TRUE_);
		// self.mdl = self.model;
		game::self ().set (&qfields::mdl, E(G->self)->model);
		// else {
		// self.ad_bsporigin = ad_FALSE;
	}
	else
	{
		game::self ().set (&qfields::ad_bsporigin, 0.0f);
		// self.modelindex = 0;
		game::self ().set (&qfields::modelindex, 0.0f);
		// self.model = "";
		game::self ().set (&qfields::model, game::Str (QSTR(53425, "")));
		// ad_SetMovedir ();
	}
	qc::ad_SetMovedir();
	// self.movedir = normalize(self.movedir);
	QSETV(OFS_RETURN, qbi::normalize(E(G->self)->movedir));
	QSETV3(G->self, fld::movedir, 520240, QV(OFS_RETURN));
	// if (self.height <=0) self.height = 8; // Direction intensity
	if (E(G->self)->height <= 0.0f)
	{
		game::self ().set (&qfields::height, 8.0f);
	}
	// if (self.count <1) self.count = 2;  // Direction switch timer
	if (E(G->self)->count < 1.0f)
	{
		game::self ().set (&qfields::count, 2.0f);
	}
	// if (self.waitmin <=0) self.waitmin = 1;   // Speed up
	if (E(G->self)->waitmin <= 0.0f)
	{
		game::self ().set (&qfields::waitmin, 1.0f);
	}
	// if (self.ad_waitmin2 <=0) self.ad_waitmin2 = 0.75; // Slow down
	if (E(G->self)->ad_waitmin2 <= 0.0f)
	{
		game::self ().set (&qfields::ad_waitmin2, 0.75f);
	}
	// if (self.delay < 0) self.delay = random() + random() + random();
	if (E(G->self)->delay < 0.0f)
	{
		t0 = QI(qbi::random());
		t0 = QI(QF(t0) + qbi::random());
		t0 = QI(QF(t0) + qbi::random());
		game::self ().set (&qfields::delay, QF(t0));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_bob_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_func_bob_on);
	// self.ad_estate_off = ad_func_bob_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_func_bob_off);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// else self.ad_estate_on();
	}
	else
	{
		QCALLD(E(G->self)->ad_estate_on);
		// self.think = ad_func_bob_timer;
	}
	game::self ().set (&qfields::think, G->ad_func_bob_timer);
	// self.nextthink = time + 0.1 + self.delay;
	t0 = QI((G->time + 0.100000001f) + E(G->self)->delay);
	game::self ().set (&qfields::nextthink, QF(t0));
	// };
}

// ad/ad_func.qc:1392
void ad_misc_bob ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_bob, 3);
	// if (self.mdl == "") self.mdl = ad_MODEL_BROKEN;
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		game::self ().set (&qfields::mdl, game::Str (G->ad_MODEL_BROKEN));
	}
	// precache_model(self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// ad_func_bob();
	qc::ad_func_bob();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_func_bmodelfade_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bmodelfade_think ();
	QCPP_DONEG();
}
void ad_func_bmodelfade_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bmodelfade_use ();
	QCPP_DONEG();
}
void ad_func_bmodelfade_setup ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_func_bmodelfade_setup ();
}
void ad_func_wall_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_wall_use ();
	QCPP_DONEG();
}
void ad_func_wall_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_wall_on ();
	QCPP_DONEG();
}
void ad_func_wall_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_wall_off ();
	QCPP_DONEG();
}
void ad_func_wall_aframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_wall_aframe ();
	QCPP_DONEG();
}
void ad_func_wall ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_wall ();
	QCPP_DONEG();
}
void ad_func_illusionary_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_illusionary_on ();
	QCPP_DONEG();
}
void ad_func_illusionary_aframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_illusionary_aframe ();
	QCPP_DONEG();
}
void ad_func_illusionary ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_illusionary ();
	QCPP_DONEG();
}
void ad_func_togglewall_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_togglewall_touch ();
	QCPP_DONEG();
}
void ad_func_togglewall_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_togglewall_use ();
	QCPP_DONEG();
}
void ad_func_togglewall_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_togglewall_on ();
	QCPP_DONEG();
}
void ad_func_togglewall_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_togglewall_off ();
	QCPP_DONEG();
}
void vr_twall_fx_think ()
{
	float *const qg = qcvm->globals;
	qc::vr_twall_fx_think ();
	QCPP_DONEG();
}
void vr_twall_fx ()
{
	float *const qg = qcvm->globals;
	qc::vr_twall_fx (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_func_togglewall ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_togglewall ();
	QCPP_DONEG();
}
void ad_func_episodegate_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_episodegate_touch ();
	QCPP_DONEG();
}
void ad_func_episodegate_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_episodegate_use ();
	QCPP_DONEG();
}
void ad_func_episodegate_aframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_episodegate_aframe ();
	QCPP_DONEG();
}
void ad_func_episodegate ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_episodegate ();
	QCPP_DONEG();
}
void ad_func_bossgate_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bossgate_use ();
	QCPP_DONEG();
}
void ad_func_bossgate_aframe ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bossgate_aframe ();
	QCPP_DONEG();
}
void ad_func_bossgate ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bossgate ();
	QCPP_DONEG();
}
void ad_func_laser_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_laser_touch ();
	QCPP_DONEG();
}
void ad_func_laser_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_laser_think ();
	QCPP_DONEG();
}
void ad_func_laser_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_laser_on ();
	QCPP_DONEG();
}
void ad_func_laser_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_laser_off ();
	QCPP_DONEG();
}
void ad_func_laser ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_laser ();
	QCPP_DONEG();
}
void ad_func_pillar_particles ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_pillar_particles ();
	QCPP_DONEG();
}
void ad_func_chaos_check ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_chaos_check ();
	QCPP_DONEG();
}
void ad_func_chaos_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_chaos_touch ();
	QCPP_DONEG();
}
void ad_func_skill_check ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_skill_check ();
	QCPP_DONEG();
}
void ad_func_skill_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_skill_touch ();
	QCPP_DONEG();
}
void ad_func_skill_killed ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_skill_killed ();
	QCPP_DONEG();
}
void ad_func_skill_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_skill_on ();
	QCPP_DONEG();
}
void ad_func_skill_finishmove ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_skill_finishmove ();
	QCPP_DONEG();
}
void ad_func_skill_startmove ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_skill_startmove ();
	QCPP_DONEG();
}
void ad_func_skill_disable ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_skill_disable ();
	QCPP_DONEG();
}
void ad_func_skill_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_skill_off ();
	QCPP_DONEG();
}
void ad_func_skill ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_skill ();
	QCPP_DONEG();
}
void ad_func_bob_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bob_use ();
	QCPP_DONEG();
}
void ad_func_bob_timer ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bob_timer ();
	QCPP_DONEG();
}
void ad_func_bob_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bob_on ();
	QCPP_DONEG();
}
void ad_func_bob_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bob_off ();
	QCPP_DONEG();
}
void ad_func_bob ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_bob ();
	QCPP_DONEG();
}
void ad_misc_bob ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_bob ();
	QCPP_DONEG();
}
} // namespace qct
