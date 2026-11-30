// honey_endcam.cpp -- the game code of QuakeC's honey_endcam.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int wait = 511;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int pos1_x = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
constexpr int classname = 28;
constexpr int view_ofs = 62;
constexpr int v_angle = 70;
constexpr int angles = 19;
constexpr int fixangle = 69;
constexpr int takedamage = 59;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int weaponmodel = 51;
constexpr int modelindex = 0;
constexpr int use = 43;
constexpr int cnt = 519;
constexpr int movedir = 96;
constexpr int speed = 470;
constexpr int pos2 = 533;
constexpr int enemy = 75;
constexpr int owner = 95;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int setorigin = 3;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
constexpr int spawn = 13;
} // namespace qb
} // namespace

namespace qc
{

// honey_endcam.qc:14
void info_endcam ()
{
	QCPP_ENTERF(8303, 3);
	// endcam = self;
	G->endcam = G->self;
	// if(!self.wait) self.wait = 180;
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 394821, 180.0f);
	}
	// self.think = execute_endcam;
	QSETI(G->self, fld::think, 394823, G->execute_endcam);
	// self.nextthink = 2;
	QSETF(G->self, fld::nextthink, 394825, 2.0f);
	// }
	QCPP_LEAVE(); return;
}

// honey_endcam.qc:23
void clear_idlescale ()
{
	QCPP_ENTERF(8304, 2);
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
		QCPP_LOOP(2);
		if (!(p != G->world)) break;
		// stuffcmd(p, "v_iyaw_level 0\nv_iroll_level 0\nv_ipitch_level 0\n");
		qc::stuffcmd(p, QSTR(62809, "v_iyaw_level 0\nv_iroll_level 0\nv_ipitch_level 0\n"));
		// p = VR_NextPlayer(p);
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// }
	// }
	QCPP_LEAVE(); return;
}

// honey_endcam.qc:38
void reset_idlescale ()
{
	QCPP_ENTERF(8305, 4);
	int p;
	// p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while (p != world)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(p != G->world)) break;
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
	QCPP_LEAVE(); return;
}

// honey_endcam.qc:56
void endcam_done ()
{
	QCPP_ENTERF(8306, 1);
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
			G->nextmap = QSTR(54065, "start");
			// GotoNextMap();
		}
	}
	qc::GotoNextMap();
	// }
	QCPP_LEAVE(); return;
}

// honey_endcam.qc:71
void endcam_cutscene ()
{
	QCPP_ENTERF(8307, 4);
	glm::vec3 v0;
	// other = VR_Player();
	G->other = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while (other != world)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(G->other != G->world)) break;
		// other.view_ofs = '0 0 0';
		QSETV3(G->other, fld::view_ofs, 394910, glm::vec3(0.0f, 0.0f, 0.0f));
		// other.angles = other.v_angle = endcam.mangle;
		v0 = E(G->endcam)->mangle;
		QSETV3(G->other, fld::v_angle, 394913, v0);
		QSETV3(G->other, fld::angles, 394915, v0);
		// other.fixangle = TRUE;        // turn this way immediately
		QSETF(G->other, fld::fixangle, 394917, G->TRUE_);
		// other.nextthink = time + 0.5;
		QSETF(G->other, fld::nextthink, 394920, G->time + 0.5f);
		// other.takedamage = DAMAGE_NO;
		QSETF(G->other, fld::takedamage, 394922, 0.0f);
		// other.solid = SOLID_NOT;
		QSETF(G->other, fld::solid, 394924, 0.0f);
		// other.movetype = MOVETYPE_NONE;
		QSETF(G->other, fld::movetype, 394926, 0.0f);
		// other.weaponmodel = "";
		QSETI(G->other, fld::weaponmodel, 394928, QSTR(53425, ""));
		// other.modelindex = 0;
		QSETF(G->other, fld::modelindex, 394930, 0.0f);
		// setorigin(other, endcam.origin);
		QBUILTIN(qb::setorigin, G->other, E(G->endcam)->origin);
		// other = VR_NextPlayer(other);
		G->other = QBUILTINI(qb::find, G->other, fld::classname, QSTR(53483, "player"));
	}
	// }
	// WriteByte(MSG_ALL, SVC_CUTSCENE);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_PLASMA_GUN_);
	// WriteString (MSG_ALL, "");
	qc::WriteString(G->VR_ATT_DAGGER_, QSTR(53425, ""));
	// }
	QCPP_LEAVE(); return;
}

// honey_endcam.qc:96
void execute_endcam ()
{
	QCPP_ENTERF(8308, 1);
	// clear_idlescale();
	qc::clear_idlescale();
	// WriteByte(MSG_ALL, SVC_CDTRACK);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
	// WriteByte(MSG_ALL, 0);
	qc::WriteByte(G->VR_ATT_DAGGER_, 0.0f);
	// WriteByte(MSG_ALL, 0);
	qc::WriteByte(G->VR_ATT_DAGGER_, 0.0f);
	// other = VR_Player();
	G->other = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while (other != world)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(G->other != G->world)) break;
		// other.movetype = MOVETYPE_NOCLIP;
		QSETF(G->other, fld::movetype, 394965, G->FL_CLIENT_);
		// other = VR_NextPlayer(other);
		G->other = QBUILTINI(qb::find, G->other, fld::classname, QSTR(53483, "player"));
	}
	// }
	// SUB_DoLater(endcam_cutscene, 0);
	qc::SUB_DoLater(G->endcam_cutscene, 0.0f);
	// SUB_Activate(endcam);
	qc::SUB_Activate(G->endcam);
	// endcam.think = endcam_done;
	QSETI(G->endcam, fld::think, 394978, G->endcam_done);
	// endcam.nextthink = time + endcam.wait;
	QSETF(G->endcam, fld::nextthink, 394982, G->time + E(G->endcam)->wait);
	// };
	QCPP_LEAVE(); return;
}

// honey_endcam.qc:128
void endcam_muzak_start ()
{
	QCPP_ENTERF(8309, 6);
	// sound(self, CHAN_VOICE, "honey/muzak4.wav", 1, ATTN_NONE);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(62813, "honey/muzak4.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_OffHand;
	QCPP_CALL(394990, 5, qct::sound);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED endcam_muzak (0.3 0.1 0.6) (-10 -10 -8) (10 10 8)
*/
// honey_endcam.qc:135
void endcam_muzak ()
{
	QCPP_ENTERF(8310, 2);
	// precache_sound("honey/muzak4.wav");
	QBUILTIN(qb::precache_sound, QSTR(62813, "honey/muzak4.wav"));
	// if(self.targetname != NULLSTR){
	if (QI(QCPP_SNE(E(G->self)->targetname, I(616))))
	{
		// self.use = endcam_muzak_start;
		QSETI(G->self, fld::use, 394997, G->endcam_muzak_start);
		// };
		QCPP_LEAVE(); return;
	}
	// endcam_muzak_start();
	qc::endcam_muzak_start();
	// };
	QCPP_LEAVE(); return;
}

// honey_endcam.qc:152
void func_slide_think ()
{
	QCPP_ENTERF(8311, 7);
	glm::vec3 tdest;
	// tdest = self.origin + self.movedir;
	tdest = E(G->self)->origin + E(G->self)->movedir;
	// SUB_CalcMove(tdest, self.speed, func_slide_done);
	qc::SUB_CalcMove(tdest, E(G->self)->speed, G->func_slide_done);
	// }
	QCPP_LEAVE(); return;
}

// honey_endcam.qc:159
void func_slide_done ()
{
	QCPP_ENTERF(8312, 3);
	float t0;
	// if(self.cnt){
	if (E(G->self)->cnt != 0.0f)
	{
		// self.cnt = self.cnt - 1;
		QSETF(G->self, fld::cnt, 395015, E(G->self)->cnt - 1.0f);
		// self.think = func_slide_think;
		QSETI(G->self, fld::think, 395017, G->func_slide_think);
		// self.nextthink = self.ltime + self.wait;
		t0 = E(G->self)->ltime + E(G->self)->wait;
		QSETF(G->self, fld::nextthink, 395022, t0);
		// if(self.cnt == 3)
		if (E(G->self)->cnt == 3.0f)
		{
			// self.nextthink = self.ltime + 0.2; //lol
			QSETF(G->self, fld::nextthink, 395029, E(G->self)->ltime + 0.200000003f);
			// else if(self.cnt == 1)
			goto s395042;
		}
		if (!(E(G->self)->cnt == 1.0f)) goto s395042;
		// self.nextthink = self.ltime + 4.20; //heh :)
		QSETF(G->self, fld::nextthink, 395037, E(G->self)->ltime + 4.19999981f);
		// }
		QCPP_LEAVE(); return;
	}
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// SUB_Remove();
	qc::SUB_Remove();
	// }
s395042:
	QCPP_LEAVE(); return;
}

/*QUAKED func_slide (0.3 0.1 0.6) (? ? ?) (? ? ?)
*/
// honey_endcam.qc:178
void func_slide ()
{
	QCPP_ENTERF(8313, 7);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 395043, 0.0f);
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 395045, G->AID_PLASMA_);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// if(!self.movedir) self.movedir= '128 0 0';
	if (qvnot(E(G->self)->movedir))
	{
		QSETV3(G->self, fld::movedir, 395056, glm::vec3(128.0f, 0.0f, 0.0f));
	}
	// if(!self.speed)   self.speed = 512;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 395060, 512.0f);
	}
	// if(!self.wait)    self.wait = 3;
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 395064, 3.0f);
	}
	// if(!self.cnt)     self.cnt = 20;
	if (!QI(E(G->self)->cnt))
	{
		QSETF(G->self, fld::cnt, 395068, 20.0f);
	}
	// self.use = func_slide_think;
	QSETI(G->self, fld::use, 395070, G->func_slide_think);
	// }
	QCPP_LEAVE(); return;
}

// honey_endcam.qc:202
void func_slide_repeating_think_first ()
{
	QCPP_ENTERF(8314, 19);
	int t0;
	// self.pos1 = self.origin;
	QSETV3(G->self, fld::pos1_x, 395074, E(G->self)->origin);
	// self.pos2 = self.pos1 + self.movedir;
	QSETV3(G->self, fld::pos2, 395079, E(G->self)->pos1 + E(G->self)->movedir);
	// self.enemy.pos1 = self.pos1;
	QSETV3(E(G->self)->enemy, fld::pos1_x, 395083, E(G->self)->pos1);
	// self.enemy.pos2 = self.pos2;
	QSETV3(E(G->self)->enemy, fld::pos2, 395087, E(G->self)->pos2);
	// if(self.delay){
	if (E(G->self)->delay != 0.0f)
	{
		// self.think = func_slide_repeating_think;
		QSETI(G->self, fld::think, 395092, G->func_slide_repeating_think);
		// self.nextthink = self.ltime + self.delay;
		t0 = QI(E(G->self)->ltime + E(G->self)->delay);
		QSETF(G->self, fld::nextthink, 395097, QF(t0));
		// }
		QCPP_LEAVE(); return;
	}
	// func_slide_repeating_think();
	qc::func_slide_repeating_think();
	// }
	QCPP_LEAVE(); return;
}

// honey_endcam.qc:219
void func_slide_repeating_think ()
{
	QCPP_ENTERF(8315, 3);
	// setorigin(self, self.pos1);
	QSETV(OFS_PARM1, E(G->self)->pos1);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(395104, 2, 3); // setorigin
	// SUB_CalcMove(self.pos2, 128, func_slide_repeating_done);
	QSETV(OFS_PARM0, E(G->self)->pos2);
	F(OFS_PARM1) = 128.0f;
	I(OFS_PARM2) = G->func_slide_repeating_done;
	QCPP_CALL(395108, 3, qct::SUB_CalcMove);
	// }
	QCPP_LEAVE(); return;
}

// honey_endcam.qc:225
void func_slide_repeating_done ()
{
	QCPP_ENTERF(8316, 3);
	int oself;
	// oself = self;
	oself = G->self;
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
	G->self = oself;
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED func_slide_repeating (0.3 0.1 0.6) (? ? ?) (? ? ?)
*/
// honey_endcam.qc:245
void func_slide_repeating ()
{
	QCPP_ENTERF(8317, 10);
	glm::vec3 org;
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 395121, 0.0f);
	// self.movetype = MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 395123, G->AID_PLASMA_);
	// org = self.origin + self.pos1;
	org = E(G->self)->origin + E(G->self)->pos1;
	// setorigin(self, org);
	QBUILTIN(qb::setorigin, G->self, org);
	// setmodel(self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// if(!self.movedir) self.movedir= '128 0 128';
	if (qvnot(E(G->self)->movedir))
	{
		QSETV3(G->self, fld::movedir, 395137, glm::vec3(128.0f, 0.0f, 128.0f));
	}
	// self.use = func_slide_repeating_think_first;
	QSETI(G->self, fld::use, 395139, G->func_slide_repeating_think_first);
	// self.enemy = spawn();
	QBUILTIN(qb::spawn);
	QSETI(G->self, fld::enemy, 395142, I(OFS_RETURN));
	// self.enemy.owner = self;
	QSETI(E(G->self)->enemy, fld::owner, 395145, G->self);
	// setorigin(self.enemy, org);
	QBUILTIN(qb::setorigin, QF(E(G->self)->enemy), org);
	// setmodel(self.enemy, self.model);
	QBUILTIN(qb::setmodel, QF(E(G->self)->enemy), QF(E(G->self)->model));
	// self.enemy.movedir = self.movedir;
	QSETV3(E(G->self)->enemy, fld::movedir, 395155, E(G->self)->movedir);
	// self.enemy.speed = self.speed;
	QSETF(E(G->self)->enemy, fld::speed, 395159, E(G->self)->speed);
	// }
	QCPP_LEAVE(); return;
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
