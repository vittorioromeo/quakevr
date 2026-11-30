// ad_settings.cpp -- the game code of QuakeC's ad/ad_settings.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int ftos = 23;
constexpr int vtos = 24;
constexpr int cvar = 38;
constexpr int cvar_set = 49;
constexpr int dprint = 22;
constexpr int ad_checkextension = 9669;
constexpr int find = 17;
} // namespace qb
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_settings.qc:83
void ad_display_version ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_version, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// sprint(self,"\b[INFO]\b Arcane Dimensions V");
	qc::sprint(G->self.ofs (), QSTR(67089, "...... Arcane Dimensions V"));
	// ad_lftos(self, ad_mod_version, 1, 2, ad_BUFFER_SPRINT);
	qc::ad_lftos(G->self.ofs (), G->ad_mod_version, 1.0f, 2.0f, G->VR_ATT_DAGGER_);
	// if (ad_mod_patch > 0) {
	if (G->ad_mod_patch > 0.0f)
	{
		// sprint(self, " Patch ");
		qc::sprint(G->self.ofs (), QSTR(67090, " Patch "));
		// sprint(self, ftos(rint(ad_mod_patch)));
		QBUILTIN(qb::ftos, qbi::rint(G->ad_mod_patch));
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
	}
	// if (ad_mod_beta > 0) {
	if (G->ad_mod_beta > 0.0f)
	{
		// sprint(self, " (Beta");
		qc::sprint(G->self.ofs (), QSTR(67091, " (Beta"));
		// sprint(self, ftos(rint(ad_mod_beta)));
		QBUILTIN(qb::ftos, qbi::rint(G->ad_mod_beta));
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self, ")");
		qc::sprint(G->self.ofs (), QSTR(66956, ")"));
	}
	// sprint(self, " \n");
	qc::sprint(G->self.ofs (), QSTR(67092, " \n"));
	// };
}

// ad/ad_settings.qc:107
void ad_display_playinfo ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_playinfo, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// sprint(self,"\b[INFO]\b Org ("); sprint(self,vtos(self.origin));
	qc::sprint(G->self.ofs (), QSTR(67093, "...... Org ("));
	QBUILTIN(qb::vtos, self->origin);
	qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
	// sprint(self,") Ang ("); sprint(self,vtos(self.v_angle));
	qc::sprint(G->self.ofs (), QSTR(67094, ") Ang ("));
	QBUILTIN(qb::vtos, self->v_angle);
	qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
	// sprint(self,")\n");
	qc::sprint(G->self.ofs (), QSTR(62831, ")\n"));
	// };
}

// ad/ad_settings.qc:121
void ad_display_customkeys ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_customkeys, 1);
	const Ent self = game::self ();
	float ad_ckey_count, t0;
	int ad_ckey_str1 = I(77112); // (read before written on a path: the VM's slot)
	int ad_ckey_str2 = I(77113); // (read before written on a path: the VM's slot)
	int ad_ckey_str3 = I(77114); // (read before written on a path: the VM's slot)
	int ad_ckey_str4 = I(77115); // (read before written on a path: the VM's slot)
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (self.ad_moditems & ad_IT_CKEYALL) {
	if ((float)((int)self->ad_moditems & (int)G->ad_IT_CKEYALL) != 0.0f)
	{
		// ad_ckey_count = 0;
		ad_ckey_count = 0.0f;
		// if (self.ad_moditems & ad_IT_CKEY1) {
		if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			// ad_ckey_str1 = self.ad_ckeyname1;
			ad_ckey_str1 = self->ad_ckeyname1.id ();
			// ad_ckey_count = ad_ckey_count + 1;
			ad_ckey_count = ad_ckey_count + 1.0f;
		}
		// if (self.ad_moditems & ad_IT_CKEY2) {
		if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
		{
			// if (ad_ckey_count == 1) ad_ckey_str2 = self.ad_ckeyname2;
			if (ad_ckey_count == 1.0f)
			{
				ad_ckey_str2 = self->ad_ckeyname2.id ();
				// else ad_ckey_str1 = self.ad_ckeyname2;
			}
			else
			{
				ad_ckey_str1 = self->ad_ckeyname2.id ();
				// ad_ckey_count = ad_ckey_count + 1;
			}
			ad_ckey_count = ad_ckey_count + 1.0f;
		}
		// if (self.ad_moditems & ad_IT_CKEY3) {
		if ((float)((int)self->ad_moditems & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
		{
			// if (ad_ckey_count == 2) ad_ckey_str3 = self.ad_ckeyname3;
			if (ad_ckey_count == 2.0f)
			{
				ad_ckey_str3 = self->ad_ckeyname3.id ();
				// else if (ad_ckey_count == 1) ad_ckey_str2 = self.ad_ckeyname3;
			}
			else if (ad_ckey_count == 1.0f)
			{
				ad_ckey_str2 = self->ad_ckeyname3.id ();
				// else ad_ckey_str1 = self.ad_ckeyname3;
			}
			else
			{
				ad_ckey_str1 = self->ad_ckeyname3.id ();
				// ad_ckey_count = ad_ckey_count + 1;
			}
			ad_ckey_count = ad_ckey_count + 1.0f;
		}
		// if (self.ad_moditems & ad_IT_CKEY4) {
		if ((float)((int)self->ad_moditems & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_) != 0.0f)
		{
			// if (ad_ckey_count == 3) ad_ckey_str4 = self.ad_ckeyname4;
			switch (qcpp_case(ad_ckey_count))
			{
			case 3:
				ad_ckey_str4 = self->ad_ckeyname4.id ();
				// else if (ad_ckey_count == 2) ad_ckey_str3 = self.ad_ckeyname4;
				break;
			case 2:
				ad_ckey_str3 = self->ad_ckeyname4.id ();
				// else if (ad_ckey_count == 1) ad_ckey_str2 = self.ad_ckeyname4;
				break;
			case 1:
				ad_ckey_str2 = self->ad_ckeyname4.id ();
				// else ad_ckey_str1 = self.ad_ckeyname4;
				break;
			default:
				ad_ckey_str1 = self->ad_ckeyname4.id ();
				// ad_ckey_count = ad_ckey_count + 1;
				break;
			}
			ad_ckey_count = ad_ckey_count + 1.0f;
		}
		// if (ad_ckey_count == 4)
		if (ad_ckey_count == 4.0f)
		{
			// ad_centerprint7 (self, "-[ \bArcane Key Inventory\b ]-\nYou have the following\n\n", ad_ckey_str1, "\n", ad_ckey_str2, "\n", ad_ckey_str3, ad_ckey_str4);
			qc::ad_centerprint7(G->self.ofs (), QSTR(67095, "-[ .................... ]-\nYou have the following\n\n"), ad_ckey_str1, QSTR(53510, "\n"), ad_ckey_str2, QSTR(53510, "\n"), ad_ckey_str3, ad_ckey_str4);
			// else
			goto s452009;
		}
		// ad_centerprint7 (self, "-[ \bArcane Key Inventory\b ]-\nYou have the following\n\n", ad_ckey_str1, "\n", ad_ckey_str2, "\n", ad_ckey_str3, "\n");
		qc::ad_centerprint7(G->self.ofs (), QSTR(67095, "-[ .................... ]-\nYou have the following\n\n"), ad_ckey_str1, QSTR(53510, "\n"), ad_ckey_str2, QSTR(53510, "\n"), ad_ckey_str3, QSTR(53510, "\n"));
		// };
		return;
	}
	// ad_centerprint(self, "-[ \bArcane Key Inventory\b ]-\n\nIs Empty!\n");
	qc::ad_centerprint(G->self.ofs (), QSTR(67096, "-[ .................... ]-\n\nIs Empty!\n"));
	// };
s452009:
}

// ad/ad_settings.qc:174
void ad_CycleThroughHuds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CycleThroughHuds, 1);
	const Ent self = game::self ();
	float ad_hudact, t0;
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (self.ad_ext_csqc == ad_FALSE) {
	if (self->ad_ext_csqc == G->cVR_OffHand)
	{
		// sprint(self, "[IMPULSE] Custom HUDS not supported!\n");
		qc::sprint(G->self.ofs (), QSTR(67097, "[IMPULSE] Custom HUDS not supported!\n"));
		// return;
		return;
	}
	// if (cvar("cl_nocsqc") == 1 || cvar("scratch1") < 0) {
	if (QBUILTINF(qb::cvar, QSTR(67098, "cl_nocsqc")) == 1.0f || QBUILTINF(qb::cvar, QSTR(51103, "scratch1")) < 0.0f)
	{
		// sprint(self, "[IMPULSE] Custom HUDS are disabled!\n");
		qc::sprint(G->self.ofs (), QSTR(67099, "[IMPULSE] Custom HUDS are disabled!\n"));
		// return;
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// ad_hudact = cvar("scratch1");
	ad_hudact = QBUILTINF(qb::cvar, QSTR(51103, "scratch1"));
	// ad_hudact = ad_hudact + 1;
	ad_hudact = ad_hudact + 1.0f;
	// if (ad_hudact > 9) ad_hudact = 0;
	if (ad_hudact > 9.0f)
	{
		ad_hudact = 0.0f;
	}
	// cvar_set("scratch1", ftos(ad_hudact));
	QBUILTIN(qb::ftos, ad_hudact);
	QBUILTIN(qb::cvar_set, QSTR(51103, "scratch1"), F(OFS_RETURN));
	// if (ad_hudact == 1) ad_centerprint(self, "1 = Inventory Around middle\n");
	if (ad_hudact == 1.0f)
	{
		qc::ad_centerprint(G->self.ofs (), QSTR(67100, "1 = Inventory Around middle\n"));
		// };
		return;
	}
	// else if (ad_hudact == 2) ad_centerprint(self, "2 = Inventory on Screen Sides\n");
	if (ad_hudact == 2.0f)
	{
		qc::ad_centerprint(G->self.ofs (), QSTR(67101, "2 = Inventory on Screen Sides\n"));
		// };
		return;
	}
	// else if (ad_hudact == 3) ad_centerprint(self, "3 = Blank\n");
	if (ad_hudact == 3.0f)
	{
		qc::ad_centerprint(G->self.ofs (), QSTR(67102, "3 = Blank\n"));
		// };
		return;
	}
	// else if (ad_hudact == 4) ad_centerprint(self, "4 = Classic Doom Inspired!\n");
	if (ad_hudact == 4.0f)
	{
		qc::ad_centerprint(G->self.ofs (), QSTR(67103, "4 = Classic Doom Inspired!\n"));
		// };
		return;
	}
	// else if (ad_hudact == 5) ad_centerprint(self, "5 = Quake Champions Inspired!\n");
	if (ad_hudact == 5.0f)
	{
		qc::ad_centerprint(G->self.ofs (), QSTR(67104, "5 = Quake Champions Inspired!\n"));
		// };
		return;
	}
	// else if (ad_hudact == 6) ad_centerprint(self, "6 = Extra Wide Single Bar\n");
	if (ad_hudact == 6.0f)
	{
		qc::ad_centerprint(G->self.ofs (), QSTR(67105, "6 = Extra Wide Single Bar\n"));
		// };
		return;
	}
	// else if (ad_hudact == 7) ad_centerprint(self, "7 = Clustered Around Crosshair\n");
	if (ad_hudact == 7.0f)
	{
		qc::ad_centerprint(G->self.ofs (), QSTR(67106, "7 = Clustered Around Crosshair\n"));
		// };
		return;
	}
	// else if (ad_hudact == 8) ad_centerprint(self, "8 = Blank\n");
	if (ad_hudact == 8.0f)
	{
		qc::ad_centerprint(G->self.ofs (), QSTR(67107, "8 = Blank\n"));
		// };
		return;
	}
	// else if (ad_hudact == 9) ad_centerprint(self, "9 = Blank\n");
	if (ad_hudact == 9.0f)
	{
		qc::ad_centerprint(G->self.ofs (), QSTR(67108, "9 = Blank\n"));
		// };
		return;
	}
	// else ad_centerprint(self, "0 = Classic Quake HUD!\n");
	qc::ad_centerprint(G->self.ofs (), QSTR(67109, "0 = Classic Quake HUD!\n"));
	// };
}

// ad/ad_settings.qc:214
float ad_impulse_playeronly ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_impulse_playeronly, 3);
	const Ent self = game::self ();
	// if (!(self.flags & ad_FL_CLIENT)) {
	if (!QI((float)((int)self->flags & (int)G->FL_CLIENT_)))
	{
		// dprint("[Impulse ");
		QBUILTIN(qb::dprint, QSTR(67110, "[Impulse "));
		// dprint(ftos(self.impulse));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, self->impulse));
		// dprint("] only works for \bThe Player!\b\n");
		QBUILTIN(qb::dprint, QSTR(67111, "] only works for ...........\n"));
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_settings.qc:227
float ad_impulse_devonlymode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_impulse_devonlymode, 2);
	const Ent self = game::self ();
	// if (ad_developer == ad_FALSE) {
	if (G->ad_developer == G->cVR_OffHand)
	{
		// sprint(self, "[Impulse ");
		qc::sprint(G->self.ofs (), QSTR(67110, "[Impulse "));
		// sprint(self, ftos(self.impulse));
		QBUILTIN(qb::ftos, self->impulse);
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self, "] only works in \bDeveloper\b mode!\n");
		qc::sprint(G->self.ofs (), QSTR(67112, "] only works in ......... mode!\n"));
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_settings.qc:239
void ad_impulse_notvalid ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_impulse_notvalid, 3);
	const Ent self = game::self ();
	// if (!(self.flags & ad_FL_CLIENT)) return;
	if (!QI((float)((int)self->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (self.impulse > 0) {
	if (self->impulse > 0.0f)
	{
		// sprint(self, "[Impulse ");
		qc::sprint(G->self.ofs (), QSTR(67110, "[Impulse "));
		// sprint(self, ftos(self.impulse));
		QBUILTIN(qb::ftos, self->impulse);
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self, "] does not work at the moment!\n");
		qc::sprint(G->self.ofs (), QSTR(67113, "] does not work at the moment!\n"));
		// self.impulse = 0;
		self.set (&qfields::impulse, 0.0f);
	}
	// };
}

// ad/ad_settings.qc:251
float ad_impulse_activecameras ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_impulse_activecameras, 2);
	const Ent self = game::self ();
	// if (ad_intermission_running > 0) {
	if (G->ad_intermission_running > 0.0f)
	{
		// sprint(self, "[Impulse ");
		qc::sprint(G->self.ofs (), QSTR(67110, "[Impulse "));
		// sprint(self, ftos(self.impulse));
		QBUILTIN(qb::ftos, self->impulse);
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self, "] cannot work, \bIntermission\b active!\n");
		qc::sprint(G->self.ofs (), QSTR(67114, "] cannot work, ............ active!\n"));
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else if (ad_cinematic_running > 0) {
	if (G->ad_cinematic_running > 0.0f)
	{
		// sprint(self, "[Impulse ");
		qc::sprint(G->self.ofs (), QSTR(67110, "[Impulse "));
		// sprint(self, ftos(self.impulse));
		QBUILTIN(qb::ftos, self->impulse);
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self, "] cannot work, \bCinematic\b active!\n");
		qc::sprint(G->self.ofs (), QSTR(67115, "] cannot work, ......... active!\n"));
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_settings.qc:270
float ad_impulse_dmcoopmode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_impulse_dmcoopmode, 4);
	const Ent self = game::self ();
	// if (deathmatch > 0 || coop > 0) {
	if ((G->deathmatch > 0.0f) || (G->coop > 0.0f))
	{
		// sprint(self, "[Impulse ");
		qc::sprint(G->self.ofs (), QSTR(67110, "[Impulse "));
		// sprint(self, ftos(self.impulse));
		QBUILTIN(qb::ftos, self->impulse);
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self, "] does not work in \bDM\b or \bCoop\b mode!\n");
		qc::sprint(G->self.ofs (), QSTR(67116, "] does not work in .. or .... mode!\n"));
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_settings.qc:282
float ad_impulse_cooponlymode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_impulse_cooponlymode, 2);
	const Ent self = game::self ();
	// if (coop == ad_FALSE) {
	if (G->coop == G->cVR_OffHand)
	{
		// sprint(self, "[Impulse ");
		qc::sprint(G->self.ofs (), QSTR(67110, "[Impulse "));
		// sprint(self, ftos(self.impulse));
		QBUILTIN(qb::ftos, self->impulse);
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self, "] only works in \bCoop\b mode!\n");
		qc::sprint(G->self.ofs (), QSTR(67117, "] only works in .... mode!\n"));
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_settings.qc:294
float ad_impulse_skill03only ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_impulse_skill03only, 4);
	const Ent self = game::self ();
	// if (ad_skill < 0 || ad_skill > ad_SKILL_NIGHTMARE) {
	if ((G->ad_skill < 0.0f) || (G->ad_skill > G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
	{
		// sprint(self, "[Impulse ");
		qc::sprint(G->self.ofs (), QSTR(67110, "[Impulse "));
		// sprint(self, ftos(self.impulse));
		QBUILTIN(qb::ftos, self->impulse);
		qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
		// sprint(self, "] skill lvl out of range!\n");
		qc::sprint(G->self.ofs (), QSTR(67118, "] skill lvl out of range!\n"));
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_settings.qc:308
void ad_ImpulseCommands ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ImpulseCommands, 3);
	// if (self.impulse >= 1 && self.impulse <= 8) ad_W_ChangeWeapon (self);
	if (E(G->self)->impulse >= 1.0f && E(G->self)->impulse <= 8.0f)
	{
		qc::ad_W_ChangeWeapon(G->self.ofs ());
		// else if (self.impulse == 10) ad_CycleWeaponCommand();
	}
	else if (E(G->self)->impulse == 10.0f)
	{
		qc::ad_CycleWeaponCommand();
		// else if (self.impulse == 12) ad_CycleWeaponReverseCommand();
	}
	else if (E(G->self)->impulse == 12.0f)
	{
		qc::ad_CycleWeaponReverseCommand();
		// else if (self.impulse == 100) ad_toggleautoaim();  // Toggle auto aim
	}
	else if (E(G->self)->impulse == 100.0f)
	{
		qc::ad_toggleautoaim();
		// else if (self.impulse == 105) ad_toggleprojsize();  // Toggle player proj size
	}
	else if (E(G->self)->impulse == 105.0f)
	{
		qc::ad_toggleprojsize();
		// else if (self.impulse == 110) ad_togglezaware();  // Toggle Z aware monsters
	}
	else if (E(G->self)->impulse == 110.0f)
	{
		qc::ad_togglezaware();
		// else if (self.impulse == 115) ad_togglepixels();  // Toggle texture modes
	}
	else if (E(G->self)->impulse == 115.0f)
	{
		qc::ad_togglepixels();
		// else if (self.impulse == 120) ad_togglefootstep();  // Toggle footstep sound
	}
	else if (E(G->self)->impulse == 120.0f)
	{
		qc::ad_togglefootstep();
		// else if (self.impulse == 125) ad_toggleliquiddmg(); // Toggle liquid damage
	}
	else if (E(G->self)->impulse == 125.0f)
	{
		qc::ad_toggleliquiddmg();
		// else if (self.impulse == 130) ad_toggleshotgunproj(); // Toggle SG Projectile
	}
	else if (E(G->self)->impulse == 130.0f)
	{
		qc::ad_toggleshotgunproj();
		// else if (self.impulse == 135) ad_toggleshotguncase(); // Toggle SG Casing
	}
	else if (E(G->self)->impulse == 135.0f)
	{
		qc::ad_toggleshotguncase();
		// else if (self.impulse == 137) ad_toggletrackmissile(); // Toggle tracking missiles on death
	}
	else if (E(G->self)->impulse == 137.0f)
	{
		qc::ad_toggletrackmissile();
		// else if (self.impulse == 140) ad_display_version(); // Display MOD config flag
	}
	else if (E(G->self)->impulse == 140.0f)
	{
		qc::ad_display_version();
		// else if (self.impulse == 142) ad_display_playinfo(); // Display Player information
	}
	else if (E(G->self)->impulse == 142.0f)
	{
		qc::ad_display_playinfo();
		// else if (self.impulse == 145) ad_StartIntermissionCamera();
	}
	else if (E(G->self)->impulse == 145.0f)
	{
		qc::ad_StartIntermissionCamera();
		// else if (self.impulse == 150) ad_togglecoopartifacts();// Toggle COOP can drop artifacts
	}
	else if (E(G->self)->impulse == 150.0f)
	{
		qc::ad_togglecoopartifacts();
		// else if (self.impulse == 152) ad_togglecoopweapons(); // Toggle COOP weapons to respawn
	}
	else if (E(G->self)->impulse == 152.0f)
	{
		qc::ad_togglecoopweapons();
		// else if (self.impulse == 154) ad_togglecoophealth(); // Toggle COOP health to respawn
	}
	else if (E(G->self)->impulse == 154.0f)
	{
		qc::ad_togglecoophealth();
		// else if (self.impulse == 156) ad_togglecoopammoboxes();// Toggle COOP ammo boxes to respawn
	}
	else if (E(G->self)->impulse == 156.0f)
	{
		qc::ad_togglecoopammoboxes();
		// else if (self.impulse == 158) ad_togglecooppowerups(); // Toggle COOP powerups to respawn
	}
	else if (E(G->self)->impulse == 158.0f)
	{
		qc::ad_togglecooppowerups();
		// else if (self.impulse == 160) ad_toggleweather();  // Toggle Weather Systems
	}
	else if (E(G->self)->impulse == 160.0f)
	{
		qc::ad_toggleweather();
		// else if (self.impulse == 162) ad_togglehpmax(0.25); // Toggle HP Max 0.25/0.5/0.75/1.0
	}
	else if (E(G->self)->impulse == 162.0f)
	{
		qc::ad_togglehpmax(0.25f);
		// else if (self.impulse == 164) ad_togglehpmax(0.50); // Toggle HP Max between 0.5/1.0
	}
	else if (E(G->self)->impulse == 164.0f)
	{
		qc::ad_togglehpmax(0.5f);
		// else if (self.impulse == 166) ad_togglenotargetblock();// Toggle notarget block on items
	}
	else if (E(G->self)->impulse == 166.0f)
	{
		qc::ad_togglenotargetblock();
		// else if (self.impulse == 168) ad_togglenomwheelskip(); // Toggle no mouse wheel skip
	}
	else if (E(G->self)->impulse == 168.0f)
	{
		qc::ad_togglenomwheelskip();
		// else if (self.impulse == 170) ad_togglebodyremoval(); // Toggle monster body fade/removal
	}
	else if (E(G->self)->impulse == 170.0f)
	{
		qc::ad_togglebodyremoval();
		// else if (self.impulse == 175) ad_display_customkeys(); // Display Custom Key inventory
	}
	else if (E(G->self)->impulse == 175.0f)
	{
		qc::ad_display_customkeys();
		// else if (self.impulse == 178) ad_CycleThroughHuds(); // Cycle through different custom HUDS
	}
	else if (E(G->self)->impulse == 178.0f)
	{
		qc::ad_CycleThroughHuds();
		// else if (self.impulse == 180) ad_display_secrets(); // Display a list of secret locations
	}
	else if (E(G->self)->impulse == 180.0f)
	{
		qc::ad_display_secrets();
		// else if (self.impulse == 182) ad_display_secretlocs(); // Display secret locations
	}
	else if (E(G->self)->impulse == 182.0f)
	{
		qc::ad_display_secretlocs();
		// else if (self.impulse == 184) ad_display_monsleft(); // Display a list of monsters left
	}
	else if (E(G->self)->impulse == 184.0f)
	{
		qc::ad_display_monsleft();
		// else if (self.impulse == 185) ad_display_monsqty(); // Display a table of monster type/qty
	}
	else if (E(G->self)->impulse == 185.0f)
	{
		qc::ad_display_monsqty();
		// else if (self.impulse == 186) ad_display_ammostats(); // Display a list of Ammo Stats
	}
	else if (E(G->self)->impulse == 186.0f)
	{
		qc::ad_display_ammostats();
		// else if (self.impulse == 190) ad_display_randomizer(); // Display current random seed
	}
	else if (E(G->self)->impulse == 190.0f)
	{
		qc::ad_display_randomizer();
		// else if (self.impulse == 192) ad_display_randflags(); // Display current settings
	}
	else if (E(G->self)->impulse == 192.0f)
	{
		qc::ad_display_randflags();
		// else if (self.impulse == 194) ad_display_randupgrade();// Display weapon upgrades
	}
	else if (E(G->self)->impulse == 194.0f)
	{
		qc::ad_display_randupgrade();
		// else if (self.impulse == 196) ad_reset_randomizer(); // Reset seed for Chaos system
	}
	else if (E(G->self)->impulse == 196.0f)
	{
		qc::ad_reset_randomizer();
		// else if (self.impulse == 200) ad_toggleupgradeaxe(); // Toggle Axe Upgrade
	}
	else if (E(G->self)->impulse == 200.0f)
	{
		qc::ad_toggleupgradeaxe();
		// else if (self.impulse == 202) ad_toggleupgradehook(); // Toggle GrappleHook Upgrade
	}
	else if (E(G->self)->impulse == 202.0f)
	{
		qc::ad_toggleupgradehook();
		// else if (self.impulse == 205) ad_toggleupgradessg(); // Toggle Shotgun Upgrade
	}
	else if (E(G->self)->impulse == 205.0f)
	{
		qc::ad_toggleupgradessg();
		// else if (self.impulse == 210) ad_toggleupgradelg(); // Toggle Lightning Upgrade
	}
	else if (E(G->self)->impulse == 210.0f)
	{
		qc::ad_toggleupgradelg();
		// else if (self.impulse == 220) ad_display_configflag(); // Display MOD config flag
	}
	else if (E(G->self)->impulse == 220.0f)
	{
		qc::ad_display_configflag();
		// else if (self.impulse == 222) ad_showbits_configflag();// Show exact values of flag
	}
	else if (E(G->self)->impulse == 222.0f)
	{
		qc::ad_showbits_configflag();
		// else if (self.impulse == 225) ad_display_mapvar();  // Display all map variables
	}
	else if (E(G->self)->impulse == 225.0f)
	{
		qc::ad_display_mapvar();
		// else if (self.impulse == 230) ad_toggledevhelpers(); // Toggle Dev Helpers (mark/arrow)
	}
	else if (E(G->self)->impulse == 230.0f)
	{
		qc::ad_toggledevhelpers();
		// else if (self.impulse == 235) ad_CycleParticleDebug(); // Cycle particle debug
	}
	else if (E(G->self)->impulse == 235.0f)
	{
		qc::ad_CycleParticleDebug();
		// else if (self.impulse == 240) ad_givesigil(ad_SVR_RUNE_ALL); // Give all sigils to player
	}
	else if (E(G->self)->impulse == 240.0f)
	{
		qc::ad_givesigil(G->VR_GRAB_AMMO_POUCH_);
		// else if (self.impulse == 241) ad_givesigil(ad_SVR_RUNE_KEY1); // Give various sigil to player
	}
	else if (E(G->self)->impulse == 241.0f)
	{
		qc::ad_givesigil(G->TRUE_);
		// else if (self.impulse == 242) ad_givesigil(ad_SVR_RUNE_KEY2); // Will be reset on map load
	}
	else if (E(G->self)->impulse == 242.0f)
	{
		qc::ad_givesigil(G->VR_ATT_DAGGER_);
		// else if (self.impulse == 243) ad_givesigil(ad_SVR_RUNE_KEY3); // Mainly used for testing
	}
	else if (E(G->self)->impulse == 243.0f)
	{
		qc::ad_givesigil(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// else if (self.impulse == 244) ad_givesigil(ad_SVR_RUNE_KEY4);
	}
	else if (E(G->self)->impulse == 244.0f)
	{
		qc::ad_givesigil(G->FL_CLIENT_);
		// else if (self.impulse == 245) ad_givekey(ad_IT_KEY1 + ad_IT_KEY2); // Both
	}
	else if (E(G->self)->impulse == 245.0f)
	{
		qc::ad_givekey(393216.0f);
		// else if (self.impulse == 9) ad_CheatCommand();
	}
	else if (E(G->self)->impulse == 9.0f)
	{
		qc::ad_CheatCommand();
		// else if (self.impulse == 246) ad_LavaShieldCheat();
	}
	else if (E(G->self)->impulse == 246.0f)
	{
		qc::ad_LavaShieldCheat();
		// else if (self.impulse == 247) ad_AirTankCheat();
	}
	else if (E(G->self)->impulse == 247.0f)
	{
		qc::ad_AirTankCheat();
		// else if (self.impulse == 248) ad_BlastBeltCheat();
	}
	else if (E(G->self)->impulse == 248.0f)
	{
		qc::ad_BlastBeltCheat();
		// else if (self.impulse == 249) ad_JumpBootsCheat();
	}
	else if (E(G->self)->impulse == 249.0f)
	{
		qc::ad_JumpBootsCheat();
		// else if (self.impulse == 250) ad_SharpshooterCheat();
	}
	else if (E(G->self)->impulse == 250.0f)
	{
		qc::ad_SharpshooterCheat();
		// else if (self.impulse == 251) ad_NailPiercerCheat();
	}
	else if (E(G->self)->impulse == 251.0f)
	{
		qc::ad_NailPiercerCheat();
		// else if (self.impulse == 252) ad_EnvSuitCheat();
	}
	else if (E(G->self)->impulse == 252.0f)
	{
		qc::ad_EnvSuitCheat();
		// else if (self.impulse == 253) ad_PentagramCheat();
	}
	else if (E(G->self)->impulse == 253.0f)
	{
		qc::ad_PentagramCheat();
		// else if (self.impulse == 254) ad_InvisibleCheat();
	}
	else if (E(G->self)->impulse == 254.0f)
	{
		qc::ad_InvisibleCheat();
		// else if (self.impulse == 255) ad_QuadDamageCheat();
	}
	else if (E(G->self)->impulse == 255.0f)
	{
		qc::ad_QuadDamageCheat();
	}
	// self.impulse = 0;
	game::self ().set (&qfields::impulse, 0.0f);
	// };
}

// ad/ad_settings.qc:409
void ad_update_worldspawn (float ad_regbitflag, float ad_worldvalue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_update_worldspawn, 2);
	// if (ad_worldvalue > 0) ad_configflag = ad_configflag | ad_regbitflag;
	if (ad_worldvalue > 0.0f)
	{
		G->ad_configflag = (float)((int)G->ad_configflag | (int)ad_regbitflag);
		// };
		return;
	}
	// else if (ad_worldvalue < 0) {
	if (ad_worldvalue < 0.0f)
	{
		// if (ad_configflag & ad_regbitflag) ad_configflag = ad_configflag - ad_regbitflag;
		if ((float)((int)G->ad_configflag & (int)ad_regbitflag) != 0.0f)
		{
			G->ad_configflag = G->ad_configflag - ad_regbitflag;
		}
		// };
	}
}

// ad/ad_settings.qc:423
void ad_sycn_worldspawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sycn_worldspawn, 2);
	const Ent self = game::self ();
	bool t0;
	// if (cvar("saved1") > 0) ad_update_worldspawn(ad_SVR_SPRPARTON, ad_TRUE);
	t0 = QBUILTINF(qb::cvar, QSTR(51099, "saved1")) > 0.0f;
	if (t0)
	{
		qc::ad_update_worldspawn(G->FL_ONGROUND_, G->TRUE_);
	}
	// if (cvar("saved2") > 0) ad_update_worldspawn(ad_SVR_FOOTSTEP, ad_TRUE);
	t0 = QBUILTINF(qb::cvar, QSTR(51100, "saved2")) > 0.0f;
	if (t0)
	{
		qc::ad_update_worldspawn(G->QVR_VRBITS0_MAINHAND_SECONDARY_, G->TRUE_);
	}
	// if (cvar("saved3") > 0) ad_update_worldspawn(ad_SVR_SHOTGCASE, ad_TRUE);
	t0 = QBUILTINF(qb::cvar, QSTR(51101, "saved3")) > 0.0f;
	if (t0)
	{
		qc::ad_update_worldspawn(G->QVR_VRBITS0_MAINHAND_BUSY_, G->TRUE_);
	}
	// if (cvar("saved4") > 0) ad_update_worldspawn(ad_SVR_SHOTGPROJ, ad_TRUE);
	t0 = QBUILTINF(qb::cvar, QSTR(51102, "saved4")) > 0.0f;
	if (t0)
	{
		qc::ad_update_worldspawn(G->SPAWNFLAG_SF_AI_BBOX_CHECK_, G->TRUE_);
	}
	// if (cvar("scratch4") > 0) VR_AD_SetSkill(ad_SKILL_EVIL);
	t0 = QBUILTINF(qb::cvar, QSTR(51106, "scratch4")) > 0.0f;
	if (t0)
	{
		qc::VR_AD_SetSkill(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// ad_update_worldspawn(ad_SVR_ITEMOFFSET, self.ad_no_item_offset);
	qc::ad_update_worldspawn(G->QVR_VRBITS0_MAINHAND_RELOADING_, self->ad_no_item_offset);
	// ad_update_worldspawn(ad_SVR_UPDAXE, self.ad_upgrade_axe);
	qc::ad_update_worldspawn(G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, self->ad_upgrade_axe);
	// ad_update_worldspawn(ad_SVR_UPDGHOOK, self.ad_upgrade_ghook);
	qc::ad_update_worldspawn(G->FL_FORCEGRABBABLE_, self->ad_upgrade_ghook);
	// ad_update_worldspawn(ad_SVR_UPDSSG, self.ad_upgrade_ssg);
	qc::ad_update_worldspawn(G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_, self->ad_upgrade_ssg);
	// ad_update_worldspawn(ad_SVR_UPDLG, self.ad_upgrade_lg);
	qc::ad_update_worldspawn(G->QVR_VRBITS0_HANDSTRACKED_, self->ad_upgrade_lg);
	// ad_update_worldspawn(ad_SVR_ZAWARE, self.ad_no_zaware);
	qc::ad_update_worldspawn(G->QVR_VRBITS0_OFFHAND_SECONDARY_, self->ad_no_zaware);
	// ad_update_worldspawn(ad_SVR_LIQDAM, self.ad_no_liquiddmg);
	qc::ad_update_worldspawn(G->QVR_VRBITS0_MAINHAND_PRIMARY_, self->ad_no_liquiddmg);
	// };
}

// ad/ad_settings.qc:446
void ad_sync_serverflags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sync_serverflags, 3);
	float ad_checkflag, t0;
	// if (serverflags & ad_SVR_LIVE) {
	if ((float)((int)G->serverflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// dprint("\b[SERVERFLAG]\b MAP LOAD reset/sync\n");
		QBUILTIN(qb::dprint, QSTR(67119, "............ MAP LOAD reset/sync\n"));
		// ad_checkflag = (serverflags & ad_SVR_RUNEFLAG) + (ad_temp1flag & ad_SVR_WORLDFLAG) + (ad_configflag & ad_SVR_HIGHFLAG);
		t0 = (float)((int)G->serverflags & (int)G->ad_SVR_RUNEFLAG) + (float)((int)G->ad_temp1flag & (int)G->ad_SVR_WORLDFLAG);
		ad_checkflag = t0 + (float)((int)G->ad_configflag & (int)G->ad_SVR_HIGHFLAG);
		// serverflags =  ad_configflag = ad_checkflag;
		G->ad_configflag = ad_checkflag;
		G->serverflags = ad_checkflag;
	}
	// };
}

// ad/ad_settings.qc:461
void ad_update_configflag (float ad_regbitflag, float ad_regbitvalue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_update_configflag, 2);
	// if (ad_regbitvalue == ad_TRUE) {
	if (ad_regbitvalue == G->TRUE_)
	{
		// ad_configflag = ad_configflag | ad_regbitflag;
		G->ad_configflag = (float)((int)G->ad_configflag | (int)ad_regbitflag);
		// if (serverflags & ad_SVR_LIVE) serverflags = serverflags | ad_regbitflag;
		if ((float)((int)G->serverflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			G->serverflags = (float)((int)G->serverflags | (int)ad_regbitflag);
		}
		// else {
		// ad_configflag = ad_configflag - (ad_configflag & ad_regbitflag);
	}
	else
	{
		G->ad_configflag = G->ad_configflag - (float)((int)G->ad_configflag & (int)ad_regbitflag);
		// if (serverflags & ad_SVR_LIVE) {
		if ((float)((int)G->serverflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			// serverflags = serverflags - (serverflags & ad_regbitflag);
			G->serverflags = G->serverflags - (float)((int)G->serverflags & (int)ad_regbitflag);
		}
		// if (ad_regbitflag & ad_SVR_HIGHFLAG) {
	}
	if ((float)((int)ad_regbitflag & (int)G->ad_SVR_HIGHFLAG) != 0.0f)
	{
		// dprint("\b[TEMP1]\b Changing ("); dprint(ftos(ad_regbitflag));
		QBUILTIN(qb::dprint, QSTR(67120, "....... Changing ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, ad_regbitflag));
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		// ad_temp1flag = cvar("temp1");
		G->ad_temp1flag = QBUILTINF(qb::cvar, QSTR(51115, "temp1"));
		// if (ad_regbitvalue > 0) ad_temp1flag = ad_temp1flag | ad_regbitflag;
		if (ad_regbitvalue > 0.0f)
		{
			G->ad_temp1flag = (float)((int)G->ad_temp1flag | (int)ad_regbitflag);
			// else ad_temp1flag = ad_temp1flag - (ad_temp1flag & ad_regbitflag);
		}
		else
		{
			G->ad_temp1flag = G->ad_temp1flag - (float)((int)G->ad_temp1flag & (int)ad_regbitflag);
			// cvar_set("temp1", ftos(ad_temp1flag));
		}
		QBUILTIN(qb::ftos, G->ad_temp1flag);
		QBUILTIN(qb::cvar_set, QSTR(51115, "temp1"), F(OFS_RETURN));
	}
	// };
}

// ad/ad_settings.qc:491
float ad_query_configflag (float ad_regbitflag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_query_configflag, 2);
	// return (ad_configflag & ad_regbitflag);
	return (float)((int)G->ad_configflag & (int)ad_regbitflag);
}

// ad/ad_settings.qc:498
float ad_query_temp1flag (float ad_regbitflag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_query_temp1flag, 2);
	// return (ad_temp1flag & ad_regbitflag);
	return (float)((int)G->ad_temp1flag & (int)ad_regbitflag);
}

// ad/ad_settings.qc:505
void ad_showbits_configflag ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_showbits_configflag, 2);
	float ad_loopcnt, ad_bitcnt;
	// dprint("\n\b[CONFIG]\b Configflag (");
	QBUILTIN(qb::dprint, QSTR(67121, "\n........ Configflag ("));
	// dprint(ftos(ad_configflag)); dprint(")\n");
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_configflag));
	QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	// dprint("--------------------------------------\n");
	QBUILTIN(qb::dprint, QSTR(67122, "--------------------------------------\n"));
	// dprint("\bBitflag V Description\b\n");
	QBUILTIN(qb::dprint, QSTR(67123, ".....................\n"));
	// ad_loopcnt = 0;
	ad_loopcnt = 0.0f;
	// while (ad_loopcnt < 23) {
	for (;;)
	{
		frame.loop (2);
		if (!(ad_loopcnt < 23.0f)) break;
		// if (ad_loopcnt == 0) ad_bitcnt = 1;
		if (ad_loopcnt == 0.0f)
		{
			ad_bitcnt = 1.0f;
			// else ad_bitcnt = ad_mathlib_powbit(ad_loopcnt,2);
		}
		else
		{
			ad_bitcnt = qc::ad_mathlib_powbit(ad_loopcnt, 2.0f);
			// ad_lftos(self, ad_bitcnt, 7, 0, ad_BUFFER_DPRINT);
		}
		qc::ad_lftos(G->self.ofs (), ad_bitcnt, 7.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// if (ad_configflag & ad_bitcnt) dprint(" 1 ");
		if ((float)((int)G->ad_configflag & (int)ad_bitcnt) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67124, " 1 "));
			// else dprint(" 0 ");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(67125, " 0 "));
			// if (ad_loopcnt == 0) dprint("Rune 1\n");
		}
		switch (qcpp_case(ad_loopcnt))
		{
		case 0:
			QBUILTIN(qb::dprint, QSTR(67126, "Rune 1\n"));
			// else if (ad_loopcnt == 1) dprint("Rune 2\n");
			break;
		case 1:
			QBUILTIN(qb::dprint, QSTR(67127, "Rune 2\n"));
			// else if (ad_loopcnt == 2) dprint("Rune 3\n");
			break;
		case 2:
			QBUILTIN(qb::dprint, QSTR(67128, "Rune 3\n"));
			// else if (ad_loopcnt == 3) dprint("Rune 4\n");
			break;
		case 3:
			QBUILTIN(qb::dprint, QSTR(67129, "Rune 4\n"));
			// else if (ad_loopcnt == 4) dprint("Spawn bit 1\n");
			break;
		case 4:
			QBUILTIN(qb::dprint, QSTR(67130, "Spawn bit 1\n"));
			// else if (ad_loopcnt == 5) dprint("Spawn bit 2\n");
			break;
		case 5:
			QBUILTIN(qb::dprint, QSTR(67131, "Spawn bit 2\n"));
			// else if (ad_loopcnt == 6) dprint("Spawn bit 3\n");
			break;
		case 6:
			QBUILTIN(qb::dprint, QSTR(67132, "Spawn bit 3\n"));
			// else if (ad_loopcnt == 7) dprint("Serverflag has active data\n\n");
			break;
		case 7:
			QBUILTIN(qb::dprint, QSTR(67133, "Serverflag has active data\n\n"));
			// else if (ad_loopcnt == 8) dprint("Ammo/HP item are offset\n");
			break;
		case 8:
			QBUILTIN(qb::dprint, QSTR(67134, "Ammo/HP item are offset\n"));
			// else if (ad_loopcnt == 9) dprint("Always use sprite particles\n");
			break;
		case 9:
			QBUILTIN(qb::dprint, QSTR(67135, "Always use sprite particles\n"));
			// else if (ad_loopcnt == 10) dprint("Turn ON particle system\n");
			break;
		case 10:
			QBUILTIN(qb::dprint, QSTR(67136, "Turn ON particle system\n"));
			// else if (ad_loopcnt == 11) dprint("Turn OFF Dev helpers\n\n");
			break;
		case 11:
			QBUILTIN(qb::dprint, QSTR(67137, "Turn OFF Dev helpers\n\n"));
			// else if (ad_loopcnt == 12) dprint("Shadow Axe\n");
			break;
		case 12:
			QBUILTIN(qb::dprint, QSTR(67138, "Shadow Axe\n"));
			// else if (ad_loopcnt == 13) dprint("Widowmaker\n");
			break;
		case 13:
			QBUILTIN(qb::dprint, QSTR(67139, "Widowmaker\n"));
			// else if (ad_loopcnt == 14) dprint("Plasma Gun\n");
			break;
		case 14:
			QBUILTIN(qb::dprint, QSTR(67140, "Plasma Gun\n"));
			// else if (ad_loopcnt == 15) dprint("Grapple Hook\n\n");
			break;
		case 15:
			QBUILTIN(qb::dprint, QSTR(67141, "Grapple Hook\n\n"));
			// else if (ad_loopcnt == 16) dprint("--\n");
			break;
		case 16:
			QBUILTIN(qb::dprint, QSTR(67142, "--\n"));
			// else if (ad_loopcnt == 17) dprint("Shotgun projectiles\n");
			break;
		case 17:
			QBUILTIN(qb::dprint, QSTR(67143, "Shotgun projectiles\n"));
			// else if (ad_loopcnt == 18) dprint("Shotgun casings\n");
			break;
		case 18:
			QBUILTIN(qb::dprint, QSTR(67144, "Shotgun casings\n"));
			// else if (ad_loopcnt == 19) dprint("Z aware monsters\n");
			break;
		case 19:
			QBUILTIN(qb::dprint, QSTR(67145, "Z aware monsters\n"));
			// else if (ad_loopcnt == 20) dprint("Enemy/player footsteps\n");
			break;
		case 20:
			QBUILTIN(qb::dprint, QSTR(67146, "Enemy/player footsteps\n"));
			// else if (ad_loopcnt == 21) dprint("MWheel NG/SNG Skip\n");
			break;
		case 21:
			QBUILTIN(qb::dprint, QSTR(67147, "MWheel NG/SNG Skip\n"));
			// else if (ad_loopcnt == 22) dprint("Monster Liquid damage\n");
			break;
		case 22:
			QBUILTIN(qb::dprint, QSTR(67148, "Monster Liquid damage\n"));
			// else if (ad_loopcnt == 23) dprint("--\n");
			break;
		case 23:
			QBUILTIN(qb::dprint, QSTR(67142, "--\n"));
			break;
		}
		// ad_loopcnt = ad_loopcnt + 1;
		ad_loopcnt = ad_loopcnt + 1.0f;
	}
	// }
	// dprint("-----------------------------------\n");
	QBUILTIN(qb::dprint, QSTR(67149, "-----------------------------------\n"));
	// };
}

// ad/ad_settings.qc:554
void ad_sync_configflag ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sync_configflag, 3);
	float ad_checkflag;
	// if (serverflags & ad_SVR_LIVE) {
	if ((float)((int)G->serverflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// dprint("\b[SERVERFLAG]\b LIVE data detected\n");
		QBUILTIN(qb::dprint, QSTR(67150, "............ LIVE data detected\n"));
		// ad_checkflag = (serverflags & ad_SVR_LOWFLAG) + (ad_configflag & ad_SVR_HIGHFLAG);
		ad_checkflag = (float)((int)G->serverflags & (int)G->GH_TAG_MAX_) + (float)((int)G->ad_configflag & (int)G->ad_SVR_HIGHFLAG);
		// ad_configflag = serverflags = ad_checkflag | ad_SVR_LIVE;
		G->serverflags = (float)((int)ad_checkflag | (int)G->VR_HANDGUARD_MAIN_);
		G->ad_configflag = G->serverflags;
		// };
		return;
	}
	// dprint("\b[SERVERFLAG]\b new game detected\n");
	QBUILTIN(qb::dprint, QSTR(67151, "............ new game detected\n"));
	// serverflags =  ad_configflag | ad_SVR_LIVE;
	G->serverflags = (float)((int)G->ad_configflag | (int)G->VR_HANDGUARD_MAIN_);
	// };
}

// ad/ad_settings.qc:577
void ad_display_configflag ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_configflag, 2);
	const Ent self = game::self ();
	float t0, t1;
	// if (ad_developer == ad_FALSE) return;
	if (G->ad_developer == G->cVR_OffHand)
	{
		return;
	}
	// dprint("\n\b[CONFIG]\b MOD Settings (");
	QBUILTIN(qb::dprint, QSTR(67152, "\n........ MOD Settings ("));
	// if (ad_configflag & ad_SVR_LIVE) dprint(ftos(ad_configflag-ad_SVR_LIVE));
	if ((float)((int)G->ad_configflag & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_configflag - G->VR_HANDGUARD_MAIN_));
		// else dprint(ftos(ad_configflag));
	}
	else
	{
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_configflag));
		// if (ad_configflag & ad_SVR_LIVE) dprint(") L\n");
	}
	if ((float)((int)G->ad_configflag & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67153, ") L\n"));
		// else dprint(")\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		// dprint("--------------------------------------\n");
	}
	QBUILTIN(qb::dprint, QSTR(67122, "--------------------------------------\n"));
	// if (ad_query_configflag(ad_SVR_PARTICLES)) dprint("+ Particle System enabled\n");
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_) != 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::dprint, QSTR(67154, "+ Particle System enabled\n"));
		// else dprint("- Particle System disabled\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67155, "- Particle System disabled\n"));
		// if (ad_query_configflag(ad_SVR_SPRPARTON) || world.ad_sprite_particles == ad_TRUE)
	}
	t0 = qc::ad_query_configflag(G->FL_ONGROUND_);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = E(G->world)->ad_sprite_particles == G->TRUE_;
	}
	if (t0 || t1)
	{
		// dprint("* Sprite/Dot particles ONLY\n");
		QBUILTIN(qb::dprint, QSTR(67156, "* Sprite/Dot particles ONLY\n"));
	}
	// if (ad_query_weathersystem() == ad_TRUE) dprint("+ Weather System enabled\n");
	F(OFS_RETURN) = qc::ad_query_weathersystem();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QBUILTIN(qb::dprint, QSTR(67157, "+ Weather System enabled\n"));
		// else dprint("- Weather System disabled\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67158, "- Weather System disabled\n"));
		// if (ad_ext_active) {
	}
	if (G->ad_ext_active != 0.0f)
	{
		// if (cvar("cl_nocsqc") == 1) dprint("- Client Server QC HUD disabled\n");
		t0 = QBUILTINF(qb::cvar, QSTR(67098, "cl_nocsqc")) == 1.0f;
		if (QI(t0))
		{
			QBUILTIN(qb::dprint, QSTR(67159, "- Client Server QC HUD disabled\n"));
			// else if (self.ad_ext_csqc > 0) dprint("+ Client Server QC HUD enabled\n");
		}
		else if (self->ad_ext_csqc > 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67160, "+ Client Server QC HUD enabled\n"));
		}
		// else dprint("* Server side engine HUD active\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67161, "* Server side engine HUD active\n"));
		// if (cvar("scratch1") > 0) {
	}
	t0 = QBUILTINF(qb::cvar, QSTR(51103, "scratch1")) > 0.0f;
	if (QI(t0))
	{
		// dprint("+ Scratch1 CSQC Hud (");
		QBUILTIN(qb::dprint, QSTR(67162, "+ Scratch1 CSQC Hud ("));
		// dprint(ftos(cvar("scratch1")));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, QBUILTINF(qb::cvar, QSTR(51103, "scratch1"))));
		// dprint(") active\n");
		QBUILTIN(qb::dprint, QSTR(67163, ") active\n"));
	}
	// if (cvar("scratch2") > 0) {
	t0 = QBUILTINF(qb::cvar, QSTR(51104, "scratch2")) > 0.0f;
	if (QI(t0))
	{
		// dprint("+ Scratch2 Seed (");
		QBUILTIN(qb::dprint, QSTR(67164, "+ Scratch2 Seed ("));
		// dprint(ftos(cvar("scratch2")));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, QBUILTINF(qb::cvar, QSTR(51104, "scratch2"))));
		// dprint(") active\n");
		QBUILTIN(qb::dprint, QSTR(67163, ") active\n"));
	}
	// if (cvar("scratch3") > 0) {
	t0 = QBUILTINF(qb::cvar, QSTR(51105, "scratch3")) > 0.0f;
	if (QI(t0))
	{
		// dprint("+ Scratch3 Chaos mode (");
		QBUILTIN(qb::dprint, QSTR(67165, "+ Scratch3 Chaos mode ("));
		// dprint(ftos(cvar("scratch3")));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, QBUILTINF(qb::cvar, QSTR(51105, "scratch3"))));
		// dprint(") active\n");
		QBUILTIN(qb::dprint, QSTR(67163, ") active\n"));
	}
	// if (cvar("scratch4") > 0) dprint("+ Scratch4 Skill 4 (EVIL) enabled\n");
	t0 = QBUILTINF(qb::cvar, QSTR(51106, "scratch4")) > 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::dprint, QSTR(67166, "+ Scratch4 Skill 4 (EVIL) enabled\n"));
	}
	// if (cvar("saved1") > 0) dprint("- Saved1 Sprite Particles enabled\n");
	t0 = QBUILTINF(qb::cvar, QSTR(51099, "saved1")) > 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::dprint, QSTR(67167, "- Saved1 Sprite Particles enabled\n"));
	}
	// if (cvar("saved2") > 0) dprint("- Saved2 Enemy/player footsteps off\n");
	t0 = QBUILTINF(qb::cvar, QSTR(51100, "saved2")) > 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::dprint, QSTR(67168, "- Saved2 Enemy/player footsteps off\n"));
	}
	// if (cvar("saved3") > 0) dprint("- Saved3 Shotgun casings disabled\n");
	t0 = QBUILTINF(qb::cvar, QSTR(51101, "saved3")) > 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::dprint, QSTR(67169, "- Saved3 Shotgun casings disabled\n"));
	}
	// if (cvar("saved4") > 0) dprint("- Saved4 Shotgun Projectiles disabled\n");
	t0 = QBUILTINF(qb::cvar, QSTR(51102, "saved4")) > 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::dprint, QSTR(67170, "- Saved4 Shotgun Projectiles disabled\n"));
	}
	// if (world.ad_upgrade_axe < 0) dprint("W Axe Upg Removed on Worldspawn\n");
	if (E(G->world)->ad_upgrade_axe < 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67171, "W Axe Upg Removed on Worldspawn\n"));
		// else if (world.ad_upgrade_axe > 0) dprint("W Axe Upg Added on Worldspawn\n");
	}
	else if (E(G->world)->ad_upgrade_axe > 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67172, "W Axe Upg Added on Worldspawn\n"));
		// else if (ad_query_temp1flag(ad_SVR_UPDAXE)) dprint("* Axe Upgrade in quake.rc\n");
	}
	else
	{
		t0 = qc::ad_query_temp1flag(G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f;
		if (QI(t0))
		{
			QBUILTIN(qb::dprint, QSTR(67173, "* Axe Upgrade in quake.rc\n"));
			// else if (ad_query_configflag(ad_SVR_UPDAXE)) dprint("+ Axe Upgrade from inventory\n");
		}
		else
		{
			t0 = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f;
			if (QI(t0))
			{
				QBUILTIN(qb::dprint, QSTR(67174, "+ Axe Upgrade from inventory\n"));
				// else dprint("- NO Axe upgrade detected\n");
			}
			else
			{
				QBUILTIN(qb::dprint, QSTR(67175, "- NO Axe upgrade detected\n"));
				// if (world.ad_upgrade_ghook < 0) dprint("W GHook Removed on Worldspawn\n");
			}
		}
	}
	if (E(G->world)->ad_upgrade_ghook < 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67176, "W GHook Removed on Worldspawn\n"));
		// else if (world.ad_upgrade_ghook > 0) dprint("W GHook Added on Worldspawn\n");
	}
	else if (E(G->world)->ad_upgrade_ghook > 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67177, "W GHook Added on Worldspawn\n"));
		// else dprint("- NO Grapple Hook detected\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67178, "- NO Grapple Hook detected\n"));
		// if (world.ad_upgrade_ssg < 0) dprint("W SSG Upg Removed on Worldspawn\n");
	}
	if (E(G->world)->ad_upgrade_ssg < 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67179, "W SSG Upg Removed on Worldspawn\n"));
		// else if (world.ad_upgrade_ssg > 0) dprint("W SSG Upg Added on Worldspawn\n");
	}
	else if (E(G->world)->ad_upgrade_ssg > 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67180, "W SSG Upg Added on Worldspawn\n"));
		// else if (ad_query_temp1flag(ad_SVR_UPDSSG)) dprint("* SSG Upgrade in quake.rc\n");
	}
	else
	{
		t0 = qc::ad_query_temp1flag(G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f;
		if (QI(t0))
		{
			QBUILTIN(qb::dprint, QSTR(67181, "* SSG Upgrade in quake.rc\n"));
			// else if (ad_query_configflag(ad_SVR_UPDSSG)) dprint("+ SSG Upgrade from inventory\n");
		}
		else
		{
			t0 = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f;
			if (QI(t0))
			{
				QBUILTIN(qb::dprint, QSTR(67182, "+ SSG Upgrade from inventory\n"));
				// else dprint("- NO SSG upgrade detected\n");
			}
			else
			{
				QBUILTIN(qb::dprint, QSTR(67183, "- NO SSG upgrade detected\n"));
				// if (world.ad_upgrade_lg < 0) dprint("W LG Upg Removed on Worldspawn\n");
			}
		}
	}
	if (E(G->world)->ad_upgrade_lg < 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67184, "W LG Upg Removed on Worldspawn\n"));
		// else if (world.ad_upgrade_lg > 0) dprint("W LG Upg Added on Worldspawn\n");
	}
	else if (E(G->world)->ad_upgrade_lg > 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67185, "W LG Upg Added on Worldspawn\n"));
		// else if (ad_query_temp1flag(ad_SVR_UPDLG)) dprint("* LG Upgrade in quake.rc\n");
	}
	else
	{
		t0 = qc::ad_query_temp1flag(G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f;
		if (QI(t0))
		{
			QBUILTIN(qb::dprint, QSTR(67186, "* LG Upgrade in quake.rc\n"));
			// else if (ad_query_configflag(ad_SVR_UPDLG)) dprint("+ LG Upgrade from inventory\n");
		}
		else
		{
			t0 = qc::ad_query_configflag(G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f;
			if (QI(t0))
			{
				QBUILTIN(qb::dprint, QSTR(67187, "+ LG Upgrade from inventory\n"));
				// else dprint("- NO LG upgrade detected\n");
			}
			else
			{
				QBUILTIN(qb::dprint, QSTR(67188, "- NO LG upgrade detected\n"));
				// if (world.ad_no_sgprojectile > 0) dprint("W SG Projs Disabled on worldspawn\n");
			}
		}
	}
	if (E(G->world)->ad_no_sgprojectile > 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67189, "W SG Projs Disabled on worldspawn\n"));
		// else if (ad_query_configflag(ad_SVR_SHOTGPROJ)) dprint("- Shotgun hitscan system\n");
	}
	else
	{
		t0 = qc::ad_query_configflag(G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f;
		if (QI(t0))
		{
			QBUILTIN(qb::dprint, QSTR(67190, "- Shotgun hitscan system\n"));
			// else dprint("+ Shotgun projectiles system\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(67191, "+ Shotgun projectiles system\n"));
			// if (world.ad_no_sgcasing > 0) dprint("W SG Casing Disabled on worldspawn\n");
		}
	}
	if (E(G->world)->ad_no_sgcasing > 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67192, "W SG Casing Disabled on worldspawn\n"));
		// else if (ad_query_configflag(ad_SVR_SHOTGCASE)) dprint("- Shotgun casing disabled\n");
	}
	else
	{
		t0 = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f;
		if (QI(t0))
		{
			QBUILTIN(qb::dprint, QSTR(67193, "- Shotgun casing disabled\n"));
			// else dprint("+ Shotgun casing enabled\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(67194, "+ Shotgun casing enabled\n"));
			// if (ad_playerprojsize == 0) dprint("+ Large Projectile Collision\n");
		}
	}
	if (G->ad_playerprojsize == 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67195, "+ Large Projectile Collision\n"));
		// else dprint("- Small Projectile Collision\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67196, "- Small Projectile Collision\n"));
		// if (!ad_CheckZeroVector(world.ad_plasmagun_dmg)) {
	}
	t0 = qc::ad_CheckZeroVector(E(G->world)->ad_plasmagun_dmg);
	if (!QI(t0))
	{
		// dprint("+ Plasma gun damage ("); dprint(ftos(rint(ad_map_plasmagundmg_x)));
		QBUILTIN(qb::dprint, QSTR(67197, "+ Plasma gun damage ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, qbi::rint(G->ad_map_plasmagundmg.x)));
		// dprint(" "); dprint(ftos(rint(ad_map_plasmagundmg_y)));
		QBUILTIN(qb::dprint, QSTR(53739, " "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, qbi::rint(G->ad_map_plasmagundmg.y)));
		// dprint(" "); dprint(ftos(rint(ad_map_plasmagundmg_z)));
		QBUILTIN(qb::dprint, QSTR(53739, " "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, qbi::rint(G->ad_map_plasmagundmg.z)));
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (!ad_CheckZeroVector(world.ad_player_health)) {
	t0 = qc::ad_CheckZeroVector(E(G->world)->ad_player_health);
	if (!QI(t0))
	{
		// dprint("+ Player Max HP ("); dprint(ftos(rint(world.ad_player_health_x)));
		QBUILTIN(qb::dprint, QSTR(67198, "+ Player Max HP ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, qbi::rint(E(G->world)->ad_player_health.x)));
		// dprint(" "); dprint(ftos(rint(world.ad_player_health_y)));
		QBUILTIN(qb::dprint, QSTR(53739, " "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, qbi::rint(E(G->world)->ad_player_health.y)));
		// dprint(") Skill ("); dprint(ftos(rint(world.ad_player_health_z)));
		QBUILTIN(qb::dprint, QSTR(67199, ") Skill ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, qbi::rint(E(G->world)->ad_player_health.z)));
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (!ad_CheckZeroVector(world.ad_bleeding_dmg)) {
	t0 = qc::ad_CheckZeroVector(E(G->world)->ad_bleeding_dmg);
	if (!QI(t0))
	{
		// dprint("+ Bleeding %/HoT/Pause (");
		QBUILTIN(qb::dprint, QSTR(67200, "+ Bleeding %/HoT/Pause ("));
		// ad_lftos(self, world.ad_bleeding_dmg_x, 1, 2, ad_BUFFER_DPRINT);
		qc::ad_lftos(G->self.ofs (), E(G->world)->ad_bleeding_dmg.x, 1.0f, 2.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// dprint(" "); dprint(ftos(world.ad_bleeding_dmg_y));
		QBUILTIN(qb::dprint, QSTR(53739, " "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->world)->ad_bleeding_dmg.y));
		// dprint(" "); dprint(ftos(world.ad_bleeding_dmg_z));
		QBUILTIN(qb::dprint, QSTR(53739, " "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->world)->ad_bleeding_dmg.z));
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (ad_query_configflag(ad_SVR_ITEMOFFSET)) dprint("+ All items use center origin\n");
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::dprint, QSTR(67201, "+ All items use center origin\n"));
		// else dprint("- All items use corner origin\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67202, "- All items use corner origin\n"));
		// dprint("+ All items are randomly rotated\n");
	}
	QBUILTIN(qb::dprint, QSTR(67203, "+ All items are randomly rotated\n"));
	// if (ad_autoaim_cvar >= 1) dprint("+ Player weapon autoaim disabled\n");
	if (G->ad_autoaim_cvar >= 1.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67204, "+ Player weapon autoaim disabled\n"));
		// else dprint("- Player weapon autoaim enabled\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67205, "- Player weapon autoaim enabled\n"));
		// if (ad_query_configflag(ad_SVR_ZAWARE)) dprint("- Z Aware Monster combat disabled\n");
	}
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::dprint, QSTR(67206, "- Z Aware Monster combat disabled\n"));
		// else dprint("+ Z Aware Monster combat enabled\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67207, "+ Z Aware Monster combat enabled\n"));
		// if (ad_query_configflag(ad_SVR_FOOTSTEP)) dprint("- footstep sounds disabled\n");
	}
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::dprint, QSTR(67208, "- footstep sounds disabled\n"));
		// else dprint("+ footstep sounds enabled\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67209, "+ footstep sounds enabled\n"));
		// if (ad_query_configflag(ad_SVR_LIQDAM)) dprint("- monster liquid damage disabled\n");
	}
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::dprint, QSTR(67210, "- monster liquid damage disabled\n"));
		// else dprint("+ monster liquid damage enabled\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67211, "+ monster liquid damage enabled\n"));
		// if (ad_query_configflag(ad_SVR_DEVHELPER)) dprint("- Dev helpers (mark/arrow) disabled\n");
	}
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::dprint, QSTR(67212, "- Dev helpers (mark/arrow) disabled\n"));
		// else dprint("+ Dev helpers (mark/arrow) enabled\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67213, "+ Dev helpers (mark/arrow) enabled\n"));
		// if (ad_query_configflag(ad_SVR_MWHEELSKIP)) dprint("- MWheel ng/sng skip disabled\n");
	}
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f;
	if (QI(t0))
	{
		QBUILTIN(qb::dprint, QSTR(67214, "- MWheel ng/sng skip disabled\n"));
		// else dprint("+ MWheel ng/sng skip enabled\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67215, "+ MWheel ng/sng skip enabled\n"));
		// if (ad_map_bodyfadeaway > 0) dprint("+ Monster dead body fade away\n");
	}
	if (G->ad_map_bodyfadeaway > 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67216, "+ Monster dead body fade away\n"));
		// else dprint("- No fade away for monster bodies\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67217, "- No fade away for monster bodies\n"));
		// if (ad_map_bodyflrcheck > 0) dprint("+ Monster dead body check floor\n");
	}
	if (G->ad_map_bodyflrcheck > 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67218, "+ Monster dead body check floor\n"));
		// else dprint("- No floor checks for monster bodies\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67219, "- No floor checks for monster bodies\n"));
		// if (ad_map_passivestate > 0) dprint("+ All monsters start in passive mode\n");
	}
	if (G->ad_map_passivestate > 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67220, "+ All monsters start in passive mode\n"));
	}
	// if (world.ad_ckeyhint == ad_TRUE) dprint("- Arcane Key Inventory Msg disabled\n");
	if (E(G->world)->ad_ckeyhint == G->TRUE_)
	{
		QBUILTIN(qb::dprint, QSTR(67221, "- Arcane Key Inventory Msg disabled\n"));
		// else dprint("+ Arcane Key Inventory Msg enabled\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67222, "+ Arcane Key Inventory Msg enabled\n"));
		// if (ad_map_notrackondeath == ad_TRUE) dprint("+ No missile tracking on death\n");
	}
	if (G->ad_map_notrackondeath == G->TRUE_)
	{
		QBUILTIN(qb::dprint, QSTR(67223, "+ No missile tracking on death\n"));
		// else dprint("- Missile tracking uses default\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67224, "- Missile tracking uses default\n"));
		// if (!ad_CheckZeroVector(world.ad_hazard_dmg)) {
	}
	t0 = qc::ad_CheckZeroVector(E(G->world)->ad_hazard_dmg);
	if (!QI(t0))
	{
		// dprint("+ Hazard dmg Wa ("); dprint(ftos(ad_map_hazarddmg_x));
		QBUILTIN(qb::dprint, QSTR(67225, "+ Hazard dmg Wa ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_map_hazarddmg_x));
		// dprint(") Sl ("); dprint(ftos(ad_map_hazarddmg_y));
		QBUILTIN(qb::dprint, QSTR(67226, ") Sl ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_map_hazarddmg_y));
		// dprint(") La ("); dprint(ftos(ad_map_hazarddmg_z));
		QBUILTIN(qb::dprint, QSTR(67227, ") La ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_map_hazarddmg_z));
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (ad_map_jumpheight != ad_DEF_JUMPHEIGHT) {
	if (G->ad_map_jumpheight != G->ad_DEF_JUMPHEIGHT)
	{
		// dprint("+ Player jump height (");
		QBUILTIN(qb::dprint, QSTR(67228, "+ Player jump height ("));
		// dprint(ftos(ad_map_jumpheight)); dprint(")\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_map_jumpheight));
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (world.ad_fall_speedlow) {
	if (E(G->world)->ad_fall_speedlow != 0.0f)
	{
		// dprint("+ Player Fall Speed Low (");
		QBUILTIN(qb::dprint, QSTR(67229, "+ Player Fall Speed Low ("));
		// dprint(ftos(ad_map_fallspeedlow)); dprint(")\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_map_fallspeedlow));
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (world.ad_fall_speedhigh) {
	if (E(G->world)->ad_fall_speedhigh != 0.0f)
	{
		// dprint("+ Player Fall Speed High (");
		QBUILTIN(qb::dprint, QSTR(67230, "+ Player Fall Speed High ("));
		// dprint(ftos(ad_map_fallspeedhigh)); dprint(")\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_map_fallspeedhigh));
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (world.ad_fall_dmg) {
	if (E(G->world)->ad_fall_dmg != 0.0f)
	{
		// dprint("+ Player Fall Damage (");
		QBUILTIN(qb::dprint, QSTR(67231, "+ Player Fall Damage ("));
		// dprint(ftos(ad_map_falldmg)); dprint(")\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_map_falldmg));
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (world.ad_fall_dmgwater) {
	if (E(G->world)->ad_fall_dmgwater != 0.0f)
	{
		// dprint("+ Player Fall Water Damage (");
		QBUILTIN(qb::dprint, QSTR(67232, "+ Player Fall Water Damage ("));
		// dprint(ftos(ad_map_falldmgwater)); dprint(")\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_map_falldmgwater));
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (ad_fog_active && ad_fog_control) {
	if (G->ad_fog_active && G->ad_fog_control.bits ())
	{
		// dprint("+ Gfog (");
		QBUILTIN(qb::dprint, QSTR(67233, "+ Gfog ("));
		// ad_lftos(self, ad_fog_control.ad_fog_currden, 2,3, ad_BUFFER_DPRINT); dprint(")(");
		qc::ad_lftos(G->self.ofs (), E(G->ad_fog_control)->ad_fog_currden, 2.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		QBUILTIN(qb::dprint, QSTR(67234, ")("));
		// ad_lftos(self, ad_fog_control.ad_fog_currcol_x, 1,3, ad_BUFFER_DPRINT); dprint(" ");
		qc::ad_lftos(G->self.ofs (), E(G->ad_fog_control)->ad_fog_currcol.x, 1.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		QBUILTIN(qb::dprint, QSTR(53739, " "));
		// ad_lftos(self, ad_fog_control.ad_fog_currcol_y, 1,3, ad_BUFFER_DPRINT); dprint(" ");
		qc::ad_lftos(G->self.ofs (), E(G->ad_fog_control)->ad_fog_currcol.y, 1.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		QBUILTIN(qb::dprint, QSTR(53739, " "));
		// ad_lftos(self, ad_fog_control.ad_fog_currcol_z, 1,3, ad_BUFFER_DPRINT); dprint(")\n");
		qc::ad_lftos(G->self.ofs (), E(G->ad_fog_control)->ad_fog_currcol.z, 1.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		// else dprint("* Global fog default not defined\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67235, "* Global fog default not defined\n"));
		// if (ad_skyfog_active && ad_skyfog_control) {
	}
	if (G->ad_skyfog_active && G->ad_skyfog_control.bits ())
	{
		// dprint("+ Skyfog density changed (");
		QBUILTIN(qb::dprint, QSTR(67236, "+ Skyfog density changed ("));
		// ad_lftos(self, ad_skyfog_control.ad_skyfog_currden, 1,3, ad_BUFFER_DPRINT);
		qc::ad_lftos(G->self.ofs (), E(G->ad_skyfog_control)->ad_skyfog_currden, 1.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		// else dprint("* Sky fog default not defined\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67237, "* Sky fog default not defined\n"));
		// if (ad_liquid_alpha != 1) {
	}
	if (G->ad_liquid_alpha != 1.0f)
	{
		// dprint("+ Water Alpha has changed (");
		QBUILTIN(qb::dprint, QSTR(67238, "+ Water Alpha has changed ("));
		// ad_lftos(self, ad_liquid_alpha, 0,3, ad_BUFFER_DPRINT); dprint(")\n");
		qc::ad_lftos(G->self.ofs (), G->ad_liquid_alpha, 0.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (ad_map_gravity != ad_DEF_GRAVITY) {
	if (G->ad_map_gravity != G->ad_DEF_GRAVITY)
	{
		// dprint("+ Map gravity has changed (");
		QBUILTIN(qb::dprint, QSTR(67239, "+ Map gravity has changed ("));
		// dprint(ftos(ad_map_gravity)); dprint(")\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_map_gravity));
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// dprint("+ Lightstyle compiler lights at (");
	QBUILTIN(qb::dprint, QSTR(67240, "+ Lightstyle compiler lights at ("));
	// dprint(ftos(ad_mapstyle_start)); dprint(")\n");
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_mapstyle_start));
	QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	// if (ad_engine == ad_ENG_DPEXT) {
	if (G->ad_engine == G->VR_ATT_DAGGER_)
	{
		// dprint("+ DP features ( ");
		QBUILTIN(qb::dprint, QSTR(67241, "+ DP features ( "));
		// if (ad_ext_dpfog) dprint("FOG ");
		if (G->ad_ext_dpfog != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67242, "FOG "));
		}
		// if (ad_ext_dpsurf) dprint("SURF ");
		if (G->ad_ext_dpsurf != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67243, "SURF "));
		}
		// if (ad_ext_dprain) dprint("RAIN ");
		if (G->ad_ext_dprain != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67244, "RAIN "));
		}
		// if (ad_ext_dpsnow) dprint("SNOW ");
		if (G->ad_ext_dpsnow != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67245, "SNOW "));
		}
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (ad_engine == ad_ENG_DPEXT && ad_ext_fteskin) {
	if ((G->ad_engine == G->VR_ATT_DAGGER_) && G->ad_ext_fteskin)
	{
		// dprint("+ FTE features ( ");
		QBUILTIN(qb::dprint, QSTR(67246, "+ FTE features ( "));
		// if (ad_ext_fteskin) dprint("SKIN/LADDER ");
		if (G->ad_ext_fteskin != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67247, "SKIN/LADDER "));
		}
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (coop > 0) {
	if (G->coop > 0.0f)
	{
		// if (ad_coop_weapons == ad_FALSE) dprint("+ COOP weapons respawn TRUE\n");
		if (G->ad_coop_weapons == G->cVR_OffHand)
		{
			QBUILTIN(qb::dprint, QSTR(67248, "+ COOP weapons respawn TRUE\n"));
			// else dprint("- COOP weapons respawn FALSE\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(67249, "- COOP weapons respawn FALSE\n"));
			// if (ad_coop_ammoboxes == ad_FALSE) dprint("- COOP ammo boxes respawn FALSE\n");
		}
		if (G->ad_coop_ammoboxes == G->cVR_OffHand)
		{
			QBUILTIN(qb::dprint, QSTR(67250, "- COOP ammo boxes respawn FALSE\n"));
			// else dprint("+ COOP ammo boxes respawn TRUE\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(67251, "+ COOP ammo boxes respawn TRUE\n"));
			// if (ad_coop_health == ad_FALSE) dprint("- COOP health packs respawn FALSE\n");
		}
		if (G->ad_coop_health == G->cVR_OffHand)
		{
			QBUILTIN(qb::dprint, QSTR(67252, "- COOP health packs respawn FALSE\n"));
			// else dprint("+ COOP health packs respawn TRUE\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(67253, "+ COOP health packs respawn TRUE\n"));
			// if (ad_coop_powerups == ad_FALSE) dprint("- COOP powerups respawn FALSE\n");
		}
		if (G->ad_coop_powerups == G->cVR_OffHand)
		{
			QBUILTIN(qb::dprint, QSTR(67254, "- COOP powerups respawn FALSE\n"));
			// else dprint("+ COOP powerups respawn TRUE\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(67255, "+ COOP powerups respawn TRUE\n"));
			// dprint("--------------------------------------\n");
		}
	}
	QBUILTIN(qb::dprint, QSTR(67122, "--------------------------------------\n"));
	// };
}

// ad/ad_settings.qc:816
void ad_givesigil (float ad_sigil_bit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_givesigil, 1);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// dprint("\b[SIGIL]\b Server updated (");
	QBUILTIN(qb::dprint, QSTR(67256, "....... Server updated ("));
	// dprint(ftos(ad_sigil_bit)); dprint(")\n");
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, ad_sigil_bit));
	QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	// if (ad_sigil_bit & ad_SVR_RUNE_KEY1) ad_update_configflag(ad_SVR_RUNE_KEY1,ad_TRUE);
	if ((float)((int)ad_sigil_bit & (int)G->TRUE_) != 0.0f)
	{
		qc::ad_update_configflag(G->TRUE_, G->TRUE_);
	}
	// if (ad_sigil_bit & ad_SVR_RUNE_KEY2) ad_update_configflag(ad_SVR_RUNE_KEY2,ad_TRUE);
	if ((float)((int)ad_sigil_bit & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_update_configflag(G->VR_ATT_DAGGER_, G->TRUE_);
	}
	// if (ad_sigil_bit & ad_SVR_RUNE_KEY3) ad_update_configflag(ad_SVR_RUNE_KEY3,ad_TRUE);
	if ((float)((int)ad_sigil_bit & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		qc::ad_update_configflag(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->TRUE_);
	}
	// if (ad_sigil_bit & ad_SVR_RUNE_KEY4) ad_update_configflag(ad_SVR_RUNE_KEY4,ad_TRUE);
	if ((float)((int)ad_sigil_bit & (int)G->FL_CLIENT_) != 0.0f)
	{
		qc::ad_update_configflag(G->FL_CLIENT_, G->TRUE_);
	}
	// };
}

// ad/ad_settings.qc:831
void ad_givekey (float ad_key_bit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_givekey, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// dprint("\b[KEYS]\b Inventory updated (");
	QBUILTIN(qb::dprint, QSTR(67257, "...... Inventory updated ("));
	// dprint(ftos(ad_key_bit)); dprint(")\n");
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, ad_key_bit));
	QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	// if (ad_key_bit & ad_IT_KEY1) self.items = self.items | ad_IT_KEY1;
	if ((float)((int)ad_key_bit & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
	{
		self.set (&qfields::items, (float)((int)self->items | (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
	}
	// if (ad_key_bit & ad_IT_KEY2) self.items = self.items | ad_IT_KEY2;
	if ((float)((int)ad_key_bit & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
	{
		self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_MAINHAND_BUSY_));
	}
	// };
}

// ad/ad_settings.qc:846
void ad_toggleautoaim ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleautoaim, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_autoaim_cvar >= 1) ad_autoaim_cvar = 0.93;
	if (G->ad_autoaim_cvar >= 1.0f)
	{
		G->ad_autoaim_cvar = 0.930000007f;
		// else ad_autoaim_cvar = 1;
	}
	else
	{
		G->ad_autoaim_cvar = 1.0f;
		// cvar_set("sv_aim", ftos(ad_autoaim_cvar));
	}
	QBUILTIN(qb::ftos, G->ad_autoaim_cvar);
	QBUILTIN(qb::cvar_set, QSTR(51109, "sv_aim"), F(OFS_RETURN));
	// sprint(self, "\b[Impulse]\b Auto aim state (");
	qc::sprint(G->self.ofs (), QSTR(67258, "......... Auto aim state ("));
	// if (ad_autoaim_cvar < 1) sprint(self, "ON)\n");
	if (G->ad_autoaim_cvar < 1.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(67259, "ON)\n"));
		// };
		return;
	}
	// else sprint(self, "OFF)\n");
	qc::sprint(G->self.ofs (), QSTR(67260, "OFF)\n"));
	// };
}

// ad/ad_settings.qc:863
void ad_toggleprojsize ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleprojsize, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_playerprojsize == 1) ad_playerprojsize = 0;
	if (G->ad_playerprojsize == 1.0f)
	{
		G->ad_playerprojsize = 0.0f;
		// else ad_playerprojsize = 1;
	}
	else
	{
		G->ad_playerprojsize = 1.0f;
		// sprint(self, "\b[Impulse]\b Player proj size (");
	}
	qc::sprint(G->self.ofs (), QSTR(67261, "......... Player proj size ("));
	// if (ad_playerprojsize == 1) sprint(self, "SMALL)\n");
	if (G->ad_playerprojsize == 1.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(67262, "SMALL)\n"));
		// };
		return;
	}
	// else sprint(self, "LARGE)\n");
	qc::sprint(G->self.ofs (), QSTR(67263, "LARGE)\n"));
	// };
}

// ad/ad_settings.qc:879
void ad_togglezaware ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglezaware, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_query_configflag(ad_SVR_ZAWARE)) ad_update_configflag(ad_SVR_ZAWARE, ad_FALSE);
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f;
	if (QI(t0))
	{
		qc::ad_update_configflag(G->QVR_VRBITS0_OFFHAND_SECONDARY_, G->cVR_OffHand);
		// else ad_update_configflag(ad_SVR_ZAWARE, ad_TRUE);
	}
	else
	{
		qc::ad_update_configflag(G->QVR_VRBITS0_OFFHAND_SECONDARY_, G->TRUE_);
		// sprint(self, "\b[Impulse]\b Z Aware Monsters (");
	}
	qc::sprint(G->self.ofs (), QSTR(67264, "......... Z Aware Monsters ("));
	// if (ad_query_configflag(ad_SVR_ZAWARE)) sprint(self, "Disabled)\n");
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f;
	if (QI(t0))
	{
		qc::sprint(G->self.ofs (), QSTR(67265, "Disabled)\n"));
		// };
		return;
	}
	// else sprint(self, "Enabled)\n");
	qc::sprint(G->self.ofs (), QSTR(67266, "Enabled)\n"));
	// };
}

// ad/ad_settings.qc:895
void ad_togglepixels ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglepixels, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// sprint(self, "\b[SETTINGS]\b texture filtering (");
	qc::sprint(G->self.ofs (), QSTR(67267, ".......... texture filtering ("));
	// if (ad_pixelmode == ad_TRUE) {
	if (G->ad_pixelmode == G->TRUE_)
	{
		// ad_pixelmode = ad_FALSE;
		G->ad_pixelmode = G->cVR_OffHand;
		// stuffcmd(self, "\ngl_texturemode GL_LINEAR_MIPMAP_LINEAR\n");
		qc::stuffcmd(G->self.ofs (), QSTR(67268, "\ngl_texturemode GL_LINEAR_MIPMAP_LINEAR\n"));
		// sprint(self, "blurry)\n");
		qc::sprint(G->self.ofs (), QSTR(67269, "blurry)\n"));
		// };
		return;
	}
	// ad_pixelmode = ad_TRUE;
	G->ad_pixelmode = G->TRUE_;
	// stuffcmd(self, "\ngl_texturemode GL_NEAREST_MIPMAP_LINEAR\n");
	qc::stuffcmd(G->self.ofs (), QSTR(67270, "\ngl_texturemode GL_NEAREST_MIPMAP_LINEAR\n"));
	// sprint(self, "crispy)\n");
	qc::sprint(G->self.ofs (), QSTR(67271, "crispy)\n"));
	// };
}

// ad/ad_settings.qc:915
void ad_togglefootstep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglefootstep, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_query_configflag(ad_SVR_FOOTSTEP)) ad_update_configflag(ad_SVR_FOOTSTEP, ad_FALSE);
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f;
	if (QI(t0))
	{
		qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_SECONDARY_, G->cVR_OffHand);
		// else ad_update_configflag(ad_SVR_FOOTSTEP, ad_TRUE);
	}
	else
	{
		qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_SECONDARY_, G->TRUE_);
		// sprint(self, "\b[Impulse]\b footsteps (");
	}
	qc::sprint(G->self.ofs (), QSTR(67272, "......... footsteps ("));
	// if (ad_query_configflag(ad_SVR_FOOTSTEP)) sprint(self, "OFF)\n");
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f;
	if (QI(t0))
	{
		qc::sprint(G->self.ofs (), QSTR(67260, "OFF)\n"));
		// };
		return;
	}
	// else sprint(self, "ON)\n");
	qc::sprint(G->self.ofs (), QSTR(67259, "ON)\n"));
	// };
}

// ad/ad_settings.qc:931
void ad_toggleliquiddmg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleliquiddmg, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_query_configflag(ad_SVR_LIQDAM)) ad_update_configflag(ad_SVR_LIQDAM, ad_FALSE);
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f;
	if (QI(t0))
	{
		qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_PRIMARY_, G->cVR_OffHand);
		// else ad_update_configflag(ad_SVR_LIQDAM, ad_TRUE);
	}
	else
	{
		qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_PRIMARY_, G->TRUE_);
		// sprint(self, "\b[Impulse]\b Monster Liquid Damage (");
	}
	qc::sprint(G->self.ofs (), QSTR(67273, "......... Monster Liquid Damage ("));
	// if (ad_query_configflag(ad_SVR_LIQDAM)) sprint(self, "OFF)\n");
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f;
	if (QI(t0))
	{
		qc::sprint(G->self.ofs (), QSTR(67260, "OFF)\n"));
		// };
		return;
	}
	// else sprint(self, "ON)\n");
	qc::sprint(G->self.ofs (), QSTR(67259, "ON)\n"));
	// };
}

// ad/ad_settings.qc:947
void ad_toggleshotgunproj ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleshotgunproj, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_query_configflag(ad_SVR_SHOTGPROJ)) ad_update_configflag(ad_SVR_SHOTGPROJ, ad_FALSE);
	t0 = qc::ad_query_configflag(G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f;
	if (QI(t0))
	{
		qc::ad_update_configflag(G->SPAWNFLAG_SF_AI_BBOX_CHECK_, G->cVR_OffHand);
		// else ad_update_configflag(ad_SVR_SHOTGPROJ, ad_TRUE);
	}
	else
	{
		qc::ad_update_configflag(G->SPAWNFLAG_SF_AI_BBOX_CHECK_, G->TRUE_);
		// sprint(self, "\b[Impulse]\b Shotgun Projectiles (");
	}
	qc::sprint(G->self.ofs (), QSTR(67274, "......... Shotgun Projectiles ("));
	// if (ad_query_configflag(ad_SVR_SHOTGPROJ)) sprint(self, "OFF)\n");
	t0 = qc::ad_query_configflag(G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f;
	if (QI(t0))
	{
		qc::sprint(G->self.ofs (), QSTR(67260, "OFF)\n"));
		// };
		return;
	}
	// else sprint(self, "ON)\n");
	qc::sprint(G->self.ofs (), QSTR(67259, "ON)\n"));
	// };
}

// ad/ad_settings.qc:963
void ad_toggleshotguncase ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleshotguncase, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_query_configflag(ad_SVR_SHOTGCASE)) ad_update_configflag(ad_SVR_SHOTGCASE, ad_FALSE);
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f;
	if (QI(t0))
	{
		qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_BUSY_, G->cVR_OffHand);
		// else ad_update_configflag(ad_SVR_SHOTGCASE, ad_TRUE);
	}
	else
	{
		qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_BUSY_, G->TRUE_);
		// sprint(self, "\b[Impulse]\b Shotgun Casing (");
	}
	qc::sprint(G->self.ofs (), QSTR(67275, "......... Shotgun Casing ("));
	// if (ad_query_configflag(ad_SVR_SHOTGCASE)) sprint(self, "OFF)\n");
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f;
	if (QI(t0))
	{
		qc::sprint(G->self.ofs (), QSTR(67260, "OFF)\n"));
		// };
		return;
	}
	// else sprint(self, "ON)\n");
	qc::sprint(G->self.ofs (), QSTR(67259, "ON)\n"));
	// };
}

// ad/ad_settings.qc:979
void ad_togglenomwheelskip ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglenomwheelskip, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_query_configflag(ad_SVR_MWHEELSKIP)) ad_update_configflag(ad_SVR_MWHEELSKIP, ad_FALSE);
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f;
	if (QI(t0))
	{
		qc::ad_update_configflag(G->QVR_VRBITS0_OFFHAND_PRIMARY_, G->cVR_OffHand);
		// else ad_update_configflag(ad_SVR_MWHEELSKIP, ad_TRUE);
	}
	else
	{
		qc::ad_update_configflag(G->QVR_VRBITS0_OFFHAND_PRIMARY_, G->TRUE_);
		// sprint(self, "\b[Impulse]\b Mouse Wheel NG/SNG skip (");
	}
	qc::sprint(G->self.ofs (), QSTR(67276, "......... Mouse Wheel NG/SNG skip ("));
	// if (ad_query_configflag(ad_SVR_MWHEELSKIP)) sprint(self, "OFF)\n");
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f;
	if (QI(t0))
	{
		qc::sprint(G->self.ofs (), QSTR(67260, "OFF)\n"));
		// };
		return;
	}
	// else sprint(self, "ON)\n");
	qc::sprint(G->self.ofs (), QSTR(67259, "ON)\n"));
	// };
}

// ad/ad_settings.qc:995
void ad_toggletrackmissile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggletrackmissile, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_map_notrackondeath == ad_TRUE) ad_map_notrackondeath = ad_FALSE;
	if (G->ad_map_notrackondeath == G->TRUE_)
	{
		G->ad_map_notrackondeath = G->cVR_OffHand;
		// else ad_map_notrackondeath = ad_TRUE;
	}
	else
	{
		G->ad_map_notrackondeath = G->TRUE_;
		// sprint(self, "\b[Impulse]\b Tracking Missiles (");
	}
	qc::sprint(G->self.ofs (), QSTR(67277, "......... Tracking Missiles ("));
	// if (ad_map_notrackondeath == ad_FALSE) sprint(self, "OFF)\n");
	if (G->ad_map_notrackondeath == G->cVR_OffHand)
	{
		qc::sprint(G->self.ofs (), QSTR(67260, "OFF)\n"));
		// };
		return;
	}
	// else sprint(self, "ON)\n");
	qc::sprint(G->self.ofs (), QSTR(67259, "ON)\n"));
	// };
}

// ad/ad_settings.qc:1011
void ad_togglecoopartifacts ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglecoopartifacts, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_cooponlymode()) return;  // Coop only
	t0 = qc::ad_impulse_cooponlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// sprint(self, "\b[SETTINGS]\b COOP Drop Artifacts (");
	qc::sprint(G->self.ofs (), QSTR(67278, ".......... COOP Drop Artifacts ("));
	// if (ad_coop_artifacts == ad_TRUE) {
	if (G->ad_coop_artifacts == G->TRUE_)
	{
		// ad_coop_artifacts = ad_FALSE;
		G->ad_coop_artifacts = G->cVR_OffHand;
		// sprint(self, "OFF)\n");
		qc::sprint(G->self.ofs (), QSTR(67260, "OFF)\n"));
		// };
		return;
	}
	// ad_coop_artifacts = ad_TRUE;
	G->ad_coop_artifacts = G->TRUE_;
	// sprint(self, "ON)\n");
	qc::sprint(G->self.ofs (), QSTR(67259, "ON)\n"));
	// };
}

// ad/ad_settings.qc:1030
void ad_togglecoopweapons ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglecoopweapons, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_cooponlymode()) return;  // Coop only
	t0 = qc::ad_impulse_cooponlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// sprint(self, "\b[SETTINGS]\b COOP Weapons Respawn (");
	qc::sprint(G->self.ofs (), QSTR(67279, ".......... COOP Weapons Respawn ("));
	// if (ad_coop_weapons == ad_TRUE) {
	if (G->ad_coop_weapons == G->TRUE_)
	{
		// ad_coop_weapons = ad_FALSE;
		G->ad_coop_weapons = G->cVR_OffHand;
		// sprint(self, "ON)\n");
		qc::sprint(G->self.ofs (), QSTR(67259, "ON)\n"));
		// };
		return;
	}
	// ad_coop_weapons = ad_TRUE;
	G->ad_coop_weapons = G->TRUE_;
	// sprint(self, "OFF)\n");
	qc::sprint(G->self.ofs (), QSTR(67260, "OFF)\n"));
	// };
}

// ad/ad_settings.qc:1049
void ad_togglecoopammoboxes ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglecoopammoboxes, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_cooponlymode()) return;  // Coop only
	t0 = qc::ad_impulse_cooponlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// sprint(self, "\b[SETTINGS]\b COOP Ammo Boxes Respawn (");
	qc::sprint(G->self.ofs (), QSTR(67280, ".......... COOP Ammo Boxes Respawn ("));
	// if (ad_coop_ammoboxes == ad_TRUE) {
	if (G->ad_coop_ammoboxes == G->TRUE_)
	{
		// ad_coop_ammoboxes = ad_FALSE;
		G->ad_coop_ammoboxes = G->cVR_OffHand;
		// sprint(self, "OFF)\n");
		qc::sprint(G->self.ofs (), QSTR(67260, "OFF)\n"));
		// };
		return;
	}
	// ad_coop_ammoboxes = ad_TRUE;
	G->ad_coop_ammoboxes = G->TRUE_;
	// sprint(self, "ON)\n");
	qc::sprint(G->self.ofs (), QSTR(67259, "ON)\n"));
	// };
}

// ad/ad_settings.qc:1068
void ad_togglecoophealth ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglecoophealth, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_cooponlymode()) return;  // Coop only
	t0 = qc::ad_impulse_cooponlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// sprint(self, "\b[SETTINGS]\b COOP Health Packs Respawn (");
	qc::sprint(G->self.ofs (), QSTR(67281, ".......... COOP Health Packs Respawn ("));
	// if (ad_coop_health == ad_TRUE) {
	if (G->ad_coop_health == G->TRUE_)
	{
		// ad_coop_health = ad_FALSE;
		G->ad_coop_health = G->cVR_OffHand;
		// sprint(self, "OFF)\n");
		qc::sprint(G->self.ofs (), QSTR(67260, "OFF)\n"));
		// };
		return;
	}
	// ad_coop_health = ad_TRUE;
	G->ad_coop_health = G->TRUE_;
	// sprint(self, "ON)\n");
	qc::sprint(G->self.ofs (), QSTR(67259, "ON)\n"));
	// };
}

// ad/ad_settings.qc:1087
void ad_togglecooppowerups ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglecooppowerups, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_cooponlymode()) return;  // Coop only
	t0 = qc::ad_impulse_cooponlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// sprint(self, "\b[SETTINGS]\b COOP Powerups Respawn (");
	qc::sprint(G->self.ofs (), QSTR(67282, ".......... COOP Powerups Respawn ("));
	// if (ad_coop_powerups == ad_TRUE) {
	if (G->ad_coop_powerups == G->TRUE_)
	{
		// ad_coop_powerups = ad_FALSE;
		G->ad_coop_powerups = G->cVR_OffHand;
		// sprint(self, "OFF)\n");
		qc::sprint(G->self.ofs (), QSTR(67260, "OFF)\n"));
		// };
		return;
	}
	// ad_coop_powerups = ad_TRUE;
	G->ad_coop_powerups = G->TRUE_;
	// sprint(self, "ON)\n");
	qc::sprint(G->self.ofs (), QSTR(67259, "ON)\n"));
	// };
}

// ad/ad_settings.qc:1106
float ad_query_weathersystem ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_query_weathersystem, 1);
	// if (!ad_ext_active) return ad_FALSE;
	if (!QI(G->ad_ext_active))
	{
		return 0.0f;
	}
	// if (!ad_ext_dprain || !ad_ext_dpsnow) return ad_FALSE;
	if ((!G->ad_ext_dprain) || (!G->ad_ext_dpsnow))
	{
		return 0.0f;
	}
	// return ad_weathersys;
	return G->ad_weathersys;
}

// ad/ad_settings.qc:1117
void ad_toggleweather ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleweather, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (!ad_ext_active) {
	if (!QI(G->ad_ext_active))
	{
		// sprint(self,"\b[Impulse]\b Engine does not support weather.\n");
		qc::sprint(G->self.ofs (), QSTR(67283, "......... Engine does not support weather.\n"));
		// return;
		return;
	}
	// if (!ad_ext_dprain || !ad_ext_dpsnow) {
	if ((!G->ad_ext_dprain) || (!G->ad_ext_dpsnow))
	{
		// sprint(self,"\b[Impulse]\b Weather particles not available.\n");
		qc::sprint(G->self.ofs (), QSTR(67284, "......... Weather particles not available.\n"));
		// return;
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_weathersys == ad_TRUE) ad_weathersys = ad_FALSE;
	if (G->ad_weathersys == G->TRUE_)
	{
		G->ad_weathersys = G->cVR_OffHand;
		// else ad_weathersys = ad_TRUE;
	}
	else
	{
		G->ad_weathersys = G->TRUE_;
		// sprint(self, "\b[Impulse]\b Particle weather system (");
	}
	qc::sprint(G->self.ofs (), QSTR(67285, "......... Particle weather system ("));
	// if (ad_weathersys == ad_FALSE) sprint(self, "OFF)\n");
	if (G->ad_weathersys == G->cVR_OffHand)
	{
		qc::sprint(G->self.ofs (), QSTR(67260, "OFF)\n"));
		// else sprint(self, "ON)\n");
	}
	else
	{
		qc::sprint(G->self.ofs (), QSTR(67259, "ON)\n"));
		// if (ad_checkextension("FTE_SV_POINTPARTICLES"))
	}
	t0 = QBUILTINF(qb::ad_checkextension, QSTR(67286, "FTE_SV_POINTPARTICLES")) != 0.0f;
	if (QI(t0))
	{
		// if (ad_weathersys == ad_TRUE) stuffcmd(self, "\nr_part_rain 1\n");
		if (G->ad_weathersys == G->TRUE_)
		{
			qc::stuffcmd(G->self.ofs (), QSTR(67287, "\nr_part_rain 1\n"));
			// else stuffcmd(self, "\nr_part_rain 0\n");
			goto s454193;
		}
		qc::stuffcmd(G->self.ofs (), QSTR(67288, "\nr_part_rain 0\n"));
		// };
		return;
	}
	// if (ad_weathersys == ad_TRUE) {
	if (G->ad_weathersys == G->TRUE_)
	{
		// stuffcmd(self, "\ncl_particles_rain 1\n");
		qc::stuffcmd(G->self.ofs (), QSTR(67289, "\ncl_particles_rain 1\n"));
		// stuffcmd(self, "\ncl_particles_snow 1\n");
		qc::stuffcmd(G->self.ofs (), QSTR(67290, "\ncl_particles_snow 1\n"));
		// };
		return;
	}
	// stuffcmd(self, "\ncl_particles_rain 0\n");
	qc::stuffcmd(G->self.ofs (), QSTR(67291, "\ncl_particles_rain 0\n"));
	// stuffcmd(self, "\ncl_particles_snow 0\n");
	qc::stuffcmd(G->self.ofs (), QSTR(67292, "\ncl_particles_snow 0\n"));
	// };
s454193:
}

// ad/ad_settings.qc:1166
void ad_togglebodyremoval ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglebodyremoval, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_map_bodyfadeaway > 0) ad_map_bodyfadeaway = 0;
	if (G->ad_map_bodyfadeaway > 0.0f)
	{
		G->ad_map_bodyfadeaway = 0.0f;
		// else ad_map_bodyfadeaway = 5;
	}
	else
	{
		G->ad_map_bodyfadeaway = 5.0f;
		// sprint(self, "\b[Impulse]\b Monster body removal (");
	}
	qc::sprint(G->self.ofs (), QSTR(67293, "......... Monster body removal ("));
	// if (ad_map_bodyfadeaway > 0) sprint(self, "ON)\n");
	if (G->ad_map_bodyfadeaway > 0.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(67259, "ON)\n"));
		// };
		return;
	}
	// else sprint(self, "OFF)\n");
	qc::sprint(G->self.ofs (), QSTR(67260, "OFF)\n"));
	// };
}

// ad/ad_settings.qc:1183
void ad_togglenotargetblock ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglenotargetblock, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// ad_map_notargetblock =  1 - ad_map_notargetblock;
	G->ad_map_notargetblock = 1.0f - G->ad_map_notargetblock;
	// sprint(self, "\b[Impulse]\b notarget item block (");
	qc::sprint(G->self.ofs (), QSTR(67294, "......... notarget item block ("));
	// if (ad_map_notargetblock > 0) sprint(self, "OFF)\n");
	if (G->ad_map_notargetblock > 0.0f)
	{
		qc::sprint(G->self.ofs (), QSTR(67260, "OFF)\n"));
		// };
		return;
	}
	// else sprint(self, "ON)\n");
	qc::sprint(G->self.ofs (), QSTR(67259, "ON)\n"));
	// };
}

// ad/ad_settings.qc:1198
void ad_display_randomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_randomizer, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// ad_displaycenter_randomseed();
	qc::ad_displaycenter_randomseed();
	// };
}

// ad/ad_settings.qc:1209
void ad_display_randflags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_randflags, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// ad_displaydebug_randflags();
	qc::ad_displaydebug_randflags();
	// };
}

// ad/ad_settings.qc:1220
void ad_display_randupgrade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_randupgrade, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// ad_displaydebug_weaponupgrades();
	qc::ad_displaydebug_weaponupgrades();
	// };
}

// ad/ad_settings.qc:1231
void ad_reset_randomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_reset_randomizer, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// ad_rnd_ResetRandomSeed(ad_RND_ACTIVERESET);
	qc::ad_rnd_ResetRandomSeed(G->SPAWNFLAG_SF_SILENT_WAKEUP_);
	// };
}

// ad/ad_settings.qc:1245
void ad_togglehpmax (float ad_hpshift)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglehpmax, 1);
	float t0;
	int ad_playent;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	game::self ().set (&qfields::impulse, 0.0f);
	// if (self.ad_tog_health <= 0) self.ad_tog_health = 1;
	if (E(G->self)->ad_tog_health <= 0.0f)
	{
		game::self ().set (&qfields::ad_tog_health, 1.0f);
	}
	// sprint(self, "\b[Impulse]\b Max HP/Mega (");
	qc::sprint(G->self.ofs (), QSTR(67295, "......... Max HP/Mega ("));
	// sprint(self, ftos(ad_HEAL_PLAYMAX * self.ad_tog_health));
	QBUILTIN(qb::ftos, G->VR_SHOVE_MINSPEED_ * E(G->self)->ad_tog_health);
	qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
	// self.ad_tog_health = self.ad_tog_health - ad_hpshift;
	game::self ().set (&qfields::ad_tog_health, E(G->self)->ad_tog_health - ad_hpshift);
	// if (self.ad_tog_health <= 0) self.ad_tog_health = 1;
	if (E(G->self)->ad_tog_health <= 0.0f)
	{
		game::self ().set (&qfields::ad_tog_health, 1.0f);
	}
	// sprint(self, ") - (");
	qc::sprint(G->self.ofs (), QSTR(67296, ") - ("));
	// sprint(self, ftos(ad_HEAL_PLAYMAX * self.ad_tog_health));
	QBUILTIN(qb::ftos, G->VR_SHOVE_MINSPEED_ * E(G->self)->ad_tog_health);
	qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
	// sprint(self, ")\n");
	qc::sprint(G->self.ofs (), QSTR(62831, ")\n"));
	// ad_playent = find(world, classname, "player");
	ad_playent = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while (ad_playent) {
	for (;;)
	{
		frame.loop (1);
		if (!ad_playent) break;
		// ad_playent.ad_tog_health = self.ad_tog_health;
		Ent (ad_playent).set (&qfields::ad_tog_health, E(G->self)->ad_tog_health);
		// ad_playent.max_health = ad_HEAL_PLAYMAX * ad_playent.ad_tog_health;
		Ent (ad_playent).set (&qfields::max_health, G->VR_SHOVE_MINSPEED_ * E(ad_playent)->ad_tog_health);
		// ad_playent.ad_mega_health = ad_HEAL_MEGAMAX * ad_playent.ad_tog_health;
		Ent (ad_playent).set (&qfields::ad_mega_health, G->VR_THROW_MISSILE_SPEED_ * E(ad_playent)->ad_tog_health);
		// if (ad_playent.max_health <= 0) ad_playent.max_health = ad_HEAL_PLAYMAX;
		if (E(ad_playent)->max_health <= 0.0f)
		{
			Ent (ad_playent).set (&qfields::max_health, G->VR_SHOVE_MINSPEED_);
		}
		// if (ad_playent.ad_mega_health <= 0) ad_playent.ad_mega_health = ad_HEAL_MEGAMAX;
		if (E(ad_playent)->ad_mega_health <= 0.0f)
		{
			Ent (ad_playent).set (&qfields::ad_mega_health, G->VR_THROW_MISSILE_SPEED_);
		}
		// if (ad_playent.health > ad_playent.max_health) {
		if (E(ad_playent)->health > E(ad_playent)->max_health)
		{
			// ad_T_Damage(ad_playent, world, world, 1, ad_NOARMOR);
			qc::ad_T_Damage(ad_playent, G->world.ofs (), G->world.ofs (), 1.0f, G->VR_ATT_DAGGER_);
			// ad_playent.health = ad_playent.max_health;
			Ent (ad_playent).set (&qfields::health, E(ad_playent)->max_health);
		}
		// ad_playent = find(ad_playent, classname, "player");
		ad_playent = QBUILTINI(qb::find, ad_playent, fld::classname, QSTR(53483, "player"));
	}
	// }
	// };
}

// ad/ad_settings.qc:1292
void ad_toggleupgradeaxe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleupgradeaxe, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (self.ad_moditems & ad_IT_UPGRADE_AXE) {
	if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// dprint("\b[Impulse]\b Shadow Axe Removed\n");
		QBUILTIN(qb::dprint, QSTR(67297, "......... Shadow Axe Removed\n"));
		// self.ad_moditems = self.ad_moditems - ad_IT_UPGRADE_AXE;
		self.set (&qfields::ad_moditems, self->ad_moditems - G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// ad_update_configflag(ad_SVR_UPDAXE, ad_FALSE);
		qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->cVR_OffHand);
		// else {
		// if (self.ad_moditems & ad_IT_UPGRADE_GHOOK) {
	}
	else
	{
		if ((float)((int)self->ad_moditems & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			// dprint ("\b[Impulse]\b Removing Grapple Hook!\n");
			QBUILTIN(qb::dprint, QSTR(67298, "......... Removing Grapple Hook!\n"));
			// self.ad_moditems = self.ad_moditems - (self.ad_moditems & ad_IT_UPGRADE_GHOOK);
			t0 = self->ad_moditems - (float)((int)self->ad_moditems & (int)G->VR_HANDGUARD_MAIN_);
			self.set (&qfields::ad_moditems, t0);
			// ad_update_configflag(ad_SVR_UPDGHOOK, ad_FALSE);
			qc::ad_update_configflag(G->FL_FORCEGRABBABLE_, G->cVR_OffHand);
		}
		// dprint("\b[Impulse]\b Shadow Axe Added\n");
		QBUILTIN(qb::dprint, QSTR(67299, "......... Shadow Axe Added\n"));
		// self.ad_moditems = self.ad_moditems | ad_IT_UPGRADE_AXE;
		self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
		// ad_update_configflag(ad_SVR_UPDAXE, ad_TRUE);
		qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->TRUE_);
		// self.weapon = ad_IT_AXE;
		self.set (&qfields::weapon, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// if (self.weapon == ad_IT_AXE) ad_W_SetCurrentAmmo(self);
	}
	if (self->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		qc::ad_W_SetCurrentAmmo(G->self.ofs ());
	}
	// };
}

// ad/ad_settings.qc:1326
void ad_toggleupgradehook ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleupgradehook, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (!self.ad_hookent) ad_GrappleHook_Setup();
	if (!self->ad_hookent)
	{
		qc::ad_GrappleHook_Setup();
	}
	// if (self.ad_moditems & ad_IT_UPGRADE_GHOOK) {
	if ((float)((int)self->ad_moditems & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// if (self.ad_gh_hookstyle == ad_GNC_HOOKLINE) {
		if (self->ad_gh_hookstyle == G->cVR_OffHand)
		{
			// self.ad_gh_hookstyle = ad_GNC_HOOKBOOST;
			self.set (&qfields::ad_gh_hookstyle, G->TRUE_);
			// dprint("\b[Impulse]\b BOOST Grapple Hook Style\n");
			QBUILTIN(qb::dprint, QSTR(67300, "......... BOOST Grapple Hook Style\n"));
			// else {
			// dprint("\b[Impulse]\b Grapple Hook Removed!\n");
		}
		else
		{
			QBUILTIN(qb::dprint, QSTR(67301, "......... Grapple Hook Removed!\n"));
			// self.ad_moditems = self.ad_moditems - ad_IT_UPGRADE_GHOOK;
			self.set (&qfields::ad_moditems, self->ad_moditems - G->VR_HANDGUARD_MAIN_);
			// ad_update_configflag(ad_SVR_UPDGHOOK, ad_FALSE);
			qc::ad_update_configflag(G->FL_FORCEGRABBABLE_, G->cVR_OffHand);
			// else {
			// if (self.ad_moditems & ad_IT_UPGRADE_AXE) {
		}
	}
	else
	{
		if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
		{
			// dprint("\b[Impulse]\b Removing Shadow Axe!\n");
			QBUILTIN(qb::dprint, QSTR(67302, "......... Removing Shadow Axe!\n"));
			// self.ad_moditems = self.ad_moditems - (self.ad_moditems & ad_IT_UPGRADE_AXE);
			t0 = self->ad_moditems - (float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			self.set (&qfields::ad_moditems, t0);
			// ad_update_configflag(ad_SVR_UPDAXE, ad_FALSE);
			qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->cVR_OffHand);
		}
		// dprint("\b[Impulse]\b LINE Grapple Hook Added\n");
		QBUILTIN(qb::dprint, QSTR(67303, "......... LINE Grapple Hook Added\n"));
		// self.ad_moditems = self.ad_moditems | ad_IT_UPGRADE_GHOOK;
		self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->VR_HANDGUARD_MAIN_));
		// self.ad_gh_hookstyle = ad_GNC_HOOKLINE;
		self.set (&qfields::ad_gh_hookstyle, 0.0f);
		// ad_update_configflag(ad_SVR_UPDGHOOK, ad_TRUE);
		qc::ad_update_configflag(G->FL_FORCEGRABBABLE_, G->TRUE_);
		// self.weapon = ad_IT_AXE;
		self.set (&qfields::weapon, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// ad_GrappleHook_Display();
	}
	qc::ad_GrappleHook_Display();
	// ad_W_SetCurrentAmmo(self);
	qc::ad_W_SetCurrentAmmo(G->self.ofs ());
	// };
}

// ad/ad_settings.qc:1375
void ad_toggleupgradessg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleupgradessg, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (self.ad_moditems & ad_IT_UPGRADE_SSG) {
	if ((float)((int)self->ad_moditems & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// dprint("\b[Impulse]\b Widowmaker Shotgun Removed\n");
		QBUILTIN(qb::dprint, QSTR(67304, "......... Widowmaker Shotgun Removed\n"));
		// self.ad_moditems = self.ad_moditems - ad_IT_UPGRADE_SSG;
		self.set (&qfields::ad_moditems, self->ad_moditems - G->VR_ATT_DAGGER_);
		// else {
		// dprint("\b[Impulse]\b Widowmaker Shotgun Added\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67305, "......... Widowmaker Shotgun Added\n"));
		// self.ad_moditems = self.ad_moditems | ad_IT_UPGRADE_SSG;
		self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->VR_ATT_DAGGER_));
		// self.weapon = ad_IT_SUPER_SHOTGUN;
		self.set (&qfields::weapon, G->VR_ATT_DAGGER_);
		// ad_W_SetCurrentAmmo(self);
	}
	qc::ad_W_SetCurrentAmmo(G->self.ofs ());
	// };
}

// ad/ad_settings.qc:1399
void ad_toggleupgradelg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleupgradelg, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (self.ad_moditems & ad_IT_UPGRADE_LG) {
	if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// dprint("\b[Impulse]\b Plasma Gun Removed\n");
		QBUILTIN(qb::dprint, QSTR(67306, "......... Plasma Gun Removed\n"));
		// self.ad_moditems = self.ad_moditems - ad_IT_UPGRADE_LG;
		self.set (&qfields::ad_moditems, self->ad_moditems - G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// else {
		// dprint("\b[Impulse]\b Plasma Gun Added\n");
	}
	else
	{
		QBUILTIN(qb::dprint, QSTR(67307, "......... Plasma Gun Added\n"));
		// self.ad_moditems = self.ad_moditems | ad_IT_UPGRADE_LG;
		self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// self.weapon = ad_IT_LIGHTNING;
		self.set (&qfields::weapon, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// ad_W_SetCurrentAmmo(self);
	}
	qc::ad_W_SetCurrentAmmo(G->self.ofs ());
	// };
}

// ad/ad_settings.qc:1423
void ad_toggledevhelpers ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggledevhelpers, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_query_configflag(ad_SVR_DEVHELPER)) ad_update_configflag(ad_SVR_DEVHELPER, ad_FALSE);
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f;
	if (QI(t0))
	{
		qc::ad_update_configflag(G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_, G->cVR_OffHand);
		// else ad_update_configflag(ad_SVR_DEVHELPER, ad_TRUE);
	}
	else
	{
		qc::ad_update_configflag(G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_, G->TRUE_);
		// sprint(self, "\b[Impulse]\b Dev Helpers are (");
	}
	qc::sprint(G->self.ofs (), QSTR(67308, "......... Dev Helpers are ("));
	// if (ad_query_configflag(ad_SVR_DEVHELPER)) sprint(self, "OFF)\n");
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f;
	if (QI(t0))
	{
		qc::sprint(G->self.ofs (), QSTR(67260, "OFF)\n"));
		// };
		return;
	}
	// else sprint(self, "ON)\n");
	qc::sprint(G->self.ofs (), QSTR(67259, "ON)\n"));
	// };
}

// ad/ad_settings.qc:1441
void ad_CycleParticleDebug ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CycleParticleDebug, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// ad_part_debug = ad_part_debug + 1;
	G->ad_part_debug = G->ad_part_debug + 1.0f;
	// if (ad_part_debug > ad_PARTICLE_DEBUGMAX) ad_part_debug = 0;
	if (G->ad_part_debug > G->VR_ATT_DAGGER_)
	{
		G->ad_part_debug = 0.0f;
	}
	// sprint(self, "\b[Impulse]\b Particle debug level (");
	qc::sprint(G->self.ofs (), QSTR(67309, "......... Particle debug level ("));
	// sprint(self, ftos(ad_part_debug));
	QBUILTIN(qb::ftos, G->ad_part_debug);
	qc::sprint(G->self.ofs (), QI(F(OFS_RETURN)));
	// sprint(self, ")\n");
	qc::sprint(G->self.ofs (), QSTR(62831, ")\n"));
	// };
}

// ad/ad_settings.qc:1462
void ad_CheatCommand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheatCommand, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// dprint("\b[Impulse 9]\b Weapon Cheat Command\n");
	QBUILTIN(qb::dprint, QSTR(67310, "........... Weapon Cheat Command\n"));
	// dprint("- Use Impulse 245 to get silver/gold keys!\n");
	QBUILTIN(qb::dprint, QSTR(67311, "- Use Impulse 245 to get silver/gold keys!\n"));
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// self.ammo_rockets = 75;
	self.set (&qfields::ammo_rockets, 75.0f);
	// self.ammo_nails = 150;
	self.set (&qfields::ammo_nails, 150.0f);
	// self.ammo_shells = 150;
	self.set (&qfields::ammo_shells, 150.0f);
	// self.ammo_cells = 150;
	self.set (&qfields::ammo_cells, 150.0f);
	// self.items = self.items | ad_IT_AXE | ad_IT_SHOTGUN | ad_IT_SUPER_SHOTGUN | ad_IT_NAILGUN |
	// ad_IT_SUPER_NAILGUN | ad_IT_GRENADE_LAUNCHER | ad_IT_ROCKET_LAUNCHER | ad_IT_LIGHTNING;
	self.set (&qfields::items, (float)((int)(float)((int)(float)((int)(float)((int)(float)((int)(float)((int)(float)((int)(float)((int)self->items | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) | (int)G->TRUE_) | (int)G->VR_ATT_DAGGER_) | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) | (int)G->FL_CLIENT_) | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) | (int)G->FL_MONSTER_) | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// self.items = self.items | ad_IT_ARMOR1;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// self.weapon = ad_IT_LIGHTNING;
	self.set (&qfields::weapon, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	// ad_W_SetCurrentAmmo (self);
	qc::ad_W_SetCurrentAmmo(G->self.ofs ());
	// };
}

// ad/ad_settings.qc:1487
void ad_AirTankCheat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_AirTankCheat, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 247]\b Air Tank Cheat\n");
	QBUILTIN(qb::dprint, QSTR(67312, "............. Air Tank Cheat\n"));
	// self.ad_airtank_time = 1;
	self.set (&qfields::ad_airtank_time, 1.0f);
	// self.ad_airtank_finished = ad_POWERUP_VANIA; // Infinite
	self.set (&qfields::ad_airtank_finished, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// self.ad_moditems = self.ad_moditems | ad_IT_ARTAIRTANK;
	self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_BUSY_));
	// };
}

// ad/ad_settings.qc:1503
void ad_LavaShieldCheat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_LavaShieldCheat, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 246]\b Lava Shield Cheat\n");
	QBUILTIN(qb::dprint, QSTR(67313, "............. Lava Shield Cheat\n"));
	// self.ad_lavashield_time = 1;
	self.set (&qfields::ad_lavashield_time, 1.0f);
	// self.ad_lavashield_finished = ad_POWERUP_VANIA; // Infinite
	self.set (&qfields::ad_lavashield_finished, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// self.ad_moditems = self.ad_moditems | ad_IT_ARTLAVASHIELD;
	self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
	// };
}

// ad/ad_settings.qc:1519
void ad_BlastBeltCheat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_BlastBeltCheat, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 248]\b Blast Belt Cheat\n");
	QBUILTIN(qb::dprint, QSTR(67314, "............. Blast Belt Cheat\n"));
	// self.ad_blastbelt_time = 1;
	self.set (&qfields::ad_blastbelt_time, 1.0f);
	// self.ad_blastbelt_finished = ad_POWERUP_VANIA; // Infinite
	self.set (&qfields::ad_blastbelt_finished, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// self.ad_moditems = self.ad_moditems | ad_IT_ARTBLASTBELT;
	self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
	// };
}

// ad/ad_settings.qc:1535
void ad_JumpBootsCheat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_JumpBootsCheat, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 249]\b Endless Jump Boots Cheat\n");
	QBUILTIN(qb::dprint, QSTR(67315, "............. Endless Jump Boots Cheat\n"));
	// self.ad_jumpboots_time = 1;
	self.set (&qfields::ad_jumpboots_time, 1.0f);
	// self.ad_jumpboots_airmax = -1;   // Endless jumping
	self.set (&qfields::ad_jumpboots_airmax, -1.0f);
	// self.ad_jumpboots_height = ad_ART_JUMPHEIGHT;
	self.set (&qfields::ad_jumpboots_height, G->ad_ART_JUMPHEIGHT);
	// self.ad_jumpboots_forward = 0;
	self.set (&qfields::ad_jumpboots_forward, 0.0f);
	// self.ad_jumpboots_finished = ad_POWERUP_VANIA; // Infinite
	self.set (&qfields::ad_jumpboots_finished, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// self.ad_moditems = self.ad_moditems | ad_IT_ARTJUMPBOOTS;
	self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_));
	// };
}

// ad/ad_settings.qc:1554
void ad_SharpshooterCheat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SharpshooterCheat, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 250]\b Sharp Shooter Cheat\n");
	QBUILTIN(qb::dprint, QSTR(67316, "............. Sharp Shooter Cheat\n"));
	// self.ad_sharpshoot_time = 1;
	self.set (&qfields::ad_sharpshoot_time, 1.0f);
	// self.ad_sharpshoot_finished = time + ad_POWERUP_TIMER;
	self.set (&qfields::ad_sharpshoot_finished, G->time + G->IID_LAVA_NAILGUN_);
	// self.items = self.items | ad_IT_QUAD;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
	// self.ad_moditems = self.ad_moditems | ad_IT_ARTSHARP;
	self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_));
	// };
}

// ad/ad_settings.qc:1571
void ad_NailPiercerCheat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_NailPiercerCheat, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 251]\b Nail Piercer Cheat\n");
	QBUILTIN(qb::dprint, QSTR(67317, "............. Nail Piercer Cheat\n"));
	// self.ad_nailpiercer_time = 1;
	self.set (&qfields::ad_nailpiercer_time, 1.0f);
	// self.ad_nailpiercer_finished = time + ad_POWERUP_TIMER;
	self.set (&qfields::ad_nailpiercer_finished, G->time + G->IID_LAVA_NAILGUN_);
	// self.items = self.items | ad_IT_QUAD;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
	// self.ad_moditems = self.ad_moditems | ad_IT_ARTPIERCE;
	self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
	// };
}

// ad/ad_settings.qc:1588
void ad_EnvSuitCheat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_EnvSuitCheat, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 252]\b Environmental Suit Cheat\n");
	QBUILTIN(qb::dprint, QSTR(67318, "............. Environmental Suit Cheat\n"));
	// self.ad_rad_time = 1;
	self.set (&qfields::ad_rad_time, 1.0f);
	// self.ad_radsuit_finished = time + ad_POWERUP_TIMER;
	self.set (&qfields::ad_radsuit_finished, G->time + G->IID_LAVA_NAILGUN_);
	// self.items = self.items | ad_IT_SUIT;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_));
	// };
}

// ad/ad_settings.qc:1604
void ad_PentagramCheat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PentagramCheat, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 253]\b Pentagram of Protection Cheat\n");
	QBUILTIN(qb::dprint, QSTR(67319, "............. Pentagram of Protection Cheat\n"));
	// self.ad_invincible_time = 1;
	self.set (&qfields::ad_invincible_time, 1.0f);
	// self.ad_invincible_finished = time + ad_POWERUP_TIMER;
	self.set (&qfields::ad_invincible_finished, G->time + G->IID_LAVA_NAILGUN_);
	// self.items = self.items | ad_IT_INVULNERABILITY;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_));
	// };
}

// ad/ad_settings.qc:1620
void ad_InvisibleCheat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_InvisibleCheat, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 254]\b Ring of Shadows Cheat\n");
	QBUILTIN(qb::dprint, QSTR(67320, "............. Ring of Shadows Cheat\n"));
	// self.ad_invisible_time = 1;
	self.set (&qfields::ad_invisible_time, 1.0f);
	// self.ad_invisible_finished = time + ad_POWERUP_TIMER;
	self.set (&qfields::ad_invisible_finished, G->time + G->IID_LAVA_NAILGUN_);
	// self.items = self.items | ad_IT_INVISIBILITY;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
	// };
}

// ad/ad_settings.qc:1636
void ad_QuadDamageCheat ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_QuadDamageCheat, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 255]\b Quad Damage Cheat\n");
	QBUILTIN(qb::dprint, QSTR(67321, "............. Quad Damage Cheat\n"));
	// self.super_time = 1;
	self.set (&qfields::super_time, 1.0f);
	// self.super_damage_finished = time + ad_POWERUP_TIMER;
	self.set (&qfields::super_damage_finished, G->time + G->IID_LAVA_NAILGUN_);
	// self.items = self.items | ad_IT_QUAD;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_display_version ()
{
	float *const qg = qcvm->globals;
	qc::ad_display_version ();
	QCPP_DONEG();
}
void ad_display_playinfo ()
{
	float *const qg = qcvm->globals;
	qc::ad_display_playinfo ();
	QCPP_DONEG();
}
void ad_display_customkeys ()
{
	float *const qg = qcvm->globals;
	qc::ad_display_customkeys ();
	QCPP_DONEG();
}
void ad_CycleThroughHuds ()
{
	float *const qg = qcvm->globals;
	qc::ad_CycleThroughHuds ();
	QCPP_DONEG();
}
void ad_impulse_playeronly ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_impulse_playeronly ();
}
void ad_impulse_devonlymode ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_impulse_devonlymode ();
}
void ad_impulse_notvalid ()
{
	float *const qg = qcvm->globals;
	qc::ad_impulse_notvalid ();
	QCPP_DONEG();
}
void ad_impulse_activecameras ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_impulse_activecameras ();
}
void ad_impulse_dmcoopmode ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_impulse_dmcoopmode ();
}
void ad_impulse_cooponlymode ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_impulse_cooponlymode ();
}
void ad_impulse_skill03only ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_impulse_skill03only ();
}
void ad_ImpulseCommands ()
{
	float *const qg = qcvm->globals;
	qc::ad_ImpulseCommands ();
	QCPP_DONEG();
}
void ad_update_worldspawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_update_worldspawn (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_sycn_worldspawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_sycn_worldspawn ();
	QCPP_DONEG();
}
void ad_sync_serverflags ()
{
	float *const qg = qcvm->globals;
	qc::ad_sync_serverflags ();
	QCPP_DONEG();
}
void ad_update_configflag ()
{
	float *const qg = qcvm->globals;
	qc::ad_update_configflag (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_query_configflag ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_query_configflag (F(OFS_PARM0));
}
void ad_query_temp1flag ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_query_temp1flag (F(OFS_PARM0));
}
void ad_showbits_configflag ()
{
	float *const qg = qcvm->globals;
	qc::ad_showbits_configflag ();
	QCPP_DONEG();
}
void ad_sync_configflag ()
{
	float *const qg = qcvm->globals;
	qc::ad_sync_configflag ();
	QCPP_DONEG();
}
void ad_display_configflag ()
{
	float *const qg = qcvm->globals;
	qc::ad_display_configflag ();
	QCPP_DONEG();
}
void ad_givesigil ()
{
	float *const qg = qcvm->globals;
	qc::ad_givesigil (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_givekey ()
{
	float *const qg = qcvm->globals;
	qc::ad_givekey (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_toggleautoaim ()
{
	float *const qg = qcvm->globals;
	qc::ad_toggleautoaim ();
	QCPP_DONEG();
}
void ad_toggleprojsize ()
{
	float *const qg = qcvm->globals;
	qc::ad_toggleprojsize ();
	QCPP_DONEG();
}
void ad_togglezaware ()
{
	float *const qg = qcvm->globals;
	qc::ad_togglezaware ();
	QCPP_DONEG();
}
void ad_togglepixels ()
{
	float *const qg = qcvm->globals;
	qc::ad_togglepixels ();
	QCPP_DONEG();
}
void ad_togglefootstep ()
{
	float *const qg = qcvm->globals;
	qc::ad_togglefootstep ();
	QCPP_DONEG();
}
void ad_toggleliquiddmg ()
{
	float *const qg = qcvm->globals;
	qc::ad_toggleliquiddmg ();
	QCPP_DONEG();
}
void ad_toggleshotgunproj ()
{
	float *const qg = qcvm->globals;
	qc::ad_toggleshotgunproj ();
	QCPP_DONEG();
}
void ad_toggleshotguncase ()
{
	float *const qg = qcvm->globals;
	qc::ad_toggleshotguncase ();
	QCPP_DONEG();
}
void ad_togglenomwheelskip ()
{
	float *const qg = qcvm->globals;
	qc::ad_togglenomwheelskip ();
	QCPP_DONEG();
}
void ad_toggletrackmissile ()
{
	float *const qg = qcvm->globals;
	qc::ad_toggletrackmissile ();
	QCPP_DONEG();
}
void ad_togglecoopartifacts ()
{
	float *const qg = qcvm->globals;
	qc::ad_togglecoopartifacts ();
	QCPP_DONEG();
}
void ad_togglecoopweapons ()
{
	float *const qg = qcvm->globals;
	qc::ad_togglecoopweapons ();
	QCPP_DONEG();
}
void ad_togglecoopammoboxes ()
{
	float *const qg = qcvm->globals;
	qc::ad_togglecoopammoboxes ();
	QCPP_DONEG();
}
void ad_togglecoophealth ()
{
	float *const qg = qcvm->globals;
	qc::ad_togglecoophealth ();
	QCPP_DONEG();
}
void ad_togglecooppowerups ()
{
	float *const qg = qcvm->globals;
	qc::ad_togglecooppowerups ();
	QCPP_DONEG();
}
void ad_query_weathersystem ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_query_weathersystem ();
}
void ad_toggleweather ()
{
	float *const qg = qcvm->globals;
	qc::ad_toggleweather ();
	QCPP_DONEG();
}
void ad_togglebodyremoval ()
{
	float *const qg = qcvm->globals;
	qc::ad_togglebodyremoval ();
	QCPP_DONEG();
}
void ad_togglenotargetblock ()
{
	float *const qg = qcvm->globals;
	qc::ad_togglenotargetblock ();
	QCPP_DONEG();
}
void ad_display_randomizer ()
{
	float *const qg = qcvm->globals;
	qc::ad_display_randomizer ();
	QCPP_DONEG();
}
void ad_display_randflags ()
{
	float *const qg = qcvm->globals;
	qc::ad_display_randflags ();
	QCPP_DONEG();
}
void ad_display_randupgrade ()
{
	float *const qg = qcvm->globals;
	qc::ad_display_randupgrade ();
	QCPP_DONEG();
}
void ad_reset_randomizer ()
{
	float *const qg = qcvm->globals;
	qc::ad_reset_randomizer ();
	QCPP_DONEG();
}
void ad_togglehpmax ()
{
	float *const qg = qcvm->globals;
	qc::ad_togglehpmax (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_toggleupgradeaxe ()
{
	float *const qg = qcvm->globals;
	qc::ad_toggleupgradeaxe ();
	QCPP_DONEG();
}
void ad_toggleupgradehook ()
{
	float *const qg = qcvm->globals;
	qc::ad_toggleupgradehook ();
	QCPP_DONEG();
}
void ad_toggleupgradessg ()
{
	float *const qg = qcvm->globals;
	qc::ad_toggleupgradessg ();
	QCPP_DONEG();
}
void ad_toggleupgradelg ()
{
	float *const qg = qcvm->globals;
	qc::ad_toggleupgradelg ();
	QCPP_DONEG();
}
void ad_toggledevhelpers ()
{
	float *const qg = qcvm->globals;
	qc::ad_toggledevhelpers ();
	QCPP_DONEG();
}
void ad_CycleParticleDebug ()
{
	float *const qg = qcvm->globals;
	qc::ad_CycleParticleDebug ();
	QCPP_DONEG();
}
void ad_CheatCommand ()
{
	float *const qg = qcvm->globals;
	qc::ad_CheatCommand ();
	QCPP_DONEG();
}
void ad_AirTankCheat ()
{
	float *const qg = qcvm->globals;
	qc::ad_AirTankCheat ();
	QCPP_DONEG();
}
void ad_LavaShieldCheat ()
{
	float *const qg = qcvm->globals;
	qc::ad_LavaShieldCheat ();
	QCPP_DONEG();
}
void ad_BlastBeltCheat ()
{
	float *const qg = qcvm->globals;
	qc::ad_BlastBeltCheat ();
	QCPP_DONEG();
}
void ad_JumpBootsCheat ()
{
	float *const qg = qcvm->globals;
	qc::ad_JumpBootsCheat ();
	QCPP_DONEG();
}
void ad_SharpshooterCheat ()
{
	float *const qg = qcvm->globals;
	qc::ad_SharpshooterCheat ();
	QCPP_DONEG();
}
void ad_NailPiercerCheat ()
{
	float *const qg = qcvm->globals;
	qc::ad_NailPiercerCheat ();
	QCPP_DONEG();
}
void ad_EnvSuitCheat ()
{
	float *const qg = qcvm->globals;
	qc::ad_EnvSuitCheat ();
	QCPP_DONEG();
}
void ad_PentagramCheat ()
{
	float *const qg = qcvm->globals;
	qc::ad_PentagramCheat ();
	QCPP_DONEG();
}
void ad_InvisibleCheat ()
{
	float *const qg = qcvm->globals;
	qc::ad_InvisibleCheat ();
	QCPP_DONEG();
}
void ad_QuadDamageCheat ()
{
	float *const qg = qcvm->globals;
	qc::ad_QuadDamageCheat ();
	QCPP_DONEG();
}
} // namespace qct
