// honey_subs.cpp -- the game code of QuakeC's honey_subs.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int think1 = 520;
constexpr int finaldest = 521;
constexpr int think = 44;
constexpr int velocity = 16;
constexpr int nextthink = 46;
constexpr int target = 90;
constexpr int delay = 512;
constexpr int killtarget = 459;
constexpr int message = 99;
constexpr int enemy = 75;
} // namespace fld
namespace qb
{
constexpr int objerror = 10;
constexpr int spawn = 13;
} // namespace qb
} // namespace

namespace qc
{

// honey_subs.qc:2
void SUB_CalcMove_time (glm::vec3 tdest, float traveltime, int func)
{
	QCPP_ENTERF(8426, 1);
	glm::vec3 vdestdelta, v0;
	// if(!traveltime)
	if (!QI(traveltime))
	{
		// objerror("No time is defined!");
		QBUILTIN(qb::objerror, QSTR(62968, "No time is defined!"));
	}
	// self.think1 = func;
	QSETI(G->self, fld::think1, 399119, func);
	// self.finaldest = tdest;
	QSETV3(G->self, fld::finaldest, 399121, tdest);
	// self.think = SUB_CalcMoveDone;
	QSETI(G->self, fld::think, 399123, G->SUB_CalcMoveDone);
	// if(tdest == self.origin)
	if (qveq(tdest, E(G->self)->origin))
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 399128, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.nextthink = self.ltime + traveltime;
		QSETF(G->self, fld::nextthink, 399132, E(G->self)->ltime + traveltime);
		// return;
		QCPP_LEAVE(); return;
	}
	// vdestdelta = tdest - self.origin;
	vdestdelta = tdest - E(G->self)->origin;
	// self.nextthink = self.ltime + traveltime;
	QSETF(G->self, fld::nextthink, 399139, E(G->self)->ltime + traveltime);
	// self.velocity = vdestdelta * (1/traveltime);    // qcc won't take vec/float
	v0 = vdestdelta * (1.0f / traveltime);
	QSETV3(G->self, fld::velocity, 399143, v0);
	// }
	QCPP_LEAVE(); return;
}

// honey_subs.qc:31
void SUB_Activate (int e)
{
	QCPP_ENTERF(8427, 3);
	int t0;
	// tmp = self;
	t0 = G->self;
	// self = e;
	G->self = e;
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self = tmp;
	G->self = t0;
	// }
	QCPP_LEAVE(); return;
}

// honey_subs.qc:41
void SUB_Trigger (int t)
{
	QCPP_ENTERF(8428, 7);
	float oldD;
	// activator = self;
	G->activator = G->self;
	// self.target = t;
	QSETI(G->self, fld::target, 399152, t);
	// oldD = self.delay;
	oldD = E(G->self)->delay;
	// self.delay = 0;
	QSETF(G->self, fld::delay, 399155, 0.0f);
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.delay = oldD;
	QSETF(G->self, fld::delay, 399158, oldD);
	// }
	QCPP_LEAVE(); return;
}

// honey_subs.qc:52
void SUB_KillTrigger (int t, int kt)
{
	QCPP_ENTERF(8429, 9);
	float oldD;
	// activator = self;
	G->activator = G->self;
	// self.target = t;
	QSETI(G->self, fld::target, 399162, t);
	// self.killtarget = kt;
	QSETI(G->self, fld::killtarget, 399164, kt);
	// oldD = self.delay;
	oldD = E(G->self)->delay;
	// self.delay = 0;
	QSETF(G->self, fld::delay, 399167, 0.0f);
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.delay = oldD;
	QSETF(G->self, fld::delay, 399170, oldD);
	// }
	QCPP_LEAVE(); return;
}

// honey_subs.qc:64
void SUB_DelayTrigger (int t, float d)
{
	QCPP_ENTERF(8430, 7);
	float oldD;
	// activator = self;
	G->activator = G->self;
	// self.target = t;
	QSETI(G->self, fld::target, 399174, t);
	// oldD = self.delay;
	oldD = E(G->self)->delay;
	// self.delay = d;
	QSETF(G->self, fld::delay, 399177, d);
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.delay = oldD;
	QSETF(G->self, fld::delay, 399180, oldD);
	// }
	QCPP_LEAVE(); return;
}

// honey_subs.qc:75
void SUB_DelayKillTrigger (int t, int kt, float d)
{
	QCPP_ENTERF(8431, 9);
	float oldD;
	// activator = self;
	G->activator = G->self;
	// self.target = t;
	QSETI(G->self, fld::target, 399184, t);
	// self.killtarget = kt;
	QSETI(G->self, fld::killtarget, 399186, kt);
	// oldD = self.delay;
	oldD = E(G->self)->delay;
	// self.delay = d;
	QSETF(G->self, fld::delay, 399189, d);
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.delay = oldD;
	QSETF(G->self, fld::delay, 399192, oldD);
	// }
	QCPP_LEAVE(); return;
}

// honey_subs.qc:87
void DelayCenterprint_think ()
{
	QCPP_ENTERF(8432, 3);
	// centerprint(self.enemy, self.message);
	F(OFS_PARM0) = QF(E(G->self)->enemy);
	F(OFS_PARM1) = QF(E(G->self)->message);
	QCPP_CALL(399197, 2, qct::centerprint);
	// sound(self.enemy, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NORM);
	F(OFS_PARM0) = QF(E(G->self)->enemy);
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(54050, "misc/talk.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(399203, 5, qct::sound);
	// }
	QCPP_LEAVE(); return;
}

// honey_subs.qc:93
void SUB_DelayCenterprint (int to, int msg, float dly)
{
	QCPP_ENTERF(8433, 2);
	int t;
	// if(dly){
	if (dly != 0.0f)
	{
		// t = spawn();
		t = QBUILTINI(qb::spawn);
		// t.message = msg;
		QSETI(t, fld::message, 399209, msg);
		// t.enemy = to;
		QSETI(t, fld::enemy, 399211, to);
		// t.think = DelayCenterprint_think;
		QSETI(t, fld::think, 399213, G->DelayCenterprint_think);
		// t.nextthink = time + dly;
		QSETF(t, fld::nextthink, 399216, G->time + dly);
		// return;
		QCPP_LEAVE(); return;
	}
	// centerprint(to, msg);
	qc::centerprint(to, msg);
	// sound(to, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NORM);
	qc::sound(to, G->VR_ATT_DAGGER_, QSTR(54050, "misc/talk.wav"), 1.0f, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

// honey_subs.qc:108
void SUB_DelayCall (int t, float d)
{
	QCPP_ENTERF(8434, 7);
	// self.think = t;
	QSETI(G->self, fld::think, 399229, t);
	// self.nextthink = self.ltime + d;
	QSETF(G->self, fld::nextthink, 399233, E(G->self)->ltime + d);
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void SUB_CalcMove_time ()
{
	float *const qg = qcvm->globals;
	qc::SUB_CalcMove_time (QV(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
	QCPP_DONEG();
}
void SUB_Activate ()
{
	float *const qg = qcvm->globals;
	qc::SUB_Activate (I(OFS_PARM0));
	QCPP_DONEG();
}
void SUB_Trigger ()
{
	float *const qg = qcvm->globals;
	qc::SUB_Trigger (I(OFS_PARM0));
	QCPP_DONEG();
}
void SUB_KillTrigger ()
{
	float *const qg = qcvm->globals;
	qc::SUB_KillTrigger (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void SUB_DelayTrigger ()
{
	float *const qg = qcvm->globals;
	qc::SUB_DelayTrigger (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void SUB_DelayKillTrigger ()
{
	float *const qg = qcvm->globals;
	qc::SUB_DelayKillTrigger (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void DelayCenterprint_think ()
{
	float *const qg = qcvm->globals;
	qc::DelayCenterprint_think ();
	QCPP_DONEG();
}
void SUB_DelayCenterprint ()
{
	float *const qg = qcvm->globals;
	qc::SUB_DelayCenterprint (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void SUB_DelayCall ()
{
	float *const qg = qcvm->globals;
	qc::SUB_DelayCall (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct
