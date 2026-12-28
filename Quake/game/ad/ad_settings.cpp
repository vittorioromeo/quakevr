// ad_settings.cpp -- the game code of QuakeC's ad/ad_settings.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_settings.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_display_version = 9902;
constexpr int ad_display_playinfo = 9903;
constexpr int ad_display_customkeys = 9904;
constexpr int ad_CycleThroughHuds = 9905;
constexpr int ad_impulse_playeronly = 9906;
constexpr int ad_impulse_devonlymode = 9907;
constexpr int ad_impulse_notvalid = 9908;
constexpr int ad_impulse_activecameras = 9909;
constexpr int ad_impulse_dmcoopmode = 9910;
constexpr int ad_impulse_cooponlymode = 9911;
constexpr int ad_impulse_skill03only = 9912;
constexpr int ad_ImpulseCommands = 9913;
constexpr int ad_update_worldspawn = 9914;
constexpr int ad_sycn_worldspawn = 9915;
constexpr int ad_sync_serverflags = 9916;
constexpr int ad_update_configflag = 9917;
constexpr int ad_query_configflag = 9918;
constexpr int ad_query_temp1flag = 9919;
constexpr int ad_showbits_configflag = 9920;
constexpr int ad_sync_configflag = 9921;
constexpr int ad_display_configflag = 9922;
constexpr int ad_givesigil = 9923;
constexpr int ad_givekey = 9924;
constexpr int ad_toggleautoaim = 9925;
constexpr int ad_toggleprojsize = 9926;
constexpr int ad_togglezaware = 9927;
constexpr int ad_togglepixels = 9928;
constexpr int ad_togglefootstep = 9929;
constexpr int ad_toggleliquiddmg = 9930;
constexpr int ad_toggleshotgunproj = 9931;
constexpr int ad_toggleshotguncase = 9932;
constexpr int ad_togglenomwheelskip = 9933;
constexpr int ad_toggletrackmissile = 9934;
constexpr int ad_togglecoopartifacts = 9935;
constexpr int ad_togglecoopweapons = 9936;
constexpr int ad_togglecoopammoboxes = 9937;
constexpr int ad_togglecoophealth = 9938;
constexpr int ad_togglecooppowerups = 9939;
constexpr int ad_query_weathersystem = 9940;
constexpr int ad_toggleweather = 9941;
constexpr int ad_togglebodyremoval = 9942;
constexpr int ad_togglenotargetblock = 9943;
constexpr int ad_display_randomizer = 9944;
constexpr int ad_display_randflags = 9945;
constexpr int ad_display_randupgrade = 9946;
constexpr int ad_reset_randomizer = 9947;
constexpr int ad_togglehpmax = 9948;
constexpr int ad_toggleupgradeaxe = 9949;
constexpr int ad_toggleupgradehook = 9950;
constexpr int ad_toggleupgradessg = 9951;
constexpr int ad_toggleupgradelg = 9952;
constexpr int ad_toggledevhelpers = 9953;
constexpr int ad_CycleParticleDebug = 9954;
constexpr int ad_CheatCommand = 9955;
constexpr int ad_AirTankCheat = 9956;
constexpr int ad_LavaShieldCheat = 9957;
constexpr int ad_BlastBeltCheat = 9958;
constexpr int ad_JumpBootsCheat = 9959;
constexpr int ad_SharpshooterCheat = 9960;
constexpr int ad_NailPiercerCheat = 9961;
constexpr int ad_EnvSuitCheat = 9962;
constexpr int ad_PentagramCheat = 9963;
constexpr int ad_InvisibleCheat = 9964;
constexpr int ad_QuadDamageCheat = 9965;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_settings.qc:83
void ad_display_version (Ent self)
{
	QCPP_FN (ad_display_version);
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	qc::sprint (self, QS ("\333\311\316\306\317\335 Arcane Dimensions V"));
	qc::ad_lftos (self, G->ad_mod_version, 1.0f, 2.0f, qk::ad_BUFFER_SPRINT);
	if (G->ad_mod_patch > 0.0f)
	{
		qc::sprint (self, QS (" Patch "));
		qc::sprint (self, Str (QI (bi::ftos (qbi::rint (G->ad_mod_patch)).bits ())));
	}
	if (G->ad_mod_beta > 0.0f)
	{
		qc::sprint (self, QS (" (Beta"));
		qc::sprint (self, Str (QI (bi::ftos (qbi::rint (G->ad_mod_beta)).bits ())));
		qc::sprint (self, QS (")"));
	}
	qc::sprint (self, QS (" \n"));
}

// ad/ad_settings.qc:107
void ad_display_playinfo (Ent self)
{
	QCPP_FN (ad_display_playinfo);
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	qc::sprint (self, QS ("\333\311\316\306\317\335 Org ("));
	qc::sprint (self, Str (QI (bi::vtos (self->origin).bits ())));
	qc::sprint (self, QS (") Ang ("));
	qc::sprint (self, Str (QI (bi::vtos (self->v_angle).bits ())));
	qc::sprint (self, QS (")\n"));
}

// ad/ad_settings.qc:121
void ad_display_customkeys (Ent self)
{
	QCPP_FN (ad_display_customkeys);
	int ad_ckey_str1 = I (77112); // (read before written on a path: the VM's slot)
	int ad_ckey_str2 = I (77113); // (read before written on a path: the VM's slot)
	int ad_ckey_str3 = I (77114); // (read before written on a path: the VM's slot)
	int ad_ckey_str4 = I (77115); // (read before written on a path: the VM's slot)
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	if ((float)((int)self->ad_moditems & (int)qk::ad_IT_CKEYALL) != 0.0f)
	{
		float ad_ckey_count = 0.0f;
		if ((float)((int)self->ad_moditems & (int)qk::ad_IT_CKEY1) != 0.0f)
		{
			ad_ckey_str1 = self->ad_ckeyname1.id ();
			ad_ckey_count = ad_ckey_count + 1.0f;
		}
		if ((float)((int)self->ad_moditems & (int)qk::ad_IT_CKEY2) != 0.0f)
		{
			if (ad_ckey_count == 1.0f)
			{
				ad_ckey_str2 = self->ad_ckeyname2.id ();
			}
			else
			{
				ad_ckey_str1 = self->ad_ckeyname2.id ();
			}
			ad_ckey_count = ad_ckey_count + 1.0f;
		}
		if ((float)((int)self->ad_moditems & (int)qk::ad_IT_CKEY3) != 0.0f)
		{
			if (ad_ckey_count == 2.0f)
			{
				ad_ckey_str3 = self->ad_ckeyname3.id ();
			}
			else if (ad_ckey_count == 1.0f)
			{
				ad_ckey_str2 = self->ad_ckeyname3.id ();
			}
			else
			{
				ad_ckey_str1 = self->ad_ckeyname3.id ();
			}
			ad_ckey_count = ad_ckey_count + 1.0f;
		}
		if ((float)((int)self->ad_moditems & (int)qk::ad_IT_CKEY4) != 0.0f)
		{
			switch (qcpp_case (ad_ckey_count))
			{
				case 3:
					ad_ckey_str4 = self->ad_ckeyname4.id ();
					break;
				case 2:
					ad_ckey_str3 = self->ad_ckeyname4.id ();
					break;
				case 1:
					ad_ckey_str2 = self->ad_ckeyname4.id ();
					break;
				default:
					ad_ckey_str1 = self->ad_ckeyname4.id ();
					break;
			}
			ad_ckey_count = ad_ckey_count + 1.0f;
		}
		if (ad_ckey_count == 4.0f)
		{
			qc::ad_centerprint7 (self,
			                     QS ("-[ \301\362\343\341\356\345\240\313\345\371\240\311\356\366\345\356\364\357\362\371 ]-\nYou have the following\n\n"),
			                     Str (ad_ckey_str1),
			                     QS ("\n"),
			                     Str (ad_ckey_str2),
			                     QS ("\n"),
			                     Str (ad_ckey_str3),
			                     Str (ad_ckey_str4));
			return;
		}
		qc::ad_centerprint7 (self,
		                     QS ("-[ \301\362\343\341\356\345\240\313\345\371\240\311\356\366\345\356\364\357\362\371 ]-\nYou have the following\n\n"),
		                     Str (ad_ckey_str1),
		                     QS ("\n"),
		                     Str (ad_ckey_str2),
		                     QS ("\n"),
		                     Str (ad_ckey_str3),
		                     QS ("\n"));
		return;
	}
	qc::ad_centerprint (self,
	                    QS ("-[ \301\362\343\341\356\345\240\313\345\371\240\311\356\366\345\356\364\357\362\371 ]-\n\nIs Empty!\n"));
}

// ad/ad_settings.qc:174
void ad_CycleThroughHuds (Ent self)
{
	QCPP_FN (ad_CycleThroughHuds);
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	if (self->ad_ext_csqc == 0.0f)
	{
		qc::sprint (self, QS ("[IMPULSE] Custom HUDS not supported!\n"));
		return;
	}
	if (bi::cvar (QS ("cl_nocsqc")) == 1.0f || bi::cvar (QS ("scratch1")) < 0.0f)
	{
		qc::sprint (self, QS ("[IMPULSE] Custom HUDS are disabled!\n"));
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	float ad_hudact = bi::cvar (QS ("scratch1"));
	ad_hudact = ad_hudact + 1.0f;
	if (ad_hudact > 9.0f)
	{
		ad_hudact = 0.0f;
	}
	bi::cvar_set (QS ("scratch1"), Str (QI (bi::ftos (ad_hudact).bits ())));
	if (ad_hudact == 1.0f)
	{
		qc::ad_centerprint (self, QS ("1 = Inventory Around middle\n"));
		return;
	}
	if (ad_hudact == 2.0f)
	{
		qc::ad_centerprint (self, QS ("2 = Inventory on Screen Sides\n"));
		return;
	}
	if (ad_hudact == 3.0f)
	{
		qc::ad_centerprint (self, QS ("3 = Blank\n"));
		return;
	}
	if (ad_hudact == 4.0f)
	{
		qc::ad_centerprint (self, QS ("4 = Classic Doom Inspired!\n"));
		return;
	}
	if (ad_hudact == 5.0f)
	{
		qc::ad_centerprint (self, QS ("5 = Quake Champions Inspired!\n"));
		return;
	}
	if (ad_hudact == 6.0f)
	{
		qc::ad_centerprint (self, QS ("6 = Extra Wide Single Bar\n"));
		return;
	}
	if (ad_hudact == 7.0f)
	{
		qc::ad_centerprint (self, QS ("7 = Clustered Around Crosshair\n"));
		return;
	}
	if (ad_hudact == 8.0f)
	{
		qc::ad_centerprint (self, QS ("8 = Blank\n"));
		return;
	}
	if (ad_hudact == 9.0f)
	{
		qc::ad_centerprint (self, QS ("9 = Blank\n"));
		return;
	}
	qc::ad_centerprint (self, QS ("0 = Classic Quake HUD!\n"));
}

// ad/ad_settings.qc:214
float ad_impulse_playeronly (Ent self)
{
	QCPP_FN (ad_impulse_playeronly);
	if (!QI ((float)((int)self->flags & (int)qk::FL_CLIENT)))
	{
		game::dprint (QS ("[Impulse "), self->impulse, QS ("] only works for \324\350\345\240\320\354\341\371\345\362\241\n"));
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_settings.qc:227
float ad_impulse_devonlymode (Ent self)
{
	QCPP_FN (ad_impulse_devonlymode);
	if (G->ad_developer == 0.0f)
	{
		qc::sprint (self, QS ("[Impulse "));
		qc::sprint (self, Str (QI (bi::ftos (self->impulse).bits ())));
		qc::sprint (self, QS ("] only works in \304\345\366\345\354\357\360\345\362 mode!\n"));
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_settings.qc:239
void ad_impulse_notvalid (Ent self)
{
	QCPP_FN (ad_impulse_notvalid);
	if (!QI ((float)((int)self->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (self->impulse > 0.0f)
	{
		qc::sprint (self, QS ("[Impulse "));
		qc::sprint (self, Str (QI (bi::ftos (self->impulse).bits ())));
		qc::sprint (self, QS ("] does not work at the moment!\n"));
		self.set (&qfields::impulse, 0.0f);
	}
}

// ad/ad_settings.qc:251
float ad_impulse_activecameras (Ent self)
{
	QCPP_FN (ad_impulse_activecameras);
	if (G->ad_intermission_running > 0.0f)
	{
		qc::sprint (self, QS ("[Impulse "));
		qc::sprint (self, Str (QI (bi::ftos (self->impulse).bits ())));
		qc::sprint (self, QS ("] cannot work, \311\356\364\345\362\355\351\363\363\351\357\356 active!\n"));
		return 1.0f;
	}
	if (G->ad_cinematic_running > 0.0f)
	{
		qc::sprint (self, QS ("[Impulse "));
		qc::sprint (self, Str (QI (bi::ftos (self->impulse).bits ())));
		qc::sprint (self, QS ("] cannot work, \303\351\356\345\355\341\364\351\343 active!\n"));
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_settings.qc:270
float ad_impulse_dmcoopmode (Ent self)
{
	QCPP_FN (ad_impulse_dmcoopmode);
	if ((G->deathmatch > 0.0f) || (G->coop > 0.0f))
	{
		qc::sprint (self, QS ("[Impulse "));
		qc::sprint (self, Str (QI (bi::ftos (self->impulse).bits ())));
		qc::sprint (self, QS ("] does not work in \304\315 or \303\357\357\360 mode!\n"));
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_settings.qc:282
float ad_impulse_cooponlymode (Ent self)
{
	QCPP_FN (ad_impulse_cooponlymode);
	if (G->coop == 0.0f)
	{
		qc::sprint (self, QS ("[Impulse "));
		qc::sprint (self, Str (QI (bi::ftos (self->impulse).bits ())));
		qc::sprint (self, QS ("] only works in \303\357\357\360 mode!\n"));
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_settings.qc:294
float ad_impulse_skill03only (Ent self)
{
	QCPP_FN (ad_impulse_skill03only);
	if ((G->ad_skill < 0.0f) || (G->ad_skill > qk::ad_SKILL_NIGHTMARE))
	{
		qc::sprint (self, QS ("[Impulse "));
		qc::sprint (self, Str (QI (bi::ftos (self->impulse).bits ())));
		qc::sprint (self, QS ("] skill lvl out of range!\n"));
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_settings.qc:308
void ad_ImpulseCommands ()
{
	QCPP_FN (ad_ImpulseCommands);
	if (E (G->self)->impulse >= 1.0f && E (G->self)->impulse <= 8.0f)
	{
		qc::ad_W_ChangeWeapon (G->self);
	}
	else
	{
		switch (qcpp_case (E (G->self)->impulse))
		{
			case 10:
				qc::ad_CycleWeaponCommand ();
				break;
			case 12:
				qc::ad_CycleWeaponReverseCommand ();
				// Toggle auto aim
				break;
			case 100:
				qc::ad_toggleautoaim (game::self ());
				// Toggle player proj size
				break;
			case 105:
				qc::ad_toggleprojsize (game::self ());
				// Toggle Z aware monsters
				break;
			case 110:
				qc::ad_togglezaware (game::self ());
				// Toggle texture modes
				break;
			case 115:
				qc::ad_togglepixels (game::self ());
				// Toggle footstep sound
				break;
			case 120:
				qc::ad_togglefootstep (game::self ());
				// Toggle liquid damage
				break;
			case 125:
				qc::ad_toggleliquiddmg (game::self ());
				// Toggle SG Projectile
				break;
			case 130:
				qc::ad_toggleshotgunproj (game::self ());
				// Toggle SG Casing
				break;
			case 135:
				qc::ad_toggleshotguncase (game::self ());
				// Toggle tracking missiles on death
				break;
			case 137:
				qc::ad_toggletrackmissile (game::self ());
				// Display MOD config flag
				break;
			case 140:
				qc::ad_display_version (game::self ());
				// Display Player information
				break;
			case 142:
				qc::ad_display_playinfo (game::self ());
				break;
			case 145:
				qc::ad_StartIntermissionCamera ();
				// Toggle COOP can drop artifacts
				break;
			case 150:
				qc::ad_togglecoopartifacts (game::self ());
				// Toggle COOP weapons to respawn
				break;
			case 152:
				qc::ad_togglecoopweapons (game::self ());
				// Toggle COOP health to respawn
				break;
			case 154:
				qc::ad_togglecoophealth (game::self ());
				// Toggle COOP ammo boxes to respawn
				break;
			case 156:
				qc::ad_togglecoopammoboxes (game::self ());
				// Toggle COOP powerups to respawn
				break;
			case 158:
				qc::ad_togglecooppowerups (game::self ());
				// Toggle Weather Systems
				break;
			case 160:
				qc::ad_toggleweather (game::self ());
				// Toggle HP Max 0.25/0.5/0.75/1.0
				break;
			case 162:
				qc::ad_togglehpmax (0.25f);
				// Toggle HP Max between 0.5/1.0
				break;
			case 164:
				qc::ad_togglehpmax (0.5f);
				// Toggle notarget block on items
				break;
			case 166:
				qc::ad_togglenotargetblock (game::self ());
				// Toggle no mouse wheel skip
				break;
			case 168:
				qc::ad_togglenomwheelskip (game::self ());
				// Toggle monster body fade/removal
				break;
			case 170:
				qc::ad_togglebodyremoval (game::self ());
				// Display Custom Key inventory
				break;
			case 175:
				qc::ad_display_customkeys (game::self ());
				// Cycle through different custom HUDS
				break;
			case 178:
				qc::ad_CycleThroughHuds (game::self ());
				// Display a list of secret locations
				break;
			case 180:
				qc::ad_display_secrets (game::self ());
				// Display secret locations
				break;
			case 182:
				qc::ad_display_secretlocs (game::self ());
				// Display a list of monsters left
				break;
			case 184:
				qc::ad_display_monsleft (game::self ());
				// Display a table of monster type/qty
				break;
			case 185:
				qc::ad_display_monsqty ();
				// Display a list of Ammo Stats
				break;
			case 186:
				qc::ad_display_ammostats (game::self ());
				// Display current random seed
				break;
			case 190:
				qc::ad_display_randomizer (game::self ());
				// Display current settings
				break;
			case 192:
				qc::ad_display_randflags (game::self ());
				// Display weapon upgrades
				break;
			case 194:
				qc::ad_display_randupgrade (game::self ());
				// Reset seed for Chaos system
				break;
			case 196:
				qc::ad_reset_randomizer (game::self ());
				// Toggle Axe Upgrade
				break;
			case 200:
				qc::ad_toggleupgradeaxe ();
				// Toggle GrappleHook Upgrade
				break;
			case 202:
				qc::ad_toggleupgradehook ();
				// Toggle Shotgun Upgrade
				break;
			case 205:
				qc::ad_toggleupgradessg ();
				// Toggle Lightning Upgrade
				break;
			case 210:
				qc::ad_toggleupgradelg ();
				// Display MOD config flag
				break;
			case 220:
				qc::ad_display_configflag (game::self ());
				// Show exact values of flag
				break;
			case 222:
				qc::ad_showbits_configflag (game::self ());
				// Display all map variables
				break;
			case 225:
				qc::ad_display_mapvar (game::self ());
				// Toggle Dev Helpers (mark/arrow)
				break;
			case 230:
				qc::ad_toggledevhelpers (game::self ());
				// Cycle particle debug
				break;
			case 235:
				qc::ad_CycleParticleDebug (game::self ());
				// Give all sigils to player
				break;
			case 240:
				qc::ad_givesigil (game::self (), qk::ad_SVR_RUNE_ALL);
				// Give various sigil to player
				break;
			case 241:
				qc::ad_givesigil (game::self (), qk::ad_SVR_RUNE_KEY1);
				// Will be reset on map load
				break;
			case 242:
				qc::ad_givesigil (game::self (), qk::ad_SVR_RUNE_KEY2);
				// Mainly used for testing
				break;
			case 243:
				qc::ad_givesigil (game::self (), qk::ad_SVR_RUNE_KEY3);
				break;
			case 244:
				qc::ad_givesigil (game::self (), qk::ad_SVR_RUNE_KEY4);
				// else if (self.impulse == 245) ad_givekey(ad_IT_KEY1 + ad_IT_KEY2); // Both
				break;
			case 245:
				qc::ad_givekey (game::self (), 393216.0f);
				break;
			case 9:
				qc::ad_CheatCommand ();
				break;
			case 246:
				qc::ad_LavaShieldCheat (game::self ());
				break;
			case 247:
				qc::ad_AirTankCheat (game::self ());
				break;
			case 248:
				qc::ad_BlastBeltCheat (game::self ());
				break;
			case 249:
				qc::ad_JumpBootsCheat (game::self ());
				break;
			case 250:
				qc::ad_SharpshooterCheat (game::self ());
				break;
			case 251:
				qc::ad_NailPiercerCheat (game::self ());
				break;
			case 252:
				qc::ad_EnvSuitCheat (game::self ());
				break;
			case 253:
				qc::ad_PentagramCheat (game::self ());
				break;
			case 254:
				qc::ad_InvisibleCheat (game::self ());
				break;
			case 255:
				qc::ad_QuadDamageCheat (game::self ());
				break;
		}
	}
	game::self ().set (&qfields::impulse, 0.0f);
}

// ad/ad_settings.qc:409
void ad_update_worldspawn (float ad_regbitflag, float ad_worldvalue)
{
	QCPP_FN (ad_update_worldspawn);
	if (ad_worldvalue > 0.0f)
	{
		G->ad_configflag = (float)((int)G->ad_configflag | (int)ad_regbitflag);
		return;
	}
	if (ad_worldvalue < 0.0f)
	{
		if ((float)((int)G->ad_configflag & (int)ad_regbitflag) != 0.0f)
		{
			G->ad_configflag = G->ad_configflag - ad_regbitflag;
		}
	}
}

// ad/ad_settings.qc:423
void ad_sycn_worldspawn (Ent self)
{
	QCPP_FN (ad_sycn_worldspawn);
	if (bi::cvar (QS ("saved1")) > 0.0f)
	{
		qc::ad_update_worldspawn (qk::ad_SVR_SPRPARTON, 1.0f);
	}
	if (bi::cvar (QS ("saved2")) > 0.0f)
	{
		qc::ad_update_worldspawn (qk::ad_SVR_FOOTSTEP, 1.0f);
	}
	if (bi::cvar (QS ("saved3")) > 0.0f)
	{
		qc::ad_update_worldspawn (qk::ad_SVR_SHOTGCASE, 1.0f);
	}
	if (bi::cvar (QS ("saved4")) > 0.0f)
	{
		qc::ad_update_worldspawn (qk::ad_SVR_SHOTGPROJ, 1.0f);
	}
	if (bi::cvar (QS ("scratch4")) > 0.0f)
	{
		qc::VR_AD_SetSkill (qk::ad_SKILL_EVIL);
	}
	qc::ad_update_worldspawn (qk::ad_SVR_ITEMOFFSET, self->ad_no_item_offset);
	qc::ad_update_worldspawn (qk::ad_SVR_UPDAXE, self->ad_upgrade_axe);
	qc::ad_update_worldspawn (qk::ad_SVR_UPDGHOOK, self->ad_upgrade_ghook);
	qc::ad_update_worldspawn (qk::ad_SVR_UPDSSG, self->ad_upgrade_ssg);
	qc::ad_update_worldspawn (qk::ad_SVR_UPDLG, self->ad_upgrade_lg);
	qc::ad_update_worldspawn (qk::ad_SVR_ZAWARE, self->ad_no_zaware);
	qc::ad_update_worldspawn (qk::ad_SVR_LIQDAM, self->ad_no_liquiddmg);
}

// ad/ad_settings.qc:446
void ad_sync_serverflags ()
{
	QCPP_FN (ad_sync_serverflags);
	if ((float)((int)G->serverflags & (int)qk::ad_SVR_LIVE) != 0.0f)
	{
		bi::dprint (QS ("\333\323\305\322\326\305\322\306\314\301\307\335 MAP LOAD reset/sync\n"));
		float t0 = (float)((int)G->serverflags & (int)qk::ad_SVR_RUNEFLAG) +
		           (float)((int)G->ad_temp1flag & (int)qk::ad_SVR_WORLDFLAG);
		float ad_checkflag = t0 + (float)((int)G->ad_configflag & (int)qk::ad_SVR_HIGHFLAG);
		G->ad_configflag = ad_checkflag;
		G->serverflags = ad_checkflag;
	}
}

// ad/ad_settings.qc:461
void ad_update_configflag (float ad_regbitflag, float ad_regbitvalue)
{
	QCPP_FN (ad_update_configflag);
	if (ad_regbitvalue == 1.0f)
	{
		G->ad_configflag = (float)((int)G->ad_configflag | (int)ad_regbitflag);
		if ((float)((int)G->serverflags & (int)qk::ad_SVR_LIVE) != 0.0f)
		{
			G->serverflags = (float)((int)G->serverflags | (int)ad_regbitflag);
		}
	}
	else
	{
		G->ad_configflag = G->ad_configflag - (float)((int)G->ad_configflag & (int)ad_regbitflag);
		if ((float)((int)G->serverflags & (int)qk::ad_SVR_LIVE) != 0.0f)
		{
			G->serverflags = G->serverflags - (float)((int)G->serverflags & (int)ad_regbitflag);
		}
	}
	if ((float)((int)ad_regbitflag & (int)qk::ad_SVR_HIGHFLAG) != 0.0f)
	{
		game::dprint (QS ("\333\324\305\315\320\261\335 Changing ("), ad_regbitflag, QS (")\n"));
		G->ad_temp1flag = bi::cvar (QS ("temp1"));
		if (ad_regbitvalue > 0.0f)
		{
			G->ad_temp1flag = (float)((int)G->ad_temp1flag | (int)ad_regbitflag);
		}
		else
		{
			G->ad_temp1flag = G->ad_temp1flag - (float)((int)G->ad_temp1flag & (int)ad_regbitflag);
		}
		bi::cvar_set (QS ("temp1"), Str (QI (bi::ftos (G->ad_temp1flag).bits ())));
	}
}

// ad/ad_settings.qc:491
float ad_query_configflag (float ad_regbitflag)
{
	QCPP_FN (ad_query_configflag);
	return (float)((int)G->ad_configflag & (int)ad_regbitflag);
}

// ad/ad_settings.qc:498
float ad_query_temp1flag (float ad_regbitflag)
{
	QCPP_FN (ad_query_temp1flag);
	return (float)((int)G->ad_temp1flag & (int)ad_regbitflag);
}

// ad/ad_settings.qc:505
void ad_showbits_configflag (Ent self)
{
	QCPP_FN (ad_showbits_configflag);
	float ad_bitcnt;
	game::dprint (QS ("\n\333\303\317\316\306\311\307\335 Configflag ("),
	              G->ad_configflag,
	              QS (")\n"),
	              QS ("--------------------------------------\n"),
	              QS ("\302\351\364\346\354\341\347\240\326\240\304\345\363\343\362\351\360\364\351\357\356\n"));
	float ad_loopcnt = 0.0f;
	while (frame.turn () && (ad_loopcnt < 23.0f))
	{
		if (ad_loopcnt == 0.0f)
		{
			ad_bitcnt = 1.0f;
		}
		else
		{
			ad_bitcnt = qc::ad_mathlib_powbit (ad_loopcnt, 2.0f);
		}
		qc::ad_lftos (self, ad_bitcnt, 7.0f, 0.0f, qk::ad_BUFFER_DPRINT);
		if ((float)((int)G->ad_configflag & (int)ad_bitcnt) != 0.0f)
		{
			bi::dprint (QS (" 1 "));
		}
		else
		{
			bi::dprint (QS (" 0 "));
		}
		switch (qcpp_case (ad_loopcnt))
		{
			case 0:
				bi::dprint (QS ("Rune 1\n"));
				break;
			case 1:
				bi::dprint (QS ("Rune 2\n"));
				break;
			case 2:
				bi::dprint (QS ("Rune 3\n"));
				break;
			case 3:
				bi::dprint (QS ("Rune 4\n"));
				break;
			case 4:
				bi::dprint (QS ("Spawn bit 1\n"));
				break;
			case 5:
				bi::dprint (QS ("Spawn bit 2\n"));
				break;
			case 6:
				bi::dprint (QS ("Spawn bit 3\n"));
				break;
			case 7:
				bi::dprint (QS ("Serverflag has active data\n\n"));
				break;
			case 8:
				bi::dprint (QS ("Ammo/HP item are offset\n"));
				break;
			case 9:
				bi::dprint (QS ("Always use sprite particles\n"));
				break;
			case 10:
				bi::dprint (QS ("Turn ON particle system\n"));
				break;
			case 11:
				bi::dprint (QS ("Turn OFF Dev helpers\n\n"));
				break;
			case 12:
				bi::dprint (QS ("Shadow Axe\n"));
				break;
			case 13:
				bi::dprint (QS ("Widowmaker\n"));
				break;
			case 14:
				bi::dprint (QS ("Plasma Gun\n"));
				break;
			case 15:
				bi::dprint (QS ("Grapple Hook\n\n"));
				break;
			case 16:
				bi::dprint (QS ("--\n"));
				break;
			case 17:
				bi::dprint (QS ("Shotgun projectiles\n"));
				break;
			case 18:
				bi::dprint (QS ("Shotgun casings\n"));
				break;
			case 19:
				bi::dprint (QS ("Z aware monsters\n"));
				break;
			case 20:
				bi::dprint (QS ("Enemy/player footsteps\n"));
				break;
			case 21:
				bi::dprint (QS ("MWheel NG/SNG Skip\n"));
				break;
			case 22:
				bi::dprint (QS ("Monster Liquid damage\n"));
				break;
			case 23:
				bi::dprint (QS ("--\n"));
				break;
		}
		ad_loopcnt = ad_loopcnt + 1.0f;
	}
	bi::dprint (QS ("-----------------------------------\n"));
}

// ad/ad_settings.qc:554
void ad_sync_configflag ()
{
	QCPP_FN (ad_sync_configflag);
	if ((float)((int)G->serverflags & (int)qk::ad_SVR_LIVE) != 0.0f)
	{
		bi::dprint (QS ("\333\323\305\322\326\305\322\306\314\301\307\335 LIVE data detected\n"));
		float ad_checkflag = (float)((int)G->serverflags & (int)qk::ad_SVR_LOWFLAG) +
		                     (float)((int)G->ad_configflag & (int)qk::ad_SVR_HIGHFLAG);
		G->serverflags = (float)((int)ad_checkflag | (int)qk::ad_SVR_LIVE);
		G->ad_configflag = G->serverflags;
		return;
	}
	bi::dprint (QS ("\333\323\305\322\326\305\322\306\314\301\307\335 new game detected\n"));
	G->serverflags = (float)((int)G->ad_configflag | (int)qk::ad_SVR_LIVE);
}

// ad/ad_settings.qc:577
void ad_display_configflag (Ent self)
{
	QCPP_FN (ad_display_configflag);
	if (G->ad_developer == 0.0f)
	{
		return;
	}
	bi::dprint (QS ("\n\333\303\317\316\306\311\307\335 MOD Settings ("));
	if ((float)((int)G->ad_configflag & (int)qk::ad_SVR_LIVE) != 0.0f)
	{
		game::dprint (G->ad_configflag - qk::ad_SVR_LIVE);
	}
	else
	{
		game::dprint (G->ad_configflag);
	}
	if ((float)((int)G->ad_configflag & (int)qk::ad_SVR_LIVE) != 0.0f)
	{
		bi::dprint (QS (") L\n"));
	}
	else
	{
		bi::dprint (QS (")\n"));
	}
	bi::dprint (QS ("--------------------------------------\n"));
	if (qc::ad_query_configflag (qk::ad_SVR_PARTICLES) != 0.0f)
	{
		bi::dprint (QS ("+ Particle System enabled\n"));
	}
	else
	{
		bi::dprint (QS ("- Particle System disabled\n"));
	}
	if (qc::ad_query_configflag (qk::ad_SVR_SPRPARTON) || (E (G->world)->ad_sprite_particles == 1.0f))
	{
		bi::dprint (QS ("* Sprite/Dot particles ONLY\n"));
	}
	if (qc::ad_query_weathersystem () == 1.0f)
	{
		bi::dprint (QS ("+ Weather System enabled\n"));
	}
	else
	{
		bi::dprint (QS ("- Weather System disabled\n"));
	}
	if (G->ad_ext_active != 0.0f)
	{
		if (bi::cvar (QS ("cl_nocsqc")) == 1.0f)
		{
			bi::dprint (QS ("- Client Server QC HUD disabled\n"));
		}
		else if (self->ad_ext_csqc > 0.0f)
		{
			bi::dprint (QS ("+ Client Server QC HUD enabled\n"));
		}
	}
	else
	{
		bi::dprint (QS ("* Server side engine HUD active\n"));
	}
	if (bi::cvar (QS ("scratch1")) > 0.0f)
	{
		bi::dprint (QS ("+ Scratch1 CSQC Hud ("));
		bi::dprint (bi::ftos (bi::cvar (QS ("scratch1"))));
		bi::dprint (QS (") active\n"));
	}
	if (bi::cvar (QS ("scratch2")) > 0.0f)
	{
		bi::dprint (QS ("+ Scratch2 Seed ("));
		bi::dprint (bi::ftos (bi::cvar (QS ("scratch2"))));
		bi::dprint (QS (") active\n"));
	}
	if (bi::cvar (QS ("scratch3")) > 0.0f)
	{
		bi::dprint (QS ("+ Scratch3 Chaos mode ("));
		bi::dprint (bi::ftos (bi::cvar (QS ("scratch3"))));
		bi::dprint (QS (") active\n"));
	}
	if (bi::cvar (QS ("scratch4")) > 0.0f)
	{
		bi::dprint (QS ("+ Scratch4 Skill 4 (EVIL) enabled\n"));
	}
	if (bi::cvar (QS ("saved1")) > 0.0f)
	{
		bi::dprint (QS ("- Saved1 Sprite Particles enabled\n"));
	}
	if (bi::cvar (QS ("saved2")) > 0.0f)
	{
		bi::dprint (QS ("- Saved2 Enemy/player footsteps off\n"));
	}
	if (bi::cvar (QS ("saved3")) > 0.0f)
	{
		bi::dprint (QS ("- Saved3 Shotgun casings disabled\n"));
	}
	if (bi::cvar (QS ("saved4")) > 0.0f)
	{
		bi::dprint (QS ("- Saved4 Shotgun Projectiles disabled\n"));
	}
	if (E (G->world)->ad_upgrade_axe < 0.0f)
	{
		bi::dprint (QS ("W Axe Upg Removed on Worldspawn\n"));
	}
	else if (E (G->world)->ad_upgrade_axe > 0.0f)
	{
		bi::dprint (QS ("W Axe Upg Added on Worldspawn\n"));
	}
	else
	{
		if (qc::ad_query_temp1flag (qk::ad_SVR_UPDAXE) != 0.0f)
		{
			bi::dprint (QS ("* Axe Upgrade in quake.rc\n"));
		}
		else
		{
			if (qc::ad_query_configflag (qk::ad_SVR_UPDAXE) != 0.0f)
			{
				bi::dprint (QS ("+ Axe Upgrade from inventory\n"));
			}
			else
			{
				bi::dprint (QS ("- NO Axe upgrade detected\n"));
			}
		}
	}
	if (E (G->world)->ad_upgrade_ghook < 0.0f)
	{
		bi::dprint (QS ("W GHook Removed on Worldspawn\n"));
	}
	else if (E (G->world)->ad_upgrade_ghook > 0.0f)
	{
		bi::dprint (QS ("W GHook Added on Worldspawn\n"));
	}
	else
	{
		bi::dprint (QS ("- NO Grapple Hook detected\n"));
	}
	if (E (G->world)->ad_upgrade_ssg < 0.0f)
	{
		bi::dprint (QS ("W SSG Upg Removed on Worldspawn\n"));
	}
	else if (E (G->world)->ad_upgrade_ssg > 0.0f)
	{
		bi::dprint (QS ("W SSG Upg Added on Worldspawn\n"));
	}
	else
	{
		if (qc::ad_query_temp1flag (qk::ad_SVR_UPDSSG) != 0.0f)
		{
			bi::dprint (QS ("* SSG Upgrade in quake.rc\n"));
		}
		else
		{
			if (qc::ad_query_configflag (qk::ad_SVR_UPDSSG) != 0.0f)
			{
				bi::dprint (QS ("+ SSG Upgrade from inventory\n"));
			}
			else
			{
				bi::dprint (QS ("- NO SSG upgrade detected\n"));
			}
		}
	}
	if (E (G->world)->ad_upgrade_lg < 0.0f)
	{
		bi::dprint (QS ("W LG Upg Removed on Worldspawn\n"));
	}
	else if (E (G->world)->ad_upgrade_lg > 0.0f)
	{
		bi::dprint (QS ("W LG Upg Added on Worldspawn\n"));
	}
	else
	{
		if (qc::ad_query_temp1flag (qk::ad_SVR_UPDLG) != 0.0f)
		{
			bi::dprint (QS ("* LG Upgrade in quake.rc\n"));
		}
		else
		{
			if (qc::ad_query_configflag (qk::ad_SVR_UPDLG) != 0.0f)
			{
				bi::dprint (QS ("+ LG Upgrade from inventory\n"));
			}
			else
			{
				bi::dprint (QS ("- NO LG upgrade detected\n"));
			}
		}
	}
	if (E (G->world)->ad_no_sgprojectile > 0.0f)
	{
		bi::dprint (QS ("W SG Projs Disabled on worldspawn\n"));
	}
	else
	{
		if (qc::ad_query_configflag (qk::ad_SVR_SHOTGPROJ) != 0.0f)
		{
			bi::dprint (QS ("- Shotgun hitscan system\n"));
		}
		else
		{
			bi::dprint (QS ("+ Shotgun projectiles system\n"));
		}
	}
	if (E (G->world)->ad_no_sgcasing > 0.0f)
	{
		bi::dprint (QS ("W SG Casing Disabled on worldspawn\n"));
	}
	else
	{
		if (qc::ad_query_configflag (qk::ad_SVR_SHOTGCASE) != 0.0f)
		{
			bi::dprint (QS ("- Shotgun casing disabled\n"));
		}
		else
		{
			bi::dprint (QS ("+ Shotgun casing enabled\n"));
		}
	}
	if (G->ad_playerprojsize == 0.0f)
	{
		bi::dprint (QS ("+ Large Projectile Collision\n"));
	}
	else
	{
		bi::dprint (QS ("- Small Projectile Collision\n"));
	}
	if (!QI (qc::ad_CheckZeroVector (E (G->world)->ad_plasmagun_dmg)))
	{
		game::dprint (QS ("+ Plasma gun damage ("),
		              qbi::rint (G->ad_map_plasmagundmg.x),
		              QS (" "),
		              qbi::rint (G->ad_map_plasmagundmg.y),
		              QS (" "),
		              qbi::rint (G->ad_map_plasmagundmg.z),
		              QS (")\n"));
	}
	if (!QI (qc::ad_CheckZeroVector (E (G->world)->ad_player_health)))
	{
		game::dprint (QS ("+ Player Max HP ("),
		              qbi::rint (E (G->world)->ad_player_health.x),
		              QS (" "),
		              qbi::rint (E (G->world)->ad_player_health.y),
		              QS (") Skill ("),
		              qbi::rint (E (G->world)->ad_player_health.z),
		              QS (")\n"));
	}
	if (!QI (qc::ad_CheckZeroVector (E (G->world)->ad_bleeding_dmg)))
	{
		bi::dprint (QS ("+ Bleeding %/HoT/Pause ("));
		qc::ad_lftos (self, E (G->world)->ad_bleeding_dmg.x, 1.0f, 2.0f, qk::ad_BUFFER_DPRINT);
		game::dprint (QS (" "), E (G->world)->ad_bleeding_dmg.y, QS (" "), E (G->world)->ad_bleeding_dmg.z, QS (")\n"));
	}
	if (qc::ad_query_configflag (qk::ad_SVR_ITEMOFFSET) != 0.0f)
	{
		bi::dprint (QS ("+ All items use center origin\n"));
	}
	else
	{
		bi::dprint (QS ("- All items use corner origin\n"));
	}
	bi::dprint (QS ("+ All items are randomly rotated\n"));
	if (G->ad_autoaim_cvar >= 1.0f)
	{
		bi::dprint (QS ("+ Player weapon autoaim disabled\n"));
	}
	else
	{
		bi::dprint (QS ("- Player weapon autoaim enabled\n"));
	}
	if (qc::ad_query_configflag (qk::ad_SVR_ZAWARE) != 0.0f)
	{
		bi::dprint (QS ("- Z Aware Monster combat disabled\n"));
	}
	else
	{
		bi::dprint (QS ("+ Z Aware Monster combat enabled\n"));
	}
	if (qc::ad_query_configflag (qk::ad_SVR_FOOTSTEP) != 0.0f)
	{
		bi::dprint (QS ("- footstep sounds disabled\n"));
	}
	else
	{
		bi::dprint (QS ("+ footstep sounds enabled\n"));
	}
	if (qc::ad_query_configflag (qk::ad_SVR_LIQDAM) != 0.0f)
	{
		bi::dprint (QS ("- monster liquid damage disabled\n"));
	}
	else
	{
		bi::dprint (QS ("+ monster liquid damage enabled\n"));
	}
	if (qc::ad_query_configflag (qk::ad_SVR_DEVHELPER) != 0.0f)
	{
		bi::dprint (QS ("- Dev helpers (mark/arrow) disabled\n"));
	}
	else
	{
		bi::dprint (QS ("+ Dev helpers (mark/arrow) enabled\n"));
	}
	if (qc::ad_query_configflag (qk::ad_SVR_MWHEELSKIP) != 0.0f)
	{
		bi::dprint (QS ("- MWheel ng/sng skip disabled\n"));
	}
	else
	{
		bi::dprint (QS ("+ MWheel ng/sng skip enabled\n"));
	}
	if (G->ad_map_bodyfadeaway > 0.0f)
	{
		bi::dprint (QS ("+ Monster dead body fade away\n"));
	}
	else
	{
		bi::dprint (QS ("- No fade away for monster bodies\n"));
	}
	if (G->ad_map_bodyflrcheck > 0.0f)
	{
		bi::dprint (QS ("+ Monster dead body check floor\n"));
	}
	else
	{
		bi::dprint (QS ("- No floor checks for monster bodies\n"));
	}
	if (G->ad_map_passivestate > 0.0f)
	{
		bi::dprint (QS ("+ All monsters start in passive mode\n"));
	}
	if (E (G->world)->ad_ckeyhint == 1.0f)
	{
		bi::dprint (QS ("- Arcane Key Inventory Msg disabled\n"));
	}
	else
	{
		bi::dprint (QS ("+ Arcane Key Inventory Msg enabled\n"));
	}
	if (G->ad_map_notrackondeath == 1.0f)
	{
		bi::dprint (QS ("+ No missile tracking on death\n"));
	}
	else
	{
		bi::dprint (QS ("- Missile tracking uses default\n"));
	}
	if (!QI (qc::ad_CheckZeroVector (E (G->world)->ad_hazard_dmg)))
	{
		game::dprint (QS ("+ Hazard dmg Wa ("),
		              G->ad_map_hazarddmg_x,
		              QS (") Sl ("),
		              G->ad_map_hazarddmg_y,
		              QS (") La ("),
		              G->ad_map_hazarddmg_z,
		              QS (")\n"));
	}
	if (G->ad_map_jumpheight != qk::ad_DEF_JUMPHEIGHT)
	{
		game::dprint (QS ("+ Player jump height ("), G->ad_map_jumpheight, QS (")\n"));
	}
	if (E (G->world)->ad_fall_speedlow != 0.0f)
	{
		game::dprint (QS ("+ Player Fall Speed Low ("), G->ad_map_fallspeedlow, QS (")\n"));
	}
	if (E (G->world)->ad_fall_speedhigh != 0.0f)
	{
		game::dprint (QS ("+ Player Fall Speed High ("), G->ad_map_fallspeedhigh, QS (")\n"));
	}
	if (E (G->world)->ad_fall_dmg != 0.0f)
	{
		game::dprint (QS ("+ Player Fall Damage ("), G->ad_map_falldmg, QS (")\n"));
	}
	if (E (G->world)->ad_fall_dmgwater != 0.0f)
	{
		game::dprint (QS ("+ Player Fall Water Damage ("), G->ad_map_falldmgwater, QS (")\n"));
	}
	if (G->ad_fog_active && G->ad_fog_control.bits ())
	{
		bi::dprint (QS ("+ Gfog ("));
		qc::ad_lftos (self, E (G->ad_fog_control)->ad_fog_currden, 2.0f, 3.0f, qk::ad_BUFFER_DPRINT);
		bi::dprint (QS (")("));
		qc::ad_lftos (self, E (G->ad_fog_control)->ad_fog_currcol.x, 1.0f, 3.0f, qk::ad_BUFFER_DPRINT);
		bi::dprint (QS (" "));
		qc::ad_lftos (self, E (G->ad_fog_control)->ad_fog_currcol.y, 1.0f, 3.0f, qk::ad_BUFFER_DPRINT);
		bi::dprint (QS (" "));
		qc::ad_lftos (self, E (G->ad_fog_control)->ad_fog_currcol.z, 1.0f, 3.0f, qk::ad_BUFFER_DPRINT);
		bi::dprint (QS (")\n"));
	}
	else
	{
		bi::dprint (QS ("* Global fog default not defined\n"));
	}
	if (G->ad_skyfog_active && G->ad_skyfog_control.bits ())
	{
		bi::dprint (QS ("+ Skyfog density changed ("));
		qc::ad_lftos (self, E (G->ad_skyfog_control)->ad_skyfog_currden, 1.0f, 3.0f, qk::ad_BUFFER_DPRINT);
		bi::dprint (QS (")\n"));
	}
	else
	{
		bi::dprint (QS ("* Sky fog default not defined\n"));
	}
	if (G->ad_liquid_alpha != 1.0f)
	{
		bi::dprint (QS ("+ Water Alpha has changed ("));
		qc::ad_lftos (self, G->ad_liquid_alpha, 0.0f, 3.0f, qk::ad_BUFFER_DPRINT);
		bi::dprint (QS (")\n"));
	}
	if (G->ad_map_gravity != qk::ad_DEF_GRAVITY)
	{
		game::dprint (QS ("+ Map gravity has changed ("), G->ad_map_gravity, QS (")\n"));
	}
	game::dprint (QS ("+ Lightstyle compiler lights at ("), G->ad_mapstyle_start, QS (")\n"));
	if (G->ad_engine == qk::ad_ENG_DPEXT)
	{
		bi::dprint (QS ("+ DP features ( "));
		if (G->ad_ext_dpfog != 0.0f)
		{
			bi::dprint (QS ("FOG "));
		}
		if (G->ad_ext_dpsurf != 0.0f)
		{
			bi::dprint (QS ("SURF "));
		}
		if (G->ad_ext_dprain != 0.0f)
		{
			bi::dprint (QS ("RAIN "));
		}
		if (G->ad_ext_dpsnow != 0.0f)
		{
			bi::dprint (QS ("SNOW "));
		}
		bi::dprint (QS (")\n"));
	}
	if ((G->ad_engine == qk::ad_ENG_DPEXT) && G->ad_ext_fteskin)
	{
		bi::dprint (QS ("+ FTE features ( "));
		if (G->ad_ext_fteskin != 0.0f)
		{
			bi::dprint (QS ("SKIN/LADDER "));
		}
		bi::dprint (QS (")\n"));
	}
	if (G->coop > 0.0f)
	{
		if (G->ad_coop_weapons == 0.0f)
		{
			bi::dprint (QS ("+ COOP weapons respawn TRUE\n"));
		}
		else
		{
			bi::dprint (QS ("- COOP weapons respawn FALSE\n"));
		}
		if (G->ad_coop_ammoboxes == 0.0f)
		{
			bi::dprint (QS ("- COOP ammo boxes respawn FALSE\n"));
		}
		else
		{
			bi::dprint (QS ("+ COOP ammo boxes respawn TRUE\n"));
		}
		if (G->ad_coop_health == 0.0f)
		{
			bi::dprint (QS ("- COOP health packs respawn FALSE\n"));
		}
		else
		{
			bi::dprint (QS ("+ COOP health packs respawn TRUE\n"));
		}
		if (G->ad_coop_powerups == 0.0f)
		{
			bi::dprint (QS ("- COOP powerups respawn FALSE\n"));
		}
		else
		{
			bi::dprint (QS ("+ COOP powerups respawn TRUE\n"));
		}
	}
	bi::dprint (QS ("--------------------------------------\n"));
}

// ad/ad_settings.qc:816
void ad_givesigil (Ent self, float ad_sigil_bit)
{
	QCPP_FN (ad_givesigil);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (self) != 0.0f)
	{
		return;
	}
	game::dprint (QS ("\333\323\311\307\311\314\335 Server updated ("), ad_sigil_bit, QS (")\n"));
	if ((float)((int)ad_sigil_bit & (int)qk::ad_SVR_RUNE_KEY1) != 0.0f)
	{
		qc::ad_update_configflag (qk::ad_SVR_RUNE_KEY1, 1.0f);
	}
	if ((float)((int)ad_sigil_bit & (int)qk::ad_SVR_RUNE_KEY2) != 0.0f)
	{
		qc::ad_update_configflag (qk::ad_SVR_RUNE_KEY2, 1.0f);
	}
	if ((float)((int)ad_sigil_bit & (int)qk::ad_SVR_RUNE_KEY3) != 0.0f)
	{
		qc::ad_update_configflag (qk::ad_SVR_RUNE_KEY3, 1.0f);
	}
	if ((float)((int)ad_sigil_bit & (int)qk::ad_SVR_RUNE_KEY4) != 0.0f)
	{
		qc::ad_update_configflag (qk::ad_SVR_RUNE_KEY4, 1.0f);
	}
}

// ad/ad_settings.qc:831
void ad_givekey (Ent self, float ad_key_bit)
{
	QCPP_FN (ad_givekey);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (self) != 0.0f)
	{
		return;
	}
	game::dprint (QS ("\333\313\305\331\323\335 Inventory updated ("), ad_key_bit, QS (")\n"));
	if ((float)((int)ad_key_bit & (int)qk::IT_KEY1) != 0.0f)
	{
		self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_KEY1));
	}
	if ((float)((int)ad_key_bit & (int)qk::IT_KEY2) != 0.0f)
	{
		self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_KEY2));
	}
}

// ad/ad_settings.qc:846
void ad_toggleautoaim (Ent self)
{
	QCPP_FN (ad_toggleautoaim);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	if (G->ad_autoaim_cvar >= 1.0f)
	{
		G->ad_autoaim_cvar = 0.930000007f;
	}
	else
	{
		G->ad_autoaim_cvar = 1.0f;
	}
	bi::cvar_set (QS ("sv_aim"), Str (QI (bi::ftos (G->ad_autoaim_cvar).bits ())));
	qc::sprint (self, QS ("\333\311\355\360\365\354\363\345\335 Auto aim state ("));
	if (G->ad_autoaim_cvar < 1.0f)
	{
		qc::sprint (self, QS ("ON)\n"));
		return;
	}
	qc::sprint (self, QS ("OFF)\n"));
}

// ad/ad_settings.qc:863
void ad_toggleprojsize (Ent self)
{
	QCPP_FN (ad_toggleprojsize);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	if (G->ad_playerprojsize == 1.0f)
	{
		G->ad_playerprojsize = 0.0f;
	}
	else
	{
		G->ad_playerprojsize = 1.0f;
	}
	qc::sprint (self, QS ("\333\311\355\360\365\354\363\345\335 Player proj size ("));
	if (G->ad_playerprojsize == 1.0f)
	{
		qc::sprint (self, QS ("SMALL)\n"));
		return;
	}
	qc::sprint (self, QS ("LARGE)\n"));
}

// ad/ad_settings.qc:879
void ad_togglezaware (Ent self)
{
	QCPP_FN (ad_togglezaware);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	if (qc::ad_query_configflag (qk::ad_SVR_ZAWARE) != 0.0f)
	{
		qc::ad_update_configflag (qk::ad_SVR_ZAWARE, 0.0f);
	}
	else
	{
		qc::ad_update_configflag (qk::ad_SVR_ZAWARE, 1.0f);
	}
	qc::sprint (self, QS ("\333\311\355\360\365\354\363\345\335 Z Aware Monsters ("));
	if (qc::ad_query_configflag (qk::ad_SVR_ZAWARE) != 0.0f)
	{
		qc::sprint (self, QS ("Disabled)\n"));
		return;
	}
	qc::sprint (self, QS ("Enabled)\n"));
}

// ad/ad_settings.qc:895
void ad_togglepixels (Ent self)
{
	QCPP_FN (ad_togglepixels);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	qc::sprint (self, QS ("\333\323\305\324\324\311\316\307\323\335 texture filtering ("));
	if (G->ad_pixelmode == 1.0f)
	{
		G->ad_pixelmode = 0.0f;
		qc::stuffcmd (self, QS ("\ngl_texturemode GL_LINEAR_MIPMAP_LINEAR\n"));
		qc::sprint (self, QS ("blurry)\n"));
		return;
	}
	G->ad_pixelmode = 1.0f;
	qc::stuffcmd (self, QS ("\ngl_texturemode GL_NEAREST_MIPMAP_LINEAR\n"));
	qc::sprint (self, QS ("crispy)\n"));
}

// ad/ad_settings.qc:915
void ad_togglefootstep (Ent self)
{
	QCPP_FN (ad_togglefootstep);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	if (qc::ad_query_configflag (qk::ad_SVR_FOOTSTEP) != 0.0f)
	{
		qc::ad_update_configflag (qk::ad_SVR_FOOTSTEP, 0.0f);
	}
	else
	{
		qc::ad_update_configflag (qk::ad_SVR_FOOTSTEP, 1.0f);
	}
	qc::sprint (self, QS ("\333\311\355\360\365\354\363\345\335 footsteps ("));
	if (qc::ad_query_configflag (qk::ad_SVR_FOOTSTEP) != 0.0f)
	{
		qc::sprint (self, QS ("OFF)\n"));
		return;
	}
	qc::sprint (self, QS ("ON)\n"));
}

// ad/ad_settings.qc:931
void ad_toggleliquiddmg (Ent self)
{
	QCPP_FN (ad_toggleliquiddmg);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	if (qc::ad_query_configflag (qk::ad_SVR_LIQDAM) != 0.0f)
	{
		qc::ad_update_configflag (qk::ad_SVR_LIQDAM, 0.0f);
	}
	else
	{
		qc::ad_update_configflag (qk::ad_SVR_LIQDAM, 1.0f);
	}
	qc::sprint (self, QS ("\333\311\355\360\365\354\363\345\335 Monster Liquid Damage ("));
	if (qc::ad_query_configflag (qk::ad_SVR_LIQDAM) != 0.0f)
	{
		qc::sprint (self, QS ("OFF)\n"));
		return;
	}
	qc::sprint (self, QS ("ON)\n"));
}

// ad/ad_settings.qc:947
void ad_toggleshotgunproj (Ent self)
{
	QCPP_FN (ad_toggleshotgunproj);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	if (qc::ad_query_configflag (qk::ad_SVR_SHOTGPROJ) != 0.0f)
	{
		qc::ad_update_configflag (qk::ad_SVR_SHOTGPROJ, 0.0f);
	}
	else
	{
		qc::ad_update_configflag (qk::ad_SVR_SHOTGPROJ, 1.0f);
	}
	qc::sprint (self, QS ("\333\311\355\360\365\354\363\345\335 Shotgun Projectiles ("));
	if (qc::ad_query_configflag (qk::ad_SVR_SHOTGPROJ) != 0.0f)
	{
		qc::sprint (self, QS ("OFF)\n"));
		return;
	}
	qc::sprint (self, QS ("ON)\n"));
}

// ad/ad_settings.qc:963
void ad_toggleshotguncase (Ent self)
{
	QCPP_FN (ad_toggleshotguncase);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	if (qc::ad_query_configflag (qk::ad_SVR_SHOTGCASE) != 0.0f)
	{
		qc::ad_update_configflag (qk::ad_SVR_SHOTGCASE, 0.0f);
	}
	else
	{
		qc::ad_update_configflag (qk::ad_SVR_SHOTGCASE, 1.0f);
	}
	qc::sprint (self, QS ("\333\311\355\360\365\354\363\345\335 Shotgun Casing ("));
	if (qc::ad_query_configflag (qk::ad_SVR_SHOTGCASE) != 0.0f)
	{
		qc::sprint (self, QS ("OFF)\n"));
		return;
	}
	qc::sprint (self, QS ("ON)\n"));
}

// ad/ad_settings.qc:979
void ad_togglenomwheelskip (Ent self)
{
	QCPP_FN (ad_togglenomwheelskip);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	if (qc::ad_query_configflag (qk::ad_SVR_MWHEELSKIP) != 0.0f)
	{
		qc::ad_update_configflag (qk::ad_SVR_MWHEELSKIP, 0.0f);
	}
	else
	{
		qc::ad_update_configflag (qk::ad_SVR_MWHEELSKIP, 1.0f);
	}
	qc::sprint (self, QS ("\333\311\355\360\365\354\363\345\335 Mouse Wheel NG/SNG skip ("));
	if (qc::ad_query_configflag (qk::ad_SVR_MWHEELSKIP) != 0.0f)
	{
		qc::sprint (self, QS ("OFF)\n"));
		return;
	}
	qc::sprint (self, QS ("ON)\n"));
}

// ad/ad_settings.qc:995
void ad_toggletrackmissile (Ent self)
{
	QCPP_FN (ad_toggletrackmissile);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	if (G->ad_map_notrackondeath == 1.0f)
	{
		G->ad_map_notrackondeath = 0.0f;
	}
	else
	{
		G->ad_map_notrackondeath = 1.0f;
	}
	qc::sprint (self, QS ("\333\311\355\360\365\354\363\345\335 Tracking Missiles ("));
	if (G->ad_map_notrackondeath == 0.0f)
	{
		qc::sprint (self, QS ("OFF)\n"));
		return;
	}
	qc::sprint (self, QS ("ON)\n"));
}

// ad/ad_settings.qc:1011
void ad_togglecoopartifacts (Ent self)
{
	QCPP_FN (ad_togglecoopartifacts);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Coop only
	if (qc::ad_impulse_cooponlymode (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	qc::sprint (self, QS ("\333\323\305\324\324\311\316\307\323\335 COOP Drop Artifacts ("));
	if (G->ad_coop_artifacts == 1.0f)
	{
		G->ad_coop_artifacts = 0.0f;
		qc::sprint (self, QS ("OFF)\n"));
		return;
	}
	G->ad_coop_artifacts = 1.0f;
	qc::sprint (self, QS ("ON)\n"));
}

// ad/ad_settings.qc:1030
void ad_togglecoopweapons (Ent self)
{
	QCPP_FN (ad_togglecoopweapons);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Coop only
	if (qc::ad_impulse_cooponlymode (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	qc::sprint (self, QS ("\333\323\305\324\324\311\316\307\323\335 COOP Weapons Respawn ("));
	if (G->ad_coop_weapons == 1.0f)
	{
		G->ad_coop_weapons = 0.0f;
		qc::sprint (self, QS ("ON)\n"));
		return;
	}
	G->ad_coop_weapons = 1.0f;
	qc::sprint (self, QS ("OFF)\n"));
}

// ad/ad_settings.qc:1049
void ad_togglecoopammoboxes (Ent self)
{
	QCPP_FN (ad_togglecoopammoboxes);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Coop only
	if (qc::ad_impulse_cooponlymode (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	qc::sprint (self, QS ("\333\323\305\324\324\311\316\307\323\335 COOP Ammo Boxes Respawn ("));
	if (G->ad_coop_ammoboxes == 1.0f)
	{
		G->ad_coop_ammoboxes = 0.0f;
		qc::sprint (self, QS ("OFF)\n"));
		return;
	}
	G->ad_coop_ammoboxes = 1.0f;
	qc::sprint (self, QS ("ON)\n"));
}

// ad/ad_settings.qc:1068
void ad_togglecoophealth (Ent self)
{
	QCPP_FN (ad_togglecoophealth);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Coop only
	if (qc::ad_impulse_cooponlymode (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	qc::sprint (self, QS ("\333\323\305\324\324\311\316\307\323\335 COOP Health Packs Respawn ("));
	if (G->ad_coop_health == 1.0f)
	{
		G->ad_coop_health = 0.0f;
		qc::sprint (self, QS ("OFF)\n"));
		return;
	}
	G->ad_coop_health = 1.0f;
	qc::sprint (self, QS ("ON)\n"));
}

// ad/ad_settings.qc:1087
void ad_togglecooppowerups (Ent self)
{
	QCPP_FN (ad_togglecooppowerups);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Coop only
	if (qc::ad_impulse_cooponlymode (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	qc::sprint (self, QS ("\333\323\305\324\324\311\316\307\323\335 COOP Powerups Respawn ("));
	if (G->ad_coop_powerups == 1.0f)
	{
		G->ad_coop_powerups = 0.0f;
		qc::sprint (self, QS ("OFF)\n"));
		return;
	}
	G->ad_coop_powerups = 1.0f;
	qc::sprint (self, QS ("ON)\n"));
}

// ad/ad_settings.qc:1106
float ad_query_weathersystem ()
{
	QCPP_FN (ad_query_weathersystem);
	if (!QI (G->ad_ext_active))
	{
		return 0.0f;
	}
	if ((!G->ad_ext_dprain) || (!G->ad_ext_dpsnow))
	{
		return 0.0f;
	}
	return G->ad_weathersys;
}

// ad/ad_settings.qc:1117
void ad_toggleweather (Ent self)
{
	QCPP_FN (ad_toggleweather);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	if (!QI (G->ad_ext_active))
	{
		qc::sprint (self, QS ("\333\311\355\360\365\354\363\345\335 Engine does not support weather.\n"));
		return;
	}
	if ((!G->ad_ext_dprain) || (!G->ad_ext_dpsnow))
	{
		qc::sprint (self, QS ("\333\311\355\360\365\354\363\345\335 Weather particles not available.\n"));
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	if (G->ad_weathersys == 1.0f)
	{
		G->ad_weathersys = 0.0f;
	}
	else
	{
		G->ad_weathersys = 1.0f;
	}
	qc::sprint (self, QS ("\333\311\355\360\365\354\363\345\335 Particle weather system ("));
	if (G->ad_weathersys == 0.0f)
	{
		qc::sprint (self, QS ("OFF)\n"));
	}
	else
	{
		qc::sprint (self, QS ("ON)\n"));
	}
	if (bi::ad_checkextension (QS ("FTE_SV_POINTPARTICLES").id ()) != 0.0f)
	{
		if (G->ad_weathersys == 1.0f)
		{
			qc::stuffcmd (self, QS ("\nr_part_rain 1\n"));
			return;
		}
		qc::stuffcmd (self, QS ("\nr_part_rain 0\n"));
		return;
	}
	if (G->ad_weathersys == 1.0f)
	{
		qc::stuffcmd (self, QS ("\ncl_particles_rain 1\n"));
		qc::stuffcmd (self, QS ("\ncl_particles_snow 1\n"));
		return;
	}
	qc::stuffcmd (self, QS ("\ncl_particles_rain 0\n"));
	qc::stuffcmd (self, QS ("\ncl_particles_snow 0\n"));
}

// ad/ad_settings.qc:1166
void ad_togglebodyremoval (Ent self)
{
	QCPP_FN (ad_togglebodyremoval);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	if (G->ad_map_bodyfadeaway > 0.0f)
	{
		G->ad_map_bodyfadeaway = 0.0f;
	}
	else
	{
		G->ad_map_bodyfadeaway = 5.0f;
	}
	qc::sprint (self, QS ("\333\311\355\360\365\354\363\345\335 Monster body removal ("));
	if (G->ad_map_bodyfadeaway > 0.0f)
	{
		qc::sprint (self, QS ("ON)\n"));
		return;
	}
	qc::sprint (self, QS ("OFF)\n"));
}

// ad/ad_settings.qc:1183
void ad_togglenotargetblock (Ent self)
{
	QCPP_FN (ad_togglenotargetblock);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	G->ad_map_notargetblock = 1.0f - G->ad_map_notargetblock;
	qc::sprint (self, QS ("\333\311\355\360\365\354\363\345\335 notarget item block ("));
	if (G->ad_map_notargetblock > 0.0f)
	{
		qc::sprint (self, QS ("OFF)\n"));
		return;
	}
	qc::sprint (self, QS ("ON)\n"));
}

// ad/ad_settings.qc:1198
void ad_display_randomizer (Ent self)
{
	QCPP_FN (ad_display_randomizer);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	qc::ad_displaycenter_randomseed (self);
}

// ad/ad_settings.qc:1209
void ad_display_randflags (Ent self)
{
	QCPP_FN (ad_display_randflags);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	qc::ad_displaydebug_randflags (self);
}

// ad/ad_settings.qc:1220
void ad_display_randupgrade (Ent self)
{
	QCPP_FN (ad_display_randupgrade);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	qc::ad_displaydebug_weaponupgrades (self);
}

// ad/ad_settings.qc:1231
void ad_reset_randomizer (Ent self)
{
	QCPP_FN (ad_reset_randomizer);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	qc::ad_rnd_ResetRandomSeed (self, qk::ad_RND_ACTIVERESET);
}

// ad/ad_settings.qc:1245
void ad_togglehpmax (float ad_hpshift)
{
	QCPP_FN (ad_togglehpmax);
	// Are cameras active
	if (qc::ad_impulse_activecameras (game::self ()) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (game::self ()) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (game::self ()) != 0.0f)
	{
		return;
	}
	// skill 0-3 only
	if (qc::ad_impulse_skill03only (game::self ()) != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::impulse, 0.0f);
	if (E (G->self)->ad_tog_health <= 0.0f)
	{
		game::self ().set (&qfields::ad_tog_health, 1.0f);
	}
	qc::sprint (G->self, QS ("\333\311\355\360\365\354\363\345\335 Max HP/Mega ("));
	qc::sprint (G->self, Str (QI (bi::ftos (qk::ad_HEAL_PLAYMAX * E (G->self)->ad_tog_health).bits ())));
	game::self ().set (&qfields::ad_tog_health, E (G->self)->ad_tog_health - ad_hpshift);
	if (E (G->self)->ad_tog_health <= 0.0f)
	{
		game::self ().set (&qfields::ad_tog_health, 1.0f);
	}
	qc::sprint (G->self, QS (") - ("));
	qc::sprint (G->self, Str (QI (bi::ftos (qk::ad_HEAL_PLAYMAX * E (G->self)->ad_tog_health).bits ())));
	qc::sprint (G->self, QS (")\n"));
	int ad_playent = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	while (frame.turn () && ad_playent)
	{
		Ent (ad_playent).set (&qfields::ad_tog_health, E (G->self)->ad_tog_health);
		Ent (ad_playent).set (&qfields::max_health, qk::ad_HEAL_PLAYMAX * E (ad_playent)->ad_tog_health);
		Ent (ad_playent).set (&qfields::ad_mega_health, qk::ad_HEAL_MEGAMAX * E (ad_playent)->ad_tog_health);
		if (E (ad_playent)->max_health <= 0.0f)
		{
			Ent (ad_playent).set (&qfields::max_health, qk::ad_HEAL_PLAYMAX);
		}
		if (E (ad_playent)->ad_mega_health <= 0.0f)
		{
			Ent (ad_playent).set (&qfields::ad_mega_health, qk::ad_HEAL_MEGAMAX);
		}
		if (E (ad_playent)->health > E (ad_playent)->max_health)
		{
			qc::ad_T_Damage (Ent (ad_playent), G->world, G->world, 1.0f, qk::ad_NOARMOR);
			Ent (ad_playent).set (&qfields::health, E (ad_playent)->max_health);
		}
		ad_playent = bi::find (Ent (ad_playent), fld::classname, QS ("player")).ofs ();
	}
}

// ad/ad_settings.qc:1292
void ad_toggleupgradeaxe ()
{
	QCPP_FN (ad_toggleupgradeaxe);
	const Ent self = game::self ();
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (self) != 0.0f)
	{
		return;
	}
	// skill 0-3 only
	if (qc::ad_impulse_skill03only (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	if ((float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE) != 0.0f)
	{
		bi::dprint (QS ("\333\311\355\360\365\354\363\345\335 Shadow Axe Removed\n"));
		self.set (&qfields::ad_moditems, self->ad_moditems - qk::ad_IT_UPGRADE_AXE);
		qc::ad_update_configflag (qk::ad_SVR_UPDAXE, 0.0f);
	}
	else
	{
		if ((float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_GHOOK) != 0.0f)
		{
			bi::dprint (QS ("\333\311\355\360\365\354\363\345\335 Removing Grapple Hook!\n"));
			self.set (&qfields::ad_moditems,
			          self->ad_moditems - (float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_GHOOK));
			qc::ad_update_configflag (qk::ad_SVR_UPDGHOOK, 0.0f);
		}
		bi::dprint (QS ("\333\311\355\360\365\354\363\345\335 Shadow Axe Added\n"));
		self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)qk::ad_IT_UPGRADE_AXE));
		qc::ad_update_configflag (qk::ad_SVR_UPDAXE, 1.0f);
		self.set (&qfields::weapon, qk::IT_AXE);
	}
	if (self->weapon == qk::IT_AXE)
	{
		qc::ad_W_SetCurrentAmmo (G->self);
	}
}

// ad/ad_settings.qc:1326
void ad_toggleupgradehook ()
{
	QCPP_FN (ad_toggleupgradehook);
	const Ent self = game::self ();
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (self) != 0.0f)
	{
		return;
	}
	// skill 0-3 only
	if (qc::ad_impulse_skill03only (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	if (!self->ad_hookent)
	{
		qc::ad_GrappleHook_Setup (self);
	}
	if ((float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_GHOOK) != 0.0f)
	{
		if (self->ad_gh_hookstyle == qk::ad_GNC_HOOKLINE)
		{
			self.set (&qfields::ad_gh_hookstyle, qk::ad_GNC_HOOKBOOST);
			bi::dprint (QS ("\333\311\355\360\365\354\363\345\335 BOOST Grapple Hook Style\n"));
		}
		else
		{
			bi::dprint (QS ("\333\311\355\360\365\354\363\345\335 Grapple Hook Removed!\n"));
			self.set (&qfields::ad_moditems, self->ad_moditems - qk::ad_IT_UPGRADE_GHOOK);
			qc::ad_update_configflag (qk::ad_SVR_UPDGHOOK, 0.0f);
		}
	}
	else
	{
		if ((float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE) != 0.0f)
		{
			bi::dprint (QS ("\333\311\355\360\365\354\363\345\335 Removing Shadow Axe!\n"));
			self.set (&qfields::ad_moditems,
			          self->ad_moditems - (float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_AXE));
			qc::ad_update_configflag (qk::ad_SVR_UPDAXE, 0.0f);
		}
		bi::dprint (QS ("\333\311\355\360\365\354\363\345\335 LINE Grapple Hook Added\n"));
		self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)qk::ad_IT_UPGRADE_GHOOK));
		self.set (&qfields::ad_gh_hookstyle, qk::ad_GNC_HOOKLINE);
		qc::ad_update_configflag (qk::ad_SVR_UPDGHOOK, 1.0f);
		self.set (&qfields::weapon, qk::IT_AXE);
	}
	qc::ad_GrappleHook_Display (self);
	qc::ad_W_SetCurrentAmmo (G->self);
}

// ad/ad_settings.qc:1375
void ad_toggleupgradessg ()
{
	QCPP_FN (ad_toggleupgradessg);
	const Ent self = game::self ();
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (self) != 0.0f)
	{
		return;
	}
	// skill 0-3 only
	if (qc::ad_impulse_skill03only (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	if ((float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_SSG) != 0.0f)
	{
		bi::dprint (QS ("\333\311\355\360\365\354\363\345\335 Widowmaker Shotgun Removed\n"));
		self.set (&qfields::ad_moditems, self->ad_moditems - qk::ad_IT_UPGRADE_SSG);
	}
	else
	{
		bi::dprint (QS ("\333\311\355\360\365\354\363\345\335 Widowmaker Shotgun Added\n"));
		self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)qk::ad_IT_UPGRADE_SSG));
		self.set (&qfields::weapon, qk::IT_SUPER_SHOTGUN);
	}
	qc::ad_W_SetCurrentAmmo (G->self);
}

// ad/ad_settings.qc:1399
void ad_toggleupgradelg ()
{
	QCPP_FN (ad_toggleupgradelg);
	const Ent self = game::self ();
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (self) != 0.0f)
	{
		return;
	}
	// skill 0-3 only
	if (qc::ad_impulse_skill03only (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	if ((float)((int)self->ad_moditems & (int)qk::ad_IT_UPGRADE_LG) != 0.0f)
	{
		bi::dprint (QS ("\333\311\355\360\365\354\363\345\335 Plasma Gun Removed\n"));
		self.set (&qfields::ad_moditems, self->ad_moditems - qk::ad_IT_UPGRADE_LG);
	}
	else
	{
		bi::dprint (QS ("\333\311\355\360\365\354\363\345\335 Plasma Gun Added\n"));
		self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)qk::ad_IT_UPGRADE_LG));
		self.set (&qfields::weapon, qk::IT_LIGHTNING);
	}
	qc::ad_W_SetCurrentAmmo (G->self);
}

// ad/ad_settings.qc:1423
void ad_toggledevhelpers (Ent self)
{
	QCPP_FN (ad_toggledevhelpers);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	if (qc::ad_query_configflag (qk::ad_SVR_DEVHELPER) != 0.0f)
	{
		qc::ad_update_configflag (qk::ad_SVR_DEVHELPER, 0.0f);
	}
	else
	{
		qc::ad_update_configflag (qk::ad_SVR_DEVHELPER, 1.0f);
	}
	qc::sprint (self, QS ("\333\311\355\360\365\354\363\345\335 Dev Helpers are ("));
	if (qc::ad_query_configflag (qk::ad_SVR_DEVHELPER) != 0.0f)
	{
		qc::sprint (self, QS ("OFF)\n"));
		return;
	}
	qc::sprint (self, QS ("ON)\n"));
}

// ad/ad_settings.qc:1441
void ad_CycleParticleDebug (Ent self)
{
	QCPP_FN (ad_CycleParticleDebug);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	G->ad_part_debug = G->ad_part_debug + 1.0f;
	if (G->ad_part_debug > qk::ad_PARTICLE_DEBUGMAX)
	{
		G->ad_part_debug = 0.0f;
	}
	qc::sprint (self, QS ("\333\311\355\360\365\354\363\345\335 Particle debug level ("));
	qc::sprint (self, Str (QI (bi::ftos (G->ad_part_debug).bits ())));
	qc::sprint (self, QS (")\n"));
}

// ad/ad_settings.qc:1462
void ad_CheatCommand ()
{
	QCPP_FN (ad_CheatCommand);
	const Ent self = game::self ();
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// No Dm/Coop mode
	if (qc::ad_impulse_dmcoopmode (self) != 0.0f)
	{
		return;
	}
	// skill 0-3 only
	if (qc::ad_impulse_skill03only (self) != 0.0f)
	{
		return;
	}
	game::dprint (QS ("\333\311\355\360\365\354\363\345\240\271\335 Weapon Cheat Command\n"),
	              QS ("- Use Impulse 245 to get silver/gold keys!\n"));
	self.set (&qfields::impulse, 0.0f);
	self.set (&qfields::ammo_rockets, 75.0f);
	self.set (&qfields::ammo_nails, 150.0f);
	self.set (&qfields::ammo_shells, 150.0f);
	self.set (&qfields::ammo_cells, 150.0f);
	self.set (&qfields::items,
	          (float)((int)(float)((int)(float)((int)(float)((int)(float)((int)(float)((int)(float)((int)(float)((int)
	                                                                                                                 self->items |
	                                                                                                             (int)qk::IT_AXE) |
	                                                                                                (int)qk::IT_SHOTGUN) |
	                                                                                   (int)qk::IT_SUPER_SHOTGUN) |
	                                                                      (int)qk::IT_NAILGUN) |
	                                                         (int)qk::IT_SUPER_NAILGUN) |
	                                            (int)qk::IT_GRENADE_LAUNCHER) |
	                               (int)qk::IT_ROCKET_LAUNCHER) |
	                  (int)qk::IT_LIGHTNING));
	self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_ARMOR1));
	self.set (&qfields::weapon, qk::IT_LIGHTNING);
	qc::ad_W_SetCurrentAmmo (G->self);
}

// ad/ad_settings.qc:1487
void ad_AirTankCheat (Ent self)
{
	QCPP_FN (ad_AirTankCheat);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (self) != 0.0f)
	{
		return;
	}
	// No Dm/Coop mode
	if (qc::ad_impulse_dmcoopmode (self) != 0.0f)
	{
		return;
	}
	// skill 0-3 only
	if (qc::ad_impulse_skill03only (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	bi::dprint (QS ("\333\311\355\360\365\354\363\345\240\262\264\267\335 Air Tank Cheat\n"));
	self.set (&qfields::ad_airtank_time, 1.0f);
	// Infinite
	self.set (&qfields::ad_airtank_finished, qk::ad_POWERUP_VANIA);
	self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)qk::ad_IT_ARTAIRTANK));
}

// ad/ad_settings.qc:1503
void ad_LavaShieldCheat (Ent self)
{
	QCPP_FN (ad_LavaShieldCheat);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (self) != 0.0f)
	{
		return;
	}
	// No Dm/Coop mode
	if (qc::ad_impulse_dmcoopmode (self) != 0.0f)
	{
		return;
	}
	// skill 0-3 only
	if (qc::ad_impulse_skill03only (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	bi::dprint (QS ("\333\311\355\360\365\354\363\345\240\262\264\266\335 Lava Shield Cheat\n"));
	self.set (&qfields::ad_lavashield_time, 1.0f);
	// Infinite
	self.set (&qfields::ad_lavashield_finished, qk::ad_POWERUP_VANIA);
	self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)qk::ad_IT_ARTLAVASHIELD));
}

// ad/ad_settings.qc:1519
void ad_BlastBeltCheat (Ent self)
{
	QCPP_FN (ad_BlastBeltCheat);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (self) != 0.0f)
	{
		return;
	}
	// No Dm/Coop mode
	if (qc::ad_impulse_dmcoopmode (self) != 0.0f)
	{
		return;
	}
	// skill 0-3 only
	if (qc::ad_impulse_skill03only (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	bi::dprint (QS ("\333\311\355\360\365\354\363\345\240\262\264\270\335 Blast Belt Cheat\n"));
	self.set (&qfields::ad_blastbelt_time, 1.0f);
	// Infinite
	self.set (&qfields::ad_blastbelt_finished, qk::ad_POWERUP_VANIA);
	self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)qk::ad_IT_ARTBLASTBELT));
}

// ad/ad_settings.qc:1535
void ad_JumpBootsCheat (Ent self)
{
	QCPP_FN (ad_JumpBootsCheat);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (self) != 0.0f)
	{
		return;
	}
	// No Dm/Coop mode
	if (qc::ad_impulse_dmcoopmode (self) != 0.0f)
	{
		return;
	}
	// skill 0-3 only
	if (qc::ad_impulse_skill03only (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	bi::dprint (QS ("\333\311\355\360\365\354\363\345\240\262\264\271\335 Endless Jump Boots Cheat\n"));
	self.set (&qfields::ad_jumpboots_time, 1.0f);
	// Endless jumping
	self.set (&qfields::ad_jumpboots_airmax, -1.0f);
	self.set (&qfields::ad_jumpboots_height, qk::ad_ART_JUMPHEIGHT);
	self.set (&qfields::ad_jumpboots_forward, 0.0f);
	// Infinite
	self.set (&qfields::ad_jumpboots_finished, qk::ad_POWERUP_VANIA);
	self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)qk::ad_IT_ARTJUMPBOOTS));
}

// ad/ad_settings.qc:1554
void ad_SharpshooterCheat (Ent self)
{
	QCPP_FN (ad_SharpshooterCheat);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (self) != 0.0f)
	{
		return;
	}
	// No Dm/Coop mode
	if (qc::ad_impulse_dmcoopmode (self) != 0.0f)
	{
		return;
	}
	// skill 0-3 only
	if (qc::ad_impulse_skill03only (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	bi::dprint (QS ("\333\311\355\360\365\354\363\345\240\262\265\260\335 Sharp Shooter Cheat\n"));
	self.set (&qfields::ad_sharpshoot_time, 1.0f);
	self.set (&qfields::ad_sharpshoot_finished, G->time + qk::ad_POWERUP_TIMER);
	self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_QUAD));
	self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)qk::ad_IT_ARTSHARP));
}

// ad/ad_settings.qc:1571
void ad_NailPiercerCheat (Ent self)
{
	QCPP_FN (ad_NailPiercerCheat);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (self) != 0.0f)
	{
		return;
	}
	// No Dm/Coop mode
	if (qc::ad_impulse_dmcoopmode (self) != 0.0f)
	{
		return;
	}
	// skill 0-3 only
	if (qc::ad_impulse_skill03only (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	bi::dprint (QS ("\333\311\355\360\365\354\363\345\240\262\265\261\335 Nail Piercer Cheat\n"));
	self.set (&qfields::ad_nailpiercer_time, 1.0f);
	self.set (&qfields::ad_nailpiercer_finished, G->time + qk::ad_POWERUP_TIMER);
	self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_QUAD));
	self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)qk::ad_IT_ARTPIERCE));
}

// ad/ad_settings.qc:1588
void ad_EnvSuitCheat (Ent self)
{
	QCPP_FN (ad_EnvSuitCheat);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (self) != 0.0f)
	{
		return;
	}
	// No Dm/Coop mode
	if (qc::ad_impulse_dmcoopmode (self) != 0.0f)
	{
		return;
	}
	// skill 0-3 only
	if (qc::ad_impulse_skill03only (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	bi::dprint (QS ("\333\311\355\360\365\354\363\345\240\262\265\262\335 Environmental Suit Cheat\n"));
	self.set (&qfields::ad_rad_time, 1.0f);
	self.set (&qfields::ad_radsuit_finished, G->time + qk::ad_POWERUP_TIMER);
	self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_SUIT));
}

// ad/ad_settings.qc:1604
void ad_PentagramCheat (Ent self)
{
	QCPP_FN (ad_PentagramCheat);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (self) != 0.0f)
	{
		return;
	}
	// No Dm/Coop mode
	if (qc::ad_impulse_dmcoopmode (self) != 0.0f)
	{
		return;
	}
	// skill 0-3 only
	if (qc::ad_impulse_skill03only (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	bi::dprint (QS ("\333\311\355\360\365\354\363\345\240\262\265\263\335 Pentagram of Protection Cheat\n"));
	self.set (&qfields::ad_invincible_time, 1.0f);
	self.set (&qfields::ad_invincible_finished, G->time + qk::ad_POWERUP_TIMER);
	self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_INVULNERABILITY));
}

// ad/ad_settings.qc:1620
void ad_InvisibleCheat (Ent self)
{
	QCPP_FN (ad_InvisibleCheat);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (self) != 0.0f)
	{
		return;
	}
	// No Dm/Coop mode
	if (qc::ad_impulse_dmcoopmode (self) != 0.0f)
	{
		return;
	}
	// skill 0-3 only
	if (qc::ad_impulse_skill03only (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	bi::dprint (QS ("\333\311\355\360\365\354\363\345\240\262\265\264\335 Ring of Shadows Cheat\n"));
	self.set (&qfields::ad_invisible_time, 1.0f);
	self.set (&qfields::ad_invisible_finished, G->time + qk::ad_POWERUP_TIMER);
	self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_INVISIBILITY));
}

// ad/ad_settings.qc:1636
void ad_QuadDamageCheat (Ent self)
{
	QCPP_FN (ad_QuadDamageCheat);
	// Are cameras active
	if (qc::ad_impulse_activecameras (self) != 0.0f)
	{
		return;
	}
	// Player only
	if (qc::ad_impulse_playeronly (self) != 0.0f)
	{
		return;
	}
	// Dev mode only
	if (qc::ad_impulse_devonlymode (self) != 0.0f)
	{
		return;
	}
	// No Dm/Coop mode
	if (qc::ad_impulse_dmcoopmode (self) != 0.0f)
	{
		return;
	}
	// skill 0-3 only
	if (qc::ad_impulse_skill03only (self) != 0.0f)
	{
		return;
	}
	self.set (&qfields::impulse, 0.0f);
	bi::dprint (QS ("\333\311\355\360\365\354\363\345\240\262\265\265\335 Quad Damage Cheat\n"));
	self.set (&qfields::super_time, 1.0f);
	self.set (&qfields::super_damage_finished, G->time + qk::ad_POWERUP_TIMER);
	self.set (&qfields::items, (float)((int)self->items | (int)qk::IT_QUAD));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
