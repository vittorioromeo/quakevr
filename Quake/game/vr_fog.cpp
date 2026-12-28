// vr_fog.cpp -- the game code of QuakeC's vr_fog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr_mg.h"
#include "decls/vr_util.h"
#include "gview/vr_fog.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
constexpr int fog_info_entity = 1969;
constexpr int target = 90;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Fog_Set = 1718;
constexpr int VR_Fog_InfoEntity = 1719;
constexpr int VR_Fog_PushFrom = 1720;
constexpr int info_fog = 1721;
constexpr int MG_trigger_fog_activate = 1722;
constexpr int MG_trigger_fog_use = 1723;
constexpr int trigger_fog = 1724;
constexpr int MG_trigger_fog_transition_touch_get_tween = 1725;
constexpr int MG_trigger_fog_transition_touch = 1726;
constexpr int trigger_fog_transition = 1727;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm info_fog {55388}; // "info_fog"
constexpr game::StrImm invalid_style_for_trigger_fog_transition {
    55390}; // "Invalid style for trigger_fog_transition. Needs to be 0, ..."
constexpr game::StrImm player {53483}; // "player"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_fog.qc:27
void VR_Fog_Set (Ent client, float density, glm::vec3 color, float transitionTime)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Fog_Set);
	client.set (&qfields::MG_fog_valid, 1.0f);
	client.set (&qfields::fog_density, density);
	client.set (&qfields::fog_color, color);
	const to::Whom them = to::one (client);
	// svc_fog: density/R/G/B bytes and hundredths-of-a-second short
	qc::WriteByte (them, 41.0f);
	int t0 = QI (qc::clamp (density, 0.0f, 1.0f) * 255.0f);
	qc::WriteByte (them, qbi::floor (QF (t0) + 0.5f));
	t0 = QI (qc::clamp (color.x, 0.0f, 1.0f) * 255.0f);
	qc::WriteByte (them, qbi::floor (QF (t0) + 0.5f));
	t0 = QI (qc::clamp (color.y, 0.0f, 1.0f) * 255.0f);
	qc::WriteByte (them, qbi::floor (QF (t0) + 0.5f));
	t0 = QI (qc::clamp (color.z, 0.0f, 1.0f) * 255.0f);
	qc::WriteByte (them, qbi::floor (QF (t0) + 0.5f));
	t0 = QI (qc::clamp (transitionTime, 0.0f, 327.670013f) * 100.0f);
	qc::WriteShort (them, qbi::floor (QF (t0) + 0.5f));
}

// vr_fog.qc:43
Ent VR_Fog_InfoEntity (Ent e, int field)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Fog_InfoEntity);
	if (QI (QCPP_SNE (QCPP_LOAD (e, field), qstr::empty)))
	{
		e = bi::find (G->world, fld::targetname, Str (QI (QCPP_LOADF (e, field))));
		if (QCPP_SEQ (E (e)->classname, qstr::info_fog))
		{
			return e;
		}
	}
	return G->world;
}

// vr_fog.qc:55
float VR_Fog_PushFrom (Ent client, Ent source, float transitionTime)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Fog_PushFrom);
	if (QI (QCPP_SNE (E (client)->classname, qstr::player)))
	{
		return 0.0f;
	}
	source = qc::VR_Fog_InfoEntity (source, fld::fog_info_entity);
	if (!source)
	{
		return 0.0f;
	}
	int t0 = QI (E (source)->fog_density);
	glm::vec3 v0 = E (source)->fog_color;
	float t1 = qdot (v0, v0);
	if (QF (t0) || t1 || (float)((int)E (source)->spawnflags & (int)qk::MG_FORCE_SET_FOG))
	{
		qc::VR_Fog_Set (client, E (source)->fog_density, E (source)->fog_color, transitionTime);
		return 1.0f;
	}
	return 0.0f;
}

/*QUAKED info_fog (0.5 .5 .8) (-8 -8 -8) (8 8 8)
Fog value definition
wait: fog density
dest: fog color
*/
// vr_fog.qc:75
void info_fog (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_fog);
	if (!QI (qc::MG_WorldGuard (self)))
	{
		return;
	}
	if (!QI (self->fog_density))
	{
		self.set (&qfields::fog_density, 0.0500000007f);
	}
	// Not in 0..1 range?
	if (((self->fog_color.x > 1.0f) || (self->fog_color.y > 1.0f)) || self->fog_color.z > 1.0f)
	{
		self.set (&qfields::fog_color, self->fog_color * 0.00392156886f);
	}
}

// vr_fog.qc:86
void MG_trigger_fog_activate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_trigger_fog_activate);
	if (self == E (G->other)->fog_active_fog_trigger)
	{
		return;
	}
	// Yoder add, 27/09/2020 to fix crash
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	G->other.set (&qfields::fog_active_fog_trigger, self);
	qc::VR_Fog_PushFrom (G->other, self, self->delay);
}

// vr_fog.qc:99
void MG_trigger_fog_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_trigger_fog_use);
	int oother = G->other.ofs ();
	G->other = G->activator;
	qc::MG_trigger_fog_activate (self);
	G->other = Ent (oother);
}

/*QUAKED trigger_fog (0.5 .5 .8) (? ? ?) (? ? ?)
Trigger to transition fog
fog_info_entity: info_fog that contains values this trigger should use.
delay: time to fade the transition over
*/
// vr_fog.qc:106
void trigger_fog (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_fog);
	if (!QI (qc::MG_WorldGuard (self)))
	{
		return;
	}
	if (G->coop || G->deathmatch)
	{
		bi::remove (self);
		return;
	}
	if (!QI (self->delay))
	{
		self.set (&qfields::delay, 0.5f);
	}
	self.set (&qfields::use, game::Fn (fnum::MG_trigger_fog_use));
	if (!QI ((float)((int)self->spawnflags & (int)qk::MG_SPAWNFLAG_NOTOUCH)))
	{
		self.set (&qfields::touch, game::Fn (fnum::MG_trigger_fog_activate));
	}
	qc::InitTrigger (self);
}

// vr_fog.qc:128
float MG_trigger_fog_transition_touch_get_tween (Ent self, Ent pl)
{
	const FnFrame frame (fnum::MG_trigger_fog_transition_touch_get_tween);
	glm::vec3 t = E (pl)->origin - (self->origin + self->mins);
	glm::vec3 b = self->size;
	float tween = 0.0f;
	switch (qcpp_case (self->style))
	{
		case 0:
			if (b.x != 0.0f)
			{
				tween = t.x / b.x;
			}
			break;
		case 1:
			if (b.y != 0.0f)
			{
				tween = t.y / b.y;
			}
			break;
		case 2:
			if (b.z != 0.0f)
			{
				tween = t.z / b.z;
			}
			break;
	}
	if (tween < 0.0f)
	{
		tween = 0.0f;
	}
	if (tween > 1.0f)
	{
		tween = 1.0f;
	}
	return tween;
}

// vr_fog.qc:152
void MG_trigger_fog_transition_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_trigger_fog_transition_touch);
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	float tween = qc::MG_trigger_fog_transition_touch_get_tween (self, G->other);
	int fog1 = qc::VR_Fog_InfoEntity (self, fld::fog_info_entity).ofs ();
	int fog2 = qc::VR_Fog_InfoEntity (self, fld::target).ofs ();
	float density = ((1.0f - tween) * E (fog1)->fog_density) + (tween * E (fog2)->fog_density);
	glm::vec3 color = ((1.0f - tween) * E (fog1)->fog_color) + (tween * E (fog2)->fog_color);
	qc::VR_Fog_Set (G->other, density, color, 0.0f);
}

/*QUAKED trigger_fog_transition (0.5 .5 .8) (? ? ?) (? ? ?)
Trigger to transition fog between two sides.
fog_info_entity: info_fog that contains values this trigger should use on the 'left' side.
target: info_fog that contains values this trigger should use on the 'right' side.
style: Which axis this trigger fades across. 0 = X, 1 = Y, 2 = Z
*/
// vr_fog.qc:172
void trigger_fog_transition (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_fog_transition);
	if (!QI (qc::MG_WorldGuard (self)))
	{
		return;
	}
	if (G->coop || G->deathmatch)
	{
		bi::remove (self);
		return;
	}
	if (self->style < 0.0f || self->style > 2.0f)
	{
		bi::objerror (qstr::invalid_style_for_trigger_fog_transition);
	}
	self.set (&qfields::touch, game::Fn (fnum::MG_trigger_fog_transition_touch));
	qc::InitTrigger (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
