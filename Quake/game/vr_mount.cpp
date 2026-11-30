// vr_mount.cpp -- the game code of QuakeC's vr_mount.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
constexpr int vtos = 24;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int throwweight = 132;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mount.qc:19
void VR_Mount_Attach (int e, int xDetach)
{
	const FnFrame frame (fnum::VR_Mount_Attach, 5);
	// e.vr_mount = 1;
	Ent (e).set (&qfields::vr_mount, 1.0f);
	// e.vr_mount_detach = xDetach;
	Ent (e).set (&qfields::vr_mount_detach, game::Fn (xDetach));
	// };
}

// vr_mount.qc:28
void VR_Mount_Detach (int e, int xBy, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Mount_Detach, 2);
	float t0;
	int oself;
	// if(!e.vr_mount)
	if (!QI(E(e)->vr_mount))
	{
		// return;
		return;
	}
	// e.vr_mount = 0;
	Ent (e).set (&qfields::vr_mount, 0.0f);
	// vr_mount_last_by = xBy;
	G->vr_mount_last_by = Ent (xBy);
	// if(cvar_hget(cvarh_developer)) dprint(sprintf("mount: %s (%s) off by %s (%s)\n", e.classname, vtos(e.origin), xBy.classname, vtos(xBy.origin)));
	t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::vtos, E(e)->origin);
		t0 = F(OFS_RETURN);
		QBUILTIN(qb::vtos, E(xBy)->origin);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55264, "mount: %s (%s) off by %s (%s)\n"), E(e)->classname.bits (), t0, E(xBy)->classname.bits (), F(OFS_RETURN)));
	}
	// entity oself = self;
	oself = G->self.ofs ();
	// self = e;
	G->self = Ent (e);
	// self.vr_mount_detach(xBy, xDir);
	QCALLD(E(G->self)->vr_mount_detach, xBy, xDir);
	// self = oself;
	G->self = Ent (oself);
	// };
}

// vr_mount.qc:46
float VR_Mount_Strong (float xMass, float xSpeed, float xNeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Mount_Strong, 2);
	float t0;
	// if(xNeed <= 0)
	if (xNeed <= 0.0f)
	{
		// xNeed = throwweight(1, xMass, 1);
		xNeed = QBUILTINF(qb::throwweight, 1.0f, xMass, 1.0f);
	}
	// return xMass >= cvar_hget(cvarh_vr_prop_impact_min_mass) && xSpeed >= xNeed;
	t0 = xMass >= qbi::cvar_hget(G->cvarh_vr_prop_impact_min_mass);
	return t0 && (xSpeed >= xNeed);
}

// vr_mount.qc:58
float VR_Mount_Touch (int m, int xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Mount_Touch, 5);
	float near_, mass, thrown, t0, t1, t2;
	int ternary, ternary_77505;
	// if(!m.vr_mount || xThing == world || (xThing.flags & FL_CLIENT) || ((xThing.flags & FL_MONSTER) && xThing.health > 0))
	t1 = xThing == G->world.ofs ();
	t0 = (!E(m)->vr_mount) || t1;
	if (!QI(t0))
	{
		t1 = (float)((int)E(xThing)->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = (float)((int)E(xThing)->flags & (int)G->FL_MONSTER_);
		t2 = t1 != 0.0f;
		if (QI(t2))
		{
			t2 = E(xThing)->health > 0.0f;
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float near = VR_Prop_Approach(xThing, m, xThing.velocity);
	near_ = qc::VR_Prop_Approach(xThing, m, E(xThing)->velocity);
	// float mass = VR_Thrown_Mass(xThing);
	mass = qc::VR_Thrown_Mass(xThing);
	// float thrown = xThing.throwhit == QVR_THROWHIT_NEVER_HIT;
	thrown = E(xThing)->throwhit == G->cVR_OffHand;
	// if(thrown ? near < VR_Thrown_HitSpeed(xThing) : !VR_Mount_Strong(mass, near, VR_Thrown_HitSpeed(xThing)))
	if (thrown != 0.0f)
	{
		ternary = QI(near_ < qc::VR_Thrown_HitSpeed(xThing));
	}
	else
	{
		F(OFS_RETURN) = qc::VR_Thrown_HitSpeed(xThing);
		ternary = QI(!qc::VR_Mount_Strong(mass, near_, F(OFS_RETURN)));
	}
	if (ternary)
	{
		// if(cvar_hget(cvarh_developer)) dprint(sprintf("mount: %s past %s at %g u/s (%.1f kg; a throw of it from %g)\n",
		t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
		if (QI(t0))
		{
			// xThing.classname, m.classname, near, mass, VR_Thrown_HitSpeed(xThing)));
			F(OFS_RETURN) = qc::VR_Thrown_HitSpeed(xThing);
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55265, "mount: %s past %s at %g u/s (%.1f kg; a throw of it from %g)..."), E(xThing)->classname.bits (), E(m)->classname.bits (), near_, mass, F(OFS_RETURN)));
		}
		// return FALSE;
		return 0.0f;
	}
	// if(cvar_hget(cvarh_developer)) dprint(sprintf("mount: %s struck off by %s at %g u/s (%.1f kg)%s\n", m.classname,
	t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
	if (QI(t0))
	{
		// xThing.classname, near, mass, thrown ? ", thrown" : ""));
		if (thrown != 0.0f)
		{
			ternary_77505 = QSTR(55267, ", thrown");
		}
		else
		{
			ternary_77505 = QSTR(53425, "");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55266, "mount: %s struck off by %s at %g u/s (%.1f kg)%s\n"), E(m)->classname.bits (), E(xThing)->classname.bits (), near_, mass, ternary_77505));
	}
	// VR_Mount_Detach(m, xThing, normalize(xThing.velocity));
	QSETV(OFS_RETURN, qbi::normalize(E(xThing)->velocity));
	qc::VR_Mount_Detach(m, xThing, QV(OFS_RETURN));
	// return TRUE;
	return G->TRUE_;
}

// vr_mount.qc:82
float VR_Mount_BodyHit (int m, int xBody, float xMass, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Mount_BodyHit, 10);
	float near_, t0;
	glm::vec3 mid, to;
	// vector mid = (m.absmin + m.absmax) * 0.5;
	mid = (E(m)->absmin + E(m)->absmax) * 0.5f;
	// vector to = normalize(mid - (xBody.absmin + xBody.absmax) * 0.5);
	to = qbi::normalize(mid - ((E(xBody)->absmin + E(xBody)->absmax) * 0.5f));
	// float near = max(0, xVel * to);
	near_ = qbi::max_(0.0f, qdot(xVel, to));
	// near = max(near, vlen(xVel) * 0.5); // (a body's box is large: a glancing strike at its edge still meets it)
	t0 = qbi::vlen(xVel) * 0.5f;
	near_ = qbi::max_(near_, t0);
	// if(!VR_Mount_Strong(xMass, near, 0))
	t0 = qc::VR_Mount_Strong(xMass, near_, 0.0f);
	if (!QI(t0))
	{
		// if(cvar_hget(cvarh_developer)) dprint(sprintf("mount: %s's body past %s at %g u/s (%.1f kg)\n", xBody.classname,
		t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
		if (QI(t0))
		{
			// m.classname, near, xMass));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55268, "mount: %s's body past %s at %g u/s (%.1f kg)\n"), E(xBody)->classname.bits (), E(m)->classname.bits (), near_, xMass));
		}
		// return FALSE;
		return 0.0f;
	}
	// if(cvar_hget(cvarh_developer)) dprint(sprintf("mount: %s struck off by %s's body at %g u/s (%.1f kg)\n", m.classname,
	t0 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
	if (QI(t0))
	{
		// xBody.classname, near, xMass));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55269, "mount: %s struck off by %s's body at %g u/s (%.1f kg)\n"), E(m)->classname.bits (), E(xBody)->classname.bits (), near_, xMass));
	}
	// VR_Mount_Detach(m, xBody, normalize(xVel));
	QSETV(OFS_RETURN, qbi::normalize(xVel));
	qc::VR_Mount_Detach(m, xBody, QV(OFS_RETURN));
	// return TRUE;
	return G->TRUE_;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Mount_Attach ()
{
	float *const qg = qcvm->globals;
	qc::VR_Mount_Attach (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Mount_Detach ()
{
	float *const qg = qcvm->globals;
	qc::VR_Mount_Detach (I(OFS_PARM0), I(OFS_PARM1), QV(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Mount_Strong ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Mount_Strong (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_Mount_Touch ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Mount_Touch (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Mount_BodyHit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Mount_BodyHit (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), QV(OFS_PARM3));
}
} // namespace qct
