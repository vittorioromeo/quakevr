// honey_ai.cpp -- the game code of QuakeC's honey_ai.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/vr_stealth.h"
#include "gview/honey_ai.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int point_visible = 8292;
constexpr int bbox_visible = 8293;
constexpr int infront_v = 8294;
constexpr int canSee = 8295;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// honey_ai.qc:10
float point_visible (Ent self, glm::vec3 spot1, glm::vec3 spot2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::point_visible);
	// QVR: and grates, fences, glass under the stealth rules (vr_stealth.qc)
	qc::VR_Stealth_Line (spot1, spot2, 1.0f, self);
	if (G->trace_inopen && G->trace_inwater)
	{
		return 0.0f;
	}
	if (G->trace_fraction == 1.0f)
	{
		G->visible_distance = qbi::vlen (spot2 - spot1);
		return 1.0f;
	}
	return 0.0f;
}

// honey_ai.qc:39
float bbox_visible (Ent self, Ent client, glm::vec3 spot2)
{
	const FnFrame frame (fnum::bbox_visible);
	glm::vec3 bboxspot;
	float bbox_scale = 1.25f;
	glm::vec3 spot1 = E (client)->origin + E (client)->view_ofs;
	bboxspot.x = spot1.x + (E (client)->maxs.x * bbox_scale);
	bboxspot.y = spot1.y + (E (client)->maxs.y * bbox_scale);
	bboxspot.z = spot1.z;
	float res = qc::point_visible (self, bboxspot, spot2);
	if (res != 0.0f)
	{
		return res;
	}
	bboxspot.x = spot1.x + (E (client)->mins.x * bbox_scale);
	bboxspot.y = spot1.y + (E (client)->maxs.y * bbox_scale);
	bboxspot.z = spot1.z;
	res = qc::point_visible (self, bboxspot, spot2);
	if (res != 0.0f)
	{
		return res;
	}
	bboxspot.x = spot1.x + (E (client)->maxs.x * bbox_scale);
	bboxspot.y = spot1.y + (E (client)->mins.y * bbox_scale);
	bboxspot.z = spot1.z;
	res = qc::point_visible (self, bboxspot, spot2);
	if (res != 0.0f)
	{
		return res;
	}
	bboxspot.x = spot1.x + (E (client)->mins.x * bbox_scale);
	bboxspot.y = spot1.y + (E (client)->mins.y * bbox_scale);
	bboxspot.z = spot1.z;
	res = qc::point_visible (self, bboxspot, spot2);
	if (res != 0.0f)
	{
		return res;
	}
	return 0.0f;
}

// honey_ai.qc:82
float infront_v (Ent self, glm::vec3 targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::infront_v);
	bi::makevectors (self->angles);
	glm::vec3 vec = qbi::normalize (targ - self->origin);
	float dot = qdot (vec, G->v_forward);
	if (dot > 0.400000006f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// honey_ai.qc:106
float canSee (Ent src, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::canSee);
	int oself = G->self.ofs ();
	float res = 0.0f;
	G->self = src;
	if (qc::infront (game::self (), targ) != 0.0f)
	{
		if (qc::bbox_visible (game::self (), targ, E (src)->origin + E (src)->view_ofs) != 0.0f)
		{
			res = 1.0f;
		}
	}
	G->self = Ent (oself);
	return res;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
