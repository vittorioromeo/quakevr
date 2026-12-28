// honey_endcam.cpp -- the game code of QuakeC's honey_endcam.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/honey_endcam.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int pos1_x = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int info_endcam = 8303;
constexpr int clear_idlescale = 8304;
constexpr int reset_idlescale = 8305;
constexpr int endcam_done = 8306;
constexpr int endcam_cutscene = 8307;
constexpr int execute_endcam = 8308;
constexpr int endcam_muzak_start = 8309;
constexpr int endcam_muzak = 8310;
constexpr int func_slide_think = 8311;
constexpr int func_slide_done = 8312;
constexpr int func_slide = 8313;
constexpr int func_slide_repeating_think_first = 8314;
constexpr int func_slide_repeating_think = 8315;
constexpr int func_slide_repeating_done = 8316;
constexpr int func_slide_repeating = 8317;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm honey_muzak4_wav {62813}; // "honey/muzak4.wav"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm nl_v_ipitch_level {62812}; // "\nv_ipitch_level "
constexpr game::StrImm nl_v_iroll_level {62811}; // "\nv_iroll_level "
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm start {54065}; // "start"
constexpr game::StrImm v_iyaw_level {62810}; // "v_iyaw_level "
constexpr game::StrImm v_iyaw_level_0_nl_v {62809}; // "v_iyaw_level 0\nv_iroll_level 0\nv_ipitch_level 0\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// honey_endcam.qc:14
void info_endcam (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_endcam);
	G->endcam = self;
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 180.0f);
	}
	self.set (&qfields::think, game::Fn (fnum::execute_endcam));
	self.set (&qfields::nextthink, 2.0f);
}

// honey_endcam.qc:23
void clear_idlescale ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::clear_idlescale);
	QSETF (G->endcam, fld::pos1_x, 394830, qbi::cvar_hget (G->cvarh_v_iyaw_level));
	QSETF (G->endcam, fld::pos1_y, 394834, qbi::cvar_hget (G->cvarh_v_iroll_level));
	QSETF (G->endcam, fld::pos1_z, 394838, qbi::cvar_hget (G->cvarh_v_ipitch_level));
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && (p != G->world.ofs ()))
	{
		qc::stuffcmd (Ent (p), qstr::v_iyaw_level_0_nl_v);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}

// honey_endcam.qc:38
void reset_idlescale ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::reset_idlescale);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && (p != G->world.ofs ()))
	{
		qc::stuffcmd (Ent (p), qstr::v_iyaw_level);
		qc::stuffcmd_float (Ent (p), E (G->endcam)->pos1.x);
		qc::stuffcmd (Ent (p), qstr::nl_v_iroll_level);
		qc::stuffcmd_float (Ent (p), E (G->endcam)->pos1.y);
		qc::stuffcmd (Ent (p), qstr::nl_v_ipitch_level);
		qc::stuffcmd_float (Ent (p), E (G->endcam)->pos1.z);
		qc::stuffcmd (Ent (p), qstr::nl);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}

// honey_endcam.qc:56
void endcam_done ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::endcam_done);
	qc::reset_idlescale ();
	if (QCPP_SNOT (G->nextmap))
	{
		if (QI (QCPP_SNE (E (G->endcam)->map, I (616))))
		{
			G->nextmap = E (G->endcam)->map;
		}
		else
		{
			G->nextmap = qstr::start;
		}
	}
	qc::GotoNextMap ();
}

// honey_endcam.qc:71
void endcam_cutscene ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::endcam_cutscene);
	G->other = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
	while (frame.turn () && (G->other != G->world))
	{
		G->other.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		glm::vec3 v0 = E (G->endcam)->mangle;
		G->other.set (&qfields::v_angle, v0);
		G->other.set (&qfields::angles, v0);
		// turn this way immediately
		G->other.set (&qfields::fixangle, 1.0f);
		G->other.set (&qfields::nextthink, G->time + 0.5f);
		G->other.set (&qfields::takedamage, qk::DAMAGE_NO);
		G->other.set (&qfields::solid, qk::SOLID_NOT);
		G->other.set (&qfields::movetype, qk::MOVETYPE_NONE);
		G->other.set (&qfields::weaponmodel, qstr::empty);
		G->other.set (&qfields::modelindex, 0.0f);
		bi::setorigin (G->other, E (G->endcam)->origin);
		G->other = Ent (bi::find (G->other, fld::classname, qstr::player).ofs ());
	}
	qc::WriteByte (to::everyone (), qk::SVC_CUTSCENE);
	qc::WriteString (to::everyone (), qstr::empty);
}

// honey_endcam.qc:96
void execute_endcam ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::execute_endcam);
	qc::clear_idlescale ();
	qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
	qc::WriteByte (to::everyone (), 0.0f);
	qc::WriteByte (to::everyone (), 0.0f);
	G->other = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
	while (frame.turn () && (G->other != G->world))
	{
		G->other.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
		G->other = Ent (bi::find (G->other, fld::classname, qstr::player).ofs ());
	}
	qc::SUB_DoLater (game::Fn (fnum::endcam_cutscene), 0.0f);
	qc::SUB_Activate (G->endcam);
	G->endcam.set (&qfields::think, game::Fn (fnum::endcam_done));
	G->endcam.set (&qfields::nextthink, G->time + E (G->endcam)->wait);
}

// honey_endcam.qc:128
void endcam_muzak_start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::endcam_muzak_start);
	qc::sound (self, qk::CHAN_VOICE, qstr::honey_muzak4_wav, 1.0f, qk::ATTN_NONE);
}

/*QUAKED endcam_muzak (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// honey_endcam.qc:135
void endcam_muzak (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::endcam_muzak);
	bi::precache_sound (qstr::honey_muzak4_wav);
	if (QI (QCPP_SNE (self->targetname, I (616))))
	{
		self.set (&qfields::use, game::Fn (fnum::endcam_muzak_start));
		return;
	}
	qc::endcam_muzak_start (self);
}

// honey_endcam.qc:152
void func_slide_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide_think);
	glm::vec3 tdest = self->origin + self->movedir;
	qc::SUB_CalcMove (self, tdest, self->speed, game::Fn (fnum::func_slide_done));
}

// honey_endcam.qc:159
void func_slide_done ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide_done);
	const Ent self = game::self ();
	if (self->cnt != 0.0f)
	{
		self.set (&qfields::cnt, self->cnt - 1.0f);
		self.set (&qfields::think, game::Fn (fnum::func_slide_think));
		self.set (&qfields::nextthink, self->ltime + self->wait);
		if (self->cnt == 3.0f)
		{
			// lol
			self.set (&qfields::nextthink, self->ltime + 0.200000003f);
			return;
		}
		if (!(self->cnt == 1.0f))
		{
			return;
		}
		// heh :)
		self.set (&qfields::nextthink, self->ltime + 4.19999981f);
		return;
	}
	qc::SUB_UseTargets ();
	qc::SUB_Remove (self);
}

/*QUAKED func_slide (0.3 0.1 0.6) (? ? ?) (? ? ?)
*/
// honey_endcam.qc:178
void func_slide (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	bi::setorigin (self, self->origin);
	bi::setmodel (self, self->model);
	if (qvnot (self->movedir))
	{
		self.set (&qfields::movedir, glm::vec3 (128.0f, 0.0f, 0.0f));
	}
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 512.0f);
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 3.0f);
	}
	if (!QI (self->cnt))
	{
		self.set (&qfields::cnt, 20.0f);
	}
	self.set (&qfields::use, game::Fn (fnum::func_slide_think));
}

// honey_endcam.qc:202
void func_slide_repeating_think_first (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide_repeating_think_first);
	QSETV3 (self, fld::pos1_x, 395074, self->origin);
	self.set (&qfields::pos2, self->pos1 + self->movedir);
	QSETV3 (self->enemy, fld::pos1_x, 395083, self->pos1);
	self->enemy.set (&qfields::pos2, self->pos2);
	if (self->delay != 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::func_slide_repeating_think));
		self.set (&qfields::nextthink, self->ltime + self->delay);
		return;
	}
	qc::func_slide_repeating_think (self);
}

// honey_endcam.qc:219
void func_slide_repeating_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide_repeating_think);
	QSETV (OFS_PARM1, self->pos1);
	I (OFS_PARM0) = self.ofs ();
	QCPP_BUILTIN (395104, 2, 3); // setorigin
	qc::SUB_CalcMove (self, self->pos2, 128.0f, game::Fn (fnum::func_slide_repeating_done));
}

// honey_endcam.qc:225
void func_slide_repeating_done ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide_repeating_done);
	int oself = G->self.ofs ();
	if (E (G->self)->enemy)
	{
		G->self = E (G->self)->enemy;
	}
	else if (E (G->self)->owner)
	{
		G->self = E (G->self)->owner;
	}
	qc::func_slide_repeating_think (game::self ());
	G->self = Ent (oself);
}

/*QUAKED func_slide_repeating (0.3 0.1 0.6) (? ? ?) (? ? ?)
*/
// honey_endcam.qc:245
void func_slide_repeating (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide_repeating);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	glm::vec3 org = self->origin + self->pos1;
	bi::setorigin (self, org);
	bi::setmodel (self, self->model);
	if (qvnot (self->movedir))
	{
		self.set (&qfields::movedir, glm::vec3 (128.0f, 0.0f, 128.0f));
	}
	self.set (&qfields::use, game::Fn (fnum::func_slide_repeating_think_first));
	self.set (&qfields::enemy, bi::spawn ());
	self->enemy.set (&qfields::owner, self);
	bi::setorigin (self->enemy, org);
	bi::setmodel (self->enemy, self->model);
	self->enemy.set (&qfields::movedir, self->movedir);
	self->enemy.set (&qfields::speed, self->speed);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
