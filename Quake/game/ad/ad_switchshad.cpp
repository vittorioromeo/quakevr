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
constexpr int sprintf = 65;
constexpr int error = 9;
constexpr int lightstyle = 31;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int setmodel = 4;
constexpr int dprint = 22;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_switchshad.qc:24
void ArrayGet_ad_shad_str (float __indexg)
{
	QCPP_ENTERF(24962, 2);
	// string ad_shad_str[10];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 6.0f)
		{
			if (__indexg < 3.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG(g::ad_shad_str); return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG(g::ad_shad_str + 1); return;
				}
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::ad_shad_str + 2); return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::ad_shad_str + 3); return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG(g::ad_shad_str + 4); return;
			}
		}
		if (__indexg < 8.0f)
		{
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG(g::ad_shad_str + 5); return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG(g::ad_shad_str + 6); return;
			}
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG(g::ad_shad_str + 7); return;
		}
		if (__indexg < 9.0f)
		{
			QCPP_RETURNG(g::ad_shad_str + 8); return;
		}
		if (__indexg < 10.0f)
		{
			QCPP_RETURNG(g::ad_shad_str + 9); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 10.0f));
	QCPP_RETURNG(g::ad_shad_str + 9); return;
}


// ad/ad_switchshad.qc:33
void ad_switch_shadow_setuparray ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_switch_shadow_setuparray, 11);
	// ad_shad_str[0] = "a";  ad_shad_str[1] = "c"; // Missing B
	G->ad_shad_str[0] = QSTR(55407, "a");
	G->ad_shad_str[1] = QSTR(55409, "c");
	// ad_shad_str[2] = "d";  ad_shad_str[3] = "e";
	G->ad_shad_str[2] = QSTR(55410, "d");
	G->ad_shad_str[3] = QSTR(55411, "e");
	// ad_shad_str[4] = "f";  ad_shad_str[5] = "h"; // Missing G
	G->ad_shad_str[4] = QSTR(55412, "f");
	G->ad_shad_str[5] = QSTR(55414, "h");
	// ad_shad_str[6] = "i";  ad_shad_str[7] = "j";
	G->ad_shad_str[6] = QSTR(55415, "i");
	G->ad_shad_str[7] = QSTR(55416, "j");
	// ad_shad_str[8] = "k";  ad_shad_str[9] = "m"; // Missing L
	G->ad_shad_str[8] = QSTR(55417, "k");
	G->ad_shad_str[9] = QSTR(55419, "m");
	// };
}

// ad/ad_switchshad.qc:45
void ad_switch_shadow_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_switch_shadow_on, 3);
	const Ent self = game::self ();
	// if (self.ad_switchshadstyle < 1) return;
	if (self->ad_switchshadstyle < 1.0f)
	{
		return;
	}
	// lightstyle(self.ad_switchshadstyle, ad_shad_str[ad_SWITCH_ARRAY_OFF]);
	QBUILTIN(qb::lightstyle, self->ad_switchshadstyle, G->ad_shad_str[0]);
	// };
}

// ad/ad_switchshad.qc:54
void ad_switch_shadow_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_switch_shadow_off, 3);
	const Ent self = game::self ();
	// if (self.ad_switchshadstyle < 1) return;
	if (self->ad_switchshadstyle < 1.0f)
	{
		return;
	}
	// lightstyle(self.ad_switchshadstyle, ad_shad_str[ad_SWITCH_ARRAY_ON]);
	QBUILTIN(qb::lightstyle, self->ad_switchshadstyle, G->ad_shad_str[9]);
	// };
}

// ad/ad_switchshad.qc:86
void ad_func_shadow_controller ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_shadow_controller, 10);
	int ad_tself, t1;
	// self.think = ad_func_shadow_controller;
	game::self ().set (&qfields::think, G->ad_func_shadow_controller);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// if (self.ad_estate != self.owner.ad_estate) {
	if (E(G->self)->ad_estate != E(E(G->self)->owner)->ad_estate)
	{
		// self.ad_estate = self.owner.ad_estate;
		game::self ().set (&qfields::ad_estate, E(E(G->self)->owner)->ad_estate);
	}
	// if (self.state != 0) {
	if (E(G->self)->state != 0.0f)
	{
		// self.owner.count = self.owner.count + self.lip;
		t1 = QI(E(E(G->self)->owner)->count + E(G->self)->lip);
		Ent (E(G->self)->owner).set (&qfields::count, QF(t1));
		// if (self.owner.count <= ad_SWITCH_ARRAY_OFF) {
		if (E(E(G->self)->owner)->count <= G->cVR_OffHand)
		{
			// self.owner.count = ad_SWITCH_ARRAY_OFF;
			Ent (E(G->self)->owner).set (&qfields::count, 0.0f);
			// self.state = 0;
			game::self ().set (&qfields::state, 0.0f);
			// else if (self.owner.count >= ad_SWITCH_ARRAY_ON) {
		}
		else if (E(E(G->self)->owner)->count >= G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			// self.owner.count = ad_SWITCH_ARRAY_ON;
			Ent (E(G->self)->owner).set (&qfields::count, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
			// self.state = 0;
			game::self ().set (&qfields::state, 0.0f);
		}
		// ad_tself = self;
		ad_tself = G->self.ofs ();
		// self = self.owner;
		G->self = E(G->self)->owner;
		// lightstyle(self.ad_switchshadstyle, ad_shad_str[self.count]);
		qc::ArrayGet_ad_shad_str(E(G->self)->count);
		QBUILTIN(qb::lightstyle, E(G->self)->ad_switchshadstyle, F(OFS_RETURN));
		// self = ad_tself;
		G->self = Ent (ad_tself);
	}
	// };
}

// ad/ad_switchshad.qc:120
void ad_func_shadow_setup_controller ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_shadow_setup_controller, 1);
	const Ent self = game::self ();
	// self.ad_switchfader = spawn();
	QBUILTIN(qb::spawn);
	self.set (&qfields::ad_switchfader, Ent (I(OFS_RETURN)));
	// self.ad_switchfader.ad_classtype = ad_CT_CONTROL;
	Ent (self->ad_switchfader).set (&qfields::ad_classtype, G->MIN_CHARMER_DISTANCE_);
	// self.ad_switchfader.owner = self;
	Ent (self->ad_switchfader).set (&qfields::owner, G->self);
	// self.ad_switchfader.movetype = ad_MOVETYPE_NONE;
	Ent (self->ad_switchfader).set (&qfields::movetype, 0.0f);
	// self.ad_switchfader.solid = ad_SOLID_NOT;
	Ent (self->ad_switchfader).set (&qfields::solid, 0.0f);
	// setorigin(self.ad_switchfader, self.oldorigin);
	QBUILTIN(qb::setorigin, self->ad_switchfader.bits (), self->oldorigin);
	// setsize (self.ad_switchfader, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, self->ad_switchfader.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_switchfader.state = 0;
	Ent (self->ad_switchfader).set (&qfields::state, 0.0f);
	// self.ad_switchfader.think = ad_func_shadow_controller;
	Ent (self->ad_switchfader).set (&qfields::think, G->ad_func_shadow_controller);
	// self.ad_switchfader.nextthink = time + 0.1;
	Ent (self->ad_switchfader).set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_switchshad.qc:138
void ad_func_shadow_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_shadow_on, 11);
	const Ent self = game::self ();
	float t0;
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	self.set (&qfields::spawnflags, t0);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// if (self.speed == ad_FALSE) ad_switch_shadow_on();
	if (self->speed == G->cVR_OffHand)
	{
		qc::ad_switch_shadow_on();
	}
	// };
}

// ad/ad_switchshad.qc:150
void ad_func_shadow_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_shadow_off, 5);
	const Ent self = game::self ();
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// if (self.speed == ad_FALSE) ad_switch_shadow_off();
	if (self->speed == G->cVR_OffHand)
	{
		qc::ad_switch_shadow_off();
	}
	// };
}

// ad/ad_switchshad.qc:159
void ad_func_shadow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_shadow, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_FUNCSHADOW;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_FUNCSHADOW);
	// self.ad_bsporigin = ad_TRUE;
	game::self ().set (&qfields::ad_bsporigin, G->TRUE_);
	// self.angles = '0 0 0';
	game::self ().set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.mdl = self.model;
	game::self ().set (&qfields::mdl, E(G->self)->model);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, E(G->self)->mdl.bits ());
	// self.oldorigin = ad_bmodel_origin(self);
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self.ofs ()));
	QSETV3(G->self, fld::oldorigin, 459410, QV(OFS_RETURN));
	// if (self.ad_switchshadstyle == 0) {
	if (E(G->self)->ad_switchshadstyle == 0.0f)
	{
		// dprint("\b[FUNC_SHADOW]\b Missing _switchableshadow entity key!!!\n");
		QBUILTIN(qb::dprint, QSTR(67448, "............. Missing _switchableshadow entity key!!!\n"));
		// ad_spawn_marker(self.oldorigin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->oldorigin, G->cVR_OffHand);
		// setmodel (self, "");
		QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
		// return;
		return;
	}
	// self.movetype = ad_MOVETYPE_NONE;
	game::self ().set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// if (self.spawnflags & ad_FUNC_SHADOW_FADING) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.speed <= 0) self.speed = 1;
		if (E(G->self)->speed <= 0.0f)
		{
			game::self ().set (&qfields::speed, 1.0f);
		}
		// ad_func_shadow_setup_controller();
		qc::ad_func_shadow_setup_controller();
		// else self.speed = 0;
	}
	else
	{
		game::self ().set (&qfields::speed, 0.0f);
		// if (self.targetname != "") self.use = ad_entity_state_use;
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_shadow_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_func_shadow_on);
	// self.ad_estate_off = ad_func_shadow_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_func_shadow_off);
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
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_ad_shad_str ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_ad_shad_str (F(OFS_PARM0));
}
void ad_switch_shadow_setuparray ()
{
	float *const qg = qcvm->globals;
	qc::ad_switch_shadow_setuparray ();
	QCPP_DONEG();
}
void ad_switch_shadow_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_switch_shadow_on ();
	QCPP_DONEG();
}
void ad_switch_shadow_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_switch_shadow_off ();
	QCPP_DONEG();
}
void ad_func_shadow_controller ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_shadow_controller ();
	QCPP_DONEG();
}
void ad_func_shadow_setup_controller ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_shadow_setup_controller ();
	QCPP_DONEG();
}
void ad_func_shadow_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_shadow_on ();
	QCPP_DONEG();
}
void ad_func_shadow_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_shadow_off ();
	QCPP_DONEG();
}
void ad_func_shadow ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_shadow ();
	QCPP_DONEG();
}
} // namespace qct
