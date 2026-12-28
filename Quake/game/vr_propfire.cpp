// vr_propfire.cpp -- the game code of QuakeC's vr_propfire.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_shared_world.hpp"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_propfire.h"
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
constexpr int VR_PropFire_Capable = 3770;
constexpr int VR_PropFire_Held = 3771;
constexpr int VR_PropFire_Muzzle = 3772;
constexpr int VR_PropFire_SetHandPlace = 3773;
constexpr int VR_PropFire_Begin = 3774;
constexpr int VR_PropFire_Animates = 3775;
constexpr int VR_PropFire_Released = 3776;
constexpr int VR_PropFire_End = 3777;
constexpr int VR_PropFire_With = 3778;
constexpr int VR_PropFire_Think = 3779;
constexpr int VR_PropFire_HudCounter = 3780;
constexpr int VR_PropFire_HudFrame = 3781;
constexpr int VR_PropFire_Frame = 3782;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm propfire_s_fired_where_it_is {58402}; // "propfire: %s fired where it is (hand %g, from %v along %v)\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;

// embedghost (his VR notes vrtesthall_2026-11-30_17-36-25, 17-43-51): the hand's own drawn model while a stuck gun's frame
// runs on it (Begin to End), per hand (0 off, 1 main). Whatever runs there may set the hand's model from the weapon it then
// has (VR_Reload_AmmoChanged's W_SetCurrentAmmo: the super shotgun broken open, a revolver's shells out, a magazine out):
// the stuck gun's model, left on the empty hand by End, drew a second gun in the hand (a ghost that could not fire, kept
// after letting go). End puts the hand's own back, as it does its weapon, flags, record and frame.
struct SavedModel
{
	int hand[2] {};
};
qvr::seat::SharedWorld<SavedModel, qvr::seat::Replication::Authoritative> pfireModel {"prop hand model"};
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_propfire.qc:22
float VR_PropFire_Capable (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_Capable);
	float t0;
	int t1 = I (83407); // (read before written on a path: the VM's slot)
	// return w != world && w.weaponinst != world && w.model != string_null && cvar_hget(cvarh_vr_embed_fire) &&
	t0 = w != G->world;
	if (QI (t0))
	{
		t1 = QI (E (w)->weaponinst != G->world);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (QCPP_SNE (E (w)->model, G->string_null));
	}
	t0 = (t0 && QF (t1)) && qbi::cvar_hget (G->cvarh_vr_embed_fire);
	if (QI (t0))
	{
		// VR_Attach_EmbedFire(w.model, w.weaponinst) > 0; // (a gun with a bayonet: vr_attach.qc)
		t1 = QI (qc::VR_Attach_EmbedFire (E (w)->model, E (w)->weaponinst) > 0.0f);
	}
	return t0 && QF (t1);
}

// vr_propfire.qc:30
Ent VR_PropFire_Held (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_Held);
	float t5 = F (77509); // (read before written on a path: the VM's slot)
	float ternary;
	int w, ternary_77503;
	bool t0;
	// if(VR_Hand_Kind(p, xHand) != VR_HOLD_EMBED || !VRIsHandWeaponless(p, xHand))
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (p)->vr_hold_kind_off;
	}
	else
	{
		ternary = E (p)->vr_hold_kind_main;
	}
	t0 = ternary != qk::VR_HOLD_EMBED;
	if (!t0)
	{
		t5 = !(((E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f);
	}
	if (t0 || t5)
	{
		// return world;
		return G->world;
	}
	// entity w = VR_Hand_BusyEnt(p, xHand);
	if (xHand == qk::cVR_OffHand)
	{
		ternary_77503 = E (p)->vr_hold_ent_off.ofs ();
	}
	else
	{
		ternary_77503 = E (p)->vr_hold_ent_main.ofs ();
	}
	w = ternary_77503;
	// if(!VR_Embed_HeldBy(w, p, xHand) || w.vr_hold_handle != VR_Embed_Bit(xHand) || !VR_PropFire_Capable(w))
	t0 = !qc::VR_Embed_HeldBy (Ent (w), p, xHand);
	if (!t0)
	{
		t5 = E (w)->vr_hold_handle;
		t5 = t5 != qc::VR_Embed_Bit (xHand);
	}
	// propbayonet: a hand that stabbed it in holding it anywhere but its grip (vr_hold_offgrip: VR_Embed_Try) never fires it
	if ((t0 || t5) || ((int)E (w)->vr_hold_offgrip & (int)qc::VR_Embed_Bit (xHand)) || !qc::VR_PropFire_Capable (Ent (w)))
	{
		// return world;
		return G->world;
	}
	// return w;
	return Ent (w);
}

// vr_propfire.qc:47
glm::vec3 VR_PropFire_Muzzle (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_Muzzle);
	glm::vec3 m;
	bool t0;
	// vector m = weapondrawnpose(w, 0, 6);
	m = bi::weapondrawnpose (w, 0.0f, 6.0f);
	// vr_pfire_dir = m - w.origin;
	G->vr_pfire_dir = m - E (w)->origin;
	// if(vlen(vr_pfire_dir) > 1)
	t0 = qbi::vlen (G->vr_pfire_dir) > 1.0f;
	if (t0)
	{
		// vr_pfire_dir = normalize(vr_pfire_dir);
		G->vr_pfire_dir = qbi::normalize (G->vr_pfire_dir);
		// return m;
		return m;
	}
	// else if(w.vr_stick_dir != '0 0 0')
	if (qvne (E (w)->vr_stick_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// vr_pfire_dir = normalize(w.vr_stick_dir);
		G->vr_pfire_dir = qbi::normalize (E (w)->vr_stick_dir);
		// return m;
		return m;
	}
	// makevectors(w.angles);
	bi::makevectors (E (w)->angles);
	// vr_pfire_dir = v_forward;
	G->vr_pfire_dir = G->v_forward;
	// return m;
	return m;
}

// vr_propfire.qc:77
void VR_PropFire_SetHandPlace (Ent xP, float xHand, glm::vec3 xPos, glm::vec3 xRot, glm::vec3 xShotRot, glm::vec3 xMuzzle)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_SetHandPlace);
	// if(xHand == cVR_OffHand)
	if (xHand == qk::cVR_OffHand)
	{
		// xP.offhandpos = xPos;
		xP.set (&qfields::offhandpos, xPos);
		// xP.offhandrot = xRot;
		xP.set (&qfields::offhandrot, xRot);
		// xP.offshotrot = xShotRot;
		xP.set (&qfields::offshotrot, xShotRot);
		// xP.offmuzzlepos = xMuzzle;
		xP.set (&qfields::offmuzzlepos, xMuzzle);
		// };
		return;
	}
	// xP.handpos = xPos;
	xP.set (&qfields::handpos, xPos);
	// xP.handrot = xRot;
	xP.set (&qfields::handrot, xRot);
	// xP.shotrot = xShotRot;
	xP.set (&qfields::shotrot, xShotRot);
	// xP.muzzlepos = xMuzzle;
	xP.set (&qfields::muzzlepos, xMuzzle);
	// };
}

// vr_propfire.qc:98
void VR_PropFire_Begin (Ent self, Ent w, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_Begin);
	int p, wp, fp;
	glm::vec3 ternary, m, a;
	// entity p = self;
	p = self.ofs ();
	// float* wp = VRGetEntWeaponPtr(p, xHand);
	wp = QI (QF (qc::VRGetEntWeaponPtr (p, xHand)));
	// float* fp = VRGetEntWeaponFlagsPtr(p, xHand);
	fp = QI (QF (qc::VRGetEntWeaponFlagsPtr (p, xHand)));
	// vr_pfire_wid = VRGetEntWeapon(p, xHand);
	G->vr_pfire_wid = (E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand));
	// vr_pfire_flags = VRGetEntWeaponFlags(p, xHand);
	G->vr_pfire_flags = (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) +
	                    (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand));
	// vr_pfire_inst = VRGetEntWeaponInst(p, xHand);
	G->vr_pfire_inst = qc::VRGetEntWeaponInst (Ent (p), xHand);
	// vr_pfire_pos = VRGetHandPos(xHand);
	G->vr_pfire_pos = (self->handpos * float (xHand != qk::cVR_OffHand)) +
	                  (self->offhandpos * float (xHand == qk::cVR_OffHand));
	// vr_pfire_rot = VRGetHandRot(xHand);
	G->vr_pfire_rot = (self->handrot * float (xHand != qk::cVR_OffHand)) +
	                  (self->offhandrot * float (xHand == qk::cVR_OffHand));
	// vr_pfire_shotrot = xHand == cVR_OffHand ? p.offshotrot : p.shotrot;
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (p)->offshotrot;
	}
	else
	{
		ternary = E (p)->shotrot;
	}
	G->vr_pfire_shotrot = ternary;
	// vr_pfire_muzzle = VRGetMuzzlePos(xHand);
	G->vr_pfire_muzzle = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                     (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	// vr_pfire_wframe = VRGetWeaponFrame(xHand);
	G->vr_pfire_wframe = (self->weaponframe * (xHand != qk::cVR_OffHand)) +
	                     (self->weaponframe2 * (xHand == qk::cVR_OffHand));
	// (embedghost: the hand's own model, put back by End)
	pfireModel.get ().hand[xHand == qk::cVR_OffHand ? 0 : 1] = xHand == qk::cVR_OffHand ? E (p)->weaponmodel2.id ()
	                                                                                    : E (p)->weaponmodel.id ();
	// *wp = w.weapon;
	QCPP_STOREP (wp, QI (E (w)->weapon));
	// *fp = w.weaponflags;
	QCPP_STOREP (fp, QI (E (w)->weaponflags));
	// VRSetEntWeaponInst(p, xHand, w.weaponinst);
	qc::VRSetEntWeaponInst (Ent (p), xHand, E (w)->weaponinst);
	// VRSetWeaponFrame(xHand, w.frame);
	qc::VRSetWeaponFrame (self, xHand, E (w)->frame);
	// vector m = VR_PropFire_Muzzle(w);
	m = qc::VR_PropFire_Muzzle (w);
	// vector a = vectoangles(vr_pfire_dir);
	a = bi::vectoangles (G->vr_pfire_dir);
	// a_x = -a_x; // (a view's pitch, as the hands')
	a.x = 0.0f - a.x;
	// VR_PropFire_SetHandPlace(p, xHand, w.origin, a, a, m);
	qc::VR_PropFire_SetHandPlace (Ent (p), xHand, E (w)->origin, a, a, m);
	// vr_fire_prop = w;
	G->vr_fire_prop = w;
	// };
}

// vr_propfire.qc:139
float VR_PropFire_Animates (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_Animates);
	float t1 = F (83472); // (read before written on a path: the VM's slot)
	float t0;
	// return w.weapon != WID_NAILPISTOL && w.weapon != WID_REVOLVER && w.weapon != WID_CHAINSAW;
	t0 = E (w)->weapon != 29.0f;
	if (QI (t0))
	{
		t1 = E (w)->weapon != 31.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (w)->weapon != 14.0f;
	}
	return t0 && t1;
}

// vr_propfire.qc:145
Ent VR_PropFire_Released (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_Released);
	float t3 = F (83474); // (read before written on a path: the VM's slot)
	float t0, t1;
	int w, ternary, r, ternary_77504;
	// entity w = xHand == cVR_OffHand ? p.vr_pfire_rel2 : p.vr_pfire_rel;
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (p)->vr_pfire_rel2.ofs ();
	}
	else
	{
		ternary = E (p)->vr_pfire_rel.ofs ();
	}
	w = ternary;
	// entity r = xHand == cVR_OffHand ? p.vr_pfire_relinst2 : p.vr_pfire_relinst;
	if (xHand == qk::cVR_OffHand)
	{
		ternary_77504 = E (p)->vr_pfire_relinst2.ofs ();
	}
	else
	{
		ternary_77504 = E (p)->vr_pfire_relinst.ofs ();
	}
	r = ternary_77504;
	// if(w == world)
	if (w == G->world.ofs ())
	{
		// return world;
		return G->world;
	}
	// if(w.model == string_null || r == world || w.weaponinst != r || w.frame == 0 || !VR_PropFire_Animates(w) ||
	t1 = r == G->world.ofs ();
	t0 = QCPP_SEQ (E (w)->model, G->string_null) || t1;
	if (!QI (t0))
	{
		t1 = E (w)->weaponinst.ofs () != r;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (w)->frame == 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_PropFire_Animates (Ent (w));
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// VRGetEntWeaponInst(p, cVR_MainHand) == r || VRGetEntWeaponInst(p, cVR_OffHand) == r ||
		t1 = qc::VRGetEntWeaponInst (p, qk::cVR_MainHand).ofs () == r;
	}
	t0 = (t0 || t1) || qc::VRGetEntWeaponInst (p, qk::cVR_OffHand).ofs () == r;
	if (!QI (t0))
	{
		// VR_PropFire_Held(p, VRGetOtherHand(xHand)) == w)
		t3 = qc::VR_PropFire_Held (p, (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand)).ofs () == w;
	}
	if (t0 || t3)
	{
		// if(xHand == cVR_OffHand) { p.vr_pfire_rel2 = world; p.vr_pfire_relinst2 = world; }
		if (xHand == qk::cVR_OffHand)
		{
			p.set (&qfields::vr_pfire_rel2, G->world);
			p.set (&qfields::vr_pfire_relinst2, G->world);
			// return world;
			return G->world;
		}
		// else                     { p.vr_pfire_rel = world; p.vr_pfire_relinst = world; }
		p.set (&qfields::vr_pfire_rel, G->world);
		p.set (&qfields::vr_pfire_relinst, G->world);
		// return world;
		return G->world;
	}
	// return w;
	return Ent (w);
}

// vr_propfire.qc:165
void VR_PropFire_End (Ent self, Ent w, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_End);
	float t6, t10;
	int p;
	// entity p = self;
	p = self.ofs ();
	// if(xHand == cVR_OffHand) { p.vr_pfire_rel2 = w; p.vr_pfire_relinst2 = w.weaponinst; p.vr_pfire_relfn2 = p.think2ArgFn; }
	if (xHand == qk::cVR_OffHand)
	{
		Ent (p).set (&qfields::vr_pfire_rel2, w);
		Ent (p).set (&qfields::vr_pfire_relinst2, E (w)->weaponinst);
		Ent (p).set (&qfields::vr_pfire_relfn2, E (p)->think2ArgFn);
		// else                     { p.vr_pfire_rel = w; p.vr_pfire_relinst = w.weaponinst; p.vr_pfire_relfn = p.thinkArgFn; }
	}
	else
	{
		Ent (p).set (&qfields::vr_pfire_rel, w);
		Ent (p).set (&qfields::vr_pfire_relinst, E (w)->weaponinst);
		Ent (p).set (&qfields::vr_pfire_relfn, E (p)->thinkArgFn);
		// vr_fire_prop = world;
	}
	G->vr_fire_prop = G->world;
	// w.weaponflags = VRGetEntWeaponFlags(p, xHand); // (what the frame did to it stays with it: a super shotgun's spent shells, opened)
	t6 = (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand));
	w.set (&qfields::weaponflags, t6);
	// w.frame = VRGetWeaponFrame(xHand);             // (and its frame: drawn on the prop)
	t10 = (self->weaponframe * (xHand != qk::cVR_OffHand)) + (self->weaponframe2 * (xHand == qk::cVR_OffHand));
	w.set (&qfields::frame, t10);
	// *VRGetEntWeaponPtr(p, xHand) = vr_pfire_wid;
	I (OFS_RETURN) = qc::VRGetEntWeaponPtr (p, xHand);
	QCPP_STOREP (I (OFS_RETURN), QI (G->vr_pfire_wid));
	// *VRGetEntWeaponFlagsPtr(p, xHand) = vr_pfire_flags;
	I (OFS_RETURN) = qc::VRGetEntWeaponFlagsPtr (p, xHand);
	QCPP_STOREP (I (OFS_RETURN), QI (G->vr_pfire_flags));
	// VRSetEntWeaponInst(p, xHand, vr_pfire_inst);
	qc::VRSetEntWeaponInst (Ent (p), xHand, G->vr_pfire_inst);
	// VRSetWeaponFrame(xHand, vr_pfire_wframe);
	qc::VRSetWeaponFrame (self, xHand, G->vr_pfire_wframe);
	// VR_PropFire_SetHandPlace(p, xHand, vr_pfire_pos, vr_pfire_rot, vr_pfire_shotrot, vr_pfire_muzzle);
	qc::VR_PropFire_SetHandPlace (Ent (p), xHand, G->vr_pfire_pos, G->vr_pfire_rot, G->vr_pfire_shotrot, G->vr_pfire_muzzle);
	// (embedghost: the hand's own model back, never the stuck gun's: Begin's note)
	if (xHand == qk::cVR_OffHand)
	{
		Ent (p).set (&qfields::weaponmodel2, game::Str (pfireModel.get ().hand[0]));
	}
	else
	{
		Ent (p).set (&qfields::weaponmodel, game::Str (pfireModel.get ().hand[1]));
	}
	// if(xHand == cVR_OffHand)
	if (xHand == qk::cVR_OffHand)
	{
		// p.currentammo2 = WeaponIdToAmmoId(vr_pfire_wid, vr_pfire_flags);
		Ent (p).set (&qfields::currentammo2, qc::WeaponIdToAmmoId (G->vr_pfire_wid, G->vr_pfire_flags));
		// else
		// p.currentammo = WeaponIdToAmmoId(vr_pfire_wid, vr_pfire_flags);
	}
	else
	{
		Ent (p).set (&qfields::currentammo, qc::WeaponIdToAmmoId (G->vr_pfire_wid, G->vr_pfire_flags));
		// updateAmmoCounters();
	}
	qc::updateAmmoCounters (self);
	// };
}

// vr_propfire.qc:196
void VR_PropFire_With (float xHand, game::Fn xFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_With);
	float t0;
	int w, ternary;
	// entity w = (self.flags & FL_CLIENT) ? VR_PropFire_Held(self, xHand) : world;
	if ((float)((int)E (G->self)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		t0 = qc::VR_PropFire_Held (G->self, xHand).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = G->world.ofs ();
	}
	w = ternary;
	// if(w == world)
	if (w == G->world.ofs ())
	{
		// xFn(xHand);
		QCALLD (xFn, xHand);
		// return;
		return;
	}
	// VR_PropFire_Begin(w, xHand);
	qc::VR_PropFire_Begin (game::self (), Ent (w), xHand);
	// xFn(xHand);
	QCALLD (xFn, xHand);
	// VR_PropFire_End(w, xHand);
	qc::VR_PropFire_End (game::self (), Ent (w), xHand);
	// };
}

// vr_propfire.qc:213
void VR_PropFire_Think (float xHand, game::Fn xFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_Think);
	float t1 = F (83482); // (read before written on a path: the VM's slot)
	float b0, b3, t0;
	int w, ternary, r, ternary_77504, ternary_77505;
	// entity w = (self.flags & FL_CLIENT) ? VR_PropFire_Held(self, xHand) : world;
	if ((float)((int)E (G->self)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		t0 = qc::VR_PropFire_Held (G->self, xHand).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = G->world.ofs ();
	}
	w = ternary;
	// entity r = (w == world && (self.flags & FL_CLIENT)) ? VR_PropFire_Released(self, xHand) : world;
	t0 = w == G->world.ofs ();
	if (QI (t0))
	{
		t1 = (float)((int)E (G->self)->flags & (int)qk::FL_CLIENT);
	}
	if (t0 && t1)
	{
		t0 = qc::VR_PropFire_Released (G->self, xHand).bits ();
		ternary_77504 = QI (t0);
	}
	else
	{
		ternary_77504 = G->world.ofs ();
	}
	r = ternary_77504;
	// if(w != world || r == world)
	if ((w != G->world.ofs ()) || (r == G->world.ofs ()))
	{
		// VR_PropFire_With(xHand, xFn);
		qc::VR_PropFire_With (xHand, xFn);
		// return;
		return;
	}
	// if(xFn != (xHand == cVR_OffHand ? self.vr_pfire_relfn2 : self.vr_pfire_relfn))
	if (xHand == qk::cVR_OffHand)
	{
		ternary_77505 = E (G->self)->vr_pfire_relfn2.num ();
	}
	else
	{
		ternary_77505 = E (G->self)->vr_pfire_relfn.num ();
	}
	if (xFn.num () != ternary_77505)
	{
		// r.frame = 0;
		Ent (r).set (&qfields::frame, 0.0f);
		// VR_PropFire_Released(self, xHand); // (forgotten: its frame 0)
		qc::VR_PropFire_Released (G->self, xHand);
		// VR_PropFire_With(xHand, xFn);
		qc::VR_PropFire_With (xHand, xFn);
		// return;
		return;
	}
	// float b0 = self.button0;
	b0 = E (G->self)->button0;
	// float b3 = self.button3;
	b3 = E (G->self)->button3;
	// self.button0 = 0;
	game::self ().set (&qfields::button0, 0.0f);
	// self.button3 = 0;
	game::self ().set (&qfields::button3, 0.0f);
	// VR_PropFire_Begin(r, xHand);
	qc::VR_PropFire_Begin (game::self (), Ent (r), xHand);
	// xFn(xHand);
	QCALLD (xFn, xHand);
	// VR_PropFire_End(r, xHand);
	qc::VR_PropFire_End (game::self (), Ent (r), xHand);
	// self.button0 = b0;
	game::self ().set (&qfields::button0, b0);
	// self.button3 = b3;
	game::self ().set (&qfields::button3, b3);
	// vr_pfire_settles++;
	G->vr_pfire_settles = G->vr_pfire_settles + 1.0f;
	// VR_PropFire_Released(self, xHand); // (forgotten once at rest)
	qc::VR_PropFire_Released (G->self, xHand);
	// };
}

// vr_propfire.qc:248
float VR_PropFire_HudCounter (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_HudCounter);
	float wid, flags, aid;
	int w, wp, fp, inst;
	// entity w = VR_PropFire_Held(self, xHand); // (world while the hand has the prop on: not weaponless)
	w = qc::VR_PropFire_Held (self, xHand).ofs ();
	// if(w == world)
	if (w == G->world.ofs ())
	{
		// return FALSE;
		return 0.0f;
	}
	// float* wp = VRGetEntWeaponPtr(self, xHand);
	wp = QI (QF (qc::VRGetEntWeaponPtr (self.ofs (), xHand)));
	// float* fp = VRGetEntWeaponFlagsPtr(self, xHand);
	fp = QI (QF (qc::VRGetEntWeaponFlagsPtr (self.ofs (), xHand)));
	// float wid = VRGetEntWeapon(self, xHand);
	wid = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
	// float flags = VRGetEntWeaponFlags(self, xHand);
	flags = (self->weaponflags * (xHand != qk::cVR_OffHand)) + (self->weaponflags2 * (xHand == qk::cVR_OffHand));
	// entity inst = VRGetEntWeaponInst(self, xHand);
	inst = qc::VRGetEntWeaponInst (self, xHand).ofs ();
	// float aid = WeaponIdToAmmoId(w.weapon, w.weaponflags);
	aid = qc::WeaponIdToAmmoId (E (w)->weapon, E (w)->weaponflags);
	// *wp = w.weapon;
	QCPP_STOREP (wp, QI (E (w)->weapon));
	// *fp = w.weaponflags;
	QCPP_STOREP (fp, QI (E (w)->weaponflags));
	// VRSetEntWeaponInst(self, xHand, w.weaponinst);
	qc::VRSetEntWeaponInst (self, xHand, E (w)->weaponinst);
	// updateAmmoCounter(xHand, aid);
	qc::updateAmmoCounter (self, xHand, aid);
	// *wp = wid;
	QCPP_STOREP (wp, QI (wid));
	// *fp = flags;
	QCPP_STOREP (fp, QI (flags));
	// VRSetEntWeaponInst(self, xHand, inst);
	qc::VRSetEntWeaponInst (self, xHand, Ent (inst));
	// if(xHand == cVR_OffHand)
	if (xHand == qk::cVR_OffHand)
	{
		// self.currentammo2 = aid;
		self.set (&qfields::currentammo2, aid);
		// return TRUE;
		return 1.0f;
	}
	// self.currentammo = aid;
	self.set (&qfields::currentammo, aid);
	// return TRUE;
	return 1.0f;
}

// vr_propfire.qc:281
void VR_PropFire_HudFrame (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_HudFrame);
	float bits, ternary, ternary_77504;
	int o, m;
	// entity o = VR_PropFire_Held(p, cVR_OffHand);
	o = qc::VR_PropFire_Held (p, qk::cVR_OffHand).ofs ();
	// entity m = VR_PropFire_Held(p, cVR_MainHand);
	m = qc::VR_PropFire_Held (p, qk::cVR_MainHand).ofs ();
	// float bits = (o != world ? o.weapon : 0) + 256 * (m != world ? m.weapon : 0);
	if (o != G->world.ofs ())
	{
		ternary = E (o)->weapon;
	}
	else
	{
		ternary = 0.0f;
	}
	if (m != G->world.ofs ())
	{
		ternary_77504 = E (m)->weapon;
	}
	else
	{
		ternary_77504 = 0.0f;
	}
	bits = ternary + (256.0f * ternary_77504);
	// if(bits == p.vr_pfire_hud)
	if (bits == E (p)->vr_pfire_hud)
	{
		// return;
		return;
	}
	// p.vr_pfire_hud = bits;
	p.set (&qfields::vr_pfire_hud, bits);
	// entity oldSelf = self;
	// self = p;
	const SelfScope selfScope (p);
	// self.currentammo = VRGetCurrentAmmo(cVR_MainHand);
	F (OFS_RETURN) = qc::VRGetCurrentAmmo (game::self (), qk::cVR_MainHand);
	game::self ().set (&qfields::currentammo, F (OFS_RETURN));
	// self.currentammo2 = VRGetCurrentAmmo(cVR_OffHand);
	F (OFS_RETURN) = qc::VRGetCurrentAmmo (game::self (), qk::cVR_OffHand);
	game::self ().set (&qfields::currentammo2, F (OFS_RETURN));
	// updateAmmoCounters();
	qc::updateAmmoCounters (game::self ());
	// self = oldSelf;
	// };
}

// vr_propfire.qc:302
float VR_PropFire_Frame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_Frame);
	float was, t8;
	int w;
	// entity w = VR_PropFire_Held(self, xHand);
	w = qc::VR_PropFire_Held (G->self, xHand).ofs ();
	// if(w == world)
	if (w == G->world.ofs ())
	{
		// return FALSE;
		return 0.0f;
	}
	// float was = VRGetAttackFinished(xHand);
	was = (E (G->self)->attack_finished * (xHand != qk::cVR_OffHand)) +
	      (E (G->self)->offhand_attack_finished * (xHand == qk::cVR_OffHand));
	// VR_PropFire_Begin(w, xHand);
	qc::VR_PropFire_Begin (game::self (), Ent (w), xHand);
	// W_HandFireFrame(xHand, TRUE); // (as in the hand: the stream drawn, the spin, the refire, the trigger)
	qc::W_HandFireFrame (xHand, 1.0f);
	// VR_PropFire_End(w, xHand);
	qc::VR_PropFire_End (game::self (), Ent (w), xHand);
	// vr_pfire_frames++;
	G->vr_pfire_frames = G->vr_pfire_frames + 1.0f;
	// if(VRGetAttackFinished(xHand) != was)
	if (((E (G->self)->attack_finished * (xHand != qk::cVR_OffHand)) +
	     (E (G->self)->offhand_attack_finished * (xHand == qk::cVR_OffHand))) != was)
	{
		// w.vr_pfire_shot = time;
		Ent (w).set (&qfields::vr_pfire_shot, G->time);
		// vr_pfire_shots++;
		G->vr_pfire_shots = G->vr_pfire_shots + 1.0f;
		// if(cvar_hget(cvarh_vr_debug_axestick))
		t8 = qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f;
		if (QI (t8))
		{
			// weapondrawnpose(w, 0, 6), vr_pfire_dir));
			bi::weapondrawnpose (Ent (w), 0.0f, 6.0f);
			bi::dprint (
			    bi::sprintf (qstr::propfire_s_fired_where_it_is, E (w)->netname.bits (), xHand, QV (OFS_RETURN), G->vr_pfire_dir));
		}
		// return TRUE;
	}
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_PropFire_Capable ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PropFire_Capable (Ent (I (OFS_PARM0)));
}
void VR_PropFire_Held ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_PropFire_Held (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void VR_PropFire_Muzzle ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_PropFire_Muzzle (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_PropFire_SetHandPlace ()
{
	float* const qg = qcvm->globals;
	qc::VR_PropFire_SetHandPlace (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3), QV (OFS_PARM4), QV (OFS_PARM5));
	QCPP_DONEG ();
}
void VR_PropFire_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_PropFire_Begin (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_PropFire_Animates ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PropFire_Animates (Ent (I (OFS_PARM0)));
}
void VR_PropFire_Released ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_PropFire_Released (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void VR_PropFire_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_PropFire_End (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_PropFire_With ()
{
	float* const qg = qcvm->globals;
	qc::VR_PropFire_With (F (OFS_PARM0), game::Fn (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_PropFire_Think ()
{
	float* const qg = qcvm->globals;
	qc::VR_PropFire_Think (F (OFS_PARM0), game::Fn (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_PropFire_HudCounter ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PropFire_HudCounter (game::self (), F (OFS_PARM0));
}
void VR_PropFire_HudFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_PropFire_HudFrame (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PropFire_Frame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PropFire_Frame (F (OFS_PARM0));
}
} // namespace qct
