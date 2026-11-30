// vr_revgrip.cpp -- the game code of QuakeC's vr_revgrip.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/dwell.h"
#include "decls/vr_util.h"
#include "gview/vr_revgrip.h"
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
constexpr int weapondrawnpose = 95;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int haptic = 71;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RevGrip_OnTake = 1485;
constexpr int VR_RevGrip_Embed = 1486;
constexpr int VR_RevGrip_TakeCarried = 1487;
constexpr int VR_RevGrip_HandFrame = 1488;
constexpr int VR_RevGrip_Flip = 1489;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_revgrip.qc:32
float VR_RevGrip_OnTake (int ent, int p, float xHand, float xFlags, float xUpright)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RevGrip_OnTake, 4);
	float own, flags, ternary_77510, t3;
	int ternary;
	glm::vec3 c;
	// float own = xFlags & QVR_WPNFLAG_REVGRIP;
	own = (float)((int)xFlags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// float flags = xFlags - own;
	flags = xFlags - own;
	// if((xUpright && !cvar_hget(cvarh_vr_revgrip_forcegrab)) || (xFlags & QVR_WPNFLAG_FOREGRIP_CARRIED))
	t3 = xUpright != 0.0f;
	if (QI(t3))
	{
		t3 = !qbi::cvar_hget(G->cvarh_vr_revgrip_forcegrab);
	}
	if ((xUpright && t3) || (float)((int)xFlags & (int)G->VR_ATT_DAGGER_))
	{
		// return flags;
		return flags;
	}
	// if(revgripKeep)
	if (G->revgripKeep != 0.0f)
	{
		// return flags | own;
		return (float)((int)flags | (int)own);
	}
	// vector c = weapondrawnpose(ent, xHand, 43, p); // (p's own hand and vr_revgrip: MP_PLAN.md B3f)
	c = QBUILTINV(qb::weapondrawnpose, ent, xHand, 43.0f, p);
	// if(cvar_hget(cvarh_developer) && c_y)
	t3 = qbi::cvar_hget(G->cvarh_developer);
	if (t3 && c.y)
	{
		// dprint(sprintf("revgrip: %s taken %s (blade to the thumb's side: cos %.2f)\n", ent.netname, c_x ? "reversed" : "upright", c_z));
		if (c.x != 0.0f)
		{
			ternary = QSTR(54835, "reversed");
		}
		else
		{
			ternary = QSTR(54836, "upright");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54834, "revgrip: %s taken %s (blade to the thumb's side: cos %.2f)\n"), E(ent)->netname.bits (), ternary, c.z));
	}
	// return c_x ? flags | QVR_WPNFLAG_REVGRIP : flags;
	if (c.x != 0.0f)
	{
		ternary_77510 = (float)((int)flags | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
		return ternary_77510;
	}
	ternary_77510 = flags;
	return ternary_77510;
}

// vr_revgrip.qc:54
void VR_RevGrip_Embed (int e, int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RevGrip_Embed, 3);
	// if(e.vr_hold_hands)
	if (E(e)->vr_hold_hands != 0.0f)
	{
		// return;
		return;
	}
	// e.weaponflags = VR_RevGrip_OnTake(e, p, xHand, e.weaponflags, FALSE);
	F(OFS_RETURN) = qc::VR_RevGrip_OnTake(e, p, xHand, E(e)->weaponflags, G->cVR_OffHand);
	Ent (e).set (&qfields::weaponflags, F(OFS_RETURN));
	// };
}

// vr_revgrip.qc:66
float VR_RevGrip_TakeCarried (int p, float xHand, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RevGrip_TakeCarried, 4);
	float flags, ternary_77507, t3;
	int ternary;
	glm::vec3 c;
	// vector c = weapondrawnpose(p, xHand, 47);
	c = QBUILTINV(qb::weapondrawnpose, p, xHand, 47.0f);
	// if(!c_y)
	if (!QI(c.y))
	{
		// return xFlags;
		return xFlags;
	}
	// if(cvar_hget(cvarh_developer))
	t3 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
	if (QI(t3))
	{
		// dprint(sprintf("revgrip: the carried weapon taken back %s (blade to the thumb's side: cos %.2f)\n", c_x ? "reversed" : "upright", c_z));
		if (c.x != 0.0f)
		{
			ternary = QSTR(54835, "reversed");
		}
		else
		{
			ternary = QSTR(54836, "upright");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54837, "revgrip: the carried weapon taken back %s (blade to the thum..."), ternary, c.z));
	}
	// float flags = xFlags - (xFlags & QVR_WPNFLAG_REVGRIP);
	flags = xFlags - (float)((int)xFlags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	// return c_x ? flags | QVR_WPNFLAG_REVGRIP : flags;
	if (c.x != 0.0f)
	{
		ternary_77507 = (float)((int)flags | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
		return ternary_77507;
	}
	ternary_77507 = flags;
	return ternary_77507;
}

// vr_revgrip.qc:85
void VR_RevGrip_HandFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RevGrip_HandFrame, 2);
	const Ent self = game::self ();
	float bit, ternary, sec, secWas, t4;
	// float bit = xHand == cVR_MainHand ? 2 : 1;
	if (xHand == G->TRUE_)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	bit = ternary;
	// float sec = VRGetEntSecondaryPressed(self, xHand);
	sec = !(!(float)((int)self->vrbits0 & (int)((G->QVR_VRBITS0_MAINHAND_SECONDARY_ * (xHand != G->cVR_OffHand)) + (G->QVR_VRBITS0_OFFHAND_SECONDARY_ * (xHand == G->cVR_OffHand)))));
	// float secWas = (self.vr_revgrip_sec & bit) != 0;
	secWas = (float)((int)self->vr_revgrip_sec & (int)bit) != 0.0f;
	// self.vr_revgrip_sec = self.vr_revgrip_sec - (self.vr_revgrip_sec & bit);
	t4 = self->vr_revgrip_sec - (float)((int)self->vr_revgrip_sec & (int)bit);
	self.set (&qfields::vr_revgrip_sec, t4);
	// if(sec)
	if (sec != 0.0f)
	{
		// self.vr_revgrip_sec = self.vr_revgrip_sec | bit;
		self.set (&qfields::vr_revgrip_sec, (float)((int)self->vr_revgrip_sec | (int)bit));
	}
	// if(!sec || secWas || VR_FlatPlay(self))
	if (((!sec) || secWas) || qc::VR_FlatPlay(G->self.ofs ()))
	{
		// return;
		return;
	}
	// VR_RevGrip_Flip(xHand);
	qc::VR_RevGrip_Flip(xHand);
	// };
}

// vr_revgrip.qc:107
void VR_RevGrip_Flip (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RevGrip_Flip, 3);
	const Ent self = game::self ();
	float t5 = F(77516); // (read before written on a path: the VM's slot)
	float flags, pulse, ternary, vol, k, t0, t6, t8, t11, t13;
	int ternary_77508, ternary_77509, ternary_77510;
	glm::vec3 may;
	// if(self.health <= 0 || !self.ishuman || (VRGetEntWeapon(self, xHand) != WID_SWORD && !DW_LanceHeld(xHand)))
	t0 = self->health <= 0.0f || !self->ishuman;
	if (!QI(t0))
	{
		t6 = self->weapon2 * (xHand == G->cVR_OffHand);
		t5 = ((self->weapon * (xHand != G->cVR_OffHand)) + t6) != 13.0f && !qc::DW_LanceHeld(xHand);
	}
	if (t0 || t5)
	{
		// return;
		return;
	}
	// float flags = VRGetEntWeaponFlags(self, xHand);
	flags = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
	// vector may = weapondrawnpose(self, xHand, 46);
	may = QBUILTINV(qb::weapondrawnpose, G->self, xHand, 46.0f);
	// if((flags & QVR_WPNFLAG_FOREGRIP_CARRIED) || !may_z)
	t8 = (float)((int)flags & (int)G->VR_ATT_DAGGER_);
	if (t8 || (!may.z))
	{
		// return;
		return;
	}
	// if(may_z < 0)
	if (may.z < 0.0f)
	{
		// vr_revgrip_refused = vr_revgrip_refused + 1;
		G->vr_revgrip_refused = G->vr_revgrip_refused + 1.0f;
		// float pulse = cvar_hget(cvarh_vr_revgrip_blocked_pulse);
		pulse = qbi::cvar_hget(G->cvarh_vr_revgrip_blocked_pulse);
		// if(pulse > 0)
		if (pulse > 0.0f)
		{
			// haptic(xHand, 0, 0.03, 40, min(1, pulse));
			F(OFS_RETURN) = qbi::min_(1.0f, pulse);
			QBUILTIN(qb::haptic, xHand, 0.0f, 0.0299999993f, 40.0f, F(OFS_RETURN));
		}
		// if(cvar_hget(cvarh_developer))
		t8 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
		if (QI(t8))
		{
			// dprint(sprintf("revgrip: hand %g's flip refused: the other hand holds it off its handle\n", xHand));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54838, "revgrip: hand %g's flip refused: the other hand holds it off..."), xHand));
		}
		// return;
		return;
	}
	// flags = (flags & QVR_WPNFLAG_REVGRIP) ? flags - QVR_WPNFLAG_REVGRIP : flags | QVR_WPNFLAG_REVGRIP;
	if ((float)((int)flags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		ternary = flags - G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_;
	}
	else
	{
		ternary = (float)((int)flags | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
	}
	flags = ternary;
	// VRSetEntWeaponFlags(self, xHand, flags);
	qc::VRSetEntWeaponFlags(G->self.ofs (), xHand, flags);
	// vr_revgrip_flips = vr_revgrip_flips + 1;
	G->vr_revgrip_flips = G->vr_revgrip_flips + 1.0f;
	// float vol = cvar_hget(cvarh_vr_revgrip_volume);
	vol = qbi::cvar_hget(G->cvarh_vr_revgrip_volume);
	// if(vol > 0)
	if (vol > 0.0f)
	{
		// float k = floor(random() * 3);
		k = qbi::floor(qbi::random() * 3.0f);
		// VR_SoundVaried(self, VRGetHandChannel(xHand),
		t11 = (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand));
		// k < 1 ? "vr/phys/grab_metal1.wav" : (k < 2 ? "vr/phys/grab_metal2.wav" : "vr/phys/grab_metal3.wav"), min(1, vol), ATTN_NORM);
		if (k < 1.0f)
		{
			ternary_77508 = QSTR(54225, "vr/phys/grab_metal1.wav");
		}
		else
		{
			if (k < 2.0f)
			{
				ternary_77509 = QSTR(54226, "vr/phys/grab_metal2.wav");
			}
			else
			{
				ternary_77509 = QSTR(54227, "vr/phys/grab_metal3.wav");
			}
			ternary_77508 = ternary_77509;
		}
		F(OFS_RETURN) = qbi::min_(1.0f, vol);
		qc::VR_SoundVaried(G->self.ofs (), t11, ternary_77508, F(OFS_RETURN), G->TRUE_);
	}
	// haptic(xHand, 0, 0.06, 80, 0.5);
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.0599999987f, 80.0f, 0.5f);
	// if(cvar_hget(cvarh_developer))
	t13 = qbi::cvar_hget(G->cvarh_developer) != 0.0f;
	if (QI(t13))
	{
		// dprint(sprintf("revgrip: hand %g flips its grip: %s\n", xHand, (flags & QVR_WPNFLAG_REVGRIP) ? "reversed" : "upright"));
		if ((float)((int)flags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			ternary_77510 = QSTR(54835, "reversed");
		}
		else
		{
			ternary_77510 = QSTR(54836, "upright");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(54839, "revgrip: hand %g flips its grip: %s\n"), xHand, ternary_77510));
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_RevGrip_OnTake ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RevGrip_OnTake (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void VR_RevGrip_Embed ()
{
	float *const qg = qcvm->globals;
	qc::VR_RevGrip_Embed (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_RevGrip_TakeCarried ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RevGrip_TakeCarried (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void VR_RevGrip_HandFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_RevGrip_HandFrame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_RevGrip_Flip ()
{
	float *const qg = qcvm->globals;
	qc::VR_RevGrip_Flip (F(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
