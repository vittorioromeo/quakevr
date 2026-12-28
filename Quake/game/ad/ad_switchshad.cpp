// ad_switchshad.cpp -- the game code of QuakeC's ad/ad_switchshad.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "gview/ad/ad_switchshad.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int oldorigin = 13;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_switch_shadow_setuparray = 10016;
constexpr int ad_switch_shadow_on = 10017;
constexpr int ad_switch_shadow_off = 10018;
constexpr int ad_func_shadow_controller = 10019;
constexpr int ad_func_shadow_setup_controller = 10020;
constexpr int ad_func_shadow_on = 10021;
constexpr int ad_func_shadow_off = 10022;
constexpr int ad_func_shadow = 10023;
constexpr int ad_entity_state_use = 9790;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a {55407}; // "a"
constexpr game::StrImm c {55409}; // "c"
constexpr game::StrImm d {55410}; // "d"
constexpr game::StrImm e {55411}; // "e"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm f {55412}; // "f"
constexpr game::StrImm h {55414}; // "h"
constexpr game::StrImm i {55415}; // "i"
constexpr game::StrImm j {55416}; // "j"
constexpr game::StrImm k {55417}; // "k"
constexpr game::StrImm m {55419}; // "m"
constexpr game::StrImm missing_switchableshadow_entity_key_nl {67448}; // "............. Missing _switchableshadow entity key!!!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// ad/ad_switchshad.qc:33
void ad_switch_shadow_setuparray ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_switch_shadow_setuparray);
	// Missing B
	G->ad_shad_str[0] = qstr::a.id ();
	G->ad_shad_str[1] = qstr::c.id ();
	G->ad_shad_str[2] = qstr::d.id ();
	G->ad_shad_str[3] = qstr::e.id ();
	// Missing G
	G->ad_shad_str[4] = qstr::f.id ();
	G->ad_shad_str[5] = qstr::h.id ();
	G->ad_shad_str[6] = qstr::i.id ();
	G->ad_shad_str[7] = qstr::j.id ();
	// Missing L
	G->ad_shad_str[8] = qstr::k.id ();
	G->ad_shad_str[9] = qstr::m.id ();
}

// ad/ad_switchshad.qc:45
void ad_switch_shadow_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_switch_shadow_on);
	if (self->ad_switchshadstyle < 1.0f)
	{
		return;
	}
	// lightstyle(self.ad_switchshadstyle, ad_shad_str[ad_SWITCH_ARRAY_OFF]);
	bi::lightstyle (self->ad_switchshadstyle, Str (G->ad_shad_str[0]));
}

// ad/ad_switchshad.qc:54
void ad_switch_shadow_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_switch_shadow_off);
	if (self->ad_switchshadstyle < 1.0f)
	{
		return;
	}
	// lightstyle(self.ad_switchshadstyle, ad_shad_str[ad_SWITCH_ARRAY_ON]);
	bi::lightstyle (self->ad_switchshadstyle, Str (G->ad_shad_str[9]));
}

// ad/ad_switchshad.qc:86
void ad_func_shadow_controller ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_shadow_controller);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_func_shadow_controller));
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	if (E (G->self)->ad_estate != E (E (G->self)->owner)->ad_estate)
	{
		game::self ().set (&qfields::ad_estate, E (E (G->self)->owner)->ad_estate);
	}
	if (E (G->self)->state != 0.0f)
	{
		Ent (E (G->self)->owner).set (&qfields::count, E (E (G->self)->owner)->count + E (G->self)->lip);
		if (E (E (G->self)->owner)->count <= qk::ad_SWITCH_ARRAY_OFF)
		{
			Ent (E (G->self)->owner).set (&qfields::count, qk::ad_SWITCH_ARRAY_OFF);
			game::self ().set (&qfields::state, 0.0f);
		}
		else if (E (E (G->self)->owner)->count >= qk::ad_SWITCH_ARRAY_ON)
		{
			Ent (E (G->self)->owner).set (&qfields::count, qk::ad_SWITCH_ARRAY_ON);
			game::self ().set (&qfields::state, 0.0f);
		}
		const SelfScope selfScope (E (G->self)->owner);
		int t90 = game::at (G->ad_shad_str, E (G->self)->count);
		bi::lightstyle (E (G->self)->ad_switchshadstyle, Str (t90));
	}
}

// ad/ad_switchshad.qc:120
void ad_func_shadow_setup_controller (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_shadow_setup_controller);
	self.set (&qfields::ad_switchfader, bi::spawn ());
	self->ad_switchfader.set (&qfields::ad_classtype, qk::ad_CT_CONTROL);
	self->ad_switchfader.set (&qfields::owner, self);
	self->ad_switchfader.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self->ad_switchfader.set (&qfields::solid, qk::SOLID_NOT);
	bi::setorigin (self->ad_switchfader, self->oldorigin);
	bi::setsize (self->ad_switchfader, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	self->ad_switchfader.set (&qfields::state, 0.0f);
	self->ad_switchfader.set (&qfields::think, game::Fn (fnum::ad_func_shadow_controller));
	self->ad_switchfader.set (&qfields::nextthink, G->time + 0.100000001f);
}

// ad/ad_switchshad.qc:138
void ad_func_shadow_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_shadow_on);
	self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_ENT_STARTOFF));
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	if (self->speed == 0.0f)
	{
		qc::ad_switch_shadow_on (self);
	}
}

// ad/ad_switchshad.qc:150
void ad_func_shadow_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_shadow_off);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	if (self->speed == 0.0f)
	{
		qc::ad_switch_shadow_off (self);
	}
}

// ad/ad_switchshad.qc:159
void ad_func_shadow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_shadow);
	// Check for bmodel errors
	if (qc::ad_check_bmodel_keys (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_FUNCSHADOW);
	game::self ().set (&qfields::ad_bsporigin, 1.0f);
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::mdl, E (G->self)->model);
	bi::setmodel (G->self, E (G->self)->mdl);
	QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
	QSETV3 (G->self, fld::oldorigin, 459410, QV (OFS_RETURN));
	if (E (G->self)->ad_switchshadstyle == 0.0f)
	{
		bi::dprint (qstr::missing_switchableshadow_entity_key_nl);
		qc::ad_spawn_marker (E (G->self)->oldorigin, qk::ad_SPNMARK_YELLOW);
		bi::setmodel (G->self, qstr::empty);
		return;
	}
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	bi::setmodel (G->self, qstr::empty);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_FUNC_SHADOW_FADING) != 0.0f)
	{
		if (E (G->self)->speed <= 0.0f)
		{
			game::self ().set (&qfields::speed, 1.0f);
		}
		qc::ad_func_shadow_setup_controller (game::self ());
	}
	else
	{
		game::self ().set (&qfields::speed, 0.0f);
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_func_shadow_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_func_shadow_off));
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_STARTOFF) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		return;
	}
	QCALLD (E (G->self)->ad_estate_on);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
