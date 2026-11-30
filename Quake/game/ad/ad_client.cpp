// ad_client.cpp -- the game code of QuakeC's ad/ad_client.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_misc.h"
#include "decls/ad_player.h"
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
constexpr int items = 58;
constexpr int ad_moditems = 3188;
constexpr int health = 48;
constexpr int ammo_shells = 54;
constexpr int ammo_nails = 55;
constexpr int ammo_rockets = 56;
constexpr int ammo_cells = 57;
constexpr int weapon = 50;
constexpr int armortype = 81;
constexpr int armorvalue = 82;
constexpr int map = 457;
constexpr int classname = 28;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int count = 527;
constexpr int owner = 95;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int flags = 76;
constexpr int ad_estate = 3338;
constexpr int ad_estate_off = 3340;
constexpr int ad_target2 = 3220;
constexpr int ad_cameratarget = 3180;
constexpr int ad_headmdl = 3242;
constexpr int takedamage = 59;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int ad_classmove = 3228;
constexpr int ad_show_hostile = 3047;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_air_finished = 3049;
constexpr int dmg = 518;
constexpr int effects = 32;
constexpr int ad_steplast = 3561;
constexpr int jump_flag = 491;
constexpr int ad_oldgravity = 3100;
constexpr int ad_steptype = 3559;
constexpr int ad_suppressCenterPrint = 3094;
constexpr int ad_ckeyhint = 3275;
constexpr int enemy = 75;
constexpr int ad_attack_finished = 3034;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int deadflag = 61;
constexpr int ad_pausetime = 3063;
constexpr int ad_randomcells = 3699;
constexpr int ad_randomshells = 3698;
constexpr int origin = 10;
constexpr int angles = 19;
constexpr int v_angle = 70;
constexpr int fixangle = 69;
constexpr int ad_bbmins = 3203;
constexpr int ad_bbmaxs = 3206;
constexpr int view_ofs = 62;
constexpr int targetname = 91;
constexpr int ad_jumpboots_onground = 3650;
constexpr int ad_onladder = 3285;
constexpr int ad_timeladder = 3288;
constexpr int velocity = 16;
constexpr int velocity_z = 18;
constexpr int gravity = 2784;
constexpr int ad_blockladder = 3286;
constexpr int deathtype = 495;
constexpr int ad_cshift_time = 3881;
constexpr int delay = 512;
constexpr int ad_angletarget = 3525;
constexpr int ad_angleblend = 3187;
constexpr int angles_z = 21;
constexpr int ad_jumptimer = 3534;
constexpr int ad_jumptouch = 3533;
constexpr int ad_jumpsquash = 3536;
constexpr int ad_nodebuginfo = 3256;
constexpr int ad_touchedsound = 3241;
constexpr int ad_swim_flag = 3048;
constexpr int button2 = 67;
constexpr int ad_jumpboots_sound = 3647;
constexpr int ad_jumpboots_airlvl = 3648;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int pos2_z = 535;
constexpr int pos1_z = 532;
constexpr int ad_pos3 = 3075;
constexpr int t_length = 500;
constexpr int finalangle = 524;
constexpr int ad_pain_finished = 3035;
constexpr int ad_dmgtime = 3097;
constexpr int movedir = 96;
constexpr int teleport_time = 80;
constexpr int button1 = 66;
constexpr int button0 = 65;
constexpr int modelindex = 0;
constexpr int frags = 49;
} // namespace fld
namespace qb
{
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int cvar = 38;
constexpr int changelevel = 48;
constexpr int spawn = 13;
constexpr int find = 17;
constexpr int findradius = 20;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int makevectors = 2;
constexpr int localcmd = 39;
constexpr int cvar_set = 49;
constexpr int setorigin = 3;
constexpr int vectoangles = 44;
constexpr int vtos = 24;
constexpr int traceline = 15;
constexpr int bprint = 21;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_client.qc:53
void ad_SetNewParms ()
{
	QCPP_ENTERF(10409, 2);
	float t0;
	// dprint("\b[CLIENT]\b SetNewParms\n");
	QBUILTIN(qb::dprint, QSTR(67842, "........ SetNewParms\n"));
	// ad_update_configflag(ad_SVR_SPAWN_BIT1, ad_FALSE);
	qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, G->cVR_OffHand);
	// ad_update_configflag(ad_SVR_SPAWN_BIT2, ad_FALSE);
	qc::ad_update_configflag(G->FL_MONSTER_, G->cVR_OffHand);
	// ad_update_configflag(ad_SVR_SPAWN_BIT3, ad_FALSE);
	qc::ad_update_configflag(G->QVR_VRBITS0_OFFHAND_RELOADING_, G->cVR_OffHand);
	// ad_fog_active = ad_FALSE;
	G->ad_fog_active = G->cVR_OffHand;
	// ad_skyfog_active = ad_FALSE;
	G->ad_skyfog_active = G->cVR_OffHand;
	// parm1 = ad_IT_SHOTGUN | ad_IT_AXE; // Default ID weapon start
	G->parm1 = 4097.0f;
	// if (ad_Client_QueryEvilmode()) parm2 = ad_HEAL_EVILMAX;
	t0 = qc::ad_Client_QueryEvilmode() != 0.0f;
	if (QI(t0))
	{
		G->parm2 = G->MG3_BASE_HEALTH_;
		// else parm2 = ad_HEAL_PLAYMAX;  // Starting Health (def=100)
	}
	else
	{
		G->parm2 = G->VR_SHOVE_MINSPEED_;
		// parm3 = 0;  parm9 = 0;   // Armourtype and value
	}
	G->parm3 = 0.0f;
	G->parm9 = 0.0f;
	// parm4 = 25; parm5 = 0;   // Ammo qty (shell/nail/rocket/cells)
	G->parm4 = 25.0f;
	G->parm5 = 0.0f;
	// parm6 = 0; parm7 = 0;
	G->parm6 = 0.0f;
	G->parm7 = 0.0f;
	// parm8 = ad_IT_SHOTGUN;    // Current selected weapon (shotgun)
	G->parm8 = G->TRUE_;
	// parm10 = 0;      // AD MOD items
	G->parm10 = 0.0f;
	// if (ad_query_configflag(ad_SVR_UPDAXE)) {
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f;
	if (QI(t0))
	{
		// parm1 = parm1 | ad_IT_AXE;
		G->parm1 = (float)((int)G->parm1 | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// parm10 = parm10 | ad_IT_UPGRADE_AXE;
		G->parm10 = (float)((int)G->parm10 | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_GHOOK);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->VR_HANDGUARD_MAIN_);
		// parm8 = ad_IT_AXE;
		G->parm8 = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	// if (ad_query_configflag(ad_SVR_UPDGHOOK)) {
	t0 = qc::ad_query_configflag(G->FL_FORCEGRABBABLE_) != 0.0f;
	if (QI(t0))
	{
		// parm1 = parm1 | ad_IT_AXE;
		G->parm1 = (float)((int)G->parm1 | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// parm10 = parm10 | ad_IT_UPGRADE_GHOOK;
		G->parm10 = (float)((int)G->parm10 | (int)G->VR_HANDGUARD_MAIN_);
		// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_AXE);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// parm8 = ad_IT_AXE;
		G->parm8 = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	// if (ad_query_configflag(ad_SVR_UPDSSG)) {
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f;
	if (QI(t0))
	{
		// parm1 = parm1 | ad_IT_SUPER_SHOTGUN;
		G->parm1 = (float)((int)G->parm1 | (int)G->VR_ATT_DAGGER_);
		// parm10 = parm10 | ad_IT_UPGRADE_SSG;
		G->parm10 = (float)((int)G->parm10 | (int)G->VR_ATT_DAGGER_);
		// parm8 = ad_IT_SUPER_SHOTGUN;
		G->parm8 = G->VR_ATT_DAGGER_;
	}
	// if (ad_query_configflag(ad_SVR_UPDLG)) {
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f;
	if (QI(t0))
	{
		// parm1 = parm1 | ad_IT_LIGHTNING;
		G->parm1 = (float)((int)G->parm1 | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// parm10 = parm10 | ad_IT_UPGRADE_LG;
		G->parm10 = (float)((int)G->parm10 | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// parm8 = ad_IT_LIGHTNING;
		G->parm8 = G->QVR_VRBITS0_OFFHAND_RELOADING_;
	}
	// if (ad_Client_QueryEvilmode()) {
	t0 = qc::ad_Client_QueryEvilmode() != 0.0f;
	if (QI(t0))
	{
		// parm1 = parm1 | ad_IT_AXE;
		G->parm1 = (float)((int)G->parm1 | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// parm10 = parm10 | ad_IT_UPGRADE_AXE;
		G->parm10 = (float)((int)G->parm10 | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_GHOOK);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->VR_HANDGUARD_MAIN_);
		// parm8 = ad_IT_AXE;
		G->parm8 = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
		// else if (world.ad_no_axestart == ad_TRUE) {
	}
	else if (E(G->world)->ad_no_axestart == G->TRUE_)
	{
		// parm1 = parm8 = 0;
		G->parm8 = 0.0f;
		G->parm1 = 0.0f;
	}
	// if (ad_mapvar_cvar) dprint("\b[CLIENT]\b LIVE Map Variables Detected\n");
	if (G->ad_mapvar_cvar != 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67843, "........ LIVE Map Variables Detected\n"));
		// };
		QCPP_LEAVE(); return;
	}
	// dprint("\b[CLIENT]\b RESETTING Map Variables\n");
	QBUILTIN(qb::dprint, QSTR(67844, "........ RESETTING Map Variables\n"));
	// parm11 = parm12 = parm13 = parm14 = parm15 = parm16 = 0;
	G->parm16 = 0.0f;
	G->parm15 = 0.0f;
	G->parm14 = 0.0f;
	G->parm13 = 0.0f;
	G->parm12 = 0.0f;
	G->parm11 = 0.0f;
	// ad_mapvar_reset();
	qc::ad_mapvar_reset();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:129
void ad_SetChangeParms ()
{
	QCPP_ENTERF(10410, 2);
	float t0;
	// dprint("\n\b[CLIENT]\b SetChangeParms\n");
	QBUILTIN(qb::dprint, QSTR(67845, "\n........ SetChangeParms\n"));
	// if (self.health < 1) { ad_SetNewParms (); return; }
	if (E(G->self)->health < 1.0f)
	{
		qc::ad_SetNewParms();
		QCPP_LEAVE(); return;
	}
	// self.items = self.items - (self.items & ad_IT_ITEMRESET);
	t0 = E(G->self)->items - (float)((int)E(G->self)->items & (int)G->ad_SVR_HIGHFLAG);
	QSETF(G->self, fld::items, 488489, t0);
	// parm1 = self.items;
	G->parm1 = E(G->self)->items;
	// self.ad_moditems = self.ad_moditems - (self.ad_moditems & ad_IT_MODRESET);
	t0 = E(G->self)->ad_moditems - (float)((int)E(G->self)->ad_moditems & (int)G->ad_IT_MODRESET);
	QSETF(G->self, fld::ad_moditems, 488496, t0);
	// parm10 = self.ad_moditems;
	G->parm10 = E(G->self)->ad_moditems;
	// dprint("\b[CLIENT]\b MOD weapons ("); dprint(ftos(parm10)); dprint(")\n");
	QBUILTIN(qb::dprint, QSTR(67846, "........ MOD weapons ("));
	QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->parm10));
	QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	// ad_Client_CheckMaxHP(self, ad_TRUE);
	qc::ad_Client_CheckMaxHP(G->self, G->TRUE_);
	// parm2 = self.health;
	G->parm2 = E(G->self)->health;
	// parm3 = self.armorvalue;
	G->parm3 = E(G->self)->armorvalue;
	// parm9 = self.armortype * 100;
	G->parm9 = E(G->self)->armortype * 100.0f;
	// if (self.ammo_shells < ad_DEF_SHELLS) parm4 = ad_DEF_SHELLS;
	if (E(G->self)->ammo_shells < G->IID_ROCKETS_)
	{
		G->parm4 = G->IID_ROCKETS_;
		// else parm4 = self.ammo_shells;
	}
	else
	{
		G->parm4 = E(G->self)->ammo_shells;
		// parm5 = self.ammo_nails;
	}
	G->parm5 = E(G->self)->ammo_nails;
	// parm6 = self.ammo_rockets;
	G->parm6 = E(G->self)->ammo_rockets;
	// parm7 = self.ammo_cells;
	G->parm7 = E(G->self)->ammo_cells;
	// if (self.items & ad_NO_WEAPONS) parm8 = 0;
	if ((float)((int)E(G->self)->items & (int)G->ad_NO_WEAPONS) != 0.0f)
	{
		G->parm8 = 0.0f;
		// else parm8 = self.weapon;
	}
	else
	{
		G->parm8 = E(G->self)->weapon;
		// dprint("\b[CLIENT]\b SAVING Map Variables\n");
	}
	QBUILTIN(qb::dprint, QSTR(67847, "........ SAVING Map Variables\n"));
	// parm11 = ad_mapvar[0]; parm12 = ad_mapvar[1]; parm13 = ad_mapvar[2];
	G->parm11 = G->ad_mapvar[0];
	G->parm12 = G->ad_mapvar[1];
	G->parm13 = G->ad_mapvar[2];
	// parm14 = ad_mapvar[3]; parm15 = ad_mapvar[4]; parm16 = ad_mapvar[5];
	G->parm14 = G->ad_mapvar[3];
	G->parm15 = G->ad_mapvar[4];
	G->parm16 = G->ad_mapvar[5];
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:170
void ad_DecodeWorldParms ()
{
	QCPP_ENTERF(10411, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float ad_parm_items, t0;
	// ad_parm_items = parm1;
	ad_parm_items = G->parm1;
	// dprint("\b[CLIENT]\b Decode Worldspawn Inv Parms\n");
	QBUILTIN(qb::dprint, QSTR(67848, "........ Decode Worldspawn Inv Parms\n"));
	// if (world.ad_no_axestart) dprint("\b[CLIENT]\b No Axe start detected\n");
	if (E(G->world)->ad_no_axestart != 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67849, "........ No Axe start detected\n"));
	}
	// if (world.ad_give_weapons) {
	if (E(G->world)->ad_give_weapons != 0.0f)
	{
		// dprint("\b[CLIENT]\b Weapon Give ( ");
		QBUILTIN(qb::dprint, QSTR(67850, "........ Weapon Give ( "));
		// if (world.ad_give_weapons & ad_IT_SHOTGUN) dprint("SG ");
		if ((float)((int)E(G->world)->ad_give_weapons & (int)G->TRUE_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67851, "SG "));
		}
		// if (world.ad_give_weapons & ad_IT_SUPER_SHOTGUN) dprint("SSG ");
		if ((float)((int)E(G->world)->ad_give_weapons & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67852, "SSG "));
		}
		// if (world.ad_give_weapons & ad_IT_NAILGUN) dprint("NG ");
		if ((float)((int)E(G->world)->ad_give_weapons & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67853, "NG "));
		}
		// if (world.ad_give_weapons & ad_IT_SUPER_NAILGUN) dprint("SNG ");
		if ((float)((int)E(G->world)->ad_give_weapons & (int)G->FL_CLIENT_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67854, "SNG "));
		}
		// if (world.ad_give_weapons & ad_IT_GRENADE_LAUNCHER) dprint("GL ");
		if ((float)((int)E(G->world)->ad_give_weapons & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67855, "GL "));
		}
		// if (world.ad_give_weapons & ad_IT_ROCKET_LAUNCHER) dprint("RL ");
		if ((float)((int)E(G->world)->ad_give_weapons & (int)G->FL_MONSTER_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67856, "RL "));
		}
		// if (world.ad_give_weapons & ad_IT_LIGHTNING) dprint("LG ");
		if ((float)((int)E(G->world)->ad_give_weapons & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67857, "LG "));
		}
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (world.ad_take_weapons) {
	if (E(G->world)->ad_take_weapons != 0.0f)
	{
		// dprint("\b[CLIENT]\b Weapon Take ( ");
		QBUILTIN(qb::dprint, QSTR(67858, "........ Weapon Take ( "));
		// if (world.ad_take_weapons & ad_IT_SHOTGUN) dprint("SG ");
		if ((float)((int)E(G->world)->ad_take_weapons & (int)G->TRUE_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67851, "SG "));
		}
		// if (world.ad_take_weapons & ad_IT_SUPER_SHOTGUN) dprint("SSG ");
		if ((float)((int)E(G->world)->ad_take_weapons & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67852, "SSG "));
		}
		// if (world.ad_take_weapons & ad_IT_NAILGUN) dprint("NG ");
		if ((float)((int)E(G->world)->ad_take_weapons & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67853, "NG "));
		}
		// if (world.ad_take_weapons & ad_IT_SUPER_NAILGUN) dprint("SNG ");
		if ((float)((int)E(G->world)->ad_take_weapons & (int)G->FL_CLIENT_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67854, "SNG "));
		}
		// if (world.ad_take_weapons & ad_IT_GRENADE_LAUNCHER) dprint("GL ");
		if ((float)((int)E(G->world)->ad_take_weapons & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67855, "GL "));
		}
		// if (world.ad_take_weapons & ad_IT_ROCKET_LAUNCHER) dprint("RL ");
		if ((float)((int)E(G->world)->ad_take_weapons & (int)G->FL_MONSTER_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67856, "RL "));
		}
		// if (world.ad_take_weapons & ad_IT_LIGHTNING) dprint("LG ");
		if ((float)((int)E(G->world)->ad_take_weapons & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			QBUILTIN(qb::dprint, QSTR(67857, "LG "));
		}
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (world.ad_no_axestart == ad_TRUE && ad_Client_QueryEvilmode() == ad_FALSE) {
	t0 = E(G->world)->ad_no_axestart == G->TRUE_;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::ad_Client_QueryEvilmode();
		t1 = F(OFS_RETURN) == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// ad_parm_items = ad_parm_items - (ad_parm_items & ad_NO_WEAPONS);
		ad_parm_items = ad_parm_items - (float)((int)ad_parm_items & (int)G->ad_NO_WEAPONS);
		// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_AXE);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_SSG);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->VR_ATT_DAGGER_);
		// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_LG);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_GHOOK);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->VR_HANDGUARD_MAIN_);
		// else {
		// if (world.ad_give_weapons) {
	}
	else
	{
		if (E(G->world)->ad_give_weapons != 0.0f)
		{
			// ad_parm_items = ad_parm_items | (world.ad_give_weapons & ad_ALL_WEAPONS);
			ad_parm_items = (float)((int)ad_parm_items | (int)(float)((int)E(G->world)->ad_give_weapons & (int)G->ad_SVR_RUNEFLAG));
		}
		// if (world.ad_take_weapons > 0) {
		if (E(G->world)->ad_take_weapons > 0.0f)
		{
			// if (world.ad_take_weapons & ad_IT_SHOTGUN && ad_parm_items & ad_IT_SHOTGUN)
			t0 = (float)((int)E(G->world)->ad_take_weapons & (int)G->TRUE_);
			if (t0 && (float)((int)ad_parm_items & (int)G->TRUE_))
			{
				// ad_parm_items = ad_parm_items - ad_IT_SHOTGUN;
				ad_parm_items = ad_parm_items - G->TRUE_;
			}
			// if (world.ad_take_weapons & ad_IT_SUPER_SHOTGUN && ad_parm_items & ad_IT_SUPER_SHOTGUN) {
			t0 = (float)((int)E(G->world)->ad_take_weapons & (int)G->VR_ATT_DAGGER_);
			if (t0 && (float)((int)ad_parm_items & (int)G->VR_ATT_DAGGER_))
			{
				// ad_parm_items = ad_parm_items - ad_IT_SUPER_SHOTGUN;
				ad_parm_items = ad_parm_items - G->VR_ATT_DAGGER_;
				// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_SSG);
				G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->VR_ATT_DAGGER_);
			}
			// if (world.ad_take_weapons & ad_IT_NAILGUN && ad_parm_items & ad_IT_NAILGUN)
			t0 = (float)((int)E(G->world)->ad_take_weapons & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			if (t0 && (float)((int)ad_parm_items & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
			{
				// ad_parm_items = ad_parm_items - ad_IT_NAILGUN;
				ad_parm_items = ad_parm_items - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			}
			// if (world.ad_take_weapons & ad_IT_SUPER_NAILGUN && ad_parm_items & ad_IT_SUPER_NAILGUN)
			t0 = (float)((int)E(G->world)->ad_take_weapons & (int)G->FL_CLIENT_);
			if (t0 && (float)((int)ad_parm_items & (int)G->FL_CLIENT_))
			{
				// ad_parm_items = ad_parm_items - ad_IT_SUPER_NAILGUN;
				ad_parm_items = ad_parm_items - G->FL_CLIENT_;
			}
			// if (world.ad_take_weapons & ad_IT_GRENADE_LAUNCHER && ad_parm_items & ad_IT_GRENADE_LAUNCHER)
			t0 = (float)((int)E(G->world)->ad_take_weapons & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			if (t0 && (float)((int)ad_parm_items & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))
			{
				// ad_parm_items = ad_parm_items - ad_IT_GRENADE_LAUNCHER;
				ad_parm_items = ad_parm_items - G->QVR_VRBITS0_MAINHAND_PREVGRABBING_;
			}
			// if (world.ad_take_weapons & ad_IT_ROCKET_LAUNCHER && ad_parm_items & ad_IT_ROCKET_LAUNCHER)
			t0 = (float)((int)E(G->world)->ad_take_weapons & (int)G->FL_MONSTER_);
			if (t0 && (float)((int)ad_parm_items & (int)G->FL_MONSTER_))
			{
				// ad_parm_items = ad_parm_items - ad_IT_ROCKET_LAUNCHER;
				ad_parm_items = ad_parm_items - G->FL_MONSTER_;
			}
			// if (world.ad_take_weapons & ad_IT_LIGHTNING && ad_parm_items & ad_IT_LIGHTNING) {
			t0 = (float)((int)E(G->world)->ad_take_weapons & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
			t1 = (float)((int)ad_parm_items & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
			if (t0 && t1)
			{
				// ad_parm_items = ad_parm_items - ad_IT_LIGHTNING;
				ad_parm_items = ad_parm_items - G->QVR_VRBITS0_OFFHAND_RELOADING_;
				// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_LG);
				G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
			}
			// parm1 = ad_parm_items;
		}
	}
	G->parm1 = ad_parm_items;
	// if (ad_Client_QueryEvilmode() == ad_FALSE) {
	F(OFS_RETURN) = qc::ad_Client_QueryEvilmode();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		// if (world.ad_reset_health > 0 && world.ad_reset_health <= ad_HEAL_PLAYMAX) {
		if (E(G->world)->ad_reset_health > 0.0f && E(G->world)->ad_reset_health <= G->VR_SHOVE_MINSPEED_)
		{
			// dprint("\b[CLIENT]\b Reset Health ("); dprint(ftos(parm2)); dprint(") To (");
			QBUILTIN(qb::dprint, QSTR(67859, "........ Reset Health ("));
			QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->parm2));
			QBUILTIN(qb::dprint, QSTR(67860, ") To ("));
			// parm2 = world.ad_reset_health;
			G->parm2 = E(G->world)->ad_reset_health;
			// dprint(ftos(parm2)); dprint(")\n");
			QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->parm2));
			QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
			// else if (world.max_health > 0 && parm2 < world.max_health) {
		}
		else
		{
			if (E(G->world)->max_health > 0.0f && G->parm2 < E(G->world)->max_health)
			{
				// dprint("\b[CLIENT]\b Min Health ("); dprint(ftos(parm2)); dprint(") To (");
				QBUILTIN(qb::dprint, QSTR(67861, "........ Min Health ("));
				QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->parm2));
				QBUILTIN(qb::dprint, QSTR(67860, ") To ("));
				// if (parm2 < world.max_health) parm2 = world.max_health;
				if (G->parm2 < E(G->world)->max_health)
				{
					G->parm2 = E(G->world)->max_health;
				}
				// dprint(ftos(parm2)); dprint(")\n");
				QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->parm2));
				QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
			}
			// if (parm2 > self.max_health && self.max_health > 0) {
		}
		if (G->parm2 > E(G->self)->max_health && E(G->self)->max_health > 0.0f)
		{
			// dprint("\b[CLIENT]\b Max Health ("); dprint(ftos(parm2)); dprint(") To (");
			QBUILTIN(qb::dprint, QSTR(67862, "........ Max Health ("));
			QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->parm2));
			QBUILTIN(qb::dprint, QSTR(67860, ") To ("));
			// parm2 = self.max_health;
			G->parm2 = E(G->self)->max_health;
			// dprint(ftos(parm2)); dprint(")\n");
			QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->parm2));
			QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		}
		// if (world.ammo_shells || (world.currentammo && parm4 > 0)) {
	}
	t0 = E(G->world)->ammo_shells;
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = E(G->world)->currentammo;
		t1 = t1 && (G->parm4 > 0.0f);
	}
	if (t0 || t1)
	{
		// dprint("\b[CLIENT]\b Ammo Shells ("); dprint(ftos(parm4)); dprint(") To (");
		QBUILTIN(qb::dprint, QSTR(67863, "........ Ammo Shells ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->parm4));
		QBUILTIN(qb::dprint, QSTR(67860, ") To ("));
		// if (world.currentammo) parm4 = world.ammo_shells;
		if (E(G->world)->currentammo != 0.0f)
		{
			G->parm4 = E(G->world)->ammo_shells;
			// else if (parm4 < world.ammo_shells) parm4 = world.ammo_shells;
		}
		else if (G->parm4 < E(G->world)->ammo_shells)
		{
			G->parm4 = E(G->world)->ammo_shells;
		}
		// if (parm4 > ad_AMMO_MAXSHELLS) parm4 = ad_AMMO_MAXSHELLS;
		if (G->parm4 > G->MAX_CHARMER_DISTANCE_)
		{
			G->parm4 = G->MAX_CHARMER_DISTANCE_;
			// else if (parm4 < 0) parm4 = 0;
		}
		else if (G->parm4 < 0.0f)
		{
			G->parm4 = 0.0f;
		}
		// dprint(ftos(parm4)); dprint(")\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->parm4));
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (world.ammo_nails || (world.currentammo && parm5 > 0)) {
	t0 = E(G->world)->ammo_nails;
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = E(G->world)->currentammo;
		t1 = t1 && (G->parm5 > 0.0f);
	}
	if (t0 || t1)
	{
		// dprint("\b[CLIENT]\b Ammo Spikes ("); dprint(ftos(parm5)); dprint(") To (");
		QBUILTIN(qb::dprint, QSTR(67864, "........ Ammo Spikes ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->parm5));
		QBUILTIN(qb::dprint, QSTR(67860, ") To ("));
		// if (world.currentammo) parm5 = world.ammo_nails;
		if (E(G->world)->currentammo != 0.0f)
		{
			G->parm5 = E(G->world)->ammo_nails;
			// else if (parm5 < world.ammo_nails) parm5 = world.ammo_nails;
		}
		else if (G->parm5 < E(G->world)->ammo_nails)
		{
			G->parm5 = E(G->world)->ammo_nails;
		}
		// if (parm5 > ad_AMMO_MAXNAILS) parm5 = ad_AMMO_MAXNAILS;
		if (G->parm5 > G->MAX_CHARMER_DISTANCE_)
		{
			G->parm5 = G->MAX_CHARMER_DISTANCE_;
			// else if (parm5 < 0) parm5 = 0;
		}
		else if (G->parm5 < 0.0f)
		{
			G->parm5 = 0.0f;
		}
		// dprint(ftos(parm5)); dprint(")\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->parm5));
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (world.ammo_rockets || (world.currentammo && parm6 > 0)) {
	t0 = E(G->world)->ammo_rockets;
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = E(G->world)->currentammo;
		t1 = t1 && (G->parm6 > 0.0f);
	}
	if (t0 || t1)
	{
		// dprint("\b[CLIENT]\b Ammo Rockets ("); dprint(ftos(parm6)); dprint(") To (");
		QBUILTIN(qb::dprint, QSTR(67865, "........ Ammo Rockets ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->parm6));
		QBUILTIN(qb::dprint, QSTR(67860, ") To ("));
		// if (world.currentammo) parm6 = world.ammo_rockets;
		if (E(G->world)->currentammo != 0.0f)
		{
			G->parm6 = E(G->world)->ammo_rockets;
			// else if (parm6 < world.ammo_rockets) parm6 = world.ammo_rockets;
		}
		else if (G->parm6 < E(G->world)->ammo_rockets)
		{
			G->parm6 = E(G->world)->ammo_rockets;
		}
		// if (parm6 > ad_AMMO_MAXROCKETS) parm6 = ad_AMMO_MAXROCKETS;
		if (G->parm6 > G->VR_SHOVE_MINSPEED_)
		{
			G->parm6 = G->VR_SHOVE_MINSPEED_;
			// else if (parm6 < 0) parm6 = 0;
		}
		else if (G->parm6 < 0.0f)
		{
			G->parm6 = 0.0f;
		}
		// dprint(ftos(parm6)); dprint(")\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->parm6));
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (world.ammo_cells || (world.currentammo && parm7 > 0)) {
	t0 = E(G->world)->ammo_cells;
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = E(G->world)->currentammo;
		t1 = t1 && (G->parm7 > 0.0f);
	}
	if (t0 || t1)
	{
		// dprint("\b[CLIENT]\b Ammo Cells ("); dprint(ftos(parm7)); dprint(") To (");
		QBUILTIN(qb::dprint, QSTR(67866, "........ Ammo Cells ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->parm7));
		QBUILTIN(qb::dprint, QSTR(67860, ") To ("));
		// if (world.currentammo) parm7 = world.ammo_cells;
		if (E(G->world)->currentammo != 0.0f)
		{
			G->parm7 = E(G->world)->ammo_cells;
			// else if (parm7 < world.ammo_cells) parm7 = world.ammo_cells;
		}
		else if (G->parm7 < E(G->world)->ammo_cells)
		{
			G->parm7 = E(G->world)->ammo_cells;
		}
		// if (parm7 > ad_AMMO_MAXROCKETS) parm7 = ad_AMMO_MAXROCKETS;
		if (G->parm7 > G->VR_SHOVE_MINSPEED_)
		{
			G->parm7 = G->VR_SHOVE_MINSPEED_;
			// else if (parm7 < 0) parm7 = 0;
		}
		else if (G->parm7 < 0.0f)
		{
			G->parm7 = 0.0f;
		}
		// dprint(ftos(parm7)); dprint(")\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->parm7));
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (world.armortype > 0) {
	if (E(G->world)->armortype > 0.0f)
	{
		// parm1 = parm1 - (parm1 & (ad_IT_ARMOR1 | ad_IT_ARMOR2 | ad_IT_ARMOR3));
		G->parm1 = G->parm1 - (float)((int)G->parm1 & (int)57344.0f);
		// if (world.armorvalue > 0) parm3 = world.armorvalue;
		if (E(G->world)->armorvalue > 0.0f)
		{
			G->parm3 = E(G->world)->armorvalue;
		}
		// if (world.armortype == 1) {
		if (E(G->world)->armortype == 1.0f)
		{
			// parm1 = parm1 | ad_IT_ARMOR1;
			G->parm1 = (float)((int)G->parm1 | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
			// parm9 = ad_ARMOR_GRN_TYPE * 100;
			G->parm9 = 30.0000019f;
			// if (!world.armorvalue || parm3 > ad_ARMOR_GRN_VALUE) parm3 = ad_ARMOR_GRN_VALUE;
			if ((!E(G->world)->armorvalue) || (G->parm3 > G->VR_SHOVE_MINSPEED_))
			{
				G->parm3 = G->VR_SHOVE_MINSPEED_;
			}
			// dprint("\b[CLIENT]\b Green Armor ("); dprint(ftos(parm3)); dprint(")\n");
			QBUILTIN(qb::dprint, QSTR(67868, "........ Green Armor ("));
			QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->parm3));
			QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (world.armortype == 2) {
		if (E(G->world)->armortype == 2.0f)
		{
			// parm1 = parm1 | ad_IT_ARMOR2;
			G->parm1 = (float)((int)G->parm1 | (int)G->QVR_VRBITS0_HANDSTRACKED_);
			// parm9 = ad_ARMOR_YEL_TYPE * 100;
			G->parm9 = 60.0000038f;
			// if (!world.armorvalue || parm3 > ad_ARMOR_YEL_VALUE) parm3 = ad_ARMOR_YEL_VALUE;
			if ((!E(G->world)->armorvalue) || (G->parm3 > G->MIN_CHARMER_DISTANCE_))
			{
				G->parm3 = G->MIN_CHARMER_DISTANCE_;
			}
			// dprint("\b[CLIENT]\b Yellow Armor ("); dprint(ftos(parm3)); dprint(")\n");
			QBUILTIN(qb::dprint, QSTR(67869, "........ Yellow Armor ("));
			QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->parm3));
			QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (world.armortype == 3) {
		if (E(G->world)->armortype == 3.0f)
		{
			// parm1 = parm1 | ad_IT_ARMOR3;
			G->parm1 = (float)((int)G->parm1 | (int)G->FL_FORCEGRABBABLE_);
			// parm9 = ad_ARMOR_RED_TYPE * 100;
			G->parm9 = 80.0f;
			// if (!world.armorvalue || parm3 > ad_ARMOR_RED_VALUE) parm3 = ad_ARMOR_RED_VALUE;
			if ((!E(G->world)->armorvalue) || (G->parm3 > G->MAX_CHARMER_DISTANCE_))
			{
				G->parm3 = G->MAX_CHARMER_DISTANCE_;
			}
			// dprint("\b[CLIENT]\b Red Armor ("); dprint(ftos(parm3)); dprint(")\n");
			QBUILTIN(qb::dprint, QSTR(67870, "........ Red Armor ("));
			QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->parm3));
			QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else parm3 = 0;
		G->parm3 = 0.0f;
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:346
void ad_SyncModInventory ()
{
	QCPP_ENTERF(10412, 1);
	// if (ad_Client_QueryEvilmode() == ad_FALSE) {
	F(OFS_RETURN) = qc::ad_Client_QueryEvilmode();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		// if (world.ad_upgrade_axe < 0) {
		if (E(G->world)->ad_upgrade_axe < 0.0f)
		{
			// dprint("\b[MODINV]\b Worldspawn removing Axe Upgrade\n");
			QBUILTIN(qb::dprint, QSTR(67871, "........ Worldspawn removing Axe Upgrade\n"));
			// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_AXE);
			G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			// ad_update_configflag(ad_SVR_UPDAXE, ad_FALSE);
			qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->cVR_OffHand);
			// else if (world.ad_upgrade_axe > 0) {
		}
		else if (E(G->world)->ad_upgrade_axe > 0.0f)
		{
			// dprint("\b[MODINV]\b Worldspawn adding Axe Upgrade\n");
			QBUILTIN(qb::dprint, QSTR(67872, "........ Worldspawn adding Axe Upgrade\n"));
			// parm10 = parm10 | ad_IT_UPGRADE_AXE;
			G->parm10 = (float)((int)G->parm10 | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			// parm1 = parm1 | ad_IT_AXE;
			G->parm1 = (float)((int)G->parm1 | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			// ad_update_configflag(ad_SVR_UPDAXE, ad_TRUE);
			qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->TRUE_);
			// if (parm10 & ad_IT_UPGRADE_GHOOK) {
			if ((float)((int)G->parm10 & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
			{
				// dprint ("\b[MODINV]\b Removing Grapple Hook!\n");
				QBUILTIN(qb::dprint, QSTR(67873, "........ Removing Grapple Hook!\n"));
				// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_GHOOK);
				G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->VR_HANDGUARD_MAIN_);
				// ad_update_configflag(ad_SVR_UPDGHOOK, ad_FALSE);
				qc::ad_update_configflag(G->FL_FORCEGRABBABLE_, G->cVR_OffHand);
			}
			// else if (parm10 & ad_IT_UPGRADE_AXE) {
		}
		else if ((float)((int)G->parm10 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
		{
			// dprint("\b[MODINV]\b Inventory adding Axe Upgrade\n");
			QBUILTIN(qb::dprint, QSTR(67874, "........ Inventory adding Axe Upgrade\n"));
			// ad_update_configflag(ad_SVR_UPDAXE, ad_TRUE);
			qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->TRUE_);
		}
		// if (ad_Client_QueryEvilmode() == ad_FALSE) {
	}
	F(OFS_RETURN) = qc::ad_Client_QueryEvilmode();
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		// if (world.ad_upgrade_ghook < 0) {
		if (E(G->world)->ad_upgrade_ghook < 0.0f)
		{
			// dprint("\b[MODINV]\b Worldspawn removing Grapple Hook\n");
			QBUILTIN(qb::dprint, QSTR(67875, "........ Worldspawn removing Grapple Hook\n"));
			// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_GHOOK);
			G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->VR_HANDGUARD_MAIN_);
			// ad_update_configflag(ad_SVR_UPDGHOOK, ad_FALSE);
			qc::ad_update_configflag(G->FL_FORCEGRABBABLE_, G->cVR_OffHand);
			// else if (world.ad_upgrade_ghook > 0) {
		}
		else if (E(G->world)->ad_upgrade_ghook > 0.0f)
		{
			// dprint("\b[MODINV]\b Worldspawn adding Grapple Hook\n");
			QBUILTIN(qb::dprint, QSTR(67876, "........ Worldspawn adding Grapple Hook\n"));
			// parm10 = parm10 | ad_IT_UPGRADE_GHOOK;
			G->parm10 = (float)((int)G->parm10 | (int)G->VR_HANDGUARD_MAIN_);
			// parm1 = parm1 | ad_IT_AXE;
			G->parm1 = (float)((int)G->parm1 | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			// ad_update_configflag(ad_SVR_UPDGHOOK, ad_TRUE);
			qc::ad_update_configflag(G->FL_FORCEGRABBABLE_, G->TRUE_);
			// if (parm10 & ad_IT_UPGRADE_AXE) {
			if ((float)((int)G->parm10 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
			{
				// dprint ("\b[MODINV]\b Removing Shadow Axe!\n");
				QBUILTIN(qb::dprint, QSTR(67877, "........ Removing Shadow Axe!\n"));
				// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_AXE);
				G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
				// ad_update_configflag(ad_SVR_UPDAXE, ad_FALSE);
				qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->cVR_OffHand);
			}
			// else if (parm10 & ad_IT_UPGRADE_GHOOK) {
		}
		else if ((float)((int)G->parm10 & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			// dprint("\b[MODINV]\b Inventory adding Grapple Hook\n");
			QBUILTIN(qb::dprint, QSTR(67878, "........ Inventory adding Grapple Hook\n"));
			// ad_update_configflag(ad_SVR_UPDGHOOK, ad_TRUE);
			qc::ad_update_configflag(G->FL_FORCEGRABBABLE_, G->TRUE_);
		}
		// if (world.ad_upgrade_ssg < 0) {
	}
	if (E(G->world)->ad_upgrade_ssg < 0.0f)
	{
		// dprint("\b[MODINV]\b Worldspawn removing SSG Upgrade\n");
		QBUILTIN(qb::dprint, QSTR(67879, "........ Worldspawn removing SSG Upgrade\n"));
		// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_SSG);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->VR_ATT_DAGGER_);
		// ad_update_configflag(ad_SVR_UPDSSG, ad_FALSE);
		qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_, G->cVR_OffHand);
		// else if (world.ad_upgrade_ssg > 0) {
	}
	else if (E(G->world)->ad_upgrade_ssg > 0.0f)
	{
		// dprint("\b[MODINV]\b Worldspawn adding SSG Upgrade\n");
		QBUILTIN(qb::dprint, QSTR(67880, "........ Worldspawn adding SSG Upgrade\n"));
		// parm10 = parm10 | ad_IT_UPGRADE_SSG;
		G->parm10 = (float)((int)G->parm10 | (int)G->VR_ATT_DAGGER_);
		// parm1 = parm1 | ad_IT_SUPER_SHOTGUN;
		G->parm1 = (float)((int)G->parm1 | (int)G->VR_ATT_DAGGER_);
		// ad_update_configflag(ad_SVR_UPDSSG, ad_TRUE);
		qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_, G->TRUE_);
		// else if (parm10 & ad_IT_UPGRADE_SSG) {
	}
	else if ((float)((int)G->parm10 & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// dprint("\b[MODINV]\b Inventory adding SSG Upgrade\n");
		QBUILTIN(qb::dprint, QSTR(67881, "........ Inventory adding SSG Upgrade\n"));
		// ad_update_configflag(ad_SVR_UPDSSG, ad_TRUE);
		qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_, G->TRUE_);
	}
	// if (world.ad_no_sgprojectile > 0)
	if (E(G->world)->ad_no_sgprojectile > 0.0f)
	{
		// ad_update_configflag(ad_SVR_SHOTGPROJ, ad_TRUE);
		qc::ad_update_configflag(G->SPAWNFLAG_SF_AI_BBOX_CHECK_, G->TRUE_);
	}
	// if (world.ad_no_sgcasing > 0)
	if (E(G->world)->ad_no_sgcasing > 0.0f)
	{
		// ad_update_configflag(ad_SVR_SHOTGCASE, ad_TRUE);
		qc::ad_update_configflag(G->QVR_VRBITS0_MAINHAND_BUSY_, G->TRUE_);
	}
	// if (world.ad_upgrade_lg < 0) {
	if (E(G->world)->ad_upgrade_lg < 0.0f)
	{
		// dprint("\b[MODINV]\b Worldspawn removing LG Upgrade\n");
		QBUILTIN(qb::dprint, QSTR(67882, "........ Worldspawn removing LG Upgrade\n"));
		// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_LG);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// ad_update_configflag(ad_SVR_UPDLG, ad_FALSE);
		qc::ad_update_configflag(G->QVR_VRBITS0_HANDSTRACKED_, G->cVR_OffHand);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (world.ad_upgrade_lg > 0) {
	if (E(G->world)->ad_upgrade_lg > 0.0f)
	{
		// dprint("\b[MODINV]\b Worldspawn adding LG Upgrade\n");
		QBUILTIN(qb::dprint, QSTR(67883, "........ Worldspawn adding LG Upgrade\n"));
		// parm10 = parm10 | ad_IT_UPGRADE_LG;
		G->parm10 = (float)((int)G->parm10 | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// parm1 = parm1 | ad_IT_LIGHTNING;
		G->parm1 = (float)((int)G->parm1 | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// ad_update_configflag(ad_SVR_UPDLG, ad_TRUE);
		qc::ad_update_configflag(G->QVR_VRBITS0_HANDSTRACKED_, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (parm10 & ad_IT_UPGRADE_LG) {
	if ((float)((int)G->parm10 & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// dprint("\b[MODINV]\b Inventory adding LG Upgrade\n");
		QBUILTIN(qb::dprint, QSTR(67884, "........ Inventory adding LG Upgrade\n"));
		// ad_update_configflag(ad_SVR_UPDLG, ad_TRUE);
		qc::ad_update_configflag(G->QVR_VRBITS0_HANDSTRACKED_, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:466
void ad_DecodeLevelParms ()
{
	QCPP_ENTERF(10413, 2);
	// dprint("\b[CLIENT]\b Decode (Level) Parms\n");
	QBUILTIN(qb::dprint, QSTR(67885, "........ Decode (Level) Parms\n"));
	// ad_mapvar_cvar = ad_TRUE;
	G->ad_mapvar_cvar = G->TRUE_;
	// if (serverflags & ad_SVR_RUNE_ALL) {
	if ((float)((int)G->serverflags & (int)G->VR_GRAB_AMMO_POUCH_) != 0.0f)
	{
		// if (world.model == "maps/start.bsp") ad_SetNewParms ();
		if (QCPP_SEQ(E(G->world)->model, QSTR(53881, "maps/start.bsp")))
		{
			qc::ad_SetNewParms();
		}
		// ad_Client_SyncPrevEvilmode();
	}
	qc::ad_Client_SyncPrevEvilmode();
	// ad_DecodeWorldParms();  // Decode worldspawn client inv updates
	qc::ad_DecodeWorldParms();
	// ad_sync_serverflags();  // update/sync serverflags to worldspawn
	qc::ad_sync_serverflags();
	// ad_SyncModInventory();  // update/sync mod inventory items
	qc::ad_SyncModInventory();
	// self.items = parm1;
	QSETF(G->self, fld::items, 489199, G->parm1);
	// self.health = parm2;
	QSETF(G->self, fld::health, 489201, G->parm2);
	// ad_Client_CheckMaxHP(self, ad_FALSE);
	qc::ad_Client_CheckMaxHP(G->self, G->cVR_OffHand);
	// self.ammo_shells = parm4;
	QSETF(G->self, fld::ammo_shells, 489206, G->parm4);
	// self.ammo_nails = parm5;
	QSETF(G->self, fld::ammo_nails, 489208, G->parm5);
	// self.ammo_rockets = parm6;
	QSETF(G->self, fld::ammo_rockets, 489210, G->parm6);
	// self.ammo_cells = parm7;
	QSETF(G->self, fld::ammo_cells, 489212, G->parm7);
	// if (self.items & ad_NO_WEAPONS) self.weapon = 0;
	if ((float)((int)E(G->self)->items & (int)G->ad_NO_WEAPONS) != 0.0f)
	{
		QSETF(G->self, fld::weapon, 489218, 0.0f);
		// else self.weapon = parm8;
	}
	else
	{
		QSETF(G->self, fld::weapon, 489221, G->parm8);
		// self.armortype = parm9 * 0.01;
	}
	QSETF(G->self, fld::armortype, 489224, G->parm9 * 0.00999999978f);
	// self.armorvalue = parm3;
	QSETF(G->self, fld::armorvalue, 489226, G->parm3);
	// self.ad_moditems = parm10;
	QSETF(G->self, fld::ad_moditems, 489228, G->parm10);
	// ad_Client_CheckEvilInv(self);
	qc::ad_Client_CheckEvilInv(G->self);
	// dprint("\b[CLIENT]\b Reading Map Variables\n");
	QBUILTIN(qb::dprint, QSTR(67886, "........ Reading Map Variables\n"));
	// ad_mapvar[0] = parm11; ad_mapvar[1] = parm12; ad_mapvar[2] = parm13;
	G->ad_mapvar[0] = G->parm11;
	G->ad_mapvar[1] = G->parm12;
	G->ad_mapvar[2] = G->parm13;
	// ad_mapvar[3] = parm14; ad_mapvar[4] = parm15; ad_mapvar[5] = parm16;
	G->ad_mapvar[3] = G->parm14;
	G->ad_mapvar[4] = G->parm15;
	G->ad_mapvar[5] = G->parm16;
	// if (ad_CheckZeroVector(world.ad_mapvar_update) == ad_FALSE)
	F(OFS_RETURN) = qc::ad_CheckZeroVector(E(G->world)->ad_mapvar_update);
	if (F(OFS_RETURN) == G->cVR_OffHand)
	{
		// ad_mapvar_range(world.ad_mapvar_update);
		qc::ad_mapvar_range(E(G->world)->ad_mapvar_update);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:520
void ad_GotoNextMap ()
{
	QCPP_ENTERF(10414, 2);
	bool t0;
	// if (cvar("samelevel")) changelevel (mapname);
	t0 = QBUILTINF(qb::cvar, QSTR(51098, "samelevel")) != 0.0f;
	if (t0)
	{
		QBUILTIN(qb::changelevel, G->mapname);
		// };
		QCPP_LEAVE(); return;
	}
	// else changelevel (ad_nextmap);
	QBUILTIN(qb::changelevel, G->ad_nextmap);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:533
void ad_NextLevel ()
{
	QCPP_ENTERF(10415, 2);
	float t0;
	int ad_o;
	// if (mapname == "start") {
	if (QCPP_SEQ(G->mapname, QSTR(54065, "start")))
	{
		// if (!cvar("registered")) mapname = "e1m1";
		t0 = QBUILTINF(qb::cvar, QSTR(51097, "registered"));
		if (!QI(t0))
		{
			G->mapname = QSTR(56156, "e1m1");
			// else if (ad_query_configflag(ad_SVR_RUNE_KEY1) == ad_FALSE) {
		}
		else
		{
			F(OFS_RETURN) = qc::ad_query_configflag(G->TRUE_);
			if (F(OFS_RETURN) == G->cVR_OffHand)
			{
				// mapname = "e1m1";
				G->mapname = QSTR(56156, "e1m1");
				// ad_update_configflag(ad_SVR_RUNE_KEY1, ad_TRUE);
				qc::ad_update_configflag(G->TRUE_, G->TRUE_);
				// else if (ad_query_configflag(ad_SVR_RUNE_KEY2) == ad_FALSE) {
			}
			else
			{
				F(OFS_RETURN) = qc::ad_query_configflag(G->VR_ATT_DAGGER_);
				if (F(OFS_RETURN) == G->cVR_OffHand)
				{
					// mapname = "e2m1";
					G->mapname = QSTR(56556, "e2m1");
					// ad_update_configflag(ad_SVR_RUNE_KEY1, ad_TRUE);
					qc::ad_update_configflag(G->TRUE_, G->TRUE_);
					// else if (ad_query_configflag(ad_SVR_RUNE_KEY3) == ad_FALSE) {
				}
				else
				{
					F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
					if (F(OFS_RETURN) == G->cVR_OffHand)
					{
						// mapname = "e3m1";
						G->mapname = QSTR(56557, "e3m1");
						// ad_update_configflag(ad_SVR_RUNE_KEY1, ad_TRUE);
						qc::ad_update_configflag(G->TRUE_, G->TRUE_);
						// else if (ad_query_configflag(ad_SVR_RUNE_KEY4) == ad_FALSE) {
					}
					else
					{
						F(OFS_RETURN) = qc::ad_query_configflag(G->FL_CLIENT_);
						if (F(OFS_RETURN) == G->cVR_OffHand)
						{
							// mapname = "e4m1";
							G->mapname = QSTR(56558, "e4m1");
							// ad_update_configflag(ad_SVR_RUNE_KEY1, ad_FALSE);
							qc::ad_update_configflag(G->TRUE_, G->cVR_OffHand);
							// ad_update_configflag(ad_SVR_RUNE_KEY2, ad_FALSE);
							qc::ad_update_configflag(G->VR_ATT_DAGGER_, G->cVR_OffHand);
							// ad_update_configflag(ad_SVR_RUNE_KEY3, ad_FALSE);
							qc::ad_update_configflag(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->cVR_OffHand);
						}
						// ad_o = spawn();
					}
				}
			}
		}
		ad_o = QBUILTINI(qb::spawn);
		// ad_o.map = mapname;
		QSETI(ad_o, fld::map, 489308, G->mapname);
		// else {
		// ad_o = find(world, classname, "trigger_changelevel");
	}
	else
	{
		ad_o = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55380, "trigger_changelevel"));
		// if (!ad_o) {
		if (!ad_o)
		{
			// mapname = "start";
			G->mapname = QSTR(54065, "start");
			// ad_o = spawn();
			ad_o = QBUILTINI(qb::spawn);
			// ad_o.map = mapname;
			QSETI(ad_o, fld::map, 489320, G->mapname);
		}
		// ad_nextmap = ad_o.map;
	}
	G->ad_nextmap = E(ad_o)->map;
	// ad_gameover = ad_TRUE;
	G->ad_gameover = G->TRUE_;
	// if (ad_o.nextthink < time) {
	if (E(ad_o)->nextthink < G->time)
	{
		// ad_o.think = ad_trigger_changelevel_finish;
		QSETI(ad_o, fld::think, 489327, G->ad_trigger_changelevel_finish);
		// ad_o.nextthink = time + 0.1;
		QSETF(ad_o, fld::nextthink, 489330, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:587
void ad_CheckRules ()
{
	QCPP_ENTERF(10416, 2);
	float ad_timelimit, ad_fraglimit, t0;
	// if (deathmatch == 0) return; // Playing SP?
	if (G->deathmatch == 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_gameover) return;   // someone else quit the game already
	if (G->ad_gameover != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_timelimit = cvar("timelimit") * 60;
	ad_timelimit = QBUILTINF(qb::cvar, QSTR(51116, "timelimit")) * 60.0f;
	// ad_fraglimit = cvar("fraglimit");
	ad_fraglimit = QBUILTINF(qb::cvar, QSTR(51093, "fraglimit"));
	// if (ad_timelimit && time >= ad_timelimit) ad_NextLevel();
	if (ad_timelimit && (G->time >= ad_timelimit))
	{
		qc::ad_NextLevel();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_fraglimit && self.frags >= ad_fraglimit) ad_NextLevel();
	t0 = ad_fraglimit != 0.0f;
	if (QI(t0))
	{
		t0 = E(G->self)->frags >= ad_fraglimit;
	}
	if (ad_fraglimit && t0)
	{
		qc::ad_NextLevel();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:602
void ad_SetupSpawnCoopLocations ()
{
	QCPP_ENTERF(10417, 4);
	int ad_cooploc, ad_prevloc;
	// ad_cooploc = find (world, classname, "info_player_coop");
	ad_cooploc = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55342, "info_player_coop"));
	// ad_prevloc = world;
	ad_prevloc = G->world;
	// if (ad_cooploc) {
	if (ad_cooploc)
	{
		// while(ad_cooploc) {
		for (;;)
		{
			QCPP_LOOP(1);
			if (!ad_cooploc) break;
			// if (!ad_prevloc) {
			if (!ad_prevloc)
			{
				// ad_coop_ent = ad_cooploc;
				G->ad_coop_ent = ad_cooploc;
				// ad_coop_ent.count = 0;
				QSETF(G->ad_coop_ent, fld::count, 489369, 0.0f);
				// else ad_prevloc.owner = ad_cooploc;
			}
			else
			{
				QSETI(ad_prevloc, fld::owner, 489372, ad_cooploc);
				// ad_prevloc = ad_cooploc;
			}
			ad_prevloc = ad_cooploc;
			// ad_coop_ent.count = ad_coop_ent.count + 1;
			QSETF(G->ad_coop_ent, fld::count, 489377, E(G->ad_coop_ent)->count + 1.0f);
			// ad_cooploc = find(ad_cooploc, classname, "info_player_coop");
			ad_cooploc = QBUILTINI(qb::find, ad_cooploc, fld::classname, QSTR(55342, "info_player_coop"));
		}
		// }
		// ad_prevloc.owner = ad_coop_ent;
		QSETI(ad_prevloc, fld::owner, 489385, G->ad_coop_ent);
		// dprint("\b[COOP]\b Spawn locations found (");
		QBUILTIN(qb::dprint, QSTR(67887, "...... Spawn locations found ("));
		// dprint(ftos(ad_coop_ent.count)); dprint(")\n");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->ad_coop_ent)->count));
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		// };
		QCPP_LEAVE(); return;
	}
	// dprint("\b[COOP]\b Spawn locations Missing!\n");
	QBUILTIN(qb::dprint, QSTR(67888, "...... Spawn locations Missing!\n"));
	// ad_coop_ent = find (world, classname, "info_player_start");
	G->ad_coop_ent = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56503, "info_player_start"));
	// if (!ad_coop_ent) ad_coop_ent = ad_client_ent;
	if (!G->ad_coop_ent)
	{
		G->ad_coop_ent = G->ad_client_ent;
	}
	// ad_coop_ent.owner = ad_coop_ent;
	QSETI(G->ad_coop_ent, fld::owner, 489405, G->ad_coop_ent);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:645
int ad_SelectSpawnPoint ()
{
	QCPP_ENTERF(10418, 1);
	float ad_pcount, ad_start2, ad_runeactive, t0, t1;
	int ad_spot, ad_thing;
	// if (!ad_lastspawn) ad_lastspawn = find (world, classname, "info_player_start");
	if (!G->ad_lastspawn)
	{
		G->ad_lastspawn = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56503, "info_player_start"));
	}
	// if (ad_developer > 0 && coop == 0 && deathmatch == 0) {
	t0 = (G->ad_developer > 0.0f) && (G->coop == 0.0f);
	if (t0 && (G->deathmatch == 0.0f))
	{
		// ad_spot = find( world, classname, "info_player_startdev");
		ad_spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(67889, "info_player_startdev"));
		// if (ad_spot) {
		if (ad_spot)
		{
			// dprint ("\b[CLIENT_SPAWN]\b Developer only start!\n");
			QBUILTIN(qb::dprint, QSTR(67890, ".............. Developer only start!\n"));
			// return ad_spot;
			return QRET(ad_spot);
		}
		// if (coop > 0) {
	}
	if (G->coop > 0.0f)
	{
		// if (!ad_coop_ent) return ad_lastspawn;
		if (!G->ad_coop_ent)
		{
			return QRET(G->ad_lastspawn);
		}
		// else if (ad_coop_ent.ad_classtype == ad_CT_SPAWNSP) return ad_lastspawn;
		if (E(G->ad_coop_ent)->ad_classtype == G->VR_SHOVE_MINSPEED_)
		{
			return QRET(G->ad_lastspawn);
		}
		// if (ad_lastspawn.ad_classtype == ad_CT_SPAWNSP) ad_lastspawn = ad_coop_ent;
		if (E(G->ad_lastspawn)->ad_classtype == G->VR_SHOVE_MINSPEED_)
		{
			G->ad_lastspawn = G->ad_coop_ent;
		}
		// ad_lastspawn = ad_lastspawn.owner;
		G->ad_lastspawn = E(G->ad_lastspawn)->owner;
		// if (ad_lastspawn.ad_estate & ad_ESTATE_BLOCK) {
		if ((float)((int)E(G->ad_lastspawn)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
		{
			// ad_pcount = ad_coop_ent.count;
			ad_pcount = E(G->ad_coop_ent)->count;
			// while(ad_pcount > 0) {
			for (;;)
			{
				QCPP_LOOP(2);
				if (!(ad_pcount > 0.0f)) break;
				// ad_lastspawn = ad_lastspawn.owner;
				G->ad_lastspawn = E(G->ad_lastspawn)->owner;
				// if (ad_lastspawn.ad_estate == ad_ESTATE_ON) ad_pcount = -1;
				if (E(G->ad_lastspawn)->ad_estate == G->TRUE_)
				{
					ad_pcount = -1.0f;
					// else ad_pcount = ad_pcount - 1;
					continue;
				}
				ad_pcount = ad_pcount - 1.0f;
			}
			// }
		}
		// if (ad_lastspawn.ad_estate & ad_ESTATE_BLOCK) {
		if ((float)((int)E(G->ad_lastspawn)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
		{
			// ad_lastspawn = find (world, classname, "info_player_start");
			G->ad_lastspawn = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56503, "info_player_start"));
		}
		// return ad_lastspawn;
		return QRET(G->ad_lastspawn);
	}
	// else if (deathmatch > 0) {
	if (G->deathmatch > 0.0f)
	{
		// ad_spot = ad_lastspawn;
		ad_spot = G->ad_lastspawn;
		// ad_spot = find(ad_spot, classname, "info_player_deathmatch");
s489470:
		QCPP_LOOP(4);
		ad_spot = QBUILTINI(qb::find, ad_spot, fld::classname, QSTR(56544, "info_player_deathmatch"));
		// if (ad_spot == world) ad_spot = find (world, classname, "info_player_start");
		if (ad_spot == G->world)
		{
			ad_spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56503, "info_player_start"));
		}
		// if (ad_spot != world) {
		if (!(ad_spot != G->world)) goto s489470;
		// if (ad_spot == ad_lastspawn) return ad_lastspawn;
		if (ad_spot == G->ad_lastspawn)
		{
			return QRET(G->ad_lastspawn);
		}
		// ad_pcount = 0;
		ad_pcount = 0.0f;
		// ad_thing = findradius(ad_spot.origin, 32);
		ad_thing = QBUILTINI(qb::findradius, E(ad_spot)->origin, 32.0f);
		// while(ad_thing) {
		for (;;)
		{
			QCPP_LOOP(1);
			if (!ad_thing) break;
			// if (ad_thing.flags & ad_FL_CLIENT) ad_pcount = ad_pcount + 1;
			if ((float)((int)E(ad_thing)->flags & (int)G->FL_CLIENT_) != 0.0f)
			{
				ad_pcount = ad_pcount + 1.0f;
			}
			// ad_thing = ad_thing.chain;
			ad_thing = E(ad_thing)->chain;
		}
		// }
		// if (ad_pcount == 0) {
		if (!(ad_pcount == 0.0f)) goto s489470;
		// ad_lastspawn = ad_spot;
		G->ad_lastspawn = ad_spot;
		// return ad_spot;
		return QRET(ad_spot);
	}
	// if (ad_query_configflag(ad_SVR_SPAWN_BIT1) > 0) ad_start2 = 1;
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) > 0.0f;
	if (QI(t0))
	{
		ad_start2 = 1.0f;
		// else ad_start2 = 0;
	}
	else
	{
		ad_start2 = 0.0f;
		// if (ad_query_configflag(ad_SVR_SPAWN_BIT2) > 0) ad_start2 = ad_start2 + 2;
	}
	t0 = qc::ad_query_configflag(G->FL_MONSTER_) > 0.0f;
	if (QI(t0))
	{
		ad_start2 = ad_start2 + 2.0f;
	}
	// if (ad_query_configflag(ad_SVR_SPAWN_BIT3) > 0) ad_start2 = ad_start2 + 4;
	t0 = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADING_) > 0.0f;
	if (QI(t0))
	{
		ad_start2 = ad_start2 + 4.0f;
	}
	// if (ad_start2 > 0) dprint("\b[CLIENT]\b Unique Info_Player_Start2 Active\n");
	if (ad_start2 > 0.0f)
	{
		QBUILTIN(qb::dprint, QSTR(67891, "........ Unique Info_Player_Start2 Active\n"));
	}
	// ad_runeactive = ad_query_configflag(ad_SVR_RUNE_ALL);
	ad_runeactive = qc::ad_query_configflag(G->VR_GRAB_AMMO_POUCH_);
	// if ( ad_runeactive > 0 || ad_start2 > 0 ) {
	t1 = ad_start2 > 0.0f;
	if ((ad_runeactive > 0.0f) || t1)
	{
		// ad_spot = find (world, classname, "info_player_start2");
		ad_spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56550, "info_player_start2"));
		// while (ad_spot) {
		for (;;)
		{
			QCPP_LOOP(1);
			if (!ad_spot) break;
			// if (ad_runeactive > 0 && ad_spot.ad_startspawn2 == 0)
			t0 = ad_runeactive > 0.0f;
			if (QI(t0))
			{
				t1 = E(ad_spot)->ad_startspawn2 == 0.0f;
			}
			if (t0 && t1)
			{
				// return ad_spot;
				return QRET(ad_spot);
			}
			// else if (ad_spot.ad_startspawn2 == ad_start2)
			if (E(ad_spot)->ad_startspawn2 == ad_start2)
			{
				// return ad_spot;
				return QRET(ad_spot);
			}
			// ad_spot = find(ad_spot, classname, "info_player_start2");
			ad_spot = QBUILTINI(qb::find, ad_spot, fld::classname, QSTR(56550, "info_player_start2"));
		}
		// }
	}
	// ad_spot = find (world, classname, "info_player_start");
	ad_spot = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56503, "info_player_start"));
	// if (!ad_spot) dprint ("\b[CLIENT_SPAWN]\b missing info_player_start!\n");
	if (!ad_spot)
	{
		QBUILTIN(qb::dprint, QSTR(67892, ".............. missing info_player_start!\n"));
	}
	// return ad_spot;
	return QRET(ad_spot);
}

// ad/ad_client.qc:748
void ad_PutClientInServer ()
{
	QCPP_ENTERF(10419, 2);
	int ad_spot, t0;
	// dprint("\b[CLIENT]\b PutClientInServer\n");
	QBUILTIN(qb::dprint, QSTR(67893, "........ PutClientInServer\n"));
	// ad_client_ent = self;
	G->ad_client_ent = G->self;
	// self.classname = "player";
	QSETI(G->self, fld::classname, 489568, QSTR(53483, "player"));
	// self.ad_classtype = ad_CT_PLAYER;
	QSETF(G->self, fld::ad_classtype, 489570, G->AID_PLASMA_);
	// self.ad_classgroup = ad_CG_PLAYERS;
	QSETF(G->self, fld::ad_classgroup, 489572, G->MG3_BASE_HEALTH_);
	// self.flags = ad_FL_CLIENT;
	QSETF(G->self, fld::flags, 489574, G->FL_CLIENT_);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 489576, G->TRUE_);
	// self.ad_estate_off = ad_SUB_Null;
	QSETI(G->self, fld::ad_estate_off, 489578, G->ad_SUB_Null);
	// ad_intermission_running = ad_cinematic_running = 0;
	G->ad_cinematic_running = 0.0f;
	G->ad_intermission_running = 0.0f;
	// if (ad_Client_QueryEvilmode()) ad_Client_SetupEvilmode();
	t0 = QI(qc::ad_Client_QueryEvilmode() != 0.0f);
	if (t0)
	{
		qc::ad_Client_SetupEvilmode();
		// else ad_Client_ResetEvilmode(-1);
	}
	else
	{
		qc::ad_Client_ResetEvilmode(-1.0f);
		// ad_SetupSpawnCoopLocations();
	}
	qc::ad_SetupSpawnCoopLocations();
	// ad_SetupIntermissionCamera();
	qc::ad_SetupIntermissionCamera();
	// ad_spot = ad_SelectSpawnPoint ();
	ad_spot = qc::ad_SelectSpawnPoint();
	// if (ad_spot.target) self.ad_target2 = ad_spot.target;
	if (E(ad_spot)->target)
	{
		QSETI(G->self, fld::ad_target2, 489596, E(ad_spot)->target);
		// else self.ad_target2 = "";
	}
	else
	{
		QSETI(G->self, fld::ad_target2, 489599, QSTR(53425, ""));
		// if (ad_spot.ad_cameratarget) self.ad_cameratarget = ad_spot.ad_cameratarget;
	}
	if (E(ad_spot)->ad_cameratarget)
	{
		QSETI(G->self, fld::ad_cameratarget, 489604, E(ad_spot)->ad_cameratarget);
	}
	// self.ad_headmdl = ad_MODEL_PLAYER_HEAD;
	QSETI(G->self, fld::ad_headmdl, 489606, G->ad_MODEL_PLAYER_HEAD);
	// self.takedamage = ad_DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 489608, G->VR_ATT_DAGGER_);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 489610, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_WALK;
	QSETF(G->self, fld::movetype, 489612, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 489614, G->TRUE_);
	// self.ad_show_hostile = 0;
	QSETF(G->self, fld::ad_show_hostile, 489616, 0.0f);
	// self.ad_gibhealth = -40;
	QSETF(G->self, fld::ad_gibhealth, 489618, -40.0f);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 489620, 0.0f);
	// self.ad_air_finished = time + ad_WATER_AIR;
	QSETF(G->self, fld::ad_air_finished, 489623, G->time + G->IID_EMPATHY_SHIELDS_);
	// self.dmg = ad_WATER_DAMAGE;
	QSETF(G->self, fld::dmg, 489625, G->VR_ATT_DAGGER_);
	// self.effects = 0;
	QSETF(G->self, fld::effects, 489627, 0.0f);
	// self.ad_steplast = 1;
	QSETF(G->self, fld::ad_steplast, 489629, 1.0f);
	// self.jump_flag = 0;
	QSETF(G->self, fld::jump_flag, 489631, 0.0f);
	// self.ad_oldgravity = 0;    // Reset gravity effects
	QSETF(G->self, fld::ad_oldgravity, 489633, 0.0f);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;  // Standard feet sounds
	QSETF(G->self, fld::ad_steptype, 489635, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_suppressCenterPrint = ad_FALSE; // No centerprint active
	QSETF(G->self, fld::ad_suppressCenterPrint, 489637, 0.0f);
	// if (world.ad_ckeyhint == ad_TRUE) self.ad_ckeyhint = ad_TRUE;
	if (E(G->world)->ad_ckeyhint == G->TRUE_)
	{
		QSETF(G->self, fld::ad_ckeyhint, 489642, G->TRUE_);
	}
	// ad_ResetPowerSystem(self,0,ad_FALSE);  // Remove powerup effects (not vania)
	qc::ad_ResetPowerSystem(G->self, 0.0f, G->cVR_OffHand);
	// ad_ResetDebuffSystem(self);   // Reset/initialize debuff system
	qc::ad_ResetDebuffSystem(G->self);
	// self.enemy = world;
	QSETI(G->self, fld::enemy, 489650, G->world);
	// ad_DecodeLevelParms ();
	qc::ad_DecodeLevelParms();
	// if (ad_Client_QueryEvilmode()) self.weapon = ad_IT_AXE;
	t0 = QI(qc::ad_Client_QueryEvilmode() != 0.0f);
	if (t0)
	{
		QSETF(G->self, fld::weapon, 489656, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// else self.weapon = ad_W_BestWeapon (self); // Pick best weapon from inventory
	}
	else
	{
		F(OFS_RETURN) = qc::ad_W_BestWeapon(G->self);
		QSETF(G->self, fld::weapon, 489661, F(OFS_RETURN));
		// ad_W_SetCurrentAmmo (self);   // Update hud icons and v_model
	}
	qc::ad_W_SetCurrentAmmo(G->self);
	// self.ad_attack_finished = time;
	QSETF(G->self, fld::ad_attack_finished, 489665, G->time);
	// self.ad_th_pain = ad_player_pain;
	QSETI(G->self, fld::ad_th_pain, 489667, G->ad_player_pain);
	// self.ad_th_die = ad_player_death;
	QSETI(G->self, fld::ad_th_die, 489669, G->ad_player_death);
	// self.deadflag = ad_DEAD_NO;   // The player is alive!
	QSETF(G->self, fld::deadflag, 489671, 0.0f);
	// self.ad_pausetime = 0;     // make sure player has 0 velocity when spawning
	QSETF(G->self, fld::ad_pausetime, 489673, 0.0f);
	// ad_update_hud_totals(ad_HUD_MONSTERS); // Make screen total is correct
	qc::ad_update_hud_totals(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_update_hud_totals(ad_HUD_SECRETS);  // Update monsters and secrets
	qc::ad_update_hud_totals(G->VR_ATT_DAGGER_);
	// self.ad_randomshells = self.ad_randomcells = 0;
	QSETF(G->self, fld::ad_randomcells, 489679, 0.0f);
	QSETF(G->self, fld::ad_randomshells, 489681, 0.0f);
	// self.origin = ad_spot.origin + '0 0 1';
	QSETV3(G->self, fld::origin, 489685, E(ad_spot)->origin + glm::vec3(0.0f, 0.0f, 1.0f));
	// if (ad_spot.mangle) self.angles = ad_spot.mangle;
	if (!qvnot(E(ad_spot)->mangle))
	{
		QSETV3(G->self, fld::angles, 489691, E(ad_spot)->mangle);
		// else self.angles = ad_spot.angles;
	}
	else
	{
		QSETV3(G->self, fld::angles, 489695, E(ad_spot)->angles);
		// self.v_angle = self.angles;
	}
	QSETV3(G->self, fld::v_angle, 489698, E(G->self)->angles);
	// self.fixangle = ad_TRUE;    // turn this way immediately
	QSETF(G->self, fld::fixangle, 489700, G->TRUE_);
	// setmodel (self, ad_MODEL_PLAYER_EYES);
	QBUILTIN(qb::setmodel, G->self, G->ad_MODEL_PLAYER_EYES);
	// ad_modelindex_eyes = self.modelindex;
	G->ad_modelindex_eyes = E(G->self)->modelindex;
	// setmodel (self, ad_MODEL_PLAYER);
	QBUILTIN(qb::setmodel, G->self, G->ad_MODEL_PLAYER);
	// ad_modelindex_player = self.modelindex;
	G->ad_modelindex_player = E(G->self)->modelindex;
	// self.ad_bbmins = ad_VEC_HULLSHORT_MIN; // -16 -16 -24, 16 16 32
	QSETV3(G->self, fld::ad_bbmins, 489710, G->VEC_HULL_MIN_);
	// self.ad_bbmaxs = ad_VEC_HULLSHORT_MAX;
	QSETV3(G->self, fld::ad_bbmaxs, 489712, G->VEC_HULL_MAX_);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.view_ofs = '0 0 22';
	QSETV3(G->self, fld::view_ofs, 489718, glm::vec3(0.0f, 0.0f, 22.0f));
	// ad_player_stand1 ();
	qc::ad_player_stand1();
	// if (self.ad_cameratarget != "" && coop == 0) {
	if (QCPP_SNE(E(G->self)->ad_cameratarget, QSTR(53425, "")) && (G->coop == 0.0f))
	{
		// self.enemy = find(world, targetname, self.ad_cameratarget);
		QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->ad_cameratarget));
		QSETI(G->self, fld::enemy, 489730, I(OFS_RETURN));
		// if (self.enemy.ad_classtype == ad_CT_MISCCAM) {
		if (!(E(E(G->self)->enemy)->ad_classtype == G->ad_CT_MISCCAM)) goto s489753;
		// ad_cam_focus = self.enemy;   // Camera
		G->ad_cam_focus = E(G->self)->enemy;
		// ad_cam_client = self;    // Player
		G->ad_cam_client = G->self;
		// ad_cam_startup = ad_TRUE;    // Special start
		G->ad_cam_startup = G->TRUE_;
		// ad_cam_active = ad_CINECAM_SETUP;  // Lets begin!
		G->ad_cam_active = G->TRUE_;
		// };
		QCPP_LEAVE(); return;
	}
	// if (deathmatch || coop) {
	if (G->deathmatch || G->coop)
	{
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// ad_spawn_tfog (self.origin + v_forward*20);
		qc::ad_spawn_tfog(E(G->self)->origin + (G->v_forward * 20.0f));
	}
	// ad_spawn_tdeath (self.origin, self);
	qc::ad_spawn_tdeath(E(G->self)->origin, G->self);
	// };
s489753:
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:877
void ad_Client_LadderSounds (int ad_targ)
{
	QCPP_ENTERF(10420, 2);
	float ad_rndsound, t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (ad_query_configflag(ad_SVR_FOOTSTEP) == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_targ.ad_entladder.sounds == 4) return;
	if (E(E(ad_targ)->ad_entladder)->sounds == 4.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_rndsound = random();
	ad_rndsound = qbi::random();
	// if (ad_rndsound < 0.25 && ad_targ.ad_entladder.noise1)
	t0 = ad_rndsound < 0.25f;
	if (QI(t0))
	{
		t1 = E(E(ad_targ)->ad_entladder)->noise1;
	}
	if (t0 && QF(t1))
	{
		// sound (ad_targ, ad_CHAN_BODY, ad_targ.ad_entladder.noise1, 1, ad_ATTN_NORM);
		qc::sound(ad_targ, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(E(ad_targ)->ad_entladder)->noise1)), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_rndsound < 0.5 && ad_targ.ad_entladder.noise2)
	t0 = ad_rndsound < 0.5f;
	if (QI(t0))
	{
		t1 = E(E(ad_targ)->ad_entladder)->noise2;
	}
	if (t0 && QF(t1))
	{
		// sound (ad_targ, ad_CHAN_BODY, ad_targ.ad_entladder.noise2, 1, ad_ATTN_NORM);
		qc::sound(ad_targ, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(E(ad_targ)->ad_entladder)->noise2)), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_rndsound < 0.75 && ad_targ.ad_entladder.noise3)
	t0 = ad_rndsound < 0.75f;
	if (QI(t0))
	{
		t1 = E(E(ad_targ)->ad_entladder)->noise3;
	}
	if (t0 && QF(t1))
	{
		// sound (ad_targ, ad_CHAN_BODY, ad_targ.ad_entladder.noise3, 1, ad_ATTN_NORM);
		qc::sound(ad_targ, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(E(ad_targ)->ad_entladder)->noise3)), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_targ.ad_entladder.noise4)
	if (E(E(ad_targ)->ad_entladder)->noise4)
	{
		// sound (ad_targ, ad_CHAN_BODY, ad_targ.ad_entladder.noise4, 1, ad_ATTN_NORM);
		qc::sound(ad_targ, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(E(ad_targ)->ad_entladder)->noise4)), 1.0f, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:897
void ad_PlayerPreThink ()
{
	QCPP_ENTERF(10421, 2);
	float t0;
	int t1;
	// if (ad_chaoscount <= 2) {
	if (G->ad_chaoscount <= 2.0f)
	{
		// ad_chaoscount = ad_chaoscount + 1;
		G->ad_chaoscount = G->ad_chaoscount + 1.0f;
		// if (ad_framecount > ad_RND_FRAMECOUNT) {
		if (G->ad_framecount > G->ad_RND_OFFSET)
		{
			// ad_Client_SyncPrevEvilmode();
			qc::ad_Client_SyncPrevEvilmode();
			// if (ad_rnd_CheckNoQuickLoad()) {
			t0 = qc::ad_rnd_CheckNoQuickLoad() != 0.0f;
			if (QI(t0))
			{
				// dprint("\b[RND_SYNC]\b FC ("); dprint(ftos(ad_framecount));
				QBUILTIN(qb::dprint, QSTR(67894, ".......... FC ("));
				QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_framecount));
				// dprint(") Skill 4 death detected!\n");
				QBUILTIN(qb::dprint, QSTR(67895, ") Skill 4 death detected!\n"));
				// ad_chaoscount = 10;
				G->ad_chaoscount = 10.0f;
				// ad_framecount = ad_framecount + ad_RND_FRAMECOUNT;
				G->ad_framecount = G->ad_framecount + G->ad_RND_OFFSET;
				// else {
				// dprint("\b[RND_SYNC]\b FC ("); dprint(ftos(ad_framecount));
			}
			else
			{
				QBUILTIN(qb::dprint, QSTR(67894, ".......... FC ("));
				QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, G->ad_framecount));
				// dprint(") Save Game Found!\n");
				QBUILTIN(qb::dprint, QSTR(67896, ") Save Game Found!\n"));
				// if (ad_chaoscount == 2) {
			}
		}
		if (G->ad_chaoscount == 2.0f)
		{
			// if (ad_rnd_CheckSaveGameReboot()) {
			t0 = qc::ad_rnd_CheckSaveGameReboot() != 0.0f;
			if (QI(t0))
			{
				// localcmd ("restart\n");
				QBUILTIN(qb::localcmd, QSTR(56537, "restart\n"));
				// ad_prethink = ad_postthink = ad_TRUE;
				G->ad_postthink = G->TRUE_;
				G->ad_prethink = G->TRUE_;
				// return;
				QCPP_LEAVE(); return;
			}
			// if (ad_prethink == ad_FALSE) {
		}
	}
	if (G->ad_prethink == G->cVR_OffHand)
	{
		// ad_prethink = ad_TRUE;   // prethink flag complete
		G->ad_prethink = G->TRUE_;
		// ad_postthink = ad_FALSE;   // postthink flag reset
		G->ad_postthink = G->cVR_OffHand;
		// ad_sync_configflag();   // Setup and sync serverflag
		qc::ad_sync_configflag();
		// self.ad_air_finished = time + ad_WATER_AIR;
		QSETF(G->self, fld::ad_air_finished, 489863, G->time + G->IID_EMPATHY_SHIELDS_);
		// ad_ext_active = cvar("pr_checkextension");
		G->ad_ext_active = QBUILTINF(qb::cvar, QSTR(67897, "pr_checkextension"));
		// if (!ad_ext_active) {
		if (!QI(G->ad_ext_active))
		{
			// ad_engine = ad_ENG_FITZ;
			G->ad_engine = G->TRUE_;
			// ad_ext_dppart = ad_ext_dpfog = ad_ext_dpsurf = ad_FALSE;
			G->ad_ext_dpsurf = G->cVR_OffHand;
			G->ad_ext_dpfog = G->cVR_OffHand;
			G->ad_ext_dppart = G->cVR_OffHand;
			// ad_ext_dprain = ad_ext_dpsnow = ad_FALSE;
			G->ad_ext_dpsnow = G->cVR_OffHand;
			G->ad_ext_dprain = G->cVR_OffHand;
		}
		// if (ad_trig_cdtrack > 0) ad_trigger_cdtrack_change();
		if (G->ad_trig_cdtrack > 0.0f)
		{
			qc::ad_trigger_cdtrack_change();
		}
		// if (ad_trig_skybox != "") ad_trigger_skybox_change(self);
		if (QI(QCPP_SNE(G->ad_trig_skybox, QSTR(53425, ""))))
		{
			qc::ad_trigger_skybox_change(G->self);
		}
		// if (ad_map_gravity != ad_DEF_GRAVITY) {
		if (G->ad_map_gravity != G->ad_DEF_GRAVITY)
		{
			// cvar_set("sv_gravity", ftos(ad_map_gravity));
			QBUILTIN(qb::ftos, G->ad_map_gravity);
			QBUILTIN(qb::cvar_set, QSTR(51111, "sv_gravity"), F(OFS_RETURN));
		}
		// if (ad_intermission_running > 0) { ad_impulse_notvalid(); ad_CycleIntermissionCamera(); return; }
	}
	if (G->ad_intermission_running > 0.0f)
	{
		qc::ad_impulse_notvalid();
		qc::ad_CycleIntermissionCamera();
		QCPP_LEAVE(); return;
	}
	// if (ad_secloc_running > 0) { ad_impulse_notvalid(); ad_CheckSecretCamera(); return; }
	if (G->ad_secloc_running > 0.0f)
	{
		qc::ad_impulse_notvalid();
		qc::ad_CheckSecretCamera();
		QCPP_LEAVE(); return;
	}
	// if (self.ad_entactive && self.ad_entattachment)
	t0 = E(G->self)->ad_entactive;
	if (t0 && QF(E(G->self)->ad_entattachment))
	{
		// setorigin(self.ad_entattachment, self.origin);
		QBUILTIN(qb::setorigin, QF(E(G->self)->ad_entattachment), E(G->self)->origin);
	}
	// if (ad_cinematic_running > 0) { ad_impulse_notvalid(); return; }
	if (G->ad_cinematic_running > 0.0f)
	{
		qc::ad_impulse_notvalid();
		QCPP_LEAVE(); return;
	}
	// if (ad_skill != ad_oskill) {
	if (G->ad_skill != G->ad_oskill)
	{
		// if (ad_Client_QueryEvilskill()) {
		t0 = qc::ad_Client_QueryEvilskill() != 0.0f;
		if (QI(t0))
		{
			// ad_Client_SetupEvilmode();
			qc::ad_Client_SetupEvilmode();
			// ad_Client_DispEvilmsg();
			qc::ad_Client_DispEvilmsg();
			// else ad_Client_ResetEvilmode(ad_oskill);
		}
		else
		{
			qc::ad_Client_ResetEvilmode(G->ad_oskill);
			// ad_oskill = ad_skill;
		}
		G->ad_oskill = G->ad_skill;
	}
	// makevectors (self.v_angle);
	QBUILTIN(qb::makevectors, E(G->self)->v_angle);
	// ad_CheckRules ();
	qc::ad_CheckRules();
	// ad_WaterMove ();
	qc::ad_WaterMove();
	// if (self.waterlevel == 2) ad_CheckWaterJump ();
	if (E(G->self)->waterlevel == 2.0f)
	{
		qc::ad_CheckWaterJump();
	}
	// if (self.deadflag >= ad_DEAD_DEAD) {
	if (E(G->self)->deadflag >= G->VR_ATT_DAGGER_)
	{
		// ad_ClientDeath ();
		qc::ad_ClientDeath();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.deadflag == ad_DEAD_DYING) return;
	if (E(G->self)->deadflag == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_moditems & ad_IT_ARTJUMPBOOTS && self.flags & ad_FL_ONGROUND)
	t0 = (float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_));
	}
	if (t0 && QF(t1))
	{
		// self.ad_jumpboots_onground = ad_TRUE;
		QSETF(G->self, fld::ad_jumpboots_onground, 489947, G->TRUE_);
	}
	// ad_GrappleHook_Client();
	qc::ad_GrappleHook_Client();
	// if (self.ad_onladder == ad_LADDER_JUMP) {
	if (E(G->self)->ad_onladder == G->TRUE_)
	{
		// self.ad_onladder = ad_LADDER_NONE;
		QSETF(G->self, fld::ad_onladder, 489953, 0.0f);
		// if (ad_ext_fteskin && self.ad_entladder.skin == -16) {
		t0 = G->ad_ext_fteskin != 0.0f;
		if (QI(t0))
		{
			t0 = E(E(G->self)->ad_entladder)->skin == -16.0f;
		}
		if (G->ad_ext_fteskin && t0)
		{
			// if (self.ad_timeladder < time && self.velocity_x != 0 && self.velocity_y != 0) {
			t0 = E(G->self)->ad_timeladder < G->time;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->velocity.x != 0.0f);
			}
			t0 = t0 && QF(t1);
			if (QI(t0))
			{
				t1 = QI(E(G->self)->velocity.y != 0.0f);
			}
			if (t0 && QF(t1))
			{
				// self.ad_timeladder = time + self.ad_entladder.waitmin;
				QSETF(G->self, fld::ad_timeladder, 489976, G->time + E(E(G->self)->ad_entladder)->waitmin);
				// ad_Client_LadderSounds(self);
				qc::ad_Client_LadderSounds(G->self);
			}
			// else if (self.button2) {
		}
		else if (E(G->self)->button2 != 0.0f)
		{
			// self.velocity = '0 0 0';
			QSETV3(G->self, fld::velocity, 489984, glm::vec3(0.0f, 0.0f, 0.0f));
			// self.velocity_z = self.ad_entladder.speed;
			QSETF(G->self, fld::velocity_z, 489988, E(E(G->self)->ad_entladder)->speed);
			// self.gravity = 0.0000001;
			QSETF(G->self, fld::gravity, 489990, 1.00000001e-07f);
			// if (self.ad_timeladder < time) {
			if (E(G->self)->ad_timeladder < G->time)
			{
				// self.ad_timeladder = time + self.ad_entladder.waitmin;
				QSETF(G->self, fld::ad_timeladder, 489998, G->time + E(E(G->self)->ad_entladder)->waitmin);
				// ad_Client_LadderSounds(self);
				qc::ad_Client_LadderSounds(G->self);
			}
			// else {
			// self.flags = self.flags | ad_FL_JUMPRELEASED;
		}
		else
		{
			QSETF(G->self, fld::flags, 490005, (float)((int)E(G->self)->flags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
			// self.velocity = 0.9 * self.velocity;
			QSETV3(G->self, fld::velocity, 490009, 0.899999976f * E(G->self)->velocity);
			// self.velocity_z = 0;
			QSETF(G->self, fld::velocity_z, 490011, 0.0f);
			// else if (self.ad_onladder == ad_LADDER_VEL) {
		}
	}
	else if (E(G->self)->ad_onladder == G->VR_ATT_DAGGER_)
	{
		// if (self.button2) {
		if (E(G->self)->button2 != 0.0f)
		{
			// self.ad_blockladder = time + 0.1;
			QSETF(G->self, fld::ad_blockladder, 490021, G->time + 0.100000001f);
			// self.flags = self.flags - ad_FL_ONGROUND;
			QSETF(G->self, fld::flags, 490025, E(G->self)->flags - G->FL_ONGROUND_);
			// ad_PlayerJump ();
			qc::ad_PlayerJump();
			// else self.flags = self.flags | ad_FL_JUMPRELEASED;
		}
		else
		{
			QSETF(G->self, fld::flags, 490031, (float)((int)E(G->self)->flags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
			// self.ad_onladder = ad_LADDER_NONE;
		}
		QSETF(G->self, fld::ad_onladder, 490033, 0.0f);
		// else {
		// if (self.ad_oldgravity > 0) self.gravity = self.ad_oldgravity;
	}
	else
	{
		if (E(G->self)->ad_oldgravity > 0.0f)
		{
			QSETF(G->self, fld::gravity, 490040, E(G->self)->ad_oldgravity);
			// else self.gravity = 1;
		}
		else
		{
			QSETF(G->self, fld::gravity, 490043, 1.0f);
			// if (self.button2) ad_PlayerJump ();
		}
		if (E(G->self)->button2 != 0.0f)
		{
			qc::ad_PlayerJump();
			// else self.flags = self.flags | ad_FL_JUMPRELEASED;
		}
		else
		{
			QSETF(G->self, fld::flags, 490052, (float)((int)E(G->self)->flags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
			// if (time < self.ad_pausetime) self.velocity = '0 0 0';
		}
	}
	if (G->time < E(G->self)->ad_pausetime)
	{
		QSETV3(G->self, fld::velocity, 490057, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:1109
void ad_PlayerPostThink ()
{
	QCPP_ENTERF(10422, 4);
	float t0, t1;
	glm::vec3 v0;
	// if (ad_prethink == ad_TRUE && ad_postthink == ad_FALSE) {
	if ((G->ad_prethink == G->TRUE_) && (G->ad_postthink == G->cVR_OffHand))
	{
		// if (self.flags & ad_FL_CLIENT) {
		if ((float)((int)E(G->self)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// ad_postthink = ad_TRUE;   // postthink flag complete
			G->ad_postthink = G->TRUE_;
			// ad_mapvar_cvar = ad_TRUE;   // Map Variable are live
			G->ad_mapvar_cvar = G->TRUE_;
			// if (ad_rnd_CheckNoQuickLoad() && ad_framecount > ad_RND_FRAMECOUNT) {
			t0 = qc::ad_rnd_CheckNoQuickLoad();
			if (t0 && (G->ad_framecount > G->ad_RND_OFFSET))
			{
				// self.deathtype = "loadingevil";
				QSETI(G->self, fld::deathtype, 490076, QSTR(67899, "loadingevil"));
				// ad_centerprint(self,"Cannot resurrect EVIL mode!?!\n");
				qc::ad_centerprint(G->self, QSTR(67900, "Cannot resurrect EVIL mode!?!\n"));
				// ad_T_Damage(self, world, world, ad_MEGADEATH, ad_NOARMOR);
				qc::ad_T_Damage(G->self, G->world, G->world, G->ad_MEGADEATH, G->VR_ATT_DAGGER_);
				// return;
				QCPP_LEAVE(); return;
			}
			// if (!self.ad_cshift_upd) self.ad_cshift_time = -1;
			if (!QI(E(G->self)->ad_cshift_upd))
			{
				QSETF(G->self, fld::ad_cshift_time, 490090, -1.0f);
			}
			// if (world.ad_water_alpha) {
			if (E(G->world)->ad_water_alpha != 0.0f)
			{
				// ad_liquid_alpha = world.ad_water_alpha;
				G->ad_liquid_alpha = E(G->world)->ad_water_alpha;
				// stuffcmd(self, "\nr_wateralpha ");
				qc::stuffcmd(G->self, QSTR(67901, "\nr_wateralpha "));
				// ad_lftos(self, ad_liquid_alpha ,1,3, ad_BUFFER_STUFFCMD);
				qc::ad_lftos(G->self, G->ad_liquid_alpha, 1.0f, 3.0f, G->TRUE_);
				// stuffcmd(self, "\n");
				qc::stuffcmd(G->self, QSTR(53510, "\n"));
				// dprint("\b[CLIENT]\b Water Alpha (");
				QBUILTIN(qb::dprint, QSTR(67902, "........ Water Alpha ("));
				// ad_lftos(self, ad_liquid_alpha ,1,3, ad_BUFFER_DPRINT);
				qc::ad_lftos(G->self, G->ad_liquid_alpha, 1.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// dprint(")\n");
				QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
				// else ad_liquid_alpha = cvar("r_wateralpha");
			}
			else
			{
				G->ad_liquid_alpha = QBUILTINF(qb::cvar, QSTR(51096, "r_wateralpha"));
				// ad_autoaim_cvar = cvar("sv_aim");
			}
			G->ad_autoaim_cvar = QBUILTINF(qb::cvar, QSTR(51109, "sv_aim"));
			// if (ad_fog_active) ad_change_fog(self);
			if (G->ad_fog_active != 0.0f)
			{
				qc::ad_change_fog(G->self);
				// else ad_setup_fog_controller();
			}
			else
			{
				qc::ad_setup_fog_controller();
				// if (ad_skyfog_active) ad_change_skyfog(self);
			}
			if (G->ad_skyfog_active != 0.0f)
			{
				qc::ad_change_skyfog(G->self);
				// else ad_setup_skyfog_controller();
			}
			else
			{
				qc::ad_setup_skyfog_controller();
				// ad_display_configflag();
			}
			qc::ad_display_configflag();
			// ad_display_version();
			qc::ad_display_version();
			// ad_warning_chaosmode();
			qc::ad_warning_chaosmode();
		}
		// if (ad_intermission_running > 0) return;
	}
	if (G->ad_intermission_running > 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_secloc_running > 0) return;
	if (G->ad_secloc_running > 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_cinematic_running > 0) {
	if (G->ad_cinematic_running > 0.0f)
	{
		// if (ad_cam_client == self && ad_cam_locked) {
		if ((G->ad_cam_client == G->self) && G->ad_cam_locked)
		{
			// if (ad_cam_movement) {
			if (G->ad_cam_movement != 0.0f)
			{
				// if (ad_cam_track.ad_attack_finished < time) {
				if (E(G->ad_cam_track)->ad_attack_finished < G->time)
				{
					// if (!ad_CheckZeroVector(ad_cam_track.enemy.origin))
					t0 = qc::ad_CheckZeroVector(E(E(G->ad_cam_track)->enemy)->origin);
					if (!QI(t0))
					{
						// setorigin(self, ad_cam_track.enemy.origin);
						QBUILTIN(qb::setorigin, G->self, E(E(G->ad_cam_track)->enemy)->origin);
					}
					// ad_cam_movement = ad_FALSE;
					G->ad_cam_movement = G->cVR_OffHand;
					// else {
					// if (ad_cam_bezier) {
				}
				else if (G->ad_cam_bezier != 0.0f)
				{
					// ad_cam_track.delay = ad_cam_track.wait - (ad_cam_track.ad_attack_finished - time);
					t0 = E(G->ad_cam_track)->wait - (E(G->ad_cam_track)->ad_attack_finished - G->time);
					QSETF(G->ad_cam_track, fld::delay, 490173, t0);
					// ad_cam_track.origin = ad_bezier_curve(ad_cam_track.ad_pos4, ad_cam_track.ad_pos5, ad_cam_track.ad_pos6, ad_cam_track.wait, ad_cam_track.delay);
					QSETV(OFS_RETURN, qc::ad_bezier_curve(E(G->ad_cam_track)->ad_pos4, E(G->ad_cam_track)->ad_pos5, E(G->ad_cam_track)->ad_pos6, E(G->ad_cam_track)->wait, E(G->ad_cam_track)->delay));
					QSETV3(G->ad_cam_track, fld::origin, 490181, QV(OFS_RETURN));
					// if (!ad_CheckZeroVector(ad_cam_track.origin))
					t0 = qc::ad_CheckZeroVector(E(G->ad_cam_track)->origin);
					if (!QI(t0))
					{
						// setorigin(self, ad_cam_track.origin);
						QBUILTIN(qb::setorigin, G->self, E(G->ad_cam_track)->origin);
					}
					// else {
					// if (!ad_CheckZeroVector(ad_cam_track.origin))
				}
				else
				{
					t0 = qc::ad_CheckZeroVector(E(G->ad_cam_track)->origin);
					if (!QI(t0))
					{
						// setorigin(self, ad_cam_track.origin);
						QBUILTIN(qb::setorigin, G->self, E(G->ad_cam_track)->origin);
					}
					// if (ad_cam_focus.ad_focalpoint > 0) {
				}
			}
			if (E(G->ad_cam_focus)->ad_focalpoint > 0.0f)
			{
				// self.ad_angletarget = ad_cam_focus.ad_angletarget;
				QSETI(G->self, fld::ad_angletarget, 490202, E(G->ad_cam_focus)->ad_angletarget);
				// ad_TargetMovedir(self, ad_TRUE);
				qc::ad_TargetMovedir(G->self, G->TRUE_);
				// ad_cam_newangle = vectoangles(self.movedir);
				G->ad_cam_newangle = QBUILTINV(qb::vectoangles, E(G->self)->movedir);
				// if (!ad_cam_lastanglevalid) {
				if (!QI(G->ad_cam_lastanglevalid))
				{
					// ad_cam_lastanglevalid = ad_TRUE;
					G->ad_cam_lastanglevalid = G->TRUE_;
					// ad_cam_lastangle = ad_cam_newangle;
					G->ad_cam_lastangle = G->ad_cam_newangle;
				}
				// ad_cam_newangle = ad_vectormod(ad_cam_newangle);
				G->ad_cam_newangle = qc::ad_vectormod(G->ad_cam_newangle);
				// ad_cam_lastangle = ad_vectormod(ad_cam_lastangle);
				G->ad_cam_lastangle = qc::ad_vectormod(G->ad_cam_lastangle);
				// if (ad_camera_check_anglezero(ad_cam_newangle_x, ad_cam_lastangle_x)) {
				t0 = qc::ad_camera_check_anglezero(G->ad_cam_newangle.x, G->ad_cam_lastangle.x) != 0.0f;
				if (QI(t0))
				{
					// if (ad_cam_newangle_x > ad_cam_lastangle_x) ad_cam_newangle_x -= 360;
					if (G->ad_cam_newangle.x > G->ad_cam_lastangle.x)
					{
						G->ad_cam_newangle.x = G->ad_cam_newangle.x - 360.0f;
						// else ad_cam_lastangle_x -= 360;
					}
					else
					{
						G->ad_cam_lastangle.x = G->ad_cam_lastangle.x - 360.0f;
						// if (ad_camera_check_anglezero(ad_cam_newangle_y, ad_cam_lastangle_y)) {
					}
				}
				t0 = qc::ad_camera_check_anglezero(G->ad_cam_newangle.y, G->ad_cam_lastangle.y) != 0.0f;
				if (QI(t0))
				{
					// if (ad_cam_newangle_y > ad_cam_lastangle_y) ad_cam_newangle_y -= 360;
					if (G->ad_cam_newangle.y > G->ad_cam_lastangle.y)
					{
						G->ad_cam_newangle.y = G->ad_cam_newangle.y - 360.0f;
						// else ad_cam_lastangle_y -= 360;
					}
					else
					{
						G->ad_cam_lastangle.y = G->ad_cam_lastangle.y - 360.0f;
						// if (ad_camera_check_anglezero(ad_cam_newangle_z, ad_cam_lastangle_z)) {
					}
				}
				t0 = qc::ad_camera_check_anglezero(G->ad_cam_newangle.z, G->ad_cam_lastangle.z) != 0.0f;
				if (QI(t0))
				{
					// if (ad_cam_newangle_z > ad_cam_lastangle_z) ad_cam_newangle_z -= 360;
					if (G->ad_cam_newangle.z > G->ad_cam_lastangle.z)
					{
						G->ad_cam_newangle.z = G->ad_cam_newangle.z - 360.0f;
						// else ad_cam_lastangle_z -= 360;
					}
					else
					{
						G->ad_cam_lastangle.z = G->ad_cam_lastangle.z - 360.0f;
						// ad_cam_focus.ad_angleblend = ad_CINECAM_ANGLEBLEND;
					}
				}
				QSETF(G->ad_cam_focus, fld::ad_angleblend, 490249, G->ad_CINECAM_ANGLEBLEND);
				// ad_cam_angle = (ad_cam_newangle * ad_cam_focus.ad_angleblend) + (ad_cam_lastangle * (1 - ad_cam_focus.ad_angleblend));
				v0 = G->ad_cam_newangle * E(G->ad_cam_focus)->ad_angleblend;
				G->ad_cam_angle = v0 + (G->ad_cam_lastangle * (1.0f - E(G->ad_cam_focus)->ad_angleblend));
				// ad_cam_angle = ad_vectormod(ad_cam_angle);
				G->ad_cam_angle = qc::ad_vectormod(G->ad_cam_angle);
				// ad_cam_lastangle = ad_cam_angle;
				G->ad_cam_lastangle = G->ad_cam_angle;
				// ad_cam_angle_x = -ad_cam_angle_x;
				G->ad_cam_angle.x = 0.0f - G->ad_cam_angle.x;
				// self.angles = self.v_angle = ad_cam_angle;
				QSETV3(G->self, fld::v_angle, 490262, G->ad_cam_angle);
				QSETV3(G->self, fld::angles, 490264, G->ad_cam_angle);
				// else {
				// self.angles = self.v_angle = ad_cam_angle;
			}
			else
			{
				QSETV3(G->self, fld::v_angle, 490267, G->ad_cam_angle);
				QSETV3(G->self, fld::angles, 490269, G->ad_cam_angle);
				// self.angles_z = 0;
				QSETF(G->self, fld::angles_z, 490271, 0.0f);
				// self.fixangle = ad_TRUE;
			}
			QSETF(G->self, fld::fixangle, 490273, G->TRUE_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.deadflag) return;
	if (E(G->self)->deadflag != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_target2 != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		// ad_trigger_strs(self.ad_target2, self); self.ad_target2 = "";
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_target2)), G->self);
		QSETI(G->self, fld::ad_target2, 490286, QSTR(53425, ""));
	}
	// ad_W_WeaponFrame ();
	qc::ad_W_WeaponFrame();
	// if (ad_map_fallspeeddebug == ad_TRUE && ad_developer == 1 && self.jump_flag != 0) {
	t1 = G->ad_developer == 1.0f;
	t0 = (G->ad_map_fallspeeddebug == G->TRUE_) && t1;
	if (QI(t0))
	{
		t1 = E(G->self)->jump_flag != 0.0f;
	}
	if (t0 && t1)
	{
		// dprint(ftos(self.jump_flag)); dprint(" ");
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->jump_flag));
		QBUILTIN(qb::dprint, QSTR(53739, " "));
	}
	// if (self.velocity_z == 0 && !(self.flags & ad_FL_ONGROUND) && ad_postthink) {
	t0 = E(G->self)->velocity.z == 0.0f;
	if (QI(t0))
	{
		t1 = !(float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	}
	if ((t0 && t1) && G->ad_postthink)
	{
		// if (self.ad_jumptimer < time && self.movetype != ad_MOVETYPE_NOCLIP ) {
		t0 = E(G->self)->ad_jumptimer < G->time;
		if (QI(t0))
		{
			t1 = E(G->self)->movetype != G->FL_CLIENT_;
		}
		if (t0 && t1)
		{
			// self.ad_jumptimer = time + 0.1;
			t1 = QF(QCPP_ADDRESS(G->self, fld::ad_jumptimer, 490320));
			QCPP_STOREP(QI(t1), QI(G->time + 0.100000001f));
			// self.ad_jumptouch = findradius(self.origin, 96);
			QBUILTIN(qb::findradius, E(G->self)->origin, 96.0f);
			QSETI(G->self, fld::ad_jumptouch, 490325, I(OFS_RETURN));
			// while (self.ad_jumptouch) {
			for (;;)
			{
				QCPP_LOOP(2);
				if (!E(G->self)->ad_jumptouch) break;
				// if (self.ad_jumptouch.ad_classtype == ad_CT_FUNCBREAKMDL) {
				if (E(E(G->self)->ad_jumptouch)->ad_classtype == G->ad_CT_FUNCBREAKMDL)
				{
					// if (self.ad_jumptouch.spawnflags & ad_BREAK_NOSHOOT) {
					if ((float)((int)E(E(G->self)->ad_jumptouch)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
					{
						// self.ad_jumptimer = time + 2;
						QSETF(G->self, fld::ad_jumptimer, 490339, G->time + 2.0f);
						// dprint("[SLIDING] Unbreakable obj at ");
						QBUILTIN(qb::dprint, QSTR(67903, "[SLIDING] Unbreakable obj at "));
						// dprint(vtos(self.ad_jumptouch.origin));
						QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(E(G->self)->ad_jumptouch)->origin));
						// dprint("\n");
						QBUILTIN(qb::dprint, QSTR(53510, "\n"));
						// else {
						// if ( (self.ad_jumptouch.origin_z + self.ad_jumptouch.ad_bbmaxs_z) < self.origin_z-self.view_ofs_z &&
					}
					else
					{
						t0 = E(E(G->self)->ad_jumptouch)->origin.z + E(E(G->self)->ad_jumptouch)->ad_bbmaxs.z;
						t1 = E(G->self)->origin.z - E(G->self)->view_ofs.z;
						t0 = t0 < t1;
						if (QI(t0))
						{
							// vlen(self.ad_jumptouch.origin - self.origin) <= 64) {
							t1 = qbi::vlen(E(E(G->self)->ad_jumptouch)->origin - E(G->self)->origin) <= 64.0f;
						}
						if (t0 && t1)
						{
							// self.ad_jumptouch.ad_jumpsquash = ad_TRUE;
							QSETF(E(G->self)->ad_jumptouch, fld::ad_jumpsquash, 490370, G->TRUE_);
							// self.ad_jumptouch.ad_nodebuginfo = ad_TRUE;
							QSETF(E(G->self)->ad_jumptouch, fld::ad_nodebuginfo, 490373, G->TRUE_);
							// ad_trigger_ent(self.ad_jumptouch, self);
							qc::ad_trigger_ent(QI(QF(E(G->self)->ad_jumptouch)), G->self);
						}
						// self.ad_jumptouch = self.ad_jumptouch.chain;
					}
				}
				t1 = QF(QCPP_ADDRESS(G->self, fld::ad_jumptouch, 490380));
				QCPP_STOREP(QI(t1), E(E(G->self)->ad_jumptouch)->chain);
			}
			// }
		}
		// if ((self.jump_flag < ad_map_fallspeedlow) && (self.flags & ad_FL_ONGROUND) && (self.health > 0)) {
	}
	t0 = E(G->self)->jump_flag < G->ad_map_fallspeedlow;
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	}
	if ((t0 && t1) && E(G->self)->health > 0.0f)
	{
		// if (self.watertype == ad_CONTENT_WATER) {
		if (E(G->self)->watertype == G->CONTENT_WATER_)
		{
			// sound (self, ad_CHAN_BODY, "player/h2ojump.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56590, "player/h2ojump.wav"), 1.0f, G->TRUE_);
			// if (ad_map_falldmgwater > 0) {
			if (G->ad_map_falldmgwater > 0.0f)
			{
				// ad_T_Damage (self, world, world, ad_map_falldmgwater, ad_DAMARMOR);
				qc::ad_T_Damage(G->self, G->world, G->world, G->ad_map_falldmgwater, G->TRUE_);
				// sound (self, ad_CHAN_VOICE, "player/land.wav", 1, ad_ATTN_NORM);
				qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53912, "player/land.wav"), 1.0f, G->TRUE_);
				// self.deathtype = "falling";
				QSETI(G->self, fld::deathtype, 490417, QSTR(56575, "falling"));
			}
			// else if (self.jump_flag < ad_map_fallspeedhigh) {
		}
		else if (E(G->self)->jump_flag < G->ad_map_fallspeedhigh)
		{
			// if (ad_map_falldmg > 0) {
			if (G->ad_map_falldmg > 0.0f)
			{
				// ad_T_Damage (self, world, world, ad_map_falldmg, ad_DAMARMOR);
				qc::ad_T_Damage(G->self, G->world, G->world, G->ad_map_falldmg, G->TRUE_);
				// sound (self, ad_CHAN_VOICE, "player/land2.wav", 1, ad_ATTN_NORM);
				qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56591, "player/land2.wav"), 1.0f, G->TRUE_);
				// self.deathtype = "falling";
				QSETI(G->self, fld::deathtype, 490437, QSTR(56575, "falling"));
				// else sound (self, ad_CHAN_VOICE, "player/land.wav", 1, ad_ATTN_NORM);
			}
			else
			{
				qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53912, "player/land.wav"), 1.0f, G->TRUE_);
				// else
				// sound (self, ad_CHAN_VOICE, "player/land.wav", 1, ad_ATTN_NORM);
			}
		}
		else
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53912, "player/land.wav"), 1.0f, G->TRUE_);
			// self.jump_flag = 0;
		}
		QSETF(G->self, fld::jump_flag, 490453, 0.0f);
	}
	// if (self.ad_touchedliquid < time && self.ad_touchedsound != "") {
	if (E(G->self)->ad_touchedliquid < G->time && QCPP_SNE(E(G->self)->ad_touchedsound, QSTR(53425, "")))
	{
		// sound (self, ad_CHAN_BODY, self.ad_touchedsound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QI(QF(E(G->self)->ad_touchedsound)), 1.0f, G->TRUE_);
		// self.ad_touchedsound = "";
		QSETI(G->self, fld::ad_touchedsound, 490468, QSTR(53425, ""));
	}
	// if (!(self.flags & ad_FL_ONGROUND)) self.jump_flag = self.velocity_z;
	if (!QI((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_)))
	{
		QSETF(G->self, fld::jump_flag, 490474, E(G->self)->velocity.z);
		// else self.jump_flag = 0;
	}
	else
	{
		QSETF(G->self, fld::jump_flag, 490477, 0.0f);
		// ad_ClientPowerups ();
	}
	qc::ad_ClientPowerups();
	// ad_ClientDeBuff ();
	qc::ad_ClientDeBuff();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:1393
void ad_PlayerJump ()
{
	QCPP_ENTERF(10423, 4);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	// if (self.flags & ad_FL_WATERJUMP) return;
	if ((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.waterlevel >= 2) {
	if (E(G->self)->waterlevel >= 2.0f)
	{
		// if (self.watertype == ad_CONTENT_WATER) self.velocity_z = 100;
		if (E(G->self)->watertype == G->CONTENT_WATER_)
		{
			QSETF(G->self, fld::velocity_z, 490493, 100.0f);
			// else if (self.watertype == ad_CONTENT_SLIME) self.velocity_z = 80;
		}
		else if (E(G->self)->watertype == G->CONTENT_SLIME_)
		{
			QSETF(G->self, fld::velocity_z, 490499, 80.0f);
			// else self.velocity_z = 50;
		}
		else
		{
			QSETF(G->self, fld::velocity_z, 490502, 50.0f);
			// if (self.ad_swim_flag < time) {
		}
		if (E(G->self)->ad_swim_flag < G->time)
		{
			// self.ad_swim_flag = time + 1;
			QSETF(G->self, fld::ad_swim_flag, 490508, G->time + 1.0f);
			// if (random() < 0.5) sound (self, ad_CHAN_BODY, "misc/water1.wav", 1, ad_ATTN_NORM);
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56559, "misc/water1.wav"), 1.0f, G->TRUE_);
				// return;
				QCPP_LEAVE(); return;
			}
			// else sound (self, ad_CHAN_BODY, "misc/water2.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56560, "misc/water2.wav"), 1.0f, G->TRUE_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_moditems & ad_IT_ARTJUMPBOOTS) {
	if ((float)((int)E(G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f)
	{
		// if(self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// if (!(self.flags & ad_FL_JUMPRELEASED)) return;
			if (!QI((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)))
			{
				QCPP_LEAVE(); return;
			}
			// self.flags = self.flags - (self.flags & ad_FL_JUMPRELEASED);
			t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			QSETF(G->self, fld::flags, 490543, t0);
			// self.button2 = 0;
			QSETF(G->self, fld::button2, 490545, 0.0f);
			// self.ad_jumpboots_sound = ad_FALSE;
			QSETF(G->self, fld::ad_jumpboots_sound, 490547, 0.0f);
			// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
			t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
			QSETF(G->self, fld::flags, 490553, t0);
			// self.ad_jumpboots_onground = ad_FALSE;
			QSETF(G->self, fld::ad_jumpboots_onground, 490555, 0.0f);
			// self.ad_jumpboots_airlvl = self.ad_jumpboots_airmax;
			QSETF(G->self, fld::ad_jumpboots_airlvl, 490558, E(G->self)->ad_jumpboots_airmax);
			// sound (self, ad_CHAN_BODY, ad_SOUND_ARTJUMPBOOTS3A, 1, ad_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->ad_SOUND_ARTJUMPBOOTS3A, 1.0f, G->TRUE_);
			// self.velocity_z = self.velocity_z + ad_map_jumpheight;
			QSETF(G->self, fld::velocity_z, 490568, E(G->self)->velocity.z + G->ad_map_jumpheight);
			// else {
			// if(self.ad_jumpboots_airmax == -1 || self.ad_jumpboots_airlvl >= 1 || self.ad_jumpboots_onground) {
		}
		else
		{
			t0 = E(G->self)->ad_jumpboots_airmax == -1.0f;
			if (!QI(t0))
			{
				t1 = QI(E(G->self)->ad_jumpboots_airlvl >= 1.0f);
			}
			t0 = t0 || QF(t1);
			if (t0 || E(G->self)->ad_jumpboots_onground)
			{
				// if (!(self.flags & ad_FL_JUMPRELEASED)) return;
				if (!QI((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)))
				{
					QCPP_LEAVE(); return;
				}
				// self.flags = self.flags - (self.flags & ad_FL_JUMPRELEASED);
				t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
				QSETF(G->self, fld::flags, 490588, t0);
				// self.button2 = 0;
				QSETF(G->self, fld::button2, 490590, 0.0f);
				// self.ad_jumpboots_sound = time + 0.4;
				QSETF(G->self, fld::ad_jumpboots_sound, 490593, G->time + 0.400000006f);
				// if (self.ad_jumpboots_onground) self.ad_jumpboots_airlvl = self.ad_jumpboots_airmax;
				if (E(G->self)->ad_jumpboots_onground != 0.0f)
				{
					QSETF(G->self, fld::ad_jumpboots_airlvl, 490599, E(G->self)->ad_jumpboots_airmax);
				}
				// self.ad_jumpboots_onground = ad_FALSE;
				QSETF(G->self, fld::ad_jumpboots_onground, 490601, 0.0f);
				// self.ad_jumpboots_airlvl = self.ad_jumpboots_airlvl - 1;
				QSETF(G->self, fld::ad_jumpboots_airlvl, 490605, E(G->self)->ad_jumpboots_airlvl - 1.0f);
				// sound (self, ad_CHAN_BODY, ad_SOUND_ARTJUMPBOOTS3B, 1, ad_ATTN_NORM);
				qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->ad_SOUND_ARTJUMPBOOTS3B, 1.0f, G->TRUE_);
				// self.velocity_z = self.ad_jumpboots_height;
				QSETF(G->self, fld::velocity_z, 490614, E(G->self)->ad_jumpboots_height);
				// else {
				// if (self.ad_jumpboots_sound < time) {
			}
			else if (E(G->self)->ad_jumpboots_sound < G->time)
			{
				// self.ad_jumpboots_sound = time + 0.2;
				QSETF(G->self, fld::ad_jumpboots_sound, 490621, G->time + 0.200000003f);
				// sound (self, ad_CHAN_BODY, ad_SOUND_ARTJUMPBOOTS3C, 1, ad_ATTN_NORM);
				qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->ad_SOUND_ARTJUMPBOOTS3C, 1.0f, G->TRUE_);
			}
			// if (self.ad_jumpboots_forward > 0) {
		}
		if (!(E(G->self)->ad_jumpboots_forward > 0.0f)) goto s490730;
		// self.pos1 = self.origin;
		QSETV3(G->self, fld::pos1, 490633, E(G->self)->origin);
		// self.pos2 = self.velocity;
		QSETV3(G->self, fld::pos2, 490636, E(G->self)->velocity);
		// self.pos1_z = self.pos2_z = 0;
		QSETF(G->self, fld::pos2_z, 490638, 0.0f);
		QSETF(G->self, fld::pos1_z, 490640, 0.0f);
		// self.ad_pos3 = self.pos1 + self.pos2;
		QSETV3(G->self, fld::ad_pos3, 490645, E(G->self)->pos1 + E(G->self)->pos2);
		// self.t_length = vlen(self.ad_pos3 - self.pos1);
		F(OFS_RETURN) = qbi::vlen(E(G->self)->ad_pos3 - E(G->self)->pos1);
		QSETF(G->self, fld::t_length, 490651, F(OFS_RETURN));
		// if (self.t_length < self.ad_jumpboots_forward) {
		if (!(E(G->self)->t_length < E(G->self)->ad_jumpboots_forward)) goto s490730;
		// makevectors (self.v_angle);
		QBUILTIN(qb::makevectors, E(G->self)->v_angle);
		// self.finalangle = normalize(v_forward);
		QSETV(OFS_RETURN, qbi::normalize(G->v_forward));
		QSETV3(G->self, fld::finalangle, 490661, QV(OFS_RETURN));
		// self.velocity = self.velocity + (self.finalangle * (self.ad_jumpboots_forward - self.t_length));
		v0 = E(G->self)->velocity + (E(G->self)->finalangle * (E(G->self)->ad_jumpboots_forward - E(G->self)->t_length));
		QSETV3(G->self, fld::velocity, 490670, v0);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_onladder == ad_LADDER_VEL) {
	if (E(G->self)->ad_onladder == G->VR_ATT_DAGGER_)
	{
		// self.flags = self.flags - (self.flags & ad_FL_JUMPRELEASED);
		t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		QSETF(G->self, fld::flags, 490680, t0);
		// self.flags = self.flags - ad_FL_ONGROUND; // don't stairwalk
		QSETF(G->self, fld::flags, 490684, E(G->self)->flags - G->FL_ONGROUND_);
		// self.button2 = 0;
		QSETF(G->self, fld::button2, 490686, 0.0f);
		// sound (self, ad_CHAN_BODY, ad_SOUND_PLAYER_JUMP, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->ad_SOUND_PLAYER_JUMP, 1.0f, G->TRUE_);
		// makevectors(self.v_angle);
		QBUILTIN(qb::makevectors, E(G->self)->v_angle);
		// self.velocity = v_forward * (ad_map_jumpheight*1);
		QSETV3(G->self, fld::velocity, 490697, G->v_forward * G->ad_map_jumpheight);
		// };
		QCPP_LEAVE(); return;
	}
	// if (!(self.flags & ad_FL_ONGROUND)) return;
	if (!QI((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (!(self.flags & ad_FL_JUMPRELEASED)) return; // don't pogo stick
	if (!QI((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)))
	{
		QCPP_LEAVE(); return;
	}
	// self.flags = self.flags - (self.flags & ad_FL_JUMPRELEASED);
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	QSETF(G->self, fld::flags, 490712, t0);
	// self.flags = self.flags - ad_FL_ONGROUND; // don't stairwalk
	QSETF(G->self, fld::flags, 490716, E(G->self)->flags - G->FL_ONGROUND_);
	// self.button2 = 0;
	QSETF(G->self, fld::button2, 490718, 0.0f);
	// sound (self, ad_CHAN_BODY, ad_SOUND_PLAYER_JUMP, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->ad_SOUND_PLAYER_JUMP, 1.0f, G->TRUE_);
	// self.velocity_z = self.velocity_z + ad_map_jumpheight;
	QSETF(G->self, fld::velocity_z, 490728, E(G->self)->velocity.z + G->ad_map_jumpheight);
	// };
s490730:
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:1534
void ad_WaterMove ()
{
	QCPP_ENTERF(10424, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	// if (self.movetype == ad_MOVETYPE_NOCLIP) {
	if (E(G->self)->movetype == G->FL_CLIENT_)
	{
		// if (self.ad_air_finished < time + 2) self.ad_air_finished = time + 2;
		if (E(G->self)->ad_air_finished < (G->time + 2.0f))
		{
			QSETF(G->self, fld::ad_air_finished, 490739, G->time + 2.0f);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.health < 0) return;
	if (E(G->self)->health < 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.waterlevel != 3) {
	if (E(G->self)->waterlevel != 3.0f)
	{
		// if (self.ad_air_finished < time)
		if (E(G->self)->ad_air_finished < G->time)
		{
			// sound (self, ad_CHAN_VOICE, "player/gasp2.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(54522, "player/gasp2.wav"), 1.0f, G->TRUE_);
			// else if (self.ad_air_finished < time + (ad_WATER_AIR-3))
		}
		else if (E(G->self)->ad_air_finished < (G->time + 9.0f))
		{
			// sound (self, ad_CHAN_VOICE, "player/gasp1.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(54521, "player/gasp1.wav"), 1.0f, G->TRUE_);
		}
		// self.ad_air_finished = time + ad_WATER_AIR;
		t1 = QF(QCPP_ADDRESS(G->self, fld::ad_air_finished, 490770));
		QCPP_STOREP(QI(t1), QI(G->time + G->IID_EMPATHY_SHIELDS_));
		// self.dmg = ad_map_hazarddmg_x;
		QSETF(G->self, fld::dmg, 490772, G->ad_map_hazarddmg_x);
		// else if (self.ad_air_finished < time) { // drown!
	}
	else if (E(G->self)->ad_air_finished < G->time)
	{
		// if (self.ad_pain_finished < time) {
		if (E(G->self)->ad_pain_finished < G->time)
		{
			// self.dmg = self.dmg + ad_map_hazarddmg_x;
			QSETF(G->self, fld::dmg, 490783, E(G->self)->dmg + G->ad_map_hazarddmg_x);
			// if (self.dmg > 15) self.dmg = 10;
			if (E(G->self)->dmg > 15.0f)
			{
				QSETF(G->self, fld::dmg, 490788, 10.0f);
			}
			// ad_T_Damage (self, world, world, self.dmg, ad_DAMARMOR);
			qc::ad_T_Damage(G->self, G->world, G->world, E(G->self)->dmg, G->TRUE_);
			// self.ad_pain_finished = time + 1;
			t1 = QF(QCPP_ADDRESS(G->self, fld::ad_pain_finished, 490797));
			QCPP_STOREP(QI(t1), QI(G->time + 1.0f));
		}
		// if (!self.waterlevel) {
	}
	if (!QI(E(G->self)->waterlevel))
	{
		// if (self.flags & ad_FL_INWATER) {
		if ((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			// sound (self, ad_CHAN_BODY, "misc/outwater.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56564, "misc/outwater.wav"), 1.0f, G->TRUE_);
			// self.flags = self.flags - ad_FL_INWATER;
			QSETF(G->self, fld::flags, 490813, E(G->self)->flags - G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.watertype == ad_CONTENT_LAVA) {
	if (E(G->self)->watertype == G->CONTENT_LAVA_)
	{
		// if (self.ad_moditems & ad_IT_ARTLAVASHIELD) ad_PlayLavaShieldSound(self);
		if ((float)((int)E(G->self)->ad_moditems & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
		{
			qc::ad_PlayLavaShieldSound(G->self);
			// else {
			// if (self.ad_dmgtime < time) {
		}
		else if (E(G->self)->ad_dmgtime < G->time)
		{
			// if (self.ad_radsuit_finished > time) self.ad_dmgtime = time + 1;
			if (E(G->self)->ad_radsuit_finished > G->time)
			{
				QSETF(G->self, fld::ad_dmgtime, 490833, G->time + 1.0f);
				// else self.ad_dmgtime = time + 0.2;
			}
			else
			{
				QSETF(G->self, fld::ad_dmgtime, 490837, G->time + 0.200000003f);
				// ad_T_Damage (self, world, world, ad_map_hazarddmg_z*self.waterlevel, ad_DAMARMOR);
			}
			qc::ad_T_Damage(G->self, G->world, G->world, G->ad_map_hazarddmg_z * E(G->self)->waterlevel, G->TRUE_);
		}
		// else if (self.watertype == ad_CONTENT_SLIME) { // do damage
	}
	else if (E(G->self)->watertype == G->CONTENT_SLIME_)
	{
		// if (self.ad_dmgtime < time && self.ad_radsuit_finished < time) {
		if (E(G->self)->ad_dmgtime < G->time && E(G->self)->ad_radsuit_finished < G->time)
		{
			// self.ad_dmgtime = time + 1;
			QSETF(G->self, fld::ad_dmgtime, 490859, G->time + 1.0f);
			// ad_T_Damage (self, world, world, ad_map_hazarddmg_y*self.waterlevel, ad_DAMARMOR);
			qc::ad_T_Damage(G->self, G->world, G->world, G->ad_map_hazarddmg_y * E(G->self)->waterlevel, G->TRUE_);
		}
		// if ( !(self.flags & ad_FL_INWATER) ) {  // player enter water sound
	}
	if (!QI((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
	{
		// if (self.watertype == ad_CONTENT_LAVA)
		if (E(G->self)->watertype == G->CONTENT_LAVA_)
		{
			// sound (self, ad_CHAN_BODY, "player/inlava.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56565, "player/inlava.wav"), 1.0f, G->TRUE_);
		}
		// if (self.watertype == ad_CONTENT_WATER)
		if (E(G->self)->watertype == G->CONTENT_WATER_)
		{
			// sound (self, ad_CHAN_BODY, "player/inh2o.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56566, "player/inh2o.wav"), 1.0f, G->TRUE_);
		}
		// if (self.watertype == ad_CONTENT_SLIME)
		if (E(G->self)->watertype == G->CONTENT_SLIME_)
		{
			// sound (self, ad_CHAN_BODY, "player/slimbrn2.wav", 1, ad_ATTN_NORM);
			qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(56567, "player/slimbrn2.wav"), 1.0f, G->TRUE_);
		}
		// self.flags = self.flags + ad_FL_INWATER;
		QSETF(G->self, fld::flags, 490901, E(G->self)->flags + G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		// self.ad_dmgtime = 0;
		QSETF(G->self, fld::ad_dmgtime, 490903, 0.0f);
	}
	// if (! (self.flags & ad_FL_WATERJUMP) )
	if (!QI((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_)))
	{
		// self.velocity = self.velocity - 0.8*self.waterlevel*frametime*self.velocity;
		v0 = E(G->self)->velocity - (((0.800000012f * E(G->self)->waterlevel) * G->frametime) * E(G->self)->velocity);
		QSETV3(G->self, fld::velocity, 490915, v0);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:1610
void ad_CheckWaterJump ()
{
	QCPP_ENTERF(10425, 2);
	float t1;
	glm::vec3 ad_start, ad_end;
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_start = self.origin;
	ad_start = E(G->self)->origin;
	// ad_start_z = ad_start_z + 8;
	ad_start.z = ad_start.z + 8.0f;
	// v_forward_z = 0;
	G->v_forward.z = 0.0f;
	// normalize(v_forward);
	qbi::normalize(G->v_forward);
	// ad_end = ad_start + v_forward*24;
	ad_end = ad_start + (G->v_forward * 24.0f);
	// traceline (ad_start, ad_end, ad_TRUE, self);
	QBUILTIN(qb::traceline, ad_start, ad_end, G->TRUE_, G->self);
	// if (trace_fraction < 1) { // solid at waist
	if (G->trace_fraction < 1.0f)
	{
		// ad_start_z = ad_start_z + self.maxs_z - 8;
		ad_start.z = (ad_start.z + E(G->self)->maxs.z) - 8.0f;
		// ad_end = ad_start + v_forward*24;
		ad_end = ad_start + (G->v_forward * 24.0f);
		// self.movedir = trace_plane_normal * -50;
		QSETV3(G->self, fld::movedir, 490940, G->trace_plane_normal * -50.0f);
		// traceline (ad_start, ad_end, ad_TRUE, self);
		QBUILTIN(qb::traceline, ad_start, ad_end, G->TRUE_, G->self);
		// if (trace_fraction == 1) { // open at eye level
		if (G->trace_fraction == 1.0f)
		{
			// self.flags = self.flags | ad_FL_WATERJUMP;
			QSETF(G->self, fld::flags, 490951, (float)((int)E(G->self)->flags | (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_));
			// self.velocity_z = 225;
			QSETF(G->self, fld::velocity_z, 490953, 225.0f);
			// self.flags = self.flags - (self.flags & ad_FL_JUMPRELEASED);
			t1 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			QSETF(G->self, fld::flags, 490959, t1);
			// self.teleport_time = time + 2; // safety net
			QSETF(G->self, fld::teleport_time, 490962, G->time + 2.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:1645
void ad_ClientRespawn ()
{
	QCPP_ENTERF(10426, 2);
	// ad_rnd_ResetRandomSeed(ad_RND_NORESETDEATH);
	qc::ad_rnd_ResetRandomSeed(G->QVR_VRBITS0_HANDSTRACKED_);
	// if (coop) {
	if (G->coop != 0.0f)
	{
		// ad_CopyToBodyQue (self); // make a copy of the dead body for appearances sake
		qc::ad_CopyToBodyQue(G->self);
		// setspawnparms (self); // get the spawn parms as they were at level start
		qc::setspawnparms(G->self);
		// ad_PutClientInServer (); // respawn
		qc::ad_PutClientInServer();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (deathmatch) {
	if (G->deathmatch != 0.0f)
	{
		// ad_CopyToBodyQue (self); // make a copy of the dead body for appearances sake
		qc::ad_CopyToBodyQue(G->self);
		// ad_SetNewParms ();   // set default spawn parms
		qc::ad_SetNewParms();
		// ad_PutClientInServer (); // respawn
		qc::ad_PutClientInServer();
		// };
		QCPP_LEAVE(); return;
	}
	// else localcmd ("restart\n");
	QBUILTIN(qb::localcmd, QSTR(56537, "restart\n"));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:1665
void ad_ClientDeath ()
{
	QCPP_ENTERF(10427, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float ad_forward, t0;
	glm::vec3 v0;
	// if ((self.flags & ad_FL_ONGROUND)) {
	if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// ad_forward = vlen (self.velocity);
		ad_forward = qbi::vlen(E(G->self)->velocity);
		// ad_forward = ad_forward - 20;
		ad_forward = ad_forward - 20.0f;
		// if (ad_forward <= 0)
		if (ad_forward <= 0.0f)
		{
			// self.velocity = '0 0 0';
			QSETV3(G->self, fld::velocity, 490996, glm::vec3(0.0f, 0.0f, 0.0f));
			// else
			// self.velocity = ad_forward * normalize(self.velocity);
		}
		else
		{
			v0 = ad_forward * qbi::normalize(E(G->self)->velocity);
			QSETV3(G->self, fld::velocity, 491002, v0);
			// if (self.deadflag == ad_DEAD_DEAD) {
		}
	}
	if (E(G->self)->deadflag == G->VR_ATT_DAGGER_)
	{
		// if (self.button2 || self.button1 || self.button0) return;
		t0 = E(G->self)->button2;
		t0 = t0 || E(G->self)->button1;
		if (t0 || E(G->self)->button0)
		{
			QCPP_LEAVE(); return;
		}
		// self.deadflag = ad_DEAD_RESPAWNABLE;
		QSETF(G->self, fld::deadflag, 491015, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!self.button2 && !self.button1 && !self.button0) return;
	t0 = !E(G->self)->button2;
	if (QI(t0))
	{
		t1 = !E(G->self)->button1;
	}
	if ((t0 && t1) && !E(G->self)->button0)
	{
		QCPP_LEAVE(); return;
	}
	// self.button0 = self.button1 = self.button2 = 0;
	QSETF(G->self, fld::button2, 491030, 0.0f);
	QSETF(G->self, fld::button1, 491032, 0.0f);
	QSETF(G->self, fld::button0, 491034, 0.0f);
	// ad_ClientRespawn();
	qc::ad_ClientRespawn();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:1694
void ad_ClientKill ()
{
	QCPP_ENTERF(10428, 2);
	// bprint (self.netname);
	QBUILTIN(qb::bprint, QF(E(G->self)->netname));
	// bprint (" suicides\n");
	QBUILTIN(qb::bprint, QSTR(56539, " suicides\n"));
	// ad_set_suicide_frame ();
	qc::ad_set_suicide_frame();
	// self.modelindex = ad_modelindex_player;
	QSETF(G->self, fld::modelindex, 491043, G->ad_modelindex_player);
	// self.frags = self.frags - 2; // extra penalty
	QSETF(G->self, fld::frags, 491047, E(G->self)->frags - 2.0f);
	// ad_ClientRespawn ();
	qc::ad_ClientRespawn();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:1707
void ad_ClientConnect ()
{
	QCPP_ENTERF(10429, 2);
	// bprint (self.netname);
	QBUILTIN(qb::bprint, QF(E(G->self)->netname));
	// bprint (" entered the game\n");
	QBUILTIN(qb::bprint, QSTR(56592, " entered the game\n"));
	// if (ad_intermission_running > 0) ad_GotoNextMap ();
	if (G->ad_intermission_running > 0.0f)
	{
		qc::ad_GotoNextMap();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:1719
void ad_ClientDisconnect ()
{
	QCPP_ENTERF(10430, 2);
	// if (ad_gameover) return;
	if (G->ad_gameover != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// bprint (self.netname);
	QBUILTIN(qb::bprint, QF(E(G->self)->netname));
	// bprint (" left the game with ");
	QBUILTIN(qb::bprint, QSTR(56593, " left the game with "));
	// bprint (ftos(self.frags));
	QBUILTIN(qb::bprint, QBUILTINF(qb::ftos, E(G->self)->frags));
	// bprint (" frags\n");
	QBUILTIN(qb::bprint, QSTR(56594, " frags\n"));
	// sound (self, ad_CHAN_BODY, "player/tornoff2.wav", 1, ad_ATTN_NONE);
	qc::sound(G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(55763, "player/tornoff2.wav"), 1.0f, G->cVR_OffHand);
	// ad_set_suicide_frame ();
	qc::ad_set_suicide_frame();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client.qc:1737
void ad_ClientObituary (int ad_targ, int ad_attacker)
{
	QCPP_ENTERF(10431, 1);
	float ad_rnum, t0;
	int ad_clientstring = I(77227); // (read before written on a path: the VM's slot)
	int ad_clientstring2 = I(77228); // (read before written on a path: the VM's slot)
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// ad_rnum = random();
	ad_rnum = qbi::random();
	// if (ad_targ.flags & ad_FL_CLIENT) {
	if ((float)((int)E(ad_targ)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (ad_attacker.classname == "teledeath") {
		if (QCPP_SEQ(E(ad_attacker)->classname, QSTR(56628, "teledeath")))
		{
			// bprint (ad_targ.netname);
			QBUILTIN(qb::bprint, QF(E(ad_targ)->netname));
			// bprint (" was telefragged by ");
			QBUILTIN(qb::bprint, QSTR(56629, " was telefragged by "));
			// bprint (ad_attacker.owner.netname);
			QBUILTIN(qb::bprint, QF(E(E(ad_attacker)->owner)->netname));
			// bprint ("\n");
			QBUILTIN(qb::bprint, QSTR(53510, "\n"));
			// ad_attacker.owner.frags = ad_attacker.owner.frags + 1;
			QSETF(E(ad_attacker)->owner, fld::frags, 491102, E(E(ad_attacker)->owner)->frags + 1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_attacker.classname == "teledeath2") {
		if (QCPP_SEQ(E(ad_attacker)->classname, QSTR(56630, "teledeath2")))
		{
			// bprint ("Satan's power deflects ");
			QBUILTIN(qb::bprint, QSTR(56631, "Satan's power deflects "));
			// bprint (ad_targ.netname);
			QBUILTIN(qb::bprint, QF(E(ad_targ)->netname));
			// bprint ("'s telefrag\n");
			QBUILTIN(qb::bprint, QSTR(56632, "'s telefrag\n"));
			// ad_targ.frags = ad_targ.frags - 1;
			QSETF(ad_targ, fld::frags, 491116, E(ad_targ)->frags - 1.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_attacker.flags & ad_FL_CLIENT) {
		if ((float)((int)E(ad_attacker)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// if (ad_targ == ad_attacker) {
			if (ad_targ == ad_attacker)
			{
				// ad_attacker.frags = ad_attacker.frags - 1;
				t1 = QCPP_ADDRESS(ad_attacker, fld::frags, 491127);
				QCPP_STOREP(t1, QI(E(ad_attacker)->frags - 1.0f));
				// bprint (ad_targ.netname);
				QBUILTIN(qb::bprint, QF(E(ad_targ)->netname));
				// if (ad_targ.weapon == 64 && ad_targ.waterlevel > 1) {
				t0 = E(ad_targ)->weapon == 64.0f;
				if (QI(t0))
				{
					t1 = QI(E(ad_targ)->waterlevel > 1.0f);
				}
				if (t0 && QF(t1))
				{
					// bprint (" discharges into the water.\n");
					QBUILTIN(qb::bprint, QSTR(56633, " discharges into the water.\n"));
					// return;
					QCPP_LEAVE(); return;
				}
				// if (ad_targ.weapon == ad_IT_GRENADE_LAUNCHER)
				if (E(ad_targ)->weapon == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
				{
					// bprint (" tries to put the pin back in\n");
					QBUILTIN(qb::bprint, QSTR(56634, " tries to put the pin back in\n"));
					// return;
					QCPP_LEAVE(); return;
				}
				// bprint (" becomes bored with life\n");
				QBUILTIN(qb::bprint, QSTR(56637, " becomes bored with life\n"));
				// return;
				QCPP_LEAVE(); return;
			}
			// else if ( (teamplay == 2) && (ad_targ.team > 0)&&(ad_targ.team == ad_attacker.team) ) {
			t0 = G->teamplay == 2.0f;
			if (QI(t0))
			{
				t1 = QI(E(ad_targ)->team > 0.0f);
			}
			t0 = t0 && QF(t1);
			if (QI(t0))
			{
				t1 = QI(E(ad_targ)->team == E(ad_attacker)->team);
			}
			if (t0 && QF(t1))
			{
				// if (ad_rnum < 0.25) ad_clientstring = " mows down a teammate\n";
				if (ad_rnum < 0.25f)
				{
					ad_clientstring = QSTR(56639, " mows down a teammate\n");
					// else if (ad_rnum < 0.50) ad_clientstring = " checks his glasses\n";
				}
				else if (ad_rnum < 0.5f)
				{
					ad_clientstring = QSTR(56640, " checks his glasses\n");
					// else if (ad_rnum < 0.75) ad_clientstring = " gets a frag for the other team\n";
				}
				else if (ad_rnum < 0.75f)
				{
					ad_clientstring = QSTR(56641, " gets a frag for the other team\n");
					// else ad_clientstring = " loses another friend\n";
				}
				else
				{
					ad_clientstring = QSTR(56642, " loses another friend\n");
					// bprint (ad_attacker.netname);
				}
				QBUILTIN(qb::bprint, QF(E(ad_attacker)->netname));
				// bprint (ad_clientstring);
				QBUILTIN(qb::bprint, ad_clientstring);
				// ad_attacker.frags = ad_attacker.frags - 1;
				QSETF(ad_attacker, fld::frags, 491180, E(ad_attacker)->frags - 1.0f);
				// return;
				QCPP_LEAVE(); return;
			}
			// ad_attacker.frags = ad_attacker.frags + 1;
			QSETF(ad_attacker, fld::frags, 491185, E(ad_attacker)->frags + 1.0f);
			// ad_rnum = ad_attacker.weapon;
			ad_rnum = E(ad_attacker)->weapon;
			// if (ad_rnum == ad_IT_AXE) {
			if (ad_rnum == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
			{
				// ad_clientstring = " was ax-murdered by ";
				ad_clientstring = QSTR(56615, " was ax-murdered by ");
				// ad_clientstring2 = "\n";
				ad_clientstring2 = QSTR(53510, "\n");
			}
			// if (ad_rnum == ad_IT_SHOTGUN) {
			if (ad_rnum == G->TRUE_)
			{
				// ad_clientstring = " chewed on ";
				ad_clientstring = QSTR(56616, " chewed on ");
				// ad_clientstring2 = "'s boomstick\n";
				ad_clientstring2 = QSTR(56617, "'s boomstick\n");
			}
			// if (ad_rnum == ad_IT_SUPER_SHOTGUN) {
			if (ad_rnum == G->VR_ATT_DAGGER_)
			{
				// ad_clientstring = " ate 2 loads of ";
				ad_clientstring = QSTR(56618, " ate 2 loads of ");
				// ad_clientstring2 = "'s buckshot\n";
				ad_clientstring2 = QSTR(56619, "'s buckshot\n");
			}
			// if (ad_rnum == ad_IT_NAILGUN) {
			if (ad_rnum == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
			{
				// ad_clientstring = " was nailed by ";
				ad_clientstring = QSTR(56620, " was nailed by ");
				// ad_clientstring2 = "\n";
				ad_clientstring2 = QSTR(53510, "\n");
			}
			// if (ad_rnum == ad_IT_SUPER_NAILGUN) {
			if (ad_rnum == G->FL_CLIENT_)
			{
				// ad_clientstring = " was punctured by ";
				ad_clientstring = QSTR(56621, " was punctured by ");
				// ad_clientstring2 = "\n";
				ad_clientstring2 = QSTR(53510, "\n");
			}
			// if (ad_rnum == ad_IT_GRENADE_LAUNCHER) {
			if (ad_rnum == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
			{
				// ad_clientstring = " eats ";
				ad_clientstring = QSTR(56622, " eats ");
				// ad_clientstring2 = "'s pineapple\n";
				ad_clientstring2 = QSTR(56623, "'s pineapple\n");
				// if (ad_targ.health < -40) {
				if (E(ad_targ)->health < -40.0f)
				{
					// ad_clientstring = " was gibbed by ";
					ad_clientstring = QSTR(56650, " was gibbed by ");
					// ad_clientstring2 = "'s grenade\n";
					ad_clientstring2 = QSTR(56651, "'s grenade\n");
				}
				// if (ad_rnum == ad_IT_ROCKET_LAUNCHER) {
			}
			if (ad_rnum == G->FL_MONSTER_)
			{
				// ad_clientstring = " rides ";
				ad_clientstring = QSTR(56624, " rides ");
				// ad_clientstring2 = "'s rocket\n";
				ad_clientstring2 = QSTR(56625, "'s rocket\n");
				// if (ad_targ.health < -40) {
				if (E(ad_targ)->health < -40.0f)
				{
					// ad_clientstring = " was gibbed by ";
					ad_clientstring = QSTR(56650, " was gibbed by ");
					// ad_clientstring2 = "'s rocket\n" ;
					ad_clientstring2 = QSTR(56625, "'s rocket\n");
				}
				// if (ad_rnum == ad_IT_LIGHTNING) {
			}
			if (ad_rnum == G->QVR_VRBITS0_OFFHAND_RELOADING_)
			{
				// ad_clientstring = " accepts ";
				ad_clientstring = QSTR(56626, " accepts ");
				// if (ad_attacker.waterlevel > 1) ad_clientstring2 = "'s discharge\n";
				if (E(ad_attacker)->waterlevel > 1.0f)
				{
					ad_clientstring2 = QSTR(56652, "'s discharge\n");
					// else ad_clientstring2 = "'s shaft\n";
				}
				else
				{
					ad_clientstring2 = QSTR(56627, "'s shaft\n");
					// bprint (ad_targ.netname);
				}
			}
			QBUILTIN(qb::bprint, QF(E(ad_targ)->netname));
			// bprint (ad_clientstring);
			QBUILTIN(qb::bprint, ad_clientstring);
			// bprint (ad_attacker.netname);
			QBUILTIN(qb::bprint, QF(E(ad_attacker)->netname));
			// bprint (ad_clientstring2);
			QBUILTIN(qb::bprint, ad_clientstring2);
			// return;
			QCPP_LEAVE(); return;
		}
		// ad_targ.frags = ad_targ.frags - 1;
		t1 = QCPP_ADDRESS(ad_targ, fld::frags, 491246);
		QCPP_STOREP(t1, QI(E(ad_targ)->frags - 1.0f));
		// bprint (ad_targ.netname);
		QBUILTIN(qb::bprint, QF(E(ad_targ)->netname));
		// if (ad_attacker.ad_bossflag > 0 || ad_attacker.flags & ad_FL_MONSTER) {
		t0 = E(ad_attacker)->ad_bossflag > 0.0f;
		if (!QI(t0))
		{
			t1 = QI((float)((int)E(ad_attacker)->flags & (int)G->FL_MONSTER_));
		}
		if (t0 || QF(t1))
		{
			// if (ad_attacker.ad_deathstring != "") bprint (ad_attacker.ad_deathstring);
			if (QI(QCPP_SNE(E(ad_attacker)->ad_deathstring, QSTR(53425, ""))))
			{
				QBUILTIN(qb::bprint, QF(E(ad_attacker)->ad_deathstring));
				// return;
				QCPP_LEAVE(); return;
			}
			// else bprint(" was killed by Quake!\n");
			QBUILTIN(qb::bprint, QSTR(67904, " was killed by Quake!\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// if (ad_attacker.solid == ad_SOLID_BSP && ad_attacker != world) bprint (" was squished\n");
		if ((E(ad_attacker)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && (ad_attacker != G->world))
		{
			QBUILTIN(qb::bprint, QSTR(56669, " was squished\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_EXPLO_BOX) bprint (" blew up\n");
		if (E(ad_attacker)->ad_classtype == G->ad_CT_EXPLO_BOX)
		{
			QBUILTIN(qb::bprint, QSTR(56668, " blew up\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_SPIKESHOOTER) bprint (" did not stick around\n");
		if (E(ad_attacker)->ad_classtype == G->ad_CT_SPIKESHOOTER)
		{
			QBUILTIN(qb::bprint, QSTR(67905, " did not stick around\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_GRENADESHOOTER) bprint (" was pineappled\n");
		if (E(ad_attacker)->ad_classtype == G->ad_CT_GRENADESHOOTER)
		{
			QBUILTIN(qb::bprint, QSTR(67906, " was pineappled\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_ROCKETSHOOTER) bprint (" was blasted\n");
		if (E(ad_attacker)->ad_classtype == G->ad_CT_ROCKETSHOOTER)
		{
			QBUILTIN(qb::bprint, QSTR(67907, " was blasted\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_LIGHTSHOOTER) bprint (" was struck down\n");
		if (E(ad_attacker)->ad_classtype == G->ad_CT_LIGHTSHOOTER)
		{
			QBUILTIN(qb::bprint, QSTR(67908, " was struck down\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_GASSHOOTER) bprint (" was burnt to a crisp\n");
		if (E(ad_attacker)->ad_classtype == G->ad_CT_GASSHOOTER)
		{
			QBUILTIN(qb::bprint, QSTR(67909, " was burnt to a crisp\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_PENDULUM) bprint (" was cleaved in two\n");
		if (E(ad_attacker)->ad_classtype == G->ad_CT_PENDULUM)
		{
			QBUILTIN(qb::bprint, QSTR(56613, " was cleaved in two\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_SAWBLADE) bprint (" was sliced to pieces\n");
		if (E(ad_attacker)->ad_classtype == G->ad_CT_SAWBLADE)
		{
			QBUILTIN(qb::bprint, QSTR(56614, " was sliced to pieces\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_FIREBALL) bprint (" ate a lavaball\n");
		if (E(ad_attacker)->ad_classtype == G->ad_CT_FIREBALL)
		{
			QBUILTIN(qb::bprint, QSTR(56609, " ate a lavaball\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_TRIGLEVEL) bprint (" tried to leave\n");
		if (E(ad_attacker)->ad_classtype == G->ad_CT_TRIGLEVEL)
		{
			QBUILTIN(qb::bprint, QSTR(56610, " tried to leave\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (ad_targ.watertype == -3) {
		if (E(ad_targ)->watertype == -3.0f)
		{
			// if (random() < 0.5) bprint (" sleeps with the fishes\n");
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QBUILTIN(qb::bprint, QSTR(56677, " sleeps with the fishes\n"));
				// else bprint (" sucks it down\n");
				goto s491420;
			}
			QBUILTIN(qb::bprint, QSTR(56678, " sucks it down\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (ad_targ.watertype == -4) {
		if (E(ad_targ)->watertype == -4.0f)
		{
			// if (random() < 0.5) bprint (" gulped a load of slime\n");
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QBUILTIN(qb::bprint, QSTR(56679, " gulped a load of slime\n"));
				// else bprint (" can't exist on slime alone\n");
				goto s491420;
			}
			QBUILTIN(qb::bprint, QSTR(56680, " can't exist on slime alone\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (ad_targ.watertype == -5) {
		if (E(ad_targ)->watertype == -5.0f)
		{
			// if (ad_targ.health < -15) bprint (" burst into flames\n");
			if (E(ad_targ)->health < -15.0f)
			{
				QBUILTIN(qb::bprint, QSTR(56682, " burst into flames\n"));
				// else if (random() < 0.5) bprint (" turned into hot slag\n");
				goto s491420;
			}
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				QBUILTIN(qb::bprint, QSTR(56683, " turned into hot slag\n"));
				// else bprint (" visits the Volcano God\n");
				goto s491420;
			}
			QBUILTIN(qb::bprint, QSTR(56684, " visits the Volcano God\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (ad_targ.ad_burning) bprint (" was burnt to a crisp\n");
		if (E(ad_targ)->ad_burning != 0.0f)
		{
			QBUILTIN(qb::bprint, QSTR(67909, " was burnt to a crisp\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (ad_targ.ad_poisoned) bprint (" was poisoned\n");
		if (E(ad_targ)->ad_poisoned != 0.0f)
		{
			QBUILTIN(qb::bprint, QSTR(67910, " was poisoned\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (ad_targ.ad_bleeding) bprint (" bled to death\n");
		if (E(ad_targ)->ad_bleeding != 0.0f)
		{
			QBUILTIN(qb::bprint, QSTR(67911, " bled to death\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if(ad_targ.deathtype == "loadingevil") {
		if (QCPP_SEQ(E(ad_targ)->deathtype, QSTR(67899, "loadingevil")))
		{
			// ad_targ.deathtype = ad_string_null;
			QSETI(ad_targ, fld::deathtype, 491397, G->ad_string_null);
			// bprint (" is too EVIL to live again!\n");
			QBUILTIN(qb::bprint, QSTR(67912, " is too EVIL to live again!\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (ad_targ.deathtype == "falling") {
		if (QCPP_SEQ(E(ad_targ)->deathtype, QSTR(56575, "falling")))
		{
			// ad_targ.deathtype = ad_string_null;
			QSETI(ad_targ, fld::deathtype, 491405, G->ad_string_null);
			// bprint (" fell to his death\n");
			QBUILTIN(qb::bprint, QSTR(56670, " fell to his death\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// else if (ad_targ.ad_touchedvoid) {
		if (E(ad_targ)->ad_touchedvoid != 0.0f)
		{
			// ad_targ.deathtype = ad_string_null;
			QSETI(ad_targ, fld::deathtype, 491413, G->ad_string_null);
			// bprint (" touched the void\n");
			QBUILTIN(qb::bprint, QSTR(67913, " touched the void\n"));
			// };
			QCPP_LEAVE(); return;
		}
		// bprint (" is dead Jim!\n");
		QBUILTIN(qb::bprint, QSTR(67914, " is dead Jim!\n"));
	}
	// };
s491420:
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_SetNewParms ()
{
	float *const qg = qcvm->globals;
	qc::ad_SetNewParms ();
	QCPP_DONEG();
}
void ad_SetChangeParms ()
{
	float *const qg = qcvm->globals;
	qc::ad_SetChangeParms ();
	QCPP_DONEG();
}
void ad_DecodeWorldParms ()
{
	float *const qg = qcvm->globals;
	qc::ad_DecodeWorldParms ();
	QCPP_DONEG();
}
void ad_SyncModInventory ()
{
	float *const qg = qcvm->globals;
	qc::ad_SyncModInventory ();
	QCPP_DONEG();
}
void ad_DecodeLevelParms ()
{
	float *const qg = qcvm->globals;
	qc::ad_DecodeLevelParms ();
	QCPP_DONEG();
}
void ad_GotoNextMap ()
{
	float *const qg = qcvm->globals;
	qc::ad_GotoNextMap ();
	QCPP_DONEG();
}
void ad_NextLevel ()
{
	float *const qg = qcvm->globals;
	qc::ad_NextLevel ();
	QCPP_DONEG();
}
void ad_CheckRules ()
{
	float *const qg = qcvm->globals;
	qc::ad_CheckRules ();
	QCPP_DONEG();
}
void ad_SetupSpawnCoopLocations ()
{
	float *const qg = qcvm->globals;
	qc::ad_SetupSpawnCoopLocations ();
	QCPP_DONEG();
}
void ad_SelectSpawnPoint ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::ad_SelectSpawnPoint ();
}
void ad_PutClientInServer ()
{
	float *const qg = qcvm->globals;
	qc::ad_PutClientInServer ();
	QCPP_DONEG();
}
void ad_Client_LadderSounds ()
{
	float *const qg = qcvm->globals;
	qc::ad_Client_LadderSounds (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_PlayerPreThink ()
{
	float *const qg = qcvm->globals;
	qc::ad_PlayerPreThink ();
	QCPP_DONEG();
}
void ad_PlayerPostThink ()
{
	float *const qg = qcvm->globals;
	qc::ad_PlayerPostThink ();
	QCPP_DONEG();
}
void ad_PlayerJump ()
{
	float *const qg = qcvm->globals;
	qc::ad_PlayerJump ();
	QCPP_DONEG();
}
void ad_WaterMove ()
{
	float *const qg = qcvm->globals;
	qc::ad_WaterMove ();
	QCPP_DONEG();
}
void ad_CheckWaterJump ()
{
	float *const qg = qcvm->globals;
	qc::ad_CheckWaterJump ();
	QCPP_DONEG();
}
void ad_ClientRespawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_ClientRespawn ();
	QCPP_DONEG();
}
void ad_ClientDeath ()
{
	float *const qg = qcvm->globals;
	qc::ad_ClientDeath ();
	QCPP_DONEG();
}
void ad_ClientKill ()
{
	float *const qg = qcvm->globals;
	qc::ad_ClientKill ();
	QCPP_DONEG();
}
void ad_ClientConnect ()
{
	float *const qg = qcvm->globals;
	qc::ad_ClientConnect ();
	QCPP_DONEG();
}
void ad_ClientDisconnect ()
{
	float *const qg = qcvm->globals;
	qc::ad_ClientDisconnect ();
	QCPP_DONEG();
}
void ad_ClientObituary ()
{
	float *const qg = qcvm->globals;
	qc::ad_ClientObituary (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct
