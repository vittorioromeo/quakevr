// honey_fog.cpp -- the game code of QuakeC's honey_fog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int fog_current_color = 2840;
constexpr int fog_current_density = 2843;
constexpr int fog_local_fraction = 2857;
constexpr int fog_local_colorBase = 2853;
constexpr int fog_local_densityBase = 2856;
constexpr int fog_local_colorCurrent = 2849;
constexpr int fog_local_densityCurrent = 2852;
constexpr int fog_override_fraction = 2868;
constexpr int fog_override_colorBase = 2864;
constexpr int fog_override_densityBase = 2867;
constexpr int fog_local_owner = 2844;
constexpr int fog_local_color = 2845;
constexpr int fog_local_density = 2848;
constexpr int fog_local_fractionStep = 2858;
constexpr int fog_override_owner = 2859;
constexpr int fog_override_color = 2860;
constexpr int fog_override_density = 2863;
constexpr int fog_override_fractionStep = 2869;
constexpr int fog_override_fractionControl = 2870;
constexpr int think = 44;
constexpr int cnt = 519;
constexpr int owner = 95;
constexpr int view_ofs = 62;
constexpr int ideal_yaw = 85;
constexpr int attack_finished = 475;
constexpr int targetname = 91;
constexpr int oldenemy = 469;
constexpr int nextthink = 46;
constexpr int state = 529;
constexpr int enemy = 75;
constexpr int touch = 42;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int objerror = 10;
} // namespace qb
} // namespace

namespace qc
{

// honey_fog.qc:6
void setFog (int client, float density, glm::vec3 color)
{
	QCPP_ENTERF(8319, 3);
	// stuffcmd(client, "\nfog ");
	qc::stuffcmd(client, QSTR(62820, "\nfog "));
	// stuffcmd_float(client, density);
	qc::stuffcmd_float(client, density);
	// stuffcmd(client, " ");
	qc::stuffcmd(client, QSTR(53739, " "));
	// stuffcmd_float(client, color_x);
	qc::stuffcmd_float(client, color.x);
	// stuffcmd(client, " ");
	qc::stuffcmd(client, QSTR(53739, " "));
	// stuffcmd_float(client, color_y);
	qc::stuffcmd_float(client, color.y);
	// stuffcmd(client, " ");
	qc::stuffcmd(client, QSTR(53739, " "));
	// stuffcmd_float(client, color_z);
	qc::stuffcmd_float(client, color.z);
	// stuffcmd(client, "\n");
	qc::stuffcmd(client, QSTR(53510, "\n"));
	// }
	QCPP_LEAVE(); return;
}

// honey_fog.qc:48
void fog_updateAll ()
{
	QCPP_ENTERF(8320, 1);
	float t0;
	int c;
	// if(!VR_GameUtil_EnableHoneyExtensions() && !foundHoneyFogSettings)
	t0 = !qc::VR_GameUtil_EnableHoneyExtensions();
	if (t0 && (!G->foundHoneyFogSettings))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// entity c = self;
	c = G->self;
	// c.fog_current_color = fog_global_color;
	QSETV3(c, fld::fog_current_color, 395248, G->fog_global_color);
	// c.fog_current_density = fog_global_density;
	QSETF(c, fld::fog_current_density, 395250, G->fog_global_density);
	// c.fog_local_fraction = c.fog_local_fraction + c.fog_local_fractionStep;
	t0 = E(c)->fog_local_fraction + E(c)->fog_local_fractionStep;
	QSETF(c, fld::fog_local_fraction, 395255, t0);
	// c.fog_local_fraction = clamp(c.fog_local_fraction, 0, 1);
	F(OFS_RETURN) = qc::clamp(E(c)->fog_local_fraction, 0.0f, 1.0f);
	QSETF(c, fld::fog_local_fraction, 395261, F(OFS_RETURN));
	// if(c.fog_local_fraction >= 1){ //Local fog is in full effect
	if (E(c)->fog_local_fraction >= 1.0f)
	{
		// c.fog_current_color = c.fog_local_color;
		QSETV3(c, fld::fog_current_color, 395267, E(c)->fog_local_color);
		// c.fog_current_density = c.fog_local_density;
		QSETF(c, fld::fog_current_density, 395270, E(c)->fog_local_density);
		// c.fog_local_colorBase = fog_global_color;
		QSETV3(c, fld::fog_local_colorBase, 395272, G->fog_global_color);
		// c.fog_local_densityBase = fog_global_density;
		QSETF(c, fld::fog_local_densityBase, 395274, G->fog_global_density);
		// }else if(c.fog_local_fraction <= 0){ //No local fog at all
	}
	else if (E(c)->fog_local_fraction <= 0.0f)
	{
		// SUB_Null();
		qc::SUB_Null();
		// }else{ //Local fog is transitioning
		// c.fog_current_density = tween_f(c.fog_local_densityBase, c.fog_local_density, c.fog_local_fraction);
	}
	else
	{
		F(OFS_RETURN) = qc::tween_f(E(c)->fog_local_densityBase, E(c)->fog_local_density, E(c)->fog_local_fraction);
		QSETF(c, fld::fog_current_density, 395286, F(OFS_RETURN));
		// c.fog_current_color = tween_v(c.fog_local_colorBase, c.fog_local_color, c.fog_local_fraction);
		QSETV(OFS_RETURN, qc::tween_v(E(c)->fog_local_colorBase, E(c)->fog_local_color, E(c)->fog_local_fraction));
		QSETV3(c, fld::fog_current_color, 395292, QV(OFS_RETURN));
		// c.fog_local_colorCurrent = c.fog_current_color;
	}
	QSETV3(c, fld::fog_local_colorCurrent, 395295, E(c)->fog_current_color);
	// c.fog_local_densityCurrent = c.fog_current_density;
	QSETF(c, fld::fog_local_densityCurrent, 395298, E(c)->fog_current_density);
	// if(c.fog_override_fractionStep != FOG_OVERRIDE_DIRECT_CONTROL){
	if (E(c)->fog_override_fractionStep != G->FOG_OVERRIDE_DIRECT_CONTROL_)
	{
		// c.fog_override_fraction = c.fog_override_fraction + c.fog_override_fractionStep;
		t0 = E(c)->fog_override_fraction + E(c)->fog_override_fractionStep;
		QSETF(c, fld::fog_override_fraction, 395306, t0);
		// c.fog_override_fraction = clamp(c.fog_override_fraction, 0, 1);
		F(OFS_RETURN) = qc::clamp(E(c)->fog_override_fraction, 0.0f, 1.0f);
		QSETF(c, fld::fog_override_fraction, 395312, F(OFS_RETURN));
		// if(c.fog_override_fraction >= 1){ //override fog is in full effect
		if (E(c)->fog_override_fraction >= 1.0f)
		{
			// c.fog_current_color = c.fog_override_color;
			QSETV3(c, fld::fog_current_color, 395318, E(c)->fog_override_color);
			// c.fog_current_density = c.fog_override_density;
			QSETF(c, fld::fog_current_density, 395321, E(c)->fog_override_density);
			// c.fog_override_colorBase = c.fog_local_colorCurrent;
			QSETV3(c, fld::fog_override_colorBase, 395324, E(c)->fog_local_colorCurrent);
			// c.fog_override_densityBase = c.fog_local_densityCurrent;
			QSETF(c, fld::fog_override_densityBase, 395327, E(c)->fog_local_densityCurrent);
			// }else if(c.fog_override_fraction <= 0){
		}
		else if (E(c)->fog_override_fraction <= 0.0f)
		{
			// SUB_Null();
			qc::SUB_Null();
			// }else{ //override fog is transitioning
			// c.fog_current_color = tween_v(c.fog_override_colorBase, c.fog_override_color, c.fog_override_fraction);
		}
		else
		{
			QSETV(OFS_RETURN, qc::tween_v(E(c)->fog_override_colorBase, E(c)->fog_override_color, E(c)->fog_override_fraction));
			QSETV3(c, fld::fog_current_color, 395339, QV(OFS_RETURN));
			// c.fog_current_density = tween_f(c.fog_override_densityBase, c.fog_override_density, c.fog_override_fraction);
			F(OFS_RETURN) = qc::tween_f(E(c)->fog_override_densityBase, E(c)->fog_override_density, E(c)->fog_override_fraction);
			QSETF(c, fld::fog_current_density, 395345, F(OFS_RETURN));
			// }else{
			// c.fog_current_color = tween_v(c.fog_override_colorBase, c.fog_override_color, c.fog_override_fractionControl);
		}
	}
	else
	{
		QSETV(OFS_RETURN, qc::tween_v(E(c)->fog_override_colorBase, E(c)->fog_override_color, E(c)->fog_override_fractionControl));
		QSETV3(c, fld::fog_current_color, 395352, QV(OFS_RETURN));
		// c.fog_current_density = tween_f(c.fog_override_densityBase, c.fog_override_density, c.fog_override_fractionControl);
		F(OFS_RETURN) = qc::tween_f(E(c)->fog_override_densityBase, E(c)->fog_override_density, E(c)->fog_override_fractionControl);
		QSETF(c, fld::fog_current_density, 395358, F(OFS_RETURN));
		// setFog(c, c.fog_current_density, c.fog_current_color);
	}
	qc::setFog(c, E(c)->fog_current_density, E(c)->fog_current_color);
	// }
	QCPP_LEAVE(); return;
}

// honey_fog.qc:123
void fog_setLocal (int c, glm::vec3 color, float density, float duration)
{
	QCPP_ENTERF(8321, 3);
	float t1 = F(86367); // (read before written on a path: the VM's slot)
	int t0;
	// if(self == c.fog_local_owner) return;
	if (G->self == E(c)->fog_local_owner)
	{
		QCPP_LEAVE(); return;
	}
	// c.fog_local_owner = self;
	QSETI(c, fld::fog_local_owner, 395369, G->self);
	// if(!(c.fog_local_color == color && c.fog_local_density == density)){
	t0 = QI(qveq(E(c)->fog_local_color, color));
	if (t0)
	{
		t1 = E(c)->fog_local_density == density;
	}
	if (!(QF(t0) && t1))
	{
		// c.fog_local_color = color;
		QSETV3(c, fld::fog_local_color, 395378, color);
		// c.fog_local_density = density;
		QSETF(c, fld::fog_local_density, 395380, density);
		// c.fog_local_colorBase = c.fog_local_colorCurrent;
		QSETV3(c, fld::fog_local_colorBase, 395383, E(c)->fog_local_colorCurrent);
		// c.fog_local_densityBase = c.fog_local_densityCurrent;
		QSETF(c, fld::fog_local_densityBase, 395386, E(c)->fog_local_densityCurrent);
		// c.fog_local_fraction = 0;
		QSETF(c, fld::fog_local_fraction, 395388, 0.0f);
	}
	// c.fog_local_fractionStep = 0.05 / duration; //FIXME: This magic number should actually be tied to the framerate somehow
	QSETF(c, fld::fog_local_fractionStep, 395391, 0.0500000007f / duration);
	// if(c.fog_local_fractionStep <= 0) c.fog_local_fractionStep = 0.05;
	if (E(c)->fog_local_fractionStep <= 0.0f)
	{
		QSETF(c, fld::fog_local_fractionStep, 395396, 0.0500000007f);
	}
	// }
	QCPP_LEAVE(); return;
}

// honey_fog.qc:144
void fog_releaseLocal (int c)
{
	QCPP_ENTERF(8322, 3);
	// if(self != c.fog_local_owner) return;
	if (G->self != E(c)->fog_local_owner)
	{
		QCPP_LEAVE(); return;
	}
	// c.fog_local_owner = world;
	QSETI(c, fld::fog_local_owner, 395403, G->world);
	// if(c.fog_local_fractionStep > 0) c.fog_local_fractionStep = c.fog_local_fractionStep * -1;
	if (E(c)->fog_local_fractionStep > 0.0f)
	{
		QSETF(c, fld::fog_local_fractionStep, 395410, E(c)->fog_local_fractionStep * -1.0f);
	}
	// }
	QCPP_LEAVE(); return;
}

// honey_fog.qc:152
void fog_setOverride (int c, glm::vec3 color, float density, float startAt, float duration)
{
	QCPP_ENTERF(8323, 14);
	// c.fog_override_owner = self;
	QSETI(c, fld::fog_override_owner, 395413, G->self);
	// c.fog_override_color = color;
	QSETV3(c, fld::fog_override_color, 395415, color);
	// c.fog_override_density = density;
	QSETF(c, fld::fog_override_density, 395417, density);
	// c.fog_override_colorBase = c.fog_current_color;
	QSETV3(c, fld::fog_override_colorBase, 395420, E(c)->fog_current_color);
	// c.fog_override_densityBase = c.fog_current_density;
	QSETF(c, fld::fog_override_densityBase, 395423, E(c)->fog_current_density);
	// if(startAt != -1)
	if (startAt != -1.0f)
	{
		// c.fog_override_fraction = startAt;
		QSETF(c, fld::fog_override_fraction, 395427, startAt);
		// else
		// c.fog_override_fraction = 0;
	}
	else
	{
		QSETF(c, fld::fog_override_fraction, 395430, 0.0f);
		// if(duration){
	}
	if (duration != 0.0f)
	{
		// c.fog_override_fractionStep = 0.05 / duration; //FIXME: This magic number should actually be tied to the framerate somehow
		QSETF(c, fld::fog_override_fractionStep, 395435, 0.0500000007f / duration);
		// if(c.fog_override_fractionStep <= 0) c.fog_override_fractionStep = 0.05;
		if (!(E(c)->fog_override_fractionStep <= 0.0f)) goto s395445;
		QSETF(c, fld::fog_override_fractionStep, 395440, 0.0500000007f);
		// }
		QCPP_LEAVE(); return;
	}
	// c.fog_override_fractionStep = 0.05;
	QSETF(c, fld::fog_override_fractionStep, 395443, 0.0500000007f);
	// }
s395445:
	QCPP_LEAVE(); return;
}

// honey_fog.qc:177
void fog_releaseOverride (int c)
{
	QCPP_ENTERF(8324, 3);
	// if(self != c.fog_override_owner) {
	if (G->self != E(c)->fog_override_owner)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// c.fog_override_owner = world;
	QSETI(c, fld::fog_override_owner, 395450, G->world);
	// if(c.fog_override_fractionStep == FOG_OVERRIDE_DIRECT_CONTROL) c.fog_override_fractionStep = -0.05;
	if (E(c)->fog_override_fractionStep == G->FOG_OVERRIDE_DIRECT_CONTROL_)
	{
		QSETF(c, fld::fog_override_fractionStep, 395455, -0.0500000007f);
		// }
		QCPP_LEAVE(); return;
	}
	// else if(c.fog_override_fractionStep > 0) c.fog_override_fractionStep = c.fog_override_fractionStep * -1;
	if (E(c)->fog_override_fractionStep > 0.0f)
	{
		QSETF(c, fld::fog_override_fractionStep, 395463, E(c)->fog_override_fractionStep * -1.0f);
	}
	// }
	QCPP_LEAVE(); return;
}

// honey_fog.qc:188
void fog_setOverrideConditional (int c, glm::vec3 color, float density, float currentFraction)
{
	QCPP_ENTERF(8325, 3);
	// if(c.fog_override_owner == self) return;
	if (E(c)->fog_override_owner == G->self)
	{
		QCPP_LEAVE(); return;
	}
	// c.fog_override_owner = self;
	QSETI(c, fld::fog_override_owner, 395470, G->self);
	// c.fog_override_color = color;
	QSETV3(c, fld::fog_override_color, 395472, color);
	// c.fog_override_density = density;
	QSETF(c, fld::fog_override_density, 395474, density);
	// c.fog_override_colorBase = c.fog_current_color;
	QSETV3(c, fld::fog_override_colorBase, 395477, E(c)->fog_current_color);
	// c.fog_override_densityBase = c.fog_current_density;
	QSETF(c, fld::fog_override_densityBase, 395480, E(c)->fog_current_density);
	// c.fog_override_fraction = currentFraction;
	QSETF(c, fld::fog_override_fraction, 395482, currentFraction);
	// c.fog_override_fractionStep = FOG_OVERRIDE_DIRECT_CONTROL;
	QSETF(c, fld::fog_override_fractionStep, 395484, G->FOG_OVERRIDE_DIRECT_CONTROL_);
	// c.fog_override_fractionControl = currentFraction;
	QSETF(c, fld::fog_override_fractionControl, 395486, currentFraction);
	// }
	QCPP_LEAVE(); return;
}

// honey_fog.qc:207
void fog_setOverrideFraction (int c, float fraction)
{
	QCPP_ENTERF(8326, 3);
	// if(self != c.fog_override_owner) return;
	if (G->self != E(c)->fog_override_owner)
	{
		QCPP_LEAVE(); return;
	}
	// c.fog_override_fractionControl = clamp(fraction, 0, 1);
	F(OFS_RETURN) = qc::clamp(fraction, 0.0f, 1.0f);
	QSETF(c, fld::fog_override_fractionControl, 395497, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// honey_fog.qc:221
void fogcontroller_linkgroups ()
{
	QCPP_ENTERF(8327, 4);
	int t, starte;
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 395500, G->SUB_Null);
	// if(self.oldenemy)
	if (E(G->self)->oldenemy)
	{
		// return;        // already linked by another controller
		QCPP_LEAVE(); return;
	}
	// foggroup_cnt = foggroup_cnt + 1;
	G->foggroup_cnt = G->foggroup_cnt + 1.0f;
	// self.cnt = foggroup_cnt;
	QSETF(G->self, fld::cnt, 395506, G->foggroup_cnt);
	// if(self.targetname == "")
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// self.owner = self;
		QSETI(G->self, fld::owner, 395511, G->self);
		// return;        // not in a group
		QCPP_LEAVE(); return;
	}
	// starte = self;
	starte = G->self;
	// t = self;
	t = G->self;
	// self.owner = starte;            // master
	for (;;)
	{
		QCPP_LOOP(5);
		QSETI(G->self, fld::owner, 395516, starte);
		// if(self.view_ofs) starte.view_ofs = self.view_ofs; //Target Color
		if (!qvnot(E(G->self)->view_ofs))
		{
			QSETV3(starte, fld::view_ofs, 395522, E(G->self)->view_ofs);
		}
		// if(self.ideal_yaw) starte.ideal_yaw = self.ideal_yaw; //Target Density
		if (E(G->self)->ideal_yaw != 0.0f)
		{
			QSETF(starte, fld::ideal_yaw, 395528, E(G->self)->ideal_yaw);
		}
		// if(self.attack_finished) starte.attack_finished = self.attack_finished; //Duration
		if (E(G->self)->attack_finished != 0.0f)
		{
			QSETF(starte, fld::attack_finished, 395534, E(G->self)->attack_finished);
		}
		// t = find(t, targetname, self.targetname);
		t = QBUILTINI(qb::find, t, fld::targetname, QF(E(G->self)->targetname));
		// if(!t)
		if (!t)
		{
			// self.oldenemy = starte;        // make the chain a loop
			QSETI(G->self, fld::oldenemy, 395542, starte);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(t.classname == "trigger_fogcontroller"){
		if (!QCPP_SEQ(E(t)->classname, QSTR(56530, "trigger_fogcontroller"))) continue;
		// if(t.oldenemy)
		if (E(t)->oldenemy)
		{
			// objerror ("cross connected fogcontrollers");
			QBUILTIN(qb::objerror, QSTR(62821, "cross connected fogcontrollers"));
		}
		// self.oldenemy = t;
		QSETI(G->self, fld::oldenemy, 395552, t);
		// self = t;
		G->self = t;
	}
	// } while (1);
}

// honey_fog.qc:267
float trigger_touching (int o)
{
	QCPP_ENTERF(8328, 9);
	glm::vec3 o_maxs, o_mins;
	// o_maxs = o.maxs + o.origin;
	o_maxs = E(o)->maxs + E(o)->origin;
	// o_mins = o.mins + o.origin;
	o_mins = E(o)->mins + E(o)->origin;
	// if(self.mins_x > o_maxs_x)
	if (E(G->self)->mins.x > o_maxs.x)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(self.mins_y > o_maxs_y)
	if (E(G->self)->mins.y > o_maxs.y)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(self.mins_z > o_maxs_z)
	if (E(G->self)->mins.z > o_maxs.z)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(self.maxs_x < o_mins_x)
	if (E(G->self)->maxs.x < o_mins.x)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(self.maxs_y < o_mins_y)
	if (E(G->self)->maxs.y < o_mins.y)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(self.maxs_z < o_mins_z)
	if (E(G->self)->maxs.z < o_mins.z)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// return TRUE;
	return QRET(G->TRUE_);
}

// honey_fog.qc:288
float trigger_touching_group (int o)
{
	QCPP_ENTERF(8329, 3);
	float touching;
	int starte, oself;
	// touching = FALSE;
	touching = G->cVR_OffHand;
	// if(!self.owner) return trigger_touching(o); // Not in a group
	if (!E(G->self)->owner)
	{
		return QRET(qc::trigger_touching(o));
	}
	// oself = self;
	oself = G->self;
	// starte = self.owner;
	starte = E(G->self)->owner;
	// self = starte;
	G->self = starte;
	// touching = trigger_touching(o);
s395597:
	QCPP_LOOP(2);
	touching = qc::trigger_touching(o);
	// if(touching) break;
	if (touching != 0.0f)
	{
		// self = self.oldenemy;
	}
	else
	{
		G->self = E(G->self)->oldenemy;
		// }while(self != starte && self != world);
		if ((G->self != starte) && (G->self != G->world)) goto s395597;
		// self = oself;
	}
	G->self = oself;
	// return touching;
	return QRET(touching);
}

// honey_fog.qc:311
void fogcontroller_think ()
{
	QCPP_ENTERF(8330, 2);
	float t0;
	// if(trigger_touching_group(self.enemy)){
	t0 = qc::trigger_touching_group(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 395615, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// fog_releaseLocal(self.enemy);
	qc::fog_releaseLocal(QI(QF(E(G->self)->enemy)));
	// self.state = 0;
	QSETF(G->self, fld::state, 395620, 0.0f);
	// foggroup_current = 0;
	G->foggroup_current = 0.0f;
	// };
	QCPP_LEAVE(); return;
}

// honey_fog.qc:323
void fogcontroller_enable ()
{
	QCPP_ENTERF(8331, 7);
	// self.state = 1;
	QSETF(G->self, fld::state, 395624, 1.0f);
	// fog_setLocal(self.enemy, self.view_ofs, self.ideal_yaw, self.attack_finished);
	qc::fog_setLocal(QI(QF(E(G->self)->enemy)), E(G->self)->view_ofs, E(G->self)->ideal_yaw, E(G->self)->attack_finished);
	// self.think = fogcontroller_think;
	QSETI(G->self, fld::think, 395631, G->fogcontroller_think);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 395634, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// honey_fog.qc:333
void fogcontroller_touch ()
{
	QCPP_ENTERF(8332, 3);
	float t1;
	int t0;
	// if(other.classname != "player") return;
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		QCPP_LEAVE(); return;
	}
	// if(self.owner) self = self.owner; //Delegate to master
	if (E(G->self)->owner)
	{
		G->self = E(G->self)->owner;
	}
	// if(self.state && foggroup_current == self.cnt) return;
	t0 = QI(E(G->self)->state);
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = G->foggroup_current == E(G->self)->cnt;
	}
	if (QF(t0) && t1)
	{
		QCPP_LEAVE(); return;
	}
	// foggroup_current = self.cnt;
	G->foggroup_current = E(G->self)->cnt;
	// self.enemy = other;
	QSETI(G->self, fld::enemy, 395653, G->other);
	// fogcontroller_enable();
	qc::fogcontroller_enable();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_fogcontroller (.5 .5 .5) ?
    while inside the global fog is faded to the specified color and density.
    the transition takes as long as specified.
    DO NOT make it possible for the player to get from one controller
    to another while the effect from the first is still active.

*/
// honey_fog.qc:359
void trigger_fogcontroller ()
{
	QCPP_ENTERF(8333, 3);
	// if(!self.view_ofs) self.view_ofs = '1 0 0'; //Target Color
	if (qvnot(E(G->self)->view_ofs))
	{
		QSETV3(G->self, fld::view_ofs, 395660, glm::vec3(1.0f, 0.0f, 0.0f));
	}
	// if(!self.ideal_yaw) self.ideal_yaw = 0.5; //Target Density
	if (!QI(E(G->self)->ideal_yaw))
	{
		QSETF(G->self, fld::ideal_yaw, 395664, 0.5f);
	}
	// if(!self.attack_finished) self.attack_finished = 1; //Duration
	if (!QI(E(G->self)->attack_finished))
	{
		QSETF(G->self, fld::attack_finished, 395668, 1.0f);
	}
	// self.touch = fogcontroller_touch;
	QSETI(G->self, fld::touch, 395670, G->fogcontroller_touch);
	// self.think = fogcontroller_linkgroups;
	QSETI(G->self, fld::think, 395672, G->fogcontroller_linkgroups);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 395675, G->time + 0.100000001f);
	// InitTrigger();
	qc::InitTrigger();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void setFog ()
{
	float *const qg = qcvm->globals;
	qc::setFog (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2));
	QCPP_DONEG();
}
void fog_updateAll ()
{
	float *const qg = qcvm->globals;
	qc::fog_updateAll ();
	QCPP_DONEG();
}
void fog_setLocal ()
{
	float *const qg = qcvm->globals;
	qc::fog_setLocal (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void fog_releaseLocal ()
{
	float *const qg = qcvm->globals;
	qc::fog_releaseLocal (I(OFS_PARM0));
	QCPP_DONEG();
}
void fog_setOverride ()
{
	float *const qg = qcvm->globals;
	qc::fog_setOverride (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
	QCPP_DONEG();
}
void fog_releaseOverride ()
{
	float *const qg = qcvm->globals;
	qc::fog_releaseOverride (I(OFS_PARM0));
	QCPP_DONEG();
}
void fog_setOverrideConditional ()
{
	float *const qg = qcvm->globals;
	qc::fog_setOverrideConditional (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void fog_setOverrideFraction ()
{
	float *const qg = qcvm->globals;
	qc::fog_setOverrideFraction (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void fogcontroller_linkgroups ()
{
	float *const qg = qcvm->globals;
	qc::fogcontroller_linkgroups ();
	QCPP_DONEG();
}
void trigger_touching ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::trigger_touching (I(OFS_PARM0));
}
void trigger_touching_group ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::trigger_touching_group (I(OFS_PARM0));
}
void fogcontroller_think ()
{
	float *const qg = qcvm->globals;
	qc::fogcontroller_think ();
	QCPP_DONEG();
}
void fogcontroller_enable ()
{
	float *const qg = qcvm->globals;
	qc::fogcontroller_enable ();
	QCPP_DONEG();
}
void fogcontroller_touch ()
{
	float *const qg = qcvm->globals;
	qc::fogcontroller_touch ();
	QCPP_DONEG();
}
void trigger_fogcontroller ()
{
	float *const qg = qcvm->globals;
	qc::trigger_fogcontroller ();
	QCPP_DONEG();
}
} // namespace qct
