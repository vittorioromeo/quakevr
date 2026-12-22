// vr_burning.cpp -- the game code of QuakeC's vr_burning.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr/vr_ownvolume_wire.hpp" // (the sounds each player has a volume of his own for)
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_burning.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"
#include "vr_dynamite.h"
#include "vr_dmgflags.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_x = 19;
constexpr int angles_y = 20;
constexpr int angles_z = 21;
constexpr int burn_crackle_next = 2622;
constexpr int vr_flameprop = 1959;
constexpr int burn_map_next = 2639;
constexpr int flags = 76;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Burn_Fireproof = 3888;
constexpr int VR_Burn_Wood = 3889;
constexpr int VR_Burn_Can = 3890;
constexpr int VR_Burn_ToLocal = 3891;
constexpr int VR_Burn_ToWorld = 3892;
constexpr int VR_Burn_ToHand = 3893;
constexpr int VR_Burn_FromHand = 3894;
constexpr int VR_Burn_FlameAt = 3895;
constexpr int VR_Burn_Anchor = 3896;
constexpr int VR_Burn_CrateCast = 3897;
constexpr int VR_Burn_Surface = 3898;
constexpr int VR_Burn_OnBody = 3899;
constexpr int VR_Burn_OnYourBody = 3900;
constexpr int VR_Burn_Scorch = 3901;
constexpr int VR_Burn_AddFlame = 3902;
constexpr int VR_Burn_Spread = 3903;
constexpr int VR_Burn_Smoke = 3904;
constexpr int VR_Burn_CrackleCount = 3905;
constexpr int VR_Burn_CrackleSet = 3906;
constexpr int VR_Crackles_AfterLoad = 3907;
constexpr int VR_Burn_Crackle = 3908;
constexpr int VR_Burn_Out = 3909;
constexpr int VR_Burn_Blast = 3910;
constexpr int VR_Burn_CatchRoll = 3911;
constexpr int VR_Burn_CrateCatch = 3912;
constexpr int VR_Burn_Think = 3913;
constexpr int VR_Burn_Ignite = 3914;
constexpr int VR_Burn_JustLit = 3915;
constexpr int VR_Burn_NewPiece = 3916;
constexpr int VR_Burn_IsSource = 3917;
constexpr int VR_Burn_FromThing = 3918;
constexpr int VR_Burn_PieceStruck = 3919;
constexpr int VR_Burn_LavaNail = 3920;
constexpr int VR_Burn_Touches = 3921;
constexpr int VR_Burn_TorchTouch = 3922;
constexpr int VR_Burn_OnYou = 3923;
constexpr int VR_Burn_MapBody = 3924;
constexpr int VR_Burn_MapContact = 3925;
constexpr int VR_Burn_MapFrame = 3926;
constexpr int VR_Burn_NailToLava = 3927;
constexpr int VR_Burn_LitTorches = 3928;
constexpr int VR_Burn_OtherFires = 3929;
constexpr int VR_Burn_FireVolume = 3930;
constexpr int VR_Burn_NailInFire = 3931;
constexpr int VR_Burn_NailCheck = 3932;
constexpr int VR_Burn_NailLaunched = 3933;
constexpr int VR_Burn_WaterSurface = 3934;
constexpr int VR_Burn_Doused = 3935;
constexpr int VR_Burn_LavaNailsWater = 3936;
constexpr int VR_Burn_BoxNearFlame = 3937;
constexpr int VR_Burn_MapBodyFlame = 3938;
constexpr int VR_Burn_MapBodyLook = 3939;
constexpr int VR_Burn_MapBodiesFrame = 3940;
constexpr int VR_Burn_LavaWood = 3941;
constexpr int VR_Burn_BodyInLava = 3942;
constexpr int VR_Burn_LavaBurst = 3943;
constexpr int VR_Burn_LavaBodies = 3944;
constexpr int VR_Burn_LavaPlayers = 3945;
constexpr int VR_Burn_LavaFrame = 3946;
constexpr int VR_Burn_NailFrame = 3947;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blow {54339}; // "a blow"
constexpr game::StrImm a_corpse {58543}; // "a corpse"
constexpr game::StrImm a_missile {58524}; // "a missile"
constexpr game::StrImm a_ragdoll {58542}; // "a ragdoll"
constexpr game::StrImm a_ragdoll_alive {58541}; // "a ragdoll, alive"
constexpr game::StrImm a_touch {58525}; // "a touch"
constexpr game::StrImm alive {56219}; // "alive"
constexpr game::StrImm ambience_fire1_wav {55271}; // "ambience/fire1.wav"
constexpr game::StrImm broke {58519}; // "broke"
constexpr game::StrImm burning_a_lava_nail_into_water {58539}; // "burning: a lava nail into water at %v: put out (%s)\n"
constexpr game::StrImm burning_a_nail_through_a_flame {58536}; // "burning: a nail through a flame at %v: a lava nail (%s)\n"
constexpr game::StrImm burning_map_flame_on_you_deepest {58534}; // "burning: map flame on you (deepest %g) at %v for %.2f s: ..."
constexpr game::StrImm burning_map_flame_on_you_deepest_2 {58535}; // "burning: map flame on you (deepest %g): warning %.2f\n"
constexpr game::StrImm burning_s_burns_for_g_g {58523}; // "burning: %s burns for %g (%g flames, health %g)\n"
constexpr game::StrImm burning_s_burnt_away_in_lava {58547}; // "burning: %s burnt away in lava\n"
constexpr game::StrImm burning_s_burnt_through_in_lava {58545}; // "burning: %s burnt through in lava (knocked down, health %..."
constexpr game::StrImm burning_s_burnt_through_in_lava_2 {58546}; // "burning: %s burnt through in lava: gibbed\n"
constexpr game::StrImm burning_s_burnt_through_it_breaks {58518}; // "burning: %s burnt through: it breaks\n"
constexpr game::StrImm burning_s_charred_nl {58520}; // "burning: %s charred\n"
constexpr game::StrImm burning_s_crackles_at_g_g {58509}; // "burning: %s crackles at %g (%g crackling)\n"
constexpr game::StrImm burning_s_died_burning_burns_as {58517}; // "burning: %s died burning: burns as a corpse till %.1f\n"
constexpr game::StrImm burning_s_flame_g_at_v {58506}; // "burning: %s: flame %g at %v (%s, scale %.2f)\n"
constexpr game::StrImm burning_s_in_lava_s_nl {58548}; // "burning: %s in lava (%s)\n"
constexpr game::StrImm burning_s_lit_s_by_s {58528}; // "burning: %s lit (%s) by %s: burns till %.1f, %g flames\n"
constexpr game::StrImm burning_s_out_s_nl {58512}; // "burning: %s out (%s)\n"
constexpr game::StrImm burning_s_s_touches_a_map {58540}; // "burning: %s (%s) touches a map flame at %v: catches fire\n"
constexpr game::StrImm burning_s_set_on_fire_by {58513}; // "burning: %s set on fire by a blast %.0f units off\n"
constexpr game::StrImm burning_the_torch_held_upside_down {58531}; // "burning: the torch held upside down burnt its hand (%g) f..."
constexpr game::StrImm burning_the_torch_held_upside_down_2 {58532}; // "burning: the torch held upside down on its hand: warning ..."
constexpr game::StrImm burning_wood {58526}; // "burning wood"
constexpr game::StrImm burning_you_in_lava_level_g {58550}; // "burning: you in lava (level %g): you catch fire, burning ..."
constexpr game::StrImm burning_your_torch_s_flame_on {58529}; // "burning: your torch's flame on you (%g, deepest %g) at %v..."
constexpr game::StrImm burning_your_torch_s_flame_on_2 {58530}; // "burning: your torch's flame on you (%g): warning %.2f\n"
constexpr game::StrImm burnt_away {58521}; // "burnt away"
constexpr game::StrImm burnt_out {58522}; // "burnt out"
constexpr game::StrImm burnt_through_in_lava {58544}; // "burnt through in lava"
constexpr game::StrImm crackles_g_started_again_after_the {58511}; // "crackles: %g started again after the load\n"
constexpr game::StrImm died {58516}; // "died"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fireball {55310}; // "fireball"
constexpr game::StrImm gone_or_gibbed {58514}; // "gone or gibbed"
constexpr game::StrImm in_a_liquid {58515}; // "in a liquid"
constexpr game::StrImm its_crate_broke_burning {58527}; // "its crate broke burning"
constexpr game::StrImm knocked_down {58549}; // "knocked down"
constexpr game::StrImm lava {55304}; // "lava"
constexpr game::StrImm lava_spike {55219}; // "lava_spike"
constexpr game::StrImm light_torch_small_walltorch {55270}; // "light_torch_small_walltorch"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm normal {58538}; // "normal"
constexpr game::StrImm off_it {58508}; // "off it"
constexpr game::StrImm on_it {58507}; // "on it"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_inlava_wav {56565}; // "player/inlava.wav"
constexpr game::StrImm player_lburn1_wav {56803}; // "player/lburn1.wav"
constexpr game::StrImm player_lburn2_wav {56804}; // "player/lburn2.wav"
constexpr game::StrImm progs_flame2_mdl {55323}; // "progs/flame2.mdl"
constexpr game::StrImm progs_lspike_mdl {53426}; // "progs/lspike.mdl"
constexpr game::StrImm progs_s_spike_mdl {57018}; // "progs/s_spike.mdl"
constexpr game::StrImm progs_spike_mdl {57017}; // "progs/spike.mdl"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm super {58537}; // "super"
constexpr game::StrImm vr_burn {55234}; // "vr_burn"
constexpr game::StrImm vr_burn_flame {58505}; // "vr_burn_flame"
constexpr game::StrImm vr_crate {55168}; // "vr_crate"
constexpr game::StrImm vr_crate_piece {55119}; // "vr_crate_piece"
constexpr game::StrImm vr_flare {58510}; // "vr_flare"
constexpr game::StrImm vr_nail_sizzle1_wav {55324}; // "vr/nail_sizzle1.wav"
constexpr game::StrImm vr_nail_sizzle2_wav {55325}; // "vr/nail_sizzle2.wav"
constexpr game::StrImm vr_torch_light_wav {55291}; // "vr/torch_light.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;

// blades (his VR note 2026-12-04: "My hand always gets burned first"): a flame's touch `got` (parts | 256 x the deepest
// part's bit) on player `p` without the hand parts `offBit` and `mainBit` whose blade is in a fire while the hand itself is
// not (VR_HotBlade_HandGuarded); the deepest then the lowest part left. 0: nothing left.
float guardHands (Ent p, float got, int offBit, int mainBit)
{
	QCPP_VM ();
	const int was = static_cast<int> (got) & 255;
	int parts = was, deep = static_cast<int> (got) >> 8;
	if (offBit && (parts & offBit) && qc::VR_HotBlade_HandGuarded (p, G->cVR_OffHand))
		parts &= ~offBit;
	if (mainBit && (parts & mainBit) && qc::VR_HotBlade_HandGuarded (p, G->TRUE_))
		parts &= ~mainBit;
	if (parts == was)
		return got;
	if (!parts)
		return 0.0f;
	if (!(deep & parts))
		deep = parts & -parts;
	return static_cast<float> (parts | (deep << 8));
}
} // namespace

namespace qc
{

// vr_burning.qc:69
float VR_Burn_Fireproof (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Fireproof);
	float t0;
	// return !VR_IsDummy(e) && VR_Liquid_Immune(e);
	t0 = !qc::VR_IsDummy (e);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Liquid_Immune (e);
	}
	return t0 && F (OFS_RETURN);
}

// vr_burning.qc:76
float VR_Burn_Wood (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Wood);
	float t0;
	// return VR_Crate_Is(e) || VR_CratePiece_Is(e);
	t0 = qc::VR_Crate_Is (e);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_CratePiece_Is (e);
	}
	return t0 || F (OFS_RETURN);
}

// vr_burning.qc:85
float VR_Burn_Can (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Can);
	if (e->vr_debris >= 3.f)
		return 1.f;
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	float t0;
	// if(e == world || !e.modelindex || e.vr_gib || VR_Burn_Fireproof(e) || !VR_Mat_Has(e, VR_MATP_FLAMMABLE))
	t0 = e == G->world || !E (e)->modelindex;
	t1 = E (e)->vr_gib;
	t0 = (t0 || t1) || qc::VR_Burn_Fireproof (e);
	if (!QI (t0))
	{
		t1 = !qc::VR_Mat_Has (e, 1.0f);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_Crate_Is(e))
	t0 = qc::VR_Crate_Is (e) != 0.0f;
	if (QI (t0))
	{
		// return cvar_hget(cvarh_vr_burn_crates) != 0;
		t0 = qbi::cvar_hget (G->cvarh_vr_burn_crates) != 0.0f;
		return t0;
	}
	// if(VR_CratePiece_Is(e))
	t0 = qc::VR_CratePiece_Is (e) != 0.0f;
	if (QI (t0))
	{
		// return cvar_hget(cvarh_vr_burn_pieces) != 0 && !e.vr_charred;
		t0 = qbi::cvar_hget (G->cvarh_vr_burn_pieces) != 0.0f;
		if (QI (t0))
		{
			t1 = !E (e)->vr_charred;
		}
		return t0 && t1;
	}
	// if(e.health > 0)
	if (E (e)->health > 0.0f)
	{
		// return (e.flags & (FL_MONSTER | FL_CLIENT)) && e.takedamage;
		t0 = (float)((int)E (e)->flags & (int)40.0f);
		return t0 && E (e)->takedamage;
	}
	// return cvar_hget(cvarh_vr_burn_corpses) && (e.flags & FL_MONSTER) && (e.vr_corpse || e.vr_corpse_dying || isragdoll(e));
	t0 = qbi::cvar_hget (G->cvarh_vr_burn_corpses);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (e)->vr_corpse;
		t1 = t1 || E (e)->vr_corpse_dying;
		if (!QI (t1))
		{
			bi::isragdoll (e);
		}
		t1 = t1 || F (OFS_RETURN);
	}
	return t0 && t1;
}

// vr_burning.qc:110
glm::vec3 VR_Burn_ToLocal (Ent v, glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_ToLocal);
	float a, t0, t10;
	glm::vec3 cd, ax, ay, az, cr, d, r;
	// if(VR_Burn_Wood(v))
	t0 = qc::VR_Burn_Wood (v) != 0.0f;
	if (QI (t0))
	{
		// vector cd = p - v.origin;
		cd = p - E (v)->origin;
		// vector ax = modelpoint(v, v.angles, '1 0 0');
		ax = bi::modelpoint (v, E (v)->angles, glm::vec3 (1.0f, 0.0f, 0.0f));
		// vector ay = modelpoint(v, v.angles, '0 1 0');
		ay = bi::modelpoint (v, E (v)->angles, glm::vec3 (0.0f, 1.0f, 0.0f));
		// vector az = modelpoint(v, v.angles, '0 0 1');
		az = bi::modelpoint (v, E (v)->angles, glm::vec3 (0.0f, 0.0f, 1.0f));
		// cr_x = (cd * ax) / max(0.0001, ax * ax);
		t0 = qdot (cd, ax);
		cr.x = t0 / qbi::max_ (9.99999975e-05f, qdot (ax, ax));
		// cr_y = (cd * ay) / max(0.0001, ay * ay);
		t0 = qdot (cd, ay);
		cr.y = t0 / qbi::max_ (9.99999975e-05f, qdot (ay, ay));
		// cr_z = (cd * az) / max(0.0001, az * az);
		t0 = qdot (cd, az);
		cr.z = t0 / qbi::max_ (9.99999975e-05f, qdot (az, az));
		// return cr;
		return cr;
	}
	// float a = v.angles_y * 0.0174533;
	a = E (v)->angles.y * 0.0174532998f;
	// vector d = p - v.origin;
	d = p - E (v)->origin;
	// r_x = d_x * cos(a) + d_y * sin(a);
	t0 = d.x * qbi::cos (a);
	t10 = d.y * qbi::sin (a);
	r.x = t0 + t10;
	// r_y = d_y * cos(a) - d_x * sin(a);
	t0 = d.y * qbi::cos (a);
	t10 = d.x * qbi::sin (a);
	r.y = t0 - t10;
	// r_z = d_z;
	r.z = d.z;
	// return r;
	return r;
}

// vr_burning.qc:133
glm::vec3 VR_Burn_ToWorld (Ent v, glm::vec3 o)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_ToWorld);
	float a, t0, t4;
	glm::vec3 r, v0;
	// if(VR_Burn_Wood(v))
	t0 = qc::VR_Burn_Wood (v) != 0.0f;
	if (QI (t0))
	{
		// return v.origin + modelpoint(v, v.angles, o);
		v0 = E (v)->origin;
		v0 = v0 + bi::modelpoint (v, E (v)->angles, o);
		return v0;
	}
	// float a = v.angles_y * 0.0174533;
	a = E (v)->angles.y * 0.0174532998f;
	// r_x = o_x * cos(a) - o_y * sin(a);
	t0 = o.x * qbi::cos (a);
	t4 = o.y * qbi::sin (a);
	r.x = t0 - t4;
	// r_y = o_x * sin(a) + o_y * cos(a);
	t0 = o.x * qbi::sin (a);
	t4 = o.y * qbi::cos (a);
	r.y = t0 + t4;
	// r_z = o_z;
	r.z = o.z;
	// return v.origin + r;
	return E (v)->origin + r;
}

// vr_burning.qc:149
glm::vec3 VR_Burn_ToHand (Ent v, float xPart, glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_ToHand);
	float t4;
	glm::vec3 oldForward, oldRight, oldUp, d, r;
	// vector oldForward = v_forward, oldRight = v_right, oldUp = v_up;
	oldForward = G->v_forward;
	oldRight = G->v_right;
	oldUp = G->v_up;
	// makevectors(VRGetEntHandRot(v, xPart - 1));
	t4 = xPart - 1.0f;
	bi::makevectors ((E (v)->handrot * float (t4 != G->cVR_OffHand)) + (E (v)->offhandrot * float (t4 == G->cVR_OffHand)));
	// vector d = p - VRGetEntHandPos(v, xPart - 1);
	t4 = xPart - 1.0f;
	d = p - ((E (v)->handpos * float (t4 != G->cVR_OffHand)) + (E (v)->offhandpos * float (t4 == G->cVR_OffHand)));
	// r_x = d * v_forward;
	r.x = qdot (d, G->v_forward);
	// r_y = d * v_right;
	r.y = qdot (d, G->v_right);
	// r_z = d * v_up;
	r.z = qdot (d, G->v_up);
	// v_forward = oldForward;
	G->v_forward = oldForward;
	// v_right = oldRight;
	G->v_right = oldRight;
	// v_up = oldUp;
	G->v_up = oldUp;
	// return r;
	return r;
}

// vr_burning.qc:164
glm::vec3 VR_Burn_FromHand (Ent v, float xPart, glm::vec3 o)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_FromHand);
	float t1;
	glm::vec3 oldForward, oldRight, oldUp, r, v6, v7;
	// vector oldForward = v_forward, oldRight = v_right, oldUp = v_up;
	oldForward = G->v_forward;
	oldRight = G->v_right;
	oldUp = G->v_up;
	// makevectors(VRGetEntHandRot(v, xPart - 1));
	t1 = xPart - 1.0f;
	bi::makevectors ((E (v)->handrot * float (t1 != G->cVR_OffHand)) + (E (v)->offhandrot * float (t1 == G->cVR_OffHand)));
	// vector r = VRGetEntHandPos(v, xPart - 1) + v_forward * o_x + v_right * o_y + v_up * o_z;
	t1 = xPart - 1.0f;
	v7 = (E (v)->handpos * float (t1 != G->cVR_OffHand)) + (E (v)->offhandpos * float (t1 == G->cVR_OffHand));
	v6 = v7 + (G->v_forward * o.x);
	v6 = v6 + (G->v_right * o.y);
	r = v6 + (G->v_up * o.z);
	// v_forward = oldForward;
	G->v_forward = oldForward;
	// v_right = oldRight;
	G->v_right = oldRight;
	// v_up = oldUp;
	G->v_up = oldUp;
	// return r;
	return r;
}

// vr_burning.qc:177
glm::vec3 VR_Burn_FlameAt (Ent v, Ent fl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_FlameAt);
	float t0, t1;
	glm::vec3 at;
	// if((v.flags & FL_CLIENT) && fl.burn_part > 0)
	t0 = (float)((int)E (v)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (fl)->burn_part > 0.0f;
	}
	if (t0 && t1)
	{
		// return VR_Burn_FromHand(v, fl.burn_part, fl.burn_off);
		return qc::VR_Burn_FromHand (v, E (fl)->burn_part, E (fl)->burn_off);
	}
	// if(fl.burn_anchor_model && fl.burn_anchor_model == v.modelindex)
	t0 = E (fl)->burn_anchor_model;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (fl)->burn_anchor_model == E (v)->modelindex;
	}
	if (t0 && t1)
	{
		// vector at = modelanchorpoint(v, fl.burn_anchor);
		at = bi::modelanchorpoint (v, E (fl)->burn_anchor);
		// if(trace_fraction > 0)
		if (G->trace_fraction > 0.0f)
		{
			// return at;
			return at;
		}
		// fl.burn_anchor_model = 0; // (no longer there: by its limb or origin, then fitted again)
		fl.set (&qfields::burn_anchor_model, 0.0f);
	}
	// if(fl.burn_bone > 0)
	if (E (fl)->burn_bone > 0.0f)
	{
		// if(isragdoll(v))
		t0 = bi::isragdoll (v) != 0.0f;
		if (QI (t0))
		{
			// return ragdollpoint(v, fl.burn_bone - 1, fl.burn_off, 1);
			return bi::ragdollpoint (v, E (fl)->burn_bone - 1.0f, E (fl)->burn_off, 1.0f);
		}
		// fl.burn_bone = 0; // (no longer one: from its origin again, where it is)
		fl.set (&qfields::burn_bone, 0.0f);
		// fl.burn_off = VR_Burn_ToLocal(v, fl.origin);
		fl.set (&qfields::burn_off, qc::VR_Burn_ToLocal (v, E (fl)->origin));
	}
	// return VR_Burn_ToWorld(v, fl.burn_off);
	return qc::VR_Burn_ToWorld (v, E (fl)->burn_off);
}

// vr_burning.qc:206
void VR_Burn_Anchor (Ent v, Ent fl, glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Anchor);
	float t2 = F (83883); // (read before written on a path: the VM's slot)
	float bone;
	int t0;
	glm::vec3 an;
	// fl.burn_anchor_model = 0;
	fl.set (&qfields::burn_anchor_model, 0.0f);
	// if(!(v.flags & FL_CLIENT) && !VR_Burn_Wood(v))
	t0 = QI (!(float)((int)E (v)->flags & (int)G->FL_CLIENT_));
	if (t0)
	{
		t2 = !qc::VR_Burn_Wood (v);
	}
	if (QF (t0) && t2)
	{
		// vector an = modelanchor(v, p);
		an = bi::modelanchor (v, p);
		// if(an_x >= 0)
		if (an.x >= 0.0f)
		{
			// fl.burn_anchor = an;
			fl.set (&qfields::burn_anchor, an);
			// fl.burn_anchor_model = v.modelindex;
			fl.set (&qfields::burn_anchor_model, E (v)->modelindex);
		}
		// float bone = ragdollbone(v, p);
	}
	bone = bi::ragdollbone (v, p);
	// if(bone >= 0)
	if (bone >= 0.0f)
	{
		// fl.burn_bone = bone + 1;
		fl.set (&qfields::burn_bone, bone + 1.0f);
		// fl.burn_off = ragdollpoint(v, bone, p, 0);
		fl.set (&qfields::burn_off, bi::ragdollpoint (v, bone, p, 0.0f));
		// return;
		return;
	}
	// fl.burn_bone = 0;
	fl.set (&qfields::burn_bone, 0.0f);
	// fl.burn_off = VR_Burn_ToLocal(v, p);
	fl.set (&qfields::burn_off, qc::VR_Burn_ToLocal (v, p));
	// };
}

// vr_burning.qc:231
float VR_Burn_CrateCast (Ent v, glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_CrateCast);
	float t0, t1, k, pa, ternary, ternary_77526, pd, ternary_77528, ternary_77529, mn, ternary_77531, ternary_77532, mx,
	    ternary_77534, ternary_77535, ta, tb, t12;
	glm::vec3 la, lb, lo, hi, d;
	// vector la = VR_Burn_ToLocal(v, a);
	la = qc::VR_Burn_ToLocal (v, a);
	// vector lb = VR_Burn_ToLocal(v, b);
	lb = qc::VR_Burn_ToLocal (v, b);
	// vector lo = modelbounds(v, 0);
	lo = bi::modelbounds (v, 0.0f);
	// vector hi = modelbounds(v, 1);
	hi = bi::modelbounds (v, 1.0f);
	// vector d = lb - la;
	d = lb - la;
	// float t0 = 0;
	t0 = 0.0f;
	// float t1 = 1;
	t1 = 1.0f;
	// float k = 0;
	k = 0.0f;
	// while(k < 3)
	for (;;)
	{
		frame.loop ();
		if (!(k < 3.0f))
			break;
		// float pa = k == 0 ? la_x : (k == 1 ? la_y : la_z);
		if (k == 0.0f)
		{
			ternary = la.x;
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77526 = la.y;
			}
			else
			{
				ternary_77526 = la.z;
			}
			ternary = ternary_77526;
		}
		pa = ternary;
		// float pd = k == 0 ? d_x : (k == 1 ? d_y : d_z);
		if (k == 0.0f)
		{
			ternary_77528 = d.x;
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77529 = d.y;
			}
			else
			{
				ternary_77529 = d.z;
			}
			ternary_77528 = ternary_77529;
		}
		pd = ternary_77528;
		// float mn = k == 0 ? lo_x : (k == 1 ? lo_y : lo_z);
		if (k == 0.0f)
		{
			ternary_77531 = lo.x;
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77532 = lo.y;
			}
			else
			{
				ternary_77532 = lo.z;
			}
			ternary_77531 = ternary_77532;
		}
		mn = ternary_77531;
		// float mx = k == 0 ? hi_x : (k == 1 ? hi_y : hi_z);
		if (k == 0.0f)
		{
			ternary_77534 = hi.x;
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77535 = hi.y;
			}
			else
			{
				ternary_77535 = hi.z;
			}
			ternary_77534 = ternary_77535;
		}
		mx = ternary_77534;
		// if(fabs(pd) < 0.0001)
		t12 = qbi::fabs (pd) < 9.99999975e-05f;
		if (QI (t12))
		{
			// if(pa < mn || pa > mx)
			if (!((pa < mn) || (pa > mx)))
				goto s263127;
			// return -1;
			return -1.0f;
		}
		// float ta = (mn - pa) / pd;
		ta = (mn - pa) / pd;
		// float tb = (mx - pa) / pd;
		tb = (mx - pa) / pd;
		// t0 = max(t0, min(ta, tb));
		t0 = qbi::max_ (t0, qbi::min_ (ta, tb));
		// t1 = min(t1, max(ta, tb));
		t1 = qbi::min_ (t1, qbi::max_ (ta, tb));
		// if(t0 > t1)
		if (t0 > t1)
		{
			// return -1;
			return -1.0f;
		}
		// k = k + 1;
	s263127:
		k = k + 1.0f;
	}
	// }
	// return t0;
	return t0;
}

// vr_burning.qc:273
glm::vec3 VR_Burn_Surface (Ent v, glm::vec3 q)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Surface);
	glm::vec3 an, ternary;
	bool t1;
	// if(VR_Burn_Wood(v))
	t1 = qc::VR_Burn_Wood (v) != 0.0f;
	if (t1)
	{
		// return q;
		return q;
	}
	// vector an = modelanchor(v, q);
	an = bi::modelanchor (v, q);
	// return an_x < 0 ? q : trace_endpos;
	if (an.x < 0.0f)
	{
		ternary = q;
		return ternary;
	}
	ternary = G->trace_endpos;
	return ternary;
}

// vr_burning.qc:289
glm::vec3 VR_Burn_OnBody (Ent v, glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_OnBody);
	float above, f, i, ternary, t0;
	glm::vec3 mc, top, q, a, b, d, an, v0;
	bool t8;
	// vector mc = modelcentre(v);
	mc = bi::modelcentre (v);
	// float above = v.health <= 0 || VR_CratePiece_Is(v); // (a piece: a board lying, its flames on its top)
	above = E (v)->health <= 0.0f || qc::VR_CratePiece_Is (v);
	// if(VR_Crate_Is(v) && p_z > mc_z)
	t0 = qc::VR_Crate_Is (v);
	t8 = p.z > mc.z;
	if (t0 && t8)
	{
		// vector top = p;
		top = p;
		// top_z = v.absmax_z + 1;
		top.z = E (v)->absmax.z + 1.0f;
		// traceline(top, top + '0 0 12', FALSE, v);
		bi::traceline (top, top + glm::vec3 (0.0f, 0.0f, 12.0f), G->cVR_OffHand, v);
		// above = trace_fraction >= 1;
		above = G->trace_fraction >= 1.0f;
	}
	// float f = -1;
	f = -1.0f;
	// float i = 0;
	i = 0.0f;
	// while(i <= 4)
	for (;;)
	{
		frame.loop ();
		if (!(i <= 4.0f))
			break;
		// vector q = p + (mc - p) * (i / 4);
		q = p + ((mc - p) * (i / 4.0f));
		// if(above)
		if (above != 0.0f)
		{
			// a = q;
			a = q;
			// a_z = max(v.absmax_z, mc_z) + 48;
			a.z = qbi::max_ (E (v)->absmax.z, mc.z) + 48.0f;
			// b = q;
			b = q;
			// b_z = v.absmin_z - 8;
			b.z = E (v)->absmin.z - 8.0f;
			// else
			// b = mc;
		}
		else
		{
			b = mc;
			// b_z = q_z;
			b.z = q.z;
			// vector d = q - b;
			d = q - b;
			// d_z = 0;
			d.z = 0.0f;
			// if(vlen(d) < 1)
			t0 = qbi::vlen (d) < 1.0f;
			if (QI (t0))
			{
				// d = '1 0 0';
				d = glm::vec3 (1.0f, 0.0f, 0.0f);
			}
			// a = b + normalize(d) * 64;
			v0 = qbi::normalize (d) * 64.0f;
			a = b + v0;
			// if(VR_Burn_Wood(v))
		}
		t0 = qc::VR_Burn_Wood (v) != 0.0f;
		if (QI (t0))
		{
			// f = VR_Burn_CrateCast(v, a, b);
			f = qc::VR_Burn_CrateCast (v, a, b);
			// else
			// f = hitmodel_any(v, a, b, i == 0 ? 1 : 4);
		}
		else
		{
			if (i == 0.0f)
			{
				ternary = 1.0f;
			}
			else
			{
				ternary = 4.0f;
			}
			f = bi::hitmodel_any (v, a, b, ternary);
			// if(f >= 0)
		}
		if (f >= 0.0f)
		{
			// vr_burn_onbody = TRUE;
			G->vr_burn_onbody = G->TRUE_;
			// return VR_Burn_Surface(v, a + (b - a) * f);
			return qc::VR_Burn_Surface (v, a + ((b - a) * f));
		}
		// if(f == -2)
		if (f == -2.0f)
		{
			// break;
			break;
		}
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// vr_burn_onbody = f == -2;
	G->vr_burn_onbody = f == -2.0f;
	// p_x = min(v.absmax_x, max(v.absmin_x, p_x));
	p.x = qbi::min_ (E (v)->absmax.x, qbi::max_ (E (v)->absmin.x, p.x));
	// p_y = min(v.absmax_y, max(v.absmin_y, p_y));
	p.y = qbi::min_ (E (v)->absmax.y, qbi::max_ (E (v)->absmin.y, p.y));
	// p_z = min(v.absmax_z, max(v.absmin_z, p_z));
	p.z = qbi::min_ (E (v)->absmax.z, qbi::max_ (E (v)->absmin.z, p.z));
	// if(f != -2 && !VR_Burn_Wood(v))
	if (f != -2.0f && !qc::VR_Burn_Wood (v))
	{
		// vector an = modelanchor(v, p);
		an = bi::modelanchor (v, p);
		// if(an_x >= 0)
		if (an.x >= 0.0f)
		{
			// vr_burn_onbody = TRUE;
			G->vr_burn_onbody = G->TRUE_;
			// return trace_endpos;
			return G->trace_endpos;
		}
		// return p;
	}
	return p;
}

// vr_burning.qc:370
float VR_Burn_OnYourBody (Ent p, glm::vec3 q)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_OnYourBody);
	float t1 = F (83883); // (read before written on a path: the VM's slot)
	float got, deep, side, ternary, ternary_77507, t0;
	glm::vec3 ternary_77508;
	// if(!(p.flags & FL_CLIENT) || !p.ishuman || p.health <= 0)
	t0 = !(float)((int)E (p)->flags & (int)G->FL_CLIENT_);
	if (!QI (t0))
	{
		t1 = !E (p)->ishuman;
	}
	if ((t0 || t1) || E (p)->health <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// float got = mapflametouch(p, q, q, 48, 63);
	got = bi::mapflametouch (p, q, q, 48.0f, 63.0f);
	// if(!got)
	if (!QI (got))
	{
		// return FALSE;
		return 0.0f;
	}
	// float deep = floor(got / 256);
	deep = qbi::floor (got / 256.0f);
	// float side = (deep & 5) ? cVR_OffHand : cVR_MainHand;
	if ((float)((int)deep & (int)5.0f) != 0.0f)
	{
		ternary = G->cVR_OffHand;
	}
	else
	{
		ternary = G->TRUE_;
	}
	side = ternary;
	// vr_burn_ypart = (deep & 15) ? side + 1 : 0;
	if ((float)((int)deep & (int)15.0f) != 0.0f)
	{
		ternary_77507 = side + 1.0f;
	}
	else
	{
		ternary_77507 = 0.0f;
	}
	G->vr_burn_ypart = ternary_77507;
	// vr_burn_yat = trace_endpos;
	G->vr_burn_yat = G->trace_endpos;
	// vr_burn_yout = trace_plane_normal == '0 0 0' ? '0 0 1' : trace_plane_normal;
	if (qveq (G->trace_plane_normal, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		ternary_77508 = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	else
	{
		ternary_77508 = G->trace_plane_normal;
	}
	G->vr_burn_yout = ternary_77508;
	// return TRUE;
	return G->TRUE_;
}

// vr_burning.qc:392
void VR_Burn_Scorch (Ent v, glm::vec3 at, float xAmount)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Scorch);
	float t0, t3, t4;
	glm::vec3 mid, out, ternary;
	// if((v.flags & FL_CLIENT) && vr_burn_scorch_out != '0 0 0')
	t0 = (float)((int)E (v)->flags & (int)G->FL_CLIENT_);
	t3 = qvne (G->vr_burn_scorch_out, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (t0 && t3)
	{
		// woundevent(v, at + vr_burn_scorch_out * 4, vr_burn_scorch_out * -1, QVR_WOUND_BURN, xAmount, 1);
		bi::woundevent (v, at + (G->vr_burn_scorch_out * 4.0f), G->vr_burn_scorch_out * -1.0f, G->AID_LAVA_NAILS_, xAmount, 1.0f);
		// return;
		return;
	}
	// if(!VR_Wound_Takes(v) && !VR_Burn_Wood(v))
	t0 = !qc::VR_Wound_Takes (v);
	if (QI (t0))
	{
		t3 = !qc::VR_Burn_Wood (v);
	}
	if (t0 && t3)
	{
		// return;
		return;
	}
	// vector mid = (v.absmin + v.absmax) * 0.5;
	mid = (E (v)->absmin + E (v)->absmax) * 0.5f;
	// vector out = at - mid;
	out = at - mid;
	// if(v.health <= 0 || (VR_Burn_Wood(v) && at_z > mid_z + 4))
	t0 = E (v)->health <= 0.0f;
	if (!QI (t0))
	{
		t3 = qc::VR_Burn_Wood (v);
		t4 = t3 != 0.0f;
		if (QI (t4))
		{
			t4 = at.z > (mid.z + 4.0f);
		}
		t3 = t3 && t4;
	}
	if (t0 || t3)
	{
		// out = '0 0 1'; // lying, a crate's top: from above
		out = glm::vec3 (0.0f, 0.0f, 1.0f);
		// else
		// out_z = 0;
	}
	else
	{
		out.z = 0.0f;
		// out = vlen(out) < 1 ? '0 0 1' : normalize(out);
	}
	t0 = qbi::vlen (out) < 1.0f;
	if (QI (t0))
	{
		ternary = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	else
	{
		ternary = qbi::normalize (out);
	}
	out = ternary;
	// woundevent(v, at + out * 8, out * -1, QVR_WOUND_BURN, xAmount, 1);
	bi::woundevent (v, at + (out * 8.0f), out * -1.0f, G->AID_LAVA_NAILS_, xAmount, 1.0f);
	// };
}

// vr_burning.qc:418
void VR_Burn_AddFlame (Ent xFire, glm::vec3 at, float xMain)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_AddFlame);
	float you, part, size, tilt, ternary, ternary_77517, ternary_77518, t0, t1;
	int v, fl, ternary_77522;
	glm::vec3 out, p, ternary_77519;
	// entity v = xFire.enemy;
	v = E (xFire)->enemy.ofs ();
	// float you = (v.flags & FL_CLIENT) && vr_burn_out != '0 0 0';
	t0 = (float)((int)E (v)->flags & (int)G->FL_CLIENT_);
	you = t0 && qvne (G->vr_burn_out, glm::vec3 (0.0f, 0.0f, 0.0f));
	// float part = vr_burn_part;
	part = G->vr_burn_part;
	// vector out = vr_burn_out;
	out = G->vr_burn_out;
	// vector p = at;
	p = at;
	// vr_burn_onbody = TRUE;
	G->vr_burn_onbody = G->TRUE_;
	// if(VR_Burn_OnYourBody(v, at))
	t0 = qc::VR_Burn_OnYourBody (Ent (v), at) != 0.0f;
	if (QI (t0))
	{
		// you = TRUE;
		you = G->TRUE_;
		// p = vr_burn_yat;
		p = G->vr_burn_yat;
		// part = vr_burn_ypart;
		part = G->vr_burn_ypart;
		// out = vr_burn_yout;
		out = G->vr_burn_yout;
		// else if(!you)
	}
	else if (!QI (you))
	{
		// p = VR_Burn_OnBody(v, at); // (a player set on fire by the body's shapes: where they touched)
		p = qc::VR_Burn_OnBody (Ent (v), at);
	}
	// entity fl = spawn();
	fl = bi::spawn ().ofs ();
	// fl.classname = "vr_burn_flame";
	Ent (fl).set (&qfields::classname, qstr::vr_burn_flame);
	// fl.owner = xFire;
	Ent (fl).set (&qfields::owner, xFire);
	// fl.movetype = MOVETYPE_NONE;
	Ent (fl).set (&qfields::movetype, 0.0f);
	// fl.solid = SOLID_NOT;
	Ent (fl).set (&qfields::solid, 0.0f);
	// setmodel(fl, "progs/flame2.mdl"); // id's small flame (the first flickers its own light: vr_emissive.cpp)
	bi::setmodel (Ent (fl), qstr::progs_flame2_mdl);
	// fl.frame = 0;
	Ent (fl).set (&qfields::frame, 0.0f);
	// float size = max(0.05, cvar_hget(cvarh_vr_burn_flame_size));
	size = qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_burn_flame_size));
	// if(VR_Crate_Is(v))
	t0 = qc::VR_Crate_Is (Ent (v)) != 0.0f;
	if (QI (t0))
	{
		// size = size * max(0.05, cvar_hget(cvarh_vr_burn_crate_flame_size)); // (a crate is bigger than a grunt's body)
		size = size * qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_burn_crate_flame_size));
		// else if(VR_CratePiece_Is(v))
	}
	else
	{
		t0 = qc::VR_CratePiece_Is (Ent (v)) != 0.0f;
		if (QI (t0))
		{
			// size = size * max(0.05, cvar_hget(cvarh_vr_burn_piece_flame_size)); // (a board: smaller)
			size = size * qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_burn_piece_flame_size));
		}
		// if(!xMain)
	}
	if (!QI (xMain))
	{
		// size = size * max(0.05, cvar_hget(cvarh_vr_burn_flame_small)) * (0.8 + random() * 0.4);
		t0 = size * qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_burn_flame_small));
		t1 = qbi::random () * 0.400000006f;
		size = t0 * (0.800000012f + t1);
		// fl.alpha = 1; // drawn as ever, but no light of its own: the first flame's lights the body (vr_emissive.cpp)
		Ent (fl).set (&qfields::alpha, 1.0f);
	}
	// fl.burn_size = size;
	Ent (fl).set (&qfields::burn_size, size);
	// fl.burn_born = time;
	Ent (fl).set (&qfields::burn_born, G->time);
	// fl.scale = size * 0.3;
	Ent (fl).set (&qfields::scale, size * 0.300000012f);
	// float tilt = cvar_hget(cvarh_vr_burn_flame_tilt);
	tilt = qbi::cvar_hget (G->cvarh_vr_burn_flame_tilt);
	// fl.angles_x = xMain ? 0 : crandom() * tilt;
	if (xMain != 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = qc::crandom () * tilt;
	}
	QSETF (fl, fld::angles_x, 263489, ternary);
	// fl.angles_y = random() * 360;
	t0 = qbi::random () * 360.0f;
	QSETF (fl, fld::angles_y, 263493, t0);
	// fl.angles_z = xMain ? 0 : crandom() * tilt;
	if (xMain != 0.0f)
	{
		ternary_77517 = 0.0f;
	}
	else
	{
		ternary_77517 = qc::crandom () * tilt;
	}
	QSETF (fl, fld::angles_z, 263501, ternary_77517);
	// fl.burn_part = you ? part : 0;
	if (you != 0.0f)
	{
		ternary_77518 = part;
	}
	else
	{
		ternary_77518 = 0.0f;
	}
	Ent (fl).set (&qfields::burn_part, ternary_77518);
	// fl.burn_out = you ? out : '0 0 0';
	if (you != 0.0f)
	{
		ternary_77519 = out;
	}
	else
	{
		ternary_77519 = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	Ent (fl).set (&qfields::burn_out, ternary_77519);
	// if(fl.burn_part > 0)
	if (E (fl)->burn_part > 0.0f)
	{
		// fl.burn_bone = 0;
		Ent (fl).set (&qfields::burn_bone, 0.0f);
		// fl.burn_off = VR_Burn_ToHand(v, fl.burn_part, p);
		Ent (fl).set (&qfields::burn_off, qc::VR_Burn_ToHand (Ent (v), E (fl)->burn_part, p));
		// else
		// VR_Burn_Anchor(v, fl, p);
	}
	else
	{
		qc::VR_Burn_Anchor (Ent (v), Ent (fl), p);
		// setorigin(fl, p);
	}
	bi::setorigin (Ent (fl), p);
	// fl.burn_next = xFire.burn_flames;
	Ent (fl).set (&qfields::burn_next, E (xFire)->burn_flames);
	// if(xMain || xFire.burn_flames == world)
	t0 = xMain != 0.0f;
	if (!QI (t0))
	{
		t0 = E (xFire)->burn_flames == G->world;
	}
	if (xMain || t0)
	{
		// xFire.burn_flames = fl;
		xFire.set (&qfields::burn_flames, Ent (fl));
		// fl.alpha = 0;
		Ent (fl).set (&qfields::alpha, 0.0f);
		// else
		// fl.burn_next = xFire.burn_flames.burn_next;
	}
	else
	{
		Ent (fl).set (&qfields::burn_next, E (E (xFire)->burn_flames)->burn_next);
		// xFire.burn_flames.burn_next = fl;
		E (xFire)->burn_flames.set (&qfields::burn_next, Ent (fl));
		// xFire.burn_count = xFire.burn_count + 1;
	}
	xFire.set (&qfields::burn_count, E (xFire)->burn_count + 1.0f);
	// vr_burn_scorch_out = fl.burn_out;
	G->vr_burn_scorch_out = E (fl)->burn_out;
	// VR_Burn_Scorch(v, p, 20);
	qc::VR_Burn_Scorch (Ent (v), p, 20.0f);
	// vr_burn_scorch_out = '0 0 0';
	G->vr_burn_scorch_out = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_burn_onbody ? "on it" : "off it", size));
	if (G->vr_burn_onbody != 0.0f)
	{
		ternary_77522 = qstr::on_it.id ();
	}
	else
	{
		ternary_77522 = qstr::off_it.id ();
	}
	bi::dprint (
	    bi::sprintf (qstr::burning_s_flame_g_at_v, E (v)->classname.bits (), E (xFire)->burn_count, p, ternary_77522, size));
	// };
}

// vr_burning.qc:499
void VR_Burn_Spread (Ent xFire)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Spread);
	float pick, pa, pr, ternary_77517, tries, a, r, t0;
	int t13 = I (83883); // (read before written on a path: the VM's slot)
	int v, from;
	glm::vec3 o, side, ternary, side2, p, v0, v1, v2;
	// entity v = xFire.enemy;
	v = E (xFire)->enemy.ofs ();
	// float pick = floor(random() * xFire.burn_count);
	F (OFS_RETURN) = qbi::random ();
	pick = qbi::floor (F (OFS_RETURN) * E (xFire)->burn_count);
	// entity from = xFire.burn_flames;
	from = E (xFire)->burn_flames.ofs ();
	// while(pick > 0 && from.burn_next != world)
	for (;;)
	{
		frame.loop ();
		t0 = pick > 0.0f;
		if (QI (t0))
		{
			t13 = QI (E (from)->burn_next != G->world);
		}
		if (!(t0 && QF (t13)))
			break;
		// from = from.burn_next;
		from = E (from)->burn_next.ofs ();
		// pick = pick - 1;
		pick = pick - 1.0f;
	}
	// }
	// if(from.burn_out != '0 0 0')
	if (qvne (E (from)->burn_out, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// float pa = random() * 360 * 0.0174533;
		t0 = qbi::random () * 360.0f;
		pa = t0 * 0.0174532998f;
		// vector o = from.burn_out;
		o = E (from)->burn_out;
		// side_x = o_y; // (o x up)
		side.x = o.y;
		// side_y = -o_x;
		side.y = 0.0f - o.x;
		// side_z = 0;
		side.z = 0.0f;
		// side = vlen(side) < 0.1 ? '1 0 0' : normalize(side);
		t0 = qbi::vlen (side) < 0.100000001f;
		if (QI (t0))
		{
			ternary = glm::vec3 (1.0f, 0.0f, 0.0f);
		}
		else
		{
			ternary = qbi::normalize (side);
		}
		side = ternary;
		// side2_x = o_y * side_z - o_z * side_y;
		side2.x = (o.y * side.z) - (o.z * side.y);
		// side2_y = o_z * side_x - o_x * side_z;
		side2.y = (o.z * side.x) - (o.x * side.z);
		// side2_z = o_x * side_y - o_y * side_x;
		side2.z = (o.x * side.y) - (o.y * side.x);
		// float pr = from.burn_part > 0 ? 2 + random() * 3 : 5 + random() * 6;
		if (E (from)->burn_part > 0.0f)
		{
			t0 = qbi::random () * 3.0f;
			ternary_77517 = 2.0f + t0;
		}
		else
		{
			t0 = qbi::random () * 6.0f;
			ternary_77517 = 5.0f + t0;
		}
		pr = ternary_77517;
		// vr_burn_part = from.burn_part;
		G->vr_burn_part = E (from)->burn_part;
		// vr_burn_out = o;
		G->vr_burn_out = o;
		// VR_Burn_AddFlame(xFire, from.origin + (side * cos(pa) + side2 * sin(pa)) * pr + '0 0 1' * random() * 2, FALSE);
		v0 = E (from)->origin;
		v1 = side * qbi::cos (pa);
		v2 = side2 * qbi::sin (pa);
		v0 = v0 + ((v1 + v2) * pr);
		v1 = glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::random ();
		qc::VR_Burn_AddFlame (xFire, v0 + (v1 * 2.0f), G->cVR_OffHand);
		// vr_burn_part = 0;
		G->vr_burn_part = 0.0f;
		// vr_burn_out = '0 0 0';
		G->vr_burn_out = glm::vec3 (0.0f, 0.0f, 0.0f);
		// return;
		return;
	}
	// float tries = 0;
	tries = 0.0f;
	// while(tries < 3)
	for (;;)
	{
		frame.loop ();
		if (!(tries < 3.0f))
			break;
		// float a = random() * 360 * 0.0174533;
		t0 = qbi::random () * 360.0f;
		a = t0 * 0.0174532998f;
		// float r = 8 + random() * 10;
		t0 = qbi::random () * 10.0f;
		r = 8.0f + t0;
		// vector p = from.origin;
		p = E (from)->origin;
		// p_x = p_x + cos(a) * r;
		t0 = qbi::cos (a) * r;
		p.x = p.x + t0;
		// p_y = p_y + sin(a) * r;
		t0 = qbi::sin (a) * r;
		p.y = p.y + t0;
		// if(v.health > 0 && !VR_CratePiece_Is(v)) // (a piece's: on its top)
		t0 = E (v)->health > 0.0f;
		if (QI (t0))
		{
			t13 = QI (!qc::VR_CratePiece_Is (Ent (v)));
		}
		if (t0 && QF (t13))
		{
			// p_z = p_z + (random() * 16 - 6); // (fire climbs)
			t0 = qbi::random () * 16.0f;
			p.z = p.z + (t0 - 6.0f);
			// p_z = min(v.absmax_z - 4, max(v.absmin_z + (v.absmax_z - v.absmin_z) * 0.2, p_z));
			t0 = E (v)->absmax.z - 4.0f;
			t13 = QI (E (v)->absmin.z);
			p.z = qbi::min_ (t0, qbi::max_ (QF (t13) + ((E (v)->absmax.z - E (v)->absmin.z) * 0.200000003f), p.z));
		}
		// VR_Burn_OnBody(v, p);
		qc::VR_Burn_OnBody (Ent (v), p);
		// if(vr_burn_onbody)
		if (G->vr_burn_onbody != 0.0f)
		{
			// VR_Burn_AddFlame(xFire, p, FALSE);
			qc::VR_Burn_AddFlame (xFire, p, G->cVR_OffHand);
			// return;
			return;
		}
		// tries = tries + 1;
		tries = tries + 1.0f;
	}
	// }
	// };
}

// vr_burning.qc:558
void VR_Burn_Smoke (Ent xFire, float xLeft)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Smoke);
	float t1 = F (83883); // (read before written on a path: the VM's slot)
	float ternary, t0;
	int v;
	// entity v = xFire.enemy;
	v = E (xFire)->enemy.ofs ();
	// if(v == world || VR_Burn_Wood(v) || (v.flags & FL_CLIENT) || !((v.flags & FL_MONSTER) || v.vr_corpse))
	t0 = v == G->world.ofs () || qc::VR_Burn_Wood (Ent (v));
	if (!QI (t0))
	{
		t1 = (float)((int)E (v)->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = (float)((int)E (v)->flags & (int)G->FL_MONSTER_);
		t1 = !(t1 || E (v)->vr_corpse);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// bodysmoulder(v, xLeft);
	bi::bodysmoulder (Ent (v), xLeft);
	// xFire.burn_smoke_out = xLeft > 0 ? time + xLeft : 0;
	if (xLeft > 0.0f)
	{
		ternary = G->time + xLeft;
	}
	else
	{
		ternary = 0.0f;
	}
	xFire.set (&qfields::burn_smoke_out, ternary);
	// };
}

// vr_burning.qc:579
float VR_Burn_CrackleCount ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_CrackleCount);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, "vr_burn");
	e = bi::find (G->world, fld::classname, qstr::vr_burn).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.burn_crackle > 0)
		if (E (e)->burn_crackle > 0.0f)
		{
			// n = n + 1;
			n = n + 1.0f;
		}
		// e = find(e, classname, "vr_burn");
		e = bi::find (Ent (e), fld::classname, qstr::vr_burn).ofs ();
	}
	// }
	// vr_burn_crackles = n;
	G->vr_burn_crackles = n;
	// return n;
	return n;
}

// vr_burning.qc:595
void VR_Burn_CrackleSet (Ent xFire, float xVol)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_CrackleSet);
	int v;
	// if(xVol == xFire.burn_crackle)
	if (xVol == E (xFire)->burn_crackle)
	{
		// return;
		return;
	}
	// entity v = xFire.enemy;
	v = E (xFire)->enemy.ofs ();
	// if(xVol > 0)
	if (xVol > 0.0f)
	{
		// sound(v, CHAN_BURN, "ambience/fire1.wav", xVol, ATTN_STATIC);
		qc::sound (Ent (v), G->QVR_HS_RIGHT_HIP_HOLSTER_, qstr::ambience_fire1_wav, xVol, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// if(xFire.burn_crackle <= 0)
		if (E (xFire)->burn_crackle <= 0.0f)
		{
			// vr_burn_crackles = vr_burn_crackles + 1;
			G->vr_burn_crackles = G->vr_burn_crackles + 1.0f;
		}
		// else
		// sound(v, CHAN_BURN, "misc/null.wav", 0.1, ATTN_STATIC);
	}
	else
	{
		qc::sound (Ent (v), G->QVR_HS_RIGHT_HIP_HOLSTER_, qstr::misc_null_wav, 0.100000001f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// vr_burn_crackles = max(0, vr_burn_crackles - 1);
		G->vr_burn_crackles = qbi::max_ (0.0f, G->vr_burn_crackles - 1.0f);
		// dprint(sprintf("burning: %s crackles at %g (%g crackling)\n", v.classname, xVol, vr_burn_crackles));
	}
	bi::dprint (bi::sprintf (qstr::burning_s_crackles_at_g_g, E (v)->classname.bits (), xVol, G->vr_burn_crackles));
	// xFire.burn_crackle = xVol;
	xFire.set (&qfields::burn_crackle, xVol);
	// };
}

// vr_burning.qc:623
void VR_Crackles_AfterLoad ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crackles_AfterLoad);
	float t1 = F (83883); // (read before written on a path: the VM's slot)
	float n;
	int e, t0;
	// float n = 0;
	n = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.classname == "vr_flare")
		if (QCPP_SEQ (E (e)->classname, qstr::vr_flare))
		{
			// VR_Flare_Hiss(e); // (the flare gun's flares burning: their hiss again)
			qc::VR_Flare_Hiss (Ent (e));
			// n = n + 1;
			n = n + 1.0f;
		}
		// if(e.wt_crackle)
		if (E (e)->wt_crackle != 0.0f)
		{
			// e.wt_crackle = FALSE;
			Ent (e).set (&qfields::wt_crackle, 0.0f);
			// VR_WallTorch_Crackle(e, TRUE);
			qc::VR_WallTorch_Crackle (Ent (e), G->TRUE_);
			// n = n + 1;
			n = n + 1.0f;
		}
		// if(e.classname == "vr_burn" && e.burn_crackle > 0)
		t0 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_burn));
		if (t0)
		{
			t1 = E (e)->burn_crackle > 0.0f;
		}
		if (QF (t0) && t1)
		{
			// e.burn_crackle = 0;
			Ent (e).set (&qfields::burn_crackle, 0.0f);
			// e.burn_crackle_next = 0;
			Ent (e).set (&qfields::burn_crackle_next, 0.0f);
			// n = n + 1;
			n = n + 1.0f;
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// vr_burn_crackles = 0;
	G->vr_burn_crackles = 0.0f;
	// dprint(sprintf("crackles: %g started again after the load\n", n));
	bi::dprint (bi::sprintf (qstr::crackles_g_started_again_after_the, n));
	// };
}

// vr_burning.qc:652
void VR_Burn_Crackle (Ent xFire)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Crackle);
	float want, ternary, left, most, t0;
	int v, t1;
	// if(time < xFire.burn_crackle_next)
	if (G->time < E (xFire)->burn_crackle_next)
	{
		// return;
		return;
	}
	// xFire.burn_crackle_next = time + 0.25;
	t1 = QCPP_ADDRESS (xFire, fld::burn_crackle_next, 263855);
	QCPP_STOREP (t1, QI (G->time + 0.25f));
	// entity v = xFire.enemy;
	v = E (xFire)->enemy.ofs ();
	// float want = (v.flags & FL_CLIENT) ? 0 : min(1, max(0, cvar_hget(cvarh_vr_burn_sound)));
	if ((float)((int)E (v)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_burn_sound)));
	}
	want = ternary;
	// float left = xFire.burn_end + VR_BURN_FADE - time;
	left = (E (xFire)->burn_end + G->cVR_Forcegrab_AfterFoe) - G->time;
	// if(left < 0.75)
	if (left < 0.75f)
	{
		// want = want * 0.3;
		want = want * 0.300000012f;
		// else if(left < 1.5)
	}
	else if (left < 1.5f)
	{
		// want = want * 0.6;
		want = want * 0.600000024f;
	}
	// if(want > 0 && xFire.burn_crackle <= 0)
	t0 = want > 0.0f;
	if (QI (t0))
	{
		t1 = QI (E (xFire)->burn_crackle <= 0.0f);
	}
	if (t0 && QF (t1))
	{
		// if(left < 1.5)
		if (left < 1.5f)
		{
			// return; // (its flames dying: it never starts now)
			return;
		}
		// float most = cvar_hget(cvarh_vr_burn_sound_max);
		most = qbi::cvar_hget (G->cvarh_vr_burn_sound_max);
		// if(vr_burn_crackles >= most && VR_Burn_CrackleCount() >= most)
		t0 = G->vr_burn_crackles >= most;
		if (QI (t0))
		{
			t1 = QI (qc::VR_Burn_CrackleCount () >= most);
		}
		if (t0 && QF (t1))
		{
			// return; // (as many crackle as may: it burns silent for now)
			return;
		}
		// VR_Burn_CrackleSet(xFire, want);
	}
	qc::VR_Burn_CrackleSet (xFire, want);
	// };
}

// vr_burning.qc:686
void VR_Burn_Out (Ent xFire, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Out);
	int v, fl, n;
	// entity v = xFire.enemy;
	v = E (xFire)->enemy.ofs ();
	// VR_Burn_CrackleSet(xFire, 0);
	qc::VR_Burn_CrackleSet (xFire, 0.0f);
	// if(xFire.burn_smoke_out)
	if (E (xFire)->burn_smoke_out != 0.0f)
	{
		// VR_Burn_Smoke(xFire, 0);
		qc::VR_Burn_Smoke (xFire, 0.0f);
	}
	// entity fl = xFire.burn_flames;
	fl = E (xFire)->burn_flames.ofs ();
	// while(fl != world)
	for (;;)
	{
		frame.loop ();
		if (!(fl != G->world.ofs ()))
			break;
		// entity n = fl.burn_next;
		n = E (fl)->burn_next.ofs ();
		// remove(fl);
		bi::remove (Ent (fl));
		// fl = n;
		fl = n;
	}
	// }
	// xFire.burn_flames = world;
	xFire.set (&qfields::burn_flames, G->world);
	// if(v.burn_fire == xFire)
	if (E (v)->burn_fire == xFire)
	{
		// v.burn_fire = world;
		Ent (v).set (&qfields::burn_fire, G->world);
	}
	// dprint(sprintf("burning: %s out (%s)\n", v.classname, xWhy));
	bi::dprint (bi::sprintf (qstr::burning_s_out_s_nl, E (v)->classname.bits (), xWhy));
	// remove(xFire);
	bi::remove (xFire);
	// };
}

// vr_burning.qc:718
void VR_Burn_Blast (Ent e, Ent xInflictor, Ent xAttacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Blast);
	float share, t0;
	int t1 = I (77508); // (read before written on a path: the VM's slot)
	glm::vec3 mid;
	// float share = cvar_hget(cvarh_vr_burn_blast);
	share = qbi::cvar_hget (G->cvarh_vr_burn_blast);
	// if(share <= 0 || e.burn_fire != world || e == xInflictor || !VR_Burn_Can(e))
	t0 = share <= 0.0f;
	if (!QI (t0))
	{
		t1 = QI (E (e)->burn_fire != G->world);
	}
	t0 = t0 || QF (t1);
	t1 = QI (e == xInflictor);
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!qc::VR_Burn_Can (e));
	}
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	// vector mid = (e.absmin + e.absmax) * 0.5;
	mid = (E (e)->absmin + E (e)->absmax) * 0.5f;
	// if(vlen(mid - xInflictor.origin) > share * (xDamage + 40))
	if (qbi::vlen (mid - E (xInflictor)->origin) > (share * (xDamage + 40.0f)))
	{
		// return;
		return;
	}
	// if(VR_Mat_Has(e, VR_MATP_BLEEDS) && random() >= cvar_hget(cvarh_vr_burn_blast_flesh))
	t0 = qc::VR_Mat_Has (e, 4.0f);
	t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI (qbi::random ());
		t1 = QI (QF (t1) >= qbi::cvar_hget (G->cvarh_vr_burn_blast_flesh));
	}
	if (t0 && QF (t1))
	{
		// return;
		return;
	}
	// traceline(xInflictor.origin, mid, TRUE, world);
	bi::traceline (E (xInflictor)->origin, mid, G->TRUE_, G->world);
	if (G->trace_fraction < 1.0f || !qc::blastTraceClear (xInflictor, e, xDamage))
	{
		// return;
		return;
	}
	// dprint(sprintf("burning: %s set on fire by a blast %.0f units off\n", e.classname, vlen(mid - xInflictor.origin)));
	bi::dprint (
	    bi::sprintf (qstr::burning_s_set_on_fire_by, E (e)->classname.bits (), qbi::vlen (mid - E (xInflictor)->origin)));
	// vr_burn_blasted = vr_burn_blasted + 1;
	G->vr_burn_blasted = G->vr_burn_blasted + 1.0f;
	// vr_burn_blast_last = e;
	G->vr_burn_blast_last = e;
	// VR_Burn_Ignite(e, xAttacker, mid, mid - xInflictor.origin, VR_BURN_TOUCH);
	qc::VR_Burn_Ignite (e, xAttacker, mid, mid - E (xInflictor)->origin, G->TRUE_);
	// };
}

// vr_burning.qc:747
float VR_Burn_CatchRoll (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_CatchRoll);
	float t0;
	// if(!VR_Mat_Has(e, VR_MATP_BLEEDS))
	t0 = qc::VR_Mat_Has (e, 4.0f);
	if (!QI (t0))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return random() < cvar_hget(cvarh_vr_burn_flesh_catch);
	t0 = qbi::random ();
	t0 = t0 < qbi::cvar_hget (G->cvarh_vr_burn_flesh_catch);
	return t0;
}

// vr_burning.qc:756
void VR_Burn_CrateCatch (Ent xFire)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_CrateCatch);
	float vpiece, gap, ternary;
	int t7 = I (83883); // (read before written on a path: the VM's slot)
	int v, e;
	glm::vec3 mid, at;
	bool t0;
	// entity v = xFire.enemy;
	v = E (xFire)->enemy.ofs ();
	// if(cvar_hget(cvarh_vr_burn_crate_spread) <= 0)
	t0 = qbi::cvar_hget (G->cvarh_vr_burn_crate_spread) <= 0.0f;
	if (t0)
	{
		// return;
		return;
	}
	// float vpiece = VR_CratePiece_Is(v);
	vpiece = qc::VR_CratePiece_Is (Ent (v));
	// vector mid = (v.absmin + v.absmax) * 0.5;
	mid = (E (v)->absmin + E (v)->absmax) * 0.5f;
	// entity e = findradius(mid, 128);
	RadiusList inRange (mid, 128.0f);
	e = inRange.next ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// float gap = max(0, cvar_hget((vpiece || VR_CratePiece_Is(e)) ? cvarh_vr_burn_piece_gap : cvarh_vr_burn_crate_gap));
		if (!(vpiece != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_CratePiece_Is (Ent (e));
		}
		if (vpiece || F (OFS_RETURN))
		{
			ternary = G->cvarh_vr_burn_piece_gap;
		}
		else
		{
			ternary = G->cvarh_vr_burn_crate_gap;
		}
		gap = qbi::max_ (0.0f, qbi::cvar_hget (ternary));
		// if(e != v && e.burn_fire == world && VR_Burn_Can(e) && VR_Burn_CatchRoll(e) &&
		t0 = e != v;
		if (t0)
		{
			t7 = QI (E (e)->burn_fire == G->world);
		}
		t0 = ((t0 && QF (t7)) && qc::VR_Burn_Can (Ent (e))) && qc::VR_Burn_CatchRoll (Ent (e));
		if (t0)
		{
			// e.absmin_x <= v.absmax_x + gap && e.absmax_x >= v.absmin_x - gap &&
			t7 = QI (E (e)->absmin.x <= (E (v)->absmax.x + gap));
		}
		t0 = t0 && QF (t7);
		if (t0)
		{
			t7 = QI (E (e)->absmax.x >= (E (v)->absmin.x - gap));
		}
		t0 = t0 && QF (t7);
		if (t0)
		{
			// e.absmin_y <= v.absmax_y + gap && e.absmax_y >= v.absmin_y - gap &&
			t7 = QI (E (e)->absmin.y <= (E (v)->absmax.y + gap));
		}
		t0 = t0 && QF (t7);
		if (t0)
		{
			t7 = QI (E (e)->absmax.y >= (E (v)->absmin.y - gap));
		}
		t0 = t0 && QF (t7);
		if (t0)
		{
			// e.absmin_z <= v.absmax_z + gap && e.absmax_z >= v.absmin_z - gap)
			t7 = QI (E (e)->absmin.z <= (E (v)->absmax.z + gap));
		}
		t0 = t0 && QF (t7);
		if (t0)
		{
			t7 = QI (E (e)->absmax.z >= (E (v)->absmin.z - gap));
		}
		if (t0 && QF (t7))
		{
			// at_x = min(e.absmax_x, max(e.absmin_x, mid_x));
			at.x = qbi::min_ (E (e)->absmax.x, qbi::max_ (E (e)->absmin.x, mid.x));
			// at_y = min(e.absmax_y, max(e.absmin_y, mid_y));
			at.y = qbi::min_ (E (e)->absmax.y, qbi::max_ (E (e)->absmin.y, mid.y));
			// at_z = min(e.absmax_z, max(e.absmin_z, mid_z));
			at.z = qbi::min_ (E (e)->absmax.z, qbi::max_ (E (e)->absmin.z, mid.z));
			// VR_Burn_Ignite(e, xFire.owner, at, at - mid, VR_BURN_SPREAD);
			qc::VR_Burn_Ignite (Ent (e), E (xFire)->owner, at, at - mid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		}
		// e = e.chain;
		e = inRange.next ();
	}
	// }
	// };
}

// vr_burning.qc:787
void VR_Burn_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Think);
	float t5 = F (83893); // (read before written on a path: the VM's slot)
	float dead, crate, piece, wood, client, fit, ternary, fade, grow, most, ternary_77525, ternary_77526, dmg, t0;
	int t4 = I (83883); // (read before written on a path: the VM's slot)
	int v, fire, pfire, fl;
	glm::vec3 mid, p, ternary_77517, q, jit, v0;
	// entity v = self.enemy;
	v = E (G->self)->enemy.ofs ();
	// if(v == world || v.burn_fire != self || !v.modelindex || v.modelindex != self.burn_model || v.vr_gib)
	t0 = v == G->world.ofs ();
	if (!QI (t0))
	{
		t4 = QI (E (v)->burn_fire != G->self);
	}
	t0 = t0 || QF (t4);
	if (!QI (t0))
	{
		t4 = QI (!E (v)->modelindex);
	}
	t0 = t0 || QF (t4);
	if (!QI (t0))
	{
		t5 = E (G->self)->burn_model;
		t4 = QI (E (v)->modelindex != t5);
	}
	t0 = t0 || QF (t4);
	if (t0 || E (v)->vr_gib)
	{
		// self.burn_smoke_out = 0; // (no body left to smoke)
		game::self ().set (&qfields::burn_smoke_out, 0.0f);
		// VR_Burn_Out(self, "gone or gibbed");
		qc::VR_Burn_Out (G->self, qstr::gone_or_gibbed);
		// return;
		return;
	}
	// if(VR_Wound_Level(v) >= 2 && vr_wound_liquid != CONTENT_LAVA)
	t0 = qc::VR_Wound_Level (Ent (v)) >= 2.0f;
	t4 = QI (G->vr_wound_liquid != G->CONTENT_LAVA_);
	if (t0 && QF (t4))
	{
		// particle2((v.absmin + v.absmax) * 0.5, '0 0 30', QVR_PARTICLE_PRESET_BIGSMOKE, 6);
		bi::particle2 ((E (v)->absmin + E (v)->absmax) * 0.5f, glm::vec3 (0.0f, 0.0f, 30.0f), G->IID_WETSUIT_, 6.0f);
		// if(self.burn_smoke_out)
		if (E (G->self)->burn_smoke_out != 0.0f)
		{
			// VR_Burn_Smoke(self, -1); // (doused: it stops smoking)
			qc::VR_Burn_Smoke (G->self, -1.0f);
		}
		// VR_Burn_Out(self, "in a liquid");
		qc::VR_Burn_Out (G->self, qstr::in_a_liquid);
		// return;
		return;
	}
	// float dead = v.health <= 0;
	dead = E (v)->health <= 0.0f;
	// if(dead && !self.burn_dead)
	t0 = dead != 0.0f;
	if (QI (t0))
	{
		t0 = !E (G->self)->burn_dead;
	}
	if (dead && t0)
	{
		// if(!cvar_hget(cvarh_vr_burn_corpses) || !(v.flags & FL_MONSTER) || VR_Burn_Fireproof(v))
		t0 = !qbi::cvar_hget (G->cvarh_vr_burn_corpses);
		if (!QI (t0))
		{
			t4 = QI (!(float)((int)E (v)->flags & (int)G->FL_MONSTER_));
		}
		if ((t0 || QF (t4)) || qc::VR_Burn_Fireproof (Ent (v)))
		{
			// VR_Burn_Out(self, "died");
			qc::VR_Burn_Out (G->self, qstr::died);
			// return;
			return;
		}
		// self.burn_end = max(self.burn_end, time + cvar_hget(cvarh_vr_burn_corpse_time));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_burn_corpse_time);
		F (OFS_RETURN) = qbi::max_ (E (G->self)->burn_end, G->time + F (OFS_RETURN));
		game::self ().set (&qfields::burn_end, F (OFS_RETURN));
		// self.burn_fit_next = 0;
		game::self ().set (&qfields::burn_fit_next, 0.0f);
		// dprint(sprintf("burning: %s died burning: burns as a corpse till %.1f\n", v.classname, self.burn_end));
		bi::dprint (bi::sprintf (qstr::burning_s_died_burning_burns_as, E (v)->classname.bits (), E (G->self)->burn_end));
	}
	// float crate = VR_Crate_Is(v);
	crate = qc::VR_Crate_Is (Ent (v));
	// if(crate && time >= self.burn_end && v.takedamage && cvar_hget(cvarh_vr_burn_crate_break))
	t0 = crate != 0.0f;
	if (QI (t0))
	{
		t0 = G->time >= E (G->self)->burn_end;
	}
	t4 = QI (E (v)->takedamage);
	if (((crate && t0) && QF (t4)) && qbi::cvar_hget (G->cvarh_vr_burn_crate_break))
	{
		// vector mid = (v.absmin + v.absmax) * 0.5;
		mid = (E (v)->absmin + E (v)->absmax) * 0.5f;
		// particle2(mid, '0 0 60', QVR_PARTICLE_PRESET_LAVASPIKE, 24);
		bi::particle2 (mid, glm::vec3 (0.0f, 0.0f, 60.0f), G->MOVETYPE_BOUNCE_, 24.0f);
		// particle2(mid, '0 0 30', QVR_PARTICLE_PRESET_BIGSMOKE, 8);
		bi::particle2 (mid, glm::vec3 (0.0f, 0.0f, 30.0f), G->IID_WETSUIT_, 8.0f);
		// dprint(sprintf("burning: %s burnt through: it breaks\n", v.classname));
		bi::dprint (bi::sprintf (qstr::burning_s_burnt_through_it_breaks, E (v)->classname.bits ()));
		// entity fire = self;
		fire = G->self.ofs ();
		// VR_Burn_Out(fire, "broke");
		qc::VR_Burn_Out (Ent (fire), qstr::broke);
		// v.vr_burnt_through = TRUE; // (its pieces charred: VR_Burn_NewPiece)
		Ent (v).set (&qfields::vr_burnt_through, G->TRUE_);
		// T_Damage(v, world, world, v.health + 1000); // (as from nowhere: its pieces fall where they are)
		qc::T_Damage (Ent (v), G->world, G->world, E (v)->health + 1000.0f);
		// return;
		return;
	}
	// float piece = VR_CratePiece_Is(v);
	piece = qc::VR_CratePiece_Is (Ent (v));
	// if(piece && !v.vr_charred && time >= self.burn_char_at)
	t0 = piece != 0.0f;
	if (QI (t0))
	{
		t0 = !E (v)->vr_charred;
	}
	t0 = piece && t0;
	if (QI (t0))
	{
		t4 = QI (G->time >= E (G->self)->burn_char_at);
	}
	if (t0 && QF (t4))
	{
		// v.skin = VR_PIECE_SKIN_CHARRED; // half burnt: charred under its flames (it burns no more once out)
		Ent (v).set (&qfields::skin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// v.vr_charred = TRUE;
		Ent (v).set (&qfields::vr_charred, G->TRUE_);
		// dprint(sprintf("burning: %s charred\n", v.classname));
		bi::dprint (bi::sprintf (qstr::burning_s_charred_nl, E (v)->classname.bits ()));
	}
	// if(piece && time >= self.burn_end)
	t0 = piece != 0.0f;
	if (QI (t0))
	{
		t0 = G->time >= E (G->self)->burn_end;
	}
	if (piece && t0)
	{
		// entity pfire = self;
		pfire = G->self.ofs ();
		// VR_Burn_Out(pfire, "burnt away");
		qc::VR_Burn_Out (Ent (pfire), qstr::burnt_away);
		// VR_CratePiece_BurnAway(v);
		qc::VR_CratePiece_BurnAway (Ent (v));
		// return;
		return;
	}
	// float wood = crate || piece;
	wood = crate || piece;
	// if(time >= self.burn_end + VR_BURN_FADE)
	if (G->time >= (E (G->self)->burn_end + G->cVR_Forcegrab_AfterFoe))
	{
		// VR_Burn_Out(self, "burnt out");
		qc::VR_Burn_Out (G->self, qstr::burnt_out);
		// return;
		return;
	}
	// self.nextthink = time + 0.05;
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
	// VR_Burn_Crackle(self);
	qc::VR_Burn_Crackle (G->self);
	// if(self.burn_end + VR_BURN_FADE > self.burn_smoke_out + 0.5)
	t4 = QI (E (G->self)->burn_smoke_out + 0.5f);
	if ((E (G->self)->burn_end + G->cVR_Forcegrab_AfterFoe) > QF (t4))
	{
		// VR_Burn_Smoke(self, self.burn_end + VR_BURN_FADE - time); // (lit, or burning on longer)
		qc::VR_Burn_Smoke (G->self, (E (G->self)->burn_end + G->cVR_Forcegrab_AfterFoe) - G->time);
	}
	// float client = v.flags & FL_CLIENT;
	client = (float)((int)E (v)->flags & (int)G->FL_CLIENT_);
	// float fit = !wood && (client || time >= self.burn_fit_next || dead != self.burn_dead);
	t0 = !wood;
	if (QI (t0))
	{
		t4 = QI (client != 0.0f);
		if (!t4)
		{
			t4 = QI (G->time >= E (G->self)->burn_fit_next);
		}
		t4 = QI (client || QF (t4));
		if (!t4)
		{
			t5 = dead != E (G->self)->burn_dead;
		}
		t4 = QI (QF (t4) || t5);
	}
	fit = t0 && QF (t4);
	// self.burn_dead = dead;
	game::self ().set (&qfields::burn_dead, dead);
	// if(fit)
	if (fit != 0.0f)
	{
		// self.burn_fit_next = time + (dead ? 0.15 : 0.25);
		if (dead != 0.0f)
		{
			ternary = 0.150000006f;
		}
		else
		{
			ternary = 0.25f;
		}
		game::self ().set (&qfields::burn_fit_next, G->time + ternary);
	}
	// float fade = min(1, max(0, (self.burn_end + VR_BURN_FADE - time) / VR_BURN_FADE));
	fade = qbi::min_ (1.0f,
	                  qbi::max_ (0.0f,
	                             ((E (G->self)->burn_end + G->cVR_Forcegrab_AfterFoe) - G->time) / G->cVR_Forcegrab_AfterFoe));
	// entity fl = self.burn_flames;
	fl = E (G->self)->burn_flames.ofs ();
	// while(fl != world)
	for (;;)
	{
		frame.loop ();
		if (!(fl != G->world.ofs ()))
			break;
		// vector p = VR_Burn_FlameAt(v, fl);
		p = qc::VR_Burn_FlameAt (Ent (v), Ent (fl));
		// if(fit && client && VR_Burn_OnYourBody(v, p))
		t0 = fit && client;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_Burn_OnYourBody (Ent (v), p);
		}
		if (t0 && F (OFS_RETURN))
		{
			// p = vr_burn_yat;
			p = G->vr_burn_yat;
			// fl.burn_part = vr_burn_ypart;
			Ent (fl).set (&qfields::burn_part, G->vr_burn_ypart);
			// fl.burn_out = vr_burn_yout;
			Ent (fl).set (&qfields::burn_out, G->vr_burn_yout);
			// fl.burn_bone = 0;
			Ent (fl).set (&qfields::burn_bone, 0.0f);
			// fl.burn_off = fl.burn_part > 0 ? VR_Burn_ToHand(v, fl.burn_part, p) : VR_Burn_ToLocal(v, p);
			if (E (fl)->burn_part > 0.0f)
			{
				v0 = qc::VR_Burn_ToHand (Ent (v), E (fl)->burn_part, p);
				ternary_77517 = v0;
			}
			else
			{
				ternary_77517 = qc::VR_Burn_ToLocal (Ent (v), p);
			}
			Ent (fl).set (&qfields::burn_off, ternary_77517);
			// else if(fit && !(client && fl.burn_out != '0 0 0'))
		}
		else
		{
			t0 = fit != 0.0f;
			if (QI (t0))
			{
				t0 = client != 0.0f;
				if (QI (t0))
				{
					t0 = qvne (E (fl)->burn_out, glm::vec3 (0.0f, 0.0f, 0.0f));
				}
				t0 = !(client && t0);
			}
			if (fit && t0)
			{
				// vector q = VR_Burn_OnBody(v, p);
				q = qc::VR_Burn_OnBody (Ent (v), p);
				// if(vr_burn_onbody)
				if (G->vr_burn_onbody != 0.0f)
				{
					// p = q;
					p = q;
					// VR_Burn_Anchor(v, fl, p);
					qc::VR_Burn_Anchor (Ent (v), Ent (fl), p);
				}
				// setorigin(fl, p);
			}
		}
		bi::setorigin (Ent (fl), p);
		// float grow = min(1, 0.3 + 0.7 * (time - fl.burn_born) / VR_BURN_GROW);
		grow = qbi::min_ (1.0f, 0.300000012f + ((0.699999988f * (G->time - E (fl)->burn_born)) / G->VR_BLADE_FROM_CLUB_));
		// fl.scale = fl.burn_size * min(grow, fade);
		t0 = E (fl)->burn_size;
		t0 = t0 * qbi::min_ (grow, fade);
		Ent (fl).set (&qfields::scale, t0);
		// fl = fl.burn_next;
		fl = E (fl)->burn_next.ofs ();
	}
	// }
	// if(time >= self.burn_end)
	if (G->time >= E (G->self)->burn_end)
	{
		// return; // (shrinking away: no more spreading or damage)
		return;
	}
	// if(time >= self.burn_catch_next) // (anything burning: VR_Burn_CrateCatch)
	if (G->time >= E (G->self)->burn_catch_next)
	{
		// self.burn_catch_next = time + 0.5;
		game::self ().set (&qfields::burn_catch_next, G->time + 0.5f);
		// VR_Burn_CrateCatch(self);
		qc::VR_Burn_CrateCatch (G->self);
	}
	// if(time >= self.burn_spread_next)
	if (G->time >= E (G->self)->burn_spread_next)
	{
		// self.burn_spread_next = time + max(0.05, cvar_hget(cvarh_vr_burn_spread));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_burn_spread);
		F (OFS_RETURN) = qbi::max_ (0.0500000007f, F (OFS_RETURN));
		game::self ().set (&qfields::burn_spread_next, G->time + F (OFS_RETURN));
		// float most = cvar_hget(crate ? cvarh_vr_burn_crate_flames : (piece ? cvarh_vr_burn_piece_flames : cvarh_vr_burn_flames));
		if (crate != 0.0f)
		{
			ternary_77525 = G->cvarh_vr_burn_crate_flames;
		}
		else
		{
			if (piece != 0.0f)
			{
				ternary_77526 = G->cvarh_vr_burn_piece_flames;
			}
			else
			{
				ternary_77526 = G->cvarh_vr_burn_flames;
			}
			ternary_77525 = ternary_77526;
		}
		most = qbi::cvar_hget (ternary_77525);
		// if(self.burn_count < min(most, cvar_hget(cvarh_vr_burn_flames_max)))
		t0 = E (G->self)->burn_count;
		t0 = t0 < qbi::min_ (most, qbi::cvar_hget (G->cvarh_vr_burn_flames_max));
		if (QI (t0))
		{
			// VR_Burn_Spread(self);
			qc::VR_Burn_Spread (G->self);
		}
		// if(time < self.burn_tick)
	}
	if (G->time < E (G->self)->burn_tick)
	{
		// return;
		return;
	}
	// self.burn_tick = time + VR_BURN_TICK;
	game::self ().set (&qfields::burn_tick, G->time + G->cVR_Forcegrab_AfterFoe);
	// float dmg = cvar_hget(cvarh_vr_burn_damage) * VR_BURN_TICK;
	dmg = qbi::cvar_hget (G->cvarh_vr_burn_damage) * G->cVR_Forcegrab_AfterFoe;
	// if(dead)
	if (dead != 0.0f)
	{
		// dmg = dmg * cvar_hget(cvarh_vr_burn_corpse_damage);
		dmg = dmg * qbi::cvar_hget (G->cvarh_vr_burn_corpse_damage);
	}
	// if(wood)
	if (wood != 0.0f)
	{
		// dmg = 0; // (it burns through: it breaks or burns away at its time's end)
		dmg = 0.0f;
	}
	// if((v.flags & FL_CLIENT) && v.waterlevel > 0 && v.watertype == CONTENT_LAVA)
	t0 = (float)((int)E (v)->flags & (int)G->FL_CLIENT_);
	t4 = QI (t0 != 0.0f);
	if (t4)
	{
		t4 = QI (E (v)->waterlevel > 0.0f);
	}
	t0 = t0 && QF (t4);
	if (QI (t0))
	{
		t4 = QI (E (v)->watertype == G->CONTENT_LAVA_);
	}
	if (t0 && QF (t4))
	{
		// dmg = 0; // (a player in lava: the lava's own damage alone, client.qc's WaterMove; it burns on once out)
		dmg = 0.0f;
	}
	// fl = self.burn_flames;
	fl = E (G->self)->burn_flames.ofs ();
	// while(fl != world)
	for (;;)
	{
		frame.loop ();
		if (!(fl != G->world.ofs ()))
			break;
		// particle2(fl.origin, '0 0 40', QVR_PARTICLE_PRESET_LAVASPIKE, 2); // embers
		bi::particle2 (E (fl)->origin, glm::vec3 (0.0f, 0.0f, 40.0f), G->MOVETYPE_BOUNCE_, 2.0f);
		// jit_x = crandom() * 3; // (the burns spread round it, tick by tick)
		jit.x = qc::crandom () * 3.0f;
		// jit_y = crandom() * 3;
		jit.y = qc::crandom () * 3.0f;
		// jit_z = crandom() * 3;
		jit.z = qc::crandom () * 3.0f;
		// vr_burn_scorch_out = fl.burn_out;
		G->vr_burn_scorch_out = E (fl)->burn_out;
		// VR_Burn_Scorch(v, fl.origin + jit, min(60, 16 + 4 * (time - fl.burn_born))); // (wider as it burns on)
		v0 = E (fl)->origin + jit;
		F (OFS_RETURN) = qbi::min_ (60.0f, 16.0f + (4.0f * (G->time - E (fl)->burn_born)));
		qc::VR_Burn_Scorch (Ent (v), v0, F (OFS_RETURN));
		// vr_burn_scorch_out = '0 0 0';
		G->vr_burn_scorch_out = glm::vec3 (0.0f, 0.0f, 0.0f);
		// fl = fl.burn_next;
		fl = E (fl)->burn_next.ofs ();
	}
	// }
	// particle2(self.burn_flames.origin, '0 0 20', QVR_PARTICLE_PRESET_SMOKE, 2);
	bi::particle2 (E (E (G->self)->burn_flames)->origin, glm::vec3 (0.0f, 0.0f, 20.0f), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 2.0f);
	// if(AD_BurnHurt(self, v)) {} // AD support: AD's burning on you (its debuff, merged): AD's damage (vr_ad_player.qc)
	t0 = qc::AD_BurnHurt (G->self, Ent (v)) != 0.0f;
	if (QI (t0))
	{
		// };
		return;
	}
	// else if(dmg > 0 && v.takedamage)
	if ((dmg > 0.0f) && E (v)->takedamage)
	{
		// dprint(sprintf("burning: %s burns for %g (%g flames, health %g)\n", v.classname, dmg, self.burn_count, v.health));
		bi::dprint (
		    bi::sprintf (qstr::burning_s_burns_for_g_g, E (v)->classname.bits (), dmg, E (G->self)->burn_count, E (v)->health));
		// VR_Hit_BeginBloodless(self.burn_flames.origin, '0 0 -1'); // (fire burns it: its own scorches, no blood sprayed)
		qc::VR_Hit_BeginBloodless (E (E (G->self)->burn_flames)->origin, glm::vec3 (0.0f, 0.0f, -1.0f));
		// T_Damage(v, self, self.owner, dmg); // (vr_debug_shots logs it: "by vr_burn")
		qc::T_Damage (Ent (v), G->self, Ent (QI (E (G->self)->owner.bits ())), dmg);
		// VR_Hit_End();
		qc::VR_Hit_End ();
	}
	// };
}

// vr_burning.qc:967
void VR_Burn_Ignite (Ent xVictim, Ent xAttacker, glm::vec3 xAt, glm::vec3 xDir, float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Ignite);
	if (xVictim->vr_debris >= 3.f)
	{
		dynamite::ignite (xVictim, xAttacker);
		return;
	}
	float t1 = F (77519); // (read before written on a path: the VM's slot)
	float t2 = F (83893); // (read before written on a path: the VM's slot)
	float crate, wood, dead, len, ternary, ternary_77513, fresh, ternary_77516, t0;
	int f, how;
	// if(!VR_Burn_Can(xVictim) || (xVictim == xAttacker && !VR_SelfShot_Live(xVictim)))
	t0 = !qc::VR_Burn_Can (xVictim);
	if (!QI (t0))
	{
		t1 = xVictim == xAttacker;
		if (QI (t1))
		{
			t2 = !qc::VR_SelfShot_Live (xVictim);
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float crate = VR_Crate_Is(xVictim);
	crate = qc::VR_Crate_Is (xVictim);
	// float wood = VR_Burn_Wood(xVictim);
	wood = qc::VR_Burn_Wood (xVictim);
	// float dead = xVictim.health <= 0;
	dead = E (xVictim)->health <= 0.0f;
	// float len = cvar_hget(dead ? cvarh_vr_burn_corpse_time : cvarh_vr_burn_time);
	if (dead != 0.0f)
	{
		ternary = G->cvarh_vr_burn_corpse_time;
	}
	else
	{
		ternary = G->cvarh_vr_burn_time;
	}
	len = qbi::cvar_hget (ternary);
	// if(wood)
	if (wood != 0.0f)
	{
		// len = cvar_hget(crate ? cvarh_vr_burn_crate_time : cvarh_vr_burn_piece_time);
		if (crate != 0.0f)
		{
			ternary_77513 = G->cvarh_vr_burn_crate_time;
		}
		else
		{
			ternary_77513 = G->cvarh_vr_burn_piece_time;
		}
		len = qbi::cvar_hget (ternary_77513);
	}
	// if(vr_burn_len > 0)
	if (G->vr_burn_len > 0.0f)
	{
		// len = vr_burn_len;
		len = G->vr_burn_len;
	}
	// if(len <= 0 || (!dead && !wood && cvar_hget(cvarh_vr_burn_damage) <= 0))
	t0 = len <= 0.0f;
	if (!QI (t0))
	{
		t2 = !wood;
		t1 = ((!dead) && t2) && qbi::cvar_hget (G->cvarh_vr_burn_damage) <= 0.0f;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(xDir == '0 0 0')
	if (qveq (xDir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// xDir = '0 0 -1';
		xDir = glm::vec3 (0.0f, 0.0f, -1.0f);
	}
	// if(xHow == VR_BURN_BLOW && !dead)
	t1 = !dead;
	if ((xHow == G->cVR_OffHand) && t1)
	{
		// woundevent(xVictim, xAt, normalize(xDir), QVR_WOUND_BURN, 14, wood); // scorched where the head struck (wood: no wound)
		bi::woundevent (xVictim, xAt, qbi::normalize (xDir), G->AID_LAVA_NAILS_, 14.0f, wood);
	}
	// entity f = xVictim.burn_fire;
	f = E (xVictim)->burn_fire.ofs ();
	// float fresh = f == world || f.classname != "vr_burn" || f.enemy != xVictim;
	t0 = f == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = QCPP_SNE (E (f)->classname, qstr::vr_burn);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (f)->enemy != xVictim;
	}
	fresh = t0 || t1;
	// if(fresh)
	if (fresh != 0.0f)
	{
		// f = spawn();
		f = bi::spawn ().ofs ();
		// f.classname = "vr_burn";
		Ent (f).set (&qfields::classname, qstr::vr_burn);
		// (sysdmg: what its ticks are: VR_Hit_InflictorFlags)
		Ent (f).set (&qfields::vr_dmgflags, (float)(dmgf::fire | dmgf::dot | dmgf::noImpulse | dmgf::bloodless));
		// f.enemy = xVictim;
		Ent (f).set (&qfields::enemy, xVictim);
		// f.movetype = MOVETYPE_NONE;
		Ent (f).set (&qfields::movetype, 0.0f);
		// f.solid = SOLID_NOT;
		Ent (f).set (&qfields::solid, 0.0f);
		// f.burn_model = xVictim.modelindex;
		Ent (f).set (&qfields::burn_model, E (xVictim)->modelindex);
		// f.burn_dead = dead;
		Ent (f).set (&qfields::burn_dead, dead);
		// f.burn_tick = time + VR_BURN_TICK;
		Ent (f).set (&qfields::burn_tick, G->time + G->cVR_Forcegrab_AfterFoe);
		// f.burn_spread_next = time + max(0.05, cvar_hget(cvarh_vr_burn_spread));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_burn_spread);
		F (OFS_RETURN) = qbi::max_ (0.0500000007f, F (OFS_RETURN));
		Ent (f).set (&qfields::burn_spread_next, G->time + F (OFS_RETURN));
		// f.burn_catch_next = time + (wood ? cvar_hget(cvarh_vr_burn_crate_spread) : 0.5); // (a body's: from its first half second)
		if (wood != 0.0f)
		{
			t0 = qbi::cvar_hget (G->cvarh_vr_burn_crate_spread);
			ternary_77516 = t0;
		}
		else
		{
			ternary_77516 = 0.5f;
		}
		Ent (f).set (&qfields::burn_catch_next, G->time + ternary_77516);
		// f.think = VR_Burn_Think;
		Ent (f).set (&qfields::think, G->VR_Burn_Think);
		// f.nextthink = time;
		Ent (f).set (&qfields::nextthink, G->time);
		// f.burn_crackle_next = time + 0.3; // (the whoosh first)
		Ent (f).set (&qfields::burn_crackle_next, G->time + 0.300000012f);
		// setorigin(f, xVictim.origin);
		bi::setorigin (Ent (f), E (xVictim)->origin);
		// xVictim.burn_fire = f;
		xVictim.set (&qfields::burn_fire, Ent (f));
		// f.burn_char_at = time + len * 0.5;
		Ent (f).set (&qfields::burn_char_at, G->time + (len * 0.5f));
		// if(xHow != VR_BURN_SCATTER)
		if (xHow != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// sound(xVictim, CHAN_AUTO, "vr/torch_light.wav", 0.6, ATTN_NORM);
			qc::sound (xVictim, G->cVR_OffHand, qstr::vr_torch_light_wav, 0.600000024f, G->TRUE_);
		}
		// VR_Burn_AddFlame(f, xAt, TRUE);
		qc::VR_Burn_AddFlame (Ent (f), xAt, G->TRUE_);
		// xVictim.burn_add_next = time + VR_BURN_ADD_GAP;
		xVictim.set (&qfields::burn_add_next, G->time + G->VR_BLADE_FROM_CLUB_);
		// else if(time >= xVictim.burn_add_next && f.burn_count < cvar_hget(cvarh_vr_burn_flames_max))
	}
	else
	{
		t0 = G->time >= E (xVictim)->burn_add_next;
		if (QI (t0))
		{
			t1 = E (f)->burn_count;
			t1 = t1 < qbi::cvar_hget (G->cvarh_vr_burn_flames_max);
		}
		if (t0 && t1)
		{
			// xAt_x = xAt_x + crandom() * 5; // (hits on one spot: flames side by side)
			t0 = qc::crandom () * 5.0f;
			xAt.x = xAt.x + t0;
			// xAt_y = xAt_y + crandom() * 5;
			t0 = qc::crandom () * 5.0f;
			xAt.y = xAt.y + t0;
			// VR_Burn_AddFlame(f, xAt, FALSE);
			qc::VR_Burn_AddFlame (Ent (f), xAt, G->cVR_OffHand);
			// xVictim.burn_add_next = time + VR_BURN_ADD_GAP;
			xVictim.set (&qfields::burn_add_next, G->time + G->VR_BLADE_FROM_CLUB_);
		}
		// f.owner = xAttacker;
	}
	Ent (f).set (&qfields::owner, xAttacker);
	// xVictim.burn_lit = time;
	xVictim.set (&qfields::burn_lit, G->time);
	// if(!wood || fresh)
	if ((!wood) || fresh)
	{
		// f.burn_end = max(f.burn_end, time + len); // (never longer than one lighting's time from the last; wood's: its first)
		Ent (f).set (&qfields::burn_end, qbi::max_ (E (f)->burn_end, G->time + len));
	}
	// string how = "a missile";
	how = qstr::a_missile.id ();
	// if(xHow == VR_BURN_BLOW)
	if (xHow == G->cVR_OffHand)
	{
		// how = "a blow";
		how = qstr::a_blow.id ();
		// else if(xHow == VR_BURN_TOUCH)
	}
	else if (xHow == G->TRUE_)
	{
		// how = "a touch";
		how = qstr::a_touch.id ();
		// else if(xHow == VR_BURN_SPREAD)
	}
	else if (xHow == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// how = "burning wood";
		how = qstr::burning_wood.id ();
		// else if(xHow == VR_BURN_SCATTER)
	}
	else if (xHow == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// how = "its crate broke burning";
		how = qstr::its_crate_broke_burning.id ();
		// else if(xHow == VR_BURN_LAVA)
	}
	else if (xHow == G->AID_LAVA_NAILS_)
	{
		// how = "lava";
		how = qstr::lava.id ();
	}
	// xAttacker.classname, f.burn_end, f.burn_count));
	bi::dprint (bi::sprintf (qstr::burning_s_lit_s_by_s,
	                         E (xVictim)->classname.bits (),
	                         how,
	                         E (xAttacker)->classname.bits (),
	                         E (f)->burn_end,
	                         E (f)->burn_count));
	// };
}

// vr_burning.qc:1064
float VR_Burn_JustLit (Ent xPiece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_JustLit);
	float t0;
	int t1 = I (83883); // (read before written on a path: the VM's slot)
	// return xPiece.burn_lit == time && xPiece.burn_fire != world;
	t0 = E (xPiece)->burn_lit == G->time;
	if (QI (t0))
	{
		t1 = QI (E (xPiece)->burn_fire != G->world);
	}
	return t0 && QF (t1);
}

// vr_burning.qc:1072
void VR_Burn_NewPiece (Ent xCrate, Ent xPiece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_NewPiece);
	float t0, t1;
	int f;
	// if(xCrate.vr_burnt_through && cvar_hget(cvarh_vr_burn_crate_char))
	t0 = E (xCrate)->vr_burnt_through;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_burn_crate_char);
	}
	if (t0 && F (OFS_RETURN))
	{
		// xPiece.skin = VR_PIECE_SKIN_CHARRED;
		xPiece.set (&qfields::skin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// xPiece.vr_charred = TRUE;
		xPiece.set (&qfields::vr_charred, G->TRUE_);
		// return;
		return;
	}
	// entity f = xCrate.burn_fire;
	f = E (xCrate)->burn_fire.ofs ();
	// if(f != world && f.classname == "vr_burn" && f.enemy == xCrate)
	t0 = f != G->world.ofs ();
	if (QI (t0))
	{
		t1 = QCPP_SEQ (E (f)->classname, qstr::vr_burn);
	}
	if ((t0 && t1) && E (f)->enemy == xCrate)
	{
		// VR_Burn_Ignite(xPiece, f.owner, (xPiece.absmin + xPiece.absmax) * 0.5 + '0 0 4', '0 0 -1', VR_BURN_SCATTER);
		qc::VR_Burn_Ignite (xPiece,
		                    E (f)->owner,
		                    ((E (xPiece)->absmin + E (xPiece)->absmax) * 0.5f) + glm::vec3 (0.0f, 0.0f, 4.0f),
		                    glm::vec3 (0.0f, 0.0f, -1.0f),
		                    G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// };
}

// vr_burning.qc:1089
float VR_Burn_IsSource (Ent xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_IsSource);
	float t0, t1;
	// if(xThing == world)
	if (xThing == G->world)
	{
		// return FALSE;
		return 0.0f;
	}
	// return (VR_WallTorch_IsTorch(xThing) && xThing.wt_state == 1 && xThing.wt_fire > 0) || VR_HotBlade_ThingHot(xThing);
	t0 = qc::VR_WallTorch_IsTorch (xThing);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (xThing)->wt_state == 1.0f;
	}
	t0 = (t0 && t1) && E (xThing)->wt_fire > 0.0f;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_HotBlade_ThingHot (xThing);
	}
	return t0 || F (OFS_RETURN);
}

// vr_burning.qc:1100
float VR_Burn_FromThing (Ent xVictim, Ent xThing, Ent xBy, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_FromThing);
	float t0;
	// if(!VR_Burn_IsSource(xThing))
	t0 = qc::VR_Burn_IsSource (xThing);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_Burn_Ignite(xVictim, xBy, xAt, xDir, VR_BURN_BLOW);
	qc::VR_Burn_Ignite (xVictim, xBy, xAt, xDir, G->cVR_OffHand);
	// return TRUE;
	return G->TRUE_;
}

// vr_burning.qc:1112
float VR_Burn_PieceStruck (Ent xPlayer, float xHand, Ent xPiece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_PieceStruck);
	int t;
	glm::vec3 v3;
	// entity t = VR_Carry_Held(xPlayer, xHand);
	t = qc::VR_Carry_Held (xPlayer, xHand).ofs ();
	// if(!VR_Burn_IsSource(t) || !VR_Burn_Can(xPiece))
	if (!qc::VR_Burn_IsSource (Ent (t)) || !qc::VR_Burn_Can (xPiece))
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_Burn_FromThing(xPiece, t, xPlayer, (xPiece.absmin + xPiece.absmax) * 0.5, VRGetEntHandVel(xPlayer, xHand));
	v3 = (E (xPiece)->absmin + E (xPiece)->absmax) * 0.5f;
	qc::VR_Burn_FromThing (xPiece,
	                       Ent (t),
	                       xPlayer,
	                       v3,
	                       (E (xPlayer)->handvel * float (xHand != G->cVR_OffHand)) +
	                           (E (xPlayer)->offhandvel * float (xHand == G->cVR_OffHand)));
	// return xPiece.burn_fire != world;
	return E (xPiece)->burn_fire != G->world;
}

// vr_burning.qc:1125
void VR_Burn_LavaNail (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_LavaNail);
	float t0, t1;
	// if(cvar_hget(cvarh_vr_burn_lava_nails) && (self.owner.flags & (FL_CLIENT | FL_MONSTER)))
	t0 = qbi::cvar_hget (G->cvarh_vr_burn_lava_nails);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (self->owner)->flags & (int)40.0f);
	}
	if (t0 && t1)
	{
		// VR_Burn_Ignite(other, self.owner, self.origin, self.velocity, VR_BURN_NAIL);
		qc::VR_Burn_Ignite (G->other, self->owner, self->origin, self->velocity, G->VR_ATT_DAGGER_);
	}
	// };
}

// vr_burning.qc:1134
float VR_Burn_Touches (Ent e, glm::vec3 xHead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Touches);
	float t10 = F (83893); // (read before written on a path: the VM's slot)
	float r, f, t9;
	glm::vec3 l, lo, hi;
	// float r = 8;
	r = 8.0f;
	// if(xHead_x < e.absmin_x - r || xHead_x > e.absmax_x + r || xHead_y < e.absmin_y - r || xHead_y > e.absmax_y + r ||
	t9 = xHead.x < (E (e)->absmin.x - r);
	if (!QI (t9))
	{
		t10 = xHead.x > (E (e)->absmax.x + r);
	}
	t9 = t9 || t10;
	if (!QI (t9))
	{
		t10 = xHead.y < (E (e)->absmin.y - r);
	}
	t9 = t9 || t10;
	if (!QI (t9))
	{
		t10 = xHead.y > (E (e)->absmax.y + r);
	}
	t9 = t9 || t10;
	if (!QI (t9))
	{
		// xHead_z < e.absmin_z - r || xHead_z > e.absmax_z + r)
		t10 = xHead.z < (E (e)->absmin.z - r);
	}
	if ((t9 || t10) || xHead.z > (E (e)->absmax.z + r))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_Burn_Wood(e))
	t9 = qc::VR_Burn_Wood (e) != 0.0f;
	if (QI (t9))
	{
		// vector l = VR_Burn_ToLocal(e, xHead);
		l = qc::VR_Burn_ToLocal (e, xHead);
		// vector lo = modelbounds(e, 0) - '1 1 1' * r;
		lo = bi::modelbounds (e, 0.0f) - (glm::vec3 (1.0f, 1.0f, 1.0f) * r);
		// vector hi = modelbounds(e, 1) + '1 1 1' * r;
		hi = bi::modelbounds (e, 1.0f) + (glm::vec3 (1.0f, 1.0f, 1.0f) * r);
		// return l_x >= lo_x && l_x <= hi_x && l_y >= lo_y && l_y <= hi_y && l_z >= lo_z && l_z <= hi_z;
		t9 = (l.x >= lo.x) && (l.x <= hi.x);
		t9 = t9 && (l.y >= lo.y);
		t9 = t9 && (l.y <= hi.y);
		t9 = t9 && (l.z >= lo.z);
		return t9 && (l.z <= hi.z);
	}
	// float f = hitmodel_any(e, xHead, xHead + '0 0 1', r);
	f = bi::hitmodel_any (e, xHead, xHead + glm::vec3 (0.0f, 0.0f, 1.0f), r);
	// return f >= 0 || f == -2;
	return (f >= 0.0f) || (f == -2.0f);
}

// vr_burning.qc:1156
void VR_Burn_TorchTouch (Ent t, glm::vec3 xHead, Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_TorchTouch);
	float t0, t1;
	int e, ternary;
	// if(!cvar_hget(cvarh_vr_burn_touch))
	t0 = qbi::cvar_hget (G->cvarh_vr_burn_touch);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// entity e = findradius(xHead, 96);
	RadiusList inRange (xHead, 96.0f);
	e = inRange.next ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e != xBy && e != t && e.burn_add_next <= time && VR_Burn_Can(e) && VR_Burn_Touches(e, xHead))
		t1 = e != t.ofs ();
		t0 = (e != xBy.ofs ()) && t1;
		if (QI (t0))
		{
			t1 = E (e)->burn_add_next <= G->time;
		}
		t0 = (t0 && t1) && qc::VR_Burn_Can (Ent (e));
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_Burn_Touches (Ent (e), xHead);
		}
		if (t0 && F (OFS_RETURN))
		{
			// VR_Burn_Ignite(e, xBy == world ? t : xBy, xHead, t.velocity, VR_BURN_TOUCH);
			if (xBy == G->world)
			{
				ternary = t.ofs ();
			}
			else
			{
				ternary = xBy.ofs ();
			}
			qc::VR_Burn_Ignite (Ent (e), Ent (ternary), xHead, E (t)->velocity, G->TRUE_);
		}
		// e = e.chain;
		e = inRange.next ();
	}
	// }
	// };
}

// vr_burning.qc:1188
void VR_Burn_OnYou (Ent t, float dt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_OnYou);
	float t1 = F (77550); // (read before written on a path: the VM's slot)
	float hand, selfOn, dropOn, got, deep, parts, other, ternary, onYou, upsideDown, onHand, ternary_77525, ternary_77526,
	    buzz, need, side, ternary_77531, ternary_77532, k, ternary_77537, amp, needD, kd, ternary_77545, t0, t2;
	int p, ternary_77543;
	glm::vec3 at, out, headAt, handAt, ternary_77533, hp;
	// entity p = t.carry_player;
	p = E (t)->carry_player.ofs ();
	// float hand = -1;
	hand = -1.0f;
	// if(p != world && t.wt_fire > 0 && p.health > 0)
	t0 = p != G->world.ofs ();
	if (QI (t0))
	{
		t1 = E (t)->wt_fire > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (p)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// if(VR_Carry_Held(p, cVR_MainHand) == t)
		t0 = qc::VR_Carry_Held (Ent (p), G->TRUE_) == t;
		if (QI (t0))
		{
			// hand = cVR_MainHand;
			hand = G->TRUE_;
			// else if(VR_Carry_Held(p, cVR_OffHand) == t)
		}
		else
		{
			t0 = qc::VR_Carry_Held (Ent (p), G->cVR_OffHand) == t;
			if (QI (t0))
			{
				// hand = cVR_OffHand;
				hand = G->cVR_OffHand;
			}
			// float selfOn = cvar_hget(cvarh_vr_burn_self);
		}
	}
	selfOn = qbi::cvar_hget (G->cvarh_vr_burn_self);
	// float dropOn = cvar_hget(cvarh_vr_burn_drop);
	dropOn = qbi::cvar_hget (G->cvarh_vr_burn_drop);
	// if(hand < 0 || (!selfOn && !dropOn))
	if (hand < 0.0f || ((!selfOn) && (!dropOn)))
	{
		// t.wt_burn_on = 0;
		t.set (&qfields::wt_burn_on, 0.0f);
		// t.wt_drop_on = 0;
		t.set (&qfields::wt_drop_on, 0.0f);
		// return;
		return;
	}
	// float got = torchflametouch(t);
	got = bi::torchflametouch (t);
	// (blades: the other hand's blade in the torch's flame, that hand not: it is spared; bit 2 the other hand)
	got = guardHands (Ent (p), got, hand == G->TRUE_ ? 2 : 0, hand == G->TRUE_ ? 0 : 2);
	// float deep = floor(got / 256); // (the deepest contact's bit, but the holding hand's)
	deep = qbi::floor (got / 256.0f);
	// float parts = got - deep * 256;
	parts = got - (deep * 256.0f);
	// vector at = trace_endpos;
	at = G->trace_endpos;
	// vector out = trace_plane_normal;
	out = G->trace_plane_normal;
	// float other = hand == cVR_MainHand ? cVR_OffHand : cVR_MainHand;
	if (hand == G->TRUE_)
	{
		ternary = G->cVR_OffHand;
	}
	else
	{
		ternary = G->TRUE_;
	}
	other = ternary;
	// float onYou = selfOn && (parts & VR_BURN_ON_YOU);
	onYou = selfOn && (float)((int)parts & (int)G->VR_BURN_ON_YOU_);
	// vector headAt = VR_WallTorch_Head(t);
	headAt = qc::VR_WallTorch_Head (t);
	// vector handAt = VRGetEntHandPos(p, hand);
	handAt = (E (p)->handpos * float (hand != G->cVR_OffHand)) + (E (p)->offhandpos * float (hand == G->cVR_OffHand));
	// float upsideDown = headAt_z < handAt_z - 2;
	upsideDown = headAt.z < (handAt.z - 2.0f);
	// float onHand = dropOn && (parts & 1) && upsideDown;
	onHand = (dropOn && (float)((int)parts & (int)1.0f)) && upsideDown;
	// t.wt_burn_on = onYou ? t.wt_burn_on + dt : max(0, t.wt_burn_on - 2 * dt);
	if (onYou != 0.0f)
	{
		ternary_77525 = E (t)->wt_burn_on + dt;
	}
	else
	{
		ternary_77525 = qbi::max_ (0.0f, E (t)->wt_burn_on - (2.0f * dt));
	}
	t.set (&qfields::wt_burn_on, ternary_77525);
	// t.wt_drop_on = onHand ? t.wt_drop_on + dt : max(0, t.wt_drop_on - 2 * dt);
	if (onHand != 0.0f)
	{
		ternary_77526 = E (t)->wt_drop_on + dt;
	}
	else
	{
		ternary_77526 = qbi::max_ (0.0f, E (t)->wt_drop_on - (2.0f * dt));
	}
	t.set (&qfields::wt_drop_on, ternary_77526);
	// float buzz = max(0, cvar_hget(cvarh_vr_burn_self_haptic));
	buzz = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_burn_self_haptic));
	// entity oldSelf = self;
	// self = p;
	const SelfScope selfScope {Ent (p)};
	// if(onYou)
	if (onYou != 0.0f)
	{
		// float need = max(0, cvar_hget(cvarh_vr_burn_self_time));
		need = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_burn_self_time));
		// float side = (deep & VR_BURN_ON_OTHER) ? other : hand;
		if ((float)((int)deep & (int)G->MOVETYPE_BOUNCE_) != 0.0f)
		{
			ternary_77531 = other;
		}
		else
		{
			ternary_77531 = hand;
		}
		side = ternary_77531;
		// if(t.wt_burn_on >= need)
		if (E (t)->wt_burn_on >= need)
		{
			// vr_burn_part = (deep & (VR_BURN_ON_OTHER | VR_BURN_ON_HOLD)) ? side + 1 : 0;
			if ((float)((int)deep & (int)15.0f) != 0.0f)
			{
				ternary_77532 = side + 1.0f;
			}
			else
			{
				ternary_77532 = 0.0f;
			}
			G->vr_burn_part = ternary_77532;
			// vr_burn_out = out == '0 0 0' ? '0 0 1' : out;
			if (qveq (out, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				ternary_77533 = glm::vec3 (0.0f, 0.0f, 1.0f);
			}
			else
			{
				ternary_77533 = out;
			}
			G->vr_burn_out = ternary_77533;
			// deep, at, t.wt_burn_on));
			bi::dprint (bi::sprintf (qstr::burning_your_torch_s_flame_on, parts, deep, at, E (t)->wt_burn_on));
			// VR_Burn_Ignite(p, t, at, vr_burn_out * -1, VR_BURN_TOUCH);
			qc::VR_Burn_Ignite (Ent (p), t, at, G->vr_burn_out * -1.0f, G->TRUE_);
			// vr_burn_part = 0;
			G->vr_burn_part = 0.0f;
			// vr_burn_out = '0 0 0';
			G->vr_burn_out = glm::vec3 (0.0f, 0.0f, 0.0f);
			// t.wt_burn_on = need; // (kept on you, it keeps you burning)
			t.set (&qfields::wt_burn_on, need);
			// else if(buzz > 0 && p.ishuman)
		}
		else if ((buzz > 0.0f) && E (p)->ishuman)
		{
			// float k = need > 0 ? t.wt_burn_on / need : 1;
			if (need > 0.0f)
			{
				ternary_77537 = E (t)->wt_burn_on / need;
			}
			else
			{
				ternary_77537 = 1.0f;
			}
			k = ternary_77537;
			// float amp = min(1, (0.2 + 0.6 * k) * buzz);
			amp = qbi::min_ (1.0f, (0.200000003f + (0.600000024f * k)) * buzz);
			// dprint(sprintf("burning: your torch's flame on you (%g): warning %.2f\n", parts, k));
			bi::dprint (bi::sprintf (qstr::burning_your_torch_s_flame_on_2, parts, k));
			// haptic(side, 0, 0.1, 90 + 160 * k, amp);
			bi::haptic (side, 0.0f, 0.100000001f, 90.0f + (160.0f * k), amp);
			// if(deep & 48)
			if ((float)((int)deep & (int)48.0f) != 0.0f)
			{
				// haptic(other, 0, 0.1, 90 + 160 * k, amp);
				bi::haptic (other, 0.0f, 0.100000001f, 90.0f + (160.0f * k), amp);
			}
			// if(onHand)
		}
	}
	if (onHand != 0.0f)
	{
		// float needD = max(0, cvar_hget(cvarh_vr_burn_drop_time));
		needD = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_burn_drop_time));
		// if(t.wt_drop_on >= needD)
		if (E (t)->wt_drop_on >= needD)
		{
			// vector hp = VRGetEntHandPos(p, hand);
			hp = (E (p)->handpos * float (hand != G->cVR_OffHand)) + (E (p)->offhandpos * float (hand == G->cVR_OffHand));
			// dprint(sprintf("burning: the torch held upside down burnt its hand (%g) for %.2f s: dropped\n", hand, t.wt_drop_on));
			bi::dprint (bi::sprintf (qstr::burning_the_torch_held_upside_down, hand, E (t)->wt_drop_on));
			// woundevent(p, hp - '0 0 6', '0 0 1', QVR_WOUND_BURN, 30, 1); // a burn on the hand, from below
			bi::woundevent (Ent (p), hp - glm::vec3 (0.0f, 0.0f, 6.0f), glm::vec3 (0.0f, 0.0f, 1.0f), G->AID_LAVA_NAILS_, 30.0f, 1.0f);
			// sound(p, CHAN_VOICE, random() < 0.5 ? "player/lburn1.wav" : "player/lburn2.wav", 0.7, ATTN_NORM);
			t2 = qbi::random () < 0.5f;
			if (QI (t2))
			{
				ternary_77543 = qstr::player_lburn1_wav.id ();
			}
			else
			{
				ternary_77543 = qstr::player_lburn2_wav.id ();
			}
			qc::sound (Ent (p), G->VR_ATT_DAGGER_, Str (ternary_77543), 0.699999988f, G->TRUE_);
			// if(p.ishuman)
			if (E (p)->ishuman != 0.0f)
			{
				// haptic(hand, 0, 0.25, 220, 1);
				bi::haptic (hand, 0.0f, 0.25f, 220.0f, 1.0f);
			}
			// t.wt_drop_on = 0;
			t.set (&qfields::wt_drop_on, 0.0f);
			// t.wt_burn_on = 0;
			t.set (&qfields::wt_burn_on, 0.0f);
			// VR_Carry_Release(hand, t);
			qc::VR_Carry_Release (hand, t);
			// else if(buzz > 0 && p.ishuman)
		}
		else if ((buzz > 0.0f) && E (p)->ishuman)
		{
			// float kd = needD > 0 ? t.wt_drop_on / needD : 1;
			if (needD > 0.0f)
			{
				ternary_77545 = E (t)->wt_drop_on / needD;
			}
			else
			{
				ternary_77545 = 1.0f;
			}
			kd = ternary_77545;
			// dprint(sprintf("burning: the torch held upside down on its hand: warning %.2f\n", kd));
			bi::dprint (bi::sprintf (qstr::burning_the_torch_held_upside_down_2, kd));
			// haptic(hand, 0, 0.1, 90 + 160 * kd, min(1, (0.2 + 0.6 * kd) * buzz));
			t2 = 90.0f + (160.0f * kd);
			bi::haptic (hand, 0.0f, 0.100000001f, t2, qbi::min_ (1.0f, (0.200000003f + (0.600000024f * kd)) * buzz));
		}
		// self = oldSelf;
	}
	// };
}

// vr_burning.qc:1296
float VR_Burn_MapBody (Ent p, glm::vec3 a, glm::vec3 b, float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_MapBody);
	glm::vec3 fire, at;
	bool t6;
	// vector fire = (a + b) * 0.5;
	fire = (a + b) * 0.5f;
	// at_x = max(p.absmin_x, min(fire_x, p.absmax_x));
	at.x = qbi::max_ (E (p)->absmin.x, qbi::min_ (fire.x, E (p)->absmax.x));
	// at_y = max(p.absmin_y, min(fire_y, p.absmax_y));
	at.y = qbi::max_ (E (p)->absmin.y, qbi::min_ (fire.y, E (p)->absmax.y));
	// at_z = max(p.absmin_z, min(fire_z, p.absmax_z));
	at.z = qbi::max_ (E (p)->absmin.z, qbi::min_ (fire.z, E (p)->absmax.z));
	// fire_z = max(a_z, min(at_z, b_z));
	fire.z = qbi::max_ (a.z, qbi::min_ (at.z, b.z));
	// if(vlen(fire - at) > r)
	t6 = qbi::vlen (fire - at) > r;
	if (t6)
	{
		// return 0;
		return 0.0f;
	}
	// trace_endpos = at;
	G->trace_endpos = at;
	// trace_plane_normal = normalize(fire - (p.absmin + p.absmax) * 0.5);
	G->trace_plane_normal = qbi::normalize (fire - ((E (p)->absmin + E (p)->absmax) * 0.5f));
	// return 16 + 16 * 256;
	return 4112.0f;
}

// vr_burning.qc:1313
void VR_Burn_MapContact (Ent p, Ent source, glm::vec3 o, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_MapContact);
	float r, ternary_77515, got, ternary_77517, deep, t0;
	glm::vec3 a, b, ternary;
	// if(vlen(o - p.origin) > 160)
	t0 = qbi::vlen (o - E (p)->origin) > 160.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// vector a = o + '0 0 1';
	a = o + glm::vec3 (0.0f, 0.0f, 1.0f);
	// vector b = o + '0 0 16';
	b = o + glm::vec3 (0.0f, 0.0f, 16.0f);
	// float r = 2.2; // wall torch: same hot lower flame as its upright portable version
	r = 2.20000005f;
	// if(kind != 2)
	if (kind != 2.0f)
	{
		// a = o;
		a = o;
		// b = o + (kind == 1 ? '0 0 32' : '0 0 12');
		if (kind == 1.0f)
		{
			ternary = glm::vec3 (0.0f, 0.0f, 32.0f);
		}
		else
		{
			ternary = glm::vec3 (0.0f, 0.0f, 12.0f);
		}
		b = o + ternary;
		// r = kind == 1 ? 6.5 : 3;
		if (kind == 1.0f)
		{
			ternary_77515 = 6.5f;
		}
		else
		{
			ternary_77515 = 3.0f;
		}
		r = ternary_77515;
	}
	// float got = cvar_hget(cvarh_vr_burn_touch) ? mapflametouch(p, a, b, r, 48) : 0;
	t0 = qbi::cvar_hget (G->cvarh_vr_burn_touch) != 0.0f;
	if (QI (t0))
	{
		t0 = bi::mapflametouch (p, a, b, r, 48.0f);
		ternary_77517 = t0;
	}
	else
	{
		ternary_77517 = 0.0f;
	}
	got = ternary_77517;
	// if(!got && cvar_hget(cvarh_vr_burn_touch))
	if (!got && qbi::cvar_hget (G->cvarh_vr_burn_touch))
	{
		// got = VR_Burn_MapBody(p, a, b, r);
		got = qc::VR_Burn_MapBody (p, a, b, r);
	}
	// if(!got && cvar_hget(cvarh_vr_burn_self))
	if (!got && qbi::cvar_hget (G->cvarh_vr_burn_self))
	{
		// got = mapflametouch(p, a, b, r, 15);
		got = bi::mapflametouch (p, a, b, r, 15.0f);
	}
	got = guardHands (p, got, 1, 2); // (blades: a hand whose blade is in the flame, the hand itself not, is spared)
	// float deep = floor(got / 256);
	deep = qbi::floor (got / 256.0f);
	// if(!got)
	if (!QI (got))
	{
		// return;
		return;
	}
	// if(!vr_map_got || (deep & 48))
	if ((!G->vr_map_got) || (float)((int)deep & (int)48.0f))
	{
		// vr_map_got = got;
		G->vr_map_got = got;
		// vr_map_at = trace_endpos;
		G->vr_map_at = G->trace_endpos;
		// vr_map_out = trace_plane_normal;
		G->vr_map_out = G->trace_plane_normal;
		// vr_map_source = source;
		G->vr_map_source = source;
	}
	// };
}

// vr_burning.qc:1352
void VR_Burn_MapFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_MapFrame);
	float t2 = F (83929); // (read before written on a path: the VM's slot)
	float anyFire, dt, ternary, i, kind, ternary_77509, ternary_77510, deep, side, ternary_77513, need, ternary_77515,
	    ternary_77517, k, ternary_77522, buzz, t0, t1;
	int p, t;
	glm::vec3 o, ternary_77518;
	// float anyFire = -1; // (any fire in the map: looked up once per frame, for the first player that needs it)
	anyFire = -1.0f;
	// for(p = VR_Player(); p; p = VR_NextPlayer(p))
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// if(p.ishuman && p.health > 0 && p.burn_fire != world)
		t0 = E (p)->ishuman;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (p)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (p)->burn_fire != G->world;
		}
		if (t0 && t1)
		{
			// mapflametouch(p, '0 0 0', '0 0 0', -1, 63); // (burning: its flames are fitted to the body's shapes, VR_Burn_OnYourBody)
			bi::mapflametouch (Ent (p), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), -1.0f, 63.0f);
			// else if(p.ishuman && p.health > 0 && (cvar_hget(cvarh_vr_burn_self) || cvar_hget(cvarh_vr_burn_touch)))
		}
		else
		{
			t0 = E (p)->ishuman;
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (p)->health > 0.0f;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = qbi::cvar_hget (G->cvarh_vr_burn_self);
				t2 = t1 != 0.0f;
				if (!QI (t2))
				{
					F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_burn_touch);
				}
				t1 = t1 || F (OFS_RETURN);
			}
			if (t0 && t1)
			{
				// if(anyFire < 0)
				if (anyFire < 0.0f)
				{
					// anyFire = (vr_fire_spots > 0 || find(world, classname, "light_torch_small_walltorch") != world ||
					t0 = G->vr_fire_spots > 0.0f;
					if (!QI (t0))
					{
						t1 = bi::find (G->world, fld::classname, qstr::light_torch_small_walltorch).ofs () !=
						     G->world.ofs ();
					}
					t0 = t0 || t1;
					if (!QI (t0))
					{
						// findflags(world, vr_flameprop, 3) != world);
						bi::findflags (G->world, fld::vr_flameprop, 3.0f);
						t1 = I (OFS_RETURN) != G->world.ofs ();
					}
					anyFire = t0 || t1;
				}
				// if(anyFire)
				if (anyFire != 0.0f)
				{
					// mapflametouch(p, '0 0 0', '0 0 0', -1, 63); // keep the body's shapes through the 0.1 s polling gap
					bi::mapflametouch (Ent (p), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), -1.0f, 63.0f);
				}
				// if(!p.ishuman || time < p.burn_map_next)
			}
		}
		t0 = !E (p)->ishuman;
		if (!QI (t0))
		{
			t1 = G->time < E (p)->burn_map_next;
		}
		if (t0 || t1)
		{
			// continue;
			// float dt = p.burn_map_last > 0 ? min(0.5, max(0, time - p.burn_map_last)) : 0;
		}
		else
		{
			if (E (p)->burn_map_last > 0.0f)
			{
				F (OFS_RETURN) = qbi::max_ (0.0f, G->time - E (p)->burn_map_last);
				t0 = qbi::min_ (0.5f, F (OFS_RETURN));
				ternary = t0;
			}
			else
			{
				ternary = 0.0f;
			}
			dt = ternary;
			// p.burn_map_last = time;
			Ent (p).set (&qfields::burn_map_last, G->time);
			// p.burn_map_next = time + 0.1;
			t1 = QF (QCPP_ADDRESS (p, fld::burn_map_next, 265570));
			QCPP_STOREP (QI (t1), QI (G->time + 0.100000001f));
			// if(p.health <= 0 || (!cvar_hget(cvarh_vr_burn_self) && !cvar_hget(cvarh_vr_burn_touch)))
			t0 = E (p)->health <= 0.0f;
			if (!QI (t0))
			{
				t1 = !qbi::cvar_hget (G->cvarh_vr_burn_self);
				if (QI (t1))
				{
					t2 = !qbi::cvar_hget (G->cvarh_vr_burn_touch);
				}
				t1 = t1 && t2;
			}
			if (t0 || t1)
			{
				// p.burn_map_on = 0;
				Ent (p).set (&qfields::burn_map_on, 0.0f);
				// continue;
				// vr_map_got = 0;
			}
			else
			{
				G->vr_map_got = 0.0f;
				// for(i = 0; i < vr_fire_spots; i++)
				i = 0.0f;
				for (;;)
				{
					frame.loop ();
					if (!(i < G->vr_fire_spots))
						break;
					// vector o = vr_fire_spot[i];
					o = (qc::ArrayGet_vr_fire_spot ((i * 3.0f) / 3.0f), QV (OFS_RETURN));
					// float kind = vr_fire_spot_large[i]; // cache both: the scalar array getter clobbers vector call arguments
					kind = (qc::ArrayGet_vr_fire_spot_large (i), F (OFS_RETURN));
					// if(kind != 3) // (a candle: nails only) (-1: out, its support carved away: VR_Fire_SupportGone)
					if (kind != 3.0f && kind >= 0.0f)
					{
						// VR_Burn_MapContact(p, world, o, kind);
						qc::VR_Burn_MapContact (Ent (p), G->world, o, kind);
					}
					// }
					i = i + 1.0f;
				}
				// for(t = find(world, classname, "light_torch_small_walltorch"); t;
				t = bi::find (G->world, fld::classname, qstr::light_torch_small_walltorch).ofs ();
				for (;;)
				{
					frame.loop ();
					if (!t)
						break;
					// if(t.wt_state == 0 && t.wt_fire > 0 && t.modelindex)
					t0 = E (t)->wt_state == 0.0f && E (t)->wt_fire > 0.0f;
					t1 = E (t)->modelindex;
					if (t0 && t1)
					{
						// VR_Burn_MapContact(p, t, t.origin, 2);
						qc::VR_Burn_MapContact (Ent (p), Ent (t), E (t)->origin, 2.0f);
					}
					// }
					t = bi::find (Ent (t), fld::classname, qstr::light_torch_small_walltorch).ofs ();
				}
				// for(t = findflags(world, vr_flameprop, 3); t; t = findflags(t, vr_flameprop, 3))
				t = bi::findflags (G->world, fld::vr_flameprop, 3.0f).ofs ();
				for (;;)
				{
					frame.loop ();
					if (!t)
						break;
					// if(t.carry_player == world && VR_Throw_Thrower(t) == world)
					t0 = E (t)->carry_player == G->world;
					if (QI (t0))
					{
						I (OFS_RETURN) = qc::VR_Throw_Thrower (Ent (t)).ofs ();
						t1 = I (OFS_RETURN) == G->world.ofs ();
					}
					if (t0 && t1)
					{
						// VR_Burn_MapContact(p, t, t.origin, t.vr_flameprop == 2 ? 1 : 0);
						if (E (t)->vr_flameprop == 2.0f)
						{
							ternary_77509 = 1.0f;
						}
						else
						{
							ternary_77509 = 0.0f;
						}
						qc::VR_Burn_MapContact (Ent (p), Ent (t), E (t)->origin, ternary_77509);
					}
					// }
					t = bi::findflags (Ent (t), fld::vr_flameprop, 3.0f).ofs ();
				}
				// p.burn_map_on = vr_map_got ? p.burn_map_on + dt : max(0, p.burn_map_on - 2 * dt);
				if (G->vr_map_got != 0.0f)
				{
					ternary_77510 = E (p)->burn_map_on + dt;
				}
				else
				{
					ternary_77510 = qbi::max_ (0.0f, E (p)->burn_map_on - (2.0f * dt));
				}
				Ent (p).set (&qfields::burn_map_on, ternary_77510);
				// if(!vr_map_got)
				if (!QI (G->vr_map_got))
				{
					// continue;
					// float deep = floor(vr_map_got / 256);
				}
				else
				{
					deep = qbi::floor (G->vr_map_got / 256.0f);
					// float side = (deep & 5) ? cVR_OffHand : cVR_MainHand;
					if ((float)((int)deep & (int)5.0f) != 0.0f)
					{
						ternary_77513 = G->cVR_OffHand;
					}
					else
					{
						ternary_77513 = G->TRUE_;
					}
					side = ternary_77513;
					// float need = (deep & 48) ? 0 : max(0, cvar_hget(cvarh_vr_burn_self_time));
					if ((float)((int)deep & (int)48.0f) != 0.0f)
					{
						ternary_77515 = 0.0f;
					}
					else
					{
						ternary_77515 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_burn_self_time));
					}
					need = ternary_77515;
					// entity oldSelf = self;
					// self = p;
					const SelfScope selfScope {Ent (p)};
					// if(p.burn_map_on >= need)
					if (E (p)->burn_map_on >= need)
					{
						// vr_burn_part = (deep & 15) ? side + 1 : 0;
						if ((float)((int)deep & (int)15.0f) != 0.0f)
						{
							ternary_77517 = side + 1.0f;
						}
						else
						{
							ternary_77517 = 0.0f;
						}
						G->vr_burn_part = ternary_77517;
						// vr_burn_out = vr_map_out == '0 0 0' ? '0 0 1' : vr_map_out;
						if (qveq (G->vr_map_out, glm::vec3 (0.0f, 0.0f, 0.0f)))
						{
							ternary_77518 = glm::vec3 (0.0f, 0.0f, 1.0f);
						}
						else
						{
							ternary_77518 = G->vr_map_out;
						}
						G->vr_burn_out = ternary_77518;
						// if(p.burn_fire == world)
						if (E (p)->burn_fire == G->world)
						{
							// deep, vr_map_at, p.burn_map_on));
							bi::dprint (
							    bi::sprintf (qstr::burning_map_flame_on_you_deepest, deep, G->vr_map_at, E (p)->burn_map_on));
						}
						// VR_Burn_Ignite(p, vr_map_source, vr_map_at, vr_burn_out * -1, VR_BURN_TOUCH);
						qc::VR_Burn_Ignite (Ent (p), G->vr_map_source, G->vr_map_at, G->vr_burn_out * -1.0f, G->TRUE_);
						// vr_burn_part = 0;
						G->vr_burn_part = 0.0f;
						// vr_burn_out = '0 0 0';
						G->vr_burn_out = glm::vec3 (0.0f, 0.0f, 0.0f);
						// p.burn_map_on = need;
						Ent (p).set (&qfields::burn_map_on, need);
						// else if(cvar_hget(cvarh_vr_burn_self_haptic) > 0)
					}
					else
					{
						t0 = qbi::cvar_hget (G->cvarh_vr_burn_self_haptic) > 0.0f;
						if (QI (t0))
						{
							// float k = need > 0 ? p.burn_map_on / need : 1;
							if (need > 0.0f)
							{
								ternary_77522 = E (p)->burn_map_on / need;
							}
							else
							{
								ternary_77522 = 1.0f;
							}
							k = ternary_77522;
							// float buzz = max(0, cvar_hget(cvarh_vr_burn_self_haptic));
							buzz = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_burn_self_haptic));
							// dprint(sprintf("burning: map flame on you (deepest %g): warning %.2f\n", deep, k));
							bi::dprint (bi::sprintf (qstr::burning_map_flame_on_you_deepest_2, deep, k));
							// haptic(side, 0, 0.1, 90 + 160 * k, min(1, (0.2 + 0.6 * k) * buzz));
							t0 = 90.0f + (160.0f * k);
							F (OFS_RETURN) = qbi::min_ (1.0f, (0.200000003f + (0.600000024f * k)) * buzz);
							bi::haptic (side, 0.0f, 0.100000001f, t0, F (OFS_RETURN));
						}
						// self = oldSelf;
					}
					// }
				}
			}
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// };
}

// vr_burning.qc:1456
void VR_Burn_NailToLava (Ent n, glm::vec3 xFlame, Ent xTorch)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_NailToLava);
	float t0;
	int ternary, ternary_77506, ternary_77507;
	// if(!vr_have_lava) { return; }
	if (!QI (G->vr_have_lava))
	{
		return;
	}
	// sound(xTorch, CHAN_AUTO, random() < 0.5 ? "vr/nail_sizzle1.wav" : "vr/nail_sizzle2.wav", ..., ATTN_IDLE);
	// (each player's own volume, applied by his client: vr/vr_ownvolume_wire.hpp)
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		ternary = qstr::vr_nail_sizzle1_wav.id ();
	}
	else
	{
		ternary = qstr::vr_nail_sizzle2_wav.id ();
	}
	qc::sound (xTorch, G->cVR_OffHand, Str (ternary), qvr::ownvolume::nailSent, G->VR_ATT_DAGGER_ + qvr::ownvolume::mark);
	// n.classname = "lava_spike";
	n.set (&qfields::classname, qstr::lava_spike);
	// if(n.touch != VR_NailPistol_SpikeTouch) // (the nail pistol's: its own touch, a lava nail by its class: nplava)
	if (E (n)->touch != G->VR_NailPistol_SpikeTouch)
	{
		// n.touch = n.touch == superspike_touch ? superlavaspike_touch : lavaspike_touch;
		if (E (n)->touch == G->superspike_touch)
		{
			ternary_77506 = G->superlavaspike_touch.num ();
		}
		else
		{
			ternary_77506 = G->lavaspike_touch.num ();
		}
		n.set (&qfields::touch, game::Fn (ternary_77506));
	}
	// setmodel(n, "progs/lspike.mdl");
	bi::setmodel (n, qstr::progs_lspike_mdl);
	// setsize(n, VEC_ORIGIN, VEC_ORIGIN);
	bi::setsize (n, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// n.effects = n.effects | EF_VERYDIMLIGHT | EF_LAVATRAIL;
	n.set (&qfields::effects,
	       (float)((int)(float)((int)E (n)->effects | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) |
	               (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// particle2(xFlame, n.velocity * 0.02, QVR_PARTICLE_PRESET_LAVASPIKE, 6);
	bi::particle2 (xFlame, E (n)->velocity * 0.0199999996f, G->MOVETYPE_BOUNCE_, 6.0f);
	// n.touch == superlavaspike_touch ? "super" : "normal"));
	if (E (n)->touch == G->superlavaspike_touch)
	{
		ternary_77507 = qstr::super.id ();
	}
	else
	{
		ternary_77507 = qstr::normal.id ();
	}
	bi::dprint (bi::sprintf (qstr::burning_a_nail_through_a_flame, xFlame, ternary_77507));
	// };
}

// vr_burning.qc:1479
Ent VR_Burn_LitTorches ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_LitTorches);
	float t0, t1;
	int torches, t;
	// entity torches = world;
	torches = G->world.ofs ();
	// entity t = find(world, classname, "light_torch_small_walltorch");
	t = bi::find (G->world, fld::classname, qstr::light_torch_small_walltorch).ofs ();
	// while(t)
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(t.modelindex && (t.wt_state == 0 || t.wt_fire > 0))
		t0 = E (t)->modelindex;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (t)->wt_state == 0.0f || E (t)->wt_fire > 0.0f;
		}
		if (t0 && t1)
		{
			// t.burn_tnext = torches;
			Ent (t).set (&qfields::burn_tnext, Ent (torches));
			// torches = t;
			torches = t;
		}
		// t = find(t, classname, "light_torch_small_walltorch");
		t = bi::find (Ent (t), fld::classname, qstr::light_torch_small_walltorch).ofs ();
	}
	// }
	// return torches;
	return Ent (torches);
}

// vr_burning.qc:1499
Ent VR_Burn_OtherFires ()
{
	return dynamite::otherFires (false);
}

Ent dynamite::otherFires (bool includeBurning)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_OtherFires);
	int t1 = I (83922); // (read before written on a path: the VM's slot)
	int fires, t, t0;
	// entity fires = world;
	fires = G->world.ofs ();
	// for(t = findflags(world, vr_flameprop, 3); t; t = findflags(t, vr_flameprop, 3))
	t = bi::findflags (G->world, fld::vr_flameprop, 3.0f).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// t.burn_fnext = fires;
		Ent (t).set (&qfields::burn_fnext, Ent (fires));
		// fires = t;
		fires = t;
		// }
		t = bi::findflags (Ent (t), fld::vr_flameprop, 3.0f).ofs ();
	}
	// for(t = find(world, classname, "fireball"); t; t = find(t, classname, "fireball"))
	t = bi::find (G->world, fld::classname, qstr::fireball).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(t.model != "") // (misc_fireball's spawner, in the lava, has no model)
		if (QI (QCPP_SNE (E (t)->model, qstr::empty)))
		{
			// t.burn_fnext = fires;
			Ent (t).set (&qfields::burn_fnext, Ent (fires));
			// fires = t;
			fires = t;
		}
		// }
		t = bi::find (Ent (t), fld::classname, qstr::fireball).ofs ();
	}
	// if(cvar_hget(cvarh_vr_burn_nail_burning))
	t0 = QI (includeBurning || qbi::cvar_hget (G->cvarh_vr_burn_nail_burning) != 0.0f);
	if (t0)
	{
		// for(t = find(world, classname, "vr_burn"); t; t = find(t, classname, "vr_burn"))
		t = bi::find (G->world, fld::classname, qstr::vr_burn).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!t)
				break;
			// if(t.enemy != world && t.enemy.burn_fire == t && t.enemy.modelindex)
			t0 = QI (E (t)->enemy != G->world);
			if (t0)
			{
				t1 = QI (E (E (t)->enemy)->burn_fire.ofs () == t);
			}
			t0 = QI (QF (t0) && QF (t1));
			if (t0)
			{
				t1 = QI (E (E (t)->enemy)->modelindex);
			}
			if (QF (t0) && QF (t1))
			{
				// t.burn_fnext = fires;
				Ent (t).set (&qfields::burn_fnext, Ent (fires));
				// fires = t;
				fires = t;
			}
			// }
			t = bi::find (Ent (t), fld::classname, qstr::vr_burn).ofs ();
		}
	}
	// return fires;
	return Ent (fires);
}

// vr_burning.qc:1540
void VR_Burn_FireVolume (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_FireVolume);
	// if(xKind == 1)      { vr_fv_lo = '0 0 -6'; vr_fv_hi = '0 0 32'; vr_fv_r = 12; } // a large flame, a brazier's
	if (xKind == 1.0f)
	{
		G->vr_fv_lo = glm::vec3 (0.0f, 0.0f, -6.0f);
		G->vr_fv_hi = glm::vec3 (0.0f, 0.0f, 32.0f);
		G->vr_fv_r = 12.0f;
		// };
		return;
	}
	// else if(xKind == 2) { vr_fv_lo = '0 0 1';  vr_fv_hi = '0 0 16'; vr_fv_r = 6; }  // a wall torch's
	if (xKind == 2.0f)
	{
		G->vr_fv_lo = glm::vec3 (0.0f, 0.0f, 1.0f);
		G->vr_fv_hi = glm::vec3 (0.0f, 0.0f, 16.0f);
		G->vr_fv_r = 6.0f;
		// };
		return;
	}
	// else if(xKind == 3) { vr_fv_lo = '0 0 6';  vr_fv_hi = '0 0 13'; vr_fv_r = 4; }  // a candle's
	if (xKind == 3.0f)
	{
		G->vr_fv_lo = glm::vec3 (0.0f, 0.0f, 6.0f);
		G->vr_fv_hi = glm::vec3 (0.0f, 0.0f, 13.0f);
		G->vr_fv_r = 4.0f;
		// };
		return;
	}
	// else                { vr_fv_lo = '0 0 -6'; vr_fv_hi = '0 0 12'; vr_fv_r = 8; }  // a small flame
	G->vr_fv_lo = glm::vec3 (0.0f, 0.0f, -6.0f);
	G->vr_fv_hi = glm::vec3 (0.0f, 0.0f, 12.0f);
	G->vr_fv_r = 8.0f;
	// };
}

// vr_burning.qc:1549
float VR_Burn_NailInFire (float xKind, glm::vec3 o, glm::vec3 a, glm::vec3 b, glm::vec3 mid, float half)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_NailInFire);
	float cull;
	glm::vec3 d;
	// vector d = o + '0 0 13' - mid;
	d = (o + glm::vec3 (0.0f, 0.0f, 13.0f)) - mid;
	// float cull = half + VR_BURN_FV_CULL;
	cull = half + G->IID_PLASMA_GUN_;
	// if(d * d > cull * cull)
	if (qdot (d, d) > (cull * cull))
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_Burn_FireVolume(xKind);
	qc::VR_Burn_FireVolume (xKind);
	// return VR_SegmentDistanceEps(a, b, o + vr_fv_lo, o + vr_fv_hi, 0.0001, 0) <= vr_fv_r;
	F (OFS_RETURN) = qc::VR_SegmentDistanceEps (a, b, o + G->vr_fv_lo, o + G->vr_fv_hi, 9.99999975e-05f, 0.0f);
	return F (OFS_RETURN) <= G->vr_fv_r;
}

// vr_burning.qc:1564
// Same volume query for a moving nail and a prop's exposed fuse.
static bool fireAlong (Ent n, Ent xTorches, Ent xFires, glm::vec3 a, glm::vec3 b, bool probe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_NailCheck);
	float reach, half, i, kind, pk, ternary, ternary_77524, r, up, cull, t0;
	int t, v;
	glm::vec3 fl, mid, o, c, dc, lo, hi;
	// float reach = max(0, cvar_hget(cvarh_vr_burn_nail_reach));
	reach = probe ? 5.f : qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_burn_nail_reach));
	// entity t = xTorches;
	t = xTorches.ofs ();
	// while(t)
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// vector fl = VR_WallTorch_Head(t) + '0 0 8';
		fl = qc::VR_WallTorch_Head (Ent (t)) + glm::vec3 (0.0f, 0.0f, 8.0f);
		// if(VR_PointSegmentDistance(fl, a, b) <= reach)
		t0 = qc::VR_PointSegmentDistance (fl, a, b) <= reach;
		if (QI (t0))
		{
			// VR_Burn_NailToLava(n, fl, t);
			if (!probe)
				qc::VR_Burn_NailToLava (n, fl, Ent (t));
			return true;
		}
		// t = t.burn_tnext;
		t = E (t)->burn_tnext.ofs ();
	}
	// }
	// vector mid = (a + b) * 0.5;
	mid = (a + b) * 0.5f;
	// float half = vlen(b - a) * 0.5;
	half = qbi::vlen (b - a) * 0.5f;
	// for(i = 0; i < vr_fire_spots; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->vr_fire_spots))
			break;
		// vector o = vr_fire_spot[i];
		o = (qc::ArrayGet_vr_fire_spot ((i * 3.0f) / 3.0f), QV (OFS_RETURN));
		// float kind = vr_fire_spot_large[i]; // (one array read a statement: the getters clobber vector arguments)
		kind = (qc::ArrayGet_vr_fire_spot_large (i), F (OFS_RETURN));
		// if(VR_Burn_NailInFire(kind, o, a, b, mid, half))
		t0 = kind >= 0.0f && qc::VR_Burn_NailInFire (kind, o, a, b, mid, half) != 0.0f; // (-1: out: VR_Fire_SupportGone)
		if (QI (t0))
		{
			// VR_Burn_NailToLava(n, o + (vr_fv_lo + vr_fv_hi) * 0.5, n); // (the fizz on the nail: a static flame has no entity)
			if (!probe)
				qc::VR_Burn_NailToLava (n, o + ((G->vr_fv_lo + G->vr_fv_hi) * 0.5f), n);
			return true;
		}
		// }
		i = i + 1.0f;
	}
	// for(t = xFires; t; t = t.burn_fnext)
	t = xFires.ofs ();
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(t.vr_flameprop)
		if (E (t)->vr_flameprop != 0.0f)
		{
			// float pk = t.vr_flameprop == 3 ? 3 : (t.vr_flameprop == 2 ? 1 : 0);
			if (E (t)->vr_flameprop == 3.0f)
			{
				ternary = 3.0f;
			}
			else
			{
				if (E (t)->vr_flameprop == 2.0f)
				{
					ternary_77524 = 1.0f;
				}
				else
				{
					ternary_77524 = 0.0f;
				}
				ternary = ternary_77524;
			}
			pk = ternary;
			// if(VR_Burn_NailInFire(pk, t.origin, a, b, mid, half))
			t0 = qc::VR_Burn_NailInFire (pk, E (t)->origin, a, b, mid, half) != 0.0f;
			if (!QI (t0))
				goto s266160;
			// VR_Burn_NailToLava(n, t.origin + (vr_fv_lo + vr_fv_hi) * 0.5, t);
			if (!probe)
				qc::VR_Burn_NailToLava (n, E (t)->origin + ((G->vr_fv_lo + G->vr_fv_hi) * 0.5f), Ent (t));
			return true;
		}
		// if(t.classname == "fireball")
		if (QCPP_SEQ (E (t)->classname, qstr::fireball))
		{
			// if(VR_PointSegmentDistance(t.origin, a, b) <= 10)
			t0 = qc::VR_PointSegmentDistance (E (t)->origin, a, b) <= 10.0f;
			if (!QI (t0))
				goto s266160;
			// VR_Burn_NailToLava(n, t.origin, t);
			if (!probe)
				qc::VR_Burn_NailToLava (n, E (t)->origin, Ent (t));
			return true;
		}
		// entity v = t.enemy; // a fire burning v (VR_Burn_OtherFires)
		v = E (t)->enemy.ofs ();
		// if(v == n.owner)
		if (!probe && v == E (n)->owner.ofs ())
		{
			// continue;
			// vector c = (v.absmin + v.absmax) * 0.5;
		}
		else
		{
			c = (E (v)->absmin + E (v)->absmax) * 0.5f;
			// float r = min(v.absmax_x - v.absmin_x, v.absmax_y - v.absmin_y) * 0.5 + 2;
			t0 = E (v)->absmax.x - E (v)->absmin.x;
			t0 = qbi::min_ (t0, E (v)->absmax.y - E (v)->absmin.y) * 0.5f;
			r = t0 + 2.0f;
			// float up = (v.absmax_z - v.absmin_z) * 0.5;
			up = (E (v)->absmax.z - E (v)->absmin.z) * 0.5f;
			// vector dc = c - mid;
			dc = c - mid;
			// float cull = half + up + r;
			cull = (half + up) + r;
			// if(dc * dc > cull * cull)
			if (qdot (dc, dc) > (cull * cull))
			{
				// continue;
				// vector lo = c;
			}
			else
			{
				lo = c;
				// vector hi = c;
				hi = c;
				// lo_z = v.absmin_z + min(r, up);
				t0 = E (v)->absmin.z;
				lo.z = t0 + qbi::min_ (r, up);
				// hi_z = v.absmax_z - min(r, up);
				t0 = E (v)->absmax.z;
				hi.z = t0 - qbi::min_ (r, up);
				// if(VR_SegmentDistanceEps(a, b, lo, hi, 0.0001, 0) <= r)
				t0 = qc::VR_SegmentDistanceEps (a, b, lo, hi, 9.99999975e-05f, 0.0f) <= r;
				if (QI (t0))
				{
					// VR_Burn_NailToLava(n, c, v);
					if (!probe)
						qc::VR_Burn_NailToLava (n, c, Ent (v));
					return true;
				}
				// }
			}
		}
	s266160:
		t = E (t)->burn_fnext.ofs ();
	}
	// };
	return false;
}

bool dynamite::touchesFire (Ent e, Ent torches, Ent fires, glm::vec3 a, glm::vec3 b)
{
	return fireAlong (e, torches, fires, a, b, true);
}

void VR_Burn_NailCheck (Ent n, Ent xTorches, Ent xFires, glm::vec3 a, glm::vec3 b)
{
	fireAlong (n, xTorches, xFires, a, b, false);
}

void VR_Burn_NailLaunched (Ent n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_NailLaunched);
	float t0;
	// if(!vr_have_lava || !cvar_hget(cvarh_vr_burn_nail_convert))
	if (!G->vr_have_lava || !qbi::cvar_hget (G->cvarh_vr_burn_nail_convert))
	{
		// return;
		return;
	}
	// VR_Burn_NailCheck(n, VR_Burn_LitTorches(), VR_Burn_OtherFires(), n.origin, n.origin + n.velocity * frametime * 2);
	t0 = qc::VR_Burn_LitTorches ().bits ();
	I (OFS_RETURN) = qc::VR_Burn_OtherFires ().ofs ();
	qc::VR_Burn_NailCheck (n,
	                       Ent (QI (t0)),
	                       Ent (QI (F (OFS_RETURN))),
	                       E (n)->origin,
	                       E (n)->origin + ((E (n)->velocity * G->frametime) * 2.0f));
	// };
}

// vr_burning.qc:1657
glm::vec3 VR_Burn_WaterSurface (glm::vec3 a, glm::vec3 b)
{
	const FnFrame frame (fnum::VR_Burn_WaterSurface);
	float k;
	glm::vec3 m;
	bool t0;
	// for(float k = 0; k < 6; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 6.0f))
			break;
		// vector m = (a + b) * 0.5;
		m = (a + b) * 0.5f;
		// if(VR_Liquid_WetAt(m)) { b = m; }
		t0 = qc::VR_Liquid_WetAt (m) != 0.0f;
		if (t0)
		{
			b = m;
			// else { a = m; }
		}
		else
		{
			a = m;
			// }
		}
		k = k + 1.0f;
	}
	// return a;
	return a;
}

// vr_burning.qc:1670
void VR_Burn_Doused (glm::vec3 at, float n, Ent xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Doused);
	float t0;
	int ternary;
	// particle2(at, '0 0 0', QVR_PARTICLE_PRESET_STEAM, n);
	bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 0.0f), G->IID_NAILS_, n);
	// if(time >= vr_burn_hiss_next)
	if (G->time >= G->vr_burn_hiss_next)
	{
		// vr_burn_hiss_next = time + 0.12;
		G->vr_burn_hiss_next = G->time + 0.119999997f;
		// sound(xFrom, CHAN_AUTO, random() < 0.5 ? "vr/nail_sizzle1.wav" : "vr/nail_sizzle2.wav", ... * 0.7, ATTN_STATIC);
		// (each player's own volume, applied by his client: vr/vr_ownvolume_wire.hpp)
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			ternary = qstr::vr_nail_sizzle1_wav.id ();
		}
		else
		{
			ternary = qstr::vr_nail_sizzle2_wav.id ();
		}
		qc::sound (xFrom,
		           G->cVR_OffHand,
		           Str (ternary),
		           qvr::ownvolume::nailSent * 0.699999988f,
		           G->QVR_HS_LEFT_SHOULDER_HOLSTER_ + qvr::ownvolume::mark);
	}
	// };
}

// vr_burning.qc:1684
void VR_Burn_LavaNailsWater ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_LavaNailsWater);
	float t1 = F (83922); // (read before written on a path: the VM's slot)
	float now, super, t0;
	int n, next, ternary_77512, ternary_77513, ternary_77514;
	glm::vec3 b, at, ternary;
	// entity n = find(world, classname, "lava_spike");
	n = bi::find (G->world, fld::classname, qstr::lava_spike).ofs ();
	// if(n == world || cvar_hget(cvarh_vr_burn_water_douse) <= 0)
	t0 = n == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_burn_water_douse) <= 0.0f;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// while(n)
	for (;;)
	{
		frame.loop ();
		if (!n)
			break;
		// entity next = find(n, classname, "lava_spike");
		next = bi::find (Ent (n), fld::classname, qstr::lava_spike).ofs ();
		// vector b = n.origin + n.velocity * frametime;
		b = E (n)->origin + (E (n)->velocity * G->frametime);
		// float now = VR_Liquid_WetAt(n.origin);
		now = qc::VR_Liquid_WetAt (E (n)->origin);
		// if(now || VR_Liquid_WetAt(b))
		if (!(now != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_Liquid_WetAt (b);
		}
		if (now || F (OFS_RETURN))
		{
			// vector at = now ? n.origin : VR_Burn_WaterSurface(n.origin, b);
			if (now != 0.0f)
			{
				ternary = E (n)->origin;
			}
			else
			{
				ternary = qc::VR_Burn_WaterSurface (E (n)->origin, b);
			}
			at = ternary;
			// float super = n.touch == superlavaspike_touch;
			super = E (n)->touch == G->superlavaspike_touch;
			// n.classname = "spike";
			Ent (n).set (&qfields::classname, qstr::spike);
			// if(n.touch != VR_NailPistol_SpikeTouch) // (the nail pistol's lava nail: its plain nail by its class, nplava)
			if (E (n)->touch != G->VR_NailPistol_SpikeTouch)
			{
				// n.touch = super ? superspike_touch : spike_touch;
				if (super != 0.0f)
				{
					ternary_77512 = G->superspike_touch.num ();
				}
				else
				{
					ternary_77512 = G->spike_touch.num ();
				}
				Ent (n).set (&qfields::touch, game::Fn (ternary_77512));
			}
			// setmodel(n, super ? "progs/s_spike.mdl" : "progs/spike.mdl");
			if (super != 0.0f)
			{
				ternary_77513 = qstr::progs_s_spike_mdl.id ();
			}
			else
			{
				ternary_77513 = qstr::progs_spike_mdl.id ();
			}
			bi::setmodel (Ent (n), Str (ternary_77513));
			// setsize(n, VEC_ORIGIN, VEC_ORIGIN);
			bi::setsize (Ent (n), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
			// n.effects = n.effects - (n.effects & (EF_VERYDIMLIGHT | EF_LAVATRAIL));
			t0 = E (n)->effects - (float)((int)E (n)->effects & (int)80.0f);
			Ent (n).set (&qfields::effects, t0);
			// VR_Burn_Doused(at, 4, n);
			qc::VR_Burn_Doused (at, 4.0f, Ent (n));
			// dprint(sprintf("burning: a lava nail into water at %v: put out (%s)\n", at, super ? "super" : "normal"));
			if (super != 0.0f)
			{
				ternary_77514 = qstr::super.id ();
			}
			else
			{
				ternary_77514 = qstr::normal.id ();
			}
			bi::dprint (bi::sprintf (qstr::burning_a_lava_nail_into_water, at, ternary_77514));
		}
		// n = next;
		n = next;
	}
	// }
	// };
}

// vr_burning.qc:1726
float VR_Burn_BoxNearFlame (glm::vec3 lo, glm::vec3 hi, glm::vec3 o, float z0, float z1, float r)
{
	const FnFrame frame (fnum::VR_Burn_BoxNearFlame);
	float dx, dy, dz, t0;
	// float dx = max(0, max(lo_x - o_x, o_x - hi_x));
	dx = qbi::max_ (0.0f, qbi::max_ (lo.x - o.x, o.x - hi.x));
	// float dy = max(0, max(lo_y - o_y, o_y - hi_y));
	dy = qbi::max_ (0.0f, qbi::max_ (lo.y - o.y, o.y - hi.y));
	// if(dx > r || dy > r)
	if ((dx > r) || (dy > r))
	{
		// return FALSE;
		return 0.0f;
	}
	// float dz = max(0, max(lo_z - (o_z + z1), (o_z + z0) - hi_z));
	dz = qbi::max_ (0.0f, qbi::max_ (lo.z - (o.z + z1), (o.z + z0) - hi.z));
	// return dx * dx + dy * dy + dz * dz <= r * r;
	t0 = (dx * dx) + (dy * dy);
	t0 = t0 + (dz * dz);
	return t0 <= (r * r);
}

// vr_burning.qc:1739
float VR_Burn_MapBodyFlame (Ent e, glm::vec3 o, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_MapBodyFlame);
	float z0, z1, r, t0;
	// float z0 = 0;
	z0 = 0.0f;
	// float z1 = 12;
	z1 = 12.0f;
	// float r = 3;
	r = 3.0f;
	// if(kind == 1)      { z1 = 32; r = 6.5; } // (the player's sizes, VR_Burn_MapContact; 2 more round)
	if (kind == 1.0f)
	{
		z1 = 32.0f;
		r = 6.5f;
		// else if(kind == 2) { z0 = 1; z1 = 16; r = 2.2; }
	}
	else if (kind == 2.0f)
	{
		z0 = 1.0f;
		z1 = 16.0f;
		r = 2.20000005f;
	}
	// if(!VR_Burn_BoxNearFlame(e.absmin, e.absmax, o, z0, z1, r + 2))
	t0 = qc::VR_Burn_BoxNearFlame (E (e)->absmin, E (e)->absmax, o, z0, z1, r + 2.0f);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_mb_fire = o + '0 0 1' * ((z0 + z1) * 0.5);
	G->vr_mb_fire = o + (glm::vec3 (0.0f, 0.0f, 1.0f) * ((z0 + z1) * 0.5f));
	// return TRUE;
	return G->TRUE_;
}

// vr_burning.qc:1754
void VR_Burn_MapBodyLook (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_MapBodyLook);
	float body, got, i, kind, ternary, t0, t4;
	int t5 = I (83929); // (read before written on a path: the VM's slot)
	int t, ternary_77512, ternary_77513, ternary_77514;
	glm::vec3 o, at;
	// float body = isragdoll(e) || e.vr_corpse || e.vr_corpse_dying || e.health <= 0;
	t0 = bi::isragdoll (e);
	t0 = t0 || E (e)->vr_corpse;
	t4 = E (e)->vr_corpse_dying;
	body = (t0 || t4) || E (e)->health <= 0.0f;
	// if(e.vr_gib || !e.modelindex || VR_Burn_Fireproof(e) || e.vr_deathdoll != world || (!body && e.enemy == world))
	t0 = E (e)->vr_gib;
	t4 = t0 != 0.0f;
	if (!QI (t4))
	{
		t4 = !E (e)->modelindex;
	}
	t0 = t0 || t4;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Burn_Fireproof (e);
	}
	t0 = t0 || F (OFS_RETURN);
	if (!QI (t0))
	{
		t4 = E (e)->vr_deathdoll != G->world;
	}
	t0 = t0 || t4;
	if (!QI (t0))
	{
		t4 = !body;
		if (QI (t4))
		{
			t5 = QI (E (e)->enemy == G->world);
		}
		t4 = t4 && QF (t5);
	}
	if (t0 || t4)
	{
		// return;
		return;
	}
	// if(e.burn_fire != world && e.burn_fire.burn_end > time + 1)
	t0 = E (e)->burn_fire != G->world;
	if (QI (t0))
	{
		t4 = E (E (e)->burn_fire)->burn_end > (G->time + 1.0f);
	}
	if (t0 && t4)
	{
		// return; // (burning on: lit again only as it is about to go out)
		return;
	}
	// float got = FALSE;
	got = 0.0f;
	// for(i = 0; i < vr_fire_spots && !got; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		t4 = !got;
		if (!((i < G->vr_fire_spots) && t4))
			break;
		// vector o = vr_fire_spot[i];
		o = (qc::ArrayGet_vr_fire_spot ((i * 3.0f) / 3.0f), QV (OFS_RETURN));
		// float kind = vr_fire_spot_large[i]; // (one array read a statement: the getters clobber vector arguments)
		kind = (qc::ArrayGet_vr_fire_spot_large (i), F (OFS_RETURN));
		// if(kind != 3) // (a candle: nails only, as for the player)
		if (kind != 3.0f && kind >= 0.0f) // (-1: out: VR_Fire_SupportGone)
		{
			// got = VR_Burn_MapBodyFlame(e, o, kind);
			got = qc::VR_Burn_MapBodyFlame (e, o, kind);
		}
		// }
		i = i + 1.0f;
	}
	// for(t = find(world, classname, "light_torch_small_walltorch"); t && !got; t = find(t, classname, "light_torch_small_walltorch"))
	t = bi::find (G->world, fld::classname, qstr::light_torch_small_walltorch).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!(QF (t) && (!got)))
			break;
		// if(t.wt_state == 0 && t.wt_fire > 0 && t.modelindex)
		t0 = E (t)->wt_state == 0.0f && E (t)->wt_fire > 0.0f;
		t4 = E (t)->modelindex;
		if (t0 && t4)
		{
			// got = VR_Burn_MapBodyFlame(e, t.origin, 2);
			got = qc::VR_Burn_MapBodyFlame (e, E (t)->origin, 2.0f);
		}
		// }
		t = bi::find (Ent (t), fld::classname, qstr::light_torch_small_walltorch).ofs ();
	}
	// for(t = findflags(world, vr_flameprop, 3); t && !got; t = findflags(t, vr_flameprop, 3))
	t = bi::findflags (G->world, fld::vr_flameprop, 3.0f).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!(QF (t) && (!got)))
			break;
		// if(t.carry_player == world && VR_Throw_Thrower(t) == world)
		t0 = E (t)->carry_player == G->world;
		if (QI (t0))
		{
			I (OFS_RETURN) = qc::VR_Throw_Thrower (Ent (t)).ofs ();
			t4 = I (OFS_RETURN) == G->world.ofs ();
		}
		if (t0 && t4)
		{
			// got = VR_Burn_MapBodyFlame(e, t.origin, t.vr_flameprop == 2 ? 1 : 0);
			if (E (t)->vr_flameprop == 2.0f)
			{
				ternary = 1.0f;
			}
			else
			{
				ternary = 0.0f;
			}
			got = qc::VR_Burn_MapBodyFlame (e, E (t)->origin, ternary);
		}
		// }
		t = bi::findflags (Ent (t), fld::vr_flameprop, 3.0f).ofs ();
	}
	// for(t = find(world, classname, "vr_flare"); t && !got; t = find(t, classname, "vr_flare"))
	t = bi::find (G->world, fld::classname, qstr::vr_flare).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!(QF (t) && (!got)))
			break;
		// if(VR_Flare_Lit(t))
		t0 = qc::VR_Flare_Lit (Ent (t)) != 0.0f;
		if (QI (t0))
		{
			// got = VR_Burn_MapBodyFlame(e, t.origin, 0);
			got = qc::VR_Burn_MapBodyFlame (e, E (t)->origin, 0.0f);
		}
		// }
		t = bi::find (Ent (t), fld::classname, qstr::vr_flare).ofs ();
	}
	// if(!got || VR_Liquid_WetAt((e.absmin + e.absmax) * 0.5))
	t0 = !got;
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Liquid_WetAt ((E (e)->absmin + E (e)->absmax) * 0.5f);
	}
	if (t0 || F (OFS_RETURN))
	{
		// return;
		return;
	}
	// at_x = max(e.absmin_x, min(vr_mb_fire_x, e.absmax_x));
	at.x = qbi::max_ (E (e)->absmin.x, qbi::min_ (G->vr_mb_fire.x, E (e)->absmax.x));
	// at_y = max(e.absmin_y, min(vr_mb_fire_y, e.absmax_y));
	at.y = qbi::max_ (E (e)->absmin.y, qbi::min_ (G->vr_mb_fire.y, E (e)->absmax.y));
	// at_z = max(e.absmin_z, min(vr_mb_fire_z, e.absmax_z));
	at.z = qbi::max_ (E (e)->absmin.z, qbi::min_ (G->vr_mb_fire.z, E (e)->absmax.z));
	// if(e.burn_fire == world)
	if (E (e)->burn_fire == G->world)
	{
		// e.health > 0 ? (isragdoll(e) ? "a ragdoll, alive" : "alive") : (isragdoll(e) ? "a ragdoll" : "a corpse"), vr_mb_fire));
		if (E (e)->health > 0.0f)
		{
			t0 = bi::isragdoll (e) != 0.0f;
			if (QI (t0))
			{
				ternary_77512 = qstr::a_ragdoll_alive.id ();
			}
			else
			{
				ternary_77512 = qstr::alive.id ();
			}
			ternary_77513 = ternary_77512;
		}
		else
		{
			t0 = bi::isragdoll (e) != 0.0f;
			if (QI (t0))
			{
				ternary_77514 = qstr::a_ragdoll.id ();
			}
			else
			{
				ternary_77514 = qstr::a_corpse.id ();
			}
			ternary_77513 = ternary_77514;
		}
		bi::dprint (bi::sprintf (qstr::burning_s_s_touches_a_map, E (e)->classname.bits (), ternary_77513, G->vr_mb_fire));
	}
	// VR_Burn_Ignite(e, world, at, at - vr_mb_fire, VR_BURN_TOUCH);
	qc::VR_Burn_Ignite (e, G->world, at, at - G->vr_mb_fire, G->TRUE_);
	// };
}

// vr_burning.qc:1816
void VR_Burn_MapBodiesFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_MapBodiesFrame);
	float t1 = F (83922); // (read before written on a path: the VM's slot)
	float k;
	int e;
	bool t0;
	// if(cvar_hget(cvarh_vr_burn_map_monsters) <= 0)
	t0 = qbi::cvar_hget (G->cvarh_vr_burn_map_monsters) <= 0.0f;
	if (t0)
	{
		// return;
		return;
	}
	// if(vr_fire_spots <= 0 && find(world, classname, "light_torch_small_walltorch") == world &&
	t0 = G->vr_fire_spots <= 0.0f;
	if (t0)
	{
		t1 = bi::find (G->world, fld::classname, qstr::light_torch_small_walltorch).ofs () == G->world.ofs ();
	}
	t0 = t0 && t1;
	if (t0)
	{
		// findflags(world, vr_flameprop, 3) == world && find(world, classname, "vr_flare") == world)
		bi::findflags (G->world, fld::vr_flameprop, 3.0f);
		t1 = I (OFS_RETURN) == G->world.ofs ();
	}
	t0 = t0 && t1;
	if (t0)
	{
		t1 = bi::find (G->world, fld::classname, qstr::vr_flare).ofs () == G->world.ofs ();
	}
	if (t0 && t1)
	{
		// return; // (no fire in the map)
		return;
	}
	// entity e = vr_burn_mapbody_next;
	e = G->vr_burn_mapbody_next.ofs ();
	// if(e == world || !(e.flags & FL_MONSTER))
	t0 = e == G->world.ofs ();
	if (!t0)
	{
		t1 = !(float)((int)E (e)->flags & (int)G->FL_MONSTER_);
	}
	if (t0 || t1)
	{
		// e = findflags(world, flags, FL_MONSTER);
		e = bi::findflags (G->world, fld::flags, G->FL_MONSTER_).ofs ();
	}
	// for(float k = 0; k < 3 && e; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!((k < 3.0f) && QF (e)))
			break;
		// VR_Burn_MapBodyLook(e);
		qc::VR_Burn_MapBodyLook (Ent (e));
		// e = findflags(e, flags, FL_MONSTER);
		e = bi::findflags (Ent (e), fld::flags, G->FL_MONSTER_).ofs ();
		// }
		k = k + 1.0f;
	}
	// vr_burn_mapbody_next = e;
	G->vr_burn_mapbody_next = Ent (e);
	// };
}

// vr_burning.qc:1845
void VR_Burn_LavaWood (Str xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_LavaWood);
	int t2 = I (83922); // (read before written on a path: the VM's slot)
	int e, t0;
	glm::vec3 at;
	// for(entity e = find(world, classname, xClass); e; e = find(e, classname, xClass))
	e = bi::find (G->world, fld::classname, xClass).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.burn_fire != world || e.carry_player != world || !VR_Burn_Wood(e))
		t0 = QI (E (e)->burn_fire != G->world);
		if (!t0)
		{
			t2 = QI (E (e)->carry_player != G->world);
		}
		t0 = QI (QF (t0) || QF (t2));
		if (!t0)
		{
			t2 = QI (!qc::VR_Burn_Wood (Ent (e)));
		}
		if (QF (t0) || QF (t2))
		{
			// continue;
			// vector at = (e.absmin + e.absmax) * 0.5;
		}
		else
		{
			at = (E (e)->absmin + E (e)->absmax) * 0.5f;
			// at_z = e.absmin_z + 2;
			at.z = E (e)->absmin.z + 2.0f;
			// if(pointcontents(at) == CONTENT_LAVA && VR_Burn_Can(e))
			t0 = QI (bi::pointcontents (at) == G->CONTENT_LAVA_);
			if (t0)
			{
				F (OFS_RETURN) = qc::VR_Burn_Can (Ent (e));
			}
			if (QF (t0) && F (OFS_RETURN))
			{
				// VR_Burn_Ignite(e, world, at, '0 0 1', VR_BURN_LAVA);
				qc::VR_Burn_Ignite (Ent (e), G->world, at, glm::vec3 (0.0f, 0.0f, 1.0f), G->AID_LAVA_NAILS_);
			}
			// }
		}
		e = bi::find (Ent (e), fld::classname, xClass).ofs ();
	}
	// };
}

// vr_burning.qc:1870
float VR_Burn_BodyInLava (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_BodyInLava);
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 at;
	bool t3;
	// vector at = (e.absmin + e.absmax) * 0.5;
	at = (E (e)->absmin + E (e)->absmax) * 0.5f;
	// at_z = e.absmin_z + 2;
	at.z = E (e)->absmin.z + 2.0f;
	// return pointcontents(at) == CONTENT_LAVA || pointcontents(e.origin) == CONTENT_LAVA ||
	t0 = bi::pointcontents (at) == G->CONTENT_LAVA_;
	if (!QI (t0))
	{
		t1 = bi::pointcontents (E (e)->origin) == G->CONTENT_LAVA_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// (isragdoll(e) && pointcontents(ragdollcut(e, 6)) == CONTENT_LAVA);
		t1 = bi::isragdoll (e);
		t3 = t1 != 0.0f;
		if (t3)
		{
			t3 = bi::pointcontents (bi::ragdollcut (e, 6.0f)) == G->CONTENT_LAVA_;
		}
		t1 = t1 && t3;
	}
	return t0 || t1;
}

// vr_burning.qc:1878
void VR_Burn_LavaBurst (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_LavaBurst);
	int t0;
	glm::vec3 mid;
	// vector mid = (e.absmin + e.absmax) * 0.5;
	mid = (E (e)->absmin + E (e)->absmax) * 0.5f;
	// particle2(mid, '0 0 60', QVR_PARTICLE_PRESET_LAVASPIKE, 24);
	bi::particle2 (mid, glm::vec3 (0.0f, 0.0f, 60.0f), G->MOVETYPE_BOUNCE_, 24.0f);
	// particle2(mid, '0 0 30', QVR_PARTICLE_PRESET_BIGSMOKE, 8);
	bi::particle2 (mid, glm::vec3 (0.0f, 0.0f, 30.0f), G->IID_WETSUIT_, 8.0f);
	// if(e.burn_fire != world)
	if (E (e)->burn_fire != G->world)
	{
		// VR_Burn_Out(e.burn_fire, "burnt through in lava");
		qc::VR_Burn_Out (E (e)->burn_fire, qstr::burnt_through_in_lava);
	}
	// if(e.health > 0)
	if (E (e)->health > 0.0f)
	{
		// dprint(sprintf("burning: %s burnt through in lava (knocked down, health %g): killed\n", e.classname, e.health));
		bi::dprint (bi::sprintf (qstr::burning_s_burnt_through_in_lava, E (e)->classname.bits (), E (e)->health));
		// T_Damage(e, world, world, e.health + 100); // (its death code's gibs: under its gib health)
		qc::T_Damage (e, G->world, G->world, E (e)->health + 100.0f);
		// return;
		return;
	}
	// if(VR_Corpse_NoGib(1))
	t0 = QI (qc::VR_Corpse_NoGib (1.0f) != 0.0f);
	if (t0)
	{
		// return; // (never gibbed: vr_corpse_nogib, testing)
		return;
	}
	// if(VR_Corpse_Parts(e))
	t0 = QI (qc::VR_Corpse_Parts (e) != 0.0f);
	if (t0)
	{
		// dprint(sprintf("burning: %s burnt through in lava: gibbed\n", e.classname));
		bi::dprint (bi::sprintf (qstr::burning_s_burnt_through_in_lava_2, E (e)->classname.bits ()));
		// VR_Corpse_Gib(e, world, world, 100);
		qc::VR_Corpse_Gib (e, G->world, G->world, 100.0f);
		// return;
		return;
	}
	// dprint(sprintf("burning: %s burnt away in lava\n", e.classname));
	bi::dprint (bi::sprintf (qstr::burning_s_burnt_away_in_lava, E (e)->classname.bits ()));
	// sound(e, CHAN_BODY, "player/inlava.wav", 1, ATTN_NORM);
	qc::sound (e, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::player_inlava_wav, 1.0f, G->TRUE_);
	// VR_Knockdown_RemoveBody(e);
	qc::VR_Knockdown_RemoveBody (e);
	// };
}

// vr_burning.qc:1908
void VR_Burn_LavaBodies ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_LavaBodies);
	float t3 = F (83929); // (read before written on a path: the VM's slot)
	float gibAfter, body, t0, t2;
	int e, next, ternary, ternary_77504;
	glm::vec3 at;
	// float gibAfter = cvar_hget(cvarh_vr_burn_lava_gib);
	gibAfter = qbi::cvar_hget (G->cvarh_vr_burn_lava_gib);
	// entity e = findflags(world, flags, FL_MONSTER);
	e = bi::findflags (G->world, fld::flags, G->FL_MONSTER_).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next = findflags(e, flags, FL_MONSTER);
		next = bi::findflags (Ent (e), fld::flags, G->FL_MONSTER_).ofs ();
		// float body = isragdoll(e) || e.vr_corpse || e.vr_corpse_dying || (e.health <= 0 && e.solid != SOLID_BBOX && e.solid != SOLID_SLIDEBOX);
		t0 = bi::isragdoll (Ent (e));
		t0 = t0 || E (e)->vr_corpse;
		t2 = E (e)->vr_corpse_dying;
		t0 = t0 || t2;
		if (!QI (t0))
		{
			t2 = E (e)->health <= 0.0f;
			if (QI (t2))
			{
				t3 = E (e)->solid != G->VR_ATT_DAGGER_;
			}
			t2 = t2 && t3;
			if (QI (t2))
			{
				t3 = E (e)->solid != G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			}
			t2 = t2 && t3;
		}
		body = t0 || t2;
		// if(!body || e.vr_gib || !e.modelindex || VR_Burn_Fireproof(e) || e.vr_deathdoll != world)
		t2 = E (e)->vr_gib;
		t0 = (!body) || t2;
		if (!QI (t0))
		{
			t2 = !E (e)->modelindex;
		}
		t0 = (t0 || t2) || qc::VR_Burn_Fireproof (Ent (e));
		if (!QI (t0))
		{
			t2 = E (e)->vr_deathdoll != G->world;
		}
		if (t0 || t2)
		{
			// e.vr_lava_since = 0;
			Ent (e).set (&qfields::vr_lava_since, 0.0f);
			// else if(!VR_Burn_BodyInLava(e))
		}
		else
		{
			t0 = qc::VR_Burn_BodyInLava (Ent (e));
			if (!QI (t0))
			{
				// e.vr_lava_since = 0;
				Ent (e).set (&qfields::vr_lava_since, 0.0f);
				// else
				// if(!e.vr_lava_since)
			}
			else
			{
				if (!QI (E (e)->vr_lava_since))
				{
					// e.vr_lava_since = time;
					Ent (e).set (&qfields::vr_lava_since, G->time);
					// e.health > 0 ? "knocked down" : (isragdoll(e) ? "a ragdoll" : "a corpse")));
					if (E (e)->health > 0.0f)
					{
						ternary = qstr::knocked_down.id ();
					}
					else
					{
						t0 = bi::isragdoll (Ent (e)) != 0.0f;
						if (QI (t0))
						{
							ternary_77504 = qstr::a_ragdoll.id ();
						}
						else
						{
							ternary_77504 = qstr::a_corpse.id ();
						}
						ternary = ternary_77504;
					}
					bi::dprint (bi::sprintf (qstr::burning_s_in_lava_s_nl, E (e)->classname.bits (), ternary));
				}
				// if(e.burn_fire == world || e.burn_fire.burn_end < time + 1)
				t0 = E (e)->burn_fire == G->world;
				if (!QI (t0))
				{
					t3 = G->time + 1.0f;
					t2 = E (E (e)->burn_fire)->burn_end < t3;
				}
				if (t0 || t2)
				{
					// vector at = (e.absmin + e.absmax) * 0.5;
					at = (E (e)->absmin + E (e)->absmax) * 0.5f;
					// at_z = e.absmin_z + 2;
					at.z = E (e)->absmin.z + 2.0f;
					// VR_Burn_Ignite(e, world, at, '0 0 1', VR_BURN_LAVA); // (lit, or kept burning)
					qc::VR_Burn_Ignite (Ent (e), G->world, at, glm::vec3 (0.0f, 0.0f, 1.0f), G->AID_LAVA_NAILS_);
				}
				// if(gibAfter > 0 && time >= e.vr_lava_since + gibAfter)
				t0 = gibAfter > 0.0f;
				if (QI (t0))
				{
					t2 = G->time >= (E (e)->vr_lava_since + gibAfter);
				}
				if (t0 && t2)
				{
					// VR_Burn_LavaBurst(e);
					qc::VR_Burn_LavaBurst (Ent (e));
				}
				// e = next;
			}
		}
		e = next;
	}
	// }
	// };
}

// vr_burning.qc:1951
void VR_Burn_LavaPlayers ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_LavaPlayers);
	float t4 = F (83922); // (read before written on a path: the VM's slot)
	float len, a, ternary, t0;
	int p;
	glm::vec3 out, at;
	// float len = cvar_hget(cvarh_vr_burn_lava_player);
	len = qbi::cvar_hget (G->cvarh_vr_burn_lava_player);
	// if(len <= 0)
	if (len <= 0.0f)
	{
		// return;
		return;
	}
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// if(p.health <= 0 || !p.takedamage || p.waterlevel <= 0 || p.watertype != CONTENT_LAVA ||
		t0 = E (p)->health <= 0.0f;
		if (!QI (t0))
		{
			t4 = !E (p)->takedamage;
		}
		t0 = t0 || t4;
		if (!QI (t0))
		{
			t4 = E (p)->waterlevel <= 0.0f;
		}
		t0 = t0 || t4;
		if (!QI (t0))
		{
			t4 = E (p)->watertype != G->CONTENT_LAVA_;
		}
		t0 = t0 || t4;
		if (!QI (t0))
		{
			// p.invincible_finished > time || p.radsuit_finished > time ||
			t4 = E (p)->invincible_finished > G->time;
		}
		t0 = t0 || t4;
		if (!QI (t0))
		{
			t4 = E (p)->radsuit_finished > G->time;
		}
		t0 = t0 || t4;
		if (!QI (t0))
		{
			// AD_LavaShieldOn(p)) // AD support: AD's Lava Shield keeps lava's fire off too (vr_ad_items.qc)
			F (OFS_RETURN) = qc::AD_LavaShieldOn (Ent (p));
		}
		if (t0 || F (OFS_RETURN))
		{
			// continue;
			// float a = random() * 360;
		}
		else
		{
			a = qbi::random () * 360.0f;
			// vector out = '0 0 0';
			out = glm::vec3 (0.0f, 0.0f, 0.0f);
			// out_x = cos(a * (3.14159265 / 180));
			out.x = qbi::cos (a * 0.0174532924f);
			// out_y = sin(a * (3.14159265 / 180));
			out.y = qbi::sin (a * 0.0174532924f);
			// vector at = p.origin + out * 6;
			at = E (p)->origin + (out * 6.0f);
			// at_z = p.origin_z + (p.waterlevel >= 2 ? -4 : -16) + random() * 8;
			t0 = E (p)->origin.z;
			if (E (p)->waterlevel >= 2.0f)
			{
				ternary = -4.0f;
			}
			else
			{
				ternary = -16.0f;
			}
			t0 = t0 + ternary;
			t4 = qbi::random () * 8.0f;
			at.z = t0 + t4;
			// if(p.burn_fire == world)
			if (E (p)->burn_fire == G->world)
			{
				// dprint(sprintf("burning: you in lava (level %g): you catch fire, burning %g s after it\n", p.waterlevel, len));
				bi::dprint (bi::sprintf (qstr::burning_you_in_lava_level_g, E (p)->waterlevel, len));
			}
			// vr_burn_part = 0;
			G->vr_burn_part = 0.0f;
			// vr_burn_out = out;
			G->vr_burn_out = out;
			// vr_burn_len = len;
			G->vr_burn_len = len;
			// VR_Burn_Ignite(p, world, at, out * -1, VR_BURN_LAVA);
			qc::VR_Burn_Ignite (Ent (p), G->world, at, out * -1.0f, G->AID_LAVA_NAILS_);
			// vr_burn_len = 0;
			G->vr_burn_len = 0.0f;
			// vr_burn_part = 0;
			G->vr_burn_part = 0.0f;
			// vr_burn_out = '0 0 0';
			G->vr_burn_out = glm::vec3 (0.0f, 0.0f, 0.0f);
			// }
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// };
}

// vr_burning.qc:1987
void VR_Burn_LavaFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_LavaFrame);
	bool t0;
	// if(time < vr_burn_lava_next)
	if (G->time < G->vr_burn_lava_next)
	{
		// return;
		return;
	}
	// vr_burn_lava_next = time + VR_BURN_LAVA_LOOK;
	G->vr_burn_lava_next = G->time + G->VR_CARRY_GRIP_WINDOW_;
	// if(cvar_hget(cvarh_vr_burn_lava))
	t0 = qbi::cvar_hget (G->cvarh_vr_burn_lava) != 0.0f;
	if (t0)
	{
		// VR_Burn_LavaWood("vr_crate");
		qc::VR_Burn_LavaWood (qstr::vr_crate);
		// VR_Burn_LavaWood("vr_crate_piece");
		qc::VR_Burn_LavaWood (qstr::vr_crate_piece);
	}
	// if(cvar_hget(cvarh_vr_burn_lava_bodies))
	t0 = qbi::cvar_hget (G->cvarh_vr_burn_lava_bodies) != 0.0f;
	if (t0)
	{
		// VR_Burn_LavaBodies();
		qc::VR_Burn_LavaBodies ();
	}
	// VR_Burn_LavaPlayers();
	qc::VR_Burn_LavaPlayers ();
	// };
}

// vr_burning.qc:2008
void VR_Burn_NailFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_NailFrame);
	float t0;
	int n, torches, fires, next;
	glm::vec3 v0;
	// if(!cvar_hget(cvarh_vr_burn_nail_convert))
	t0 = qbi::cvar_hget (G->cvarh_vr_burn_nail_convert);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// entity n = find(world, classname, "spike");
	n = bi::find (G->world, fld::classname, qstr::spike).ofs ();
	// if(n == world)
	if (n == G->world.ofs ())
	{
		// return;
		return;
	}
	// entity torches = VR_Burn_LitTorches();
	torches = qc::VR_Burn_LitTorches ().ofs ();
	// entity fires = VR_Burn_OtherFires();
	fires = qc::VR_Burn_OtherFires ().ofs ();
	// while(n)
	for (;;)
	{
		frame.loop ();
		if (!n)
			break;
		// entity next = find(n, classname, "spike");
		next = bi::find (Ent (n), fld::classname, qstr::spike).ofs ();
		// VR_Burn_NailCheck(n, torches, fires, n.origin - n.velocity * frametime, n.origin + n.velocity * frametime);
		v0 = E (n)->origin - (E (n)->velocity * G->frametime);
		qc::VR_Burn_NailCheck (Ent (n), Ent (torches), Ent (fires), v0, E (n)->origin + (E (n)->velocity * G->frametime));
		// n = next;
		n = next;
	}
	// }
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Burn_Fireproof ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Burn_Fireproof (Ent (I (OFS_PARM0)));
}
void VR_Burn_Wood ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Burn_Wood (Ent (I (OFS_PARM0)));
}
void VR_Burn_Can ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Burn_Can (Ent (I (OFS_PARM0)));
}
void VR_Burn_ToLocal ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Burn_ToLocal (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_Burn_ToWorld ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Burn_ToWorld (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_Burn_ToHand ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Burn_ToHand (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_Burn_FromHand ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Burn_FromHand (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_Burn_FlameAt ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Burn_FlameAt (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QSETV (OFS_RETURN, r);
}
void VR_Burn_Anchor ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_Anchor (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Burn_CrateCast ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Burn_CrateCast (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Burn_Surface ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Burn_Surface (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_Burn_OnBody ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Burn_OnBody (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_Burn_OnYourBody ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Burn_OnYourBody (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_Burn_Scorch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_Scorch (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Burn_AddFlame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_AddFlame (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Burn_Spread ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_Spread (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Burn_Smoke ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_Smoke (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Burn_CrackleCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Burn_CrackleCount ();
}
void VR_Burn_CrackleSet ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_CrackleSet (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Crackles_AfterLoad ()
{
	float* const qg = qcvm->globals;
	qc::VR_Crackles_AfterLoad ();
	QCPP_DONEG ();
}
void VR_Burn_Crackle ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_Crackle (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Burn_Out ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_Out (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Burn_Blast ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_Blast (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Burn_CatchRoll ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Burn_CatchRoll (Ent (I (OFS_PARM0)));
}
void VR_Burn_CrateCatch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_CrateCatch (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Burn_Think ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_Think ();
	QCPP_DONEG ();
}
void VR_Burn_Ignite ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_Ignite (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2), QV (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_Burn_JustLit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Burn_JustLit (Ent (I (OFS_PARM0)));
}
void VR_Burn_NewPiece ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_NewPiece (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Burn_IsSource ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Burn_IsSource (Ent (I (OFS_PARM0)));
}
void VR_Burn_FromThing ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Burn_FromThing (Ent (I (OFS_PARM0)),
	                                        Ent (I (OFS_PARM1)),
	                                        Ent (I (OFS_PARM2)),
	                                        QV (OFS_PARM3),
	                                        QV (OFS_PARM4));
}
void VR_Burn_PieceStruck ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Burn_PieceStruck (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
}
void VR_Burn_LavaNail ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_LavaNail (game::self ());
	QCPP_DONEG ();
}
void VR_Burn_Touches ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Burn_Touches (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_Burn_TorchTouch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_TorchTouch (Ent (I (OFS_PARM0)), QV (OFS_PARM1), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Burn_OnYou ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_OnYou (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Burn_MapBody ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Burn_MapBody (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
}
void VR_Burn_MapContact ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_MapContact (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Burn_MapFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_MapFrame ();
	QCPP_DONEG ();
}
void VR_Burn_NailToLava ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_NailToLava (Ent (I (OFS_PARM0)), QV (OFS_PARM1), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Burn_LitTorches ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Burn_LitTorches ().ofs ();
}
void VR_Burn_OtherFires ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Burn_OtherFires ().ofs ();
}
void VR_Burn_FireVolume ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_FireVolume (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Burn_NailInFire ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Burn_NailInFire (F (OFS_PARM0),
	                                         QV (OFS_PARM1),
	                                         QV (OFS_PARM2),
	                                         QV (OFS_PARM3),
	                                         QV (OFS_PARM4),
	                                         F (OFS_PARM5));
}
void VR_Burn_NailCheck ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_NailCheck (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), QV (OFS_PARM3), QV (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_Burn_NailLaunched ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_NailLaunched (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Burn_WaterSurface ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Burn_WaterSurface (QV (OFS_PARM0), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_Burn_Doused ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_Doused (QV (OFS_PARM0), F (OFS_PARM1), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Burn_LavaNailsWater ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_LavaNailsWater ();
	QCPP_DONEG ();
}
void VR_Burn_BoxNearFlame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Burn_BoxNearFlame (QV (OFS_PARM0),
	                                           QV (OFS_PARM1),
	                                           QV (OFS_PARM2),
	                                           F (OFS_PARM3),
	                                           F (OFS_PARM4),
	                                           F (OFS_PARM5));
}
void VR_Burn_MapBodyFlame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Burn_MapBodyFlame (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
}
void VR_Burn_MapBodyLook ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_MapBodyLook (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Burn_MapBodiesFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_MapBodiesFrame ();
	QCPP_DONEG ();
}
void VR_Burn_LavaWood ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_LavaWood (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Burn_BodyInLava ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Burn_BodyInLava (Ent (I (OFS_PARM0)));
}
void VR_Burn_LavaBurst ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_LavaBurst (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Burn_LavaBodies ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_LavaBodies ();
	QCPP_DONEG ();
}
void VR_Burn_LavaPlayers ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_LavaPlayers ();
	QCPP_DONEG ();
}
void VR_Burn_LavaFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_LavaFrame ();
	QCPP_DONEG ();
}
void VR_Burn_NailFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Burn_NailFrame ();
	QCPP_DONEG ();
}
} // namespace qct
