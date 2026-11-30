// honey_endcam.cpp -- the game code of QuakeC's honey_endcam.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/honey_endcam.h"
#include "game_fields.h"
#include "game_ent.h"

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
constexpr int find = 17;
constexpr int setorigin = 3;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
constexpr int spawn = 13;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// honey_endcam.qc:14
void info_endcam ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_endcam, 3);
	const Ent self = game::self ();
	// endcam = self;
	G->endcam = G->self;
	// if(!self.wait) self.wait = 180;
	if (!QI(self->wait))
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
	const FnFrame frame (fnum::clear_idlescale, 2);
	int p;
	// endcam.pos1_x = cvar_hget(cvarh_v_iyaw_level);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_v_iyaw_level);
	QSETF(G->endcam, fld::pos1_x, 394830, F(OFS_RETURN));
	// endcam.pos1_y = cvar_hget(cvarh_v_iroll_level);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_v_iroll_level);
	QSETF(G->endcam, fld::pos1_y, 394834, F(OFS_RETURN));
	// endcam.pos1_z = cvar_hget(cvarh_v_ipitch_level);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_v_ipitch_level);
	QSETF(G->endcam, fld::pos1_z, 394838, F(OFS_RETURN));
	// p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while (p != world)
	for (;;)
	{
		frame.loop (2);
		if (!(p != G->world.ofs ())) break;
		// stuffcmd(p, "v_iyaw_level 0\nv_iroll_level 0\nv_ipitch_level 0\n");
		qc::stuffcmd(p, QSTR(62809, "v_iyaw_level 0\nv_iroll_level 0\nv_ipitch_level 0\n"));
		// p = VR_NextPlayer(p);
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// }
	// }
}

// honey_endcam.qc:38
void reset_idlescale ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::reset_idlescale, 4);
	int p;
	// p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while (p != world)
	for (;;)
	{
		frame.loop (2);
		if (!(p != G->world.ofs ())) break;
		// stuffcmd(p, "v_iyaw_level ");
		qc::stuffcmd(p, QSTR(62810, "v_iyaw_level "));
		// stuffcmd_float(p, endcam.pos1_x);
		qc::stuffcmd_float(p, E(G->endcam)->pos1.x);
		// stuffcmd(p, "\nv_iroll_level ");
		qc::stuffcmd(p, QSTR(62811, "\nv_iroll_level "));
		// stuffcmd_float(p, endcam.pos1_y);
		qc::stuffcmd_float(p, E(G->endcam)->pos1.y);
		// stuffcmd(p, "\nv_ipitch_level ");
		qc::stuffcmd(p, QSTR(62812, "\nv_ipitch_level "));
		// stuffcmd_float(p, endcam.pos1_z);
		qc::stuffcmd_float(p, E(G->endcam)->pos1.z);
		// stuffcmd(p, "\n");
		qc::stuffcmd(p, QSTR(53510, "\n"));
		// p = VR_NextPlayer(p);
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// }
	// }
}

// honey_endcam.qc:56
void endcam_done ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::endcam_done, 1);
	// reset_idlescale();
	qc::reset_idlescale();
	// if(!nextmap)
	if (QCPP_SNOT(G->nextmap))
	{
		// if(endcam.map != NULLSTR)
		if (QI(QCPP_SNE(E(G->endcam)->map, I(616))))
		{
			// nextmap = endcam.map;
			G->nextmap = E(G->endcam)->map;
			// else nextmap = "start";
		}
		else
		{
			G->nextmap = game::Str (QSTR(54065, "start"));
			// GotoNextMap();
		}
	}
	qc::GotoNextMap();
	// }
}

// honey_endcam.qc:71
void endcam_cutscene ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::endcam_cutscene, 4);
	glm::vec3 v0;
	// other = VR_Player();
	G->other = Ent (QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")));
	// while (other != world)
	for (;;)
	{
		frame.loop (2);
		if (!(G->other != G->world)) break;
		// other.view_ofs = '0 0 0';
		Ent (G->other).set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
		// other.angles = other.v_angle = endcam.mangle;
		v0 = E(G->endcam)->mangle;
		Ent (G->other).set (&qfields::v_angle, v0);
		Ent (G->other).set (&qfields::angles, v0);
		// other.fixangle = TRUE;        // turn this way immediately
		Ent (G->other).set (&qfields::fixangle, G->TRUE_);
		// other.nextthink = time + 0.5;
		Ent (G->other).set (&qfields::nextthink, G->time + 0.5f);
		// other.takedamage = DAMAGE_NO;
		Ent (G->other).set (&qfields::takedamage, 0.0f);
		// other.solid = SOLID_NOT;
		Ent (G->other).set (&qfields::solid, 0.0f);
		// other.movetype = MOVETYPE_NONE;
		Ent (G->other).set (&qfields::movetype, 0.0f);
		// other.weaponmodel = "";
		Ent (G->other).set (&qfields::weaponmodel, game::Str (QSTR(53425, "")));
		// other.modelindex = 0;
		Ent (G->other).set (&qfields::modelindex, 0.0f);
		// setorigin(other, endcam.origin);
		QBUILTIN(qb::setorigin, G->other, E(G->endcam)->origin);
		// other = VR_NextPlayer(other);
		G->other = Ent (QBUILTINI(qb::find, G->other, fld::classname, QSTR(53483, "player")));
	}
	// }
	// WriteByte(MSG_ALL, SVC_CUTSCENE);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_PLASMA_GUN_);
	// WriteString (MSG_ALL, "");
	qc::WriteString(G->VR_ATT_DAGGER_, QSTR(53425, ""));
	// }
}

// honey_endcam.qc:96
void execute_endcam ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::execute_endcam, 1);
	// clear_idlescale();
	qc::clear_idlescale();
	// WriteByte(MSG_ALL, SVC_CDTRACK);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
	// WriteByte(MSG_ALL, 0);
	qc::WriteByte(G->VR_ATT_DAGGER_, 0.0f);
	// WriteByte(MSG_ALL, 0);
	qc::WriteByte(G->VR_ATT_DAGGER_, 0.0f);
	// other = VR_Player();
	G->other = Ent (QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")));
	// while (other != world)
	for (;;)
	{
		frame.loop (2);
		if (!(G->other != G->world)) break;
		// other.movetype = MOVETYPE_NOCLIP;
		Ent (G->other).set (&qfields::movetype, G->FL_CLIENT_);
		// other = VR_NextPlayer(other);
		G->other = Ent (QBUILTINI(qb::find, G->other, fld::classname, QSTR(53483, "player")));
	}
	// }
	// SUB_DoLater(endcam_cutscene, 0);
	qc::SUB_DoLater(G->endcam_cutscene.num (), 0.0f);
	// SUB_Activate(endcam);
	qc::SUB_Activate(G->endcam.ofs ());
	// endcam.think = endcam_done;
	Ent (G->endcam).set (&qfields::think, G->endcam_done);
	// endcam.nextthink = time + endcam.wait;
	Ent (G->endcam).set (&qfields::nextthink, G->time + E(G->endcam)->wait);
	// };
}

// honey_endcam.qc:128
void endcam_muzak_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::endcam_muzak_start, 6);
	// sound(self, CHAN_VOICE, "honey/muzak4.wav", 1, ATTN_NONE);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(62813, "honey/muzak4.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_OffHand;
	QCPP_CALL(394990, 5, qct::sound);
	// }
}

/*QUAKED endcam_muzak (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// honey_endcam.qc:135
void endcam_muzak ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::endcam_muzak, 2);
	const Ent self = game::self ();
	// precache_sound("honey/muzak4.wav");
	QBUILTIN(qb::precache_sound, QSTR(62813, "honey/muzak4.wav"));
	// if(self.targetname != NULLSTR){
	if (QI(QCPP_SNE(self->targetname, I(616))))
	{
		// self.use = endcam_muzak_start;
		self.set (&qfields::use, G->endcam_muzak_start);
		// };
		return;
	}
	// endcam_muzak_start();
	qc::endcam_muzak_start();
	// };
}

// honey_endcam.qc:152
void func_slide_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide_think, 7);
	const Ent self = game::self ();
	glm::vec3 tdest;
	// tdest = self.origin + self.movedir;
	tdest = self->origin + self->movedir;
	// SUB_CalcMove(tdest, self.speed, func_slide_done);
	qc::SUB_CalcMove(tdest, self->speed, G->func_slide_done.num ());
	// }
}

// honey_endcam.qc:159
void func_slide_done ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide_done, 3);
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
			goto s395042;
		}
		if (!(self->cnt == 1.0f)) goto s395042;
		// self.nextthink = self.ltime + 4.20; //heh :)
		self.set (&qfields::nextthink, self->ltime + 4.19999981f);
		// }
		return;
	}
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// SUB_Remove();
	qc::SUB_Remove();
	// }
s395042:
}

/*QUAKED func_slide (0.3 0.1 0.6) (? ? ?) (? ? ?)
*/
// honey_endcam.qc:178
void func_slide ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide, 7);
	const Ent self = game::self ();
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// if(!self.movedir) self.movedir= '128 0 0';
	if (qvnot(self->movedir))
	{
		self.set (&qfields::movedir, glm::vec3(128.0f, 0.0f, 0.0f));
	}
	// if(!self.speed)   self.speed = 512;
	if (!QI(self->speed))
	{
		self.set (&qfields::speed, 512.0f);
	}
	// if(!self.wait)    self.wait = 3;
	if (!QI(self->wait))
	{
		self.set (&qfields::wait, 3.0f);
	}
	// if(!self.cnt)     self.cnt = 20;
	if (!QI(self->cnt))
	{
		self.set (&qfields::cnt, 20.0f);
	}
	// self.use = func_slide_think;
	self.set (&qfields::use, G->func_slide_think);
	// }
}

// honey_endcam.qc:202
void func_slide_repeating_think_first ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide_repeating_think_first, 19);
	const Ent self = game::self ();
	int t0;
	// self.pos1 = self.origin;
	QSETV3(G->self, fld::pos1_x, 395074, self->origin);
	// self.pos2 = self.pos1 + self.movedir;
	self.set (&qfields::pos2, self->pos1 + self->movedir);
	// self.enemy.pos1 = self.pos1;
	QSETV3(self->enemy, fld::pos1_x, 395083, self->pos1);
	// self.enemy.pos2 = self.pos2;
	Ent (self->enemy).set (&qfields::pos2, self->pos2);
	// if(self.delay){
	if (self->delay != 0.0f)
	{
		// self.think = func_slide_repeating_think;
		self.set (&qfields::think, G->func_slide_repeating_think);
		// self.nextthink = self.ltime + self.delay;
		t0 = QI(self->ltime + self->delay);
		self.set (&qfields::nextthink, QF(t0));
		// }
		return;
	}
	// func_slide_repeating_think();
	qc::func_slide_repeating_think();
	// }
}

// honey_endcam.qc:219
void func_slide_repeating_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide_repeating_think, 3);
	const Ent self = game::self ();
	// setorigin(self, self.pos1);
	QSETV(OFS_PARM1, self->pos1);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(395104, 2, 3); // setorigin
	// SUB_CalcMove(self.pos2, 128, func_slide_repeating_done);
	QSETV(OFS_PARM0, self->pos2);
	F(OFS_PARM1) = 128.0f;
	I(OFS_PARM2) = G->func_slide_repeating_done.num ();
	QCPP_CALL(395108, 3, qct::SUB_CalcMove);
	// }
}

// honey_endcam.qc:225
void func_slide_repeating_done ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide_repeating_done, 3);
	int oself;
	// oself = self;
	oself = G->self.ofs ();
	// if(self.enemy){
	if (E(G->self)->enemy)
	{
		// self = self.enemy;
		G->self = E(G->self)->enemy;
		// }else if(self.owner){
	}
	else if (E(G->self)->owner)
	{
		// self = self.owner;
		G->self = E(G->self)->owner;
	}
	// func_slide_repeating_think();
	qc::func_slide_repeating_think();
	// self = oself;
	G->self = Ent (oself);
	// }
}

/*QUAKED func_slide_repeating (0.3 0.1 0.6) (? ? ?) (? ? ?)
*/
// honey_endcam.qc:245
void func_slide_repeating ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::func_slide_repeating, 10);
	const Ent self = game::self ();
	glm::vec3 org;
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// org = self.origin + self.pos1;
	org = self->origin + self->pos1;
	// setorigin(self, org);
	QBUILTIN(qb::setorigin, G->self, org);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// if(!self.movedir) self.movedir= '128 0 128';
	if (qvnot(self->movedir))
	{
		self.set (&qfields::movedir, glm::vec3(128.0f, 0.0f, 128.0f));
	}
	// self.use = func_slide_repeating_think_first;
	self.set (&qfields::use, G->func_slide_repeating_think_first);
	// self.enemy = spawn();
	QBUILTIN(qb::spawn);
	self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
	// self.enemy.owner = self;
	Ent (self->enemy).set (&qfields::owner, G->self);
	// setorigin(self.enemy, org);
	QBUILTIN(qb::setorigin, self->enemy.bits (), org);
	// setmodel(self.enemy, self.model);
	QBUILTIN(qb::setmodel, self->enemy.bits (), self->model.bits ());
	// self.enemy.movedir = self.movedir;
	Ent (self->enemy).set (&qfields::movedir, self->movedir);
	// self.enemy.speed = self.speed;
	Ent (self->enemy).set (&qfields::speed, self->speed);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void info_endcam ()
{
	float *const qg = qcvm->globals;
	qc::info_endcam ();
	QCPP_DONEG();
}
void clear_idlescale ()
{
	float *const qg = qcvm->globals;
	qc::clear_idlescale ();
	QCPP_DONEG();
}
void reset_idlescale ()
{
	float *const qg = qcvm->globals;
	qc::reset_idlescale ();
	QCPP_DONEG();
}
void endcam_done ()
{
	float *const qg = qcvm->globals;
	qc::endcam_done ();
	QCPP_DONEG();
}
void endcam_cutscene ()
{
	float *const qg = qcvm->globals;
	qc::endcam_cutscene ();
	QCPP_DONEG();
}
void execute_endcam ()
{
	float *const qg = qcvm->globals;
	qc::execute_endcam ();
	QCPP_DONEG();
}
void endcam_muzak_start ()
{
	float *const qg = qcvm->globals;
	qc::endcam_muzak_start ();
	QCPP_DONEG();
}
void endcam_muzak ()
{
	float *const qg = qcvm->globals;
	qc::endcam_muzak ();
	QCPP_DONEG();
}
void func_slide_think ()
{
	float *const qg = qcvm->globals;
	qc::func_slide_think ();
	QCPP_DONEG();
}
void func_slide_done ()
{
	float *const qg = qcvm->globals;
	qc::func_slide_done ();
	QCPP_DONEG();
}
void func_slide ()
{
	float *const qg = qcvm->globals;
	qc::func_slide ();
	QCPP_DONEG();
}
void func_slide_repeating_think_first ()
{
	float *const qg = qcvm->globals;
	qc::func_slide_repeating_think_first ();
	QCPP_DONEG();
}
void func_slide_repeating_think ()
{
	float *const qg = qcvm->globals;
	qc::func_slide_repeating_think ();
	QCPP_DONEG();
}
void func_slide_repeating_done ()
{
	float *const qg = qcvm->globals;
	qc::func_slide_repeating_done ();
	QCPP_DONEG();
}
void func_slide_repeating ()
{
	float *const qg = qcvm->globals;
	qc::func_slide_repeating ();
	QCPP_DONEG();
}
} // namespace qct
