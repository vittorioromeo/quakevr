// honey_subs.cpp -- the game code of QuakeC's honey_subs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int SUB_CalcMove_time = 8426;
constexpr int SUB_Activate = 8427;
constexpr int DelayCenterprint_think = 8432;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm misc_talk_wav {54050}; // "misc/talk.wav"
constexpr game::StrImm no_time_is_defined {62968}; // "No time is defined!"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// honey_subs.qc:2
void SUB_CalcMove_time (Ent self, glm::vec3 tdest, float traveltime, game::Fn func)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_CalcMove_time);
	glm::vec3 vdestdelta, v0;
	// if(!traveltime)
	if (!QI (traveltime))
	{
		// objerror("No time is defined!");
		bi::objerror (qstr::no_time_is_defined);
	}
	// self.think1 = func;
	self.set (&qfields::think1, func);
	// self.finaldest = tdest;
	self.set (&qfields::finaldest, tdest);
	// self.think = SUB_CalcMoveDone;
	self.set (&qfields::think, G->SUB_CalcMoveDone);
	// if(tdest == self.origin)
	if (qveq (tdest, self->origin))
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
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
void SUB_Activate (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SUB_Activate);
	// tmp = self;
	// self = e;
	const SelfScope selfScope (e);
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// self = tmp;
	// }
}

// honey_subs.qc:87
void DelayCenterprint_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DelayCenterprint_think);
	// centerprint(self.enemy, self.message);
	qc::centerprint (Ent (QI (self->enemy.bits ())), game::Str (QI (self->message.bits ())));
	// sound(self.enemy, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NORM);
	qc::sound (Ent (QI (self->enemy.bits ())), qk::CHAN_VOICE, qstr::misc_talk_wav, 1.0f, qk::ATTN_NORM);
	// }
}

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void SUB_CalcMove_time ()
{
	float* const qg = qcvm->globals;
	qc::SUB_CalcMove_time (game::self (), QV (OFS_PARM0), F (OFS_PARM1), game::Fn (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void SUB_Activate ()
{
	float* const qg = qcvm->globals;
	qc::SUB_Activate (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DelayCenterprint_think ()
{
	float* const qg = qcvm->globals;
	qc::DelayCenterprint_think (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
