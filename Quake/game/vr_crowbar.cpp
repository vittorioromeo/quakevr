// vr_crowbar.cpp -- the game code of QuakeC's vr_crowbar.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_crowbar.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Crowbar_Precache = 3556;
constexpr int VR_Crowbar_Spawn = 3557;
constexpr int VR_Crowbar_OnCrate = 3558;
constexpr int weapon_crowbar = 3559;
constexpr int W_CrowbarMelee = 3560;
constexpr int VR_Crowbar_TakeNearest = 3561;
constexpr int VR_Crowbar_Report = 3562;
constexpr int VR_Crowbar_SpawnAhead = 3563;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm crowbar_dropped_at_v_nl {58130}; // "crowbar: dropped at %v\n"
constexpr game::StrImm crowbar_in_the_main_hand_s {58127}; // "crowbar: in the main hand %s, in the off hand %s\n"
constexpr game::StrImm crowbar_lying_at_v_g_units {58126}; // "crowbar: lying at %v, %g units away\n"
constexpr game::StrImm crowbar_none_lying_within_1000_units {58124}; // "crowbar: none lying within 1000 units, or no empty hand\n"
constexpr game::StrImm crowbar_taking_the_one_g_units {58125}; // "crowbar: taking the one %g units away into the %s hand\n"
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm no {58129}; // "no"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm progs_v_crowbar_mdl {54135}; // "progs/v_crowbar.mdl"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_crowbar_hit1_wav {58119}; // "vr/crowbar_hit1.wav"
constexpr game::StrImm vr_crowbar_hit2_wav {58120}; // "vr/crowbar_hit2.wav"
constexpr game::StrImm vr_crowbar_hit3_wav {58121}; // "vr/crowbar_hit3.wav"
constexpr game::StrImm vr_crowbar_wall1_wav {58122}; // "vr/crowbar_wall1.wav"
constexpr game::StrImm vr_crowbar_wall2_wav {58123}; // "vr/crowbar_wall2.wav"
constexpr game::StrImm yes {58128}; // "yes"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_crowbar.qc:18
void VR_Crowbar_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crowbar_Precache);
	bi::precache_model (qstr::progs_v_crowbar_mdl);
	// a blow landing on something that bleeds (Misc/quakevr/make_sounds.py)
	bi::precache_sound (qstr::vr_crowbar_hit1_wav);
	bi::precache_sound (qstr::vr_crowbar_hit2_wav);
	bi::precache_sound (qstr::vr_crowbar_hit3_wav);
	// on a wall: steel ringing on stone
	bi::precache_sound (qstr::vr_crowbar_wall1_wav);
	bi::precache_sound (qstr::vr_crowbar_wall2_wav);
}

// vr_crowbar.qc:31
Ent VR_Crowbar_Spawn (Ent xFrom, glm::vec3 xOrg, glm::vec3 xAngles, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crowbar_Spawn);
	if (qveq (xAngles, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		xAngles = qc::randomVec (180.0f);
	}
	// return CreateThrownWeapon(xFrom, WID_CROWBAR, 0 /* weaponflags ./, WeaponInst_New(0),
	float t0 = qc::WeaponInst_New (0.0f).bits ();
	// WeaponIdToThrowDamage(WID_CROWBAR));
	glm::vec3 ternary = qveq (xVel, glm::vec3 (0.0f, 0.0f, 0.0f)) ? glm::vec3 (0.0f, 0.0f, 0.0f) : qc::randomVec (60.0f);
	float t90 = qc::WeaponIdToThrowDamage (17.0f);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = t90;
	return Ent (QCALLI (qc::CreateThrownWeapon, xFrom, 17.0f, 0.0f, t0, xOrg, xAngles, xVel, ternary));
}

// vr_crowbar.qc:48
void VR_Crowbar_OnCrate (Ent xCrate, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crowbar_OnCrate);
	bi::cratecrowbar (i);
	if (!QI ((float)((int)F (OFS_RETURN) & (int)qk::CRATETOP_CROWBAR)))
	{
		return;
	}
	int c = qc::VR_Crowbar_Spawn (xCrate, E (xCrate)->origin, glm::vec3 (0.0f, 0.0f, 90.0f), glm::vec3 (0.0f, 0.0f, 0.0f))
	            .ofs ();
	if (!QI (bi::cratecrowbarput (Ent (c), i, qk::CRATETOP_CROWBAR)))
	{
		bi::remove (Ent (c));
	}
}

/*QUAKED weapon_crowbar (0 .5 .8) (-16 -16 0) (16 16 32)
A crowbar lying ready to be picked up (Quake VR): a melee weapon, one hand or two. It falls from its origin and
settles on the floor. "angle" or "angles": how it lies (none: any way).
*/
// vr_crowbar.qc:65
void weapon_crowbar (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::weapon_crowbar);
	QSETV (OFS_PARM1, self->origin);
	QSETV (OFS_PARM2, self->angles);
	I (OFS_PARM0) = self.ofs ();
	QSETV (OFS_PARM3, glm::vec3 (0.0f, 0.0f, 0.0f));
	QCPP_CALL (242282, 4, game::entry<qc::VR_Crowbar_Spawn>);
	bi::remove (self);
}

// vr_crowbar.qc:73
void W_CrowbarMelee (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_CrowbarMelee);
	float xdmg = qc::VRMeleeDmg (game::self (), xHand, qbi::cvar_hget (G->cvarh_vr_crowbar_damage));
	if (!QI (qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 22.0f, 30.0f)))
	{
		return;
	}
	glm::vec3 org = G->trace_endpos - (G->v_forward * 4.0f);
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		// (T_Damage may trace: an explosive box blowing up)
		int victim = G->trace_ent.ofs ();
		qc::VR_DamageCredit_SetWeapon (G->self, WID_CROWBAR);
		if (qc::T_Damage_VRMelee (G->trace_ent, G->self, G->self, xdmg) != 0.0f)
		{
			qc::VR_HitBloodSplash (Ent (victim), org, xdmg);
		}
		if (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
		     (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
		{
			qc::VRMeleeHapticByHand (game::self (), xHand);
			float k = qbi::min_ (qk::VR_CROWBAR_HIT_SOUNDS, 1.0f + qbi::floor (qbi::random () * qk::VR_CROWBAR_HIT_SOUNDS));
			int s = k == 1.0f ? qstr::vr_crowbar_hit1_wav.id ()
			                  : (k == 2.0f ? qstr::vr_crowbar_hit2_wav.id () : qstr::vr_crowbar_hit3_wav.id ());
			float t7 = (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand));
			int t91 = qc::VR_Melee_HitSoundOn (game::self (), Ent (victim), game::Str (s), 1.0f).id ();
			qc::VR_SoundVaried (G->self, t7, game::Str (t91), 1.0f, qk::ATTN_NORM);
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
		}
		return;
	}
	qc::VR_Melee_WallMark (game::self (), xHand, xdmg, 1.0f);
	if (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
	     (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
	{
		qc::VRMeleeHapticByHand (game::self (), xHand);
		float t13 = (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand));
		qc::sound (G->self,
		           t13,
		           game::Str (qbi::random () < 0.5f ? qstr::vr_crowbar_wall1_wav.id () : qstr::vr_crowbar_wall2_wav.id ()),
		           1.0f,
		           qk::ATTN_NORM);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
	}
	bi::particle2 (org, G->trace_plane_normal * 60.0f, qk::QVR_PARTICLE_PRESET_SPARKS, 10.0f);
}

// vr_crowbar.qc:114
void VR_Crowbar_TakeNearest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crowbar_TakeNearest);
	float t1 = F (82968); // (read before written on a path: the VM's slot)
	int best = G->world.ofs ();
	float bestDist = 1000.0f;
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && e)
	{
		float t0 = E (e)->weapon == WID_CROWBAR;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (e)->origin - E (G->self)->origin) < bestDist;
		}
		if (t0 && t1)
		{
			best = e;
			bestDist = qbi::vlen (E (e)->origin - E (G->self)->origin);
		}
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// float hand = VRIsHandEmpty(self, cVR_MainHand) ? cVR_MainHand : VRIsHandEmpty(self, cVR_OffHand) ? cVR_OffHand : -1;
	float hand = qc::VRIsHandEmpty (G->self, qk::cVR_MainHand) != 0.0f
	                 ? qk::cVR_MainHand
	                 : (qc::VRIsHandEmpty (G->self, 0.0f) != 0.0f ? 0.0f : -1.0f);
	if (((best == G->world.ofs ()) || (hand < 0.0f)) || !(E (best)->handtouch))
	{
		bi::bprint (qstr::crowbar_none_lying_within_1000_units);
		return;
	}
	bi::bprint (bi::sprintf (qstr::crowbar_taking_the_one_g_units,
	                         bestDist,
	                         hand == qk::cVR_MainHand ? qstr::main.id () : qstr::off.id ()));
	int oldSelf = G->self.ofs ();
	int oldOther = G->other.ofs ();
	game::self ().set (&qfields::touchinghand, hand);
	Ent (best).set (&qfields::handtouch_hand, hand);
	Ent (best).set (&qfields::handtouch_ent, G->self);
	G->other = G->self;
	G->self = Ent (best);
	float oldCatching = G->forcegrabCatching;
	G->forcegrabCatching = 1.0f;
	QCALLD (E (best)->handtouch);
	G->forcegrabCatching = oldCatching;
	G->self = Ent (oldSelf);
	G->other = Ent (oldOther);
}

// vr_crowbar.qc:152
void VR_Crowbar_Report (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crowbar_Report);
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->weapon == WID_CROWBAR)
		{
			bi::bprint (
			    bi::sprintf (qstr::crowbar_lying_at_v_g_units, E (e)->origin, qbi::vlen (E (e)->origin - self->origin)));
		}
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// VRGetEntWeapon(self, cVR_MainHand) == WID_CROWBAR ? "yes" : "no",
	// VRGetEntWeapon(self, cVR_OffHand) == WID_CROWBAR ? "yes" : "no"));
	bi::bprint (bi::sprintf (qstr::crowbar_in_the_main_hand_s,
	                         (self->weapon + (self->weapon2 * 0.0f)) == 17.0f ? qstr::yes.id () : qstr::no.id (),
	                         ((self->weapon * 0.0f) + self->weapon2) == 17.0f ? qstr::yes.id () : qstr::no.id ()));
}

// vr_crowbar.qc:169
void VR_Crowbar_SpawnAhead (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crowbar_SpawnAhead);
	bi::makevectors (self->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	int c = qc::VR_Crowbar_Spawn (G->world,
	                              (self->origin + (G->v_forward * 48.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f),
	                              glm::vec3 (0.0f, 0.0f, 0.0f),
	                              glm::vec3 (0.0f, 0.0f, 0.0f))
	            .ofs ();
	bi::bprint (bi::sprintf (qstr::crowbar_dropped_at_v_nl, E (c)->origin));
	qc::VR_Crowbar_Report (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
