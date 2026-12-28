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
	if (cnt < 0.0f)
	{
		cnt = 0.0f;
	}
	if (cnt > 32.0f)
	{
		cnt = 32.0f;
	}
	if (cnt == self->count)
	{
		return cnt;
	}
	while (frame.turn () && (cnt < self->count))
	{
		e = E (self->chain)->chain.ofs ();
		if (QCPP_SEQ (E (self->chain)->classname, qstr::misc_rope_segment))
		{
			bi::remove (self->chain);
		}
		self.set (&qfields::chain, Ent (e));
		self.set (&qfields::count, self->count + -1.0f);
	}
	while (frame.turn () && (cnt > self->count))
	{
		e = bi::spawn ().ofs ();
		Ent (e).set (&qfields::classname, qstr::misc_rope_segment);
		Ent (e).set (&qfields::solid, qk::SOLID_NOT);
		Ent (e).set (&qfields::takedamage, qk::DAMAGE_NO);
		Ent (e).set (&qfields::movetype, qk::MOVETYPE_NONE);
		bi::setsize (Ent (e), glm::vec3 (-4.0f, -4.0f, 0.0f), glm::vec3 (4.0f, 4.0f, 128.0f));
		bi::setmodel (Ent (e), Str (G->misc_rope_mdl));
		Ent (e).set (&qfields::frame, 3.0f);
		Ent (e).set (&qfields::skin, self->skin);
		Ent (e).set (&qfields::chain, self->chain);
		self.set (&qfields::chain, Ent (e));
		self.set (&qfields::count, self->count + 1.0f);
	}
	return cnt;
}

// vr_mg_rope.qc:60
void MG_misc_rope_tick (Ent self, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_misc_rope_tick);
	bi::traceline (self->oldorigin, self->oldorigin + qk::tdist, 1.0f, self);
	glm::vec3 top_pos = G->trace_endpos;
	bi::traceline (self->oldorigin, self->oldorigin - qk::tdist, 1.0f, self);
	float dist = qbi::vlen (G->trace_endpos - top_pos);
	float num_segments = qbi::floor (dist / 32.0f);
	float num_models = qbi::floor (num_segments / 4.0f);
	num_models = qc::MG_misc_rope_spawn_models (self, num_models);
	int e = self->chain.ofs ();
	while (frame.turn () && (num_models > 0.0f))
	{
		bi::setorigin (Ent (e), G->trace_endpos);
		G->trace_endpos = G->trace_endpos + glm::vec3 (0.0f, 0.0f, 128.0f);
		e = E (e)->chain.ofs ();
		num_models = num_models + -1.0f;
		num_segments = num_segments - 4.0f;
	}
	bi::setorigin (self, G->trace_endpos);
	self.set (&qfields::frame, num_segments);
	glm::vec3 sz = glm::vec3 (4.0f, 4.0f, 32.0f);
	sz.z = 32.0f * (num_segments + 1.0f);
	bi::setsize (self, glm::vec3 (-4.0f, -4.0f, 0.0f), sz);
}

// vr_mg_rope.qc:91
void misc_rope (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_rope);
	if (!QI (qc::MG_WorldGuard (self)))
	{
		return;
	}
	bi::precache_model (Str (G->misc_rope_mdl));
	bi::setmodel (self, Str (G->misc_rope_mdl));
	self.set (&qfields::oldorigin, self->origin);
	self.set (&qfields::count, 0.0f);
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setsize (self, glm::vec3 (-4.0f, -4.0f, 0.0f), glm::vec3 (4.0f, 4.0f, 32.0f));
	self.set (&qfields::MG_tick, game::Fn (fnum::MG_misc_rope_tick));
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
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
