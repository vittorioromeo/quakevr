// cu_fog.cpp -- the game code of QuakeC's copper/cu_fog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int fog_density = 1964;
constexpr int cu_fog_density2 = 4320;
constexpr int fog_color = 1965;
constexpr int cu_fog_color2 = 4317;
constexpr int cu_fog_sky = 4321;
constexpr int cu_fog_sky2 = 4322;
constexpr int cu_invisible_time = 4298;
constexpr int cu_rad_time = 4304;
constexpr int cu_attack_finished = 4290;
constexpr int angles = 19;
constexpr int touch = 42;
constexpr int distance = 539;
constexpr int enemy = 75;
constexpr int state = 529;
constexpr int cu_pain_finished = 4291;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int use = 43;
constexpr int speed = 470;
constexpr int speed2 = 1983;
} // namespace fld
namespace qb
{
constexpr int dprint = 22;
constexpr int nextent = 41;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_fog.qc:48
void cu_fog_fixKeys ()
{
	QCPP_ENTERF(22685, 3);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.fog_color == cu_VEC_ORIGIN)
	if (qveq(E(G->self)->fog_color, G->VEC_ORIGIN_))
	{
		// self.fog_density = cu_zeroconvertdefault(self.fog_density, -1);
		F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->fog_density, -1.0f);
		QSETF(G->self, fld::fog_density, 811466, F(OFS_RETURN));
		// else
		// if (self.fog_density <= 0)
	}
	else if (E(G->self)->fog_density <= 0.0f)
	{
		// self.fog_density = 0;
		QSETF(G->self, fld::fog_density, 811472, 0.0f);
	}
	// if (self.cu_fog_color2 == cu_VEC_ORIGIN)
	if (qveq(E(G->self)->cu_fog_color2, G->VEC_ORIGIN_))
	{
		// self.cu_fog_density2 = cu_zeroconvertdefault(self.cu_fog_density2, -1);
		F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->cu_fog_density2, -1.0f);
		QSETF(G->self, fld::cu_fog_density2, 811480, F(OFS_RETURN));
		// else
		// if (self.cu_fog_density2 <= 0)
	}
	else if (E(G->self)->cu_fog_density2 <= 0.0f)
	{
		// self.cu_fog_density2 = 0;
		QSETF(G->self, fld::cu_fog_density2, 811486, 0.0f);
	}
	// if (self.fog_color_x > 1 || self.fog_color_y > 1 || self.fog_color_z > 1)
	t0 = E(G->self)->fog_color.x > 1.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->fog_color.y > 1.0f;
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(G->self)->fog_color.z > 1.0f;
	}
	if (t0 || t1)
	{
		// self.fog_color /= 255;
		QSETV3(G->self, fld::fog_color, 811501, E(G->self)->fog_color * 0.00392156886f);
	}
	// if (self.cu_fog_color2_x > 1 || self.cu_fog_color2_y > 1 || self.cu_fog_color2_z > 1)
	t0 = E(G->self)->cu_fog_color2.x > 1.0f;
	if (!QI(t0))
	{
		t1 = E(G->self)->cu_fog_color2.y > 1.0f;
	}
	if ((t0 || t1) || E(G->self)->cu_fog_color2.z > 1.0f)
	{
		// self.cu_fog_color2 /= 255;
		QSETV3(G->self, fld::cu_fog_color2, 811516, E(G->self)->cu_fog_color2 * 0.00392156886f);
	}
	// self.cu_fog_sky = cu_zeroconvertdefault(self.cu_fog_sky, -1);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->cu_fog_sky, -1.0f);
	QSETF(G->self, fld::cu_fog_sky, 811521, F(OFS_RETURN));
	// self.cu_fog_sky2 = cu_zeroconvertdefault(self.cu_fog_sky2, -1);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->cu_fog_sky2, -1.0f);
	QSETF(G->self, fld::cu_fog_sky2, 811526, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fog.qc:77
float cu_fog_sigdif (int cu_e, float cu_dens, glm::vec3 cu_col, float cu_sky)
{
	QCPP_ENTERF(22686, 5);
	float cu_sig, t0;
	// if ((cu_e.fog_density + cu_dens) * 0.5 < 0.1) cu_sig = 0.0025;
	if (((E(cu_e)->fog_density + cu_dens) * 0.5f) < 0.100000001f)
	{
		cu_sig = 0.00249999994f;
		// else cu_sig = 0.005;
	}
	else
	{
		cu_sig = 0.00499999989f;
		// if (fabs(cu_e.fog_density - cu_dens) > cu_sig) return cu_TRUE;
	}
	t0 = qbi::fabs(E(cu_e)->fog_density - cu_dens) > cu_sig;
	if (QI(t0))
	{
		return QRET(G->TRUE_);
	}
	// if ((cu_e.cu_fog_sky + cu_sky) * 0.5 < 0.1) cu_sig = 0.005;
	if (((E(cu_e)->cu_fog_sky + cu_sky) * 0.5f) < 0.100000001f)
	{
		cu_sig = 0.00499999989f;
		// else cu_sig = 0.01;
	}
	else
	{
		cu_sig = 0.00999999978f;
		// if (fabs(cu_e.cu_fog_sky - cu_sky) > cu_sig) return cu_TRUE;
	}
	t0 = qbi::fabs(E(cu_e)->cu_fog_sky - cu_sky) > cu_sig;
	if (QI(t0))
	{
		return QRET(G->TRUE_);
	}
	// if ((cu_e.fog_color_x + cu_col_x) * 0.5 < 0.1) cu_sig = 0.005;
	if (((E(cu_e)->fog_color.x + cu_col.x) * 0.5f) < 0.100000001f)
	{
		cu_sig = 0.00499999989f;
		// else cu_sig = 0.01;
	}
	else
	{
		cu_sig = 0.00999999978f;
		// if (fabs(cu_e.fog_color_x - cu_col_x) > cu_sig) return cu_TRUE;
	}
	t0 = qbi::fabs(E(cu_e)->fog_color.x - cu_col.x) > cu_sig;
	if (QI(t0))
	{
		return QRET(G->TRUE_);
	}
	// if ((cu_e.fog_color_y + cu_col_y) * 0.5 < 0.1) cu_sig = 0.005;
	if (((E(cu_e)->fog_color.y + cu_col.y) * 0.5f) < 0.100000001f)
	{
		cu_sig = 0.00499999989f;
		// else cu_sig = 0.01;
	}
	else
	{
		cu_sig = 0.00999999978f;
		// if (fabs(cu_e.fog_color_y - cu_col_y) > cu_sig) return cu_TRUE;
	}
	t0 = qbi::fabs(E(cu_e)->fog_color.y - cu_col.y) > cu_sig;
	if (QI(t0))
	{
		return QRET(G->TRUE_);
	}
	// if ((cu_e.fog_color_z + cu_col_z) * 0.5 < 0.1) cu_sig = 0.005;
	if (((E(cu_e)->fog_color.z + cu_col.z) * 0.5f) < 0.100000001f)
	{
		cu_sig = 0.00499999989f;
		// else cu_sig = 0.01;
	}
	else
	{
		cu_sig = 0.00999999978f;
		// if (fabs(cu_e.fog_color_z - cu_col_z) > cu_sig) return cu_TRUE;
	}
	t0 = qbi::fabs(E(cu_e)->fog_color.z - cu_col.z) > cu_sig;
	if (QI(t0))
	{
		return QRET(G->TRUE_);
	}
	// return cu_FALSE;
	return QRET(0.0f);
}

// copper/cu_fog.qc:104
float cu_fog_lerpf (float cu_a, float cu_b, float cu_f)
{
	QCPP_ENTERF(22687, 4);
	// if (cu_a < 0 || cu_f >= 1) return cu_b;
	if ((cu_a < 0.0f) || (cu_f >= 1.0f))
	{
		return QRET(cu_b);
	}
	// if (cu_b < 0 || cu_f <= 0) return cu_a;
	if ((cu_b < 0.0f) || (cu_f <= 0.0f))
	{
		return QRET(cu_a);
	}
	// return cu_b * cu_f + cu_a * (1 - cu_f);
	return QRET((cu_b * cu_f) + (cu_a * (1.0f - cu_f)));
}

// copper/cu_fog.qc:111
float cu_fog_lerpHermite (float cu_a, float cu_b, float cu_f)
{
	QCPP_ENTERF(22688, 4);
	// if (cu_a < 0 || cu_f >= 1) return cu_b;
	if ((cu_a < 0.0f) || (cu_f >= 1.0f))
	{
		return QRET(cu_b);
	}
	// if (cu_b < 0 || cu_f <= 0) return cu_a;
	if ((cu_b < 0.0f) || (cu_f <= 0.0f))
	{
		return QRET(cu_a);
	}
	// return cu_lerpHermite(cu_a, cu_b, cu_f);
	return QRET(qc::cu_lerpHermite(cu_a, cu_b, cu_f));
}

// copper/cu_fog.qc:124
void cu_fog_save (int cu_client, float cu_density, glm::vec3 cu_color, float cu_sky)
{
	QCPP_ENTERF(22689, 3);
	// if (cu_client.classname != "player") return;
	if (QI(QCPP_SNE(E(cu_client)->classname, QSTR(53483, "player"))))
	{
		QCPP_LEAVE(); return;
	}
	// cu_client.fog_density = cu_density;
	QSETF(cu_client, fld::fog_density, 811634, cu_density);
	// cu_client.fog_color = cu_color;
	QSETV3(cu_client, fld::fog_color, 811636, cu_color);
	// cu_client.cu_fog_sky = cu_sky;
	QSETF(cu_client, fld::cu_fog_sky, 811638, cu_sky);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fog.qc:139
void cu_fog_setFromEnt (int cu_client, int cu_fogger)
{
	QCPP_ENTERF(22690, 2);
	// dprint("setting fog values\n");
	QBUILTIN(qb::dprint, QSTR(76021, "setting fog values\n"));
	// if (cu_fogger.fog_density == -1 && cu_fogger.cu_fog_sky == -1)
	if (E(cu_fogger)->fog_density == -1.0f && E(cu_fogger)->cu_fog_sky == -1.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_fog_set(cu_client, cu_fogger.fog_density, cu_fogger.fog_color, cu_fogger.cu_fog_sky);
	qc::cu_fog_set(cu_client, E(cu_fogger)->fog_density, E(cu_fogger)->fog_color, E(cu_fogger)->cu_fog_sky);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fog.qc:155
void cu_fog_set (int cu_client, float cu_density, glm::vec3 cu_color, float cu_sky)
{
	QCPP_ENTERF(22691, 3);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_skyz;
	int t0;
	// if (cu_client.classname != "player") return;
	if (QI(QCPP_SNE(E(cu_client)->classname, QSTR(53483, "player"))))
	{
		QCPP_DONE(); return;
	}
	// if (!cu_initCleanup)
	if (!QI(G->cu_initCleanup))
	{
		// if (cu_client.fog_density == cu_density && cu_client.fog_color == cu_color && cu_client.cu_fog_sky == cu_sky)
		t0 = QI(E(cu_client)->fog_density == cu_density);
		if (t0)
		{
			t1 = qveq(E(cu_client)->fog_color, cu_color);
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = E(cu_client)->cu_fog_sky == cu_sky;
		}
		if (QF(t0) && t1)
		{
			// return cu_FALSE;
			I(OFS_RETURN) = I(616); QCPP_LEAVE(); return;
		}
		// if (cu_noTint && (cu_client.cu_customflags & cu_CFL_PLUNGE)) // don't interfere with no-tint void fog
	}
	t0 = QI(G->cu_noTint != 0.0f);
	if (t0)
	{
		t0 = QI((float)((int)E(cu_client)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	}
	if (G->cu_noTint && QF(t0))
	{
		// cu_client.cu_fog_density2 = cu_density;
		QSETF(cu_client, fld::cu_fog_density2, 811680, cu_density);
		// cu_client.cu_fog_color2 = cu_color;
		QSETV3(cu_client, fld::cu_fog_color2, 811682, cu_color);
		// if (cu_sky) cu_client.cu_fog_sky2 = cu_sky;
		if (cu_sky != 0.0f)
		{
			QSETF(cu_client, fld::cu_fog_sky2, 811686, cu_sky);
		}
		// return;
		QCPP_DONE(); return;
	}
	// if (cu_density != -1)
	if (cu_density != -1.0f)
	{
		// VR_Fog_Set(cu_client, cu_density, cu_color * (cu_icantsee + 1)); // QVR: the one fog path (svc_fog, vr_fog.qc), as MG's and AD's
		qc::VR_Fog_Set(cu_client, cu_density, cu_color * (G->cu_icantsee + 1.0f), 0.0f);
	}
	// if (cu_sky != -1)
	if (cu_sky != -1.0f)
	{
		// float cu_skyz = cu_zeroconvert(cu_sky);
		cu_skyz = qc::cu_zeroconvert(cu_sky);
		// stuffcmd(cu_client, "r_skyfog ");
		qc::stuffcmd(cu_client, QSTR(76022, "r_skyfog "));
		// cu_stuffcmd_float(cu_client, cu_skyz);
		qc::cu_stuffcmd_float(cu_client, cu_skyz);
		// stuffcmd(cu_client, "\n");
		qc::stuffcmd(cu_client, QSTR(53510, "\n"));
	}
	// cu_fog_save(cu_client, cu_density, cu_color, cu_sky);
	qc::cu_fog_save(cu_client, cu_density, cu_color, cu_sky);
	// }
	QCPP_DONE(); return;
}

// copper/cu_fog.qc:193
void cu_fog_blendTouch ()
{
	QCPP_ENTERF(22692, 1);
	float cu_f, cu_ldensity, cu_lsky, cu_leaving, cu_force, t3, t4;
	glm::vec3 cu_dorg, cu_mid, cu_ovel, cu_lcolor;
	// if (!cu_CheckValidTouch()) return;
	t3 = qc::cu_CheckValidTouch();
	if (!QI(t3))
	{
		QCPP_LEAVE(); return;
	}
	// if (time != self.cu_rad_time) // because fog is rad?
	if (G->time != E(G->self)->cu_rad_time)
	{
		// if (time < self.cu_attack_finished)
		if (G->time < E(G->self)->cu_attack_finished)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// cu_force = (time - self.cu_invisible_time >= cu_FOG_INTERVAL * 10);
	}
	cu_force = (G->time - E(G->self)->cu_invisible_time) >= 0.5f;
	// cu_ovel = (other.groundentity.velocity + other.velocity) * cu_FOG_INTERVAL;
	cu_ovel = (E(E(G->other)->groundentity)->velocity + E(G->other)->velocity) * G->VR_MELEE_FREE_GRIP_;
	// cu_leaving = ( (other.absmax_x + cu_ovel_x < self.absmin_x) ||
	t4 = E(G->self)->absmin.x;
	t3 = (E(G->other)->absmax.x + cu_ovel.x) < t4;
	if (!QI(t3))
	{
		// (other.absmax_y + cu_ovel_y < self.absmin_y) ||
		t4 = (E(G->other)->absmax.y + cu_ovel.y) < E(G->self)->absmin.y;
	}
	t3 = t3 || t4;
	if (!QI(t3))
	{
		// (other.absmax_z + cu_ovel_z < self.absmin_z) ||
		t4 = (E(G->other)->absmax.z + cu_ovel.z) < E(G->self)->absmin.z;
	}
	t3 = t3 || t4;
	if (!QI(t3))
	{
		// (other.absmin_x + cu_ovel_x > self.absmax_x) ||
		t4 = (E(G->other)->absmin.x + cu_ovel.x) > E(G->self)->absmax.x;
	}
	t3 = t3 || t4;
	if (!QI(t3))
	{
		// (other.absmin_y + cu_ovel_y > self.absmax_y) ||
		t4 = (E(G->other)->absmin.y + cu_ovel.y) > E(G->self)->absmax.y;
	}
	t3 = t3 || t4;
	if (!QI(t3))
	{
		// (other.absmin_z + cu_ovel_z > self.absmax_z) );
		t4 = (E(G->other)->absmin.z + cu_ovel.z) > E(G->self)->absmax.z;
	}
	cu_leaving = t3 || t4;
	// if (cu_leaving)
	if (cu_leaving != 0.0f)
	{
		// cu_leaving = cu_ovel * self.movedir;
		cu_leaving = qdot(cu_ovel, E(G->self)->movedir);
		// if (cu_leaving > 0)
		if (cu_leaving > 0.0f)
		{
			// cu_ldensity = self.cu_fog_density2;
			cu_ldensity = E(G->self)->cu_fog_density2;
			// cu_lcolor = self.cu_fog_color2;
			cu_lcolor = E(G->self)->cu_fog_color2;
			// cu_lsky = self.cu_fog_sky2;
			cu_lsky = E(G->self)->cu_fog_sky2;
			// else
			// cu_ldensity = self.fog_density;
		}
		else
		{
			cu_ldensity = E(G->self)->fog_density;
			// cu_lcolor = self.fog_color;
			cu_lcolor = E(G->self)->fog_color;
			// cu_lsky = self.cu_fog_sky;
			cu_lsky = E(G->self)->cu_fog_sky;
			// cu_force = cu_TRUE;
		}
		cu_force = G->TRUE_;
		// else
		// cu_mid = (self.mins + self.maxs) * 0.5;
	}
	else
	{
		cu_mid = (E(G->self)->mins + E(G->self)->maxs) * 0.5f;
		// cu_dorg = other.origin + other.view_ofs - cu_mid;
		cu_dorg = (E(G->other)->origin + E(G->other)->view_ofs) - cu_mid;
		// cu_f = cu_dorg * self.movedir;
		cu_f = qdot(cu_dorg, E(G->self)->movedir);
		// cu_f = (cu_f / self.distance) + 0.5;
		cu_f = (cu_f / E(G->self)->distance) + 0.5f;
		// cu_ldensity = cu_fog_lerpf(self.fog_density, self.cu_fog_density2, cu_f);
		cu_ldensity = qc::cu_fog_lerpf(E(G->self)->fog_density, E(G->self)->cu_fog_density2, cu_f);
		// cu_lcolor = cu_lerpVector(self.fog_color, self.cu_fog_color2, cu_f);
		cu_lcolor = qc::cu_lerpVector(E(G->self)->fog_color, E(G->self)->cu_fog_color2, cu_f);
		// cu_lsky = cu_fog_lerpf(self.cu_fog_sky, self.cu_fog_sky2, cu_f);
		cu_lsky = qc::cu_fog_lerpf(E(G->self)->cu_fog_sky, E(G->self)->cu_fog_sky2, cu_f);
		// if (cu_force || cu_fog_sigdif(other,cu_ldensity,cu_lcolor,cu_lsky))
	}
	if (!(cu_force != 0.0f))
	{
		F(OFS_RETURN) = qc::cu_fog_sigdif(G->other, cu_ldensity, cu_lcolor, cu_lsky);
	}
	if (cu_force || F(OFS_RETURN))
	{
		// self.cu_invisible_time = time;
		QSETF(G->self, fld::cu_invisible_time, 811823, G->time);
		// cu_fog_set(other, cu_ldensity, cu_lcolor, cu_lsky);
		qc::cu_fog_set(G->other, cu_ldensity, cu_lcolor, cu_lsky);
	}
	// self.cu_rad_time = time;
	QSETF(G->self, fld::cu_rad_time, 811830, G->time);
	// self.cu_attack_finished = time + cu_FOG_INTERVAL / 2;
	QSETF(G->self, fld::cu_attack_finished, 811833, G->time + 0.0250000004f);
	// }
	QCPP_LEAVE(); return;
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
void cu_trigger_fogblend ()
{
	QCPP_ENTERF(22693, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.angles == '0 0 0')  // InitTrigger assumes angle 0 means no angle
	if (qveq(E(G->self)->angles, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// self.angles = '0 360 0';
		QSETV3(G->self, fld::angles, 811843, glm::vec3(0.0f, 360.0f, 0.0f));
	}
	// cu_InitTrigger ();
	qc::cu_InitTrigger();
	// self.touch = cu_fog_blendTouch;
	QSETI(G->self, fld::touch, 811846, G->cu_fog_blendTouch);
	// self.distance = cu_zeroconvertdefault(self.distance, cu_BoundsAngleSize(self.movedir, self.size));
	F(OFS_RETURN) = qc::cu_BoundsAngleSize(E(G->self)->movedir, E(G->self)->size);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->distance, F(OFS_RETURN));
	QSETF(G->self, fld::distance, 811854, F(OFS_RETURN));
	// cu_fog_fixKeys();
	qc::cu_fog_fixKeys();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fog.qc:311
void cu_target_fogblend_use ()
{
	QCPP_ENTERF(22694, 1);
	int t0;
	// self.enemy = cu_SUB_PlayerizeActivator();
	I(OFS_RETURN) = qc::cu_SUB_PlayerizeActivator();
	QSETI(G->self, fld::enemy, 811859, I(OFS_RETURN));
	// if (!(self.spawnflags & 1))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)1.0f)))
	{
		// self.state = 1 - self.state;
		QSETF(G->self, fld::state, 811866, 1.0f - E(G->self)->state);
	}
	// if (self.state)
	if (E(G->self)->state != 0.0f)
	{
		// self.cu_pain_finished = time + self.delay + self.speed;
		t0 = QI((G->time + E(G->self)->delay) + E(G->self)->speed);
		QSETF(G->self, fld::cu_pain_finished, 811875, QF(t0));
		// else
		// self.cu_pain_finished = time + self.delay + self.speed2;
	}
	else
	{
		t0 = QI((G->time + E(G->self)->delay) + E(G->self)->speed2);
		QSETF(G->self, fld::cu_pain_finished, 811882, QF(t0));
		// if (self.delay > 0)
	}
	if (E(G->self)->delay > 0.0f)
	{
		// self.think = cu_fog_blendTimeThink;
		QSETI(G->self, fld::think, 811887, G->cu_fog_blendTimeThink);
		// self.nextthink = time + self.delay;
		QSETF(G->self, fld::nextthink, 811891, G->time + E(G->self)->delay);
		// }
		QCPP_LEAVE(); return;
	}
	// cu_fog_blendTimeThink();
	qc::cu_fog_blendTimeThink();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_fog.qc:337
void cu_fog_blendTimeThink ()
{
	QCPP_ENTERF(22695, 3);
	float cu_force = F(77437); // (read before written on a path: the VM's slot)
	float cu_f, cu_ldensity, cu_lsky, t0;
	int cu_pl = I(77441); // (read before written on a path: the VM's slot)
	glm::vec3 cu_lcolor;
	// if (time >= self.cu_pain_finished)
	if (G->time >= E(G->self)->cu_pain_finished)
	{
		// cu_f = 1;
		cu_f = 1.0f;
		// self.use = cu_target_fogblend_use;
		QSETI(G->self, fld::use, 811900, G->cu_target_fogblend_use);
		// else
		// self.use = cu_SUB_Null;
	}
	else
	{
		QSETI(G->self, fld::use, 811903, G->cu_SUB_Null);
		// self.nextthink = time + cu_FOG_INTERVAL;//self.delay;//wtf
		QSETF(G->self, fld::nextthink, 811906, G->time + G->VR_MELEE_FREE_GRIP_);
		// if (self.state && self.speed)
		t0 = E(G->self)->state;
		if (t0 && E(G->self)->speed)
		{
			// cu_f = 1 - (self.cu_pain_finished - time) / self.speed;
			cu_f = 1.0f - ((E(G->self)->cu_pain_finished - G->time) / E(G->self)->speed);
			// else if (!self.state && self.speed2)
		}
		else if ((!E(G->self)->state) && E(G->self)->speed2)
		{
			// cu_f = 1 - (self.cu_pain_finished - time) / self.speed2;
			cu_f = 1.0f - ((E(G->self)->cu_pain_finished - G->time) / E(G->self)->speed2);
			// else
			// cu_f = 1;
		}
		else
		{
			cu_f = 1.0f;
			// if (self.state == 0)
		}
	}
	if (E(G->self)->state == 0.0f)
	{
		// cu_f = 1-cu_f;
		cu_f = 1.0f - cu_f;
	}
	// if (cu_f == 1)
	if (cu_f == 1.0f)
	{
		// cu_ldensity = self.cu_fog_density2;
		cu_ldensity = E(G->self)->cu_fog_density2;
		// cu_lcolor = self.cu_fog_color2;
		cu_lcolor = E(G->self)->cu_fog_color2;
		// cu_lsky = self.cu_fog_sky2;
		cu_lsky = E(G->self)->cu_fog_sky2;
		// cu_force = cu_TRUE;
		cu_force = G->TRUE_;
		// else if (cu_f == 0)
	}
	else if (cu_f == 0.0f)
	{
		// cu_ldensity = self.fog_density;
		cu_ldensity = E(G->self)->fog_density;
		// cu_lcolor = self.fog_color;
		cu_lcolor = E(G->self)->fog_color;
		// cu_lsky = self.cu_fog_sky;
		cu_lsky = E(G->self)->cu_fog_sky;
		// cu_force = cu_TRUE;
		cu_force = G->TRUE_;
		// else
		// cu_ldensity = cu_fog_lerpHermite(self.fog_density, self.cu_fog_density2, cu_f);
	}
	else
	{
		cu_ldensity = qc::cu_fog_lerpHermite(E(G->self)->fog_density, E(G->self)->cu_fog_density2, cu_f);
		// cu_lcolor = cu_lerpVectorHermite(self.fog_color, self.cu_fog_color2, cu_f);
		cu_lcolor = qc::cu_lerpVectorHermite(E(G->self)->fog_color, E(G->self)->cu_fog_color2, cu_f);
		// cu_lsky = cu_fog_lerpHermite(self.cu_fog_sky, self.cu_fog_sky2, cu_f);
		cu_lsky = qc::cu_fog_lerpHermite(E(G->self)->cu_fog_sky, E(G->self)->cu_fog_sky2, cu_f);
		// if (cu_force || cu_fog_sigdif(cu_pl, cu_ldensity, cu_lcolor, cu_lsky))
	}
	if (!(cu_force != 0.0f))
	{
		F(OFS_RETURN) = qc::cu_fog_sigdif(cu_pl, cu_ldensity, cu_lcolor, cu_lsky);
	}
	if (cu_force || F(OFS_RETURN))
	{
		// if (self.spawnflags & 4)
		if ((float)((int)E(G->self)->spawnflags & (int)4.0f) != 0.0f)
		{
			// cu_pl = nextent(world);
			cu_pl = QBUILTINI(qb::nextent, G->world);
			// while (cu_pl.flags & cu_FL_CLIENT)
			for (;;)
			{
				QCPP_LOOP(4);
				if (!((float)((int)E(cu_pl)->flags & (int)G->FL_CLIENT_) != 0.0f)) goto s811999;
				// cu_fog_set(cu_pl, cu_ldensity, cu_lcolor, cu_lsky);
				qc::cu_fog_set(cu_pl, cu_ldensity, cu_lcolor, cu_lsky);
				// cu_pl = nextent(cu_pl);
				cu_pl = QBUILTINI(qb::nextent, cu_pl);
			}
			// }
		}
		// cu_fog_set(self.enemy, cu_ldensity, cu_lcolor, cu_lsky);
		qc::cu_fog_set(QI(QF(E(G->self)->enemy)), cu_ldensity, cu_lcolor, cu_lsky);
	}
	// }
s811999:
	QCPP_LEAVE(); return;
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
void cu_target_fogblend ()
{
	QCPP_ENTERF(22696, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.use = cu_target_fogblend_use;
	QSETI(G->self, fld::use, 812004, G->cu_target_fogblend_use);
	// self.think = cu_fog_blendTimeThink;
	QSETI(G->self, fld::think, 812006, G->cu_fog_blendTimeThink);
	// cu_fog_fixKeys();
	qc::cu_fog_fixKeys();
	// if (self.spawnflags & 2)
	if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// self.state = 1;
		QSETF(G->self, fld::state, 812013, 1.0f);
		// else
		// self.state = 0;
	}
	else
	{
		QSETF(G->self, fld::state, 812016, 0.0f);
		// if (self.spawnflags & 1)
	}
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.state = 1 - self.state;
		QSETF(G->self, fld::state, 812024, 1.0f - E(G->self)->state);
	}
	// if (!self.speed) self.speed = 1;
	if (!QI(E(G->self)->speed))
	{
		QSETF(G->self, fld::speed, 812028, 1.0f);
	}
	// if (self.speed == -1) self.speed = 0;
	if (E(G->self)->speed == -1.0f)
	{
		QSETF(G->self, fld::speed, 812033, 0.0f);
	}
	// if (!self.speed2) self.speed2 = self.speed;
	if (!QI(E(G->self)->speed2))
	{
		QSETF(G->self, fld::speed2, 812038, E(G->self)->speed);
	}
	// if (self.speed2 == -1) self.speed2 = 0;
	if (E(G->self)->speed2 == -1.0f)
	{
		QSETF(G->self, fld::speed2, 812043, 0.0f);
	}
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_fog_fixKeys ()
{
	float *const qg = qcvm->globals;
	qc::cu_fog_fixKeys ();
	QCPP_DONEG();
}
void cu_fog_sigdif ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_fog_sigdif (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
}
void cu_fog_lerpf ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_fog_lerpf (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void cu_fog_lerpHermite ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_fog_lerpHermite (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void cu_fog_save ()
{
	float *const qg = qcvm->globals;
	qc::cu_fog_save (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void cu_fog_setFromEnt ()
{
	float *const qg = qcvm->globals;
	qc::cu_fog_setFromEnt (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void cu_fog_set ()
{
	float *const qg = qcvm->globals;
	qc::cu_fog_set (I(OFS_PARM0), F(OFS_PARM1), QV(OFS_PARM2), F(OFS_PARM3));
}
void cu_fog_blendTouch ()
{
	float *const qg = qcvm->globals;
	qc::cu_fog_blendTouch ();
	QCPP_DONEG();
}
void cu_trigger_fogblend ()
{
	float *const qg = qcvm->globals;
	qc::cu_trigger_fogblend ();
	QCPP_DONEG();
}
void cu_target_fogblend_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fogblend_use ();
	QCPP_DONEG();
}
void cu_fog_blendTimeThink ()
{
	float *const qg = qcvm->globals;
	qc::cu_fog_blendTimeThink ();
	QCPP_DONEG();
}
void cu_target_fogblend ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_fogblend ();
	QCPP_DONEG();
}
} // namespace qct
