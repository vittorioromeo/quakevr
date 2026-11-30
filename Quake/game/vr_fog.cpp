// vr_fog.cpp -- the game code of QuakeC's vr_fog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr_mg.h"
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
constexpr int MG_fog_valid = 1963;
constexpr int fog_density = 1964;
constexpr int fog_color = 1965;
constexpr int targetname = 91;
constexpr int fog_info_entity = 1969;
constexpr int fog_active_fog_trigger = 1968;
constexpr int delay = 512;
constexpr int use = 43;
constexpr int touch = 42;
constexpr int target = 90;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int remove = 14;
constexpr int objerror = 10;
} // namespace qb
} // namespace

namespace qc
{

// vr_fog.qc:27
void VR_Fog_Set (int client, float density, glm::vec3 color, float transitionTime)
{
	QCPP_ENTERF(1718, 11);
	int oldmsg, t0;
	// client.MG_fog_valid = TRUE;
	QSETF(client, fld::MG_fog_valid, 148407, G->TRUE_);
	// client.fog_density = density;
	QSETF(client, fld::fog_density, 148409, density);
	// client.fog_color = color;
	QSETV3(client, fld::fog_color, 148411, color);
	// entity oldmsg = msg_entity;
	oldmsg = G->msg_entity;
	// msg_entity = client;
	G->msg_entity = client;
	// WriteByte(MSG_ONE, 41); // svc_fog: density/R/G/B bytes and hundredths-of-a-second short
	qc::WriteByte(G->TRUE_, 41.0f);
	// WriteByte(MSG_ONE, floor(clamp(density, 0, 1) * 255 + 0.5));
	t0 = QI(qc::clamp(density, 0.0f, 1.0f) * 255.0f);
	F(OFS_RETURN) = qbi::floor(QF(t0) + 0.5f);
	qc::WriteByte(G->TRUE_, F(OFS_RETURN));
	// WriteByte(MSG_ONE, floor(clamp(color_x, 0, 1) * 255 + 0.5));
	t0 = QI(qc::clamp(color.x, 0.0f, 1.0f) * 255.0f);
	F(OFS_RETURN) = qbi::floor(QF(t0) + 0.5f);
	qc::WriteByte(G->TRUE_, F(OFS_RETURN));
	// WriteByte(MSG_ONE, floor(clamp(color_y, 0, 1) * 255 + 0.5));
	t0 = QI(qc::clamp(color.y, 0.0f, 1.0f) * 255.0f);
	F(OFS_RETURN) = qbi::floor(QF(t0) + 0.5f);
	qc::WriteByte(G->TRUE_, F(OFS_RETURN));
	// WriteByte(MSG_ONE, floor(clamp(color_z, 0, 1) * 255 + 0.5));
	t0 = QI(qc::clamp(color.z, 0.0f, 1.0f) * 255.0f);
	F(OFS_RETURN) = qbi::floor(QF(t0) + 0.5f);
	qc::WriteByte(G->TRUE_, F(OFS_RETURN));
	// WriteShort(MSG_ONE, floor(clamp(transitionTime, 0, 327.67) * 100 + 0.5));
	t0 = QI(qc::clamp(transitionTime, 0.0f, 327.670013f) * 100.0f);
	F(OFS_RETURN) = qbi::floor(QF(t0) + 0.5f);
	qc::WriteShort(G->TRUE_, F(OFS_RETURN));
	// msg_entity = oldmsg;
	G->msg_entity = oldmsg;
	// }
	QCPP_LEAVE(); return;
}

// vr_fog.qc:43
int VR_Fog_InfoEntity (int e, int field)
{
	QCPP_ENTERF(1719, 3);
	// if(e.field != "")
	if (QI(QCPP_SNE(QCPP_LOAD(e, field), QSTR(53425, ""))))
	{
		// e = find(world, targetname, e.field);
		e = QBUILTINI(qb::find, G->world, fld::targetname, QCPP_LOADF(e, field));
		// if(e.classname == "info_fog")
		if (QCPP_SEQ(E(e)->classname, QSTR(55388, "info_fog")))
		{
			// return e;
			return QRET(e);
		}
		// return world;
	}
	return QRET(G->world);
}

// vr_fog.qc:55
float VR_Fog_PushFrom (int client, int source, float transitionTime)
{
	QCPP_ENTERF(1720, 3);
	float t1;
	int t0;
	glm::vec3 v0;
	// if(client.classname != "player") return FALSE;
	if (QI(QCPP_SNE(E(client)->classname, QSTR(53483, "player"))))
	{
		return QRET(0.0f);
	}
	// source = VR_Fog_InfoEntity(source);
	source = qc::VR_Fog_InfoEntity(source, fld::fog_info_entity);
	// if(!source) return FALSE;
	if (!source)
	{
		return QRET(0.0f);
	}
	// if(source.fog_density || source.fog_color || (source.spawnflags & MG_FORCE_SET_FOG))
	t0 = QI(E(source)->fog_density);
	v0 = E(source)->fog_color;
	t1 = qdot(v0, v0);
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		t1 = (float)((int)E(source)->spawnflags & (int)G->TRUE_);
	}
	if (QF(t0) || t1)
	{
		// VR_Fog_Set(client, source.fog_density, source.fog_color, transitionTime);
		qc::VR_Fog_Set(client, E(source)->fog_density, E(source)->fog_color, transitionTime);
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// return FALSE;
	return QRET(0.0f);
}

/*QUAKED info_fog (0.5 .5 .8) (-8 -8 -8) (8 8 8)
Fog value definition
wait: fog density
dest: fog color
*/
// vr_fog.qc:75
void info_fog ()
{
	QCPP_ENTERF(1721, 1);
	float t1 = F(80526); // (read before written on a path: the VM's slot)
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(!self.fog_density) self.fog_density = 0.05;
	if (!QI(E(G->self)->fog_density))
	{
		QSETF(G->self, fld::fog_density, 148516, 0.0500000007f);
	}
	// if(self.fog_color_x > 1.0 || self.fog_color_y > 1.0 || self.fog_color_z > 1.0) //Not in 0..1 range?
	t0 = E(G->self)->fog_color.x > 1.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->fog_color.y > 1.0f;
	}
	if ((t0 || t1) || E(G->self)->fog_color.z > 1.0f)
	{
		// self.fog_color = self.fog_color * (1.0 / 255);
		QSETV3(G->self, fld::fog_color, 148531, E(G->self)->fog_color * 0.00392156886f);
	}
	// }
	QCPP_LEAVE(); return;
}

// vr_fog.qc:86
void MG_trigger_fog_activate ()
{
	QCPP_ENTERF(1722, 3);
	// if(self == other.fog_active_fog_trigger) return;
	if (G->self == E(G->other)->fog_active_fog_trigger)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.classname != "player") // Yoder add, 27/09/2020 to fix crash
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// other.fog_active_fog_trigger = self;
	QSETI(G->other, fld::fog_active_fog_trigger, 148542, G->self);
	// VR_Fog_PushFrom(other, self, self.delay);
	qc::VR_Fog_PushFrom(G->other, G->self, E(G->self)->delay);
	// }
	QCPP_LEAVE(); return;
}

// vr_fog.qc:99
void MG_trigger_fog_use ()
{
	QCPP_ENTERF(1723, 3);
	int oother;
	// entity oother = other;
	oother = G->other;
	// other = activator;
	G->other = G->activator;
	// MG_trigger_fog_activate();
	qc::MG_trigger_fog_activate();
	// other = oother;
	G->other = oother;
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_fog (0.5 .5 .8) (? ? ?) (? ? ?)
Trigger to transition fog
fog_info_entity: info_fog that contains values this trigger should use.
delay: time to fade the transition over
*/
// vr_fog.qc:106
void trigger_fog ()
{
	QCPP_ENTERF(1724, 1);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(coop || deathmatch)
	if (G->coop || G->deathmatch)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!self.delay) self.delay = 0.5;
	if (!QI(E(G->self)->delay))
	{
		QSETF(G->self, fld::delay, 148566, 0.5f);
	}
	// self.use = MG_trigger_fog_use;
	QSETI(G->self, fld::use, 148568, G->MG_trigger_fog_use);
	// if ( !(self.spawnflags & MG_SPAWNFLAG_NOTOUCH) )
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_)))
	{
		// self.touch = MG_trigger_fog_activate;
		QSETI(G->self, fld::touch, 148573, G->MG_trigger_fog_activate);
	}
	// InitTrigger ();
	qc::InitTrigger();
	// }
	QCPP_LEAVE(); return;
}

// vr_fog.qc:128
float MG_trigger_fog_transition_touch_get_tween (int pl)
{
	QCPP_ENTERF(1725, 10);
	float tween;
	glm::vec3 t, b;
	// vector t = pl.origin - (self.origin + self.mins);
	t = E(pl)->origin - (E(G->self)->origin + E(G->self)->mins);
	// vector b = self.size;
	b = E(G->self)->size;
	// float tween = 0;
	tween = 0.0f;
	// if(self.style == 0)
	switch (qcpp_case(E(G->self)->style))
	{
	case 0:
		// if(b_x) tween = t_x / b_x;
		if (b.x != 0.0f)
		{
			tween = t.x / b.x;
		}
		// else if(self.style == 1)
		break;
	case 1:
		// if(b_y) tween = t_y / b_y;
		if (b.y != 0.0f)
		{
			tween = t.y / b.y;
		}
		// else if(self.style == 2)
		break;
	case 2:
		// if(b_z) tween = t_z / b_z;
		if (b.z != 0.0f)
		{
			tween = t.z / b.z;
		}
		// if(tween < 0) tween = 0;
		break;
	}
	if (tween < 0.0f)
	{
		tween = 0.0f;
	}
	// if(tween > 1) tween = 1;
	if (tween > 1.0f)
	{
		tween = 1.0f;
	}
	// return tween;
	return QRET(tween);
}

// vr_fog.qc:152
void MG_trigger_fog_transition_touch ()
{
	QCPP_ENTERF(1726, 3);
	float tween, density;
	int fog1, fog2, t0;
	glm::vec3 color;
	// if(other.classname != "player") return;
	if (QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"))))
	{
		QCPP_LEAVE(); return;
	}
	// float tween = MG_trigger_fog_transition_touch_get_tween(other);
	tween = qc::MG_trigger_fog_transition_touch_get_tween(G->other);
	// entity fog1 = VR_Fog_InfoEntity(self);
	fog1 = qc::VR_Fog_InfoEntity(G->self, fld::fog_info_entity);
	// entity fog2 = VR_Fog_InfoEntity(self, target);
	fog2 = qc::VR_Fog_InfoEntity(G->self, fld::target);
	// float density = ((1 - tween) * fog1.fog_density) + (tween * fog2.fog_density);
	t0 = QI((1.0f - tween) * E(fog1)->fog_density);
	density = QF(t0) + (tween * E(fog2)->fog_density);
	// vector color = ((1 - tween) * fog1.fog_color) + (tween * fog2.fog_color);
	color = ((1.0f - tween) * E(fog1)->fog_color) + (tween * E(fog2)->fog_color);
	// VR_Fog_Set(other, density, color);
	qc::VR_Fog_Set(G->other, density, color, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_fog_transition (0.5 .5 .8) (? ? ?) (? ? ?)
Trigger to transition fog between two sides.
fog_info_entity: info_fog that contains values this trigger should use on the 'left' side.
target: info_fog that contains values this trigger should use on the 'right' side.
style: Which axis this trigger fades across. 0 = X, 1 = Y, 2 = Z
*/
// vr_fog.qc:172
void trigger_fog_transition ()
{
	QCPP_ENTERF(1727, 1);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(coop || deathmatch)
	if (G->coop || G->deathmatch)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.style < 0 || self.style > 2)
	if (E(G->self)->style < 0.0f || E(G->self)->style > 2.0f)
	{
		// objerror("Invalid style for trigger_fog_transition. Needs to be 0, 1 or 2.");
		QBUILTIN(qb::objerror, QSTR(55390, "Invalid style for trigger_fog_transition. Needs to be 0, 1 o..."));
	}
	// self.touch = MG_trigger_fog_transition_touch;
	QSETI(G->self, fld::touch, 148663, G->MG_trigger_fog_transition_touch);
	// InitTrigger ();
	qc::InitTrigger();
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Fog_Set ()
{
	float *const qg = qcvm->globals;
	qc::VR_Fog_Set (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_Fog_InfoEntity ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Fog_InfoEntity (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Fog_PushFrom ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Fog_PushFrom (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
}
void info_fog ()
{
	float *const qg = qcvm->globals;
	qc::info_fog ();
	QCPP_DONEG();
}
void MG_trigger_fog_activate ()
{
	float *const qg = qcvm->globals;
	qc::MG_trigger_fog_activate ();
	QCPP_DONEG();
}
void MG_trigger_fog_use ()
{
	float *const qg = qcvm->globals;
	qc::MG_trigger_fog_use ();
	QCPP_DONEG();
}
void trigger_fog ()
{
	float *const qg = qcvm->globals;
	qc::trigger_fog ();
	QCPP_DONEG();
}
void MG_trigger_fog_transition_touch_get_tween ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG_trigger_fog_transition_touch_get_tween (I(OFS_PARM0));
}
void MG_trigger_fog_transition_touch ()
{
	float *const qg = qcvm->globals;
	qc::MG_trigger_fog_transition_touch ();
	QCPP_DONEG();
}
void trigger_fog_transition ()
{
	float *const qg = qcvm->globals;
	qc::trigger_fog_transition ();
	QCPP_DONEG();
}
} // namespace qct
