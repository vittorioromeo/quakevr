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
	// VR_Stealth_Line(spot1, spot2, TRUE, self); // QVR: and grates, fences, glass under the stealth rules (vr_stealth.qc)
	qc::VR_Stealth_Line (spot1, spot2, G->TRUE_, self);
	// if(trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// visible_distance = vlen(spot2 - spot1);
		G->visible_distance = qbi::vlen (spot2 - spot1);
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// honey_ai.qc:39
float bbox_visible (Ent self, Ent client, glm::vec3 spot2)
{
	const FnFrame frame (fnum::bbox_visible);
	float res, bbox_scale;
	glm::vec3 spot1, bboxspot;
	// float bbox_scale = 1.25;
	bbox_scale = 1.25f;
	// spot1 = client.origin + client.view_ofs;
	spot1 = E (client)->origin + E (client)->view_ofs;
	// bboxspot_x = spot1_x + client.maxs_x * bbox_scale;
	bboxspot.x = spot1.x + (E (client)->maxs.x * bbox_scale);
	// bboxspot_y = spot1_y + client.maxs_y * bbox_scale;
	bboxspot.y = spot1.y + (E (client)->maxs.y * bbox_scale);
	// bboxspot_z = spot1_z;
	bboxspot.z = spot1.z;
	// res = point_visible(bboxspot, spot2);
	res = qc::point_visible (self, bboxspot, spot2);
	// if(res) return res;
	if (res != 0.0f)
	{
		return res;
	}
	// bboxspot_x = spot1_x + client.mins_x * bbox_scale;
	bboxspot.x = spot1.x + (E (client)->mins.x * bbox_scale);
	// bboxspot_y = spot1_y + client.maxs_y * bbox_scale;
	bboxspot.y = spot1.y + (E (client)->maxs.y * bbox_scale);
	// bboxspot_z = spot1_z;
	bboxspot.z = spot1.z;
	// res = point_visible(bboxspot, spot2);
	res = qc::point_visible (self, bboxspot, spot2);
	// if(res) return res;
	if (res != 0.0f)
	{
		return res;
	}
	// bboxspot_x = spot1_x + client.maxs_x * bbox_scale;
	bboxspot.x = spot1.x + (E (client)->maxs.x * bbox_scale);
	// bboxspot_y = spot1_y + client.mins_y * bbox_scale;
	bboxspot.y = spot1.y + (E (client)->mins.y * bbox_scale);
	// bboxspot_z = spot1_z;
	bboxspot.z = spot1.z;
	// res = point_visible(bboxspot, spot2);
	res = qc::point_visible (self, bboxspot, spot2);
	// if(res) return res;
	if (res != 0.0f)
	{
		return res;
	}
	// bboxspot_x = spot1_x + client.mins_x * bbox_scale;
	bboxspot.x = spot1.x + (E (client)->mins.x * bbox_scale);
	// bboxspot_y = spot1_y + client.mins_y * bbox_scale;
	bboxspot.y = spot1.y + (E (client)->mins.y * bbox_scale);
	// bboxspot_z = spot1_z;
	bboxspot.z = spot1.z;
	// res = point_visible(bboxspot, spot2);
	res = qc::point_visible (self, bboxspot, spot2);
	// if(res) return res;
	if (res != 0.0f)
	{
		return res;
	}
	// return FALSE;
	return 0.0f;
}

// honey_ai.qc:82
float infront_v (Ent self, glm::vec3 targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::infront_v);
	float dot;
	glm::vec3 vec;
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// vec = normalize(targ - self.origin);
	vec = qbi::normalize (targ - self->origin);
	// dot = vec * v_forward;
	dot = qdot (vec, G->v_forward);
	// if(dot > 0.4)
	if (dot > 0.400000006f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// honey_ai.qc:106
float canSee (Ent src, Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::canSee);
	float res;
	int oself;
	bool t0;
	// oself = self;
	oself = G->self.ofs ();
	// res = FALSE;
	res = G->cVR_OffHand;
	// self = src;
	G->self = src;
	// if(infront(targ))
	t0 = qc::infront (game::self (), targ) != 0.0f;
	if (t0)
	{
		// if(bbox_visible(targ, src.origin + src.view_ofs))
		t0 = qc::bbox_visible (game::self (), targ, E (src)->origin + E (src)->view_ofs) != 0.0f;
		if (t0)
		{
			// res = TRUE;
			res = G->TRUE_;
		}
		// self = oself;
	}
	G->self = Ent (oself);
	// return res;
	return res;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void point_visible ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::point_visible (game::self (), QV (OFS_PARM0), QV (OFS_PARM1));
}
void bbox_visible ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::bbox_visible (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void infront_v ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::infront_v (game::self (), QV (OFS_PARM0));
}
void canSee ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::canSee (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
} // namespace qct
