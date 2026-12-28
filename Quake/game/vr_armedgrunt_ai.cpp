// vr_armedgrunt_ai.cpp -- the game code of QuakeC's vr_armedgrunt_ai.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/base.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/vr_armedgrunt_ai.h"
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
constexpr int VR_AGAI_Skill = 19881;
constexpr int VR_AGAI_Aggression = 19882;
constexpr int VR_AGAI_Accuracy = 19883;
constexpr int VR_AGAI_Reaction = 19884;
constexpr int VR_AGAI_Retreat = 19885;
constexpr int VR_AGAI_FireRate = 19886;
constexpr int VR_AG_Speed = 19887;
constexpr int VR_AG_StepDir = 19888;
constexpr int VR_AG_Walk = 19889;
constexpr int VR_AGAI_Press = 19890;
constexpr int VR_AGAI_AttackFinished = 19891;
constexpr int VR_AGAI_SpreadExtra = 19892;
constexpr int VR_AGAI_React = 19893;
constexpr int VR_AGAI_LaserError = 19894;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_armedgrunt_ai.qc:33
float VR_AGAI_Skill (float easy, float hard, float nightmare)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAI_Skill);
	float m, ternary, ternary_77504, ternary_77505;
	// float m = skill < 1 ? easy : skill < 2 ? 1 : skill < 3 ? hard : nightmare;
	if (G->skill < 1.0f)
	{
		ternary = easy;
	}
	else
	{
		if (G->skill < 2.0f)
		{
			ternary_77504 = 1.0f;
		}
		else
		{
			if (G->skill < 3.0f)
			{
				ternary_77505 = hard;
			}
			else
			{
				ternary_77505 = nightmare;
			}
			ternary_77504 = ternary_77505;
		}
		ternary = ternary_77504;
	}
	m = ternary;
	// return max(0, 1 + cvar_hget(cvarh_vr_agrunt_ai_skill) * (m - 1));
	return qbi::max_ (0.0f, 1.0f + (qbi::cvar_hget (G->cvarh_vr_agrunt_ai_skill) * (m - 1.0f)));
}

// vr_armedgrunt_ai.qc:39
float VR_AGAI_Aggression (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAI_Aggression);
	float t0;
	// float() VR_AGAI_Aggression = { return max(0, cvar_hget(cvarh_vr_agrunt_ai_aggression)) * VR_AGAI_Skill(0.85, 1.2, 1.4) * VR_Attr_Mult(self, VR_ATTR_ST_AGGRESSIO
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_ai_aggression));
	t0 = t0 * qc::VR_AGAI_Skill (0.850000024f, 1.20000005f, 1.39999998f);
	t0 = t0 * qc::VR_Attr_Mult (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	return t0;
}

// vr_armedgrunt_ai.qc:41
float VR_AGAI_Accuracy (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAI_Accuracy);
	float t0;
	// float() VR_AGAI_Accuracy = { return max(0.05, max(0, cvar_hget(cvarh_vr_agrunt_ai_accuracy)) * VR_AGAI_Skill(0.8, 1.25, 1.5) * VR_Attr_Mult(self, VR_ATTR_ST_ACC
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_ai_accuracy));
	t0 = t0 * qc::VR_AGAI_Skill (0.800000012f, 1.25f, 1.5f);
	t0 = t0 * qc::VR_Attr_Mult (self, 2.0f);
	t0 = qbi::max_ (0.0500000007f, t0);
	t0 = t0 / qc::VR_AG_DazzleAim (self);
	return t0;
}

// vr_armedgrunt_ai.qc:42
float VR_AGAI_Reaction (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAI_Reaction);
	float t0;
	// float() VR_AGAI_Reaction = { return max(0, cvar_hget(cvarh_vr_agrunt_ai_reaction)) * VR_AGAI_Skill(1.3, 0.7, 0) * VR_Attr_Mult(self, VR_ATTR_ST_REACTION); };
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_ai_reaction));
	t0 = t0 * qc::VR_AGAI_Skill (1.29999995f, 0.699999988f, 0.0f);
	t0 = t0 * qc::VR_Attr_Mult (self, qk::VR_ATTR_ST_REACTION);
	return t0;
}

// vr_armedgrunt_ai.qc:43
float VR_AGAI_Retreat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAI_Retreat);
	float t0;
	// float() VR_AGAI_Retreat = { return max(0, cvar_hget(cvarh_vr_agrunt_ai_retreat)) * VR_AGAI_Skill(0.85, 1.15, 1.3); };
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_ai_retreat));
	t0 = t0 * qc::VR_AGAI_Skill (0.850000024f, 1.14999998f, 1.29999995f);
	return t0;
}

// vr_armedgrunt_ai.qc:44
float VR_AGAI_FireRate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAI_FireRate);
	float t0;
	// float() VR_AGAI_FireRate = { return max(0.05, max(0, cvar_hget(cvarh_vr_agrunt_ai_firerate)) * VR_AGAI_Skill(0.9, 1.15, 1.15) * VR_Attr_Mult(self, VR_ATTR_ST_FI
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_ai_firerate));
	t0 = t0 * qc::VR_AGAI_Skill (0.899999976f, 1.14999998f, 1.14999998f);
	t0 = t0 * qc::VR_Attr_Mult (self, 0.0f);
	return qbi::max_ (0.0500000007f, t0);
}

// vr_armedgrunt_ai.qc:49
float VR_AG_Speed (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Speed);
	float t0;
	// float() VR_AG_Speed = { return max(0, cvar_hget(cvarh_vr_agrunt_speed)) * VR_Attr_Mult(self, VR_ATTR_ST_SPEED); }; // (an elite's 1.25x: vr_elite_speed)
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_speed));
	t0 = t0 * qc::VR_Attr_Mult (self, qk::VR_ATTR_ST_SPEED);
	return t0;
}

// vr_armedgrunt_ai.qc:51
float VR_AG_StepDir (Ent self, float yaw)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_StepDir);
	float a, f, s, t0;
	// if(cvar_hget(cvarh_vr_agrunt_speed_back) == 1 && cvar_hget(cvarh_vr_agrunt_speed_strafe) == 1)
	if (qbi::cvar_hget (G->cvarh_vr_agrunt_speed_back) == 1.0f && qbi::cvar_hget (G->cvarh_vr_agrunt_speed_strafe) == 1.0f)
	{
		// return 1; // (exactly: its steps as before)
		return 1.0f;
	}
	// float a = (yaw - self.angles_y) * 0.017453292;
	a = (yaw - self->angles.y) * 0.0174532924f;
	// float f = cos(a);
	f = qbi::cos (a);
	// float s = sin(a) * max(0, cvar_hget(cvarh_vr_agrunt_speed_strafe));
	t0 = qbi::sin (a);
	s = t0 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_speed_strafe));
	// if(f < 0)
	if (f < 0.0f)
	{
		// f = f * max(0, cvar_hget(cvarh_vr_agrunt_speed_back));
		f = f * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_speed_back));
	}
	// return sqrt(f * f + s * s);
	return qbi::sqrt ((f * f) + (s * s));
}

// vr_armedgrunt_ai.qc:68
float VR_AG_Walk (Ent self, float yaw, float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Walk);
	float t0;
	// float(float yaw, float d) VR_AG_Walk = { return walkmove(yaw, d * VR_AG_Speed() * VR_AG_StepDir(yaw)); };
	t0 = d * qc::VR_AG_Speed (self);
	t0 = t0 * qc::VR_AG_StepDir (self, yaw);
	return bi::walkmove (yaw, t0);
}

// vr_armedgrunt_ai.qc:71
float VR_AGAI_Press (Ent self)
{
	const FnFrame frame (fnum::VR_AGAI_Press);
	float t0;
	// float() VR_AGAI_Press = { return 2 / (1 + VR_AGAI_Aggression()); };
	t0 = 1.0f + qc::VR_AGAI_Aggression (self);
	return 2.0f / t0;
}

// vr_armedgrunt_ai.qc:74
void VR_AGAI_AttackFinished (Ent self, float normal)
{
	const FnFrame frame (fnum::VR_AGAI_AttackFinished);
	// void(float normal) VR_AGAI_AttackFinished = { SUB_AttackFinished(normal / VR_AGAI_FireRate()); };
	qc::SUB_AttackFinished (self, normal / qc::VR_AGAI_FireRate (self));
}

// vr_armedgrunt_ai.qc:78
float VR_AGAI_SpreadExtra (Ent self, float extra)
{
	const FnFrame frame (fnum::VR_AGAI_SpreadExtra);
	float acc, ternary;
	// float acc = VR_AGAI_Accuracy();
	acc = qc::VR_AGAI_Accuracy (self);
	// return acc == 1 ? extra : (1 + extra) / acc - 1;
	if (acc == 1.0f)
	{
		ternary = extra;
		return ternary;
	}
	ternary = ((1.0f + extra) / acc) - 1.0f;
	return ternary;
}

// vr_armedgrunt_ai.qc:86
void VR_AGAI_React (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAI_React);
	float r;
	// float r = VR_AGAI_Reaction();
	r = qc::VR_AGAI_Reaction (self);
	// if(skill != 3)
	if (G->skill != 3.0f)
	{
		// self.attack_finished = time + r;
		self.set (&qfields::attack_finished, G->time + r);
		// else if(r > 0)
	}
	else if (r > 0.0f)
	{
		// self.attack_finished = max(self.attack_finished, time + r);
		self.set (&qfields::attack_finished, qbi::max_ (self->attack_finished, G->time + r));
	}
	// vr_agai_reacts = vr_agai_reacts + 1;
	G->vr_agai_reacts = G->vr_agai_reacts + 1.0f;
	// };
}

// vr_armedgrunt_ai.qc:101
glm::vec3 VR_AGAI_LaserError (Ent self, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGAI_LaserError);
	float acc, err, t0, t3;
	glm::vec3 a;
	// float acc = VR_AGAI_Accuracy();
	acc = qc::VR_AGAI_Accuracy (self);
	// float err = cvar_hget(cvarh_vr_agrunt_aim_error) * (1 / acc - 1);
	err = qbi::cvar_hget (G->cvarh_vr_agrunt_aim_error) * ((1.0f / acc) - 1.0f);
	// if(err <= 0)
	if (err <= 0.0f)
	{
		// return dir;
		return dir;
	}
	// vector a = vectoangles(dir);
	a = bi::vectoangles (dir);
	// a_x = -a_x + crandom() * err;
	t0 = 0.0f - a.x;
	t3 = qc::crandom () * err;
	a.x = t0 + t3;
	// a_y = a_y + crandom() * err;
	t0 = qc::crandom () * err;
	a.y = a.y + t0;
	// makevectors(a);
	bi::makevectors (a);
	// return v_forward * vlen(dir);
	return G->v_forward * qbi::vlen (dir);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGAI_Skill ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGAI_Skill (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_AGAI_Aggression ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGAI_Aggression (game::self ());
}
void VR_AGAI_Accuracy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGAI_Accuracy (game::self ());
}
void VR_AGAI_Reaction ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGAI_Reaction (game::self ());
}
void VR_AGAI_Retreat ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGAI_Retreat ();
}
void VR_AGAI_FireRate ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGAI_FireRate (game::self ());
}
void VR_AG_Speed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Speed (game::self ());
}
void VR_AG_StepDir ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_StepDir (game::self (), F (OFS_PARM0));
}
void VR_AG_Walk ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Walk (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void VR_AGAI_Press ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGAI_Press (game::self ());
}
void VR_AGAI_AttackFinished ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGAI_AttackFinished (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGAI_SpreadExtra ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGAI_SpreadExtra (game::self (), F (OFS_PARM0));
}
void VR_AGAI_React ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGAI_React (game::self ());
	QCPP_DONEG ();
}
void VR_AGAI_LaserError ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGAI_LaserError (game::self (), QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
} // namespace qct
