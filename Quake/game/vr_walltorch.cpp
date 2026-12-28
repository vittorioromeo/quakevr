// vr_walltorch.cpp -- the game code of QuakeC's vr_walltorch.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_walltorch.h"
#include "game_fields.h"
#include "../vr/vr_lighter_server.hpp"
#include "game_ent.h"
#include "vr_radiuslist.h"

namespace
{
namespace fld
{
constexpr int wt_hits = 1953;
constexpr int angles_x = 19;
constexpr int angles_z = 21;
constexpr int nextthink = 46;
constexpr int classname = 28;
constexpr int vr_flameprop = 1959;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_WallTorch_IsTorch = 1657;
constexpr int VR_WallTorch_OnWall = 1658;
constexpr int VR_WallTorch_SetShootable = 1659;
constexpr int VR_WallTorch_Head = 1660;
constexpr int VR_WallTorch_Show = 1661;
constexpr int VR_WallTorch_Crackle = 1662;
constexpr int VR_WallTorch_Box = 1663;
constexpr int VR_WallTorch_Take = 1664;
constexpr int VR_WallTorch_HitDir = 1665;
constexpr int VR_WallTorch_MountOff = 1666;
constexpr int VR_WallTorch_KnockOff = 1667;
constexpr int VR_WallTorch_Shot = 1668;
constexpr int VR_WallTorch_GripFresh = 1669;
constexpr int VR_WallTorch_CanGrip = 1670;
constexpr int VR_WallTorch_Grip = 1671;
constexpr int VR_WallTorch_Handtouch = 1672;
constexpr int VR_WallTorch_StickDist = 1673;
constexpr int VR_WallTorch_NearHand = 1674;
constexpr int VR_WallTorch_GrabCandidate = 1675;
constexpr int VR_WallTorch_HandFrame = 1676;
constexpr int VR_WallTorch_ForceGrabbable = 1677;
constexpr int VR_WallTorch_StartDying = 1678;
constexpr int VR_WallTorch_GoOut = 1679;
constexpr int VR_WallTorch_Relight = 1680;
constexpr int VR_FireSpot = 1681;
constexpr int VR_AD_FireSpot = 1682;
constexpr int VR_FlameProp_Hot = 1683;
constexpr int VR_WallTorch_FireAt = 1684;
constexpr int VR_WallTorch_Think = 1685;
constexpr int VR_WallTorch_Used = 1686;
constexpr int VR_WallTorch_Touch = 1687;
constexpr int VR_FlameProp_Centre = 1688;
constexpr int VR_FlameProp_Think = 1689;
constexpr int VR_FlameProp_Touch = 1690;
constexpr int VR_WallTorch_LiveCrackle = 1691;
constexpr int VR_FlameProp_Setup = 1692;
constexpr int VR_WallTorch_Melee = 1693;
constexpr int VR_WallTorch_Setup = 1694;
constexpr int VR_Fire_SupportGone = 25223;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blow_with_the_grip_closed {55279}; // "a blow with the grip closed"
constexpr game::StrImm a_burning_torch {55307}; // "a burning torch"
constexpr game::StrImm a_flame {55309}; // "a flame"
constexpr game::StrImm a_hit {54632}; // "a hit"
constexpr game::StrImm a_large_flame {55308}; // "a large flame"
constexpr game::StrImm a_lava_ball {55311}; // "a lava ball"
constexpr game::StrImm a_torch_on_its_wall {55312}; // "a torch on its wall"
constexpr game::StrImm ambience_fire1_wav {55271}; // "ambience/fire1.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fireball {55310}; // "fireball"
constexpr game::StrImm fisthit_wav {53746}; // "fisthit.wav"
constexpr game::StrImm flameprop_s_g_at_v_nl {55322}; // "flameprop: %s (%g) at %v\n"
constexpr game::StrImm forcegrab {54164}; // "forcegrab"
constexpr game::StrImm its_blows_spent {55283}; // "its blows spent"
constexpr game::StrImm lava {55304}; // "lava"
constexpr game::StrImm let_go_of {55284}; // "let go of"
constexpr game::StrImm light_torch_small_walltorch {55270}; // "light_torch_small_walltorch"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm near_1f_cm_2f_s_after {55281}; // "near, %.1f cm; %.2f s after the press, the hand at %.1f m/s"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_flame2_mdl {55323}; // "progs/flame2.mdl"
constexpr game::StrImm progs_vrtorch_mdl {55272}; // "progs/vrtorch.mdl"
constexpr game::StrImm touched {54656}; // "touched"
constexpr game::StrImm vr_nail_sizzle1_wav {55324}; // "vr/nail_sizzle1.wav"
constexpr game::StrImm vr_nail_sizzle2_wav {55325}; // "vr/nail_sizzle2.wav"
constexpr game::StrImm vr_torch_hit_wav {55278}; // "vr/torch_hit.wav"
constexpr game::StrImm vr_torch_light_wav {55291}; // "vr/torch_light.wav"
constexpr game::StrImm vr_torch_out_wav {55285}; // "vr/torch_out.wav"
constexpr game::StrImm vr_torch_pull_wav {55273}; // "vr/torch_pull.wav"
constexpr game::StrImm walltorch_blow_g_of_g_nl {55318}; // "walltorch: blow %g of %g\n"
constexpr game::StrImm walltorch_dying_s_at_2f_s {55282}; // "walltorch: dying (%s) at %.2f s, fire %.2f, gone in %.1f s\n"
constexpr game::StrImm walltorch_into_the_water_nl {55313}; // "walltorch: into the water\n"
constexpr game::StrImm walltorch_knocked_off_its_wall_by {55274}; // "walltorch: knocked off its wall by %s along %v\n"
constexpr game::StrImm walltorch_lit_again_from_s_nl {55292}; // "walltorch: lit again from %s\n"
constexpr game::StrImm walltorch_out_at_2f_s_nl {55289}; // "walltorch: out at %.2f s\n"
constexpr game::StrImm walltorch_taken_again_at_fire_2f {55317}; // "walltorch: taken again at fire %.2f: it burns up again\n"
constexpr game::StrImm walltorch_taken_immediately_s_nl {55280}; // "walltorch: taken immediately (%s)\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{


// vr_walltorch.qc:47
float VR_WallTorch_IsTorch (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_IsTorch);
	return QCPP_SEQ (E (t)->classname, qstr::light_torch_small_walltorch);
}

// vr_walltorch.qc:52
float VR_WallTorch_OnWall (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_OnWall);
	return QCPP_SEQ (E (t)->classname, qstr::light_torch_small_walltorch) && (E (t)->wt_state == 0.0f);
}

// vr_walltorch.qc:70
void VR_WallTorch_SetShootable (Ent t, float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_SetShootable);
	if (!QI (xOn))
	{
		t.set (&qfields::takedamage, qk::DAMAGE_NO);
		t.set (&qfields::health, 0.0f);
		t.set (&qfields::vr_shot_radius, 0.0f);
		return;
	}
	// (not DAMAGE_AIM: no monster aims its shots at a torch)
	t.set (&qfields::takedamage, qk::DAMAGE_YES);
	// (dead meat: it is never dealt any)
	t.set (&qfields::health, -1.0f);
	t.set (&qfields::vr_shot_radius, qk::VR_WALLTORCH_SHOT_RADIUS);
}

// vr_walltorch.qc:89
glm::vec3 VR_WallTorch_Head (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Head);
	if (E (t)->wt_state == 0.0f)
	{
		return E (t)->origin + glm::vec3 (0.0f, 0.0f, 2.0f);
	}
	glm::vec3 v0 = E (t)->origin;
	v0 = v0 + bi::modelpoint (t, E (t)->angles, qk::WT_HEAD);
	return v0;
}

// vr_walltorch.qc:99
void VR_WallTorch_Show (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Show);
	if (E (t)->wt_state == 0.0f)
	{
		t.set (&qfields::frame, qk::WT_WALL_FRAME);
		t.set (&qfields::skin, 0.0f);
		return;
	}
	if (E (t)->wt_fire > 0.0f)
	{
		t.set (&qfields::frame, qbi::max_ (1.0f, qbi::min_ (qk::WT_LEVELS, qbi::ceil (E (t)->wt_fire * qk::WT_LEVELS))));
		t.set (&qfields::skin, 0.0f);
		return;
	}
	t.set (&qfields::frame, 0.0f);
	t.set (&qfields::skin, 1.0f);
}

// vr_walltorch.qc:119
void VR_WallTorch_Crackle (Ent t, float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Crackle);
	if (xOn == E (t)->wt_crackle)
	{
		return;
	}
	t.set (&qfields::wt_crackle, xOn);
	if (xOn != 0.0f)
	{
		qc::sound (t, qk::CHAN_BODY, qstr::ambience_fire1_wav, 0.5f, qk::ATTN_STATIC);
		return;
	}
	qc::sound (t, qk::CHAN_BODY, qstr::misc_null_wav, 0.5f, qk::ATTN_STATIC);
}

// vr_walltorch.qc:141
void VR_WallTorch_Box (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Box);
	float ternary, ternary_77520, ternary_77521;
	glm::vec3 c;
	glm::vec3 lo = bi::modelbounds (t, 0.0f);
	glm::vec3 hi = bi::modelbounds (t, 1.0f);
	glm::vec3 mn = glm::vec3 (0.0f, 0.0f, 0.0f);
	glm::vec3 mx = glm::vec3 (0.0f, 0.0f, 0.0f);
	float i = 0.0f;
	while (frame.turn () && (i < 8.0f))
	{
		if ((float)((int)i & (int)1.0f) != 0.0f)
		{
			ternary = hi.x;
		}
		else
		{
			ternary = lo.x;
		}
		c.x = ternary;
		if ((float)((int)i & (int)2.0f) != 0.0f)
		{
			ternary_77520 = hi.y;
		}
		else
		{
			ternary_77520 = lo.y;
		}
		c.y = ternary_77520;
		if ((float)((int)i & (int)4.0f) != 0.0f)
		{
			ternary_77521 = hi.z;
		}
		else
		{
			ternary_77521 = lo.z;
		}
		c.z = ternary_77521;
		glm::vec3 p = bi::modelpoint (t, E (t)->angles, c);
		if (i == 0.0f)
		{
			mn = p;
			mx = p;
		}
		else
		{
			mn.x = qbi::min_ (mn.x, p.x);
			mn.y = qbi::min_ (mn.y, p.y);
			mn.z = qbi::min_ (mn.z, p.z);
			mx.x = qbi::max_ (mx.x, p.x);
			mx.y = qbi::max_ (mx.y, p.y);
			mx.z = qbi::max_ (mx.z, p.z);
		}
		i = i + 1.0f;
	}
	bi::setsize (t, mn, mx);
}

// vr_walltorch.qc:175
void VR_WallTorch_Take (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Take);
	t.set (&qfields::wt_state, 1.0f);
	// (off its wall, however: a hand, a hit, an impact)
	t.set (&qfields::vr_mount, 0.0f);
	t.set (&qfields::wt_hits, 0.0f);
	t.set (&qfields::wt_dying, 0.0f);
	t.set (&qfields::wt_fire, 1.0f);
	t.set (&qfields::wt_last, G->time);
	bi::setmodel (t, qstr::progs_vrtorch_mdl);
	// upright as it hung (its +x up: an alias model's pitch is inverted)
	QSETF (t, fld::angles_x, 145795, 90.0f);
	QSETF (t, fld::angles_z, 145797, 0.0f);
	qc::VR_WallTorch_Box (t);
	t.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	t.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	t.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	t.set (&qfields::touch, game::Fn (fnum::VR_WallTorch_Touch));
	// nothing to take (VR_Carry_Setup keeps it as carry_use)
	t.set (&qfields::handtouch, game::Fn (fnum::SUB_Null));
	t.set (&qfields::flags, (float)((int)E (t)->flags | (int)qk::FL_FORCEGRABBABLE));
	t.set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	t.set (&qfields::owner, G->world);
	qc::SetThrownWeaponDealDamage (t, 0.0f);
	qc::SetThrownWeaponDisappearOnHit (t, 0.0f);
	qc::VR_Carry_Setup (t);
	// (a taken torch is a prop: shots and missiles go past it as before)
	qc::VR_WallTorch_SetShootable (t, 0.0f);
	t.set (&qfields::think, game::Fn (fnum::VR_WallTorch_Think));
	t.set (&qfields::nextthink, G->time + 0.100000001f);
	qc::VR_WallTorch_Show (t);
	qc::sound (t, qk::CHAN_AUTO, qstr::vr_torch_pull_wav, 0.899999976f, qk::ATTN_NORM);
	qc::VR_WallTorch_Crackle (t, 1.0f);
	bi::setorigin (t, E (t)->origin);
}

// vr_walltorch.qc:219
glm::vec3 VR_WallTorch_HitDir (Ent t, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_HitDir);
	glm::vec3 ternary, ternary_77510;
	if (by == G->world)
	{
		ternary = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	else
	{
		ternary = E (by)->velocity;
	}
	glm::vec3 vel = ternary;
	if (qbi::vlen (vel) > qk::VR_WALLTORCH_HIT_SPEED)
	{
		return vel;
	}
	if ((float)((int)E (by)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		ternary_77510 = E (by)->origin + E (by)->view_ofs;
	}
	else
	{
		ternary_77510 = 0.5f * (E (by)->absmin + E (by)->absmax);
	}
	glm::vec3 from = ternary_77510;
	return E (t)->origin - from;
}

// vr_walltorch.qc:233
void VR_WallTorch_MountOff (Ent self, Ent xBy, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_MountOff);
	glm::vec3 ternary;
	// attachfall: by the world, its wall was carved away at its mount (VR_Fire_SupportGone): nothing struck it, so it
	// comes off still lit and drops as a prop, eased off what is left of the wall (xDir: the way off it)
	if (xBy == G->world)
	{
		qc::VR_WallTorch_Take (self);
		self.set (&qfields::velocity, xDir * 30.0f);
		self.set (&qfields::vr_spin, qbi::normalize (xDir + glm::vec3 (0.0f, 0.0f, 0.5f)) * 2.0f);
		bi::setorigin (self, self->origin);
		return;
	}
	if (qc::VR_Grenade_Is (xBy) != 0.0f)
	{
		ternary = xDir;
	}
	else
	{
		ternary = qc::VR_WallTorch_HitDir (self, xBy);
	}
	qc::VR_WallTorch_KnockOff (self, xBy, ternary);
}

// vr_walltorch.qc:238
void VR_WallTorch_KnockOff (Ent t, Ent by, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_KnockOff);
	float ternary_77516;
	int ternary, ternary_77514;
	glm::vec3 ternary_77517, v1;
	// (on its wall: the foot of its flame)
	glm::vec3 head = qc::VR_WallTorch_Head (t);
	glm::vec3 flat = dir;
	// (it is on a wall: what sends it off is the way across the room; the up below is its coming out)
	flat.z = 0.0f;
	glm::vec3 away = qbi::normalize (flat);
	if (qveq (away, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// (nothing to aim at: it comes off straight up)
		away = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	if (by == G->world)
	{
		ternary = qstr::a_hit.id ();
	}
	else
	{
		if (QI (QCPP_SNE (E (by)->classname, qstr::empty)))
		{
			ternary_77514 = E (by)->classname.id ();
		}
		else
		{
			ternary_77514 = E (by)->model.id ();
		}
		ternary = ternary_77514;
	}
	bi::dprint (bi::sprintf (qstr::walltorch_knocked_off_its_wall_by, ternary, away));
	// (still lit: wt_fire 1; its wall light goes with its frame: vr_emissive.cpp walltorch::onWall)
	qc::VR_WallTorch_Take (t);
	if (by == G->world)
	{
		ternary_77516 = 0.0f;
	}
	else
	{
		ternary_77516 = qbi::vlen (E (by)->velocity);
	}
	float bySpeed = ternary_77516;
	// t.velocity = away * VR_WALLTORCH_KNOCK_SPEED + '0 0 1' * VR_WALLTORCH_KNOCK_UP +
	glm::vec3 v0 = (away * qk::VR_WALLTORCH_KNOCK_SPEED) + glm::vec3 (0.0f, 0.0f, 70.0f);
	if (bySpeed > 0.0f)
	{
		v1 = qbi::normalize (E (by)->velocity);
		ternary_77517 = v1 * qbi::min_ (qk::VR_WALLTORCH_CARRY_SPEED, bySpeed * 0.5f);
	}
	else
	{
		ternary_77517 = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	t.set (&qfields::velocity, v0 + ternary_77517);
	t.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	v0 = away + glm::vec3 (0.0f, 0.0f, 0.5f);
	v1 = glm::vec3 (1.0f, 1.0f, 0.0f) * qc::crandom ();
	t.set (&qfields::vr_spin, qbi::normalize (v0 + v1) * qk::VR_WALLTORCH_KNOCK_SPIN);
	bi::setorigin (t, E (t)->origin);
	qc::sound (t, qk::CHAN_AUTO, qstr::vr_torch_hit_wav, 1.0f, qk::ATTN_NORM);
	// embers off the hit
	bi::particle2 (head, away * 90.0f, qk::QVR_PARTICLE_PRESET_LAVASPIKE, 12.0f);
	bi::particle2 (head, away * 60.0f, qk::QVR_PARTICLE_PRESET_SPARKS, 6.0f);
}

// vr_walltorch.qc:270
float VR_WallTorch_Shot (Ent targ, Ent inflictor, Ent attacker, float damage, float xMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Shot);
	float t0 = !qbi::cvar_hget (G->cvarh_vr_walltorch_shot);
	bool t1 = damage <= 0.0f;
	if (t0 || t1)
	{
		return 0.0f;
	}
	// if(xMelee && (attacker.flags & FL_CLIENT) && (hit_hand == cVR_MainHand || hit_hand == cVR_OffHand) &&
	t0 = xMelee != 0.0f;
	if (QI (t0))
	{
		t0 = (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT);
	}
	if ((xMelee && t0) && ((G->hit_hand == qk::cVR_MainHand) || (G->hit_hand == qk::cVR_OffHand)) &&
	    qc::VR_WallTorch_CanGrip (targ, attacker, G->hit_hand))
	{
		qc::VR_WallTorch_Grip (targ, attacker, G->hit_hand, qstr::a_blow_with_the_grip_closed);
		return 1.0f;
	}
	int by = inflictor.ofs ();
	if ((by == G->world.ofs ()) || (by == attacker.ofs ()))
	{
		// (a hitscan shot's damage comes from the player himself)
		by = attacker.ofs ();
	}
	qc::VR_WallTorch_KnockOff (targ, Ent (by), qc::VR_WallTorch_HitDir (targ, Ent (by)));
	return 1.0f;
}

// vr_walltorch.qc:295
float VR_WallTorch_GripFresh (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_GripFresh);
	if (qc::VR_Carry_GripPressed (xPlayer, xHand) != 0.0f)
	{
		return 1.0f;
	}
	float t5 = (!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) *
	           (xHand != qk::cVR_OffHand);
	bool t8 = !(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING);
	float t0 = !(t5 + ((!t8) * (xHand == qk::cVR_OffHand)));
	if (!QI (t0))
	{
		t5 = G->time - ((E (xPlayer)->mainhand_lastgrabtime * (xHand != qk::cVR_OffHand)) +
		                (E (xPlayer)->offhand_lastgrabtime * (xHand == qk::cVR_OffHand)));
		t5 = t5 > qbi::cvar_hget (G->cvarh_vr_walltorch_grab_time);
	}
	if (t0 || t5 ||
	    !(!(float)((int)E (xPlayer)->vrbits0 &
	               (int)(xHand == qk::cVR_MainHand ? qk::QVR_VRBITS0_MAINHAND_CLIMBING : qk::QVR_VRBITS0_OFFHAND_CLIMBING))))
	{
		// (not a hand holding a ledge)
		return 0.0f;
	}
	// (m/s: the controller's, in the play space)
	glm::vec3 vel = xHand == qk::cVR_OffHand ? E (xPlayer)->offhandvel : E (xPlayer)->handvel;
	return qbi::vlen (vel) < qk::VR_WALLTORCH_PUNCH_SPEED;
}

// vr_walltorch.qc:312
float VR_WallTorch_CanGrip (Ent t, Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_CanGrip);
	// (Item Pickup Mode Vanilla too: not a pickup)
	return (E (t)->wt_state == 0.0f) && qc::VR_WallTorch_GripFresh (xPlayer, xHand) &&
	       qc::VR_Hand_Free (xPlayer, xHand, 0.0f);
}

// vr_walltorch.qc:320
void VR_WallTorch_Grip (Ent t, Ent xPlayer, float xHand, game::Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Grip);
	qc::VR_WallTorch_Take (t);
	G->vr_carry_quiet = 1.0f;
	qc::VR_Carry_Start (xPlayer, xHand, t);
	G->vr_carry_quiet = 0.0f;
	bi::dprint (bi::sprintf (qstr::walltorch_taken_immediately_s_nl, xHow));
}

// vr_walltorch.qc:331
void VR_WallTorch_Handtouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Handtouch);
	int t0 = QI (QCPP_SNE (E (G->other)->classname, qstr::player));
	if (!t0)
	{
		F (OFS_RETURN) = qc::VRIsTouchingHandFake (G->other);
	}
	if (QF (t0) || F (OFS_RETURN))
	{
		return;
	}
	float hand = qc::VRGetTouchingHand (G->other);
	if (qc::VR_WallTorch_CanGrip (G->self, G->other, hand) != 0.0f)
	{
		qc::VR_WallTorch_Grip (G->self, G->other, hand, qstr::touched);
	}
}

// vr_walltorch.qc:351
float VR_WallTorch_StickDist (Ent t, glm::vec3 xAt)
{
	const FnFrame frame (fnum::VR_WallTorch_StickDist);
	glm::vec3 p = E (t)->origin;
	p.z = qbi::min_ (E (t)->origin.z + 3.0f, qbi::max_ (E (t)->origin.z - 14.0f, xAt.z));
	return qbi::vlen (xAt - p);
}

// vr_walltorch.qc:358
Ent VR_WallTorch_NearHand (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_NearHand);
	float t3 = F (80498); // (read before written on a path: the VM's slot)
	float t2;
	float t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_walltorch_reach));
	float reach = (t0 * qc::VRMetersToUnits ()) / 100.0f;
	if (reach <= 0.0f)
	{
		return G->world;
	}
	glm::vec3 hand = (self->handpos * float (xHand != qk::cVR_OffHand)) +
	                 (self->offhandpos * float (xHand == qk::cVR_OffHand));
	// (the caller's, kept)
	glm::vec3 oldForward = G->v_forward;
	glm::vec3 oldRight = G->v_right;
	glm::vec3 oldUp = G->v_up;
	bi::makevectors (
	    (self->handrot * float (xHand != qk::cVR_OffHand)) + (self->offhandrot * float (xHand == qk::cVR_OffHand)));
	float t90 = qc::VRMetersToUnits ();
	glm::vec3 fist = hand + (G->v_forward * (qk::VR_WALLTORCH_FIST_MIDDLE * t90));
	G->v_forward = oldForward;
	G->v_right = oldRight;
	G->v_up = oldUp;
	int best = G->world.ofs ();
	float bestD = reach;
	RadiusList inRange (hand, reach + 20.0f);
	int t = inRange.next ();
	while (frame.turn () && (t != G->world.ofs ()))
	{
		t2 = QCPP_SEQ (E (t)->classname, qstr::light_torch_small_walltorch);
		if (QI (t2))
		{
			t3 = E (t)->wt_state == 0.0f;
		}
		if (t2 && t3)
		{
			t2 = qc::VR_WallTorch_StickDist (Ent (t), hand);
			float d = qbi::min_ (t2, qc::VR_WallTorch_StickDist (Ent (t), fist));
			if (d <= bestD)
			{
				bestD = d;
				best = t;
			}
		}
		t = inRange.next ();
	}
	t2 = bestD * 100.0f;
	G->vr_wt_near_dist = t2 / qc::VRMetersToUnits ();
	return Ent (best);
}

// vr_walltorch.qc:394
float VR_WallTorch_GrabCandidate (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_GrabCandidate);
	if ((self->health <= 0.0f) || !qc::VR_WallTorch_GripFresh (self, xHand) || !qc::VR_Hand_Free (self, xHand, 0.0f))
	{
		return 0.0f;
	}
	int t = qc::VR_WallTorch_NearHand (self, xHand).ofs ();
	if (t == G->world.ofs () || !qc::VR_WallTorch_CanGrip (Ent (t), self, xHand))
	{
		return 0.0f;
	}
	G->vr_grab_ent = Ent (t);
	float t90 = qc::VRMetersToUnits ();
	G->vr_grab_dist = (G->vr_wt_near_dist * t90) / 100.0f;
	return 1.0f;
}

// vr_walltorch.qc:413
void VR_WallTorch_HandFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_HandFrame);
	const Ent self = game::self ();
	if (qc::VR_Grab_Answers (xHand, qk::VR_GRAB_TORCH) != 0.0f)
	{
		// VR_WallTorch_Grip(vr_grab_ent, self, xHand, sprintf("near, %.1f cm; %.2f s after the press, the hand at %.1f m/s", vr_wt_near_dist, time - VR_HandGrabUtil_Impl_
		float t4 = G->time - ((self->mainhand_lastgrabtime * (xHand != qk::cVR_OffHand)) +
		                      (self->offhand_lastgrabtime * (xHand == qk::cVR_OffHand)));
		F (OFS_RETURN) = qbi::vlen (xHand == qk::cVR_OffHand ? self->offhandvel : self->handvel);
		bi::sprintf (qstr::near_1f_cm_2f_s_after, G->vr_wt_near_dist, t4, F (OFS_RETURN));
		qc::VR_WallTorch_Grip (G->vr_grab_ent, G->self, xHand, game::Str (QI (F (OFS_RETURN))));
	}
}

// vr_walltorch.qc:422
float VR_WallTorch_ForceGrabbable (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_ForceGrabbable);
	if (!qbi::cvar_hget (G->cvarh_vr_walltorch_forcegrab) || !bi::propvalue (e, qstr::forcegrab))
	{
		return 0.0f;
	}
	if (E (e)->wt_state == 0.0f)
	{
		return 1.0f;
	}
	return (E (e)->solid != qk::SOLID_NOT) && (E (e)->carry_player == G->world) &&
	       ((float)((int)E (e)->flags & (int)qk::FL_ONGROUND) || (qbi::vlen (E (e)->velocity) < 300.0f));
}

// vr_walltorch.qc:439
void VR_WallTorch_StartDying (Ent t, float xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_StartDying);
	if (E (t)->wt_fire <= 0.0f || E (t)->wt_dying >= xWhy)
	{
		return;
	}
	t.set (&qfields::wt_dying, xWhy);
	bi::dprint (bi::sprintf (qstr::walltorch_dying_s_at_2f_s,
	                         xWhy == 2.0f ? qstr::its_blows_spent.id () : qstr::let_go_of.id (),
	                         G->time,
	                         E (t)->wt_fire,
	                         E (t)->wt_fire * qbi::cvar_hget (G->cvarh_vr_walltorch_die_time)));
}

// vr_walltorch.qc:450
void VR_WallTorch_GoOut (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_GoOut);
	t.set (&qfields::wt_fire, 0.0f);
	t.set (&qfields::wt_dying, 0.0f);
	t.set (&qfields::wt_out_time, G->time);
	qc::VR_WallTorch_Crackle (t, 0.0f);
	qc::sound (t, qk::CHAN_AUTO, qstr::vr_torch_out_wav, 0.800000012f, qk::ATTN_NORM);
	// particle2(VR_WallTorch_Head(t), '0 0 20', QVR_PARTICLE_PRESET_SMOKE, 4);
	QSETV (OFS_PARM0, qc::VR_WallTorch_Head (t));
	QSETV (OFS_PARM1, glm::vec3 (0.0f, 0.0f, 20.0f));
	F (OFS_PARM2) = 4.0f;
	F (OFS_PARM3) = 4.0f;
	QCPP_BUILTIN (146365, 4, 67); // particle2
	qc::VR_WallTorch_Show (t);
	bi::dprint (bi::sprintf (qstr::walltorch_out_at_2f_s_nl, G->time));
}

// vr_walltorch.qc:462
void VR_WallTorch_Relight (Ent t, game::Str xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Relight);
	// t.wt_fire = max(t.wt_fire, 1 / WT_LEVELS);
	t.set (&qfields::wt_fire, qbi::max_ (E (t)->wt_fire, 0.0625f));
	t.set (&qfields::wt_hits, 0.0f);
	t.set (&qfields::wt_dying, 0.0f);
	t.set (&qfields::wt_last, G->time);
	qc::sound (t, qk::CHAN_AUTO, qstr::vr_torch_light_wav, 0.800000012f, qk::ATTN_NORM);
	qc::VR_WallTorch_Crackle (t, 1.0f);
	qc::VR_WallTorch_Show (t);
	bi::dprint (bi::sprintf (qstr::walltorch_lit_again_from_s_nl, xFrom));
}

// vr_walltorch.qc:483
void VR_FireSpot (Ent self, float xLarge)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FireSpot);
	if (G->vr_fire_spots >= qk::VR_FIRE_SPOTS_MAX)
	{
		return;
	}
	game::ref (G->vr_fire_spot, (G->vr_fire_spots * 3.0f) / 3.0f) = self->origin;
	game::ref (G->vr_fire_spot_large, G->vr_fire_spots) = xLarge;
	G->vr_fire_spots = G->vr_fire_spots + 1.0f;
}

// vr_walltorch.qc:496
void VR_AD_FireSpot (Ent self, float xLarge)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_FireSpot);
	if (!(float)((int)self->spawnflags & (int)1.0f) && QCPP_SEQ (self->targetname, qstr::empty))
	{
		qc::VR_FireSpot (self, xLarge);
	}
}

// attachfall: the solid a map's torch or flame at xAt was mounted on is gone, carved away (the engine's
// vr_carvesupport.cpp, once for each). A wall torch still on its wall there comes off it (its mount's detach rule, by
// the world: VR_WallTorch_MountOff drops it, xAway the way off its wall); a static flame there burns nothing from now:
// its fire spot's kind is -1, out (vr_burning's loops over the spots pass it; the client puts its flame out from the
// same carve). The spots are made anew by every load's spawns (a save keeps only their count), so nothing of this is
// saved: the engine tells it again after a load, from the carved world the save restores. Returns the fire spots that
// still burn (the engine's report and test).
float VR_Fire_SupportGone (glm::vec3 xAt, glm::vec3 xAway)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Fire_SupportGone);
	for (Ent t = bi::find (G->world, fld::classname, qstr::light_torch_small_walltorch); t != G->world;
	     t = bi::find (t, fld::classname, qstr::light_torch_small_walltorch))
	{
		frame.loop ();
		if (E (t)->vr_mount != 0.0f && qbi::vlen (E (t)->origin - xAt) < 1.0f)
		{
			qc::VR_Mount_Detach (t.ofs (), G->world.ofs (), xAway);
		}
	}
	const int spots = static_cast<int> (G->vr_fire_spots);
	float burning = 0.0f;
	for (int i = 0; i < spots; i++)
	{
		if (qbi::vlen (G->vr_fire_spot[i] - xAt) < 1.0f)
		{
			G->vr_fire_spot_large[i] = -1.0f;
		}
		burning += G->vr_fire_spot_large[i] >= 0.0f ? 1.0f : 0.0f;
	}
	return burning;
}

// vr_walltorch.qc:506
float VR_FlameProp_Hot (Ent f, glm::vec3 p)
{
	const FnFrame frame (fnum::VR_FlameProp_Hot);
	glm::vec3 o = E (f)->origin;
	if (E (f)->vr_flameprop == 3.0f)
	{
		return float (
		    qc::VR_PointSegmentDistance (p, o + glm::vec3 (0.0f, 0.0f, 6.0f), o + glm::vec3 (0.0f, 0.0f, 13.0f)) < 3.0f);
	}
	if (E (f)->vr_flameprop == 2.0f)
	{
		return float (
		    qc::VR_PointSegmentDistance (p, o + glm::vec3 (0.0f, 0.0f, -6.0f), o + glm::vec3 (0.0f, 0.0f, 32.0f)) < 12.0f);
	}
	return float (
	    qc::VR_PointSegmentDistance (p, o + glm::vec3 (0.0f, 0.0f, -6.0f), o + glm::vec3 (0.0f, 0.0f, 12.0f)) < 9.0f);
}

// vr_walltorch.qc:522
game::Str VR_WallTorch_FireAt (Ent t, glm::vec3 xHead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_FireAt);
	float t1 = F (80502); // (read before written on a path: the VM's slot)
	float i, t0;
	int f, ternary, e;
	glm::vec3 o, h;
	if (bi::pointcontents (xHead) == qk::CONTENT_LAVA)
	{
		return qstr::lava;
	}
	// (svtickopt) the spots straight from their arrays, one too far for any test below passed over: the same answer
	// (each test is a segment reaching at most 32 units from the spot, by under 12: 44 units), without the arrays'
	// getters and the segment tests for every flame of the map (a blade lying in AD's crypts tested ~200 flames at each
	// of its metal points every tick). Then the loop below only checks its end, as the walk's last pass did.
	i = 0.0f;
	if (G->vr_fire_spots <= 256.0f && !((int)sv_perf_off.value & 65536)) // (sv_perf_off 65536: the walk, as before)
	{
		constexpr float farSq = 50.0f * 50.0f;
		for (int k = 0; static_cast<float> (k) < G->vr_fire_spots; k++)
		{
			frame.loop ();
			const float large = G->vr_fire_spot_large[k];
			if (large == 3.0f || large < 0.0f)
				continue; // a candle: nails only; -1: out, its support carved away (VR_Fire_SupportGone)
			const glm::vec3 spot = G->vr_fire_spot[k];
			const glm::vec3 d = xHead - spot;
			if (qdot (d, d) > farSq)
				continue;
			if (large == 2.0f)
			{
				if (qc::VR_PointSegmentDistance (xHead,
				                                 spot + glm::vec3 (0.0f, 0.0f, 1.0f),
				                                 spot + glm::vec3 (0.0f, 0.0f, 16.0f)) < 6.0f)
					return qstr::a_burning_torch;
				continue;
			}
			if (large == 1.0f)
			{
				if (qc::VR_PointSegmentDistance (xHead,
				                                 spot + glm::vec3 (0.0f, 0.0f, -6.0f),
				                                 spot + glm::vec3 (0.0f, 0.0f, 32.0f)) < 12.0f)
					return qstr::a_large_flame;
				continue;
			}
			if (qc::VR_PointSegmentDistance (xHead,
			                                 spot + glm::vec3 (0.0f, 0.0f, -6.0f),
			                                 spot + glm::vec3 (0.0f, 0.0f, 12.0f)) < 9.0f)
				return qstr::a_flame;
		}
		i = G->vr_fire_spots;
	}
	for (;;)
	{
		frame.loop ();
		if (!(i < G->vr_fire_spots))
			break;
		o = game::at (G->vr_fire_spot, (i * 3.0f) / 3.0f);
		t0 = (F (OFS_RETURN) = game::at (G->vr_fire_spot_large, i)) == 3.0f || F (OFS_RETURN) < 0.0f; // (-1: out, as above)
		if (QI (t0))
		{
			// a candle: nails only
		}
		else
		{
			t0 = game::at (G->vr_fire_spot_large, i) == 2.0f;
			if (QI (t0))
			{
				t0 = qc::VR_PointSegmentDistance (xHead, o + glm::vec3 (0.0f, 0.0f, 1.0f), o + glm::vec3 (0.0f, 0.0f, 16.0f)) <
				     6.0f;
				if (!QI (t0))
					goto s146511;
				return qstr::a_burning_torch;
			}
			t0 = game::at (G->vr_fire_spot_large, i) == 1.0f;
			if (QI (t0))
			{
				t0 = qc::VR_PointSegmentDistance (xHead, o + glm::vec3 (0.0f, 0.0f, -6.0f), o + glm::vec3 (0.0f, 0.0f, 32.0f)) <
				     12.0f;
				if (!QI (t0))
					goto s146511;
				return qstr::a_large_flame;
			}
			t0 = qc::VR_PointSegmentDistance (xHead, o + glm::vec3 (0.0f, 0.0f, -6.0f), o + glm::vec3 (0.0f, 0.0f, 12.0f)) <
			     9.0f;
			if (QI (t0))
			{
				return qstr::a_flame;
			}
		}
	s146511:
		i = i + 1.0f;
	}
	f = bi::find (G->world, fld::classname, qstr::fireball).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!f)
			break;
		// (misc_fireball's spawner, in the lava, has no model)
		t0 = QCPP_SNE (E (f)->model, qstr::empty);
		if (QI (t0))
		{
			t1 = qbi::vlen (E (f)->origin - xHead) < 16.0f;
		}
		if (t0 && t1)
		{
			return qstr::a_lava_ball;
		}
		f = bi::find (Ent (f), fld::classname, qstr::fireball).ofs ();
	}
	f = bi::findflags (G->world, fld::vr_flameprop, 3.0f).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!f)
			break;
		t0 = f != t.ofs ();
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_FlameProp_Hot (Ent (f), xHead);
		}
		if (t0 && F (OFS_RETURN))
		{
			if (E (f)->vr_flameprop == 2.0f)
			{
				ternary = qstr::a_large_flame.id ();
				return game::Str (ternary);
			}
			ternary = qstr::a_flame.id ();
			return game::Str (ternary);
		}
		f = bi::findflags (Ent (f), fld::vr_flameprop, 3.0f).ofs ();
	}
	e = bi::find (G->world, fld::classname, qstr::light_torch_small_walltorch).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// (a torch's head is well within it of its origin)
		t0 = e == t.ofs ();
		if (!QI (t0))
		{
			t1 = qbi::vlen (E (e)->origin - xHead) > 64.0f;
		}
		if (t0 || t1)
		{
		}
		else
		{
			if (E (e)->wt_state == 0.0f)
			{
				t0 = qc::VR_PointSegmentDistance (xHead,
				                                  E (e)->origin + glm::vec3 (0.0f, 0.0f, 2.0f),
				                                  E (e)->origin + glm::vec3 (0.0f, 0.0f, 20.0f)) < 6.0f;
				if (!QI (t0))
					goto s146608;
				return qstr::a_torch_on_its_wall;
			}
			if (E (e)->wt_fire >= 0.25f)
			{
				h = qc::VR_WallTorch_Head (Ent (e));
				t0 = qc::VR_PointSegmentDistance (xHead, h, h + (glm::vec3 (0.0f, 0.0f, 1.0f) * (16.0f * E (e)->wt_fire))) <
				     5.0f;
				if (QI (t0))
				{
					return qstr::a_burning_torch;
				}
			}
		}
	s146608:
		e = bi::find (Ent (e), fld::classname, qstr::light_torch_small_walltorch).ofs ();
	}
	return qstr::empty;
}

// vr_walltorch.qc:603
void VR_WallTorch_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Think);
	float dt, held, c, t0;
	int t, ternary, from, t1;
	glm::vec3 head;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 146616);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	t = G->self.ofs ();
	if (E (t)->wt_state != 1.0f)
	{
		return;
	}
	dt = qbi::min_ (0.5f, qbi::max_ (0.0f, G->time - E (t)->wt_last));
	Ent (t).set (&qfields::wt_last, G->time);
	head = qc::VR_WallTorch_Head (Ent (t));
	t0 = E (t)->carry_player != G->world;
	if (!QI (t0))
	{
		t1 = QI (E (t)->fg_state == 1.0f);
	}
	held = t0 || QF (t1);
	if (!QI (held))
	{
		// (lying in lava, it burns as if held)
		held = bi::pointcontents (head) == qk::CONTENT_LAVA;
	}
	// The first spark starts at 1/16 strength. While the lighter is still touching a
	// loose torch let it grow, otherwise it repeatedly goes out and plays the strike.
	const bool relight = qbi::cvar_hget (G->cvarh_vr_walltorch_relight) != 0.f;
	const bool atLighter = relight && (!held || E (t)->wt_fire <= 0.f || E (t)->wt_dying == 2.f) &&
	                       qvr::lighter::touchesTorch (qvr::ServerCtx {}, head);
	if (atLighter)
		held = 1.f;
	t0 = E (t)->carry_player == G->world;
	if (QI (t0))
	{
		t1 = QI (E (t)->fg_state != 1.0f);
	}
	if (t0 && QF (t1))
	{
		// (where it lies, as it lies)
		qc::VR_WallTorch_Box (Ent (t));
	}
	if (E (t)->wt_fire > 0.0f)
	{
		c = bi::pointcontents (head);
		if ((c == qk::CONTENT_WATER) || (c == qk::CONTENT_SLIME))
		{
			bi::dprint (qstr::walltorch_into_the_water_nl);
			qc::VR_WallTorch_GoOut (Ent (t));
			bi::particle2 (head, glm::vec3 (0.0f, 0.0f, 30.0f), qk::QVR_PARTICLE_PRESET_BIGSMOKE, 6.0f);
			return;
		}
		if ((E (t)->wt_dying == 1.0f) && held)
		{
			Ent (t).set (&qfields::wt_dying, 0.0f);
			bi::dprint (bi::sprintf (qstr::walltorch_taken_again_at_fire_2f, E (t)->wt_fire));
		}
		else if ((!E (t)->wt_dying) && (!held))
		{
			qc::VR_WallTorch_StartDying (Ent (t), 1.0f);
		}
		if (E (t)->wt_dying != 0.0f)
		{
			t0 = E (t)->wt_fire;
			t1 = QI (dt / qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_walltorch_die_time)));
			t0 = t0 - QF (t1);
			Ent (t).set (&qfields::wt_fire, t0);
			if (!(E (t)->wt_fire <= 0.0f))
				goto s146740;
			qc::VR_WallTorch_GoOut (Ent (t));
			return;
		}
		if (E (t)->wt_fire < 1.0f)
		{
			// t.wt_fire = min(1, t.wt_fire + dt / WT_REGROW);
			Ent (t).set (&qfields::wt_fire, qbi::min_ (1.0f, E (t)->wt_fire + dt));
		}
	}
	else
	{
		t0 = (G->time - E (t)->wt_out_time) < 3.0f;
		if (QI (t0))
		{
			t1 = QI (qbi::random () < 0.25f);
		}
		if (t0 && QF (t1))
		{
			// out: a wisp of smoke a while
			bi::particle2 (head, glm::vec3 (0.0f, 0.0f, 12.0f), qk::QVR_PARTICLE_PRESET_SMOKE, 1.0f);
		}
	}
s146740:
	if (E (t)->wt_fire > 0.0f)
	{
		if (E (t)->carry_player != G->world)
		{
			ternary = E (t)->carry_player.ofs ();
		}
		else
		{
			ternary = qc::VR_Throw_Thrower (Ent (t)).ofs ();
		}
		qc::VR_Burn_TorchTouch (Ent (t), head, Ent (ternary));
	}
	qc::VR_Burn_OnYou (Ent (t), dt);
	if (relight && (E (t)->wt_fire <= 0.f || E (t)->wt_dying == 2.f))
	{
		from = qc::VR_WallTorch_FireAt (Ent (t), head).id ();
		// FireAt is also used to heat metal. Only a torch head can use this extra source.
		if (from == qstr::empty.id () && atLighter)
		{
			const float contents = bi::pointcontents (head);
			if (contents != qk::CONTENT_WATER && contents != qk::CONTENT_SLIME)
				from = game::Str::engine ("a lighter").id ();
		}
		if (QI (QCPP_SNE (from, qstr::empty)))
		{
			qc::VR_WallTorch_Relight (Ent (t), game::Str (from));
		}
	}
	qc::VR_WallTorch_Show (Ent (t));
}

// vr_walltorch.qc:683
void VR_WallTorch_Used (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Used);
	if (E (t)->wt_fire <= 0.0f)
	{
		return;
	}
	QSETF (t, fld::wt_hits, 146789, E (t)->wt_hits + 1.0f);
	float most = qbi::cvar_hget (G->cvarh_vr_walltorch_hits);
	bi::dprint (bi::sprintf (qstr::walltorch_blow_g_of_g_nl, E (t)->wt_hits, most));
	if ((most > 0.0f) && (E (t)->wt_hits >= most))
	{
		qc::VR_WallTorch_StartDying (t, 2.0f);
	}
}

// vr_walltorch.qc:703
void VR_WallTorch_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Touch);
	if (E (G->self)->wt_state == 0.0f)
	{
		if (!QI (qbi::cvar_hget (G->cvarh_vr_walltorch_shot)))
		{
			return;
		}
		if ((G->other == G->world) || QCPP_SEQ (E (G->other)->classname, qstr::player) ||
		    (float)((int)E (G->other)->flags & (int)qk::FL_MONSTER))
		{
			return;
		}
		if (qc::VR_Grenade_Is (G->other) != 0.0f)
		{
			qc::VR_Mount_Detach (G->self.ofs (), G->other.ofs (), qbi::normalize (E (G->other)->velocity));
			// a grenade contacts the touchable torch without detonating
			return;
		}
		qc::VR_Mount_Touch (G->self, G->other);
		return;
	}
	if ((E (G->self)->throwhit == qk::QVR_THROWHIT_NEVER_HIT) && E (G->other)->takedamage &&
	    (G->other != E (G->self)->owner))
	{
		// (yours, past the grace too)
		int t90 = qc::VR_Throw_Thrower (G->self).ofs ();
		qc::VR_Burn_FromThing (G->other, G->self, Ent (t90), E (G->self)->origin, E (G->self)->velocity);
	}
	qc::forcegrabbable_touch ();
}

// vr_walltorch.qc:750
glm::vec3 VR_FlameProp_Centre (Ent f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlameProp_Centre);
	glm::vec3 c = glm::vec3 (0.0f, 0.0f, 4.0f);
	if (E (f)->vr_flameprop == 3.0f)
	{
		c = glm::vec3 (0.0f, 0.0f, 10.0f);
	}
	else if (E (f)->vr_flameprop == 2.0f)
	{
		c = glm::vec3 (0.0f, 0.0f, 14.0f);
	}
	glm::vec3 v0 = E (f)->origin;
	v0 = v0 + bi::modelpoint (f, E (f)->angles, c);
	return v0;
}

// vr_walltorch.qc:766
void VR_FlameProp_Think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlameProp_Think);
	int ternary;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	if (self->wt_crackle == -1.0f)
	{
		qc::VR_WallTorch_Crackle (self, 1.0f);
	}
	if (bi::pointcontents (qc::VR_FlameProp_Centre (self)) == qk::CONTENT_WATER)
	{
		// (under water it burns nothing; out again, it does)
		return;
	}
	if (self->carry_player != G->world)
	{
		ternary = self->carry_player.ofs ();
	}
	else
	{
		ternary = qc::VR_Throw_Thrower (self).ofs ();
	}
	int by = ternary;
	if (by != G->world.ofs ())
	{
		QSETV (OFS_RETURN, qc::VR_FlameProp_Centre (self));
		qc::VR_Burn_TorchTouch (self, QV (OFS_RETURN), Ent (by));
	}
}

// vr_walltorch.qc:786
void VR_FlameProp_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlameProp_Touch);
	if (((E (G->self)->throwhit == qk::QVR_THROWHIT_NEVER_HIT) && E (G->other)->takedamage) && G->other != E (G->self)->owner)
	{
		int t90 = qc::VR_Throw_Thrower (G->self).ofs ();
		qc::VR_Burn_Ignite (G->other, Ent (t90), E (G->self)->origin, E (G->self)->velocity, qk::VR_BURN_BLOW);
	}
	qc::forcegrabbable_touch ();
}

// vr_walltorch.qc:796
void VR_WallTorch_LiveCrackle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_LiveCrackle);
	qc::VR_WallTorch_Crackle (self, 1.0f);
	self.set (&qfields::think, game::Fn (fnum::SUB_Null));
}

// vr_walltorch.qc:805
void VR_FlameProp_Setup (Ent self, float xKind, float xCrackle)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlameProp_Setup);
	float ternary;
	self.set (&qfields::vr_flameprop, xKind);
	QSETF (self, fld::angles_x, 146941, 0.0f);
	QSETF (self, fld::angles_z, 146943, 0.0f);
	// (its Quake box round its model: the hand and a force grab find it by its drawn shape)
	qc::VR_WallTorch_Box (self);
	self.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	// (hangs where placed: VR_Carry_Loose makes it a falling prop once let go of)
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::flags,
	          (float)((int)(float)((int)self->flags | (int)qk::FL_FORCEGRABBABLE) | (int)qk::FL_EASYHANDTOUCH));
	self.set (&qfields::touch, game::Fn (fnum::VR_FlameProp_Touch));
	// nothing to take (VR_Carry_Setup keeps it as carry_use)
	self.set (&qfields::handtouch, game::Fn (fnum::SUB_Null));
	self.set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	self.set (&qfields::owner, G->world);
	qc::SetThrownWeaponDealDamage (self, 0.0f);
	qc::SetThrownWeaponDisappearOnHit (self, 0.0f);
	qc::VR_Carry_Setup (self);
	if (xKind != 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::VR_FlameProp_Think));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	bi::setorigin (self, self->origin);
	// (VR_FlameProp_Think plays it)
	if (xCrackle != 0.0f)
	{
		ternary = -1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	self.set (&qfields::wt_crackle, ternary);
	bi::dprint (bi::sprintf (qstr::flameprop_s_g_at_v_nl, self->classname.bits (), xKind, self->origin));
}

// vr_walltorch.qc:838
float VR_WallTorch_Melee (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Melee);
	int t = qc::VR_Carry_Held (G->self, xHand).ofs ();
	if (((t == G->world.ofs ()) || !qc::VR_WallTorch_IsTorch (Ent (t))) || E (t)->wt_state != 1.0f)
	{
		return 0.0f;
	}
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_walltorch_damage);
	float xdmg = qc::VRMeleeDmg (game::self (), xHand, F (OFS_RETURN));
	if (!QI (qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 16.0f, 8.0f)))
	{
		return 1.0f;
	}
	glm::vec3 org = G->trace_endpos - (G->v_forward * 4.0f);
	float lit = qc::VR_Burn_IsSource (Ent (t));
	// a club's dent on a wall (none on what bleeds; vr_decal_melee)
	qc::VR_Melee_WallMark (game::self (), xHand, xdmg, 1.0f);
	float first = ((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
	               (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f;
	if (first != 0.0f)
	{
		qc::VRMeleeHapticByHand (game::self (), xHand);
		// a wooden knock (VR_Melee_HitSound's); on an explosive box a metal one
		G->vr_melee_blunt = 1.0f;
		float t6 = (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand));
		I (OFS_RETURN) = qc::VR_Melee_HitSoundOn (game::self (), G->trace_ent, qstr::fisthit_wav, 0.0f).id ();
		qc::VR_SoundVaried (G->self, t6, game::Str (QI (F (OFS_RETURN))), 1.0f, qk::ATTN_NORM);
		G->vr_melee_blunt = 0.0f;
		if (lit != 0.0f)
		{
			qc::sound (Ent (t), qk::CHAN_AUTO, qstr::vr_torch_hit_wav, 0.899999976f, qk::ATTN_NORM);
		}
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
		qc::VR_WallTorch_Used (Ent (t));
	}
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		if (lit != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_CratePiece_Is (G->trace_ent);
		}
		if (lit && F (OFS_RETURN))
		{
			// (first: a piece set on fire isn't burst by the blow)
			qc::VR_Burn_Ignite (G->trace_ent, G->self, org, G->v_forward, qk::VR_BURN_BLOW);
		}
		// (T_Damage may trace: an explosive box blowing up)
		int victim = G->trace_ent.ofs ();
		if (qc::T_Damage_VRMelee (G->trace_ent, G->self, G->self, xdmg) != 0.0f)
		{
			qc::VR_HitBloodSplash (Ent (victim), org, xdmg);
		}
		if (lit != 0.0f)
		{
			qc::VR_Burn_Ignite (Ent (victim), G->self, org, G->v_forward, qk::VR_BURN_BLOW);
			bi::particle2 (org, G->v_forward * -40.0f, qk::QVR_PARTICLE_PRESET_LAVASPIKE, 8.0f);
		}
		return 1.0f;
	}
	if (lit != 0.0f)
	{
		bi::particle2 (org, G->trace_plane_normal * 60.0f, qk::QVR_PARTICLE_PRESET_LAVASPIKE, 10.0f);
		bi::particle2 (org, G->trace_plane_normal * 40.0f, qk::QVR_PARTICLE_PRESET_SPARKS, 6.0f);
		return 1.0f;
	}
	qc::BroadcastGunshotEffect (org);
	return 1.0f;
}

// vr_walltorch.qc:902
void VR_WallTorch_Setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WallTorch_Setup);
	bi::precache_model (qstr::progs_vrtorch_mdl);
	bi::precache_model (qstr::progs_flame2_mdl);
	// our stick with id's skin, the engine drawing id's flame on it (vr_walltorch.cpp)
	bi::setmodel (self, qstr::progs_vrtorch_mdl);
	// upright (its +x up: an alias model's pitch is inverted)
	QSETF (self, fld::angles_x, 147147, 90.0f);
	bi::precache_sound (qstr::vr_torch_pull_wav);
	bi::precache_sound (qstr::vr_torch_out_wav);
	bi::precache_sound (qstr::vr_torch_light_wav);
	bi::precache_sound (qstr::vr_torch_hit_wav);
	// a nail through its flame (vr_burning.qc)
	bi::precache_sound (qstr::vr_nail_sizzle1_wav);
	bi::precache_sound (qstr::vr_nail_sizzle2_wav);
	bi::precache_sound (qstr::ambience_fire1_wav);
	bi::precache_sound (qstr::misc_null_wav);
	self.set (&qfields::wt_state, 0.0f);
	// (on its wall: vr_mount.qc's detach rule knocks it off)
	qc::VR_Mount_Attach (self, game::Fn (fnum::VR_WallTorch_MountOff));
	self.set (&qfields::wt_home, self->origin);
	self.set (&qfields::wt_fire, 1.0f);
	self.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// (the hand takes it by its drawn shape: vr_physics.cpp handOn)
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_FORCEGRABBABLE));
	self.set (&qfields::handtouch, game::Fn (fnum::VR_WallTorch_Handtouch));
	// (what is thrown into it: the wt_state 0 branch)
	self.set (&qfields::touch, game::Fn (fnum::VR_WallTorch_Touch));
	// its stick and cup (not its flame)
	bi::setsize (self, glm::vec3 (-3.0f, -3.0f, -14.0f), glm::vec3 (3.0f, 3.0f, 3.0f));
	bi::setorigin (self, self->origin);
	qc::VR_WallTorch_SetShootable (self, qbi::cvar_hget (G->cvarh_vr_walltorch_shot) != 0.0f);
	qc::VR_WallTorch_Show (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
