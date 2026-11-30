// ad_mon_gargoyle.cpp -- the game code of QuakeC's ad/ad_mon_gargoyle.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_gargoyle.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_gargoyle.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int origin_z = 12;
constexpr int angles_y = 20;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int pos1_x = 530;
constexpr int pos1_y = 531;
constexpr int pos1_z = 532;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int pointcontents = 36;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int dprint = 22;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_gargoylewings = 15548;
constexpr int ad_garg_idle1 = 15549;
constexpr int ad_garg_idle2 = 15550;
constexpr int ad_garg_idle3 = 15551;
constexpr int ad_garg_idle4 = 15552;
constexpr int ad_garg_idle5 = 15553;
constexpr int ad_garg_idle6 = 15554;
constexpr int ad_garg_idle7 = 15555;
constexpr int ad_garg_idle8 = 15556;
constexpr int ad_garg_idle9 = 15557;
constexpr int ad_garg_idle10 = 15558;
constexpr int ad_garg_walk1 = 15559;
constexpr int ad_garg_walk2 = 15560;
constexpr int ad_garg_walk3 = 15561;
constexpr int ad_garg_walk4 = 15562;
constexpr int ad_garg_walk5 = 15563;
constexpr int ad_garg_walk6 = 15564;
constexpr int ad_garg_walk7 = 15565;
constexpr int ad_garg_walk8 = 15566;
constexpr int ad_garg_walk9 = 15567;
constexpr int ad_garg_walk10 = 15568;
constexpr int ad_garg_run1 = 15569;
constexpr int ad_garg_run2 = 15570;
constexpr int ad_garg_run3 = 15571;
constexpr int ad_garg_run4 = 15572;
constexpr int ad_garg_run5 = 15573;
constexpr int ad_garg_run6 = 15574;
constexpr int ad_garg_run7 = 15575;
constexpr int ad_garg_run8 = 15576;
constexpr int ad_garg_run9 = 15577;
constexpr int ad_garg_run10 = 15578;
constexpr int ad_garg_fbthrow = 15579;
constexpr int ad_garg_fbfinish = 15580;
constexpr int ad_garg_fbupdate = 15581;
constexpr int ad_garg_fire1 = 15582;
constexpr int ad_garg_fire2 = 15583;
constexpr int ad_garg_fire3 = 15584;
constexpr int ad_garg_fire4 = 15585;
constexpr int ad_garg_fire5 = 15586;
constexpr int ad_garg_fire6 = 15587;
constexpr int ad_garg_fire7 = 15588;
constexpr int ad_garg_fire8 = 15589;
constexpr int ad_garg_fire9 = 15590;
constexpr int ad_garg_fire10 = 15591;
constexpr int ad_garg_perch1 = 15592;
constexpr int ad_garg_perch2 = 15593;
constexpr int ad_garg_perch3 = 15594;
constexpr int ad_garg_perch4 = 15595;
constexpr int ad_garg_perch5 = 15596;
constexpr int ad_garg_perch6 = 15597;
constexpr int ad_garg_perch7 = 15598;
constexpr int ad_garg_perch8 = 15599;
constexpr int ad_garg_perch9 = 15600;
constexpr int ad_garg_perch10 = 15601;
constexpr int ad_garg_perch11 = 15602;
constexpr int ad_garg_perch12 = 15603;
constexpr int ad_garg_wakeup1 = 15604;
constexpr int ad_garg_wakeup2 = 15605;
constexpr int ad_garg_wakeup3 = 15606;
constexpr int ad_garg_wakeup4 = 15607;
constexpr int ad_garg_wakeup5 = 15608;
constexpr int ad_garg_wakeup6 = 15609;
constexpr int ad_gargoyle_wakeup = 15610;
constexpr int ad_gargoyle_statue = 15611;
constexpr int ad_gargoyle_growangle = 15612;
constexpr int ad_gargoyle_grow1 = 15613;
constexpr int ad_gargoyle_grow2 = 15614;
constexpr int ad_gargoyle_grow3 = 15615;
constexpr int ad_gargoyle_grow4 = 15616;
constexpr int ad_gargoyle_grow5 = 15617;
constexpr int ad_gargoyle_grow6 = 15618;
constexpr int ad_gargoyle_grow7 = 15619;
constexpr int ad_gargoyle_grow8 = 15620;
constexpr int ad_gargoyle_grow9 = 15621;
constexpr int ad_gargoyle_grow10 = 15622;
constexpr int ad_gargoyle_grow = 15623;
constexpr int ad_garg_pain1 = 15624;
constexpr int ad_garg_pain2 = 15625;
constexpr int ad_garg_pain3 = 15626;
constexpr int ad_garg_pain4 = 15627;
constexpr int ad_garg_pain5 = 15628;
constexpr int ad_garg_pain = 15629;
constexpr int ad_garg_death1 = 15630;
constexpr int ad_garg_death2 = 15631;
constexpr int ad_garg_death3 = 15632;
constexpr int ad_garg_death4 = 15633;
constexpr int ad_garg_death5 = 15634;
constexpr int ad_garg_death6 = 15635;
constexpr int ad_garg_death7 = 15636;
constexpr int ad_garg_death8 = 15637;
constexpr int ad_garg_die = 15638;
constexpr int ad_monster_gargoyle = 15639;
constexpr int ad_monster_minotaurminion = 15640;
constexpr int ad_setup_gargoyle = 15641;
constexpr int ad_minion_gargoyle = 15642;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_gargoyle.qc:53
void ad_gargoylewings ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gargoylewings, 6);
	// { sound(self, ad_CHAN_ITEM, "gargoyle/wings1.wav", 1, ad_ATTN_IDLE); };
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(69147, "gargoyle/wings1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->VR_ATT_DAGGER_;
	QCPP_CALL(567139, 5, qct::sound);
}

// ad/ad_mon_gargoyle.qc:57
void ad_garg_idle1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_idle1, 2);
	// void() ad_garg_idle1 =[ $fly2, ad_garg_idle2 ] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(36.0f, G->ad_garg_idle2);
	QCPP_CALL(567142, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(567143, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:58
void ad_garg_idle2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_idle2, 2);
	// void() ad_garg_idle2 =[ $fly4, ad_garg_idle3 ] {ad_ai_stand();};
	QCPP_STATE(38.0f, G->ad_garg_idle3);
	QCPP_CALL(567146, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:59
void ad_garg_idle3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_idle3, 2);
	// void() ad_garg_idle3 =[ $fly6, ad_garg_idle4 ] {ad_gargoylewings();ad_ai_stand();};
	QCPP_STATE(40.0f, G->ad_garg_idle4);
	QCPP_CALL(567149, 0, qct::ad_gargoylewings);
	QCPP_CALL(567150, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:60
void ad_garg_idle4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_idle4, 2);
	// void() ad_garg_idle4 =[ $fly8, ad_garg_idle5 ] {ad_ai_stand();};
	QCPP_STATE(42.0f, G->ad_garg_idle5);
	QCPP_CALL(567153, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:61
void ad_garg_idle5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_idle5, 2);
	// void() ad_garg_idle5 =[ $fly10, ad_garg_idle6 ] {ad_ai_stand();};
	QCPP_STATE(44.0f, G->ad_garg_idle6);
	QCPP_CALL(567156, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:62
void ad_garg_idle6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_idle6, 2);
	// void() ad_garg_idle6 =[ $fly12, ad_garg_idle7 ] {ad_ai_stand();};
	QCPP_STATE(46.0f, G->ad_garg_idle7);
	QCPP_CALL(567159, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:63
void ad_garg_idle7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_idle7, 2);
	// void() ad_garg_idle7 =[ $fly14, ad_garg_idle8 ] {ad_ai_stand();};
	QCPP_STATE(48.0f, G->ad_garg_idle8);
	QCPP_CALL(567162, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:64
void ad_garg_idle8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_idle8, 2);
	// void() ad_garg_idle8 =[ $fly16, ad_garg_idle9 ] {ad_ai_stand();};
	QCPP_STATE(50.0f, G->ad_garg_idle9);
	QCPP_CALL(567165, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:65
void ad_garg_idle9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_idle9, 2);
	// void() ad_garg_idle9 =[ $fly18, ad_garg_idle10 ] {ad_ai_stand();};
	QCPP_STATE(52.0f, G->ad_garg_idle10);
	QCPP_CALL(567168, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:66
void ad_garg_idle10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_idle10, 2);
	// void() ad_garg_idle10 =[ $fly20, ad_garg_idle1 ] {ad_ai_stand();};
	QCPP_STATE(54.0f, G->ad_garg_idle1);
	QCPP_CALL(567171, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:69
void ad_garg_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_walk1, 2);
	// void() ad_garg_walk1 =[ $fly1, ad_garg_walk2 ] {ad_monster_idle_sound();ad_ai_walk(8);};
	QCPP_STATE(35.0f, G->ad_garg_walk2);
	QCPP_CALL(567174, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(567176, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gargoyle.qc:70
void ad_garg_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_walk2, 3);
	// void() ad_garg_walk2 =[ $fly3, ad_garg_walk3 ] {ad_ai_walk(8);};
	QCPP_STATE(37.0f, G->ad_garg_walk3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(567180, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gargoyle.qc:71
void ad_garg_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_walk3, 2);
	// void() ad_garg_walk3 =[ $fly5, ad_garg_walk4 ] {ad_gargoylewings();ad_ai_walk(8);};
	QCPP_STATE(39.0f, G->ad_garg_walk4);
	QCPP_CALL(567183, 0, qct::ad_gargoylewings);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(567185, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gargoyle.qc:72
void ad_garg_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_walk4, 3);
	// void() ad_garg_walk4 =[ $fly7, ad_garg_walk5 ] {ad_ai_walk(8);};
	QCPP_STATE(41.0f, G->ad_garg_walk5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(567189, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gargoyle.qc:73
void ad_garg_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_walk5, 3);
	// void() ad_garg_walk5 =[ $fly9, ad_garg_walk6 ] {ad_ai_walk(8);};
	QCPP_STATE(43.0f, G->ad_garg_walk6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(567193, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gargoyle.qc:74
void ad_garg_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_walk6, 3);
	// void() ad_garg_walk6 =[ $fly11, ad_garg_walk7 ] {ad_ai_walk(8);};
	QCPP_STATE(45.0f, G->ad_garg_walk7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(567197, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gargoyle.qc:75
void ad_garg_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_walk7, 3);
	// void() ad_garg_walk7 =[ $fly13, ad_garg_walk8 ] {ad_ai_walk(8);};
	QCPP_STATE(47.0f, G->ad_garg_walk8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(567201, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gargoyle.qc:76
void ad_garg_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_walk8, 3);
	// void() ad_garg_walk8 =[ $fly15, ad_garg_walk9 ] {ad_ai_walk(8);};
	QCPP_STATE(49.0f, G->ad_garg_walk9);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(567205, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gargoyle.qc:77
void ad_garg_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_walk9, 3);
	// void() ad_garg_walk9 =[ $fly17, ad_garg_walk10 ] {ad_ai_walk(8);};
	QCPP_STATE(51.0f, G->ad_garg_walk10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(567209, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gargoyle.qc:78
void ad_garg_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_walk10, 3);
	// void() ad_garg_walk10 =[ $fly19, ad_garg_walk1 ] {ad_ai_walk(8);};
	QCPP_STATE(53.0f, G->ad_garg_walk1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(567213, 1, qct::ad_ai_walk);
}

// ad/ad_mon_gargoyle.qc:81
void ad_garg_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_run1, 2);
	float t2;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// void() ad_garg_run1 =[ $fly1, ad_garg_run2 ] {ad_monster_idle_sound();
	QCPP_STATE(35.0f, G->ad_garg_run2);
	qc::ad_monster_idle_sound();
	// if (self.ad_attachment && self.ad_attachment.state == ad_STATE_ON) ad_garg_fbfinish();
	t0 = E(G->self)->ad_attachment.ofs ();
	if (t0)
	{
		t1 = QI(E(E(G->self)->ad_attachment)->state == G->TRUE_);
	}
	if (QF(t0) && QF(t1))
	{
		qc::ad_garg_fbfinish();
	}
	// if (self.ad_meleeattack < time) {
	if (E(G->self)->ad_meleeattack < G->time)
	{
		// self.ad_meleeattack = time + 4 + (random() + random() + random() * 4);
		t0 = QI(G->time + 4.0f);
		t1 = QI(qbi::random());
		t1 = QI(QF(t1) + qbi::random());
		t2 = qbi::random() * 4.0f;
		t0 = QI(QF(t0) + (QF(t1) + t2));
		game::self ().set (&qfields::ad_meleeattack, QF(t0));
		// self.lefty = rint(1 - self.lefty);
		F(OFS_RETURN) = qbi::rint(1.0f - E(G->self)->lefty);
		game::self ().set (&qfields::lefty, F(OFS_RETURN));
	}
	// ad_ai_run(4);
	qc::ad_ai_run(4.0f);
	// };
}

// ad/ad_mon_gargoyle.qc:90
void ad_garg_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_run2, 3);
	// void() ad_garg_run2 =[ $fly3, ad_garg_run3 ] {ad_ai_run(5);};
	QCPP_STATE(37.0f, G->ad_garg_run3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(567249, 1, qct::ad_ai_run);
}

// ad/ad_mon_gargoyle.qc:91
void ad_garg_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_run3, 2);
	// void() ad_garg_run3 =[ $fly5, ad_garg_run4 ] {ad_gargoylewings(); ad_ai_run(6);};
	QCPP_STATE(39.0f, G->ad_garg_run4);
	QCPP_CALL(567252, 0, qct::ad_gargoylewings);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(567254, 1, qct::ad_ai_run);
}

// ad/ad_mon_gargoyle.qc:92
void ad_garg_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_run4, 3);
	// void() ad_garg_run4 =[ $fly7, ad_garg_run5 ] {ad_ai_run(7);};
	QCPP_STATE(41.0f, G->ad_garg_run5);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(567258, 1, qct::ad_ai_run);
}

// ad/ad_mon_gargoyle.qc:93
void ad_garg_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_run5, 3);
	// void() ad_garg_run5 =[ $fly9, ad_garg_run6 ] {ad_ai_run(8);};
	QCPP_STATE(43.0f, G->ad_garg_run6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(567262, 1, qct::ad_ai_run);
}

// ad/ad_mon_gargoyle.qc:94
void ad_garg_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_run6, 3);
	// void() ad_garg_run6 =[ $fly11, ad_garg_run7 ] {ad_ai_run(4);};
	QCPP_STATE(45.0f, G->ad_garg_run7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(567266, 1, qct::ad_ai_run);
}

// ad/ad_mon_gargoyle.qc:95
void ad_garg_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_run7, 3);
	// void() ad_garg_run7 =[ $fly13, ad_garg_run8 ] {ad_ai_run(5);};
	QCPP_STATE(47.0f, G->ad_garg_run8);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(567270, 1, qct::ad_ai_run);
}

// ad/ad_mon_gargoyle.qc:96
void ad_garg_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_run8, 3);
	// void() ad_garg_run8 =[ $fly15, ad_garg_run9 ] {ad_ai_run(6);};
	QCPP_STATE(49.0f, G->ad_garg_run9);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(567274, 1, qct::ad_ai_run);
}

// ad/ad_mon_gargoyle.qc:97
void ad_garg_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_run9, 3);
	// void() ad_garg_run9 =[ $fly17, ad_garg_run10 ] {ad_ai_run(7);};
	QCPP_STATE(51.0f, G->ad_garg_run10);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(567278, 1, qct::ad_ai_run);
}

// ad/ad_mon_gargoyle.qc:98
void ad_garg_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_run10, 3);
	// void() ad_garg_run10 =[ $fly19, ad_garg_run1 ] {ad_ai_run(8);};
	QCPP_STATE(53.0f, G->ad_garg_run1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(567282, 1, qct::ad_ai_run);
}

// ad/ad_mon_gargoyle.qc:104
void ad_garg_fbthrow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_fbthrow, 3);
	const Ent self = game::self ();
	float t0;
	glm::vec3 ad_org, ad_dir, v0;
	// if (VR_AimCone_Wait(ad_garg_fbthrow, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_garg_fbthrow.num (), G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(self->ad_attack_offset);
	// ad_dir = normalize(ad_SUB_orgEnemyTarget() - ad_org);
	ad_dir = qbi::normalize(qc::ad_SUB_orgEnemyTarget() - ad_org);
	// self.ad_attack_speed = ad_SPEED_GARGMISSILE + (ad_skill * ad_SPEED_GARGSKILL);
	self.set (&qfields::ad_attack_speed, G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MIN_CHARMER_DISTANCE_));
	// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_GARG, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_dir, glm::vec3(0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_GARG, self->ad_attack_speed);
	// };
}

// ad/ad_mon_gargoyle.qc:119
void ad_garg_fbfinish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_fbfinish, 3);
	const Ent self = game::self ();
	// setmodel(self.ad_attachment, "");
	QBUILTIN(qb::setmodel, self->ad_attachment.bits (), QSTR(53425, ""));
	// self.ad_attachment.state = ad_STATE_OFF;
	Ent (self->ad_attachment).set (&qfields::state, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_mon_gargoyle.qc:126
void ad_garg_fbupdate (float ad_fbframe, glm::vec3 ad_fbofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_fbupdate, 3);
	const Ent self = game::self ();
	glm::vec3 v0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (!self.ad_attachment) {
	if (!self->ad_attachment)
	{
		// self.ad_attachment = spawn();
		QBUILTIN(qb::spawn);
		self.set (&qfields::ad_attachment, Ent (I(OFS_RETURN)));
		// self.ad_attachment.owner = self;
		Ent (self->ad_attachment).set (&qfields::owner, G->self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		Ent (self->ad_attachment).set (&qfields::ad_classtype, G->VR_WZ_REACH_);
		// if (self.ad_poisonous) self.ad_attachment.mdl = ad_MODEL_PROJ_GARGBALLGRN;
		if (self->ad_poisonous != 0.0f)
		{
			Ent (self->ad_attachment).set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_GARGBALLGRN));
			// else self.ad_attachment.mdl = ad_MODEL_PROJ_GARGBALL;
		}
		else
		{
			Ent (self->ad_attachment).set (&qfields::mdl, game::Str (G->ad_MODEL_PROJ_GARGBALL));
			// self.ad_attachment.alpha = 0.85;
		}
		Ent (self->ad_attachment).set (&qfields::alpha, 0.850000024f);
	}
	// if (ad_fbframe == 0) {
	if (ad_fbframe == 0.0f)
	{
		// self.ad_attachment.state = ad_STATE_ON;
		Ent (self->ad_attachment).set (&qfields::state, G->TRUE_);
		// self.ad_pain_finished = time + 1.5;  //don't go into pain whilst firing
		self.set (&qfields::ad_pain_finished, G->time + 1.5f);
		// setorigin(self.ad_attachment, self.origin);
		QBUILTIN(qb::setorigin, self->ad_attachment.bits (), self->origin);
		// setmodel(self.ad_attachment, self.ad_attachment.mdl);
		QBUILTIN(qb::setmodel, self->ad_attachment.bits (), E(self->ad_attachment)->mdl.bits ());
		// setsize (self.ad_attachment, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
		QBUILTIN(qb::setsize, self->ad_attachment.bits (), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		// self.ad_attachment.movetype = ad_MOVETYPE_NONE;
		Ent (self->ad_attachment).set (&qfields::movetype, 0.0f);
		// self.ad_attachment.solid = ad_SOLID_NOT;
		Ent (self->ad_attachment).set (&qfields::solid, 0.0f);
		// sound (self, ad_CHAN_WEAPON, "gargoyle/attack1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(68597, "gargoyle/attack1.wav"), 1.0f, G->TRUE_);
	}
	// ad_ai_face();     // Turn towards enemy
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.ad_attachment.origin = self.origin + v_forward*ad_fbofs_x + v_right*ad_fbofs_y;
	v0 = self->origin + (G->v_forward * ad_fbofs.x);
	Ent (self->ad_attachment).set (&qfields::origin, v0 + (G->v_right * ad_fbofs.y));
	// self.ad_attachment.origin_z = self.ad_attachment.origin_z + ad_fbofs_z;
	QSETF(self->ad_attachment, fld::origin_z, 567392, E(self->ad_attachment)->origin.z + ad_fbofs.z);
	// setorigin(self.ad_attachment, self.ad_attachment.origin);
	QBUILTIN(qb::setorigin, self->ad_attachment.bits (), E(self->ad_attachment)->origin);
	// self.ad_attachment.angles = self.angles;
	Ent (self->ad_attachment).set (&qfields::angles, self->angles);
	// self.ad_attachment.frame = ad_fbframe;
	Ent (self->ad_attachment).set (&qfields::frame, ad_fbframe);
	// };
}

// ad/ad_mon_gargoyle.qc:163
void ad_garg_fire1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_fire1, 4);
	// void() ad_garg_fire1 =[ $attack2, ad_garg_fire2 ] {ad_garg_fbupdate(0,'10 16 -2');};
	QCPP_STATE(15.0f, G->ad_garg_fire2);
	F(OFS_PARM0) = 0.0f;
	QSETV(OFS_PARM1, glm::vec3(10.0f, 16.0f, -2.0f));
	QCPP_CALL(567409, 2, qct::ad_garg_fbupdate);
}

// ad/ad_mon_gargoyle.qc:164
void ad_garg_fire2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_fire2, 4);
	// void() ad_garg_fire2 =[ $attack4, ad_garg_fire3 ] {ad_garg_fbupdate(2,'0 20 -2');};
	QCPP_STATE(17.0f, G->ad_garg_fire3);
	F(OFS_PARM0) = 2.0f;
	QSETV(OFS_PARM1, glm::vec3(0.0f, 20.0f, -2.0f));
	QCPP_CALL(567414, 2, qct::ad_garg_fbupdate);
}

// ad/ad_mon_gargoyle.qc:165
void ad_garg_fire3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_fire3, 4);
	// void() ad_garg_fire3 =[ $attack6, ad_garg_fire4 ] {ad_garg_fbupdate(3,'-6 23 6');ad_gargoylewings();};
	QCPP_STATE(19.0f, G->ad_garg_fire4);
	F(OFS_PARM0) = 3.0f;
	QSETV(OFS_PARM1, glm::vec3(-6.0f, 23.0f, 6.0f));
	QCPP_CALL(567419, 2, qct::ad_garg_fbupdate);
	QCPP_CALL(567420, 0, qct::ad_gargoylewings);
}

// ad/ad_mon_gargoyle.qc:166
void ad_garg_fire4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_fire4, 4);
	// void() ad_garg_fire4 =[ $attack8, ad_garg_fire5 ] {ad_garg_fbupdate(4,'-16 26 18');};
	QCPP_STATE(21.0f, G->ad_garg_fire5);
	F(OFS_PARM0) = 4.0f;
	QSETV(OFS_PARM1, glm::vec3(-16.0f, 26.0f, 18.0f));
	QCPP_CALL(567425, 2, qct::ad_garg_fbupdate);
}

// ad/ad_mon_gargoyle.qc:167
void ad_garg_fire5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_fire5, 4);
	// void() ad_garg_fire5 =[ $attack10, ad_garg_fire6 ] {ad_garg_fbupdate(5,'-29 18 38');};
	QCPP_STATE(23.0f, G->ad_garg_fire6);
	F(OFS_PARM0) = 5.0f;
	QSETV(OFS_PARM1, glm::vec3(-29.0f, 18.0f, 38.0f));
	QCPP_CALL(567430, 2, qct::ad_garg_fbupdate);
}

// ad/ad_mon_gargoyle.qc:168
void ad_garg_fire6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_fire6, 4);
	// void() ad_garg_fire6 =[ $attack12, ad_garg_fire7 ] {ad_garg_fbupdate(4,'-34 9 45');};
	QCPP_STATE(25.0f, G->ad_garg_fire7);
	F(OFS_PARM0) = 4.0f;
	QSETV(OFS_PARM1, glm::vec3(-34.0f, 9.0f, 45.0f));
	QCPP_CALL(567435, 2, qct::ad_garg_fbupdate);
}

// ad/ad_mon_gargoyle.qc:169
void ad_garg_fire7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_fire7, 4);
	// void() ad_garg_fire7 =[ $attack14, ad_garg_fire8 ] {ad_garg_fbupdate(3,'-32 22 38');};
	QCPP_STATE(27.0f, G->ad_garg_fire8);
	F(OFS_PARM0) = 3.0f;
	QSETV(OFS_PARM1, glm::vec3(-32.0f, 22.0f, 38.0f));
	QCPP_CALL(567440, 2, qct::ad_garg_fbupdate);
}

// ad/ad_mon_gargoyle.qc:170
void ad_garg_fire8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_fire8, 2);
	// void() ad_garg_fire8 =[ $attack16, ad_garg_fire9 ] {ad_garg_fbfinish();ad_garg_fbthrow();};
	QCPP_STATE(29.0f, G->ad_garg_fire9);
	QCPP_CALL(567443, 0, qct::ad_garg_fbfinish);
	QCPP_CALL(567444, 0, qct::ad_garg_fbthrow);
}

// ad/ad_mon_gargoyle.qc:171
void ad_garg_fire9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_fire9, 2);
	// void() ad_garg_fire9 =[ $attack18, ad_garg_fire10 ] {ad_ai_face();ad_monster_idle_sound();};
	QCPP_STATE(31.0f, G->ad_garg_fire10);
	QCPP_CALL(567447, 0, qct::ad_ai_face);
	QCPP_CALL(567448, 0, qct::ad_monster_idle_sound);
}

// ad/ad_mon_gargoyle.qc:172
void ad_garg_fire10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_fire10, 2);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// void() ad_garg_fire10 =[ $attack20, ad_garg_run1 ] {ad_ai_face();
	QCPP_STATE(33.0f, G->ad_garg_run1);
	qc::ad_ai_face();
	// self.ad_enemydist = ad_range_distance(ad_SUB_entEnemyTarget(), ad_FALSE);
	F(OFS_PARM0) = QF(qc::ad_SUB_entEnemyTarget());
	F(OFS_PARM1) = G->cVR_OffHand;
	QCPP_CALL(567455, 2, qct::ad_range_distance);
	self.set (&qfields::ad_enemydist, F(OFS_RETURN));
	// if (ad_SUB_healthEnemyTarget() > 0 && self.ad_enemydist < ad_MON_RANGE_CLOSE) self.think = ad_garg_fire1;
	t0 = QI(qc::ad_SUB_healthEnemyTarget() > 0.0f);
	if (t0)
	{
		t1 = self->ad_enemydist < G->QVR_WPNFLAG_SSG_SPENT_;
	}
	if (QF(t0) && t1)
	{
		self.set (&qfields::think, G->ad_garg_fire1);
		// };
		return;
	}
	// else self.ad_attack_state = ad_AS_STRAIGHT;
	self.set (&qfields::ad_attack_state, G->TRUE_);
	// };
}

// ad/ad_mon_gargoyle.qc:182
void ad_garg_perch1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_perch1, 2);
	// void() ad_garg_perch1 =[ $perch2, ad_garg_perch2 ] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(89.0f, G->ad_garg_perch2);
	QCPP_CALL(567472, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(567473, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:183
void ad_garg_perch2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_perch2, 2);
	// void() ad_garg_perch2 =[ $perch4, ad_garg_perch3 ] {ad_ai_stand();};
	QCPP_STATE(91.0f, G->ad_garg_perch3);
	QCPP_CALL(567476, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:184
void ad_garg_perch3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_perch3, 2);
	// void() ad_garg_perch3 =[ $perch6, ad_garg_perch4 ] {ad_ai_stand();};
	QCPP_STATE(93.0f, G->ad_garg_perch4);
	QCPP_CALL(567479, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:185
void ad_garg_perch4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_perch4, 2);
	// void() ad_garg_perch4 =[ $perch8, ad_garg_perch5 ] {ad_ai_stand();};
	QCPP_STATE(95.0f, G->ad_garg_perch5);
	QCPP_CALL(567482, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:186
void ad_garg_perch5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_perch5, 2);
	// void() ad_garg_perch5 =[ $perch10, ad_garg_perch6 ] {ad_ai_stand();};
	QCPP_STATE(97.0f, G->ad_garg_perch6);
	QCPP_CALL(567485, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:187
void ad_garg_perch6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_perch6, 2);
	// void() ad_garg_perch6 =[ $perch12, ad_garg_perch7 ] {ad_ai_stand();};
	QCPP_STATE(99.0f, G->ad_garg_perch7);
	QCPP_CALL(567488, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:188
void ad_garg_perch7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_perch7, 2);
	// void() ad_garg_perch7 =[ $perch14, ad_garg_perch8 ] {ad_ai_stand();};
	QCPP_STATE(101.0f, G->ad_garg_perch8);
	QCPP_CALL(567491, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:189
void ad_garg_perch8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_perch8, 2);
	// void() ad_garg_perch8 =[ $perch16, ad_garg_perch9 ] {ad_ai_stand();};
	QCPP_STATE(103.0f, G->ad_garg_perch9);
	QCPP_CALL(567494, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:190
void ad_garg_perch9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_perch9, 2);
	// void() ad_garg_perch9 =[ $perch18, ad_garg_perch10 ] {ad_ai_stand();};
	QCPP_STATE(105.0f, G->ad_garg_perch10);
	QCPP_CALL(567497, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:191
void ad_garg_perch10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_perch10, 2);
	// void() ad_garg_perch10=[ $perch20, ad_garg_perch11 ] {ad_ai_stand();};
	QCPP_STATE(107.0f, G->ad_garg_perch11);
	QCPP_CALL(567500, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:192
void ad_garg_perch11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_perch11, 2);
	// void() ad_garg_perch11=[ $perch22, ad_garg_perch12 ] {ad_ai_stand();};
	QCPP_STATE(109.0f, G->ad_garg_perch12);
	QCPP_CALL(567503, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:193
void ad_garg_perch12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_perch12, 2);
	// void() ad_garg_perch12=[ $perch24, ad_garg_perch1 ] {ad_ai_stand();};
	QCPP_STATE(111.0f, G->ad_garg_perch1);
	QCPP_CALL(567506, 0, qct::ad_ai_stand);
}

// ad/ad_mon_gargoyle.qc:197
void ad_garg_wakeup1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_wakeup1, 3);
	// void() ad_garg_wakeup1 =[ $flyup2, ad_garg_wakeup2 ] {ad_ai_forward(1);};
	QCPP_STATE(66.0f, G->ad_garg_wakeup2);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(567510, 1, qct::ad_ai_forward);
}

// ad/ad_mon_gargoyle.qc:198
void ad_garg_wakeup2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_wakeup2, 3);
	// void() ad_garg_wakeup2 =[ $flyup4, ad_garg_wakeup3 ] {ad_ai_forward(4);};
	QCPP_STATE(68.0f, G->ad_garg_wakeup3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(567514, 1, qct::ad_ai_forward);
}

// ad/ad_mon_gargoyle.qc:199
void ad_garg_wakeup3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_wakeup3, 3);
	// void() ad_garg_wakeup3 =[ $flyup6, ad_garg_wakeup4 ] {ad_ai_forward(8);};
	QCPP_STATE(70.0f, G->ad_garg_wakeup4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(567518, 1, qct::ad_ai_forward);
}

// ad/ad_mon_gargoyle.qc:200
void ad_garg_wakeup4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_wakeup4, 3);
	// void() ad_garg_wakeup4 =[ $flyup14, ad_garg_wakeup5 ] {ad_ai_forward(8);ad_gargoylewings();};
	QCPP_STATE(78.0f, G->ad_garg_wakeup5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(567522, 1, qct::ad_ai_forward);
	QCPP_CALL(567523, 0, qct::ad_gargoylewings);
}

// ad/ad_mon_gargoyle.qc:201
void ad_garg_wakeup5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_wakeup5, 3);
	// void() ad_garg_wakeup5 =[ $flyup16, ad_garg_wakeup6 ] {ad_ai_forward(4);};
	QCPP_STATE(80.0f, G->ad_garg_wakeup6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(567527, 1, qct::ad_ai_forward);
}

// ad/ad_mon_gargoyle.qc:202
void ad_garg_wakeup6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_wakeup6, 2);
	const Ent self = game::self ();
	// void() ad_garg_wakeup6 =[ $flyup20, ad_garg_run1 ] {
	QCPP_STATE(84.0f, G->ad_garg_run1);
	// ad_monster_targets();   // Find target (angry/path_corner)
	qc::ad_monster_targets();
	// self.nextthink = time + 0.1;// Next frame
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_gargoyle.qc:209
void ad_gargoyle_wakeup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gargoyle_wakeup, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_GARGOYLE_PERCH);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	self.set (&qfields::spawnflags, t0);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_STATUE);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	self.set (&qfields::spawnflags, t0);
	// self.ad_spawnstatue = ad_FALSE; // No longer stationary
	self.set (&qfields::ad_spawnstatue, 0.0f);
	// self.takedamage = ad_DAMAGE_AIM;  // Can receive damage
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.use = ad_SUB_Null;    // no re-trigger
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.ad_th_stand = ad_garg_idle1;
	self.set (&qfields::ad_th_stand, G->ad_garg_idle1);
	// self.ad_th_walk = ad_garg_walk1;
	self.set (&qfields::ad_th_walk, G->ad_garg_walk1);
	// self.ad_th_run = ad_garg_run1;
	self.set (&qfields::ad_th_run, G->ad_garg_run1);
	// self.ad_th_missile = ad_garg_fire1;
	self.set (&qfields::ad_th_missile, G->ad_garg_fire1);
	// self.flags = self.flags | ad_FL_FLY;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->TRUE_));
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_pain_finished = time + 1.5;  // No pain
	self.set (&qfields::ad_pain_finished, G->time + 1.5f);
	// self.ad_attack_finished = 1.5 + random(); // No skill adjustment
	t0 = 1.5f + qbi::random();
	self.set (&qfields::ad_attack_finished, t0);
	// ad_garg_wakeup1();
	qc::ad_garg_wakeup1();
	// };
}

// ad/ad_mon_gargoyle.qc:237
void ad_gargoyle_statue ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gargoyle_statue, 1);
	const Ent self = game::self ();
	float t0, t1;
	// if (random() < ad_MON_IDLE_SOUND) sound (self, ad_CHAN_VOICE, self.ad_idle_sound, 1, ad_ATTN_NORM);
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_idle_sound.bits ()), 1.0f, G->TRUE_);
	}
	// self.think = ad_gargoyle_statue;
	self.set (&qfields::think, G->ad_gargoyle_statue);
	// self.nextthink = time + 5 + random()*5;
	t0 = G->time + 5.0f;
	t1 = qbi::random() * 5.0f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// };
}

// ad/ad_mon_gargoyle.qc:247
void ad_gargoyle_growangle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gargoyle_growangle, 6);
	const Ent self = game::self ();
	float t0;
	// void() ad_gargoyle_growangle = {self.angles_y = self.angles_y + self.lefty;};
	t0 = self->angles.y + self->lefty;
	QSETF(G->self, fld::angles_y, 567601, t0);
}

// ad/ad_mon_gargoyle.qc:248
void ad_gargoyle_grow1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gargoyle_grow1, 2);
	// void() ad_gargoyle_grow1 = [ $grow1, ad_gargoyle_grow2 ] {};
	QCPP_STATE(55.0f, G->ad_gargoyle_grow2);
}

// ad/ad_mon_gargoyle.qc:249
void ad_gargoyle_grow2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gargoyle_grow2, 2);
	// void() ad_gargoyle_grow2 = [ $grow2, ad_gargoyle_grow3 ] {ad_gargoyle_growangle();};
	QCPP_STATE(56.0f, G->ad_gargoyle_grow3);
	QCPP_CALL(567607, 0, qct::ad_gargoyle_growangle);
}

// ad/ad_mon_gargoyle.qc:250
void ad_gargoyle_grow3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gargoyle_grow3, 2);
	// void() ad_gargoyle_grow3 = [ $grow3, ad_gargoyle_grow4 ] {ad_gargoyle_growangle();};
	QCPP_STATE(57.0f, G->ad_gargoyle_grow4);
	QCPP_CALL(567610, 0, qct::ad_gargoyle_growangle);
}

// ad/ad_mon_gargoyle.qc:251
void ad_gargoyle_grow4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gargoyle_grow4, 2);
	// void() ad_gargoyle_grow4 = [ $grow4, ad_gargoyle_grow5 ] {ad_gargoyle_growangle();};
	QCPP_STATE(58.0f, G->ad_gargoyle_grow5);
	QCPP_CALL(567613, 0, qct::ad_gargoyle_growangle);
}

// ad/ad_mon_gargoyle.qc:252
void ad_gargoyle_grow5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gargoyle_grow5, 2);
	// void() ad_gargoyle_grow5 = [ $grow5, ad_gargoyle_grow6 ] {ad_gargoyle_growangle();};
	QCPP_STATE(59.0f, G->ad_gargoyle_grow6);
	QCPP_CALL(567616, 0, qct::ad_gargoyle_growangle);
}

// ad/ad_mon_gargoyle.qc:253
void ad_gargoyle_grow6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gargoyle_grow6, 2);
	// void() ad_gargoyle_grow6 = [ $grow6, ad_gargoyle_grow7 ] {ad_gargoyle_growangle();};
	QCPP_STATE(60.0f, G->ad_gargoyle_grow7);
	QCPP_CALL(567619, 0, qct::ad_gargoyle_growangle);
}

// ad/ad_mon_gargoyle.qc:254
void ad_gargoyle_grow7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gargoyle_grow7, 2);
	// void() ad_gargoyle_grow7 = [ $grow7, ad_gargoyle_grow8 ] {ad_gargoyle_growangle();};
	QCPP_STATE(61.0f, G->ad_gargoyle_grow8);
	QCPP_CALL(567622, 0, qct::ad_gargoyle_growangle);
}

// ad/ad_mon_gargoyle.qc:255
void ad_gargoyle_grow8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gargoyle_grow8, 2);
	// void() ad_gargoyle_grow8 = [ $grow8, ad_gargoyle_grow9 ] {ad_gargoyle_growangle();};
	QCPP_STATE(62.0f, G->ad_gargoyle_grow9);
	QCPP_CALL(567625, 0, qct::ad_gargoyle_growangle);
}

// ad/ad_mon_gargoyle.qc:256
void ad_gargoyle_grow9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gargoyle_grow9, 2);
	// void() ad_gargoyle_grow9 = [ $grow9, ad_gargoyle_grow10] {ad_gargoyle_growangle();};
	QCPP_STATE(63.0f, G->ad_gargoyle_grow10);
	QCPP_CALL(567628, 0, qct::ad_gargoyle_growangle);
}

// ad/ad_mon_gargoyle.qc:257
void ad_gargoyle_grow10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gargoyle_grow10, 3);
	const Ent self = game::self ();
	float t0;
	// void() ad_gargoyle_grow10= [ $grow10, ad_garg_run1 ] {
	QCPP_STATE(64.0f, G->ad_garg_run1);
	// if (pointcontents(self.origin) == ad_CONTENT_SOLID) {
	QBUILTIN(qb::pointcontents, self->origin);
	if (F(OFS_RETURN) == G->CONTENT_SOLID_)
	{
		// self.health = self.ad_gibhealth;
		self.set (&qfields::health, self->ad_gibhealth);
		// ad_Killed(self, self);
		qc::ad_Killed(G->self.ofs (), G->self.ofs ());
		// };
		return;
	}
	// self.angles_y = self.angles_y + self.lefty;
	t0 = self->angles.y + self->lefty;
	QSETF(G->self, fld::angles_y, 567645, t0);
	// ad_FoundHuntTarget(ad_TRUE);
	qc::ad_FoundHuntTarget(G->TRUE_);
	// self.ad_th_stand = ad_garg_idle1;
	self.set (&qfields::ad_th_stand, G->ad_garg_idle1);
	// self.ad_th_walk = ad_garg_walk1;
	self.set (&qfields::ad_th_walk, G->ad_garg_walk1);
	// self.ad_th_run = ad_garg_run1;
	self.set (&qfields::ad_th_run, G->ad_garg_run1);
	// self.ad_th_missile = ad_garg_fire1;
	self.set (&qfields::ad_th_missile, G->ad_garg_fire1);
	// };
}

// ad/ad_mon_gargoyle.qc:279
void ad_gargoyle_grow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_gargoyle_grow, 7);
	const Ent self = game::self ();
	int t0;
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run  = ad_SUB_Null;
	self.set (&qfields::ad_th_run, G->ad_SUB_Null);
	self.set (&qfields::ad_th_walk, G->ad_SUB_Null);
	self.set (&qfields::ad_th_stand, G->ad_SUB_Null);
	// if (random() < 0.5) self.lefty = 36;
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		self.set (&qfields::lefty, 36.0f);
		// else self.lefty = -36;
	}
	else
	{
		self.set (&qfields::lefty, -36.0f);
		// ad_monster_sightsound();
	}
	qc::ad_monster_sightsound();
	// ad_gargoyle_grow1();
	qc::ad_gargoyle_grow1();
	// };
}

// ad/ad_mon_gargoyle.qc:291
void ad_garg_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_pain1, 2);
	// void() ad_garg_pain1 =[ $death3, ad_garg_pain2 ] {};
	QCPP_STATE(2.0f, G->ad_garg_pain2);
}

// ad/ad_mon_gargoyle.qc:292
void ad_garg_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_pain2, 2);
	// void() ad_garg_pain2 =[ $death4, ad_garg_pain3 ] {};
	QCPP_STATE(3.0f, G->ad_garg_pain3);
}

// ad/ad_mon_gargoyle.qc:293
void ad_garg_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_pain3, 2);
	// void() ad_garg_pain3 =[ $death3, ad_garg_pain4 ] {};
	QCPP_STATE(2.0f, G->ad_garg_pain4);
}

// ad/ad_mon_gargoyle.qc:294
void ad_garg_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_pain4, 2);
	// void() ad_garg_pain4 =[ $death2, ad_garg_pain5 ] {};
	QCPP_STATE(1.0f, G->ad_garg_pain5);
}

// ad/ad_mon_gargoyle.qc:295
void ad_garg_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_pain5, 2);
	// void() ad_garg_pain5 =[ $death1, ad_garg_run1 ] {};
	QCPP_STATE(0.0f, G->ad_garg_run1);
}

// ad/ad_mon_gargoyle.qc:299
void ad_garg_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_pain, 4);
	const Ent self = game::self ();
	float t0;
	// if (self.spawnflags & ad_MON_GARGOYLE_PERCH) ad_gargoyle_wakeup();
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		qc::ad_gargoyle_wakeup();
		// };
		return;
	}
	// else if (self.spawnflags & ad_MON_STATUE) return;
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_attachment) ad_garg_fbfinish();
	if (self->ad_attachment)
	{
		qc::ad_garg_fbfinish();
	}
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound2.bits ()), 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		}
		if (self->ad_pain_check == 1.0f || self->ad_pain_check == 2.0f)
		{
			// ad_garg_pain1 ();
			qc::ad_garg_pain1();
		}
		// };
	}
}

// ad/ad_mon_gargoyle.qc:323
void ad_garg_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_death1, 2);
	// void() ad_garg_death1 =[ $death1, ad_garg_death2 ] {};
	QCPP_STATE(0.0f, G->ad_garg_death2);
}

// ad/ad_mon_gargoyle.qc:324
void ad_garg_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_death2, 2);
	// void() ad_garg_death2 =[ $death3, ad_garg_death3 ] {ad_monster_check_gib();};
	QCPP_STATE(2.0f, G->ad_garg_death3);
	QCPP_CALL(567733, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_gargoyle.qc:325
void ad_garg_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_death3, 2);
	// void() ad_garg_death3 =[ $death5, ad_garg_death4 ] {ad_monster_check_gib();
	QCPP_STATE(4.0f, G->ad_garg_death4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_gargoyle.qc:327
void ad_garg_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_death4, 2);
	// void() ad_garg_death4 =[ $death7, ad_garg_death5 ] {};
	QCPP_STATE(6.0f, G->ad_garg_death5);
}

// ad/ad_mon_gargoyle.qc:328
void ad_garg_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_death5, 2);
	// void() ad_garg_death5 =[ $death9, ad_garg_death6 ] {};
	QCPP_STATE(8.0f, G->ad_garg_death6);
}

// ad/ad_mon_gargoyle.qc:329
void ad_garg_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_death6, 2);
	// void() ad_garg_death6 =[ $death11, ad_garg_death7 ] {};
	QCPP_STATE(10.0f, G->ad_garg_death7);
}

// ad/ad_mon_gargoyle.qc:330
void ad_garg_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_death7, 2);
	// void() ad_garg_death7 =[ $death13, ad_garg_death8 ] {ad_monster_death_postcheck();};
	QCPP_STATE(12.0f, G->ad_garg_death8);
	QCPP_CALL(567747, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_gargoyle.qc:331
void ad_garg_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_death8, 2);
	// void() ad_garg_death8 =[ $death14, ad_garg_death8 ] {ad_monster_deadbody_check();};
	QCPP_STATE(13.0f, G->ad_garg_death8);
	QCPP_CALL(567750, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_gargoyle.qc:335
void ad_garg_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_garg_die, 4);
	float t0;
	glm::vec3 v0;
	// if (self.spawnflags & ad_MON_STATUE) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		return;
	}
	// sound (self, ad_CHAN_ITEM, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// if (self.spawnflags & ad_MON_GARGOYLE_PERCH) self.ad_gibondeath = ad_TRUE;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		game::self ().set (&qfields::ad_gibondeath, G->TRUE_);
	}
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// if (self.ad_attachment.state == ad_STATE_ON) {
		if (E(E(G->self)->ad_attachment)->state == G->TRUE_)
		{
			// self.ad_gibondeath = ad_TRUE;
			game::self ().set (&qfields::ad_gibondeath, G->TRUE_);
			// ad_SpawnProjectileSmoke(self.origin, 200, 50, 150);
			qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 50.0f, 150.0f);
			// ad_SpawnProjectileSmoke(self.origin, 200, 50, 150);
			qc::ad_SpawnProjectileSmoke(E(G->self)->origin, 200.0f, 50.0f, 150.0f);
			// if (self.ad_poisonous) self.lip = ad_PARTICLE_BURST_GREEN;
			if (E(G->self)->ad_poisonous != 0.0f)
			{
				game::self ().set (&qfields::lip, G->VR_ATT_DAGGER_);
				// else self.lip = ad_PARTICLE_BURST_FIRE;
			}
			else
			{
				game::self ().set (&qfields::lip, G->FL_MONSTER_);
				// ad_particle_explode(self.origin-'0 0 16', 50+random()*50, 2, self.lip, ad_PARTICLE_BURST_UPWARD);
			}
			v0 = E(G->self)->origin - glm::vec3(0.0f, 0.0f, 16.0f);
			t0 = qbi::random() * 50.0f;
			qc::ad_particle_explode(v0, 50.0f + t0, 2.0f, E(G->self)->lip, G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
			// makevectors(self.angles);
			QBUILTIN(qb::makevectors, E(G->self)->angles);
			// self.oldorigin = self.origin + v_forward*8;
			game::self ().set (&qfields::oldorigin, E(G->self)->origin + (G->v_forward * 8.0f));
			// if (self.ad_poisonous) self.lip = ad_EXPLODE_POISON_BIG;
			if (E(G->self)->ad_poisonous != 0.0f)
			{
				game::self ().set (&qfields::lip, G->SVC_TEMPENTITY_);
				// else self.lip = ad_EXPLODE_BIG;
			}
			else
			{
				game::self ().set (&qfields::lip, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// ad_SpawnExplosion(self.lip, self.oldorigin, ad_SOUND_REXP3);
			}
			qc::ad_SpawnExplosion(E(G->self)->lip, E(G->self)->oldorigin, G->ad_SOUND_REXP3);
		}
		// ad_garg_fbfinish();
		qc::ad_garg_fbfinish();
	}
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "gargoyle/death1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69169, "gargoyle/death1.wav"), 1.0f, G->TRUE_);
		// self.flags = ad_FL_MONSTER;    // reset all flag conditions
		game::self ().set (&qfields::flags, G->FL_MONSTER_);
		// self.movetype = ad_MOVETYPE_TOSS;   // Affected by gravity
		game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// self.velocity_x = -200 + 400*random();
		t0 = 400.0f * qbi::random();
		QSETF(G->self, fld::velocity_x, 567842, -200.0f + t0);
		// self.velocity_y = -200 + 400*random();
		t0 = 400.0f * qbi::random();
		QSETF(G->self, fld::velocity_y, 567847, -200.0f + t0);
		// self.velocity_z = 100 + 100*random();
		t0 = 100.0f * qbi::random();
		QSETF(G->self, fld::velocity_z, 567852, 100.0f + t0);
		// ad_garg_death1 ();
		qc::ad_garg_death1();
	}
	// };
}

// ad/ad_mon_gargoyle.qc:392
void ad_monster_gargoyle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_gargoyle, 1);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_gargoyle.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(69170, "progs/mon_gargoyle.mdl")));
	// self.ad_headmdl = "progs/h_gargoyle.mdl";
	self.set (&qfields::ad_headmdl, game::Str (QSTR(69171, "progs/h_gargoyle.mdl")));
	// self.ad_gib1mdl = "progs/gib_gargwing1.mdl"; // Left wing
	self.set (&qfields::ad_gib1mdl, game::Str (QSTR(69172, "progs/gib_gargwing1.mdl")));
	// self.ad_gib2mdl = "progs/gib_gargwing2.mdl"; // Right wing
	self.set (&qfields::ad_gib2mdl, game::Str (QSTR(69173, "progs/gib_gargwing2.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, self->ad_headmdl.bits ());
	// precache_model (ad_MODEL_PROJ_GARGBALL);  // FB growing 8 frames
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GARGBALL);
	// precache_model (ad_MODEL_PROJ_GARGOYLE);  // red/smoke wiz projectile
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GARGOYLE);
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, self->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, self->ad_gib2mdl.bits ());
	// self.ad_idle_sound = "gargoyle/idle1.wav";
	self.set (&qfields::ad_idle_sound, game::Str (QSTR(69174, "gargoyle/idle1.wav")));
	// self.ad_idle_soundcom = "gargoyle/perch1.wav";
	self.set (&qfields::ad_idle_soundcom, game::Str (QSTR(69175, "gargoyle/perch1.wav")));
	// self.ad_idle_soundcom2 = "gargoyle/perch2.wav";
	self.set (&qfields::ad_idle_soundcom2, game::Str (QSTR(69176, "gargoyle/perch2.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// precache_sound (self.ad_idle_soundcom);
	QBUILTIN(qb::precache_sound, self->ad_idle_soundcom.bits ());
	// precache_sound (self.ad_idle_soundcom2);
	QBUILTIN(qb::precache_sound, self->ad_idle_soundcom2.bits ());
	// precache_sound ("gargoyle/attack1.wav"); // Doom imp fireball!
	QBUILTIN(qb::precache_sound, QSTR(68597, "gargoyle/attack1.wav"));
	// precache_sound ("gargoyle/swoop1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69177, "gargoyle/swoop1.wav"));
	// precache_sound ("gargoyle/swoop2.wav");
	QBUILTIN(qb::precache_sound, QSTR(69178, "gargoyle/swoop2.wav"));
	// precache_sound ("gargoyle/swoop1hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(69179, "gargoyle/swoop1hit.wav"));
	// precache_sound ("gargoyle/wings1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69147, "gargoyle/wings1.wav"));
	// self.ad_pain_sound = "gargoyle/pain75.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(69180, "gargoyle/pain75.wav")));
	// self.ad_pain_sound2 = "gargoyle/pain100.wav";
	self.set (&qfields::ad_pain_sound2, game::Str (QSTR(69181, "gargoyle/pain100.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound2.bits ());
	// precache_sound ("gargoyle/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69169, "gargoyle/death1.wav"));
	// self.ad_sight_sound = "gargoyle/sight1.wav";
	self.set (&qfields::ad_sight_sound, game::Str (QSTR(69182, "gargoyle/sight1.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_GARGBALLGRN); // Ball growing 8 frames
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GARGBALLGRN);
		// precache_model (ad_MODEL_PROJ_GARGOYLEGRN); // acid/smoke wiz projectile
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GARGOYLEGRN);
	}
	// if (self.ad_classtype != ad_CT_CACHEGARGOYLE) ad_setup_gargoyle();
	if (self->ad_classtype != G->ad_CT_CACHEGARGOYLE)
	{
		qc::ad_setup_gargoyle();
	}
	// };
}

// ad/ad_mon_gargoyle.qc:443
void ad_monster_minotaurminion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_minotaurminion, 5);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_CACHEGARGOYLE;
	self.set (&qfields::ad_classtype, G->ad_CT_CACHEGARGOYLE);
	// self.ad_poisonous = ad_TRUE; // Cache poison stuff for minotaur spawns
	self.set (&qfields::ad_poisonous, G->TRUE_);
	// ad_monster_gargoyle();
	qc::ad_monster_gargoyle();
	// };
}

// ad/ad_mon_gargoyle.qc:451
void ad_setup_gargoyle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_gargoyle, 1);
	const Ent self = game::self ();
	float t0, t1;
	// if (random() < 0.5) self.ad_gib1mdl = ad_string_null;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		self.set (&qfields::ad_gib1mdl, G->ad_string_null);
		// else if (random() < 0.5) self.ad_gib2mdl = ad_string_null;
	}
	else
	{
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			self.set (&qfields::ad_gib2mdl, G->ad_string_null);
		}
		// self.solid = ad_SOLID_NOT;    // No interaction with world
	}
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 120;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 120.0f);
	}
	// self.ad_gibhealth = -70;    // Need a powerful weapon to GIB
	self.set (&qfields::ad_gibhealth, -70.0f);
	// self.ad_gibbed = ad_FALSE;    // no falling apart
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 70;    // High pain threshold
	self.set (&qfields::ad_pain_flinch, 70.0f);
	// self.ad_blockudeath = ad_TRUE;   // no humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_attack_explosive = ad_TRUE;  // Has explosive attack
	self.set (&qfields::ad_attack_explosive, G->TRUE_);
	// if (self.height < 1) self.height = ad_MONAI_ABOVEDIST; // Custom height
	if (self->height < 1.0f)
	{
		self.set (&qfields::height, G->VR_HANDGUARD_MAIN_);
	}
	// self.ad_attack_offset = '16 28 22'; // fireball start location
	self.set (&qfields::ad_attack_offset, glm::vec3(16.0f, 28.0f, 22.0f));
	// self.ad_deathstring = " was burned by a Gargoyle\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(69186, " was burned by a Gargoyle\n")));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_GargoyleCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_GargoyleCheckAttack);
	// self.ad_th_pain = ad_garg_pain;
	self.set (&qfields::ad_th_pain, G->ad_garg_pain);
	// self.ad_th_die = ad_garg_die;
	self.set (&qfields::ad_th_die, G->ad_garg_die);
	// if(!self.ad_classtype) self.ad_classtype = ad_CT_MONGARGOYLE;
	if (!QI(self->ad_classtype))
	{
		self.set (&qfields::ad_classtype, G->ad_CT_MONGARGOYLE);
	}
	// if (!self.ad_classgroup) self.ad_classgroup = ad_CG_WIZARD;
	if (!QI(self->ad_classgroup))
	{
		self.set (&qfields::ad_classgroup, G->ad_CG_WIZARD);
	}
	// self.ad_classmove = ad_MON_MOVEFLY;
	self.set (&qfields::ad_classmove, G->VR_ATT_DAGGER_);
	// if (self.spawnflags & ad_MON_STATUE && self.spawnflags & ad_MON_GARGOYLE_PERCH) {
	t0 = (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (t0 && t1)
	{
		// dprint("\b[GARGOYLE]\b Cannot be perch and statue!\n");
		QBUILTIN(qb::dprint, QSTR(69187, ".......... Cannot be perch and statue!\n"));
		// self.spawnflags = self.spawnflags - ad_MON_GARGOYLE_PERCH;
		self.set (&qfields::spawnflags, self->spawnflags - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.spawnflags & ad_MON_GARGOYLE_PERCH) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_th_stand = self.ad_th_walk = ad_garg_perch1;
		self.set (&qfields::ad_th_walk, G->ad_garg_perch1);
		self.set (&qfields::ad_th_stand, G->ad_garg_perch1);
		// self.ad_th_run = self.ad_th_missile = ad_gargoyle_wakeup;
		self.set (&qfields::ad_th_missile, G->ad_gargoyle_wakeup);
		self.set (&qfields::ad_th_run, G->ad_gargoyle_wakeup);
		// else if (self.spawnflags & ad_MON_STATUE) {
	}
	else if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_idle_sound = "statue/idle1.wav";
		self.set (&qfields::ad_idle_sound, game::Str (QSTR(68719, "statue/idle1.wav")));
		// self.ad_idle_sound2 = "statue/idle2.wav";
		self.set (&qfields::ad_idle_sound2, game::Str (QSTR(68720, "statue/idle2.wav")));
		// precache_sound (self.ad_idle_sound);
		QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
		// precache_sound (self.ad_idle_sound2);
		QBUILTIN(qb::precache_sound, self->ad_idle_sound2.bits ());
		// self.ad_spawnstatue = ad_TRUE;   // Start as a statue
		self.set (&qfields::ad_spawnstatue, G->TRUE_);
		// self.ad_poisonous = ad_FALSE;    // Cannot be status + poison
		self.set (&qfields::ad_poisonous, 0.0f);
		// self.ad_th_stand = ad_gargoyle_statue; // Stone idle pose
		self.set (&qfields::ad_th_stand, G->ad_gargoyle_statue);
		// self.ad_think1 = ad_gargoyle_wakeup;  // Wakeup statue angry at player
		self.set (&qfields::ad_think1, G->ad_gargoyle_wakeup);
		// self.skin = 1;      // Stone like skin
		self.set (&qfields::skin, 1.0f);
		// self.ad_gib1skin = self.ad_gib2skin = 1;
		self.set (&qfields::ad_gib2skin, 1.0f);
		self.set (&qfields::ad_gib1skin, 1.0f);
		// self.pos1_x = $perch1;
		QSETF(G->self, fld::pos1_x, 568058, 88.0f);
		// self.pos1_y = $perch24;
		QSETF(G->self, fld::pos1_y, 568060, 111.0f);
		// self.pos1_z = fabs(self.pos1_y - self.pos1_x);
		F(OFS_RETURN) = qbi::fabs(self->pos1.y - self->pos1.x);
		QSETF(G->self, fld::pos1_z, 568066, F(OFS_RETURN));
		// self.frame = rint(self.pos1_x + random() * self.pos1_z);
		t0 = self->pos1.x;
		F(OFS_RETURN) = qbi::random();
		F(OFS_RETURN) = qbi::rint(t0 + (F(OFS_RETURN) * self->pos1.z));
		self.set (&qfields::frame, F(OFS_RETURN));
		// else if (self.ad_classtype == ad_CT_MINIONGARGOYLE) {
	}
	else if (self->ad_classtype == G->ad_CT_MINIONGARGOYLE)
	{
		// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_gargoyle_grow;
		self.set (&qfields::ad_th_run, G->ad_gargoyle_grow);
		self.set (&qfields::ad_th_walk, G->ad_gargoyle_grow);
		self.set (&qfields::ad_th_stand, G->ad_gargoyle_grow);
		// self.ad_th_missile = ad_SUB_Null;
		self.set (&qfields::ad_th_missile, G->ad_SUB_Null);
		// else {
		// self.ad_th_stand = ad_garg_idle1;
	}
	else
	{
		self.set (&qfields::ad_th_stand, G->ad_garg_idle1);
		// self.ad_th_walk = ad_garg_walk1;
		self.set (&qfields::ad_th_walk, G->ad_garg_walk1);
		// self.ad_th_run = ad_garg_run1;
		self.set (&qfields::ad_th_run, G->ad_garg_run1);
		// self.ad_th_missile = ad_garg_fire1;
		self.set (&qfields::ad_th_missile, G->ad_garg_fire1);
		// ad_monster_start();
	}
	qc::ad_monster_start();
	// };
}

// ad/ad_mon_gargoyle.qc:540
void ad_minion_gargoyle (glm::vec3 ad_minion_org, int ad_minion_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minion_gargoyle, 2);
	const Ent self = game::self ();
	float t0;
	int ad_minion;
	// if (ad_entity_pcontent(ad_minion_org)) return;
	t0 = qc::ad_entity_pcontent(ad_minion_org) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// ad_update_minioncount(self, 1);   // Update spawn counters
	qc::ad_update_minioncount(G->self.ofs (), 1.0f);
	// ad_minion = spawn();
	ad_minion = QBUILTINI(qb::spawn);
	// ad_minion.classname = "monster_gargoyle"; // For function searching
	Ent (ad_minion).set (&qfields::classname, game::Str (QSTR(57096, "monster_gargoyle")));
	// setorigin(ad_minion, ad_minion_org);   // Move to new location
	QBUILTIN(qb::setorigin, ad_minion, ad_minion_org);
	// ad_minion.owner = self;     // Spawner Parent Link
	Ent (ad_minion).set (&qfields::owner, G->self);
	// ad_minion.effects = ad_minion.flags = 0;  // make sure are blank
	Ent (ad_minion).set (&qfields::flags, 0.0f);
	Ent (ad_minion).set (&qfields::effects, 0.0f);
	// ad_minion.ad_gibondeath = 1;     // Always gib on death
	Ent (ad_minion).set (&qfields::ad_gibondeath, 1.0f);
	// ad_minion.ad_classtype = ad_CT_MINIONGARGOYLE; // Special minion class
	Ent (ad_minion).set (&qfields::ad_classtype, G->ad_CT_MINIONGARGOYLE);
	// ad_minion.enemy = ad_minion_targ;    // Target to attack
	Ent (ad_minion).set (&qfields::enemy, Ent (ad_minion_targ));
	// ad_minion.spawnflags = 0;
	Ent (ad_minion).set (&qfields::spawnflags, 0.0f);
	// ad_minion.ad_classgroup = ad_CG_DEMON;   // Don't turn on master
	Ent (ad_minion).set (&qfields::ad_classgroup, G->ad_CG_DEMON);
	// ad_minion.ad_minion_active = ad_TRUE;   // Minion flag
	Ent (ad_minion).set (&qfields::ad_minion_active, G->TRUE_);
	// ad_minion.ad_bodyfadeaway = ad_TRUE;    // Get rid of body
	Ent (ad_minion).set (&qfields::ad_bodyfadeaway, G->TRUE_);
	// if (ad_gibpoison && self.ad_poisonous == ad_TRUE) {
	t0 = G->ad_gibpoison != 0.0f;
	if (QI(t0))
	{
		t0 = self->ad_poisonous == G->TRUE_;
	}
	if (G->ad_gibpoison && t0)
	{
		// ad_minion.ad_poisonous = self.ad_poisonous; // carry over from host spawner
		Ent (ad_minion).set (&qfields::ad_poisonous, self->ad_poisonous);
		// ad_minion.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		Ent (ad_minion).set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
	}
	// ad_minion.ad_infightextra = self.ad_infightextra;
	Ent (ad_minion).set (&qfields::ad_infightextra, self->ad_infightextra);
	// ad_minion.mdl = "progs/mon_gargoyle.mdl";
	Ent (ad_minion).set (&qfields::mdl, game::Str (QSTR(69170, "progs/mon_gargoyle.mdl")));
	// ad_minion.ad_headmdl = "progs/h_gargoyle.mdl";
	Ent (ad_minion).set (&qfields::ad_headmdl, game::Str (QSTR(69171, "progs/h_gargoyle.mdl")));
	// ad_minion.ad_gib1mdl = "progs/gib_gargwing1.mdl"; // Left wing
	Ent (ad_minion).set (&qfields::ad_gib1mdl, game::Str (QSTR(69172, "progs/gib_gargwing1.mdl")));
	// ad_minion.ad_gib2mdl = "progs/gib_gargwing2.mdl"; // Right wing
	Ent (ad_minion).set (&qfields::ad_gib2mdl, game::Str (QSTR(69173, "progs/gib_gargwing2.mdl")));
	// ad_minion.ad_pain_sound = "gargoyle/pain75.wav";
	Ent (ad_minion).set (&qfields::ad_pain_sound, game::Str (QSTR(69180, "gargoyle/pain75.wav")));
	// ad_minion.ad_pain_sound2 = "gargoyle/pain100.wav";
	Ent (ad_minion).set (&qfields::ad_pain_sound2, game::Str (QSTR(69181, "gargoyle/pain100.wav")));
	// ad_minion.ad_idle_sound = "gargoyle/idle1.wav";
	Ent (ad_minion).set (&qfields::ad_idle_sound, game::Str (QSTR(69174, "gargoyle/idle1.wav")));
	// ad_minion.ad_idle_soundcom = "gargoyle/perch1.wav";
	Ent (ad_minion).set (&qfields::ad_idle_soundcom, game::Str (QSTR(69175, "gargoyle/perch1.wav")));
	// ad_minion.ad_idle_soundcom2 = "gargoyle/perch2.wav";
	Ent (ad_minion).set (&qfields::ad_idle_soundcom2, game::Str (QSTR(69176, "gargoyle/perch2.wav")));
	// ad_minion.ad_sight_sound = "gargoyle/sight1.wav";
	Ent (ad_minion).set (&qfields::ad_sight_sound, game::Str (QSTR(69182, "gargoyle/sight1.wav")));
	// ad_minion.nextthink = time + 0.01;
	Ent (ad_minion).set (&qfields::nextthink, G->time + 0.00999999978f);
	// ad_minion.think = ad_setup_gargoyle;
	Ent (ad_minion).set (&qfields::think, G->ad_setup_gargoyle);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_gargoylewings ()
{
	float *const qg = qcvm->globals;
	qc::ad_gargoylewings ();
	QCPP_DONEG();
}
void ad_garg_idle1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_idle1 ();
	QCPP_DONEG();
}
void ad_garg_idle2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_idle2 ();
	QCPP_DONEG();
}
void ad_garg_idle3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_idle3 ();
	QCPP_DONEG();
}
void ad_garg_idle4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_idle4 ();
	QCPP_DONEG();
}
void ad_garg_idle5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_idle5 ();
	QCPP_DONEG();
}
void ad_garg_idle6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_idle6 ();
	QCPP_DONEG();
}
void ad_garg_idle7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_idle7 ();
	QCPP_DONEG();
}
void ad_garg_idle8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_idle8 ();
	QCPP_DONEG();
}
void ad_garg_idle9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_idle9 ();
	QCPP_DONEG();
}
void ad_garg_idle10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_idle10 ();
	QCPP_DONEG();
}
void ad_garg_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_walk1 ();
	QCPP_DONEG();
}
void ad_garg_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_walk2 ();
	QCPP_DONEG();
}
void ad_garg_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_walk3 ();
	QCPP_DONEG();
}
void ad_garg_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_walk4 ();
	QCPP_DONEG();
}
void ad_garg_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_walk5 ();
	QCPP_DONEG();
}
void ad_garg_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_walk6 ();
	QCPP_DONEG();
}
void ad_garg_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_walk7 ();
	QCPP_DONEG();
}
void ad_garg_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_walk8 ();
	QCPP_DONEG();
}
void ad_garg_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_walk9 ();
	QCPP_DONEG();
}
void ad_garg_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_walk10 ();
	QCPP_DONEG();
}
void ad_garg_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_run1 ();
	QCPP_DONEG();
}
void ad_garg_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_run2 ();
	QCPP_DONEG();
}
void ad_garg_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_run3 ();
	QCPP_DONEG();
}
void ad_garg_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_run4 ();
	QCPP_DONEG();
}
void ad_garg_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_run5 ();
	QCPP_DONEG();
}
void ad_garg_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_run6 ();
	QCPP_DONEG();
}
void ad_garg_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_run7 ();
	QCPP_DONEG();
}
void ad_garg_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_run8 ();
	QCPP_DONEG();
}
void ad_garg_run9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_run9 ();
	QCPP_DONEG();
}
void ad_garg_run10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_run10 ();
	QCPP_DONEG();
}
void ad_garg_fbthrow ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_fbthrow ();
	QCPP_DONEG();
}
void ad_garg_fbfinish ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_fbfinish ();
	QCPP_DONEG();
}
void ad_garg_fbupdate ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_fbupdate (F(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void ad_garg_fire1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_fire1 ();
	QCPP_DONEG();
}
void ad_garg_fire2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_fire2 ();
	QCPP_DONEG();
}
void ad_garg_fire3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_fire3 ();
	QCPP_DONEG();
}
void ad_garg_fire4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_fire4 ();
	QCPP_DONEG();
}
void ad_garg_fire5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_fire5 ();
	QCPP_DONEG();
}
void ad_garg_fire6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_fire6 ();
	QCPP_DONEG();
}
void ad_garg_fire7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_fire7 ();
	QCPP_DONEG();
}
void ad_garg_fire8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_fire8 ();
	QCPP_DONEG();
}
void ad_garg_fire9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_fire9 ();
	QCPP_DONEG();
}
void ad_garg_fire10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_fire10 ();
	QCPP_DONEG();
}
void ad_garg_perch1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_perch1 ();
	QCPP_DONEG();
}
void ad_garg_perch2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_perch2 ();
	QCPP_DONEG();
}
void ad_garg_perch3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_perch3 ();
	QCPP_DONEG();
}
void ad_garg_perch4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_perch4 ();
	QCPP_DONEG();
}
void ad_garg_perch5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_perch5 ();
	QCPP_DONEG();
}
void ad_garg_perch6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_perch6 ();
	QCPP_DONEG();
}
void ad_garg_perch7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_perch7 ();
	QCPP_DONEG();
}
void ad_garg_perch8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_perch8 ();
	QCPP_DONEG();
}
void ad_garg_perch9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_perch9 ();
	QCPP_DONEG();
}
void ad_garg_perch10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_perch10 ();
	QCPP_DONEG();
}
void ad_garg_perch11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_perch11 ();
	QCPP_DONEG();
}
void ad_garg_perch12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_perch12 ();
	QCPP_DONEG();
}
void ad_garg_wakeup1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_wakeup1 ();
	QCPP_DONEG();
}
void ad_garg_wakeup2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_wakeup2 ();
	QCPP_DONEG();
}
void ad_garg_wakeup3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_wakeup3 ();
	QCPP_DONEG();
}
void ad_garg_wakeup4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_wakeup4 ();
	QCPP_DONEG();
}
void ad_garg_wakeup5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_wakeup5 ();
	QCPP_DONEG();
}
void ad_garg_wakeup6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_wakeup6 ();
	QCPP_DONEG();
}
void ad_gargoyle_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_gargoyle_wakeup ();
	QCPP_DONEG();
}
void ad_gargoyle_statue ()
{
	float *const qg = qcvm->globals;
	qc::ad_gargoyle_statue ();
	QCPP_DONEG();
}
void ad_gargoyle_growangle ()
{
	float *const qg = qcvm->globals;
	qc::ad_gargoyle_growangle ();
	QCPP_DONEG();
}
void ad_gargoyle_grow1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gargoyle_grow1 ();
	QCPP_DONEG();
}
void ad_gargoyle_grow2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gargoyle_grow2 ();
	QCPP_DONEG();
}
void ad_gargoyle_grow3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gargoyle_grow3 ();
	QCPP_DONEG();
}
void ad_gargoyle_grow4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gargoyle_grow4 ();
	QCPP_DONEG();
}
void ad_gargoyle_grow5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gargoyle_grow5 ();
	QCPP_DONEG();
}
void ad_gargoyle_grow6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gargoyle_grow6 ();
	QCPP_DONEG();
}
void ad_gargoyle_grow7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gargoyle_grow7 ();
	QCPP_DONEG();
}
void ad_gargoyle_grow8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gargoyle_grow8 ();
	QCPP_DONEG();
}
void ad_gargoyle_grow9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gargoyle_grow9 ();
	QCPP_DONEG();
}
void ad_gargoyle_grow10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_gargoyle_grow10 ();
	QCPP_DONEG();
}
void ad_gargoyle_grow ()
{
	float *const qg = qcvm->globals;
	qc::ad_gargoyle_grow ();
	QCPP_DONEG();
}
void ad_garg_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_pain1 ();
	QCPP_DONEG();
}
void ad_garg_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_pain2 ();
	QCPP_DONEG();
}
void ad_garg_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_pain3 ();
	QCPP_DONEG();
}
void ad_garg_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_pain4 ();
	QCPP_DONEG();
}
void ad_garg_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_pain5 ();
	QCPP_DONEG();
}
void ad_garg_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_garg_death1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_death1 ();
	QCPP_DONEG();
}
void ad_garg_death2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_death2 ();
	QCPP_DONEG();
}
void ad_garg_death3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_death3 ();
	QCPP_DONEG();
}
void ad_garg_death4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_death4 ();
	QCPP_DONEG();
}
void ad_garg_death5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_death5 ();
	QCPP_DONEG();
}
void ad_garg_death6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_death6 ();
	QCPP_DONEG();
}
void ad_garg_death7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_death7 ();
	QCPP_DONEG();
}
void ad_garg_death8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_death8 ();
	QCPP_DONEG();
}
void ad_garg_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_garg_die ();
	QCPP_DONEG();
}
void ad_monster_gargoyle ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_gargoyle ();
	QCPP_DONEG();
}
void ad_monster_minotaurminion ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_minotaurminion ();
	QCPP_DONEG();
}
void ad_setup_gargoyle ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_gargoyle ();
	QCPP_DONEG();
}
void ad_minion_gargoyle ()
{
	float *const qg = qcvm->globals;
	qc::ad_minion_gargoyle (QV(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct
