// vr_bayonet.cpp -- the game code of QuakeC's vr_bayonet.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_wpnholster.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles = 19;
constexpr int classname = 28;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int flags = 76;
constexpr int touch = 42;
constexpr int handtouch = 120;
constexpr int throwhit = 612;
constexpr int owner = 95;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int traceline = 15;
constexpr int setorigin = 3;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// vr_bayonet.qc:8
void VR_Bayonet_Precache ()
{
	QCPP_ENTERF(1539, 2);
	// precache_model("progs/bayonet.mdl");
	I(OFS_PARM0) = QSTR(55076, "progs/bayonet.mdl");
	QCPP_BUILTIN(139367, 1, 19); // precache_model
	// precache_model("progs/bayonet_mount.mdl"); // (bayomounts: drawn by the client on every gun a bayonet fits)
	I(OFS_PARM0) = QSTR(55077, "progs/bayonet_mount.mdl");
	QCPP_BUILTIN(139369, 1, 19); // precache_model
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED vr_bayonet (0.5 0.5 0.6) (-1 -1 -1) (7 1 1)
Quake VR: a bayonet lying loose (progs/bayonet.mdl): taken, swung and thrown as it is (a small knife; the toolgun's
Props, "Bayonet"). "angle": its yaw. It lies on its side on whatever is below its origin (within 128 units).
*/
// vr_bayonet.qc:18
void vr_bayonet ()
{
	QCPP_ENTERF(1540, 3);
	glm::vec3 v0;
	// setmodel(self, "progs/bayonet.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55076, "progs/bayonet.mdl"));
	// traceline(self.origin + '0 0 1', self.origin - '0 0 128', TRUE, self);
	QBUILTIN(qb::traceline, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 1.0f), E(G->self)->origin - glm::vec3(0.0f, 0.0f, 128.0f), G->TRUE_, G->self);
	// setorigin(self, trace_endpos + '0 0 0.5');
	QBUILTIN(qb::setorigin, G->self, G->trace_endpos + glm::vec3(0.0f, 0.0f, 0.5f));
	// self.angles = '0 0 90' + self.angles_y * '0 1 0'; // on its side: the blade flat
	v0 = glm::vec3(0.0f, 0.0f, 90.0f) + (E(G->self)->angles.y * glm::vec3(0.0f, 1.0f, 0.0f));
	QSETV3(G->self, fld::angles, 139390, v0);
	// setsize(self, '-1 -1 -0.5', '6.5 1 0.5');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-1.0f, -1.0f, -0.5f), glm::vec3(6.5f, 1.0f, 0.5f));
	// self.classname = "vr_bayonet";
	QSETI(G->self, fld::classname, 139396, QSTR(55084, "vr_bayonet"));
	// self.movetype = MOVETYPE_TOSS;
	QSETF(G->self, fld::movetype, 139398, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.solid = SOLID_NOT_BUT_TOUCHABLE;
	QSETF(G->self, fld::solid, 139400, G->AID_LAVA_NAILS_);
	// self.flags = self.flags | FL_FORCEGRABBABLE | FL_EASYHANDTOUCH;
	QSETF(G->self, fld::flags, 139405, (float)((int)(float)((int)E(G->self)->flags | (int)G->FL_FORCEGRABBABLE_) | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// self.touch = forcegrabbable_touch; // thrown hard, it hurts what it hits as a thrown prop does
	QSETI(G->self, fld::touch, 139407, G->forcegrabbable_touch);
	// self.handtouch = SUB_Null;         // nothing to take (VR_Carry_Setup keeps it as carry_use)
	QSETI(G->self, fld::handtouch, 139409, G->SUB_Null);
	// self.throwhit = QVR_THROWHIT_HIT;
	QSETF(G->self, fld::throwhit, 139411, G->TRUE_);
	// self.owner = world;
	QSETI(G->self, fld::owner, 139413, G->world);
	// SetThrownWeaponDealDamage(self, FALSE);
	qc::SetThrownWeaponDealDamage(G->self, G->cVR_OffHand);
	// SetThrownWeaponDisappearOnHit(self, FALSE);
	qc::SetThrownWeaponDisappearOnHit(G->self, G->cVR_OffHand);
	// VR_Carry_Setup(self); // carried, nudged, thrown; a rigid body (vr_rigid 1)
	qc::VR_Carry_Setup(G->self);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Bayonet_Precache ()
{
	float *const qg = qcvm->globals;
	qc::VR_Bayonet_Precache ();
	QCPP_DONEG();
}
void vr_bayonet ()
{
	float *const qg = qcvm->globals;
	qc::vr_bayonet ();
	QCPP_DONEG();
}
} // namespace qct
