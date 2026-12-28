// vr_mount.cpp -- the game code of QuakeC's vr_mount.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "gview/vr_mount.h"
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
constexpr int VR_Mount_Attach = 1652;
constexpr int VR_Mount_Detach = 1653;
constexpr int VR_Mount_Strong = 1654;
constexpr int VR_Mount_Touch = 1655;
constexpr int VR_Mount_BodyHit = 1656;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm mount_s_past_s_at_g {55265}; // "mount: %s past %s at %g u/s (%.1f kg; a throw of it from ..."
constexpr game::StrImm mount_s_s_body_past_s {55268}; // "mount: %s's body past %s at %g u/s (%.1f kg)\n"
constexpr game::StrImm mount_s_s_off_by_s {55264}; // "mount: %s (%s) off by %s (%s)\n"
constexpr game::StrImm mount_s_struck_off_by_s {55266}; // "mount: %s struck off by %s at %g u/s (%.1f kg)%s\n"
constexpr game::StrImm mount_s_struck_off_by_s_2 {55269}; // "mount: %s struck off by %s's body at %g u/s (%.1f kg)\n"
constexpr game::StrImm thrown {55267}; // ", thrown"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mount.qc:19
void VR_Mount_Attach (Ent e, game::Fn xDetach)
{
	const FnFrame frame (fnum::VR_Mount_Attach);
	// e.vr_mount = 1;
	e.set (&qfields::vr_mount, 1.0f);
	// e.vr_mount_detach = xDetach;
	e.set (&qfields::vr_mount_detach, xDetach);
	// };
}

// vr_mount.qc:28
void VR_Mount_Detach (int e, int xBy, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Mount_Detach);
	float t0;
	// if(!e.vr_mount)
	if (!QI (E (e)->vr_mount))
	{
		// return;
		return;
	}
	// e.vr_mount = 0;
	Ent (e).set (&qfields::vr_mount, 0.0f);
	// vr_mount_last_by = xBy;
	G->vr_mount_last_by = Ent (xBy);
	// if(cvar_hget(cvarh_developer)) dprint(sprintf("mount: %s (%s) off by %s (%s)\n", e.classname, vtos(e.origin), xBy.classname, vtos(xBy.origin)));
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		t0 = bi::vtos (E (e)->origin).bits ();
		bi::vtos (E (xBy)->origin);
		bi::dprint (
		    bi::sprintf (qstr::mount_s_s_off_by_s, E (e)->classname.bits (), t0, E (xBy)->classname.bits (), F (OFS_RETURN)));
	}
	// entity oself = self;
	// self = e;
	const SelfScope selfScope {Ent (e)};
	// self.vr_mount_detach(xBy, xDir);
	QCALLD (E (G->self)->vr_mount_detach, xBy, xDir);
	// self = oself;
	// };
}

// vr_mount.qc:46
float VR_Mount_Strong (float xMass, float xSpeed, float xNeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Mount_Strong);
	float t0;
	// if(xNeed <= 0)
	if (xNeed <= 0.0f)
	{
		// xNeed = throwweight(1, xMass, 1);
		xNeed = bi::throwweight (1.0f, xMass, 1.0f);
	}
	// return xMass >= cvar_hget(cvarh_vr_prop_impact_min_mass) && xSpeed >= xNeed;
	t0 = xMass >= qbi::cvar_hget (G->cvarh_vr_prop_impact_min_mass);
	return t0 && (xSpeed >= xNeed);
}

// vr_mount.qc:58
float VR_Mount_Touch (Ent m, Ent xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Mount_Touch);
	float near_, mass, thrown, t0, t1, t2;
	int ternary, ternary_77505;
	// if(!m.vr_mount || xThing == world || (xThing.flags & FL_CLIENT) || ((xThing.flags & FL_MONSTER) && xThing.health > 0))
	t1 = xThing == G->world;
	t0 = (!E (m)->vr_mount) || t1;
	if (!QI (t0))
	{
		t1 = (float)((int)E (xThing)->flags & (int)qk::FL_CLIENT);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = (float)((int)E (xThing)->flags & (int)qk::FL_MONSTER);
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = E (xThing)->health > 0.0f;
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float near = VR_Prop_Approach(xThing, m, xThing.velocity);
	near_ = qc::VR_Prop_Approach (xThing, m, E (xThing)->velocity);
	// float mass = VR_Thrown_Mass(xThing);
	mass = qc::VR_Thrown_Mass (xThing);
	// float thrown = xThing.throwhit == QVR_THROWHIT_NEVER_HIT;
	thrown = E (xThing)->throwhit == qk::QVR_THROWHIT_NEVER_HIT;
	// if(thrown ? near < VR_Thrown_HitSpeed(xThing) : !VR_Mount_Strong(mass, near, VR_Thrown_HitSpeed(xThing)))
	if (thrown != 0.0f)
	{
		ternary = QI (near_ < qc::VR_Thrown_HitSpeed (xThing));
	}
	else
	{
		F (OFS_RETURN) = qc::VR_Thrown_HitSpeed (xThing);
		ternary = QI (!qc::VR_Mount_Strong (mass, near_, F (OFS_RETURN)));
	}
	if (ternary)
	{
		// if(cvar_hget(cvarh_developer)) dprint(sprintf("mount: %s past %s at %g u/s (%.1f kg; a throw of it from %g)\n",
		t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
		if (QI (t0))
		{
			// xThing.classname, m.classname, near, mass, VR_Thrown_HitSpeed(xThing)));
			F (OFS_RETURN) = qc::VR_Thrown_HitSpeed (xThing);
			bi::dprint (bi::sprintf (qstr::mount_s_past_s_at_g,
			                         E (xThing)->classname.bits (),
			                         E (m)->classname.bits (),
			                         near_,
			                         mass,
			                         F (OFS_RETURN)));
		}
		// return FALSE;
		return 0.0f;
	}
	// if(cvar_hget(cvarh_developer)) dprint(sprintf("mount: %s struck off by %s at %g u/s (%.1f kg)%s\n", m.classname,
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		// xThing.classname, near, mass, thrown ? ", thrown" : ""));
		if (thrown != 0.0f)
		{
			ternary_77505 = qstr::thrown.id ();
		}
		else
		{
			ternary_77505 = qstr::empty.id ();
		}
		bi::dprint (bi::sprintf (qstr::mount_s_struck_off_by_s,
		                         E (m)->classname.bits (),
		                         E (xThing)->classname.bits (),
		                         near_,
		                         mass,
		                         ternary_77505));
	}
	// VR_Mount_Detach(m, xThing, normalize(xThing.velocity));
	qc::VR_Mount_Detach (m.ofs (), xThing.ofs (), qbi::normalize (E (xThing)->velocity));
	// return TRUE;
	return 1.0f;
}

// vr_mount.qc:82
float VR_Mount_BodyHit (Ent m, Ent xBody, float xMass, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Mount_BodyHit);
	float near_, t0;
	glm::vec3 mid, to;
	// vector mid = (m.absmin + m.absmax) * 0.5;
	mid = (E (m)->absmin + E (m)->absmax) * 0.5f;
	// vector to = normalize(mid - (xBody.absmin + xBody.absmax) * 0.5);
	to = qbi::normalize (mid - ((E (xBody)->absmin + E (xBody)->absmax) * 0.5f));
	// float near = max(0, xVel * to);
	near_ = qbi::max_ (0.0f, qdot (xVel, to));
	// near = max(near, vlen(xVel) * 0.5); // (a body's box is large: a glancing strike at its edge still meets it)
	t0 = qbi::vlen (xVel) * 0.5f;
	near_ = qbi::max_ (near_, t0);
	// if(!VR_Mount_Strong(xMass, near, 0))
	t0 = qc::VR_Mount_Strong (xMass, near_, 0.0f);
	if (!QI (t0))
	{
		// if(cvar_hget(cvarh_developer)) dprint(sprintf("mount: %s's body past %s at %g u/s (%.1f kg)\n", xBody.classname,
		t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
		if (QI (t0))
		{
			// m.classname, near, xMass));
			bi::dprint (
			    bi::sprintf (qstr::mount_s_s_body_past_s, E (xBody)->classname.bits (), E (m)->classname.bits (), near_, xMass));
		}
		// return FALSE;
		return 0.0f;
	}
	// if(cvar_hget(cvarh_developer)) dprint(sprintf("mount: %s struck off by %s's body at %g u/s (%.1f kg)\n", m.classname,
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		// xBody.classname, near, xMass));
		bi::dprint (
		    bi::sprintf (qstr::mount_s_struck_off_by_s_2, E (m)->classname.bits (), E (xBody)->classname.bits (), near_, xMass));
	}
	// VR_Mount_Detach(m, xBody, normalize(xVel));
	qc::VR_Mount_Detach (m.ofs (), xBody.ofs (), qbi::normalize (xVel));
	// return TRUE;
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Mount_Attach ()
{
	float* const qg = qcvm->globals;
	qc::VR_Mount_Attach (Ent (I (OFS_PARM0)), game::Fn (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Mount_Detach ()
{
	float* const qg = qcvm->globals;
	qc::VR_Mount_Detach (I (OFS_PARM0), I (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Mount_Strong ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Mount_Strong (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Mount_Touch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Mount_Touch (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Mount_BodyHit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Mount_BodyHit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), QV (OFS_PARM3));
}
} // namespace qct
