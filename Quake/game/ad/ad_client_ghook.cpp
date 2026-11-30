// ad_client_ghook.cpp -- the game code of QuakeC's ad/ad_client_ghook.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_gh_hookdist = 3592;
constexpr int ad_gh_misfire = 3595;
constexpr int ad_gh_onhook = 3588;
constexpr int ad_gh_hookout = 3589;
constexpr int ad_gh_pullchain = 3590;
constexpr int ad_gh_blockhook = 3591;
constexpr int ad_gh_debugafter = 3596;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int frame = 30;
constexpr int skin = 31;
constexpr int avelocity = 22;
constexpr int velocity = 16;
constexpr int flags = 76;
constexpr int effects = 32;
constexpr int ad_attack_finished = 3034;
constexpr int ad_classtype = 3226;
constexpr int count = 527;
constexpr int ad_hookchain = 3587;
constexpr int ad_gh_timetravel = 3594;
constexpr int ad_hookent = 3586;
constexpr int owner = 95;
constexpr int classname = 28;
constexpr int mdl = 496;
constexpr int ad_meleeoffset = 3458;
constexpr int ad_gh_hookstyle = 3597;
constexpr int ad_gh_hookearly = 3600;
constexpr int ad_gh_funchookonly = 3599;
constexpr int ad_gh_maxdist = 3601;
constexpr int ad_gh_hookspeed = 3602;
constexpr int ad_gh_pullspeed = 3603;
constexpr int ad_gh_mindist = 3604;
constexpr int ad_gh_minbeam = 3605;
constexpr int ad_gh_dmg_x = 3606;
constexpr int ad_gh_dmg_y = 3607;
constexpr int ad_gh_dmg_z = 3608;
constexpr int ad_gh_debugmove = 3598;
constexpr int ad_gh_linechain = 3609;
constexpr int ad_gh_jumpchain = 3612;
constexpr int ad_gh_boostchain = 3615;
constexpr int ad_gh_movemonster = 3618;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int touch = 42;
constexpr int dest1 = 505;
constexpr int dest2 = 508;
constexpr int enemy = 75;
constexpr int ad_gh_funchook = 3583;
constexpr int ad_pain_finished = 3035;
constexpr int punchangle_x = 25;
constexpr int volume = 540;
constexpr int angles = 19;
constexpr int button2 = 67;
constexpr int ad_jumpboots_onground = 3650;
constexpr int ad_gh_searchstr = 3582;
constexpr int ad_invincible_finished = 3036;
constexpr int alpha = 662;
constexpr int targetname = 91;
constexpr int ad_movetarget = 3064;
constexpr int oldorigin = 13;
constexpr int spawnflags = 89;
constexpr int ad_estate = 3338;
constexpr int ltime = 7;
constexpr int ad_bsporigin = 3191;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int modelindex = 0;
constexpr int model = 29;
constexpr int takedamage = 59;
constexpr int wait = 511;
constexpr int waitmin = 537;
constexpr int ad_sound_emitter = 3262;
constexpr int height = 536;
constexpr int use = 43;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int spawn = 13;
constexpr int dprint = 22;
constexpr int vtos = 24;
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int vectoangles = 44;
constexpr int particle = 42;
constexpr int find = 17;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_client_ghook.qc:96
void ad_GrappleHook_Distance ()
{
	QCPP_ENTERF(10374, 2);
	// if (!self.ad_hookent) return;
	if (!E(G->self)->ad_hookent)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_gh_hookdist = vlen(self.ad_hookent.origin - self.origin);
	F(OFS_RETURN) = qbi::vlen(E(E(G->self)->ad_hookent)->origin - E(G->self)->origin);
	QSETF(G->self, fld::ad_gh_hookdist, 485961, F(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:103
void ad_GrappleHook_MisFire ()
{
	QCPP_ENTERF(10375, 3);
	// if (self.ad_gh_misfire < time) {
	if (E(G->self)->ad_gh_misfire < G->time)
	{
		// sound (self, ad_CHAN_WEAPON, ad_SOUND_MISFIRE, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, G->ad_SOUND_MISFIRE, 1.0f, G->TRUE_);
		// self.ad_gh_misfire = time + ad_GHC_TIMEMISFIRE;
		QSETF(G->self, fld::ad_gh_misfire, 485974, G->time + G->VR_BLADE_FROM_CLUB_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:115
void ad_GrappleHook_Beam (int ad_beamhook, int ad_targ)
{
	QCPP_ENTERF(10376, 3);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_BEAM);
	qc::WriteByte(G->cVR_OffHand, G->IID_HORN_OF_CONJURING_);
	// WriteEntity (ad_MSG_BROADCAST, ad_beamhook); WriteByte (ad_MSG_BROADCAST, 0);
	qc::WriteEntity(G->cVR_OffHand, ad_beamhook);
	qc::WriteByte(G->cVR_OffHand, 0.0f);
	// WriteCoord (ad_MSG_BROADCAST, ad_beamhook.origin_x);
	qc::WriteCoord(G->cVR_OffHand, E(ad_beamhook)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_beamhook.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(ad_beamhook)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_beamhook.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(ad_beamhook)->origin.z);
	// WriteCoord (ad_MSG_BROADCAST, ad_targ.origin_x + ad_beamhook.ad_meleeoffset_x);
	qc::WriteCoord(G->cVR_OffHand, E(ad_targ)->origin.x + E(ad_beamhook)->ad_meleeoffset.x);
	// WriteCoord (ad_MSG_BROADCAST, ad_targ.origin_y + ad_beamhook.ad_meleeoffset_y);
	qc::WriteCoord(G->cVR_OffHand, E(ad_targ)->origin.y + E(ad_beamhook)->ad_meleeoffset.y);
	// WriteCoord (ad_MSG_BROADCAST, ad_targ.origin_z + ad_beamhook.ad_meleeoffset_z);
	qc::WriteCoord(G->cVR_OffHand, E(ad_targ)->origin.z + E(ad_beamhook)->ad_meleeoffset.z);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:133
void ad_GrappleHook_Reset (int ad_targ)
{
	QCPP_ENTERF(10377, 3);
	// if (ad_targ.ad_classtype != ad_CT_GHOOKPROJ) return;
	if (E(ad_targ)->ad_classtype != G->ad_MONAI_CHARGEDGARDQ2)
	{
		QCPP_LEAVE(); return;
	}
	// ad_targ.owner.ad_gh_onhook = ad_FALSE;
	QSETF(E(ad_targ)->owner, fld::ad_gh_onhook, 486022, 0.0f);
	// ad_targ.owner.ad_gh_hookout = ad_FALSE;
	QSETF(E(ad_targ)->owner, fld::ad_gh_hookout, 486025, 0.0f);
	// ad_targ.owner.ad_gh_pullchain = ad_FALSE;
	QSETF(E(ad_targ)->owner, fld::ad_gh_pullchain, 486028, 0.0f);
	// if (ad_targ.owner.ad_gh_blockhook < time)
	if (E(E(ad_targ)->owner)->ad_gh_blockhook < G->time)
	{
		// ad_targ.owner.ad_gh_blockhook = time + ad_GHC_TIMERESET;
		QSETF(E(ad_targ)->owner, fld::ad_gh_blockhook, 486036, G->time + G->VR_CARRY_GRIP_WINDOW_);
	}
	// ad_targ.owner.ad_gh_debugafter = ad_GHC_DEBUGAFTER;
	QSETF(E(ad_targ)->owner, fld::ad_gh_debugafter, 486039, G->FL_CLIENT_);
	// setmodel(ad_targ, "");
	QBUILTIN(qb::setmodel, ad_targ, QSTR(53425, ""));
	// setsize(ad_targ, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, ad_targ, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin(ad_targ, ad_targ.owner.origin);
	QBUILTIN(qb::setorigin, ad_targ, E(E(ad_targ)->owner)->origin);
	// ad_targ.movetype = ad_MOVETYPE_NONE;
	QSETF(ad_targ, fld::movetype, 486052, 0.0f);
	// ad_targ.solid = ad_SOLID_NOT;
	QSETF(ad_targ, fld::solid, 486054, 0.0f);
	// ad_targ.frame = ad_GH_PROJOPEN; ad_targ.skin = 0;
	QSETF(ad_targ, fld::frame, 486056, 0.0f);
	QSETF(ad_targ, fld::skin, 486058, 0.0f);
	// ad_targ.velocity = ad_targ.avelocity = 0;
	QSETV3(ad_targ, fld::avelocity, 486060, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(ad_targ, fld::velocity, 486062, glm::vec3(0.0f, 0.0f, 0.0f));
	// ad_targ.flags = 0; ad_targ.effects = 0;
	QSETF(ad_targ, fld::flags, 486064, 0.0f);
	QSETF(ad_targ, fld::effects, 486066, 0.0f);
	// ad_targ.ad_attack_finished = 0;
	QSETF(ad_targ, fld::ad_attack_finished, 486068, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:159
void ad_GrappleHook_ResetNoParm ()
{
	QCPP_ENTERF(10378, 2);
	// void() ad_GrappleHook_ResetNoParm = { ad_GrappleHook_Reset(self); };
	I(OFS_PARM0) = G->self;
	QCPP_CALL(486072, 1, qct::ad_GrappleHook_Reset);
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:167
void ad_GrappleHook_DebugCreate ()
{
	QCPP_ENTERF(10379, 2);
	float ad_debugloop, t0;
	int ad_hook_prev, ad_hook_first, ad_hookdiam;
	glm::vec3 v0;
	// if (ad_query_configflag(ad_SVR_DEVHELPER)) return;
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_developer == 0) return;
	if (G->ad_developer == 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_gh_debugmove < 1) return;
	if (E(G->self)->ad_gh_debugmove < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_hookchain) return;
	if (E(G->self)->ad_hookchain)
	{
		QCPP_LEAVE(); return;
	}
	// ad_debugloop = 0;
	ad_debugloop = 0.0f;
	// ad_hookdiam = ad_hook_first = ad_hook_prev = world;
	ad_hook_prev = G->world;
	ad_hook_first = G->world;
	ad_hookdiam = G->world;
	// while (ad_debugloop < self.ad_gh_debugmove) {
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(ad_debugloop < E(G->self)->ad_gh_debugmove)) break;
		// ad_hookdiam = spawn();
		ad_hookdiam = QBUILTINI(qb::spawn);
		// ad_hookdiam.ad_classtype = ad_CT_DEVMARKER;
		QSETF(ad_hookdiam, fld::ad_classtype, 486098, G->VR_WALLTORCH_KNOCK_SPEED_);
		// ad_hookdiam.movetype = ad_MOVETYPE_NONE;
		QSETF(ad_hookdiam, fld::movetype, 486100, 0.0f);
		// ad_hookdiam.solid = ad_SOLID_NOT;
		QSETF(ad_hookdiam, fld::solid, 486102, 0.0f);
		// setmodel(ad_hookdiam, ad_MODEL_BROKEN);
		QBUILTIN(qb::setmodel, ad_hookdiam, G->ad_MODEL_BROKEN);
		// setorigin(ad_hookdiam, self.origin + ad_vecrand(8,8,ad_TRUE));
		v0 = E(G->self)->origin;
		v0 = v0 + qc::ad_vecrand(8.0f, 8.0f, G->TRUE_);
		QBUILTIN(qb::setorigin, ad_hookdiam, v0);
		// setsize (ad_hookdiam, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, ad_hookdiam, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// ad_hookdiam.skin = ad_SPNMARK_RED; // Just setup
		QSETF(ad_hookdiam, fld::skin, 486120, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// ad_hookdiam.frame = 0;
		QSETF(ad_hookdiam, fld::frame, 486122, 0.0f);
		// ad_hookdiam.count = ad_debugloop;  // Sanity check for debug
		QSETF(ad_hookdiam, fld::count, 486124, ad_debugloop);
		// if (ad_engine == ad_ENG_DPEXT) ad_hookdiam.effects = ad_hookdiam.effects + ad_EF_NOSHADOW;
		if (G->ad_engine == G->VR_ATT_DAGGER_)
		{
			QSETF(ad_hookdiam, fld::effects, 486130, E(ad_hookdiam)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		}
		// if (ad_hook_first == world) ad_hook_first = ad_hookdiam;
		if (ad_hook_first == G->world)
		{
			ad_hook_first = ad_hookdiam;
		}
		// if (ad_hook_prev == world) ad_hook_prev = ad_hookdiam;
		if (ad_hook_prev == G->world)
		{
			ad_hook_prev = ad_hookdiam;
		}
		// ad_hook_prev.ad_hookchain = ad_hookdiam;
		QSETI(ad_hook_prev, fld::ad_hookchain, 486138, ad_hookdiam);
		// ad_hook_prev = ad_hookdiam;
		ad_hook_prev = ad_hookdiam;
		// ad_debugloop = ad_debugloop + 1;
		ad_debugloop = ad_debugloop + 1.0f;
	}
	// }
	// ad_hookdiam.ad_hookchain = ad_hook_first;
	QSETI(ad_hookdiam, fld::ad_hookchain, 486143, ad_hook_first);
	// self.ad_hookchain = ad_hook_first;
	QSETI(G->self, fld::ad_hookchain, 486145, ad_hook_first);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:215
void ad_GrappleHook_DebugUpdate (float ad_markskin)
{
	QCPP_ENTERF(10380, 2);
	float t0;
	// if (ad_query_configflag(ad_SVR_DEVHELPER)) return;
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_developer == 0) return;
	if (G->ad_developer == 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_hookchain) return;
	if (!E(G->self)->ad_hookchain)
	{
		QCPP_LEAVE(); return;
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
	QSETF(E(G->self)->ad_hookchain, fld::skin, 486166, ad_markskin);
	// setorigin(self.ad_hookchain, self.origin);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_hookchain), E(G->self)->origin);
	// self.ad_hookchain = self.ad_hookchain.ad_hookchain;
	QSETI(G->self, fld::ad_hookchain, 486173, E(E(G->self)->ad_hookchain)->ad_hookchain);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:235
void ad_GrappleHook_Display ()
{
	QCPP_ENTERF(10381, 2);
	float ad_trigtotal;
	int t1;
	// if (!self.ad_hookent) return;
	if (!E(G->self)->ad_hookent)
	{
		QCPP_LEAVE(); return;
	}
	// dprint("\n\b  [-- Grapple Hook Statistics --]\b\n");
	QBUILTIN(qb::dprint, QSTR(67786, "\n.................................\n"));
	// dprint(    "-----------------------------------\n");
	QBUILTIN(qb::dprint, QSTR(67149, "-----------------------------------\n"));
	// dprint(  "\bT Description   Value   Def  Time\b\n");
	QBUILTIN(qb::dprint, QSTR(67787, ".................................\n"));
	// if (self.ad_gh_hookstyle == ad_GHC_HOOKSTYLE) dprint("D Move Style    ");
	if (E(G->self)->ad_gh_hookstyle == G->cVR_OffHand)
	{
		QBUILTIN(qb::dprint, QSTR(67788, "D Move Style    "));
		// else dprint("W Move Style    ");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67789, "W Move Style    "));
		// if (self.ad_gh_hookstyle == ad_GNC_HOOKLINE) dprint(" LINE");
	}
	if (E(G->self)->ad_gh_hookstyle == G->cVR_OffHand)
	{
		QBUILTIN(qb::dprint, QSTR(67790, " LINE"));
		// else if (self.ad_gh_hookstyle == ad_GNC_HOOKBOOST) dprint("BOOST");
	}
	else if (E(G->self)->ad_gh_hookstyle == G->TRUE_)
	{
		QBUILTIN(qb::dprint, QSTR(67791, "BOOST"));
		// else if (self.ad_gh_hookstyle == ad_GNC_HOOKTRICK) dprint("TRICK");
	}
	else if (E(G->self)->ad_gh_hookstyle == G->VR_ATT_DAGGER_)
	{
		QBUILTIN(qb::dprint, QSTR(67792, "TRICK"));
	}
	// if (ad_GHC_HOOKSTYLE == ad_GNC_HOOKLINE) dprint("  LINE\n");
	QBUILTIN(qb::dprint, QSTR(67793, "  LINE\n"));
	// if (self.ad_gh_funchookonly == ad_TRUE) dprint("W Func GH Only    YES    --\n");
	if (E(G->self)->ad_gh_funchookonly == G->TRUE_)
	{
		QBUILTIN(qb::dprint, QSTR(67794, "W Func GH Only    YES    --\n"));
	}
	// if (self.ad_gh_hookearly == ad_GHC_HOOKEARLY) dprint("D Early Pull    ");
	if (E(G->self)->ad_gh_hookearly == G->cVR_OffHand)
	{
		QBUILTIN(qb::dprint, QSTR(67795, "D Early Pull    "));
		// else dprint("W Early Pull    ");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67796, "W Early Pull    "));
		// ad_lftos(self, self.ad_gh_hookearly, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	}
	qc::ad_lftos(G->self, E(G->self)->ad_gh_hookearly, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53739, " "));
	// ad_lftos(self, ad_GHC_HOOKEARLY, 5, 0, ad_BUFFER_DPRINT); dprint("\n");
	qc::ad_lftos(G->self, G->cVR_OffHand, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// if (self.ad_hookent.ad_gh_maxdist == ad_GHC_MAXDIST) dprint("D Max Distance  ");
	if (E(E(G->self)->ad_hookent)->ad_gh_maxdist == G->VR_ESHOVE_DECEL_)
	{
		QBUILTIN(qb::dprint, QSTR(67797, "D Max Distance  "));
		// else dprint("W Max Distance  ");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67798, "W Max Distance  "));
		// ad_lftos(self, self.ad_hookent.ad_gh_maxdist, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	}
	qc::ad_lftos(G->self, E(E(G->self)->ad_hookent)->ad_gh_maxdist, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53739, " "));
	// ad_lftos(self, ad_GHC_MAXDIST, 5, 0, ad_BUFFER_DPRINT); dprint("\n");
	qc::ad_lftos(G->self, G->VR_ESHOVE_DECEL_, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// if (self.ad_hookent.ad_gh_hookspeed == ad_GHC_HOOKSPEED) dprint("D Hook Speed    ");
	if (E(E(G->self)->ad_hookent)->ad_gh_hookspeed == G->VR_LEAN_RANGE_)
	{
		QBUILTIN(qb::dprint, QSTR(67799, "D Hook Speed    "));
		// else dprint("W Hook Speed    ");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67800, "W Hook Speed    "));
		// ad_lftos(self, self.ad_hookent.ad_gh_hookspeed, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	}
	qc::ad_lftos(G->self, E(E(G->self)->ad_hookent)->ad_gh_hookspeed, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53739, " "));
	// ad_lftos(self, ad_GHC_HOOKSPEED, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	qc::ad_lftos(G->self, G->VR_LEAN_RANGE_, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53739, " "));
	// self.ad_hookent.ad_gh_timetravel = self.ad_hookent.ad_gh_maxdist / self.ad_hookent.ad_gh_hookspeed;
	t1 = QI(E(E(G->self)->ad_hookent)->ad_gh_maxdist / E(E(G->self)->ad_hookent)->ad_gh_hookspeed);
	QSETF(E(G->self)->ad_hookent, fld::ad_gh_timetravel, 486299, QF(t1));
	// ad_lftos(self, self.ad_hookent.ad_gh_timetravel, 2, 2, ad_BUFFER_DPRINT); dprint("\n");
	qc::ad_lftos(G->self, E(E(G->self)->ad_hookent)->ad_gh_timetravel, 2.0f, 2.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// if (self.ad_hookent.ad_gh_pullspeed == ad_GHC_PULLSPEED) dprint("D Pull Speed    ");
	if (E(E(G->self)->ad_hookent)->ad_gh_pullspeed == G->VR_TRAILER_CLEAN_RADIUS_)
	{
		QBUILTIN(qb::dprint, QSTR(67801, "D Pull Speed    "));
		// else dprint("W Pull Speed    ");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67802, "W Pull Speed    "));
		// ad_lftos(self, self.ad_hookent.ad_gh_pullspeed, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	}
	qc::ad_lftos(G->self, E(E(G->self)->ad_hookent)->ad_gh_pullspeed, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53739, " "));
	// ad_lftos(self, ad_GHC_PULLSPEED, 5, 0, ad_BUFFER_DPRINT); dprint("\n");
	qc::ad_lftos(G->self, G->VR_TRAILER_CLEAN_RADIUS_, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// if (self.ad_hookent.ad_gh_mindist == ad_GHC_MINDIST) dprint("D Min Distance  ");
	if (E(E(G->self)->ad_hookent)->ad_gh_mindist == G->VR_SHOVE_MINSPEED_)
	{
		QBUILTIN(qb::dprint, QSTR(67803, "D Min Distance  "));
		// else dprint("W Min Distance  ");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67804, "W Min Distance  "));
		// ad_lftos(self, self.ad_hookent.ad_gh_mindist, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	}
	qc::ad_lftos(G->self, E(E(G->self)->ad_hookent)->ad_gh_mindist, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53739, " "));
	// ad_lftos(self, ad_GHC_MINDIST, 5, 0, ad_BUFFER_DPRINT); dprint("\n");
	qc::ad_lftos(G->self, G->VR_SHOVE_MINSPEED_, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// if (self.ad_hookent.ad_gh_minbeam == ad_GHC_MINBEAM) dprint("D Min Beam      ");
	if (E(E(G->self)->ad_hookent)->ad_gh_minbeam == G->MG3_BASE_HEALTH_)
	{
		QBUILTIN(qb::dprint, QSTR(67805, "D Min Beam      "));
		// else dprint("W Min Beam      ");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67806, "W Min Beam      "));
		// ad_lftos(self, self.ad_hookent.ad_gh_minbeam, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	}
	qc::ad_lftos(G->self, E(E(G->self)->ad_hookent)->ad_gh_minbeam, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53739, " "));
	// ad_lftos(self, ad_GHC_MINBEAM, 5, 0, ad_BUFFER_DPRINT); dprint("\n");
	qc::ad_lftos(G->self, G->MG3_BASE_HEALTH_, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// if (self.ad_hookent.ad_gh_dmg_x == ad_GHC_DMGPLAYER) dprint("D Player Dmg    ");
	if (E(E(G->self)->ad_hookent)->ad_gh_dmg.x == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		QBUILTIN(qb::dprint, QSTR(67807, "D Player Dmg    "));
		// else dprint("W Player Dmg    ");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67808, "W Player Dmg    "));
		// ad_lftos(self, self.ad_hookent.ad_gh_dmg_x, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	}
	qc::ad_lftos(G->self, E(E(G->self)->ad_hookent)->ad_gh_dmg.x, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53739, " "));
	// ad_lftos(self, ad_GHC_DMGPLAYER, 5, 0, ad_BUFFER_DPRINT); dprint("\n");
	qc::ad_lftos(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// if (self.ad_hookent.ad_gh_dmg_y == ad_GHC_DMGMONSTER) dprint("D Monster Dmg   ");
	if (E(E(G->self)->ad_hookent)->ad_gh_dmg.y == G->FL_CLIENT_)
	{
		QBUILTIN(qb::dprint, QSTR(67809, "D Monster Dmg   "));
		// else dprint("W Monster Dmg   ");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67810, "W Monster Dmg   "));
		// ad_lftos(self, self.ad_hookent.ad_gh_dmg_y, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	}
	qc::ad_lftos(G->self, E(E(G->self)->ad_hookent)->ad_gh_dmg.y, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53739, " "));
	// ad_lftos(self, ad_GHC_DMGMONSTER, 5, 0, ad_BUFFER_DPRINT); dprint("\n");
	qc::ad_lftos(G->self, G->FL_CLIENT_, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// if (self.ad_hookent.ad_gh_dmg_z == ad_GHC_DMGWORLD) dprint("D World Dmg     ");
	if (E(E(G->self)->ad_hookent)->ad_gh_dmg.z == G->FL_CLIENT_)
	{
		QBUILTIN(qb::dprint, QSTR(67811, "D World Dmg     "));
		// else dprint("W World Dmg     ");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67812, "W World Dmg     "));
		// ad_lftos(self, self.ad_hookent.ad_gh_dmg_z, 5, 0, ad_BUFFER_DPRINT); dprint(" ");
	}
	qc::ad_lftos(G->self, E(E(G->self)->ad_hookent)->ad_gh_dmg.z, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53739, " "));
	// ad_lftos(self, ad_GHC_DMGWORLD, 5, 0, ad_BUFFER_DPRINT); dprint("\n");
	qc::ad_lftos(G->self, G->FL_CLIENT_, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// dprint("- Func Hooks    "); ad_trigtotal = ad_func_ghook_count();
	QBUILTIN(qb::dprint, QSTR(67813, "- Func Hooks    "));
	ad_trigtotal = qc::ad_func_ghook_count();
	// ad_lftos(self, ad_trigtotal, 5, 0, ad_BUFFER_DPRINT); dprint("     -\n");
	qc::ad_lftos(G->self, ad_trigtotal, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(67814, "     -\n"));
	// dprint("- Debug Markers ");
	QBUILTIN(qb::dprint, QSTR(67815, "- Debug Markers "));
	// ad_lftos(self, self.ad_gh_debugmove, 5, 0, ad_BUFFER_DPRINT); dprint("     -\n");
	qc::ad_lftos(G->self, E(G->self)->ad_gh_debugmove, 5.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QBUILTIN(qb::dprint, QSTR(67814, "     -\n"));
	// if (self.ad_hookent.ad_gh_linechain == ad_GHC_LINECHAIN) dprint("D Linear chain  ");
	if (qveq(E(E(G->self)->ad_hookent)->ad_gh_linechain, G->ad_GHC_LINECHAIN))
	{
		QBUILTIN(qb::dprint, QSTR(67816, "D Linear chain  "));
		// else dprint("W Linear chain  ");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67817, "W Linear chain  "));
		// dprint(vtos(self.ad_hookent.ad_gh_linechain));dprint("\n");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(E(G->self)->ad_hookent)->ad_gh_linechain));
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// if (self.ad_hookent.ad_gh_jumpchain == ad_GHC_JUMPCHAIN) dprint("D Jump chain    ");
	if (qveq(E(E(G->self)->ad_hookent)->ad_gh_jumpchain, G->ad_GHC_JUMPCHAIN))
	{
		QBUILTIN(qb::dprint, QSTR(67818, "D Jump chain    "));
		// else dprint("W Jump chain    ");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67819, "W Jump chain    "));
		// dprint(vtos(self.ad_hookent.ad_gh_jumpchain)); dprint("\n");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(E(G->self)->ad_hookent)->ad_gh_jumpchain));
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// if (self.ad_hookent.ad_gh_boostchain == ad_GHC_BOOSTCHAIN) dprint("D Boost chain   ");
	if (qveq(E(E(G->self)->ad_hookent)->ad_gh_boostchain, G->ad_GHC_BOOSTCHAIN))
	{
		QBUILTIN(qb::dprint, QSTR(67820, "D Boost chain   "));
		// else dprint("W Boost chain   ");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67821, "W Boost chain   "));
		// dprint(vtos(self.ad_hookent.ad_gh_boostchain)); dprint("\n");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(E(G->self)->ad_hookent)->ad_gh_boostchain));
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// if (self.ad_hookent.ad_gh_movemonster == ad_GNC_MOVEMONS) dprint("D Move monster  ");
	if (qveq(E(E(G->self)->ad_hookent)->ad_gh_movemonster, G->ad_GNC_MOVEMONS))
	{
		QBUILTIN(qb::dprint, QSTR(67822, "D Move monster  "));
		// else dprint("W Move monster  ");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67823, "W Move monster  "));
		// dprint(vtos(self.ad_hookent.ad_gh_movemonster)); dprint("\n");
	}
	QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(E(G->self)->ad_hookent)->ad_gh_movemonster));
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// dprint("-----------------------------------\n");
	QBUILTIN(qb::dprint, QSTR(67149, "-----------------------------------\n"));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:348
void ad_GrappleHook_Setup ()
{
	QCPP_ENTERF(10382, 1);
	int t0, t1;
	glm::vec3 v0;
	// self.ad_hookent = spawn();
	QBUILTIN(qb::spawn);
	QSETI(G->self, fld::ad_hookent, 486556, I(OFS_RETURN));
	// self.ad_hookent.owner = self;
	QSETI(E(G->self)->ad_hookent, fld::owner, 486559, G->self);
	// self.ad_hookent.classname = "ghookproj";
	QSETI(E(G->self)->ad_hookent, fld::classname, 486562, QSTR(67824, "ghookproj"));
	// self.ad_hookent.ad_classtype = ad_CT_GHOOKPROJ;
	QSETF(E(G->self)->ad_hookent, fld::ad_classtype, 486565, G->ad_MONAI_CHARGEDGARDQ2);
	// self.ad_hookent.mdl = ad_MODEL_PROJ_GHOOK;
	QSETI(E(G->self)->ad_hookent, fld::mdl, 486568, G->ad_MODEL_PROJ_GHOOK);
	// self.ad_hookent.ad_meleeoffset = '0 0 8';
	QSETV3(E(G->self)->ad_hookent, fld::ad_meleeoffset, 486571, glm::vec3(0.0f, 0.0f, 8.0f));
	// if (world.ad_gh_hookstyle == ad_GNC_HOOKBOOST) self.ad_gh_hookstyle = ad_GNC_HOOKBOOST;
	if (E(G->world)->ad_gh_hookstyle == G->TRUE_)
	{
		QSETF(G->self, fld::ad_gh_hookstyle, 486576, G->TRUE_);
		// else if (world.ad_gh_hookstyle == ad_GNC_HOOKTRICK) self.ad_gh_hookstyle = ad_GNC_HOOKTRICK;
	}
	else if (E(G->world)->ad_gh_hookstyle == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::ad_gh_hookstyle, 486582, G->VR_ATT_DAGGER_);
		// else self.ad_gh_hookstyle = ad_GHC_HOOKSTYLE;
	}
	else
	{
		QSETF(G->self, fld::ad_gh_hookstyle, 486585, 0.0f);
		// if (world.ad_gh_hookearly > 0) self.ad_gh_hookearly = world.ad_gh_hookearly;
	}
	if (E(G->world)->ad_gh_hookearly > 0.0f)
	{
		QSETF(G->self, fld::ad_gh_hookearly, 486591, E(G->world)->ad_gh_hookearly);
		// else self.ad_gh_hookearly = ad_GHC_HOOKEARLY;
	}
	else
	{
		QSETF(G->self, fld::ad_gh_hookearly, 486594, 0.0f);
		// if (self.ad_gh_hookearly < 0) self.ad_gh_hookearly = 0;
	}
	if (E(G->self)->ad_gh_hookearly < 0.0f)
	{
		QSETF(G->self, fld::ad_gh_hookearly, 486599, 0.0f);
		// else if (self.ad_gh_hookearly > ad_GHC_MAXSPEED) self.ad_gh_hookearly = ad_GHC_MAXSPEED;
	}
	else if (E(G->self)->ad_gh_hookearly > G->VR_LEAN_RANGE_)
	{
		QSETF(G->self, fld::ad_gh_hookearly, 486605, G->VR_LEAN_RANGE_);
	}
	// if (world.ad_gh_funchookonly > 0) self.ad_gh_funchookonly = ad_TRUE;
	if (E(G->world)->ad_gh_funchookonly > 0.0f)
	{
		QSETF(G->self, fld::ad_gh_funchookonly, 486610, G->TRUE_);
		// else self.ad_gh_funchookonly = ad_FALSE;
	}
	else
	{
		QSETF(G->self, fld::ad_gh_funchookonly, 486613, 0.0f);
		// if (world.ad_gh_maxdist > 0) self.ad_hookent.ad_gh_maxdist = world.ad_gh_maxdist;
	}
	if (E(G->world)->ad_gh_maxdist > 0.0f)
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_maxdist, 486620, E(G->world)->ad_gh_maxdist);
		// else self.ad_hookent.ad_gh_maxdist = ad_GHC_MAXDIST;
	}
	else
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_maxdist, 486624, G->VR_ESHOVE_DECEL_);
		// if (world.ad_gh_hookspeed > 0) self.ad_hookent.ad_gh_hookspeed = world.ad_gh_hookspeed;
	}
	if (E(G->world)->ad_gh_hookspeed > 0.0f)
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_hookspeed, 486631, E(G->world)->ad_gh_hookspeed);
		// else self.ad_hookent.ad_gh_hookspeed = ad_GHC_HOOKSPEED;
	}
	else
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_hookspeed, 486635, G->VR_LEAN_RANGE_);
		// if (self.ad_hookent.ad_gh_hookspeed < 0) self.ad_hookent.ad_gh_hookspeed = 0;
	}
	if (E(E(G->self)->ad_hookent)->ad_gh_hookspeed < 0.0f)
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_hookspeed, 486642, 0.0f);
		// else if (self.ad_hookent.ad_gh_hookspeed > ad_GHC_MAXSPEED) self.ad_hookent.ad_gh_hookspeed = ad_GHC_MAXSPEED;
	}
	else if (E(E(G->self)->ad_hookent)->ad_gh_hookspeed > G->VR_LEAN_RANGE_)
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_hookspeed, 486650, G->VR_LEAN_RANGE_);
	}
	// self.ad_hookent.ad_gh_timetravel = self.ad_hookent.ad_gh_maxdist / self.ad_hookent.ad_gh_hookspeed;
	t1 = QI(E(E(G->self)->ad_hookent)->ad_gh_maxdist / E(E(G->self)->ad_hookent)->ad_gh_hookspeed);
	QSETF(E(G->self)->ad_hookent, fld::ad_gh_timetravel, 486658, QF(t1));
	// if (world.ad_gh_pullspeed > 0) self.ad_hookent.ad_gh_pullspeed = world.ad_gh_pullspeed;
	if (E(G->world)->ad_gh_pullspeed > 0.0f)
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_pullspeed, 486665, E(G->world)->ad_gh_pullspeed);
		// else self.ad_hookent.ad_gh_pullspeed = ad_GHC_PULLSPEED;
	}
	else
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_pullspeed, 486669, G->VR_TRAILER_CLEAN_RADIUS_);
		// if (self.ad_hookent.ad_gh_pullspeed < 0) self.ad_hookent.ad_gh_pullspeed = 0;
	}
	if (E(E(G->self)->ad_hookent)->ad_gh_pullspeed < 0.0f)
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_pullspeed, 486676, 0.0f);
		// else if (self.ad_hookent.ad_gh_pullspeed > ad_GHC_MAXSPEED) self.ad_hookent.ad_gh_pullspeed = ad_GHC_MAXSPEED;
	}
	else if (E(E(G->self)->ad_hookent)->ad_gh_pullspeed > G->VR_LEAN_RANGE_)
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_pullspeed, 486684, G->VR_LEAN_RANGE_);
	}
	// if (world.ad_gh_mindist > 0) self.ad_hookent.ad_gh_mindist = world.ad_gh_mindist;
	if (E(G->world)->ad_gh_mindist > 0.0f)
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_mindist, 486691, E(G->world)->ad_gh_mindist);
		// else self.ad_hookent.ad_gh_mindist = ad_GHC_MINDIST;
	}
	else
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_mindist, 486695, G->VR_SHOVE_MINSPEED_);
		// if (self.ad_hookent.ad_gh_mindist > self.ad_hookent.ad_gh_pullspeed)
	}
	if (E(E(G->self)->ad_hookent)->ad_gh_mindist > E(E(G->self)->ad_hookent)->ad_gh_pullspeed)
	{
		// self.ad_hookent.ad_gh_mindist = self.ad_hookent.ad_gh_pullspeed;
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_mindist, 486706, E(E(G->self)->ad_hookent)->ad_gh_pullspeed);
	}
	// if (world.ad_gh_minbeam > 0) self.ad_hookent.ad_gh_minbeam = world.ad_gh_minbeam;
	if (E(G->world)->ad_gh_minbeam > 0.0f)
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_minbeam, 486713, E(G->world)->ad_gh_minbeam);
		// else self.ad_hookent.ad_gh_minbeam = ad_GHC_MINBEAM;
	}
	else
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_minbeam, 486717, G->MG3_BASE_HEALTH_);
		// if (self.ad_hookent.ad_gh_minbeam < 20) self.ad_hookent.ad_gh_minbeam = 20;
	}
	if (E(E(G->self)->ad_hookent)->ad_gh_minbeam < 20.0f)
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_minbeam, 486724, 20.0f);
	}
	// if (world.ad_gh_dmg_x > 0) self.ad_hookent.ad_gh_dmg_x = world.ad_gh_dmg_x;
	if (E(G->world)->ad_gh_dmg.x > 0.0f)
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_dmg_x, 486731, E(G->world)->ad_gh_dmg.x);
		// else self.ad_hookent.ad_gh_dmg_x = ad_GHC_DMGPLAYER;
	}
	else
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_dmg_x, 486735, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// if (self.ad_hookent.ad_gh_dmg_x < 0) self.ad_hookent.ad_gh_dmg_x = 0;
	}
	if (E(E(G->self)->ad_hookent)->ad_gh_dmg.x < 0.0f)
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_dmg_x, 486742, 0.0f);
	}
	// if (world.ad_gh_dmg_y > 0) self.ad_hookent.ad_gh_dmg_y = world.ad_gh_dmg_y;
	if (E(G->world)->ad_gh_dmg.y > 0.0f)
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_dmg_y, 486749, E(G->world)->ad_gh_dmg.y);
		// else self.ad_hookent.ad_gh_dmg_y = ad_GHC_DMGMONSTER;
	}
	else
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_dmg_y, 486753, G->FL_CLIENT_);
		// if (self.ad_hookent.ad_gh_dmg_y < 0) self.ad_hookent.ad_gh_dmg_y = 0;
	}
	if (E(E(G->self)->ad_hookent)->ad_gh_dmg.y < 0.0f)
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_dmg_y, 486760, 0.0f);
	}
	// if (world.ad_gh_dmg_z > 0) self.ad_hookent.ad_gh_dmg_z = world.ad_gh_dmg_z;
	if (E(G->world)->ad_gh_dmg.z > 0.0f)
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_dmg_z, 486767, E(G->world)->ad_gh_dmg.z);
		// else self.ad_hookent.ad_gh_dmg_z = ad_GHC_DMGWORLD;
	}
	else
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_dmg_z, 486771, G->FL_CLIENT_);
		// if (self.ad_hookent.ad_gh_dmg_z < 0) self.ad_hookent.ad_gh_dmg_z = 0;
	}
	if (E(E(G->self)->ad_hookent)->ad_gh_dmg.z < 0.0f)
	{
		QSETF(E(G->self)->ad_hookent, fld::ad_gh_dmg_z, 486778, 0.0f);
	}
	// if (world.ad_gh_debugmove > 0) self.ad_gh_debugmove = world.ad_gh_debugmove;
	if (E(G->world)->ad_gh_debugmove > 0.0f)
	{
		QSETF(G->self, fld::ad_gh_debugmove, 486784, E(G->world)->ad_gh_debugmove);
		// else if (world.ad_gh_debugmove < 0) self.ad_gh_debugmove = ad_GHC_DEBUGMARKS;
	}
	else if (E(G->world)->ad_gh_debugmove < 0.0f)
	{
		QSETF(G->self, fld::ad_gh_debugmove, 486790, G->IID_ANTIGRAV_);
		// else self.ad_gh_debugmove = 0;  // Default = OFF
	}
	else
	{
		QSETF(G->self, fld::ad_gh_debugmove, 486793, 0.0f);
		// if (self.ad_gh_debugmove > ad_GHC_DEBUGMARKS) self.ad_gh_debugmove = ad_GHC_DEBUGMARKS;
	}
	if (E(G->self)->ad_gh_debugmove > G->IID_ANTIGRAV_)
	{
		QSETF(G->self, fld::ad_gh_debugmove, 486798, G->IID_ANTIGRAV_);
	}
	// if (!ad_CheckZeroVector(world.ad_hookent.ad_gh_linechain))
	t0 = QI(qc::ad_CheckZeroVector(E(E(G->world)->ad_hookent)->ad_gh_linechain));
	if (!t0)
	{
		// self.ad_hookent.ad_gh_linechain = world.ad_hookent.ad_gh_linechain;
		v0 = E(E(G->world)->ad_hookent)->ad_gh_linechain;
		QSETV3(E(G->self)->ad_hookent, fld::ad_gh_linechain, 486808, v0);
		// else self.ad_hookent.ad_gh_linechain = ad_GHC_LINECHAIN;
	}
	else
	{
		QSETV3(E(G->self)->ad_hookent, fld::ad_gh_linechain, 486812, G->ad_GHC_LINECHAIN);
		// if (!ad_CheckZeroVector(world.ad_hookent.ad_gh_jumpchain))
	}
	t0 = QI(qc::ad_CheckZeroVector(E(E(G->world)->ad_hookent)->ad_gh_jumpchain));
	if (!t0)
	{
		// self.ad_hookent.ad_gh_jumpchain = world.ad_hookent.ad_gh_jumpchain;
		v0 = E(E(G->world)->ad_hookent)->ad_gh_jumpchain;
		QSETV3(E(G->self)->ad_hookent, fld::ad_gh_jumpchain, 486822, v0);
		// else self.ad_hookent.ad_gh_jumpchain = ad_GHC_JUMPCHAIN;
	}
	else
	{
		QSETV3(E(G->self)->ad_hookent, fld::ad_gh_jumpchain, 486826, G->ad_GHC_JUMPCHAIN);
		// if (!ad_CheckZeroVector(world.ad_hookent.ad_gh_boostchain))
	}
	t0 = QI(qc::ad_CheckZeroVector(E(E(G->world)->ad_hookent)->ad_gh_boostchain));
	if (!t0)
	{
		// self.ad_hookent.ad_gh_boostchain = world.ad_hookent.ad_gh_boostchain;
		v0 = E(E(G->world)->ad_hookent)->ad_gh_boostchain;
		QSETV3(E(G->self)->ad_hookent, fld::ad_gh_boostchain, 486836, v0);
		// else self.ad_hookent.ad_gh_boostchain = ad_GHC_BOOSTCHAIN;
	}
	else
	{
		QSETV3(E(G->self)->ad_hookent, fld::ad_gh_boostchain, 486840, G->ad_GHC_BOOSTCHAIN);
		// if (!ad_CheckZeroVector(world.ad_hookent.ad_gh_movemonster))
	}
	t0 = QI(qc::ad_CheckZeroVector(E(E(G->world)->ad_hookent)->ad_gh_movemonster));
	if (!t0)
	{
		// self.ad_hookent.ad_gh_movemonster = world.ad_hookent.ad_gh_movemonster;
		v0 = E(E(G->world)->ad_hookent)->ad_gh_movemonster;
		QSETV3(E(G->self)->ad_hookent, fld::ad_gh_movemonster, 486850, v0);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_hookent.ad_gh_movemonster = ad_GNC_MOVEMONS;
	QSETV3(E(G->self)->ad_hookent, fld::ad_gh_movemonster, 486854, G->ad_GNC_MOVEMONS);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:452
void ad_GrappleHook_Thinking ()
{
	QCPP_ENTERF(10383, 3);
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 v0;
	// if (self.enemy != world && self.enemy.ad_estate & ad_ESTATE_BLOCK) {
	t0 = QI(E(G->self)->enemy != G->world);
	if (t0)
	{
		t1 = QI((float)((int)E(E(G->self)->enemy)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_));
	}
	if (QF(t0) && QF(t1))
	{
		// ad_GrappleHook_Reset(self); return; }
		qc::ad_GrappleHook_Reset(G->self);
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.solid == ad_SOLID_SLIDEBOX) {
	if (E(E(G->self)->enemy)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.velocity = '0 0 0';
		QSETV3(G->self, fld::velocity, 486872, glm::vec3(0.0f, 0.0f, 0.0f));
		// setorigin(self, self.enemy.origin + self.enemy.mins +
		v0 = E(E(G->self)->enemy)->origin;
		v0 = v0 + E(E(G->self)->enemy)->mins;
		// self.enemy.size * 0.5);
		QBUILTIN(qb::setorigin, G->self, v0 + (E(E(G->self)->enemy)->size * 0.5f));
		// else self.velocity = self.enemy.velocity;
	}
	else
	{
		v0 = E(E(G->self)->enemy)->velocity;
		QSETV3(G->self, fld::velocity, 486889, v0);
		// self.think = ad_GrappleHook_Thinking;
	}
	QSETI(G->self, fld::think, 486891, G->ad_GrappleHook_Thinking);
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 486894, G->time + 0.0500000007f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:475
void ad_GrappleHook_Touch ()
{
	QCPP_ENTERF(10384, 2);
	float t0;
	int t1;
	glm::vec3 ad_pushmonster, v0;
	// if (ad_check_skycontent(self.origin)) { ad_GrappleHook_Reset(self); return; }
	t0 = qc::ad_check_skycontent(E(G->self)->origin) != 0.0f;
	if (QI(t0))
	{
		qc::ad_GrappleHook_Reset(G->self);
		QCPP_LEAVE(); return;
	}
	// if (other == self.owner) return;   // Touching self, do nothing
	if (G->other == E(G->self)->owner)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.solid == ad_SOLID_TRIGGER) return; // trigger field, do nothing
	if (E(G->other)->solid == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = time + ad_LARGE_TIMER;
	QSETF(G->self, fld::ad_attack_finished, 486917, G->time + G->ad_LARGE_TIMER);
	// self.touch = ad_SUB_Null;
	QSETI(G->self, fld::touch, 486919, G->ad_SUB_Null);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 486921, 0.0f);
	// self.velocity = self.avelocity = '0 0 0';
	QSETV3(G->self, fld::avelocity, 486923, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::velocity, 486925, glm::vec3(0.0f, 0.0f, 0.0f));
	// if (other.ad_classtype == ad_CT_PLAYER) {
	if (E(G->other)->ad_classtype == G->AID_PLASMA_)
	{
		// self.owner.ad_gh_blockhook = time + ad_GHC_TIMEOUT;
		QSETF(E(G->self)->owner, fld::ad_gh_blockhook, 486932, G->time + G->VR_SLAP_RADIAL_);
		// if (coop == ad_FALSE) {
		if (G->coop == G->cVR_OffHand)
		{
			// sound (self.owner, ad_CHAN_WEAPON, ad_SOUND_AXE_FLESH, 1, ad_ATTN_NORM);
			qc::sound(QI(QF(E(G->self)->owner)), G->TRUE_, G->ad_SOUND_AXE_FLESH, 1.0f, G->TRUE_);
			// ad_T_Damage (other, self, self.owner, self.ad_gh_dmg_x, ad_DAMARMOR);
			qc::ad_T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(G->self)->ad_gh_dmg.x, G->TRUE_);
			// ad_spawn_touchblood (self, other, self.ad_gh_dmg_x);
			qc::ad_spawn_touchblood(G->self, G->other, E(G->self)->ad_gh_dmg.x);
		}
		// ad_GrappleHook_Reset(self); return;
		qc::ad_GrappleHook_Reset(G->self);
		QCPP_LEAVE(); return;
	}
	// else if (other.flags & ad_FL_MONSTER) {
	if ((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.owner.ad_gh_blockhook = time + ad_GHC_TIMEOUT;
		t1 = QI(G->time + G->VR_SLAP_RADIAL_);
		QSETF(E(G->self)->owner, fld::ad_gh_blockhook, 486961, QF(t1));
		// if (other.ad_bossflag == ad_TRUE || other.health < 1 || !other.takedamage) {
		t0 = E(G->other)->ad_bossflag == G->TRUE_;
		if (!QI(t0))
		{
			t1 = QI(E(G->other)->health < 1.0f);
		}
		t0 = t0 || QF(t1);
		if (!QI(t0))
		{
			t1 = QI(!E(G->other)->takedamage);
		}
		if (t0 || QF(t1))
		{
			// ad_GrappleHook_Reset(self); return;
			qc::ad_GrappleHook_Reset(G->self);
			QCPP_LEAVE(); return;
		}
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
		qc::WriteByte(G->cVR_OffHand, G->VR_ATT_DAGGER_);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
		// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
		qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
		// if (other.ad_classgroup == ad_CG_STONE) {
		if (E(G->other)->ad_classgroup == G->ad_CG_STONE)
		{
			// sound (self, ad_CHAN_WEAPON, ad_SOUND_AXE_STONE, 1, ad_ATTN_NORM);
			qc::sound(G->self, G->TRUE_, G->ad_SOUND_AXE_STONE, 1.0f, G->TRUE_);
			// ad_GrappleHook_Reset(self); return;
			qc::ad_GrappleHook_Reset(G->self);
			QCPP_LEAVE(); return;
		}
		// sound (self, ad_CHAN_WEAPON, ad_SOUND_AXE_FLESH, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, G->ad_SOUND_AXE_FLESH, 1.0f, G->TRUE_);
		// ad_T_Damage (other, self, self.owner, self.ad_gh_dmg_y, ad_DAMARMOR);
		qc::ad_T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(G->self)->ad_gh_dmg.y, G->TRUE_);
		// ad_spawn_touchblood (self, other, self.ad_gh_dmg_x*2);
		qc::ad_spawn_touchblood(G->self, G->other, E(G->self)->ad_gh_dmg.x * 2.0f);
		// if (other.ad_attack_state == ad_AS_TURRET || other.ad_movespeed < 0
		t0 = E(G->other)->ad_attack_state == G->QVR_HS_RIGHT_HIP_HOLSTER_;
		if (!QI(t0))
		{
			t1 = QI(E(G->other)->ad_movespeed < 0.0f);
		}
		t0 = t0 || QF(t1);
		// || other.ad_tetherlock == ad_TRUE) {
		if (!QI(t0))
		{
			t1 = QI(E(G->other)->ad_tetherlock == G->TRUE_);
		}
		if (t0 || QF(t1))
		{
			// ad_GrappleHook_Reset(self); return;
			qc::ad_GrappleHook_Reset(G->self);
			QCPP_LEAVE(); return;
		}
		// if (other.ad_classmove == ad_MON_MOVEWALK) {
		if (E(G->other)->ad_classmove == G->TRUE_)
		{
			// makevectors(self.angles);
			QBUILTIN(qb::makevectors, E(G->self)->angles);
			// ad_pushmonster = self.ad_gh_movemonster * (1 + (random()*0.2));
			v0 = E(G->self)->ad_gh_movemonster;
			t0 = qbi::random() * 0.200000003f;
			ad_pushmonster = v0 * (1.0f + t0);
			// other.velocity = ad_attack_vector(ad_pushmonster);
			QSETV(OFS_RETURN, qc::ad_attack_vector(ad_pushmonster));
			QSETV3(G->other, fld::velocity, 487048, QV(OFS_RETURN));
			// other.flags = other.flags - (other.flags & ad_FL_ONGROUND);
			t0 = E(G->other)->flags - (float)((int)E(G->other)->flags & (int)G->FL_ONGROUND_);
			QSETF(G->other, fld::flags, 487054, t0);
		}
		// ad_GrappleHook_Reset(self); return;
		qc::ad_GrappleHook_Reset(G->self);
		QCPP_LEAVE(); return;
	}
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_AXE_STONE, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, G->ad_SOUND_AXE_STONE, 1.0f, G->TRUE_);
	// if (other.takedamage) {
	if (E(G->other)->takedamage != 0.0f)
	{
		// ad_T_Damage (other, self, self.owner, self.ad_gh_dmg_z, ad_DAMARMOR);
		qc::ad_T_Damage(G->other, G->self, QI(QF(E(G->self)->owner)), E(G->self)->ad_gh_dmg.z, G->TRUE_);
	}
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_GUNSHOT);
	qc::WriteByte(G->cVR_OffHand, G->VR_ATT_DAGGER_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord(G->cVR_OffHand, E(G->self)->origin.z);
	// self.owner.ad_gh_onhook = ad_TRUE;
	QSETF(E(G->self)->owner, fld::ad_gh_onhook, 487090, G->TRUE_);
	// self.owner.flags = self.owner.flags - (self.owner.flags & ad_FL_ONGROUND);
	t1 = QI(E(E(G->self)->owner)->flags - (float)((int)E(E(G->self)->owner)->flags & (int)G->FL_ONGROUND_));
	QSETF(E(G->self)->owner, fld::flags, 487099, QF(t1));
	// self.dest1 = self.owner.origin;
	v0 = E(E(G->self)->owner)->origin;
	QSETV3(G->self, fld::dest1, 487103, v0);
	// self.dest2 = self.origin;
	QSETV3(G->self, fld::dest2, 487106, E(G->self)->origin);
	// self.enemy = other;
	QSETI(G->self, fld::enemy, 487108, G->other);
	// self.frame = ad_GH_PROJCLOSED;
	QSETF(G->self, fld::frame, 487110, G->VR_ATT_DAGGER_);
	// self.think = ad_GrappleHook_Thinking;
	QSETI(G->self, fld::think, 487112, G->ad_GrappleHook_Thinking);
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 487115, G->time + 0.0500000007f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:604
void ad_W_FireGrapple ()
{
	QCPP_ENTERF(10385, 3);
	float ad_dist, t1, t2;
	glm::vec3 ad_org, ad_dest, ad_dir, ad_dirangles, v0;
	// if (!(self.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(G->self)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_gh_hookout == ad_TRUE) return;
	if (E(G->self)->ad_gh_hookout == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_gh_blockhook > time) return;
	if (E(G->self)->ad_gh_blockhook > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.ad_hookent) {
	if (!E(G->self)->ad_hookent)
	{
		// ad_GrappleHook_Setup();
		qc::ad_GrappleHook_Setup();
		// ad_GrappleHook_Display();
		qc::ad_GrappleHook_Display();
		// ad_GrappleHook_DebugCreate();
		qc::ad_GrappleHook_DebugCreate();
	}
	// makevectors(self.v_angle);
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// ad_org = self.origin + ad_attack_vector(self.ad_hookent.ad_meleeoffset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(E(G->self)->ad_hookent)->ad_meleeoffset);
	// ad_dest = ad_org + (v_forward * (self.ad_hookent.ad_gh_maxdist+128));
	ad_dest = ad_org + (G->v_forward * (E(E(G->self)->ad_hookent)->ad_gh_maxdist + 128.0f));
	// ad_func_ghook_bbox(ad_TRUE);
	qc::ad_func_ghook_bbox(G->TRUE_);
	// traceline(ad_org, ad_dest, ad_FALSE, self);
	QBUILTIN(qb::traceline, ad_org, ad_dest, G->cVR_OffHand, G->self);
	// ad_func_ghook_bbox(ad_FALSE);
	qc::ad_func_ghook_bbox(G->cVR_OffHand);
	// ad_dist = vlen(trace_endpos - ad_org);
	ad_dist = qbi::vlen(G->trace_endpos - ad_org);
	// if (ad_check_skycontent(trace_endpos) || ad_dist > self.ad_hookent.ad_gh_maxdist) {
	t1 = qc::ad_check_skycontent(G->trace_endpos);
	t2 = t1 != 0.0f;
	if (!QI(t2))
	{
		t2 = ad_dist > E(E(G->self)->ad_hookent)->ad_gh_maxdist;
	}
	if (t1 || t2)
	{
		// ad_GrappleHook_MisFire();
		qc::ad_GrappleHook_MisFire();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (trace_ent.ad_classtype == ad_CT_FUNCHOOK) {
	if (E(G->trace_ent)->ad_classtype == G->ad_CT_FUNCHOOK)
	{
		// if (trace_ent.spawnflags & ad_FUNC_GHOOKBLOCK) {
		if ((float)((int)E(G->trace_ent)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// ad_func_ghook_impact(trace_endpos, -v_forward, 1);
			qc::ad_func_ghook_impact(G->trace_endpos, glm::vec3(0.0f, 0.0f, 0.0f) - G->v_forward, 1.0f);
			// ad_func_ghook_trigger(trace_ent, self, ad_GH_FUNCBLOCK);
			qc::ad_func_ghook_trigger(G->trace_ent, G->self, G->TRUE_);
			// ad_GrappleHook_MisFire();
			qc::ad_GrappleHook_MisFire();
			// return;
			QCPP_LEAVE(); return;
		}
		// ad_func_ghook_trigger(trace_ent, self, ad_GH_FUNCUSED);
		qc::ad_func_ghook_trigger(G->trace_ent, G->self, G->VR_ATT_DAGGER_);
		// self.ad_gh_funchook = ad_TRUE;
		QSETF(G->self, fld::ad_gh_funchook, 487197, G->TRUE_);
		// ad_dest = trace_ent.oldorigin;
		ad_dest = E(G->trace_ent)->oldorigin;
		// ad_dirangles = vectoangles(ad_dest - self.origin);
		ad_dirangles = QBUILTINV(qb::vectoangles, ad_dest - E(G->self)->origin);
		// ad_dirangles_x = -ad_dirangles_x;
		ad_dirangles.x = 0.0f - ad_dirangles.x;
		// makevectors(ad_dirangles);
		QBUILTIN(qb::makevectors, ad_dirangles);
		// ad_dir = v_forward * self.ad_hookent.ad_gh_hookspeed;
		ad_dir = G->v_forward * E(E(G->self)->ad_hookent)->ad_gh_hookspeed;
		// else {
		// if (self.ad_gh_funchookonly == ad_TRUE) {
	}
	else
	{
		if (E(G->self)->ad_gh_funchookonly == G->TRUE_)
		{
			// ad_func_ghook_impact(trace_endpos, -v_forward, 1);
			qc::ad_func_ghook_impact(G->trace_endpos, glm::vec3(0.0f, 0.0f, 0.0f) - G->v_forward, 1.0f);
			// ad_func_ghook_trigger(trace_ent, self, ad_GH_FUNCBLOCK);
			qc::ad_func_ghook_trigger(G->trace_ent, G->self, G->TRUE_);
			// ad_GrappleHook_MisFire();
			qc::ad_GrappleHook_MisFire();
			// return;
			QCPP_LEAVE(); return;
		}
		// self.ad_gh_funchook = ad_FALSE;
		QSETF(G->self, fld::ad_gh_funchook, 487225, 0.0f);
		// makevectors(self.v_angle);
		QBUILTIN(qb::makevectors, E(G->self)->v_angle);
		// ad_dest = ad_org + (v_forward * self.ad_hookent.ad_gh_maxdist);
		ad_dest = ad_org + (G->v_forward * E(E(G->self)->ad_hookent)->ad_gh_maxdist);
		// ad_dir = v_forward * self.ad_hookent.ad_gh_hookspeed;
		ad_dir = G->v_forward * E(E(G->self)->ad_hookent)->ad_gh_hookspeed;
		// ad_dirangles = vectoangles(v_forward);
		ad_dirangles = QBUILTINV(qb::vectoangles, G->v_forward);
		// traceline(ad_org, ad_dest, ad_TRUE, self);
	}
	QBUILTIN(qb::traceline, ad_org, ad_dest, G->TRUE_, G->self);
	// self.ad_hookent.dest1 = self.origin;
	QSETV3(E(G->self)->ad_hookent, fld::dest1, 487246, E(G->self)->origin);
	// self.ad_hookent.dest2 = trace_endpos;
	QSETV3(E(G->self)->ad_hookent, fld::dest2, 487249, G->trace_endpos);
	// if (trace_ent.flags & ad_FL_MONSTER) self.ad_gh_hookearly = ad_FALSE;
	if ((float)((int)E(G->trace_ent)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETF(G->self, fld::ad_gh_hookearly, 487255, 0.0f);
	}
	// self.ad_gh_hookout = ad_TRUE;    // Grapple is firing
	QSETF(G->self, fld::ad_gh_hookout, 487257, G->TRUE_);
	// self.ad_gh_onhook = ad_FALSE;    // Still firing forward
	QSETF(G->self, fld::ad_gh_onhook, 487259, 0.0f);
	// self.ad_gh_pullchain = ad_TRUE;   // Pull on client system
	QSETF(G->self, fld::ad_gh_pullchain, 487261, G->TRUE_);
	// self.ad_hookent.ad_pain_finished = -1; // First marker active
	QSETF(E(G->self)->ad_hookent, fld::ad_pain_finished, 487264, -1.0f);
	// self.punchangle_x = -2;
	QSETF(G->self, fld::punchangle_x, 487266, -2.0f);
	// self.ad_hookent.volume = 0.5 + (random() * 0.5);
	t1 = QF(E(G->self)->ad_hookent);
	t2 = qbi::random() * 0.5f;
	QSETF(QI(t1), fld::volume, 487272, 0.5f + t2);
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_GHOOKFIRE, self.ad_hookent.volume, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, G->ad_SOUND_GHOOKFIRE, E(E(G->self)->ad_hookent)->volume, G->TRUE_);
	// self.ad_hookent.movetype = ad_MOVETYPE_FLYMISSILE;
	QSETF(E(G->self)->ad_hookent, fld::movetype, 487282, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// self.ad_hookent.solid = ad_SOLID_BBOX;
	QSETF(E(G->self)->ad_hookent, fld::solid, 487285, G->VR_ATT_DAGGER_);
	// setmodel(self.ad_hookent, self.ad_hookent.mdl);
	QBUILTIN(qb::setmodel, QF(E(G->self)->ad_hookent), QF(E(E(G->self)->ad_hookent)->mdl));
	// setsize (self.ad_hookent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, QF(E(G->self)->ad_hookent), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_hookent.frame = ad_GH_PROJFLYING;
	QSETF(E(G->self)->ad_hookent, fld::frame, 487296, G->TRUE_);
	// setorigin(self.ad_hookent, ad_org);
	QBUILTIN(qb::setorigin, QF(E(G->self)->ad_hookent), ad_org);
	// self.ad_hookent.velocity = ad_dir;
	QSETV3(E(G->self)->ad_hookent, fld::velocity, 487302, ad_dir);
	// self.ad_hookent.angles = ad_dirangles;
	QSETV3(E(G->self)->ad_hookent, fld::angles, 487305, ad_dirangles);
	// self.ad_hookent.flags = 0;
	QSETF(E(G->self)->ad_hookent, fld::flags, 487308, 0.0f);
	// self.ad_hookent.touch = ad_GrappleHook_Touch;
	QSETI(E(G->self)->ad_hookent, fld::touch, 487311, G->ad_GrappleHook_Touch);
	// self.ad_hookent.nextthink = time + self.ad_hookent.ad_gh_timetravel;
	QSETF(E(G->self)->ad_hookent, fld::nextthink, 487317, G->time + E(E(G->self)->ad_hookent)->ad_gh_timetravel);
	// self.ad_hookent.think = ad_GrappleHook_ResetNoParm;
	QSETI(E(G->self)->ad_hookent, fld::think, 487320, G->ad_GrappleHook_ResetNoParm);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:762
void ad_GrappleHook_Client ()
{
	QCPP_ENTERF(10386, 3);
	float ad_chainlen, ad_boostlen, ad_fixedlen, ad_boostperc, ad_rightang, ad_f1, ad_f2, t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t2 = I(86476); // (read before written on a path: the VM's slot)
	glm::vec3 ad_playervec, ad_chainvec, ad_chainnorm, ad_newvel, ad_boostforvec, ad_boostupvec, ad_boostsidevec, v0, v1;
	// if (!(self.ad_moditems & ad_IT_UPGRADE_GHOOK)) return;
	if (!QI((float)((int)E(G->self)->ad_moditems & (int)G->VR_HANDGUARD_MAIN_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_hookent.ad_classtype != ad_CT_GHOOKPROJ) return;
	if (E(E(G->self)->ad_hookent)->ad_classtype != G->ad_MONAI_CHARGEDGARDQ2)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.health < 1) { ad_GrappleHook_Reset(self.ad_hookent); return;}
	if (E(G->self)->health < 1.0f)
	{
		qc::ad_GrappleHook_Reset(QI(QF(E(G->self)->ad_hookent)));
		QCPP_LEAVE(); return;
	}
	// if (self.weapon != ad_IT_AXE) { ad_GrappleHook_Reset(self.ad_hookent); return; }
	if (E(G->self)->weapon != G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		qc::ad_GrappleHook_Reset(QI(QF(E(G->self)->ad_hookent)));
		QCPP_LEAVE(); return;
	}
	// ad_GrappleHook_Distance();
	qc::ad_GrappleHook_Distance();
	// if(self.ad_gh_debugmove > 0 && self.ad_hookent.ad_pain_finished < time) {
	t0 = E(G->self)->ad_gh_debugmove > 0.0f;
	if (QI(t0))
	{
		t1 = QI(E(E(G->self)->ad_hookent)->ad_pain_finished < G->time);
	}
	if (t0 && QF(t1))
	{
		// if (self.ad_gh_hookout == ad_TRUE || self.ad_gh_debugafter > 0) {
		t0 = E(G->self)->ad_gh_hookout == G->TRUE_;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_gh_debugafter > 0.0f);
		}
		if (t0 || QF(t1))
		{
			// if (self.ad_hookent.ad_pain_finished < 0) ad_GrappleHook_DebugUpdate(ad_GHC_DEBUGSTART);
			if (E(E(G->self)->ad_hookent)->ad_pain_finished < 0.0f)
			{
				qc::ad_GrappleHook_DebugUpdate(G->AID_LAVA_NAILS_);
				// else if (self.ad_gh_debugafter > 0) ad_GrappleHook_DebugUpdate(ad_GHC_DEBUGLETGO);
			}
			else if (E(G->self)->ad_gh_debugafter > 0.0f)
			{
				qc::ad_GrappleHook_DebugUpdate(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// else if (self.ad_gh_hookdist <= self.ad_hookent.ad_gh_mindist) ad_GrappleHook_DebugUpdate(ad_GHC_DEBUGCLOSE);
			}
			else if (E(G->self)->ad_gh_hookdist <= E(E(G->self)->ad_hookent)->ad_gh_mindist)
			{
				qc::ad_GrappleHook_DebugUpdate(G->TRUE_);
				// else ad_GrappleHook_DebugUpdate(ad_GHC_DEBUGCHAIN);
			}
			else
			{
				qc::ad_GrappleHook_DebugUpdate(G->VR_ATT_DAGGER_);
				// self.ad_hookent.ad_pain_finished = time + ad_GHC_DEBUGTIMER;
			}
			t2 = QCPP_ADDRESS(E(G->self)->ad_hookent, fld::ad_pain_finished, 487385);
			QCPP_STOREP(t2, QI(G->time + G->VR_MELEE_FREE_GRIP_));
			// if (self.ad_gh_debugafter > 0) self.ad_gh_debugafter = self.ad_gh_debugafter - 1;
			if (E(G->self)->ad_gh_debugafter > 0.0f)
			{
				QSETF(G->self, fld::ad_gh_debugafter, 487392, E(G->self)->ad_gh_debugafter - 1.0f);
			}
			// if ( (self.ad_gh_onhook == ad_TRUE && self.button2) ||
		}
	}
	t1 = QI(E(G->self)->button2);
	t0 = (E(G->self)->ad_gh_onhook == G->TRUE_) && QF(t1);
	if (!QI(t0))
	{
		// (self.ad_gh_onhook == ad_FALSE && self.ad_gh_hookearly > 0 && self.button2) ) {
		t1 = QI(E(G->self)->ad_gh_onhook == G->cVR_OffHand);
		if (t1)
		{
			t2 = QI(E(G->self)->ad_gh_hookearly > 0.0f);
		}
		t1 = QI(QF(t1) && QF(t2));
		t2 = QI(E(G->self)->button2);
		t1 = QI(QF(t1) && QF(t2));
	}
	if (t0 || QF(t1))
	{
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// self.velocity = self.velocity + ad_attack_vector(self.ad_hookent.ad_gh_jumpchain);
		v0 = E(G->self)->velocity;
		v0 = v0 + qc::ad_attack_vector(E(E(G->self)->ad_hookent)->ad_gh_jumpchain);
		QSETV3(G->self, fld::velocity, 487416, v0);
		// self.button2 = 0;
		QSETF(G->self, fld::button2, 487418, 0.0f);
		// sound (self, ad_CHAN_BODY, ad_SOUND_PLAYER_JUMP, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->ad_SOUND_PLAYER_JUMP, 1.0f, G->TRUE_);
		// self.ad_gh_blockhook = time + ad_GHC_TIMEOUT;
		QSETF(G->self, fld::ad_gh_blockhook, 487427, G->time + G->VR_SLAP_RADIAL_);
		// if (self.ad_moditems & ad_IT_ARTJUMPBOOTS) self.ad_jumpboots_onground = ad_TRUE;
		if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f)
		{
			QSETF(G->self, fld::ad_jumpboots_onground, 487433, G->TRUE_);
		}
		// ad_GrappleHook_Reset(self.ad_hookent); return;
		qc::ad_GrappleHook_Reset(QI(QF(E(G->self)->ad_hookent)));
		QCPP_LEAVE(); return;
	}
	// if (self.ad_gh_hookout == ad_FALSE) return;
	if (E(G->self)->ad_gh_hookout == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// if ( (self.ad_gh_onhook == ad_FALSE && self.ad_gh_hookearly == ad_FALSE) ||
	t0 = E(G->self)->ad_gh_onhook == G->cVR_OffHand;
	if (QI(t0))
	{
		t1 = QI(E(G->self)->ad_gh_hookearly == G->cVR_OffHand);
	}
	t0 = t0 && QF(t1);
	if (!QI(t0))
	{
		// (self.ad_gh_onhook == ad_FALSE && self.ad_gh_hookearly > 0 && self.ad_gh_hookdist < self.ad_gh_hookearly) ) {
		t1 = QI(E(G->self)->ad_gh_onhook == G->cVR_OffHand);
		if (t1)
		{
			t2 = QI(E(G->self)->ad_gh_hookearly > 0.0f);
		}
		t1 = QI(QF(t1) && QF(t2));
		if (t1)
		{
			t2 = QI(E(G->self)->ad_gh_hookdist < E(G->self)->ad_gh_hookearly);
		}
		t1 = QI(QF(t1) && QF(t2));
	}
	if (t0 || QF(t1))
	{
		// ad_GrappleHook_Beam(self.ad_hookent, self);
		qc::ad_GrappleHook_Beam(QI(QF(E(G->self)->ad_hookent)), G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_gh_onhook == ad_TRUE) {
	if (E(G->self)->ad_gh_onhook == G->TRUE_)
	{
		// if (!self.button0 && self.ad_gh_hookstyle == ad_GNC_HOOKTRICK) {
		t0 = !E(G->self)->button0;
		if (QI(t0))
		{
			t1 = QI(E(G->self)->ad_gh_hookstyle == G->VR_ATT_DAGGER_);
		}
		if (t0 && QF(t1))
		{
			// ad_GrappleHook_Reset(self.ad_hookent);
			qc::ad_GrappleHook_Reset(QI(QF(E(G->self)->ad_hookent)));
			// return;
			QCPP_LEAVE(); return;
		}
		// else if (!self.button0 || self.teleport_time > time) {
		t0 = !E(G->self)->button0;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->teleport_time > G->time);
		}
		if (t0 || QF(t1))
		{
			// ad_GrappleHook_Reset(self.ad_hookent);
			qc::ad_GrappleHook_Reset(QI(QF(E(G->self)->ad_hookent)));
			// return;
			QCPP_LEAVE(); return;
		}
		// if (self.ad_gh_pullchain == ad_TRUE) {
	}
	if (E(G->self)->ad_gh_pullchain == G->TRUE_)
	{
		// if (self.ad_gh_hookstyle == ad_GNC_HOOKLINE) {
		if (E(G->self)->ad_gh_hookstyle == G->cVR_OffHand)
		{
			// makevectors(self.v_angle);
			QBUILTIN(qb::makevectors, E(G->self)->v_angle);
			// ad_playervec = self.origin + ad_attack_vector(self.ad_hookent.ad_gh_linechain);
			v0 = E(G->self)->origin;
			ad_playervec = v0 + qc::ad_attack_vector(E(E(G->self)->ad_hookent)->ad_gh_linechain);
			// ad_chainvec = self.ad_hookent.origin - ad_playervec;
			ad_chainvec = E(E(G->self)->ad_hookent)->origin - ad_playervec;
			// ad_chainlen = vlen(ad_chainvec);
			ad_chainlen = qbi::vlen(ad_chainvec);
			// ad_chainnorm = normalize(ad_chainvec);
			ad_chainnorm = qbi::normalize(ad_chainvec);
			// if (ad_chainlen <= self.ad_hookent.ad_gh_mindist) {
			if (ad_chainlen <= E(E(G->self)->ad_hookent)->ad_gh_mindist)
			{
				// if (self.ad_gh_funchook == ad_TRUE) ad_newvel = self.velocity;
				if (E(G->self)->ad_gh_funchook == G->TRUE_)
				{
					ad_newvel = E(G->self)->velocity;
					// else ad_newvel = ad_chainnorm * (ad_chainlen * (self.ad_hookent.ad_gh_mindist*0.1));
				}
				else
				{
					ad_newvel = ad_chainnorm * (ad_chainlen * (E(E(G->self)->ad_hookent)->ad_gh_mindist * 0.100000001f));
					// else ad_newvel = ad_chainnorm * self.ad_hookent.ad_gh_pullspeed;
				}
			}
			else
			{
				ad_newvel = ad_chainnorm * E(E(G->self)->ad_hookent)->ad_gh_pullspeed;
				// self.velocity = ad_newvel;
			}
			QSETV3(G->self, fld::velocity, 487529, ad_newvel);
			// else if (self.ad_gh_hookstyle == ad_GNC_HOOKBOOST) {
		}
		else if (E(G->self)->ad_gh_hookstyle == G->TRUE_)
		{
			// ad_chainlen = vlen(self.ad_hookent.dest1 - self.ad_hookent.dest2);
			v0 = E(E(G->self)->ad_hookent)->dest1;
			ad_chainlen = qbi::vlen(v0 - E(E(G->self)->ad_hookent)->dest2);
			// ad_boostlen = vlen(self.ad_hookent.dest1 - self.origin);
			ad_boostlen = qbi::vlen(E(E(G->self)->ad_hookent)->dest1 - E(G->self)->origin);
			// ad_chainnorm = normalize(self.ad_hookent.origin - self.origin);
			ad_chainnorm = qbi::normalize(E(E(G->self)->ad_hookent)->origin - E(G->self)->origin);
			// ad_boostperc = ad_boostlen / ad_chainlen;
			ad_boostperc = ad_boostlen / ad_chainlen;
			// makevectors(self.angles);
			QBUILTIN(qb::makevectors, E(G->self)->angles);
			// ad_boostforvec = v_forward * ( (1-ad_boostperc) * self.ad_hookent.ad_gh_boostchain_x);
			ad_boostforvec = G->v_forward * ((1.0f - ad_boostperc) * E(E(G->self)->ad_hookent)->ad_gh_boostchain.x);
			// ad_boostupvec = v_up * (ad_boostperc * self.ad_hookent.ad_gh_boostchain_z);
			ad_boostupvec = G->v_up * (ad_boostperc * E(E(G->self)->ad_hookent)->ad_gh_boostchain.z);
			// if (self.v_angle_x > 0) ad_boostupvec = -ad_boostupvec;
			if (E(G->self)->v_angle.x > 0.0f)
			{
				ad_boostupvec = glm::vec3(0.0f, 0.0f, 0.0f) - ad_boostupvec;
			}
			// ad_newvel = ad_chainnorm * self.ad_hookent.ad_gh_pullspeed;
			ad_newvel = ad_chainnorm * E(E(G->self)->ad_hookent)->ad_gh_pullspeed;
			// ad_rightang = ad_targangle(self, self.ad_hookent, 180, ad_FALSE);
			ad_rightang = qc::ad_targangle(G->self, QI(QF(E(G->self)->ad_hookent)), 180.0f, G->cVR_OffHand);
			// if (ad_rightang < (180-ad_GHC_SIDEANGLE) || ad_rightang > (180+ad_GHC_SIDEANGLE) ) {
			if ((ad_rightang < 160.0f) || (ad_rightang > 200.0f))
			{
				// ad_boostsidevec = v_right * ((1-ad_boostperc) * self.ad_hookent.ad_gh_boostchain_y);
				ad_boostsidevec = G->v_right * ((1.0f - ad_boostperc) * E(E(G->self)->ad_hookent)->ad_gh_boostchain.y);
				// if (ad_rightang > 180) ad_boostsidevec = -ad_boostsidevec; // reversed
				if (ad_rightang > 180.0f)
				{
					ad_boostsidevec = glm::vec3(0.0f, 0.0f, 0.0f) - ad_boostsidevec;
				}
				// ad_newvel = ad_chainnorm * (self.ad_hookent.ad_gh_pullspeed * (0.25 + (ad_boostperc*0.75)));
				ad_newvel = ad_chainnorm * (E(E(G->self)->ad_hookent)->ad_gh_pullspeed * (0.25f + (ad_boostperc * 0.75f)));
				// else ad_boostsidevec = '0 0 0';
			}
			else
			{
				ad_boostsidevec = glm::vec3(0.0f, 0.0f, 0.0f);
				// if (self.ad_gh_hookdist <= self.ad_hookent.ad_gh_mindist) {
			}
			if (E(G->self)->ad_gh_hookdist <= E(E(G->self)->ad_hookent)->ad_gh_mindist)
			{
				// if (self.ad_gh_funchook == ad_TRUE) ad_newvel = self.velocity;
				if (E(G->self)->ad_gh_funchook == G->TRUE_)
				{
					ad_newvel = E(G->self)->velocity;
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
			QSETV3(G->self, fld::velocity, 487615, ad_newvel);
			// else if (self.ad_gh_hookstyle == ad_GNC_HOOKTRICK) {
		}
		else if (E(G->self)->ad_gh_hookstyle == G->VR_ATT_DAGGER_)
		{
			// ad_chainvec = self.ad_hookent.origin - self.origin;
			ad_chainvec = E(E(G->self)->ad_hookent)->origin - E(G->self)->origin;
			// ad_chainlen = vlen(ad_chainvec);
			ad_chainlen = qbi::vlen(ad_chainvec);
			// ad_chainnorm = normalize(ad_chainvec);
			ad_chainnorm = qbi::normalize(ad_chainvec);
			// ad_fixedlen = ad_chainlen;
			ad_fixedlen = ad_chainlen;
			// if (ad_chainlen == ad_fixedlen) {
			if (ad_chainlen == ad_fixedlen)
			{
				// ad_playervec = ad_chainvec * ((self.velocity * ad_chainvec) / (ad_chainvec * ad_chainvec));
				ad_playervec = ad_chainvec * (qdot(E(G->self)->velocity, ad_chainvec) / qdot(ad_chainvec, ad_chainvec));
				// ad_f2 = (ad_chainlen - ad_fixedlen) * 5;
				ad_f2 = (ad_chainlen - ad_fixedlen) * 5.0f;
				// if ((self.velocity * ad_chainvec) < 0) {
				if (qdot(E(G->self)->velocity, ad_chainvec) < 0.0f)
				{
					// if (ad_chainlen > ad_fixedlen + 25) {
					if (ad_chainlen > (ad_fixedlen + 25.0f))
					{
						// self.velocity = self.velocity - ad_playervec;
						QSETV3(G->self, fld::velocity, 487650, E(G->self)->velocity - ad_playervec);
					}
					// ad_f1 = ad_f2;
					ad_f1 = ad_f2;
					// else { // if player's velocity heading is towards the hook
					// if (vlen(ad_playervec) < ad_f2) ad_f1 = ad_f2 - vlen(ad_playervec);
				}
				else
				{
					t0 = qbi::vlen(ad_playervec) < ad_f2;
					if (QI(t0))
					{
						ad_f1 = ad_f2 - qbi::vlen(ad_playervec);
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
			v0 = E(G->self)->velocity;
			v1 = qbi::normalize(ad_chainvec) * ad_f1;
			QSETV3(G->self, fld::velocity, 487670, v0 + v1);
		}
		// if (self.ad_gh_hookdist > self.ad_hookent.ad_gh_minbeam)
	}
	if (E(G->self)->ad_gh_hookdist > E(E(G->self)->ad_hookent)->ad_gh_minbeam)
	{
		// ad_GrappleHook_Beam(self.ad_hookent, self);
		qc::ad_GrappleHook_Beam(QI(QF(E(G->self)->ad_hookent)), G->self);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:1002
void ad_func_ghook_impact (glm::vec3 ad_org, glm::vec3 ad_dir, float ad_part_qty)
{
	QCPP_ENTERF(10387, 2);
	float ad_loop_count, ad_part_col, t0;
	// ad_loop_count = 0; ad_part_col = 4;
	ad_loop_count = 0.0f;
	ad_part_col = 4.0f;
	// while(ad_loop_count < 4) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_loop_count < 4.0f)) break;
		// particle (ad_org, ad_dir, ad_part_col + rint(random()*7), ad_part_qty);
		t0 = ad_part_col + qbi::rint(qbi::random() * 7.0f);
		QBUILTIN(qb::particle, ad_org, ad_dir, t0, ad_part_qty);
		// ad_loop_count = ad_loop_count + 1;
		ad_loop_count = ad_loop_count + 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:1014
float ad_func_ghook_count ()
{
	QCPP_ENTERF(10388, 5);
	float ad_hookcount;
	int ad_funcent;
	// ad_hookcount = 0;
	ad_hookcount = 0.0f;
	// ad_funcent = find(world, ad_gh_searchstr, ad_GHC_SEARCHSTR);
	ad_funcent = QBUILTINI(qb::find, G->world, fld::ad_gh_searchstr, G->ad_GHC_SEARCHSTR);
	// while (ad_funcent) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_funcent) break;
		// if (ad_funcent.ad_classtype == ad_CT_FUNCHOOK)
		if (E(ad_funcent)->ad_classtype == G->ad_CT_FUNCHOOK)
		{
			// ad_hookcount = ad_hookcount + 1;
			ad_hookcount = ad_hookcount + 1.0f;
		}
		// ad_funcent = find(ad_funcent, ad_gh_searchstr, ad_GHC_SEARCHSTR);
		ad_funcent = QBUILTINI(qb::find, ad_funcent, fld::ad_gh_searchstr, G->ad_GHC_SEARCHSTR);
	}
	// }
	// return ad_hookcount;
	return QRET(ad_hookcount);
}

// ad/ad_client_ghook.qc:1033
void ad_func_ghook_bbox (float ad_switchbbox)
{
	QCPP_ENTERF(10389, 4);
	int ad_funcent;
	// ad_funcent = find(world, ad_gh_searchstr, ad_GHC_SEARCHSTR);
	ad_funcent = QBUILTINI(qb::find, G->world, fld::ad_gh_searchstr, G->ad_GHC_SEARCHSTR);
	// while (ad_funcent) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_funcent) break;
		// if (ad_funcent.ad_classtype == ad_CT_FUNCHOOK) {
		if (E(ad_funcent)->ad_classtype == G->ad_CT_FUNCHOOK)
		{
			// if (ad_funcent.ad_estate & ad_ESTATE_ON) {
			if ((float)((int)E(ad_funcent)->ad_estate & (int)G->TRUE_) != 0.0f)
			{
				// if (!(ad_funcent.spawnflags & ad_FUNC_GHOOKSOLID)) {
				if (!QI((float)((int)E(ad_funcent)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)))
				{
					// if (ad_switchbbox) {
					if (ad_switchbbox != 0.0f)
					{
						// ad_funcent.solid = ad_SOLID_BBOX;
						QSETF(ad_funcent, fld::solid, 487733, G->VR_ATT_DAGGER_);
						// setsize (ad_funcent, ad_funcent.ad_bbmins, ad_funcent.ad_bbmaxs);
						QBUILTIN(qb::setsize, ad_funcent, E(ad_funcent)->ad_bbmins, E(ad_funcent)->ad_bbmaxs);
						// else {
						// ad_funcent.solid = ad_SOLID_NOT;
					}
					else
					{
						QSETF(ad_funcent, fld::solid, 487740, 0.0f);
						// if (!(ad_funcent.spawnflags & ad_FUNC_GHOOKDISPLAY))
						if (!QI((float)((int)E(ad_funcent)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
						{
							// setsize (ad_funcent, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
							QBUILTIN(qb::setsize, ad_funcent, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
						}
						// ad_funcent = find(ad_funcent, ad_gh_searchstr, ad_GHC_SEARCHSTR);
					}
				}
			}
		}
		ad_funcent = QBUILTINI(qb::find, ad_funcent, fld::ad_gh_searchstr, G->ad_GHC_SEARCHSTR);
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:1065
void ad_func_ghook_trigger (int ad_targ, int ad_cltarg, float ad_trigtype)
{
	QCPP_ENTERF(10390, 3);
	// if (ad_targ.ad_classtype != ad_CT_FUNCHOOK) return;
	if (E(ad_targ)->ad_classtype != G->ad_CT_FUNCHOOK)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.ad_attack_finished > time) return;
	if (E(ad_targ)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (!(ad_cltarg.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(ad_cltarg)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_trigtype == ad_GH_FUNCUSED) {
	if (ad_trigtype == G->VR_ATT_DAGGER_)
	{
		// if (ad_targ.noise != "" && ad_targ.ad_sound_emitter)
		if (QCPP_SNE(E(ad_targ)->noise, QSTR(53425, "")) && QF(E(ad_targ)->ad_sound_emitter))
		{
			// sound(ad_targ.ad_sound_emitter, ad_CHAN_VOICE, ad_targ.noise, ad_targ.volume, ad_ATTN_NORM);
			qc::sound(QI(QF(E(ad_targ)->ad_sound_emitter)), G->VR_ATT_DAGGER_, QI(QF(E(ad_targ)->noise)), E(ad_targ)->volume, G->TRUE_);
		}
		// if (ad_targ.message != "") ad_centerprint(ad_cltarg, ad_targ.message);
		if (QI(QCPP_SNE(E(ad_targ)->message, QSTR(53425, ""))))
		{
			qc::ad_centerprint(ad_cltarg, QI(QF(E(ad_targ)->message)));
		}
		// else if (ad_trigtype == ad_GH_FUNCBLOCK) {
	}
	else if (ad_trigtype == G->TRUE_)
	{
		// if (ad_targ.noise2 != "" && ad_targ.ad_sound_emitter)
		if (QCPP_SNE(E(ad_targ)->noise2, QSTR(53425, "")) && QF(E(ad_targ)->ad_sound_emitter))
		{
			// sound(ad_targ.ad_sound_emitter, ad_CHAN_VOICE, ad_targ.noise2, ad_targ.volume, ad_ATTN_NORM);
			qc::sound(QI(QF(E(ad_targ)->ad_sound_emitter)), G->VR_ATT_DAGGER_, QI(QF(E(ad_targ)->noise2)), E(ad_targ)->volume, G->TRUE_);
		}
		// if (ad_targ.ad_message2 != "") ad_centerprint(ad_cltarg, ad_targ.ad_message2);
		if (QI(QCPP_SNE(E(ad_targ)->ad_message2, QSTR(53425, ""))))
		{
			qc::ad_centerprint(ad_cltarg, QI(QF(E(ad_targ)->ad_message2)));
		}
		// else return;
	}
	else
	{
		QCPP_LEAVE(); return;
		// if (ad_targ.wait < 0) ad_targ.ad_attack_finished = ad_LARGE_TIMER;
	}
	if (E(ad_targ)->wait < 0.0f)
	{
		QSETF(ad_targ, fld::ad_attack_finished, 487812, G->ad_LARGE_TIMER);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_targ.ad_attack_finished = time + ad_targ.wait;
	QSETF(ad_targ, fld::ad_attack_finished, 487817, G->time + E(ad_targ)->wait);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:1095
void ad_func_ghook_touch ()
{
	QCPP_ENTERF(10391, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (other.takedamage == ad_DAMAGE_NO) return;
	if (E(G->other)->takedamage == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_pain_finished < time) {
	if (E(G->self)->ad_pain_finished < G->time)
	{
		// if (self.noise1 != "" && self.ad_invincible_finished < time && self.ad_sound_emitter) {
		t0 = QCPP_SNE(E(G->self)->noise1, QSTR(53425, ""));
		if (QI(t0))
		{
			t1 = E(G->self)->ad_invincible_finished < G->time;
		}
		t0 = t0 && t1;
		if (t0 && QF(E(G->self)->ad_sound_emitter))
		{
			// sound(self.ad_sound_emitter, ad_CHAN_VOICE, self.noise1, self.volume, ad_ATTN_NORM);
			qc::sound(QI(QF(E(G->self)->ad_sound_emitter)), G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise1)), E(G->self)->volume, G->TRUE_);
			// self.ad_invincible_finished = time + self.waitmin;
			QSETF(G->self, fld::ad_invincible_finished, 487849, G->time + E(G->self)->waitmin);
		}
		// ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
		qc::ad_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, G->TRUE_);
		// self.ad_pain_finished = time + 0.1;
		QSETF(G->self, fld::ad_pain_finished, 487858, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:1111
void ad_func_ghook_think ()
{
	QCPP_ENTERF(10392, 3);
	float t0, t1, t2;
	// if (self.ad_estate == ad_ESTATE_BLOCK) return;
	if (E(G->self)->ad_estate == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		QCPP_LEAVE(); return;
	}
	// self.alpha = self.height*0.8 + (self.alpha * (random()*0.4));
	t0 = E(G->self)->height * 0.800000012f;
	t1 = E(G->self)->alpha;
	t2 = qbi::random() * 0.400000006f;
	t0 = t0 + (t1 * t2);
	QSETF(G->self, fld::alpha, 487872, t0);
	// if (self.spawnflags & ad_FUNC_GHOOKSOLID) self.nextthink = self.ltime + 0.05;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::nextthink, 487880, E(G->self)->ltime + 0.0500000007f);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 487884, G->time + 0.0500000007f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:1122
void ad_func_ghook_setup ()
{
	QCPP_ENTERF(10393, 1);
	glm::vec3 v0;
	// if (ad_check_nightmare() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_nightmare();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_check_coop() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_check_coop();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_target2 != "")
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		// self.ad_movetarget = find(world, targetname, self.ad_target2);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_target2));
		QSETI(G->self, fld::ad_movetarget, 487902, I(OFS_RETURN));
	}
	// if (!self.ad_movetarget) self.ad_movetarget = self;
	if (!E(G->self)->ad_movetarget)
	{
		QSETI(G->self, fld::ad_movetarget, 487906, G->self);
	}
	// if (self.ad_movetarget.ad_classtype != ad_CT_FUNCHOOK) {
	if (E(E(G->self)->ad_movetarget)->ad_classtype != G->ad_CT_FUNCHOOK)
	{
		// if (self.ad_movetarget.ad_bsporigin)
		if (E(E(G->self)->ad_movetarget)->ad_bsporigin != 0.0f)
		{
			// self.oldorigin = ad_bmodel_origin(self.ad_movetarget);
			QSETV(OFS_RETURN, qc::ad_bmodel_origin(QI(QF(E(G->self)->ad_movetarget))));
			QSETV3(G->self, fld::oldorigin, 487918, QV(OFS_RETURN));
			// else self.oldorigin = self.ad_movetarget.origin;
		}
		else
		{
			v0 = E(E(G->self)->ad_movetarget)->origin;
			QSETV3(G->self, fld::oldorigin, 487923, v0);
			// if (self.spawnflags & ad_FUNC_GHOOKALPHA) {
		}
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.think = ad_func_ghook_think;
		QSETI(G->self, fld::think, 487929, G->ad_func_ghook_think);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 487932, G->time + 0.100000001f);
	}
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:1149
void ad_func_ghook_on ()
{
	QCPP_ENTERF(10394, 12);
	float t0;
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_ENT_STARTOFF);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	QSETF(G->self, fld::spawnflags, 487939, t0);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 487941, G->TRUE_);
	// if (self.spawnflags & ad_FUNC_GHOOKSOLID) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.movetype = ad_MOVETYPE_PUSH;
		QSETF(G->self, fld::movetype, 487947, G->AID_PLASMA_);
		// self.solid = ad_SOLID_BSP;
		QSETF(G->self, fld::solid, 487949, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else {
		// self.movetype = ad_MOVETYPE_NONE;
	}
	else
	{
		QSETF(G->self, fld::movetype, 487952, 0.0f);
		// self.solid = ad_SOLID_NOT;
		QSETF(G->self, fld::solid, 487954, 0.0f);
		// if (self.spawnflags & ad_FUNC_GHOOKDISPLAY) {
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// setmodel (self, self.mdl);
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
		// if (self.spawnflags & ad_FUNC_GHOOKSOLID)
		if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
			QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
		}
		// if (self.spawnflags & ad_FUNC_GHOOKALPHA) {
		if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// self.think = ad_func_ghook_think;
			QSETI(G->self, fld::think, 487975, G->ad_func_ghook_think);
			// self.nextthink = time + 0.1;
			QSETF(G->self, fld::nextthink, 487978, G->time + 0.100000001f);
			// self.ltime = time;
			QSETF(G->self, fld::ltime, 487980, G->time);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:1187
void ad_func_ghook_off ()
{
	QCPP_ENTERF(10395, 9);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 487983, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 487985, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 487987, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_ghook.qc:1197
void ad_func_grapplehook ()
{
	QCPP_ENTERF(10396, 1);
	float t0;
	int t1;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_classtype = ad_CT_FUNCHOOK;
	QSETF(G->self, fld::ad_classtype, 487997, G->ad_CT_FUNCHOOK);
	// self.ad_gh_searchstr = ad_GHC_SEARCHSTR;
	QSETI(G->self, fld::ad_gh_searchstr, 487999, G->ad_GHC_SEARCHSTR);
	// self.ad_bsporigin = ad_TRUE;  // bmodel origin 0,0,0
	QSETF(G->self, fld::ad_bsporigin, 488001, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 488003, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 488005, 0.0f);
	// self.mdl = self.model;  // Save model for later
	t1 = QCPP_ADDRESS(G->self, fld::mdl, 488008);
	QCPP_STOREP(t1, E(G->self)->model);
	// setmodel (self, self.mdl); // set size and link into world
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// self.ad_bbmins = self.mins; // Save bmodel bounds for later
	QSETV3(G->self, fld::ad_bbmins, 488014, E(G->self)->mins);
	// self.ad_bbmaxs = self.maxs;
	QSETV3(G->self, fld::ad_bbmaxs, 488017, E(G->self)->maxs);
	// self.modelindex = 0;
	QSETF(G->self, fld::modelindex, 488019, 0.0f);
	// self.model = "";   // hide bmodel surface
	QSETI(G->self, fld::model, 488021, QSTR(53425, ""));
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.oldorigin = ad_bmodel_origin(self);
	QSETV(OFS_RETURN, qc::ad_bmodel_origin(G->self));
	QSETV3(G->self, fld::oldorigin, 488029, QV(OFS_RETURN));
	// self.takedamage = ad_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 488031, 0.0f);
	// if (self.wait == 0) self.wait = 1;
	if (E(G->self)->wait == 0.0f)
	{
		QSETF(G->self, fld::wait, 488036, 1.0f);
	}
	// if (self.waitmin <= 0) self.waitmin = 1;
	if (E(G->self)->waitmin <= 0.0f)
	{
		QSETF(G->self, fld::waitmin, 488041, 1.0f);
	}
	// ad_trigger_bmodel_sounds();
	qc::ad_trigger_bmodel_sounds();
	// ad_trigger_bmodel_volume(1);
	qc::ad_trigger_bmodel_volume(1.0f);
	// if (self.noise != "") precache_sound(self.noise);
	if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	}
	// if (self.noise1 != "") precache_sound(self.noise1);
	if (QI(QCPP_SNE(E(G->self)->noise1, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	}
	// if (self.noise2 != "") precache_sound(self.noise2);
	if (QI(QCPP_SNE(E(G->self)->noise2, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	}
	// if (self.noise != "" || self.noise1 != "" || self.noise2 != "") {
	t0 = QCPP_SNE(E(G->self)->noise, QSTR(53425, ""));
	if (!QI(t0))
	{
		t1 = QI(QCPP_SNE(E(G->self)->noise1, QSTR(53425, "")));
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		t1 = QI(QCPP_SNE(E(G->self)->noise2, QSTR(53425, "")));
	}
	if (t0 || QF(t1))
	{
		// self.ad_sound_emitter = spawn();
		QBUILTIN(qb::spawn);
		QSETI(G->self, fld::ad_sound_emitter, 488073, I(OFS_RETURN));
		// setorigin(self.ad_sound_emitter, self.oldorigin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_sound_emitter), E(G->self)->oldorigin);
		// self.ad_sound_emitter.ad_classtype = ad_CT_SOUNDEMITTER;
		QSETF(E(G->self)->ad_sound_emitter, fld::ad_classtype, 488079, G->VR_THROW_MISSILE_SPEED_);
	}
	// if (self.spawnflags & ad_FUNC_GHOOKALPHA) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (!self.alpha) self.alpha = 0.5; // Default transparent
		if (!QI(E(G->self)->alpha))
		{
			QSETF(G->self, fld::alpha, 488087, 0.5f);
		}
		// self.height = self.alpha;   // Used for think function
		QSETF(G->self, fld::height, 488090, E(G->self)->alpha);
		// self.spawnflags = self.spawnflags | ad_FUNC_GHOOKDISPLAY;
		QSETF(G->self, fld::spawnflags, 488094, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	}
	// if (self.dmg > 0) {
	if (E(G->self)->dmg > 0.0f)
	{
		// self.touch = ad_func_ghook_touch;
		QSETI(G->self, fld::touch, 488099, G->ad_func_ghook_touch);
		// self.spawnflags = self.spawnflags | ad_FUNC_GHOOKSOLID;
		QSETF(G->self, fld::spawnflags, 488103, (float)((int)E(G->self)->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 488108, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_func_ghook_on;
	QSETI(G->self, fld::ad_estate_on, 488110, G->ad_func_ghook_on);
	// self.ad_estate_off = ad_func_ghook_off;
	QSETI(G->self, fld::ad_estate_off, 488112, G->ad_func_ghook_off);
	// if (self.spawnflags & ad_ENT_STARTOFF) ad_entity_state_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::ad_entity_state_off();
		// else ad_entity_state_on();
	}
	else
	{
		qc::ad_entity_state_on();
		// self.think = ad_func_ghook_setup;
	}
	QSETI(G->self, fld::think, 488121, G->ad_func_ghook_setup);
	// self.nextthink = time + 0.2 + (random()*0.3);
	t0 = G->time + 0.200000003f;
	t1 = QI(qbi::random() * 0.300000012f);
	t0 = t0 + QF(t1);
	QSETF(G->self, fld::nextthink, 488127, t0);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_GrappleHook_Distance ()
{
	float *const qg = qcvm->globals;
	qc::ad_GrappleHook_Distance ();
	QCPP_DONEG();
}
void ad_GrappleHook_MisFire ()
{
	float *const qg = qcvm->globals;
	qc::ad_GrappleHook_MisFire ();
	QCPP_DONEG();
}
void ad_GrappleHook_Beam ()
{
	float *const qg = qcvm->globals;
	qc::ad_GrappleHook_Beam (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void ad_GrappleHook_Reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_GrappleHook_Reset (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_GrappleHook_ResetNoParm ()
{
	float *const qg = qcvm->globals;
	qc::ad_GrappleHook_ResetNoParm ();
	QCPP_DONEG();
}
void ad_GrappleHook_DebugCreate ()
{
	float *const qg = qcvm->globals;
	qc::ad_GrappleHook_DebugCreate ();
	QCPP_DONEG();
}
void ad_GrappleHook_DebugUpdate ()
{
	float *const qg = qcvm->globals;
	qc::ad_GrappleHook_DebugUpdate (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_GrappleHook_Display ()
{
	float *const qg = qcvm->globals;
	qc::ad_GrappleHook_Display ();
	QCPP_DONEG();
}
void ad_GrappleHook_Setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_GrappleHook_Setup ();
	QCPP_DONEG();
}
void ad_GrappleHook_Thinking ()
{
	float *const qg = qcvm->globals;
	qc::ad_GrappleHook_Thinking ();
	QCPP_DONEG();
}
void ad_GrappleHook_Touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_GrappleHook_Touch ();
	QCPP_DONEG();
}
void ad_W_FireGrapple ()
{
	float *const qg = qcvm->globals;
	qc::ad_W_FireGrapple ();
	QCPP_DONEG();
}
void ad_GrappleHook_Client ()
{
	float *const qg = qcvm->globals;
	qc::ad_GrappleHook_Client ();
	QCPP_DONEG();
}
void ad_func_ghook_impact ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_ghook_impact (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_func_ghook_count ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_func_ghook_count ();
}
void ad_func_ghook_bbox ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_ghook_bbox (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_func_ghook_trigger ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_ghook_trigger (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_func_ghook_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_ghook_touch ();
	QCPP_DONEG();
}
void ad_func_ghook_think ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_ghook_think ();
	QCPP_DONEG();
}
void ad_func_ghook_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_ghook_setup ();
	QCPP_DONEG();
}
void ad_func_ghook_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_ghook_on ();
	QCPP_DONEG();
}
void ad_func_ghook_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_ghook_off ();
	QCPP_DONEG();
}
void ad_func_grapplehook ()
{
	float *const qg = qcvm->globals;
	qc::ad_func_grapplehook ();
	QCPP_DONEG();
}
} // namespace qct
