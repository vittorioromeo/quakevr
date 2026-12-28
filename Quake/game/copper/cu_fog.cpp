// cu_fog.cpp -- the game code of QuakeC's copper/cu_fog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/copper/cu_fog.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_fog_fixKeys = 22685;
constexpr int cu_fog_sigdif = 22686;
constexpr int cu_fog_lerpf = 22687;
constexpr int cu_fog_lerpHermite = 22688;
constexpr int cu_fog_save = 22689;
constexpr int cu_fog_setFromEnt = 22690;
constexpr int cu_fog_set = 22691;
constexpr int cu_fog_blendTouch = 22692;
constexpr int cu_trigger_fogblend = 22693;
constexpr int cu_target_fogblend_use = 22694;
constexpr int cu_fog_blendTimeThink = 22695;
constexpr int cu_target_fogblend = 22696;
constexpr int cu_SUB_Null = 21828;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm r_skyfog {76022}; // "r_skyfog "
constexpr game::StrImm setting_fog_values_nl {76021}; // "setting fog values\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_fog.qc:48
void cu_fog_fixKeys (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fog_fixKeys);
	if (qveq (self->fog_color, qk::VEC_ORIGIN))
	{
		self.set (&qfields::fog_density, qc::cu_zeroconvertdefault (self->fog_density, -1.0f));
	}
	else if (self->fog_density <= 0.0f)
	{
		self.set (&qfields::fog_density, 0.0f);
	}
	if (qveq (self->cu_fog_color2, qk::VEC_ORIGIN))
	{
		self.set (&qfields::cu_fog_density2, qc::cu_zeroconvertdefault (self->cu_fog_density2, -1.0f));
	}
	else if (self->cu_fog_density2 <= 0.0f)
	{
		self.set (&qfields::cu_fog_density2, 0.0f);
	}
	if ((self->fog_color.x > 1.0f) || (self->fog_color.y > 1.0f) || (self->fog_color.z > 1.0f))
	{
		self.set (&qfields::fog_color, self->fog_color * 0.00392156886f);
	}
	if (((self->cu_fog_color2.x > 1.0f) || (self->cu_fog_color2.y > 1.0f)) || self->cu_fog_color2.z > 1.0f)
	{
		self.set (&qfields::cu_fog_color2, self->cu_fog_color2 * 0.00392156886f);
	}
	self.set (&qfields::cu_fog_sky, qc::cu_zeroconvertdefault (self->cu_fog_sky, -1.0f));
	self.set (&qfields::cu_fog_sky2, qc::cu_zeroconvertdefault (self->cu_fog_sky2, -1.0f));
}

// copper/cu_fog.qc:77
float cu_fog_sigdif (Ent cu_e, float cu_dens, glm::vec3 cu_col, float cu_sky)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fog_sigdif);
	float cu_sig;
	if (((E (cu_e)->fog_density + cu_dens) * 0.5f) < 0.100000001f)
	{
		cu_sig = 0.00249999994f;
	}
	else
	{
		cu_sig = 0.00499999989f;
	}
	if (qbi::fabs (E (cu_e)->fog_density - cu_dens) > cu_sig)
	{
		return 1.0f;
	}
	if (((E (cu_e)->cu_fog_sky + cu_sky) * 0.5f) < 0.100000001f)
	{
		cu_sig = 0.00499999989f;
	}
	else
	{
		cu_sig = 0.00999999978f;
	}
	if (qbi::fabs (E (cu_e)->cu_fog_sky - cu_sky) > cu_sig)
	{
		return 1.0f;
	}
	if (((E (cu_e)->fog_color.x + cu_col.x) * 0.5f) < 0.100000001f)
	{
		cu_sig = 0.00499999989f;
	}
	else
	{
		cu_sig = 0.00999999978f;
	}
	if (qbi::fabs (E (cu_e)->fog_color.x - cu_col.x) > cu_sig)
	{
		return 1.0f;
	}
	if (((E (cu_e)->fog_color.y + cu_col.y) * 0.5f) < 0.100000001f)
	{
		cu_sig = 0.00499999989f;
	}
	else
	{
		cu_sig = 0.00999999978f;
	}
	if (qbi::fabs (E (cu_e)->fog_color.y - cu_col.y) > cu_sig)
	{
		return 1.0f;
	}
	if (((E (cu_e)->fog_color.z + cu_col.z) * 0.5f) < 0.100000001f)
	{
		cu_sig = 0.00499999989f;
	}
	else
	{
		cu_sig = 0.00999999978f;
	}
	if (qbi::fabs (E (cu_e)->fog_color.z - cu_col.z) > cu_sig)
	{
		return 1.0f;
	}
	return 0.0f;
}

// copper/cu_fog.qc:104
float cu_fog_lerpf (float cu_a, float cu_b, float cu_f)
{
	const FnFrame frame (fnum::cu_fog_lerpf);
	if ((cu_a < 0.0f) || (cu_f >= 1.0f))
	{
		return cu_b;
	}
	if ((cu_b < 0.0f) || (cu_f <= 0.0f))
	{
		return cu_a;
	}
	return (cu_b * cu_f) + (cu_a * (1.0f - cu_f));
}

// copper/cu_fog.qc:111
float cu_fog_lerpHermite (float cu_a, float cu_b, float cu_f)
{
	const FnFrame frame (fnum::cu_fog_lerpHermite);
	if ((cu_a < 0.0f) || (cu_f >= 1.0f))
	{
		return cu_b;
	}
	if ((cu_b < 0.0f) || (cu_f <= 0.0f))
	{
		return cu_a;
	}
	return qc::cu_lerpHermite (cu_a, cu_b, cu_f);
}

// copper/cu_fog.qc:124
void cu_fog_save (Ent cu_client, float cu_density, glm::vec3 cu_color, float cu_sky)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fog_save);
	if (QI (QCPP_SNE (E (cu_client)->classname, qstr::player)))
	{
		return;
	}
	cu_client.set (&qfields::fog_density, cu_density);
	cu_client.set (&qfields::fog_color, cu_color);
	cu_client.set (&qfields::cu_fog_sky, cu_sky);
}

// copper/cu_fog.qc:139
void cu_fog_setFromEnt (Ent cu_client, Ent cu_fogger)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fog_setFromEnt);
	bi::dprint (qstr::setting_fog_values_nl);
	if (E (cu_fogger)->fog_density == -1.0f && E (cu_fogger)->cu_fog_sky == -1.0f)
	{
		return;
	}
	qc::cu_fog_set (cu_client, E (cu_fogger)->fog_density, E (cu_fogger)->fog_color, E (cu_fogger)->cu_fog_sky);
}

// copper/cu_fog.qc:155
void cu_fog_set (Ent cu_client, float cu_density, glm::vec3 cu_color, float cu_sky)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fog_set);
	if (QI (QCPP_SNE (E (cu_client)->classname, qstr::player)))
	{
		QCPP_DONE ();
		return;
	}
	if (!QI (G->cu_initCleanup))
	{
		if ((E (cu_client)->fog_density == cu_density) && qveq (E (cu_client)->fog_color, cu_color) &&
		    (E (cu_client)->cu_fog_sky == cu_sky))
		{
			return;
		}
		// don't interfere with no-tint void fog
	}
	int t0 = QI (G->cu_noTint != 0.0f);
	if (t0)
	{
		t0 = QI ((float)((int)E (cu_client)->cu_customflags & (int)qk::cu_CFL_PLUNGE));
	}
	if (G->cu_noTint && QF (t0))
	{
		cu_client.set (&qfields::cu_fog_density2, cu_density);
		cu_client.set (&qfields::cu_fog_color2, cu_color);
		if (cu_sky != 0.0f)
		{
			cu_client.set (&qfields::cu_fog_sky2, cu_sky);
		}
		QCPP_DONE ();
		return;
	}
	if (cu_density != -1.0f)
	{
		// QVR: the one fog path (svc_fog, vr_fog.qc), as MG's and AD's
		qc::VR_Fog_Set (cu_client, cu_density, cu_color * (G->cu_icantsee + 1.0f), 0.0f);
	}
	if (cu_sky != -1.0f)
	{
		float cu_skyz = qc::cu_zeroconvert (cu_sky);
		qc::stuffcmd (cu_client, qstr::r_skyfog);
		qc::cu_stuffcmd_float (cu_client, cu_skyz);
		qc::stuffcmd (cu_client, qstr::nl);
	}
	qc::cu_fog_save (cu_client, cu_density, cu_color, cu_sky);
	QCPP_DONE ();
	return;
}

// copper/cu_fog.qc:193
void cu_fog_blendTouch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fog_blendTouch);
	float cu_ldensity, cu_lsky;
	glm::vec3 cu_lcolor;
	if (!QI (qc::cu_CheckValidTouch ()))
	{
		return;
	}
	// because fog is rad?
	if (G->time != self->cu_rad_time)
	{
		if (G->time < self->cu_attack_finished)
		{
			return;
		}
		// cu_force = (time - self.cu_invisible_time >= cu_FOG_INTERVAL * 10);
	}
	float cu_force = (G->time - self->cu_invisible_time) >= 0.5f;
	// cu_ovel = (other.groundentity.velocity + other.velocity) * cu_FOG_INTERVAL;
	glm::vec3 cu_ovel = (E (E (G->other)->groundentity)->velocity + E (G->other)->velocity) * 0.0500000007f;
	float cu_leaving = ((E (G->other)->absmax.x + cu_ovel.x) < self->absmin.x) ||
	                   ((E (G->other)->absmax.y + cu_ovel.y) < self->absmin.y) ||
	                   ((E (G->other)->absmax.z + cu_ovel.z) < self->absmin.z) ||
	                   ((E (G->other)->absmin.x + cu_ovel.x) > self->absmax.x) ||
	                   ((E (G->other)->absmin.y + cu_ovel.y) > self->absmax.y) ||
	                   ((E (G->other)->absmin.z + cu_ovel.z) > self->absmax.z);
	if (cu_leaving != 0.0f)
	{
		cu_leaving = qdot (cu_ovel, self->movedir);
		if (cu_leaving > 0.0f)
		{
			cu_ldensity = self->cu_fog_density2;
			cu_lcolor = self->cu_fog_color2;
			cu_lsky = self->cu_fog_sky2;
		}
		else
		{
			cu_ldensity = self->fog_density;
			cu_lcolor = self->fog_color;
			cu_lsky = self->cu_fog_sky;
		}
		cu_force = 1.0f;
	}
	else
	{
		glm::vec3 cu_mid = (self->mins + self->maxs) * 0.5f;
		glm::vec3 cu_dorg = (E (G->other)->origin + E (G->other)->view_ofs) - cu_mid;
		float cu_f = qdot (cu_dorg, self->movedir);
		cu_f = (cu_f / self->distance) + 0.5f;
		cu_ldensity = qc::cu_fog_lerpf (self->fog_density, self->cu_fog_density2, cu_f);
		cu_lcolor = qc::cu_lerpVector (self->fog_color, self->cu_fog_color2, cu_f);
		cu_lsky = qc::cu_fog_lerpf (self->cu_fog_sky, self->cu_fog_sky2, cu_f);
	}
	if (!(cu_force != 0.0f))
	{
		F (OFS_RETURN) = qc::cu_fog_sigdif (G->other, cu_ldensity, cu_lcolor, cu_lsky);
	}
	if (cu_force || F (OFS_RETURN))
	{
		self.set (&qfields::cu_invisible_time, G->time);
		qc::cu_fog_set (G->other, cu_ldensity, cu_lcolor, cu_lsky);
	}
	self.set (&qfields::cu_rad_time, G->time);
	// self.cu_attack_finished = time + cu_FOG_INTERVAL / 2;
	self.set (&qfields::cu_attack_finished, G->time + 0.0250000004f);
}

/*cu:QUAKED trigger_fogblend (.5 .5 .2) ?
Acts as a smoothly blending portal between two zones of different fog. Sets the fog for any client passing through it, blending their global fog settings between "fog_color"/"fog_density" and "fog_color2"/"fog_density2" proportional to their position within the trigger.
"fog_sky"/"fog_sky2" will affect r_skyfog at the same time if both are non-zero. Use -1 if you really want 0.

The axis of motion on which the blend happens is defined by "angle", pointing to whatever zone has color2 and density2.  Trigger therefore has two 'sides' - the side that "angle" points to, and the opposite side.  

"distance" - override the length of the blend period in world units - defaults to bounds size 
	on 'angle' otherwise. this is only useful for diagonal triggers.

CAVEATS:
- will 'stuffcmd' up to 20 times per frame so try not to make these huge, but as an optimization, Copper will avoid sending the stuffcmd if it determines that the fog difference frame over frame is not visually significant.
- a bug in most quake engine ports will reset the eye position smoothing that happens when climbing stairs or riding a plat on every frame that a 'stuffcmd' is sent, so fog transitions during upwards motion will cause noticeable stuttering.
*/
// copper/cu_fog.qc:291
void cu_trigger_fogblend (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_trigger_fogblend);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	// InitTrigger assumes angle 0 means no angle
	if (qveq (self->angles, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		self.set (&qfields::angles, glm::vec3 (0.0f, 360.0f, 0.0f));
	}
	qc::cu_InitTrigger (self);
	self.set (&qfields::touch, game::Fn (fnum::cu_fog_blendTouch));
	float t90 = qc::cu_BoundsAngleSize (self->movedir, self->size);
	self.set (&qfields::distance, qc::cu_zeroconvertdefault (self->distance, t90));
	qc::cu_fog_fixKeys (self);
}

// copper/cu_fog.qc:311
void cu_target_fogblend_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_fogblend_use);
	self.set (&qfields::enemy, qc::cu_SUB_PlayerizeActivator ());
	if (!QI ((float)((int)self->spawnflags & (int)1.0f)))
	{
		self.set (&qfields::state, 1.0f - self->state);
	}
	if (self->state != 0.0f)
	{
		self.set (&qfields::cu_pain_finished, (G->time + self->delay) + self->speed);
	}
	else
	{
		self.set (&qfields::cu_pain_finished, (G->time + self->delay) + self->speed2);
	}
	if (self->delay > 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::cu_fog_blendTimeThink));
		self.set (&qfields::nextthink, G->time + self->delay);
		return;
	}
	qc::cu_fog_blendTimeThink (self);
}

// copper/cu_fog.qc:337
void cu_fog_blendTimeThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_fog_blendTimeThink);
	float cu_force = F (77437); // (read before written on a path: the VM's slot)
	float cu_f, cu_ldensity, cu_lsky;
	int cu_pl = I (77441); // (read before written on a path: the VM's slot)
	glm::vec3 cu_lcolor;
	if (G->time >= self->cu_pain_finished)
	{
		cu_f = 1.0f;
		self.set (&qfields::use, game::Fn (fnum::cu_target_fogblend_use));
	}
	else
	{
		self.set (&qfields::use, game::Fn (fnum::cu_SUB_Null));
		// self.nextthink = time + cu_FOG_INTERVAL;//self.delay;//wtf
		self.set (&qfields::nextthink, G->time + 0.0500000007f);
		if (self->state && self->speed)
		{
			cu_f = 1.0f - ((self->cu_pain_finished - G->time) / self->speed);
		}
		else if ((!self->state) && self->speed2)
		{
			cu_f = 1.0f - ((self->cu_pain_finished - G->time) / self->speed2);
		}
		else
		{
			cu_f = 1.0f;
		}
	}
	if (self->state == 0.0f)
	{
		cu_f = 1.0f - cu_f;
	}
	if (cu_f == 1.0f)
	{
		cu_ldensity = self->cu_fog_density2;
		cu_lcolor = self->cu_fog_color2;
		cu_lsky = self->cu_fog_sky2;
		cu_force = 1.0f;
	}
	else if (cu_f == 0.0f)
	{
		cu_ldensity = self->fog_density;
		cu_lcolor = self->fog_color;
		cu_lsky = self->cu_fog_sky;
		cu_force = 1.0f;
	}
	else
	{
		cu_ldensity = qc::cu_fog_lerpHermite (self->fog_density, self->cu_fog_density2, cu_f);
		cu_lcolor = qc::cu_lerpVectorHermite (self->fog_color, self->cu_fog_color2, cu_f);
		cu_lsky = qc::cu_fog_lerpHermite (self->cu_fog_sky, self->cu_fog_sky2, cu_f);
	}
	if (!(cu_force != 0.0f))
	{
		F (OFS_RETURN) = qc::cu_fog_sigdif (Ent (cu_pl), cu_ldensity, cu_lcolor, cu_lsky);
	}
	if (cu_force || F (OFS_RETURN))
	{
		if ((float)((int)self->spawnflags & (int)4.0f) != 0.0f)
		{
			cu_pl = bi::nextent (G->world).ofs ();
			while (frame.turn ())
			{
				if (!((float)((int)E (cu_pl)->flags & (int)qk::FL_CLIENT) != 0.0f))
				{
					return;
				}
				qc::cu_fog_set (Ent (cu_pl), cu_ldensity, cu_lcolor, cu_lsky);
				cu_pl = bi::nextent (Ent (cu_pl)).ofs ();
			}
		}
		qc::cu_fog_set (self->enemy, cu_ldensity, cu_lcolor, cu_lsky);
	}
}

/*cu:QUAKED target_fogblend (.5 .5 .2) (-8 -8 -8) (8 8 8) ONE_WAY REVERSE GLOBAL
Blends the fog for a client.  activator's fog will be blended from "fog_color" and "fog_density"
to "fog_color2" and "fog_density2".  Triggering again will blend it back, unless ONE_WAY is set.
"fog_sky"/"fog_sky2" will affect r_skyfog at the same time if both are non-zero. Use -1 if you really want 0.
Set REVERSE if you're tired of swapping the values by hand.
Set GLOBAL to affect all clients in multiplayer, not just the activator.

"delay" - pause before beginning to blend
"speed" - time to spend blending, -1 for an instant change to fog2.
"speed2" - time to spend blending back, if different than "speed". -1 for instant.

CAVEATS:
- will 'stuffcmd' up to 20 times per frame so try not to make this take too long, but as an optimization, Copper will avoid sending the stuffcmd if it determines that the fog difference frame over frame is not visually significant.
- a bug in most quake engine ports will reset the eye position smoothing that happens when climbing stairs or riding a plat on every frame that a 'stuffcmd' is sent, so fog transitions during upwards motion will cause noticeable stuttering.
*/
// copper/cu_fog.qc:435
void cu_target_fogblend (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_fogblend);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::use, game::Fn (fnum::cu_target_fogblend_use));
	self.set (&qfields::think, game::Fn (fnum::cu_fog_blendTimeThink));
	qc::cu_fog_fixKeys (self);
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		self.set (&qfields::state, 1.0f);
	}
	else
	{
		self.set (&qfields::state, 0.0f);
	}
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		self.set (&qfields::state, 1.0f - self->state);
	}
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 1.0f);
	}
	if (self->speed == -1.0f)
	{
		self.set (&qfields::speed, 0.0f);
	}
	if (!QI (self->speed2))
	{
		self.set (&qfields::speed2, self->speed);
	}
	if (self->speed2 == -1.0f)
	{
		self.set (&qfields::speed2, 0.0f);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_fog_set ()
{
	float* const qg = qcvm->globals;
	qc::cu_fog_set (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
}
} // namespace qct
