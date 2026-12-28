// vr_mg_rope.cpp -- the game code of QuakeC's vr_mg_rope.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg.h"
#include "decls/vr.h"
#include "gview/vr_mg_rope.h"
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
constexpr int MG_misc_rope_spawn_models = 1771;
constexpr int MG_misc_rope_tick = 1772;
constexpr int misc_rope = 1773;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm misc_rope_segment {55458}; // "misc_rope_segment"
constexpr game::StrImm vr_pole {53487}; // "vr_pole" (sysprefs2)
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg_rope.qc:25
float MG_misc_rope_spawn_models (Ent self, float cnt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_misc_rope_spawn_models);
	int e;
	// if(cnt < 0) cnt = 0;
	if (cnt < 0.0f)
	{
		cnt = 0.0f;
	}
	// if(cnt > 32) cnt = 32;
	if (cnt > 32.0f)
	{
		cnt = 32.0f;
	}
	// if(cnt == self.count) return cnt;
	if (cnt == self->count)
	{
		return cnt;
	}
	// while(cnt < self.count)
	for (;;)
	{
		frame.loop ();
		if (!(cnt < self->count))
			break;
		// e = self.chain.chain;
		e = E (self->chain)->chain.ofs ();
		// if(self.chain.classname == "misc_rope_segment")
		if (QCPP_SEQ (E (self->chain)->classname, qstr::misc_rope_segment))
		{
			// remove(self.chain);
			bi::remove (self->chain);
		}
		// self.chain = e;
		self.set (&qfields::chain, Ent (e));
		// self.count--;
		self.set (&qfields::count, self->count + -1.0f);
	}
	// }
	// while(cnt > self.count)
	for (;;)
	{
		frame.loop ();
		if (!(cnt > self->count))
			break;
		// e = spawn();
		e = bi::spawn ().ofs ();
		// e.classname = "misc_rope_segment";
		Ent (e).set (&qfields::classname, qstr::misc_rope_segment);
		// e.solid = SOLID_NOT;
		Ent (e).set (&qfields::solid, 0.0f);
		// e.takedamage = DAMAGE_NO;
		Ent (e).set (&qfields::takedamage, 0.0f);
		// e.movetype = MOVETYPE_NONE;
		Ent (e).set (&qfields::movetype, 0.0f);
		// setsize(e, '-4 -4 0', '4 4 128');
		bi::setsize (Ent (e), glm::vec3 (-4.0f, -4.0f, 0.0f), glm::vec3 (4.0f, 4.0f, 128.0f));
		// setmodel(e, misc_rope_mdl);
		bi::setmodel (Ent (e), Str (G->misc_rope_mdl));
		// e.frame = 3;
		Ent (e).set (&qfields::frame, 3.0f);
		// e.skin = self.skin;
		Ent (e).set (&qfields::skin, self->skin);
		// e.chain = self.chain;
		Ent (e).set (&qfields::chain, self->chain);
		// self.chain = e;
		self.set (&qfields::chain, Ent (e));
		// self.count++;
		self.set (&qfields::count, self->count + 1.0f);
	}
	// }
	// return cnt;
	return cnt;
}

// vr_mg_rope.qc:60
void MG_misc_rope_tick (Ent self, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_misc_rope_tick);
	float dist, num_segments, num_models;
	int e;
	glm::vec3 top_pos, sz;
	// traceline(self.oldorigin, self.oldorigin + tdist, TRUE, self);
	bi::traceline (self->oldorigin, self->oldorigin + qk::tdist, 1.0f, self);
	// top_pos = trace_endpos;
	top_pos = G->trace_endpos;
	// traceline(self.oldorigin, self.oldorigin - tdist, TRUE, self);
	bi::traceline (self->oldorigin, self->oldorigin - qk::tdist, 1.0f, self);
	// float dist = vlen(trace_endpos - top_pos);
	dist = qbi::vlen (G->trace_endpos - top_pos);
	// float num_segments = floor(dist / 32);
	num_segments = qbi::floor (dist / 32.0f);
	// float num_models = floor(num_segments / 4);
	num_models = qbi::floor (num_segments / 4.0f);
	// num_models = MG_misc_rope_spawn_models(num_models);
	num_models = qc::MG_misc_rope_spawn_models (self, num_models);
	// e = self.chain;
	e = self->chain.ofs ();
	// while(num_models > 0)
	for (;;)
	{
		frame.loop ();
		if (!(num_models > 0.0f))
			break;
		// setorigin(e, trace_endpos);
		bi::setorigin (Ent (e), G->trace_endpos);
		// trace_endpos += '0 0 128';
		G->trace_endpos = G->trace_endpos + glm::vec3 (0.0f, 0.0f, 128.0f);
		// e = e.chain;
		e = E (e)->chain.ofs ();
		// num_models--;
		num_models = num_models + -1.0f;
		// num_segments -= 4;
		num_segments = num_segments - 4.0f;
	}
	// }
	// setorigin(self, trace_endpos);
	bi::setorigin (self, G->trace_endpos);
	// self.frame = num_segments;
	self.set (&qfields::frame, num_segments);
	// vector sz = '4 4 32';
	sz = glm::vec3 (4.0f, 4.0f, 32.0f);
	// sz_z = 32 * (num_segments + 1);
	sz.z = 32.0f * (num_segments + 1.0f);
	// setsize(self, '-4 -4 0', sz);
	bi::setsize (self, glm::vec3 (-4.0f, -4.0f, 0.0f), sz);
	// }
}

// vr_mg_rope.qc:91
void misc_rope (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_rope);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard (self);
	if (!QI (t0))
	{
		return;
	}
	// precache_model(misc_rope_mdl);
	bi::precache_model (Str (G->misc_rope_mdl));
	// setmodel(self, misc_rope_mdl);
	bi::setmodel (self, Str (G->misc_rope_mdl));
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// self.count = 0;
	self.set (&qfields::count, 0.0f);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setsize(self, '-4 -4 0', '4 4 32');
	bi::setsize (self, glm::vec3 (-4.0f, -4.0f, 0.0f), glm::vec3 (4.0f, 4.0f, 32.0f));
	// self.MG_tick = MG_misc_rope_tick;
	self.set (&qfields::MG_tick, G->MG_misc_rope_tick);
	// MG_RegisterFrameTickEntity(self);
	qc::MG_RegisterFrameTickEntity (self);
	// QVR (sysprefs2, A Loco 9): climbable. A pole along it with the climbing capability 3 (the engine's pole, drawn
	// by this rope's model, a rope's sounds: vr_climbrope.cpp climbable), from just under what is over it down to the
	// floor, as MG_misc_rope_tick hangs the model; its owner the rope.
	bi::traceline (self->origin, self->origin + glm::vec3 (0.0f, 0.0f, 4096.0f), 1.0f, self);
	const glm::vec3 top = G->trace_endpos - glm::vec3 (0.0f, 0.0f, 1.0f);
	const Ent pole = bi::spawn ();
	pole.set (&qfields::classname, qstr::vr_pole);
	pole.set (&qfields::vr_climbable, 3.0f);
	pole.set (&qfields::owner, self);
	pole.set (&qfields::origin, top);
	qc::vr_pole (pole);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG_misc_rope_spawn_models ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG_misc_rope_spawn_models (game::self (), F (OFS_PARM0));
}
void MG_misc_rope_tick ()
{
	float* const qg = qcvm->globals;
	qc::MG_misc_rope_tick (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void misc_rope ()
{
	float* const qg = qcvm->globals;
	qc::misc_rope (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
