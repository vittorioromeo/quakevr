// vr_mg_rope.cpp -- the game code of QuakeC's vr_mg_rope.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int chain = 60;
constexpr int count = 527;
constexpr int classname = 28;
constexpr int solid = 9;
constexpr int takedamage = 59;
constexpr int movetype = 8;
constexpr int frame = 30;
constexpr int skin = 31;
constexpr int oldorigin = 13;
constexpr int MG_tick = 1962;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int setmodel = 4;
constexpr int traceline = 15;
constexpr int setorigin = 3;
constexpr int precache_model = 19;
} // namespace qb
} // namespace

namespace qc
{

// vr_mg_rope.qc:25
float MG_misc_rope_spawn_models (float cnt)
{
	QCPP_ENTERF(1771, 2);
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
	if (cnt == E(G->self)->count)
	{
		return QRET(cnt);
	}
	// while(cnt < self.count)
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(cnt < E(G->self)->count)) break;
		// e = self.chain.chain;
		e = E(E(G->self)->chain)->chain;
		// if(self.chain.classname == "misc_rope_segment")
		if (QCPP_SEQ(E(E(G->self)->chain)->classname, QSTR(55458, "misc_rope_segment")))
		{
			// remove(self.chain);
			QBUILTIN(qb::remove, QF(E(G->self)->chain));
		}
		// self.chain = e;
		QSETI(G->self, fld::chain, 149934, e);
		// self.count--;
		QSETF(G->self, fld::count, 149938, E(G->self)->count + -1.0f);
	}
	// }
	// while(cnt > self.count)
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(cnt > E(G->self)->count)) break;
		// e = spawn();
		e = QBUILTINI(qb::spawn);
		// e.classname = "misc_rope_segment";
		QSETI(e, fld::classname, 149946, QSTR(55458, "misc_rope_segment"));
		// e.solid = SOLID_NOT;
		QSETF(e, fld::solid, 149948, 0.0f);
		// e.takedamage = DAMAGE_NO;
		QSETF(e, fld::takedamage, 149950, 0.0f);
		// e.movetype = MOVETYPE_NONE;
		QSETF(e, fld::movetype, 149952, 0.0f);
		// setsize(e, '-4 -4 0', '4 4 128');
		QBUILTIN(qb::setsize, e, glm::vec3(-4.0f, -4.0f, 0.0f), glm::vec3(4.0f, 4.0f, 128.0f));
		// setmodel(e, misc_rope_mdl);
		QBUILTIN(qb::setmodel, e, G->misc_rope_mdl);
		// e.frame = 3;
		QSETF(e, fld::frame, 149961, 3.0f);
		// e.skin = self.skin;
		QSETF(e, fld::skin, 149964, E(G->self)->skin);
		// e.chain = self.chain;
		QSETI(e, fld::chain, 149967, E(G->self)->chain);
		// self.chain = e;
		QSETI(G->self, fld::chain, 149969, e);
		// self.count++;
		QSETF(G->self, fld::count, 149973, E(G->self)->count + 1.0f);
	}
	// }
	// return cnt;
	return QRET(cnt);
}

// vr_mg_rope.qc:60
void MG_misc_rope_tick (float)
{
	QCPP_ENTERF(1772, 7);
	float dist, num_segments, num_models;
	int e;
	glm::vec3 top_pos, sz;
	// traceline(self.oldorigin, self.oldorigin + tdist, TRUE, self);
	QBUILTIN(qb::traceline, E(G->self)->oldorigin, E(G->self)->oldorigin + G->tdist, G->TRUE_, G->self);
	// top_pos = trace_endpos;
	top_pos = G->trace_endpos;
	// traceline(self.oldorigin, self.oldorigin - tdist, TRUE, self);
	QBUILTIN(qb::traceline, E(G->self)->oldorigin, E(G->self)->oldorigin - G->tdist, G->TRUE_, G->self);
	// float dist = vlen(trace_endpos - top_pos);
	dist = qbi::vlen(G->trace_endpos - top_pos);
	// float num_segments = floor(dist / 32);
	num_segments = qbi::floor(dist / 32.0f);
	// float num_models = floor(num_segments / 4);
	num_models = qbi::floor(num_segments / 4.0f);
	// num_models = MG_misc_rope_spawn_models(num_models);
	num_models = qc::MG_misc_rope_spawn_models(num_models);
	// e = self.chain;
	e = E(G->self)->chain;
	// while(num_models > 0)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(num_models > 0.0f)) break;
		// setorigin(e, trace_endpos);
		QBUILTIN(qb::setorigin, e, G->trace_endpos);
		// trace_endpos += '0 0 128';
		G->trace_endpos = G->trace_endpos + glm::vec3(0.0f, 0.0f, 128.0f);
		// e = e.chain;
		e = E(e)->chain;
		// num_models--;
		num_models = num_models + -1.0f;
		// num_segments -= 4;
		num_segments = num_segments - 4.0f;
	}
	// }
	// setorigin(self, trace_endpos);
	QBUILTIN(qb::setorigin, G->self, G->trace_endpos);
	// self.frame = num_segments;
	QSETF(G->self, fld::frame, 150018, num_segments);
	// vector sz = '4 4 32';
	sz = glm::vec3(4.0f, 4.0f, 32.0f);
	// sz_z = 32 * (num_segments + 1);
	sz.z = 32.0f * (num_segments + 1.0f);
	// setsize(self, '-4 -4 0', sz);
	QBUILTIN(qb::setsize, G->self, glm::vec3(-4.0f, -4.0f, 0.0f), sz);
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_rope.qc:91
void misc_rope ()
{
	QCPP_ENTERF(1773, 1);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// precache_model(misc_rope_mdl);
	QBUILTIN(qb::precache_model, G->misc_rope_mdl);
	// setmodel(self, misc_rope_mdl);
	QBUILTIN(qb::setmodel, G->self, G->misc_rope_mdl);
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 150038, E(G->self)->origin);
	// self.count = 0;
	QSETF(G->self, fld::count, 150040, 0.0f);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 150042, 0.0f);
	// self.takedamage = DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 150044, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 150046, 0.0f);
	// setsize(self, '-4 -4 0', '4 4 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-4.0f, -4.0f, 0.0f), glm::vec3(4.0f, 4.0f, 32.0f));
	// self.MG_tick = MG_misc_rope_tick;
	QSETI(G->self, fld::MG_tick, 150052, G->MG_misc_rope_tick);
	// MG_RegisterFrameTickEntity(self);
	qc::MG_RegisterFrameTickEntity(G->self);
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG_misc_rope_spawn_models ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG_misc_rope_spawn_models (F(OFS_PARM0));
}
void MG_misc_rope_tick ()
{
	float *const qg = qcvm->globals;
	qc::MG_misc_rope_tick (F(OFS_PARM0));
	QCPP_DONEG();
}
void misc_rope ()
{
	float *const qg = qcvm->globals;
	qc::misc_rope ();
	QCPP_DONEG();
}
} // namespace qct
