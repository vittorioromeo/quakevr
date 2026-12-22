// ad_client_ghook.cpp -- the game code of QuakeC's ad/ad_client_ghook.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_client_ghook.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity = 16;
constexpr int mdl = 496;
constexpr int ad_gh_dmg_x = 3606;
constexpr int ad_gh_dmg_y = 3607;
constexpr int ad_gh_dmg_z = 3608;
constexpr int ad_pain_finished = 3035;
constexpr int punchangle_x = 25;
constexpr int ad_gh_searchstr = 3582;
constexpr int targetname = 91;
constexpr int oldorigin = 13;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_GrappleHook_Distance = 10374;
constexpr int ad_GrappleHook_MisFire = 10375;
constexpr int ad_GrappleHook_Beam = 10376;
constexpr int ad_GrappleHook_Reset = 10377;
constexpr int ad_GrappleHook_ResetNoParm = 10378;
constexpr int ad_GrappleHook_DebugCreate = 10379;
constexpr int ad_GrappleHook_DebugUpdate = 10380;
constexpr int ad_GrappleHook_Display = 10381;
constexpr int ad_GrappleHook_Setup = 10382;
constexpr int ad_GrappleHook_Thinking = 10383;
constexpr int ad_GrappleHook_Touch = 10384;
constexpr int ad_W_FireGrapple = 10385;
constexpr int ad_GrappleHook_Client = 10386;
constexpr int ad_func_ghook_impact = 10387;
constexpr int ad_func_ghook_count = 10388;
constexpr int ad_func_ghook_bbox = 10389;
constexpr int ad_func_ghook_trigger = 10390;
constexpr int ad_func_ghook_touch = 10391;
constexpr int ad_func_ghook_think = 10392;
constexpr int ad_func_ghook_setup = 10393;
constexpr int ad_func_ghook_on = 10394;
constexpr int ad_func_ghook_off = 10395;
constexpr int ad_func_grapplehook = 10396;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm boost {67791}; // "BOOST"
constexpr game::StrImm d_boost_chain {67820}; // "D Boost chain   "
constexpr game::StrImm d_early_pull {67795}; // "D Early Pull    "
constexpr game::StrImm d_hook_speed {67799}; // "D Hook Speed    "
constexpr game::StrImm d_jump_chain {67818}; // "D Jump chain    "
constexpr game::StrImm d_linear_chain {67816}; // "D Linear chain  "
constexpr game::StrImm d_max_distance {67797}; // "D Max Distance  "
constexpr game::StrImm d_min_beam {67805}; // "D Min Beam      "
constexpr game::StrImm d_min_distance {67803}; // "D Min Distance  "
constexpr game::StrImm d_monster_dmg {67809}; // "D Monster Dmg   "
constexpr game::StrImm d_move_monster {67822}; // "D Move monster  "
constexpr game::StrImm d_move_style {67788}; // "D Move Style    "
constexpr game::StrImm d_player_dmg {67807}; // "D Player Dmg    "
constexpr game::StrImm d_pull_speed {67801}; // "D Pull Speed    "
constexpr game::StrImm d_world_dmg {67811}; // "D World Dmg     "
constexpr game::StrImm debug_markers {67815}; // "- Debug Markers "
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm func_hooks {67813}; // "- Func Hooks    "
constexpr game::StrImm ghookproj {67824}; // "ghookproj"
constexpr game::StrImm line {67790}; // " LINE"
constexpr game::StrImm line_nl {67793}; // "  LINE\n"
constexpr game::StrImm nl {67149}; // "-----------------------------------\n"
constexpr game::StrImm nl_2 {67787}; // ".................................\n"
constexpr game::StrImm nl_3 {53510}; // "\n"
constexpr game::StrImm nl_4 {67814}; // "     -\n"
constexpr game::StrImm nl_nl {67786}; // "\n.................................\n"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm trick {67792}; // "TRICK"
constexpr game::StrImm w_boost_chain {67821}; // "W Boost chain   "
constexpr game::StrImm w_early_pull {67796}; // "W Early Pull    "
constexpr game::StrImm w_func_gh_only_yes_nl {67794}; // "W Func GH Only    YES    --\n"
constexpr game::StrImm w_hook_speed {67800}; // "W Hook Speed    "
constexpr game::StrImm w_jump_chain {67819}; // "W Jump chain    "
constexpr game::StrImm w_linear_chain {67817}; // "W Linear chain  "
constexpr game::StrImm w_max_distance {67798}; // "W Max Distance  "
constexpr game::StrImm w_min_beam {67806}; // "W Min Beam      "
constexpr game::StrImm w_min_distance {67804}; // "W Min Distance  "
constexpr game::StrImm w_monster_dmg {67810}; // "W Monster Dmg   "
constexpr game::StrImm w_move_monster {67823}; // "W Move monster  "
constexpr game::StrImm w_move_style {67789}; // "W Move Style    "
constexpr game::StrImm w_player_dmg {67808}; // "W Player Dmg    "
constexpr game::StrImm w_pull_speed {67802}; // "W Pull Speed    "
constexpr game::StrImm w_world_dmg {67812}; // "W World Dmg     "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_client_ghook.qc:96
void ad_GrappleHook_Distance (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_Distance);
	// if (!self.ad_hookent) return;
	if (!self->ad_hookent)
	{
		return;
	}
	// self.ad_gh_hookdist = vlen(self.ad_hookent.origin - self.origin);
	self.set (&qfields::ad_gh_hookdist, qbi::vlen (E (self->ad_hookent)->origin - self->origin));
	// };
}

// ad/ad_client_ghook.qc:103
void ad_GrappleHook_MisFire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_MisFire);
	// if (self.ad_gh_misfire < time) {
	if (self->ad_gh_misfire < G->time)
	{
		// sound (self, ad_CHAN_WEAPON, ad_SOUND_MISFIRE, 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, Str (G->ad_SOUND_MISFIRE), 1.0f, G->TRUE_);
		// self.ad_gh_misfire = time + ad_GHC_TIMEMISFIRE;
		self.set (&qfields::ad_gh_misfire, G->time + G->VR_BLADE_FROM_CLUB_);
	}
	// };
}

// ad/ad_client_ghook.qc:115
void ad_GrappleHook_Beam (Ent ad_beamhook, Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_Beam);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_BEAM);
	qc::WriteByte (to::everyoneLossy (), G->IID_HORN_OF_CONJURING_);
	// WriteEntity (ad_MSG_BROADCAST, ad_beamhook); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity (to::everyoneLossy (), ad_beamhook);
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, ad_beamhook.origin_x);
	qc::WriteCoord (to::everyoneLossy (), E (ad_beamhook)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_beamhook.origin_y);
	qc::WriteCoord (to::everyoneLossy (), E (ad_beamhook)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_beamhook.origin_z);
	qc::WriteCoord (to::everyoneLossy (), E (ad_beamhook)->origin.z);
	// WriteCoord (ad_MSG_BROADCAST, ad_targ.origin_x + ad_beamhook.ad_meleeoffset_x);
	qc::WriteCoord (to::everyoneLossy (), E (ad_targ)->origin.x + E (ad_beamhook)->ad_meleeoffset.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_targ.origin_y + ad_beamhook.ad_meleeoffset_y);
	qc::WriteCoord (to::everyoneLossy (), E (ad_targ)->origin.y + E (ad_beamhook)->ad_meleeoffset.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_targ.origin_z + ad_beamhook.ad_meleeoffset_z);
	qc::WriteCoord (to::everyoneLossy (), E (ad_targ)->origin.z + E (ad_beamhook)->ad_meleeoffset.z);
	// };
}

// ad/ad_client_ghook.qc:133
void ad_GrappleHook_Reset (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_Reset);
	// if (ad_targ.ad_classtype != ad_CT_GHOOKPROJ) return;
	if (E (ad_targ)->ad_classtype != G->ad_MONAI_CHARGEDGARDQ2)
	{
		return;
	}
	// ad_targ.owner.ad_gh_onhook = ad_FALSE;
	E (ad_targ)->owner.set (&qfields::ad_gh_onhook, 0.0f);
	// ad_targ.owner.ad_gh_hookout = ad_FALSE;
	E (ad_targ)->owner.set (&qfields::ad_gh_hookout, 0.0f);
	// ad_targ.owner.ad_gh_pullchain = ad_FALSE;
	E (ad_targ)->owner.set (&qfields::ad_gh_pullchain, 0.0f);
	// if (ad_targ.owner.ad_gh_blockhook < time)
	if (E (E (ad_targ)->owner)->ad_gh_blockhook < G->time)
	{
		// ad_targ.owner.ad_gh_blockhook = time + ad_GHC_TIMERESET;
		E (ad_targ)->owner.set (&qfields::ad_gh_blockhook, G->time + G->VR_CARRY_GRIP_WINDOW_);
	}
	// ad_targ.owner.ad_gh_debugafter = ad_GHC_DEBUGAFTER;
	E (ad_targ)->owner.set (&qfields::ad_gh_debugafter, G->FL_CLIENT_);
	// setmodel(ad_targ, "");
	bi::setmodel (ad_targ, qstr::empty);
	// setsize(ad_targ, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (ad_targ, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin(ad_targ, ad_targ.owner.origin);
	bi::setorigin (ad_targ, E (E (ad_targ)->owner)->origin);
	// ad_targ.movetype = ad_MOVETYPE_NONE;
	ad_targ.set (&qfields::movetype, 0.0f);
	// ad_targ.solid = ad_SOLID_NOT;
	ad_targ.set (&qfields::solid, 0.0f);
	// ad_targ.frame = ad_GH_PROJOPEN; ad_targ.skin = 0;
	ad_targ.set (&qfields::frame, 0.0f);
	ad_targ.set (&qfields::skin, 0.0f);
	// ad_targ.velocity = ad_targ.avelocity = 0;
	ad_targ.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	ad_targ.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// ad_targ.flags = 0; ad_targ.effects = 0;
	ad_targ.set (&qfields::flags, 0.0f);
	ad_targ.set (&qfields::effects, 0.0f);
	// ad_targ.ad_attack_finished = 0;
	ad_targ.set (&qfields::ad_attack_finished, 0.0f);
	// };
}

// ad/ad_client_ghook.qc:159
void ad_GrappleHook_ResetNoParm (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_ResetNoParm);
	// void() ad_GrappleHook_ResetNoParm = { ad_GrappleHook_Reset(self); };
	qc::ad_GrappleHook_Reset (self);
}

// ad/ad_client_ghook.qc:167
void ad_GrappleHook_DebugCreate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_DebugCreate);
	float ad_debugloop, t0;
	int ad_hook_prev, ad_hook_first, ad_hookdiam;
	glm::vec3 v0;
	// if (ad_query_configflag(ad_SVR_DEVHELPER)) return;
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_developer == 0) return;
	if (G->ad_developer == 0.0f)
	{
		return;
	}
	// if (self.ad_gh_debugmove < 1) return;
	if (self->ad_gh_debugmove < 1.0f)
	{
		return;
	}
	// if (self.ad_hookchain) return;
	if (self->ad_hookchain)
	{
		return;
	}
	// ad_debugloop = 0;
	ad_debugloop = 0.0f;
	// ad_hookdiam = ad_hook_first = ad_hook_prev = world;
	ad_hook_prev = G->world.ofs ();
	ad_hook_first = G->world.ofs ();
	ad_hookdiam = G->world.ofs ();
	// while (ad_debugloop < self.ad_gh_debugmove) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_debugloop < self->ad_gh_debugmove))
			break;
		// ad_hookdiam = spawn();
		ad_hookdiam = bi::spawn ().ofs ();
		// ad_hookdiam.ad_classtype = ad_CT_DEVMARKER;
		Ent (ad_hookdiam).set (&qfields::ad_classtype, G->VR_WALLTORCH_KNOCK_SPEED_);
		// ad_hookdiam.movetype = ad_MOVETYPE_NONE;
		Ent (ad_hookdiam).set (&qfields::movetype, 0.0f);
		// ad_hookdiam.solid = ad_SOLID_NOT;
		Ent (ad_hookdiam).set (&qfields::solid, 0.0f);
		// setmodel(ad_hookdiam, ad_MODEL_BROKEN);
		bi::setmodel (Ent (ad_hookdiam), Str (G->ad_MODEL_BROKEN));
		// setorigin(ad_hookdiam, self.origin + ad_vecrand(8,8,ad_TRUE));
		v0 = self->origin;
		v0 = v0 + qc::ad_vecrand (8.0f, 8.0f, G->TRUE_);
		bi::setorigin (Ent (ad_hookdiam), v0);
		// setsize (ad_hookdiam, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		bi::setsize (Ent (ad_hookdiam), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_hookdiam.skin = ad_SPNMARK_RED; // Just setup
		Ent (ad_hookdiam).set (&qfields::skin, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// ad_hookdiam.frame = 0;
		Ent (ad_hookdiam).set (&qfields::frame, 0.0f);
		// ad_hookdiam.count = ad_debugloop;  // Sanity check for debug
		Ent (ad_hookdiam).set (&qfields::count, ad_debugloop);
		// if (ad_engine == ad_ENG_DPEXT) ad_hookdiam.effects = ad_hookdiam.effects + ad_EF_NOSHADOW;
		if (G->ad_engine == G->VR_ATT_DAGGER_)
		{
			Ent (ad_hookdiam).set (&qfields::effects, E (ad_hookdiam)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		}
		// if (ad_hook_first == world) ad_hook_first = ad_hookdiam;
		if (ad_hook_first == G->world.ofs ())
		{
			ad_hook_first = ad_hookdiam;
		}
		// if (ad_hook_prev == world) ad_hook_prev = ad_hookdiam;
		if (ad_hook_prev == G->world.ofs ())
		{
			ad_hook_prev = ad_hookdiam;
		}
		// ad_hook_prev.ad_hookchain = ad_hookdiam;
		Ent (ad_hook_prev).set (&qfields::ad_hookchain, Ent (ad_hookdiam));
		// ad_hook_prev = ad_hookdiam;
		ad_hook_prev = ad_hookdiam;
		// ad_debugloop = ad_debugloop + 1;
		ad_debugloop = ad_debugloop + 1.0f;
	}
	// }
	// ad_hookdiam.ad_hookchain = ad_hook_first;
	Ent (ad_hookdiam).set (&qfields::ad_hookchain, Ent (ad_hook_first));
	// self.ad_hookchain = ad_hook_first;
	self.set (&qfields::ad_hookchain, Ent (ad_hook_first));
	// };
}

// ad/ad_client_ghook.qc:215
void ad_GrappleHook_DebugUpdate (Ent self, float ad_markskin)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_DebugUpdate);
	float t0;
	// if (ad_query_configflag(ad_SVR_DEVHELPER)) return;
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_developer == 0) return;
	if (G->ad_developer == 0.0f)
	{
		return;
	}
	// if (!self.ad_hookchain) return;
	if (!self->ad_hookchain)
	{
		return;
	}
	// if (ad_markskin < ad_SPNMARK_YELLOW) ad_markskin = ad_SPNMARK_YELLOW;
	if (ad_markskin < G->cVR_OffHand)
	{
		ad_markskin = G->cVR_OffHand;
	}
	// if (ad_markskin > ad_SPNMARK_WHITE) ad_markskin = ad_SPNMARK_WHITE;
	if (ad_markskin > G->AID_LAVA_NAILS_)
	{
		ad_markskin = G->AID_LAVA_NAILS_;
	}
	// self.ad_hookchain.skin = ad_markskin;
	self->ad_hookchain.set (&qfields::skin, ad_markskin);
	// setorigin(self.ad_hookchain, self.origin);
	bi::setorigin (self->ad_hookchain, self->origin);
	// self.ad_hookchain = self.ad_hookchain.ad_hookchain;
	self.set (&qfields::ad_hookchain, E (self->ad_hookchain)->ad_hookchain);
	// };
}

// ad/ad_client_ghook.qc:235
void ad_GrappleHook_Display (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_Display);
	float ad_trigtotal;
	int t1;
	// if (!self.ad_hookent) return;
	if (!self->ad_hookent)
	{
		return;
	}
	// dprint("\n\b  [-- Grapple Hook Statistics --]\b\n");
	// dprint(    "-----------------------------------\n");
	// dprint(  "\bT Description   Value   Def  Time\b\n");
	game::dprint (qstr::nl_nl, qstr::nl, qstr::nl_2);
	// if (self.ad_gh_hookstyle == ad_GHC_HOOKSTYLE) dprint("D Move Style    ");
	if (self->ad_gh_hookstyle == G->cVR_OffHand)
	{
		bi::dprint (qstr::d_move_style);
		// else dprint("W Move Style    ");
	}
	else
	{
		bi::dprint (qstr::w_move_style);
		// if (self.ad_gh_hookstyle == ad_GNC_HOOKLINE) dprint(" LINE");
	}
	if (self->ad_gh_hookstyle == G->cVR_OffHand)
	{
		bi::dprint (qstr::line);
		// else if (self.ad_gh_hookstyle == ad_GNC_HOOKBOOST) dprint("BOOST");
	}
	else if (self->ad_gh_hookstyle == G->TRUE_)
	{
		bi::dprint (qstr::boost);
		// else if (self.ad_gh_hookstyle == ad_GNC_HOOKTRICK) dprint("TRICK");
	}
	else if (self->ad_gh_hookstyle == G->VR_ATT_DAGGER_)
	{
		bi::dprint (qstr::trick);
	}
	// if (ad_GHC_HOOKSTYLE == ad_GNC_HOOKLINE) dprint("  LINE\n");
	bi::dprint (qstr::line_nl);
	// if (self.ad_gh_funchookonly == ad_TRUE) dprint("W Func GH Only    YES    --\n");
	if (self->ad_gh_funchookonly == G->TRUE_)
	{
		bi::dprint (qstr::w_func_gh_only_yes_nl);
	}
	// if (self.ad_gh_hookearly == ad_GHC_HOOKEARLY) dprint("D Early Pull    ");
	if (self->ad_gh_hookearly == G->cVR_OffHand)
	{
		bi::dprint (qstr::d_early_pull);
		// else dprint("W Early Pull    ");
	}
	else
	{
		bi::dprint (qstr::w_early_pull);
		// ad_lftos(self, self.ad_gh_hookearly, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	}
	qc::ad_lftos (self, self->ad_gh_hookearly, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::space);
	// ad_lftos(self, ad_GHC_HOOKEARLY, 5, 0, ad_BUFFER_DPRINT); dprint("\n");
	qc::ad_lftos (self, G->cVR_OffHand, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::nl_3);
	// if (self.ad_hookent.ad_gh_maxdist == ad_GHC_MAXDIST) dprint("D Max Distance  ");
	if (E (self->ad_hookent)->ad_gh_maxdist == G->VR_ESHOVE_DECEL_)
	{
		bi::dprint (qstr::d_max_distance);
		// else dprint("W Max Distance  ");
	}
	else
	{
		bi::dprint (qstr::w_max_distance);
		// ad_lftos(self, self.ad_hookent.ad_gh_maxdist, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	}
	qc::ad_lftos (self, E (self->ad_hookent)->ad_gh_maxdist, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::space);
	// ad_lftos(self, ad_GHC_MAXDIST, 5, 0, ad_BUFFER_DPRINT); dprint("\n");
	qc::ad_lftos (self, G->VR_ESHOVE_DECEL_, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::nl_3);
	// if (self.ad_hookent.ad_gh_hookspeed == ad_GHC_HOOKSPEED) dprint("D Hook Speed    ");
	if (E (self->ad_hookent)->ad_gh_hookspeed == G->VR_LEAN_RANGE_)
	{
		bi::dprint (qstr::d_hook_speed);
		// else dprint("W Hook Speed    ");
	}
	else
	{
		bi::dprint (qstr::w_hook_speed);
		// ad_lftos(self, self.ad_hookent.ad_gh_hookspeed, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	}
	qc::ad_lftos (self, E (self->ad_hookent)->ad_gh_hookspeed, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::space);
	// ad_lftos(self, ad_GHC_HOOKSPEED, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	qc::ad_lftos (self, G->VR_LEAN_RANGE_, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::space);
	// self.ad_hookent.ad_gh_timetravel = self.ad_hookent.ad_gh_maxdist / self.ad_hookent.ad_gh_hookspeed;
	t1 = QI (E (self->ad_hookent)->ad_gh_maxdist / E (self->ad_hookent)->ad_gh_hookspeed);
	self->ad_hookent.set (&qfields::ad_gh_timetravel, QF (t1));
	// ad_lftos(self, self.ad_hookent.ad_gh_timetravel, 2, 2, ad_BUFFER_DPRINT); dprint("\n");
	qc::ad_lftos (self, E (self->ad_hookent)->ad_gh_timetravel, 2.0f, 2.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::nl_3);
	// if (self.ad_hookent.ad_gh_pullspeed == ad_GHC_PULLSPEED) dprint("D Pull Speed    ");
	if (E (self->ad_hookent)->ad_gh_pullspeed == G->VR_TRAILER_CLEAN_RADIUS_)
	{
		bi::dprint (qstr::d_pull_speed);
		// else dprint("W Pull Speed    ");
	}
	else
	{
		bi::dprint (qstr::w_pull_speed);
		// ad_lftos(self, self.ad_hookent.ad_gh_pullspeed, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	}
	qc::ad_lftos (self, E (self->ad_hookent)->ad_gh_pullspeed, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::space);
	// ad_lftos(self, ad_GHC_PULLSPEED, 5, 0, ad_BUFFER_DPRINT); dprint("\n");
	qc::ad_lftos (self, G->VR_TRAILER_CLEAN_RADIUS_, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::nl_3);
	// if (self.ad_hookent.ad_gh_mindist == ad_GHC_MINDIST) dprint("D Min Distance  ");
	if (E (self->ad_hookent)->ad_gh_mindist == G->VR_SHOVE_MINSPEED_)
	{
		bi::dprint (qstr::d_min_distance);
		// else dprint("W Min Distance  ");
	}
	else
	{
		bi::dprint (qstr::w_min_distance);
		// ad_lftos(self, self.ad_hookent.ad_gh_mindist, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	}
	qc::ad_lftos (self, E (self->ad_hookent)->ad_gh_mindist, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::space);
	// ad_lftos(self, ad_GHC_MINDIST, 5, 0, ad_BUFFER_DPRINT); dprint("\n");
	qc::ad_lftos (self, G->VR_SHOVE_MINSPEED_, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::nl_3);
	// if (self.ad_hookent.ad_gh_minbeam == ad_GHC_MINBEAM) dprint("D Min Beam      ");
	if (E (self->ad_hookent)->ad_gh_minbeam == G->MG3_BASE_HEALTH_)
	{
		bi::dprint (qstr::d_min_beam);
		// else dprint("W Min Beam      ");
	}
	else
	{
		bi::dprint (qstr::w_min_beam);
		// ad_lftos(self, self.ad_hookent.ad_gh_minbeam, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	}
	qc::ad_lftos (self, E (self->ad_hookent)->ad_gh_minbeam, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::space);
	// ad_lftos(self, ad_GHC_MINBEAM, 5, 0, ad_BUFFER_DPRINT); dprint("\n");
	qc::ad_lftos (self, G->MG3_BASE_HEALTH_, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::nl_3);
	// if (self.ad_hookent.ad_gh_dmg_x == ad_GHC_DMGPLAYER) dprint("D Player Dmg    ");
	if (E (self->ad_hookent)->ad_gh_dmg.x == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		bi::dprint (qstr::d_player_dmg);
		// else dprint("W Player Dmg    ");
	}
	else
	{
		bi::dprint (qstr::w_player_dmg);
		// ad_lftos(self, self.ad_hookent.ad_gh_dmg_x, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	}
	qc::ad_lftos (self, E (self->ad_hookent)->ad_gh_dmg.x, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::space);
	// ad_lftos(self, ad_GHC_DMGPLAYER, 5, 0, ad_BUFFER_DPRINT); dprint("\n");
	qc::ad_lftos (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::nl_3);
	// if (self.ad_hookent.ad_gh_dmg_y == ad_GHC_DMGMONSTER) dprint("D Monster Dmg   ");
	if (E (self->ad_hookent)->ad_gh_dmg.y == G->FL_CLIENT_)
	{
		bi::dprint (qstr::d_monster_dmg);
		// else dprint("W Monster Dmg   ");
	}
	else
	{
		bi::dprint (qstr::w_monster_dmg);
		// ad_lftos(self, self.ad_hookent.ad_gh_dmg_y, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	}
	qc::ad_lftos (self, E (self->ad_hookent)->ad_gh_dmg.y, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::space);
	// ad_lftos(self, ad_GHC_DMGMONSTER, 5, 0, ad_BUFFER_DPRINT); dprint("\n");
	qc::ad_lftos (self, G->FL_CLIENT_, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::nl_3);
	// if (self.ad_hookent.ad_gh_dmg_z == ad_GHC_DMGWORLD) dprint("D World Dmg     ");
	if (E (self->ad_hookent)->ad_gh_dmg.z == G->FL_CLIENT_)
	{
		bi::dprint (qstr::d_world_dmg);
		// else dprint("W World Dmg     ");
	}
	else
	{
		bi::dprint (qstr::w_world_dmg);
		// ad_lftos(self, self.ad_hookent.ad_gh_dmg_z, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	}
	qc::ad_lftos (self, E (self->ad_hookent)->ad_gh_dmg.z, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::space);
	// ad_lftos(self, ad_GHC_DMGWORLD, 5, 0, ad_BUFFER_DPRINT); dprint("\n");
	qc::ad_lftos (self, G->FL_CLIENT_, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// dprint("- Func Hooks    "); ad_trigtotal = ad_func_ghook_count();
	game::dprint (qstr::nl_3, qstr::func_hooks);
	ad_trigtotal = qc::ad_func_ghook_count ();
	// ad_lftos(self, ad_trigtotal, 5, 0, ad_BUFFER_DPRINT); dprint("     -\n");
	qc::ad_lftos (self, ad_trigtotal, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// dprint("- Debug Markers ");
	game::dprint (qstr::nl_4, qstr::debug_markers);
	// ad_lftos(self, self.ad_gh_debugmove, 5, 0, ad_BUFFER_DPRINT); dprint("     -\n");
	qc::ad_lftos (self, self->ad_gh_debugmove, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (qstr::nl_4);
	// if (self.ad_hookent.ad_gh_linechain == ad_GHC_LINECHAIN) dprint("D Linear chain  ");
	if (qveq (E (self->ad_hookent)->ad_gh_linechain, G->ad_GHC_LINECHAIN))
	{
		bi::dprint (qstr::d_linear_chain);
		// else dprint("W Linear chain  ");
	}
	else
	{
		bi::dprint (qstr::w_linear_chain);
		// dprint(vtos(self.ad_hookent.ad_gh_linechain));dprint("\n");
	}
	game::dprint (E (self->ad_hookent)->ad_gh_linechain, qstr::nl_3);
	// if (self.ad_hookent.ad_gh_jumpchain == ad_GHC_JUMPCHAIN) dprint("D Jump chain    ");
	if (qveq (E (self->ad_hookent)->ad_gh_jumpchain, G->ad_GHC_JUMPCHAIN))
	{
		bi::dprint (qstr::d_jump_chain);
		// else dprint("W Jump chain    ");
	}
	else
	{
		bi::dprint (qstr::w_jump_chain);
		// dprint(vtos(self.ad_hookent.ad_gh_jumpchain)); dprint("\n");
	}
	game::dprint (E (self->ad_hookent)->ad_gh_jumpchain, qstr::nl_3);
	// if (self.ad_hookent.ad_gh_boostchain == ad_GHC_BOOSTCHAIN) dprint("D Boost chain   ");
	if (qveq (E (self->ad_hookent)->ad_gh_boostchain, G->ad_GHC_BOOSTCHAIN))
	{
		bi::dprint (qstr::d_boost_chain);
		// else dprint("W Boost chain   ");
	}
	else
	{
		bi::dprint (qstr::w_boost_chain);
		// dprint(vtos(self.ad_hookent.ad_gh_boostchain)); dprint("\n");
	}
	game::dprint (E (self->ad_hookent)->ad_gh_boostchain, qstr::nl_3);
	// if (self.ad_hookent.ad_gh_movemonster == ad_GNC_MOVEMONS) dprint("D Move monster  ");
	if (qveq (E (self->ad_hookent)->ad_gh_movemonster, G->ad_GNC_MOVEMONS))
	{
		bi::dprint (qstr::d_move_monster);
		// else dprint("W Move monster  ");
	}
	else
	{
		bi::dprint (qstr::w_move_monster);
		// dprint(vtos(self.ad_hookent.ad_gh_movemonster)); dprint("\n");
	}
	// dprint("-----------------------------------\n");
	game::dprint (E (self->ad_hookent)->ad_gh_movemonster, qstr::nl_3, qstr::nl);
	// };
}

// ad/ad_client_ghook.qc:348
void ad_GrappleHook_Setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_Setup);
	int t0, t1;
	glm::vec3 v0;
	// self.ad_hookent = spawn();
	self.set (&qfields::ad_hookent, bi::spawn ());
	// self.ad_hookent.owner = self;
	self->ad_hookent.set (&qfields::owner, self);
	// self.ad_hookent.classname = "ghookproj";
	self->ad_hookent.set (&qfields::classname, qstr::ghookproj);
	// self.ad_hookent.ad_classtype = ad_CT_GHOOKPROJ;
	self->ad_hookent.set (&qfields::ad_classtype, G->ad_MONAI_CHARGEDGARDQ2);
	// self.ad_hookent.mdl = ad_MODEL_PROJ_GHOOK;
	self->ad_hookent.set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_GHOOK));
	// self.ad_hookent.ad_meleeoffset = '0 0 8';
	self->ad_hookent.set (&qfields::ad_meleeoffset, glm::vec3 (0.0f, 0.0f, 8.0f));
	// if (world.ad_gh_hookstyle == ad_GNC_HOOKBOOST) self.ad_gh_hookstyle = ad_GNC_HOOKBOOST;
	if (E (G->world)->ad_gh_hookstyle == G->TRUE_)
	{
		self.set (&qfields::ad_gh_hookstyle, G->TRUE_);
		// else if (world.ad_gh_hookstyle == ad_GNC_HOOKTRICK) self.ad_gh_hookstyle = ad_GNC_HOOKTRICK;
	}
	else if (E (G->world)->ad_gh_hookstyle == G->VR_ATT_DAGGER_)
	{
		self.set (&qfields::ad_gh_hookstyle, G->VR_ATT_DAGGER_);
		// else self.ad_gh_hookstyle = ad_GHC_HOOKSTYLE;
	}
	else
	{
		self.set (&qfields::ad_gh_hookstyle, 0.0f);
		// if (world.ad_gh_hookearly > 0) self.ad_gh_hookearly = world.ad_gh_hookearly;
	}
	if (E (G->world)->ad_gh_hookearly > 0.0f)
	{
		self.set (&qfields::ad_gh_hookearly, E (G->world)->ad_gh_hookearly);
		// else self.ad_gh_hookearly = ad_GHC_HOOKEARLY;
	}
	else
	{
		self.set (&qfields::ad_gh_hookearly, 0.0f);
		// if (self.ad_gh_hookearly < 0) self.ad_gh_hookearly = 0;
	}
	if (self->ad_gh_hookearly < 0.0f)
	{
		self.set (&qfields::ad_gh_hookearly, 0.0f);
		// else if (self.ad_gh_hookearly > ad_GHC_MAXSPEED) self.ad_gh_hookearly = ad_GHC_MAXSPEED;
	}
	else if (self->ad_gh_hookearly > G->VR_LEAN_RANGE_)
	{
		self.set (&qfields::ad_gh_hookearly, G->VR_LEAN_RANGE_);
	}
	// if (world.ad_gh_funchookonly > 0) self.ad_gh_funchookonly = ad_TRUE;
	if (E (G->world)->ad_gh_funchookonly > 0.0f)
	{
		self.set (&qfields::ad_gh_funchookonly, G->TRUE_);
		// else self.ad_gh_funchookonly = ad_FALSE;
	}
	else
	{
		self.set (&qfields::ad_gh_funchookonly, 0.0f);
		// if (world.ad_gh_maxdist > 0) self.ad_hookent.ad_gh_maxdist = world.ad_gh_maxdist;
	}
	if (E (G->world)->ad_gh_maxdist > 0.0f)
	{
		self->ad_hookent.set (&qfields::ad_gh_maxdist, E (G->world)->ad_gh_maxdist);
		// else self.ad_hookent.ad_gh_maxdist = ad_GHC_MAXDIST;
	}
	else
	{
		self->ad_hookent.set (&qfields::ad_gh_maxdist, G->VR_ESHOVE_DECEL_);
		// if (world.ad_gh_hookspeed > 0) self.ad_hookent.ad_gh_hookspeed = world.ad_gh_hookspeed;
	}
	if (E (G->world)->ad_gh_hookspeed > 0.0f)
	{
		self->ad_hookent.set (&qfields::ad_gh_hookspeed, E (G->world)->ad_gh_hookspeed);
		// else self.ad_hookent.ad_gh_hookspeed = ad_GHC_HOOKSPEED;
	}
	else
	{
		self->ad_hookent.set (&qfields::ad_gh_hookspeed, G->VR_LEAN_RANGE_);
		// if (self.ad_hookent.ad_gh_hookspeed < 0) self.ad_hookent.ad_gh_hookspeed = 0;
	}
	if (E (self->ad_hookent)->ad_gh_hookspeed < 0.0f)
	{
		self->ad_hookent.set (&qfields::ad_gh_hookspeed, 0.0f);
		// else if (self.ad_hookent.ad_gh_hookspeed > ad_GHC_MAXSPEED) self.ad_hookent.ad_gh_hookspeed = ad_GHC_MAXSPEED;
	}
	else if (E (self->ad_hookent)->ad_gh_hookspeed > G->VR_LEAN_RANGE_)
	{
		self->ad_hookent.set (&qfields::ad_gh_hookspeed, G->VR_LEAN_RANGE_);
	}
	// self.ad_hookent.ad_gh_timetravel = self.ad_hookent.ad_gh_maxdist / self.ad_hookent.ad_gh_hookspeed;
	t1 = QI (E (self->ad_hookent)->ad_gh_maxdist / E (self->ad_hookent)->ad_gh_hookspeed);
	self->ad_hookent.set (&qfields::ad_gh_timetravel, QF (t1));
	// if (world.ad_gh_pullspeed > 0) self.ad_hookent.ad_gh_pullspeed = world.ad_gh_pullspeed;
	if (E (G->world)->ad_gh_pullspeed > 0.0f)
	{
		self->ad_hookent.set (&qfields::ad_gh_pullspeed, E (G->world)->ad_gh_pullspeed);
		// else self.ad_hookent.ad_gh_pullspeed = ad_GHC_PULLSPEED;
	}
	else
	{
		self->ad_hookent.set (&qfields::ad_gh_pullspeed, G->VR_TRAILER_CLEAN_RADIUS_);
		// if (self.ad_hookent.ad_gh_pullspeed < 0) self.ad_hookent.ad_gh_pullspeed = 0;
	}
	if (E (self->ad_hookent)->ad_gh_pullspeed < 0.0f)
	{
		self->ad_hookent.set (&qfields::ad_gh_pullspeed, 0.0f);
		// else if (self.ad_hookent.ad_gh_pullspeed > ad_GHC_MAXSPEED) self.ad_hookent.ad_gh_pullspeed = ad_GHC_MAXSPEED;
	}
	else if (E (self->ad_hookent)->ad_gh_pullspeed > G->VR_LEAN_RANGE_)
	{
		self->ad_hookent.set (&qfields::ad_gh_pullspeed, G->VR_LEAN_RANGE_);
	}
	// if (world.ad_gh_mindist > 0) self.ad_hookent.ad_gh_mindist = world.ad_gh_mindist;
	if (E (G->world)->ad_gh_mindist > 0.0f)
	{
		self->ad_hookent.set (&qfields::ad_gh_mindist, E (G->world)->ad_gh_mindist);
		// else self.ad_hookent.ad_gh_mindist = ad_GHC_MINDIST;
	}
	else
	{
		self->ad_hookent.set (&qfields::ad_gh_mindist, G->VR_SHOVE_MINSPEED_);
		// if (self.ad_hookent.ad_gh_mindist > self.ad_hookent.ad_gh_pullspeed)
	}
	if (E (self->ad_hookent)->ad_gh_mindist > E (self->ad_hookent)->ad_gh_pullspeed)
	{
		// self.ad_hookent.ad_gh_mindist = self.ad_hookent.ad_gh_pullspeed;
		self->ad_hookent.set (&qfields::ad_gh_mindist, E (self->ad_hookent)->ad_gh_pullspeed);
	}
	// if (world.ad_gh_minbeam > 0) self.ad_hookent.ad_gh_minbeam = world.ad_gh_minbeam;
	if (E (G->world)->ad_gh_minbeam > 0.0f)
	{
		self->ad_hookent.set (&qfields::ad_gh_minbeam, E (G->world)->ad_gh_minbeam);
		// else self.ad_hookent.ad_gh_minbeam = ad_GHC_MINBEAM;
	}
	else
	{
		self->ad_hookent.set (&qfields::ad_gh_minbeam, G->MG3_BASE_HEALTH_);
		// if (self.ad_hookent.ad_gh_minbeam < 20) self.ad_hookent.ad_gh_minbeam = 20;
	}
	if (E (self->ad_hookent)->ad_gh_minbeam < 20.0f)
	{
		self->ad_hookent.set (&qfields::ad_gh_minbeam, 20.0f);
	}
	// if (world.ad_gh_dmg_x > 0) self.ad_hookent.ad_gh_dmg_x = world.ad_gh_dmg_x;
	if (E (G->world)->ad_gh_dmg.x > 0.0f)
	{
		QSETF (self->ad_hookent, fld::ad_gh_dmg_x, 486731, E (G->world)->ad_gh_dmg.x);
		// else self.ad_hookent.ad_gh_dmg_x = ad_GHC_DMGPLAYER;
	}
	else
	{
		QSETF (self->ad_hookent, fld::ad_gh_dmg_x, 486735, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// if (self.ad_hookent.ad_gh_dmg_x < 0) self.ad_hookent.ad_gh_dmg_x = 0;
	}
	if (E (self->ad_hookent)->ad_gh_dmg.x < 0.0f)
	{
		QSETF (self->ad_hookent, fld::ad_gh_dmg_x, 486742, 0.0f);
	}
	// if (world.ad_gh_dmg_y > 0) self.ad_hookent.ad_gh_dmg_y = world.ad_gh_dmg_y;
	if (E (G->world)->ad_gh_dmg.y > 0.0f)
	{
		QSETF (self->ad_hookent, fld::ad_gh_dmg_y, 486749, E (G->world)->ad_gh_dmg.y);
		// else self.ad_hookent.ad_gh_dmg_y = ad_GHC_DMGMONSTER;
	}
	else
	{
		QSETF (self->ad_hookent, fld::ad_gh_dmg_y, 486753, G->FL_CLIENT_);
		// if (self.ad_hookent.ad_gh_dmg_y < 0) self.ad_hookent.ad_gh_dmg_y = 0;
	}
	if (E (self->ad_hookent)->ad_gh_dmg.y < 0.0f)
	{
		QSETF (self->ad_hookent, fld::ad_gh_dmg_y, 486760, 0.0f);
	}
	// if (world.ad_gh_dmg_z > 0) self.ad_hookent.ad_gh_dmg_z = world.ad_gh_dmg_z;
	if (E (G->world)->ad_gh_dmg.z > 0.0f)
	{
		QSETF (self->ad_hookent, fld::ad_gh_dmg_z, 486767, E (G->world)->ad_gh_dmg.z);
		// else self.ad_hookent.ad_gh_dmg_z = ad_GHC_DMGWORLD;
	}
	else
	{
		QSETF (self->ad_hookent, fld::ad_gh_dmg_z, 486771, G->FL_CLIENT_);
		// if (self.ad_hookent.ad_gh_dmg_z < 0) self.ad_hookent.ad_gh_dmg_z = 0;
	}
	if (E (self->ad_hookent)->ad_gh_dmg.z < 0.0f)
	{
		QSETF (self->ad_hookent, fld::ad_gh_dmg_z, 486778, 0.0f);
	}
	// if (world.ad_gh_debugmove > 0) self.ad_gh_debugmove = world.ad_gh_debugmove;
	if (E (G->world)->ad_gh_debugmove > 0.0f)
	{
		self.set (&qfields::ad_gh_debugmove, E (G->world)->ad_gh_debugmove);
		// else if (world.ad_gh_debugmove < 0) self.ad_gh_debugmove = ad_GHC_DEBUGMARKS;
	}
	else if (E (G->world)->ad_gh_debugmove < 0.0f)
	{
		self.set (&qfields::ad_gh_debugmove, G->IID_ANTIGRAV_);
		// else self.ad_gh_debugmove = 0;  // Default = OFF
	}
	else
	{
		self.set (&qfields::ad_gh_debugmove, 0.0f);
		// if (self.ad_gh_debugmove > ad_GHC_DEBUGMARKS) self.ad_gh_debugmove = ad_GHC_DEBUGMARKS;
	}
	if (self->ad_gh_debugmove > G->IID_ANTIGRAV_)
	{
		self.set (&qfields::ad_gh_debugmove, G->IID_ANTIGRAV_);
	}
	// if (!ad_CheckZeroVector(world.ad_hookent.ad_gh_linechain))
	t0 = QI (qc::ad_CheckZeroVector (E (E (G->world)->ad_hookent)->ad_gh_linechain));
	if (!t0)
	{
		// self.ad_hookent.ad_gh_linechain = world.ad_hookent.ad_gh_linechain;
		v0 = E (E (G->world)->ad_hookent)->ad_gh_linechain;
		self->ad_hookent.set (&qfields::ad_gh_linechain, v0);
		// else self.ad_hookent.ad_gh_linechain = ad_GHC_LINECHAIN;
	}
	else
	{
		self->ad_hookent.set (&qfields::ad_gh_linechain, G->ad_GHC_LINECHAIN);
		// if (!ad_CheckZeroVector(world.ad_hookent.ad_gh_jumpchain))
	}
	t0 = QI (qc::ad_CheckZeroVector (E (E (G->world)->ad_hookent)->ad_gh_jumpchain));
	if (!t0)
	{
		// self.ad_hookent.ad_gh_jumpchain = world.ad_hookent.ad_gh_jumpchain;
		v0 = E (E (G->world)->ad_hookent)->ad_gh_jumpchain;
		self->ad_hookent.set (&qfields::ad_gh_jumpchain, v0);
		// else self.ad_hookent.ad_gh_jumpchain = ad_GHC_JUMPCHAIN;
	}
	else
	{
		self->ad_hookent.set (&qfields::ad_gh_jumpchain, G->ad_GHC_JUMPCHAIN);
		// if (!ad_CheckZeroVector(world.ad_hookent.ad_gh_boostchain))
	}
	t0 = QI (qc::ad_CheckZeroVector (E (E (G->world)->ad_hookent)->ad_gh_boostchain));
	if (!t0)
	{
		// self.ad_hookent.ad_gh_boostchain = world.ad_hookent.ad_gh_boostchain;
		v0 = E (E (G->world)->ad_hookent)->ad_gh_boostchain;
		self->ad_hookent.set (&qfields::ad_gh_boostchain, v0);
		// else self.ad_hookent.ad_gh_boostchain = ad_GHC_BOOSTCHAIN;
	}
	else
	{
		self->ad_hookent.set (&qfields::ad_gh_boostchain, G->ad_GHC_BOOSTCHAIN);
		// if (!ad_CheckZeroVector(world.ad_hookent.ad_gh_movemonster))
	}
	t0 = QI (qc::ad_CheckZeroVector (E (E (G->world)->ad_hookent)->ad_gh_movemonster));
	if (!t0)
	{
		// self.ad_hookent.ad_gh_movemonster = world.ad_hookent.ad_gh_movemonster;
		v0 = E (E (G->world)->ad_hookent)->ad_gh_movemonster;
		self->ad_hookent.set (&qfields::ad_gh_movemonster, v0);
		// };
		return;
	}
	// else self.ad_hookent.ad_gh_movemonster = ad_GNC_MOVEMONS;
	self->ad_hookent.set (&qfields::ad_gh_movemonster, G->ad_GNC_MOVEMONS);
	// };
}

// ad/ad_client_ghook.qc:452
void ad_GrappleHook_Thinking (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_Thinking);
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 v0;
	// if (self.enemy != world && self.enemy.ad_estate & ad_ESTATE_BLOCK) {
	t0 = QI (self->enemy != G->world);
	if (t0)
	{
		t1 = QI ((float)((int)E (self->enemy)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_));
	}
	if (QF (t0) && QF (t1))
	{
		// ad_GrappleHook_Reset(self); return; }
		qc::ad_GrappleHook_Reset (self);
		return;
	}
	// if (self.enemy.solid == ad_SOLID_SLIDEBOX) {
	if (E (self->enemy)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// setorigin(self, self.enemy.origin + self.enemy.mins +
		v0 = E (self->enemy)->origin;
		v0 = v0 + E (self->enemy)->mins;
		// self.enemy.size * 0.5);
		bi::setorigin (self, v0 + (E (self->enemy)->size * 0.5f));
		// else self.velocity = self.enemy.velocity;
	}
	else
	{
		v0 = E (self->enemy)->velocity;
		self.set (&qfields::velocity, v0);
		// self.think = ad_GrappleHook_Thinking;
	}
	self.set (&qfields::think, G->ad_GrappleHook_Thinking);
	// self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// ad/ad_client_ghook.qc:475
void ad_GrappleHook_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_Touch);
	float t0;
	int t1;
	glm::vec3 ad_pushmonster, v0;
	// if (ad_check_skycontent(self.origin)) { ad_GrappleHook_Reset(self); return; }
	t0 = qc::ad_check_skycontent (game::self (), E (G->self)->origin) != 0.0f;
	if (QI (t0))
	{
		qc::ad_GrappleHook_Reset (G->self);
		return;
	}
	// if (other == self.owner) return;   // Touching self, do nothing
	if (G->other == E (G->self)->owner)
	{
		return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return; // trigger field, do nothing
	if (E (G->other)->solid == G->TRUE_)
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	// self.ad_attack_finished = time + ad_LARGE_TIMER;
	game::self ().set (&qfields::ad_attack_finished, G->time + G->ad_LARGE_TIMER);
	// self.touch = ad_SUB_Null;
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.solid = ad_SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.velocity = self.avelocity = '0 0 0';
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if (other.ad_classtype == ad_CT_PLAYER) {
	if (E (G->other)->ad_classtype == G->AID_PLASMA_)
	{
		// self.owner.ad_gh_blockhook = time + ad_GHC_TIMEOUT;
		Ent (E (G->self)->owner).set (&qfields::ad_gh_blockhook, G->time + G->VR_SLAP_RADIAL_);
		// if (coop == ad_FALSE) {
		if (G->coop == G->cVR_OffHand)
		{
			// sound (self.owner, ad_CHAN_WEAPON, ad_SOUND_AXE_FLESH, 1, ad_ATTN_NORM);
			qc::sound (Ent (QI (E (G->self)->owner.bits ())), G->TRUE_, Str (G->ad_SOUND_AXE_FLESH), 1.0f, G->TRUE_);
			// ad_T_Damage (other, self, self.owner, self.ad_gh_dmg_x, ad_DAMARMOR);
			qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->ad_gh_dmg.x, G->TRUE_);
			// ad_spawn_touchblood (self, other, self.ad_gh_dmg_x);
			qc::ad_spawn_touchblood (G->self, G->other, E (G->self)->ad_gh_dmg.x);
		}
		// ad_GrappleHook_Reset(self); return;
		qc::ad_GrappleHook_Reset (G->self);
		return;
	}
	// else if (other.flags & ad_FL_MONSTER) {
	if ((float)((int)E (G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.owner.ad_gh_blockhook = time + ad_GHC_TIMEOUT;
		t1 = QI (G->time + G->VR_SLAP_RADIAL_);
		Ent (E (G->self)->owner).set (&qfields::ad_gh_blockhook, QF (t1));
		// if (other.ad_bossflag == ad_TRUE || other.health < 1 || !other.takedamage) {
		t0 = E (G->other)->ad_bossflag == G->TRUE_;
		if (!QI (t0))
		{
			t1 = QI (E (G->other)->health < 1.0f);
		}
		t0 = t0 || QF (t1);
		if (!QI (t0))
		{
			t1 = QI (!E (G->other)->takedamage);
		}
		if (t0 || QF (t1))
		{
			// ad_GrappleHook_Reset(self); return;
			qc::ad_GrappleHook_Reset (G->self);
			return;
		}
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
		qc::WriteByte (to::everyoneLossy (), G->VR_ATT_DAGGER_);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
		// if (other.ad_classgroup == ad_CG_STONE) {
		if (E (G->other)->ad_classgroup == G->ad_CG_STONE)
		{
			// sound (self, ad_CHAN_WEAPON, ad_SOUND_AXE_STONE, 1, ad_ATTN_NORM);
			qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_AXE_STONE), 1.0f, G->TRUE_);
			// ad_GrappleHook_Reset(self); return;
			qc::ad_GrappleHook_Reset (G->self);
			return;
		}
		// sound (self, ad_CHAN_WEAPON, ad_SOUND_AXE_FLESH, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_AXE_FLESH), 1.0f, G->TRUE_);
		// ad_T_Damage (other, self, self.owner, self.ad_gh_dmg_y, ad_DAMARMOR);
		qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->ad_gh_dmg.y, G->TRUE_);
		// ad_spawn_touchblood (self, other, self.ad_gh_dmg_x*2);
		qc::ad_spawn_touchblood (G->self, G->other, E (G->self)->ad_gh_dmg.x * 2.0f);
		// if (other.ad_attack_state == ad_AS_TURRET || other.ad_movespeed < 0
		t0 = E (G->other)->ad_attack_state == G->QVR_HS_RIGHT_HIP_HOLSTER_;
		if (!QI (t0))
		{
			t1 = QI (E (G->other)->ad_movespeed < 0.0f);
		}
		t0 = t0 || QF (t1);
		// || other.ad_tetherlock == ad_TRUE) {
		if (!QI (t0))
		{
			t1 = QI (E (G->other)->ad_tetherlock == G->TRUE_);
		}
		if (t0 || QF (t1))
		{
			// ad_GrappleHook_Reset(self); return;
			qc::ad_GrappleHook_Reset (G->self);
			return;
		}
		// if (other.ad_classmove == ad_MON_MOVEWALK) {
		if (E (G->other)->ad_classmove == G->TRUE_)
		{
			// makevectors(self.angles);
			bi::makevectors (E (G->self)->angles);
			// ad_pushmonster = self.ad_gh_movemonster * (1 + (random()*0.2));
			v0 = E (G->self)->ad_gh_movemonster;
			t0 = qbi::random () * 0.200000003f;
			ad_pushmonster = v0 * (1.0f + t0);
			// other.velocity = ad_attack_vector(ad_pushmonster);
			QSETV (OFS_RETURN, qc::ad_attack_vector (ad_pushmonster));
			QSETV3 (G->other, fld::velocity, 487048, QV (OFS_RETURN));
			// other.flags = other.flags - (other.flags & ad_FL_ONGROUND);
			t0 = E (G->other)->flags - (float)((int)E (G->other)->flags & (int)G->FL_ONGROUND_);
			G->other.set (&qfields::flags, t0);
		}
		// ad_GrappleHook_Reset(self); return;
		qc::ad_GrappleHook_Reset (G->self);
		return;
	}
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_AXE_STONE, 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, Str (G->ad_SOUND_AXE_STONE), 1.0f, G->TRUE_);
	// if (other.takedamage) {
	if (E (G->other)->takedamage != 0.0f)
	{
		// ad_T_Damage (other, self, self.owner, self.ad_gh_dmg_z, ad_DAMARMOR);
		qc::ad_T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), E (G->self)->ad_gh_dmg.z, G->TRUE_);
	}
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
	qc::WriteByte (to::everyoneLossy (), G->VR_ATT_DAGGER_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord (to::everyoneLossy (), E (G->self)->origin.z);
	// self.owner.ad_gh_onhook = ad_TRUE;
	Ent (E (G->self)->owner).set (&qfields::ad_gh_onhook, G->TRUE_);
	// self.owner.flags = self.owner.flags - (self.owner.flags & ad_FL_ONGROUND);
	t1 = QI (E (E (G->self)->owner)->flags - (float)((int)E (E (G->self)->owner)->flags & (int)G->FL_ONGROUND_));
	Ent (E (G->self)->owner).set (&qfields::flags, QF (t1));
	// self.dest1 = self.owner.origin;
	v0 = E (E (G->self)->owner)->origin;
	game::self ().set (&qfields::dest1, v0);
	// self.dest2 = self.origin;
	game::self ().set (&qfields::dest2, E (G->self)->origin);
	// self.enemy = other;
	game::self ().set (&qfields::enemy, G->other);
	// self.frame = ad_GH_PROJCLOSED;
	game::self ().set (&qfields::frame, G->VR_ATT_DAGGER_);
	// self.think = ad_GrappleHook_Thinking;
	game::self ().set (&qfields::think, G->ad_GrappleHook_Thinking);
	// self.nextthink = time + 0.05;
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// ad/ad_client_ghook.qc:604
void ad_W_FireGrapple (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_W_FireGrapple);
	float ad_dist, t1, t2;
	glm::vec3 ad_org, ad_dest, ad_dir, ad_dirangles, v0;
	// if (!(self.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)self->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (self.ad_gh_hookout == ad_TRUE) return;
	if (self->ad_gh_hookout == G->TRUE_)
	{
		return;
	}
	// if (self.ad_gh_blockhook > time) return;
	if (self->ad_gh_blockhook > G->time)
	{
		return;
	}
	// if (!self.ad_hookent) {
	if (!self->ad_hookent)
	{
		// ad_GrappleHook_Setup();
		qc::ad_GrappleHook_Setup (self);
		// ad_GrappleHook_Display();
		qc::ad_GrappleHook_Display (self);
		// ad_GrappleHook_DebugCreate();
		qc::ad_GrappleHook_DebugCreate (self);
	}
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// ad_org = self.origin + ad_attack_vector(self.ad_hookent.ad_meleeoffset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (E (self->ad_hookent)->ad_meleeoffset);
	// ad_dest = ad_org + (v_forward * (self.ad_hookent.ad_gh_maxdist+128));
	ad_dest = ad_org + (G->v_forward * (E (self->ad_hookent)->ad_gh_maxdist + 128.0f));
	// ad_func_ghook_bbox(ad_TRUE);
	qc::ad_func_ghook_bbox (G->TRUE_);
	// traceline(ad_org, ad_dest, ad_FALSE, self);
	bi::traceline (ad_org, ad_dest, G->cVR_OffHand, self);
	// ad_func_ghook_bbox(ad_FALSE);
	qc::ad_func_ghook_bbox (G->cVR_OffHand);
	// ad_dist = vlen(trace_endpos - ad_org);
	ad_dist = qbi::vlen (G->trace_endpos - ad_org);
	// if (ad_check_skycontent(trace_endpos) || ad_dist > self.ad_hookent.ad_gh_maxdist) {
	t1 = qc::ad_check_skycontent (self, G->trace_endpos);
	t2 = t1 != 0.0f;
	if (!QI (t2))
	{
		t2 = ad_dist > E (self->ad_hookent)->ad_gh_maxdist;
	}
	if (t1 || t2)
	{
		// ad_GrappleHook_MisFire();
		qc::ad_GrappleHook_MisFire (self);
		// return;
		return;
	}
	// if (trace_ent.ad_classtype == ad_CT_FUNCHOOK) {
	if (E (G->trace_ent)->ad_classtype == G->ad_CT_FUNCHOOK)
	{
		// if (trace_ent.spawnflags & ad_FUNC_GHOOKBLOCK) {
		if ((float)((int)E (G->trace_ent)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// ad_func_ghook_impact(trace_endpos, -v_forward, 1);
			qc::ad_func_ghook_impact (G->trace_endpos, glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_forward, 1.0f);
			// ad_func_ghook_trigger(trace_ent, self, ad_GH_FUNCBLOCK);
			qc::ad_func_ghook_trigger (G->trace_ent, self, G->TRUE_);
			// ad_GrappleHook_MisFire();
			qc::ad_GrappleHook_MisFire (self);
			// return;
			return;
		}
		// ad_func_ghook_trigger(trace_ent, self, ad_GH_FUNCUSED);
		qc::ad_func_ghook_trigger (G->trace_ent, self, G->VR_ATT_DAGGER_);
		// self.ad_gh_funchook = ad_TRUE;
		self.set (&qfields::ad_gh_funchook, G->TRUE_);
		// ad_dest = trace_ent.oldorigin;
		ad_dest = E (G->trace_ent)->oldorigin;
		// ad_dirangles = vectoangles(ad_dest - self.origin);
		ad_dirangles = bi::vectoangles (ad_dest - self->origin);
		// ad_dirangles_x = -ad_dirangles_x;
		ad_dirangles.x = 0.0f - ad_dirangles.x;
		// makevectors(ad_dirangles);
		bi::makevectors (ad_dirangles);
		// ad_dir = v_forward * self.ad_hookent.ad_gh_hookspeed;
		ad_dir = G->v_forward * E (self->ad_hookent)->ad_gh_hookspeed;
		// else {
		// if (self.ad_gh_funchookonly == ad_TRUE) {
	}
	else
	{
		if (self->ad_gh_funchookonly == G->TRUE_)
		{
			// ad_func_ghook_impact(trace_endpos, -v_forward, 1);
			qc::ad_func_ghook_impact (G->trace_endpos, glm::vec3 (0.0f, 0.0f, 0.0f) - G->v_forward, 1.0f);
			// ad_func_ghook_trigger(trace_ent, self, ad_GH_FUNCBLOCK);
			qc::ad_func_ghook_trigger (G->trace_ent, self, G->TRUE_);
			// ad_GrappleHook_MisFire();
			qc::ad_GrappleHook_MisFire (self);
			// return;
			return;
		}
		// self.ad_gh_funchook = ad_FALSE;
		self.set (&qfields::ad_gh_funchook, 0.0f);
		// makevectors(self.v_angle);
		bi::makevectors (self->v_angle);
		// ad_dest = ad_org + (v_forward * self.ad_hookent.ad_gh_maxdist);
		ad_dest = ad_org + (G->v_forward * E (self->ad_hookent)->ad_gh_maxdist);
		// ad_dir = v_forward * self.ad_hookent.ad_gh_hookspeed;
		ad_dir = G->v_forward * E (self->ad_hookent)->ad_gh_hookspeed;
		// ad_dirangles = vectoangles(v_forward);
		ad_dirangles = bi::vectoangles (G->v_forward);
		// traceline(ad_org, ad_dest, ad_TRUE, self);
	}
	bi::traceline (ad_org, ad_dest, G->TRUE_, self);
	// self.ad_hookent.dest1 = self.origin;
	self->ad_hookent.set (&qfields::dest1, self->origin);
	// self.ad_hookent.dest2 = trace_endpos;
	self->ad_hookent.set (&qfields::dest2, G->trace_endpos);
	// if (trace_ent.flags & ad_FL_MONSTER) self.ad_gh_hookearly = ad_FALSE;
	if ((float)((int)E (G->trace_ent)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		self.set (&qfields::ad_gh_hookearly, 0.0f);
	}
	// self.ad_gh_hookout = ad_TRUE;    // Grapple is firing
	self.set (&qfields::ad_gh_hookout, G->TRUE_);
	// self.ad_gh_onhook = ad_FALSE;    // Still firing forward
	self.set (&qfields::ad_gh_onhook, 0.0f);
	// self.ad_gh_pullchain = ad_TRUE;   // Pull on client system
	self.set (&qfields::ad_gh_pullchain, G->TRUE_);
	// self.ad_hookent.ad_pain_finished = -1; // First marker active
	self->ad_hookent.set (&qfields::ad_pain_finished, -1.0f);
	// self.punchangle_x = -2;
	QSETF (self, fld::punchangle_x, 487266, -2.0f);
	// self.ad_hookent.volume = 0.5 + (random() * 0.5);
	t1 = self->ad_hookent.bits ();
	t2 = qbi::random () * 0.5f;
	Ent (QI (t1)).set (&qfields::volume, 0.5f + t2);
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_GHOOKFIRE, self.ad_hookent.volume, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, Str (G->ad_SOUND_GHOOKFIRE), E (self->ad_hookent)->volume, G->TRUE_);
	// self.ad_hookent.movetype = ad_MOVETYPE_FLYMISSILE;
	self->ad_hookent.set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// self.ad_hookent.solid = ad_SOLID_BBOX;
	self->ad_hookent.set (&qfields::solid, G->VR_ATT_DAGGER_);
	// setmodel(self.ad_hookent, self.ad_hookent.mdl);
	bi::setmodel (self->ad_hookent, E (self->ad_hookent)->mdl);
	// setsize (self.ad_hookent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (self->ad_hookent, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_hookent.frame = ad_GH_PROJFLYING;
	self->ad_hookent.set (&qfields::frame, G->TRUE_);
	// setorigin(self.ad_hookent, ad_org);
	bi::setorigin (self->ad_hookent, ad_org);
	// self.ad_hookent.velocity = ad_dir;
	self->ad_hookent.set (&qfields::velocity, ad_dir);
	// self.ad_hookent.angles = ad_dirangles;
	self->ad_hookent.set (&qfields::angles, ad_dirangles);
	// self.ad_hookent.flags = 0;
	self->ad_hookent.set (&qfields::flags, 0.0f);
	// self.ad_hookent.touch = ad_GrappleHook_Touch;
	self->ad_hookent.set (&qfields::touch, G->ad_GrappleHook_Touch);
	// self.ad_hookent.nextthink = time + self.ad_hookent.ad_gh_timetravel;
	self->ad_hookent.set (&qfields::nextthink, G->time + E (self->ad_hookent)->ad_gh_timetravel);
	// self.ad_hookent.think = ad_GrappleHook_ResetNoParm;
	self->ad_hookent.set (&qfields::think, G->ad_GrappleHook_ResetNoParm);
	// };
}

// ad/ad_client_ghook.qc:762
void ad_GrappleHook_Client (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GrappleHook_Client);
	float ad_chainlen, ad_boostlen, ad_fixedlen, ad_boostperc, ad_rightang, ad_f1, ad_f2, t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int t2 = I (86476); // (read before written on a path: the VM's slot)
	glm::vec3 ad_playervec, ad_chainvec, ad_chainnorm, ad_newvel, ad_boostforvec, ad_boostupvec, ad_boostsidevec, v0, v1;
	// if (!(self.ad_moditems & ad_IT_UPGRADE_GHOOK)) return;
	if (!QI ((float)((int)self->ad_moditems & (int)G->VR_HANDGUARD_MAIN_)))
	{
		return;
	}
	// if (self.ad_hookent.ad_classtype != ad_CT_GHOOKPROJ) return;
	if (E (self->ad_hookent)->ad_classtype != G->ad_MONAI_CHARGEDGARDQ2)
	{
		return;
	}
	// if (self.health < 1) { ad_GrappleHook_Reset(self.ad_hookent); return;}
	if (self->health < 1.0f)
	{
		qc::ad_GrappleHook_Reset (self->ad_hookent);
		return;
	}
	// if (self.weapon != ad_IT_AXE) { ad_GrappleHook_Reset(self.ad_hookent); return; }
	if (self->weapon != G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		qc::ad_GrappleHook_Reset (self->ad_hookent);
		return;
	}
	// ad_GrappleHook_Distance();
	qc::ad_GrappleHook_Distance (self);
	// if(self.ad_gh_debugmove > 0 && self.ad_hookent.ad_pain_finished < time) {
	t0 = self->ad_gh_debugmove > 0.0f;
	if (QI (t0))
	{
		t1 = QI (E (self->ad_hookent)->ad_pain_finished < G->time);
	}
	if (t0 && QF (t1))
	{
		// if (self.ad_gh_hookout == ad_TRUE || self.ad_gh_debugafter > 0) {
		t0 = self->ad_gh_hookout == G->TRUE_;
		if (!QI (t0))
		{
			t1 = QI (self->ad_gh_debugafter > 0.0f);
		}
		if (t0 || QF (t1))
		{
			// if (self.ad_hookent.ad_pain_finished < 0) ad_GrappleHook_DebugUpdate(ad_GHC_DEBUGSTART);
			if (E (self->ad_hookent)->ad_pain_finished < 0.0f)
			{
				qc::ad_GrappleHook_DebugUpdate (self, G->AID_LAVA_NAILS_);
				// else if (self.ad_gh_debugafter > 0) ad_GrappleHook_DebugUpdate(ad_GHC_DEBUGLETGO);
			}
			else if (self->ad_gh_debugafter > 0.0f)
			{
				qc::ad_GrappleHook_DebugUpdate (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// else if (self.ad_gh_hookdist <= self.ad_hookent.ad_gh_mindist) ad_GrappleHook_DebugUpdate(ad_GHC_DEBUGCLOSE);
			}
			else if (self->ad_gh_hookdist <= E (self->ad_hookent)->ad_gh_mindist)
			{
				qc::ad_GrappleHook_DebugUpdate (self, G->TRUE_);
				// else ad_GrappleHook_DebugUpdate(ad_GHC_DEBUGCHAIN);
			}
			else
			{
				qc::ad_GrappleHook_DebugUpdate (self, G->VR_ATT_DAGGER_);
				// self.ad_hookent.ad_pain_finished = time + ad_GHC_DEBUGTIMER;
			}
			t2 = QCPP_ADDRESS (self->ad_hookent, fld::ad_pain_finished, 487385);
			QCPP_STOREP (t2, QI (G->time + G->VR_MELEE_FREE_GRIP_));
			// if (self.ad_gh_debugafter > 0) self.ad_gh_debugafter = self.ad_gh_debugafter - 1;
			if (self->ad_gh_debugafter > 0.0f)
			{
				self.set (&qfields::ad_gh_debugafter, self->ad_gh_debugafter - 1.0f);
			}
			// if ( (self.ad_gh_onhook == ad_TRUE && self.button2) ||
		}
	}
	t1 = QI (self->button2);
	t0 = (self->ad_gh_onhook == G->TRUE_) && QF (t1);
	if (!QI (t0))
	{
		// (self.ad_gh_onhook == ad_FALSE && self.ad_gh_hookearly > 0 && self.button2) ) {
		t1 = QI (self->ad_gh_onhook == G->cVR_OffHand);
		if (t1)
		{
			t2 = QI (self->ad_gh_hookearly > 0.0f);
		}
		t1 = QI (QF (t1) && QF (t2));
		t2 = QI (self->button2);
		t1 = QI (QF (t1) && QF (t2));
	}
	if (t0 || QF (t1))
	{
		// makevectors(self.angles);
		bi::makevectors (self->angles);
		// self.velocity = self.velocity + ad_attack_vector(self.ad_hookent.ad_gh_jumpchain);
		v0 = self->velocity;
		v0 = v0 + qc::ad_attack_vector (E (self->ad_hookent)->ad_gh_jumpchain);
		self.set (&qfields::velocity, v0);
		// self.button2 = 0;
		self.set (&qfields::button2, 0.0f);
		// sound (self, ad_CHAN_BODY, ad_SOUND_PLAYER_JUMP, 1, ad_ATTN_NORM);
		qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, Str (G->ad_SOUND_PLAYER_JUMP), 1.0f, G->TRUE_);
		// self.ad_gh_blockhook = time + ad_GHC_TIMEOUT;
		self.set (&qfields::ad_gh_blockhook, G->time + G->VR_SLAP_RADIAL_);
		// if (self.ad_moditems & ad_IT_ARTJUMPBOOTS) self.ad_jumpboots_onground = ad_TRUE;
		if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f)
		{
			self.set (&qfields::ad_jumpboots_onground, G->TRUE_);
		}
		// ad_GrappleHook_Reset(self.ad_hookent); return;
		qc::ad_GrappleHook_Reset (self->ad_hookent);
		return;
	}
	// if (self.ad_gh_hookout == ad_FALSE) return;
	if (self->ad_gh_hookout == G->cVR_OffHand)
	{
		return;
	}
	// if ( (self.ad_gh_onhook == ad_FALSE && self.ad_gh_hookearly == ad_FALSE) ||
	t0 = self->ad_gh_onhook == G->cVR_OffHand;
	if (QI (t0))
	{
		t1 = QI (self->ad_gh_hookearly == G->cVR_OffHand);
	}
	t0 = t0 && QF (t1);
	if (!QI (t0))
	{
		// (self.ad_gh_onhook == ad_FALSE && self.ad_gh_hookearly > 0 && self.ad_gh_hookdist < self.ad_gh_hookearly) ) {
		t1 = QI (self->ad_gh_onhook == G->cVR_OffHand);
		if (t1)
		{
			t2 = QI (self->ad_gh_hookearly > 0.0f);
		}
		t1 = QI (QF (t1) && QF (t2));
		if (t1)
		{
			t2 = QI (self->ad_gh_hookdist < self->ad_gh_hookearly);
		}
		t1 = QI (QF (t1) && QF (t2));
	}
	if (t0 || QF (t1))
	{
		// ad_GrappleHook_Beam(self.ad_hookent, self);
		qc::ad_GrappleHook_Beam (self->ad_hookent, self);
		// return;
		return;
	}
	// if (self.ad_gh_onhook == ad_TRUE) {
	if (self->ad_gh_onhook == G->TRUE_)
	{
		// if (!self.button0 && self.ad_gh_hookstyle == ad_GNC_HOOKTRICK) {
		t0 = !self->button0;
		if (QI (t0))
		{
			t1 = QI (self->ad_gh_hookstyle == G->VR_ATT_DAGGER_);
		}
		if (t0 && QF (t1))
		{
			// ad_GrappleHook_Reset(self.ad_hookent);
			qc::ad_GrappleHook_Reset (self->ad_hookent);
			// return;
			return;
		}
		// else if (!self.button0 || self.teleport_time > time) {
		t0 = !self->button0;
		if (!QI (t0))
		{
			t1 = QI (self->teleport_time > G->time);
		}
		if (t0 || QF (t1))
		{
			// ad_GrappleHook_Reset(self.ad_hookent);
			qc::ad_GrappleHook_Reset (self->ad_hookent);
			// return;
			return;
		}
		// if (self.ad_gh_pullchain == ad_TRUE) {
	}
	if (self->ad_gh_pullchain == G->TRUE_)
	{
		// if (self.ad_gh_hookstyle == ad_GNC_HOOKLINE) {
		if (self->ad_gh_hookstyle == G->cVR_OffHand)
		{
			// makevectors(self.v_angle);
			bi::makevectors (self->v_angle);
			// ad_playervec = self.origin + ad_attack_vector(self.ad_hookent.ad_gh_linechain);
			v0 = self->origin;
			ad_playervec = v0 + qc::ad_attack_vector (E (self->ad_hookent)->ad_gh_linechain);
			// ad_chainvec = self.ad_hookent.origin - ad_playervec;
			ad_chainvec = E (self->ad_hookent)->origin - ad_playervec;
			// ad_chainlen = vlen(ad_chainvec);
			ad_chainlen = qbi::vlen (ad_chainvec);
			// ad_chainnorm = normalize(ad_chainvec);
			ad_chainnorm = qbi::normalize (ad_chainvec);
			// if (ad_chainlen <= self.ad_hookent.ad_gh_mindist) {
			if (ad_chainlen <= E (self->ad_hookent)->ad_gh_mindist)
			{
				// if (self.ad_gh_funchook == ad_TRUE) ad_newvel = self.velocity;
				if (self->ad_gh_funchook == G->TRUE_)
				{
					ad_newvel = self->velocity;
					// else ad_newvel = ad_chainnorm * (ad_chainlen * (self.ad_hookent.ad_gh_mindist*0.1));
				}
				else
				{
					ad_newvel = ad_chainnorm * (ad_chainlen * (E (self->ad_hookent)->ad_gh_mindist * 0.100000001f));
					// else ad_newvel = ad_chainnorm * self.ad_hookent.ad_gh_pullspeed;
				}
			}
			else
			{
				ad_newvel = ad_chainnorm * E (self->ad_hookent)->ad_gh_pullspeed;
				// self.velocity = ad_newvel;
			}
			self.set (&qfields::velocity, ad_newvel);
			// else if (self.ad_gh_hookstyle == ad_GNC_HOOKBOOST) {
		}
		else if (self->ad_gh_hookstyle == G->TRUE_)
		{
			// ad_chainlen = vlen(self.ad_hookent.dest1 - self.ad_hookent.dest2);
			v0 = E (self->ad_hookent)->dest1;
			ad_chainlen = qbi::vlen (v0 - E (self->ad_hookent)->dest2);
			// ad_boostlen = vlen(self.ad_hookent.dest1 - self.origin);
			ad_boostlen = qbi::vlen (E (self->ad_hookent)->dest1 - self->origin);
			// ad_chainnorm = normalize(self.ad_hookent.origin - self.origin);
			ad_chainnorm = qbi::normalize (E (self->ad_hookent)->origin - self->origin);
			// ad_boostperc = ad_boostlen / ad_chainlen;
			ad_boostperc = ad_boostlen / ad_chainlen;
			// makevectors(self.angles);
			bi::makevectors (self->angles);
			// ad_boostforvec = v_forward * ( (1-ad_boostperc) * self.ad_hookent.ad_gh_boostchain_x);
			ad_boostforvec = G->v_forward * ((1.0f - ad_boostperc) * E (self->ad_hookent)->ad_gh_boostchain.x);
			// ad_boostupvec = v_up * (ad_boostperc * self.ad_hookent.ad_gh_boostchain_z);
			ad_boostupvec = G->v_up * (ad_boostperc * E (self->ad_hookent)->ad_gh_boostchain.z);
			// if (self.v_angle_x > 0) ad_boostupvec = -ad_boostupvec;
			if (self->v_angle.x > 0.0f)
			{
				ad_boostupvec = glm::vec3 (0.0f, 0.0f, 0.0f) - ad_boostupvec;
			}
			// ad_newvel = ad_chainnorm * self.ad_hookent.ad_gh_pullspeed;
			ad_newvel = ad_chainnorm * E (self->ad_hookent)->ad_gh_pullspeed;
			// ad_rightang = ad_targangle(self, self.ad_hookent, 180, ad_FALSE);
			ad_rightang = qc::ad_targangle (self, self->ad_hookent, 180.0f, G->cVR_OffHand);
			// if (ad_rightang < (180-ad_GHC_SIDEANGLE) || ad_rightang > (180+ad_GHC_SIDEANGLE) ) {
			if ((ad_rightang < 160.0f) || (ad_rightang > 200.0f))
			{
				// ad_boostsidevec = v_right * ((1-ad_boostperc) * self.ad_hookent.ad_gh_boostchain_y);
				ad_boostsidevec = G->v_right * ((1.0f - ad_boostperc) * E (self->ad_hookent)->ad_gh_boostchain.y);
				// if (ad_rightang > 180) ad_boostsidevec = -ad_boostsidevec; // reversed
				if (ad_rightang > 180.0f)
				{
					ad_boostsidevec = glm::vec3 (0.0f, 0.0f, 0.0f) - ad_boostsidevec;
				}
				// ad_newvel = ad_chainnorm * (self.ad_hookent.ad_gh_pullspeed * (0.25 + (ad_boostperc*0.75)));
				ad_newvel = ad_chainnorm * (E (self->ad_hookent)->ad_gh_pullspeed * (0.25f + (ad_boostperc * 0.75f)));
				// else ad_boostsidevec = '0 0 0';
			}
			else
			{
				ad_boostsidevec = glm::vec3 (0.0f, 0.0f, 0.0f);
				// if (self.ad_gh_hookdist <= self.ad_hookent.ad_gh_mindist) {
			}
			if (self->ad_gh_hookdist <= E (self->ad_hookent)->ad_gh_mindist)
			{
				// if (self.ad_gh_funchook == ad_TRUE) ad_newvel = self.velocity;
				if (self->ad_gh_funchook == G->TRUE_)
				{
					ad_newvel = self->velocity;
					// else ad_newvel = ad_newvel + ad_boostupvec*0.5;
				}
				else
				{
					ad_newvel = ad_newvel + (ad_boostupvec * 0.5f);
					// else ad_newvel = ad_newvel + ad_boostforvec + ad_boostupvec + ad_boostsidevec;
				}
			}
			else
			{
				ad_newvel = ((ad_newvel + ad_boostforvec) + ad_boostupvec) + ad_boostsidevec;
				// self.velocity = ad_newvel;
			}
			self.set (&qfields::velocity, ad_newvel);
			// else if (self.ad_gh_hookstyle == ad_GNC_HOOKTRICK) {
		}
		else if (self->ad_gh_hookstyle == G->VR_ATT_DAGGER_)
		{
			// ad_chainvec = self.ad_hookent.origin - self.origin;
			ad_chainvec = E (self->ad_hookent)->origin - self->origin;
			// ad_chainlen = vlen(ad_chainvec);
			ad_chainlen = qbi::vlen (ad_chainvec);
			// ad_chainnorm = normalize(ad_chainvec);
			ad_chainnorm = qbi::normalize (ad_chainvec);
			// ad_fixedlen = ad_chainlen;
			ad_fixedlen = ad_chainlen;
			// if (ad_chainlen == ad_fixedlen) {
			if (ad_chainlen == ad_fixedlen)
			{
				// ad_playervec = ad_chainvec * ((self.velocity * ad_chainvec) / (ad_chainvec * ad_chainvec));
				ad_playervec = ad_chainvec * (qdot (self->velocity, ad_chainvec) / qdot (ad_chainvec, ad_chainvec));
				// ad_f2 = (ad_chainlen - ad_fixedlen) * 5;
				ad_f2 = (ad_chainlen - ad_fixedlen) * 5.0f;
				// if ((self.velocity * ad_chainvec) < 0) {
				if (qdot (self->velocity, ad_chainvec) < 0.0f)
				{
					// if (ad_chainlen > ad_fixedlen + 25) {
					if (ad_chainlen > (ad_fixedlen + 25.0f))
					{
						// self.velocity = self.velocity - ad_playervec;
						self.set (&qfields::velocity, self->velocity - ad_playervec);
					}
					// ad_f1 = ad_f2;
					ad_f1 = ad_f2;
					// else { // if player's velocity heading is towards the hook
					// if (vlen(ad_playervec) < ad_f2) ad_f1 = ad_f2 - vlen(ad_playervec);
				}
				else
				{
					t0 = qbi::vlen (ad_playervec) < ad_f2;
					if (QI (t0))
					{
						ad_f1 = ad_f2 - qbi::vlen (ad_playervec);
						// else ad_f1 = 0;
					}
					else
					{
						ad_f1 = 0.0f;
						// else ad_f1 = 0;
					}
				}
			}
			else
			{
				ad_f1 = 0.0f;
				// self.velocity = self.velocity + normalize(ad_chainvec) * ad_f1;
			}
			v0 = self->velocity;
			v1 = qbi::normalize (ad_chainvec) * ad_f1;
			self.set (&qfields::velocity, v0 + v1);
		}
		// if (self.ad_gh_hookdist > self.ad_hookent.ad_gh_minbeam)
	}
	if (self->ad_gh_hookdist > E (self->ad_hookent)->ad_gh_minbeam)
	{
		// ad_GrappleHook_Beam(self.ad_hookent, self);
		qc::ad_GrappleHook_Beam (self->ad_hookent, self);
	}
	// };
}

// ad/ad_client_ghook.qc:1002
void ad_func_ghook_impact (glm::vec3 ad_org, glm::vec3 ad_dir, float ad_part_qty)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_ghook_impact);
	float ad_loop_count, ad_part_col, t0;
	// ad_loop_count = 0; ad_part_col = 4;
	ad_loop_count = 0.0f;
	ad_part_col = 4.0f;
	// while(ad_loop_count < 4) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_loop_count < 4.0f))
			break;
		// particle (ad_org, ad_dir, ad_part_col + rint(random()*7), ad_part_qty);
		t0 = ad_part_col + qbi::rint (qbi::random () * 7.0f);
		bi::particle (ad_org, ad_dir, t0, ad_part_qty);
		// ad_loop_count = ad_loop_count + 1;
		ad_loop_count = ad_loop_count + 1.0f;
	}
	// }
	// };
}

// ad/ad_client_ghook.qc:1014
float ad_func_ghook_count ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_ghook_count);
	float ad_hookcount;
	int ad_funcent;
	// ad_hookcount = 0;
	ad_hookcount = 0.0f;
	// ad_funcent = find(world, ad_gh_searchstr, ad_GHC_SEARCHSTR);
	ad_funcent = bi::find (G->world, fld::ad_gh_searchstr, Str (G->ad_GHC_SEARCHSTR)).ofs ();
	// while (ad_funcent) {
	for (;;)
	{
		frame.loop ();
		if (!ad_funcent)
			break;
		// if (ad_funcent.ad_classtype == ad_CT_FUNCHOOK)
		if (E (ad_funcent)->ad_classtype == G->ad_CT_FUNCHOOK)
		{
			// ad_hookcount = ad_hookcount + 1;
			ad_hookcount = ad_hookcount + 1.0f;
		}
		// ad_funcent = find(ad_funcent, ad_gh_searchstr, ad_GHC_SEARCHSTR);
		ad_funcent = bi::find (Ent (ad_funcent), fld::ad_gh_searchstr, Str (G->ad_GHC_SEARCHSTR)).ofs ();
	}
	// }
	// return ad_hookcount;
	return ad_hookcount;
}

// ad/ad_client_ghook.qc:1033
void ad_func_ghook_bbox (float ad_switchbbox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_ghook_bbox);
	int ad_funcent;
	// ad_funcent = find(world, ad_gh_searchstr, ad_GHC_SEARCHSTR);
	ad_funcent = bi::find (G->world, fld::ad_gh_searchstr, Str (G->ad_GHC_SEARCHSTR)).ofs ();
	// while (ad_funcent) {
	for (;;)
	{
		frame.loop ();
		if (!ad_funcent)
			break;
		// if (ad_funcent.ad_classtype == ad_CT_FUNCHOOK) {
		if (E (ad_funcent)->ad_classtype == G->ad_CT_FUNCHOOK)
		{
			// if (ad_funcent.ad_estate & ad_ESTATE_ON) {
			if ((float)((int)E (ad_funcent)->ad_estate & (int)G->TRUE_) != 0.0f)
			{
				// if (!(ad_funcent.spawnflags & ad_FUNC_GHOOKSOLID)) {
				if (!QI ((float)((int)E (ad_funcent)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)))
				{
					// if (ad_switchbbox) {
					if (ad_switchbbox != 0.0f)
					{
						// ad_funcent.solid = ad_SOLID_BBOX;
						Ent (ad_funcent).set (&qfields::solid, G->VR_ATT_DAGGER_);
						// setsize (ad_funcent, ad_funcent.ad_bbmins, ad_funcent.ad_bbmaxs);
						bi::setsize (Ent (ad_funcent), E (ad_funcent)->ad_bbmins, E (ad_funcent)->ad_bbmaxs);
						// else {
						// ad_funcent.solid = ad_SOLID_NOT;
					}
					else
					{
						Ent (ad_funcent).set (&qfields::solid, 0.0f);
						// if (!(ad_funcent.spawnflags & ad_FUNC_GHOOKDISPLAY))
						if (!QI ((float)((int)E (ad_funcent)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
						{
							// setsize (ad_funcent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
							bi::setsize (Ent (ad_funcent), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
						}
						// ad_funcent = find(ad_funcent, ad_gh_searchstr, ad_GHC_SEARCHSTR);
					}
				}
			}
		}
		ad_funcent = bi::find (Ent (ad_funcent), fld::ad_gh_searchstr, Str (G->ad_GHC_SEARCHSTR)).ofs ();
	}
	// }
	// };
}

// ad/ad_client_ghook.qc:1065
void ad_func_ghook_trigger (Ent ad_targ, Ent ad_cltarg, float ad_trigtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_ghook_trigger);
	// if (ad_targ.ad_classtype != ad_CT_FUNCHOOK) return;
	if (E (ad_targ)->ad_classtype != G->ad_CT_FUNCHOOK)
	{
		return;
	}
	// if (ad_targ.ad_attack_finished > time) return;
	if (E (ad_targ)->ad_attack_finished > G->time)
	{
		return;
	}
	// if (!(ad_cltarg.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)E (ad_cltarg)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (ad_trigtype == ad_GH_FUNCUSED) {
	if (ad_trigtype == G->VR_ATT_DAGGER_)
	{
		// if (ad_targ.noise != "" && ad_targ.ad_sound_emitter)
		if (QCPP_SNE (E (ad_targ)->noise, qstr::empty) && E (ad_targ)->ad_sound_emitter.bits ())
		{
			// sound(ad_targ.ad_sound_emitter, ad_CHAN_VOICE, ad_targ.noise, ad_targ.volume, ad_ATTN_NORM);
			qc::sound (E (ad_targ)->ad_sound_emitter, G->VR_ATT_DAGGER_, E (ad_targ)->noise, E (ad_targ)->volume, G->TRUE_);
		}
		// if (ad_targ.message != "") ad_centerprint(ad_cltarg, ad_targ.message);
		if (QI (QCPP_SNE (E (ad_targ)->message, qstr::empty)))
		{
			qc::ad_centerprint (ad_cltarg, E (ad_targ)->message);
		}
		// else if (ad_trigtype == ad_GH_FUNCBLOCK) {
	}
	else if (ad_trigtype == G->TRUE_)
	{
		// if (ad_targ.noise2 != "" && ad_targ.ad_sound_emitter)
		if (QCPP_SNE (E (ad_targ)->noise2, qstr::empty) && E (ad_targ)->ad_sound_emitter.bits ())
		{
			// sound(ad_targ.ad_sound_emitter, ad_CHAN_VOICE, ad_targ.noise2, ad_targ.volume, ad_ATTN_NORM);
			qc::sound (E (ad_targ)->ad_sound_emitter, G->VR_ATT_DAGGER_, E (ad_targ)->noise2, E (ad_targ)->volume, G->TRUE_);
		}
		// if (ad_targ.ad_message2 != "") ad_centerprint(ad_cltarg, ad_targ.ad_message2);
		if (QI (QCPP_SNE (E (ad_targ)->ad_message2, qstr::empty)))
		{
			qc::ad_centerprint (ad_cltarg, E (ad_targ)->ad_message2);
		}
		// else return;
	}
	else
	{
		return;
		// if (ad_targ.wait < 0) ad_targ.ad_attack_finished = ad_LARGE_TIMER;
	}
	if (E (ad_targ)->wait < 0.0f)
	{
		ad_targ.set (&qfields::ad_attack_finished, G->ad_LARGE_TIMER);
		// };
		return;
	}
	// else ad_targ.ad_attack_finished = time + ad_targ.wait;
	ad_targ.set (&qfields::ad_attack_finished, G->time + E (ad_targ)->wait);
	// };
}

// ad/ad_client_ghook.qc:1095
void ad_func_ghook_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_ghook_touch);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E (G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (other.takedamage == ad_DAMAGE_NO) return;
	if (E (G->other)->takedamage == G->cVR_OffHand)
	{
		return;
	}
	// if (self.ad_pain_finished < time) {
	if (E (G->self)->ad_pain_finished < G->time)
	{
		// if (self.noise1 != "" && self.ad_invincible_finished < time && self.ad_sound_emitter) {
		t0 = QCPP_SNE (E (G->self)->noise1, qstr::empty);
		if (QI (t0))
		{
			t1 = E (G->self)->ad_invincible_finished < G->time;
		}
		t0 = t0 && t1;
		if (t0 && E (G->self)->ad_sound_emitter.bits ())
		{
			// sound(self.ad_sound_emitter, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
			qc::sound (Ent (QI (E (G->self)->ad_sound_emitter.bits ())),
			           G->VR_ATT_DAGGER_,
			           Str (QI (E (G->self)->noise1.bits ())),
			           E (G->self)->volume,
			           G->TRUE_);
			// self.ad_invincible_finished = time + self.waitmin;
			game::self ().set (&qfields::ad_invincible_finished, G->time + E (G->self)->waitmin);
		}
		// ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
		qc::ad_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, G->TRUE_);
		// self.ad_pain_finished = time + 0.1;
		game::self ().set (&qfields::ad_pain_finished, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_client_ghook.qc:1111
void ad_func_ghook_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_ghook_think);
	float t0, t1, t2;
	// if (self.ad_estate == ad_ESTATE_BLOCK) return;
	if (self->ad_estate == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return;
	}
	// self.alpha = self.height*0.8 + (self.alpha * (random()*0.4));
	t0 = self->height * 0.800000012f;
	t1 = self->alpha;
	t2 = qbi::random () * 0.400000006f;
	t0 = t0 + (t1 * t2);
	self.set (&qfields::alpha, t0);
	// if (self.spawnflags & ad_FUNC_GHOOKSOLID) self.nextthink = self.ltime + 0.05;
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		self.set (&qfields::nextthink, self->ltime + 0.0500000007f);
		// };
		return;
	}
	// else self.nextthink = time + 0.05;
	self.set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// ad/ad_client_ghook.qc:1122
void ad_func_ghook_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_ghook_setup);
	glm::vec3 v0;
	// if (ad_check_nightmare() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_check_nightmare (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_check_coop (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (self.ad_target2 != "")
	if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		// self.ad_movetarget = find(world, targetname, self.ad_target2);
		self.set (&qfields::ad_movetarget, bi::find (G->world, fld::targetname, self->ad_target2));
	}
	// if (!self.ad_movetarget) self.ad_movetarget = self;
	if (!self->ad_movetarget)
	{
		self.set (&qfields::ad_movetarget, self);
	}
	// if (self.ad_movetarget.ad_classtype != ad_CT_FUNCHOOK) {
	if (E (self->ad_movetarget)->ad_classtype != G->ad_CT_FUNCHOOK)
	{
		// if (self.ad_movetarget.ad_bsporigin)
		if (E (self->ad_movetarget)->ad_bsporigin != 0.0f)
		{
			// self.oldorigin = ad_bmodel_origin(self.ad_movetarget);
			self.set (&qfields::oldorigin, qc::ad_bmodel_origin (self->ad_movetarget));
			// else self.oldorigin = self.ad_movetarget.origin;
		}
		else
		{
			v0 = E (self->ad_movetarget)->origin;
			self.set (&qfields::oldorigin, v0);
			// if (self.spawnflags & ad_FUNC_GHOOKALPHA) {
		}
	}
	if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.think = ad_func_ghook_think;
		self.set (&qfields::think, G->ad_func_ghook_think);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// }
}

// ad/ad_client_ghook.qc:1149
void ad_func_ghook_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_ghook_on);
	float t0;
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	self.set (&qfields::spawnflags, t0);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// if (self.spawnflags & ad_FUNC_GHOOKSOLID) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.movetype = ad_MOVETYPE_PUSH;
		self.set (&qfields::movetype, G->AID_PLASMA_);
		// self.solid = ad_SOLID_BSP;
		self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else {
		// self.movetype = ad_MOVETYPE_NONE;
	}
	else
	{
		self.set (&qfields::movetype, 0.0f);
		// self.solid = ad_SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// if (self.spawnflags & ad_FUNC_GHOOKDISPLAY) {
	}
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// setmodel (self, self.mdl);
		bi::setmodel (self, self->mdl);
		// if (self.spawnflags & ad_FUNC_GHOOKSOLID)
		if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
			bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
		}
		// if (self.spawnflags & ad_FUNC_GHOOKALPHA) {
		if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// self.think = ad_func_ghook_think;
			self.set (&qfields::think, G->ad_func_ghook_think);
			// self.nextthink = time + 0.1;
			self.set (&qfields::nextthink, G->time + 0.100000001f);
			// self.ltime = time;
			self.set (&qfields::ltime, G->time);
		}
		// };
	}
}

// ad/ad_client_ghook.qc:1187
void ad_func_ghook_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_ghook_off);
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel (self, "");
	bi::setmodel (self, qstr::empty);
	// };
}

// ad/ad_client_ghook.qc:1197
void ad_func_grapplehook ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_func_grapplehook);
	float t0;
	int t1;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_FUNCHOOK;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_FUNCHOOK);
	// self.ad_gh_searchstr = ad_GHC_SEARCHSTR;
	game::self ().set (&qfields::ad_gh_searchstr, game::Str (G->ad_GHC_SEARCHSTR));
	// self.ad_bsporigin = ad_TRUE;  // bmodel origin 0,0,0
	game::self ().set (&qfields::ad_bsporigin, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	game::self ().set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.mdl = self.model;  // Save model for later
	t1 = QCPP_ADDRESS (G->self, fld::mdl, 488008);
	QCPP_STOREP (t1, E (G->self)->model);
	// setmodel (self, self.mdl); // set size and link into world
	bi::setmodel (G->self, E (G->self)->mdl);
	// self.ad_bbmins = self.mins; // Save bmodel bounds for later
	game::self ().set (&qfields::ad_bbmins, E (G->self)->mins);
	// self.ad_bbmaxs = self.maxs;
	game::self ().set (&qfields::ad_bbmaxs, E (G->self)->maxs);
	// self.modelindex = 0;
	game::self ().set (&qfields::modelindex, 0.0f);
	// self.model = "";   // hide bmodel surface
	game::self ().set (&qfields::model, qstr::empty);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	bi::setsize (G->self, E (G->self)->ad_bbmins, E (G->self)->ad_bbmaxs);
	// self.oldorigin = ad_bmodel_origin(self);
	QSETV (OFS_RETURN, qc::ad_bmodel_origin (G->self));
	QSETV3 (G->self, fld::oldorigin, 488029, QV (OFS_RETURN));
	// self.takedamage = ad_DAMAGE_NO;
	game::self ().set (&qfields::takedamage, 0.0f);
	// if (self.wait == 0) self.wait = 1;
	if (E (G->self)->wait == 0.0f)
	{
		game::self ().set (&qfields::wait, 1.0f);
	}
	// if (self.waitmin <= 0) self.waitmin = 1;
	if (E (G->self)->waitmin <= 0.0f)
	{
		game::self ().set (&qfields::waitmin, 1.0f);
	}
	// ad_trigger_bmodel_sounds();
	qc::ad_trigger_bmodel_sounds (game::self ());
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume (game::self (), 1.0f);
	// if (self.noise != "") precache_sound(self.noise);
	if (QI (QCPP_SNE (E (G->self)->noise, qstr::empty)))
	{
		bi::precache_sound (E (G->self)->noise);
	}
	// if (self.noise1 != "") precache_sound(self.noise1);
	if (QI (QCPP_SNE (E (G->self)->noise1, qstr::empty)))
	{
		bi::precache_sound (E (G->self)->noise1);
	}
	// if (self.noise2 != "") precache_sound(self.noise2);
	if (QI (QCPP_SNE (E (G->self)->noise2, qstr::empty)))
	{
		bi::precache_sound (E (G->self)->noise2);
	}
	// if (self.noise != "" || self.noise1 != "" || self.noise2 != "") {
	t0 = QCPP_SNE (E (G->self)->noise, qstr::empty);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SNE (E (G->self)->noise1, qstr::empty));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SNE (E (G->self)->noise2, qstr::empty));
	}
	if (t0 || QF (t1))
	{
		// self.ad_sound_emitter = spawn();
		game::self ().set (&qfields::ad_sound_emitter, bi::spawn ());
		// setorigin(self.ad_sound_emitter, self.oldorigin);
		bi::setorigin (E (G->self)->ad_sound_emitter, E (G->self)->oldorigin);
		// self.ad_sound_emitter.ad_classtype = ad_CT_SOUNDEMITTER;
		Ent (E (G->self)->ad_sound_emitter).set (&qfields::ad_classtype, G->VR_THROW_MISSILE_SPEED_);
	}
	// if (self.spawnflags & ad_FUNC_GHOOKALPHA) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (!self.alpha) self.alpha = 0.5; // Default transparent
		if (!QI (E (G->self)->alpha))
		{
			game::self ().set (&qfields::alpha, 0.5f);
		}
		// self.height = self.alpha;   // Used for think function
		game::self ().set (&qfields::height, E (G->self)->alpha);
		// self.spawnflags = self.spawnflags | ad_FUNC_GHOOKDISPLAY;
		game::self ().set (&qfields::spawnflags,
		                   (float)((int)E (G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	}
	// if (self.dmg > 0) {
	if (E (G->self)->dmg > 0.0f)
	{
		// self.touch = ad_func_ghook_touch;
		game::self ().set (&qfields::touch, G->ad_func_ghook_touch);
		// self.spawnflags = self.spawnflags | ad_FUNC_GHOOKSOLID;
		game::self ().set (&qfields::spawnflags,
		                   (float)((int)E (G->self)->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_ghook_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_func_ghook_on);
	// self.ad_estate_off = ad_func_ghook_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_func_ghook_off);
	// if (self.spawnflags & ad_ENT_STARTOFF) ad_entity_state_off();
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::ad_entity_state_off ();
		// else ad_entity_state_on();
	}
	else
	{
		qc::ad_entity_state_on ();
		// self.think = ad_func_ghook_setup;
	}
	game::self ().set (&qfields::think, G->ad_func_ghook_setup);
	// self.nextthink = time + 0.2 + (random()*0.3);
	t0 = G->time + 0.200000003f;
	t1 = QI (qbi::random () * 0.300000012f);
	t0 = t0 + QF (t1);
	game::self ().set (&qfields::nextthink, t0);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_GrappleHook_Distance ()
{
	float* const qg = qcvm->globals;
	qc::ad_GrappleHook_Distance (game::self ());
	QCPP_DONEG ();
}
void ad_GrappleHook_MisFire ()
{
	float* const qg = qcvm->globals;
	qc::ad_GrappleHook_MisFire (game::self ());
	QCPP_DONEG ();
}
void ad_GrappleHook_Beam ()
{
	float* const qg = qcvm->globals;
	qc::ad_GrappleHook_Beam (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void ad_GrappleHook_Reset ()
{
	float* const qg = qcvm->globals;
	qc::ad_GrappleHook_Reset (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_GrappleHook_ResetNoParm ()
{
	float* const qg = qcvm->globals;
	qc::ad_GrappleHook_ResetNoParm (game::self ());
	QCPP_DONEG ();
}
void ad_GrappleHook_DebugCreate ()
{
	float* const qg = qcvm->globals;
	qc::ad_GrappleHook_DebugCreate (game::self ());
	QCPP_DONEG ();
}
void ad_GrappleHook_DebugUpdate ()
{
	float* const qg = qcvm->globals;
	qc::ad_GrappleHook_DebugUpdate (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_GrappleHook_Display ()
{
	float* const qg = qcvm->globals;
	qc::ad_GrappleHook_Display (game::self ());
	QCPP_DONEG ();
}
void ad_GrappleHook_Setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_GrappleHook_Setup (game::self ());
	QCPP_DONEG ();
}
void ad_GrappleHook_Thinking ()
{
	float* const qg = qcvm->globals;
	qc::ad_GrappleHook_Thinking (game::self ());
	QCPP_DONEG ();
}
void ad_GrappleHook_Touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_GrappleHook_Touch ();
	QCPP_DONEG ();
}
void ad_W_FireGrapple ()
{
	float* const qg = qcvm->globals;
	qc::ad_W_FireGrapple (game::self ());
	QCPP_DONEG ();
}
void ad_GrappleHook_Client ()
{
	float* const qg = qcvm->globals;
	qc::ad_GrappleHook_Client (game::self ());
	QCPP_DONEG ();
}
void ad_func_ghook_impact ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_ghook_impact (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_func_ghook_count ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_func_ghook_count ();
}
void ad_func_ghook_bbox ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_ghook_bbox (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_func_ghook_trigger ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_ghook_trigger (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_func_ghook_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_ghook_touch ();
	QCPP_DONEG ();
}
void ad_func_ghook_think ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_ghook_think (game::self ());
	QCPP_DONEG ();
}
void ad_func_ghook_setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_ghook_setup (game::self ());
	QCPP_DONEG ();
}
void ad_func_ghook_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_ghook_on (game::self ());
	QCPP_DONEG ();
}
void ad_func_ghook_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_ghook_off (game::self ());
	QCPP_DONEG ();
}
void ad_func_grapplehook ()
{
	float* const qg = qcvm->globals;
	qc::ad_func_grapplehook ();
	QCPP_DONEG ();
}
} // namespace qct
