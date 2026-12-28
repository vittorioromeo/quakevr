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
	e.set (&qfields::vr_mount, 1.0f);
	e.set (&qfields::vr_mount_detach, xDetach);
}

// vr_mount.qc:28
void VR_Mount_Detach (int e, int xBy, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Mount_Detach);
	if (!QI (E (e)->vr_mount))
	{
		return;
	}
	Ent (e).set (&qfields::vr_mount, 0.0f);
	G->vr_mount_last_by = Ent (xBy);
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		float t0 = bi::vtos (E (e)->origin).bits ();
		bi::vtos (E (xBy)->origin);
		bi::dprint (
		    bi::sprintf (qstr::mount_s_s_off_by_s, E (e)->classname.bits (), t0, E (xBy)->classname.bits (), F (OFS_RETURN)));
	}
	const SelfScope selfScope {Ent (e)};
	QCALLD (E (G->self)->vr_mount_detach, xBy, xDir);
}

// vr_mount.qc:46
float VR_Mount_Strong (float xMass, float xSpeed, float xNeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Mount_Strong);
	if (xNeed <= 0.0f)
	{
		xNeed = bi::throwweight (1.0f, xMass, 1.0f);
	}
	return (xMass >= qbi::cvar_hget (G->cvarh_vr_prop_impact_min_mass)) && (xSpeed >= xNeed);
}

// vr_mount.qc:58
float VR_Mount_Touch (Ent m, Ent xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Mount_Touch);
	int ternary;
	if ((!E (m)->vr_mount) || (xThing == G->world) || (float)((int)E (xThing)->flags & (int)qk::FL_CLIENT) ||
	    ((float)((int)E (xThing)->flags & (int)qk::FL_MONSTER) && (E (xThing)->health > 0.0f)))
	{
		return 0.0f;
	}
	float near_ = qc::VR_Prop_Approach (xThing, m, E (xThing)->velocity);
	float mass = qc::VR_Thrown_Mass (xThing);
	float thrown = E (xThing)->throwhit == qk::QVR_THROWHIT_NEVER_HIT;
	if (thrown != 0.0f)
	{
		ternary = QI (near_ < qc::VR_Thrown_HitSpeed (xThing));
	}
	else
	{
		float t90 = qc::VR_Thrown_HitSpeed (xThing);
		ternary = QI (!qc::VR_Mount_Strong (mass, near_, t90));
	}
	if (ternary)
	{
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			float t91 = qc::VR_Thrown_HitSpeed (xThing);
			bi::dprint (
			    bi::sprintf (qstr::mount_s_past_s_at_g, E (xThing)->classname.bits (), E (m)->classname.bits (), near_, mass, t91));
		}
		return 0.0f;
	}
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::mount_s_struck_off_by_s,
		                         E (m)->classname.bits (),
		                         E (xThing)->classname.bits (),
		                         near_,
		                         mass,
		                         thrown != 0.0f ? qstr::thrown.id () : qstr::empty.id ()));
	}
	qc::VR_Mount_Detach (m.ofs (), xThing.ofs (), qbi::normalize (E (xThing)->velocity));
	return 1.0f;
}

// vr_mount.qc:82
float VR_Mount_BodyHit (Ent m, Ent xBody, float xMass, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Mount_BodyHit);
	glm::vec3 mid = (E (m)->absmin + E (m)->absmax) * 0.5f;
	glm::vec3 to = qbi::normalize (mid - ((E (xBody)->absmin + E (xBody)->absmax) * 0.5f));
	float near_ = qbi::max_ (0.0f, qdot (xVel, to));
	// (a body's box is large: a glancing strike at its edge still meets it)
	near_ = qbi::max_ (near_, qbi::vlen (xVel) * 0.5f);
	if (!QI (qc::VR_Mount_Strong (xMass, near_, 0.0f)))
	{
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			bi::dprint (
			    bi::sprintf (qstr::mount_s_s_body_past_s, E (xBody)->classname.bits (), E (m)->classname.bits (), near_, xMass));
		}
		return 0.0f;
	}
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::dprint (
		    bi::sprintf (qstr::mount_s_struck_off_by_s_2, E (m)->classname.bits (), E (xBody)->classname.bits (), near_, xMass));
	}
	qc::VR_Mount_Detach (m.ofs (), xBody.ofs (), qbi::normalize (xVel));
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
