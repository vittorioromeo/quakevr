// honey_subs.cpp -- the game code of QuakeC's honey_subs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/honey_subs.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
constexpr int objerror = 10;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int SUB_CalcMove_time = 8426;
constexpr int SUB_Activate = 8427;
constexpr int DelayCenterprint_think = 8432;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// honey_subs.qc:2
void SUB_CalcMove_time (glm::vec3 tdest, float traveltime, int func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMove_time, 1);
	const Ent self = game::self ();
	glm::vec3 vdestdelta, v0;
	// if(!traveltime)
	if (!QI(traveltime))
	{
		// objerror("No time is defined!");
		QBUILTIN(qb::objerror, QSTR(62968, "No time is defined!"));
	}
	// self.think1 = func;
	self.set (&qfields::think1, game::Fn (func));
	// self.finaldest = tdest;
	self.set (&qfields::finaldest, tdest);
	// self.think = SUB_CalcMoveDone;
	self.set (&qfields::think, G->SUB_CalcMoveDone);
	// if(tdest == self.origin)
	if (qveq(tdest, self->origin))
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.nextthink = self.ltime + traveltime;
		self.set (&qfields::nextthink, self->ltime + traveltime);
		// return;
		return;
	}
	// vdestdelta = tdest - self.origin;
	vdestdelta = tdest - self->origin;
	// self.nextthink = self.ltime + traveltime;
	self.set (&qfields::nextthink, self->ltime + traveltime);
	// self.velocity = vdestdelta * (1/traveltime);    // qcc won't take vec/float
	v0 = vdestdelta * (1.0f / traveltime);
	self.set (&qfields::velocity, v0);
	// }
}

// honey_subs.qc:31
void SUB_Activate (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_Activate, 3);
	int t0;
	// tmp = self;
	t0 = G->self.ofs ();
	// self = e;
	G->self = Ent (e);
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self = tmp;
	G->self = Ent (t0);
	// }
}

// honey_subs.qc:87
void DelayCenterprint_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DelayCenterprint_think, 3);
	const Ent self = game::self ();
	// centerprint(self.enemy, self.message);
	F(OFS_PARM0) = self->enemy.bits ();
	F(OFS_PARM1) = self->message.bits ();
	QCPP_CALL(399197, 2, qct::centerprint);
	// sound(self.enemy, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NORM);
	F(OFS_PARM0) = self->enemy.bits ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(54050, "misc/talk.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(399203, 5, qct::sound);
	// }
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
