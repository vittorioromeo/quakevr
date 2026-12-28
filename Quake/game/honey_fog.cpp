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
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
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
	// stuffcmd(client, "\nfog ");
	qc::stuffcmd (client, qstr::nl_fog);
	// stuffcmd_float(client, density);
	qc::stuffcmd_float (client, density);
	// stuffcmd(client, " ");
	qc::stuffcmd (client, qstr::space);
	// stuffcmd_float(client, color_x);
	qc::stuffcmd_float (client, color.x);
	// stuffcmd(client, " ");
	qc::stuffcmd (client, qstr::space);
	// stuffcmd_float(client, color_y);
	qc::stuffcmd_float (client, color.y);
	// stuffcmd(client, " ");
	qc::stuffcmd (client, qstr::space);
	// stuffcmd_float(client, color_z);
	qc::stuffcmd_float (client, color.z);
	// stuffcmd(client, "\n");
	qc::stuffcmd (client, qstr::nl);
	// }
}

// honey_fog.qc:48
void fog_updateAll (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fog_updateAll);
	float t0;
	int c;
	// if(!VR_GameUtil_EnableHoneyExtensions() && !foundHoneyFogSettings)
	t0 = !qc::VR_GameUtil_EnableHoneyExtensions ();
	if (t0 && (!G->foundHoneyFogSettings))
	{
		// return;
		return;
	}
	// entity c = self;
	c = self.ofs ();
	// c.fog_current_color = fog_global_color;
	Ent (c).set (&qfields::fog_current_color, G->fog_global_color);
	// c.fog_current_density = fog_global_density;
	Ent (c).set (&qfields::fog_current_density, G->fog_global_density);
	// c.fog_local_fraction = c.fog_local_fraction + c.fog_local_fractionStep;
	t0 = E (c)->fog_local_fraction + E (c)->fog_local_fractionStep;
	Ent (c).set (&qfields::fog_local_fraction, t0);
	// c.fog_local_fraction = clamp(c.fog_local_fraction, 0, 1);
	Ent (c).set (&qfields::fog_local_fraction, qc::clamp (E (c)->fog_local_fraction, 0.0f, 1.0f));
	// if(c.fog_local_fraction >= 1){ //Local fog is in full effect
	if (E (c)->fog_local_fraction >= 1.0f)
	{
		// c.fog_current_color = c.fog_local_color;
		Ent (c).set (&qfields::fog_current_color, E (c)->fog_local_color);
		// c.fog_current_density = c.fog_local_density;
		Ent (c).set (&qfields::fog_current_density, E (c)->fog_local_density);
		// c.fog_local_colorBase = fog_global_color;
		Ent (c).set (&qfields::fog_local_colorBase, G->fog_global_color);
		// c.fog_local_densityBase = fog_global_density;
		Ent (c).set (&qfields::fog_local_densityBase, G->fog_global_density);
		// }else if(c.fog_local_fraction <= 0){ //No local fog at all
	}
	else if (E (c)->fog_local_fraction <= 0.0f)
	{
		// SUB_Null();
		qc::SUB_Null ();
		// }else{ //Local fog is transitioning
		// c.fog_current_density = tween_f(c.fog_local_densityBase, c.fog_local_density, c.fog_local_fraction);
	}
	else
	{
		Ent (c).set (&qfields::fog_current_density,
		             qc::tween_f (E (c)->fog_local_densityBase, E (c)->fog_local_density, E (c)->fog_local_fraction));
		// c.fog_current_color = tween_v(c.fog_local_colorBase, c.fog_local_color, c.fog_local_fraction);
		Ent (c).set (&qfields::fog_current_color,
		             qc::tween_v (E (c)->fog_local_colorBase, E (c)->fog_local_color, E (c)->fog_local_fraction));
		// c.fog_local_colorCurrent = c.fog_current_color;
	}
	Ent (c).set (&qfields::fog_local_colorCurrent, E (c)->fog_current_color);
	// c.fog_local_densityCurrent = c.fog_current_density;
	Ent (c).set (&qfields::fog_local_densityCurrent, E (c)->fog_current_density);
	// if(c.fog_override_fractionStep != FOG_OVERRIDE_DIRECT_CONTROL){
	if (E (c)->fog_override_fractionStep != qk::FOG_OVERRIDE_DIRECT_CONTROL)
	{
		// c.fog_override_fraction = c.fog_override_fraction + c.fog_override_fractionStep;
		t0 = E (c)->fog_override_fraction + E (c)->fog_override_fractionStep;
		Ent (c).set (&qfields::fog_override_fraction, t0);
		// c.fog_override_fraction = clamp(c.fog_override_fraction, 0, 1);
		Ent (c).set (&qfields::fog_override_fraction, qc::clamp (E (c)->fog_override_fraction, 0.0f, 1.0f));
		// if(c.fog_override_fraction >= 1){ //override fog is in full effect
		if (E (c)->fog_override_fraction >= 1.0f)
		{
			// c.fog_current_color = c.fog_override_color;
			Ent (c).set (&qfields::fog_current_color, E (c)->fog_override_color);
			// c.fog_current_density = c.fog_override_density;
			Ent (c).set (&qfields::fog_current_density, E (c)->fog_override_density);
			// c.fog_override_colorBase = c.fog_local_colorCurrent;
			Ent (c).set (&qfields::fog_override_colorBase, E (c)->fog_local_colorCurrent);
			// c.fog_override_densityBase = c.fog_local_densityCurrent;
			Ent (c).set (&qfields::fog_override_densityBase, E (c)->fog_local_densityCurrent);
			// }else if(c.fog_override_fraction <= 0){
		}
		else if (E (c)->fog_override_fraction <= 0.0f)
		{
			// SUB_Null();
			qc::SUB_Null ();
			// }else{ //override fog is transitioning
			// c.fog_current_color = tween_v(c.fog_override_colorBase, c.fog_override_color, c.fog_override_fraction);
		}
		else
		{
			Ent (c).set (&qfields::fog_current_color,
			             qc::tween_v (E (c)->fog_override_colorBase, E (c)->fog_override_color, E (c)->fog_override_fraction));
			// c.fog_current_density = tween_f(c.fog_override_densityBase, c.fog_override_density, c.fog_override_fraction);
			Ent (c).set (&qfields::fog_current_density,
			             qc::tween_f (E (c)->fog_override_densityBase,
			                          E (c)->fog_override_density,
			                          E (c)->fog_override_fraction));
			// }else{
			// c.fog_current_color = tween_v(c.fog_override_colorBase, c.fog_override_color, c.fog_override_fractionControl);
		}
	}
	else
	{
		Ent (c).set (&qfields::fog_current_color,
		             qc::tween_v (E (c)->fog_override_colorBase, E (c)->fog_override_color, E (c)->fog_override_fractionControl));
		// c.fog_current_density = tween_f(c.fog_override_densityBase, c.fog_override_density, c.fog_override_fractionControl);
		Ent (c).set (&qfields::fog_current_density,
		             qc::tween_f (E (c)->fog_override_densityBase,
		                          E (c)->fog_override_density,
		                          E (c)->fog_override_fractionControl));
		// setFog(c, c.fog_current_density, c.fog_current_color);
	}
	qc::setFog (Ent (c), E (c)->fog_current_density, E (c)->fog_current_color);
	// }
}

// honey_fog.qc:123
void fog_setLocal (Ent self, Ent c, glm::vec3 color, float density, float duration)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fog_setLocal);
	float t1 = F (86367); // (read before written on a path: the VM's slot)
	int t0;
	// if(self == c.fog_local_owner) return;
	if (self == E (c)->fog_local_owner)
	{
		return;
	}
	// c.fog_local_owner = self;
	c.set (&qfields::fog_local_owner, self);
	// if(!(c.fog_local_color == color && c.fog_local_density == density)){
	t0 = QI (qveq (E (c)->fog_local_color, color));
	if (t0)
	{
		t1 = E (c)->fog_local_density == density;
	}
	if (!(QF (t0) && t1))
	{
		// c.fog_local_color = color;
		c.set (&qfields::fog_local_color, color);
		// c.fog_local_density = density;
		c.set (&qfields::fog_local_density, density);
		// c.fog_local_colorBase = c.fog_local_colorCurrent;
		c.set (&qfields::fog_local_colorBase, E (c)->fog_local_colorCurrent);
		// c.fog_local_densityBase = c.fog_local_densityCurrent;
		c.set (&qfields::fog_local_densityBase, E (c)->fog_local_densityCurrent);
		// c.fog_local_fraction = 0;
		c.set (&qfields::fog_local_fraction, 0.0f);
	}
	// c.fog_local_fractionStep = 0.05 / duration; //FIXME: This magic number should actually be tied to the framerate somehow
	c.set (&qfields::fog_local_fractionStep, 0.0500000007f / duration);
	// if(c.fog_local_fractionStep <= 0) c.fog_local_fractionStep = 0.05;
	if (E (c)->fog_local_fractionStep <= 0.0f)
	{
		c.set (&qfields::fog_local_fractionStep, 0.0500000007f);
	}
	// }
}

// honey_fog.qc:144
void fog_releaseLocal (Ent self, Ent c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fog_releaseLocal);
	// if(self != c.fog_local_owner) return;
	if (self != E (c)->fog_local_owner)
	{
		return;
	}
	// c.fog_local_owner = world;
	c.set (&qfields::fog_local_owner, G->world);
	// if(c.fog_local_fractionStep > 0) c.fog_local_fractionStep = c.fog_local_fractionStep * -1;
	if (E (c)->fog_local_fractionStep > 0.0f)
	{
		c.set (&qfields::fog_local_fractionStep, E (c)->fog_local_fractionStep * -1.0f);
	}
	// }
}

// honey_fog.qc:152
void fog_setOverride (Ent self, Ent c, glm::vec3 color, float density, float startAt, float duration)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fog_setOverride);
	// c.fog_override_owner = self;
	c.set (&qfields::fog_override_owner, self);
	// c.fog_override_color = color;
	c.set (&qfields::fog_override_color, color);
	// c.fog_override_density = density;
	c.set (&qfields::fog_override_density, density);
	// c.fog_override_colorBase = c.fog_current_color;
	c.set (&qfields::fog_override_colorBase, E (c)->fog_current_color);
	// c.fog_override_densityBase = c.fog_current_density;
	c.set (&qfields::fog_override_densityBase, E (c)->fog_current_density);
	// if(startAt != -1)
	if (startAt != -1.0f)
	{
		// c.fog_override_fraction = startAt;
		c.set (&qfields::fog_override_fraction, startAt);
		// else
		// c.fog_override_fraction = 0;
	}
	else
	{
		c.set (&qfields::fog_override_fraction, 0.0f);
		// if(duration){
	}
	if (duration != 0.0f)
	{
		// c.fog_override_fractionStep = 0.05 / duration; //FIXME: This magic number should actually be tied to the framerate somehow
		c.set (&qfields::fog_override_fractionStep, 0.0500000007f / duration);
		// if(c.fog_override_fractionStep <= 0) c.fog_override_fractionStep = 0.05;
		if (!(E (c)->fog_override_fractionStep <= 0.0f))
		{
			return;
		}
		c.set (&qfields::fog_override_fractionStep, 0.0500000007f);
		// }
		return;
	}
	// c.fog_override_fractionStep = 0.05;
	c.set (&qfields::fog_override_fractionStep, 0.0500000007f);
	// }
}

// honey_fog.qc:177
void fog_releaseOverride (Ent self, Ent c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fog_releaseOverride);
	// if(self != c.fog_override_owner) {
	if (self != E (c)->fog_override_owner)
	{
		// return;
		return;
	}
	// c.fog_override_owner = world;
	c.set (&qfields::fog_override_owner, G->world);
	// if(c.fog_override_fractionStep == FOG_OVERRIDE_DIRECT_CONTROL) c.fog_override_fractionStep = -0.05;
	if (E (c)->fog_override_fractionStep == qk::FOG_OVERRIDE_DIRECT_CONTROL)
	{
		c.set (&qfields::fog_override_fractionStep, -0.0500000007f);
		// }
		return;
	}
	// else if(c.fog_override_fractionStep > 0) c.fog_override_fractionStep = c.fog_override_fractionStep * -1;
	if (E (c)->fog_override_fractionStep > 0.0f)
	{
		c.set (&qfields::fog_override_fractionStep, E (c)->fog_override_fractionStep * -1.0f);
	}
	// }
}

// honey_fog.qc:188
void fog_setOverrideConditional (Ent self, Ent c, glm::vec3 color, float density, float currentFraction)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fog_setOverrideConditional);
	// if(c.fog_override_owner == self) return;
	if (E (c)->fog_override_owner == self)
	{
		return;
	}
	// c.fog_override_owner = self;
	c.set (&qfields::fog_override_owner, self);
	// c.fog_override_color = color;
	c.set (&qfields::fog_override_color, color);
	// c.fog_override_density = density;
	c.set (&qfields::fog_override_density, density);
	// c.fog_override_colorBase = c.fog_current_color;
	c.set (&qfields::fog_override_colorBase, E (c)->fog_current_color);
	// c.fog_override_densityBase = c.fog_current_density;
	c.set (&qfields::fog_override_densityBase, E (c)->fog_current_density);
	// c.fog_override_fraction = currentFraction;
	c.set (&qfields::fog_override_fraction, currentFraction);
	// c.fog_override_fractionStep = FOG_OVERRIDE_DIRECT_CONTROL;
	c.set (&qfields::fog_override_fractionStep, qk::FOG_OVERRIDE_DIRECT_CONTROL);
	// c.fog_override_fractionControl = currentFraction;
	c.set (&qfields::fog_override_fractionControl, currentFraction);
	// }
}

// honey_fog.qc:207
void fog_setOverrideFraction (Ent self, Ent c, float fraction)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fog_setOverrideFraction);
	// if(self != c.fog_override_owner) return;
	if (self != E (c)->fog_override_owner)
	{
		return;
	}
	// c.fog_override_fractionControl = clamp(fraction, 0, 1);
	c.set (&qfields::fog_override_fractionControl, qc::clamp (fraction, 0.0f, 1.0f));
	// }
}

// honey_fog.qc:221
void fogcontroller_linkgroups ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::fogcontroller_linkgroups);
	int t, starte;
	// self.think = SUB_Null;
	game::self ().set (&qfields::think, G->SUB_Null);
	// if(self.oldenemy)
	if (E (G->self)->oldenemy)
	{
		// return;        // already linked by another controller
		return;
	}
	// foggroup_cnt = foggroup_cnt + 1;
	G->foggroup_cnt = G->foggroup_cnt + 1.0f;
	// self.cnt = foggroup_cnt;
	game::self ().set (&qfields::cnt, G->foggroup_cnt);
	// if(self.targetname == "")
	if (QCPP_SEQ (E (G->self)->targetname, qstr::empty))
	{
		// self.owner = self;
		game::self ().set (&qfields::owner, G->self);
		// return;        // not in a group
		return;
	}
	// starte = self;
	starte = G->self.ofs ();
	// t = self;
	t = G->self.ofs ();
	// self.owner = starte;            // master
	for (;;)
	{
		frame.loop ();
		game::self ().set (&qfields::owner, Ent (starte));
		// if(self.view_ofs) starte.view_ofs = self.view_ofs; //Target Color
		if (!qvnot (E (G->self)->view_ofs))
		{
			Ent (starte).set (&qfields::view_ofs, E (G->self)->view_ofs);
		}
		// if(self.ideal_yaw) starte.ideal_yaw = self.ideal_yaw; //Target Density
		if (E (G->self)->ideal_yaw != 0.0f)
		{
			Ent (starte).set (&qfields::ideal_yaw, E (G->self)->ideal_yaw);
		}
		// if(self.attack_finished) starte.attack_finished = self.attack_finished; //Duration
		if (E (G->self)->attack_finished != 0.0f)
		{
			Ent (starte).set (&qfields::attack_finished, E (G->self)->attack_finished);
		}
		// t = find(t, targetname, self.targetname);
		t = bi::find (Ent (t), fld::targetname, E (G->self)->targetname).ofs ();
		// if(!t)
		if (!t)
		{
			// self.oldenemy = starte;        // make the chain a loop
			game::self ().set (&qfields::oldenemy, Ent (starte));
			// return;
			return;
		}
		// if(t.classname == "trigger_fogcontroller"){
		if (!QCPP_SEQ (E (t)->classname, qstr::trigger_fogcontroller))
			continue;
		// if(t.oldenemy)
		if (E (t)->oldenemy)
		{
			// objerror ("cross connected fogcontrollers");
			bi::objerror (qstr::cross_connected_fogcontrollers);
		}
		// self.oldenemy = t;
		game::self ().set (&qfields::oldenemy, Ent (t));
		// self = t;
		G->self = Ent (t);
	}
	// } while (1);
}

// honey_fog.qc:267
float trigger_touching (Ent self, Ent o)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_touching);
	glm::vec3 o_maxs, o_mins;
	// o_maxs = o.maxs + o.origin;
	o_maxs = E (o)->maxs + E (o)->origin;
	// o_mins = o.mins + o.origin;
	o_mins = E (o)->mins + E (o)->origin;
	// if(self.mins_x > o_maxs_x)
	if (self->mins.x > o_maxs.x)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(self.mins_y > o_maxs_y)
	if (self->mins.y > o_maxs.y)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(self.mins_z > o_maxs_z)
	if (self->mins.z > o_maxs.z)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(self.maxs_x < o_mins_x)
	if (self->maxs.x < o_mins.x)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(self.maxs_y < o_mins_y)
	if (self->maxs.y < o_mins.y)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(self.maxs_z < o_mins_z)
	if (self->maxs.z < o_mins.z)
	{
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return 1.0f;
}

// honey_fog.qc:288
float trigger_touching_group (Ent o)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_touching_group);
	float touching;
	int starte, oself;
	// touching = FALSE;
	touching = 0.0f;
	// if(!self.owner) return trigger_touching(o); // Not in a group
	if (!E (G->self)->owner)
	{
		return qc::trigger_touching (game::self (), o);
	}
	// oself = self;
	oself = G->self.ofs ();
	// starte = self.owner;
	starte = E (G->self)->owner.ofs ();
	// self = starte;
	G->self = Ent (starte);
	// touching = trigger_touching(o);
s395597:
	frame.loop ();
	touching = qc::trigger_touching (game::self (), o);
	// if(touching) break;
	if (touching != 0.0f)
	{
		// self = self.oldenemy;
	}
	else
	{
		G->self = E (G->self)->oldenemy;
		// }while(self != starte && self != world);
		if ((G->self.ofs () != starte) && (G->self != G->world))
			goto s395597;
		// self = oself;
	}
	G->self = Ent (oself);
	// return touching;
	return touching;
}

// honey_fog.qc:311
void fogcontroller_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::fogcontroller_think);
	float t0;
	// if(trigger_touching_group(self.enemy)){
	t0 = qc::trigger_touching_group (Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f;
	if (QI (t0))
	{
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// fog_releaseLocal(self.enemy);
	qc::fog_releaseLocal (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	// self.state = 0;
	game::self ().set (&qfields::state, 0.0f);
	// foggroup_current = 0;
	G->foggroup_current = 0.0f;
	// };
}

// honey_fog.qc:323
void fogcontroller_enable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fogcontroller_enable);
	// self.state = 1;
	self.set (&qfields::state, 1.0f);
	// fog_setLocal(self.enemy, self.view_ofs, self.ideal_yaw, self.attack_finished);
	qc::fog_setLocal (self, self->enemy, self->view_ofs, self->ideal_yaw, self->attack_finished);
	// self.think = fogcontroller_think;
	self.set (&qfields::think, G->fogcontroller_think);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// honey_fog.qc:333
void fogcontroller_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::fogcontroller_touch);
	float t1;
	int t0;
	// if(other.classname != "player") return;
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	// if(self.owner) self = self.owner; //Delegate to master
	if (E (G->self)->owner)
	{
		G->self = E (G->self)->owner;
	}
	// if(self.state && foggroup_current == self.cnt) return;
	t0 = QI (E (G->self)->state);
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = G->foggroup_current == E (G->self)->cnt;
	}
	if (QF (t0) && t1)
	{
		return;
	}
	// foggroup_current = self.cnt;
	G->foggroup_current = E (G->self)->cnt;
	// self.enemy = other;
	game::self ().set (&qfields::enemy, G->other);
	// fogcontroller_enable();
	qc::fogcontroller_enable (game::self ());
	// };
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
	// if(!self.view_ofs) self.view_ofs = '1 0 0'; //Target Color
	if (qvnot (self->view_ofs))
	{
		self.set (&qfields::view_ofs, glm::vec3 (1.0f, 0.0f, 0.0f));
	}
	// if(!self.ideal_yaw) self.ideal_yaw = 0.5; //Target Density
	if (!QI (self->ideal_yaw))
	{
		self.set (&qfields::ideal_yaw, 0.5f);
	}
	// if(!self.attack_finished) self.attack_finished = 1; //Duration
	if (!QI (self->attack_finished))
	{
		self.set (&qfields::attack_finished, 1.0f);
	}
	// self.touch = fogcontroller_touch;
	self.set (&qfields::touch, G->fogcontroller_touch);
	// self.think = fogcontroller_linkgroups;
	self.set (&qfields::think, G->fogcontroller_linkgroups);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// InitTrigger();
	qc::InitTrigger (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void setFog ()
{
	float* const qg = qcvm->globals;
	qc::setFog (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void fog_updateAll ()
{
	float* const qg = qcvm->globals;
	qc::fog_updateAll (game::self ());
	QCPP_DONEG ();
}
void fog_setLocal ()
{
	float* const qg = qcvm->globals;
	qc::fog_setLocal (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void fog_releaseLocal ()
{
	float* const qg = qcvm->globals;
	qc::fog_releaseLocal (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void fog_setOverride ()
{
	float* const qg = qcvm->globals;
	qc::fog_setOverride (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void fog_releaseOverride ()
{
	float* const qg = qcvm->globals;
	qc::fog_releaseOverride (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void fog_setOverrideConditional ()
{
	float* const qg = qcvm->globals;
	qc::fog_setOverrideConditional (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void fog_setOverrideFraction ()
{
	float* const qg = qcvm->globals;
	qc::fog_setOverrideFraction (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void fogcontroller_linkgroups ()
{
	float* const qg = qcvm->globals;
	qc::fogcontroller_linkgroups ();
	QCPP_DONEG ();
}
void trigger_touching ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::trigger_touching (game::self (), Ent (I (OFS_PARM0)));
}
void trigger_touching_group ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::trigger_touching_group (Ent (I (OFS_PARM0)));
}
void fogcontroller_think ()
{
	float* const qg = qcvm->globals;
	qc::fogcontroller_think ();
	QCPP_DONEG ();
}
void fogcontroller_enable ()
{
	float* const qg = qcvm->globals;
	qc::fogcontroller_enable (game::self ());
	QCPP_DONEG ();
}
void fogcontroller_touch ()
{
	float* const qg = qcvm->globals;
	qc::fogcontroller_touch ();
	QCPP_DONEG ();
}
void trigger_fogcontroller ()
{
	float* const qg = qcvm->globals;
	qc::trigger_fogcontroller (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
