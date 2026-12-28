// honey_fog.cpp -- the game code of QuakeC's honey_fog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "gview/honey_fog.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int setFog = 8319;
constexpr int fog_updateAll = 8320;
constexpr int fog_setLocal = 8321;
constexpr int fog_releaseLocal = 8322;
constexpr int fog_setOverride = 8323;
constexpr int fog_releaseOverride = 8324;
constexpr int fog_setOverrideConditional = 8325;
constexpr int fog_setOverrideFraction = 8326;
constexpr int fogcontroller_linkgroups = 8327;
constexpr int trigger_touching = 8328;
constexpr int trigger_touching_group = 8329;
constexpr int fogcontroller_think = 8330;
constexpr int fogcontroller_enable = 8331;
constexpr int fogcontroller_touch = 8332;
constexpr int trigger_fogcontroller = 8333;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm cross_connected_fogcontrollers {62821}; // "cross connected fogcontrollers"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm nl_fog {62820}; // "\nfog "
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm trigger_fogcontroller {56530}; // "trigger_fogcontroller"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// honey_fog.qc:6
void setFog (Ent client, float density, glm::vec3 color)
{
	QCPP_VM ();
	const FnFrame frame (fnum::setFog);
	qc::stuffcmd (client, qstr::nl_fog);
	qc::stuffcmd_float (client, density);
	qc::stuffcmd (client, qstr::space);
	qc::stuffcmd_float (client, color.x);
	qc::stuffcmd (client, qstr::space);
	qc::stuffcmd_float (client, color.y);
	qc::stuffcmd (client, qstr::space);
	qc::stuffcmd_float (client, color.z);
	qc::stuffcmd (client, qstr::nl);
}

// honey_fog.qc:48
void fog_updateAll (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fog_updateAll);
	if (!qc::VR_GameUtil_EnableHoneyExtensions () && (!G->foundHoneyFogSettings))
	{
		return;
	}
	int c = self.ofs ();
	Ent (c).set (&qfields::fog_current_color, G->fog_global_color);
	Ent (c).set (&qfields::fog_current_density, G->fog_global_density);
	Ent (c).set (&qfields::fog_local_fraction, E (c)->fog_local_fraction + E (c)->fog_local_fractionStep);
	Ent (c).set (&qfields::fog_local_fraction, qc::clamp (E (c)->fog_local_fraction, 0.0f, 1.0f));
	// Local fog is in full effect
	if (E (c)->fog_local_fraction >= 1.0f)
	{
		Ent (c).set (&qfields::fog_current_color, E (c)->fog_local_color);
		Ent (c).set (&qfields::fog_current_density, E (c)->fog_local_density);
		Ent (c).set (&qfields::fog_local_colorBase, G->fog_global_color);
		Ent (c).set (&qfields::fog_local_densityBase, G->fog_global_density);
		// No local fog at all
	}
	else if (E (c)->fog_local_fraction <= 0.0f)
	{
		qc::SUB_Null ();
		// Local fog is transitioning
	}
	else
	{
		Ent (c).set (&qfields::fog_current_density,
		             qc::tween_f (E (c)->fog_local_densityBase, E (c)->fog_local_density, E (c)->fog_local_fraction));
		Ent (c).set (&qfields::fog_current_color,
		             qc::tween_v (E (c)->fog_local_colorBase, E (c)->fog_local_color, E (c)->fog_local_fraction));
	}
	Ent (c).set (&qfields::fog_local_colorCurrent, E (c)->fog_current_color);
	Ent (c).set (&qfields::fog_local_densityCurrent, E (c)->fog_current_density);
	if (E (c)->fog_override_fractionStep != qk::FOG_OVERRIDE_DIRECT_CONTROL)
	{
		Ent (c).set (&qfields::fog_override_fraction, E (c)->fog_override_fraction + E (c)->fog_override_fractionStep);
		Ent (c).set (&qfields::fog_override_fraction, qc::clamp (E (c)->fog_override_fraction, 0.0f, 1.0f));
		// override fog is in full effect
		if (E (c)->fog_override_fraction >= 1.0f)
		{
			Ent (c).set (&qfields::fog_current_color, E (c)->fog_override_color);
			Ent (c).set (&qfields::fog_current_density, E (c)->fog_override_density);
			Ent (c).set (&qfields::fog_override_colorBase, E (c)->fog_local_colorCurrent);
			Ent (c).set (&qfields::fog_override_densityBase, E (c)->fog_local_densityCurrent);
		}
		else if (E (c)->fog_override_fraction <= 0.0f)
		{
			qc::SUB_Null ();
			// override fog is transitioning
		}
		else
		{
			Ent (c).set (&qfields::fog_current_color,
			             qc::tween_v (E (c)->fog_override_colorBase, E (c)->fog_override_color, E (c)->fog_override_fraction));
			Ent (c).set (&qfields::fog_current_density,
			             qc::tween_f (E (c)->fog_override_densityBase,
			                          E (c)->fog_override_density,
			                          E (c)->fog_override_fraction));
		}
	}
	else
	{
		Ent (c).set (&qfields::fog_current_color,
		             qc::tween_v (E (c)->fog_override_colorBase, E (c)->fog_override_color, E (c)->fog_override_fractionControl));
		Ent (c).set (&qfields::fog_current_density,
		             qc::tween_f (E (c)->fog_override_densityBase,
		                          E (c)->fog_override_density,
		                          E (c)->fog_override_fractionControl));
	}
	qc::setFog (Ent (c), E (c)->fog_current_density, E (c)->fog_current_color);
}

// honey_fog.qc:123
void fog_setLocal (Ent self, Ent c, glm::vec3 color, float density, float duration)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fog_setLocal);
	if (self == E (c)->fog_local_owner)
	{
		return;
	}
	c.set (&qfields::fog_local_owner, self);
	if (!(qveq (E (c)->fog_local_color, color) && (E (c)->fog_local_density == density)))
	{
		c.set (&qfields::fog_local_color, color);
		c.set (&qfields::fog_local_density, density);
		c.set (&qfields::fog_local_colorBase, E (c)->fog_local_colorCurrent);
		c.set (&qfields::fog_local_densityBase, E (c)->fog_local_densityCurrent);
		c.set (&qfields::fog_local_fraction, 0.0f);
	}
	// FIXME: This magic number should actually be tied to the framerate somehow
	c.set (&qfields::fog_local_fractionStep, 0.0500000007f / duration);
	if (E (c)->fog_local_fractionStep <= 0.0f)
	{
		c.set (&qfields::fog_local_fractionStep, 0.0500000007f);
	}
}

// honey_fog.qc:144
void fog_releaseLocal (Ent self, Ent c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fog_releaseLocal);
	if (self != E (c)->fog_local_owner)
	{
		return;
	}
	c.set (&qfields::fog_local_owner, G->world);
	if (E (c)->fog_local_fractionStep > 0.0f)
	{
		c.set (&qfields::fog_local_fractionStep, E (c)->fog_local_fractionStep * -1.0f);
	}
}

// honey_fog.qc:152
void fog_setOverride (Ent self, Ent c, glm::vec3 color, float density, float startAt, float duration)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fog_setOverride);
	c.set (&qfields::fog_override_owner, self);
	c.set (&qfields::fog_override_color, color);
	c.set (&qfields::fog_override_density, density);
	c.set (&qfields::fog_override_colorBase, E (c)->fog_current_color);
	c.set (&qfields::fog_override_densityBase, E (c)->fog_current_density);
	if (startAt != -1.0f)
	{
		c.set (&qfields::fog_override_fraction, startAt);
	}
	else
	{
		c.set (&qfields::fog_override_fraction, 0.0f);
	}
	if (duration != 0.0f)
	{
		// FIXME: This magic number should actually be tied to the framerate somehow
		c.set (&qfields::fog_override_fractionStep, 0.0500000007f / duration);
		if (!(E (c)->fog_override_fractionStep <= 0.0f))
		{
			return;
		}
		c.set (&qfields::fog_override_fractionStep, 0.0500000007f);
		return;
	}
	c.set (&qfields::fog_override_fractionStep, 0.0500000007f);
}

// honey_fog.qc:177
void fog_releaseOverride (Ent self, Ent c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fog_releaseOverride);
	if (self != E (c)->fog_override_owner)
	{
		return;
	}
	c.set (&qfields::fog_override_owner, G->world);
	if (E (c)->fog_override_fractionStep == qk::FOG_OVERRIDE_DIRECT_CONTROL)
	{
		c.set (&qfields::fog_override_fractionStep, -0.0500000007f);
		return;
	}
	if (E (c)->fog_override_fractionStep > 0.0f)
	{
		c.set (&qfields::fog_override_fractionStep, E (c)->fog_override_fractionStep * -1.0f);
	}
}

// honey_fog.qc:188
void fog_setOverrideConditional (Ent self, Ent c, glm::vec3 color, float density, float currentFraction)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fog_setOverrideConditional);
	if (E (c)->fog_override_owner == self)
	{
		return;
	}
	c.set (&qfields::fog_override_owner, self);
	c.set (&qfields::fog_override_color, color);
	c.set (&qfields::fog_override_density, density);
	c.set (&qfields::fog_override_colorBase, E (c)->fog_current_color);
	c.set (&qfields::fog_override_densityBase, E (c)->fog_current_density);
	c.set (&qfields::fog_override_fraction, currentFraction);
	c.set (&qfields::fog_override_fractionStep, qk::FOG_OVERRIDE_DIRECT_CONTROL);
	c.set (&qfields::fog_override_fractionControl, currentFraction);
}

// honey_fog.qc:207
void fog_setOverrideFraction (Ent self, Ent c, float fraction)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fog_setOverrideFraction);
	if (self != E (c)->fog_override_owner)
	{
		return;
	}
	c.set (&qfields::fog_override_fractionControl, qc::clamp (fraction, 0.0f, 1.0f));
}

// honey_fog.qc:221
void fogcontroller_linkgroups ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::fogcontroller_linkgroups);
	game::self ().set (&qfields::think, game::Fn (fnum::SUB_Null));
	if (E (G->self)->oldenemy)
	{
		// already linked by another controller
		return;
	}
	G->foggroup_cnt = G->foggroup_cnt + 1.0f;
	game::self ().set (&qfields::cnt, G->foggroup_cnt);
	if (QCPP_SEQ (E (G->self)->targetname, qstr::empty))
	{
		game::self ().set (&qfields::owner, G->self);
		// not in a group
		return;
	}
	int starte = G->self.ofs ();
	int t = G->self.ofs ();
	// master
	while (frame.turn ())
	{
		game::self ().set (&qfields::owner, Ent (starte));
		// Target Color
		if (!qvnot (E (G->self)->view_ofs))
		{
			Ent (starte).set (&qfields::view_ofs, E (G->self)->view_ofs);
		}
		// Target Density
		if (E (G->self)->ideal_yaw != 0.0f)
		{
			Ent (starte).set (&qfields::ideal_yaw, E (G->self)->ideal_yaw);
		}
		// Duration
		if (E (G->self)->attack_finished != 0.0f)
		{
			Ent (starte).set (&qfields::attack_finished, E (G->self)->attack_finished);
		}
		t = bi::find (Ent (t), fld::targetname, E (G->self)->targetname).ofs ();
		if (!t)
		{
			// make the chain a loop
			game::self ().set (&qfields::oldenemy, Ent (starte));
			return;
		}
		if (!QCPP_SEQ (E (t)->classname, qstr::trigger_fogcontroller))
			continue;
		if (E (t)->oldenemy)
		{
			bi::objerror (qstr::cross_connected_fogcontrollers);
		}
		game::self ().set (&qfields::oldenemy, Ent (t));
		G->self = Ent (t);
	}
}

// honey_fog.qc:267
float trigger_touching (Ent self, Ent o)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_touching);
	glm::vec3 o_maxs = E (o)->maxs + E (o)->origin;
	glm::vec3 o_mins = E (o)->mins + E (o)->origin;
	if (self->mins.x > o_maxs.x)
	{
		return 0.0f;
	}
	if (self->mins.y > o_maxs.y)
	{
		return 0.0f;
	}
	if (self->mins.z > o_maxs.z)
	{
		return 0.0f;
	}
	if (self->maxs.x < o_mins.x)
	{
		return 0.0f;
	}
	if (self->maxs.y < o_mins.y)
	{
		return 0.0f;
	}
	if (self->maxs.z < o_mins.z)
	{
		return 0.0f;
	}
	return 1.0f;
}

// honey_fog.qc:288
float trigger_touching_group (Ent o)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_touching_group);
	float touching;
	int starte, oself;
	touching = 0.0f;
	// Not in a group
	if (!E (G->self)->owner)
	{
		return qc::trigger_touching (game::self (), o);
	}
	oself = G->self.ofs ();
	starte = E (G->self)->owner.ofs ();
	G->self = Ent (starte);
s395597:
	frame.loop ();
	touching = qc::trigger_touching (game::self (), o);
	if (touching != 0.0f)
	{
	}
	else
	{
		G->self = E (G->self)->oldenemy;
		if ((G->self.ofs () != starte) && (G->self != G->world))
			goto s395597;
	}
	G->self = Ent (oself);
	return touching;
}

// honey_fog.qc:311
void fogcontroller_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::fogcontroller_think);
	if (qc::trigger_touching_group (Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	qc::fog_releaseLocal (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	game::self ().set (&qfields::state, 0.0f);
	G->foggroup_current = 0.0f;
}

// honey_fog.qc:323
void fogcontroller_enable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fogcontroller_enable);
	self.set (&qfields::state, 1.0f);
	qc::fog_setLocal (self, self->enemy, self->view_ofs, self->ideal_yaw, self->attack_finished);
	self.set (&qfields::think, game::Fn (fnum::fogcontroller_think));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// honey_fog.qc:333
void fogcontroller_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::fogcontroller_touch);
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	// Delegate to master
	if (E (G->self)->owner)
	{
		G->self = E (G->self)->owner;
	}
	if (E (G->self)->state && (G->foggroup_current == E (G->self)->cnt))
	{
		return;
	}
	G->foggroup_current = E (G->self)->cnt;
	game::self ().set (&qfields::enemy, G->other);
	qc::fogcontroller_enable (game::self ());
}

/*QUAKED trigger_fogcontroller (.5 .5 .5) ?
    while inside the global fog is faded to the specified color and density.
    the transition takes as long as specified.
    DO NOT make it possible for the player to get from one controller
    to another while the effect from the first is still active.

*/
// honey_fog.qc:359
void trigger_fogcontroller (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_fogcontroller);
	// Target Color
	if (qvnot (self->view_ofs))
	{
		self.set (&qfields::view_ofs, glm::vec3 (1.0f, 0.0f, 0.0f));
	}
	// Target Density
	if (!QI (self->ideal_yaw))
	{
		self.set (&qfields::ideal_yaw, 0.5f);
	}
	// Duration
	if (!QI (self->attack_finished))
	{
		self.set (&qfields::attack_finished, 1.0f);
	}
	self.set (&qfields::touch, game::Fn (fnum::fogcontroller_touch));
	self.set (&qfields::think, game::Fn (fnum::fogcontroller_linkgroups));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	qc::InitTrigger (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
