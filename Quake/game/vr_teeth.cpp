// vr_teeth.cpp -- the game code of QuakeC's vr_teeth.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
	float t0;
	int h;
	// string h = VR_Decap_HeadModel(e);
	h = qc::VR_Decap_HeadModel (e).id ();
	// return h == "progs/h_guard.mdl" || h == "progs/h_mega.mdl" || h == "progs/h_knight.mdl" || h == "progs/h_hellkn.mdl" ||
	t0 = QCPP_SEQ (h, qstr::progs_h_guard_mdl) || QCPP_SEQ (h, qstr::progs_h_mega_mdl);
	t0 = t0 || QCPP_SEQ (h, qstr::progs_h_knight_mdl);
	t0 = t0 || QCPP_SEQ (h, qstr::progs_h_hellkn_mdl);
	// h == "progs/h_zombie.mdl" || h == "progs/h_zombiek.mdl" || h == "progs/h_dknight.mdl" || h == "progs/h_soldier.mdl" ||
	t0 = t0 || QCPP_SEQ (h, qstr::progs_h_zombie_mdl);
	t0 = t0 || QCPP_SEQ (h, qstr::progs_h_zombiek_mdl);
	t0 = t0 || QCPP_SEQ (h, qstr::progs_h_dknight_mdl);
	t0 = t0 || QCPP_SEQ (h, qstr::progs_h_soldier_mdl);
	// h == "progs/h_justice.mdl" || h == "progs/h_judge.mdl" || h == "progs/xmas/h_santa.mdl" || h == "progs/xmas/h_elf.mdl";
	t0 = t0 || QCPP_SEQ (h, qstr::progs_h_justice_mdl);
	t0 = t0 || QCPP_SEQ (h, qstr::progs_h_judge_mdl);
	t0 = t0 || QCPP_SEQ (h, qstr::progs_xmas_h_santa_mdl);
	return t0 || QCPP_SEQ (h, qstr::progs_xmas_h_elf_mdl);
}

// vr_teeth.qc:34
float VR_Teeth_Mouth (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Teeth_Mouth);
	float hb, yaw, t0;
	glm::vec3 mid, inHead, up, head, v0;
	// if(!VR_Decap_HeadZone(e))
	t0 = qc::VR_Decap_HeadZone (e);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(isragdoll(e))
	t0 = bi::isragdoll (e) != 0.0f;
	if (QI (t0))
	{
		// float hb = ragdolllimbs(e, 3);
		hb = bi::ragdolllimbs (e, 3.0f);
		// if(e.vr_headless || hb < 0)
		t0 = E (e)->vr_headless;
		if (t0 || (hb < 0.0f))
		{
			// return FALSE;
			return 0.0f;
		}
		// vector mid = ragdollcut(e, 6);
		mid = bi::ragdollcut (e, 6.0f);
		// vector inHead = ragdollpoint(e, hb, mid, 0);
		inHead = bi::ragdollpoint (e, hb, mid, 0.0f);
		// vr_teeth_facing = normalize(ragdollpoint(e, hb, inHead + '1 0 0', 1) - mid);
		G->vr_teeth_facing = qbi::normalize (bi::ragdollpoint (e, hb, inHead + glm::vec3 (1.0f, 0.0f, 0.0f), 1.0f) - mid);
		// vr_teeth_side = normalize(ragdollpoint(e, hb, inHead + '0 1 0', 1) - mid);
		G->vr_teeth_side = qbi::normalize (bi::ragdollpoint (e, hb, inHead + glm::vec3 (0.0f, 1.0f, 0.0f), 1.0f) - mid);
		// vector up = normalize(ragdollpoint(e, hb, inHead + '0 0 1', 1) - mid);
		up = qbi::normalize (bi::ragdollpoint (e, hb, inHead + glm::vec3 (0.0f, 0.0f, 1.0f), 1.0f) - mid);
		// vr_teeth_mouth = mid + vr_teeth_facing * (xHeadRadius * 0.8) - up * (xHeadRadius * 0.35);
		v0 = mid + (G->vr_teeth_facing * (G->xHeadRadius * 0.800000012f));
		G->vr_teeth_mouth = v0 - (up * (G->xHeadRadius * 0.349999994f));
		// return TRUE;
		return G->TRUE_;
	}
	// float yaw = e.angles_y * (3.14159265 / 180);
	yaw = E (e)->angles.y * 0.0174532924f;
	// vr_teeth_facing_x = cos(yaw);
	G->vr_teeth_facing.x = qbi::cos (yaw);
	// vr_teeth_facing_y = sin(yaw);
	G->vr_teeth_facing.y = qbi::sin (yaw);
	// vr_teeth_facing_z = 0;
	G->vr_teeth_facing.z = 0.0f;
	// vr_teeth_side_x = -vr_teeth_facing_y;
	G->vr_teeth_side.x = 0.0f - G->vr_teeth_facing.y;
	// vr_teeth_side_y = vr_teeth_facing_x;
	G->vr_teeth_side.y = G->vr_teeth_facing.x;
	// vr_teeth_side_z = 0;
	G->vr_teeth_side.z = 0.0f;
	// vector head = VR_HeadCentre(e);
	head = qc::VR_HeadCentre (e);
	// vr_teeth_mouth = head + vr_teeth_facing * (xHeadRadius * 0.8) - '0 0 1' * (xHeadRadius * 0.35);
	v0 = head + (G->vr_teeth_facing * (G->xHeadRadius * 0.800000012f));
	G->vr_teeth_mouth = v0 - (glm::vec3 (0.0f, 0.0f, 1.0f) * (G->xHeadRadius * 0.349999994f));
	// return TRUE;
	return G->TRUE_;
}

// vr_teeth.qc:69
float VR_Teeth_OnFace (Ent e, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Teeth_OnFace);
	float t2 = F (82832); // (read before written on a path: the VM's slot)
	float rag, t0;
	int ternary;
	glm::vec3 d;
	// float rag = isragdoll(e);
	rag = bi::isragdoll (e);
	// if(rag ? ragdollhead(e, xAt, 0) <= 0 : !VR_Decap_OnHead(e, xAt, '0 0 0'))
	if (rag != 0.0f)
	{
		ternary = QI (bi::ragdollhead (e, xAt, 0.0f) <= 0.0f);
	}
	else
	{
		ternary = QI (!qc::VR_Decap_OnHead (e, xAt, glm::vec3 (0.0f, 0.0f, 0.0f)));
	}
	if (ternary)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Teeth_Mouth(e))
	t0 = qc::VR_Teeth_Mouth (e);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector d = xDir;
	d = xDir;
	// if(!rag)
	if (!QI (rag))
	{
		// d_z = 0;
		d.z = 0.0f;
	}
	// return d == '0 0 0' || normalize(d) * vr_teeth_facing <= 0.3; // (from behind: not its face)
	t0 = qveq (d, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (!QI (t0))
	{
		t2 = qdot (qbi::normalize (d), G->vr_teeth_facing) <= 0.300000012f;
	}
	return t0 || t2;
}

// vr_teeth.qc:89
void VR_Teeth_Knock (Ent e, glm::vec3 xDir, float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Teeth_Knock);
	float speed, i, t0;
	int g_;
	glm::vec3 d, side, v, v0, v1;
	// if(!VR_Teeth_Mouth(e))
	t0 = qc::VR_Teeth_Mouth (e);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// n = min(n, max(0, cvar_hget(cvarh_vr_teeth_per_enemy)) - e.vr_teeth_lost);
	n = qbi::min_ (n, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_teeth_per_enemy)) - E (e)->vr_teeth_lost);
	// vector d = normalize(xDir);
	d = qbi::normalize (xDir);
	// vector side = vr_teeth_side;
	side = G->vr_teeth_side;
	// float speed = max(0, cvar_hget(cvarh_vr_teeth_speed)) * VRMetersToUnits();
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_teeth_speed));
	speed = t0 * qc::VRMetersToUnits ();
	// for(float i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// vector v = normalize(vr_teeth_facing * 0.6 + d * 0.4 + side * (crandom() * 0.9) + '0 0 1' * (0.3 + random() * 0.5));
		v0 = (G->vr_teeth_facing * 0.600000024f) + (d * 0.400000006f);
		t0 = qc::crandom () * 0.899999976f;
		v0 = v0 + (side * t0);
		t0 = qbi::random () * 0.5f;
		v = qbi::normalize (v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * (0.300000012f + t0)));
		// entity g = VR_SmallGib_SpawnAs(vr_teeth_mouth + side * (crandom() * 1.5), v * speed * (0.6 + random() * 0.6), e, 2);
		t0 = qc::crandom () * 1.5f;
		v0 = G->vr_teeth_mouth + (side * t0);
		v1 = v * speed;
		t0 = qbi::random () * 0.600000024f;
		g_ = qc::VR_SmallGib_SpawnAs (v0, v1 * (0.600000024f + t0), e, 2.0f).ofs ();
		// if(g == world)
		if (g_ == G->world.ofs ())
		{
			// break;
			break;
		}
		// g.avelocity = '1 0 0' * (crandom() * 900) + '0 1 0' * (crandom() * 900) + '0 0 1' * (crandom() * 900);
		t0 = qc::crandom () * 900.0f;
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * t0;
		t0 = qc::crandom () * 900.0f;
		v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * t0);
		t0 = qc::crandom () * 900.0f;
		v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * t0);
		Ent (g_).set (&qfields::avelocity, v0);
		// VR_SmallGib_Tag(g, QVR_SGIB_SIT_MELEE);
		qc::VR_SmallGib_Tag (Ent (g_), G->TRUE_);
		// e.vr_teeth_lost++;
		e.set (&qfields::vr_teeth_lost, E (e)->vr_teeth_lost + 1.0f);
		// }
		i = i + 1.0f;
	}
	// if(n > 0)
	if (n > 0.0f)
	{
		// dprint(sprintf("teeth: %g out of %s (%g lost)\n", n, e.classname, e.vr_teeth_lost));
		bi::dprint (bi::sprintf (qstr::teeth_g_out_of_s_g, n, E (e)->classname.bits (), E (e)->vr_teeth_lost));
	}
	// };
}

// vr_teeth.qc:119
void VR_Teeth_Hard (Ent e, glm::vec3 xDir, float xHard)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Teeth_Hard);
	float least, n, t0;
	// float least = min(0.99, max(0, cvar_hget(cvarh_vr_teeth_hardness)));
	least = qbi::min_ (0.99000001f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_teeth_hardness)));
	// if(xHard < least)
	if (xHard < least)
	{
		// return;
		return;
	}
	// float n = floor((xHard - least) / (1 - least) * max(0, cvar_hget(cvarh_vr_teeth_per_hit)) + random());
	t0 = (xHard - least) / (1.0f - least);
	t0 = t0 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_teeth_per_hit));
	n = qbi::floor (t0 + qbi::random ());
	// VR_Teeth_Knock(e, xDir, n);
	qc::VR_Teeth_Knock (e, xDir, n);
	// };
}

// vr_teeth.qc:131
void VR_Teeth_Blow (Ent self, Ent targ, Ent attacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Teeth_Blow);
	float fist, blunt, t0, t1;
	int b;
	// if(!cvar_hget(cvarh_vr_teeth) || hit_kind != QVR_HITKIND_MELEE || hit_hand < 0 || attacker != self ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_teeth);
	t0 = t0 || (G->hit_kind != G->TRUE_);
	t0 = t0 || (G->hit_hand < 0.0f && G->hit_hand != qc::VR_HAND_FOOT); // (kickmelee2: the kick's foot, a fist's blunt blow)
	t1 = attacker != self;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// !(self.flags & FL_CLIENT) || targ.health <= 0 || !(targ.flags & FL_MONSTER) || !VR_Teeth_Humanoid(targ))
		t1 = !(float)((int)self->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (targ)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (targ)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_Teeth_Humanoid (targ);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// entity b = VR_Blow(hit_hand);
	b = qc::VR_Blow (self, G->hit_hand).ofs ();
	// if(b.mh_kind == VR_MKIND_SLAP)
	if (E (b)->mh_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return;
		return;
	}
	// float fist = b.mh_thing == VR_MTHING_FIST;
	fist = E (b)->mh_thing == G->cVR_OffHand;
	// float blunt = b.mh_kind == VR_MKIND_POMMEL || b.mh_wid == WID_MJOLNIR || b.mh_thing == VR_MTHING_GUN ||
	t0 = E (b)->mh_kind == G->VR_ATT_DAGGER_;
	if (!QI (t0))
	{
		t1 = E (b)->mh_wid == 3.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// b.mh_thing == VR_MTHING_CROWBAR || b.mh_thing == VR_MTHING_CLUB;
		t1 = E (b)->mh_thing == G->AID_PLASMA_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing == G->AID_LAVA_NAILS_;
	}
	blunt = t0 || t1;
	// if(!fist && !(blunt && cvar_hget(cvarh_vr_teeth_blunt)))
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
		// return;
		return;
	}
	// if(!VR_Teeth_OnFace(targ, b.mh_c_pos, hit_dir))
	t0 = qc::VR_Teeth_OnFace (targ, E (b)->mh_c_pos, G->hit_dir);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// VR_Teeth_Hard(targ, hit_dir, VR_Decap_BluntHardness(b.mh_speed, xDamage));
	F (OFS_RETURN) = qc::VR_Decap_BluntHardness (E (b)->mh_speed, xDamage);
	qc::VR_Teeth_Hard (targ, G->hit_dir, F (OFS_RETURN));
	// };
}

// vr_teeth.qc:160
void VR_GoreSnd_FaceBlow (Ent self, Ent targ, Ent attacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GoreSnd_FaceBlow);
	float hard, t0, t1;
	int b;
	// if(hit_kind != QVR_HITKIND_MELEE || hit_hand < 0 || attacker != self || !(self.flags & FL_CLIENT) ||
	t0 = (G->hit_kind != G->TRUE_) || (G->hit_hand < 0.0f && G->hit_hand != qc::VR_HAND_FOOT); // (kickmelee2: the foot too)
	t1 = attacker != self;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)self->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// targ.health <= 0 || !(targ.flags & FL_MONSTER) || !VR_GoreSnd_Mouthed(targ))
		t1 = E (targ)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (targ)->flags & (int)G->FL_MONSTER_);
	}
	if ((t0 || t1) || !qc::VR_GoreSnd_Mouthed (targ))
	{
		// return;
		return;
	}
	// entity b = VR_Blow(hit_hand);
	b = qc::VR_Blow (self, G->hit_hand).ofs ();
	// if(b.mh_kind == VR_MKIND_SLAP || !VR_Teeth_OnFace(targ, b.mh_c_pos, hit_dir))
	if (E (b)->mh_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ || !qc::VR_Teeth_OnFace (targ, E (b)->mh_c_pos, G->hit_dir))
	{
		// return;
		return;
	}
	// float hard = VR_Decap_BluntHardness(b.mh_speed, xDamage);
	hard = qc::VR_Decap_BluntHardness (E (b)->mh_speed, xDamage);
	// if(hard < max(0.5, cvar_hget(cvarh_vr_teeth_hardness)) && xDamage < targ.health)
	if (hard < qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_teeth_hardness)) && xDamage < E (targ)->health)
	{
		// return;
		return;
	}
	// VR_GoreSnd_Choke(targ, vr_teeth_mouth, min(1, 0.6 + 0.4 * hard));
	qc::VR_GoreSnd_Choke (targ, G->vr_teeth_mouth, qbi::min_ (1.0f, 0.600000024f + (0.400000006f * hard)));
	// };
}

// vr_teeth.qc:183
void VR_Teeth_CorpseBlow (Ent self, Ent c, float xHand, glm::vec3 xAt, glm::vec3 xDir, float xSpeed, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Teeth_CorpseBlow);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float thing, own, blunt, t0;
	int b;
	// if(!cvar_hget(cvarh_vr_teeth) || !isragdoll(c) || !VR_Teeth_Humanoid(c))
	t0 = !qbi::cvar_hget (G->cvarh_vr_teeth);
	if (!QI (t0))
	{
		t1 = !bi::isragdoll (c);
	}
	if ((t0 || t1) || !qc::VR_Teeth_Humanoid (c))
	{
		// return;
		return;
	}
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow (self, xHand).ofs ();
	// float thing = VR_Melee_Thing(self, xHand);
	thing = qc::VR_Melee_Thing (self, xHand);
	// float own = b.mh_thing == thing; // (the hand's blow record is this thing's: its kind holds)
	own = E (b)->mh_thing == thing;
	// if(own && b.mh_kind == VR_MKIND_SLAP)
	t0 = own != 0.0f;
	if (QI (t0))
	{
		t0 = E (b)->mh_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (own && t0)
	{
		// return;
		return;
	}
	// float blunt = (own && (b.mh_kind == VR_MKIND_POMMEL || b.mh_wid == WID_MJOLNIR)) || thing == VR_MTHING_GUN ||
	t0 = own != 0.0f;
	if (QI (t0))
	{
		t0 = E (b)->mh_kind == G->VR_ATT_DAGGER_ || E (b)->mh_wid == 3.0f;
	}
	t0 = (own && t0) || (thing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// thing == VR_MTHING_CROWBAR || thing == VR_MTHING_CLUB;
	t0 = t0 || (thing == G->AID_PLASMA_);
	t1 = thing == G->AID_LAVA_NAILS_;
	blunt = t0 || t1;
	// if(thing != VR_MTHING_FIST && !(blunt && cvar_hget(cvarh_vr_teeth_blunt)))
	t0 = thing != G->cVR_OffHand;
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
		// return;
		return;
	}
	// if(!VR_Teeth_OnFace(c, xAt, xDir))
	t0 = qc::VR_Teeth_OnFace (c, xAt, xDir);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// VR_Teeth_Hard(c, xDir, VR_Decap_BluntHardness(xSpeed, xDamage));
	qc::VR_Teeth_Hard (c, xDir, qc::VR_Decap_BluntHardness (xSpeed, xDamage));
	// };
}

// vr_teeth.qc:210
void VR_Teeth_Test ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Teeth_Test);
	float t1 = F (77507); // (read before written on a path: the VM's slot)
	float before, t0;
	int t, e, ternary;
	glm::vec3 at, v0;
	// entity t = world;
	t = G->world.ofs ();
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if((e.flags & FL_MONSTER) && e != self && (e.health > 0 || isragdoll(e)))
		t0 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
		t1 = e != G->self.ofs ();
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
			// t = e;
			t = e;
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// if(t == world || !VR_Teeth_Humanoid(t))
	if (t == G->world.ofs () || !qc::VR_Teeth_Humanoid (Ent (t)))
	{
		// bprint("teeth: no humanoid monster\n");
		bi::bprint (qstr::teeth_no_humanoid_monster_nl);
		// return;
		return;
	}
	// if(!VR_Teeth_Mouth(t))
	t0 = qc::VR_Teeth_Mouth (Ent (t));
	if (!QI (t0))
	{
		// bprint(sprintf("teeth: %s has no face%s\n", t.classname, t.vr_headless ? " (headless)" : ""));
		if (E (t)->vr_headless != 0.0f)
		{
			ternary = qstr::headless.id ();
		}
		else
		{
			ternary = qstr::empty.id ();
		}
		bi::bprint (bi::sprintf (qstr::teeth_s_has_no_face_s, E (t)->classname.bits (), ternary));
		// return;
		return;
	}
	// float before = t.vr_teeth_lost;
	before = E (t)->vr_teeth_lost;
	// if(t.health <= 0 || t.vr_corpse == 2 || t.vr_corpse_dying)
	t0 = E (t)->health <= 0.0f || E (t)->vr_corpse == 2.0f;
	if (t0 || E (t)->vr_corpse_dying)
	{
		// vector at = vr_teeth_mouth;
		at = G->vr_teeth_mouth;
		// t.vr_corpse_struck = 0;
		Ent (t).set (&qfields::vr_corpse_struck, 0.0f);
		// VR_Corpse_Struck(cVR_MainHand, t, at, -vr_teeth_facing, 3 * max(0.1, cvar_hget(cvarh_vr_melee_speed)), FALSE);
		v0 = glm::vec3 (0.0f, 0.0f, 0.0f) - G->vr_teeth_facing;
		t0 = 3.0f * qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_melee_speed));
		qc::VR_Corpse_Struck (G->TRUE_, Ent (t), at, v0, t0, G->cVR_OffHand);
		// bprint(sprintf("teeth: %g out of %s's ragdoll (%g lost; thing %g)\n", t.vr_teeth_lost - before, t.classname,
		t0 = E (t)->vr_teeth_lost - before;
		// t.vr_teeth_lost, VR_Melee_Thing(self, cVR_MainHand)));
		F (OFS_RETURN) = qc::VR_Melee_Thing (G->self, G->TRUE_);
		bi::bprint (
		    bi::sprintf (qstr::teeth_g_out_of_s_s, t0, E (t)->classname.bits (), E (t)->vr_teeth_lost, F (OFS_RETURN)));
		// return;
		return;
	}
	// VR_Teeth_Knock(t, vr_teeth_mouth - (self.origin + self.view_ofs), max(1, cvar_hget(cvarh_vr_teeth_per_hit)));
	v0 = G->vr_teeth_mouth - (E (G->self)->origin + E (G->self)->view_ofs);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_teeth_per_hit);
	F (OFS_RETURN) = qbi::max_ (1.0f, F (OFS_RETURN));
	qc::VR_Teeth_Knock (Ent (t), v0, F (OFS_RETURN));
	// bprint(sprintf("teeth: %g out of %s\n", t.vr_teeth_lost - before, t.classname));
	bi::bprint (bi::sprintf (qstr::teeth_g_out_of_s_nl, E (t)->vr_teeth_lost - before, E (t)->classname.bits ()));
	// };
}

// vr_teeth.qc:248
void VR_Tooth_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Tooth_Touch);
	float t0, t1;
	// if(other.vr_gib && self.throwhit != QVR_THROWHIT_NEVER_HIT)
	t0 = E (G->other)->vr_gib;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (G->self)->throwhit != G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// return;
		return;
	}
	// if(other.solid == SOLID_BSP && !self.vr_rigid)
	t0 = E (G->other)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (QI (t0))
	{
		t1 = !E (G->self)->vr_rigid;
	}
	if (t0 && t1)
	{
		// if(self.vr_sgib_grace)
		if (E (G->self)->vr_sgib_grace != 0.0f)
		{
			// self.vr_sgib_rigidlater = TRUE;
			game::self ().set (&qfields::vr_sgib_rigidlater, G->TRUE_);
			// else
			// VR_SmallGib_Rigid(self);
		}
		else
		{
			qc::VR_SmallGib_Rigid (G->self);
			// if(vlen(self.velocity) > 60)
		}
		t0 = qbi::vlen (E (G->self)->velocity) > 60.0f;
		if (QI (t0))
		{
			// sound(self, CHAN_AUTO, "weapons/tink1.wav", 0.25, ATTN_STATIC);
			qc::sound (G->self, G->cVR_OffHand, qstr::weapons_tink1_wav, 0.25f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		}
		// return;
		return;
	}
	// if(other.solid != SOLID_BSP && self.throwhit != QVR_THROWHIT_NEVER_HIT)
	if (E (G->other)->solid != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ && E (G->self)->throwhit != G->cVR_OffHand)
	{
		// VR_Gib_Touch(); // (thrown into something: a gib's hit)
		qc::VR_Gib_Touch ();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Teeth_Humanoid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Teeth_Humanoid (Ent (I (OFS_PARM0)));
}
void VR_Teeth_Mouth ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Teeth_Mouth (Ent (I (OFS_PARM0)));
}
void VR_Teeth_OnFace ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Teeth_OnFace (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Teeth_Knock ()
{
	float* const qg = qcvm->globals;
	qc::VR_Teeth_Knock (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Teeth_Hard ()
{
	float* const qg = qcvm->globals;
	qc::VR_Teeth_Hard (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Teeth_Blow ()
{
	float* const qg = qcvm->globals;
	qc::VR_Teeth_Blow (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_GoreSnd_FaceBlow ()
{
	float* const qg = qcvm->globals;
	qc::VR_GoreSnd_FaceBlow (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Teeth_CorpseBlow ()
{
	float* const qg = qcvm->globals;
	qc::VR_Teeth_CorpseBlow (game::self (),
	                         Ent (I (OFS_PARM0)),
	                         F (OFS_PARM1),
	                         QV (OFS_PARM2),
	                         QV (OFS_PARM3),
	                         F (OFS_PARM4),
	                         F (OFS_PARM5));
	QCPP_DONEG ();
}
void VR_Teeth_Test ()
{
	float* const qg = qcvm->globals;
	qc::VR_Teeth_Test ();
	QCPP_DONEG ();
}
void VR_Tooth_Touch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Tooth_Touch ();
	QCPP_DONEG ();
}
} // namespace qct
