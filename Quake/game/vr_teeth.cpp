// vr_teeth.cpp -- the game code of QuakeC's vr_teeth.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_smallgibs.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_teeth.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Teeth_Humanoid = 3503;
constexpr int VR_Teeth_Mouth = 3504;
constexpr int VR_Teeth_OnFace = 3505;
constexpr int VR_Teeth_Knock = 3506;
constexpr int VR_Teeth_Hard = 3507;
constexpr int VR_Teeth_Blow = 3508;
constexpr int VR_GoreSnd_FaceBlow = 3509;
constexpr int VR_Teeth_CorpseBlow = 3510;
constexpr int VR_Teeth_Test = 3511;
constexpr int VR_Tooth_Touch = 3512;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm headless {58031}; // " (headless)"
constexpr game::StrImm progs_h_dknight_mdl {58022}; // "progs/h_dknight.mdl"
constexpr game::StrImm progs_h_guard_mdl {53705}; // "progs/h_guard.mdl"
constexpr game::StrImm progs_h_hellkn_mdl {53710}; // "progs/h_hellkn.mdl"
constexpr game::StrImm progs_h_judge_mdl {58025}; // "progs/h_judge.mdl"
constexpr game::StrImm progs_h_justice_mdl {58024}; // "progs/h_justice.mdl"
constexpr game::StrImm progs_h_knight_mdl {53711}; // "progs/h_knight.mdl"
constexpr game::StrImm progs_h_mega_mdl {53706}; // "progs/h_mega.mdl"
constexpr game::StrImm progs_h_soldier_mdl {58023}; // "progs/h_soldier.mdl"
constexpr game::StrImm progs_h_zombie_mdl {53720}; // "progs/h_zombie.mdl"
constexpr game::StrImm progs_h_zombiek_mdl {58021}; // "progs/h_zombiek.mdl"
constexpr game::StrImm progs_xmas_h_elf_mdl {58027}; // "progs/xmas/h_elf.mdl"
constexpr game::StrImm progs_xmas_h_santa_mdl {58026}; // "progs/xmas/h_santa.mdl"
constexpr game::StrImm teeth_g_out_of_s_g {58028}; // "teeth: %g out of %s (%g lost)\n"
constexpr game::StrImm teeth_g_out_of_s_nl {58033}; // "teeth: %g out of %s\n"
constexpr game::StrImm teeth_g_out_of_s_s {58032}; // "teeth: %g out of %s's ragdoll (%g lost; thing %g)\n"
constexpr game::StrImm teeth_no_humanoid_monster_nl {58029}; // "teeth: no humanoid monster\n"
constexpr game::StrImm teeth_s_has_no_face_s {58030}; // "teeth: %s has no face%s\n"
constexpr game::StrImm weapons_tink1_wav {54603}; // "weapons/tink1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_teeth.qc:20
float VR_Teeth_Humanoid (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Teeth_Humanoid);
	int h = qc::VR_Decap_HeadModel (e).id ();
	return QCPP_SEQ (h, qstr::progs_h_guard_mdl) || QCPP_SEQ (h, qstr::progs_h_mega_mdl) ||
	       QCPP_SEQ (h, qstr::progs_h_knight_mdl) || QCPP_SEQ (h, qstr::progs_h_hellkn_mdl) ||
	       QCPP_SEQ (h, qstr::progs_h_zombie_mdl) || QCPP_SEQ (h, qstr::progs_h_zombiek_mdl) ||
	       QCPP_SEQ (h, qstr::progs_h_dknight_mdl) || QCPP_SEQ (h, qstr::progs_h_soldier_mdl) ||
	       QCPP_SEQ (h, qstr::progs_h_justice_mdl) || QCPP_SEQ (h, qstr::progs_h_judge_mdl) ||
	       QCPP_SEQ (h, qstr::progs_xmas_h_santa_mdl) || QCPP_SEQ (h, qstr::progs_xmas_h_elf_mdl);
}

// vr_teeth.qc:34
float VR_Teeth_Mouth (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Teeth_Mouth);
	glm::vec3 v0;
	if (!QI (qc::VR_Decap_HeadZone (e)))
	{
		return 0.0f;
	}
	if (bi::isragdoll (e) != 0.0f)
	{
		float hb = bi::ragdolllimbs (e, 3.0f);
		if (E (e)->vr_headless || (hb < 0.0f))
		{
			return 0.0f;
		}
		glm::vec3 mid = bi::ragdollcut (e, 6.0f);
		glm::vec3 inHead = bi::ragdollpoint (e, hb, mid, 0.0f);
		G->vr_teeth_facing = qbi::normalize (bi::ragdollpoint (e, hb, inHead + glm::vec3 (1.0f, 0.0f, 0.0f), 1.0f) - mid);
		G->vr_teeth_side = qbi::normalize (bi::ragdollpoint (e, hb, inHead + glm::vec3 (0.0f, 1.0f, 0.0f), 1.0f) - mid);
		glm::vec3 up = qbi::normalize (bi::ragdollpoint (e, hb, inHead + glm::vec3 (0.0f, 0.0f, 1.0f), 1.0f) - mid);
		v0 = mid + (G->vr_teeth_facing * (G->xHeadRadius * 0.800000012f));
		G->vr_teeth_mouth = v0 - (up * (G->xHeadRadius * 0.349999994f));
		return 1.0f;
	}
	float yaw = E (e)->angles.y * 0.0174532924f;
	G->vr_teeth_facing.x = qbi::cos (yaw);
	G->vr_teeth_facing.y = qbi::sin (yaw);
	G->vr_teeth_facing.z = 0.0f;
	G->vr_teeth_side.x = 0.0f - G->vr_teeth_facing.y;
	G->vr_teeth_side.y = G->vr_teeth_facing.x;
	G->vr_teeth_side.z = 0.0f;
	glm::vec3 head = qc::VR_HeadCentre (e);
	v0 = head + (G->vr_teeth_facing * (G->xHeadRadius * 0.800000012f));
	G->vr_teeth_mouth = v0 - (glm::vec3 (0.0f, 0.0f, 1.0f) * (G->xHeadRadius * 0.349999994f));
	return 1.0f;
}

// vr_teeth.qc:69
float VR_Teeth_OnFace (Ent e, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Teeth_OnFace);
	float rag = bi::isragdoll (e);
	if (rag != 0.0f ? QI (bi::ragdollhead (e, xAt, 0.0f) <= 0.0f)
	                : QI (!qc::VR_Decap_OnHead (e, xAt, glm::vec3 (0.0f, 0.0f, 0.0f))))
	{
		return 0.0f;
	}
	if (!QI (qc::VR_Teeth_Mouth (e)))
	{
		return 0.0f;
	}
	glm::vec3 d = xDir;
	if (!QI (rag))
	{
		d.z = 0.0f;
	}
	// (from behind: not its face)
	return qveq (d, glm::vec3 (0.0f, 0.0f, 0.0f)) || (qdot (qbi::normalize (d), G->vr_teeth_facing) <= 0.300000012f);
}

// vr_teeth.qc:89
void VR_Teeth_Knock (Ent e, glm::vec3 xDir, float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Teeth_Knock);
	if (!QI (qc::VR_Teeth_Mouth (e)))
	{
		return;
	}
	n = qbi::min_ (n, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_teeth_per_enemy)) - E (e)->vr_teeth_lost);
	glm::vec3 d = qbi::normalize (xDir);
	glm::vec3 side = G->vr_teeth_side;
	float t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_teeth_speed));
	float speed = t0 * qc::VRMetersToUnits ();
	float i = 0.0f;
	while (frame.turn () && (i < n))
	{
		glm::vec3 v0 = (G->vr_teeth_facing * 0.600000024f) + (d * 0.400000006f);
		v0 = v0 + (side * (qc::crandom () * 0.899999976f));
		glm::vec3 v = qbi::normalize (v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (0.300000012f + (qbi::random () * 0.5f))));
		v0 = G->vr_teeth_mouth + (side * (qc::crandom () * 1.5f));
		int g_ = qc::VR_SmallGib_SpawnAs (v0, (v * speed) * (0.600000024f + (qbi::random () * 0.600000024f)), e, 2.0f).ofs ();
		if (g_ == G->world.ofs ())
		{
			break;
		}
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * (qc::crandom () * 900.0f);
		v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * (qc::crandom () * 900.0f));
		Ent (g_).set (&qfields::avelocity, v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (qc::crandom () * 900.0f)));
		qc::VR_SmallGib_Tag (Ent (g_), qk::QVR_SGIB_SIT_MELEE);
		e.set (&qfields::vr_teeth_lost, E (e)->vr_teeth_lost + 1.0f);
		i = i + 1.0f;
	}
	if (n > 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::teeth_g_out_of_s_g, n, E (e)->classname.bits (), E (e)->vr_teeth_lost));
	}
}

// vr_teeth.qc:119
void VR_Teeth_Hard (Ent e, glm::vec3 xDir, float xHard)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Teeth_Hard);
	float least = qbi::min_ (0.99000001f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_teeth_hardness)));
	if (xHard < least)
	{
		return;
	}
	float n = qbi::floor (
	    (((xHard - least) / (1.0f - least)) * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_teeth_per_hit))) +
	    qbi::random ());
	qc::VR_Teeth_Knock (e, xDir, n);
}

// vr_teeth.qc:131
void VR_Teeth_Blow (Ent self, Ent targ, Ent attacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Teeth_Blow);
	float t0 = !qbi::cvar_hget (G->cvarh_vr_teeth) || (G->hit_kind != qk::QVR_HITKIND_MELEE) ||
	           (G->hit_hand < 0.0f && G->hit_hand != qc::VR_HAND_FOOT); // (kickmelee2: the kick's foot, a fist's blunt blow)
	float t1 = attacker != self;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)self->flags & (int)qk::FL_CLIENT);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (targ)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (targ)->flags & (int)qk::FL_MONSTER);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_Teeth_Humanoid (targ);
	}
	if (t0 || t1)
	{
		return;
	}
	int b = qc::VR_Blow (self, G->hit_hand).ofs ();
	if (E (b)->mh_kind == qk::VR_MKIND_SLAP)
	{
		return;
	}
	float fist = E (b)->mh_thing == qk::VR_MTHING_FIST;
	// float blunt = b.mh_kind == VR_MKIND_POMMEL || b.mh_wid == WID_MJOLNIR || b.mh_thing == VR_MTHING_GUN ||
	t0 = E (b)->mh_kind == qk::VR_MKIND_POMMEL;
	if (!QI (t0))
	{
		t1 = E (b)->mh_wid == 3.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing == 3.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing == qk::VR_MTHING_CROWBAR;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing == qk::VR_MTHING_CLUB;
	}
	float blunt = t0 || t1;
	t0 = !fist;
	if (QI (t0))
	{
		if (blunt != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_teeth_blunt);
		}
		t1 = !(blunt && F (OFS_RETURN));
	}
	if (t0 && t1)
	{
		return;
	}
	if (!QI (qc::VR_Teeth_OnFace (targ, E (b)->mh_c_pos, G->hit_dir)))
	{
		return;
	}
	float t90 = qc::VR_Decap_BluntHardness (E (b)->mh_speed, xDamage);
	qc::VR_Teeth_Hard (targ, G->hit_dir, t90);
}

// vr_teeth.qc:160
void VR_GoreSnd_FaceBlow (Ent self, Ent targ, Ent attacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GoreSnd_FaceBlow);
	// if(hit_kind != QVR_HITKIND_MELEE || hit_hand < 0 || attacker != self || !(self.flags & FL_CLIENT) ||
	float t0 = (G->hit_kind != qk::QVR_HITKIND_MELEE) ||
	           (G->hit_hand < 0.0f && G->hit_hand != qc::VR_HAND_FOOT); // (kickmelee2: the foot too)
	float t1 = attacker != self;
	if ((t0 || t1 || !(float)((int)self->flags & (int)qk::FL_CLIENT) || (E (targ)->health <= 0.0f) ||
	     !(float)((int)E (targ)->flags & (int)qk::FL_MONSTER)) ||
	    !qc::VR_GoreSnd_Mouthed (targ))
	{
		return;
	}
	int b = qc::VR_Blow (self, G->hit_hand).ofs ();
	if (E (b)->mh_kind == qk::VR_MKIND_SLAP || !qc::VR_Teeth_OnFace (targ, E (b)->mh_c_pos, G->hit_dir))
	{
		return;
	}
	float hard = qc::VR_Decap_BluntHardness (E (b)->mh_speed, xDamage);
	if (hard < qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_teeth_hardness)) && xDamage < E (targ)->health)
	{
		return;
	}
	qc::VR_GoreSnd_Choke (targ, G->vr_teeth_mouth, qbi::min_ (1.0f, 0.600000024f + (0.400000006f * hard)));
}

// vr_teeth.qc:183
void VR_Teeth_CorpseBlow (Ent self, Ent c, float xHand, glm::vec3 xAt, glm::vec3 xDir, float xSpeed, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Teeth_CorpseBlow);
	if ((!qbi::cvar_hget (G->cvarh_vr_teeth) || !bi::isragdoll (c)) || !qc::VR_Teeth_Humanoid (c))
	{
		return;
	}
	int b = qc::VR_Blow (self, xHand).ofs ();
	float thing = qc::VR_Melee_Thing (self, xHand);
	// (the hand's blow record is this thing's: its kind holds)
	float own = E (b)->mh_thing == thing;
	if (own && (E (b)->mh_kind == qk::VR_MKIND_SLAP))
	{
		return;
	}
	// float blunt = (own && (b.mh_kind == VR_MKIND_POMMEL || b.mh_wid == WID_MJOLNIR)) || thing == VR_MTHING_GUN ||
	float t0 = (own && (E (b)->mh_kind == qk::VR_MKIND_POMMEL || E (b)->mh_wid == 3.0f)) || (thing == 3.0f) ||
	           (thing == qk::VR_MTHING_CROWBAR);
	float t1 = thing == qk::VR_MTHING_CLUB;
	float blunt = t0 || t1;
	// if(thing != VR_MTHING_FIST && !(blunt && cvar_hget(cvarh_vr_teeth_blunt)))
	t0 = thing != 0.0f;
	if (QI (t0))
	{
		if (blunt != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_teeth_blunt);
		}
		t1 = !(blunt && F (OFS_RETURN));
	}
	if (t0 && t1)
	{
		return;
	}
	if (!QI (qc::VR_Teeth_OnFace (c, xAt, xDir)))
	{
		return;
	}
	qc::VR_Teeth_Hard (c, xDir, qc::VR_Decap_BluntHardness (xSpeed, xDamage));
}

// vr_teeth.qc:210
void VR_Teeth_Test ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Teeth_Test);
	float t0;
	glm::vec3 v0;
	int t = G->world.ofs ();
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		float t1 = e != G->self.ofs ();
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (e)->health > 0.0f;
			if (!QI (t1))
			{
				bi::isragdoll (Ent (e));
			}
			t1 = t1 || F (OFS_RETURN);
		}
		if (t0 && t1)
		{
			t = e;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (t == G->world.ofs () || !qc::VR_Teeth_Humanoid (Ent (t)))
	{
		bi::bprint (qstr::teeth_no_humanoid_monster_nl);
		return;
	}
	if (!QI (qc::VR_Teeth_Mouth (Ent (t))))
	{
		bi::bprint (bi::sprintf (qstr::teeth_s_has_no_face_s,
		                         E (t)->classname.bits (),
		                         E (t)->vr_headless != 0.0f ? qstr::headless.id () : qstr::empty.id ()));
		return;
	}
	float before = E (t)->vr_teeth_lost;
	if (E (t)->health <= 0.0f || E (t)->vr_corpse == 2.0f || E (t)->vr_corpse_dying)
	{
		glm::vec3 at = G->vr_teeth_mouth;
		Ent (t).set (&qfields::vr_corpse_struck, 0.0f);
		v0 = glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_teeth_facing;
		qc::VR_Corpse_Struck (qk::cVR_MainHand,
		                      Ent (t),
		                      at,
		                      v0,
		                      3.0f * qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_melee_speed)),
		                      0.0f);
		t0 = E (t)->vr_teeth_lost - before;
		float t90 = qc::VR_Melee_Thing (G->self, qk::cVR_MainHand);
		bi::bprint (bi::sprintf (qstr::teeth_g_out_of_s_s, t0, E (t)->classname.bits (), E (t)->vr_teeth_lost, t90));
		return;
	}
	v0 = G->vr_teeth_mouth - (E (G->self)->origin + E (G->self)->view_ofs);
	qc::VR_Teeth_Knock (Ent (t), v0, qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_teeth_per_hit)));
	bi::bprint (bi::sprintf (qstr::teeth_g_out_of_s_nl, E (t)->vr_teeth_lost - before, E (t)->classname.bits ()));
}

// vr_teeth.qc:248
void VR_Tooth_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Tooth_Touch);
	// if(other.vr_gib && self.throwhit != QVR_THROWHIT_NEVER_HIT)
	float t0 = E (G->other)->vr_gib;
	if (t0 && (t0 != 0.0f) && (E (G->self)->throwhit != 0.0f))
	{
		return;
	}
	if ((E (G->other)->solid == qk::SOLID_BSP) && !E (G->self)->vr_rigid)
	{
		if (E (G->self)->vr_sgib_grace != 0.0f)
		{
			game::self ().set (&qfields::vr_sgib_rigidlater, 1.0f);
		}
		else
		{
			qc::VR_SmallGib_Rigid (G->self);
		}
		if (qbi::vlen (E (G->self)->velocity) > 60.0f)
		{
			qc::sound (G->self, qk::CHAN_AUTO, qstr::weapons_tink1_wav, 0.25f, qk::ATTN_STATIC);
		}
		return;
	}
	if (E (G->other)->solid != qk::SOLID_BSP && E (G->self)->throwhit != qk::QVR_THROWHIT_NEVER_HIT)
	{
		// (thrown into something: a gib's hit)
		qc::VR_Gib_Touch ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
