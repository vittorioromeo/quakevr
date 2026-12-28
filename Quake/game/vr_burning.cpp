// vr_burning.cpp -- the game code of QuakeC's vr_burning.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
constexpr int spike_touch = 2888;
constexpr int superspike_touch = 2889;
constexpr int VR_NailPistol_SpikeTouch = 3582;
constexpr int lavaspike_touch = 7397;
constexpr int superlavaspike_touch = 7398;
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
	if (offBit && (parts & offBit) && qc::VR_HotBlade_HandGuarded (p, 0.0f))
		parts &= ~offBit;
	if (mainBit && (parts & mainBit) && qc::VR_HotBlade_HandGuarded (p, 1.0f))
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
	return !qc::VR_IsDummy (e) && qc::VR_Liquid_Immune (e);
}

// vr_burning.qc:76
float VR_Burn_Wood (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Wood);
	float t0 = qc::VR_Crate_Is (e);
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
	// if(e == world || !e.modelindex || e.vr_gib || VR_Burn_Fireproof(e) || !VR_Mat_Has(e, VR_MATP_FLAMMABLE))
	float t0 = e == G->world || !E (e)->modelindex;
	float t1 = E (e)->vr_gib;
	if ((t0 || t1) || qc::VR_Burn_Fireproof (e) || !qc::VR_Mat_Has (e, 1.0f))
	{
		return 0.0f;
	}
	if (qc::VR_Crate_Is (e) != 0.0f)
	{
		return float (qbi::cvar_hget (G->cvarh_vr_burn_crates) != 0.0f);
	}
	if (qc::VR_CratePiece_Is (e) != 0.0f)
	{
		return (qbi::cvar_hget (G->cvarh_vr_burn_pieces) != 0.0f) && !E (e)->vr_charred;
	}
	if (E (e)->health > 0.0f)
	{
		// return (e.flags & (FL_MONSTER | FL_CLIENT)) && e.takedamage;
		return (float)((int)E (e)->flags & (int)40.0f) && E (e)->takedamage;
	}
	t0 = qbi::cvar_hget (G->cvarh_vr_burn_corpses);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (e)->vr_corpse || E (e)->vr_corpse_dying;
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
	glm::vec3 cr, r;
	if (qc::VR_Burn_Wood (v) != 0.0f)
	{
		glm::vec3 cd = p - E (v)->origin;
		glm::vec3 ax = bi::modelpoint (v, E (v)->angles, glm::vec3 (1.0f, 0.0f, 0.0f));
		glm::vec3 ay = bi::modelpoint (v, E (v)->angles, glm::vec3 (0.0f, 1.0f, 0.0f));
		glm::vec3 az = bi::modelpoint (v, E (v)->angles, glm::vec3 (0.0f, 0.0f, 1.0f));
		float t0 = qdot (cd, ax);
		cr.x = t0 / qbi::max_ (9.99999975e-05f, qdot (ax, ax));
		t0 = qdot (cd, ay);
		cr.y = t0 / qbi::max_ (9.99999975e-05f, qdot (ay, ay));
		t0 = qdot (cd, az);
		cr.z = t0 / qbi::max_ (9.99999975e-05f, qdot (az, az));
		return cr;
	}
	float a = E (v)->angles.y * 0.0174532998f;
	glm::vec3 d = p - E (v)->origin;
	r.x = (d.x * qbi::cos (a)) + (d.y * qbi::sin (a));
	r.y = (d.y * qbi::cos (a)) - (d.x * qbi::sin (a));
	r.z = d.z;
	return r;
}

// vr_burning.qc:133
glm::vec3 VR_Burn_ToWorld (Ent v, glm::vec3 o)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_ToWorld);
	glm::vec3 r;
	if (qc::VR_Burn_Wood (v) != 0.0f)
	{
		glm::vec3 v0 = E (v)->origin;
		v0 = v0 + bi::modelpoint (v, E (v)->angles, o);
		return v0;
	}
	float a = E (v)->angles.y * 0.0174532998f;
	r.x = (o.x * qbi::cos (a)) - (o.y * qbi::sin (a));
	r.y = (o.x * qbi::sin (a)) + (o.y * qbi::cos (a));
	r.z = o.z;
	return E (v)->origin + r;
}

// vr_burning.qc:149
glm::vec3 VR_Burn_ToHand (Ent v, float xPart, glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_ToHand);
	glm::vec3 r;
	glm::vec3 oldForward = G->v_forward;
	glm::vec3 oldRight = G->v_right;
	glm::vec3 oldUp = G->v_up;
	float t4 = xPart - 1.0f;
	bi::makevectors ((E (v)->handrot * float (t4 != 0.0f)) + (E (v)->offhandrot * float (t4 == 0.0f)));
	t4 = xPart - 1.0f;
	glm::vec3 d = p - ((E (v)->handpos * float (t4 != 0.0f)) + (E (v)->offhandpos * float (t4 == 0.0f)));
	r.x = qdot (d, G->v_forward);
	r.y = qdot (d, G->v_right);
	r.z = qdot (d, G->v_up);
	G->v_forward = oldForward;
	G->v_right = oldRight;
	G->v_up = oldUp;
	return r;
}

// vr_burning.qc:164
glm::vec3 VR_Burn_FromHand (Ent v, float xPart, glm::vec3 o)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_FromHand);
	glm::vec3 oldForward = G->v_forward;
	glm::vec3 oldRight = G->v_right;
	glm::vec3 oldUp = G->v_up;
	float t1 = xPart - 1.0f;
	bi::makevectors ((E (v)->handrot * float (t1 != 0.0f)) + (E (v)->offhandrot * float (t1 == 0.0f)));
	t1 = xPart - 1.0f;
	glm::vec3 v6 = ((E (v)->handpos * float (t1 != 0.0f)) + (E (v)->offhandpos * float (t1 == 0.0f))) +
	               (G->v_forward * o.x);
	glm::vec3 r = (v6 + (G->v_right * o.y)) + (G->v_up * o.z);
	G->v_forward = oldForward;
	G->v_right = oldRight;
	G->v_up = oldUp;
	return r;
}

// vr_burning.qc:177
glm::vec3 VR_Burn_FlameAt (Ent v, Ent fl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_FlameAt);
	if ((float)((int)E (v)->flags & (int)qk::FL_CLIENT) && (E (fl)->burn_part > 0.0f))
	{
		return qc::VR_Burn_FromHand (v, E (fl)->burn_part, E (fl)->burn_off);
	}
	if (E (fl)->burn_anchor_model && (E (fl)->burn_anchor_model == E (v)->modelindex))
	{
		glm::vec3 at = bi::modelanchorpoint (v, E (fl)->burn_anchor);
		if (G->trace_fraction > 0.0f)
		{
			return at;
		}
		// (no longer there: by its limb or origin, then fitted again)
		fl.set (&qfields::burn_anchor_model, 0.0f);
	}
	if (E (fl)->burn_bone > 0.0f)
	{
		if (bi::isragdoll (v) != 0.0f)
		{
			return bi::ragdollpoint (v, E (fl)->burn_bone - 1.0f, E (fl)->burn_off, 1.0f);
		}
		// (no longer one: from its origin again, where it is)
		fl.set (&qfields::burn_bone, 0.0f);
		fl.set (&qfields::burn_off, qc::VR_Burn_ToLocal (v, E (fl)->origin));
	}
	return qc::VR_Burn_ToWorld (v, E (fl)->burn_off);
}

// vr_burning.qc:206
void VR_Burn_Anchor (Ent v, Ent fl, glm::vec3 p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Anchor);
	fl.set (&qfields::burn_anchor_model, 0.0f);
	if (!(float)((int)E (v)->flags & (int)qk::FL_CLIENT) && !qc::VR_Burn_Wood (v))
	{
		glm::vec3 an = bi::modelanchor (v, p);
		if (an.x >= 0.0f)
		{
			fl.set (&qfields::burn_anchor, an);
			fl.set (&qfields::burn_anchor_model, E (v)->modelindex);
		}
	}
	float bone = bi::ragdollbone (v, p);
	if (bone >= 0.0f)
	{
		fl.set (&qfields::burn_bone, bone + 1.0f);
		fl.set (&qfields::burn_off, bi::ragdollpoint (v, bone, p, 0.0f));
		return;
	}
	fl.set (&qfields::burn_bone, 0.0f);
	fl.set (&qfields::burn_off, qc::VR_Burn_ToLocal (v, p));
}

// vr_burning.qc:231
float VR_Burn_CrateCast (Ent v, glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_CrateCast);
	float t0, t1, k, pa, ternary, ternary_77526, pd, ternary_77528, ternary_77529, mn, ternary_77531, ternary_77532, mx,
	    ternary_77534, ternary_77535, ta, tb, t12;
	glm::vec3 la, lb, lo, hi, d;
	la = qc::VR_Burn_ToLocal (v, a);
	lb = qc::VR_Burn_ToLocal (v, b);
	lo = bi::modelbounds (v, 0.0f);
	hi = bi::modelbounds (v, 1.0f);
	d = lb - la;
	t0 = 0.0f;
	t1 = 1.0f;
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 3.0f))
			break;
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
		t12 = qbi::fabs (pd) < 9.99999975e-05f;
		if (QI (t12))
		{
			if (!((pa < mn) || (pa > mx)))
				goto s263127;
			return -1.0f;
		}
		ta = (mn - pa) / pd;
		tb = (mx - pa) / pd;
		t0 = qbi::max_ (t0, qbi::min_ (ta, tb));
		t1 = qbi::min_ (t1, qbi::max_ (ta, tb));
		if (t0 > t1)
		{
			return -1.0f;
		}
	s263127:
		k = k + 1.0f;
	}
	return t0;
}

// vr_burning.qc:273
glm::vec3 VR_Burn_Surface (Ent v, glm::vec3 q)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Surface);
	glm::vec3 ternary;
	if (qc::VR_Burn_Wood (v) != 0.0f)
	{
		return q;
	}
	glm::vec3 an = bi::modelanchor (v, q);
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
	glm::vec3 a, b;
	glm::vec3 mc = bi::modelcentre (v);
	// (a piece: a board lying, its flames on its top)
	float above = E (v)->health <= 0.0f || qc::VR_CratePiece_Is (v);
	float t0 = qc::VR_Crate_Is (v);
	bool t8 = p.z > mc.z;
	if (t0 && t8)
	{
		glm::vec3 top = p;
		top.z = E (v)->absmax.z + 1.0f;
		bi::traceline (top, top + glm::vec3 (0.0f, 0.0f, 12.0f), 0.0f, v);
		above = G->trace_fraction >= 1.0f;
	}
	float f = -1.0f;
	float i = 0.0f;
	while (frame.turn () && (i <= 4.0f))
	{
		glm::vec3 q = p + ((mc - p) * (i / 4.0f));
		if (above != 0.0f)
		{
			a = q;
			a.z = qbi::max_ (E (v)->absmax.z, mc.z) + 48.0f;
			b = q;
			b.z = E (v)->absmin.z - 8.0f;
		}
		else
		{
			b = mc;
			b.z = q.z;
			glm::vec3 d = q - b;
			d.z = 0.0f;
			if (qbi::vlen (d) < 1.0f)
			{
				d = glm::vec3 (1.0f, 0.0f, 0.0f);
			}
			a = b + (qbi::normalize (d) * 64.0f);
		}
		if (qc::VR_Burn_Wood (v) != 0.0f)
		{
			f = qc::VR_Burn_CrateCast (v, a, b);
		}
		else
		{
			f = bi::hitmodel_any (v, a, b, i == 0.0f ? 1.0f : 4.0f);
		}
		if (f >= 0.0f)
		{
			G->vr_burn_onbody = 1.0f;
			return qc::VR_Burn_Surface (v, a + ((b - a) * f));
		}
		if (f == -2.0f)
		{
			break;
		}
		i = i + 1.0f;
	}
	G->vr_burn_onbody = f == -2.0f;
	p.x = qbi::min_ (E (v)->absmax.x, qbi::max_ (E (v)->absmin.x, p.x));
	p.y = qbi::min_ (E (v)->absmax.y, qbi::max_ (E (v)->absmin.y, p.y));
	p.z = qbi::min_ (E (v)->absmax.z, qbi::max_ (E (v)->absmin.z, p.z));
	if (f != -2.0f && !qc::VR_Burn_Wood (v))
	{
		glm::vec3 an = bi::modelanchor (v, p);
		if (an.x >= 0.0f)
		{
			G->vr_burn_onbody = 1.0f;
			return G->trace_endpos;
		}
	}
	return p;
}

// vr_burning.qc:370
float VR_Burn_OnYourBody (Ent p, glm::vec3 q)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_OnYourBody);
	float ternary, ternary_77507;
	glm::vec3 ternary_77508;
	if ((!(float)((int)E (p)->flags & (int)qk::FL_CLIENT) || !E (p)->ishuman) || E (p)->health <= 0.0f)
	{
		return 0.0f;
	}
	float got = bi::mapflametouch (p, q, q, 48.0f, 63.0f);
	if (!QI (got))
	{
		return 0.0f;
	}
	float deep = qbi::floor (got / 256.0f);
	if ((float)((int)deep & (int)5.0f) != 0.0f)
	{
		ternary = qk::cVR_OffHand;
	}
	else
	{
		ternary = qk::cVR_MainHand;
	}
	float side = ternary;
	if ((float)((int)deep & (int)15.0f) != 0.0f)
	{
		ternary_77507 = side + 1.0f;
	}
	else
	{
		ternary_77507 = 0.0f;
	}
	G->vr_burn_ypart = ternary_77507;
	G->vr_burn_yat = G->trace_endpos;
	if (qveq (G->trace_plane_normal, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		ternary_77508 = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	else
	{
		ternary_77508 = G->trace_plane_normal;
	}
	G->vr_burn_yout = ternary_77508;
	return 1.0f;
}

// vr_burning.qc:392
void VR_Burn_Scorch (Ent v, glm::vec3 at, float xAmount)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Scorch);
	if (((float)((int)E (v)->flags & (int)qk::FL_CLIENT)) && qvne (G->vr_burn_scorch_out, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		bi::woundevent (v, at + (G->vr_burn_scorch_out * 4.0f), G->vr_burn_scorch_out * -1.0f, qk::QVR_WOUND_BURN, xAmount, 1.0f);
		return;
	}
	if (!qc::VR_Wound_Takes (v) && !qc::VR_Burn_Wood (v))
	{
		return;
	}
	glm::vec3 mid = (E (v)->absmin + E (v)->absmax) * 0.5f;
	glm::vec3 out = at - mid;
	if ((E (v)->health <= 0.0f) || (qc::VR_Burn_Wood (v) && (at.z > (mid.z + 4.0f))))
	{
		// lying, a crate's top: from above
		out = glm::vec3 (0.0f, 0.0f, 1.0f);
	}
	else
	{
		out.z = 0.0f;
	}
	out = qbi::vlen (out) < 1.0f ? glm::vec3 (0.0f, 0.0f, 1.0f) : qbi::normalize (out);
	bi::woundevent (v, at + (out * 8.0f), out * -1.0f, qk::QVR_WOUND_BURN, xAmount, 1.0f);
}

// vr_burning.qc:418
void VR_Burn_AddFlame (Ent xFire, glm::vec3 at, float xMain)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_AddFlame);
	int v = E (xFire)->enemy.ofs ();
	float you = (float)((int)E (v)->flags & (int)qk::FL_CLIENT) && qvne (G->vr_burn_out, glm::vec3 (0.0f, 0.0f, 0.0f));
	float part = G->vr_burn_part;
	glm::vec3 out = G->vr_burn_out;
	glm::vec3 p = at;
	G->vr_burn_onbody = 1.0f;
	if (qc::VR_Burn_OnYourBody (Ent (v), at) != 0.0f)
	{
		you = 1.0f;
		p = G->vr_burn_yat;
		part = G->vr_burn_ypart;
		out = G->vr_burn_yout;
	}
	else if (!QI (you))
	{
		// (a player set on fire by the body's shapes: where they touched)
		p = qc::VR_Burn_OnBody (Ent (v), at);
	}
	int fl = bi::spawn ().ofs ();
	Ent (fl).set (&qfields::classname, qstr::vr_burn_flame);
	Ent (fl).set (&qfields::owner, xFire);
	Ent (fl).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (fl).set (&qfields::solid, qk::SOLID_NOT);
	// id's small flame (the first flickers its own light: vr_emissive.cpp)
	bi::setmodel (Ent (fl), qstr::progs_flame2_mdl);
	Ent (fl).set (&qfields::frame, 0.0f);
	float size = qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_burn_flame_size));
	if (qc::VR_Crate_Is (Ent (v)) != 0.0f)
	{
		// (a crate is bigger than a grunt's body)
		size = size * qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_burn_crate_flame_size));
	}
	else
	{
		if (qc::VR_CratePiece_Is (Ent (v)) != 0.0f)
		{
			// (a board: smaller)
			size = size * qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_burn_piece_flame_size));
		}
	}
	if (!QI (xMain))
	{
		size = (size * qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_burn_flame_small))) *
		       (0.800000012f + (qbi::random () * 0.400000006f));
		// drawn as ever, but no light of its own: the first flame's lights the body (vr_emissive.cpp)
		Ent (fl).set (&qfields::alpha, 1.0f);
	}
	Ent (fl).set (&qfields::burn_size, size);
	Ent (fl).set (&qfields::burn_born, G->time);
	Ent (fl).set (&qfields::scale, size * 0.300000012f);
	float tilt = qbi::cvar_hget (G->cvarh_vr_burn_flame_tilt);
	QSETF (fl, fld::angles_x, 263489, xMain != 0.0f ? 0.0f : qc::crandom () * tilt);
	QSETF (fl, fld::angles_y, 263493, qbi::random () * 360.0f);
	QSETF (fl, fld::angles_z, 263501, xMain != 0.0f ? 0.0f : qc::crandom () * tilt);
	Ent (fl).set (&qfields::burn_part, you != 0.0f ? part : 0.0f);
	Ent (fl).set (&qfields::burn_out, you != 0.0f ? out : glm::vec3 (0.0f, 0.0f, 0.0f));
	if (E (fl)->burn_part > 0.0f)
	{
		Ent (fl).set (&qfields::burn_bone, 0.0f);
		Ent (fl).set (&qfields::burn_off, qc::VR_Burn_ToHand (Ent (v), E (fl)->burn_part, p));
	}
	else
	{
		qc::VR_Burn_Anchor (Ent (v), Ent (fl), p);
	}
	bi::setorigin (Ent (fl), p);
	Ent (fl).set (&qfields::burn_next, E (xFire)->burn_flames);
	if (xMain || (E (xFire)->burn_flames == G->world))
	{
		xFire.set (&qfields::burn_flames, Ent (fl));
		Ent (fl).set (&qfields::alpha, 0.0f);
	}
	else
	{
		Ent (fl).set (&qfields::burn_next, E (E (xFire)->burn_flames)->burn_next);
		E (xFire)->burn_flames.set (&qfields::burn_next, Ent (fl));
	}
	xFire.set (&qfields::burn_count, E (xFire)->burn_count + 1.0f);
	G->vr_burn_scorch_out = E (fl)->burn_out;
	qc::VR_Burn_Scorch (Ent (v), p, 20.0f);
	G->vr_burn_scorch_out = glm::vec3 (0.0f, 0.0f, 0.0f);
	bi::dprint (bi::sprintf (qstr::burning_s_flame_g_at_v,
	                         E (v)->classname.bits (),
	                         E (xFire)->burn_count,
	                         p,
	                         G->vr_burn_onbody != 0.0f ? qstr::on_it.id () : qstr::off_it.id (),
	                         size));
}

// vr_burning.qc:499
void VR_Burn_Spread (Ent xFire)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Spread);
	float t0;
	int t13 = I (83883); // (read before written on a path: the VM's slot)
	glm::vec3 side, side2;
	int v = E (xFire)->enemy.ofs ();
	float pick = qbi::floor (qbi::random () * E (xFire)->burn_count);
	int from = E (xFire)->burn_flames.ofs ();
	while (frame.turn ())
	{
		t0 = pick > 0.0f;
		if (QI (t0))
		{
			t13 = QI (E (from)->burn_next != G->world);
		}
		if (!(t0 && QF (t13)))
			break;
		from = E (from)->burn_next.ofs ();
		pick = pick - 1.0f;
	}
	if (qvne (E (from)->burn_out, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		float pa = (qbi::random () * 360.0f) * 0.0174532998f;
		glm::vec3 o = E (from)->burn_out;
		// (o x up)
		side.x = o.y;
		side.y = 0.0f - o.x;
		side.z = 0.0f;
		side = qbi::vlen (side) < 0.100000001f ? glm::vec3 (1.0f, 0.0f, 0.0f) : qbi::normalize (side);
		side2.x = (o.y * side.z) - (o.z * side.y);
		side2.y = (o.z * side.x) - (o.x * side.z);
		side2.z = (o.x * side.y) - (o.y * side.x);
		float pr = E (from)->burn_part > 0.0f ? 2.0f + (qbi::random () * 3.0f) : 5.0f + (qbi::random () * 6.0f);
		G->vr_burn_part = E (from)->burn_part;
		G->vr_burn_out = o;
		glm::vec3 v0 = E (from)->origin;
		v0 = v0 + (((side * qbi::cos (pa)) + (side2 * qbi::sin (pa))) * pr);
		qc::VR_Burn_AddFlame (xFire, v0 + ((glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::random ()) * 2.0f), 0.0f);
		G->vr_burn_part = 0.0f;
		G->vr_burn_out = glm::vec3 (0.0f, 0.0f, 0.0f);
		return;
	}
	float tries = 0.0f;
	while (frame.turn () && (tries < 3.0f))
	{
		float a = (qbi::random () * 360.0f) * 0.0174532998f;
		float r = 8.0f + (qbi::random () * 10.0f);
		glm::vec3 p = E (from)->origin;
		p.x = p.x + (qbi::cos (a) * r);
		p.y = p.y + (qbi::sin (a) * r);
		// (a piece's: on its top)
		t0 = E (v)->health > 0.0f;
		if (QI (t0))
		{
			t13 = QI (!qc::VR_CratePiece_Is (Ent (v)));
		}
		if (t0 && QF (t13))
		{
			// (fire climbs)
			p.z = p.z + ((qbi::random () * 16.0f) - 6.0f);
			t0 = E (v)->absmax.z - 4.0f;
			t13 = QI (E (v)->absmin.z);
			p.z = qbi::min_ (t0, qbi::max_ (QF (t13) + ((E (v)->absmax.z - E (v)->absmin.z) * 0.200000003f), p.z));
		}
		qc::VR_Burn_OnBody (Ent (v), p);
		if (G->vr_burn_onbody != 0.0f)
		{
			qc::VR_Burn_AddFlame (xFire, p, 0.0f);
			return;
		}
		tries = tries + 1.0f;
	}
}

// vr_burning.qc:558
void VR_Burn_Smoke (Ent xFire, float xLeft)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Smoke);
	float ternary;
	int v = E (xFire)->enemy.ofs ();
	if (v == G->world.ofs () || qc::VR_Burn_Wood (Ent (v)) || (float)((int)E (v)->flags & (int)qk::FL_CLIENT) ||
	    !((float)((int)E (v)->flags & (int)qk::FL_MONSTER) || E (v)->vr_corpse))
	{
		return;
	}
	bi::bodysmoulder (Ent (v), xLeft);
	if (xLeft > 0.0f)
	{
		ternary = G->time + xLeft;
	}
	else
	{
		ternary = 0.0f;
	}
	xFire.set (&qfields::burn_smoke_out, ternary);
}

// vr_burning.qc:579
float VR_Burn_CrackleCount ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_CrackleCount);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::vr_burn).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->burn_crackle > 0.0f)
		{
			n = n + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::vr_burn).ofs ();
	}
	G->vr_burn_crackles = n;
	return n;
}

// vr_burning.qc:595
void VR_Burn_CrackleSet (Ent xFire, float xVol)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_CrackleSet);
	if (xVol == E (xFire)->burn_crackle)
	{
		return;
	}
	int v = E (xFire)->enemy.ofs ();
	if (xVol > 0.0f)
	{
		qc::sound (Ent (v), qk::CHAN_BURN, qstr::ambience_fire1_wav, xVol, qk::ATTN_STATIC);
		if (E (xFire)->burn_crackle <= 0.0f)
		{
			G->vr_burn_crackles = G->vr_burn_crackles + 1.0f;
		}
	}
	else
	{
		qc::sound (Ent (v), qk::CHAN_BURN, qstr::misc_null_wav, 0.100000001f, qk::ATTN_STATIC);
		G->vr_burn_crackles = qbi::max_ (0.0f, G->vr_burn_crackles - 1.0f);
	}
	bi::dprint (bi::sprintf (qstr::burning_s_crackles_at_g_g, E (v)->classname.bits (), xVol, G->vr_burn_crackles));
	xFire.set (&qfields::burn_crackle, xVol);
}

// vr_burning.qc:623
void VR_Crackles_AfterLoad ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crackles_AfterLoad);
	float t1 = F (83883); // (read before written on a path: the VM's slot)
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (QCPP_SEQ (E (e)->classname, qstr::vr_flare))
		{
			// (the flare gun's flares burning: their hiss again)
			qc::VR_Flare_Hiss (Ent (e));
			n = n + 1.0f;
		}
		if (E (e)->wt_crackle != 0.0f)
		{
			Ent (e).set (&qfields::wt_crackle, 0.0f);
			qc::VR_WallTorch_Crackle (Ent (e), 1.0f);
			n = n + 1.0f;
		}
		int t0 = QI (QCPP_SEQ (E (e)->classname, qstr::vr_burn));
		if (t0)
		{
			t1 = E (e)->burn_crackle > 0.0f;
		}
		if (QF (t0) && t1)
		{
			Ent (e).set (&qfields::burn_crackle, 0.0f);
			Ent (e).set (&qfields::burn_crackle_next, 0.0f);
			n = n + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	G->vr_burn_crackles = 0.0f;
	bi::dprint (bi::sprintf (qstr::crackles_g_started_again_after_the, n));
}

// vr_burning.qc:652
void VR_Burn_Crackle (Ent xFire)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Crackle);
	if (G->time < E (xFire)->burn_crackle_next)
	{
		return;
	}
	QSETF (xFire, fld::burn_crackle_next, 263855, G->time + 0.25f);
	int v = E (xFire)->enemy.ofs ();
	float want = (float)((int)E (v)->flags & (int)qk::FL_CLIENT) != 0.0f
	                 ? 0.0f
	                 : qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_burn_sound)));
	float left = (E (xFire)->burn_end + qk::VR_BURN_FADE) - G->time;
	if (left < 0.75f)
	{
		want = want * 0.300000012f;
	}
	else if (left < 1.5f)
	{
		want = want * 0.600000024f;
	}
	if ((want > 0.0f) && (E (xFire)->burn_crackle <= 0.0f))
	{
		if (left < 1.5f)
		{
			// (its flames dying: it never starts now)
			return;
		}
		float most = qbi::cvar_hget (G->cvarh_vr_burn_sound_max);
		if ((G->vr_burn_crackles >= most) && (qc::VR_Burn_CrackleCount () >= most))
		{
			// (as many crackle as may: it burns silent for now)
			return;
		}
	}
	qc::VR_Burn_CrackleSet (xFire, want);
}

// vr_burning.qc:686
void VR_Burn_Out (Ent xFire, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Out);
	int v = E (xFire)->enemy.ofs ();
	qc::VR_Burn_CrackleSet (xFire, 0.0f);
	if (E (xFire)->burn_smoke_out != 0.0f)
	{
		qc::VR_Burn_Smoke (xFire, 0.0f);
	}
	int fl = E (xFire)->burn_flames.ofs ();
	while (frame.turn () && (fl != G->world.ofs ()))
	{
		int n = E (fl)->burn_next.ofs ();
		bi::remove (Ent (fl));
		fl = n;
	}
	xFire.set (&qfields::burn_flames, G->world);
	if (E (v)->burn_fire == xFire)
	{
		Ent (v).set (&qfields::burn_fire, G->world);
	}
	bi::dprint (bi::sprintf (qstr::burning_s_out_s_nl, E (v)->classname.bits (), xWhy));
	bi::remove (xFire);
}

// vr_burning.qc:718
void VR_Burn_Blast (Ent e, Ent xInflictor, Ent xAttacker, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Blast);
	float share = qbi::cvar_hget (G->cvarh_vr_burn_blast);
	float t0 = (share <= 0.0f) || (E (e)->burn_fire != G->world);
	int t1 = QI (e == xInflictor);
	if (t0 || QF (t1) || !qc::VR_Burn_Can (e))
	{
		return;
	}
	glm::vec3 mid = (E (e)->absmin + E (e)->absmax) * 0.5f;
	if (qbi::vlen (mid - E (xInflictor)->origin) > (share * (xDamage + 40.0f)))
	{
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
		return;
	}
	bi::traceline (E (xInflictor)->origin, mid, 1.0f, G->world);
	if (G->trace_fraction < 1.0f || !qc::blastTraceClear (xInflictor, e, xDamage))
	{
		return;
	}
	bi::dprint (
	    bi::sprintf (qstr::burning_s_set_on_fire_by, E (e)->classname.bits (), qbi::vlen (mid - E (xInflictor)->origin)));
	G->vr_burn_blasted = G->vr_burn_blasted + 1.0f;
	G->vr_burn_blast_last = e;
	qc::VR_Burn_Ignite (e, xAttacker, mid, mid - E (xInflictor)->origin, qk::VR_BURN_TOUCH);
}

// vr_burning.qc:747
float VR_Burn_CatchRoll (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_CatchRoll);
	// if(!VR_Mat_Has(e, VR_MATP_BLEEDS))
	if (!QI (qc::VR_Mat_Has (e, 4.0f)))
	{
		return 1.0f;
	}
	return float (qbi::random () < qbi::cvar_hget (G->cvarh_vr_burn_flesh_catch));
}

// vr_burning.qc:756
void VR_Burn_CrateCatch (Ent xFire)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_CrateCatch);
	int t7 = I (83883); // (read before written on a path: the VM's slot)
	glm::vec3 at;
	int v = E (xFire)->enemy.ofs ();
	if (qbi::cvar_hget (G->cvarh_vr_burn_crate_spread) <= 0.0f)
	{
		return;
	}
	float vpiece = qc::VR_CratePiece_Is (Ent (v));
	glm::vec3 mid = (E (v)->absmin + E (v)->absmax) * 0.5f;
	RadiusList inRange (mid, 128.0f);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		if (!(vpiece != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_CratePiece_Is (Ent (e));
		}
		float gap = qbi::max_ (0.0f,
		                       qbi::cvar_hget (
		                           vpiece || F (OFS_RETURN) ? G->cvarh_vr_burn_piece_gap : G->cvarh_vr_burn_crate_gap));
		bool t0 = e != v;
		if (t0)
		{
			t7 = QI (E (e)->burn_fire == G->world);
		}
		t0 = ((t0 && QF (t7)) && qc::VR_Burn_Can (Ent (e))) && qc::VR_Burn_CatchRoll (Ent (e));
		if (t0)
		{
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
			t7 = QI (E (e)->absmin.z <= (E (v)->absmax.z + gap));
		}
		t0 = t0 && QF (t7);
		if (t0)
		{
			t7 = QI (E (e)->absmax.z >= (E (v)->absmin.z - gap));
		}
		if (t0 && QF (t7))
		{
			at.x = qbi::min_ (E (e)->absmax.x, qbi::max_ (E (e)->absmin.x, mid.x));
			at.y = qbi::min_ (E (e)->absmax.y, qbi::max_ (E (e)->absmin.y, mid.y));
			at.z = qbi::min_ (E (e)->absmax.z, qbi::max_ (E (e)->absmin.z, mid.z));
			qc::VR_Burn_Ignite (Ent (e), E (xFire)->owner, at, at - mid, qk::VR_BURN_SPREAD);
		}
		e = inRange.next ();
	}
}

// vr_burning.qc:787
void VR_Burn_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Think);
	float t92;
	float t0;
	glm::vec3 jit;
	int v = E (G->self)->enemy.ofs ();
	if ((v == G->world.ofs ()) || (E (v)->burn_fire != G->self) || !E (v)->modelindex ||
	    (E (v)->modelindex != E (G->self)->burn_model) || E (v)->vr_gib)
	{
		// (no body left to smoke)
		game::self ().set (&qfields::burn_smoke_out, 0.0f);
		qc::VR_Burn_Out (G->self, qstr::gone_or_gibbed);
		return;
	}
	if ((qc::VR_Wound_Level (Ent (v)) >= 2.0f) && (G->vr_wound_liquid != qk::CONTENT_LAVA))
	{
		bi::particle2 ((E (v)->absmin + E (v)->absmax) * 0.5f,
		               glm::vec3 (0.0f, 0.0f, 30.0f),
		               qk::QVR_PARTICLE_PRESET_BIGSMOKE,
		               6.0f);
		if (E (G->self)->burn_smoke_out != 0.0f)
		{
			// (doused: it stops smoking)
			qc::VR_Burn_Smoke (G->self, -1.0f);
		}
		qc::VR_Burn_Out (G->self, qstr::in_a_liquid);
		return;
	}
	float dead = E (v)->health <= 0.0f;
	if (dead && !E (G->self)->burn_dead)
	{
		if ((!qbi::cvar_hget (G->cvarh_vr_burn_corpses) || !(float)((int)E (v)->flags & (int)qk::FL_MONSTER)) ||
		    qc::VR_Burn_Fireproof (Ent (v)))
		{
			qc::VR_Burn_Out (G->self, qstr::died);
			return;
		}
		game::self ().set (&qfields::burn_end,
		                   qbi::max_ (E (G->self)->burn_end, G->time + qbi::cvar_hget (G->cvarh_vr_burn_corpse_time)));
		game::self ().set (&qfields::burn_fit_next, 0.0f);
		bi::dprint (bi::sprintf (qstr::burning_s_died_burning_burns_as, E (v)->classname.bits (), E (G->self)->burn_end));
	}
	float crate = qc::VR_Crate_Is (Ent (v));
	if (((crate && (crate != 0.0f) && (G->time >= E (G->self)->burn_end)) && E (v)->takedamage) &&
	    qbi::cvar_hget (G->cvarh_vr_burn_crate_break))
	{
		glm::vec3 mid = (E (v)->absmin + E (v)->absmax) * 0.5f;
		bi::particle2 (mid, glm::vec3 (0.0f, 0.0f, 60.0f), qk::QVR_PARTICLE_PRESET_LAVASPIKE, 24.0f);
		bi::particle2 (mid, glm::vec3 (0.0f, 0.0f, 30.0f), qk::QVR_PARTICLE_PRESET_BIGSMOKE, 8.0f);
		bi::dprint (bi::sprintf (qstr::burning_s_burnt_through_it_breaks, E (v)->classname.bits ()));
		int fire = G->self.ofs ();
		qc::VR_Burn_Out (Ent (fire), qstr::broke);
		// (its pieces charred: VR_Burn_NewPiece)
		Ent (v).set (&qfields::vr_burnt_through, 1.0f);
		// (as from nowhere: its pieces fall where they are)
		qc::T_Damage (Ent (v), G->world, G->world, E (v)->health + 1000.0f);
		return;
	}
	float piece = qc::VR_CratePiece_Is (Ent (v));
	if (piece && !E (v)->vr_charred && (G->time >= E (G->self)->burn_char_at))
	{
		// half burnt: charred under its flames (it burns no more once out)
		Ent (v).set (&qfields::skin, qk::VR_PIECE_SKIN_CHARRED);
		Ent (v).set (&qfields::vr_charred, 1.0f);
		bi::dprint (bi::sprintf (qstr::burning_s_charred_nl, E (v)->classname.bits ()));
	}
	if (piece && (G->time >= E (G->self)->burn_end))
	{
		int pfire = G->self.ofs ();
		qc::VR_Burn_Out (Ent (pfire), qstr::burnt_away);
		qc::VR_CratePiece_BurnAway (Ent (v));
		return;
	}
	float wood = crate || piece;
	if (G->time >= (E (G->self)->burn_end + qk::VR_BURN_FADE))
	{
		qc::VR_Burn_Out (G->self, qstr::burnt_out);
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
	qc::VR_Burn_Crackle (G->self);
	if ((E (G->self)->burn_end + qk::VR_BURN_FADE) > (E (G->self)->burn_smoke_out + 0.5f))
	{
		// (lit, or burning on longer)
		qc::VR_Burn_Smoke (G->self, (E (G->self)->burn_end + qk::VR_BURN_FADE) - G->time);
	}
	float client = (float)((int)E (v)->flags & (int)qk::FL_CLIENT);
	float fit = !wood && (client || (G->time >= E (G->self)->burn_fit_next) || (dead != E (G->self)->burn_dead));
	game::self ().set (&qfields::burn_dead, dead);
	if (fit != 0.0f)
	{
		game::self ().set (&qfields::burn_fit_next, G->time + (dead != 0.0f ? 0.150000006f : 0.25f));
	}
	float fade = qbi::min_ (1.0f,
	                        qbi::max_ (0.0f, ((E (G->self)->burn_end + qk::VR_BURN_FADE) - G->time) / qk::VR_BURN_FADE));
	int fl = E (G->self)->burn_flames.ofs ();
	while (frame.turn () && (fl != G->world.ofs ()))
	{
		glm::vec3 p = qc::VR_Burn_FlameAt (Ent (v), Ent (fl));
		t0 = fit && client;
		if (QI (t0))
		{
			t92 = qc::VR_Burn_OnYourBody (Ent (v), p);
		}
		if (t0 && t92)
		{
			p = G->vr_burn_yat;
			Ent (fl).set (&qfields::burn_part, G->vr_burn_ypart);
			Ent (fl).set (&qfields::burn_out, G->vr_burn_yout);
			Ent (fl).set (&qfields::burn_bone, 0.0f);
			Ent (fl).set (&qfields::burn_off,
			              E (fl)->burn_part > 0.0f ? qc::VR_Burn_ToHand (Ent (v), E (fl)->burn_part, p)
			                                       : qc::VR_Burn_ToLocal (Ent (v), p));
		}
		else
		{
			if (fit && !(client && qvne (E (fl)->burn_out, glm::vec3 (0.0f, 0.0f, 0.0f))))
			{
				glm::vec3 q = qc::VR_Burn_OnBody (Ent (v), p);
				if (G->vr_burn_onbody != 0.0f)
				{
					p = q;
					qc::VR_Burn_Anchor (Ent (v), Ent (fl), p);
				}
			}
		}
		bi::setorigin (Ent (fl), p);
		float grow = qbi::min_ (1.0f, 0.300000012f + ((0.699999988f * (G->time - E (fl)->burn_born)) / qk::VR_BURN_GROW));
		Ent (fl).set (&qfields::scale, E (fl)->burn_size * qbi::min_ (grow, fade));
		fl = E (fl)->burn_next.ofs ();
	}
	if (G->time >= E (G->self)->burn_end)
	{
		// (shrinking away: no more spreading or damage)
		return;
	}
	// (anything burning: VR_Burn_CrateCatch)
	if (G->time >= E (G->self)->burn_catch_next)
	{
		game::self ().set (&qfields::burn_catch_next, G->time + 0.5f);
		qc::VR_Burn_CrateCatch (G->self);
	}
	if (G->time >= E (G->self)->burn_spread_next)
	{
		game::self ().set (&qfields::burn_spread_next,
		                   G->time + qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_burn_spread)));
		float most = qbi::cvar_hget (
		    crate != 0.0f ? G->cvarh_vr_burn_crate_flames
		                  : (piece != 0.0f ? G->cvarh_vr_burn_piece_flames : G->cvarh_vr_burn_flames));
		if (E (G->self)->burn_count < qbi::min_ (most, qbi::cvar_hget (G->cvarh_vr_burn_flames_max)))
		{
			qc::VR_Burn_Spread (G->self);
		}
	}
	if (G->time < E (G->self)->burn_tick)
	{
		return;
	}
	game::self ().set (&qfields::burn_tick, G->time + qk::VR_BURN_TICK);
	float dmg = qbi::cvar_hget (G->cvarh_vr_burn_damage) * qk::VR_BURN_TICK;
	if (dead != 0.0f)
	{
		dmg = dmg * qbi::cvar_hget (G->cvarh_vr_burn_corpse_damage);
	}
	if (wood != 0.0f)
	{
		// (it burns through: it breaks or burns away at its time's end)
		dmg = 0.0f;
	}
	t0 = (float)((int)E (v)->flags & (int)qk::FL_CLIENT);
	if (t0 && (t0 != 0.0f) && (E (v)->waterlevel > 0.0f) && (E (v)->watertype == qk::CONTENT_LAVA))
	{
		// (a player in lava: the lava's own damage alone, client.qc's WaterMove; it burns on once out)
		dmg = 0.0f;
	}
	fl = E (G->self)->burn_flames.ofs ();
	while (frame.turn () && (fl != G->world.ofs ()))
	{
		// embers
		bi::particle2 (E (fl)->origin, glm::vec3 (0.0f, 0.0f, 40.0f), qk::QVR_PARTICLE_PRESET_LAVASPIKE, 2.0f);
		// (the burns spread round it, tick by tick)
		jit.x = qc::crandom () * 3.0f;
		jit.y = qc::crandom () * 3.0f;
		jit.z = qc::crandom () * 3.0f;
		G->vr_burn_scorch_out = E (fl)->burn_out;
		// (wider as it burns on)
		qc::VR_Burn_Scorch (Ent (v), E (fl)->origin + jit, qbi::min_ (60.0f, 16.0f + (4.0f * (G->time - E (fl)->burn_born))));
		G->vr_burn_scorch_out = glm::vec3 (0.0f, 0.0f, 0.0f);
		fl = E (fl)->burn_next.ofs ();
	}
	bi::particle2 (E (E (G->self)->burn_flames)->origin, glm::vec3 (0.0f, 0.0f, 20.0f), qk::QVR_PARTICLE_PRESET_SMOKE, 2.0f);
	// AD support: AD's burning on you (its debuff, merged): AD's damage (vr_ad_player.qc)
	if (qc::AD_BurnHurt (G->self, Ent (v)) != 0.0f)
	{
		return;
	}
	if ((dmg > 0.0f) && E (v)->takedamage)
	{
		bi::dprint (
		    bi::sprintf (qstr::burning_s_burns_for_g_g, E (v)->classname.bits (), dmg, E (G->self)->burn_count, E (v)->health));
		// (fire burns it: its own scorches, no blood sprayed)
		qc::VR_Hit_BeginBloodless (E (E (G->self)->burn_flames)->origin, glm::vec3 (0.0f, 0.0f, -1.0f));
		// (vr_debug_shots logs it: "by vr_burn")
		qc::T_Damage (Ent (v), G->self, Ent (QI (E (G->self)->owner.bits ())), dmg);
		qc::VR_Hit_End ();
	}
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
	if (!qc::VR_Burn_Can (xVictim) || ((xVictim == xAttacker) && !qc::VR_SelfShot_Live (xVictim)))
	{
		return;
	}
	float crate = qc::VR_Crate_Is (xVictim);
	float wood = qc::VR_Burn_Wood (xVictim);
	float dead = E (xVictim)->health <= 0.0f;
	float len = qbi::cvar_hget (dead != 0.0f ? G->cvarh_vr_burn_corpse_time : G->cvarh_vr_burn_time);
	if (wood != 0.0f)
	{
		len = qbi::cvar_hget (crate != 0.0f ? G->cvarh_vr_burn_crate_time : G->cvarh_vr_burn_piece_time);
	}
	if (G->vr_burn_len > 0.0f)
	{
		len = G->vr_burn_len;
	}
	if ((len <= 0.0f) || (((!dead) && !wood) && qbi::cvar_hget (G->cvarh_vr_burn_damage) <= 0.0f))
	{
		return;
	}
	if (qveq (xDir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		xDir = glm::vec3 (0.0f, 0.0f, -1.0f);
	}
	float t1 = !dead;
	if ((xHow == qk::VR_BURN_BLOW) && t1)
	{
		// scorched where the head struck (wood: no wound)
		bi::woundevent (xVictim, xAt, qbi::normalize (xDir), qk::QVR_WOUND_BURN, 14.0f, wood);
	}
	int f = E (xVictim)->burn_fire.ofs ();
	float t0 = f == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = QCPP_SNE (E (f)->classname, qstr::vr_burn);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (f)->enemy != xVictim;
	}
	float fresh = t0 || t1;
	if (fresh != 0.0f)
	{
		f = bi::spawn ().ofs ();
		Ent (f).set (&qfields::classname, qstr::vr_burn);
		// (sysdmg: what its ticks are: VR_Hit_InflictorFlags)
		Ent (f).set (&qfields::vr_dmgflags, (float)(dmgf::fire | dmgf::dot | dmgf::noImpulse | dmgf::bloodless));
		Ent (f).set (&qfields::enemy, xVictim);
		Ent (f).set (&qfields::movetype, qk::MOVETYPE_NONE);
		Ent (f).set (&qfields::solid, qk::SOLID_NOT);
		Ent (f).set (&qfields::burn_model, E (xVictim)->modelindex);
		Ent (f).set (&qfields::burn_dead, dead);
		Ent (f).set (&qfields::burn_tick, G->time + qk::VR_BURN_TICK);
		Ent (f).set (&qfields::burn_spread_next,
		             G->time + qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_burn_spread)));
		// (a body's: from its first half second)
		Ent (f).set (&qfields::burn_catch_next,
		             G->time + (wood != 0.0f ? qbi::cvar_hget (G->cvarh_vr_burn_crate_spread) : 0.5f));
		Ent (f).set (&qfields::think, game::Fn (fnum::VR_Burn_Think));
		Ent (f).set (&qfields::nextthink, G->time);
		// (the whoosh first)
		Ent (f).set (&qfields::burn_crackle_next, G->time + 0.300000012f);
		bi::setorigin (Ent (f), E (xVictim)->origin);
		xVictim.set (&qfields::burn_fire, Ent (f));
		Ent (f).set (&qfields::burn_char_at, G->time + (len * 0.5f));
		if (xHow != qk::VR_BURN_SCATTER)
		{
			qc::sound (xVictim, qk::CHAN_AUTO, qstr::vr_torch_light_wav, 0.600000024f, qk::ATTN_NORM);
		}
		qc::VR_Burn_AddFlame (Ent (f), xAt, 1.0f);
		xVictim.set (&qfields::burn_add_next, G->time + qk::VR_BURN_ADD_GAP);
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
			// (hits on one spot: flames side by side)
			xAt.x = xAt.x + (qc::crandom () * 5.0f);
			xAt.y = xAt.y + (qc::crandom () * 5.0f);
			qc::VR_Burn_AddFlame (Ent (f), xAt, 0.0f);
			xVictim.set (&qfields::burn_add_next, G->time + qk::VR_BURN_ADD_GAP);
		}
	}
	Ent (f).set (&qfields::owner, xAttacker);
	xVictim.set (&qfields::burn_lit, G->time);
	if ((!wood) || fresh)
	{
		// (never longer than one lighting's time from the last; wood's: its first)
		Ent (f).set (&qfields::burn_end, qbi::max_ (E (f)->burn_end, G->time + len));
	}
	int how = qstr::a_missile.id ();
	if (xHow == qk::VR_BURN_BLOW)
	{
		how = qstr::a_blow.id ();
	}
	else if (xHow == qk::VR_BURN_TOUCH)
	{
		how = qstr::a_touch.id ();
	}
	else if (xHow == qk::VR_BURN_SPREAD)
	{
		how = qstr::burning_wood.id ();
	}
	else if (xHow == qk::VR_BURN_SCATTER)
	{
		how = qstr::its_crate_broke_burning.id ();
	}
	else if (xHow == qk::VR_BURN_LAVA)
	{
		how = qstr::lava.id ();
	}
	bi::dprint (bi::sprintf (qstr::burning_s_lit_s_by_s,
	                         E (xVictim)->classname.bits (),
	                         how,
	                         E (xAttacker)->classname.bits (),
	                         E (f)->burn_end,
	                         E (f)->burn_count));
}

// vr_burning.qc:1064
float VR_Burn_JustLit (Ent xPiece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_JustLit);
	return (E (xPiece)->burn_lit == G->time) && (E (xPiece)->burn_fire != G->world);
}

// vr_burning.qc:1072
void VR_Burn_NewPiece (Ent xCrate, Ent xPiece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_NewPiece);
	float t0 = E (xCrate)->vr_burnt_through;
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_burn_crate_char);
	}
	if (t0 && F (OFS_RETURN))
	{
		xPiece.set (&qfields::skin, qk::VR_PIECE_SKIN_CHARRED);
		xPiece.set (&qfields::vr_charred, 1.0f);
		return;
	}
	int f = E (xCrate)->burn_fire.ofs ();
	if (((f != G->world.ofs ()) && QCPP_SEQ (E (f)->classname, qstr::vr_burn)) && E (f)->enemy == xCrate)
	{
		qc::VR_Burn_Ignite (xPiece,
		                    E (f)->owner,
		                    ((E (xPiece)->absmin + E (xPiece)->absmax) * 0.5f) + glm::vec3 (0.0f, 0.0f, 4.0f),
		                    glm::vec3 (0.0f, 0.0f, -1.0f),
		                    qk::VR_BURN_SCATTER);
	}
}

// vr_burning.qc:1089
float VR_Burn_IsSource (Ent xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_IsSource);
	if (xThing == G->world)
	{
		return 0.0f;
	}
	return ((qc::VR_WallTorch_IsTorch (xThing) && (E (xThing)->wt_state == 1.0f)) && E (xThing)->wt_fire > 0.0f) ||
	       qc::VR_HotBlade_ThingHot (xThing);
}

// vr_burning.qc:1100
float VR_Burn_FromThing (Ent xVictim, Ent xThing, Ent xBy, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_FromThing);
	if (!QI (qc::VR_Burn_IsSource (xThing)))
	{
		return 0.0f;
	}
	qc::VR_Burn_Ignite (xVictim, xBy, xAt, xDir, qk::VR_BURN_BLOW);
	return 1.0f;
}

// vr_burning.qc:1112
float VR_Burn_PieceStruck (Ent xPlayer, float xHand, Ent xPiece)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_PieceStruck);
	int t = qc::VR_Carry_Held (xPlayer, xHand).ofs ();
	if (!qc::VR_Burn_IsSource (Ent (t)) || !qc::VR_Burn_Can (xPiece))
	{
		return 0.0f;
	}
	glm::vec3 v3 = (E (xPiece)->absmin + E (xPiece)->absmax) * 0.5f;
	qc::VR_Burn_FromThing (xPiece,
	                       Ent (t),
	                       xPlayer,
	                       v3,
	                       (E (xPlayer)->handvel * float (xHand != qk::cVR_OffHand)) +
	                           (E (xPlayer)->offhandvel * float (xHand == qk::cVR_OffHand)));
	return E (xPiece)->burn_fire != G->world;
}

// vr_burning.qc:1125
void VR_Burn_LavaNail (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_LavaNail);
	// if(cvar_hget(cvarh_vr_burn_lava_nails) && (self.owner.flags & (FL_CLIENT | FL_MONSTER)))
	float t0 = qbi::cvar_hget (G->cvarh_vr_burn_lava_nails);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (self->owner)->flags & (int)40.0f);
	}
	if (t0 && t1)
	{
		qc::VR_Burn_Ignite (G->other, self->owner, self->origin, self->velocity, qk::VR_BURN_NAIL);
	}
}

// vr_burning.qc:1134
float VR_Burn_Touches (Ent e, glm::vec3 xHead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Touches);
	float r = 8.0f;
	if (((xHead.x < (E (e)->absmin.x - r)) || (xHead.x > (E (e)->absmax.x + r)) || (xHead.y < (E (e)->absmin.y - r)) ||
	     (xHead.y > (E (e)->absmax.y + r)) || (xHead.z < (E (e)->absmin.z - r))) ||
	    xHead.z > (E (e)->absmax.z + r))
	{
		return 0.0f;
	}
	if (qc::VR_Burn_Wood (e) != 0.0f)
	{
		glm::vec3 l = qc::VR_Burn_ToLocal (e, xHead);
		glm::vec3 lo = bi::modelbounds (e, 0.0f) - (glm::vec3 (1.0f, 1.0f, 1.0f) * r);
		glm::vec3 hi = bi::modelbounds (e, 1.0f) + (glm::vec3 (1.0f, 1.0f, 1.0f) * r);
		return (l.x >= lo.x) && (l.x <= hi.x) && (l.y >= lo.y) && (l.y <= hi.y) && (l.z >= lo.z) && (l.z <= hi.z);
	}
	float f = bi::hitmodel_any (e, xHead, xHead + glm::vec3 (0.0f, 0.0f, 1.0f), r);
	return (f >= 0.0f) || (f == -2.0f);
}

// vr_burning.qc:1156
void VR_Burn_TorchTouch (Ent t, glm::vec3 xHead, Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_TorchTouch);
	float t90;
	if (!QI (qbi::cvar_hget (G->cvarh_vr_burn_touch)))
	{
		return;
	}
	RadiusList inRange (xHead, 96.0f);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		float t1 = e != t.ofs ();
		float t0 = ((e != xBy.ofs ()) && t1 && (E (e)->burn_add_next <= G->time)) && qc::VR_Burn_Can (Ent (e));
		if (QI (t0))
		{
			t90 = qc::VR_Burn_Touches (Ent (e), xHead);
		}
		if (t0 && t90)
		{
			qc::VR_Burn_Ignite (Ent (e), Ent (xBy == G->world ? t.ofs () : xBy.ofs ()), xHead, E (t)->velocity, qk::VR_BURN_TOUCH);
		}
		e = inRange.next ();
	}
}

// vr_burning.qc:1188
void VR_Burn_OnYou (Ent t, float dt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_OnYou);
	int p = E (t)->carry_player.ofs ();
	float hand = -1.0f;
	if ((p != G->world.ofs ()) && (E (t)->wt_fire > 0.0f) && (E (p)->health > 0.0f))
	{
		if (qc::VR_Carry_Held (Ent (p), qk::cVR_MainHand) == t)
		{
			hand = qk::cVR_MainHand;
		}
		else
		{
			if (qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand) == t)
			{
				hand = qk::cVR_OffHand;
			}
		}
	}
	float selfOn = qbi::cvar_hget (G->cvarh_vr_burn_self);
	float dropOn = qbi::cvar_hget (G->cvarh_vr_burn_drop);
	if (hand < 0.0f || ((!selfOn) && (!dropOn)))
	{
		t.set (&qfields::wt_burn_on, 0.0f);
		t.set (&qfields::wt_drop_on, 0.0f);
		return;
	}
	float got = bi::torchflametouch (t);
	// (blades: the other hand's blade in the torch's flame, that hand not: it is spared; bit 2 the other hand)
	got = guardHands (Ent (p), got, hand == qk::cVR_MainHand ? 2 : 0, hand == qk::cVR_MainHand ? 0 : 2);
	// (the deepest contact's bit, but the holding hand's)
	float deep = qbi::floor (got / 256.0f);
	float parts = got - (deep * 256.0f);
	glm::vec3 at = G->trace_endpos;
	glm::vec3 out = G->trace_plane_normal;
	float other = hand == qk::cVR_MainHand ? qk::cVR_OffHand : qk::cVR_MainHand;
	float onYou = selfOn && (float)((int)parts & (int)qk::VR_BURN_ON_YOU);
	glm::vec3 headAt = qc::VR_WallTorch_Head (t);
	glm::vec3 handAt = (E (p)->handpos * float (hand != qk::cVR_OffHand)) +
	                   (E (p)->offhandpos * float (hand == qk::cVR_OffHand));
	float upsideDown = headAt.z < (handAt.z - 2.0f);
	float onHand = (dropOn && (float)((int)parts & (int)1.0f)) && upsideDown;
	t.set (&qfields::wt_burn_on,
	       onYou != 0.0f ? E (t)->wt_burn_on + dt : qbi::max_ (0.0f, E (t)->wt_burn_on - (2.0f * dt)));
	t.set (&qfields::wt_drop_on,
	       onHand != 0.0f ? E (t)->wt_drop_on + dt : qbi::max_ (0.0f, E (t)->wt_drop_on - (2.0f * dt)));
	float buzz = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_burn_self_haptic));
	const SelfScope selfScope {Ent (p)};
	if (onYou != 0.0f)
	{
		float need = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_burn_self_time));
		float side = (float)((int)deep & (int)qk::VR_BURN_ON_OTHER) != 0.0f ? other : hand;
		if (E (t)->wt_burn_on >= need)
		{
			// vr_burn_part = (deep & (VR_BURN_ON_OTHER | VR_BURN_ON_HOLD)) ? side + 1 : 0;
			G->vr_burn_part = (float)((int)deep & (int)15.0f) != 0.0f ? side + 1.0f : 0.0f;
			glm::vec3 ternary_77533 = qveq (out, glm::vec3 (0.0f, 0.0f, 0.0f)) ? glm::vec3 (0.0f, 0.0f, 1.0f) : out;
			G->vr_burn_out = ternary_77533;
			bi::dprint (bi::sprintf (qstr::burning_your_torch_s_flame_on, parts, deep, at, E (t)->wt_burn_on));
			qc::VR_Burn_Ignite (Ent (p), t, at, G->vr_burn_out * -1.0f, qk::VR_BURN_TOUCH);
			G->vr_burn_part = 0.0f;
			G->vr_burn_out = glm::vec3 (0.0f, 0.0f, 0.0f);
			// (kept on you, it keeps you burning)
			t.set (&qfields::wt_burn_on, need);
		}
		else if ((buzz > 0.0f) && E (p)->ishuman)
		{
			float k = need > 0.0f ? E (t)->wt_burn_on / need : 1.0f;
			float amp = qbi::min_ (1.0f, (0.200000003f + (0.600000024f * k)) * buzz);
			bi::dprint (bi::sprintf (qstr::burning_your_torch_s_flame_on_2, parts, k));
			bi::haptic (side, 0.0f, 0.100000001f, 90.0f + (160.0f * k), amp);
			if ((float)((int)deep & (int)48.0f) != 0.0f)
			{
				bi::haptic (other, 0.0f, 0.100000001f, 90.0f + (160.0f * k), amp);
			}
		}
	}
	if (onHand != 0.0f)
	{
		float needD = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_burn_drop_time));
		if (E (t)->wt_drop_on >= needD)
		{
			glm::vec3 hp = (E (p)->handpos * float (hand != qk::cVR_OffHand)) +
			               (E (p)->offhandpos * float (hand == qk::cVR_OffHand));
			bi::dprint (bi::sprintf (qstr::burning_the_torch_held_upside_down, hand, E (t)->wt_drop_on));
			// a burn on the hand, from below
			bi::woundevent (Ent (p), hp - glm::vec3 (0.0f, 0.0f, 6.0f), glm::vec3 (0.0f, 0.0f, 1.0f), qk::QVR_WOUND_BURN, 30.0f, 1.0f);
			int ternary_77543 = qbi::random () < 0.5f ? qstr::player_lburn1_wav.id () : qstr::player_lburn2_wav.id ();
			qc::sound (Ent (p), qk::CHAN_VOICE, Str (ternary_77543), 0.699999988f, qk::ATTN_NORM);
			if (E (p)->ishuman != 0.0f)
			{
				bi::haptic (hand, 0.0f, 0.25f, 220.0f, 1.0f);
			}
			t.set (&qfields::wt_drop_on, 0.0f);
			t.set (&qfields::wt_burn_on, 0.0f);
			qc::VR_Carry_Release (hand, t);
		}
		else if ((buzz > 0.0f) && E (p)->ishuman)
		{
			float kd = needD > 0.0f ? E (t)->wt_drop_on / needD : 1.0f;
			bi::dprint (bi::sprintf (qstr::burning_the_torch_held_upside_down_2, kd));
			bi::haptic (hand,
			            0.0f,
			            0.100000001f,
			            90.0f + (160.0f * kd),
			            qbi::min_ (1.0f, (0.200000003f + (0.600000024f * kd)) * buzz));
		}
	}
}

// vr_burning.qc:1296
float VR_Burn_MapBody (Ent p, glm::vec3 a, glm::vec3 b, float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_MapBody);
	glm::vec3 at;
	glm::vec3 fire = (a + b) * 0.5f;
	at.x = qbi::max_ (E (p)->absmin.x, qbi::min_ (fire.x, E (p)->absmax.x));
	at.y = qbi::max_ (E (p)->absmin.y, qbi::min_ (fire.y, E (p)->absmax.y));
	at.z = qbi::max_ (E (p)->absmin.z, qbi::min_ (fire.z, E (p)->absmax.z));
	fire.z = qbi::max_ (a.z, qbi::min_ (at.z, b.z));
	if (qbi::vlen (fire - at) > r)
	{
		return 0.0f;
	}
	G->trace_endpos = at;
	G->trace_plane_normal = qbi::normalize (fire - ((E (p)->absmin + E (p)->absmax) * 0.5f));
	return 4112.0f;
}

// vr_burning.qc:1313
void VR_Burn_MapContact (Ent p, Ent source, glm::vec3 o, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_MapContact);
	if (qbi::vlen (o - E (p)->origin) > 160.0f)
	{
		return;
	}
	glm::vec3 a = o + glm::vec3 (0.0f, 0.0f, 1.0f);
	glm::vec3 b = o + glm::vec3 (0.0f, 0.0f, 16.0f);
	// wall torch: same hot lower flame as its upright portable version
	float r = 2.20000005f;
	if (kind != 2.0f)
	{
		a = o;
		b = o + (kind == 1.0f ? glm::vec3 (0.0f, 0.0f, 32.0f) : glm::vec3 (0.0f, 0.0f, 12.0f));
		r = kind == 1.0f ? 6.5f : 3.0f;
	}
	float got = qbi::cvar_hget (G->cvarh_vr_burn_touch) != 0.0f ? bi::mapflametouch (p, a, b, r, 48.0f) : 0.0f;
	if (!got && qbi::cvar_hget (G->cvarh_vr_burn_touch))
	{
		got = qc::VR_Burn_MapBody (p, a, b, r);
	}
	if (!got && qbi::cvar_hget (G->cvarh_vr_burn_self))
	{
		got = bi::mapflametouch (p, a, b, r, 15.0f);
	}
	got = guardHands (p, got, 1, 2); // (blades: a hand whose blade is in the flame, the hand itself not, is spared)
	float deep = qbi::floor (got / 256.0f);
	if (!QI (got))
	{
		return;
	}
	if ((!G->vr_map_got) || (float)((int)deep & (int)48.0f))
	{
		G->vr_map_got = got;
		G->vr_map_at = G->trace_endpos;
		G->vr_map_out = G->trace_plane_normal;
		G->vr_map_source = source;
	}
}

// vr_burning.qc:1352
void VR_Burn_MapFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_MapFrame);
	float ternary, t1;
	// (any fire in the map: looked up once per frame, for the first player that needs it)
	float anyFire = -1.0f;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		float t0 = E (p)->ishuman;
		if (t0 && (t0 != 0.0f) && (E (p)->health > 0.0f) && (E (p)->burn_fire != G->world))
		{
			// (burning: its flames are fitted to the body's shapes, VR_Burn_OnYourBody)
			bi::mapflametouch (Ent (p), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), -1.0f, 63.0f);
		}
		else
		{
			t0 = E (p)->ishuman;
			t1 = (t0 != 0.0f) && (E (p)->health > 0.0f);
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = qbi::cvar_hget (G->cvarh_vr_burn_self);
				if (!(t1 != 0.0f))
				{
					F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_burn_touch);
				}
				t1 = t1 || F (OFS_RETURN);
			}
			if (t0 && t1)
			{
				if (anyFire < 0.0f)
				{
					t0 = G->vr_fire_spots > 0.0f;
					if (!QI (t0))
					{
						t1 = bi::find (G->world, fld::classname, qstr::light_torch_small_walltorch).ofs () !=
						     G->world.ofs ();
					}
					t0 = t0 || t1;
					if (!QI (t0))
					{
						bi::findflags (G->world, fld::vr_flameprop, 3.0f);
						t1 = I (OFS_RETURN) != G->world.ofs ();
					}
					anyFire = t0 || t1;
				}
				if (anyFire != 0.0f)
				{
					// keep the body's shapes through the 0.1 s polling gap
					bi::mapflametouch (Ent (p), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), -1.0f, 63.0f);
				}
			}
		}
		if (!E (p)->ishuman || (G->time < E (p)->burn_map_next))
		{
		}
		else
		{
			if (E (p)->burn_map_last > 0.0f)
			{
				F (OFS_RETURN) = qbi::max_ (0.0f, G->time - E (p)->burn_map_last);
				ternary = qbi::min_ (0.5f, F (OFS_RETURN));
			}
			else
			{
				ternary = 0.0f;
			}
			float dt = ternary;
			Ent (p).set (&qfields::burn_map_last, G->time);
			t1 = QF (QCPP_ADDRESS (p, fld::burn_map_next, 265570));
			QCPP_STOREP (QI (t1), QI (G->time + 0.100000001f));
			t0 = E (p)->health <= 0.0f;
			if (!QI (t0))
			{
				t1 = !qbi::cvar_hget (G->cvarh_vr_burn_self) && !qbi::cvar_hget (G->cvarh_vr_burn_touch);
			}
			if (t0 || t1)
			{
				Ent (p).set (&qfields::burn_map_on, 0.0f);
			}
			else
			{
				G->vr_map_got = 0.0f;
				float i = 0.0f;
				while (frame.turn () && (i < G->vr_fire_spots))
				{
					glm::vec3 o = qcpp_slotv (qg, game::at (G->vr_fire_spot, (i * 3.0f) / 3.0f));
					// cache both: the scalar array getter clobbers vector call arguments
					float kind = (F (OFS_RETURN) = game::at (G->vr_fire_spot_large, i));
					// (a candle: nails only) (-1: out, its support carved away: VR_Fire_SupportGone)
					if (kind != 3.0f && kind >= 0.0f)
					{
						qc::VR_Burn_MapContact (Ent (p), G->world, o, kind);
					}
					i = i + 1.0f;
				}
				int t = bi::find (G->world, fld::classname, qstr::light_torch_small_walltorch).ofs ();
				while (frame.turn () && t)
				{
					t0 = E (t)->wt_state == 0.0f && E (t)->wt_fire > 0.0f;
					t1 = E (t)->modelindex;
					if (t0 && t1)
					{
						qc::VR_Burn_MapContact (Ent (p), Ent (t), E (t)->origin, 2.0f);
					}
					t = bi::find (Ent (t), fld::classname, qstr::light_torch_small_walltorch).ofs ();
				}
				t = bi::findflags (G->world, fld::vr_flameprop, 3.0f).ofs ();
				while (frame.turn () && t)
				{
					t0 = E (t)->carry_player == G->world;
					if (QI (t0))
					{
						I (OFS_RETURN) = qc::VR_Throw_Thrower (Ent (t)).ofs ();
						t1 = I (OFS_RETURN) == G->world.ofs ();
					}
					if (t0 && t1)
					{
						qc::VR_Burn_MapContact (Ent (p), Ent (t), E (t)->origin, E (t)->vr_flameprop == 2.0f ? 1.0f : 0.0f);
					}
					t = bi::findflags (Ent (t), fld::vr_flameprop, 3.0f).ofs ();
				}
				Ent (p).set (&qfields::burn_map_on,
				             G->vr_map_got != 0.0f ? E (p)->burn_map_on + dt
				                                   : qbi::max_ (0.0f, E (p)->burn_map_on - (2.0f * dt)));
				if (!QI (G->vr_map_got))
				{
				}
				else
				{
					float deep = qbi::floor (G->vr_map_got / 256.0f);
					float side = (float)((int)deep & (int)5.0f) != 0.0f ? qk::cVR_OffHand : qk::cVR_MainHand;
					float need = (float)((int)deep & (int)48.0f) != 0.0f
					                 ? 0.0f
					                 : qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_burn_self_time));
					const SelfScope selfScope {Ent (p)};
					if (E (p)->burn_map_on >= need)
					{
						G->vr_burn_part = (float)((int)deep & (int)15.0f) != 0.0f ? side + 1.0f : 0.0f;
						G->vr_burn_out = qveq (G->vr_map_out, glm::vec3 (0.0f, 0.0f, 0.0f))
						                     ? glm::vec3 (0.0f, 0.0f, 1.0f)
						                     : G->vr_map_out;
						if (E (p)->burn_fire == G->world)
						{
							bi::dprint (
							    bi::sprintf (qstr::burning_map_flame_on_you_deepest, deep, G->vr_map_at, E (p)->burn_map_on));
						}
						qc::VR_Burn_Ignite (Ent (p), G->vr_map_source, G->vr_map_at, G->vr_burn_out * -1.0f, qk::VR_BURN_TOUCH);
						G->vr_burn_part = 0.0f;
						G->vr_burn_out = glm::vec3 (0.0f, 0.0f, 0.0f);
						Ent (p).set (&qfields::burn_map_on, need);
					}
					else
					{
						if (qbi::cvar_hget (G->cvarh_vr_burn_self_haptic) > 0.0f)
						{
							float k = need > 0.0f ? E (p)->burn_map_on / need : 1.0f;
							float buzz = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_burn_self_haptic));
							bi::dprint (bi::sprintf (qstr::burning_map_flame_on_you_deepest_2, deep, k));
							t0 = 90.0f + (160.0f * k);
							F (OFS_RETURN) = qbi::min_ (1.0f, (0.200000003f + (0.600000024f * k)) * buzz);
							bi::haptic (side, 0.0f, 0.100000001f, t0, F (OFS_RETURN));
						}
					}
				}
			}
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}

// vr_burning.qc:1456
void VR_Burn_NailToLava (Ent n, glm::vec3 xFlame, Ent xTorch)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_NailToLava);
	int ternary, ternary_77506, ternary_77507;
	if (!QI (G->vr_have_lava))
	{
		return;
	}
	// sound(xTorch, CHAN_AUTO, random() < 0.5 ? "vr/nail_sizzle1.wav" : "vr/nail_sizzle2.wav", ..., ATTN_IDLE);
	// (each player's own volume, applied by his client: vr/vr_ownvolume_wire.hpp)
	if (qbi::random () < 0.5f)
	{
		ternary = qstr::vr_nail_sizzle1_wav.id ();
	}
	else
	{
		ternary = qstr::vr_nail_sizzle2_wav.id ();
	}
	qc::sound (xTorch, qk::CHAN_AUTO, Str (ternary), qvr::ownvolume::nailSent, qk::ATTN_IDLE + qvr::ownvolume::mark);
	n.set (&qfields::classname, qstr::lava_spike);
	// (the nail pistol's: its own touch, a lava nail by its class: nplava)
	if (E (n)->touch != game::Fn (fnum::VR_NailPistol_SpikeTouch))
	{
		if (E (n)->touch == game::Fn (fnum::superspike_touch))
		{
			ternary_77506 = game::Fn (fnum::superlavaspike_touch).num ();
		}
		else
		{
			ternary_77506 = game::Fn (fnum::lavaspike_touch).num ();
		}
		n.set (&qfields::touch, game::Fn (ternary_77506));
	}
	bi::setmodel (n, qstr::progs_lspike_mdl);
	bi::setsize (n, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	n.set (&qfields::effects,
	       (float)((int)(float)((int)E (n)->effects | (int)qk::EF_VERYDIMLIGHT) | (int)qk::EF_LAVATRAIL));
	bi::particle2 (xFlame, E (n)->velocity * 0.0199999996f, qk::QVR_PARTICLE_PRESET_LAVASPIKE, 6.0f);
	if (E (n)->touch == game::Fn (fnum::superlavaspike_touch))
	{
		ternary_77507 = qstr::super.id ();
	}
	else
	{
		ternary_77507 = qstr::normal.id ();
	}
	bi::dprint (bi::sprintf (qstr::burning_a_nail_through_a_flame, xFlame, ternary_77507));
}

// vr_burning.qc:1479
Ent VR_Burn_LitTorches ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_LitTorches);
	int torches = G->world.ofs ();
	int t = bi::find (G->world, fld::classname, qstr::light_torch_small_walltorch).ofs ();
	while (frame.turn () && t)
	{
		if (E (t)->modelindex && (E (t)->wt_state == 0.0f || E (t)->wt_fire > 0.0f))
		{
			Ent (t).set (&qfields::burn_tnext, Ent (torches));
			torches = t;
		}
		t = bi::find (Ent (t), fld::classname, qstr::light_torch_small_walltorch).ofs ();
	}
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
	int fires = G->world.ofs ();
	int t = bi::findflags (G->world, fld::vr_flameprop, 3.0f).ofs ();
	while (frame.turn () && t)
	{
		Ent (t).set (&qfields::burn_fnext, Ent (fires));
		fires = t;
		t = bi::findflags (Ent (t), fld::vr_flameprop, 3.0f).ofs ();
	}
	t = bi::find (G->world, fld::classname, qstr::fireball).ofs ();
	while (frame.turn () && t)
	{
		// (misc_fireball's spawner, in the lava, has no model)
		if (QI (QCPP_SNE (E (t)->model, qstr::empty)))
		{
			Ent (t).set (&qfields::burn_fnext, Ent (fires));
			fires = t;
		}
		t = bi::find (Ent (t), fld::classname, qstr::fireball).ofs ();
	}
	if (includeBurning || qbi::cvar_hget (G->cvarh_vr_burn_nail_burning) != 0.0f)
	{
		t = bi::find (G->world, fld::classname, qstr::vr_burn).ofs ();
		while (frame.turn () && t)
		{
			int t0 = QI (E (t)->enemy != G->world);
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
				Ent (t).set (&qfields::burn_fnext, Ent (fires));
				fires = t;
			}
			t = bi::find (Ent (t), fld::classname, qstr::vr_burn).ofs ();
		}
	}
	return Ent (fires);
}

// vr_burning.qc:1540
void VR_Burn_FireVolume (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_FireVolume);
	// a large flame, a brazier's
	if (xKind == 1.0f)
	{
		G->vr_fv_lo = glm::vec3 (0.0f, 0.0f, -6.0f);
		G->vr_fv_hi = glm::vec3 (0.0f, 0.0f, 32.0f);
		G->vr_fv_r = 12.0f;
		return;
	}
	// a wall torch's
	if (xKind == 2.0f)
	{
		G->vr_fv_lo = glm::vec3 (0.0f, 0.0f, 1.0f);
		G->vr_fv_hi = glm::vec3 (0.0f, 0.0f, 16.0f);
		G->vr_fv_r = 6.0f;
		return;
	}
	// a candle's
	if (xKind == 3.0f)
	{
		G->vr_fv_lo = glm::vec3 (0.0f, 0.0f, 6.0f);
		G->vr_fv_hi = glm::vec3 (0.0f, 0.0f, 13.0f);
		G->vr_fv_r = 4.0f;
		return;
	}
	// a small flame
	G->vr_fv_lo = glm::vec3 (0.0f, 0.0f, -6.0f);
	G->vr_fv_hi = glm::vec3 (0.0f, 0.0f, 12.0f);
	G->vr_fv_r = 8.0f;
}

// vr_burning.qc:1549
float VR_Burn_NailInFire (float xKind, glm::vec3 o, glm::vec3 a, glm::vec3 b, glm::vec3 mid, float half)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_NailInFire);
	glm::vec3 d = (o + glm::vec3 (0.0f, 0.0f, 13.0f)) - mid;
	float cull = half + qk::VR_BURN_FV_CULL;
	if (qdot (d, d) > (cull * cull))
	{
		return 0.0f;
	}
	qc::VR_Burn_FireVolume (xKind);
	float t90 = qc::VR_SegmentDistanceEps (a, b, o + G->vr_fv_lo, o + G->vr_fv_hi, 9.99999975e-05f, 0.0f);
	return t90 <= G->vr_fv_r;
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
	reach = probe ? 5.f : qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_burn_nail_reach));
	t = xTorches.ofs ();
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		fl = qc::VR_WallTorch_Head (Ent (t)) + glm::vec3 (0.0f, 0.0f, 8.0f);
		t0 = qc::VR_PointSegmentDistance (fl, a, b) <= reach;
		if (QI (t0))
		{
			if (!probe)
				qc::VR_Burn_NailToLava (n, fl, Ent (t));
			return true;
		}
		t = E (t)->burn_tnext.ofs ();
	}
	mid = (a + b) * 0.5f;
	half = qbi::vlen (b - a) * 0.5f;
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->vr_fire_spots))
			break;
		o = game::at (G->vr_fire_spot, (i * 3.0f) / 3.0f);
		// (one array read a statement: the getters clobber vector arguments)
		kind = game::at (G->vr_fire_spot_large, i);
		t0 = kind >= 0.0f && qc::VR_Burn_NailInFire (kind, o, a, b, mid, half) != 0.0f; // (-1: out: VR_Fire_SupportGone)
		if (QI (t0))
		{
			// (the fizz on the nail: a static flame has no entity)
			if (!probe)
				qc::VR_Burn_NailToLava (n, o + ((G->vr_fv_lo + G->vr_fv_hi) * 0.5f), n);
			return true;
		}
		i = i + 1.0f;
	}
	t = xFires.ofs ();
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		if (E (t)->vr_flameprop != 0.0f)
		{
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
			t0 = qc::VR_Burn_NailInFire (pk, E (t)->origin, a, b, mid, half) != 0.0f;
			if (!QI (t0))
				goto s266160;
			if (!probe)
				qc::VR_Burn_NailToLava (n, E (t)->origin + ((G->vr_fv_lo + G->vr_fv_hi) * 0.5f), Ent (t));
			return true;
		}
		if (QCPP_SEQ (E (t)->classname, qstr::fireball))
		{
			t0 = qc::VR_PointSegmentDistance (E (t)->origin, a, b) <= 10.0f;
			if (!QI (t0))
				goto s266160;
			if (!probe)
				qc::VR_Burn_NailToLava (n, E (t)->origin, Ent (t));
			return true;
		}
		// a fire burning v (VR_Burn_OtherFires)
		v = E (t)->enemy.ofs ();
		if (!probe && v == E (n)->owner.ofs ())
		{
		}
		else
		{
			c = (E (v)->absmin + E (v)->absmax) * 0.5f;
			t0 = E (v)->absmax.x - E (v)->absmin.x;
			t0 = qbi::min_ (t0, E (v)->absmax.y - E (v)->absmin.y) * 0.5f;
			r = t0 + 2.0f;
			up = (E (v)->absmax.z - E (v)->absmin.z) * 0.5f;
			dc = c - mid;
			cull = (half + up) + r;
			if (qdot (dc, dc) > (cull * cull))
			{
			}
			else
			{
				lo = c;
				hi = c;
				t0 = E (v)->absmin.z;
				lo.z = t0 + qbi::min_ (r, up);
				t0 = E (v)->absmax.z;
				hi.z = t0 - qbi::min_ (r, up);
				t0 = qc::VR_SegmentDistanceEps (a, b, lo, hi, 9.99999975e-05f, 0.0f) <= r;
				if (QI (t0))
				{
					if (!probe)
						qc::VR_Burn_NailToLava (n, c, Ent (v));
					return true;
				}
			}
		}
	s266160:
		t = E (t)->burn_fnext.ofs ();
	}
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
	if (!G->vr_have_lava || !qbi::cvar_hget (G->cvarh_vr_burn_nail_convert))
	{
		return;
	}
	float t0 = qc::VR_Burn_LitTorches ().bits ();
	int t90 = qc::VR_Burn_OtherFires ().ofs ();
	qc::VR_Burn_NailCheck (n, Ent (QI (t0)), Ent (t90), E (n)->origin, E (n)->origin + ((E (n)->velocity * G->frametime) * 2.0f));
}

// vr_burning.qc:1657
glm::vec3 VR_Burn_WaterSurface (glm::vec3 a, glm::vec3 b)
{
	const FnFrame frame (fnum::VR_Burn_WaterSurface);
	float k = 0.0f;
	while (frame.turn () && (k < 6.0f))
	{
		glm::vec3 m = (a + b) * 0.5f;
		if (qc::VR_Liquid_WetAt (m) != 0.0f)
		{
			b = m;
		}
		else
		{
			a = m;
		}
		k = k + 1.0f;
	}
	return a;
}

// vr_burning.qc:1670
void VR_Burn_Doused (glm::vec3 at, float n, Ent xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_Doused);
	int ternary;
	bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_STEAM, n);
	// if(time >= vr_burn_hiss_next)
	if (G->time >= G->vr_burn_hiss_next)
	{
		G->vr_burn_hiss_next = G->time + 0.119999997f;
		// sound(xFrom, CHAN_AUTO, random() < 0.5 ? "vr/nail_sizzle1.wav" : "vr/nail_sizzle2.wav", ... * 0.7, ATTN_STATIC);
		// (each player's own volume, applied by his client: vr/vr_ownvolume_wire.hpp)
		if (qbi::random () < 0.5f)
		{
			ternary = qstr::vr_nail_sizzle1_wav.id ();
		}
		else
		{
			ternary = qstr::vr_nail_sizzle2_wav.id ();
		}
		qc::sound (xFrom,
		           qk::CHAN_AUTO,
		           Str (ternary),
		           qvr::ownvolume::nailSent * 0.699999988f,
		           qk::ATTN_STATIC + qvr::ownvolume::mark);
	}
}

// vr_burning.qc:1684
void VR_Burn_LavaNailsWater ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_LavaNailsWater);
	int n = bi::find (G->world, fld::classname, qstr::lava_spike).ofs ();
	if ((n == G->world.ofs ()) || (qbi::cvar_hget (G->cvarh_vr_burn_water_douse) <= 0.0f))
	{
		return;
	}
	while (frame.turn () && n)
	{
		int next = bi::find (Ent (n), fld::classname, qstr::lava_spike).ofs ();
		glm::vec3 b = E (n)->origin + (E (n)->velocity * G->frametime);
		float now = qc::VR_Liquid_WetAt (E (n)->origin);
		if (!(now != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_Liquid_WetAt (b);
		}
		if (now || F (OFS_RETURN))
		{
			glm::vec3 ternary = now != 0.0f ? E (n)->origin : qc::VR_Burn_WaterSurface (E (n)->origin, b);
			glm::vec3 at = ternary;
			float super = E (n)->touch == game::Fn (fnum::superlavaspike_touch);
			Ent (n).set (&qfields::classname, qstr::spike);
			// (the nail pistol's lava nail: its plain nail by its class, nplava)
			if (E (n)->touch != game::Fn (fnum::VR_NailPistol_SpikeTouch))
			{
				Ent (n).set (&qfields::touch,
				             game::Fn (super != 0.0f ? game::Fn (fnum::superspike_touch).num ()
				                                     : game::Fn (fnum::spike_touch).num ()));
			}
			bi::setmodel (Ent (n), Str (super != 0.0f ? qstr::progs_s_spike_mdl.id () : qstr::progs_spike_mdl.id ()));
			bi::setsize (Ent (n), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
			// n.effects = n.effects - (n.effects & (EF_VERYDIMLIGHT | EF_LAVATRAIL));
			Ent (n).set (&qfields::effects, E (n)->effects - (float)((int)E (n)->effects & (int)80.0f));
			qc::VR_Burn_Doused (at, 4.0f, Ent (n));
			bi::dprint (bi::sprintf (qstr::burning_a_lava_nail_into_water,
			                         at,
			                         super != 0.0f ? qstr::super.id () : qstr::normal.id ()));
		}
		n = next;
	}
}

// vr_burning.qc:1726
float VR_Burn_BoxNearFlame (glm::vec3 lo, glm::vec3 hi, glm::vec3 o, float z0, float z1, float r)
{
	const FnFrame frame (fnum::VR_Burn_BoxNearFlame);
	float dx = qbi::max_ (0.0f, qbi::max_ (lo.x - o.x, o.x - hi.x));
	float dy = qbi::max_ (0.0f, qbi::max_ (lo.y - o.y, o.y - hi.y));
	if ((dx > r) || (dy > r))
	{
		return 0.0f;
	}
	float dz = qbi::max_ (0.0f, qbi::max_ (lo.z - (o.z + z1), (o.z + z0) - hi.z));
	return (((dx * dx) + (dy * dy)) + (dz * dz)) <= (r * r);
}

// vr_burning.qc:1739
float VR_Burn_MapBodyFlame (Ent e, glm::vec3 o, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_MapBodyFlame);
	float z0 = 0.0f;
	float z1 = 12.0f;
	float r = 3.0f;
	// (the player's sizes, VR_Burn_MapContact; 2 more round)
	if (kind == 1.0f)
	{
		z1 = 32.0f;
		r = 6.5f;
	}
	else if (kind == 2.0f)
	{
		z0 = 1.0f;
		z1 = 16.0f;
		r = 2.20000005f;
	}
	if (!QI (qc::VR_Burn_BoxNearFlame (E (e)->absmin, E (e)->absmax, o, z0, z1, r + 2.0f)))
	{
		return 0.0f;
	}
	G->vr_mb_fire = o + (glm::vec3 (0.0f, 0.0f, 1.0f) * ((z0 + z1) * 0.5f));
	return 1.0f;
}

// vr_burning.qc:1754
void VR_Burn_MapBodyLook (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_MapBodyLook);
	glm::vec3 at;
	float body = (bi::isragdoll (e) || E (e)->vr_corpse || E (e)->vr_corpse_dying) || E (e)->health <= 0.0f;
	float t0 = E (e)->vr_gib;
	float t4 = (t0 != 0.0f) || !E (e)->modelindex;
	t0 = t0 || t4 || qc::VR_Burn_Fireproof (e);
	if (!QI (t0))
	{
		t4 = E (e)->vr_deathdoll != G->world;
	}
	t0 = t0 || t4;
	if (!QI (t0))
	{
		t4 = !body && (E (e)->enemy == G->world);
	}
	if (t0 || t4)
	{
		return;
	}
	t0 = E (e)->burn_fire != G->world;
	if (QI (t0))
	{
		t4 = E (E (e)->burn_fire)->burn_end > (G->time + 1.0f);
	}
	if (t0 && t4)
	{
		// (burning on: lit again only as it is about to go out)
		return;
	}
	float got = 0.0f;
	float i = 0.0f;
	while (frame.turn ())
	{
		t4 = !got;
		if (!((i < G->vr_fire_spots) && t4))
			break;
		glm::vec3 o = game::at (G->vr_fire_spot, (i * 3.0f) / 3.0f);
		// (one array read a statement: the getters clobber vector arguments)
		float kind = game::at (G->vr_fire_spot_large, i);
		// (a candle: nails only, as for the player)
		if (kind != 3.0f && kind >= 0.0f) // (-1: out: VR_Fire_SupportGone)
		{
			got = qc::VR_Burn_MapBodyFlame (e, o, kind);
		}
		i = i + 1.0f;
	}
	int t = bi::find (G->world, fld::classname, qstr::light_torch_small_walltorch).ofs ();
	while (frame.turn () && QF (t) && (!got))
	{
		t0 = E (t)->wt_state == 0.0f && E (t)->wt_fire > 0.0f;
		t4 = E (t)->modelindex;
		if (t0 && t4)
		{
			got = qc::VR_Burn_MapBodyFlame (e, E (t)->origin, 2.0f);
		}
		t = bi::find (Ent (t), fld::classname, qstr::light_torch_small_walltorch).ofs ();
	}
	t = bi::findflags (G->world, fld::vr_flameprop, 3.0f).ofs ();
	while (frame.turn () && QF (t) && (!got))
	{
		t0 = E (t)->carry_player == G->world;
		if (QI (t0))
		{
			int t91 = qc::VR_Throw_Thrower (Ent (t)).ofs ();
			t4 = t91 == G->world.ofs ();
		}
		if (t0 && t4)
		{
			got = qc::VR_Burn_MapBodyFlame (e, E (t)->origin, E (t)->vr_flameprop == 2.0f ? 1.0f : 0.0f);
		}
		t = bi::findflags (Ent (t), fld::vr_flameprop, 3.0f).ofs ();
	}
	t = bi::find (G->world, fld::classname, qstr::vr_flare).ofs ();
	while (frame.turn () && QF (t) && (!got))
	{
		if (qc::VR_Flare_Lit (Ent (t)) != 0.0f)
		{
			got = qc::VR_Burn_MapBodyFlame (e, E (t)->origin, 0.0f);
		}
		t = bi::find (Ent (t), fld::classname, qstr::vr_flare).ofs ();
	}
	if (!got || qc::VR_Liquid_WetAt ((E (e)->absmin + E (e)->absmax) * 0.5f))
	{
		return;
	}
	at.x = qbi::max_ (E (e)->absmin.x, qbi::min_ (G->vr_mb_fire.x, E (e)->absmax.x));
	at.y = qbi::max_ (E (e)->absmin.y, qbi::min_ (G->vr_mb_fire.y, E (e)->absmax.y));
	at.z = qbi::max_ (E (e)->absmin.z, qbi::min_ (G->vr_mb_fire.z, E (e)->absmax.z));
	if (E (e)->burn_fire == G->world)
	{
		int ternary_77513 = E (e)->health > 0.0f
		                        ? (bi::isragdoll (e) != 0.0f ? qstr::a_ragdoll_alive.id () : qstr::alive.id ())
		                        : (bi::isragdoll (e) != 0.0f ? qstr::a_ragdoll.id () : qstr::a_corpse.id ());
		bi::dprint (bi::sprintf (qstr::burning_s_s_touches_a_map, E (e)->classname.bits (), ternary_77513, G->vr_mb_fire));
	}
	qc::VR_Burn_Ignite (e, G->world, at, at - G->vr_mb_fire, qk::VR_BURN_TOUCH);
}

// vr_burning.qc:1816
void VR_Burn_MapBodiesFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_MapBodiesFrame);
	float t1 = F (83922); // (read before written on a path: the VM's slot)
	if (qbi::cvar_hget (G->cvarh_vr_burn_map_monsters) <= 0.0f)
	{
		return;
	}
	bool t0 = G->vr_fire_spots <= 0.0f;
	if (t0)
	{
		t1 = bi::find (G->world, fld::classname, qstr::light_torch_small_walltorch).ofs () == G->world.ofs ();
	}
	t0 = t0 && t1;
	if (t0)
	{
		bi::findflags (G->world, fld::vr_flameprop, 3.0f);
		t1 = I (OFS_RETURN) == G->world.ofs ();
	}
	if (t0 && t1 && (bi::find (G->world, fld::classname, qstr::vr_flare).ofs () == G->world.ofs ()))
	{
		// (no fire in the map)
		return;
	}
	int e = G->vr_burn_mapbody_next.ofs ();
	if ((e == G->world.ofs ()) || !(float)((int)E (e)->flags & (int)qk::FL_MONSTER))
	{
		e = bi::findflags (G->world, fld::flags, qk::FL_MONSTER).ofs ();
	}
	float k = 0.0f;
	while (frame.turn () && (k < 3.0f) && QF (e))
	{
		qc::VR_Burn_MapBodyLook (Ent (e));
		e = bi::findflags (Ent (e), fld::flags, qk::FL_MONSTER).ofs ();
		k = k + 1.0f;
	}
	G->vr_burn_mapbody_next = Ent (e);
}

// vr_burning.qc:1845
void VR_Burn_LavaWood (Str xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_LavaWood);
	float t90;
	int t2 = I (83922); // (read before written on a path: the VM's slot)
	int e = bi::find (G->world, fld::classname, xClass).ofs ();
	while (frame.turn () && e)
	{
		int t0 = QI (E (e)->burn_fire != G->world);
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
		}
		else
		{
			glm::vec3 at = (E (e)->absmin + E (e)->absmax) * 0.5f;
			at.z = E (e)->absmin.z + 2.0f;
			t0 = QI (bi::pointcontents (at) == qk::CONTENT_LAVA);
			if (t0)
			{
				t90 = qc::VR_Burn_Can (Ent (e));
			}
			if (QF (t0) && t90)
			{
				qc::VR_Burn_Ignite (Ent (e), G->world, at, glm::vec3 (0.0f, 0.0f, 1.0f), qk::VR_BURN_LAVA);
			}
		}
		e = bi::find (Ent (e), fld::classname, xClass).ofs ();
	}
}

// vr_burning.qc:1870
float VR_Burn_BodyInLava (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_BodyInLava);
	glm::vec3 at = (E (e)->absmin + E (e)->absmax) * 0.5f;
	at.z = E (e)->absmin.z + 2.0f;
	return (bi::pointcontents (at) == qk::CONTENT_LAVA) || (bi::pointcontents (E (e)->origin) == qk::CONTENT_LAVA) ||
	       (bi::isragdoll (e) && (bi::pointcontents (bi::ragdollcut (e, 6.0f)) == qk::CONTENT_LAVA));
}

// vr_burning.qc:1878
void VR_Burn_LavaBurst (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_LavaBurst);
	glm::vec3 mid = (E (e)->absmin + E (e)->absmax) * 0.5f;
	bi::particle2 (mid, glm::vec3 (0.0f, 0.0f, 60.0f), qk::QVR_PARTICLE_PRESET_LAVASPIKE, 24.0f);
	bi::particle2 (mid, glm::vec3 (0.0f, 0.0f, 30.0f), qk::QVR_PARTICLE_PRESET_BIGSMOKE, 8.0f);
	if (E (e)->burn_fire != G->world)
	{
		qc::VR_Burn_Out (E (e)->burn_fire, qstr::burnt_through_in_lava);
	}
	if (E (e)->health > 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::burning_s_burnt_through_in_lava, E (e)->classname.bits (), E (e)->health));
		// (its death code's gibs: under its gib health)
		qc::T_Damage (e, G->world, G->world, E (e)->health + 100.0f);
		return;
	}
	if (qc::VR_Corpse_NoGib (1.0f) != 0.0f)
	{
		// (never gibbed: vr_corpse_nogib, testing)
		return;
	}
	if (qc::VR_Corpse_Parts (e) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::burning_s_burnt_through_in_lava_2, E (e)->classname.bits ()));
		qc::VR_Corpse_Gib (e, G->world, G->world, 100.0f);
		return;
	}
	bi::dprint (bi::sprintf (qstr::burning_s_burnt_away_in_lava, E (e)->classname.bits ()));
	qc::sound (e, qk::CHAN_BODY, qstr::player_inlava_wav, 1.0f, qk::ATTN_NORM);
	qc::VR_Knockdown_RemoveBody (e);
}

// vr_burning.qc:1908
void VR_Burn_LavaBodies ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_LavaBodies);
	float gibAfter = qbi::cvar_hget (G->cvarh_vr_burn_lava_gib);
	int e = bi::findflags (G->world, fld::flags, qk::FL_MONSTER).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::findflags (Ent (e), fld::flags, qk::FL_MONSTER).ofs ();
		float body = bi::isragdoll (Ent (e)) || E (e)->vr_corpse || E (e)->vr_corpse_dying ||
		             ((E (e)->health <= 0.0f) && (E (e)->solid != qk::SOLID_BBOX) && (E (e)->solid != qk::SOLID_SLIDEBOX));
		float t2 = E (e)->vr_gib;
		if (((!body) || t2 || !E (e)->modelindex) || qc::VR_Burn_Fireproof (Ent (e)) || (E (e)->vr_deathdoll != G->world))
		{
			Ent (e).set (&qfields::vr_lava_since, 0.0f);
		}
		else
		{
			if (!QI (qc::VR_Burn_BodyInLava (Ent (e))))
			{
				Ent (e).set (&qfields::vr_lava_since, 0.0f);
			}
			else
			{
				if (!QI (E (e)->vr_lava_since))
				{
					Ent (e).set (&qfields::vr_lava_since, G->time);
					int ternary = E (e)->health > 0.0f
					                  ? qstr::knocked_down.id ()
					                  : (bi::isragdoll (Ent (e)) != 0.0f ? qstr::a_ragdoll.id () : qstr::a_corpse.id ());
					bi::dprint (bi::sprintf (qstr::burning_s_in_lava_s_nl, E (e)->classname.bits (), ternary));
				}
				if ((E (e)->burn_fire == G->world) || (E (E (e)->burn_fire)->burn_end < (G->time + 1.0f)))
				{
					glm::vec3 at = (E (e)->absmin + E (e)->absmax) * 0.5f;
					at.z = E (e)->absmin.z + 2.0f;
					// (lit, or kept burning)
					qc::VR_Burn_Ignite (Ent (e), G->world, at, glm::vec3 (0.0f, 0.0f, 1.0f), qk::VR_BURN_LAVA);
				}
				if ((gibAfter > 0.0f) && (G->time >= (E (e)->vr_lava_since + gibAfter)))
				{
					qc::VR_Burn_LavaBurst (Ent (e));
				}
			}
		}
		e = next;
	}
}

// vr_burning.qc:1951
void VR_Burn_LavaPlayers ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_LavaPlayers);
	float t90;
	float len = qbi::cvar_hget (G->cvarh_vr_burn_lava_player);
	if (len <= 0.0f)
	{
		return;
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		float t0 = (E (p)->health <= 0.0f) || !E (p)->takedamage || (E (p)->waterlevel <= 0.0f) ||
		           (E (p)->watertype != qk::CONTENT_LAVA) || (E (p)->invincible_finished > G->time) ||
		           (E (p)->radsuit_finished > G->time);
		if (!QI (t0))
		{
			// AD support: AD's Lava Shield keeps lava's fire off too (vr_ad_items.qc)
			t90 = qc::AD_LavaShieldOn (Ent (p));
		}
		if (t0 || t90)
		{
		}
		else
		{
			float a = qbi::random () * 360.0f;
			glm::vec3 out = glm::vec3 (0.0f, 0.0f, 0.0f);
			out.x = qbi::cos (a * 0.0174532924f);
			out.y = qbi::sin (a * 0.0174532924f);
			glm::vec3 at = E (p)->origin + (out * 6.0f);
			at.z = (E (p)->origin.z + (E (p)->waterlevel >= 2.0f ? -4.0f : -16.0f)) + (qbi::random () * 8.0f);
			if (E (p)->burn_fire == G->world)
			{
				bi::dprint (bi::sprintf (qstr::burning_you_in_lava_level_g, E (p)->waterlevel, len));
			}
			G->vr_burn_part = 0.0f;
			G->vr_burn_out = out;
			G->vr_burn_len = len;
			qc::VR_Burn_Ignite (Ent (p), G->world, at, out * -1.0f, qk::VR_BURN_LAVA);
			G->vr_burn_len = 0.0f;
			G->vr_burn_part = 0.0f;
			G->vr_burn_out = glm::vec3 (0.0f, 0.0f, 0.0f);
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}

// vr_burning.qc:1987
void VR_Burn_LavaFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_LavaFrame);
	if (G->time < G->vr_burn_lava_next)
	{
		return;
	}
	G->vr_burn_lava_next = G->time + qk::VR_BURN_LAVA_LOOK;
	if (qbi::cvar_hget (G->cvarh_vr_burn_lava) != 0.0f)
	{
		qc::VR_Burn_LavaWood (qstr::vr_crate);
		qc::VR_Burn_LavaWood (qstr::vr_crate_piece);
	}
	if (qbi::cvar_hget (G->cvarh_vr_burn_lava_bodies) != 0.0f)
	{
		qc::VR_Burn_LavaBodies ();
	}
	qc::VR_Burn_LavaPlayers ();
}

// vr_burning.qc:2008
void VR_Burn_NailFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Burn_NailFrame);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_burn_nail_convert)))
	{
		return;
	}
	int n = bi::find (G->world, fld::classname, qstr::spike).ofs ();
	if (n == G->world.ofs ())
	{
		return;
	}
	int torches = qc::VR_Burn_LitTorches ().ofs ();
	int fires = qc::VR_Burn_OtherFires ().ofs ();
	while (frame.turn () && n)
	{
		int next = bi::find (Ent (n), fld::classname, qstr::spike).ofs ();
		glm::vec3 v0 = E (n)->origin - (E (n)->velocity * G->frametime);
		qc::VR_Burn_NailCheck (Ent (n), Ent (torches), Ent (fires), v0, E (n)->origin + (E (n)->velocity * G->frametime));
		n = next;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
