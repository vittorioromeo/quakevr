// ad_switchshad.cpp -- the game code of QuakeC's ad/ad_switchshad.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "gview/ad/ad_switchshad.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int ad_shad_str = 26015;
} // namespace g
namespace fld
{
constexpr int oldorigin = 13;
} // namespace fld
namespace qb
{
} // namespace qb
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
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a {55407}; // "a"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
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

// ad/ad_switchshad.qc:24
void ArrayGet_ad_shad_str (float __indexg)
{
	QCPP_ENTERF (24962);
	// string ad_shad_str[10];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 6.0f)
		{
			if (__indexg < 3.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::ad_shad_str);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::ad_shad_str + 1);
					return;
				}
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::ad_shad_str + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::ad_shad_str + 3);
				return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::ad_shad_str + 4);
				return;
			}
		}
		if (__indexg < 8.0f)
		{
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::ad_shad_str + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::ad_shad_str + 6);
				return;
			}
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::ad_shad_str + 7);
			return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG (g::ad_shad_str + 8);
			return;
		}
		if (__indexg < 10.0f)
		{
			QCPP_RETURNG (g::ad_shad_str + 9);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 10.0f));
	QCPP_RETURNG (g::ad_shad_str + 9);
	return;
}


// ad/ad_switchshad.qc:33
void ad_switch_shadow_setuparray ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_switch_shadow_setuparray);
	// ad_shad_str[0] = "a";  ad_shad_str[1] = "c"; // Missing B
	G->ad_shad_str[0] = qstr::a.id ();
	G->ad_shad_str[1] = qstr::c.id ();
	// ad_shad_str[2] = "d";  ad_shad_str[3] = "e";
	G->ad_shad_str[2] = qstr::d.id ();
	G->ad_shad_str[3] = qstr::e.id ();
	// ad_shad_str[4] = "f";  ad_shad_str[5] = "h"; // Missing G
	G->ad_shad_str[4] = qstr::f.id ();
	G->ad_shad_str[5] = qstr::h.id ();
	// ad_shad_str[6] = "i";  ad_shad_str[7] = "j";
	G->ad_shad_str[6] = qstr::i.id ();
	G->ad_shad_str[7] = qstr::j.id ();
	// ad_shad_str[8] = "k";  ad_shad_str[9] = "m"; // Missing L
	G->ad_shad_str[8] = qstr::k.id ();
	G->ad_shad_str[9] = qstr::m.id ();
	// };
}

// ad/ad_switchshad.qc:45
void ad_switch_shadow_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_switch_shadow_on);
	// if (self.ad_switchshadstyle < 1) return;
	if (self->ad_switchshadstyle < 1.0f)
	{
		return;
	}
	// lightstyle(self.ad_switchshadstyle, ad_shad_str[ad_SWITCH_ARRAY_OFF]);
	bi::lightstyle (self->ad_switchshadstyle, Str (G->ad_shad_str[0]));
	// };
}

// ad/ad_switchshad.qc:54
void ad_switch_shadow_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_switch_shadow_off);
	// if (self.ad_switchshadstyle < 1) return;
	if (self->ad_switchshadstyle < 1.0f)
	{
		return;
	}
	// lightstyle(self.ad_switchshadstyle, ad_shad_str[ad_SWITCH_ARRAY_ON]);
	bi::lightstyle (self->ad_switchshadstyle, Str (G->ad_shad_str[9]));
	// };
}

// ad/ad_switchshad.qc:86
void ad_func_shadow_controller ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_shadow_controller);
	int t1;
	// self.think = ad_func_shadow_controller;
	game::self ().set (&qfields::think, G->ad_func_shadow_controller);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// if (self.ad_estate != self.owner.ad_estate) {
	if (E (G->self)->ad_estate != E (E (G->self)->owner)->ad_estate)
	{
		// self.ad_estate = self.owner.ad_estate;
		game::self ().set (&qfields::ad_estate, E (E (G->self)->owner)->ad_estate);
	}
	// if (self.state != 0) {
	if (E (G->self)->state != 0.0f)
	{
		// self.owner.count = self.owner.count + self.lip;
		t1 = QI (E (E (G->self)->owner)->count + E (G->self)->lip);
		Ent (E (G->self)->owner).set (&qfields::count, QF (t1));
		// if (self.owner.count <= ad_SWITCH_ARRAY_OFF) {
		if (E (E (G->self)->owner)->count <= G->cVR_OffHand)
		{
			// self.owner.count = ad_SWITCH_ARRAY_OFF;
			Ent (E (G->self)->owner).set (&qfields::count, 0.0f);
			// self.state = 0;
			game::self ().set (&qfields::state, 0.0f);
			// else if (self.owner.count >= ad_SWITCH_ARRAY_ON) {
		}
		else if (E (E (G->self)->owner)->count >= G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			// self.owner.count = ad_SWITCH_ARRAY_ON;
			Ent (E (G->self)->owner).set (&qfields::count, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
			// self.state = 0;
			game::self ().set (&qfields::state, 0.0f);
		}
		// ad_tself = self;
		// self = self.owner;
		const SelfScope selfScope (E (G->self)->owner);
		// lightstyle(self.ad_switchshadstyle, ad_shad_str[self.count]);
		qc::ArrayGet_ad_shad_str (E (G->self)->count);
		bi::lightstyle (E (G->self)->ad_switchshadstyle, Str (QI (F (OFS_RETURN))));
		// self = ad_tself;
	}
	// };
}

// ad/ad_switchshad.qc:120
void ad_func_shadow_setup_controller (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_shadow_setup_controller);
	// self.ad_switchfader = spawn();
	self.set (&qfields::ad_switchfader, bi::spawn ());
	// self.ad_switchfader.ad_classtype = ad_CT_CONTROL;
	self->ad_switchfader.set (&qfields::ad_classtype, G->MIN_CHARMER_DISTANCE_);
	// self.ad_switchfader.owner = self;
	self->ad_switchfader.set (&qfields::owner, self);
	// self.ad_switchfader.movetype = ad_MOVETYPE_NONE;
	self->ad_switchfader.set (&qfields::movetype, 0.0f);
	// self.ad_switchfader.solid = ad_SOLID_NOT;
	self->ad_switchfader.set (&qfields::solid, 0.0f);
	// setorigin(self.ad_switchfader, self.oldorigin);
	bi::setorigin (self->ad_switchfader, self->oldorigin);
	// setsize (self.ad_switchfader, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (self->ad_switchfader, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_switchfader.state = 0;
	self->ad_switchfader.set (&qfields::state, 0.0f);
	// self.ad_switchfader.think = ad_func_shadow_controller;
	self->ad_switchfader.set (&qfields::think, G->ad_func_shadow_controller);
	// self.ad_switchfader.nextthink = time + 0.1;
	self->ad_switchfader.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_switchshad.qc:138
void ad_func_shadow_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_shadow_on);
	float t0;
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	self.set (&qfields::spawnflags, t0);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// if (self.speed == ad_FALSE) ad_switch_shadow_on();
	if (self->speed == G->cVR_OffHand)
	{
		qc::ad_switch_shadow_on (self);
	}
	// };
}

// ad/ad_switchshad.qc:150
void ad_func_shadow_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_shadow_off);
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// if (self.speed == ad_FALSE) ad_switch_shadow_off();
	if (self->speed == G->cVR_OffHand)
	{
		qc::ad_switch_shadow_off (self);
	}
	// };
}

// ad/ad_switchshad.qc:159
void ad_func_shadow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_shadow);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_FUNCSHADOW;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_FUNCSHADOW);
	// self.ad_bsporigin = ad_TRUE;
	game::self ().set (&qfields::ad_bsporigin, G->TRUE_);
	// self.angles = '0 0 0';
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.mdl = self.model;
	game::self ().set (&qfields::mdl, E (G->self)->model);
	// setmodel (self, self.mdl);
	bi::setmodel (G->self, E (G->self)->mdl);
	// self.oldorigin = ad_bmodel_origin(self);
	QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
	QSETV3 (G->self, fld::oldorigin, 459410, QV (OFS_RETURN));
	// if (self.ad_switchshadstyle == 0) {
	if (E (G->self)->ad_switchshadstyle == 0.0f)
	{
		// dprint("\b[FUNC_SHADOW]\b Missing _switchableshadow entity key!!!\n");
		bi::dprint (qstr::missing_switchableshadow_entity_key_nl);
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (E (G->self)->oldorigin, G->cVR_OffHand);
		// setmodel (self, "");
		bi::setmodel (G->self, qstr::empty);
		// return;
		return;
	}
	// self.movetype = ad_MOVETYPE_NONE;
	game::self ().set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// setmodel (self, "");
	bi::setmodel (G->self, qstr::empty);
	// if (self.spawnflags & ad_FUNC_SHADOW_FADING) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.speed <= 0) self.speed = 1;
		if (E (G->self)->speed <= 0.0f)
		{
			game::self ().set (&qfields::speed, 1.0f);
		}
		// ad_func_shadow_setup_controller();
		qc::ad_func_shadow_setup_controller (game::self ());
		// else self.speed = 0;
	}
	else
	{
		game::self ().set (&qfields::speed, 0.0f);
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_shadow_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_func_shadow_on);
	// self.ad_estate_off = ad_func_shadow_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_func_shadow_off);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		// };
		return;
	}
	// else self.ad_estate_on();
	QCALLD (E (G->self)->ad_estate_on);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_ad_shad_str ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ad_shad_str (F (OFS_PARM0));
}
void ad_switch_shadow_setuparray ()
{
	float* const qg = qcvm->globals;
	qc::ad_switch_shadow_setuparray ();
	QCPP_DONEG ();
}
void ad_switch_shadow_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_switch_shadow_on (game::self ());
	QCPP_DONEG ();
}
void ad_switch_shadow_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_switch_shadow_off (game::self ());
	QCPP_DONEG ();
}
void ad_func_shadow_controller ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_shadow_controller ();
	QCPP_DONEG ();
}
void ad_func_shadow_setup_controller ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_shadow_setup_controller (game::self ());
	QCPP_DONEG ();
}
void ad_func_shadow_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_shadow_on (game::self ());
	QCPP_DONEG ();
}
void ad_func_shadow_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_shadow_off (game::self ());
	QCPP_DONEG ();
}
void ad_func_shadow ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_shadow ();
	QCPP_DONEG ();
}
} // namespace qct
