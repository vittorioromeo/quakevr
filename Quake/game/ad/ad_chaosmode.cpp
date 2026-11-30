// ad_chaosmode.cpp -- the game code of QuakeC's ad/ad_chaosmode.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_chaosmode.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int ad_randomseed = 25559;
constexpr int ad_randomprev = 25566;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
constexpr int error = 9;
constexpr int sprintf = 65;
constexpr int precache_sound = 18;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
constexpr int cvar = 38;
constexpr int find = 17;
constexpr int vtos = 24;
constexpr int dprint = 22;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_rnd_cachesounds = 9843;
constexpr int ad_rnd_playsurprise = 9844;
constexpr int ad_rnd_checkseedrange = 9845;
constexpr int ad_set_randflags = 9846;
constexpr int ad_disable_randflags = 9847;
constexpr int ad_check_randflags = 9848;
constexpr int ad_check_customflags = 9849;
constexpr int ad_clean_randflags = 9850;
constexpr int ad_read_randflags = 9851;
constexpr int ad_displaycenter_randomseed = 9852;
constexpr int ad_warning_chaosmode = 9853;
constexpr int ad_displaydebug_randflags = 9854;
constexpr int ad_displaydebug_weaponupgrades = 9855;
constexpr int ad_generate_randomseed = 9856;
constexpr int ad_setup_randomseed = 9857;
constexpr int ad_fetch_randomnumber = 9858;
constexpr int ad_rnd_generateseeds = 9859;
constexpr int ad_monster_checkrandomizer = 9860;
constexpr int ad_health_checkrandomizer = 9861;
constexpr int ad_ammo_checkrandomizer = 9862;
constexpr int ad_armour_checkrandomizer = 9863;
constexpr int ad_artifact_checkrandomizer = 9864;
constexpr int ad_rnd_dogfamily = 9865;
constexpr int ad_rnd_fishfamily = 9866;
constexpr int ad_rnd_armyfamily = 9867;
constexpr int ad_rnd_zombiefamily = 9868;
constexpr int ad_rnd_knightfamily = 9869;
constexpr int ad_rnd_enforcerfamily = 9870;
constexpr int ad_rnd_wizardfamily = 9871;
constexpr int ad_rnd_tarbabyfamily = 9872;
constexpr int ad_rnd_ogrefamily = 9873;
constexpr int ad_rnd_hknightfamily = 9874;
constexpr int ad_rnd_demonfamily = 9875;
constexpr int ad_rnd_shalrathfamily = 9876;
constexpr int ad_rnd_shamblerfamily = 9877;
constexpr int ad_rnd_bboxspawns = 9878;
constexpr int ad_rnd_familyspawns = 9879;
constexpr int ad_monster_gibrandomizer = 9880;
constexpr int ad_ammo_touchrandomizer = 9881;
constexpr int ad_health_touchrandomizer = 9882;
constexpr int ad_armour_touchrandomizer = 9883;
constexpr int ad_artifact_touchrandomizer = 9884;
constexpr int ad_rnd_upgwpnmax_shadowaxe = 9885;
constexpr int ad_rnd_upgwpnmax_widowmaker = 9886;
constexpr int ad_rnd_upgwpnmax_plasmagun = 9887;
constexpr int ad_rnd_displaydebug = 9888;
constexpr int ad_rnd_fetchrange = 9889;
constexpr int ad_rnd_validaterange = 9890;
constexpr int ad_rnd_prevnumber = 9891;
constexpr int ad_rnd_resethealth = 9892;
constexpr int ad_rnd_resetspawnflags = 9893;
constexpr int ad_rnd_resetzombieflags = 9894;
constexpr int ad_rnd_addpoison = 9895;
constexpr int ad_rnd_CheckNoQuickLoad = 9896;
constexpr int ad_rnd_CheckSaveGameReboot = 9897;
constexpr int ad_simple_bitshift = 9898;
constexpr int ad_magicshift = 9899;
constexpr int ad_srandom = 9900;
constexpr int ad_rnd_ResetRandomSeed = 9901;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_chaosmode.qc:13
void ArraySet_ad_randomseed (float indexs___, float value___)
{
	QCPP_ENTERF(24958, 2);
	// float  ad_randomseed[6]; // Random seed for monster, items etc
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 6.0f))
		{
			if (indexs___ < 4.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->ad_randomseed[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->ad_randomseed[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->ad_randomseed[2] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 4.0f)
			{
				G->ad_randomseed[3] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 5.0f)
			{
				G->ad_randomseed[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->ad_randomseed[5] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// ad/ad_chaosmode.qc:13
void ArrayGet_ad_randomseed (float __indexg)
{
	QCPP_ENTERF(24959, 2);
	// float  ad_randomseed[6]; // Random seed for monster, items etc
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::ad_randomseed); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::ad_randomseed + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::ad_randomseed + 2); return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG(g::ad_randomseed + 3); return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::ad_randomseed + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(g::ad_randomseed + 5); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 6.0f));
	QCPP_RETURNG(g::ad_randomseed + 5); return;
}

// ad/ad_chaosmode.qc:15
void ArrayGet_ad_randomprev (float __indexg)
{
	QCPP_ENTERF(24960, 2);
	// float  ad_randomprev[16]; // Previous random selection
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 9.0f)
		{
			if (__indexg < 5.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG(g::ad_randomprev); return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG(g::ad_randomprev + 1); return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG(g::ad_randomprev + 2); return;
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG(g::ad_randomprev + 3); return;
				}
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG(g::ad_randomprev + 4); return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG(g::ad_randomprev + 5); return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG(g::ad_randomprev + 6); return;
			}
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG(g::ad_randomprev + 7); return;
			}
		}
		if (__indexg < 13.0f)
		{
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG(g::ad_randomprev + 8); return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG(g::ad_randomprev + 9); return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG(g::ad_randomprev + 10); return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG(g::ad_randomprev + 11); return;
			}
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG(g::ad_randomprev + 12); return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG(g::ad_randomprev + 13); return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG(g::ad_randomprev + 14); return;
		}
		if (__indexg < 16.0f)
		{
			QCPP_RETURNG(g::ad_randomprev + 15); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 16.0f));
	QCPP_RETURNG(g::ad_randomprev + 15); return;
}

// ad/ad_chaosmode.qc:15
void ArraySet_ad_randomprev (float indexs___, float value___)
{
	QCPP_ENTERF(24961, 2);
	// float  ad_randomprev[16]; // Previous random selection
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 16.0f))
		{
			if (indexs___ < 9.0f)
			{
				if (indexs___ < 5.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->ad_randomprev[0] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 2.0f)
					{
						G->ad_randomprev[1] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 3.0f)
					{
						G->ad_randomprev[2] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 4.0f)
					{
						G->ad_randomprev[3] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 5.0f)
				{
					G->ad_randomprev[4] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 6.0f)
				{
					G->ad_randomprev[5] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 7.0f)
				{
					G->ad_randomprev[6] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 8.0f)
				{
					G->ad_randomprev[7] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 13.0f)
			{
				if (indexs___ < 9.0f)
				{
					G->ad_randomprev[8] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 10.0f)
				{
					G->ad_randomprev[9] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 11.0f)
				{
					G->ad_randomprev[10] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 12.0f)
				{
					G->ad_randomprev[11] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 13.0f)
			{
				G->ad_randomprev[12] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 14.0f)
			{
				G->ad_randomprev[13] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 15.0f)
			{
				G->ad_randomprev[14] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 16.0f)
			{
				G->ad_randomprev[15] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}


// ad/ad_chaosmode.qc:222
void ad_rnd_cachesounds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_cachesounds, 2);
	// if (ad_randomcache) return;
	if (G->ad_randomcache != 0.0f)
	{
		return;
	}
	// ad_randomcache = ad_TRUE;
	G->ad_randomcache = G->TRUE_;
	// precache_sound(ad_RND_SURPRISEPOS);
	QBUILTIN(qb::precache_sound, G->ad_RND_SURPRISEPOS);
	// precache_sound(ad_RND_SURPRISENEG);
	QBUILTIN(qb::precache_sound, G->ad_RND_SURPRISENEG);
	// };
}

// ad/ad_chaosmode.qc:230
void ad_rnd_playsurprise (int ad_targ, int ad_soundtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_playsurprise, 2);
	// if (ad_randomcache <= 0) return;
	if (G->ad_randomcache <= 0.0f)
	{
		return;
	}
	// sound(ad_targ, ad_CHAN_AUTO, ad_soundtype, 1, ad_ATTN_NORM);
	qc::sound(ad_targ, G->cVR_OffHand, ad_soundtype, 1.0f, G->TRUE_);
	// };
}

// ad/ad_chaosmode.qc:236
float ad_rnd_checkseedrange (float ad_rseed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_checkseedrange, 2);
	float ad_ret_val;
	// if (ad_rseed <= 0) ad_ret_val = 1;
	if (ad_rseed <= 0.0f)
	{
		ad_ret_val = 1.0f;
		// else if (ad_rseed > ad_RND_RANGEMAX)
	}
	else if (ad_rseed > G->ad_RND_RANGEMAX)
	{
		// ad_ret_val = ad_rseed - ad_RND_RANGEMAX;
		ad_ret_val = ad_rseed - G->ad_RND_RANGEMAX;
		// else ad_ret_val = ad_rseed;
	}
	else
	{
		ad_ret_val = ad_rseed;
		// return floor(ad_ret_val);
	}
	return qbi::floor(ad_ret_val);
}

// ad/ad_chaosmode.qc:253
void ad_set_randflags (float ad_newval)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_set_randflags, 2);
	// cvar_set("scratch3", ftos(ad_newval));
	QBUILTIN(qb::ftos, ad_newval);
	QBUILTIN(qb::cvar_set, QSTR(51105, "scratch3"), F(OFS_RETURN));
	// };
}

// ad/ad_chaosmode.qc:261
void ad_disable_randflags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_disable_randflags, 2);
	// ad_randomflags = cvar("scratch3");
	G->ad_randomflags = QBUILTINF(qb::cvar, QSTR(51105, "scratch3"));
	// ad_randomflags = ad_randomflags - (ad_randomflags & ad_RND_DISABLE);
	G->ad_randomflags = G->ad_randomflags - (float)((int)G->ad_randomflags & (int)G->VR_GRAB_AMMO_POUCH_);
	// cvar_set("scratch3", ftos(ad_randomflags));
	QBUILTIN(qb::ftos, G->ad_randomflags);
	QBUILTIN(qb::cvar_set, QSTR(51105, "scratch3"), F(OFS_RETURN));
	// };
}

// ad/ad_chaosmode.qc:272
float ad_check_randflags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_randflags, 2);
	// ad_randomflags = cvar("scratch3");
	G->ad_randomflags = QBUILTINF(qb::cvar, QSTR(51105, "scratch3"));
	// if (ad_randomflags & ad_RND_FAMILYSPAWN) return ad_TRUE;
	if ((float)((int)G->ad_randomflags & (int)G->TRUE_) != 0.0f)
	{
		return G->TRUE_;
	}
	// else if (ad_randomflags & ad_RND_BBOXSPAWN) return ad_TRUE;
	if ((float)((int)G->ad_randomflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_chaosmode.qc:279
float ad_check_customflags (float ad_customflags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_customflags, 3);
	// if (ad_customflags & ad_RND_FAMILYSPAWN) return ad_TRUE;
	if ((float)((int)ad_customflags & (int)G->TRUE_) != 0.0f)
	{
		return G->TRUE_;
	}
	// else if (ad_customflags & ad_RND_BBOXSPAWN) return ad_TRUE;
	if ((float)((int)ad_customflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_chaosmode.qc:289
float ad_clean_randflags (float ad_cleanflags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_clean_randflags, 10);
	float ad_ret_val;
	// ad_ret_val = ad_cleanflags;
	ad_ret_val = ad_cleanflags;
	// ad_ret_val = ad_ret_val - (ad_ret_val & ad_RND_ACTIVERESET);
	ad_ret_val = ad_ret_val - (float)((int)ad_ret_val & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_);
	// ad_ret_val = ad_ret_val - (ad_ret_val & ad_RND_ACTIVECHLVL);
	ad_ret_val = ad_ret_val - (float)((int)ad_ret_val & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	// ad_ret_val = ad_ret_val - (ad_ret_val & ad_RND_ACTIVEDEATH);
	ad_ret_val = ad_ret_val - (float)((int)ad_ret_val & (int)G->QVR_VRBITS0_MAINHAND_BUSY_);
	// ad_ret_val = ad_ret_val - (ad_ret_val & ad_RND_SYNCRESTART);
	ad_ret_val = ad_ret_val - (float)((int)ad_ret_val & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:304
float ad_read_randflags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_read_randflags, 2);
	float ad_ret_val;
	// ad_ret_val = ad_clean_randflags(cvar("scratch3"));
	ad_ret_val = qc::ad_clean_randflags(QBUILTINF(qb::cvar, QSTR(51105, "scratch3")));
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:314
void ad_displaycenter_randomseed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_displaycenter_randomseed, 3);
	const Ent self = game::self ();
	// if (!(self.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)self->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (ad_check_randflags() == ad_TRUE) {
	F(OFS_RETURN) = qc::ad_check_randflags();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		// if (ad_randomorg <= 0) ad_centerprint(self, "Random Seed ( Not Set )");
		if (G->ad_randomorg <= 0.0f)
		{
			qc::ad_centerprint(G->self.ofs (), QSTR(66954, "Random Seed ( Not Set )"));
			// else ad_centerprint3(self, "Random Seed (", ftos(ad_randomorg), ")");
			goto s448537;
		}
		QBUILTIN(qb::ftos, G->ad_randomorg);
		qc::ad_centerprint3(G->self.ofs (), QSTR(66955, "Random Seed ("), QI(F(OFS_RETURN)), QSTR(66956, ")"));
		// };
		return;
	}
	// else ad_centerprint(self, "Chaos System not active!\n");
	qc::ad_centerprint(G->self.ofs (), QSTR(66957, "Chaos System not active!\n"));
	// };
s448537:
}

// ad/ad_chaosmode.qc:325
void ad_warning_chaosmode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_warning_chaosmode, 3);
	const Ent self = game::self ();
	// if (!(self.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)self->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (ad_check_randflags() == ad_TRUE) {
	F(OFS_RETURN) = qc::ad_check_randflags();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		// sprint(self, "\n\bChaos\b mode ("); sprint(self, ftos(ad_randomflags));
		qc::sprint(G->self.ofs (), QSTR(66958, "\n..... mode ("));
		QBUILTIN(qb::ftos, G->ad_randomflags);
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self, ") is \benabled\b, be warned!\n");
		qc::sprint(G->self.ofs (), QSTR(66959, ") is ......., be warned!\n"));
		// sprint(self, "Random Seed ("); sprint(self, ftos(ad_randomorg));
		qc::sprint(G->self.ofs (), QSTR(66955, "Random Seed ("));
		QBUILTIN(qb::ftos, G->ad_randomorg);
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self, ") is active!\n\n");
		qc::sprint(G->self.ofs (), QSTR(66960, ") is active!\n\n"));
	}
	// };
}

// ad/ad_chaosmode.qc:341
void ad_displaydebug_randflags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_displaydebug_randflags, 3);
	const Ent self = game::self ();
	float t0;
	// if (!(self.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)self->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (ad_check_randflags() == ad_FALSE) {
	F(OFS_RETURN) = qc::ad_check_randflags();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		// ad_centerprint(self, "Chaos System not active!\n");
		qc::ad_centerprint(G->self.ofs (), QSTR(66957, "Chaos System not active!\n"));
		// return;
		return;
	}
	// sprint(self, "\n[-- \bChaos\b Mode (");
	qc::sprint(G->self.ofs (), QSTR(66961, "\n[-- ..... Mode ("));
	// sprint(self, ftos(ad_randomflags));
	QBUILTIN(qb::ftos, G->ad_randomflags);
	qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
	// sprint(self, ") current settings --]\n");
	qc::sprint(G->self.ofs (), QSTR(66962, ") current settings --]\n"));
	// sprint(self,   "------------------------------------------\n");
	qc::sprint(G->self.ofs (), QSTR(66963, "------------------------------------------\n"));
	// sprint(self, "Origin Seed  (");
	qc::sprint(G->self.ofs (), QSTR(66964, "Origin Seed  ("));
	// if (ad_randomorg <= 0) sprint(self, "\bEmpty\b");
	if (G->ad_randomorg <= 0.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(66965, "....."));
		// else sprint(self, ftos(ad_randomorg));
	}
	else
	{
		QBUILTIN(qb::ftos, G->ad_randomorg);
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self, ") Saved Seed (");
	}
	qc::sprint(G->self.ofs (), QSTR(66966, ") Saved Seed ("));
	// if (cvar("scratch2") <= 0) sprint(self, "\bEmpty\b");
	t0 = QBUILTINF(qb::cvar, QSTR(51104, "scratch2")) <= 0.0f;
	if (QI(t0))
	{
		qc::sprint(G->self.ofs (), QSTR(66965, "....."));
		// else sprint(self, ftos(cvar("scratch2")));
	}
	else
	{
		QBUILTIN(qb::ftos, QBUILTINF(qb::cvar, QSTR(51104, "scratch2")));
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self, ")\n");
	}
	qc::sprint(G->self.ofs (), QSTR(62831, ")\n"));
	// sprint(self, "Monster Seed (");
	qc::sprint(G->self.ofs (), QSTR(66967, "Monster Seed ("));
	// if (ad_randomseed[ad_RND_SEEDMONSTER] <= 0) sprint(self, "\bEmpty\b");
	if (G->ad_randomseed[0] <= 0.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(66965, "....."));
		// else sprint(self, ftos(ad_randomseed[ad_RND_SEEDMONSTER]));
	}
	else
	{
		QBUILTIN(qb::ftos, G->ad_randomseed[0]);
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self, ") Ammo Seed  (");
	}
	qc::sprint(G->self.ofs (), QSTR(66968, ") Ammo Seed  ("));
	// if (ad_randomseed[ad_RND_SEEDAMMO] <= 0) sprint(self, "\bEmpty\b");
	if (G->ad_randomseed[1] <= 0.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(66965, "....."));
		// else sprint(self, ftos(ad_randomseed[ad_RND_SEEDAMMO]));
	}
	else
	{
		QBUILTIN(qb::ftos, G->ad_randomseed[1]);
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self, ")\nHealth Seed  (");
	}
	qc::sprint(G->self.ofs (), QSTR(66969, ")\nHealth Seed  ("));
	// if (ad_randomseed[ad_RND_SEEDHEALTH] <= 0) sprint(self, "\bEmpty\b");
	if (G->ad_randomseed[2] <= 0.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(66965, "....."));
		// else sprint(self, ftos(ad_randomseed[ad_RND_SEEDHEALTH]));
	}
	else
	{
		QBUILTIN(qb::ftos, G->ad_randomseed[2]);
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self, ") Armor Seed (");
	}
	qc::sprint(G->self.ofs (), QSTR(66970, ") Armor Seed ("));
	// if (ad_randomseed[ad_RND_SEEDARMOUR] <= 0) sprint(self, "\bEmpty\b");
	if (G->ad_randomseed[3] <= 0.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(66965, "....."));
		// else sprint(self, ftos(ad_randomseed[ad_RND_SEEDARMOUR]));
	}
	else
	{
		QBUILTIN(qb::ftos, G->ad_randomseed[3]);
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self, ")\nArtifct Seed (");
	}
	qc::sprint(G->self.ofs (), QSTR(66971, ")\nArtifct Seed ("));
	// if (ad_randomseed[ad_RND_SEEDARTIFACT] <= 0) sprint(self, "\bEmpty\b");
	if (G->ad_randomseed[4] <= 0.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(66965, "....."));
		// else sprint(self, ftos(ad_randomseed[ad_RND_SEEDARTIFACT]));
	}
	else
	{
		QBUILTIN(qb::ftos, G->ad_randomseed[4]);
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self, ") Priv Keys (");
	}
	qc::sprint(G->self.ofs (), QSTR(66972, ") Priv Keys ("));
	// sprint(self, ftos(ad_magicseed_x)); sprint(self, " ");
	QBUILTIN(qb::ftos, G->ad_magicseed_x);
	qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
	qc::sprint(G->self.ofs (), QSTR(53739, " "));
	// sprint(self, ftos(ad_magicseed_y)); sprint(self, " ");
	QBUILTIN(qb::ftos, G->ad_magicseed_y);
	qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
	qc::sprint(G->self.ofs (), QSTR(53739, " "));
	// sprint(self, ftos(ad_magicseed_z));
	QBUILTIN(qb::ftos, G->ad_magicseed_z);
	qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
	// sprint(self, ")\n\n");
	qc::sprint(G->self.ofs (), QSTR(66973, ")\n\n"));
	// sprint(self, "Monster Spawn type (");
	qc::sprint(G->self.ofs (), QSTR(66974, "Monster Spawn type ("));
	// if (ad_randomflags & ad_RND_FAMILYSPAWN) sprint(self, "Family Groups");
	if ((float)((int)G->ad_randomflags & (int)G->TRUE_) != 0.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(66975, "Family Groups"));
		// else if (ad_randomflags & ad_RND_BBOXSPAWN) sprint(self, "\bBounding Box\b");
	}
	else if ((float)((int)G->ad_randomflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(66976, "............"));
		// else sprint(self, "\bNothing Set!!\b");
	}
	else
	{
		qc::sprint(G->self.ofs (), QSTR(66977, "............."));
		// sprint(self, ")\n");
	}
	qc::sprint(G->self.ofs (), QSTR(62831, ")\n"));
	// sprint(self, "Random Seed Reset  (");
	qc::sprint(G->self.ofs (), QSTR(66978, "Random Seed Reset  ("));
	// if (ad_randomflags & ad_RND_NORESETNEWLVL) sprint(self, "\b-NewLvl -ChLvl -Death\b");
	if ((float)((int)G->ad_randomflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(66979, "....................."));
		// else {
		// sprint(self, "+NewLvl");
	}
	else
	{
		qc::sprint(G->self.ofs (), QSTR(66980, "+NewLvl"));
		// if (ad_randomflags & ad_RND_NORESETCHLVL) sprint(self, " \b-ChLvl\b");
		if ((float)((int)G->ad_randomflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			qc::sprint(G->self.ofs (), QSTR(66981, " ......"));
			// else sprint(self, " +ChLvl");
		}
		else
		{
			qc::sprint(G->self.ofs (), QSTR(66982, " +ChLvl"));
			// if (ad_randomflags & ad_RND_NORESETDEATH) sprint(self, " \b-Death\b");
		}
		if ((float)((int)G->ad_randomflags & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
		{
			qc::sprint(G->self.ofs (), QSTR(66983, " ......"));
			// else sprint(self, " +Death");
		}
		else
		{
			qc::sprint(G->self.ofs (), QSTR(66984, " +Death"));
			// sprint(self, ")\n");
		}
	}
	qc::sprint(G->self.ofs (), QSTR(62831, ")\n"));
	// sprint(self, "Monster HP Reset   (");
	qc::sprint(G->self.ofs (), QSTR(66985, "Monster HP Reset   ("));
	// if (ad_randomflags & ad_RND_NORESETHP) sprint(self, "\bDisabled\b");
	if ((float)((int)G->ad_randomflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(66986, "........"));
		// else sprint(self, "Enabled");
	}
	else
	{
		qc::sprint(G->self.ofs (), QSTR(66987, "Enabled"));
		// sprint(self, ")\n");
	}
	qc::sprint(G->self.ofs (), QSTR(62831, ")\n"));
	// sprint(self, "Monster Health Itm (");
	qc::sprint(G->self.ofs (), QSTR(66988, "Monster Health Itm ("));
	// if (ad_randomflags & ad_RND_NOHEALTHPACK) sprint(self, "\bDisabled\b");
	if ((float)((int)G->ad_randomflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(66986, "........"));
		// else sprint(self, "Enabled");
	}
	else
	{
		qc::sprint(G->self.ofs (), QSTR(66987, "Enabled"));
		// sprint(self, ")\n");
	}
	qc::sprint(G->self.ofs (), QSTR(62831, ")\n"));
	// sprint(self, "Skill 4 Quickload  (");
	qc::sprint(G->self.ofs (), QSTR(66989, "Skill 4 Quickload  ("));
	// if (ad_randomflags & ad_RND_NOQUICKLOAD) sprint(self, "\bDisabled\b");
	if ((float)((int)G->ad_randomflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(66986, "........"));
		// else sprint(self, "Enabled");
	}
	else
	{
		qc::sprint(G->self.ofs (), QSTR(66987, "Enabled"));
		// sprint(self, ")\n");
	}
	qc::sprint(G->self.ofs (), QSTR(62831, ")\n"));
	// sprint(self, "Poisonous Monsters (");
	qc::sprint(G->self.ofs (), QSTR(66990, "Poisonous Monsters ("));
	// if (ad_randomflags & ad_RND_NOPOISON) sprint(self, "\bDisabled\b");
	if ((float)((int)G->ad_randomflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(66986, "........"));
		// else sprint(self, "Enabled");
	}
	else
	{
		qc::sprint(G->self.ofs (), QSTR(66987, "Enabled"));
		// sprint(self, ")\n");
	}
	qc::sprint(G->self.ofs (), QSTR(62831, ")\n"));
	// sprint(self,   "------------------------------------------\n");
	qc::sprint(G->self.ofs (), QSTR(66963, "------------------------------------------\n"));
	// };
}

// ad/ad_chaosmode.qc:423
void ad_displaydebug_weaponupgrades ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_displaydebug_weaponupgrades, 3);
	const Ent self = game::self ();
	float ad_wpnupg, ad_shellfound, ad_shellmax, ad_cellfound, ad_cellmax;
	int ad_entlist;
	// if (!(self.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)self->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (ad_check_randflags() == ad_FALSE) {
	F(OFS_RETURN) = qc::ad_check_randflags();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		// ad_centerprint(self, "Chaos System not active!\n");
		qc::ad_centerprint(G->self.ofs (), QSTR(66957, "Chaos System not active!\n"));
		// return;
		return;
	}
	// ad_shellfound = ad_shellmax = 0;
	ad_shellmax = 0.0f;
	ad_shellfound = 0.0f;
	// ad_entlist = find(world, classname, "item_shells");
	ad_entlist = QBUILTINI(qb::find, G->world, fld::classname, QSTR(51081, "item_shells"));
	// while(ad_entlist) {
	for (;;)
	{
		frame.loop (1);
		if (!ad_entlist) break;
		// if (ad_entlist.spawnflags & ad_A_LARGE) {
		if ((float)((int)E(ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// ad_shellmax = ad_shellmax + 1;
			ad_shellmax = ad_shellmax + 1.0f;
			// if (ad_entlist.ad_estate == ad_ESTATE_OFF)
			if (E(ad_entlist)->ad_estate == G->VR_ATT_DAGGER_)
			{
				// ad_shellfound = ad_shellfound + 1;
				ad_shellfound = ad_shellfound + 1.0f;
			}
			// ad_entlist = find(ad_entlist, classname, "item_shells");
		}
		ad_entlist = QBUILTINI(qb::find, ad_entlist, fld::classname, QSTR(51081, "item_shells"));
	}
	// }
	// ad_cellfound = ad_cellmax = 0;
	ad_cellmax = 0.0f;
	ad_cellfound = 0.0f;
	// ad_entlist = find(world, classname, "item_cells");
	ad_entlist = QBUILTINI(qb::find, G->world, fld::classname, QSTR(51087, "item_cells"));
	// while(ad_entlist) {
	for (;;)
	{
		frame.loop (1);
		if (!ad_entlist) break;
		// if (ad_entlist.spawnflags & ad_A_LARGE) {
		if ((float)((int)E(ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// ad_cellmax = ad_cellmax + 1;
			ad_cellmax = ad_cellmax + 1.0f;
			// if (ad_entlist.ad_estate == ad_ESTATE_OFF)
			if (E(ad_entlist)->ad_estate == G->VR_ATT_DAGGER_)
			{
				// ad_cellfound = ad_cellfound + 1;
				ad_cellfound = ad_cellfound + 1.0f;
			}
			// ad_entlist = find(ad_entlist, classname, "item_cells");
		}
		ad_entlist = QBUILTINI(qb::find, ad_entlist, fld::classname, QSTR(51087, "item_cells"));
	}
	// }
	// ad_entlist = find(world, classname, "item_plasma");
	ad_entlist = QBUILTINI(qb::find, G->world, fld::classname, QSTR(51086, "item_plasma"));
	// while(ad_entlist) {
	for (;;)
	{
		frame.loop (1);
		if (!ad_entlist) break;
		// if (ad_entlist.spawnflags & ad_A_LARGE) {
		if ((float)((int)E(ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// ad_cellmax = ad_cellmax + 1;
			ad_cellmax = ad_cellmax + 1.0f;
			// if (ad_entlist.ad_estate == ad_ESTATE_OFF)
			if (E(ad_entlist)->ad_estate == G->VR_ATT_DAGGER_)
			{
				// ad_cellfound = ad_cellfound + 1;
				ad_cellfound = ad_cellfound + 1.0f;
			}
			// ad_entlist = find(ad_entlist, classname, "item_cells");
		}
		ad_entlist = QBUILTINI(qb::find, ad_entlist, fld::classname, QSTR(51087, "item_cells"));
	}
	// }
	// sprint(self, "\n[-- \bChaos\b Mode (");
	qc::sprint(G->self.ofs (), QSTR(66961, "\n[-- ..... Mode ("));
	// sprint(self, ftos(ad_randomflags));
	QBUILTIN(qb::ftos, G->ad_randomflags);
	qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
	// sprint(self, ") weapon upgrades --]\n");
	qc::sprint(G->self.ofs (), QSTR(66991, ") weapon upgrades --]\n"));
	// sprint(self, "------------------------------------------\n");
	qc::sprint(G->self.ofs (), QSTR(66963, "------------------------------------------\n"));
	// sprint(self, "Weapon     Inv  Found Qty   Map Qty\n");
	qc::sprint(G->self.ofs (), QSTR(66992, "Weapon     Inv  Found Qty   Map Qty\n"));
	// sprint(self, "Shadow Axe  ");
	qc::sprint(G->self.ofs (), QSTR(66993, "Shadow Axe  "));
	// if (self.ad_moditems & ad_IT_UPGRADE_AXE) sprint(self, "Y");
	if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(66994, "Y"));
		// else sprint(self,"N");
	}
	else
	{
		qc::sprint(G->self.ofs (), QSTR(56270, "N"));
		// sprint(self, "    ");
	}
	qc::sprint(G->self.ofs (), QSTR(66995, "    "));
	// ad_lftos(self,self.ad_randomgibs,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos(G->self.ofs (), self->ad_randomgibs, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, " / ");
	qc::sprint(G->self.ofs (), QSTR(66996, " / "));
	// ad_wpnupg = ad_rnd_upgwpnmax_shadowaxe();
	ad_wpnupg = qc::ad_rnd_upgwpnmax_shadowaxe();
	// ad_lftos(self,ad_wpnupg,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos(G->self.ofs (), ad_wpnupg, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, "    -- / --\n");
	qc::sprint(G->self.ofs (), QSTR(66997, "    -- / --\n"));
	// sprint(self, "Widowmaker  ");
	qc::sprint(G->self.ofs (), QSTR(66998, "Widowmaker  "));
	// if (self.ad_moditems & ad_IT_UPGRADE_SSG) sprint(self, "Y");
	if ((float)((int)self->ad_moditems & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(66994, "Y"));
		// else sprint(self,"N");
	}
	else
	{
		qc::sprint(G->self.ofs (), QSTR(56270, "N"));
		// sprint(self, "    ");
	}
	qc::sprint(G->self.ofs (), QSTR(66995, "    "));
	// ad_lftos(self,self.ad_randomshells,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos(G->self.ofs (), self->ad_randomshells, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, " / ");
	qc::sprint(G->self.ofs (), QSTR(66996, " / "));
	// ad_wpnupg = ad_rnd_upgwpnmax_widowmaker();
	ad_wpnupg = qc::ad_rnd_upgwpnmax_widowmaker();
	// ad_lftos(self,ad_wpnupg,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos(G->self.ofs (), ad_wpnupg, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, "    ");
	qc::sprint(G->self.ofs (), QSTR(66995, "    "));
	// ad_lftos(self,ad_shellfound,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos(G->self.ofs (), ad_shellfound, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, " / ");
	qc::sprint(G->self.ofs (), QSTR(66996, " / "));
	// ad_lftos(self,ad_shellmax,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos(G->self.ofs (), ad_shellmax, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, "\n");
	qc::sprint(G->self.ofs (), QSTR(53510, "\n"));
	// sprint(self, "Plasma Gun  ");
	qc::sprint(G->self.ofs (), QSTR(66999, "Plasma Gun  "));
	// if (self.ad_moditems & ad_IT_UPGRADE_LG) sprint(self, "Y");
	if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(66994, "Y"));
		// else sprint(self,"N");
	}
	else
	{
		qc::sprint(G->self.ofs (), QSTR(56270, "N"));
		// sprint(self, "    ");
	}
	qc::sprint(G->self.ofs (), QSTR(66995, "    "));
	// ad_lftos(self,self.ad_randomcells,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos(G->self.ofs (), self->ad_randomcells, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, " / ");
	qc::sprint(G->self.ofs (), QSTR(66996, " / "));
	// ad_wpnupg = ad_rnd_upgwpnmax_plasmagun();
	ad_wpnupg = qc::ad_rnd_upgwpnmax_plasmagun();
	// ad_lftos(self,ad_wpnupg,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos(G->self.ofs (), ad_wpnupg, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, "    ");
	qc::sprint(G->self.ofs (), QSTR(66995, "    "));
	// ad_lftos(self,ad_cellfound,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos(G->self.ofs (), ad_cellfound, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, " / ");
	qc::sprint(G->self.ofs (), QSTR(66996, " / "));
	// ad_lftos(self,ad_cellmax,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos(G->self.ofs (), ad_cellmax, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, "\n");
	qc::sprint(G->self.ofs (), QSTR(53510, "\n"));
	// sprint(self, "------------------------------------------\n");
	qc::sprint(G->self.ofs (), QSTR(66963, "------------------------------------------\n"));
	// sprint(self, "Ammo        Qty L E Location\n");
	qc::sprint(G->self.ofs (), QSTR(67000, "Ammo        Qty L E Location\n"));
	// ad_entlist = find(world, classname, "item_shells");
	ad_entlist = QBUILTINI(qb::find, G->world, fld::classname, QSTR(51081, "item_shells"));
	// while(ad_entlist) {
	for (;;)
	{
		frame.loop (1);
		if (!ad_entlist) break;
		// sprint(self, "Item_shells  ");
		qc::sprint(G->self.ofs (), QSTR(67001, "Item_shells  "));
		// ad_lftos(self,ad_entlist.aflag,2,0,ad_BUFFER_SPRINT);
		qc::ad_lftos(G->self.ofs (), E(ad_entlist)->aflag, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
		// sprint(self, " ");
		qc::sprint(G->self.ofs (), QSTR(53739, " "));
		// if (ad_entlist.spawnflags & ad_A_LARGE) sprint(self,"Y");
		if ((float)((int)E(ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			qc::sprint(G->self.ofs (), QSTR(66994, "Y"));
			// else sprint(self,"N");
		}
		else
		{
			qc::sprint(G->self.ofs (), QSTR(56270, "N"));
			// sprint(self, " ");
		}
		qc::sprint(G->self.ofs (), QSTR(53739, " "));
		// if (ad_entlist.ad_estate == ad_ESTATE_OFF) sprint(self,"Y");
		if (E(ad_entlist)->ad_estate == G->VR_ATT_DAGGER_)
		{
			qc::sprint(G->self.ofs (), QSTR(66994, "Y"));
			// else sprint(self,"N");
		}
		else
		{
			qc::sprint(G->self.ofs (), QSTR(56270, "N"));
			// sprint(self, " ");
		}
		qc::sprint(G->self.ofs (), QSTR(53739, " "));
		// sprint(self,vtos(ad_entlist.origin));
		QBUILTIN(qb::vtos, E(ad_entlist)->origin);
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self,"\n");
		qc::sprint(G->self.ofs (), QSTR(53510, "\n"));
		// ad_entlist = find(ad_entlist, classname, "item_shells");
		ad_entlist = QBUILTINI(qb::find, ad_entlist, fld::classname, QSTR(51081, "item_shells"));
	}
	// }
	// ad_entlist = find(world, classname, "item_cells");
	ad_entlist = QBUILTINI(qb::find, G->world, fld::classname, QSTR(51087, "item_cells"));
	// while(ad_entlist) {
	for (;;)
	{
		frame.loop (1);
		if (!ad_entlist) break;
		// sprint(self, "Item_cells   ");
		qc::sprint(G->self.ofs (), QSTR(67002, "Item_cells   "));
		// ad_lftos(self,ad_entlist.aflag,2,0,ad_BUFFER_SPRINT);
		qc::ad_lftos(G->self.ofs (), E(ad_entlist)->aflag, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
		// sprint(self, " ");
		qc::sprint(G->self.ofs (), QSTR(53739, " "));
		// if (ad_entlist.spawnflags & ad_A_LARGE) sprint(self,"Y");
		if ((float)((int)E(ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			qc::sprint(G->self.ofs (), QSTR(66994, "Y"));
			// else sprint(self,"N");
		}
		else
		{
			qc::sprint(G->self.ofs (), QSTR(56270, "N"));
			// sprint(self, " ");
		}
		qc::sprint(G->self.ofs (), QSTR(53739, " "));
		// if (ad_entlist.ad_estate == ad_ESTATE_OFF) sprint(self,"Y");
		if (E(ad_entlist)->ad_estate == G->VR_ATT_DAGGER_)
		{
			qc::sprint(G->self.ofs (), QSTR(66994, "Y"));
			// else sprint(self,"N");
		}
		else
		{
			qc::sprint(G->self.ofs (), QSTR(56270, "N"));
			// sprint(self, " ");
		}
		qc::sprint(G->self.ofs (), QSTR(53739, " "));
		// sprint(self,vtos(ad_entlist.origin));
		QBUILTIN(qb::vtos, E(ad_entlist)->origin);
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self,"\n");
		qc::sprint(G->self.ofs (), QSTR(53510, "\n"));
		// ad_entlist = find(ad_entlist, classname, "item_cells");
		ad_entlist = QBUILTINI(qb::find, ad_entlist, fld::classname, QSTR(51087, "item_cells"));
	}
	// }
	// ad_entlist = find(world, classname, "item_plasma");
	ad_entlist = QBUILTINI(qb::find, G->world, fld::classname, QSTR(51086, "item_plasma"));
	// while(ad_entlist) {
	for (;;)
	{
		frame.loop (1);
		if (!ad_entlist) break;
		// sprint(self, "Item_plasma  ");
		qc::sprint(G->self.ofs (), QSTR(67003, "Item_plasma  "));
		// ad_lftos(self,ad_entlist.aflag,2,0,ad_BUFFER_SPRINT);
		qc::ad_lftos(G->self.ofs (), E(ad_entlist)->aflag, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
		// sprint(self, " ");
		qc::sprint(G->self.ofs (), QSTR(53739, " "));
		// if (ad_entlist.spawnflags & ad_A_LARGE) sprint(self,"Y");
		if ((float)((int)E(ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			qc::sprint(G->self.ofs (), QSTR(66994, "Y"));
			// else sprint(self,"N");
		}
		else
		{
			qc::sprint(G->self.ofs (), QSTR(56270, "N"));
			// sprint(self, " ");
		}
		qc::sprint(G->self.ofs (), QSTR(53739, " "));
		// if (ad_entlist.ad_estate == ad_ESTATE_OFF) sprint(self,"Y");
		if (E(ad_entlist)->ad_estate == G->VR_ATT_DAGGER_)
		{
			qc::sprint(G->self.ofs (), QSTR(66994, "Y"));
			// else sprint(self,"N");
		}
		else
		{
			qc::sprint(G->self.ofs (), QSTR(56270, "N"));
			// sprint(self, " ");
		}
		qc::sprint(G->self.ofs (), QSTR(53739, " "));
		// sprint(self,vtos(ad_entlist.origin));
		QBUILTIN(qb::vtos, E(ad_entlist)->origin);
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self,"\n");
		qc::sprint(G->self.ofs (), QSTR(53510, "\n"));
		// ad_entlist = find(ad_entlist, classname, "item_plasma");
		ad_entlist = QBUILTINI(qb::find, ad_entlist, fld::classname, QSTR(51086, "item_plasma"));
	}
	// }
	// };
}

// ad/ad_chaosmode.qc:587
float ad_generate_randomseed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_generate_randomseed, 1);
	float ad_rndcount, ad_rndloop, ad_flip_val, ad_ret_val, t0;
	// ad_rndcount = floor(1+ (random() * 3));
	t0 = qbi::random() * 3.0f;
	ad_rndcount = qbi::floor(1.0f + t0);
	// for (ad_rndloop=ad_rndcount, ad_ret_val=0;ad_rndloop > 0;ad_rndloop--) {
	ad_rndloop = ad_rndcount;
	ad_ret_val = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(ad_rndloop > 0.0f)) break;
		// ad_ret_val = floor(ad_ret_val + (random() * (ad_RND_RANGEMAX/ad_rndcount)));
		F(OFS_RETURN) = qbi::random();
		ad_ret_val = qbi::floor(ad_ret_val + (F(OFS_RETURN) * (G->ad_RND_RANGEMAX / ad_rndcount)));
		// }
		ad_rndloop = ad_rndloop + -1.0f;
	}
	// if (random() < 0.5 ) {
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// ad_flip_val = ad_RND_RANGEMAX/2;
		ad_flip_val = 4194303.5f;
		// if (ad_ret_val < ad_flip_val) ad_ret_val = ad_ret_val + ad_flip_val;
		if (ad_ret_val < ad_flip_val)
		{
			ad_ret_val = ad_ret_val + ad_flip_val;
		}
		// ad_ret_val = ad_ret_val - ad_flip_val;
		ad_ret_val = ad_ret_val - ad_flip_val;
	}
	// ad_ret_val = ad_rnd_checkseedrange(ad_ret_val);
	ad_ret_val = qc::ad_rnd_checkseedrange(ad_ret_val);
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:610
void ad_setup_randomseed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_randomseed, 1);
	float ad_i, ad_rndoffset;
	// ad_rnd_cachesounds();
	qc::ad_rnd_cachesounds();
	// ad_randomflags = cvar("scratch3");
	G->ad_randomflags = QBUILTINF(qb::cvar, QSTR(51105, "scratch3"));
	// if (ad_randomorg <= 0) {
	if (G->ad_randomorg <= 0.0f)
	{
		// ad_randomorg = cvar("scratch2");
		G->ad_randomorg = QBUILTINF(qb::cvar, QSTR(51104, "scratch2"));
		// if (ad_randomorg <= 0) ad_randomorg = ad_generate_randomseed();
		if (G->ad_randomorg <= 0.0f)
		{
			G->ad_randomorg = qc::ad_generate_randomseed();
		}
		// cvar_set("scratch2", ftos(ad_randomorg));
		QBUILTIN(qb::ftos, G->ad_randomorg);
		QBUILTIN(qb::cvar_set, QSTR(51104, "scratch2"), F(OFS_RETURN));
		// ad_randomseed[ad_RND_SEEDMONSTER] = ad_rnd_checkseedrange(ad_randomorg);
		G->ad_randomseed[0] = qc::ad_rnd_checkseedrange(G->ad_randomorg);
		// for(ad_i=0;ad_i<ad_RND_SEEDMAX;ad_i++) {
		ad_i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(ad_i < G->AID_LAVA_NAILS_)) break;
			// ad_rndoffset = (ad_RND_RANGEMAX/16)*(ad_i+1);
			ad_rndoffset = 524287.938f * (ad_i + 1.0f);
			// if (ad_randomorg > ad_RND_RANGEMAX/2)
			if (G->ad_randomorg > 4194303.5f)
			{
				// ad_randomseed[ad_i] = ad_randomorg - ad_rndoffset;
				qc::ArraySet_ad_randomseed(ad_i, G->ad_randomorg - ad_rndoffset);
				// else ad_randomseed[ad_i] = ad_randomorg + ad_rndoffset;
			}
			else
			{
				qc::ArraySet_ad_randomseed(ad_i, G->ad_randomorg + ad_rndoffset);
				// ad_randomseed[ad_i] = ad_rnd_checkseedrange(ad_randomseed[ad_i]);
			}
			F(OFS_RETURN) = qc::ad_rnd_checkseedrange((qc::ArrayGet_ad_randomseed(ad_i), F(OFS_RETURN)));
			qc::ArraySet_ad_randomseed(ad_i, F(OFS_RETURN));
			// }
			ad_i = ad_i + 1.0f;
		}
		// dprint("\b[RND_SETUP]\b New Seed ("); dprint(ftos(ad_randomorg));
		QBUILTIN(qb::dprint, QSTR(67008, "........... New Seed ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_randomorg));
		// dprint(") Offset ("); dprint(ftos(ad_RND_OFFSET)); dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(67009, ") Offset ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_RND_OFFSET));
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (ad_savegamechaos == 0) {
	if (G->ad_savegamechaos == 0.0f)
	{
		// ad_savegamechaos = ad_randomflags;
		G->ad_savegamechaos = G->ad_randomflags;
		// ad_savegameseed = ad_randomorg;
		G->ad_savegameseed = G->ad_randomorg;
	}
	// };
}

// ad/ad_chaosmode.qc:668
float ad_fetch_randomnumber (float ad_seedno)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fetch_randomnumber, 2);
	float ad_ret_val;
	// ad_ret_val = ad_srandom(ad_randomseed[ad_seedno]);
	ad_ret_val = qc::ad_srandom((qc::ArrayGet_ad_randomseed(ad_seedno), F(OFS_RETURN)));
	// ad_randomseed[ad_seedno] = ad_randomseed[ad_seedno] + ad_RND_OFFSET;
	qc::ArrayGet_ad_randomseed(ad_seedno);
	qc::ArraySet_ad_randomseed(ad_seedno, F(OFS_RETURN) + G->ad_RND_OFFSET);
	// ad_randomseed[ad_seedno] = ad_rnd_checkseedrange(ad_randomseed[ad_seedno]);
	F(OFS_RETURN) = qc::ad_rnd_checkseedrange((qc::ArrayGet_ad_randomseed(ad_seedno), F(OFS_RETURN)));
	qc::ArraySet_ad_randomseed(ad_seedno, F(OFS_RETURN));
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:682
void ad_rnd_generateseeds (float ad_seedno)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_generateseeds, 5);
	const Ent self = game::self ();
	// self.ad_randomclass = self.classname;
	self.set (&qfields::ad_randomclass, self->classname);
	// self.ad_randomized = ad_fetch_randomnumber(ad_seedno);
	F(OFS_RETURN) = qc::ad_fetch_randomnumber(ad_seedno);
	self.set (&qfields::ad_randomized, F(OFS_RETURN));
	// self.ad_randomupg = ad_fetch_randomnumber(ad_seedno);
	F(OFS_RETURN) = qc::ad_fetch_randomnumber(ad_seedno);
	self.set (&qfields::ad_randomupg, F(OFS_RETURN));
	// self.ad_randompoison = ad_fetch_randomnumber(ad_seedno);
	F(OFS_RETURN) = qc::ad_fetch_randomnumber(ad_seedno);
	self.set (&qfields::ad_randompoison, F(OFS_RETURN));
	// };
}

// ad/ad_chaosmode.qc:697
float ad_monster_checkrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_checkrandomizer, 1);
	// if (ad_check_randflags() == ad_FALSE) return ad_FALSE;
	F(OFS_RETURN) = qc::ad_check_randflags();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		return 0.0f;
	}
	// if (self.ad_randomized != 0) return ad_FALSE;
	if (E(G->self)->ad_randomized != 0.0f)
	{
		return 0.0f;
	}
	// if (ad_framecount > 0) return ad_FALSE;
	if (G->ad_framecount > 0.0f)
	{
		return 0.0f;
	}
	// if (deathmatch > 0) return ad_FALSE;
	if (G->deathmatch > 0.0f)
	{
		return 0.0f;
	}
	// ad_setup_randomseed();
	qc::ad_setup_randomseed();
	// if (ad_randomflags & ad_RND_FAMILYSPAWN) ad_rnd_familyspawns();
	if ((float)((int)G->ad_randomflags & (int)G->TRUE_) != 0.0f)
	{
		qc::ad_rnd_familyspawns();
		// else if (ad_randomflags & ad_RND_BBOXSPAWN) ad_rnd_bboxspawns();
	}
	else if ((float)((int)G->ad_randomflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_rnd_bboxspawns();
		// else {
		// ad_disable_randflags();
	}
	else
	{
		qc::ad_disable_randflags();
		// dprint("\b[RND_SETUP]\b System disabled, missing spawn type!\n");
		QBUILTIN(qb::dprint, QSTR(67010, "........... System disabled, missing spawn type!\n"));
		// return ad_FALSE;
		return 0.0f;
		// if (self.ad_randomized > 0 && self.ad_th_randfunc) {
	}
	if ((E(G->self)->ad_randomized > 0.0f) && E(G->self)->ad_th_randfunc.bits ())
	{
		// self.ad_th_randfunc();
		QCALLD(E(G->self)->ad_th_randfunc);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_chaosmode.qc:735
float ad_health_checkrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_health_checkrandomizer, 1);
	float t0;
	// if (ad_check_randflags() == ad_FALSE) return ad_FALSE;
	F(OFS_RETURN) = qc::ad_check_randflags();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		return 0.0f;
	}
	// if (self.ad_randomized != 0) return ad_FALSE;
	if (E(G->self)->ad_randomized != 0.0f)
	{
		return 0.0f;
	}
	// if (ad_framecount > 0) return ad_FALSE;
	if (G->ad_framecount > 0.0f)
	{
		return 0.0f;
	}
	// if (deathmatch > 0) return ad_FALSE;
	if (G->deathmatch > 0.0f)
	{
		return 0.0f;
	}
	// ad_setup_randomseed();
	qc::ad_setup_randomseed();
	// if (self.spawnflags & ad_H_ROTTEN) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (ad_randomflags & ad_RND_NOHEALTHPACK) return ad_FALSE;
		if ((float)((int)G->ad_randomflags & (int)G->FL_MONSTER_) != 0.0f)
		{
			return 0.0f;
		}
		// ad_rnd_generateseeds(ad_RND_SEEDHEALTH);
		qc::ad_rnd_generateseeds(G->VR_ATT_DAGGER_);
		// if (self.ad_randomized < ad_RND_LOW) {
		if (E(G->self)->ad_randomized < G->IID_MULTI_ROCKET_)
		{
			// self.spawnflags = 1; // Ambush
			game::self ().set (&qfields::spawnflags, 1.0f);
			// self.origin = self.origin + '0 0 32';
			game::self ().set (&qfields::origin, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 32.0f));
			// if (ad_query_configflag(ad_SVR_ITEMOFFSET) == ad_FALSE) {
			F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_RELOADING_);
			if (F(OFS_RETURN) == G->cVR_OffHand)
			{
				// self.origin = self.origin + '16 16 0';
				game::self ().set (&qfields::origin, E(G->self)->origin + glm::vec3(16.0f, 16.0f, 0.0f));
			}
			// self.healamount = ad_HEAL_ROT;
			game::self ().set (&qfields::healamount, G->VR_GRAB_AMMO_POUCH_);
			// self.angles_y = floor(rint(random()*359));
			F(OFS_RETURN) = qbi::floor(qbi::rint(qbi::random() * 359.0f));
			QSETF(G->self, fld::angles_y, 449496, F(OFS_RETURN));
			// if (self.ad_randomupg > ad_RND_LOW) {
			if (E(G->self)->ad_randomupg > G->IID_MULTI_ROCKET_)
			{
				// self.classname = "monster_tarbaby";
				game::self ().set (&qfields::classname, game::Str (QSTR(53521, "monster_tarbaby")));
				// self.ad_th_randfunc = ad_monster_tarbaby;
				game::self ().set (&qfields::ad_th_randfunc, G->ad_monster_tarbaby);
				// if (self.ad_randomupg < ad_RND_LOW)
				if (E(G->self)->ad_randomupg < G->IID_MULTI_ROCKET_)
				{
					// self.spawnflags = self.spawnflags | ad_MON_TARBYLESSJUMP;
					game::self ().set (&qfields::spawnflags, (float)((int)E(G->self)->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
				}
				// ad_rnd_addpoison(ad_FALSE);
				qc::ad_rnd_addpoison(G->cVR_OffHand);
				// if (self.ad_poisonous) self.ad_exactskin = floor(2+(random()*4));
				if (E(G->self)->ad_poisonous != 0.0f)
				{
					t0 = qbi::random() * 4.0f;
					F(OFS_RETURN) = qbi::floor(2.0f + t0);
					game::self ().set (&qfields::ad_exactskin, F(OFS_RETURN));
				}
				// else {
				// self.classname = "monster_boil";
			}
			else
			{
				game::self ().set (&qfields::classname, game::Str (QSTR(57110, "monster_boil")));
				// self.ad_th_randfunc = ad_monster_boil;
				game::self ().set (&qfields::ad_th_randfunc, G->ad_monster_boil);
				// ad_rnd_displaydebug();
			}
		}
		qc::ad_rnd_displaydebug();
		// else if (self.spawnflags & ad_H_MEGA) {
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// precache_sound ((self.noise1 = ad_SOUND_ARTSUIT1));
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_ARTSUIT1));
		QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTSUIT1);
		// precache_sound ((self.noise2 = ad_SOUND_ARTSUIT2));
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_ARTSUIT2));
		QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTSUIT2);
	}
	// if (self.ad_randomized > 0 && self.ad_th_randfunc) {
	if ((E(G->self)->ad_randomized > 0.0f) && E(G->self)->ad_th_randfunc.bits ())
	{
		// self.ad_th_randfunc();
		QCALLD(E(G->self)->ad_th_randfunc);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_chaosmode.qc:808
float ad_ammo_checkrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ammo_checkrandomizer, 1);
	const Ent self = game::self ();
	// if (ad_check_randflags() == ad_FALSE) return ad_FALSE;
	F(OFS_RETURN) = qc::ad_check_randflags();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		return 0.0f;
	}
	// if (self.ad_randomized != 0) return ad_FALSE;
	if (self->ad_randomized != 0.0f)
	{
		return 0.0f;
	}
	// if (ad_framecount > 0) return ad_FALSE;
	if (G->ad_framecount > 0.0f)
	{
		return 0.0f;
	}
	// if (deathmatch > 0) return ad_FALSE;
	if (G->deathmatch > 0.0f)
	{
		return 0.0f;
	}
	// if (ad_randomammo >= ad_RND_MAXAMMOUP) return ad_FALSE;
	if (G->ad_randomammo >= G->AID_LAVA_NAILS_)
	{
		return 0.0f;
	}
	// ad_setup_randomseed();
	qc::ad_setup_randomseed();
	// if (self.classname == "item_shells" && !(self.spawnflags & ad_A_LARGE)) {
	if (QCPP_SEQ(self->classname, QSTR(51081, "item_shells")) && !(float)((int)self->spawnflags & (int)G->TRUE_))
	{
		// ad_rnd_generateseeds(ad_RND_SEEDAMMO);
		qc::ad_rnd_generateseeds(G->TRUE_);
		// if (self.ad_randomized < ad_RND_LOW) {
		if (self->ad_randomized < G->IID_MULTI_ROCKET_)
		{
			// ad_randomammo = ad_randomammo + 1;
			G->ad_randomammo = G->ad_randomammo + 1.0f;
			// self.spawnflags = self.spawnflags | ad_A_LARGE;
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->TRUE_));
		}
		// ad_rnd_displaydebug();
		qc::ad_rnd_displaydebug();
		// return ad_FALSE;
		return 0.0f;
	}
	// else if (self.classname == "item_cells" && !(self.spawnflags & ad_A_LARGE)) {
	if (QCPP_SEQ(self->classname, QSTR(51087, "item_cells")) && !(float)((int)self->spawnflags & (int)G->TRUE_))
	{
		// ad_rnd_generateseeds(ad_RND_SEEDAMMO);
		qc::ad_rnd_generateseeds(G->TRUE_);
		// if (self.ad_randomized < ad_RND_HIGH) {
		if (self->ad_randomized < G->ad_RND_HIGH)
		{
			// ad_randomammo = ad_randomammo + 1;
			G->ad_randomammo = G->ad_randomammo + 1.0f;
			// self.spawnflags = self.spawnflags | ad_A_LARGE;
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->TRUE_));
		}
		// ad_rnd_displaydebug();
		qc::ad_rnd_displaydebug();
		// return ad_FALSE;
		return 0.0f;
	}
	// else if (self.classname == "item_plasma" && !(self.spawnflags & ad_A_LARGE)) {
	if (QCPP_SEQ(self->classname, QSTR(51086, "item_plasma")) && !(float)((int)self->spawnflags & (int)G->TRUE_))
	{
		// ad_rnd_generateseeds(ad_RND_SEEDAMMO);
		qc::ad_rnd_generateseeds(G->TRUE_);
		// if (self.ad_randomized < ad_RND_HIGH) {
		if (self->ad_randomized < G->ad_RND_HIGH)
		{
			// ad_randomammo = ad_randomammo + 1;
			G->ad_randomammo = G->ad_randomammo + 1.0f;
			// self.spawnflags = self.spawnflags | ad_A_LARGE;
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->TRUE_));
		}
		// ad_rnd_displaydebug();
		qc::ad_rnd_displaydebug();
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_chaosmode.qc:866
float ad_armour_checkrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_armour_checkrandomizer, 1);
	float t0;
	// if (ad_check_randflags() == ad_FALSE) return ad_FALSE;
	F(OFS_RETURN) = qc::ad_check_randflags();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		return 0.0f;
	}
	// if (self.ad_randomized != 0) return ad_FALSE;
	if (E(G->self)->ad_randomized != 0.0f)
	{
		return 0.0f;
	}
	// if (ad_framecount > 0) return ad_FALSE;
	if (G->ad_framecount > 0.0f)
	{
		return 0.0f;
	}
	// if (deathmatch > 0) return ad_FALSE;
	if (G->deathmatch > 0.0f)
	{
		return 0.0f;
	}
	// ad_setup_randomseed();
	qc::ad_setup_randomseed();
	// if (self.classname == "item_armor1") {
	if (QCPP_SEQ(E(G->self)->classname, QSTR(51088, "item_armor1")))
	{
		// ad_rnd_generateseeds(ad_RND_SEEDARMOUR);
		qc::ad_rnd_generateseeds(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// if (self.ad_randomized < ad_RND_LOW) {
		if (E(G->self)->ad_randomized < G->IID_MULTI_ROCKET_)
		{
			// self.classname = "item_backpack_armour";
			game::self ().set (&qfields::classname, game::Str (QSTR(67011, "item_backpack_armour")));
			// self.ad_th_randfunc = ad_item_backpack_armour;
			game::self ().set (&qfields::ad_th_randfunc, G->ad_item_backpack_armour);
			// if (random() < 0.5) self.spawnflags = self.spawnflags | ad_BACKPACK_YELTYPE;
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				game::self ().set (&qfields::spawnflags, (float)((int)E(G->self)->spawnflags | (int)G->VR_ATT_DAGGER_));
				// else self.spawnflags = self.spawnflags | ad_BACKPACK_REDTYPE;
			}
			else
			{
				game::self ().set (&qfields::spawnflags, (float)((int)E(G->self)->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
				// else if (self.ad_randomized > ad_RND_HIGH) {
			}
		}
		else if (E(G->self)->ad_randomized > G->ad_RND_HIGH)
		{
			// self.classname = "item_armor2";
			game::self ().set (&qfields::classname, game::Str (QSTR(51089, "item_armor2")));
			// self.ad_th_randfunc = ad_item_armor2;
			game::self ().set (&qfields::ad_th_randfunc, G->ad_item_armor2);
		}
		// ad_rnd_displaydebug();
		qc::ad_rnd_displaydebug();
		// else if (self.classname == "item_armor2") {
	}
	else if (QCPP_SEQ(E(G->self)->classname, QSTR(51089, "item_armor2")))
	{
		// ad_rnd_generateseeds(ad_RND_SEEDARMOUR);
		qc::ad_rnd_generateseeds(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// if (self.ad_randomized < ad_RND_LOW) {
		if (E(G->self)->ad_randomized < G->IID_MULTI_ROCKET_)
		{
			// self.classname = "item_armor1";
			game::self ().set (&qfields::classname, game::Str (QSTR(51088, "item_armor1")));
			// self.ad_th_randfunc = ad_item_armor1;
			game::self ().set (&qfields::ad_th_randfunc, G->ad_item_armor1);
			// else if (self.ad_randomized > ad_RND_HIGH) {
		}
		else if (E(G->self)->ad_randomized > G->ad_RND_HIGH)
		{
			// self.classname = "item_armorInv";
			game::self ().set (&qfields::classname, game::Str (QSTR(51090, "item_armorInv")));
			// self.ad_th_randfunc = ad_item_armorInv;
			game::self ().set (&qfields::ad_th_randfunc, G->ad_item_armorInv);
		}
		// ad_rnd_displaydebug();
		qc::ad_rnd_displaydebug();
		// else if (self.classname == "item_armorInv") {
	}
	else if (QCPP_SEQ(E(G->self)->classname, QSTR(51090, "item_armorInv")))
	{
		// precache_sound ((self.noise1 = ad_SOUND_ARTBLASTBELT1));
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_ARTBLASTBELT1));
		QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTBLASTBELT1);
		// precache_sound ((self.noise2 = ad_SOUND_ARTBLASTBELT2));
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_ARTBLASTBELT2));
		QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTBLASTBELT2);
		// precache_sound ((self.noise3 = ad_SOUND_ARTBLASTBELT3));
		game::self ().set (&qfields::noise3, game::Str (G->ad_SOUND_ARTBLASTBELT3));
		QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTBLASTBELT3);
	}
	// if (self.ad_randomized > 0 && self.ad_th_randfunc) {
	if ((E(G->self)->ad_randomized > 0.0f) && E(G->self)->ad_th_randfunc.bits ())
	{
		// self.ad_th_randfunc();
		QCALLD(E(G->self)->ad_th_randfunc);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_chaosmode.qc:935
float ad_artifact_checkrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_artifact_checkrandomizer, 1);
	// if (ad_check_randflags() == ad_FALSE) return ad_FALSE;
	F(OFS_RETURN) = qc::ad_check_randflags();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		return 0.0f;
	}
	// if (self.ad_randomized != 0) return ad_FALSE;
	if (E(G->self)->ad_randomized != 0.0f)
	{
		return 0.0f;
	}
	// if (ad_framecount > 0) return ad_FALSE;
	if (G->ad_framecount > 0.0f)
	{
		return 0.0f;
	}
	// if (deathmatch > 0) return ad_FALSE;
	if (G->deathmatch > 0.0f)
	{
		return 0.0f;
	}
	// ad_setup_randomseed();
	qc::ad_setup_randomseed();
	// if (self.classname == "item_artifact_invisibility") {
	if (QCPP_SEQ(E(G->self)->classname, QSTR(53998, "item_artifact_invisibility")))
	{
		// ad_rnd_generateseeds(ad_RND_SEEDARTIFACT);
		qc::ad_rnd_generateseeds(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// if (self.ad_randomized < ad_RND_LOW) {
		if (E(G->self)->ad_randomized < G->IID_MULTI_ROCKET_)
		{
			// self.classname = "item_health";
			game::self ().set (&qfields::classname, game::Str (QSTR(54263, "item_health")));
			// self.ad_th_randfunc = ad_item_health;
			game::self ().set (&qfields::ad_th_randfunc, G->ad_item_health);
			// self.spawnflags = ad_H_MEGA;
			game::self ().set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
			// self.origin = self.origin + '0 0 24';
			game::self ().set (&qfields::origin, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 24.0f));
			// if (ad_query_configflag(ad_SVR_ITEMOFFSET) == ad_FALSE) {
			F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_RELOADING_);
			if (F(OFS_RETURN) == G->cVR_OffHand)
			{
				// self.origin = self.origin + '-16 -16 0';
				game::self ().set (&qfields::origin, E(G->self)->origin + glm::vec3(-16.0f, -16.0f, 0.0f));
			}
			// else if (self.ad_randomized > ad_RND_HIGH) {
		}
		else if (E(G->self)->ad_randomized > G->ad_RND_HIGH)
		{
			// self.classname = "item_artifact_super_damage";
			game::self ().set (&qfields::classname, game::Str (QSTR(54001, "item_artifact_super_damage")));
			// self.ad_th_randfunc = ad_item_artifact_super_damage;
			game::self ().set (&qfields::ad_th_randfunc, G->ad_item_artifact_super_damage);
		}
		// ad_rnd_displaydebug();
		qc::ad_rnd_displaydebug();
		// else if (self.classname == "item_artifact_envirosuit") {
	}
	else if (QCPP_SEQ(E(G->self)->classname, QSTR(53999, "item_artifact_envirosuit")))
	{
		// ad_rnd_generateseeds(ad_RND_SEEDARTIFACT);
		qc::ad_rnd_generateseeds(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// if (self.ad_randomized < ad_RND_LOW) {
		if (E(G->self)->ad_randomized < G->IID_MULTI_ROCKET_)
		{
			// self.classname = "item_health";
			game::self ().set (&qfields::classname, game::Str (QSTR(54263, "item_health")));
			// self.ad_th_randfunc = ad_item_health;
			game::self ().set (&qfields::ad_th_randfunc, G->ad_item_health);
			// self.spawnflags = ad_H_MEGA;
			game::self ().set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
			// self.origin = self.origin + '0 0 24';
			game::self ().set (&qfields::origin, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 24.0f));
			// if (ad_query_configflag(ad_SVR_ITEMOFFSET) == ad_FALSE) {
			F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_RELOADING_);
			if (F(OFS_RETURN) == G->cVR_OffHand)
			{
				// self.origin = self.origin + '-16 -16 0';
				game::self ().set (&qfields::origin, E(G->self)->origin + glm::vec3(-16.0f, -16.0f, 0.0f));
			}
			// else if (self.ad_randomized > ad_RND_HIGH) {
		}
		else if (E(G->self)->ad_randomized > G->ad_RND_HIGH)
		{
			// self.classname = "item_artifact_invulnerability";
			game::self ().set (&qfields::classname, game::Str (QSTR(53997, "item_artifact_invulnerability")));
			// self.ad_th_randfunc = ad_item_artifact_invulnerability;
			game::self ().set (&qfields::ad_th_randfunc, G->ad_item_artifact_invulnerability);
			// else {
			// precache_sound (ad_SOUND_ARTJUMPBOOTS1);
		}
		else
		{
			QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTJUMPBOOTS1);
			// precache_sound (ad_SOUND_ARTJUMPBOOTS2);
			QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTJUMPBOOTS2);
			// precache_sound (ad_SOUND_ARTJUMPBOOTS3A); // First jump
			QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTJUMPBOOTS3A);
			// precache_sound (ad_SOUND_ARTJUMPBOOTS3B); // Second
			QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTJUMPBOOTS3B);
			// precache_sound (ad_SOUND_ARTJUMPBOOTS3C); // No more
			QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTJUMPBOOTS3C);
			// ad_rnd_displaydebug();
		}
		qc::ad_rnd_displaydebug();
		// else if (self.classname == "item_artifact_invulnerability") {
	}
	else if (QCPP_SEQ(E(G->self)->classname, QSTR(53997, "item_artifact_invulnerability")))
	{
		// precache_sound (ad_SOUND_ARTLSHIELD1);
		QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTLSHIELD1);
		// precache_sound (ad_SOUND_ARTLSHIELD2);
		QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTLSHIELD2);
		// precache_sound (ad_SOUND_ARTLSHIELD3);
		QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTLSHIELD3);
		// else if (self.classname == "item_artifact_super_damage") {
	}
	else if (QCPP_SEQ(E(G->self)->classname, QSTR(54001, "item_artifact_super_damage")))
	{
		// precache_sound (ad_SOUND_ARTBLASTBELT1);
		QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTBLASTBELT1);
		// precache_sound (ad_SOUND_ARTBLASTBELT2);
		QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTBLASTBELT2);
		// precache_sound (ad_SOUND_ARTBLASTBELT3);
		QBUILTIN(qb::precache_sound, G->ad_SOUND_ARTBLASTBELT3);
	}
	// if (self.ad_randomized > 0 && self.ad_th_randfunc) {
	if ((E(G->self)->ad_randomized > 0.0f) && E(G->self)->ad_th_randfunc.bits ())
	{
		// self.ad_th_randfunc();
		QCALLD(E(G->self)->ad_th_randfunc);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_chaosmode.qc:1034
void ad_rnd_dogfamily ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_dogfamily, 6);
	const Ent self = game::self ();
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 0;
	self.set (&qfields::ad_randomindex, 0.0f);
	// ad_randomrange = '10 30 70';
	ad_randomrange = glm::vec3(10.0f, 30.0f, 70.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber(ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_scorpion";
		self.set (&qfields::classname, game::Str (QSTR(57083, "monster_scorpion")));
		// self.ad_th_randfunc = ad_monster_scorpion;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_scorpion);
		// if (self.ad_randompoison < ad_RND_MIDDLE)
		if (!(self->ad_randompoison < G->MG3_BASE_HEALTH_)) goto s449911;
		// self.spawnflags = self.spawnflags | ad_MON_SCORPION_STINGER;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_voreling";
		self.set (&qfields::classname, game::Str (QSTR(57081, "monster_voreling")));
		// self.ad_th_randfunc = ad_monster_voreling;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_voreling);
		// if (self.ad_randompoison < ad_RND_MIDDLE)
		if (!(self->ad_randompoison < G->MG3_BASE_HEALTH_)) goto s449911;
		// self.spawnflags = self.spawnflags | ad_MON_VORELING_LARGE;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// self.classname = "monster_spider";
		self.set (&qfields::classname, game::Str (QSTR(57080, "monster_spider")));
		// self.ad_th_randfunc = ad_monster_spider;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_spider);
		// if (self.ad_randompoison < ad_RND_MIDDLE)
		if (!(self->ad_randompoison < G->MG3_BASE_HEALTH_)) goto s449911;
		// self.spawnflags = self.spawnflags | ad_MON_SPIDER_LARGE;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
		// };
		return;
	}
	// self.classname = "monster_dog";
	self.set (&qfields::classname, game::Str (QSTR(53519, "monster_dog")));
	// self.ad_th_randfunc = ad_monster_dog;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_dog);
	// ad_rnd_addpoison(ad_FALSE);
	qc::ad_rnd_addpoison(G->cVR_OffHand);
	// };
s449911:
}

// ad/ad_chaosmode.qc:1068
void ad_rnd_fishfamily ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_fishfamily, 6);
	const Ent self = game::self ();
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 1;
	self.set (&qfields::ad_randomindex, 1.0f);
	// ad_randomrange = '10 20 60';
	ad_randomrange = glm::vec3(10.0f, 20.0f, 60.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber(ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_tarbaby";
		self.set (&qfields::classname, game::Str (QSTR(53521, "monster_tarbaby")));
		// self.ad_th_randfunc = ad_monster_tarbaby;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_tarbaby);
		// self.spawnflags = self.spawnflags | ad_MON_TARBYLESSJUMP;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_zombie";
		self.set (&qfields::classname, game::Str (QSTR(53635, "monster_zombie")));
		// self.ad_th_randfunc = ad_monster_zombie;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_zombie);
		// ad_rnd_resetzombieflags();
		qc::ad_rnd_resetzombieflags();
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// self.classname = "monster_eel";
		self.set (&qfields::classname, game::Str (QSTR(53522, "monster_eel")));
		// self.ad_th_randfunc = ad_monster_eel;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_eel);
		// self.spawnflags = self.spawnflags | ad_MON_LIQUIDBLOCK;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// };
		return;
	}
	// self.classname = "monster_fish";
	self.set (&qfields::classname, game::Str (QSTR(53523, "monster_fish")));
	// self.ad_th_randfunc = ad_monster_fish;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_fish);
	// ad_rnd_addpoison(ad_FALSE);
	qc::ad_rnd_addpoison(G->cVR_OffHand);
	// };
}

// ad/ad_chaosmode.qc:1100
void ad_rnd_armyfamily ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_armyfamily, 6);
	const Ent self = game::self ();
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 2;
	self.set (&qfields::ad_randomindex, 2.0f);
	// ad_randomrange = '10 50 70';
	ad_randomrange = glm::vec3(10.0f, 50.0f, 70.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber(ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_army_plasma";
		self.set (&qfields::classname, game::Str (QSTR(57090, "monster_army_plasma")));
		// self.ad_th_randfunc = ad_monster_army_plasma;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_army_plasma);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// if (self.ad_randompoison < ad_RND_MIDDLE) {
		if (self->ad_randompoison < G->MG3_BASE_HEALTH_)
		{
			// self.classname = "monster_army_grenade";
			self.set (&qfields::classname, game::Str (QSTR(57085, "monster_army_grenade")));
			// self.ad_th_randfunc = ad_monster_army_grenade;
			self.set (&qfields::ad_th_randfunc, G->ad_monster_army_grenade);
			// else {
			goto s450014;
		}
		// self.classname = "monster_jim";
		self.set (&qfields::classname, game::Str (QSTR(57088, "monster_jim")));
		// self.ad_th_randfunc = ad_monster_jim;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_jim);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// if (self.ad_randompoison > ad_RND_LOW) {
		if (self->ad_randompoison > G->IID_MULTI_ROCKET_)
		{
			// self.classname = "monster_army_rocket";
			self.set (&qfields::classname, game::Str (QSTR(57089, "monster_army_rocket")));
			// self.ad_th_randfunc = ad_monster_army_rocket;
			self.set (&qfields::ad_th_randfunc, G->ad_monster_army_rocket);
			// else {
			goto s450014;
		}
		// self.classname = "monster_jim";
		self.set (&qfields::classname, game::Str (QSTR(57088, "monster_jim")));
		// self.ad_th_randfunc = ad_monster_jim;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_jim);
		// self.spawnflags = self.spawnflags | ad_MON_JIM_ROCKET;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// };
		return;
	}
	// self.classname = "monster_army";
	self.set (&qfields::classname, game::Str (QSTR(53651, "monster_army")));
	// self.ad_th_randfunc = ad_monster_army;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_army);
	// ad_rnd_addpoison(ad_FALSE);
	qc::ad_rnd_addpoison(G->cVR_OffHand);
	// };
s450014:
}

// ad/ad_chaosmode.qc:1141
void ad_rnd_zombiefamily ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_zombiefamily, 6);
	const Ent self = game::self ();
	int t3;
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 3;
	self.set (&qfields::ad_randomindex, 3.0f);
	// ad_randomrange = '10 40 70';
	ad_randomrange = glm::vec3(10.0f, 40.0f, 70.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber(ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_tarbaby";
		self.set (&qfields::classname, game::Str (QSTR(53521, "monster_tarbaby")));
		// self.ad_th_randfunc = ad_monster_tarbaby;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_tarbaby);
		// self.spawnflags = self.spawnflags | ad_MON_TARBYLESSJUMP;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// self.ad_poisonous = ad_TRUE;
		self.set (&qfields::ad_poisonous, G->TRUE_);
		// self.ad_exactskin = floor(2+(random()*4));
		t3 = QI(qbi::random() * 4.0f);
		F(OFS_RETURN) = qbi::floor(2.0f + QF(t3));
		self.set (&qfields::ad_exactskin, F(OFS_RETURN));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_boil";
		self.set (&qfields::classname, game::Str (QSTR(57110, "monster_boil")));
		// self.ad_th_randfunc = ad_monster_boil;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_boil);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// self.classname = "monster_zombiek";
		self.set (&qfields::classname, game::Str (QSTR(57077, "monster_zombiek")));
		// self.ad_th_randfunc = ad_monster_zombiek;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_zombiek);
		// ad_rnd_addpoison(ad_FALSE);
		qc::ad_rnd_addpoison(G->cVR_OffHand);
		// };
		return;
	}
	// if (self.ad_randompoison < ad_RND_MIDDLE) {
	if (self->ad_randompoison < G->MG3_BASE_HEALTH_)
	{
		// self.classname = "monster_zombie";
		self.set (&qfields::classname, game::Str (QSTR(53635, "monster_zombie")));
		// self.ad_th_randfunc = ad_monster_zombie;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_zombie);
		// ad_rnd_resetzombieflags();
		qc::ad_rnd_resetzombieflags();
		// };
		return;
	}
	// self.classname = "monster_mummy";
	self.set (&qfields::classname, game::Str (QSTR(53721, "monster_mummy")));
	// self.ad_th_randfunc = ad_monster_mummy;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_mummy);
	// };
}

// ad/ad_chaosmode.qc:1179
void ad_rnd_knightfamily ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_knightfamily, 6);
	const Ent self = game::self ();
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 4;
	self.set (&qfields::ad_randomindex, 4.0f);
	// ad_randomrange = '10 40 70';
	ad_randomrange = glm::vec3(10.0f, 40.0f, 70.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber(ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_death_guard";
		self.set (&qfields::classname, game::Str (QSTR(57111, "monster_death_guard")));
		// self.ad_th_randfunc = ad_monster_death_guard;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_death_guard);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_dcrossbow";
		self.set (&qfields::classname, game::Str (QSTR(57078, "monster_dcrossbow")));
		// self.ad_th_randfunc = ad_monster_dcrossbow;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_dcrossbow);
		// if (self.ad_randomupg < ad_RND_LOW)
		if (self->ad_randomupg < G->IID_MULTI_ROCKET_)
		{
			// self.spawnflags = self.spawnflags | ad_MON_DCROSSSNIPER;
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
		}
		// ad_rnd_addpoison(ad_FALSE);
		qc::ad_rnd_addpoison(G->cVR_OffHand);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// self.classname = "monster_dguard";
		self.set (&qfields::classname, game::Str (QSTR(57079, "monster_dguard")));
		// self.ad_th_randfunc = ad_monster_dguard;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_dguard);
		// ad_rnd_addpoison(ad_FALSE);
		qc::ad_rnd_addpoison(G->cVR_OffHand);
		// };
		return;
	}
	// self.classname = "monster_knight";
	self.set (&qfields::classname, game::Str (QSTR(53524, "monster_knight")));
	// self.ad_th_randfunc = ad_monster_knight;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_knight);
	// if (self.ad_randompoison < ad_RND_LOW) {
	if (self->ad_randompoison < G->IID_MULTI_ROCKET_)
	{
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// self.spawnflags = self.spawnflags | ad_MON_STATUE | ad_MON_NOTFROZEN;
		self.set (&qfields::spawnflags, (float)((int)(float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_) | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// };
		return;
	}
	// ad_rnd_addpoison(ad_FALSE);
	qc::ad_rnd_addpoison(G->cVR_OffHand);
	// if (!self.ad_poisonous) self.ad_exactskin = -1;
	if (!QI(self->ad_poisonous))
	{
		self.set (&qfields::ad_exactskin, -1.0f);
	}
	// };
}

// ad/ad_chaosmode.qc:1222
void ad_rnd_enforcerfamily ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_enforcerfamily, 6);
	const Ent self = game::self ();
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 5;
	self.set (&qfields::ad_randomindex, 5.0f);
	// ad_randomrange = '5 40 60';
	ad_randomrange = glm::vec3(5.0f, 40.0f, 60.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber(ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_deflector";
		self.set (&qfields::classname, game::Str (QSTR(57093, "monster_deflector")));
		// self.ad_th_randfunc = ad_monster_deflector;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_deflector);
		// if (self.ad_randompoison < ad_RND_LOW)
		if (!(self->ad_randompoison < G->IID_MULTI_ROCKET_)) goto s450194;
		// self.spawnflags = self.spawnflags | ad_MON_DEFLECTOR_PLASMA;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_eliminator";
		self.set (&qfields::classname, game::Str (QSTR(57091, "monster_eliminator")));
		// self.ad_th_randfunc = ad_monster_eliminator;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_eliminator);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// if (self.ad_randompoison < ad_RND_LOW) {
		if (self->ad_randompoison < G->IID_MULTI_ROCKET_)
		{
			// self.classname = "monster_centurion";
			self.set (&qfields::classname, game::Str (QSTR(57098, "monster_centurion")));
			// self.ad_th_randfunc = ad_monster_centurion;
			self.set (&qfields::ad_th_randfunc, G->ad_monster_centurion);
			// else {
			goto s450194;
		}
		// self.classname = "monster_defender";
		self.set (&qfields::classname, game::Str (QSTR(57086, "monster_defender")));
		// self.ad_th_randfunc = ad_monster_defender;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_defender);
		// };
		return;
	}
	// if (self.ad_randompoison < ad_RND_LOW) {
	if (self->ad_randompoison < G->IID_MULTI_ROCKET_)
	{
		// self.classname = "monster_pyro";
		self.set (&qfields::classname, game::Str (QSTR(57092, "monster_pyro")));
		// self.ad_th_randfunc = ad_monster_pyro;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_pyro);
		// };
		return;
	}
	// self.classname = "monster_enforcer";
	self.set (&qfields::classname, game::Str (QSTR(53646, "monster_enforcer")));
	// self.ad_th_randfunc = ad_monster_enforcer;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_enforcer);
	// ad_rnd_addpoison(ad_FALSE);
	qc::ad_rnd_addpoison(G->cVR_OffHand);
	// };
s450194:
}

// ad/ad_chaosmode.qc:1264
void ad_rnd_wizardfamily ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_wizardfamily, 6);
	const Ent self = game::self ();
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 6;
	self.set (&qfields::ad_randomindex, 6.0f);
	// ad_randomrange = '5 40 70';
	ad_randomrange = glm::vec3(5.0f, 40.0f, 70.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber(ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_wraith";
		self.set (&qfields::classname, game::Str (QSTR(53869, "monster_wraith")));
		// self.ad_th_randfunc = ad_monster_wraith;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_wraith);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y)  {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_gargoyle";
		self.set (&qfields::classname, game::Str (QSTR(57096, "monster_gargoyle")));
		// self.ad_th_randfunc = ad_monster_gargoyle;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_gargoyle);
		// ad_rnd_addpoison(ad_FALSE);
		qc::ad_rnd_addpoison(G->cVR_OffHand);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// self.classname = "monster_gaunt";
		self.set (&qfields::classname, game::Str (QSTR(57097, "monster_gaunt")));
		// self.ad_th_randfunc = ad_monster_gaunt;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_gaunt);
		// ad_rnd_addpoison(ad_FALSE);
		qc::ad_rnd_addpoison(G->cVR_OffHand);
		// };
		return;
	}
	// self.classname = "monster_wizard";
	self.set (&qfields::classname, game::Str (QSTR(53633, "monster_wizard")));
	// self.ad_th_randfunc = ad_monster_wizard;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_wizard);
	// if (self.ad_randomupg < ad_RND_LOW)
	if (self->ad_randomupg < G->IID_MULTI_ROCKET_)
	{
		// self.spawnflags = self.spawnflags | ad_MON_WIZARD_ABOVE;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// ad_rnd_addpoison(ad_FALSE);
	qc::ad_rnd_addpoison(G->cVR_OffHand);
	// };
}

// ad/ad_chaosmode.qc:1296
void ad_rnd_tarbabyfamily ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_tarbabyfamily, 6);
	const Ent self = game::self ();
	int t3;
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 7;
	self.set (&qfields::ad_randomindex, 7.0f);
	// ad_randomrange = '10 30 50';
	ad_randomrange = glm::vec3(10.0f, 30.0f, 50.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber(ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_fumigator";
		self.set (&qfields::classname, game::Str (QSTR(57115, "monster_fumigator")));
		// self.ad_th_randfunc = ad_monster_fumigator;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_fumigator);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_sentinel";
		self.set (&qfields::classname, game::Str (QSTR(57126, "monster_sentinel")));
		// self.ad_th_randfunc = ad_monster_sentinel;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_sentinel);
		// ad_rnd_addpoison(ad_FALSE);
		qc::ad_rnd_addpoison(G->cVR_OffHand);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// self.classname = "monster_boil";
		self.set (&qfields::classname, game::Str (QSTR(57110, "monster_boil")));
		// self.ad_th_randfunc = ad_monster_boil;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_boil);
		// };
		return;
	}
	// self.classname = "monster_tarbaby";
	self.set (&qfields::classname, game::Str (QSTR(53521, "monster_tarbaby")));
	// self.ad_th_randfunc = ad_monster_tarbaby;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_tarbaby);
	// if (self.ad_randomupg < ad_RND_LOW)
	if (self->ad_randomupg < G->IID_MULTI_ROCKET_)
	{
		// self.spawnflags = self.spawnflags | ad_MON_TARBYLESSJUMP;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// ad_rnd_addpoison(ad_FALSE);
	qc::ad_rnd_addpoison(G->cVR_OffHand);
	// if (self.ad_poisonous) self.ad_exactskin = floor(2+(random()*4));
	if (self->ad_poisonous != 0.0f)
	{
		t3 = QI(qbi::random() * 4.0f);
		F(OFS_RETURN) = qbi::floor(2.0f + QF(t3));
		self.set (&qfields::ad_exactskin, F(OFS_RETURN));
	}
	// };
}

// ad/ad_chaosmode.qc:1328
void ad_rnd_ogrefamily ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_ogrefamily, 6);
	const Ent self = game::self ();
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 8;
	self.set (&qfields::ad_randomindex, 8.0f);
	// ad_randomrange = '30 60 80';
	ad_randomrange = glm::vec3(30.0f, 60.0f, 80.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber(ad_randomrange, self->ad_randomindex);
	// self.ad_idmins = ad_VEC_HULL2_MIN;
	self.set (&qfields::ad_idmins, G->VEC_HULL2_MIN_);
	// self.ad_idmaxs = ad_VEC_HULL2_MAX;
	self.set (&qfields::ad_idmaxs, G->VEC_HULL2_MAX_);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_hogreham";
		self.set (&qfields::classname, game::Str (QSTR(57099, "monster_hogreham")));
		// self.ad_th_randfunc = ad_monster_hogreham;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_hogreham);
		// if (self.ad_randompoison < ad_RND_MIDDLE)
		if (!(self->ad_randompoison < G->MG3_BASE_HEALTH_)) goto s450369;
		// self.spawnflags = self.spawnflags | ad_MON_HOGRE_METAL;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_hogremac";
		self.set (&qfields::classname, game::Str (QSTR(57095, "monster_hogremac")));
		// self.ad_th_randfunc = ad_monster_hogremac;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_hogremac);
		// if (self.ad_randompoison < ad_RND_MIDDLE)
		if (!(self->ad_randompoison < G->MG3_BASE_HEALTH_)) goto s450369;
		// self.spawnflags = self.spawnflags | ad_MON_HOGRE_METAL;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// self.classname = "monster_hogre";
		self.set (&qfields::classname, game::Str (QSTR(57094, "monster_hogre")));
		// self.ad_th_randfunc = ad_monster_hogre;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_hogre);
		// if (self.ad_randompoison < ad_RND_MIDDLE)
		if (!(self->ad_randompoison < G->MG3_BASE_HEALTH_)) goto s450369;
		// self.spawnflags = self.spawnflags | ad_MON_HOGRE_METAL;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// };
		return;
	}
	// self.classname = "monster_ogre";
	self.set (&qfields::classname, game::Str (QSTR(53624, "monster_ogre")));
	// self.ad_th_randfunc = ad_monster_ogre;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_ogre);
	// if (self.ad_randompoison < ad_RND_MIDDLE)
	if (self->ad_randompoison < G->MG3_BASE_HEALTH_)
	{
		// self.spawnflags = self.spawnflags | ad_MON_OGRE_GREEN;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// };
		return;
	}
	// self.spawnflags = self.spawnflags | ad_MON_OGRE_NAIL;
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
	// };
s450369:
}

// ad/ad_chaosmode.qc:1369
void ad_rnd_hknightfamily ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_hknightfamily, 6);
	const Ent self = game::self ();
	int t4 = I(86474); // (read before written on a path: the VM's slot)
	int t3;
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 9;
	self.set (&qfields::ad_randomindex, 9.0f);
	// ad_randomrange = '10 30 70';
	ad_randomrange = glm::vec3(10.0f, 30.0f, 70.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber(ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_dprince";
		self.set (&qfields::classname, game::Str (QSTR(57102, "monster_dprince")));
		// self.ad_th_randfunc = ad_monster_dprince;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_dprince);
		// if (self.ad_randompoison > ad_RND_LOW)
		if (!(self->ad_randompoison > G->IID_MULTI_ROCKET_)) goto s450429;
		// self.spawnflags = self.spawnflags | ad_MON_DPRINCE_FIRE;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_death_lord";
		self.set (&qfields::classname, game::Str (QSTR(57112, "monster_death_lord")));
		// self.ad_th_randfunc = ad_monster_death_lord;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_death_lord);
		// };
		return;
	}
	// else if (self.ad_randomized > ad_randomrange_z) {
	if (self->ad_randomized > ad_randomrange.z)
	{
		// self.classname = "monster_dfury";
		self.set (&qfields::classname, game::Str (QSTR(57100, "monster_dfury")));
		// self.ad_th_randfunc = ad_monster_dfury;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_dfury);
		// if (self.ad_randomupg < ad_RND_LOW) self.jump_flag = -1;
		if (self->ad_randomupg < G->IID_MULTI_ROCKET_)
		{
			self.set (&qfields::jump_flag, -1.0f);
		}
		// ad_rnd_addpoison(ad_FALSE);
		qc::ad_rnd_addpoison(G->cVR_OffHand);
		// };
		return;
	}
	// self.classname = "monster_dknight";
	self.set (&qfields::classname, game::Str (QSTR(53864, "monster_dknight")));
	// self.ad_th_randfunc = ad_monster_dknight;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_dknight);
	// ad_rnd_addpoison(ad_RND_LOW);
	qc::ad_rnd_addpoison(G->IID_MULTI_ROCKET_);
	// if (!self.ad_poisonous && self.ad_randomupg > ad_RND_LOW)
	t3 = QI(!self->ad_poisonous);
	if (t3)
	{
		t4 = QI(self->ad_randomupg > G->IID_MULTI_ROCKET_);
	}
	if (QF(t3) && QF(t4))
	{
		// self.ad_exactskin = 1;  // Red skin
		self.set (&qfields::ad_exactskin, 1.0f);
	}
	// };
s450429:
}

// ad/ad_chaosmode.qc:1404
void ad_rnd_demonfamily ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_demonfamily, 6);
	const Ent self = game::self ();
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 10;
	self.set (&qfields::ad_randomindex, 10.0f);
	// ad_randomrange = '10 30 60';
	ad_randomrange = glm::vec3(10.0f, 30.0f, 60.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber(ad_randomrange, self->ad_randomindex);
	// self.ad_idmins = ad_VEC_HULL2_MIN;
	self.set (&qfields::ad_idmins, G->VEC_HULL2_MIN_);
	// self.ad_idmaxs = ad_VEC_HULL2_MAX;
	self.set (&qfields::ad_idmaxs, G->VEC_HULL2_MAX_);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_golem";
		self.set (&qfields::classname, game::Str (QSTR(53867, "monster_golem")));
		// self.ad_th_randfunc = ad_monster_golem;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_golem);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_minotaur";
		self.set (&qfields::classname, game::Str (QSTR(57103, "monster_minotaur")));
		// self.ad_th_randfunc = ad_monster_minotaur;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_minotaur);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// self.classname = "monster_drole";
		self.set (&qfields::classname, game::Str (QSTR(57104, "monster_drole")));
		// self.ad_th_randfunc = ad_monster_drole;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_drole);
		// };
		return;
	}
	// self.classname = "monster_demon1";
	self.set (&qfields::classname, game::Str (QSTR(53520, "monster_demon1")));
	// self.ad_th_randfunc = ad_monster_demon1;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_demon1);
	// ad_rnd_addpoison(ad_RND_LOW);
	qc::ad_rnd_addpoison(G->IID_MULTI_ROCKET_);
	// };
}

// ad/ad_chaosmode.qc:1435
void ad_rnd_shalrathfamily ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_shalrathfamily, 6);
	const Ent self = game::self ();
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 11;
	self.set (&qfields::ad_randomindex, 11.0f);
	// ad_randomrange = '30 70 100';
	ad_randomrange = glm::vec3(30.0f, 70.0f, 100.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber(ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_skullwiz";
		self.set (&qfields::classname, game::Str (QSTR(53868, "monster_skullwiz")));
		// self.ad_th_randfunc = ad_monster_skullwiz;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_skullwiz);
		// self.spawnflags = self.spawnflags | ad_MON_SKULLWIZ_GUARDIAN;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_dsergeant";
		self.set (&qfields::classname, game::Str (QSTR(57101, "monster_dsergeant")));
		// self.ad_th_randfunc = ad_monster_dsergeant;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_dsergeant);
		// ad_rnd_addpoison(ad_RND_LOW);
		qc::ad_rnd_addpoison(G->IID_MULTI_ROCKET_);
		// };
		return;
	}
	// self.classname = "monster_shalrath";
	self.set (&qfields::classname, game::Str (QSTR(53653, "monster_shalrath")));
	// self.ad_th_randfunc = ad_monster_shalrath;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_shalrath);
	// ad_rnd_addpoison(ad_RND_LOW);
	qc::ad_rnd_addpoison(G->IID_MULTI_ROCKET_);
	// };
}

// ad/ad_chaosmode.qc:1461
void ad_rnd_shamblerfamily ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_shamblerfamily, 6);
	const Ent self = game::self ();
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 12;
	self.set (&qfields::ad_randomindex, 12.0f);
	// ad_randomrange = '30 60 70';
	ad_randomrange = glm::vec3(30.0f, 60.0f, 70.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber(ad_randomrange, self->ad_randomindex);
	// self.ad_idmins = ad_VEC_HULL2_MIN;
	self.set (&qfields::ad_idmins, G->VEC_HULL2_MIN_);
	// self.ad_idmaxs = ad_VEC_HULL2_MAX;
	self.set (&qfields::ad_idmaxs, G->VEC_HULL2_MAX_);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_boglord";
		self.set (&qfields::classname, game::Str (QSTR(57109, "monster_boglord")));
		// self.ad_th_randfunc = ad_monster_boglord;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_boglord);
		// if (self.health <= 1) self.health = 900;
		if (!(self->health <= 1.0f)) goto s450566;
		self.set (&qfields::health, 900.0f);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_justice";
		self.set (&qfields::classname, game::Str (QSTR(57119, "monster_justice")));
		// self.ad_th_randfunc = ad_monster_justice;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_justice);
		// self.ad_exactskin = floor(random()*2);
		F(OFS_RETURN) = qbi::floor(qbi::random() * 2.0f);
		self.set (&qfields::ad_exactskin, F(OFS_RETURN));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// self.classname = "monster_nour";
		self.set (&qfields::classname, game::Str (QSTR(57121, "monster_nour")));
		// self.ad_th_randfunc = ad_monster_nour;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_nour);
		// if (self.health <= 1) self.health = 800;
		if (self->health <= 1.0f)
		{
			self.set (&qfields::health, 800.0f);
		}
		// self.ad_attack_chance = 0.7;
		self.set (&qfields::ad_attack_chance, 0.699999988f);
		// };
		return;
	}
	// self.classname = "monster_shambler";
	self.set (&qfields::classname, game::Str (QSTR(53630, "monster_shambler")));
	// self.ad_th_randfunc = ad_monster_shambler;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_shambler);
	// if (self.ad_randompoison < ad_RND_LOW)
	if (self->ad_randompoison < G->IID_MULTI_ROCKET_)
	{
		// self.ad_attack_sniper = ad_TRUE;
		self.set (&qfields::ad_attack_sniper, G->TRUE_);
	}
	// };
s450566:
}

// ad/ad_chaosmode.qc:1502
void ad_rnd_bboxspawns ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_bboxspawns, 3);
	const Ent self = game::self ();
	// if (self.classname == "monster_enforcer") {
	if (QCPP_SEQ(self->classname, QSTR(53646, "monster_enforcer")))
	{
		// self.ad_randombbox = ad_RND_BBOX1;
		self.set (&qfields::ad_randombbox, G->TRUE_);
		// ad_rnd_resethealth(ad_HP_MONENFORCER);
		qc::ad_rnd_resethealth(G->VR_TD_FROM_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// else if (self.classname == "monster_zombie") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53635, "monster_zombie")))
	{
		// self.ad_randombbox = ad_RND_BBOX1;
		self.set (&qfields::ad_randombbox, G->TRUE_);
		// if (self.spawnflags & ad_MON_ZOMCRUCIFIED) return ad_FALSE;
		if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			I(OFS_RETURN) = I(616); return;
		}
		// ad_rnd_resethealth(ad_HP_MONZOMBIE);
		qc::ad_rnd_resethealth(G->VR_MELEE_TIPJUMP_);
		// ad_rnd_resetzombieflags();
		qc::ad_rnd_resetzombieflags();
		// else if (self.classname == "monster_tarbaby") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53521, "monster_tarbaby")))
	{
		// self.ad_randombbox = ad_RND_BBOX1;
		self.set (&qfields::ad_randombbox, G->TRUE_);
		// ad_rnd_resethealth(ad_HP_MONTARBABY);
		qc::ad_rnd_resethealth(G->VR_TD_FROM_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// else if (self.classname == "monster_knight") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53524, "monster_knight")))
	{
		// self.ad_randombbox = ad_RND_BBOX1;
		self.set (&qfields::ad_randombbox, G->TRUE_);
		// if (self.spawnflags & ad_MON_STATUE) return ad_FALSE;
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			I(OFS_RETURN) = I(616); return;
		}
		// ad_rnd_resethealth(ad_HP_MONKNIGHT);
		qc::ad_rnd_resethealth(G->VR_PROP_BREAK_HEALTH_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// else if (self.classname == "monster_hell_knight") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53638, "monster_hell_knight")))
	{
		// self.ad_randombbox = ad_RND_BBOX1;
		self.set (&qfields::ad_randombbox, G->TRUE_);
		// if (self.spawnflags & ad_MON_STATUE) return ad_FALSE;
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			I(OFS_RETURN) = I(616); return;
		}
		// if (self.spawnflags & ad_MON_POINT_KNIGHT) return ad_FALSE;
		if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			I(OFS_RETURN) = I(616); return;
		}
		// ad_rnd_resethealth(ad_HP_MONHELLK);
		qc::ad_rnd_resethealth(G->VR_THROW_MISSILE_SPEED_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// else if (self.classname == "monster_dog") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53519, "monster_dog")))
	{
		// self.ad_randombbox = ad_RND_BBOX2;
		self.set (&qfields::ad_randombbox, G->VR_ATT_DAGGER_);
		// ad_rnd_resethealth(ad_HP_MONDOG);
		qc::ad_rnd_resethealth(G->IID_ROCKETS_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// else if (self.classname == "monster_ogre") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53624, "monster_ogre")))
	{
		// self.ad_randombbox = ad_RND_BBOX2;
		self.set (&qfields::ad_randombbox, G->VR_ATT_DAGGER_);
		// ad_rnd_resethealth(ad_HP_MONOGRE);
		qc::ad_rnd_resethealth(G->MAX_CHARMER_DISTANCE_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// else if (self.classname == "monster_demon1") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53520, "monster_demon1")))
	{
		// self.ad_randombbox = ad_RND_BBOX2;
		self.set (&qfields::ad_randombbox, G->VR_ATT_DAGGER_);
		// ad_rnd_resethealth(ad_HP_MONDEMON1);
		qc::ad_rnd_resethealth(G->VR_GRENSHOT_KNOCK_MIN_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// else if (self.classname == "monster_shalrath") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53653, "monster_shalrath")))
	{
		// self.ad_randombbox = ad_RND_BBOX2;
		self.set (&qfields::ad_randombbox, G->VR_ATT_DAGGER_);
		// ad_rnd_resethealth(ad_HP_MONSHALRATH);
		qc::ad_rnd_resethealth(G->GH_HOLD_SPEED_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// else if (self.classname == "monster_shambler") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53630, "monster_shambler")))
	{
		// self.ad_randombbox = ad_RND_BBOX2;
		self.set (&qfields::ad_randombbox, G->VR_ATT_DAGGER_);
		// ad_rnd_resethealth(ad_HP_MONSHAMBLER);
		qc::ad_rnd_resethealth(G->VR_TRAILER_CLEAN_RADIUS_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// else if (self.classname == "monster_wizard") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53633, "monster_wizard")))
	{
		// ad_rnd_resethealth(ad_HP_MONWIZARD);
		qc::ad_rnd_resethealth(G->VR_TD_FROM_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds(G->cVR_OffHand);
		// ad_rnd_wizardfamily();
		qc::ad_rnd_wizardfamily();
		// else if (self.classname == "monster_fish") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53523, "monster_fish")))
	{
		// ad_rnd_resethealth(ad_HP_MONFISH);
		qc::ad_rnd_resethealth(G->IID_ROCKETS_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds(G->cVR_OffHand);
		// ad_rnd_fishfamily();
		qc::ad_rnd_fishfamily();
		// else if (self.classname == "monster_army") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53651, "monster_army")))
	{
		// ad_rnd_resethealth(ad_HP_MONARMY);
		qc::ad_rnd_resethealth(G->IID_LAVA_NAILGUN_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds(G->cVR_OffHand);
		// ad_rnd_armyfamily();
		qc::ad_rnd_armyfamily();
	}
	// if (self.ad_randombbox == ad_RND_BBOX1) {
	if (self->ad_randombbox == G->TRUE_)
	{
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds(G->cVR_OffHand);
		// if (self.ad_randomupg < 10) ad_rnd_armyfamily();
		if (self->ad_randomupg < 10.0f)
		{
			qc::ad_rnd_armyfamily();
			// else if (self.ad_randomupg < 30) ad_rnd_enforcerfamily();
		}
		else if (self->ad_randomupg < 30.0f)
		{
			qc::ad_rnd_enforcerfamily();
			// else if (self.ad_randomupg < 45) ad_rnd_zombiefamily();
		}
		else if (self->ad_randomupg < 45.0f)
		{
			qc::ad_rnd_zombiefamily();
			// else if (self.ad_randomupg < 65) ad_rnd_tarbabyfamily();
		}
		else if (self->ad_randomupg < 65.0f)
		{
			qc::ad_rnd_tarbabyfamily();
			// else if (self.ad_randomupg < 85) ad_rnd_knightfamily();
		}
		else if (self->ad_randomupg < 85.0f)
		{
			qc::ad_rnd_knightfamily();
			// else ad_rnd_hknightfamily();
		}
		else
		{
			qc::ad_rnd_hknightfamily();
			// else if (self.ad_randombbox == ad_RND_BBOX2) {
		}
	}
	else if (self->ad_randombbox == G->VR_ATT_DAGGER_)
	{
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds(G->cVR_OffHand);
		// if (self.ad_randomupg < 20) ad_rnd_dogfamily();
		if (self->ad_randomupg < 20.0f)
		{
			qc::ad_rnd_dogfamily();
			// else if (self.ad_randomupg < 40) ad_rnd_ogrefamily();
		}
		else if (self->ad_randomupg < 40.0f)
		{
			qc::ad_rnd_ogrefamily();
			// else if (self.ad_randomupg < 70) ad_rnd_demonfamily();
		}
		else if (self->ad_randomupg < 70.0f)
		{
			qc::ad_rnd_demonfamily();
			// else if (self.ad_randomupg < 85) ad_rnd_shalrathfamily();
		}
		else if (self->ad_randomupg < 85.0f)
		{
			qc::ad_rnd_shalrathfamily();
			// else ad_rnd_shamblerfamily();
		}
		else
		{
			qc::ad_rnd_shamblerfamily();
			// ad_rnd_displaydebug();
		}
	}
	qc::ad_rnd_displaydebug();
	// };
	QCPP_DONE(); return;
}

// ad/ad_chaosmode.qc:1655
void ad_rnd_familyspawns ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_familyspawns, 3);
	const Ent self = game::self ();
	// if (self.classname == "monster_dog") {
	if (QCPP_SEQ(self->classname, QSTR(53519, "monster_dog")))
	{
		// ad_rnd_resethealth(ad_HP_MONDOG);
		qc::ad_rnd_resethealth(G->IID_ROCKETS_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds(G->cVR_OffHand);
		// ad_rnd_dogfamily();
		qc::ad_rnd_dogfamily();
		// else if (self.classname == "monster_fish") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53523, "monster_fish")))
	{
		// ad_rnd_resethealth(ad_HP_MONFISH);
		qc::ad_rnd_resethealth(G->IID_ROCKETS_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds(G->cVR_OffHand);
		// ad_rnd_fishfamily();
		qc::ad_rnd_fishfamily();
		// else if (self.classname == "monster_army") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53651, "monster_army")))
	{
		// ad_rnd_resethealth(ad_HP_MONARMY);
		qc::ad_rnd_resethealth(G->IID_LAVA_NAILGUN_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds(G->cVR_OffHand);
		// ad_rnd_armyfamily();
		qc::ad_rnd_armyfamily();
		// else if (self.classname == "monster_zombie") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53635, "monster_zombie")))
	{
		// if (self.spawnflags & ad_MON_ZOMCRUCIFIED) return ad_FALSE;
		if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			I(OFS_RETURN) = I(616); return;
		}
		// ad_rnd_resethealth(ad_HP_MONZOMBIE);
		qc::ad_rnd_resethealth(G->VR_MELEE_TIPJUMP_);
		// ad_rnd_resetzombieflags();
		qc::ad_rnd_resetzombieflags();
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds(G->cVR_OffHand);
		// ad_rnd_zombiefamily();
		qc::ad_rnd_zombiefamily();
		// else if (self.classname == "monster_knight") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53524, "monster_knight")))
	{
		// if (self.spawnflags & ad_MON_STATUE) return ad_FALSE;
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			I(OFS_RETURN) = I(616); return;
		}
		// ad_rnd_resethealth(ad_HP_MONKNIGHT);
		qc::ad_rnd_resethealth(G->VR_PROP_BREAK_HEALTH_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds(G->cVR_OffHand);
		// ad_rnd_knightfamily();
		qc::ad_rnd_knightfamily();
		// else if (self.classname == "monster_enforcer") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53646, "monster_enforcer")))
	{
		// ad_rnd_resethealth(ad_HP_MONENFORCER);
		qc::ad_rnd_resethealth(G->VR_TD_FROM_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds(G->cVR_OffHand);
		// ad_rnd_enforcerfamily();
		qc::ad_rnd_enforcerfamily();
		// else if (self.classname == "monster_wizard") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53633, "monster_wizard")))
	{
		// ad_rnd_resethealth(ad_HP_MONWIZARD);
		qc::ad_rnd_resethealth(G->VR_TD_FROM_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds(G->cVR_OffHand);
		// ad_rnd_wizardfamily();
		qc::ad_rnd_wizardfamily();
		// else if (self.classname == "monster_tarbaby") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53521, "monster_tarbaby")))
	{
		// ad_rnd_resethealth(ad_HP_MONTARBABY);
		qc::ad_rnd_resethealth(G->VR_TD_FROM_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds(G->cVR_OffHand);
		// ad_rnd_tarbabyfamily();
		qc::ad_rnd_tarbabyfamily();
		// else if (self.classname == "monster_ogre") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53624, "monster_ogre")))
	{
		// ad_rnd_resethealth(ad_HP_MONOGRE);
		qc::ad_rnd_resethealth(G->MAX_CHARMER_DISTANCE_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds(G->cVR_OffHand);
		// ad_rnd_ogrefamily();
		qc::ad_rnd_ogrefamily();
		// else if (self.classname == "monster_hell_knight") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53638, "monster_hell_knight")))
	{
		// if (self.spawnflags & ad_MON_STATUE) return ad_FALSE;
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			I(OFS_RETURN) = I(616); return;
		}
		// if (self.spawnflags & ad_MON_POINT_KNIGHT) return ad_FALSE;
		if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			I(OFS_RETURN) = I(616); return;
		}
		// ad_rnd_resethealth(ad_HP_MONHELLK);
		qc::ad_rnd_resethealth(G->VR_THROW_MISSILE_SPEED_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds(G->cVR_OffHand);
		// ad_rnd_hknightfamily();
		qc::ad_rnd_hknightfamily();
		// else if (self.classname == "monster_demon1") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53520, "monster_demon1")))
	{
		// ad_rnd_resethealth(ad_HP_MONDEMON1);
		qc::ad_rnd_resethealth(G->VR_GRENSHOT_KNOCK_MIN_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds(G->cVR_OffHand);
		// ad_rnd_demonfamily();
		qc::ad_rnd_demonfamily();
		// else if (self.classname == "monster_shalrath") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53653, "monster_shalrath")))
	{
		// ad_rnd_resethealth(ad_HP_MONSHALRATH);
		qc::ad_rnd_resethealth(G->GH_HOLD_SPEED_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds(G->cVR_OffHand);
		// ad_rnd_shalrathfamily();
		qc::ad_rnd_shalrathfamily();
		// else if (self.classname == "monster_shambler") {
	}
	else if (QCPP_SEQ(self->classname, QSTR(53630, "monster_shambler")))
	{
		// ad_rnd_resethealth(ad_HP_MONSHAMBLER);
		qc::ad_rnd_resethealth(G->VR_TRAILER_CLEAN_RADIUS_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags();
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds(G->cVR_OffHand);
		// ad_rnd_shamblerfamily();
		qc::ad_rnd_shamblerfamily();
	}
	// ad_rnd_displaydebug();
	qc::ad_rnd_displaydebug();
	// };
	QCPP_DONE(); return;
}

// ad/ad_chaosmode.qc:1777
void ad_monster_gibrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_gibrandomizer, 1);
	const Ent self = game::self ();
	float ad_wpnupg;
	// if (ad_check_randflags() == ad_FALSE) return;
	F(OFS_RETURN) = qc::ad_check_randflags();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		return;
	}
	// if (!(self.ad_activate.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(self->ad_activate)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (self.ad_activate.ad_moditems & ad_IT_UPGRADE_AXE) return;
	if ((float)((int)E(self->ad_activate)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		return;
	}
	// self.ad_activate.ad_randomgibs = self.ad_activate.ad_randomgibs + 1;
	Ent (self->ad_activate).set (&qfields::ad_randomgibs, E(self->ad_activate)->ad_randomgibs + 1.0f);
	// ad_wpnupg = ad_rnd_upgwpnmax_shadowaxe();
	ad_wpnupg = qc::ad_rnd_upgwpnmax_shadowaxe();
	// if (self.ad_activate.ad_randomgibs < ad_wpnupg)
	if (E(self->ad_activate)->ad_randomgibs < ad_wpnupg)
	{
		// sprint(self.ad_activate, "You found an Axe Fragment\n");
		qc::sprint(QI(self->ad_activate.bits ()), QSTR(67045, "You found an Axe Fragment\n"));
		// };
		return;
	}
	// else if (self.ad_activate.ad_randomgibs == ad_wpnupg) {
	if (E(self->ad_activate)->ad_randomgibs == ad_wpnupg)
	{
		// self.ad_activate.items = self.ad_activate.items | ad_IT_AXE;
		Ent (self->ad_activate).set (&qfields::items, (float)((int)E(self->ad_activate)->items | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
		// self.ad_activate.ad_moditems = self.ad_activate.ad_moditems | ad_IT_UPGRADE_AXE;
		Ent (self->ad_activate).set (&qfields::ad_moditems, (float)((int)E(self->ad_activate)->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
		// ad_rnd_playsurprise(self.ad_activate, ad_RND_SURPRISEPOS);
		qc::ad_rnd_playsurprise(QI(self->ad_activate.bits ()), G->ad_RND_SURPRISEPOS);
		// ad_centerprint(self.ad_activate,"You got the Shadow Axe!!!\n");
		qc::ad_centerprint(QI(self->ad_activate.bits ()), QSTR(67046, "You got the Shadow Axe!!!\n"));
		// stuffcmd (self.ad_activate, "bf\n");
		qc::stuffcmd(QI(self->ad_activate.bits ()), QSTR(53897, "bf\n"));
		// self.ad_activate.weapon = ad_IT_AXE;
		Ent (self->ad_activate).set (&qfields::weapon, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// ad_W_SetCurrentAmmo(self.ad_activate);
		qc::ad_W_SetCurrentAmmo(QI(self->ad_activate.bits ()));
	}
	// };
}

// ad/ad_chaosmode.qc:1811
void ad_ammo_touchrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ammo_touchrandomizer, 1);
	const Ent self = game::self ();
	float ad_wpnupg;
	// if (ad_check_randflags() == ad_FALSE) return;
	F(OFS_RETURN) = qc::ad_check_randflags();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		return;
	}
	// if (!(other.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (!(self.spawnflags & ad_A_LARGE)) return;
	if (!QI((float)((int)self->spawnflags & (int)G->TRUE_)))
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_AMMOSHELLS) {
	if (self->ad_classtype == G->ad_CT_AMMOSHELLS)
	{
		// if (other.ad_moditems & ad_IT_UPGRADE_SSG) return;
		if ((float)((int)E(G->other)->ad_moditems & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			return;
		}
		// other.ad_randomshells = other.ad_randomshells + 1;
		Ent (G->other).set (&qfields::ad_randomshells, E(G->other)->ad_randomshells + 1.0f);
		// ad_wpnupg = ad_rnd_upgwpnmax_widowmaker();
		ad_wpnupg = qc::ad_rnd_upgwpnmax_widowmaker();
		// if (other.ad_randomshells < ad_wpnupg)
		if (E(G->other)->ad_randomshells < ad_wpnupg)
		{
			// sprint(other, "You found a Shotgun Fragment\n");
			qc::sprint(G->other.ofs (), QSTR(67047, "You found a Shotgun Fragment\n"));
			// else if (other.ad_randomshells == ad_wpnupg) {
			goto s451082;
		}
		if (!(E(G->other)->ad_randomshells == ad_wpnupg)) goto s451082;
		// other.items = other.items | ad_IT_SUPER_SHOTGUN;
		Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)G->VR_ATT_DAGGER_));
		// other.ad_moditems = other.ad_moditems | ad_IT_UPGRADE_SSG;
		Ent (G->other).set (&qfields::ad_moditems, (float)((int)E(G->other)->ad_moditems | (int)G->VR_ATT_DAGGER_));
		// ad_rnd_playsurprise(other, ad_RND_SURPRISEPOS);
		qc::ad_rnd_playsurprise(G->other.ofs (), G->ad_RND_SURPRISEPOS);
		// ad_centerprint(other,"You got the Widowmaker Shotgun!!!\n");
		qc::ad_centerprint(G->other.ofs (), QSTR(67048, "You got the Widowmaker Shotgun!!!\n"));
		// stuffcmd (other, "bf\n");
		qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
		// other.weapon = ad_IT_SUPER_SHOTGUN;
		Ent (G->other).set (&qfields::weapon, G->VR_ATT_DAGGER_);
		// ad_W_SetCurrentAmmo(other);
		qc::ad_W_SetCurrentAmmo(G->other.ofs ());
		// };
		return;
	}
	// else if (self.ad_classtype == ad_CT_AMMOCELLS) {
	if (self->ad_classtype == G->ad_CT_AMMOCELLS)
	{
		// if (other.ad_moditems & ad_IT_UPGRADE_LG) return;
		if ((float)((int)E(G->other)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			return;
		}
		// other.ad_randomcells = other.ad_randomcells + 1;
		Ent (G->other).set (&qfields::ad_randomcells, E(G->other)->ad_randomcells + 1.0f);
		// ad_wpnupg = ad_rnd_upgwpnmax_plasmagun();
		ad_wpnupg = qc::ad_rnd_upgwpnmax_plasmagun();
		// if (other.ad_randomcells < ad_wpnupg)
		if (E(G->other)->ad_randomcells < ad_wpnupg)
		{
			// sprint(other, "You found a Plasma Fragment\n");
			qc::sprint(G->other.ofs (), QSTR(67049, "You found a Plasma Fragment\n"));
			// };
			return;
		}
		// else if (other.ad_randomcells == ad_wpnupg) {
		if (E(G->other)->ad_randomcells == ad_wpnupg)
		{
			// other.items = other.items | ad_IT_LIGHTNING;
			Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
			// other.ad_moditems = other.ad_moditems | ad_IT_UPGRADE_LG;
			Ent (G->other).set (&qfields::ad_moditems, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
			// ad_rnd_playsurprise(other, ad_RND_SURPRISEPOS);
			qc::ad_rnd_playsurprise(G->other.ofs (), G->ad_RND_SURPRISEPOS);
			// ad_centerprint(other,"You got the Plasma Gun!!!\n");
			qc::ad_centerprint(G->other.ofs (), QSTR(67050, "You got the Plasma Gun!!!\n"));
			// stuffcmd (other, "bf\n");
			qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
			// other.weapon = ad_IT_LIGHTNING;
			Ent (G->other).set (&qfields::weapon, G->QVR_VRBITS0_OFFHAND_RELOADING_);
			// ad_W_SetCurrentAmmo(other);
			qc::ad_W_SetCurrentAmmo(G->other.ofs ());
		}
		// };
	}
s451082:
}

// ad/ad_chaosmode.qc:1871
void ad_health_touchrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_health_touchrandomizer, 1);
	const Ent self = game::self ();
	// if (ad_check_randflags() == ad_FALSE) return;
	F(OFS_RETURN) = qc::ad_check_randflags();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		return;
	}
	// if (!(other.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_HEALMEGA) {
	if (self->ad_classtype == G->ad_CT_HEALMEGA)
	{
		// self.ad_randomized = random();
		F(OFS_RETURN) = qbi::random();
		self.set (&qfields::ad_randomized, F(OFS_RETURN));
		// if (self.ad_randomized < ad_RND_NEGATIVE) {
		if (self->ad_randomized < G->ad_RND_NEGATIVE)
		{
			// sprint (other, "You got a mouldy MegaHealth!\n");
			qc::sprint(G->other.ofs (), QSTR(67051, "You got a mouldy MegaHealth!\n"));
			// self.ad_rotting_qty = 5;
			self.set (&qfields::ad_rotting_qty, 5.0f);
			// ad_rnd_playsurprise(other, ad_RND_SURPRISENEG);
			qc::ad_rnd_playsurprise(G->other.ofs (), G->ad_RND_SURPRISENEG);
			// };
			return;
		}
		// else if (self.ad_randomized > ad_RND_POSITIVE) {
		if (self->ad_randomized > G->ad_RND_POSITIVE)
		{
			// other.ad_rad_time = 1;
			Ent (G->other).set (&qfields::ad_rad_time, 1.0f);
			// other.ad_radsuit_finished = time + ad_POWERUP_TIMER;
			Ent (G->other).set (&qfields::ad_radsuit_finished, G->time + G->IID_LAVA_NAILGUN_);
			// other.items = other.items | ad_IT_SUIT;
			Ent (G->other).set (&qfields::items, (float)((int)E(G->other)->items | (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_));
			// sprint (other, "You got the Environment Suit\n");
			qc::sprint(G->other.ofs (), QSTR(67052, "You got the Environment Suit\n"));
			// stuffcmd (other, "bf\n");
			qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
			// ad_centerprint(other,"You also found the Environment Suit!\n");
			qc::ad_centerprint(G->other.ofs (), QSTR(67053, "You also found the Environment Suit!\n"));
			// ad_rnd_playsurprise(other, ad_RND_SURPRISEPOS);
			qc::ad_rnd_playsurprise(G->other.ofs (), G->ad_RND_SURPRISEPOS);
		}
		// };
	}
}

// ad/ad_chaosmode.qc:1904
void ad_armour_touchrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_armour_touchrandomizer, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_check_randflags() == ad_FALSE) return;
	F(OFS_RETURN) = qc::ad_check_randflags();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		return;
	}
	// if (!(other.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_ARMORINV) {
	if (self->ad_classtype == G->ad_CT_ARMORINV)
	{
		// self.ad_randomized = random();
		F(OFS_RETURN) = qbi::random();
		self.set (&qfields::ad_randomized, F(OFS_RETURN));
		// if (self.ad_randomized < ad_RND_NEGATIVE) {
		if (self->ad_randomized < G->ad_RND_NEGATIVE)
		{
			// self.armorvalue = 125 + (random()*50);
			t0 = qbi::random() * 50.0f;
			self.set (&qfields::armorvalue, 125.0f + t0);
			// self.netname = "used red armour";
			self.set (&qfields::netname, game::Str (QSTR(67054, "used red armour")));
			// ad_rnd_playsurprise(other, ad_RND_SURPRISENEG);
			qc::ad_rnd_playsurprise(G->other.ofs (), G->ad_RND_SURPRISENEG);
			// };
			return;
		}
		// else if (self.ad_randomized > ad_RND_POSITIVE) {
		if (self->ad_randomized > G->ad_RND_POSITIVE)
		{
			// other.ad_blastbelt_time = 1;
			Ent (G->other).set (&qfields::ad_blastbelt_time, 1.0f);
			// other.ad_blastbelt_volume = 1;
			Ent (G->other).set (&qfields::ad_blastbelt_volume, 1.0f);
			// other.ad_blastbelt_finished = time + ad_POWERUP_TIMER;
			Ent (G->other).set (&qfields::ad_blastbelt_finished, G->time + G->IID_LAVA_NAILGUN_);
			// other.ad_moditems = other.ad_moditems | ad_IT_ARTBLASTBELT;
			Ent (G->other).set (&qfields::ad_moditems, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
			// sprint (other, "You got the Blast Belt\n");
			qc::sprint(G->other.ofs (), QSTR(67055, "You got the Blast Belt\n"));
			// stuffcmd (other, "bf\n");
			qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
			// ad_centerprint(other,"You also found the Blast Belt!\n");
			qc::ad_centerprint(G->other.ofs (), QSTR(67056, "You also found the Blast Belt!\n"));
			// ad_rnd_playsurprise(other, ad_RND_SURPRISEPOS);
			qc::ad_rnd_playsurprise(G->other.ofs (), G->ad_RND_SURPRISEPOS);
		}
		// };
	}
}

// ad/ad_chaosmode.qc:1938
void ad_artifact_touchrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_artifact_touchrandomizer, 1);
	const Ent self = game::self ();
	// if (ad_check_randflags() == ad_FALSE) return;
	F(OFS_RETURN) = qc::ad_check_randflags();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		return;
	}
	// if (!(other.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)E(G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_ARTPENT) {
	if (self->ad_classtype == G->ad_CT_ARTPENT)
	{
		// self.ad_randomized = random();
		F(OFS_RETURN) = qbi::random();
		self.set (&qfields::ad_randomized, F(OFS_RETURN));
		// if (self.ad_randomized > ad_RND_POSITIVE) {
		if (!(self->ad_randomized > G->ad_RND_POSITIVE)) goto s451304;
		// other.ad_lavashield_time = 1;
		Ent (G->other).set (&qfields::ad_lavashield_time, 1.0f);
		// other.ad_lavashield_volume = 1;
		Ent (G->other).set (&qfields::ad_lavashield_volume, 1.0f);
		// other.ad_lavashield_finished = time + self.cnt;
		Ent (G->other).set (&qfields::ad_lavashield_finished, G->time + self->cnt);
		// other.ad_moditems = other.ad_moditems | ad_IT_ARTLAVASHIELD;
		Ent (G->other).set (&qfields::ad_moditems, (float)((int)E(G->other)->ad_moditems | (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
		// sprint (other, "You got the Aegis of Chthon\n");
		qc::sprint(G->other.ofs (), QSTR(67057, "You got the Aegis of Chthon\n"));
		// stuffcmd (other, "bf\n");
		qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
		// ad_centerprint(other,"You also found Aegis of Chthon!\n");
		qc::ad_centerprint(G->other.ofs (), QSTR(67058, "You also found Aegis of Chthon!\n"));
		// ad_rnd_playsurprise(other, ad_RND_SURPRISEPOS);
		qc::ad_rnd_playsurprise(G->other.ofs (), G->ad_RND_SURPRISEPOS);
		// };
		return;
	}
	// else if (self.ad_classtype == ad_CT_ARTQUAD) {
	if (self->ad_classtype == G->ad_CT_ARTQUAD)
	{
		// self.ad_randomized = random();
		F(OFS_RETURN) = qbi::random();
		self.set (&qfields::ad_randomized, F(OFS_RETURN));
		// if (self.ad_randomized > ad_RND_POSITIVE) {
		if (!(self->ad_randomized > G->ad_RND_POSITIVE)) goto s451304;
		// other.ad_blastbelt_time = 1;
		Ent (G->other).set (&qfields::ad_blastbelt_time, 1.0f);
		// other.ad_blastbelt_volume = 1;
		Ent (G->other).set (&qfields::ad_blastbelt_volume, 1.0f);
		// other.ad_blastbelt_finished = time + self.cnt;
		Ent (G->other).set (&qfields::ad_blastbelt_finished, G->time + self->cnt);
		// other.ad_moditems = other.ad_moditems | ad_IT_ARTBLASTBELT;
		Ent (G->other).set (&qfields::ad_moditems, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
		// sprint (other, "You got the Blast Belt\n");
		qc::sprint(G->other.ofs (), QSTR(67055, "You got the Blast Belt\n"));
		// stuffcmd (other, "bf\n");
		qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
		// ad_centerprint(other,"You also found the Blast Belt!\n");
		qc::ad_centerprint(G->other.ofs (), QSTR(67056, "You also found the Blast Belt!\n"));
		// ad_rnd_playsurprise(other, ad_RND_SURPRISEPOS);
		qc::ad_rnd_playsurprise(G->other.ofs (), G->ad_RND_SURPRISEPOS);
		// };
		return;
	}
	// else if (self.ad_classtype == ad_CT_ARTSUIT) {
	if (self->ad_classtype == G->ad_CT_ARTSUIT)
	{
		// self.ad_randomized = random();
		F(OFS_RETURN) = qbi::random();
		self.set (&qfields::ad_randomized, F(OFS_RETURN));
		// if (self.ad_randomized > ad_RND_POSITIVE) {
		if (self->ad_randomized > G->ad_RND_POSITIVE)
		{
			// other.ad_jumpboots_time = 1;
			Ent (G->other).set (&qfields::ad_jumpboots_time, 1.0f);
			// other.ad_jumpboots_airlvl = 0;
			Ent (G->other).set (&qfields::ad_jumpboots_airlvl, 0.0f);
			// other.ad_jumpboots_airmax = 1;
			Ent (G->other).set (&qfields::ad_jumpboots_airmax, 1.0f);
			// other.ad_jumpboots_height = ad_ART_JUMPHEIGHT;
			Ent (G->other).set (&qfields::ad_jumpboots_height, G->ad_ART_JUMPHEIGHT);
			// other.ad_jumpboots_forward = 0;
			Ent (G->other).set (&qfields::ad_jumpboots_forward, 0.0f);
			// other.ad_jumpboots_finished = time + self.cnt;
			Ent (G->other).set (&qfields::ad_jumpboots_finished, G->time + self->cnt);
			// other.ad_moditems = other.ad_moditems | ad_IT_ARTJUMPBOOTS;
			Ent (G->other).set (&qfields::ad_moditems, (float)((int)E(G->other)->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_));
			// sprint (other, "You got the Jump Boots\n");
			qc::sprint(G->other.ofs (), QSTR(67059, "You got the Jump Boots\n"));
			// stuffcmd (other, "bf\n");
			qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
			// ad_centerprint(other,"You also found the Jump Boots!\n");
			qc::ad_centerprint(G->other.ofs (), QSTR(67060, "You also found the Jump Boots!\n"));
			// ad_rnd_playsurprise(other, ad_RND_SURPRISEPOS);
			qc::ad_rnd_playsurprise(G->other.ofs (), G->ad_RND_SURPRISEPOS);
		}
		// };
	}
s451304:
}

// ad/ad_chaosmode.qc:1998
float ad_rnd_upgwpnmax_shadowaxe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_upgwpnmax_shadowaxe, 2);
	float ad_ret_val;
	// if (ad_skill == ad_SKILL_EASY) ad_ret_val = ad_RND_FRAGAXE;
	if (G->ad_skill == G->cVR_OffHand)
	{
		ad_ret_val = G->AID_LAVA_NAILS_;
		// else if (ad_skill == ad_SKILL_NORMAL) ad_ret_val = ad_RND_FRAGAXE+4;
	}
	else if (G->ad_skill == G->TRUE_)
	{
		ad_ret_val = 9.0f;
		// else ad_ret_val = ad_RND_FRAGAXE+8;
	}
	else
	{
		ad_ret_val = 13.0f;
		// if (ad_ret_val < 1) ad_ret_val = 1;
	}
	if (ad_ret_val < 1.0f)
	{
		ad_ret_val = 1.0f;
	}
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:2011
float ad_rnd_upgwpnmax_widowmaker ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_upgwpnmax_widowmaker, 2);
	float ad_ret_val;
	// if (ad_skill == ad_SKILL_EASY) ad_ret_val = ad_RND_FRAGSHELL;
	if (G->ad_skill == G->cVR_OffHand)
	{
		ad_ret_val = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		// else if (ad_skill == ad_SKILL_NORMAL) ad_ret_val = ad_RND_FRAGSHELL+1;
	}
	else if (G->ad_skill == G->TRUE_)
	{
		ad_ret_val = 4.0f;
		// else ad_ret_val = ad_RND_FRAGSHELL+2;
	}
	else
	{
		ad_ret_val = 5.0f;
		// if (ad_ret_val < 1) ad_ret_val = 1;
	}
	if (ad_ret_val < 1.0f)
	{
		ad_ret_val = 1.0f;
	}
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:2024
float ad_rnd_upgwpnmax_plasmagun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_upgwpnmax_plasmagun, 2);
	float ad_ret_val;
	// if (ad_skill == ad_SKILL_EASY) ad_ret_val = ad_RND_FRAGCELL;
	if (G->ad_skill == G->cVR_OffHand)
	{
		ad_ret_val = G->TRUE_;
		// else if (ad_skill == ad_SKILL_NORMAL) ad_ret_val = ad_RND_FRAGCELL+1;
	}
	else if (G->ad_skill == G->TRUE_)
	{
		ad_ret_val = 2.0f;
		// else ad_ret_val = ad_RND_FRAGCELL+2;
	}
	else
	{
		ad_ret_val = 3.0f;
		// if (ad_ret_val < 1) ad_ret_val = 1;
	}
	if (ad_ret_val < 1.0f)
	{
		ad_ret_val = 1.0f;
	}
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:2037
void ad_rnd_displaydebug ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_displaydebug, 2);
	const Ent self = game::self ();
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// dprint("\bRnd\b ");
	QBUILTIN(qb::dprint, QSTR(67061, "... "));
	// ad_lftos(self,self.ad_randomized,2,0,ad_BUFFER_DPRINT);
	qc::ad_lftos(G->self.ofs (), self->ad_randomized, 2.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// dprint(" \bU\b ");
	QBUILTIN(qb::dprint, QSTR(67062, " . "));
	// ad_lftos(self,self.ad_randomupg,2,0,ad_BUFFER_DPRINT);
	qc::ad_lftos(G->self.ofs (), self->ad_randomupg, 2.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// dprint(" \bP\b ");
	QBUILTIN(qb::dprint, QSTR(67063, " . "));
	// ad_lftos(self,self.ad_randompoison,2,0,ad_BUFFER_DPRINT);
	qc::ad_lftos(G->self.ofs (), self->ad_randompoison, 2.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// dprint(" \bIn\b ");
	QBUILTIN(qb::dprint, QSTR(67064, " .. "));
	// ad_lftos(self,ad_randomprev[self.ad_randomindex], 2,0,ad_BUFFER_DPRINT);
	qc::ArrayGet_ad_randomprev(self->ad_randomindex);
	qc::ad_lftos(G->self.ofs (), F(OFS_RETURN), 2.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// dprint(" \bPo\b "); dprint(ftos(self.ad_poisonous));
	QBUILTIN(qb::dprint, QSTR(67066, " .. "));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->ad_poisonous));
	// if (self.health > 0) {
	if (self->health > 0.0f)
	{
		// dprint(" \bHP\b "); dprint(ftos(self.health));
		QBUILTIN(qb::dprint, QSTR(67067, " .. "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->health));
	}
	// dprint(" -"); dprint(self.ad_randomclass);
	QBUILTIN(qb::dprint, QSTR(67068, " -"));
	QBUILTIN(qb::dprint, self->ad_randomclass.bits ());
	// dprint(" ... ");
	QBUILTIN(qb::dprint, QSTR(67069, " ... "));
	// if (self.classname == "item_shells" || self.classname == "item_cells" ||
	t0 = QCPP_SEQ(self->classname, QSTR(51081, "item_shells"));
	if (!QI(t0))
	{
		t1 = QI(QCPP_SEQ(self->classname, QSTR(51087, "item_cells")));
	}
	t0 = t0 || QF(t1);
	if (!QI(t0))
	{
		// self.classname == "item_plasma") {
		t1 = QI(QCPP_SEQ(self->classname, QSTR(51086, "item_plasma")));
	}
	if (t0 || QF(t1))
	{
		// dprint("box size (");
		QBUILTIN(qb::dprint, QSTR(67070, "box size ("));
		// if (self.spawnflags & ad_A_LARGE) dprint("LARGE)");
		if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67071, "LARGE)"));
			// else dprint("SMALL)");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(67072, "SMALL)"));
			// else dprint(self.classname);
		}
	}
	else
	{
		QBUILTIN(qb::dprint, self->classname.bits ());
		// dprint("\n");
	}
	QBUILTIN(qb::dprint, QSTR(53510, "\n"));
	// };
}

// ad/ad_chaosmode.qc:2064
float ad_rnd_fetchrange (glm::vec3 ad_rndvec, float ad_rndno)
{
	const FnFrame frame (fnum::ad_rnd_fetchrange, 2);
	// if (ad_rndno < ad_rndvec_x) return 1;
	if (ad_rndno < ad_rndvec.x)
	{
		return 1.0f;
	}
	// else if (ad_rndno < ad_rndvec_y) return 2;
	if (ad_rndno < ad_rndvec.y)
	{
		return 2.0f;
	}
	// else if (ad_rndno < ad_rndvec_z) return 3;
	if (ad_rndno < ad_rndvec.z)
	{
		return 3.0f;
	}
	// else return 4;
	return 4.0f;
}

// ad/ad_chaosmode.qc:2077
float ad_rnd_validaterange (float ad_rndno)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_validaterange, 2);
	float ad_ret_val;
	// ad_ret_val = floor(ad_rndno);
	ad_ret_val = qbi::floor(ad_rndno);
	// while (ad_ret_val >= ad_RND_RETMAX) {
	for (;;)
	{
		frame.loop (2);
		if (!(ad_ret_val >= G->VR_SHOVE_MINSPEED_)) break;
		// ad_ret_val = ad_ret_val - ad_RND_RETMAX;
		ad_ret_val = ad_ret_val - G->VR_SHOVE_MINSPEED_;
	}
	// }
	// if (ad_ret_val < 1) ad_ret_val = 1;
	if (ad_ret_val < 1.0f)
	{
		ad_ret_val = 1.0f;
	}
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:2089
void ad_rnd_prevnumber (glm::vec3 ad_rndvec, float ad_prevind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_prevnumber, 3);
	const Ent self = game::self ();
	float ad_rndgroup, t0;
	// ad_rndgroup = ad_rnd_fetchrange(ad_rndvec, self.ad_randomized);
	ad_rndgroup = qc::ad_rnd_fetchrange(ad_rndvec, self->ad_randomized);
	// if (ad_randomprev[ad_prevind] > ad_RND_DUPOFFSET)
	qc::ArrayGet_ad_randomprev(ad_prevind);
	if (F(OFS_RETURN) > G->VR_GREN_BOUNCE_)
	{
		// ad_randomprev[ad_prevind] = ad_randomprev[ad_prevind] - ad_RND_DUPOFFSET;
		qc::ArrayGet_ad_randomprev(ad_prevind);
		qc::ArraySet_ad_randomprev(ad_prevind, F(OFS_RETURN) - G->VR_GREN_BOUNCE_);
	}
	// if (ad_randomprev[ad_prevind] == ad_rndgroup) {
	t0 = (qc::ArrayGet_ad_randomprev(ad_prevind), F(OFS_RETURN)) == ad_rndgroup;
	if (QI(t0))
	{
		// self.ad_randomized = self.ad_randomized + ad_RND_MIDDLE;
		self.set (&qfields::ad_randomized, self->ad_randomized + G->MG3_BASE_HEALTH_);
		// self.ad_randomized = ad_rnd_validaterange(self.ad_randomized);
		F(OFS_RETURN) = qc::ad_rnd_validaterange(self->ad_randomized);
		self.set (&qfields::ad_randomized, F(OFS_RETURN));
		// ad_rndgroup = ad_RND_DUPOFFSET + ad_rnd_fetchrange(ad_rndvec, self.ad_randomized);
		F(OFS_RETURN) = qc::ad_rnd_fetchrange(ad_rndvec, self->ad_randomized);
		ad_rndgroup = G->VR_GREN_BOUNCE_ + F(OFS_RETURN);
	}
	// ad_randomprev[ad_prevind] = ad_rndgroup;
	qc::ArraySet_ad_randomprev(ad_prevind, ad_rndgroup);
	// };
}

// ad/ad_chaosmode.qc:2112
void ad_rnd_resethealth (float ad_hpvalue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_resethealth, 3);
	const Ent self = game::self ();
	// if (ad_randomflags & ad_RND_NORESETHP) return;
	if ((float)((int)G->ad_randomflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		return;
	}
	// else self.health = ad_hpvalue;
	self.set (&qfields::health, ad_hpvalue);
	// };
}

// ad/ad_chaosmode.qc:2119
void ad_rnd_resetspawnflags ()
{
	const FnFrame frame (fnum::ad_rnd_resetspawnflags, 13);
	const Ent self = game::self ();
	float t0;
	// self.spawnflags = self.spawnflags - (self.spawnflags & 2);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)2.0f);
	self.set (&qfields::spawnflags, t0);
	// self.spawnflags = self.spawnflags - (self.spawnflags & 4);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)4.0f);
	self.set (&qfields::spawnflags, t0);
	// };
}

// ad/ad_chaosmode.qc:2124
void ad_rnd_resetzombieflags ()
{
	const FnFrame frame (fnum::ad_rnd_resetzombieflags, 19);
	const Ent self = game::self ();
	float t0;
	// self.spawnflags = self.spawnflags - (self.spawnflags & 1);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)1.0f);
	self.set (&qfields::spawnflags, t0);
	// self.spawnflags = self.spawnflags - (self.spawnflags & 2);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)2.0f);
	self.set (&qfields::spawnflags, t0);
	// self.spawnflags = self.spawnflags - (self.spawnflags & 4);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)4.0f);
	self.set (&qfields::spawnflags, t0);
	// };
}

// ad/ad_chaosmode.qc:2133
void ad_rnd_addpoison (float ad_rndperc)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_addpoison, 3);
	const Ent self = game::self ();
	// if (ad_randomflags & ad_RND_NOPOISON) return;
	if ((float)((int)G->ad_randomflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		return;
	}
	// if (ad_rndperc == 0) ad_rndperc = ad_RND_MIDDLE;
	if (ad_rndperc == 0.0f)
	{
		ad_rndperc = G->MG3_BASE_HEALTH_;
	}
	// if (self.ad_randompoison < ad_rndperc) self.ad_poisonous = ad_TRUE;
	if (self->ad_randompoison < ad_rndperc)
	{
		self.set (&qfields::ad_poisonous, G->TRUE_);
	}
	// };
}

// ad/ad_chaosmode.qc:2146
float ad_rnd_CheckNoQuickLoad ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_CheckNoQuickLoad, 2);
	// dprint("\b[RND_LOAD]\b Checking load exceptions!\n");
	QBUILTIN(qb::dprint, QSTR(67074, ".......... Checking load exceptions!\n"));
	// if (ad_check_customflags(ad_savegamechaos) == ad_FALSE) return ad_FALSE;
	F(OFS_RETURN) = qc::ad_check_customflags(G->ad_savegamechaos);
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		return 0.0f;
	}
	// if (ad_skill < ad_SKILL_EVIL) return ad_FALSE;
	if (G->ad_skill < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return 0.0f;
	}
	// if (!(ad_savegamechaos & ad_RND_NOQUICKLOAD)) return ad_FALSE;
	if (!QI((float)((int)G->ad_savegamechaos & (int)G->VR_HANDGUARD_MAIN_)))
	{
		return 0.0f;
	}
	// return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_chaosmode.qc:2163
float ad_rnd_CheckSaveGameReboot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_CheckSaveGameReboot, 2);
	float ad_currentseed, ad_cleanflags, ad_cleansavegame;
	// if (deathmatch > 0) return ad_FALSE;
	if (G->deathmatch > 0.0f)
	{
		return 0.0f;
	}
	// ad_randomflags = cvar("scratch3");
	G->ad_randomflags = QBUILTINF(qb::cvar, QSTR(51105, "scratch3"));
	// ad_currentseed = cvar("scratch2");
	ad_currentseed = QBUILTINF(qb::cvar, QSTR(51104, "scratch2"));
	// ad_cleanflags = ad_clean_randflags(ad_randomflags);
	ad_cleanflags = qc::ad_clean_randflags(G->ad_randomflags);
	// ad_cleansavegame = ad_clean_randflags(ad_savegamechaos);
	ad_cleansavegame = qc::ad_clean_randflags(G->ad_savegamechaos);
	// if (ad_cleanflags == 0 && ad_cleansavegame == 0) {
	if ((ad_cleanflags == 0.0f) && (ad_cleansavegame == 0.0f))
	{
		// dprint("\b[RND_SYNC]\b Chaos Mode Disabled!\n");
		QBUILTIN(qb::dprint, QSTR(67075, ".......... Chaos Mode Disabled!\n"));
		// return ad_FALSE;
		return 0.0f;
	}
	// else if (ad_cleanflags == 0 && ad_cleansavegame > 0) {
	if ((ad_cleanflags == 0.0f) && (ad_cleansavegame > 0.0f))
	{
		// dprint("\b[RND_SYNC]\b Chaos Mode (");
		QBUILTIN(qb::dprint, QSTR(67076, ".......... Chaos Mode ("));
		// dprint(ftos(ad_cleanflags)); dprint(") Save (");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, ad_cleanflags));
		QBUILTIN(qb::dprint, QSTR(67077, ") Save ("));
		// dprint(ftos(ad_cleansavegame)); dprint(") Wrong!\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, ad_cleansavegame));
		QBUILTIN(qb::dprint, QSTR(67078, ") Wrong!\n"));
		// cvar_set("scratch3", ftos(ad_cleansavegame));
		QBUILTIN(qb::ftos, ad_cleansavegame);
		QBUILTIN(qb::cvar_set, QSTR(51105, "scratch3"), F(OFS_RETURN));
		// cvar_set("scratch2", ftos(ad_savegameseed));
		QBUILTIN(qb::ftos, G->ad_savegameseed);
		QBUILTIN(qb::cvar_set, QSTR(51104, "scratch2"), F(OFS_RETURN));
		// dprint("\b[RND_SYNC]\b Force Restart command!\n");
		QBUILTIN(qb::dprint, QSTR(67079, ".......... Force Restart command!\n"));
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else if (ad_cleanflags > 0 && ad_cleansavegame == 0) {
	if ((ad_cleanflags > 0.0f) && (ad_cleansavegame == 0.0f))
	{
		// dprint("\b[RND_SYNC]\b Chaos Mode (");
		QBUILTIN(qb::dprint, QSTR(67076, ".......... Chaos Mode ("));
		// dprint(ftos(ad_cleanflags)); dprint(") Save (");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, ad_cleanflags));
		QBUILTIN(qb::dprint, QSTR(67077, ") Save ("));
		// dprint(ftos(ad_cleansavegame)); dprint(") Wrong!\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, ad_cleansavegame));
		QBUILTIN(qb::dprint, QSTR(67078, ") Wrong!\n"));
		// ad_savegamechaos = ad_cleanflags;
		G->ad_savegamechaos = ad_cleanflags;
		// ad_savegameseed = ad_currentseed;
		G->ad_savegameseed = ad_currentseed;
		// return ad_FALSE;
		return 0.0f;
	}
	// dprint("\b[RND_SYNC]\b Chaos (");
	QBUILTIN(qb::dprint, QSTR(67080, ".......... Chaos ("));
	// dprint(ftos(ad_randomflags)); dprint(") Save (");
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_randomflags));
	QBUILTIN(qb::dprint, QSTR(67077, ") Save ("));
	// dprint(ftos(ad_savegamechaos)); dprint(")\n");
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_savegamechaos));
	QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	// dprint("\b[RND_SYNC]\b Seed (");
	QBUILTIN(qb::dprint, QSTR(67081, ".......... Seed ("));
	// dprint(ftos(ad_currentseed)); dprint(") Save (");
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, ad_currentseed));
	QBUILTIN(qb::dprint, QSTR(67077, ") Save ("));
	// dprint(ftos(ad_savegameseed));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_savegameseed));
	// if (ad_currentseed == ad_savegameseed) {
	if (ad_currentseed == G->ad_savegameseed)
	{
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		// return ad_FALSE;
		return 0.0f;
	}
	// dprint(") Wrong!\n");
	QBUILTIN(qb::dprint, QSTR(67078, ") Wrong!\n"));
	// cvar_set("scratch2", ftos(ad_savegameseed));
	QBUILTIN(qb::ftos, G->ad_savegameseed);
	QBUILTIN(qb::cvar_set, QSTR(51104, "scratch2"), F(OFS_RETURN));
	// dprint("\b[RND_SYNC]\b Force Restart command!\n");
	QBUILTIN(qb::dprint, QSTR(67079, ".......... Force Restart command!\n"));
	// return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_chaosmode.qc:2240
float ad_simple_bitshift (float ad_number, float ad_exp)
{
	const FnFrame frame (fnum::ad_simple_bitshift, 2);
	float ad_digit, ad_ret_val;
	// ad_digit = fabs(ad_exp);
	ad_digit = qbi::fabs(ad_exp);
	// ad_ret_val = ad_number;
	ad_ret_val = ad_number;
	// while (ad_digit > 0) {
	for (;;)
	{
		frame.loop (2);
		if (!(ad_digit > 0.0f)) break;
		// if (ad_ret_val <= 0) break;
		if (ad_ret_val <= 0.0f)
		{
			// return ad_ret_val;
			return ad_ret_val;
		}
		// if (ad_exp > 0) ad_ret_val = floor(ad_ret_val * 2);
		if (ad_exp > 0.0f)
		{
			ad_ret_val = qbi::floor(ad_ret_val * 2.0f);
			// else ad_ret_val = floor(ad_ret_val / 2);
		}
		else
		{
			ad_ret_val = qbi::floor(ad_ret_val / 2.0f);
			// ad_digit = ad_digit - 1;
		}
		ad_digit = ad_digit - 1.0f;
	}
	// }
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:2260
glm::vec3 ad_magicshift (glm::vec3 ad_seedvec, float bitshift)
{
	const FnFrame frame (fnum::ad_magicshift, 2);
	float t0;
	// if (bitshift > 0) {
	if (bitshift > 0.0f)
	{
		// while (bitshift --> 0) {
		for (;;)
		{
			frame.loop (4);
			t0 = bitshift;
			bitshift = t0 + -1.0f;
			if (!(t0 > 0.0f)) goto s451712;
			// ad_seedvec_y = (ad_seedvec_y*2)&0xfffe;
			ad_seedvec.y = (float)((int)(ad_seedvec.y * 2.0f) & (int)65534.0f);
			// ad_seedvec_y |= (ad_seedvec_x/0x8000)&1;
			ad_seedvec.y = (float)((int)ad_seedvec.y | (int)(float)((int)(ad_seedvec.x / 32768.0f) & (int)1.0f));
			// ad_seedvec_x = (ad_seedvec_x*2)&0xfffe;
			ad_seedvec.x = (float)((int)(ad_seedvec.x * 2.0f) & (int)65534.0f);
		}
		// }
	}
	// bitshift *= -1;
	bitshift = bitshift * -1.0f;
	// while (bitshift --> 0) {
	for (;;)
	{
		frame.loop (4);
		t0 = bitshift;
		bitshift = t0 + -1.0f;
		if (!(t0 > 0.0f)) break;
		// ad_seedvec_x = (ad_seedvec_x/2)&0x7fff;
		ad_seedvec.x = (float)((int)(ad_seedvec.x / 2.0f) & (int)32767.0f);
		// ad_seedvec_x |= (ad_seedvec_y&1)*0x8000;
		ad_seedvec.x = (float)((int)ad_seedvec.x | (int)((float)((int)ad_seedvec.y & (int)1.0f) * 32768.0f));
		// ad_seedvec_y = (ad_seedvec_y/2)&0x7fff;
		ad_seedvec.y = (float)((int)(ad_seedvec.y / 2.0f) & (int)32767.0f);
	}
	// }
	// return ad_seedvec;
s451712:
	return ad_seedvec;
}

// ad/ad_chaosmode.qc:2285
float ad_srandom (float ad_seedstart)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_srandom, 2);
	float ad_ret_val;
	glm::vec3 ad_seedval = QV(77501); // (read before written on a path: the VM's slot)
	glm::vec3 v0, v1, v2, v3, v4, v5, v6, v7, v8;
	// if (ad_seedstart <= 0) ad_seedstart = 1;
	if (ad_seedstart <= 0.0f)
	{
		ad_seedstart = 1.0f;
	}
	// if (ad_seedstart > ad_RND_RANGEMAX) ad_seedstart = ad_RND_RANGEMAX;
	if (ad_seedstart > G->ad_RND_RANGEMAX)
	{
		ad_seedstart = G->ad_RND_RANGEMAX;
	}
	// ad_seedval_x = ad_seedstart & ad_RND_LOWMASK;
	ad_seedval.x = (float)((int)ad_seedstart & (int)G->GH_TAG_MAX_);
	// if (ad_seedstart < ad_RND_16BIT) ad_seedval_y = 0;
	if (ad_seedstart < G->SPAWNFLAG_SF_SILENT_WAKEUP_)
	{
		ad_seedval.y = 0.0f;
		// else ad_seedval_y = ad_simple_bitshift(ad_seedstart, -16);
	}
	else
	{
		ad_seedval.y = qc::ad_simple_bitshift(ad_seedstart, -16.0f);
		// if (ad_magicseed_x <= 0) ad_magicseed_x = ad_RND_MAGICA;
	}
	if (G->ad_magicseed_x <= 0.0f)
	{
		G->ad_magicseed_x = G->IID_HORN_OF_CONJURING_;
	}
	// if (ad_magicseed_y <= 0) ad_magicseed_y = ad_RND_MAGICB;
	if (G->ad_magicseed_y <= 0.0f)
	{
		G->ad_magicseed_y = G->ad_RND_MAGICB;
	}
	// if (ad_magicseed_z <= 0) ad_magicseed_z = ad_RND_MAGICC;
	if (G->ad_magicseed_z <= 0.0f)
	{
		G->ad_magicseed_z = G->AID_LAVA_NAILS_;
	}
	// ad_seedval ^= ad_magicshift(ad_seedval, rint(ad_magicseed_x));
	F(OFS_RETURN) = qbi::rint(G->ad_magicseed_x);
	QSETV(OFS_RETURN, qc::ad_magicshift(ad_seedval, F(OFS_RETURN)));
	v0 = glm::vec3(-1.0f, -1.0f, -1.0f) - QV(OFS_RETURN);
	v1 = glm::vec3(-1.0f, -1.0f, -1.0f) - ad_seedval;
	v2.x = (float)((int)(float)((int)ad_seedval.x & (int)v0.x) | (int)(float)((int)F(OFS_RETURN) & (int)v1.x));
	v2.y = (float)((int)(float)((int)ad_seedval.y & (int)v0.y) | (int)(float)((int)F(OFS_RETURN + 1) & (int)v1.y));
	v2.z = (float)((int)(float)((int)ad_seedval.z & (int)v0.z) | (int)(float)((int)F(OFS_RETURN + 2) & (int)v1.z));
	ad_seedval = v2;
	// ad_seedval ^= ad_magicshift(ad_seedval, rint(ad_magicseed_y));
	F(OFS_RETURN) = qbi::rint(G->ad_magicseed_y);
	QSETV(OFS_RETURN, qc::ad_magicshift(ad_seedval, F(OFS_RETURN)));
	v3 = glm::vec3(-1.0f, -1.0f, -1.0f) - QV(OFS_RETURN);
	v4 = glm::vec3(-1.0f, -1.0f, -1.0f) - ad_seedval;
	v5.x = (float)((int)(float)((int)ad_seedval.x & (int)v3.x) | (int)(float)((int)F(OFS_RETURN) & (int)v4.x));
	v5.y = (float)((int)(float)((int)ad_seedval.y & (int)v3.y) | (int)(float)((int)F(OFS_RETURN + 1) & (int)v4.y));
	v5.z = (float)((int)(float)((int)ad_seedval.z & (int)v3.z) | (int)(float)((int)F(OFS_RETURN + 2) & (int)v4.z));
	ad_seedval = v5;
	// ad_seedval ^= ad_magicshift(ad_seedval, rint(ad_magicseed_z));
	F(OFS_RETURN) = qbi::rint(G->ad_magicseed_z);
	QSETV(OFS_RETURN, qc::ad_magicshift(ad_seedval, F(OFS_RETURN)));
	v6 = glm::vec3(-1.0f, -1.0f, -1.0f) - QV(OFS_RETURN);
	v7 = glm::vec3(-1.0f, -1.0f, -1.0f) - ad_seedval;
	v8.x = (float)((int)(float)((int)ad_seedval.x & (int)v6.x) | (int)(float)((int)F(OFS_RETURN) & (int)v7.x));
	v8.y = (float)((int)(float)((int)ad_seedval.y & (int)v6.y) | (int)(float)((int)F(OFS_RETURN + 1) & (int)v7.y));
	v8.z = (float)((int)(float)((int)ad_seedval.z & (int)v6.z) | (int)(float)((int)F(OFS_RETURN + 2) & (int)v7.z));
	ad_seedval = v8;
	// ad_ret_val = (ad_seedval_y / ad_RND_16BIT) + (ad_seedval_x / (ad_RND_16BIT*ad_RND_16BIT));
	ad_ret_val = (ad_seedval.y / G->SPAWNFLAG_SF_SILENT_WAKEUP_) + (ad_seedval.x / 4.2949673e+09f);
	// ad_ret_val = floor(ad_ret_val*100000);
	ad_ret_val = qbi::floor(ad_ret_val * 100000.0f);
	// ad_ret_val = ad_rnd_validaterange(ad_ret_val);
	ad_ret_val = qc::ad_rnd_validaterange(ad_ret_val);
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:2325
void ad_rnd_ResetRandomSeed (float ad_entrypoint)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_ResetRandomSeed, 2);
	const Ent self = game::self ();
	// if (deathmatch > 0) return;
	if (G->deathmatch > 0.0f)
	{
		return;
	}
	// if (ad_check_randflags() == ad_FALSE) return;
	F(OFS_RETURN) = qc::ad_check_randflags();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		return;
	}
	// if (ad_entrypoint & ad_RND_ACTIVERESET) {
	if ((float)((int)ad_entrypoint & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_) != 0.0f)
	{
		// cvar_set("scratch2", "0");
		QBUILTIN(qb::cvar_set, QSTR(51104, "scratch2"), QSTR(53525, "0"));
		// if (self.flags & ad_FL_CLIENT)
		if ((float)((int)self->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// sprint (self, "\b[RND_RESET]\b Level Seed reset!\n");
			qc::sprint(G->self.ofs (), QSTR(67085, "........... Level Seed reset!\n"));
			// else dprint ("\b[RND_RESET]\b Level Seed reset!\n");
			goto s451852;
		}
		QBUILTIN(qb::dprint, QSTR(67085, "........... Level Seed reset!\n"));
		// };
		return;
	}
	// else if (ad_entrypoint & ad_RND_NORESETCHLVL) {
	if ((float)((int)ad_entrypoint & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// if (!(ad_randomflags & ad_RND_NORESETCHLVL)) {
		if (!QI((float)((int)G->ad_randomflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_)))
		{
			// cvar_set("scratch2", "0");
			QBUILTIN(qb::cvar_set, QSTR(51104, "scratch2"), QSTR(53525, "0"));
			// dprint ("\b[RND_DEATH]\b Level Seed reset!\n");
			QBUILTIN(qb::dprint, QSTR(67086, "........... Level Seed reset!\n"));
			// else dprint ("\b[RND_CHGLVL]\b Level Seed not changed!\n");
			goto s451852;
		}
		QBUILTIN(qb::dprint, QSTR(67087, "............ Level Seed not changed!\n"));
		// };
		return;
	}
	// else if (ad_entrypoint & ad_RND_NORESETDEATH) {
	if ((float)((int)ad_entrypoint & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
	{
		// if (!(ad_randomflags & ad_RND_NORESETDEATH)) {
		if (!QI((float)((int)G->ad_randomflags & (int)G->QVR_VRBITS0_HANDSTRACKED_)))
		{
			// cvar_set("scratch2", "0");
			QBUILTIN(qb::cvar_set, QSTR(51104, "scratch2"), QSTR(53525, "0"));
			// dprint ("\b[RND_DEATH]\b Level Seed reset!\n");
			QBUILTIN(qb::dprint, QSTR(67086, "........... Level Seed reset!\n"));
			// };
			return;
		}
		// else dprint ("\b[RND_DEATH]\b Level Seed not changed!\n");
		QBUILTIN(qb::dprint, QSTR(67088, "........... Level Seed not changed!\n"));
	}
	// };
s451852:
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_ad_randomseed ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_randomseed (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_ad_randomseed ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_ad_randomseed (F(OFS_PARM0));
}
void ArrayGet_ad_randomprev ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_ad_randomprev (F(OFS_PARM0));
}
void ArraySet_ad_randomprev ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_randomprev (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_rnd_cachesounds ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_cachesounds ();
	QCPP_DONEG();
}
void ad_rnd_playsurprise ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_playsurprise (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void ad_rnd_checkseedrange ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_rnd_checkseedrange (F(OFS_PARM0));
}
void ad_set_randflags ()
{
	float *const qg = qcvm->globals;
	qc::ad_set_randflags (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_disable_randflags ()
{
	float *const qg = qcvm->globals;
	qc::ad_disable_randflags ();
	QCPP_DONEG();
}
void ad_check_randflags ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_check_randflags ();
}
void ad_check_customflags ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_check_customflags (F(OFS_PARM0));
}
void ad_clean_randflags ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_clean_randflags (F(OFS_PARM0));
}
void ad_read_randflags ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_read_randflags ();
}
void ad_displaycenter_randomseed ()
{
	float *const qg = qcvm->globals;
	qc::ad_displaycenter_randomseed ();
	QCPP_DONEG();
}
void ad_warning_chaosmode ()
{
	float *const qg = qcvm->globals;
	qc::ad_warning_chaosmode ();
	QCPP_DONEG();
}
void ad_displaydebug_randflags ()
{
	float *const qg = qcvm->globals;
	qc::ad_displaydebug_randflags ();
	QCPP_DONEG();
}
void ad_displaydebug_weaponupgrades ()
{
	float *const qg = qcvm->globals;
	qc::ad_displaydebug_weaponupgrades ();
	QCPP_DONEG();
}
void ad_generate_randomseed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_generate_randomseed ();
}
void ad_setup_randomseed ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_randomseed ();
	QCPP_DONEG();
}
void ad_fetch_randomnumber ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_fetch_randomnumber (F(OFS_PARM0));
}
void ad_rnd_generateseeds ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_generateseeds (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_monster_checkrandomizer ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_monster_checkrandomizer ();
}
void ad_health_checkrandomizer ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_health_checkrandomizer ();
}
void ad_ammo_checkrandomizer ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_ammo_checkrandomizer ();
}
void ad_armour_checkrandomizer ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_armour_checkrandomizer ();
}
void ad_artifact_checkrandomizer ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_artifact_checkrandomizer ();
}
void ad_rnd_dogfamily ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_dogfamily ();
	QCPP_DONEG();
}
void ad_rnd_fishfamily ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_fishfamily ();
	QCPP_DONEG();
}
void ad_rnd_armyfamily ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_armyfamily ();
	QCPP_DONEG();
}
void ad_rnd_zombiefamily ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_zombiefamily ();
	QCPP_DONEG();
}
void ad_rnd_knightfamily ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_knightfamily ();
	QCPP_DONEG();
}
void ad_rnd_enforcerfamily ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_enforcerfamily ();
	QCPP_DONEG();
}
void ad_rnd_wizardfamily ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_wizardfamily ();
	QCPP_DONEG();
}
void ad_rnd_tarbabyfamily ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_tarbabyfamily ();
	QCPP_DONEG();
}
void ad_rnd_ogrefamily ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_ogrefamily ();
	QCPP_DONEG();
}
void ad_rnd_hknightfamily ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_hknightfamily ();
	QCPP_DONEG();
}
void ad_rnd_demonfamily ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_demonfamily ();
	QCPP_DONEG();
}
void ad_rnd_shalrathfamily ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_shalrathfamily ();
	QCPP_DONEG();
}
void ad_rnd_shamblerfamily ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_shamblerfamily ();
	QCPP_DONEG();
}
void ad_rnd_bboxspawns ()
{
	qc::ad_rnd_bboxspawns ();
}
void ad_rnd_familyspawns ()
{
	qc::ad_rnd_familyspawns ();
}
void ad_monster_gibrandomizer ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_gibrandomizer ();
	QCPP_DONEG();
}
void ad_ammo_touchrandomizer ()
{
	float *const qg = qcvm->globals;
	qc::ad_ammo_touchrandomizer ();
	QCPP_DONEG();
}
void ad_health_touchrandomizer ()
{
	float *const qg = qcvm->globals;
	qc::ad_health_touchrandomizer ();
	QCPP_DONEG();
}
void ad_armour_touchrandomizer ()
{
	float *const qg = qcvm->globals;
	qc::ad_armour_touchrandomizer ();
	QCPP_DONEG();
}
void ad_artifact_touchrandomizer ()
{
	float *const qg = qcvm->globals;
	qc::ad_artifact_touchrandomizer ();
	QCPP_DONEG();
}
void ad_rnd_upgwpnmax_shadowaxe ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_rnd_upgwpnmax_shadowaxe ();
}
void ad_rnd_upgwpnmax_widowmaker ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_rnd_upgwpnmax_widowmaker ();
}
void ad_rnd_upgwpnmax_plasmagun ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_rnd_upgwpnmax_plasmagun ();
}
void ad_rnd_displaydebug ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_displaydebug ();
	QCPP_DONEG();
}
void ad_rnd_fetchrange ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_rnd_fetchrange (QV(OFS_PARM0), F(OFS_PARM1));
}
void ad_rnd_validaterange ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_rnd_validaterange (F(OFS_PARM0));
}
void ad_rnd_prevnumber ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_prevnumber (QV(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_rnd_resethealth ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_resethealth (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_rnd_resetspawnflags ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_resetspawnflags ();
	QCPP_DONEG();
}
void ad_rnd_resetzombieflags ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_resetzombieflags ();
	QCPP_DONEG();
}
void ad_rnd_addpoison ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_addpoison (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_rnd_CheckNoQuickLoad ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_rnd_CheckNoQuickLoad ();
}
void ad_rnd_CheckSaveGameReboot ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_rnd_CheckSaveGameReboot ();
}
void ad_simple_bitshift ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_simple_bitshift (F(OFS_PARM0), F(OFS_PARM1));
}
void ad_magicshift ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_magicshift (QV(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void ad_srandom ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_srandom (F(OFS_PARM0));
}
void ad_rnd_ResetRandomSeed ()
{
	float *const qg = qcvm->globals;
	qc::ad_rnd_ResetRandomSeed (F(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
