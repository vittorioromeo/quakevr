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
void DelayCenterprint_think ()
{
	float *const qg = qcvm->globals;
	qc::DelayCenterprint_think ();
	QCPP_DONEG();
}
} // namespace qct
