// vr_selfshot.cpp -- the game code of QuakeC's vr_selfshot.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "gview/vr_selfshot.h"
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
constexpr int VR_SelfShot_On = 527;
constexpr int VR_SelfShot_Skip = 528;
constexpr int VR_SelfShot_Live = 529;
constexpr int VR_SelfShot_Note = 530;
constexpr int VR_SelfShot_Segment = 531;
constexpr int VR_SelfShot_Pellet = 532;
constexpr int VR_SelfShot_Launched = 533;
constexpr int VR_SelfShot_MissileStruck = 534;
constexpr int VR_SelfShot_Head = 535;
constexpr int VR_SelfShot_Felt = 536;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm selfshot_hand_g_hit_part_g {53491}; // "selfshot: hand %g hit part %g at %v going %v\n"
constexpr game::StrImm selfshot_hand_g_segment_v_v {53493}; // "selfshot: hand %g segment %v .. %v: %g\n"
constexpr game::StrImm selfshot_off_option_g_tracked_g {53492}; // "selfshot: off (option %g, tracked %g, flat %g)\n"
constexpr game::StrImm selfshot_pellet_from_g_to_g {53494}; // "selfshot: pellet from %g to %g (struck %s)\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_selfshot.qc:47
float VR_SelfShot_On (Ent pl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SelfShot_On);
	float t4 = F (77920); // (read before written on a path: the VM's slot)
	float t0, t1;
	// return cvar_hget(cvarh_vr_selfshot) && (pl.flags & FL_CLIENT) && VRHandsTracked(pl) && !VR_FlatPlay(pl);
	t0 = qbi::cvar_hget (G->cvarh_vr_selfshot);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (pl)->flags & (int)qk::FL_CLIENT);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t4 = !(!(float)((int)E (pl)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED));
	}
	t0 = t0 && t4;
	if (QI (t0))
	{
		t4 = !qc::VR_FlatPlay (pl);
	}
	return t0 && t4;
}

// vr_selfshot.qc:54
float VR_SelfShot_Skip (Ent pl, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SelfShot_Skip);
	float mainArm, offArm, s, ternary;
	// float mainArm = 16 + 32, offArm = 4 + 8;
	mainArm = 48.0f;
	offArm = 12.0f;
	// float s = xHand == cVR_MainHand ? mainArm : offArm;
	if (xHand == qk::cVR_MainHand)
	{
		ternary = mainArm;
	}
	else
	{
		ternary = offArm;
	}
	s = ternary;
	// if(VRGet2HAiming(pl))
	if (!((!(float)((int)E (pl)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)) != 0.0f))
	{
		// s = mainArm | offArm;
		s = (float)((int)mainArm | (int)offArm);
	}
	// return s;
	return s;
}

// vr_selfshot.qc:66
float VR_SelfShot_Live (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SelfShot_Live);
	float t0;
	// return targ == vr_ss_ent && vr_ss_time == time && targ != world;
	t0 = (targ == G->vr_ss_ent) && (G->vr_ss_time == G->time);
	return t0 && (targ != G->world);
}

// vr_selfshot.qc:71
void VR_SelfShot_Note (Ent pl, glm::vec3 xAt, glm::vec3 xDir, float xPart, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SelfShot_Note);
	bool t0;
	// vr_ss_ent = pl;
	G->vr_ss_ent = pl;
	// vr_ss_time = time;
	G->vr_ss_time = G->time;
	// vr_ss_at = xAt;
	G->vr_ss_at = xAt;
	// vr_ss_dir = xDir;
	G->vr_ss_dir = xDir;
	// vr_ss_part = xPart;
	G->vr_ss_part = xPart;
	// vr_ss_hand = xHand;
	G->vr_ss_hand = xHand;
	// vr_ss_hits++;
	G->vr_ss_hits = G->vr_ss_hits + 1.0f;
	// if(cvar_hget(cvarh_vr_selfshot_debug))
	t0 = qbi::cvar_hget (G->cvarh_vr_selfshot_debug) != 0.0f;
	if (t0)
	{
		// dprint(sprintf("selfshot: hand %g hit part %g at %v going %v\n", xHand, xPart, xAt, xDir));
		bi::dprint (bi::sprintf (qstr::selfshot_hand_g_hit_part_g, xHand, xPart, xAt, xDir));
	}
	// };
}

// vr_selfshot.qc:88
float VR_SelfShot_Segment (Ent pl, float xHand, glm::vec3 xFrom, glm::vec3 xTo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SelfShot_Segment);
	float f, t0, t4;
	glm::vec3 v0, v1;
	// if(!VR_SelfShot_On(pl) || xFrom == xTo)
	t0 = !qc::VR_SelfShot_On (pl);
	if (t0 || qveq (xFrom, xTo))
	{
		// if(cvar_hget(cvarh_vr_selfshot_debug) >= 2)
		t0 = qbi::cvar_hget (G->cvarh_vr_selfshot_debug) >= 2.0f;
		if (QI (t0))
		{
			// dprint(sprintf("selfshot: off (option %g, tracked %g, flat %g)\n", cvar_hget(cvarh_vr_selfshot),
			// VRHandsTracked(pl), VR_FlatPlay(pl)));
			t0 = qbi::cvar_hget (G->cvarh_vr_selfshot);
			t4 = !(!(float)((int)E (pl)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED));
			F (OFS_RETURN) = qc::VR_FlatPlay (pl);
			bi::dprint (bi::sprintf (qstr::selfshot_off_option_g_tracked_g, t0, t4, F (OFS_RETURN)));
		}
		// return FALSE;
		return 0.0f;
	}
	// float f = selfhit_segment(pl, xFrom, xTo, 0, VR_SelfShot_Skip(pl, xHand));
	f = bi::selfhit_segment (pl, xFrom, xTo, 0.0f, qc::VR_SelfShot_Skip (pl, xHand));
	// if(cvar_hget(cvarh_vr_selfshot_debug) >= 2)
	t0 = qbi::cvar_hget (G->cvarh_vr_selfshot_debug) >= 2.0f;
	if (QI (t0))
	{
		// dprint(sprintf("selfshot: hand %g segment %v .. %v: %g\n", xHand, xFrom, xTo, f));
		bi::dprint (bi::sprintf (qstr::selfshot_hand_g_segment_v_v, xHand, xFrom, xTo, f));
	}
	// if(f < 0)
	if (f < 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_SelfShot_Note(pl, xFrom + (xTo - xFrom) * f, normalize(xTo - xFrom), selfhit_info(0), xHand);
	v0 = xFrom + ((xTo - xFrom) * f);
	v1 = qbi::normalize (xTo - xFrom);
	qc::VR_SelfShot_Note (pl, v0, v1, bi::selfhit_info (0.0f), xHand);
	// return TRUE;
	return 1.0f;
}

// vr_selfshot.qc:115
void VR_SelfShot_Pellet (Ent self, float xHand, glm::vec3 xMuzzle, glm::vec3 xSrc, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SelfShot_Pellet);
	float t1 = F (77926); // (read before written on a path: the VM's slot)
	float from, to, t0;
	glm::vec3 v0;
	// if(!(self.flags & FL_CLIENT) || portal_crossings() > 0)
	t0 = !(float)((int)self->flags & (int)qk::FL_CLIENT);
	if (!QI (t0))
	{
		t1 = bi::portal_crossings () > 0.0f;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float from = (xMuzzle - xSrc) * xDir; // (level with the muzzle on the pellet's line)
	from = qdot (xMuzzle - xSrc, xDir);
	// float to = (trace_endpos - xSrc) * xDir;
	to = qdot (G->trace_endpos - xSrc, xDir);
	// if(cvar_hget(cvarh_vr_selfshot_debug) >= 2)
	t0 = qbi::cvar_hget (G->cvarh_vr_selfshot_debug) >= 2.0f;
	if (QI (t0))
	{
		// dprint(sprintf("selfshot: pellet from %g to %g (struck %s)\n", from, to, trace_ent.classname));
		bi::dprint (bi::sprintf (qstr::selfshot_pellet_from_g_to_g, from, to, E (G->trace_ent)->classname.bits ()));
	}
	// if(to <= from ||!VR_SelfShot_Segment(self, xHand, xSrc + xDir * max(0, from), trace_endpos))
	t0 = to <= from;
	if (!QI (t0))
	{
		v0 = xDir * qbi::max_ (0.0f, from);
		t1 = !qc::VR_SelfShot_Segment (self, xHand, xSrc + v0, G->trace_endpos);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// trace_ent = self;
	G->trace_ent = self;
	// trace_endpos = vr_ss_at;
	G->trace_endpos = G->vr_ss_at;
	// trace_fraction = trace_fraction * ((vr_ss_at - xSrc) * xDir) / to;
	G->trace_fraction = (G->trace_fraction * qdot (G->vr_ss_at - xSrc, xDir)) / to;
	// trace_plane_normal = -xDir;
	G->trace_plane_normal = glm::vec3 (0.0f, 0.0f, 0.0f) - xDir;
	// trace_startsolid = trace_allsolid = FALSE;
	G->trace_allsolid = 0.0f;
	G->trace_startsolid = 0.0f;
	// };
}

// vr_selfshot.qc:140
void VR_SelfShot_Launched (Ent self, Ent xMissile, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SelfShot_Launched);
	float ternary, t0;
	// xMissile.vr_ss_skip = VR_SelfShot_On(self) ? 64 + VR_SelfShot_Skip(self, xHand) : 0;
	t0 = qc::VR_SelfShot_On (self) != 0.0f;
	if (QI (t0))
	{
		ternary = 64.0f + qc::VR_SelfShot_Skip (self, xHand);
	}
	else
	{
		ternary = 0.0f;
	}
	xMissile.set (&qfields::vr_ss_skip, ternary);
	// xMissile.vr_ss_struck = 0;
	xMissile.set (&qfields::vr_ss_struck, 0.0f);
	// };
}

// vr_selfshot.qc:147
void VR_SelfShot_MissileStruck (Ent xMissile)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SelfShot_MissileStruck);
	glm::vec3 v0;
	// VR_SelfShot_Note(xMissile.owner, xMissile.origin, normalize(xMissile.velocity), selfhit_info(0), -1);
	v0 = qbi::normalize (E (xMissile)->velocity);
	bi::selfhit_info (0.0f);
	qc::VR_SelfShot_Note (E (xMissile)->owner, E (xMissile)->origin, v0, F (OFS_RETURN), -1.0f);
	// };
}

// vr_selfshot.qc:154
float VR_SelfShot_Head (Ent xTarget, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SelfShot_Head);
	float t0;
	bool t1;
	// return VR_SelfShot_Live(xTarget) && vr_ss_part == QVR_SS_PART_HEAD && vlen(xAt - vr_ss_at) < 2;
	t0 = qc::VR_SelfShot_Live (xTarget);
	t1 = G->vr_ss_part == qk::QVR_SS_PART_HEAD;
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qbi::vlen (xAt - G->vr_ss_at) < 2.0f;
	}
	return t0 && t1;
}

// vr_selfshot.qc:162
void VR_SelfShot_Felt (Ent targ, float take, float save)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SelfShot_Felt);
	float hand;
	// vr_ss_last_take = take + save;
	G->vr_ss_last_take = take + save;
	// float hand = -1;
	hand = -1.0f;
	// if(vr_ss_part == QVR_SS_PART_OFF_FOREARM || vr_ss_part == QVR_SS_PART_OFF_HAND)
	if ((G->vr_ss_part == qk::QVR_SS_PART_OFF_FOREARM) || (G->vr_ss_part == G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
	{
		// hand = cVR_OffHand;
		hand = qk::cVR_OffHand;
		// else if(vr_ss_part == QVR_SS_PART_MAIN_FOREARM || vr_ss_part == QVR_SS_PART_MAIN_HAND)
	}
	else if ((G->vr_ss_part == qk::QVR_SS_PART_MAIN_FOREARM) || (G->vr_ss_part == qk::QVR_SS_PART_MAIN_HAND))
	{
		// hand = cVR_MainHand;
		hand = qk::cVR_MainHand;
	}
	// if(hand < 0)
	if (hand < 0.0f)
	{
		// return;
		return;
	}
	// entity oldSelf = self;
	// self = targ;
	{
		const SelfScope selfScope (targ);
		// haptic(hand, 0.0, 0.25, 90, 1.0);
		bi::haptic (hand, 0.0f, 0.25f, 90.0f, 1.0f);
		// self = oldSelf;
	}
	// vr_ss_felt++;
	G->vr_ss_felt = G->vr_ss_felt + 1.0f;
	// vr_ss_felt_hand = hand;
	G->vr_ss_felt_hand = hand;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_SelfShot_On ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SelfShot_On (Ent (I (OFS_PARM0)));
}
void VR_SelfShot_Skip ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SelfShot_Skip (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_SelfShot_Live ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SelfShot_Live (Ent (I (OFS_PARM0)));
}
void VR_SelfShot_Note ()
{
	float* const qg = qcvm->globals;
	qc::VR_SelfShot_Note (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_SelfShot_Segment ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SelfShot_Segment (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
}
void VR_SelfShot_Pellet ()
{
	float* const qg = qcvm->globals;
	qc::VR_SelfShot_Pellet (game::self (), F (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_SelfShot_Launched ()
{
	float* const qg = qcvm->globals;
	qc::VR_SelfShot_Launched (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_SelfShot_MissileStruck ()
{
	float* const qg = qcvm->globals;
	qc::VR_SelfShot_MissileStruck (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_SelfShot_Head ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SelfShot_Head (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_SelfShot_Felt ()
{
	float* const qg = qcvm->globals;
	qc::VR_SelfShot_Felt (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
} // namespace qct
