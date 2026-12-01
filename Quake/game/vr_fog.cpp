// vr_fog.cpp -- the game code of QuakeC's vr_fog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr_mg.h"
#include "decls/vr_util.h"
#include "gview/vr_fog.h"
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
constexpr int fog_info_entity = 1969;
constexpr int target = 90;
} // namespace fld
namespace qb
{
} // namespace qb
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
	int oldmsg, t0;
	// client.MG_fog_valid = TRUE;
	client.set (&qfields::MG_fog_valid, G->TRUE_);
	// client.fog_density = density;
	client.set (&qfields::fog_density, density);
	// client.fog_color = color;
	client.set (&qfields::fog_color, color);
	// entity oldmsg = msg_entity;
	oldmsg = G->msg_entity.ofs ();
	// msg_entity = client;
	G->msg_entity = client;
	// WriteByte(MSG_ONE, 41); // svc_fog: density/R/G/B bytes and hundredths-of-a-second short
	qc::WriteByte (G->TRUE_, 41.0f);
	// WriteByte(MSG_ONE, floor(clamp(density, 0, 1) * 255 + 0.5));
	t0 = QI (qc::clamp (density, 0.0f, 1.0f) * 255.0f);
	qc::WriteByte (G->TRUE_, qbi::floor (QF (t0) + 0.5f));
	// WriteByte(MSG_ONE, floor(clamp(color_x, 0, 1) * 255 + 0.5));
	t0 = QI (qc::clamp (color.x, 0.0f, 1.0f) * 255.0f);
	qc::WriteByte (G->TRUE_, qbi::floor (QF (t0) + 0.5f));
	// WriteByte(MSG_ONE, floor(clamp(color_y, 0, 1) * 255 + 0.5));
	t0 = QI (qc::clamp (color.y, 0.0f, 1.0f) * 255.0f);
	qc::WriteByte (G->TRUE_, qbi::floor (QF (t0) + 0.5f));
	// WriteByte(MSG_ONE, floor(clamp(color_z, 0, 1) * 255 + 0.5));
	t0 = QI (qc::clamp (color.z, 0.0f, 1.0f) * 255.0f);
	qc::WriteByte (G->TRUE_, qbi::floor (QF (t0) + 0.5f));
	// WriteShort(MSG_ONE, floor(clamp(transitionTime, 0, 327.67) * 100 + 0.5));
	t0 = QI (qc::clamp (transitionTime, 0.0f, 327.670013f) * 100.0f);
	qc::WriteShort (G->TRUE_, qbi::floor (QF (t0) + 0.5f));
	// msg_entity = oldmsg;
	G->msg_entity = Ent (oldmsg);
	// }
}

// vr_fog.qc:43
Ent VR_Fog_InfoEntity (Ent e, int field)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Fog_InfoEntity);
	// if(e.field != "")
	if (QI (QCPP_SNE (QCPP_LOAD (e, field), qstr::empty)))
	{
		// e = find(world, targetname, e.field);
		e = bi::find (G->world, fld::targetname, Str (QI (QCPP_LOADF (e, field))));
		// if(e.classname == "info_fog")
		if (QCPP_SEQ (E (e)->classname, qstr::info_fog))
		{
			// return e;
			return e;
		}
		// return world;
	}
	return G->world;
}

// vr_fog.qc:55
float VR_Fog_PushFrom (Ent client, Ent source, float transitionTime)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Fog_PushFrom);
	float t1;
	int t0;
	glm::vec3 v0;
	// if(client.classname != "player") return FALSE;
	if (QI (QCPP_SNE (E (client)->classname, qstr::player)))
	{
		return 0.0f;
	}
	// source = VR_Fog_InfoEntity(source);
	source = qc::VR_Fog_InfoEntity (source, fld::fog_info_entity);
	// if(!source) return FALSE;
	if (!source)
	{
		return 0.0f;
	}
	// if(source.fog_density || source.fog_color || (source.spawnflags & MG_FORCE_SET_FOG))
	t0 = QI (E (source)->fog_density);
	v0 = E (source)->fog_color;
	t1 = qdot (v0, v0);
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = (float)((int)E (source)->spawnflags & (int)G->TRUE_);
	}
	if (QF (t0) || t1)
	{
		// VR_Fog_Set(client, source.fog_density, source.fog_color, transitionTime);
		qc::VR_Fog_Set (client, E (source)->fog_density, E (source)->fog_color, transitionTime);
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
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
	float t1 = F (80526); // (read before written on a path: the VM's slot)
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard (self);
	if (!QI (t0))
	{
		return;
	}
	// if(!self.fog_density) self.fog_density = 0.05;
	if (!QI (self->fog_density))
	{
		self.set (&qfields::fog_density, 0.0500000007f);
	}
	// if(self.fog_color_x > 1.0 || self.fog_color_y > 1.0 || self.fog_color_z > 1.0) //Not in 0..1 range?
	t0 = self->fog_color.x > 1.0f;
	if (!QI (t0))
	{
		t1 = self->fog_color.y > 1.0f;
	}
	if ((t0 || t1) || self->fog_color.z > 1.0f)
	{
		// self.fog_color = self.fog_color * (1.0 / 255);
		self.set (&qfields::fog_color, self->fog_color * 0.00392156886f);
	}
	// }
}

// vr_fog.qc:86
void MG_trigger_fog_activate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_trigger_fog_activate);
	// if(self == other.fog_active_fog_trigger) return;
	if (self == E (G->other)->fog_active_fog_trigger)
	{
		return;
	}
	// if (other.classname != "player") // Yoder add, 27/09/2020 to fix crash
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// other.fog_active_fog_trigger = self;
	G->other.set (&qfields::fog_active_fog_trigger, self);
	// VR_Fog_PushFrom(other, self, self.delay);
	qc::VR_Fog_PushFrom (G->other, self, self->delay);
	// }
}

// vr_fog.qc:99
void MG_trigger_fog_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_trigger_fog_use);
	int oother;
	// entity oother = other;
	oother = G->other.ofs ();
	// other = activator;
	G->other = G->activator;
	// MG_trigger_fog_activate();
	qc::MG_trigger_fog_activate (self);
	// other = oother;
	G->other = Ent (oother);
	// };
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
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard (self);
	if (!QI (t0))
	{
		return;
	}
	// if(coop || deathmatch)
	if (G->coop || G->deathmatch)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if(!self.delay) self.delay = 0.5;
	if (!QI (self->delay))
	{
		self.set (&qfields::delay, 0.5f);
	}
	// self.use = MG_trigger_fog_use;
	self.set (&qfields::use, G->MG_trigger_fog_use);
	// if ( !(self.spawnflags & MG_SPAWNFLAG_NOTOUCH) )
	if (!QI ((float)((int)self->spawnflags & (int)G->TRUE_)))
	{
		// self.touch = MG_trigger_fog_activate;
		self.set (&qfields::touch, G->MG_trigger_fog_activate);
	}
	// InitTrigger ();
	qc::InitTrigger (self);
	// }
}

// vr_fog.qc:128
float MG_trigger_fog_transition_touch_get_tween (Ent self, Ent pl)
{
	const FnFrame frame (fnum::MG_trigger_fog_transition_touch_get_tween);
	float tween;
	glm::vec3 t, b;
	// vector t = pl.origin - (self.origin + self.mins);
	t = E (pl)->origin - (self->origin + self->mins);
	// vector b = self.size;
	b = self->size;
	// float tween = 0;
	tween = 0.0f;
	// if(self.style == 0)
	switch (qcpp_case (self->style))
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
	return tween;
}

// vr_fog.qc:152
void MG_trigger_fog_transition_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_trigger_fog_transition_touch);
	float tween, density;
	int fog1, fog2, t0;
	glm::vec3 color;
	// if(other.classname != "player") return;
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	// float tween = MG_trigger_fog_transition_touch_get_tween(other);
	tween = qc::MG_trigger_fog_transition_touch_get_tween (self, G->other);
	// entity fog1 = VR_Fog_InfoEntity(self);
	fog1 = qc::VR_Fog_InfoEntity (self, fld::fog_info_entity).ofs ();
	// entity fog2 = VR_Fog_InfoEntity(self, target);
	fog2 = qc::VR_Fog_InfoEntity (self, fld::target).ofs ();
	// float density = ((1 - tween) * fog1.fog_density) + (tween * fog2.fog_density);
	t0 = QI ((1.0f - tween) * E (fog1)->fog_density);
	density = QF (t0) + (tween * E (fog2)->fog_density);
	// vector color = ((1 - tween) * fog1.fog_color) + (tween * fog2.fog_color);
	color = ((1.0f - tween) * E (fog1)->fog_color) + (tween * E (fog2)->fog_color);
	// VR_Fog_Set(other, density, color);
	qc::VR_Fog_Set (G->other, density, color, 0.0f);
	// }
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
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard (self);
	if (!QI (t0))
	{
		return;
	}
	// if(coop || deathmatch)
	if (G->coop || G->deathmatch)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if(self.style < 0 || self.style > 2)
	if (self->style < 0.0f || self->style > 2.0f)
	{
		// objerror("Invalid style for trigger_fog_transition. Needs to be 0, 1 or 2.");
		bi::objerror (qstr::invalid_style_for_trigger_fog_transition);
	}
	// self.touch = MG_trigger_fog_transition_touch;
	self.set (&qfields::touch, G->MG_trigger_fog_transition_touch);
	// InitTrigger ();
	qc::InitTrigger (self);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Fog_Set ()
{
	float* const qg = qcvm->globals;
	qc::VR_Fog_Set (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Fog_InfoEntity ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Fog_InfoEntity (Ent (I (OFS_PARM0)), I (OFS_PARM1)).ofs ();
}
void VR_Fog_PushFrom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Fog_PushFrom (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void info_fog ()
{
	float* const qg = qcvm->globals;
	qc::info_fog (game::self ());
	QCPP_DONEG ();
}
void MG_trigger_fog_activate ()
{
	float* const qg = qcvm->globals;
	qc::MG_trigger_fog_activate (game::self ());
	QCPP_DONEG ();
}
void MG_trigger_fog_use ()
{
	float* const qg = qcvm->globals;
	qc::MG_trigger_fog_use (game::self ());
	QCPP_DONEG ();
}
void trigger_fog ()
{
	float* const qg = qcvm->globals;
	qc::trigger_fog (game::self ());
	QCPP_DONEG ();
}
void MG_trigger_fog_transition_touch_get_tween ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG_trigger_fog_transition_touch_get_tween (game::self (), Ent (I (OFS_PARM0)));
}
void MG_trigger_fog_transition_touch ()
{
	float* const qg = qcvm->globals;
	qc::MG_trigger_fog_transition_touch (game::self ());
	QCPP_DONEG ();
}
void trigger_fog_transition ()
{
	float* const qg = qcvm->globals;
	qc::trigger_fog_transition (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
