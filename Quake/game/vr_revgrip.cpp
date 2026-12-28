// vr_revgrip.cpp -- the game code of QuakeC's vr_revgrip.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/dwell.h"
#include "decls/vr_util.h"
#include "gview/vr_revgrip.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RevGrip_OnTake = 1485;
constexpr int VR_RevGrip_Embed = 1486;
constexpr int VR_RevGrip_TakeCarried = 1487;
constexpr int VR_RevGrip_HandFrame = 1488;
constexpr int VR_RevGrip_Flip = 1489;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm reversed {54835}; // "reversed"
constexpr game::StrImm revgrip_hand_g_flips_its_grip {54839}; // "revgrip: hand %g flips its grip: %s\n"
constexpr game::StrImm revgrip_hand_g_s_flip_refused {54838}; // "revgrip: hand %g's flip refused: the other hand holds it ..."
constexpr game::StrImm revgrip_s_taken_s_blade_to {54834}; // "revgrip: %s taken %s (blade to the thumb's side: cos %.2f)\n"
constexpr game::StrImm revgrip_the_carried_weapon_taken_back {54837}; // "revgrip: the carried weapon taken back %s (blade to the t..."
constexpr game::StrImm upright {54836}; // "upright"
constexpr game::StrImm vr_phys_grab_metal1_wav {54225}; // "vr/phys/grab_metal1.wav"
constexpr game::StrImm vr_phys_grab_metal2_wav {54226}; // "vr/phys/grab_metal2.wav"
constexpr game::StrImm vr_phys_grab_metal3_wav {54227}; // "vr/phys/grab_metal3.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_revgrip.qc:32
float VR_RevGrip_OnTake (Ent ent, Ent p, float xHand, float xFlags, float xUpright)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RevGrip_OnTake);
	float ternary_77510;
	int ternary;
	float own = (float)((int)xFlags & (int)qk::QVR_WPNFLAG_REVGRIP);
	float flags = xFlags - own;
	if ((xUpright && !qbi::cvar_hget (G->cvarh_vr_revgrip_forcegrab)) ||
	    (float)((int)xFlags & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED))
	{
		return flags;
	}
	if (G->revgripKeep != 0.0f)
	{
		return (float)((int)flags | (int)own);
	}
	// (p's own hand and vr_revgrip: MP_PLAN.md B3f)
	glm::vec3 c = bi::weapondrawnpose (ent, xHand, 43.0f, p);
	if (qbi::cvar_hget (G->cvarh_developer) && c.y)
	{
		if (c.x != 0.0f)
		{
			ternary = qstr::reversed.id ();
		}
		else
		{
			ternary = qstr::upright.id ();
		}
		bi::dprint (bi::sprintf (qstr::revgrip_s_taken_s_blade_to, E (ent)->netname.bits (), ternary, c.z));
	}
	if (c.x != 0.0f)
	{
		ternary_77510 = (float)((int)flags | (int)qk::QVR_WPNFLAG_REVGRIP);
		return ternary_77510;
	}
	ternary_77510 = flags;
	return ternary_77510;
}

// vr_revgrip.qc:54
void VR_RevGrip_Embed (Ent e, Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RevGrip_Embed);
	if (E (e)->vr_hold_hands != 0.0f)
	{
		return;
	}
	e.set (&qfields::weaponflags, qc::VR_RevGrip_OnTake (e, p, xHand, E (e)->weaponflags, 0.0f));
}

// vr_revgrip.qc:66
float VR_RevGrip_TakeCarried (Ent p, float xHand, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RevGrip_TakeCarried);
	float ternary_77507;
	int ternary;
	glm::vec3 c = bi::weapondrawnpose (p, xHand, 47.0f);
	if (!QI (c.y))
	{
		return xFlags;
	}
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		if (c.x != 0.0f)
		{
			ternary = qstr::reversed.id ();
		}
		else
		{
			ternary = qstr::upright.id ();
		}
		bi::dprint (bi::sprintf (qstr::revgrip_the_carried_weapon_taken_back, ternary, c.z));
	}
	float flags = xFlags - (float)((int)xFlags & (int)qk::QVR_WPNFLAG_REVGRIP);
	if (c.x != 0.0f)
	{
		ternary_77507 = (float)((int)flags | (int)qk::QVR_WPNFLAG_REVGRIP);
		return ternary_77507;
	}
	ternary_77507 = flags;
	return ternary_77507;
}

// vr_revgrip.qc:85
void VR_RevGrip_HandFrame (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RevGrip_HandFrame);
	float bit = xHand == qk::cVR_MainHand ? 2.0f : 1.0f;
	float sec = !(!(float)((int)self->vrbits0 &
	                       (int)((1048576.0f * (xHand != qk::cVR_OffHand)) + (524288.0f * (xHand == qk::cVR_OffHand)))));
	float secWas = (float)((int)self->vr_revgrip_sec & (int)bit) != 0.0f;
	self.set (&qfields::vr_revgrip_sec, self->vr_revgrip_sec - (float)((int)self->vr_revgrip_sec & (int)bit));
	if (sec != 0.0f)
	{
		self.set (&qfields::vr_revgrip_sec, (float)((int)self->vr_revgrip_sec | (int)bit));
	}
	if (((!sec) || secWas) || qc::VR_FlatPlay (self))
	{
		return;
	}
	qc::VR_RevGrip_Flip (self, xHand);
}

// vr_revgrip.qc:107
void VR_RevGrip_Flip (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RevGrip_Flip);
	float t5 = F (77516); // (read before written on a path: the VM's slot)
	float t0 = self->health <= 0.0f || !self->ishuman;
	if (!QI (t0))
	{
		float t6 = self->weapon2 * (xHand == qk::cVR_OffHand);
		t5 = ((self->weapon * (xHand != qk::cVR_OffHand)) + t6) != WID_SWORD && !qc::DW_LanceHeld (self, xHand);
	}
	if (t0 || t5)
	{
		return;
	}
	float flags = (self->weaponflags * (xHand != qk::cVR_OffHand)) + (self->weaponflags2 * (xHand == qk::cVR_OffHand));
	glm::vec3 may = bi::weapondrawnpose (self, xHand, 46.0f);
	if ((float)((int)flags & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED) || (!may.z))
	{
		return;
	}
	if (may.z < 0.0f)
	{
		G->vr_revgrip_refused = G->vr_revgrip_refused + 1.0f;
		float pulse = qbi::cvar_hget (G->cvarh_vr_revgrip_blocked_pulse);
		if (pulse > 0.0f)
		{
			bi::haptic (xHand, 0.0f, 0.0299999993f, 40.0f, qbi::min_ (1.0f, pulse));
		}
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::revgrip_hand_g_s_flip_refused, xHand));
		}
		return;
	}
	flags = (float)((int)flags & (int)qk::QVR_WPNFLAG_REVGRIP) != 0.0f
	            ? flags - qk::QVR_WPNFLAG_REVGRIP
	            : (float)((int)flags | (int)qk::QVR_WPNFLAG_REVGRIP);
	qc::VRSetEntWeaponFlags (self, xHand, flags);
	G->vr_revgrip_flips = G->vr_revgrip_flips + 1.0f;
	float vol = qbi::cvar_hget (G->cvarh_vr_revgrip_volume);
	if (vol > 0.0f)
	{
		float k = qbi::floor (qbi::random () * 3.0f);
		float t11 = (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand));
		// k < 1 ? "vr/phys/grab_metal1.wav" : (k < 2 ? "vr/phys/grab_metal2.wav" : "vr/phys/grab_metal3.wav"), min(1, vol), ATTN_NORM);
		qc::VR_SoundVaried (self,
		                    t11,
		                    game::Str (k < 1.0f ? qstr::vr_phys_grab_metal1_wav.id ()
		                                        : (k < 2.0f ? qstr::vr_phys_grab_metal2_wav.id ()
		                                                    : qstr::vr_phys_grab_metal3_wav.id ())),
		                    qbi::min_ (1.0f, vol),
		                    1.0f);
	}
	bi::haptic (xHand, 0.0f, 0.0599999987f, 80.0f, 0.5f);
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::revgrip_hand_g_flips_its_grip,
		                         xHand,
		                         (float)((int)flags & (int)qk::QVR_WPNFLAG_REVGRIP) != 0.0f ? qstr::reversed.id ()
		                                                                                    : qstr::upright.id ()));
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
