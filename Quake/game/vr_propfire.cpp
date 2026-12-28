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
#include "vr/vr_weapon_ids.h"

namespace
{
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
	// (a gun with a bayonet: vr_attach.qc)
	return ((w != G->world) && (E (w)->weaponinst != G->world) && QCPP_SNE (E (w)->model, G->string_null)) &&
	       qbi::cvar_hget (G->cvarh_vr_embed_fire) && (qc::VR_Attach_EmbedFire (E (w)->model, E (w)->weaponinst) > 0.0f);
}

// vr_propfire.qc:30
Ent VR_PropFire_Held (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_Held);
	float t5 = F (77509); // (read before written on a path: the VM's slot)
	bool t0 = (xHand == qk::cVR_OffHand ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main) != qk::VR_HOLD_EMBED;
	if (!t0)
	{
		t5 = !(((E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f);
	}
	if (t0 || t5)
	{
		return G->world;
	}
	int w = xHand == qk::cVR_OffHand ? E (p)->vr_hold_ent_off.ofs () : E (p)->vr_hold_ent_main.ofs ();
	t0 = !qc::VR_Embed_HeldBy (Ent (w), p, xHand);
	if (!t0)
	{
		t5 = E (w)->vr_hold_handle;
		t5 = t5 != qc::VR_Embed_Bit (xHand);
	}
	// propbayonet: a hand that stabbed it in holding it anywhere but its grip (vr_hold_offgrip: VR_Embed_Try) never fires it
	if ((t0 || t5) || ((int)E (w)->vr_hold_offgrip & (int)qc::VR_Embed_Bit (xHand)) || !qc::VR_PropFire_Capable (Ent (w)))
	{
		return G->world;
	}
	return Ent (w);
}

// vr_propfire.qc:47
glm::vec3 VR_PropFire_Muzzle (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_Muzzle);
	glm::vec3 m = bi::weapondrawnpose (w, 0.0f, 6.0f);
	G->vr_pfire_dir = m - E (w)->origin;
	if (qbi::vlen (G->vr_pfire_dir) > 1.0f)
	{
		G->vr_pfire_dir = qbi::normalize (G->vr_pfire_dir);
		return m;
	}
	if (qvne (E (w)->vr_stick_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		G->vr_pfire_dir = qbi::normalize (E (w)->vr_stick_dir);
		return m;
	}
	bi::makevectors (E (w)->angles);
	G->vr_pfire_dir = G->v_forward;
	return m;
}

// vr_propfire.qc:77
void VR_PropFire_SetHandPlace (Ent xP, float xHand, glm::vec3 xPos, glm::vec3 xRot, glm::vec3 xShotRot, glm::vec3 xMuzzle)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_SetHandPlace);
	if (xHand == qk::cVR_OffHand)
	{
		xP.set (&qfields::offhandpos, xPos);
		xP.set (&qfields::offhandrot, xRot);
		xP.set (&qfields::offshotrot, xShotRot);
		xP.set (&qfields::offmuzzlepos, xMuzzle);
		return;
	}
	xP.set (&qfields::handpos, xPos);
	xP.set (&qfields::handrot, xRot);
	xP.set (&qfields::shotrot, xShotRot);
	xP.set (&qfields::muzzlepos, xMuzzle);
}

// vr_propfire.qc:98
void VR_PropFire_Begin (Ent self, Ent w, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_Begin);
	glm::vec3 ternary;
	int p = self.ofs ();
	int wp = QI (QF (qc::VRGetEntWeaponPtr (p, xHand)));
	int fp = QI (QF (qc::VRGetEntWeaponFlagsPtr (p, xHand)));
	G->vr_pfire_wid = (E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand));
	G->vr_pfire_flags = (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) +
	                    (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand));
	G->vr_pfire_inst = qc::VRGetEntWeaponInst (Ent (p), xHand);
	G->vr_pfire_pos = (self->handpos * float (xHand != qk::cVR_OffHand)) +
	                  (self->offhandpos * float (xHand == qk::cVR_OffHand));
	G->vr_pfire_rot = (self->handrot * float (xHand != qk::cVR_OffHand)) +
	                  (self->offhandrot * float (xHand == qk::cVR_OffHand));
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (p)->offshotrot;
	}
	else
	{
		ternary = E (p)->shotrot;
	}
	G->vr_pfire_shotrot = ternary;
	G->vr_pfire_muzzle = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                     (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	G->vr_pfire_wframe = (self->weaponframe * (xHand != qk::cVR_OffHand)) +
	                     (self->weaponframe2 * (xHand == qk::cVR_OffHand));
	// (embedghost: the hand's own model, put back by End)
	pfireModel.get ().hand[xHand == qk::cVR_OffHand ? 0 : 1] = xHand == qk::cVR_OffHand ? E (p)->weaponmodel2.id ()
	                                                                                    : E (p)->weaponmodel.id ();
	QCPP_STOREP (wp, QI (E (w)->weapon));
	QCPP_STOREP (fp, QI (E (w)->weaponflags));
	qc::VRSetEntWeaponInst (Ent (p), xHand, E (w)->weaponinst);
	qc::VRSetWeaponFrame (self, xHand, E (w)->frame);
	glm::vec3 m = qc::VR_PropFire_Muzzle (w);
	glm::vec3 a = bi::vectoangles (G->vr_pfire_dir);
	// (a view's pitch, as the hands')
	a.x = 0.0f - a.x;
	qc::VR_PropFire_SetHandPlace (Ent (p), xHand, E (w)->origin, a, a, m);
	G->vr_fire_prop = w;
}

// vr_propfire.qc:139
float VR_PropFire_Animates (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_Animates);
	return (E (w)->weapon != WID_NAILPISTOL) && (E (w)->weapon != WID_REVOLVER) && (E (w)->weapon != WID_CHAINSAW);
}

// vr_propfire.qc:145
Ent VR_PropFire_Released (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_Released);
	int w = xHand == qk::cVR_OffHand ? E (p)->vr_pfire_rel2.ofs () : E (p)->vr_pfire_rel.ofs ();
	int r = xHand == qk::cVR_OffHand ? E (p)->vr_pfire_relinst2.ofs () : E (p)->vr_pfire_relinst.ofs ();
	if (w == G->world.ofs ())
	{
		return G->world;
	}
	float t1 = r == G->world.ofs ();
	if ((QCPP_SEQ (E (w)->model, G->string_null) || t1 || (E (w)->weaponinst.ofs () != r) || (E (w)->frame == 0.0f) ||
	     !qc::VR_PropFire_Animates (Ent (w)) || (qc::VRGetEntWeaponInst (p, qk::cVR_MainHand).ofs () == r)) ||
	    qc::VRGetEntWeaponInst (p, qk::cVR_OffHand).ofs () == r ||
	    (qc::VR_PropFire_Held (p, (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand)).ofs () == w))
	{
		if (xHand == qk::cVR_OffHand)
		{
			p.set (&qfields::vr_pfire_rel2, G->world);
			p.set (&qfields::vr_pfire_relinst2, G->world);
			return G->world;
		}
		p.set (&qfields::vr_pfire_rel, G->world);
		p.set (&qfields::vr_pfire_relinst, G->world);
		return G->world;
	}
	return Ent (w);
}

// vr_propfire.qc:165
void VR_PropFire_End (Ent self, Ent w, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_End);
	int p = self.ofs ();
	if (xHand == qk::cVR_OffHand)
	{
		Ent (p).set (&qfields::vr_pfire_rel2, w);
		Ent (p).set (&qfields::vr_pfire_relinst2, E (w)->weaponinst);
		Ent (p).set (&qfields::vr_pfire_relfn2, E (p)->think2ArgFn);
	}
	else
	{
		Ent (p).set (&qfields::vr_pfire_rel, w);
		Ent (p).set (&qfields::vr_pfire_relinst, E (w)->weaponinst);
		Ent (p).set (&qfields::vr_pfire_relfn, E (p)->thinkArgFn);
	}
	G->vr_fire_prop = G->world;
	// (what the frame did to it stays with it: a super shotgun's spent shells, opened)
	w.set (&qfields::weaponflags,
	       (E (p)->weaponflags * (xHand != qk::cVR_OffHand)) + (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand)));
	// (and its frame: drawn on the prop)
	w.set (&qfields::frame,
	       (self->weaponframe * (xHand != qk::cVR_OffHand)) + (self->weaponframe2 * (xHand == qk::cVR_OffHand)));
	int t90 = qc::VRGetEntWeaponPtr (p, xHand);
	QCPP_STOREP (t90, QI (G->vr_pfire_wid));
	int t91 = qc::VRGetEntWeaponFlagsPtr (p, xHand);
	QCPP_STOREP (t91, QI (G->vr_pfire_flags));
	qc::VRSetEntWeaponInst (Ent (p), xHand, G->vr_pfire_inst);
	qc::VRSetWeaponFrame (self, xHand, G->vr_pfire_wframe);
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
	if (xHand == qk::cVR_OffHand)
	{
		Ent (p).set (&qfields::currentammo2, qc::WeaponIdToAmmoId (G->vr_pfire_wid, G->vr_pfire_flags));
	}
	else
	{
		Ent (p).set (&qfields::currentammo, qc::WeaponIdToAmmoId (G->vr_pfire_wid, G->vr_pfire_flags));
	}
	qc::updateAmmoCounters (self);
}

// vr_propfire.qc:196
void VR_PropFire_With (float xHand, game::Fn xFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_With);
	int ternary;
	if ((float)((int)E (G->self)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		float t0 = qc::VR_PropFire_Held (G->self, xHand).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = G->world.ofs ();
	}
	int w = ternary;
	if (w == G->world.ofs ())
	{
		QCALLD (xFn, xHand);
		return;
	}
	qc::VR_PropFire_Begin (game::self (), Ent (w), xHand);
	QCALLD (xFn, xHand);
	qc::VR_PropFire_End (game::self (), Ent (w), xHand);
}

// vr_propfire.qc:213
void VR_PropFire_Think (float xHand, game::Fn xFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_Think);
	float t0;
	int ternary, ternary_77504;
	if ((float)((int)E (G->self)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		t0 = qc::VR_PropFire_Held (G->self, xHand).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = G->world.ofs ();
	}
	int w = ternary;
	if ((w == G->world.ofs ()) && (float)((int)E (G->self)->flags & (int)qk::FL_CLIENT))
	{
		t0 = qc::VR_PropFire_Released (G->self, xHand).bits ();
		ternary_77504 = QI (t0);
	}
	else
	{
		ternary_77504 = G->world.ofs ();
	}
	int r = ternary_77504;
	if ((w != G->world.ofs ()) || (r == G->world.ofs ()))
	{
		qc::VR_PropFire_With (xHand, xFn);
		return;
	}
	if (xFn.num () != (xHand == qk::cVR_OffHand ? E (G->self)->vr_pfire_relfn2.num () : E (G->self)->vr_pfire_relfn.num ()))
	{
		Ent (r).set (&qfields::frame, 0.0f);
		// (forgotten: its frame 0)
		qc::VR_PropFire_Released (G->self, xHand);
		qc::VR_PropFire_With (xHand, xFn);
		return;
	}
	float b0 = E (G->self)->button0;
	float b3 = E (G->self)->button3;
	game::self ().set (&qfields::button0, 0.0f);
	game::self ().set (&qfields::button3, 0.0f);
	qc::VR_PropFire_Begin (game::self (), Ent (r), xHand);
	QCALLD (xFn, xHand);
	qc::VR_PropFire_End (game::self (), Ent (r), xHand);
	game::self ().set (&qfields::button0, b0);
	game::self ().set (&qfields::button3, b3);
	G->vr_pfire_settles = G->vr_pfire_settles + 1.0f;
	// (forgotten once at rest)
	qc::VR_PropFire_Released (G->self, xHand);
}

// vr_propfire.qc:248
float VR_PropFire_HudCounter (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_HudCounter);
	// (world while the hand has the prop on: not weaponless)
	int w = qc::VR_PropFire_Held (self, xHand).ofs ();
	if (w == G->world.ofs ())
	{
		return 0.0f;
	}
	int wp = QI (QF (qc::VRGetEntWeaponPtr (self.ofs (), xHand)));
	int fp = QI (QF (qc::VRGetEntWeaponFlagsPtr (self.ofs (), xHand)));
	float wid = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
	float flags = (self->weaponflags * (xHand != qk::cVR_OffHand)) + (self->weaponflags2 * (xHand == qk::cVR_OffHand));
	int inst = qc::VRGetEntWeaponInst (self, xHand).ofs ();
	float aid = qc::WeaponIdToAmmoId (E (w)->weapon, E (w)->weaponflags);
	QCPP_STOREP (wp, QI (E (w)->weapon));
	QCPP_STOREP (fp, QI (E (w)->weaponflags));
	qc::VRSetEntWeaponInst (self, xHand, E (w)->weaponinst);
	qc::updateAmmoCounter (self, xHand, aid);
	QCPP_STOREP (wp, QI (wid));
	QCPP_STOREP (fp, QI (flags));
	qc::VRSetEntWeaponInst (self, xHand, Ent (inst));
	if (xHand == qk::cVR_OffHand)
	{
		self.set (&qfields::currentammo2, aid);
		return 1.0f;
	}
	self.set (&qfields::currentammo, aid);
	return 1.0f;
}

// vr_propfire.qc:281
void VR_PropFire_HudFrame (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_HudFrame);
	int o = qc::VR_PropFire_Held (p, qk::cVR_OffHand).ofs ();
	int m = qc::VR_PropFire_Held (p, qk::cVR_MainHand).ofs ();
	float bits = (o != G->world.ofs () ? E (o)->weapon : 0.0f) + (256.0f * (m != G->world.ofs () ? E (m)->weapon : 0.0f));
	if (bits == E (p)->vr_pfire_hud)
	{
		return;
	}
	p.set (&qfields::vr_pfire_hud, bits);
	const SelfScope selfScope (p);
	float t90 = qc::VRGetCurrentAmmo (game::self (), qk::cVR_MainHand);
	game::self ().set (&qfields::currentammo, t90);
	float t91 = qc::VRGetCurrentAmmo (game::self (), qk::cVR_OffHand);
	game::self ().set (&qfields::currentammo2, t91);
	qc::updateAmmoCounters (game::self ());
}

// vr_propfire.qc:302
float VR_PropFire_Frame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropFire_Frame);
	int w = qc::VR_PropFire_Held (G->self, xHand).ofs ();
	if (w == G->world.ofs ())
	{
		return 0.0f;
	}
	float was = (E (G->self)->attack_finished * (xHand != qk::cVR_OffHand)) +
	            (E (G->self)->offhand_attack_finished * (xHand == qk::cVR_OffHand));
	qc::VR_PropFire_Begin (game::self (), Ent (w), xHand);
	// (as in the hand: the stream drawn, the spin, the refire, the trigger)
	qc::W_HandFireFrame (xHand, 1.0f);
	qc::VR_PropFire_End (game::self (), Ent (w), xHand);
	G->vr_pfire_frames = G->vr_pfire_frames + 1.0f;
	if (((E (G->self)->attack_finished * (xHand != qk::cVR_OffHand)) +
	     (E (G->self)->offhand_attack_finished * (xHand == qk::cVR_OffHand))) != was)
	{
		Ent (w).set (&qfields::vr_pfire_shot, G->time);
		G->vr_pfire_shots = G->vr_pfire_shots + 1.0f;
		if (qbi::cvar_hget (G->cvarh_vr_debug_axestick) != 0.0f)
		{
			bi::weapondrawnpose (Ent (w), 0.0f, 6.0f);
			bi::dprint (
			    bi::sprintf (qstr::propfire_s_fired_where_it_is, E (w)->netname.bits (), xHand, QV (OFS_RETURN), G->vr_pfire_dir));
		}
	}
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
