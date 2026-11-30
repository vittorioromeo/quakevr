// ad_mon_bossidchthon.cpp -- the game code of QuakeC's ad/ad_mon_bossidchthon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_bossidchthon.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_func.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_bossidchthon.h"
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
constexpr int target = 90;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int particleeffectnum = 9676;
constexpr int dprint = 22;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int vectoyaw = 12;
constexpr int remove = 14;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_idchthon_tracking = 18526;
constexpr int ad_idchthon_idle1 = 18527;
constexpr int ad_idchthon_idle2 = 18528;
constexpr int ad_idchthon_idle3 = 18529;
constexpr int ad_idchthon_idle4 = 18530;
constexpr int ad_idchthon_idle5 = 18531;
constexpr int ad_idchthon_idle6 = 18532;
constexpr int ad_idchthon_idle7 = 18533;
constexpr int ad_idchthon_idle8 = 18534;
constexpr int ad_idchthon_idle9 = 18535;
constexpr int ad_idchthon_idle10 = 18536;
constexpr int ad_idchthon_idle11 = 18537;
constexpr int ad_idchthon_idle12 = 18538;
constexpr int ad_idchthon_idle13 = 18539;
constexpr int ad_idchthon_idle14 = 18540;
constexpr int ad_idchthon_idle15 = 18541;
constexpr int ad_idchthon_idle16 = 18542;
constexpr int ad_idchthon_idle17 = 18543;
constexpr int ad_idchthon_idle18 = 18544;
constexpr int ad_idchthon_idle19 = 18545;
constexpr int ad_idchthon_idle20 = 18546;
constexpr int ad_idchthon_idle21 = 18547;
constexpr int ad_idchthon_idle22 = 18548;
constexpr int ad_idchthon_idle23 = 18549;
constexpr int ad_idchthon_idle24 = 18550;
constexpr int ad_idchthon_idle25 = 18551;
constexpr int ad_idchthon_idle26 = 18552;
constexpr int ad_idchthon_idle27 = 18553;
constexpr int ad_idchthon_idle28 = 18554;
constexpr int ad_idchthon_idle29 = 18555;
constexpr int ad_idchthon_idle30 = 18556;
constexpr int ad_idchthon_idle31 = 18557;
constexpr int ad_idchthon_missile = 18558;
constexpr int ad_idchthon_face = 18559;
constexpr int ad_idchthon_missile1 = 18560;
constexpr int ad_idchthon_missile2 = 18561;
constexpr int ad_idchthon_missile3 = 18562;
constexpr int ad_idchthon_missile4 = 18563;
constexpr int ad_idchthon_missile5 = 18564;
constexpr int ad_idchthon_missile6 = 18565;
constexpr int ad_idchthon_missile7 = 18566;
constexpr int ad_idchthon_missile8 = 18567;
constexpr int ad_idchthon_missile9 = 18568;
constexpr int ad_idchthon_missile10 = 18569;
constexpr int ad_idchthon_missile11 = 18570;
constexpr int ad_idchthon_missile12 = 18571;
constexpr int ad_idchthon_missile13 = 18572;
constexpr int ad_idchthon_missile14 = 18573;
constexpr int ad_idchthon_missile15 = 18574;
constexpr int ad_idchthon_missile16 = 18575;
constexpr int ad_idchthon_missile17 = 18576;
constexpr int ad_idchthon_missile18 = 18577;
constexpr int ad_idchthon_missile19 = 18578;
constexpr int ad_idchthon_missile20 = 18579;
constexpr int ad_idchthon_missile21 = 18580;
constexpr int ad_idchthon_missile22 = 18581;
constexpr int ad_idchthon_missile23 = 18582;
constexpr int ad_idchthon_rise1 = 18583;
constexpr int ad_idchthon_rise2 = 18584;
constexpr int ad_idchthon_rise3 = 18585;
constexpr int ad_idchthon_rise4 = 18586;
constexpr int ad_idchthon_rise5 = 18587;
constexpr int ad_idchthon_rise6 = 18588;
constexpr int ad_idchthon_rise7 = 18589;
constexpr int ad_idchthon_rise8 = 18590;
constexpr int ad_idchthon_rise9 = 18591;
constexpr int ad_idchthon_rise10 = 18592;
constexpr int ad_idchthon_rise11 = 18593;
constexpr int ad_idchthon_rise12 = 18594;
constexpr int ad_idchthon_rise13 = 18595;
constexpr int ad_idchthon_rise14 = 18596;
constexpr int ad_idchthon_rise15 = 18597;
constexpr int ad_idchthon_rise16 = 18598;
constexpr int ad_idchthon_rise17 = 18599;
constexpr int ad_idchthon_awake = 18600;
constexpr int ad_idchthon_shocka1 = 18601;
constexpr int ad_idchthon_shocka2 = 18602;
constexpr int ad_idchthon_shocka3 = 18603;
constexpr int ad_idchthon_shocka4 = 18604;
constexpr int ad_idchthon_shocka5 = 18605;
constexpr int ad_idchthon_shocka6 = 18606;
constexpr int ad_idchthon_shocka7 = 18607;
constexpr int ad_idchthon_shocka8 = 18608;
constexpr int ad_idchthon_shocka9 = 18609;
constexpr int ad_idchthon_shocka10 = 18610;
constexpr int ad_idchthon_shockb1 = 18611;
constexpr int ad_idchthon_shockb2 = 18612;
constexpr int ad_idchthon_shockb3 = 18613;
constexpr int ad_idchthon_shockb4 = 18614;
constexpr int ad_idchthon_shockb5 = 18615;
constexpr int ad_idchthon_shockb6 = 18616;
constexpr int ad_idchthon_shockb7 = 18617;
constexpr int ad_idchthon_shockb8 = 18618;
constexpr int ad_idchthon_shockb9 = 18619;
constexpr int ad_idchthon_shockb10 = 18620;
constexpr int ad_idchthon_shockc1 = 18621;
constexpr int ad_idchthon_shockc2 = 18622;
constexpr int ad_idchthon_shockc3 = 18623;
constexpr int ad_idchthon_shockc4 = 18624;
constexpr int ad_idchthon_shockc5 = 18625;
constexpr int ad_idchthon_shockc6 = 18626;
constexpr int ad_idchthon_shockc7 = 18627;
constexpr int ad_idchthon_shockc8 = 18628;
constexpr int ad_idchthon_shockc9 = 18629;
constexpr int ad_idchthon_shockc10 = 18630;
constexpr int ad_lightning_fire = 18631;
constexpr int ad_lightning_use = 18632;
constexpr int ad_idchthon_death1 = 18633;
constexpr int ad_idchthon_death2 = 18634;
constexpr int ad_idchthon_death3 = 18635;
constexpr int ad_idchthon_death4 = 18636;
constexpr int ad_idchthon_death5 = 18637;
constexpr int ad_idchthon_death6 = 18638;
constexpr int ad_idchthon_death7 = 18639;
constexpr int ad_idchthon_death8 = 18640;
constexpr int ad_idchthon_death9 = 18641;
constexpr int ad_idchthon_death10 = 18642;
constexpr int ad_monster_boss = 18643;
constexpr int ad_event_lightning = 18644;
constexpr int ad_teleporttrain_target = 18645;
constexpr int ad_teleporttrain_next = 18646;
constexpr int ad_misc_teleporttrain = 18647;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_bossidchthon.qc:36
void ad_idchthon_tracking ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_tracking, 2);
	// if (!self.enemy) {
	if (!E(G->self)->enemy)
	{
		// self.enemy = find(world, classname, "player");
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		game::self ().set (&qfields::enemy, Ent (I(OFS_RETURN)));
		// if (!self.enemy) self.enemy = world;
		if (!E(G->self)->enemy)
		{
			game::self ().set (&qfields::enemy, G->world);
		}
		// if (self.enemy.flags & ad_FL_NOTARGET) self.enemy = world;
	}
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
		// else if (self.enemy.items & ad_IT_INVISIBILITY) self.enemy = world;
	}
	else if ((float)((int)E(E(G->self)->enemy)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
		// else if (ad_intermission_running > 0) self.enemy = world;
	}
	else if (G->ad_intermission_running > 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
		// else if (ad_cinematic_running > 0) self.enemy = world;
	}
	else if (G->ad_cinematic_running > 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
		// else if (self.enemy.health < 1) self.enemy = world;
	}
	else if (E(E(G->self)->enemy)->health < 1.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
	}
	// if (self.enemy) self.ad_th_missile();
	if (E(G->self)->enemy)
	{
		QCALLD(E(G->self)->ad_th_missile);
	}
	// };
}

// ad/ad_mon_bossidchthon.qc:54
void ad_idchthon_idle1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle1, 2);
	// void() ad_idchthon_idle1 =[ $walk1, ad_idchthon_idle2 ] {ad_idchthon_tracking();};
	QCPP_STATE(17.0f, G->ad_idchthon_idle2);
	QCPP_CALL(600473, 0, qct::ad_idchthon_tracking);
}

// ad/ad_mon_bossidchthon.qc:55
void ad_idchthon_idle2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle2, 2);
	// void() ad_idchthon_idle2 =[ $walk2, ad_idchthon_idle3 ] {};
	QCPP_STATE(18.0f, G->ad_idchthon_idle3);
}

// ad/ad_mon_bossidchthon.qc:56
void ad_idchthon_idle3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle3, 2);
	// void() ad_idchthon_idle3 =[ $walk3, ad_idchthon_idle4 ] {};
	QCPP_STATE(19.0f, G->ad_idchthon_idle4);
}

// ad/ad_mon_bossidchthon.qc:57
void ad_idchthon_idle4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle4, 2);
	// void() ad_idchthon_idle4 =[ $walk4, ad_idchthon_idle5 ] {};
	QCPP_STATE(20.0f, G->ad_idchthon_idle5);
}

// ad/ad_mon_bossidchthon.qc:58
void ad_idchthon_idle5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle5, 2);
	// void() ad_idchthon_idle5 =[ $walk5, ad_idchthon_idle6 ] {};
	QCPP_STATE(21.0f, G->ad_idchthon_idle6);
}

// ad/ad_mon_bossidchthon.qc:59
void ad_idchthon_idle6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle6, 2);
	// void() ad_idchthon_idle6 =[ $walk6, ad_idchthon_idle7 ] {};
	QCPP_STATE(22.0f, G->ad_idchthon_idle7);
}

// ad/ad_mon_bossidchthon.qc:60
void ad_idchthon_idle7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle7, 2);
	// void() ad_idchthon_idle7 =[ $walk7, ad_idchthon_idle8 ] {};
	QCPP_STATE(23.0f, G->ad_idchthon_idle8);
}

// ad/ad_mon_bossidchthon.qc:61
void ad_idchthon_idle8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle8, 2);
	// void() ad_idchthon_idle8 =[ $walk8, ad_idchthon_idle9 ] {};
	QCPP_STATE(24.0f, G->ad_idchthon_idle9);
}

// ad/ad_mon_bossidchthon.qc:62
void ad_idchthon_idle9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle9, 2);
	// void() ad_idchthon_idle9 =[ $walk9, ad_idchthon_idle10 ] {};
	QCPP_STATE(25.0f, G->ad_idchthon_idle10);
}

// ad/ad_mon_bossidchthon.qc:63
void ad_idchthon_idle10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle10, 2);
	// void() ad_idchthon_idle10 =[ $walk10, ad_idchthon_idle11 ] {ad_idchthon_tracking();};
	QCPP_STATE(26.0f, G->ad_idchthon_idle11);
	QCPP_CALL(600492, 0, qct::ad_idchthon_tracking);
}

// ad/ad_mon_bossidchthon.qc:64
void ad_idchthon_idle11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle11, 2);
	// void() ad_idchthon_idle11 =[ $walk11, ad_idchthon_idle12 ] {};
	QCPP_STATE(27.0f, G->ad_idchthon_idle12);
}

// ad/ad_mon_bossidchthon.qc:65
void ad_idchthon_idle12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle12, 2);
	// void() ad_idchthon_idle12 =[ $walk12, ad_idchthon_idle13 ] {};
	QCPP_STATE(28.0f, G->ad_idchthon_idle13);
}

// ad/ad_mon_bossidchthon.qc:66
void ad_idchthon_idle13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle13, 2);
	// void() ad_idchthon_idle13 =[ $walk13, ad_idchthon_idle14 ] {};
	QCPP_STATE(29.0f, G->ad_idchthon_idle14);
}

// ad/ad_mon_bossidchthon.qc:67
void ad_idchthon_idle14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle14, 2);
	// void() ad_idchthon_idle14 =[ $walk14, ad_idchthon_idle15 ] {};
	QCPP_STATE(30.0f, G->ad_idchthon_idle15);
}

// ad/ad_mon_bossidchthon.qc:68
void ad_idchthon_idle15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle15, 2);
	// void() ad_idchthon_idle15 =[ $walk15, ad_idchthon_idle16 ] {};
	QCPP_STATE(31.0f, G->ad_idchthon_idle16);
}

// ad/ad_mon_bossidchthon.qc:69
void ad_idchthon_idle16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle16, 2);
	// void() ad_idchthon_idle16 =[ $walk16, ad_idchthon_idle17 ] {};
	QCPP_STATE(32.0f, G->ad_idchthon_idle17);
}

// ad/ad_mon_bossidchthon.qc:70
void ad_idchthon_idle17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle17, 2);
	// void() ad_idchthon_idle17 =[ $walk17, ad_idchthon_idle18 ] {};
	QCPP_STATE(33.0f, G->ad_idchthon_idle18);
}

// ad/ad_mon_bossidchthon.qc:71
void ad_idchthon_idle18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle18, 2);
	// void() ad_idchthon_idle18 =[ $walk18, ad_idchthon_idle19 ] {};
	QCPP_STATE(34.0f, G->ad_idchthon_idle19);
}

// ad/ad_mon_bossidchthon.qc:72
void ad_idchthon_idle19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle19, 2);
	// void() ad_idchthon_idle19 =[ $walk19, ad_idchthon_idle20 ] {};
	QCPP_STATE(35.0f, G->ad_idchthon_idle20);
}

// ad/ad_mon_bossidchthon.qc:73
void ad_idchthon_idle20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle20, 2);
	// void() ad_idchthon_idle20 =[ $walk20, ad_idchthon_idle21 ] {};
	QCPP_STATE(36.0f, G->ad_idchthon_idle21);
}

// ad/ad_mon_bossidchthon.qc:74
void ad_idchthon_idle21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle21, 2);
	// void() ad_idchthon_idle21 =[ $walk21, ad_idchthon_idle22 ] {ad_idchthon_tracking();};
	QCPP_STATE(37.0f, G->ad_idchthon_idle22);
	QCPP_CALL(600515, 0, qct::ad_idchthon_tracking);
}

// ad/ad_mon_bossidchthon.qc:75
void ad_idchthon_idle22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle22, 2);
	// void() ad_idchthon_idle22 =[ $walk22, ad_idchthon_idle23 ] {};
	QCPP_STATE(38.0f, G->ad_idchthon_idle23);
}

// ad/ad_mon_bossidchthon.qc:76
void ad_idchthon_idle23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle23, 2);
	// void() ad_idchthon_idle23 =[ $walk23, ad_idchthon_idle24 ] {};
	QCPP_STATE(39.0f, G->ad_idchthon_idle24);
}

// ad/ad_mon_bossidchthon.qc:77
void ad_idchthon_idle24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle24, 2);
	// void() ad_idchthon_idle24 =[ $walk24, ad_idchthon_idle25 ] {};
	QCPP_STATE(40.0f, G->ad_idchthon_idle25);
}

// ad/ad_mon_bossidchthon.qc:78
void ad_idchthon_idle25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle25, 2);
	// void() ad_idchthon_idle25 =[ $walk25, ad_idchthon_idle26 ] {};
	QCPP_STATE(41.0f, G->ad_idchthon_idle26);
}

// ad/ad_mon_bossidchthon.qc:79
void ad_idchthon_idle26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle26, 2);
	// void() ad_idchthon_idle26 =[ $walk26, ad_idchthon_idle27 ] {};
	QCPP_STATE(42.0f, G->ad_idchthon_idle27);
}

// ad/ad_mon_bossidchthon.qc:80
void ad_idchthon_idle27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle27, 2);
	// void() ad_idchthon_idle27 =[ $walk27, ad_idchthon_idle28 ] {};
	QCPP_STATE(43.0f, G->ad_idchthon_idle28);
}

// ad/ad_mon_bossidchthon.qc:81
void ad_idchthon_idle28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle28, 2);
	// void() ad_idchthon_idle28 =[ $walk28, ad_idchthon_idle29 ] {};
	QCPP_STATE(44.0f, G->ad_idchthon_idle29);
}

// ad/ad_mon_bossidchthon.qc:82
void ad_idchthon_idle29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle29, 2);
	// void() ad_idchthon_idle29 =[ $walk29, ad_idchthon_idle30 ] {};
	QCPP_STATE(45.0f, G->ad_idchthon_idle30);
}

// ad/ad_mon_bossidchthon.qc:83
void ad_idchthon_idle30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle30, 2);
	// void() ad_idchthon_idle30 =[ $walk30, ad_idchthon_idle31 ] {};
	QCPP_STATE(46.0f, G->ad_idchthon_idle31);
}

// ad/ad_mon_bossidchthon.qc:84
void ad_idchthon_idle31 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_idle31, 2);
	// void() ad_idchthon_idle31 =[ $walk31, ad_idchthon_idle1 ] {ad_idchthon_tracking();};
	QCPP_STATE(47.0f, G->ad_idchthon_idle1);
	QCPP_CALL(600536, 0, qct::ad_idchthon_tracking);
}

// ad/ad_mon_bossidchthon.qc:88
void ad_idchthon_missile (glm::vec3 ad_orgofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile, 3);
	float ad_projlen;
	int t2 = I(86474); // (read before written on a path: the VM's slot)
	int t1;
	glm::vec3 ad_offang, ad_org, ad_vec, ad_dir, ad_mdest, ad_avel, v0;
	// if (!self.enemy || self.enemy.health < 1 ||
	t1 = QI(QCPP_ENOT(E(G->self)->enemy));
	if (!t1)
	{
		t2 = QI(E(E(G->self)->enemy)->health < 1.0f);
	}
	t1 = QI(QF(t1) || QF(t2));
	// ad_intermission_running > 0 || ad_cinematic_running > 0) {
	t1 = QI(QF(t1) || (G->ad_intermission_running > 0.0f));
	if (QF(t1) || (G->ad_cinematic_running > 0.0f))
	{
		// self.ad_th_stand();
		QCALLD(E(G->self)->ad_th_stand);
		// return;
		return;
	}
	// sound (self, ad_CHAN_WEAPON, "chthon/attack1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(69985, "chthon/attack1.wav"), 1.0f, G->TRUE_);
	// ad_offang = vectoangles (self.enemy.origin - self.origin);
	ad_offang = QBUILTINV(qb::vectoangles, E(E(G->self)->enemy)->origin - E(G->self)->origin);
	// makevectors (ad_offang);
	QBUILTIN(qb::makevectors, ad_offang);
	// ad_org = self.origin + ad_orgofs_x*v_forward + ad_orgofs_y*v_right + ad_orgofs_z*'0 0 1';
	v0 = E(G->self)->origin + (ad_orgofs.x * G->v_forward);
	v0 = v0 + (ad_orgofs.y * G->v_right);
	ad_org = v0 + (ad_orgofs.z * glm::vec3(0.0f, 0.0f, 1.0f));
	// self.ad_attack_speed = 300;
	game::self ().set (&qfields::ad_attack_speed, 300.0f);
	// if (ad_skill > ad_SKILL_NORMAL) {
	if (G->ad_skill > G->TRUE_)
	{
		// ad_projlen = vlen(self.enemy.origin - ad_org) / self.ad_attack_speed;
		ad_projlen = qbi::vlen(E(E(G->self)->enemy)->origin - ad_org) / E(G->self)->ad_attack_speed;
		// ad_vec = self.enemy.velocity;
		ad_vec = E(E(G->self)->enemy)->velocity;
		// ad_vec_z = 0;
		ad_vec.z = 0.0f;
		// ad_mdest = self.enemy.origin + ad_projlen * ad_vec;
		ad_mdest = E(E(G->self)->enemy)->origin + (ad_projlen * ad_vec);
		// else ad_mdest = self.enemy.origin;
	}
	else
	{
		ad_mdest = E(E(G->self)->enemy)->origin;
		// ad_dir = normalize (ad_mdest - ad_org);
	}
	ad_dir = qbi::normalize(ad_mdest - ad_org);
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Missile (ad_org, ad_dir, ad_avel, ad_CT_PROJ_LAVA, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_LAVA, E(G->self)->ad_attack_speed);
	// };
}

// ad/ad_mon_bossidchthon.qc:129
void ad_idchthon_face ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_face, 2);
	const Ent self = game::self ();
	// if (!self.enemy) {
	if (!self->enemy)
	{
		// self.enemy = find(world, classname, "player");
		QBUILTIN(qb::find, G->world, fld::classname, QSTR(53483, "player"));
		self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
		// if (!self.enemy) self.enemy = world;
		if (!self->enemy)
		{
			self.set (&qfields::enemy, G->world);
		}
		// if (self.enemy.flags & ad_FL_NOTARGET) self.enemy = world;
	}
	if ((float)((int)E(self->enemy)->flags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		self.set (&qfields::enemy, G->world);
		// else if (self.enemy.items & ad_IT_INVISIBILITY) self.enemy = world;
	}
	else if ((float)((int)E(self->enemy)->items & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f)
	{
		self.set (&qfields::enemy, G->world);
		// else if (ad_intermission_running > 0) self.enemy = world;
	}
	else if (G->ad_intermission_running > 0.0f)
	{
		self.set (&qfields::enemy, G->world);
		// else if (ad_cinematic_running > 0) self.enemy = world;
	}
	else if (G->ad_cinematic_running > 0.0f)
	{
		self.set (&qfields::enemy, G->world);
		// else if (self.enemy.health < 1) self.enemy = world;
	}
	else if (E(self->enemy)->health < 1.0f)
	{
		self.set (&qfields::enemy, G->world);
	}
	// if (self.enemy) ad_ai_face();
	if (self->enemy)
	{
		qc::ad_ai_face();
	}
	// };
}

// ad/ad_mon_bossidchthon.qc:147
void ad_idchthon_missile1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile1, 2);
	// void() ad_idchthon_missile1 =[ $attack1, ad_idchthon_missile2 ] {ad_idchthon_face();};
	QCPP_STATE(57.0f, G->ad_idchthon_missile2);
	QCPP_CALL(600658, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:148
void ad_idchthon_missile2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile2, 2);
	// void() ad_idchthon_missile2 =[ $attack2, ad_idchthon_missile3 ] {ad_idchthon_face();};
	QCPP_STATE(58.0f, G->ad_idchthon_missile3);
	QCPP_CALL(600661, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:149
void ad_idchthon_missile3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile3, 2);
	// void() ad_idchthon_missile3 =[ $attack3, ad_idchthon_missile4 ] {ad_idchthon_face();};
	QCPP_STATE(59.0f, G->ad_idchthon_missile4);
	QCPP_CALL(600664, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:150
void ad_idchthon_missile4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile4, 2);
	// void() ad_idchthon_missile4 =[ $attack4, ad_idchthon_missile5 ] {ad_idchthon_face();};
	QCPP_STATE(60.0f, G->ad_idchthon_missile5);
	QCPP_CALL(600667, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:151
void ad_idchthon_missile5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile5, 2);
	// void() ad_idchthon_missile5 =[ $attack5, ad_idchthon_missile6 ] {ad_idchthon_face();};
	QCPP_STATE(61.0f, G->ad_idchthon_missile6);
	QCPP_CALL(600670, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:152
void ad_idchthon_missile6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile6, 2);
	// void() ad_idchthon_missile6 =[ $attack6, ad_idchthon_missile7 ] {ad_idchthon_face();};
	QCPP_STATE(62.0f, G->ad_idchthon_missile7);
	QCPP_CALL(600673, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:153
void ad_idchthon_missile7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile7, 2);
	// void() ad_idchthon_missile7 =[ $attack7, ad_idchthon_missile8 ] {ad_idchthon_face();};
	QCPP_STATE(63.0f, G->ad_idchthon_missile8);
	QCPP_CALL(600676, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:154
void ad_idchthon_missile8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile8, 2);
	// void() ad_idchthon_missile8 =[ $attack8, ad_idchthon_missile9 ] {ad_idchthon_face();};
	QCPP_STATE(64.0f, G->ad_idchthon_missile9);
	QCPP_CALL(600679, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:155
void ad_idchthon_missile9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile9, 3);
	// void() ad_idchthon_missile9 =[ $attack9, ad_idchthon_missile10 ] {ad_idchthon_missile('100 100 200');};
	QCPP_STATE(65.0f, G->ad_idchthon_missile10);
	QSETV(OFS_PARM0, glm::vec3(100.0f, 100.0f, 200.0f));
	QCPP_CALL(600683, 1, qct::ad_idchthon_missile);
}

// ad/ad_mon_bossidchthon.qc:156
void ad_idchthon_missile10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile10, 2);
	// void() ad_idchthon_missile10 =[ $attack10, ad_idchthon_missile11 ] {ad_idchthon_face();};
	QCPP_STATE(66.0f, G->ad_idchthon_missile11);
	QCPP_CALL(600686, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:157
void ad_idchthon_missile11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile11, 2);
	// void() ad_idchthon_missile11 =[ $attack11, ad_idchthon_missile12 ] {ad_idchthon_face();};
	QCPP_STATE(67.0f, G->ad_idchthon_missile12);
	QCPP_CALL(600689, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:158
void ad_idchthon_missile12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile12, 2);
	// void() ad_idchthon_missile12 =[ $attack12, ad_idchthon_missile13 ] {ad_idchthon_face();};
	QCPP_STATE(68.0f, G->ad_idchthon_missile13);
	QCPP_CALL(600692, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:159
void ad_idchthon_missile13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile13, 2);
	// void() ad_idchthon_missile13 =[ $attack13, ad_idchthon_missile14 ] {ad_idchthon_face();};
	QCPP_STATE(69.0f, G->ad_idchthon_missile14);
	QCPP_CALL(600695, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:160
void ad_idchthon_missile14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile14, 2);
	// void() ad_idchthon_missile14 =[ $attack14, ad_idchthon_missile15 ] {ad_idchthon_face();};
	QCPP_STATE(70.0f, G->ad_idchthon_missile15);
	QCPP_CALL(600698, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:161
void ad_idchthon_missile15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile15, 2);
	// void() ad_idchthon_missile15 =[ $attack15, ad_idchthon_missile16 ] {ad_idchthon_face();};
	QCPP_STATE(71.0f, G->ad_idchthon_missile16);
	QCPP_CALL(600701, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:162
void ad_idchthon_missile16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile16, 2);
	// void() ad_idchthon_missile16 =[ $attack16, ad_idchthon_missile17 ] {ad_idchthon_face();};
	QCPP_STATE(72.0f, G->ad_idchthon_missile17);
	QCPP_CALL(600704, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:163
void ad_idchthon_missile17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile17, 2);
	// void() ad_idchthon_missile17 =[ $attack17, ad_idchthon_missile18 ] {ad_idchthon_face();};
	QCPP_STATE(73.0f, G->ad_idchthon_missile18);
	QCPP_CALL(600707, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:164
void ad_idchthon_missile18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile18, 2);
	// void() ad_idchthon_missile18 =[ $attack18, ad_idchthon_missile19 ] {ad_idchthon_face();};
	QCPP_STATE(74.0f, G->ad_idchthon_missile19);
	QCPP_CALL(600710, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:165
void ad_idchthon_missile19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile19, 2);
	// void() ad_idchthon_missile19 =[ $attack19, ad_idchthon_missile20 ] {ad_idchthon_face();};
	QCPP_STATE(75.0f, G->ad_idchthon_missile20);
	QCPP_CALL(600713, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:166
void ad_idchthon_missile20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile20, 3);
	// void() ad_idchthon_missile20 =[ $attack20, ad_idchthon_missile21 ] {ad_idchthon_missile('100 -100 200');};
	QCPP_STATE(76.0f, G->ad_idchthon_missile21);
	QSETV(OFS_PARM0, glm::vec3(100.0f, -100.0f, 200.0f));
	QCPP_CALL(600717, 1, qct::ad_idchthon_missile);
}

// ad/ad_mon_bossidchthon.qc:167
void ad_idchthon_missile21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile21, 2);
	// void() ad_idchthon_missile21 =[ $attack21, ad_idchthon_missile22 ] {ad_idchthon_face();};
	QCPP_STATE(77.0f, G->ad_idchthon_missile22);
	QCPP_CALL(600720, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:168
void ad_idchthon_missile22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile22, 2);
	// void() ad_idchthon_missile22 =[ $attack22, ad_idchthon_missile23 ] {ad_idchthon_face();};
	QCPP_STATE(78.0f, G->ad_idchthon_missile23);
	QCPP_CALL(600723, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:169
void ad_idchthon_missile23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_missile23, 2);
	// void() ad_idchthon_missile23 =[ $attack23, ad_idchthon_missile1 ] {ad_idchthon_face();};
	QCPP_STATE(79.0f, G->ad_idchthon_missile1);
	QCPP_CALL(600726, 0, qct::ad_idchthon_face);
}

// ad/ad_mon_bossidchthon.qc:172
void ad_idchthon_rise1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise1, 2);
	// void() ad_idchthon_rise1 =[ $rise1, ad_idchthon_rise2 ] {};
	QCPP_STATE(0.0f, G->ad_idchthon_rise2);
}

// ad/ad_mon_bossidchthon.qc:173
void ad_idchthon_rise2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise2, 7);
	const Ent self = game::self ();
	// void() ad_idchthon_rise2 =[ $rise2, ad_idchthon_rise3 ] {
	QCPP_STATE(1.0f, G->ad_idchthon_rise3);
	// sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_NORM);};
	F(OFS_PARM2) = self->ad_sight_sound.bits ();
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(600736, 5, qct::sound);
}

// ad/ad_mon_bossidchthon.qc:175
void ad_idchthon_rise3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise3, 2);
	// void() ad_idchthon_rise3 =[ $rise3, ad_idchthon_rise4 ] {};
	QCPP_STATE(2.0f, G->ad_idchthon_rise4);
}

// ad/ad_mon_bossidchthon.qc:176
void ad_idchthon_rise4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise4, 2);
	// void() ad_idchthon_rise4 =[ $rise4, ad_idchthon_rise5 ] {ad_ai_face();};
	QCPP_STATE(3.0f, G->ad_idchthon_rise5);
	QCPP_CALL(600741, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossidchthon.qc:177
void ad_idchthon_rise5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise5, 2);
	// void() ad_idchthon_rise5 =[ $rise5, ad_idchthon_rise6 ] {};
	QCPP_STATE(4.0f, G->ad_idchthon_rise6);
}

// ad/ad_mon_bossidchthon.qc:178
void ad_idchthon_rise6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise6, 2);
	// void() ad_idchthon_rise6 =[ $rise6, ad_idchthon_rise7 ] {ad_ai_face();};
	QCPP_STATE(5.0f, G->ad_idchthon_rise7);
	QCPP_CALL(600746, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossidchthon.qc:179
void ad_idchthon_rise7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise7, 2);
	// void() ad_idchthon_rise7 =[ $rise7, ad_idchthon_rise8 ] {};
	QCPP_STATE(6.0f, G->ad_idchthon_rise8);
}

// ad/ad_mon_bossidchthon.qc:180
void ad_idchthon_rise8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise8, 2);
	// void() ad_idchthon_rise8 =[ $rise8, ad_idchthon_rise9 ] {ad_ai_face();};
	QCPP_STATE(7.0f, G->ad_idchthon_rise9);
	QCPP_CALL(600751, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossidchthon.qc:181
void ad_idchthon_rise9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise9, 2);
	// void() ad_idchthon_rise9 =[ $rise9, ad_idchthon_rise10 ] {};
	QCPP_STATE(8.0f, G->ad_idchthon_rise10);
}

// ad/ad_mon_bossidchthon.qc:182
void ad_idchthon_rise10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise10, 2);
	// void() ad_idchthon_rise10 =[ $rise10, ad_idchthon_rise11 ] {ad_ai_face();};
	QCPP_STATE(9.0f, G->ad_idchthon_rise11);
	QCPP_CALL(600756, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossidchthon.qc:183
void ad_idchthon_rise11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise11, 2);
	// void() ad_idchthon_rise11 =[ $rise11, ad_idchthon_rise12 ] {};
	QCPP_STATE(10.0f, G->ad_idchthon_rise12);
}

// ad/ad_mon_bossidchthon.qc:184
void ad_idchthon_rise12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise12, 2);
	// void() ad_idchthon_rise12 =[ $rise12, ad_idchthon_rise13 ] {ad_ai_face();};
	QCPP_STATE(11.0f, G->ad_idchthon_rise13);
	QCPP_CALL(600761, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossidchthon.qc:185
void ad_idchthon_rise13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise13, 2);
	// void() ad_idchthon_rise13 =[ $rise13, ad_idchthon_rise14 ] {};
	QCPP_STATE(12.0f, G->ad_idchthon_rise14);
}

// ad/ad_mon_bossidchthon.qc:186
void ad_idchthon_rise14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise14, 2);
	// void() ad_idchthon_rise14 =[ $rise14, ad_idchthon_rise15 ] {ad_ai_face();};
	QCPP_STATE(13.0f, G->ad_idchthon_rise15);
	QCPP_CALL(600766, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossidchthon.qc:187
void ad_idchthon_rise15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise15, 2);
	// void() ad_idchthon_rise15 =[ $rise15, ad_idchthon_rise16 ] {};
	QCPP_STATE(14.0f, G->ad_idchthon_rise16);
}

// ad/ad_mon_bossidchthon.qc:188
void ad_idchthon_rise16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise16, 2);
	// void() ad_idchthon_rise16 =[ $rise16, ad_idchthon_rise17 ] {ad_ai_face();};
	QCPP_STATE(15.0f, G->ad_idchthon_rise17);
	QCPP_CALL(600771, 0, qct::ad_ai_face);
}

// ad/ad_mon_bossidchthon.qc:189
void ad_idchthon_rise17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_rise17, 2);
	// void() ad_idchthon_rise17 =[ $rise17, ad_idchthon_missile1 ] {};
	QCPP_STATE(16.0f, G->ad_idchthon_missile1);
}

// ad/ad_mon_bossidchthon.qc:193
void ad_idchthon_awake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_awake, 11);
	const Ent self = game::self ();
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// setmodel(self, self.mdl);     // Setup model
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	QBUILTIN(qb::setsize, G->self, self->ad_bbmins, self->ad_bbmaxs);
	// if (ad_skill == ad_SKILL_EASY) self.health = 1;
	if (G->ad_skill == G->cVR_OffHand)
	{
		self.set (&qfields::health, 1.0f);
		// else self.health = 3;
	}
	else
	{
		self.set (&qfields::health, 3.0f);
		// self.enemy = ad_activator;
	}
	self.set (&qfields::enemy, G->ad_activator);
	// if (ad_ext_dppart) self.ad_traileffectnum = particleeffectnum(self.ad_dpp_name);
	if (G->ad_ext_dppart != 0.0f)
	{
		QBUILTIN(qb::particleeffectnum, self->ad_dpp_name.bits ());
		self.set (&qfields::ad_traileffectnum, F(OFS_RETURN));
	}
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LAVASPLASH);
	qc::WriteByte(G->cVR_OffHand, G->MOVETYPE_BOUNCE_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord(G->cVR_OffHand, self->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord(G->cVR_OffHand, self->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord(G->cVR_OffHand, self->origin.z);
	// sound (self, ad_CHAN_WEAPON, "chthon/lavasplash.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(69986, "chthon/lavasplash.wav"), 1.0f, G->TRUE_);
	// ad_idchthon_rise1 ();
	qc::ad_idchthon_rise1();
	// };
}

// ad/ad_mon_bossidchthon.qc:221
void ad_idchthon_shocka1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka1, 2);
	// void() ad_idchthon_shocka1 =[ $shocka1, ad_idchthon_shocka2 ] {};
	QCPP_STATE(80.0f, G->ad_idchthon_shocka2);
}

// ad/ad_mon_bossidchthon.qc:222
void ad_idchthon_shocka2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka2, 2);
	// void() ad_idchthon_shocka2 =[ $shocka2, ad_idchthon_shocka3 ] {};
	QCPP_STATE(81.0f, G->ad_idchthon_shocka3);
}

// ad/ad_mon_bossidchthon.qc:223
void ad_idchthon_shocka3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka3, 2);
	// void() ad_idchthon_shocka3 =[ $shocka3, ad_idchthon_shocka4 ] {};
	QCPP_STATE(82.0f, G->ad_idchthon_shocka4);
}

// ad/ad_mon_bossidchthon.qc:224
void ad_idchthon_shocka4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka4, 2);
	// void() ad_idchthon_shocka4 =[ $shocka4, ad_idchthon_shocka5 ] {};
	QCPP_STATE(83.0f, G->ad_idchthon_shocka5);
}

// ad/ad_mon_bossidchthon.qc:225
void ad_idchthon_shocka5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka5, 2);
	// void() ad_idchthon_shocka5 =[ $shocka5, ad_idchthon_shocka6 ] {};
	QCPP_STATE(84.0f, G->ad_idchthon_shocka6);
}

// ad/ad_mon_bossidchthon.qc:226
void ad_idchthon_shocka6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka6, 2);
	// void() ad_idchthon_shocka6 =[ $shocka6, ad_idchthon_shocka7 ] {};
	QCPP_STATE(85.0f, G->ad_idchthon_shocka7);
}

// ad/ad_mon_bossidchthon.qc:227
void ad_idchthon_shocka7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka7, 2);
	// void() ad_idchthon_shocka7 =[ $shocka7, ad_idchthon_shocka8 ] {};
	QCPP_STATE(86.0f, G->ad_idchthon_shocka8);
}

// ad/ad_mon_bossidchthon.qc:228
void ad_idchthon_shocka8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka8, 2);
	// void() ad_idchthon_shocka8 =[ $shocka8, ad_idchthon_shocka9 ] {};
	QCPP_STATE(87.0f, G->ad_idchthon_shocka9);
}

// ad/ad_mon_bossidchthon.qc:229
void ad_idchthon_shocka9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka9, 2);
	// void() ad_idchthon_shocka9 =[ $shocka9, ad_idchthon_shocka10 ] {};
	QCPP_STATE(88.0f, G->ad_idchthon_shocka10);
}

// ad/ad_mon_bossidchthon.qc:230
void ad_idchthon_shocka10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shocka10, 2);
	// void() ad_idchthon_shocka10 =[ $shocka10, ad_idchthon_missile1 ] {};
	QCPP_STATE(89.0f, G->ad_idchthon_missile1);
}

// ad/ad_mon_bossidchthon.qc:233
void ad_idchthon_shockb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb1, 2);
	// void() ad_idchthon_shockb1 =[ $shockb1, ad_idchthon_shockb2 ] {};
	QCPP_STATE(90.0f, G->ad_idchthon_shockb2);
}

// ad/ad_mon_bossidchthon.qc:234
void ad_idchthon_shockb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb2, 2);
	// void() ad_idchthon_shockb2 =[ $shockb2, ad_idchthon_shockb3 ] {};
	QCPP_STATE(91.0f, G->ad_idchthon_shockb3);
}

// ad/ad_mon_bossidchthon.qc:235
void ad_idchthon_shockb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb3, 2);
	// void() ad_idchthon_shockb3 =[ $shockb3, ad_idchthon_shockb4 ] {};
	QCPP_STATE(92.0f, G->ad_idchthon_shockb4);
}

// ad/ad_mon_bossidchthon.qc:236
void ad_idchthon_shockb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb4, 2);
	// void() ad_idchthon_shockb4 =[ $shockb4, ad_idchthon_shockb5 ] {};
	QCPP_STATE(93.0f, G->ad_idchthon_shockb5);
}

// ad/ad_mon_bossidchthon.qc:237
void ad_idchthon_shockb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb5, 2);
	// void() ad_idchthon_shockb5 =[ $shockb5, ad_idchthon_shockb6 ] {};
	QCPP_STATE(94.0f, G->ad_idchthon_shockb6);
}

// ad/ad_mon_bossidchthon.qc:238
void ad_idchthon_shockb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb6, 2);
	// void() ad_idchthon_shockb6 =[ $shockb6, ad_idchthon_shockb7 ] {};
	QCPP_STATE(95.0f, G->ad_idchthon_shockb7);
}

// ad/ad_mon_bossidchthon.qc:239
void ad_idchthon_shockb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb7, 2);
	// void() ad_idchthon_shockb7 =[ $shockb1, ad_idchthon_shockb8 ] {};
	QCPP_STATE(90.0f, G->ad_idchthon_shockb8);
}

// ad/ad_mon_bossidchthon.qc:240
void ad_idchthon_shockb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb8, 2);
	// void() ad_idchthon_shockb8 =[ $shockb2, ad_idchthon_shockb9 ] {};
	QCPP_STATE(91.0f, G->ad_idchthon_shockb9);
}

// ad/ad_mon_bossidchthon.qc:241
void ad_idchthon_shockb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb9, 2);
	// void() ad_idchthon_shockb9 =[ $shockb3, ad_idchthon_shockb10 ] {};
	QCPP_STATE(92.0f, G->ad_idchthon_shockb10);
}

// ad/ad_mon_bossidchthon.qc:242
void ad_idchthon_shockb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockb10, 2);
	// void() ad_idchthon_shockb10 =[ $shockb4, ad_idchthon_missile1 ] {};
	QCPP_STATE(93.0f, G->ad_idchthon_missile1);
}

// ad/ad_mon_bossidchthon.qc:245
void ad_idchthon_shockc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc1, 2);
	// void() ad_idchthon_shockc1 =[ $shockc1, ad_idchthon_shockc2 ] {};
	QCPP_STATE(96.0f, G->ad_idchthon_shockc2);
}

// ad/ad_mon_bossidchthon.qc:246
void ad_idchthon_shockc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc2, 2);
	// void() ad_idchthon_shockc2 =[ $shockc2, ad_idchthon_shockc3 ] {};
	QCPP_STATE(97.0f, G->ad_idchthon_shockc3);
}

// ad/ad_mon_bossidchthon.qc:247
void ad_idchthon_shockc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc3, 2);
	// void() ad_idchthon_shockc3 =[ $shockc3, ad_idchthon_shockc4 ] {};
	QCPP_STATE(98.0f, G->ad_idchthon_shockc4);
}

// ad/ad_mon_bossidchthon.qc:248
void ad_idchthon_shockc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc4, 2);
	// void() ad_idchthon_shockc4 =[ $shockc4, ad_idchthon_shockc5 ] {};
	QCPP_STATE(99.0f, G->ad_idchthon_shockc5);
}

// ad/ad_mon_bossidchthon.qc:249
void ad_idchthon_shockc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc5, 2);
	// void() ad_idchthon_shockc5 =[ $shockc5, ad_idchthon_shockc6 ] {};
	QCPP_STATE(100.0f, G->ad_idchthon_shockc6);
}

// ad/ad_mon_bossidchthon.qc:250
void ad_idchthon_shockc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc6, 2);
	// void() ad_idchthon_shockc6 =[ $shockc6, ad_idchthon_shockc7 ] {};
	QCPP_STATE(101.0f, G->ad_idchthon_shockc7);
}

// ad/ad_mon_bossidchthon.qc:251
void ad_idchthon_shockc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc7, 2);
	// void() ad_idchthon_shockc7 =[ $shockc7, ad_idchthon_shockc8 ] {};
	QCPP_STATE(102.0f, G->ad_idchthon_shockc8);
}

// ad/ad_mon_bossidchthon.qc:252
void ad_idchthon_shockc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc8, 2);
	// void() ad_idchthon_shockc8 =[ $shockc8, ad_idchthon_shockc9 ] {};
	QCPP_STATE(103.0f, G->ad_idchthon_shockc9);
}

// ad/ad_mon_bossidchthon.qc:253
void ad_idchthon_shockc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc9, 2);
	// void() ad_idchthon_shockc9 =[ $shockc9, ad_idchthon_shockc10 ] {};
	QCPP_STATE(104.0f, G->ad_idchthon_shockc10);
}

// ad/ad_mon_bossidchthon.qc:254
void ad_idchthon_shockc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_shockc10, 2);
	// void() ad_idchthon_shockc10 =[ $shockc10, ad_idchthon_death1 ] {};
	QCPP_STATE(105.0f, G->ad_idchthon_death1);
}

// ad/ad_mon_bossidchthon.qc:258
void ad_lightning_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lightning_fire, 2);
	glm::vec3 ad_p1, ad_p2, v0;
	// if (time >= ad_lightning_end) {
	if (G->time >= G->ad_lightning_end)
	{
		// self = ad_le1;
		G->self = G->ad_le1;
		// ad_func_door_go_down ();
		qc::ad_func_door_go_down();
		// self = ad_le2;
		G->self = G->ad_le2;
		// ad_func_door_go_down ();
		qc::ad_func_door_go_down();
		// return;
		return;
	}
	// ad_p1 = (ad_le1.mins + ad_le1.maxs) * 0.5;
	ad_p1 = (E(G->ad_le1)->mins + E(G->ad_le1)->maxs) * 0.5f;
	// ad_p1_z = ad_le1.absmin_z - 16;
	ad_p1.z = E(G->ad_le1)->absmin.z - 16.0f;
	// ad_p2 = (ad_le2.mins + ad_le2.maxs) * 0.5;
	ad_p2 = (E(G->ad_le2)->mins + E(G->ad_le2)->maxs) * 0.5f;
	// ad_p2_z = ad_le2.absmin_z - 16;
	ad_p2.z = E(G->ad_le2)->absmin.z - 16.0f;
	// ad_p2 = ad_p2 - normalize(ad_p2-ad_p1)*100;
	v0 = qbi::normalize(ad_p2 - ad_p1) * 100.0f;
	ad_p2 = ad_p2 - v0;
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_lightning_fire;
	game::self ().set (&qfields::think, G->ad_lightning_fire);
	// WriteByte (ad_MSG_ALL, ad_SVC_TEMPENTITY);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_ALL, ad_TE_LIGHTNING3);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// WriteEntity (ad_MSG_ALL, world); WriteByte (ad_MSG_ALL, 0);
	qc::WriteEntity(G->VR_ATT_DAGGER_, G->world.ofs ());
	qc::WriteByte(G->VR_ATT_DAGGER_, 0.0f);
	// WriteCoord (ad_MSG_ALL, ad_p1_x);
	qc::WriteCoord(G->VR_ATT_DAGGER_, ad_p1.x);
	// WriteCoord (ad_MSG_ALL, ad_p1_y);
	qc::WriteCoord(G->VR_ATT_DAGGER_, ad_p1.y);
	// WriteCoord (ad_MSG_ALL, ad_p1_z);
	qc::WriteCoord(G->VR_ATT_DAGGER_, ad_p1.z);
	// WriteCoord (ad_MSG_ALL, ad_p2_x);
	qc::WriteCoord(G->VR_ATT_DAGGER_, ad_p2.x);
	// WriteCoord (ad_MSG_ALL, ad_p2_y);
	qc::WriteCoord(G->VR_ATT_DAGGER_, ad_p2.y);
	// WriteCoord (ad_MSG_ALL, ad_p2_z);
	qc::WriteCoord(G->VR_ATT_DAGGER_, ad_p2.z);
	// };
}

// ad/ad_mon_bossidchthon.qc:295
void ad_lightning_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_lightning_use, 3);
	float t0, t1;
	// if (ad_lightning_end >= time + 1) return;
	if (G->ad_lightning_end >= (G->time + 1.0f))
	{
		return;
	}
	// ad_le1 = find( world, target, "lightning");
	G->ad_le1 = Ent (QBUILTINI(qb::find, G->world, fld::target, QSTR(55236, "lightning")));
	// ad_le2 = find( ad_le1, target, "lightning");
	G->ad_le2 = Ent (QBUILTINI(qb::find, G->ad_le1, fld::target, QSTR(55236, "lightning")));
	// if (!ad_le1 || !ad_le2) {
	t1 = QCPP_ENOT(G->ad_le2);
	if (QCPP_ENOT(G->ad_le1) || t1)
	{
		// dprint ("\b[CHTHON]\b missing lightning targets\n");
		QBUILTIN(qb::dprint, QSTR(69987, "........ missing lightning targets\n"));
		// return;
		return;
	}
	// (ad_le1.state != ad_STATE_TOP && ad_le1.state != ad_STATE_BOTTOM)
	t0 = E(G->ad_le1)->state != G->cVR_OffHand;
	if (QI(t0))
	{
		t1 = E(G->ad_le1)->state != G->TRUE_;
	}
	t0 = t0 && t1;
	// || (ad_le2.state != ad_STATE_TOP && ad_le2.state != ad_STATE_BOTTOM)
	if (!QI(t0))
	{
		t1 = E(G->ad_le2)->state != G->cVR_OffHand && E(G->ad_le2)->state != G->TRUE_;
	}
	t0 = t0 || t1;
	// || (ad_le1.state != ad_le2.state) )
	if (!QI(t0))
	{
		t1 = E(G->ad_le1)->state != E(G->ad_le2)->state;
	}
	if (t0 || t1)
	{
		// { return; }
		return;
	}
	// ad_le1.nextthink = -1;
	Ent (G->ad_le1).set (&qfields::nextthink, -1.0f);
	// ad_le2.nextthink = -1;
	Ent (G->ad_le2).set (&qfields::nextthink, -1.0f);
	// ad_lightning_end = time + 1;
	G->ad_lightning_end = G->time + 1.0f;
	// sound (self, ad_CHAN_VOICE, "misc/power.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55499, "misc/power.wav"), 1.0f, G->TRUE_);
	// ad_lightning_fire ();
	qc::ad_lightning_fire();
	// self = find (world, classname, "monster_boss");
	G->self = Ent (QBUILTINI(qb::find, G->world, fld::classname, QSTR(53517, "monster_boss")));
	// if (!self) return;
	if (!G->self)
	{
		return;
	}
	// self.enemy = ad_activator;
	game::self ().set (&qfields::enemy, G->ad_activator);
	// if (ad_le1.state == ad_STATE_TOP && self.health > 0) {
	if (E(G->ad_le1)->state == G->cVR_OffHand && E(G->self)->health > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
		// self.health = self.health - 1;
		game::self ().set (&qfields::health, E(G->self)->health - 1.0f);
		// if (self.health >= 2) ad_idchthon_shocka1();
		if (E(G->self)->health >= 2.0f)
		{
			qc::ad_idchthon_shocka1();
			// };
			return;
		}
		// else if (self.health == 1) ad_idchthon_shockb1();
		if (E(G->self)->health == 1.0f)
		{
			qc::ad_idchthon_shockb1();
			// };
			return;
		}
		// else if (self.health == 0) ad_idchthon_shockc1();
		if (E(G->self)->health == 0.0f)
		{
			qc::ad_idchthon_shockc1();
		}
		// };
	}
}

// ad/ad_mon_bossidchthon.qc:334
void ad_idchthon_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death1, 7);
	const Ent self = game::self ();
	// void() ad_idchthon_death1 = [$death1, ad_idchthon_death2] {
	QCPP_STATE(48.0f, G->ad_idchthon_death2);
	// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);};
	F(OFS_PARM2) = self->ad_death_sound.bits ();
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(601048, 5, qct::sound);
}

// ad/ad_mon_bossidchthon.qc:336
void ad_idchthon_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death2, 2);
	// void() ad_idchthon_death2 = [$death2, ad_idchthon_death3] {};
	QCPP_STATE(49.0f, G->ad_idchthon_death3);
}

// ad/ad_mon_bossidchthon.qc:337
void ad_idchthon_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death3, 2);
	// void() ad_idchthon_death3 = [$death3, ad_idchthon_death4] {};
	QCPP_STATE(50.0f, G->ad_idchthon_death4);
}

// ad/ad_mon_bossidchthon.qc:338
void ad_idchthon_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death4, 2);
	// void() ad_idchthon_death4 = [$death4, ad_idchthon_death5] {};
	QCPP_STATE(51.0f, G->ad_idchthon_death5);
}

// ad/ad_mon_bossidchthon.qc:339
void ad_idchthon_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death5, 2);
	// void() ad_idchthon_death5 = [$death5, ad_idchthon_death6] {};
	QCPP_STATE(52.0f, G->ad_idchthon_death6);
}

// ad/ad_mon_bossidchthon.qc:340
void ad_idchthon_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death6, 2);
	// void() ad_idchthon_death6 = [$death6, ad_idchthon_death7] {};
	QCPP_STATE(53.0f, G->ad_idchthon_death7);
}

// ad/ad_mon_bossidchthon.qc:341
void ad_idchthon_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death7, 2);
	// void() ad_idchthon_death7 = [$death7, ad_idchthon_death8] {};
	QCPP_STATE(54.0f, G->ad_idchthon_death8);
}

// ad/ad_mon_bossidchthon.qc:342
void ad_idchthon_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death8, 2);
	// void() ad_idchthon_death8 = [$death8, ad_idchthon_death9] {};
	QCPP_STATE(55.0f, G->ad_idchthon_death9);
}

// ad/ad_mon_bossidchthon.qc:343
void ad_idchthon_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death9, 7);
	const Ent self = game::self ();
	// void() ad_idchthon_death9 = [$death9, ad_idchthon_death10] {
	QCPP_STATE(56.0f, G->ad_idchthon_death10);
	// sound (self, ad_CHAN_BODY, "chthon/lavasplash.wav", 1, ad_ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(69986, "chthon/lavasplash.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(601070, 5, qct::sound);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	F(OFS_PARM0) = G->cVR_OffHand;
	F(OFS_PARM1) = G->SVC_TEMPENTITY_;
	QCPP_CALL(601073, 2, qct::WriteByte);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_LAVASPLASH);
	F(OFS_PARM0) = G->cVR_OffHand;
	F(OFS_PARM1) = G->MOVETYPE_BOUNCE_;
	QCPP_CALL(601076, 2, qct::WriteByte);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	F(OFS_PARM1) = self->origin.x;
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(601079, 2, qct::WriteCoord);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	F(OFS_PARM1) = self->origin.y;
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(601082, 2, qct::WriteCoord);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	F(OFS_PARM1) = self->origin.z;
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(601085, 2, qct::WriteCoord);
	// };
}

// ad/ad_mon_bossidchthon.qc:352
void ad_idchthon_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_idchthon_death10, 5);
	// void() ad_idchthon_death10 = [$death9, ad_idchthon_death10] {
	QCPP_STATE(56.0f, G->ad_idchthon_death10);
	// killed_monsters = killed_monsters + 1;
	G->killed_monsters = G->killed_monsters + 1.0f;
	// WriteByte (ad_MSG_ALL, ad_SVC_KILLEDMONSTER);
	F(OFS_PARM0) = G->VR_ATT_DAGGER_;
	F(OFS_PARM1) = G->SVC_KILLEDMONSTER_;
	QCPP_CALL(601091, 2, qct::WriteByte);
	// ad_SUB_UseTargets ();
	QCPP_CALL(601092, 0, qct::ad_SUB_UseTargets);
	// ad_entity_hide(self);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_CALL(601094, 1, qct::ad_entity_hide);
	// };
}

// ad/ad_mon_bossidchthon.qc:363
void ad_monster_boss ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_boss, 1);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_bosschthon.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(69988, "progs/mon_bosschthon.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (ad_MODEL_PROJ_LAVA);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LAVA);
	// precache_sound ("chthon/attack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69985, "chthon/attack1.wav"));
	// precache_sound ("weapons/rocket1i.wav");
	QBUILTIN(qb::precache_sound, QSTR(56741, "weapons/rocket1i.wav"));
	// precache_sound ("misc/power.wav");
	QBUILTIN(qb::precache_sound, QSTR(55499, "misc/power.wav"));
	// self.ad_pain_sound = "chthon/pain1.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(69989, "chthon/pain1.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// self.ad_death_sound = "chthon/death1.wav";
	self.set (&qfields::ad_death_sound, game::Str (QSTR(69990, "chthon/death1.wav")));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, self->ad_death_sound.bits ());
	// self.ad_sight_sound = "chthon/sight1.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(69991, "chthon/sight1.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// precache_sound ("chthon/lavasplash.wav");
	QBUILTIN(qb::precache_sound, QSTR(69986, "chthon/lavasplash.wav"));
	// self.solid = ad_SOLID_NOT;   // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE; // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// self.ad_bbmins = '-80 -80 -24'; // has own entity setup
	self.set (&qfields::ad_bbmins, glm::vec3(-80.0f, -80.0f, -24.0f));
	// self.ad_bbmaxs = '80 80 256';
	self.set (&qfields::ad_bbmaxs, glm::vec3(80.0f, 80.0f, 256.0f));
	// self.ad_bboxtype = ad_BBOX_CUSTOM;
	self.set (&qfields::ad_bboxtype, G->ad_BBOX_CUSTOM);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	self.set (&qfields::ad_bossflag, G->TRUE_);
	// self.ad_poisonous = ad_FALSE;   // Cannot be poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.health = 3;
	self.set (&qfields::health, 3.0f);
	// self.takedamage = ad_DAMAGE_NO; // Cannot be damaged
	self.set (&qfields::takedamage, 0.0f);
	// self.ad_bouncegrenade = ad_TRUE;  // Grenades bounce off!
	self.set (&qfields::ad_bouncegrenade, G->TRUE_);
	// self.ad_dpp_name = "TR_BOSSCHTHON";// Lava smoke and sparks
	self.set (&qfields::ad_dpp_name, game::Str (QSTR(69998, "TR_BOSSCHTHON")));
	// self.yaw_speed = 20;   // Fast turner
	self.set (&qfields::yaw_speed, 20.0f);
	// self.ad_deathstring = " was blown apart by Chthon\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(69999, " was blown apart by Chthon\n")));
	// self.ad_lastorigin = self.origin; // Origin for camera interpolation
	self.set (&qfields::ad_lastorigin, self->origin);
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss(G->self.ofs ());
	// self.ad_resist_shells = self.ad_resist_nails = 1;
	self.set (&qfields::ad_resist_nails, 1.0f);
	self.set (&qfields::ad_resist_shells, 1.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 1;
	self.set (&qfields::ad_resist_cells, 1.0f);
	self.set (&qfields::ad_resist_rockets, 1.0f);
	// self.ad_th_stand = ad_idchthon_idle1;
	self.set (&qfields::ad_th_stand, G->ad_idchthon_idle1);
	// self.ad_th_walk = ad_idchthon_idle1;
	self.set (&qfields::ad_th_walk, G->ad_idchthon_idle1);
	// self.ad_th_run = ad_idchthon_idle1;
	self.set (&qfields::ad_th_run, G->ad_idchthon_idle1);
	// self.ad_th_missile = ad_idchthon_missile1;
	self.set (&qfields::ad_th_missile, G->ad_idchthon_missile1);
	// self.ad_classtype = ad_CT_MONIDCHTHON;
	self.set (&qfields::ad_classtype, G->ad_CT_MONIDCHTHON);
	// self.ad_classgroup = ad_CG_BOSS;
	self.set (&qfields::ad_classgroup, G->ad_CG_BOSS);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.use = ad_idchthon_awake;
	self.set (&qfields::use, G->ad_idchthon_awake);
	// };
}

// ad/ad_mon_bossidchthon.qc:433
void ad_event_lightning ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_event_lightning, 3);
	const Ent self = game::self ();
	// self.use = ad_lightning_use;
	self.set (&qfields::use, G->ad_lightning_use);
	// };
}

// ad/ad_mon_bossidchthon.qc:452
void ad_teleporttrain_target ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_teleporttrain_target, 3);
	const Ent self = game::self ();
	glm::vec3 ad_dir, v0;
	// if (self.target != "") {
	if (QI(QCPP_SNE(self->target, QSTR(53425, ""))))
	{
		// self.enemy = find (world, targetname, self.target);
		QBUILTIN(qb::find, G->world, fld::targetname, self->target.bits ());
		self.set (&qfields::enemy, Ent (I(OFS_RETURN)));
		// if (self.enemy) {
		if (self->enemy)
		{
			// ad_dir = normalize(self.enemy.origin - self.origin);
			ad_dir = qbi::normalize(E(self->enemy)->origin - self->origin);
			// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
			QBUILTIN(qb::vectoyaw, E(self->enemy)->origin - self->origin);
			self.set (&qfields::ideal_yaw, F(OFS_RETURN));
			// self.velocity = ad_dir * self.speed;
			v0 = ad_dir * self->speed;
			self.set (&qfields::velocity, v0);
			// self.target = self.enemy.target;
			self.set (&qfields::target, E(self->enemy)->target);
			// self.nextthink = time + 0.1;
			self.set (&qfields::nextthink, G->time + 0.100000001f);
			// self.think = ad_teleporttrain_next;
			self.set (&qfields::think, G->ad_teleporttrain_next);
			// return;
			return;
		}
		// self.velocity = '0 0 0';
	}
	self.set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.enemy = world;
	self.set (&qfields::enemy, G->world);
	// };
}

// ad/ad_mon_bossidchthon.qc:478
void ad_teleporttrain_next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_teleporttrain_next, 2);
	const Ent self = game::self ();
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// self.t_length = vlen(self.enemy.origin - self.origin);
	F(OFS_RETURN) = qbi::vlen(E(self->enemy)->origin - self->origin);
	self.set (&qfields::t_length, F(OFS_RETURN));
	// if (self.t_length < 64) ad_teleporttrain_target();
	if (self->t_length < 64.0f)
	{
		qc::ad_teleporttrain_target();
		// };
		return;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_teleporttrain_next;
	self.set (&qfields::think, G->ad_teleporttrain_next);
	// };
}

// ad/ad_mon_bossidchthon.qc:493
void ad_misc_teleporttrain ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_misc_teleporttrain, 4);
	const Ent self = game::self ();
	// self.mdl = "progs/teleport.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(56773, "progs/teleport.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// self.solid = ad_SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// self.movetype = ad_MOVETYPE_FLY;
	self.set (&qfields::movetype, G->AID_LAVA_NAILS_);
	// self.use = ad_teleporttrain_target;
	self.set (&qfields::use, G->ad_teleporttrain_target);
	// self.avelocity = ad_vecrand(50,250,ad_FALSE);
	QSETV(OFS_RETURN, qc::ad_vecrand(50.0f, 250.0f, G->cVR_OffHand));
	self.set (&qfields::avelocity, QV(OFS_RETURN));
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, self->mdl.bits ());
	// setsize (self, ad_VEC_ORIGIN , ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (!self.speed) self.speed = 100;
	if (!QI(self->speed))
	{
		self.set (&qfields::speed, 100.0f);
	}
	// if (self.target == "") {
	if (QCPP_SEQ(self->target, QSTR(53425, "")))
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(self->origin, G->cVR_OffHand);
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_idchthon_tracking ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_tracking ();
	QCPP_DONEG();
}
void ad_idchthon_idle1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle1 ();
	QCPP_DONEG();
}
void ad_idchthon_idle2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle2 ();
	QCPP_DONEG();
}
void ad_idchthon_idle3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle3 ();
	QCPP_DONEG();
}
void ad_idchthon_idle4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle4 ();
	QCPP_DONEG();
}
void ad_idchthon_idle5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle5 ();
	QCPP_DONEG();
}
void ad_idchthon_idle6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle6 ();
	QCPP_DONEG();
}
void ad_idchthon_idle7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle7 ();
	QCPP_DONEG();
}
void ad_idchthon_idle8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle8 ();
	QCPP_DONEG();
}
void ad_idchthon_idle9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle9 ();
	QCPP_DONEG();
}
void ad_idchthon_idle10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle10 ();
	QCPP_DONEG();
}
void ad_idchthon_idle11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle11 ();
	QCPP_DONEG();
}
void ad_idchthon_idle12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle12 ();
	QCPP_DONEG();
}
void ad_idchthon_idle13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle13 ();
	QCPP_DONEG();
}
void ad_idchthon_idle14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle14 ();
	QCPP_DONEG();
}
void ad_idchthon_idle15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle15 ();
	QCPP_DONEG();
}
void ad_idchthon_idle16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle16 ();
	QCPP_DONEG();
}
void ad_idchthon_idle17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle17 ();
	QCPP_DONEG();
}
void ad_idchthon_idle18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle18 ();
	QCPP_DONEG();
}
void ad_idchthon_idle19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle19 ();
	QCPP_DONEG();
}
void ad_idchthon_idle20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle20 ();
	QCPP_DONEG();
}
void ad_idchthon_idle21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle21 ();
	QCPP_DONEG();
}
void ad_idchthon_idle22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle22 ();
	QCPP_DONEG();
}
void ad_idchthon_idle23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle23 ();
	QCPP_DONEG();
}
void ad_idchthon_idle24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle24 ();
	QCPP_DONEG();
}
void ad_idchthon_idle25 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle25 ();
	QCPP_DONEG();
}
void ad_idchthon_idle26 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle26 ();
	QCPP_DONEG();
}
void ad_idchthon_idle27 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle27 ();
	QCPP_DONEG();
}
void ad_idchthon_idle28 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle28 ();
	QCPP_DONEG();
}
void ad_idchthon_idle29 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle29 ();
	QCPP_DONEG();
}
void ad_idchthon_idle30 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle30 ();
	QCPP_DONEG();
}
void ad_idchthon_idle31 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_idle31 ();
	QCPP_DONEG();
}
void ad_idchthon_missile ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_idchthon_face ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_face ();
	QCPP_DONEG();
}
void ad_idchthon_missile1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile1 ();
	QCPP_DONEG();
}
void ad_idchthon_missile2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile2 ();
	QCPP_DONEG();
}
void ad_idchthon_missile3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile3 ();
	QCPP_DONEG();
}
void ad_idchthon_missile4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile4 ();
	QCPP_DONEG();
}
void ad_idchthon_missile5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile5 ();
	QCPP_DONEG();
}
void ad_idchthon_missile6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile6 ();
	QCPP_DONEG();
}
void ad_idchthon_missile7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile7 ();
	QCPP_DONEG();
}
void ad_idchthon_missile8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile8 ();
	QCPP_DONEG();
}
void ad_idchthon_missile9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile9 ();
	QCPP_DONEG();
}
void ad_idchthon_missile10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile10 ();
	QCPP_DONEG();
}
void ad_idchthon_missile11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile11 ();
	QCPP_DONEG();
}
void ad_idchthon_missile12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile12 ();
	QCPP_DONEG();
}
void ad_idchthon_missile13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile13 ();
	QCPP_DONEG();
}
void ad_idchthon_missile14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile14 ();
	QCPP_DONEG();
}
void ad_idchthon_missile15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile15 ();
	QCPP_DONEG();
}
void ad_idchthon_missile16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile16 ();
	QCPP_DONEG();
}
void ad_idchthon_missile17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile17 ();
	QCPP_DONEG();
}
void ad_idchthon_missile18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile18 ();
	QCPP_DONEG();
}
void ad_idchthon_missile19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile19 ();
	QCPP_DONEG();
}
void ad_idchthon_missile20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile20 ();
	QCPP_DONEG();
}
void ad_idchthon_missile21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile21 ();
	QCPP_DONEG();
}
void ad_idchthon_missile22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile22 ();
	QCPP_DONEG();
}
void ad_idchthon_missile23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_missile23 ();
	QCPP_DONEG();
}
void ad_idchthon_rise1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_rise1 ();
	QCPP_DONEG();
}
void ad_idchthon_rise2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_rise2 ();
	QCPP_DONEG();
}
void ad_idchthon_rise3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_rise3 ();
	QCPP_DONEG();
}
void ad_idchthon_rise4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_rise4 ();
	QCPP_DONEG();
}
void ad_idchthon_rise5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_rise5 ();
	QCPP_DONEG();
}
void ad_idchthon_rise6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_rise6 ();
	QCPP_DONEG();
}
void ad_idchthon_rise7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_rise7 ();
	QCPP_DONEG();
}
void ad_idchthon_rise8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_rise8 ();
	QCPP_DONEG();
}
void ad_idchthon_rise9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_rise9 ();
	QCPP_DONEG();
}
void ad_idchthon_rise10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_rise10 ();
	QCPP_DONEG();
}
void ad_idchthon_rise11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_rise11 ();
	QCPP_DONEG();
}
void ad_idchthon_rise12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_rise12 ();
	QCPP_DONEG();
}
void ad_idchthon_rise13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_rise13 ();
	QCPP_DONEG();
}
void ad_idchthon_rise14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_rise14 ();
	QCPP_DONEG();
}
void ad_idchthon_rise15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_rise15 ();
	QCPP_DONEG();
}
void ad_idchthon_rise16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_rise16 ();
	QCPP_DONEG();
}
void ad_idchthon_rise17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_rise17 ();
	QCPP_DONEG();
}
void ad_idchthon_awake ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_awake ();
	QCPP_DONEG();
}
void ad_idchthon_shocka1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shocka1 ();
	QCPP_DONEG();
}
void ad_idchthon_shocka2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shocka2 ();
	QCPP_DONEG();
}
void ad_idchthon_shocka3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shocka3 ();
	QCPP_DONEG();
}
void ad_idchthon_shocka4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shocka4 ();
	QCPP_DONEG();
}
void ad_idchthon_shocka5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shocka5 ();
	QCPP_DONEG();
}
void ad_idchthon_shocka6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shocka6 ();
	QCPP_DONEG();
}
void ad_idchthon_shocka7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shocka7 ();
	QCPP_DONEG();
}
void ad_idchthon_shocka8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shocka8 ();
	QCPP_DONEG();
}
void ad_idchthon_shocka9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shocka9 ();
	QCPP_DONEG();
}
void ad_idchthon_shocka10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shocka10 ();
	QCPP_DONEG();
}
void ad_idchthon_shockb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockb1 ();
	QCPP_DONEG();
}
void ad_idchthon_shockb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockb2 ();
	QCPP_DONEG();
}
void ad_idchthon_shockb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockb3 ();
	QCPP_DONEG();
}
void ad_idchthon_shockb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockb4 ();
	QCPP_DONEG();
}
void ad_idchthon_shockb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockb5 ();
	QCPP_DONEG();
}
void ad_idchthon_shockb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockb6 ();
	QCPP_DONEG();
}
void ad_idchthon_shockb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockb7 ();
	QCPP_DONEG();
}
void ad_idchthon_shockb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockb8 ();
	QCPP_DONEG();
}
void ad_idchthon_shockb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockb9 ();
	QCPP_DONEG();
}
void ad_idchthon_shockb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockb10 ();
	QCPP_DONEG();
}
void ad_idchthon_shockc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockc1 ();
	QCPP_DONEG();
}
void ad_idchthon_shockc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockc2 ();
	QCPP_DONEG();
}
void ad_idchthon_shockc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockc3 ();
	QCPP_DONEG();
}
void ad_idchthon_shockc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockc4 ();
	QCPP_DONEG();
}
void ad_idchthon_shockc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockc5 ();
	QCPP_DONEG();
}
void ad_idchthon_shockc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockc6 ();
	QCPP_DONEG();
}
void ad_idchthon_shockc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockc7 ();
	QCPP_DONEG();
}
void ad_idchthon_shockc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockc8 ();
	QCPP_DONEG();
}
void ad_idchthon_shockc9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockc9 ();
	QCPP_DONEG();
}
void ad_idchthon_shockc10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_shockc10 ();
	QCPP_DONEG();
}
void ad_lightning_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_lightning_fire ();
	QCPP_DONEG();
}
void ad_lightning_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_lightning_use ();
	QCPP_DONEG();
}
void ad_idchthon_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_death1 ();
	QCPP_DONEG();
}
void ad_idchthon_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_death2 ();
	QCPP_DONEG();
}
void ad_idchthon_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_death3 ();
	QCPP_DONEG();
}
void ad_idchthon_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_death4 ();
	QCPP_DONEG();
}
void ad_idchthon_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_death5 ();
	QCPP_DONEG();
}
void ad_idchthon_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_death6 ();
	QCPP_DONEG();
}
void ad_idchthon_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_death7 ();
	QCPP_DONEG();
}
void ad_idchthon_death8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_death8 ();
	QCPP_DONEG();
}
void ad_idchthon_death9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_death9 ();
	QCPP_DONEG();
}
void ad_idchthon_death10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_idchthon_death10 ();
	QCPP_DONEG();
}
void ad_monster_boss ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_boss ();
	QCPP_DONEG();
}
void ad_event_lightning ()
{
	float *const qg = qcvm->globals;
	qc::ad_event_lightning ();
	QCPP_DONEG();
}
void ad_teleporttrain_target ()
{
	float *const qg = qcvm->globals;
	qc::ad_teleporttrain_target ();
	QCPP_DONEG();
}
void ad_teleporttrain_next ()
{
	float *const qg = qcvm->globals;
	qc::ad_teleporttrain_next ();
	QCPP_DONEG();
}
void ad_misc_teleporttrain ()
{
	float *const qg = qcvm->globals;
	qc::ad_misc_teleporttrain ();
	QCPP_DONEG();
}
} // namespace qct
