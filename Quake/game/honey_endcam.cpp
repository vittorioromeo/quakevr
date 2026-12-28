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
namespace g
{
} // namespace g
namespace fld
{
constexpr int pos1_x = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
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
	// endcam = self;
	G->endcam = self;
	// if(!self.wait) self.wait = 180;
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 180.0f);
	}
	// self.think = execute_endcam;
	self.set (&qfields::think, G->execute_endcam);
	// self.nextthink = 2;
	self.set (&qfields::nextthink, 2.0f);
	// }
}

// honey_endcam.qc:23
void clear_idlescale ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::clear_idlescale);
	int p;
	// endcam.pos1_x = cvar_hget(cvarh_v_iyaw_level);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_v_iyaw_level);
	QSETF (G->endcam, fld::pos1_x, 394830, F (OFS_RETURN));
	// endcam.pos1_y = cvar_hget(cvarh_v_iroll_level);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_v_iroll_level);
	QSETF (G->endcam, fld::pos1_y, 394834, F (OFS_RETURN));
	// endcam.pos1_z = cvar_hget(cvarh_v_ipitch_level);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_v_ipitch_level);
	QSETF (G->endcam, fld::pos1_z, 394838, F (OFS_RETURN));
	// p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while (p != world)
	for (;;)
	{
		frame.loop ();
		if (!(p != G->world.ofs ()))
			break;
		// stuffcmd(p, "v_iyaw_level 0\nv_iroll_level 0\nv_ipitch_level 0\n");
		qc::stuffcmd (Ent (p), qstr::v_iyaw_level_0_nl_v);
		// p = VR_NextPlayer(p);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// }
}

// honey_endcam.qc:38
void reset_idlescale ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::reset_idlescale);
	int p;
	// p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while (p != world)
	for (;;)
	{
		frame.loop ();
		if (!(p != G->world.ofs ()))
			break;
		// stuffcmd(p, "v_iyaw_level ");
		qc::stuffcmd (Ent (p), qstr::v_iyaw_level);
		// stuffcmd_float(p, endcam.pos1_x);
		qc::stuffcmd_float (Ent (p), E (G->endcam)->pos1.x);
		// stuffcmd(p, "\nv_iroll_level ");
		qc::stuffcmd (Ent (p), qstr::nl_v_iroll_level);
		// stuffcmd_float(p, endcam.pos1_y);
		qc::stuffcmd_float (Ent (p), E (G->endcam)->pos1.y);
		// stuffcmd(p, "\nv_ipitch_level ");
		qc::stuffcmd (Ent (p), qstr::nl_v_ipitch_level);
		// stuffcmd_float(p, endcam.pos1_z);
		qc::stuffcmd_float (Ent (p), E (G->endcam)->pos1.z);
		// stuffcmd(p, "\n");
		qc::stuffcmd (Ent (p), qstr::nl);
		// p = VR_NextPlayer(p);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// }
}

// honey_endcam.qc:56
void endcam_done ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::endcam_done);
	// reset_idlescale();
	qc::reset_idlescale ();
	// if(!nextmap)
	if (QCPP_SNOT (G->nextmap))
	{
		// if(endcam.map != NULLSTR)
		if (QI (QCPP_SNE (E (G->endcam)->map, I (616))))
		{
			// nextmap = endcam.map;
			G->nextmap = E (G->endcam)->map;
			// else nextmap = "start";
		}
		else
		{
			G->nextmap = qstr::start;
			// GotoNextMap();
		}
	}
	qc::GotoNextMap ();
	// }
}

// honey_endcam.qc:71
void endcam_cutscene ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::endcam_cutscene);
	glm::vec3 v0;
	// other = VR_Player();
	G->other = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
	// while (other != world)
	for (;;)
	{
		frame.loop ();
		if (!(G->other != G->world))
			break;
		// other.view_ofs = '0 0 0';
		G->other.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		// other.angles = other.v_angle = endcam.mangle;
		v0 = E (G->endcam)->mangle;
		G->other.set (&qfields::v_angle, v0);
		G->other.set (&qfields::angles, v0);
		// other.fixangle = TRUE;        // turn this way immediately
		G->other.set (&qfields::fixangle, 1.0f);
		// other.nextthink = time + 0.5;
		G->other.set (&qfields::nextthink, G->time + 0.5f);
		// other.takedamage = DAMAGE_NO;
		G->other.set (&qfields::takedamage, 0.0f);
		// other.solid = SOLID_NOT;
		G->other.set (&qfields::solid, 0.0f);
		// other.movetype = MOVETYPE_NONE;
		G->other.set (&qfields::movetype, 0.0f);
		// other.weaponmodel = "";
		G->other.set (&qfields::weaponmodel, qstr::empty);
		// other.modelindex = 0;
		G->other.set (&qfields::modelindex, 0.0f);
		// setorigin(other, endcam.origin);
		bi::setorigin (G->other, E (G->endcam)->origin);
		// other = VR_NextPlayer(other);
		G->other = Ent (bi::find (G->other, fld::classname, qstr::player).ofs ());
	}
	// }
	// WriteByte(MSG_ALL, SVC_CUTSCENE);
	qc::WriteByte (to::everyone (), qk::SVC_CUTSCENE);
	// WriteString (MSG_ALL, "");
	qc::WriteString (to::everyone (), qstr::empty);
	// }
}

// honey_endcam.qc:96
void execute_endcam ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::execute_endcam);
	// clear_idlescale();
	qc::clear_idlescale ();
	// WriteByte(MSG_ALL, SVC_CDTRACK);
	qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
	// WriteByte(MSG_ALL, 0);
	qc::WriteByte (to::everyone (), 0.0f);
	// WriteByte(MSG_ALL, 0);
	qc::WriteByte (to::everyone (), 0.0f);
	// other = VR_Player();
	G->other = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
	// while (other != world)
	for (;;)
	{
		frame.loop ();
		if (!(G->other != G->world))
			break;
		// other.movetype = MOVETYPE_NOCLIP;
		G->other.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
		// other = VR_NextPlayer(other);
		G->other = Ent (bi::find (G->other, fld::classname, qstr::player).ofs ());
	}
	// }
	// SUB_DoLater(endcam_cutscene, 0);
	qc::SUB_DoLater (G->endcam_cutscene, 0.0f);
	// SUB_Activate(endcam);
	qc::SUB_Activate (G->endcam);
	// endcam.think = endcam_done;
	G->endcam.set (&qfields::think, G->endcam_done);
	// endcam.nextthink = time + endcam.wait;
	G->endcam.set (&qfields::nextthink, G->time + E (G->endcam)->wait);
	// };
}

// honey_endcam.qc:128
void endcam_muzak_start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::endcam_muzak_start);
	// sound(self, CHAN_VOICE, "honey/muzak4.wav", 1, ATTN_NONE);
	qc::sound (self, qk::CHAN_VOICE, qstr::honey_muzak4_wav, 1.0f, qk::ATTN_NONE);
	// }
}

/*QUAKED endcam_muzak (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// honey_endcam.qc:135
void endcam_muzak (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::endcam_muzak);
	// precache_sound("honey/muzak4.wav");
	bi::precache_sound (qstr::honey_muzak4_wav);
	// if(self.targetname != NULLSTR){
	if (QI (QCPP_SNE (self->targetname, I (616))))
	{
		// self.use = endcam_muzak_start;
		self.set (&qfields::use, G->endcam_muzak_start);
		// };
		return;
	}
	// endcam_muzak_start();
	qc::endcam_muzak_start (self);
	// };
}

// honey_endcam.qc:152
void func_slide_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide_think);
	glm::vec3 tdest;
	// tdest = self.origin + self.movedir;
	tdest = self->origin + self->movedir;
	// SUB_CalcMove(tdest, self.speed, func_slide_done);
	qc::SUB_CalcMove (self, tdest, self->speed, G->func_slide_done);
	// }
}

// honey_endcam.qc:159
void func_slide_done ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide_done);
	const Ent self = game::self ();
	float t0;
	// if(self.cnt){
	if (self->cnt != 0.0f)
	{
		// self.cnt = self.cnt - 1;
		self.set (&qfields::cnt, self->cnt - 1.0f);
		// self.think = func_slide_think;
		self.set (&qfields::think, G->func_slide_think);
		// self.nextthink = self.ltime + self.wait;
		t0 = self->ltime + self->wait;
		self.set (&qfields::nextthink, t0);
		// if(self.cnt == 3)
		if (self->cnt == 3.0f)
		{
			// self.nextthink = self.ltime + 0.2; //lol
			self.set (&qfields::nextthink, self->ltime + 0.200000003f);
			// else if(self.cnt == 1)
			return;
		}
		if (!(self->cnt == 1.0f))
		{
			return;
		}
		// self.nextthink = self.ltime + 4.20; //heh :)
		self.set (&qfields::nextthink, self->ltime + 4.19999981f);
		// }
		return;
	}
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// SUB_Remove();
	qc::SUB_Remove (self);
	// }
}

/*QUAKED func_slide (0.3 0.1 0.6) (? ? ?) (? ? ?)
*/
// honey_endcam.qc:178
void func_slide (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// if(!self.movedir) self.movedir= '128 0 0';
	if (qvnot (self->movedir))
	{
		self.set (&qfields::movedir, glm::vec3 (128.0f, 0.0f, 0.0f));
	}
	// if(!self.speed)   self.speed = 512;
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 512.0f);
	}
	// if(!self.wait)    self.wait = 3;
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 3.0f);
	}
	// if(!self.cnt)     self.cnt = 20;
	if (!QI (self->cnt))
	{
		self.set (&qfields::cnt, 20.0f);
	}
	// self.use = func_slide_think;
	self.set (&qfields::use, G->func_slide_think);
	// }
}

// honey_endcam.qc:202
void func_slide_repeating_think_first (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide_repeating_think_first);
	int t0;
	// self.pos1 = self.origin;
	QSETV3 (self, fld::pos1_x, 395074, self->origin);
	// self.pos2 = self.pos1 + self.movedir;
	self.set (&qfields::pos2, self->pos1 + self->movedir);
	// self.enemy.pos1 = self.pos1;
	QSETV3 (self->enemy, fld::pos1_x, 395083, self->pos1);
	// self.enemy.pos2 = self.pos2;
	self->enemy.set (&qfields::pos2, self->pos2);
	// if(self.delay){
	if (self->delay != 0.0f)
	{
		// self.think = func_slide_repeating_think;
		self.set (&qfields::think, G->func_slide_repeating_think);
		// self.nextthink = self.ltime + self.delay;
		t0 = QI (self->ltime + self->delay);
		self.set (&qfields::nextthink, QF (t0));
		// }
		return;
	}
	// func_slide_repeating_think();
	qc::func_slide_repeating_think (self);
	// }
}

// honey_endcam.qc:219
void func_slide_repeating_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide_repeating_think);
	// setorigin(self, self.pos1);
	QSETV (OFS_PARM1, self->pos1);
	I (OFS_PARM0) = self.ofs ();
	QCPP_BUILTIN (395104, 2, 3); // setorigin
	// SUB_CalcMove(self.pos2, 128, func_slide_repeating_done);
	qc::SUB_CalcMove (self, self->pos2, 128.0f, G->func_slide_repeating_done);
	// }
}

// honey_endcam.qc:225
void func_slide_repeating_done ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide_repeating_done);
	int oself;
	// oself = self;
	oself = G->self.ofs ();
	// if(self.enemy){
	if (E (G->self)->enemy)
	{
		// self = self.enemy;
		G->self = E (G->self)->enemy;
		// }else if(self.owner){
	}
	else if (E (G->self)->owner)
	{
		// self = self.owner;
		G->self = E (G->self)->owner;
	}
	// func_slide_repeating_think();
	qc::func_slide_repeating_think (game::self ());
	// self = oself;
	G->self = Ent (oself);
	// }
}

/*QUAKED func_slide_repeating (0.3 0.1 0.6) (? ? ?) (? ? ?)
*/
// honey_endcam.qc:245
void func_slide_repeating (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide_repeating);
	glm::vec3 org;
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	// org = self.origin + self.pos1;
	org = self->origin + self->pos1;
	// setorigin(self, org);
	bi::setorigin (self, org);
	// setmodel(self, self.model);
	bi::setmodel (self, self->model);
	// if(!self.movedir) self.movedir= '128 0 128';
	if (qvnot (self->movedir))
	{
		self.set (&qfields::movedir, glm::vec3 (128.0f, 0.0f, 128.0f));
	}
	// self.use = func_slide_repeating_think_first;
	self.set (&qfields::use, G->func_slide_repeating_think_first);
	// self.enemy = spawn();
	self.set (&qfields::enemy, bi::spawn ());
	// self.enemy.owner = self;
	self->enemy.set (&qfields::owner, self);
	// setorigin(self.enemy, org);
	bi::setorigin (self->enemy, org);
	// setmodel(self.enemy, self.model);
	bi::setmodel (self->enemy, self->model);
	// self.enemy.movedir = self.movedir;
	self->enemy.set (&qfields::movedir, self->movedir);
	// self.enemy.speed = self.speed;
	self->enemy.set (&qfields::speed, self->speed);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void info_endcam ()
{
	float* const qg = qcvm->globals;
	qc::info_endcam (game::self ());
	QCPP_DONEG ();
}
void clear_idlescale ()
{
	float* const qg = qcvm->globals;
	qc::clear_idlescale ();
	QCPP_DONEG ();
}
void reset_idlescale ()
{
	float* const qg = qcvm->globals;
	qc::reset_idlescale ();
	QCPP_DONEG ();
}
void endcam_done ()
{
	float* const qg = qcvm->globals;
	qc::endcam_done ();
	QCPP_DONEG ();
}
void endcam_cutscene ()
{
	float* const qg = qcvm->globals;
	qc::endcam_cutscene ();
	QCPP_DONEG ();
}
void execute_endcam ()
{
	float* const qg = qcvm->globals;
	qc::execute_endcam ();
	QCPP_DONEG ();
}
void endcam_muzak_start ()
{
	float* const qg = qcvm->globals;
	qc::endcam_muzak_start (game::self ());
	QCPP_DONEG ();
}
void endcam_muzak ()
{
	float* const qg = qcvm->globals;
	qc::endcam_muzak (game::self ());
	QCPP_DONEG ();
}
void func_slide_think ()
{
	float* const qg = qcvm->globals;
	qc::func_slide_think (game::self ());
	QCPP_DONEG ();
}
void func_slide_done ()
{
	float* const qg = qcvm->globals;
	qc::func_slide_done ();
	QCPP_DONEG ();
}
void func_slide ()
{
	float* const qg = qcvm->globals;
	qc::func_slide (game::self ());
	QCPP_DONEG ();
}
void func_slide_repeating_think_first ()
{
	float* const qg = qcvm->globals;
	qc::func_slide_repeating_think_first (game::self ());
	QCPP_DONEG ();
}
void func_slide_repeating_think ()
{
	float* const qg = qcvm->globals;
	qc::func_slide_repeating_think (game::self ());
	QCPP_DONEG ();
}
void func_slide_repeating_done ()
{
	float* const qg = qcvm->globals;
	qc::func_slide_repeating_done ();
	QCPP_DONEG ();
}
void func_slide_repeating ()
{
	float* const qg = qcvm->globals;
	qc::func_slide_repeating (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
