// vr_melee_bash.cpp -- the game code of QuakeC's vr_melee_bash.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr/vr_clientprefs.hpp"
#include "vr/vr_ownvolume_wire.hpp" // (the sounds each player has a volume of his own for)
#include "vr/vr_shared_world.hpp"
#include "vr/vr_shootlights.hpp" // (shootlights2: a blow on a lamp)
#include "../vr/tunables/vr_tunables_shootlights.hpp"
#include "game_consts.h"
#include "decls/vr_melee.h"
#include "decls/vr_armedgrunt.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_stealth.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_melee_bash.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"
#include "../vr/vr_flatkick.hpp"
#include "../vr/vr_box3d.hpp"
#include "../vr/vr_progs.hpp"
#include "../vr/vr_physsound.hpp"
#include "../vr/vr_walljump.hpp"
#include "../vr/vr_armrun.hpp"
#include "../vr/vr_fatigue.hpp"
#include "../vr/tunables/vr_tunables_flat.hpp"
#include "../vr/tunables/vr_tunables_misc_m.hpp"
#include "../vr/tunables/vr_tunables_walljump.hpp"
#include "../vr/cvars/vr_cvars_flat.hpp"
#include "../vr/cvars/vr_cvars_misc_f.hpp"
#include "console.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int mh_sw_h2 = 1790;
constexpr int show_hostile = 490;
constexpr int vr_stamina_used = 1796;
constexpr int mh_exhaust = 1363;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Swish_Ease = 1235;
constexpr int VR_Swish_Share = 1236;
constexpr int VR_Swish_Mean = 1237;
constexpr int VR_Swish_Sample = 1238;
constexpr int VR_Swish_Play = 1239;
constexpr int VR_Swish_Blow = 1240;
constexpr int VR_Swish_Frame = 1241;
constexpr int VR_Melee_Whoosh = 1242;
constexpr int VR_Stamina_Max = 1243;
constexpr int VR_Stamina_Climbing = 1244;
constexpr int VR_Stamina_On = 1245;
constexpr int VR_Stamina_LowAt = 1246;
constexpr int VR_Stamina_Left = 1247;
constexpr int VR_Stamina_Parry = 1248;
constexpr int VR_Stamina_Mult = 1249;
constexpr int VR_Stamina_Effort = 1250;
constexpr int VR_ADMelee_VeryHeavy = 1251;
constexpr int VR_HeavyMelee_Frame = 1252;
constexpr int VR_Stamina_Strike = 1253;
constexpr int VR_Stamina_Frame = 1254;
constexpr int VR_Counter_Open = 1255;
constexpr int VR_Counter_Ready = 1256;
constexpr int VR_Counter_Use = 1257;
constexpr int VR_Counter_Left = 1258;
constexpr int VR_Counter_Frame = 1259;
constexpr int VR_Melee_Hud = 1260;
constexpr int VR_Parry_TestBlow = 1261;
constexpr int VR_Bash_Stance = 1262;
constexpr int VR_Bash_PushVel = 1263;
constexpr int VR_Bash_Extends = 1264;
constexpr int VR_Bash_TorchPushing = 1265;
constexpr int VR_Bash_Pushing = 1266;
constexpr int VR_Bash_Find = 1267;
constexpr int VR_Bash_FindNow = 1268;
constexpr int VR_Shove_HandsPush = 1269;
constexpr int VR_Knockdown_Surprised = 1270;
constexpr int VR_Bash_Hit = 1271;
constexpr int VR_Bash_Pay = 1272;
constexpr int VR_Bash_Direction = 1273;
constexpr int VR_Bash_Deflect = 1274;
constexpr int VR_Bash_DeflectStart = 1275;
constexpr int VR_Bash_Land = 1276;
constexpr int VR_Bash = 1277;
constexpr int VR_FlatShove = 1278;
constexpr int VR_FlatBash = 1279;
constexpr int VR_Melee_Frame = 1280;
constexpr int VR_Melee_Strike = 1281;
constexpr int VR_Melee_StrikeAfter = 1282;
constexpr int VR_Melee_StrikeMore = 1283;
constexpr int VR_Melee_Landed = 1284;
constexpr int VR_Melee_WallMark = 1285;
} // namespace fnum
// stomp3: VR_FlatStomp's foot hit under way (VR_FlatKick_Melee then leaves the sound to the stomp's material).
qvr::seat::SharedWorld<bool, qvr::seat::Replication::Authoritative> flatStompHit {"stomp contact"};
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_bash_or_shove_hurt {54546}; // "a bash or shove hurt"
constexpr game::StrImm a_blow_one_hand {54530}; // "a blow, one hand"
constexpr game::StrImm a_blow_two_hands {54532}; // "a blow, two hands"
constexpr game::StrImm a_gib {54591}; // "a gib"
constexpr game::StrImm a_punch {54531}; // "a punch"
constexpr game::StrImm a_s_s {54548}; // "a %s, %s"
constexpr game::StrImm a_wall {54592}; // "a wall"
constexpr game::StrImm arms {53816}; // "arms"
constexpr game::StrImm bash {54549}; // "bash"
constexpr game::StrImm bash_hit_s_1f_damage_knocked {54547}; // "bash hit: %s, %.1f damage, knocked back at %.0f u/s (%.0f..."
constexpr game::StrImm counter_closed_unused_2f_s_after {54543}; // "counter: closed unused (%.2f s after the parry)\n"
constexpr game::StrImm counter_open_for_2f_s_s {54538}; // "counter: open for %.2f s (%s)\n"
constexpr game::StrImm counter_s_on_s_x_2f {54541}; // "counter: %s on %s, x%.2f, %.2f s after the parry\n"
constexpr game::StrImm counter_shove {54570}; // "counter shove"
constexpr game::StrImm crossed_arms {54539}; // "crossed arms"
constexpr game::StrImm deflect_accepted_s_of_s_0f {54557}; // "deflect: accepted %s of %s, %.0f units from the bash's gu..."
constexpr game::StrImm deflect_off_the_blade_v_s {54553}; // "deflect: off the blade %v (%s), its point %.2f along movi..."
constexpr game::StrImm deflect_the_point_2f_along_the {54552}; // "deflect: the point %.2f along the blade %v moves %v, alon..."
constexpr game::StrImm deflect_the_push_v_0f_u {54558}; // "deflect: the push %v (%.0f u/s, x%.2f the bash speed), %s\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fisthit_wav {53746}; // "fisthit.wav"
constexpr game::StrImm flat_bash_hand_g_cooling_down {54584}; // "flat bash, hand %g, cooling down"
constexpr game::StrImm flat_bash_hand_g_its_line {54585}; // "flat bash: hand %g, its line %v .. %v (%.0f and %.0f unit..."
constexpr game::StrImm flat_bash_hand_g_no_weapon {54583}; // "flat bash, hand %g, no weapon"
constexpr game::StrImm flat_bash_hand_g_nothing_in {54586}; // "flat bash, hand %g, nothing in reach"
constexpr game::StrImm flat_shove_hand_g_cooling_down {54579}; // "flat shove, hand %g, cooling down"
constexpr game::StrImm flat_shove_hand_g_nothing_in {54582}; // "flat shove, hand %g, nothing in reach"
constexpr game::StrImm flatscreen {54581}; // "flatscreen"
constexpr game::StrImm grip_v_far_v_vfar_v {54588}; // " grip %v far %v vfar %v vgrip %v wrist %v\n"
constexpr game::StrImm hand_g {54540}; // "hand %g"
constexpr game::StrImm knight_sword1_wav {54513}; // "knight/sword1.wav"
constexpr game::StrImm knight_sword2_wav {54237}; // "knight/sword2.wav"
constexpr game::StrImm low {54527}; // ": low"
constexpr game::StrImm melee_debug_hand_g_stance_g {54575}; // "melee debug: hand %g stance %g push %v ends %v %v dist %...."
constexpr game::StrImm melee_debug_held_2f_ok_g {54576}; // "melee debug: held %.2f ok %g pushing %g\n"
constexpr game::StrImm melee_sound_none_s_under_water {54520}; // "melee sound: none (%s under water)\n"
constexpr game::StrImm melee_sound_s_a_slap_s {54519}; // "melee sound: %s (a slap's whoosh, %.1f m/s, lands from %...."
constexpr game::StrImm melee_swish_blow_hand_g_2f {54515}; // "melee swish: blow, hand %g, %.2f of its landing speed, vo..."
constexpr game::StrImm melee_swish_soft_hand_g_2f {54517}; // "melee swish: soft, hand %g, %.2f of its landing speed at ..."
constexpr game::StrImm melee_swish_the_blow_s_motion {54516}; // "melee swish: the blow's motion, hand %g, went %.2f of its..."
constexpr game::StrImm melee_trace_3f_hand_g_thing {54587}; // "melee trace: %.3f hand %g thing %g wid %g bits %g"
constexpr game::StrImm none_left {54529}; // ": none left"
constexpr game::StrImm none_the_weapon_is_knocked_away {54526}; // ": none, the weapon is knocked away"
constexpr game::StrImm one_hand {54525}; // "one hand"
constexpr game::StrImm parry_test_no_monster_that_strikes {54544}; // "parry test: no monster that strikes in melee within 150 u..."
constexpr game::StrImm parry_test_s_strikes_0f_units {54545}; // "parry test: %s strikes, %.0f units away\n"
constexpr game::StrImm parrybash {54569}; // "parrybash"
constexpr game::StrImm player_gasp1_wav {54521}; // "player/gasp1.wav"
constexpr game::StrImm player_gasp2_wav {54522}; // "player/gasp2.wav"
constexpr game::StrImm push {54578}; // "push"
constexpr game::StrImm s {54571}; // "s"
constexpr game::StrImm s_1f_m_s_x_2f {54590}; // "%s, %.1f m/s, x%.2f, %s"
constexpr game::StrImm s_hand_g_s_g_hit {54568}; // "%s, hand %g, %s, %g hit%s, push %.1f m/s over %.0f cm"
constexpr game::StrImm s_hand_g_s_s_with {54589}; // "%s, hand %g, %s (%s) with %s"
constexpr game::StrImm short_paid_1f {54528}; // ": short, paid %.1f"
constexpr game::StrImm shove {54550}; // "shove"
constexpr game::StrImm stamina_g_left_coming_back_2f {54535}; // "stamina: %g left, coming back (%.2f s after the last parr..."
constexpr game::StrImm stamina_g_of_g_left_s {54524}; // "stamina: %g of %g left (%s, -%g)%s\n"
constexpr game::StrImm stamina_rested_g_2f_s_after {54536}; // "stamina: rested, %g (%.2f s after the last parry, shove o..."
constexpr game::StrImm stamina_the_blow_deals_x_2f {54534}; // "stamina: the blow deals x%.2f\n"
constexpr game::StrImm stamina_the_s_deals_x_2f {54551}; // "stamina: the %s deals x%.2f, knocks back x%.2f\n"
constexpr game::StrImm stance {54573}; // "stance"
constexpr game::StrImm stance_arms_hand_1 {54577}; // "stance arms, hand -1"
constexpr game::StrImm stance_weapon_hand_g_s {54572}; // "stance weapon, hand %g%s"
constexpr game::StrImm stroke {54518}; // "stroke"
constexpr game::StrImm two_hands {53828}; // "two hands"
constexpr game::StrImm two_hands_2 {53787}; // ", two hands"
constexpr game::StrImm two_hands_its_middle {54554}; // "two hands: its middle"
constexpr game::StrImm very_heavy {54533}; // ", very heavy"
constexpr game::StrImm vr_bash_parry_wav {54565}; // "vr/bash_parry.wav"
constexpr game::StrImm vr_bash_wav {54566}; // "vr/bash.wav"
constexpr game::StrImm vr_counter_open_wav {54537}; // "vr/counter_open.wav"
constexpr game::StrImm vr_counter_wav {54542}; // "vr/counter.wav"
constexpr game::StrImm vr_shove_wav {54567}; // "vr/shove.wav"
constexpr game::StrImm vr_slap_whoosh1_wav {54511}; // "vr/slap_whoosh1.wav"
constexpr game::StrImm vr_slap_whoosh2_wav {54510}; // "vr/slap_whoosh2.wav"
constexpr game::StrImm weapon {54574}; // "weapon"
constexpr game::StrImm weapons_ax1_wav {54512}; // "weapons/ax1.wav"
constexpr game::StrImm where_it_met {54555}; // "where it met"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_melee_bash.qc:38
float VR_Swish_Ease (float t)
{
	const FnFrame frame (fnum::VR_Swish_Ease);
	// t = clamp(t, 0, 1);
	t = qc::clamp (t, 0.0f, 1.0f);
	// return t * t * (3 - 2 * t);
	return (t * t) * (3.0f - (2.0f * t));
}

// vr_melee_bash.qc:45
float VR_Swish_Share (float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Swish_Share);
	float need, s;
	// float need = VR_Melee_LandNeed(xHand, b, b.mh_vgrip);
	need = qc::VR_Melee_LandNeed (xHand, b, E (b)->mh_vgrip);
	// if(need <= 0)
	if (need <= 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// float s = vlen(b.mh_vgrip);
	s = qbi::vlen (E (b)->mh_vgrip);
	// if(b.mh_thing != VR_MTHING_FIST && b.mh_thing != VR_MTHING_GUN)
	if (E (b)->mh_thing != G->cVR_OffHand && E (b)->mh_thing != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// s = max(s, vlen(b.mh_vfar) / VR_MELEE_TIP_SLASH);
		s = qbi::max_ (s, qbi::vlen (E (b)->mh_vfar) / G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// return s / need;
	return s / need;
}

// vr_melee_bash.qc:61
float VR_Swish_Mean (float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Swish_Mean);
	float t0;
	// return (VR_Swish_Share(xHand, b) + b.mh_sw_h1 + b.mh_sw_h2 + b.mh_sw_h3) * 0.25;
	F (OFS_RETURN) = qc::VR_Swish_Share (xHand, b);
	t0 = (F (OFS_RETURN) + E (b)->mh_sw_h1) + E (b)->mh_sw_h2;
	return (t0 + E (b)->mh_sw_h3) * 0.25f;
}

// vr_melee_bash.qc:67
Str VR_Swish_Sample (float xHand, Ent b, float slap)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Swish_Sample);
	float t4 = F (79197); // (read before written on a path: the VM's slot)
	float t3;
	int ternary, ternary_77503;
	// vr_melee_whoosh_alt = !vr_melee_whoosh_alt;
	G->vr_melee_whoosh_alt = !G->vr_melee_whoosh_alt;
	// vr_swish_chan = VRGetHandChannel(xHand); // (any free one of the hand's: a blow's hit, on its gun channel or another, never cuts it off)
	G->vr_swish_chan = (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
	                   (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand));
	// if(slap)
	if (slap != 0.0f)
	{
		// return vr_melee_whoosh_alt ? "vr/slap_whoosh2.wav" : "vr/slap_whoosh1.wav";
		if (G->vr_melee_whoosh_alt != 0.0f)
		{
			ternary = qstr::vr_slap_whoosh2_wav.id ();
			return Str (ternary);
		}
		ternary = qstr::vr_slap_whoosh1_wav.id ();
		return Str (ternary);
	}
	// if(b.mh_thing == VR_MTHING_AXE || b.mh_thing == VR_MTHING_CLUB || b.mh_thing == VR_MTHING_SAW ||
	t3 = E (b)->mh_thing == G->VR_ATT_DAGGER_;
	if (!QI (t3))
	{
		t4 = E (b)->mh_thing == G->AID_LAVA_NAILS_;
	}
	t3 = t3 || t4;
	if (!QI (t3))
	{
		t4 = E (b)->mh_thing == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	t3 = t3 || t4;
	if (!QI (t3))
	{
		// b.mh_thing == VR_MTHING_CROWBAR)
		t4 = E (b)->mh_thing == G->AID_PLASMA_;
	}
	if (t3 || t4)
	{
		// return "weapons/ax1.wav"; // (the saw's engine sound is on the weapon's channel, vr_chainsaw.qc: the swish isn't)
		return qstr::weapons_ax1_wav;
	}
	// return vr_melee_whoosh_alt ? "knight/sword2.wav" : "knight/sword1.wav";
	if (G->vr_melee_whoosh_alt != 0.0f)
	{
		ternary_77503 = qstr::knight_sword2_wav.id ();
		return Str (ternary_77503);
	}
	ternary_77503 = qstr::knight_sword1_wav.id ();
	return Str (ternary_77503);
}

// vr_melee_bash.qc:84
void VR_Swish_Play (Ent self, Str s, float chan, float vol, float more)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Swish_Play);
	float j, t0, t1, t2;
	qvr::armrun::noteSwish (PROG_TO_EDICT (self.ofs ())); // (vr_armrun_test: running arms never swish)
	// if(vol == 1 && more == 0)
	if ((vol == 1.0f) && (more == 0.0f))
	{
		// VR_SoundVaried(self, chan, s, 1, ATTN_NORM);
		qc::VR_SoundVaried (self, chan, s, 1.0f, G->TRUE_);
		// return;
		return;
	}
	// float j = clamp(cvar_hget(cvarh_vr_snd_pitch_jitter), 0, 25);
	j = qc::clamp (qbi::cvar_hget (G->cvarh_vr_snd_pitch_jitter), 0.0f, 25.0f);
	// sound_pitch(self, chan, s, clamp(vol, 0, 4), ATTN_NORM, 100 + more + crandom() * j);
	F (OFS_RETURN) = qc::clamp (vol, 0.0f, 4.0f);
	t0 = 100.0f + more;
	t1 = F (OFS_RETURN);
	t2 = qc::crandom () * j;
	qc::sound_pitch (self, chan, s, t1, G->TRUE_, t0 + t2);
	// };
}

// vr_melee_bash.qc:96
void VR_Swish_Blow (Ent self, float xHand, Ent b, Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Swish_Blow);
	float t1 = F (79197); // (read before written on a path: the VM's slot)
	float x, u, vol, t0;
	// vr_swish_blew = TRUE;
	G->vr_swish_blew = G->TRUE_;
	// if(!cvar_hget(cvarh_vr_melee_swish) || b.mh_thing == VR_MTHING_GUN)
	if (!qbi::cvar_hget (G->cvarh_vr_melee_swish) || E (b)->mh_thing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// VR_Swish_Play(s, vr_swish_chan, 1, 0);
		qc::VR_Swish_Play (self, s, G->vr_swish_chan, 1.0f, 0.0f);
		// return;
		return;
	}
	// float x = max(VR_Swish_Share(xHand, b), b.mh_sw_h1); // (this pose's or the last: VR_Swish_Mean lags a blow)
	F (OFS_RETURN) = qc::VR_Swish_Share (xHand, b);
	x = qbi::max_ (F (OFS_RETURN), E (b)->mh_sw_h1);
	// float u = VR_Swish_Ease((x - 1) / (max(1.05, cvar_hget(cvarh_vr_melee_swish_full)) - 1));
	t0 = x - 1.0f;
	t1 = qbi::max_ (1.04999995f, qbi::cvar_hget (G->cvarh_vr_melee_swish_full)) - 1.0f;
	u = qc::VR_Swish_Ease (t0 / t1);
	// float vol = 1 + (clamp(cvar_hget(cvarh_vr_melee_swish_gain), 1, 4) - 1) * u;
	t0 = qc::clamp (qbi::cvar_hget (G->cvarh_vr_melee_swish_gain), 1.0f, 4.0f) - 1.0f;
	vol = 1.0f + (t0 * u);
	// dprint(sprintf("melee swish: blow, hand %g, %.2f of its landing speed, volume %.2f, %s\n", xHand, x, vol, s));
	bi::dprint (bi::sprintf (qstr::melee_swish_blow_hand_g_2f, xHand, x, vol, s));
	// VR_Swish_Play(s, vr_swish_chan, vol, VR_SWISH_PITCH * u);
	qc::VR_Swish_Play (self, s, G->vr_swish_chan, vol, G->QVR_HS_RIGHT_HIP_HOLSTER_ * u);
	// };
}

// vr_melee_bash.qc:112
void VR_Swish_Frame (Ent self, float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Swish_Frame);
	float x, blew, least, t, vol, open, t0;
	int s, t1;
	// float x = VR_Swish_Mean(xHand, b);
	x = qc::VR_Swish_Mean (xHand, b);
	// b.mh_sw_h3 = b.mh_sw_h2;
	b.set (&qfields::mh_sw_h3, E (b)->mh_sw_h2);
	// b.mh_sw_h2 = b.mh_sw_h1;
	t1 = QCPP_ADDRESS (b, fld::mh_sw_h2, 118970);
	QCPP_STOREP (t1, QI (E (b)->mh_sw_h1));
	// b.mh_sw_h1 = VR_Swish_Share(xHand, b);    float blew = vr_swish_blew;
	b.set (&qfields::mh_sw_h1, qc::VR_Swish_Share (xHand, b));
	blew = G->vr_swish_blew;
	// vr_swish_blew = FALSE;
	G->vr_swish_blew = G->cVR_OffHand;
	// float least = clamp(cvar_hget(cvarh_vr_melee_swish_min), 0.05, 0.95);
	least = qc::clamp (qbi::cvar_hget (G->cvarh_vr_melee_swish_min), 0.0500000007f, 0.949999988f);
	// if(x < least * VR_SWISH_REARM)
	if (x < (least * G->VR_SLAP_RADIAL_))
	{
		// if(b.mh_sw_blown)
		if (E (b)->mh_sw_blown != 0.0f)
		{
			// b.mh_sw_peak));
			bi::dprint (bi::sprintf (qstr::melee_swish_the_blow_s_motion, xHand, E (b)->mh_sw_peak));
		}
		// b.mh_sw_armed = TRUE;
		b.set (&qfields::mh_sw_armed, G->TRUE_);
		// b.mh_sw_blown = FALSE;
		b.set (&qfields::mh_sw_blown, 0.0f);
		// b.mh_sw_peak = 0;
		b.set (&qfields::mh_sw_peak, 0.0f);
	}
	// b.mh_sw_peak = max(b.mh_sw_peak, x);
	b.set (&qfields::mh_sw_peak, qbi::max_ (E (b)->mh_sw_peak, x));
	// if(blew)
	if (blew != 0.0f)
	{
		// b.mh_sw_armed = FALSE;
		b.set (&qfields::mh_sw_armed, 0.0f);
		// b.mh_sw_blown = TRUE;
		b.set (&qfields::mh_sw_blown, G->TRUE_);
		// b.mh_sw_time = b.mh_time;
		b.set (&qfields::mh_sw_time, E (b)->mh_time);
		// return;
		return;
	}
	// if(!b.mh_sw_armed || !cvar_hget(cvarh_vr_melee_swish) || b.mh_thing == VR_MTHING_GUN || b.mh_pushing)
	t0 = !E (b)->mh_sw_armed;
	if (!QI (t0))
	{
		t1 = QI (!qbi::cvar_hget (G->cvarh_vr_melee_swish));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (b)->mh_thing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	t0 = t0 || QF (t1);
	t1 = QI (E (b)->mh_pushing);
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	// if(b.mh_sw_peak < least || x > b.mh_sw_peak * VR_SWISH_PEAK_FALL)
	t0 = E (b)->mh_sw_peak < least;
	if (!QI (t0))
	{
		t1 = QI (x > (E (b)->mh_sw_peak * G->VR_CROWBAR_HOOK_F_));
	}
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	// b.mh_sw_armed = FALSE; // (once a motion)
	b.set (&qfields::mh_sw_armed, 0.0f);
	// (pouchspeed: arms swinging in turn for the arm-swing sprint are running, not a blow: no swish. sprintsnd: a
	// motion that reached attack speed (its peak 1: the landing speed) with the other hand not mirroring it is a blow,
	// sprinting or not: its swish heard)
	if (qvr::armrun::runningArms (PROG_TO_EDICT (self.ofs ())) &&
	    (E (b)->mh_sw_peak < 1.0f || qvr::armrun::armsInTurn (PROG_TO_EDICT (self.ofs ()))))
	{
		Con_DPrintf ("melee swish: hand %g quiet, the arm-swing sprint's running arms\n", static_cast<double> (xHand));
		return;
	}
	// float t = VR_Swish_Ease((min(1, b.mh_sw_peak) - least) / (1 - least));
	t0 = qbi::min_ (1.0f, E (b)->mh_sw_peak) - least;
	t1 = QI (1.0f - least);
	t = qc::VR_Swish_Ease (t0 / QF (t1));
	// float vol = clamp(cvar_hget(cvarh_vr_melee_swish_sub), 0, 1) * t;
	vol = qc::clamp (qbi::cvar_hget (G->cvarh_vr_melee_swish_sub), 0.0f, 1.0f) * t;
	// if(vol < VR_SWISH_LEAST || b.mh_time - b.mh_sw_time < VR_SWISH_COOLDOWN || VR_Melee_HandUnderwater(b))
	t0 = vol < G->VR_SWISH_LEAST_;
	if (!QI (t0))
	{
		t1 = QI ((E (b)->mh_time - E (b)->mh_sw_time) < G->VR_CARRY_GRIP_WINDOW_);
	}
	if ((t0 || QF (t1)) || qc::VR_Melee_HandUnderwater (b))
	{
		// return;
		return;
	}
	// float open = b.mh_thing == VR_MTHING_FIST && !VR_Melee_ClosedFist(xHand);
	t0 = E (b)->mh_thing == G->cVR_OffHand;
	if (QI (t0))
	{
		t1 = QI (!qc::VR_Melee_ClosedFist (self, xHand));
	}
	open = t0 && QF (t1);
	// if(open && !VR_Melee_Slaps(xHand, b))
	t0 = open != 0.0f;
	if (QI (t0))
	{
		t0 = !qc::VR_Melee_Slaps (self, xHand, b);
	}
	if (open && t0)
	{
		// return;
		return;
	}
	// b.mh_sw_time = b.mh_time;
	b.set (&qfields::mh_sw_time, E (b)->mh_time);
	// string s = VR_Swish_Sample(xHand, b, open);
	s = qc::VR_Swish_Sample (xHand, b, open).id ();
	// b.mh_sw_peak, vol, s));
	bi::dprint (bi::sprintf (qstr::melee_swish_soft_hand_g_2f, xHand, E (b)->mh_sw_peak, vol, s));
	// VR_Swish_Play(s, vr_swish_chan, vol, -VR_SWISH_PITCH * (1 - t));
	qc::VR_Swish_Play (self, Str (s), G->vr_swish_chan, vol, -6.0f * (1.0f - t));
	// };
}

// vr_melee_bash.qc:172
void VR_Melee_Whoosh (Ent self, float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Whoosh);
	float minSpeed, fastNow, ternary, slap, how, kind, t0, t1, t2;
	int s;
	glm::vec3 v0;
	// float minSpeed = VR_Melee_MinSpeedOf(b);
	minSpeed = qc::VR_Melee_MinSpeedOf (b);
	// if(b.mh_fast < minSpeed * VR_MELEE_REARM_SLOW)
	if (E (b)->mh_fast < (minSpeed * G->cVR_Forcegrab_AfterFoe))
	{
		// b.mh_whooshed = FALSE;
		b.set (&qfields::mh_whooshed, 0.0f);
		// b.mh_overland = 0;
		b.set (&qfields::mh_overland, 0.0f);
		// return;
		return;
	}
	// float fastNow = vlen(b.mh_vgrip) >= VR_Melee_LandNeed(xHand, b, b.mh_vgrip);
	t0 = qbi::vlen (E (b)->mh_vgrip);
	fastNow = t0 >= qc::VR_Melee_LandNeed (xHand, b, E (b)->mh_vgrip);
	// b.mh_overland = fastNow ? b.mh_overland + 1 : 0;
	if (fastNow != 0.0f)
	{
		ternary = E (b)->mh_overland + 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	b.set (&qfields::mh_overland, ternary);
	// if(b.mh_whooshed || b.mh_thing == VR_MTHING_NONE || !fastNow)
	t0 = E (b)->mh_whooshed;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (b)->mh_thing == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	t0 = t0 || t1;
	t1 = !fastNow;
	if (t0 || t1)
	{
		// return;
		return;
	}
	// (pouchspeed: arms swinging in turn for the arm-swing sprint are running, not a stroke: no whoosh, no waking.
	// sprintsnd: only while the two hands mirror each other this move; a punch, slap or weapon swing at attack speed
	// while sprinting, or just after, whooshes)
	if (qvr::armrun::armsInTurn (PROG_TO_EDICT (self.ofs ())))
	{
		return;
	}
	// float slap = FALSE;
	slap = 0.0f;
	// if(b.mh_thing == VR_MTHING_FIST && !VR_Melee_ClosedFist(xHand))
	t0 = E (b)->mh_thing == G->cVR_OffHand;
	if (QI (t0))
	{
		t1 = !qc::VR_Melee_ClosedFist (self, xHand);
	}
	if (t0 && t1)
	{
		// if(b.mh_overland < 2 || !VR_Melee_Slaps(xHand, b))
		t0 = E (b)->mh_overland < 2.0f;
		if (!QI (t0))
		{
			t1 = !qc::VR_Melee_Slaps (self, xHand, b);
		}
		if (t0 || t1)
		{
			// return;
			return;
		}
		// slap = TRUE;
		slap = G->TRUE_;
	}
	// float how = VR_MHOW_OTHER;
	how = 0.0f;
	// if(b.mh_thing != VR_MTHING_FIST && b.mh_thing != VR_MTHING_GUN && vlen(b.mh_vfar) > 0 &&
	t0 = E (b)->mh_thing != G->cVR_OffHand;
	if (QI (t0))
	{
		t1 = E (b)->mh_thing != G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qbi::vlen (E (b)->mh_vfar) > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (b.mh_vfar * normalize(b.mh_rfar - b.mh_rgrip)) / vlen(b.mh_vfar) < VR_MELEE_STAB_ALONG)
		v0 = E (b)->mh_vfar;
		t1 = qdot (v0, qbi::normalize (E (b)->mh_rfar - E (b)->mh_rgrip));
		t1 = t1 / qbi::vlen (E (b)->mh_vfar);
		t1 = t1 < G->VR_RAGDOLL_LETGO_SPARE_;
	}
	if (t0 && t1)
	{
		// how = VR_MHOW_SWING;
		how = G->TRUE_;
	}
	// if(!VR_Melee_CameFar(b, how, vlen(b.mh_vgrip) / VR_Melee_LandNeed(xHand, b, b.mh_vgrip)) ||
	t0 = qbi::vlen (E (b)->mh_vgrip);
	t0 = t0 / qc::VR_Melee_LandNeed (xHand, b, E (b)->mh_vgrip);
	t0 = !qc::VR_Melee_CameFar (b, how, t0);
	if (!QI (t0))
	{
		// VR_Melee_PulledBack(b) ||
		F (OFS_RETURN) = qc::VR_Melee_PulledBack (b);
	}
	t0 = t0 || F (OFS_RETURN);
	if (!QI (t0))
	{
		// !VR_Melee_WristMoved(b, how) || VR_Melee_Wiggled(b) || VR_Melee_Reloading(b))
		t1 = !qc::VR_Melee_WristMoved (b, how);
	}
	if (((t0 || t1) || qc::VR_Melee_Wiggled (b)) || qc::VR_Melee_Reloading (self, b))
	{
		// return;
		return;
	}
	// b.mh_whooshed = TRUE;
	b.set (&qfields::mh_whooshed, G->TRUE_);
	// self.show_hostile = time + 1; // a real swing or punch wakes monsters up (a hand merely closing doesn't: W_AttackImpl)
	t1 = QF (QCPP_ADDRESS (self, fld::show_hostile, 119233));
	QCPP_STOREP (QI (t1), QI (G->time + 1.0f));
	// float kind = VR_MKIND_SLASH;
	kind = 0.0f;
	// if(slap)
	if (slap != 0.0f)
	{
		// kind = VR_MKIND_SLAP;
		kind = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// else if(b.mh_thing == VR_MTHING_FIST)
	}
	else if (E (b)->mh_thing == G->cVR_OffHand)
	{
		// kind = VR_MKIND_PUNCH;
		kind = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// VR_Motion_Event("stroke", VR_Melee_Category(kind, b.mh_thing), xHand, vlen(b.mh_vfar), b.mh_far, world, "");
	t0 = qc::VR_Melee_Category (kind, E (b)->mh_thing).bits ();
	F (OFS_RETURN) = qbi::vlen (E (b)->mh_vfar);
	qc::VR_Motion_Event (qstr::stroke, Str (QI (t0)), xHand, F (OFS_RETURN), E (b)->mh_far, G->world, qstr::empty);
	// if(!slap && b.mh_thing == VR_MTHING_GUN && b.mh_vfar_z < -0.6 * vlen(b.mh_vfar))
	t0 = !slap;
	if (QI (t0))
	{
		t1 = E (b)->mh_thing == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (b)->mh_vfar.z;
		t2 = -0.600000024f * qbi::vlen (E (b)->mh_vfar);
		t1 = t1 < t2;
	}
	if (t0 && t1)
	{
		// vr_melee_whoosh_alt = !vr_melee_whoosh_alt;
		G->vr_melee_whoosh_alt = !G->vr_melee_whoosh_alt;
		// return; // a gun swung down: reaching for a holster to reload is fast too
		return;
	}
	// if(!slap && b.mh_thing == VR_MTHING_FIST && VR_Melee_OpenHand(xHand))
	t0 = !slap && E (b)->mh_thing == G->cVR_OffHand;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Melee_OpenHand (self, xHand);
	}
	if (t0 && F (OFS_RETURN))
	{
		// vr_melee_whoosh_alt = !vr_melee_whoosh_alt;
		G->vr_melee_whoosh_alt = !G->vr_melee_whoosh_alt;
		// return; // (an open hand that doesn't slap: VR_Swish_Frame's soft swish)
		return;
	}
	// string s = VR_Swish_Sample(xHand, b, slap);
	s = qc::VR_Swish_Sample (xHand, b, slap).id ();
	// if(slap)
	if (slap != 0.0f)
	{
		// dprint(sprintf("melee sound: %s (a slap's whoosh, %.1f m/s, lands from %.1f)\n", s, vlen(b.mh_vgrip),
		// VR_Melee_LandNeed(xHand, b, b.mh_vgrip)));
		t0 = qbi::vlen (E (b)->mh_vgrip);
		F (OFS_RETURN) = qc::VR_Melee_LandNeed (xHand, b, E (b)->mh_vgrip);
		bi::dprint (bi::sprintf (qstr::melee_sound_s_a_slap_s, s, t0, F (OFS_RETURN)));
	}
	// if(VR_Melee_HandUnderwater(b))
	t0 = qc::VR_Melee_HandUnderwater (b) != 0.0f;
	if (QI (t0))
	{
		// vr_swish_blew = TRUE;
		G->vr_swish_blew = G->TRUE_;
		// dprint(sprintf("melee sound: none (%s under water)\n", s));
		bi::dprint (bi::sprintf (qstr::melee_sound_none_s_under_water, s));
		// return; // no air to swish: the swing (a punch, a weapon) still counts
		return;
	}
	// VR_Swish_Blow(xHand, b, s); // (louder the faster; a little higher or lower each time)
	qc::VR_Swish_Blow (self, xHand, b, Str (s));
	// };
}

// vr_melee_bash.qc:294
float VR_Stamina_Max ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stamina_Max);
	// return max(1, cvar_hget(cvarh_vr_parry_stamina_max));
	F (OFS_PARM0) = G->cvarh_vr_parry_stamina_max;
	QCPP_BUILTIN (119323, 1, 241); // cvar_hget
	F (OFS_PARM0) = 1.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (119326, 2, 58); // max
	return F (OFS_RETURN);
}

// vr_melee_bash.qc:300
float VR_Stamina_Climbing ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stamina_Climbing);
	float t0;
	// if(cvar_hget(cvarh_vr_climb_stamina)) (climbing always on: tutpanels)
	t0 = qbi::cvar_hget (G->cvarh_vr_climb_stamina);
	if (t0 != 0.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_melee_bash.qc:310
float VR_Stamina_On ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stamina_On);
	float t0;
	// if(cvar_hget(cvarh_vr_parry_stamina) || cvar_hget(cvarh_vr_shove_stamina) || cvar_hget(cvarh_vr_strike_stamina))
	t0 = qbi::cvar_hget (G->cvarh_vr_parry_stamina);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_shove_stamina);
	}
	if ((t0 || F (OFS_RETURN)) || qbi::cvar_hget (G->cvarh_vr_strike_stamina))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return VR_Stamina_Climbing();
	return qc::VR_Stamina_Climbing ();
}

// vr_melee_bash.qc:321
float VR_Stamina_LowAt ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stamina_LowAt);
	float at, t0;
	// float at = 0;
	at = 0.0f;
	// if(cvar_hget(cvarh_vr_parry_stamina))
	t0 = qbi::cvar_hget (G->cvarh_vr_parry_stamina) != 0.0f;
	if (QI (t0))
	{
		// at = max(at, cvar_hget(cvarh_vr_parry_stamina_cost));
		at = qbi::max_ (at, qbi::cvar_hget (G->cvarh_vr_parry_stamina_cost));
	}
	// if(cvar_hget(cvarh_vr_shove_stamina))
	t0 = qbi::cvar_hget (G->cvarh_vr_shove_stamina) != 0.0f;
	if (QI (t0))
	{
		// at = max(at, cvar_hget(cvarh_vr_shove_stamina_cost));
		at = qbi::max_ (at, qbi::cvar_hget (G->cvarh_vr_shove_stamina_cost));
	}
	// if(cvar_hget(cvarh_vr_strike_stamina))
	t0 = qbi::cvar_hget (G->cvarh_vr_strike_stamina) != 0.0f;
	if (QI (t0))
	{
		// at = max(at, cvar_hget(cvarh_vr_strike_stamina_cost));
		at = qbi::max_ (at, qbi::cvar_hget (G->cvarh_vr_strike_stamina_cost));
	}
	// if(VR_Stamina_Climbing())
	t0 = qc::VR_Stamina_Climbing () != 0.0f;
	if (QI (t0))
	{
		// at = max(at, 3 * cvar_hget(cvarh_vr_climb_stamina_rate)); // three seconds' hanging from one hand
		t0 = 3.0f * qbi::cvar_hget (G->cvarh_vr_climb_stamina_rate);
		at = qbi::max_ (at, t0);
	}
	// return at;
	return at;
}

// vr_melee_bash.qc:344
float VR_Stamina_Left (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stamina_Left);
	float most;
	// float most = VR_Stamina_Max();
	most = qc::VR_Stamina_Max ();
	if (qvr::fatigue::infinite (PROG_TO_EDICT (p.ofs ())))
	{
		return most; // (stamcheat: infstamina, always full)
	}
	// return min(most, max(0, most - p.vr_stamina_used));
	return qbi::min_ (most, qbi::max_ (0.0f, most - E (p)->vr_stamina_used));
}

// vr_melee_bash.qc:352
float VR_Stamina_Parry (Ent p, float hand, float twoHanded)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stamina_Parry);
	float most, oneCost, cost, ternary, before, left, knocked, low, warn, t0, t2;
	int ternary_77512, ternary_77513, ternary_77514;
	// float most = VR_Stamina_Max();
	most = qc::VR_Stamina_Max ();
	// float oneCost = max(0, cvar_hget(cvarh_vr_parry_stamina_cost));
	oneCost = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_stamina_cost));
	// float cost = twoHanded ? max(0, cvar_hget(cvarh_vr_parry_stamina_cost_2h)) : oneCost;
	if (twoHanded != 0.0f)
	{
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_stamina_cost_2h));
		ternary = t0;
	}
	else
	{
		ternary = oneCost;
	}
	cost = ternary;
	if (qvr::fatigue::infinite (PROG_TO_EDICT (p.ofs ())))
	{
		cost = 0.0f; // (stamcheat: infstamina, nothing spent, never low or knocked)
		oneCost = 0.0f;
	}
	// float before = VR_Stamina_Left(p);
	before = qc::VR_Stamina_Left (p);
	// float left = max(0, before - cost);
	left = qbi::max_ (0.0f, before - cost);
	// p.vr_stamina_used = most - left;
	p.set (&qfields::vr_stamina_used, most - left);
	// p.vr_stamina_time = time;
	p.set (&qfields::vr_stamina_time, G->time);
	// p.vr_stamina_said = FALSE;
	p.set (&qfields::vr_stamina_said, 0.0f);
	// float knocked = FALSE;
	knocked = 0.0f;
	// float low = FALSE;
	low = 0.0f;
	// if(cost > 0 && left <= 0)
	if ((cost > 0.0f) && (left <= 0.0f))
	{
		// knocked = TRUE;
		knocked = G->TRUE_;
		// else if(oneCost > 0 && left <= oneCost)
	}
	else if ((oneCost > 0.0f) && (left <= oneCost))
	{
		// low = TRUE; // one more one-handed parry knocks it away
		low = G->TRUE_;
	}
	// entity oldSelf = self;
	// self = p;
	{
		const SelfScope selfScope (p);
		// float warn = min(1, max(0, cvar_hget(cvarh_vr_parry_stamina_warn)));
		warn = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_stamina_warn)));
		// if(warn > 0 && knocked)
		if ((warn > 0.0f) && knocked)
		{
			// sound(self, CHAN_AUTO, "player/gasp1.wav", warn, ATTN_NORM);
			qc::sound (G->self, G->cVR_OffHand, qstr::player_gasp1_wav, warn, G->TRUE_);
			// haptic(hand, 0.0, 0.5, 30, warn);
			bi::haptic (hand, 0.0f, 0.5f, 30.0f, warn);
			// else if(warn > 0 && low)
		}
		else if ((warn > 0.0f) && low)
		{
			// sound(self, CHAN_AUTO, "player/gasp2.wav", 0.8 * warn, ATTN_NORM);
			qc::sound (G->self, G->cVR_OffHand, qstr::player_gasp2_wav, 0.800000012f * warn, G->TRUE_);
			// haptic(hand, 0.32, 0.18, 30, 0.8 * warn);
			bi::haptic (hand, 0.319999993f, 0.180000007f, 30.0f, 0.800000012f * warn);
		}
		// self = oldSelf;
	}
	// dprint(sprintf("stamina: %g of %g left (%s, -%g)%s\n", rint(left), rint(most), twoHanded ? "two hands" : "one hand",
	t0 = qbi::rint (left);
	t2 = qbi::rint (most);
	if (twoHanded != 0.0f)
	{
		ternary_77512 = qstr::two_hands.id ();
	}
	else
	{
		ternary_77512 = qstr::one_hand.id ();
		// cost, knocked ? ": none, the weapon is knocked away" : (low ? ": low" : "")));
	}
	if (knocked != 0.0f)
	{
		ternary_77513 = qstr::none_the_weapon_is_knocked_away.id ();
	}
	else
	{
		if (low != 0.0f)
		{
			ternary_77514 = qstr::low.id ();
		}
		else
		{
			ternary_77514 = qstr::empty.id ();
		}
		ternary_77513 = ternary_77514;
	}
	bi::dprint (bi::sprintf (qstr::stamina_g_of_g_left_s, t0, t2, ternary_77512, cost, ternary_77513));
	// return knocked;
	return knocked;
}

// vr_melee_bash.qc:397
float VR_Stamina_Mult (float xShare, float xPenalty)
{
	const FnFrame frame (fnum::VR_Stamina_Mult);
	float pen, t0;
	// float pen = min(1, max(0, xPenalty));
	pen = qbi::min_ (1.0f, qbi::max_ (0.0f, xPenalty));
	// return pen + (1 - pen) * min(1, max(0, xShare));
	t0 = 1.0f - pen;
	t0 = t0 * qbi::min_ (1.0f, qbi::max_ (0.0f, xShare));
	return pen + t0;
}

// vr_melee_bash.qc:406
float VR_Stamina_Effort (Ent self, float xCost, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stamina_Effort);
	float cost, most, before, paid, left, share, lowAt, wasLow, isLow, warn, t0;
	int state, t1;
	if (qvr::fatigue::infinite (PROG_TO_EDICT (self.ofs ())))
	{
		return 1.0f; // (stamcheat: infstamina, paid in full, nothing spent)
	}
	// float cost = max(0, xCost);
	cost = qbi::max_ (0.0f, xCost);
	// float most = VR_Stamina_Max();
	most = qc::VR_Stamina_Max ();
	// float before = VR_Stamina_Left(self);
	before = qc::VR_Stamina_Left (self);
	// float paid = min(before, cost);
	paid = qbi::min_ (before, cost);
	// float left = before - paid;
	left = before - paid;
	// self.vr_stamina_used = most - left;
	t1 = QCPP_ADDRESS (self, fld::vr_stamina_used, 119564);
	QCPP_STOREP (t1, QI (most - left));
	// self.vr_stamina_time = time;
	self.set (&qfields::vr_stamina_time, G->time);
	// self.vr_stamina_said = FALSE;
	self.set (&qfields::vr_stamina_said, 0.0f);
	// float share = 1;
	share = 1.0f;
	// if(cost > 0)
	if (cost > 0.0f)
	{
		// share = paid / cost;
		share = paid / cost;
	}
	// float lowAt = VR_Stamina_LowAt();
	lowAt = qc::VR_Stamina_LowAt ();
	// float wasLow = FALSE;
	wasLow = 0.0f;
	// float isLow = FALSE;
	isLow = 0.0f;
	// if(before <= 0 || (lowAt > 0 && before <= lowAt))
	t0 = before <= 0.0f;
	if (!QI (t0))
	{
		t1 = QI ((lowAt > 0.0f) && (before <= lowAt));
	}
	if (t0 || QF (t1))
	{
		// wasLow = TRUE; // (not `x = a || b`: see the fteqcc notes)
		wasLow = G->TRUE_;
	}
	// if(left <= 0 || (lowAt > 0 && left <= lowAt))
	t0 = left <= 0.0f;
	if (!QI (t0))
	{
		t1 = QI ((lowAt > 0.0f) && (left <= lowAt));
	}
	if (t0 || QF (t1))
	{
		// isLow = TRUE;
		isLow = G->TRUE_;
	}
	// float warn = min(1, max(0, cvar_hget(cvarh_vr_parry_stamina_warn)));
	warn = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_stamina_warn)));
	// if(warn > 0 && isLow && !wasLow)
	if (((warn > 0.0f) && isLow) && (!wasLow))
	{
		// sound(self, CHAN_AUTO, "player/gasp2.wav", 0.8 * warn, ATTN_NORM); // (the hand feels the blow's own buzz)
		qc::sound (self, G->cVR_OffHand, qstr::player_gasp2_wav, 0.800000012f * warn, G->TRUE_);
	}
	// string state = "";
	state = qstr::empty.id ();
	// if(share < 1)
	if (share < 1.0f)
	{
		// state = sprintf(": short, paid %.1f", paid);
		state = bi::sprintf (qstr::short_paid_1f, paid).id ();
		// else if(left <= 0)
	}
	else if (left <= 0.0f)
	{
		// state = ": none left";
		state = qstr::none_left.id ();
		// else if(isLow)
	}
	else if (isLow != 0.0f)
	{
		// state = ": low";
		state = qstr::low.id ();
	}
	// dprint(sprintf("stamina: %g of %g left (%s, -%g)%s\n", rint(left), rint(most), xWhat, cost, state));
	t0 = qbi::rint (left);
	F (OFS_RETURN) = qbi::rint (most);
	bi::dprint (bi::sprintf (qstr::stamina_g_of_g_left_s, t0, F (OFS_RETURN), xWhat, cost, state));
	// return share;
	return share;
}

// vr_melee_bash.qc:458
float VR_ADMelee_VeryHeavy (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADMelee_VeryHeavy);
	float wid, ternary, flags, ternary_77504, t0;
	// float wid = VR_HAND_FIELD(p, xHand, weapon, weapon2);
	if (xHand == G->TRUE_)
	{
		ternary = E (p)->weapon;
	}
	else
	{
		ternary = E (p)->weapon2;
	}
	wid = ternary;
	// float flags = VR_HAND_FIELD(p, xHand, weaponflags, weaponflags2);
	if (xHand == G->TRUE_)
	{
		ternary_77504 = E (p)->weaponflags;
	}
	else
	{
		ternary_77504 = E (p)->weaponflags2;
	}
	flags = ternary_77504;
	// return wid == WID_SWORD && VR_ADMelee_Heavy(VR_ADMelee_Kind(flags));
	t0 = wid == 13.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ADMelee_Heavy (qc::VR_ADMelee_Kind (flags));
	}
	return t0 && F (OFS_RETURN);
}

// vr_melee_bash.qc:469
void VR_HeavyMelee_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HeavyMelee_Frame);
	float slow, ternary, t0;
	// float slow = VR_ADMelee_VeryHeavy(self, cVR_MainHand) || VR_ADMelee_VeryHeavy(self, cVR_OffHand);
	t0 = qc::VR_ADMelee_VeryHeavy (self, G->TRUE_);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_ADMelee_VeryHeavy (self, G->cVR_OffHand);
	}
	slow = t0 || F (OFS_RETURN);
	// self.vr_heavy_move = (slow ? clamp(cvar_hget(cvarh_vr_admelee_heavy_speed), 0.05, 1) : 1) * VR_Embed_TetherShare(self);
	if (slow != 0.0f)
	{
		t0 = qc::clamp (qbi::cvar_hget (G->cvarh_vr_admelee_heavy_speed), 0.0500000007f, 1.0f);
		ternary = t0;
	}
	else
	{
		ternary = 1.0f;
	}
	t0 = ternary * qc::VR_Embed_TetherShare (self);
	self.set (&qfields::vr_heavy_move, t0);
	// };
}

// vr_melee_bash.qc:477
void VR_Stamina_Strike (Ent self, float xHand, Ent b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stamina_Strike);
	float cost, share, t0, t3;
	int what;
	// if(b.mh_stam_paid)
	if (E (b)->mh_stam_paid != 0.0f)
	{
		// return; // (this motion paid as it struck the first thing)
		return;
	}
	// b.mh_stam_paid = TRUE;
	b.set (&qfields::mh_stam_paid, G->TRUE_);
	// b.mh_exhaust = 0;
	b.set (&qfields::mh_exhaust, 0.0f);
	// if(!cvar_hget(cvarh_vr_strike_stamina))
	t0 = qbi::cvar_hget (G->cvarh_vr_strike_stamina);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// float cost = cvar_hget(cvarh_vr_strike_stamina_cost);
	cost = qbi::cvar_hget (G->cvarh_vr_strike_stamina_cost);
	// string what = "a blow, one hand";
	what = qstr::a_blow_one_hand.id ();
	// if(b.mh_thing == VR_MTHING_FIST)
	if (E (b)->mh_thing == G->cVR_OffHand)
	{
		// cost = cvar_hget(cvarh_vr_strike_stamina_punch);
		cost = qbi::cvar_hget (G->cvarh_vr_strike_stamina_punch);
		// what = "a punch";
		what = qstr::a_punch.id ();
		// else if(VRGet2HAiming(self) && VRIsHandEmpty(self, VRGetOtherHand(xHand)))
	}
	else
	{
		t3 = !(!(float)((int)self->vrbits0 & (int)G->FL_MONSTER_));
		if (t3 != 0.0f)
		{
			F (OFS_RETURN) = qc::VRIsHandEmpty (self,
			                                    (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
		}
		if (t3 && F (OFS_RETURN))
		{
			// cost = cvar_hget(cvarh_vr_strike_stamina_cost_2h);
			cost = qbi::cvar_hget (G->cvarh_vr_strike_stamina_cost_2h);
			// what = "a blow, two hands";
			what = qstr::a_blow_two_hands.id ();
		}
		// if(b.mh_thing != VR_MTHING_FIST && VR_ADMelee_VeryHeavy(self, xHand))
	}
	if (E (b)->mh_thing != G->cVR_OffHand && qc::VR_ADMelee_VeryHeavy (self, xHand))
	{
		// cost = cost * max(0, cvar_hget(cvarh_vr_admelee_heavy_stamina));
		cost = cost * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_admelee_heavy_stamina));
		// what = strcat(what, ", very heavy");
		what = bi::strcat (Str (what), qstr::very_heavy).id ();
	}
	// float share = VR_Stamina_Effort(cost, what);
	share = qc::VR_Stamina_Effort (self, cost, Str (what));
	// if(share < 1)
	if (share < 1.0f)
	{
		// b.mh_exhaust = VR_Stamina_Mult(share, cvar_hget(cvarh_vr_stamina_exhausted_damage));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_stamina_exhausted_damage);
		F (OFS_RETURN) = qc::VR_Stamina_Mult (share, F (OFS_RETURN));
		b.set (&qfields::mh_exhaust, F (OFS_RETURN));
		// dprint(sprintf("stamina: the blow deals x%.2f\n", b.mh_exhaust));
		bi::dprint (bi::sprintf (qstr::stamina_the_blow_deals_x_2f, E (b)->mh_exhaust));
	}
	// };
}

// vr_melee_bash.qc:517
void VR_Stamina_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Stamina_Frame);
	float t1 = F (77500); // (read before written on a path: the VM's slot)
	float t0;
	// if(!VR_Stamina_On())
	t0 = qc::VR_Stamina_On ();
	if (!QI (t0))
	{
		// self.vr_stamina_used = 0; // off: rested when turned on
		self.set (&qfields::vr_stamina_used, 0.0f);
		// return;
		return;
	}
	// if(self.vr_stamina_used <= 0 || time - self.vr_stamina_time < max(0, cvar_hget(cvarh_vr_parry_stamina_delay)))
	t0 = self->vr_stamina_used <= 0.0f;
	if (!QI (t0))
	{
		t1 = G->time - self->vr_stamina_time;
		t1 = t1 < qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_stamina_delay));
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(!self.vr_stamina_said)
	if (!QI (self->vr_stamina_said))
	{
		// self.vr_stamina_said = TRUE;
		self.set (&qfields::vr_stamina_said, G->TRUE_);
		// dprint(sprintf("stamina: %g left, coming back (%.2f s after the last parry, shove or blow)\n", rint(VR_Stamina_Left(self)),
		F (OFS_RETURN) = qbi::rint (qc::VR_Stamina_Left (self));
		// time - self.vr_stamina_time));
		bi::dprint (bi::sprintf (qstr::stamina_g_left_coming_back_2f, F (OFS_RETURN), G->time - self->vr_stamina_time));
	}
	// self.vr_stamina_used = max(0, self.vr_stamina_used - max(0, cvar_hget(cvarh_vr_parry_stamina_regen)) * frametime);
	t0 = self->vr_stamina_used;
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_parry_stamina_regen);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	F (OFS_RETURN) = qbi::max_ (0.0f, t0 - (F (OFS_RETURN) * G->frametime));
	self.set (&qfields::vr_stamina_used, F (OFS_RETURN));
	// if(self.vr_stamina_used <= 0)
	if (self->vr_stamina_used <= 0.0f)
	{
		// dprint(sprintf("stamina: rested, %g (%.2f s after the last parry, shove or blow)\n", rint(VR_Stamina_Max()),
		F (OFS_RETURN) = qbi::rint (qc::VR_Stamina_Max ());
		// time - self.vr_stamina_time));
		bi::dprint (bi::sprintf (qstr::stamina_rested_g_2f_s_after, F (OFS_RETURN), G->time - self->vr_stamina_time));
	}
	// };
}

// vr_melee_bash.qc:543
void VR_Counter_Open (Ent p, float hand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Counter_Open);
	float window, ternary, t0;
	int ternary_77504;
	// float window = cvar_hget(cvarh_vr_counter_window) * VR_Parry_TimingShare(); // (a directional parry early or late: shorter)
	t0 = qbi::cvar_hget (G->cvarh_vr_counter_window);
	window = t0 * qc::VR_Parry_TimingShare ();
	// if(!cvar_hget(cvarh_vr_counter) || window <= 0)
	t0 = !qbi::cvar_hget (G->cvarh_vr_counter);
	if (t0 || (window <= 0.0f))
	{
		// return;
		return;
	}
	// p.vr_counter_since = time;
	p.set (&qfields::vr_counter_since, G->time);
	// p.vr_counter_until = time + window;
	p.set (&qfields::vr_counter_until, G->time + window);
	// p.vr_counter_pulse_at = time + VR_COUNTER_PULSE_FIRST;
	p.set (&qfields::vr_counter_pulse_at, G->time + G->VR_MELEE_POMMEL_RUN_);
	// sound(p, hand >= 0 ? VRGetHandChannel(hand) : CHAN_AUTO, "vr/counter_open.wav", ..., ATTN_NORM);
	// (each player's own volume, applied by his client: vr/vr_ownvolume_wire.hpp)
	if (hand >= 0.0f)
	{
		ternary = (G->FL_CLIENT_ * (hand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (hand == G->cVR_OffHand));
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	qc::sound (p, ternary, qstr::vr_counter_open_wav, qvr::ownvolume::counterSent, G->TRUE_ + qvr::ownvolume::mark);
	// dprint(sprintf("counter: open for %.2f s (%s)\n", window, hand < 0 ? "crossed arms" : sprintf("hand %g", hand)));
	if (hand < 0.0f)
	{
		ternary_77504 = qstr::crossed_arms.id ();
	}
	else
	{
		ternary_77504 = bi::sprintf (qstr::hand_g, hand).id ();
	}
	bi::dprint (bi::sprintf (qstr::counter_open_for_2f_s_s, window, ternary_77504));
	// };
}

// vr_melee_bash.qc:562
float VR_Counter_Ready (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Counter_Ready);
	float t0;
	// return self.vr_counter_until > time && cvar_hget(cvarh_vr_counter);
	t0 = self->vr_counter_until > G->time;
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_counter);
	}
	return t0 && F (OFS_RETURN);
}

// vr_melee_bash.qc:569
float VR_Counter_Use (Ent self, Str xWhat, Ent xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Counter_Use);
	float mult;
	// float mult = max(0.1, cvar_hget(cvarh_vr_counter_damage));
	mult = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_counter_damage));
	// time - self.vr_counter_since));
	bi::dprint (
	    bi::sprintf (qstr::counter_s_on_s_x_2f, xWhat, E (xOn)->classname.bits (), mult, G->time - self->vr_counter_since));
	// self.vr_counter_until = 0;
	self.set (&qfields::vr_counter_until, 0.0f);
	// VR_Highlight_Counter(xWhat, xOn);
	qc::VR_Highlight_Counter (self, xWhat, xOn);
	// sound(self, CHAN_AUTO, "vr/counter.wav", ..., ATTN_NORM);
	// (each player's own volume, applied by his client: vr/vr_ownvolume_wire.hpp)
	qc::sound (self, G->cVR_OffHand, qstr::vr_counter_wav, qvr::ownvolume::counterSent, G->TRUE_ + qvr::ownvolume::mark);
	// return mult;
	return mult;
}

// vr_melee_bash.qc:585
float VR_Counter_Left (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Counter_Left);
	float t0;
	// if(p.vr_counter_until <= time)
	if (E (p)->vr_counter_until <= G->time)
	{
		// return 0;
		return 0.0f;
	}
	// return min(1, (p.vr_counter_until - time) / max(0.01, p.vr_counter_until - p.vr_counter_since));
	t0 = E (p)->vr_counter_until - G->time;
	t0 = t0 / qbi::max_ (0.00999999978f, E (p)->vr_counter_until - E (p)->vr_counter_since);
	return qbi::min_ (1.0f, t0);
}

// vr_melee_bash.qc:595
void VR_Counter_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Counter_Frame);
	float left, strength, amp;
	// if(self.vr_counter_until <= 0)
	if (self->vr_counter_until <= 0.0f)
	{
		// return;
		return;
	}
	// if(time >= self.vr_counter_until || !cvar_hget(cvarh_vr_counter))
	if (G->time >= self->vr_counter_until || !qbi::cvar_hget (G->cvarh_vr_counter))
	{
		// self.vr_counter_until = 0;
		self.set (&qfields::vr_counter_until, 0.0f);
		// dprint(sprintf("counter: closed unused (%.2f s after the parry)\n", time - self.vr_counter_since));
		bi::dprint (bi::sprintf (qstr::counter_closed_unused_2f_s_after, G->time - self->vr_counter_since));
		// return;
		return;
	}
	// float left = VR_Counter_Left(self);
	left = qc::VR_Counter_Left (self);
	// float strength = min(1, max(0, cvar_hget(cvarh_vr_counter_haptic)));
	strength = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_counter_haptic)));
	// if(strength > 0 && time >= self.vr_counter_pulse_at)
	if (strength > 0.0f && G->time >= self->vr_counter_pulse_at)
	{
		// self.vr_counter_pulse_at = time + VR_COUNTER_PULSE_EVERY;
		self.set (&qfields::vr_counter_pulse_at, G->time + G->VR_COUNTER_PULSE_EVERY_);
		// float amp = strength * (0.15 + 0.25 * left);
		amp = strength * (0.150000006f + (0.25f * left));
		// haptic(cVR_MainHand, 0.0, 0.04, 160, amp);
		bi::haptic (G->TRUE_, 0.0f, 0.0399999991f, 160.0f, amp);
		// haptic(cVR_OffHand, 0.0, 0.04, 160, amp);
		bi::haptic (G->cVR_OffHand, 0.0f, 0.0399999991f, 160.0f, amp);
	}
	// };
}

// vr_melee_bash.qc:624
void VR_Melee_Hud (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Hud);
	float hud, left, oneCost, t0, t1;
	// float hud = 0;
	hud = 0.0f;
	// if(VR_Stamina_On())
	t0 = qc::VR_Stamina_On () != 0.0f;
	if (QI (t0))
	{
		// float left = VR_Stamina_Left(self);
		left = qc::VR_Stamina_Left (self);
		// float oneCost = VR_Stamina_LowAt();
		oneCost = qc::VR_Stamina_LowAt ();
		// hud = 128 + min(100, ceil(100 * left / VR_Stamina_Max()));
		t0 = 100.0f * left;
		hud = 128.0f + qbi::min_ (100.0f, qbi::ceil (t0 / qc::VR_Stamina_Max ()));
		// if(left > 0 && oneCost > 0 && left <= oneCost)
		t0 = (left > 0.0f) && (oneCost > 0.0f);
		t1 = left <= oneCost;
		if (t0 && t1)
		{
			// hud = hud + 256;
			hud = hud + 256.0f;
		}
		// if(self.vr_stamina_used > 0 && time - self.vr_stamina_time >= max(0, cvar_hget(cvarh_vr_parry_stamina_delay)))
		t0 = self->vr_stamina_used > 0.0f;
		if (QI (t0))
		{
			t1 = G->time - self->vr_stamina_time;
			t1 = t1 >= qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_stamina_delay));
		}
		if (t0 && t1)
		{
			// hud = hud + 512;
			hud = hud + 512.0f;
		}
		// if(self.vr_climb_drain)
		if (self->vr_climb_drain != 0.0f)
		{
			// hud = hud + 65536; // hanging drains it
			hud = hud + 65536.0f;
		}
		// self.vr_melee_hud = hud + 1024 * ceil(63 * VR_Counter_Left(self));
	}
	t0 = 1024.0f * qbi::ceil (63.0f * qc::VR_Counter_Left (self));
	self.set (&qfields::vr_melee_hud, hud + t0);
	// };
}

// vr_melee_bash.qc:651
void VR_Parry_TestBlow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_TestBlow);
	float t1 = F (79205); // (read before written on a path: the VM's slot)
	float bestDist, t0;
	int best, e;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 150;
	bestDist = 150.0f;
	// entity e = findradius(self.origin, 150);
	RadiusList inRange (E (G->self)->origin, 150.0f);
	e = inRange.next ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.health > 0 && (e.flags & FL_MONSTER) && VR_Parry_MeleeMonster(e) && vlen(e.origin - self.origin) <= bestDist)
		t0 = E (e)->health > 0.0f;
		if (QI (t0))
		{
			t1 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
		}
		t0 = (t0 && t1) && qc::VR_Parry_MeleeMonster (Ent (e));
		if (QI (t0))
		{
			t1 = qbi::vlen (E (e)->origin - E (G->self)->origin) <= bestDist;
		}
		if (t0 && t1)
		{
			// best = e;
			best = e;
			// bestDist = vlen(e.origin - self.origin);
			bestDist = qbi::vlen (E (e)->origin - E (G->self)->origin);
		}
		// e = e.chain;
		e = inRange.next ();
	}
	// }
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// dprint("parry test: no monster that strikes in melee within 150 units\n");
		bi::dprint (qstr::parry_test_no_monster_that_strikes);
		// return;
		return;
	}
	// dprint(sprintf("parry test: %s strikes, %.0f units away\n", best.classname, bestDist));
	bi::dprint (bi::sprintf (qstr::parry_test_s_strikes_0f_units, E (best)->classname.bits (), bestDist));
	// T_Damage(self, best, best, 10);
	qc::T_Damage (G->self, Ent (best), Ent (best), 10.0f);
	// };
}

// vr_melee_bash.qc:680
float VR_Bash_Stance (Ent self, float xHand, Ent b, glm::vec3 xForward)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Bash_Stance);
	float ternary, t0, t1;
	// if(b.mh_thing == VR_MTHING_NONE)
	if (E (b)->mh_thing == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return 0;
		return 0.0f;
	}
	// if(b.mh_thing == VR_MTHING_FIST)
	if (E (b)->mh_thing == G->cVR_OffHand)
	{
		// if(VR_Melee_OpenHand(xHand) && VR_Melee_Palm(xHand) * xForward > VR_BASH_PALM)
		t0 = qc::VR_Melee_OpenHand (self, xHand);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = qdot (qc::VR_Melee_Palm (self, xHand), xForward);
			t1 = t1 > G->VR_MELEE_POMMEL_SWORD_;
		}
		if (t0 && t1)
		{
			// return 2;
			return 2.0f;
		}
		// return 0;
		return 0.0f;
	}
	// return VR_Parry_Blocks(self, xHand, xForward) ? 1 : 0;
	t0 = qc::VR_Parry_Blocks (self, xHand, xForward) != 0.0f;
	if (QI (t0))
	{
		ternary = 1.0f;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_melee_bash.qc:698
glm::vec3 VR_Bash_PushVel (Ent b)
{
	const FnFrame frame (fnum::VR_Bash_PushVel);
	// if(b.mh_stance == 2)
	if (E (b)->mh_stance == 2.0f)
	{
		// return b.mh_vgrip;
		return E (b)->mh_vgrip;
	}
	// return (b.mh_vnear + b.mh_vfar) * 0.5;
	return (E (b)->mh_vnear + E (b)->mh_vfar) * 0.5f;
}

// vr_melee_bash.qc:709
float VR_Bash_Extends (float xHand, Ent b, glm::vec3 v, glm::vec3 xFwd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Bash_Extends);
	float t0;
	// return v * VR_Melee_ArmOut(xHand, b, xFwd) >= vlen(v) * VR_BASH_PALM_RADIAL;
	t0 = qdot (v, qc::VR_Melee_ArmOut (xHand, b, xFwd));
	return t0 >= (qbi::vlen (v) * G->VR_BASH_PALM_RADIAL_);
}

// vr_melee_bash.qc:717
float VR_Bash_TorchPushing (Ent self, float xHand, Ent b, glm::vec3 xFwd, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Bash_TorchPushing);
	float t1 = F (79205); // (read before written on a path: the VM's slot)
	float ahead, t0;
	glm::vec3 v;
	// if(!b.mh_fresh || !VR_Melee_HoldsTorch(self, xHand) || b.mh_thing != VR_MTHING_FIST)
	t0 = !E (b)->mh_fresh;
	if (!QI (t0))
	{
		t1 = !qc::VR_Melee_HoldsTorch (self, xHand);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing != G->cVR_OffHand;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector v = b.mh_vgrip;
	v = E (b)->mh_vgrip;
	// if(!VR_Bash_Extends(xHand, b, v, xFwd))
	t0 = qc::VR_Bash_Extends (xHand, b, v, xFwd);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// xSpeed = xSpeed * max(0.1, cvar_hget(cvarh_vr_shove_speed)) / max(0.1, cvar_hget(cvarh_vr_bash_speed));
	t0 = xSpeed * qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_shove_speed));
	xSpeed = t0 / qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_bash_speed));
	// float ahead = v * xFwd;
	ahead = qdot (v, xFwd);
	// return ahead >= xSpeed && ahead >= vlen(v) * VR_BASH_AHEAD;
	t0 = ahead >= xSpeed;
	if (QI (t0))
	{
		t1 = ahead >= (qbi::vlen (v) * G->VR_BLADE_FROM_AXE_);
	}
	return t0 && t1;
}

// vr_melee_bash.qc:735
float VR_Bash_Pushing (Ent self, float xHand, Ent b, glm::vec3 xFwd, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Bash_Pushing);
	float t1 = F (79205); // (read before written on a path: the VM's slot)
	float an, af, ahead, t0;
	glm::vec3 v, palm;
	// if(b.mh_stance == 2)
	if (E (b)->mh_stance == 2.0f)
	{
		// v = b.mh_vgrip;
		v = E (b)->mh_vgrip;
		// vector palm = VR_Blow_ToPlaySpace(VR_Melee_Palm(xHand));
		palm = qc::VR_Blow_ToPlaySpace (self, qc::VR_Melee_Palm (self, xHand));
		// if(v * palm < vlen(v) * VR_BASH_PALM_ALONG)
		t0 = qdot (v, palm);
		t1 = qbi::vlen (v) * G->VR_SLAP_RADIAL_;
		if (t0 < t1)
		{
			// return FALSE;
			return 0.0f;
		}
		// if(!VR_Bash_Extends(xHand, b, v, xFwd))
		t0 = qc::VR_Bash_Extends (xHand, b, v, xFwd);
		if (!QI (t0))
		{
			// return FALSE;
			return 0.0f;
		}
		// xSpeed = xSpeed * max(0.1, cvar_hget(cvarh_vr_shove_speed)) / max(0.1, cvar_hget(cvarh_vr_bash_speed));
		t0 = xSpeed * qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_shove_speed));
		xSpeed = t0 / qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_bash_speed));
		// else
		// v = (b.mh_vnear + b.mh_vfar) * 0.5;
	}
	else
	{
		v = (E (b)->mh_vnear + E (b)->mh_vfar) * 0.5f;
		// float an = b.mh_vnear * xFwd;
		an = qdot (E (b)->mh_vnear, xFwd);
		// float af = b.mh_vfar * xFwd;
		af = qdot (E (b)->mh_vfar, xFwd);
		// if(an < vlen(b.mh_vnear) * VR_BASH_END_AHEAD || af < vlen(b.mh_vfar) * VR_BASH_END_AHEAD ||
		t0 = an < (qbi::vlen (E (b)->mh_vnear) * G->VR_BLADE_FROM_AXE_);
		if (!QI (t0))
		{
			t1 = af < (qbi::vlen (E (b)->mh_vfar) * G->VR_BLADE_FROM_AXE_);
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			// min(an, af) < xSpeed * VR_BASH_END_SPEED)
			t1 = qbi::min_ (an, af) < (xSpeed * G->VR_RAGDOLL_LETGO_SPARE_);
		}
		if (t0 || t1)
		{
			// return FALSE;
			return 0.0f;
		}
		// float ahead = v * xFwd;
	}
	ahead = qdot (v, xFwd);
	// return ahead >= xSpeed && ahead >= vlen(v) * VR_BASH_AHEAD;
	t0 = ahead >= xSpeed;
	if (QI (t0))
	{
		t1 = ahead >= (qbi::vlen (v) * G->VR_BLADE_FROM_AXE_);
	}
	return t0 && t1;
}

// vr_melee_bash.qc:777
float VR_Bash_Find (Ent self, float xHand, Ent b, glm::vec3 xForward)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Bash_Find);
	float lc, hits;
	// float lc = lagcompbegin(self);
	lc = bi::lagcompbegin (self);
	// float hits = VR_Bash_FindNow(xHand, b, xForward);
	hits = qc::VR_Bash_FindNow (self, xHand, b, xForward);
	// if(lc)
	if (lc != 0.0f)
	{
		// lagcompend();
		bi::lagcompend ();
	}
	// return hits;
	return hits;
}

// vr_melee_bash.qc:788
float VR_Bash_FindNow (Ent self, float, Ent b, glm::vec3 xForward)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Bash_FindNow);
	float t2 = F (79206); // (read before written on a path: the VM's slot)
	float reach, ternary, pad, ternary_77513, hits, precise, boxPad, k, t0, t1;
	int e;
	glm::vec3 a, c, lo, hi, off, v0;
	bool t3;
	// vector a = b.mh_near;
	a = E (b)->mh_near;
	// vector c = b.mh_far;
	c = E (b)->mh_far;
	// if(b.mh_stance == 2)
	if (E (b)->mh_stance == 2.0f)
	{
		// a = b.mh_grip - xForward * 2 - vr_bash_across;
		a = (E (b)->mh_grip - (xForward * 2.0f)) - G->vr_bash_across;
		// c = b.mh_grip + xForward * 2 + vr_bash_across;
		c = (E (b)->mh_grip + (xForward * 2.0f)) + G->vr_bash_across;
	}
	// float reach = VR_BASH_REACH * VRMetersToUnits() * (vr_bash_reach_mul > 0 ? vr_bash_reach_mul : 1);
	F (OFS_RETURN) = qc::VRMetersToUnits ();
	t0 = G->VR_BLADE_FROM_AXE_ * F (OFS_RETURN);
	if (G->vr_bash_reach_mul > 0.0f)
	{
		ternary = G->vr_bash_reach_mul;
	}
	else
	{
		ternary = 1.0f;
	}
	reach = t0 * ternary;
	// float pad = 6 * (vr_bash_pad_mul > 0 ? vr_bash_pad_mul : 1);
	if (G->vr_bash_pad_mul > 0.0f)
	{
		ternary_77513 = G->vr_bash_pad_mul;
	}
	else
	{
		ternary_77513 = 1.0f;
	}
	pad = 6.0f * ternary_77513;
	// float hits = 0;
	hits = 0.0f;
	// vr_bash_victims = world;
	G->vr_bash_victims = G->world;
	// entity e = findradius((a + c) * 0.5 + xForward * reach * 0.5, reach + vlen(c - a) * 0.5 + 64);
	v0 = ((a + c) * 0.5f) + ((xForward * reach) * 0.5f);
	t0 = qbi::vlen (c - a) * 0.5f;
	RadiusList inRange (v0, (reach + t0) + 64.0f);
	e = inRange.next ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e != self && e.takedamage && e.health > 0 && e.vr_bash_mark != time &&
		t1 = E (e)->takedamage;
		t0 = (e != self.ofs ()) && t1;
		if (QI (t0))
		{
			t1 = E (e)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (e)->vr_bash_mark != G->time;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// ((e.flags & FL_MONSTER) || ((e.flags & FL_CLIENT) && (coop || deathmatch))))
			t1 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
			t2 = t1 != 0.0f;
			if (!QI (t2))
			{
				t2 = (float)((int)E (e)->flags & (int)G->FL_CLIENT_);
				t3 = t2 != 0.0f;
				if (t3)
				{
					t3 = G->coop || G->deathmatch;
				}
				t2 = t2 && t3;
			}
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			// float precise = hitmodel_target(e);
			precise = bi::hitmodel_target (Ent (e));
			// float boxPad = pad;
			boxPad = pad;
			// if(precise)
			if (precise != 0.0f)
			{
				// boxPad = pad + VR_HITMODEL_REACH;
				boxPad = pad + G->HIT_NEAR_;
			}
			// vector lo = e.origin + e.mins - '1 1 1' * boxPad;
			v0 = E (e)->origin + E (e)->mins;
			lo = v0 - (glm::vec3 (1.0f, 1.0f, 1.0f) * boxPad);
			// vector hi = e.origin + e.maxs + '1 1 1' * boxPad;
			v0 = E (e)->origin + E (e)->maxs;
			hi = v0 + (glm::vec3 (1.0f, 1.0f, 1.0f) * boxPad);
			// for(k = 0; k <= 3; ++k)
			k = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(k <= 3.0f))
					break;
				// vector off = xForward * (reach * k / 3);
				off = xForward * ((reach * k) / 3.0f);
				// if(VR_SegmentBox(a + off, c + off, lo, hi) >= 0 &&
				t0 = qc::VR_SegmentBox (a + off, c + off, lo, hi) >= 0.0f;
				if (QI (t0))
				{
					// (!precise || hitmodel_segment(e, a + off, c + off, pad, HITCLASS_MELEE) >= 0))
					t1 = !precise;
					if (!QI (t1))
					{
						t2 = bi::hitmodel_segment (Ent (e), a + off, c + off, pad, G->VR_ATT_DAGGER_) >= 0.0f;
					}
					t1 = t1 || t2;
					// stagger2: one staggering as a ragdoll (.vr_knockdown 1, .vr_kd_stagger) met by its box alone: its
					// model's test missed it at every step (a grunt backpedaling, the flat shove's hands at its chest), so a
					// second blow while it staggered met nothing (VR_Knockdown_Restagger's).
					t1 = t1 || (E (e)->vr_knockdown == 1.0f && E (e)->vr_kd_stagger != 0.0f);
				}
				if (t0 && t1)
				{
					// e.vr_bash_mark = time;
					Ent (e).set (&qfields::vr_bash_mark, G->time);
					// e.vr_bash_next = vr_bash_victims;
					Ent (e).set (&qfields::vr_bash_next, G->vr_bash_victims);
					// vr_bash_victims = e;
					G->vr_bash_victims = Ent (e);
					// hits = hits + 1;
					hits = hits + 1.0f;
					// break;
					break;
				}
				// }
				k = k + 1.0f;
			}
		}
		// e = e.chain;
		e = inRange.next ();
	}
	// }
	// return hits;
	return hits;
}

// vr_melee_bash.qc:839
float VR_Shove_HandsPush (float xBoth)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shove_HandsPush);
	float ternary;
	// return max(0, cvar_hget(xBoth ? cvarh_vr_shove_push_twohand : cvarh_vr_shove_push_onehand));
	if (xBoth != 0.0f)
	{
		ternary = G->cvarh_vr_shove_push_twohand;
	}
	else
	{
		ternary = G->cvarh_vr_shove_push_onehand;
	}
	return qbi::max_ (0.0f, qbi::cvar_hget (ternary));
}

// vr_melee_bash.qc:853
float VR_Knockdown_Surprised (Ent e, Ent by, glm::vec3 xForward)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Knockdown_Surprised);
	float t2 = F (79205); // (read before written on a path: the VM's slot)
	float half, ternary, t1;
	glm::vec3 f;
	// if(!cvar_hget(cvarh_vr_knockdown_surprise) || !(e.flags & FL_MONSTER) || e.health <= 0)
	t1 = !qbi::cvar_hget (G->cvarh_vr_knockdown_surprise);
	if (!QI (t1))
	{
		t2 = !(float)((int)E (e)->flags & (int)G->FL_MONSTER_);
	}
	if ((t1 || t2) || E (e)->health <= 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// if(e.enemy != by)
	if (E (e)->enemy != by)
	{
		// return 1;
		return 1.0f;
	}
	// float half = cvar_hget(cvarh_vr_knockdown_surprise_angle);
	half = qbi::cvar_hget (G->cvarh_vr_knockdown_surprise_angle);
	// vector f = xForward;
	f = xForward;
	// f_z = 0;
	f.z = 0.0f;
	// if(half <= 0 || f == '0 0 0')
	if ((half <= 0.0f) || qveq (f, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return 0;
		return 0.0f;
	}
	// return fabs(anglemod(vectoyaw(f) - e.angles_y + 180) - 180) <= half ? 2 : 0;
	bi::vectoyaw (f);
	t1 = qbi::fabs (bi::anglemod ((F (OFS_RETURN) - E (e)->angles.y) + 180.0f) - 180.0f) <= half;
	if (QI (t1))
	{
		ternary = 2.0f;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// Whether a kick on `xEnt` is one on the level: the world or a brush entity (a door, a button), not a loose prop.
static bool VR_FlatKick_OnBrush (int xEnt)
{
	QCPP_VM ();
	return xEnt == G->world.ofs () ||
	       (E (xEnt)->solid == 4.0f && !qvr::box3d::isBox3DProp (NUM_FOR_EDICT (PROG_TO_EDICT (xEnt))));
}

// kicksound (a player, 2026-12-22: "The kick sound is weird when you hit a wall": a body's soft slap over a bullet's hit,
// a ricochet on metal): the sound of the kick's foot on what it met at `xAt` (its surface, normal `xNormal`), one blow:
// the level (VR_FlatKick_OnBrush) the wall jump's impact on its material, from there, a little louder; a loose thing that
// takes no damage the wall jump's off a prop (its own material); the rest (a crate, a body) a fist's hit and its layer.
static void VR_FlatKick_Sound (int xEnt, glm::vec3 xAt, glm::vec3 xNormal)
{
	QCPP_VM ();
	constexpr float overWallJump = 1.25f;
	const float volume = qbi::min_ (1.0f, qbi::max_ (0.0f, qvr::vr_walljump_volume.value) * overWallJump);
	qvr::flatkick::GameReport& report = qvr::flatkick::gameReport ();
	edict_t* const ent = PROG_TO_EDICT (xEnt);
	report.wallSounds = 0;
	report.wallMaterial = "";
	bool thing = false; // (a crate, a body)
	if (VR_FlatKick_OnBrush (xEnt))
	{
		edict_t* const wall = xEnt == G->world.ofs () ? nullptr : ent;
		report.wallMaterial = qvr::physsound::wallKick (G->self.ed (), xAt, xNormal, wall, volume, report.wallSounds);
	}
	else if (E (xEnt)->takedamage == 0.0f)
	{
		report.wallMaterial = qvr::physsound::wallKickOff (G->self.ed (), xAt, ent, volume, report.wallSounds);
	}
	else
	{
		thing = true;
	}
	if (report.wallSounds > 0)
	{
		return;
	}
	// (Physics Sounds at 0 (vr_physsound) silences the wall jump's impact: the fist's hit alone then, not the dust's
	// ricochet with no blow under it.)
	const float chan = G->QVR_HS_RIGHT_UPPER_HOLSTER_; // (the off hand's channel: the kick's blow is the off hand's shove)
	const game::Str snd = qc::VR_Melee_HitSoundOn (game::self (), Ent (xEnt), qstr::fisthit_wav, G->cVR_OffHand);
	qc::VR_SoundVaried (G->self, chan, Str (snd), 1.0f, G->TRUE_);
	if (thing)
	{
		qc::VR_Blunt_HitLayer (G->self, chan, Ent (xEnt));
	}
}

// kickmelee2 (his words 2026-12-01: the kick and the jump-kick "should share the same code paths and interactions as other
// melee attacks such as punches, but with the added effect of shoving enemies as they do now"): the kick's foot met `xEnt`
// (a monster, a player, a crate) at `xAt` going `xFwd` for `xDmg`: a punch's hit (W_FistMelee's) with the foot for its hand
// (VR_HAND_FOOT, its own blow: an unarmed blunt punch at the kick's strike speed, vr_flat_kick_strike_speed): the fist's
// sound on what it met (its material), the blunt hit layer, the blood, then T_Damage_VRMelee as a melee hit (the hit zone's
// damage, teeth, a face blow's choke, a blunt head pop or limb, the gore, the melee stagger); no held weapon's (the paths
// reading a hand's weapon skip hands under 0) and no melee push (the kick's shove is its push: VR_Bash_Hit).
// Whether it hurt (T_Damage_VRMelee's).
float VR_FlatKick_Melee (int xEnt, glm::vec3 xAt, glm::vec3 xFwd, float xDmg)
{
	QCPP_VM ();
	const Ent b = qc::VR_Blow (game::self (), qc::VR_HAND_FOOT);
	b.set (&qfields::mh_kind, G->QVR_HS_LEFT_SHOULDER_HOLSTER_); // (VR_MKIND_PUNCH)
	b.set (&qfields::mh_thing, G->cVR_OffHand); // (VR_MTHING_FIST)
	b.set (&qfields::mh_wid, 0.0f); // (WID_FIST)
	b.set (&qfields::mh_speed, qvr::flatkick::gameStrikeSpeed ());
	b.set (&qfields::mh_dmgspeed, 0.0f);
	b.set (&qfields::mh_c_ent, Ent (xEnt));
	b.set (&qfields::mh_c_pos, xAt);
	b.set (&qfields::mh_c_dir, xFwd);
	b.set (&qfields::mh_way, Str (PR_SetEngineString ("kick")));
	const float bluntWas = G->vr_melee_blunt;
	const float slapWas = G->vr_melee_slap;
	const float blowHandWas = G->vr_melee_blowhand;
	G->vr_melee_blunt = G->TRUE_;
	G->vr_melee_slap = G->cVR_OffHand;
	G->vr_sgib_at = xAt;
	G->vr_melee_blowhand = 0.0f; // (no held prop's impact rule)
	qc::VR_Hit_Begin (G->TRUE_, qc::VR_HAND_FOOT, xAt, xFwd); // (QVR_HITKIND_MELEE)
	// kicks (his words 2026-12-03: "Like shoving, frontal kicks on enemies should not cause bleeding wounds and blood
	// fountains ... Stomping, however, should still cause bleeding"): the front kick and the jump kick a blunt hit that
	// draws no blood (hit_nobleed: no wound, no blood stream, no blood splash); a stomp's still bleeds.
	const bool bloodless = !flatStompHit.get ();
	if (bloodless)
	{
		G->hit_nobleed = G->TRUE_;
	}
	if (!flatStompHit.get ()) // (stomp3: a stomp's sound is its material's, VR_FlatStomp's physsound::stomp)
	{
		VR_FlatKick_Sound (xEnt, xAt, -xFwd); // (a wall's face met going xFwd: back along it)
	}
	Ent (xEnt).set (&qfields::axhitme, 1.0f);
	if (!bloodless)
	{
		qc::VR_HitBloodSplash (Ent (xEnt), xAt - (xFwd * 4.0f), xDmg);
	}
	qvr::flatkick::GameReport& report = qvr::flatkick::gameReport ();
	report.footMelee++;
	const float blowsWas = G->vr_melee_blows;
	const float healthWas = E (xEnt)->health;
	report.footAsked = xDmg;
	report.footPlates = E (xEnt)->vr_ar_type;
	const int entNum = NUM_FOR_EDICT (PROG_TO_EDICT (xEnt));
	const int woundsWas = qvr::progs::woundEventsOn (entNum);
	const float r = qc::T_Damage_VRMelee (Ent (xEnt), G->self, G->self, xDmg); // (last: an explosive box removed by it)
	report.footWounds = qvr::progs::woundEventsOn (entNum) - woundsWas;
	report.footLanded += (G->vr_melee_blows > blowsWas && G->vr_melee_blow_on.ofs () == xEnt) ? 1 : 0;
	report.footZone = G->hit_time == G->time ? G->hit_zone : -1.0f;
	report.footDamage = healthWas - E (xEnt)->health;
	report.footPlated = report.footPlates > 0.0f ? G->vr_ar_last_save : 0.0f; // (VR_AgArmor_Damage sets it when plated)
	qc::VR_Hit_End ();
	G->vr_melee_blunt = bluntWas;
	G->vr_melee_slap = slapWas;
	G->vr_melee_blowhand = blowHandWas;
	return r;
}

// Where a shove comes from: the headset's arms (its bashes, and any kick, too) or the flat screen's shove key, which may
// come every 0.4 s and so stops a monster for less.
enum class ShoveSource
{
	Headset,
	FlatShove
};
struct ShoveBlow
{
	glm::vec3 way;
	float damage; // the pain's
	float pause; // seconds before it attacks again
	float push; // the knockdown's
	float kind; // QVR_HITKIND_SHOVE or _BASH
	float hand; // -1: both
	ShoveSource source;
};

// What a shove does to `e` beside its damage and its push, VR and flat alike (the user, 2026-12-22: "the same code paths
// should be reused"): its attack broken off, a pause before the next one, and the knockdown's roll. The flat shove breaks a
// humanoid's attack by the parry's short hold instead, and leaves the heavy ones (a shambler, a vore, the bosses) alone.
static void VR_Shove_React (Ent e, const ShoveBlow& blow)
{
	QCPP_VM ();
	constexpr float holdTime = 0.28f, holdAgainTime = 0.14f; // seconds; the second for one held under `holdAgain` before
	constexpr float holdAgain = 1.2f;
	constexpr float heavySize = 2.0f; // VR_FoeGrab_Size's
	const Ent by = G->self;
	const int flags = (int)e->flags;
	const bool standing = e->health > 0.0f && !e->vr_knockdown && !(flags & (int)G->FL_CLIENT_);
	const bool flat = blow.source == ShoveSource::FlatShove;
	if (standing && flat && (flags & (int)G->FL_MONSTER_) && qc::VR_Teeth_Humanoid (e) != 0.0f &&
	    qc::VR_Decap_IsZombie (e) == 0.0f)
	{
		if (e->vr_parry_stagger_until <= G->time)
		{
			const float last = e->vr_parry_stagger_start;
			const float duration = last > 0 && G->time - last < holdAgain ? holdAgainTime : holdTime;
			// Reuse the animation interrupt without a parry's ragdoll roll or rewards.
			const float previous = G->vr_parry_noragdoll;
			const float nofall = G->vr_parry_rag_nofall;
			const float reported = G->vr_parry_last_stagger;
			G->vr_parry_noragdoll = 1;
			qc::VR_Parry_InterruptFor (e, by, duration * (G->vr_bash_exhaust_dmg > 0 ? G->vr_bash_exhaust_push : 1.f));
			G->vr_parry_noragdoll = previous;
			G->vr_parry_rag_nofall = nofall;
			G->vr_parry_last_stagger = reported;
		}
	}
	else if (standing && (!flat || ((flags & (int)G->FL_MONSTER_) && qc::VR_FoeGrab_Size (e) < heavySize)))
	{
		if (e->th_pain)
		{
			const SelfScope selfScope (e);
			e.set (&qfields::pain_finished, 0.0f);
			QCALLD (e->th_pain, by, blow.damage);
			// (The flat shove's pause is short: it never brings an attack due later forward.)
			const float until = G->time + blow.pause;
			e.set (&qfields::attack_finished, flat ? qbi::max_ (e->attack_finished, until) : until);
		}
		else if (qc::VR_AD_Code (e) != 0.0f)
		{
			qc::VR_AD_Pain (e, by, blow.damage, blow.pause); // AD support: AD's pain function (vr_ad_monsters.qc)
		}
	}
	if (qc::VR_Knockdown_GetUpShove (e, blow.way, blow.push) == 0.0f)
	{
		qc::VR_Knockdown_Try (e, blow.way, blow.kind, blow.hand, blow.push);
	}
}

// vr_melee_bash.qc:875
void VR_Bash_Hit (Ent e, glm::vec3 xAt, glm::vec3 xForward, float xKind, float xHand, float xScale, float xPush)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Bash_Hit);
	float push, dmg, stagger, run, ternary, knock, pushSpeed, carried, speedUp, ternary_77525, hands, t0, t3;
	glm::vec3 way, runVel;
	// vr_kd_surprise = VR_Knockdown_Surprised(e, self, xForward);
	G->vr_kd_surprise = qc::VR_Knockdown_Surprised (e, G->self, xForward);
	// if(self.flags & FL_CLIENT)
	if ((float)((int)E (G->self)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// self.vr_blow_time = time; // (bullet time's screen tap: vr_bullettime_tap_blow_quiet)
		game::self ().set (&qfields::vr_blow_time, G->time);
	}
	// float push = cvar_hget(cvarh_vr_bash_push) * xPush;
	push = qbi::cvar_hget (G->cvarh_vr_bash_push) * xPush;
	// float dmg = cvar_hget(cvarh_vr_bash_damage) * xScale;
	dmg = qbi::cvar_hget (G->cvarh_vr_bash_damage) * xScale;
	// float stagger = xScale;
	stagger = xScale;
	// if(vr_bash_exhaust_dmg > 0)
	if (G->vr_bash_exhaust_dmg > 0.0f)
	{
		// dmg = dmg * vr_bash_exhaust_dmg;
		dmg = dmg * G->vr_bash_exhaust_dmg;
		// push = push * vr_bash_exhaust_push;
		push = push * G->vr_bash_exhaust_push;
		// stagger = stagger * vr_bash_exhaust_push;
		stagger = stagger * G->vr_bash_exhaust_push;
	}
	// if(e.flags & FL_MONSTER)
	if ((float)((int)E (e)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// push = push * max(0, monstergroupget(e, MGP_PUSH)); // (its monster group's Shove Push: Combat > Monster Groups)
		push = push * qbi::max_ (0.0f, bi::monstergroupget (e, G->IID_EMPATHY_SHIELDS_));
	}
	// (kickmelee2: the kick's foot on the body is a punch's melee hit, VR_FlatKick_Melee; its shove below as before)
	const bool foot = qvr::flatkick::gameKicking ();
	if (foot)
	{
		qc::VR_FlatKick_Melee (e.ofs (), xAt, xForward, dmg);
	}
	else
	{
		// VR_Hit_Begin(xKind, xHand, xAt, xForward);
		qc::VR_Hit_Begin (xKind, xHand, xAt, xForward);
		// if(T_Damage(e, self, self, dmg) && dmg > 0)
		t0 = qc::T_Damage (e, G->self, G->self, dmg);
		if (t0 && (dmg > 0.0f))
		{
			// VR_QuadSound(self, "a bash or shove hurt");
			qc::VR_QuadSound (G->self, qstr::a_bash_or_shove_hurt);
		}
		// VR_Hit_End();
		qc::VR_Hit_End ();
	}
	// float run = 0;
	run = 0.0f;
	// vector way = xForward;
	way = xForward;
	// way_z = 0;
	way.z = 0.0f;
	// if((self.flags & FL_CLIENT) && (e.flags & FL_MONSTER) && push > 0 && vlen(way) > 0)
	t0 = (float)((int)E (G->self)->flags & (int)G->FL_CLIENT_);
	t3 = t0 != 0.0f;
	if (QI (t3))
	{
		t3 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 && t3;
	t3 = push > 0.0f;
	t0 = t0 && t3;
	if (QI (t0))
	{
		t3 = qbi::vlen (way) > 0.0f;
	}
	if (t0 && t3)
	{
		// vector runVel = self.velocity;
		runVel = E (G->self)->velocity;
		// if(vr_test_shove_run > 0)
		if (G->vr_test_shove_run > 0.0f)
		{
			// runVel = normalize(way) * vr_test_shove_run; // (vr_knockdown_test 21/22's vr_test_shove_run)
			runVel = qbi::normalize (way) * G->vr_test_shove_run;
		}
		else if (const float speed = qvr::flatkick::testRunSpeed (G->self.ed ()); speed > 0.0f)
		{
			runVel = qbi::normalize (way) * speed; // Only the test participant simulates a running blow.
		}
		// runVel_z = 0;
		runVel.z = 0.0f;
		// run = runVel * normalize(way);
		run = qdot (runVel, qbi::normalize (way));
		// run = run >= VR_SHOVE_RUN_MIN ? run * max(0, cvar_hget(cvarh_vr_shove_run_carry)) : 0;
		if (run >= G->IID_ANTIGRAV_)
		{
			ternary = run * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_shove_run_carry));
		}
		else
		{
			ternary = 0.0f;
		}
		run = ternary;
		// (kickmomentum: a flat blow, the kick or a flat shove, carries vr_flat_blow_momentum of it; the headset's as before.)
		if (qvr::flatkick::gameFlatBlow ())
		{
			run = run * qbi::max_ (0.0f, qvr::vr_flat_blow_momentum.value);
			qvr::flatkick::gameReport ().run = run;
		}
		// run = run * min(1, max(0, monstergroupget(e, MGP_PUSH)) / VR_Push_Mass(e));
		t0 = qbi::max_ (0.0f, bi::monstergroupget (e, G->IID_EMPATHY_SHIELDS_));
		t0 = t0 / qc::VR_Push_Mass (e);
		run = run * qbi::min_ (1.0f, t0);
	}
	// float knock = max(0.01, cvar_hget(cvarh_vr_push));
	knock = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_push));
	// float pushSpeed = 520 * push;
	pushSpeed = 520.0f * push;
	// float carried = run * VR_Push_Mass(e) / knock; // (VR_Push's units: times Knockback, over its weight)
	t0 = run * qc::VR_Push_Mass (e);
	carried = t0 / knock;
	// float speedUp = pushSpeed > 0 ? (pushSpeed + carried) / pushSpeed : 1;
	if (pushSpeed > 0.0f)
	{
		ternary_77525 = (pushSpeed + carried) / pushSpeed;
	}
	else
	{
		ternary_77525 = 1.0f;
	}
	speedUp = ternary_77525;
	// float hands = max(1, VR_Shove_HandsPush(xHand == -1));
	hands = qbi::max_ (1.0f, qc::VR_Shove_HandsPush (float (xHand == -1.0f)));
	// vr_kd_stagger_far = hands * hands * speedUp;
	G->vr_kd_stagger_far = (hands * hands) * speedUp;
	if (qvr::flatkick::gameFlatBlow ())
	{
		qvr::flatkick::gameReport ().launch = pushSpeed + carried; // (kickmomentum: vr_flat_kick_hit_test's running blows)
		qvr::flatkick::gameReport ().carried = carried;
	}
	// VR_Push(e, xForward, pushSpeed + carried, 140 * push);
	qc::VR_Push (e, xForward, pushSpeed + carried, 140.0f * push);
	// e.classname, dmg, vlen(e.velocity), run, stagger));
	F (OFS_RETURN) = qbi::vlen (E (e)->velocity);
	bi::dprint (
	    bi::sprintf (qstr::bash_hit_s_1f_damage_knocked, E (e)->classname.bits (), dmg, F (OFS_RETURN), run, stagger));
	// (A kick is a headset's blow here: the foot's own numbers are in its strength.)
	const bool flatShove = !foot && qvr::flatkick::gameFlatBlow () && qc::VR_FlatPlay (G->self) != 0.0f;
	VR_Shove_React (e,
	                {.way = xForward,
	                 .damage = dmg,
	                 .pause = stagger,
	                 .push = push,
	                 .kind = xKind,
	                 .hand = xHand,
	                 .source = flatShove ? ShoveSource::FlatShove : ShoveSource::Headset});
	// vr_kd_surprise = 0;
	G->vr_kd_surprise = 0.0f;
	// vr_kd_stagger_far = 0;
	G->vr_kd_stagger_far = 0.0f;
	// if(!(e.flags & (FL_MONSTER | FL_CLIENT)) || VR_Hit_Metal(e))
	t0 = !(float)((int)E (e)->flags & (int)40.0f);
	if (!QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Hit_Metal (e);
	}
	if ((t0 || F (OFS_RETURN)) && !foot) // (the foot's hit splashed already)
	{
		// VR_HitBloodSplash(e, e.origin + '0 0 16', 4);
		qc::VR_HitBloodSplash (e, E (e)->origin + glm::vec3 (0.0f, 0.0f, 16.0f), 4.0f);
	}
	// };
}

// vr_melee_bash.qc:961
void VR_Bash_Pay (Ent self, float xBoth, float xArmed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Bash_Pay);
	float share, ternary, t0, t1;
	int ternary_77503, ternary_77504, ternary_77505;
	// if(self.vr_bash_paid == self.vr_push_start && self.vr_push_start > 0)
	t0 = self->vr_push_start;
	t1 = self->vr_bash_paid == t0;
	if (QI (t1))
	{
		t0 = self->vr_push_start > 0.0f;
	}
	if (t1 && t0)
	{
		// vr_bash_exhaust_dmg = self.vr_bash_paid_dmg;
		G->vr_bash_exhaust_dmg = self->vr_bash_paid_dmg;
		// vr_bash_exhaust_push = self.vr_bash_paid_push;
		G->vr_bash_exhaust_push = self->vr_bash_paid_push;
		// return;
		return;
	}
	// vr_bash_exhaust_dmg = 0;
	G->vr_bash_exhaust_dmg = 0.0f;
	// vr_bash_exhaust_push = 0;
	G->vr_bash_exhaust_push = 0.0f;
	// if(cvar_hget(cvarh_vr_shove_stamina))
	t1 = qbi::cvar_hget (G->cvarh_vr_shove_stamina) != 0.0f;
	if (QI (t1))
	{
		// float share = VR_Stamina_Effort(cvar_hget(xBoth ? cvarh_vr_shove_stamina_cost_2h : cvarh_vr_shove_stamina_cost),
		if (xBoth != 0.0f)
		{
			ternary = G->cvarh_vr_shove_stamina_cost_2h;
		}
		else
		{
			ternary = G->cvarh_vr_shove_stamina_cost;
		}
		F (OFS_RETURN) = qbi::cvar_hget (ternary);
		// sprintf("a %s, %s", xArmed ? "bash" : "shove", xBoth ? "two hands" : "one hand"));
		t0 = F (OFS_RETURN);
		// (flatkick: the front kick costs vr_flat_kick_stamina times the two-handed shove's)
		if (qvr::flatkick::gameKicking ())
		{
			t0 = t0 * qvr::flatkick::gameStaminaMul (G->self.ed ()); // (jumpkick: a jumping kick's times vr_flat_kick_jump_stamina)
		}
		else if (qvr::flatkick::gameFlatBlow () && qc::VR_FlatPlay (G->self))
			t0 *= qvr::flatkick::flatScale (false).stamina;
		qvr::flatkick::gameReport ().stamina = t0;
		if (xArmed != 0.0f)
		{
			ternary_77503 = qstr::bash.id ();
		}
		else
		{
			ternary_77503 = qstr::shove.id ();
		}
		if (xBoth != 0.0f)
		{
			ternary_77504 = qstr::two_hands.id ();
		}
		else
		{
			ternary_77504 = qstr::one_hand.id ();
		}
		bi::sprintf (qstr::a_s_s, ternary_77503, ternary_77504);
		share = qc::VR_Stamina_Effort (self, t0, Str (QI (F (OFS_RETURN))));
		// if(share < 1)
		if (share < 1.0f)
		{
			// vr_bash_exhaust_dmg = VR_Stamina_Mult(share, cvar_hget(cvarh_vr_stamina_exhausted_damage));
			G->vr_bash_exhaust_dmg = qc::VR_Stamina_Mult (share, qbi::cvar_hget (G->cvarh_vr_stamina_exhausted_damage));
			// vr_bash_exhaust_push = VR_Stamina_Mult(share, cvar_hget(cvarh_vr_stamina_exhausted_push));
			G->vr_bash_exhaust_push = qc::VR_Stamina_Mult (share, qbi::cvar_hget (G->cvarh_vr_stamina_exhausted_push));
			// dprint(sprintf("stamina: the %s deals x%.2f, knocks back x%.2f\n", xArmed ? "bash" : "shove",
			if (xArmed != 0.0f)
			{
				ternary_77505 = qstr::bash.id ();
			}
			else
			{
				ternary_77505 = qstr::shove.id ();
				// vr_bash_exhaust_dmg, vr_bash_exhaust_push));
			}
			bi::dprint (
			    bi::sprintf (qstr::stamina_the_s_deals_x_2f, ternary_77505, G->vr_bash_exhaust_dmg, G->vr_bash_exhaust_push));
		}
		// self.vr_bash_paid = self.vr_push_start;
	}
	self.set (&qfields::vr_bash_paid, self->vr_push_start);
	// self.vr_bash_paid_dmg = vr_bash_exhaust_dmg;
	self.set (&qfields::vr_bash_paid_dmg, G->vr_bash_exhaust_dmg);
	// self.vr_bash_paid_push = vr_bash_exhaust_push;
	self.set (&qfields::vr_bash_paid_push, G->vr_bash_exhaust_push);
	// };
}

// vr_melee_bash.qc:997
glm::vec3 VR_Bash_Direction (Ent self, float xHand, float xT, glm::vec3 xPush, glm::vec3 xForward)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Bash_Direction);
	float t1 = F (77540); // (read before written on a path: the VM's slot)
	float t, two, grip, t0, t3, t6;
	int b, ternary_77538;
	glm::vec3 pushDir, axis, vn, ternary, vf, ternary_77523, v, across, dir;
	// vector pushDir = normalize(xPush);
	pushDir = qbi::normalize (xPush);
	// if(vlen(xPush) < 1)
	t0 = qbi::vlen (xPush) < 1.0f;
	if (QI (t0))
	{
		// pushDir = xForward;
		pushDir = xForward;
	}
	// if(xHand < 0)
	if (xHand < 0.0f)
	{
		// return pushDir;
		return pushDir;
	}
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow (self, xHand).ofs ();
	// if(b.mh_thing == VR_MTHING_FIST || b.mh_thing == VR_MTHING_NONE || vlen(b.mh_far - b.mh_near) < 1)
	t0 = E (b)->mh_thing == G->cVR_OffHand;
	if (!QI (t0))
	{
		t1 = E (b)->mh_thing == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if ((t0 || t1) || qbi::vlen (E (b)->mh_far - E (b)->mh_near) < 1.0f)
	{
		// return pushDir;
		return pushDir;
	}
	// vector axis = normalize(b.mh_far - b.mh_near);
	axis = qbi::normalize (E (b)->mh_far - E (b)->mh_near);
	// vector vn = xHand == cVR_OffHand ? self.vr_bashdef_ovn : self.vr_bashdef_mvn;
	if (xHand == G->cVR_OffHand)
	{
		ternary = self->vr_bashdef_ovn;
	}
	else
	{
		ternary = self->vr_bashdef_mvn;
	}
	vn = ternary;
	// vector vf = xHand == cVR_OffHand ? self.vr_bashdef_ovf : self.vr_bashdef_mvf;
	if (xHand == G->cVR_OffHand)
	{
		ternary_77523 = self->vr_bashdef_ovf;
	}
	else
	{
		ternary_77523 = self->vr_bashdef_mvf;
	}
	vf = ternary_77523;
	// float t = xT;
	t = xT;
	// float two = VRGet2HAiming(self) && VRIsHandEmpty(self, VRGetOtherHand(xHand));
	t3 = !(!(float)((int)self->vrbits0 & (int)G->FL_MONSTER_));
	if (t3 != 0.0f)
	{
		F (OFS_RETURN) = qc::VRIsHandEmpty (self, (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
	}
	two = t3 && F (OFS_RETURN);
	// if(two)
	if (two != 0.0f)
	{
		// float grip = vlen(b.mh_grip - b.mh_near) / vlen(b.mh_far - b.mh_near);
		t3 = qbi::vlen (E (b)->mh_grip - E (b)->mh_near);
		grip = t3 / qbi::vlen (E (b)->mh_far - E (b)->mh_near);
		// t = grip + (1 - grip) * 0.5;
		t = grip + ((1.0f - grip) * 0.5f);
	}
	// vector v = vn + (vf - vn) * t;
	v = vn + ((vf - vn) * t);
	// if(vlen(v) < 1)
	t3 = qbi::vlen (v) < 1.0f;
	if (QI (t3))
	{
		// v = xPush;
		v = xPush;
	}
	// vector across = v - axis * (v * axis);
	across = v - (axis * qdot (v, axis));
	// if(vlen(across) < VR_BASH_FACE_MIN * vlen(v) || across * xForward <= 0)
	t3 = qbi::vlen (across);
	t6 = G->VR_COUNTER_PULSE_EVERY_ * qbi::vlen (v);
	if (t3 < t6 || qdot (across, xForward) <= 0.0f)
	{
		// dprint(sprintf("deflect: the point %.2f along the blade %v moves %v, along it: the push's way\n", t, axis, v));
		bi::dprint (bi::sprintf (qstr::deflect_the_point_2f_along_the, t, axis, v));
		// return pushDir;
		return pushDir;
	}
	// vector dir = normalize(across);
	dir = qbi::normalize (across);
	// two ? "two hands: its middle" : "where it met", t, v, dir, VRAngleBetween(dir, pushDir), pushDir));
	if (two != 0.0f)
	{
		ternary_77538 = qstr::two_hands_its_middle.id ();
	}
	else
	{
		ternary_77538 = qstr::where_it_met.id ();
	}
	F (OFS_RETURN) = qc::VRAngleBetween (dir, pushDir);
	bi::dprint (bi::sprintf (qstr::deflect_off_the_blade_v_s, axis, ternary_77538, t, v, dir, F (OFS_RETURN), pushDir));
	// return dir;
	return dir;
}

// vr_melee_bash.qc:1049
void VR_Bash_Deflect (Ent self, glm::vec3 xForward)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Bash_Deflect);
	float radius, dt, mArmed, oArmed, together, near_, onHand, onT, nearOff, nearBoth, strength, batSpeed, t0, t1, t2;
	int bm, bo, e, ternary;
	glm::vec3 mh, oh, head, from, to, pushVel, pushDir, v6, v7;
	// float radius = max(0, cvar_hget(cvarh_vr_bash_deflect_radius));
	radius = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_bash_deflect_radius));
	// float dt = max(frametime, 0.011);
	dt = qbi::max_ (G->frametime, 0.0109999999f);
	// entity bm = VR_Blow(cVR_MainHand);
	bm = qc::VR_Blow (self, G->TRUE_).ofs ();
	// entity bo = VR_Blow(cVR_OffHand);
	bo = qc::VR_Blow (self, G->cVR_OffHand).ofs ();
	// vector mh = VRGetHandPos(cVR_MainHand);
	mh = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
	// vector oh = VRGetHandPos(cVR_OffHand);
	oh = (self->handpos * 0.0f) + (self->offhandpos * 1.0f);
	// float mArmed = VR_Melee_HoldsWeapon(bm.mh_thing);
	mArmed = qc::VR_Melee_HoldsWeapon (E (bm)->mh_thing);
	// float oArmed = VR_Melee_HoldsWeapon(bo.mh_thing);
	oArmed = qc::VR_Melee_HoldsWeapon (E (bo)->mh_thing);
	// if(!mArmed && !oArmed)
	t1 = !oArmed;
	if ((!mArmed) && t1)
	{
		// return; // (the weapon let go of during the push)
		return;
	}
	// float together = mArmed && oArmed && vlen(mh - oh) < 0.7 * VRMetersToUnits();
	t0 = mArmed && oArmed;
	if (QI (t0))
	{
		t1 = qbi::vlen (mh - oh);
		t2 = 0.699999988f * qc::VRMetersToUnits ();
		t1 = t1 < t2;
	}
	together = t0 && t1;
	// vector head = VRGetHeadPos(self);
	head = qc::VRGetHeadPos (self);
	// entity e = findradius((mh + oh) * 0.5, 200);
	RadiusList inRange ((mh + oh) * 0.5f, 200.0f);
	e = inRange.next ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(VR_Deflect_IsProjectile(e) && time >= e.vr_deflect_time + 0.3 && (e.origin - head) * xForward > -8)
		t0 = qc::VR_Deflect_IsProjectile (Ent (e));
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = G->time >= (E (e)->vr_deflect_time + 0.300000012f);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qdot (E (e)->origin - head, xForward) > -8.0f;
		}
		if (t0 && t1)
		{
			// vector from = e.origin - e.velocity * max(dt, VR_BAT_LATE * 2);
			v6 = E (e)->origin;
			v7 = E (e)->velocity;
			v7 = v7 * qbi::max_ (dt, G->VR_MELEE_FREE_GRIP_ * 2.0f);
			from = v6 - v7;
			// vector to = e.origin + e.velocity * dt;
			to = E (e)->origin + (E (e)->velocity * dt);
			// float near = 9999;
			near_ = 9999.0f;
			// float onHand = cVR_MainHand;
			onHand = G->TRUE_;
			// float onT = 0;
			onT = 0.0f;
			// if(mArmed)
			if (mArmed != 0.0f)
			{
				// near = VR_SegmentDistance(from, to, bm.mh_near, bm.mh_far);
				near_ = qc::VR_SegmentDistanceEps (from, to, E (bm)->mh_near, E (bm)->mh_far, 9.99999975e-05f, 9.99999975e-05f);
				// onT = vr_seg_t;
				onT = G->vr_seg_t;
			}
			// if(oArmed)
			if (oArmed != 0.0f)
			{
				// float nearOff = VR_SegmentDistance(from, to, bo.mh_near, bo.mh_far);
				nearOff = qc::VR_SegmentDistanceEps (from, to, E (bo)->mh_near, E (bo)->mh_far, 9.99999975e-05f, 9.99999975e-05f);
				// if(nearOff < near)
				if (nearOff < near_)
				{
					// near = nearOff;
					near_ = nearOff;
					// onHand = cVR_OffHand;
					onHand = G->cVR_OffHand;
					// onT = vr_seg_t;
					onT = G->vr_seg_t;
				}
				// if(together)
			}
			if (together != 0.0f)
			{
				// float nearBoth = VR_SegmentDistance(from, to, mh, oh);
				nearBoth = qc::VR_SegmentDistanceEps (from, to, mh, oh, 9.99999975e-05f, 9.99999975e-05f);
				// if(nearBoth < near)
				if (nearBoth < near_)
				{
					// near = nearBoth;
					near_ = nearBoth;
					// onHand = -1;
					onHand = -1.0f;
				}
				// if(near < radius + e.maxs_x)
			}
			if (near_ < (radius + E (e)->maxs.x))
			{
				// e.classname, e.owner.classname, near,
				t0 = E (e)->owner.bits ();
				// time - (self.vr_bashdef_until - max(0, cvar_hget(cvarh_vr_bash_deflect_window)))));
				t1 = self->vr_bashdef_until;
				t1 = t1 - qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_bash_deflect_window));
				bi::dprint (bi::sprintf (qstr::deflect_accepted_s_of_s_0f,
				                         E (e)->classname.bits (),
				                         E (QI (t0))->classname.bits (),
				                         near_,
				                         G->time - t1));
				// vector pushVel = self.vr_bashdef_vel;
				pushVel = self->vr_bashdef_vel;
				// float strength = vlen(pushVel) / (max(0.1, cvar_hget(cvarh_vr_bash_speed)) * VRMetersToUnits());
				t0 = qbi::vlen (pushVel);
				t1 = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_bash_speed));
				t1 = t1 * qc::VRMetersToUnits ();
				strength = t0 / t1;
				// float batSpeed = VR_BASH_BAT_SPEED * min(VR_BASH_BAT_MAX, max(VR_BASH_BAT_MIN, strength));
				batSpeed = G->VR_BASH_BAT_SPEED_ *
				           qbi::min_ (G->VR_BASH_BAT_MAX_, qbi::max_ (G->VR_SLAP_RADIAL_, strength));
				// if(!self.vr_bashdef_both)
				if (!QI (self->vr_bashdef_both))
				{
					// batSpeed = batSpeed * VR_BASH_ONE_PUSH;
					batSpeed = batSpeed * G->VR_SLAP_RADIAL_;
				}
				// VR_Bash_Pay(self.vr_bashdef_both, TRUE); // (a bash's: only a bash bats)
				qc::VR_Bash_Pay (self, self->vr_bashdef_both, G->TRUE_);
				// if(vr_bash_exhaust_push > 0)
				if (G->vr_bash_exhaust_push > 0.0f)
				{
					// batSpeed = batSpeed * vr_bash_exhaust_push;
					batSpeed = batSpeed * G->vr_bash_exhaust_push;
				}
				// dprint(sprintf("deflect: the push %v (%.0f u/s, x%.2f the bash speed), %s\n", pushVel, vlen(pushVel),
				// strength, self.vr_bashdef_both ? "two hands" : "one hand"));
				t1 = qbi::vlen (pushVel);
				if (self->vr_bashdef_both != 0.0f)
				{
					ternary = qstr::two_hands.id ();
				}
				else
				{
					ternary = qstr::one_hand.id ();
				}
				bi::dprint (bi::sprintf (qstr::deflect_the_push_v_0f_u, pushVel, t1, strength, ternary));
				// vector pushDir = VR_Bash_Direction(onHand, onT, pushVel, xForward);
				pushDir = qc::VR_Bash_Direction (self, onHand, onT, pushVel, xForward);
				// VR_Deflect_Send(e, pushDir * batSpeed, self.vr_bashdef_hand, "bash");
				qc::VR_Deflect_Send (self, Ent (e), pushDir * batSpeed, self->vr_bashdef_hand, qstr::bash);
			}
			// e = e.chain;
		}
		e = inRange.next ();
	}
	// }
	// };
}

// vr_melee_bash.qc:1130
void VR_Bash_DeflectStart (Ent self, float xHand, glm::vec3 xForward, glm::vec3 xPushVel, float xBoth)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Bash_DeflectStart);
	float t0;
	glm::vec3 v0;
	// if(!cvar_hget(cvarh_vr_deflect))
	t0 = qbi::cvar_hget (G->cvarh_vr_deflect);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// self.vr_bashdef_vel = VR_Blow_ToWorld(xPushVel) * VRMetersToUnits();
	v0 = qc::VR_Blow_ToWorld (self, xPushVel);
	v0 = v0 * qc::VRMetersToUnits ();
	self.set (&qfields::vr_bashdef_vel, v0);
	// if(time > self.vr_bashdef_until)
	if (G->time > self->vr_bashdef_until)
	{
		// self.vr_bashdef_hand = xHand;
		self.set (&qfields::vr_bashdef_hand, xHand);
		// self.vr_bashdef_both = xBoth;
		self.set (&qfields::vr_bashdef_both, xBoth);
		// self.vr_bashdef_until = time + max(0, cvar_hget(cvarh_vr_bash_deflect_window));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_bash_deflect_window);
		F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
		self.set (&qfields::vr_bashdef_until, G->time + F (OFS_RETURN));
		// VR_Bash_Deflect(xForward);
		qc::VR_Bash_Deflect (self, xForward);
	}
	// };
}

// vr_melee_bash.qc:1154
void VR_Bash_Land ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Bash_Land);
	float xHand = F (OFS_PARM0);
	float xBoth = F (OFS_PARM1);
	float xArmed = F (OFS_PARM2);
	float xHits = F (OFS_PARM3);
	float xScale = F (OFS_PARM6);
	float xPush = F (OFS_PARM7);
	float xPushSpeed, xPushDist, counter, scale, push, ternary_77522, ternary_77523, bashChan, ternary_77526,
	    ternary_77529, ternary_77530, t0;
	int ternary, e, next, ternary_77527, ternary_77528, ternary_77531, ternary_77532, ternary_77533, ternary_77534,
	    ternary_77535;
	glm::vec3 xAt = QV (OFS_PARM4);
	glm::vec3 xFwd = QV (OFS_PARM5);
	glm::vec3 hitAt, v0, v1;
	// float xPushSpeed, float xPushDist) VR_Bash_Land =
	xPushSpeed = F (54559);
	xPushDist = F (54562);
	// VR_Bash_Pay(xBoth, xArmed);
	qc::VR_Bash_Pay (game::self (), xBoth, xArmed);
	// float counter = 0;
	counter = 0.0f;
	// if(VR_Counter_Ready())
	t0 = qc::VR_Counter_Ready (game::self ()) != 0.0f;
	if (QI (t0))
	{
		// counter = VR_Counter_Use(xArmed ? "bash" : "shove", vr_bash_victims);
		if (xArmed != 0.0f)
		{
			ternary = qstr::bash.id ();
		}
		else
		{
			ternary = qstr::shove.id ();
		}
		counter = qc::VR_Counter_Use (game::self (), Str (ternary), G->vr_bash_victims);
	}
	// float scale = xScale;
	scale = xScale;
	// float push = xPush;
	push = xPush;
	// if(counter)
	if (counter != 0.0f)
	{
		// scale = scale * counter;
		scale = scale * counter;
		// push = push * counter;
		push = push * counter;
	}
	// vr_bash_counter = counter;
	G->vr_bash_counter = counter;
	// vr_bash_both = xBoth;
	G->vr_bash_both = xBoth;
	// entity e = vr_bash_victims;
	e = G->vr_bash_victims.ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next = e.vr_bash_next;
		next = E (e)->vr_bash_next.ofs ();
		// vector hitAt = xAt;
		hitAt = xAt;
		// hitAt_x = min(e.absmax_x, max(e.absmin_x, hitAt_x));
		hitAt.x = qbi::min_ (E (e)->absmax.x, qbi::max_ (E (e)->absmin.x, hitAt.x));
		// hitAt_y = min(e.absmax_y, max(e.absmin_y, hitAt_y));
		hitAt.y = qbi::min_ (E (e)->absmax.y, qbi::max_ (E (e)->absmin.y, hitAt.y));
		// hitAt_z = min(e.absmax_z, max(e.absmin_z, hitAt_z));
		hitAt.z = qbi::min_ (E (e)->absmax.z, qbi::max_ (E (e)->absmin.z, hitAt.z));
		// VR_Bash_Hit(e, hitAt, xFwd, xArmed ? QVR_HITKIND_BASH : QVR_HITKIND_SHOVE, xBoth ? -1 : xHand, scale, push);
		if (xArmed != 0.0f)
		{
			ternary_77522 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		else
		{
			ternary_77522 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		if (xBoth != 0.0f)
		{
			ternary_77523 = -1.0f;
		}
		else
		{
			ternary_77523 = xHand;
		}
		qc::VR_Bash_Hit (Ent (e), hitAt, xFwd, ternary_77522, ternary_77523, scale, push);
		// e = next;
		e = next;
	}
	// }
	// vr_bash_counter = FALSE;
	G->vr_bash_counter = G->cVR_OffHand;
	// vr_bash_both = FALSE;
	G->vr_bash_both = G->cVR_OffHand;
	// vr_bash_exhaust_dmg = 0;
	G->vr_bash_exhaust_dmg = 0.0f;
	// vr_bash_exhaust_push = 0;
	G->vr_bash_exhaust_push = 0.0f;
	// self.vr_bash_time = VR_PlayerTime() + VR_BASH_COOLDOWN;
	F (OFS_RETURN) = qc::VR_PlayerTime ();
	game::self ().set (&qfields::vr_bash_time, F (OFS_RETURN) + G->VR_MELEE_RELOAD_DOWN_);
	// float bashChan = xBoth ? CHAN_AUTO : VRGetHandChannel(xHand); // (both hands: in front of the chest)
	if (xBoth != 0.0f)
	{
		ternary_77526 = G->cVR_OffHand;
	}
	else
	{
		ternary_77526 = (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
		                (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand));
	}
	bashChan = ternary_77526;
	// sound(self, bashChan, (counter && xArmed) ? "vr/bash_parry.wav" : (xArmed ? "vr/bash.wav" : "vr/shove.wav"),
	if (counter && xArmed)
	{
		ternary_77527 = qstr::vr_bash_parry_wav.id ();
	}
	else
	{
		if (xArmed != 0.0f)
		{
			ternary_77528 = qstr::vr_bash_wav.id ();
		}
		else
		{
			ternary_77528 = qstr::vr_shove_wav.id ();
		}
		ternary_77527 = ternary_77528;
		// ... * (xBoth ? 1 : 0.7), ATTN_NORM);
	}
	if (xBoth != 0.0f)
	{
		ternary_77529 = 1.0f;
	}
	else
	{
		ternary_77529 = 0.699999988f;
	}
	// (each player's own volume, applied by his client: vr/vr_ownvolume_wire.hpp)
	qc::sound (G->self, bashChan, Str (ternary_77527), qvr::ownvolume::bashSent * ternary_77529, G->TRUE_ + qvr::ownvolume::mark);
	// if(xBoth)
	if (xBoth != 0.0f)
	{
		// haptic(cVR_MainHand, 0.0, 0.25, 70, 1.0);
		bi::haptic (G->TRUE_, 0.0f, 0.25f, 70.0f, 1.0f);
		// haptic(cVR_OffHand, 0.0, 0.25, 70, 1.0);
		bi::haptic (G->cVR_OffHand, 0.0f, 0.25f, 70.0f, 1.0f);
		// handimpact(cVR_MainHand, 3, xFwd * -1);
		bi::handimpact (G->TRUE_, 3.0f, xFwd * -1.0f);
		// handimpact(cVR_OffHand, 3, xFwd * -1);
		bi::handimpact (G->cVR_OffHand, 3.0f, xFwd * -1.0f);
		// else
		// haptic(xHand, 0.0, 0.2, 70, 0.8);
	}
	else
	{
		bi::haptic (xHand, 0.0f, 0.200000003f, 70.0f, 0.800000012f);
		// handimpact(xHand, 2, xFwd * -1);
		bi::handimpact (xHand, 2.0f, xFwd * -1.0f);
		// particle2(xAt + xFwd * 12, xFwd * 80, QVR_PARTICLE_PRESET_BULLETPUFF, xBoth ? 16 : 10);
	}
	v0 = xAt + (xFwd * 12.0f);
	v1 = xFwd * 80.0f;
	if (xBoth != 0.0f)
	{
		ternary_77530 = 16.0f;
	}
	else
	{
		ternary_77530 = 10.0f;
	}
	bi::particle2 (v0, v1, G->cVR_OffHand, ternary_77530);
	// VR_Melee_Event(sprintf("%s, hand %g, %s, %g hit%s, push %.1f m/s over %.0f cm", counter ? (xArmed ? "parrybash" :
	if (counter != 0.0f)
	{
		if (xArmed != 0.0f)
		{
			ternary_77531 = qstr::parrybash.id ();
			// "counter shove") : (xArmed ? "bash" : "shove"), xHand, xBoth ? "two hands" : "one hand", xHits, xHits == 1 ? "" : "s",
		}
		else
		{
			ternary_77531 = qstr::counter_shove.id ();
		}
		ternary_77532 = ternary_77531;
	}
	else
	{
		if (xArmed != 0.0f)
		{
			ternary_77533 = qstr::bash.id ();
		}
		else
		{
			ternary_77533 = qstr::shove.id ();
		}
		ternary_77532 = ternary_77533;
	}
	if (xBoth != 0.0f)
	{
		ternary_77534 = qstr::two_hands.id ();
	}
	else
	{
		ternary_77534 = qstr::one_hand.id ();
	}
	if (xHits == 1.0f)
	{
		ternary_77535 = qstr::empty.id ();
	}
	else
	{
		ternary_77535 = qstr::s.id ();
		// xPushSpeed, xPushDist * 100));
	}
	qc::VR_Melee_Event (Str (QI (
	    bi::sprintf (qstr::s_hand_g_s_g_hit, ternary_77532, xHand, ternary_77534, xHits, ternary_77535, xPushSpeed, xPushDist * 100.0f)
	        .bits ())));
	// };
	QCPP_DONE ();
	return;
}

// vr_melee_bash.qc:1218
void VR_Bash ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Bash);
	const Ent self = game::self ();
	float t1 = F (77553); // (read before written on a path: the VM's slot)
	float t4 = F (77556); // (read before written on a path: the VM's slot)
	float t11 = F (77572); // (read before written on a path: the VM's slot)
	float t17 = F (77587); // (read before written on a path: the VM's slot)
	float speed, h, readyHand, stance, going, arms, other, armed, both, ternary_77528, m2u, ternary_77534, hits,
	    ternary_77542, t10, t18, t19, t20;
	int bm, bo, b, ternary, ternary_77513, ternary_77514, rb, ternary_77518, rob, ternary_77520, ternary_77521, ob,
	    ternary_77524, ternary_77527, ternary_77529, t0;
	glm::vec3 fwd, pfwd, pushVel, at, ternary_77539, v4, v9, v10, v13;
	// entity bm = VR_Blow(cVR_MainHand);
	bm = qc::VR_Blow (self, G->TRUE_).ofs ();
	// entity bo = VR_Blow(cVR_OffHand);
	bo = qc::VR_Blow (self, G->cVR_OffHand).ofs ();
	// bm.mh_pushing = FALSE;
	Ent (bm).set (&qfields::mh_pushing, 0.0f);
	// bo.mh_pushing = FALSE;
	Ent (bo).set (&qfields::mh_pushing, 0.0f);
	// if(!cvar_hget(cvarh_vr_bash) || !self.ishuman || self.health <= 0 || !VRHandsTracked(self))
	t0 = QI (!qbi::cvar_hget (G->cvarh_vr_bash));
	if (!t0)
	{
		t1 = !self->ishuman;
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = self->health <= 0.0f;
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t4 = !(!(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_)));
	}
	if (QF (t0) || t4)
	{
		// bm.mh_stance = bo.mh_stance = 0;
		Ent (bo).set (&qfields::mh_stance, 0.0f);
		Ent (bm).set (&qfields::mh_stance, 0.0f);
		// bm.mh_push_dist = bo.mh_push_dist = 0;
		Ent (bo).set (&qfields::mh_push_dist, 0.0f);
		Ent (bm).set (&qfields::mh_push_dist, 0.0f);
		// return;
		return;
	}
	// vector fwd = VRForwardOf('0 1 0' * self.v_viewangle_y);
	fwd = qc::VRForwardOf (glm::vec3 (0.0f, 1.0f, 0.0f) * self->v_viewangle.y);
	// vector pfwd = VR_Blow_Facing();
	pfwd = qc::VR_Blow_Facing (self);
	// if(time <= self.vr_bashdef_until)
	if (G->time <= self->vr_bashdef_until)
	{
		// VR_Bash_Deflect(fwd); // a bash's batting goes on
		qc::VR_Bash_Deflect (self, fwd);
	}
	// float speed = max(0.1, cvar_hget(cvarh_vr_bash_speed));
	speed = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_bash_speed));
	// float readyHand = -1;
	readyHand = -1.0f;
	// for(h = 0; h < 2; ++h)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h < 2.0f))
			break;
		// b = h == cVR_OffHand ? bo : bm;
		if (h == G->cVR_OffHand)
		{
			ternary = bo;
		}
		else
		{
			ternary = bm;
		}
		b = ternary;
		// float stance = VR_Bash_Stance(h, b, fwd);
		stance = qc::VR_Bash_Stance (self, h, Ent (b), fwd);
		// if(stance != b.mh_stance)
		if (stance != E (b)->mh_stance)
		{
			// b.mh_stance = stance;
			Ent (b).set (&qfields::mh_stance, stance);
			// b.mh_stance_since = VR_PlayerTime();
			F (OFS_RETURN) = qc::VR_PlayerTime ();
			Ent (b).set (&qfields::mh_stance_since, F (OFS_RETURN));
			// b.mh_stance_said = FALSE;
			Ent (b).set (&qfields::mh_stance_said, 0.0f);
		}
		// if(stance == 1 && !b.mh_stance_said && VR_PlayerTime() - b.mh_stance_since >= VR_STANCE_REPORT)
		t0 = QI (stance == 1.0f);
		if (t0)
		{
			t4 = !E (b)->mh_stance_said;
		}
		t0 = QI (QF (t0) && t4);
		if (t0)
		{
			F (OFS_RETURN) = qc::VR_PlayerTime ();
			t4 = (F (OFS_RETURN) - E (b)->mh_stance_since) >= G->VR_CARRY_GRIP_WINDOW_;
		}
		if (QF (t0) && t4)
		{
			// b.mh_stance_said = TRUE;
			Ent (b).set (&qfields::mh_stance_said, G->TRUE_);
			// VR_Melee_Event(sprintf("stance weapon, hand %g%s", h, VRGet2HAiming(self) ? ", two hands" : ""));
			t4 = (float)((int)self->vrbits0 & (int)G->FL_MONSTER_);
			if (!((!t4) != 0.0f))
			{
				ternary_77513 = qstr::two_hands_2.id ();
			}
			else
			{
				ternary_77513 = qstr::empty.id ();
			}
			qc::VR_Melee_Event (Str (QI (bi::sprintf (qstr::stance_weapon_hand_g_s, h, ternary_77513).bits ())));
			// VR_Motion_Event("stance", "weapon", h, 0, VRGetHandPos(h), world, VRGet2HAiming(self) ? "two hands" : "");
			v4 = (self->handpos * float (h != G->cVR_OffHand)) + (self->offhandpos * float (h == G->cVR_OffHand));
			if (!((!(float)((int)self->vrbits0 & (int)G->FL_MONSTER_)) != 0.0f))
			{
				ternary_77514 = qstr::two_hands.id ();
			}
			else
			{
				ternary_77514 = qstr::empty.id ();
			}
			qc::VR_Motion_Event (qstr::stance, qstr::weapon, h, 0.0f, v4, G->world, Str (ternary_77514));
		}
		// if(stance && cvar_hget(cvarh_developer) >= 2 && VR_Bash_PushVel(b) * pfwd > speed * 0.5)
		t10 = stance != 0.0f;
		if (QI (t10))
		{
			t10 = qbi::cvar_hget (G->cvarh_developer) >= 2.0f;
		}
		t10 = stance && t10;
		if (QI (t10))
		{
			t11 = qdot (qc::VR_Bash_PushVel (Ent (b)), pfwd);
			t11 = t11 > (speed * 0.5f);
		}
		if (t10 && t11)
		{
			// VR_Bash_PushVel(b), b.mh_vnear, b.mh_vfar, b.mh_push_dist));
			QSETV (OFS_RETURN, qc::VR_Bash_PushVel (Ent (b)));
			bi::dprint (bi::sprintf (qstr::melee_debug_hand_g_stance_g,
			                         h,
			                         stance,
			                         QV (OFS_RETURN),
			                         E (b)->mh_vnear,
			                         E (b)->mh_vfar,
			                         E (b)->mh_push_dist));
			// dprint(sprintf("melee debug: held %.2f ok %g pushing %g\n", VR_PlayerTime() - b.mh_stance_since, b.mh_push_ok,
			F (OFS_RETURN) = qc::VR_PlayerTime ();
			t10 = F (OFS_RETURN) - E (b)->mh_stance_since;
			// VR_Bash_Pushing(h, b, pfwd, speed)));
			F (OFS_RETURN) = qc::VR_Bash_Pushing (self, h, Ent (b), pfwd, speed);
			bi::dprint (bi::sprintf (qstr::melee_debug_held_2f_ok_g, t10, E (b)->mh_push_ok, F (OFS_RETURN)));
		}
		// float going = b.mh_push_ok && b.mh_push_stance == 1 && VR_PlayerTime() - b.mh_push_last <= VR_BASH_GAP;
		t10 = E (b)->mh_push_ok;
		t11 = t10 != 0.0f;
		if (QI (t11))
		{
			t11 = E (b)->mh_push_stance == 1.0f;
		}
		t10 = t10 && t11;
		if (QI (t10))
		{
			F (OFS_RETURN) = qc::VR_PlayerTime ();
			t11 = (F (OFS_RETURN) - E (b)->mh_push_last) <= G->VR_BASH_GAP_;
		}
		going = t10 && t11;
		// if(!stance && going)
		if ((!stance) && going)
		{
			// b.mh_stance = 1; // (for the push's test: a weapon's)
			Ent (b).set (&qfields::mh_stance, 1.0f);
		}
		// if((stance || going) && VR_Bash_Pushing(h, b, pfwd, speed))
		t10 = stance || going;
		if (QI (t10))
		{
			F (OFS_RETURN) = qc::VR_Bash_Pushing (self, h, Ent (b), pfwd, speed);
		}
		if (t10 && F (OFS_RETURN))
		{
			// if(b.mh_push_dist <= 0 && VR_PlayerTime() - b.mh_push_last > VR_BASH_GAP)
			t10 = E (b)->mh_push_dist <= 0.0f;
			if (QI (t10))
			{
				F (OFS_RETURN) = qc::VR_PlayerTime ();
				t11 = (F (OFS_RETURN) - E (b)->mh_push_last) > G->VR_BASH_GAP_;
			}
			if (t10 && t11)
			{
				// b.mh_push_ok = FALSE;
				Ent (b).set (&qfields::mh_push_ok, 0.0f);
				// b.mh_push_stance = stance;
				Ent (b).set (&qfields::mh_push_stance, stance);
				// if(stance == 2)
				if (stance == 2.0f)
				{
					// b.mh_push_ok = TRUE;
					Ent (b).set (&qfields::mh_push_ok, G->TRUE_);
					// else if(VR_PlayerTime() - b.mh_stance_since >= VR_BASH_HELD)
				}
				else
				{
					F (OFS_RETURN) = qc::VR_PlayerTime ();
					if ((F (OFS_RETURN) - E (b)->mh_stance_since) >= G->cVR_Forcegrab_AfterFoe)
					{
						// b.mh_push_ok = TRUE;
						Ent (b).set (&qfields::mh_push_ok, G->TRUE_);
					}
					// b.mh_pushing = b.mh_push_ok;
				}
			}
			Ent (b).set (&qfields::mh_pushing, E (b)->mh_push_ok);
			// b.mh_push_dist = b.mh_push_dist + (VR_Bash_PushVel(b) * pfwd) * b.mh_dt;
			t10 = E (b)->mh_push_dist;
			t11 = qdot (qc::VR_Bash_PushVel (Ent (b)), pfwd);
			t10 = t10 + (t11 * E (b)->mh_dt);
			Ent (b).set (&qfields::mh_push_dist, t10);
			// b.mh_push_last = VR_PlayerTime();
			F (OFS_RETURN) = qc::VR_PlayerTime ();
			Ent (b).set (&qfields::mh_push_last, F (OFS_RETURN));
			// else if(VR_PlayerTime() - b.mh_push_last > VR_BASH_GAP)
		}
		else
		{
			F (OFS_RETURN) = qc::VR_PlayerTime ();
			if ((F (OFS_RETURN) - E (b)->mh_push_last) > G->VR_BASH_GAP_)
			{
				// b.mh_push_dist = 0;
				Ent (b).set (&qfields::mh_push_dist, 0.0f);
			}
			// if(b.mh_pushing && b.mh_push_dist >= VR_BASH_TRAVEL && readyHand < 0 && b.mh_push_ok)
		}
		t10 = E (b)->mh_pushing;
		t11 = t10 != 0.0f;
		if (QI (t11))
		{
			t11 = E (b)->mh_push_dist >= G->VR_BASH_TRAVEL_;
		}
		t10 = t10 && t11;
		t10 = t10 && (readyHand < 0.0f);
		t11 = E (b)->mh_push_ok;
		if (t10 && t11)
		{
			// readyHand = h;
			readyHand = h;
		}
		// }
		h = h + 1.0f;
	}
	// float arms = VR_Parry_ArmsCrossed(self, fwd);
	arms = qc::VR_Parry_ArmsCrossed (G->self, fwd);
	// if(arms != self.vr_arms)
	if (arms != self->vr_arms)
	{
		// self.vr_arms = arms;
		self.set (&qfields::vr_arms, arms);
		// self.vr_arms_since = VR_PlayerTime();
		F (OFS_RETURN) = qc::VR_PlayerTime ();
		self.set (&qfields::vr_arms_since, F (OFS_RETURN));
		// else if(arms && self.vr_arms_since > 0 && VR_PlayerTime() - self.vr_arms_since >= VR_STANCE_REPORT)
	}
	else
	{
		t10 = arms != 0.0f;
		if (QI (t10))
		{
			t10 = self->vr_arms_since > 0.0f;
		}
		t10 = arms && t10;
		if (QI (t10))
		{
			F (OFS_RETURN) = qc::VR_PlayerTime ();
			t11 = (F (OFS_RETURN) - self->vr_arms_since) >= G->VR_CARRY_GRIP_WINDOW_;
		}
		if (t10 && t11)
		{
			// self.vr_arms_since = 0;
			self.set (&qfields::vr_arms_since, 0.0f);
			// VR_Melee_Event("stance arms, hand -1");
			qc::VR_Melee_Event (qstr::stance_arms_hand_1);
			// VR_Motion_Event("stance", "arms", -1, 0, VRGetHandPos(cVR_MainHand), world, "");
			qc::VR_Motion_Event (qstr::stance,
			                     qstr::arms,
			                     -1.0f,
			                     0.0f,
			                     (self->handpos * 1.0f) + (self->offhandpos * 0.0f),
			                     G->world,
			                     qstr::empty);
		}
		// if(readyHand < 0)
	}
	if (readyHand < 0.0f)
	{
		// return;
		return;
	}
	// entity rb = readyHand == cVR_OffHand ? bo : bm;
	if (readyHand == G->cVR_OffHand)
	{
		ternary_77518 = bo;
	}
	else
	{
		ternary_77518 = bm;
	}
	rb = ternary_77518;
	// entity rob = readyHand == cVR_OffHand ? bm : bo;
	if (readyHand == G->cVR_OffHand)
	{
		ternary_77520 = bm;
	}
	else
	{
		ternary_77520 = bo;
	}
	rob = ternary_77520;
	// if(rb.mh_stance == 2 && rob.mh_stance == 1 && rob.mh_pushing)
	t10 = E (rb)->mh_stance == 2.0f && E (rob)->mh_stance == 1.0f;
	if (t10 && E (rob)->mh_pushing)
	{
		// readyHand = VRGetOtherHand(readyHand);
		readyHand = (G->cVR_OffHand * (readyHand != G->cVR_OffHand)) + (readyHand == G->cVR_OffHand);
	}
	// b = readyHand == cVR_OffHand ? bo : bm;
	if (readyHand == G->cVR_OffHand)
	{
		ternary_77521 = bo;
	}
	else
	{
		ternary_77521 = bm;
	}
	b = ternary_77521;
	// float other = VRGetOtherHand(readyHand);
	other = (G->cVR_OffHand * (readyHand != G->cVR_OffHand)) + (readyHand == G->cVR_OffHand);
	// entity ob = other == cVR_OffHand ? bo : bm;
	if (other == G->cVR_OffHand)
	{
		ternary_77524 = bo;
	}
	else
	{
		ternary_77524 = bm;
	}
	ob = ternary_77524;
	// float armed = b.mh_stance == 1;
	armed = E (b)->mh_stance == 1.0f;
	// float both = FALSE;
	both = 0.0f;
	// if(armed && VRGet2HAiming(self) && VRIsHandEmpty(self, other))
	if (armed != 0.0f)
	{
		t17 = !(!(float)((int)self->vrbits0 & (int)G->FL_MONSTER_));
	}
	t17 = armed && t17;
	if (QI (t17))
	{
		F (OFS_RETURN) = qc::VRIsHandEmpty (G->self, other);
	}
	if (t17 && F (OFS_RETURN))
	{
		// both = TRUE;
		both = G->TRUE_;
		// else if(ob.mh_stance && (ob.mh_pushing || VR_Bash_Pushing(other, ob, pfwd, speed * VR_BASH_PAIR)))
	}
	else
	{
		t17 = E (ob)->mh_stance;
		t18 = t17 != 0.0f;
		if (QI (t18))
		{
			t18 = E (ob)->mh_pushing;
			if (!(t18 != 0.0f))
			{
				F (OFS_RETURN) = qc::VR_Bash_Pushing (self, other, Ent (ob), pfwd, speed * G->VR_MELEE_POMMEL_SWORD_);
			}
			t18 = t18 || F (OFS_RETURN);
		}
		if (t17 && t18)
		{
			// if(ob.mh_stance == b.mh_stance)
			if (E (ob)->mh_stance == E (b)->mh_stance)
			{
				// both = TRUE;
				both = G->TRUE_;
				// else if(armed && VR_SegmentDistance(ob.mh_grip, ob.mh_grip, b.mh_near, b.mh_far) <
			}
			else
			{
				t17 = armed != 0.0f;
				if (QI (t17))
				{
					// VR_BASH_PAIR_NEAR * VRMetersToUnits())
					t17 = qc::VR_SegmentDistanceEps (E (ob)->mh_grip,
					                                 E (ob)->mh_grip,
					                                 E (b)->mh_near,
					                                 E (b)->mh_far,
					                                 9.99999975e-05f,
					                                 9.99999975e-05f);
					F (OFS_RETURN) = qc::VRMetersToUnits ();
					t17 = t17 < (G->VR_CARRY_GRIP_WINDOW_ * F (OFS_RETURN));
				}
				if (armed && t17)
				{
					// both = TRUE; // the palm on the blade
					both = G->TRUE_;
				}
				// else if(b.mh_stance == 2 && VR_Bash_TorchPushing(other, ob, pfwd, speed * VR_BASH_PAIR))
			}
		}
		else
		{
			if (E (b)->mh_stance == 2.0f &&
			    qc::VR_Bash_TorchPushing (self, other, Ent (ob), pfwd, speed * G->VR_MELEE_POMMEL_SWORD_))
			{
				// both = TRUE; // an open palm, the other hand pushing along with the flashlight in its fist
				both = G->TRUE_;
			}
			// self.vr_blow_time = time; // (bullet time's screen tap: vr_bullettime_tap_blow_quiet)
		}
	}
	self.set (&qfields::vr_blow_time, G->time);
	// if(VR_PlayerTime() - self.vr_motion_pushseen > 0.15)
	F (OFS_RETURN) = qc::VR_PlayerTime ();
	if ((F (OFS_RETURN) - self->vr_motion_pushseen) > 0.150000006f)
	{
		// self.vr_push_start = VR_PlayerTime();
		F (OFS_RETURN) = qc::VR_PlayerTime ();
		self.set (&qfields::vr_push_start, F (OFS_RETURN));
		// VR_Motion_Event("push", armed ? "bash" : "shove", both ? -1 : readyHand, 0, VRGetHandPos(readyHand), world,
		if (armed != 0.0f)
		{
			ternary_77527 = qstr::bash.id ();
		}
		else
		{
			ternary_77527 = qstr::shove.id ();
		}
		if (both != 0.0f)
		{
			ternary_77528 = -1.0f;
		}
		else
		{
			ternary_77528 = readyHand;
		}
		v10 = (self->handpos * float (readyHand != G->cVR_OffHand)) +
		      (self->offhandpos * float (readyHand == G->cVR_OffHand));
		// both ? "two hands" : "one hand");
		if (both != 0.0f)
		{
			ternary_77529 = qstr::two_hands.id ();
		}
		else
		{
			ternary_77529 = qstr::one_hand.id ();
		}
		qc::VR_Motion_Event (qstr::push, Str (ternary_77527), ternary_77528, 0.0f, v10, G->world, Str (ternary_77529));
	}
	// self.vr_motion_pushseen = VR_PlayerTime();
	F (OFS_RETURN) = qc::VR_PlayerTime ();
	self.set (&qfields::vr_motion_pushseen, F (OFS_RETURN));
	// VRSetMeleeHitSoundPlayed(readyHand, TRUE);
	qc::VRSetMeleeHitSoundPlayed (self, readyHand, G->TRUE_);
	// b.mh_hit_ent = world;
	Ent (b).set (&qfields::mh_hit_ent, G->world);
	// VR_Melee_HitClear(b); // (one swing, many things: spent all the same)
	qc::VR_Melee_HitClear (Ent (b));
	// b.mh_hit_time = VR_PlayerTime();
	F (OFS_RETURN) = qc::VR_PlayerTime ();
	Ent (b).set (&qfields::mh_hit_time, F (OFS_RETURN));
	// b.mh_hit_touch = VR_PlayerTime();
	F (OFS_RETURN) = qc::VR_PlayerTime ();
	Ent (b).set (&qfields::mh_hit_touch, F (OFS_RETURN));
	// if(both)
	if (both != 0.0f)
	{
		// VRSetMeleeHitSoundPlayed(other, TRUE);
		qc::VRSetMeleeHitSoundPlayed (self, other, G->TRUE_);
		// ob.mh_hit_ent = world;
		Ent (ob).set (&qfields::mh_hit_ent, G->world);
		// VR_Melee_HitClear(ob);
		qc::VR_Melee_HitClear (Ent (ob));
		// ob.mh_hit_time = VR_PlayerTime();
		F (OFS_RETURN) = qc::VR_PlayerTime ();
		Ent (ob).set (&qfields::mh_hit_time, F (OFS_RETURN));
		// ob.mh_hit_touch = VR_PlayerTime();
		F (OFS_RETURN) = qc::VR_PlayerTime ();
		Ent (ob).set (&qfields::mh_hit_touch, F (OFS_RETURN));
	}
	// if(armed)
	if (armed != 0.0f)
	{
		// vector pushVel = VR_Bash_PushVel(b);
		pushVel = qc::VR_Bash_PushVel (Ent (b));
		// if(both && ob.mh_stance)
		if (both && E (ob)->mh_stance)
		{
			// pushVel = (pushVel + VR_Bash_PushVel(ob)) * 0.5;
			v9 = pushVel + qc::VR_Bash_PushVel (Ent (ob));
			pushVel = v9 * 0.5f;
		}
		// float m2u = VRMetersToUnits();
		m2u = qc::VRMetersToUnits ();
		// self.vr_bashdef_mvn = VR_Blow_ToWorld(bm.mh_vnear) * m2u;
		v9 = qc::VR_Blow_ToWorld (self, E (bm)->mh_vnear) * m2u;
		self.set (&qfields::vr_bashdef_mvn, v9);
		// self.vr_bashdef_mvf = VR_Blow_ToWorld(bm.mh_vfar) * m2u;
		v9 = qc::VR_Blow_ToWorld (self, E (bm)->mh_vfar) * m2u;
		self.set (&qfields::vr_bashdef_mvf, v9);
		// self.vr_bashdef_ovn = VR_Blow_ToWorld(bo.mh_vnear) * m2u;
		v9 = qc::VR_Blow_ToWorld (self, E (bo)->mh_vnear) * m2u;
		self.set (&qfields::vr_bashdef_ovn, v9);
		// self.vr_bashdef_ovf = VR_Blow_ToWorld(bo.mh_vfar) * m2u;
		v9 = qc::VR_Blow_ToWorld (self, E (bo)->mh_vfar) * m2u;
		self.set (&qfields::vr_bashdef_ovf, v9);
		// VR_Bash_DeflectStart(both ? -1 : readyHand, fwd, pushVel, both);
		if (both != 0.0f)
		{
			ternary_77534 = -1.0f;
		}
		else
		{
			ternary_77534 = readyHand;
		}
		qc::VR_Bash_DeflectStart (self, ternary_77534, fwd, pushVel, both);
	}
	// if(VR_PlayerTime() < self.vr_bash_time)
	F (OFS_RETURN) = qc::VR_PlayerTime ();
	if (F (OFS_RETURN) < self->vr_bash_time)
	{
		// return;
		return;
	}
	// float hits = VR_Bash_Find(readyHand, b, fwd);
	hits = qc::VR_Bash_Find (self, readyHand, Ent (b), fwd);
	// if(both && !hits && ob.mh_stance)
	if ((both && (!hits)) && E (ob)->mh_stance)
	{
		// hits = VR_Bash_Find(other, ob, fwd);
		hits = qc::VR_Bash_Find (self, other, Ent (ob), fwd);
	}
	// if(!hits)
	if (!QI (hits))
	{
		// return; // a push at the air: nothing yet (the push may still reach something)
		return;
	}
	// vector at = both ? (VRGetHandPos(cVR_MainHand) + VRGetHandPos(cVR_OffHand)) * 0.5 : VRGetHandPos(readyHand);
	if (both != 0.0f)
	{
		v13 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
		ternary_77539 = (v13 + ((self->handpos * 0.0f) + (self->offhandpos * 1.0f))) * 0.5f;
	}
	else
	{
		ternary_77539 = (self->handpos * float (readyHand != G->cVR_OffHand)) +
		                (self->offhandpos * float (readyHand == G->cVR_OffHand));
	}
	at = ternary_77539;
	// if(armed)
	if (armed != 0.0f)
	{
		// at = (b.mh_near + b.mh_far) * 0.5;
		at = (E (b)->mh_near + E (b)->mh_far) * 0.5f;
	}
	// VR_Bash_Land(readyHand, both, armed, hits, at, fwd, both ? 1 : VR_BASH_ONE_DAMAGE, VR_Shove_HandsPush(both),
	if (both != 0.0f)
	{
		ternary_77542 = 1.0f;
	}
	else
	{
		ternary_77542 = G->VR_MELEE_POMMEL_SWORD_;
	}
	F (OFS_RETURN) = qc::VR_Shove_HandsPush (both);
	// VR_Bash_PushVel(b) * pfwd, b.mh_push_dist);
	t19 = F (OFS_RETURN);
	t20 = qdot (qc::VR_Bash_PushVel (Ent (b)), pfwd);
	F (54562) = E (b)->mh_push_dist;
	F (54559) = t20;
	QCALL (qc::VR_Bash_Land, readyHand, both, armed, hits, at, fwd, ternary_77542, t19);
	// };
}

// kickhit: a flat blow's stamina without a monster met (VR_Bash_Pay's cost, the kick's vr_flat_kick_stamina times it) times
// `xShare`: a miss's vr_flat_blow_miss_stamina, a wall or a prop met 1.
void VR_FlatBlow_PayShare (float xBoth, float xShare)
{
	QCPP_VM ();
	qvr::flatkick::GameReport& kickReport = qvr::flatkick::gameReport ();
	kickReport.missPaid = 0.0f;
	if (!qbi::cvar_hget (G->cvarh_vr_shove_stamina) || xShare <= 0.0f)
	{
		return;
	}
	float cost = qbi::cvar_hget (xBoth != 0.0f ? G->cvarh_vr_shove_stamina_cost_2h : G->cvarh_vr_shove_stamina_cost);
	if (qvr::flatkick::gameKicking ())
	{
		cost = cost * qvr::flatkick::gameStaminaMul (G->self.ed ());
	}
	else if (qc::VR_FlatPlay (G->self))
		cost *= qvr::flatkick::flatScale (false).stamina;
	cost = cost * xShare;
	kickReport.missPaid = cost;
	qc::VR_Stamina_Effort (game::self (), cost, qstr::shove);
}

// kickhit (his words 2026-12-01: "Kicking against geometry ... should ... hit it like a melee attack (impact sound,
// decals, etc)"; "Kicking a large prop should also count as a melee attack"): the kick's foot met `xEnt` (world, a brush
// entity, a prop) at `xAt` (its surface, normal `xNormal`) going `xFwd`: a damageable one takes the kick's damage (a crate
// broken, an explosive box set off); the world a blunt dent (vr_decal_melee) and the gunshot's puff of dust, as a fist or
// a gun's bash on a wall (W_FistMelee, W_GunMelee); its sound VR_FlatKick_Sound's (the puff's own bullet hit is silent
// where a foot's impact just played: vr_impacts.cpp soundedAt).
void VR_FlatKick_Strike (int xEnt, glm::vec3 xAt, glm::vec3 xNormal, glm::vec3 xFwd, float xDmg)
{
	QCPP_VM ();
	const glm::vec3 org = xAt - (xFwd * 4.0f);
	if (xEnt != G->world.ofs () && E (xEnt)->takedamage != 0.0f)
	{
		qvr::flatkick::gameReport ().struckSound++;
		qvr::flatkick::gameReport ().struckDamage += xDmg;
		qc::VR_FlatKick_Melee (xEnt, xAt, xFwd, xDmg); // (kickmelee2: the foot's melee hit, a body's too)
		return;
	}
	// (A blunt dent: mark 0, its size by the damage, as VR_Melee_WallMark's; on the world and a brush, not on a prop.)
	if (xEnt == G->world.ofs () || E (xEnt)->solid == 4.0f)
	{
		const float size = qbi::min_ (999.0f, qbi::max_ (1.0f, qbi::rint (xDmg * 4.0f)));
		bi::particle2 (xAt + (xNormal * 2.0f), xFwd * 7.0f, G->QVR_DECAL_MELEEMARK_, size);
	}
	VR_FlatKick_Sound (xEnt, xAt, xNormal); // (before the puff: soundedAt)
	qc::BroadcastGunshotEffect (org);
	qvr::flatkick::gameReport ().struckSound++;
}

// kickmelee (his words 2026-12-01: "can you make the kick and jump-kick disarm enemies if the kick hits their weapon? In
// general, they should share the same code paths and interactions as other melee attacks such as punches"): the kick's
// foot, its path `xFrom`..`xTo` going `xFwd`, as a punch's strike on each armed enemy's weapon near it: the punch's own
// test (VR_AG_BlowOnWeapon, asked for hand -1 while FootBlow holds the foot: its sweep against the weapon's and its gun
// hand's volumes, the strike speed it needs, a raised parry's roll), disarmed as a punch disarms (VR_AG_DisarmBy) or
// parried as a punch is (VR_AGPar_Parried, the hand's haptics left out). The shove on the body follows (VR_Bash_Land).
// How many weapons it struck (disarmed or parried: a blow landed).
int VR_FlatKick_Weapons (glm::vec3 xFrom, glm::vec3 xTo, glm::vec3 xFwd)
{
	QCPP_VM ();
	qvr::flatkick::GameReport& kickReport = qvr::flatkick::gameReport ();
	qvr::flatkick::FootBlow& foot = qvr::flatkick::gameFoot ();
	foot.from = xFrom;
	foot.to = xTo;
	foot.radius = qbi::max_ (0.0f, qvr::vr_flat_kick_foot_radius.value);
	const auto leg = qvr::flatkick::physical (G->self.ed ());
	foot.speed = qvr::flatkick::gameStrikeSpeed () * leg.power;
	foot.vel = xFwd * (foot.speed * qc::VRMetersToUnits ());
	foot.exact = leg.active || qvr::vr_flat_kick_disarm_exact.value !=
	                               0.0f; // (kickdisarm2: only on the weapon itself, VR_AG_StrikeMeets)
	foot.margin = qbi::max_ (0.0f, qvr::vr_flat_kick_disarm_margin.value);
	kickReport.footWeaponGap = 999.0f; // (kickWeaponMet: the nearest weapon's, this kick)
	kickReport.footWeaponAt = -1.0f;
	kickReport.footWeaponAside = -1.0f;
	kickReport.footWeaponAhead = 0.0f;
	foot.torso = qbi::max_ (0.0f, qvr::vr_flat_kick_disarm_torso.value);
	foot.front = qbi::max_ (0.0f, qvr::vr_flat_kick_disarm_front.value);
	// (kickdisarm3: the blow's spot, vr_flat_kick_debug's marker: on a weapon as he sees it, the foot on it too.)
	if (leg.active || qvr::vr_flat_kick_disarm_spot.value == 0.0f ||
	    !qvr::flatkick::kickSpot (G->self.ed (),
	                              G->self->v_viewangle.y,
	                              G->self->v_viewangle.x,
	                              foot.spotOfs,
	                              kickReport.spotEnt,
	                              foot.spot,
	                              foot.eye))
	{
		foot.spotOfs = 0;
		kickReport.spotEnt = 0;
	}
	kickReport.spotWeaponGap = 999.0f;
	kickReport.strikeSpeed = foot.speed;
	kickReport.footFrom = xFrom;
	kickReport.footTo = xTo;
	// (The armed ones first, gathered: what the strike sets off (a weapon thrown loose) may search again.)
	int armed[8] = {};
	int n = 0;
	const float reach = qbi::vlen (xTo - xFrom) * 0.5f + 64.0f;
	kickReport.weaponNear = 0;
	RadiusList inRange ((xFrom + xTo) * 0.5f, reach);
	for (int e = inRange.next (); e && n < 8; e = inRange.next ())
	{
		kickReport.weaponNear += (float)((int)E (e)->flags & (int)G->FL_MONSTER_) != 0.0f ? 1 : 0;
		if (e != G->self.ofs () && E (e)->vr_ag != 0.0f && E (e)->vr_ag_prop && E (e)->health > 0.0f)
		{
			armed[n++] = e;
		}
	}
	foot.on = true;
	int struck = 0;
	for (int i = 0; i < n; i++)
	{
		const Ent g (armed[i]);
		kickReport.weaponTries++;
		const float r = qc::VR_AG_BlowOnWeapon (g, G->self, -1.0f, glm::vec3 (0.0f));
		if (r == qk::VR_AG_STRIKE_DISARM)
		{
			kickReport.disarms++;
			struck++;
		}
		else if (r == qk::VR_AG_STRIKE_PARRY)
		{
			kickReport.parried++;
			struck++;
			qc::VR_AGPar_Parried (g, G->self, -1.0f, 0.0f);
			G->vr_agpar_now = G->cVR_OffHand;
		}
	}
	if (leg.active && n && qvr::vr_flatplay_debug.value != 0.0f)
	{
		Con_Printf ("flatkick: tracked weapon gap %.1f, strike %.1f m/s, disarms %d, parries %d\n",
		            kickReport.footWeaponGap,
		            foot.speed,
		            kickReport.disarms,
		            kickReport.parried);
	}
	foot = qvr::flatkick::FootBlow {};
	return struck;
}

// quadkick (his words 2026-12-01: "make the kick damage scale a bit harder with quad damage on? And also the physics push
// amount. Damage should be 1.5x higher (after quad is applied), and push 1.5x higher too"): the kick's (a front kick, a
// jumping one, a stomp) extra times xMul (vr_flat_kick_quad_damage, vr_flat_kick_quad_push) while he has the quad, on top of
// quad's own x4 (T_Damage); 1 without it.
static float VR_FlatKick_QuadMul (Ent self, float xMul)
{
	QCPP_VM ();
	return self->super_damage_finished > G->time ? qbi::max_ (0.0f, xMul) : 1.0f;
}

// vr_melee_bash.qc:1436
void VR_FlatShove (float xHand, float xBoth)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatShove);
	const Ent self = game::self ();
	float t1 = F (77518); // (read before written on a path: the VM's slot)
	float swv, m2u, oldStance, hits, ternary_77516, t0, t3, t4;
	int ternary, b;
	glm::vec3 fwd, oldGrip, at, v0;
	// if(!VR_FlatPlay(self) || !cvar_hget(cvarh_vr_flat_shove) || !cvar_hget(cvarh_vr_bash) || !self.ishuman ||
	t0 = !qc::VR_FlatPlay (G->self) && !qvr::flatkick::gameKicking (); // (vrkick: a headset player's kick is this blow too)
	if (!QI (t0))
	{
		t1 = !qvr::flatkick::gameKicking () &&
		     !bi::clientpref (G->self, G->cvarh_vr_flat_shove); // (the kick: its own switch, vr_flat_kick)
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_bash);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !self->ishuman;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// self.health <= 0)
		t1 = self->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(VR_PlayerTime() < self.vr_bash_time)
	F (OFS_RETURN) = qc::VR_PlayerTime ();
	if (F (OFS_RETURN) < self->vr_bash_time)
	{
		// VR_Melee_Event(sprintf("flat shove, hand %g, cooling down", xHand));
		qc::VR_Melee_Event (Str (QI (bi::sprintf (qstr::flat_shove_hand_g_cooling_down, xHand).bits ())));
		// return;
		return;
	}
	// (flatkick: the front kick is this blow with its own numbers, VR_FlatKick; the tests read the report)
	const bool kick = qvr::flatkick::gameKicking ();
	qvr::flatkick::GameReport& kickReport = qvr::flatkick::gameReport ();
	if (kick)
	{
		kickReport.kicks++;
	}
	else if (xBoth != 0.0f)
	{
		kickReport.shoves++;
	}
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits ();
	const auto leg = kick ? qvr::flatkick::physical (G->self.ed ()) : qvr::flatkick::Physical {};
	const float blowYaw = kick ? qvr::flatkick::blowYaw (G->self.ed (), self->v_viewangle.y) : self->v_viewangle.y;
	fwd = qc::VRForwardOf (glm::vec3 (0.0f, 1.0f, 0.0f) * blowYaw);
	// if(xBoth)
	if (xBoth != 0.0f)
	{
		// makevectors('0 1 0' * self.v_viewangle_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * blowYaw);
		// vr_bash_across = v_right * (VR_FLATSHOVE_APART * 0.5 * m2u);
		G->vr_bash_across = G->v_right * (0.150000006f * m2u);
	}
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow (self, xHand).ofs ();
	// float oldStance = b.mh_stance;
	oldStance = E (b)->mh_stance;
	// vector oldGrip = b.mh_grip;
	oldGrip = E (b)->mh_grip;
	// b.mh_stance = 2; // (an open palm's push: VR_Bash_Find sweeps the palm forward)
	Ent (b).set (&qfields::mh_stance, 2.0f);
	// b.mh_grip = VRGetHeadPos(self) - '0 0 1' * (VR_FLATSHOVE_DOWN * m2u) + fwd * (VR_FLATSHOVE_OUT * m2u);
	QSETV (OFS_RETURN, qc::VRGetHeadPos (G->self));
	v0 = QV (OFS_RETURN) - (glm::vec3 (0.0f, 0.0f, 1.0f) * (G->VR_BLADE_FROM_CLUB_ * m2u));
	v0 = v0 + (fwd * (G->VR_BLADE_FROM_CLUB_ * m2u));
	if (leg.active)
	{
		fwd = leg.dir;
		v0 = (leg.from + leg.to) * 0.5f;
		G->vr_bash_across = (leg.to - leg.from) * 0.5f;
		kickReport.aimZ = leg.to.z;
	}
	else if (kick)
	{
		// The kick goes for the torso height of what is in front (vr_flat_kick_aim_*: the drawn leg's aim too), tilted a
		// little by the view's pitch (kickaim: vr_flat_kick_tilt_*).
		const qvr::flatkick::Aim aim = qvr::flatkick::torsoAim (G->self.ed (), blowYaw, self->v_viewangle.x);
		v0.z = aim.z;
		// kickaim2: the sweep moved toward the kicking leg (vr_flat_kick_sweep_side): it lands where the drawn foot does.
		v0 = v0 + glm::vec3 (fwd.y, -fwd.x, 0.0f) * qvr::flatkick::sweepSide ();
		kickReport.aimZ = aim.z;
		kickReport.torsoZ = aim.z;
		kickReport.target = aim.target;
		kickReport.tiltPitch = aim.tiltPitch;
		kickReport.tiltYaw = aim.tiltYaw;
		kickReport.viewPitch = self->v_viewangle.x;
	}
	Ent (b).set (&qfields::mh_grip, v0);
	// vector at = b.mh_grip;
	at = E (b)->mh_grip;
	// vr_bash_reach_mul = max(0.1, cvar_hget(cvarh_vr_flat_shove_reach));
	G->vr_bash_reach_mul = qbi::max_ (0.100000001f,
	                                  kick ? qvr::vr_flat_kick_sweep_reach.value
	                                       : qbi::cvar_hget (G->cvarh_vr_flat_shove_reach));
	// vr_bash_pad_mul = max(0.1, cvar_hget(cvarh_vr_flat_shove_width));
	G->vr_bash_pad_mul = qbi::max_ (0.100000001f,
	                                kick ? qvr::vr_flat_kick_sweep_width.value
	                                     : qbi::cvar_hget (G->cvarh_vr_flat_shove_width));
	// float hits = VR_Bash_Find(xHand, b, fwd);
	// The measured segment already spans the strike. Suppress the palm's extra forward travel.
	if (leg.active)
		G->vr_bash_pad_mul = 0.75f;
	hits = qc::VR_Bash_Find (self, xHand, Ent (b), leg.active ? glm::vec3 (0.0f) : fwd);
	kickReport.hits = static_cast<int> (hits);
	// (kickhit: the blow's line for the props and the walls: the kick's foot from the hip out (footPath), the shove's hands
	// from his middle out over the sweep's reach (VR_Bash_FindNow's), the two hands as far either side.)
	glm::vec3 lineFrom, lineTo;
	const glm::vec3 lineAcross = G->vr_bash_across;
	int weapons = 0;
	if (leg.active)
	{
		lineFrom = leg.from;
		lineTo = leg.to;
	}
	else if (kick)
	{
		qvr::flatkick::footPath (G->self.ed (), blowYaw, kickReport.aimZ, lineFrom, lineTo);
	}
	else
	{
		lineFrom = glm::vec3 (self->origin.x, self->origin.y, at.z);
		lineTo = at + fwd * (G->VR_BLADE_FROM_AXE_ * m2u * G->vr_bash_reach_mul + 2.0f);
	}
	if (kick)
	{
		qc::VR_Buttons_FootStrike (self, lineFrom, lineTo);
	}
	// The kick's contact (a wall, a brush, a prop's mesh) when no monster took it: a melee hit there (VR_FlatKick_Strike).
	const qvr::flatkick::Contact
	    contact = QI (hits)
	                  ? qvr::flatkick::Contact {}
	                  : qvr::flatkick::contact (G->self.ed (),
	                                            lineFrom,
	                                            lineTo,
	                                            kick ? qbi::max_ (0.0f, qvr::vr_flat_kick_foot_radius.value) : 0.0f);
	// (kicksound: a kick that meets a wall or a prop is its impact alone, no whoosh. Before the blow's sounds: a hit on a
	// body or a weapon takes the whoosh's channel.)
	// float swv = clamp(cvar_hget(cvarh_vr_flat_shove_swish), 0, 1);
	swv = kick && contact.hit ? 0.0f : qc::clamp (qbi::cvar_hget (G->cvarh_vr_flat_shove_swish), 0.0f, 1.0f);
	// if(swv > 0)
	if (swv > 0.0f)
	{
		// vr_melee_whoosh_alt = !vr_melee_whoosh_alt;
		G->vr_melee_whoosh_alt = !G->vr_melee_whoosh_alt;
		// VR_Swish_Play(vr_melee_whoosh_alt ? "knight/sword2.wav" : "knight/sword1.wav", VRGetHandChannel(xHand), swv,
		if (G->vr_melee_whoosh_alt != 0.0f)
		{
			ternary = qstr::knight_sword2_wav.id ();
		}
		else
		{
			ternary = qstr::knight_sword1_wav.id ();
		}
		t4 = (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand));
		// clamp(cvar_hget(cvarh_vr_flat_shove_swish_pitch), -30, 30));
		qc::VR_Swish_Play (self,
		                   Str (ternary),
		                   t4,
		                   swv,
		                   qc::clamp (qbi::cvar_hget (G->cvarh_vr_flat_shove_swish_pitch), -30.0f, 30.0f));
	}
	if (kick)
	{
		weapons = qc::VR_FlatKick_Weapons (lineFrom, lineTo, fwd); // (kickmelee: a punch's strike on an armed enemy's weapon)
	}
	// vr_bash_reach_mul = 0;
	G->vr_bash_reach_mul = 0.0f;
	// vr_bash_pad_mul = 0;
	G->vr_bash_pad_mul = 0.0f;
	// vr_bash_across = '0 0 0';
	G->vr_bash_across = glm::vec3 (0.0f, 0.0f, 0.0f);
	// b.mh_stance = oldStance;
	Ent (b).set (&qfields::mh_stance, oldStance);
	// b.mh_grip = oldGrip;
	Ent (b).set (&qfields::mh_grip, oldGrip);
	// self.vr_blow_time = time; // (bullet time's screen tap: vr_bullettime_tap_blow_quiet)
	self.set (&qfields::vr_blow_time, G->time);
	// VR_Motion_Event("push", "shove", xHand, 0, at, world, "flatscreen");
	qc::VR_Motion_Event (qstr::push, qstr::shove, xHand, 0.0f, at, G->world, qstr::flatscreen);
	// VR_Bash_Land(xHand, xBoth, FALSE, hits, at, fwd, (xBoth ? 1 : VR_BASH_ONE_DAMAGE) * max(0, cvar_hget(cvarh_vr_flat_shove_damage)),
	if (xBoth != 0.0f)
	{
		ternary_77516 = 1.0f;
	}
	else
	{
		ternary_77516 = G->VR_MELEE_POMMEL_SWORD_;
	}
	t3 = ternary_77516 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_shove_damage));
	// VR_Shove_HandsPush(xBoth) * max(0, cvar_hget(cvarh_vr_flat_shove_push)), 0, 0);
	t4 = qc::VR_Shove_HandsPush (xBoth);
	t4 = t4 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_shove_push));
	if (kick)
	{
		t3 = t3 * leg.power * qvr::flatkick::gameDamageMul () *
		     VR_FlatKick_QuadMul (self, qvr::vr_flat_kick_quad_damage.value); // (jumpkick: a jumping kick's times its own)
		t4 = t4 * leg.power * qvr::flatkick::gamePushMul () * VR_FlatKick_QuadMul (self, qvr::vr_flat_kick_quad_push.value);
	}
	// The headset kick shares these base tunings. Apply the desktop balance only on its player's seat.
	if (qc::VR_FlatPlay (self))
	{
		const qvr::flatkick::FlatScale scale = qvr::flatkick::flatScale (kick);
		t3 *= scale.damage;
		t4 *= scale.push;
	}
	kickReport.push = t4;
	if (kick)
	{
		kickReport.damage = t3;
	}
	// kickhit (his words 2026-12-01: "Kicking and shoving large props should apply a force to them"): the loose props on the
	// blow's line pushed by its push (vr_flat_blow_prop_speed times it, vr_flat_blow_prop_mass behind it: a heavy one moves less).
	{
		int first = 0;
		const float propSpeed = qbi::max_ (0.0f, qvr::vr_flat_blow_prop_speed.value) * t4;
		const float propMass = qbi::max_ (0.0f, qvr::vr_flat_blow_prop_mass.value);
		kickReport.props = leg.active
		                       ? qvr::flatkick::pushPhysical (G->self.ed (), leg, propSpeed, first)
		                       : qvr::flatkick::pushProps (lineFrom, lineTo, lineAcross, propSpeed, propMass, first);
		if (!kick)
		{
			// (A shove's body behind its hands: a prop lower than them (a crate, a barrel on the floor) met at his hips, the
			// kick's height, as far out.)
			int low = 0;
			const glm::vec3 drop (0.0f, 0.0f, lineFrom.z - (self->origin.z - 4.0f));
			kickReport.props += qvr::flatkick::pushProps (lineFrom - drop, lineTo - drop, glm::vec3 (0.0f), propSpeed, propMass, low);
			first = first ? first : low;
		}
		kickReport.propNum = first;
	}
	kickReport.struck = 0;
	kickReport.struckEnt = 0;
	if (kick && contact.hit)
	{
		kickReport.struck = contact.prop ? 2 : 1;
		kickReport.struckEnt = contact.ent;
		kickReport.struckDist = contact.dist;
		qc::VR_FlatKick_Strike (contact.ent > 0 ? EDICT_TO_PROG (EDICT_NUM (contact.ent)) : G->world.ofs (),
		                        contact.point,
		                        contact.normal,
		                        fwd,
		                        t3 * qbi::cvar_hget (G->cvarh_vr_bash_damage));
	}
	// if(!hits)
	if (!QI (hits))
	{
		// (kickhit, his words 2026-12-01: "Missed shoves and kicks should also deplete stamina with a multiplier, let's start
		// with 0.2x": nothing met at all; a wall or a prop met is a blow landed, its whole cost.)
		const bool missed = !contact.hit && kickReport.props == 0 && weapons == 0;
		qc::VR_FlatBlow_PayShare (xBoth, missed ? qbi::max_ (0.0f, qvr::vr_flat_blow_miss_stamina.value) : 1.0f);
		if (missed)
		{
			kickReport.missed++;
		}
		// VR_Melee_Event(sprintf("flat shove, hand %g, nothing in reach", xHand));
		qc::VR_Melee_Event (Str (QI (bi::sprintf (qstr::flat_shove_hand_g_nothing_in, xHand).bits ())));
		// return;
		return;
	}
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	qvr::flatkick::setGameFlatBlow (true);
	QCALL (qc::VR_Bash_Land, xHand, xBoth, G->cVR_OffHand, hits, at, fwd, t3, t4);
	qvr::flatkick::setGameFlatBlow (false);
	// };
}

// flatkick (his words 2026-12-01: "a flatscreen-only front kick ... cost more stamina than a two-handed shove (50% more),
// but be a bit stronger (stronger push force) and be more likely to cause the kicked enemy to fall down"): the
// two-handed shove's blow (VR_FlatShove, both hands) with the kick's numbers, which VR_Bash_Pay (the stamina),
// VR_FlatShove (the torso aim, the reach, the push, the damage) and VR_Knockdown_Try (the chance) read while it runs.
// Impulse 19 (weapons.cpp), sent by the drawn kick as the leg reaches out (vr_flatkick.cpp).
void VR_FlatKick ()
{
	QCPP_VM ();
	if (qvr::clientprefs::of (qvr::vr_flat_kick, G->self.ed ()) == 0.0f &&
	    !qvr::flatkick::trackedFlags (G->self.ed ())) // controller and flat kicks
	{
		return;
	}
	qvr::flatkick::setGameKicking (true, qvr::flatkick::jumpKick (G->self.ed ())); // (jumpkick: pressed in the air)
	qc::VR_FlatShove (G->cVR_OffHand, 1.0f);
	qvr::flatkick::setGameKicking (false);
}

// kickstomp (his words 2026-12-01: "make the kick action perform a stomp when looking almost straight down ... Should deal
// roughly the same damage as a punch and have a lower stamina cost than a front kick"): the flat kick looking down past
// vr_flat_kick_stomp_pitch, as the foot comes down (impulse 114, sent by vr_flatkick.cpp): a knocked-down enemy or a corpse
// lying at the spot (qvr::flatkick::stompAim; never a standing one) takes a punch's melee hit from the foot
// (VR_FlatKick_Melee) for a punch's damage (Fist Damage times the melee multiplier and quad's, W_FistMelee's VRMeleeDmg
// without a swing's speed) times vr_flat_kick_stomp_damage; its stamina the front kick's times vr_flat_kick_stomp_stamina
// (one that meets nothing its miss share, vr_flat_blow_miss_stamina).
void VR_FlatStomp ()
{
	QCPP_VM ();
	if (qvr::vr_flatplay_debug.value != 0.0f)
	{
		Con_Printf ("flatstomp: the game's stomp (flat play %g)\n", qc::VR_FlatPlay (G->self));
	}
	if (qvr::clientprefs::of (qvr::vr_flat_kick, G->self.ed ()) == 0.0f &&
	    !qvr::flatkick::trackedFlags (G->self.ed ())) // controller and flat kicks
	{
		return;
	}
	const Ent self = game::self ();
	qvr::flatkick::StompReport& r = qvr::flatkick::stompReport ();
	r.stomps++;
	const float yaw = qvr::flatkick::blowYaw (G->self.ed (), self->v_viewangle.y);
	const float pitch = qvr::flatkick::trackedFlags (G->self.ed ()) ? 80.0f : self->v_viewangle.x;
	const qvr::flatkick::Stomp s = qvr::flatkick::stompAim (G->self.ed (), yaw, pitch);
	self.set (&qfields::vr_blow_time, G->time); // (bullet time's screen tap: vr_bullettime_tap_blow_quiet)
	qc::VR_Buttons_FootStrike (self, s.at + glm::vec3 (0.0f, 0.0f, 24.0f), s.at);
	float cost = qbi::cvar_hget (G->cvarh_vr_shove_stamina_cost_2h) * qbi::max_ (0.0f, qvr::vr_flat_kick_stamina.value) *
	             qc::clamp (qvr::vr_flat_kick_stomp_stamina.value, 0.0f, 10.0f) *
	             qvr::flatkick::trackedStaminaMul (G->self.ed ());
	if (!s.found)
	{
		cost = cost * qc::clamp (qvr::vr_flat_blow_miss_stamina.value, 0.0f, 1.0f);
	}
	r.stamina = qbi::cvar_hget (G->cvarh_vr_shove_stamina) != 0.0f ? cost : 0.0f;
	if (r.stamina > 0.0f)
	{
		qc::VR_Stamina_Effort (self, r.stamina, qstr::shove);
	}
	r.punch = qbi::cvar_hget (G->cvarh_vr_dmg_fist) * qbi::cvar_hget (G->cvarh_vr_melee_dmg_multiplier) *
	          qc::VRMeleeDmgQuadMult (self);
	r.quad = VR_FlatKick_QuadMul (self, qvr::vr_flat_kick_quad_damage.value); // (quadkick: the kick key's quad extra, a stomp's too)
	r.target = s.target;
	r.asked = 0.0f;
	r.damage = 0.0f;
	r.material = "";
	r.sounds = 0;
	r.pushed = false;
	r.pushWant = glm::vec3 (0.0f);
	r.pointVel = glm::vec3 (0.0f);
	r.limbPiece = -1;
	r.limbMul = 1.0f;
	r.prop = false;
	r.ahead = qvr::flatkick::stompAhead (G->self.ed (), pitch);
	// stomp3 (his words 2026-12-01: "It always makes a "thud" wooden sound irrespectively of the stomped material, the sound
	// should depend on the material"): flesh on a body, a prop's material, else the floor's texture (wood, metal, stone).
	edict_t* const floorEnt = E (G->self)->groundentity != G->world ? E (G->self)->groundentity.ed () : nullptr;
	r.material = qvr::physsound::stomp (G->self.ed (),
	                                    s.at,
	                                    s.found ? EDICT_NUM (s.target) : nullptr,
	                                    floorEnt,
	                                    qc::clamp (qvr::vr_flat_kick_stomp_sound_volume.value, 0.0f, 1.0f),
	                                    r.sounds);
	if (!s.found)
	{
		if (qvr::vr_flatplay_debug.value != 0.0f)
		{
			Con_Printf ("flatstomp: nothing lying at %.0f %.0f %.0f, stamina %.1f, the floor's sound %s\n",
			            s.spot.x,
			            s.spot.y,
			            s.spot.z,
			            r.stamina,
			            r.material);
		}
		return;
	}
	r.hits++;
	const int e = EDICT_TO_PROG (EDICT_NUM (s.target));
	edict_t* const ed = EDICT_NUM (s.target);
	const float healthWas = E (e)->health;
	r.prop = qvr::box3d::isBox3DProp (s.target);
	const auto leg = qvr::flatkick::physical (G->self.ed ());
	r.asked = r.punch * leg.power * qc::clamp (qvr::vr_flat_kick_stomp_damage.value, 0.0f, 20.0f) * r.quad;
	// stomp3 ("Stomps should also deal 2.5x damage (customizable) to dead ragdoll poppable limbs, so that they pop more
	// easily"): a corpse's ragdoll stomped on a limb or its head (the piece its wear counts: VR_Limb_CorpseWear).
	if (E (e)->health <= 0.0f && qvr::box3d::isRagdoll (s.target))
	{
		r.limbPiece = static_cast<int> (qc::VR_Limb_WearPiece (Ent (e), s.at));
		if (r.limbPiece >= 0)
		{
			r.limbMul = qc::clamp (qvr::vr_flat_kick_stomp_limb_damage.value, 0.0f, 20.0f);
			r.asked = r.asked * r.limbMul;
		}
	}
	if (E (e)->takedamage != 0.0f)
	{
		flatStompHit.get () = true;
		qc::VR_FlatKick_Melee (e, s.at, glm::vec3 (0.0f, 0.0f, -1.0f), r.asked);
		flatStompHit.get () = false;
	}
	r.damage = ed->free ? healthWas : healthWas - E (e)->health;
	// stomp3 ("The stomp should also impart some physics velocity to the stomped ragdoll/prop. I would prefer the foot to
	// sort of push the ragdoll downwards and move it a bit"): the struck point pushed down and a little along the stomp.
	if (!ed->free)
	{
		const float y = glm::radians (yaw);
		r.pushWant = glm::vec3 (0.0f, 0.0f, -qc::clamp (qvr::vr_flat_kick_stomp_push_down.value, 0.0f, 1000.0f)) +
		             glm::vec3 (qbi::cos (y), qbi::sin (y), 0.0f) *
		                 qc::clamp (qvr::vr_flat_kick_stomp_push_along.value, 0.0f, 1000.0f);
		if (leg.active)
		{
			r.pushWant = leg.dir * (leg.power * glm::length (r.pushWant));
		}
		r.pushed = glm::length (r.pushWant) > 1e-3f && qvr::box3d::push (ed, s.at, r.pushWant);
		if (r.pushed)
		{
			(void)qvr::box3d::pointVelocity (ed, s.at, r.pointVel);
		}
	}
	if (qvr::vr_flatplay_debug.value != 0.0f)
	{
		Con_Printf (
		    "flatstomp: on %d%s, asked %.1f (a punch's %.1f; limb %d x%.1f), lost %.1f, stamina %.1f, sound %s, pushed %d "
		    "(%.0f %.0f %.0f u/s)\n",
		    s.target,
		    r.prop ? " (a prop)" : "",
		    r.asked,
		    r.punch,
		    r.limbPiece,
		    r.limbMul,
		    r.damage,
		    r.stamina,
		    r.material,
		    r.pushed ? 1 : 0,
		    r.pointVel.x,
		    r.pointVel.y,
		    r.pointVel.z);
	}
}

// vr_melee_bash.qc:1497
void VR_FlatBash (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatBash);
	const Ent self = game::self ();
	float t1 = F (77526); // (read before written on a path: the VM's slot)
	float thing, other, both, m2u, ternary, swv, speed, ternary_77512, oldStance, hits, ternary_77515, t0, t5, t9, t10;
	int b, ternary_77510;
	glm::vec3 fwd, v3;
	// if(!VR_FlatPlay(self) || !cvar_hget(cvarh_vr_flat_bash) || !cvar_hget(cvarh_vr_bash) || !self.ishuman || self.health <= 0)
	// (vr_flat_bash retired 2026-12-08: the guard's bash is always on; its clause went with it)
	t0 = !qc::VR_FlatPlay (G->self);
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_bash);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !self->ishuman;
	}
	if ((t0 || t1) || self->health <= 0.0f)
	{
		// return;
		return;
	}
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow (self, xHand).ofs ();
	// float thing = VR_Melee_Thing(self, xHand);
	thing = qc::VR_Melee_Thing (G->self, xHand);
	// if(!VR_Melee_HoldsWeapon(thing) || !VR_Melee_Line(self, xHand, thing))
	if (!qc::VR_Melee_HoldsWeapon (thing) || !qc::VR_Melee_Line (G->self, xHand, thing))
	{
		// VR_Melee_Event(sprintf("flat bash, hand %g, no weapon", xHand));
		qc::VR_Melee_Event (Str (QI (bi::sprintf (qstr::flat_bash_hand_g_no_weapon, xHand).bits ())));
		// return;
		return;
	}
	// b.mh_near = vr_mline_near;
	Ent (b).set (&qfields::mh_near, G->vr_mline_near);
	// b.mh_grip = vr_mline_grip;
	Ent (b).set (&qfields::mh_grip, G->vr_mline_grip);
	// b.mh_far = vr_mline_far;
	Ent (b).set (&qfields::mh_far, G->vr_mline_far);
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// float both = VRGet2HAiming(self) && VRIsHandEmpty(self, other);
	t5 = !(!(float)((int)self->vrbits0 & (int)G->FL_MONSTER_));
	if (t5 != 0.0f)
	{
		F (OFS_RETURN) = qc::VRIsHandEmpty (G->self, other);
	}
	both = t5 && F (OFS_RETURN);
	// vector fwd = VRForwardOf('0 1 0' * self.v_viewangle_y);
	fwd = qc::VRForwardOf (glm::vec3 (0.0f, 1.0f, 0.0f) * self->v_viewangle.y);
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits ();
	// self.vr_blow_time = time; // (bullet time's screen tap: vr_bullettime_tap_blow_quiet)
	self.set (&qfields::vr_blow_time, G->time);
	// self.vr_push_start = VR_PlayerTime(); // (its stamina once a push: VR_Bash_Pay)
	self.set (&qfields::vr_push_start, qc::VR_PlayerTime ());
	// VR_Motion_Event("push", "bash", both ? -1 : xHand, 0, VRGetHandPos(xHand), world, "flatscreen");
	if (both != 0.0f)
	{
		ternary = -1.0f;
	}
	else
	{
		ternary = xHand;
	}
	qc::VR_Motion_Event (qstr::push,
	                     qstr::bash,
	                     ternary,
	                     0.0f,
	                     (self->handpos * float (xHand != G->cVR_OffHand)) +
	                         (self->offhandpos * float (xHand == G->cVR_OffHand)),
	                     G->world,
	                     qstr::flatscreen);
	// float swv = clamp(cvar_hget(cvarh_vr_flat_shove_swish), 0, 1);
	swv = qc::clamp (qbi::cvar_hget (G->cvarh_vr_flat_shove_swish), 0.0f, 1.0f);
	// if(swv > 0)
	if (swv > 0.0f)
	{
		// vr_melee_whoosh_alt = !vr_melee_whoosh_alt;
		G->vr_melee_whoosh_alt = !G->vr_melee_whoosh_alt;
		// VR_Swish_Play(vr_melee_whoosh_alt ? "knight/sword2.wav" : "knight/sword1.wav", VRGetHandChannel(xHand), swv,
		if (G->vr_melee_whoosh_alt != 0.0f)
		{
			ternary_77510 = qstr::knight_sword2_wav.id ();
		}
		else
		{
			ternary_77510 = qstr::knight_sword1_wav.id ();
		}
		t9 = (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand));
		// clamp(cvar_hget(cvarh_vr_flat_shove_swish_pitch), -30, 30));
		qc::VR_Swish_Play (self,
		                   Str (ternary_77510),
		                   t9,
		                   swv,
		                   qc::clamp (qbi::cvar_hget (G->cvarh_vr_flat_shove_swish_pitch), -30.0f, 30.0f));
	}
	// float speed = max(0.1, cvar_hget(cvarh_vr_bash_speed));
	speed = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_bash_speed));
	// self.vr_bashdef_mvn = self.vr_bashdef_mvf = self.vr_bashdef_ovn = self.vr_bashdef_ovf = fwd * (speed * m2u);
	v3 = fwd * (speed * m2u);
	self.set (&qfields::vr_bashdef_ovf, v3);
	self.set (&qfields::vr_bashdef_ovn, v3);
	self.set (&qfields::vr_bashdef_mvf, v3);
	self.set (&qfields::vr_bashdef_mvn, v3);
	// VR_Bash_DeflectStart(both ? -1 : xHand, fwd, VR_Blow_ToPlaySpace(fwd) * speed, both);
	if (both != 0.0f)
	{
		ternary_77512 = -1.0f;
	}
	else
	{
		ternary_77512 = xHand;
	}
	v3 = qc::VR_Blow_ToPlaySpace (self, fwd) * speed;
	qc::VR_Bash_DeflectStart (self, ternary_77512, fwd, v3, both);
	// if(VR_PlayerTime() < self.vr_bash_time)
	F (OFS_RETURN) = qc::VR_PlayerTime ();
	if (F (OFS_RETURN) < self->vr_bash_time)
	{
		// VR_Melee_Event(sprintf("flat bash, hand %g, cooling down", xHand));
		qc::VR_Melee_Event (Str (QI (bi::sprintf (qstr::flat_bash_hand_g_cooling_down, xHand).bits ())));
		// return;
		return;
	}
	// float oldStance = b.mh_stance;
	oldStance = E (b)->mh_stance;
	// b.mh_stance = 1; // (a weapon's: VR_Bash_Find sweeps its line forward)
	Ent (b).set (&qfields::mh_stance, 1.0f);
	// float hits = VR_Bash_Find(xHand, b, fwd);
	hits = qc::VR_Bash_Find (self, xHand, Ent (b), fwd);
	// b.mh_stance = oldStance;
	Ent (b).set (&qfields::mh_stance, oldStance);
	// b.mh_far, (b.mh_near - self.origin) * fwd, (b.mh_far - self.origin) * fwd, hits));
	t10 = qdot (E (b)->mh_near - self->origin, fwd);
	bi::dprint (bi::sprintf (qstr::flat_bash_hand_g_its_line,
	                         xHand,
	                         E (b)->mh_near,
	                         E (b)->mh_far,
	                         t10,
	                         qdot (E (b)->mh_far - self->origin, fwd),
	                         hits));
	// if(!hits)
	if (!QI (hits))
	{
		// VR_Melee_Event(sprintf("flat bash, hand %g, nothing in reach", xHand));
		qc::VR_Melee_Event (Str (QI (bi::sprintf (qstr::flat_bash_hand_g_nothing_in, xHand).bits ())));
		// return;
		return;
	}
	// VR_Bash_Land(xHand, both, TRUE, hits, (b.mh_near + b.mh_far) * 0.5, fwd, both ? 1 : VR_BASH_ONE_DAMAGE,
	v3 = (E (b)->mh_near + E (b)->mh_far) * 0.5f;
	if (both != 0.0f)
	{
		ternary_77515 = 1.0f;
	}
	else
	{
		ternary_77515 = G->VR_MELEE_POMMEL_SWORD_;
		// VR_Shove_HandsPush(both), speed, 0);
	}
	F (OFS_RETURN) = qc::VR_Shove_HandsPush (both);
	F (54559) = speed;
	F (54562) = 0.0f;
	QCALL (qc::VR_Bash_Land, xHand, both, G->TRUE_, hits, v3, fwd, ternary_77515, F (OFS_RETURN));
	// };
}

// vr_melee_bash.qc:1561
void VR_Melee_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Frame);
	const Ent self = game::self ();
	float t1 = F (77503); // (read before written on a path: the VM's slot)
	float h, fresh, t0;
	int b;
	// for(h = 0; h < 2; ++h)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h < 2.0f))
			break;
		// entity b = VR_Blow(h);
		b = qc::VR_Blow (self, h).ofs ();
		// b.mh_c_ent = world;
		Ent (b).set (&qfields::mh_c_ent, G->world);
		// b.mh_c_pos = '0 0 0';
		Ent (b).set (&qfields::mh_c_pos, glm::vec3 (0.0f, 0.0f, 0.0f));
		// float fresh = VR_Melee_Track(h, b);
		fresh = qc::VR_Melee_Track (self, h, Ent (b));
		// if(!fresh)
		if (!QI (fresh))
		{
			// b.mh_dt = 0; // (no new pose, or nothing to sweep from: no motion counted this frame)
			Ent (b).set (&qfields::mh_dt, 0.0f);
		}
		// b.mh_fresh = fresh;
		Ent (b).set (&qfields::mh_fresh, fresh);
		// if(fresh && cvar_hget(cvarh_developer) >= 3 && b.mh_thing != VR_MTHING_NONE)
		t0 = fresh != 0.0f;
		if (QI (t0))
		{
			t0 = qbi::cvar_hget (G->cvarh_developer) >= 3.0f;
		}
		t0 = fresh && t0;
		if (QI (t0))
		{
			t1 = E (b)->mh_thing != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		if (t0 && t1)
		{
			// dprint(sprintf("melee trace: %.3f hand %g thing %g wid %g bits %g", time, h, b.mh_thing, VRGetEntWeapon(self, h),
			t1 = h != G->cVR_OffHand;
			// self.vrbits0));
			bi::dprint (bi::sprintf (qstr::melee_trace_3f_hand_g_thing,
			                         G->time,
			                         h,
			                         E (b)->mh_thing,
			                         (self->weapon * t1) + (self->weapon2 * (h == G->cVR_OffHand)),
			                         self->vrbits0));
			// dprint(sprintf(" grip %v far %v vfar %v vgrip %v wrist %v\n", b.mh_rgrip, b.mh_rfar, b.mh_vfar, b.mh_vgrip, b.mh_rwrist));
			bi::dprint (bi::sprintf (qstr::grip_v_far_v_vfar_v,
			                         E (b)->mh_rgrip,
			                         E (b)->mh_rfar,
			                         E (b)->mh_vfar,
			                         E (b)->mh_vgrip,
			                         E (b)->mh_rwrist));
		}
		// }
		h = h + 1.0f;
	}
	// VR_Stamina_Frame();
	qc::VR_Stamina_Frame (self);
	// VR_HeavyMelee_Frame();
	qc::VR_HeavyMelee_Frame (self);
	// VR_Counter_Frame();
	qc::VR_Counter_Frame (self);
	// VR_Parry_GuardFrame(); // (when each guard came up: a parry's timing, combat.qc)
	qc::VR_Parry_GuardFrame ();
	// if(vr_dv_on)
	if (G->vr_dv_on != 0.0f)
	{
		// VR_DRP_ShowLines(self); // (Show Disarm Volumes: the monsters' blows' lines)
		qc::VR_DRP_ShowLines (G->self);
	}
	// VR_Melee_Hud();
	qc::VR_Melee_Hud (self);
	// };
}

// vr_melee_bash.qc:1598
float VR_Melee_Strike (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Strike);
	const Ent self = game::self ();
	float struck, t4, t5;
	int b;
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow (self, xHand).ofs ();
	// VR_Melee_Rearm(xHand, b);
	qc::VR_Melee_Rearm (self, xHand, Ent (b));
	// if(!VRGetMeleeHitSoundPlayed(xHand))
	t5 = self->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand);
	if (!QI ((self->melee_hit_sound_played * (xHand != G->cVR_OffHand)) + t5))
	{
		// VR_Melee_HitClear(b); // (a new motion, however it was re-armed)
		qc::VR_Melee_HitClear (Ent (b));
	}
	// if(!b.mh_fresh || b.mh_thing == VR_MTHING_NONE)
	if (!E (b)->mh_fresh || E (b)->mh_thing == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_Melee_WallLeft(b);
	qc::VR_Melee_WallLeft (Ent (b));
	// if(!VR_Throw_HandMayStrike(self, xHand))
	t4 = qc::VR_Throw_HandMayStrike (G->self, xHand);
	if (!QI (t4))
	{
		// return FALSE; // a two-handed throw's follow-through, not a blow (vr_throw_2h_nomelee)
		return 0.0f;
	}
	// if(!VR_Embed_HandMayStrike(self, xHand))
	t4 = qc::VR_Embed_HandMayStrike (G->self, xHand);
	if (!QI (t4))
	{
		// return FALSE; // a blade just pulled out of a body, not a blow (vr_embedhold.qc)
		return 0.0f;
	}
	// VR_Melee_Whoosh(xHand, b);
	qc::VR_Melee_Whoosh (self, xHand, Ent (b));
	// VR_Swish_Frame(xHand, b); // (swings short of a blow: vr_melee_swish)
	qc::VR_Swish_Frame (self, xHand, Ent (b));
	// if(b.mh_pushing)
	if (E (b)->mh_pushing != 0.0f)
	{
		// return FALSE; // a bash's push
		return 0.0f;
	}
	// AD_ShadowAxeChop(xHand, b); // AD support: the Shadow Axe chops the bodies lying on the floor (vr_ad_bridge.qc)
	qc::AD_ShadowAxeChop (xHand, Ent (b));
	// float struck = VR_Melee_Sweep(xHand, b);
	struck = qc::VR_Melee_Sweep (self, xHand, Ent (b));
	// VR_HoseCut_Melee(xHand, b); // AD support: a blade cuts a hose lying about, its sweep's lines (vr_ad_enemyguns.qc)
	qc::VR_HoseCut_Melee (self, xHand, Ent (b));
	// return VR_Melee_StrikeAfter(xHand, b, struck);
	return qc::VR_Melee_StrikeAfter (self, xHand, Ent (b), struck);
}

// vr_melee_bash.qc:1632
float VR_Melee_StrikeAfter (Ent self, float xHand, Ent b, float xStruck)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_StrikeAfter);
	float struck, t4, t5;
	int t0;
	// float struck = xStruck;
	struck = xStruck;
	// b.mh_c_gib = FALSE;
	b.set (&qfields::mh_c_gib, 0.0f);
	// if(struck && b.mh_c_ent.vr_gib)
	t0 = QI (struck != 0.0f);
	if (t0)
	{
		t0 = QI (E (E (b)->mh_c_ent)->vr_gib);
	}
	if (struck && QF (t0))
	{
		// b.mh_c_gib = TRUE; // (not a && in a field: fteqcc stores 0)
		b.set (&qfields::mh_c_gib, G->TRUE_);
	}
	// if(!VRGetMeleeHitSoundPlayed(xHand))
	t5 = self->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand);
	if (!QI ((self->melee_hit_sound_played * (xHand != G->cVR_OffHand)) + t5))
	{
		// b.mh_stam_paid = FALSE;
		b.set (&qfields::mh_stam_paid, 0.0f);
		// b.mh_exhaust = 0;
		b.set (&qfields::mh_exhaust, 0.0f);
		// if(time - b.bat_paid_time < VR_BAT_PAID_KEEP)
		if ((G->time - E (b)->bat_paid_time) < G->VR_RAGDOLL_LETGO_SPARE_)
		{
			// b.mh_stam_paid = TRUE; // (this swing paid as it batted a projectile: VR_Deflect_Pay)
			b.set (&qfields::mh_stam_paid, G->TRUE_);
			// b.mh_exhaust = b.bat_exhaust;
			t5 = QF (QCPP_ADDRESS (b, fld::mh_exhaust, 122525));
			QCPP_STOREP (QI (t5), QI (E (b)->bat_exhaust));
		}
		// if(struck && b.mh_c_ent.takedamage)
	}
	t4 = struck != 0.0f;
	if (QI (t4))
	{
		t4 = E (E (b)->mh_c_ent)->takedamage;
	}
	if (struck && t4)
	{
		// VR_Stamina_Strike(xHand, b);
		qc::VR_Stamina_Strike (self, xHand, b);
	}
	// b.mh_counter = 0;
	b.set (&qfields::mh_counter, 0.0f);
	// if(struck && b.mh_c_ent.takedamage && b.mh_c_ent.health > 0 && VR_Counter_Ready())
	t4 = struck != 0.0f;
	if (QI (t4))
	{
		t4 = E (E (b)->mh_c_ent)->takedamage;
	}
	if (((struck && t4) && E (E (b)->mh_c_ent)->health > 0.0f) && qc::VR_Counter_Ready (self))
	{
		// b.mh_counter = VR_Counter_Use(VR_Melee_KindName(b.mh_kind, b.mh_thing), b.mh_c_ent);
		I (OFS_RETURN) = qc::VR_Melee_KindName (E (b)->mh_kind, E (b)->mh_thing).id ();
		F (OFS_RETURN) = qc::VR_Counter_Use (self, Str (QI (F (OFS_RETURN))), E (b)->mh_c_ent);
		b.set (&qfields::mh_counter, F (OFS_RETURN));
	}
	// return struck;
	return struck;
}

// vr_melee_bash.qc:1668
float VR_Melee_StrikeMore (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_StrikeMore);
	float struck, t4, t5, t6;
	int b;
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow (self, xHand).ofs ();
	// if(!VRGetMeleeHitSoundPlayed(xHand) || !VR_Melee_Multi(b) || (!b.mh_fresh && !vr_msw_decide))
	t5 = self->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand);
	t4 = !((self->melee_hit_sound_played * (xHand != G->cVR_OffHand)) + t5);
	if (!QI (t4))
	{
		t5 = !qc::VR_Melee_Multi (Ent (b));
	}
	t4 = t4 || t5;
	if (!QI (t4))
	{
		t5 = (!E (b)->mh_fresh) && (!G->vr_msw_decide);
	}
	if (t4 || t5)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_Melee_MultiRoom(b) && (b.mh_hit_world || b.mh_hit_n == 0))
	t4 = !qc::VR_Melee_MultiRoom (Ent (b));
	if (QI (t4))
	{
		t5 = E (b)->mh_hit_world;
		t6 = t5 != 0.0f;
		if (!QI (t6))
		{
			t6 = E (b)->mh_hit_n == 0.0f;
		}
		t5 = t5 || t6;
	}
	if (t4 && t5)
	{
		// return FALSE; // (no thing more, and the world struck)
		return 0.0f;
	}
	// b.mh_c_ent = world;
	Ent (b).set (&qfields::mh_c_ent, G->world);
	// b.mh_c_pos = '0 0 0';
	Ent (b).set (&qfields::mh_c_pos, glm::vec3 (0.0f, 0.0f, 0.0f));
	// vr_msw_more = TRUE;
	G->vr_msw_more = G->TRUE_;
	// float struck = VR_Melee_Sweep(xHand, b);
	struck = qc::VR_Melee_Sweep (self, xHand, Ent (b));
	// vr_msw_more = FALSE;
	G->vr_msw_more = G->cVR_OffHand;
	// return VR_Melee_StrikeAfter(xHand, b, struck);
	return qc::VR_Melee_StrikeAfter (self, xHand, Ent (b), struck);
}

// vr_melee_bash.qc:1688
void VR_Melee_Landed (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Landed);
	float wall, multi;
	int b, what, ternary, ternary_77508, t0, t1;
	glm::vec3 v;
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow (self, xHand).ofs ();
	// self.vr_blow_time = time; // (bullet time's screen tap: vr_bullettime_tap_blow_quiet)
	self.set (&qfields::vr_blow_time, G->time);
	// self.show_hostile = time + 1; // a blow that landed wakes monsters up (as a gun's shot: W_AttackImpl)
	self.set (&qfields::show_hostile, G->time + 1.0f);
	// VR_Stealth_Noise(self.origin, 200 * b.mh_strength * (1 + max(0, VR_Weight_HeldMass(self, xHand)) / 3) *
	t0 = QI (200.0f * E (b)->mh_strength);
	t1 = QI (qbi::max_ (0.0f, qc::VR_Weight_HeldMass (self, xHand)) / 3.0f);
	t1 = QI (1.0f + QF (t1));
	t0 = QI (QF (t0) * QF (t1));
	// cvar_hget(cvarh_vr_stealth_noise_melee), self, STL_N_MELEE);
	t0 = QI (QF (t0) * qbi::cvar_hget (G->cvarh_vr_stealth_noise_melee));
	qc::VR_Stealth_Noise (self->origin, QF (t0), self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// float wall = !b.mh_c_ent.takedamage && !b.mh_c_gib;
	t0 = QI (!E (E (b)->mh_c_ent)->takedamage);
	if (t0)
	{
		t1 = QI (!E (b)->mh_c_gib);
	}
	wall = QF (t0) && QF (t1);
	// float multi = VR_Melee_Multi(b);
	multi = qc::VR_Melee_Multi (Ent (b));
	// if(wall)
	if (wall != 0.0f)
	{
		// b.mh_hit_world = TRUE;
		Ent (b).set (&qfields::mh_hit_world, G->TRUE_);
		// else
		// VR_Melee_HitAdd(b, b.mh_c_ent, b.mh_c_gib);
	}
	else
	{
		qc::VR_Melee_HitAdd (Ent (b), E (b)->mh_c_ent, E (b)->mh_c_gib);
		// if(!multi || !wall)
	}
	if ((!multi) || (!wall))
	{
		// b.mh_hit_ent = b.mh_c_ent;
		Ent (b).set (&qfields::mh_hit_ent, E (b)->mh_c_ent);
		// b.mh_struck = b.mh_c_ent;
		Ent (b).set (&qfields::mh_struck, E (b)->mh_c_ent);
	}
	// if(cvar_hget(cvarh_vr_debug_melee_blades))
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_debug_melee_blades) != 0.0f);
	if (t0)
	{
		// meleeshow(xHand, 6, b.mh_c_pos, '0 0 0', -1); // (Show Melee Blades: where it landed)
		bi::meleeshow (xHand, 6.0f, E (b)->mh_c_pos, glm::vec3 (0.0f, 0.0f, 0.0f), -1.0f);
	}
	// b.mh_hit_time = VR_PlayerTime();
	Ent (b).set (&qfields::mh_hit_time, qc::VR_PlayerTime ());
	// b.mh_hit_touch = VR_PlayerTime();
	Ent (b).set (&qfields::mh_hit_touch, qc::VR_PlayerTime ());
	// vector v = b.mh_vfar;
	v = E (b)->mh_vfar;
	// if(b.mh_kind == VR_MKIND_POMMEL)
	if (E (b)->mh_kind == G->VR_ATT_DAGGER_)
	{
		// v = b.mh_vgrip;
		v = E (b)->mh_vgrip;
	}
	// b.mh_hit_dir = normalize(v);
	Ent (b).set (&qfields::mh_hit_dir, qbi::normalize (v));
	// if(!multi || wall)
	if ((!multi) || wall)
	{
		// b.mh_wall_time = -1; // (a blow landed: the wall it went into gives no more, VR_Melee_WallHeld; only a new one)
		Ent (b).set (&qfields::mh_wall_time, -1.0f);
	}
	// if(wall)
	if (wall != 0.0f)
	{
		// b.mh_wall_blow = VR_PlayerTime();
		Ent (b).set (&qfields::mh_wall_blow, qc::VR_PlayerTime ());
		// b.mh_wall_bn = b.mh_c_normal; // (VR_Melee_WallFresh: that wall, until the weapon is off it)
		Ent (b).set (&qfields::mh_wall_bn, E (b)->mh_c_normal);
		// b.mh_wall_bd = b.mh_c_normal * b.mh_c_pos;
		Ent (b).set (&qfields::mh_wall_bd, qdot (E (b)->mh_c_normal, E (b)->mh_c_pos));
		// b.mh_wall_bspeed = b.mh_speed;
		Ent (b).set (&qfields::mh_wall_bspeed, E (b)->mh_speed);
		// b.mh_wall_on = TRUE;
		Ent (b).set (&qfields::mh_wall_on, G->TRUE_);
	}
	// string what =sprintf("%s, hand %g, %s (%s) with %s", VR_Melee_Category(b.mh_kind, b.mh_thing), xHand,
	// VR_Melee_KindName(b.mh_kind, b.mh_thing), b.mh_way, b.mh_part);
	t0 = QI (qc::VR_Melee_Category (E (b)->mh_kind, E (b)->mh_thing).bits ());
	I (OFS_RETURN) = qc::VR_Melee_KindName (E (b)->mh_kind, E (b)->mh_thing).id ();
	what = bi::sprintf (qstr::s_hand_g_s_s_with, t0, xHand, F (OFS_RETURN), E (b)->mh_way.bits (), E (b)->mh_part.bits ())
	           .id ();
	// b.mh_c_gib ? "a gib" : (b.mh_c_ent.takedamage ? b.mh_c_ent.classname : "a wall")));
	if (E (b)->mh_c_gib != 0.0f)
	{
		ternary = qstr::a_gib.id ();
	}
	else
	{
		if (E (E (b)->mh_c_ent)->takedamage != 0.0f)
		{
			ternary_77508 = E (E (b)->mh_c_ent)->classname.id ();
		}
		else
		{
			ternary_77508 = qstr::a_wall.id ();
		}
		ternary = ternary_77508;
	}
	qc::VR_Melee_Event (
	    Str (QI (bi::sprintf (qstr::s_1f_m_s_x_2f, what, E (b)->mh_speed, E (b)->mh_strength, ternary).bits ())));
	// };
}

// wallsound: the sound of a fist (`xGun`: a gun's butt or barrel) on what the blow's trace met, when that is the level or a
// loose prop that takes no damage: one blow on its material (physsound::wallBlow), the dust's bullet hit silent beside it
// as a kick's (vr_impacts.cpp soundedAt). Before: a body's slap or a blade's clink, and that bullet's hit. Whether it
// played: not for a body, nor when this swing has sounded, nor with Physics Sounds at 0 (the old sounds then).
bool VR_Melee_WallSound (float xHand, bool xGun)
{
	QCPP_VM ();
	const float played = xHand == G->cVR_OffHand ? E (G->self)->offhand_melee_hit_sound_played
	                                             : E (G->self)->melee_hit_sound_played;
	if (played != 0.0f || G->trace_fraction >= 1.0f)
	{
		return false;
	}
	const int met = G->trace_ent.ofs ();
	edict_t* const ent = PROG_TO_EDICT (met);
	const float volume = qbi::min_ (1.0f, qbi::max_ (0.0f, qvr::vr_melee_wall_volume.value));
	int sounds = 0;
	if (VR_FlatKick_OnBrush (met))
	{
		edict_t* const wall = met == G->world.ofs () ? nullptr : ent;
		qvr::physsound::wallBlow (G->self.ed (), G->trace_endpos, G->trace_plane_normal, wall, xGun, volume, sounds);
	}
	else if (E (met)->takedamage == 0.0f && qvr::box3d::isBox3DProp (NUM_FOR_EDICT (ent)))
	{
		qvr::physsound::wallKickOff (G->self.ed (), G->trace_endpos, ent, volume, sounds);
	}
	return sounds > 0;
}

// vr_melee_bash.qc:1752
void VR_Melee_WallMark (Ent self, float xHand, float xDmg, float xBlunt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_WallMark);
	float t9 = F (79346); // (read before written on a path: the VM's slot)
	float tracked, thing, ternary, kind, ternary_77507, blade, mark, ternary_77516, ternary_77517, t6, t7, t8;
	int b;
	glm::vec3 n, way, t, ax, v0, v1;
	// if(VRGetMeleeHitSoundPlayed(xHand) || trace_fraction >= 1 || trace_ent.takedamage)
	t6 = (self->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
	     (self->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand));
	if ((t6 || (G->trace_fraction >= 1.0f)) || E (G->trace_ent)->takedamage)
	{
		// return;
		return;
	}
	// QVR: shootlights2: the blow on a lamp of a light texture (a fist's, a blade's, a club's, a gun's butt: once a
	// swing, as its sound; the world's or a brush model's), into the surface struck
	qvr::shootlights::bullet (G->trace_endpos,
	                          -G->trace_plane_normal,
	                          xDmg * (float)qvr::vr_shootlights_melee.value,
	                          G->trace_ent.ed ());
	// float tracked = VRHandsTracked(self) && self.ishuman;
	t7 = !(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_));
	t8 = self->ishuman;
	tracked = t7 && t8;
	// entity b = VR_Blow(xHand);
	b = qc::VR_Blow (self, xHand).ofs ();
	// float thing = tracked ? b.mh_thing : VR_Melee_Thing(self, xHand);
	if (tracked != 0.0f)
	{
		ternary = E (b)->mh_thing;
	}
	else
	{
		ternary = qc::VR_Melee_Thing (self, xHand);
	}
	thing = ternary;
	// float kind = tracked ? b.mh_kind : VR_MKIND_SLASH;
	if (tracked != 0.0f)
	{
		ternary_77507 = E (b)->mh_kind;
	}
	else
	{
		ternary_77507 = G->cVR_OffHand;
	}
	kind = ternary_77507;
	// if(thing == VR_MTHING_NONE || (thing == VR_MTHING_FIST && VR_Carry_Held(self, xHand) == world))
	t7 = thing == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (!QI (t7))
	{
		t8 = thing == G->cVR_OffHand;
		if (QI (t8))
		{
			I (OFS_RETURN) = qc::VR_Carry_Held (self, xHand).ofs ();
			t9 = I (OFS_RETURN) == G->world.ofs ();
		}
		t8 = t8 && t9;
	}
	if (t7 || t8)
	{
		// return;
		return;
	}
	// float blade = !xBlunt && !(tracked && b.mh_c_blunt) && (kind == VR_MKIND_SLASH || kind == VR_MKIND_STAB) &&
	t7 = !xBlunt;
	if (QI (t7))
	{
		t8 = !(tracked && E (b)->mh_c_blunt);
	}
	t7 = t7 && t8;
	if (QI (t7))
	{
		t8 = (kind == G->cVR_OffHand) || (kind == G->TRUE_);
	}
	t7 = t7 && t8;
	if (QI (t7))
	{
		// (thing == VR_MTHING_SWORD || thing == VR_MTHING_AXE || thing == VR_MTHING_SAW);
		t8 = (thing == G->TRUE_) || (thing == G->VR_ATT_DAGGER_);
		t8 = t8 || (thing == G->QVR_HS_RIGHT_HIP_HOLSTER_);
	}
	blade = t7 && t8;
	// vector n = trace_plane_normal;
	n = G->trace_plane_normal;
	// vector way = normalize(v_forward);
	way = qbi::normalize (G->v_forward);
	// float mark = 0;
	mark = 0.0f;
	// if(blade)
	if (blade != 0.0f)
	{
		// mark = kind == VR_MKIND_STAB ? 2 : (thing == VR_MTHING_AXE ? 3 : 1);
		if (kind == G->TRUE_)
		{
			ternary_77516 = 2.0f;
		}
		else
		{
			if (thing == G->VR_ATT_DAGGER_)
			{
				ternary_77517 = 3.0f;
			}
			else
			{
				ternary_77517 = 1.0f;
			}
			ternary_77516 = ternary_77517;
		}
		mark = ternary_77516;
		// vector t = way - n * (way * n);
		t = way - (n * qdot (way, n));
		// if(vlen(t) < 0.35 && tracked)
		t7 = qbi::vlen (t) < 0.349999994f;
		if (t7 && tracked)
		{
			// vector ax = b.mh_far - b.mh_grip; // (straight in: the edge's line, along the blade)
			ax = E (b)->mh_far - E (b)->mh_grip;
			// t = ax - n * (ax * n);
			t = ax - (n * qdot (ax, n));
		}
		// way = normalize(t);
		way = qbi::normalize (t);
	}
	// particle2(trace_endpos + n * 2, way * 7, QVR_DECAL_MELEEMARK, min(999, max(1, rint(xDmg * 4))) + 1000 * mark);
	v0 = G->trace_endpos + (n * 2.0f);
	v1 = way * 7.0f;
	F (OFS_RETURN) = qbi::rint (xDmg * 4.0f);
	F (OFS_RETURN) = qbi::max_ (1.0f, F (OFS_RETURN));
	F (OFS_RETURN) = qbi::min_ (999.0f, F (OFS_RETURN));
	bi::particle2 (v0, v1, G->QVR_DECAL_MELEEMARK_, F (OFS_RETURN) + (1000.0f * mark));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Swish_Ease ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Swish_Ease (F (OFS_PARM0));
}
void VR_Swish_Share ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Swish_Share (F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Swish_Mean ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Swish_Mean (F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Swish_Sample ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Swish_Sample (F (OFS_PARM0), Ent (I (OFS_PARM1)), F (OFS_PARM2)).id ();
}
void VR_Swish_Play ()
{
	float* const qg = qcvm->globals;
	qc::VR_Swish_Play (game::self (), Str (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Swish_Blow ()
{
	float* const qg = qcvm->globals;
	qc::VR_Swish_Blow (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Swish_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Swish_Frame (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Melee_Whoosh ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_Whoosh (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Stamina_Max ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stamina_Max ();
}
void VR_Stamina_Climbing ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stamina_Climbing ();
}
void VR_Stamina_On ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stamina_On ();
}
void VR_Stamina_LowAt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stamina_LowAt ();
}
void VR_Stamina_Left ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stamina_Left (Ent (I (OFS_PARM0)));
}
void VR_Stamina_Parry ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stamina_Parry (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Stamina_Mult ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stamina_Mult (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_Stamina_Effort ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Stamina_Effort (game::self (), F (OFS_PARM0), Str (I (OFS_PARM1)));
}
void VR_ADMelee_VeryHeavy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ADMelee_VeryHeavy (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_HeavyMelee_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_HeavyMelee_Frame (game::self ());
	QCPP_DONEG ();
}
void VR_Stamina_Strike ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stamina_Strike (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Stamina_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Stamina_Frame (game::self ());
	QCPP_DONEG ();
}
void VR_Counter_Open ()
{
	float* const qg = qcvm->globals;
	qc::VR_Counter_Open (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Counter_Ready ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Counter_Ready (game::self ());
}
void VR_Counter_Use ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Counter_Use (game::self (), Str (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Counter_Left ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Counter_Left (Ent (I (OFS_PARM0)));
}
void VR_Counter_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Counter_Frame (game::self ());
	QCPP_DONEG ();
}
void VR_Melee_Hud ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_Hud (game::self ());
	QCPP_DONEG ();
}
void VR_Parry_TestBlow ()
{
	float* const qg = qcvm->globals;
	qc::VR_Parry_TestBlow ();
	QCPP_DONEG ();
}
void VR_Bash_Stance ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Bash_Stance (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
}
void VR_Bash_PushVel ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Bash_PushVel (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_Bash_Extends ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Bash_Extends (F (OFS_PARM0), Ent (I (OFS_PARM1)), QV (OFS_PARM2), QV (OFS_PARM3));
}
void VR_Bash_TorchPushing ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Bash_TorchPushing (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)), QV (OFS_PARM2), F (OFS_PARM3));
}
void VR_Bash_Pushing ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Bash_Pushing (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)), QV (OFS_PARM2), F (OFS_PARM3));
}
void VR_Bash_Find ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Bash_Find (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
}
void VR_Bash_FindNow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Bash_FindNow (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
}
void VR_Shove_HandsPush ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Shove_HandsPush (F (OFS_PARM0));
}
void VR_Knockdown_Surprised ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Knockdown_Surprised (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
}
void VR_Bash_Hit ()
{
	float* const qg = qcvm->globals;
	qc::VR_Bash_Hit (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
	QCPP_DONEG ();
}
void VR_Bash_Pay ()
{
	float* const qg = qcvm->globals;
	qc::VR_Bash_Pay (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Bash_Direction ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Bash_Direction (game::self (), F (OFS_PARM0), F (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
	QSETV (OFS_RETURN, r);
}
void VR_Bash_Deflect ()
{
	float* const qg = qcvm->globals;
	qc::VR_Bash_Deflect (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Bash_DeflectStart ()
{
	float* const qg = qcvm->globals;
	qc::VR_Bash_DeflectStart (game::self (), F (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Bash ()
{
	float* const qg = qcvm->globals;
	qc::VR_Bash ();
	QCPP_DONEG ();
}
void VR_FlatShove ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatShove (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FlatBash ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatBash (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Melee_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_Frame ();
	QCPP_DONEG ();
}
void VR_Melee_Strike ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_Strike (F (OFS_PARM0));
}
void VR_Melee_StrikeAfter ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_StrikeAfter (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Melee_StrikeMore ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_StrikeMore (game::self (), F (OFS_PARM0));
}
void VR_Melee_Landed ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_Landed (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Melee_WallMark ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_WallMark (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
} // namespace qct

namespace qvr::walljump
{
// impacts (his words 2026-12-04: "I can wall jump off of enemies, but I would like that to actually cause a reaction in
// the enemy ... slightly pushed back or slightly staggered ... the same effect as a one-handed shove"): the player's wall
// jump off a live monster is a one-handed shove on it (VR_Bash_Hit: its push, its pain, its knockdown's roll: a stagger,
// rarely a fall), its push and damage times `strength`; the player's own run carries none (he leaves it).
// wallreact (his words 2026-12-04: "You should always have a reaction on the enemy, like a slight stagger or walking back
// or just the animation where you get staggered ... some wall jumps of enemies absolutely do nothing"): the shove's pain
// is the monster's own, and many shrug off 5-7 damage (`random()*200 > damage`: a fiend 97% of the time, a death knight
// 80%, a shambler 98%, a scrag 90%; a zombie under 9 always). With `react`, a shove that began neither its pain animation
// (its frame unchanged: T_Damage's FoundTarget only sets its think) nor a knockdown calls its pain again, harder each
// try, until its animation begins (each of its gates passed by the last); none (no pain function, or none plays), a
// steady ragdoll stagger (balance 1: no fall) where it can stagger; else a short shove back.
int gameShove (int playerOfs, int monsterOfs, const glm::vec3& at, const glm::vec3& dir, float strength, bool react)
{
	QCPP_VM ();
	if (playerOfs <= 0 || monsterOfs <= 0 || strength <= 0.0f || E (monsterOfs)->health <= 0.0f)
	{
		return 0;
	}
	static constexpr float flinchDamage[] = {20.0f, 60.0f, 200.0f, 450.0f}; // (a zombie's 9..25: no fall; the rest pass)
	static constexpr float flinchHold = 0.5f; // s: its attack held off after it
	const Ent m (monsterOfs);
	const Ent selfWas = G->self;
	const float frameWas = E (m)->frame;
	const bool downWas = E (m)->vr_knockdown != 0.0f;
	G->self = Ent (playerOfs);
	qc::VR_Bash_Hit (m, at, dir, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 0.0f, strength, strength);
	int r = 0;
	r |= E (m)->frame != frameWas ? qvr::walljump::reactPain : 0;
	r |= !downWas && E (m)->vr_knockdown != 0.0f ? qvr::walljump::reactKnock : 0;
	if (react && r == 0 && !downWas && E (m)->health > 0.0f && !E (m)->vr_knockdown)
	{
		if (E (m)->th_pain.bits () && !(float)((int)E (m)->flags & (int)G->FL_CLIENT_))
		{
			for (const float dmg : flinchDamage)
			{
				const float before = E (m)->frame;
				G->self = m;
				m.set (&qfields::pain_finished, 0.0f);
				QCALLD (E (m)->th_pain, playerOfs, dmg);
				G->self = Ent (playerOfs);
				if (m.ed ()->free || E (m)->frame != before)
				{
					r |= qvr::walljump::reactFlinch;
					break;
				}
			}
			if (!m.ed ()->free)
			{
				m.set (&qfields::attack_finished, qbi::max_ (E (m)->attack_finished, G->time + flinchHold));
			}
		}
		if (r == 0 && !m.ed ()->free && bi::ragdollcanstagger (m) != 0.0f &&
		    qc::VR_Knockdown_Stagger (m, dir, strength, 1.0f) != 0.0f)
		{
			r |= qvr::walljump::reactStagger;
		}
		if (r == 0 && !m.ed ()->free)
		{
			qc::VR_Push (m, dir, 260.0f * strength, 70.0f * strength); // (half the shove's 520: its weight's share)
			m.set (&qfields::attack_finished, qbi::max_ (E (m)->attack_finished, G->time + flinchHold));
			r |= qvr::walljump::reactPush;
		}
	}
	G->self = selfWas;
	return r;
}

void gameTestState (int monsterOfs, int playerOfs, int state)
{
	QCPP_VM ();
	if (monsterOfs <= 0 || playerOfs <= 0 || (state != 1 && state != 2))
	{
		return;
	}
	const Ent m (monsterOfs);
	const Ent selfWas = G->self;
	G->self = m;
	if (state == 1 && E (m)->th_walk.bits ())
	{
		QCALLD (E (m)->th_walk);
	}
	else if (state == 2)
	{
		m.set (&qfields::enemy, Ent (playerOfs));
		m.set (&qfields::goalentity, Ent (playerOfs));
		if (E (m)->th_melee.bits ())
		{
			QCALLD (E (m)->th_melee);
		}
		else if (E (m)->th_missile.bits ())
		{
			QCALLD (E (m)->th_missile);
		}
	}
	G->self = selfWas;
}
} // namespace qvr::walljump
