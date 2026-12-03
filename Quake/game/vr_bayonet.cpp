// vr_bayonet.cpp -- the game code of QuakeC's vr_bayonet.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_bayonet.h"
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
constexpr int VR_Bayonet_Precache = 1539;
constexpr int vr_bayonet = 1540;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm progs_bayonet_mdl {55076}; // "progs/bayonet.mdl"
constexpr game::StrImm progs_bayonet_mount_mdl {55077}; // "progs/bayonet_mount.mdl"
constexpr game::StrImm vr_bayonet {55084}; // "vr_bayonet"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_bayonet.qc:8
void VR_Bayonet_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Bayonet_Precache);
	// precache_model("progs/bayonet.mdl");
	bi::precache_model (qstr::progs_bayonet_mdl);
	// precache_model("progs/bayonet_mount.mdl"); // (bayomounts: drawn by the client on every gun a bayonet fits)
	bi::precache_model (qstr::progs_bayonet_mount_mdl);
	// };
}

/*QUAKED vr_bayonet (0.5 0.5 0.6) (-1 -1 -1) (7 1 1)
Quake VR: a bayonet lying loose (progs/bayonet.mdl): taken, swung and thrown as it is (a small knife; the toolgun's
Props, "Bayonet"). "angle": its yaw. It lies on its side on whatever is below its origin (within 128 units).
*/
// vr_bayonet.qc:18
void vr_bayonet (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_bayonet);
	glm::vec3 v0;
	// setmodel(self, "progs/bayonet.mdl");
	bi::setmodel (self, qstr::progs_bayonet_mdl);
	// traceline(self.origin + '0 0 1', self.origin - '0 0 128', TRUE, self);
	bi::traceline (self->origin + glm::vec3 (0.0f, 0.0f, 1.0f), self->origin - glm::vec3 (0.0f, 0.0f, 128.0f), G->TRUE_, self);
	// setorigin(self, trace_endpos + '0 0 0.5');
	bi::setorigin (self, G->trace_endpos + glm::vec3 (0.0f, 0.0f, 0.5f));
	// self.angles = '0 0 90' + self.angles_y * '0 1 0'; // on its side: the blade flat
	v0 = glm::vec3 (0.0f, 0.0f, 90.0f) + (self->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	self.set (&qfields::angles, v0);
	// setsize(self, '-1 -1 -0.5', '6.5 1 0.5');
	bi::setsize (self, glm::vec3 (-1.0f, -1.0f, -0.5f), glm::vec3 (6.5f, 1.0f, 0.5f));
	// self.classname = "vr_bayonet";
	self.set (&qfields::classname, qstr::vr_bayonet);
	// self.movetype = MOVETYPE_TOSS;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.solid = SOLID_NOT_BUT_TOUCHABLE;
	self.set (&qfields::solid, G->AID_LAVA_NAILS_);
	// self.flags = self.flags | FL_FORCEGRABBABLE | FL_EASYHANDTOUCH;
	self.set (&qfields::flags,
	          (float)((int)(float)((int)self->flags | (int)G->FL_FORCEGRABBABLE_) |
	                  (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// self.touch = forcegrabbable_touch; // thrown hard, it hurts what it hits as a thrown prop does
	self.set (&qfields::touch, G->forcegrabbable_touch);
	// self.handtouch = SUB_Null;         // nothing to take (VR_Carry_Setup keeps it as carry_use)
	self.set (&qfields::handtouch, G->SUB_Null);
	// self.throwhit = QVR_THROWHIT_HIT;
	self.set (&qfields::throwhit, G->TRUE_);
	// self.owner = world;
	self.set (&qfields::owner, G->world);
	// SetThrownWeaponDealDamage(self, FALSE);
	// wpnany (his VR note vrtesthall_2026-12-03_01-24-15: "a very basic makeshift dagger that deals lower damage"): a
	// thrown bayonet hurts as a thrown prop (VR_Carry_Throw, VR_Thrown_Damage: its props.txt throw_dmg, below the
	// dagger's), point first and sticking as the dagger (the engine's point from its attachment kind: vr_axestick.cpp
	// looseBlade)
	qc::SetThrownWeaponDealDamage (self, 1.0f);
	// SetThrownWeaponDisappearOnHit(self, FALSE);
	qc::SetThrownWeaponDisappearOnHit (self, G->cVR_OffHand);
	// VR_Carry_Setup(self); // carried, nudged, thrown; a rigid body (vr_rigid 1)
	qc::VR_Carry_Setup (self);
	// sysbayonet (B Embed 9/12): its own record (.weaponinst, a weapon record of no weapon): its id keys its blood (the
	// client's masks) and holds its heat (wi_heat); fitted on a gun it is kept there (.wi_attach_inst, vr_attach.cpp) and
	// comes back on it when taken off. One already set (taken off a gun) is kept.
	if (self->weaponinst == G->world)
	{
		self.set (&qfields::weaponinst, qc::WeaponInst_New (0.0f));
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Bayonet_Precache ()
{
	float* const qg = qcvm->globals;
	qc::VR_Bayonet_Precache ();
	QCPP_DONEG ();
}
void vr_bayonet ()
{
	float* const qg = qcvm->globals;
	qc::vr_bayonet (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
