// ad_player.cpp -- the game code of QuakeC's ad/ad_player.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_player.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/ad_items.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_player.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int frame = 30;
constexpr int velocity = 16;
constexpr int ad_pain_finished = 3035;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int avelocity_y = 23;
constexpr int angles = 19;
constexpr int angles_y = 20;
constexpr int angles_z = 21;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int remove = 14;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_frame_pause = 10626;
constexpr int ad_player_axe1 = 10627;
constexpr int ad_player_axe2 = 10628;
constexpr int ad_player_axe3 = 10629;
constexpr int ad_player_axe4 = 10630;
constexpr int ad_player_axeb1 = 10631;
constexpr int ad_player_axeb2 = 10632;
constexpr int ad_player_axeb3 = 10633;
constexpr int ad_player_axeb4 = 10634;
constexpr int ad_player_axec1 = 10635;
constexpr int ad_player_axec2 = 10636;
constexpr int ad_player_axec3 = 10637;
constexpr int ad_player_axec4 = 10638;
constexpr int ad_player_axed1 = 10639;
constexpr int ad_player_axed2 = 10640;
constexpr int ad_player_axed3 = 10641;
constexpr int ad_player_axed4 = 10642;
constexpr int ad_player_axee1 = 10643;
constexpr int ad_player_axee2 = 10644;
constexpr int ad_player_axee3 = 10645;
constexpr int ad_player_axee4 = 10646;
constexpr int ad_player_stand1 = 10647;
constexpr int ad_player_run = 10648;
constexpr int ad_player_run_nofeet = 10649;
constexpr int ad_remoteplayer_run = 10650;
constexpr int ad_player_ghreset = 10651;
constexpr int ad_player_grapple1 = 10652;
constexpr int ad_player_grapple2 = 10653;
constexpr int ad_player_grapple3 = 10654;
constexpr int ad_player_grapple4 = 10655;
constexpr int ad_player_grapple5 = 10656;
constexpr int ad_player_sgreset = 10657;
constexpr int ad_player_sg1 = 10658;
constexpr int ad_player_sg2 = 10659;
constexpr int ad_player_sg3 = 10660;
constexpr int ad_player_sg4 = 10661;
constexpr int ad_player_sg5 = 10662;
constexpr int ad_player_ssgreset = 10663;
constexpr int ad_player_supersg1 = 10664;
constexpr int ad_player_supersg2 = 10665;
constexpr int ad_player_supersg3 = 10666;
constexpr int ad_player_supersg4 = 10667;
constexpr int ad_player_supersg5 = 10668;
constexpr int ad_player_supersg6 = 10669;
constexpr int ad_nail_upd = 10670;
constexpr int ad_player_nail1 = 10671;
constexpr int ad_player_nail2 = 10672;
constexpr int ad_player_nail3 = 10673;
constexpr int ad_player_nail4 = 10674;
constexpr int ad_player_nail5 = 10675;
constexpr int ad_player_nail6 = 10676;
constexpr int ad_player_nail7 = 10677;
constexpr int ad_player_nail8 = 10678;
constexpr int ad_snail_upd = 10679;
constexpr int ad_player_snail1 = 10680;
constexpr int ad_player_snail2 = 10681;
constexpr int ad_player_snail3 = 10682;
constexpr int ad_player_snail4 = 10683;
constexpr int ad_player_snail5 = 10684;
constexpr int ad_player_snail6 = 10685;
constexpr int ad_player_snail7 = 10686;
constexpr int ad_player_snail8 = 10687;
constexpr int ad_player_plasma1 = 10688;
constexpr int ad_player_plasma2 = 10689;
constexpr int ad_player_light1 = 10690;
constexpr int ad_player_light2 = 10691;
constexpr int ad_player_rockreset = 10692;
constexpr int ad_player_rocket1 = 10693;
constexpr int ad_player_rocket2 = 10694;
constexpr int ad_player_rocket3 = 10695;
constexpr int ad_player_rocket4 = 10696;
constexpr int ad_player_rocket5 = 10697;
constexpr int ad_player_rocket6 = 10698;
constexpr int ad_player_grenreset = 10699;
constexpr int ad_player_grenade1 = 10700;
constexpr int ad_player_grenade2 = 10701;
constexpr int ad_player_grenade3 = 10702;
constexpr int ad_player_grenade4 = 10703;
constexpr int ad_player_grenade5 = 10704;
constexpr int ad_player_grenade6 = 10705;
constexpr int ad_death_bubble_spawn = 10706;
constexpr int ad_death_bubbles = 10707;
constexpr int ad_PainSound = 10708;
constexpr int ad_player_pain1 = 10709;
constexpr int ad_player_pain2 = 10710;
constexpr int ad_player_pain3 = 10711;
constexpr int ad_player_pain4 = 10712;
constexpr int ad_player_pain5 = 10713;
constexpr int ad_player_pain6 = 10714;
constexpr int ad_player_axpain1 = 10715;
constexpr int ad_player_axpain2 = 10716;
constexpr int ad_player_axpain3 = 10717;
constexpr int ad_player_axpain4 = 10718;
constexpr int ad_player_axpain5 = 10719;
constexpr int ad_player_axpain6 = 10720;
constexpr int ad_player_pain = 10721;
constexpr int ad_player_dead = 10722;
constexpr int ad_player_diea1 = 10723;
constexpr int ad_player_diea2 = 10724;
constexpr int ad_player_diea3 = 10725;
constexpr int ad_player_diea4 = 10726;
constexpr int ad_player_diea5 = 10727;
constexpr int ad_player_diea6 = 10728;
constexpr int ad_player_diea7 = 10729;
constexpr int ad_player_diea8 = 10730;
constexpr int ad_player_diea9 = 10731;
constexpr int ad_player_diea10 = 10732;
constexpr int ad_player_diea11 = 10733;
constexpr int ad_player_dieb1 = 10734;
constexpr int ad_player_dieb2 = 10735;
constexpr int ad_player_dieb3 = 10736;
constexpr int ad_player_dieb4 = 10737;
constexpr int ad_player_dieb5 = 10738;
constexpr int ad_player_dieb6 = 10739;
constexpr int ad_player_dieb7 = 10740;
constexpr int ad_player_dieb8 = 10741;
constexpr int ad_player_dieb9 = 10742;
constexpr int ad_player_diec1 = 10743;
constexpr int ad_player_diec2 = 10744;
constexpr int ad_player_diec3 = 10745;
constexpr int ad_player_diec4 = 10746;
constexpr int ad_player_diec5 = 10747;
constexpr int ad_player_diec6 = 10748;
constexpr int ad_player_diec7 = 10749;
constexpr int ad_player_diec8 = 10750;
constexpr int ad_player_diec9 = 10751;
constexpr int ad_player_diec10 = 10752;
constexpr int ad_player_diec11 = 10753;
constexpr int ad_player_diec12 = 10754;
constexpr int ad_player_diec13 = 10755;
constexpr int ad_player_diec14 = 10756;
constexpr int ad_player_diec15 = 10757;
constexpr int ad_player_died1 = 10758;
constexpr int ad_player_died2 = 10759;
constexpr int ad_player_died3 = 10760;
constexpr int ad_player_died4 = 10761;
constexpr int ad_player_died5 = 10762;
constexpr int ad_player_died6 = 10763;
constexpr int ad_player_died7 = 10764;
constexpr int ad_player_died8 = 10765;
constexpr int ad_player_died9 = 10766;
constexpr int ad_player_diee1 = 10767;
constexpr int ad_player_diee2 = 10768;
constexpr int ad_player_diee3 = 10769;
constexpr int ad_player_diee4 = 10770;
constexpr int ad_player_diee5 = 10771;
constexpr int ad_player_diee6 = 10772;
constexpr int ad_player_diee7 = 10773;
constexpr int ad_player_diee8 = 10774;
constexpr int ad_player_diee9 = 10775;
constexpr int ad_player_die_ax1 = 10776;
constexpr int ad_player_die_ax2 = 10777;
constexpr int ad_player_die_ax3 = 10778;
constexpr int ad_player_die_ax4 = 10779;
constexpr int ad_player_die_ax5 = 10780;
constexpr int ad_player_die_ax6 = 10781;
constexpr int ad_player_die_ax7 = 10782;
constexpr int ad_player_die_ax8 = 10783;
constexpr int ad_player_die_ax9 = 10784;
constexpr int ad_player_death_sound = 10785;
constexpr int ad_player_gib = 10786;
constexpr int ad_player_death = 10787;
constexpr int ad_set_suicide_frame = 10788;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_player.qc:67
float ad_frame_pause ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_frame_pause, 4);
	// if (ad_intermission_running > 0 || ad_cinematic_running > 0) return ad_TRUE;
	if ((G->ad_intermission_running > 0.0f) || (G->ad_cinematic_running > 0.0f))
	{
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_player.qc:85
void ad_player_axe1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axe1, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_axe1 = [$axatt1, ad_player_axe2 ] {if (!ad_frame_pause()) self.weaponframe=1;};
	QCPP_STATE(119.0f, G->ad_player_axe2);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 1.0f);
	}
}

// ad/ad_player.qc:86
void ad_player_axe2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axe2, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_axe2 = [$axatt2, ad_player_axe3 ] {if (!ad_frame_pause()) self.weaponframe=2;};
	QCPP_STATE(120.0f, G->ad_player_axe3);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 2.0f);
	}
}

// ad/ad_player.qc:87
void ad_player_axe3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axe3, 2);
	float t0;
	// void() ad_player_axe3 = [$axatt3, ad_player_axe4 ] {if (!ad_frame_pause()) {self.weaponframe=3;ad_W_FireAxe();} };
	QCPP_STATE(121.0f, G->ad_player_axe4);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		game::self ().set (&qfields::weaponframe, 3.0f);
		qc::ad_W_FireAxe();
	}
}

// ad/ad_player.qc:88
void ad_player_axe4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axe4, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_axe4 = [$axatt4, ad_player_run ] {if (!ad_frame_pause()) self.weaponframe=4;};
	QCPP_STATE(122.0f, G->ad_player_run);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 4.0f);
	}
}

// ad/ad_player.qc:90
void ad_player_axeb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axeb1, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_axeb1 = [$axattb1, ad_player_axeb2 ] {if (!ad_frame_pause()) self.weaponframe=5;};
	QCPP_STATE(125.0f, G->ad_player_axeb2);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 5.0f);
	}
}

// ad/ad_player.qc:91
void ad_player_axeb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axeb2, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_axeb2 = [$axattb2, ad_player_axeb3 ] {if (!ad_frame_pause()) self.weaponframe=6;};
	QCPP_STATE(126.0f, G->ad_player_axeb3);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 6.0f);
	}
}

// ad/ad_player.qc:92
void ad_player_axeb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axeb3, 2);
	float t0;
	// void() ad_player_axeb3 = [$axattb3, ad_player_axeb4 ] {if (!ad_frame_pause()) {self.weaponframe=7;ad_W_FireAxe();} };
	QCPP_STATE(127.0f, G->ad_player_axeb4);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		game::self ().set (&qfields::weaponframe, 7.0f);
		qc::ad_W_FireAxe();
	}
}

// ad/ad_player.qc:93
void ad_player_axeb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axeb4, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_axeb4 = [$axattb4, ad_player_run ] {if (!ad_frame_pause()) self.weaponframe=8;};
	QCPP_STATE(128.0f, G->ad_player_run);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 8.0f);
	}
}

// ad/ad_player.qc:95
void ad_player_axec1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axec1, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_axec1 = [$axattc1, ad_player_axec2 ] {if (!ad_frame_pause()) self.weaponframe=9;};
	QCPP_STATE(131.0f, G->ad_player_axec2);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 9.0f);
	}
}

// ad/ad_player.qc:96
void ad_player_axec2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axec2, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_axec2 = [$axattc2, ad_player_axec3 ] {if (!ad_frame_pause()) self.weaponframe=10;};
	QCPP_STATE(132.0f, G->ad_player_axec3);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 10.0f);
	}
}

// ad/ad_player.qc:97
void ad_player_axec3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axec3, 2);
	float t0;
	// void() ad_player_axec3 = [$axattc3, ad_player_axec4 ] {if (!ad_frame_pause()) {self.weaponframe=11;ad_W_FireAxe();} };
	QCPP_STATE(133.0f, G->ad_player_axec4);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		game::self ().set (&qfields::weaponframe, 11.0f);
		qc::ad_W_FireAxe();
	}
}

// ad/ad_player.qc:98
void ad_player_axec4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axec4, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_axec4 = [$axattc4, ad_player_run ] {if (!ad_frame_pause()) self.weaponframe=12;};
	QCPP_STATE(134.0f, G->ad_player_run);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 12.0f);
	}
}

// ad/ad_player.qc:100
void ad_player_axed1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axed1, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_axed1 = [$axattd1, ad_player_axed2 ] {if (!ad_frame_pause()) self.weaponframe=13;};
	QCPP_STATE(137.0f, G->ad_player_axed2);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 13.0f);
	}
}

// ad/ad_player.qc:101
void ad_player_axed2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axed2, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_axed2 = [$axattd2, ad_player_axed3 ] {if (!ad_frame_pause()) self.weaponframe=14;};
	QCPP_STATE(138.0f, G->ad_player_axed3);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 14.0f);
	}
}

// ad/ad_player.qc:102
void ad_player_axed3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axed3, 2);
	float t0;
	// void() ad_player_axed3 = [$axattd3, ad_player_axed4 ] {if (!ad_frame_pause()) {self.weaponframe=15;ad_W_FireAxe();} };
	QCPP_STATE(139.0f, G->ad_player_axed4);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		game::self ().set (&qfields::weaponframe, 15.0f);
		qc::ad_W_FireAxe();
	}
}

// ad/ad_player.qc:103
void ad_player_axed4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axed4, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_axed4 = [$axattd4, ad_player_run ] {if (!ad_frame_pause()) self.weaponframe=16;};
	QCPP_STATE(140.0f, G->ad_player_run);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 16.0f);
	}
}

// ad/ad_player.qc:105
void ad_player_axee1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axee1, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_axee1 = [$axattd1, ad_player_axee2 ] {if (!ad_frame_pause()) self.weaponframe=17;};
	QCPP_STATE(137.0f, G->ad_player_axee2);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 17.0f);
	}
}

// ad/ad_player.qc:106
void ad_player_axee2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axee2, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_axee2 = [$axattd2, ad_player_axee3 ] {if (!ad_frame_pause()) self.weaponframe=18;};
	QCPP_STATE(138.0f, G->ad_player_axee3);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 18.0f);
	}
}

// ad/ad_player.qc:107
void ad_player_axee3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axee3, 2);
	float t0;
	// void() ad_player_axee3 = [$axattd3, ad_player_axee4 ] {if (!ad_frame_pause()) {self.weaponframe=19;ad_W_FireAxe();} };
	QCPP_STATE(139.0f, G->ad_player_axee4);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		game::self ().set (&qfields::weaponframe, 19.0f);
		qc::ad_W_FireAxe();
	}
}

// ad/ad_player.qc:108
void ad_player_axee4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axee4, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_axee4 = [$axattd4, ad_player_run ] {if (!ad_frame_pause()) self.weaponframe=20;};
	QCPP_STATE(140.0f, G->ad_player_run);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 20.0f);
	}
}

// ad/ad_player.qc:111
void ad_player_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_stand1, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_stand1 =[ $axstnd1, ad_player_stand1 ] {
	QCPP_STATE(17.0f, G->ad_player_stand1);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.weaponframe=ad_IDLE_WEAPON_FRAME;
	self.set (&qfields::weaponframe, 0.0f);
	// if (self.velocity_x || self.velocity_y) {
	t0 = self->velocity.x;
	if (t0 || self->velocity.y)
	{
		// self.ad_walkframe = 0;
		self.set (&qfields::ad_walkframe, 0.0f);
		// ad_player_run();
		qc::ad_player_run();
		// return;
		return;
	}
	// if (self.weapon == ad_IT_AXE) {
	if (self->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		// if (self.ad_walkframe >= 12) self.ad_walkframe = 0;
		if (self->ad_walkframe >= 12.0f)
		{
			self.set (&qfields::ad_walkframe, 0.0f);
		}
		// self.frame = $axstnd1 + self.ad_walkframe;
		self.set (&qfields::frame, 17.0f + self->ad_walkframe);
		// else {
		// if (self.ad_walkframe >= 5) self.ad_walkframe = 0;
	}
	else
	{
		if (self->ad_walkframe >= 5.0f)
		{
			self.set (&qfields::ad_walkframe, 0.0f);
		}
		// self.frame = $stand1 + self.ad_walkframe;
		self.set (&qfields::frame, 12.0f + self->ad_walkframe);
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// };
}

// ad/ad_player.qc:134
void ad_player_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_run, 2);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// void() ad_player_run =[ $rockrun1, ad_player_run ] {
	QCPP_STATE(6.0f, G->ad_player_run);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.weaponframe = ad_IDLE_WEAPON_FRAME;
	self.set (&qfields::weaponframe, 0.0f);
	// if (!self.velocity_x && !self.velocity_y) {
	t0 = !self->velocity.x;
	if (QI(t0))
	{
		t1 = !self->velocity.y;
	}
	if (t0 && t1)
	{
		// self.ad_walkframe = 0;
		self.set (&qfields::ad_walkframe, 0.0f);
		// ad_player_stand1();
		qc::ad_player_stand1();
		// return;
		return;
	}
	// if (self.weapon == ad_IT_AXE) {
	if (self->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		// if (self.ad_walkframe >= 6) self.ad_walkframe = 0;
		if (self->ad_walkframe >= 6.0f)
		{
			self.set (&qfields::ad_walkframe, 0.0f);
		}
		// self.frame = $axrun1 + self.ad_walkframe;
		t1 = QF(QCPP_ADDRESS(G->self, fld::frame, 507493));
		QCPP_STOREP(QI(t1), QI(self->ad_walkframe));
		// else {
		// if (self.ad_walkframe >= 6) self.ad_walkframe = 0;
	}
	else
	{
		if (self->ad_walkframe >= 6.0f)
		{
			self.set (&qfields::ad_walkframe, 0.0f);
		}
		// self.frame = self.frame + self.ad_walkframe;
		t0 = self->frame + self->ad_walkframe;
		t1 = QF(QCPP_ADDRESS(G->self, fld::frame, 507504));
		QCPP_STOREP(QI(t1), QI(t0));
		// if ((self.ad_walkframe == 2 || self.ad_walkframe == 5) &&
	}
	t0 = self->ad_walkframe == 2.0f;
	if (!QI(t0))
	{
		t1 = self->ad_walkframe == 5.0f;
	}
	t0 = t0 || t1;
	if (QI(t0))
	{
		// self.flags & ad_FL_ONGROUND) {
		t1 = (float)((int)self->flags & (int)G->FL_ONGROUND_);
	}
	if (t0 && t1)
	{
		// self.cnt = fabs(self.velocity_x + self.velocity_y);
		F(OFS_RETURN) = qbi::fabs(self->velocity.x + self->velocity.y);
		self.set (&qfields::cnt, F(OFS_RETURN));
		// if (self.cnt > 50) ad_monster_footstep(ad_FALSE);
		if (self->cnt > 50.0f)
		{
			qc::ad_monster_footstep(G->cVR_OffHand);
		}
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// };
}

// ad/ad_player.qc:167
void ad_player_run_nofeet ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_run_nofeet, 2);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// void() ad_player_run_nofeet =[ $rockrun1, ad_player_run ] {
	QCPP_STATE(6.0f, G->ad_player_run);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.weaponframe = ad_IDLE_WEAPON_FRAME;
	self.set (&qfields::weaponframe, 0.0f);
	// if (!self.velocity_x && !self.velocity_y) {
	t0 = !self->velocity.x;
	if (QI(t0))
	{
		t1 = !self->velocity.y;
	}
	if (t0 && t1)
	{
		// self.ad_walkframe = 0;
		self.set (&qfields::ad_walkframe, 0.0f);
		// ad_player_stand1();
		qc::ad_player_stand1();
		// return;
		return;
	}
	// if (self.weapon == ad_IT_AXE) {
	if (self->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		// if (self.ad_walkframe >= 6) self.ad_walkframe = 0;
		if (self->ad_walkframe >= 6.0f)
		{
			self.set (&qfields::ad_walkframe, 0.0f);
		}
		// self.frame = $axrun1 + self.ad_walkframe;
		self.set (&qfields::frame, self->ad_walkframe);
		// else {
		// if (self.ad_walkframe >= 6) self.ad_walkframe = 0;
	}
	else
	{
		if (self->ad_walkframe >= 6.0f)
		{
			self.set (&qfields::ad_walkframe, 0.0f);
		}
		// self.frame = self.frame + self.ad_walkframe;
		t0 = self->frame + self->ad_walkframe;
		self.set (&qfields::frame, t0);
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// };
}

// ad/ad_player.qc:194
void ad_remoteplayer_run (int ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_remoteplayer_run, 3);
	int ad_tself;
	// ad_tself = self; self = ad_targ;
	ad_tself = G->self.ofs ();
	G->self = Ent (ad_targ);
	// ad_player_run_nofeet();
	qc::ad_player_run_nofeet();
	// self = ad_tself;
	G->self = Ent (ad_tself);
	// };
}

// ad/ad_player.qc:208
void ad_player_ghreset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_ghreset, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_ghreset =[$axattd1, ad_player_grapple2] {
	QCPP_STATE(137.0f, G->ad_player_grapple2);
	// if (!ad_frame_pause()) self.weaponframe=ad_FIRE_WEAPON_FRAME; };
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, G->TRUE_);
	}
}

// ad/ad_player.qc:213
void ad_player_grapple1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_grapple1, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_grapple1 =[$axattd1, ad_player_grapple2] {
	QCPP_STATE(137.0f, G->ad_player_grapple2);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.weaponframe=1; ad_W_FireGrapple();};
	self.set (&qfields::weaponframe, 1.0f);
	qc::ad_W_FireGrapple();
}

// ad/ad_player.qc:216
void ad_player_grapple2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_grapple2, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_grapple2 =[$axattd2, ad_player_grapple3] {
	QCPP_STATE(138.0f, G->ad_player_grapple3);
	// if (!ad_frame_pause()) self.weaponframe=2;};
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 2.0f);
	}
}

// ad/ad_player.qc:219
void ad_player_grapple3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_grapple3, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_grapple3 =[$axattd3, ad_player_grapple3] {
	QCPP_STATE(139.0f, G->ad_player_grapple3);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.weaponframe=2;
	self.set (&qfields::weaponframe, 2.0f);
	// if (!self.ad_gh_hookout) { ad_player_grapple5(); return; }
	if (!QI(self->ad_gh_hookout))
	{
		qc::ad_player_grapple5();
		return;
	}
	// ad_GrappleHook_Distance();
	qc::ad_GrappleHook_Distance();
	// if (self.ad_gh_hookdist >= self.ad_hookent.ad_gh_minbeam) {
	if (self->ad_gh_hookdist >= E(self->ad_hookent)->ad_gh_minbeam)
	{
		// if (self.ad_gh_onhook) { ad_player_grapple4(); return; }
		if (self->ad_gh_onhook != 0.0f)
		{
			qc::ad_player_grapple4();
			return;
		}
		// };
	}
}

// ad/ad_player.qc:228
void ad_player_grapple4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_grapple4, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_grapple4 =[$deathc4, ad_player_grapple4] {
	QCPP_STATE(73.0f, G->ad_player_grapple4);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.weaponframe=2;
	self.set (&qfields::weaponframe, 2.0f);
	// if (!self.ad_gh_hookout) { ad_player_grapple5(); return; }
	if (!QI(self->ad_gh_hookout))
	{
		qc::ad_player_grapple5();
		return;
	}
	// ad_GrappleHook_Distance();
	qc::ad_GrappleHook_Distance();
	// if (!self.ad_gh_onhook || self.ad_gh_hookdist < self.ad_hookent.ad_gh_minbeam) {
	if (!self->ad_gh_onhook || self->ad_gh_hookdist < E(self->ad_hookent)->ad_gh_minbeam)
	{
		// ad_player_grapple3(); return;
		qc::ad_player_grapple3();
		return;
	}
	// };
}

// ad/ad_player.qc:239
void ad_player_grapple5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_grapple5, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_grapple5 = [$axattd4, ad_player_run] {
	QCPP_STATE(140.0f, G->ad_player_run);
	// if (!ad_frame_pause()) self.weaponframe=1;};
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 1.0f);
	}
}

// ad/ad_player.qc:245
void ad_player_sgreset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_sgreset, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_sgreset = [$shotatt1, ad_player_sg2] {
	QCPP_STATE(113.0f, G->ad_player_sg2);
	// if (!ad_frame_pause()) self.weaponframe=ad_FIRE_WEAPON_FRAME;
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, G->TRUE_);
	}
	// };
}

// ad/ad_player.qc:249
void ad_player_sg1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_sg1, 2);
	float t0;
	// void() ad_player_sg1 = [$shotatt1, ad_player_sg1] {
	QCPP_STATE(113.0f, G->ad_player_sg1);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.weaponframe=ad_IDLE_WEAPON_FRAME;
	game::self ().set (&qfields::weaponframe, 0.0f);
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(E(G->self)->button0))
	{
		qc::ad_player_run();
		return;
	}
	// ad_W_FireShotgun ();
	qc::ad_W_FireShotgun();
	// };
}

// ad/ad_player.qc:255
void ad_player_sg2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_sg2, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_sg2 =[$shotatt2, ad_player_sg3] { if (!ad_frame_pause()) self.weaponframe=2; };
	QCPP_STATE(114.0f, G->ad_player_sg3);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 2.0f);
	}
}

// ad/ad_player.qc:256
void ad_player_sg3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_sg3, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_sg3 =[$shotatt3, ad_player_sg4] { if (!ad_frame_pause()) self.weaponframe=3; };
	QCPP_STATE(115.0f, G->ad_player_sg4);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 3.0f);
	}
}

// ad/ad_player.qc:257
void ad_player_sg4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_sg4, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_sg4 =[$shotatt4, ad_player_sg5] { if (!ad_frame_pause()) self.weaponframe=4; };
	QCPP_STATE(116.0f, G->ad_player_sg5);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 4.0f);
	}
}

// ad/ad_player.qc:258
void ad_player_sg5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_sg5, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_sg5 =[$shotatt5, ad_player_sg1] { if (!ad_frame_pause()) self.weaponframe=5; };
	QCPP_STATE(117.0f, G->ad_player_sg1);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 5.0f);
	}
}

// ad/ad_player.qc:261
void ad_player_ssgreset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_ssgreset, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_ssgreset =[$shotatt1, ad_player_supersg2] {
	QCPP_STATE(113.0f, G->ad_player_supersg2);
	// if (!ad_frame_pause()) self.weaponframe=ad_FIRE_WEAPON_FRAME;
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, G->TRUE_);
	}
	// };
}

// ad/ad_player.qc:265
void ad_player_supersg1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_supersg1, 2);
	float t0;
	// void() ad_player_supersg1 =[$shotatt1, ad_player_supersg1] {
	QCPP_STATE(113.0f, G->ad_player_supersg1);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.weaponframe=ad_IDLE_WEAPON_FRAME;
	game::self ().set (&qfields::weaponframe, 0.0f);
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(E(G->self)->button0))
	{
		qc::ad_player_run();
		return;
	}
	// ad_W_FireSuperShotgun ();
	qc::ad_W_FireSuperShotgun();
	// };
}

// ad/ad_player.qc:271
void ad_player_supersg2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_supersg2, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_supersg2 =[$shotatt2, ad_player_supersg3] { if (!ad_frame_pause()) self.weaponframe=2; };
	QCPP_STATE(114.0f, G->ad_player_supersg3);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 2.0f);
	}
}

// ad/ad_player.qc:272
void ad_player_supersg3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_supersg3, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_supersg3 =[$shotatt3, ad_player_supersg4] { if (!ad_frame_pause()) self.weaponframe=3; };
	QCPP_STATE(115.0f, G->ad_player_supersg4);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 3.0f);
	}
}

// ad/ad_player.qc:273
void ad_player_supersg4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_supersg4, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_supersg4 =[$shotatt4, ad_player_supersg5] { if (!ad_frame_pause()) self.weaponframe=4; };
	QCPP_STATE(116.0f, G->ad_player_supersg5);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 4.0f);
	}
}

// ad/ad_player.qc:274
void ad_player_supersg5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_supersg5, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_supersg5 =[$shotatt5, ad_player_supersg6] { if (!ad_frame_pause()) self.weaponframe=5; };
	QCPP_STATE(117.0f, G->ad_player_supersg6);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 5.0f);
	}
}

// ad/ad_player.qc:275
void ad_player_supersg6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_supersg6, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_supersg6 =[$shotatt6, ad_player_supersg1] {
	QCPP_STATE(118.0f, G->ad_player_supersg1);
	// if (!ad_frame_pause()) {
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		// self.weaponframe=6;
		self.set (&qfields::weaponframe, 6.0f);
		// if (self.ammo_shells < 2) { ad_forceweaponswitch(0.2); return;}
		if (self->ammo_shells < 2.0f)
		{
			qc::ad_forceweaponswitch(0.200000003f);
			return;
		}
		// };
	}
}

// ad/ad_player.qc:286
void ad_nail_upd (float ad_oframe, float ad_ox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_nail_upd, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(self->button0))
	{
		qc::ad_player_run();
		return;
	}
	// self.weaponframe = ad_oframe;
	self.set (&qfields::weaponframe, ad_oframe);
	// ad_W_FireSpikes (0,ad_ox);
	qc::ad_W_FireSpikes(0.0f, ad_ox);
	// };
}

// ad/ad_player.qc:293
void ad_player_nail1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_nail1, 4);
	// void() ad_player_nail1 =[$nailatt1, ad_player_nail2] {ad_nail_upd(1,2);};
	QCPP_STATE(103.0f, G->ad_player_nail2);
	F(OFS_PARM0) = 1.0f;
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(507786, 2, qct::ad_nail_upd);
}

// ad/ad_player.qc:294
void ad_player_nail2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_nail2, 4);
	// void() ad_player_nail2 =[$nailatt2, ad_player_nail3] {ad_nail_upd(2,-2);};
	QCPP_STATE(104.0f, G->ad_player_nail3);
	F(OFS_PARM0) = 2.0f;
	F(OFS_PARM1) = -2.0f;
	QCPP_CALL(507791, 2, qct::ad_nail_upd);
}

// ad/ad_player.qc:295
void ad_player_nail3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_nail3, 4);
	// void() ad_player_nail3 =[$nailatt1, ad_player_nail4] {ad_nail_upd(3,2);};
	QCPP_STATE(103.0f, G->ad_player_nail4);
	F(OFS_PARM0) = 3.0f;
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(507796, 2, qct::ad_nail_upd);
}

// ad/ad_player.qc:296
void ad_player_nail4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_nail4, 4);
	// void() ad_player_nail4 =[$nailatt2, ad_player_nail5] {ad_nail_upd(4,-2);};
	QCPP_STATE(104.0f, G->ad_player_nail5);
	F(OFS_PARM0) = 4.0f;
	F(OFS_PARM1) = -2.0f;
	QCPP_CALL(507801, 2, qct::ad_nail_upd);
}

// ad/ad_player.qc:297
void ad_player_nail5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_nail5, 4);
	// void() ad_player_nail5 =[$nailatt1, ad_player_nail6] {ad_nail_upd(5,2);};
	QCPP_STATE(103.0f, G->ad_player_nail6);
	F(OFS_PARM0) = 5.0f;
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(507806, 2, qct::ad_nail_upd);
}

// ad/ad_player.qc:298
void ad_player_nail6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_nail6, 4);
	// void() ad_player_nail6 =[$nailatt2, ad_player_nail7] {ad_nail_upd(6,-2);};
	QCPP_STATE(104.0f, G->ad_player_nail7);
	F(OFS_PARM0) = 6.0f;
	F(OFS_PARM1) = -2.0f;
	QCPP_CALL(507811, 2, qct::ad_nail_upd);
}

// ad/ad_player.qc:299
void ad_player_nail7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_nail7, 4);
	// void() ad_player_nail7 =[$nailatt1, ad_player_nail8] {ad_nail_upd(7,2);};
	QCPP_STATE(103.0f, G->ad_player_nail8);
	F(OFS_PARM0) = 7.0f;
	F(OFS_PARM1) = 2.0f;
	QCPP_CALL(507816, 2, qct::ad_nail_upd);
}

// ad/ad_player.qc:300
void ad_player_nail8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_nail8, 4);
	// void() ad_player_nail8 =[$nailatt2, ad_player_nail1] {ad_nail_upd(8,-2);};
	QCPP_STATE(104.0f, G->ad_player_nail1);
	F(OFS_PARM0) = 8.0f;
	F(OFS_PARM1) = -2.0f;
	QCPP_CALL(507821, 2, qct::ad_nail_upd);
}

// ad/ad_player.qc:310
void ad_snail_upd (float ad_oframe, float ad_oz, float ad_ox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_snail_upd, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(self->button0))
	{
		qc::ad_player_run();
		return;
	}
	// self.weaponframe = ad_oframe;
	self.set (&qfields::weaponframe, ad_oframe);
	// ad_W_FireSpikes (ad_oz,ad_ox);
	qc::ad_W_FireSpikes(ad_oz, ad_ox);
	// };
}

// ad/ad_player.qc:317
void ad_player_snail1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_snail1, 5);
	// void() ad_player_snail1 =[$nailatt1, ad_player_snail2] {ad_snail_upd(1,8,2.5);};
	QCPP_STATE(103.0f, G->ad_player_snail2);
	F(OFS_PARM0) = 1.0f;
	F(OFS_PARM1) = 8.0f;
	F(OFS_PARM2) = 2.5f;
	QCPP_CALL(507841, 3, qct::ad_snail_upd);
}

// ad/ad_player.qc:318
void ad_player_snail2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_snail2, 5);
	// void() ad_player_snail2 =[$nailatt2, ad_player_snail3] {ad_snail_upd(2,5.5,-3.5);};
	QCPP_STATE(104.0f, G->ad_player_snail3);
	F(OFS_PARM0) = 2.0f;
	F(OFS_PARM1) = 5.5f;
	F(OFS_PARM2) = -3.5f;
	QCPP_CALL(507847, 3, qct::ad_snail_upd);
}

// ad/ad_player.qc:319
void ad_player_snail3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_snail3, 5);
	// void() ad_player_snail3 =[$nailatt1, ad_player_snail4] {ad_snail_upd(3,3,2.5);};
	QCPP_STATE(103.0f, G->ad_player_snail4);
	F(OFS_PARM0) = 3.0f;
	F(OFS_PARM1) = 3.0f;
	F(OFS_PARM2) = 2.5f;
	QCPP_CALL(507853, 3, qct::ad_snail_upd);
}

// ad/ad_player.qc:320
void ad_player_snail4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_snail4, 5);
	// void() ad_player_snail4 =[$nailatt2, ad_player_snail5] {ad_snail_upd(4,9,0);};
	QCPP_STATE(104.0f, G->ad_player_snail5);
	F(OFS_PARM0) = 4.0f;
	F(OFS_PARM1) = 9.0f;
	F(OFS_PARM2) = 0.0f;
	QCPP_CALL(507859, 3, qct::ad_snail_upd);
}

// ad/ad_player.qc:321
void ad_player_snail5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_snail5, 5);
	// void() ad_player_snail5 =[$nailatt1, ad_player_snail6] {ad_snail_upd(5,3,-2.5);};
	QCPP_STATE(103.0f, G->ad_player_snail6);
	F(OFS_PARM0) = 5.0f;
	F(OFS_PARM1) = 3.0f;
	F(OFS_PARM2) = -2.5f;
	QCPP_CALL(507865, 3, qct::ad_snail_upd);
}

// ad/ad_player.qc:322
void ad_player_snail6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_snail6, 5);
	// void() ad_player_snail6 =[$nailatt2, ad_player_snail7] {ad_snail_upd(6,5.5,3.5);};
	QCPP_STATE(104.0f, G->ad_player_snail7);
	F(OFS_PARM0) = 6.0f;
	F(OFS_PARM1) = 5.5f;
	F(OFS_PARM2) = 3.5f;
	QCPP_CALL(507871, 3, qct::ad_snail_upd);
}

// ad/ad_player.qc:323
void ad_player_snail7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_snail7, 5);
	// void() ad_player_snail7 =[$nailatt1, ad_player_snail8] {ad_snail_upd(7,8,-2.5);};
	QCPP_STATE(103.0f, G->ad_player_snail8);
	F(OFS_PARM0) = 7.0f;
	F(OFS_PARM1) = 8.0f;
	F(OFS_PARM2) = -2.5f;
	QCPP_CALL(507877, 3, qct::ad_snail_upd);
}

// ad/ad_player.qc:324
void ad_player_snail8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_snail8, 5);
	// void() ad_player_snail8 =[$nailatt2, ad_player_snail1] {ad_snail_upd(8,2,0);};
	QCPP_STATE(104.0f, G->ad_player_snail1);
	F(OFS_PARM0) = 8.0f;
	F(OFS_PARM1) = 2.0f;
	F(OFS_PARM2) = 0.0f;
	QCPP_CALL(507883, 3, qct::ad_snail_upd);
}

// ad/ad_player.qc:327
void ad_player_plasma1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_plasma1, 2);
	float t0;
	// void() ad_player_plasma1 =[$light1, ad_player_plasma2] {
	QCPP_STATE(105.0f, G->ad_player_plasma2);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(E(G->self)->button0))
	{
		qc::ad_player_run();
		return;
	}
	// self.weaponframe = self.weaponframe + 1;
	game::self ().set (&qfields::weaponframe, E(G->self)->weaponframe + 1.0f);
	// if (self.weaponframe >= 5) self.weaponframe = ad_FIRE_WEAPON_FRAME;
	if (E(G->self)->weaponframe >= 5.0f)
	{
		game::self ().set (&qfields::weaponframe, G->TRUE_);
	}
	// ad_W_FirePlasma();
	qc::ad_W_FirePlasma();
	// };
}

// ad/ad_player.qc:334
void ad_player_plasma2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_plasma2, 2);
	float t0;
	// void() ad_player_plasma2 =[$light2, ad_player_plasma1] {
	QCPP_STATE(106.0f, G->ad_player_plasma1);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(E(G->self)->button0))
	{
		qc::ad_player_run();
		return;
	}
	// self.weaponframe = self.weaponframe + 1;
	game::self ().set (&qfields::weaponframe, E(G->self)->weaponframe + 1.0f);
	// if (self.weaponframe >= 5) self.weaponframe = ad_FIRE_WEAPON_FRAME;
	if (E(G->self)->weaponframe >= 5.0f)
	{
		game::self ().set (&qfields::weaponframe, G->TRUE_);
	}
	// ad_W_FirePlasma();
	qc::ad_W_FirePlasma();
	// };
}

// ad/ad_player.qc:343
void ad_player_light1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_light1, 2);
	float t0;
	// void() ad_player_light1 =[$light1, ad_player_light2] {
	QCPP_STATE(105.0f, G->ad_player_light2);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(E(G->self)->button0))
	{
		qc::ad_player_run();
		return;
	}
	// self.weaponframe = self.weaponframe + 1;
	game::self ().set (&qfields::weaponframe, E(G->self)->weaponframe + 1.0f);
	// if (self.weaponframe >= 5) self.weaponframe = ad_FIRE_WEAPON_FRAME;
	if (E(G->self)->weaponframe >= 5.0f)
	{
		game::self ().set (&qfields::weaponframe, G->TRUE_);
	}
	// ad_W_FireLightning();
	qc::ad_W_FireLightning();
	// };
}

// ad/ad_player.qc:350
void ad_player_light2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_light2, 2);
	float t0;
	// void() ad_player_light2 =[$light2, ad_player_light1] {
	QCPP_STATE(106.0f, G->ad_player_light1);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(E(G->self)->button0))
	{
		qc::ad_player_run();
		return;
	}
	// self.weaponframe = self.weaponframe + 1;
	game::self ().set (&qfields::weaponframe, E(G->self)->weaponframe + 1.0f);
	// if (self.weaponframe >= 5) self.weaponframe = ad_FIRE_WEAPON_FRAME;
	if (E(G->self)->weaponframe >= 5.0f)
	{
		game::self ().set (&qfields::weaponframe, G->TRUE_);
	}
	// ad_W_FireLightning();
	qc::ad_W_FireLightning();
	// };
}

// ad/ad_player.qc:359
void ad_player_rockreset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_rockreset, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_rockreset =[$rockatt1, ad_player_rocket2] {
	QCPP_STATE(107.0f, G->ad_player_rocket2);
	// if (!ad_frame_pause()) self.weaponframe=ad_FIRE_WEAPON_FRAME;
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, G->TRUE_);
	}
	// };
}

// ad/ad_player.qc:363
void ad_player_rocket1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_rocket1, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_rocket1 =[$rockatt1, ad_player_rocket1] {
	QCPP_STATE(107.0f, G->ad_player_rocket1);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.weaponframe=ad_IDLE_WEAPON_FRAME;
	self.set (&qfields::weaponframe, 0.0f);
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(self->button0))
	{
		qc::ad_player_run();
		return;
	}
	// ad_W_FireRocket();
	qc::ad_W_FireRocket();
	// };
}

// ad/ad_player.qc:369
void ad_player_rocket2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_rocket2, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_rocket2 =[$rockatt2, ad_player_rocket3] { if (!ad_frame_pause()) self.weaponframe=2;};
	QCPP_STATE(108.0f, G->ad_player_rocket3);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 2.0f);
	}
}

// ad/ad_player.qc:370
void ad_player_rocket3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_rocket3, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_rocket3 =[$rockatt3, ad_player_rocket4] { if (!ad_frame_pause()) self.weaponframe=3;};
	QCPP_STATE(109.0f, G->ad_player_rocket4);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 3.0f);
	}
}

// ad/ad_player.qc:371
void ad_player_rocket4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_rocket4, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_rocket4 =[$rockatt4, ad_player_rocket5] { if (!ad_frame_pause()) self.weaponframe=4;};
	QCPP_STATE(110.0f, G->ad_player_rocket5);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 4.0f);
	}
}

// ad/ad_player.qc:372
void ad_player_rocket5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_rocket5, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_rocket5 =[$rockatt5, ad_player_rocket6] { if (!ad_frame_pause()) self.weaponframe=5;};
	QCPP_STATE(111.0f, G->ad_player_rocket6);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 5.0f);
	}
}

// ad/ad_player.qc:373
void ad_player_rocket6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_rocket6, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_rocket6 =[$rockatt6, ad_player_rocket1] { if (!ad_frame_pause()) self.weaponframe=6;};
	QCPP_STATE(112.0f, G->ad_player_rocket1);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 6.0f);
	}
}

// ad/ad_player.qc:376
void ad_player_grenreset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_grenreset, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_grenreset =[$rockatt1, ad_player_grenade2] {
	QCPP_STATE(107.0f, G->ad_player_grenade2);
	// if (!ad_frame_pause()) self.weaponframe=ad_FIRE_WEAPON_FRAME;
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, G->TRUE_);
	}
	// };
}

// ad/ad_player.qc:380
void ad_player_grenade1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_grenade1, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_grenade1 =[$rockatt1, ad_player_grenade1] {
	QCPP_STATE(107.0f, G->ad_player_grenade1);
	// if (ad_frame_pause()) return;
	t0 = qc::ad_frame_pause() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.weaponframe=ad_IDLE_WEAPON_FRAME;
	self.set (&qfields::weaponframe, 0.0f);
	// if (!self.button0) { ad_player_run(); return; }
	if (!QI(self->button0))
	{
		qc::ad_player_run();
		return;
	}
	// ad_W_FireGrenade();
	qc::ad_W_FireGrenade();
	// };
}

// ad/ad_player.qc:386
void ad_player_grenade2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_grenade2, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_grenade2 =[$rockatt2, ad_player_grenade3] { if (!ad_frame_pause()) self.weaponframe=2;};
	QCPP_STATE(108.0f, G->ad_player_grenade3);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 2.0f);
	}
}

// ad/ad_player.qc:387
void ad_player_grenade3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_grenade3, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_grenade3 =[$rockatt3, ad_player_grenade4] { if (!ad_frame_pause()) self.weaponframe=3;};
	QCPP_STATE(109.0f, G->ad_player_grenade4);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 3.0f);
	}
}

// ad/ad_player.qc:388
void ad_player_grenade4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_grenade4, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_grenade4 =[$rockatt4, ad_player_grenade5] { if (!ad_frame_pause()) self.weaponframe=4;};
	QCPP_STATE(110.0f, G->ad_player_grenade5);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 4.0f);
	}
}

// ad/ad_player.qc:389
void ad_player_grenade5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_grenade5, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_grenade5 =[$rockatt5, ad_player_grenade6] { if (!ad_frame_pause()) self.weaponframe=5;};
	QCPP_STATE(111.0f, G->ad_player_grenade6);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 5.0f);
	}
}

// ad/ad_player.qc:390
void ad_player_grenade6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_grenade6, 2);
	const Ent self = game::self ();
	float t0;
	// void() ad_player_grenade6 =[$rockatt6, ad_player_grenade1] { if (!ad_frame_pause()) self.weaponframe=6;};
	QCPP_STATE(112.0f, G->ad_player_grenade1);
	t0 = qc::ad_frame_pause();
	if (!QI(t0))
	{
		self.set (&qfields::weaponframe, 6.0f);
	}
}

// ad/ad_player.qc:397
void ad_death_bubble_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_death_bubble_spawn, 4);
	const Ent self = game::self ();
	int ad_bubble;
	// if (self.owner.waterlevel != 3) return;
	if (E(self->owner)->waterlevel != 3.0f)
	{
		return;
	}
	// ad_bubble = spawn();
	ad_bubble = QBUILTINI(qb::spawn);
	// ad_bubble.classname = "bubble";
	Ent (ad_bubble).set (&qfields::classname, game::Str (QSTR(56743, "bubble")));
	// ad_bubble.solid = ad_SOLID_NOT;
	Ent (ad_bubble).set (&qfields::solid, 0.0f);
	// ad_bubble.movetype = ad_MOVETYPE_NOCLIP;
	Ent (ad_bubble).set (&qfields::movetype, G->FL_CLIENT_);
	// setmodel (ad_bubble, ad_SBUBBLE_DROWN);
	QBUILTIN(qb::setmodel, ad_bubble, G->ad_SBUBBLE_DROWN);
	// ad_bubble.frame = ad_bubble.cnt = 0;
	Ent (ad_bubble).set (&qfields::cnt, 0.0f);
	Ent (ad_bubble).set (&qfields::frame, 0.0f);
	// setorigin (ad_bubble, self.owner.origin + '0 0 24');
	QBUILTIN(qb::setorigin, ad_bubble, E(self->owner)->origin + glm::vec3(0.0f, 0.0f, 24.0f));
	// setsize (ad_bubble, '-8 -8 -8', '8 8 8');
	QBUILTIN(qb::setsize, ad_bubble, glm::vec3(-8.0f, -8.0f, -8.0f), glm::vec3(8.0f, 8.0f, 8.0f));
	// ad_bubble.velocity = '0 0 15';
	Ent (ad_bubble).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 15.0f));
	// ad_bubble.nextthink = time + 0.5;
	Ent (ad_bubble).set (&qfields::nextthink, G->time + 0.5f);
	// ad_bubble.think = ad_misc_bubble_bob;
	Ent (ad_bubble).set (&qfields::think, G->ad_misc_bubble_bob);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_death_bubble_spawn;
	self.set (&qfields::think, G->ad_death_bubble_spawn);
	// self.ad_air_finished = self.ad_air_finished + 1;
	self.set (&qfields::ad_air_finished, self->ad_air_finished + 1.0f);
	// if (self.ad_air_finished >= self.ad_bubble_count) remove(self);
	if (self->ad_air_finished >= self->ad_bubble_count)
	{
		QBUILTIN(qb::remove, G->self);
	}
	// };
}

// ad/ad_player.qc:422
void ad_death_bubbles (float ad_num_bubbles)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_death_bubbles, 1);
	const Ent self = game::self ();
	int ad_bubble_spawner;
	// ad_bubble_spawner = spawn();
	ad_bubble_spawner = QBUILTINI(qb::spawn);
	// ad_bubble_spawner.owner = self;
	Ent (ad_bubble_spawner).set (&qfields::owner, G->self);
	// ad_bubble_spawner.ad_air_finished = 0;
	Ent (ad_bubble_spawner).set (&qfields::ad_air_finished, 0.0f);
	// ad_bubble_spawner.ad_bubble_count = ad_num_bubbles;
	Ent (ad_bubble_spawner).set (&qfields::ad_bubble_count, ad_num_bubbles);
	// setorigin (ad_bubble_spawner, self.origin);
	QBUILTIN(qb::setorigin, ad_bubble_spawner, self->origin);
	// ad_bubble_spawner.nextthink = time + 0.1;
	Ent (ad_bubble_spawner).set (&qfields::nextthink, G->time + 0.100000001f);
	// ad_bubble_spawner.think = ad_death_bubble_spawn;
	Ent (ad_bubble_spawner).set (&qfields::think, G->ad_death_bubble_spawn);
	// };
}

// ad/ad_player.qc:436
void ad_PainSound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PainSound, 3);
	const Ent self = game::self ();
	float t0;
	int t1;
	// if (self.health < 0) return;
	if (self->health < 0.0f)
	{
		return;
	}
	// if (self.ad_pain_finished > time) { self.ad_axhitme = 0; return; }
	if (self->ad_pain_finished > G->time)
	{
		self.set (&qfields::ad_axhitme, 0.0f);
		return;
	}
	// self.ad_pain_finished = time + 0.5;
	t1 = QCPP_ADDRESS(G->self, fld::ad_pain_finished, 508156);
	QCPP_STOREP(t1, QI(G->time + 0.5f));
	// if (ad_damage_attacker.classname == "teledeath") {
	if (QCPP_SEQ(E(G->ad_damage_attacker)->classname, QSTR(56628, "teledeath")))
	{
		// sound (self, ad_CHAN_VOICE, "player/teledth1.wav", 1, ad_ATTN_NONE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56800, "player/teledth1.wav"), 1.0f, G->cVR_OffHand);
		// };
		return;
	}
	// else if (self.watertype == ad_CONTENT_WATER && self.waterlevel == 3) {
	t0 = self->watertype == G->CONTENT_WATER_;
	if (QI(t0))
	{
		t1 = QI(self->waterlevel == 3.0f);
	}
	if (t0 && QF(t1))
	{
		// ad_death_bubbles(1);
		qc::ad_death_bubbles(1.0f);
		// if (random() > 0.5) sound (self, ad_CHAN_VOICE, "player/drown1.wav", 1, ad_ATTN_NORM);
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56801, "player/drown1.wav"), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, "player/drown2.wav", 1, ad_ATTN_NORM);
			goto s508290;
		}
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56802, "player/drown2.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.watertype == ad_CONTENT_SLIME) {
	if (self->watertype == G->CONTENT_SLIME_)
	{
		// if (random() > 0.5) sound (self, ad_CHAN_VOICE, "player/lburn1.wav", 1, ad_ATTN_NORM);
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56803, "player/lburn1.wav"), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, "player/lburn2.wav", 1, ad_ATTN_NORM);
			goto s508290;
		}
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56804, "player/lburn2.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.watertype == ad_CONTENT_LAVA) {
	if (self->watertype == G->CONTENT_LAVA_)
	{
		// if (random() > 0.5) sound (self, ad_CHAN_VOICE, "player/lburn1.wav", 1, ad_ATTN_NORM);
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56803, "player/lburn1.wav"), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, "player/lburn2.wav", 1, ad_ATTN_NORM);
			goto s508290;
		}
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56804, "player/lburn2.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// if (self.ad_axhitme > 0) {
	if (self->ad_axhitme > 0.0f)
	{
		// self.ad_axhitme = 0;
		self.set (&qfields::ad_axhitme, 0.0f);
		// sound (self, ad_CHAN_VOICE, ad_SOUND_AXE_PLAYER, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, G->ad_SOUND_AXE_PLAYER, 1.0f, G->TRUE_);
		// };
		return;
	}
	// self.lip = rint((random() * 5) + 1);
	t0 = qbi::random() * 5.0f;
	F(OFS_RETURN) = qbi::rint(t0 + 1.0f);
	self.set (&qfields::lip, F(OFS_RETURN));
	// if (self.lip == 1) self.noise = "player/pain1.wav";
	switch (qcpp_case(self->lip))
	{
	case 1:
		self.set (&qfields::noise, game::Str (QSTR(56805, "player/pain1.wav")));
		// else if (self.lip == 2) self.noise = "player/pain2.wav";
		break;
	case 2:
		self.set (&qfields::noise, game::Str (QSTR(56806, "player/pain2.wav")));
		// else if (self.lip == 3) self.noise = "player/pain3.wav";
		break;
	case 3:
		self.set (&qfields::noise, game::Str (QSTR(56807, "player/pain3.wav")));
		// else if (self.lip == 4) self.noise = "player/pain4.wav";
		break;
	case 4:
		self.set (&qfields::noise, game::Str (QSTR(56808, "player/pain4.wav")));
		// else if (self.lip == 5) self.noise = "player/pain5.wav";
		break;
	case 5:
		self.set (&qfields::noise, game::Str (QSTR(56809, "player/pain5.wav")));
		// else self.noise = "player/pain6.wav";
		break;
	default:
		self.set (&qfields::noise, game::Str (QSTR(56810, "player/pain6.wav")));
		// sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
		break;
	}
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->TRUE_);
	// };
s508290:
}

// ad/ad_player.qc:484
void ad_player_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_pain1, 2);
	const Ent self = game::self ();
	// void() ad_player_pain1 = [ $pain1, ad_player_pain2 ] {
	QCPP_STATE(35.0f, G->ad_player_pain2);
	// ad_PainSound();
	qc::ad_PainSound();
	// self.weaponframe=ad_IDLE_WEAPON_FRAME;
	self.set (&qfields::weaponframe, 0.0f);
	// };
}

// ad/ad_player.qc:488
void ad_player_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_pain2, 2);
	// void() ad_player_pain2 = [ $pain2, ad_player_pain3 ] {};
	QCPP_STATE(36.0f, G->ad_player_pain3);
}

// ad/ad_player.qc:489
void ad_player_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_pain3, 2);
	// void() ad_player_pain3 = [ $pain3, ad_player_pain4 ] {};
	QCPP_STATE(37.0f, G->ad_player_pain4);
}

// ad/ad_player.qc:490
void ad_player_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_pain4, 2);
	// void() ad_player_pain4 = [ $pain4, ad_player_pain5 ] {};
	QCPP_STATE(38.0f, G->ad_player_pain5);
}

// ad/ad_player.qc:491
void ad_player_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_pain5, 2);
	// void() ad_player_pain5 = [ $pain5, ad_player_pain6 ] {};
	QCPP_STATE(39.0f, G->ad_player_pain6);
}

// ad/ad_player.qc:492
void ad_player_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_pain6, 2);
	// void() ad_player_pain6 = [ $pain6, ad_player_run ] {};
	QCPP_STATE(40.0f, G->ad_player_run);
}

// ad/ad_player.qc:494
void ad_player_axpain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axpain1, 2);
	const Ent self = game::self ();
	// void() ad_player_axpain1 = [ $axpain1, ad_player_axpain2 ] {
	QCPP_STATE(29.0f, G->ad_player_axpain2);
	// ad_PainSound();
	qc::ad_PainSound();
	// self.weaponframe=ad_IDLE_WEAPON_FRAME;
	self.set (&qfields::weaponframe, 0.0f);
	// };
}

// ad/ad_player.qc:498
void ad_player_axpain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axpain2, 2);
	// void() ad_player_axpain2 = [ $axpain2, ad_player_axpain3 ] {};
	QCPP_STATE(30.0f, G->ad_player_axpain3);
}

// ad/ad_player.qc:499
void ad_player_axpain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axpain3, 2);
	// void() ad_player_axpain3 = [ $axpain3, ad_player_axpain4 ] {};
	QCPP_STATE(31.0f, G->ad_player_axpain4);
}

// ad/ad_player.qc:500
void ad_player_axpain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axpain4, 2);
	// void() ad_player_axpain4 = [ $axpain4, ad_player_axpain5 ] {};
	QCPP_STATE(32.0f, G->ad_player_axpain5);
}

// ad/ad_player.qc:501
void ad_player_axpain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axpain5, 2);
	// void() ad_player_axpain5 = [ $axpain5, ad_player_axpain6 ] {};
	QCPP_STATE(33.0f, G->ad_player_axpain6);
}

// ad/ad_player.qc:502
void ad_player_axpain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_axpain6, 2);
	// void() ad_player_axpain6 = [ $axpain6, ad_player_run ] {};
	QCPP_STATE(34.0f, G->ad_player_run);
}

// ad/ad_player.qc:506
void ad_player_pain (int, int, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_pain, 3);
	const Ent self = game::self ();
	// if (self.weaponframe) return;
	if (self->weaponframe != 0.0f)
	{
		return;
	}
	// if (self.ad_invisible_finished > time) return;  // eyes don't have pain frames
	if (self->ad_invisible_finished > G->time)
	{
		return;
	}
	// if (self.weapon == ad_IT_AXE) ad_player_axpain1 ();
	if (self->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		qc::ad_player_axpain1();
		// };
		return;
	}
	// else ad_player_pain1 ();
	qc::ad_player_pain1();
	// };
}

// ad/ad_player.qc:515
void ad_player_dead ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_dead, 5);
	const Ent self = game::self ();
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// self.deadflag = ad_DEAD_DEAD;
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_player.qc:522
void ad_player_diea1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diea1, 2);
	// void() ad_player_diea1 = [ $deatha1, ad_player_diea2 ] {};
	QCPP_STATE(50.0f, G->ad_player_diea2);
}

// ad/ad_player.qc:523
void ad_player_diea2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diea2, 2);
	// void() ad_player_diea2 = [ $deatha2, ad_player_diea3 ] {};
	QCPP_STATE(51.0f, G->ad_player_diea3);
}

// ad/ad_player.qc:524
void ad_player_diea3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diea3, 2);
	// void() ad_player_diea3 = [ $deatha3, ad_player_diea4 ] {};
	QCPP_STATE(52.0f, G->ad_player_diea4);
}

// ad/ad_player.qc:525
void ad_player_diea4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diea4, 2);
	// void() ad_player_diea4 = [ $deatha4, ad_player_diea5 ] {};
	QCPP_STATE(53.0f, G->ad_player_diea5);
}

// ad/ad_player.qc:526
void ad_player_diea5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diea5, 2);
	// void() ad_player_diea5 = [ $deatha5, ad_player_diea6 ] {};
	QCPP_STATE(54.0f, G->ad_player_diea6);
}

// ad/ad_player.qc:527
void ad_player_diea6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diea6, 2);
	// void() ad_player_diea6 = [ $deatha6, ad_player_diea7 ] {};
	QCPP_STATE(55.0f, G->ad_player_diea7);
}

// ad/ad_player.qc:528
void ad_player_diea7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diea7, 2);
	// void() ad_player_diea7 = [ $deatha7, ad_player_diea8 ] {};
	QCPP_STATE(56.0f, G->ad_player_diea8);
}

// ad/ad_player.qc:529
void ad_player_diea8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diea8, 2);
	// void() ad_player_diea8 = [ $deatha8, ad_player_diea9 ] {};
	QCPP_STATE(57.0f, G->ad_player_diea9);
}

// ad/ad_player.qc:530
void ad_player_diea9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diea9, 2);
	// void() ad_player_diea9 = [ $deatha9, ad_player_diea10 ] {};
	QCPP_STATE(58.0f, G->ad_player_diea10);
}

// ad/ad_player.qc:531
void ad_player_diea10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diea10, 2);
	// void() ad_player_diea10 = [ $deatha10, ad_player_diea11 ] {};
	QCPP_STATE(59.0f, G->ad_player_diea11);
}

// ad/ad_player.qc:532
void ad_player_diea11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diea11, 2);
	// void() ad_player_diea11 = [ $deatha11, ad_player_diea11 ] {ad_player_dead();};
	QCPP_STATE(60.0f, G->ad_player_diea11);
	QCPP_CALL(508362, 0, qct::ad_player_dead);
}

// ad/ad_player.qc:534
void ad_player_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_dieb1, 2);
	// void() ad_player_dieb1 = [ $deathb1, ad_player_dieb2 ] {};
	QCPP_STATE(61.0f, G->ad_player_dieb2);
}

// ad/ad_player.qc:535
void ad_player_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_dieb2, 2);
	// void() ad_player_dieb2 = [ $deathb2, ad_player_dieb3 ] {};
	QCPP_STATE(62.0f, G->ad_player_dieb3);
}

// ad/ad_player.qc:536
void ad_player_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_dieb3, 2);
	// void() ad_player_dieb3 = [ $deathb3, ad_player_dieb4 ] {};
	QCPP_STATE(63.0f, G->ad_player_dieb4);
}

// ad/ad_player.qc:537
void ad_player_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_dieb4, 2);
	// void() ad_player_dieb4 = [ $deathb4, ad_player_dieb5 ] {};
	QCPP_STATE(64.0f, G->ad_player_dieb5);
}

// ad/ad_player.qc:538
void ad_player_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_dieb5, 2);
	// void() ad_player_dieb5 = [ $deathb5, ad_player_dieb6 ] {};
	QCPP_STATE(65.0f, G->ad_player_dieb6);
}

// ad/ad_player.qc:539
void ad_player_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_dieb6, 2);
	// void() ad_player_dieb6 = [ $deathb6, ad_player_dieb7 ] {};
	QCPP_STATE(66.0f, G->ad_player_dieb7);
}

// ad/ad_player.qc:540
void ad_player_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_dieb7, 2);
	// void() ad_player_dieb7 = [ $deathb7, ad_player_dieb8 ] {};
	QCPP_STATE(67.0f, G->ad_player_dieb8);
}

// ad/ad_player.qc:541
void ad_player_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_dieb8, 2);
	// void() ad_player_dieb8 = [ $deathb8, ad_player_dieb9 ] {};
	QCPP_STATE(68.0f, G->ad_player_dieb9);
}

// ad/ad_player.qc:542
void ad_player_dieb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_dieb9, 2);
	// void() ad_player_dieb9 = [ $deathb9, ad_player_dieb9 ] {ad_player_dead();};
	QCPP_STATE(69.0f, G->ad_player_dieb9);
	QCPP_CALL(508381, 0, qct::ad_player_dead);
}

// ad/ad_player.qc:544
void ad_player_diec1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diec1, 2);
	// void() ad_player_diec1 = [ $deathc1, ad_player_diec2 ] {};
	QCPP_STATE(70.0f, G->ad_player_diec2);
}

// ad/ad_player.qc:545
void ad_player_diec2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diec2, 2);
	// void() ad_player_diec2 = [ $deathc2, ad_player_diec3 ] {};
	QCPP_STATE(71.0f, G->ad_player_diec3);
}

// ad/ad_player.qc:546
void ad_player_diec3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diec3, 2);
	// void() ad_player_diec3 = [ $deathc3, ad_player_diec4 ] {};
	QCPP_STATE(72.0f, G->ad_player_diec4);
}

// ad/ad_player.qc:547
void ad_player_diec4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diec4, 2);
	// void() ad_player_diec4 = [ $deathc4, ad_player_diec5 ] {};
	QCPP_STATE(73.0f, G->ad_player_diec5);
}

// ad/ad_player.qc:548
void ad_player_diec5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diec5, 2);
	// void() ad_player_diec5 = [ $deathc5, ad_player_diec6 ] {};
	QCPP_STATE(74.0f, G->ad_player_diec6);
}

// ad/ad_player.qc:549
void ad_player_diec6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diec6, 2);
	// void() ad_player_diec6 = [ $deathc6, ad_player_diec7 ] {};
	QCPP_STATE(75.0f, G->ad_player_diec7);
}

// ad/ad_player.qc:550
void ad_player_diec7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diec7, 2);
	// void() ad_player_diec7 = [ $deathc7, ad_player_diec8 ] {};
	QCPP_STATE(76.0f, G->ad_player_diec8);
}

// ad/ad_player.qc:551
void ad_player_diec8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diec8, 2);
	// void() ad_player_diec8 = [ $deathc8, ad_player_diec9 ] {};
	QCPP_STATE(77.0f, G->ad_player_diec9);
}

// ad/ad_player.qc:552
void ad_player_diec9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diec9, 2);
	// void() ad_player_diec9 = [ $deathc9, ad_player_diec10 ] {};
	QCPP_STATE(78.0f, G->ad_player_diec10);
}

// ad/ad_player.qc:553
void ad_player_diec10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diec10, 2);
	// void() ad_player_diec10 = [ $deathc10, ad_player_diec11 ] {};
	QCPP_STATE(79.0f, G->ad_player_diec11);
}

// ad/ad_player.qc:554
void ad_player_diec11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diec11, 2);
	// void() ad_player_diec11 = [ $deathc11, ad_player_diec12 ] {};
	QCPP_STATE(80.0f, G->ad_player_diec12);
}

// ad/ad_player.qc:555
void ad_player_diec12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diec12, 2);
	// void() ad_player_diec12 = [ $deathc12, ad_player_diec13 ] {};
	QCPP_STATE(81.0f, G->ad_player_diec13);
}

// ad/ad_player.qc:556
void ad_player_diec13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diec13, 2);
	// void() ad_player_diec13 = [ $deathc13, ad_player_diec14 ] {};
	QCPP_STATE(82.0f, G->ad_player_diec14);
}

// ad/ad_player.qc:557
void ad_player_diec14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diec14, 2);
	// void() ad_player_diec14 = [ $deathc14, ad_player_diec15 ] {};
	QCPP_STATE(83.0f, G->ad_player_diec15);
}

// ad/ad_player.qc:558
void ad_player_diec15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diec15, 2);
	// void() ad_player_diec15 = [ $deathc15, ad_player_diec15 ] {ad_player_dead();};
	QCPP_STATE(84.0f, G->ad_player_diec15);
	QCPP_CALL(508412, 0, qct::ad_player_dead);
}

// ad/ad_player.qc:560
void ad_player_died1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_died1, 2);
	// void() ad_player_died1 = [ $deathd1, ad_player_died2 ] {};
	QCPP_STATE(85.0f, G->ad_player_died2);
}

// ad/ad_player.qc:561
void ad_player_died2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_died2, 2);
	// void() ad_player_died2 = [ $deathd2, ad_player_died3 ] {};
	QCPP_STATE(86.0f, G->ad_player_died3);
}

// ad/ad_player.qc:562
void ad_player_died3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_died3, 2);
	// void() ad_player_died3 = [ $deathd3, ad_player_died4 ] {};
	QCPP_STATE(87.0f, G->ad_player_died4);
}

// ad/ad_player.qc:563
void ad_player_died4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_died4, 2);
	// void() ad_player_died4 = [ $deathd4, ad_player_died5 ] {};
	QCPP_STATE(88.0f, G->ad_player_died5);
}

// ad/ad_player.qc:564
void ad_player_died5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_died5, 2);
	// void() ad_player_died5 = [ $deathd5, ad_player_died6 ] {};
	QCPP_STATE(89.0f, G->ad_player_died6);
}

// ad/ad_player.qc:565
void ad_player_died6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_died6, 2);
	// void() ad_player_died6 = [ $deathd6, ad_player_died7 ] {};
	QCPP_STATE(90.0f, G->ad_player_died7);
}

// ad/ad_player.qc:566
void ad_player_died7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_died7, 2);
	// void() ad_player_died7 = [ $deathd7, ad_player_died8 ] {};
	QCPP_STATE(91.0f, G->ad_player_died8);
}

// ad/ad_player.qc:567
void ad_player_died8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_died8, 2);
	// void() ad_player_died8 = [ $deathd8, ad_player_died9 ] {};
	QCPP_STATE(92.0f, G->ad_player_died9);
}

// ad/ad_player.qc:568
void ad_player_died9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_died9, 2);
	// void() ad_player_died9 = [ $deathd9, ad_player_died9 ] {ad_player_dead();};
	QCPP_STATE(93.0f, G->ad_player_died9);
	QCPP_CALL(508431, 0, qct::ad_player_dead);
}

// ad/ad_player.qc:570
void ad_player_diee1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diee1, 2);
	// void() ad_player_diee1 = [ $deathe1, ad_player_diee2 ] {};
	QCPP_STATE(94.0f, G->ad_player_diee2);
}

// ad/ad_player.qc:571
void ad_player_diee2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diee2, 2);
	// void() ad_player_diee2 = [ $deathe2, ad_player_diee3 ] {};
	QCPP_STATE(95.0f, G->ad_player_diee3);
}

// ad/ad_player.qc:572
void ad_player_diee3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diee3, 2);
	// void() ad_player_diee3 = [ $deathe3, ad_player_diee4 ] {};
	QCPP_STATE(96.0f, G->ad_player_diee4);
}

// ad/ad_player.qc:573
void ad_player_diee4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diee4, 2);
	// void() ad_player_diee4 = [ $deathe4, ad_player_diee5 ] {};
	QCPP_STATE(97.0f, G->ad_player_diee5);
}

// ad/ad_player.qc:574
void ad_player_diee5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diee5, 2);
	// void() ad_player_diee5 = [ $deathe5, ad_player_diee6 ] {};
	QCPP_STATE(98.0f, G->ad_player_diee6);
}

// ad/ad_player.qc:575
void ad_player_diee6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diee6, 2);
	// void() ad_player_diee6 = [ $deathe6, ad_player_diee7 ] {};
	QCPP_STATE(99.0f, G->ad_player_diee7);
}

// ad/ad_player.qc:576
void ad_player_diee7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diee7, 2);
	// void() ad_player_diee7 = [ $deathe7, ad_player_diee8 ] {};
	QCPP_STATE(100.0f, G->ad_player_diee8);
}

// ad/ad_player.qc:577
void ad_player_diee8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diee8, 2);
	// void() ad_player_diee8 = [ $deathe8, ad_player_diee9 ] {};
	QCPP_STATE(101.0f, G->ad_player_diee9);
}

// ad/ad_player.qc:578
void ad_player_diee9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_diee9, 2);
	// void() ad_player_diee9 = [ $deathe9, ad_player_diee9 ] {ad_player_dead();};
	QCPP_STATE(102.0f, G->ad_player_diee9);
	QCPP_CALL(508450, 0, qct::ad_player_dead);
}

// ad/ad_player.qc:580
void ad_player_die_ax1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_die_ax1, 2);
	// void() ad_player_die_ax1 = [ $axdeth1, ad_player_die_ax2 ] {};
	QCPP_STATE(41.0f, G->ad_player_die_ax2);
}

// ad/ad_player.qc:581
void ad_player_die_ax2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_die_ax2, 2);
	// void() ad_player_die_ax2 = [ $axdeth2, ad_player_die_ax3 ] {};
	QCPP_STATE(42.0f, G->ad_player_die_ax3);
}

// ad/ad_player.qc:582
void ad_player_die_ax3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_die_ax3, 2);
	// void() ad_player_die_ax3 = [ $axdeth3, ad_player_die_ax4 ] {};
	QCPP_STATE(43.0f, G->ad_player_die_ax4);
}

// ad/ad_player.qc:583
void ad_player_die_ax4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_die_ax4, 2);
	// void() ad_player_die_ax4 = [ $axdeth4, ad_player_die_ax5 ] {};
	QCPP_STATE(44.0f, G->ad_player_die_ax5);
}

// ad/ad_player.qc:584
void ad_player_die_ax5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_die_ax5, 2);
	// void() ad_player_die_ax5 = [ $axdeth5, ad_player_die_ax6 ] {};
	QCPP_STATE(45.0f, G->ad_player_die_ax6);
}

// ad/ad_player.qc:585
void ad_player_die_ax6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_die_ax6, 2);
	// void() ad_player_die_ax6 = [ $axdeth6, ad_player_die_ax7 ] {};
	QCPP_STATE(46.0f, G->ad_player_die_ax7);
}

// ad/ad_player.qc:586
void ad_player_die_ax7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_die_ax7, 2);
	// void() ad_player_die_ax7 = [ $axdeth7, ad_player_die_ax8 ] {};
	QCPP_STATE(47.0f, G->ad_player_die_ax8);
}

// ad/ad_player.qc:587
void ad_player_die_ax8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_die_ax8, 2);
	// void() ad_player_die_ax8 = [ $axdeth8, ad_player_die_ax9 ] {};
	QCPP_STATE(48.0f, G->ad_player_die_ax9);
}

// ad/ad_player.qc:588
void ad_player_die_ax9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_die_ax9, 2);
	// void() ad_player_die_ax9 = [ $axdeth9, ad_player_die_ax9 ] {ad_player_dead();};
	QCPP_STATE(49.0f, G->ad_player_die_ax9);
	QCPP_CALL(508469, 0, qct::ad_player_dead);
}

// ad/ad_player.qc:592
void ad_player_death_sound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_death_sound, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.waterlevel == 3) {
	if (self->waterlevel == 3.0f)
	{
		// ad_death_bubbles(20);
		qc::ad_death_bubbles(20.0f);
		// sound (self, ad_CHAN_VOICE, "player/h2odeath.wav", 1, ad_ATTN_NONE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56814, "player/h2odeath.wav"), 1.0f, G->cVR_OffHand);
		// };
		return;
	}
	// self.lip = rint ((random() * 4) + 1);
	t0 = qbi::random() * 4.0f;
	F(OFS_RETURN) = qbi::rint(t0 + 1.0f);
	self.set (&qfields::lip, F(OFS_RETURN));
	// if (self.lip == 2) self.noise = "player/death2.wav";
	switch (qcpp_case(self->lip))
	{
	case 2:
		self.set (&qfields::noise, game::Str (QSTR(56816, "player/death2.wav")));
		// else if (self.lip == 3) self.noise = "player/death3.wav";
		break;
	case 3:
		self.set (&qfields::noise, game::Str (QSTR(56817, "player/death3.wav")));
		// else if (self.lip == 4) self.noise = "player/death4.wav";
		break;
	case 4:
		self.set (&qfields::noise, game::Str (QSTR(56818, "player/death4.wav")));
		// else if (self.lip == 5) self.noise = "player/death5.wav";
		break;
	case 5:
		self.set (&qfields::noise, game::Str (QSTR(56819, "player/death5.wav")));
		// else self.noise = "player/death1.wav";
		break;
	default:
		self.set (&qfields::noise, game::Str (QSTR(56815, "player/death1.wav")));
		// sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NONE);
		break;
	}
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->noise.bits ()), 1.0f, G->cVR_OffHand);
	// };
}

// ad/ad_player.qc:612
void ad_player_gib ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_gib, 13);
	const Ent self = game::self ();
	int t0;
	// self.ad_gibbed = ad_TRUE;
	self.set (&qfields::ad_gibbed, G->TRUE_);
	// self.deadflag = ad_DEAD_DEAD;
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// self.takedamage = ad_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// self.movetype = ad_MOVETYPE_BOUNCE;
	self.set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// setmodel (self, self.ad_headmdl);
	QBUILTIN(qb::setmodel, G->self, self->ad_headmdl.bits ());
	// setsize (self, '-16 -16 0', '16 16 32');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 32.0f));
	// self.frame = 0;  // Reset frame, head model only has 1 frame
	self.set (&qfields::frame, 0.0f);
	// self.height = 1; // Do not remove after model fadeout
	self.set (&qfields::height, 1.0f);
	// ad_ThrowGib(1, 1);
	qc::ad_ThrowGib(1.0f, 1.0f);
	// ad_ThrowGib(2, 1);
	qc::ad_ThrowGib(2.0f, 1.0f);
	// ad_ThrowGib(3, 1);
	qc::ad_ThrowGib(3.0f, 1.0f);
	// ad_ThrowGib(4, rint(random()*2));
	F(OFS_RETURN) = qbi::rint(qbi::random() * 2.0f);
	qc::ad_ThrowGib(4.0f, F(OFS_RETURN));
	// ad_ThrowGib(5, 1);
	qc::ad_ThrowGib(5.0f, 1.0f);
	// self.velocity_x = 50 * ad_crandom();
	t0 = QI(50.0f * qc::ad_crandom());
	QSETF(G->self, fld::velocity, 508563, QF(t0));
	// self.velocity_y = 50 * ad_crandom();
	t0 = QI(50.0f * qc::ad_crandom());
	QSETF(G->self, fld::velocity_y, 508567, QF(t0));
	// self.velocity_z = 200 + 100 * random();
	t0 = QI(100.0f * qbi::random());
	QSETF(G->self, fld::velocity_z, 508572, 200.0f + QF(t0));
	// self.avelocity = '0 0 0';
	self.set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.avelocity_y = 200 + random() * 200;
	t0 = QI(qbi::random() * 200.0f);
	QSETF(G->self, fld::avelocity_y, 508579, 200.0f + QF(t0));
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.angles_y = self.ideal_yaw = random() * 360;
	t0 = QI(qbi::random() * 360.0f);
	self.set (&qfields::ideal_yaw, QF(t0));
	QSETF(G->self, fld::angles_y, 508587, QF(t0));
	// if (ad_damage_attacker.classname == "teledeath")
	if (QCPP_SEQ(E(G->ad_damage_attacker)->classname, QSTR(56628, "teledeath")))
	{
		// sound (self, ad_CHAN_VOICE, "player/teledth1.wav", 1, ad_ATTN_NONE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56800, "player/teledth1.wav"), 1.0f, G->cVR_OffHand);
		// };
		return;
	}
	// else if (ad_damage_attacker.classname == "teledeath2")
	if (QCPP_SEQ(E(G->ad_damage_attacker)->classname, QSTR(56630, "teledeath2")))
	{
		// sound (self, ad_CHAN_VOICE, "player/teledth1.wav", 1, ad_ATTN_NONE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56800, "player/teledth1.wav"), 1.0f, G->cVR_OffHand);
		// };
		return;
	}
	// if (random() < 0.5) sound (self, ad_CHAN_VOICE, "player/gib.wav", 1, ad_ATTN_NONE);
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56829, "player/gib.wav"), 1.0f, G->cVR_OffHand);
		// };
		return;
	}
	// else sound (self, ad_CHAN_VOICE, "player/udeath.wav", 1, ad_ATTN_NONE);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->cVR_OffHand);
	// };
}

// ad/ad_player.qc:657
void ad_player_death ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_player_death, 3);
	const Ent self = game::self ();
	float t0, t1;
	// if (self.health < -99) self.health = -99;
	if (self->health < -99.0f)
	{
		self.set (&qfields::health, -99.0f);
	}
	// if (deathmatch || coop) ad_DropBackpack();
	if (G->deathmatch || G->coop)
	{
		qc::ad_DropBackpack();
	}
	// ad_ResetPowerSystem(self,0,ad_TRUE);
	qc::ad_ResetPowerSystem(G->self.ofs (), 0.0f, G->TRUE_);
	// ad_ResetDebuffSystem(self);
	qc::ad_ResetDebuffSystem(G->self.ofs ());
	// self.weaponmodel="";
	self.set (&qfields::weaponmodel, game::Str (QSTR(53425, "")));
	// self.view_ofs = '0 0 8';
	self.set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, 8.0f));
	// self.deadflag = ad_DEAD_DYING;
	self.set (&qfields::deadflag, G->TRUE_);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_TOSS;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// setorigin(self, self.origin + '0 0 1');
	QBUILTIN(qb::setorigin, G->self, self->origin + glm::vec3(0.0f, 0.0f, 1.0f));
	// if (self.health < self.ad_gibhealth) ad_player_gib();
	if (self->health < self->ad_gibhealth)
	{
		qc::ad_player_gib();
		// };
		return;
	}
	// ad_player_death_sound();
	qc::ad_player_death_sound();
	// self.angles_x = self.angles_z = 0;
	QSETF(G->self, fld::angles_z, 508669, 0.0f);
	QSETF(G->self, fld::angles, 508671, 0.0f);
	// if (self.velocity_z < 10)
	if (self->velocity.z < 10.0f)
	{
		// self.velocity_z = self.velocity_z + random()*300;
		t0 = self->velocity.z;
		t1 = qbi::random() * 300.0f;
		t0 = t0 + t1;
		QSETF(G->self, fld::velocity_z, 508680, t0);
	}
	// if (self.weapon == ad_IT_AXE) ad_player_die_ax1 ();
	if (self->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		qc::ad_player_die_ax1();
		// };
		return;
	}
	// self.lip = 1 + floor(random()*6);
	t0 = 1.0f + qbi::floor(qbi::random() * 6.0f);
	self.set (&qfields::lip, t0);
	// if (self.lip == 1) ad_player_diea1();
	if (self->lip == 1.0f)
	{
		qc::ad_player_diea1();
		// };
		return;
	}
	// else if (self.lip == 2) ad_player_dieb1();
	if (self->lip == 2.0f)
	{
		qc::ad_player_dieb1();
		// };
		return;
	}
	// else if (self.lip == 3) ad_player_diec1();
	if (self->lip == 3.0f)
	{
		qc::ad_player_diec1();
		// };
		return;
	}
	// else if (self.lip == 4) ad_player_died1();
	if (self->lip == 4.0f)
	{
		qc::ad_player_died1();
		// };
		return;
	}
	// else ad_player_diee1();
	qc::ad_player_diee1();
	// };
}

// ad/ad_player.qc:698
void ad_set_suicide_frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_set_suicide_frame, 3);
	const Ent self = game::self ();
	// if (self.ad_gibbed == ad_TRUE) return; // already gibbed
	if (self->ad_gibbed == G->TRUE_)
	{
		return;
	}
	// self.frame = $deatha11;
	self.set (&qfields::frame, 60.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_TOSS;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.deadflag = ad_DEAD_DEAD;
	self.set (&qfields::deadflag, G->VR_ATT_DAGGER_);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_frame_pause ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_frame_pause ();
}
void ad_player_axe1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axe1 ();
	QCPP_DONEG();
}
void ad_player_axe2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axe2 ();
	QCPP_DONEG();
}
void ad_player_axe3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axe3 ();
	QCPP_DONEG();
}
void ad_player_axe4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axe4 ();
	QCPP_DONEG();
}
void ad_player_axeb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axeb1 ();
	QCPP_DONEG();
}
void ad_player_axeb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axeb2 ();
	QCPP_DONEG();
}
void ad_player_axeb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axeb3 ();
	QCPP_DONEG();
}
void ad_player_axeb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axeb4 ();
	QCPP_DONEG();
}
void ad_player_axec1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axec1 ();
	QCPP_DONEG();
}
void ad_player_axec2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axec2 ();
	QCPP_DONEG();
}
void ad_player_axec3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axec3 ();
	QCPP_DONEG();
}
void ad_player_axec4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axec4 ();
	QCPP_DONEG();
}
void ad_player_axed1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axed1 ();
	QCPP_DONEG();
}
void ad_player_axed2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axed2 ();
	QCPP_DONEG();
}
void ad_player_axed3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axed3 ();
	QCPP_DONEG();
}
void ad_player_axed4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axed4 ();
	QCPP_DONEG();
}
void ad_player_axee1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axee1 ();
	QCPP_DONEG();
}
void ad_player_axee2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axee2 ();
	QCPP_DONEG();
}
void ad_player_axee3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axee3 ();
	QCPP_DONEG();
}
void ad_player_axee4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axee4 ();
	QCPP_DONEG();
}
void ad_player_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_stand1 ();
	QCPP_DONEG();
}
void ad_player_run ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_run ();
	QCPP_DONEG();
}
void ad_player_run_nofeet ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_run_nofeet ();
	QCPP_DONEG();
}
void ad_remoteplayer_run ()
{
	float *const qg = qcvm->globals;
	qc::ad_remoteplayer_run (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_player_ghreset ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_ghreset ();
	QCPP_DONEG();
}
void ad_player_grapple1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_grapple1 ();
	QCPP_DONEG();
}
void ad_player_grapple2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_grapple2 ();
	QCPP_DONEG();
}
void ad_player_grapple3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_grapple3 ();
	QCPP_DONEG();
}
void ad_player_grapple4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_grapple4 ();
	QCPP_DONEG();
}
void ad_player_grapple5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_grapple5 ();
	QCPP_DONEG();
}
void ad_player_sgreset ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_sgreset ();
	QCPP_DONEG();
}
void ad_player_sg1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_sg1 ();
	QCPP_DONEG();
}
void ad_player_sg2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_sg2 ();
	QCPP_DONEG();
}
void ad_player_sg3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_sg3 ();
	QCPP_DONEG();
}
void ad_player_sg4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_sg4 ();
	QCPP_DONEG();
}
void ad_player_sg5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_sg5 ();
	QCPP_DONEG();
}
void ad_player_ssgreset ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_ssgreset ();
	QCPP_DONEG();
}
void ad_player_supersg1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_supersg1 ();
	QCPP_DONEG();
}
void ad_player_supersg2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_supersg2 ();
	QCPP_DONEG();
}
void ad_player_supersg3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_supersg3 ();
	QCPP_DONEG();
}
void ad_player_supersg4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_supersg4 ();
	QCPP_DONEG();
}
void ad_player_supersg5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_supersg5 ();
	QCPP_DONEG();
}
void ad_player_supersg6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_supersg6 ();
	QCPP_DONEG();
}
void ad_nail_upd ()
{
	float *const qg = qcvm->globals;
	qc::ad_nail_upd (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_player_nail1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_nail1 ();
	QCPP_DONEG();
}
void ad_player_nail2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_nail2 ();
	QCPP_DONEG();
}
void ad_player_nail3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_nail3 ();
	QCPP_DONEG();
}
void ad_player_nail4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_nail4 ();
	QCPP_DONEG();
}
void ad_player_nail5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_nail5 ();
	QCPP_DONEG();
}
void ad_player_nail6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_nail6 ();
	QCPP_DONEG();
}
void ad_player_nail7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_nail7 ();
	QCPP_DONEG();
}
void ad_player_nail8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_nail8 ();
	QCPP_DONEG();
}
void ad_snail_upd ()
{
	float *const qg = qcvm->globals;
	qc::ad_snail_upd (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_player_snail1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_snail1 ();
	QCPP_DONEG();
}
void ad_player_snail2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_snail2 ();
	QCPP_DONEG();
}
void ad_player_snail3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_snail3 ();
	QCPP_DONEG();
}
void ad_player_snail4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_snail4 ();
	QCPP_DONEG();
}
void ad_player_snail5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_snail5 ();
	QCPP_DONEG();
}
void ad_player_snail6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_snail6 ();
	QCPP_DONEG();
}
void ad_player_snail7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_snail7 ();
	QCPP_DONEG();
}
void ad_player_snail8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_snail8 ();
	QCPP_DONEG();
}
void ad_player_plasma1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_plasma1 ();
	QCPP_DONEG();
}
void ad_player_plasma2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_plasma2 ();
	QCPP_DONEG();
}
void ad_player_light1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_light1 ();
	QCPP_DONEG();
}
void ad_player_light2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_light2 ();
	QCPP_DONEG();
}
void ad_player_rockreset ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_rockreset ();
	QCPP_DONEG();
}
void ad_player_rocket1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_rocket1 ();
	QCPP_DONEG();
}
void ad_player_rocket2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_rocket2 ();
	QCPP_DONEG();
}
void ad_player_rocket3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_rocket3 ();
	QCPP_DONEG();
}
void ad_player_rocket4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_rocket4 ();
	QCPP_DONEG();
}
void ad_player_rocket5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_rocket5 ();
	QCPP_DONEG();
}
void ad_player_rocket6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_rocket6 ();
	QCPP_DONEG();
}
void ad_player_grenreset ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_grenreset ();
	QCPP_DONEG();
}
void ad_player_grenade1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_grenade1 ();
	QCPP_DONEG();
}
void ad_player_grenade2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_grenade2 ();
	QCPP_DONEG();
}
void ad_player_grenade3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_grenade3 ();
	QCPP_DONEG();
}
void ad_player_grenade4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_grenade4 ();
	QCPP_DONEG();
}
void ad_player_grenade5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_grenade5 ();
	QCPP_DONEG();
}
void ad_player_grenade6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_grenade6 ();
	QCPP_DONEG();
}
void ad_death_bubble_spawn ()
{
	float *const qg = qcvm->globals;
	qc::ad_death_bubble_spawn ();
	QCPP_DONEG();
}
void ad_death_bubbles ()
{
	float *const qg = qcvm->globals;
	qc::ad_death_bubbles (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_PainSound ()
{
	float *const qg = qcvm->globals;
	qc::ad_PainSound ();
	QCPP_DONEG();
}
void ad_player_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_pain1 ();
	QCPP_DONEG();
}
void ad_player_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_pain2 ();
	QCPP_DONEG();
}
void ad_player_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_pain3 ();
	QCPP_DONEG();
}
void ad_player_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_pain4 ();
	QCPP_DONEG();
}
void ad_player_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_pain5 ();
	QCPP_DONEG();
}
void ad_player_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_pain6 ();
	QCPP_DONEG();
}
void ad_player_axpain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axpain1 ();
	QCPP_DONEG();
}
void ad_player_axpain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axpain2 ();
	QCPP_DONEG();
}
void ad_player_axpain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axpain3 ();
	QCPP_DONEG();
}
void ad_player_axpain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axpain4 ();
	QCPP_DONEG();
}
void ad_player_axpain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axpain5 ();
	QCPP_DONEG();
}
void ad_player_axpain6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_axpain6 ();
	QCPP_DONEG();
}
void ad_player_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_player_dead ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_dead ();
	QCPP_DONEG();
}
void ad_player_diea1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diea1 ();
	QCPP_DONEG();
}
void ad_player_diea2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diea2 ();
	QCPP_DONEG();
}
void ad_player_diea3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diea3 ();
	QCPP_DONEG();
}
void ad_player_diea4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diea4 ();
	QCPP_DONEG();
}
void ad_player_diea5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diea5 ();
	QCPP_DONEG();
}
void ad_player_diea6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diea6 ();
	QCPP_DONEG();
}
void ad_player_diea7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diea7 ();
	QCPP_DONEG();
}
void ad_player_diea8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diea8 ();
	QCPP_DONEG();
}
void ad_player_diea9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diea9 ();
	QCPP_DONEG();
}
void ad_player_diea10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diea10 ();
	QCPP_DONEG();
}
void ad_player_diea11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diea11 ();
	QCPP_DONEG();
}
void ad_player_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_dieb1 ();
	QCPP_DONEG();
}
void ad_player_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_dieb2 ();
	QCPP_DONEG();
}
void ad_player_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_dieb3 ();
	QCPP_DONEG();
}
void ad_player_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_dieb4 ();
	QCPP_DONEG();
}
void ad_player_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_dieb5 ();
	QCPP_DONEG();
}
void ad_player_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_dieb6 ();
	QCPP_DONEG();
}
void ad_player_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_dieb7 ();
	QCPP_DONEG();
}
void ad_player_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_dieb8 ();
	QCPP_DONEG();
}
void ad_player_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_dieb9 ();
	QCPP_DONEG();
}
void ad_player_diec1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diec1 ();
	QCPP_DONEG();
}
void ad_player_diec2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diec2 ();
	QCPP_DONEG();
}
void ad_player_diec3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diec3 ();
	QCPP_DONEG();
}
void ad_player_diec4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diec4 ();
	QCPP_DONEG();
}
void ad_player_diec5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diec5 ();
	QCPP_DONEG();
}
void ad_player_diec6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diec6 ();
	QCPP_DONEG();
}
void ad_player_diec7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diec7 ();
	QCPP_DONEG();
}
void ad_player_diec8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diec8 ();
	QCPP_DONEG();
}
void ad_player_diec9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diec9 ();
	QCPP_DONEG();
}
void ad_player_diec10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diec10 ();
	QCPP_DONEG();
}
void ad_player_diec11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diec11 ();
	QCPP_DONEG();
}
void ad_player_diec12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diec12 ();
	QCPP_DONEG();
}
void ad_player_diec13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diec13 ();
	QCPP_DONEG();
}
void ad_player_diec14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diec14 ();
	QCPP_DONEG();
}
void ad_player_diec15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diec15 ();
	QCPP_DONEG();
}
void ad_player_died1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_died1 ();
	QCPP_DONEG();
}
void ad_player_died2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_died2 ();
	QCPP_DONEG();
}
void ad_player_died3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_died3 ();
	QCPP_DONEG();
}
void ad_player_died4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_died4 ();
	QCPP_DONEG();
}
void ad_player_died5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_died5 ();
	QCPP_DONEG();
}
void ad_player_died6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_died6 ();
	QCPP_DONEG();
}
void ad_player_died7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_died7 ();
	QCPP_DONEG();
}
void ad_player_died8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_died8 ();
	QCPP_DONEG();
}
void ad_player_died9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_died9 ();
	QCPP_DONEG();
}
void ad_player_diee1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diee1 ();
	QCPP_DONEG();
}
void ad_player_diee2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diee2 ();
	QCPP_DONEG();
}
void ad_player_diee3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diee3 ();
	QCPP_DONEG();
}
void ad_player_diee4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diee4 ();
	QCPP_DONEG();
}
void ad_player_diee5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diee5 ();
	QCPP_DONEG();
}
void ad_player_diee6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diee6 ();
	QCPP_DONEG();
}
void ad_player_diee7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diee7 ();
	QCPP_DONEG();
}
void ad_player_diee8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diee8 ();
	QCPP_DONEG();
}
void ad_player_diee9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_diee9 ();
	QCPP_DONEG();
}
void ad_player_die_ax1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_die_ax1 ();
	QCPP_DONEG();
}
void ad_player_die_ax2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_die_ax2 ();
	QCPP_DONEG();
}
void ad_player_die_ax3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_die_ax3 ();
	QCPP_DONEG();
}
void ad_player_die_ax4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_die_ax4 ();
	QCPP_DONEG();
}
void ad_player_die_ax5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_die_ax5 ();
	QCPP_DONEG();
}
void ad_player_die_ax6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_die_ax6 ();
	QCPP_DONEG();
}
void ad_player_die_ax7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_die_ax7 ();
	QCPP_DONEG();
}
void ad_player_die_ax8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_die_ax8 ();
	QCPP_DONEG();
}
void ad_player_die_ax9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_die_ax9 ();
	QCPP_DONEG();
}
void ad_player_death_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_death_sound ();
	QCPP_DONEG();
}
void ad_player_gib ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_gib ();
	QCPP_DONEG();
}
void ad_player_death ()
{
	float *const qg = qcvm->globals;
	qc::ad_player_death ();
	QCPP_DONEG();
}
void ad_set_suicide_frame ()
{
	float *const qg = qcvm->globals;
	qc::ad_set_suicide_frame ();
	QCPP_DONEG();
}
} // namespace qct
